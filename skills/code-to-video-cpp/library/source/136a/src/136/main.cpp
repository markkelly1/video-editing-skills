// A light-sensitive sheet, an articulated pressed fern and the surface of the rinse.
#include "stage.hpp"
using namespace art;
enum {STIPE=1, LEAF, PAPER, TRAY};
V axis(int k,float u){
    if(k==0)return cubic(V(-2.10f,-1.165f),V(-.93f,.014f),V(.84f,.14f),V(2.251f,.866f),u);
    if(k==1)return cubic(V(-2.225f,-1.04f),V(-2.28f,-.36f),V(-2.07f,.48f),V(-1.87f,1.054f),u);
    return cubic(V(-.12f,-1.14f),V(.73f,-.99f),V(1.63f,-.78f),V(2.315f,-.23f),u);
}
struct Specimen{
    Stage&s;
    float t;
    V bend(V p)const{
        float u=sat((p.x+2.3f)/4.7f);
        float wav=window(.02f,.21f,.28f,.42f,t)*S(.51f,1.f,u);
        float lift=S(.218f+.079f*u,.537f+.045f*u,t);
        float curl=sin(pi*lift);
        p.z+=.056f+.125f*wav+.58f*curl+.88f*lift+.074f*sn(3*p.x+21*t)*curl;
        p.y+=.07f*wav+.49f*curl+3.83f*lift;
        p.x-=.29f*curl+1.28f*lift;
        return p;
    }
    void blade(V a,V b,float w,float bow,float code){
        V e=unit(b-a),n=V(-e.y,e.x);
        s.grid(11,4,LEAF,[&](float u,float v){
            float h=powf(pos(sn(pi*u)),.61f)*(1.19f-.61f*u);
            float f=v*2-1;
            float width=w*h*(1+.076f*sn(41*u+code));
            V x=mix(a,b,u)+n*(sn(pi*u)*bow+f*width);
            x.z+=.27f*width*(1-f*f)+.011f*f*sn(u*pi+code);
            return Point(bend(x),{code,w,0},u,v);
        });
    }
    void fern(int k){
        int count=k==0?14:(k==1?10:10);
        float size=k==0?.88f:(k==1?.392f:.46f);
        s.tube(85,8,STIPE,{},[&](float u){return bend(axis(k,u)+Z*.019f);},
            [&](float u){return size*(.025f-.020f*u);});
        for(int i=0;i<count;i++)for(int sign:{-1,1}){
            int code=791*k+i*37+sign;
            float u=(i+.21f*(sign+1))/count;
            float base=mix(k==2?.30f:.137f,.987f,u);
            V a=axis(k,base),f=unit(axis(k,base+.004f)-axis(k,base-.004f)),n=V(-f.y,f.x)*float(sign);
            float l=size*(.43f+.65f*sn(1.15f+u*1.81f))*(1-.81f*S(.43f,1.f,u));
            if(k==0)l*=sign==1?1.08f:.84f;
            l*=.9f+.164f*noise(code,9);
            float lean=.32f+.4f*u+.18f*noise(code);
            V fwd=unit(n+f*lean);
            auto rib=[&](float q){
                V side=a+fwd*(q*l)+f*(.31f*q*q*l);
                side.z+=.021f+.023f*sn(pi*q+code);
                return side;
            };
            s.tube(15,6,STIPE,{},[&](float q){return bend(rib(q));},
               [&](float q){return size*(.0115f-.007f*q);});
            int teeth=max(2,int(12.2f*l));
            for(int j=0;j<teeth;j++)for(int d:{-1,1}){
                float q=(j+.12f*(d+1))/teeth;
                V v=rib(q),r=unit(rib(q+.02f)-rib(q));
                float span=min(.155f*size,.29f*l)*(.81f+.24f*sn(q*pi))*(1-.48f*S(.45f,1.f,q));
                V tip=v+unit(r*(.78f+q*.63f)+V(-r.y,r.x)*float(d))*span;
                blade(v,tip,min(.040f*size,.31f*span),d*.007f,code+j*3+d);
            }
            blade(rib(.82f),rib(1)+fwd*(.064f*size),.035f*size,.008f,code);
        }
        blade(axis(k,.96f),axis(k,1.026f),.044f*size,.005f,k*9);
    }
    void all(){for(int k:{0,1,2})fern(k);}
};
struct LightRecord{
    static constexpr int W=1600,H=896;
    static constexpr float scale=6.2f;
    vector<V> trace;
    vector<V> exposure(float t){
        Stage m(W,H,1,t,'a');
        Specimen{m,t}.all();
        m.cam=View(W,H,{0,0,10000},{},10000/scale);
        m.raster<false>();
        vector<V> values(W*H);
        for(int i=0;i<W*H;i++){
            auto hit=m.hits[i];if(hit.t<0)continue;
            auto h=m.surface(hit);
            float keep=h.mat==LEAF?.77f+.22f*bell((h.v-.5f)*13.f)-.048f*h.u+.055f*sn(h.c.x):1.f;
            values[i]={keep,h.p.z,1};
        }
        // Increased separation from the paper gives the raised tip a softer shadow.
        auto penumbra=m.blur(values,t==0?1:3,1);
        for(int i=0;i<W*H;i++)values[i]=mix(values[i],penumbra[i],t==0?.28f:.73f);
        return values;
    }
    LightRecord(){
        trace=exposure(0);auto tip=exposure(.221f);
        for(int i=0;i<W*H;i++)trace[i]=mix(trace[i],tip[i],.32f);
    }
    float at(float x,float y)const{return sample(trace,W,H,W*(x/scale+.5f),H*.5f-W*y/scale).x;}
};
struct Blue{
    Stage&s; const LightRecord& record;
    float t;
    float front(float x,float y){
        return 8.12f*((t-.537f)/.445f)-4.08f-x+.40f*y+.079f*sn(y*7+t*10)+.072f*sn(5*x+4*y);
    }
    void mount(){
        V focus={.012f,.003f,0};
        s.cam=View(s.W,s.H,focus+V(.16f-.22f*t,-2.05f+.92f*t,11.84f),focus,1.95f+.051f*t);
        s.shadows(1344,{-5,6,12},{},2.15f);
        s.grid(72,64,TRAY,[&](float u,float v){return Point({10*u-5,8*v-4,-.037f},{});});
        s.grid(270,165,PAPER,[&](float u,float v){
            float x=(u-.5f)*5.60f,y=(v-.5f)*3.067f;
            x+=.012f*S(2.67f,2.8f,abs(x))*n2(x*4,y*54);
            y+=.009f*S(1.44f,1.53f,abs(y))*n2(x*49,y*7);
            float q=front(x,y);
            float z=.003f*sn(4*x+2*y)+.002f*sn(3*y-9*x)+.008f*fb(x*5,y*3);
            z+=.013f*S(.00f,.12f,q)+.034f*bell((q-.065f)*13)+.012f*sn(q*31)*S(.00f,.27f,q)*S(1.8f,.16f,q);
            return Point({x,y,z},{},x,y);
        });
        if(t<.625f)Specimen{s,t}.all();
    }
    V shade(Surface h){
        V key=unit(s.light.f.p-h.p);
        float light=pos(dot(h.n,key)),vis=s.visibility(h.p,.012f);
        float x=h.u,y=h.v;
        if(h.mat==TRAY){
            float f=fb(h.p.x*1.4f,h.p.y*12);
            return (rgb(0x344247)+V(13,13,12)*f)*(.70f+.30f*vis);
        }
        if(h.mat!=PAPER){
            float depth=.67f+.29f*sn(h.c.x*12.658f);
            V c=mix(rgb(0x183627),rgb(0x839638),depth*light);
            float vein=bell((h.v-.5f)*15);
            c+=V(41,45,22)*vein;
            if(h.mat==STIPE)c=rgb(0x958146)+V(45,62,6)*light;
            c+=V(39,43,8)*powf(pos(dot(h.n,unit(h.view+key))),12);
            return c*(.66f+.34f*vis);
        }
        float f=n2(125*x,170*y),k=n2(53*x,45*y),g=fb(x*2,y*1.8f);
        float q=front(x,y);
        float depth=S(-.075f,.078f,q+.014f*f+.019f*g);
        float ripple=bell((q-.07f)*10)+.27f*bell((q-.37f)*6);
        float shift=.072f*ripple;
        float print=record.at(x+.002f*f+shift*h.n.x,y+.003f*k+shift*h.n.y);
        float dry=S(.021f,.50f,t);
        V ground=mix(rgb(0x819879),rgb(0x155782),dry);
        V reserve=mix(rgb(0xc0bf76),rgb(0x83a3a0),dry);
        ground=mix(ground,mix(rgb(0x043273),rgb(0x004fa3),sat(.39f+.84f*g+.14f*k)),depth);
        reserve=mix(reserve,rgb(0xebfcf0),depth);
        V dye=mix(ground,reserve,sat(print*1.13f+.017f*f));
        float margin=max(abs(x)-2.64f,abs(y)-1.38f);
        float tatter=.023f*n2(x*6,y*6)+.011f*k+.007f*f+.013f*n2(x*155,y*3);
        float edge=S(.055f,.076f,margin+tatter);
        float drag=S(.0f,.083f,margin+tatter)*(.17f+.17f*n2(128*x,2*y));
        V c=mix(dye,rgb(0xf2e8d2)+white*(9*g),sat(edge+drag));
        c*=.73f+.34f*light;
        c+=V(13,22,27)*ripple;
        c+=V(58,62,72)*powf(pos(dot(h.n,unit(h.view+key))),29)*depth*ripple;
        c+=V(7,8,9)*sn(26*q-5*t)*bell(q-.8f)*depth;
        c+=white*(9*f+3*k+9*g);
        return c*(.58f+.42f*vis);
    }
    void print(){
        mount();s.develop([&](Surface h,int,int){return shade(h);});
        for(int i=0;i<s.w*s.h;i++)s.color[i]+=white*(randpm(i)*2.3f);
        s.emit();
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 64;
    int w=atoi(argv[2]),h=atoi(argv[3]),a=atoi(argv[4]),k=atoi(argv[5]);
    LightRecord record;
    for(int f=a;f<a+k;f++){Stage s(w,h,2,f/143.f,'a');Blue{s,record,s.t}.print();}
}
