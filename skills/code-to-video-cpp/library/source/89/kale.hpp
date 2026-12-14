#pragma once
#include "marsh.hpp"
// The impact polygon rides the blade. Both sheets are generated from the same
// radial profile, integrated each frame to keep the original volume.
struct Kale: Stage{
 enum {LEAF,TRICHOME,DEW,FLOWER,DUST,WATER};
 float t,radius,thick,squash,spread,maxReach,clearance,flight,impact,hump,wobble,sag;
 const float size=.426f;
 V centre,drop,starlight=unit(V(-.49f,.56f,-.672f));
 Frame dome;
 vector<float> depth;
 Kale(int w,int h):Stage(w,h),dome(1280,512){orchard();}
 // Soft meadow and gold flowers, visible behind and upside down inside the drop.
 void orchard(){
  for(int j=0;j<dome.h;j++)for(int i=0;i<dome.w;i++){
    float u=i*TAU/dome.w-PI,v=j/256.f-1;
    float n=fbm(12*u,14*v,4);
    V c=mix(rgb(0x042431),rgb(0x5c9a5e),ss(-.44f,.43f,v+n*.18f));
    c=mix(c,rgb(0xc5dfb0),ss(.12f,.59f,v+.116f*n));
    c+=V(.41f,.28f,.12f)*expf(-sq((u+.29f)*4)-sq((v-.04f)*4));
    dome(i,j)=c;
  }
  RNG g{63981};
  auto ovoid=[&](V p,float r,float s,V c){
    for(int y=max(0,int(p.y-s));y<min(512,int(p.y+s+1));y++)
     for(int x=int(p.x-r);x<int(p.x+r+1);x++){
       float d=sq((x-p.x)/r)+sq((y-p.y)/s);
       if(d<1)dome((1280+x)%1280,y)=mix(c*.87f,c*1.14f,d);
     }
  };
  for(int i=0;i<113;i++){
   float x=g.span(0,1280),y=g.span(243,363),bend=g.span(-39,39);
   V color=mix(rgb(0x03424b),rgb(0x6c9e41),g.r());
   for(float f=0;f<=1;f+=.006f){
     float p=x+bend*f*f,q=y*(1-f);
     ovoid(V(p,q,0),1+f*2,2,color);
   }
   for(int k=0;k<11;k++){
     V p(x+g.s()*18,y+g.s()*7,0);
     V col=mix(rgb(0xdb5a10),rgb(0xffce36),g.r())*g.span(.81f,1.39f);
     float s=g.span(1,4);
     for(int j=0;j<5;j++)ovoid(p+V(s*cos(j*TAU/5),s*sin(j*TAU/5),0),s*.78f,s*.94f,col);
   }
  }
  dome.blur(1);
 }
 V meadow(V d)const{
   d=unit(d);
   float s=clip(dot(d,starlight));
   return dome.sample((.5f+atan2f(d.x,-d.z)/TAU)*1280,256*(d.y+1))+V(1,.89f,.66f)*(4*p128(s)+12*p256(p8(s)));
 }
 // Rib directions are evaluated in leaf coordinates before displacement.
 V ribs(float x,float z)const{
   float a=x*.937f+z*.349f,b=-x*.349f+z*.937f+.39f;
   float main=ss(.172f,0,abs(b));
   float minor=abs(frac((a-.76f*abs(b)-.124f*b*b+.06f*noise(a*4,b*3))*2.49f)-.5f);
   return V(main,ss(.147f,0,minor),b);
 }
 float blade(float x,float z)const{
   V q=ribs(x,z);
   float edge=ss(1.16f,2.58f,hypotf(x,z));
   float curl=edge*(.122f*sin(4*x+3*z)+.078f*sin(x*7-z*7)+.053f*noise(x*4,z*3));
   return -.052f*x+.039f*sq(q.z)+.042f*q.x+.019f*q.y+.011f*noise(x*6,z*6)+.007f*noise(16*x,16*z)+curl-sag*expf(-.64f*(x*x+z*z));
 }
 V wax(float x,float z)const{
   V vein=ribs(x,z);
   float n=fbm(x*13,z*12,3);
   float fleck=noise(x*178,z*164);
   float e=ss(.1f,.012f,abs(frac((x+z*.6f)*13+n*.32f)-.5f));
   V c=mix(rgb(0x0d5660),rgb(0x46acb9),clip(.48f+.31f*noise(x*3,z*2)+.16f*n+.1f*fleck));
   c=mix(c,rgb(0x9bce97),.56f*vein.x+.31f*vein.y+.12f*e);
   return c*(1+.068f*n+.081f*fleck);
 }
 float ripple(float a)const{
    return 1+spread*(.022f*sin(8*a+t*12)+.027f*sin(17*a-.74f)+.009f*sin(29*a));
 }
 float profile(float r)const{
    float dome=sqrt(clip(1-r*r));
    float rim=.73f*bell(.146f,r-.872f)+.117f;
    float flat=rim*ss(1,.963f,r);
    float rebound=hump*bell(.295f,r);
    return mix(dome,flat,spread)+rebound;
 }
 void motion(){
   impact=.216f;
   float a=ss(impact,.392f,t),b=control?0:ss(.417f,.648f,t);
   float returnTime=max(0.f,t-.642f);
   flight=control?0:ss(.594f,.706f,t);
   spread=a*(1-b);
   maxReach=size+.762f*a;
   sag=.126f*ss(.188f,.351f,t)*(1-.83f*ss(.376f,.69f,t))+.014f*sin(48*t)*ss(.21f,.29f,t);
   wobble=sin(46*returnTime)*expf(-3.7f*returnTime)*flight;
   float pre=.196f*ss(.22f,.014f,t);
   hump=(control?0:.331f)*bell(.076f,t-.577f);
   radius=size*(1-.142f*wobble-pre*.42f)+.762f*spread-.037f*bell(.044f,t-.63f)*(!control);
   float integral=0,shape=0;
   for(int j=0;j<256;j++){
      float r=(j+.5f)/256;
      integral+=r*profile(r)/256;
      shape+=sq(ripple(TAU*r))/256;
   }
   thick=cube(size)/(3*integral*radius*radius*shape);
   clearance=.008f+.776f*clip(1-sq(t/impact))+(control?0:.836f*clip(1-sq((returnTime-.205f)/.205f)));
   centre=V(.11f*ss(.21f,0,t)+.34f*flight*ss(.59f,1,t)-.06f,.0f,.043f);
   drop=centre+Y*(blade(centre.x,centre.z)+thick+clearance);
 }
 V surface(float a,float r,bool upper)const{
   float e=ripple(a),h=profile(r);
   V p=centre+V(cos(a),0,sin(a))*(r*radius*e);
   float ramp=ss(.07f,.71f,spread);
   float y;
   // Centre both sheets on the same interpolated profile and keep a curved rim.
   float mid=mix(thick,thick*h,spread);
   y=mid+(upper?1:-1)*thick*h;
   p.y=clearance+mix(blade(centre.x,centre.z),blade(p.x,p.z),ramp)+y;
   return p;
 }
 void leaf(){
    grid(LEAF,186,153,[&](float u,float v){
      float x=(u-.5f)*6.4f,z=(v-.5f)*4.5f+.12f;
      V p(x,blade(x,z),z);
      return Vertex{p,V(1),p};
    });
    RNG g{4431};
    for(int k=0;k<94;k++){
      float x=g.span(-2.7f,2.6f),z=g.span(-1.72f,1.66f),r=g.span(.016f,.107f);
      if(hypotf(x,z)<1.33f+r)continue;
      ell(DEW,V(x,blade(x,z)+.65f*r,z),V(r,.86f*r,r),V(1),{},r>.05f?22:14);
    }
    for(int k=0;k<5100;k++){
      float x=g.span(-2.3f,2.3f),z=g.span(-1.81f,1.63f);
      float r=g.span(.0021f,.0126f),height=g.span(.003f,.025f);
      V loc(x,blade(x,z),z);
      float dist=hypotf(x+.06f,z-.043f);
      if(k<1060){
       if(dist<1.31f)continue;
       bar(TRICHOME,loc,loc+V(-.003f,height,.006f),.0021f,rgb(0xa9e5c8),4,.0008f);
       continue;
      }
      float a=atan2f(z-.043f,x+.06f);
      float hit=ss(dist-.012f,dist+.012f,maxReach)*ss(.208f,.229f,t);
      float u=g.span(.882f,.999f);g.r();
      {
        V bead=surface(a,.992f,true);
        bead+=V(cos(a)*.006f,g.s()*.016f,sin(a)*.006f);
        V local=surface(a,.998f,cos(a*31)>0);
        V grad=mix(bead,local,g.r())+V(g.s()*.014f,r*.54f,g.s()*.014f);
        loc=mix(loc,grad,t>.41f?float(hit>.5f):hit);
      }
      V tint=mix(rgb(0x7b311b),rgb(0xffc95e),g.r());
      ell(DUST,loc+Y*(r*.31f),V(r,r*.841f,r*1.16f),tint,rz(a),5,.17f);
    }
 }
 V terrestrial(Hit h,int x,int y,float z,V bg){
   auto[p,n,v,c,q,m]=h;
   if(m==DEW){
     V d=reflect(-v,n);
     return meadow(d)*(.19f+.61f*p4(1-clip(dot(n,v))))+wax(p.x,p.z)*.33f+V(.45f,.73f,.59f)*clip(1-dot(n,v))+.95f*p16(clip(dot(d,unit(V(-.38f,.85f,.47f)))));
   }
   float sh=shade(p,n);
   if(m==LEAF){
     c=wax(p.x,p.z);
     n=unit(n+V(.131f*noise(p.x*101,p.z*101),0,.134f*noise(p.x*127,p.z*156)));
     float r=length((p-centre)*V(1,0,1))/radius;
     float focus=bell(.132f+clearance*.37f,r-.42f+clearance*.26f);
     float transmit=ss(.12f,1,clearance);
     float shade=ss(1.137f+.6f*transmit,.84f-.29f*transmit,r);
     c*=1-.54f*shade*(1-.44f*transmit);
     c+=V(.41f,.67f,.73f)*(focus*(1-spread)*.67f+.82f*bell(.038f,r-.978f)*spread);
   }
   float dif=clip(dot(n,lamp));
   V col=c*(V(.28f,.45f,.55f)+V(1.05f,.918f,.71f)*dif*sh);
   if(m==DUST)col=c*(.68f+.96f*dif);
   if(m==TRICHOME)col+=c*.59f;
   V d=reflect(-v,n);
   col+=V(.66f,.92f,.88f)*p8(clip(dot(d,starlight)))*.35f;
   return col;
 }
 V raytrace(V p,V d)const{
   if(d.y<-.013f){
     float k=(p.y-blade(p.x,p.z))/-d.y;
     V b=p+d*k;
     k=(p.y-mix(blade(p.x,p.z),blade(b.x,b.z),ss(2.9f,1.8f,k)))/-d.y;
     b=p+d*k;
     if(k>0&&abs(b.x)<3.2f&&abs(b.z)<2.25f){
       float n=fbm(b.x*5,b.z*5,3);
       float mask=ss(3.2f,2.34f,abs(b.x))*ss(2.25f,1.58f,abs(b.z))*ss(.0f,.031f,k);
       return mix(meadow(d),wax(b.x,b.z)*(.84f+.14f*n)+V(.021f,.049f,.069f),mask);
     }
   }
   return meadow(d);
 }
 V glass(Hit h,int x,int y,float z,V bg){
   auto[p,n,v,c,q,m]=h;
   int i=x/aa+w*(y/aa);
   if(z>depth[i]+.001f)return bg;
   float side=clip(dot(n,v));
   V dir=refract(-v,n,.751f),back;
   V r(radius,thick,radius),local=(p-drop)/r;
   V walk=dir/r;
   float hit=max(.002f,-2*dot(walk,local)/norm2(walk));
   V exit=p+dir*hit;
   V second=unit((exit-drop)/(r*r));
   if(spread>.03f){
     // In the thin sheet, use the lower leaf normal under the first refraction.
     float w=ss(.05f,.8f,spread);
     float gap=max(.001f,p.y-blade(p.x,p.z)-clearance);
     V projected=p+dir*(gap/max(.08f,-dir.y));
     V b=unit(V((blade(projected.x+.015f,projected.z)-blade(projected.x-.015f,projected.z))/.03f,-1,(blade(projected.x,projected.z+.015f)-blade(projected.x,projected.z-.015f))/.03f));
     second=unit(mix(second,b,w));
     exit=mix(exit,projected,w);
   }
   V travel=refract(dir,-second,1.331f);
   V refracted=raytrace(exit,travel);
   V d=reflect(-v,n);
   V reflected=raytrace(p,d);
   float fresnel=.089f+.853f*p4(1-side);
   V out=mix(refracted,reflected,fresnel)*(.84f-.22f*spread);
   float ring=bell(.032f,q.y-.98f);
   float foot=ss(.637f,.298f,side)*ss(.05f,.008f,clearance);
   out+=V(.42f,.59f,.58f)*(.087f+.089f*ring);
   out+=V(.82f,.97f,1)*(foot*(.11f+.22f*spread)+.23f*ring*spread);
   out+=V(.81f,.91f,1)*(.39f*p8(clip(-n.y))+.095f*ss(.3f,.84f,d.y));
   V glint=unit(V(-.56f,.76f,.386f));
   out+=V(1,.98f,.78f)*(2.33f*p128(clip(dot(glint,d)))+.341f*p8(clip(dot(glint,d))));
   return out;
 }
 void draw(int fi)override{
    t=fi/143.f;motion();
    float pull=ss(.55f,.81f,t);
    view(V(.216f*cos(t*4),2.39f-.46f*pull,7.43f),V(centre.x*.82f,.846f-.477f*ss(.015f,.298f,t)+.538f*pull+.078f*bell(.094f,t-.794f),.1f),3.82f-.316f*ss(.1f,.492f,t)-.041f*pull,V(.031f,.2f,.19f),26,.048f-.064f*t);
    sun(V(-.62f,1,.43f),V(0,0,0),5.61f);
    Frame im(w,h);
    for(int j=0;j<h;j++)for(int i=0;i<w;i++){
       V d=ray(i,j);
       im(i,j)=meadow(d+Y*.277f)*.84f;
    }
    clear();leaf();raster<true>();raster<false>();
    resolve(im,[&](Hit h,int x,int y,float z,V b){return terrestrial(h,x,y,z,b);},&depth);
    focusBlur(im,depth,.43f,1.176f);
    clear();
    for(bool top:{false,true})grid(WATER,200,57,[&](float u,float v){
      float r=sin(v*PI*.5f);
      return Vertex{surface(u*TAU,r,top),V(1),V(u,r,top?1.f:-1.f)};
    },true);
    raster<false>();
    resolve(im,[&](Hit h,int x,int y,float z,V b){return glass(h,x,y,z,b);});
    finish(im,.092f,.861f,.014f,.66f,1.012f);im.write();
 }
};
