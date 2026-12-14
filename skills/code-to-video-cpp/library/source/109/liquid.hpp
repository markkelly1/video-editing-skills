#pragma once
namespace liquid {
V refract(V d,V n,float eta){
   float c=-dot(n,d);if(c<0){n=-n;c=-c;}
   float k=1-eta*eta*(1-c*c);
   return k<0?reflect(d,n):norm(d*eta+n*(eta*c-sqrtf(k)));
}
float schlick(float c,float r=.04f){return r+(1-r)*sq(sq(1-sat(c)))*(1-sat(c));}
V softbox(V r){
   // Three long reflected windows, a black card and a pale skylight.
   auto bar=[&](float x,float w,float b=.019f){return s(w+b,w-b,abs(x));};
   float near=s(-.18f,.18f,r.z),up=s(-.7f,.24f,r.y);
   float strip=bar(r.x+.61f-.031f*r.y,.071f)*near+bar(r.x+.037f*r.y-.71f,.041f)*near;
   float rear=bar(r.x-.34f+.092f*r.y,.095f)*(1-near);
   return V{30,44,47}+V{241,249,255}*(strip*1.62f+up*.36f+bar(r.y-.49f+.23f*r.x,.053f,.045f)*.92f)
      +V{255,217,149}*(rear*1.73f+bar(r.y+.12f,.028f)*.44f);
}
float lum(V c){return .31f*c.x+.59f*c.y+.1f*c.z;}
struct Plate {
  Stage&A;vector<V> background;vector<Depth> depth;
  Plate(Stage& a):A(a),background(a.image),depth(a.depths){a.reset();}
  V at(float x,float y)const{return A.plate(background,x,y);}
  int index(Hit h)const{return h.x/A.ss+h.y/A.ss*A.w;}
  template<class Shade>void overlay(Shade shader){
    A.expose([&](Hit h){int i=index(h);return depth[i].z<h.z-.002f?background[i]:shader(h);},
      [&](int x,int y){return background[x+y*A.w];},false);
    for(int i=0;i<int(A.depths.size());i++)if(depth[i].z<A.depths[i].z)A.depths[i]=depth[i];
  }
};
}
