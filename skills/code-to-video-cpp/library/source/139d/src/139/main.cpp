#include "studio.hpp"

enum Finish {Indigo=1,Marigold,Vermilion,Clay,Graphite,Steel,Brass,Wood,Paper,Teal,Rule,Silver,Elastic,Blade,Core};
struct Placement {
    V p;float a,lift=0,tilt=0;
    V at(V v)const{return p+rz(rx(v,tilt),a)+V(0,0,lift);}
};
float transit(float a,float t){return ramp(a,a+29,t);}
Placement settle(float f,float start,V spot,V offset,float angle,float height){
    float u=transit(start,f),s=4*u*(1-u);
    float t=(f-start-24)/11;
    float back=t>0?.047f*sinf(t*pi*1.45f)*gauss((t-.38f)/.49f):0;
    float k=1-u-back;
    return {spot+offset*k,angle*k,s*height,s*.094f};
}
struct Desk{
    Stage &s;float f;
    void box(Placement frame,V c,V size,float radius,int mat){
        // Rounded rectangular section, then two small bullnoses along z.
        float r=min(min(size.x,size.y)*.48f,radius),z=size.z*.5f,fillet=min(z*.72f,.7f*r);
        s.patch(44,12,mat,[&](float u,float v){
            int j=min(3,int(u*4));float h=(u*44-11*j);
            float b=j*pi*.5f+(h/10.f)*pi*.5f;
            
            V p=V((j==0||j==3?1:-1)*(size.x*.5f-r),(j<2?1:-1)*(size.y*.5f-r));
            V d=V(cosf(b),sinf(b));
            if(v==0||v==1)return frame.at(c+V(0,0,v==0?-z:z));
            float y=(v-.5f)*1.2f*pi;
            float height=(v<.5f?-1:1)*(z-fillet)+fillet*sinf(y);
            return frame.at(c+p+d*(r-fillet+fillet*cosf(y))+V(0,0,height));
        });
    }
    void lathe(Placement frame,V c,Profile r,int mat,int n=40){
        s.patch(n,4*r.x.size(),mat,[&](float u,float v){
            V a=r(v);
            return frame.at(c+V(cosf(turn*u)*a.x,sinf(turn*u)*a.x,a.y));
        });
    }
    void wire(Placement frame,Profile path,float r,int mat){
        s.patch(14,path.x.size()*6,mat,[&](float u,float v){
            V p=path(v),d=unit(path(v+.001f)-path(v-.001f));
            V a=unit(cross(d,{0,0,1})),b=cross(d,a);
            return frame.at(p+r*(a*cosf(turn*u)+b*sinf(turn*u)));
        });
    }
    void pad(){
        auto p=settle(f,44,{-2.354f,.603f},{.068f,-.017f},-.118f,.083f);
        box(p,{0,0,.019f},{2.005f,2.215f,.037f},.082f,Indigo);
        box(p,{0,0,.089f},{1.971f,2.18f,.123f},.079f,Paper);
        box(p,{0,0,.171f},{2.005f,2.215f,.045f},.081f,Indigo);
        box(p,{.742f,0,.203f},{.102f,2.216f,.023f},.012f,Elastic);
        for(int i=0;i<14;i++){
            V home(-.93f,-.9984f+.1536f*i,.113f);
            s.patch(12,26,Silver,[&](float u,float v){
                float a=turn*v;
                return p.at(home+V(cosf(a)*(.133f+.015f*cosf(u*turn)),.015f*sinf(u*turn),sinf(a)*(.128f+.015f*cosf(u*turn))));
            });
        }
        lathe(p,{-.563f,.772f,.196f},{{.001f,0},{.144f,0},{.151f,.005f},{.142f,.011f},{.001f,.011f}},Brass);
        lathe(p,{-.563f,.772f,.209f},{{.003f,0},{.118f,.003f},{.11f,.006f},{.003f,.006f}},Indigo);
        lathe(p,{-.563f,.772f,.217f},{{.002f,0},{.041f,.001f},{.035f,.006f},{.002f,.006f}},Brass);
    }
    void pencil(int i){
        float u=ramp(4,48,f);
        V start(-2.137f,.649f,.34f),end(-.656f,0,.094f);
        float lift=4*u*(1-u),angle=(-pi*.5f-.118f)*(1-u);
        float land=ramp(41+i*3,54+i*3,f);
        V centre=mix(start,end,u)+rz(V((i-1)*.341f,.084f*(i-1)*lift),angle);
        centre.z=.094f+.24f*(1-land)+.256f*lift;
        Placement p{centre,angle,.077f*gauss((f-56-i*3)/2.9f),-.101f*lift};
        auto cylinder=[&](float y0,float y1,float r0,float r1,int mat,int cuts=32){
            s.patch(cuts,4,mat,[&](float u,float v){
                return p.at(V(0,y0+(y1-y0)*v)+ring(turn*u)*(r0+(r1-r0)*v));
            });
        };
        cylinder(-1.355f,1.263f,.102f,.102f,Marigold,6);
        for(int j=0;j<6;j++){
            s.patch(7,2,Marigold,[&](float u,float v){
               float a=(j+u)*pi/3;
               float r=.102f*cosf(pi/6)/cosf((u-.5f)*pi/3);
               return p.at(V(0,1.257f+v*(.074f+.044f*sinf(u*pi)),0)+ring(a)*r);
            },false);
        }
        cylinder(1.251f,1.596f,.096f,.027f,Wood);cylinder(1.594f,1.701f,.027f,.002f,Graphite);
        cylinder(-1.511f,-1.309f,.107f,.107f,Brass);
        for(int k=0;k<5;k++)cylinder(-1.497f+.04f*k,-1.488f+.04f*k,.114f,.114f,Silver);
        cylinder(-1.687f,-1.504f,.091f,.091f,Clay);
        cylinder(-1.703f,-1.687f,.001f,.091f,Clay);
    }
    void clip(int i){
        auto p=settle(f,24+11*i,{-3.011f+.921f*i,-1.158f},{-.002f,-.118f+.092f*i},-.521f+i*.725f,.126f);
        box(p,{0,-.246f,.124f},{.69f,.48f,.248f},.036f,i==0?Graphite:Vermilion);
        for(float side:{-1.f,1.f}){
            box(p,{.267f*side,-.051f,.188f},{.118f,.075f,.093f},.032f,Steel);
        }
        wire(p,{{-.294f,-.04f,.235f},{-.203f,-.038f,.253f},{-.181f,.018f,.26f},{-.106f,.347f,.268f},
                {-.088f,.431f,.268f},{.001f,.474f,.268f},{.088f,.431f,.268f},{.106f,.347f,.268f},
                {.181f,.018f,.26f},{.203f,-.038f,.253f},{.294f,-.04f,.235f}},.023f,Silver);
    }
    void gem(){
        auto p=settle(f,49,{-1.441f,-1.154f,.025f},{.045f,-.062f},.145f,.17f);
        wire(p,{{-.116f,-.16f},{-.116f,.349f},{-.087f,.445f},{0,.48f},{.088f,.445f},
                {.112f,.347f},{.112f,-.34f},{.076f,-.448f},{0,-.47f},{-.079f,-.419f},
                {-.079f,-.32f,.017f},{-.079f,.268f,.017f},{-.047f,.336f,.017f},{.006f,.342f,.017f},{.043f,.292f,.017f},{.043f,-.242f,.017f}},.021f,Silver);
    }
    void ruler(){
        auto p=settle(f,85,{1.713f,-1.384f,.0f},{.232f,-.111f},.103f,.139f);
        box(p,{0,0,.048f},{3.541f,.60f,.086f},.068f,Silver);
        for(int j=0;j<2;j++){
            float side=j?-1:1;
            int count=j?46:56;
            for(int i=0;i<=count;i++){
                float l=i%10==0?.161f:i%5==0?.114f:.063f;
                float x=-1.608f+3.019f*i/count;
                box(p,{x,(.289f-l*.5f)*side,.093f},{i%10==0?.018f:.011f,l,.006f},.001f,Graphite);
            }
        }
        lathe(p,{1.573f,0,.089f},{{.003f,0},{.104f,0},{.091f,.012f},{.003f,.01f}},Graphite);
        lathe(p,{1.573f,0,.101f},{{.003f,0},{.067f,0},{.062f,.009f},{.003f,.009f}},Core);
    }
    Placement pairPose(){
        float u=ramp(37,91,f);
        float h=ramp(28,45,f)-ramp(86,99,f);
        return {{2.429f-.201f*h,.388f-.099f*h,0},pi*(1-u),.465f*h,.094f*h};
    }
    void square(){
        auto p=pairPose();
        const V a(-1.009f,-1.287f),b(1.009f,-1.287f),c(1.009f,1.287f);
        V mid(.394f,-.672f);
        V corners[]={a,b,c,a};
        for(int i=0;i<3;i++){
            V v=corners[i],u=corners[i+1];
            Profile ring={{.516f,.033f},{.516f,.075f},{.542f,.096f},{.968f,.096f},{1,.076f},{1,.022f},{.973f,.005f},{.521f,.005f}};
            s.patch(6,22,Teal,[&](float u0,float v0){
                V scale=ring(v0);
                return p.at(mix(mid,mix(u,v,u0),scale.x)+V(0,0,scale.y));
            },false);
        }
        for(int i=0;i<36;i++){
            float l=i%5==0?.145f:.069f;
            box(p,{.981f-l*.5f,-1.199f+i*.058f,.101f},{l,.012f,.004f},.002f,Paper);
        }
    }
    void tape(){
        auto p=pairPose();
        p.p+=rz(rx(V(-.455f,.748f,0),p.tilt),p.a);
        p.a+=pi*(1-ramp(102,125,f));
        lathe(p,{0,0,0},{{.312f,.007f},{.302f,.274f},{.309f,.304f},{.36f,.304f},{.357f,.009f}},Paper,112);
        lathe(p,{0,0,0},{{.339f,.008f},{.339f,.299f},{.361f,.311f},{.539f,.311f},{.564f,.294f},{.564f,.028f},{.543f,.005f}},Vermilion,128);
        box(p,{-.411f,-.365f,.141f},{.271f,.052f,.274f},.014f,Vermilion);
        for(int i=0;i<8;i++){
            float d=.374f+i*.023f;
            lathe(p,{0,0,0},{{d,.3112f},{d+.0022f,.3112f}},Clay,108);
        }
    }
    void scissors(){
        auto p=settle(f,95,{.608f,.435f,.0f},{-.018f,.012f},.013f,.108f);
        float opening=.167f*(1-ramp(105,128,f))+.071f*gauss((f-133)/3.6f);
        for(int j=0;j<2;j++){
            Placement q=p;float side=j==0?1:-1;float angle=side*opening;
            q.a-=angle;
            float depth=.043f+.056f*j;
            // Each eye, shank and blade is one side of the same pivot.
            s.patch(18,78,Vermilion,[&](float u,float v){
                float a=turn*v;
                return q.at(V((.303f+(.232f+.064f*cosf(turn*u))*cosf(a))*side,
                              .789f+(.409f+.064f*cosf(turn*u))*sinf(a),.099f+.068f*sinf(turn*u)));
            });
            wire(q,{{0,0,depth},{.061f*side,.221f,depth},{.159f*side,.403f,.099f},{.257f*side,.416f,.099f}},.069f,Vermilion);
            s.patch(14,28,j?Blade:Steel,[&](float u,float v){
                float r=.11f*(1-v)+.009f;
                return q.at(V(side*(r*.79f*cosf(turn*u)-r*.746f),.09f-1.442f*v,depth+(.027f-.011f*v)*sinf(turn*u)));
            });
        }
        lathe(p,{0,0,.157f},{{.002f,-.027f},{.102f,-.027f},{.098f,.009f},{.071f,.026f},{.003f,.03f}},Brass);
        box(p,{0,0,.19f},{.104f,.018f,.008f},.003f,Graphite);
    }
    void build(){pad();clip(0);clip(1);gem();for(int i=0;i<3;i++)pencil(i);scissors();ruler();square();tape();}
};
struct Light {
    const Stage &key;
    V table{.822f,.872f,.887f};
    float shadow(V p,bool floor=false)const{
        Vertex q=key.project(p,V());
        if(q.x<7||q.y<7||q.x>=key.w-8||q.y>=key.h-8)return 0;
        int radius=floor?4:2;
        float sum=0,wt=0;
        for(int i=-radius;i<=radius;i+=2)for(int j=-radius;j<=radius;j+=2){
            float k=key.buf[(int(roundf(q.y))+j)*key.w+int(roundf(q.x))+i].inv;
            float d=k>0?max(0.f,(k-q.inv)/(k*q.inv)):0.f;
            float w=1.f/(.6f+.36f*(i*i+j*j));
            sum+=w*(floor?.29f+.21f*expf(-4*d):.276f)*ramp(.006f,.031f,d);
            wt+=w;
        }
        return sum/wt;
    }
    V bg(V e,V r)const{
        V p=e-r*(e.z/r.z);
        float d=shadow(p,true);
        return table*(.956f+.037f*(p.y-p.x)/4)-V(.876f,.828f,.758f)*d;
    }
    V shade(int m,V p,V n,V e)const{
        V r=n*(2*dot(n,e))-e;
        float d=shadow(p);
        float a=clamp1(.158f+.816f*dot(n,unit(key.cam.eye-p)));
        float metal=clamp1(.43f+.326f*r.z-.22f*r.x+.178f*r.y-.234f*gauss((r.x-.13f)/.127f));
        V palette[]={table,V(.035f,.176f,.37f),V(1,.706f,.081f),V(.954f,.234f,.15f),V(1,.58f,.5f),V(.111f,.153f,.218f),
          V(.582f,.621f,.672f),V(1,.742f,.271f),V(.954f,.73f,.471f),V(1,.955f,.85f),V(.036f,.428f,.463f),V(.7f),V(.882f,.905f,.921f),V(.983f,.475f,.149f),V(.781f,.838f,.879f),table};
        V c=palette[m];
        float shine=gauss((r.x+.436f)/.182f)*gauss((r.y-.214f)/.788f);
        if(m==Steel||m==Silver||m==Blade||m==Brass||m==Rule){
            c=c*(.383f+.771f*metal)+V(.167f)*gauss((r.y-.41f)/.12f)+V(.372f)*shine;
            return c*(1-.93f*d);
        }
        if(m==Elastic)c=c*(.913f+.058f*cosf(279*p.y));
        if(m==Core)return table*.862f;
        if(m==Indigo)c=c*(.971f+.033f*cosf(119*p.x)*sinf(116*p.y));
        if(m==Marigold)c=c*(.87f+.13f*n.z);
        float grazing=fres(clamp1(dot(n,e)));
        float glint=(m==Vermilion?.251f:.071f)*shine+.086f*grazing;
        return c*(.576f+.535f*a-d)+V(glint+.039f);
    }
};
void print(int w,int h,float f){
    V origin(0,0,.052f);
    float width=8.815f-.674f*ramp(-4,148,f);
    Camera lens(V(.24f-.481f*f/143,.06f,22),origin,width);
    Camera light(V(-8.f,11.72f,21),origin,9.61f);
    Stage s(3*w,3*h,lens),key(2048,1472,light);
    Desk{s,f}.build();Desk{key,f}.build();
    Light view{key};
    s.develop(3,[&](int m,V p,V n,V e){return view.shade(m,p,n,e);},[&](V e,V d){return view.bg(e,d);});
}
int main(int argc,char **argv){
    if(argc!=6)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
    for(int i=0;i<n;i++)print(w,h,float(first+i));
}
