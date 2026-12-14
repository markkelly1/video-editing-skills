#pragma once
#include "heron.hpp"
void Bird::leg(int sign){
 float side=sign;
 V A=root+V(.021f,0,side*.033f).rz(pitch);
 float release=62.f+2.3f*side;
 float back=S(release,release+46,f),last=S(release+11,release+55,f);
 V fixed={side*.046f,-.018f,side*.039f};
 float swing=(1.40f-side*.07f)*back-.136f*(1-back);
 V free=A+V(-.38f*sinf(swing),-.38f*cosf(swing),side*.018f);
 V foot=mix(fixed,free,S(release,release+28,f));
 // Two links between the feathered thigh and the joint at the surface.
 float L=.193f,M=.198f;
 V unit=norm(foot-A);float d=min(L+M-.000015f,len(foot-A));foot=A+unit*d;
 float l=(L*L-M*M+d*d)/(2*d);
 V heel=A+unit*l+norm(cross(Z,-unit))*sqrtf(max(.0f,L*L-l*l));
 V skirt=mix(A,heel,.39f);
 V axis=norm(heel-A),ortho=cross(axis,Z);
 oval(mix(A,skirt,.56f),ortho*.026f,axis*.058f,Z*.023f,.97f);
 V dark=mix(A,heel,.314f);
 staff(dark,heel,.0065f,.0057f,.016f);
 staff(heel,foot,.0063f,.0041f,.012f);
 oval(heel,X*.0073f,Y*.0091f,Z*.0071f,.026f,12,9);
 bead(foot,.0059f,.061f);
 for(int i=0;i<15;i++){
  float u=.014f+i*.056f;
  staff(mix(heel,foot,u),mix(heel,foot,u+.0084f),.00632f-.0021f*u,.00634f-.0021f*u,.042f);
 }
 float curl=2.96f*S(release-1,release+34,f);
 for(int i=-1;i<=2;i++){
  float angle=i==2?PI:i*.76f*(1-.68f*last);
  float reach=i==2?.043f:i==0?.087f:.068f;
  V q=foot;
  for(int j=0;j<5;j++){
   float a=-curl-.54f*back*(j*.23f);
   V p=q+V(cosf(angle),-.045f-.091f*j/5.f,sinf(angle)).rz(a)*(reach*.197f);
   staff(q,p,.00292f-j*.00034f,.00274f-j*.00034f,j==4?.02f:.146f);
   q=p;
  }
 }
}
void Bird::wing(int sign){
 float side=sign,k=f+side*1.29f;
 float open=S(23,65,k),wristOpen=S(34,66,k),spread=S(39,71,k);
 float h=blade(k+5,sign),u=blade(k+1,sign),v=blade(k-5,sign);
 auto span=[&](float angle){return V(0,sinf(angle),side*cosf(angle));};
 auto bone=[&](float yaw,float lift){return X*cosf(yaw)+span(lift)*sinf(yaw);};
 auto normal=[&](float angle){return V(0,cosf(angle),-side*sinf(angle));};
 V A=root+V(.091f,.031f,side*.047f).rz(pitch);
 V B=A+bone(mix(2.886f,2.282f,open),h)*.168f;
 V C=B+bone(mix(.17f,1.151f,wristOpen),u)*.193f;
 float wrist=mix(2.996f,1.93f,spread);
 V D=C+bone(wrist,v)*.151f;
 V top=normal(u);
 auto contour=[&](V a,V b,float t){
  V n=norm(b-a),z=norm(cross(n,top)),y=norm(cross(z,n));
  oval(mix(a,b,.5f),n*(len(b-a)*.568f),y*t,z*t,.916f,25,12);
 };
 contour(A,B,.012f);contour(B,C,.011f);contour(C,D,.0071f);
 // A flexible patagium connects the leading edge to the wrist.
 r.mesh(31,14,[&](float x,float y){
   V lead=mix(A,C,x)+top*(.034f*sinf(PI*x));
   V rear=mix(mix(A,B,x),mix(B,C,x),x)-X*.09f*sinf(PI*x);
   V p=mix(lead,rear,y)+top*(.018f*sinf(PI*y)*sinf(PI*x));
   return r.pt(p,V(.49f+.28f*(1-y)));
 });
 // Primaries grow from the hand. Outer shafts lag the wrist and fan apart at full stretch.
 for(int j=0;j<11;j++){
  float s=j*.1f;
  V start=mix(C,D,.16f+.84f*s);
  float lag=blade(k-7.f-s*4.f,sign);
  float az=mix(3.18f+.102f*s,3.08f-1.494f*s+.038f*sinf(j*74.23f),spread);
  float length=.197f+.065f*sinf(PI*s*.941f)-.014f*s-.024f*(1-spread);
  V rad=bone(az,lag);
  V to=start+rad*length+normal(lag)*(.016f*sinf(j*7.83f+k*.137f)*spread-.043f*(1-spread));
  V across=norm((-X*sinf(az)+span(lag)*cosf(az))*spread+Y*(1-spread));
  V centre=mix(start,to,.51f)+X*.009f+normal(lag)*(.037f+.008f*sinf(j*17.41f));
  plume(start,centre,to,across,.033f+.0041f*sinf(j*11.7f),.0066f,1+.086f*cosf(j*9.43f),j+12,29,11);
  for(int n=0;n<3;n++){
   float a=.71f-.19f*n;
   V base=start-X*.007f+normal(v)*(.008f+n*.0051f);
   V tip=mix(base,to,a)+normal(lag)*(.01f+.0061f*n);
   plume(base,mix(base,tip,.43f)+normal(lag)*.026f,tip,across,.024f-.0021f*n,.0061f,.936f+.039f*n,j*19+n,17,9);
  }
 }
 for(int j=0;j<18;j++){
  float s=j/17.f;
  V start=mix(B,C,s);
  float lag=blade(k-4.f-2*s,sign);
  float az=mix(3.053f,mix(3.108f,2.879f,s),wristOpen);
  V dir=bone(az,lag);
  float l=.133f+.111f*s;
  V tip=start+dir*l+normal(u)*(-.036f*(1-wristOpen)-.029f*s+.006f*sinf(3.31f*j));
  V across=norm(span(u)*wristOpen+Y*(1-wristOpen));
  plume(start,mix(start,tip,.52f)+top*.044f,tip,across,.029f,.0059f,.995f+.067f*sinf(j*12.2f),j+48,22,10);
  // Several overlapping ranks of coverts bury the changing elbow angle.
  for(int row=0;row<4;row++){
   float t=.78f-row*.143f;
   V a=start+top*(.011f+.005f*row);
   V c=mix(start,tip,t)+top*(.025f+.009f*row);
   plume(a,mix(a,c,.48f)+top*.022f,c,across,.022f-.0019f*row,.0044f,.89f+.066f*cosf(j*12.13f+row),j*37+row,15,8);
  }
 }
 // The underwing lining turns with each bone. Its short feathers wrap the leading edge.
 for(int half=0;half<3;half++){
  V x=half==0?A:half==1?B:C,y=half==0?B:half==1?C:D;
  V d=norm(y-x),normalNow=half==0?normal(h):half==1?normal(u):normal(v);
  V aft=norm(cross(d,normalNow));if(dot(aft,X)>0)aft=-aft;
  for(int j=0;j<18;j++){
   float t=j/17.f;
   V p=mix(x,y,t);
   for(int face:{-1,1})for(int rank=0;rank<3;rank++){
    float len=(.043f+.023f*rank+.006f*cosf(j*11.4f))*(half==0?.67f:1);
    V drift=normalNow*(face*(.008f+.0041f*sinf(t*PI)));
    V rootCover=p+aft*(rank*.009f-.002f);
    V tip=rootCover+aft*(len*.57f)+drift+d*(.019f-.008f*rank);
    plume(rootCover,mix(rootCover,tip,.4f)+drift*1.39f,tip,d,.0184f,.0031f,.981f+.068f*sinf(j*43.91f+rank),j*13+rank,14,6);
   }
  }
 }
 // Scapular feathers follow the shoulder and tie the root to the back.
 for(int i=0;i<26;i++){
  float t=i/25.f;
  V p=mix(A,B,t)+V(0,.012f,0);
  V q=p+V(-.105f-.068f*t,.007f,.0f)+span(h)*.042f;
  plume(p,mix(p,q,.4f)+normal(h)*.042f,q,span(h),.022f,.005f,.991f+.083f*sinf(76.76f*i),i*27,16,9);
 }
 // Slender flank coverts ride over the folded primaries. The shoulder carries them out on the lift.
 float folded=1-S(32,53,k);
 if(folded>.001f){
  auto surface=[&](float u,float v){
   float taper=powf(max(.00001f,sinf(PI*powf(u,.786f))),.71f);
   float off=(.061f+.127f*taper*sqrtf(max(0.f,1-v*v)))*(.95f+.079f*u);
   V q=root+V(.152f-u*.462f,.019f+.014f*u+.069f*taper*v,side*off).rz(pitch);
   V soft=mix(A,B,u)+Z*.017f*side;
   return mix(soft,q,folded);
  };
  r.mesh(74,32,[&](float u,float v){
   float y=v*2-1;
   V p=surface(u,y);
   V n=norm(V(cosf(PI*u)*.37f,y,side*.44f));
   return r.pt(p,V(white(p,n)*.989f));
  });
  for(int i=0;i<18;i++)for(int j=0;j<7;j++){
   float u=.071f+.086f*j+.018f*cosf(27.17f*i);
   float v=(i-8.5f)/10.1f;
   V p=surface(u,v),q=surface(u+.309f,v*.98f-.089f),b=surface(u+.171f,v);
   plume(p,b+Z*(.022f*side*folded),q,Y,.0111f*folded,.0026f,.943f+.088f*v+.039f*cosf(i*7.83f+11.18f*j),17*i-j,18,7);
  }
 }
 // Veil the patagium and shoulder in fine white down.
 for(int i=0;i<23;i++){
  float t=(i+.5f)/23;
  V start=mix(A,C,t)+top*(.023f*sinf(PI*t));
  V q=start+span(u)*.051f-X*(.08f+.043f*sinf(PI*t));
  plume(start,mix(start,q,.46f)+top*.014f,q,span(u),.018f,.003f,1.03f+.046f*cosf(21.f*i),i*11,16,8);
 }
}
