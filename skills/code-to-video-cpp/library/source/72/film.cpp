#include "studio.hpp"
#include <memory>
#include "a.hpp"
#include "b.hpp"
#include "c.hpp"
#include "d.hpp"
int main(int argc,char** argv){
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]);char id=*argv[1];std::unique_ptr<Stage>d;
 switch(id){
 case 'a':d=std::make_unique<FilmA>(id,w,h);break;
 case 'b':d=std::make_unique<FilmB>(id,w,h);break;
 case 'c':d=std::make_unique<FilmC>(id,w,h);break;
 case 'd':d=std::make_unique<FilmD>(id,w,h);break;
 default:return 3;
 }
 for(int i=0;i<atoi(argv[5]);++i)d->run(atoi(argv[4])+i);
}
