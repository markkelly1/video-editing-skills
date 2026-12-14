// Adapted from 501 lens.hpp. Resolve radiance in linear light.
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
   float blur=min(w*(29.f/1024.f),defocus/closest*aperture);
   depths[y*w+x]={closest,blur,sum*.25f};
 }

 diffuse();
 // Gather far field light with a pupil disc. Keep foreground silhouettes clean.
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int i=y*w+x;
   auto a=depths[i];float rad=a.coc;
   V c=a.light;
   if(rad>.56f){
     float wt=1;
     V b=c;
     for(int j=0;j<(rad<4?16:32);j++){
       V t=taps[j&15];if(j>=16)t={-.843f*t.y+.537f*t.x,.843f*t.x+.537f*t.y,0};
       int dx=roundf(t.x*rad),dy=roundf(t.y*rad);
       const auto& src=depths[clamp(y+dy,0,h-1)*w+clamp(x+dx,0,w-1)];
       if(src.z<a.z-.15f&&src.coc<rad*.65f)continue;
       float mass=1+max(0.f,src.light.y-1.1f)*.45f;
       b+=src.light*mass;wt+=mass;
     }
     c=mix(c,b/wt,s(.56f,1.63f,rad));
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
// Scatter highlight energy before exposing the film. All radii refer to
// the 1024-wide gate, including when making smaller proof prints.
void Stage::bloomFilm(float threshold,V tint,float strength,float radius){
 vector<V> temp(w*h);
 int rad=max(1,int(radius*(w/1024.f)));
 float wgt=1.f/(2*rad+1);
 for(int i=0;i<w*h;i++){
  V c=image[i];float k=luminance(c);
  work[i]=safe(c,5.f)*sat((k-threshold)/max(.001f,k));
 }
 for(int pass=0;pass<2;pass++){
  for(int y=0;y<h;y++){
   V sum{};
   for(int x=-rad;x<w;x++){
    if(x+rad<w)sum+=work[y*w+x+rad];
    if(x>rad)sum=sum-work[y*w+x-rad-1];
    if(x>=0)temp[y*w+x]=sum*wgt;
   }
  }
  for(int x=0;x<w;x++){
   V sum{};
   for(int y=-rad;y<h;y++){
    if(y+rad<h)sum+=temp[(y+rad)*w+x];
    if(y>rad)sum=sum-temp[(y-rad-1)*w+x];
    if(y>=0)work[y*w+x]=sum*wgt;
   }
  }
 }
 for(int i=0;i<w*h;i++)image[i]+=work[i]*tint*strength;
}
