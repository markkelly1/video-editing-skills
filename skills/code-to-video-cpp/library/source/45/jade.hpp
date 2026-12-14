#pragma once
#include "loom.hpp"
namespace jade {
constexpr V sea=rgb(0x6fa18d),pool=rgb(0x154941),iron=rgb(0x213f39),kaolin=rgb(0xf4f0cd),clay=rgb(0xb47c4f);
struct Crackle{
    static constexpr int N=768;
    unsigned char data[N*N];
    Crackle(){
        for(int j=0;j<N;j++)for(int i=0;i<N;i++){
            float x=i*(20.f/N),y=j*(20.f/N);
            x+=.051f*tex(x*3,y*3);y+=.068f*tex(y*3,x*3);
            int a=int(floorf(x)),b=int(floorf(y));float best=10,other=11;
            for(int m=a-1;m<=a+1;m++)for(int n=b-1;n<=b+1;n++){
                int h=(m+20)%20,k=(n+20)%20;
                float d=sq(x-m-.5f-.411f*randpm(h,k))+sq(y-n-.5f-.407f*randpm(k,11,h));
                if(d<best){other=best;best=d;}else if(d<other)other=d;
            }
            data[j*N+i]=int(255*S(.054f,.004f,other-best));
        }
    }
};
float craquelure(float u,float v){
    static Crackle m;
    return m.data[(int(frac(v)*m.N)%m.N)*m.N+(int(frac(u)*m.N)%m.N)]*(1/255.f);
}
float radian(float x,float y){return atan2f(y,x)/tau;}
float side(float u){return .612f+.091f*sn(u*5.16f)-.052f*cs(7.24f*u);}
float profile(float u){
    float b=powf(pos(sn(pi*lin(.159f,1,u))),.566f);
    return .336f*b*(.783f+.339f*u)+.279f*S(.323f,0,u);
}
float cavity(float x,float z){
    float u=x/2.439f+.5f;
    float y=abs(z-side(u))-profile(u);
    float tip=.079f*g(z-side(0),0,.12f);
    return max(y,max(2.439f*(u-1),tip-2.439f*u));
}
float petals(float x,float y,int n){
    float d=rad(x,y),a=radian(x,y);
    return d-(.714f+.221f*cs(tau*a*n));
}
struct Kiln{
    Stage&s;float t,water,lift,pulse,arc,push;
    V centre;
    Kiln(Stage&s):s(s),t(s.t){
        water=.026f+.318f*S(6,91,t);lift=S(24,69,t);
        pulse=S(60,86,t);arc=lin(73,126,t);push=pos(t-73);
        centre={.009f*push+.00094f*sq(push),.013f+.297f*lift+.124f*pulse+1.493f*4*arc*(1-arc)-.72f*sq(arc)-.14f*pos(t-126),.586f-.631f*arc};
    }
    static float H(float r){
        float x=pos(r-1.64f);
        return .478f*x*x+.097f*power4(x);
    }
    void bowl(){
        // Wheel-thrown profile. Both mirrored channels are cut into the actual bowl floor.
        s.grid(238,139,ARCH,[&](float u,float v){
            float r=v*2.597f,x=r*sn(u*tau),z=r*cs(u*tau),y=H(r);
            if(!s.control){
                float d=min(cavity(x,z),cavity(-x,-z));
                y-=(.068f+.021f*S(.021f,-.21f,d))*S(.021f,-.025f,d);
                y-=.012f*(band(r-1.652f,.009f,.037f)+band(r-2.382f,.009f,.029f));
            }
            return Point({x,y,z},sea,x,z);
        },true);
        s.grid(192,31,CLOTH,[&](float u,float v){
            float r=2.597f-.744f*v+.122f*sn(pi*v),y=mix(H(2.597f),-.193f,v);
            return Point({r*sn(tau*u),y,r*cs(tau*u)},sea*.927f,12*u,v*1.54f);
        },true);
        s.tube(170,12,STEEL,sea,[&](float u){return V(2.597f*sn(tau*u),H(2.597f),2.597f*cs(tau*u));},.044f,Y);
        s.tube(140,10,MATTE,clay,[&](float u){return V(1.832f*sn(tau*u),-.217f,1.832f*cs(tau*u));},.067f,Y);
    }
    void fish(int sign){
        float jump=sign==1?pulse:0;
        float relief=sign==1?lift:.568f*S(34,77,t);
        if(s.control)relief*=jump;
        float turn=sign<0?pi:0;
        V p=sign==1?centre:V(0,.014f+.127f*relief,.596f);
        if(s.control&&sign==1)p.y=mix(.011f,p.y,jump);
        Local base(s,pose(yaw(p,turn),turn));
        auto centerline=[&](float u){
            float x=(u-.5f)*2.439f,z=side(u)-.596f;
            float sweep=(.246f*sn(t*.289f-7*u)+.11f*sn(.241f*t+u*5))*sq(1-u);
            float angle=jump*(1.026f-2.17f*arc);
            float y=jump*(.206f*sn(4.251f*u-.75f)+.312f*sweep)+.038f*relief*sn(pi*u);
            V a=roll(V(x,y,z),angle);
            return pitch(a+Z*relief*sweep,0);
        };
        auto surface=[&](float u,float v){
            float angle=tau*v;
            V p=centerline(u),d=unit(centerline(u+.001f)-centerline(u-.001f));
            V vertical=unit(cross(Z,d)),across=unit(cross(d,vertical));
            float h=profile(u);
            float depth=.014f*(1-jump)+relief*(.622f+.194f*jump)*S(.113f,.392f,u);
            float height=cs(angle)*h*depth;
            V off=roll(V(0,height,h*sn(angle)),0);
            off=pitch(off,sign==1?jump*(.864f+.506f*sn(arc*pi)):0);
            V q=p+vertical*off.y+across*off.z;
            q.x-=.005f*g(u,.802f,.028f)*sn(angle);
            q.x+=.085f*power4(1-u)*g(off.z,0,.113f);
            return q;
        };
        s.grid(84,42,FRUIT,[&](float u,float v){
            return Point(surface(u,v),kaolin,u,v);
        },false,true);
        for(float e:{-1.f,1.f}){
            V eye=surface(.866f,mix(e*.111f,(e>0?.002f:-.482f),jump));
            float r=.063f;
            s.egg(eye,{r,.014f+.046f*relief,r},iron,EYE,20,11);
            V pupil=eye+V(.011f,.011f+.019f*relief,.014f*e+.043f*jump*e);
            s.egg(pupil,{.018f,.008f+.006f*relief,.017f},kaolin,GLINT,11,7);
            s.grid(19,9,LINE,[&](float u,float v){
                float q=.713f-.28f*u;
                V root=surface(q,e*.166f),tip=surface(q,e*.194f)+V(-.155f,.074f*relief+(.148f*jump*(e<0)),e*.124f)*sn(u*pi);
                V p=mix(root,tip,v)+Y*(.006f+.053f*relief*sn(pi*v));
                return Point(p,kaolin,u,v);
            });
        }
        if(sign==1&&pulse>.01f){
            auto lip=surface(.989f,.008f);
            s.tube(11,5,EYE,iron,[&](float u){
                return lip+V(-.115f*u,-.025f*sn(u*pi)-.042f,.018f+.058f*u)*jump;
            },.011f*jump);
            for(float side:{-1.f,1.f}){
                V a=surface(.969f,side*.104f);
                s.tube(12,5,EYE,iron,[&](float u){
                    return a+V(-.074f*u,-.121f*u+.031f*sn(u*pi*2),side*.063f*u)*jump;
                },[&](float u){return .009f*(1-u)*jump;});
            }
        }
    }
    float surfaceHeight(float x,float z)const{
        float dy=0;
        for(int k=0;k<8;k++){
            float a=frac((t+k*4.7f)/31.f),r=1.947f*noise(k),ang=tau*noise(k,3);
            float d=rad(x-r*cs(ang),z-r*sn(ang))-.804f*a;
            dy+=.015f*cs(58*d)*g(d,0,.115f)*a*(1-a)*4;
        }
        float r=rad(x-.362f,z-.621f);
        dy+=.077f*cs(25*r-24*arc)*g(r,.4f+1.83f*arc,.346f)*window(64,75,97,124,t);
        return water+dy;
    }
    void rain(){
        float R=1.64f;
        for(float b=.519f;b>.001f;b*=.5f)if(H(R+b)<water)R+=b;
        s.grid(132,97,GAUZE,[&](float u,float v){
            float x=R*v*sn(u*tau),z=R*v*cs(u*tau);
            return Point({x,surfaceHeight(x,z),z},sea,u,v);
        },true);
        for(int k=0;k<8;k++){
            float a=frac((t+k*4.7f)/31.f),r=1.947f*noise(k),ang=tau*noise(k,3);
            float x=r*cs(ang),z=r*sn(ang);
            V p{x,water+.02f,z};
            if(a>.44f)s.egg(p+Y*(1-a)*7.4f,{.011f,.122f,.011f},sea,GLASS,11,7);
            float q=.039f+.772f*a;
            s.tube(34,4,GLASS,kaolin,[&](float u){return p+V(q*sn(tau*u),-.014f,q*cs(tau*u));},.0091f*(1-a),Y);
        }
        for(int i=0;i<44;i++){
            float age=(t-72-16*noise(i,4))/32.f;
            if(age<0||age>1)continue;
            V p{.012f+.361f*randpm(i,6),water,.59f+.314f*randpm(i,1)};
            p+=V(1.4f*noise(i,3),0,1.43f*randpm(i,7))*age;
            p.y+=4*age*(1-age)*(.37f+1.014f*noise(i,2));
            float r=(.011f+.042f*noise(i,31))*sn(pi*age);
            s.egg(p,{r*.711f,r*(1+.963f*abs(1-2*age)),r*.711f},sea,GLASS,10,7);
        }
    }
    void studio(){
        s.box({0,-.531f,0},{13,.24f,11},rgb(0x604b3f),WOOD);
        s.box({0,3.21f,-6.58f},{21,4.79f,.14f},rgb(0xb3cdc0),WALL);
        for(int k=-6;k<=6;k++){
            s.box({k*1.344f,2.41f,-6.32f},{.068f,3.47f,.058f},iron,WALL);
            if(k>=0)s.box({0,k*1.43f,-6.36f},{18,.041f,.056f},iron,WALL);
        }
        for(int k:{-1,1}){
            Local l(s,pose({k*3.315f,-.275f,-3.655f}));
            s.grid(48,25,CLOTH,[&](float u,float v){
                float r=.346f+.487f*sn(pi*v)+.23f*sn(2.19f*pi*v)+.36f*g(v,1,.113f);
                return Point({r*sn(tau*u),2.87f*v,r*cs(tau*u)},sea,u*4,v*2);
            },true);
        }
    }
};
V slip(float x,float z,V base,bool control){
    float r=rad(x,z),a=radian(x,z);
    if(r<1.56f){
        float d=min(cavity(x,z),cavity(-x,-z));
        if(!control){
            base=mix(base,pool,S(.038f,-.021f,d));
            base=mix(base,iron,band(d,.013f,.031f));
            base+=V(21,39,36)*S(-.036f,-.189f,d);
        }
        // The small reversed whorls are white slip against dark slip in the recess.
        float k=saw(a*10+.291f*sn(17*r));
        if(r>1.286f&&r<1.49f&&abs(k)<.19f)base=mix(base,kaolin,.86f);
        if(r<.303f){
            float d=petals(3.82f*x,3.82f*z,8);
            if(d<0)base=kaolin;
            if(abs(d)<.069f||r<.053f)base=iron;
        }
    }else if(r>1.75f&&r<2.36f){
        float u=saw(a*19),v=(r-2.061f)*1.73f;
        float f=petals(u*2.29f,v*2.34f,7);
        if(f<.042f)base=kaolin;
        if(abs(f)<.051f||rad(u,v)<.087f)base=iron;
        if(abs(v-.376f*sn(u*tau))<.036f&&f>.26f)base=kaolin;
    }else{
        if(abs(r-1.663f)<.079f||abs(r-2.43f)<.076f)base=iron;
        if(abs(r-1.663f)<.043f||abs(r-2.43f)<.044f)base=kaolin;
        if(abs(r-2.56f)<.041f)base=iron;
    }
    return base;
}
float reflection(V r){
    float l=rad(r.x+.331f,r.z+.344f);
    float a=band(l,.21f,.334f)*S(.12f,.45f,r.y);
    float stripe=band(r.z+.527f,.013f,.047f)*S(.1f,.27f,r.y);
    float window=S(.47f,.36f,abs(r.x+.173f))*band(r.y-.46f,.16f,.281f)*S(-.15f,-.63f,r.z);
    return .256f*a+.59f*stripe+.424f*window*(.03f+.97f*S(.214f,.33f,abs(saw(r.x*5))));
}
void run(Stage&s){
    Kiln a(s);
    float t=s.t,pan=S(-9,85,t),skim=S(23,88,t),leap=S(64,95,t),home=S(104,143,t);
    V focus{.109f+.829f*leap-.918f*home,.032f+.479f*skim+.759f*leap-1.111f*home,.075f+.286f*skim-.178f*home};
    V eye=focus+V(-1.95f+3.176f*pan-1.91f*home,5.977f-4.821f*skim+4.823f*home,2.231f+2.477f*skim-3.01f*home);
    s.cam=View(s.W,s.H,eye,focus,.821f+.149f*skim-.185f*leap+.136f*home,roll(Y,.047f*sn(t*.068f)));
    s.shadows(1368,{-3.21f,7.34f,3.71f},{0,.22f,0},1.351f);
    a.studio();a.bowl();a.fish(-1);a.fish(1);a.rain();
    s.develop([&](Surface p,int X0,int Y0){
        auto [pt,n,c,v,u,w,m]=p;
        V L=unit(s.light.f.p-pt),h=unit(v+L),r=refl(-v,n);
        float k=pos(dot(n,L)),o=s.visibility(pt,.012f),f=power4(1-pos(dot(n,v)));
        if(m==DUST)return rgb(0xc8d5be);
        if(m==WALL)return c*.715f+V(7,11,9);
        if(m==WOOD)return c*(.63f+.317f*k*o)+V(23,19,14)*(tex(pt.x*2,pt.z*27)+.6f*tex(pt.x,pt.z*157));
        if(m==GLINT)return V(291,269,222);
        if(m==GLASS){
            float q=power16(pos(dot(n,h)));
            return V(79,109,108)*(1+.46f*k)+V(161,191,169)*(2*q+f)+V(122,122,103)*band(r.y-.44f,.067f,.174f);
        }
        if(m==ARCH)c=slip(u,w,c,s.control);
        if(m==CLOTH&&w>1.591f){
            if(abs(w-1.818f)<.082f||w>1.968f)c=iron;
            if(abs(w-1.818f)<.037f)c=kaolin;
        }
        if(m==CLOTH&&w<1.51f&&len(pt)>3.21f){
            float a=saw(3*u),b=(w-.83f);
            float d=petals(a*2.69f,b*3.38f,8);
            if(d<.022f)c=kaolin;
            if(abs(d)<.064f)c=iron;
        }
        if(m==FRUIT){
            float side=abs(saw(w));
            float line=u*11+.211f*cs(tau*(w*9));
            float scales=band(saw(line),.031f,.074f)*window(.318f,.39f,.728f,.75f,u);
            c=mix(kaolin,iron,scales*.92f);
            if(abs(u-.756f-.034f*cs(tau*w))<.014f)c=iron;
            if(u<.229f&&abs(saw(w*12))<.118f)c=iron;
            if(abs(saw(w-.239f))<.024f||abs(saw(w-.761f))<.024f)c=iron;
        }
        if(m==LINE&&abs(saw(u*8))<.12f)c=iron;
        if(m==EYE)return iron*.57f;
        float pond=s.control?0:pos(-pt.y)*S(.014f,.1f,abs(pt.y));
        float rough=tex(u*15,w*15),fleck=tex(u*139,w*164);
        float crack=craquelure(u*.62f,w*.62f);
        c=mix(c,pool,.063f+pond*.67f+crack*.129f);
        c+=V(5,8,6)*(rough+fleck);
        V out=c*(V(.562f,.601f,.584f)+V(.467f,.417f,.382f)*k*o)+V(11,14,13)*n.y;
        if(!s.control)out+=V(92,122,108)*(reflection(r)+.542f*f+.91f*power16(power8(pos(dot(n,h))))*o);
        else out+=V(32,34,29)*power8(pos(dot(n,h)));
        return out;
    });
    s.layers([&](Surface p,V behind){
        V n=p.n,v=p.view,r=refl(-v,n);
        float f=power4(1-pos(dot(n,v)));
        return behind*V(.836f,.939f,.931f)+V(5,16,14)+V(123,134,127)*(reflection(r)*.316f+.547f*f);
    });
    s.finish(len(eye-focus),10.63f,.067f,.151f,1.95f,.14f);
}
}
