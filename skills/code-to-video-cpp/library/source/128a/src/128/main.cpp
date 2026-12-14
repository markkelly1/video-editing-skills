#include "studio.hpp"
constexpr float wheelR=.34f;
const V rear(-.511f,wheelR),front(.532f,wheelR),chainring(-.102f,.277f);
const V seat(-.24f,.904f),headTube(.342f,.852f),stem(.426f,.916f);
V lever(float side){return {.523f,.914f,.176f*side};}
float rampIntegral(float f,float begin,float end){
    float t=clamp1((f-begin)/(end-begin));
    return (end-begin)*t*t*t*(1.f-.5f*t)+max(0.f,f-end);
}
struct Phase {
    float f,work,cheer,crank,spin,road;
    V hips,chest,head;
    Phase(float f):f(f){
        work=ramp(4,54,f)-ramp(72,99,f);
        cheer=ramp(84,120,f);
        // A fixed gear through the line. Freewheel during the celebration.
        float n=(.82f*f+.468f*rampIntegral(f,7,68)-.51f*rampIntegral(f,83,140))/24;
        spin=-turn*2.19f*n;
        road=-spin*wheelR;
        crank=.67f+spin/2.19f+turn*.75f*rampIntegral(f,86,115)/24;
        float pulse=sinf(crank);
        hips=V(-.241f+.069f*work,.999f+.061f*work+.005f*sinf(2*crank),.017f*work*pulse);
        float a=.545f-.173f*work+.241f*cheer+.023f*pulse;
        chest=hips+V(.556f*cosf(a),.556f*sinf(a),-.031f*work*pulse);
        head=chest+V(.181f-.081f*cheer,.155f-.023f*work+.039f*cheer,.012f);
    }
};
V joint(V a,V b,V bend,float u,float v){
    V dir=unit(b-a);
    float d=len(b-a),k=(u*u-v*v+d*d)/(2*d);
    V perp=unit(bend-dir*dot(dir,bend));
    return a+dir*k+perp*sqrtf(max(0.f,u*u-k*k));
}
struct Shape {
    Stage &s;
    void form(V pos,V dim,float angle,int code=1){
        s.patch(36,20,code,[&](float u,float v){
            float a=(v-.5f)*(pi-.0001f);
            return pos+rz((ring(turn*u)*cosf(a)+V(0,sinf(a),0))*dim,angle);
        });
    }
    void rod(V a,V b,float ra,float rb=0){
        V ax=unit(b-a),e=unit(cross(ax,fabsf(ax.z)<.93f?V(0,0,1):V(1,0,0))),g=cross(ax,e);
        if(rb==0)rb=ra;
        s.patch(14,1,1,[&](float u,float v){return mix(a,b,v)+(e*cosf(turn*u)+g*sinf(turn*u))*(ra+v*(rb-ra));});
    }
    void muscle(V a,V b,Profile shape){
        V ax=unit(b-a),e=unit(cross(ax,fabsf(ax.z)<.91f?V(0,0,1):V(1,0,0))),g=cross(ax,e);
        s.patch(32,shape.x.size()*5,1,[&](float u,float v){
            V h=shape(v);return mix(a,b,h.x)+e*(h.y*cosf(turn*u))+g*(h.z*sinf(turn*u));
        });
    }
    void tube(Profile profile,float radius,float side){
        s.patch(20,profile.x.size()*6,1,[&](float u,float v){
            V h=profile(v),d=profile(v+.001f)-profile(v-.001f);
            V normal=unit(V(-d.y,d.x,0));
            return V(h.x,h.y,side)+radius*(normal*cosf(turn*u)+V(0,0,sinf(turn*u)));
        });
    }
    void hoop(V c,float R,float radius){
        s.patch(14,168,1,[&](float u,float v){
            float a=turn*u;
            return c+rz(V(R+radius*cosf(a),0,radius*sinf(a)),turn*v);
        });
    }
};
struct Cycle:Shape {
    Phase q;
    void wheel(V c,float phase){
        hoop(c,wheelR-.019f,.019f);hoop(c,wheelR-.037f,.008f);
        rod(c-V(0,0,.055f),c+V(0,0,.055f),.027f);s.ball(c,V(.03f,.03f,.066f),1,20,14);
        for(int i=0;i<3;i++){
            float a=phase+turn*i/3;
            s.patch(24,31,1,[&](float u,float v){
                float w=.015f+.027f*sq(1-v)+.013f*sq(sq(v));
                V p(.011f+.294f*v,.048f*sinf(pi*v)+w*cosf(turn*u),.011f*sinf(turn*u));
                return c+rz(p,a);
            });
        }
    }
    void bicycle(){
        wheel(rear,q.spin);wheel(front,q.spin+.241f);
        V crown=V(.399f,.675f),b=V(-.178f,.737f);
        rod(chainring,seat,.024f,.012f);
        rod(crown,headTube,.026f,.019f);
        rod(crown,chainring,.028f,.033f);
        rod(headTube,b,.019f,.014f);
        rod(headTube,V(.317f,.916f),.016f);
        rod(V(.314f,.916f),stem,.014f);
        rod(stem-V(0,0,.176f),stem+V(0,0,.176f),.014f);
        form(seat+V(-.012f,.013f),V(.124f,.018f,.066f),-.057f);
        form(seat+V(-.073f,.012f),V(.07f,.026f,.08f),-.015f);
        for(float side:{-1.f,1.f}){
            V dz(0,0,.041f*side);
            rod(rear+dz,b,.009f,.011f);
            rod(rear+dz,chainring+dz,.012f,.018f);
            rod(front+dz,crown,.012f,.023f);
            float z=.176f*side;
            tube({{.426f,.916f},{.474f,.912f},{.535f,.888f},{.55f,.823f},
                  {.524f,.77f},{.471f,.755f},{.409f,.752f}},.015f,z);
            rod(lever(side)+V(-.023f,-.017f),lever(side)+V(.015f,.026f),.021f,.012f);
            rod(lever(side)+V(.013f,.007f),lever(side)+V(.05f,-.099f),.011f,.005f);
            V axle=chainring+V(0,0,.069f*side);
            V pin=axle+rz(V(.166f*side,0),q.crank);
            rod(axle,pin,.014f,.009f);
            rod(pin,pin+V(0,0,.063f*side),.009f);
        }
        V z(0,0,.049f);
        hoop(chainring+z,.085f,.008f);hoop(rear+z,.0388f,.006f);
        for(int j=0;j<5;j++)rod(chainring+z,chainring+z+rz(V(.086f,0),q.crank+turn*j/5),.009f);
        rod(chainring+z+V(.003f,.088f),rear+z+V(.001f,.044f),.0045f);
        rod(chainring+z+V(-.022f,-.085f),rear+z+V(-.013f,-.043f),.0045f);
    }
};
struct Racer:Shape {
    Phase q;
    void leg(float side){
        V sole=chainring+rz(V(.166f*side,0),q.crank)+V(0,0,.109f*side);
        float foot=-.165f+.115f*cosf(q.crank)*side;
        V ankle=sole+rz(V(-.085f,.079f,0),foot);
        V hip=q.hips+V(0,0,.092f*side);
        V knee=joint(hip,ankle,V(1,0,.125f*side),.442f,.435f);
        muscle(hip,knee,{{-.121f,.053f,.054f},{-.067f,.092f,.088f},{.145f,.097f,.084f},
                        {.366f,.095f,.077f},{.684f,.075f,.066f},{.9f,.049f,.049f},{1,.046f,.046f}});
        s.ball(knee,{.048f,.047f,.046f},1,36,20);
        if(side>0)s.group=3;
        muscle(knee,ankle,{{0,.042f,.045f},{.168f,.045f,.048f},{.32f,.055f,.052f},
             {.466f,.052f,.049f},{.71f,.032f,.032f},{.91f,.026f,.025f},{1,.025f,.027f}});
        form(ankle,{.032f,.036f,.031f},foot);
        auto shoe=[&](V p){return sole+rz(p,foot);};
        form(shoe({-.017f,.044f,0}),V(.134f,.043f,.054f),foot-.124f);
        form(shoe({-.091f,.058f,0}),V(.055f,.049f,.047f),foot);
        form(shoe({-.008f,.021f,0}),V(.13f,.016f,.051f),foot);
    }
    void upper(){
        V pelvis=q.hips;form(pelvis+V(.004f,.006f,0),V(.124f,.117f,.168f),.21f);
        muscle(pelvis,q.chest,{{-.182f,.064f,.097f},{-.103f,.106f,.157f},{.046f,.126f,.155f},
            {.198f,.103f,.123f},{.399f,.106f,.129f},{.677f,.127f,.154f},{.88f,.116f,.176f},
            {.981f,.099f,.186f},{1.07f,.066f,.126f},{1.11f,.048f,.081f}});
        V neck=q.head+V(-.043f,-.047f);
        rod(q.chest,neck,.078f,.055f);
        float a=-.068f-.069f*q.work+.15f*q.cheer;
        auto skull=[&](V x){return q.head+rz(x,a);};
        Profile face={{.051f,-.116f,.001f},{.054f,-.11f,.035f},{.05f,-.099f,.048f},
                       {.036f,-.071f,.064f},{.013f,-.036f,.082f},{.007f,.012f,.094f},
                       {.002f,.038f,.098f},{-.011f,.079f,.071f},{-.016f,.112f,.001f}};
        s.patch(48,72,1,[&](float u,float v){
            V h=face(v);return skull(V(h.x,h.y)+ring(turn*u)*V(1,.97f,.91f)*h.z);
        });
        form(skull({.101f,-.023f}),V(.023f,.014f,.018f),a-.85f);
        form(skull({.096f,-.064f}),V(.011f,.012f,.028f),a-.35f);
        form(skull({.09f,.003f}),V(.024f,.023f,.085f),a+.25f);
        Profile helmet={{-.186f,.008f,.002f},{-.172f,.009f,.031f},{-.137f,.026f,.07f},
                 {-.106f,.047f,.098f},{-.041f,.071f,.11f},{.041f,.078f,.107f},{.106f,.062f,.076f},
                 {.13f,.045f,.037f},{.132f,.035f,.001f}};
        s.patch(56,88,1,[&](float u,float v){
           V h=helmet(v);
           return skull(V(h.x,h.y+h.z*.646f*cosf(turn*u),h.z*sinf(turn*u)));
        });
        for(float k:{-1.f,1.f}){
            rod(skull({-.114f,.043f,k*.081f}),skull({.056f,-.095f,k*.059f}),.005f);
            rod(skull({.061f,.045f,k*.083f}),skull({.056f,-.095f,k*.062f}),.004f);
        }
    }
    void fist(V wrist,V hand,float side,float lift){
        V dir=unit(hand-wrist),across=unit(cross(dir,V(0,0,1))),width=unit(cross(across,dir));
        auto point=[&](float a,float b,float c){return hand+dir*a+across*b+width*c;};
        muscle(wrist,hand,{{-.17f,.026f,.03f},{.15f,.03f,.035f},{.76f,.035f,.046f},{1.29f,.028f,.041f}});
        s.ball(point(.009f,-.009f,0),V(.038f,.038f,.043f),1,24,16);
        for(int i=0;i<4;i++){
            float h=(i-1.5f)*.022f;
            V a=point(.005f,-.009f,h),b=point(.035f-.003f*abs(i-1),-.011f,h);
            V c=point(.029f,-.039f,h),d=point(.003f,-.039f,h);
            rod(a,b,.014f);rod(b,c,.013f);rod(c,d,.012f);
            s.ball(b,.013f,1,12,8);s.ball(c,.012f,1,12,8);
        }
        V a=point(-.026f,.008f,-side*.026f),b=point(-.012f,-.014f,-side*.041f),c=point(.012f,-.028f,-side*.019f);
        rod(a,b,.019f);rod(b,c,.014f);s.ball(c,.013f,1,16,8);
    }
    void arm(float side){
        V shoulder=q.chest+V(-.01f,0,side*.151f);
        float lift=side>0?ramp(89,116,q.f):0;
        float swing=4*lift*(1-lift);
        V carry=lever(side)+V(-.054f,.037f,.001f*side);
        V raise=shoulder+V(-.233f,.427f+.048f*gauss((q.f-118)/6)-.069f*gauss((q.f-129)/5),.067f);
        V begin=carry-shoulder,end=raise-shoulder;
        float angle=(1-lift)*atan2f(begin.y,begin.x)+lift*atan2f(end.y,end.x);
        float radius=(1-lift)*len(V(begin.x,begin.y))+lift*len(V(end.x,end.y));
        V delta=V(radius*cosf(angle),radius*sinf(angle),begin.z*(1-lift)+end.z*lift+.157f*swing);
        V wrist=shoulder+delta;
        float roll=.197f*side+2.81f*ramp(.31f,.991f,lift);
        V bend=V(sinf(angle),-cosf(angle))*cosf(roll)+V(0,0,sinf(roll));
        V elbow=joint(shoulder,wrist,bend,.309f,.288f);
        muscle(shoulder,elbow,{{-.138f,.045f,.046f},{.013f,.073f,.069f},{.25f,.061f,.058f},
              {.513f,.054f,.054f},{.73f,.045f,.041f},{1,.035f,.033f}});
        s.ball(elbow,V(.039f,.037f,.036f),1,24,16);
        muscle(elbow,wrist,{{0,.034f,.033f},{.23f,.043f,.044f},{.48f,.039f,.037f},
               {.86f,.026f,.029f},{1,.025f,.028f}});
        V dir=mix(V(.054f,-.029f,0),unit(wrist-elbow)*.064f,ramp(0,.39f,lift));
        fist(wrist,wrist+unit(dir)*.061f,side,lift);
    }
    void build(){
        upper();
        for(float side:{-1.f,1.f}){
            s.group=0;
            leg(side);
            s.group=side>0?2:0;
            arm(side);s.group=0;
        }
    }
};
void print(int w,int h,float f){
    Phase q(f);
    float yaw=-.415f+.748f*ramp(-22,164,f);
    float height=.842f-.055f*q.work+.137f*q.cheer+.039f*gauss((f-105)/9);
    V target(.064f,height,0);
    float width=3.634f-.201f*q.work+.619f*q.cheer;
    Camera camera(target+ry(V(0,.32f,8),yaw),target,width);
    int ss=3;
    Stage s(ss*w,ss*h,camera);
    Cycle{{s},q}.bicycle();Racer{{s},q}.build();
    // Sample the moving diagonal at each camera ray. The materials are
    // the two opposing exposures of the same 3D set.
    vector<unsigned char> frame(size_t(w)*h*3);
    // Cut a hairline of the opposite value only where a near limb actually
    // overlaps a more distant solid. Limit the arm line to the release.
    const int gap=roundf(.00275f*s.w);
    const int distance=roundf(.00322f*s.w*(ramp(90,97,f)-ramp(111,117,f)));
    const int border=max(gap,distance);
    auto offsets=[&](float radius){
        array<int,16> steps;
        for(int k=0;k<16;k++) steps[k]=roundf(radius*cosf(turn*k/16))+s.w*int(roundf(radius*sinf(turn*k/16)));
        return steps;
    };
    auto leg=offsets(gap),arm=offsets(distance);
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        int white=0;
        for(int j=0;j<ss;j++)for(int i=0;i<ss;i++){
            int u=x*ss+i,v=y*ss+j;
            V d=s.ray(u,v);
            V p=camera.eye-d*(camera.eye.z/d.z);
            bool field=p.x-.509f*(p.y-.85f)<(71.f-f)*.048f;
            bool strip=p.y<.0017f;
            const Sample &point=s.buf[v*s.w+u];bool rider=point.mat;
            if(point.mat==1&&u>=border&&v>=border&&u+border<s.w&&v+border<s.h){
                for(int k=0;k<16;k++){
                    const Sample& lower=s.buf[v*s.w+u+leg[k]];
                    if(lower.mat==3&&lower.inv>point.inv+.0009f){rider=false;break;}
                    if(distance){
                        const Sample& raised=s.buf[v*s.w+u+arm[k]];
                        if(raised.mat==2&&raised.inv>point.inv+.0017f){rider=false;break;}
                    }
                }
            }
            bool ink=strip||rider;
            white+=(ink!=field);
        }
        unsigned char c=roundf(255.f*white/(ss*ss));
        auto m=frame.data()+3*(y*w+x);m[0]=m[1]=m[2]=c;
    }
    fwrite(frame.data(),1,frame.size(),stdout);
}
int main(int argc,char **argv){
    if(argc!=6)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
    for(int i=0;i<count;i++)print(w,h,float(first+i));
}
