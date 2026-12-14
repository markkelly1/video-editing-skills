#include "science.hpp"

// Synthetic microtomogram of a chambered shell. For every sample column an
// angular coordinate identifies the whorl. The cross section is elliptical,
// and individual curved partitions sweep from the wall to its inner lip.
struct Whorl {float wall,depth,angle,scale,septa,lip,ridge;};
struct Shell {
    static constexpr int side=580;
    static constexpr float width=3.87f,height=3.56f;
    vector<Whorl> volume;
    Shell():volume(side*side){
        for(int y=0;y<side;y++)for(int x=0;x<side;x++){
            float px=((x+.5f)/side-.5f)*width+.414f;
            float py=(.5f-(y+.5f)/side)*height+.156f;
            float rho=sqrtf(px*px+py*py);
            float angle=atan2f(py,px)+.562f;
            if(angle<-.074f)angle+=PI*2;
            auto &c=volume[y*side+x];
            c.scale=0;
            for(int i=0;i<4;i++,angle+=PI*2){
                float r=1.51f*expf(-angle*.173f),k=.498f*r;
                float u=(rho-r)/k;
                if(fabsf(u)>1.019f)continue;
                float thickness=.902f*k;
                c={u,1/thickness,angle,r,angle*3.74f+.14f*sinf(angle*3.17f)-.21f*u,
                   angle-.035f*u*u,1+.013f*sinf(69*angle)+.004f*sinf(147*angle-.144f)};
                break;
            }
        }
    }
    // Air attenuates nothing. Calcite, the darker septa and the outer lip
    // differ in density. This is an illustrative model, not a measured scan.
    void section(vector<float> &image,float z) const {
        for(int i=0;i<side*side;i++){
            auto c=volume[i];image[i]=0;if(c.scale==0)continue;
            float v=z*c.depth,d=c.wall*c.wall+v*v;
            if(d>1.12f||c.lip<.025f*v*v)continue;
            float border=.0063f+.018f*c.scale;
            float shell=sat(.49f+(border-fabsf(sqrtf(d)-c.ridge)*.498f*c.scale)*90.f);
            float a=c.septa+.316f*(1-d);
            float e=fabsf(a-roundf(a))*.265f*c.scale;
            float cell=(roundf(a)>=3&&d<1.f)?sat(.5f+(.0062f+.0097f*c.scale-e)*106.f):0;
            float lip=c.lip-.025f*v*v;
            float strength=max(shell,.824f*cell);
            if(lip<.027f&&d>.884f)strength=1;
            // Banded shell growth and the thinner, darker septa.
            float stone=.762f+.129f*random01(i+5)+.055f*c.wall+.13f*(c.ridge-1)*60.f;
            stone*=.69f+.31f*sat(.96f-fabsf(v));
            strength=max(strength,.09f*sat(1.09f-d));
            image[i]=stone*strength;
        }
    }
};
struct Scanner {
    const Shell source;
    vector<float> plane=vector<float>(Shell::side*Shell::side);
    void scan(Film &out,float t){
        float sweep=smooth(t,-4,79),isolate=ease(t,67,126);
        float focus=.638f*(1-sweep),gap=.086f+.101f*sweep;
        float az=.558f+.432f*smooth(t,-2,131)+.045f*t/143;
        float span=8.384f+.746f*isolate;
        Lens eye({0,0,0},{0,.142f-.091f*isolate,1},out.w,out.h,span);
        for(int y=0;y<out.h;y++)for(int x=0;x<out.w;x++){
            float r2=sq(float(x)/out.w-.5f)+sq(float(y)/out.h-.47f);
            out.at(x,y)=V{5,7,10}+V{8,10,13}*expf(-r2*6.f);
        }
        int n=22;
        for(int j=n;j>=0;j--){
            float depth=j==0?focus:(11-j)*.061f;
            float exposed=j==0?1:smooth(focus-depth,0,.056f);
            if(exposed<=0)continue;
            source.section(plane,depth);
            float active=j==0;
            float z=focus+(depth-focus)*(gap/.061f);
            float pull=active?isolate:0;
            V p={z*sinf(az)+.04f+.53f*sweep-1.537f*isolate+3.044f*pull,-.062f+.093f*isolate,z*cosf(az)+.842f*pull};
            Frame card=yaw(p,az*(1-pull)-.119f*pull*(1.99f-1.45f*t/143));
            V a=eye.project(card({-1.935f,1.78f,0}));
            V u=eye.project(card({1.935f,1.78f,0}))-a;
            V v=eye.project(card({-1.935f,-1.78f,0}))-a;
            int W=Shell::side;
            float strength=(active?1.f:.602f+.195f*(1-j/25.f))*(1-(1-active)*isolate*.085f);
            float sheet=(active?1:.473f)*(.347f+.653f*smooth(sweep,0,.685f))*exposed;
            float trans=active?(.118f+.587f*sweep):(.036f*sweep*exposed);
            for(int x=max(0,int(a.x));x<min(out.w,int(a.x+u.x+1));x++){
                float tx=(x+.5f-a.x)/u.x;
                float top=a.y+u.y*tx;
                float ix=clamp(tx*W-.5f,0.f,W-1.002f);
                int X0=int(ix);float dx=frac(ix);
                for(int y=max(0,int(top));y<min(out.h,int(top+v.y+1));y++){
                    float ty=(y+.5f-top)/v.y;
                    float iy=clamp(ty*W-.5f,0.f,W-1.002f);
                    int ix0=int(iy)*W+X0;float dy=frac(iy);
                    float b=lerp1(lerp1(plane[ix0],plane[ix0+1],dx),lerp1(plane[ix0+W],plane[ix0+W+1],dx),dy);
                    V &c=out.at(x,y);
                    float edge=min(min(tx,1-tx)*u.x,min(ty,1-ty)*v.y);
                    float border=sat(edge+.5f)*sat((active?.873f:.53f)*out.w/1024.f+.5f-edge);
                    if(edge<0)continue;
                    c=mix(c,V{9,13,18},trans)+V{132,157,177}*(sheet*border);
                    if(b>.001f){
                      float white=active?min(1.f,1.35f*b):b;
                      c=mix(c,(active?V{254,255,251}:V{196,207,214})*(strength*(.32f+.754f*white)),min(1.f,b*1.46f)*exposed);
                    }
                }
            }
        }
        out.diffuse(.323f,{50,54,58},.83f);
    }
};
void frame(int w,int h,float t,unsigned char* dst){
    static Scanner scanner;
    Film screen(w,h,2);
    scanner.scan(screen,t);screen.finish(dst);
}
int main(int argc,char**argv){return movie(argc,argv,frame);}
