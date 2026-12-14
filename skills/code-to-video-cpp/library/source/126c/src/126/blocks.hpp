#pragma once
#include "city.hpp"

void Set::shop(float W,int j,int seed) {
 RNG rand{(uint32_t)seed};
 V wall=mix(rgb(0x7c7771),rgb(0x514b42),rand());
 V tint=j%3==0?V(.44,.9,1):j%3==2?fire:amber;
 float amp=.4f+rand()*.92f;
 V bulb=tint*amp;
 // Parapets, recessed sash windows, projecting air conditioners, pipes, fire escapes.
 int floorCount=clamp(int((a.o.z*.4f+1)),3,13);
 box({0,1.67f*floorCount+3.55f,-2.15f},{W,3.34f*floorCount,4.12f},V(.011,.021,.031)*rand(.5,1.9));
 for(int i=0;i<floorCount;i++){
  float y=3.77f+3.34f*i,inv=1/(.6f+i*i);
  V col=wall*V(.033,.065,.095)+tint*(inv*.026f*amp);
  box({0,y+1.55f,-.055f},{W-.065f,3.25f,.083f},col);
  box({0,y+.014f,.083f},{W,.14f,.28f},col*1.32f);
  box({0,y+.125f,.06f},{W,.057f,.215f},ink);
  int N=W>5.4?3:2;
  for(int k=0;k<N;k++){
   float x=W*((k+.5f)/N-.5f),w=W/N*.78f;
   bool lit=rand()<.265f;
   V glass=lit?mix(amber,snow,rand()>.34f?.96f:.018f)*rand(.09f,1.35f):V(.004,.011,.017)*rand(.37,1.24);
   box({x,y+1.67f,.05f},{w+.22f,1.99f,.13f},col*.34f);
   box({x,y+1.67f,.119f},{w,1.76f,.025f},glass);
   if(lit){
    float stop=rand(.12,1.41);
    box({x,y+2.56f-stop*.5f,.153f},{w,stop,.02f},glass*.38f);
    for(float o=0;o<stop;o+=.078f)wire({x-w*.5f,y+2.56f-o,.171f},{x+w*.5f,y+2.56f-o,.171f},.007,glass*.09f);
    if(rand()<.56f)box({x+w*.31f,y+1.25f,.185f},{w*.28f,1.01f,.075f},glass*.083f);
   }
   for(int q=-1;q<=1;q++)box({x+q*w*.502f,y+1.68f,.166f},{.055f,1.86f,.071f},col*.62f);
   box({x,y+2.12f,.178f},{w,.065f,.08f},col*.64f);
   box({x,y+.738f,.196f},{w+.2f,.09f,.34f},col*1.55f);
   if(rand()<.34f){
    box({x,y+.453f,.332f},{.96f,.55f,.43f},col*1.56f);
    for(int q=0;q<7;q++)box({x-.075f,y+.29f+.056f*q,.555f},{.695f,.025f,.021f},ink*2);
    rod({x-.51f,y+.44f,.26f},{x-.62f,y+1.28f,.13f},.032,col*2);
   }
  }
  if((i+seed)%3==1 && a.o.z<47){
   box({0,y+.27f,.47f},{W-.06f,.14f,1.07f},col*.8f);
   rod({W*-.49f,y+1.32f,.921f},{W*.49f,y+1.32f,.921f},.037f,col*1.73f);
   for(float x=W*-.49f;x<.49f*W;x+=.15f)wire({x,y+.29f,.93f},{x,y+1.33f,.93f},.011f,col*.31f);
   for(int q=0;q<5;q++)box({rand(-W*.42f,W*.42f),y+.56f,.69f},{rand(.2f,.54f),rand(.19f,.72f),.25f},col*rand(.33f,1.28f));
  }
 }
 for(int q=0;q<2;q++)rod({W*.5f-q*.14f-.11f,.17f,.21f},{W*.5f-q*.14f-.11f,14,.21f},.058f,wall*.14f);
 // Recessed counters. The light source actually sits behind the lintel.
 box({0,1.82f,-2.42f},{W,3.7f,.44f},bulb*.22f);
 box({0,.137f,-.73f},{W,.29f,2.64f},bulb*.17f);
 box({0,2.93f,-.94f},{W,.28f,2.28f},bulb*.34f);
 for(int q=0;q<3;q++){
  box({0,2.773f,-.57f-q*.65f},{W*.88f,.06f,.091f},bulb*4);
  box({0,.46f+q*.61f,-1.75f},{W-.3f,.082f,.5f},bulb*.032f);
  for(int m=0;m<27;m++){
   float H=rand(.21,.53);
   box({rand(-.45f,.45f)*W,.512f+q*.61f+.5f*H,-1.63f},{rand(.08,.27),H,.18f},mix(bulb,blue,rand())*rand(.013,.56));
  }
 }
 box({0,.65f,-.47f},{W*.63f,.99f,.38f},bulb*.035f);
 box({0,1.155f,-.48f},{W*.64f,.064f,.54f},bulb*.27f);
 for(int k=0;k<8;k++){
  float x=rand(-.278,.278)*W;
  rod({x,1.19f,-.44f},{x,rand(1.24,1.56),-.44f},rand(.025,.087),bulb*rand(.012,.48));
 }
 for(int q=-1;q<=1;q+=2)box({q*(W*.5f-.18f),1.92f,.015f},{.36f,3.91f,.8f},bulb*.077f+ink);
 if(j==7||j==4||j==1){
  for(int q=0;q<7;q++){
   float x=(q/6.f-.5f)*(W-.72f);
   for(int i=0;i<11;i++){
    float color=rand(.016,.25),z=rand(.18,.25);
    float y=2.25f-.092f*i;
    box({x-.31f,y,z},{.61f,.062f,.025f},snow*color*.43f+bulb*.049f);
   }
  }
 }
 for(int q=0;q<6;q++){
  float x=(q/5.f-.5f)*(W-.72f);
  box({x,1.59f,.07f},{.074f,2.81f,.17f},V(.014,.018,.02));
  box({x-.025f,1.59f,.17f},{.012f,2.73f,.02f},bulb*.51f);
 }
 box({0,2.29f,.072f},{W,.082f,.17f},ink);
 box({0,.3f,.072f},{W,.22f,.17f},ink);
 box({0,3.327f,.18f},{W-.1f,.842f,.55f},tint*.017f+ink);
 box({0,3.75f,.18f},{W-.1f,.061f,.56f},bulb*.5f);
 box({0,2.92f,.18f},{W-.1f,.044f,.56f},bulb*1.3f);
 static string names[]={"BLUE HOUR","CAFE  72","SUSHI","JASMINE","LOBBY","SHOES","HOTEL","FLOWERS"};
 word(names[j%8],{j==4?1.771f:0.f,3.343f,.49f},j==4?.31f:.387f,bulb*1.6f);
 if(j%3==1 || j==3){
  for(int k=0;k<15;k++){
   float x=(k-7)*W/15.f;V l={x,2.92f,.34f},u={x,2.55f,1.47f};
   V c=j==3?V(.025,.058,.076):k%2==1?V(.26,.027,.024):V(.37,.22,.14);
   r.face(a.p((l+u)*.5f),a.x*(W/30),a.d((l-u)*.5f),c);
   box(u-Y*.094f,{W/15,.19f,.046f},c*.41f);
  }
 }else{
  box({0,2.824f,.96f},{W-.32f,.109f,1.84f},ink*1.8f);
  for(int k=0;k<6;k++){
   float x=W*(k-2.5f)/7;
   rod({x,2.817f,1.053f},{x,2.65f,1.053f},.026f,ink);
   orb({x,2.53f,1.053f},{.112f,.165f,.112f},bulb*(j==3?1.6f:2.67f),10);
  }
 }
 if((j%2==0||j==3)&&a.o.z>10.01f){
  float x=W*(j==4?-.165f:j==0?.068f:-.34f);
  V c=j==2?cherry:j%4==0?aqua:j==6?blue:amber;
  string sign=j==2?(a.o.x<0?"TEA":"BAR"):j==0?"OPEN":j==4?"HOTEL":j==6?"INN":"CAFE";
  float hh=j==4?.49f:.61f,H=hh*sign.size()*1.4f+.33f;
  for(int k=0;k<2;k++)rod({x,3+k*(H-.3f),.19f},{x,3+k*(H-.3f),j==3?2.47f:1.77f},.047f,ink*3);
  V o=a.p({x,(j==3?2.55f:2.72f)+H*.5f,j==3?2.07f:1.37f});Axis b=a;
  a={o,X,Y,-Z};
  box({0,0,0},{.9f,H,.22f},c*.047f+ink);
  for(int k:{-1,1}){
   box({k*.405f,0,.129f},{.022f,H-.11f,.036f},c*2.9f);
   box({0,k*(H*.5f-.053f),.129f},{.83f,.024f,.036f},c*2.9f);
  }
  word(sign,{0,0,.14f},hh,c*3.79f,true);
  a=b;
 }
 // A dark roller shutter either side of the bar. A line of lacquered lanterns under the cafe awning.
 if(j==3||j==5||j==6) {
  for(int i=0;i<27;i++){
   float h=.312f+.093f*i;
   box({0,h,.255f},{W-.68f,.088f,.094f},mix(ink,snow*.17f,.072f+.18f*sq(sinf(4.33f*h))));
  }
  for(int i=0;i<5;i++){
   V p={W*(i-2)/6.21f,2.124f,1.13f};
   float rad=.13f;
   rod(p+Y*.22f,p+Y*.53f,.009f,ink);
   orb(p,{rad,.229f,rad},i==1||i==4?fire*2.38f:V(1.98f,.097f,.016f),16);
   for(int k=-5;k<=5;k++){
    float v=.034f*k;
    rod(p+Y*v,p+Y*(v+.009f),.002f+rad*sqrtf(1-sq(v/.231f)),ink*2,13);
   }
   for(int k:{-1,1})rod(p+Y*(k*.205f),p+Y*(k*.245f),.074f,ink);
  }
 }
 if(j==1 || j==2){
  // Painted checker tile, brushed aluminium jambs, reverse-lit lettering.
  for(int k=0;k<7;k++)for(int u=0;u<3;u++)
   box({W/2-.204f,.32f+k*.112f,.446f+.008f*u},{.322f,.041f,.011f},bulb*(k%2?.052f:.079f));
  for(int i=-2;i<=2;i++){
   float x=.616f*i;
   orb({x,1.448f,1.14f},{.121f,.034f,.121f},ink);
   rod({x,1.461f,1.14f},{x,1.949f,1.14f},.019f,ink);
   orb({x,1.913f,1.14f},{.091f,.116f,.091f},amber*.74f);
  }
 }
 for(int i=0;i<(j==4?1:4);i++){
  float x=rand(-.41f,.41f)*W,z=rand(.42f,1.6f);
  V c=bulb*rand(.025f,.21f);
  box({x,.47f,z},{.41f,.59f,.36f},c);
  for(int j=0;j<3;j++)box({x,.35f+j*.139f,z+.197f},{.38f,.056f,.044f},ink*2);
 }
}

