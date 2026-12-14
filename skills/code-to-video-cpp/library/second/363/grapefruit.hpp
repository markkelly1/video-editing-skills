#pragma once
// Pink Grapefruit. local units in the little dough ring, Y up, Z towards house.
namespace balance {
using namespace kneadfilm;
const V blue=rgb(0x128ec0),turq=rgb(0x20b2c9),aqua=rgb(0x97ebdc),navy=rgb(0x263173),
 puff=rgb(0xbeeecd),warm=rgb(0xffe498),cap=rgb(0xc33d58),rose=rgb(0xff5773),ivory=rgb(0xfff5c7);
constexpr float rad=.68f;
float gauss(float f,float p,float a){return bell((f-p)/a);}
// A thumb bowl surrounded by the little shelf of material it forced outward.
// Input is always the original ball, even if an actor has compressed it.
float press(V q,V ctr,float width,float depth,float stretch=1.f,float angle=0){
 if(control)return 0;
 M A=orient(ctr)*rz(angle);
 V uv=A.inv(q);
 if(uv.z<.35f)return 0;
 float r=sqrtf(sq(uv.x/width)+sq(uv.y/(width*stretch)));
 return depth*(.29f*bell((r-1.29f)*2.38f)-bell(r*1.21f));
}
float hand(V q,float seed=0){
 if(control)return 0;
 V p=q+X*(.83f*seed);
 return .021f*noise(p*2.65f)+.008f*noise(p*6.7f)+.0039f*noise(p*15.7f);
}
template<class F>void dough(Stage& d,V c,M R,V size,V col,int res,float seed,F fx,float power=1.f){
 d.globe(DOUGHSKIN,res,res/2,[&](V q,float u,float v){
    V loc=V{spow(q.x,power),spow(q.y,power),spow(q.z,power)}*size;
    V pos=fx(q,loc*(1+hand(q,seed)));
    return Vertex{c+R*pos,col,loc+V{.391f*seed,0,.13f*seed}};
 });
}
struct Pose {
 float f,load,pressN,panic,tipUp,proud,clench,squash,roll,yaw,pitch;
 V head,root;M face;
 Pose(float t):f(t) {
   load=s(0,13,f);pressN=.22f+.78f*load;
   clench=gauss(f,11,5.5f)+.49f*gauss(f,42,5.8f);
   panic=pulse(46,60,70,84,f);
   squash=gauss(f,76,3.9f)-.39f*gauss(f,83,3.4f)+.15f*gauss(f,90,3.8f);
   tipUp=s(58,72,f);
   proud=s(98,114,f);
   roll=-.104f*gauss(f,10,6)+.16f*gauss(f,24,7)-.126f*gauss(f,38,7)+.046f*gauss(f,46,4)
        +.83f*sq(sat((f-45)/15));
   float drift=.1f*s(14,29,f)-.22f*s(29,43,f)+.16f*s(43,57,f);
   float lunge=.34f*s(55,75,f)-.17f*s(79,96,f)-.06f*proud;
   root={-.95f,0.f,-.08f};
   head={-.806f+drift+lunge, 2.058f-.13f*clench+.035f*sin(f*.246f)+.085f*panic-.09f*tipUp-.21f*squash+.13f*proud,
          .1f-.08f*clench+.07f*tipUp};
   yaw=.61f+.052f*sin(f*.143f)+.194f*tipUp-.435f*proud;
   pitch=-.254f-.079f*gauss(f,38,7)+.042f*clench+.051f*s(43,56,f)-.094f*tipUp+.111f*squash+.165f*proud;
   float rot=.1f*gauss(f,22,6)-.112f*gauss(f,37,7)-.147f*s(41,56,f)+.243f*tipUp-.118f*squash+.027f*proud;
   face=rz(rot)*ry(yaw)*rx(pitch);
 }
 V world(V q)const{return head+face*q;}
 V nose()const{return world({0,.093f,1.39f});}
 V tusk(float sign,float u)const{
   float lift=sign<0?0:tipUp;
   V a={sign*.49f,-.219f,1.128f},b={sign*.518f,-.86f,1.156f};
   V c={sign*(.673f+.287f*lift+.33f*lift*proud),-1.31f-.083f*squash,1.28f};
   V end={sign*(.764f+.33f*lift+.335f*lift*proud),-1.16f+.23f*lift-.1f*squash+.072f*lift*proud,1.735f+.103f*lift};
   if(sign<0){c.y+=.028f;end.y-=.043f;end.z-=.16f;}
   return world(bez(a,b,c,end,u));
 }
 V onNose()const{
   float rollX=sinf(roll),rollY=cosf(roll);
   // The pressed rims lift the grapefruit as it tries to roll out of its seat.
   float rise=-.021f+.035f*sq(load)+.035f*s(.045f,.164f,abs(roll))+.139f*s(.28f,.89f,roll)-.042f*s(47,52,f)+.025f*gauss(f,38,6);
   return nose()+V{.96f*rollX,.93f*rollY-.144f*pressN+.01f*panic+rise,.057f-.045f*rollX};
 }
 float flatten()const{return 1-.175f*squash;}
 float punch()const{return s(71,75,f);}
 V onIvory()const{
   return tusk(1,1)+V{.135f,rad*flatten()*(1.013f-.229f*punch()),-.022f};
 }
 V where()const{
   if(f<=60)return onNose();
   if(f>=72)return onIvory();
   V a=Pose(60).onNose(),b=Pose(72).onIvory();
   float t=(f-60)/12.f;
   return mix(a,b,t)+V{.044f,.92f,-.089f}*(t*(1-t));
 }
 M citrus()const{
  float spin=f<=60?-.989f*roll:-.989f*.83f-1.184f*ease(60,74,f,.13f)-.092f*gauss(f,76,3.71f)
       +.077f*gauss(f,82,3.65f)+.085f*proud;
  // Yaw the rolling grapefruit to bring the empty nose-print into the key light.
  return ry(.253f*s(59,78,f))*rz(spin)*ry(.28f+.096f*s(58,76,f))*rx(-.091f);
 }
};
V citrusDir(float a){return {cosf(a),sinf(a),0};}
void fruit(Stage& d,const Pose& a){
 V c=a.where();
 M A=a.citrus();
 V atNose=(ry(.28f)*rx(-.091f)).inv(-Y);
 V atTusk=Pose(86).citrus().inv(norm(V{-.19f,-.971f,.03f}));
 auto make=[&](V q,V col){
   float h=hand(q,6)*.648f
          +press(q,atNose,.38f,.22f*a.pressN,1.18f,.16f)
          +press(q,atTusk,.319f,.249f*a.punch(),1.13f,-.42f)
          +press(q,{-1,.42f,.18f},.18f,.058f,.76f,.8f);
   float lift=a.flatten();
   V rest=q*rad;
   V p=A*(rest*(1+h));
   p.x*=1/sqrtf(lift);p.y*=lift;p.z*=1/sqrtf(lift);
   // Warm, dark pockets of occlusion where the two prints touch the porous rind.
   float socket= min(.0f,h)*.73f;
   if(!control)col=col*V{1+.46f*socket,1+socket,1+socket};
   return Vertex{c+p,col,rest+X*2.12f};
 };
 const float cut=.524f,disc=sqrtf(1-cut*cut),tEnd=acosf(cut);
 d.grid(DOUGHSKIN,156,68,[&](float u,float v){
   float r=mix(pi-.00007f,tEnd,v);
   V q=citrusDir(u*tau)*sin(r)+Z*cos(r);
   V hue=mix(rgb(0xfe8913),rgb(0xffdd27),.54f+.31f*noise(q*3.1f)+.19f*q.z);
   if(!control){
     float pore=noise(q*32);
     hue=mix(hue,rgb(0xe46114),.48f*s(.32f,.77f,pore));
     q=q*(1-.011f*s(.54f,.83f,pore));
   }
   return make(q,hue);
 },true);
 // The knife took off one cheek. A thick pith lip frames nine squeezed ruby segments.
 d.grid(DOUGHSKIN,144,28,[&](float u,float v){
   V q=citrusDir(u*tau)*disc*v+Z*(cut+.029f*(1-s(.93f,1,v)));
   V col=mix(rgb(0xffecd0),rgb(0xffb718),s(.88f,.934f,v));
   return make(q,col);
 },true);
 for(int i=0;i<9;i++){
   auto segment=[&](float u,float v,float dz){
     float angle=(i+.5f)*tau/9.f+.11f;
     float w=(1-.26f*sq(2*v-1))*s(-.12f,.25f,v);
     float t=(.295f+.024f*w)*(2*u-1);
     float y=.05f+.652f*v-.024f*pow4(2*u-1);
     return citrusDir(angle+t)*y+Z*(cut+.039f+.037f*sqrtf(max(.0f,sinf(pi*u)*sinf(pi*v)))+dz);
   };
   V shell=mix(rgb(0xf72946),rgb(0xff745c),rnd(i+625)*.79f);
   d.grid(DOUGHSKIN,16,23,[&](float u,float v){
      float ease=sinf(5*pi*u+v*1.6f);
      V col=mix(shell,rgb(0xffc18d),.082f+.038f*ease+.188f*pow8(2*v-1));
      return make(segment(u,v,.004f*ease),col);
   });
   for(int j=0;j<5;j++){
     float x=rnd(311*i+17*j+36)*.78f+.11f,y=rnd(71*i+45*j+2)*.64f+.16f;
     d.globe(DOUGHSKIN,10,5,[&](V q,float u,float v){
       float size= j==2 && i%4==1 ? 1.62f:1.f;
       V p=segment(x+.029f*size*q.x,y+.046f*size*q.y,.009f*q.z);
       return make(p,size>1?ivory:mix(shell,rgb(0xffcca3),.37f));
     });
   }
 }
 // The leaf follows the same rotation as the peeled face.
 V root=norm(V{-.39f,1.f,-.077f}),side=norm(V{-.94f,-.26f,.07f});
 for(int i=0;i<2;i++){
    auto leaf=[&](float u,float v){
      float p=sinf(pi*v);
      V T=norm(root*(i?.42f:.21f)+side*(i?-.77f:1.06f));
      V B=norm(cross(T,Z));
      return root*.978f+T*((i?.43f:.6f)*v)+root*(.106f*p)+B*(u*(i?.122f:.176f)*p)+Z*(.041f*p*(abs(u)+.95f));
    };
    d.grid(DOUGHSKIN,24,18,[&](float u,float v){return make(leaf(2*u-1,v),i?rgb(0x46a238):rgb(0x7bc72c));});
    d.grid(DOUGHSKIN,6,16,[&](float u,float v){return make(leaf(.067f*(2*u-1),v)+Z*.016f,rgb(0xcada31));});
 }
}
void face(Stage& d,const Pose& a){
 const float f=a.f;
 M R=a.face;
 auto lumpAt=[&](V p,V b,V c,M B=M{},int slices=36,float rough=.035f){lump(d,a.world(p),b,c,R*B,slices,rough);};
 dough(d,a.head,R,{1.118f,.966f,.9f},turq,108,1,[&](V q,V p){
   float dents=press(q,{-.93f,.3f,.44f},.188f,.082f,.71f,-.39f)
              +press(q,{-.88f,.07f,.62f},.124f,.055f,.74f,-.4f)
              +press(q,{.06f,.98f,.28f},.24f,.082f,.9f,.68f);
   p.x*=1-.088f*q.y+.023f*a.clench;
   p.y*=1-.045f*a.clench-.026f*a.squash;
   return p*(1+dents);
 },.957f);
 // Lower jaw and the red pellet of a tongue, tucked under the two dough pads.
 float open=.16f+.088f*a.panic-.087f*gauss(f,76,5)+.083f*a.proud;
 lumpAt({0,-.427f-open*.45f,.727f},{.629f,.219f+.46f*open,.406f},turq);
 lumpAt({0,-.391f-open*.28f,.89f},{.451f-.201f*a.panic,open,.332f},ink);
 lumpAt({.014f,-.406f-open*.77f,1.089f},{.226f,.056f,.121f},rose,rx(.04f));
 for(float h:{-1.f,1.f}){
   // Each tooth is a curved taper with its own thigh and small round working tip.
   auto tusk=[&](float t){return a.tusk(h,t);};
   d.loft(DOUGHSKIN,46,28,[&](float u){
     float size=.174f-.127f*powf(u,1.36f)+.004f*sinf(13*u);
     return Vertex{tusk(u),mix(ivory,milk,u*.73f),V{size,size*.94f,0}};
   });
   lump(d,tusk(1),gray(.049f),milk,R,20,.017f);
   lumpAt({.861f*h,-.049f,.572f},{.202f,.127f,.063f},rose,ry(h*.86f),25);
   // The support and lid are separate lumps. Gaze anticipates the nose losing the ball.
   V socket={h*(h<0?.589f:.51f),.532f,.609f};
   float wink=(h<0?1.f:0.f)*pulse(110,114,118,124,f);
   float shut=sat(gauss(f,18,1.7f)+.29f*gauss(f,42,2.61f)+pulse(71,75,79,84,f)+wink);
   float alert=pulse(47,52,69,73,f)+.38f*pulse(83,87,96,102,f);
   float openness=(1-.973f*shut)*(1+.072f*alert-.09f*a.clench);
   float size=.305f;
   M B=R*ry(.052f*h);
   V cen=a.world(socket);
   lump(d,cen-B.z*.096f,{size+.05f,.381f,.287f},turq,B,48,.026f);
   if(openness>.352f){
     V eyeSize={size,size*1.09f*openness,size};
     lump(d,cen,eyeSize,milk,B,56,.018f);
     V to=B.inv(a.where()-cen);
     V dir=norm(to);
     dir=norm(mix(dir,V{-.265f,.114f,.974f},s(98,107,f)));
     dir=norm(mix(dir,V{-.89f*h,0,.94f},.113f));
     dir.x=std::clamp(dir.x,-.56f,.506f);dir.y=std::clamp(dir.y,-.52f,.518f);
     dir.z=sqrtf(max(.03f,1-sq(dir.x)-sq(dir.y)));
     M pupil=orient(dir);
     auto black=[&](V pos,V radius,V hue,int n){
       d.globe(DOUGHSKIN,n,n/2,[&](V q,float u,float v){
         V loc=pupil*(pos+q*radius)*1.132f;
         return Vertex{cen+B*(loc*V{1,openness,1}),hue,q*radius};
       });
     };
     black({0,0,.231f},{.156f,.171f,.078f},ink,40);
     black({-.048f,.064f,.293f},{.043f,.042f,.027f},milk,22);
     black({.053f,-.046f,.303f},gray(.017f),milk,16);
   }else{
     d.tube(DOUGHSKIN,24,11,[&](float t){return cen+B*V{.217f*(2*t-1),.053f*sinf(pi*t),.215f-.058f*sq(2*t-1)};},navy,.037f,.027f);
   }
   float brow=.053f*alert-.017f*a.clench-.08f*shut+.053f*a.proud;
   d.loft(DOUGHSKIN,18,9,[&](float u){
      float t=2*u-1;
      V pos=cen+B*V{h*.198f*t,.245f+brow+.043f*sinf(pi*u)+(.048f*a.clench-.042f*a.panic-.053f)*t,.143f-.053f*t};
      return Vertex{pos,navy,gray(.049f*powf(max(.001f,sinf(pi*u)),.41f))};
   });
   // Press several sockets into each cheek, then seat the whiskers in them.
   V neck={h*.325f,-.113f,1.023f};
   M C=R*rz(-.082f*h);
   V rr={.522f+.022f*a.pressN,.374f+.019f*a.clench,.423f};
   auto spot=[&](int i){return norm(V{h*(.33f+.17f*(i==1)),.07f+.342f*(1-i),.9f});};
   dough(d,a.world(neck),C,rr,puff,80,2+h,[&](V q,V p){
     float dip=press(q,{-h*.32f,.79f,.74f},.35f,.096f*a.pressN,.75f);
     for(int i=0;i<3;i++)dip+=press(q,spot(i),.112f,.108f);
     return p*(1+dip);
   },.905f);
   for(int j=0;j<3;j++){
     V snout=a.world(neck),q=spot(j);
     V b=snout+C*(q*rr*.884f);
     lump(d,b+C.z*.008f,gray(.057f),rgb(0x6ca89b),C,14,.032f);
     float w=.063f*sinf(.389f*f+j*1.15f)*(.14f+a.panic+abs(a.squash));
     float up=(1.f-j)*.199f-.117f+.019f*a.proud-w;
     V end=b+C*V{h*(.763f-.071f*abs(j-1))*(h>0?1.f-.44f*s(59,67,f):1.f),up-.069f,.174f};
     V mid=b+C*V{.314f*h,.089f+.52f*up,.087f};
     if(h>0 && f>=56) {
       V ahead=end-a.where();float spare=len(ahead);
       V deflection=norm(ahead)*max(0.f,.819f-spare);
       end+=deflection;
       mid+=deflection*.361f;
     }
     d.loft(DOUGHSKIN,27,9,[&](float u){
       V pos=bez(b,mid,end,u);
       return Vertex{pos,navy,gray(.031f-.021f*u+.004f*sinf(pi*u))};
     });
   }
 }
 // Keep the two lips of the thumb dent even after the fruit has gone.
 dough(d,a.nose(),R,{.411f,.253f,.291f},rgb(0x53264d),80,13,[&](V q,V p){
   float stamp=press(q,{.05f,1,.481f},.647f,.486f*a.pressN,.92f,-.08f)
      +press(q,{.46f,-.075f,1},.146f,.109f,1.53f,.74f)
      +press(q,{-.46f,-.075f,1},.146f,.109f,1.53f,-.74f);
   p.x*=1+.211f*q.y+.051f*a.pressN;p.y*=1-.086f*a.pressN;
   return p*(1+stamp);
 },.824f);
 for(float h:{-1.f,1.f})lumpAt({h*.173f,.064f,1.661f},{.049f,.065f,.038f},ink,rz(.587f*h),19);
}
void body(Stage&d,const Pose& a){
 V c=a.root;
 float f=a.f;
 V lift=a.head-c;
 // A squat pear of blue dough. The bottom ring never leaves the board.
 dough(d,c,M{},{1.18f,1.02f,.959f},blue,100,16,[&](V q,V p){
   float weight=.059f*a.clench+.081f*a.squash;
   p.x*=1-.24f*q.y+weight;
   p.z*=1-.16f*q.y+weight;
   float dint=press(q,{-.68f,.28f,.72f},.19f,.093f,1.36f,.73f)
             +press(q,{-.84f,.42f,.57f},.153f,.065f,1.49f,.87f);
   p=p*(1+dint);
   p.y=max(.009f,(p.y+.872f)*.926f*(1-weight));
   return p+V{lift.x,p.y*(lift.y-2.12f)*.31f,lift.z}*s(.01f,1.98f,p.y);
 },.92f);
 // The rump rolls into two flattened fans.
 V tail=c+V{-1.276f,.243f,-.071f};
 lump(d,tail,{.704f,.305f,.501f},blue,rz(-.14f),56,.052f);
 for(float side:{-1.f,1.f}){
   float flip=.064f*sinf(.32f*f+side*.63f)+.243f*a.panic+.143f*a.proud;
   V start=tail+V{-.308f,.032f,0};
   M R=rz(-.371f-.237f*side-flip)*ry(.578f*side)*rx(.851f*side);
   dough(d,start,R,{.566f,.121f,.335f},turq,48,20+side,[&](V q,V p){
      p.z*=1-.39f*q.x;p.y+=.049f*cosf(q.z*8);p.x-=.374f;
      p.y+=.155f*sq(p.x);
      return p;
   });
 }
 // Three overlapping soft coils take the squeeze between shoulders and chin.
 for(int i=0;i<(control?1:3);i++){
   V col=i==0?cherry:i==1?lemon:cherry;
   float t=control?.541f:.464f+.076f*i;
   V ctr=c+lift*t;
   d.grid(DOUGHSKIN,126,24,[&](float u,float v){
     float theta=tau*u;
     V normal={sinf(theta),0,cosf(theta)};
     float x=1.225f-.078f*i+.062f*a.squash+.027f*a.clench;
     float height=spow(sin(tau*v),.89f);
     float R=spow(cos(tau*v),.84f);
     V uv=normal+V{0,.08f*height+.15f*i,0};
     float pinch=control?0.f:.011f*noise(uv*5.f)+.02f*sinf(theta*7+i*.83f);
     float y=(control?.245f:.096f)*height*(1-.29f*a.squash);
     y+=.039f*sinf(4.f*theta)+.043f*sinf(8.f*theta)+pinch*.83f;
     float xradius=control?1.076f-.177f*height:x-.095f;
     V p=normal*(xradius+.137f*R+pinch);
     p.z*=.865f;p.y=y;
     p.x+=(lift.x*.63f+.106f)*y;
     return Vertex{ctr+p,control?(abs(height)<.39f?lemon:cherry):col,uv};
   },true,true);
 }
 // Opposed paddles, parallel grooves pinched into each palm.
 for(float h:{-1.f,1.f}){
   bool near=h<0;
   float reach=near?gauss(f,25,5.6f):gauss(f,38,6.5f);
   float swing=(near? .78f:.238f)*a.proud+(near?.468f:.332f)*a.panic+
        (near?.121f:.102f)*reach;
   if(near)swing+=.077f*sinf((f-107)*.49f)*pulse(104,110,122,131,f);
   float flap=(near?1.f:-1.f)*.102f*sinf(f*.267f)*a.panic+.047f*a.squash;
   float alpha=h*(swing*1.77f-.465f+flap);
   V shoulder=c+V{h*(near?.654f:.78f)+lift.x*.253f,.698f-.046f*a.clench-.027f*a.squash,near?.668f:.136f};
   M R=rz(alpha)*ry(h*(near?-.536f:-.378f))*rx((.685f-.37f*swing)*h);
   dough(d,shoulder,R,{.748f,.267f,.34f},turq,78,29+2*h,[&](V q,V p){
     p.x=(.536f+p.x)*h;
     p.z*=1+.29f*q.x;
     p.y*=1-.265f*q.x;
     p.y+=.16f*sq(q.x)-.146f-.036f*sq(p.x);
     float end=s(-.26f,.76f,q.x);
     float grooved=control?0:end*(bell((q.z-.272f)*10)+bell((q.z+.32f)*11));
     p.y*=1-.49f*grooved;p.x*=1-.082f*grooved;
     float height=(R*p).y+shoulder.y;
     if(height<.006f){
       p+=R.inv(Y*(.006f-height)); p.z*=1+.24f*sat(.03f-height);
     }
     return p;
   },.857f);
 }
}
void arena(Stage&d,const Pose&a){
 // Scraped play table, low dough rostrum and distant yellow tubs.
 d.grid(BOARD,32,16,[&](float u,float v){V p={40*u-20,-.331f,18*v-10};return Vertex{p,rgb(0x4b9abc),p};});
 V c={-.42f,0.f,-.81f};
 turn(d,BOARD,c,{},rgb(0xffda76),{{-.29f,.18f},{-.29f,3.018f},{-.091f,3.087f},{-.047f,3.068f},{0,3.02f},{0,.01f}},126);
 d.ell(BOARD,c,{2.997f,.001f,2.997f},rgb(0xffdd8c),{},64);
 d.ring(DOUGHSKIN,c-Y*.173f,rx(.5f*pi),3.052f,.118f,cherry,120,14);
 d.ring(DOUGHSKIN,c-Y*.046f,rx(.5f*pi),3.04f,.046f,ivory,120,14);
 for(int i=-7;i<=7;i++){
   V C={i*2.08f,.31f,-11.85f};
   box(d,LAMP,C,{1.045f,8,.12f},i%2?rgb(0xffecc3):rgb(0xc9f5ff));
 }
 for(int group:{-1,1}){
   V bucket={group*5.3f,-.316f,-4.98f};
   V hue=group==1?pool:rose;
   turn(d,PLASTIC,bucket,{},lemon,{{0,.1f},{.009f,1.161f},{.154f,1.209f},{2.032f,1.307f},{2.132f,1.365f},{2.189f,.08f}},48);
   turn(d,PLASTIC,bucket,{},hue,{{2.1f,1.38f},{2.116f,1.421f},{2.314f,1.425f},{2.395f,1.321f},{2.296f,1.145f},{2.294f,.001f}},48);
   d.ring(PLASTIC,bucket+Y*2.346f,rx(pi/2),1.345f,.044f,milk,48,8);
 }
 for(int j=-2;j<=2;j++){
   V l{j*8.f-4,5.437f,-6.11f},r=l+X*8.f;
   auto rope=[&](float t){return mix(l,r,t)-Y*(1.12f*sinf(pi*t));};
   d.tube(CLOTH,34,7,rope,warm,.04f);
   for(int i=0;i<9;i++){
     float t=(i+.5f)/9;
     V centre=rope(t),left=rope(t-.048f),right=rope(t+.048f);
     V point=centre+V{.111f*bipolar(i*21+4),-.857f,.04f};
     V hue=hues[(i+3*j+12)%6];
     d.grid(CLOTH,3,5,[&](float u,float v){
      V p=mix(mix(left,right,u),point,v)+Z*(.145f*sinf(v*pi));
      return Vertex{p,hue,p};});
   }
 }
 // Cut-out scraps from pressing the rostrum.
 if(!getenv("NOSTAR"))for(int i=0;i<4;i++){
   V pos[]={{1.538f,.031f,.343f},{.834f,.037f,1.322f},{-2.941f,.028f,.171f},{2.059f,.029f,-.737f}};
   V col[]={cherry,orange,grape,pool};
   float size[]={.233f,.147f,.211f,.172f};
   d.grid(DOUGHSKIN,64,10,[&](float u,float v){
      float theta=tau*u;
      float r=size[i]*(.776f+.23f*cos(5*theta+i))*s(.0f,.29f,v)*(1-.998f*s(.75f,1.f,v));
      V local={r*cos(theta),.032f*(2*s(.14f,.88f,v)-1)+.011f*sinf(pi*v),r*sin(theta)};
      return Vertex{pos[i]+local,col[i],local};
   },true);
 }
 for(int i=0;i<100;i++){
   int n=i*53+212;
   float r=.012f+.053f*pow4(rnd(n)),x=3.657f*bipolar(n+1),z=-.41f+3.08f*bipolar(n+2);
   if(x<.34f&&x>-2.42f&&z<1.48f)continue;
   V P={x,0,z};P.y=(len(P-c)<2.96f?0:-.331f)+r*.471f;
   lump(d,P,{1.48f*r,.65f*r,r},hues[(i+5)%6],ry(34*i),10,.17f);
 }
}
} // namespace balance
void fruitAct(Stage&d){
 using namespace balance;
 Pose a(d.frame);
 float f=a.f;
 float chase=s(46,78,f),push=s(70,126,f);
 float cx=-.474f+.43f*chase+.079f*push;
 V target={cx,2.034f-.259f*chase-.112f*push,.37f};
 d.view(target+V{-1.93f+2.62f*s(17,78,f)+.51f*push,1.94f+.19f*chase,13.75f}+V{getenv("SIDE")?float(atof(getenv("SIDE"))):0.f,0,0},target,
        8.568f-.229f*chase-1.094f*push,target+Z*.41f,47.f,-.007f);
 d.sun({-.91f,1.37f,.712f},{cx,1.4f,.19f},10.f);
 d.fogStart=1.59f;d.fogEnd=10.f;d.fogAmount=.463f;d.fogColour=rgb(0xa4d6e0);
 d.sky=rgb(0x9db6e9);d.ground=rgb(0xf7a87d);d.ambient=.31f;d.fill=.154f;d.keep=1.41f;
 d.key={1.04f,.987f,.842f};d.edge={.586f,.658f,.78f};d.vignette=.532f;d.aoStrength=1.16f;d.grain=2.21f;d.bloom=.028f;d.softness=.173f;
 d.zenith=rgb(0xb2f4ff);d.horizon=rgb(0xffdc99);
 arena(d,a);body(d,a);face(d,a);fruit(d,a);
}
