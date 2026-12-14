// Little egret. Metres, +x towards bill, y up. Camera sees the left wing.
#pragma once
#include "film.hpp"

template<class T>T cat(T a,T b,T c,T d,float u){
 return b+(c-a+(a*2.f-b*5.f+c*4.f-d+(b*3.f-a-c*3.f+d)*u)*u)*(.5f*u);
}
template<class T>T spline(const vector<T>&q,float u){
 u=sat(u)*(q.size()-1);int k=min((int)u,int(q.size())-2);
 return cat(q[max(0,k-1)],q[k],q[k+1],q[min((int)q.size()-1,k+2)],u-k);
}
struct Pose {
 float f,fold,crouch,out,flight,pitch,watch;
 V root,neck,head;
 Pose(float frame):f(frame){
  crouch=S(17,49,f)*(1-S(49,68,f)); out=S(22,64,f);fold=1-out;
  flight=S(61,103,f);watch=.21f*S(2,22,f)+.44f*crouch;
  float x=.023f*S(22,56,f)+.0118f*max(0.f,f-57.f)*S(57,85,f);
  float y=.36f+.005f*sinf(f*.083f)-.084f*crouch+.335f*S(60,105,f)+.153f*S(103,149,f);
  root={x,y,0};
  pitch=-.064f*fold+.143f*S(39,71,f)-.171f*S(73,109,f)+.03f*sinf(f*.097f);
  neck=root+V(.119f,.023f,0).rz(pitch);
  head=neck+V(.056f+.071f*watch+.021f*flight,.303f-.194f*watch-.101f*flight,0);
 }
 float blade(float frame,int side)const{
  float g=frame+side*1.17f;
  return -.04f+1.24f*S(21,61,g)-1.77f*S(64,98,g)+1.57f*S(98,136,g)-.18f*S(136,153,g);
 }
};
struct Bird: Pose{
 Frame &r;
 Bird(Frame &r,float f):Pose(f),r(r){}
 float white(V p,V n,float value=1)const{
  float facing=max(0.f,dot(n,norm(r.eye-p))),key=dot(n,{-.46,.821,-.339});
  float wash=.586f+.239f*key+.062f*n.y+.14f*powf(1-sat(facing),2.0f);
  return clamp(wash*value,.118f,1.09f);
 }
 void oval(V p,V a,V b,V c,float paint,int n=20,int m=13){
  r.ball(p,a,b,c,[&](V w,V n){
   float g=paint<.1f?paint*(.87f+.27f*n.y):white(w,n)*paint;
   return V(g);
  },n,m);
 }
 void bead(V p,float radius,float tone){
  oval(p,X*radius,Y*radius,Z*radius,tone,14,10);
 }
 void staff(V p,V q,float rad,float end,float tone){
  r.tube(p,q,rad,end,[&](V w,V n,float u){
   float nDot=max(0.f,dot(n,{-0.47,.719,-.54}));
   return V(tone*(.46f+1.33f*nDot)+.012f*sq(sq(nDot)));
  },13);
 }
 // Smooth changing cross-sections along a non-planar centreline.
 void loft(vector<V> P,vector<float> U,vector<float> W,float coat,int n=74,int m=48){
  r.mesh(m,n,[&](float v,float u){
   V p=spline(P,u),d=norm(spline(P,u+.004f)-spline(P,u-.004f));
   V B=norm(cross(Z,d)),N=norm(cross(d,B));
   float y=spline(U,u),z=spline(W,u);
   float b=cosf(TAU*v),c=sinf(TAU*v);
   V q=B*(b*y)+N*(c*z);
   float tilt=(spline(U,u+.004f)-spline(U,u-.004f))/max(.000001f,len(spline(P,u+.004f)-spline(P,u-.004f)));
   V normal=norm(B*(b*z)+N*(c*y)-d*(tilt*.5f*(y+z)));
   float amount=.979f+.052f*n2(u*18,cosf(TAU*v)*34);
   float colour=white(p+q,normal,coat*amount);
   if(coat<.1f)colour=coat*(.52f+.65f*max(.0f,normal.y)+.18f*cosf(TAU*v));
   return r.pt(p+q,V(colour));
  });
 }
 // A vane has two curved webs wrapping the shaft. Each narrows independently at the tip.
 void plume(V A,V B,V C,V side,float width,float depth,float value,int id,int steps=15,int bars=7){
  V axis=norm(C-A),w=norm(side-axis*dot(axis,side)),n=norm(cross(axis,w));
  float facing=clamp(6.4f*dot(n,norm(r.eye-B)),-1.f,1.f);
  auto centre=[&](float u){return mix(mix(A,B,u),mix(B,C,u),u);};
  auto sample=[&](float v,float u){
   float s=2*v-1,dist=fabsf(s);
   float h=powf(max(0.f,sinf(PI*u)),.48f)*(1.128f-.11f*u);
   float serration=.987f+.026f*sinf(83.f*u+id);
   float split=.19f*bump((u-.79f-.11f*sinf(id*98.76f))*66.f);
   float breadth=width*h*(serration-split)*(1.f+.13f*s);
   V p=centre(u)+w*(breadth*s)+n*(depth*h*(1-s*s));
   V N=norm(n+w*(s*.41f)+axis*(.112f*cosf(PI*u)))*facing;
   float diff=.563f+.212f*dot(N,{-.38f,.827f,-.394f})+.059f*dot(N,Y);
   float transmitted=.126f*(.4f+.6f*h);
   float colour=(diff+transmitted+.023f*sq(s))*(.927f+.092f*S(0,.46f,u))*(1-.071f*S(.77f,1,dist));
   colour=(colour+.024f*sinf(u*97.f-dist*2.f+id))*value;
   return r.pt(p,V(clamp(colour,.161f,1.079f)));
  };
  r.mesh(bars,steps,sample);
  V prev;
  for(int i=0;i<=steps;i++){
   float u=i*.96f/steps;
   V p=centre(u)+n*(depth*powf(max(0.f,sinf(PI*u)),.44f)*(.95f+.24f*u)+.00011f);
   if(i)r.line(prev,p,width*.018f*(1-.74f*u),V(.777f*value));
   prev=p;
  }
 }
 void torso(){
  auto b=[&](float x,float y,float z=0){return root+V{x,y,z}.rz(pitch);};
  for(int i=-6;i<=6;i++){
   float h=i/6.f;
   plume(b(-.109,.039,h*.014),b(-.231,.077,h*.047),b(-.306+.038*h*h,.047f-.036f*h*h,h*.052),Z,.0165f,.003f,.987f+.0091f*i,i,19,8);
  }
  // The head stays level while the elbow of the neck folds back towards the shoulders.
  vector<V> spine={b(-.251f,.023f),b(-.187f,.026f),b(-.103f,.012f),b(-.021f,.002f),b(.041f,.003f),b(.091f,.011f),
    neck+V(.013,.012f,0),neck+V(.029,.048f,0),mix(neck,head,.33f)+V(.003f,.002f,0),
    mix(neck,head,.56f)-V(.061f-.021f*watch,0,0),mix(neck,head,.81f)-V(.064f,0,0),head-V(.029,.009,0),head};
  vector<float> width={.001f,.038f,.069f,.084f,.086f,.074f,.053f,.039f,.027f,.021f,.022f,.028f,.024f};
  vector<float> deep={.001f,.038f,.067f,.081f,.076f,.064f,.047f,.033f,.027f,.023f,.022f,.026f,.022f};
  loft(spine,width,deep,1.01f,186,68);
  // The direction of each tuft follows the local tangent of the changing spine.
  RNG g{426};
  for(int i=0;i<24320;i++){
   float u=g(.036f,.96f),v=g(0,TAU);
   float L=g(.005f,.024f)*(1-.53f*S(.49f,.745f,u));
   V p=spline(spine,u),dir=norm(spline(spine,u+.001f)-spline(spine,u-.001f)),N=norm(cross(Z,dir));
   float y=spline(width,u),z=spline(deep,u),a=cosf(v),b=sinf(v);
   float tilt=(spline(width,u+.001f)-spline(width,u-.001f))/max(.0001f,len(spline(spine,u+.001f)-spline(spine,u-.001f)));
   V base=p+N*(a*y)+Z*(b*z);
   V normal=norm(N*(a*z)+Z*(b*y)-dir*(tilt*.5f*(y+z)));
   V axis=norm(dir-normal*dot(dir,normal));
   float value=white(base,normal,g(.84f,1.14f));
   V mid=base-axis*(L*.38f)+normal*L*.137f;
   V tip=base-axis*L+normal*g(.00041f,.00261f)+V(0,-.0007f,.00013f);
   float thick=g(.000131f,.00065f);
   r.line(base,mid,thick,V(value));
   r.line(mid,tip,.65f*thick,V(value*1.04f));
  }
  for(int j=0;j<93;j++){
   float z=g(-.028,.028),x=sqrtf(.00168f-z*z);
   V q=neck+V(.019f+x,.037f,z);
   float len=g(.042f,.105f),bend=g(.019f,.057f),v=g(.45f,.84f);
   V a=q,b=q+V(.027f,-len*.29f,0),c=q+V(-bend,-len,.006f*sinf(9*j+.081f*f));
   for(int k=1;k<=11;k++){
    float u=k/11.f;
    V p=mix(mix(a,b,u),mix(b,c,u),u);
    r.line(q,p,.00047f*(1-.78f*u),V(v));q=p;
   }
  }
 }
 void face(){
  float angle=-.081f-.615f*watch+.102f*flight;
  auto pt=[&](float x,float y,float z=0){return head+V(x,y,z).rz(angle);};
  V D=X.rz(angle),U=Y.rz(angle);
  loft({pt(-.059,.004),pt(-.034,.004),pt(-.001,.004),pt(.027,.001),pt(.047,-.006)},
       {.001,.03,.035,.027,.009},{.001,.028,.029,.022,.008},1.11f,49,42);
  // Two mandibles with slightly different tapers and a thin dark commissure.
  loft({pt(.007,-.004),pt(.041,-.004),pt(.117,-.006),pt(.171,-.013)}, {.012f,.0085f,.0043f,.00041f},{.021f,.014f,.004f,.0001f},.018f,28,24);
  loft({pt(.014,-.017),pt(.053,-.016),pt(.111,-.013),pt(.168,-.013)}, {.0061f,.0054f,.0038f,.0001f},{.014f,.0089f,.0041f,.0001f},.046f,28,24);
  for(int side:{-1,1}){
   float sign=side;
   V eye=pt(.0105f,.003f,.027f*sign);
   r.tri(pt(.008f,.004f,.0275f*sign),pt(.042f,.0061f,.018f*sign),pt(.042f,-.014f,.019f*sign),V(.136f));
   r.tri(pt(.008f,.004f,.0275f*sign),pt(.009f,-.003f,.028f*sign),pt(.042f,-.014f,.019f*sign),V(.136f));
   oval(eye,D*.0081f,U*.0074f,Z*.0046f,.013f);
   oval(eye+Z*(sign*.00318f),D*.0068f,U*.0063f,Z*.00251f,.59f);
   oval(eye+Z*(sign*.00516f)+D*.00098f,D*.00393f,U*.00411f,Z*.0018f,.0013f);
   bead(eye+D*.002f+U*.0024f+Z*(sign*.0068f),.00136f,1.62f);
   oval(pt(.057,.0002f,.0096f*sign),D*.006f,U*.0013f,Z*.0007f,.0013f);
   r.line(pt(.021f,-.012f,.015f*sign),pt(.161f,-.013f,.001f*sign),.00082f,V(.001f));
  }
  for(int n=0;n<3;n++){
   V q=pt(-.024f,.027f,n*.004f);
   float length=.116f+n*.016f;
   for(int i=1;i<=19;i++){
    float u=i/19.f;
    V p=pt(-.026f-u*length,.028f+.003f*sinf(PI*u)-u*u*(.047f+.01f*sinf(.08f*f+n*1.95f)),n*.004f+.004f*u*sinf(3*u+.073f*f));
    r.line(q,p,.00166f*(1-.92f*u),V(.618f+.117f*n));q=p;
   }
  }
 }
 void leg(int sign);
 void wing(int sign);
 void draw(){torso();for(int s:{-1,1}){leg(s);wing(s);}face();}
};
