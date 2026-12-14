#pragma once
#include "camera.hpp"
// Defocus gather and print adapted from Unit 04 light.hpp.
V pawShadow[4];
V Stage::background(float x,float y){
 float u=x/rw,v=y/rh;
 return mix(zenith,horizon,s(.0f,.61f,v))*(1+.12f*noise2(6*u,4*v));
}
V Stage::material(int m,V p,V n,V eye,V col,V uv,int x,int y,float z){
 if(m==BRIGHT||m==FOG)return col;
 if(dot(n,eye)<0)n=-n;
 float aoF=ao(x,y,n,z);
 float sh=shade(p,n),spec=.06f,gloss=.31f,scatter=0.f;
 float nv=sat(dot(n,eye)),back=pow4(1-nv);
 V emission{},hot{1,.95f,.87f};
 if(m==GRASS){
   float mud=noise(uv*22);
   col=col*(1+.154f*mud+.171f*noise(uv*63));
   spec=.012f;scatter=.34f;
   if(id=='a'&&p.y<.162f){
     for(V a:pawShadow){
       V dv=(a-p)*V{7.f,4.5f,5.7f};
       aoF*=1-.791f*sq(sat(1-len2(dv)*.364f));
     }
   }
   n=norm(n+V{.225f*mud,0,.181f*mud});
 }
 if(m==FUR){
   col=col*(1+.11f*noise(uv*V{151.f,57.f,95.f}));
   scatter=.36f;spec=.024f;
   emission=col*back*.18f*aoF;
 }
 if(m==FLESH){
   spec=.063f;scatter=.24f;col=col*(1+.023f*noise(uv*86));
 }
 if(m==SLATE||m==STONE||m==SOAP||m==CHIP||m==LIME){
   V coord=uv;
   float chip=noise(coord*24),debris=noise(coord*83),vein=noise(coord*4.87f);
   float colour=.113f*chip+.093f*debris+.13f*vein;
   if(m==SLATE){
      float seam=noise(coord*V{4.f,88.f,7.f});
      float joint=noise(coord*V{7.f,166.f,11.f}+Y*vein*.93f);
      float lime=s(.24f,.36f,noise(coord*12)+.24f*chip+.23f*debris)*s(-.31f,.19f,vein);
      colour+=.169f*seam+.149f*joint-.096f*pow4(1-abs(chip));
      col=mix(col,rgb(0xa4a154),lime*.47f);
      n=norm(n+V{.232f*chip,.132f*seam,.144f*debris});
   }
   if(m==STONE)n=norm(n+V{.157f*debris,.144f*chip,.136f*vein});
   if(m==LIME)colour*=.76f;
   col=col*(1+colour);
   spec=.049f;
 }
 if(m==TIN){
   V ray=reflect(-eye,n);
   float brushed=.046f*noise(uv*91)+.063f*sinf(326.f*len(uv));
   float skybar=s(.06f,.172f,ray.y)*s(.642f,.541f,ray.y);
   float side=s(.012f,.21f,ray.x)*s(.769f,.622f,ray.x);
   col=rgb(0x959282)*(.78f+brushed+.161f*skybar);
   emission=rgb(0xe4ebee)*(.142f+.199f*skybar+.138f*side+.116f*back)*aoF;
   spec=.21f;gloss=.75f;
 }
 if(m==CAN){
   float u=frac(uv.x*2)-.5f,v=uv.y;
   float x=2.34f*u,y=v*1.04f;
   int pattern=int(uv.z+.51f);
   V base=col,cream=rgb(0xfff1c6),black=rgb(0x2a3642);
   auto disk=[&](float a,float b,float w,float h){return s(1.093f,.942f,sq((x-a)/w)+sq((y-b)/h));};
   float border=abs(v)+.029f*cosf(12*pi*u);
   col=mix(col,cream,s(.717f,.729f,border));
   col=mix(col,base,s(.831f,.842f,abs(v))*s(.93f,.913f,abs(v)));
   col=mix(col,rgb(0xf8b344),disk(0,0,.679f,.701f));
   col=mix(col,cream,disk(0,0,.627f,.639f));
   if(pattern==0){
      col=mix(col,rgb(0xd12213),disk(.018f,-.041f,.459f,.366f));
      float leaf=atan2f(y-.248f,x);
      float r=sqrtf(sq(x)+sq(y-.248f));
      col=mix(col,rgb(0x236549),s(.197f,.168f,r-.102f*cosf(leaf*5)));
      col=mix(col,cream,disk(-.198f,.083f,.044f,.078f));
   }else if(pattern==1){
      col=mix(col,rgb(0x527d19),disk(0,-.089f,.381f,.356f));
      col=mix(col,rgb(0x175631),disk(.136f,.306f,.211f,.117f));
      col=mix(col,rgb(0xbb3418),disk(-.086f,.032f,.131f,.111f));
   }else if(pattern==2){
      float tail=s(.021f,.0f,abs(y)-.694f*(x-.194f))*s(.566f,.523f,x);
      col=mix(col,black,max(disk(-.086f,0,.393f,.208f),tail));
      col=mix(col,cream,disk(-.298f,.041f,.05f,.05f));
      col=mix(col,rgb(0xf95536),disk(0,-.314f,.368f,.035f));
   }else{
      col=mix(col,rgb(0xcb7120),disk(0,-.067f,.45f,.442f));
      col=mix(col,rgb(0xffbc1e),disk(0,-.067f,.391f,.38f));
      float wedge=abs(sin(atan2f(y+.067f,x)*4.f));
      col=mix(col,cream,disk(0,-.067f,.393f,.384f)*s(.163f,.081f,wedge));
      col=mix(col,rgb(0x285e34),disk(.114f,.376f,.219f,.079f));
   }
   spec=.133f;gloss=.367f;
 }
 if(m==CHIP||m==LIME){
   V r=reflect(-eye,n);float light=s(.043f,.073f,r.y)*s(.491f,.461f,r.y)*s(-.88f,-.48f,r.x);
   col=col*(1+.071f*noise(uv*112));
   spec=m==CHIP?.141f:.087f;gloss=.481f;
   emission+=rgb(0xe9f9ff)*(light*.12f*aoF+.029f*back);
 }
 if(m==SOAP){
   float grain=noise(uv*103),tool=noise(uv*24);
   float band=.367f*noise(uv*4.86f)+.241f*tool;
   float phase=uv.x*2.767f-uv.y*1.472f+uv.z*1.76f+band;
   float vein=s(.118f,.006f,abs(sinf(phase*2.833f)));
   float pale=s(.38f,.94f,sinf(phase*4.3f+.51f*tool));
   col=mix(col,rgb(0xa6dfbb),.571f*pale);
   col=mix(col,rgb(0xfce5a9),vein*.91f);
   col=col*(.924f+.14f*grain+.228f*band);
   n=norm(n+V{.078f*tool,.066f*grain,-.038f*tool});
   spec=.209f;gloss=.666f;scatter=.19f;
   emission=V{.42f,.98f,.83f}*(31*back+12*pale)*aoF;
 }
 if(m==PLASTIC||m==GLAZE||m==LENS||m==EYE){
   V d=reflect(-eye,n);
   float win=s(-.71f,-.63f,d.x)*s(.07f,.03f,d.x)*s(.22f,.28f,d.y)*s(.87f,.82f,d.y)*s(.05f,.33f,d.z);
   float pin=s(.012f,.002f,len2(d-norm(V{.44f,.59f,1.f})));
   emission=V{.94f,.99f,1}*(win*(m==EYE?157:49)+pin*148+19*back)*(m==PLASTIC?.52f:1.f);
   spec=(m==PLASTIC?.22f:.33f);gloss=.85f;
 }
 if(m==WOOD||m==MASK){
   float cut=noise2(uv.x*38+31*uv.z+1.2f*noise(uv*6),uv.y*4);
   col=col*(1+.09f*cut+.043f*noise(uv*136));
   spec=m==MASK?.164f:.094f;gloss=.31f;
 }
 if(m==CLOTH||m==THREAD||m==LINEN||m==VELVET||m==HAIR||m==SILK){
   float w=sinf(uv.x*257+uv.z*67),v=sinf(uv.y*242+uv.z*133);
   col=col*(1+.051f*w+.069f*v+.103f*noise(uv*126));
   spec=m==VELVET?.011f:.042f;gloss=.05f;
   emission=col*(back*(m==VELVET?.41f:.14f)*aoF);
 }
 if(m==METAL||m==GOLD||m==STEEL||m==METALDARK){
   V d=reflect(-eye,n);
   float j=d.y+.12f*d.x;
   float win=s(.06f,.11f,j)*s(.79f,.73f,j)*s(.76f,.69f,abs(d.x+.34f));
   float glint=s(.16f,.07f,abs(d.x-.67f))*s(.05f,.29f,d.y);
   float bar=s(-.34f,-.26f,j)*s(-.036f,-.087f,j);
   col=col*(.62f+.27f*sat(j*1.65f)+.43f*bar+.35f*win+.29f*glint+.043f*noise(uv*89));
   emission=col*(.64f*win+.6f*glint+.35f*back+.21f*bar+.18f)*aoF;
   spec=.69f;gloss=.9f;
 }
 if(m==LAMP)return col*(.89f+.56f*nv);
 float wrap=.17f+.45f*scatter,ndl=dot(n,lamp);
 float diffuse=sh*sat((ndl+wrap)/(1+wrap))+scatter*sh*sat(-ndl)*.5f;
 float bounce=sat(n.y*.5f+.5f);
 V soft=mix(ground,sky,bounce)*(ambient/142.f)+gray(fill*sat(.2f+.74f*nv));
 float sp=pow16(sat(dot(norm(lamp+eye),n)));
 float shine=mix(.65f*sp+.35f*sp*sp,pow8(sp),gloss);
 float rim=sq(sat(dot(n,norm(V{.83f,.52f,-.58f}))))*(.53f+.47f*back);
 V light=soft*sq(aoF)+key*(diffuse*(.23f+.77f*aoF))+edge*(rim*aoF);
 V specular=hot*(255*spec*sqrtf(max(0.f,shine*sh))*aoF)+edge*(44.f*back*aoF);
 V res=col*sqrt3(light)+specular+emission;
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
 bytes.resize(3*w*h);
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
     bytes[(y*w+x)*3]=convert(c.x);bytes[(y*w+x)*3+1]=convert(c.y);bytes[(y*w+x)*3+2]=convert(c.z);
   }
 }
}
