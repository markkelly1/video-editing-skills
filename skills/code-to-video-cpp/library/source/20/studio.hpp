#pragma once
#include "actor.hpp"

// Stage extensions for the four unit 20 portraits.
inline float hashnoise(float u,float v,int seed=0){
    int i=int(floorf(u)),j=int(floorf(v));
    float a=smooth(frac(u)),b=smooth(frac(v));
    return mix(mix(noise(i,j,seed),noise(i+1,j,seed),a),mix(noise(i,j+1,seed),noise(i+1,j+1,seed),a),b);
}
inline float edges(Stage& s,int x,int y,float dst,float radius){
    // A bilateral approximation of ambient shadow, measured in world units.
    float a=0; int W=s.W;
    float r=s.cam.lens*radius/dst;
    constexpr float dirs[][2]={{-.61f,.74f},{-.3f,-.34f},{.28f,-.86f},{.58f,.29f},{.28f,.46f},{-.99f,.06f},{-.11f,.41f},{.87f,-.16f}};
    float inv=1/dst;
    for(auto& d:dirs){
        int i=x+int(d[0]*r),j=y+int(d[1]*r);
        if(i<0||j<0||i>=s.W||j>=s.H)continue;
        float z=(s.hits[j*W+i].depth-inv)*sq(dst)/radius;
        a+=S(.17f,.96f,z)*S(4.4f,1.3f,z);
    }
    return 1-.098f*a;
}
inline float softShadow(Stage& s,V p,float bias=1.f,float minimum=.65f,float spread=1.3f){
    V a=s.light.screen(p);
    if(a.x<4||a.y<4||a.x>=s.LS-5||a.y>=s.LS-5)return 1;
    float inv=1/(sq(a.z)*bias);
    auto visibility=[&](float x,float y){
        int k=int(y)*s.LS+int(x);
        float u=frac(x),v=frac(y);
        auto read=[&](int l){return sat((a.z-s.shadow[l])*inv+1.46f);};
        return mix(mix(read(k),read(k+1),u),mix(read(k+s.LS),read(k+s.LS+1),u),v);
    };
    float x=a.x-.5f,y=a.y-.5f,r=spread;
    return minimum+(1-minimum)*.2f*(visibility(x,y)+visibility(x-r,y-.28f*r)+visibility(x+r,y+.28f*r)+visibility(x-.29f*r,y+r)+visibility(x+.29f*r,y-r));
}
inline float sharp(float m,float p=32){return powf(pos(m),p);}
inline float tone(float a){return a<190?a:190+65*(1-expf((190-a)/65));}
inline V curve(V c){return {tone(c.x),tone(c.y),tone(c.z)};}
inline Frame upright(V origin,V axis,V up=Y){
    V z=unit(axis),x=unit(cross(up,z));return {origin,x,cross(z,x),z};
}
inline float easing(float t,std::initializer_list<std::pair<float,float>> keys){
    // Smooth upper body travels: Hermite segments share a velocity at intermediate poses.
    int n=keys.size();auto k=keys.begin();
    int i=0;while(i<n-1&&k[i+1].first<=t)i++;
    if(i==n-1)return k[i].second;
    auto slope=[&](int j){
        if(!j||j==n-1)return 0.f;
        float a=(k[j].second-k[j-1].second)/(k[j].first-k[j-1].first),b=(k[j+1].second-k[j].second)/(k[j+1].first-k[j].first);
        return (a*b<=0.f)?0.f:2*a*b/(a+b);
    };
    float r=k[i+1].first-k[i].first;
    return cubic(k[i].second,k[i].second+slope(i)*r/3,k[i+1].second-slope(i+1)*r/3,k[i+1].second,lin(k[i].first,k[i+1].first,t));
}
inline void forehead(Stage& s,Actor& a,V brown,V glint,float volume,float side,float t){
    Local l(s,a.skull);
    auto vertex=[&](float th,float v,float extra){
        float hairline=-.59f+.98f*cs(th)+.07f*cs(5*th+.4f)+.032f*sn(3*th)-.22f*g(abs(th),1.31f,.27f);
        float lat=mix(hairline,1.5706f,v);
        V p=V(0,16,-7)+V(sn(th)*cs(lat),sn(lat),cs(th)*cs(lat))*V(77+volume,94+volume,81+volume);
        return p+unit(p-V(0,8,-10))*extra;
    };
    s.grid(106,26,HAIR,brown*.63f,504,160,[&](float u,float v){return vertex((u-.5f)*tau,v,-.14f);},true);
    for(int i=0;i<126;i++){
        float angle=(i-62.f)*tau/126,offset=angle-side;
        float sign=offset>0?1:-1;
        float c=noise(i,315),b=noise(i,316);
        auto lock=[&](float u,float shift,float d){
            float a=angle+sign*((1.10f-1.02f*g(offset,0,.71f))*sn(1.49f*u)+.06f*sn(2*pi*u+i*.36f)+.044f*sn(9*u+2*i)*sn(pi*u))+shift;
            float v=u+.08f*sn(pi*u);
            float h=(5+volume*.64f+6*b)*sn(pi*u)+2;
            return vertex(a,v,h+d);
        };
        V base=mix(brown,glint,c*.5f);
        s.tube(21,6,HAIR,base,[&](float u){return lock(u,0,-2.6f);},[&](float u){return (3.2f+1.15f*b)*(.4f+.62f*sn(pi*u));});
        s.tube(21,4,HAIR,mix(base,glint,.66f),[&](float u){return lock(u,.014f,1.78f);},[&](float u){return .15f+.68f*sn(pi*u);});
    }
    for(int i=0;i<66;i++){
        float ang=randpm(i,133)*1.47f;
        float off=ang-side,sign=off>0?1.f:-1.f;
        s.tube(22,4,HAIR,mix(brown,glint,.16f+.73f*noise(i,2)),[&](float u){
            float th=ang+sign*((1.f-.94f*g(off,0,.71f))*sn(1.42f*u)+.071f*sn(7*u+i*.24f));
            return vertex(th,u+.05f*sn(pi*u),(10+8*noise(i,11))*sn(pi*u)+2.61f+2.23f*sn(8*u+i));
        },[&](float u){return .21f+.42f*sn(pi*u);});
    }
    for(float d:{-1.f,1.f})for(int k=0;k<9;k++){
        float h=23+53*noise(k,24);
        s.tube(21,5,HAIR,mix(brown,glint,.48f*noise(k,34)),[&](float u){
            V p=vertex(d*(1.12f+.09f*noise(k,1)),.07f,2);
            float curl=7*sn(pi*u*2+k*.61f);
            return p+V(d*(7*sn(pi*u)-8*u)+curl*u+2*sn(t*.13f+k)*u*u,-h*u,3*u+6*u*sn(3*pi*u+.3f*k));
        },[&](float u){return 1.42f*(1-u)+.14f;});
    }
}
