#pragma once
#include "press.hpp"
// Manufacture one plate. Each positive level survives until that impression.
struct Plate{
 static constexpr int N=704;
 static constexpr float X=1.921f,Y=2.051f;
 unsigned char keep[N*N];
 struct Layer{
  vector<float> z;
  vector<V> face,paper;
  Layer():z(N*N),face(N*N),paper(N*N){}
 };
 Layer stage[3];
 const V ink[4]={{248,236,201},{240,168,43},{28,132,151},{15,31,45}};
 int cut(float a,float b){
  // Knife chatter and a torn outside edge survive all three pulls.
  float x=a+.0054f*(noise(82*a,41*b)-.5f)+.0098f*(noise(12*a,22*b)-.5f);
  float y=b+.0057f*(noise(61*a,76*b)-.5f)+.0114f*(noise(13*a,11*b)-.5f);
  int c=2;
  float sun=sqrtf(sq(x+.426f)+sq(y-.528f));
  float tower=x-.321f;
  float sea=-.13f-.016f*x;
  float ridge=-.416f+.364f*bell(x,.51f,.522f)+.093f*x+.048f*sinf(18*x+.36f)+.061f*sinf(5.2f*x);
  if(y>sea){
   float sky=21.f*y+.33f*sinf(4*x)+.137f*sinf(14*x+5*y);
   int n=floorf(sky);
   float streak=sky-n;
   float score=.75f*noise(2.14f*x+8*n,3.89f*n)+.42f*noise(9.84f*x+3*n,.67f*n);
   if(streak<.14f+.17f*score&&score>(.635f-.37f*y))c=3;
   if(y>.766f+.091f*sinf(5.32f*x)&&streak<.62f)c=3;
   if(y<.321f-.205f*x&&score<.69f&&streak<.315f)c=1;
   if(sun<.328f)c=3;
   if(sun<.303f)c=1;
   if(sun<.289f&&streak<.151f&&score<.63f)c=0;
   // A widening cone of light and the two dark keylines of its metal housing.
   float axis=.561f+.227f*tower;
   if(tower<0&&fabsf(y-axis)<.022f-.103f*tower)c=0;
   if(tower<0&&fabsf(y-axis)<.019f-.061f*tower)c=1;
   if(tower>0&&fabsf(y-.568f-.098f*tower)<.018f+.053f*tower)c=1;
   for(int i=0;i<3;i++){
    float dx=x-(-.75f+.237f*i),dy=y-(.831f-.046f*i-.159f*(i&1));
    float size=.067f+.011f*(i&1),u=fabsf(dx)/size;
    if(u<1&&fabsf(dy-.032f*(1.f-sq(u-1.f)))<.012f*(1.16f-u))c=3;
   }
   float r=.173f-.14f*y;
   if(fabsf(tower)<r&&y<.445f){
    c=tower<r*.21f?0:2;
    if(y>.154f&&y<.275f)c=tower<r*.21f?1:3;
    if(fabsf(tower)>r-.016f||tower>r*.724f)c=3;
    if(fabsf(tower-.023f)<.017f&&fmodf(y+.193f,.158f)<.051f)c=3;
    if(tower>.019f&&fmodf(y+.017f,.034f)<.005f)c=3;
   }
   if(fabsf(tower)<.156f&&y>.411f&&y<.466f)c=3;
   if(fabsf(tower)<.111f&&y>.465f&&y<.647f)c=3;
   if(fabsf(tower)<.085f&&y>.49f&&y<.62f)c=(fabsf(tower)<.055f?1:0);
   if(fabsf(tower)<.044f&&fabsf(y-.556f)<.047f)c=0;
   if(fabsf(tower)<.147f&&y>.628f&&y<.747f-.694f*fabsf(tower))c=3;
   if(fabsf(tower)<.009f&&y>.715f&&y<.808f)c=3;
   if(sq(tower)+sq(y-.817f)<sq(.019f))c=3;
   if(fabsf(tower)<.155f&&y>.477f&&y<.491f)c=3;
   if(fabsf(tower)<.157f&&fabsf(tower)>.149f&&y>.435f&&y<.526f)c=3;
   if(fabsf(tower)<.158f&&y>.516f&&y<.528f)c=3;
   if(x>.44f&&x<.83f&&y>-.083f&&y<.109f)c=0;
   if(fabsf(x-.644f)<.221f&&y>.06f&&y<.18f-.454f*fabsf(x-.644f))c=3;
   if(x>.712f&&x<.759f&&y<.226f&&y>.064f)c=3;
   if(y>-.063f&&y<.053f&&x>.438f&&x<.843f&&fmodf(x-.438f,.102f)<.036f)c=3;
  }else{
   // Parallel gouges curl into waves as they approach the foreground.
   float line=y*14.31f+(.27f+1.21f*sq(y))*sinf(6.43f*x+6.117f*y)+.201f*sinf(19*x+8*y);
   int n=floorf(line);
   float r=line-n,cut=noise(x*3.8f+.41f*n,n*13.f);
   c=3;
   if(r<.627f-.228f*cut)c=2;
   if(r<.128f&&cut>.415f)c=0;
   if(fabsf(x+.426f)<.342f*cut&&r<.454f)c=1;
   if(r>.89f&&cut<.64f)c=0;
  }
  if(y<ridge&&x>-.21f&&y>-.48f-.254f*x){
   c=3;
   float stria=y-.627f*x+.156f*sinf(x*4.95f);
   float v=28.1f*stria;
   if(v-floorf(v)<.183f&&noise(x*4.72f,v*.813f)>.368f)c=2;
   if(ridge-y<.037f&&x<.191f)c=1;
   if(y<-.21f&&v-floorf(v)>.819f&&noise(x*11.2f,v*3.9f)>.612f)c=0;
  }
  if(fabsf(x)>.979f||fabsf(y)>.98f)c=3;
  if(fabsf(a)>.993f+.012f*(noise(19,91*b)-.5f)||fabsf(b)>.993f+.015f*(noise(81*a,59)-.5f))c=0;
  return c;
 }
 void carve(int index){
  int pass=index+1;
  Layer& l=stage[index];
  for(int k=0;k<N*N;k++)l.z[k]=(keep[k]>=pass)?0:1.e3f;
  // Distance to the surviving plateau gives the two sloping sides of each cut.
  for(int j=1;j<N;j++)for(int i=1;i<N-1;i++){
   int k=j*N+i;l.z[k]=min(l.z[k],min(min(l.z[k-1],l.z[k-N])+1.f,min(l.z[k-N-1],l.z[k-N+1])+1.4142f));
  }
  for(int j=N-2;j>=0;j--)for(int i=N-2;i>0;i--){
   int k=j*N+i;l.z[k]=min(l.z[k],min(min(l.z[k+1],l.z[k+N])+1.f,min(l.z[k+N-1],l.z[k+N+1])+1.4142f));
  }
  for(int j=0;j<N;j++)for(int i=0;i<N;i++){
   int k=j*N+i;
   float v=noise(.117f*i,.179f*j),chatter=sinf(.752f*i+.512f*noise(i*.064f,j*.093f)+.036f*j);
   l.z[k]=-min(.021f+.003f*chatter,.0036f*l.z[k])*(.87f+.24f*v);
  }
  for(int j=0;j<N;j++)for(int i=0;i<N;i++){
   int k=j*N+i,kn=i+N*max(0,j-1),ks=i+N*min(N-1,j+1);
   float d=hash(k+13*index),fibre=noise(.416f*i,.44f*j),rough=noise(.061f*i,.077f*j);
   V n=unit({(l.z[max(0,k-1)]-l.z[min(N*N-1,k+1)])*N/(X*2),(l.z[kn]-l.z[ks])*N/(Y*2),1});
   float light=.58f+.55f*dot(n,unit({.621f,.602f,1}));
   V lino=V{171,111,72}*(light*(.819f+.195f*rough+.091f*d));
   if(keep[k]>=pass)lino=ink[pass]*(.94f+.12f*fibre)+V{22,18,12}*sq(rough);
   l.face[k]=lino;
   l.paper[k]=(index?stage[index-1].paper[k]:ink[0])*(.969f+.058f*fibre);
   if(keep[k]>=pass){
    int edges=(keep[kn]<pass)+(keep[ks]<pass)+(keep[max(k-1,0)]<pass)+(keep[min(k+1,N*N-1)]<pass);
    float hole=clamp(.057f+.112f*edges-.051f*fibre-.029f*rough-.026f*d);
    float touch=d<hole?.16f:.934f+.064f*fibre;
    l.paper[k]=lerp3(l.paper[k],ink[pass]*(.965f+.081f*rough),touch);
   }
  }
 }
 Plate(){
  for(int j=0;j<N;j++)for(int i=0;i<N;i++)keep[i+j*N]=cut(2*i/float(N-1)-1,2*j/float(N-1)-1);
  for(int i=0;i<3;i++)carve(i);
 }
};
