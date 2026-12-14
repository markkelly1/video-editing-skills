#pragma once
// Multisample resolve and pupil disc adapted from Unit 04 light.hpp.
void Stage::resolve(bool finish){
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int base=(y*rw+x)*2;
   if(later && samples[base].i<later && samples[base+1].i<later && samples[base+rw].i<later && samples[base+rw+1].i<later)continue;
   Sample arr[4]={samples[base],samples[base+1],samples[base+rw],samples[base+rw+1]};
   V sum{};float closest=1000;
   for(int k=0;k<4;k++){
    const Sample& a=arr[k];if(a.i==-2)continue;
    int f=a.i;
    float u=a.u,v=a.v;int n=1;
    for(int j=k+1;j<4;j++)if(arr[j].i==f){n++;u+=arr[j].u;v+=arr[j].v;arr[j].i=-2;}
    int px=2*x+(k&1),py=2*y+(k>>1);
    if(f<0){sum+=background(px,py)*float(n);continue;}
    u/=n;v/=n;
    auto face=faces[f];const Vertex&A=verts[face.a],&B=verts[face.b],&C=verts[face.c];
    auto interp=[&](V aa,V bb,V cc){return aa*(1-u-v)+bb*u+cc*v;};
    V p=interp(A.p,B.p,C.p),N=norm(interp(A.n,B.n,C.n)),uv=interp(A.uv,B.uv,C.uv),col=interp(A.col,B.col,C.col);
    float z=1/a.w;closest=min(closest,z);
    sum+=material(face.m,p,N,norm(cam.eye-p),col,uv,px,py,z)*n;
   }
   float defocus=max(0.f,abs(closest-focus)-keep);
   float blur=min(w*(29.f/1024.f),defocus/closest*aperture);
   depths[y*w+x]={closest,blur,sum*.25f};
 }
 if(!finish){
   plate.resize(w*h);underZ.resize(w*h);
   for(int i=0;i<w*h;i++){plate[i]=depths[i].light;underZ[i]=depths[i].z;}
   return;
 }
 // In the sled tracking shot the range moves with respect to the camera.
 if(id=='a'&&slider>.025f){
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
     auto a=depths[y*w+x];
     float ratio=cam.focal*.5f/a.z;
     float speed=ratio*slider*.15085f*.25f;
     V q=cam.eye+cam.axes*v((x+.5f-w*.5f)/ratio,(h*.5f-y-.5f)/ratio,-a.z);
     bool fixed=q.y<=0||q.x>=0||q.z< -1.15f;
     if(!fixed||speed<.45f){work[y*w+x]=a.light;continue;}
     V total=a.light;float sum=1;
     for(int j=-4;j<=4;j++)if(j){
       auto b=depths[y*w+clamp(x+int(roundf(j*.25f*speed)),0,w-1)];
       if(abs(a.z-b.z)<.64f){sum++;total+=b.light;}
     }
     work[y*w+x]=total/sum;
   }
   for(int i=0;i<w*h;i++)depths[i].light=work[i];
 }
 // Gather far field light with a pupil disc. Keep foreground silhouettes clean.
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int i=y*w+x;
   auto a=depths[i];float rad=a.coc;
   V c=a.light;
   if(rad>.56f){
     float wt=1;
     V b=c*c;
     for(int j=0;j<(rad<4?16:32);j++){
       V t=taps[j&15];if(j>=16)t={-.843f*t.y+.537f*t.x,.843f*t.x+.537f*t.y,0};
       int dx=roundf(t.x*rad),dy=roundf(t.y*rad);
       const auto& src=depths[clamp(y+dy,0,h-1)*w+clamp(x+dx,0,w-1)];
       if(src.z<a.z-1&&src.coc<rad*.65f)continue;
       float mass=1+max(0.f,src.light.y-210.f)*.005f;
       b+=src.light*src.light*mass;wt+=mass;
     }
     c=mix(c,sqrt3(b/wt),s(.56f,1.63f,rad));
   }
   image[i]=c;
 }
 // Two separable light-diffusion passes for the background only.
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int i=y*w+x;float r=depths[i].coc;
   V c=image[i];
   if(r>2){
     float wt=1;
     for(int j=-5;j<=5;j++)if(j!=0){
       int k=y*w+clamp(x+int(roundf(j*r*.092f)),0,w-1);
       if(depths[k].coc>r*.5f){float q=1-.027f*j*j;c+=image[k]*q;wt+=q;}
     }
     c=c/wt;
   }
   work[i]=c;
 }
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int i=y*w+x;float r=depths[i].coc;
   V c=work[i];
   if(r>2){
     float wt=1;
     for(int j=-5;j<=5;j++)if(j!=0){
       int k=clamp(y+int(roundf(j*r*.092f)),0,h-1)*w+x;
       if(depths[k].coc>r*.5f){float q=1-.027f*j*j;c+=work[k]*q;wt+=q;}
     }
     c=c/wt;
   }
   image[i]=c;
 }
}
void Stage::print(){
 // Bloom from the incandescent cores also warms the faces that physically carry them.
 if(id=='b'&&slider>0&&!control){
    vector<float> red(w*h),buffer(w*h);
    for(int i=0;i<w*h;i++)red[i]=s(124,301,image[i].x-image[i].z*1.91f)*s(121,333,image[i].x);
    int r=std::max(3,int(w*.018f));
    for(int k=0;k<2;k++){
      for(int y=0;y<h;y++){
        float q=0;
        for(int x=-r;x<w;x++){
          q+=red[clamp(x+r,0,w-1)+y*w];
          if(x-r-1>=0)q-=red[x-r-1+y*w];
          if(x>=0)buffer[x+y*w]=q/(2*r+1);
        }
      }
      for(int x=0;x<w;x++){
        float q=0;
        for(int y=-r;y<h;y++){
          q+=buffer[x+w*clamp(y+r,0,h-1)];
          if(y-r-1>=0)q-=buffer[x+w*(y-r-1)];
          if(y>=0)red[x+y*w]=q/(2*r+1);
        }
      }
    }
    for(int i=0;i<w*h;i++)image[i]+=v(202,23,4)*(red[i]*slider);
 }

 vector<unsigned char> row(3*w);
 for(int y=0;y<h;y++){
   for(int x=0;x<w;x++){
     int i=y*w+x;V c=image[i];
     if(bloom>0){
       V a{};
       for(auto d:taps){
         V e=image[clamp(y+int(d.y*h*.025f),0,h-1)*w+clamp(x+int(d.x*h*.025f),0,w-1)];
         a+=e*s(158,265,e.y);
       }
       c+=a*(bloom/16.f);
     }
     float vign=sq(x/float(w)-.5f)+sq(y/float(h)-.5f);
     c=c*(exposure*(1-vignette*vign));
     float noise=bipolar(i+uint32_t(frame)*HZ)*grain;
     auto convert=[&](float v){
       if(v>220)v=220+35*(1-expf(-(v-220)/35));
       return (unsigned char)clamp(v+noise+.5f,0.f,255.f);
     };
     row[x*3]=convert(c.x);row[x*3+1]=convert(c.y);row[x*3+2]=convert(c.z);
   }
   fwrite(row.data(),1,3*w,stdout);
 }
}
