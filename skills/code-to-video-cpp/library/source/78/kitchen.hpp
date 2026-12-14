#pragma once
#include "craft.hpp"
namespace kitchen{
inline float p4(float x){return sq(sq(x));}
inline float p8(float x){return sq(p4(x));}
inline float p16(float x){return sq(p8(x));}
inline float p32(float x){return sq(p16(x));}
inline V root(V x){return V(sqrt(pos(x.x)),sqrt(pos(x.y)),sqrt(pos(x.z)));}
inline float smooths(float x,float k){return x<.5f?.5f*powf(x*2,k):1-.5f*powf((1-x)*2,k);}
inline float phase(float t,int n,float k){float u=t*n;return (floorf(u)+smooths(frac(u),k))/n;}
inline float marble(float x,float y){
    return .56f*ns(x,y,77)+.26f*ns(x*2.3f,y*2,44)+.17f*ns(x*8,y*7,11);
}
inline V swirl(V p){
    return V(ns(p.x+p.y*.7f,p.z-p.y*.51f),ns(p.y+p.z*.7f,p.x-p.z*.51f),ns(p.z+p.x*.7f,p.y-p.x*.51f));
}
inline float windowLight(V r,V axis,float width,float height){
    Frame f=along(axis,Y);
    float facing=dot(f.y,r);if(facing<=0)return 0;
    float x=abs(dot(f.x,r)/facing)/width,z=abs(dot(f.z,r)/facing)/height;
    return S(1.11f,.81f,max(x,z));
}
struct Set{
    Stage&s;
    float size=200;
    V sun=unit(V(-.51f,.72f,.41f)),hot={1,.92f,.82f},sky={.47f,.48f,.56f},bounce={.49f,.31f,.24f},kicker={1.f,.74f,.48f};
    float power=.93f,spec=1,bias=.0019f,ambient=.77f;
    void lamp(float span,V pos,V aim,float fov=1.48f,int n=1330){
        size=span;sun=unit(pos-aim);
        s.shadows(n,pos,aim,fov);
    }
    float shadow(V p,V n)const{
        V a=s.light.screen(p+n*(size*.0012f));float x=a.x-.5f,y=a.y-.5f;
        if(x<7||y<7||x>=s.LS-7||y>=s.LS-7)return 1;
        int i=int(x)+int(y)*s.LS;
        float inverse=1/(sq(a.z)*size*bias);
        auto v=[&](int k){return sat(1.4f+(a.z-s.shadow[k])*inverse);};
        float centre=mix(mix(v(i),v(i+1),frac(x)),mix(v(i+s.LS),v(i+s.LS+1),frac(x)),frac(y));
        float blocker=s.shadow[i]-a.z;
        int step=1+int(4*S(.004f,.085f,pos(blocker)/(sq(a.z)*size)));
        float sum=v(i+step)+v(i-step)+v(i+step*s.LS)+v(i-step*s.LS);
        return centre*.4f+sum*.15f;
    }
    float occlude(int x,int y,float z)const{
        int step=max(3,int(.0043f*s.W));
        int i=y*s.W+x;
        if(x<3*step||x>=s.W-3*step||y<3*step||y>=s.H-3*step)return 1.f;
        float k=1.f/(z*z*size);
        auto v=[&](int d,float scale){
            float t=(s.hits[i+d].depth-z)*k*scale;return S(.0027f,.011f,t)*S(.096f,.027f,t);
        };
        int j=step*s.W;
        float a=v(j,1)+v(-j,1)+v(step,1)+v(-step,1);
        float b=v(2*j+2*step,.39f)+v(-2*j-2*step,.39f)+v(2*j-2*step,.39f)+v(-2*j+2*step,.39f);
        return 1-.046f*a-.056f*b;
    }
    V shade(Surface q,V c,float vis,float ao,float gloss=.15f,float wet=.12f,float scatter=.14f)const{
        V n=q.n,v=q.view;
        float diffuse=sat(dot(n,sun)*(.83f-.3f*scatter)+.16f+.19f*scatter);
        float edge=sq(pos(dot(n,unit(V(.74f,.58f,-.82f)))));
        float specular=p16(pos(dot(n,unit(sun+v))));
        float fr=p4(1-sat(dot(n,v)));
        V light=mix(bounce,sky,.5f+.5f*n.y)*(ambient*ao)+hot*(power*vis*diffuse)+kicker*(.33f*edge);
        V lit=c*root(light)*(.56f+.44f*ao);
        lit+=hot*(spec*gloss*vis*(63*specular+127*p4(specular)));
        lit+=kicker*((23*fr+43*scatter)*edge+6*fr);
        if(wet>.018f){
            V r=reflect(-v,n);
            float glaze=windowLight(r,sun,.43f,.21f)+.43f*windowLight(r,{.74f,.8f,.15f},.14f,.49f);
            lit+=V(1,.985f,.94f)*((180*glaze+62*fr)*(.38f+.62f*vis)*wet);
        }
        return lit;
    }
    // Average barycentrics for the same covered triangle inside the four subpixel tests.
    template<class Shader>void finish(Shader fn){
        s.raster<true>();s.raster<false>();
        s.color.assign(s.w*s.h,{});s.z.assign(s.w*s.h,0.f);
        for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
            int k=y*s.w+x,i=2*y*s.W+2*x;
            Hit a[]={s.hits[i],s.hits[i+1],s.hits[i+s.W],s.hits[i+s.W+1]};
            V c;
            for(int q=0;q<4;q++){
                Hit h=a[q];if(h.t==-2)continue;
                if(h.t<0){c+=s.def;continue;}
                s.z[k]=max(s.z[k],h.depth);
                int n=1;
                for(int j=q+1;j<4;j++)if(a[j].t==h.t){
                    h.u+=a[j].u;h.v+=a[j].v;h.depth+=a[j].depth;n++;a[j].t=-2;
                }
                h.u/=n;h.v/=n;h.depth/=n;
                Surface p=s.surface(h);
                int xx=x*2+(q&1),yy=y*2+(q>>1);
                c+=fn(p,shadow(p.p,p.n),occlude(xx,yy,h.depth),x,y)*n;
            }
            s.color[k]=c*.25f;
        }
    }
    void lens(float focus,float range,float aperture,float bloom=.045f,float vignette=.036f){
        // Soft discs with foreground rejection. Focus and range are camera-space distances.
        float scale=s.w/1024.f;
        vector<V> orig(s.color);
        vector<float> blur(s.w*s.h);
        for(int i=0;i<s.w*s.h;i++){
            float inv=s.z[i];blur[i]=min(13.f,pos(abs(focus*inv-1)-range*inv)*aperture)*scale;
        }
        V offsets[24];
        for(int i=0;i<24;i++)offsets[i]=V(cs(i*2.4f),sn(i*2.4f))*sqrt((i+.5f)/24.f);
        for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
            int k=x+y*s.w;
            float r=blur[k];if(r<.52f)continue;
            V sum=orig[k];float total=1,near=s.z[k];
            for(auto v:offsets){
                int i=clamp(int(.5f+x+v.x*r),0,s.w-1)+clamp(int(.5f+y+v.y*r),0,s.h-1)*s.w;
                float w=s.z[i]<near*1.043f?1.f:sat(blur[i]/r);
                sum+=orig[i]*w;total+=w;
            }
            s.color[k]=mix(orig[k],sum/total,S(.52f,1.38f,r));
        }
        vector<V> glow=s.blur(s.color,max(1,int(5*scale)),2);
        for(int i=0;i<s.w*s.h;i++)s.color[i]=mix(s.color[i],glow[i],bloom);
        grain(s,2.2f,vignette);
    }
};
}
