#pragma once
#include "horse.hpp"
namespace cavalry {
constexpr float spacing=271.f,R=spacing*3/tau,mid=102;
struct Seal {
    static constexpr int N=360;
    vector<V> depth;
    Seal(){
        Stage q(N,N,1,0,'A');
        q.def={};
        q.cam=View(N,N,{0,mid,7800},{0,mid,0},7800/spacing);
        Cavalier{q,0,true}.make();
        q.develop([&](Surface d,int x,int y){
            float h=3+pos(d.p.z)*.68f;
            return V(h,d.mat==CREAM?1.f:0.f,.6f+.4f*d.n.z);
        });
        depth=q.blur(q.color,1,1);
    }
    V sample(float x,float y)const{
        return sampleAt(depth,N,N,x*N/spacing+N*.5f-.5f,(mid-y)*N/spacing+N*.5f-.5f);
    }
};
struct Beach{
    Stage& s;
    float t,a,x,offset;
    static constexpr float first=-322;
    Beach(Stage& s):s(s),t(s.t),a(t/143),x(-218+5.68f*t-58*S(115,143,t)),offset(first-x){}
    void drum(){
        static Seal seal;
        V hub(x,R,0),brass=rgb(0xd97a36),wood=rgb(0xb04e24),iron=rgb(0x32484b);
        for(int k=0;k<3;k++){
            float base=(offset+k*spacing)/R;
            
            s.grid(142,134,WOOD,[&](float u,float v){
                float theta=base+(u-.5f)*tau/3,z=126-252*v;
                V imprint=seal.sample((u-.5f)*spacing,mid-z);
                
                float h=s.control?0:imprint.x;
                float rad=R-h+.28f*sn(77*u+3.2f*cs(8*v))*sn(7*v)*sn(pi*u);
                V c=mix(wood,deep,S(.01f,.58f,abs(u-.5f)));
                c=mix(c,rgb(0x351710),S(0,8,h)*.96f);
                
                return Point(hub+V(rad*sn(theta),-rad*cs(theta),z),c,(u+k)*spacing,z);
            });
        }
        if(x>first+spacing*2-95){
            int start=s.verts.size();
            {Local l(s,pose({-4,107},0,0,-.12f));Cavalier{s,0}.plume();}
            for(int i=start;i<(int)s.verts.size();i++){
                auto& v=s.verts[i];V p=v.p;
                float a=(first+spacing*2+p.x-x)/R;
                V radial(sn(a),-cs(a),0),tangent(cs(a),sn(a),0);
                v.p=hub+radial*(R-5+.65f*p.z)+Z*(mid-p.y);
                v.n=tangent*v.n.x-Z*v.n.y+radial*v.n.z;
                v.c=sun;
            }
        }
        for(float d:{-1.f,1.f}){
            for(int k=0;k<2;k++){
                float z=d*(126+(k?14:1));
                s.tube(84,9,METAL,k?brass:iron,[&](float u){return hub+polar(u*tau)*(R-3)+Z*z;},k?5.2f:6.5f);
            }
            s.grid(100,7,WOOD,wood,tau*R,R,[&](float u,float v){
                return hub+Z*(d*(136-3*v))+polar(u*tau+offset/R)*(v*R);
            },true);
            for(int j=0;j<12;j++){
                V e=polar(j*pi/6+offset/R);
                s.stick(hub+Z*d*139,hub+e*118+Z*d*139,3.4f,brass,METAL,7);
                s.egg(hub+e*108+Z*d*141,{5,5,6},brass,METAL,9,6);
            }
            for(float r:{28.f,91.f,101.f,119.f})
                s.tube(66,7,METAL,r<99?iron:brass,[&](float a){return hub+Z*d*137+polar(a*tau)*r;},r<99?6.f:3.f);
            s.egg(hub+Z*d*145,{36,36,19},iron,METAL);
            s.egg(hub+Z*d*161,{21,21,9},brass,METAL,9,6,pose({},0,0,offset/R));
        }
    }
    void rise(int k){
        float h=first+spacing*k,travel=x-h;
        if(travel< -140||travel>678)return;
        float up=S(154,257,travel),release=window(170,255,265,388,travel);
        int start=s.verts.size();
        Cavalier{s,release,k!=2}.make();
        // Uncurl sand still pinned along the tangent, then let the neck and pennant follow.
        for(int i=start;i<(int)s.verts.size();i++){
            auto& v=s.verts[i];V p=v.p;
            float contact=travel-p.x;
            float open=S(.06f,63,contact);
            float tilt=-pi*.5f*(1-up),drag=-.12f*sn(pi*up)*S(54,168,p.y);
            p=roll(p,drag);
            V r=pitch(p,tilt);
            float height=p.y*sn(up*pi*.5f)+v.p.z*(.66f+.34f*up)*cs(up*pi*.5f);
            r.y=mix(-2.f,height,open);
            r.z+=mid;
            v.p=r+X*h;
            v.n=unit(pitch(roll(v.n,drag),tilt));
            v.c=mix(v.c,sand,.33f*(1-up));
        }
        for(int i=0;i<87;i++){
            float u=lin(175+108*noise(i,2),270+147*noise(i,2),travel);
            if(u==0||u==1)continue;
            V p(h+107*randpm(i,k)+32*u,12+151*noise(i,14)*(1-u*u),mid+39*randpm(i,84)-125*sq(1-u));
            float r=(.6f+2.1f*noise(i,49))*sn(pi*u);
            s.egg(p,V(r,r*1.44f,r),sun,SAND,5,4);
        }
    }
    void strand(){
        s.grid(122,85,STONE,[&](float u,float v){
            float X=-1670+u*3440,Z=486-v*940;
            float y=tex(.018f*X,.017f*Z)*1.35f+sn(.028f*X+.17f*Z)*1.25f;
            y*=S(124,224,abs(Z));
            y+=4*sn(.013f*Z+.008f*X)*S(163,315,abs(Z));
            return Point({X,y-.4f,Z},sand,X,Z);
        });
        s.grid(165,78,WALL,[&](float u,float v){
            float x=-1241+u*4890,z=-239-(815+922*v)*v+41*sn(.011f*x+t*.027f);
            float y=-8+19*S(0,.07f,v)+5*sn(.073f*z+.006f*x+t*.13f);
            return Point({x,y,z},rgb(0x166b87),x,z);
        });
        s.grid(3,28,WALL,[&](float u,float v){
            float x=-3220+u*7350,y=-200+1720*v;
            return Point(V(x,y,-1870),sun,x,y);
        });
        for(int j=0;j<21;j++){
            float x=-667+170*j,z=-740-175*noise(j,14);
            float y=49+77*noise(j,25);
            s.grid(31,9,ARCH,[&](float u,float v){
                float dx=(u-.5f)*395;
                V P(x+dx,-27+y*v*powf(pos(sn(pi*u)),.49f),z+83*sn(u*3.4f)-67*v);
                P.y+=17*tex(.026f*P.x,.013f*P.z);
                return Point(P,deep,x,z);
            });
        }
        for(int j=0;j<186;j++){
            V p(randpm(j,17)*740,.7f,141+noise(j,32)*239);
            float r=1.8f+noise(j,782)*8;
            s.egg(p,{r,2+.24f*r,r*.67f},j%3?chest:deep,STONE,8,5);
        }
    }
    void take(){
        float par=sn(a*pi);
        V aim(x-143-57*a,92,27);
        s.cam=View(s.W,s.H,aim+V(-522+121*a,277-96*a,713+64*a),aim,1.23f-.044f*par);
        s.shadows(1480,aim+V(-847,655,211),aim,.76f);
        s.def={245,184,142};
        drum();for(int j=0;j<3;j++)rise(j);strand();
        s.develop([&](Surface d,int i,int j)->V{
            V c=d.c,p=d.p,n=d.n,L=unit(s.light.f.p-p),r=refl(n,d.view);
            float rim=1-dot(n,d.view),key=pos(dot(n,L));
            float depth=1/s.hits[i+j*s.W].depth;
            float sh=soft(s,p+1.3f*n,2.1f,1.44f);
            float oc=1-.53f*contact(s,i,j,17);
            float shimmer=tex(p.x*.47f,p.y*.53f+.39f*p.z);
            if(d.mat==ARCH){
                float ridge=.62f+.18f*dot(n,L)+.13f*grit(.021f*p.x,.045f*p.y)+.16f*sn(.03f*p.x+.04f*p.z);
                return mix(V(43,56,67),V(206,155,123),ridge)*(.76f+.45f*sat(p.y/88))+V(62,81,94)*S(31,0,p.y);
            }
            if(d.mat==WALL){
                if(p.z<-1850){
                    float k=S(-.07f,.11f,-d.view.y);
                    return mix(V(247,213,157),V(79,150,182),k)+V(47,26,12)*(g(p.y,58,99)+.23f*tex(.0031f*p.x,.032f*p.y));
                }
                float crest=.46f+.38f*tex(p.x*.026f,p.z*.16f+.061f*t)+.26f*sn(.14f*p.z+3*tex(p.x*.012f,p.z*.04f)+.12f*t);
                float edge=p.z+.45f*(248+78*sn(p.x*.007f));
                V a=mix(V(25,85,127),V(120,197,186),sat(crest*.69f));
                float surf=S(-322,-247,p.z)*S(.27f,.75f,.24f*crest+.49f*tex(p.x*.064f,p.z*.15f)+.52f);
                return mix(a+V(147,158,130)*(S(.73f,1.06f,crest)+.67f*surf),V(247,213,157),S(-946,-1767,p.z));
            }
            if(d.mat==WOOD||d.mat==METAL){
                float m=grit(d.u*.021f,.031f*d.v);
                float fiber=.05f*tex(d.u*.47f,d.v*.063f)+.057f*sn(d.u*1.81f+3.5f*m);
                if(d.mat==WOOD)c*=.89f+fiber+.22f*m;
                float gloss=p16(pos(r.y))*.37f+p16(pos(dot(r,L)))*sh;
                return (c*(V(.37f,.31f,.31f)+V(.34f,.36f,.38f)*pos(n.y)+V(.58f,.47f,.29f)*key*sh)+V(245,149,76)*(sq(rim)*.5f+gloss*(d.mat==METAL?1:.2f)))*oc;
            }
            float grain=tex(p.x*1.13f,p.z*.86f+p.y*1.25f);
            if(d.mat==STONE){
                float u=abs(p.z);
                float track=S(x+10,x-29,p.x)*S(139,132,u);
                float wash=S(-101,-236,p.z);
                c=mix(V(244,176,112),V(153,106,71),wash);
                c*=.93f+.06f*grit(p.x*.044f,p.z*.072f)-.22f*track+.18f*g(u,132,5);
                for(int k=0;k<3;k++){
                    float x0=p.x-first-k*spacing;
                    c*=1-.58f*g(p.z,mid,17)*(g(x0,51,13)+g(x0,-51,13))*S(180,259,x-first-k*spacing);
                }
            }
            float dirt=.99f+.111f*grain+.10f*shimmer;
            V body=c*(V(.43f,.39f,.35f)+V(.18f,.21f,.25f)*n.y+V(.68f,.61f,.49f)*key*sh);
            body+=V(219,122,49)*(sq(rim)*(.33f+.52f*key*sh));
            if(d.mat!=STONE)body+=V(255,200,105)*sh*(p4(sat(.6f*n.y+.53f*n.x+.13f))*.38f+S(.78f,.98f,grain)*.2f);
            return body*dirt*oc;
        });
        finish(s,.21f,174,.36f,2.5f,841,4.17f);
    }
};
void take(Stage& s){Beach(s).take();}
}
