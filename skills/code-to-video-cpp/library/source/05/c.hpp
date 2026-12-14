// OVER THE LIP. A scarab with a two-layer chitin shell rolls iron oxide studded with pyrite.
#pragma once
#include "sun.hpp"
namespace agate{
#include "chitin.hpp"
constexpr float R=.522f;
float land(float x){return -.234f*logf(coshf((x-.19f)/.79f));}
float slope(float x){return -.234f/.79f*tanhf((x-.19f)/.79f);}
float surface(float x,float z){
 float h=land(x);
 float warp=.046f*noise(x*2.14f,z*2.3f)+.13f*noise(x*1.92f-5,z*1.44f+8);
 return h+warp*s(.48f,1.89f,fabsf(z))+.007f*noise(x*15,z*15);
}
V normal(float x){return norm(V(-slope(x),1,0));}
V center(float x){return V(x,land(x),0)+normal(x)*R;}
float roll(float x){
 float d=0;
 for(int j=0;j<32;j++)d+=sqrtf(1+sq(slope((j+.5f)*x/32)));
 return atanf(slope(x))-d*x/(32*R);
}
float ballx(float t){
 return keys<float>(t,{{0,-1.913f},{.123,-1.573f},{.258,-1.047f},{.369,-.656f},{.431,-.561f},{.495,-.727f},{.572,-.372f},{.674,.036f},{.748,.294f},{.807,.512f},{.892,.945f},{1,1.981f}});
}
float torsoX(float t){
 float x=ballx(min(.802f,t));
 return center(x).x-1.077f+.064f*bell(t,.506f,.057f)+.255f*s(.796f,.927f,t)+.196f*s(.92f,1.079f,t);
}
V joint(V a,V b,float la,float lb,V direction){
 V e=norm(b-a);
 float along=(sq(la)-sq(lb)+len2(b-a))/(2*len(b-a));
 return a+e*along+norm(direction-e*dot(direction,e))*sqrtf(max(0.f,sq(la)-sq(along)));
}
struct Stride{
 float t,x,angle,spin,effort,release,cycle;
 V ball,torso,rear,up,side;
 Stride(float time):t(time),x(ballx(time)),spin(roll(x)),ball(center(x)){
  float b=torsoX(t);
  effort=bell(t,.489f,.081f);
  release=s(.833f,.941f,t);
  cycle=t*8.5f;
  float step=sinf(tau*cycle);
  float lift=bell(t,.808f,.047f);
  angle=atanf(slope(b))+.491f-.107f*effort+.06f*step+.13f*lift-.51f*release;
  float swing=.086f*cosf(cycle*pi)+.10f*effort-.19f*release;
  rear=norm(V(cosf(angle)*cosf(swing),sinf(angle),sinf(swing)*cosf(angle)));
  side=rotate(norm(cross(rear,Y)),rear,.085f*step);
  up=cross(side,rear);
  float h=.497f-.056f*effort+.033f*step+.038f*lift-.185f*release-.039f*bell(t,.929f,.024f);
  torso={b,land(b)+h,.026f*cosf(cycle*tau)};
 }
 V local(float r,float u,float z)const{return torso+rear*r+up*u+side*z;}
 struct Limb{V hip,knee,heel,tip;float l0,l1;};
 Limb leg(int j,int sign)const{
  float phase=(sign<0?.5f:.0f)+(j==1?.5f:.0f);
  float k=floorf(cycle+phase),u=cycle+phase-k;
  float start=(k-phase+.295f)/8.5f,end=start+1/8.5f;
  float swing=s(.60f,1,u),lift=sq(sinf(pi*swing));
  V hip=local(j==0?-.229f:j==1?-.035f:.119f,-.119f,sign*(j==0?.126f:.165f));
  V tip,heel;
  if(j<2){
   auto anchor=[&](float time){
    float x=torsoX(time)+(j==0?-.379f:.091f)+(j==0?.03f:-.028f)*sign;
    float z=sign*(j==0?.299f:.381f);
    return V(x,surface(x,z)+.005f,z);
   };
   tip=mix(anchor(start),anchor(end),swing)+Y*(lift*(j==0?.103f:.132f))+Z*(sign*.033f*lift);
   heel=tip+V(j==0?.068f:-.042f,.049f,-sign*.022f);
  }else{
   float left=pi+.056f+spin-mix(roll(ballx(sat(start))),roll(ballx(sat(end))),swing);
   V arm(cosf(left),sinf(left),0);
   float z=sign*.224f;
   tip=ball+arm*(sqrtf(R*R-z*z)+.062f*lift)+Z*z;
   V ground=local(.313f,-.1f,sign*.345f);ground.y=surface(ground.x,ground.z)+.009f;
   // Keep the near claw on the turning reference sphere through the first
   // shoulder drop. The far foot is already reaching back to catch the fall.
   float unhook=sign>0?s(.868f,.937f,t):s(.816f,.922f,t);
   tip=mix(tip,ground,unhook);
   heel=tip+norm(mix(arm+Z*(sign*.40f),V(-.28f,.9f,-sign*.22f),unhook))*.065f;
  }
  float a=j==0?.282f:j==1?.265f:.318f,b=j==0?.335f:j==1?.293f:.368f;
  V out=j==0?V(-.085f,-.23f,sign*.97f):j==1?V(.59f,.45f,sign*.98f):V(-.21f,1.f,sign*.62f);
  V knee=joint(hip,heel,a,b,out);
  return {hip,knee,heel,tip,a,b};
 }
};
V key=norm(V(-.64f,.88f,-.41f));
V indigo={23,24,48},brass={224,138,48},turq={11,167,157};
struct Relief{
 Raster& r;
 const Stride& m;
 bool depth;
 float t;
 Relief(Raster& raster,const Stride& beetle,bool z=false):r(raster),m(beetle),depth(z),t(m.t){}
 V cut(V p,V n,V c,float polish=1.f){
  if(depth)return c;
  V eye=norm(r.cam.eye-p);
  float sky=sat(n.y*.72f+.35f);
  float direct=sat(dot(n,key));
  V halfway=norm(key+eye),fill=norm(eye+V(.57f,.76f,.35f));
  float spec=powf(sat(dot(n,halfway)),90.f)*1.6f+powf(sat(dot(n,fill)),77.f)*.62f;
  float bounce=sq(sat(-n.y));
  V lamp=V(.32f,.259f,.28f)+V(.39f,.47f,.64f)*sky+V(.93f,.78f,.51f)*direct+V(.52f,.19f,.118f)*bounce;
  return c*lamp+V(235,227,186)*(spec*polish)+V(12,8,15);
 }
 V gem(V p,V n,V tex,float channel=0){
  if(depth)return {};
  if(diagnostic())return cut(p,n,V(11,104,115));
  V v=norm(r.cam.eye-p);
  float facet=noise(tex.x*56+tex.y*37,tex.z*67+tex.y*7);
  float scatter=noise(tex.y*22+tex.x*3,tex.z*12+tex.x*17);
  float cosEye=sat(dot(n,v));
  float theta=sqrtf(1-(1-sq(cosEye))/sq(1.54f));
  float thickness=347.f+32*tex.x+14*tex.y+7*tex.z+13*scatter+3.5f*facet+channel*19;
  V upper=film(thickness,theta,0);
  V lower=film(503.f+9*scatter+tex.y*28,theta,.12f);
  float edge=sq(1-cosEye);
  V structure=upper*V(215,196,182)+lower*V(42,54,87)+V(7,8,22);
  V c=cut(p,n,structure,.8f);
  float crossed=powf(sat(dot(n,norm(v+V(-.63f,.96f,.44f)))),8.f);
  V blue=film(thickness+21,theta,.02f);
  c+=blue*(91*crossed+edge*104);
  return c*(1+facet*.127f);
 }
 // A bank of pyrite crystals shares one of several cleavage orientations.
 void crystal(V site,V primary,V secondary,float extent,V ore,float pattern){
  V a=primary*extent,b=secondary*(extent*(.78f+.28f*pattern));
  V d=norm(cross(primary,secondary))*(extent*(.91f+.43f*pattern));
  for(int i=0;i<3;i++){
   V axis=i==0?a:i==1?b:d,U=i==0?b:i==1?d:a,W=i==0?d:i==1?a:b;
   V n=norm(axis);
   int k=dot(n,r.cam.eye-site)>0?1:-1;
   V p=site+axis*k;n*=k;
   V col=cut(p,n,ore,1.62f);
   float low=depth?1.f:.887f;
   V u=U*low,w=W*low;
   V accent=col*(.96f+.13f*pattern);
   r.quad(r.put(p-u-w,col*.72f),r.put(p+u-w,col),r.put(p+u+w,accent),r.put(p-u+w,col*.87f));
   if(depth)continue;
   for(int sign:{-1,1}){
    V q=site+axis*(k*low)+U*sign;
    V normal=norm(n+norm(U)*sign);
    r.quad(p+u*sign-w,p+u*sign+w,q+w,q-w,cut(q,normal,ore*1.07f,1.9f));
    q=site+axis*(k*low)+W*sign;
    normal=norm(n+norm(W)*sign);
    r.quad(p+w*sign-u,p+w*sign+u,q+u,q-u,cut(q,normal,ore*1.13f,1.88f));
   }
   if(extent>.034f&&dot(n,norm(r.cam.eye-p))>.38f){
    for(int k=1;k<6;k++){
     float f=-1+k/3.f;
     V start=p+u*f+n*.00039f;
     r.quad(start-w,start+w,start+u*.063f+w,start+u*.063f-w,col*.68f);
    }
   }
  }
 }
 void load(){
  constexpr int count=1250;
  for(int j=0;j<count;j++){
   Dice d(j*577+8351);
   float lat=1-(j+.5f)*2/count,angle=2.39996323f*j;
   float f=sqrtf(1-lat*lat);
   V n=V(cosf(angle)*f,sinf(angle)*f,lat);
   V outward=rotate(n,Z,m.spin);
   if(dot(outward,norm(r.cam.eye-m.ball))<-.36f)continue;
   float deposit=noise(n.x*4.3f+n.y*3,n.z*5.4f-5*n.x);
   float oxide=noise(n.y*3.1f+n.x*2.91f,n.z*3+n.y*2);
   if(deposit<-.54f)continue;
   int grain=int((oxide+.9f)*4.11f);
   V ax=rotate(norm(V(sr(grain*375),sr(grain*23+9),sr(grain*971))),Z,m.spin);
   V by=norm(cross(ax,rotate(norm(V(.3f,.87f,.25f)),Z,m.spin)));
   ax=rotate(ax,by,d.b()*.147f);
   float extent=.014f+.022f*sq(d.u())+.009f*deposit+.009f*max(0.f,oxide);
   float radius=R-.76f*extent+.009f*d.b()+.009f*deposit;
   V origin=m.ball+outward*radius;
   V col=mix(V(108,53,28),V(245,187,76),s(-.46f,.42f,deposit+.24f*oxide));
   if(d.u()<.093f)col=V(247,214,125);
   crystal(origin,ax,by,extent,col,d.u());
  }
 }
 void boulder(){
  V center=m.ball;
  // Local coordinates in the unrolled stone survive the quarter turn and rebound.
  auto rock=[&](float u,float v){
   float a=(u-.5f)*pi,az=tau*v;
   V n(cosf(a)*cosf(az),sinf(a),cosf(a)*sinf(az));
   float relief=noise(n.x*9+n.z*2,n.y*9+n.z*7)*.018f+.012f*noise(n.y*25+n.x*12,n.z*21);
   V p=center+rotate(n,Z,m.spin)*(R+relief);
   return std::pair<V,V>{p,n};
  };
  int n=depth?38:116,mx=depth?72:198;
  vector<std::pair<V,V>> row(mx+1);
  for(int i=0;i<=n;i++){
   std::pair<V,V> left,diag;
   for(int j=0;j<=mx;j++){
    float u=i/float(n),v=(j+.37f*(i%2))/mx;
    auto x=rock(u,v),old=row[j];
    if(i&&j){
     auto tri=[&](auto l,auto right,auto h){
      V point=(l.first+right.first+h.first)/3;
      V N=norm(cross(right.first-l.first,h.first-l.first));
      if(dot(N,point-center)<0)N=-N;
      V world=norm(point-center),c;
      if(!depth){
       V texture=(l.second+right.second+h.second)*(R/3);
       float vein=fbm(texture.x*5+texture.z*3,texture.y*9,3);
       float seam=abs(noise(texture.x*5.18f+texture.z*4,texture.y*6.93f+texture.x*3.3f));
       float grain=ur(i*1037+j);
       V mineral=mix(V(45,27,36),V(136,62,34),s(-.43f,.28f,vein));
       mineral=mix(V(27,19,29),mineral,s(.05f,.22f,seam));
       N=norm(N*.58f+world*.42f);
       c=cut(point,N,mineral,.47f)*(.81f+.33f*grain);
      }
      r.tri(l.first,right.first,h.first,c);
     };
     tri(diag,left,old); tri(x,left,old);
    }
    row[j]=x;left=x;diag=old;
   }
  }
 }
 void leg(int j,int k){
  auto chain=m.leg(j,k);
  V a=chain.hip,b=chain.knee,c=chain.heel,d=chain.tip;
  for(int stage=0;stage<3;stage++){
   V p=stage==0?a:stage==1?b:c;
   V q=stage==0?b:stage==1?c:d;
   V side=norm(cross(q-p,Z)),axis=norm(q-p);
   V crossAxis=cross(axis,side);
   float radius=stage==0?.043f:stage==1?(j==0?.047f:.026f):.014f;
   r.sweep(depth?7:22,depth?6:14,[&](float u){
    float width=stage==0?.55f+.52f*sinf(pi*u):stage==1?.54f+.39f*u:.86f-.34f*u;
    return ring(mix(p,q,u)+side*(.015f*sinf(pi*u)),radius*width,radius*width*(stage==1?.64f:.78f));
   },side,[&](V w,V n,float u,float v){
    V col=stage==0?V(16,112,137):V(17,60,85);
    if(u<.09f||u>.934f||fabsf(cosf(v*tau))>.95f)col=brass;
    return cut(w,n,col,.93f);
   });
   r.pod(p,X*radius*.81f,Y*radius*.81f,Z*radius*.81f,8,10,[&](V w,V n,V){return cut(w,n,stage==0?indigo:V(178,92,35));});
   if(stage==1){
    V fang=side*(j==0?1.f:-1.f);
    for(int g=0;g<4;g++){
     V base=mix(p,q,.31f+g*.177f);
     V point=base+fang*(radius*(1.51f+.16f*g))+axis*.035f;
     r.reed(base,point,radius*.51f,.001f,cut(base,norm(fang+Y),g==3?brass:indigo,.67f),7);
    }
   }
  }
  for(int g:{-1,1}){
   V hook=d+norm(d-c)*.026f+Z*(g*.014f);
   if(j<2||m.release>.9f)hook.y=max(hook.y,surface(hook.x,hook.z));
   r.reed(c,hook,.011f,.0018f,V(157,87,33),6);
  }
 }
 void body(){
  V A=m.rear,B=m.up,C=m.side;
  // Convex ventral plates and a tapered thorax.
  r.pod(m.local(.013f,-.031f,0),A*.408f,B*.216f,C*.209f,28,38,[&](V p,V n,V q){
   return cut(p,n,mix(V(16,35,54),V(89,65,49),sq(sinf(32*q.x))),.42f);
  });
  // Pair of hinged wing cases with stepped fluting and a narrow suture.
  for(int k:{-1,1}){
   r.net(depth?18:144,depth?16:126,[&](float u,float v){
    float x=mix(-.103f,.47f,u),a=v*1.899f+.008f;
    float groove=cosf(2*pi*9*v);
    float cells=cosf(2*pi*28*u+2.2f*cosf(2*pi*9*v))*cosf(2*pi*18*v);
    float louver=diagnostic()?0.f:.011f*groove+.006f*cells;
    float radius=.256f*sqrtf(max(.001f,1-sq((x-.098f)/.378f)))*(1.f+louver);
    float h=radius*cosf(a),z=k*radius*.954f*sinf(a);
    V p=m.local(x,h-.006f,z);
    V n=norm(A*((x-.092f)*2.13f)+B*cosf(a)+C*(k*sinf(a)));
    if(!diagnostic()){
     V vein=norm(C*(k*cosf(a))-B*sinf(a));
     n=norm(n+vein*(.109f*sinf(2*pi*9*v)+.05f*cells)+A*(.04f*sinf(2*pi*28*u)));
    }
    V base=gem(p,n,V(x,h,z));
    bool edge=v<.025f||v>.974f||u<.023f;
    if(edge)base=cut(p,n,brass,1.4f);
    if(!diagnostic()&&groove<-.76f)base*=.66f;
    if(!diagnostic()&&cells<-.72f)base*=.68f;
    return r.put(p,base);
   });
   // Tiny gold sockets along the elytral edges.
   for(int j=0;j<17;j++){
    float x=-.06f+j*.029f;
    float a=1.44f+.039f*cosf(j*.79f);
    float radius=.256f*sqrtf(max(.001f,1-sq((x-.098f)/.378f)));
    V p=m.local(x,radius*cosf(a)-.004f,k*radius*.966f*sinf(a));
    r.pod(p,A*.011f,B*.011f,C*.0073f,6,8,[&](V p,V n,V){return cut(p,n,brass);});
   }
  }
  // Pronotum shield.
  r.pod(m.local(-.195f,.018f,0),A*.184f,B*.229f,C*.234f,depth?22:59,depth?28:74,[&](V p,V n,V d){
   V c=gem(p,n,d*.26f,1.61f);
   if(d.y<-.04f)c=cut(p,n,indigo);
   if(d.x>.45f||d.x<-.83f||fabsf(d.y-.14f)<.05f)c=cut(p,n,brass);
   return c;
  });
  // Eyes, head, sweeping antennae and scalloped clypeus.
  V h=m.local(-.392f,-.031f,0);
  r.pod(h,A*.139f,B*.148f,C*.186f,depth?16:36,depth?20:46,[&](V p,V n,V d){
   V c=gem(p,n,d*.185f,.48f);
   return d.y<-.1f?cut(p,n,indigo):c*.74f;
  });
  for(int k:{-1,1}){
   V eye=h+C*(k*.158f)-A*.041f+B*.060f;
   r.pod(eye,A*.056f,B*.053f,C*.036f,18,20,[&](V p,V n,V d){
    return cut(p,n,abs(d.z)<.59f?brass:V(4,11,23),2.1f);
   });
   r.oval(eye+B*.023f-A*.012f+C*(k*.03f),A*.008f,B*.009f,C*.005f,V(251,233,151),8,12);
   V antenna=h-A*.071f+C*(k*.125f);
   V middle=antenna-A*.072f+B*.024f+C*(k*.037f);
   V end=middle-A*.068f+B*(.116f+.038f*sinf(t*30+k))+C*(k*.106f);
   r.reed(antenna,middle,.012f,.007f,indigo);
   r.reed(middle,end,.009f,.0064f,brass);
   for(int j=-1;j<=1;j++)r.pod(end+B*(j*.012f),norm(-A+B*(.43f*j))* .038f,B*.009f,C*.018f,10,12,
     [&](V p,V n,V){return cut(p,n,brass,.94f);});
  }
  r.net(15,46,[&](float u,float v){
   float z=(v*2-1)*.186f;
   float length=.178f-.054f*sq(v*2-1)+.012f*cosf(v*6*tau);
   V p=h-A*(length*u)+C*z+B*(.048f-.067f*sq(v*2-1)-.037f*u);
   V n=norm(B+C*(z*5)-A*(u*.54f));
   return r.put(p,u>.89f?cut(p,n,brass):gem(p,n,V(u*.09f,0,z)));
  });
 }
 void model(){
   boulder();load();
   for(int j=0;j<3;j++)for(int k:{-1,1})leg(j,k);
   body();
 }
};
#include "strata.hpp"
Frame exposure(int w,int h,float t){
 Stride m(t);
 V aim=m.torso+V(.541f+.444f*m.release,.144f-.182f*m.release,0);
 aim.y=land(aim.x)+.432f;
 V eye=aim+V(-1.91f+2.97f*t,.97f-.48f*sinf(pi*t)+.23f*m.release,3.61f+.48f*m.release);
 Cam lens(eye,aim,1.069f+.039f*s(.332f,.63f,t)-.061f*m.release);
 Raster a(w*2,h*2,lens);
 Sun shadow(aim,key,4.08f);
 Relief(shadow.depth,m,true).model();
 stonefield(shadow.depth,m,true);
 vista(a,m);
 ground(a,m);stonefield(a,m,false);fragments(a,m);
 Relief(a,m).model();
 for(int y=0;y<a.h;y++)for(int x=0;x<a.w;x++){
  int i=y*a.w+x;
  if(a.z[i]>9)continue;
  V p=eye+lens.ray((x+.5f)/a.w,(y+.5f)/a.w)*a.z[i];
  float d=shadow.test(p);
  float h=p.y-land(p.x);
  float shade=0;
  if(h<.15f){
   float dust=noise(p.x*93,p.z*83)*.67f+.39f*noise(p.x*183,p.z*117);
   a.p[i]+=V(23,15,8)*dust;
   float footprint=bell((p.x-m.x)/.283f)*bell(p.z/.267f);
   float body=bell((p.x-m.torso.x)/.377f)*bell(p.z/.29f);
   shade=(.82f*footprint+.55f*body)*s(.12f,.01f,h);
  }
  a.p[i]=a.p[i]*(V(1)-V(.63f,.62f,.43f)*d)*(1-shade);
 }
 auto out=a.down2();
 Frame copy=out;
 float focus=len(aim-eye);
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  float z=a.z[(y*a.w+x)*2];
  float b=s(.63f,1.94f,abs(z-focus));
  if(b==0)continue;
  V c={};float rad=(1.37f+1.62f*b)*w/1024.f;
  for(int j=0;j<12;j++){
   float angle=j*2.4f;float l=rad*sqrtf((j+.5f)/12);
   c+=copy.sample(x+cosf(angle)*l,y+sinf(angle)*l);
  }
  out.at(x,y)=mix(copy.at(x,y),c/12,b*.95f);
 }
 return out;
}
Frame shoot(int w,int h,int frame){
 float t=frame/143.f;
 Frame out=exposure(w,h,t-.061f/143);
 Frame next=exposure(w,h,t+.061f/143);
 for(int i=0;i<w*h;i++)out.p[i]=mix(out.p[i],next.p[i],.5f);
 grain(out,frame,2.23f,.48f);
 return out;
}
}
