#include "palette.hpp"
namespace tailorhouse{void run(Stage&);}
namespace ontbijt{void run(Stage&);}
namespace vow{void run(Stage&);}
namespace vesper{void run(Stage&);}
int main(int n,char **argv){
 if(n!=6)return 64;
 int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
 if(w<2||h<2||first<0||count<1||first+count>144)return 65;
 for(int i=first;i<first+count;i++){
  Stage s(w,h,2,(i/143.f)*143,argv[1][0]);
  switch(s.look){
    case 'a':tailorhouse::run(s);break;
    case 'b':ontbijt::run(s);break;
    case 'c':vow::run(s);break;
    case 'd':vesper::run(s);break;
    default:return 64;
  }
  s.emit();
 }
}
