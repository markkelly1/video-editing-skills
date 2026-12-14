#pragma once
#include "player.hpp"
#include "light.hpp"
namespace cast {
inline V hinge(V root,V end,V bend,float a,float b){
    V u=unit(end-root),v=unit(bend-u*dot(bend,u));
    float d=max(.1f,len(end-root)),q=clamp((d*d+a*a-b*b)/(.2e1f*d),-a,a);
    return root+u*q+v*sqrt(pos(a*a-q*q));
}
// One spline surface over upper and lower bones, with radial relief at the elbow
// and bunched cloth on the compression side. u runs around a changing cross section.
inline void limb(Stage& s,V a,V b,V c,float r,float m,float e,V color,Material mat,bool leg=false,int samples=20){
    float k=len(b-a)/(len(b-a)+len(c-b));V up=unit(b-a),dn=unit(c-b);
    V axis=unit(cross(up,dn));if(len(axis)<.5f)axis=vertical(a,c-a).x;
    float ratio=1-dot(up,dn);
    auto line=[&](float t){
        float blend=.065f;V u=mix(a,b,t/k),v=mix(b,c,(t-k)/(1-k));
        if(t<k-blend)return u;
        if(t>k+blend)return v;
        return mix(mix(b, mix(a,b,(k-blend)/k),1-S(k-blend,k,t)),mix(b,mix(b,c,blend/(1-k)),S(k,k+blend,t)),S(k-blend,k+blend,t))*.25f+
            mix(u,v,S(k-blend,k+blend,t))*.75f;
    };
    s.grid(samples,samples*2,mat,[&](float u,float h){
        float t=h*1.035f-.035f;float ang=tau*u;
        V along=unit(line(t+.016f)-line(t-.016f)),side=unit(cross(axis,along));
        float top=t/k,low=(t-k)/(1-k),q=t<k?mix(r,m,S(.12f,1,top)):mix(m,e,S(.1f,.99f,low));
        float d=sn(ang),z=cs(ang);
        q*=.99f+.095f*g(top,.34f,.22f)+.14f*g(low,.31f,.18f)-.055f*g(top,.86f,.1f);
        if(mat!=FACE){
            q*=1+.032f*sn(5*ang+3*h)+(.03f+.09f*ratio*g(top,1,.28f))*sn(45*t+3*sn(ang)+.74f*d);
        } else {
            q*=1+.056f*sn(ang*3+4*t)+.038f*g(low,.82f,.31f)*cs(5*ang);
        }
        float cap=sqrt(pos(1-sq(sat(1-h/.123f))));
        V p=line(t)+(axis*(d*(.935f+.13f*g(low,.94f,.23f)))+side*(z*(1+.12f*g(low,.25f,.22f))))*q*cap;
        return Point(p,color*(1-.12f*g(top,1,.16f)*pos(z)),u*5.1f*r,h*len(b-a)*2);
    },true);
}
// Palm local y points down the fingers, +z is the nail surface and the thumb
// opposes from local -x. Digit lengths are independent of the curl.
inline void hand(Stage& s,Frame base,V skin,float curl,float spread=0,float thumb=0,float size=1,int quality=1){
    Local l(s,scale(base,size));
    V pink=mix(skin,rgb(0xce7355),.26f),nail=mix(pink,rgb(0xffefde),.41f);
    s.grid(22,14,FACE,[&](float u,float v){
        float a=u*tau,y=-9+v*104,w=30+10*S(.03f,.77f,v)-6*S(.84f,1,v);
        float x=sn(a)*w,z=cs(a)*(15+5*g(v,.39f,.3f))-5*sq(x/41)-curl*9*sq(v);
        return Point(V(x,y-8*sq(x/w)*v,z),mix(skin,pink,v*.49f),u*190,v*96);
    },true);
    s.egg({-20,35,-11},{16,34,16},skin,FACE,12,9,pose({},0,.23f,.37f));
    for(int i=-1;i<4;++i){
        bool th=i==-1;
        float x=th?-26:(i-1.54f)*18.45f,rad=th?12.4f:9.65f-.52f*i;
        V p(x,th?27.f:83.f-7*sq(x/34),-4*sq(x/34)-curl*8);
        float scale=th?1.f:std::array<float,4>{.935f,1.f,.957f,.81f}[i];
        float f=th?thumb:curl*(.93f+.045f*i);
        V start=p,prevY=Y,lastDir;
        float curlAngle=0;
        for(int j=0;j<3;++j){
            float len=scale*(th?std::array<float,3>{31,26,23}[j]:std::array<float,3>{36,26,21}[j]);
            curlAngle+=f*(th?(j==0?.96f:.62f):std::array<float,3>{1.12f,1.31f,.93f}[j]);
            V dir=th?unit(V(-.94f+j*(.48f+.36f*f),.94f-.17f*j,-.31f-.8f*f+.25f*j)):unit(V((i-1.49f)*spread*.22f*(1-.37f*j),cs(curlAngle),-sn(curlAngle)));
            V q=p+dir*len;
            float rr=rad*(1-.105f*j);
            V side=th?unit(cross(dir,unit(V(-1,-.1f,1)))):unit(cross(dir,unit(cross(X,dir))));
            V upper=unit(cross(side,dir));
            s.grid(quality?12:7,5,FACE,[&](float u,float v){
                float h=rr*(1-.067f*v+.047f*sn(tau*v)),a=tau*u;
                return Point(mix(p,q,v)+(side*sn(a)+upper*(cs(a)*.925f))*h,mix(pink,skin,v*.6f),u*58,v*len);
            },true);
            s.egg(p,{rr*1.03f,rr,rr*.98f},pink,FACE,quality?12:7,quality?7:5);
            if(j==2){
                Frame f{{},side,dir,upper};
                s.egg(q,{rr*.96f,rr,rr*.88f},pink,FACE,10,7,f);
                if(quality)s.egg(q-dir*3+upper*(rr*.84f),{rr*.67f,rr*.92f,rr*.21f},nail,FACE,10,6,f);
            }
            p=q;prevY=dir;
        }
    }
}
enum Cut {WAVES,CHIGNON,CROPPED,BRUSH,BOB,CURLS,BARE};
inline void hair(Player& a,Cut kind,V shade,int seed=0,int quality=1,float swish=0){
    if(kind==BARE)return;
    Stage& s=a.s;Local h(s,a.skull);
    float plump=1+.074f*a.wide;
    float size=kind==CURLS?1.19f:kind==BOB?1.12f:kind==WAVES?1.075f:1.02f;
    auto edge=[&](float angle){
        float c=cs(angle),f=sn(angle);
        float z=1.83f-.86f*c+.097f*sn(5*angle+.8f)*S(.5f,1,c);
        z+=.21f*g(abs(f),.96f,.09f)*S(-.06f,.36f,c);
        if(kind==CROPPED)z-=.35f*S(.11f,1,c);
        if(kind==BOB)z+=.18f*S(.2f,.63f,c)+.62f*S(.48f,.12f,c);
        if(kind==BRUSH)z-=.19f*S(.02f,1,c);
        return z;
    };
    auto scalp=[&](float a,float v,float lift){
        float b=edge(a)*v,c=cs(a),z=sn(b),k=size+.018f*sn(11*a+b*3);
        return V((80*plump*k+lift)*z*sn(a),13+(98*k+lift)*cs(b)-32*S(1.4f,2.83f,b),(84*k+lift)*z*c-6);
    };
    s.grid(58,23,HAIR,shade*.8f,395,208,[&](float u,float v){return scalp(tau*u,.001f+v*.999f,0);},true);
    if(kind==CHIGNON){
        s.egg({0,63,-90},{67,64,65},shade*.78f,HAIR,24,15);
        for(int i=0;i<10;i++){
            s.tube(31,8,HAIR,shade*(.83f+noise(i,56)*.59f),[&](float u){
                float ph=u*tau,iang=(i-4.5f)*.158f+.21f*sn(ph);
                return V(65*sn(ph)*cs(iang),63+64*sn(iang),-90+63*cs(ph)*cs(iang));
            },8.3f);
        }
    }
    int n=quality?56:25;
    for(int i=0;i<n;i++){
        float p=tau*(i+.13f*randpm(i,seed))/n,amp=1+noise(i,11,seed)*.55f;
        V c=shade*(.69f+noise(i,15,seed)*.71f);
        float curl=(kind==WAVES||kind==CURLS)?1:0;
        auto path=[&](float t){
            float angle=p+.35f*sn(pi*t)+.087f*curl*sn(t*13+p*2);
            float b=1.04f-t+.019f*sn(p*7);
            V q=scalp(angle,b,2.25f+curl*(2+3*sn(15*t+2*p)));
            if(kind==BOB)q+=V(swish*22*sq(1-t),-33*sq(1-t)*S(.63f,0,cs(p)),0);
            if(kind==BRUSH)q+=Y*(23*sn(pi*t)*S(-.8f,.98f,cs(p)));
            return q;
        };
        s.tube(quality?19:10,quality?8:5,HAIR,c,path,[&](float t){
            float r=kind==CURLS?13:kind==WAVES?9:kind==BOB?9:6;
            return amp*r*sqrt(pos(sn(pi*t)))*(1.42f-t*.76f);
        });
        if(quality)for(int j=0;j<2;++j)
            s.tube(20,4,HAIR,c*(1.03f+.39f*noise(j,i)),[&](float t){return path(t)+unit(path(t)-Y*10)*(6.2f*sn(pi*t)+2.8f*sn(11*t+3*i+j));},[&](float t){return (.35f+.39f*noise(i,j))*sn(pi*t);});
    }
    if(kind==CURLS){
        for(int i=0;i<78;i++){
            V p=scalp(i*2.4f,.38f+.66f*noise(i,8,seed),8);
            s.tube(19,6,HAIR,shade*(.8f+.44f*noise(i,11)),[&](float t){
                return p+aim({},p).dir({14*sn(t*tau*1.32f),14*cs(t*tau*1.32f),9*sn(t*pi)});
            },[&](float t){return 9.4f*sn(pi*t);});
        }
    }
}
inline void moustache(Player& a,V color,float volume=1){
    Stage& s=a.s;Local h(s,a.skull);
    for(float d:{-1.f,1.f})for(int i=0;i<26;i++){
        float q=(i+.5f)/26;
        V c=color*(.72f+.59f*noise(i,112+int(d)));
        V p=a.front(d*(1+q*5),-37-q*5,2);
        V z=a.front(d*(24+8*q+volume*4),-51+q*7+a.smile*6,3)+Y*(volume*7*q);
        s.tube(15,6,HAIR,c,[&](float u){
            return cubic(p,p+V(d*5,-.1f,volume*(5+q*9)),z+V(-d*7,-volume*13,8+q*5),z,u);
        },[&](float u){return (1.25f+volume*.9f)*(.21f+sn(pi*powf(u,.76f)));});
    }
}
inline void dress(Player& a,Cut cut,V color,int seed=0,int quality=1,float swish=0){
    {Local h(a.s,a.skull);a.head();}
    hair(a,cut,color,seed,quality,swish);
}
// Chest is suspended between the collar and pelvis frames. Compression grooves
// sweep from each armpit to the opposite side of the waist.
inline void jacket(Stage& s,Frame top,Frame hip,float w,float d,V fabric,Material mat=CLOTH,float waist=.77f,float sway=0){
    s.grid(54,28,mat,[&](float u,float v){
        float a=tau*u,front=cs(a),x=sn(a);
        float radius=cue(v,{{0,.25f},{.045f,.6f},{.105f,.93f},{.19f,1},{.35f,.995f},{.83f,waist},{1,waist+.09f}});
        float depth=cue(v,{{0,.34f},{.14f,.89f},{.34f,1},{.68f,.89f},{1,.93f}});
        float fold=(.013f*sn(9*a+2*v)+.023f*sn(15*a+v*5+sway)+.023f*sn(19*v+8*x+2*sn(a*4)))*S(.02f,.3f,v);
        V offset(x*w*(radius+fold),0,front*d*(depth+fold*1.25f));
        return Point(mix(top(offset),hip(offset),v),fabric*(.97f+.047f*sn(7*a+v*3)),u*w*5,v*len(top.p-hip.p));
    },true);
}
inline void collar(Stage& s,Frame top,float r,V cloth,V trim){
    Local l(s,top);
    s.grid(38,8,CLOTH,cloth,tau*r,46,[&](float u,float v){
        float a=tau*u,b=r*(.89f+.34f*sq(v));
        return V(b*sn(a),18-v*46-v*14*pos(cs(a)),b*.86f*cs(a));
    },true);
    ring(s,{0,16,0},X*(r*.91f),Z*(r*.79f),1.45f,trim,CLOTH);
}
}
