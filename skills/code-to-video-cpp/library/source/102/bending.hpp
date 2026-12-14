#pragma once
// Two Euler-Bernoulli beams, implicit integration. The only external load is a rope on the lower lip.
namespace ply {
constexpr int N=55,DOF=N*2;
constexpr float L=6.24f, step=L/(N-1), top=.357f, depth=.593f;
struct Flex{
 array<float,DOF> y{};
 array<float,N> bond{};
 float peel=N;
 float height(float q,int k) const {
   int i=clamp(int(q),0,N-2);
   float t=q-i;
   return mix(y[k*N+i],y[k*N+i+1],t);
 }
};
struct Bend {
 double p[DOF]{},vel[DOF]{};
 float age[N]{};
 double A[DOF][DOF]{},rhs[DOF]{};
 float crack=N-.27f;
 vector<Flex> cache;
 void advance(float f){
   constexpr double h=.25;
   float draw=.09f+1.085f*s(0,41,f)+.83f*s(32,79,f)+.16f*s(77,87,f);
   // The last link at each instant acts as a peel joint. Overload accelerates its retreat.
   float tip=clamp(crack,2.f,N-1.001f);
   int i=int(tip);
   float gap=abs(p[i]-p[N+i]);
   float drive=s(23,85,f);
   if(f>20&&crack>1.45f){
      float amount=(.361f+1.628f*drive+.337f*sat(gap*11.f))*(.36f+.64f*s(19,42,f));
      crack=max(1.45f,crack-amount*.25f);
   }
   double old[DOF];memcpy(old,p,sizeof p);
   memset(A,0,sizeof A);
   for(int i=0;i<DOF;i++){
      A[i][i]=1;
      rhs[i]=p[i]+vel[i]*h*.9871f;
   }
   for(int k=0;k<2;k++){
     int j=k*N;
     A[j][j]+=1e8;A[j+1][j+1]+=1e8;
     for(int i=j+1;i<j+N-1;i++){
       // Squared curvature under a small-deflection vertical load.
       double K=(k?53472:57849)*h*h;
       A[i-1][i-1]+=K;A[i][i]+=4*K;A[i+1][i+1]+=K;
       A[i-1][i]-=2*K;A[i][i-1]-=2*K;
       A[i][i+1]-=2*K;A[i+1][i]-=2*K;
       A[i-1][i+1]+=K;A[i+1][i-1]+=K;
     }
   }
   for(int i=0;i<N;i++){
     age[i]=s(-.87f,.83f,i-crack);
     bool overlap=(p[i]-p[N+i])+(vel[i]-vel[N+i])*.25<0;
     float link=overlap?1.f:1-age[i];
     double K=217.8*h*h*link;
     A[i][i]+=K;A[N+i][N+i]+=K;A[i][N+i]-=K;A[N+i][i]-=K;
   }
   float pull=14.63f*s(89,87,f);
   A[DOF-1][DOF-1]+=pull;
   rhs[DOF-1]-=pull*draw;
   // LDL variant for a small dense positive definite system.
   for(int i=0;i<DOF;i++){
     double scale=1./A[i][i];
     for(int j=i+1;j<DOF;j++)if(A[j][i]){
       double q=A[j][i]*scale;
       for(int k=i+1;k<DOF;k++)A[j][k]-=q*A[i][k];
       rhs[j]-=q*rhs[i];
     }
   }
   for(int i=DOF-1;i>=0;i--){
      double v=rhs[i];
      for(int j=i+1;j<DOF;j++)v-=A[i][j]*p[j];
      p[i]=v/A[i][i];
   }
   for(int i=0;i<N;i++){
      if(p[i]<p[N+i]){
         double q=(p[i]+p[N+i])*.5;
         p[i]=p[N+i]=q;
      }
   }
   for(int i=0;i<DOF;i++)vel[i]=(p[i]-old[i])/h;
 }
 Flex const& frame(int n){
   while(int(cache.size())<=n){
     float f=cache.size();
     for(int k=0;k<4;k++)advance(f-(3-k)*.25f);
     Flex a;a.peel=crack;
     for(int i=0;i<DOF;i++)a.y[i]=p[i];
     for(int i=0;i<N;i++)a.bond[i]=age[i];
     cache.push_back(a);
   }
   return cache[n];
 }
};
}
