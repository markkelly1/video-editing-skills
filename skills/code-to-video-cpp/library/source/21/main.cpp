#include "mark.hpp"
#include "bison.hpp"
#include "blue.hpp"
#include "nib.hpp"
#include "vault.hpp"
int main(int argc,char**argv){
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
 if(w<=0||h<=0||first<0||first+count>144)return 3;
 Canvas page(w,h,w<720?3:2);
 for(int f=first;f<first+count;f++){
  float t=float(f)/143;
  switch(*argv[1]){
   case 'a':Bison(page,t).shoot();break;
   case 'b':Blue(page,t).shoot();break;
   case 'c':Nib(page,t).shoot();break;
   case 'd':Vault(page,t).shoot();break;
   default:return 4;
  }
 }
}
