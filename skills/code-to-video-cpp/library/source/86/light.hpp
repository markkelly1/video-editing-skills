#pragma once
// Multisample resolve, depth of field and output adapted from Unit 04 light.hpp.
V Stage::background(float x,float y){
 if(env)return env(*this,norm(cam.axes*V{(x-rw*.5f)/cam.focal,(rh*.5f-y)/cam.focal,-1}));
 float u=x/rw,v=y/rh;
 return mix(zenith,horizon,s(.04f,.76f,v))*(.94f+.09f*noise2(u*5,v*4));
}
V Stage::material(int m,V p,V n,V eye,V col,V uv,int x,int y,float z){
 if(m==BRIGHT||m==FOG)return col;
 if(dot(n,eye)<0)n=-n;
 Skin f{m,p,n,eye,col,uv,{},V{1,.95f,.87f},globalSh>0?shade(p,n):1.f,aoStrength>0?ao(x,y,n,z):1.f,sat(dot(n,eye))};
 if(m==VARNISH||m==SHELL){f.sp=.34f;f.rough=.26f;}
 if(m==LEAF){f.sp=.073f;f.pass=.61f;f.wrap=.26f;}
 if(m==FUR){f.sp=.035f;f.wrap=.34f;}
 if(m==BARK||m==EARTH){
    float a=noise(uv*(m==BARK?V{24,3,24}:gray(17))),b=noise(uv*76),c=noise(uv*156);
    f.c=f.c*(1+.18f*a+.11f*b+.08f*c);
    f.n=norm(n+V{a*.21f+b*.17f,c*.13f,b*.15f});
    f.sp=.052f;
 }
 if(m==EYE){
    V d=reflect(-eye,n);
    float g=pow16(sat(dot(d,norm(lamp+cam.axes.z*1.1f))));
    float q=s(.052f,.018f,len2(d-norm(cam.axes*V{.6f,.65f,1})));
    float w=s(.016f,.006f,len2(d-norm(cam.axes*V{.22f,.66f,1})));
    f.glow=V{.84f,.94f,1}*(233*q+135*w+109*g+sat(d.y)*31+pow4(1-f.nv)*30);
    f.sp=.48f;f.rough=.14f;
 }
 if(paint)paint(*this,f);
 n=f.n;
 float ndl=dot(n,lamp),back=pow4(1-f.nv);
 float diffuse=f.sh*(sat((ndl+f.wrap)/(1+f.wrap))+f.pass*sat(-ndl));
 float bounce=sat(n.y*.5f+.5f);
 V soft=mix(ground,sky,bounce)*(ambient/142.f)+gray(fill*sat(.2f+.72f*f.nv));
 V H=norm(lamp+eye);
 float sp=pow16(sat(dot(H,n)));
 float shine=mix(pow8(sp),sp,.98f*sq(f.rough));
 float rim=sq(sat(dot(n,kicker)))*(.4f+.6f*back);
 V illumination=soft*sq(f.ao)+key*(diffuse*(.36f+.64f*f.ao))+edge*(rim*f.ao);
 V specular=f.specTint*(255*f.sp*sqrtf(max(0.f,shine*f.sh))*f.ao)+edge*(135.f*backlight*back*f.ao);
 V res=f.c*sqrt3(illumination)+specular+f.glow;
 return mix(res,fogColour,s(fogStart,fogEnd,z-focus)*fogAmount);
}
void Stage::resolve(){
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int base=(y*rw+x)*2;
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
   float blur=min(w*(maxBlur/1024.f),defocus/closest*aperture);
   depths[y*w+x]={closest,blur,sum*.25f};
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
     if(hue!=1)c=mix(gray(dot(c,{.23f,.65f,.12f})),c,hue);float noise=bipolar(i+uint32_t(frame)*HZ)*grain;
     auto convert=[&](float v){
       if(v>220)v=220+35*(1-expf(-(v-220)/35));
       return (unsigned char)clamp(v+noise+.5f,0.f,255.f);
     };
     row[x*3]=convert(c.x);row[x*3+1]=convert(c.y);row[x*3+2]=convert(c.z);
   }
   fwrite(row.data(),1,3*w,stdout);
 }
}
