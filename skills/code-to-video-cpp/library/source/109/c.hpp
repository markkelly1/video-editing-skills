#pragma once
#include <unordered_map>
namespace coil {
const V orange=rgb(0xff6919),gum=rgb(0x225666),fork=rgb(0xd3dfcc),metal=rgb(0x88adb6);
enum {SILICONE=20,BELT,CLEAT,HOUSING,DARK};
constexpr float radius=.136f,diam=2*radius,rail=.775f;
float integral(float lo,float hi,float t){
  float u=sat((t-lo)/(hi-lo));
  return (hi-lo)*u*u*u*(1-.5f*u)+max(0.f,t-hi);
}
float advance(float f){
  return .088f*f-.083f*integral(31,62,f)+.081f*integral(105,125,f);
}
float wall(){return -advance(109)-.673f;}
struct Rod {
  // Frozen particles remain in belt coordinates. A local height solve uses previous
  // layers as unilateral constraints, then a curvature pass rounds each landing.
  static constexpr int first=-76,last=155,steps=10;
  static constexpr int N=(last-first)*steps+1;
  array<V,N> p;
  array<float,N> mass{},bed{},travel{};
  unordered_map<int,vector<int>> cells;
  vector<vector<int>> below;
  int key(int x,int z)const{return x*2089+z;}
  Rod():below(N){
     for(int i=0;i<N;i++){
       float f=first+i/float(steps),k=s(34,65,f)-s(115,126,f);
       float phi=tau*(f+2.3f)/11.91f;
       float x=-advance(f)+mix(.072f*sin(2*phi),.492f*cosf(phi),k)-.156f*pulse(119,123,127,134,f);
       float z=mix(.677f,.496f,k)*sinf(phi);
       float d=abs(x-wall())-.079f;
       float y=d<radius?rail+sqrtf(max(0.f,radius*radius-sq(max(0.f,d)))):radius;
       p[i]={x,y,z};bed[i]=y;
       if(i)travel[i]=travel[i-1]+len((p[i]-p[i-1])*V{1,0,1});
       int u=floorf(x/diam),v=floorf(z/diam);
       if(!control)for(int a=-1;a<=1;a++)for(int b=-1;b<=1;b++){
          for(auto j:cells[key(u+a,v+b)]){
            if(travel[i]-travel[j]<.382f)continue;
            float sep=sq(x-p[j].x)+sq(z-p[j].z);
            if(sep<sq(diam*.99f))below[i].push_back(j);
          }
       }
       cells[key(u,v)].push_back(i);
     }
     auto support=[&](int i){
        float h=bed[i];
        for(int j:below[i]){
          float dz=sqrtf(max(.0001f,sq(diam*.99f)-sq(p[i].x-p[j].x)-sq(p[i].z-p[j].z)));
          h=max(h,p[j].y+dz);
        }
        return h;
     };
     for(int i=0;i<N;i++)p[i].y=support(i);
     for(int pass=0;pass<10;pass++){
       for(int i=1;i<N;i++)p[i].y=max({p[i].y,support(i),p[i-1].y-1.24f*(travel[i]-travel[i-1])});
       for(int i=N-2;i>=0;i--)p[i].y=max(p[i].y,p[i+1].y-1.24f*(travel[i+1]-travel[i]));
     }
     for(int pass=0;pass<140;pass++){
       for(int i=1;i<N-1;i++){
         float l=max(.0001f,travel[i]-travel[i-1]),r=max(.0001f,travel[i+1]-travel[i]);
         float bend=(p[i-1].y*r+p[i+1].y*l)/(l+r);
         p[i].y=max(support(i),mix(p[i].y,bend,.74f)-.0009f);
       }
     }
     for(int i=1;i<N;i++)mass[i]=mass[i-1]+len(p[i]-p[i-1]);
  }
  V sample(float f)const{
    float x=(f-first)*steps;int i=clamp(int(x),0,N-2);return mix(p[i],p[i+1],frac(x))+X*advance(f);
  }
  array<V,4> pendant(float f,float u)const{
    float t=u/steps+first;
    V P=sample(t)+X*(advance(f)-advance(t));
    V T=norm(P-(sample(t-.32f)+X*(advance(f)-advance(t-.32f))));
    float flop=pulse(117.1f,119.3f,123.5f,125.1f,t);
    V a=P+T*(.352f+.07f*flop)+V{-.102f,.07f,.046f}*flop;a.y=max(a.y,radius);
    V b{.032f*P.x,max(P.y+.475f,2.306f),.064f*P.z};
    b=mix(b,P+V{-1.24f,.56f,.44f},flop);
    return {P,a,b,V{0,3.417f,0}};
  }
  static V pendantPoint(V P,V a,V b,V tap,float t){
     V tail=tap-Y*.673f;
     return mix(bez(P,a,b,tail,t),bez(a,b,tail,tap,t),t);
  }
  float paid(float f,float u)const{
     int j=int(u);
     float L=mix(mass[j],mass[j+1],frac(u));
     auto [P,a,b,tap]=pendant(f,u);
     V prev=P;
     for(int i=1;i<=36;i++){V q=pendantPoint(P,a,b,tap,i/36.f); L+=len(q-prev);prev=q;}
     return L;
  }
  float solve(float f)const{
    float l=(-7-first)*steps,r=(154-first)*steps;
    float goal=paid(0,-first*steps)+.27765f*f;
    for(int j=0;j<22;j++){
      float u=(l+r)*.5f;if(paid(f,u)>goal)r=u;else l=u;
    }
    return (l+r)*.5f;
  }
  vector<V> path(float f)const{
    float u=solve(f);int end=int(u);
    float shift=advance(f);
    vector<V> line;
    // Material arclength remains fixed once a parcel adheres to the translating bed.
    int j=0;float L=mix(mass[end],mass[end+1],frac(u));
    for(float v=0;v<L-.029f;v+=.048f){
       while(j+1<end&&mass[j+1]<v)j++;
       V q=mix(p[j],p[j+1],(v-mass[j])/max(1.e-6f,mass[j+1]-mass[j]))+X*shift;
       line.push_back(q);
    }
    auto [P,a,b,tap]=pendant(f,u);
    for(int i=0;i<=64;i++)line.push_back(pendantPoint(P,a,b,tap,i/64.f));
    return line;
  }
};
struct Extruder{
 Stage&A;Rod& rope;float f,k,x0;
 Extruder(Stage& a,Rod& r):A(a),rope(r),f(a.frame),k(s(28,112,f)),x0(advance(f)){}
 void strand(){
   vector<V> shape=rope.path(f);
   int n=shape.size()-1;
   vector<float> arc(shape.size());
   for(int i=1;i<=n;i++)arc[i]=arc[i-1]+len(shape[i]-shape[i-1]);
   // Parallel transport avoids twisting longitudinal flow marks at an inflection.
   vector<M> frame(n+1);V up=Y;
   for(int i=0;i<=n;i++){
     V t=norm(shape[min(i+1,n)]-shape[max(i-1,0)]);
     frame[i]=orient(t,up);up=frame[i].y;
   }
   A.grid(SILICONE,20,n,[&](float a,float b){
      int i=roundf(b*n);V normal=frame[i]*V{sinf(tau*a),cosf(tau*a),0};
      float sag=s(.222f,.141f,shape[i].y);
      float r=radius*(1-.082f*s(.71f,3.23f,shape[i].y));
      V local=normal*r*V{1+.042f*sag,1-.009f*sag,1+.028f*sag};
      return Vertex{shape[i]+local,orange,V{sin(tau*a),cos(tau*a),arc[i]},normal};
   },true);
 }
 void belt(){
    A.block(BELT,{0,-.096f,0},{18,.192f,3.94f},gum,.073f);
    for(int i=-11;i<=10;i++){
      float x=1.36f*i+x0;
      if(abs(x)>6.5f)continue;
      for(int sign:{-1,1}){
        A.block(METAL,{x,-.104f,1.998f*sign},{1.34f,.24f,.081f},metal,.035f);
        A.disc(STEEL,{x-.516f,-.093f,2.025f*sign},Z*sign,.06f,.036f,metal*.55f,22);
      }
    }
    for(int side:{-1,1}){
      A.block(HOUSING,{0,-.364f,2.05f*side},{17,.28f,.14f},rgb(0x124554),.049f);
      A.block(GOLD,{0,-.281f,2.141f*side},{17,.04f,.018f},rgb(0xe27b26),.009f);
      A.block(METAL,{0,-.551f,2.05f*side},{17,.14f,.144f},gum*.66f,.043f);
    }
    for(float offset:{0.f}){
      float x=wall()+x0+offset;
      A.block(CLEAT,{x,rail*.5f,0},{.16f,rail,3.67f},fork,.071f);
      for(int side:{-1,1}){
        A.block(CLEAT,{x,.066f,side*1.62f},{.426f,.132f,.44f},fork,.042f);
        A.disc(STEEL,{x,.473f,side*1.828f},Z*side,.045f,.035f,metal*.7f,17);
      }
    }
 }
 void hardware(){
   A.block(HOUSING,{0,1.1f,-4.74f},{24,12,.21f},rgb(0x729fa1));
   for(int i=-6;i<=6;i++){
      float x=i*1.93f;
      A.block(METAL,{x,1.58f,-3.93f},{.073f,11,.168f},gum,.024f);
      A.block(HOUSING,{x+.47f,1.56f,-3.99f},{.77f,3.78f,.16f},rgb(0x22566a),.071f);
      for(int j=0;j<12;j++)A.block(METAL,{x+.47f,.027f+j*.17f,-3.878f},{.61f,.061f,.089f},gum*.78f,.027f);
      if(i%2==1)A.block(BRIGHT,{x+.998f,2.14f,-3.895f},{.044f,3.12f,.094f},V{247,301,329},.014f);
   }
   A.disc(METAL,{0,3.226f,0},Y,.243f,.278f,metal,56);
   A.disc(METAL,{0,3.465f,0},Y,.394f,.331f,gum,52);
   for(int i=0;i<6;i++)A.ring(STEEL,{0,3.502f+.047f*i,0},orient(Y),.393f,.018f,metal,60);
   A.disc(HOUSING,{0,3.754f,0},Y,.588f,2.257f,fork,72,.081f);
   for(int j=0;j<2;j++)A.ring(GLAZE,{0,3.87f+.108f*j,0},orient(Y),.58f,.031f,orange,60);
 }
 V surface(Hit h){
   auto [m,p,n,v,c,q,z,x,y]=h;
   if(m==SILICONE){
     float oc=A.ao(x,y,n,z),shade=A.shade(p,n),d=sat(dot(n,A.lamp));
     float wax=.18f+.79f*sqrtf(sat(d*shade+.071f*oc));
     float grooves=noise2(q.x*49+q.y*22,q.z*1.6f);
     V r=reflect(-v,n);
     V box=A.studioWindow(r,.153f);
     float hot=pow16(pow4(sat(dot(r,A.lamp))));
     float edge=pow4(1-sat(dot(n,v)));
     V base=mix(V{126,20,1},V{319,126,22},wax*oc);
     float line=bell((r.x+.64f+.12f*r.y)*11.f)*s(-.42f,.27f,r.z);
     V glow=V{72,27,4}*sat(-dot(n,A.lamp))*oc+V{111,81,49}*(line*oc);
     return base*(.54f+.46f*oc+.022f*grooves)+glow+
        (box*42+V{228,201,146}*hot+V{83,49,24}*edge)*(.38f+.62f*oc)*(.47f+.53f*shade);
   }
   if(m==BELT){
      float a=p.x-x0,b=p.z;
      float ridges=cosf(128*a+4*sinf(12*b))*.5f+.5f;
      float rib=.093f*noise2(a*11,89*b)+.096f*ridges+.112f*noise2(a*94,83*b);
      float wear=noise2(a*.76f,b*2.64f);
      float stripe=s(.078f,.052f,abs(abs(b)-1.62f))*s(.43f,.38f,abs(frac(a*1.22f+.44f*b)-.5f));
      float occ=A.ao(x,y,n,z),shadow=A.shade(p,n);
      float seam=s(.475f,.49f,abs(frac(a/1.36f+.5f)-.5f));
      V cloth=mix(V{26,88,93},V{191,219,202},stripe*.56f);
      return cloth*((.51f+.58f*shadow+.073f*wear+.88f*rib-.31f*seam)*(.37f+.63f*occ));
   }
   if(m==CLEAT)h.m=MATTE;
   V col=A.surface(h,.14f);
   return mix(col,V{21,61,70},s(A.focus+1.61f,A.focus+7.6f,z)*.6f);
 }
 void expose(){
   V center{.562f+.29f*s(104,142,f),1.29f+.126f*k,.02f};
   V eye=center+V{-3.1f+1.54f*k,6.91f-3.41f*k,7.78f+.47f*k};
   A.view(eye,center,7.52f-.298f*k+.54f*s(106,139,f),{.3f,.8f,.05f},58,-.034f+.052f*k);
   A.keep=1.37f;A.bloom=.088f;A.vignette=.56f;
   A.sun({-.44f,.908f,.427f},center,8.3f);
   A.softness=.108f;
   A.bounceTint={.44f,.93f,1.02f};A.lampTint={1,.94f,.76f};
   hardware();belt();strand();
   A.expose([&](Hit h){return surface(h);},[&](int x,int y){return V{23,51,58};});
   A.develop();A.write();
 }
};
}
void shoot_c(Stage& A){static coil::Rod r;coil::Extruder(A,r).expose();}
