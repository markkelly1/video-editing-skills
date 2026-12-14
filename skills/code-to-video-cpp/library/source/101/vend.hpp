// One tooth short. The section aperture follows the running token, then exposes the release gear.
struct Vend:Lab{
 enum Mat{tin=41,alloy,copper,brass,paint,seal,hatch,glass,chip0,chip1,fillet,enamel,board,wire};
 Ink steel=Ink(0xd9e4d3,alloy),gold=Ink(0xffca66,brass),rust=Ink(0xd98042,copper),coal=Ink(0x182b36,tin);
 Ink red=Ink(0xcf3822,paint),mint=Ink(0x32aca0,paint),cream=Ink(0xffedc7,paint),blue=Ink(0x135b64,enamel),lit=Ink(0xffc036,glass);
 float f,arrive,release,turn,roll,drop,throwing;
 float ox,oy,R;V coinA,coinB;Basis packets[2];
 Vend(int w,int h,float t):Lab(w,h),f(143*t){
  spans=true;
  arrive=ease(-6,26,f);
  release=ease(52,67,f);
  turn=ease(61,104,f);
  roll=turn*tau;
  drop=ease(94,143,f);
  throwing=ease(78,147,f);
  float x=-2.81f+1.754f*arrive-.031f*bell((f-30)*.18f);
  coinA=onRamp(x)+V(.473f*release,-.172f*release-2.58f*sq(step(60,86,f)),0);
  coinB=onRamp(-2.678f+1.136f*sq(step(31,52,f))+.49f*ease(52,72,f))+Y*(2.49f*sq(1-step(22,35,f)));
  ox=coinA.x+.116f-.107f*turn;oy=onRamp(x).y-.093f-.564f*release-.019f*turn;
  R=control?0:.828f+.212f*ease(6,54,f)+.17f*release;
  skin();chute();motor();dispenser();
  float da=ease(-4,33,f),db=ease(45,95,f),end=ease(99,143,f);
  V aim={-2.246f+1.271f*da+1.214f*db+.63f*end,.751f-.733f*da-.221f*db-.627f*end,.241f+.234f*db+.621f*end};
  V eye=aim+V(-1.88f+3.19f*t,.61f+.401f*da-.797f*db,4.407f+.873f*db-.583f*end);
  cam.look(eye,aim,49.2f+3.82f*da+5.85f*db-6*end,-.074f+.119f*t);
  sun={unit(V(-.71,.94,1.23)),{-.51,0,0},7.44f,1558,.003f};
  stock={cam.focus,.91f,14,.193f,.21f,.013f,1.088f,.852f,.76f};
  width=.092f;foot=V(.384,.332,.369);bounce=V(.508,.566,.569);sunlight=V(.872,.752,.56);rim=V(.973,.892,.699);
  shoot(*this);
 }
 V onRamp(float x)const{return {x,.181f-.361f*(x+1.056f),.393};}
 // Intersect the cutter with each individual rail and rib, closing the newly
 // exposed side wall with diagonal section lining in arc-length coordinates.
 void panel(float x0,float x1,float y0,float y1,float z0,float z1,Ink ink){
   auto&s=live;
   if(!R||y1<=oy-R||y0>=oy+R||x1<=ox-R||x0>=ox+R){
    s.box({(x0+x1)*.5f,(y0+y1)*.5f,(z0+z1)*.5f},{x1-x0,y1-y0,z1-z0},ink);return;
   }
   vector<float> cuts={y0,y1};
   auto add=[&](float a){if(a>y0&&a<y1)cuts.push_back(a);};
   for(int i=0;i<=132;i++)add(oy+R*cosf(i*pi/132));
   for(float x:{x0,x1})if(abs(x-ox)<R){
      float y=sqrtf(max(0.f,R*R-sq(x-ox)));add(oy-y);add(oy+y);
   }
   std::sort(cuts.begin(),cuts.end());
   for(int i=1;i<cuts.size();i++){
    float l=cuts[i-1],u=cuts[i],m=(l+u)*.5f;if(u-l<.00001f)continue;
    auto cell=[&](float a,float b,float c,float d){
      if(abs(a-b)+abs(c-d)<.000004f)return;
      V A={a,l,z0},B={b,l,z0},C={c,u,z0},D={d,u,z0};V e=Z*(z1-z0);
      s.quad(A,B,C,D,ink);s.quad(A+e,B+e,C+e,D+e,ink);
      auto cap=[&](V p,V q){
       bool section=abs(p.x-q.x)>.000001f;
       s.quad(p,q,q+e,p+e,section?Ink(0xffdb7e,hatch):ink);
       if(section)s.rod(p+e,q+e,.0054f,coal,5,false);
      };
      cap(A,D);cap(B,C);
      if(i==1)s.quad(A,B,B+e,A+e,ink);
      if(i+1==cuts.size())s.quad(D,C,C+e,D+e,ink);
    };
    if(abs(m-oy)>=R){cell(x0,x1,x1,x0);continue;}
    auto cut=[&](float y,float side){return clamp(ox+side*sqrtf(max(0.f,sq(R)-sq(y-oy))),x0,x1);};
    cell(x0,cut(l,-1),cut(u,-1),x0);cell(cut(l,1),x1,x1,cut(u,1));
   }
 }
 void bolt(V o,float r,Ink i){
   auto&s=live;
   s.rod(o,o+Z*r*.26f,r,coal,15);
   s.tube(o+Z*r*.255f,o+Z*r*.682f,r*.86f,r*.81f,i,6,true,false);
   s.rod(o+Z*.68f*r,o+Z*.762f*r,r*.38f,steel,10);
 }
 void skin(){
   auto&s=live;
   s.box({-1.76,.01,-.132},{3.13,4.7,.175},blue);
   s.box({-4.031,0,.536},{1.465,4.863,.837},mint);
   s.box({-4.041,0,.962},{.077,4.86,.048},cream);
   s.box({2.996,0,-.188},{1.41,4.719,1.324},blue);
   for(int k=-9;k<=9;k++)s.box({2.863f,k*.245f,.519},{.855f,.083,.157},mint);
   s.box({-2.91,0,-.47},{.91,4.72,1.61},red);
   panel(-3.54,-.044,-2.21,2.33,.635,.936,red);
   for(int i=0;i<40;i++){
    float y=-2.21f+i*.113f;
    panel(-3.52,-.046,y,y+.038f,.936,.996,i%9==0?gold:Ink(0xec5932,paint));
   }
   panel(-.137f,-.011f,-2.214f,2.34f,.65f,1.019f,cream);
   panel(-.419f,-.281f,-2.22f,2.34f,.997f,1.036f,red);
   panel(-.351f,-.315f,-2.22f,2.34f,1.036f,1.049f,gold);
   for(float y:{-1.691f,1.819f}){
    panel(-3.551,-.157f,y-.121f,y+.121f,.996f,1.037,cream);
    panel(-3.549,-.159f,y-.036f,y+.035f,1.037f,1.058,mint);
   }
   for(int i=0;i<8;i++){
    float y=-1.44f+i*.416f;
    s.box({-3.517f,y,1.024f},{.81,.271,.073},cream);
    s.box({-3.517f,y,1.077f},{.723,.201,.053},blue);
   }
 }
 void token(V o,float rot,float t){
  auto&s=live;V u=xy(rot),v=cross(Z,u);
  s.rod(o-Z*.042f,o+Z*.034f,.261f,gold,48);
  s.rod(o+Z*.035f,o+Z*.042f,.228f,Ink(0xc27a2a,copper),48);
  s.torus(o+Z*.044f,u,v,.231f,.0142f,gold,44,8);
  for(int j=0;j<32;j++){
   V q=along(j*tau/32,u,v);
   s.rod(o+q*.253f-Z*.027f,o+q*.253f+Z*.029f,.011f,steel,5);
   s.ball(o+q*.194f+Z*.046f,V(.0088),gold,6,4);
  }
  for(int j=0;j<5;j++){
   V q=along(j*tau/5,u,v),d=cross(q,Z);
   s.tri(o+Z*.05f+q*.167f,o+Z*.05f-q*.061f+d*.076f,o+Z*.05f-q*.061f-d*.076f,Ink(0xffdd72,glass));
  }
 }
 void chute(){
   auto&s=live;
   token(coinA,-6.52f*arrive-6*release,0);
   token(coinB,-5.8f*step(25,52,f)-1.73f*release,1);
   V n=unit(V(.361f,1,0));
   V a=onRamp(-3.314)-n*.291f,b=onRamp(-1.044)-n*.291f;
   for(float side:{-1.f,1.f}){
     V p=Z*(side*.101f);
     s.beam(a+p,b+p,.064,.055,steel,Z);
     s.rod(a+p-n*.062f,b+p-n*.062f,.034f,rust,12);
     s.rod(a+p+n*.673f,b+p+n*.673f,.037f,gold,13);
   }
   for(int i=0;i<=12;i++){
     V q=mix(a,b,i/12.f);
     s.rod(q-Z*.144f-n*.044f,q+Z*.144f-n*.044f,.034,steel,10);
     bolt(q+Z*.147f-n*.044f,.027f,rust);
   }
   for(float d:{-.327f,.329f})s.rod({-2.68f+d,.937f,.28f},{-2.68f+d,2.289f,.28f},.038,steel,12);
   // The dog catches the first coin on the lip of the chute.
   V p={-.543f,-.349f,.44f};
   V v=rotate(V(-.261,.512,0),Z,-1.276f*release+.13f*ease(73,116,f));
   s.rod(p,p+v,.078,red,15);
   s.rod(p+v-Z*.116f,p+v+Z*.062f,.061,gold,18);
   s.rod(p,p-v*.673f,.066f,red,15);
   s.rod(p-Z*.39f,p+Z*.146f,.095f,steel,15);bolt(p+Z*.147f,.099f,gold);
   V q=p-v*.59f;
   s.wire(121,6,[&](float t){return mix(q,V(-.197f,.062f,.361f),t)+along(t*tau*11,X,Z)*.047f;},.011f,steel);
 }

