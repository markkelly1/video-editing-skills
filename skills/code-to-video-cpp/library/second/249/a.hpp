#pragma once
#include "reach.hpp"

namespace harbour {
// Sunbreak::paint and mirror path from 27a. No screen texture or sample pixels.
struct Sunbreak{
    Stage& s;
    V sun=unit(V(-.68f,1.f,.47f));
    vector<V> mirror;
    vector<V> brush;
    struct Print{V p;float age,force;};
    vector<Print> rings;
    Drift d;
    Scull oar;
    float t,day;
    Sunbreak(Stage& s):s(s),d(s.t),oar(d),t(s.t),day(S(.547f,.727f,s.t)){
        for(int i=0;i<18;i++){
            float onset=.247f+i*.04f,age=t-onset;
            Scull q{Drift(onset)};
            if(age<0||age>.39f)continue;
            rings.push_back({q.touch(),age,q.force()*(.034f+.966f*S(.701f,.517f,onset))});
        }
    }
    float patch(V p){
        float x=p.x+.68f*p.y,z=p.z-.47f*p.y;
        float shade=.71f*n2(1.6f*x,1.69f*z)+.24f*n2(5*x,5*z)+.14f*n2(11*x,11*z);
        return S(-.52f,.25f,shade+.42f-.11f*abs(x));
    }
    float reveal(V p){
        return S(-1.16f,1.25f,day*9.f-5.5f+.75f*p.x+.83f*p.z+.28f*p.y);
    }
    V dry(Surface a){
        V p=a.p,n=a.n,v=a.view;
        int m=a.mat;
        V goldDust={255,222,136};
        if(m==SKY){
            float x=p.x*.078f,y=p.y*.124f;
            float light=g(x,.21f,.63f);
            V air=mix(rgb(0xffecbc),rgb(0x57b4e3),S(-.29f,1.32f,y));
            float cloud=fb(x*2.2f+.041f*t,y*4.26f)+.24f*g(y,.35f,.23f);
            air=mix(air,mix(rgb(0xecd1ce),rgb(0xffffdd),S(-.2f,.58f,cloud)),S(-.11f,.36f,cloud));
            return mix(air,ivory,.43f*light)+gray(13.f*light);
        }
        float up=n.y*.5f+.5f,ndl=dot(n,sun),rim=sq(1-pos(dot(n,v)));
        if(m==BANK||m==ROOF||m==POPLAR){
            float light=S(-.42f,.84f,ndl);
            V z=a.c*(.63f+.41f*light)+goldDust*(.135f*light);
            return mix(z,rgb(0xc5cede),m==BANK?.31f:m==POPLAR?.17f:.215f);
        }
        if(m==SAIL||m==FLAG)return a.c*(.81f+.21f*up)+V(38,11,2);
        float lit=reveal(p),vis=s.visibility(p,.016f);
        float dapple=patch(p);
        float film=S(-.24f,.65f,ndl);
        if(m==IVY||m==LILY)film=.17f+.83f*abs(ndl);
        float direct=lit*vis*film*(.28f+.72f*dapple);
        float bright=pos(ndl)*lit*vis;
        float diffusion=sat(direct*1.08f+bright*.11f);
        float c=lum(a.c)/255.f;
        V cool=a.c*V(.493f,.575f,.814f)+V(24,29,51)*(.18f+c*.78f);
        cool*=.81f+.23f*up;
        V warm=a.c*V(1.09f,.98f,.844f)+V(36,27,8)*(.48f+c*.55f);
        V res=mix(cool,warm,diffusion);
        if(m==CANOPY||m==FRINGE){
            res=mix(res,a.c,.51f+.24f*up);
            res+=V(49,36,12)*(.26f+.67f*lit*vis)*(.71f+.29f*up);
            res=chroma(res,1.12f);
        }
        if(m==POLE||m==BLADE||m==TRIM||m==BOARD||m==BRASS||m==TIMBER){
            res=mix(res,a.c,.23f+.11f*up);
            float shine=powf(pos(dot(n,unit(sun+v))),m==BRASS?12.f:21.f);
            res+=V(138,121,91)*shine*vis*lit;
            if(m==BRASS)res+=goldDust*(.134f+.25f*bright);
            if(m==POLE||m==BLADE)res+=V(24,12,7)*(.44f+.56f*up);
        }
        if(m==BOARD&&p.y>.14f)res+=V(38,27,11)*up;
        if(m==PAINT)res+=V(9,12,13)+V(19,14,9)*lit*vis;
        if(m==STONE||m==SOFFIT){
            float x=p.x*2.4f,y=p.y*3.73f+p.z;
            float stain=fb(x,y);
            res+=V(26,24,33)*stain;
            if(m==SOFFIT)res=res*V(.78f,.81f,.91f)+V(-3,1,14)+V(18,23,27)*sn(31*p.z+7*fabsf(p.x)+9*t)*lit;
            if(m==STONE)res+=V(22,18,17)*(.24f+.63f*up)+V(16,11,4)*lit;
        }
        if(m==IVY||m==LILY)res+=goldDust*(.13f*vis*sat(ndl+.44f))+.043f*V(14,112,74);
        if(m==FLOWER)res=mix(res,a.c,.26f+.32f*lit);
        if(m==SPRAY)res=mix(res,a.c,.63f)+V(41,48,39)*(up+.6f*lit);
        res+=V(114,91,46)*rim*lit*S(-.37f,.42f,ndl)*vis;
        float haze=S(-2.f,-16.f,p.z);
        return mix(res,rgb(0xd3d7e9),haze*.36f);
    }

