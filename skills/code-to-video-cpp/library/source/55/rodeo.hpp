#pragma once
namespace rodeo {
using namespace cast;
const V chestnut=rgb(0xb65a33),mane=rgb(0x401f20),halter=rgb(0x8e291c),ocean=rgb(0x205674),flag=rgb(0xdb392b),sand=rgb(0xc38248),night=rgb(0x102135),milk=rgb(0xffd794),copper=rgb(0xc97934);
struct Buck{
    float t,rear,kick,bounce,tilt,roll;
    Frame body,seat,face;
    Buck(float frame):t(frame){
       rear=.87f*g(t,16,9)+g(t,66,12)+.526f*g(t,117,11);
       kick=g(t,41,8)+.83f*g(t,92,9)+.35f*g(t,138,7);
       bounce=.124f*g(t,34,8)+.074f*g(t,83,8)-.068f*g(t,54,6);
       tilt=.418f*rear-.451f*kick+.073f*sn(.131f*t);
       roll=.61f*kick-.49f*rear;
       body=pose({-1.32f+.245f*sn(t*.061f)-.155f*cs(t*.109f),1.306f+.62f*abs(sn(tilt))+bounce,0},
                 -.073f+.096f*cs(.077f*t),-.065f*sn(.172f*t),tilt);
       float lift=.112f*g(t,44,7)+.071f*g(t,94,7);
       seat=body.child(pose({-.089f,.441f+lift,.00f},1.35f,.27f-1.33f*roll,.085f*sn(t*.113f)));
       face=seat.child(pose({0,.699f,.02f},-.318f*S(43,85,t),-.19f-.23f*S(42,79,t),.067f*sn(.17f*t)));
    }
};
void hoof(Stage&s,V joint,V foot,float angle){
    rod(s,joint,foot+Y*.067f,.042f,.066f,mane,HAIR,12);
    Local f(s,pose(foot,0,0,angle));
    shape(s,ink,RUBBER,{{0,.098f,.078f,0,.028f},{.017f,.107f,.081f,0,.023f},{.083f,.077f,.069f},{.105f,.058f,.051f}},17);
    s.ring({.026f,.007f,0},X*.096f,Z*.074f,.008f,milk,METAL,19,5);
}
void horse(Stage&s,Buck b){
    float t=b.t;
    {
       Local l(s,b.body);
       // Sculpt the croup, rib cage and withers along the long axis.
       {
          Local loft(s,segment(-X*.99f,X*.99f,Z));
          shape(s,chestnut,HAIR,{{0,.075f,.052f},{.042f,.193f,.163f},{.137f,.338f,.276f},
             {.26f,.397f,.317f,0,-.026f},{.396f,.38f,.319f,0,-.019f},{.575f,.348f,.296f},
             {.779f,.35f,.302f,0,.018f},{1.035f,.393f,.346f,0,.058f},{1.241f,.409f,.356f,0,.058f},
             {1.457f,.423f,.327f,0,.019f},{1.599f,.43f,.312f,0,-.011f},
             {1.733f,.369f,.285f},{1.842f,.29f,.23f},{1.917f,.159f,.146f},{1.95f,.021f,.021f}},31);
       }
       // Blanket lies on the rib cage. Woven stripe, girth and leather skirt.
       for(int n=0;n<2;n++){
          s.grid(28,14,CLOTH,[&](float u,float v){
            float a=(u-.5f)*(n?2.67f:3.596f),x=(v-.5f)*(n?.79f:1.022f)-.074f;
            V c=n?mane:mix(ocean,ivory,S(.1f,.013f,abs(v-.10f))+S(.08f,.018f,abs(v-.9f))+.59f*sq(cs(v*tau*6)));
            return Point({x,(.406f+.033f*n+.03f*sn(pi*v))*cs(a)-.023f,(.361f+.02f*n)*sn(a)},c,u,v);
          });
       }
       s.ring({.283f,-.044f,0},Y*.434f,Z*.368f,.032f,mane,CLOTH,41,7);
       rod(s,{.209f,.436f,0},{.246f,.611f,0},.044f,.052f,halter,PAINT);
       s.bead({.246f,.611f,0},.066f,copper,METAL,13);
       // The neck and poll fold under the chest during the high kick.
       V poll(1.143f+.109f*b.kick,.799f-.416f*b.kick+.092f*b.rear,0);
       V root(.556f,.148f,0),nose=poll+V(.363f-.106f*b.kick,-.491f,.031f*cs(.189f*t));
       Frame neck=segment(root,poll,Z);
       {
          Local n(s,neck);float h=len(root-poll);
          shape(s,chestnut,HAIR,{{-.168f,.231f,.209f},{-.077f,.31f,.289f},{.096f,.312f,.241f},
                {.326f*h,.296f,.216f},{.601f*h,.243f,.179f,0,-.045f},{.795f*h,.21f,.157f,0,-.041f},
                {.934f*h,.153f,.129f},{1.056f*h,.125f,.111f}},25);
          for(int i=0;i<36;i++){
             float v=i/35.f;
             V p(-.231f+.119f*v,h*v,.031f*sn(i));
             V q=p+V(-.14f-.166f*v,-.166f,.036f*cs(i*.827f));
             V e=q+V(.006f,-.156f+.08f*sn(.21f*t+i*.21f),.18f);
             s.tube(9,5,HAIR,mane*(.75f+.55f*noise(i)),[&](float u){return cubic(p,q-X*.09f,q+Z*.076f,e,u);},[&](float u){return .031f*(1-sq(u));});
          }
       }
       Frame skull=segment(poll,nose,Z);
       {
          Local h(s,skull);
          shape(s,chestnut,HAIR,{{-.078f,.063f,.042f},{-.016f,.135f,.122f},{.081f,.175f,.161f},
                 {.169f,.189f,.164f,0,.024f},{.264f,.174f,.142f,0,.031f},
                 {.343f,.147f,.118f,0,.01f},{.433f,.111f,.105f,0,-.024f},
                 {.512f,.101f,.109f,0,-.052f},{.56f,.101f,.114f,0,-.061f}},24);
          s.egg({-.061f,.564f,0},{.12f,.107f,.127f},mane,HAIR,22,11);
          s.egg({.01f,.594f,0},{.079f,.059f,.117f},chestnut*.67f,HAIR,19,8);
          s.tube(17,7,HAIR,ivory,[&](float v){return V(-.147f-.023f*sn(2*v*pi),.051f+.466f*v,0);},
             [&](float v){return .018f+.031f*g(v,.18f,.13f);});
          for(float d:{-1.f,1.f}){
             V p(.032f,.015f,.094f*d);
             s.egg(p+V(.042f,-.104f,.041f*d),{.053f,.139f,.043f},chestnut,HAIR,17,8,pose({},0,-.13f*d,.36f));
             s.egg(p+V(.004f,-.137f,.054f*d),{.033f,.094f,.019f},mane,HAIR,13,7,pose({},0,-.13f*d,.38f));
             V eye(-.086f,.133f,.135f*d);
             s.egg(eye,{.056f,.042f,.033f},mane,HAIR,19,9);
             s.egg(eye+Z*(.021f*d),{.041f,.029f,.021f},ink,IRIS,15,8);
             s.bead(eye+V(-.023f,.001f,.04f*d),.009f,ivory*1.4f,GLINT,8);
             s.egg({-.129f,.585f,d*.094f},{.039f,.026f,.027f},ink*.3f,MATTE,11,6);
             V cheek(.038f,.174f,.163f*d),bit(-.004f,.503f,.126f*d);
             s.stick(p,cheek,.014f,halter,CLOTH);s.stick(cheek,bit,.016f,halter,CLOTH);
             s.bead(cheek,.023f,milk,METAL,9);
             s.ring(bit,X*.049f,Y*.049f,.011f,brass,METAL,16,5);
          }
          s.ring({-.039f,.462f,0},X*.129f,Z*.122f,.017f,halter,CLOTH,24,6);
          s.ring({0,.049f,0},X*.165f,Z*.149f,.014f,halter,CLOTH,24,6);
       }
       for(float d:{-1.f,1.f}){
           V anchor=skull(-.004f,.503f,.126f*d);
           V hand(.287f,.551f,.052f*d);
           s.tube(27,5,CLOTH,halter,[&](float u){return cubic(anchor,anchor+V(-.22f,-.26f,d*.23f),hand+V(.16f,-.32f,.31f*d),hand,u);},.011f);
       }
       // The free locks inherit a delayed motion from the dock.
       for(int i=0;i<32;i++){
          float a=tau*i/32;
          V p(-.936f,.221f,.068f*cs(a)),q=p+V(-.45f,.18f+.12f*b.kick,.137f*sn(a));
          s.tube(18,5,HAIR,mane*(.78f+.57f*noise(8,i)),[&](float v){
             V e=p+V(-.699f-.31f*b.kick,-.853f+.64f*b.kick+.168f*sn(.18f*t+a),.24f*cs(.128f*t));
             return cubic(p,q,q+V(-.19f,-.63f,.06f),e,v)+V(.093f*sn(7*v-.241f*t+a),.065f*cs(6*v-a),0)*v;
          },[&](float v){return .032f*(1-.877f*v*v);});
       }
    }
    // Flight of the hooves is separate from rotation of the barrel.
    for(float d:{-1.f,1.f})for(float e:{-1.f,1.f}){
       bool front=e>0;
       float airborne=front?b.rear:b.kick;
       V hip=b.body(e*.614f,-.013f,.202f*d);
       V foot(-1.31f+e*(.704f+.179f*d)+.138f*cs(.103f*t+d*.71f+e*2)*airborne,.006f,.21f*d);
       foot+=V(front?.459f:-.986f,front?.87f:1.267f,.114f*d)*airborne;
       foot.y+=.119f*pow4(pos(sn(.148f*t+e+d)))*(1-airborne);
       V ankle=foot+V(-.054f,.197f,0);
       V joint=solve(hip,ankle,front?.619f:.582f,.549f,front?V(1,0,0):V(-1,0,0));
       V middle=front?mix(hip,joint,.51f)-X*.121f:mix(hip,joint,.52f)+X*.199f;
       // Shoulder and gaskin overlap the main barrel with continuously changing radii.
       s.egg(hip-Y*.074f,{front?.192f:.247f,front?.332f:.353f,front?.144f:.179f},chestnut,HAIR,20,10,pose({},0,0,front?-.191f:.361f));
       s.tube(17,13,HAIR,chestnut,[&](float u){return cubic(hip,mix(hip,middle,.91f),mix(middle,joint,.44f),joint,u);},
          [&](float u){return (front?.163f:.213f)*(1-u)+.071f*u+.018f*sn(tau*u);});
       s.bead(joint,.084f,chestnut*.77f,HAIR,11);
       rod(s,joint,ankle,.064f,.041f,chestnut*.67f,HAIR,12);
       rod(s,mix(joint,ankle,.62f),ankle,.051f,.055f,front?milk:mane,HAIR,13);
       s.bead(ankle,.065f,mane,HAIR,12);
       hoof(s,ankle,foot,-.34f*airborne);
    }
}
void rider(Stage&s,Buck b){
    Look m;m.skin=rgb(0xd38b61);m.shirt=rgb(0xce3120);m.trousers=rgb(0x246185);
    m.boots=rgb(0x38212b);m.loose=.62f;m.female=1;m.sleeve=1;m.bun=true;
    m.mouth=.35f+.35f*b.kick;m.blink=g(b.t,44,2.4f);m.gaze=.66f;
    body(s,b.seat,m);head(s,b.face,m);
    {
       Local l(s,b.seat);
       s.ring(Y*.533f,X*.081f,Z*.073f,.029f,milk,CLOTH,22);
       s.ring(Y*.062f,X*.158f,Z*.124f,.032f,mane,CLOTH,23);
       s.box({0,.062f,.142f},{.079f,.055f,.013f},brass,METAL);
       for(int i=0;i<5;i++)s.bead({0,.168f+.064f*i,.151f},.011f,ivory,METAL,8);
    }
    for(float d:{-1.f,1.f}){
       V ankle=b.body(.092f,-.332f,.421f*d);
       V hip=b.seat(-d*.108f,.016f,0);
       V knee=leg(s,m,hip,ankle,V(1,0,.71f*d));
       shoe(s,b.body.child(pose({.092f,-.332f,.421f*d},1.489f)),m.boots);
       rod(s,ankle,mix(ankle,knee,.61f),.073f,.086f,m.boots,PAINT,13);
       s.ring(ankle+V(.046f,-.028f,0),X*.077f,Y*.089f,.011f,brass,METAL,16,6);
       s.stick(ankle+V(.046f,.061f,0),b.body(-.014f,.312f,.353f*d),.013f,mane,CLOTH);
       V sh=b.seat(-d*.178f,.462f,0);
       V aim=d>0?b.body(.233f,.597f,.061f):sh+V(-.384f+b.tilt*.18f,.368f+.102f*sn(.318f*b.t),-.159f);
       V wrist=arm(s,m,sh,aim,V(-.861f,.192f,-.13f*d));
       palm(s,wrist,d>0?unit(aim-sh):unit(V(-.466f,.731f,-.17f)),Z,d,m,d>0?.91f:.122f);
    }
}

constexpr float release=42,catchTime=114;
Frame flight(float t){
    if(t<release)return Buck(t).face.child(pose({0,.104f,0},0,-.071f));
    Frame start=Buck(release).face.child(pose({0,.104f,0},0,-.071f));
    float a=lin(release,catchTime,t),turn=S(115,143,t);
    V end(1.991f,2.202f,3.21f);
    V p=mix(start.p,end,a)+Y*(4*a*(1-a)*1.081f)-Y*(.077f*g(t,117,3.1f)+.137f*turn)+X*(.144f*turn);
    Frame later=pose(p,1.29f+tau*a,.11f+.211f*sn(3*pi*a)+.31f*turn,.254f*sn(tau*a)-.39f*sq(sn(3*pi*a))+.16f*turn);
    float blend=S(42,48,t);
    V z=unit(mix(start.z,later.z,blend)),y=normperp(mix(start.y,later.y,blend),z);
    return {p,cross(y,z),y,z};
}
void stetson(Stage&s,float t,int exposure=0){
    Frame f=flight(t);Local l(s,f);
    int start=s.verts.size();
    V c=exposure?V(343,211,104):V(255,214,159);
    auto hat=[&](float u,float v){
       float a=tau*u;
       return V(sn(a)*(.125f+.161f*v),.108f*sq(sn(a))*v*v-.037f*sq(cs(a))*v+.011f*sn(3*a)*v,cs(a)*(.143f+.139f*v));
    };
    s.grid(45,7,SILK,c,1,1,hat,true);
    s.tube(48,5,CLOTH,exposure?ivory*1.37f:halter,[&](float u){return hat(u,1);},.009f);
    s.grid(39,14,SUEDE,c,1,1,[&](float u,float v){
        float a=tau*u,w=.137f*(1-.164f*v)*sqrt(1-pow8(v));
        return V(w*sn(a),.182f*v-.061f*pow8(v)*sq(cs(a))-.023f*S(.66f,.98f,v),1.17f*w*cs(a));
    },true);
    for(int i=0;i<3;i++)s.ring({0,.012f+.012f*i,0},X*.138f,Z*.16f,.008f,exposure?V(205,58,26):halter,CLOTH,28);
    s.bead({0,.031f,.163f},.024f,milk,METAL,10);
    for(int j=start;j<(int)s.verts.size();j++)s.verts[j].u=exposure;
}
void fan(Stage&s,float t){
    float up=S(76,111,t),duck=g(t,117,3.4f),snag=S(107,115,t);
    V root(2.228f+.036f*cs(t*.093f),1.063f-.084f*duck,3.406f);
    Frame bodyFrame=pose(root,-2.429f,.161f-.194f*up,.129f*duck);
    Look m;m.female=1;m.loose=.74f;m.shirt=ocean*1.19f;m.trousers=night;m.skin=rgb(0xd9935c);m.sleeve=.55f;
    m.hair=rgb(0x713a28);m.bun=true;m.raise=.87f;m.smile=.86f;m.mouth=.42f;
    body(s,bodyFrame,m);
    Frame face=bodyFrame.child(pose({0,.708f,.022f},.711f+.139f*S(115,142,t),-.42f-.21f*up+.36f*snag+.238f*S(114,138,t)));
    head(s,face,m);
    for(float d:{-1.f,1.f}){
       V shoulder=bodyFrame(.174f*d,.458f,0);
       V target=flight(max(t,catchTime)).p+V(-d*.121f,-.034f,.183f);
       V start=bodyFrame(.215f*d,.16f,.381f);
       V p=mix(start,target-Y*.093f,up)+X*(.147f*d*sn(pi*up));
       V wrist=arm(s,m,shoulder,p,V(d*.48f,-1,.36f));
       palm(s,wrist,unit(target-wrist+V(-.024f,.039f,-.096f)),Z,d,m,.159f+.696f*snag,.91f-.754f*snag);
       leg(s,m,root+X*(.103f*d),root+V(.211f*d,-.805f,-.172f),V(0,0,-1));
    }
    {
       Local l(s,bodyFrame);
       for(int i=-1;i<=1;i++)s.ring({0,.501f+i*.019f,0},X*.163f,Z*.126f,.019f,i==0?milk:flag,CLOTH,22,6);
       s.tube(21,7,SILK,flag,[&](float u){return V(.106f+.054f*sn(u*4+t*.16f),.5f-.341f*u,-.154f-.071f*u);},.032f);
    }
}
void arena(Stage&s,float t){
   s.grid(17,13,FLOOR,sand,1,1,[&](float u,float v){return V(31*u-15,-.011f,16*v-11);});
   for(int i=-13;i<=13;i++){
       float a=i*.153f;
       Local l(s,pose({7.6f*sn(a),0,-6.71f*cs(a)},-a));
       V c=i%2?flag:ocean;
       s.box({0,.55f,0},{1.186f,1.121f,.109f},c,WOOD);
       for(int j=0;j<7;j++)s.box({-.49f+.16f*j,.577f,.058f},{.149f,1.107f,.061f},c*(.811f+.32f*noise(i,j)),WOOD);
       for(int j=0;j<3;j++)s.box({0,1.181f+.275f*j,0},{1.241f,.068f,.108f},milk,STEEL);
       s.stick({-.547f,0,0},{-.547f,2.02f,0},.064f,halter,STEEL);
       for(int j=0;j<10;j++){
          s.box({0,1.27f+.231f*j,-.611f-.296f*j},{1.887f,.254f,.321f},j%2?ocean*.43f:night,WOOD);
          for(int n=0;n<4;n++)s.bead({-.498f+n*.31f,1.463f+.232f*j,-.683f-.307f*j},.096f,noise(i,j,n)>.65?milk*.52f:ocean*.73f,MATTE,6);
       }
       s.bead({-.547f,2.057f,0},.074f,V(370,239,115),LAMP,10);
       V p(0,.647f,.114f);
       s.grid(10,1,PAINT,milk,1,1,[&](float u,float v){return p+circle(pi*.5f+tau*u)*(v*(int(u*10+.5f)%2?.092f:.239f));});
       s.stick({-.61f,3.88f,-3.42f},{.63f,3.88f,-3.42f},.031f,ocean,METAL);
       for(int j=0;j<4;j++)s.bead({-.48f+.317f*j,3.88f-.118f*cs(2*a),-3.44f},.045f,V(531,229,82),LAMP,8);
       if(i&&i%4==0){
          s.stick({0,.2f,-2.5f},{0,6.6f,-2.5f},.082f,ocean,METAL);
          for(int n=-3;n<=3;n++){
             V lamp(.297f*n,6.217f,-2.47f);s.bead(lamp,.161f,night,METAL);
             s.bead(lamp+Z*.09f,.124f,V(481,417,312),LAMP,9);
          }
       }
   }
   // Low rail, timber balusters and spectator enclosure in the near corner.
   s.box({2.914f,.23f,3.446f},{3.963f,.458f,2.142f},night,WOOD);
   for(int i=0;i<5;i++){
      float x=1.137f+i*.746f;
      s.stick({x,.04f,2.76f},{x,1.21f,2.76f},.049f,halter,STEEL);
   }
   for(int i=0;i<3;i++)s.stick({1.116f,.583f+i*.274f,2.766f},{4.467f,.583f+i*.274f,2.766f},.047f,milk,STEEL);
   s.box({2.341f,.611f,3.693f},{2.487f,.731f,.191f},ocean,WOOD);
   s.stick({1.078f,.969f,3.693f},{3.569f,.969f,3.693f},.076f,milk,STEEL);
}
void shot(Stage&s){
   float t=s.t,tracking=S(18,49,t),end=S(113,143,t);
   Buck b(t);
   V aim=mix(V(-1.137f,1.711f,0),V(.001f,2.019f,.74f),tracking)+V(1.18f,-.145f,1.351f)*end;
   V eye(.212f,1.552f,9.752f-.853f*end);
   s.cam=View(s.W,s.H,eye,aim,1.411f-.304f*tracking+.176f*end);
   s.shadows(1280,{1.61f,6.82f,4.3f},{-.239f,.61f,.542f},.827f);
   horse(s,b);rider(s,b);stetson(s,t);fan(s,t);arena(s,t);
   Lights l;l.key=unit(V(.38f,.91f,.63f));l.direct={1.134f,.861f,.646f};l.fill={.274f,.34f,.457f};l.rim={.273f,.543f,.723f};
   s.def=night*.49f;
   s.develop([&](Surface a,int,int){
       V p=a.p;float vis=s.visibility(p+a.n*.005f,.0081f);
       if(a.mat==FLOOR){
           float n=fbm(p.x*1.6f,p.z*1.6f)+value(p.x*36,p.z*36)*.57f;
           float glow=g(p.x,-1.44f,4.157f)*g(p.z,.34f,2.876f);
           return sand*(.67f+.42f*n)*(.38f+.68f*vis)*(.74f+1.37f*glow);
       }
       if(a.mat==HAIR)a.c*=.973f+.12f*value(a.u*97,a.v*57);
       V c=l.shade(a,.11f+.89f*vis);
       if(a.mat==SILK||a.mat==SUEDE)c+=a.c*(.27f+.243f*pos(-a.n.y));
       if(p.z>2.83f&&p.y>1.74f&&a.mat==FACE)c+=a.c*.395f;
       if(p.z<-2&&a.mat!=LAMP)c*=.38f+.23f*S(-8,-3,p.z);
       if(p.z>2.72f&&p.y<1.97f)c*=.392f+.43f*S(.92f,1.96f,p.y);
       return c+V(4,5,9);
   });
   contact(s,.32f,.014f);
   auto soft=s.blur(s.color,s.w/294);
   for(int i=0;i<s.w*s.h;i++){
       float d=1/max(.01f,s.z[i]);
       s.color[i]=mix(s.color[i],soft[i],.833f*S(12,16,d));
   }
   if(!s.control&&t>release+2&&t<121){
      // Expose the flying object from another flash on the ring every twelve frames.
      // Store separate hand depth at the launch time of each late exposure.
      Stage history(s.w,s.h,2,t,'b');history.cam=s.cam;history.def={};
      vector<vector<float>> finger(9);
      View receiver(s.w,s.h,eye,aim,1.411f-.304f*tracking+.176f*end);
      for(int i=1;i<=6;i++){
          float flash=release+(i-1)*12;
          if(flash>t-2)continue;
          stetson(history,flash,i);
          if(flash>=91){
             Stage mask(s.w,s.h,1,flash,'m');mask.cam=receiver;fan(mask,flash);mask.raster<false>();
             finger[i].resize(s.w*s.h);for(int k=0;k<s.w*s.h;k++)finger[i][k]=mask.hits[k].depth;
          }
      }
      history.develop([&](Surface a,int x,int y){
         int slot=clamp(int(a.u+.5f),1,6),idx=y/2*s.w+x/2;
         float d=1/dot(eye-a.p,s.cam.f.z);
         if(s.z[idx]>d||(!finger[slot].empty()&&finger[slot][idx]>d))return V();
         Lights flash=l;
         flash.key=unit(V(1.75f*cs(slot*.784f),1.24f,1.5f*sn(slot*.784f)));
         V c=flash.shade(a,.97f)+V(93,57,24)*(.5f+.84f*(1-dot(a.n,a.view)));
         float alpha=S(121,112,t)*S(release+(slot-1)*12+2,release+(slot-1)*12+6,t);
         return (c-s.color[idx]*.57f)*(.796f*alpha);
      });
      for(int i=0;i<s.w*s.h;i++)s.color[i]+=history.color[i];
   }
   print(s,.28f,.367f,4.07f,.082f);
}
}

