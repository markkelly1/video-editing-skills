#pragma once
// Six Freudenthal tetrahedra in each box. Render vertices and air inclusions are passive embedded material points.
namespace custard {
constexpr int nx=24,ny=12,nz=10,A=nx+1,B=A*(ny+1),count=B*(nz+1);
constexpr float pitch=.18f,bottom=.264f,H=pitch*ny,D=pitch*nz,W=pitch*nx;
inline V ref(float i,float j,float k){return v(-W*.5f+i*pitch,bottom+j*pitch,-D*.5f+k*pitch);}
inline int at(int i,int j,int k){return i+j*A+k*B;}
struct Pose {
 float f;
 float drop() const{
   float x=.632f*(1-s(0,26,f))-.931f*s(22,64,f)+1.648f*s(72,85,f)+1.083f*s(85,127,f);
   return bottom+H+x;
 }
 Rig silver(Stage& d)const{
    return {d,v(-.19f+.256f*s(22,76,f)+.228f*s(76,143,f),drop(),.28f),rz(-.061f+.12f*s(24,72,f)-.152f*s(73,121,f))*rx(-.078f)};
 }
 V tip(int j) const{
    return v(-.19f+.256f*s(22,76,f)+.228f*s(76,143,f),drop(),.28f)+rz(-.061f+.12f*s(24,72,f)-.152f*s(73,121,f))*X*(j*1.081f);
 }
};
struct Grid {
 array<V,count> p;
 V sample(V rest)const{
   V q=(rest-ref(0,0,0))/pitch;
   int i=clamp(int(q.x),0,nx-1),j=clamp(int(q.y),0,ny-1),k=clamp(int(q.z),0,nz-1);
   int n=at(i,j,k),l=1,m=A,h=B;
   float a=q.x-i,b=q.y-j,c=q.z-k;
   if(a<b){swap(l,m);swap(a,b);}if(b<c){swap(m,h);swap(b,c);}if(a<b){swap(l,m);swap(a,b);}
   return p[n]*(1-a)+p[n+l]*(a-b)+p[n+l+m]*(b-c)+p[n+l+m+h]*c;
 }
};
struct Bond{int a,b;float rest,K;};
struct Cake {
 Grid rest,current,velocity;
 struct Tetra{int i,j,k,l;};
 vector<Tetra> tets;
 vector<Bond> bonds;
 vector<Grid> history;
 Cake(){
   for(int k=0;k<=nz;k++)for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){
      int n=at(i,j,k);
      rest.p[n]=current.p[n]=ref(i,j,k);
      if(i<nx&&j<ny&&j>=3&&k<nz){
        for(auto d : {array<int,3>{1,A,B},array<int,3>{A,B,1},array<int,3>{B,1,A}}){
          tets.push_back({n,n+d[0],n+d[0]+d[1],n+1+A+B});
          tets.push_back({n,n+d[0]+d[2],n+d[0],n+1+A+B});
        }
      }
      for(int a=0;a<=1;a++)for(int b=0;b<=1;b++)for(int c=0;c<=1;c++){
        if(!(a+b+c)||i+a>nx||j+b>ny||k+c>nz)continue;
        float length=sqrtf(a+b+c);
        bonds.push_back({n,at(i+a,j+b,k+c),pitch*length,(a+b+c==1?.122f:.074f)});
      }
      if(i&&j<ny)bonds.push_back({n,at(i-1,j+1,k),pitch*1.414214f,.061f});
      if(k&&i<nx)bonds.push_back({n,at(i+1,j,k-1),pitch*1.414214f,.061f});
      if(k&&j<ny)bonds.push_back({n,at(i,j+1,k-1),pitch*1.414214f,.061f});
   }
   history.reserve(144);
 }
 void advance(float f){
   Grid old=current;
   auto& P=current.p;
   V tips[3]={Pose{f}.tip(-1),Pose{f}.tip(0),Pose{f}.tip(1)};
   // Pull down only from above. Adhesion under the rising tips lasts three frames.
   for(int n=0;n<count;n++){
     V disp=P[n]-rest.p[n];
     P[n]+=velocity.p[n]*.972f-disp*.0025f;
   }
   for(int it=0;it<3;it++){
     for(auto t:bonds){
       V e=P[t.b]-P[t.a];float lens=sqrtf(max(1e-9f,len2(e)));
       V q=(e*(1-t.rest/lens)+(e-rest.p[t.b]+rest.p[t.a])*.13f)*t.K;
       P[t.a]+=q;P[t.b]+=q*(-1.f);
     }
     for(int j=0;j<=ny;j++)for(int k=0;k<=nz;k++)for(int i=0;i<=nx;i++){
       int n=at(i,j,k);
       V& q=P[n];V p=rest.p[n];
       if(!j){
         q.y=bottom;
         q.x=mix(q.x,p.x,.17f);q.z=mix(q.z,p.z,.17f);
         continue;
       }
       float b=float(j)/ny;
       // A rounded, blunt tine with a shoulder on either side. The surface membrane carries the indentation.
       for(V t:tips){
          float dx=q.x-t.x,dz=q.z-t.z;
          float r2=sq(dx/.218f)+sq(dz/.39f);
          if(r2<4.2f&&j==ny){
             float y=t.y+.169f*(1-sqrtf(max(0.f,1-r2)))+max(0.f,r2-1)*.79f;
             q.y=min(q.y,y);
          }
          float force=max(0.f,bottom+H-t.y);
          if(force>0){
             float rx=p.x-t.x,rz=p.z-t.z;
             float r=sq(rx/(.366f+.311f*(1-b)))+sq(rz/.81f);
             float a=expf(-r);
             float target=p.y-force*powf(b,1.25f)*a;
             q.y+=.084f*(target-q.y)*a;
             q.z+=.015f*b*force*rz*a;
             q.x+=.006f*b*force*rx*a;
             if(j==ny&&f>71&&f<82)
               q.y+=.32f*a*(target-q.y)*s(71,77,f);
          }
       }
       if(j>0){
         V& prev=P[n-A];float c=max(0.f,.067f-(q.y-prev.y));
         if(j==ny)prev.y-=c;
         else {q.y+=.52f*c;prev.y-=.48f*c;}
       }
       q.y=max(q.y,bottom);
     }
     if(f>40&&f<81){
       // Reject local inversion with the four signed volume gradients.
       float limit=.284f*pitch*pitch*pitch;
       for(int l=0;l<(it==2?3:1);l++)for(auto b:tets){
         V& p=P[b.i];V& q=P[b.j];V& r=P[b.k];V& u=P[b.l];
         V a=q-p,y=r-p,z=u-p,du=cross(a,y);
         float J=dot(z,du); if(J>=limit)continue;
         V dq=cross(y,z),dr=cross(z,a),dp=-(du+dq+dr);
         float scale=(limit-J)/(len2(dp)+len2(dq)+len2(dr)+len2(du)+1e-12f);
         p+=dp*scale;q+=dq*scale;r+=dr*scale;u+=du*scale;
       }
     }
   }
   for(int n=0;n<count;n++)velocity.p[n]=P[n]-old.p[n];
 }
 Grid const& frame(int n){
   while(int(history.size())<=n){
      float f=history.size();
      if(f>=19){advance(f-.5f);advance(f);}
      history.push_back(current);
   }
   return history[n];
 }
};
}