    V reflection(Surface a,float x,float y,int pixel){
        V p=a.p;
        float u=s.w/1024.f;
        float swell=n2(p.x*3.12f+.94f*t,p.z*13.4f-5.5f*t);
        float swell2=n2(p.x*8.5f-1.83f*t,p.z*30.1f+9*t);
        float wave=.91f*swell+.39f*swell2;
        float k=0,glare=0,contact=0,lateral=0;
        V tangent;float energy=0,cutLight=0;
        if(p.z>.4f&&p.z<4.8f){
            for(auto& f:rings){
                V r=p-f.p;
                float q=dot(r,r),h=.016f+5.1f*f.age;
                if(q>sq(h+.21f))continue;
                float distance=sqrt(q),a=distance-h+.019f*swell;
                float ripple=g(a,0,.138f)*S(.309f,.005f,f.age)*f.force;
                float wriggle=a+.015f*swell2;
                float crest=g(wriggle,.019f,.024f)-.56f*g(wriggle,-.021f,.029f);
                cutLight+=crest*S(.32f,.024f,f.age)*f.force;
                if(ripple>energy){
                    energy=ripple;
                    tangent=unit(V(r.z,0,-r.x));
                }
                float ring=ripple*sn(a*55);
                k+=ring;
                lateral+=ring*(r.x/max(distance,.01f));
                glare+=ripple;
            }
            contact=g(len(oar.touch()-p),0,.142f)*oar.force();
        }
        if(energy>.0045f){
            V d=s.cam.screen(p+tangent*.051f)-s.cam.screen(p);
            float a=atan2f(d.y,d.x);
            if(a>pi*.5f)a-=pi;
            if(a< -pi*.5f)a+=pi;
            brush[pixel]={sat(energy*1.82f),sn(2*a),sat(glare*1.25f)};
        }
        V boat=d.f.inverse(p);
        float abaft=1.9f-boat.x,edge=abs(boat.z)-.38f-.23f*abaft;
        float wake=S(.12f,.64f,abaft)*S(6.7f,.72f,abaft)*g(edge,0,.361f);
        float wl=1-(sheer(boat.x)-boat.y)/.57f;
        float cut=abs(boat.z)-breadth(boat.x)*sqrt(pos(.11f+.95f*wl-.06f*wl*wl));
        float eddy=S(2.03f,1.53f,abs(boat.x))*g(cut,.176f,.094f);
        k+=wake*.37f*sn(edge*38-23*t)+eddy*.43f*sn(cut*48+13*t);
        // Break the painted mirror sideways and then vertically through each ring.
        float shift=1.12f+.43f*S(.31f,3.24f,p.z);
        float offsetX=shift*(5.6f*swell+3.4f*swell2)+17.f*lateral+8.f*k;
        float offsetY=shift*(10.1f*swell+4.f*swell2)+31.f*k;
        V r=sample(mirror,s.w,s.h,x+offsetX*u,y+offsetY*u);
        float lit=reveal(p),dapple=patch(p);
        float shade=s.visibility(p,.018f)*lit*dapple;
        float red=S(38.f,130.f,r.x-r.y);
        V pool=mix(rgb(0x295084),rgb(0x43acb4),.47f+.49f*wave+.19f*lit);
        float base=.309f+.125f*swell+.073f*lit;
        V water=mix(r*V(.927f,.949f,.993f),pool,base*(1-.67f*red));
        water+=V(14,8,10)*swell;
        water+=V(21,18,5)*shade+V(51,58,48)*(glare+eddy*.51f+wake*.28f)*(.49f+.56f*k);
        water+=V(129,139,112)*cutLight*(.69f+.44f*swell);
        water+=V(81,105,91)*eddy*S(.12f,.52f,wave);
        float shine=S(.39f,.81f,wave+.17f*k)*(.11f+.87f*shade);
        float glint=shine*g(p.x,.42f-.54f*p.z,1.35f);
        water+=(V(107,81,54)*shine+V(106,81,58)*glint)*(1-.76f*red);
        float weight=S(2.04f,1.85f,abs(boat.x))*S(.24f,.012f,cut);
        return mix(water,navy*.78f,.81f*sat(weight+contact));
    }
    void spray(){
        R rng{517};
        for(int j=0;j<94;j++){
            float born=rng(.269f,.64f),age=6*(t-born);
            Scull from{Drift(born)};
            V p=from.touch();
            float a=rng(0,tau),v=rng(.33f,1.47f)*(.4f+.58f*from.force());
            float y=age*v-4.9f*age*age;
            if(y>0)p+=orient(a,y,age*rng(.241f,.92f));
            else p.y=-.18f;
            float rad=rng(.004f,.022f);
            orb(s,p,{rad,rad*(.8f+v*.6f),rad},mix(zinc,ivory,rng()),SPRAY,6);
        }
    }
    void underpaint(){
        View lens=s.cam;
        s.cam.f.p.y*=-1;s.cam.f.x.y*=-1;s.cam.f.y.y*=-1;s.cam.f.z.y*=-1;
        s.raster<true>();s.raster<false>();mirror.resize(s.W*s.H);
        for(int i=0;i<int(s.hits.size());i++){
            auto h=s.hits[i];mirror[i]=h.t<0?rgb(0xffecd1):dry(s.surface(h));
        }
        s.cam=lens;
        s.grid(44,80,RIVER,[&](float u,float v){return Point({(u-.5f)*30,0,-25.f+30.8f*v},zinc,u,v);});
        s.raster<false>();s.color.resize(s.W*s.H);brush.resize(s.W*s.H);
        for(int i=0;i<int(s.hits.size());i++){
            auto h=s.hits[i];if(h.t<0){s.color[i]=rgb(0xbde3e8);continue;}
            Surface a=s.surface(h);
            s.color[i]=a.mat==RIVER?reflection(a,i%s.w,i/s.w,i):dry(a);
        }
    }
    void paint(){
        vector<Mark> marks;marks.reserve(120000);
        auto wash=s.blur(s.color,clamp(s.w/390,1,4));
        for(int i=0;i<int(wash.size());i++)s.color[i]=mix(s.color[i],wash[i],.39f);
        scatter(s,[&](int i,int m,V A,V e,V f,float area,float px){
            bool wet=m==RIVER,fine=m==BRASS||m==TRIM||m==FRINGE||m==POLE||m==SPRAY||m==BLADE;
            float size=fine?.38f:m==CANOPY?.59f:m==BOARD||m==TIMBER||m==FLOWER?.56f:m==PAINT?.69f:m==SKY?1.47f:wet?1.01f:m>=BANK?.84f:1;
            float count=area/(sq(size)*16.21f);
            V tangent=f;
            if(m==IVY||m==PAINT||m==STONE||m==TIMBER)tangent=e;
            float angle=atan2f(tangent.y,tangent.x);
            seeds(s,i,A,e,f,count,[&](int id,float opacity,V p,Hit h){
                float k=noise(id,20);
                float wide=size*(.68f+noise(id,21)*.78f)*px;
                float l=(4.16f+noise(id,25)*4.42f)*wide,w=(1.15f+noise(id,27)*1.89f)*wide;
                float a=angle+randpm(id,18)*.42f;
                if(m==IVY||m==FLOWER)a=angle+.79f*randpm(id,7);
                if(wet){
                    a=.047f*randpm(id,6)+.014f;l*=1.63f;w*=.69f;
                    V how=sample(brush,s.W,s.H,p.x-.5f,p.y-.5f);
                    a+=how.x*(.452f*how.y+.074f*randpm(id,89));
                    l*=1-.43f*how.x;
                    w*=1-.34f*how.x;
                }
                if(m==SKY||m==BANK)a=.23f*sn(.018f*p.x)+.23f*randpm(id,32);
                if(fine){l*=.79f;w*=.84f;}
                Surface surf=s.surface(h);
                V pigment=wet?sample(s.color,s.W,s.H,p.x-.5f,p.y-.5f):dry(surf);
                float value=lum(pigment);
                float broken=(fine?.31f:m==CANOPY?.51f:m==SKY?.72f:(m==BOARD||m==TIMBER||m==PAINT)?.66f:1.f);
                V lit=rgb(0xffe883),shade=rgb(0x8990e0);
                if(m==IVY||m==LILY||m==POPLAR){lit=rgb(0xd9e859);shade=rgb(0x286b86);}
                if(m==PAINT||m==SKY){lit=rgb(0xffdfa4);shade=rgb(0xb392df);}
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
        vector<int> order(512,-1),next(marks.size());
        for(int i=0;i<(int)marks.size();i++){
            auto &b=marks[i];int k=clamp(int(373-16.f*b.length*1024/s.w+noise(b.seed,5)*155),0,511);
            next[i]=order[k];order[k]=i;
        }
        for(int k:order)for(int i=k;i!=-1;i=next[i])filbert(s,marks[i]);
    }
};
void run(Stage&s){
    Sunbreak a(s);
    s.cam=View(s.W,s.H,a.d.eye,a.d.aim,.965f);
    s.shadows(1280,a.sun*29,Y*.52f,3.08f);
    wherry(s,a.d);brolly(s,a.d);a.oar.draw(s);a.spray();
    bridge(s);ivy(s);lilies(s);reach(s);
    a.underpaint();if(!s.control)a.paint();
    bloom(s,.085f,216,8.8f);
}
}
