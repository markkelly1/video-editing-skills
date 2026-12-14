#include "field.hpp"
#include "a.hpp"
#if __has_include("b.hpp")
#include "b.hpp"
#endif
#if __has_include("c.hpp")
#include "c.hpp"
#endif
#if __has_include("d.hpp")
#include "d.hpp"
#endif
int main(int argc,char** argv){
 if(argc!=6)return 2;
 const char code=argv[1][0];int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
 if(w<16||h<9||first<0||first+count>144)return 2;
 vector<unsigned char> bytes(w*h*3);
 for(int f=first;f<first+count;f++){
  Frame out;
  switch(code){
   case 'a':out=sky::shoot(w,h,f);break;
#if __has_include("b.hpp")
   case 'b':out=silver::shoot(w,h,f);break;
#endif
#if __has_include("c.hpp")
   case 'c':out=agate::shoot(w,h,f);break;
#endif
#if __has_include("d.hpp")
   case 'd':out=earth::shoot(w,h,f);break;
#endif
   default:return 2;
  }
  for(int i=0;i<w*h;i++){
   V c=clamp(out.p[i]+V(.5f)); bytes[i*3]=(unsigned char)c.x;bytes[i*3+1]=(unsigned char)c.y;bytes[i*3+2]=(unsigned char)c.z;
  }
  if(fwrite(bytes.data(),1,bytes.size(),stdout)!=bytes.size())return 3;
 }
}
