// The last registration. Brass fluting, black lacquer and a reflecting orchestra pit.
#pragma once
#include "mirror.hpp"
#include "rider.hpp"
namespace Organ{
enum {gilt,brass,polished,whitekey,coal,green,skin,silk,lit,velour,shade,pit,reed,pewter};
const Ink gold(0xd69845,gilt),amber(0xc58539,brass),pale(0xffcf79,gilt),bronze(0x794226,brass),black(0x150f16,polished),voids(0x100f19,coal),
       ivory(0xffe7c3,whitekey),chalk(0xaad1d0,pewter),bulb(0xffbe69,lit),cream(0xffe6a8,lit),
       velvet(0x45131d,velour),dark(0x18242a,shade),jade(0x156a63,green),sleeve(0x3eaf97,silk),
       face(0xd38b62,skin),lip(0xb23229,skin),eyes(0x211524,coal),hair(0x21181a,polished);
struct House:Mirror{
 float t,stamp,lift,rise,spread,light,baseY,track,flourish;
 Basis console;
 V wrist[2];
 void chevron(Basis b,float width,float height,float depth,Ink c){
   for(int s:{-1,1}){
    V p=b.p,q=b.at(width*.5f*s,height);
    beam(p,q,depth,depth*.58f,c,b.z);
   }
 }
 void organist(){

   Basis a=console;
   V hip=a.at(.035f*sn(t*.116f),.654f,.657f);
   float lean=.114f+.131f*stamp-.252f*flourish+.056f*sn(t*.157f);
   Basis rib=base(hip).pitch(-lean).roll(.071f*sn(t*.113f));
   loft(rib,{{-.054f,.138f,.139f},{.013f,.178f,.161f},{.124f,.135f,.115f},{.217f,.128f,.111f},{.323f,.152f,.131f,-.013f},{.417f,.17f,.117f,-.011f},{.487f,.202f,.093f},{.524f,.122f,.061f},{.542f,.073f,.059f}},jade,26);
   for(int j=0;j<3;j++){
    for(int s:{-1,1}){
      bow(rib.at(.169f*s,.481f,.062f),rib.at(.151f*s,.396f,.092f),rib.at(.049f*s,.287f-.033f*j,.149f),rib.at(0,.201f-.033f*j,.119f),.006f,.004f,j==1?pale:gold,14,7);
    }
   }
   for(int j=0;j<4;j++)torus(rib.at(0,.535f+j*.009f),rib.x,rib.z,.098f+.008f*j,.007f,gold,24,6);
   tube(rib.at(0,.504f),rib.at(0,.649f),.072f,.058f,face,18);
   Basis head=rib.shift({0,.683f,-.017f}).yaw(pi+.349f*sn(t*.066f)-.257f*flourish).pitch(.067f+.111f*sn(t*.117f)-.281f*flourish);
   Actress actor{*this,face,lip,hair,eyes,ivory,hair};
   actor.face(head,0,0,0,.41f);
   globe(head,{0,.021f,-.059f},{.145f,.159f,.142f},hair,28,18);
   globe(head,{0,-.059f,-.154f},{.091f,.079f,.076f},hair,20,12);
   torus(head.at(0,.033f,-.057f),head.x,head.z,.149f,.009f,pale,40,8);
   for(int i=-3;i<=3;i++){
    V p=head.at(i*.016f,.021f,-.2f),q=head.at(i*.042f,.212f-.019f*abs(i),-.147f);
    beam(p,q,.018f,.009f,gold,head.z);
    ball(q,.012f,ivory,9,6);
   }
   for(int s:{-1,1}){
     // The toe and key stop share a pivot. Let the ankle fall first by a fraction of the pedal travel.
     float up=s==1?.148f*pulse(t,0,9,13,20):.009f*sn(t*.187f);
     float pedal=s==1?.132f*stamp:.041f;
     V toe=a.at(s*.219f,.209f+up-.351f*sn(pedal),.051f);
     Basis shoe=base(toe).pitch(-.13f-up*1.477f);
     loft({toe,shoe.x,shoe.z,shoe.y},{{-.031f,.021f,.012f,.018f},{.018f,.054f,.024f,.027f},{.086f,.059f,.032f,.033f},{.167f,.046f,.054f,.066f},{.214f,.036f,.045f,.068f}},black,16);
     torus(shoe.at(0,.039f,.059f),shoe.x,shoe.y*.535f,.056f,.004f,gold,20,7);
     rod(shoe.at(0,.027f,.174f),shoe.at(0,-.027f,.184f),.014f,gold,8);
     V ankle=shoe.at(0,.091f,.169f);
     V legroot=hip+X*(s*.101f);
     V k=hinge(legroot,ankle,.426f,.41f,-Z+Y*.792f+X*.141f*s);
     Basis leg=along(k,ankle,X);float len1=len(k-ankle),len2=len(k-legroot);
     loft(leg,{{-.016f,.073f,.063f},{.069f,.069f,.058f},{.147f,.074f,.063f},{.207f,.061f,.054f},{len1-.086f,.037f,.036f},{len1,.033f,.034f}},face,17);
     loft(along(legroot,k,X),{{-.074f,.094f,.087f},{.079f,.121f,.106f},{len2*.72f,.101f,.094f},{len2,.101f,.093f},{len2+.041f,.072f,.071f}},jade,19);
     disc(mix(k,ankle,.822f),leg.y,.043f,.033f,black);
     disc(mix(k,ankle,.82f),leg.y,.044f,.009f,gold);
     V shoulder=rib.at(.189f*s,.454f),end=wrist[(s+1)/2];
     V w=end+V(-.016f*s,.042f,.117f);
     V e=hinge(shoulder,w,.318f,.294f,X*(.603f*s)-Y+Z*.051f);
     Basis upper=along(shoulder,e),fore=along(e,w);
     float u=len(shoulder-e),v=len(w-e);
     loft(upper,{{-.041f,.042f,.045f},{.007f,.078f,.079f},{.061f,.078f,.075f},{u*.611f,.066f,.061f},{u-.041f,.054f,.048f},{u+.007f,.049f,.046f}},jade,17);
     disc(upper.at(0,.066f),upper.y,.083f,.027f,pale,17);
     ball(e,.056f,ivory,16,12);disc(upper.at(0,u-.021f),upper.y,.062f,.034f,gold,19);
     loft(fore,{{-.037f,.041f,.039f},{.022f,.057f,.057f},{v*.466f,.051f,.049f},{v-.031f,.031f,.032f},{v,.027f,.027f}},ivory,14);
     disc(fore.at(0,.021f),fore.y,.061f,.034f,gold,15);
     actor.hand(w,end-w,-Y,ivory,.31f);
   }
 }
 void manuals(){
   Basis b=console;
   // Lift with three scalloped front steps and a gilded edge on the moving drum.
   for(int j=0;j<3;j++){
    float r=1.323f-.107f*j;
    disc({0,.5f*baseY+.021f*j,0},Y,r,baseY+.043f*j,j==1?gold:black,64);
    torus({0,baseY+.042f*j,0},X,Z,r,.017f,j==2?bulb:pale,62,7);
   }
   rounded(b.shift({0,.584f,.714f}),{.821f,.124f,.316f},.038f,velvet,2);
   for(int k:{-1,1}){
    box(b,{.328f*k,.322f,.702f},{.084f,.481f,.188f},black);
    box(b,{.328f*k,.322f,.807f},{.061f,.454f,.017f},gold);
    box(b,{.71f*k,.641f,-.227f},{.141f,1.09f,.667f},black);
    for(int j=-1;j<=1;j++)rod(b.at(.711f*k+.034f*j,.122f,.114f),b.at(.711f*k+.034f*j,1.134f,.114f),.014f,gold,9);
    for(int i=0;i<4;i++){
     V c=b.at(.557f*k,1.001f+.051f*i,-.153f);
     disc(c,Z,.023f,.041f,ivory,12);
    }
   }
   box(b,{0,.528f,-.456f},{1.41f,.901f,.121f},black);
   box(b,{0,1.163f,-.438f},{1.511f,.221f,.196f},black);
   for(int i=-4;i<=4;i++)chevron(b.shift({.142f*i,1.103f,-.308f}),.144f,.109f,.017f,gold);
   for(int s:{-1,1}){
     float x=s*(.223f+.124f*sn(.155f*t+s))+.052f*sn(.436f*t);
     float v=flourish*(.421f+.068f*s*sn(t*.196f));
     wrist[(s+1)/2]=b.at(x,.908f+v+.015f*sn(.773f*t+s),.067f+.036f*sn(.174f*t));
   }
   for(int j=0;j<3;j++){
    float y=.841f+.106f*j,z=.061f-.152f*j;
    box(b,{0,y,z},{1.359f,.081f,.256f},black);
    for(int i=-18;i<=18;i++){
      float x=.034f*i,press=j==0?max(gauss((x-wrist[0].x)/.046f),gauss((x-wrist[1].x)/.057f)):0;
      box(b,{x,y+.051f-.011f*press,z},{.032f,.024f,.201f},ivory);
      if((i+21)%7!=2&&(i+21)%7!=6)box(b,{x+.016f,y+.079f,z-.043f},{.018f,.042f,.126f},black);
    }
   }
   for(int i=-6;i<=6;i++){
     float x=.073f*i+(i>3?.039f:i==1?-.017f:i==2?-.037f:0.f),a=i==3?.132f*stamp:.041f;
     Basis pedal=b.shift({x,.177f,-.299f}).pitch(a);
     box(pedal,{0,0,.245f},{i==3?.128f:.055f,.061f,.491f},i==3?gold:bronze);
     box(pedal,{0,.034f,.247f},{i==3?.101f:.039f,.008f,.479f},i==3?pale:ivory);
   }
 }
 void pipe(Basis b,float h,float r,int i,float intensity){
   // Each mouth has a shadowed slit, a triangular lip and a pair of thin bands.
   V bot=b.p,top=b.at(0,h);
   rod(bot,top,r,gold,19);
   disc(top,b.y,r*1.08f,.043f,amber,20);
   disc(top+b.y*.023f,b.y,r*.787f,.008f,voids,17);
   for(int k:{0,1}){
     float t=h-.198f-.071f*k;
     disc(b.at(0,t),b.y,r*1.034f,.024f,bronze,16);
   }
   Basis mouth=b.shift({0,h-.503f,r+.003f});
   box(mouth,{0,0,0},{r*1.11f,.133f,.029f},voids);
   tri(mouth.at(-r*.69f,.066f,.023f),mouth.at(0,.271f,.016f),mouth.at(r*.69f,.066f,.023f),i%2?bronze:pale);
   box(mouth,{0,-.041f,.024f},{1.19f*r,.035f,.021f},pale);
   for(int k:{-1,1}){
    V a=b.at(k*r*.583f,.06f,.813f*r),c=b.at(k*r*.583f,h-.679f,.813f*r);
    rod(a,c,r*.127f,Ink(cream.color*(.196f+intensity*.854f),lit),7);
   }
 }
 void registration(){
   // Rear rank unfolds from the axis of the organ. The front banks rise on separate stops.
   for(int s:{-1,1}){
    for(int i=0;i<17;i++){
      float h=(control?3.611f:4.816f-.041f*i);
      float a=control?0.f:(.092f+i*.072f)*spread;
      float stage=ease(17.f+i*1.64f,72.f+i*1.61f,t);
      float k=gauss((t-81-i*2)/6.f)*.613f+.464f*ease(58+i,84+i,t);
      Basis b=base({s*(control?.136f+.224f*i:.166f+i*.086f),.144f-(1-stage)*(h+.432f),-2.33f-.008f*i}).roll(-s*a);
      pipe(b,h,.117f,i,k);
      if(!control&&i%2==1){
        V l=b.at(-.084f,h-.133f,-.064f),r=b.at(.081f,h-.133f,-.064f);
        tri(l,b.at(0,h+.39f,-.094f),r,pale);
      }
    }
    for(int i=0;i<14;i++){
      float x=.139f+i*.256f;
      float stage=ease(25.f+(13-i)*1.171f,77.f+(13-i)*1.312f,t);
      float h=control?3.611f:4.081f-.179f*i-.211f*(i/4);
      float y=.111f-(1-stage)*(h+.136f);
      V p(s*x,y,-1.636f);
      float v=pushGlow(i);
      pipe(base(p),h,.123f,i,v);
      Basis b=base(p+Z*.218f);
      float m=control?1.153f:1.523f-.049f*i+.165f*(1-i%3);
      box(b,{0,.5f*m,0},{.265f,m,.199f},black);
      if(!control){
       for(int j=-1;j<=1;j++){
        V a=b.at(.083f*j,.018f,.117f),t=b.at(.083f*j,m-.211f,.117f);
        rod(a,t,.023f,j?amber:gold,8);
       }
       for(int k=0;k<3;k++)chevron(b.shift({0,m-.304f+.111f*k,.136f}),.252f,.128f,.029f,k==1?pale:gold);
      }else box(b,{0,m-.112f,.126f},{.248f,.081f,.033f},gold);
    }
    for(int j=0;j<23;j++){
      float x=.158f+.206f*j;
      float f=pulse(t,32+j,41+j,73+j,87+j)+.321f+.861f*gauss((t-97-j*1.26f)/7.63f)+.612f*gauss((t-144+j*1.03f)/6.21f);
      V p={x*s,.092f,-.821f};
      disc(p,Z,.078f,.197f,gold,12);disc(p+Z*.103f,Z,.056f,.041f,Ink(bulb.color*f,lit),16);
    }
   }
   if(control)return;
   // The stopped diapason crowns the paired fan.
   for(int i=-2;i<=2;i++){
     float h=5.461f-.162f*abs(i);
     float age=ease(54.f+3*abs(i),104.f-2*abs(i),t);
     V p={i*.231f,.154f-(1-age)*(h+.201f),-2.712f};
     pipe(base(p),h,.115f,abs(i),.37f*age+gauss((t-111.f+2*i)/9.f));
     disc(p+Y*h+Z*.008f,Y,.129f,.043f,pale,21);
   }
   // Dark half-round grille, luminous arabesque-free stepped rays, rising sun.
   V center(0,.311f-2.3f*(1-rise),-1.052f);
   ring(center,X,Y,.071f,2.275f,0,pi,.116f,black,88);
   for(int j=0;j<5;j++){
     float r=2.271f-.044f*j;
     torus(center+Z*.095f,X,Y,r,.017f,j%2==1?amber:bulb,93,7,0,pi);
   }
   for(int i=0;i<27;i++){
     float a=(i+.5f)*pi/27;
     V d=xy(a),v=xy(a+pi*.5f);
     V p=center+Z*.087f;
     tri(p+d*.471f,p+d*2.032f+v*.091f,p+d*2.032f-v*.091f,i%2?gold:bronze);
     V tip=p+d*2.033f+Z*.019f;
     rod(p+Z*.019f,tip,.014f,Ink(cream.color*(.327f+.611f*pushGlow(abs(i-13))),lit),6);
   }
   ring(center+Z*.122f,X,Y,.121f,1.372f,0,pi,.097f,black,56);
   for(int j=0;j<4;j++)torus(center+Z*.191f,X,Y,1.339f-.082f*j,.027f,j%2?gold:pale,61,7,0,pi);
 }
 float pushGlow(int i)const{
    return .147f+.321f*light+.759f*gauss((t-82-i*1.772f)/7.663f)+.441f*gauss((t-148+i*1.761f)/6.471f);
 }
 void theatre(){
   box({0,2.996f,-3.911f},{22,6.301f,.4f},voids);
   for(int s:{-1,1}){
    for(int i=0;i<23;i++){
      float x=2.234f+.339f*i;
      V p(x*s,0,-3.101f+.093f*i);
      rod(p,p+Y*6.816f,.218f,velvet,14);
    }
    for(int i=0;i<4;i++){
      V p={(6.129f+.236f*i)*s,0,-.512f+.181f*i};
      float h=control?4.849f:3.428f+.485f*i;
      box(p+Y*(.5f*h),{.229f,h,.493f},black);
      for(int j:{-1,0,1})rod(p+Z*.237f+X*.071f*j,p+Z*.237f+X*.071f*j+Y*h,.018f,j?gold:bulb,9);
      box(p+Y*h,{.234f,.073f,.527f},gold);
      if(!control)for(int k=0;k<4;k++)chevron(base(p+Z*.279f+Y*(h-.127f*k-.186f)),.221f,.143f,.027f,pale);
    }
    for(int i=0;i<2;i++){
      float r=4.511f+.792f*i;
      torus({0,.004f,0},X,Z,r,.015f,i==3?gold:bronze,128,7,s>0?0.f:pi,s>0?pi:tau);
    }
   }
 }
 House(float frame):t(frame){
   stamp=ease(14,20,t);lift=ease(19,71,t);rise=ease(39,91,t);
   spread=ease(36,101,t);light=ease(44,92,t);
   track=ease(11,108,t);flourish=pulse(t,92,111,117,133);
   baseY=.017f+.413f*lift;
   console=base({0,baseY,0});
   manuals();organist();registration();theatre();
   float sweep=ease(0,83,t);
   V look=mix(V(.123f,.512f,.191f),V(0,.126f,-.979f),track);
   look.y+=.557f*pulse(t,17,51,58,112);
   float d=2.358f+13.733f*track;
   float a=1.042f*(1-sweep);
   cam.look(look+V(sn(a)*d,.056f+.849f*pulse(t,11,41,52,113)+.437f*track,cs(a)*d),look,49.92f+10.71f*track);
   sun={unit(V(-.274f,.916f,.837f)),{0,1.917f,-.281f},10.81f,1568,.011f};aoSize=.089f;
 }
 V sky(V d)const{return V(.044f,.027f,.057f)+V(.062f,.014f,.025f)*pos(d.y);}
 V surface(const Pixel&a,const Raster&r)const{
   V p=a.p,v=-a.ray,n=a.n,c=a.ink.color;
   int m=a.ink.mat;
   float x=fabsf(p.x);
   if(m==pit){
     float ripple=noise(p.x*17.f,p.z*174.f);
     V reflection=image(a,r,.211f*ripple,.163f*ripple);
     return V(.019f,.016f,.033f)+reflection*V(.664f,.604f,.581f)*(.89f-.174f*gauss(p.z*.247f))*(1+.043f*ripple);
   }
   float intensity=.569f+.391f*light+.194f*gauss((t-26.f)*.183f);
   float seam=pow4(1-a.nv);
   float k=pos(a.nd)*a.l,up=pos(n.y),spec=pos(dot(n,unit(v+sun.dir)));
   float gliss=gauss((x-(t-77)*.15f)*1.32f)+.461f*gauss((x+(t-148)*.176f)*1.437f);
   V env=reflect(a.ray,n);
   float b=gauss((fabsf(env.x)-.794f)*7.631f)*.802f+gauss((env.x+.363f)*7.817f)*.886f+gauss(env.x*19.37f)*.617f;
   float foot=.147f+gauss((p.y-.429f)*.424f)*(.44f+.263f*gliss);
   if(m==lit)return c*(1.223f+.341f*gliss);
   if(m==gilt||m==brass||m==pewter){
     float glint=gauss((fabsf(env.x)-.672f)*21.513f)*.471f+gauss((env.y-.327f)*13.17f)*.632f;
     float pulse=.429f*gliss+.618f*gauss((p.y-.519f+.46f*x-.033f*t)*6.711f);
     V film=c*(.197f+.281f*up+.291f*k+.275f*foot+.626f*b);
     film+=V(1.149f,.842f,.471f)*(glint*(.37f+.581f*light)+pulse*(.163f+.711f*b)+.364f*seam+pow32(spec)*.814f);
     return film*intensity*(1.f-a.ao*.461f);
   }
   if(m==polished)return c*(.74f+k)+V(.38f,.211f,.111f)*(.172f*b+.636f*seam+.882f*pow64(spec)+.272f*gauss((env.y-.054f)*39.f));
   if(m==velour)return c*(.372f+.473f*k+seam*.39f)+V(.017f,.012f,.044f);
   if(m==coal)return c*(.563f+.392f*k+.179f*b);
   V colour=c*(V(.349f,.241f,.216f)+V(.971f,.752f,.58f)*k+V(.596f,.391f,.263f)*foot);
   float back=pos(dot(n,V(.41f,.477f,-.771f)));
   colour+=V(1.071f,.691f,.296f)*(.494f*seam+.496f*pow4(back));
   if(m==green||m==silk)colour+=V(.107f,.316f,.21f)*(pow8(spec)+.522f*b);
   return colour*(1.f-.361f*a.ao);
 }
 Frame print(int w,int h){
   // Cut moving pipes at the reflective floor before making the reflected camera.
   vector<Face> old;old.swap(tris);tris.reserve(old.size());
   for(auto& f:old){
    if(max({f.p.y,f.q.y,f.r.y})<=0)continue;
    if(min({f.p.y,f.q.y,f.r.y})>=0){tris.push_back(f);continue;}
    V p[]={f.p,f.q,f.r},n[]={f.n,f.smooth?f.l:f.n,f.smooth?f.k:f.n},q[5],m[5];int k=0;
    for(int j=0;j<3;j++){
     int i=(j+1)%3;
     if(p[j].y>=0){q[k]=p[j];m[k++]=n[j];}
     if((p[j].y>=0)!=(p[i].y>=0)){float t=-p[j].y/(p[i].y-p[j].y);q[k]=mix(p[j],p[i],t);m[k++]=mix(n[j],n[i],t);}
    }
    for(int j=2;j<k;j++)stri(q[0],q[j-1],q[j],m[0],m[j-1],m[j],f.ink);
   }
   silver(*this,w,h,0,1);duplicate.blur(1);
   box({0,-.078f,4},{34,.156f,36},Ink(0x231423,pit));
   Frame f=develop(*this,cam,sun,w,h,2,*this);f.halo(.664f,.849f,.009f);grain(f,.011f,.189f);return f;
 }
};
}
