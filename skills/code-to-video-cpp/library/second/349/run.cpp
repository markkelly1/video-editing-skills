#include "loom.hpp"
#include "lacquer.hpp"
int main(int ac,char** av) {
 if(ac!=6)return 64;
 int w=atoi(av[2]),h=atoi(av[3]),first=atoi(av[4]),count=atoi(av[5]);
 if(w<1||h<1||count<1||first<0||first+count>132)return 65;
 for(int i=first;i<first+count;i++){
  // Resolve the exposure in time as well as area. A half-pixel phase
  // separates complementary supersampling grids at the two shutter phases.
  int taps=(i>=96 && i<108)?4:2;
  vector<V> sum(w*h);
  for(int j=0;j<taps;j++){
   float dt=.418f*((j+.5f)/taps-.5f);
   float jx=j&1?.25f:-.25f, jy=j>1?-jx:jx;
   Stage s(w,h,2,i+dt,av[1][0]);
   lacquer::run(s,jx,jy);
   for(int k=0;k<w*h;k++)sum[k]+=s.color[k]*s.color[k];
   if(j==taps-1){
    for(int k=0;k<w*h;k++){
     V q=sum[k]/taps;s.color[k]={sqrt(q.x),sqrt(q.y),sqrt(q.z)};
    }
    s.emit();
   }
  }
  if(count>1&&(i%12==0||i==first+count-1))fprintf(stderr,"exposed %d of %d\n",i+1-first,count);
 }
}
