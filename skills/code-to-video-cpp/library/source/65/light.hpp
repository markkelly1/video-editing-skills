#pragma once
// Lens, materials, ambient and shadow sampling shared between the films.
#include "stage.hpp"

inline float pow4(float x){return sq(sq(x));}
inline float pow8(float x){return sq(pow4(x));}
inline float pow16(float x){return sq(pow8(x));}
inline float pow32(float x){return sq(pow16(x));}
inline V sqrt3(V c){return {sqrt(pos(c.x)),sqrt(pos(c.y)),sqrt(pos(c.z))};}
inline V gray(float f){return white*f;}
inline V inverse(V c){return {1/c.x,1/c.y,1/c.z};}
inline V reflect(V a,V n){return n*(2*dot(n,a))-a;}
inline float signedpow(float a,float p){return copysignf(powf(abs(a),p),a);}
inline float field(float x,float y){
    int i=floorf(x),j=floorf(y);
    float a=smooth(x-i),b=smooth(y-j);
    return mix(mix(randpm(i,j),randpm(i+1,j),a),mix(randpm(i,j+1),randpm(i+1,j+1),a),b);
}
inline float fBm(float x,float y){return field(x,y)+field(x*2.14f,y*2.14f)*.47f+field(x*4.37f,y*4.37f)*.265f;}
inline V read(const vector<V>& img,int w,int h,float x,float y){
    x=clamp(x,0.f,w-1.001f);y=clamp(y,0.f,h-1.001f);
    int i=int(x)+int(y)*w;
    return mix(mix(img[i],img[i+1],frac(x)),mix(img[i+w],img[i+w+1],frac(x)),frac(y));
}
inline V read(const Stage& s,float u,float v){return read(s.color,s.w,s.h,u*s.w-.5f,v*s.h-.5f);}
inline Frame scale(Frame a,float r){return {a.p,a.x*r,a.y*r,a.z*r};}
inline Frame aim(V p,V front,V top=Y){
    V z=unit(front),x=unit(cross(top,z));return {p,x,cross(z,x),z};}
inline Frame vertical(V p,V axis,V front=Z){
    V y=unit(axis);if(abs(dot(y,front))>.983f)front=X;V x=unit(cross(y,front));return {p,x,y,cross(x,y)};}