 void cog(V p,float r,int n,float a){
  auto&s=live;
  s.ring(p,X,Y,r*.694f,r,0,tau,.127,rust,n*3);
  s.torus(p+Z*.071f,X,Y,.803f*r,.013,gold,n*3,6);
  for(int i=0;i<n;i++){
    V d=xy(a+tau*i/n);
    s.block(p+d*r,d*(r*.137f),cross(Z,d)*(1.513f*r/n),Z*.0635f,gold);
    if(!(i%(n/5)))s.rod(p,p+d*(r*.74f),.036f,rust,9);
  }
  s.rod(p-Z*.164f,p+Z*.115f,r*.359f,coal,19);bolt(p+Z*.113f,r*.21f,steel);
 }

 void motor(){
   cog({-.768,-.668,.224},.384f,20,roll);
   cog({-.158,-.668,.224},.217f,10,-roll*2);
   cog({-.555,-1.31,.217},.278f,15,-roll*1.333f);
   live.rod({-.22,-.698,.124},{1.39,-.698,.124},.041f,steel,15);
 }
 V foil(Basis b,float u,float v,float sign,float shake)const{
   float t=sqrtf(sat(1-u*u))*ease(1,.715,abs(v));
   float wrinkle=.029f*wave(47*u+4*v+1.3f*sinf(12*v+u))*ease(.47f,.91f,abs(v));
   float x=u*(.513f+.081f*sq(v)+.028f*wave(v*7+u*3));
   float y=.857f*v+.025f*wave(u*129)*q16(abs(v));
   float z=sign*(.012f+.21f*t+wrinkle+.009f*sinf(u*16+v*6))+.049f*sin(v*5+shake)*sq(u)+.022f*sinf(16*u+3*v);
   return b.at(x,y,z);
 }
 void packet(int j){
  Basis b=packets[j];auto&s=live;
  for(float sign:{-1.f,1.f}){
   V prev[83],l;
   for(int k=0;k<=68;k++){
    V area;
    for(int i=0;i<=82;i++){
     V q=foil(b,i/41.f-1,k/34.f-1,sign,j?0:drop*8);
     if(k&&i)s.quad(area,prev[i],q,l,Ink(0xe74019,chip0+j));
     area=prev[i];prev[i]=l=q;
    }
   }
  }
  for(float sign:{-1.f,1.f}){
    auto seam=[&](float t){return foil(b,sign,2*t-1,0,j?0:drop*8);};
    s.wire(68,6,seam,.015f,red);
    for(int i=0;i<82;i++){
      float u=i/41.f-1,v=(i+1)/41.f-1,r=j?0:drop*8;
      s.quad(foil(b,u,sign,-1,r),foil(b,u,sign,1,r),foil(b,v,sign,1,r),foil(b,v,sign,-1,r),gold);
    }
  }
 }
 void dispenser(){
   auto&s=live;
   s.box({1.211,0,-1.868},{2.49,4.77,.206},blue);
   for(int i=0;i<21;i++)s.box({.061f+i*.118f,0,-1.736},{.039,4.67,.073},mint);
   for(float x:{.058f,2.297f}){
    s.box({x,0,-.511},{.111,4.631,2.05},coal);
    s.box({x,0,.551},{.117,4.597,.044},mint);
    for(int i=-7;i<8;i++)bolt({x,i*.289f,.583f},.041,steel);
   }
   for(float y:{-.882f,1.181f}){
    s.box({1.166f,y,-.602f},{2.226f,.139,2.232},blue);
    s.box({1.166f,y,.531f},{2.176f,.106,.037},steel);
    s.box({1.166f,y,.554f},{1.993f,.043,.011},red);
   }
   for(float x:{.203f,2.126f})s.rod({x,-.721f,-1.222f},{x,1.088f,-1.222f},.031,lit,13);
   auto helix=[&](float t){return V(1.161,.011,-1.706f+2.418f*t)+xy(t*tau*2.49f-roll+2.149f)*.69f;};
   s.wire(202,10,helix,.047f,steel,Z);
   s.ball(helix(1),.057f,red,10,7);
   float z=.191f+.973f*turn;
   packets[0]=Basis{V(1.159f-.074f*turn-.24f*drop,.068f-.042f*turn-1.064f*drop,z+1.145f*drop)}.yaw(.037f+.172f*turn-.661f*drop).pitch(.14f*turn+2.68f*drop).roll(-.061f-.372f*throwing);
   packets[1]=Basis{V(1.166,.087f,z-.974f)}.yaw(-.156f);
   packet(0);packet(1);
   for(float x:{.386f,1.174f,1.973f})s.trim({{x,-1.863f,-.214f}},{.621,.834,.739},.058,red);
 }
 V sky(V ray)const{return rgb(0x122b37);}
 V surface(const Pixel&p,const Raster&r)const{
   int m=p.ink.mat;V u=p.p,c=p.ink.color;
   if(m==hatch){
    float arc=atan2f(u.y-oy,u.x-ox)*R;
    float band=ease(.13f,.242f,abs(saw((arc+u.z*1.14f)*11.f)));
    return mix(rgb(0x211a2a),rgb(0xffdb84),band)*(.813f+.214f*p.nd);
   }
   if(m==glass)return c*1.35f;
   if(m==brass||m==copper||m==alloy)return metal(p,c,.29f);
   if(m==chip0||m==chip1){
    V q=packets[m-chip0].inv(u);
    float x=q.x,y=q.y;
    float rad0=rad(x,y),a=atan2f(y,x);
    float ripple=wave(20*a+7*rad0);
    c=m==chip0?rgb(0xed3819):rgb(0x1fa689);
    c*=.771f+.425f*ripple;
    float crimp=ease(.715f,.755f,abs(y));c=mix(c,rgb(0xffc636)*(.764f+.348f*wave(158*x)),crimp);
    c=mix(c,rgb(0xffe995),bell((abs(y)-.641f-.026f*cosf(x*12))*87));
    float medallion=rad(x,(y-.02f)*.89f);
    c=mix(c,rgb(0xffcd3d),ease(.456f,.427f,medallion+.019f*sinf(a*31)));
    c=mix(c,rgb(0x1c4152),ease(.384f,.372f,medallion));
    for(int i=-1;i<=1;i++){
      float a0=i*.73f+.39f;
      float U=cosf(a0)*(x-i*.113f)+sinf(a0)*(y+.056f*i*i),W=-sinf(a0)*(x-i*.113f)+cosf(a0)*(y+.056f*i*i);
      float r=rad(U,.571f*W);
      V chip=mix(rgb(0xf38c26),rgb(0xffed8b),sat(.612f+W*2+.15f*sinf(U*95)));
      c=mix(c,chip,ease(.139f,.13f,r));
    }
    V d=reflect(p.ray,p.n);
    return Lab::paint(p,c,.36f)+ivory*(.114f*bell(d.x*3.6f)+.187f*q4(1-p.nv)+.081f*wave(7*d.y));
   }
   c*=.98f+.046f*noise((u.x+u.z)*161,u.y*127);
   V a=Lab::paint(p,c,.127f)+ivory*(.124f*q4(1-p.nv));
   if(m==paint)a+=ivory*(.117f*bell((reflect(p.ray,p.n).x-.36f)*8));
   return a;
 }
};
