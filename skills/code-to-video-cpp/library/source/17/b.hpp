#pragma once
#include "bench.hpp"
#include "fracture.hpp"
namespace press {
constexpr int black=1,steel=2,ruled=3,alloy=4,copper=5,streak=6,sliver=7;
struct Press:Shop{
 void ram(int sign,float distance){
  V o=Y*(distance*sign);Basis b={X,-Z*float(sign),Y*float(sign)};
  spindle(steel,o,b,{{0,0},{.455f,0},{.491f,.035f},{.491f,.169f},{.483f,.175f},{.463f,.19f},{.463f,.285f},{0,.285f}},80);
  spindle(black,o,b,{{.466f,.26f},{.560f,.26f},{.614f,.32f},{.614f,.56f},{.596f,.60f},{.5f,.607f}},76);
  spindle(ruled,o,b,{{0,.56f},{.520f,.56f},{.52f,2.8f}},76);
  for(int k=0;k<4;k++)ring(ruled,o+b.z*(.055f+.025f*k),.491f,.003f,b,84,5);
  for(int k=0;k<2;k++)ring(k?steel:copper,o+b.z*(.201f+.036f*k),.465f,.009f,b,78,7);
  for(int k=0;k<140;k++){
   float a=k*tau/140;V d=b.to(dir(a));
   wire(k%5?ruled:steel,k%5?.0035f:.007f,1,4,[&](float u){return o+d*.615f+b.z*(.338f+u*(k%5?.09f:.165f));},d);
  }
  for(int k=0;k<8;k++)ring(steel,o+b.z*(.68f+.088f*k),.527f,.028f,b,68,7);
 }
 void guide(float x,float z){
  V p=V(x,-3,z);Basis b={X,-Z,Y};spindle(ruled,p,b,{{.124f,0},{.124f,6}},48);
  for(int side:{-1,1}){
   V C=V(x,.91f*side,z);
   spindle(black,C,b,{{.10f,-.39f},{.19f,-.39f},{.20f,-.32f},{.20f,.32f},{.19f,.39f},{.10f,.39f}},48);
   for(int j:{-3,-2,2,3})ring(steel,C+Y*(j*.095f),.201f,.011f,b,36,5);
  }
 }
 void shards(float t){
  for(int i=0;i<154;i++){
   U id=i*456743u;
   float a=(t-.643f-rn(id+1)*.076f)/.37f;
   if(a<=0)continue;
   int sg=i&1?1:-1;float y=(rn(id+2)-.5f)*1.76f;
   V q=V(0,y,.13f)+V((rn(id+3)*2-1)*2.21f,1.57f*(rn(id+4)-.31f),sg*rn(id+5)*3.5f)*a-Y*sq(a)*1.45f;
   float r=.005f+.036f*sq(rn(id+6))+(i%18==1?.03f:0.f);r*=step(0,.075f,a);
   Basis b=Basis().spin(a*18+rn(id+7)*tau).rx(a*21+rn(id+8)*tau).ry(a*31);
   V x=b.x*(r*1.63f),v=b.y*(r*.72f),z=b.z*(r*.35f);
   auto face=[&](V a,V c,V d){tri(q+a,q+c,q+d,unit(cross(c-a,d-a)),sliver);};
   V A=-x+v*.18f,B=x*.63f+v,C=x-v,E=-x*.41f-v*.49f;
   for(V apex:{z-v*.148f,-z*.82f}){
    face(A,B,apex);face(B,C,apex);face(C,E,apex);face(E,A,apex);
   }
  }
 }
};
void frame(int W,int H,int f){
 static const Elastic field;static const Edge edge;
 float t=f/143.f,u=sat((t-.659f)/.341f),jump=1-sq(1-u);
 float force=.065f+.218f*step(0,.211f,t)+.715f*step(.204f,.61f,t);
 float relax=step(.06f,.25f,u),shorten=.045f*force*(1-relax);
 float distance=1-shorten+.036f*step(0,.109f,u)-.409f*step(.391f,.94f,u);
 float seam=step(.513f,.657f,t);
 V scale=V(1+shorten*.29f,1-shorten,1+shorten*.27f);
 int count=t<.659f?1:2;
 auto plate=[&](int sg){
  V o=V(sg*(1.076f*jump+.31f*u),-.30f*u*u+.124f*sg*step(.18f,.88f,u),.71f*sg*jump);
  Basis b=Basis().spin(sg*jump*.345f-.097f*u).ry((.1f+sg*.53f)*jump).rx(.49f*sg*u);
  return Plate{o,scale,b,sg,edge,force,u,seam};
 };
 Plate bodies[]={plate(count==1?0:1),plate(-1)};
 Press machine;machine.ram(1,distance);machine.ram(-1,distance);
 for(int i:{-1,1}){machine.guide(i*1.766f,-2.21f);machine.guide(i*2.31f,-2.84f);}
 machine.shards(t);
 const int AA=2;int w=W*AA,h=H*AA;
 V eye=V(-2.8f+3.39f*t,.976f-.572f*t,7.1f),target=V(0,-.071f*jump,0);
 float drift=step(.021f,.615f,t),roll=-.467f+.672f*t;
 Cam cam(w,h,eye,target,4.68f-.661f*drift+1.671f*step(.632f,1.f,t));
 cam.r=unit(cross(cam.d,Y));cam.u=cross(cam.r,cam.d);cam.r=cam.r*cosf(roll)+cam.u*sinf(roll);cam.u=cross(cam.r,cam.d);
 Raster scene(cam);scene.draw(machine);
 Img im(w,h);vector<float> depth(W*H);
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int j=x+y*w,m=scene.mat[j];V D=cam.ray(x+.5f,y+.5f);float rd=len(D);D=D/rd;
  float z=scene.z[j]*rd;
  Hit best;
  for(int k=0;k<count;k++){
   auto& body=bodies[k];V p=body.local(eye),d=body.dirLocal(D);
   V q=p-d*(p.z/d.z);if(abs(q.x)>1.53f||abs(q.y)>1.45f)continue;
   Hit h=body.trace(p,d);if(h.t<z){best=h;best.plate=k;z=h.t;}
  }
  V color;
  if(best.plate>=0)color=photo(bodies[best.plate],best,D,field,cam.r,cam.u,cam.meters*z/len(eye-target));
  else if(m){
   V p=eye+D*z,n=scene.n[j];if(dot(n,D)>0)n=-n;
   float brushing=noise(p.y*391,p.x*4+p.z*4);
   float fibres=noise(p.x*188,p.y*275);
   V R=reflect(D,n);
   V box=lightbox(R);
   float fall=expf(-sq((R.x+R.y*.16f+.48f)/.318f));
   float core=expf(-sq((R.x+R.y*.16f+.48f)/.137f));
   float broad=expf(-sq((R.x-.66f)/.242f));
   box=box*.302f+V(.292f,.584f,.83f)*fall+V(.84f,.912f,1)*core+V(.76f,.37f,.18f)*broad;float key=dot(n,unit(V(-.56f,.83f,.34f)));
   V base=m==black?V(.058f,.062f,.074f):m==steel?V(.72f,.75f,.84f):m==copper?V(.91f,.264f,.111f):m==sliver?V(.70f,.94f,1):V(.142f,.182f,.251f);
   float ao=scene.occlusion(x,y,n,.09f);
   color=(box+V(.035f+.162f*sat(key)))*base*(.706f+.475f*brushing+.093f*fibres)*ao;
   if(m==sliver)color+=V(.092f,.223f,.407f)*(.59f+.4f*sinf(4*n.x+8*n.y))+V(.48f,.15f,.37f)*sq(n.x)*(1-jump);
   else{
    float shadow=step(.48f,.015f,abs(p.x))*step(.168f,0,abs(abs(p.y)-distance));
    color*=1-.86f*shadow*(1-step(.03f,.25f,u));
    color+=V(.063f,.082f,.153f)*(sat(force)*(1-relax)*step(.51f,.05f,abs(p.x)));
   }
  }else{
   V p=eye+D*((-3-eye.z)/D.z);
   float d=sq(p.x*.49f)+sq(p.y*.51f);
   color=V(.002f,.0036f,.007f)+V(.004f,.011f,.033f)*sat(1-.41f*d);
   color+=V(.038f,.11f,.17f)*step(.16f,.01f,abs(abs(p.x+.15f*p.y)-2.83f));
   color+=V(.016f,.012f,.022f)*noise(p.x*1.7f,p.y*1.7f);
  }
  im(x,y)=lo(color,8.f);
  if(!(x&1)&&!(y&1)){
   float focus=dot(target-eye,cam.d)-.073f;
   depth[(y/2)*W+x/2]=min(6.5f,max(.0f,abs(z/rd-focus)-.319f)*W*.00202f);
  }
 }
 Img shot=im.half();shot.iris(depth);shot.bloom(.174f,.64f,V(.84f,.95f,1));shot.print(f,1.08f,1.77f,.24f,V(1,1,3));
}
} // namespace
