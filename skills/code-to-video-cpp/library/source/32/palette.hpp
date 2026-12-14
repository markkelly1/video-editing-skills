#pragma once
#include "actor.hpp"

inline float wash(float x,float y){
    int a=floorf(x),b=floorf(y);x=smooth(x-a);y=smooth(y-b);
    return mix(mix(randpm(a,b),randpm(a+1,b),x),mix(randpm(a,b+1),randpm(a+1,b+1),x),y);
}
inline float ink(float x,float y){return wash(x,y)*.61f+wash(2.07f*x,2.03f*y)*.26f+wash(x*4.3f,y*4.09f)*.13f;}
inline float ridge(float p){return abs(frac(p+.5f)-.5f);}
inline Frame sized(Frame f,float k){return {f.p,f.x*k,f.y*k,f.z*k};}
inline Frame poles(V p,V y,V across=Z){
    y=unit(y);V x=unit(cross(y,across));return {p,x,y,cross(x,y)};
}
inline Frame lateral(V p,V x,V top=Y){
    x=unit(x);V z=unit(cross(x,top));return {p,x,cross(z,x),z};
}
inline V elbow(V root,V goal,V hint,float lenA,float lenB){
    V f=unit(goal-root);
    float d=max(1.f,len(goal-root));
    float a=clamp((sq(lenA)-sq(lenB)+sq(d))/(2*d),.1f,d-.1f);
    return root+f*a+unit(hint-f*dot(hint,f))*sqrt(pos(sq(lenA)-sq(a)));
}
inline void box(Stage& s,V p,V r,V c,Material m=PLANK,Frame f={}){
    for(float k:{-1.f,1.f}){
        for(int j=0;j<3;j++){
            V x=j==0?X:j==1?Y:Z,y=j==0?Y:j==1?Z:X,z=cross(x,y);
            s.grid(1,1,m,c,2*dot(x,r),2*dot(y,r),[&](float u,float v){return p+f.dir((x*(u*2-1)+y*(v*2-1)+z*k)*r);});
        }
    }
}
struct Station{float y,r,z=0;};
inline void turn(Stage& s,V p,std::initializer_list<Station> profile,V c,Material mat,int sides=28,Frame orient={},float squash=1){
    int n=profile.size();Station last=*profile.begin();
    for(int j=1;j<n;j++){
        Station next=profile.begin()[j];
        s.grid(sides,1,mat,c,tau*max(last.r,next.r),next.y-last.y,[&](float u,float v){
            float r=mix(last.r,next.r,v),a=tau*u;
            return p+orient.dir({sn(a)*r,mix(last.y,next.y,v),cs(a)*r*squash+mix(last.z,next.z,v)});
        },true);
        last=next;
    }
}
template<class F> inline void lace(Stage& s,int n,Material m,V c,F line,float r,int k=7){
    s.tube(n,k,m,c,line,[&](float t){return r*(.09f+.91f*sqrt(pos(sn(pi*t))));});
}
inline float bevel(float x){return sqrt(sat(x*2-x*x));}
struct Strip{
 V p;float r;
};
template<class F> void strip(Stage& s,int n,int sides,V c,Material mat,V front,float flat,F knot){
    vector<Strip> h(n+1);vector<V> a(n+1),b(n+1);vector<float> l(n+1,0);
    for(int i=0;i<=n;i++){
        h[i]=knot(i/float(n));if(i)l[i]=l[i-1]+len(h[i].p-h[i-1].p);
    }
    for(int i=0;i<=n;i++){
        V y=unit(h[min(n,i+1)].p-h[max(0,i-1)].p);
        V x=unit(cross(y,front));if(dot(x,x)<.01f)x=unit(cross(y,X));
        a[i]=x;b[i]=cross(x,y);front=b[i];
    }
    s.grid(sides,n,mat,[&](float u,float v){
        int i=int(v*n+.5f);float t=tau*u;
        return Point(h[i].p+(a[i]*sn(t)+b[i]*(cs(t)*flat))*h[i].r,c,l[i],u*tau*h[n/2].r);
    },true);
}
inline void thread(Stage& s,V p,V q,float r,V c,Material mat=GOLD){
    s.stick(p,q,r,c,mat,8);
}
inline void grade(Stage& s,float halo,float softness,float grain,float vignette,float ao){
    vector<V> broad=s.blur(s.color,int(s.w*.008f),2),small=s.blur(s.color,1,1);
    for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
        int i=x+y*s.w;V c=s.color[i];float tone=luma(c);
        float r=sq((x/s.w*0.f+float(x)/s.w-.5f)*1.65f)+sq((float(y)/s.h-.5f)*1.5f);
        c=mix(c,small[i],softness);c=mix(c,broad[i],halo*(.5f+.65f*S(210,55,tone)));
        c*=1-vignette*r;
        c*=1-ao*s.contact(x,y);
        float brush=randpm(x,y)+.55f*wash(x*.42f,y*.45f)+.21f*sn(1.5f*y+x*.17f);
        s.color[i]=c+white*(brush*grain*(.5f+.56f*S(0,100,tone)));
    }
}
