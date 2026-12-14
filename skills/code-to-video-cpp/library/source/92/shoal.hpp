#pragma once
namespace shoal {
enum {Sand=1,Hide,Eye,Scale,Shell,Reed};
float breadth(float z){
 float u=sat((z+1.27f)/2.33f);
 float k=sin(u*PI);
 return 1.86f*pow(max(0.f,k),.69f)*(.69f+.31f*gauss((u-.435f)/.141f))*(1-.31f*ss(.42f,.921f,u));
}
float groove(float x,float z){
 float d=abs(x)-breadth(z)+.031f*noise(x*13,z*13),tail=abs(x-.128f*sin(4.39f*z))-.033f;
 if(z>.83f&&z<2.56f)d=min(d,tail);
 if(z< -1.27f||z>2.57f)d+=.75f;
 return d;
}
float base(float x,float z){
 float tilt=.042f*fbm(x*1.6f,z*1.8f,3);
 return tilt+.036f*sin(7.8f*x+2.93f*z+1.4f*noise(x,z));
}
struct Beat{
 float t,bend,lift,go,bank;
 V p;
 Axes A;
 Beat(float t):t(t){
  bend=ss(.12f,.38f,t)-ss(.4f,.68f,t);
  lift=ss(.22f,.56f,t);
  go=ss(.307f,.926f,t);
  bank=.42f*ss(.32f,.69f,t);
  p=V(-.65f*go-1.22f*sq(go),-.159f+.287f*bend+.873f*lift+.38f*go,-7.89f*sq(go));
  A=Axes{}.turn(X,.152f*lift).turn(Y,bank).turn(Z,.21f*sin(PI*go));
 }
 float flex(float v,float z)const{
  float b=ss(.126f,.342f,t-.034f*z)-ss(.359f,.56f,t-.038f*z);
  float curl=.797f*b-.28f*gauss((t-.536f)/.064f)+.21f*sin(t*27-z*2)*ss(.57f,.68f,t);
  return curl*pow(abs(v),2.59f);
 }
 V point(float lateral,float z,bool belly=false)const{
  float width=breadth(z),x=lateral*width;
  float d=sqrt(sat(1-sq(lateral)));
  float trunk=gauss(x/.55f)*gauss((z+.34f)/.84f);
  float crown=(.089f+.249f*trunk)*d*ss(.0f,.55f,width);
  float edge=flex(x/1.84f,z)+.033f*sin(z*6.21f+9*t)*sq(lateral)*ss(.0f,.36f,width);
  V q(x*(1-.11f*sq(bend)*sq(lateral)),(belly?-.24f:1)*crown+edge,z);
  return p+A(q);
 }
 void ray(Stage &S){
  for(int s=0;s<2;++s)S.mesh(139,113,[&](float u,float v){
   float x=u*2-1,z=-1.27f+v*2.33f;
   V q=point(x,z,s);
   return Point{q,V(.11f,.172f,.161f),V(x*breadth(z),z,float(s)),Hide};
  });
  for(int side:{-1,1}){
   V origin=point(.24f*side,-.774f)-A.y*.036f;
   S.oval(origin,V(.144f,.102f,.19f),col(0x967543),Scale,A,25);
   S.oval(origin+A.y*.051f-A.z*.044f,V(.072f,.089f,.077f),col(0x13352f),Eye,A,25);
   S.oval(origin+A.y*.107f-A.z*.033f,V(.069f,.047f,.024f),col(0x082329),Eye,A,20);
   S.oval(origin+A.z*.113f+Y*.037f,V(.043f,.021f,.051f),col(0x282c13),Scale,A,16);
  }
  S.pipe(66,14,[&](float u){
   float z=.34f+2.49f*u;
   float drag=ss(0,.42f,u);
   V q((.128f*sin(4.39f*z-8*t*lift)+.281f*sin(7*u)*lift)*drag,-.019f+.132f*u+lift*(.161f*cos(9*u+25*t)+.17f*u)*drag,z);
   return Point{p+A(q),mix(col(0x544f27),col(0x1f899c),u),.099f*pow(1-u,1.47f),Scale};
  });
 }
};
void floor(Stage &S,const Beat &b){
 S.mesh(287,226,[&](float u,float v){
  float x=u*11-5.5f,z=v*10-6.24f;
  float d=groove(x,z);
  float vacated=ss(.146f,.36f,b.t);
  float lip=.071f*gauss(d/.116f)*vacated;
  float mark=ss(.23f,-.111f,d);
  float y=base(x,z)+.81f*lip-.093f*mark*vacated+.074f*mark*(1-vacated);
  return Point{V(x,y,z),V(d,mark,lip),V(vacated,0,0),Sand};
 });
 S.mesh(111,61,[&](float u,float v){float x=u*26-13,z=-6.17f-22*v;return Point{V(x,base(x,z)-.04f,z),V(1,0,0),0,Sand};});
 for(int s:{-1,1})S.mesh(63,38,[&](float u,float v){float x=s*(5.41f+7*u),z=4-10.73f*v;return Point{V(x,base(x,z)-.031f,z),V(1,0,0),0,Sand};});
 RNG G{832163};
 for(int i=0;i<1042;++i){
  float x=G.s()*4.85f,z=G.span(-4.47f,3.34f);
  if(groove(x,z)<.12f)continue;
  float w=.012f+.104f*pow(G.r(),6.f);
  V c=mix(col(0x845637),col(0xffedb5),G.r());
  V p(x,base(x,z)-.014f,z);
  S.oval(p,V(w,w*.57f,w*.89f),c,Shell,Axes{}.turn(Y,6*G.r()),8);
  if(abs(x)>2.71f&&G.r()<.48f){
   for(int j=0;j<6;++j){
    V d(G.s()*.25f,G.span(.25f,.76f),G.s()*.26f);
    S.mesh(2,10,[&](float v,float u){
     V q=p+d*u+V(.174f*sin(b.t*5+x+z+3*u),0,.11f*cos(u*3+j))*u;
     return Point{q+X*((v-.5f)*.058f*(1-u*u)),col(0x288171),0,Reed};
    });
   }
  }
 }
}
struct Grain {V p;float radius,pigment,bias;};
struct Cloud {
 vector<Grain> grains;
 static constexpr int W=321,H=96;
 // Top-down optical depth field of the displaced bed.
 Frame density=Frame(W,H);
 void add(V p,float r,float c,float a){
  grains.push_back({p,r,c,a});
  int x=(p.x+5.01f)*32,y=(p.z+2.33f)*21;
  if(unsigned(x)<W&&unsigned(y)<H)density(x,y)+=V(a*.061f);
 }
 void entrain(const Beat &b){
  RNG G{213};
  for(int i=0;i<98100;++i){
   float z=G.span(-1.23f,1.036f),q=G.r(),s=i%2?1:-1;
   float x=(.113f+.887f*q)*breadth(z)*s;
   float size=G.r(),f=G.s(),m=G.s(),g=G.r();
   float age=b.t-(.122f+.087f*(1-q)+.029f*(z+.68f)+.014f*f);
   if(age<0)continue;
   float phase=ss(0,.16f,age),wind=ss(.0f,.54f,age),fall=ss(.399f,.793f,age);
   float coil=.87f+.076f*sin(z*3)+.053f*noise(z*8,q*9);
   float radius=(.063f+.747f*pow(q,1.13f))*(1+.14f*f)+.062f*sin(5*z);
   float angle=(2.3f+1.15f*ss(.0f,.274f,age)+age*8.84f-7.74f*q*phase+.106f*sin(z*2)+.14f*m);
   float turn=control?0:angle;
   float shoulder=1.495f+.12f*cos(z*2.65f)+.81f*wind+.31f*fall;
   float drift=control?.04f:radius*cos(turn),height=control?(q-.49f)*1.23f:radius*sin(turn);
   float release=ss(.0f,.184f,age);
   float xx=mix(x,(shoulder+drift)*s,release)+.083f*wind*f;
   float zz=z+.071f*wind*sin(3*angle)+.12f*phase*m+.21f*wind*f;
   float yy=(.037f+.058f*f+coil*phase+height*phase)-fall*(.63f+size*.96f);
   float ground=base(xx,zz);
   yy=max(ground+.011f,yy+.086f*phase*noise(xx*5,z*7+q*3));
   float r=.018f+.03f*sq(g)+.015f*wind;
   float dense=(.951f+.59f*size)*ss(.0f,.081f,age)*(1-.77f*fall)*ss(.0f,.52f,breadth(z));
   if(i%11==0){r=.007f+.005f*size;dense*=2.4f;}
   add(V(xx,yy,zz),r,.65f+.28f*size+.22f*f,dense);
  }
  density.blur(2,2);
 }
 float shadow(V p)const{
   float x=(p.x+5.01f)*32,y=(p.z+2.33f)*21;
   if(x<0||x>=W-1||y<0||y>=H-1)return 1;
   return expf(-density.sample(x,y).x*1.86f);
 }
 void render(Stage &S){
  Frame acc(S.w0,S.h0);
  for(auto &g:grains){
   V q=S.eye.scan(g.p);
   float r=max(.759f,g.radius*S.eye.f/(S.ss*q.z));
   float x=q.x/S.ss,y=q.y/S.ss;
   if(x<-r||x>S.w0+r||y<-r||y>S.h0+r)continue;
   float inv=1/sq(r);
   float shade=ss(.02f,1.59f,g.p.y);
   float c=g.pigment*(.71f+.43f*shade);
   float amount=g.bias*(g.radius<.013f?.41f:.22f);
   V ink(amount,amount*c,amount*shade);
   for(int j=max(0,int(y-r));j<=min(S.h0-1,int(y+r));++j)for(int i=max(0,int(x-r));i<=min(S.w0-1,int(x+r));++i){
    int k=S.ss*(j*S.w+i);
    if(q.z>S.z[k]+.02f)continue;
    float w=sat(1-(sq(i+.5f-x)+sq(j+.5f-y))*inv);
    acc(i,j)+=ink*(w*w);
   }
  }
  Frame blur=acc;blur.blur(2,2);
  for(int j=0;j<S.h;++j)for(int i=0;i<S.w;++i){
   V v=acc(i/S.ss,j/S.ss),m=blur(i/S.ss,j/S.ss);
   if(v.x<.0001f)continue;
   float density=v.x,light=v.z/density;
   float diffuse=v.y/density;
   float rim=clip((v.x-m.x)/(.4f+m.x),-.5f,1.26f);
   V colour=mix(V(.233f,.129f,.059f),V(1.26f,.836f,.363f),light)*diffuse;
   colour+=V(.31f,.24f,.14f)*rim;
   colour+=V(.009f,.058f,.072f);
   int k=j*S.w+i;
   S.image.px[k]=mix(S.image.px[k],colour,1-expf(-density));
  }
 }
};
void take(int w,int h,int frame){
 float t=frame/143.f;
 Stage S(w,h);
 float reveal=ss(.382f,.796f,t);
 S.aim(V(.39f-.245f*ss(.0f,.35f,t)-.91f*reveal,1.89f+6.19f*reveal,6.25f-4.31f*reveal),V(0,.357f+.36f*ss(.14f,.33f,t),.052f-.29f*reveal),6.19f+1.69f*reveal,V(.02f,1,-.27f));
 S.light(V(.48f,1,.081f),0,8.43f,1184);
 Beat b(t);
 Cloud particles;
 particles.entrain(b);
 floor(S,b);b.ray(S);
 S.resolve([&](int k,V p,V N,V E,Film a){
   float vis=S.shade(p,.016f,1.64f),sun=sat(dot(S.sun,N)),ambient=1-.51f*S.occlusion(k,N,.32f);
   float c=noise(p.x*2.74f+t,p.z*3)+.41f*noise(p.z*6,p.x*6-.8f*t);
   float water=gauss(c/.088f);
   V albedo=a.c;
   if(a.tag==Sand){
    float stain=ss(.13f,-.049f,a.c.x)*a.s.x;
    float grit=noise(p.x*151,p.z*132)+.4f*noise(p.z*63,p.x*72);
    float vein=gauss((a.c.x+.07f)/.079f)*a.s.x;
    albedo=mix(col(0xc9ae7e),col(0x775532),stain)*(.74f+.23f*grit+.19f*noise(p.x*6,p.z*5));
    albedo*=1-.38f*vein;
    vis*=particles.shadow(p);
   }else if(a.tag==Hide){
    float x=a.s.x,z=a.s.y,k=abs(x)/max(.01f,breadth(z));
    float X=x*4,Z=z*4,d=1.f;
    for(int i=int(floorf(X))-1;i<=int(floorf(X))+1;++i)for(int j=int(floorf(Z))-1;j<=int(floorf(Z))+1;++j){
     float scale=.15f+.17f*randf(unsigned(i)*1217+j);
     float dx=i+.5f+.26f*ni(i,j)-X,dz=j+.5f+.26f*ni(j+91,i)-Z;
     d=min(d,len(dx,dz)/scale);
    }
    float mark=ss(1,.76f,d);
    float spot=ss(.82f,.63f,d);
    albedo=mix(col(0x756639),col(0x103357),mark);
    albedo=mix(albedo,col(0x25a6fc),spot);
    albedo*=.91f+.21f*noise(x*31,z*29);
    albedo=mix(albedo,col(0x6fd4cc),ss(.951f,.997f,k));
    if(a.s.z>.5f)albedo=col(0xf1eddc);
    float cover=ss(.11f,-.033f,p.y-.173f)*(1-ss(.13f,.26f,t));
    albedo=mix(albedo,col(0xc5a46b)*(.76f+.17f*noise(p.x*151,p.z*137)),cover);
   }else if(a.tag==Eye){
    return albedo+V(.31f,.73f,.71f)*pow(sat(dot(N,unit(V(-.43f,1,.13f)))),21.f);
   }
   V surface=albedo*(V(.067f,.42f,.63f)+V(1.19f,1.03f,.79f)*sun*vis*(.66f+.36f*water))*ambient;
   float fog=ss(7.43f,16.7f,S.z[k]);
   return mix(surface,V(.023f,.253f,.281f),.047f+fog*.931f);
 },[](V d){return V(.023f,.247f,.279f);});
 particles.render(S);
 S.print(0,0,0,.066f,.016f,.85f,1.02f).write();
}
}
