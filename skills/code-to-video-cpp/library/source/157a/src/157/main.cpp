#include "atelier.hpp"
#include "skins.hpp"
#include "diffusion.hpp"

float softbox(V r,V centre,V up,float across,float high,float feather){
    V facing=unit(centre),right=unit(cross(up,facing)),top=cross(facing,right);
    float z=dot(r,facing);if(z<.04f)return 0;
    float a=fabsf(dot(r,right))/(across*z),b=fabsf(dot(r,top))/(high*z);
    return 1-smooth(sqrtf(sq(sq(a))+sq(sq(b))),1-feather,1+feather);
}
V lacquer(V p,V n,V view,V light,int material,float shadow){
    V r=n*(2*dot(n,view))-view;
    float key=sat(dot(n,light))*(1-.83f*shadow);
    float grazing=powf(1-sat(dot(n,view)),2.771f);
    float white=softbox(r,{-.777f,.815f-.189f*p.y,.973f},{-.128f,1,.04f},.23f,.592f,.711f);
    float wide=softbox(r,{-.735f,.828f-.165f*p.y,.948f},{-.124f,1,.04f},.496f,.756f,.981f);
    float side=softbox(r,{.949f,.359f,.488f},{.076f,1,0},.136f,1.12f,.976f);
    float crown=softbox(r,{.218f,1,-.236f},{1,0,0},.154f,.834f,.988f);
    float reflection=(.57f*white+.29f*wide+.366f*side+.347f*crown+.094f*grazing)*(1-.618f*shadow);
    if(material==thread||material==eyelet){
        return V{152,83,32}*(.743f+.65f*key)+V{171,164,127}*(reflection+grazing*.186f);
    }
    float value=sat(.29f+.749f*key+.213f*n.y);
    V c=mix(V{128,1,17},V{255,35,43},value);
    c=c+V{70,5,12}*grazing+V{53,14,17}*sat(-n.y-.172f);
    c=c+V{21,15,22}*powf(sat(dot(r,unit({.64f,.27f,-.69f}))),6);
    if(material==weld)c=c*.745f+V{28,9,11};
    return c+V{159,244,238}*reflection;
}
void floatUp(int w,int h,float t,unsigned char* dst){
    Balloons bags(t);
    float rise=smooth(t,3,58),up=smooth(t,56,117);
    int aa=w>800?3:4,W=w*aa,H=h*aa;
    float centre=.948f+.187f*rise+.612f*up;
    Lens eye({0,centre,0},{.054f-.112f*smooth(t,11,140),.211f-.128f*up,1},W,H,5.98f+.192f*rise+.78f*up);
    Target film(eye);film.draw(bags);
    V light=unit({-.64f,1.572f,.842f});
    int r=w>800?1152:896;
    Target sun(Lens({0,1.44f,-.469f},light,r,r,8.58f),true);sun.draw<true>(bags);
    Bank local(sun);BedShadow floor(sun,true);
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        V total={};
        for(int j=aa*y;j<aa*(y+1);j++)for(int i=aa*x;i<aa*(x+1);i++){
            int k=j*W+i;
            float z=film.d[k];
            V a=eye.at(i+.5f,j+.5f,z==emptyZ?0:z),c;
            if(z==emptyZ){
                V p=a-eye.dir*(a.y/eye.dir.y);
                float shadow=floor.at(p);
                float u=smooth(p.z,-9,3);
                c=mix(V{179,221,227},V{234,248,243},u);
                c=c*(1-.354f*shadow-.007f*a.x);
            }else{
                V n=film.norm[k];if(dot(n,eye.dir)<0)n=-n;
                float shade=dot(n,light)>.059f?local.occluded(a,n,.033f,.047f):0;
                c=lacquer(a,n,eye.dir,light,film.col[k].c,shade);
                c=c*(1-.35f*expf(-a.y*8.68f));
            }
            total=total+c;
        }
        writePixel(dst+3*(y*w+x),total/float(aa*aa));
    }
}
int main(int argc,char**argv){return movie(argc,argv,floatUp);}
