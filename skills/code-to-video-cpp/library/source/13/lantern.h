#pragma once
#include "ocean.h"
namespace lantern {
struct Dive {
    Film& f;
    float t,gape,surge,flash;
    V o,x,y,z,root,bulb,prey;
    static constexpr float strike=.622f;
    float duck=0;
    Dive(Film& ff,float time):f(ff),t(time){
        surge=s(.507f,.676f,t);
        gape=.062f+.093f*s(.19f,.48f,t)+.845f*s(.412f,.571f,t)-.963f*s(strike,.692f,t)+.044f*s(.78f,.94f,t);
        duck=s(.718f,.845f,t)*s(1.036f,.954f,t);
        float yaw=.21f+.115f*sinf(7*t)-.306f*bell((t-.688f)*12);
        float nod=.026f*sinf(14*t)-.12f*gape+.043f*surge;
        x={cosf(yaw)*cosf(nod),sinf(nod),sinf(yaw)*cosf(nod)};
        z=rot(norm(cross(x,Y)),x,-.12f+.15f*sinf(7.9f*t));y=cross(z,x);
        o={.292f-.203f*s(0.f,.49f,t)-1.067f*surge+.84f*s(.71f,1.f,t),
            -.094f+.043f*sinf(7*t)+.149f*surge-.088f*s(.72f,1.f,t)+.181f*duck,
            4.35f-.56f*s(.41f,.715f,t)+.26f*s(.74f,1.f,t)};
        root=hide(.63f,.455f,1);
        float shake=.12f*sinf(t*21);
        bulb=map(V(-.653f+shake+.215f*s(.60f,.731f,t)-.242f*s(.75f,1.f,t),
             .24f+.14f*sinf(t*13+.39f)+.413f*gape+.19f*surge-.21f*s(.716f,.96f,t)-.221f*bell((t-.797f)*14),-.08f+.13f*sinf(9.1f*t)));
        flash=.92f+.13f*sinf(t*15)+.57f*bell((t-.57f)*13)-.18f*s(.70f,.87f,t);
        flash*=1.f-.80f*s(.675f,.741f,t)*s(.891f,.826f,t);
        // The tail drives the shrimp backwards just before closure. It can
        // dive only after passing the projecting teeth of the lower jaw.
        float close=s(.009f,.483f,t),jump=s(strike-.017f,strike+.063f,t);
        float dive=s(strike+.002f,strike+.09f,t),flee=s(.701f,1.05f,t);
        prey={-2.05f+1.126f*close-1.003f*jump+3.54f*flee,
            -.14f+.264f*close+.06f*sinf(18*t)-.968f*dive+.047f*flee-.113f*duck,
            3.96f-.126f*close-.513f*jump-.21f*flee};
    }
    V map(V p)const{return o+x*p.x+y*p.y+z*p.z;}
    V jaw(V p,float u,float side)const{
        V pivot={1.04f,-.366f,0};
        return map(pivot+rot(p-pivot,Z,s(1.95f,.97f,u)*gape*(side>0?-.316f:.856f)));
    }
    V hide(float u,float a,float side)const{
        float front=sat(u),base=max(0.f,u-1.f),rad=sqrtf(front*(1+.53f*(1-front)));
        float aft=sat(base/1.78f);
        float htop=1.14f*rad*(1-.914f*s(.06f,.99f,aft));
        float hlow=.735f*rad*(1-.871f*s(.04f,.90f,aft));
        float ridge=.18f*bell((u-.65f)*3.7f);
        float w=.782f*rad*(1-.928f*s(.058f,.968f,aft));
        float center=.044f-.41f*(front+.57f*front*(1-front))+.19f*s(0.f,1.41f,base)+.043f*sinf(pi*front);
        float span=cosf(pi*a),sn=sinf(pi*a);
        float rough=.019f*(n2(u*13.7f,a*25)-.5f)+.024f*(n2(u*4.1f,a*11.5f)-.5f);
        float h=side>0?htop+ridge:hlow;
        float sweep=.216f*sq(aft)*sinf(14*t+7*u);
        V p={u+.03f*base-.083f*sn*rad,
            center+side*(sn*(h+rough)+.032f*(1-s(.71f,1.f,u))),
            span*(w+rough)+sweep};
        return jaw(p,u,side);
    }
    V lip(float u,int side)const{
        return hide(u*u,u>0?0.f:1.f,side);
    }
    V color(V p,V n,float cover,float spot)const{
        V v=norm(f.cam.eye-p),d=bulb-p;
        float rim=powf(1-abs(dot(n,v)),2.29f);
        float lamp=flash*(.1f+.90f*sat(dot(n,norm(d))))/(.66f+len2(d));
        float fill=powf(sat(dot(n,norm(V(.4f,.72f,.32f)))),1.6f);
        float kick=sat(dot(n,norm(prey-p)))*.19f/(.24f+len2(prey-p));
        V c=rgb(0x16091a)+V(.53f,.107f,.034f)*lamp+V(.09f,.033f,.12f)*fill;
        c+=V(.15f,.012f,.01f)*spot;
        c+=V(.054f,.13f,.23f)*rim+V(.08f,.59f,.57f)*kick;
        c+=V(.31f,.09f,.044f)*rim*lamp*1.9f;
        c*=.39f+.63f*cover;
        return c;
    }
    void lightpoint(V p,V,V c,float size,float intensity){
        if(f.control)return;
        V view=norm(f.cam.eye-p);
        f.mote(p+view*.016f,size,c,intensity);
    }
    void skin(){
        struct Grain{V p,n,c;float r,k;};
        vector<Grain> grains;
        if(!f.control)grains.reserve(58000);
        for(float side:{1.f,-1.f}){
            int id=0;
            f.mesh(244,147,[&](float k,float a){
                float u=k*2.78f;
                V p=hide(u,a,side);
                V du=hide(u+.001f,a,side)-hide(u-.001f,a,side);
                V da=hide(u,a+.001f,side)-hide(u,a-.001f,side);
                V n=norm(cross(du,da))*side;
                float cover=n2(33.f*u,42.f*a);
                float pore=fbm(u*10.4f,a*24.8f+.44f*sinf(u*11));
                float spot=s(.54f,.71f,pore);
                V base=color(p,n,cover,spot);
                float spines=wave(143*a+11*sinf(6.9f*u+1.8f*a)+.29f*sinf(71*u));
                float ridge=s(.85f,.992f,spines);
                V cold=rgb(0x184b85),hot=rgb(0xff6c13);
                float y1=(.25f+.75f*sat(dot(n,norm(bulb-p))));
                float photon=flash*y1/(.38f+len2(bulb-p));
                float rim=s(.42f,.008f,abs(dot(n,norm(f.cam.eye-p))));
                float line=s(.77f,.94f,pore+ridge*.42f);
                base+=hot*(.076f*line+.108f*ridge*photon)+cold*(rim*(.31f+.35f*ridge));
                if(!f.control){
                    uint32_t seed=++id*18;
                    float rndf=rnd(seed);
                    V ember=mix(rgb(0xb6162f),hot,s(.24f,.69f,pore)+.25f*photon);
                    ember+=V(.4f,.59f,.19f)*ridge;
                    float pulse=.61f*bell((u-12.9f*(t-.675f))*3.9f);
                    float strength=(.23f+.76f*photon+.53f*rim+pulse)*(.06f+.66f*ridge+.62f*spot+.61f*line);
                    float grain=(.0055f+.0125f*quart(rndf))*(1+.12f*photon);
                    V pos=p+du*((rnd(seed+8)-.5f)*5)+da*((rnd(seed+10)-.5f)*3);
                    grains.push_back({pos,n,ember,grain,strength*sat(.08f+1.33f*rnd(seed+9))});
                }
                return RayVertex{p,base};
            });
        }
        for(const auto& g:grains)lightpoint(g.p,g.n,g.c,g.r,g.k);
    }
    void thread(V a,V b,V c,V d,float r,float r1,V color,int n=18,float wobble=0){
        f.tube(n,6,[&](float u){
            return std::pair{cubic(a,b,c,d,u),mix(r,r1,u)*(1.f+wobble*sinf(45*u))};},
            [&](V,V n1,float u,float v){return color*(.64f+.38f*sinf(8*u+v*2.71f)+.33f*abs(n1.y));},Z);
    }
    void jaws(){
        for(int side:{-1,1}){
            f.mesh(111,44,[&](float a,float v){
                float k=a*2-1;
                V start=lip(k,side),end=jaw({1.289f,-.35f,.513f*k},1.289f,side);
                V p=mix(start,end,v)+y*(side*.137f*sinf(v*pi)*(1-abs(k)));
                V c=mix(rgb(0x73172d),rgb(0x070513),s(.0f,.65f,v));
                c*=.57f+.47f*wave(143*a+6.8f*v);
                return RayVertex{p,c};
            });
            f.tube(116,18,[&](float a){float u=a*2-1;
                return std::pair{lip(u,side),(.037f+.007f*sinf(131*a))*(1-.48f*sq(u))};},
                [&](V p,V n,float a,float v){
                    float q=dot(n,norm(bulb-p));
                    V c=mix(rgb(0x400716),rgb(0xff8135),(.5f+.5f*q)*(.77f+.22f*cosf(a*69)));
                    return c*(.57f+.31f*sin(v*19)+.24f*wave(211*a));},Y);
            // Curved fangs seat in two staggered rows along the actual jaw arc.
            for(int i=-20;i<=20;i++){
                float u=(i+side*.22f)/21;
                V p=lip(u,side);
                float h=.048f+(.19f+.136f*rnd(i*161+11))*s(.94f,.12f,abs(u));
                if(i%3==1||i%3==-1)h*=.54f;
                V tilt=norm(y*(-side)+x*(.19f+.27f*abs(u))+z*(u*.147f));
                tilt=rot(tilt,z,(side==1?-.32f:.84f)*gape);
                V q=p+tilt*h+x*(.041f*(1-abs(u)));
                V d0=p+tilt*(.37f*h)-x*.025f,d1=p+tilt*(.84f*h)+x*.013f;
                float radius=.009f+.031f*h;
                f.tube(13,9,[&](float k){
                    return std::pair{cubic(p,d0,d1,q,k),radius*(1.024f-k)};},
                    [&](V pt,V n,float a,float){
                        float q=dot(n,norm(bulb-pt));
                        float glint=.64f+.39f*q+.24f*abs(dot(n,z));
                        V c=mix(rgb(0xb85827),rgb(0xffefae),s(0.f,.53f,a));
                        c+=V(.41f,.57f,.66f)*a;
                        return c*(glint*(u>0?.53f:1.13f));},Z);
            }
        }
        f.mesh(48,23,[&](float a,float v){
            float k=a*2-1;
            V p=mix(jaw({1.289f,-.35f,.513f*k},1.289f,-1),jaw({1.289f,-.35f,.513f*k},1.289f,1),v);
            return RayVertex{p,rgb(0x160612)};
        });
    }
    void eyes(){
        for(float dir:{-1.f,1.f}){
            V base=hide(.493f,dir<0?.76f:.24f,1);
            V n=norm(z*dir+y*.23f-x*.297f),u=norm(cross(y,n)),v=cross(n,u);
            V orb=base+n*.029f;
            f.ellipsoid(base,u*.203f,v*.193f,n*.093f,29,[&](V p,V normal){
                float a=atan2f(dot(p-base,u),dot(p-base,v));
                float k=wave(a*41.4f+3.2f*cosf(a*6));
                return color(p,normal,k,1.f)+rgb(0xd34412)*(.21f+.39f*k);});
            f.ellipsoid(orb,u*.155f,v*.159f,n*.123f,55,[&](V p,V normal){
                V d=p-orb;
                float a=atan2f(dot(d,u),dot(d,v));
                V follow=norm(prey-orb);
                float r=sqrtf(sq(dot(d,u)/.155f)+sq(dot(d,v)/.159f));
                float pupil=sqrtf(sq(dot(d,u)/.155f-.255f*dot(u,follow))+sq(dot(d,v)/.159f-.304f*dot(v,follow)));
                V c=rgb(0x060517);
                float blow=.41f+.34f*wave(a*67)+.25f*wave(a*163+7*r);
                c+=V(1.37f,.312f,.021f)*blow*bell((r-.716f)*5)*s(.53f,.65f,pupil);
                c+=V(1.29f,.851f,.247f)*bell((pupil-.577f)*32);
                c+=V(.13f,.29f,.41f)*s(.85f,.99f,r);
                c+=V(.49f,.39f,.28f)*powf(sat(dot(normal,norm(norm(bulb-p)+norm(f.cam.eye-p)))),89);
                c+=V(1.22f,1.04f,.59f)*powf(sat(dot(normal,norm(n-x*.29f+y*.32f))),173);
                return c;
            });
        }
    }
    void lamp(){
        V a=root+V(-.16f,.74f-.24f*gape-.16f*surge,-.06f),b=bulb+V(-.112f,.97f-.37f*gape-.18f*surge,-.123f);
        f.tube(106,14,[&](float v){return std::pair{cubic(root,a,b,bulb,v),.008f+.028f*sq(1-v)+.015f*quart(v)};},
            [&](V,V n,float u,float){return mix(rgb(0x641424),V(1.46f,.76f,.13f)*(.18f+.71f*flash),sq(u))*(.89f+.26f*n.x+.13f*wave(u*132));});
        for(int i=0;i<23;i++){
            float u=rnd(i+882),ang=i*2.39996f;
            V d=X*cosf(ang)+Z*sinf(ang);
            V p=bulb+d*.041f;
            float l=.113f+.123f*u;
            thread(p,p+d*(.068f+.027f*u)-Y*.051f,p+d*.129f-Y*.119f,
                p+d*(.11f+.036f*sinf(ang*3+15*t))-Y*l,.006f,.0013f,V(1.59f,.74f,.157f)*flash);
        }
        for(int i=0;i<10;i++){
            float a=i*2.4f;
            V p=bulb+V(.069f*cosf(a),-.069f,.069f*sinf(a));
            f.ellipsoid(p,X*.031f,Y*.047f,Z*.029f,9,[&](V,V n){return V(1.83f,.73f,.16f)*flash*(1-.36f*n.y);});
        }
        f.ellipsoid(bulb,X*.091f,Y*.127f,Z*.09f,23,[&](V,V n){
            return V(2.34f,1.78f,.71f)*(flash*(1.13f-.53f*n.z));});
        f.mote(bulb-Z*.19f,.45f,V(.83f,.35f,.054f),.55f*flash);
    }
    void fins(){
        auto fan=[&](int type){
            V base,across,extent,twist;
            if(type==0){
                base=hide(2.69f,.51f,1)-y*.085f;
                across=y*.48f;extent=x*.64f;twist=z*(.33f*sinf(17*t+4.46f));
            }else if(type==1){
                base=hide(1.234f,.946f,1);
                across=y*.286f+x*.128f;
                extent=x*(.65f+.11f*cosf(19*t))-y*(.31f-.111f*sinf(19*t))-z*.47f;
                twist=z*(.295f*cosf(19*t));
            }
            int ribs=type==0?19:type==1?13:16;
            auto point=[&](float a,float v){
                float k=a*2-1;
                float rib=cosf(a*tau*ribs);
                if(type==2||type==3){
                    int sign=type==2?1:-1;
                    V p=hide(1.37f+.99f*a,.5f,sign)-y*(sign*.063f);
                    V warp=x*(.42f-.17f*a)+y*(sign*(.052f+.326f*powf(max(0.f,sinf(pi*a)),.78f))*(.96f+.05f*rib));
                    return p+warp*v+z*(.059f*v*sinf(a*6+11*t)+.011f*rib);
                }
                float scale=1-(type==0?.237f:.43f)*k*k+.043f*rib+.051f*sin(6*a+17*t);
                return base+across*(k*(.14f+.86f*v))+extent*(v*scale)+twist*sq(v)+z*(.011f*rib+.063f*v*sinf(v*6+t*23+4*a));
            };
            f.mesh(ribs*8,34,[&](float a,float v){
                V p=point(a,v);
                float line=wave(pi*.5f+a*tau*ribs+.46f*sin(13*v+a*11+3*t));
                float spot=wave(23.4f*v+7.2f*a+.27f*cosf(4*t)+.86f*n2(13*a,19*v));
                V c=mix(rgb(0x180820),rgb(0x721429),.43f*spot+.37f*sq(v));
                c+=V(.87f,.22f,.031f)*(quart(line)*(.22f+.77f*spot)+.42f*bell((1-v)*30));
                c+=V(.04f,.11f,.16f)*sq(v);
                return RayVertex{p,c};
            });
            for(int i=0;i<=ribs;i++){
                float a=(float)i/ribs;
                for(int j=1;j<23;j++){
                    float v=j/22.f;
                    V p=point(a,v);
                    lightpoint(p,-z,rgb(0xffbc47),.013f,.4f+.59f*rnd(i*11+j));
                }
            }
        };
        fan(0);fan(1);fan(2);fan(3);
        for(int j=0;j<38;j++){
            float u=.168f+rnd(67*j+27)*1.98f;
            float q=rnd(75*j+21);
            int side=j%3==0?1:-1;
            float a=.391f+.309f*rnd(j*58+1);
            V p=hide(u,a,side),d=norm((x*(.31f+q*.66f)+y*side*.58f-z*.13f));
            float h=.12f+.32f*sq(q);
            V tip=p+d*h+z*(.053f*sinf(t*15+u*6));
            thread(p,p+y*(side*.13f),p+d*(.76f*h),tip,.014f,.0014f,mix(rgb(0x7f2331),rgb(0xe14811),q*.86f),13);
            lightpoint(tip,-z,rgb(0xff8c29),.018f,.88f);
        }
        for(int r=0;r<3;r++){
            auto path=[&](float a){
                V p=hide(1.08f+.23f*sinf(pi*a)+.095f*r,.945f-.265f*a,1);
                return std::pair{p,.014f*sinf(pi*a)};};
            f.tube(35,8,path,[&](V,V,float a,float v){return mix(rgb(0x330819),rgb(0xff6020),sq(sinf(pi*v))*.5f*wave(13*a+t*10));});
        }
    }
    void shrimp(){
        float flex=bell((t-strike-.006f)*25);
        float tip=.098f+.117f*sinf(19*t)-.666f*flex+.139f*bell((t-.731f)*13)-.129f*duck;
        V ex=norm(V(cosf(tip),sinf(tip),-.18f-.19f*sinf(12*t))),ez=rot(norm(cross(ex,Y)),ex,.23f*cosf(t*17)-.42f*flex),ey=cross(ez,ex);
        auto point=[&](float u,float v,float w){return prey+ex*u+ey*v+ez*w;};
        auto color=[&](V p,V normal,float k){
            float rim=1-abs(dot(normal,norm(f.cam.eye-p)));
            float lit=sat(dot(normal,norm(bulb-p)));
            V c=rgb(0x022a4c)+V(.031f,.269f,.28f)*(.47f+.58f*dot(normal,Y));
            c+=V(.15f,.83f,.74f)*(.88f*sq(rim)+.13f*k);
            c+=V(.62f,.27f,.036f)*(sq(lit)*sat(.81f/(.1f+len2(bulb-p))));
            return c;
        };
        const V aqua={.29f,1.32f,1.24f},mint={.14f,.76f,.89f};
        float curl=.09f+.20f*wave(19*t)+2.11f*flex;
        // Seven chitin rings pivot through the tail stroke. Each embeds into its neighbour.
        V joint=point(-.079f,.009f,0),last;
        V lx,ly;
        for(int i=0;i<7;i++){
            float k=i/6.f;
            float angle=-.236f+.97f*sq(k)+curl*powf(k,1.35f);
            lx=ex*cosf(angle)+ey*sinf(angle);ly=cross(ez,lx);
            float h=.098f-.056f*powf(k,1.43f);
            last=joint-lx*(.075f-.013f*k);
            f.mesh(12,26,[&](float u,float v){
                float radius=h*(.96f+.11f*sinf(pi*u)-.12f*u);
                float theta=v*tau,scale=.82f+.21f*sinf(theta);
                V normal=norm(ly*sinf(theta)+ez*cosf(theta));
                V p=mix(joint,last,u)+normal*radius*scale-lx*(.023f*u);
                V c=color(p,normal,wave(21*theta+14*u));
                c+=aqua*(.62f*bell((1-u)*9)+.35f*bell((theta-1.91f)*14));
                c+=V(.72f,.19f,.029f)*bell((u-.18f)*11);
                return RayVertex{p,c};
            });
            for(float j:{-1.f,1.f}){
                V p=joint-ly*(.39f*h)+ez*(j*.3f*h);
                float w=.76f+.58f*sinf(t*51-1.14f*i);
                V d=p-ly*(.107f*w)-lx*(.092f+.026f*sinf(t*48+i));
                thread(p,p-ly*.038f,p-lx*.091f-ly*.037f,d,.014f,.002f,mint,10);
            }
            joint=last;
        }
        for(int j=-2;j<=2;j++){
            V dir=norm(-lx+ly*(.34f*j)+ez*(.25f*j));
            V side=norm(cross(ez,dir));
            f.mesh(19,8,[&](float a,float b){
                float width=.031f*powf(max(.0f,sinf(pi*a)),.62f);
                V p=last+dir*(a*(.172f-.009f*abs(j)))+side*((b*2-1)*width)+ez*(.012f*sinf(b*pi));
                V c=mix(rgb(0x03576f),aqua,.42f+.38f*wave(35*b)+.39f*quart(a));
                return RayVertex{p,c};
            });
        }
        f.ellipsoid(prey,ex*.184f,ey*.118f,ez*.098f,26,[&](V p,V n){
            V d=p-prey;
            float k=.24f+.43f*wave(61*dot(d,ex)+7*dot(d,ey));
            return color(p,n,k)+aqua*(.35f*bell((dot(d,ey)-.057f)*87));
        });
        thread(point(-.096f,.071f,0),point(.033f,.172f,0),point(.187f,.116f,0),point(.317f,.165f,0),.038f,.0018f,aqua);
        for(int i=0;i<15;i++){
            float u=i/14.f;
            V p=point(.076f+.177f*u,.14f-.009f*sinf(pi*u),0);
            thread(p,p+ey*.017f,p+ey*.033f,p+ey*.041f+ex*.017f,.004f,.00072f,mint,5);
        }
        for(float j:{-1.f,1.f}){
            V ep=point(.163f,.056f,j*.081f);
            thread(point(.073f,.038f,.036f*j),point(.106f,.042f,.055f*j),ep,ep+ex*.011f,.033f,.019f,mint);
            f.ellipsoid(ep,ex*.037f,ey*.038f,ez*.033f,16,[&](V p,V n){
                float rim=1-abs(dot(n,norm(f.cam.eye-p)));
                return rgb(0x050a1d)+V(1.03f,.42f,.074f)*sq(rim)+V(1.62f,1.38f,.8f)*powf(sat(dot(n,norm(ey*.49f+ex*.28f-ez))),34);
            });
            for(int k=0;k<2;k++){
                float q=.25f*sinf(t*19+k*3+j*2);
                V p=point(.156f,.031f,.056f*j);
                V b=point(.341f,.08f+.17f*k,.062f*j);
                // Fold the feelers outwards in the rush under the chin.
                // The distal end trails the change of body direction.
                V c=point(.552f-.06f*flex,.24f-.11f*k+q-.118f*duck,(.277f+.09f*duck)*j);
                float tuck=bell((t-strike-.020f)*16);
                V d=point(.888f-.22f*k-(.535f-.118f*k)*tuck-.142f*duck,
                          mix(.18f-.22f*k+q,.05f-.12f*k+.53f*q,duck),
                          (.245f+.217f*duck+.21f*tuck)*j);
                thread(p,b,c,d,.0065f,.0015f,aqua,51);
            }
            for(int i=0;i<6;i++){
                float gap=i*.03f;
                V p=point(.128f-gap,-.037f,.048f*j);
                float bend=.036f*sinf(49*t+12*j+i*1.21f);
                V joint=point(.139f-gap+bend,-.155f-.016f*sinf(i*1.3f),.056f*j);
                V end=point(.326f-2.25f*gap+bend,-.213f+bend,.063f*j);
                if(i==0)end=point(.367f+bend,-.029f+bend,.115f*j);
                thread(p,p*.7f+joint*.3f,joint,joint+ex*.012f,.009f,.006f,mint,10);
                thread(joint,mix(joint,end,.34f),end,end+ex*.01f,.0068f,.0023f,aqua,10);
                if(i==0)for(float sign:{-1.f,1.f})thread(end,end+ey*(sign*.022f),end+ex*.041f+ey*(sign*.026f),end+ex*.082f+ey*(sign*(.013f+.008f*sinf(21*t))),.013f,.0018f,aqua,12);
            }
        }
        for(int i=0;i<234;i++){
            float theta=tau*rnd(21*i+4),k=rnd(71*i+3)*2-1,rad=sqrtf(1-k*k);
            V p=point(.181f*k,.119f*rad*cosf(theta),.099f*rad*sinf(theta));
            lightpoint(p,-Z,aqua,.0061f+.007f*rnd(i+71),.87f);
        }
    }
    void snow(){
        for(int i=0;i<1810;i++){
            V p={rnd(i*23+1)*8-4+.23f*t,rnd(i*23+2)*5-2.5f-.37f*t,rnd(i*23+3)*6.1f+1.f};
            float wake=bell((t-.676f)*12)*bell((p.x+.78f)*.69f)*bell((p.y-.043f)*1.38f);
            p+=norm(o-p)*(.217f*wake);
            float rad=.002f+.014f*sq(rnd(17*i+11));
            V c=V(.26f,.29f,.51f)+V(.97f,.35f,.042f)*flash/(.28f+len2(p-bulb))+V(.06f,.82f,.79f)/(.25f+len2(p-prey));
            f.mote(p,rad,c,.12f+.22f*rnd(i*19+11));
        }
    }
    void scene(){
        V eye={-.53f+.31f*t,.09f-.116f*t,0};
        f.aim(eye,{-.03f-.31f*s(.48f,.695f,t)+.544f*s(.75f,1.f,t),-.046f-.142f*s(.65f,1.f,t),4},1.194f,-.033f*sinf(8*t));
        f.sky([&](V d,int,int){
            float x=d.x,y=d.y;
            return rgb(0x060616)+V(.061f,.011f,.024f)*bell((x-.37f)*2.7f)+
                V(.009f,.039f,.086f)*bell((x+.37f)*4.1f)*(.41f+.64f*s(.27f,-.19f,y));});
        skin();jaws();eyes();fins();lamp();shrimp();snow();
        f.read(.5f);
    }
};
inline void render(Film& f,int frame){
    for(float sign:{-1.f,1.f}){
        f.jitterX=.116f*sign;f.jitterY=-.116f*sign;
        Dive d(f,clamp((frame+.042f*sign)/143.f,0.f,1.f));d.scene();
    }
    f.glow(.34f,.41f,max(2,f.w/154));
    f.glow(.48f,.39f,max(7,f.w/62));
    f.print(frame,.012f,.68f);
}
}
