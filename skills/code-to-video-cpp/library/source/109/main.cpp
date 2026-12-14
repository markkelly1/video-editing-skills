#include "optics.hpp"
#include "a.hpp"
#include "b.hpp"
#include "c.hpp"
#include "d.hpp"
int main(int argc,char** argv){
 if(argc!=6)return 2;
 char id=argv[1][0];int w=atoi(argv[2]),h=atoi(argv[3]),fi=atoi(argv[4]),count=atoi(argv[5]);
 if(w<32||h<18||count<1||fi<0||fi+count>144)return 1;
 for(int i=fi;i<fi+count;i++){
   Stage camera(id,w,h);camera.frame=i;
   switch(id){case 'a':shoot_a(camera);break;case 'b':shoot_b(camera);break;case 'c':shoot_c(camera);break;case 'd':shoot_d(camera);break;default:return 2;}
 }
}
