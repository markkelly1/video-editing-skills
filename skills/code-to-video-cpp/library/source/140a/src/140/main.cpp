#include "studio.hpp"
// Two inks in continuous tone. The colour decision is deferred until after lighting.
enum Mat {Bough=1,Flank,Coil,Spike,Cheek,Jaw,Eye,Rim,Pupil,Catch,Nostril,Arm,Foot,Claw,Crease,Inside,Tongue,Body,Wing,Leg};
V duotone(float L){
    return mix(V(.088f,.033f,.324f),V(.991f,.977f,.272f),clamp1(L));
}
struct Pose {
    float f,tilt,reach,open,swallow,fix,blink,breath;
    V pivot,fly,tip,goal;
    V curve(float t)const{
        float x=.243f+(.187f+(goal.x-.43f)*reach)*t;
        float dip=.151f+.026f*(1-reach);
        float y=-dip*x-.012f;
        y+=sq(max(0.f,x-1.327f)/(goal.x-1.327f))*(goal.y+dip*goal.x+.012f);
        return skull({x,y});
    }
    Pose(float f):f(f){
        breath=.04f*sinf(f*.087f);
        fix=ramp(14,49,f)-ramp(99,123,f);
        swallow=gauss((f-108)/5.3f);
        reach=ramp(61,72,f)-ramp(77,92,f);
        open=ramp(43,62,f)-ramp(90,103,f);
        tilt=.086f*sinf(f*.091f)*(1-fix)-.125f*fix+.161f*swallow+.128f*ramp(115,142,f);
        pivot=V(.232f+.138f*fix+.108f*gauss((f-72)/9),.181f+breath-.096f*fix+.047f*swallow);
        blink=1-.86f*gauss((f-111)/2.f);
        float k=1-ramp(53,69,f);
        fly=V(3.196f+k*(.364f*cosf(f*.138f)-.15f*sinf(f*.311f)),
              .54f+k*(.30f+.52f*sinf(f*.161f)+.122f*cosf(f*.367f)),.016f);
        goal=rz(fly-V(.091f,.066f)-pivot,-tilt);
        tip=curve(1);
        if(f>=72)fly=tip+V(.091f,.066f);
    }
    V skull(V p)const{return pivot+rz(p,tilt);}
    V lower(V p)const{return pivot+rz(p,tilt-.344f*open);}
};
struct Lizard {
    Stage& s;Pose q;
    V stick(float x)const{return {x,-1.262f-.079f*x+.039f*sinf(2.4f*x),.078f*sinf(.91f*x)};}
    float girth(float x)const{return .187f-.021f*x;}
    template<class Path,class Radius> void tube(Path path,Radius rad,int mat,int m=24,int n=48){
        s.patch(m,n,mat,[&](float u,float v){
            V t=unit(path(min(v+.001f,1.f))-path(max(v-.001f,0.f)));
            V a=unit(cross(V(0,0,1),t)),b=cross(t,a);
            return path(v)+rad(v)*(a*cosf(turn*u)+b*sinf(turn*u));
        });
    }
    void link(V a,V b,float r,float d,int mat){
        tube([&](float t){return mix(a,b,t);},[&](float t){return r+(d-r)*t;},mat,14,4);
    }
    void branch(){
        tube([&](float t){return stick(-5+10*t);},[&](float t){return girth(-5+10*t);},Bough,40,156);
        tube([&](float t){return bez(stick(2.29f),V(2.65f,-1.367f,-.12f),V(2.97f,-.853f,-.171f),V(3.457f,-.915f,-.193f),t);},
             [&](float t){return .102f-.101f*t;},Bough,32,28);
    }
    void tail(){
        float recoil=.113f*sinf(.058f*q.f)-.193f*gauss((q.f-86)/13);
        auto curl=[&](float t){
            float a=-.167f-11.539f*t+recoil*sq(t)*3;
            float r=1.042f-.921f*t;
            return V(-2.991f+r*cosf(a)-.105f*recoil*t,.234f+r*sinf(a)+t*recoil,.036f-.274f*t+.067f*sinf(t*5+q.f*.055f)*t);
        };
        auto path=[&](float t){
            if(t>.108f)return curl(t);
            return bez(V(-1.698f,.03f,0),V(-1.963f,-.084f,.032f),curl(.108f)-.32f*unit(curl(.11f)-curl(.106f)),curl(.108f),t/.108f);
        };
        tube(path,[&](float t){return .253f-.173f*t-.048f*ramp(.943f,1,t);},Coil,44,275);
        s.ball(path(1),.032f,Coil,16,10);
    }
    void ribs(){
        Profile back{{-2.132f,-.254f,.109f},{-1.917f,-.019f,.241f},{-1.694f,.107f,.517f},
                     {-1.229f,.205f,.813f},{-.723f,.287f,.993f},{-.316f,.316f,1.01f},
                     {.071f,.374f,.945f},{.418f,.326f,.721f},{.624f,.215f,.41f},{.644f,.171f,.021f}};
        auto at=[&](float v,float a){
            V r=back(v);
            float b=sinf(a),d=cosf(a);
            V p=V(r.x,r.y+r.z*d,.647f*r.z*b);
            float lean=smooth(v);
            p.x+=lean*(q.pivot.x-.232f);
            p.y+=lean*(q.pivot.y-.181f)+q.breath*.311f*d;
            return p;
        };
        s.patch(128,96,Flank,[&](float u,float v){return at(v,turn*u);});
        for(int i=0;i<26;i++){
            float v=.14f+.0237f*i,h=.056f+.061f*v+.017f*sinf(i*2.73f);
            V p=at(v,0);
            V d=unit(at(v+.006f,0)-at(v-.006f,0));
            V e={-d.y,d.x,0};
            link(p-e*.045f,p+e*h-d*(h*.439f),.048f,.007f,Spike);
        }
    }
    void legs(float side,bool front){
        V a,b,c;
        float end=(front?.603f:-1.853f)+(side<0?.472f:0);
        float step=front?q.fix:0;
        if(front){
            a=V(.078f+.12f*step,.174f+q.breath-.04f*step,side*.41f);
            b=V(-.247f+.128f*step+(side<0?.393f:0),-.554f,side*.693f);
        }else{
            a=V(-1.773f,.074f+q.breath*.35f,side*.288f);
            b=V(-1.207f+(side<0?.217f:0),-.371f+q.breath*.216f,side*.506f);
        }
        float g=girth(end);
        c=stick(end)+V(0,g+.054f,side*.052f);
        Profile leg{a+(a-b)*.071f,a,mix(a,b,.463f),mix(a,b,.862f),b,mix(b,c,.141f),mix(b,c,.573f),c};
        Profile muscle{{.106f,0},{.236f,0},{.214f,0},{.152f,0},{.148f,0},{.153f,0},{.138f,0},{.073f,0}};
        tube(leg,[&](float t){return muscle(t).x*(front?.925f:1.07f);},Arm,42,62);
        s.ball(c,{.124f,.074f,.104f},Foot,32,18);
        for(int j=0;j<5;j++){
            float offset=(j<3?j-1:j-3.5f)*.079f;
            float direction=(j<3?1:-1)*side;
            auto toe=[&](float t){
                float r=direction*t*(1.684f+.176f*cosf(j*1.28f));
                float x=end+offset*(.67f+.698f*t)+.122f*t*direction*side;
                return stick(x)+V(0,(g+.04f)*cosf(r),(g+.036f)*sinf(r));
            };
            tube(toe,[](float t){return .049f-.025f*t;},Foot,16,18);
            V p=toe(1),r=unit(p-toe(.941f));
            link(p-r*.011f,p+r*.079f-V(0,0,.047f*direction),.028f,.002f,Claw);
        }
    }
    void eye(float side){
        V c=q.skull({.668f,.558f,side*.422f});
        float left=ramp(3,8,q.f)-ramp(17,21,q.f),peek=ramp(118,126,q.f);
        float h=.57f+.11f*q.fix-.93f*left-.839f*peek;
        float v=.33f*(q.fly.y-c.y)*(1-ramp(68,79,q.f))+.12f*left+.283f*peek;
        if(side<0)h=-.44f+.431f*sinf(.032f*q.f);
        V d=unit(V(h,v,side*.934f)),b=unit(cross(V(0,1),d)),up=cross(d,b);
        auto iris=[&](Profile shape,int mat){
            s.patch(92,shape.x.size()*7,mat,[&](float u,float v){
                V t=shape(v);
                float lid=mat==Eye?1-(1-q.blink)*ramp(.562f,1,v):q.blink;
                return c+t.y*d+t.x*(b*cosf(turn*u)+up*(sinf(turn*u)*lid));
            });
        };
        iris({{.148f,-.092f},{.314f,-.038f},{.364f,.049f},{.351f,.107f},
              {.305f,.197f},{.253f,.245f},{.202f,.281f},{.161f,.304f},{.139f,.313f},{.105f,.309f}},Eye);
        iris({{.156f,.299f},{.132f,.317f},{.125f,.322f},{.114f,.32f},{.106f,.307f}},Rim);
        iris({{.111f,.305f},{.105f,.318f},{.089f,.335f},{.067f,.347f},{.001f,.356f}},Pupil);
        s.ball(c+d*.348f+up*.044f*q.blink-b*.027f,.024f*q.blink,Catch,18,10);
        s.ball(c+d*.345f+up*.033f*q.blink-b*.066f,.009f*q.blink,Catch,12,8);
    }
    void head(){
        // Each section stores longitudinal station, dorsum and half-width.
        Profile crown{{-.318f,.735f,.139f},{-.222f,1.359f,.169f},{-.071f,1.559f,.185f},
                      {.116f,1.389f,.284f},{.388f,1.089f,.478f},{.628f,.921f,.499f},
                      {.863f,.798f,.472f},{1.079f,.588f,.372f},{1.26f,.417f,.277f},
                      {1.401f,.272f,.179f},{1.477f,.133f,.092f},{1.453f,.047f,.013f}};
        auto lip=[](float x){return .035f-.081f*gauss((x-.228f)/.373f)+.033f*sinf(2.178f*x);};
        auto point=[&](float a,float t){
            V r=crown(t);
            float e=cosf(a),d=sinf(a);
            float y=lip(r.x)+(r.y-lip(r.x))*powf(clamp1(.5f+.5f*e),1.796f);
            return q.skull({r.x,y,r.z*d*(1-.102f*e)});
        };
        s.patch(134,137,Cheek,[&](float u,float v){return point(turn*u,v);});
        Profile jaw{{-.14f,-.244f,.268f},{.189f,-.386f,.377f},{.494f,-.496f-.119f*q.swallow,.441f},
                    {.832f,-.344f,.409f},{1.137f,-.172f,.303f},{1.346f,-.066f,.205f},
                    {1.45f,-.007f,.071f},{1.461f,.036f,.014f}};
        s.patch(109,77,Jaw,[&](float u,float v){
            V a=jaw(v);
            float b=cosf(turn*u),top=lip(a.x)+.027f;
            float y=top+(a.y-top)*sq(.5f-.5f*b);
            return q.lower({a.x,y,a.z*sinf(turn*u)});
        });
        s.patch(85,44,Inside,[&](float u,float v){
            V a=jaw(v);
            float b=cosf(turn*u),top=lip(a.x)+.023f;
            return q.lower({a.x,top+.008f*b,a.z*.663f*sinf(turn*u)});
        });
        for(float side:{-1.f,1.f}){
            auto ridge=[&](float t){return point(side*(.373f+.186f*sinf(t*pi)),.174f+.542f*t);};
            tube(ridge,[](float t){return .019f+.028f*sinf(t*pi);},Spike,18,64);
            auto lipline=[&](float t){return point(side*2.181f,.364f+.631f*t);};
            tube(lipline,[](float t){return .014f+.014f*sinf(t*pi);},Rim,16,64);
            V nostril=point(1.279f*side,.747f);
            s.ball(nostril,{.077f,.048f,.033f},Rim,20,12);
            s.ball(nostril+V(.016f,.005f,.021f*side),{.051f,.029f,.023f},Nostril,22,12);
            eye(side);
        }
    }
    void meal(){
        float f=q.f;
        if(q.open>.01f){
            auto tongue=[&](float t){return q.curve(t);};
            tube(tongue,[&](float t){return .064f+.031f*sq(1-t)+.073f*q.reach*gauss((t-.935f)/.052f);},Tongue,34,85);
            s.ball(q.tip-.028f*unit(q.tip-tongue(.944f)),V(.121f,.115f,.103f)*(.517f+.483f*q.reach),Tongue,42,20);
        }
        if(f<92){
            float bend=.216f*sinf(f*.23f)+.53f*ramp(70,82,f)-.81f*ramp(81,86,f);
            float fold=1-.884f*ramp(83,91,f);
            auto at=[&](V p){return q.fly+rz(p*fold,bend);};
            s.ball(at({.081f,0,0}),V(.119f,.081f,.077f)*fold,Body,24,16);
            s.ball(at({-.039f,.012f,.013f}),.083f*fold,Body,24,16);
            s.ball(at({-.129f,.019f,0}),.065f*fold,Pupil,24,16);
            s.ball(at({-.144f,.032f,.044f}),.033f*fold,Crease,16,10);
            for(float side:{-1.f,1.f}){
                float a=(.869f+.509f*sinf(f*1.49f)+.283f*side)*(1-.81f*ramp(69,74,f));
                s.patch(27,22,Wing,[&](float u,float v){
                    float b=(v-.5f)*(pi-.001f);
                    V p=V(.156f*(1+sinf(b)),.061f*cosf(b)*cosf(u*turn),.024f*cosf(b)*sinf(u*turn));
                    return at(V(-.042f,.058f,.049f*side)+rz(ry(p,-side*.494f),a));
                });
                for(int i=0;i<3;i++){
                    V p=at({.061f*(i-1),-.024f,.032f*side});
                    V knee=at({.126f*(i-1)-.033f,-.084f,.075f*side});
                    V toe=at({.16f*(i-1)-.021f,-.146f,.117f*side});
                    link(p,knee,.012f,.009f,Leg);link(knee,toe,.009f,.004f,Leg);
                }
            }
        }
    }
    void build(){
        branch();tail();ribs();head();
        for(float side:{-1.f,1.f}){legs(side,false);legs(side,true);}
        meal();
    }
};
float pebble(V uv,int rows,int cols){
    float a=uv.x*rows,b=uv.y*cols*1.1547f;
    a+=.208f*sinf(b*1.35f+a*.418f)+.173f*cosf(b*.477f-a*1.27f);
    b+=.178f*cosf(a*1.61f+b*.987f)+.211f*sinf(b*.81f-a*.619f);
    float v=floorf(b),y=(b-v)*.866025f;
    float x=a-.5f*(int(v)&1);
    float e=fabsf(x-roundf(x));
    float t=sqrtf(min(e*e+y*y,sq(e-.5f)+sq(y-.866025f)));
    float dx=e;
    if(sq(e-.5f)+sq(y-.866025f)<e*e+y*y){dx-=.5f;y-=.866025f;}
    float normal=.414f*(dx*copysignf(1,x-roundf(x))-y);
    return (.546f+normal)*ramp(.566f,.366f,t)-.272f;
}
float occultation(Stage& lamp,V p,V n){
    Vertex light=lamp.project(p+n*.011f,{});
    float d=1/light.inv;
    float shadow=0;
    for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
        int x=int(light.x+.5f)+i,y=int(light.y+.5f)+j;
        if(x<0||x>=lamp.w||y<0||y>=lamp.h)continue;
        float gap=d-1.f/max(1e-8f,lamp.buf[y*lamp.w+x].inv);
        shadow+=ramp(.012f,.067f,gap);
    }
    return shadow/9;
}
void portrait(int w,int h,float f){
    Pose q(f);
    V aim(-.238f+.183f*q.fix,.014f+.039f*q.fix,0);
    V view=ry(V(0,1.09f,15),-.108f+.181f*ramp(-12,168,f));
    V key(-5.481f,7.113f,7.405f);
    int aa=3;
    Stage lens(w*aa,h*aa,Camera(aim+view,aim,9.017f-.104f*q.fix));
    Stage lamp(1390,982,Camera(key,{-.8f,0,0},10.991f));
    Lizard{lens,q}.build();Lizard{lamp,q}.build();
    lens.develop(aa,[&](int m,V p,V n,V e,V uv){
        V keyDir=unit(key-p);
        float k=clamp1(dot(n,keyDir)),edge=1-clamp1(dot(n,e));
        float rim=clamp1(dot(n,unit({1,.55f,-1})));
        float shadow=k>0?occultation(lamp,p,n):0;
        float strong=powf(clamp1(dot(n,unit(e+keyDir))),44)*(1-shadow);
        float light=.062f+.063f*n.y+.716f*k*(1-.81f*shadow)+.28f*rim*rim+.219f*strong;
        float base=.90f,detail=0;
        switch(m){
            case Bough:{
                float a=turn*uv.x,b=uv.y;
                base=.359f;
                detail=.081f*cosf(37*a+5.12f*sinf(67*b+3*a)+1.883f*sinf(193*b+9*a))
                     +.072f*sinf(83*a+946*b+1.63f*cosf(1397*b+11*a));break;
            }
            case Flank:{
                float t=uv.y+.028f*sinf(uv.x*26+.709f)+.059f*uv.x;
                float bands=ramp(-.097f,.224f,cosf(35*t)+.18f*sinf(28*uv.y+33*uv.x));
                base=.544f+.396f*bands;
                detail=.335f*pebble(uv,116,74)+.131f*gauss((uv.x-.237f+.018f*sinf(29*uv.y))/.018f);break;
            }
            case Coil:base=.651f+.329f*ramp(-.18f,.086f,sinf(66*uv.y+cosf(uv.x*12.566f)));detail=.339f*pebble(uv,38,156);break;
            case Eye:base=.832f+.072f*cosf(uv.x*turn*19+1.481f*cosf(uv.y*12.67f));detail=.348f*pebble(uv,57,17);break;
            case Jaw:base=.843f;detail=.37f*pebble(uv,47,36);break;
            case Cheek:base=.912f;detail=.358f*pebble(uv,72,55);break;
            case Arm:base=.788f;detail=.313f*pebble(uv,33,48);break;
            case Foot:base=.866f;detail=.134f*pebble(uv,13,12);break;
            case Spike:base=.577f;break;
            case Tongue:base=.601f;detail=.379f*strong;break;
            case Rim:base=1.09f;detail=.196f;break;
            case Claw:base=.377f;break;
            case Catch:return duotone(1);
            case Crease:return duotone(.552f+.144f*k);
            case Wing:return duotone(.387f+.231f*k+.074f*edge);
            case Body:return duotone(.092f+.179f*k+.243f*strong);
            case Leg:case Pupil:case Inside:case Nostril:return duotone(.008f);
        }
        float L=light*base+detail*(.491f+.681f*k)*(1-.741f*shadow);
        return duotone(1.156f*L-.072f+.081f*sq(edge));
    },[&](V origin,V d){
        V p=origin+d*(-origin.z/d.z);
        return duotone(.992f-.029f*sq(.224f*p.x)-.043f*sq(.377f*p.y));
    });
}
int main(int argc,char**argv){
    if(argc!=6)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),start=atoi(argv[4]),count=atoi(argv[5]);
    for(int i=0;i<count;i++)portrait(w,h,start+i);
}
