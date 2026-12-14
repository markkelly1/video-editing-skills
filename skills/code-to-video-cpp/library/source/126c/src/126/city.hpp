// Rain over the tram junction. Metres, linear scene colours, plus z down the street.
#pragma once
#include "film.hpp"

constexpr V fire{1,.37,.08}, amber{1,.62,.24}, blue{.19,.61,.86}, snow{.68,.91,1}, aqua{.05,1,.82}, cherry{1,.027,.013}, ink{.002,.004,.006};
constexpr float radius=18.5f, railZ=25, railX=1.57f, gauge=1.435f, eyeY=.63f, horiz=.534f, lens=.796f;
struct Axis{
 V o={},x=X,y=Y,z=Z;
 V d(V a)const{return x*a.x+y*a.y+z*a.z;}
 V p(V a)const{return o+d(a);}
 V p(float i,float j,float k)const{return o+x*i+y*j+z*k;}
 V inv(V a)const{a=a-o;return {dot(x,a),dot(y,a),dot(z,a)};}
};
Axis track(float s){
 float t=min(s/radius,0.f);
 return {{railX+radius*(cosf(t)-1),0,railZ+radius*sinf(t)+max(0.f,s)},X.ry(-t),Y,Z.ry(-t)};
}
struct Lamp{V p,c;float rad;};
struct Set{
 Frame &r; Axis a;
 vector<Lamp> lamps;
 Set(Frame &r):r(r){}
 V light(V p,V n,V base,float gloss=0) const {
  V d=norm(r.eye-p),m=refl(-d,n);
  V env=V(.065,.117,.175)*(.52+.47*n.y)+V(.013,.013,.02);
  float cx=.5f-.48f*n.x;
  env+=mix(V(.064,.016,.007),V(.003,.089,.097),cx)*(.85f+.65f*sinf(p.z*1.6f));
  V hilite{};
  for(auto &l:lamps){
   V u=l.p-p;
   float D=dot(u,u); if(D>240) continue;
   float s=1/(D+l.rad*l.rad),N=dot(n,u)*sqrtf(s);
   env+=l.c*(s*(max(0.f,N)+.047f));
   if(gloss>0){
    float hd=max(0.f,dot(m,u)*sqrtf(1/(D+.001f)));
    float h=1-hd;
    hilite+=l.c*(gloss*.125f*s/sq(1+45*h));
   }
  }
  float fres=.1f+.9f*f5(1-fabsf(dot(d,n)));
  if(gloss>0)hilite+=blue*(gloss*fres*(.18f+.25f*S(.05,.26,m.y)));
  return base*env+hilite;
 }
 void box(V p,V e,V c,float k=.64){
  p=a.p(p);V x=a.x*e.x*.5f,y=a.y*e.y*.5f,z=a.z*e.z*.5f;
  r.face(p+x,y,z,c*k);r.face(p-x,y,z,c*k);
  r.face(p+y,x,z,c*1.26f);r.face(p-y,x,z,c*.33f);
  r.face(p+z,x,y,c);r.face(p-z,x,y,c);
 }
 void block(V p,V e,V c,float gloss=.04){
  V w=a.p(p);
  for(int i=0;i<3;i++){
   V n=a.d(i==0?X:i==1?Y:Z);
   n*=dot(r.eye-w,n)>0?1:-1;
   V o=w+n*(e[i]*.5f);
   V x=i==0?a.z*e.z:a.x*e.x,y=i==1?a.z*e.z:a.y*e.y;
   r.face(o,x*.5f,y*.5f,light(o,n,c,gloss));
  }
 }
 void rod(V p,V q,float rad,V c,int seg=7){
  p=a.p(p);q=a.p(q);
  r.tube(p,q,rad,rad,[&](V w,V n,float f){return c*(.76f+.33f*n.y+.17f*n.x);},seg);
 }
 void wire(V p,V q,float rad,V c){r.line(a.p(p),a.p(q),rad,c);}
 void orb(V p,V e,V c,int seg=10){
  r.ball(a.p(p),a.x*e.x,a.y*e.y,a.z*e.z,[&](V,V n){return c*(.95f+.17f*n.y);},seg,seg/2+1);
 }
 // Dimensioned translucent tubing, mounted off the face of each projecting blade.
 void letter(char symbol,V p,float h,V c) {
  if(symbol=='A'){
   V peak=p+Y*(.491f*h);
   wire(p+V(-.354f,-.5f,0)*h,peak,.054f*h,c);
   wire(peak,p+V(.354f,-.5f,0)*h,.054f*h,c);
   wire(p+V(-.239f,-.138f,0)*h,p+V(.239f,-.138f,0)*h,.047f*h,c);
   return;
  }
  const char *path=
   symbol=='O'?"104051554616050110":
   symbol=='T'?"0050 2026":
   symbol=='H'?"0006 5056 0353":
   symbol=='E'?"50000656 0343":
   symbol=='L'?"000656":
   symbol=='R'?"06004051524303 2356":
   symbol=='M'?"0600235056":
   symbol=='B'?"060040515243034354554606":
   symbol=='F'?"060050 0343":
   symbol=='C'?"5140100105164655":
   symbol=='I'?"1050 3036 1656":
   symbol=='N'?"06005650":
   symbol=='7'?"00502316":
   symbol=='2'?"01104051524313040656":
   symbol=='8'?"104051524313020110 134354554616050413":
   symbol=='1'?"123036 1656":
   symbol=='4'?"40300454 4046":
   symbol=='+'?"0353 2026":
   symbol=='S'?"5040100102134354554606":
   symbol=='J'?"1050 40451605":
   symbol=='K'?"0006 5004 2356":
   symbol=='U'?"000516465550":
   symbol=='D'?"06003051553606":
   symbol=='P'?"06004051524303":
   symbol=='W'?"0016234650":
   symbol=='9'?"46415140100102134352":
   symbol=='3'?"001040515243235354554606":
   symbol=='6'?"5010010516465554430313":
   symbol=='5'?"5000034354554606":
   symbol=='Y'?"002350 2326":
   symbol=='G'?"51401001051646555333":
   symbol=='0'?"104051554616050110":
   symbol=='V'?"002650":"";
  V l;bool begin=true;
  while(*path){if(*path==' '){path++;begin=true;continue;}
   V q=p+V((path[0]-'0'-2.5f)*.13f,(3-(path[1]-'0'))/6.f,0)*h;
   if(!begin){wire(l,q,h*.056f,c);}
   begin=false;l=q;path+=2;
  }
 }
 void word(string text,V p,float h,V c,bool vertical=false){
  for(int i=0;i<text.size();i++){
   V d=vertical?-Y*1.40f:X*.87f;
   letter(text[i],p+d*((i-.5f*(text.size()-1))*h),h,c);
  }
 }
 void configure(){
  lamps={{{5,4.6,11.9},aqua*3.2f,1.7f},{{-6.4,3.5,15.5},fire*8,1.7},
         {{-4.2,5.1,19.8},amber*9,1.2},{{3.65,5.35,21.7},snow*6,1.3},
         {{4.35,4.1,16.6},cherry*6,1.7},{{-3.5,5.7,33.4},blue*12,1.4},
         {{5,3.5,27},fire*9,1.4},{{-5.1,4,44},aqua*6,1.4},{{3,4,37},fire*5,1.5}};
 }
 void shop(float width,int kind,int seed);
 void street();
};
