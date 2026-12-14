#pragma once
// Adaptation of the shared 21-section skull and living cheek, with a single skin
// running continuously over the lips, alae, eyebrow and right up to each lash.
struct Sister {
 Lens& s;
 bool younger;
 float f,age;
 Frame skull;
 V target,skin,hair,iris,flush,lip;
 float breath=0,joy=0,tension=0,tilt=0,flinch=0,raise=0,lid=0,squeeze=0,part=0;
 float mid,span,ex,cheekbone;
 struct Look { V pos,dir; float x,y,cx,cy,w,aperture,br; };
 Look look[2];
 Sister(Lens& stage,bool y):s(stage),younger(y),f(s.f),age(y?0.f:1.f) {
   float nod,turn,bank;
   V root;
   if(y) {
     // She looks up to see if her sister has noticed, tries to swallow
     // the first little laugh. The second one shakes her shoulders.
     float tell=S(31,48,f),peek=window(36.7f,39.1f,73,75.7f,f)+.98f*window(95.3f,98.4f,121,123.9f,f)+.81f*S(130,133,f);
     float bow=window(65,87,91,112,f);
     float catchB=g(f,76,3.9f)-.81f*g(f,81,4.1f)+.62f*g(f,86,3.4f)+.26f*g(f,115,4);
     breath=.86f*sn(.073f*f+.23f)+.26f*sn(.139f*f+.7f)+1.36f*g(f,60,11)+1.91f*catchB+.58f*g(f,111,5);
     nod=.047f-.062f*tell+.173f*bow-.032f*S(117,140,f)-.039f*catchB-.012f*sn(f*.106f+.6f);
     turn=.374f+.17f*S(38,61,f)-.048f*S(75,104,f)+.05f*S(124,142,f);
     bank=-.064f-.052f*tell+.129f*bow+.012f*sn(.119f*f-.24f);
     root=V(-81.2f+4.1f*tell+1.4f*bow,-1.1f+.77f*breath-4.31f*bow+1.7f*tell,-12.f+4*bow+1.5f*sn(.068f*f));
     target=mix(V(-259,104,1270),V(684,123,506),peek);
     target+=V(-52*S(12,14,f)+41*S(27,29,f)+565*window(75,83,95,99,f)+381*window(120,124,130,133,f),-391*bow*(1-peek)+8*sn(.09f*f)-26*g(f,64,4)-125*window(121,124,130,133,f),0);
     joy=.018f+.09f*S(24,39,f)+.61f*S(45,66,f)-.32f*g(f,70,4.6f)+.22f*g(f,82,6.9f)-.26f*S(88,99,f)+.35f*S(103,132,f);
     tension=.18f+.46f*S(27,53,f)+.31f*g(f,70,6)-.29f*S(81,89,f)+.36f*g(f,97,5.7f)-.34f*S(106,131,f);
     part=.11f*(1-S(23,39,f))+.79f*g(f,82.4f,4.32f)+.85f*S(109,129,f)-.13f*S(134,144,f);
     tilt=-.11f-1.93f*g(f,56,19)+1.22f*g(f,97,10);
     lid=window(15,17.5f,18.3f,22.2f,f)+window(71,75,84,94,f)+.38f*window(117,119,119.5f,124,f);
     squeeze=.09f+.54f*joy+.27f*g(f,70,9)+.21f*g(f,116,6);
     flinch=.38f*g(f,57,15)+.92f*g(f,76,13);
     raise=.37f+2.55f*g(f,43,10)-1.3f*g(f,77,13)+1.46f*S(116,139,f);
     skin=rgb(0xecad8f);flush=rgb(0xd56255);hair=rgb(0x572917);iris=rgb(0x807749);lip=rgb(0xba554e);
   }else{
     // Keep the head still. Look, then attempt to keep a straight face.
     float listen=window(77,80,111,113,f);
     float give=S(99,128,f),deflect=S(111,135,f);
     breath=.66f*sn(.058f*f+4.7f)+.4f*sn(.101f*f-1)+.69f*g(f,89,14)-.41f*g(f,120,7);
     nod=-.023f+.009f*sn(.062f*f)-.009f*g(f,21,12)+.023f*S(81,105,f)-.039f*deflect+.013f*g(f,122,5);
     turn=-.391f-.081f*S(81,99,f)+.043f*deflect-.01f*sn(.082f*f+.84f)+.011f*g(f,36,19);
     bank=.012f+.018f*sn(.054f*f+1.3f)+.039f*S(88,116,f)-.024f*deflect;
     root=V(82.8f-1.6f*S(83,102,f)+.6f*sn(.046f*f),3.6f+.87f*breath-1.34f*give,6+1.2f*sn(.054f*f+.7f)-2.3f*deflect);
     target=mix(V(-197,123,1340),V(-805,-115,529),listen);
     target+=V(56*S(20,22,f)-32*S(46,48,f)+33*S(92,94,f),12*g(f,28,19)-38*S(99,101,f)+24*S(127,129,f),0);
     joy=.01f+.17f*S(89,101,f)-.124f*g(f,109,4)+.38f*give+.055f*g(f,133,4);
     tension=.08f+.43f*g(f,110,6)-.05f*give;
     tilt=.13f+1.36f*S(92,112,f)-.46f*S(116,134,f);
     part=.11f+.18f*g(f,67,12)-.1f*S(87,104,f)+.059f*S(127,143,f);
     lid=window(23,25.2f,25.8f,30,f)+.11f*g(f,79,1.7f)+window(109,111.5f,112,116.9f,f);
     squeeze=.23f+.08f*S(83,97,f)+.301f*give+.091f*g(f,123,6);
     raise=.04f+1.71f*g(f,85,9)+.54f*g(f,104,9)-.27f*give;
     flinch=.23f*g(f,105,10);
     skin=rgb(0xd79a7e);flush=rgb(0xb96150);hair=rgb(0x352220);iris=rgb(0x625236);lip=rgb(0x994137);
   }
   if(getenv("OBLIQUE")) turn+=younger?.91f:-.91f;
   skull=pose(root,turn,nod,bank);
   mid=younger?-54.8f:-58.4f;
   span=(younger?23.2f:23.8f)+4.3f*joy-.55f*tension;
   ex=younger?30.7f:31.7f;
   cheekbone=younger?6.9f:6.f;
   for(int i=0;i<2;i++){
    float d=i?1:-1;
    Look& a=look[i];
    a.cx=d*ex;a.cy=2.f+.45f*d+.25f*age;
    a.pos=V(a.cx,a.cy,49.4f);
    a.dir=unit(skull.inverse(target)-a.pos);
    a.x=a.cx+10.67f*a.dir.x;a.y=a.cy+.51f+10.44f*a.dir.y;
    a.w=13.95f+.19f*d+.06f*age;
    a.aperture=(1-S(0.f,1.f,lid*(1+.023f*d)))*(.947f-.294f*squeeze+.023f*d);
    a.br=raise*(d>0?1:.68f)+.44f*d-.58f*squeeze;
   }
 }
 V profile(float y)const{
  struct Shape{float y,w,f,b;};
  static constexpr Shape q[]={
    {-100,.65f,54,53},{-98,13,65,35},{-94,22,70,12},{-88,30,72,-7},{-78,40,71,-24},
    {-68,48,69,-35},{-58,55,69,-45},{-48,60,68,-56},{-35,64,66,-69},{-24,67,65,-77},
    {-11,69,65,-83},{3,68,66,-85},{16,67,68,-86},{30,68,69,-83},{46,68,68,-77},
    {61,68,65,-73},{75,61,57,-68},{88,52,45,-58},{100,36,26,-43},{107,19,10,-25},{109,.5f,-7,-8}};
  int a=0;while(a<19&&q[a+1].y<y)++a;
  auto key=[&](int i){auto v=q[clamp(i,0,20)];return V(v.w,v.f,v.b);};
  V out=spline(key(a-1),key(a),key(a+1),key(a+2),lin(q[a].y,q[a+1].y,y));
  out.x+=g(y,-39,26)*(younger?1.65f:-1.13f)+g(y,-66,17)*(younger?-.6f:.56f);
  out.y+=g(y,-83,19)*(younger?-3.f:.36f);
  return out;
 }
 struct Eye { float t,h,top,bot,cut; };
 Eye edges(float x)const{
   auto& a=look[x>0];float t=(abs(x)-ex)/a.w;
   float h=powf(pos(1-t*t),.84f);
   float mid=a.cy+(1.12f-.36f*age)*t+.59f*(a.y-a.cy)*h-.53f*h+.14f*sn(t*4.63f-.4f);
   float cut=mid-1.79f*h-.84f*g(t,-.853f,.122f)+.22f*g(t,.81f,.19f);
   float top=cut+h*a.aperture*(5.89f+.25f*a.br-.22f*t+.69f*g(t,-.34f,.53f)+.14f*sn(5.32f*t+.12f));
   float bot=cut-h*a.aperture*(3.11f+.84f*t-1.03f*joy-.27f*age+.16f*g(t,.32f,.46f));
   return {t,h,top,bot,cut};
 }
 struct Oral { float u,h,line,gap,up,dn; };
 Oral lips(float x)const{
   float u=x/span,t=abs(u),h=powf(pos(1-u*u),.66f);
   float line=mid+(joy*8.32f-1.07f)*sq(min(t,1.14f))+tilt*clamp(u,-1.f,1.f)
     -.58f*g(x,0,4.12f)+.31f*g(abs(x),8,4)-joy*.56f*g(t,.46f,.27f)+.31f*joy*g(t,.89f,.15f);
   line+=.21f*sn(5.4f*u+.71f)+.64f*tension+.46f*joy*g(t,.67f,.27f)+tension*.63f*sn(u*5+.3f);
   float gap=h*(.21f+part*(2.74f-1.13f*t*t))*(1-.26f*sq(t));
   float up=(5.6f-.74f*age)*(1-.39f*tension-.127f*joy)*h*(1+.19f*g(t,.234f,.19f)-.069f*g(t,0,.17f));
   float dn=(7.63f-.83f*age)*(1-.31f*tension-.139f*joy)*h*(1+.16f*g(t,.23f,.24f));
   return {u,h,line,gap,up,dn};
 }
 float noseX(float y)const{return (younger?-.58f:.62f)*sn(.11f*y+.6f);}
 float noseY()const{return younger?-34.f:-36.5f;}
 float nostril(float x,float y)const{
   float ax=abs(x-noseX(y));
   return sq((ax-(9.1f+.4f*age+.43f*flinch))/3.95f)+sq((y-noseY()+1.21f-.32f*(ax-9.f)-.22f*sn(.8f*x))/1.37f);
 }
 float crease(float y)const{
   float u=sat((noseY()-y+5)/28);
   return 16.9f+15.3f*u-4.1f*sq(u)+joy*(1.2f+2.4f*u);
 }
 float wrinkle(float x,float y)const{
   float a=abs(x),d=a-ex;
   float z=0;
   float l=(y-34-.00245f*a*a+.42f*sn(.22f*x+.1f*y)-.22f*sn(.74f*x));
   z+=(.04f+.13f*age)*g(l,0,10)*g(x,0,36)*sn(.91f*l);
   z-=(.13f+.15f*age)*g(a,3.1f+.12f*y,1.8f)*g(y,22,8);
   float r=(y-1)-(d-14)*.07f;
   z+=(.06f+.081f*age+.15f*joy)*sn(r*(1.77f-.049f*(d-14))+.22f*sn(a*.8f))*g(d,19,6.6f)*g(r,0,6);
   z-=(.19f+.18f*age+.16f*joy)*g(y,-6.74f-.23f*(d-11)+.17f*sn(.34f*x),.89f)*g(d,12,7.1f);
   z-=(.12f+.21f*age)*g(y,-1.13f-.41f*(d-15)+.08f*sn(.84f*x),.7f)*g(d,18,5.91f);
   return z;
 }
 float relief(float x,float y)const{
   float a=abs(x),side=x>0?1:-1;
   float d=a-ex,orb=g(d,0,19),br=look[x>0].br;
   // Cheekboned face, muscle drawn out and up to the temple in a smile.
   float z=-(8.2f+1.18f*age)*orb*g(y,4,12.5f)+(4.35f+.9f*age)*g(d,-3,22)*g(y,16+br+.08f*d,8);
   z-=g(a,61,10)*g(y,12,19)*2.15f;
   z+=1.74f*g(a,14,15)*g(y,-19,16)+1.1f*g(a,22,17)*g(y,-36,14);
   z+=(cheekbone+3.12f*joy)*g(d,9,18)*g(y,-16+4.8f*joy,14.3f);
   z+=(4.3f-1.6f*age+3.35f*joy)*g(a,40+3*joy,19)*g(y,-35+4*joy,19);
   z-=(1+1.56f*age)*g(a,50,10)*g(y,-40,13);
   z+=side*.74f*g(a,36,13)*g(y,-21,22);
   z-=(.94f+.21f*age+.52f*joy)*g(a,crease(y),4.23f)*g(y,mid+12+joy*4,14);
   z+=.53f*g(a,crease(y)+6.5f,5.3f)*g(y,mid+12,18);
   z+=wrinkle(x,y);
   // Fine nasal dorsum joins the glabellar pad above the raised domes.
   if(a<62){
     float b=x-noseX(y),n=y-noseY();
     float rad=8.62f+1.63f*g(n,44,13)+2.37f*g(n,5,13);
     float width=11.f+.65f*age+.65f*flinch;
     float bridge=(9.1f*g(n,23,21)+7.7f*g(n,11,18)+2.69f*age*g(n,17,19)+2.28f*g(n,49,13));
     float tip=10.5f*g(n,6.7f,7.91f);
     z+=((bridge+tip)*g(b,0,rad)+1.41f*g(abs(b),3.57f,4.38f)*g(n,7,7))*S(-5.2f,5.3f,n);
     z+=3.4f*g(b,0,4.34f)*g(n,.35f,4.65f);
     z+=(10.f+.57f*flinch)*g(abs(b),width,5.4f)*g(n,2.46f,6.59f);
     z-=1.31f*g(abs(b),width+5.6f-.045f*sq(n-1),1.87f)*g(n,1,6.4f);
     z-=1.56f*bell(sqrt(nostril(x,y)));
     z-=.79f*g(abs(b),8.7f,1.61f)*g(n,1,4.3f);
     z+=.85f*g(a,3.4f+.08f*pos(-n),3.3f)*g(n,-8.16f,6.77f);
     z-=.37f*g(a,0,2.7f)*g(n,-9,6);
   }
   if(a>2&&a<66&&y>-26&&y<32){
    float base=z;
    auto E=edges(x);auto& A=look[x>0];
    float e=E.t,b=(y-A.cy)/13;
    float ext=pos(abs(e)-1);
    float top=E.top-1.67f*ext,bot=E.bot+1.56f*ext;
    // Orbicular fat lies on an ellipsoidal shell over the globe.
    float corner=sat(S(1.25f,.67f,abs(e)));
    float skinSclera=g(e,0,1.06f)*g(b,0,.86f);
    z+=9.0f*skinSclera+1.9f*g(d,-3.7f,14)*g(y,2,9);
    z+=1.52f*g(x,A.x,7.8f)*g(y,A.y,6.8f);
    float fold=top+2.41f+1.29f*E.h+3.61f*(1-A.aperture)*E.h;
    z+=corner*((2.23f*g(y,top+1.25f,1.74f)+.78f*g(y,top+.35f,.77f))*S(-.6f,.36f,y-top)
            -(1.06f+.16f*age)*g(y,fold,1.31f)+1.44f*g(y,fold+3.14f,3.87f));
    z+=corner*(1.42f+.32f*joy)*g(y,bot-1.23f,2.16f)*S(-.7f,.14f,bot-y);
    z+=orb*(1.17f+.36f*age+.64f*joy)*g(y,-6+.015f*d*d+1.63f*joy,3.31f);
    z-=(.38f+.44f*age)*orb*g(y,-9+.019f*d*d+1.35f*joy,2.13f);
    z-=(.31f+.11f*age)*corner*g(y,bot-3.44f-.65f*E.h,1.34f);
    z=mix(base,z,S(3,14,a)*S(66,49,a)*S(-26,-14,y)*S(32,21,y));
   }
   if(y<-29){
     // Philtrum, lip roll, central tubercle, separate chin and mentolabial groove.
     z+=(4.46f+1.58f*tension)*g(a,0,24)*g(y,mid+5,14.1f);
     z-=2.23f*g(a,0,15.7f)*g(y,mid-11.8f,4.27f);
     z+=(2.17f+1.31f*tension)*g(a,0,16)*g(y,mid-21+3.1f*tension,9.4f);
     z-=1.62f*g(a,25,11)*g(y,-69,11);
     z-=(.84f+1.36f*joy)*g(a,span+1.2f,3.72f)*g(y,mid-1.5f+9.36f*joy+side*tilt,5);
     z-=(1.13f*joy+.17f)*g(a,span+4.22f,2.53f)*g(y,mid+9*joy,2.81f);
     auto M=lips(x);
     if(M.h>0){
       float r=y-M.line;
       float u=pos(r-M.gap)/(M.up+.2f),v=pos(-r-M.gap)/(M.dn+.3f);
       z+=M.h*((2.67f+.92f*g(a,0,5.1f)-.84f*tension)*g(u,.24f,.68f)*S(-.81f,.66f,r)
             +(3.27f-.61f*tension)*g(v,.45f,.68f)*S(-.81f,.66f,-r)
             +.6f*g(u,1,.2f)*S(0,1.46f,r)-1.19f*g(r,0,max(.71f,M.gap+.33f)));
       // Soft tissue folds back into the dark gap. The maxillary teeth
       // behind it belong to the skull, never to the lip coordinates.
       z-=5.78f*S(.32f,1.35f,M.gap)*S(M.gap+.26f,M.gap-1.39f,abs(r));
     }
   }
   return z;
 }
 float jaw(float x,float y)const{
   return y-2.74f*part*S(mid,-91,y)+(5.7f-2.76f*age)*S(-32,-94,y)+.43f*g(x,31,16)*g(y,-37,17);
 }
 V front(float x,float y,float extra=0)const{
   V a=profile(y);float c=sqrt(pos(1-sq(x/a.x)));
   float flat=.5f+.5f*c+.11f*(1-c)*c;
   return {x,jaw(x,y),mix(a.z,a.y,flat)+relief(x,y)*S(.04f,.65f,c)+extra};
 }
 V colour(float x,float y)const{
   float a=abs(x);
   V c=mix(skin,flush,(.57f+.16f*joy)*g(a,41,18)*g(y,-22,18));
   c=mix(c,flush,.48f*g(a,0,16)*g(y,noseY()+4,11));
   c=mix(c,c*V(.69f,.49f,.59f),.84f*g(a,ex,20)*g(y,6,12));
   c=mix(c,c*V(.84f,.76f,.87f),.67f*g(a,ex-4,16)*g(y,-6,5));
   c=mix(c,c*V(.88f,.92f,1.03f),.45f*g(a,47,13)*g(y,20,24));
   return c;
 }
 void face(){
  Local local(s,skull);
  // Higher density in the small moving features than the rear scalp.
  s.grid(410,355,younger?FACE:SKIN,[&](float u,float v){
    float a=(u-.5f)*tau;a-=.695f*sn(a);
    float y=v<.082f?mix(-100.f,-71.f,v/.082f):
      v<.347f?mix(-71.f,-43.f,(v-.082f)/.265f):
      v<.52f?mix(-43.f,-14.f,(v-.347f)/.173f):
      v<.79f?mix(-14.f,20.f,(v-.52f)/.27f):mix(20.f,109.f,(v-.79f)/.21f);
    V q=profile(y);float c=cs(a),x=q.x*sn(a);
    V p=c>0?front(x,y):V(x,jaw(x,y),mix(q.z,q.y,.5f+.5f*c));
    return Point(p,c>0?colour(x,y):skin*.68f,x,c>0?y:y+350);
  },true);
  for(float d:{-1.f,1.f}){ear(d);brow(d);lashes(d);}
  if(younger)dentition();
  locks();
 }
 void dentition(){
   const float divide[]={0.f,8.24f,14.75f,20.17f,25.f};
   for(int i=0;i<4;i++)for(float side:{-1.f,1.f}){
     s.grid(14,8,CREAM,[&](float u,float v){
       float x=side*mix(divide[i],divide[i+1],.005f+.99f*u);
       float edge=mid-.55f+.0047f*x*x+.33f*sq(2*u-1)+.09f*side;
       float y=edge+v*6.14f;
       float z=70.41f-.019f*x*x+.34f*sn(pi*u)-.44f*sq(v);
       return Point(V(x,y,z),rgb(0xeacfae)*(.75f+.15f*sn(u*pi)+.04f*sn(v*pi)),u,abs(x));
     });
   }
 }
 void lashes(float d);
 void brow(float d);
 void ear(float d);
 void locks();
 void body();
};
#include "portraiture.hpp"
