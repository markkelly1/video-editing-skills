#pragma once
namespace mailroom {
const V skin=rgb(0xeeb584),peach=rgb(0xffc89a),rouge=rgb(0xc95953),toffee=rgb(0x8f4030),dark=rgb(0x2b1923),gold=rgb(0xebaf58),wire=rgb(0x70462e),lips=rgb(0xab4243),bone=rgb(0xfff2c8),uniform=rgb(0x124055),lapel=rgb(0x1d686b),coal=rgb(0x12152a),black=rgb(0x0c0c1d),ink=rgb(0x152b74);
const V well{2.213f,.054f,1.11f};
struct Blast{
 float f,approach,recoil,wake,stare,fling,roll,drop,blink,extent,opening,smile,upper,curl;
 int plate;
 M B;
 V head;
 Blast(float frame):f(frame){
   approach=s(0,31,f);
   recoil=s(42,74,f)-.32f*s(86,106,f);
   wake=pulse(42,56,75,104,f);stare=s(72,92,f);
   fling=sat((f-48)/32);roll=ease(80,112,f,.41f);drop=s(105,119,f);
   blink=1-.954f*(pulse(36,40,42,46,f)+pulse(68,71,74,78,f)+pulse(117,120,124,128,f));
   head={.17f-.482f*approach+1.03f*recoil,1.667f-.134f*approach+.138f*wake-.105f*stare,.042f+.182f*approach};
   B=rz(.118f*approach-.452f*recoil+.154f*stare)*ry(-.406f-.307f*approach+.961f*stare)*rx(.023f+.152f*stare-.176f*wake);
   // Each row is a separate face plate. The first field is its first exposure.
   constexpr float plates[][6]={{0,0,.092f,.92f,-.02f,.11f},{14,.02f,.19f,.73f,-.05f,.24f},{24,.01f,.128f,.34f,.01f,.18f},{32,0,.071f,.66f,.02f,.07f},{40,-.1f,.04f,.01f,.02f,-.06f},{44,.251f,.122f,.015f,.015f,.137f},{50,.597f,.247f,.055f,.067f,.394f},{60,1.099f,.372f,.11f,.098f,.638f},{76,.79f,.254f,.06f,.04f,.421f},{82,.377f,.118f,.02f,-.073f,.219f},{88,.124f,.083f,-.126f,-.126f,.043f},{96,.045f,.054f,-.29f,-.11f,-.04f},{116,.086f,.224f,-.15f,.03f,.03f},{126,.01f,.085f,-.396f,-.087f,-.151f},{136,0,.034f,-.58f,-.902f,-.074f}};
   plate=0;while(plate<14&&plates[plate+1][0]<=f)plate++;
   auto attr=[&](int n){float r=plates[0][n];for(int i=1;i<15;i++)r+=(plates[i][n]-plates[i-1][n])*s(plates[i][0]-5,plates[i][0]+5,f);
     return control?r:plates[plate][n];};
   extent=attr(1);opening=attr(2);smile=attr(3);upper=attr(4);curl=attr(5);
 }
 V at(V p)const{return head+B*p;}
};
void station(Stage&d,Blast&a){
 box(d,WOOD,{0,-.162f,0},{5.01f,.162f,2.3f},rgb(0x81412d));
 box(d,GOLD,{0,-.11f,2.315f},{5.1f,.038f,.035f},gold);
 for(int j=-4;j<=4;j++){
   float x=j*2.2f;
   box(d,LAMP,{x,2.9f,-5.3f},{1.045f,2.86f,.059f},j%2?rgb(0x88c5d5):rgb(0xffdc92));
   box(d,WOOD,{x-1.1f,2.9f,-5.1f},{.07f,4.88f,.08f},lapel);
   box(d,WOOD,{x,2.9f,-5.1f},{.031f,4.88f,.071f},uniform);
   box(d,WOOD,{x,.746f,-4.92f},{1.1f,.93f,.09f},uniform);
   for(int i=0;i<=3;i++)box(d,WOOD,{x,1.48f+i*.87f,-5.119f},{1.1f,.042f,.09f},uniform);
   d.tube(WOOD,44,9,[&](float u){return V{x+1.05f*cosf(pi*u),2.36f+1.05f*sinf(pi*u),-5};},lapel,.08f);
 }
 for(float x:{-4.4f,4.4f}){
   V o{x,0,-2.1f};turn(d,WOOD,o,{},uniform,{{-.1f,.21f},{1,.2f},{1.28f,.245f},{1.33f,.25f},{1.43f,.19f},{4.1f,.16f}});
   for(int i=0;i<23;i++){
    V c{x*.69f,1.98f+.112f*i,-3.519f};box(d,WOOD,c,{.989f,.054f,.073f},coal);
    for(int j=0;j<8;j++)box(d,WOOD,c+V{.24f*j-.811f,0,.075f},{.03f+.056f*rnd(i*18+j),.021f,.01f},i%5?bone:gold);
   }
 }
 V dial{2.1f,2.77f,-2.57f};
 d.ell(WOOD,dial,{.801f,.801f,.118f},bone,{},48);
 d.ring(GOLD,dial,{},.793f,.083f,gold,49,9);
 for(int i=0;i<60;i++){
    M R=rz(tau*i/60);
    box(d,WOOD,dial+R.y*.68f+Z*.069f,{.017f,i%5?.033f:.084f,.018f},dark,R);
 }
 for(float r:{-1.41f,.573f}){
    M R=rz(r);d.bar(METALDARK,dial+Z*.132f,dial+R.y*(r<0?.463f:.592f)+Z*.133f,.034f,coal);
 }
 for(int i=0;i<3;i++){
   V c{-.374f+.13f*i,.021f+.023f*i,1.31f+.033f*i};M R=ry(.35f-.43f*i);
   box(d,LINEN,c,{.54f,.012f,.284f},i%2?rgb(0xb36a47):bone,R);
   for(int j=0;j<8;j++)box(d,LINEN,c+R*V{-.29f+.017f*j,.013f,.053f*j-.21f},{.19f,.001f,.01f},wire,R);
 }
 V root{-2.363f,0,.81f},pipe={-2.113f,1.122f,.79f};
 turn(d,GOLD,root,{},gold,{{0,.469f},{.089f,.441f},{.146f,.246f},{.178f,.174f},{.27f,.139f},{.77f,.121f}});
 d.tube(GOLD,25,16,[&](float t){return bez(root+Y*.764f,root+Y*1.129f,pipe,t);},gold,.123f);
 M B=rz(-1.485f)*rx(.39f);V bell=pipe+B.y*.833f;
 auto flare=[](float u){return .122f+.41f*u*u*u;};
 d.grid(GOLD,61,28,[&](float u,float v){float r=flare(v);V q{r*cosf(tau*u),.833f*v,r*sinf(tau*u)};return Vertex{pipe+B*q,gold,q};},true);
 d.grid(METALDARK,61,28,[&](float u,float v){float r=flare(v)-.041f;V q{r*cosf(tau*u),.831f*v,r*sinf(tau*u)};return Vertex{pipe+B*q,mix(coal,wire,v*v),q};},true);
 d.ring(GOLD,bell,B*rx(pi/2),.517f,.039f,gold,52,9);
 d.ring(GOLD,pipe,B*rx(pi/2),.133f,.046f,gold,24,8);
 for(int i=0;i<2;i++)d.ring(GOLD,root+Y*(.304f+.276f*i),rx(pi/2),.136f,.028f,gold,23,6);
}
void coat(Stage&d,const Blast&a){
 V c{.126f,-.221f,-.154f};M R=rz(.203f*a.approach-.31f*a.recoil);
 d.globe(CLOTH,48,29,[&](V q,float u,float v){V z=q*V{1.06f,1.16f,.536f};z.x*=1+.36f*q.y;return Vertex{c+R*z,uniform,z};});
 V collar=c+R*Y*.897f;
 d.ell(CLOTH,collar,{.556f,.339f,.462f},bone,R,28);
 for(float h:{-1.f,1.f}){
   d.ell(CLOTH,collar+R*V{h*.496f,-.169f,.289f},{.183f,.514f,.149f},lapel,R*rz(-.733f*h));
   d.ell(THREAD,collar+R*V{h*.149f,-.064f,.502f},{.19f,.124f,.107f},rouge,R*rz(.41f*h));
   V palm{h*1.153f+.123f,.166f,.62f};
   V arm=c+R*V{.765f*h,.619f,0};
   d.loft(CLOTH,25,21,[&](float t){float r=.29f-.088f*t+.024f*sinf(t*41);return Vertex{bez(arm,arm+V{h*.65f,-.29f,.03f},palm,t),uniform,gray(r)};});
   d.ell(WOOD,palm,{.264f,.136f,.27f},skin);
   for(int i=0;i<4;i++){
     V tip=palm+V{h*(i-1.5f)*.129f,-.043f,.224f};
     d.ell(WOOD,tip,{.069f,.098f,.192f},skin,ry(h*(i-1.5f)*.071f));
     d.ell(MASK,tip+V{0,.067f,.093f},{.044f,.024f,.068f},peach);
   }
   d.ell(WOOD,palm+V{-.221f*h,-.041f,-.005f},{.097f,.12f,.16f},skin,ry(-h*.86f));
 }
 d.ell(THREAD,collar+R*V{0,-.054f,.534f},{.102f,.111f,.117f},toffee);
}
void top(Stage&d,const Blast&a){
 auto part=[&](int m,V q,V r,V hue,M R={},int n=26){d.ell(m,a.at(q),r,hue,a.B*R,n);};
 part(WOOD,{0,.225f,-.09f},{.821f,.69f,.662f},dark,{},42);
 part(WOOD,{0,.197f,.014f},{.778f,.66f,.69f},skin,{},46);
 for(float h:{-1.f,1.f}){
   part(WOOD,{h*.781f,.025f,0},{.173f,.282f,.139f},skin);
   part(WOOD,{h*.804f,.043f,.109f},{.099f,.17f,.063f},rouge);
   part(WOOD,{h*.68f,.265f,.181f},{.086f,.311f,.163f},dark,rz(h*.321f));
   V o{h*.298f,.202f,.609f};
   part(WOOD,o-Z*.054f,{.317f,.332f,.226f},toffee);
   part(GLAZE,o,{.25f,.283f*a.blink,.234f},bone,{},36);
   M gaze=ry(-.419f+.91f*a.stare-.072f*h)*rx(.173f-.425f*a.wake+.25f*a.stare);
   V pupil=o+(gaze.z*V{1,a.blink,1})*.204f;
   part(EYE,pupil,{.117f,.141f*a.blink,.067f},dark,gaze,31);
   if(a.blink>.56f)part(BRIGHT,pupil+gaze*V{-.029f,.048f,.06f},{.027f,.035f*a.blink,.016f},bone);
   M turn=rz((.102f-.39f*a.wake-.28f*a.stare)*h);
   part(WOOD,o+V{0,.29f+.066f*a.wake-.054f*a.stare*h,.038f},{.237f,.049f,.073f},dark,turn);
 }
 V cap=a.at({0,.599f,0});M R=a.B*rz(-.072f+.127f*a.wake);
 cap+=Y*.263f*bell((a.f-63)/9.31f);
 turn(d,CLOTH,cap,R,uniform,{{-.04f,.717f},{.146f,.744f},{.218f,.899f},{.319f,.91f},{.386f,.81f},{.413f,.002f}},45);
 d.ell(GLAZE,cap+R*V{0,-.005f,.469f},{.705f,.079f,.54f},coal,R*rx(.079f),38);
 d.ring(GOLD,cap+R.y*.144f,R*rx(pi/2),.737f,.031f,gold,46,7);
 V wheel=cap+R*V{0,.242f,.928f};
 d.ring(GOLD,wheel,R,.103f,.027f,gold,23,7);
 for(int i=0;i<6;i++)d.bar(GOLD,wheel,wheel+R*rz(i*tau/6)*X*.096f,.012f,gold);
 for(float h:{-1.f,1.f})for(int i=0;i<3;i++)d.ell(GOLD,wheel+R*V{h*(.17f+.032f*i),.044f*i-.047f,-.031f},{.096f+.022f*i,.022f,.029f},gold,R*rz(.144f*h),16);
}
}
namespace mailroom {
void exchangePlate(Stage&d,const Blast&a){
 float L=a.extent,Q=a.opening,S=a.smile,F=a.curl;
 // Each mouth and its cheeks occupy a single rigid plate below the eye line.
 float lower=.833f+.53f*Q-.137f*L;
 // The eye block and its replacement jaw have complementary stepped rebates.
 // All expressions share the same seat, including the temple keys and sunk pin holes.
 auto seat=[](float b){
   float cheek=abs(b);
   float step=.059f*s(.67f,.746f,cheek)-.049f*s(1.109f,1.176f,cheek);
   return V{.849f*sinf(b),-.099f+step,.803f*cosf(b)-.012f};
 };
 auto shell=[&](float b,float v,float margin=0.f){
   float wide=sinf(pi*v),ridge=control?0:.022f*cosf((4+(a.plate%3))*pi*v-.84f*b);
   float radius=powf(max(.0001f,1-powf(v,2.82f)),.411f);
   float jawWing=control?wide:powf(max(.00001f,wide),.584f);
   float x=.78f*sinf(b)*radius*(1+.15f*wide+.38f*L*wide);
   float y=.041f-v*lower+.146f*F*sin(2.1f*b)*wide;
   float z=.752f*cosf(b)*radius+.061f*wide-.018f;
   x+=.332f*L*jawWing*sq(sinf(b));
   z+=.17f*L*wide-.4f*L*jawWing*sq(sinf(b));
   if(!control){
    float plane=(a.plate%3==0?.594f:a.plate%3==1?.429f:.714f);
    float chamfer=max(0.f,1-abs(v-plane)*4.52f);
    x+=.13f*F*wide*cosf(3*b)+.102f*L*sinf(6*pi*v)*sq(sinf(b))*jawWing+.068f*chamfer*L*sq(sinf(b));
    z+=.089f*L*sinf(6*pi*v)*sq(sinf(b))*jawWing+.027f*noise(V{b*4,v*5,.76f*a.plate})+ridge*wide;
    y+=.018f*sinf(b*4)*wide+.012f*noise(V{4*b,3*v,.36f*a.plate});
   }
   V edge{sinf(b),0,cosf(b)};
   if(control)return V{x,y,z}+edge*margin;
   float t=s(.062f,.289f,v);
   V shoulder=seat(b)-Y*(v*.489f)+edge*(.022f*s(0,.024f,v)+.042f*v);
   V carved{x,min(y,shoulder.y-.006f),z};
   return mix(shoulder,carved,t)+edge*margin;
 };
 d.grid(MASK,128,48,[&](float u,float v){
    float b=tau*(u-.5f);
    V q=shell(b,v);
    float blush=bell((abs(b)-.78f)/.426f)*bell((v-.354f)/.24f);
    V hue=mix(skin,rouge,blush*(.52f+.41f*L));
    if(!control){
     float patch=.039f*noise(V{b*16,v*3.1f,.44f*a.plate});
     hue=hue*(.994f+patch+.123f*(1-s(0,.041f,v)));
    }
    return Vertex{a.at(q),hue,q};
 },true,false,control?0:.241f);
 if(!control){
   // A hard bevel catches the light even while the glasses cross the cheek.
   auto lip=[&](float h,float radius,float h2,float r2,V hue){
      d.grid(MASK,128,1,[&](float u,float v){
        float b=tau*(u-.5f);
        V q=seat(b)+Y*mix(h,h2,v)+V{sinf(b),0,cosf(b)}*mix(radius,r2,v);
        return Vertex{a.at(q),hue,q};
      },true);
   };
   lip(.169f,-.147f,.086f,-.026f,skin);
   lip(.086f,-.026f,.064f,-.016f,peach);
   lip(.064f,-.016f,.044f,-.029f,skin);
   lip(.044f,-.029f,.035f,-.069f,toffee);
   lip(.035f,-.069f,-.003f,-.069f,dark);
   lip(-.003f,-.069f,0,0,toffee);
   for(float h:{-1.f,1.f}){
      V q=seat(.947f*h)-Y*.055f;
      M B=a.B*ry(h*.947f);
      V socket=a.at(q)-B.z*.011f;
      d.bar(WOOD,socket-B.z*.092f,socket+B.z*.046f,.09f,toffee,19,.074f);
      d.ell(WOOD,socket+B.z*.045f,{.087f,.087f,.043f},toffee,B,21);
      d.ring(GOLD,socket+B.z*.076f,B,.062f,.012f,gold,24,7);
      d.ell(GOLD,socket+B.z*.082f,{.052f,.052f,.023f},gold,B,18);
      d.ell(WOOD,socket+B.z*.103f,{.042f,.011f,.006f},dark,B*rz(-.579f*h),10);
      for(int j=0;j<3+a.plate%3;j++){
        auto crease=[&](float u){float b=h*(.558f+.073f*j+(.516f+.37f*L)*u);
         float v=.58f-.083f*j+.076f*sinf(u*pi*1.8f)-u*(.143f+.033f*L);
         return a.at(shell(b,v,.016f));};
        d.loft(MASK,15,6,[&](float t){return Vertex{crease(t),j%2?toffee:peach,gray(.026f*sin(t*pi))};});
      }
   }
 }
 auto mouth=[&](float u,float v,float height=.046f){
    float b=(u-.5f)*(1.02f+.58f*S+.11f*L);
    float y=.536f+.029f*L-.206f*S*sq(2*u-1)+Q*(2*v-1)*powf(max(.0002f,sin(pi*u)),.52f);
    V p=shell(b,y,height);
    return a.at(p);
 };
 d.grid(WOOD,42,15,[&](float u,float v){
    V col=v>.694f&&u>.24f&&u<.73f?rouge:v<.283f&&S>.21f?bone:dark;
    V q=mouth(u,v);
    return Vertex{q,col,{u,v,0}};
 });
 for(float h:{0.f,1.f})d.loft(MASK,38,10,[&](float u){
   float w=.016f+(.024f+h*.021f)*sinf(pi*u);
   return Vertex{mouth(u,h,.058f),lips,gray(w)};
 });
 if(a.f>121){
   for(int i=0;i<14;i++){
     float r=.017f+.064f*rnd(438*i+71),t=sat((a.f-122-5*rnd(i*12+4))/3);
     if(t<=0)continue;
     float u=.39f+.737f*rnd(8*i+6),v=.13f+.413f*rnd(8*i+7)+.11f*s(123,143,a.f);
     V q=shell(u,v,.011f);
     d.ell(GLAZE,a.at(q),V{.81f,1.23f,.59f}*(r*t),ink,a.B*ry(u),15);
   }
   d.ell(GLAZE,a.at({-.022f,-.096f,1.079f}),V{.053f,.071f,.038f},ink,a.B,16);
 }
 d.ell(MASK,a.at({-.025f,-.032f,.801f+.026f*L}),{.168f,.214f,.291f},rgb(0xf29566),a.B*rx(.204f),27);
 for(float h:{-1.f,1.f})d.ell(WOOD,a.at({h*.094f,-.185f,.934f}),{.042f,.031f,.037f},toffee,a.B,15);
}
void spectacles(Stage&d,const Blast&a){
 V start=a.at({0,.202f,.906f});
 V end{1.026f,.338f,1.437f};
 float u=a.fling,t=a.roll;
 V place=mix(start,end,u)+V{.81f*u*(1-u),1.36f*u*(1-u),3.39f*u*(1-u)};
 place+=V{1.16f*t,.315f*abs(sinf(t*2.4f*pi))*(1-t)+.71f*s(92,106,a.f)-.41f*a.drop,.19f*sinf(t*pi)};
 M B=rz(.118f*a.approach-.452f*a.recoil+.154f*a.stare+u*6.53f+t*3.845f)*ry(-.406f-.307f*a.approach+.96f*a.stare+u*.557f+.91f*t)*rx(.023f+.152f*a.stare-.176f*a.wake+.56f*u-.21f*t);
 float catchGlass=s(98,109,a.f);
 M landing=rz(1.547f)*ry(.032f)*rx(-.021f);
 auto aim=[&](V g){return norm(mix(g,landing.x,catchGlass));};
 if(catchGlass>0){
  V e=aim(B.x);V up=norm(mix(B.y,landing.y,catchGlass));V z=norm(cross(e,up));
  B={e,cross(z,e),z};
 }
 float clear=.31f*sqrtf(sq(B.x.y)+sq(B.y.y))+.317f*abs(B.x.y)+.024f;
 place.y=max(place.y,clear);
 place=mix(place,well+V{.015f,.976f-.234f*a.drop,.005f},catchGlass);
 for(float h:{-1.f,1.f}){
    float tipY=B.x.y*h*.778f-.223f*B.y.y-.886f*B.z.y*(1-.67f*s(51,78,a.f))*(h<0?1-.87f*catchGlass:1);
    place.y=max(place.y,.034f-tipY);
 }
 V top=well+Y*.676f;
 turn(d,GLAZE,well,{},ink,{{-.041f,.086f},{-.031f,.351f},{.069f,.437f},{.346f,.439f},{.449f,.392f},{.516f,.323f},{.66f,.334f},{.67f,.296f},{.42f,.298f}},24,.741f);
 d.ring(GOLD,top,rx(pi/2),.324f,.046f,gold,36,8);
 d.ell(GLAZE,top-Y*.064f,{.326f,.042f,.326f},black,{},24);
 d.ring(GOLD,well+Y*.104f,rx(pi/2),.434f,.024f,gold,32,8);
 d.tube(METALDARK,12,9,[&](float t){return place+B*V{-.099f+.198f*t,.066f*sinf(pi*t),0};},wire,.026f);
 for(float h:{-1.f,1.f}){
   V o=place+B*X*(h*.314f);
   d.ring(METALDARK,o,B,.288f,.032f,wire,46,10);
   d.ring(GOLD,o+B.z*.026f,B,.274f,.011f,gold,45,6);
   V p=o+B.x*(h*.292f);
   d.ell(GOLD,p,gray(.057f),gold,{},13);
   d.tube(METALDARK,19,7,[&](float t){return p+B*V{h*.172f*t,-.113f*t-.11f*pow4(t),-.886f*t*(1-.67f*s(51,78,a.f))*(h<0?1-.87f*catchGlass:1)};},wire,.021f);
 }
 for(int i=0;i<28;i++){
   int k=213*i+601;
   float t=sat((a.f-110-5*rnd(k))/(13+16*rnd(k+1)));
   if(t<=0)continue;
   float rad=.021f+.044f*rnd(k+2);
   V q=top+V{(-1.36f+1.88f*bipolar(k+4))*t,(2.6f+4.8f*rnd(k+5))*t*(1-t)-.76f*t,1.3f*bipolar(k)*t};
   float fall=s(.045f,.01f,q.y);q.y=max(.019f,q.y);
   d.ell(GLAZE,q,V{1+.94f*fall,1.35f-1.12f*fall,1+.86f*fall}*rad,ink,rz(.21f*k),10);
 }
}
}
void reply(Stage&d){
 using namespace mailroom;
 Blast a(d.frame);
 float t=s(1,116,a.f),w=s(74,106,a.f);
 V target{-.286f+.608f*w+.154f*a.wake,1.43f-.104f*w+.241f*a.wake-.29f*pulse(65,77,89,106,a.f),.29f};
 d.view(target+V{2.53f-4.86f*t,1.053f+1.011f*w,8.39f},target,5.98f+.72f*w+.26f*a.wake,target+Z*.471f,47,-.015f+.036f*a.wake);
 d.sun({.661f,1.21f,.893f},target,7.37f);
 d.key={1.03f,.807f,.69f};d.edge={.92f,.643f,.411f};d.fill=.16f;d.ambient=.33f;d.sky=rgb(0x96bfd2);d.ground=rgb(0xcb7655);d.vignette=.742f;d.aoStrength=1.067f;
 d.fogStart=1.06f;d.fogEnd=5.18f;d.fogAmount=.41f;d.fogColour=rgb(0x316378);d.keep=.792f;d.grain=2.32f;d.bloom=.055f;
 station(d,a);coat(d,a);top(d,a);exchangePlate(d,a);spectacles(d,a);
}
