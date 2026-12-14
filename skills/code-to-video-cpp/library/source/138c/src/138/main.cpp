#include "ray.hpp"
struct Cradle{
    float frame;
    static constexpr float R=.644f,L=3.096f,h=.984f;
    V swing(int i,float target)const{
        float phase=(frame-23.f)/33.f*pi;
        float a=sin(phase);
        float attenuation=.993f-.132f*s(20.f,143.f,frame);
        float theta=(i==0?min(0.f,a):(i==4?max(0.f,a):0.f));
        theta*=(1.f+.037f*sq(theta))*.947f*attenuation;
        return {target+L*sinf(theta),h+L*(1-cosf(theta)),0};
    }
    void arrange(Trace& world){
        for(int i=0;i<5;i++){
            float x=(i-2)*2*R;
            V p=swing(i,x),pin={x,h+L,0};
            V tangent=norm(pin-p);
            world.balls.push_back({p,R,i==0?brass:(i==4?ruby:chrome)});
            V eye=p+tangent*R;
            world.hardware.push_back({eye,.079f,brass});
            for(int k:{-1,1}){
                V anchor=pin+Z*(k*.946f);
                world.rod(eye,anchor,.0126f,wire);
                world.hardware.push_back({anchor,.098f,brass});
            }
        }
        for(int k:{-1,1}){
            V a={0,h+L,k*.946f};
            world.rod(a-X*3.053f,a+X*3.053f,.055f,chrome);
            for(int s:{-1,1}){
                V edge=a+X*(3.041f*s);
                world.hardware.push_back({edge,.094f,brass});
                world.rod(edge,edge+Y*5.061f,.029f,wire);
            }
        }
        world.pyramid({-11.65f,0,13.3f},3.6f,5.43f,.17f,V(.667f,.083f,.77f));
        world.pyramid({-6.29f,0,15.45f},2.16f,3.54f,.62f,V(.996f,.189f,.381f));
        world.pyramid({11.63f,0,12.52f},3.26f,5.178f,.86f,V(.043f,.797f,.876f));
    }
    void paint(Film& f,float weight){
        float t=frame/143.f,swing=sinf((frame-23.f)*pi/33.f);
        float arc=mix(.308f,-.298f,s(0.f,1.f,t));
        V target={.415f*swing,1.968f-.104f*s(.4f,1.f,t),0};
        f.aim(V{11.31f*sinf(arc),2.67f+.59f*sinf(pi*t),-11.31f*cosf(arc)},target,1.546f+.069f*s(0.f,1.f,t));
        Trace world;world.footprint=.418f/f.cam.fx;
        arrange(world);
        for(int y=0;y<f.H;y++)for(int x=0;x<f.W;x++){
            V d=norm(f.cam.ray(x+.5f,y+.5f));
            f.pix[y*f.W+x].c=world.trace({f.cam.eye,d},0,0);
        }
        f.read(weight);
    }
};
int main(int argc,char** argv){
    if(argc!=6)return 2;
    int W=atoi(argv[2]),H=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
    for(int frame=first;frame<first+n;++frame){
        Film f(W,H,2);
        // Short shutter. Keep the swap frame sharp enough to inspect the contact.
        for(float tau:{-.079f,.079f})Cradle{frame+tau}.paint(f,.5f);
        f.print(frame,0.f,.085f);
    }
}
