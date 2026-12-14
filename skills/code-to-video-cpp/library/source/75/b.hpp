#pragma once
namespace B {
enum {PAINT=1,STEEL,SEA,TABLE,CREAM,HULL,FROST,CHERRY,DISH,NEON=20};
const Ink ivory(0xffefcd,PAINT),ink(0x133448,PAINT),red(0xe4381c,PAINT),china(0xfffbec,CREAM),aqua(0x39bcb5,PAINT),
 chrome(0xc0d6da,STEEL),brass(0xffb64e,STEEL),light(0xffdc80,NEON),rubber(0x111527,PAINT);
constexpr float rail=4.24f,end=.088f,seaward=6.78f,water=-2.12f;
inline V radial(float a){return {sinf(a),0,-cosf(a)};}
inline V travel(float a){return {cosf(a),0,sinf(a)};}
inline Basis booth(float a,float r,float h=0){return {radial(a)*r+Y*h,travel(a),Y,-radial(a)};}
struct Harbour:Stage{
 void liner(float bow,float sec){
   Basis q=Basis{{bow,water,-40.4f}}.yaw(.16f);
   Ink blue(0x103149,HULL),cabin(0xfce9cb,HULL),orange(0xea3820,HULL);
   auto hull=[&](float u,float v){
    float x=u*39, h=3.07f+.91f*p4(1-u)+.34f*cube(u);
    float w=3.52f*(1-p4(1-u))*(1-p4(p4(u)));
    return q.at(-x-.89f*(1-v)+.81f*v*p4(1-u),-.29f+v*h,w*(.8f+.2f*v));
   };
   for(int j:{-1,1}){
     auto side=[&](float u,float v){V c=hull(u,v);return j>0?c:plane(c,q.z,dot(q.z,q.p));};
     grid(50,5,[&](float u,float v){return side(u,v*.22f);},orange);
     grid(52,8,[&](float u,float v){return side(u,.22f+v*.766f);},blue);
     grid(52,2,[&](float u,float v){return side(u,.986f+v*.014f);},cabin);
     for(int i=1;i<53;i++){
       V p=side(i/54.f,.76f);
       V tangent=unit(side(i/54.f-.001f,.76f)-p);
       oval(p+q.z*j*.04f,tangent*.103f,Y*.102f,q.z*.091f,china,7,5);
       V u=side(i/54.f,1);
       rod(u,u+Y*.25f,.026f,cabin,5,false);
     }
     wire(46,5,[&](float f){return side(f,1)+Y*.25f;},.027f,cabin);
   }
   for(int j=0;j<4;j++){
    float d=2.72f+.69f*j,front=5.5f+j*1.57f,back=36-j*1.47f;
    box(q,{-(front+back)*.5f,d+.34f,0},{back-front,.74f,5.28f-j*.24f},cabin);
    box(q,{-(front+back)*.5f,d+.72f,0},{back-front+.45f,.1f,5.74f-j*.21f},china);
    for(float x=front+.46f;x<back-.11f;x+=.55f)
      box(q,{-x,d+.34f,2.645f-.12f*j},{.34f,.285f,.026f},blue);
    for(float z=-2.1f;z<2.16f;z+=.65f)
      box(q,{-front+.015f,d+.34f,z},{.04f,.315f,.48f},blue);
   }
   for(float x:{-15.6f,-23.42f}){
     Basis k=q.shift({x,5.2,0}).roll(.124f);
     rod(k.p,k.at(0,2.93,0),1.26f,orange,32);
     rod(k.at(0,2.91,0),k.at(0,3.51,0),1.29f,blue,32);
     for(float h:{.52f,1.04f,2.76f})hoop(k.at(0,h,0),k.x,k.z,1.26f,.051f,cabin,28,5);
     for(float z:{-1.4f,1.4f})for(int s:{-1,1})rod(k.at(0,2.41,z*.6f),k.at(s*3.04f,.0,z),.026f,ink,5);
   }
   for(int i=0;i<6;i++){
     V p=q.at(-11.f-i*3.3f,5.52,2.37f);
     oval(p,q.x*1.23f,Y*.31f,q.z*.36f,orange,16,8);
     oval(p+.15f*Y,q.x*1.21f,Y*.23f,q.z*.38f,cabin,16,8);
     for(int s:{-1,1})rod(p+q.x*s*.88f,p+q.x*s*.88f+Y*.74f,.047f,ink,6);
   }
   for(float x:{-7.f,-30.4f}){
    V p=q.at(x,4.5f,0),top=p+Y*5.13f-q.x*.46f;
    tube(p,top,.112f,.045f,cabin);
    for(int s:{-1,1}){
     rod(top,q.at(x+6.6f*s,3.58f,0),.019f,ink,5);
     rod(top-Y*1.71f,top-Y*1.71f+q.x*s*.93f,.039f,blue,6);
    }
    grid(14,4,[&](float u,float v){return top-q.x*u*1.39f+Y*(-.71f*v+.14f*u*sinf(u*6+sec*11))+q.z*(.19f*u*sinf(u*9+sec*17));},red);
   }
   for(int i=0;i<55;i++){
    float u=fract(i/55.f+sec*.12f);
    V p=hull(u,.14f)+q.z*(.22f+randf(i)*u*.87f);
    oval(p,q.x*(.31f+randf(i)*.73f),Y*(.12f+.21f*randf(i+52)),q.z*.38f,china,10,6);
   }
 }
 void cornice(float r,float y,float w,float h,Ink k){
   if(control){
    for(int i=-14;i<14;i++){
     float a=.158f*i;
     if(k.mat==STEEL||k.mat==NEON)continue;
     box(booth(a,r,y),O,{r*.159f,h,w},k);
    }
   }else ring({0,y,0},-Z,X,r-w*.5f,r+w*.5f,-2.41f,2.41f,h,k,160);
 }
 void cafe(){
   box({0,water-.041f,-20},{200,.074f,160},{0x2bb0bc,SEA});
   cornice(seaward,-.61f,.36f,1.13f,ivory);
   cornice(seaward,1.82f,.486f,1.15f,ivory);
   cornice(seaward-.18f,1.28f,.43f,.133f,red);
   cornice(seaward-.25f,1.65f,.181f,.135f,aqua);
   for(float h:{-.071f,1.196f,1.40f,1.5f})cornice(seaward-.29f,h,.31f,.045f,chrome);
   for(float h:{-.17f,1.326f})cornice(seaward-.3f,h,.32f,.017f,light);
   for(int j=-13;j<=13;j++){
     float a=control?.158f*j:.429f*j;
     if(fabsf(a)>2.26f)continue;
     Basis k=booth(a,seaward);
     if(control){
       box(k,{0,.57f,.04f},{.58f,2.49f,.53f},ivory);
       box(k,{0,.124f,0},{1.16f,.47f,.23f},ivory);
     }else{
       box(k,{0,.561f,0},{.066f,1.34f,.115f},chrome);
       box(k,{0,.561f,.067f},{.027f,1.34f,.026f},ink);
     }
   }
   for(int j=-3;j<=3;j++){
     if(j==0)continue;
     Basis k=booth(.86f*j+.18f,5.68f);
     rod(k.at(0,-.84f,0),k.at(0,-.28f,0),.053f,chrome);
     rod(k.at(0,-.285f,0),k.at(0,-.222f,0),.295f,chrome,36);
     bulb(k,{0,-.21f,0},{.311f,.10f,.311f},red,32,12);
     for(int s:{-1,1})rod(k.at(.211f*s,-.21f,-.167f),k.at(s*.218f,.203f,-.217f),.018f,chrome);
     rounded(k,{0,.177f,-.227f},{.521f,.203f,.089f},.04f,red,3);
     box(k,{0,.166f,-.171f},{.43f,.022f,.012f},chrome);
   }
   cornice(rail,-.63f,1.21f,1.16f,ivory);
   cornice(rail,-.041f,1.28f,.082f,{0x30a09b,TABLE});
   for(int i=0;i<5;i++){
     cornice(rail-.61f,-.032f-i*.041f,.087f,.023f,i==1?red:chrome);
   }
   cornice(rail-.599f,-.33f,.051f,.143f,red);
   cornice(rail-.599f,-.43f,.051f,.044f,chrome);
   for(int s:{-1,1}){
     ring({0,.001f,0},-Z,X,rail+s*.142f-.02f,rail+s*.142f+.02f,-2.f,1.82f,.005f,ink,150);
     ring({0,.005f,0},-Z,X,rail+s*.142f-.005f,rail+s*.142f+.005f,-2.f,1.82f,.005f,chrome,150);
   }
   for(float a:{-1.20f,-.57f,-.286f,.294f,.63f}){
    Basis k=booth(a,rail+.505f);
    for(int j:{-1,1}){
     Basis shaker=k.shift({j*.063f,0,0});
     turn(shaker,{{0,0},{.047,0},{.051,.011},{.039,.116},{.033,.128},{0,.128}},j==1?china:red,20);
     bulb(shaker,{0,.13f,0},{.041f,.027f,.041f},chrome,16,9);
    }
    box(k,{.0f,.016f,0},{.22f,.03f,.105f},chrome);
   }
   for(int s:{-1,1}){
    Basis p=booth(end,rail+.55f);
    if(s==1){
     
     rod(p.at(0,1.18,.55),p.at(0,1.34,.55),.061f,red,20);
    }
   }
 }
 void dessert(Basis b){
   Ink cake(0xbd5e27,FROST),sugar(0xffefd0,FROST);
   b=b.yaw(.22f);
   // Piped chocolate hull, fondant tiers and two wafer funnels.
   grid(46,16,[&](float u,float v){
    float a=tau*u;
    return b.at(.261f*cosf(a)*(.85f+.15f*v),.038f+v*(.101f+.017f*p8(cosf(a))),.11f*sinf(a)*(.82f+.18f*v));
   },cake,true);
   bulb(b,{0,.146f,0},{.258f,.026f,.111f},sugar,36,12);
   for(int j=0;j<2;j++){
     rounded(b,{-.016f,.163f+j*.035f,0},{.396f-.064f*j,.045f,.159f-.03f*j},.016f,sugar,2);
     for(int k=-6;k<=6;k++)bulb(b,{k*.022f-.009f,.166f+j*.035f,.079f-j*.014f},{.006f,.007f,.005f},ink,8,5);
   }
   for(float x:{-.081f,.02f}){
     V p=b.at(x,.207f,0),q=p+b.y*.076f-b.x*.016f;
     rod(p,q,.028f,{0xe02516,CHERRY},18);rod(q-.012f*Y,q+.008f*Y,.029f,rubber,16);
   }
   for(int j=-8;j<=8;j++){
     float g=j*.107f;
     bulb(b,{.26f*sinf(g),.121f,.108f*cosf(g)},V(.009f),sugar,10,6);
   }
   for(int j=0;j<27;j++){
    float a=j*tau/27;
    bulb(b,{.252f*cosf(a),.061f,.146f*sinf(a)},{.033f,.027f,.034f},j%3?sugar:Ink(0xd61516,CHERRY),10,7);
   }
 }
 void cover(float a,float lift,float bank,float grapple,float jaws){
   Basis q=booth(a,rail,.026f).pitch(bank);
   turn(q,{{0,-.021},{.213,-.021},{.25,-.012},{.298,0},{.38,.03},{.41,.045},{.415,.052},{.4,.059},{.31,.056},{.24,.04},{0,.04}},china,80);
   hoop(q.at(0,.054f,0),q.x,q.z,.411f,.009f,chrome,76,7);
   hoop(q.at(0,.052f,0),q.x,q.z,.383f,.007f,red,76,6);
   dessert(q);
   Basis d=q.shift({0,.058f+lift,0});
   turn(d,{{.353f,-.002f},{.354f,.011f},{.346f,.029f},{.342f,.072f},{.336f,.113f},{.319f,.162f},{.284f,.215f},{.243f,.253f},{.184f,.287f},{.115f,.312f},{.062f,.32f},{0,.321f}},Ink(0xe4ebec,DISH),96);
   for(float h:{.005f,.027f,.051f})hoop(d.at(0,h,0),d.x,d.z,.351f-.17f*h,.007f,chrome,80,6);
   rod(d.at(0,.313f,0),d.at(0,.345f,0),.056f,brass,24);
   rod(d.at(0,.34f,0),d.at(0,.386f,0),.03f,chrome,24);
   bulb(d,{0,.394f,0},{.083f,.042f,.083f},{0xc21911,CHERRY},36,16);
   hoop(d.at(0,.39f,0),d.x,d.z,.081f,.003f,chrome,34,6);
   Basis g=booth(end,rail,.478f+grapple+lift);
   rod(g.at(0,.108f,0),g.at(0,1.51f,0),.026f,chrome,18);
   rod(g.at(0,.043f,0),g.at(0,.108f,0),.066f,red,24);
   for(int s:{-1,1}){
    Basis finger=g.shift({.047f*s,.082f,0}).roll(jaws*s);
    wire(16,8,[&](float f){return finger.at(.053f*s*sinf(f*pi),-.15f*f,0);},.015f,chrome,Z,true);
    bulb(finger,{0,-.149f,0},{.016f,.012f,.017f},rubber);
   }
 }
};
struct Air{
 float bow,t,lift;
 Basis q;
 Frame *refl=nullptr;
 V sky(V r){if(!refl)return V(-.00001f);return mix(V(.89,.926,.85),V(.20,.65,.84),ease(-.04f,.34f,r.y))+V(.081f)*noise(r.x*14,r.y*28);}

