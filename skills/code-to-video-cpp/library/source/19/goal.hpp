#pragma once
#include "film.hpp"
namespace goal{
constexpr float rad=.111f,kx=2.22f,ky=.982f,hit=48,te=.0418f;
float clock(float f){float d=f-hit;return .00115f*d+(d<0?-.000036f:.0000105f)*d*d+.000025f*sq(max(0.f,d-56));}
V sphere(float t){
 float z,x,y;
 if(t<0){z=-rad+t*25.54f;y=ky+t*2.1f-4.9f*sq(t);x=kx+t*4.35f;}
 else{
  float q=max(0.f,t-te);
  z=-rad+.68f*sinf(min(te,t)*PI*.5f/te)-.85f*(1-cosf(min(q,.123f)*12.772f))-10.83f*max(q-.123f,0.f);
  x=kx+.184f*(1-expf(-t*23.6f))-.87f*q;
  float impact=.1551f;
  y=ky+min(te,t)*2.1f-26*sq(min(te,t))-q*(3.19f+17.5f*q);
  if(q>impact)y=rad+3.21f*(q-impact)-4.9f*sq(q-impact);
 }
 return {x,y,z};
}
struct Net{
 static constexpr int N=61,M=21,K=N*M;
 using Grid=array<V,K>;
 Grid p,prev;
 vector<Grid> hist;
 Net(){
  for(int y=0;y<M;y++)for(int x=0;x<N;x++){
   float u=float(x)/(N-1),v=float(y)/(M-1);
   p[x+y*N]={7.32f*(u-.5f),v*2.44f,.019f*sinf(PI*v)*sinf(u*19)};
  }
  prev=p;
 }
 void step(float f,float dt){
  V c=sphere(clock(f));
  for(int y=1;y<M-1;y++)for(int x=1;x<N-1;x++){
   int i=x+y*N;V d=p[i]-prev[i];prev[i]=p[i];p[i]+=d*.985f-Y*(9.8f*dt*dt);
  }
  auto relax=[&](int i,int j,float l,float weight){
    V v=p[j]-p[i];float d=len(v);
    if(d<l)return;
    v*=weight*(1-l/d);p[i]+=v;p[j]-=v;
  };
  auto push=[&](int i){
    V d=p[i]-c;float r=len(d);
    if(r<rad+.0032f)p[i]=c+d*((rad+.0032f)/max(r,.00001f));
  };
  auto rope=[&](int i,int j){
    V d=p[j]-p[i];float u=sat(dot(c-p[i],d)/max(1e-5f,dot(d,d)));
    V v=(p[i]+u*d)-c;float r=len(v);
    if(r<rad+.0022f){
      V w=v*((rad+.0022f-r)/max(.0001f,r)/(u*u+sq(1-u)));
      p[i]+=w*(1-u);p[j]+=w*u;
    }
  };
  for(int n=0;n<4;n++){
   for(int y=0;y<M-1;y++)for(int x=0;x<N-1;x++){
    int i=x+y*N;
    relax(i,i+1,.1245f,.37f);relax(i,i+N,.1245f,.37f);
    relax(i,i+N+1,.178f,.085f);relax(i+1,i+N,.178f,.085f);
   }
   for(int i=0;i<N;i++){p[i]=prev[i];p[i+(M-1)*N]=prev[i+(M-1)*N];}
   for(int j=0;j<M;j++){p[j*N]=prev[j*N];p[j*N+N-1]=prev[j*N+N-1];}
   if(c.z>=-.35f&&c.z<1.f&&!control)
    for(int y=2;y<14;y++)for(int x=39;x<55;x++){
     int i=x+N*y;push(i);rope(i,i+1);rope(i,i+N);
    }
  }
 }
 const Grid& at(int frame){
  while(int(hist.size())<=frame){
   float f=hist.size();
   if(f>=39)for(int i=1;i<=5;i++)step(f-1+i*.2f,clock(f-1+i*.2f)-clock(f-1+(i-1)*.2f));
   hist.push_back(p);
  }
  return hist[frame];
 }
};
const V key=norm(V(.58f,.53f,-.87f)),fill=norm(V(-.69,.45,.24));
V light(V p,V n,V eye,V color,float gloss=.13f){
 V v=norm(eye-p);float a=sat(dot(n,key)),b=sat(dot(n,fill));
 float h=sat(dot(n,norm(key+v))),e=sat(dot(n,norm(fill+v)));
 V bounce=mix(V(.123,.187,.087),V(.205,.277,.375),sat(n.y*.61f+.5f));
 V c=color*(bounce+V(1.1,1.33,1.63)*(1.73f*a)+V(1.12,.92,.74)*b*.94f);
 c+=V(.84,.95,1.17)*gloss*(8*powf(h,160)+powf(h,28)+2.6f*powf(e,213));
 c+=V(.367,.476,.58)*gloss*f5(1-sat(dot(v,n)));
 return c;
}
void leather(Frame& f,V o,float t){
 float angle=t<0?t*41.f:1.58f*(1-expf(-t*26.f))+t*6.3f;
 auto R=[&](V p){return norm(p).ry(.49f+angle*.83f).rx(-angle*.69f-.39f).rz(.31f);};
 vector<V> vs;
 for(int i:{-1,1})for(int j:{-1,1}){
   float a=float(i),b=1.618034f*j;
   vs.push_back(R({0,a,b}));vs.push_back(R({a,b,0}));vs.push_back(R({b,0,a}));
 }
 auto close=[&](int i,int j){return i!=j&&dot(vs[i],vs[j])>.43f;};
 auto tile=[&](vector<V> points,V color,bool pent){
  V mid{};for(auto p:points)mid+=p;mid=norm(mid);
  V A=norm(cross(mid,abs(mid.y)<.87f?Y:X)),B=cross(mid,A);
  auto polar=[&](V q){return atan2f(dot(q,B),dot(q,A));};
  sort(points.begin(),points.end(),[&](V a,V b){return polar(a)<polar(b);});
  for(int i=0;i<points.size();i++){
   V a=points[i],b=points[(i+1)%points.size()];
   f.mesh(18,21,[&](float u,float vv){
    float v=1.f-sq(1.f-vv);
    V pm=mix(a,b,u),d=norm(mix(mid,pm,v));
    float welt=S(.923f,1,v);
    V p=o+d*(rad-.00186f*welt-.00019f*S(.798,.85,v));
    V N=norm(d+(d-mid)*(welt*2.1f));
    V col=color;
    if(pent&&v>.764f&&v<.856f)col=V(.033,.051,.071);
    if(!pent&&v>.894f&&v<.923f)col*=.827f;
    if(v>.974f)col*=.184;
    float scale=dot(d,A)*113.f,scale2=dot(d,B)*126.f;
    float grain=n2(scale,scale2);
    N=norm(N+A*(.043f*(grain-.5f))+B*(.061f*(n2(scale+76,scale2)-.5f)));
    V g=light(p,N,f.eye,col,.314);
    g*=.949f+.096f*grain;
    g*=.95f+.07f*n2(dot(d,A)*87,dot(d,B)*87);
    return f.pt(p,g);
   });
  }
 };
 for(int i=0;i<12;i++){
  vector<V> a;
  for(int j=0;j<12;j++)if(close(i,j))a.push_back(norm(2*vs[i]+vs[j]));
  tile(a,V(.006,.011,.022),true);
  for(int j=i+1;j<12;j++)if(close(i,j))for(int k=j+1;k<12;k++)if(close(i,k)&&close(k,j)){
    vector<V> b;
    for(auto pair:array<pair<int,int>,3>{{{i,j},{j,k},{k,i}}}){
     V x=vs[pair.first],y=vs[pair.second];b.push_back(norm(2*x+y));b.push_back(norm(x+2*y));
    }
    tile(b,V(.723,.686,.59),false);
  }
 }
}
struct Keeper{
 Frame& f;float t;
 V shirt{.548,.054,.01},trim{.014,.021,.029},glove{.82,.79,.66},skin{.427,.194,.102},hair{.04,.021,.009};
 void oval(V o,V a,V b,V c,V color,int n=16,float spec=.053){
  f.ball(o,a,b,c,[&](V p,V N){return light(p,N,f.eye,color,spec);},n,n*2/3);
 }
 struct Step{float u,width,depth;};
 void sweep(V a,V b,V side,vector<Step> r,V color,float fold=0,int n=20){
  V l=norm(b-a),w=norm(cross(side,l)),z=norm(cross(l,w));int m=r.size()-1;
  auto pos=[&](float u,int j){
   auto s=r[clamp(j,0,m)];
   float A=u*TAU;
   float d=1+fold*(.43f*sinf(A*6+11*s.u)+.57f*sinf(A*2-30*s.u));
   return mix(a,b,s.u)+w*(cosf(A)*s.width*d)+z*(sinf(A)*s.depth*d);
  };
  f.mesh(n,m,[&](float u,float v){
    int i=lroundf(v*m);V p=pos(u,i);
    V normal=norm(cross(pos(u+.01f,i)-pos(u-.01f,i),pos(u,i+1)-pos(u,i-1)));
    return f.pt(p,light(p,normal,f.eye,color,.057));
  });
 }
 void hand(V wrist,V dir,V h,float spread){
   V a=norm(dir),b=norm(cross(h,a)),z=cross(a,b);
   auto T=[&](float x,float y=0,float q=0){return wrist+a*x+b*y+z*q;};
   sweep(T(-.065),T(.031),z,{{0,.039,.035},{.12,.044,.038},{.67,.046,.039},{1,.043,.034}},trim);
   sweep(T(-.036),T(-.019),z,{{0,.046,.039},{.5,.047,.039},{1,.046,.039}},shirt);
   sweep(T(.007),T(.131),z,{{0,.043,.032},{.21,.052,.034},{.52,.061,.031},{.75,.063,.028},{1,.049,.016}},glove);
   oval(T(.073,0,.016),a*.052f,b*.058f,z*.018f,trim);
   for(int j=0;j<4;j++){
     float len[]={.086,.095,.089,.068};float w=.014f-j*.0005f;
     float dy=(1.5f-j)*.0288f;
     V root=T(.104f-.003f*j,dy,.0055f);
     V d=norm(a+(1.3f-j)*b*spread+z*.093f);
     V hinge=root+d*(len[j]*.57f),end=hinge+norm(d-z*.252f)*(len[j]*.43f);
     sweep(root,hinge,z,{{0,w*1.4f,w},{.26,w*1.22f,w*1.16f},{.77,w,w},{1.06,w,w*.88f}},glove,0,12);
     sweep(hinge-.003f*d,end,z,{{0,w,w},{.4,w,w},{.78,w*.89f,w*.955f},{.93,w*.67f,w*.76f},{1,.001,.001}},glove,0,12);
     oval((root+hinge)*.5f+z*.013f,d*(len[j]*.202f),b*.009,z*.004,shirt,12);
     oval(end-d*.014f+z*.012f,d*.009f,b*.008,z*.004,trim,12);
   }
   V root=T(.025,.023,-.004),hinge=T(.058,.065,-.009),tip=T(.104,.088,-.017);
   sweep(root,hinge,z,{{0,.029,.02},{.55,.026,.019},{1,.021,.016}},glove);
   sweep(hinge,tip,z,{{0,.021,.016},{.42,.019,.017},{.81,.016,.014},{1,.001,.001}},glove);
 }
 void build(){
   float d=t+.067f,bend=S(-.128f,-.063f,t)*(1-S(-.042f,.096f,t));
   float land=S(.103,.202,t),reach=S(-.143,-.064,t),twist=S(-.025,.178,t);
   // The near shoulder takes the turf first. The hips roll forwards only after impact.
   float load=S(.148f,.177f,t),settle=S(.173f,.24f,t);
   float angle=.318f-.81f*d-.229f*reach-.031f*land-.051f*load+.232f*settle;
   V along=norm(X.rz(angle)+Z*(.071f+.245f*twist));
   V up=norm(cross(Z,along)).rx(.112f+.232f*twist+.159f*load-.054f*settle);
   V front=norm(cross(along,up));
   up=norm(cross(front,along));
   V shoulder(.946f+4.91f*d-.07f*land,max(.245f,.727f-1.02f*d-4.88f*d*d)-.017f*load+.013f*settle,-1.94f+.63f*d);
   V pelvis=shoulder-along*.514f;
   sweep(pelvis,shoulder,front,{{-.12,.105,.103},{0,.149,.114},{.065,.156,.115},{.13,.167,.126},{.2,.149,.108},{.236,.164,.117},{.28,.157,.108},{.33,.157,.113},{.42,.151,.118},{.48,.167,.122},{.62,.171,.131},{.73,.191,.142},{.85,.205,.138},{1,.185,.141},{1.072,.149,.109},{1.13,.087,.086}},shirt,.071,34);
   sweep(pelvis-along*.12f,pelvis+along*.049f,front,{{0,.121,.089},{.38,.169,.117},{.84,.159,.124},{1,.153,.118}},trim,.049,24);
   // Dye is registered to the arched back.
   auto print=[&](float u,float v){
     V p=pelvis+along*(.223f+.204f*u)+up*v+front*(.159f+.018f*u-1.33f*v*v);
     return f.pt(p,light(p,front,f.eye,V(.835,.801,.685),.014f));
   };
   f.mesh(10,3,[&](float u,float v){return print(u,(v-.5f)*.041f);});
   f.mesh(4,3,[&](float u,float v){return print(.78f+.166f*u,(v-.5f)*.036f+.044f*(1-u));});
   f.mesh(2,7,[&](float u,float v){return print(u*.144f,(v-.5f)*.1f);});
   for(float k:{-1.f,1.f}){
    V hip=pelvis+up*(k*.079f);
    float a1=k>0?.41f-.31f*reach+.23f*land:-.39f+.22f*reach+.19f*land;
    float yaw=k>0?.28f:-.12f;
    V thigh=norm(-X+up*a1+front*yaw);
    V knee=hip+thigh*.442f;
    float a2=k>0?.74f-.52f*reach+.51f*land:-.23f+.45f*reach-.31f*land;
    float back=k>0?.48f+.72f*(1-reach):.68f+1.03f*land;
    V calf=norm(-X+up*a2+front*back);
    V ankle=knee+calf*.419f;
    if(knee.y<.084f)knee.y=.084f;
    if(ankle.y<.082f)ankle.y=.082f;
    sweep(hip,knee,front,{{-.13,.079,.078},{0,.098,.096},{.26,.096,.094},{.5,.087,.078},{.68,.071,.074},{.86,.069,.069},{1.04,.057,.064}},skin,.012f);
    sweep(hip,knee,front,{{-.205,.081,.084},{0,.103,.115},{.15,.109,.113},{.29,.098,.111},{.36,.104,.109},{.42,.098,.104},{.58,.097,.103},{.65,.094,.092}},trim,.062f);
    sweep(hip,knee,front,{{.537,.097,.105},{.56,.097,.105}},shirt);
    oval(knee,X*.066,Y*.067,Z*.069,skin);
    sweep(knee,ankle,front,{{.005,.061,.065},{.14,.068,.071},{.31,.062,.067},{.44,.059,.057},{.74,.038,.039},{1,.033,.039}},shirt,.026);
    for(float u:{.064f,.138f})sweep(knee,ankle,front,{{u,.071,.076},{u+.038f,.071,.076}},trim);
    V sole=norm(-X*.22f+Y*(-.62f+.32f*land)+Z*(-.81f)),toe=norm(cross(sole,up)),heel=norm(cross(toe,sole));
    if(heel.y>0)heel=-heel;
    V boot=ankle+sole*.034f+toe*.051f;
    oval(ankle,X*.052,Y*.051,Z*.057,trim);
    sweep(boot-toe*.097f,boot+toe*.134f,heel,{{0,.012,.027},{.048,.041,.05},{.28,.044,.059},{.54,.048,.046},{.79,.052,.043},{.91,.048,.039},{1,.014,.026}},trim);
    oval(boot+sole*.044f,toe*.122f,heel*.038f,sole*.011f,V(.21,.172,.126));
    for(float a:{-.06f,.06f,.094f})for(float b:{-.021f,.021f})
     oval(boot+sole*.059f+toe*a+heel*b,toe*.009f,heel*.008f,sole*.012f,V(.32,.27,.134),8);
   }
   V neck=shoulder+along*.059f;
   oval(neck,along*.116f,up*.074f,front*.072,skin);
   oval(shoulder+along*.042f,along*.053f,up*.099f,front*.106f,trim);
   V head=neck+along*.119f+front*.026f+up*(.032f*load-.017f*settle);
   float turn=S(-.077,.045,t);
   V face=norm(X*(.49f-.026f*turn)+Y*(.29f+.41f*turn)+Z*(-.734f+.475f*turn));
   V lateral=norm(cross(face,V(.83,.34,-.64))),a=norm(cross(lateral,face));
   a=norm(along-face*dot(face,along));
   lateral=norm(cross(face,a));
   auto H=[&](float x,float y,float z){return head+a*x+lateral*y+face*z;};
   oval(head,a*.112f,lateral*.085f,face*.096f,skin,24);
   oval(H(-.042,0,.037),a*.067f,lateral*.069f,face*.069f,skin,24);
   oval(H(.031,0,-.028),a*.091,lateral*.091,face*.089,hair*.48f,28);
   RNG rng{332};
   for(int i=0;i<103;i++){
    float s=rng(-.1,1.29),j=rng(0,TAU);
    V p=H(.033f+.087f*sinf(s),.085f*cosf(s)*cosf(j),-.027f+.076f*cosf(s)*sinf(j));
    oval(p,a*.018,lateral*.013,face*.019,hair*rng(.24f,.79f),7,.022);
   }
   oval(H(-.014,0,.104),a*.024,lateral*.015,face*.02,skin);
   oval(H(-.054,0,.097),a*.007,lateral*.032,face*.008,skin*.36f);
   for(float k:{-1.f,1.f}){
    oval(H(-.017,.082*k,-.011),a*.024,lateral*.014,face*.018,skin);
    oval(H(.016,.036*k,.087),a*.008,lateral*.026,face*.012,hair*.6f);
    oval(H(.002,.036*k,.092),a*.007,lateral*.016,face*.009,trim);
   }
   for(float k:{-1.f,1.f}){
    V joint=shoulder+up*(.163f*k);
    float drop=k>0?.196f-.41f*land:.125f+.05f*land;
    V d1=norm(X+Y*(drop+.56f*(1-bend)*k*(1-land))-Z*(.085f*k+.186f*(1-bend)));
    V elbow=joint+d1*.312f;
    V d2=norm(X+Y*(-k*.215f-.426f*(1-bend))+Z*(.186f*k+.16f-.31f*land));
    if(elbow.y<.069f)elbow.y=.069f;
    V wrist=elbow+d2*.279f;
    if(wrist.y<.069f)wrist.y=.069f;
    oval(elbow,X*.059,Y*.063,Z*.059,shirt);
    V normal=norm(V(-.089f*k,.13f*k,1));
    sweep(joint,elbow,Z,{{-.31,.023,.036},{-.23,.076,.084},{-.062,.096,.098},{.13,.088,.082},{.28,.083,.081},{.46,.076,.078},{.63,.072,.073},{.82,.064,.065},{1.12,.057,.064}},shirt,.055);
    for(float q:{.18f,.256f,.332f})sweep(mix(joint,elbow,q),mix(joint,elbow,q+.055f),Z,{{0,.088,.083},{1,.086,.083}},trim);
    sweep(elbow,wrist,Z,{{-.143,.04,.043},{.08,.064,.065},{.29,.063,.061},{.48,.056,.059},{.69,.048,.047},{.86,.039,.041},{1,.036,.036}},shirt,.064);
    sweep(mix(elbow,wrist,.46f),mix(elbow,wrist,.689f),Z,{{0,.061,.062},{.4,.057,.054},{1,.052,.052}},trim);
    V handD=norm(X+Y*((-.148f*k-.35f*(1-bend))*(1-land))+Z*(k*.125f-.24f*land));
    hand(wrist,handD,normal,.09f+.117f*bend);
   }
 }
};
V arena(V eye,V d,V ball,float t){
 float q=1/sqrtf(d.x*d.x+d.z*d.z),slope=d.y*q;
 float a=atan2f(d.x,-d.z);
 float U=a*79;
 float x=eye.x,z=eye.z+49;
 x*=1.43f;
 float A=sq(d.x*1.43f)+sq(d.z),B=x*d.x*1.43f+z*d.z;
 float D=(-B+sqrtf(B*B+A*(75*75-x*x-z*z)))/A;
 float height=eye.y+d.y*D;
 if(height<0){
  float r=-eye.y/d.y;V p=eye+d*r;
  float stripe=.73f+.216f*S(-.2,.2,cosf(.571f*p.z));
  float nd=fb(p.x*4,p.z*2,3);
  V turf=V(.022,.099,.031)*(stripe*(.55f+nd)*(.83f+.32f*h2(int(p.x*150),int(p.z*180))));
  bool line=fabsf(p.z+1.83f)<.066f||fabsf(p.z+7.33f)<.066f||fabsf(p.z+18.33f)<.071f;
  if(line)turf=mix(turf,V(.33,.39,.37),nd+.36f);
  turf+=V(.092,.169,.225)*powf(1-sat(-d.y),12.f)*(.28f+.38f*nd);
  V drop=p-ball;
  turf*=1-.7f*bump(drop.x/.38f)*bump(drop.z/.48f)*bump(ball.y/.52f);
  float d=t+.067f,keeperX=.89f+4.91f*d-.07f*S(.103,.202,t);
  float gap=max(.01f,.727f-1.02f*d-4.88f*d*d-.21f);
  turf*=1-(.36f+.39f*bump(gap/.33f))*bump((p.x-keeperX+.075f)/1.04f)*bump((p.z+1.94f-.63f*d)/(.39f+.56f*gap));
  return turf;
 }
 if(height<1.31f){
  float gate=fr(U*.103f);
  return (gate>.033f&&gate<.766f?V(.087,.364,.684):V(1.4,.129,.039))*(.32f+.76f*sat(sinf(U*59)));
 }
 float angle=atan2f((eye.x+d.x*D)*1.43f,-(eye.z+49+d.z*D));
 float row=height*1.83f,col=angle*177;
 V c(.012,.019,.031);
 if(height<29){
  int i=int(floorf(col)),j=int(floorf(row));float k=h2(i,j);
  c=V(.018,.027,.047);
  if(fr(col*1.f/44)>.059f){
   V seat=k<.31f?V(.251,.026,.013):(k>.848f?V(.328,.308,.248):V(.029,.059,.115));
   float jolt=.21f*sinf(19*k+6*t);
   float body=S(.56f,.156f,abs(fr(col)-.5f))*S(.58f,.275f,abs(fr(row+.15f*jolt)-.43f));
   c=mix(c,seat,body*.79f);
   if(k>.985f)c+=V(.73,.926,1.11)*bump((fr(col)-.5f)*3.2f);
  }
  if(fr(row*1.f/18.f)<.136f){
   c*=.12f;
   if(fr(row*1.f/18.f)<.034f)c+=V(.076,.339,.622)*(.5f+.4f*sinf(col*.2f));
  }
 }
 float k=fr(angle*7.3f+.41f);
 if(height>26&&height<32.7f){
  float strip=height-26.f;
  c=V(.007,.012,.019);
  if(strip<.52f||strip>6.22f||k<.025f)c+=V(.052,.065,.081);
  if(k>.12f&&k<.78f&&strip>1.24f&&strip<4.78f){
    float u=fr(k*16.4f)-.5f,v=fr(strip*1.14f)-.5f;
    c+=V(4.2,5.7,7.3)*(1+3*bump(u*3)*bump(v*2.6f));
  }
 }
 if(height>32.7f){
  c=V(.005,.009,.017);
  float r=abs(fr(17.1f*angle)-.5f);
  if(height<39.5f){
   float strut=S(.054f,.017f,r);
   strut+=S(.056f,.011f,abs(r-abs(fr(height*.31f)-.5f)));
   c+=V(.047,.067,.086)*strut;
   if(height>38.46f)c+=V(.106,.167,.221);
  }
 }
 c+=V(.027,.039,.058)*bump((height-24)/11);
 return c;
}
void goalframe(Frame& f,V o,float t,const Net::Grid& net){
 auto paint=[&](V p,V n,float){return light(p,n,f.eye,V(.57,.611,.625),.212f);};
 for(float x:{-3.66f,3.66f}){
  f.tube({x,0,-1.83},{x,2.44,-1.83},.058f,.058f,paint,24);
  f.tube({x,0,0},{x,2.44,0},.019f,.019f,paint);
  f.tube({x,2.44,-1.83},{x,2.44,0},.028f,.028f,paint);
 }
 f.tube({-3.66,2.44,-1.83},{3.66,2.44,-1.83},.058f,.058f,paint,24);
 auto cord=[&](V a,V b,float rad){
  f.tube(a,b,rad,rad,[&](V p,V N,float){
   float lifted=S(.19f,.115f,len(p-o));
   // The panels bounce light into the wet fibres on the inside of the pocket.
   float edge=powf(sat(dot(N,norm(f.eye-p+Y*.41f-X*.15f))),6);
   return light(p,N,f.eye,V(.431,.467,.459),.098)*(.99f-.43f*lifted)
           +V(.48f,.73f,.95f)*lifted*(.067f+.469f*edge);
  },9);
 };
 for(int i=0;i<Net::N;i++)for(int j=0;j<Net::M;j++){
   int k=i+Net::N*j;V p=net[k];
   if(i<Net::N-1)cord(p,net[k+1],.0019f);
   if(j<Net::M-1)cord(p,net[k+Net::N],.0019f);
   if(i==0||i==Net::N-1||j==Net::M-1)cord(p,p-Z*1.83f,.00185f);
   V v=f.project(p);
   if(v.z>.1f&&v.x>=-10&&v.y>=-10&&v.x<f.w+10&&v.y<f.h+10)
    f.ball(p,X*.0036,Y*.0034,Z*.0032,[&](V p,V n){return light(p,n,f.eye,V(.43,.48,.52),.078);},9,6);
 }
 for(int i=1;i<15;i++){
  float z=-i*.122f;
  for(float x:{-3.66f,3.66f})cord({x,0,z},{x,2.44,z},.00185f);
  cord({-3.66,2.44,z},{3.66,2.44,z},.00185f);
 }
}
void shower(Frame& f,float t,V ball,const Net::Grid& grid){
 auto streak=[&](V p,V v,float r,V c){
   V a=f.project(p);if(a.z<.063f||a.x<-.2f*f.w||a.x>1.2f*f.w||a.y<-.2f*f.h||a.y>1.2f*f.h)return;
   float e=max(r,.65f*a.z/f.focal);
   f.line(p,p+v,e,c);
 };
 RNG rng{78643};
 for(int i=0;i<10500;i++){
   V p(rng(-5.5,9),rng(-2,5.6),rng(-10,1.04));
   float e=rng(.31f,1.52f);V vel(1.33+e*.31f,-7.4f-.51f*e,.984f);
   p+=vel*t;p.y=fr((p.y+1)/5)*5;
   float h=S(.0,.13,p.y);
   streak(p,vel*rng(.0018f,.0049f),rng(.00017,.00059),V(.118,.191,.263)*(e*h));
 }
 for(int i=0;i<1150;i++){
   RNG rng{46321u+uint32_t(i)*16u}; // Birth and culling must not reshuffle live droplets.
   V n=norm(V(rng(-1,1),rng(-1,1),rng(.04,1)));
   float onset=rng(-.001f,.023f);
   float dt=t-onset;
   if(dt<=0)continue;
   V p=sphere(onset)+n*.116f;
   V vel=n*rng(1.1f,8.3f)+V(rng(-.5,.5),rng(-.78,1.09),rng(1,12));
   p+=vel*dt-Y*(4.9f*dt*dt);
   if(len(p-ball)<.113f)continue;
   float l=rng(.38f,2.45f),r=rng(.00074f,.00196f);
   if(f.view(p).z<.135f)continue;
   V a=norm(vel),b=norm(cross(a,Y)),c=cross(a,b);
   f.ball(p,a*r*1.42,b*r,c*r,[&](V pp,V N){
    V ray=norm(pp-f.eye);float f5v=f5(1-sat(-dot(ray,N)));
    float sharp=powf(sat(dot(-ray,refl(-key,N))),7);
    return V(.694,.791,1.04)*l*(.201f+f5v*1.77f+sharp*6.4f);
   },9,6);
 }
}
void splash(Frame& f,float t,V ball){
 for(int j=0;j<2;j++){
  V at=j?sphere(.1969f):V(2.073f,0,-1.847f);
  float radius=j?.142f:.53f,onset=j?.1969f:.148f;
  int m=j?340:920;
  if(t<onset)continue;
  for(int i=0;i<m;i++){
   RNG rng{53823u+uint32_t(j)*20000u+uint32_t(i)*16u};
   float theta=TAU*rng(),r=rng(.071f,radius);
   V dir=V(cosf(theta),0,sinf(theta));
   V p=at+dir*r;
   float dt=t-onset-(j?0:rng(0,.064f));
   if(dt<0)continue;
   p.y=.008f;
   V vel=dir*rng(1.53f,5.66f)+V(j?.31f:1.96f,rng(.28f,j?3.01f:1.36f),j?-3.04f:.08f);
   p+=vel*dt-Y*(4.91f*dt*dt);
   if(p.y<0||len(p-ball)<rad)continue;
   float width=rng(.00068f,.0025f);
   f.line(p,p+vel*.00188f,width,rng(.25f,1.33f)*V(.45,.72,.864));
  }
 }
}
void draw(int w,int h,int frame){
 static Net net;
 const auto &p=net.at(frame);
 float t=clock(frame);
 V o=sphere(t);
 float settle=S(54,97,frame),sway=.011f*sinf(frame*.326f)*bump((frame-74)/14);
 // See the daylight between the glove and the ball through a single open square,
 // then slide to the side as the shot drives the pocket out towards the lens.
 float slide=1-S(29,70,frame);
 V eye(2.742f+.017f*settle-.602f*slide,.849f+.033f*settle-.057f*slide,.867f);
 V target=mix(V(2.03f-.429f*slide,.985f,-.48f),o,S(-.089f,.025f,t)*.92f);
 target.x-=.066f*bump((frame-39)/8.5f); // Keep the trailing boot in the wide shot.
 target.y+=sway;
 float lens=.738f-.016f*S(-.038,.042,t),roll=.013f+.035f*settle+sway*.38f;
 Frame f(2*w,2*h);f.aim(eye,target,lens,Y,roll);f.near=.036f;
 Keeper g{f,t};g.build();
 leather(f,o,t);
 goalframe(f,o,t,p);
 shower(f,t,o,p);splash(f,t,o);
 Buffer bg(w/2,h/2);
 for(int v=0;v<bg.h;v++)for(int u=0;u<bg.w;u++)
  bg(u,v)=arena(eye,f.ray(u*4+2,v*4+2),o,t);
 int blur=max(1,int((1.02f+1.21f*S(-.024,.023,t))*w/1024));
 bg.blur(blur);bg.blur(blur);
 Buffer b(w,h);
 for(int v=0;v<h;v++)for(int u=0;u<w;u++){
  V back=bg.sample(.5f*u-.25f,.5f*v-.25f);
  V c{};
  for(int a=0;a<2;a++)for(int k=0;k<2;k++){
    int i=(v*2+a)*f.w+u*2+k;
    float depth=f.depth[i];
    V col=depth>100.f?back:f.c[i];
    if(depth<8.f){
      V point=f.eye+f.ray(u*2+k+.5f,v*2+a+.5f)*depth;
      if(point.y<.099f&&point.z< -1.22f)
       col*=.54f+.46f*S(-.04,.11,point.y);
      float ballDistance=len(point-o);
      if(abs(ballDistance-rad)<.003f){
       float a=0,b=0;

       // Short contact shadows cast by cords which stand in front of the leather.
       for(int j:{-8,-5,-3,3,5,8}){
         if(i+j<0||i+j>=int(f.depth.size()))continue;
         float delta=depth-f.depth[i+j];a+=S(.003,.019,delta)*S(.111,.061,delta);
         int next=i+j*f.w;
         if(next<0||next>=int(f.depth.size()))continue;
         delta=depth-f.depth[next];b+=S(.003,.019,delta)*S(.111,.061,delta);
       }
       col*=1-min(.36f,(a+b)*.069f);
      }
    }else{
      V ray=f.ray(u*2+k+.5f,v*2+a+.5f);
      if(ray.y<-.104f){
        V turf=eye+ray*(-eye.y/ray.y);
        if(turf.z> -5){
         float k=n2(turf.x*87,turf.z*32),q=n2(171*turf.x+3,167*turf.z);
         col*=.76f+.32f*k+.16f*q;
         col+=V(.25,.4,.45)*S(.84,1,q)*.32f;
        }
      }
    }
    c+=col;
  }
  b(u,v)=c*.25f;
 }
 b.glow(.217f,.017f*w,.46f,V(.87,.968,1.13));
 b.glow(.132f,.106f*w,.81f,V(.714,.951,1.14));
 Grade gr;gr.exposure=.801f;gr.satn=.86f;gr.grain=.009f;gr.fall=.32f;gr.shadows=V(0,.008,.018);
 gr.print(b,frame);
}
}
