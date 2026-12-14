#pragma once
#include "figure.hpp"
namespace underwood{
using namespace art;
enum {Belly=1,Snout,Plates,Lid,Eye,Pupil,Claws,Amber,Fangs,Limbs,Scutes,Teeth,Leg,
      Post,Hemp,Stud,Rope,Latch,Cut,Notch,Footing,Drops,
      Lake=100,Shore,Trees,Plank,Seam,Basin};
const V carbon=rgb(0x1c2025),graphite=rgb(0x555154),straw=rgb(0xd8ad71),pearl=rgb(0xf6dfb7),honey=rgb(0xf79b26),
    ochre=rgb(0x9c5628),canvas=rgb(0xf0dcbb),olive=rgb(0x53604e),patina=rgb(0x36746b),mist=rgb(0x99acaa),
    clay=rgb(0xa8805b),pale=rgb(0xe3d7b7),pine=rgb(0x293d3e),mulberry=rgb(0x604041);
constexpr float first=-2.794f,last=1.462f,eyeX=.816f,eyeZ=.153f,board=.308f,end=eyeX+board*2.5f,level=-.278f;
inline float span(float x){
    float v=lin(first,last,x);
    float r=knots(v,{.003f,.033f,.058f,.079f,.113f,.156f,.208f,.271f,.325f,.351f,.372f,.389f,.385f,.35f,.331f,.278f,.258f,.241f,.177f,.138f,.132f});
    return r*sqrt(pos(1-sq(pos((x-1.384f)/.078f))));
}
inline float mid(float x){return .311f*sn(2.55f*x-.561f)*S(-.215f,-2.18f,x);}
inline int slat(float x){return int(floorf((x-eyeX)/board+.5f));}
inline float centre(int i){return i*board+eyeX;}
struct Grain {
    float relief,graphite,seam,scar,ring;
    Grain(float x,float z){
        int id=slat(x);
        float u=x-centre(id);
        float v=z-(id==0?(z>-.101f?eyeZ:-.804f):.672f*randpm(id,781));
        float r=id==0?1:.63f+.19f*randpm(id,11);
        float kx=u-(id==0?0:.034f*randpm(id,37)),kz=v*1.447f;
        float rho=sqrt(sq(kx)+sq(kz));
        float dust=n2(x*44,z*63),grain=n2(x*74,z*11);
        float ray=rho/r+.003f*grain+.0016f*dust;
        ring=S(.132f,.076f,ray);
        float a=expf(-sq(rho/(.162f*r)));
        float drift=u*(1-.49f*a)+.0065f*sn(z*11+id*3.46f)+.011f*n2(x*12,z*3)+.0027f*grain;
        drift+=pos(.19f-rho)*.214f*a*(kx<0?1:-1);
        float f=tau*(drift*72+.32f*sn(121*drift+3*grain)+.23f*grain);
        float rings=tau*(ray*72+.126f*sn(ray*72)+.143f*n2(kx*44,kz*13));
        float a1=sn(f)+.31f*sn(f*2.149f+.217f)+.18f*sn(3.74f*f+grain);
        float b1=sn(rings)+.42f*sn(1.8f*rings+rho*73);
        relief=mix(a1,b1,ring)+.33f*grain+.142f*dust;
        graphite=S(-.52f,1.147f,relief+.64f*grain);
        scar=S(.611f,.974f,n2(drift*387,z*6+id*4.7f))+.673f*S(.918f,1.277f,b1)*ring;
        seam=S(.136f,.152f,abs(u));
        relief-=seam*1.86f;
    }
};
struct Breath{
    float t,open,wake,advance,sway,drop,vital;
    Breath(float t):t(t){
        open=window(.122f,.281f,.914f,.96f,t)*(1-.88f*g(t,.364f,.018f));
        wake=S(.17f,.467f,t);
        advance=.023f*S(.263f,.5f,t)+5.573f*powf(lin(.488f,1,t),1.438f);
        sway=S(.495f,.67f,t);
        drop=S(.789f,.934f,t);
        vital=S(.244f,.553f,t);
    }
    float rise(float x)const{
        float a=lin(first,last,x);
        return S(.34f-.174f*a,.549f-.171f*a,t);
    }
    float swim(float x)const{return S(end-.023f,end+.788f,x+advance);}
    float sink(float x)const{return (-.496f-.226f*drop)*swim(x);}
    float wave(float x)const{
        float a=lin(first,last,x);
        return .061f*vital*sn(11*t+2*x)*(1-a)+sway*(.063f+.224f*(1-a))*sn(3.282f*advance-1.913f*x);
    }
    float thick(float x)const{
        float r=span(x),f=rise(x);
        float head=S(.654f,1.139f,x),breath=sn(t*37-1.3f*x);
        float width=mix(.45f,.417f,head);
        return .018f+f*r*(width+.022f*breath)+f*.021f*g(x,.867f,.261f);
    }
    V body(float x,float z,float y)const{
        float f=rise(x);
        float keel=mix(-.013f,.031f+thick(x),f);
        keel+=wake*(.024f*sn(t*18-x)*g(x,-.113f,.57f)+.038f*g(x,1.03f,.36f));
        keel+=sink(x);
        return V(x+advance,keel+y,z+wave(x));
    }
    V peel(float x,float a)const{
        float h=thick(x);
        float z=mid(x)+sn(a)*span(x);
        float y=h*cs(a);
        y*=1-.137f*S(.767f,.877f,x);
        y=mix(.0132f+.00054f*cs(a)+.033f*min(0.f,cs(a)),y,rise(x));
        return body(x,z,y);
    }
    float top(float x,float z)const{
        float side=sqrt(pos(1-sq((z-mid(x))/max(.001f,span(x)))));
        return mix(.0132f+.00054f*side,thick(x)*side*(1-.137f*S(.767f,.877f,x)),rise(x));
    }
};
struct Saurian {
    Stage&s;Breath a;
    Saurian(Stage&s):s(s),a(s.t){}
    void hull(){
        s.grid(257,49,Belly,[&](float u,float v){
            float x=mix(first,last,u),ang=(v-.5f)*tau;
            V p=a.peel(x,ang);
            float z=mid(x)+span(x)*sn(ang);
            return Point(p,olive,x,z);
        });
        // The paired ridges start on the tail and part above the shoulders.
        for(int j=-17;j<=6;j++)for(int side:{-1,1}){
            float x=.114f*j-.132f;
            float w=span(x);
            float theta=side*(.436f+.19f*sn(x*2.725f));
            float size=(.094f+.021f*sn(j*11))*S(first,-1.583f,x);
            s.grid(8,7,Scutes,[&](float u,float v){
                float q=x+(u-.5f)*size*1.36f;
                float t=theta+(v-.5f)*.43f;
                V p=a.peel(q,t);
                float z=mid(q)+span(q)*sn(t);
                float crest=sn(pi*v)*sn(pi*u)*(.84f+.42f*(1-u));
                p.y+=(.002f+(.069f+.034f*sn(j*1.719f))*a.rise(q))*crest;
                p.x-=.044f*crest*a.rise(q);
                return Point(p,pine,q,z);
            });
        }
        for(int side:{-1,1}){
            for(int j=0;j<19;j++){
                float x=first+.364f+j*.148f;
                float angle=side*1.211f;
                s.grid(6,5,Plates,[&](float u,float v){
                    float q=x+(u-.5f)*.134f,f=angle+(v-.5f)*.43f;
                    V p=a.peel(q,f);
                    p+=V(.002f,1,side*.671f)*(a.rise(q)*.024f*sn(u*pi)*sn(v*pi));
                    return Point(p,olive,q,mid(q)+span(q)*sn(f));
                });
            }
        }
    }
    void glass(int side){
        constexpr float rx=.111f,rz=.067f;
        float f=a.rise(eyeX);
        // A slanted lens in a ring of timber. Only the lids share the knot.
        float zc=eyeZ*side;
        float detach=a.open;
        V pupil=a.body(eyeX,zc,a.top(eyeX,zc)+.001f+.009f*detach+.006f*f);
        V Zp=unit(V(0,.277f,side));
        V Yp=unit(V(0,1,.365f*side*detach));
        Zp=unit(Z*side-Yp*dot(Z*side,Yp));
        auto globe=[&](float u,float v,float plus){
            float x=u*2-1;
            float r=sqrt(pos(1-x*x));
            float q=v*pi*.5f;
            float yy=(.004f+.039f*detach)*cs(q)*r;
            V p=pupil+X*(rx*x)+Zp*((rz+plus)*sn(q)*r)+Yp*(yy+plus);
            return p;
        };
        if(detach>.001f)s.grid(63,31,Eye,[&](float u,float v){
            float d=(2*v-1)*(.628f*detach+.064f);
            return Point(globe(u,d,0),honey,2*u-1,d);
        });
        for(int k:{-1,1}){
            s.grid(54,18,Lid,[&](float u,float v){
                float t=mix(.617f*detach,1.036f,v);
                float d=t*k;
                V p=globe(u,d,.0023f+.003f*detach);
                float z=zc+k*rz*sqrt(pos(1-sq(2*u-1)))*sn(v*1.51f);
                float cover=sin(pi*u)*sn(pi*v);
                p.y+=(.0023f+.015f*detach)*cover;
                float join=S(.64f,1.f,v);
                float x=eyeX+rx*(2*u-1)*(1+.133f*join);
                V base=a.body(x,zc+(z-zc)*1.196f,a.top(x,zc+(z-zc)*1.196f)-.004f);
                p=mix(p,base,join);
                return Point(p,olive,eyeX+rx*(2*u-1),z);
            });
            if(detach>.001f){
                cord(s,[&](float u){return globe(u,.617f*detach*k,.0067f);},.0023f*detach,.0022f*detach,carbon,Pupil,41,7);
            }
        }
        s.grid(54,11,Plates,[&](float u,float v){
            float b=tau*u;
            float r=1+.253f*v;
            float x=eyeX+rx*r*cs(b),z=zc+rz*r*sn(b);
            V p=a.body(x,z,a.top(x,z)-.005f+sn(pi*v)*(.009f+.018f*f));
            return Point(p,olive,x,z);
        },true);
    }
    void jaw(){
        // The lower timber is an articulated mandible, with a narrow
        // rebate running below the small teeth at each side.
        s.grid(56,22,Snout,[&](float u,float v){
            float x=.671f+.784f*u,angle=tau*v;
            float f=a.rise(x),r=span(x)*.968f;
            float z=r*sn(angle);
            V p=a.body(x,z,-(.037f*f+.013f)-.042f*f*cs(angle));
            float down=sn(pi*u*.823f)*f*(.031f+.034f*g(a.t,.456f,.086f));
            p.y-=down;
            return Point(p,pine,x,z);
        },false,true);
        for(int side:{-1,1}){
            float freed=a.rise(1.2f);
            auto jawline=[&](float u){
                float x=mix(.738f,last-.022f,u);
                V p=a.peel(x,side*1.723f);
                p.y+=.011f*freed*sn(16*u);
                return p;
            };
            cord(s,jawline,.0043f*freed,.0071f*freed,carbon,Pupil,33,6);
            for(int i=0;i<17;i++){
                V p=jawline(.168f+i*.049f);
                float h=(.019f+.017f*noise(i,side))*freed;
                cylinder(s,p,p-Y*h+Z*.008f*side*freed,.009f*freed,.001f,pearl,Fangs,7);
            }
            float x=1.326f,z=side*.073f;
            V p=a.body(x,z,a.top(x,z));
            orb(s,p,{.033f,.011f*freed,.017f},carbon,Pupil,13);
            s.grid(21,6,Plates,[&](float u,float v){
                float q=tau*u,r=1+v*.58f,px=x+.034f*cs(q)*r,pz=z+.021f*sn(q)*r;
                V d=a.body(px,pz,a.top(px,pz)+sn(pi*v)*.018f*freed);
                return Point(d,olive,px,pz);
            },true);
        }
    }
    void limb(V p,V q,V h,V j,float r,float l,float f,int mat){
        Frame actual=axes(p,cross(Y,q-p),q-p);
        V n=unit(cross(Y,j-h));
        s.grid(19,12,mat,[&](float u,float v){
            float theta=tau*u;
            float width=mix(r,l,v)*(1+.116f*sn(pi*v));
            V surface=n*sn(theta)*width;
            V rest=mix(h,j,v)+surface;
            float y=cs(theta)*width;
            V world=mix(p,q,v)+actual.x*sn(theta)*width+
                    actual.z*mix(y*.071f+min(0.f,y)*.141f,y*.81f,f);
            return Point(world,olive,rest.x,rest.z);
        },true);
    }
    void foot(bool front,int side){
        float x=front?.462f:-1.053f,k=side;
        float f=a.rise(x);
        V r={x,0,mid(x)+span(x)*.891f*k};
        V m={x+(front?-.21f:.187f),0,mid(x)+k*(front?.528f:.613f)};
        V w={x+(front?.079f:-.143f),0,mid(x)+k*(front?.618f:.661f)};
        V p=a.body(x,r.z,.011f);
        float phase=a.advance*7.16f+(front?pi:0)+k*1.54f;
        float stroke=sn(phase)*a.sway;
        float swim=a.swim(x);
        V paw=w+V(a.advance+.181f*stroke,.004f+.032f*f+.148f*pos(cs(phase))*a.sway+a.sink(x),a.wave(x)+k*.038f*f);
        paw+=V(front?-.283f:-.214f,.161f+.076f*cs(phase),-.149f*k)*swim;
        V bend=m+V(a.advance+.157f*stroke,.005f+.137f*f+.093f*a.sway*pos(cs(phase))+a.sink(x),a.wave(x)+k*.106f*f);
        bend+=V(-.162f,.038f,-.121f*k)*swim;
        p.y=mix(.005f,p.y,f);
        limb(p,bend,r,m,.096f,.073f,f,Limbs);
        limb(bend,paw,m,w,.077f,.046f,f,Limbs);
        auto cuff=[&](V p,V h,float radius){
            s.grid(17,11,Leg,[&](float u,float v){
                float b=(v-.5f)*pi;
                V d=V(sn(tau*u)*cs(b),sn(b),cs(tau*u)*cs(b))*radius;
                return Point(p+V(d.x,d.y*mix(.057f,.812f,f),d.z),olive,h.x+d.x,h.z+d.z);
            },true);
        };
        cuff(bend,m,.077f);cuff(paw,w,.059f);
        for(int i=-2;i<=2;i++){
            V d={front?.138f:-.172f,0,i*.043f+k*.036f};
            V tip=paw+d+V(-.094f*swim,-.022f*f+.037f*swim,-.04f*k*swim);
            limb(paw,tip,w,w+d,.024f,.008f,f,Leg);
            V end=tip+d*.146f-Y*.013f*f;
            limb(tip,end,w+d,w+d*1.146f,.009f,.001f,f,Claws);
        }
    }
    void run(){hull();glass(-1);glass(1);jaw();for(int k:{-1,1}){foot(false,k);foot(true,k);}}
};
// Take a plan of the complete sleeping mesh once, including its toes.
// The cut remains in the timbers after the animal leaves the berth.
struct Berth{
    static constexpr int W=2432,H=1408;
    static constexpr float cx=(last+first)*.5f,step=4.675f/W;
    vector<unsigned char> occupied;
    vector<V> contour;
    Berth():occupied(W*H){
        Stage plan(W,H,1,0,'x');
        plan.cam=View(W,H,{cx,32,0},{cx,0,0},32/4.675f,-Z);
        Saurian(plan).run();
        for(auto &p:plan.verts)p.p.y=0;
        plan.raster<false>();
        for(int i=0;i<W*H;i++)occupied[i]=plan.hits[i].t>=0;
        for(int j=1;j<H-1;j++)for(int i=1;i<W-1;i++){
            int k=j*W+i;
            if(!occupied[k])continue;
            V p={cx+(i-W*.5f)*step,0,(j-H*.5f)*step};
            if(!occupied[k-1]){contour.push_back(p);contour.push_back(p+Z*step);}
            if(!occupied[k+1]){contour.push_back(p+X*step);contour.push_back(p+(X+Z)*step);}
            if(!occupied[k-W]){contour.push_back(p);contour.push_back(p+X*step);}
            if(!occupied[k+W]){contour.push_back(p+Z*step);contour.push_back(p+(Z+X)*step);}
        }
    }
    bool hole(V p)const{
        int x=int((p.x-cx)/step+W*.5f),y=int(p.z/step+H*.5f);
        return x>=0&&x<W&&y>=0&&y<H&&occupied[x+y*W];
    }
    void rim(Stage&s){
        for(int i=0;i<int(contour.size());i+=2){
            s.grid(1,1,Cut,[&](float u,float v){return Point(mix(contour[i],contour[i+1],u)-Y*(v*.185f),graphite,u,v);});
        }
    }
};
void deck(Stage&s){
    for(int i=-22;i<=2;i++){
        float o=centre(i);
        float w=board*.5f-.0037f;
        s.grid(9,17,Plank,[&](float u,float v){
            return Point({o+(2*u-1)*w,0,2.376f*v-1.188f},clay,o+(2*u-1)*w,2.376f*v-1.188f);
        });
        for(int k:{-1,1}){
            s.grid(13,3,Seam,[&](float u,float v){
                return Point({o+w*k,-.186f*v,2.376f*u-1.188f},clay,o+w*k,2.376f*u-1.188f);
            });
            s.grid(4,3,Footing,[&](float u,float v){
                return Point({o+w*(2*u-1),-.186f*v,1.188f*k},clay,u,v);
            });
        }
    }
}
void piers(Stage&s){
    for(int k:{-1,1}){
        for(int i=-19;i<=2;i++){
            float o=centre(i);
            for(int j:{-1,1}){
                V p={o+j*.097f,.001f,k*1.016f+.021f*randpm(i,j)};
                orb(s,p,{.014f,.005f,.014f},patina,Stud,10);
                s.stick(p+V(-.009f,.005f,.004f),p+V(.009f,.005f,-.004f),.0017f,carbon,Latch,6);
            }
        }
        for(int i:{-15,-10,-5,2}){
            V d={centre(i),0,k*1.138f};
            float h=.187f+.086f*noise(k,i);
            cylinder(s,d-Y*.812f,d+Y*h,.084f,.079f,clay,Post,20);
            for(int j=0;j<4;j++){
                cord(s,[&](float u){return d+orient(tau*u,h-.153f+j*.029f+.006f*sn(7*u+j),.087f);},.016f,.015f,pale,Hemp,21,6);
            }
        }
    }
    for(int j=0;j<5;j++)cord(s,[&](float u){
        float a=tau*u+1.411f*j;
        float r=.156f-j*.019f;
        return V(-1.831f+cs(a)*r*1.537f,.017f+.009f*j+.016f*sq(sn(2*a)),-.843f+sn(a)*r);
    },.017f,.017f,pale,Rope,52,8);
    cord(s,[&](float u){return cubic(V(-1.613f,.034f,-.821f),V(-1.411f,.041f,-.739f),V(-2.264f,.069f,-1.087f),V(centre(-10),.119f,-1.138f),u);},.017f,.015f,straw,Rope,35,9);
    cord(s,[&](float u){return cubic(V(-1.982f,.014f,-.856f),V(-1.814f,.076f,-.748f),V(-1.559f,.017f,-.663f),V(-1.439f,.014f,-.818f),u);},.016f,.012f,pale,Rope,24,8);
}
void lake(Stage&s,Breath a){
    s.grid(153,117,Lake,[&](float u,float v){
        float x=u*17-8,z=v*13-7;
        float l=len(V(x-end-.23f,z));
        float h=.006f*sn(z*12+3*cs(4*x)-5*a.t)+.013f*window(.521f,.673f,.878f,.992f,a.t)*sn(17*l-a.t*43)*g(l,.37f,.978f);
        return Point({x,level+h,z},mist,u,v);
    });
    for(int i=0;i<182;i++){
        R r{413+89*i};
        float x=(i/182.f)*3.991f;
        float z=r(.094f,.382f)*(i%2?1:-1);
        float onset=.488f+.512f*powf((.183f+x)/5.573f,1/1.438f);
        float age=5.96f*(s.t-onset)-r(.03f,.19f);
        if(age<0||age>.644f)continue;
        V p=V(end+.282f,level,z)+V(age*r(.27f,.773f),age*(r(.386f,2.044f)-4.91f*age),z*1.193f*age);
        if(p.y<level)continue;
        float w=r(.0026f,.0091f);
        orb(s,p,{w,w*1.48f,w},pearl,Drops,7);
    }
}
struct Rubbing{
    Stage&s;Breath a; const Berth&plan;
    V key=unit(V(-.667f,.78f,-.541f));
    V wood(Surface h,float sun,float lit,float raking){
        float x=h.u,z=h.v;
        int id=slat(x);
        bool scaled=h.mat<=Leg;
        float free=scaled?a.rise(x):0.f;
        Grain g(x,z);
        float dark=.357f+.547f*g.graphite+.13f*g.scar+.057f*g.relief;
        float f=n2(x*246,z*38);
        float cross=n2(x*1111,z*923)*(1-.763f*S(.389f,.626f,a.t));
        float soft=n2(x*15,z*21);
        float rub=S(.127f,.799f,dark+.187f*cross);
        V pale=mix(rgb(0xb48852),rgb(0xffecd0),.489f+.272f*randpm(id,4)+.129f*soft);
        V lead=mix(rgb(0x303642),rgb(0x553626),.312f+.134f*randpm(id,12));
        V base=mix(pale,lead,.812f*rub);
        base*=1+.079f*soft+.142f*cross+.124f*f-.216f*g.scar;
        if(g.ring>0)base=mix(base,carbon,g.ring*(.121f+.24f*rub));
        if(scaled){
            if(s.control){
                float y=z*13,v=x*11+.532f*floorf(y);
                float dist=max(abs(frac(y)-.5f),abs(frac(v)-.5f));
                base=mix(pine,olive,S(.523f,.329f,dist))*(1+.211f*soft+.103f*f+.083f*cross);
                if(h.mat==Lid)base=mix(base,straw,.182f);
            }else{
                base=mix(base,mix(base,pine,.331f),free);
                base=mix(base,carbon,g.seam*(.73f-.56f*free));
            }
            if(h.mat==Claws)base=mix(base,carbon,free*.729f);
            if(h.mat==Scutes)base*=1-.136f*free;
        }
        if(h.mat==Plank){
            base*=1-.783f*g.seam;
            float radius=len(V(abs(x-centre(id))-.097f,abs(z)-1.016f));
            base=mix(base,rgb(0x724528),.441f*S(.061f,.013f,radius));
        }
        if(h.mat==Seam)base*=.441f;
        float contrast=.733f+.247f*sun+.148f*lit;
        V pigment=base*contrast;
        if(scaled){
            float pebble=sq(sn(x*39.21f+.28f*soft))*sq(sn(z*58.13f+.19f*f));
            float relief=S(.033f,.002f,pebble);
            pigment*=1-(s.control?.22f:.146f)*relief*free;
            if(h.mat==Snout)pigment=mix(pigment,straw,.297f);
        }
        pigment+=V(71,58,34)*(powf(pos(raking),14.f)*(.198f+g.graphite)*lit);
        return pigment;
    }
    V iris(Surface h){
        float x=h.u*1.212f+.116f*sn(21*a.t)*a.open;
        float y=sn(h.v*pi*.5f)*sqrt(pos(1-sq(h.u)))*.72f;
        float r=len(V(x,y));
        float phi=atan2f(y,x);
        float flecks=.51f*sn(phi*114+2*r)+.27f*sn(181*phi-6*r)+.36f*n2(x*56,y*57);
        V c=mix(rgb(0x4a351b),honey,S(.983f,.293f,r));
        c=mix(c,pearl,S(.754f,.453f,r)*.22f);
        c*=1+.211f*flecks+.14f*sn(37*r+4*flecks);
        c=mix(c,carbon,S(.913f,1.063f,r));
        float slit=abs(x)+.177f*sq(y/.672f);
        c=mix(rgb(0x150d0f),c,S(.119f,.154f,slit));
        float crown=-.321f-.182f*sq(x+.473f)+.043f*n2(x*27,y*5)+.023f*sn(x*167);
        c*=1-.31f*S(.076f,.222f,abs(y)-.29f);
        c=mix(c,mist,.19f*S(crown-.011f,crown+.017f,y)*S(-.151f,-.316f,y));
        c+=V(74,69,57)*S(.374f,.633f,-y-.126f*x);
        c=mix(c,rgb(0xfffadc),.94f*S(.152f,.063f,len(V(x+.282f,y+.37f))));
        c+=V(115,104,92)*g(x,-.509f,.036f)*g(y,-.326f,.188f);
        return c;
    }
    int mw=0,mh=0;
    vector<V> reflected;
    void mirror(){
        if(a.t<.322f)return;
        // Keep the sky and submerged faces out of the reflected bank.
        int w=s.W,h=s.H;
        mw=s.W=max(2,w/3);mh=s.H=max(2,h/3);
        View view=s.cam;
        s.cam.f.p.y=2*level-view.f.p.y;
        s.cam.f.x.y*=-1;s.cam.f.y.y*=-1;s.cam.f.z.y*=-1;
        s.cam.lens*=float(mw)/w;s.cam.w2=mw*.5f;s.cam.h2=mh*.5f;
        s.raster<false>();
        reflected.assign(mw*mh,{});
        for(int i=0;i<mw*mh;i++)if(s.hits[i].t>=0){
            Surface h=s.surface(s.hits[i]);
            if(h.p.y<level)continue;
            V c=h.mat<=Leg?rgb(0x635141):h.mat==Cut?rgb(0x302d22):h.c;
            reflected[i]=c*(.648f+.241f*dot(h.n,key));
        }
        s.W=w;s.H=h;s.cam=view;
    }
    V water(Surface h,float shadow,int ix,int iy){
        V p=h.p;
        float x=p.x,z=p.z,t=a.t;
        float along=abs(z)-.186f-.17f*abs(x-end);
        float impact=g(x,end+.217f,.544f)*window(.496f,.571f,.889f,.97f,t);
        float wake=g(along,0,.238f)*S(end-.23f,end+.561f,x)*S(1.72f+.973f*a.advance,1.478f+.479f*a.advance,x);
        float radius=len(V(x-end-.22f,z));
        float top=.123f*sn(15*x+11*t)+sn(39*z+.67f*sn(7*x-5*t)+1.25f*n2(9*x,14*z)-7*t);
        float crest=sn(29*radius-93*t)*impact+sn(28*along-51*t)*wake;
        float purl=n2(18*x,43*z);
        float undulation=.209f*top+.374f*purl+.41f*crest;
        float glare=g(x,-1.82f+.276f*sn(6*z),1.718f)*S(-.472f,-2.5f,z);
        V w=mix(rgb(0x143536),rgb(0xa1c0b8),.427f+.132f*undulation-.117f*sn(2*x-z)+.112f*S(.233f,-1.428f,z));
        w=mix(w,pearl,glare*.67f);
        if(crest+undulation>1.107f)w=mix(w,pearl,.693f);
        if(top+.47f*purl>.981f)w+=V(31,29,25)*(.236f+glare);
        if(mw){
            float spread=mw/384.f;
            float dx=spread*(1.16f*sn(13*x+6*t)+3*undulation+crest*2.217f);
            float dy=spread*(1.712f*top+1.59f*sn(8*x+11*z)-2.594f*purl+3.174f*crest);
            V c=sample(reflected,mw,mh,ix*float(mw)/s.W+dx,iy*float(mh)/s.H+dy);
            w=mix(w,c,.428f*S(3.f,26.f,lum(c)));
        }
        float rip=abs(sn(18*radius-49*t+.233f*purl));
        float edge=S(.203f,.069f,rip);
        float burst=window(.589f,.658f,.901f,.993f,t);
        w=mix(w,pearl,burst*g(radius,.415f,.714f)*edge*.443f);
        float inHole=S(end+.42f,end-.02f,x)*S(1.51f,1.04f,abs(z));
        w*=1-.61f*inHole;
        // A nail cannot cast through the plank it fastens. Test the
        // light's intersection with the real, perforated deck plane.
        V cast=mix(p,s.light.f.p,-p.y/(s.light.f.p.y-p.y));
        if(cast.x<end&&abs(cast.z)<1.188f&&!plan.hole(cast))shadow=0;
        w*=.663f+.364f*shadow;
        return w;
    }
    V shade(Surface h,int x,int y){
        float sun=.451f+.549f*dot(h.n,key),lit=s.visibility(h.p,.013f);
        float edge=pos(dot(h.n,h.view));
        float spec=pos(dot(h.n,unit(h.view+key)));
        V c=h.c;
        int m=h.mat;
        if(m==Eye)return iris(h);
        if(m==Lake)return water(h,lit,x,y);
        if(m==Drops)return pearl;
        if(m==Cut)return mix(rgb(0x211a17),clay,S(-.183f,0.f,h.p.y))*(.527f+.331f*sun+.187f*n2(h.p.x*94,h.p.y*27));
        if(m==Stud)return mix(patina,pearl,.241f+spec*.454f);
        if(m==Pupil||m==Fangs)return c*(.792f+.147f*lit);
        if(m==Plank||m==Seam||m==Snout||m==Belly||m==Limbs||m==Leg||m==Claws||m==Plates||m==Scutes||m==Lid)c=wood(h,sun,lit,spec);
        else if(m==Hemp||m==Rope)c*=.771f+.173f*sn(327*h.u+179*h.v)+.147f*n2(h.p.x*34,h.p.y*82);
        else if(m==Post||m==Footing)c*=.837f+.161f*n2(h.p.x*126,h.p.y*8);
        V col=c*(.386f+.491f*sun+.204f*lit+.081f*edge);
        col+=V(23,18,12)*(1-edge);
        col+=V(41,52,64)*sq(1-edge);
        return col;
    }
    void draw(){
        mirror();lake(s,a);
        s.shadows(1654,key*17+X*.144f,{},2.49f);
        s.raster<true>();s.raster<false>();
        vector<Hit> under;under.swap(s.hits);
        deck(s);s.raster<false>();
        s.color.assign(s.w*s.h,{});
        V centre=a.body(eyeX,eyeZ,a.top(eyeX,eyeZ)+.032f);
        float focal=dot(s.cam.f.z,s.cam.f.p-centre);
        float aperture=1-S(.307f,.486f,a.t);
        vector<float> coc(s.w*s.h);
        for(int y=0;y<s.H;y++)for(int x=0;x<s.W;x++){
            int i=x+y*s.W;
            V c=mist;
            if(s.hits[i].t>=0){
                Surface h=s.surface(s.hits[i]);
                if((h.mat==Plank||h.mat==Seam)&&plan.hole(h.p)&&under[i].t>=0)h=s.surface(under[i]);
                if(aperture>0){
                    float delta=abs(focal-dot(s.cam.f.z,s.cam.f.p-h.p));
                    coc[x/s.ss+y/s.ss*s.w]+=S(.048f,.201f,delta)*aperture/sq(float(s.ss));
                }
                c=shade(h,x,y);
            }
            float edge=sq((x-.5f*s.W)/s.W)+sq((y-.5f*s.H)/s.H);
            s.color[x/s.ss+y/s.ss*s.w]+=c*((1-.318f*edge)/sq(float(s.ss)));
        }
        if(aperture>0){
            vector<V> diffuse=s.blur(s.color,max(1,int(s.w*.0043f)),2);
            for(int i=0;i<s.w*s.h;i++)s.color[i]=mix(s.color[i],diffuse[i],coc[i]);
        }
    }
};
void run(Stage&s){
    static Berth plan;
    Saurian crocodile(s);Breath a=crocodile.a;float t=s.t;
    float reveal=S(.291f,.603f,t),track=window(.514f,.728f,.811f,.97f,t);
    V centre=a.body(eyeX,eyeZ+.023f*(1-reveal),a.top(eyeX,eyeZ)+.033f);
    V wide={-.546f+.746f*track,-.03f,-.022f};
    V focus=mix(centre,wide,reveal);
    float width=.509f+.052f*sn(11*t)+5.161f*reveal+.195f*track;
    float angle=1.006f-.274f*sn(5*t)-.306f*reveal;
    float az=.612f-.737f*S(.01f,.539f,t)+.082f*sn(t*6);
    V eye=focus+orient(az,width*sn(angle),width*cs(angle));
    s.cam=View(s.W,s.H,eye,focus,1.073f,Y+X*(.112f-.071f*reveal));
    crocodile.run();plan.rim(s);piers(s);
    Rubbing frame{s,a,plan};frame.draw();
}
}
