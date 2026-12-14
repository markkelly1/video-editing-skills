#pragma once
// DOF and 4x sample resolve adapted from Night Shift 04, light.hpp. Materials are per-act.
V Stage::background(float x,float y){
 float a=x/rw,b=y/rh;return mix(zenith,horizon,s(.0f,.84f,b))*(.96f+.09f*noise2(a*6,b*6));}
V Stage::material(int m,V p,V n,V eye,V col,V uv,int x,int y,float z){
 if(m==BRIGHT||m==FOG||m==LAMP)return col;
 if(dot(n,eye)<0)n=-n;
 float shadow=shade(p,n);
 float occ=(m==FIBRE?1.f:ao(x,y,n,z));
 float vn=sat(dot(n,eye)),rim=sq(1-vn);
 V refl=reflect(-eye,n),H=norm(lamp+eye);
 float spec=.065f,gloss=.25f,trans=.03f,wrap=.16f;
 V flash{},shine{1.f,.93f,.83f};
 if(m==CLOTH||m==THREAD||m==SILK){
   float w=sn(uv.x*258+uv.y*86+uv.z*117),b=sn(uv.z*348+uv.x*60-uv.y*129);
   float fibre=noise(uv*129);
   col=col*(1+.066f*w+.042f*b+.088f*fibre);
   trans=.14f;wrap=.24f;spec=.032f;
   flash+=mix(col,rgb(0xffead9),.35f)*(rim*(.24f+.11f*fibre));
   if(m==SILK){spec=.145f;gloss=.55f;flash+=col*(.36f*pow8(sat(1-sq(refl.y-.23f)))*(.3f+.7f*shadow));}
 }
 if(m==WOOD){
   float w=sn(42*uv.x+92*uv.z+9*noise(uv*3)+.8f*noise(uv*19));
   col=col*(1+.088f*w+.073f*noise(uv*71));gloss=.64f;spec=.16f;
 }
 if(m==METAL||m==MIRROR||m==GLAZE||m==EYE||m==VARNISH||m==WET){
   float a=refl.y+.18f*refl.x;
   float ceiling=s(.0f,.17f,a)*s(.95f,.77f,a);
   float lightstrip=bell(a,.29f,.061f)+.53f*bell(a,-.47f,.094f);
   float window=pulse(-.68f,-.61f,-.39f,-.355f,refl.x)*pulse(.08f,.16f,.73f,.79f,a);
   float top=bell(refl.x,.67f,.073f)*s(-.4f,.68f,a);
   float lamp=pow16(sat(dot(refl,norm(V{-.42f,.63f,1}))));
   if(m==METAL||m==MIRROR){
      flash+=col*((.12f+.42f*ceiling+lightstrip*.72f+window*.27f+rim*.21f)*(.32f+.74f*shadow));
      col=col*.69f;gloss=.94f;spec=.65f;
      if(m==MIRROR){col=col*.38f;flash+=rgb(0x7bc3ec)*(s(.19f,.31f,a)*.4f);}
   }else{spec=m==EYE?.6f:.245f;gloss=.91f;}
   float scale=m==MIRROR?.83f:m==METAL?.65f:m==EYE?.94f:.36f;
   flash+=V{1,.98f,.93f}*((window*202+top*130+lamp*102+pow4(lamp)*163+rim*45)*scale*(.38f+.62f*shadow));
 }
 #include "pigment.hpp"
 float ndl=dot(lamp,n);
 float diffuse=(sat((ndl+wrap)/(1+wrap))+trans*sat(-ndl))*shadow;
 V soft=mix(ground,sky,sat(.5f+.5f*n.y))*(ambient/142)+gray(fill*sat(.25f+.78f*vn));
 float edgeDot=sq(sat(dot(n,norm(V{.92f,.44f,-.65f}))))*(.46f+rim*.85f);
 V light=soft*sq(occ)+key*(diffuse*(.41f+.59f*occ))+edge*(edgeDot*occ);
 float sp=pow16(sat(dot(n,H)));
 float highlight=mix(sp*.52f+.48f*sp*sp,pow8(sp),gloss);
 V specular=shine*(255*spec*sqrtf(max(0.f,highlight*shadow))*occ)+edge*(46*rim*occ);
 V res=col*sqrt3(light)+specular+flash*occ;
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
   float blur=min(w*(29.f/1024.f),defocus/closest*aperture);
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
     float noise=bipolar(i+uint32_t(frame/3)*HZ)*grain;
     auto convert=[&](float v){
       if(v>220)v=220+35*(1-expf(-(v-220)/35));
       return (unsigned char)clamp(v+noise+.5f,0.f,255.f);
     };
     row[x*3]=convert(c.x);row[x*3+1]=convert(c.y);row[x*3+2]=convert(c.z);
   }
   fwrite(row.data(),1,3*w,stdout);
 }
}
