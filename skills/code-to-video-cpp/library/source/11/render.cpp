#include "lens.hpp"
#include "notch.hpp"
#include "gild.hpp"
#include "ringer.hpp"
#include "depth.hpp"

int main(int n,char** args) {
 if(n!=6) return 1;
 int w=atoi(args[2]),h=atoi(args[3]),start=atoi(args[4]),count=atoi(args[5]);
 if(w<1||h<1||start<0||count<1||start+count>144)return 1;
 for(int i=start;i<start+count;++i){
  Film film(w,h);
  switch(*args[1]){
   case 'a': notch::render(film,i); break;
   case 'b': gild::render(film,i); break;
   case 'c': ringer::render(film,i); break;
   case 'd': deep::render(film,i); break;
   default: return 2;
  }
  film.print();
 }
 return 0;
}
