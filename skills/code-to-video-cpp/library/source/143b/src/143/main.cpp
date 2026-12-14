#include "balloon.hpp"
// All heights in world units. The ridges are displaced in three dimensions,
// then allowed to converge under the long focus of the same lens as the envelopes.
float spine(float x,float z,int band){
 float v=fbm(.177f*x+47*band,30+band+.175f*z,6,.49f);
 float slope=.11f*(band%2==0?x:-x);
 float crest=(1.f+.536f*ss(2,6,band))*v;
 return -3.949f+1.083f*band+crest+slope-.939f*pow(abs(z),1.22f);
}
void mountains(Stage&S){
 RNG R{6461};
 for(int i=0;i<7;++i){
  float d=286.f*powf(1.279f,i);
  float unit=d/117.f;
  S.mesh(387,28,[&](float u,float v){
   float x=27*u-13.5f,y=spine(x,10*(v-.336f),i);
   V p=V(x,y,v*10-3.36f)*unit+Z*(117.f-d);
   return Point{p,col(0x151429),V(x,y,float(i)),RIDGE};
  });
  if(i>2)continue;
  for(int j=0;j<511;++j){
   float x=R.span(-12,12),z=R.span(-.26f,.59f),y=spine(x,z,i);
   V p=V(x,y,z)*unit+Z*(117.f-d);
   float h=R.span(.081f,.322f)*(1-.21f*i);
   h*=.67f+.43f*noise(3*x,i*65);
   S.mesh(6,5,[&](float u,float v){
    float r=.216f*h*(1-v)*(.93f+.26f*noise(u*11+x*381,v*31));
    V q=p+V(cos(u*TAU)*r,h*(v-.119f),sin(u*TAU)*r)*unit;
    return Point{q,col(0x101728),V(x,y,float(i)),FIR};
   },true);
  }
 }
}
void migration(Stage&S,float t){
 V ink=col(0x191227);
 for(int i=0;i<5;i++){
  float h=sin(1.5f*t+i*.88f),p=t*10.53f+1.75f*i;
  float x=(t-3.36f)*3.794f-.933f*i;
  float y=-3.172f+.14f*h+.044f*i+.261f*cos(t*.831f);
  V center=V(x,y,14.f+1.97f*i);
  Axes R=Axes{}.turn(X,.27f*h).turn(Z,.08f*cos(1.5f*t+i*.88f)).turn(Y,-.392f);
  S.oval(center,V(.146f,.046f,.041f),ink,GEESE,R,17);
  V head=center+R(V(.222f,.021f,0));
  S.oval(head,V(.048f,.032f,.027f),ink,GEESE,R,13);
  S.pipe(5,6,[&](float u){
   V q=center+R(V(.083f+.141f*u,.023f*u+.011f*sin(PI*u),0));
   return Point{q,ink,.021f,GEESE};
  });
  for(float d:{-1.f,1.f}){
   float a=.69f*sin(p),b=.96f*sin(p-.914f)-.16f;
   V mid=V(.037f,.224f*sin(a),d*.224f*cos(a));
   V end=mid+V(-.123f,.211f*sin(b),d*.211f*cos(b));
   S.mesh(9,14,[&](float u,float v){
    V point=v<.5f?mid*(v*2):mix(mid,end,v*2-1);
    float chord=.134f*(1-v*v)+.042f*(1-u);
    V q=point+V((u-.5f)*chord,.014f*sin(PI*u),0);
    return Point{center+R(q),ink,q,GEESE};
   });
  }
 }
}
struct Dawn{
 float t;
 V sky(V d){
  float u=d.x*117,v=d.y*117;
  float sunlight=peak(u,6.3f,7.7f)*peak(v,1.84f,3.741f);
  float cloud=fbm(.217f*u-.063f*t,2.11f*v,4);
  return mix(col(0xffce8c),col(0xd8857a),ss(1,6,v+.224f*cloud))+V(.574f,.361f,.152f)*sunlight+V(.044f,.027f,.021f)*cloud;
 }
 V light(V p,V N,V E,Film a,float d)const{
  V c=a.c;
  float n=sat(dot(sun,N));
  if(a.tag==CLOTH)c=fabric(a.s,N,E,a.c.x>.5f,a.c.y);
  else if(a.tag==BURNER)c=V(8.66f,3.38f,.64f)*a.s.y*ss(.9f,0.f,a.s.x);
  else if(a.tag==RIDGE||a.tag==FIR){
   V q=a.s;
   float slopes=.48f+.43f*n+.13f*fbm(q.x*4.f,q.y*4.27f,3);
   c*=V(.58f,.54f,1.12f)*slopes;
  }else{
   if(a.tag==CANE)c*=.76f+.18f*sin(83.f*a.s.y+.784f*sin(57.f*a.s.x));
   c*=V(.134f,.167f,.32f)+gold*(1.69f*n);
  }
  if(control)return c;
  float u=-E.x*117.f,v=-E.y*117.f;
  float depth=max(0.f,d-113.f);
  float haze=1-expf(-depth*.00218f);
  V sky=mix(col(0x794468),col(0xffbc76),ss(223,879,d+.86f*u));
  float glow=peak(u,5.57f,8.21f);
  if(a.tag!=RIDGE&&a.tag!=FIR){
   float mist=ss(119.f,246.f,d);
   haze+=.168f*mist*(1-haze);
   sky+=V(.254f,.172f,.113f)*mist;
  }
  sky+=V(.653f,.389f,.167f)*glow*ss(231,995,d);
  if(a.tag==RIDGE||a.tag==FIR){
   float fog=fbm(.378f*u+t*.028f,2.41f*v,3);
   float layer=ss(-3.48f+a.s.z*1.061f,-6.55f+a.s.z*1.061f,v+fog*.341f);
   sky+=V(.079f,.041f,.038f)*layer+.011f*fog;
   haze+=.301f*layer*(1-haze);
  }
  return mix(c,sky,haze);
 }
};
void draw(int w,int h,int f){
 float t=f/24.f,x=t-3.04f;
 Stage S(w,h,2);
 S.aim(V(.619f*x,0,117.f),V(-.282f*x,.092f*sin(.821f*t),0),17.58f-.724f*ss(0,6,t));
 mountains(S);
 Balloon far(S,t,false),near(S,t,true);
 far.raise();near.raise();
 migration(S,t);
 Dawn sunup{t};
 S.resolve([&](int k,V p,V N,V E,Film a){return sunup.light(p,N,E,a,S.z[k]);},[&](V d){return sunup.sky(d);});
 S.print(123.f,2.61f,3,.079f,.009f,.466f).write();
}
int main(int argc,char**argv){
 if(argc!=6)return 1;
 initNoise();
 int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),count=atoi(argv[5]);
 for(int i=0;i<count;++i)draw(w,h,f+i);
}
