#pragma once
#include "facets.hpp"
namespace aurelia {
struct Brooch:Shop{
 Cut cut;
 vector<Stone> gems;
 void set(V p,Basis b,V size,bool ruby=false){
  int mat=stones+int(gems.size());Stone st={p,size,b,ruby};gems.push_back(st);
  for(unsigned j=0;j<cut.tr.size();j++){
   auto f=cut.tr[j];tri(st.point(f[0]),st.point(f[1]),st.point(f[2]),st.normal(cut.normals[j]),mat);
  }
 }
 void tweezers(V o,Basis b,float t){
  for(int sg:{-1,1}){
   V p=o+b.y*((.996f+.185f*step(.312f,.398f,t))*sg)+b.z*-.009f;
   auto path=[&](float u){
    return p+b.x*(u*4.f-.022f)+b.z*(.078f*step(0,.17f,u)+3.85f*u)+b.y*(sg*(.082f*step(0,.18f,u)-.49f*u));
   };
   grid(gunmetal,20,64,[&](float v,float u){
    V a=unit(path(u+.005f)-path(u-.005f)),x=unit(cross(b.y,a)),y=cross(a,x);float r=.036f+.024f*step(0,.22f,u),s=.050f+.108f*step(.01f,.33f,u);
    float phi=tau*v,c=cosf(phi),d=sinf(phi);auto root=[](float x){return copysignf(sqrtf(abs(x)),x);};
    V n=unit(x*(c*abs(c)/s)+y*(d*abs(d)/r));
    return Vertex{path(u)+x*(s*root(c))+y*(r*root(d)),n};
   });
   ball(platinum,p,V(.08f,.048f,.045f),b);
   for(int i=0;i<18;i++){
    float u=.19f+.009f*i;V a=unit(path(u+.005f)-path(u-.005f));
    ball(i%6==0?gold:platinum,path(u),V(.077f,.155f,.013f),{b.y,cross(a,b.y),a});
   }
  }
 }
 void crown(float t,float dip){
  V o=Z*dip;
  spindle(oldgold,o,{},{{0,.10f},{1.09f,.10f},{1.17f,.17f},{1.18f,.30f},{1.15f,.46f},{1.13f,.72f},{1.09f,.78f},{.86f,.793f},{.80f,.732f},{.25f,.09f},{0,.1f}},96);
  for(int i=0;i<4;i++)ring(gold,o+Z*(.34f+i*.086f),1.159f-.014f*i,.030f,{},92);
  ring(gold,o+Z*.78f,1.12f,.036f,{},108);ring(gold,o+Z*.79f,.91f,.025f,{},108);
  for(int i=0;i<48;i++){
   Basis b=Basis().spin(tau*(i+.5f)/48);set(o+b.x*1.024f+Z*.807f,b.ry(-.37f),V(.061f));
   ball(gold,o+b.x*1.14f+Z*.71f,.045f,b,9,6);
  }
  float grab=step(.353f,.467f,t);
  for(int i=0;i<8;i++){
   Basis b=Basis().spin(tau*i/8+.08f); V h=o+b.x*1.155f+Z*.57f;
   float th=.266f-.617f*grab;V a=b.x*sinf(th)+Z*cosf(th),n=b.x*cosf(th)-Z*sinf(th);
   auto peg=[&](float k){return h+a*(.600f*k)-n*(.08f*sq(k));};
   wire(claw,.063f,14,24,peg,b.y);
   ball(claw,peg(1),V(.083f,.072f,.086f),b,26,18);
   ball(gold,h,V(.084f,.11f,.09f),b,15,9);
   for(int j=-1;j<=1;j+=2)wire(oldgold,.026f,6,7,[&](float u){return peg(u*.86f)+b.y*(.064f*(1-u)*j);},b.y);
  }
 }
 void stem(V o,Basis b,float length,float width,int idx){
  bool large=idx%2==0;
  auto yz=[&](float u,float side){return o+b.x*(u*length)+b.y*(width*side*sinf(pi*u)*(.68f+.56f*u))+b.z*(.032f+.095f*sq(u));};
  for(int sg:{-1,1}){
   wire(gold,large?.040f:.029f,30,9,[&](float u){return yz(u,sg);},b.z);
   wire(oldgold,.017f,30,7,[&](float u){return yz(u,sg)-b.z*.063f;},b.z);
   if(large)wire(gold,.017f,22,6,[&](float u){return yz(.09f+.87f*u,sg*.83f);},b.z);
   if(large)for(int j=1;j<22;j++)ball(gold,yz(j/22.f,sg)+b.z*.037f,.019f,b,6,4);
  }
  wire(gold,.030f,20,7,[&](float u){return yz(u,0)-b.z*(.055f+.13f*sq(sinf(u*pi)));},b.z);
  for(int sg:{-1,1}){
   wire(gold,.019f,12,7,[&](float u){return yz(.07f+.35f*u,sg*sinf(pi*u*.61f))-b.z*.039f;},b.z);
   wire(oldgold,.019f,12,7,[&](float u){return yz(.63f+.32f*u,sg*sinf(pi*(u+.22f)))-b.z*.082f;},b.z);
  }
  V m=o+b.x*(length*.61f)+b.z*.10f;
  V radii=large?V(.474f,.264f,.242f):V(.27f,.157f,.181f);
  set(m,b,radii);
  for(int k=0;k<2;k++)wire(k==0?platinum:gold,k?.021f:.027f,40,8,[&](float u){return m+b.to(dir(u*tau)*(radii+V(k?.056f:.019f)))-b.z*(.023f+.026f*k);},b.z);
  for(int sg:{-1,1})for(int s:{-1,1})ball(gold,m+b.x*(sg*radii.x*.764f)+b.y*(s*radii.y*.616f)+b.z*.009f,large?.034f:.027f,b,8,6);
  V pt=yz(.23f,0)+b.z*.034f;float r=large?.142f:.099f;
  ring(gold,pt,r,.021f,b,24,7);set(pt+b.z*.018f,b,r*.917f);
  V tip=yz(.986f,0);
  ball(gold,tip,V(.093f,.069f,.053f),b,12,7);set(tip+b.z*.048f,b,.047f);
  ball(gold,o,V(.093f,.156f,.088f),b);ring(ebony,o,.094f,.01f,{b.x,b.z,-b.y},16,8);
 }
 void grow(float t){
  for(int i=0;i<16;i++){
   float a=tau*(i+.5f)/16+.08f,offset=(i%2?.087f:0)+.035f*sinf(a+.2f);
   float k=sat((t-.424f-offset)/.314f),q=step(0,.89f,k)+.092f*sinf(k*3.41f*pi)*step(.38f,.785f,k)*(1-step(.78f,1,k));
   float slope=mix(i%2?1.126f:.97f,i%2?-.02f:.115f,q);
   Basis b=Basis().spin(a);
   V hinge=b.x*1.237f+Z*(i%2?.317f:.247f);
   stem(hinge,b.ry(slope),i%2?1.42f:2.045f,i%2?.232f:.357f,i);
  }
 }
};
void frame(int W,int H,int f){
 float t=f/143.f,s=step(.347f,.924f,t),hit=step(.021f,.33f,t),dip=-.082f*step(.321f,.367f,t)+.059f*step(.377f,.44f,t);
 V ruby=V(-.35f,-.038f,2.13f)*(1-hit)+Z*(.978f+dip);
 Basis tilt=Basis().spin(.739f-.284f*hit).ry(.135f*(1-hit));
 Brooch shop;
 shop.crown(t,dip);shop.grow(t);
 if(t<.62f)shop.tweezers(ruby+V(4.75f,1.31f,3.6f)*step(.365f,.564f,t)+Z*.253f*step(.33f,.409f,t),tilt,t);
 shop.set(ruby,tilt,1.f,true);
 V target=V(-.025f,0,.664f)+Z*(1.72f*(1-hit)+.166f*(1-s)-.455f*s);
 float elevation=mix(.666f,1.186f,step(-.05f,.438f,t))-.44f*step(.495f,1.131f,t);
 float angle=-1.705f+.558f*t;
 V eye=target+(dir(angle)*cosf(elevation)+Z*sinf(elevation))*(11.9f+s*3.1f);
 const int k=2;int w=W*k,h=H*k;
 Cam cam(w,h,eye,target,5.075f-.77f*hit+5.900f*s,-.205f+.255f*t);
 Raster scene(cam);scene.draw(shop);
 V L=unit(V(-.57f,.41f,1));
 Cam lamp(896,896,L*8,V(),7.3f,0,true);Raster shadow(lamp);shadow.draw<false>(shop);
 Room lights(t);
 Img raw(w,h);vector<float> defocus(W*H);
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int j=y*w+x,m=scene.mat[j];
  if((x&1)||(y&1)){
   int t=(y&~1)*w+(x&~1);
   if(m==scene.mat[t]&&(m==0||((m<stones||m==int(stones+shop.gems.size()-1))&&dot(scene.n[t],scene.n[j])>.99999f))){
    raw(x,y)=raw.c[t];continue;
   }
  }
  V D=cam.ray(x+.5f,y+.5f);float depth=scene.z[j];V col;
  if(!m){
   depth=(-.13f-eye.z)/D.z;V p=eye+D*depth;
   float nk=noise(p.x*.58f,p.y*.56f),grain=noise(p.x*17,p.y*27);
   float a=p.x*.88f+p.y*.72f+nk*1.65f;
   float fold=.5f+.5f*sinf(a*2.19f);
   float g=(.46f+1.41f*fold*fold+.34f*grain)*(.14f+.86f*step(1.05f,2.7f,len(p)));
   float fiber=noise(p.x*134,p.y*225);float wisp=noise(p.x*226+p.y*81,p.y*51);
   col=V(.014f,.026f,.043f)*g*(.36f+.64f*shadow.light(p,.23f,8))*(.62f+.58f*wisp+.24f*fiber);
  }else{
   V p=eye+D*depth,N=scene.n[j];D=unit(D);if(dot(D,N)>0)N=-N;
   float ao=scene.occlusion(x,y,N);
   float soft=shadow.light(p,.025f,4);
   if(m>=stones){
    col=lights.jewel(shop.cut,shop.gems[m-stones],p,D,N);
    col*=mix(.60f,1.f,ao)*(.86f+.14f*soft);
   }else{
    float rough=.010f*noise(p.x*76+p.z*89,p.y*65-p.z*78)-.005f;
    N=unit(N+V(rough,-rough,rough*.44f));
    V env=lights.env(reflect(D,N));
    V tint=m==claw?V(.99f,.47f,.095f):m==gold?V(.94f,.567f,.208f):m==oldgold?V(.367f,.161f,.039f):m==platinum?V(.78f,.846f,.915f):m==gunmetal?V(.19f,.235f,.272f):V(.037f);
    if(m==claw){
     // The burnished prongs take a long reflection from a strip card.
     // A dark flag alongside it separates the tips from the pavé.
     V r=reflect(D,N);
     float close=step(.353f,.467f,t);
     V axis=unit(V(.86f,-.52f,-.29f+.53f*close));
     float d=dot(r,axis);
     float light=step(.125f,.033f,abs(d));
     float flag=step(.37f,.11f,abs(d-.19f));
     env=env*(.73f-.68f*flag)+V(7.5f,6.8f,4.6f)*light;
    }
    float fres=fifth(1+dot(D,N));
    float irradiance=.043f+sat(dot(N,L))*.225f*soft+sat(dot(N,unit(V(.2f,-1,.4f))))*.14f;
    V bounce=V(1.75f,.045f,.05f)*.31f*sat(dot(N,unit(ruby-p)))/(len2(ruby-p)+.04f);
    col=(mix(tint,V(1),fres)*(env*(.61f+.39f*soft)+V(irradiance)+bounce))*ao;
   }
  }
  raw(x,y)=lo(col,11.f);
  if(x%k==0&&y%k==0)defocus[(y/k)*W+x/k]=max(0.f,abs(depth-dot(ruby-eye,cam.d)+.116f+.03f*s)-.205f)*W*(.00262f-.00199f*s);
 }
 Img shot=raw.half();shot.iris(defocus);shot.bloom(.14f,1.43f,V(1,.91f,.87f));shot.print(f,.843f,2.14f,.19f,V(2,1,1));
}
} // namespace
