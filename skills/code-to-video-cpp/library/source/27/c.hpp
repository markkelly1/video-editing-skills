#pragma once
#include "figure.hpp"
namespace harvest {
using namespace art;
enum {Fur=1,Nose,Eye,Gleam,Tongue,Brass,Belt,Chaff,Whisker,Lock,Crop,Straw,Ground,Bud,
      Sky=100,Sun,Cloud,Far,Field,Tree,Bank};
const V ink=rgb(0x17213d),cobalt=rgb(0x16479a),teal=rgb(0x057586),red=rgb(0xb64e18),russet=rgb(0x8b3016),cream=rgb(0xffecab),white=rgb(0xfff9d6),yellow=rgb(0xffc529),ochre=rgb(0xffa21b),poppy=rgb(0xef3b1b);
inline V bark(float k){return mix(rgb(0x5d231b),rgb(0xe78622),k);}
inline float path(float z){return -.319f*sn(z*2.08f)*S(.116f,1.628f,-z);}
inline float ground(float x,float z){return -.014f-.129f*S(.4f,3.17f,-z)+.047f*sn(4.82f*x+.38f*z)*S(.29f,1.86f,abs(x));}
inline float impulse(float t){return window(.579f,.657f,.835f,.936f,t);}
inline float spring(float t){return impulse(t)*sn((t-.601f)*tau*8.86f);}
inline float advance(float t){
    float f=lin(0,.592f,t);return -3.676f*(1-f)*(.68f+.32f*(1-f));
}
struct Runner{
    float t,shake,bound,land,stir,phase,shakeAmount;
    V root;
    Frame spine,head;
    Runner(float t):t(t){
        float z=advance(t),x=path(z);
        phase=t*12.97f*tau;
        bound=pos(1-sq((t-.436f)/.126f));
        land=g(t,.578f,.034f);
        stir=1-S(.375f,.607f,t);
        shake=spring(t);
        shakeAmount=impulse(t);
        float lift=.083f*sn(phase)*stir+.316f*bound-.077f*land;
        root={x+.026f*spring(t-.018f),.455f+lift+ground(x,z)+.013f*sn(t*21),z};
        float yawBody=.183f*sn(t*8.5f)-.10f+.064f*spring(t-.027f);
        spine=pose(root,yawBody,.069f*sn(phase+.3f)*stir+.184f*bound*sn(24*t-10.63f)+.166f*land,.079f*spring(t-.023f));
        V neck=spine(.032f*spring(t-.012f),.132f+.049f*S(.34f,.406f,t)-.062f*land-.044f*shakeAmount,.296f+.024f*sn(t*12));
        head=pose(neck,.082f+.236f*sn(7.35f*t)+.192f*shake,
            -.081f+.093f*sn(phase+.83f)*stir+.142f*land+.098f*shakeAmount*cs(t*92.1f),
            .655f*shake+.104f*sn(7.3f*t)-.319f*S(.861f,.947f,t)+.079f*S(.95f,1,t));
    }
};
// A loaded brush is a convex strip. Its long axis inherits the deformed curve.
template<class Fn>void impasto(Stage&s,Fn curve,V up,float width,float angle,V col,int m,int N=7,int M=4){
    if(s.control)return;
    s.grid(N,M,m,[&](float u,float v){
        V p=curve(u),dir=unit(curve(u+.008f)-curve(u-.008f));
        V crosswise=unit(cross(up,dir)),n=unit(cross(dir,crosswise));
        float w=width*(.095f+.916f*sqrt(pos(4*u*(1-u))))*(1+.13f*sn(angle+8*u));
        float f=v*2-1;
        float h=.278f*(1-f*f)+.083f*sn(22*v+angle+u);
        p+=crosswise*(w*f)+n*(w*h);
        return Point(p,col*(1+.048f*sn(6*u+angle)+.04f*sn(v*16)),u*1.61f+angle,v);
    });
}
struct Hound{
    Stage&s;Runner p;
    Hound(Stage&s):s(s),p(s.t){}
    template<class Color>void coat(Frame f,V r,Color color,int tu,int tv,float thickness=1){
        auto surf=[&](float a,float b){
            float q=b*pi-pi*.5f;
            return f.dir(orient(a,sn(q),cs(q)));
        };
        auto vertex=[&](float a,float b,float rise){
            float q=b*pi-pi*.5f;
            return f(r*orient(a,sn(q),cs(q)))+surf(a,b)*rise;
        };
        s.grid(tu,tv,Fur,[&](float u,float v){
            float a=tau*u,h=controlRidge(u,v);
            return Point(vertex(a,v,h*thickness),color(a,v),u*14,v*6);
        },true);
        if(s.control)return;
        int strokes=int((r.x+r.y+r.z)*531);
        for(int i=0;i<strokes;i++){
            float a=i*2.39996f,b=acosf(1-2*(i+.5f)/strokes)/pi,phase=noise(i)*tau;
            float span=.059f+.041f*noise(i,1);
            V n=surf(a,b);
            V c=color(a,b);
            if(noise(i,2)<.22f)c=chroma(c,1.14f)*1.28f;
            else if(noise(i,2)<.31f)c=mix(c,ink,.41f);
            else c*=.82f+.41f*noise(i,13);
            impasto(s,[&](float u){
                float k=b+(u-.5f)*2*span;
                return vertex(a+.153f*sn(k*7+phase),k,.002f*thickness+u*.0048f*thickness);
            },n,.0107f*thickness,phase,c,Lock,5,4);
        }
    }
    float controlRidge(float u,float v){return s.control?0:.0029f*sn(u*176+4*sn(6*v+9*u));}
    void mass(){
        coat(p.spine.child(pose({0,0,-.038f},0,pi*.5f)),{.165f,.403f,.18f},[&](float a,float v){
            return mix(red,rgb(0x452735),S(.02f,.64f,-cs(a)-.28f*sn(v*11)));
        },44,26,1.38f);
        V chest=p.spine(0,.031f,.216f);
        coat(p.spine.child(pose({0,.031f,.216f})),{.157f,.203f,.166f},[&](float a,float v){
            return mix(red,cream,S(.52f,.672f,cs(a)-.06f*sn(v*13)));
        },44,23);
        cylinder(s,chest,p.head(0,0,-.061f),.125f,.094f,red,Fur,23);
        V n=unit(p.head.p-chest);
        cylinder(s,chest+n*.046f,chest+n*.104f,.159f,.15f,cobalt,Belt,30);
        V tag=chest+n*.081f+p.spine.z*.143f;
        orb(s,tag,{.039f,.041f,.009f},yellow,Brass,22,pose({},.24f*sn(21*p.t),.24f,.25f));
        V end=p.spine(0,.036f,-.391f);
        auto tail=[&](float u){return end+p.spine.dir(V(.248f*sn(32*p.t-3*u)*u,.251f*u+.064f*u*u,-.361f*sn(.96f*pi*u)));};
        cord(s,tail,.068f,.021f,red,Fur,20,12);
        cord(s,[&](float u){return tail(.69f+.329f*u);},.042f,.009f,cream,Fur,12,10);
        for(int j=0;j<13;j++)impasto(s,[&](float u){
            return tail(u)+orient(tau*j/13,.008f,(1-u)*.043f);
        },Y,.013f,j,bark(.27f+.61f*noise(j)),Lock);
    }
    void paw(Frame f,bool front){
        orb(s,f(0,.047f,-.007f),{.059f,.046f,.067f},front?cream:red,Fur,16,f);
        for(int j=0;j<4;j++){
            float a=j-1.5f;
            orb(s,f(a*.029f,.031f,.043f-.01f*a*a),{.021f,.029f,.044f},cream,Fur,12,f);
            orb(s,f(a*.029f,.02f,.083f-.01f*a*a),{.008f,.009f,.012f},ink,Nose,8,f);
        }
    }
    void hatching(V a,V b,float r0,float r1,float round,V chestnut){
        V dir=unit(b-a),x=unit(cross(dir,p.spine.x)),z=cross(x,dir);
        for(int i=0;i<39;i++){
            float angle=i*2.4f;
            float v0=.49f*noise(i,9),v1=v0+.231f+.421f*noise(i,118);
            V tint=mix(chestnut,chestnut.x>240?white:ochre,.51f*noise(i));
            tint*=.69f+noise(i,27)*.509f;
            V n=x*cs(angle)+z*sn(angle);
            impasto(s,[&](float u){
                float f=mix(v0,v1,u),theta=angle+.15f*sn(i+4*u);
                float r=mix(r0,r1,f)+round*g(f,.35f,.26f)+.001f;
                return mix(a,b,f)+x*(cs(theta)*r*(.919f+.096f*sn(f*pi)))+z*(sn(theta)*r);
            },n,.0083f,angle,tint,Lock,6,4);
        }
    }
    void legs(){
        for(int k:{-1,1}){
            for(int front:{0,1}){
                float phase=p.phase+pi*(k==1)+.87f*front;
                V a=p.spine(k*.113f,.014f,front?.198f:-.305f);
                V b=p.spine(k*.124f,-.412f,front?.243f:-.334f);
                float lift=p.stir*pos(sn(phase))*.109f;
                b.z+=.199f*cs(phase)*p.stir;
                b.y=ground(b.x,b.z)+.001f+lift;
                V stretch=p.spine(k*.144f,-(front?.263f:.351f),front?.479f:-.556f);
                b=mix(b,stretch,S(.283f,.365f,p.t)*S(.567f,.493f,p.t));
                V final=pose({0,0,0},-.243f)(k*.124f,0,front?.298f+.028f*k:-.423f-.04f*k);
                final.y=ground(final.x,final.z);
                b=mix(b,final,S(.451f,.578f,p.t));
                Frame pad=pose(b,-.22f+k*.13f,.15f*p.bound-.127f*p.stir);
                V wrist=pad(0,.061f,-.013f);
                V elbow=ik(a,wrist,p.spine.z*(front?-1:1)+p.spine.x*.29f*k,.224f,.218f);
                if(!front){
                    V angle=mix(elbow,wrist,.69f)-p.spine.z*.062f;
                    limb(s,a,elbow,p.spine.x,.097f,.053f,.019f,red,Fur);
                    hatching(a,elbow,.097f,.053f,.019f,red);
                    limb(s,elbow,angle,p.spine.x,.053f,.032f,.01f,rgb(0xb45814),Fur);
                    limb(s,angle,wrist,p.spine.x,.032f,.033f,.005f,cream,Fur);
                }else{
                    limb(s,a,elbow,p.spine.x,.083f,.058f,.004f,red,Fur);
                    hatching(a,elbow,.083f,.058f,.004f,red);
                    hatching(elbow,wrist,.056f,.041f,.008f,cream);
                    limb(s,elbow,wrist,p.spine.x,.056f,.041f,.008f,cream,Fur);
                    for(int j=0;j<9;j++){
                        float u=tau*j/9;
                        impasto(s,[&](float f){
                            V n=p.spine.dir(orient(u,0,.05f));return offset(elbow,wrist,n,f,.16f)+n*(1-.31f*f);
                        },p.spine.z,.012f,j,j%3?cream:ochre,Lock);
                    }
                }
                orb(s,elbow,gray(.059f),front?cream:red,Fur);
                paw(pad,front);
            }
        }
    }
    void ear(int k){
        float lag=spring(p.t-.031f),lift=sq(p.bound)*.56f+impulse(p.t)*.34f;
        auto flap=[&](float u,float v,float boost){
            float side=v*2-1,delayed=spring(p.t-.057f*u);
            float w=.068f*sqrt(pos(.003f+4*vLimit(u)*(1-vLimit(u))))*(1+.46f*u);
            float h=-.256f+.251f*lift+.154f*delayed*k+.064f*sn(p.phase*.81f+k)*p.stir;
            float x=.106f+.084f*sn(2.1f*u)+(.191f*lift+.083f*k*lag)*u;
            V local={k*(x+side*w*.682f+.023f*sn(4*u+3*v)*u),.074f+h*u-.077f*sq(u)+.042f*sn(4*u+side)*u,-.035f+.097f*u+.77f*side*w+.045f*sn(4*u+2*v)+boost};
            local.y+=.09f*sn(4*u+5*v)*u*lift;
            return p.head(local);
        };
        s.grid(33,17,Fur,[&](float u,float v){
            return Point(flap(u,v,.003f*sn(31*v+7*u)),mix(rgb(0x531c1e),red,.18f+.33f*sn(v*5+u*2)),u*3,v*4);
        });
        for(int i=0;i<50;i++){
            float v=(i+.5f)/50;
            impasto(s,[&](float u){return flap(u,v+.027f*sn(11*u+v*4),.003f);},p.head.z,.0073f,i,bark(noise(i,k)*.722f),Lock,12);
        }
        for(int j:{0,1})cord(s,[&](float u){return flap(u,j,.001f);},.009f,.005f,russet,Fur,19);
    }
    static float vLimit(float u){return .086f+.913f*sat(u);}
    void portrait(){
        Frame h=p.head;
        coat(h,{.161f,.154f,.143f},[](float a,float b){
            float whiteBand=.154f+.141f*g(b,.332f,.166f)+.049f*sn(19*b);
            float x=abs(sn(a)),eye=g(x,.497f,.201f)*g(b,.564f,.121f);
            V hair=mix(rgb(0xcc5120),rgb(0xe49420),.43f+.39f*sn(3*b+1.9f*cs(a)));
            return mix(mix(hair,rgb(0x4b1918),eye),cream,S(whiteBand+.051f,whiteBand-.045f,x)*S(0,.64f,cs(a)));
        },60,38,1.17f);
        float blink=.92f*max(g(p.t,.565f,.016f),g(p.t,.911f,.012f))+.614f*impulse(p.t);
        for(int k:{-1,1}){
            ear(k);V e=h(.069f*k,.029f,.129f);
            Frame face=h.child(pose({},k*.349f,-.012f));
            float height=.035f-.029f*blink;
            orb(s,e,{.041f,.04f,.016f},rgb(0x40201f),Fur,18,face);
            V lens=e+face.z*.009f;
            orb(s,lens,{.032f,height,.022f},rgb(0x3b2019),Eye,26,face);
            V iris=lens+face.z*.017f-face.x*(k*.006f)+face.y*(.002f-.005f*p.stir);
            orb(s,iris,{.023f,height*.792f,.009f},rgb(0x9e5116),Eye,24,face);
            orb(s,iris+face.z*.006f,{.018f,height*.676f,.009f},ink,Nose,22,face);
            float f=1-.84f*blink;
            orb(s,iris+face.z*.014f+face.x*.008f+face.y*(.012f*f),{.008f,.008f*f,.0042f},white,Gleam,11,face);
            orb(s,iris+face.z*.014f-face.x*.01f-face.y*.005f*f,gray(.003f*f),rgb(0x69bee6),Gleam,8);
            for(int sign:{-1,1}){
                auto lid=[&](float u){
                    float x=2*u-1;
                    return lens+face.dir(V(.035f*x,(height*.91f+.002f)*sign*sn(pi*u)+k*.002f*x,.015f*sn(pi*u)+.004f));
                };
                cord(s,lid,.004f,.005f,ink,Fur,14);
                for(int j=0;j<5;j++)impasto(s,[&](float u){
                    return lid(u)+face.y*(sign*(.007f+.005f*j))+face.z*(.001f-.001f*j);
                },face.z,.005f,j,sign>0?bark(.46f-.078f*j):bark(.57f+.096f*j),Lock,10);
            }
            float lift=.025f*S(.83f,.97f,p.t)*(k==1);
            for(int j=0;j<7;j++)impasto(s,[&](float u){
                float a=k*(.037f+.079f*u);
                return h(a,.071f+.018f*sn(pi*u)+.005f*j+lift,.116f-.039f*u-.003f*j);
            },face.z,.007f,j,mix(ochre,cream,.138f*j),Lock,8);
        }
        float pant=.62f+.36f*sn(31*p.t)*S(.73f,.931f,p.t)-.227f*impulse(p.t);
        // Upper lips lie ahead of a hollow jaw. The tongue flexes behind the nose.
        orb(s,h(0,-.086f,.127f),{.086f,.044f+.045f*pant,.092f},ink,Nose,26,h);
        orb(s,h(0,-.129f-.042f*pant,.126f),{.069f,.028f,.068f},cream,Fur,20,h);
        s.grid(22,16,Tongue,[&](float u,float v){
            float x=2*v-1,w=.036f*sqrt(pos(1-sq(u*u*u)));
            V pnt=h(x*w+.036f*u*spring(p.t-.02f),-.093f-u*(.09f+.037f*pant)+.012f*x*x,
                .186f+.061f*sn(u*2.45f)+.014f*u+.004f*cs(5*x));
            V color=mix(rgb(0x972b42),rgb(0xff7669),S(.16f,.86f,u));
            return Point(pnt,color*(1-.24f*g(x,0,.088f)),u*1.2f,v);
        });
        for(int k:{-1,1}){
            orb(s,h(.042f*k,-.053f,.156f),{.061f,.051f,.083f},cream,Fur,28,h);
            for(int j=0;j<18;j++){
                float a=j*2.39f,theta=.642f+sn(a)*.843f,b=.289f+cs(a)*.5f;
                impasto(s,[&](float u){
                    float angle=theta*.79f+u*.74f;
                    return h(k*(.042f+.063f*sn(angle)*cs(b)), -.053f+.053f*sn(b)-.011f*u*u,.156f+.084f*cs(angle)*cs(b));
                },h.z,.008f,a,mix(ochre,white,.35f+.65f*noise(j,k)),Lock,6);
            }
            for(int j=0;j<3;j++)orb(s,h(k*(.042f+.012f*j),-.065f+.012f*(j%2),.238f-j*.004f),gray(.0036f),ink,Whisker,8);
            for(int j=0;j<4;j++){
                cord(s,[&](float u){
                    return h(k*(.071f+.097f*u),-.052f+.008f*j-.009f*u-.022f*u*u+.014f*sn(j)*u,.193f+.041f*sn(pi*u)-.049f*u);
                },.0016f,.0006f,j%2?cream:ink,Whisker,11,4);
            }
        }
        s.grid(38,21,Nose,[&](float u,float v){
            float a=u*tau,b=(v-.5f)*pi;
            V q={.054f*sn(a)*cs(b)*(.78f+.44f*v),-.018f+.037f*sn(b),.235f+.038f*cs(a)*cs(b)};
            return Point(h(q),ink,u*2,v);
        },true);
        for(int k:{-1,1})orb(s,h(k*.024f,-.023f,.265f),{.012f,.008f,.005f},rgb(0x100e1e),Nose,13,h);
        arc(s,h(-.02f,.002f,.261f),h(-.005f,.011f,.267f),h(.015f,.005f,.262f),.003f,rgb(0x9edcdf),Gleam);
    }
    void seeds(){
        for(int i=0;i<266;i++){
            R r{7997+97*i};
            float time=r(.578f,.817f),age=(p.t-time)*5.96f;
            if(age<0||age>1.04f)continue;
            Runner q(time);
            float angle=r(0,tau),speed=r(.19f,1.29f);
            V wp=q.head(orient(angle,.094f,.127f));
            float kick=cs((time-.601f)*tau*8.86f);
            V velocity={r(-1.2f,1.2f)+.71f*kick,r(.256f,2.337f),r(-.28f,.418f)};
            V pos=wp+velocity*age+.039f*X*sn(age*9)-Y*(3.76f*sq(age));
            if(pos.y<0)continue;
            Frame f=pose(pos,age*r(-21,21),angle+age*6,age*r(3,15));
            float w=r(.006f,.012f)*S(0,.058f,age);
            orb(s,pos,{w,w*3,w*.47f},i%3?yellow:cream,Chaff,6,f);
            if(i%4==2)cord(s,[&](float u){return f(.012f*u*u,.041f*u,.002f*u);},.002f,.0008f,cream,Chaff,3,4);
        }
    }
    void run(){mass();legs();portrait();seeds();}
};
void firmament(Stage&s){
    // Wind turns from a long reach into tight circles around a lemon disc.
    R r{5041};
    V center={-4.62f,2.848f,-11.65f};
    s.grid(32,19,Sky,[&](float u,float v){
        return Point({(u-.5f)*39,v*22-6,-14},mix(rgb(0x349ab7),rgb(0x173482),S(.22f,.623f,v)));
    });
    orb(s,center,{.763f,.763f,.182f},yellow,Sun,42);
    for(int i=0;i<947;i++){
        float a=r(0,tau),radius=r(.046f,5.2f),w=r(.067f,.213f),len=r(.531f,1.498f)/(radius+.074f);
        if(radius<.97f){w*=.43f;len*=.53f;}
        V hue=radius<.78f?mix(cream,yellow,r()):radius<1.155f?mix(yellow,rgb(0xff8840),r()):
            mix(mix(teal,cobalt,r()),rgb(0x8ed1d9),r()*.72f);
        float lag=r(0,.39f);
        impasto(s,[&](float u){
            float k=a+len*(u-.5f)+.036f*s.t;
            V q=dir(k)*(radius+.11f*w*sn(5*u+i));q.x+=.257f*sn(q.y*1.2f)*S(1,4,radius);
            return center+q+Z*(radius<.82f?.206f+lag:-.245f+lag);
        },Z,w,a,hue,radius<1.12f?Sun:Cloud,9);
    }
    for(int i=0;i<2080;i++){
        float x=r(-13.91f,11.4f),y=r(-.43f,7.46f),z=r(-13.21f,-12.48f),w=r(.098f,.226f),l=r(.83f,2.736f);
        V blue=mix(rgb(0x075590),rgb(0x1b91ab),r());
        V hue=mix(blue,rgb(0x89d8d9),S(.36f,.84f,cs(y*3.7f)+r(-.56f,.33f)));
        impasto(s,[&](float u){
            float f=x+(u-.5f)*l+.131f*s.t;
            return V(f,y+.36f*sn(.937f*f+.396f*y)+.62f*sn(.57f*f)+.13f*cs(1.67f*f),z+.041f*sn(u*pi));
        },Z,w,i,hue,Cloud,8);
    }
    for(int j=0;j<4;j++){
        float z=-9.9f+1.24f*j;
        auto crest=[&](float x){
            return 1.42f-.429f*j+.264f*sn(x*1.3f+.97f*j)+.256f*cs(x*.64f-j);
        };
        V c[]={rgb(0x0d748d),rgb(0x407441),rgb(0xa09320),rgb(0xe38618)};
        s.grid(78,6,Far,[&](float u,float v){
            float x=14*(u-.5f);
            return Point({x,crest(x)-1.827f*v,z+.658f*v},c[j],u,v);
        });
        for(int i=0;i<289;i++){
            float x=r(-6.8f,6.8f),y=r(-1.081f,.028f),l=r(.413f,1.881f),w=r(.031f,.092f);
            V hue=mix(c[j],j==0?rgb(0x479bcc):j==1?rgb(0x88b33c):yellow,r());
            if(i%6==1)hue=mix(hue,ink,.56f);
            impasto(s,[&](float u){
                float f=x+(u-.5f)*l;return V(f,crest(f)+y+.06f*sn(4*u+i),z+.037f-.434f*y);
            },Z,w,i,hue,Field,8);
        }
    }
    for(int i=0;i<9;i++){
        V p={i<6?2.19f+.32f*i:-2.627f-.48f*(i-6),.349f,-5.4f};
        float h=i==1?2.56f:i>=6?r(.85f,1.38f):r(.91f,2.11f);
        auto pine=[&](float t,float x){
            float w=(1-t)*(.126f+.121f*sn(pi*t));
            return p+V(.079f*sn(5*t+i)*t+x*w,h*t,.1f*(1-x*x));
        };
        lathe(s,p,h,[](float v){return .091f*(1-v);},rgb(0x133d39),Tree,7);
        for(int j=0;j<39;j++){
            float x=r(-1,1),a=r(-.16f,.63f),f=r(.35f,.69f),w=r(.019f,.049f);
            V hue=mix(rgb(0x082735),rgb(0x41814c),r());
            impasto(s,[&](float u){return pine(a+u*f,x+.16f*sn(6*u+j));},Z,w,j,hue,Tree,7);
        }
    }
}
void wheat(Stage&s,Runner dog){
    R r{1782};
    s.grid(68,59,Ground,[&](float u,float v){
        float x=10*(u-.5f),z=-7.8f+10*v;
        V c=mix(rgb(0x8c4a18),rgb(0xf9ab25),.5f+.34f*sn(x*8+z*3));
        return Point({x,ground(x,z),z},c,u*121,v*52);
    });
    for(int i=0;i<2781;i++){
        float z=r(-5.64f,1.28f),x=r(-3.3f,3.3f);
        if(abs(x)>1.49f-.51f*z)continue;
        V p={x,ground(x,z),z};
        float dist=x-path(z),from=abs(dist),side=dist<0?-1:1;
        float gap=S(.139f,.529f,from);
        float h=r(.454f,.756f)*mix(.281f,1.f,S(0,1,gap+S(.773f,1.857f,-z)));
        if(z>-.71f)h*=.181f+.817f*gap;
        if(z>.42f)h*=.12f+.77f*S(.336f,.597f,abs(x));
        float angle=dog.root.z-z;
        float part=S(-.53f,-.01f,angle-.91f*from)*S(.762f,.217f,from);
        float whip=sn(angle*12)*S(-.4f,.1f,angle)*S(1.35f,.48f,angle);
        float wind=.129f*sn(3*z+2*x-11*s.t)+.067f*sn(x*4+13*s.t);
        V bend={h*(.16f+wind+side*part*(.745f+.136f*whip)),h*(1-.659f*part),.08f*cs(11*s.t+x)+.142f*part};
        V q=p+bend;
        float w=r(.0061f,.0188f)*mix(1.f,.23f,S(.23f,.921f,z)*S(.632f,.224f,abs(x))),seed=r(-.128f,.128f);
        V c=mix(rgb(0x85521e),yellow,r());
        if(i%6==0)c=mix(c,rgb(0x849228),.66f);
        auto stalk=[&](float u){return mix(p,q,u)+X*((-.043f+seed)*sn(pi*u)*h);};
        s.tube(3,3,Crop,c,stalk,w*.302f);
        if(z<-.552f||from>.291f||i%4==0){
            V d=unit(stalk(1)-stalk(.85f));
            float l=r(.054f,.155f);
            Frame f=axes(q,X,d);
            V tint=mix(c,cream,r()*.81f);
            s.grid(5,4,Straw,[&](float u,float v){
                float radius=w*.819f*sqrt(pos(4*v*(1-v)));
                return Point(f(orient(tau*u,l*v,radius)),tint,u,v);
            },true);
            if(z> -2.7f&&i%3==2){
                for(int k:{-1,1})cord(s,[&](float u){return q+d*(l*(.43f+u))+f.x*(k*w*(.89f+u));},.002f,.00037f,tint,Crop,2,3);
            }
        }
        if(i%4==0&&(abs(x)>.338f||z<-.486f)){
            impasto(s,[&](float u){return stalk(.187f+.681f*u)+V(.081f*side*u,.067f*sn(pi*u),.021f);},Z,w*1.66f,i,mix(c,yellow,.257f),Field,5,3);
        }
    }
    for(int i=0;i<642;i++){
        float x=r(-1.68f,1.68f),z=r(-1.26f,1.21f);
        float h=r(.012f,.117f)*(.193f+.68f*S(.282f,.612f,abs(x)));
        V p={x,ground(x,z)+.003f,z};
        V hue=mix(rgb(0xcc6816),yellow,r());
        impasto(s,[&](float u){return p+V((.039f+.064f*sn(7*p.x+z))*u,h*u,.164f*u);},Y,.009f,i,hue,Field,5,3);
    }
    for(int i=0;i<61;i++){
        float x=(i%2?1:-1)*r(.368f,2.036f),z=r(-3.2f,1.09f);
        V p={x,ground(x,z),z};
        V q=p+V(.043f*sn(9*s.t+x),z<-.281f?r(.522f,.798f):r(.184f,.459f),.037f);
        s.stick(p,q,.004f,rgb(0x176246),Crop,5);
        for(int j=0;j<5;j++){
            s.grid(4,3,Bud,[&](float u,float v){
                float a=tau*(j+v*1.22f)/5+.43f*i;
                V edge=dir(a)*u*(.041f+.019f*sn(pi*v)+.006f*sn(j+i));
                edge.z=.027f*u*u+.01f*sn(4*a)*u;
                return Point(q+yaw(pitch(edge,.371f*cs(9*s.t+i)),.76f*sn(i)),mix(rgb(0x8d1c26),poppy,.32f+u*.68f),u,v);
            });
        }
        orb(s,q+Z*.013f,gray(.016f),ink,Bud,6);
    }
}
struct Oil{
    Stage&s;
    V sun=unit(V(-.69f,.713f,.471f));
    V shade(Surface a){
        V d=a.n,v=a.view,c=a.c;
        int m=a.mat;
        float key=.5f+.5f*dot(d,sun),vis=m>=100?1:s.visibility(a.p,.012f);
        float lit=key*vis;
        if(m==Ground||m==Crop||m==Straw)lit=key*(.32f+.68f*vis);
        float edge=1-pos(dot(d,v));
        if(m==Sun||m==Gleam)return c*(1+.16f*key);
        if(m==Sky||m==Far)return c;
        if(m==Nose||m==Eye||m==Brass){
            float k=pos(dot(d,unit(v+sun)));
            return c*(.608f+.519f*key)+rgb(0x658ad0)*powf(k,21.f)*.524f+V(31,29,35)*sq(edge);
        }
        float drop=m>=100?.73f:m==Straw?.68f:m==Ground?.734f:.48f;
        V base=c*(drop+(1.19f-drop)*lit);
        base+=V(9,11,41)*(1-lit);
        if(m==Eye||m==Tongue||m==Whisker)return base;
        if(m==Chaff)return c*(.814f+.239f*key);
        float groove=0;
        if(!s.control){
            float u=a.u,v=a.v;
            float line=v+.036f*sn(5.8f*u+v);
            groove=.041f*sn(38*line)+.089f*sn(17.4f*line+u)+.053f*sn(46.5f*line-1.7f*u);
            if(m==Straw)groove+=.11f*sn(43*v+10*u);
            if(m==Lock||m==Cloud||m==Field||m==Tree){
                float g=gauge(line,.143f,.062f);
                base+=V(44,36,19)*g*(.46f+.54f*lit)-V(26,24,14)*gauge(line,.91f,.084f);
            }
            if(m==Fur||m==Lock||m==Crop||m==Bud)base=mix(base,ink,.672f*S(.625f,.935f,edge));
        }
        return base*(1+groove);
    }
    static float gauge(float x,float a,float w){return g(x,a,w);}
};
void run(Stage&s){
    float t=s.t,u=S(.043f,.626f,t);
    Hound dog(s);
    V focus=mix(V(0,.36f,-1.467f),V(-.013f,.417f,.126f),u)+Y*(.229f*dog.p.bound);
    V eye=mix(V(-.442f,1.86f,1.349f),V(.323f,.508f,2.037f),u);
    eye.x+=.221f*sn(t*4.92f);
    s.cam=View(s.W,s.H,eye,focus,.876f+.061f*u+.052f*S(.69f,1,t));
    Oil oil{s};
    s.shadows(1152,oil.sun*16,Y*.381f,4.18f);
    firmament(s);wheat(s,dog.p);dog.run();
    s.def=rgb(0x345196);
    s.develop([&](Surface a,int,int){return oil.shade(a);});
}
}
