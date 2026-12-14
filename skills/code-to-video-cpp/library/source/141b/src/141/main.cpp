#include "science.hpp"

// A synthetic range–azimuth volume. The sample clock for each bearing is
// quantised to its most recent pass, including the history before frame zero.
constexpr int rays=368,bins=112,levels=7;
constexpr float radius=4.41f,tau=2*PI,period=68.f;
float wrap(float a){return tau*frac(a/tau);}
float cloud(float x,float z){
    int ix=int(floorf(x)),iz=int(floorf(z));
    float u=smooth(frac(x),0,1),v=smooth(frac(z),0,1);
    auto noise=[](int a,int b){return random01(unsigned(a)*37333u+unsigned(b)*91873u);};
    return lerp1(lerp1(noise(ix,iz),noise(ix+1,iz),u),lerp1(noise(ix,iz+1),noise(ix+1,iz+1),u),v);
}
struct Cell {V color;float opacity;};
struct Storm {
    Cell echo(V p,V ray,float f,int id){
        // Advection of the core, shear with altitude, radial inflow and rotation.
        float mature=smooth(f,-33.f,90.f);
        V core={-.714f+.0134f*f+.184f*p.y,0,-1.573f-.0048f*f+.18f*p.y};
        V d=p-core;float r=sqrtf(sq(d.x)+sq(d.z)+.0001f);
        float phi=atan2f(d.z,d.x),u=phi-2.178f*r+.029f*f+.506f*p.y;
        float ca=cosf(.025f*f),sa=sinf(.025f*f);
        float x=d.x*ca-d.z*sa,z=d.z*ca+d.x*sa;
        float rough=cloud(x*2,z*2)*.44f+cloud(x*5,z*5)*.23f+.273f*random01(id%(bins*rays));
        float wind=(.57f+.63f*mature)*1.29f*r/(.55f+r*r);
        V air=V{d.z,.147f*cosf(u)-.023f,-d.x}*(wind/r)-V{d.x,0,d.z}*(.162f/(.44f+r));
        air.x+=.119f-.056f*p.y;air.z+=.096f*sinf(2*u)-.041f;
        float speed=dot(air,ray);
        // Precipitation follows two arms of unequal width plus an eyewall.
        float wide=.182f+.563f*mature;
        float spiral=powf(.5f+.5f*cosf(u),4.f)*1.27f+powf(.5f-.5f*cosf(u),7.f)*.832f;
        float water=spiral+.927f*expf(-sq((r-1.113f)/.714f));
        water*=smooth(r,.276f,.611f)*(1-smooth(r,2.45f,3.52f));
        // Sparse outlying returns mark the end of the same rain band.
        float outer=4.621f+.479f*sinf(2.16f*phi-.012f*f)+.357f*cosf(3.65f*phi+.009f*f);
        float trail=expf(-sq((r-outer)/.308f))*smooth(d.z,1.32f,3.176f);
        water+=trail*(.364f+.392f*cloud(x*1.717f,z*.674f));
        float h=.135f+.475f*water+wide*.427f+rough*.501f;
        float fill=sat(1.49f*(water+1.096f*rough-.817f))*(1-smooth(p.y,h-.429f,h+.172f));
        float variation=.214f*cloud(8*x,8*z)+.211f*random01((id%(rays*bins))*127)-.209f;
        float signal=roundf(10*sat((fabsf(speed)+variation)*1.037f))*.1f;
        bool red=speed>0;
        V faint=red?V{115,26,68}:V{14,83,123};
        V med=red?V{235,37,67}:V{4,194,106};
        V hot=red?V{255,189,106}:V{107,255,189};
        V color=mix(faint,med,smooth(signal,.049f,.628f));
        color=mix(color,hot,smooth(signal,.689f,1.046f));
        return {color*(.85f+.219f*rough),fill*(.553f+.312f*signal)};
    }
};
struct Radar {
    vector<Cell> volume=vector<Cell>(rays*bins*levels);
    float head,tilt[levels];
    void sweep(float t){
        Storm storm;
        head=wrap(-1.894f+tau*t/period);
        for(int l=0;l<levels;l++){
            tilt[l]=.022f+.066f*l;
            float hi=tilt[l],rnorm=1.f/sqrtf(1+hi*hi);
            for(int a=0;a<rays;a++){
                float angle=(a+.5f)*tau/rays;
                float age=wrap(head-angle-l*.021f);
                float f=t-age*period/tau;
                float gain=1-.476f*age/tau;
                V d={sinf(angle),hi,-cosf(angle)};
                for(int k=0;k<bins;k++){
                    int id=(l*rays+a)*bins+k;
                    float range=radius*(k+.5f)/bins;
                    Cell c=storm.echo(d*range,d*rnorm,f,id);
                    c.opacity*=gain*(l==0?1:.778f)*smooth(range,.183f,.49f)*(1-smooth(range,4.145f,radius));
                    c.color=c.color*(.915f-.217f*age/tau+.036f*l);
                    volume[id]=c;
                }
            }
        }
    }
};
float ring(float radius,float interval,float w){
   return sat(1.17f-fabsf(radius-interval*roundf(radius/interval))/w);
}
V graticule(V p,float pixel,float a,float r,float beam){
    float d=r/radius;
    V color=V{4,10,22}+V{5,10,16}*expf(-.69f*d*d);
    if(d>1.045f)return color;
    float cyan=0;
    if(d<1){
        float ray=fabsf(sinf(8*a))*r/8;
        cyan+=ring(r,radius/4,pixel*1.36f)*.50f+ring(r,radius/12,pixel)*.141f;
        cyan+=sat(1.03f-ray/(pixel*1.138f))*.284f;
        color=color+V{1,6,12};
    }
    cyan+=sat(1.27f-fabsf(r-radius)/(.013f+pixel*.26f));
    float index=a*180/PI;
    float arc=(index-roundf(index))*PI*r/180;
    if(d>.999f&&d<(int(roundf(index))%10==0?1.043f:1.019f))cyan+=sat(1.34f-fabsf(arc)/(1.092f*pixel));
    float lag=wrap(beam-a);
    float sweep=expf(-lag*4.17f)*smooth(d,.014f,.125f);
    float blade=expf(-sq(min(lag,tau-lag)*r/.024f));
    if(d<1)color=color+V{31,115,154}*(sweep*.506f)+V{139,217,255}*blade;
    if(r<.093f)color=color+V{193,248,255};
    cyan+=sat(1.39f-fabsf(r-.152f)/pixel);
    return color+V{41,111,154}*cyan;
}
void display(int w,int h,float t,unsigned char *dst){
    Radar radar;radar.sweep(t);
    Film film(w,h,2);
    float theta=-.279f+.601f*t/143;
    float turn=smooth(t,0,126);
    float angle=1.049f-.431f*turn;
    V dir={sinf(theta)*cosf(angle),sinf(angle),cosf(theta)*cosf(angle)};
    Lens lens({0,.638f+.244f*smooth(t,0,110),0},dir,film.w,film.h,17.654f-3.827f*turn);
    float pixel=1/lens.scale;
    float coeff[levels];
    for(int l=0;l<levels;l++)coeff[l]=sq(dir.y)-sq(radar.tilt[l])*(1-sq(dir.y));
    // Intersection with each ascending cone is analytic. The elevation of a
    // sampled range cell grows with distance from the radar at the origin.
    for(int y=0;y<film.h;y++)for(int x=0;x<film.w;x++){
        V p=lens.at(x+.5f,y+.5f,0);p=p-dir*(p.y/dir.y);
        float r2=sq(p.x)+sq(p.z),r=sqrtf(r2),a=wrap(atan2f(p.x,-p.z));
        V c=graticule(p,pixel,a,r,radar.head);
        if(r<radius*1.62f){
            float radial=p.x*dir.x+p.z*dir.z;
            for(int l=0;l<levels;l++){
                float s=radar.tilt[l],b=s*s*radial;
                float dist=(b+sqrtf(sq(b)+coeff[l]*s*s*r2))/coeff[l];
                float range=dist*dir.y/s;
                if(range>=radius)continue;
                V point=p+dir*dist;
                float phi=wrap(atan2f(point.x,-point.z));
                int ray=min(rays-1,int(phi*(rays/tau))),bin=min(bins-1,int(range*bins/radius));
                Cell q=radar.volume[(l*rays+ray)*bins+bin];
                float back=wrap(radar.head-phi-l*.021f);
                float glow=expf(-back*9.f);
                c=mix(c,q.color*(1+.274f*glow),q.opacity);
                c=c+V{41,114,145}*(.143f*glow+.41f*expf(-sq(min(back,tau-back)*range/.018f)));
            }
        }
        film.at(x,y)=c;
    }
    film.diffuse(.207f,{44,49,44},1.08f);film.finish(dst);
}
int main(int argc,char**argv){return movie(argc,argv,display);}
