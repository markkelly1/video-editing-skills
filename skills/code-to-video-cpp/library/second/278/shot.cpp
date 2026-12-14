// The Other Pews. All distances in millimetres. +Z towards camera. Silent.
// New performance, topology and costume for the Stage and Lens from 58a.
#include "optics.hpp"
#include "sisters.hpp"
#include "projection.hpp"
int main(int argc,char** argv){
 if(argc!=5) return 64;
 int w=atoi(argv[1]),h=atoi(argv[2]),start=atoi(argv[3]),count=atoi(argv[4]);
 for(int i=start;i<start+count;i++){
   Lens s(w,h,getenv("QUICK")?1:(getenv("FINE")?3:2),i,'a');
   s.verts.reserve(850000);s.tri.reserve(1650000);
   Pews film(s);
   film.run();
   s.emit();
 }
}
