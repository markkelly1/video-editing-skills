#pragma once
#include "ocean.h"

// A surface is a distributed light source in this shot. The camera never
// reaches it, but its shadow and reflection should travel together.
namespace shoal {
struct Shot{
    Film& f;
    float t;
    V nose,F,U,R;
    V sky(V d,int,int){
        float x=d.x/d.z, y=d.y/d.z, a=x-.22f,b=y-.59f;
        float rr=a*a+b*b, side=a/(.74f-y), v=1/(.82f-y);
        float u=x*v;
        float cloud=fbm(u*5+.22f*t,v*8-t*.75f);
        float ripple=fbm(u*16+cloud*4,v*53+2.8f*cloud+t*2.4f);
        float crest=s(.51f,.90f,ripple+.25f*cloud);
        float shaft=n2(side*19+.41f*t,.21f*t)+.55f*n2(side*37,t*.42f)+.28f*n2(side*103,.7f*t);
        float edge=s(-.2f,.50f,y+cloud*.10f);
        V deep=mix(rgb(0x021633),rgb(0x05659c),s(-.60f,.53f,y+.21f*cloud));
        V col=deep+V(.004f,.14f,.19f)*((shaft-.49f)*expf(-1.6f*rr)+cloud*edge);
        col+=V(.16f,.44f,.40f)*expf(-3.15f*rr)*(.64f+.62f*shaft);
        col+=V(.43f,.60f,.46f)*expf(-14.7f*rr)*(.78f+crest);
        col+=V(.36f,.36f,.31f)*(crest*sq(edge)*(.18f+1.3f*expf(-3.9f*rr)));
        return col;
    }
    V water(V p,V c){
        float d=max(0.f,p.z-2.5f),v=s(-2.f,2.f,p.y);
        V bg=mix(rgb(0x033564),rgb(0x20aeca),v);
        return bg+(c-bg)*V(expf(-.20f*d),expf(-.105f*d),expf(-.080f*d));
    }
    float light(V p){
        float u=p.x+.28f*p.y-.4f*t,v=p.z+.59f*p.y;
        float a=sinf(u*8+1.7f*sinf(v*4+t*2))+sinf(7*v+t*3+sinf(5*u));
        float moving=wave(4.1f*u+2.37f*v+.5f*sinf(8*u-t*5));
        return (.73f+.23f*moving+.086f*sinf(p.x*3+p.y*2.1f+t)+.34f*bell(a*4.1f)+.13f*bell((a-.177f)*9.f));
    }
    struct Ring{
        V p,x,y,z;
        float h,w;
        V offset(float u,float v,float w1)const{return p+x*u+y*v+z*w1;}
    };
    V spine(float u){
        float wag=.272f*sq(u)*sinf(8.17f*u-29.8f*t)+.051f*sq(u)*sinf(6*u-12*t);
        return nose-F*(2.52f*u)+U*(.028f*sinf(pi*u)-.034f*u+.11f*sq(u)*sinf(4*u-12*t))+R*wag;
    }
    Ring ring(float u){
        V x=norm(spine(u-.001f)-spine(u+.001f)),z=norm(cross(x,U)),y=cross(z,x);
        float hump=powf(max(0.f,sinf(pi*powf(sat(u),.72f))),1.02f);
        float h=.033f+.235f*hump+.058f*bell((u-.14f)*5);
        h*=1.f-.78f*s(.97f,1.f,u)-.15f*bell(u*65);
        return {spine(u),x,y,z,h,h*(.687f+.09f*u)};
    }
    static float gill(float sine){return .138f+.04f*sine-.054f*sine*sine;}
    V skin(float u,float sn,float cs,Ring const& r,V p,V n){
        float warp=n2(13*u,sn*4.7f);
        float folds=sq(sinf(u*60.8f+.87f*sn+.42f*sinf(27*u)+.68f*warp));
        float bars=s(.50f,.97f,folds)*(.52f+.61f*warp)*s(.12f,.20f,u)*s(.89f,.75f,u)*s(-.6f,.05f,sn)*s(.91f,.65f,sn);
        float glint=s(.98f,.68f,abs(dot(n,norm(f.cam.eye-p))));
        float flecks=n2(u*130,sn*42);
        V c=mix(rgb(0x7cabb6),rgb(0x071b36),s(-.57f,.36f,sn));
        c=mix(c,rgb(0x01142a),s(.14f,.87f,sn));
        c+=rgb(0x159dd8)*(.57f*bars+.24f*bell((sn-.53f)*3.7f));
        c+=rgb(0x6fbae7)*(.46f*bell((sn-.045f-.045f*sinf(8*u))*19))*(.4f+.60f*s(.06f,.2f,u));
        c+=rgb(0xa7eaf5)*(.75f*bell((sn-.36f-.07f*sinf(9*u+4*t))*9.5f))*(.18f+bars);
        c+=rgb(0xa9e9fa)*(.38f*glint*s(.4f,.94f,sn)+.22f*bell((sn+.35f)*9));
        c*=.86f+.20f*flecks+.086f*cosf(cs*31+u*235);
        V see=norm(f.cam.eye-p),refl=n*(2*dot(see,n))-see;
        float spec=sat(.28f+.74f*refl.y+.06f*sinf(17*refl.x));
        c+=V(.47f,.66f,.72f)*powf(spec,15)*(.18f+.41f*warp+.28f*flecks);
        c+=V(.28f,.41f,.52f)*bell((sn+.41f+.14f*warp)*11)*(.22f+.44f*flecks);
        c*=1.f-.7f*s(.86f,1.f,u);
        float slit=abs(u-gill(sn));
        if(abs(sn)<.78f)c*=1-.65f*bell(slit*139);
        if(u<.19f)c+=rgb(0x7fa3ad)*(.22f*bell((sn+.11f)*5)*bell((u-.09f)*25));
        c+=rgb(0x49cadd)*(.37f*bell((slit-.009f)*180)*s(.84f,.51f,abs(sn)));
        float rim=powf(1-sat(dot(norm(f.cam.eye-p),n)),3.35f);
        c+=V(.65f,.97f,1.f)*(rim*(.12f+.62f*sat(dot(Y,n))));
        return water(p,c*light(p)*(.91f+.09f*abs(dot(r.x,X))));
    }
    void hunter(){
        float dt=t-.58f;
        nose={.88f+6.45f*dt+16*dt*dt*dt+2.5f*s(.69f,1.f,t)-.85f*s(.205f,0.f,t),
            -1.13f+.95f*s(.18f,.532f,t)+.44f*s(.51f,.82f,t)-.2f*s(.8f,1.f,t),
            3.29f+9.3f*sq(t-.63f)};
        float pitch=.046f+.31f*bell((t-.371f)*9)-.15f*s(.69f,.90f,t)+.056f*sinf(t*22);
        float yaw=.97f*(t-.62f)+.14f*sinf(28*t)+.48f*bell((t-.45f)*21)-.25f*bell((t-.52f)*23);
        F=V(cosf(yaw)*cosf(pitch),sinf(pitch),sinf(yaw)*cosf(pitch));
        R=rot(norm(cross(F,Y)),F,.19f*sinf(t*16)-.40f*bell((t-.46f)*12));
        U=cross(R,F);
        Ring r;
        f.mesh(350,119,[&](float u,float v){
            if(v==0)r=ring(u);
            float sn=sinf(v*tau),cs=cosf(v*tau);
            V p=r.p+r.y*(r.h*sn)+r.z*(r.w*cs),n=norm(r.y*(sn*r.w/r.h)+r.z*cs);
            return RayVertex{p,skin(u,sn,cs,r,p,n)};
        });
        // Lance and lower jaw have different root thickness and length.
        for(int j=0;j<2;j++){
            auto path=[&](float u){return std::pair{
                nose+F*((j?.195f:.971f)*u)+U*(j?-.021f-.014f*sinf(u*pi):.023f+.026f*u),
                (j?.026f:.038f)*powf(max(.00001f,1-u),j?.4f:.72f)+.0018f};};
            f.tube(52,16,path,[&](V p,V n,float u,float){
                float q=dot(n,U);
                V c=mix(rgb(0x83afbe),rgb(0x041934),s(-.7f,.31f,q));
                if(j)c*=.75f;
                c+=rgb(0x76d9f9)*(.68f*bell((q-.46f)*8.2f)+.28f*sq(u));
                // A grazing reflection sweeps to the point when the bill
                // tilts towards the surface. Leave its dark core intact.
                if(!j){
                    V sun=norm(V(.21f,.775f,.51f));
                    V halfVec=norm(norm(f.cam.eye-p)+sun);
                    V h=norm(halfVec-F*dot(F,halfVec));
                    float spec=quart(quart(sat(dot(h,n))));
                    c+=rgb(0xbbeeff)*(1.48f*spec*s(.13f,.34f,F.y)*s(.06f,.82f,u));
                }
                return water(p,c*light(p));},R);
        }
        for(float side:{-1.f,1.f}){
            auto path=[&](float u){
                Ring k=ring(u*.079f);float q=-.27f-.26f*sq(u);
                return std::pair{k.offset(0,k.h*q,k.w*side*(sqrtf(1-q*q)+.007f)),.0048f*s(.99f,.60f,u)+.0012f};};
            f.tube(16,6,path,[&](V p,V,float,float){return water(p,rgb(0x05213a));});
            auto e=ring(.066f);
            V ep=e.offset(0,e.h*.224f,e.w*side*.963f);
            f.ellipsoid(ep,e.x*.043f,e.y*.040f,e.z*.020f,20,[&](V p,V n){
                float r=sqrtf(sq(dot(p-ep,e.x)/.043f)+sq(dot(p-ep,e.y)/.040f));
                V c=mix(rgb(0x12344b),rgb(0xf3ce92),bell((r-.715f)*11));
                c=mix(c,rgb(0x020610),s(.60f,.51f,r));
                c+=V(.76f,.92f,1.f)*powf(sat(dot(n,norm(e.y*.41f+e.x*.24f+e.z*side))),81);
                return water(p,c);
            });
        }
        float fan=.19f+.81f*s(.21f,.475f,t)-.68f*s(.68f,.86f,t);
        f.mesh(243,68,[&](float a,float v){
            float ray=a*35+.096f*sinf(a*24)+.19f*v*sinf(a*13),groove=cosf(tau*ray);
            r=ring(.149f+.62f*a);
            float h=.77f*(.86f+.18f*bell((a-.19f)*9)-.24f*a-.48f*powf(a,4)+.024f*sinf(a*15+7*t))*(.988f+.012f*groove);
            float sweep=.105f+.17f*a+.68f*(1-fan);
            V p=r.offset(-v*(sweep+.09f*v),r.h*.89f+v*h*fan,
                .012f*(1-v)*groove+.045f*v*sinf(a*13+t*19)+.004f*v*groove);
            float dx=fract(a*19.f+.19f*v+.18f*sinf(v*16))-.5f,dy=fract(v*4.2f+a*2.42f)-.5f;
            float dotmark=bell(sqrtf(sq(dx*3.45f)+sq(dy*4.9f)))*s(.04f,.13f,v)*s(.95f,.82f,v);
            V c=mix(rgb(0x02112c),rgb(0x0749a8),(.26f+.68f*v+.08f*sinf(a*18))*(.73f+.25f*groove));
            c+=rgb(0x13c2ff)*(.85f*dotmark+.24f*quart(sat(groove))+.49f*bell((1-v)*20));
            c+=rgb(0x9bdcef)*(.71f*bell((1-v)*54)+.12f*quart(sat(groove))*v);
            c*=.67f+.38f*n2(a*51,v*34)+.24f*n2(a*18,v*8);
            return RayVertex{p,water(p,c*light(p))};
        });
        // Fin rays leave the body and sweep aft. The caudal lobes gather into a short keel.
        auto fin=[&](V p0,V p1,V p2,V p3,V p4,V p5,V norm1,float gold=0){
            f.mesh(35,14,[&](float u,float v){
                V front=cubic(p0,p1,p2,p3,u),back=cubic(p4,p5,p2*.42f+p3*.58f,p3,u);
                float rib=cosf(u*51+v*18);
                V p=mix(front,back,v)+norm1*(.016f*sinf(pi*v)*(1-u)+.002f*rib);
                V c=mix(rgb(0x01142a),rgb(0x047eb2),.22f+.15f*rib+.32f*sq(v));
                c+=mix(rgb(0x70d1f4),rgb(0xe4b973),gold)*(.85f*bell(v*14)+.22f*bell((1-v)*9));
                return RayVertex{p,water(p,c*light(p))};
            });
        };
        auto tail=ring(1);
        f.ellipsoid(tail.p+tail.x*.011f,tail.x*.092f,tail.y*.038f,tail.z*.022f,22,[&](V p,V n){
            float k=dot(n,tail.y);
            return water(p,mix(rgb(0x052039),rgb(0x247e96),.29f+.16f*sinf(k*14)+.26f*abs(k)));
        });
        for(float side:{-1.f,1.f}){
            auto q=[&](float x,float y,float z=0){return tail.offset(-x,side*y,z);};
            fin(q(-.28f,.047f),q(.044f,.089f),q(.22f,.45f),q(.548f,.617f,.08f),
                q(.092f,-.026f),q(.023f,.106f),tail.z,.32f);
            auto ped=ring(.79f);
            auto c=[&](float x,float y){return ped.offset(-x,side*y,0);};
            fin(c(-.066f,.104f),c(.04f,.179f),c(.105f,.202f),c(.19f,.202f),
                c(.219f,.035f),c(.114f,.081f),ped.z);
            auto pec=ring(.155f);
            auto b=[&](float x,float y,float z){return pec.offset(-x,y,z*side);};
            fin(b(-.04f,-.045f,.138f),b(.149f,-.089f,.249f),b(.47f,-.192f,.51f),
                b(.803f,-.27f,.64f),b(.065f,-.125f,.162f),b(.185f,-.202f,.249f),pec.y,.18f);
            auto v=ring(.227f);
            fin(v.offset(0,-.227f,side*.028f),v.offset(-.15f,-.33f,side*.064f),
                v.offset(-.43f,-.42f,side*.091f),v.offset(-.853f,-.43f,side*.156f),
                v.offset(-.137f,-.19f,side*.052f),v.offset(-.217f,-.334f,side*.071f),v.z);
        }
    }
    struct Swimmer{
        float phase,r,z,turn,extra,size,hit,side;
        int group;
        V undisturbed(float t1)const{
            float a=phase+turn*t1+.08f*sinf(7*t1+extra);
            float l=1+.07f*sinf(a*3+t1*2.7f);
            float xx=cosf(a)*r*l, yy=sinf(a)*r;
            if(group==0)return {.13f+.61f*t1+1.98f*xx+.16f*yy,
                .008f+1.26f*yy+.18f*sinf(xx*3+t1),z+.64f*yy+.29f*xx};
            if(group==1)return {-6.6f+12.1f*t1+extra*1.57f,.67f*sinf(a)+.38f+yy*.82f,z+1.49f*xx};
            return {-1.8f+4.9f*t1-1.18f*extra,yy*.62f-.215f+.27f*sinf(6*t1+extra),z+.24f*xx};
        }
        V position(float t1)const{
            if(group==1)return undisturbed(t1);
            float onset=hit-(group==2?.18f:.127f);
            float f=s(onset,hit+.105f,t1);
            float g=s(hit+.206f+extra*.018f,1.024f,t1);
            float w=f*(1-g);
            float t2=t1-.72f*max(0.f,t1-onset)*w;
            V c=undisturbed(t2);
            float up=(group==2?.74f:1.02f)+.28f*r+.13f*sinf(extra*7);
            c.x+=w*(.43f+.4f*sinf(phase)+1.84f*(t1-hit));
            c.y+=side*up*w;
            c.z+=w*((z-4.44f)*.39f+.23f*sinf(extra));
            return c;
        }
    };
    void shoal(){
        for(int i=1;i<=2220;i++){
            auto ran=[&](int j){return rnd(157u*i+j);};
            int group=i<1641?0:i<2081?1:2;
            Swimmer a={tau*ran(1),sqrtf(.017f+.99f*ran(2)),
                group==0?4.99f+(ran(3)+ran(4)-1)*1.53f:group==1?8.22f+ran(3)*3:1.66f+ran(3)*1.53f,
                -3.52f-1.93f*ran(6),tau*ran(7),
                (.155f+.13f*ran(8))*(group==2?.90f:1.f),.38f,1.f,group};
            if(group!=1){
                for(int j=0;j<5;j++){
                    V c=a.undisturbed(a.hit);
                    float q=clamp(.38f+.076f*c.x,.15f,.61f);
                    a.hit=mix(a.hit,q,.61f);
                }
                V b=a.undisturbed(a.hit);
                a.side=b.y+.145f+.08f*sinf(a.extra*4)>.0f?1:-1;
                a.hit+=ran(9)*.06f-.03f;
            }
            V p=a.position(t);
            auto pp=f.project(p);
            float sz=f.cam.fx*a.size*pp.q;
            if(pp.q<0||pp.x< -sz||pp.y< -sz||pp.x>f.W+sz||pp.y>f.H+sz)continue;
            V v=a.position(t+.002f)-a.position(t-.002f);
            v.z+=.0031f*sinf(t*9+a.phase*3+a.extra);
            V x=norm(v);
            float roll=.21f*sinf(t*19+a.phase*3)+.57f*sinf(t*6+a.phase*2)+.41f*cosf(a.extra*4);
            roll+=a.side*1.43f*bell((t-a.hit)*10);
            V zz=rot(norm(cross(x,Y)),x,roll),yy=cross(zz,x);
            float wag=.147f*sinf(t*85+a.phase*7);
            float powr=light(p);
            V eye=norm(f.cam.eye-p);
            V light0=norm(V(.21f,.775f,.51f)+eye);
            V far=mix(rgb(0x033564),rgb(0x20aeca),s(-2.f,2.f,p.y));
            float fog=expf(-.125f*max(.05f,p.z-1.9f));
            auto col=[&](float sn,float cs){
                V n=yy*sn+zz*cs;
                float shine=quart(quart(sat(dot(n,light0))));
                float over=dot(n,eye);
                V c=mix(rgb(0x9caeb2),rgb(0x01132b),s(-.32f,.42f,sn));
                c*=.38f+.72f*sat(.24f+dot(n,Y)*.93f+.75f*abs(over));
                c+=rgb(0x429ec5)*(.52f*bell((sn-.36f)*4)+.21f*bell((sn+.18f)*11));
                if(!f.control)c+=V(1.11f,1.18f,1.21f)*(shine*1.32f+.14f*bell((n.y-.75f)*9));
                c*=powr;
                return mix(far,c,fog);
            };
            int rings=group==2?11:7,seg=group==2?14:8;
            Screen grid[11][14];
            V colors[14];
            for(int j=0;j<seg;j++)colors[j]=col(sinf(j*tau/seg),cosf(j*tau/seg));
            for(int k=0;k<rings;k++){
                float u=(float)k/(rings-1);
                V base=p+x*((.44f-.787f*u)*a.size)+zz*(wag*.51f*sq(u)*a.size);
                float h=(k==0?.006f:k==rings-1?.017f:.102f*powf(sinf(pi*powf(u,.78f)),.71f))*a.size;
                for(int j=0;j<seg;j++){
                    float sn=sinf(j*tau/seg),cs=cosf(j*tau/seg);
                    float b=k==0?.60f:k==rings-1?.75f:1.f;
                    float stripe=1-.32f*bell((sn-.41f)*7)*s(.07f,.25f,u);
                    if(k==2)stripe*=.74f;
                    grid[k][j]=f.project(base+yy*(h*sn)+zz*(h*.56f*cs),
                        mix(far,colors[j]*stripe,b)+V(.19f,.21f,.19f)*(k==1&&abs(sn)<.02f?fog:0.f));
                }
                if(k>0)for(int j=0;j<seg;j++){
                    int l=(j+1)%seg;
                    f.quad(grid[k-1][j],grid[k][j],grid[k][l],grid[k-1][l]);
                }
            }
            auto fin=[&](float u,float y,float z){return f.project(p+(x*u+yy*y+zz*(wag*z))*a.size,mix(far,rgb(0x173a58),fog));};
            for(float sign:{-1.f,1.f}){
                f.quad(fin(-.313f,0,.465f),fin(-.35f,.025f*sign,.51f),fin(-.56f,.119f*sign,1),fin(-.464f,0,.81f));
                if(group!=1)f.tri(fin(.008f,.077f*sign,.165f),fin(-.094f,.131f*sign,.24f),fin(-.136f,.06f*sign,.3f));
                if(group==2){
                    V ep=p+(x*.334f+yy*.013f+zz*(sign*.046f+wag*.015f))*a.size;
                    f.mote(ep,a.size*.041f,rgb(0x03132a),.97f,false);
                }
            }
        }
    }
    void expose(float weight){
        V eye={-.42f+.85f*t,-.17f+.147f*t,0};
        f.aim(eye,eye+V(.036f*sinf(6*t),.054f+.021f*sinf(5*t),1),1.095f,.03f*sinf(5*t));
        f.sky([&](V d,int i,int j){return sky(d,i,j);});
        hunter();shoal();
        for(int i=0;i<2800;i++){
            V p={rnd(i*14+1)*11-5.5f+.17f*t,rnd(i*16+2)*5-2.5f+.19f*t,rnd(i*13+3)*7+.59f};
            float k=rnd(67*i+12);
            f.mote(p,.0021f+.0051f*sq(k),rgb(0xb8dddf),.09f+.34f*k,.5f<rnd(123*i+17));
        }
        f.read(weight);
    }
};
inline void render(Film& f,int frame){
    for(int j=-1;j<=1;j++){
        Shot shot{f,clamp((frame+j*.080f)/143.f,0.f,1.f),{},{},{},{}};
        f.jitterX=.12f*j;f.jitterY=-.12f*j;
        shot.expose(j==0?.58f:.21f);
    }
    f.glow(.69f,.275f,max(f.w/148,2));
    f.print(frame,.018f,.64f);
}
}
