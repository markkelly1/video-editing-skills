#pragma once
#include "bench.hpp"
// A round brilliant. The polished faces are the surviving polygons of
// intersecting half-spaces. The same planes bound each internal light path.
namespace aurelia {
struct Plane{V n;float h;};
struct Cut{
 vector<Plane> p;
 vector<array<V,3>> tr;
 vector<V> normals;
 using Quad = float __attribute__((ext_vector_type(4)));
 struct Clips{Quad x,y,z,h;};
 vector<Clips> slices;
 Cut(){
  p.push_back({Z,.325f});p.push_back({-Z,.863f});
  auto plane=[&](float phi,float theta,float r,float z,int sign){
   float a=pi*theta/180;V n=dir(phi)*sinf(a)+Z*(cosf(a)*sign);p.push_back({n,sinf(a)*r+z*n.z});
  };
  for(int j=0;j<8;j++){float a=pi*j/4;
   plane(a,34.9,.986f,0,1);
   plane(a+pi/8,21.f,.578f,.325f,1);
   plane(a,41.4,.969f,-.034f,-1);
   for(int s:{-1,1}){
    plane(a+s*pi/16,42.1,.982f,0,1);
    plane(a+s*pi/16,43,.982f,-.033f,-1);
    plane(a+s*pi/16,90,.982f,0,1);
   }
  }
  for(unsigned i=0;i<p.size();i++){
   V n=p[i].n,o=n*p[i].h,u=perp(n)*2.5f,v=cross(n,u);
   vector<V> poly={o+u+v,o-u+v,o-u-v,o+u-v};
   for(unsigned j=0;j<p.size();j++)if(j!=i&&!poly.empty()){
    vector<V> q;
    V a=poly.back();float d=dot(p[j].n,a)-p[j].h;
    for(V b:poly){float e=dot(p[j].n,b)-p[j].h;
     if((d<=0)!=(e<=0))q.push_back(mix(a,b,d/(d-e)));
     if(e<=0)q.push_back(b);a=b;d=e;
    }
    poly=std::move(q);
   }
   for(int j=2;j<int(poly.size());++j){
    tr.push_back({poly[0],poly[j-1],poly[j]});normals.push_back(n);
   }
  }
  while(p.size()%4)p.push_back(p.back());
  for(int j=0;j<int(p.size());j+=4){Clips c;
   for(int l=0;l<4;++l){auto v=p[j+l];c.x[l]=v.n.x;c.y[l]=v.n.y;c.z[l]=v.n.z;c.h[l]=v.h;}
   slices.push_back(c);
  }
 }
 float exit(V o,V d,V& N)const{
  Quad best=0,idx=0,id={0,1,2,3};
  for(auto f:slices){
   Quad dist=f.h-(o.x*f.x+o.y*f.y+o.z*f.z);
   Quad rate=(d.x*f.x+d.y*f.y+d.z*f.z)/__builtin_elementwise_max(dist,Quad(.000001f));
   idx=rate>best?id:idx;best=__builtin_elementwise_max(rate,best);id+=4;
  }
  int j=best[0]>best[1]?0:1,k=best[2]>best[3]?2:3;if(best[k]>best[j])j=k;
  N=p[(int)idx[j]].n;return 1/best[j];
 }
};
struct Stone{
 V o,rad;
 Basis b;
 bool ruby;
 V local(V p)const{return b.from(p-o)/rad;}
 V point(V p)const{return o+b.to(rad*p);}
 V normal(V n)const{return unit(b.to(n/rad));}
};
constexpr int gold=1,oldgold=2,platinum=3,gunmetal=4,ebony=5,velvet=6,jade=7,claw=8,stones=12;
struct Lamp{
 V p,u,v,color;
 float x,y,shape;
 Lamp(V a,V c,float x,float y,float shape=.09f,float twist=0):p(unit(a)),color(c),x(1/x),y(1/y),shape(shape){
  Basis b=axis(a).spin(twist);u=b.x;v=b.y;
 }
 V operator()(V d)const{
  float c=dot(p,d);if(c<.01f)return V();
  float a=abs(dot(u,d))*x,b=abs(dot(v,d))*y;
  return color*step(c+shape,c-shape,max(a,b));
 }
};
struct Room{
 vector<Lamp> lamps;
 float turn;
 Room(float t):turn(-.4f+.6f*t){
  // Barn doors close the high panel into a strip during the turn.
  // A low warm return remains over the rest of the diffuser.
  float doors=step(.60f,.744f,t);
  lamps={
   {{-.35f,-.62f,1},V(1,.90f,.79f)*4.2f,.352f,.095f,.125f,.43f},
   {{.52f,.36f,1},V(.7f,.89f,1)*4.5f,.161f,.483f,.095f,-.5f},
   {{-.68f,.52f,.34f},V(1,.85f,.64f)*5.f,.80f,.12f,.07f,.07f},
   {{.5f,-.9f,.24f},V(1,.85f,.60f)*1.9f,.5f,.32f,.035f,.25f},
   {{-.86f,-.03f,.07f},V(1,.95f,.94f)*8.2f,.09f,.73f,.09f,.36f},
   {{.82f,-.13f,-.11f},V(.52f,.68f,1)*2.f,.26f,.55f,.2f,-.17f},
   {{.82f,.85f,.00f},V(1,.92f,.86f)*8.2f,.076f,.28f,.04f,-.5f},
   {{-.18f,.65f,.90f},V(.94f,.97f,1)*(16-5.3f*doors),.09f,.064f-.052f*doors,.035f+.193f*doors},
   {{-.18f,.65f,.90f},V(1,.47f,.29f)*(1.8f*doors),.09f,.064f,.035f},
   {{.12f,.96f,.2f},V(1,.91f,.65f)*.65f,.21f,.40f,.13f},
   {{-.23f,-.85f,-.18f},V(.45f,.65f,1)*2,.10f,.37f,.09f}
  };
 }
 V env(V d)const{
  float s=sinf(turn),c=cosf(turn);d={c*d.x+s*d.y,c*d.y-s*d.x,d.z};
  V clr=mix(V(.025f,.013f,.013f),V(.052f,.073f,.110f),sat(.44f+d.z));
  clr+=V(.20f,.11f,.04f)*step(.36f,.04f,abs(d.z+.31f));
  for(auto& l:lamps)clr+=l(d);return clr;
 }
 V interior(V d,V hit,bool ruby)const{
  V cl=env(d);
  if(d.z<0){
   float line=hit.z*2+d.x*2-d.y;
   float fire=.35f+3.3f*sq(sat(1.5f-abs(line)));
   cl+=mix(V(1,.57f,.12f),V(.8f,.9f,1),ruby?0.f:.50f)*fire*(-d.z);
  }
  return cl;
 }
 V jewel(Cut const& cut,Stone const& gem,V pos,V dir,V norm)const{
  V refl=env(reflect(dir,norm));
  bool ruby=gem.ruby;
  float weight=(ruby?.076f:.163f),f=weight+(1-weight)*fifth(1+dot(dir,norm));
  V absorption=ruby?V(.165f,2.62f,1.93f):V(.09f,.045f,.032f);
  V body=ruby?V(.137f,.0007f,.006f):V(.085f,.125f,.18f);
  if(control)return mix(body*(.43f+1.15f*sat(dot(norm,unit(V(-.2f,.6f,1))))),refl,f);
  V P=gem.local(pos),clr;
  const int splits=gem.rad.x>.10f?3:1;
  for(int q=0;q<splits;q++){
   float ior=(ruby?1.76f:2.417f)+(q-1)*(ruby?.009f:.024f);
   V ray=refract(dir,norm,1/ior),p=P;
   float path=0,through=1;
   V sum;
   for(int j=0;j<7;j++){
    V N,rd=gem.b.from(ray)/gem.rad;float s=cut.exit(p,rd,N);p+=rd*s;
    path+=s/gem.rad.x;N=gem.normal(N);
    float ct=dot(N,ray),sqc=1-ior*ior*(1-ct*ct);
    if(sqc>.0001f){
     float co=sqrtf(sqc);
     V out=ray*ior+N*(co-ior*ct);
     float R=weight+(1-weight)*fifth(1-co);
     sum+=interior(out,p,ruby)*expv(absorption*-path)*(through*(1-R));
     through*=R;if(through<.15f||j>=3)break;
    }
    ray=reflect(ray,N);p*=.999965f;
   }
   sum+=body*(.27f+.42f*through);
   if(splits==1)clr=sum;else clr[q]=sum[q];
  }
  if(ruby){
   // Rutile silk is fixed in the crystal. Sample two depths along
   // the transmitted ray so the fine needles slip against one another.
   V r=gem.b.from(refract(dir,norm,1.f/1.76f));
   float dust=0;
   for(int i=0;i<2;i++){
    V h=P+r*((P.z+.12f+.246f*i)/max(.1f,-r.z));
    V a=::dir(.35f+pi*i*.333333f);float x=dot(h,a),y=dot(h,cross(a,Z));
    float silk=sq(sq(noise(x*14,y*213)));
    float veil=sq(noise(x*3.8f,y*5.2f));
    dust+=veil*(.014f+.096f*silk+.19f*step(.77f,.98f,noise(x*106,y*91)));
   }
   clr+=V(1,.113f,.074f)*dust;
   refl*=.56f+.44f*step(.72f,.92f,-dot(norm,dir));
  }
  return mix(clr,refl,f);
 }
};
} // namespace
