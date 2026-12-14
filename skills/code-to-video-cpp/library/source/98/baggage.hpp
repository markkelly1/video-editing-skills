// A moving two-energy transmission study. Geometric path length is integrated
// over closed solids by the signed intersections of each divergent beam.
#pragma once
namespace luggage{
Ink foam(V(.046,.026,0)),shell(V(.88,.453,0)),cotton(V(.54,.258,0)),seam(V(1.62,.71,0)),plastic(V(1.44,.68,0)),rubber(V(2.01,.93,0)),steel(V(15.6,2.36,0)),metal(V(8.14,1.27,0)),brass(V(11.4,1.92,0)),bone(V(5.88,.96,0)),screw(V(18.7,2.63,0));
struct Scan : Press {
 void bulge(Basis b,V size,Ink m,float edge=.28f,int sides=40){
   // Inward winding of a latitude mesh reverses the contribution sign.
   patch(sides,sides/2,m*-1,[&](float u,float v){
     float a=tau*u,t=pi*(v-.5f);
     float x=cosf(a)*cosf(t),y=sinf(t),z=sinf(a)*cosf(t);
     auto p=[&](float v){return abs(v)<1e-6f?0.f:signpow(v,edge);};
     return b.at(V(p(x),p(y),p(z))*size*.5f);
   },true);
 }
 void band(Basis b,float w,float h,float rad,float thick,Ink m){
   for(int k:{-1,1}){
     rod(b.at(k*w/2,h/2-rad,0),b.at(k*w/2,-h/2+rad,0),thick,m,10);
     rod(b.at(w/2-rad,k*h/2,0),b.at(-w/2+rad,k*h/2,0),thick,m,10);
   }
   for(int i=0;i<4;i++){
    float a=pi*.5f*i;
    V center=b.at((i==0||i==3?1:-1)*(w/2-rad),(i<2?1:-1)*(h/2-rad),0);
    V prev=center+b.dir(xy(a))*rad;
    for(int j=1;j<=9;j++){
      V p=center+b.dir(xy(a+j*pi/18))*rad;
      rod(prev,p,thick,m,10);prev=p;
    }
   }
 }
 void cog(Basis b,float r,int teeth){
   tor(b.p,b.x,b.y,r*.82,.034,steel,54,8);
   tube(b.at(0,0,-.056),b.at(0,0,.056),r*.29,r*.29,steel,26);
   for(int i=0;i<teeth;i++){
     Basis d=b.roll(i*tau/teeth);
     box(d,{r*.91f,0,0},V(r*.198f,r*2.32f/teeth,.065),brass);
     if(i%4==0)rod(d.at(r*.29,0,0),d.at(r*.82,0,0),.017,metal,8);
   }
 }
 void wardrobe(Basis b,float w){
   // Layers of folded shirts, doubled cuffs, pressed seams and curved collars.
   for(int i=0;i<3;i++){
     Basis q=b.shift({0,-.122f*i,.176f*i}).roll(.027f*signedf(i+14));
     bulge(q,{w,2.42,.23},cotton,.31f,36);
     band(q.shift({0,0,.128}),w-.14f,2.21f,.119f,.016f,seam);
     for(float k:{-1.f,1.f}){
        bulge(q.shift({k*w*.424f,.042f,-.042f}).roll(-.038f*k),V(.234,1.914,.275),cotton);
        Basis sleeve=q.shift({k*.296f,-.403f,.138f}).roll(k*.26f);
        bulge(sleeve,V(.516,1.072,.064),cotton);
        box(sleeve,{0,-.348f,.016f},V(.488,.074,.056),seam);
     }
   }
   Basis front=b.shift({0,-.164f,.478f});
   for(float k:{-1.f,1.f}){
     Basis neck=front.shift({k*.287f,.809f,.006f}).roll(-.724f*k);
     bulge(neck,V(.363,.654,.148),seam,.28f,24);
     box(neck,{.142f*k,.001f,.076f},V(.019,.521,.034),seam);
   }
   tor(front.at(0,.879,-.071),front.x,front.y*.58,.367,.046,seam,40);
   for(float k:{-1.f,1.f}){
     Basis pocket=front.shift({k*.398f,.151f,.041f});
     band(pocket,.454f,.476f,.035f,.009f,seam);
     box(pocket,{0,.197,.009},V(.452,.065,.043),seam);
     for(int i=0;i<9;i++)box(pocket,{-.205f+i*.049f,.226f,.04f},V(.016,.014,.017),metal);
   }
   box(front,{0,-.194f,.031f},V(.143,1.811,.057),seam);
   for(int j=0;j<6;j++)tube(front.at(0,.45-.284*j,.06),front.at(0,.45-.284*j,.097),.041,.041,metal,16);
 }
 void jaws(Basis b,float f){
   float open=.988f*ease(26,59,f)-.988f*ease(67,76,f);
   if(f>=76)open+=.121f*abs(sinf((f-76)*.512f))*expf(-.091f*(f-76));
   cog(b.shift({-.17f,-.099f,.123f}).roll(-open*2.464f),.289f,24);
   cog(b.shift({-.113f,.276f,.163f}).roll(open*3.991f),.135f,12);
   tube(b.at(-.155,-.061,-.31),b.at(-.155,-.061,.416),.053,.053,steel,26);
   for(int i=0;i<17;i++){
     float t=i/17.f;
     V a=b.at(-.204f-.415f*t,.188f+.058f*cosf(t*tau*4),.124f+.058f*sinf(t*tau*4));
     V z=b.at(-.204f-.415f*(t+1.f/17),.188f+.058f*cosf((t+1.f/17)*tau*4),.124f+.058f*sinf((t+1.f/17)*tau*4));
     rod(a,z,.014,steel);
   }
   Basis stem=b.shift({-.61f,.208f,.13f}).pitch(.43f+open*1.36f);
   rod(b.at(-.754,.208,.13),b.at(-.105,.208,.13),.014f,metal);rod(b.at(-.596,.208,.13),b.at(-.657,.208,.13),.042f,steel,16);
   for(float side:{-1.f,1.f})tor(stem.at(-.14,.091f*side,0),stem.x,stem.y,.111f,.029f,metal,27,8);
   for(float k:{-1.f,1.f}){
     Basis j=b.roll(k*(.006f+open*(k>0?.665f:.256f)));
     // The arch is set in depth. Rear teeth show through the near row at oblique angles.
     bulge(j.shift({.685f,k*.376f,0}),V(1.669,.317,.792),rubber,.557f,38);
     box(j,{.566f,k*.366f,.358f},V(1.186,.041,.044),brass);
     rod(j.at(-.11,0,.175),j.at(.203,.361f*k,.176),.054f,metal,13);
     for(int i=0;i<10;i++){
       float u=i/9.f,x=.064f+u*1.364f,z=.356f-.207f*pow4(2*u-1);
       float h=.301f+.087f*sinf(u*pi)+.049f*sq(u);
       float gingiva=.028f+.031f*sq(sinf(u*pi))-.008f*k*sinf(2*u*pi);
       Basis d=j.shift({x,k*(gingiva+h*.5f),z}).roll(k*(.113f-.23f*u)).yaw((u-.5f)*.36f);
       bulge(d,V(.112f+.025f*sinf(pi*u)+.022f*u,h,.187f),bone,.49f,22);
       bulge(d.shift({.002f,k*h*.39f,.096f}),V(.129f,.141f,.067f),plastic,.56f,18);
       tube(d.at(0,.13f*k,.0),d.at(0,.235f*k,.0),.031,.015,metal,9);
       bulge(j.shift({x,k*(.191f+.018f*sinf(i)), -z}),V(.116,.248,.184),plastic,.51f,19);
     }
   }
 }
 void key(Basis b,float swing){
    tor(b.p,b.x,b.y,.354f,.032f,steel,63,11);
    tor(b.at(.011,-.013,-.051),b.x,b.y,.353f,.018f,metal,58);
    for(float side:{-1.f,1.f}){
      Basis a=b.shift({side*.102f,-.332f,side*.064f}).roll(.289f*side+swing*(side>0?1:.63f)).yaw(.375f*side);
      tor(a.at(0,-.119,0),a.x,a.y,.141f,.041f,brass,44,9);
      box(a,{0,-.477,0},V(.111,.536,.092),brass);
      box(a,{-.035,-.48,.061},V(.02,.489,.032),metal);
      for(int i=0;i<4;i++)box(a,{.079f,-.726f+i*.082f,0},V(i%2?.173:.082,.065,.094),brass);
    }
 }
 void suitcase(Basis b,float f){
   bulge(b,V(6.61,3.661,1.47),foam,.212f,70);
   for(float k:{-1.f,1.f}){
     band(b.shift({0,0,.625f*k}),6.495f,3.577f,.314f,.058f,shell);
     band(b.shift({0,0,.061f*k}),6.663f,3.708f,.368f,.031f,metal);
     for(int j=0;j<53;j++){
       float x=-2.98f+j*.115f;
       box(b,{x,k*1.842f,.006f},V(.045,.037,.153),metal);
     }
     for(float p:{-1.f,1.f}){
       Basis a=b.shift({k*3.004f,p*1.512f,0});
       bulge(a,V(.608,.638,1.297),shell,.48f,24);
       tube(a.at(0,0,.678),a.at(0,0,.746),.066,.066,screw,24);
       tor(a.at(0,0,.709),a.x,a.y,.147,.024,metal,30);
     }
     Basis lock=b.shift({k*1.637f,1.746f,0});
     band(lock,.392f,.39f,.074f,.037f,steel);
     for(int j=0;j<4;j++)tube(lock.at(-.138+j*.079,0,-.08),lock.at(-.138+j*.079,0,.074),.033,.033,metal,15);
     Basis leg=b.shift({k*2.326f,-1.926f,0});
     tube(leg.at(0,0,-.166),leg.at(0,0,.165),.16,.16,rubber,36);
     tor(leg.p,leg.x,leg.y,.148,.018,metal);
     tube(leg.at(0,0,-.197),leg.at(0,0,.198),.061,.061,steel,24);
     box(b,{k*2.626f,.007f,.541f},V(.185,3.408,.069),seam);
     band(b.shift({k*2.627f,.239f,.601f}),.327,.414,.024,.026,brass);
   }
   band(b.shift({0,1.963,0}),1.556,.568,.156,.066,rubber);
   rod(b.at(-.645,2.247,0),b.at(.645,2.247,0),.074,plastic,17);
   for(float x:{-.782f,.782f})box(b,{x,1.823,0},V(.188,.262,.323),brass);
   wardrobe(b.shift({-2.103f,.014f,-.214f}),1.48f);
   wardrobe(b.shift({2.247f,.14f,-.462f}),1.309f);
   // Folded layers behind the chattering teeth.
   for(int i=0;i<3;i++)bulge(b.shift({.072f,-.063f,-.613f+.146f*i}),V(2.847f,2.891f,.155f),cotton,.221f);
   for(float k:{-1.f,1.f})band(b.shift({.167f,-.042f,-.42f+.125f*k}),2.61,2.666,.194,.017,seam);
   // Travel glasses with fine metal temples, seen through a soft sleeve.
   Basis specs=b.shift({-.178f,-1.096f,.261f}).roll(-.056f);
   for(float k:{-1.f,1.f}){
      tor(specs.at(.347*k,0,0),specs.x,specs.y*.77,.296,.014,metal,45,7);
      rod(specs.at(.626*k,0,.01),specs.at(-.218*k,.115,-.086),.012,metal,8);
   }
   rod(specs.at(-.075,.05,0),specs.at(.075,.05,0),.015,metal);
   for(int i=0;i<2;i++){
     Basis f=b.shift({-.617f,1.39f-.181f*i,.234f}).roll(.035f);
     tube(f.at(-.646,0,0),f.at(.55,0,0),.068,.068,plastic,18);
     rod(f.at(-.633,0,0),f.at(.521,0,0),.015,metal);
     box(f,{.46,.047,.057},V(.224,.038,.049),brass);
   }
   float jolt=ease(16,30,f),release=ease(65,76,f);
   float shake=step(76,77,f)*expf(-max(0.f,f-76)*.067f)*sinf((f-76)*.45f);
   Basis bite=b.shift({-.702f-.184f*jolt+.125f*release+.036f*shake,.063f+.036f*shake,.134f}).roll(-.059f-.044f*shake);
   jaws(bite,f);
   float snap=ease(39,72,f);
   float slip=(1-snap)*.949f;
   float dwell=max(0.f,f-76);
   float pull=sinf(.217f*dwell)*expf(-.046f*dwell)*.45f;
   float tilt=.71f*(1-snap)+.281f*shake+pull*.58f;
   Basis link=bite.shift({1.398f+slip,.006f+.742f*sinf(pi*snap),.174f}).roll(tilt).shift({.354f,0,0});
   key(link,.246f*sinf(.16f*f)*ease(146,81,f)+.54f*shake+pull);
 }
};
struct Detector{
 int w,h;Frame film;Camera cam;float lens;
 Detector(int w,int h,V eye,V at,float span):w(w*2),h(h*2),film(w*2,h*2){
   cam.look(eye,at,360/pi*atanf(span/(2*len(eye-at))));
   lens=cam.focal(this->w);
 }
 V project(V p){
   V v=cam.b.inv(p);
   return {roundf((.5f*(w-1)+lens*v.x/v.z)*64)*.015625f,roundf((.5f*(h-1)-lens*v.y/v.z)*64)*.015625f,1/v.z};
 }
 // Quantise edges before the top-left test so each intersection is counted once.
 void absorb(Face f){
   V a=project(f.p),b=project(f.q),c=project(f.r);
   auto det=[](V a,V b){return a.x*b.y-a.y*b.x;};
   auto top=[](V d){return d.y>0||(d.y==0&&d.x<0);};
   float area=det(b-a,c-a);if(area==0)return;
   V ink=f.ink.color;if(area<0){std::swap(b,c);area=-area;ink=-ink;}
   int x0=max(0,int(ceilf(min({a.x,b.x,c.x})))),y0=max(0,int(ceilf(min({a.y,b.y,c.y}))));
   int x1=min(w-1,int(floorf(max({a.x,b.x,c.x})))),y1=min(h-1,int(floorf(max({a.y,b.y,c.y}))));
   V ab=b-a,bc=c-b,ca=a-c;
   auto cut=[&](V d){return top(d)?0.f:.00011f;};
   float t0=cut(ab),t1=cut(bc),t2=cut(ca);
   for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
     V p={(float)x,(float)y,0};
     float a0=det(ab,p-a),a1=det(bc,p-b),a2=det(ca,p-c);
     if(a0<t0||a1<t1||a2<t2)continue;
     float depth=area/(a0*c.z+a1*a.z+a2*b.z)-cam.focus;
     film.at(x,y)+=ink*depth;
   }
 }
 void develop(){
   Frame out(w/2,h/2);
   for(int j=0;j<h;j++)for(int i=0;i<w;i++){
     V v=film.at(i,j)*sqrtf(1+sq((i-w*.5f)/lens)+sq((j-h*.5f)/lens));
     // Separate the two basis masses from the logarithmic signal at two energies.
     float low=max(0.f,v.x),hard=max(0.f,v.y);
     float dense=max(0.f,(low-2.02f*hard)*1.476f),soft=max(0.f,low-dense);
     V absorb=V(.052f,.631f,1.62f)*soft+V(1.515f,.72f,.136f)*dense;
     if(control)absorb=V(.57f*low);
     V paper=V(.969,.988,.993);
     V c=paper*V(expf(-absorb.x),expf(-absorb.y),expf(-absorb.z));
     c+=V(.014,.042,.105)*(1-expf(-1.14f*dense));
     out.at(i/2,j/2)+=c*.25f;
   }
   Frame b=out;b.blur(max(1,w/540));
   for(int j=0;j<h/2;j++)for(int i=0;i<w/2;i++){
     V &c=out.at(i,j);
     c+=(c-b.at(i,j))*.689f;
     c+=.008f*signedf(i,j);
   }
   out.output();
 }
};
void take(int f,int w,int h){
 float enter=ease(0,20,f),returning=ease(49,68,f),t=f/143.f,push=ease(30,122,f);
 float impact=sinf((f-19)*.33f)*expf(-max(0,f-19)*.076f)*ease(18,19,f);
 Basis b=Basis{{-1.12f+1.387f*enter-.42f*returning+.125f*impact,-.069f+.083f*impact,0}}.roll(.087f-.224f*enter+.155f*returning-.037f*impact).pitch(-.114f+.24f*t);
 Scan s;s.suitcase(b,f);
 for(float k:{-1.f,1.f}){
    s.box({k*4.214f,-.2,-1.238},V(.332,6,.136),foam);
    for(int j=-6;j<=6;j++)s.rod({k*4.213f,.425f*j-.14f,-1.238f},{k*4.213f,.425f*j+.127f,-1.238f},.093f,plastic,12);
 }
 for(int j=0;j<14;j++){
   float x=-5.3f+j*.866f;
   s.tube({x,-3,-1.727},{x,3,-1.727},.127,.127,foam,12);
 }
 V at={-.148f+.461f*push,.056f-.04f*push,0};
 Detector r(w,h,at+V(-2.17f+3.64f*t,.44f-.41f*t,14.76f-3.18f*push),at,9.115f-3.493f*push);
 for(auto&face:s.tris)r.absorb(face);
 r.develop();
}
}
