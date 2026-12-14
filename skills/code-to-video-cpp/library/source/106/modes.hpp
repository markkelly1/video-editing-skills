#pragma once
// Thin-plate modes and a damped particle layer in material coordinates.
namespace cymatic {
constexpr float R=2.36f;
struct Mode{float w,gx,gz;};
inline float crossfade(float f){return s(69,84,f);}
inline float drive(float f){return s(2,16,f)*(1-.62f*pulse(59,70,73,80,f))*s(149,130,f);}
inline Mode mode(float x,float z,float f){
 float c=crossfade(f);
 float w1=.414f+cosf(tau*x)+cosf(tau*z);
 float dx=-tau*sinf(tau*x),dz=-tau*sinf(tau*z);
 float a=x*pi*.5f,b=z*pi*.5f;
 float w2=2.53f*sinf(a)*sinf(b);
 float ex=2.53f*pi*.5f*cosf(a)*sinf(b),ez=2.53f*pi*.5f*sinf(a)*cosf(b);
 return {mix(w1,w2,c),mix(dx,ex,c),mix(dz,ez,c)};
}
inline float plate(float x,float z,float f){
   float phase=f*1.603f;
   return drive(f)*mode(x,z,f).w*.0093f*sinf(phase);
}
struct Sand{
 float x,z,dx,dz,h,r,angle;
};
struct Demo{
 static constexpr int N=14903;
 vector<Sand> sand;
 int last=-1;
 vector<int> cell;
 int prev[N]{};
 static constexpr int side=156;
 Demo():cell(side*side){clear();}
 void clear(){
   sand.clear();last=-1;
   for(int j=0;j<N;j++){
     int a=j*197+19;
     float x=.965f*bipolar(a),z=.965f*bipolar(a+15);
     sand.push_back({x,z,0,0,0,.0081f+.0086f*rnd(a+7),tau*rnd(a+22)});
   }
 }
 void step(int frame){
   float f=frame,force=drive(f);
   float kick=bell((f-75)*.22f);
   fill(cell.begin(),cell.end(),-1);
   for(int i=0;i<N;i++){
     auto& p=sand[i];int seed=i*881+frame*1619;float x=p.x,z=p.z;
     Mode m=mode(x,z,f);
     float intensity=control?.043f:min(1.f,abs(m.w)*1.19f);
     float g=sqrtf(.0001f+sq(m.gx)+sq(m.gz));
     float coeff=control?0:force*.00763f*clamp(m.w*1.671f,-1.f,1.f)/(g+.003f);
     float jitter=force*(.0068f*intensity+kick*.0131f);
     p.dx=p.dx*.676f-m.gx*coeff+jitter*bipolar(seed+98);
     p.dz=p.dz*.676f-m.gz*coeff+jitter*bipolar(seed+181);
     p.x+=p.dx;p.z+=p.dz;
     p.angle+=.19f*force*intensity*(.57f+bipolar(i*97+68));
     if(abs(p.x)>.971f){p.x=copysignf(.97f,p.x);p.dx=-.39f*p.dx;}
     if(abs(p.z)>.971f){p.z=copysignf(.97f,p.z);p.dz=-.39f*p.dz;}
     int cx=clamp(int((p.x+1)*(.5f*side)),1,side-2);
     int cz=clamp(int((p.z+1)*(.5f*side)),1,side-2);
     int c=cz*side+cx;
     float near=0;
     // Finite grain radius broadens a mathematical nodal line into a bank.
     for(int row:{-side,0,side})for(int col:{-1,0,1}){
       for(int k=cell[c+row+col];k>=0;k=prev[k]){
         auto& q=sand[k];
         float dx=p.x-q.x,dz=p.z-q.z;
         float cutoff=(p.r+q.r)*.43f;
         float d2=sq(dx)+sq(dz);
         if(d2>sq(cutoff))continue;
         float d=sqrtf(d2+.00000001f),move=.197f*(cutoff-d)/d;
         p.dx+=dx*move;q.dx-=dx*move;
         p.dz+=dz*move;q.dz-=dz*move;
         near+=1;
       }
     }
     prev[i]=cell[c];cell[c]=i;
     float hop=.5f+.5f*sinf(p.angle+f*(.651f+.712f*rnd(i*91)));
     p.h=mix(p.h,.0039f*min(4.f,near)+(.071f*intensity+.041f*kick)*force*hop,.44f);
   }
 }
 const vector<Sand>& frame(int f){
   if(last>f)clear();
   while(last<f)step(++last);
   return sand;
 }
};
}
