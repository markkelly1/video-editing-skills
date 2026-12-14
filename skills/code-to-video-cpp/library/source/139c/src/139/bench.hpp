#pragma once
#include "film.hpp"

struct Finish{
    V body, mirror;
    float gloss;
};
constexpr Finish
    nickel{{.139f,.15f,.169f},{.945f,.934f,.93f},.71f},
    pewter{{.194f,.187f,.179f},{.80f,.806f,.82f},.52f},
    solder{{.139f,.152f,.173f},{.926f,.901f,.879f},.946f},
    gold{{.271f,.155f,.056f},{1.f,.761f,.327f},.83f},
    lacquer{{.106f,.523f,.371f},{.184f,.309f,.215f},.428f},
    molded{{.101f,.119f,.139f},{.069f,.078f,.09f},.251f},
    soot{{.029f,.042f,.054f},{.127f,.132f,.133f},.695f},
    ceramic{{.808f,.832f,.787f},{.215f,.213f,.202f},.34f},
    ochre{{.593f,.332f,.169f},{.181f,.144f,.116f},.43f},
    crimson{{.858f,.041f,.028f},{.242f,.153f,.161f},.65f},
    resin{{.474f,.224f,.063f},{.506f,.478f,.447f},.727f},
    hole{{.012f,.014f,.023f},{.007f,.016f,.022f},.434f};
const V ivory{.848f,.885f,.819f},ember{1.f,.351f,.049f},spark{1.f,.684f,.18f};
struct Axis{
    V p,x=X,z=Z;
    V point(float u,float v,float w)const{return p+x*u+Y*v+z*w;}
    Axis move(float u,float v,float w)const{return {point(u,v,w),x,z};}
    Axis twist(float theta)const{return {p,x*cosf(theta)+z*sinf(theta),z*cosf(theta)-x*sinf(theta)};}
};
struct Light{V p,c;float radius;};
struct Rim{float r,y,nr,ny;};

