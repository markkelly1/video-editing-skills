// Ice forms where the spray meets the cliff. Store the occupation of the
// liquid's air streams at accretion time. Rays gather the fixed grains in depth.
namespace A {
enum Kind {CLIFF=1,FROST,ICE,ICICLE,WATER,SPRAY,LAKE};
constexpr float lip=5.681f;
float plunge(float h){return 1-sat(h/lip);}
float run(float y){return -.39f+.942f*sqrtf(.009f+plunge(y));}
float seal(float x,float y){
 float w=.035f*fractal(2.041f*x,.812f*y,3)+.015f*fractal(x*7.64f,.33f*y,2);
 float f=.782f+.065f*gauss((y-2.84f)/1.36f)-.081f*ease(4.23f,5.7f,y);
 return f-.416f*abs(x)+w*ease(.036f,.58f,abs(x))+.056f*ease(.33f,1.6f,abs(x))*sinf(4.3f*x+y*.74f);
}
float ribs(float x,float y){
 float a=x+.032f*sin(.93f*y+1.7f*x)+.014f*noise(11*x,2*y);
 return .067f*cosf(15.31f*a)+.033f*sinf(37.78f*a+1.46f)+.024f*fractal(31.03f*a,2.219f*y,3)+.02f*noise(17*x,13*y);
}
struct Air {
 // Only allocate depth strips touched by a jet. The grid is in the curving
 // coordinates of the water. Store both capture time and mass for exact seeks.
 static constexpr int W=651,H=696,D=23;
 static constexpr float step=.0084f,layer=.033f;
 struct Cell{unsigned char born=0,mass=0,last=0;};
 struct Depth{Cell slice[D];};
 vector<int> ids;
 vector<Depth> strips;
 int column(int x,int y)const{return x+W*y;}
 void fill(int i,int j,int z,float t,float m,bool last){
   if(i<0||i>=W||j<0||j>=H||z<0||z>=D)return;
   int &ref=ids[column(i,j)];
   if(!ref){ref=strips.size();strips.push_back({});}
   Cell &a=strips[ref].slice[z];
   if(last)a.last=1;
   a.born=uint8_t(clamp(int(196*t+.5f),0,255));
   a.mass=uint8_t(min(255,int(a.mass+254*m)));
 }
 Air():ids(W*H){
   strips.reserve(177000);strips.push_back({});
   for(int id=0;id<57;id++){
     bool last=id<7;
     float side=id%2?1.f:-1.f;
     float x=last?.024f*(id-3):side*(.286f+randf(id,11)*2.088f);
     float travel=.055f+.225f*randf(id,7);
     float pulse=last?2.734f+.636f*randf(id,4):randf(id,61)*lip;
     float size=last?.081f+.054f*randf(id,39):.016f+.101f*sq(randf(id,42));
     float zeta=last?(.077f+.173f*randf(id,3)):(.022f+.327f*randf(id,37));
     float start=last?.525f:seal(x,pulse)-travel*sqrtf(plunge(pulse));
     for(int j=0;j<H;j++){
       float y=j*step,h=lip-y;
       float bend=(last?.087f:.167f)*sinf(2.28f*h+7.43f*x)+(.048f+.038f*side)*fractal(4.88f*x+1.01f*h,id+3.1f,3);
       float centre=x+bend+.027f*noise(7.51f*h,id*3)+.012f*noise(17*h,id*3);
       float z=zeta+.054f*noise(y*2.41f,id+4);
       float temp=last?.881f+.02f*signedf(id,37):seal(centre,y);
       float depth=last?lip-25.2f*sq(max(0.f,temp-start)):lip-lip*sq(sat((temp-start)/travel));
       float vein=last?ease(depth-.154f,depth+.095f,y):ease(depth-.15f,depth+.13f,y);
       if(vein<=0)continue;
       float puff=gauss((y-pulse)/(.214f+.33f*randf(id,18)));
       float r=size*(.42f+.96f*puff+.226f*noise(y*3.11f,id)+.113f*noise(y*18.04f,id));
       int extent=int(1.5f*r/step+1);
       int ix=W/2+int(centre/step);
       for(int i=ix-extent;i<=ix+extent;i++){
         float xx=(i-W/2)*step;
         float capture=last?temp:seal(xx,y);
         float occ=last?ease(.622f,.738f,capture):.17f+.803f*gauss((capture-start-travel*sqrtf(plunge(y)))/.153f);
         float head=last?(.36f+.64f*puff):(.45f+.55f*puff);
         float shear=.9f+.16f*noise(.22f*i,.23f*j);
         int z0=int((z-r*1.53f+.232f)/layer),z1=int((z+r*1.53f+.232f)/layer);
         for(int k=z0;k<=z1;k++){
            float d=(sq(xx-centre)+sq(k*layer-.232f-z))/sq(max(.001f,r*shear));
            if(d>2.25f)continue;
            float salt=randf(j*23040+k,i);
            float m=vein*head*occ*(last?.82f:.613f)*ease(2.25f,.016f,d)*(.14f+.87f*salt*salt+.27f*noise(.36f*i+k,.55f*j));
            if(m>.001f)fill(i,j,k,capture,m,last);
         }
       }
     }
   }
 }
 // Large trapped bubbles appear as individual refracting lenses. A thin
 // sheet just behind each flute bends them less than the deeper plumes.
 V lenses(V p,V d,float t,V base,float fog)const{
   if(control||abs(p.x)>2.627f||p.y<.18f||p.y>5.49f)return base;
   V v=mix(V(0,0,-1),d,.57f);
   V q=p+v*((run(p.y)+.413f-p.z)/v.z);
   const float step=.063f;
   int i=int(floorf(q.x/step)),j=int(floorf(q.y/step));
   int id=(i+60)+j*343;
   if(randf(id,71)>.093f+.748f*fog)return base;
   float time=.83f-.41f*abs((i+.5f)*step);
   if(t<time)return base;
   V c=V((i+.5f+.214f*signedf(id,51))*step,(j+.5f+.21f*signedf(id,21))*step,q.z);
   float radius=.0037f+.0133f*sq(randf(id,48));
   V diff=q-c;
   V foot=diff-v*dot(diff,v)/len2(v);
   float k=len2(foot)/sq(radius);if(k>=1)return base;
   V n=foot/radius-unit(v)*sqrtf(1-k);
   float hl=shine(dot(n,unit(V(-.48,.62,.712))))+shine(dot(n,unit(V(.32,-.76,.516))));
   V col=mix(base,rgb(0x043c58),.375f+.56f*sq(k))+V(1.167f,1.417f,1.611f)*hl+V(.26f,.451f,.59f)*sat(1.18f-n.z);
   return mix(base,col,ease(time,time+.021f,t)*ease(1,.811f,k));
 }
 float gather(V p,V dir,float t,float origin)const{
   if(abs(p.x)>2.693f||p.y<.025f||p.y>5.815f)return 0;
   V q=p+dir*((run(p.y)+.495f-origin)/dir.z);
   V v=dir*(-layer/dir.z);
   float mass=0;
   int phase=int(t*196+.5f);
   for(int k=D-1;k>=0;k--,q+=v){
     int i=W/2+int(q.x/step+.5f),j=int(q.y/step+.5f);
     if(i<0||i>=W||j<0||j>=H)continue;
     int r=ids[column(i,j)];
     if(!r)continue;
     Cell a=strips[r].slice[k];if(!a.mass)continue;
     if(a.last){
       float front=lip-25.2f*sq(max(0.f,t-.525f));
       float settled=ease(a.born-3,a.born+3,phase);
       mass+=a.mass*mix(.006f*ease(front-.289f,front+.105f,q.y+.18f*sinf(33*q.x)+.248f*sinf(13*q.x+3*q.z)),control?0.f:.0044f+.00025f*k,settled);
       continue;
     }
     if(control||a.born>phase)continue;
     mass+=a.mass*(.0044f+.00025f*k)*(a.last?1.f:sat((phase-a.born+.25f)/5.f));
   }
   return 1-expf(-mass);
 }
};
struct Cataract{
 Air &air; float t,drive,flow;
 Camera cam;
 Scene s;
 Cataract(Air&a,float time):air(a),t(time){
   drive=ease(.055f,1.082f,t)*.79f+t*.21f;
   flow=1-ease(.09f,.836f,t);
   cam.look(V(-1.893f+2.263f*drive,1.41f+1.81f*drive,11.49f-7.29f*drive),V(.06f,2.783f+.214f*drive,.63f),58.41f-8.72f*drive,-.023f+.051f*drive);
   s.tris.reserve(344000);
 }
 void ledges(){
   auto boulder=[&](int id,V p,V dims){
     auto shape=[&](float u,float v){
       float a=tau*u,b=pi*(v-.5f);
       V q=V(powSign(cosf(a)*cosf(b),.58f),powSign(sinf(b),.564f),powSign(sinf(a)*cosf(b),.571f));
       V f=q*(1+.177f*f3(q*2.067f+X*id,3));
       return p+dims*V(f.x+f.y*.073f,f.y+.174f*f.x+.056f*f.z,f.z);
     };
     mesh(s,15,11,shape,[&](float,float v){return Ink(v>.761f?0xf8fcff:0x52454a,v>.761f?FROST:CLIFF);});
   };
   mesh(s,191,109,[&](float u,float v){
     float x=(u-.5f)*18, y=-.8f+v*(6.314f+.848f*ease(1.61f,3.8f,abs(x))*(1+noise(x*.78f,.62f)));
     float z=mix(-1.801f,.03f,ease(1.23f,3.774f,abs(x)))+.467f*fractal(x*1.723f,y*.867f)+.31f*noise(x*6,y*.331f)+.221f*noise(x*.387f,y*3.457f);
     return V(x,y,z);
   },[](float,float v){return Ink(0x5b586c,v>.982f?FROST:CLIFF);},false);
   for(int i=0;i<115;i++){
      float x=(2.53f+4.21f*randf(i,1))*(i%2?1:-1),y=-.167f+5.898f*randf(i,3);
      float z=.37f*randf(i,14)+.17f*(abs(x)-2.62f);
      boulder(i,{x,y,z},{.328f+.714f*randf(i,6),.268f+.81f*randf(i,7),.18f+.62f*randf(i,9)});
   }
   for(int i=0;i<66;i++){
      float x=signedf(i,49)*7.73f,z=1.996f+2.91f*randf(i,60);
      float r=.063f+.513f*sq(randf(i,74));
      boulder(i+300,{x,-.163f-r*.49f,z},{r*1.53f,r*(.73f+.66f*randf(i,5)),r*1.38f});
   }
   s.quad({-12,-.084f,-4},{12,-.084f,-4},{12,-.084f,7},{-12,-.084f,7},Ink(0x0098bc,LAKE));
 }
 void curtain(){
   // The cold shell grows forward across each fixed fluting as the spray
   // reaches it. Long breaks between the ribs still expose moving threads.
   mesh(s,392,146,[&](float u,float v){
     float x=(u-.5f)*5.54f,y=v*(lip+.046f+.116f*noise(x*6.716f,3))-.064f*(1-v);
     float since=t-seal(x,y);
     float face=ease(-.088f,.053f,since), age=ease(-.018f,.29f,since);
     float r=.489f+.29f*age+ribs(x,y)+.093f*noise(3.367f*x,1.43f*y);
     return V(x,y,run(y)+mix(-.48f,r,face)-.193f*ease(4.91f,5.716f,y));
   },[](float,float){return Ink(0x0883af,ICE);},false);
   // Snow cornice grows with the freezing lip and supports the hanging spires.
   for(int sign:{-1,1}){
      mesh(s,31,113,[&](float u,float v){
         float x0=sign*(.079f+4.177f*v),x=abs(x0);
         float slope=seal(x0,lip);
         float g=ease(-.147f,.054f,t-slope);
         float y=lip-.103f+.063f*fractal(3*x,sign,3)+.331f*ease(2.17f,4.36f,x);
         float a=u*tau;
         float height=.297f+.086f*noise(x0*4.92f,5.3f);
         return V(x0,y+height*powSign(sinf(a),.66f)*g,-.627f+g*(.797f+1.212f*powSign(cosf(a),.71f)+.161f*noise(x*1.72f,8)));
      },[](float u,float){return Ink(0x9bcde3,u>.017f&&u<.48f?FROST:ICICLE);});
   }
   for(int i=0;i<175;i++){
     float x=signedf(i,5)*3.16f,top=lip+.017f*randf(i,4);
     float grow=ease(.032f,.409f,t-seal(x,top));
     float height=(.156f+2.646f*sq(randf(i,15)))*grow;
     if(height<.018f)continue;
     float radius=(.016f+.075f*randf(i,17))*(.36f+.74f*grow);
     float z=.024f+.914f*randf(i,71);
     mesh(s,9,9,[&](float u,float v){
       float a=u*tau,h=top-.109f+.063f*fractal(3*abs(x),x>0?1:-1,3)+.331f*ease(2.17f,4.36f,abs(x))-height*v;
       float r=radius*(1.034f-.49f*v-.53f*fourth(v))*(1+.176f*noise(x*40,h*14));
       return V(x+.034f*v*noise(17*i,h)+r*cosf(a),h,z+r*sinf(a)+.201f*sqrtf(plunge(h)));
     },[](float,float){return Ink(0xb2ffff,ICICLE);});
   }
   for(int i=0;i<75;i++){
     float x=2.59f*signedf(i,9);
     float r=.074f+.241f*randf(i,21);
     float h=(.139f+.761f*randf(i,28))*ease(-.025f,.277f,t-seal(x,.29f));
     if(h<.02f)continue;
     mesh(s,9,9,[&](float u,float v){
       float a=u*tau,b=v*pi*.5f;
       return V(x, -.096f+h*sinf(b),1.072f+.021f*i/3)+r*cosf(b)*xz(a)*(1+.278f*noise(u*8,v*7))+.233f*r*v*Y*noise(7*v,i);
     },[](float,float){return Ink(0x9cebf1,ICICLE);});
   }
 }
 void cascade(){
   for(int i=0;i<123;i++){
     float a=3.85f*(i/122.f-.5f);
     if(t-seal(a,3.07f)>.19f)continue;
     float co=randf(i,232);
     float speed=3.28f+.916f*co,phase=.363f*randf(i,28)+t*speed;
     float offset=.227f*co-.148f;
     float thick=.024f+.074f*sq(randf(i,18));
     mesh(s,5,68,[&](float u,float v){
       float y=lip*(1-v)-v*.146f+(.048f*noise(a*18,phase*4)+.083f*noise(a*6,phase*6))*ease(.151f,0,v);
       float path=sqrtf(v+.035f)-phase;
       float n=noise(i+7.212f*path,path*19.43f),n1=noise(i,43*path);
       float x=a*(1+.071f*v)+v*(.117f*n+.058f*n1);
       float z=run(y)+offset+(.016f+.134f*v)*noise(8+2*i,18*path)+.091f*v;
       float f=thick*(.76f+.261f*n+.441f*v)*(.322f+.764f*ease(.068f,-.037f,t-seal(x,y)));
       return V(x+f*cosf(tau*u),y,z+f*.76f*sinf(tau*u));
     },[&](float,float){return Ink(V(co,randf(i,19),0),WATER);});
   }
   for(int i=0;i<7876;i++){
     float a=signedf(i,20)*(1.736f+.381f*randf(i,81));
     float u=fract(randf(i,8)+t*(2.511f+2.27f*randf(i,18)));
     float y=lip-(lip+.24f)*u*u;
     float z=run(y)+(.022f+.598f*u)*randf(i,21);
     float x=a+.26f*sq(u)*signedf(i,23);
     float g=ease(.052f,-.038f,t-seal(x,y));
     if(i%3==0){
        y=.027f+(.99f+.48f*signedf(i,31))*4*u*(1-u);
        z=run(0)+.27f+1.59f*u*randf(i,53);
        g=ease(.093f,-.09f,t-seal(x,y));
     }
     float r=(.0023f+.011f*sq(randf(i,71)))*g;
     if(r<.0009f)continue;
     V p(x,y,z);
     float h=(i%3==0?1.281f:1.375f+1.964f*u)*r;
     s.oval(p,X*r,Y*h*.67f,Z*r,Ink(0xd5fcff,SPRAY),3,2);
   }
 }
 V sky(V d)const{
   float c=fractal(d.x*7.216f,d.y*19.31f,4);
   return mix(rgb(0xffd99f),rgb(0xb4d4ee),ease(.18f,.63f,d.y+.087f*c))+V(.24f,.19f,.07f)*gauss((d.x-.258f)/.16f);
 }
 V surface(Pixel a,const Raster&)const{
   V p=a.p,n=a.n;
   float x=p.x,y=p.y,z=p.z;
   int k=a.ink.mat;
   float light=sat(a.nd)*a.l;
   if(k==SPRAY)return V(.81f,.984f,1.194f)*(.7f+.576f*a.l);
   if(k==FROST||k==CLIFF){
     float chips=.511f*f3(p*V(11.7f,4.1f,5.317f),3)+.296f*f3(p*38.17f,3);
     float bands=.576f*noise(4*x+1.24f*y,17*y+z)+.59f*chips;
     float snow=k==FROST?1:ease(.21f,.816f,n.y+.319f*bands);
     V c=mix(rgb(0x101b2d),rgb(0x6a4958),sat(.38f+.434f*chips+.37f*bands));
     V m=mix(c,rgb(0xe5f7ff),snow);
     return m*(V(.57,.712,.824)*(.796f+.22f*n.y+.11f*bands)+V(.99,.742,.426)*light)*(1-.571f*a.ao);
   }
   if(k==LAKE){
     float d=rad(x,z-.426f);
     float u=fractal(x*7.32f+t*2.3f,z*28.1f-t*6.3f,3);
     float pulse=sinf(d*23-91*t+u)*flow;
     float roil=ease(2.21f,.471f,d+.36f*u)*flow;
     return mix(rgb(0x10354f),rgb(0x80c6e0),sat(.137f+.741f*gauss(x/2.323f)+.39f*u+.21f*pulse))+V(.77f,.784f,.717f)*roil;
   }
   if(k==WATER){
     float fall=sqrtf(plunge(y)+.035f)-t*(3.28f+.916f*a.ink.color.x);
     float surf=noise(x*38+2*z,fall*26)+.51f*noise(x*107+9*z,fall*74.3f);
     float froth=fractal(x*39+z*3,(sqrtf(plunge(y)+.031f)-3.77f*t)*18,3);
     float n1=.219f*a.ink.color.x+.094f*a.ink.color.y+.121f*a.nv+.212f*surf+.17f*plunge(y)+.19f+.173f*froth+.18f*ease(1.047f,.173f,y);
     V c=mix(rgb(0x116184),rgb(0xe0ffff),sat(n1));
     return c+V(.528,.311,.194)*(.234f+.77f*light)*ease(.361f,.806f,n1);
   }
   float jitter=noise(x*91.73f+6*z,y*9.47f)+.377f*noise(197*x,53.7f*y);
   float rough=.019f*jitter;
   n=unit(n+V(.034f*jitter,rough,.022f*jitter));
   V rd=reflect(a.ray,n), vt=unit(a.ray*.714f-n*.286f);
   float rim=1-a.nv;
   float refl=ease(.19f,.96f,rd.y)+.341f*ease(.15f,.841f,rd.z);
   float caustic=.557f+.384f*noise(6.21f*x-1.832f*z, .81f*y)+.211f*jitter;
   float stripes=.183f*fractal(34*x+2*z,1.4f*y,2);
   float flash=gauss((rd.x+.517f)/.161f)*ease(-.12f,.331f,rd.y);
   float shard=gauss((rd.x-.471f)/.059f)*ease(-.82f,.1f,rd.y);
   float fresnel=.046f+.932f*fourth(rim);
   V tint=mix(rgb(0x012853),rgb(0x00adc3),sat(.13f+caustic*.76f+stripes));
   float open=ease(.023f,-.068f,t-(.791f-.416f*abs(x)));
   float fog=gather(p,vt);
   V c=mix(tint,V(1.031f,1.179f,1.22f),fog);
   if(k==ICICLE)c=mix(c,V(.39,.711,.844),.47f);
   c=mix(c,rgb(0x8bceee),open*.717f);
   V col=c*(.707f+.214f*n.y+.15f*a.l+.112f*light)+V(.176f,.259f,.398f)*(refl*fresnel+.312f*rim);
   col+=V(.99f,.78f,.512f)*flash*(.388f+.662f*fresnel)+V(.57f,.901f,1.12f)*shard*(.311f+.416f*fresnel);
   col+=V(.72f,.864f,.946f)*(.28f+.55f*light)*ease(.683f,.941f,abs(n.y)+rough*8);
   return air.lenses(p,vt,t,col*(1-.239f*a.ao),fog);
 }
 float gather(V p,V vt)const{
   float o=air.gather(p,vt,t,p.z);
   float grit=n3(p*V(96,63,87));
   return sat(o*(.908f+.242f*grit)+.156f*ease(.619f,.819f,grit));
 }
 Frame print(int w,int h){
   ledges();curtain();cascade();
   Sun light{unit(V(-.745,.818,.223)),{0,2.8,.59},14,1304,.009f};
   Negative film(w,h,2);film.expose(s,cam,light,*this,.091f);
   film.focus(cam.focus,4.617f,.093f);
   return film.print(.18f,.146f,.007f,.679f,.012f);
 }
};
Frame shoot(int w,int h,float t,int){static Air air; Cataract shot(air,t);return shot.print(w,h);}
}
