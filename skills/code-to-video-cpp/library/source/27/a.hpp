#pragma once
#include "quai.hpp"
#include "paint.hpp"
namespace waltz {
struct Sunbreak{
    Stage&s;
    V sun=unit(V(-.53f,.84f,-.56f));
    vector<V> mirror;
    struct Foot{V p;float age;};
    vector<Foot> rings;
    Frame feet[4];
    float t,day;
    Sunbreak(Stage& s):s(s),t(s.t),day(S(.075f,.419f,s.t)){
        int index=0;
        for(int k:{-1,1})for(int side:{-1,1})feet[index++]=step(t,k,side);
        for(int j=int(t*13)-3;j<=min(12.f,t*13);j++)for(int k:{-1,1}){
            float f=j/13.f;int side=k*(j%2?-1:1);
            Frame plant=sole(k,side,f+.5f/13);
            if(k==1&&side>0&&dip(f)>.3f)continue;
            rings.push_back({plant(0,0,.058f),t-f});
        }
    }
    float patch(V p){
        float x=p.x+.63f*p.y,z=p.z+.67f*p.y;
        float shade=.71f*n2(1.6f*x,1.69f*z)+.24f*n2(5*x,5*z)+.14f*n2(11*x,11*z);
        return S(-.31f,.27f,shade+.45f-.39f*abs(x*.58f)+.28f*g(x,0,1.1f));
    }
    float reveal(V p){
        return S(-.7f,1.04f,day*6.4f-2.7f-p.x-.33f*p.z+.16f*p.y);
    }
    V dry(Surface a){
        V p=a.p,n=a.n,v=a.view;
        int m=a.mat;
        V goldDust={255,222,136};
        if(m==SKY){
            float x=p.x*.074f,y=p.y*.082f;
            float light=g(x,-1.16f,1.18f);
            V air=mix(rgb(0xffecbc),rgb(0x64bce6),S(-.39f,1.56f,y));
            float cloud=fb(x*2.2f+.041f*t,y*4.26f)+.24f*g(y,.35f,.23f);
            air=mix(air,mix(rgb(0xecd1ce),rgb(0xffffdd),S(-.2f,.58f,cloud)),S(-.11f,.36f,cloud));
            return mix(air,ivory,.43f*light)+gray(13.f*light);
        }
        float up=n.y*.5f+.5f,ndl=dot(n,sun),rim=sq(1-pos(dot(n,v)));
        if(m==BANK){
            float light=S(-.42f,.84f,ndl);
            return mix(a.c*(.7f+.36f*light),rgb(0xc2cbd8),.33f)+goldDust*(.123f*light);
        }
        if(m==SAIL)return a.c*(.89f+.14f*up)+V(22,12,4);
        if(m==LIGHT)return a.c*(.75f+.34f*up)+V(44,14,7);
        float lit=reveal(p),vis=s.visibility(p,.012f);
        float dapple=patch(p);
        if(m==LEAF||m==BARK)dapple=.84f;
        float film=S(-.24f,.65f,ndl);
        if(m==LEAF)film=.12f+.87f*abs(ndl);
        float direct=lit*vis*film*(.19f+.81f*dapple);
        float bright=pos(ndl)*lit*vis;
        float diffusion=sat(direct*1.08f+bright*.11f);
        float c=lum(a.c)/255.f;
        V cool=a.c*V(.506f,.558f,.794f)+V(25,29,39)*(.24f+c*.72f);
        cool*=.82f+.21f*up;
        V warm=a.c*V(1.07f,.96f,.812f)+V(31,24,9)*(.48f+c*.55f);
        V res=mix(cool,warm,diffusion);
        if(m==FEET||m==SKIN||m==HAIR||m==FINE||m==SILK||m==GOWN||m==STRAW||m==ROSE||m==WOOL){
            float glow=(.15f+.257f*lit)*(.35f+.65f*up);
            res=mix(res,a.c,glow);
            if(m==FEET)res+=V(35,21,14)*lit;
            if(m==SKIN)res+=V(36,20,11)*(.51f+.63f*lit);
            if(m==SKIN)res*=.84f+.15f*up+.146f*pos(dot(n,unit(V(-.44f,.47f,.73f))));
            if(m==GOWN||m==STRAW)res+=V(27,23,13)*lit*(.46f+.54f*up);
            if(m==STRAW)res+=V(21,14,5);
            if(m==GOWN)res+=V(14,11,5)*(patch(p*1.5f)-.72f);
            if(m==GOWN)res+=V(11,-3,9)*(.5f+.5f*sn(a.v*33));
            if(m==WOOL)res+=V(21,26,40)*(up-.27f);
            if(m==SILK||m==ROSE)res=chroma(res,1.24f);
        }
        if(m==LEAF)res+=goldDust*(.16f*vis*sat(ndl+.51f))+.035f*V(8,96,57);
        if(m==FLOWER||m==FALLING)res=mix(res,a.c,.26f+.32f*lit);
        res+=V(119,91,42)*rim*lit*S(-.37f,.42f,ndl)*vis;
        res+=V(9,1,-4)*pos(-n.y);
        float haze=S(-2.f,-16.f,p.z);
        return mix(res,rgb(0xd3d7e9),haze*.36f);
    }
    V reflection(Surface a,float x,float y){
        V p=a.p;
        bool river=a.mat==RIVER;
        float u=s.w/1024.f,age=s.t;
        float tiling=river?11.f:22.f;
        float swell=n2(p.x*5+.41f*age,p.z*tiling+age*4);
        float swell2=n2(p.x*10,p.z*tiling*2+7*age);
        float k=0,glare=0,contact=0;
        if(!river)for(auto& f:rings){
            float d=len(f.p-p),h=3.12f*f.age;
            contact+=S(.188f,.047f,d)*S(.147f,.019f,f.age);
            if(d>h+.12f)continue;
            float ripple=g(d,h,.144f)*S(.2f,0.f,f.age);
            k+=ripple*sn((d-h)*81);
            glare+=ripple;
        }
        float shift=river?1.52f:.4f;
        V r=sample(mirror,s.w,s.h,x+(shift*(8*swell+4*swell2)+11*k)*u,y+(shift*(17*swell+5*swell2)+24*k)*u);
        float lit=reveal(p),dapple=patch(p);
        if(river){
            r=mix(r,rgb(0x3086b7),.357f+.16f*swell);
            return r+V(94,83,44)*S(.38f,.78f,swell+swell2*.29f);
        }
        float row=p.z*3.63f;
        float stone=p.x*2.61f+floorf(row)*.5f;
        float crack=S(.36f,.49f,max(abs(frac(row)-.5f),abs(frac(stone)-.5f)));
        float shade=s.visibility(p,.018f)*lit*dapple;
        float warm=.18f+.74f*shade;
        V pavement=mix(rgb(0x606a9b),rgb(0xeabc83),warm)+gray(13*randpm(int(floorf(stone)),int(floorf(row)))-17*crack);
        float film=fb(p.x*1.45f,p.z*1.72f)*.56f+.68f*g(p.x,0,.95f)+.14f*swell;
        float wet=S(-.51f,.42f,film);
        V water=mix(pavement,r*V(.92f,.937f,.976f),.162f+.61f*wet)+V(14,8,10)*swell;
        water+=V(29,21,6)*shade+V(70,58,29)*glare*(.5f+.5f*k);
        float shine=S(.38f,.81f,swell+.27f*swell2)*(.23f+.75f*shade);
        float weight=0;
        if(abs(p.x)<1.3f&&abs(p.z)<1.2f)for(auto& foot:feet){
            V q=foot.inverse(p);
            float low=S(.084f,.013f,-q.y);
            float pressure=g(q.x,0,.081f)*S(-.099f,-.034f,q.z)*S(.229f,.132f,q.z);
            float pads=.86f+.16f*sn(74*q.z)+.12f*swell;
            weight=max(weight,pressure*low*pads);
        }
        V wetStone=(water+V(86,74,53)*shine)*(1-.35f*sat(contact));
        return mix(wetStone,rgb(0x41386c),.79f*sat(weight));
    }
    void underpaint(){
        View lens=s.cam;
        s.cam.f.p.y*=-1;s.cam.f.x.y*=-1;s.cam.f.y.y*=-1;s.cam.f.z.y*=-1;
        s.raster<true>();s.raster<false>();mirror.resize(s.W*s.H);
        for(int i=0;i<int(s.hits.size());i++){
            auto h=s.hits[i];mirror[i]=h.t<0?rgb(0xffecd1):dry(s.surface(h));
        }
        s.cam=lens;floor(s);s.raster<false>();s.color.resize(s.W*s.H);
        for(int i=0;i<int(s.hits.size());i++){
            auto h=s.hits[i];if(h.t<0){s.color[i]=rgb(0xbde3e8);continue;}
            Surface a=s.surface(h);
            s.color[i]=(a.mat==PAVING||a.mat==RIVER)?reflection(a,i%s.w,i/s.w):dry(a);
        }
    }
    void paint(){
        vector<Mark> marks;marks.reserve(120000);
        auto wash=s.blur(s.color,clamp(s.w/390,1,4));
        for(int i=0;i<int(wash.size());i++)s.color[i]=mix(s.color[i],wash[i],.39f);
        scatter(s,[&](int i,int m,V A,V e,V f,float area,float px){
            bool wet=m==PAVING||m==RIVER,face=m==FEET||m==SKIN||m==HAIR||m==FINE||m==ROSE;
            float size=face?.38f:(m==STRAW||m==SILK)?.52f:(m==WOOL||m==GOWN)?.72f:m==SKY?1.47f:wet?1.01f:m==BANK?.83f:1;
            float count=area/(sq(size)*16.21f);
            V tangent=f;
            if(m==WOOL||m==GOWN)tangent=f;
            if(m==BARK||m==LEAF)tangent=e;
            float angle=atan2f(tangent.y,tangent.x);
            seeds(s,i,A,e,f,count,[&](int id,float opacity,V p,Hit h){
                float k=noise(id,20);
                float wide=size*(.68f+noise(id,21)*.78f)*px;
                float l=(4.16f+noise(id,25)*4.42f)*wide,w=(1.15f+noise(id,27)*1.89f)*wide;
                float a=angle+randpm(id,18)*.42f;
                if(m==LEAF||m==FLOWER)a=angle+.79f*randpm(id,7);
                if(wet){a=.047f*randpm(id,6)+.014f;l*=1.63f;w*=.69f;}
                if(m==SKY||m==BANK)a=.23f*sn(.018f*p.x)+.23f*randpm(id,32);
                if(m==FINE){l*=.55f;w*=.79f;}
                if(m==FEET){l*=.63f;w*=.86f;}
                if(m==STRAW||m==SILK){l*=.79f;w*=.84f;a=atan2f(e.y,e.x)+.13f*randpm(id,8);}
                Surface surf=s.surface(h);
                V pigment=wet?sample(s.color,s.W,s.H,p.x-.5f,p.y-.5f):dry(surf);
                float value=lum(pigment);
                float broken=(face?.27f:m==WOOL?.51f:m==STRAW?.21f:m==SKY?.72f:1.f);
                V lit=rgb(0xffe883),shade=rgb(0x8990e0);
                if(m==LEAF){lit=rgb(0xd9e859);shade=rgb(0x286b86);}
                if(m==GOWN||m==SKY){lit=rgb(0xffdfa4);shade=rgb(0xb392df);}
                if(k<.19f)pigment=mix(pigment,shade,.296f*broken);
                else if(k>.86f)pigment=mix(pigment,lit,.37f*broken);
                else if(k>.752f)pigment=mix(pigment,rgb(0xff9791),.181f*broken);
                float light=randpm(id,30);
                pigment=chroma(pigment,1.17f)+V(27,26,20)*light*broken;
                if(wet&&k>.941f&&value>151)pigment+=V(78,62,37);
                marks.push_back({p,pigment,a,l,w,opacity*(.69f+.29f*noise(id,40)),randpm(id,41)*.49f,10.7f*broken,id,m});
            });
        });
        // Interleave primaries and flecks without reordering any two marks between frames.
        std::vector<int> order(512,-1),next(marks.size());
        for(int i=0;i<(int)marks.size();i++){
            auto &b=marks[i];int k=clamp(int(373-16.f*b.length*1024/s.w+noise(b.seed,5)*155),0,511);
            next[i]=order[k];order[k]=i;
        }
        for(int k:order)for(int i=k;i!=-1;i=next[i])filbert(s,marks[i]);
    }
};
void run(Stage&s){
    float t=s.t;
    V eye={-.42f+.73f*t,.589f+.412f*S(.04f,.94f,t),6.65f-1.72f*t};
    V aim=center(t)+Y*(.64f+.097f*S(.1f,.67f,t)-.142f*dip(t));
    s.cam=View(s.W,s.H,eye,aim,1.09f);
    Sunbreak a(s);s.shadows(1248,a.sun*26,Y*.83f,3.59f);
    dance(s);distance(s);lindens(s);tables(s);petals(s);rosebush(s,{-1.924f,0,1.69f},123);rosebush(s,{1.974f,0,1.92f},724);
    a.underpaint();if(!s.control)a.paint();
    bloom(s,.082f,216,8.8f);
}
}
