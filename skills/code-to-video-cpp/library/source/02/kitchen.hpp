#pragma once
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <algorithm>
#include <utility>
#include <array>
#include <cstring>
#include <limits>
using namespace std;
constexpr float pi=3.141592653589793f,tau=2*pi;
static const bool control = [](){auto s=getenv("STUDY_CONTROL"); return s&&*s=='1';}();
inline float sq(float a){return a*a;}
inline float cube(float a){return a*a*a;}
inline float sat(float x){return clamp(x,0.f,1.f);}
inline float ease(float x){return x*x*(3-2*x);}
inline float smooth(float a, float b, float x){return ease(sat((x-a)/(b-a)));}
inline float bell(float x){return expf(-x*x);}
inline float expfast(float x){ x=max(0.f,1.f+x*.0625f); return sq(sq(sq(sq(x))));}
inline float fract(float x){return x-floorf(x);}
template<typename T> inline T mix(T a,T b,float t){return a+(b-a)*t;}
struct V{
    float x=0,y=0,z=0;
    V()=default;
    constexpr V(float _x,float _y,float _z):x(_x),y(_y),z(_z){}
    explicit V(float k):x(k),y(k),z(k){}
    V operator-()const{return {-x,-y,-z};}
    V operator+(V b)const{return {x+b.x,y+b.y,z+b.z};}
    V operator-(V b)const{return {x-b.x,y-b.y,z-b.z};}
    V operator*(V b)const{return {x*b.x,y*b.y,z*b.z};}
    V operator*(float b)const{return {x*b,y*b,z*b};}
    V operator/(float b)const{return *this*(1/b);}
    V& operator+=(V b){x+=b.x;y+=b.y;z+=b.z;return *this;}
    V& operator-=(V b){x-=b.x;y-=b.y;z-=b.z;return *this;}
    V& operator*=(float b){x*=b;y*=b;z*=b;return *this;}
};
inline V operator*(float b,V a){return a*b;}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float len(V a){return sqrtf(dot(a,a));}
inline V unit(V a){return a*(1.f/sqrtf(dot(a,a)+1.e-22f));}
inline V refl(V d,V n){return d-n*(2*dot(d,n));}
inline V rz(V p,float a){float c=cosf(a),s=sinf(a);return {p.x*c-p.y*s,p.x*s+p.y*c,p.z};}
inline V ry(V p,float a){float c=cosf(a),s=sinf(a);return {p.x*c+p.z*s,p.y,p.z*c-p.x*s};}
inline V rx(V p,float a){float c=cosf(a),s=sinf(a);return {p.x,p.y*c-p.z*s,p.y*s+p.z*c};}
inline V max0(V a){return {max(a.x,0.f),max(a.y,0.f),max(a.z,0.f)};}
inline V powV(V a,float power){return {powf(a.x,power),powf(a.y,power),powf(a.z,power)};}
inline unsigned hashv(unsigned x) {
    x^=x>>16; x*=0x7feb352dU; x^=x>>15; x*=0x846ca68bU;x^=x>>16;
    return x;
}
inline float randn(unsigned x){return (hashv(x)>>8)*(1/16777216.f);}
inline float noise(float x,float y){
    int a=int(floorf(x)), b=int(floorf(y));float p=ease(x-a),q=ease(y-b);
    const uint32_t f=1218743129u,g=4113898477u,i=a*f+b*g;
    return mix(mix(randn(i),randn(i+f),p),mix(randn(i+g),randn(i+f+g),p),q);
}
inline float noise(V x){
    int a=int(floorf(x.x)),b=int(floorf(x.y)),c=int(floorf(x.z));
    float p=ease(x.x-a),q=ease(x.y-b),r=ease(x.z-c);
    const uint32_t f=630399169u,g=449254117u,h=529773571u,i=a*f+b*g+c*h;
    auto side = [&](uint32_t k){return mix(mix(randn(k),randn(k+f),p),mix(randn(k+g),randn(k+f+g),p),q);};
    return mix(side(i),side(i+h),r);
}
inline float turbulence(float a,float b){return .57f*noise(a,b)+.27f*noise(a*2.2f,b*2.2f)+.16f*noise(a*5.1f,b*5.1f);}
struct Dice {
    unsigned s;
    explicit Dice(unsigned seed):s(seed) {}
    float operator()(){return randn(++s);}
    float operator()(float a,float b){return mix(a,b,(*this)());}
    V vec(){return {(*this)(-1,1),(*this)(-1,1),(*this)(-1,1)};}
};
struct Lens {
    V origin,right,up,dir;
    float focus=1, span=1, aperture=0;
    bool ortho=false;
    void aim(V eye,V target,float frameWidth,float roll=0,float fstop=0, bool parallel=false){
        origin=eye; dir=unit(target-eye);
        V r=unit(cross(dir,{0,1,0})),u=cross(r,dir);
        right=r*cosf(roll)+u*sinf(roll);
        up=u*cosf(roll)-r*sinf(roll);
        span=frameWidth; focus=len(target-eye); aperture=fstop; ortho=parallel;
    }
    V project(V p,int w,int h)const{
        V r=p-origin;
        float z=dot(dir,r);
        float s=(w/span)*(ortho?1:focus/z);
        return V(w*.5f+dot(right,r)*s,h*.5f-dot(up,r)*s,z);
    }
    V ray(float u,float v) const {
        return dir+(right*u+up*v)*(span/focus);
    }
};
struct Vertex{
    V p,n,q;
    Vertex()=default;
    Vertex(V pos):p(pos),q(pos){}
    Vertex(V pos,V param):p(pos),q(param){}
    Vertex(V pos,V norm,V param):p(pos),n(norm),q(param){}
};
struct Hit {
    float z=1e5f;
    V n,q;
    int m=0;
};
struct Set {
    Lens camera,key;
    int W,H,S;
    vector<Hit> g;
    vector<float> shadow;
    vector<Vertex> vertices;
    vector<V> scr;
    void setup(int w,int h,int side){
        W=w; H=h; S=side;
        g.resize(size_t(W)*H);
        shadow.assign(S*S,1e5f);
    }
    template<bool shad>
    inline void tri(int i,int j,int k,int m,bool flat){
        V a=scr[i],b=scr[j],c=scr[k];
        int w=shad?S:W,h=shad?S:H;
        if(max({a.x,b.x,c.x})<0 || max({a.y,b.y,c.y})<0 || min({a.x,b.x,c.x})>=w || min({a.y,b.y,c.y})>=h || min({a.z,b.z,c.z})<.01f) return;
        int x0=max(0,int(ceilf(min({a.x,b.x,c.x})-.5f))),x1=min(w-1,int(floorf(max({a.x,b.x,c.x})-.5f)));
        int y0=max(0,int(ceilf(min({a.y,b.y,c.y})-.5f))),y1=min(h-1,int(floorf(max({a.y,b.y,c.y})-.5f)));
        if(x1<x0||y1<y0) return;
        V d=b-a,e=c-a;
        float area=d.x*e.y-d.y*e.x;
        if(fabsf(area)<1e-6f) return;
        float inv=1.f/area;
        float ux=e.y*inv,uy=-e.x*inv,vx=-d.y*inv,vy=d.x*inv;
        V face;
        if(!shad&&flat) face=unit(cross(vertices[j].p-vertices[i].p,vertices[k].p-vertices[i].p));
        for(int y=y0;y<=y1;y++){
            float u=ux*(x0+.5f-a.x)+uy*(y+.5f-a.y);
            float v=vx*(x0+.5f-a.x)+vy*(y+.5f-a.y);
            for(int x=x0;x<=x1;x++,u+=ux,v+=vx){
                if(min(u,v)<-1e-5f||u+v>1.00001f) continue;
                float z=a.z+d.z*u+e.z*v;
                int t=y*w+x;
                if constexpr(shad) shadow[t]=min(shadow[t],z);
                else {
                    Hit &hit=g[t];
                    if(hit.z<=z)continue;
                    auto &va=vertices[i],&vb=vertices[j],&vc=vertices[k];
                    hit.z=z; hit.m=m;
                    hit.n=flat?face:va.n*(1-u-v)+vb.n*u+vc.n*v;
                    hit.q=va.q*(1-u-v)+vb.q*u+vc.q*v;
                }
            }
        }
    }
    template<bool shad>
    void project(int nu,int nv,int m,bool flat){
        int w=shad?S:W,h=shad?S:H;
        Lens &lens=shad?key:camera;
        for(size_t i=0;i<vertices.size();i++)scr[i]=lens.project(vertices[i].p,w,h);
        int r=nu+1;
        for(int j=0;j<nv;j++)for(int i=0;i<nu;i++){
            int s=j*r+i;
            tri<shad>(s,s+1,s+r+1,m,flat);
            tri<shad>(s,s+r+1,s+r,m,flat);
        }
    }
    template<typename F> void patch(int nu,int nv,int m,F fn,bool cyclic=false,bool flat=false,bool casts=true,bool automatic=true){
        int r=nu+1; size_t n=r*(nv+1); vertices.resize(n);scr.resize(n);
        for(int j=0;j<=nv;j++) for(int i=0;i<=nu;i++) {
            vertices[j*r+i]=fn(float(i)/nu,float(j)/nv);
        }
        if(automatic&&!flat){
            for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++){
                int b=j*r;
                V dx=vertices[b+(i<nu?i+1:cyclic?1:i)].p-vertices[b+(i>0?i-1:cyclic?nu-1:i)].p;
                V dy=vertices[(j<nv?j+1:j)*r+i].p-vertices[(j>0?j-1:j)*r+i].p;
                vertices[b+i].n=unit(cross(dx,dy));
            }
        }
        project<false>(nu,nv,m,flat);
        if(S&&casts)project<true>(nu,nv,m,flat);
    }
    inline float surround(int x,int y,float z,V n,float radius) const{
        // A horizon estimate from nearby points, in view coordinates.
        const float scale=camera.span*z/(camera.focus*W);
        V local{dot(camera.right,n),-dot(camera.up,n),dot(camera.dir,n)};
        float occ=0;
        static constexpr float taps[12][2]={{.066f,.05f},{-.118f,.03f},{.08f,-.18f},{.21f,.159f},{-.23f,-.188f},{.36f,-.167f},{-.309f,.311f},{.066f,.523f},{-.59f,.099f},{.293f,-.688f},{-.625f,-.562f},{.86f,.48f}};
        for(const auto &tap:taps){
            int dx=int(tap[0]*radius/scale),dy=int(tap[1]*radius/scale);
            if(unsigned(x+dx)>=unsigned(W)||unsigned(y+dy)>=unsigned(H)) continue;
            float dz=g[(y+dy)*W+x+dx].z-z;
            if(fabsf(dz)>=radius) continue;
            V vec(dx*scale,dy*scale,dz);
            float dist=len(vec);
            occ+=sat(dot(local,vec)/(dist+.001f)-.063f)*sat(1-dist/radius);
        }
        return sat(1.f-occ*.34f);
    }
    inline float lit(V p,float rad,float bias=.006f)const{
        V q=key.project(p,S,S);
        if(q.x<rad+1 || q.y<rad+1 || q.x>=S-1-rad || q.y>=S-1-rad)return 1;
        float v=0;
        static constexpr float offsets[8][2]={{.04f,.21f},{.42f,-.47f},{-.59f,-.32f},{-.69f,.57f},{.7f,.49f},{-.03f,-.9f},{.14f,.93f},{.95f,-.19f}};
        for(auto &d:offsets){
            int x=int(q.x+rad*d[0]),y=int(q.y+rad*d[1]);
            v+=shadow[y*S+x]>=q.z-bias;
        }
        return v*.125f;
    }
};
struct Film {
    int w,h;
    vector<V> rgb,atmosphere;
    vector<float> coc;
    float bloom=.14f,grain=.0021f,vignette=.2f,exposure=1.f,limit=22.f;
    int pupil=32;
    V shutter;
    array<int,3> onlyMotion{};
    void movement(const Set& s){
        int ss=s.W/w;
        auto moving=[&](int x,int y){
            int m=s.g[(ss*y)*s.W+x*ss].m;
            return m==onlyMotion[0]||m==onlyMotion[1]||m==onlyMotion[2];
        };
        vector<V> a(rgb);
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            int k=y*w+x;
            V sum=rgb[k];
            bool m=moving(x,y);
            for(int i=-4;i<=4;i++)if(i){
                int xx=clamp(int(x+.5f+shutter.x*i*.125f),0,w-1),yy=clamp(int(y+.5f+shutter.y*i*.125f),0,h-1);
                sum+=(m||moving(xx,yy))?rgb[yy*w+xx]:rgb[k];
            }
            a[k]=sum*(1.f/9.f);
        }
        rgb.swap(a);
    }
    Film(int width,int height):w(width),h(height),rgb(w*h),coc(w*h,0){}
    void lens(){
        // Pre-filtered disk integration in a sparse pupil. Depth gates avoid bleeding across the focused plane.
        vector<V> out(rgb);
        vector<V> points;
        for(int i=0;i<pupil;i++){
            float theta=2.399963f*i;float r=sqrtf((i+.3f)/pupil);
            points.emplace_back(cosf(theta)*r,sinf(theta)*r,r);
        }
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            int index=y*w+x; float radius=min(fabsf(coc[index]),limit);
            if(radius<.54f)continue;
            float sum=1;V c=rgb[index];
            for(V v:points){
                int xx=clamp(int(x+.5f+radius*v.x),0,w-1),yy=clamp(int(y+.5f+radius*v.y),0,h-1);
                int s=yy*w+xx;
                float ww=(coc[index]<0)?1.f:sat((fabsf(coc[s])-v.z*radius)+1);
                c+=rgb[s]*ww;sum+=ww;
            }
            out[index]=c/sum;
        }
        rgb.swap(out);
    }
    void finish(){
        if(bloom>0){
            const int d=5;
            int u=(w+d-1)/d,v=(h+d-1)/d;
            vector<V> small(u*v),aux(u*v);
            for(int y=0;y<h;y++) for(int x=0;x<w;x++){
                V a=rgb[y*w+x];
                small[y/d*u+x/d]+=max0(a-V(.33f))*(1.f/(d*d));
            }
            for(int pass=0;pass<3;pass++){
                for(int y=0;y<v;y++)for(int x=0;x<u;x++){
                    V acc;
                    for(int j=-3;j<4;j++)acc+=small[y*u+clamp(x+j,0,u-1)];
                    aux[y*u+x]=acc*(1.f/7);
                }
                for(int y=0;y<v;y++)for(int x=0;x<u;x++){
                    V acc;
                    for(int j=-3;j<4;j++)acc+=aux[clamp(y+j,0,v-1)*u+x];
                    small[y*u+x]=acc*(1.f/7);
                }
            }
            for(int y=0;y<h;y++) for(int x=0;x<w;x++){
                float fx=max(0.f,(x+.5f)/d-.5f),fy=max(0.f,(y+.5f)/d-.5f);
                int a=int(fx),b=int(fy); int p=min(u-1,a+1),q=min(v-1,b+1);
                rgb[y*w+x]+=mix(mix(small[b*u+a],small[b*u+p],fx-a),mix(small[q*u+a],small[q*u+p],fx-a),fy-b)*bloom;
            }
        }
        vector<uint8_t> raw(w*h*3);
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            int i=y*w+x;
            float vig=1-vignette*(sq(x*2.f/w-1)+sq(y*2.f/h-1))*.57f;
            V c=max0(rgb[i])*(exposure*vig);
            float grainv=grain*(randn(i)-.5f);
            auto encode=[&](float v){
                float a=(v*(2.51f*v+.03f))/(v*(2.43f*v+.59f)+.14f);
                float s=(a>.0031308f)?1.055f*powf(a,1.f/2.4f)-.055f:12.92f*a;
                return uint8_t(255*sat(s+grainv)+.5f);
            };
            raw[i*3]=encode(c.x);raw[i*3+1]=encode(c.y);raw[i*3+2]=encode(c.z);
        }
        fwrite(raw.data(),1,raw.size(),stdout);
    }
};
template<typename Shade>
void photograph(const Set &set,Film &film,Shade shade,float focusShift=0,const Set *layer=nullptr){
    const Lens &c=set.camera;
    float f=c.focus+focusShift;
    int ss=set.W/film.w;
    for(int y=0;y<film.h;y++)for(int x=0;x<film.w;x++){
        V col;
        float z=1e5f;
        for(int j=0;j<ss;j++)for(int i=0;i<ss;i++){
            int a=x*ss+i,b=y*ss+j;
            const Hit& hit=set.g[b*set.W+a];
            V ray=c.ray((a+.5f)/set.W-.5f,(.5f*set.H-b-.5f)/set.W);
            col+=shade(hit,ray);z=min(z,hit.z);
            if(layer) {
                const Hit& film=layer->g[b*set.W+a];
                if(film.q.x>0)z=min(z,film.z);
            }
        }
        int k=y*film.w+x;
        film.rgb[k]=col*(1.f/(ss*ss));
        film.coc[k]=c.aperture*film.w*(z-f)/z;
    }
    if(len(film.shutter)>.97f)film.movement(set);
    film.lens();
    if(film.atmosphere.size()==film.rgb.size())for(size_t k=0;k<film.rgb.size();k++)film.rgb[k]+=film.atmosphere[k];
    film.finish();
}
