// The Foam at Her Heels. 6 seconds, 24fps, 1 world unit = half a metre.
// C++20. Adaptation of atlas 305 / 29a using the extracted Stage, the layered
// print and a stream emitter sampled backwards at the moment of separation.
#include "stage.hpp"
#include <tuple>
using namespace art;

namespace tide {
enum {Fur=1,Wool,Hind,Front,Stocking,Muzzle,Nose,Ear,Mask,Pupil,Tuft,Belly,Tip,Shank,
      Deck=20,Timber,Crossbar,Band,Stud,Straw,Bark,Stone,Moss,Root,Needle,Twine,Shide,
      Spray=50,Crest,Roll,Swell,Foam,Etch,Rain,
      Hills=100,Tree,Sea,Skerry,Reef,Cloud,Moon,Sky,Roof};
const V key=rgb(0x141d2b), ink=rgb(0x10203c), deep=rgb(0x092a58), prussian=rgb(0x104679), lake=rgb(0x277795), teal=rgb(0x64a3ab), pale=rgb(0xa5c7c4), ivory=rgb(0xfff0ce), paper=rgb(0xfff6de), red=rgb(0xe6541c), persimmon=rgb(0xfc812f), rust=rgb(0x912b1f), claret=rgb(0x541d24), smoke=rgb(0x363043), sepia=rgb(0x563535), gold=rgb(0xf3c57e), wood=rgb(0xb57545);
constexpr float stride=3.18f;
template <typename T, size_t N> T cat(float a,const T (&v)[N]) {
    a=clamp(a,0.f,float(N-1));int i=min(int(a),int(N)-2);float f=a-i;
    return spline(v[max(0,i-1)],v[i],v[i+1],v[min(int(N)-1,i+2)],f);
}
template<class T> T curve(float f,initializer_list<T> p){
    auto v=p.begin();int n=p.size();
    float a=sat(f)*(n-1); int i=min(int(a),n-2);
    return spline(v[max(0,i-1)],v[i],v[i+1],v[min(n-1,i+2)],a-i);
}
struct Mark {float t,x,v;};
float ease(float t,initializer_list<Mark> list){
    Mark a=*list.begin();
    for(auto b:list){
        if(t<b.t){
            if(b.t==a.t)return a.x+a.v*(t-a.t);
            float d=b.t-a.t,u=(t-a.t)/d;
            return cubic(a.x,a.x+d*a.v/3,b.x-d*b.v/3,b.x,u);
        }
        a=b;
    }
    return a.x+(t-a.t)*a.v;
}
float phase(float f){
    return ease(f,{{0,.232f,.064f},{34,2.558f,.076f},{65,5.03f,.094f},{77,6.10f,.076f},{90,6.88f,.049f},{99,7.40f,.074f},{115,8.65f,.078f},{143,10.85f,.082f}});
}
float dx(float q){return stride*(1-S(7.2f,8.94f,q));}
float travel(float q){
    float u=lin(7.2f,8.94f,q);return stride*(min(8.94f,q)-6-1.74f*(u*u*u-.5f*u*u*u*u));
}
float ground(float x){return x>2?.085f+.019f*(x-4):.64f-.0076f*sq(x+9.17f);}
float slope(float x){return x>2?.019f:-.0152f*(x+9.17f);}
float rootY(float q){
    if(q<6.125f||q>7.175f)return ground(travel(q));
    return mix(ground(travel(6.125f)),ground(travel(7.175f)),lin(6.125f,7.175f,q));
}
template<class F> void brush(Stage&s,F fn,float w,V c,int mat=Tuft,int n=9,float taper=.05f){
    s.tube(n,5,mat,c,fn,[&](float u){return w*(taper+(1-taper)*sqrt(pos(sn(pi*u))));});
}
void dash(Stage&s,V a,V b,V d,float w,V c,int mat=Tuft){
    brush(s,[&](float u){return mix(mix(a,b,u),mix(b,d,u),u);},w,c,mat,6);
}
struct Dog {
    float q,x,y,loft,run,rest,flight,crouch,drive,angle,pant,look,spine,headY,wind;
    V hip,chest,girdle,nape,skull;
    Frame face;
    Dog(float q):q(q){
        x=travel(q);y=rootY(q);run=1-S(7.18f,8.91f,q);
        rest=1-run;loft=lin(6.115f,7.195f,q);
        flight=4*loft*(1-loft);drive=sn(tau*q);
        crouch=.119f*g(q,5.968f,.152f)+.121f*g(q,7.318f,.172f)+.093f*g(q,7.72f,.233f)+.047f*g(q,8.07f,.16f);
        float leap=.858f*flight;
        float gather=window(5.96f,6.197f,7.11f,7.419f,q);
        float flex=mix(drive,.97f-.96f*S(6.89f,7.32f,q),gather)*run;
        float centerLift=.06f*(-cs(4*pi*q))+.018f*drive;
        spine=run*(1-gather)*.062f*(1-drive);
        float pitch=mix(.128f*cs(tau*q),.53f-1.02f*loft,gather);
        angle=run*pitch+.085f*g(q,8.09f,.18f)-.068f*g(q,7.84f,.189f)+atanf(slope(x))*S(6.26f,5.99f,q);
        float h=y+.692f+leap+centerLift*run*(1-gather)-crouch+.093f*rest+.012f*sn(8.27f*q)*rest;
        float length=.81f+.099f*flex+.022f*rest;
        V ctr={x+.018f*sn(q*11)*rest,h,.018f*sn(q*tau)};
        V axis=roll(X,angle)*(.5f*length);
        hip=ctr-axis+Y*(.022f+.019f*run);
        chest=ctr+axis;
        girdle=chest+Y*.107f;
        look=S(8.55f,9.52f,q);
        wind=.95f*window(2.f,3.9f,7.19f,8.55f,q)+.25f*run;
        pant=sn(q*9.8f);
        float alert=.101f*window(.5f,.86f,1.16f,1.7f,q);
        float headTilt=.105f*drive*run*(1-gather)+.188f*angle+.046f*rest*pant-.108f*g(q,7.35f,.21f)+.08f*g(q,9.38f,.29f)-.225f*S(9.613f,10.379f,q);
        float neckPhi=.45f+.46f*rest-.1f*wind+angle*.69f+.59f*look+alert+.241f*S(9.79f,10.619f,q);
        float headPan=-.11f-.35f*window(.61f,.98f,1.18f,1.54f,q)-2.48f*look+.081f*sn(q*5.6f)*rest-.06f*wind;
        V dir=yaw(roll(X,neckPhi),headPan*.43f);
        nape=girdle+dir*.2f+Y*.045f;
        skull=girdle+dir*.333f+yaw(X,headPan*.77f)*.073f+Y*(.044f+.026f*rest);
        face=pose(skull,headPan,.038f*sn(6*q)-.19f*g(q,9.02f,.22f)+.077f*look,headTilt);
    }
};
struct Paw {
    V toe;
    float yaw,rot,loading;
};
struct Step {float when,span,offset;};
Paw solveFoot(const Dog& d,bool front,int k){
    float q=d.q; float shift=(front?-.059f:.069f)*k;
    Step series[14];
    int n=0;
    for(int j=-2;j<=(front?5:6);j++)series[n++]={j+(front?.5f:0)+shift,.103f,(front?.474f:-.336f)+.025f*k};
    if(front){
        series[n++]={7.277f+shift,.117f,.526f+.028f*k};
        series[n++]={8.024f+shift,.162f,.634f+.023f*k};
        series[n++]={8.639f+shift,.128f,.548f+.114f*k};
    }else{
        series[n++]={7.653f+shift,.124f,-.237f+.008f*k};
        series[n++]={8.316f+shift,.143f,-.18f+.023f*k};
        series[n++]={8.779f+shift,.08f,-.388f+.135f*k};
    }
    auto lock=[&](Step a){
        float x=travel(a.when)+a.offset;float y=ground(x);
        float z=(front?.119f:.128f)*k+.012f*sn(13*a.when)+.038f*k*S(7.2f,8.7f,a.when);
        return V(x,y+.047f,z);
    };
    int i=0;while(i+1<n&&q>=series[i+1].when-series[i+1].span)i++;
    auto a=series[i]; float depart=a.when+a.span;
    V at=lock(a); float lean=atanf(slope(at.x));
    if(q<=depart||i==n-1){
        float start=a.when-a.span;
        float release=i==n-1?0:S(depart-.042f,depart,q);
        float land=S(start+.037f,start,q);
        float angle=lean-.49f*release+.189f*land;
        at+=V(.009f*release,.021f*release+.011f*land,0);
        return {at,-.056f*k,angle,1-max(release,land)};
    }
    auto b=series[i+1]; V next=lock(b);
    float arrive=b.when-b.span;float u=lin(depart,arrive,q);
    float prevX=at.x-travel(depart)+.009f,nextX=next.x-travel(arrive);
    float prevY=at.y-rootY(depart)+.021f,nextY=next.y-rootY(arrive)+.011f;
    float dur=arrive-depart, vx0=-dx(depart)*dur,vx1=-dx(arrive)*dur;
    float speed=1-S(7.247f,8.478f,q);
    float x,y,ang;
    if(a.when<6.3f&&b.when>7.0f){
        // A long carry over empty water. Wrists fold, then reach as the back uncoils.
        if(front){
            x=ease(u,{{0,prevX,vx0},{.118f,-.049f,.021f},{.265f,.617f,3.15f},{.478f,1.349f,.72f},{.67f,1.415f,-.145f},{.844f,1.223f,-.613f},{1,nextX,vx1}});
            y=ease(u,{{0,prevY,.54f},{.133f,.284f,1.26f},{.31f,.402f,2.46f},{.505f,1.341f,2.82f},{.671f,1.339f,-1.82f},{.864f,.579f,-4.18f},{1,nextY,-.77f}});
            ang=curve<float>(u,{-.55f,-1.41f,-1.66f,-.6f,-.12f,-.25f,-.71f,-.65f,.19f});
        }else{
            x=ease(u,{{0,prevX,vx0},{.21f,-1.219f,-.627f},{.362f,-1.422f,.37f},{.557f,-1.021f,2.53f},{.809f,.177f,1.55f},{.899f,.285f,-.2f},{1,nextX,vx1}});
            y=ease(u,{{0,prevY,.61f},{.185f,.51f,3.1f},{.393f,1.18f,1.45f},{.574f,.967f,-2.73f},{.795f,.356f,-1.82f},{.936f,.158f,-1.73f},{1,nextY,-.54f}});
            ang=curve<float>(u,{-.596f,-1.958f,-2.285f,-2.609f,-2.38f,-1.38f,-.64f,-.38f,.196f});
        }
        y+=.051f*k*sn(pi*u);
        if(!front&&k>0)y-=.198f*g(q,7.227f,.216f);
        if(front)y-=.135f*g(q,5.885f,.165f)*S(0.f,.091f,u);
    }else{
        float xa=front?-.197f:-1.256f, xb=front?1.226f:.416f;
        float swing=front?
            ease(u,{{0,prevX,vx0},{.202f,xa,.013f},{.422f,.249f,2.89f},{.819f,xb,-.01f},{1,nextX,vx1}}):
            ease(u,{{0,prevX,vx0},{.193f,xa,.073f},{.491f,-.414f,3.32f},{.763f,xb,-.021f},{1,nextX,vx1}});
        x=mix(cubic(prevX,prevX+.18f*vx0,nextX-.18f*vx1,nextX,u),swing,speed);
        y=mix(prevY,nextY,u)+sn(pi*u)*(.123f+.158f*speed+.041f*k*sn(pi*u)+.058f*cs(5.49f*u));
        if(front)y+=speed*(.076f*g(u,.693f,.146f)-.06f*g(u,.201f,.118f));
        else y-=.037f*speed*g(u,.693f,.16f);
        ang=curve<float>(u,front?initializer_list<float>{-.49f,-1.848f,-2.269f,-1.471f,-.99f,-.401f,-.233f,.189f}:initializer_list<float>{-.49f,-1.553f,-1.966f,-2.012f,-1.431f,-.72f,-.34f,.189f});
        ang=mix(-.46f+.65f*u,ang,speed);
        if(front)y-=.126f*g(q,7.478f,.184f)*window(.017f,.281f,.739f,1.f,u);
    }
    return {{d.x+x,d.y+y,mix(at.z,next.z,u)+(front?-.022f:.139f)*k*sn(pi*u)},-.053f*k,ang,0};
}
struct Runner{
    Stage& s;
    Dog d;
    Paw paw[4];
    Runner(Stage& s,float q):s(s),d(q){}
    template<class Path> void spindle(Path path,initializer_list<float> profile,float flatten,V c,int mat,int ring=16,int n=15){
        s.grid(ring,n,mat,[&](float a,float u){
            V p=path(u),along=unit(path(min(u+.006f,1.f))-path(max(u-.006f,0.f)));
            V up=unit(cross(Z,along)),across=unit(cross(along,up));
            float r=max(0.f,curve(u,profile));
            return Point(p+(up*cs(tau*a)+across*(sn(tau*a)*flatten))*r,c,u,a);
        },true);
    }
    void leg(bool front,int k){
        Paw a=solveFoot(d,front,k);
        float side=k<0?.248f:1.f;
        V joint=(front?d.chest:d.hip)+Z*(k*(front?.094f:.096f));
        float reach=a.toe.x-joint.x;
        float gather=window(.583f,.719f,.819f,.964f,frac(d.q))*S(6.005f,5.822f,d.q);
        joint.x+=clamp(reach*(front?.142f:.061f),-.074f,.093f);
        joint.x+=(front?.057f:-.03f)*gather;
        joint.z+=(front?-.032f:.087f)*k*gather;
        joint.y-=front?.043f-.067f*d.rest+.079f*gather:0;
        float l1=front?.301f:.344f,l2=front?.325f:.343f,l3=front?.128f:.238f;
        Frame foot=pose(a.toe,a.yaw,0,a.rot);
        V ankle=foot(-.041f,.026f,0);
        float dist=len(ankle-joint);
        if(dist>l1+l2+l3-.003f){
            V adjustment=joint+unit(ankle-joint)*(l1+l2+l3-.003f)-ankle;
            if(a.loading>.08f&&len(adjustment)>.005f&&getenv("CONTACTS"))fprintf(stderr,"q%.2f %c%d %.3f\n",d.q,front?'F':'H',k,len(adjustment));
            if(a.loading>.01f)joint-=adjustment; else {foot.p+=adjustment;a.toe+=adjustment;ankle+=adjustment;}
        }
        paw[(front?2:0)+(k>0?1:0)]=a;
        float fold=S(-.481f,-1.87f,a.rot);
        V palmar=unit(V(front?-.142f+1.481f*fold:-.67f-.14f*fold,1,0)+X*(front?.15f:-.018f)*reach);
        // Fold the carpus and tuck the hock back under compression, so neither
        // joint swings through the shoulder or the pelvis on touchdown.
        float comp=S(.657f,.333f,dist)*S(.46f,.076f,a.loading);
        palmar=unit(mix(palmar,V(front?1.f:-1.f,.031f),comp*.898f));
        float lock=S(front?.472f:.414f,l1+l2+l3-.036f,dist);
        V back=unit(joint-ankle);
        V wrist=ankle+l3*unit(mix(palmar,back,lock));
        if(len(wrist-joint)>l1+l2-.0005f)wrist=ankle+l3*back;
        V axis=wrist-joint;
        V pole=unit(V(axis.y,-axis.x,0))*(front?1:-1)+Z*(k*.093f);
        V elbow=ik(joint,wrist,pole,l1,l2);
        if(getenv("GONIOMETER"))fprintf(stderr,"%5.3f,%c,%d,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f\n",d.q,front?'F':'H',k,joint.x-d.x,joint.y-d.y,elbow.x-d.x,elbow.y-d.y,wrist.x-d.x,wrist.y-d.y,a.toe.x-d.x,a.toe.y-d.y);
        int mat=front?Front:Hind;
        V c=mix(rgb(0x873527),red,side),sock= (k<0?rgb(0x191f30):rgb(0x33202a));
        V top=joint+Y*(front?.122f:.076f)-X*(front?.053f:.025f);
        V up=unit(top-elbow);
        auto muscle=[&](float u){return cubic(top+up*.058f,mix(top,elbow,.34f)+X*.018f,mix(top,elbow,.73f)+X*(front?.021f:-.036f),elbow-up*.048f,u);};
        if(front)spindle(muscle,{.022f,.095f,.124f,.111f,.089f,.065f,.046f,.003f},.742f,c,mat);
        else spindle(muscle,{.014f,.135f,.163f,.151f,.113f,.068f,.059f,.012f},.674f,c,mat);
        V d2=unit(wrist-elbow);V d3=unit(ankle-wrist);
        spindle([&](float u){return mix(elbow-d2*.034f,wrist+d2*.024f,u)+V(0,.016f*sn(pi*u));},
                {.023f,.061f,.057f,.048f,.038f,.031f,.032f,.016f},.906f,c,Shank);
        spindle([&](float u){return mix(wrist-d3*.022f,ankle+d3*.031f,u);},
                {.014f,.034f,.031f,.026f,.029f,.031f,.011f},.948f,sock,Stocking);
        orb(s,wrist+V(-.011f,0),V(.035f,.033f,.032f),sock,Stocking,12);
        orb(s,ankle,{.041f,.035f,.038f},sock,Stocking,12,foot);
        orb(s,foot(0,-.004f),{.08f,.043f,.047f},sock,Stocking,16,foot);
        for(int i=-1;i<=1;i++){
            V p=foot(.053f-.009f*abs(i),-.016f,.027f*i);
            orb(s,p,{.041f,.031f,.022f},sock,Stocking,10,foot);
            if(i==k)dash(s,p+foot.dir(V(.003f,.017f,k*.012f)),p+foot.dir(V(.027f,.021f,k*.008f)),p+foot.dir(V(.036f,.011f,k*.005f)),.0032f,rgb(0x946253),Mask);
        }
        if(k>0){
            V line=unit(cross(Z,d2));
            if(line.x<0)line=-line;
            V h=elbow+Z*.041f, w=wrist+Z*.032f;
            dash(s,mix(h,w,.218f)+line*.024f,mix(h,w,.512f)+line*.024f,mix(h,w,.794f)+line*.006f,.0045f,rgb(0x9d5038),Tuft);
            dash(s,mix(h,w,.11f)-line*.026f,mix(h,w,.263f)-line*.01f,mix(h,w,.427f)-line*.009f,.0038f,rust,Tuft);
            for(int i=0;i<5;i++){
                float u=.26f+.068f*i; V p=muscle(u)+Z*(front?.078f:.099f);
                dash(s,p,p+V(-.012f,-.025f,.006f),p+V(front?-.043f:.03f,-.066f,.002f),.0035f,i%2?rust:persimmon,Tuft);
            }
        }
    }
    void tail(){
        // Follow the pelvis with delayed rotations along a fixed-length chain.
        V p[36];p[0]=d.hip+roll(V(-.061f,.072f),d.angle);
        for(int i=1;i<=35;i++){
            float u=i/35.f,q=d.q-u*.428f,run=1-S(7.56f,8.906f,q),air=window(5.85f,6.65f,7.24f,7.8f,q);
            float a=-.13f-.23f*sn(q*tau-.29f)+.28f*sn(6.4f*u-2.49f+.72f*sn(4.3f*q));
            a=mix(a,-.47f+.31f*sn(4.9f*u-.52f)+.83f*(d.loft-.46f),air);
            float relax=S(8.31f,10.216f,q);
            float settle=.029f-1.062f*sn(pi*u+.257f)+(.219f-.173f*relax)*sn(5.281f*q)-.282f*cs(3*u);
            settle+=.227f*sn(6.61f*u)*g(q,9.294f,.347f);
            a=mix(settle,a,run);
            float sweep=.15f*sn(2.88f*q+u)+.18f*sn(8*q-2*u)+(.082f+.16f*sn(4.416f*q)+.398f*g(q,8.718f,.391f))*d.rest;
            p[i]=p[i-1]+yaw(roll(-X,-a),sweep)*.0315f;
            p[i].y=max(p[i].y,ground(p[i].x)+.11f);
        }
        auto axis=[&](float u){return cat(u*35,p);};
        auto radius=[&](float u){return max(.0008f,curve<float>(u,{.046f,.084f,.102f,.127f,.144f,.139f,.123f,.099f,.059f,.001f}));};
        auto surface=[&](float u,float a,float scale=1.f){
            V dir=unit(axis(min(1.f,u+.006f))-axis(max(0.f,u-.006f))),up=unit(cross(dir,Z)),z=cross(up,dir);
            return axis(u)+(up*cs(a)+z*(.94f*sn(a)))*(radius(u)*(1+.023f*sn(12*a-22*u)+.039f*sn(6*a+9*u))*scale);
        };
        s.grid(36,64,Wool,[&](float a,float u){
            float l=u+.016f*sn(17*a*tau)+.032f*sn(4*a*tau+u);
            return Point(surface(u,tau*a),l>.76f?ivory:red,l,cosf(tau*a));
        },true);
        for(int i=0;i<121;i++){
            float u=.08f+.836f*noise(i,36),a=-.37f+3.85f*noise(i,29);
            V p0=surface(u,a,.96f),p1=surface(u+.037f,a-.05f,1.03f);
            float end=min(1.f,u+.05f+.078f*noise(i,21));
            V p2=surface(end,a-.083f,1.094f)+(p1-p0)*.35f;
            V col=u>.755f?(i%3?ivory:rgb(0xcf9b72)):(i%3?rgb(0xcf431d):rgb(0xf99e3b));
            if(i%5==0&&u<.749f)col=rust;
            s.tube(5,5,Tuft,col,[&](float u){return mix(mix(p0,p1,u),mix(p1,p2,u),u);},[&](float a){return (.004f+.011f*noise(i,66))*(1-a);});
        }
    }
    void body(){
        V spine[]={d.hip+roll(V(-.185f,.015f),d.angle),d.hip+V(-.082f,.018f),d.hip+Y*.024f,
            mix(d.hip,d.girdle,.236f)+Y*d.spine,mix(d.hip,d.girdle,.542f)+Y*(.021f+.82f*d.spine),
            mix(d.hip,d.girdle,.817f)+Y*.014f,d.girdle,d.nape,d.skull,d.skull+d.face.x*.073f};
        auto path=[&](float v){return cat(v*9,spine);};
        float r[]={.01f,.141f,.187f,.158f,.193f,.218f,.207f,.151f,.101f,.026f};
        float z[]={.01f,.122f,.167f,.138f,.144f,.172f,.174f,.133f,.108f,.055f};
        auto coat=[&](float u,float a,float scale=1.f){
            V p=path(u),along=unit(path(min(1.f,u+.002f))-path(max(0.f,u-.002f))),lat=unit(cross(along,Y));
            if(dot(lat,Z)<-.01f)lat=-lat;
            V up=unit(cross(lat,along));
            if(u>.65f){lat=yaw(Z,-.63f*d.look);up=unit(cross(lat,along));}
            float bib=.04f*S(.43f,.718f,u)*S(.927f,.725f,u);
            return p+scale*(up*((cat(u*9,r)+bib*pos(-cs(a)))*cs(a))+lat*(cat(u*9,z)*sn(a)));
        };
        s.grid(44,80,Fur,[&](float a,float u){return Point(coat(u,tau*a),red,u,cs(tau*a));},true);
        for(int i=0;i<166;i++){
            float u=.14f+.666f*noise(i,54),a=-.31f+3.84f*noise(i,122);
            V p=coat(u,a,.978f),end=coat(u-.046f,a+.036f,1.12f);
            float white=cs(a)+.564f-.39f*S(.584f,.812f,u);
            V col=white<.02f?ivory:(i%4==0?persimmon:i%6==0?rust:rgb(0xd34319));
            V mid=coat(u-.022f,a+.028f,1.046f);
            dash(s,p,mid,end,.003f+.0046f*noise(i,127),col,Tuft);
        }
        for(int i=0;i<31;i++){
            float u=.288f+.356f*noise(i,174),a=.526f+.061f*(i%4)+.833f*noise(i/4,69);
            V start=coat(u,a,1.015f),mid=coat(u-.047f,a+.055f,1.022f),end=coat(u-.099f,a+.04f,1.024f);
            dash(s,start,mid,end,.0026f+.0012f*noise(i,271),i%4==2?gold:i%4==1?rust:persimmon,Tuft);
        }
        for(int i=0;i<46;i++){
            float u=.638f+.229f*noise(i,188),a=pi+1.248f*randpm(i,29);
            V p=coat(u,a,.81f),end=coat(u-.036f,a,1.061f)-d.face.y*(.044f+.039f*noise(i,312));
            s.tube(5,6,Tuft,i%7==0?rgb(0xe7aa68):ivory,[&](float u){return mix(p,end,u)-d.face.x*(u*u*.038f);},[&](float u){return .024f*(1-u);});
        }
    }
    void head(){
        Local f(s,d.face);
        float shock=g(d.q,6.022f,.142f)+g(d.q,7.342f,.119f);
        float blink=g(d.q,8.998f,.048f)+g(d.q,2.713f,.047f)+.956f*g(d.q,10.261f,.071f);
        float jaw=.026f+.009f*d.pant+.013f*d.wind-.018f*d.look;
        // Paired ears, folded concave faces with dark backs and ivory rims.
        for(int k:{-1,1}){
            float flatten=.13f+.51f*d.wind+.21f*sn(6.13f*d.q+.43f*k)*d.run+.25f*shock+.368f*g(d.q,9.789f+k*.119f,.14f);
            Frame ear=pose(V(-.048f,.086f,k*.079f),-.54f*k,.29f*k+.054f*sn(11*d.q+k),flatten);
            auto surf=[&](float a,float u){
                float w=.084f*(1-.71f*u-.29f*u*u);
                return ear(.681f*w*cs(a)-.046f*u*u-.039f*pos(cs(a))*pos(cs(a))*(1-u),.203f*u,.998f*w*sn(a));
            };
            s.grid(30,18,Ear,[&](float a,float u){
                float csA=cs(tau*a);
                return Point(surf(tau*a,u),csA>.45f?rgb(0xaa4525):ink,u,csA);
            },true);
            for(int sign:{-1,1})brush(s,[&](float u){return surf(1.049f*sign,.827f*u+.022f)+ear.x*.003f;},.009f,ivory,Tuft,10);
            for(int i=0;i<8;i++){
                float a=randpm(i,22)*1.03f;V p=surf(a,.118f*noise(i,224))+.017f*ear.x;
                dash(s,p,p+ear.x*.011f+ear.y*.032f,p+ear.y*(.037f+.039f*noise(i,36)),.0054f,paper,Tuft);
            }
        }
        float xx[]={-.173f,-.134f,-.076f,-.012f,.063f,.119f,.158f,.204f,.273f,.323f,.358f};
        float yy[]={.015f,.017f,.012f,.009f,.002f,-.012f,-.026f,-.046f,-.054f,-.056f,-.056f};
        float rr[]={.005f,.079f,.135f,.15f,.137f,.103f,.078f,.059f,.049f,.039f,.009f};
        float zz[]={.006f,.098f,.139f,.149f,.136f,.109f,.092f,.081f,.069f,.042f,.009f};
        auto skull=[&](float a,float u){
            float v=u*10;float scallop=1-.073f*g(v,5,.782f)*g(cs(a),.261f,.419f);
            return V(cat(v,xx),cat(v,yy)+cs(a)*cat(v,rr)*scallop,cat(v,zz)*sn(a)*scallop);
        };
        s.grid(48,45,Muzzle,[&](float a,float u){return Point(skull(tau*a,u),red,u,cs(tau*a));},true);
        orb(s,V(.351f,-.04f),{.037f,.029f,.043f},key,Nose,18,pose({},0,0,.067f));
        orb(s,V(.368f,-.023f,.014f),{.01f,.005f,.017f},rgb(0x977667),Mask,9);
        V jaw0(.081f,-.068f),jaw1(.323f,-.095f-jaw);
        auto lower=[&](float u){return mix(jaw0,jaw1,u)+Y*(.002f-.012f*sn(pi*u));};
        spindle(lower,{.022f,.051f,.041f,.026f,.017f,.004f},1.715f,ivory,Belly,20,12);
        spindle([&](float u){return lower(u)+Y*.025f;},{.018f,.058f,.027f,.022f,.018f,.003f},1.588f,claret,Nose,18,11);
        for(int k:{-1,1}){
            // Tufted cheek ruffs sweep backwards into the nape.
            for(int i=0;i<28;i++){
                float u=i/27.f,h=.041f-.152f*u;
                V p(.087f-.043f*u,h,k*(.112f-.053f*u*u)),end(-.105f-.079f*noise(i,3),h-.054f-.03f*noise(i,1),k*(.155f+.035f*sn(pi*u)-.023f*u));
                V mid=mix(p,end,.55f)+V(0,-.019f,k*.039f);
                V c=i<5?(i%3?red:persimmon):(i%6?ivory:rgb(0xe8af78));
                s.tube(7,6,Tuft,c,[&](float u){return mix(mix(p,mid,u),mix(mid,end,u),u);},[&](float u){return .019f*(1-u);});
            }
            V pos(.108f,.021f,.105f*k);
            Frame eye=pose(pos,.577f*k,0,-.23f);
            float aperture=max(.06f,1-.89f*blink-.39f*shock+.132f*d.look);
            orb(s,pos,{.047f,.024f*aperture,.017f},key,Pupil,18,eye);
            orb(s,eye(.009f,.001f,.014f*k),{.017f,.015f*aperture,.006f},rgb(0xffb631),Pupil,14,eye);
            orb(s,eye(.013f,.002f,.019f*k),{.0085f,.014f*aperture,.004f},key,Pupil,12,eye);
            orb(s,eye(.019f,.009f*aperture,.022f*k),{.0065f,.0065f,.005f},paper,Pupil,10,eye);
            dash(s,eye(-.072f,.01f,k*.002f),eye(-.005f,.029f*aperture,.018f*k),eye(.066f,-.004f,k*.001f),.009f,key,Mask);
            dash(s,eye(-.054f,.041f,-.005f*k),eye(.005f,.052f,.007f*k),eye(.042f,.032f,.002f*k),.011f,gold,Mask);
            dash(s,eye(.032f,-.012f,.011f*k),V(.146f,-.034f,k*.106f),V(.194f,-.055f,k*.083f),.008f,claret,Mask);
            dash(s,V(.106f,-.068f,.101f*k),V(.221f,-.114f,k*.08f),V(.344f,-.073f,k*.022f),.0063f,key,Mask);
            for(int i=0;i<4;i++){
                V p(.244f+.022f*noise(i,29),-.061f+.016f*randpm(i,71),k*.072f);
                orb(s,p,{.004f,.004f,.004f},sepia,Mask,7);
                dash(s,p,p+V(-.041f,.006f-i*.006f,.097f*k),p+V(-.129f,.044f-.032f*i,.143f*k),.0016f,ink,Mask);
            }
        }
    }
    void draw(){
        tail();body();
        for(int k:{-1,1}){leg(true,k);leg(false,k);}
        head();
    }
};
struct FrameShot {
    Stage &s;float q,t,fx;
    Runner dog;
    FrameShot(Stage&s,float f):s(s),q(phase(f)),t(f/24.f),dog(s,q){
        float start=S(-.3f,2.16f,q),dolly=S(2.21f,5.942f,q),land=S(7.13f,9.613f,q);
        float bias=.132f+.027f*start+.002f*dolly+.033f*land-.158f*g(q,6.752f,.583f)-.094f*g(q,7.709f,.579f);
        float width=8.161f-1.809f*start+1.847f*dolly-3.277f*land;
        float rollIn=window(4.09f,6.04f,6.893f,7.923f,q);
        float distance=width*1.168f;
        fx=dog.d.x-width*bias;
        float height=.386f+.266f*start+.627f*rollIn+.225f*land;
        V target(fx,dog.d.y+height,0);
        float bearing=.488f-.382f*start-.261f*dolly+.434f*land;
        float high=.313f-.247f*start-.046f*dolly+.097f*land;
        if(getenv("OBLIQUE")){bearing=.919f;high=.219f;}
        V eye=target+yaw(pitch(Z,-high),bearing)*distance;
        s.cam=View(s.W,s.H,eye,target,1.168f);
    }
    void bridge();
    void world();
    void squall();
    void breaker();
    void render();
};
#include "span.hpp"
#include "breaker.hpp"
#include "reach.hpp"
#include "block.hpp"
void FrameShot::render(){
    bridge();dog.draw();breaker();world();squall();
    Block{s,dog}.print();
}
}
int main(int argc,char**argv){
    if(argc!=5)return 64;
    int w=atoi(argv[1]),h=atoi(argv[2]),start=atoi(argv[3]),count=atoi(argv[4]);
    if(w<1||h<1||start<0)return 65;
    for(int f=start;f<start+count;f++){
        Stage s(w,h,getenv("ROUGH")?1:2,f/143.f,'a');
        tide::FrameShot shot(s,f);
        shot.render();
        s.emit();
    }
    return 0;
}
