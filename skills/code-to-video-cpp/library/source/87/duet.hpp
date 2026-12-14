#pragma once
#include "marsh.hpp"
// Low at the waterline. A reed on the right and an expanding cheek share a stop.
struct Duet : Stage{
 enum {POND,GRASS,HEAD,JAW,SKIN,WEB,EYE,RIM,NOSTRIL,STEM,BAG};
 float t,breath,reach,blip,turn,blink,ring,lean,push;
 M skull;
 V pivot;
 Frame vessels,marsh;
 vector<float> depth,combined;
 Duet(int w,int h):Stage(w,h),vessels(1024,512),marsh(w,h){capillaries();}
 void capillaries(){
  RNG r{207};
  auto draw=[&](V a,V b,float width){
   int n=int(length(a-b))+1;
   for(int k=0;k<=n;k++){
    V p=mix(a,b,k/float(n));
    for(int y=max(0,int(p.y-4));y<min(vessels.h,int(p.y+5));y++)for(int x=int(p.x-4);x<=int(p.x+4);x++){
     V &c=vessels((x+1024)%1024,y);
     float s=sqrt(sq(x-p.x)+sq(y-p.y));
     c.x=max(c.x,ss(width+.91f,width-.27f,s)*clip(.42f+width*.38f));
     c.y=max(c.y,ss(width+2.9f,width,s));
    }
   }
  };
  auto tree=[&](auto &self,V pos,float a,float len,float width,int n)->void{
    for(int k=0;k<10;k++){
      a+=r.s()*.24f;
      V end=pos+V(cos(a),sin(a),0)*(len*.1f*r.span(.77f,1.27f));
      draw(pos,end,width);pos=end;width*=.95f;
      if(n>0&&(k==3||k==8))self(self,end,a+(k==3?1:-1)*r.span(.53f,1.09f),len*r.span(.41f,.67f),width*.71f,n-1);
    }
  };
  for(int j=0;j<9;j++){
    float a=(j+.1f)*TAU/9;
    tree(tree,V(763+r.s()*26,237+r.s()*49,0),a,r.span(141,211),r.span(1.47f,2.1f),4);
  }
  for(int j=0;j<7;j++)tree(tree,V(r.r()*1024,18,0),1.55f+r.s(),r.span(65,170),1,3);
 }
 // Reeds are modelled with taper, grouped basal shoots and arched blades.
 void reeds(){
   RNG g{555};
   for(int i=0;i<112;i++){
     float x=g.span(-5.3f,5.3f),y=g.span(1.4f,5.8f),z=g.span(-9,-2.7f),bend=g.s()*.85f;
     float width=g.span(.014f,.049f);
     V root(x,-.24f,z);
     auto at=[&](float v){return root+V(v*(bend+.2f*v*sin(6*t+4*x)),v*y,.2f*sin(v*3+x));};
     V c=mix(rgb(0x081c1c),rgb(0x557536),g.r());
     tube(GRASS,10,4,at,c,width,.005f);
     if(i%4==0)loft(GRASS,10,7,[&](float u){
       float r=.079f*powf(clip(4*u*(1-u)),.29f);
       return Vertex{at(.74f+.19f*u),V(.28f,.13f,.08f),V(r)};
     });
     for(int s:{-1,1}){
       float len=g.span(.45f,1.24f);
       grid(GRASS,2,13,[&](float u,float v){
         V p=at(v*len*.74f)+V(s*len*(.15f*v+.93f*v*v),-v*v*y*.26f,.4f*v);
         return Vertex{p+V(u-.5f,0,.5f*sin(PI*u))*(width*3*sqrt(1-v)),c*(.76f+.22f*u),V(u,v,0)};
       });
     }
   }
 }
 float reedX(float y)const{
   return 1.766f+.045f*y+.036f*sin(t*7+y)+push*.115f*(1-cos(1.46f*y))+.031f*y*y;
 }
 void intruder(){
   auto path=[&](float u){float y=-.08f+3.12f*u;return V(reedX(y),y,.20f-.17f*u);};
   loft(STEM,40,12,[&](float u){return Vertex{path(u),rgb(0x73883a),V(.044f-.018f*u)};});
   for(int k=0;k<4;k++){
     float base=.021f+k*.111f;
     grid(STEM,6,30,[&](float u,float v){
       float bend=(k%2?1.f:-1.f)*(.18f+.46f*abs(sin(k*5.83f)));
       bend=abs(bend);
       V p=path(base+.48f*v)+V(v*v*bend+.044f*sin(v*PI),v*(.07f-v*.36f),.25f*sin(7*k)*v-.08f*v);
       return Vertex{p+V(u-.5f,0,.31f*sin(PI*u))*(.143f*sqrt(1-v)*mix(.26f,1.f,ss(0,.19f,v))),rgb(0x688138)*(.87f+.24f*sin(PI*u)+.073f*cos(51*u)),V(u,v,0)};
     });
   }
 }
 V place(V p)const{return pivot+skull*p;}
 void frog(){
  // One continuous muzzle from snout to jaw. The mouth follows a latitude.
  auto muzzle=[&](V q){
    float x=.865f*q.x*(1-.11f*q.y)*(1-.08f*q.z);
    float v=q.y;
    float y=.407f*spow(v,.83f)-.087f*q.z+.053f*q.x*q.x;
    float z=.726f*q.z*(1+.053f*bell(.08f,v+.038f)-.066f*bell(.029f,v+.126f));
    return V(x,y,z);
  };
  globe(HEAD,124,78,[&](V q,float u,float v){
   V p=muzzle(q);
   float m=noise3(q*9);
   V col=mix(rgb(0xdebe76),rgb(0x5c8a2e),ss(-.16f,-.018f,q.y));
   col=mix(col,rgb(0x254432),ss(.11f,.34f,q.y+.11f*m)*ss(.31f,.72f,abs(q.x)));
   col=mix(col,rgb(0x28121d),bell(.046f,q.y+.127f));
   if(q.y>0)col=mix(col,rgb(0x15371f),.76f*ss(.25f,.72f,m));
   return Vertex{place(p),col,q};
  });
  loft(RIM,68,9,[&](float u){
    float a=(u-.5f)*2.8f;
    V q(sin(a)*.994f,-.122f,cos(a)*.994f);
    return Vertex{place(muzzle(q)+V(0,0,.011f)),rgb(0x281625),V(.011f*ss(.54f,.34f,abs(u-.5f)))};
  });
  for(float s:{-1.f,1.f}){
   V ep(s*.486f,.315f,.271f);
   V spot=place(muzzle(V(.246f*s,.317f,.916f)));
   ell(SKIN,spot+skull*V(0,.012f,.001f),V(.065f,.037f,.031f),rgb(0x778c36),skull*rz(-s*.45f),18);
   ell(NOSTRIL,spot+skull*V(0,.021f,.029f),V(.033f,.018f,.011f),rgb(0x141916),skull*rz(-s*.45f),14);
   globe(SKIN,52,26,[&](V q,float u,float v){
     V p=q*V(.319f,.324f,.294f);
     p.x+=s*.038f*(1-q.y);
     V c=mix(rgb(0x202b20),rgb(0x79942a),ss(.028f,.58f,q.y+q.z*.24f));
     return Vertex{place(ep+p),c,p};
   });
   M oblique=ry(s*.185f);
   V socket=ep+V(s*.038f,.039f,.162f);
   V gaze=V(-.09f+.28f*turn,.025f+sin(t*9)*.054f,1);
   M iris=basis(unit(oblique*gaze));
   globe(EYE,64,36,[&](V q,float u,float v){
     return Vertex{place(socket+iris*(q*.232f)),V(1),q};
   });
   // The upper and lower lids follow the curvature of the cornea.
   for(int half:{-1,1})grid(SKIN,64,18,[&](float u,float v){
     float a=u*PI+.005f*sin(u*14);
     float angle=mix((.778f-.834f*blink-(s>0?.32f:0)*ss(.708f,.78f,t)*ss(.99f,.92f,t))*powf(clip(sin(a)),.8f),PI*.56f,v);
     float r=.246f+.012f*bell(.109f,v-.041f);
     V q(cos(a)*cos(angle)*r,half*r*sin(angle),sin(a)*cos(angle)*r);
     V color=mix(rgb(0xa5bd45),rgb(0x243727),ss(.1f,.8f,v));
     if(half<0)color*=.76f;
     color=mix(rgb(0x19211a),color,ss(.006f,.078f,v));
     return Vertex{place(socket+oblique*q),color,q};
   });
   RNG r{unsigned(303+s*17)};
   for(int k=0;k<45;k++){
     V q=unit(V(s*r.span(.41f,1.2f),r.span(-.067f,.28f),r.span(.27f,1)));
     float sz=r.span(.005f,.023f);
     ell(SKIN,place(muzzle(q)),V(sz,sz,.76f*sz),mix(rgb(0x1d512a),rgb(0xd5cf4c),r.r()),skull,8);
   }
  }
  // Throat and a supporting bent arm on each side. Toes stay on the water.
  globe(JAW,68,38,[&](V q,float u,float v){
    V p=q*V(.701f,.684f,.53f+.082f*breath);
    float wrinkle=.019f*sin(39*q.y+2*q.x)*ss(-.14f,-.75f,q.y);
    p.z+=.084f*breath+wrinkle;
    return Vertex{place(V(0,-.475f,-.092f)+p),mix(rgb(0x879542),rgb(0xf0d994),ss(-.08f,.74f,q.z)),q};
  });
  for(float s:{-1.f,1.f}){
    V elbow(s*.75f,.249f,.325f);
    V wrist(s*.581f,.083f,.737f);
    V shoulder=place(V(.405f*s,-.299f,.056f));
    globe(SKIN,44,24,[&](V q,float u,float v){
      V p=V(.82f*s,.158f,-.379f)+V(.369f*q.x,.247f*q.y+.099f*q.z,.612f*q.z);
      return Vertex{p,mix(rgb(0x244527),rgb(0x79952d),ss(-.63f,.61f,q.y)),q};
    });
    loft(SKIN,44,22,[&](float u){
      V p=bez(shoulder,elbow+V(s*.25f,.11f,-.057f),elbow+V(0,-.1f,.12f),wrist,u);
      float r=.062f+.084f*bell(.31f,u-.24f)+.063f*bell(.17f,u-.695f);
      return Vertex{p,mix(rgb(0x426e24),rgb(0x96ad3e),u),V(r,r*.87f,0)};
    });
    ell(SKIN,wrist,V(.112f,.056f,.108f),rgb(0x91a630),{},18);
    for(int k=0;k<4;k++){
      float a=(k-1.5f)*.391f;
      V toe=wrist+V(s*.406f*sin(a),-.081f,.39f*cos(a)-.068f*abs(k-1.5f));
      loft(WEB,13,8,[&](float u){
        V p=bez(wrist,wrist+V(s*.21f*sin(a),-.023f,.22f),toe+V(0,.082f,-.038f),toe,u);
        return Vertex{p,mix(rgb(0xa5b33a),rgb(0xffca59),u),V(.033f-.015f*u)};
      });
      ell(WEB,toe,V(.04f,.028f,.053f),rgb(0xfcb755),ry(a*s),14);
    }
  }
  intruder();
 }
 void pouches(){
   for(float s:{-1.f,1.f}){
     float v=s>0?reach:breath;
     float wobble=s>0?blip:0;
     V anchor=place(V(.676f*s,-.12f,-.168f));
     globe(BAG,128,70,[&](V q,float u,float a){
       float d=noise3(q*5);
       float crease=(.014f*sin(19*q.y+2*d)+.018f*cos(24*q.x+5*d))*(1-v*.83f);
       V p=q*V(.124f+.623f*v,.15f+.572f*v,.144f+.539f*v)*(1+crease*2.3f);
       p.x+=s*(.068f+.578f*v);
       p.y+=.068f+.048f*v+.144f*wobble*q.x-.04f*sq(q.x);
       p.z+=.071f+.044f*wobble;
       p.y*=1+.122f*wobble;
       V w=anchor+skull*p;
       if(s>0){
         float lim=reedX(w.y)-.056f+min(0.f,.234f*(.17f-w.z));
         w.x=smoothMin(w.x,lim,.076f);
       }
       return Vertex{w,V(v,s,d),V(u,a,0)};
     });
   }
 }
 V material(Hit h,int x,int y,float z,V bg){
   auto[p,n,v,c,q,m]=h;
   if(m==GRASS){
     float mist=ss(10.5f,18.f,z),edge=1-abs(dot(v,n));
     return mix(c*(.47f+.43f*clip(n.y))+V(.37f,.17f,.07f)*p4(edge),bg,.11f+.63f*mist);
   }
   if(m==EYE){
     float r=sqrt(q.x*q.x+q.y*q.y),a=atan2f(q.x,q.y);
     float grain=noise3(q*27)+.55f*noise3(q*58);
     float pupil=sq(q.x/.658f)+sq(q.y/.325f)+.22f*abs(q.x*q.y);
     float sun=clip(dot(reflect(-v,n),unit(V(-.43f,.57f,.93f))));
     float spot=clip(dot(reflect(-v,n),unit(V(.56f,.45f,.88f))));
     V iris=mix(rgb(0xfdcb64),rgb(0x963017),ss(.31f,.77f,r));
     iris*=1+.185f*sin(a*73+13*r)+.23f*grain-.44f*ss(.48f,1,grain);
     V eye=mix(rgb(0x080e11),iris,ss(.92f,1.075f,pupil)*ss(.947f,.734f,r));
     eye+=V(.12f,.21f,.23f)*ss(-.28f,.53f,reflect(-v,n).y);
     return eye+V(1,.89f,.78f)*(p64(sun)*1.6f+p256(spot)*1.39f);
   }
   float a=ao(x,y,n,1.f/samples[x+rw*y].w),sh=shade(p,n),grain=noise3(q*48),fine=noise3(q*122);
   float spots=ss(.26f,.69f,noise3(q*12)+.21f*grain);
   if(m==HEAD||m==SKIN){
     c*=1-.31f*spots+.07f*grain+.056f*fine;
     n=unit(n+V(grain*.064f,fine*.054f,0));
   }
   if(m==JAW)c*=1+.044f*grain+.07f*fine;
   float wrap=clip(.23f+dot(n,lamp)*.84f),bounce=clip(.33f-n.y*.21f);
   float back=clip(1-dot(v,n));
   V spec=reflect(-v,n);
   float wet=clip(dot(spec,lamp));
   V secondary=unit(V(.64f,.37f,-.71f));
   V col=c*(V(.27f,.39f,.43f)+V(1.02f,.86f,.52f)*wrap*sh+V(.83f,.35f,.057f)*clip(dot(n,secondary)));
   col+=c*bounce*V(.06f,.18f,.2f);
   col+=V(.32f,.59f,.68f)*p32(clip(dot(spec,unit(V(.64f,.52f,.68f)))))*.32f;
   col+=V(.86f,.86f,.68f)*(p64(wet)*.72f+p16(wet)*.29f)*sh;
   col+=V(.91f,.57f,.23f)*p4(back)*(.22f+.39f*clip(n.y));
   if(m==NOSTRIL||m==RIM)col=c;
   return col*(.65f+.35f*ss(0,.18f,p.y))*a;
 }
 // Absorb separately on front and rear membrane, with the rear trapping red light.
 V membrane(Hit h,int x,int y,float z,V bg,bool rear){
   int at=x/aa+w*(y/aa);
   if(z>depth[at]+.006f)return bg;
   auto[p,n,v,f,q,m]=h;
   if(rear&&control)return bg;
   combined[at]=min(combined[at],z);
   float u=f.y>0?1-q.x:q.x;
   V vein=vessels.sample(u*1023,q.y*511);
   float side=abs(dot(n,v));
   float thickness=(.28f+.82f*sq(1-f.x)+.047f*f.z+.32f*vein.x+.07f*vein.y)/sqrt(.039f+sq(side));
   float wrinkle=noise(u*139,q.y*85);
   float hot=clip(.4f+.5f*n.y-.38f*n.x);
   V filter=rear?V(.62f,1.92f,3.19f):V(.53f,.84f,1.46f);
   V tr=vecexp(-filter*thickness*(1+.068f*wrinkle));
   V tissue=rear?V(1.29f,.34f,.065f):V(.872f,.397f,.127f);
   tissue*=.66f+.38f*hot+.18f*f.x;
   V c=bg*tr+tissue*(V(1)-tr);
   c+=V(.47f,.136f,.026f)*f.x*(rear?.57f:.113f)*(.18f+.82f*ss(.09f,.87f,side));
   c*=V(1)-V(.41f,.79f,.81f)*vein.x;
   c*=1+.031f*wrinkle;
   if(f.y>0)c*=.79f+.21f*ss(.053f,.13f,reedX(p.y)-p.x);
   if(!rear){
     V d=reflect(-v,n);
     c+=V(.78f,.93f,.94f)*(.32f*p4(1-side)+.81f*p64(clip(dot(d,unit(V(-.52f,.72f,.73f)))))+.18f*ss(.44f,.96f,d.y));
   }
   return c;
 }
 void draw(int fi) override{
   t=fi/143.f;
   float call=.61f*ss(.035f,.193f,t)*ss(.346f,.25f,t)+ss(.308f,.54f,t);
   float quit=ss(.655f,.707f,t);
   blip=sin(max(0.f,t-.661f)*117)*expf(-14*max(0.f,t-.668f));
   breath=clip(.035f+.949f*call*ss(.936f,.787f,t)+.018f*sin(t*68)+.019f*sin(t*57));
   reach=clip(mix(breath,.098f+.143f*blip,quit));
   push=1.04f*ss(.846f,1,reach)+.77f*blip;
   turn=ss(.641f,.739f,t)*ss(.984f,.831f,t);
   blink=ss(.647f,.682f,t)*ss(.748f,.69f,t);
   skull=ry(turn*.126f+.031f*sin(t*6))*rx(-.104f*breath+.065f*turn)*rz(-.09f*turn+.041f*blip);
   pivot=V(-.043f*turn,1.011f+.061f*breath+.021f*cos(t*15)-.044f*blink,.13f-.026f*breath);
   view(V(.26f*cos(t*4),1.014f,8.1f),V(0,.81f,.14f),4.68f+.24f*call,V(0,.85f,.48f));
   sun(V(-.64f,1,.47f),V(0,.69f,0),5.12f);
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
     float u=x/float(w),v=y/float(h);
     V d=ray(x,y);
     float dx=d.x-.086f,dy=d.y-.039f,d2=sq(dx)+sq(dy);
     V sky=mix(rgb(0x36495c),rgb(0xffaf57),ss(-.158f,-.018f,-d.y));
     sky+=V(.64f,.32f,.1f)*expf(-66*d2)+V(.86f,.89f,.43f)*ss(.0012f,.00105f,d2);
     sky=mix(sky,rgb(0x284645),ss(-.012f,-.084f,d.y));
     marsh(x,y)=sky*(.93f+.09f*noise(d.x*6,d.y*33));
   }
   clear();reeds();raster<false>();
   resolve(marsh,[&](auto h,int x,int y,float z,V b){return material(h,x,y,z,b);});
   marsh.blur(max(1,w/189),3);
   Frame frame=marsh;
   clear();frog();raster<true>();raster<false>();
   resolve(frame,[&](auto h,int x,int y,float z,V b){return material(h,x,y,z,b);},&depth);
   clear();pouches();combined=depth;
   for(int side:{1,-1}){
     raster<false>(side);
     resolve(frame,[&](auto h,int x,int y,float z,V b){return membrane(h,x,y,z,b,side==1);});
   }
   Frame pond=frame;
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
     V d=ray(x,y);if(d.y>=-.015f)continue;
     float z=-cam.eye.y/d.y;
     if(z>min(24.f,combined[x+y*w]))continue;
     V p=cam.eye+d*z;
     float r=length(p*V(1,0,.88f));
     float wave=fbm(p.x*2+t,p.z*7+t*3,3);
     for(float dt:{t-.02f,t-.31f,t-.67f}){
       if(dt<=0)continue;
       float m=r-.80f-dt*4;
       wave+=sin(36*m)*bell(.29f,m)*ss(0,.14f,dt)*ss(.66f,.34f,dt);
     }
     float horizon=project(V(p.x,.0f,.38f)).y;
     float yy=horizon*2-y+wave*h*.022f;
     V mirror=frame.sample(x+.015f*w*wave,yy);
     V col=mix(rgb(0x082b31),mirror*V(.75f,.81f,.74f),.55f+.29f*wave);
     col+=V(.15f,.26f,.25f)*ss(.1f,1,wave);
     col+=V(1,.65f,.27f)*sq(ss(.46f,1.04f,wave))*(.18f+.82f*bell(.71f,p.x-.48f));
     float under=ss(.66f,1.02f,r);
     float stem=hypotf(p.x-reedX(0),p.z-.2f);
     float hand=hypotf(abs(p.x)-.58f,p.z-1);
     col*=.43f+.57f*under;
     col*=.65f+.35f*ss(.09f,.36f,hand);
     col*=.66f+.34f*ss(.055f,.22f,stem);
     col+=V(.59f,.43f,.13f)*bell(.019f,stem-.097f);
     col+=V(.51f,.55f,.29f)*bell(.022f,hand-.245f);
     pond(x,y)=mix(frame(x,y),col,ss(22,11,z));
   }
   finish(pond,.168f,.83f,.012f,.58f,1.06f);
   pond.write();
 }
};
