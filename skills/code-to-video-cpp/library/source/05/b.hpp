// QUICK SILVER. Silvered surfaces with a bank of strip lights in the reflected world.
#pragma once
namespace silver {
V silver(float value){
 return V(1,1.004f,1.017f)*value+V(-1,0,1);
}
V reflect(V eye,V n){return n*(2*dot(n,eye))-eye;}
V mirror(V p){return V(p.x,-p.y,p.z);}
V joint(V foot,V thigh,float calf,float shin,V guide){
 V ray=thigh-foot,dir=norm(ray);float x=(len2(ray)+sq(calf)-sq(shin))/(2*len(ray));
 return foot+dir*x+norm(guide-dir*dot(guide,dir))*sqrtf(max(0.f,sq(calf)-sq(x)));
}
V bez(V a,V b,V c,V d,float u){
 float v=1-u;
 return a*cube(v)+b*(3*v*v*u)+c*(3*u*u*v)+d*cube(u);
}
struct Hunt{
 float t,weight,crouch,dive,hold,angle,jaw;
 V root,skull,front,top,side,grip,foot[2];
 V joints[193];
 Hunt(float time):t(time){
  weight=s(.05f,.29f,t);
  crouch=s(.18f,.44f,t)*s(.81f,.52f,t);
  dive=s(.389f,.483f,t)*s(.725f,.535f,t);
  hold=s(.476f,.514f,t);
  float recoil=s(.519f,.589f,t)*s(.701f,.595f,t);
  root=V(-.50f+.054f*weight+.03f*crouch+.066f*dive,.594f-.049f*crouch-.088f*dive,.008f*sinf(9*t));
  foot[0]=V(-.652f,-.079f,-.105f);
  foot[1]=V(-.519f+.264f*s(.027f,.246f,t),-.052f+.124f*sq(sinf(pi*s(.017f,.263f,t))),.083f);
  angle=keys<float>(t,{{0,-.348f},{.16f,-.270f},{.268f,-.514f},{.372f,-.565f},{.42f,-.712f},{.486f,-1.023f},{.535f,-1.012f},{.656f,-.685f},{.78f,-.299f},{.915f,-.097f},{1,-.219f}});
  float look=.083f*sinf(12*t)-.069f+.205f*hold-.034f*recoil;
  front=norm(V(cosf(angle),sinf(angle),look));side=norm(cross(front,Y));top=cross(side,front);
  skull=keys<V>(t,{{0,{.123f,.989f,.063f}},{.115f,{.166f,.947f,.09f}},{.186f,{.236f,.916f,.061f}},{.272f,{.174f,.842f,.082f}},{.357f,{.212f,.771f,.09f}},{.387f,{.202f,.784f,.086f}},{.411f,{.241f,.75f,.083f}},{.481f,{.548f,.275f,.055f}},{.524f,{.547f,.27f,.05f}},{.617f,{.441f,.553f,.04f}},{.75f,{.323f,.865f,.083f}},{.912f,{.217f,.996f,.071f}},{1,{.183f,.959f,.09f}}});
  jaw=keys<float>(t,{{0,.0015f},{.362f,.0015f},{.437f,.015f},{.468f,.035f},{.523f,.021f},{.604f,.022f},{.823f,.021f},{.941f,.020f},{1,.021f}});
  grip=skull+front*.355f;
  // A period of cosine curvature gives a continuous S with no folded cusp.
  // Solve its amplitude from the chord and keep every link the same length.
  joints[0]=root+V(.166f,-.012f,.012f);
  V end=skull-front*.043f-top*.013f;
  V delta=end-joints[0],across=norm(delta*V(1,0,1));
  float chord=len(delta),angle0=atan2f(delta.y,dot(delta,across));
  float lo=0,hi=2.26f,L=.869f;
  float phase=-.16f+.24f*crouch+.28f*dive;
  for(int pass=0;pass<19;pass++){
   float beta=.5f*(lo+hi),x=0;
   for(int k=0;k<192;k++){
    float phi=beta*cosf(tau*(k+.5f)/192+phase);
    x+=cosf(phi);
    if(pass==18){
     V T=across*cosf(angle0-phi)+Y*sinf(angle0-phi);
     joints[k+1]=joints[k]+T*(L/192);
    }
   }
   if(x*L/192.f>chord)lo=beta;else hi=beta;
  }
 }
 V path(float u)const{
  float x=sat(u)*192;int j=min(191,(int)x);
  return mix(joints[j],joints[j+1],x-j);
 }
};
struct Work {
 Raster &r;
 const Hunt& m;
 float t;
 bool reverse;
 V eye;
 Work(Raster& film,const Hunt& move,bool flip=false):r(film),m(move),t(m.t),reverse(flip),eye(r.cam.eye){}
 float silvered(V point,V normal,V tangent,float scratches=0){
  V v=norm(eye-point),n=normal;
  V h=norm(norm(V(.7f,.74f,-.26f))+v);
  float diffuse=32+123*sat(dot(n,V(.42f,.69f,.54f)))+19*sat(-n.y);
  if(diagnostic())return diffuse;
  V q=reflect(v,n);
  float rim=sq(1-sat(fabsf(dot(n,v))));
  float grooved=sat(1-fabsf(dot(h,tangent)));
  float strip=bell(q.x+.17f*q.y,.51f,.111f)*s(-.61f,.07f,q.y);
  float key=bell(q.y,.66f,.33f);
  float kick=bell(q.y,-.45f,.054f);
  float edge=bell(q.x,-.74f,.09f);
  float sheen=powf(grooved,6.f)*sat(.5f+dot(n,h));
  return (diffuse*.68f+19+31*key+177*strip+108*kick+89*edge+99*sheen+107*rim)*(1+.125f*scratches);
 }
 V light(V q,V n,V tangent,float exposure=1,float groove=0){
  return silver(exposure*silvered(q,n,tangent,groove));
 }
 void shins(){
  for(int j=0;j<2;j++){
   V knee=m.root+V(.042f+(j?.058f:-.039f),-.096f,j?.080f:-.083f);
   V ankle=joint(m.foot[j],knee,.325f,.303f,-X);
   float exposure=j?.68f:.35f;
   for(int part=0;part<2;part++){
    V p=part?knee:m.foot[j],q=ankle;
    r.sweep(72,14,[&](float u){
     float rr=.0116f+.0058f*bell(u,1,.087f)+.038f*part*s(.56f,.05f,u)+.001f*sinf(89*u);
     return ring(mix(p,q,u),rr,rr*.81f);
    },Z,[&](V v,V n,float u,float){return light(v,n,norm(q-p),exposure*(1-.32f*part*s(.67f,.13f,u)),cosf(89*u));});
   }
   r.pod(ankle,X*.017f,Y*.021f,Z*.015f,14,16,[&](V v,V n,V){return light(v,n,Y,exposure*.92f);});
   for(int k:{-1,0,1}){
    V rod=norm(V(.84f,.0f,.79f*k));
    r.sweep(20,8,[&](float u){return ring(m.foot[j]+rod*(u*(.15f-.045f*abs(k)))-Y*(.022f*u*u),.008f*(1-u*.92f));},Y,
      [&](V v,V n,float,float){return light(v,n,rod,.37f);});
   }
  }
 }
 void breast(){
  V f=norm(V(1,.105f-.319f*m.dive,.087f)),side=norm(cross(f,Y)),b=cross(side,f);
  V origin=m.root;
  r.net(107,101,[&](float u,float v){
   u=1-sq(1-u); float x=mix(-.506f,.302f,u),a=v*tau;
   float rad=knots<float>(u,{.001f,.038f,.071f,.095f,.127f,.16f,.183f,.180f,.164f,.118f,.002f});
   rad=mix(rad,.185f*sqrtf(max(.0f,1-sq((u-.72f)/.28f))),s(.64f,.80f,u));
   float bend=.075f*sq(1-u)-.027f*s(.79f,.98f,u);
   V w=origin+f*x+b*(cosf(a)*rad+bend)+side*(sinf(a)*rad*.829f);
   V n=norm(b*cosf(a)+side*sinf(a)+f*(u*.94f-.54f+1.69f*s(.78f,1,u)));
   return r.put(w,light(w,n,f,.75f,cosf(106*a+u*9)));
  });
  // Repoussé flight feathers. Project the vanes onto a curved folded wing.
  for(int sign:{-1,1}){
   for(int row=0;row<4;row++){
    int cnt=10+row*4;
    for(int j=0;j<cnt;j++){
     float u=(j+.13f)/cnt,level=row/3.f;
     float vx=mix(.148f,.244f,level)-.114f*u+.021f*sr(j+153);
     float vy=mix(-.017f,.071f,level)-.005f*u;
     float wx=mix(-.537f,-.135f,level)+.215f*u-.031f*level*u+.024f*sr(j+68*row);
     float wy=.111f-.245f*u+.044f*level+.012f*sr(96+j)*.53f;
     float thick=.022f+.013f*(1-level);
     r.net(26,12,[&](float q,float z){
      float lateral=z*2-1;
      float width=thick*sqrtf(max(.0f,sinf(pi*(q*.86f+.14f))))*sqrtf(s(1,.91f,q));
      float x=mix(vx,wx,q)+lateral*width*.21f;
      float y=mix(vy,wy,q)+.061f*sinf(q*pi)-lateral*width;
      float silhouette=sat(1.f-sq((x+.09f)/.559f)-sq((y-.054f)/.29f));
      float depth=.153f*sqrtf(silhouette)+.009f*(row+1)+.009f*(1-sq(lateral));
      depth*=.56f+.44f*s(0,.38f,q);
      depth-=.047f*s(.72f,1,q);
      V w=origin+f*x+b*y+side*(sign*depth);
      V n=norm(side*(float)sign+b*((y-.059f)*3-.57f*lateral)+f*(x*1.02f-.29f*q));
      V tangent=norm(f*(wx-vx)+b*(wy-vy+.061f*pi*cosf(pi*q)));
      float decoration=cosf(85*q+11*fabsf(lateral));
      float etched=s(.72f,.99f,fabsf(lateral));
      float shaft=bell(lateral/.12f);
      float tone=silvered(w,n,tangent,decoration)*(.65f+.24f*level+.11f*sr(j+77));
      if(!diagnostic())tone=tone*(1-.65f*etched)+36*shaft+31*s(.9f,1,z);
      return r.put(w,silver(tone));
     });
    }
   }
  }
  // The throat plumes fall from the shoulder under gravity and trail the lunge.
  for(int j=0;j<82;j++){
   Dice d(5001+j*37);
   float fraction=(j+.35f)/82,angle=-.4f+1.92f*fraction;
   float z=.165f*cosf(angle),yy=.168f*sinf(angle);
   V start=origin+f*(.142f+.071f*d.u())+b*(yy*.77f)+side*(z*.63f);
   V control1=origin+f*(.307f+.025f*d.u())+b*(yy*.71f-.018f)+side*(z*.88f);
   V control2=origin+f*(.194f+.087f*d.u())+b*(yy*.5f-.165f)+side*(z*1.31f);
   V end=origin+f*(.158f-.143f*d.u())+b*(yy*.34f-.22f+.046f*d.b()+.008f*sinf(t*21+angle))+side*(z*.73f+.026f*d.u());
   float r0=.0027f+.0034f*d.u(),brightness=.63f+.46f*d.u();
   r.sweep(30,5,[&](float u){
    return ring(bez(start,control1,control2,end,u),r0*(1-.96f*u*u),r0*.56f*(1-.96f*u));
   },Z,[&](V v,V n,float u,float){return light(v,n,norm(control2-start),brightness*(.75f+.25f*u));});
  }
  // Plumes carried aft. Different curvatures keep the trailing tips apart.
  for(int j=0;j<49;j++){
   Dice d(j*29+777);
   float y=d.b(),z=d.u(),reach=d.u(),phase=d.u()*tau;
   V start=origin+f*(.098f-.17f*z)+b*(.131f+y*.033f)+side*(.074f+.036f*y);
   V end=origin-f*(.38f+.25f*reach)+b*(.011f+.12f*y-.088f*reach+.021f*sinf(t*11+phase))+side*(.156f+.054f*z);
   V mid=mix(start,end,.5f)+b*(.194f+.046f*y)+side*.052f;
   r.sweep(38,4,[&](float u){
    V center=mix(mix(start,mid,u),mix(mid,end,u),u);
    return ring(center,(.0038f+.0015f*y)*(1-.97f*u),.0009f*(1-.75f*u));
   },Y,[&](V v,V n,float u,float){return light(v,n,f,.77f+.16f*y);});
  }
 }
 void neck(){
  V T,S,U,c;
  float rad=0;
  r.net(192,112,[&](float u,float v){
   if(v==0){
    T=norm(m.path(u+.0009f)-m.path(u-.0009f));S=norm(cross(T,Z));U=cross(S,T);
    c=m.path(u);
    rad=knots<float>(u,{.114f,.091f,.071f,.052f,.046f,.042f,.039f,.039f,.043f,.046f,.047f});
   }
   float a=v*tau;
   float rib=cosf(36*a+u*11+1.2f*sinf(15*u));
   V n=norm(U*(cosf(a)*1.11f)+S*sinf(a));
   V p=c+(U*(cosf(a)*.894f)+S*sinf(a))*(rad+.00053f*rib);
   V surface=norm(n+cross(n,T)*(.043f*rib));
   return r.put(p,light(p,surface,T,.99f,rib));
  });
 }
 void portrait(){
  float tip=.51f*s(.464f,.55f,t);
  V h=m.skull,f=m.front,u=m.top*cosf(tip)+m.side*sinf(tip),l=cross(f,u);
  r.pod(h,f*.111f,u*.069f,l*.062f,76,92,[&](V v,V n,V d){
   float dark=s(-.06f,.4f,d.x)*s(.43f,.09f,fabsf(d.y))*.86f;
   return light(v,n,f,1-dark,cosf(56*d.x+14*d.y));
  });
  for(int j=0;j<8;j++){
   float b=sr(133+j);
   V base=h-f*(.039f+.037f*ur(j))+u*(.051f+.014f*b)+l*(.018f*b);
   V end=h-X*(.21f+.18f*ur(6+j))+Y*(-.045f+.074f*b+.051f*m.dive+.025f*sinf(t*14+2*b))+Z*(.045f*b);
   r.sweep(48,6,[&](float q){
    return ring(bez(base,base-f*.086f+u*.004f,end+X*.10f+Y*.046f,end,q),(.0047f+.003f*b)*(1-.959f*q));
   },Z,[&](V v,V n,float,float){return light(v,n,f,1.05f);});
  }
  for(int sign:{-1,1}){
   V n=norm(l*(float)sign+f*.26f+u*.19f);
   V at=h+f*.039f+u*.009f+l*(sign*.054f);
   V tangent=norm(cross(u,n));
   r.pod(at,tangent*.023f,u*.021f,n*.009f,30,42,[&](V w,V nn,V d){
    return light(w,nn,f,.43f+.12f*noise(d.x*44,d.y*41));
   });
   r.pod(at+n*.005f,tangent*.0178f,u*.0173f,n*.008f,34,50,[&](V w,V nn,V d){
    float flash=.87f+.08f*noise(d.x*19,d.y*19);
    return V(252,191,65)*(flash+.05f*dot(nn,Y));
   });
   V pupil=at+n*.012f+tangent*(sign*.0026f)-u*.0021f;
   r.pod(pupil,tangent*.0105f,u*.0105f,n*.005f,22,28,[&](V v,V nn,V){return silver(5+34*sat(dot(nn,Y)));});
   r.oval(pupil+u*.0038f+n*.0042f+tangent*(.003f*sign),X*.0027f,Y*.0027f,Z*.0027f,V(250),7,9);
  }
  for(int sign:{-1,1}){
   r.net(92,32,[&](float q,float z){
    float scale=powf(max(0.f,1-q),.72f),ph=z*tau;
    float width=(sign>0?.018f:.0115f)*scale;
    float x=.064f+.355f*q;
    V p=h+f*x+u*(sign*(width*.95f+m.jaw*q/.82f+width*cosf(ph)))+l*(.029f*scale*sinf(ph));
    V n=norm(u*(sign*cosf(ph))+l*sinf(ph));
    float brightness=.57f+.21f*cosf(pi*6*z)+.26f*s(.29f,.015f,q);
    float metal=silvered(p,n,f,cosf(144*q))*(brightness+.16f*sign);
    if(cosf(ph)<-.46f)metal*=.23f;
    return r.put(p,silver(metal));
   });
  }
 }
#include "bcatch.hpp"
 void draw(){shins();breast();neck();portrait();catchFish();spray();}
};
void water(Raster& a,Raster& image,const Hunt&m){
 for(int y=0;y<a.h;y++)for(int x=0;x<a.w;x++){
  V d=a.cam.ray((x+.5f)/a.w,(y+.5f)/a.w);
  float range=-a.cam.eye.y/d.y;
  int idx=y*a.w+x;
  if(d.y>=0||range>a.z[idx])continue;
  V p=a.cam.eye+d*range;
  float ring=0;
  if(range>20.f)continue;
  for(int j=0;j<3;j++){
   V source=j==0?m.foot[0]:V(j==1?-.519f:-.255f,0,.083f);
   float d0=len((p-source)*V(1,0,1));
   float life=j==0?.74f:j==1?s(.25f,.07f,m.t):s(.168f,.213f,m.t);
   float size=j==2?.169f+.12f*s(.2f,.27f,m.t):.264f;
   ring+=sinf(d0*86-m.t*12)*bell(d0/size)*life;
  }
  float distance=len((p-V(.737f,0,.051f))*V(1,0,1));
  float wake=0;
  for(int j=0;j<2;j++){
   float age=m.t-(j?.535f:.4685f);
   if(age>=0){
    float delta=distance-age*1.98f;
    wake+=s(0,.008f,age)*(sinf(91*delta)+.49f*sinf(124*delta+.35f))*bell(delta/(.043f+.29f*age))*s(.51f,.12f,age);
   }
  }
  V fish=V(.741f,0,.027f)+V(.73f*(.487f-m.t),0,.095f*sinf(16*m.t+1.6f));
  float approach=bell(m.t,.331f,.119f)*s(.482f,.459f,m.t);
  float trace=len((p-fish)*V(.44f,0,1));
  wake+=approach*bell(trace/.167f)*sinf(128*trace-22*m.t);
  float q=noise(p.x*24,p.z*41+m.t*.7f);
  float z=noise(p.x*7,p.z*17-m.t);
  float wash=q*.33f+z*.76f+ring*.43f+wake*2.045f;
  float rx=(x+.5f)*image.w/a.w+wash*3, ry=(a.h-y-.5f)*image.h/a.h+wash*8;
  V c=image.sample(rx,ry);
  float reflectedDepth=image.z[std::clamp((int)ry,0,image.h-1)*image.w+std::clamp((int)rx,0,image.w-1)];
  if(reflectedDepth<range-.08f)c*=s(-.22f,-.08f,reflectedDepth-range);
  float leave=s(.24f,0.f,m.t)*.47f+.69f;
  V shadow=a.p[idx];
  float caustic=7+4*wash+85*sq(sat(ring))*leave+128*sq(sat(wake))*(.75f+.28f*q)+13*s(.48f,.89f,q);
  V under=c*.68f+silver(caustic+22*s(.99f,.35f,trace/.06f)*approach);
  if(a.z[idx]<1.e7f)under=mix(under,shadow,.61f*s(.34f,0.f,a.z[idx]-range)*(1-s(.03f,.15f,abs(q))*.16f));
  a.p[idx]=mix(a.p[idx],under,s(16.f,5.2f,range));
 }
}
Frame exposure(int w,int h,float t){
 Hunt m(t);
 V eye(.26f-.46f*t,1.041f,3.77f),look(.012f+.09f*m.dive,.527f-.173f*m.dive,0);
 float focal=1.493f+.129f*t;
 Raster image(w,h,Cam(mirror(eye),mirror(look),focal));
 Raster a(2*w,2*h,Cam(eye,look,focal));
 Raster scenery(w,h,a.cam);
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  float x=i/float(w),y=j/float(w);
  float fog=bell((x-.704f)/.24f)*bell((y-.122f)/.116f);
  scenery.at(i,j)=silver(9+19*fog+2*noise(x*5,y*11));
 }
 Work(scenery,m).reeds();Work(image,m,true).reeds();
 for(int y=0;y<a.h;y++)for(int x=0;x<a.w;x++){
  float X=x*.5f,Y=y*.5f;
  a.at(x,y)=(scenery.sample(X-.68f,Y)+scenery.sample(X+.68f,Y)+scenery.sample(X,Y+.68f)+scenery.sample(X,Y-.68f)+scenery.sample(X,Y)*2)/6;
 }
 Work(a,m).draw();Work(image,m,true).draw();
 water(a,image,m);
 return a.down2();
}
Frame shoot(int w,int h,int frame){
 int count=frame>=57&&frame<=70?5:frame>=76&&frame<=95?2:1;
 Frame out(w,h);
 for(int i=0;i<count;i++){
  float shutter=count==5?.155f:.128f;
  float t=(frame+((i+.5f)/count-.5f)*shutter)/143;
  Frame next=exposure(w,h,t);
  for(int j=0;j<w*h;j++)out.p[j]+=next.p[j]/float(count);
 }
 grain(out,frame,1.65f,.57f);
 return out;
}
}
