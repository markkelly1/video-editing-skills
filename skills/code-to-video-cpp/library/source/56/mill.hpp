#pragma once
#include "atelier.hpp"
const V soot=rgb(0x1a2026),slate=rgb(0x434848),steel=rgb(0x92988e),silver=rgb(0xd1cec4),amber=rgb(0xedad1d),redOx=rgb(0xbb3820),dusk=rgb(0x334454);
V foundry(Surface q,V key,float vis,float ao,V top=V(.53f,.61f,.63f),V warm=V(1.06f,.79f,.49f)){
 V n=q.n,p=q.p,v=q.view,r=refl(-v,n);
 float sun=pos(dot(n,key)*.86f+.14f)*vis;
 float edge=pow4(1-dot(n,v));
 V sky=top*(.59f+.37f*pos(n.y)+.17f*pos(n.z));
 float half=dot(n,unit(v+key));
 V c=q.c*(sky+warm*sun);
 float line=g(r.x,-.59f,.074f)+g(r.y,.52f,.133f)+.6f*g(r.y,-.24f,.075f);
 if(q.mat==STEEL||q.mat==GOLD||q.mat==CHROME||q.mat==IRON){
  float dirt=.71f+.25f*value(q.u*.73f,q.v*.86f);
  float streaks=.78f+.22f*value(q.u*.18f,q.v*3.9f);
  V env=mix(V(36,30,26),V(107,161,198),S(-.2f,.45f,r.y));
  V room=env+cream*(.63f*line+spec(half,36)*1.14f*vis+edge*.21f);
  c=mix(c,room,q.mat==CHROME?.87f:q.mat==IRON?.23f:.58f);
  c=c*(dirt*streaks+.36f)+V(249,211,144)*spec(half,109)*vis;
 }else if(q.mat==LACQUER||q.mat==SATIN){
  c+=cream*(.36f*spec(half,18)+.67f*spec(half,125))*vis+V(72,79,86)*(edge+.31f*line);
 }else if(q.mat==BULB||q.mat==GLINT)return q.c*(1.1f+.47f*dot(n,v));
 else if(q.mat==RUBBER)c+=V(23,24,26)*(edge+spec(half,19));
 else c+=V(26,31,32)*(edge+.18f*spec(half,24));
 return c*ao;
}
void bolt(Studio&s,V p,V n,float r,V c=steel){
 s.cylinder(p,p+n*r*.37f,r*1.36f,r*1.36f,slate,IRON,10);
 s.cylinder(p+n*.34f*r,p+n*1.12f*r,r,r,c,STEEL,6);
}
void wound(Studio&s,V a,V b,float r,float radius,int turns,V c){
 Frame f=lookZ(a,b);
 s.tube(turns*12,6,STEEL,c,[&](float q){return mix(a,b,q)+f.dir(xy(q*tau*turns))*radius;},r);
}
void pipe(Studio&s,V a,V b,V c,V d,float r,V col=steel){
 s.sweep(a,b,c,d,r,col,IRON,23,9);
 for(int k:{0,1}){
  V p=k?a:d,u=unit(k?b-a:c-d);
  s.cylinder(p,p+u*r*2,r*1.34f,r*1.32f,silver,STEEL,10);
  s.cylinder(p+u*r*1.3f,p+u*r*1.9f,r*1.58f,r*1.58f,brass,GOLD,6);
 }
}