 V bands(V p,V r){
   float d=p.x*r.x+p.z*r.z,k=sq(r.x)+sq(r.z);
   float g=(-d+sqrtf(d*d+k*(sq(seaward-.27f)-sq(p.x)-sq(p.z))))/max(k,.00001f);
   V hit=p+r*g;
   float h=hit.y,a=atan2f(hit.x,-hit.z);
   V c=mix(rgb(0x081b2e),V(.74,.89,.95),ease(-.36f,.35f,r.y));
   if(h<-.05f)c=mix(rgb(0x115958),V(.19,.74,.73),ease(-.67f,-.1f,r.y));
   if(h>1.13f){
    float u=r.y+.24f*r.x-.14f*r.z;
    c=mix(rgb(0x1e3347),rgb(0xa7c7d2),ease(.41f,1.06f,u));
    c+=V(.85,.77,.52)*pulse(u-.88f,.051f,.024f);
    c+=V(.53,.76,.85)*pulse(u-.58f,.047f,.023f);
    c+=V(.61,.67,.78)*pulse(u-.43f,.019f,.011f);
    c*=.44f+.56f*ease(-.67f,-.32f,r.x);
    if(r.z>.51f){
       c=mix(c,V(.86,.195,.066),.88f*pulse(u-.65f,.041f,.018f));
       // A ship silhouette appears again in the polished rear of the circular bar.
       float e=(44.f+p.z)/r.z,x=bow-p.x-r.x*e,level=p.y+(r.y-.386f)*e-water;
       if(x>0 && x<39 && level>0 && level<3.22f){
        c=mix(c,V(.031,.102,.154),.84f);
        c+=V(1.2f)*pulse(level-2.0f,.211f,.242f)*pulse(wrap(x/1.53f),.18f,.095f);
       }
     }
   }
   if(h>-.05f&&h<1.13f){
    c=r.y<.03f?V(.15,.64,.79):V(.91,1,1.07);
    if(r.z<-.15f){
     float e=(-38.f-p.z)/r.z,u=bow-(p.x+r.x*e),y=p.y+r.y*e-water;
     if(u>=0&&u<39.f&&y<3.03f){
      c=y<.33f?rgb(0xef4532):V(.036,.126,.19);
      c+=V(1.5f)*pulse(y-2.07f,.13f,.14f)*pulse(wrap(u/.76f),.17f,.13f);
     }
     if(u>=6.f&&u<36.f&&y>3.f&&y<5.4f)c=V(1.03f)-V(.87f)*pulse(wrap(y/.69f),.15f,.14f)*pulse(wrap(u/.55f),.25f,.19f);
     if((fabsf(u-15.6f)<1.4f||fabsf(u-23.42f)<1.4f)&&y>5.4f&&y<8.7f)c=y<8?rgb(0xe34c20):rgb(0x0f1c29);
    }
   }
   if(!control){
    c=mix(c,rgb(0xff3815),.92f*(pulse(h-1.26f,.085f,.041f)+pulse(h+.31f,.106f,.041f)));
    for(float y:{1.18f,1.41f,1.515f,-.041f,-.19f})c+=V(1.02f)*pulse(h-y,.027f,.022f);
    if(h>-.1f&&h<1.22f)c*=.18f+.82f*ease(.013f,.029f,fabsf(wrap(a/.429f)));
   }else if(fabsf(wrap(a/.158f))<.26f&&h<1.4f)c=V(.74,.62,.54);
   if(r.y<-.2f)c+=V(.89,.84,.64)*pulse(r.y+.42f,.021f,.017f);
   return c;
 }
 V surface(Pixel a,const Raster& z){
   V p=a.p,n=a.n,c=a.ink.color,r=reflect(a.ray,n);
   float l=max(a.nd,0.f)*(.064f+.936f*a.l),v=1-a.nv;
   float occ=max(.12f,1-1.54f*a.ao);
   int m=a.ink.mat;
   if(m==NEON)return c*1.34f;
   if(m==SEA){
     float w=noise(1.44f*p.x+.67f*t,4.92f*p.z+1.5f*t);
     c=mix(V(.07,.47,.61),V(.34,.8,.82),.52f+.38f*w)+V(.48f)*ease(.66f,.95f,w)*ease(78.f,14.f,a.d);
     return mix(c,V(.93,.91,.84),ease(39.f,175.f,a.d));
   }
   V h=z.light.z;
   float hot=p32(sat(dot(r,h)));
   if(m==STEEL||m==DISH){
     V e=bands(p,r);
     c=c*(e*(m==DISH?.85f:.79f)+V(.044f,.071f,.094f)+V(.15,.124,.078)*l)+V(1.4,.94,.56)*hot*a.l;
     c+=V(.32f,.64f,.69f)*p4(v);
     if(m==DISH){
       c+=V(.91f,.75f,.56f)*pulse(r.x-.642f,.034f,.023f)*ease(.2f,.6f,r.y);
       c+=V(.87f,.67f,.47f)*pulse(r.x+.55f,.028f,.016f)*ease(.28f,.47f,r.y);
     }
   }else{
     if(m==FROST)c*=.96f+.096f*nr(q.inv(p)*317);
     c*=V(.513,.582,.651)+V(.92,.69,.468)*l+V(.12,.09,.072)*n.y+V(.09,.062,.024)*sat(-n.z);
     if(m==PAINT||m==CHERRY||m==CREAM){
       c+=V(.63,.81,.8)*p4(v)*.36f+V(.75)*hot*a.l;
       if(m==CHERRY)c+=V(.84)*p32(p32(sat(dot(n,unit(h-a.ray)))))+V(.34f,.13f,.086f)*p16(sat(r.y));
     }
     if(m==TABLE){
       V local=q.inv(p);
       float f=mag(local.z,local.x);
       c=mix(c,bands(p,r),.14f+.26f*p4(v));
       V reflected=fromMap(*refl,z,a);
       if(reflected.x>.0001f)c=mix(c,pos(reflected),.39f*ease(.001f,.30f,reflected.x+reflected.y));
       c*=.22f+.78f*ease(.207f,.419f,f);
     }
   }
   c*=occ;
   if(m==HULL)c=mix(c,rgb(0x9dd0d2),.137f);
   return c;
 }
};
Frame shot(int w,int h,float t){
 float f=t*143.f;
 float turn=ease(-5.f,102.f,f),a=mix(-1.04f,end,turn);
 float advance=ease(4.f,89.f,f),stop=ease(90.f,138.f,f);
 float lift=.954f*ease(110.f,132.f,f);
 float bow=-36.3f+.49f*f-.5f*.49f*sq(max(0.f,f-86))/73.f;
 float bank=.067f*sinf(pi*turn);
 Basis q=booth(a,rail,.026f).pitch(bank);
 Harbour s;s.cover(a,lift,bank,.86f*(1-ease(86.f,103.f,f)),.68f*(1-ease(101.f,108.f,f)));
 Camera c;
 V eye=q.at(-1.774f+1.477f*advance,.529f-.11f*advance-.027f*stop,1.266f-.159f*stop);
 c.look(eye,q.at(.174f-.179f*advance,.277f-.073f*stop,0),72.f+6.11f*sinf(turn*pi),bank*.51f);
 Air env{bow,t,lift,q};
 Sun sun={unit({-.61f,.86f,-.38f}),q.p,5.5f,1548,.0025f,20};
 Sun bounces{sun.dir,q.p,3.f,0,.001f,20};
 Frame refl=expose(s,mirror(c,Y,0),bounces,w,h,env,1);
 env.refl=&refl;
 s.liner(bow,t*6);s.cafe();
 return finish(expose(s,c,sun,w,h,env,2,.00074f),.161f,.136f,.007f,.77f,.81f);
}
}