struct Board{
    Film& f;
    float t;
    float focus=10,aperture=.291f;
    static constexpr int per=44,bx=40*per,bz=28*per;
    vector<float> shadeMap;
    vector<Light> lamps;
    Board(Film& film,float time):f(film),t(time),shadeMap(bx*bz,1.f){}
    bool visible(V p,float radius=2)const{
        auto a=f.project(p);
        if(a.q<=0.f)return false;
        float k=1.83f*a.q*f.cam.fx*radius;
        return a.x>=-k&&a.y>=-k&&a.x<f.W+k&&a.y<f.H+k;
    }
    void shadow(Axis a,float x,float z,float depth,float softness){
        float m=max(x,z)+2.83f*softness;
        int i0=max(0,int((a.p.x-m)*per+bx*.5f)),i1=min(bx-1,int((a.p.x+m)*per+bx*.5f));
        int j0=max(0,int((a.p.z-m)*per+bz*.5f)),j1=min(bz-1,int((a.p.z+m)*per+bz*.5f));
        for(int j=j0;j<=j1;j++)for(int i=i0;i<=i1;i++){
            V p={float(i-bx/2)/per-a.p.x,0,float(j-bz/2)/per-a.p.z};
            float rx=max(0.f,abs(dot(p,a.x))-x),rz=max(0.f,abs(dot(p,a.z))-z);
            shadeMap[j*bx+i]*=1.f-depth*expf(-(rx*rx+rz*rz)/(softness*softness));
        }
    }
    float ao(V p)const{
        float x=p.x*per+bx*.5f,z=p.z*per+bz*.5f;
        if(x<0||z<0||x>=bx-1||z>=bz-1)return 1;
        int i=x,j=z;const float* a=&shadeMap[bx*j+i];
        return mix(mix(a[0],a[1],x-i),mix(a[bx],a[bx+1],x-i),z-j);
    }
    V lamp(V p)const{
        V c;
        for(auto l:lamps){
            V d=p-l.p;
            float q=len2(d)/sq(l.radius);
            c+=l.c*(1.f/(1.f+q+q*q*.26f));
        }
        return c;
    }
    // Large soft boxes, a black flag, a warm rim and the green return off the board.
    V reflect(V r, float polish)const{
        float k=1.f-polish;
        float t=r.x*.707f+r.z*.707f;
        float a=s(.178f+.422f*k,.122f,abs(t+.32f))*s(-.043f,.17f,r.y);
        float b=s(.145f+.281f*k,.071f,abs(r.z+.31f))*s(-.11f,.38f,r.y)*s(.05f,.46f,r.x);
        float c=s(.131f+.277f*k,.054f,abs(r.y-.227f))*s(.27f,.731f,r.z);
        float d=s(.128f+.256f*k,.027f,abs(r.x-.892f))*s(.13f,.85f,r.y+.51f);
        float flag=s(.412f,.161f,abs(r.x+.637f))*s(.151f,.71f,r.y);
        V env=mix(V(.028f,.128f,.096f),V(.197f,.232f,.305f),s(-.5f,.68f,r.y));
        env+=V(.127f,.171f,.18f)*s(-.262f,-.611f,r.y);
        env+=V(1.24f,1.331f,1.489f)*a+V(.914f,1.18f,1.281f)*b;
        env+=V(1.38f,1.191f,.784f)*c+V(.861f,.779f,.616f)*d;
        return env*(1.f-.916f*flag);
    }
    V coat(V p,V n,Finish m,V emit={})const{
        V v=norm(f.cam.eye-p);
        float facing=sat(dot(n,v));
        V ref=n*(2.f*facing)-v;
        float diffuse=.293f+.687f*sat(dot(n,V(-.506f,.765f,.39f)))+.219f*sat(dot(n,V(.53f,.442f,-.724f)));
        float fresnel=quart(1-float(facing));
        V c=m.body*diffuse+reflect(ref,m.gloss)*(m.mirror+white*(.186f*fresnel));
        if(p.y<.321f)c*=.584f+.416f*s(0.f,.321f,p.y);
        c+=lamp(p)*(m.body*.27f+m.mirror*.472f+white*.057f);
        return c+emit;
    }
    RayVertex finish(V p,V n,Finish m,V emit={})const{return {p,coat(p,n,m,emit)};}
    void turn(Axis a,vector<Rim> profile,Finish m,V emit={},int n=64){
        f.mesh(n,(int)profile.size()-1,[&](float u,float v){
            auto r=profile[int(v*(profile.size()-1)+.5f)];
            V d=a.x*cosf(u*tau)+a.z*sinf(u*tau);
            V p=a.p+d*r.r+Y*r.y,N=d*r.nr+Y*r.ny;
            return finish(p,norm(N),m,emit);
        });
    }
    void cylinder(Axis a,float radius,float height,float bevel,Finish m,V emit={},int n=64){
        float b=min({bevel,radius*.94f,height*.47f});
        turn(a,{{0,0,0,-1},{radius-b,0,0,-1},{radius,.6f*b,1,-.3f},
                {radius,height-b,1,0},{radius-.29f*b,height-.29f*b,.707f,.707f},
                {radius-b,height,0,1},{0,height,0,1}},m,emit,n);
    }
    void shell(Axis a,float ex,float ez,float height,float radius,float bevel,Finish m,V emit={},int n=6,float taper=0){
        float r=min({radius,ex*.994f,ez*.994f});
        float b=min({bevel,height*.49f,r*.969f});
        constexpr int rings=8;
        float py[rings]={0,.293f*b,b,.51f*height,height-b,height-.293f*b,height,height};
        float inset[rings]={b,.293f*b,0,0,0,.293f*b,b,0};
        float angle[rings]={-.5f*pi,-.25f*pi,0,0,0,.25f*pi,.5f*pi,.5f*pi};
        f.mesh(4*(n+1),rings-1,[&](float u,float v){
            int i=int(u*((n+1)*4)+.5f)%((n+1)*4),j=int(v*(rings-1)+.5f);
            int corner=i/(n+1);
            float azimuth=(corner+(i%(n+1))/float(n))*pi*.5f;
            float x=cosf(azimuth),z=sinf(azimuth);
            float extent=r-inset[j];
            float trim=taper*abs(py[j]/height-.51f)*2;
            float dx=(corner==0||corner==3?1:-1)*(ex-r-trim)+x*extent;
            float dz=(corner<2?1:-1)*(ez-r-trim)+z*extent;
            if(j==rings-1)dx=dz=0;
            V p=a.point(dx,py[j],dz);
            V N=(a.x*x+a.z*z)*cosf(angle[j])+Y*sinf(angle[j]);
            return finish(p,N,m,emit);
        });
    }
    // Narrow rounded lettering printed on the board or etched into a package.
    static const char* glyph(char c){
        switch(c){
            case '0':return "6999996";case '1':return "2622227";
            case '2':return "691248f";case '3':return "e11611e";
            case '4':return "1359f11";case '5':return "f88e11e";
            case '6':return "688e996";case '7':return "f112244";
            case '8':return "6996996";case '9':return "6997116";
            case 'C':return "7888887";case 'D':return "e99999e";
            case 'F':return "f88e888";case 'L':return "888888f";
            case 'Q':return "6999b97";case 'R':return "e99ea99";
            case 'S':return "788611e";case 'U':return "9999996";
            case 'W':return "9999ff9";case 'X':return "9966699";
        }
        return "0000000";
    }
    void ink(Axis a,const char* code,float size,V shade=ivory){
        int len=0;for(auto c=code;*c;c++)len++;
        float k=size/7.f;
        for(int letter=0;letter<len;letter++){
            auto rows=glyph(code[letter]);
            for(int v=0;v<7;v++){
                int mask=rows[v]<'a'?rows[v]-'0':rows[v]-'a'+10;
                for(int u=0;u<4;u++)if(mask&(8>>u)){
                    float x=(letter*5.f-2.5f*len+u+.5f)*k,z=(2.5f-v)*k;
                    V p=a.point(x,0,z);
                    f.quad({p,shade},{p+a.x*k,shade},{p+(a.x+a.z)*k,shade},{p+a.z*k,shade});
                }
            }
        }
    }
    void floor(){
        for(int j=0;j<f.H;j++)for(int i=0;i<f.W;i++){
            auto& pix=f.pix[j*f.W+i];
            if(pix.q>0)continue;
            V d=f.cam.ray(i+.5f,j+.5f);
            float q=-d.y/f.cam.eye.y;
            if(q<.002f){pix.c={.016f,.035f,.048f};continue;}
            V p=f.cam.eye+d/q;
            float x=p.x,z=p.z;
            float v=n2(52*x,52*z)-.5f;
            float weave=(wave(x*62.33f)*wave(z*62.33f)-.25f)*.032f;
            V mask=V(.016f,.211f,.148f)*(.94f+.221f*v+weave+.069f*n2(x*2,z*2));
            V refl=reflect(norm(V(d.x,-d.y,d.z)),.295f);
            pix.c=(mask+refl*V(.057f,.116f,.139f)*(.93f+.32f*v))*ao(p)+lamp(p)*.318f;
            pix.q=q;
        }
    }
};
