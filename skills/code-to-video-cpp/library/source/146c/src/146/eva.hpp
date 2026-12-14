#pragma once
#include "film.hpp"
struct Walker{
 Frame &b;float t;
 V orange=V(1.163f,.095f,.007f),white=V(.797f,.826f,.731f),seal=V(.012f,.017f,.023f),steel=V(.158f,.202f,.211f);
 V key=norm(V(-.748f,1,.787f));
 V shade(V c,V p,V n,float shine=.037f){
  if(b.shadow)return .018f;
  V v=norm(p-b.eye),r=refl(v,n);
  float lambert=1.76f*sat(dot(key,n)),edge=powf(sat(1+dot(n,v)),3.f);
  V diffuse=V(.214f,.231f,.263f)+V(1,.871,.721)*lambert+V(.216,.521,.837)*sat(n.x-.22f*n.y);
  float shine1=powf(sat(dot(r,key)),33)*11+powf(sat(dot(r,norm(V(1,.71,-.8)))),14)*3;
  return c*diffuse*(.87f+.18f*noise3(p*117))+(V(.48f,.81f,1.1f)*edge*.193f+V(.934f,.911f,.843f)*(shine1*shine));
 }
 void ball(V p,V e,V c,float shine=.043f){
  b.ball(p,X*e.x,Y*e.y,Z*e.z,[&](V q,V n){return shade(c,q,n,shine);},31,22);
 }
 void band(V a,V w,float r,float width,V c){
  b.tube(a-w*width,a+w*width,r,r,[&](V p,V n,float f){return shade(c,p,n,.117f);},41);
 }
 void accordion(V a,V e,float ra,float re,V c,float cycles){
  V w=norm(e-a),u=norm(cross(w,Z)),v=cross(w,u);
  b.mesh(43,69,[&](float x,float y){
   float h=x*TAU;
   V d=u*cosf(h)+v*sinf(h);
   float phase=TAU*y*cycles+.83f*sinf(2*h+8*y)+.84f*sinf(4*h-13*y);
   float f=sinf(phase),r=mix(ra,re,y)*(.982f+.042f*f+.069f*sinf(PI*y)-.023f*bump(12*sinf(h)));
   V n=norm(d-w*(.325f*cosf(phase)));
   V p=mix(a,e,y)+d*r;
   return b.pt(p,shade(c*(.84f+.16f*f),p,n));
  });
 }
 void boots(float k,V p){
  V o=p-Y*.086f;
  for(int i=0;i<2;i++){
   float h=.014f+.027f*i;
   b.box(o+Y*h+Z*.049f,{.096f,.014f,.158f},i?steel:seal);
  }
  for(int j=0;j<7;j++)b.box(o+V(0,.019f,j*.042f-.07f),V(.099f,.019f,.011f),seal);
  ball(o+V(0,.084f,.072f),{.11f,.067f,.163f},white*.59f);
  ball(p+Y*.038f,{.104f,.097f,.108f},white);
  b.box(p+V(0,.008f,-.092f),V(.079,.031,.012),seal);
  b.box(p+V(.017f*k,.016f,-.105f),V(.049f,.007f,.001f),V(1.731f,.169f,.023f));
 }
 void pack(V p){
  b.box(p+Z*.012f,V(.178,.283,.113),seal);
  b.box(p,V(.197,.249,.112),steel);
  b.box(p-Z*.044f,V(.173,.267,.095),white*.29f);
  b.box(p-Z*.047f,V(.188,.253,.096),V(.067,.094,.129));
  for(int i=0;i<3;i++){
   V q=p+V(0,.189f-i*.171f,-.137f);
   b.box(q,V(.163,.066,.014f),white*(i==1?.241f:.51f));
   for(float side:{-1.f,1.f})for(float y:{-1.f,1.f}){
    ball(q+V(.151f*side,y*.057f,-.014f),V(.006),steel,.18f);
   }
   if(i==0){
    for(int j=0;j<6;j++)b.box(q+V(-.033f,.041f-j*.015f,-.016f),V(.089,.004,.003),seal);
    b.box(q+V(.097f,0,-.016f),V(.033,.043,.003),seal);
    b.box(q+V(.097f,.023f,-.02f),V(.024,.006,.001),V(.04f,2.18f,2.67f));
   }else if(i==1){
    b.box(q-Z*.016f,V(.117,.035,.003),seal);
    b.box(q-Z*.02f,V(.046,.036,.002f),steel*.57f);
   }else for(int j=0;j<4;j++){
    V q1=q+V(-.104f+.068f*j,0,-.015f);
    ball(q1,V(.021f),seal,.38f);
    ball(q1-Z*.01f,V(.014f),j==1?orange:steel,.31f);
   }
  }
  for(int i=0;i<12;i++){
   V a=p+V(-.105f+.019f*i,.018f,-.162f);
   b.box(a,V(.006f,.023f,.002f),i<3?orange*.77f:V(.221f,.29f,.34f));
  }
  for(int k:{-1,1}){
   V q=p+X*(k*.171f)-Z*.087f;
   for(float h:{-.248f,.249f})b.box(q+Y*h,V(.014,.021,.051),steel);
   b.tube(q-Y*.21f,q+Y*.213f,.027f,.027f,[&](V p,V n,float f){return shade(steel,p,n,.21f);},17);
   b.box(q+Y*.13f+Z*.094f,V(.045,.053,.021),white*.552f);
   if(k==1)b.line(q+Y*.21f,q+Y*.39f,.0041f,V(.184f,.217f,.22f));
  }
 }
 void helmet(V p,float tilt){
  V u=X.ry(tilt),v=Y.rx(.138f).ry(tilt),w=cross(u,v);
  V centre=p+Y*.216f;
  band(p,Y,.171f,.043f,seal);
  band(p+Y*.026f,Y,.173f,.013f,steel);
  b.ball(centre,u*.187f,v*.197f,w*.194f,[&](V q,V n){
   float h=dot(n,w),side=dot(n,u),f=dot(n,v);
   V col=white;
   if(h>.217f&&fabsf(f)<.791f)col=V(.011,.009,.004);
   if(fabsf(side)>.691f&&f>.16f&&f<.247f)col=steel;
   if(side<-.774f&&fabsf(f)<.081f)col=orange;
   if(f<-.573f&&f>-.647f)col=steel;
   if(fabsf(side)<.096f&&f>.46f)col=orange;
   V c=shade(col,q,n,.31f);
   if(h>.217f&&fabsf(f)<.791f){
    V r=refl(norm(q-b.eye),n);
    c+=V(1.44f,.518f,.118f)*S(.48f,.961f,r.z);
   }
   return c;
  },121,78);
  for(int side:{-1,1}){
   V c=centre+u*(side*.187f);
   for(int j=0;j<3;j++)b.ball(c+u*(.009f*side*j),u*.017f,v*(.072f-.015f*j),w*(.072f-.015f*j),[&](V p,V n){return shade(j==0?seal:j==1?white:steel,p,n,.126f);},25,21);
  }
  b.ball(centre-w*.177f+v*.008f,u*.093f,v*.044f,w*.023f,[&](V p,V n){return shade(white*.79f,p,n,.204f);},37,18);
 }
 void suit(){
  float turn=S(.71f,2.67f,t),weight=S(1.57f,4.037f,t);
  float lean=.025f*weight+.003f*sinf(1.44f*t);
  V pelvis={lean,.90f,.021f};
  V breast={lean*1.31f,1.316f+.0041f*sinf(2.11f*t),.039f-.026f*turn};
  ball(pelvis+Y*.053f,V(.242,.164,.192),orange);
  ball(breast-Y*.114f,V(.242,.324,.185),orange);
  band(pelvis+Y*.1f,Y,.237f,.042f,seal);
  for(float k:{-1.f,1.f}){
   V root=pelvis+X*(.12f*k);
   V knee=V(.154f*k+lean*.53f,.514f,.073f),foot=V(.209f*k,.086f,k*.061f);
   V w=norm(knee-foot),w1=norm(root-knee);
   boots(k,foot);
   accordion(foot+w*.081f,knee,.089f,.107f,orange,7.018f);
   accordion(knee,root+Y*.04f,.11f,.119f,orange,7);
   band(foot+w*.136f,w,.111f,.031f,white);
   band(foot+w*.181f,w,.11f,.012f,seal);
   band(foot+w*.228f,w,.11f,.009f,white);
   ball(knee,V(.111,.113,.121),seal);
   for(int j=0;j<3;j++)band(knee+w*(.036f*(j-1)),w,.118f,.011f,steel);
   band(knee+w1*.098f,w1,.122f,.017f,white);
   V pocket=mix(knee,root,.66f)+X*(k*.083f);
   b.box(pocket,V(.046,.086,.101),orange*.68f);
   b.box(pocket+Y*.059f,V(.052,.021,.117),white*.462f);
   V shoulder=breast+V(.239f*k,.017f,-.027f*k*turn);
   V elbow=shoulder+V(.088f*k,-.279f,-.042f);
   V wrist=elbow+V(k*(.027f+.016f*sinf(t*1.52f+k)),-.231f,.091f+.071f*turn);
   V upper=norm(elbow-shoulder),lower=norm(wrist-elbow);
   ball(shoulder,V(.126f,.134f,.124f),orange);
   accordion(shoulder,elbow,.104f,.086f,orange,5);
   band(shoulder+upper*.105f,upper,.124f,.027f,white);
   band(shoulder+upper*.141f,upper,.121f,.008f,seal);
   accordion(elbow,wrist,.088f,.072f,orange,4.8f);
   ball(elbow,V(.097f,.086f,.092f),seal);
   for(int j=0;j<3;j++)band(elbow+lower*(.037f*(j-1)),lower,.094f,.011f,steel);
   band(wrist-lower*.043f,lower,.089f,.032f,white);
   band(wrist,lower,.087f,.016f,seal);
   V palm=wrist+lower*.07f;
   ball(palm,V(.061,.09,.066),white);
   ball(palm+V(-.056f*k,-.024f,.047f),V(.027,.049,.029),white*.83f);
   for(int i=0;i<4;i++){
    V toe=palm+V(-.008f*k,-.067f-.01f*sinf(i),.03f-i*.022f);
    ball(toe,V(.035f,.051f,.017f),white*.787f);
    ball(toe-Y*.031f-X*(.009f*k),V(.031f,.027f,.016f),seal);
   }
  }
  helmet(breast+Y*.14f,.02f+.607f*turn+.024f*sinf(t*1.54f));
  pack(breast+V(0,-.096f,-.203f));
  V port=breast+V(-.111f,-.31f,-.353f),previous=port;
  for(int i=1;i<=156;i++){
   float v=i/156.f;
   V a=bez(port,port+V(-.316f,.061f,-.117f),V(-.422f,.023f,-.821f),v);
   a.y-=.264f*sq(sinf(v*PI))*(.92f+.043f*sinf(t*2.76f));
   a.x+=.038f*sinf(PI*v)*sinf(1.371f*t);
   a.x-=.09f*v*v*v;
   a.y=max(.023f,a.y);
   b.tube(previous,a,.0175f,.0175f,[&](V p,V n,float){return shade(i%4==0?steel:white*.537f,p,n,.13f);},9);
   previous=a;
  }
  for(int i=1;i<=194;i++){
   float v=i/194.f;
   V a={-.512f-.137f*sinf(v*12.17f)+.566f*(1-cosf(v*7.14f)),.023f,-.821f-5.48f*v};
   b.tube(previous,a,.0179f,.0179f,[&](V p,V n,float){return shade(white*.601f,p,n,.11f);},9);
   previous=a;
  }
 }
};
