#pragma once
namespace valves {
// The five valves have fixed arc lengths. A travelling release front bends
// each freed segment while the portion upstream still cups the seeds.
enum {Rind,Lining,Seam,Bristle,Seed,Back,Chaff,Stalk,Sepal};
struct Grain {V q;F c,h,l;};
struct Coat {
 int m,n;
 vector<Grain> g;
 vector<V> sites;
 Coat(int m,int n,int cells):m(m),n(n){
  RNG r{433982};
  for(int i=0;i<cells;i++){
   F x=2*(i+.5f)/cells-1,a=i*2.3999632f;
   V s=V(x,sqrtf(1-x*x)*cosf(a),sqrtf(1-x*x)*sinf(a));
   sites.push_back(unit(s+r.dir()*.061f));
  }
  for(int i=0;i<=m;i++)for(int j=0;j<=n;j++){
   F b=(F(i)/m-.5f)*(pi-.0004f),a=twopi*F(j)/n;
   V v(sinf(b),cosf(b)*cosf(a),cosf(b)*sinf(a));
   F k=-1,h=-1,third=-1;
   for(auto p:sites){
    F d=dot(p,v);
    if(d>k){third=h;h=k;k=d;}
    else if(d>h){third=h;h=d;}
    else if(d>third)third=d;
   }
   F ridge=expf(-sq((k-h)*cells*1.062f));
   F nodule=expf(-sq((k-third)*cells*.86f));
   F pit=expf(-sq((1-k)*cells*1.15f));
   F dimple=(1-k)*cells*.22f;
   F l=expf(-sq((v.y+.946f)/.048f)-sq(v.x/.59f));
   F center=expf(-sq(v.z/.117f)-sq(v.x/.52f))*S(-.7f,-.93f,v.y);
   F A=(.065f*ridge+.054f*nodule-.062f*pit+.047f*dimple)*(1-.86f*l);
   A+=.036f*nois(v*11)+.012f*nois(v*31)+.122f*l-.15f*center;
   V q=v*(1+A);
   q.y+=.32f*(.44f-q.x*q.x);q.z*=.838f+.061f*v.x;
   q.x*=1.32f+.16f*v.y;
   g.push_back({q,.66f+.31f*ridge-.19f*pit+.26f*l-.27f*center+.081f*nois(v*17),F(i)/m,F(j)/n});
  }
  if(m>100)for(int pass=0;pass<2;pass++){
   auto prev=g;
   for(int i=1;i<m;i++)for(int j=0;j<=n;j++){
    int k=i*(n+1)+j;
    V avg=(prev[k-n-1].q+prev[k+n+1].q+prev[k+(j==0?n-1:-1)].q+prev[k+(j==n?1-n:1)].q)*.25f;
    g[k].q=mix(prev[k].q,avg,.68f);
   }
  }
 }
};
void seed(Mesh& m,V o,V a,V b,F R,int id,F turnrate){
 static Coat c1(63,114,119),c2(219,352,158);
 auto& coat=id==3?c2:c1;
 b=unit(b-a*dot(a,b));
 V h=cross(a,b);
 m.surface(coat.m,coat.n,Seed,[&](F u,F v){
  const auto&q=coat.g[int(u*coat.m+.5f)*(coat.n+1)+int(v*coat.n+.5f)];
  V p=o+(a*q.q.x+b*q.q.y+h*(q.q.z*(1+.09f*sin(3*id))))*R;
  return Pt{p,V(q.c,1,1),u,v};
 },true);
}
struct Shot{
 F t,kick,yaw;
 V dir,base,U0,V0;
 F L;
 Shot(F t):t(t){
  kick=pulse(t,.551f,.14f)-.42f*pulse(t,.734f,.081f);
  yaw=.39f+.051f*sinf(t*5)+.148f*kick-.081f*(1-S(-.039f,.193f,t));
  dir=unit(xy(yaw)+Z*.125f);
  base=V(-1.57f-.17f*kick,-.629f-.242f*kick,-.09f);
  U0=unit(cross(Z,dir));V0=cross(dir,U0);L=3.36f;
 }
 F shape(F u)const{
  F form=max(0.f,sinf(pi*u));
  return .131f*(1-u)+.047f*u+.545f*powf(form,.837f)*(.974f-.077f*sinf(t*16)*pulse(t,.169f,.14f));
 }
 V axis(F a)const{return U0*cosf(a)+V0*sinf(a);}
 void valve(Mesh &m,int i)const{
  F a=twopi*i/5+.624f+.113f*(1-S(-.033f,.238f,t));
  V d=axis(a),b=cross(dir,d);
  F T=t+.035f*rnd(791+i)-.013f*sinf(i*2);
  F extent=release(T,.132f,.624f,.055f);
  F front=.942f-.862f*extent;
  F ease=S(-.044f,.239f,T);
  F spin=8.08f+.84f*rnd(167+i);
  constexpr int M=130;
  struct Row{V p,n;F r,w;};
  array<Row,M+1> rows;
  V p=base+d*shape(0);
  for(int k=0;k<=M;k++){
   F u=F(k)/M,du=1.f/M;
   F r=shape(u);
   F g=shape(min(1.f,u+.5f*du))-shape(max(0.f,u-.5f*du));
   F angle=atan2f(g,L*du);
   F open=S(front-.061f,front+.08f,u)*ease;
   F arc=spin*max(0.f,u-front)*ease;
   F theta=mix(angle,.325f,open)+arc+.09f*open*ease;
   V n=d*cosf(theta)-dir*sinf(theta);
   rows[k]={p,n,r,open};
   p+=(dir*cosf(theta)+d*sinf(theta))*sqrtf(sq(L*du)+sq(g));
  }
  auto at=[&](F u,F s,F thick){
   const auto& row=rows[clamp(int(u*M+.5f),0,M)];
   F r=row.r,f=row.w;
   F phi=s*(pi/5-.006f);
   F groove=.011f*sinf(29*s+1.3f*sinf(13*u+3*i));
   F lip=.024f*pulse(abs(s),.95f,.078f)+.021f*pulse(s,.0f,.119f);
   F rib=(groove+lip+.008f*nois(s*6,u*19))*(.36f+.63f*min(1.f,r*2));
   F wrap=r*(cosf(phi)-1)*(1-.82f*f);
   return row.p+b*(r*sinf(phi))+mix(d,row.n,f)*(wrap+rib+thick);
  };
  for(int j:{1,-1})m.surface(M,36,j>0?Rind:Lining,[&](F u,F v){
   F s=v*2-1;
   F c=j>0?.67f:.91f;c+=.127f*pulse(abs(s),.93f,.074f);
   return Pt{at(u,s,j*.024f),V(c,0,0),u,s};
  });
  for(F s:{-1.f,1.f}){
   m.surface(M,5,Seam,[&](F u,F v){
    return Pt{at(u,s*(1+.027f*sinf(pi*v)),(v-.5f)*.048f),V(.8f,0,0),u,v};
   });
   m.pipe(M,7,Seam,[&](F u){return Pt{at(u,s*.97f,.019f),V(1.01f,0,0),.012f+.008f*sinf(pi*u)};});
  }
  RNG r{uint32_t(5138+i*993)};
  for(int k=0;k<177;k++){
   F u=r.span(.026f,.987f),s=r.b(),phase=twopi*r();
   auto q=at(u,s,.021f);auto& row=rows[int(u*M+.5f)];
   V n=unit(mix(d,row.n,row.w)+b*s*.59f);
   F H=r.span(.035f,.133f),w=r.span(.0023f,.009f);
   if(k%18==0)H*=1.6f;
   V side=unit(cross(n,b))*cosf(phase)+b*sinf(phase);
   m.pipe(4,4,Bristle,[&](F v){
    return Pt{q+H*(n*v+side*(.44f*v*v)),V(.84f,0,0),w*(1-.965f*v)};
   });
  }
 }
 void plant(Mesh &m)const{
  auto branch=[&](F u){F v=1-u;return base-dir*(3.25f*v)+Y*(.86f*v*v-.21f*sinf(5*v))+Z*(.21f*sinf(7*v));};
  m.pipe(46,23,Stalk,[&](F u){return Pt{branch(u),V(.69f,0,0),.115f+.057f*pow4(u)};});
  for(int i=0;i<5;i++){
   V a=axis(i*twopi/5+.624f+.113f*(1-S(-.033f,.238f,t))),b=cross(dir,a);
   m.surface(35,16,Sepal,[&](F u,F v){
    F s=2*v-1;
    V q=base+dir*(u*.56f-.15f)+a*(.124f+.59f*u+.07f*s*s*sinf(pi*u)+.113f*u*u*sinf(8*u+i+t));
    q+=b*(.211f*powf(sinf(u*(pi-.0005f)),.69f)*s);
    return Pt{q,V(.69f,0,0),u,s};
   });
  }
  for(int i=0;i<5;i++)valve(m,i);
 }
 void cargo(Mesh &m)const{
  RNG r{437172};
  for(int i=0;i<8;i++){
   F u=.159f+.097f*i;
   F a=i*2.56f+.142f;
   V radial=axis(a);
   F launch=.539f-.034f*i;
   F dt=max(0.f,(t-launch)/(1-launch));
   F R=(.141f+.077f*sinf(pi*u))*(1+.103f*r.b());
   Shot a0(min(t,launch));
   V start=a0.base+a0.dir*(L*u)+a0.axis(a)*(a0.shape(u)-R-.084f);
   V velocity=a0.dir*(r.span(2.8f,6.3f))+a0.axis(a)*r.span(2.8f,4.3f)+Y*.67f;
   V p=start+velocity*dt-Y*(2.38f*dt*dt);
   if(i==3){
    p=mix(start,V(.014f,.242f,6.64f),dt)+Y*(1.197f*dt*(1-dt))+X*(.78f*dt*(1-dt));
    R=.239f;
   }
   V spin=r.dir();F angle=dt*r.span(6,13);
   V x=turn(unit(dir+radial*.6f),spin,angle);
   V y=turn(radial,spin,angle);
   seed(m,p,x,y,R,i,dt);
  }
  for(int i=0;i<94;i++){
   F u=r.span(.19f,.91f),start=.517f-.32f*u+.11f*r(),dt=max(0.f,(t-start)/(1-start));
   V d=r.dir();
   V p=base+dir*(L*u)+d*shape(u)*.36f;
   p+=(d*3.51f+dir*r.span(2.74f,5.22f))*dt-Y*(2.2f*sq(dt));
   F size=r.span(.0032f,.024f)*S(0,.035f,dt)*S(1,.67f,dt);
   if(size>.0006f)m.egg(p,d*size*1.43f,size,V(.82f,0,0),Chaff,4,7);
  }
 }
 void rear(Mesh &m)const{
  RNG r{459389};
  for(int i=0;i<65;i++){
   V p(r.span(-7,7),r.span(-3.2f,-2.5f),r.span(-6.9f,-2.2f));
   F a=r.span(.55f,2.43f),L=r.span(.71f,3.85f),R=r.span(.063f,.242f),c=r.span(.38f,.78f);
   V d=xy(a),e=xy(a+pi*.5f);
   auto q=[&](F u){return p+L*u*d+e*(.46f*u*u+.043f*sin(u*8+a));};
   m.pipe(24,11,Back,[&](F u){return Pt{q(u),V(c,0,0),R*(1-.78f*u)};});
   for(int j=0;j<13;j++){
    F h=.077f+j*.066f,theta=2.4f*j+3*a;
    V b=e*cosf(theta)+Z*sinf(theta),f=cross(b,d);
    F l=r.span(.36f,.93f);
    m.surface(9,5,Back,[&](F u,F v){
     V k=q(h)+b*l*(.67f*u+.077f*sinf(9*u))+d*u*u*l+f*((2*v-1)*l*.21f*sinf(pi*u));
     return Pt{k,V(c,0,0),u,v};
    });
   }
  }
 }
};
F edgeContrast(const Film& film,int x,int y,int w,F f){
 int p=x+y*film.w;
 F z=film.z[p],value=0;
 for(int i=0;i<8;i++){
  int dx=(i%2==0)?(1-i/2%2)*w*(i<4?1:-1):w*(i==1||i==7?1:-1);
  int dy=(i%2==0)?(i/2%2)*w*(i<4?1:-1):w*(i<=3?1:-1);
  int k=clamp(x+dx,0,film.w-1)+film.w*clamp(y+dy,0,film.h-1);
  F slope=(z-film.z[k])*f;
  value+=clamp(slope,-1.f,1.f);
 }
 return value*.125f;
}
Image shoot(int w,int h,int frame){
 int aa=2,H=h*aa,Wd=w*aa;
 F t=frame/143.f;
 Shot scene(t);
 F orbit=S(.0f,.88f,t),wide=S(.105f,.619f,t),close=S(.72f,1,t);
 V eye=V(.24f-.28f*orbit,-.174f+.21f*t,1);
 V aim=V(-.042f-.27f*wide+.37f*close,-.028f-.159f*wide+.243f*close+.356f*pulse(t,.252f,.113f),.072f);
 Camera cam(Wd,H,aim,eye,2.97f+1.32f*wide-.51f*close,8.63f);
 Mesh m(219000);
 scene.rear(m);scene.plant(m);scene.cargo(m);
 Film screen(cam);screen.draw(m);
 Image img(Wd,H);
 V collector=unit(V(-.77f,.56f,.42f));
 for(int y=0;y<H;y++)for(int x=0;x<Wd;x++){
  int p=x+y*Wd;
  if(screen.idx[p]<0){img.rgb[p]=V(5,7,9);continue;}
  auto& tri=m.tris[screen.idx[p]];
  auto q=screen.frag(m,tri,x,y);
  V n=q.n;
  if(dot(cam.v,n)<0)n=-n;
  F face=sat(dot(n,cam.v)),side=dot(n,collector),u=q.u,v=q.v;
  F c=q.c.x;
  if(tri.mat==Rind||tri.mat==Sepal||tri.mat==Lining){
   F spacing=tri.mat==Lining?8.5f:10.6f;
   F s=v*spacing+.27f*sinf(17*u+5*v)+.11f*nois(u*31,v*14);
   F r=u*48+.5f*sinf(3*v+23*u)+.23f*nois(u*23+5,v*8);
   F rib=pow8(cosf(s*pi)),tile=pow8(cosf((r+.25f*cosf(s*pi))*pi));
   F vein=pow4(cosf(19*v+1.21f*sinf(11*u)));
   c*=.87f+.145f*tile+.106f*rib+.17f*vein+.083f*nois(121*u,56*v)+.08f*nois(31*u,12*v);
  }else if(tri.mat==Seed){
   F cell=nois(u*126,v*229);
   c*=.98f+.143f*cell+.069f*nois(u*45,v*107)+.074f*nois(u*221,v*371);
  }else if(tri.mat==Stalk){
   c*=.94f+.21f*pow4(sinf(44*v+1.35f*sinf(23*u)))+.15f*nois(u*146,v*36);
  }
  F value=0;
  if(control)value=(76+161*sat(side))*c;
  else{
   F ao=screen.ao(x,y,.43f,9);
   F edge=edgeContrast(screen,x,y,max(1,int(H*.0028f)),112.f);
   F lip=edgeContrast(screen,x,y,max(2,int(H*.0097f)),24.f);
   F escape=(1-.86f*ao);
   F grazing=1-face;
   value=(107+42*side+105*grazing+94*sq(grazing))*c;
   value+=(138*edge+84*lip)*(.64f+.34f*c)+31*pow4(grazing);
   value=(value+7)*escape;
  }
  if(tri.mat==Back)value*=.33f*S(-7,-1.4f,q.p.z);
  if(tri.mat==Chaff)value*=.47f;
  if(tri.mat==Bristle)value*=.84f;
  V col=mix(V(.88f,.96f,1.04f),V(1.03f,1.015f,.984f),S(19,193,value))*value;
  img.rgb[p]=col+V(3,5,6);
 }
 Image picture=img.down(aa);
 Image blur=picture;blur.blur(max(1,int(w*.0031f)),2);
 F focus=S(.717f,.923f,t);
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int p=y*w+x;
  F z=screen.z[(x+Wd*y)*aa];
  F haze=S(-1.63f,-2.31f,z);
  F f=.94f*max(haze,focus*S(3.2f,1.f,z));
  picture.rgb[p]=mix(picture.rgb[p],blur.rgb[p],f);
 }
 finish(picture,.082f,.31f,3.59f,frame);
 return picture;
}
}
