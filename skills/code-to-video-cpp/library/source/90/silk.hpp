#pragma once
namespace silk {
enum {Cave=1,Flame,Wing,Eye,Larva};
struct Net {
 float t,after,sag,swing,pull;
 Net(float t):t(t){
  after=max(0.f,t-.374f);
  pull=ss(0,.162f,after);
  sag=pull*(.77f+.37f*cos(31*(after-.15f))*expf(-3.61f*after));
  swing=.43f*sin(24*after)*expf(-3.29f*after);
 }
 V apex()const{return V(.04f+.18f*swing,1.18f-sag,.208f);}
 V anchor(float x,float z)const{
  float share=sat(1-abs(x)/2.86f)*expf(-sq(z*.73f));
  return V(x+.04f+share*swing*.18f,1.18f+.078f*noise(x*3,z*4)*ss(0,.28f,abs(x)+abs(z))-share*sag,z+.208f);
 }
 V knot()const{return apex()+V(swing,-.81f-.034f*pull+.47f*swing*swing,.092f*sin(after*20)*pull);}
};
struct Light {
 V p,c;
 float watt;
};
struct Strand {
 V a,b,ink;
 float wave,phase;
 int kind=0;
 V pos(float u)const{
  return mix(a,b,u)+V(wave*sin(PI*u),0,.036f*sin(PI*u)*sin(phase+u*2));
 }
};
void moth(Stage &S,const Net &n){
 float t=n.t,elapsed=n.after;
 float pre=sat(t/.374f),snag=ss(.34f,.454f,t);
 V catchPoint=V(.04f,.37f,.208f);
 V path=bez(V(-2.63f,-.27f,.74f),V(-1.44f,-1.23f,-.8f),V(-.98f,.42f,.18f),catchPoint,pre);
 path.y+=.089f*sin(pre*10)*sin(pre*PI);
 V top=t<.374f?path:n.knot();
 float tilt=-1.11f+.22f*cos(PI*pre)*sin(PI*pre);
 tilt=mix(tilt,-1.23f*n.swing,snag);
 Axes A=Axes{}.turn(Z,tilt).turn(Y,-.61f+.32f*sin(t*11.4f)).turn(X,.34f+.24f*cos(t*13));
 V p=top-A.y*.29f;
 float stroke=mix(sin(78*t),sin(68*t)*(.46f+.33f*cos(24*t))-.15f,snag);
 S.mesh(25,33,[&](float u,float v){
  float k=(v-.5f)*PI;
  float r=.087f*cos(k)*(1+.26f*sin(v*5-2)+.082f*cos(v*55));
  V q(r*cos(TAU*u),.295f*sin(k)-.021f,r*sin(TAU*u)*.92f);
  V c=mix(col(0x401722),col(0xf39a31),sat(.72f+.31f*cos(v*55)));
  return Point{p+A(q),c,q,Flame};
 });
 S.oval(p+A.y*.199f,V(.092f,.099f,.086f),col(0xf8b943),Flame,A,22);
 for(int s:{-1,1}){
  S.oval(p+A(V(s*.069f,.214f,.043f)),V(.043f,.049f,.037f),col(0x210f09),Eye,A,21);
  S.pipe(16,7,[&](float f){
   V q(s*(.043f+.206f*f*f),.235f+.193f*sin(2*f),.083f*f);
   return Point{p+A(q),col(0xffc054),.005f+.006f*ss(.72f,.95f,f),Flame};
  });
  for(int id=0;id<3;++id){
   V root=p+A(V(s*.052f,.145f-id*.063f,.031f)),knee=root+A(V(s*.086f,.061f,.082f));
   V foot=root+A(V(s*.175f,-.091f,.136f));
   if(id==0)foot=mix(foot,top,snag);
   S.pipe(8,6,[&](float f){
    V q=f<.49f?mix(root,knee,2*f):mix(knee,foot,2*f-1);
    return Point{q,col(0xb45021),.008f*(1-.7f*f),Flame};
   });
  }
  for(int back=1;back>=0;--back){
   float angle=stroke*.89f+.24f+.116f*back+.086f*s*cos(27*t);
   V out=unit((A.x*s)*cos(angle)+A.z*sin(angle));
   auto wing=[&](float u,float v){
    float sweep=(back?-.42f:.29f);
    float span=(back?.437f:.608f)*u;
    float edge=sqrt(sat(u*(1-u)))*(.87f+.39f*u);
    float width=(back?.64f:.71f)*edge;
    float y=(back?-.024f:.079f)+sweep*u+(.5f-v)*width;
    float z=-.036f*back+.063f*sin(PI*v)*edge+.061f*stroke*sq(u)+.021f*sin(v*PI*8)*u;
    V q=p+out*(.033f+span+.009f*sin(v*32)*u)+A.y*y+A.z*z;
    float spot=len((u-.67f)*1.49f,(v-.45f));
    float rim=min(min(v,1-v),1-u);
    float vein=abs(sin((v+.1f*sin(u*5))*21));
    V gold=mix(col(0xb93512),col(0xffc436),sat(.67f+.37f*cos(u*10+v*4)));
    V c=mix(col(0x581a0b),gold,ss(.05f,.26f,vein));
    c=mix(c,col(0x41110a),ss(.115f,.05f,rim));
    c=mix(c,col(0xffea91),ss(.042f,.017f,rim));
    c=mix(c,col(0x40122c),ss(.197f,.165f,spot));
    c=mix(c,col(0xffefd5),ss(.13f,.105f,spot));
    c=mix(c,col(0x0d2354),ss(.1f,.073f,spot));
    return Point{q,c,V(u,v,back),Wing};
   };
   S.mesh(66,51,wing);
   S.pipe(28,6,[&](float u){return Point{wing(u,.0f).p,col(0xffd366),.006f*(1-.7f*u),Flame};});
  }
 }
}
void cave(Stage &S,const Net &n){
 S.mesh(115,73,[&](float u,float v){
  float x=(u-.5f)*16,z=v*12-9;
  float k=fbm(x*1.3f,z*1.75f,4);
  return Point{V(x,1.65f+.19f*k,z),V(.022f,.075f,.121f),0,Cave};
 });
 S.mesh(113,55,[&](float u,float v){
  float x=(u-.5f)*17,y=v*5-3.1f;
  float k=fbm(x*1.3f,y*.67f,4);
  return Point{V(x,y,-7.5f+1.43f*k),V(.01f,.057f,.14f),0,Cave};
 });
 RNG G{1363};
 for(int j=0;j<72;++j){
  V p(G.s()*7.6f,1.8f,G.span(-8,1.4f));
  if(abs(p.x)<3.5f&&p.z>-.56f)continue;
  float l=G.span(.19f,1.98f);
  S.mesh(12,15,[&](float u,float v){
   float r=.24f*(1-v)*(.85f+.22f*noise(u*13,v*3+j));
   return Point{p+V(cos(TAU*u)*r+.19f*sin(v*2),-v*l,sin(TAU*u)*r),V(.016f,.068f,.143f),0,Cave};
  });
 }
}
void bead(Stage &S,V p,float r,V glow,float alpha){
 V q=S.eye.scan(p);
 float size=r*S.eye.f/q.z;
 if(size<.19f)return;
 int x0=max(0,int(q.x-size-1)),x1=min(S.w-1,int(q.x+size+1));
 int y0=max(0,int(q.y-size*1.32f-1)),y1=min(S.h-1,int(q.y+size*1.32f+1));
 for(int j=y0;j<=y1;++j)for(int i=x0;i<=x1;++i){
  int k=j*S.w+i;
  if(S.z[k]<q.z-r)continue;
  float x=(i+.5f-q.x)/size,y=(j+.5f-q.y)/(size*1.24f);
  float a=sqrt(x*x+y*y),cover=sat(.5f+(1-a)*size);
  if(cover<=0)continue;
  float edge=ss(.66f,1,a),spot=gauss(len(x+.23f,y+.46f)/.23f)+.65f*gauss(len(x-.26f,y-.53f)/.29f);
  V c=glow*(.21f+edge*.62f+spot*2.61f+.46f*sat(y))+.035f*spot;
  c+=V(.088f,.131f,.21f)*edge;
  S.image.px[k]=mix(S.image.px[k],c,alpha*cover);
  if(cover>.18f)S.z[k]=q.z-r*sqrt(sat(1-a*a));
 }
}
void take(int w,int h,int frame){
 float t=frame/143.f;
 Net n(t);
 Stage S(w,h);
 float pull=ss(.225f,.73f,t);
 S.aim(V(-.85f+1.57f*t,-1.02f-.12f*pull,5.11f),V(-.91f+.98f*ss(-.07f,.486f,t),.069f-.23f*pull,0),5.05f+.78f*pull);
 cave(S,n);moth(S,n);
 vector<Light> lights;vector<Strand> strands;
 RNG R{24916};
 for(int i=0;i<382;++i){
  float x=R.s()*6.76f,z=R.span(-7.38f,-.85f);
  float l=R.span(.36f,2.97f);
  float r=R.span(.014f,.057f);
  V a=V(x,1.34f+.134f*noise(x*3,z),z),b=a-Y*l;
  V c=mix(V(.011f,.143f,.86f),V(.038f,.776f,.75f),R.r());
  lights.push_back({a,c,R.span(.44f,1.91f)});
  strands.push_back({a,b,c,.052f*sin(x+t*4.3f),x+z});
 }
 for(int j=0;j<123;++j){
  float x=R.s()*4.89f,z=R.span(-1.63f,.94f);
  float r=R.span(.62f,2.35f);
  float hue=R.r(),freq=R.span(.73f,1.12f),watt=R.span(.62f,1.71f);
  if(abs(x)<.86f&&z>-.43f)r*=.21f;
  V a=n.anchor(x,z);
  V b=a+V(.06f*sin(4*t+x)+n.swing*.69f*gauss((x*.55f+z*.52f)),-r,.059f*cos(5*t+z));
  V c=mix(V(.021f,.22f,1.19f),V(.1f,1.46f,1.11f),hue);
  lights.push_back({a,c,watt});
  strands.push_back({a,b,c,.091f*cos(t*4+x),freq*9});
 }
 // The spanning silk is anchored at the two exposed sides of the roof.
 for(int s:{-1,1})for(int i=0;i<19;++i){
  float x=s*(.071f+.153f*i);
  V p=n.anchor(x,0),q=n.anchor(x-s*.153f,0);
  V c=mix(V(.085f,.49f,1.4f),V(.23f,1.74f,1.51f),R.r());
  strands.push_back({q,p,c,.001f,2,1});
  lights.push_back({p,c,1.3f});
  if(i>2)strands.push_back({p,p+V(.39f*n.swing,-R.span(.31f,1.18f),.14f),c,.026f,1.46f*i});
 }
 strands.push_back({n.apex(),n.knot(),V(.2f,1.63f,1.84f),.012f,0,2});
 for(auto &l:lights){
   if(l.p.z>-.86f){
    V p=l.p;
    float tilt=4.28f*p.x+17*p.z;
    S.pipe(12,7,[&](float u){
     return Point{p+V(.08f*sin(u*1.48f)*sin(tilt),.089f*u+.031f*sin(PI*u)*cos(tilt),-.074f*u),l.c*(.37f+sq(1-u)*1.13f),.021f*(.98f+.19f*cos(u*39))*(1-.64f*u),Larva};
    });
   }
 }
 S.resolve([&](int k,V p,V N,V E,Film a){
   if(a.tag==Cave){
    float o=.062f+.18f*sq(N.x)+.52f*sat(-N.y);
    return a.c*o*(.77f+.45f*noise3(p*8));
   }
   if(a.tag==Larva)return a.c*(.43f+.61f*sat(N.z));
   float light=sat(dot(N,unit(V(-.41f,.67f,1))));
   if(a.tag==Eye)return a.c+V(1.56f)*pow(light,29.f);
   return a.c*(.71f+.76f*light)+V(.051f,.087f,.112f)*sq(1-dot(N,E));
 },[&](V d){return V(.002f,.011f,.03f);});
 // Fine anchoring threads bridge the suspended net to the stone even at maximum deflection.
 for(auto &l:lights)if(l.p.z>-.86f){
  float offset=sin(l.p.x*31+l.p.z*17);
  V top=l.p+V(.16f*offset,1.86f-l.p.y,-.19f);
  V c=l.c*.48f;
  S.hair(l.p,top,.0028f,c,.66f,false,true);
  S.hair(l.p,top+V(-.49f*offset,.05f,-.09f),.0017f,c,.49f,false,true);
 }
 // Accumulate irradiance from several ceiling lights at each suspended drop.
 RNG G{1776};
 for(auto &s:strands){
   V a=s.a,b=s.b;
   float l=length(a-b);
   int drops=s.kind==2?13:s.kind==1?3:1+int(abs(s.a.y-s.b.y)*G.span(7.3f,14.f));
   V prev=a;
   V power=0;
   for(int j=1;j<=drops;++j){
    V p=s.pos(float(j)/drops);
    float radius=G.span(.007f,.024f)*(s.kind==2?1.75f:1.f);
    if(a.z<-.82f)radius*=.81f;
    V flux=0;
    if(!control){
     for(auto &light:lights){
       V q=light.p-p;
       float d=norm2(q);
       if(d>2.83f)continue;
       flux+=light.c*(light.watt*(2.83f-d)/(.061f+d));
     }
     flux*=.0031f;
     flux+=s.ink*(s.kind==2?1.25f:s.kind==1?.69f:.37f)/(1+2.f*sq(l*j/drops));
    }else flux=V(.001f,.008f,.013f);
    V thread=V(.015f,.055f,.078f)+flux*.82f;
    S.hair(prev,p,s.kind==2?.008f:s.kind==1?.005f:.003f,thread,.82f);
    bead(S,p,radius,flux,.93f);
    prev=p;
   }
 }
 for(auto &l:lights){
  V q=S.eye.scan(l.p);
  float radius=.019f*l.watt*S.eye.f/q.z;
  int r=int(radius*6+1);
  for(int j=max(0,int(q.y)-r);j<=min(S.h-1,int(q.y)+r);++j)
  for(int i=max(0,int(q.x)-r);i<=min(S.w-1,int(q.x)+r);++i){
   int k=j*S.w+i;
   if(S.z[k]+.11f<q.z)continue;
   float d=(sq(i+.5f-q.x)+sq(j+.5f-q.y))/sq(radius);
   float amount=2.1f*expf(-1.23f*d)+.21f*expf(-.091f*d);
   S.image.px[k]+=l.c*amount;
   if(d<11)S.z[k]=q.z;
  }
 }
 S.print(5.32f-.34f*ss(.33f,.73f,t),17,14,.19f,.009f,.83f,1.05f).write();
}
}
