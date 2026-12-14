#include "bird.hpp"
struct Stage{
    Film& f; float t;
    void draw(){
        float arc=.24f*sinf(t*.921f-.879f);
        float center=-.694f+1.392f*s(1.107f,5.879f,t);
        float dip=bell((t-2.894f)*1.72f);
        V target={center,-.081f-.213f*dip+.316f*bell((t-2.03f)*3.11f)+.289f*s(4.f,5.63f,t),0};
        f.aim(target+V{11.16f*sinf(arc),1.275f+.281f*cosf(1.37f*t),-11.16f*cosf(arc)},target,1.894f+.205f*s(3.61f,5.82f,t));
        f.sky([&](V d,int,int){return V(.004f,.006f,.017f)+V(.012f,.016f,.047f)*bell(d.x*2.56f)*bell(d.y*5+.63f);});
        Lattice grid;
        vector<V> colors(Lattice::N);
        vector<int> addresses;
        for(int i=-1;i<=1;i++){
            Piece{grid,t+i*.00687f}.make();
            grid.blend(colors,addresses,1/3.f);
        }
        Gallery{f}.display(colors,addresses);
    }
};
int main(int argc,char** argv){
    if(argc!=6)return 2;
    int W=atoi(argv[2]),H=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
    for(int frame=first;frame<first+n;frame++){
        Film f(W,H,2);
        Stage{f,frame/24.f}.draw();
        f.read();f.glow(.096f,.68f,2);f.glow(.083f,.51f,7);
        f.print(frame,.002f,.48f);
    }
}
