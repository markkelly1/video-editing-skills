// A balanced lamp changes the destination of a rolling mandarin.
#pragma once
#include "forms.hpp"
namespace Breakfast {
enum {paint,vinyl,poly,chrome,laminate,terrace,mottled,fluted,skin,lit,window,plinth,cabinet,cord,wall,sole};
const Ink licorice(0x161326,vinyl),milk(0xfff8ec,paint),cream(0xffefce,poly),melon(0xf5767c,paint),pink(0xff5d9b,poly),
 indigo(0x303ea7,paint),sky(0x65c9ee,paint),mint(0x2dc7b8,poly),lemon(0xffda27,paint),purple(0xa788ee,paint),lavender(0xcab8ff,poly),
 bright(0xf69b26,paint),verdant(0x13945d,paint),green(0x3fbc5a,poly),red(0xf12e5a,paint),royal(0x1653d0,poly),steel(0xb4c2d5,chrome),
 dark(0x201838,cord),opal(0xfdedc9,lit),rind(0xff8009,skin),blackSpeckle(0x1a1725,laminate),creamSpeckle(0xf9e8dc,laminate),
 wallPaint(0xffcbad,wall),glass(0x77ccdd,window);
struct Lamp:Atelier{
 static constexpr float edgeTime=43,hitTime=50,bar=1.002f,R=.094f,velocity=1.075f;
 float t,dusk,current,fall,roll,reach,recover,age,load,closing;
 V centre,elbow,baseJoint,topJoint,globeCentre,fruitCentre;
 Basis holder,lightBulb,fruit;
 float aperture=.0041f;
 float surfaceY(float x,float z=0)const{
   if(control)return .004f+.075f*sq(x/.336f)+.069f*sq(z/.26f);
   return .003f+.145f*sq(x/.364f)+.039f*sq(z/.157f);
 }
 V fallAt(float dt)const{return {velocity*dt,bar+R-4.905f*dt*dt,.076f};}
 void dynamics(){
   float before=t-edgeTime;
   float distance=velocity*before/24.f+.5f*.389f*sq(min(0.f,before)/24.f);
   age=max(0.f,t-hitTime);
   recover=ease(61,94,t);
   float anticipate=pulse(t,9,25,30,38);
   reach=pulse(t,29,48,61,93);
   float spin=age*.406f;
   float spring=sn(spin)*expf(-.146f*age);
   V contact=fallAt((hitTime-edgeTime)/24.f);
   V arrival=contact+V(.144f,-R-(.003f+.145f*sq(.144f/.364f)),0);
   float rest=1.346f+.024f*sn(.087f*t);
   V tall={.848f+.164f*anticipate-.043f*recover,rest-.083f*anticipate,.076f};
   centre=mix(tall,arrival,reach);
   centre.x+=.114f*pulse(t,67,83,87,99)+.053f*sn(age*.481f)*expf(-.166f*age);
   centre.y-=.123f*spring;
   centre.y+=.078f*gauss((t-90)/5.f)-.036f*gauss((t-100)/4.f);
   load=ease(50,57,t);
   float tilt=(.15f+.079f*anticipate)*(1.f-reach)*(1.f-recover)+.247f*spring+.113f*pulse(t,66,76,80,90)-.139f*gauss((t-91)/5.44f)+.087f*recover;
   holder=base(centre).roll(tilt);
   topJoint=holder.at(0,-.081f,-.208f);
   baseJoint={.961f,.253f,topJoint.z};
   elbow=hinge(baseJoint,topJoint,.731f,.761f,cross(topJoint-baseJoint,Z));
   float sag=.064f*gauss((t-53)/2.38f)-.028f*gauss((t-60)/3.93f)+.073f*gauss((t-93)/4);
   lightBulb=holder.shift({.144f,surfaceY(.144f),0}).roll(-.118f+sag);
   globeCentre=lightBulb.at(0,.159f);
   float f=-.144f+.073f*sn(age*.422f)*expf(-.111f*age)-.016f*recover;
   float hop=.064f*pos(sn(age*pi/6.72f))*expf(-.181f*age);
   fall=pos(before)/24.f;
   fruitCentre=before<0?V(distance,bar+R,.076f):fallAt(fall);
   if(t>=hitTime){
      float compensate=control?(.003f+.145f*sq(.144f/.364f)-surfaceY(-.144f))*(1.f-load):0;
      fruitCentre=holder.at(f,surfaceY(f)+R+hop+compensate,0);
   }
   roll=-distance/R+1.417f;
   if(t>=hitTime)roll=-(velocity*(hitTime-edgeTime)/24.f+f+.144f)/R+1.417f+tilt;
   fruit=base(fruitCentre).roll(roll).pitch(1.106f);
   current=cue(t,{{0,0},{84,0},{87,.872f},{90,.163f},{96,1},{111,.918f},{127,.963f}});
   dusk=ease(61,114,t);
   closing=ease(104,143,t);
 }
 void orange(){
   mesh(49,32,[&](float u,float v){
     float theta=u*tau,phi=(v-.5f)*pi;
     float profile=R*(1.f-.009f*sn(9*theta)*sq(sn(phi)));
     return fruit.at(profile*cs(phi)*cs(theta),R*sn(phi)*(1-.061f*pow16(sn(phi))),profile*cs(phi)*sn(theta));
   },rind,true,true);
   for(int j=0;j<5;j++){
     float a=tau*j/5;
     Basis b=fruit.yaw(a).shift({.008f,R*.928f,0});
     globe(b,O,{.012f,.004f,.005f},verdant,9,5);
   }
   tube(fruit.at(0,R*.93f),fruit.at(0,R*1.088f),.0051f,.0029f,verdant,9);
   Basis b=fruit.shift({0,R*1.042f,0}).roll(.097f);
   auto at=[&](float u,float v){
     float r=powf(pos(sn(pi*u)),.747f);
     return b.at(-.064f*u,.022f*r-.011f*u+.004f*sn(tau*v)*r,-.026f*u+.018f*r*cs(tau*v));
   };
   mesh(16,9,at,green,true,false,true);
   trail([&](float u){return at(u,.25f);},[](float u){return .0017f-.0013f*u;},lemon,12,5);
 }
 void seat(){
   V p={baseJoint.x,0,baseJoint.z};
   if(control){
     disc(p+Y*.046f,Y,.255f,.092f,licorice,56);
     tube(p+Y*.084f,baseJoint,.119f,.063f,steel,32);return;
   }
   // Turned footing. The edge laminate wraps continuously around the cylinder.
   disc(p+Y*.028f,Y,.274f,.054f,licorice,66);
   disc(p+Y*.097f,Y,.318f,.104f,blackSpeckle,79);
   torus(p+Y*.047f,X,Z,.31f,.009f,licorice,71,8);
   disc(p+Y*.149f,Y,.32f,.012f,pink,65);
   disc(p+Y*.155f,Y,.283f,.015f,milk,69);
   disc(p+Y*.181f+X*.039f,Y,.199f,.049f,lemon,58);
   disc(p+Y*.211f,Y,.094f,.031f,licorice,44);
   V rocker=p+V(-.175f,.176f,.087f);
   disc(rocker,Y,.044f,.032f,indigo,24);
   disc(rocker+Y*.019f,Y,.032f,.014f,mint,23);
   // A loose woven cord returns to a wall outlet beyond the mat.
   rounded(base({2.421f,.16f,-2.007f}),{.129f,.146f,.092f},.012f,milk);
   disc({2.421f,.155f,-1.946f},Z,.045f,.089f,dark,16);
   wire({p+Z*.023f,p+V(.338f,.018f,.107f),p+V(.634f,.012f,.231f),p+V(.772f,.012f,.043f),p+V(.592f,.013f,-.253f),p+V(.991f,.014f,-.697f),p+V(1.418f,.017f,-1.493f),p+V(1.46f,.056f,-1.651f),p+V(1.46f,.151f,-1.776f)},.011f,dark,63,9);
 }
 void knuckle(V q,float r,Ink colour,float angle){
   disc(q,Z,r,.153f,licorice,37);
   disc(q+Z*.054f,Z,r*.987f,.084f,colour,39);
   disc(q+Z*.107f,Z,.621f*r,.031f,control?steel:milk,34);
   disc(q+Z*.128f,Z,.271f*r,.021f,control?licorice:royal,18);
   Basis b=base(q+Z*.142f).roll(angle);
   box(b,O,{r*.408f,.008f,.011f},dark);
 }
 void angleLink(V a,V b,int hand,Ink lacquer){
   if(control){rod(a,b,.038f,steel,21);return;}
   V y=unit(b-a),x=cross(y,Z)*hand;
   float l=len(b-a);
   V c=a+y*(l*.436f),d=c+x*.119f,e=d+y*(l*.244f),f=e-x*.119f;
   auto segment=[&](V p,V q,int index){
     Basis g=along(p,q);
     float h=len(p-q);
     rounded(g.shift({0,h*.5f,0}),{.088f,h+.078f,.084f},.012f,lacquer,3);
     if(index==2)box(g,{0,h*.5f,.044f},{.028f,h,.008f},lavender);
   };
   segment(a,c,0);segment(c,d,1);segment(d,e,2);segment(e,f,3);segment(f,b,4);
   for(int j=0;j<3;j++){
     Basis g=along(a,b);
     box(g,{0,.111f+j*.033f,0},{.095f,.016f,.091f},j%2?milk:licorice);
   }
 }
 void support(){
   angleLink(baseJoint,elbow,-1,purple);
   angleLink(elbow-Z*.039f,topJoint-Z*.039f,1,control?steel:royal);
   knuckle(baseJoint,.076f,control?steel:mint,atan2f(elbow.y-baseJoint.y,elbow.x-baseJoint.x));
   knuckle(elbow,.089f,control?steel:pink,atan2f(elbow.y-topJoint.y,elbow.x-topJoint.x));
   knuckle(topJoint,.057f,control?steel:lemon,atan2f(elbow.y-topJoint.y,elbow.x-topJoint.x));
   rod(topJoint,holder.at(0,-.081f,.013f),.035f,licorice,17);
   V u=unit(elbow-topJoint),a=elbow-Z*.044f+u*.062f;
   rod(elbow-Z*.044f,a+u*.259f,.033f,control?steel:licorice,15);
   if(control){tube(a+u*.106f,a+u*.323f,.066f,.068f,steel,18);return;}
   // The striped cone counter-rotates as the lamp folds down.
   for(int k=0;k<8;k++){
     float v=.097f+.039f*k;
     float r=.145f-.015f*k;
     tube(a+u*v,a+u*(v+.039f),r,r-.015f,k%2?milk:licorice,35);
   }
   disc(a+u*.092f,u,.152f,.024f,lemon,36);
   ball(a+u*.426f,.047f,pink,19,12);
   V p=baseJoint-Z*.093f,q=elbow-Z*.142f,r=topJoint-Z*.086f;
   bow(p,p+V(-.246f,.107f,-.068f),q-V(.244f,.152f,.023f),q,.011f,.011f,dark,28,8);
   bow(q,q-V(.079f,.204f,.067f),r+V(.147f,-.141f,-.014f),r,.011f,.012f,dark,28,8);
 }
 void crescent(){
   if(control){
     loft(holder,{{-.095f,.119f,.119f},{-.075f,.233f,.182f},{.016f,.331f,.252f},{.091f,.34f,.274f},{.094f,.322f,.26f},{.041f,.214f,.186f},{.002f,.084f,.084f}},milk,51);
     torus(holder.at(0,.087f),holder.x,holder.z*.817f,.333f,.013f,steel,47,7);
   }else{
     // Convex belly and concave saddle meet at pointed ends. The welt follows the turning edge.
     auto shape=[&](float u,float a){
       float x=(u*2-1)*.364f;
       float s=sqrtf(pos(1-sq(x/.364f)));
       float z=.163f*s*cs(a);
       float y=surfaceY(x,z);
       if(sn(a)<0)y+=.131f*s*sn(a)-.041f*sq(sn(a))*s;
       return holder.at(x,y,z);
     };
     mesh(58,11,[&](float u,float v){return shape(u,pi*v);},lemon,true);
     for(int k=0;k<3;k++){
       float a[]={pi,pi*1.418f,pi*1.635f,tau};
       mesh(60,11,[&](float u,float v){return shape(u,mix(a[k],a[k+1],v));},k==0?indigo:k==1?pink:mint,true);
     }
     for(float s:{0.f,pi}){
       trail([&](float u){return shape(u,s);},[](float){return .014f;},licorice,57,8);
       trail([&](float u){return shape(u,s==0?-.092f:s+.092f);},[](float){return .011f;},pink,51,7);
     }
     for(float s:{-.493f,-1.106f})trail([&](float u){return shape(u,s);},[](float){return .008f;},lemon,49,6);
     for(int s:{-1,1})ball(holder.at(s*.364f,.149f),.026f,s<0?lemon:red,19,10);
   }
   loft(lightBulb,{{-.023f,.038f,.038f},{.008f,.064f,.064f},{.027f,.061f,.061f},{.045f,.052f,.052f}},licorice,26);
   for(int j=0;j<3;j++)disc(lightBulb.at(0,.048f+j*.012f),lightBulb.y,.047f,.008f,steel,24);
   vector<V> stations={{.037f,.063f,0},{.048f,.081f,0},{.073f,.105f,0},{.094f,.124f,0},{.107f,.158f,0},{.104f,.184f,0},{.09f,.217f,0},{.061f,.243f,0},{.026f,.259f,0},{0,.261f,0}};
   mesh(51,37,[&](float u,float v){V s=spine(stations,v);return lightBulb.at(s.x*cs(u*tau),s.y,s.x*sn(u*tau));},opal,true,true);
   V anchor=holder.at(.263f,.02f,.061f);
   float pend=.208f*sn(t*.186f)*reach+.536f*sn(age*.341f)*expf(-.046f*age)+.614f*sn((t-75)*.229f)*gauss((t-86)/14);
   V tip=anchor+xy(-pi*.5f+pend)*(.229f+.056f*gauss((t-85)/2.78f));
   rod(anchor,tip,.0048f,dark,7);
   for(int j=0;j<8;j++)ball(mix(anchor,tip,j/8.f),.008f,steel,8,5);
   ball(tip,.035f,control?steel:pink,16,11);
 }

