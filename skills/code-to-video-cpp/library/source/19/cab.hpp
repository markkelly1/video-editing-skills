#pragma once
#include "film.hpp"
namespace cab{
const V sun=norm(V(-.73,.518,.523)),sky(.485,.784,.981),haze(.294,.357,.379),lamp(1,.726,.381);
const V taxi(.865,.329,.007),rubber(.008,.009,.008),trim(.052,.049,.042),chrome(.285,.283,.263),plain(.47,.443,.34);
V environment(V r){
 float a=atan2f(r.x,r.z);
 float s=fr(a*4.731f);
 float roof=.146f+.563f*hash1(int(floorf(a*4.731f)));
 float windows=S(.22,.31,fr(a*27.12f))*S(.16,.32,fr(r.y*16.1f));
 V b=mix(V(.063,.067,.062),V(.208,.282,.301),windows);
 if(s<.07f)b*=.42;
 V c=mix(b,sky*(1.56f-.73f*r.y),S(roof-.029,roof+.028,r.y));
 c=mix(V(.108,.099,.09)*(.91f+.54f*r.y),c,S(-.068,.117,r.y));
 c+=lamp*powf(sat(dot(r,sun)),194)*9.31f;
 return c;
}
V surface(V color,V n,V p,V eye,float spec=.046f){
 V view=norm(eye-p);
 V ambient=mix(V(.102,.079,.063),V(.412,.539,.682),S(-1,1,n.y));
 V c=color*(ambient+lamp*(2.17f*sat(dot(n,sun))));
 if(spec>.08f){
  V r=refl(-view,n);
  float edge=f5(1-sat(dot(n,view)));
  c+=environment(r)*(spec*(.56f+1.43f*edge));
  c+=V(1,.834,.57)*(spec*9.31f*powf(sat(dot(n,norm(sun+view))),229.f));
 }
 return mix(c,haze,1-expf(-.0034f*len(eye-p)));
}
float carX(float t){return -8.36f+14.66f*t;}
struct Pose{
 float t,x,pitch,roll,rise;
 V pos;
 Pose(float t):t(t){
  x=carX(t);
  float pass=max(0.f,(x+1.71f)/5.12f),air=4*sat(pass)*(1-sat(pass));
  float land=max(0.f,pass-1);
  float after=sinf(18.7f*land)*expf(-5.21f*land);
  pitch=.173f*sinf(5.37f*sat(pass))*S(-.12,.19,pass)*(1-S(.7,1.03,pass))-.048f*after;
  roll=-.098f*air+.029f*after;
  rise=.48f*air-.053f*after;
  pos=V(x,rise,.18f*sinf(3.91f*t)-.088f);
 }
 V R(V p)const{return p.rx(roll).rz(pitch);}
 V T(V p)const{return R(p)+pos;}
 V local(V p)const{return (p-pos).rz(-pitch).rx(-roll);}
};
struct Cab:Pose{
 Frame& f;
 Cab(Frame& f,float t):Pose(t),f(f){}
 V paint(V p,V n,V color,float metal=.12f){
  V out=surface(color,R(n),T(p),f.eye,metal);
  return out*(.368f+.632f*S(.147,.845,p.y));
 }
 void face(V p,V u,V v,V n,V c,float spec=.127f){
  f.face(T(p),R(u),R(v),paint(p,n,c,spec));
 }
 void box(V p,V d,V c,float spec=.12f){
   for(float k:{-1.f,1.f}){
    face(p+X*(k*d.x),Y*d.y,Z*d.z,X*k,c,spec);
    face(p+Y*(k*d.y),Z*d.z,X*d.x,Y*k,c,spec);
    face(p+Z*(k*d.z),X*d.x,Y*d.y,Z*k,c,spec);
   }
 }
 void tube(V a,V b,float r,float h,V c,float spec=.36,int m=16){
  f.tube(T(a),T(b),r,h,[&](V p,V N,float){return surface(c,N,p,f.eye,spec);},m);
 }
 void ball(V p,V radii,V c,float spec=.31,int m=16){
  f.ball(T(p),R(X*radii.x),R(Y*radii.y),R(Z*radii.z),[&](V q,V n){return surface(c,n,q,f.eye,spec);},m,m*2/3);
 }
 void wheel(float front,float k){
  V origin(1.58f*front,.37f-.087f*S(.058,.269,rise),.858f*k);
  if(T(origin).y<.371f)origin.y+=.371f-T(origin).y;
  float theta=-x/.374f;
  struct Profile{float r,z;V c;float gloss;};
  vector<Profile> points={
   {.0,-.136,trim,.042},{.29,-.129,rubber,.041},{.354,-.097,rubber,.032},{.371,-.063,rubber,.026},
   {.374,-.029,rubber,.036},{.374,.024,rubber,.046},{.37,.072,rubber,.04},{.357,.113,rubber,.042},
   {.332,.128,rubber,.041},{.313,.132,trim*.34f,.027},{.302,.133,plain*.71f,.053},{.287,.134,plain*.71f,.053},
   {.281,.134,rubber,.04},{.244,.127,rubber,.064},{.237,.121,trim,.223},{.231,.126,chrome,.63},
   {.215,.114,trim*.41f,.11},{.188,.111,trim*.41f,.168},{.17,.136,chrome,.65},{.131,.148,chrome,.83},
   {.088,.152,chrome,.73},{.075,.158,trim,.33},{.044,.165,chrome,.69},{0,.166,chrome,.76}};
  auto pos=[&](Profile q,float a){return origin+V(q.r*cosf(a),q.r*sinf(a),k*q.z);};
  int m=points.size()-1;
  f.mesh(72,m,[&](float u,float v){
    int j=lroundf(v*m);auto q=points[j];float a=TAU*u+theta;
    V p=pos(q,a);
    V n=norm(cross(pos(q,a+.015f)-pos(q,a-.015f),pos(points[min(m,j+1)],a)-pos(points[max(0,j-1)],a)))*k;
    V color=paint(p,n,q.c,q.gloss);
    return f.pt(T(p),color*(.59f+.41f*S(-.12,.21,p.y-.037f)));
  });
  for(int i=0;i<12;i++){
   float a=i*TAU/12+theta;
   V p=origin+V(.192f*cosf(a),.192f*sinf(a),.126f*k);
   ball(p,{.013,.013,.006},rubber,.016,8);
  }
 }
 float width(float x,float y){
  float side=.994f-.036f*sq((y-.678f)/.36f)-.101f*S(2.367,2.53,fabsf(x));
  side+=.018f*bump((y-.797f)*33);
  return side;
 }
 void shell(float k){
  auto point=[&](float x,float v){
    float q=min(.421f,abs(abs(x)-1.58f));
    float low=.317f+sqrtf(max(0.f,.421f*.421f-q*q));
    low+=.086f*S(2.21f,2.53f,fabsf(x));
    float high=1.027f+.034f*cosf(x*1.67f);
    float y=mix(low,high,v);
    return V(x,y,k*width(x,y));
  };
  f.mesh(190,26,[&](float u,float v){
    float x=mix(-2.51f,2.51f,u);V p=point(x,v);
    V N=norm(cross(point(x+.01f,v)-point(x-.01f,v),point(x,v+.018f)-point(x,v-.018f)))*k;
    V c=paint(p,N,taxi,.223f);c*=.678f+.322f*S(.0,.221,v);
    c*=.948f+.072f*n2(x*17.62f,p.y*37.7f);
    c+=V(.004,.016,.018)*S(.071,.19,n2(x*87,p.y*29))*S(.09,.0,v);
    return f.pt(T(p),c);
  });
  for(float x:{-1.58f,1.58f})for(int j=0;j<46;j++){
    auto pos=[&](float a){return V(x+.428f*cosf(a),.318f+.428f*sinf(a),k*.989f);};
    tube(pos(PI*j/46),pos(PI*(j+1)/46),.013,.013,chrome,.65,7);
  }
  for(int i=0;i<34;i++)for(int j=0;j<2;j++){
    float x=-2.32f+.14f*i,y=.812f+j*.04f;
    V c=(((i+j)&1)?rubber:plain*.78f);
    face({x,y,k*(width(x,y)+.011f)},X*.0704f,Y*.0205f,Z*k,c,.056);
  }
  for(float y:{.767f,.878f,1.005f})tube({-2.41f,y,.999f*k},{2.43f,y,.999f*k},.012,.012,chrome,.53);
  for(float x:{-1.223f,-.206f,.891f}){
    for(int j=0;j<14;j++){
     float y=.362f+j*.046f;
     tube({x,y,(width(x,y)+.003f)*k},{x,y+.046f,(width(x,y+.046f)+.003f)*k},.008,.008,rubber,.02,5);
    }
  }
  V stamp(.294f,.586f,k*.996f);
  ball(stamp,{.148,.152,.012},V(.014,.024,.022),.08,32);
  ball(stamp+Z*(k*.008f),{.137,.141,.013},V(.722,.308,.047),.123,32);
  ball(stamp+Z*(k*.017f),{.112,.116,.014},V(.019,.026,.023),.078,32);
  for(int a=-1;a<=1;a++)for(int b=-1;b<=1;b++)if((a+b)%2==0)
   face(stamp+V(.049f*a,.049f*b,k*.032f),X*.0245f,Y*.0245f,Z*k,V(.762,.419,.116),.07f);
  for(float x:{-1.041f,-.023f}){
    V p(x,.924f,.987f*k);
    box(p,{.108,.021,.025},chrome,.82);ball(p+X*.082f+Z*.026f*k,{.018,.018,.012},rubber,.045,9);
  }
  tube({.756,.998,.954f*k},{.783,1.139,1.131f*k},.027,.019,chrome,.66);
  ball({.771,1.167,1.143f*k},{.043,.074,.114},chrome,.682,23);
 }
 void panes(V a,V b,V c,V d){
  V eye=local(f.eye);
  auto p=[&](float u,float v){return mix(mix(a,b,u),mix(d,c,u),v);};
  V n=norm(cross(b-a,d-a));if(dot(n,(a+b+c+d)*.25f-Y*1.29f)<0)n=-n;
  f.mesh(88,54,[&](float u,float v){
    V pt=p(u,v);V view=norm(eye-pt);
    V N=norm(n+norm(b-a)*(.163f*(u-.5f))+norm(d-a)*(.094f*(v-.5f)));
    V r=refl(-R(view),R(N));
    float light=S(.01,.59,v)*(.81f+.19f*u);
    V color=mix(V(.006,.013,.014),V(.143,.236,.254),light);
    auto shadow=[&](V o,V scales){
      V a=(pt-o)*scales,b=norm(view*scales);
      float l=dot(a,b);
      return l>0?S(1.07,.91,len(a-b*l)):0.f;
    };
    float driver=max(shadow({.18,1.386,.453},{10.6,7.5,10.4}),shadow({.146,1.113,.426},{5.5,3.7,4.1}));
    driver=max(driver,shadow({.245,1.372,.453},{14,14,15}));
    driver=max(driver,shadow({.242,1.441,.453},{7.5,37,9}));
    driver=max(driver,shadow({.321,1.132,.426},{4.37f,18.2f,11}));
    driver=max(driver,shadow({-.024,1.22,.424},{8.68,4.31,4.3}));
    color*=1-driver*.958f;
    float fresnel=.057f+.377f*f5(1-abs(dot(view,n)));
    color+=environment(r)*fresnel+V(.008,.012,.014);
    color+=V(.037,.044,.049)*bump((v-.873f+.072f*u)*8);
    if(v<.065f||v>.93f||u<.028f||u>.974f)color*=.214f;
    return f.pt(T(pt),color);
  });
  tube(a,b,.015,.015,chrome,.625);tube(b,c,.017,.017,chrome,.641);
  tube(c,d,.016,.016,chrome,.714);tube(d,a,.016,.016,chrome,.694);
 }
 void coach(){
  for(float k:{-1.f,1.f}){
   wheel(-1,k);wheel(1,k);shell(k);
  }
  box({0,.525,0},{2.423,.19,.854},rubber,.024f);
  box({0,.866,0},{2.454,.144,.956},taxi,.1f);
  f.mesh(42,32,[&](float u,float v){
    float x=mix(-2.477f,2.502f,u),z=-.962f+1.924f*v;
    V p{x,1.086f-.074f*powf(abs(z),6)+.032f*cosf(x*1.221f),z};
    V n=norm(V(.042f*sinf(x*1.221f),1,.392f*powf(z,5)));
    return f.pt(T(p),paint(p,n,taxi,.172));
  });
  for(float k:{-1.f,1.f}){
   V a{.995,1.061,.889f*k},b{.493,1.58,.796f*k},c{-1.316,1.573,.784f*k},d{-1.72,1.051,.877f*k};
   panes(a,b,{-.222f,1.58f,.797f*k},{-.218,1.064,.884f*k});
   panes({-.291f,1.064,.884f*k},{-.29,1.58,.797f*k},c,d);
   tube(a,b,.049,.046,taxi,.184);
   tube(c,d,.102,.123,taxi,.18);
   tube({-.259,1.06,.881f*k},{-.257,1.603,.793f*k},.041,.042,trim,.213);
   tube(a,d,.038,.041,chrome,.58);
   tube(b,c,.043,.043,taxi,.191);
   tube({.633,1.056,.893f*k},{.38,1.58,.798f*k},.012,.012,chrome,.432);
   f.mesh(30,14,[&](float u,float v){
     float x=mix(-1.367f,.554f,u),z=.811f*v*k;
     V p(x,1.669f-.051f*powf((u-.5f)*2,4)-.062f*powf(v,5),z);
     V n=norm(V(.237f*powf(2*u-1,3),1,.251f*k*powf(v,4)));
     return f.pt(T(p),paint(p,n,taxi,.167));
   });
  }
  panes({.995,1.061,-.889},{.995,1.061,.889},{.493,1.58,.796},{.493,1.58,-.796});
  panes({-1.72,1.051,.877},{-1.72,1.051,-.877},{-1.316,1.573,-.784},{-1.316,1.573,.784});
  box({-.298,1.588,0},{.871,.042,.77},taxi,.132);
  box({-.156,1.678,0},{.216,.026,.403},trim,.196);
  box({-.156,1.778,0},{.169,.088,.346},V(.937,.701,.157),.105);
  for(int j=-4;j<=4;j++)for(int k=0;k<2;k++){
   if((j+k)%2==0)face({.016,1.746f+.059f*k,.064f*j},Y*.03f,Z*.032f,X,trim,.072f);
  }
  // Recessed grille and four headlamp bowls.
  box({2.47,.733,0},{.063,.284,.94},taxi,.141);
  box({2.539,.771,0},{.018,.205,.545},rubber,.014);
  for(int i=-16;i<=16;i++)box({2.565,.77f,.032f*i},{.011,.195,.006},chrome,.532);
  for(int j=-3;j<=3;j++)box({2.579,.77f+j*.061f,0},{.008,.006,.531},chrome,.49);
  for(float k:{1.f,-1.f}){
   box({2.554,.805,.745f*k},{.018,.147,.191},trim,.08);
   for(float z:{.64f,.849f}){
    V p(2.581,.839,z*k);
    ball(p,{.042,.104,.104},chrome,.76,22);
    ball(p+X*.024f,{.041,.084,.084},V(.854,.811,.64),.72,22);
    face(p+X*.067f,Y*.018f,Z*.043f,X,V(5.3,3.96,2.22),.212);
   }
   box({2.563,.624,.747f*k},{.027,.034,.092},V(.793,.125,.012),.26);
   box({2.641,.466,.466f*k},{.044,.142,.041},trim,.106);
   box({-2.502,.772,.812f*k},{.031,.119,.105},V(.31,.009,.004),.34);
   box({-2.513,.533,0},{.085,.067,.946},chrome,.71);
   tube({2.503,.441,.561f*k},{2.621,.45,.912f*k},.08,.084,chrome,.61);
   tube({.981,1.119,.384f*k},{.957,1.169,.117f*k},.009,.009,rubber,.023);
  }
  box({2.601,.459,0},{.071,.077,.943},chrome,.632);
  box({2.679,.441,0},{.017,.066,.161},V(.668,.293,.052),.067);
  tube({2.478,1.023,0},{2.484,1.121,0},.011,.008,chrome,.72);
  ball({2.482,1.137,0},{.017,.021,.04},chrome,.8);
 }
};
void street(Frame& f){
 RNG rng{34561};
 auto col=[&](V p,V c){float depth=len(p-f.eye);return mix(c,haze,1-expf(-depth*.0059f));};
 auto seen=[&](V p,float r){V q=f.view(p);return q.z>-r&&fabsf(q.x)<.5f*f.w*q.z+f.focal*r*1.41f;};
 for(int i=-6;i<=5;i++){
  V o(-76-hash1(i)*14.f,0,i*8.1f);
  V wall=col(o,V(.213,.149,.081));
  float h=15+hash1(381+i)*24;
  f.box(o+Y*h*.5f,{3,h*.5f,4.0f},wall);
  for(int j=0;j<min(6,int(h/3.3f)-1);j++)for(int k=-1;k<=1;k++)
   f.box(o+Y*(3+j*3.3f)+Z*k*2.1f+X*3.14f,{.21,1,.676},wall*.577f);
 }
 for(int j=-13;j<=4;j++){
  V origin(j*8.52f-1.46f,0,-8.56f-hash1(j)*1.49f);
  RNG rand{uint32_t(2721*j)};
  if(!seen(origin,8))continue;
  V wall=col(origin,(j%3==0?V(.114,.031,.018):j%3==1?V(.191,.143,.078):V(.104,.069,.046))*rand(.66,1.131));
  int floors=5+int(rand(0,5.9f));
  float height=3.45f*floors;
  V dark=col(origin,{.019,.027,.031}),stone=col(origin,V(.218,.166,.115)*rand(.62,1.61));
  f.box(origin+Y*(height*.5f)-Z*3.12f,{4.24f,height*.5f,3.12},wall);
  for(int k=0;k<32;k++){
    V p=origin+Y*(3.933f+.173f*k);
    f.line(p-X*4.21f+Z*.008,p+X*4.21f+Z*.008,.005f,wall*.636f);
    for(int m=0;m<19;m++){
      V b=p+X*((m-9)*.429f+(k%2)*.213f)+Z*.008;
      f.line(b,b+Y*.171f,.004f,wall*.661f);
    }
  }
  f.box(origin+Y*3.98f,{4.245f,.16,.36},stone);
  f.box(origin+Y*3.76f,{4.245f,.079,.396},dark);
  for(int a=0;a<3;a++){
   V p=origin+X*((a-1)*2.725f)+Y*1.73f+Z*.103f;
   f.box(p,{1.26,1.65,.131},dark);
   f.box(p+Z*.144f,{1.129,1.39,.03},col(p,V(.004,.022,.023)*rand(.54,1.33)));
   f.box(p+Z*.172f-Y*.79f,{1.146,.039,.064},stone);
   f.box(p+Z*.198f+Y*.92f,{1.145,.034,.058},stone);
   f.box(p+Z*.197f,{.031,1.48,.049},dark);
   for(int i=0;i<9;i++){
    V k=p+Z*.186f+X*((i-4)*.24f)-Y*.56f;
    f.box(k,{.067,rand(.126,.311),.032},col(k,V(.193,.092,.032)*rand(.19f,1.43f)));
   }
  }
  V cloth=(j%3==0?V(.419,.022,.009):j%3==1?V(.009,.136,.123):V(.013,.077,.041));
  if(j%3!=0)for(int i=0;i<19;i++){
    V p=origin+X*((i-9)*.431f)+Y*3.293f+Z*.927f;
    V b=i%2?cloth:V(.648,.618,.493);
    f.face(p,X*.216f,V(0,-.379f,.816f),col(p,b*.74f));
    f.face(p+Z*.816f-Y*.556f,X*.216f,Y*.179f,col(p,b*.476f));
    f.ball(p+Z*.816f-Y*.669f,X*.215f,Y*.152f,Z*.007f,[&](V,V){return col(p,b*.461f);},10,6);
  }
  for(int i=0;i<min(5,floors-1);i++){
   bool balcony=(j%3!=1);
   V base=origin+Y*(5.611f+i*3.36f);
   for(int a=0;a<4;a++){
    V p=base+X*((a-1.5f)*1.978f)+Z*.08f;
    f.box(p,{.661,1.127,.084},dark);
    V glass=col(p,(rand()>.77f?V(.406,.321,.15):V(.046,.088,.106))*rand(.45f,1.43f));
    f.face(p+Z*.095f,X*.567f,Y*1.024f,glass);
    f.box(p+Z*.123f,{.027,1.081,.027},dark);
    f.box(p+Z*.124f,{.631,.034,.027},dark);
    f.box(p+Z*.132f-Y*1.126f,{.731,.056,.163},stone);
    f.box(p+Z*.116f+Y*1.141f,{.741,.109,.193},stone);
    if(a==3&&rand()<.56f)f.box(p+Z*.432f-Y*.782f,{.482,.276,.269},stone*.718f);
   }
   if(balcony){
    V p=base+Z*.731f-Y*1.11f;
    f.box(p,{2.173,.065,.673},dark);
    for(float y:{.107f,.927f})f.line(p+Z*.686f+Y*y-X*2.131f,p+Z*.686f+Y*y+X*2.131f,.031,dark);
    for(int k=-12;k<=12;k++)f.line(p+X*(k*.179f)+Z*.677f,p+X*(k*.179f)+Z*.677f+Y*.947f,.016,dark);
    V stairs=p+Z*.697f;
    for(float y:{0.f,.8f})f.line(stairs+X*1.87f+Y*y,stairs-X*1.87f+Y*(y+3.36f),.069,dark);
    for(int k=0;k<13;k++){
      V pos=stairs+X*1.87f+V(-3.74,3.36,0)*(k/13.f);
      f.line(pos,pos+Y*.823f,.021,dark);
    }
   }
  }
 }
 for(int i=-9;i<5;i++){
   V p(i*8.62f+3.12f,.174f,-5.836f);
   if(!seen(p,2))continue;
   V wall=col(p,V(.012,.052,.048));
   V bronze=col(p,V(.095,.061,.028));
   if(i%3==0){
    for(int j=0;j<3;j++){
     V a=p+X*((j-1)*.687f)-Z*.84f;
     f.box(a+Y*.44f,{.271,.44,.203},wall);
     f.box(a+Y*.874f,{.29,.071,.221},bronze);
     f.box(a+Y*1.07f,{.267,.127,.209},wall);
     f.box(a+Y*1.103f+Z*.215f,{.189,.024,.023},bronze*.34f);
    }
   }else{
    f.line(p,p+Y*4.422f,.071,wall);
    f.line(p+Y*3.88f,p+Y*3.88f+X*.926f,.051,wall);
    f.box(p+Y*3.573f+X*.872f,{.162,.494,.18},wall);
    for(int j=0;j<3;j++)
     f.ball(p+Y*(3.27f+j*.289f)+Z*.19f+X*.872f,X*.091f,Y*.099f,Z*.043f,[&](V,V){return j!=2?bronze:V(2.11,.121,.041);},10,6);
    f.box(p+Y*2.788f,{.423,.237,.072},col(p,V(.01,.106,.083)));
   }
 }
 for(int i=-33;i<=12;i++){
   V p(i*3.79f,.072f,-6.17f);
   if(!seen(p,5))continue;
   f.box(p,{1.89,.075,2.12},col(p,V(.161,.147,.122)*(.8f+.364f*h2(i,37))));
   f.box(p+Z*2.08f,{1.887,.086,.104},col(p,{.245,.216,.174}));
   if(i%4==1){
    V c=col(p,V(.018,.038,.041));V o=p+Z*1.524f;
    f.box(o+Y*.231f,{.153,.231,.153},c);
    f.line(o+Y*.39f,o+Y*6.54f,.082,c);
    f.line(o+Y*6.48f,o+Y*6.89f+Z*2.27f,.071,c);
    f.box(o+Y*6.83f+Z*2.28f,{.181,.09,.419},c);
   }
   if(i%4==0){
    V base=p+Z*1.81f+X*1.02f;
    V red=col(base,V(.424,.032,.011));
    f.tube(base,base+Y*.777f,.131,.121,[&](V,V n,float){return red*(.61f+.46f*n.z);});
    f.ball(base+Y*.786f,X*.151f,Y*.132f,Z*.151f,[&](V,V n){return red*(.63f+.37f*n.y);},12,9);
    f.box(base+Y*.568f,{.207,.082,.103},red*.714f);
   }
 }
 for(int i=-15;i<=3;i++){
  if(i>-3||i%3!=0)continue;
  V p(i*7.1f+1.723f,.069f,-2.94f);
  if(!seen(p,4)||i==0||i==1||i%3==1)continue;
  V c=col(p,i%2?V(.246,.219,.161):V(.038,.084,.097));
  V a=col(p,V(.014,.023,.027));
  f.box(p+Y*.49f,{2.34,.291,.821},c);
  f.box(p+Y*1.04f,{1.341,.286,.699},a*1.51f);
  f.box(p+Y*1.38f,{1.381,.061,.711},c);
  f.box(p+Y*.43f,{2.413,.041,.85},a);
  for(float k:{-1.f,1.f}){
    f.box(p+Y*1.08f+X*(k*.582f),{.051,.279,.763},c);
    f.ball(p+Y*.266f+X*(k*1.559f)+Z*.819f,X*.329f,Y*.339f,Z*.131f,[&](V,V){return a;},15,10);
  }
 }
}
struct Particle{
 V p,vel,axis,half,color;
 float birth,omega,r,phi=0;
 int kind;
 float settle=0;
 V R(V v)const{
  auto r=[&](V x){return x.rx(axis.x*phi).ry(axis.y*phi).rz(axis.z*phi);};
  V u=r(v);
  if(settle>0){
   V n=r(half.x<half.y&&half.x<half.z?X:half.y<half.z?Y:Z);
   if(n.y<0)n=-n;
   V k=norm(cross(n,Y));
   float theta=acosf(sat(n.y))*s(settle);
   u=u*cosf(theta)+cross(k,u)*sinf(theta)+k*(dot(k,u)*(1-cosf(theta)));
  }
  return u;
 }
};
struct Market{
 vector<Particle> source,active;
 int frame=-1;
 Market(){
  RNG rng{47431};
  for(int row=0;row<3;row++)for(int col=0;col<3;col++){
   int count=(row==0&&col==0)?3:row==2?1:2;
   for(int i=0;i<count;i++){
    V center(.084f+row*.548f,.153f+.301f*i,.103f+col*.643f);
    auto add=[&](int kind,V p,V half,V color){
     if(kind==0&&(col==0&&row>0)&&p.z<.13f)return;
     V dir=norm(V(rng(-1,1),rng(-1,1),rng(-1,1)));
     float kick=sat((p.y+.24f)/1.14f);
     V vel(rng(2.7,10.4f),rng(2.3,8.4)*(.45f+.57f*kick),rng(-3.5,4.37f));
     if(p.z>1.18f)vel.z=rng(.71f,3.16f);
     if(kind!=0){
       vel*=rng(.457f,.843f);vel.z*=1.426f;vel.y*=.783f;
     }
     if(kind==0){
       vel.x*=1.11f;vel.y*=1.028f;vel.z*=1.51f;
       if(p.z>.94f&&dir.x>0)vel.z+=.62f;
     }
     if(p.y<.41f&&kind!=0)vel.y*=.36f;
     // The bumper drives the top rails forwards while the outer crate walls
     // peel out sideways. Leave a band of daylight beneath the front wheel.
     if(kind&&p.z>=.43f){
       if(p.y<.31f){
         vel.y*=.34f;
         if(p.z>1.018f){vel.x*=.59f;vel.z+=1.82f;}
         else vel.x+=2.1855f;
       }else if(p.z>1.14f&&dir.z<-.021f){
         vel.x*=.29f;
         vel.z+=1.43f;
         vel.y+=1.71f;
       }else{
         vel.x+=6.7425f;
         vel.y+=3.24f;
         vel.z*=.46f;
       }
     }else if(!kind&&p.z>.42f&&vel.z<4.59f){
       if(p.z>1.092f&&dir.x<-.21f){
         vel.x*=.39f;
         vel.z+=1.44f;
         vel.y+=.6232f;
       }else{
         vel.y+=1.8012f;
         vel.x+=1.39f;
       }
     }
     float birth=(center.x-.257f+8.36f-2.684f)/14.66f+max(0.f,center.z-.94f)*.044f;
     addOne({p,vel,dir,half,color,birth,rng(-10.5,13.3),kind==0?half.x:.043f,0,kind});
    };
    for(float k:{1.f,-1.f}){
     for(int b=-1;b<=1;b++){
      V c=V(.458,.237,.086)*rng(.69,1.143);
      add(1,center+V(k*.254f,b*.096f,0),{.018,.038,.311},c);
      add(1,center+V(0,b*.096f,k*.305f),{.243,.038,.017},c*.816f);
     }
     for(float d:{1.f,-1.f})add(1,center+V(k*.226f,0,d*.274f),{.024,.146,.024},V(.315,.167,.073));
    }
    add(1,center-Y*.137f,{.247,.014,.299},V(.267,.139,.061));
    if(i==count-1){
      for(int j=0;j<6;j++)for(int a=0;a<5;a++){
       float r=rng(.043,.055f);
       V p=center+V(.092f*(a-2),.125f+rng(-.013,.023),.095f*(j-2.5f));
       add(0,p,{r,r*1.03f,r},V(.931,rng(.106,.292),.006)*rng(.79,1));
      }
      for(int j=0;j<4;j++){
       V p=center+V(rng(-.173,.173),.207f,rng(-.237,.211));
       add(0,p,{.051,.052,.054},V(.847,rng(.154,.35),.006));
      }
    }
   }
  }
  active=source;
 }
 void addOne(Particle p){source.push_back(p);}
 void solve(int n){
  if(n<frame){frame=-1;active=source;}
  while(frame<n){
   ++frame;
   for(int i=0;i<4;i++){
    float t=(frame+(i-3)*.25f)/143.f,dt=1.776f/(143.f*4);
    Pose cab(t);
    for(Particle& q:active){
     if(t<q.birth)continue;
     q.vel.y-=9.81f*dt;q.p+=q.vel*dt;q.phi+=dt*q.omega;
     float floor=q.r;
     if(q.kind){
       if(q.settle>0)q.settle=sat(q.settle+dt*6.34f);
       floor=abs(q.R(X*q.half.x).y)+abs(q.R(Y*q.half.y).y)+abs(q.R(Z*q.half.z).y);
     }
     if(q.p.y<floor){
      if(q.kind&&q.settle==0)q.settle=.006f;
      q.p.y=floor;q.vel.y=fabsf(q.vel.y)*(q.kind?.305f:.525f);
      q.vel.x*=.907f;q.vel.z*=.907f;q.omega*=.82f;
     }
     V p=cab.local(q.p);
     if(abs(p.x)<2.61f+q.r&&abs(p.z)<1.01f+q.r){
      float h=1.061f+.024f*cosf(p.x)+.611f*min(S(1.04,.44,p.x),S(-1.76,-1.22,p.x));
      if(p.y<h+q.r&&p.y>.188f){
        if(p.x>2.252f&&p.y<.914f){
          if(q.kind&&p.y<.427f){
            p.y=.12f;
            q.vel.y=min(.117f,q.vel.y);
            q.p=cab.T(p);
            continue;
          }
          p.x=2.625f+q.r;
          q.vel.x=max(q.vel.x,9.66f+3.146f*abs(q.axis.y));
          q.vel.z+=sign(p.z)*(1.459f+1.827f*fabsf(q.axis.z));
          q.vel.y=max(q.vel.y,2.18f+1.71f*fabsf(q.axis.x));
        }else if(h+q.r-p.y<.24f){
          p.y=h+q.r;
          q.vel.y=max(q.vel.y,abs(q.vel.y)*.651f+1.37f);
          q.vel.x+=.22f*(8.27f-q.vel.x);
        }else{
          p.z=sign(p.z)*(1.016f+q.r);
          q.vel.z=sign(p.z)*max(1.42f,abs(q.vel.z));
        }
        q.p=cab.T(p);
      }
     }
    }
   }
  }
 }
 void render(Frame& f,int n){
  solve(n);
  for(Particle& q:active){
   V p=q.p;if(p.y<-.4f)continue;
   V a=f.project(p);if(a.z<.202f||a.x<-.3f*f.w||a.x>1.3f*f.w||a.y<-.3f*f.h||a.y>1.3f*f.h)continue;
   auto rot=[&](V v){return q.R(v);};
   V A=rot(X*q.half.x),B=rot(Y*q.half.y),C=rot(Z*q.half.z);
   if(q.kind==0){
     int res=clamp(int(9+f.focal*.037f/a.z),10,26);
     f.ball(p,A,B,C,[&](V point,V n){return surface(q.color,n,point,f.eye,.088f)*(.89f+.11f*sat(n.y));},res,max(6,res*2/3));
     if(a.z<9){
      if(q.axis.y>.064f){
        V into=p+B;
        V leaf=rot(V(.037,.023,.014));
        f.ball(into+leaf,leaf,rot(V(.004,.002,-.018)),rot(V(.001,.002,.002)),[&](V dot,V n){return surface(V(.138,.274,.024),n,dot,f.eye);},10,6);
      }
      f.ball(p+B,rot(X*.013f),rot(Y*.005f),rot(Z*.009f),[&](V point,V n){return surface(V(.112,.194,.031),n,point,f.eye);},9,5);
     }
   }else{
     for(float k:{-1.f,1.f}){
      f.face(p+A*k,B,C,surface(q.color,norm(A)*k,p,f.eye));
      f.face(p+B*k,C,A,surface(q.color,norm(B)*k,p,f.eye));
      f.face(p+C*k,A,B,surface(q.color,norm(C)*k,p,f.eye));
     }
   }
  }
 }
};
V road(V eye,V dir,float depth,V car){
 V p=eye+dir*depth;
 float x=p.x,z=p.z;
 float fade=1-expf(-.016f*depth);
 float pit=n2(x*.84f,z*.78f),g=n2(x*71,z*72.4f);
 float wet=S(.501f,.748f,pit);
 float stripe=S(.076,.056,abs(z+1.51f))*S(.34,.36,fr(x*.152f));
 float crosswalk=S(1.482,1.418,fabsf(x+15.86f))*S(.37,.31,abs(fr(z*.93f)-.5f));
 V asphalt=mix(V(.063,.067,.069),V(.772,.63,.337),max(stripe,crosswalk))*(.47f+.496f*g+.39f*pit);
 V env=mix(V(.105,.123,.136),V(.42,.36,.29),S(.05,.16,-dir.y));
 float edge=f5(1-sat(-norm(dir).y));
 asphalt+=env*(wet*.56f*edge);
 float grit=n2(x*19.1f,z*13.6f);
 float repair=S(.048,.011,abs(fr(.473f*x+pit*.31f+grit*.02f)-.5f));
 asphalt*=.72f+.38f*grit-.419f*repair;
 float stop=S(.141,.112,abs(x+4.41f));
 asphalt=mix(asphalt,V(.334,.327,.288)*(.66f+.42f*g),stop*.84f);
 float spec=powf(sat(dot(norm(refl(dir,Y)),sun)),61);
 asphalt+=lamp*(.769f*spec*wet);
 float ao=bump((x-car.x)*.4f)*bump((z-car.z)*1.01f);
 asphalt*=1-.837f*ao*(1-car.y*.914f);
 for(float k:{-1.f,1.f})for(float a:{-1.f,1.f}){
   float d1=(x-car.x-k*1.582f),d2=(z-car.z-a*.861f);
   asphalt*=1-.911f*bump(d1/.423f)*bump(d2/.234f)*bump(car.y/.318f);
 }
 return mix(asphalt,haze,fade);
}
void draw(int w,int h,int frame){
 float t=frame/143.f,x=carX(t);
 float kick=bump((t-.475f)*19)*.019f*sinf(127*t)+bump((t-.783f)*21)*.025f*sinf(147*t);
 V eye(5.548f+1.59f*t,.581f+.522f*t+kick,5.066f+.961f*t);
 V at(x+1.19f-.714f*t,1.041f+.391f*bump((t-.587f)*6.21f),.21f);
 float focal=1.116f-.294f*S(.412,.805,t);
 Frame f(w*2,h*2),city(w*2,h*2);
 f.aim(eye,at,focal,Y,.037f+.014f*sinf(5*t)+kick);
 city.aim(eye,at,focal,Y,.037f+.014f*sinf(5*t)+kick);
 street(city);
 Cab cab(f,t);cab.coach();
 static Market m;
 m.render(f,frame);
 Frame sunMap(1248,920);V center=cab.pos*.746f;sunMap.aim(center+sun*54,center,3.412f);
 Cab shadow(sunMap,t);shadow.coach();
 m.render(sunMap,frame);
 Buffer b(w,h),zmap(w,h);
 for(int v=0;v<h;v++)for(int u=0;u<w;u++){
   V c{};
   float nearest=1e6f;int moving=0;
   for(int j=0;j<2;j++)for(int k=0;k<2;k++){
    int i=(v*2+j)*f.w+u*2+k;
    V dir=f.ray(u*2+k+.5f,v*2+j+.5f);
    float z=f.depth[i];V col=f.c[i];
    if(z>city.depth[i]){z=city.depth[i];col=city.c[i];}
    else if(z<500)moving++;
    if(city.depth[i]<500&&z==city.depth[i]){
      V p=eye+dir*z;
      float shade=S(.14,.69,.33f+.28f*sinf(.71f*p.x+p.y*.94f)+.29f*n2(p.x*.25f+1,p.y*.63f));
      col*=mix(V(.331,.427,.474),V(.926,.857,.696),shade);
      col+=haze*(.008f+.045f*S(5,43,z));
    }
    if(dir.y<-.0001f&&-eye.y/dir.y<z){
     z=-eye.y/dir.y;
     col=road(eye,dir,z,cab.pos);
    }else if(z>500)col=mix(haze,sky,S(.013,.48,dir.y));
    V point=eye+dir*z;
    if(z<18){
     V q=sunMap.project(point);
     if(q.x>=2&&q.x<sunMap.w-2&&q.y>=2&&q.y<sunMap.h-2){
       float shadow=0;
       for(int j=-1;j<=1;j++)for(int k=-1;k<=1;k++){
        float d=sunMap.depth[(int(q.y)+j)*sunMap.w+int(q.x)+k];
        shadow+=S(.017f,.082f,q.z-d)/9;
       }
       col*=mix(V(1),V(.243,.354,.493),shadow);
     }
    }
    nearest=min(nearest,z);
    c+=col;
   }
   b(u,v)=c*.25f;
   zmap(u,v)=V(nearest,moving*.25f,0);
 }
 if(!control){
  Buffer print(w,h);
  float focus=len(at-eye);
  float pulse=S(.363f,.596f,t);
  float blur=1.f/focus;
  float shutter=2.967f+5.83f*S(.391f,.718f,t);
  for(int v=0;v<h;v++)for(int u=0;u<w;u++){
   V d=f.ray(2*u+1,2*v+1);
   float z=zmap(u,v).x;
   float radius=min(8.f,53.f*abs(1/z-blur))*w/1024;
   if(z<focus-1.4f)radius=min(radius,.0083f*w);
   float m=zmap(u,v).y;
   float shift=(1-m)*shutter*w/1024;
   V color=b(u,v);
   if(radius>.361f||shift>.41f){
    V sum=color;float count=1;
    for(int i=0;i<16;i++){
      float a=i*2.39996323f;
      float r=radius*sqrtf((i+.51f)/16);
      float x=u+r*cosf(a)+(fr(.61803f*i)-.5f)*shift;
      float y=v+r*sinf(a);
      float depth=zmap.get(int(x),int(y)).x;
      float weight=depth<z-.526f?.211f:1.f;
      if(m>.243f&&depth>z+.569f)weight*=.103f;
      sum+=b.sample(x,y)*weight;count+=weight;
    }
    color=sum/count;
   }
   if(pulse>0.f){
    V centre=V((t-.36f)*4.33f,.32f,1.03f);
    V scale(1.04f/(1+pulse),2.21f/(.39f+pulse),.621f);
    V offset=(eye-centre)*scale,dir=d*scale;
    float closest=-dot(offset,dir)/dot(dir,dir);
    float depth=min(z,closest);
    V p=eye+d*depth;
    V q=(p-centre)*scale;
    float haze=expf(-dot(q,q))*pulse*S(.986f,.51f,t);
    if(haze>.001f){
     float air=.63f*noise3(p*2.22f+V(-3.76f*t,0,-1.72f*t))+.37f*noise3(p*6.27f+V(0,7.95f*t,0));
     color=mix(color,V(.653,.436,.218),sat(haze*(air+.03f)*.98f));
    }
   }
   float angle=sat(dot(norm(d),norm(V(-1,.076,-.31))));
   color+=lamp*(.016f*sq(angle)+.075f*powf(angle,22));
   print(u,v)=color;
  }
  b=std::move(print);
  b.glow(.145f,.015f*w,.461f,V(1,.619,.323));
  b.glow(.077f,.087f*w,.152f,V(1,.681,.442));
 }
 Grade grade;grade.exposure=.886f;grade.satn=1.108f;grade.grain=.012f;grade.fall=.399f;
 grade.gain=V(1.067,.983,.938);grade.shadows=V(.01,.025,.031);
 grade.print(b,frame);
}
}
