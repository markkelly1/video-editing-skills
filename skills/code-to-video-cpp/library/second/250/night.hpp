#pragma once
#include "rain.hpp"
namespace night{
using namespace cast;
V ink=grey(21),nickel=grey(194);
constexpr float floorY=-145;
struct Beats {
 float f,draw,reveal,shock,retract,close,jump,runout,drive,pulse;
 V car;
 Frame luggage,lid;
 float angle;
 Beats(float t) {
    f=t*143;
    draw=S(30,81,f);
    reveal=window(18,55,116,142,f);
    shock=S(83,100,f);
    retract=S(103,139,f);
    close=sq(lin(107,119,f));
    jump=bell((f-119)*.52f);
    runout=S(116,144,f);
    drive=S(3,114,f);
    car=V(-3630+833*S(1,95,f), floorY, -11650+83*f);
    pulse=powf(.5f+.5f*cs(tau*(f-8)/18),7);
    luggage=pose({586-516*draw-147*retract,1288+48*draw+18*sn(pi*draw)-61*retract-9*jump,196-32*draw+83*retract},
                 -.172f+.085f*draw-.140f*runout,.10f+.285f*S(44,83,f)-.18f*retract,.012f+.049f*draw-.13f*runout);
    angle=1.21f+.81f*S(30,74,f)-.63f*S(93,108,f)-1.39f*close+.084f*bell((f-120.3f)/.83f);
    lid=luggage.child(pose({0,0,-187},0,-angle)).child(pose({0,0,187}));
 }
};
// Rounded luggage rims are drawn as a succession of rectangular cross-sections with
// tangent-continuous corners. The two lining surfaces meet on a single brass hinge.
inline V outline(float u,float w,float d,float r){
 int q=int(floorf(u*4))%4;
 float a=frac(4*u);
 float x=q==0||q==3?1:-1,z=q<2?1:-1;
 float theta=(q+S(0,.5f,a))*pi*.5f;
 V c((w-r)*x,0,(d-r)*z);
 float e=sat((a-.5f)*2);
 if(q%2)c.z*=1-2*e;else c.x*=1-2*e;
 return c+V(r*cs(theta),0,r*sn(theta));
}
inline void rim(Film&s,float w,float d,float r,float y,float height,V col,Material m){
 s.grid(80,1,m,[&](float u,float v){return Point(outline(u,w,d,r)+Y*(y+v*height),col,u*1750,v*height);},true);
}
inline void loop(Film&s,float w,float d,float y,float r,float thickness,V col,Material m=METAL){
 s.thread([&](float u){return outline(u,w,d,r)+Y*y;},thickness,col,m,80,6);
}
inline void half(Film&s,float d){
 const float h=d>0?56.f:104.f;
 V leather=grey(78),lining=grey(210);
 rim(s,280,187,28,0,h*d,leather,ARCH);
 rim(s,267,174,17,0,h*d,grey(164),CREAM);
 s.grid(72,24,CREAM,[&](float u,float v){
   float x=529*(u-.5f),z=347*(v-.5f);
   float puff=3+3*sn(pi*u)*sn(pi*v)+2*cs(62*v+u)*g(abs(x),254,31)+1.8f*cs(88*u+v)*g(abs(z),155,40);
   return Point({x,(h-puff)*d,z},lining*(.94f+.03f*sn(13*v+u*3)),x,z);
 });
 s.box({0,d*h,0},{521,3,368},leather,ARCH);
 s.box({0,d*h,0},{554,3,325},leather,ARCH);
 s.grid(240,8,CREAM,[&](float u,float v){
    float k=sn(pi*v),fold=sn(u*tau*80)*k;
    V p=outline(u,267,174,17);
    p.x*=1-(6*k+3*fold)/267;p.z*=1-(6*k+3*fold)/174;
    return Point(p+Y*d*(3+v*(h-6)),grey(161+38*fold),u*1760,v*h);
 },true);
 for(float px:{3.f,h-6}){
  loop(s,278,185,d*px,26,4,grey(53),ARCH);
  loop(s,279,186,d*(px==3?9:h-13),27,1.1f,nickel);
 }
 loop(s,273,180,d*2,23,7,nickel);
 loop(s,260,167,d*(h-8),14,4,grey(138),CREAM);
 for(float a:{-1.f,1.f}){
   // Vernier locks and rolled leather guards over the corners.
   for(float b:{-1.f,1.f}){
     V p(a*251,d*(h-8),b*159);
     s.egg(p,{30,11,29},grey(51),ARCH,22,9);
     s.pipe(p+Y*d*9,p-Y*d*12,26,31,grey(116),METAL,22);
     s.egg({a*252,d*(h-16),b*187},{5,5,2},nickel,METAL);
   }
   s.box({a*156,d*16,189},{43,30,5},nickel,METAL);
   s.box({a*156,d*13,193},{28,17,5},grey(50),STEEL);
   s.box({a*156,d*11,198},{20,13,5},nickel,METAL);
   s.box({a*218,d*h*.5f,188},{21,h*.92f,4},grey(44),ARCH);
   for(float e:{-1.f,1.f}) s.stick({a*218+e*8,d*5,190},{a*218+e*8,d*(h-4),190},.91f,grey(145),CREAM);
 }
 if(d<0){
   for(float a:{-1.f,1.f}){
     s.box({a*75,-38,191},{34,39,7},nickel,STEEL);
     s.pipe({a*75,-38,190},{a*75,-38,208},10,9,nickel,METAL);
     s.pipe({a*181,0,-190},{a*212,0,-190},8,8,nickel,METAL);
     s.thread([&](float u){return V(a*(75-26*(1-cs(u*pi*.5f))),-38,204+37*sn(u*pi*.5f));},8.6,grey(41),ARCH);
     // Unfastened fabric stays lie slack in the empty lower compartment.
     s.grid(32,2,CLOTH,[&](float u,float v){
        float l=1-u;
        float z=-171+u*266+6*sn(7*u),x=a*(130+sn(pi*u)*25-41*u+16*(v-.5f));
        return Point({x,-89+72*l*l*l*l+6*sn(13*u),z},grey(117),u*262,v*16);
     });
     s.box({a*90,-84,93},{24,6,14},grey(50),STEEL);
   }
   s.pipe({-50,-38,241},{50,-38,241},12,12,ink,ARCH,18);
   s.stick({-51,-30,246},{51,-30,246},2.5f,grey(133),STEEL);
 }else{
   // A folded lining pocket flush to the lid and a piped, vacant centre panel.
   loop(s,241,144,45,22,1.6f,grey(176),CLOTH);
   s.grid(80,6,CREAM,[&](float u,float v){
     return Point({(u-.5f)*490,36+3.8f*sn(178*u)*v,-151+68*v+11*sn(pi*u)},grey(144+21*cs(178*u)*v),490*u,68*v);
   });
   s.thread([&](float u){return V((u-.5f)*490,33,-83+11*sn(u*pi));},4,grey(98),CLOTH,24,6);
 }
}
inline void valise(Film&s,Beats b){
 {Local bottom(s,b.luggage);half(s,-1);}
 {Local top(s,b.lid);half(s,1);}
 for(float a:{-1.f,1.f}){
  V anchor=b.luggage(a*254,-19,-75),latch=b.lid(a*254,16,-75);
  V mid=.5f*(anchor+latch)+b.luggage.z*(118*S(1.8f,0,b.angle));
  s.pipe(anchor,mid,3,3,nickel,STEEL);s.pipe(mid,latch,3,3,nickel,STEEL);
  s.egg(mid,{7,7,7},grey(94),METAL,8,6);
 }
}
inline void sleeveTo(Film&s,V shoulder,V wrist,V pole,V cloth,float width,float length,float fore,V cuff=grey(235)){
 if(getenv("MARKS"))fprintf(stderr,"span %.0f / %.0f; ",len(shoulder-wrist),length+fore);
 V elbow=sleeve(s,shoulder,wrist,pole,cloth,width,CLOTH,true,length,fore);
 V axis=unit(wrist-elbow);
 s.pipe(wrist-axis*21,wrist+axis*7,width*.58,width*.56,cuff,CLOTH,20);
 s.pipe(wrist-axis*21,wrist-axis*17,width*.69,width*.69,cloth*.78f,CLOTH,20);
 s.egg(wrist,{26,24,24},cuff,CLOTH,16,9);
 for(int i=0;i<3;i++)s.egg(wrist-axis*(40+i*18)+Z*(width*.54f),{5,5,4},ink,STEEL,10,7);
}
// The travelling pad on the underside, its opposing thumb, and every distal link
// share the case coordinate system until release. Finger centres run 9 mm below the base.
inline V catchCase(Film&s,Beats b,bool her){
 float d=her?1:-1;
 float away=her?1-S(49,76,b.f):S(106,131,b.f);
 float grip=her?S(71,79,b.f):1-S(101,111,b.f);
 V offset=her?V((-89)-max(0.f,b.luggage.p.x-124),-48,49):V(292,81,-51)-Y*(98*window(106,117,118,130,b.f));
 if(!her)offset+=V(110,35,-62)*S(125,142,b.f)-Y*34*window(105,108,111,116,b.f);
 V wrist=b.luggage((her?-163.f:317.f),-123.5f,her?158:148)+offset*away;
 if(her)wrist=mix(wrist,{-246,1097,254},S(.52f,.83f,away));
 V col=her?grey(91):grey(187);
 Material mat=her?CLOTH:FACE;
 Local palm(s,Frame{wrist,b.luggage.x*d,b.luggage.y,b.luggage.z});
 s.egg({29,0,0},{50,18,36},col,mat,25,13);
 s.egg({54,2,0},{27,14,37},col,mat,21,12);
 if(her){
    s.thread([&](float u){return bez({-45,-48,21},{-18,-10,13},{21,-2,2},u);},20.f,col,mat,14,12);
    s.egg({-16,-17,7},{25,18,24},col,mat);
 }
 if(her)for(int i=-1;i<=1;i++)s.stick({12,-15,14.f*i},{54,-11,15.f*i},1.1f,grey(151),STEEL,6);
 for(int i=0;i<4;i++){
   float scale=1-.19f*(i==0)-.06f*(i==1)-.081f*(i==3);
   float z=(i-1.5f)*17.9f,l=58+5*scale;
   V p(l,4,z);
   V q=p+V(34,6,1.5f*(i-1.5f))*scale;
   V r=q+V(23,1,1.2f*(i-1.5f))*scale;
   V end=r+V(19,(her?1.f:2.f)+8*away,0)*scale;
   s.thread([&](float u){return u<.45f?mix(p,q,u/.45f):u<.75f?mix(q,r,(u-.45f)/.3f):mix(r,end,(u-.75f)/.25f);},[&](float u){return (10-3*u+.6f*cs(14*u))*scale;},col,mat,16,8);
   s.egg(end,{7,7,7},col,mat,10,7);
 }
 // Thumb hooks the front lip after the fingers seat.
 float front=her?40:50;
 V a(20,1,19),q(39,-1,front+12),r(46,31+19*grip,front+10),end(69,14+41*grip,front);
 s.thread([&](float u){return cubic(a,q,r,end,u);},[&](float u){return 16-7*u;},col,mat,18,12);
 s.egg(end,{10,10,9},col,mat,12,8);
 if(!her)s.egg(end+Z*8,{6,5,1.6f},grey(215),FACE,10,6);
 return her?s.F(-45,-48,21):wrist;
}
inline void fedora(Film&s){
 s.lathe({0,52,-5},{{94,-5,99},{91,2,99},{90,36,98},{79,66,95},{75,77,89},{67,79,78},{33,59,45},{0,58}},grey(40),CLOTH,54,1,5,.86f);
 s.lathe({0,52,-5},{{93,0,102},{92,25,101}},grey(20),CLOTH,52,0,5,.86f);
 auto brim=[](float u,float v){float a=u*tau;return V((82+48*v)*sn(a),50+(9-16*cs(a)-13*cs(2*a))*v,-4+(90+59*v)*cs(a));};
 s.grid(62,7,CLOTH,grey(44),860,48,brim,true);
 s.thread([&](float u){return brim(u,1);},2.4,grey(74),CLOTH,62,7);
 s.box({91,65,0},{7,18,50},grey(51),CLOTH);
}
#include "grip.hpp"
#include "audit.hpp"
inline void swap(Film&s,Beats b){
 float f=b.f,lean=window(34,77,114,144,f);
 float breath=sn(tau*f/104);
 V canopyGrip(-211-8*b.reveal-98*b.runout,1396+71*b.reveal-50*b.runout,-91-96*b.reveal);
 float pitch=.729f-.581f*b.reveal+.02f*breath;
 float bank=-.231f+.357f*b.reveal;
 float twist=-.17f+.385f*b.reveal+.064f*b.runout;
 Frame silk=pose({},twist,pitch,bank);
 V top=canopyGrip+silk.y*885;
 for(int i=0;i<2;i++){
   bool she=i==0;float d=she?1.f:-1.f;
   float turn=she?window(89,105,124,143,f):window(78,95,117,133,f);
   float look=she?window(85,102,121,137,f):window(75,90,117,130,f);
   V p=she?V(-486+48*lean-61*b.runout-101*window(78,96,128,143,f),1230-37*lean+4*breath,31+25*lean):V(910-168*b.draw+43*b.runout+127*window(32,46,57,67,f)+96*window(88,104,115,136,f),1287-30*lean+4*breath,-171+199*S(34,70,f));
   Frame body=pose(p,d*(1.23f+.12f*lean+(she?.23f:.27f)*turn),.108f+.141f*lean,d*.044f*lean);
   V coat=grey(she?175:53),skin=grey(she?208:178);
   V neck=body(0,258,16);
   V head=body(0,she?386:403,14)+V(d*(11+24*lean),7*turn,-28*turn+5*breath);
   float angle=d*(1.13f+.14f*b.draw+(she?.67f:.79f)*turn);
   Frame skull=pose(head,angle,.135f+.279f*lean-(.34f*(she?.7f:1.f))*turn+.09f*b.runout,d*(.04f+.04f*breath-.07f*turn));
   V gaze=mix(mix(V(she?600:-340,1594,42),b.luggage.p,window(31,56,104,125,f)),b.car+Y*1236,look);
   Player actor{s,skull,neck,gaze};
   actor.wide=she?-.31f:.69f;actor.leanness=she?.06f:.42f;actor.skin=skin;
   actor.makeup=she?.89f:.05f;actor.frown=.22f+.49f*look+.16f*lean;actor.blink=window(55+i*8,56+i*8,57+i*8,59+i*8,f)+window(115-i*12,117-i*12,118-i*12,120-i*12,f);
   actor.arch=.35f*look+.22f*lean;actor.aside=.25f*d*look;actor.age=she?.08f:.59f;
   actor.laugh=.25f*look;actor.pout=.11f*lean;actor.rouge=she?grey(66):grey(110);
   int j=s.verts.size();
   actor.neck(she?1.02f:1.16f);
   {Local face(s,skull);actor.head();
     if(she)coiffure(s,true,grey(32),4*breath-10*turn);
     else{
       s.egg({0,18,-30},{79,76,59},ink,HAIR);
       fedora(s);
     }
   }
   scan(s,b,j,she?"bob":"fedora"); j=s.verts.size();
   {Local torso(s,body);overcoat(s,she,coat);
     if(she){
       s.lathe({0,280,0},{{89,-47,91},{99,-36,101},{84,-7,91},{81,14,89},{77,27,84}},grey(35),CLOTH,42,2);
       s.egg({33,253,95},{28,26,25},ink,CLOTH);
       for(float a:{-1.f,1.f})s.grid(12,27,CLOTH,grey(42),55,196,[&](float u,float v){return V(38+(u-.5f)*51+a*53*v+19*sn(5*v),252-152*v+21*u,113+39*sn(pi*v)+31*v+7*sn(12*u));});
     }else{
       s.egg({0,262,26},{74,46,83},grey(152),CLOTH);
       for(float side:{-1.f,1.f})s.grid(8,6,CLOTH,grey(218),61,83,[&](float u,float v){
         return mix(V(side*(9+68*u),289-6*u,85-27*u*u),V(side*45,221,114),v)+Z*(7*sn(pi*v));
       });
       s.egg({0,247,99},{21,29,21},grey(32),CLOTH);
       s.pipe({0,235,106},{0,75,135},13,24,grey(35),CLOTH);
     }
   }
   if(she)for(float step:{-1.f,1.f}){
      V hip=body(step*83,-322,0),ankle={-464+57*step,85,-89*step};
      V knee=bone(hip,ankle,X,419,415);
      legs(s,hip,knee,ankle,grey(69),75,CLOTH,12);
      V toe=ankle+V(97,-61,0);
      s.egg(toe,{79,24,51},grey(33),ARCH,22,11);
      s.egg(ankle+V(13,-32,0),{79,27,43},grey(29),ARCH,21,11,pose({},0,0,-.29f));
      s.pipe(ankle+V(-32,-32,0),ankle+V(-32,-84,0),28,15,grey(27),STEEL,13);
      s.egg(ankle+V(60,-38,2),{17,6,31},grey(151),STEEL,12,7);
   }
   scan(s,b,j,she?"trench":"suit"); j=s.verts.size();
   V near=body(-d*(she?164:187),224,16),far=body(d*(she?164:187),224,9);
   V palm=catchCase(s,b,she);
   scan(s,b,j,she?"her-palm":"his-palm"); j=s.verts.size();
   sleeveTo(s,near,palm,{-.43f*d,-1,she?.85f:.46f},coat,she?60:68,she?297:319,she?262:281,she?grey(58):grey(222));
   scan(s,b,j,she?"her-sleeve":"his-sleeve"); j=s.verts.size();
   if(she){
     V wrist=shaftHand(s,Frame{canopyGrip,silk.x,silk.y,silk.z});
     sleeveTo(s,far,wrist,{-1,-1,-.5f},coat,59,282,241,grey(45));

   }else{
     // The giver steadies the outside of the lid. His hand lets it go before he lets go of the base.
     V wrist=lidHand(s,b,skin);
     scan(s,b,j,"lid-grip");j=s.verts.size();
     sleeveTo(s,far,wrist,{.37f,-.72f,-1.78f},coat,66,319,281);
   }
   scan(s,b,j,she?"her-grip":"lid-sleeve");
 }
 if(getenv("MARKS"))fprintf(stderr,"#%.0f\n",f);
 valise(s,b);int canopyStart=s.verts.size();
 if(!getenv("BARE")||getenv("AUDIT"))rain::canopy(s,top,786,bank,pitch,twist,grey(30),true);
 scan(s,b,canopyStart,"canopy");
 if(getenv("ENV_CHECK")){
   float over=0; V at;
   for(int k=canopyStart;k<s.verts.size();k++){
     V a=s.verts[k].p;
     float limit=abs(a.z)>709?391:a.y>2195?435:a.y>1779?676:850;
     if(a.x-limit>over){over=a.x-limit;at=a;}
   }
   if(over>0)fprintf(stderr,"%.0f %f: %.1f %.1f %.1f\n",b.f,over,at.x,at.y,at.z);
 }
}
inline void location(Film&s,Beats b) {
 // Shallow steps, gutter, road and a rainy canyon of apartment blocks.
 s.box({-471,-111,-9600},{2020,222,21600},grey(109),WALL);
 s.box({-1419,-66,-9920},{187,156,22100},grey(191),WALL);
 s.box({-5020,-280,-9860},{7100,270,21900},grey(63),WALL);
 for(int i=-1;i<34;i++){
   float z=1580-i*657;
   s.box({-495,-2,z},{1970,5,8},grey(61),WALL);
   s.box({-1419,12,z},{184,10,11},grey(93),STEEL);
 }
 s.box({-474,-1,-7200},{9,3,18100},grey(47),WALL);
 for(int i=0;i<12;i++) s.box({-2970,-143,990-i*2837.f},{74,4,1233},grey(200),WALL);
 // Brick frame and heavy dressed lintels around the open sash.
 s.box({650,465,0},{280,942,1592},grey(101),DUST);
 s.box({650,2678,0},{280,778,1592},grey(108),DUST);
 s.box({650,3506,1033},{280,7012,498},grey(99),DUST);
 s.box({650,3506,-6932},{280,7012,12286},grey(106),DUST);
 s.box({481,905,0},{427,94,1807},grey(192),ARCH);
 s.box({526,829,0},{325,68,1716},grey(137),ARCH);
 s.box({469,198,0},{369,396,2082},grey(111),ARCH);
 for(float d:{-1.f,1.f}){
   s.box({551,1574,d*789},{151,1275,133},grey(53),ARCH);
   s.box({483,1594,d*857},{157,1363,93},grey(147),ARCH);
   s.box({479,1594,d*784},{79,1301,46},grey(186),ARCH);
   s.box({619,1594,d*710},{111,1297,43},grey(179),ARCH);
   s.box({657,1598,d*684},{37,1281,41},grey(39),ARCH);
   for(int j=0;j<3;j++)s.box({391-j*8.f,1594,d*(824+j*36)},{27,1367,14},grey(134),ARCH);
   for(int j=0;j<2;j++) s.box({424,979+j*1222.f,d*846},{163,52,124},grey(159),ARCH);
 }
 s.box({542,2268,0},{213,143,1684},grey(141),ARCH);
 s.box({521,2226,0},{159,31,1639},grey(209),ARCH);
 for(int i=0;i<20;i++){
   Local blind(s,pose({712,1904+25.f*i,0},0,0,.39f));
   s.box({},{66,8,1391},grey(155),ARCH);
 }
 for(float d:{-1.f,1.f}){
    s.pipe({737,1900,d*592},{737,2285,d*592},2,2,ink);
 }
 // Rear window in the room, lit in strips. The figure breaks the rectangle.
 s.box({2031,1518,-221},{211,3040,4505},grey(148),GLASS);
 s.box({1342,1490,-1020},{1494,3050,83},grey(194),GLASS);
 for(int i=0;i<17;i++){
   s.box({1911,392+i*109.f,0},{44,50,3526},grey(53),GLASS);
   s.box({1298,392+i*109.f,-960},{1360,45,41},grey(58),GLASS);
 }
 for(int i=0;i<9;i++)s.box({1903,1457,412.f*i-1660},{94,2248,44},grey(29),ARCH);
 s.pipe({372,28,-1112},{372,6082,-1112},57,57,grey(87),STEEL,23);
 for(int i=0;i<5;i++)s.pipe({372,409+i*591.f,-1112},{372,454+i*591.f,-1112},69,69,grey(141),STEEL);
 for(int j=0;j<7;j++){
   float z=-2126-2299*j;
   s.box({322,3064,z-1050},{391,6128,229},grey(88),DUST);
   s.box({358,2685,z},{502,207,2188},grey(146),ARCH);
   s.box({365,937,z},{468,88,1864},grey(124),ARCH);
   for(int k=0;k<3;k++){
     float y=1612+k*1942;
     s.box({448,y,z},{142,1293,1602},grey(37),ARCH);
     for(int x=-2;x<=2;x++)for(int a=-1;a<=1;a++){
       float light=noise(j,x+4,k)>.76f?210.f:62.f;
       s.box({362,y+a*402,z+x*304},{31,374,263},grey(light+randpm(x,a,k)*18),GLASS);
     }
     for(int i=-3;i<=3;i++)s.box({274,y-292,z+i*233},{28,782,17},ink,STEEL);
     s.box({274,y+35,z},{28,41,1640},grey(36),STEEL);
   }
 }
 // Gas standards and ovoid cut-glass lamp bowls.
 for(int j=0;j<5;j++){
   V p(-1358,0,-6762-4194*j);
   s.lathe(p,{{129,0},{130,99},{109,117},{86,187},{69,328},{59,345},{61,415},{39,429},{32,2280},{75,2378},{58,2428},{108,2463}},grey(54),STEEL,22,2,7);
   s.egg(p+Y*2630,{158,198,158},grey(347),LAMP,20,12);
   s.lathe(p,{{160,2698},{132,2741},{82,2776},{21,2784},{0,2824}},ink,STEEL,21);
   for(int i=0;i<5;i++){
     V n=yaw(X,1.257f*i);s.stick(p+Y*2460+n*93,p+Y*2698+n*159,6,grey(45),STEEL,7);
   }
 }
 s.box({-3192,4172,-18222},{15996,8895,787},grey(111),GLASS);
 for(int k=0;k<13;k++){
   float x=-9134+k*934;
   s.box({x,3607,-17318},{865,7764,140},grey(73+randpm(k)*21),GLASS);
   for(int i=0;i<7;i++){
     float h=972+992*i;float value=noise(k,i)>.65?235:45+noise(i,k)*42;
     s.box({x,h,-17205},{570,708,97},grey(value),GLASS);
     s.box({x,h,-17120},{32,708,113},grey(22),MATTE);
     s.box({x,h,-17120},{586,28,113},grey(28),MATTE);
   }
 }
 s.box({-7977,4527,-7778},{290,9982,19825},grey(43),GLASS);
 for(int i=0;i<18;i++)for(int j=0;j<7;j++){
   V p(-7734,1148+1212*j,-1114*i);
   float value=noise(i,j,8)>.61?188:36;
   s.box(p,{83,938,767},grey(value),GLASS);
   s.box(p+X*61,{39,978,67},ink);
   s.box(p+X*61,{39,65,787},ink);
 }
 for(int j=0;j<6;j++){
   float z=-6100-1395*j;
   s.thread([&](float u){return V(-7600+8100*u,2490+j*280+1541*sq(u*2-1),z+215*sn(u*pi));},12.f,ink,STEEL,31,5);
 }
}
#include "road.hpp"
#include "haze.hpp"
inline V stock(Film&s,Surface a,Beats b){
 auto [p,n,c,v,u,w,m]=a;
 if(m==WALL)return grey(pavement(s,a,b));
 if(m==GLASS||m==LAMP)return grey(luma(c)*(m==LAMP?1.27f:1.f));
 if(m==DUST){
   float row=floorf(p.y/85),z=frac(p.z/244+frac(row*.5f)),l=frac(p.y/85);
   float seam=S(.033f,.067f,min(z,1-z))*S(.04f,.094f,min(l,1-l));
   a.c*=.85f+.20f*seam+.15f*randpm(int(row),floorf(p.z/244+frac(row*.5f)))+.083f*fBm2(.1f*p.y,.1f*p.z);
 }
 V base=rain::print(s,a,-.22f+.82f*s.t);
 float value=base.x;
 if(m==CREAM){
    value*=.87f;
    value+=3.5f*sn(u*.95f+sin(w*.16f));
 }
 if(m==WAX||m==STEEL){
   V reflected=n*dot(v,n)*2-v;
   float hi=bell((reflected.y+.023f)*8);
   value=luma(c)*(.36f+.48f*pos(n.y))+109*hi+35*pos(reflected.y);
   if(m==STEEL)value+=39*cs(reflected.x*21)*pos(n.y);
 }
 value+=searchHit(b,p)*(.44f*luma(c)+56);
 
 if(m==SILK){
   float x=frac(u*37.f),y=frac(w*72.f);
   int cellX=floorf(u*37.f),cellY=floorf(w*72.f);
   float wet=noise(cellX,cellY,24);
   float dx=x-.19f-.55f*noise(cellX,cellY,47),dy=y-.15f-.51f*noise(cellX,cellY,31);
   if(wet>.932f){
     float drop=bell(dx*13)*bell(dy*9)*S(.21f,.52f,w);
     float rim=bell(13*(dx-.056f))*bell(12*(dy+.083f));
     value+=drop*(41+109*wet)*(.37f+value*.006f)-rim*value*.39f;
   }
 }
 if(m==CREAM)value=max(value,luma(c)*(.44f+.16f*pos(n.y)));
 if(m==ARCH)value+=luma(c)*(.12f+.08f*fBm2(u*.34f,w*.25f));
 if(!s.control) {
   float pass=S(107,143,b.f);
   if(m==SILK)value*=1-.67f*pass;
   else value*=1-.19f*pass;
 }
 if(p.z<-1800) value=mix(value,111.f,.52f*S(-3000,-18220,p.z));
 return grey(value);
}
inline void shot(Film&s){
 Beats b(s.t);
 float f=b.f;
 float m=S(8,105,f),end=S(116,142,f);
 V eye(-691+197*m,2080-179*m,3070-1310*m+96*end),focus(-473+459*m,1227+122*m,135+17*m);
 if(getenv("REVERSE")){
    eye={531,1429,1511};focus={111,1267,129};
 }
 if(getenv("LOW")){
    eye={-346,476,1031};focus={74,1240,177};
 }
 s.cam=View(s.W,s.H,eye,focus,.805f+.16f*m,V(-.111f+.067f*m,1,0));
 s.shadows(1660,{-3130+3540*s.t,2940,4011},{0,1340,0},1.06f);
 if(!getenv("BARE")){location(s,b);patrol(s,b);}
 swap(s,b);
 if(getenv("MARKSONLY")){s.color.resize(s.w*s.h);return;}
 s.expose([&](Surface a,int x,int y){return stock(s,a,b);});
 s.contact(87,.53f);
 if(!getenv("BARE")){vapour(s,b);rain::rain(s);spatters(s,b);}
 if(!getenv("FAST")){
   s.lens([&](int x,int y,float q){return (1.51f+m*3.12f)*(1-q*len(eye-focus));},20,13);
   s.flare(.148f,12);
 }
 for(int j=0,i=0;j<s.h;j++)for(int k=0;k<s.w;k++,i++){
  float p=s.color[i].x;float v=1-.43f*(sq(k/float(s.w)-.5f)+sq(j/float(s.h)-.5f));
  p=pos((p-18)*1.17f);p=min(p,207+48*(1-expf(-pos(p-207)/48)));
  p=p*v+4+randpm(i,int(f+.5f))*4.3f;
  s.color[i]={p*.988f,p,p*1.025f};
 }
}
}
