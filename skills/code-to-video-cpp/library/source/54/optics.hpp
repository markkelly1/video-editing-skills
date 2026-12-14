#pragma once
#include "atelier.hpp"
const V pith=rgb(0xffebaf),charcoal=rgb(0x182030),jade=rgb(0x226257),scarlet=rgb(0xc82825),silver=rgb(0xc3c8c1),orange=rgb(0xe4621e);
V lensFinish(Surface q,V l,float visibility,float ao){
 V n=q.n,v=q.view,p=q.p,r=refl(-v,n);
 float edge=pow4(1-dot(v,n));
 float nd=pos(dot(n,l)*.79f+.23f)*visibility;
 float glance=dot(n,unit(v+l));
 float stripe=g(r.x,.54f,.09f)+g(r.y,.31f,.057f)+g(r.y,-.66f,.08f);
 V c=q.c*(V(.44f,.39f,.47f)+V(.8f,.78f,.61f)*nd+V(.03f,.09f,.12f)*pos(n.y));
 if(q.mat==GOLD||q.mat==STEEL||q.mat==CHROME||q.mat==GEM){
  c+=q.c*(.68f*stripe+.29f*g(r.z,-.21f,.18f))+chalk*(.56f*spec(glance,34)+1.13f*spec(glance,136)+.34f*edge);
 }else if(q.mat==LACQUER||q.mat==SATIN)c+=cream*(.17f*edge+.16f*stripe+.4f*spec(glance,46));
 else if(q.mat==FACE)c+=V(53,33,16)*spec(glance,24)+V(32,48,58)*edge;
 else if(q.mat==EYE)c=q.c*(.79f+.24f*nd)+V(11,13,21)*pos(n.x);
 else if(q.mat==BULB||q.mat==GLINT)return q.c*(1.16f+.46f*dot(n,v));
 else if(q.mat==HAIR)c+=V(48,24,13)*spec(glance,18);
 else if(q.mat==CLOTH||q.mat==WEAVE)c=c*(1+.043f*sn(4.31f*q.u)*sn(q.v*4.27f))+V(27,24,22)*edge;
 else c+=V(12,16,24)*edge;
 return c*ao;
}
void mitten(Studio&s,Frame f,V skin,float grasp,float scale=1){
 f.x*=scale;f.y*=scale;f.z*=scale;
 Local h(s,f);
 s.egg({0,.8f,0},{4.8f,5,2.32f},skin,FACE,15,10);
 for(int k=0;k<4;k++){
  float x=k-1.5f;
  V a(x*2.1f,3,0),b(x*2.32f,7.3f-.57f*x*x,.32f),c(2.38f*x,10.53f-.79f*x*x-grasp,1+1.6f*grasp),d(x*2.47f,12.3f-.93f*x*x-3*grasp,1.61f+3.7f*grasp);
  s.sweep(a,b,c,d,[&](float u){return 1.25f-.41f*u;},skin,FACE,9,7);
  s.egg(d,{.83f,1.04f,.83f},skin,FACE,8,6);
  s.egg(d-Z*.67f,{.51f,.64f,.24f},mix(skin,chalk,.37f),LIPS,7,5);
 }
 s.sweep({-3,0,0},{-6.1f,1,0},{-6.2f,4,1.87f},{-5.13f,6.43f,3.3f},1.61f,skin,FACE,9,7);
 s.egg({-5.13f,6.43f,3.3f},{1.5f,1.8f,1.54f},skin,FACE,9,6);
}
V sample(const vector<V>& image,int w,int h,float x,float y){
 int a=clamp(int(x),0,w-2),b=clamp(int(y),0,h-2);float u=sat(x-a),v=sat(y-b);
 return mix(mix(image[a+w*b],image[a+1+w*b],u),mix(image[a+w*(b+1)],image[a+1+w*(b+1)],u),v);
}
