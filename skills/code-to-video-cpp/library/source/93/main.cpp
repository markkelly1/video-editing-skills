#include "lens.hpp"
#include "a.hpp"
#include "b.hpp"
#include "c.hpp"
#include "d.hpp"
int main(int argc,char **argv){
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
 if(w<16||h<16||first<0||count<1)return 2;
 using F=Frame(*)(int,int,float,int);
 F shots[]={A::shoot,B::shoot,C::shoot,D::shoot};
 int q=argv[1][0]-'a';if(q<0||q>3)return 2;
 for(int i=first;i<first+count;i++)shots[q](w,h,i/143.f,i).output();
 return 0;
}
