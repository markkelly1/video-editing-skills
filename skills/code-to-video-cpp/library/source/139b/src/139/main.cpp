#include "film.hpp"

// Phase space. Start after the transient, just before a two-turn escape.
struct State{
    double x,y,z;
    State step(State k,double h)const{return {x+k.x*h,y+k.y*h,z+k.z*h};}
    State flow()const{return {10*(y-x),x*(28-z)-y,x*y-(8./3.)*z};}
    State next(double h)const{
        State a=flow(), b=step(a,h/2).flow(), c=step(b,h/2).flow(), d=step(c,h).flow();
        return step(a,h/6).step(b,h/3).step(c,h/3).step(d,h/6);
    }
    V pos()const{return V(float((x+y)*.707106781),float(z-25),float((x-y)*.707106781));}
};
struct Sample{V p;float length;};
struct Orbit{
    vector<Sample> track;
    Orbit(){
        State s{-13.244085333883728,-16.076631277581278,30.069652329871};
        V prev=s.pos();
        double distance=0;
        for(int i=0;i<62400;i++){
            V p=s.pos();
            distance+=len(p-prev);
            track.push_back({p,float(distance)});
            prev=p;s=s.next(1./400.);
        }
    }
    V at(float dist)const{
        auto end=std::lower_bound(track.begin()+1,track.end(),dist,[](auto p,float a){return p.length<a;});
        auto start=end-1;
        return mix(start->p,end->p,(dist-start->length)/(end->length-start->length));
    }
};

// Integrate a luminous filament along its projected tangent. The endpoint
// weights of adjacent pieces add up, even when the tangent points at our eye.
struct Strand{
    Film& f;
    static float edge(float x){
        float y=clamp(x*.54f,-1.f,1.f);
        return .5f+y*(.9375f+y*y*(-.625f+.1875f*y*y));
    }
    void light(Screen a, Screen b,float radius,V tint){
        float scale=(a.q+b.q)*.5f*f.cam.fx;
        float r=radius*scale;
        float w=sqrtf(r*r+.222f);
        float x=b.x-a.x,y=b.y-a.y;
        float l=sqrtf(x*x+y*y+1.e-12f);
        float pad=2.f*w;
        int x0=max(0,int(min(a.x,b.x)-pad)),x1=min(f.W-1,int(max(a.x,b.x)+pad));
        int y0=max(0,int(min(a.y,b.y)-pad)),y1=min(f.H-1,int(max(a.y,b.y)+pad));
        float inv=1.f/(l*w);
        float u=x*inv,v=y*inv,h=l/w;
        tint*=r/w;
        for(int j=y0;j<=y1;j++){
            float dx=x0+.5f-a.x,dy=j+.5f-a.y;
            float q=dx*u+dy*v,n=dx*v-dy*u;
            Pixel* p=&f.pix[j*f.W+x0];
            for(int i=x0;i<=x1;i++,p++,q+=u,n+=v){
                float z=1.f-n*n*.252f;
                if(z<=0.f)continue;
                float a=edge(q)-edge(q-h);
                p->c+=tint*(a*quart(z));
            }
        }
    }
};

struct Butterfly{
    Film& f;
    const Orbit& orbit;
    float t;
    float blend=s(1.81f,4.718f,t);
    float progress=t/6.f;
    float lead=46.f+287.f*(progress-.021f*sinf(tau*progress));
    V point=orbit.at(lead);
    V flame={1.f,.479f,.178f},ice={.115f,.755f,.976f};
    void field(){
        Strand pen{f};
        Screen last=f.project(orbit.track[0].p);
        V p0=orbit.track[0].p;
        for(int i=1;i<orbit.track.size();i++){
            auto sample=orbit.track[i];
            V p=sample.p;
            Screen current=f.project(p);
            float side=s(-8.f,10.f,p.x-.12f*p.y);
            float depth=dot(p,f.cam.fw);
            float facing=dot(norm(p-p0),f.cam.fw);
            float attn=1-.49f*s(-5.f,9.f,depth);
            float select=mix(1.f-blend,blend,side);
            float shift=sample.length-39.f*t;
            float peak=bell((fract(shift/101.414f)-.5f)*14.f);
            float pulse=wave(shift*.213f)*.23f+.39f*wave(shift*.062835f)+.56f*peak;
            float scatter=1.f/(1.f+.088f*len2(point-p));
            float freq=.5f+.5f*sinf(.11f*p.y+3.f*facing+1.1f*depth);
            float intensity=(.412f+.31f*select)*(.53f+.91f*pulse)*attn*(1.15f-.41f*sq(facing));
            V tint=mix(flame,ice,side);
            tint=mix(tint,V(.494f,.216f,.965f),.76f*freq*(1-.61f*select));
            tint=tint*intensity+mix(flame,ice,s(203.f,228.f,lead))*(.648f*scatter);
            float size=.0421f+.0091f*sat(.33f*(p.y+3.f))+.034f*peak;
            pen.light(last,current,size,tint);
            last=current;p0=p;
        }
    }
    void shuttle(){
        Strand pen{f};
        float run=min(lead,147.f);
        V warm=mix(V(1.f,.342f,.05f),V(.014f,.932f,1.f),s(200.f,233.f,lead));
        Screen last=f.project(point);
        for(float i=.13f;i<run;i+=.13f){
            float a=expf(-i/29.f),b=expf(-i/4.73f);
            V p=orbit.at(lead-i);
            Screen q=f.project(p);
            V tint=mix(warm,white,.28f+.67f*b);
            pen.light(last,q,.077f+.129f*a+.209f*b,tint*(2.68f*a+3.51f*b));
            pen.light(last,q,.38f+.92f*b,warm*(.199f*a+.725f*b));
            last=q;
        }
        f.mote(point,.926f,white,6.f);
        f.mote(point,2.01f,warm,1.272f);
        f.mote(point,5.96f,warm,.315f);
        f.mote(point,13.f,warm,.112f);
    }
    void draw(){
        float azimuth=-.57f+1.141f*s(-.6f,6.4f,t);
        float pitch=.261f*cosf(progress*pi);
        float roll=.113f*cosf(progress*tau+.64f);
        V focus=V(3.24f-6.48f*s(.4f,5.f,t),.93f,0);
        float d=93.f-6.5f*bell((t-3.138f)*.92f);
        V eye=focus+rot(rot(-Z,X,pitch),Y,azimuth)*d;
        f.aim(eye,focus,1.702f-.071f*bell((t-3.18f)*.713f),roll);
        f.sky([&](V dir,int x,int y){
            float a=(x-.5f*f.w)/f.h,b=(y-.5f*f.h)/f.h;
            return V(.004f,.007f,.023f)+V(.024f,.018f,.046f)*bell(a*1.56f)*bell((b+.12f)*2.72f);
        });
        field();shuttle();f.read();
        for(V& c:f.img)c=V(1-expf(-c.x),1-expf(-c.y),1-expf(-c.z));
        f.glow(.436f,.49f,3);f.glow(.298f,.51f,12);
    }
};
int main(int argc,char** argv){
    if(argc!=6)return 2;
    int W=atoi(argv[2]),H=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
    Orbit orbit;
    for(int frame=first;frame<first+n;frame++){
        Film f(W,H,1);
        Butterfly{f,orbit,frame/24.f}.draw();
        f.print(frame,.0023f,.31f);
    }
}
