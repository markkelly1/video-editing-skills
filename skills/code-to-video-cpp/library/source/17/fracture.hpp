#pragma once
#include "platen.hpp"
namespace press {
constexpr float halfplate=.167f;
struct Hit{
 float t=1e5f;
 V n,p;bool fault=false;
 int plate=-1;
};
// Each rigid half shares the exact same piecewise planar fracture.
// The profile is indexed along the vertical load axis.
struct Edge{
 static constexpr int count=93;
 float x[count+1],s[count];
 Edge(){
  for(int i=0;i<=count;++i){
   float y=i*(2.f/count)-1;
   x[i]=(.068f*(noise(12*y,2)-.5f)+.046f*(rn(i+377)-.5f)+.023f*sinf(y*22))*step(0,.109f,1-abs(y));
   if(i)s[i-1]=(x[i]-x[i-1])*(count*.5f);
  }
 }
 int index(float y)const{return clamp(int((y+1)*(count*.5f)),0,count-1);}
 float lip(float y,float z)const{int i=index(y);return x[i]+s[i]*(y+1-i*(2.f/count))+.136f*z;}
};
struct Plate{
 V o,scale;
 Basis b;
 int side;
 const Edge &edge;
 float load,release,seam;
 V dirLocal(V d)const{return b.from(d)/scale;}
 V norm(V n)const{return unit(b.to(n/scale));}
 V point(V p)const{return o+b.to(p*scale);}
 V local(V p)const{return b.from(p-o)/scale;}
 bool test(V p)const{return !side||side*(p.x-edge.lip(p.y,p.z))>-.00001f;}
 // Slab, outside cylinder, and the nine drilled holes use analytic
 // intersections. The crack is a row of oblique facets.
 Hit trace(V ro,V rd)const{
  Hit h;
  float za=(halfplate-ro.z)/rd.z,zb=(-halfplate-ro.z)/rd.z;
  if(za>zb)swap(za,zb);
  float start=max(.0001f,za);if(zb<start)return h;
  auto cap=[&](float t){
   if(t<.0001f||t>h.t)return;
   V p=ro+rd*t;
   if(inside(p.x,p.y)&&test(p))h={t,Z*(p.z>0?1.f:-1.f),p};
  };
  cap(za);if(h.t<1.e4f)return h;cap(zb);
  float k=rd.x*rd.x+rd.y*rd.y;
  auto wall=[&](float x,float y,float r,int sg){
   float a=ro.x-x,b=ro.y-y,ad=a*rd.x+b*rd.y,disc=ad*ad-k*(a*a+b*b-r*r);
   if(disc<0||k<1.e-12f)return;float d=sqrtf(disc);
   for(int i:{-1,1}){
    float t=(i*d-ad)/k;if(t<start||t>zb||t>=h.t)continue;
    V p=ro+rd*t;
    if(test(p))h={t,V(p.x-x,p.y-y,0)*(float(sg)/r),p};
   }
  };
  wall(0,0,1,1);for(Bore a:holes)wall(a.x,a.y,a.r,-1);
  if(side){
   V a=ro+rd*start,b=ro+rd*min(zb,h.t);
   if(min(a.x,b.x)<.15f&&max(a.x,b.x)>-.15f){
    int lo=edge.index(min(a.y,b.y)),hi=edge.index(max(a.y,b.y));
    for(int i=lo;i<=hi;i++){
     float slope=edge.s[i],ys=i*(2.f/Edge::count)-1;
     V plane(1,-slope,-.136f);
     float t=(edge.x[i]-slope*ys-dot(ro,plane))/dot(rd,plane);
     if(t<start||t>=h.t||t>zb)continue;
     V p=ro+rd*t;
     if(p.y<ys||p.y>ys+2.f/Edge::count||!inside(p.x,p.y))continue;
     h={t,unit(plane)*float(-side),p,true};
    }
   }
  }
  return h;
 }
 V bevel(Hit h)const{
  V p=h.p,n=h.n;float w=.018f;
  if(n.z==1||n.z==-1){
   float r=sqrtf(p.x*p.x+p.y*p.y);
   if(r>1-w)n=unit(mix(n,V(p.x,p.y,0),.61f*step(1-w,1,r)));
   for(auto a:holes){
    V v=V(a.x-p.x,a.y-p.y,0);float q=len2(v);
    if(q<sq(a.r+w))n=unit(mix(n,unit(v),.58f*step(a.r+w,a.r,sqrtf(q))));
   }
  }else if(!h.fault)n=unit(mix(n,Z*(p.z>0?1.f:-1.f),.48f*step(halfplate-w,halfplate,abs(p.z))));
  return norm(n);
 }
};
V lightbox(V d){
 V cyan(.23f,.82f,1),violet(.59f,.29f,.94f),ice(.68f,.94f,1);
 auto soft=[](float a,float b,float w){return step(w,.55f*w,abs(a-b));};
 V c=V(.006f,.010f,.024f)+cyan*(.073f*sq(d.y+.49f));
 c+=cyan*(soft(d.x+.39f*d.y,-.66f,.11f)*1.82f);
 c+=ice*(soft(d.x-.43f*d.y,.68f,.084f)*2.36f);
 c+=violet*(soft(d.y+.24f*d.x,.79f,.132f)*.89f);
 c+=V(1,.56f,.31f)*(.72f*soft(d.y-.18f*d.x,-.66f,.143f));
 c+=ice*(3.5f*soft(d.x-.18f*d.z,-.385f,.043f)*soft(d.y,.34f,.56f));
 return c;
}
V photo(const Plate& plate,Hit hit,V d,const Elastic& field,V screenX,V screenY,float pixel){
 V n=plate.bevel(hit);if(dot(d,n)>0)n=-n;V p=hit.p;
 float cosi=-dot(d,n);
 V reflection=lightbox(reflect(d,n));
 V rd=refract(d,n,1/1.492f),o=p,tensor;
 float edge=0;
 V exitlight,firstExit;
 float firstLength=0;
 for(int i=0;i<3;i++){
  V q=plate.dirLocal(rd);
  Hit out=plate.trace(o,q);
  if(out.t>8)break;
  float t=min(out.t,1.75f);
  if(!i){firstLength=t;firstExit=out.p;}

  tensor+=(field.tensor(mix(o,out.p,.18f))+field.tensor(mix(o,out.p,.50f))*2.f+field.tensor(mix(o,out.p,.82f)))*(t*.25f);
  V N=plate.bevel(out);
  if(dot(rd,N)<0)N=-N;
  V ray=refract(rd,-N,1.492f);
  if(len2(ray)>.1f){exitlight=lightbox(ray);edge+=.35f*(1-abs(N.z));break;}
  edge+=.49f;rd=reflect(rd,N);o=out.p;
 }
 float sep=abs(p.x-plate.edge.lip(p.y,p.z));
 // The upper bore breaks through first and starts unloading sooner.
 float at=plate.release-abs(p.x)*.523f+.026f*p.y*step(0,.165f,plate.release);
 float pulse=1-step(.024f,.349f,at);
 float wave=.5f+.5f*cosf(32*plate.release-15*abs(p.x));
 float force=plate.load*pulse*(.95f+.24f*step(.001f,.03f,plate.release)*wave);
 float delta=sqrtf(sq(tensor.x)+sq(tensor.y))*force;
 float residual=.039f+.008f*sinf(28*p.y+4*p.x)+.021f*noise(p.x*6,p.y*6);
 float dist=sqrtf(sq(p.x)+sq(p.y));
 residual+=step(.21f,.88f,plate.release)*(.18f*step(.82f,1.f,dist)+.078f*sq(noise(p.x*4,p.y*4)));
 residual+=.626f*expf(-sq((at-.313f)*12.f));
 // Compress only the highest fringe orders for a readable contact patch.
 auto response=[&](float stress){
  float optical=9.21f*stress;
  float extra=max(0.f,optical-2.93f);
  float delay=control?.026f:residual+optical-.55f*sq(extra)/(extra+1.18f);
  V c=field.spectrum(delay);return c*c;
 };
 V out=response(delta);
 if(!control&&delta>.15f&&abs(hit.n.z)>.99f&&firstLength>0){
  // Project the camera sample onto the plate. Estimate how far the
  // retardation sweeps across its footprint, then integrate the spectrum
  // before averaging nearby rays, never by averaging their optical delays.
  V v=plate.dirLocal(d);
  V mid=mix(p,firstExit,.5f);
  V base=field.tensor(mid);
  auto gradient=[&](V dir){
   V axis=plate.dirLocal(dir);
   V offset=(axis-v*(axis.z/v.z))*pixel;
   V shift=field.tensor(mid+offset)-base;
   return firstLength*force*(tensor.x*shift.x+tensor.y*shift.y)*invs(sq(tensor.x)+sq(tensor.y));
  };
  if(abs(v.z)>.25f){
   float dx=gradient(screenX),dy=gradient(screenY);
   float amount=step(.006f,.031f,abs(dx)+abs(dy))*step(.15f,.21f,delta);
   if(amount>0){
    V sum;
    for(float i:{-.288675f,.288675f})for(float j:{-.288675f,.288675f})
     sum+=response(max(0.f,delta+i*dx+j*dy));
    out=mix(out,sum*.25f,amount);
   }
  }
 }
 out=out*V(.731f,.788f,.99f);
 float fres=.052f+.84f*fifth(1-cosi);
 float nearEdge=1-abs(hit.n.z);
 float hue=step(.48f,.981f,abs(n.z))*.45f+.55f;
 V tint=V(.45f,.8f,.98f);
 V color=(out*(1-fres)*hue+reflection*fres)+tint*(.013f+edge*.097f+.024f*nearEdge)+exitlight*(.015f+.18f*nearEdge+edge*.181f);
 if(hit.fault){
  color+=V(.44f,.85f,1.f)*(.12f+.86f*noise(p.y*221,p.z*25));
  color+=reflection*.45f;
 }
 if(plate.seam>0&&!plate.side){
  float skew=(p.y>0?.93f:-.57f)*plate.seam*(1-plate.seam);
  float reach=(plate.seam+skew)*1.07f,dist=abs(p.y);
  float knee=step(reach,reach-.032f,dist);
  float crack=knee*step(.0075f,.0001f,sep);
  float branch=0;
  for(int i=0;i<3;i++){
   float y=dist-(.311f+.109f*i),sg=(i%2==0?1:-1)*(p.y>0?1:-1);
   float xx=sg*(p.x-plate.edge.lip(p.y-y,p.z));
   float f=abs(xx-.692f*y-.018f*(noise(y*167,i)-.5f));
   branch=max(branch,step(0,.012f,y)*step(.104f,.025f,y)*step(.0044f,.0004f,f));
  }
  crack+=knee*branch*.64f;
  float side=abs(p.x-plate.edge.lip(p.y,-p.z));
  color=mix(color,lightbox(reflect(d,unit(V(.68f,.87f,.22f))))+V(.053f),knee*step(.042f,.0f,side)*.62f);
  color+=V(.01f,.26f,.45f)*knee*step(.024f,0,sep);
  color=mix(color,V(.58f,.94f,1.22f)*(1.4f+1.91f*noise(p.y*58,9)),crack);
 }
 float lines=noise(p.x*267,p.y*239);
 float lathe=noise(dist*632.f,p.y*4.f);
 color+=V(.018f,.041f,.093f)*(.31f+.75f*lathe)*step(.88f,.986f,dist);
 color+=V(.027f,.055f,.094f)*step(.053f,.003f,abs(dist-.967f))*(.4f+.6f*lathe);
 return color*(.983f+.035f*lines);
}
} // namespace
