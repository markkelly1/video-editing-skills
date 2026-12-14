#pragma once
#include "darkroom.hpp"
// Three long windows plus a warm kick for the model-making scenes.
V windows(V r,V p){
 float u=r.x+.056f*p.x-.21f*r.y,v=r.y+.038f*p.y;
 float a=sm(.2f,.094f,abs(u+.35f))*sm(-.46f,.28f,v);
 float b=sm(.13f,.041f,abs(u-.813f))*sm(-.63f,-.19f,v);
 float c=sm(.188f,.048f,abs(v-.718f+.21f*u));
 float d=sm(.171f,.045f,abs(v+.61f+.13f*u));
 return V(.031f,.062f,.123f)*sm(-.77f,.32f,r.z)+V(.75f,1.f,1.48f)*a+V(1.28f,.75f,.43f)*b
       +V(1.1f,1.12f,1.19f)*c+V(.108f,.319f,.685f)*d;
}
V finish(Hit h,V key,V base,float gloss=.05f,float ambient=.28f){
 float direct=h.sh*sat(dot(h.n,key)),edge=q4(h.fres),sun=q32(sat(dot(h.r,key)));
 float shade=ambient*(.89f+.46f*h.n.y)+direct;
 V c=base*shade+windows(h.r,h.p)*(gloss+.29f*edge)+V(1.36f,1.17f,.9f)*(sun*h.sh*gloss*2.4f);
 return c*h.ao;
}
V brightMetal(Hit h,V key,V colour=V(.72f,.84f,1.07f),float polish=.81f){
 V environment=windows(h.r,h.p);
 float spec=1.17f*q64(sat(dot(h.r,key)));
 return colour*(V(.064f+.132f*sat(h.n.y)+.16f*h.sh*sat(dot(h.n,key)))+(environment+V(spec))*polish)*h.ao*(.57f+.43f*h.sh);
}