inline void panel(Stage& s,V p,V a,V b,V c,Material m=MATTE,int n=1,int k=1){
    s.grid(n,k,m,c,len(a)*2,len(b)*2,[&](float u,float v){return p+a*(2*u-1)+b*(2*v-1);});
}
inline void box(Stage& s,V p,V r,V c,Material m=MATTE,int n=1){
    for(float d:{-1.f,1.f}){
        panel(s,p+Z*(d*r.z),X*r.x,Y*r.y,c,m,n,n);
        panel(s,p+X*(d*r.x),Z*r.z,Y*r.y,c,m,n,n);
        panel(s,p+Y*(d*r.y),X*r.x,Z*r.z,c,m,n,n);
    }
}
inline void rail(Stage& s,V a,V b,float w,float d,V c,Material m=MATTE,V front=Z){
    Local l(s,vertical((a+b)*.5f,b-a,front));box(s,{},{w,len(b-a)*.5f,d},c,m);
}
inline void ring(Stage& s,V p,V a,V b,float r,V c,Material m=METAL,int n=42,int d=7){
    s.tube(n,d,m,c,[&](float u){return p+a*sn(tau*u)+b*cs(tau*u);},r,unit(cross(a,b)));
}
inline void disk(Stage& s,V p,V a,V b,V c,Material m=MATTE,int n=32){
    s.grid(n,1,m,c,tau*len(a),len(b),[&](float u,float v){return p+(a*sn(u*tau)+b*cs(u*tau))*v;},true);
}
inline void cylinder(Stage& s,V a,V b,float r,V c,Material m=MATTE,int n=32){
    Frame f=vertical(a,b-a);s.stick(a,b,r,c,m,n);
    for(auto q:{a,b})disk(s,q,f.x*r,f.z*r,c,m,n);
}
inline float pcf(const View& cam,const vector<float>& map,V p,float bias,float r=.85f){
    V a=cam.screen(p);
    int n=int(cam.w2*2);float x=a.x-.5f,y=a.y-.5f;
    if(x<r+1||y<r+1||x>=n-r-2||y>=n-r-2)return 1;
    float inv=1/(sq(a.z)*bias);
    auto q=[&](float x,float y){
        int i=int(x)+int(y)*n;x=frac(x);y=frac(y);
        auto read=[&](int j){return sat((a.z-map[j])*inv+1.65f);};
        return mix(mix(read(i),read(i+1),x),mix(read(i+n),read(i+n+1),x),y);
    };
    if(r<.35f)return q(x,y);
    return .2f*(q(x,y)+q(x+.72f*r,y+r)+q(x-.72f*r,y-r)+q(x-r,y+.72f*r)+q(x+r,y-.72f*r));
}
inline float occlusion(Stage& s,int x,int y,V p,V n,float radius=1){
    float z=-dot(p-s.cam.f.p,s.cam.f.z);
    float units=z/s.cam.lens;
    float step=s.W*(1.f/1536)*radius;
    float dx=dot(n,s.cam.f.x),dy=-dot(n,s.cam.f.y),dn=dot(n,s.cam.f.z),result=0;
    auto tap=[&](int i,int j){
        int k=clamp(y+j,0,s.H-1)*s.W+clamp(x+i,0,s.W-1);
        float d=s.hits[k].depth;
        if(d<=0)return;
        float gap=(z-1/d)/units;
        float d2=i*i+j*j;
        float h=(dx*i+dy*j+dn*gap)/sqrt(1+gap*gap+d2);
        result+=sat(h-.105f)*(d2*10/(d2*10+sq(gap)+1));
    };
    int a=max(1,int(3*step)),b=max(1,int(6*step)),c=max(2,int(13*step)),d=max(3,int(23*step));
    tap(a,0);tap(-a,0);tap(0,a);tap(0,-a);tap(b,b);tap(-b,b);tap(b,-b);tap(-b,-b);
    tap(c,-a);tap(-c,a);tap(a,c);tap(-a,-c);tap(-d,-b);tap(d,b);tap(-b,d);tap(b,-d);
    return max(.27f,1-result*.115f);
}
struct Lighting {
    Stage& s;
    V key={.88f,.74f,.6f},sky={.24f,.27f,.35f},bounce={.18f,.113f,.085f},rim={.28f,.31f,.42f};
    V edge=unit({.65f,.44f,-.88f}),fogColor={155,184,202};
    float fog=0,dist=0,bias=1.4f,soft=1.3f,ao=1,exp=1;
    V shade(Surface a,int x,int y,V extra={},float keyWeight=1,float vis=-1){
        auto[p,n,c,eye,u,v,m]=a;
        if(m==GLINT||m==FLAME||m==SKY||m==LAMP)return c;
        V l=unit(s.light.f.p-p);
        float nv=sat(dot(n,eye)),nd=dot(n,l),back=pow4(1-nv),spec=.028f,wrap=.11f,gloss=.35f;
        float occ=ao>0?mix(1.f,occlusion(s,x,y,p,n),ao):1;
        float sh=vis>=0?vis:pcf(s.light,s.shadow,p,bias*(1+.95f*(1-sat(nd))),soft);
        V add,sp=white;
        if(m==FACE||m==LIPS){
            float a=field(u*.85f,v*.85f),b=field(u*.23f,v*.23f);
            c*=1+.023f*a+.025f*b;spec=.084f;gloss=.63f;wrap=.28f;
            if(m==LIPS){spec=.16f;gloss=.82f;}
            add+=c*V(.135f,.057f,.05f)*(pos(-nd)*sh);
        }
        if(m==HAIR){
            float h=field(u*.031f,v*.99f),q=field(u*.019f,v*.31f);
            c*=1+.19f*h+.13f*q;
            spec=.085f;gloss=.64f;
            float strand=pow16(sat(1-sq(n.y+.06f*h-.33f)));
            add+=V(23,21,21)*((.58f+.42f*h)*strand*occ*max(0.f,nd)*sh);
        }
        if(m==EYE||m==GEM||m==GLASS){
            spec=.39f;gloss=.985f;wrap=.21f;
            V r=reflect(eye,n);
            add+=V(227,240,255)*(.16f*sat(r.y)*occ+.51f*S(.021f,.009f,sq(r.x+.56f)+sq(r.y-.52f))*pos(r.z));
        }
        if(m==CLOTH||m==LINEN||m==SILK){
            float h=.035f*sn(u*3.12f)+.028f*sn(v*3.57f+.41f*sn(u*1.4f))+.049f*field(u,v);
            c*=1+h;spec=m==SILK?.33f:.022f;gloss=.46f;wrap=.19f;
            add+=c*(back*occ*(m==SILK?.18f:.09f));
        }
        if(m==WOOD){
            float z=field(u*.013f,v*.08f)+.41f*field(u*.085f,v*.51f);
            c*=.91f+.14f*z+.07f*sn(.73f*v+3*z);spec=.14f;gloss=.71f;
        }
        if(m==PLASTER||m==WALL||m==STONE){
            float k=field(u*.13f,v*.13f)+.73f*field(u*.49f,v*.51f);
            c*=1+.055f*k+.042f*field(u*.038f,v*.038f);
            spec=.009f;
        }
        if(m==METAL||m==STEEL||m==FOIL){
            V r=reflect(eye,n);
            float band=.16f+.45f*S(-.12f,.22f,r.y)+.54f*g(r.y,.45f,.095f)+.36f*g(r.y,-.55f,.28f);
            float strip=S(.2f,.12f,abs(r.x+.71f))*pos(r.z)+S(.075f,.03f,abs(r.x-.2f));
            c*=.51f;spec=.93f;gloss=.95f;sp=c*(1/123.f);
            add+=c*(occ*(band+strip*.89f+back*.67f));
        }
        if(m==LEATHER){spec=.24f;gloss=.81f;c*=1+.05f*field(u*.78f,v*.78f);}
        float diffuse=sh*sat((nd+wrap)/(1+wrap))*keyWeight;
        float h=pow16(sat(dot(n,unit(eye+l))));
        float hot=mix(h*.7f,pow8(h),gloss)*sh*keyWeight;
        float side=sq(sat(dot(n,edge)))*(.56f+.78f*back);
        V light=mix(bounce,sky,n.y*.5f+.5f)*sq(occ)+key*(diffuse*mix(.64f,1.f,occ))+rim*(side*occ)+extra;
        V result=(c*sqrt3(light)+sp*sqrt3(key)*(255*spec*hot*occ)+add+rim*((40*back+18*side)*occ))*exp;
        return fog?mix(result,fogColor,S(dist,dist+fog,len(p-s.cam.f.p))):result;
    }
};
inline void focus(Stage& s,float distance,float aperture,float sharp=0){
    float w=s.w/1024.f;
    vector<V> out(s.w*s.h);
    for(int i=0;i<s.w*s.h;++i){
        float inv=s.z[i],r=min(23*w,pos(abs(1-distance*inv)-sharp*inv)*aperture*w);
        V a=s.color[i];
        if(r>.51f){
            int x=i%s.w,y=i/s.w;float mass=1;V c=a*a;
            const static V disc[]={V(.42,.07),V(-.15,.44),V(-.48,-.28),V(.38,-.47),V(.64,.29),V(-.52,.68),V(-.71,-.1),V(-.17,-.84),V(.75,-.45),V(.21,.94),V(-.85,.4),V(-.58,-.72),V(.51,-.8),V(.79,.55),V(-.09,.68),V(-.92,-.29),V(.09,-.24),V(-.21,-.06),V(.23,.22),V(.04,.02)};
            for(V o:disc){
                int j=clamp(y+int(roundf(r*o.y)),0,s.h-1)*s.w+clamp(x+int(roundf(r*o.x)),0,s.w-1);
                if(s.z[j]>inv*1.05f&&s.z[j]*distance>.8f&&s.z[j]*distance<1.2f)continue;
                c+=s.color[j]*s.color[j];mass++;
            }
            a=mix(a,sqrt3(c/mass),S(.51f,1.57f,r));
        }
        out[i]=a;
    }
    s.color.swap(out);
}
inline void printFilm(Stage& s,float grain=3,float bloom=.13f,float vignette=.45f,float contrast=1,float toe=3,V tint=white){
    vector<V> halo;
    if(bloom){
        vector<V> high(s.color.size());
        for(int i=0;i<int(high.size());i++)high[i]=s.color[i]*S(148,269,luma(s.color[i]));
        halo=s.blur(high,max(1,s.w/72),2);
    }
    for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
        int i=y*s.w+x;V c=s.color[i];
        if(bloom)c+=halo[i]*bloom;
        float v=1-vignette*(sq((x+.5f)/s.w-.5f)+sq((y+.5f)/s.h-.5f));
        c=c*tint*(v*contrast)+gray(toe+grain*(randpm(x,y,int(s.t)+1)+randpm(x+41,y,int(s.t)+513)));
        auto knee=[](float a){return a<218?a:218+37*(1-expf(-(a-218)/37));};
        s.color[i]={knee(c.x),knee(c.y),knee(c.z)};
    }
}
