#pragma once
#include "lens.hpp"
namespace press {
struct Bore{float x,y,r;};
inline const array<Bore,9> holes=[](){
 array<Bore,9> q;q[0]={0,0,.243f};for(int i=0;i<8;i++){
  float a=tau*i/8;q[i+1]={.663f*cosf(a),.663f*sinf(a),i%2?.102f:.136f};
 }return q;
}();
bool inside(float x,float y){
 if(x*x+y*y>1.00001f)return false;
 for(auto s:holes)if(sq(x-s.x)+sq(y-s.y)<sq(s.r)-.00001f)return false;
 return true;
}
// A plate on axial and half-strength diagonal springs. Summing their
// small-strain axial loads gives the 2D stress tensor at each grid node.
// The load case is linear, so it need only be solved once at unit force.
struct Elastic{
 static constexpr int res=178,N=res+1;
 struct Edge{int i,j;double x,y;};
 Img field;
 array<V,4096> white;
 Elastic():field(N,N){
  vector<int> node(N*N,-1),coord;
  vector<Edge> bars;
  int n=0;
  for(int j=0;j<N;j++)for(int i=0;i<N;i++){
   float x=(i*2.f-res)/res,y=(j*2.f-res)/res;
   if(!inside(x,y))continue;
   node[i+j*N]=n;coord.push_back(i+j*N);
   auto connect=[&](int u,int v){int q=(i-u)+(j-v)*N;if(q>=0&&q<N*N&&i-u>=0&&i-u<N&&node[q]>=0){
    double k=(u&&v)?.5:1.;bars.push_back({n*2,node[q]*2,k*u,k*v});
   }};
   connect(1,0);connect(0,1);connect(1,1);connect(-1,1);n++;
  }
  vector<double> load(2*n),u(2*n),p(2*n),r(2*n),a(2*n);
  for(int i=0;i<n;i++){
   int j=coord[i];float x=((j%N)*2.f-res)/res,y=((j/N)*2.f-res)/res;
   if(abs(y)>.94f&&abs(x)<.126f){
    int jj=j+(y>0?N:-N);
    if(jj<0||jj>=N*N||node[jj]<0)load[i*2+1]=(y>0?-1:1)*sqrtf(1-sq(x/.126f));
   }
  }
  auto inner=[](const vector<double>& a,const vector<double>& b){double s=0;for(unsigned i=0;i<a.size();i++)s+=a[i]*b[i];return s;};
  p=r=load;double rr=inner(r,r);
  for(int it=0;it<580&&rr>1.e-8;++it){
   for(int i=0;i<2*n;i++)a[i]=p[i]*.0000002;
   for(const auto& q:bars){
    double el=(p[q.i]-p[q.j])*q.x+(p[q.i+1]-p[q.j+1])*q.y;
    a[q.i]+=el*q.x;a[q.j]-=el*q.x;a[q.i+1]+=el*q.y;a[q.j+1]-=el*q.y;
   }
   double alpha=rr/inner(a,p);for(int k=0;k<2*n;k++){u[k]+=p[k]*alpha;r[k]-=a[k]*alpha;}
   double rn=inner(r,r),beta=rn/rr;rr=rn;
   for(int k=0;k<2*n;k++)p[k]=r[k]+beta*p[k];
  }
  for(const auto& q:bars){
   float e=(u[q.i]-u[q.j])*q.x+(u[q.i+1]-u[q.j+1])*q.y;
   float x=q.x,y=q.y,k=(x*y!=0?2.f:1.f);
   V strain=V(x*x-y*y,2*x*y,x*x+y*y)*(e*k);
   field.c[coord[q.i/2]]+=strain;field.c[coord[q.j/2]]+=strain;
  }
  // Neumann continuation around the bores keeps a sampled ray on the glass.
  Img denom(N,N);for(int k:coord)denom.c[k]=1;
  field.blur(1);denom.blur(1);
  for(int j=0;j<N*N;j++)field.c[j]=field.c[j]/max(.0001f,denom.c[j].x);
  for(int k=0;k<int(white.size());k++){
   V lum,weight;float path=(k/4095.f)*12.f;
   for(int i=380;i<=730;i+=5){
    V sensor={expf(-sq((i-642)/33.f)),expf(-sq((i-544)/28.f)),expf(-sq((i-452)/29.f))};
    weight+=sensor;lum+=sensor*sq(sinf(pi*path*540/i));
   }
   white[k]=lum/weight;
  }
 }
 V tensor(V p)const{return field.get((p.x+1)*.5f*res,(p.y+1)*.5f*res);}
 V spectrum(float delay)const{
  float k=clamp(delay*(4095.f/12),0.f,4094.95f);int i=int(k);return mix(white[i],white[i+1],k-i);
 }
};
} // namespace
