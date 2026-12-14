#pragma once
#include "grain.hpp"
namespace kitchen::thunder {
struct Service:Counter{
 const Spill::State& state;
 Frame kettle;
 V lacquer=rgb(0xaf1d12),inside=rgb(0x332321),copper=rgb(0xff9652),linen=rgb(0x15404a),pine=rgb(0x443029);
 Service(Lens&s):Counter(s),state(moment(s.f)),kettle(pan(f)){}
 void setup(){
    float close=S(1,36,f)*(1-S(49,78,f));
    float chase=S(48,85,f),end=S(82,140,f);
    V wide=mix(V(-73,139,-7),V(29,85,8),chase);
    wide=mix(wide,V(73,30,23),end);
    V subject=state[0].p;
    V hero=mix(V(-41.5f,135.9f,18),subject,S(49,56,f));
    V aim=mix(wide,hero+Y*1.8f,close);
    float radius=369+162*chase-76*end;
    radius=mix(radius,131.f,close);
    V ray=unit(V(.66f-.43f*chase-.21f*end+.16f*close,.4f-.17f*close-.035f*chase+.38f*end-.86f*window(13,38,50,75,f),.86f+.18f*chase));
    float focal=62+11*close-12*chase+3*end;
    V eye=aim+ray*radius;
    s.camera(eye,aim,focal);
    s.focus=radius-22*(1-close)*(1-chase)-6*end;
    s.focus=mix(s.focus,dot(eye-subject,ray),window(23,43,69,80,f));
    s.aperture=99+5*close;s.keep=24-18*close+13*chase;
    s.maxdisc=21+2*close;
    if(getenv("CAM_TRACE")){
      V p=s.cam.screen(subject);
      fprintf(stderr,"f %3.0f hero %.2f %.2f   width %.1f\n",f,p.x/s.W,p.y/s.H,radius*36/focal);
    }
 }
 // Closed torus parametrisation keeps the rim continuous in macro.
 void hoop(V center,float radius,float wire,V color,Material mat,int n=84,int sides=8){
    s.grid(n,sides,mat,[&](float u,float v){
      float r=radius+wire*cs(tau*v);
      return Point(center+V(r*cs(tau*u),wire*sn(tau*v),r*sn(tau*u)),color,u*tau*radius,v*tau*wire);
    },true,true);
 }
 void saucepan(){
    Local local(s,kettle);
    lathe({},147,33,lacquer,GEM,[&](float t){
      float a=pi*.5f*S(0,.32f,t);
      return V(R+1.48f-8.2f*(1-sn(a)),8.2f*(1-cs(a))+lin(.31f,1,t)*(H-8.2f));
    });
    lathe({},132,24,inside,TIN,[&](float t){
       float r=R*sat(t/.23f),y=1.7f+lin(.22f,1,t)*(H-1.7f);
       return V(r,y);
    });
    drum({0,1.1f,0},R-5,2.3f,soot,STEEL);
    hoop({0,H,0},R+.97f,1.75f,brass,METAL,152,12);
    hoop({0,H-4.3f,0},R+1.34f,.61f,ivory,GLASS,131,8);
    hoop({0,H-6.5f,0},R+1.34f,.37f,brass,METAL,131,7);
    hoop({0,12,0},R+1.4f,.51f,brass,METAL,131,7);
    for(int j=0;j<2;j++){
       float side=j==0?-1:1;
       float a=.37f*side;
       V n={-cs(a),0,sn(a)};
       s.egg(n*(R+1.8f)+Y*43,{3.1f,3.7f,4},brass,METAL,18,11);
       s.egg(n*(R-.4f)+Y*43,{1.3f,3.24f,3.4f},steel,STEEL,18,10);
       s.arc(n*(R+1.5f)+Y*43,n*(R+14)+Y*43,{-62,43,side*3},{-83,42,0},3.1f,copper,METAL,21,9);
    }
    s.tube(35,29,WOOD,pine,[&](float u){return V(-74-172*u,42+11*u,0);},[&](float t){return 8.2f+1.2f*cs(tau*t)+.7f*sn(9*t);});
    s.stick({-70,42,0},{-82,42.6f,0},10,copper,METAL,27);
    s.stick({-84,42.7f,0},{-86,42.9f,0},9.8f,brass,METAL,21);
    // Two opposing ears reinforce the rolled edge.
    for(float sign:{-1.f,1.f}){
      s.egg({0,50,sign*(R+1.3f)},{5.7f,5.7f,1.27f},copper,METAL,31,18);
      s.egg({0,50,sign*(R+2)},{3.23f,3.23f,1.67f},brass,METAL,23,14);
    }
 }
 void cover(){
    if(f>47)return;
    Local local(s,lid(f));
    for(int side=0;side<2;side++){
       lathe({},146,36,side?copper:lacquer,side?METAL:GEM,[&](float v){
          return V((61.43f-side*1.34f)*sn(v*pi*.5f),(.68f+(32-side*1.21f)*cs(v*pi*.5f)));
       });
    }
    hoop({0,1.1f,0},61.12f,.97f,brass,METAL,142,8);
    hoop({0,5.6f,0},60.61f,.81f,ivory,GLASS,142,8);
    hoop({0,8.11f,0},59.71f,.55f,brass,METAL,142,8);
    hoop({0,27.95f,0},31.13f,.81f,copper,METAL,91,9);
    drum({0,34,0},11.3f,3.9f,brass,METAL,69);
    lathe({},65,29,pine,WOOD,[&](float v){return V(5.1f+7.2f*S(.08f,.74f,v)-12.3f*S(.8f,1,v),33.2f+15.21f*v);});
    hoop({0,42,0},10.5f,.6f,brass,METAL,64,9);
    s.egg({0,48,0},{4,1.81f,4},brass,METAL,25,14);
 }
 void cutlery(Frame frame,bool fork){
    Local local(s,frame);
    auto handle=[&](float t){
      return V(0,3.32f+.79f*sn(pi*t)+3.81f*S(.71f,1,t),77-118*t);
    };
    s.grid(25,43,STEEL,[&](float u,float v){
       float w=(3.7f+2.61f*cs(v*pi*.96f)+1.8f*g(v,.06f,.08f))*S(0,.03f,v);
       return Point(handle(v)+V(w*sn(tau*u),1.72f*cs(tau*u),0),steel,v*123,u*23);
    },true);
    for(float k:{.11f,.16f,.65f}){
       V h=handle(k);
       s.egg(h,{3.97f+2.67f*cs(k*pi),2.15f,1.21f},brass,METAL,22,9);
    }
    if(fork){
      for(float side:{-1.5f,-.5f,.5f,1.5f}){
        float w=side*4.6f;
        s.arc(handle(1),{w,8,-48},{w,4,-63},{w,7,-87},[](float t){return 1.67f*(1-.91f*high(t));},steel,STEEL,24,9);
      }
      s.egg({0,6.64f,-49},{8.5f,1.27f,8.3f},steel,STEEL,22,14);
    }else{
       s.grid(25,37,STEEL,[&](float u,float v){
         float w=(4+5*S(0,.42f,v))*(1-S(.87f,1,v));
         V p={-w*.37f+w*sn(tau*u),7-1.72f*v+.83f*cs(tau*u),-39-58*v};
         return Point(p,steel,v*58,u*28);
       },true);
    }
 }
 void aperitif(){
    // Cut crystal tumbler, juice and a wheel of blood orange.
    V base={115,1,-146};
    Local drink(s,pose(base,.19f));
    s.grid(120,28,POOL,[&](float u,float v){
      float a=tau*u;
      float r=25+7*v+1.51f*sn(20*a)*window(.046f,.17f,.58f,.67f,v);
      return Point({r*cs(a),92*v,r*sn(a)},rgb(0xef6425),a,v);
    },true);
    hoop({0,92,0},32,.92f,ivory,MIRROR,112,8);
    hoop({0,3,0},25.4f,2.1f,steel,MIRROR,116,8);
    drum({0,62,0},29.4f,2,rgb(0xd6490e),GEM,81);
    for(int j=0;j<29;j++){
       float a=tau*noise(j,318),t=.39f+.49f*noise(j,642),r=25.6f+7*t;
       V p={r*cs(a),92*t,r*sn(a)};
       s.egg(p,{.9f,1.29f,.91f},steel,MIRROR,9,5);
    }
    Local fruit(s,pose({23,92,20},-.27f,1.31f,.13f));
    drum({},22.7f,4.4f,rgb(0xf07711),WAX);
    drum({0,.17f,0},21.5f,4.83f,rgb(0xffdfa2),WAX);
    for(int i=0;i<9;i++){
       for(float a:{.44f,-4.89f})s.grid(12,4,WAX,[&](float u,float v){
          float d=(tau/9)*(i+.039f+.91f*u),r=2+17*v;
          return Point({r*cs(d),a,r*sn(d)},rgb(0xe45a17),v,u);
       });
    }
 }
 void table(){

    s.grid(34,38,CLOTH,[&](float u,float v){
      V p={(u-.5f)*1100,-.11f,(v-.5f)*880};
      return Point(p,linen,p.x,p.z);
    });
    plate(dish,plateRadius,rgb(0xf2ede3));
    drum(dish-Y*.34f,64,7.74f,rgb(0xe5dccb),BOWL);
    hoop(dish+Y*8.13f,88.12f,.46f,tea,TINT,154,8);
    // A pressed, double-hemmed napkin under the left fork.
    Frame cloth=pose(dish+V(-121,-6,11),-.13f);
    {
      Local local(s,cloth);
      s.grid(38,47,TEXTILE,[&](float u,float v){
        float x=(u-.5f)*49,z=(v-.5f)*178;
        float y=1+.39f*sn(7*v+2*u)+.67f*cs(19*u+.4f*sn(v*4));
        return Point({x,y,z},rgb(0xd5792d),x,z);
      });
      for(float x:{-21.f,21.f})s.tube(32,7,THREAD,brass,[&](float t){
        return V(x,1.91f+.28f*cs(t*7),178*(t-.5f));
      },.29f);
    }
    cutlery(cloth,true);
    cutlery(pose(dish+V(119,-8,5),.053f),false);
    // Chilled aperitif and grinder, just beyond the plate.
    aperitif();
    {
       V p={194,0,-156};
       float h=112;
       lathe(p,76,53,pine,WOOD,[&](float t){
         float r=13+7*g(t,.13f,.23f)+4*g(t,.7f,.11f)-6*g(t,.54f,.19f);
         return V(r,h*t);
       });
       for(float a:{.06f,.69f,.88f})hoop(p+Y*(a*h),a<.1f?19.5f:a<.72f?16.2f:14.4f,1.41f,brass,METAL);
       s.egg(p+Y*h,{22,24,22},pine,WOOD,38,23);
       drum(p+Y*(h+27),5,6,brass,METAL);
    }
    s.block({0,132,-366},{620,290,20},rgb(0x193037),WALL);
    s.block({-510,132,0},{16,311,365},rgb(0x193037),WALL);
    for(int j=0;j<9;j++){
       V lamp={-477.2f,166+36*sn(j*.71f),-331.f+j*63};
       s.stick(lamp+Y*46,lamp+Y*8,1.61f,brass,METAL,9);
       s.egg(lamp,{11.4f,15.6f,11.4f},ivory,FLAME,17,12);
       s.egg(lamp+Y*11,{17,6,17},brass,METAL,17,9);
    }
    for(int j=-5;j<=5;j++){
       s.block({84.f*j,139,-343},{1.24f,206,1.84f},brass,METAL);
       s.block({84.f*j+18,143,-341},{9,119,3},rgb(0xbaa478),LAMP);
    }
 }
 vector<int> owner;
 vector<float> shadeMap=vector<float>(320*320,1);
 void contact(const Kernel& k){
    float d=k.p.y-plateHeight(k.p);
    float rate=.71f*S(2.57f*k.size,k.size,d);
    if(rate<=0)return;
    float cx=k.p.x-dish.x+160,cz=k.p.z-dish.z+160;
    for(int y=max(0,int(cz)-19);y<min(320,int(cz)+20);y++)
     for(int x=max(0,int(cx)-19);x<min(320,int(cx)+20);x++){
        float dist=sq(x-cx)+sq(y-cz);
        shadeMap[y*320+x]*=1-rate*expf(-dist/sq(.86f*k.size));
     }
 }
 float ground(V p){
    float x=p.x-dish.x+160,z=p.z-dish.z+160;
    if(x<0||z<0||x>318||z>318)return 1;
    int j=int(z)*320+int(x);float u=frac(x),v=frac(z);
    return mix(mix(shadeMap[j],shadeMap[j+1],u),mix(shadeMap[j+320],shadeMap[j+321],u),v);
 }
 void food(){
    Stage crumb(1,1,1,f/143,'d');
    s.verts.reserve(275000);s.tri.reserve(494000);
    owner.reserve(492000);
    owner.resize(s.tri.size(),-1);
    for(int i=0;i<Spill::N;i++){
       Puff(i,f).emit(s,crumb,state[i]);
       owner.resize(s.tri.size(),i);
       contact(state[i]);
    }
 }
 // Short shutter. The velocity of each visible point includes the piece's
 // spin, so rolling kernels leave a different trace from the falling ones.
 void shutter(){
   if(f<55)return;
   int w=s.w,h=s.h;
   vector<V> sum(w*h);
   vector<float> weight(w*h);
   View camera=s.cam;camera.lens/=s.ss;camera.w2/=s.ss;camera.h2/=s.ss;
   for(int y=1;y<h-1;y++)for(int x=1;x<w-1;x++){
      int i=y*w+x;
      auto& hit=s.hits[(y*s.ss)*s.W+x*s.ss];
      if(hit.t<0||owner[hit.t]<0)continue;
      auto& b=state[owner[hit.t]];
      V p=camera.f(V((x+.5f-w*.5f)/camera.lens,(h*.5f-y-.5f)/camera.lens,-1)/hit.depth);
      float follow=owner[hit.t]?0:.93f*window(51,55,61,71,f);
      V v=b.v*(1-follow)+cross(b.w,p-b.p)*(.87f-.62f*follow);
      V dp=camera.screen(p+v*.117f)-camera.screen(p-v*.117f);
      if(abs(dp.x)+abs(dp.y)<.94f)continue;
      for(int step=-4;step<=4;step++){
        float u=x+step*.125f*dp.x,r=y+step*.125f*dp.y;
        if(u<0||r<0||u>=w-1||r>=h-1)continue;
        int a=int(u),b=int(r);u-=a;r-=b;
        for(int j=0;j<4;j++){
           int k=(b+(j>>1))*w+a+(j&1);
           if(s.z[k]>s.z[i]*1.047f)continue;
           float tap=((j&1)?u:1-u)*((j&2)?r:1-r);
           sum[k]+=s.color[i]*tap;weight[k]+=tap;
        }
      }
   }
   for(int i=0;i<w*h;i++)if(weight[i]>.005f)
      s.color[i]=mix(s.color[i],sum[i]/weight[i],.92f*sat(weight[i]/9));
 }
 V tone(Surface a,int x,int y){
   V n=a.n,p=a.p,v=a.view,d=unit(s.light.f.p-p);
   float nd=dot(n,d),nv=sat(dot(n,v)),fr=high(1-nv);
   float sh=s.visible(p,n,nd);
   float zone=p.x+.47f*p.z-.76f*p.y;
   float strip=1-.68f*g(zone,-45,13)-.74f*g(zone,183,21);
   if(a.mat==KERNEL){
      float pores=fbm(a.u*1.61f,a.v*1.61f);
      float rind=fbm(a.u*4.5f+7,a.v*4.5f);
      float fine=.075f*pores+.046f*rind;
      float cavity=1-sat(a.c.z/214.f);
      a.c*=1+fine;
      a.c=mix(a.c,rgb(0xbc7229),.69f*S(.51f,1,pores)*cavity);
      float ao=s.obscurance(p,n,x,y);
      float side=sat((nd+.44f)/1.44f);
      V indirect=mix(V(.441f,.276f,.116f),s.sky,sat(.47f+.53f*n.y))*(ao*ao);
      V cream=V(1,.64f,.267f)*((.26f+.18f*fr)*sh*sq(sat(-nd+.36f)));
      V lit=s.key*(sh*side*strip*(.67f+.33f*ao));
      V rim=s.rim*sq(sat(dot(n,s.rimDir)))*ao;
      return albedo(a.c)*(indirect+lit+rim+cream)+s.key*(.055f*sh*p16(sat(dot(n,unit(d+v)))));
   }
   if(a.mat==SEED){
      float stria=fbm(a.u*3,a.v*.43f);
      a.c*=1+.097f*stria;
      V r=reflect(v,n);
      float glint=p32(sat(dot(r,unit(V(-.36f,.52f,.72f)))))*.72f;
      return s.shade(a,x,y,.73f,.26f,.24f)+albedo(a.c)*V(.33f,.17f,.016f)+warm*(.22f*fr)+K*glint;
   }
   if(a.mat==METAL||a.mat==STEEL){
      V c=softbox(n,v,a.c,a.mat==STEEL?.048f:.033f,fnoise(a.u*.64f,a.v*6.73f));
      return c*(.39f+.61f*sh)+albedo(a.c)*(.081f+.19f*sat(nd)*sh);
   }
   if(a.mat==GEM||a.mat==GLASS||a.mat==TIN){
      float speckle=fnoise(a.u*2.81f,a.v*1.43f);
      a.c*=1+.079f*speckle;
      float line=window(.83f,.97f,.99f,1.08f,speckle);
      a.c=mix(a.c,ivory,.71f*line);
      V gloss=softbox(n,v,steel,.057f);
      return s.shade(a,x,y,.92f,.078f,.098f)*strip+gloss*((.116f+.29f*fr)*(.48f+.52f*sh));
   }
   if(a.mat==WOOD){
      float grain=fbm(a.u*.087f+a.v*.11f,a.v*1.58f);
      a.c*=.94f+.38f*grain;
      return s.shade(a,x,y,.79f,.061f,.076f)+softbox(n,v,brass,.081f)*.049f;
   }
   if(a.mat==POOL){
      V r=reflect(v,n);
      float cold=window(.67f,.688f,.976f,1,a.v);
      V back=mix(V(.499f,.084f,.008f),V(.041f,.107f,.12f),cold);
      back*=.73f+.18f*cs(a.u*20)+.37f*sat(-nd);
      return back+softbox(n,v,steel,.039f)*(.33f+.6f*fr)+K*.64f*p16(sat(r.y));
   }
   if(a.mat==MIRROR)return softbox(n,v,steel,.048f)+V(.17f,.09f,.04f);
   if(a.mat==BOWL){
      float r=radius(p-dish),a0=atan2f(p.x-dish.x,p.z-dish.z);
      float flutes=window(67,73,85,90,r)*.057f*sn(162*a0);
      a.n=unit(n+V(cs(a0),0,-sn(a0))*flutes);
      V glint=softbox(n,v,steel,.061f);
      if(r>82&&r<97.6f){
         float band=window(83.8f,84.7f,94.1f,95.2f,r);
         float line=S(.61f,.14f,abs(r-89-2.7f*sn(a0*49)));
         a.c=mix(a.c,mix(rgb(0x142942),ivory,line),band);
         a.c=mix(a.c,brass,g(r,86.4f,.45f)+g(r,93.8f,.34f));
      }
      return (s.shade(a,x,y,.91f,.13f,.071f)*(.68f+.19f*strip)+glint*.088f)*ground(p);
   }
   if(a.mat==CLOTH||a.mat==TEXTILE){
      float u=p.x+.136f*p.z,v=p.z-.136f*p.x;
      float line=g(frac(u*.023f),.5f,.023f)+g(frac(v*.023f),.5f,.023f);
      float yarn=.087f*sn(u*7)*sn(v*6.8f)+.061f*fnoise(u*4,v*4);
      float check=sn(u*.072f)*sn(v*.072f);
      a.c=mix(a.c,ivory,.23f*sat(line));
      a.c*=1+yarn+.19f*S(-.06f,.061f,check);
      return s.shade(a,x,y,.048f,.17f,.012f)*strip*ground(p);
   }
   if(a.mat==FLAME)return V(2.43f,.97f,.19f);
   if(a.mat==LAMP)return V(.43f,.21f,.046f)*(.51f+.39f*cs(p.x*.05f));
   if(a.mat==WALL)return V(.021f,.038f,.041f)*(.24f+.72f*g(p.y,139,146));
   return s.shade(a,x,y,.48f,.11f,.06f);
 }
 void execute(){
    setup();table();saucepan();cover();food();
    V aim=mix(V(-49,118,0),V(51,49,13),S(53,109,f));
    s.shadows(1280,{243,387,-199},aim,1.21f+.47f*window(1,34,52,84,f));
    s.key={1.73f,1.43f,1.14f};s.sky={.396f,.399f,.357f};
    s.bounce={.149f,.081f,.048f};s.rim={.34f,.41f,.54f};s.rimDir=unit(V(-.63f,.39f,-.61f));
    s.bias=.21f;s.penumbra=3.16f;s.ao=.71f;
    s.shoot([&](Surface a,int x,int y){return tone(a,x,y);});
    shutter();s.focusPull();
    s.contrast=1.095f;s.bloom=.061f;s.exposure=.89f;s.grain=1.14f;s.falloff=.78f;
    s.print();
 }
};
}
inline void thunderShot(Lens&s){kitchen::thunder::Service(s).execute();}
