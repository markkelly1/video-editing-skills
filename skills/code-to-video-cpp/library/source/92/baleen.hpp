#pragma once
namespace baleen {
enum {Skin=1,Crease,Mouth,Comb,Fibre,Eye,Swell,Whitecap,Foam,Spray,Bird};
struct Lunge {
 float t,rise,drain,close,pulse;
 float front;
 Lunge(float t):t(t){
  rise=ss(-.054f,.386f,t);
  close=ss(.418f,.962f,t);
  drain=ss(.14f,.372f,t)-ss(.69f,.939f,t);
  pulse=(.71f+.29f*sin(close*PI))*drain;
  front=.19f+.21f*sin(t*2.24f);
 }
 float lower(float u)const{
  float k=sin(PI*u);
  return -.736f+1.31f*rise-1.33f*ss(.74f,1.17f,t)+.121f*cos(PI*u)+.061f*k+.72f*close*pow(1-u,.64f);
 }
 float upper(float u)const{
  float k=sin(PI*u);
  float gape=(1.366f+.543f*k)*(1-.981f*close)*ss(.056f,.296f,t);
  return lower(u)+.061f+gape*pow(max(0.f,1-u),.521f);
 }
 float side(float u)const{return 1.21f*sqrt(sat(1-sq(1-u)*.993f))+.058f*sin(7*u);}
 float jaw(float u)const{return -4.13f+6.18f*u;}
 V gill(float u,float v)const{
  float y=mix(upper(u),lower(u),v);
  return V(jaw(u)+.114f*v*v,y,side(u)-.124f+.13f*v-.082f*sin(PI*v));
 }
};
V oceanSky(V d){
 float u=d.x/(.31f+abs(d.z));
 float sunset=gauss((u+.35f)/.48f)*gauss((d.y-.126f)/.42f);
 float cloud=fbm(u*4.4f,d.y*27.3f,4);
 float light=sat(.32f+.35f*cloud);
 V c=mix(V(.063f,.119f,.201f),V(.716f,.626f,.521f),ss(.43f,-.13f,d.y));
 c*=.76f+.31f*light;
 c+=V(1.83f,.77f,.283f)*sunset*(.68f+.44f*light);
 float land=.025f+.03f*fbm(u*4+12,0,5);
 return mix(c,V(.093f,.154f,.179f)*(.831f+.18f*cloud),ss(land+.01f,land,d.y));
}
void whale(Stage &S,const Lunge &L){
 V blue=col(0x18222d);
 // Broad arched upper rostrum, merging with the forehead behind the corner of the jaw.
 S.mesh(202,92,[&](float u,float v){
  float j=u*1.68f,k=min(j,.9999f);
  float x=L.jaw(j),edge=L.upper(k),width=L.side(k);
  float full=.624f+.641f*ss(.47f,1,j);
  float theta=v*(PI+1.24f)-1.24f;
  if(theta<0)theta*=ss(.912f,1.052f,j);
  float shape=ss(0,.112f,j);
  float z=(width+.31f*ss(.84f,1.23f,j))*cos(theta);
  float y=edge+full*sin(theta)*(.23f+.77f*shape)-.147f*max(0.f,j-1);
  if(j<.08f)x-=.071f*sin(theta)*(1-j/.08f);
  V p(x,y,z);
  float grain=fbm3(p*V(4.4f,6.14f,6.3f),3);
  p.y+=.033f*grain;
  return Point{p,blue,V(j,v,grain),Skin};
 });
 S.oval(V(-3.966f,L.upper(0)+.088f,.016f),V(.235f,.154f,.242f),blue,Skin,{},28);

 S.mesh(149,67,[&](float u,float v){
  float j=u*1.25f,k=min(.9999f,j);
  float a=v*PI;
  float z=L.side(k)+.146f+.088f*ss(.73f,.15f,k);
  float x=L.jaw(j)-.111f*cos(k*3);
  float y=L.lower(k)+.05f-.72f*sin(a)-.72f*sin(a*.5f);
  float wav=cos(v*87+k*2);
  V p(x,y,z*cos(a)+.024f*wav);
  return Point{p,mix(col(0x1e2631),col(0x889899),ss(.087f,.29f,v)),V(j,v,wav),Crease};
 });
 S.oval(V(-4.04f,L.lower(0)-.16f,.053f),V(.305f,.219f,.371f),blue,Crease,{},28);
 S.mesh(127,19,[&](float u,float v){
  return Point{L.gill(u,v)-Z*.198f,col(0x441924),0,Mouth};
 });
 S.pipe(126,13,[&](float u){
  return Point{V(L.jaw(u),L.upper(u),L.side(u)),col(0x412d30),.084f*(.45f+.55f*ss(0,.13f,u)),Skin};
 });
 S.pipe(126,13,[&](float u){
  return Point{V(L.jaw(u)-.111f*cos(3*u),L.lower(u),L.side(u)+.152f+.088f*ss(.73f,.15f,u)),col(0x34242b),.087f,Crease};
 });
 V eye(2.383f,L.upper(1)+.247f,1.374f);
 S.oval(eye,V(.36f,.183f,.089f),blue,Skin,{},24);
 S.oval(eye+Z*.07f,V(.173f,.104f,.071f),col(0x1d1416),Eye,{},27);
 for(int edge:{-1,1})S.pipe(19,7,[&](float u){
  V p=eye+V(.219f*cos(PI*u),edge*.104f*sin(PI*u),.108f);
  return Point{p,col(0x373338),.028f,Skin};
 });
 RNG G{51731};
 for(int i=0;i<245;++i){
  float j=G.span(.02f,.93f),v=G.span(.046f,.314f);
  float theta=v*PI;
  float y=L.upper(j)+(.624f+.641f*ss(.47f,1,j))*sin(theta)*(.23f+.77f*ss(0,.112f,j));
  V p(L.jaw(j),y,L.side(j)*cos(theta));
  float r=.009f+.068f*pow(G.r(),5.f);
  S.oval(p,V(r*1.2f,r*.73f,r*.92f),mix(blue,col(0x897e6a),G.r()*.71f),Skin,{},7);
 }
}
void plates(Stage &S,const Lunge &L){
 RNG G{917};
 const int M=144;
 for(int i=0;i<M;++i){
  float a=(i+.54f)/M;
  float len=G.span(.712f,.914f);
  float w=G.span(.47f,.84f);
  float shade=G.span(.69f,1.1f);
  S.mesh(6,15,[&](float u,float v){
   float j=a+((u-.5f)*w-.32f*v*v+.13f*sin(PI*v))/M;
   float q=v*len;
   V p=L.gill(j,q);
   p.z+=.081f*sin(PI*u)*(1-.762f*v)+.021f*cos(v*PI*3+i);
   V c=mix(col(0xf1d492),col(0xb87537),ss(.58f,1.f,v))*shade;
   return Point{p,c,V(u,v,shade),Comb};
  });
  for(int n=0;n<5;++n){
   float u=a+(G.s()*.34f-.32f)/M;
   float x=G.s(),z=G.s();
   S.pipe(8,4,[&](float f){
    V p=L.gill(u,len-.026f+.18f*f);
    p+=V(.036f*x*f,0,.027f*z+.053f*f*f);
    return Point{p,col(0xe2c189),.005f*(1-.84f*f),Fibre};
   });
  }
 }
}
float ocean(float x,float z,float t){
 float a=sin(3*x+z*1.17f+t*11),b=sin(4.6f*z+t*9-.93f*x);
 return .049f*a+.074f*b+.046f*fbm(x*3.8f+t*2,z*5+t*6,4)+.043f*noise(x*6,z*7-3*t)+.026f*noise(x*12,z*17-6*t);
}
void swell(Stage &S,const Lunge &L){
 S.mesh(381,202,[&](float u,float v){
  float x=(u-.5f)*26,z=6.2f-29*pow(v,1.79f);
  float wake=gauss((z-1.85f)/.74f)*(1-ss(3.f,5.1f,abs(x+.84f)));
  float rough=fbm(x*5,z*12+19*L.t,3);
  float y=ocean(x,z,L.t)+wake*(.136f+.089f*rough)*L.drain;
  return Point{V(x,y,z),V(wake,rough,0),V(x,z,0),Swell};
 });
}
void waterfall(Stage &S,Lunge &L){
 if(L.drain<.006f)return;
 RNG R{6312};
 int count=144;
 if(control)S.mesh(172,42,[&](float u,float v){
    V a=L.gill(u,.27f);
    float age=ss(.11f,.34f,L.t);
    float height=min(a.y,2.67f*age);
    V p=a+V(0,-height*v*v,.21f+.83f*L.pulse*v);
    return Point{p,V(.41f,.52f,.58f),V(v,0,0),Whitecap};
  });
 for(int i=0;i<count;++i){
  float a=(i+1.f)/count;
  float wave=R.span(.14f,.67f);
  float q=.48f+.34f*noise(i*.126f,L.t*6)+.19f*sin(8*L.t+i*5);
  float pulse=L.pulse*(.36f+q);
  float lag=.049f*R.s()+.021f;
  float flux=ss(.123f+lag,.321f+lag,L.t)*ss(.923f+lag,.629f+lag,L.t);
  float angle=.149f*R.s();
  float h0=.367f+.169f*R.s();
  V a0=L.gill(a,h0);
  float w0=R.span(.017f,.041f);
  if(!control&&flux>.006f){
    S.mesh(4,32,[&](float u,float v){
     float k=.22f*v+.78f*v*v;
     float jet=ss(0,.24f,v);
     float drop=min(a0.y+.18f,(.56f+2.51f*flux))*k;
     float grain=noise(i+u*(1.48f+v),v*7.6f-32*L.t);
     float width=w0*flux*(.53f+1.93f*v)*(1+.79f*grain);
     V p=a0+V(angle*v+(u-.5f)*width+.037f*grain*k,-drop,
       -.026f+.54f*v+.68f*pulse*v+.071f*sin(PI*v)+.101f*grain*k);
     return Point{p,V(q,grain,u),V(v,flux,jet),Whitecap};
    });
  }
  for(int j=0;j<38;++j){
   float cycle=frac(L.t*R.span(6,11)+R.r());
   float r=R.span(.002f,.015f)*flux;
   float dx=R.s(),dy=R.r(),dz=R.s();
   float volume=control?.673f:pulse;
   V p(a0.x+dx*.34f*cycle,.03f+volume*.123f+cycle*(1-cycle)*2.43f*dy,a0.z+.64f+volume*.41f+dz*.58f*cycle);
   if(j%4==0&& !control){
     p=V(a0.x+dx*.086f*cycle,a0.y*(1-cycle*cycle),a0.z+.19f+cycle*(.58f+volume*.64f));
     r*=.53f;
   }
   if(r>.002f)S.oval(p,V(r,r*1.45f,r),V(.48f,.71f,.79f),Spray,{},5);
  }
 }
}
void take(int w,int h,int frame){
 float t=frame/143.f;
 Lunge L(t);
 float f=ss(.01f,.794f,t);
 Stage S(w,h);
 S.aim(V(-3.03f+4.31f*f,.722f+.129f*cos(11*t),6.44f+.74f*f),
       V(-1.58f+1.27f*f,.81f+.441f*L.rise-.33f*L.close,0),7.19f+4.06f*f,V(.023f*sin(t*8),1,0));
 S.light(V(-.587f,.71f,.49f),V(-.46f,.924f,0),11.4f,1200);
 swell(S,L);whale(S,L);plates(S,L);
 S.cast=false;
 waterfall(S,L);
 S.resolve([&](int k,V p,V N,V E,Film a){
  float facing=dot(N,E),rim=sq(1-facing);
  float d=sat(dot(S.sun,N)),vis=S.shade(p,.023f,1.2f);
  V H=unit(E+S.sun),r=reflect(-E,N);
  float glint=pow(sat(dot(H,N)),49.f);
  if(a.tag==Eye)return a.c+V(.046f,.077f,.11f)*sat(r.y)+V(1.68f,1.22f,.78f)*gauss(length(r-unit(V(-.61f,.8f,.42f)))/.196f);
  if(a.tag==Mouth)return a.c*.41f;
  if(a.tag==Comb||a.tag==Fibre){
   float streak=noise(p.x*213,p.y*6);
   return a.c*(V(.42f,.439f,.451f)+V(1.22f,.83f,.44f)*vis*d)*(.71f+.21f*streak+.16f*sat(a.s.y));
  }
  if(a.tag==Swell){
   float texture=fbm(p.x*23,p.z*41-L.t*9,3);
   float fre=.093f+.79f*pow(1-facing,3.4f);
   V water=V(.009f,.057f,.093f)*(.48f+.7f*abs(N.y))*vis;
   float shine=gauss(length(r-unit(V(-.58f,.226f,-.81f)))/.31f);
   V c=mix(water,oceanSky(r)*(.51f+.29f*vis),fre*.77f)+V(1.32f,.81f,.28f)*shine;
   float foam=sat(ss(-.21f,.97f,a.c.y+.36f*texture)*a.c.x*L.drain+ss(.083f,.24f,p.y+.048f*texture)*.59f);
   c*=.77f+.22f*texture;
   return mix(c,V(.67f,.857f,.91f)*(.76f+.31f*a.c.y),foam);
  }
  if(a.tag==Spray)return a.c*(.65f+.53f*sat(N.y))+V(.56f)*glint;
  if(a.tag==Whitecap){
   float streak=fbm(p.x*56,p.y*3+L.t*28,3);
   float bright=sat(.27f+.28f*streak+.27f*rim+.31f*a.c.y+.23f*a.s.x);
   return mix(V(.027f,.073f,.082f),V(.807f,.939f,1),bright)+V(.48f,.36f,.22f)*glint;
  }
  float ao=1-.63f*S.occlusion(k,N,.42f);
  float texture=fbm3(p*V(14,16,8),3);
  V sky=oceanSky(r);
  V rough=a.c*(.87f+.35f*texture);
  V c=rough*(.43f+vis*d)*ao+sky*(.033f+.29f*rim+.091f*sat(N.y))*vis;
  c+=V(.93f,.616f,.34f)*glint*vis;
  if(p.x>2.2f&&a.tag==Skin)c=mix(c,rough*1.14f+V(.002f,.007f,.017f)*(.74f+texture),.31f*ss(.46f,.13f,p.y-L.upper(1))*ss(2.2f,2.41f,p.x));
  return c;
 },[](V d){return oceanSky(d);});
 // Aerated spray at the pour. Integrate the last fraction of a ballistic path for a soft streak.
 RNG mist{1948};
 for(int n=0;n<18640;++n){
   float u=mist.r(),a=mist.r(),r=mist.span(.0016f,.0081f);
   float v=frac(mist.r()+L.t*mist.span(4.21f,8.77f));
   float reach=mist.span(.48f,1.39f);
   float x=mist.s()*.55f,z=mist.s()*.69f;
   V start(L.jaw(u),.133f,L.side(u)+.968f);
   auto spit=[&](float v){return start+V(x*v,reach*v*(1-v)*2.33f,.241f*L.pulse+z*v);};
   V c=mix(V(.34f,.63f,.718f),V(.8f,.77f,.69f),u);
   S.hair(spit(v),spit(v+.018f),r,c,L.pulse*.276f*sin(v*PI)*ss(.97f,.71f,u),false,true);
 }

 S.print(6.37f,2.34f,3,.103f,.014f,.77f,1.04f).write();
}
}