void Set::street(){
 configure();
 RNG dice{418};
 for(int i=0;i<24;i++){
  float z=dice(74,152),x=dice(-37,37),h=dice(16,81),w=dice(8,18);
  V base=V(.008,.022,.034)*dice(.25,1.26);
  box({x,h/2,z},{w,h,6},base);
  for(float j=1.3f;j<h;j+=3.46f){
   box({x,j+.4f,z-3.066f},{w,.23f,.12f},base*.33f);
   for(float m=x-w*.5f+.75f;m<x+w*.5f;m+=1.46f)
    {
      V win=dice()<.29?mix(amber,snow,dice())*dice(.14f,.89f):base*dice(.14f,2.84f);
      box({m,j+1.65f,z-3.152f},{1.1f,1.61f,.2f},win*.76f);
      box({m,j+2.32f,z-3.29f},{1.1f,.14f,.22f},win*1.39f);
      box({m-.056f,j+1.73f,z-3.29f},{.065f,1.61f,.23f},ink);
     }
  }
 }
 for(int side:{-1,1}){
  float z=side==1?6.26f:15.82f;
  for(int i=0;i<10;i++){
   float w=dice(5.55f,7.83f);
   a={{side*7.86f,0,z+w*.5f},-Z*side,Y,-X*side};
   int right[]={7,4,2,5,7,6,1,0,4,3}, left[]={1,3,0,5,2,6,4,0,2,5}; int j=side==1?right[i]:left[i];
   shop(w,j,3711+i*887+side);
   z+=w;
  }
 }
 // Return frontage of a hotel across the junction.
 a={{-11.65,0,15.91},X,Y,-Z};shop(7.63f,1,2373);
 a={{-18.55,0,15.91},X,Y,-Z};shop(6.15f,6,51934);
 a={};
 // Step, corner paving and drainage. Deliberately open on the left for the rails.
 for(int side:{-1,1}){
  float start=side>0?6:13.55f;
  for(float z=start;z<67;z+=.81f){
   V c=side>0?mix(aqua,fire,S(13,22,z)):amber;
   box({side*6.89f,.067f,z+.4f},{1.969f,.135f,.8f},c*dice(.028,.107)+ink);
   box({side*5.837f,.084f,z+.4f},{.19f,.18f,.792f},mix(c,snow,.49f)*dice(.045f,.169f));
   if(z>31)continue;
   if(dice()<.37f){
    rod({side*6.138f,.161f,z},{side*6.138f,1.01f,z},.051f,ink*2);
    rod({side*6.138f,.877f,z},{side*6.138f,.944f,z},.054f,c*.59f);
   }
  }
 }
 for(float x=-19;x<-6;x+=.86f)box({x,.086,14.65},{.852,.17,2.2},amber*dice(.021,.096));
 // On the opposite block, staggered facades recede into rain.
 for(int i=0;i<9;i++){
  float z=dice(49,102),x=(i%2?1:-1)*dice(4.5f,9.84f);
  box({x,4.1f,z},{4.4f,8.33f,6.12f},ink);
  for(int j=0;j<5;j++){
   float u=dice(-1.67f,1.67f);
   box({x+u,dice(2.19f,6.16f),z-3.154f},{.45f,dice(.25f,1.21f),.24f},mix(fire,aqua,dice())*dice(1.21f,4.29f));
  }
 }
 for(int i=0;i<27;i++){
  float x=dice(-5.28f,5.28f),z=dice(42,72),y=dice(.56,2.69);
  orb({x,y,z},V(dice(.037f,.136f)),(dice() <.4f?cherry:snow)*dice(1.4f,7.65f),8);
 }
 // Three-dimensional bicycle parked at the kerb.
 for(int q=0;q<3;q++){
  a={{6.198f+.132f*q,.166f,10.7f+1.42f*q},norm(V(.37f-.38f*q,0,.93f)),Y,norm(V(-.93f,0,.37f-.38f*q))};
  V metal={.053,.097,.127},lacquer=q==0?V(.312f,.136f,.016f):V(.047,.066,.059);
  for(int j:{-1,1}){
   V centre={j*.551f,.346f,0},last;
   for(int k=0;k<=32;k++){
    V p=centre+V(.344f*cosf(TAU*k/32),.344f*sinf(TAU*k/32),.0f);
    if(k){wire(last,p,.022f,ink);wire(last+Z*.014f,p+Z*.014f,.006f,metal*2);}
    if(k%2==0)wire(centre,p,.0034f,metal);
    last=p;
   }
  }
  V c={-.061f,.28f,0},u={-.134f,.781f,0},v={.357f,.793f,0},fw={.551f,.346f,0},rw={-.551f,.346f,0};
  for(auto edge:{pair(c,u),pair(c,v),pair(u,v),pair(v,fw),pair(rw,c),pair(u,rw)})rod(edge.first,edge.second,.019f,lacquer);
  rod(v,v+Y*.18f,.014f,metal);rod(v+V(0,.18f,-.28f),v+V(0,.18f,.28f),.019f,ink);
  orb(u+Y*.041f,{.156f,.051f,.083f},ink);
  orb(rw+Y*.408f,{.05f,.037f,.041f},cherry*.631f);
 }
 a={};
 // Steel catenary, signals and lamps use the same rail trajectory as the wheelsets.
 for(int i=0;i<7;i++){
  float z=13.05f+9.72f*i;
  int side=(i%2==0)?1:-1;
  if(side<0 && z<15)continue;
  float x=side*6.13f;
  V col=V(.019,.034,.042);
  rod({x,.12f,z},{x,7.84f,z},.086f,col,11);
  rod({x,.13f,z},{x,.72f,z},.144f,col*.6f);
  for(int k=0;k<6;k++)
   rod({x,4.6f+.45f*k,z},{x,4.68f+.45f*k,z},.102f,col*1.21f);
  float xp=x-side*(i==0?2.13f:1.81f);
  V top={xp,5.27f,z};
  rod({x,5.12f,z},top,.045f,col);
  rod({x,5.77f,z},top,.024f,col);
  box(top,{.786f,.154f,.394f},ink*2);
  orb(top-Y*.098f,{.311f,.076f,.165f},(i%3==1?amber:snow)*9);
  if(i==0||i==3){
   rod({x,2.57f,z},{xp,2.57f,z},.051f,col);rod({x,3.61f,z},{xp,2.65f,z},.033f,col);
   V p={xp,2.65f,z-.062f};
   box(p,{.424f,1.081f,.434f},ink*2);
   box(p-Z*.118f,{.524f,1.213f,.067f},V(.011f,.022f,.025f));
   for(int j:{-1,1})rod({xp+.252f*j,2.056f,z-.196f},{xp+.252f*j,3.244f,z-.196f},.009f,snow*.38f);
   for(int n=0;n<3;n++){
    V o=p+V(0,.316f*(1-n),-.23f);
    orb(o,{.123f,.124f,.049f},i!=0&&n==0?cherry*10:col*.44f,14);
    box(o+V(0,.144f,-.083f),{.315f,.042f,.267f},ink*2);
   }
  }
 }
 for(float s=-29;s<53;s+=.84f){
  Axis f=track(s),g=track(s+.84f);
  for(float x:{0.f,.077f}){
   wire(f.p(x,5.37f,0),g.p(x,5.37f,0),.013f,ink);
   auto height=[](float u){return 5.47f+.59f*sq(sinf(u*.278f));};
   wire(f.p(x,height(s),0),g.p(x,height(s+.84f),0),.012f,ink);
  }
  wire(f.p(0,5.37f,0),f.p(0,5.47f+.59f*sq(sinf(s*.278f)),0),.006,ink);
 }
 for(int i=0;i<11;i++){
  float z=15.9f+i*5.67f;
  for(int j=0;j<4;j++){
   float y=5.58f+dice(0,2.65f),off=dice(-2.61f,2.62f),sag=dice(.21f,.74f);
   V last;
   for(int k=0;k<=24;k++){
    float t=k/24.f;V p={mix(-9.f,9.f,t),y-sag*4*t*(1-t),z+t*off};
    if(k)wire(last,p,j==0?.018f:.009f,ink);
    last=p;
   }
  }
 }
}
