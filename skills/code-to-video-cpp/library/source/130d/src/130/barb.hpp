#pragma once
#include "pair.hpp"
void Pair::Bird::fibres(Stage& S)const{
 // Head down flows from the bridge over the crown. Break the cheek markings
 // into separate strands, keeping the iris polished and the brow legible.
 RNG F{19104u};
 for(int i=0;i<42019;i++){
  float a=(i*.61803398875-std::floor(i*.61803398875))*TAU;
  float y=(i+.5f)*2.f/42019-1;
  V p=crown(a,y);
  V n=unit(cross(crown(a+.004f,y)-crown(a-.004f,y),crown(a,y+.003f)-crown(a,y-.003f)));
  float protect=sqrt(sq((p.z-.147f)/.158f)+sq((p.y-.048f)/.151f));
  float size=.052f+.021f*noise3(p*17)+.023f*F.s();
  V tangent=V(.42f*F.s(),.41f*y-.11f+.162f*F.s(),-1);
  float color=F.span(.74f,1.15f);
  V N=A(n);
  float view=dot(N,-S.eye.n);
  if(view<-.42f)continue;
  if(protect<.92f&&abs(p.x)>.18f)continue;
  float l=size*mix(.23f,1.f,ss(.96f,1.44f,protect));
  tangent=unit(tangent-n*dot(tangent,n)+n*.36f);
  V u=loc(p-n*.006f),v=loc(p+tangent*l);
  V c=markings(p);
  c*=V(.68f,.611f,.701f)+V(.72f,.48f,.25f)*sat(dot(N,key));
  c+=V(2.61f,1.01f,.226f)*sq(sat(1-view))*sat(.21f+dot(N,sol));
  S.hair(u,v,.00169f,c*color,.96f,true);
 }
 F.state=73971u;
 for(const auto &q:plumes){
  int count=q.type==AURORA?50:(q.type==WING?32:10);
  for(int i=0;i<count;++i){
   for(float d:{-1.f,1.f}){
    float u=(i+.5f+.43f*F.s())/count;
    float hi=F.span(1.035f,1.276f);
    float lo=F.span(.51f,.89f);
    V a=q.point(d*lo,u);
    V b=q.point(d*hi,min(.998f,u+.041f));
    float l=F.span(.76f,1.21f);
    V base=mix(q.c,q.tint,ss(.14f,.82f,u));
    float view=sat(dot(q.N,-S.eye.n));
    float rim=sq(sat(1-view));
    V c=base*l+V(.37f,.169f,.066f)*rim;
    if(q.type==AURORA){
     c+=V(1.22f,.50f,.141f)*ss(.45f,.97f,u);
     S.hair(a,b,.00171f,c,.81f,true);
    }else{
     S.hair(a,b,.00139f,c,.639f,true);
    }
   }
  }
 }
}
