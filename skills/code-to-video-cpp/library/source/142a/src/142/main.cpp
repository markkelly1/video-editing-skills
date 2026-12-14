#include "mesh.hpp"
#include "analysis.hpp"

enum Material {Surface=1,Wall=2,Brass=3,Silver=4,Shade=5,Copper=6,Grip=7};
constexpr float zFront=1.176f,zBack=-3.547f;
constexpr int slices=39;
struct Ensemble:Model{
    void spectrum(float t){
        static Spectra data;
        constexpr int bins=Spectra::count;
        auto point=[&](int k,int j){
            float x=(k/float(bins-1)-.5f)*9.165f;
            float height=1.747f*data.at(k,t-j*1.577f);
            return V{x,height,lerp1(zFront,zBack,j/float(slices))};
        };
        surface(bins-1,slices,Surface,[&](int k,int j){
            V u=point(min(k+1,bins-1),j)-point(max(0,k-1),j);
            V v=point(k,min(j+1,slices))-point(k,max(0,j-1));
            return vertex(point(k,j),unit(cross(u,v)));
        });
        surface(bins-1,1,Wall,[&](int k,int j){
            V p=point(k,0);
            if(j==0)p.y=0;
            return vertex(p,Z);
        });
    }
    void bend(V c,float r,float gauge,int sense,Ink mat){
        surface(46,20,mat,[&](int i,int j){
            float theta=i*PI/46.f-PI*.5f,phi=j*2*PI/20.f;
            V d={sense*cosf(theta),sinf(theta),0};
            V n=d*cosf(phi)+Z*sinf(phi);
            return vertex(c+d*r+n*gauge,n);
        });
    }
    void tube(float y,float lo,float hi,float r,int material){
        cyl({lo,y,0},{hi,y,0},r,material,32);
    }
    void tie(float x,float lo,float hi){
        cyl({x,lo,0},{x,hi,0},.037f,Brass,24);
        for(float y:{lo,hi}){
            tube(y,x-.093f,x+.094f,.081f,Copper);
            tube(y,x-.054f,x+.054f,.089f,Brass);
        }
    }
    void bell(){
        // The outer bell and the dark return casting share a rolled bead.
        V c={-3.712f,.759f,0};
        vector<Profile> outside,inside;
        for(int i=0;i<=98;i++){
            float x=3.452f*(1-sq(1-i/98.f));
            float r=.068f+.017f*x+.539f/powf(1+2.983f*(3.452f-x),1.61f);
            outside.push_back({x,r});
            inside.push_back({x,r-.018f});
        }
        turn(c,X,Brass,outside,112);
        std::reverse(inside.begin(),inside.end());
        turn(c,X,Shade,inside,112);
        torus(c+X*3.452f,X,.653f,.022f,Brass,104,14);
        for(float x:{-2.517f,-2.441f})tube(.759f,x-.012f,x+.012f,.124f,Copper);
    }
    void trombone(float t){
        // Rotate the plane of the slide slightly away from the bell section.
        f=Frame{{.347f,-1.071f,2.632f}};
        bell();
        bend({-3.712f,.2995f,0},.4595f,.075f,-1,Brass);
        tube(-.16f,-3.712f,-1.864f,.068f,Brass);
        for(float y:{.759f,-.16f}){
            tube(y,-3.617f,-3.341f,.085f,Silver);
            tube(y,-3.328f,-3.271f,.092f,Brass);
        }
        tie(-3.095f,-.16f,.759f);
        tie(-2.209f,-.16f,.759f);
        float stop=-.838f+extension(t),end=1.881f+extension(t);
        Frame bellFrame=f;f=bellFrame*tilt({0,-.16f,0},-.537f);
        for(float y:{0.f,-.528f}){
            tube(y,-1.995f,1.76f,.047f,Silver);
            tube(y,-2.01f,-1.718f,.073f,Brass);
            tube(y,stop,end,.061f,Brass);
            tube(y,stop-.044f,stop+.127f,.078f,Copper);
            tube(y,end-.154f,end-.072f,.072f,Silver);
        }
        tie(-1.608f,-.528f,0);
        tie(stop+.224f,-.528f,0);
        bend({end,-.264f,0},.264f,.061f,1,Brass);
        turn({-2.602f,-.528f,0},X,Silver,{{0,.087f},{0,.117f},{.055f,.117f},{.142f,.069f},{.197f,.041f},{.601f,.037f}},44);
        torus({-2.601f,-.528f,0},X,.1f,.018f,Silver,36,12);
        f=bellFrame;
    }
};
V reflective(V n,V p,V view,int kind){
    if(dot(n,view)<0)n=-n;
    V d=n*(2*dot(n,view))-view;
    float band=d.y+.071f*p.x-.021f*p.y;
    float top=expf(-sq((band-.76f)/.228f)),stripe=expf(-sq((band-.217f)/.121f));
    float low=expf(-sq((band+.624f)/.143f));
    float side=expf(-sq((d.x+.74f)/.221f))*sat(d.z+.763f);
    float warm=.247f+.785f*top+.176f*(band+1)+.395f*low+.34f*side;
    float highlight=.838f*stripe+.529f*top+.259f*side;
    V metal=kind==Silver?V{153,177,206}:kind==Copper?V{195,86,38}:V{224,139,42};
    V radiance=metal*warm+mix(V{255,226,153},V{255,247,231},top)*highlight;
    if(kind==Shade)radiance=radiance*(.329f+.428f*smooth(p.x,-.91f,-.258f));
    return radiance+V{114,72,105}*(.43f*low);
}
V ribbon(float age,float peak){
    V cold=mix(V{46,196,217},V{94,63,237},smooth(age,.55f,.978f));
    V warm=mix(V{255,145,36},V{245,31,132},smooth(age,.047f,.494f));
    return mix(mix(warm,cold,smooth(age,.358f,.774f)),V{255,246,221},.601f*sat(peak));
}
void frame(int w,int h,float t,unsigned char *dst){
    Film film(w,h,3);
    float a=.247f-.123f*smooth(t,-14,160),e=.443f+.064f*sinf(t*PI/143);
    Lens eye({0,.134f,.06f},{sinf(a)*cosf(e),sinf(e),cosf(a)*cosf(e)},film.w,film.h,13.789f);
    Ensemble scene;
    scene.spectrum(t);scene.trombone(t);
    Target image(eye);image.draw(scene);
    for(int y=0;y<film.h;y++)for(int x=0;x<film.w;x++){
        int i=y*film.w+x;float depth=image.d[i];
        if(depth==emptyZ){
            float r=sq(x/float(film.w)-.452f)+sq(y/float(film.h)-.382f);
            film.p[i]=V{6,4,16}+V{19,9,20}*expf(-r*5);
            continue;
        }
        V p=eye.at(x+.5f,y+.5f,depth),n=image.norm[i];
        int type=image.col[i].c;
        if(type==Surface){
            float age=sat((zFront-p.z)/(zFront-zBack)),k=age*slices;
            float gap=fabsf(k-roundf(k))*(zFront-zBack)/slices;
            float factor=clamp(fabsf(dot(n,eye.dir))/(.064f+fabsf(n.y)),.069f,1.238f);
            float width=gap*factor*eye.scale;
            float wire=sat(1.545f*film.w/2048.f+.48f-width);
            V color=ribbon(age,p.y*.613f);
            float side=clamp(.2f+.18f*dot(n,unit({-.68f,.76f,.162f})),.11f,.42f);
            film.p[i]=V{9,4,22}+color*(side+.691f*wire+.104f*p.y);
        }else if(type==Wall){
            film.p[i]=mix(V{66,17,27},V{244,82,13},sat(p.y*.736f));
        }else film.p[i]=reflective(n,p,eye.dir,type);
    }
    film.diffuse(.324f,{56,48,56},.902f);
    film.finish(dst);
}
int main(int argc,char**argv){return movie(argc,argv,frame);}