 void placeSetting(){
    V p={-1.277f,bar,-.221f};
    disc(p+Y*.018f,Y,.198f,.034f,indigo,42);
    disc(p+Y*.031f,Y,.166f,.019f,lemon,38);
    loft(base(p),{{.037f,.075f,.075f},{.047f,.094f,.094f},{.156f,.123f,.123f},{.196f,.123f,.123f},{.202f,.111f,.111f},{.047f,.082f,.082f}},pink,46);
    disc(p+Y*.181f,Y,.114f,.004f,Ink(0x613421,poly),39);
    torus(p+Y*.201f,X,Z,.117f,.007f,milk,43,7);
    torus(p+V(-.127f,.126f,.021f),X,Y,.067f,.017f,lemon,30,8,.79f,5.512f);
    for(int i=0;i<15;i++){
       float a=tau*i/15;
       V dir=xz(a);
       disc(p+dir*.118f+Y*.136f,dir,.013f,.006f,licorice,9);
    }
    // A bent-wire rack with two slices of unevenly browned toast.
    Basis tray=base({-.735f,bar+.024f,-.257f}).yaw(-.244f);
    rounded(tray,{.481f,.041f,.318f},.018f,mint);
    for(int j=-1;j<=1;j++){
       V q=tray.at(j*.122f,.023f,0);
       torus(q,tray.z,Y,.126f,.009f,licorice,23,8,0,pi);
    }
    for(int j=0;j<2;j++){
       Basis slice=tray.shift({.128f*(j-.52f),.121f,0}).yaw(1.306f).pitch(j?.23f:-.149f);
       Ink crust(0xa74c26,paint),crumb(0xf2b554,mottled);
       rounded(slice,{.211f,.197f,.047f},.022f,crust);
       globe(slice,{0,.091f,0},{.126f,.066f,.025f},crust,23,14);
       for(int s:{-1,1}){
         Basis f=slice.shift({0,0,s*.021f});
         rounded(f,{.188f,.179f,.008f},.003f,crumb);
         globe(f,{0,.084f,0},{.114f,.056f,.007f},crumb,18,10);
       }
    }
    V glass={-.314f,bar,-.218f};
    tube(glass,glass+Y*.203f,.074f,.081f,milk,32);
    for(int k=0;k<4;k++)disc(glass+Y*(.033f+k*.044f),Y,.081f,.021f,k%2?lemon:royal,34);
    disc(glass+Y*.206f,Y,.084f,.011f,mint,32);
    V joint=glass+V(.044f,.361f,.032f);
    rod(glass+Y*.17f,joint,.011f,pink,9);
    rod(joint,joint+V(.082f,.039f,.011f),.012f,pink,9);
 }
 void breakfast(){
    rounded(base({-1.151f,bar-.104f,-.099f}),{2.302f,.165f,.981f},.016f,creamSpeckle);
    rounded(base({-1.154f,bar-.037f,-.099f}),{2.323f,.05f,.998f},.014f,melon);
    rounded(base({-1.157f,bar-.01f,-.099f}),{2.317f,.02f,.989f},.009f,Ink(0xffefa9,terrace));
    box({-1.152f,bar-.181f,-.103f},{2.304f,.027f,.998f},licorice);
    for(float x:{-.229f,-1.85f}){
       V foot={x,.023f,-.155f};
       disc(foot,Y,.198f,.044f,royal,40);
       tube(foot,foot+Y*.811f,.107f,.167f,Ink(0xf373a4,fluted),39);
       for(int k=0;k<3;k++)disc(foot+Y*(.068f+k*.041f),Y,.131f,.04f,k==1?mint:licorice,33);
       disc(foot+Y*.736f,Y,.18f,.094f,lemon,36);
    }
    rod({-2.012f,.264f,-.19f},{-.163f,.264f,-.19f},.029f,mint,13);
    placeSetting();
 }
 void room(){
    box({0,-.049f,-.338f},{14,.098f,12},Ink(0xffdfce,sole));
    // Round-corner terrazzo pad under the off-centre foot.
    rounded(base({.876f,.005f,-.164f}).yaw(-.189f),{1.527f,.011f,.829f},.004f,Ink(0x97dbc7,terrace));
    for(int i=0;i<4;i++){
      Basis b=base({.876f,.005f,-.164f}).yaw(-.189f);
      box(b,{.503f+.064f*i,.006f,0},{.034f,.002f,.827f},i%2?milk:pink);
    }
    box({0,1.328f,-2.185f},{15,4.923f,.136f},wallPaint);
    box({0,.077f,-2.053f},{15,.16f,.134f},Ink(0xfd927d,wall));
    V q={2.236f,1.248f,-2.017f};
    // Offset porthole, stepped shelves and a broad stripe of sun through the room.
    disc(q,Z,1.131f,.077f,Ink(0xffeca0,wall),88);
    disc(q+Z*.057f,Z,1.031f,.067f,glass,86);
    torus(q+Z*.094f,X,Y,1.05f,.021f,licorice,81,8);
    for(int j=-1;j<=1;j++){
       float y=j*.49f;
       float m=sqrtf(1.052f*1.052f-y*y);
       box(q+V(.009f,y,.108f),{2*m,.022f,.033f},milk);
    }
    disc(q+V(.183f,.47f-.291f*dusk,.127f),Z,.273f,.012f,Ink(0xffda78,window),58);
    for(int i=0;i<8;i++){
       float x=-2.911f+.251f*i,y=.491f+.199f*i;
       box({x,y*.5f,-1.871f},{.252f,y,.421f},Ink(i%2?0xb5c7fa:0xd1d1fa,wall));
       box({x,y,-1.856f},{.261f,.034f,.49f},milk);
    }
    // A fan of folded green leaves on the high shelf.
    V p={-1.131f,1.927f,-1.827f};
    tube(p,p+Y*.261f,.15f,.195f,mint,36);
    for(int i=0;i<7;i++){
      V a=p+Y*.221f,b=p+V(.116f*(i-3),.62f+.128f*cs(.889f*(i-3)),.133f*sn(i*2.643f));
      Basis g=along(a,b);
      float l=len(b-a);
      mesh(11,6,[&](float u,float v){float r=.076f*sn(pi*u);return g.at(r*cs(v*tau),l*u,.094f*sn(pi*u)+r*.241f*sn(tau*v));},i%3?green:verdant,true,false,true);
    }
 }
 Lamp(float frame):t(frame){
    dynamics();
    room();breakfast();seat();support();crescent();orange();
    float out=ease(1,31,t),move=ease(0,34,t),arc=ease(42,98,t),track=ease(50,82,t);
    V p=mix(V(-.676f,1.346f,1.365f),V(-.038f,1.271f,3.221f),out);
    V focus=mix(V(-1.089f,1.109f,.029f),V(.397f,.852f,.021f),move);
    p+=V(1.281f,.027f,.214f)*arc;
    focus+=V(.332f,.017f,0)*track;
    p=mix(p,V(1.208f,1.645f,1.383f),closing);
    focus=mix(focus,centre+V(.026f,.048f,0),closing);
    cam.look(p,focus,49.f+5.427f*out-8.713f*closing);
    sun={unit(V(-1.423f,1.342f,.912f)),{.249f,.712f,-.231f},5.58f,1896,.0018f};
    aoSize=.066f;
 }
 float wiggle(float x,float y)const{
    int row=floorf(y),col=floorf(x+row*.318f);
    float u=fract(x+.318f*row)-.5f,v=fract(y)-.5f;
    float a=signedf(col,row)*1.421f;
    float s=u*cs(a)+v*sn(a),h=-u*sn(a)+v*cs(a);
    float d=h-.145f*sn(12.244f*s);
    return ease(.115f,.061f,radius(pos(fabsf(s)-.287f),d));
 }
 V pattern(V p,V c,int m)const{
    if(m==laminate){
      float u,v;
      bool foot=p.y<.3f;
      if(foot){
        V q=p-baseJoint;
        u=atan2f(q.z,q.x)*21.f/tau;
        v=(p.y-.044f)*20.f;
      }else{
        u=(p.x-p.z)*13.971f;
        v=(p.y-.817f)*15.1f;
      }
      float a=wiggle(u,v);
      return mix(c,foot?milk.color:licorice.color,a);
    }
    if(m==fluted){
       V q=p-V(p.x<-1.f?-1.85f:-.229f,0,-.155f);
       float a=atan2f(q.z,q.x);
       return mix(c,milk.color,ease(-.023f,.053f,sn(14*a)));
    }
    if(m==terrace){
      float scale=p.y>.5f?25.f:15.f;
      float x=p.x*scale,y=p.z*scale;
      int h=floorf(x),k=floorf(y);
      float choice=randf(h,k);
      if(choice<.372f)return c;
      float u=fract(x)-.5f+.269f*signedf(h+139,k),v=fract(y)-.5f+.262f*signedf(h,k+107);
      float a=choice*17.34f;
      float p1=u*cs(a)+v*sn(a),p2=-u*sn(a)+v*cs(a);
      float d=max(abs(p1)*.71f,abs(p2))+.21f*p1;
      V pat=choice>.871f?red.color:choice>.746f?mint.color:choice>.592f?milk.color:licorice.color;
      return mix(c,pat,ease(.158f,.091f,d));
    }
    if(m==mottled)c*=.962f+.118f*noise(p.x*255.f+p.z*237.f,p.y*212.f);
    if(m==sole){
       float q=p.x+p.z*.385f;
       float d=min(abs(fract(q*1.52f)-.5f),abs(fract((p.z-p.x*.385f)*1.52f)-.5f));
       return mix(c,V(.621f,.393f,.494f),.341f*ease(.009f,.003f,d));
    }
    return c;
 }
 V sky(V)const{return wallPaint.color;}
 V surface(const Pixel&a,const Raster&r)const{
   V n=a.n,p=a.p,c=a.ink.color;
   int m=a.ink.mat;
   if(m==window)return mix(c,V(.419f,.383f,.686f)*c,dusk*.886f);
   if(m==lit){
     float fres=sq(a.nv);
     V off=V(1,.933f,.819f)*(.662f+.361f*pos(a.nd)*a.l+.117f*n.y);
     return mix(off,V(1.463f,1.151f,.739f)*(.784f+.241f*fres+.119f*pos(n.y)),current);
   }
   V diff=globeCentre-p;
   float attenuation=.117f/(.035f+len2(diff));
   float warm=current*attenuation;
   float incidence=pos(dot(n,unit(diff)));
   float pore=0.f;
   if(m==skin){
     V p=fruit.inv(a.p);
     float x=p.x,y=p.y;
     pore=.61f*noise(282.f*x,282.f*y)+.46f*noise(281.f*p.z,281.f*x)+.38f*noise(307.f*y,307.f*p.z);
     float tone=.711f*noise(x*42.f,y*59.f)+.48f*noise(41.f*p.z,59.f*x);
     c=V(1.f,.47f+.086f*tone,.026f)*(.977f+.104f*pore-.116f*pow4(pore));
   }else c=pattern(p,c,m);
   float shadow=a.l;
   if(a.nd>0&&(m==wall||m==sole||m==terrace)){
      float shift=m==wall?.016f:.008f;
      float soft=0.f;
      for(int i=0;i<5;i++)soft+=r.shadow(p+n*.004f+xy(tau*i/5)*shift,m==wall?.02f:.009f);
      shadow=.149f*a.l+.17f*soft;
   }
   V refl=reflect(a.ray,n);
   V half=unit(sun.dir-a.ray);
   float nd=pos(a.nd)*shadow;
   float gloss=pos(dot(half,n));
   float stripe=gauss((refl.x+.459f+.173f*refl.y)*9.122f)+.518f*gauss((refl.x-.585f)*11.043f);
   float edge=pow4(1.f-a.nv);
   if(m==chrome){
      float r=.351f+.391f*refl.y+.732f*stripe+.577f*edge;
      c=mix(V(.166f,.118f,.301f),V(.81f,.936f,1.01f),r);
   }
   V ambient=mix(V(.683f,.633f,.739f),V(.484f,.451f,.722f),dusk);
   V sunkey=mix(V(.69f,.58f,.446f),V(.439f,.339f,.311f),dusk)*nd;
   V shade=ambient+V(.123f,.152f,.106f)*n.y+sunkey;
   float spec=.147f*pow32(gloss)*shadow+.036f*edge;
   if(m==poly||m==vinyl||m==chrome)spec+=stripe*.123f+pow64(gloss)*shadow*.288f+.133f*edge;
   if(m==laminate||m==fluted)spec+=stripe*.07f+.069f*edge;
   if(m==skin)spec+=pow32(gloss)*shadow*(.146f+.083f*pore)+.043f*edge;
   if(m==wall){
     float z=.4f+.6f*ease(-.166f,1.77f,p.y);
     float sweep=ease(.763f,.942f,p.x-.629f*p.y);
     shade*=.828f+.17f*z+.081f*sweep;
   }
   V colour=c*shade+V(1,.975f,.92f)*spec*(1.f-.383f*dusk);
   float pool=warm*(.176f+.674f*incidence+.08f*edge);
   colour+=V(1.f,.594f,.136f)*(c+.205f)*pool;
   if(m==skin){
      float segments=.649f+.191f*sn(9.f*atan2f(fruit.inv(p).z,fruit.inv(p).x));
      colour+=V(1.084f,.512f,.042f)*current*(.459f+.391f*edge+.37f*incidence+.157f*segments+.06f*pore);
   }
   float ao=a.ao;
   if(m==sole||m==wall||m==terrace||m==window)ao=0;
   if(m==sole||m==terrace){
     float h=p.y>.5f?radius(p.x-fruitCentre.x,p.z-fruitCentre.z):radius(p.x-baseJoint.x,p.z-baseJoint.z);
     ao+=p.y>.5f?.799f*gauss(h*15.f)*ease(.221f,0.f,abs(p.y-fruitCentre.y)-R):.682f*ease(.408f,.211f,h);
   }
   colour*=1.f-.461f*ao;
   auto soft=[](float c){return c<.871f?c:.871f+.23f*(1-expf(-(c-.871f)*4.348f));};
   if(m==skin)return {soft(colour.x)+.39f*current,soft(colour.y),soft(colour.z)};
   return {soft(colour.x),soft(colour.y),soft(colour.z)};
 }
 Frame print(int w,int h){
   Frame f=develop(*this,cam,sun,w,h,2,*this);
   f.halo(.339f+.619f*current,.827f,.026f);grain(f,.0093f,.189f);return f;
 }
};
}
