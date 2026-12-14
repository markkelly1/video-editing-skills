#pragma once
#include "gouge.hpp"
namespace grain {
struct Leviathan:Cut{
    Leviathan(Stage& s):Cut(s){}
    void eye(){
        V p(77,99,cheek(77,99)+1);
        Local r(s,pose(p,.135f,-.275f,.13f));
        auto oval=[](float a){
            return V(65*cs(a),51*sn(a)*(1-.15f*cs(a)),26+4*sn(a)+7*cs(a));
        };
        s.egg({0,7,-3},{91,76,46},shell,WOOD,53,39);
        s.tube(92,16,MATTE,roast,[&](float u){return oval(tau*u);},12);
        s.tube(92,15,METAL,amber,[&](float u){return oval(tau*u)*.92f+Z*13;},3.2f);
        s.egg({0,0,20},{64,51,44},teal,GEM,67,43);
        // A polished shell inlay rides a concealed ball, following the blade.
        float gx=-.32f+.68f*S(8,56,t)-.913f*S(67,89,t)+.403f*S(112,119,t)-.114f*S(129,141,t);
        Frame socket=pose({0,1,13},gx,.36f+.101f*sn(.079f*t)-.21f*resist+.159f*swallow);
        {
            Local orb(s,socket);
            s.egg({0,0,19},{42,44,41},lagoon,IRIS,59,31);
            s.grid(87,19,GEM,[&](float u,float v){
                float h=21+19*v;
                return Point(polar(tau*u)*h+Z*(19+sqrtf(1774-h*h)),mix(amber,turq,v),u,v);
            },true);
            s.egg({0,0,49},{26,33,16},black,IRIS,52,26);
            for(int j=0;j<2;j++){
                V h(j?-11:9,j?15:19,j?62:61);
                s.egg(h,j?V(4,5,3):V(8,6,4),cream,GLINT,19,12);
            }
            s.egg({15,-11,60},{3,2.9f,2},turq,GLINT,17,10);
        }
        auto brow=[&](float u){
            return cubic(V(-202,42,-52),{-99,8,13},{-33,133,55},{73,46,27},u);
        };
        for(int k=-1;k<=1;k++){
            s.tube(77,17,k==0?WOOD:MATTE,k==0?shell:k==1?cherry:roast,[&](float u){
                return brow(u)+V(0,k*16.f-29*resist*u+13*swallow*sn(pi*u),-3*k*k*1.f);
            },[&](float u){return 3+(k==0?24:6)*sn(pi*u)+9*u;});
        }
        s.tube(79,29,WOOD,shell,[&](float u){
            return oval(pi+pi*u)+V(-3,-19,1)+V(-38,20,-17)*p4(1-u);
        },[](float u){return 7+9*sn(pi*u);});
        for(int i=0;i<9;i++){
            float a=pi+.33f+.286f*i;
            V c=oval(a)+V(0,-20,16);
            s.egg(c,{5,4,5},i%2?turq:amber,i%2?GEM:METAL,17,9);
        }
        // Upper lid is carved as a sliding, scalloped shutter.
        float blink=g(t,30,2.08f)+g(t,119,2.94f)+.452f*resist+.19f*S(123,135,t);
        s.grid(76,18,WOOD,shell,1,1,[&](float u,float v){
            float a=(u-.5f)*pi,b=mix(1.47f,.82f-1.96f*blink,v);
            return V(71*sn(a),61*cs(a)*sn(b),27+66*cs(a)*cs(b));
        });
        s.tube(74,8,MATTE,roast,[&](float u){
            float a=(u-.5f)*pi,b=.82f-1.96f*blink;
            return V(71*sn(a),61*cs(a)*sn(b),27+66*cs(a)*cs(b));
        },[](float u){return .95f+2.8f*sn(u*pi);});
    }
    void snout(){
        V p(265,38,77);
        Local f(s,pose(p,-.21f,.03f,.16f));
        s.egg({5,0,0},{119,85,96},shell,WOOD,68,44);
        for(float d:{-1.f,1.f}){
            V m(71,39,51*d);
            s.egg(m,{63,62,46},shell,WOOD,47,30);
            Local n(s,pose(m,.44f*d,-.26f,.59f));
            s.egg({8,4,42*d},{35,20,7},roast,MATTE,39,17);
            s.tube(69,12,WOOD,shell,[&](float u){
                float a=u*tau;return V(8+39*cs(a),4+24*sn(a),39*d);
            },8.f);
            s.tube(67,11,METAL,amber,[&](float u){
                float a=u*tau;return V(8+33*cs(a),3+19*sn(a),46*d);
            },2.3f);
        }
        s.tube(58,19,WOOD,shell,[](float u){
            return cubic(V(-98,47,-16),{-14,76,-17},{51,142,7},{42,169,-22},u);
        },[](float u){return 39*(1-u)+3;});
    }
    void mouth(){
        auto smile=[&](float u,float v){
            float h=sn(pi*u);
            V p=lipCentre(u);
            p.y+=h*mix(-69-112*part+118*bite,42+68*part-63*bite,v);
            p.z=max(p.z,cheek(p.x,p.y)+7)+9+11*sn(pi*v)-part*(86*S(0,.135f,v)*S(1,.88f,v))*S(.02f,.21f,h);
            return p;
        };
        s.grid(128,54,MATTE,[&](float u,float v){
            return Point(smile(u,v),mix(black,roast,.27f+.66f*sq(1-v)));
        });
        for(float d:{0.f,1.f}){
            V p=smile(d,.5f);
            s.egg(p,{19,18,12},shell,WOOD,27,19);
            s.tube(52,12,WOOD,shell,[&](float u){
                float a=1.68f*pi*u,r=31-23*u;
                return p+V((2*d-1)*sn(a)*r,cs(a)*r,10*u);
            },[](float u){return 10-4*u;});
        }
        for(int d:{-1,1}){
            auto lip=[&](float u){return smile(u,d>0?1:0)+Z*3;};
            s.tube(91,19,WOOD,shell,lip,[&](float v){return 7+(d<0?16:8)*sn(pi*v);});
            s.tube(91,9,MATTE,cherry,[&](float v){return lip(v)+Y*(d*11.f)+Z*9;},
                [](float v){return 3+4*sn(pi*v);});
            for(int j=0;j<=10;j++){
                float u=(j+(d<0?.67f:.88f))/12;
                if(d>0&&j>=3&&j<=7)continue;
                V p=lip(u),k=mix(cream,shell,noise(j,d));
                float l=(d<0?30+8*part:29)+(j==9&&d>0?48:0);
                if(d>0)l*=1-.31f*part*window(.11f,.22f,.61f,.76f,u);
                s.tube(21,23,CREAM,k,[&](float a){
                    return p+V(-12*sq(a),-l*d*a,9+19*a-21*a*a);
                },[](float v){return 12*sqrtf(1-sq(v))*(1-.8f*v)+1.2f;});
            }
        }
        s.tube(52,17,LIPS,rgb(0x9e3241),[&](float u){
            V q=smile(.17f+u*.74f,.109f);return q+V(0,0,8*sn(pi*u));
        },[](float u){return 24*sn(pi*u);});
        auto jaw=[&](float u){return smile(u,0)+V(0,-19,-17);};
        s.tube(74,25,WOOD,shell,jaw,[](float u){return 23+20*sn(pi*u);});
        for(int i=0;i<13;i++){
            float a=.071f*i;
            V q=jaw(a);
            s.tube(28,11,WOOD,shell,[&](float u){
                 return q+V(-72*u+23*sn(u*pi),-83*u,-21+56*sn(u*pi));
            },[](float u){return 23*(1-u)+1;});
        }
    }
    void crest(){
        for(int i=0;i<12;i++){
            float a=i/11.f;
            V p=mix(V(-317,-84,-13),V(164,199,-25),a)+V(-75,113,34)*sn(pi*a);
            V q=mix(V(-487,-127,-79),V(125,391,-101),a)+V(-43,126,-36)*sn(pi*a);
            V side=unit(cross(q-p,Z));
            auto fin=[&](float v){
                return cubic(p,p+V(-76,31,168),q+V(82,-35,88),q,v);
            };
            s.tube(47,24,WOOD,shell,fin,[](float u){return 59*(1-u)+1.2f;});
            for(float d:{-1.f,1.f}){
                s.tube(47,8,d<0?MATTE:METAL,d<0?cherry:amber,[&](float u){
                    return fin(u)+(side*(d*21)+Z*54)*(1-u);
                },[](float u){return 4-3*u;});
            }
        }
        for(int j=0;j<8;j++){
            float h=(j%2)*.79f+1.83f,sign=j%2?1.f:-1.f;
            V c(-242+74.f*(j%4),j<4?106.f:-148.f,0);
            c.z=cheek(c.x,c.y)+7;
            auto curl=[&](float u){
                float a=sign*(h+tau*u*1.14f),r=53-49*u;
                V q=c+V(cs(a),sn(a),0)*r;
                q.z=cheek(q.x,q.y)+14+11*u;
                return q;
            };
            s.tube(79,17,WOOD,shell,curl,[](float u){return 18-11*u;});
            s.tube(73,8,MATTE,j%2?teal:cherry,[&](float u){return curl(u)+Z*(17-11*u);},2.1f);
        }
    }
    void room(){
        s.grid(33,17,WALL,shell,1,1,[](float u,float v){return V(3700*u-1750,2090*v-701,-774);});
        s.box({0,-412,-78},{1320,35,622},lagoon,TILE);
        // The workshop is still. Both ends of the steel spring stay bolted down.
        V foot(-97,-345,-13),cap=head({-81,-118,27});
        auto turned=[&](V p,float y,float w,float swell,V c,Material mat){
            s.tube(19,61,mat,c,[&](float v){return p+Y*y*v;},[&](float v){return w+swell*sn(pi*v);},X);
            s.grid(61,3,mat,c,108,40,[&](float v,float r){return p+Y*y+course(tau*v)*r*w;},true);
        };
        turned(foot-Y*32,21,111,8,lagoon,HAIR);
        turned(foot-Y*13,4,116,2,amber,METAL);
        turned(foot-Y*9,13,94,5,cherry,HAIR);
        turned(foot+Y*3,7,81,3,shell,METAL);
        turned(foot+Y*9,14,63,5,lagoon,HAIR);
        for(int j=0;j<9;j++)s.egg(foot+course(tau*j/9)*71+Y*10,{5,3,5},amber,METAL,9,6);
        auto path=[&](float u){
            return cubic(foot+Y*20,foot+Y*79,cap-head.y*58,cap,u);
        };
        s.tube(48,23,HAIR,roast,path,18.f);
        auto ring=[&](float u){
            float a=5.33f*tau*u;
            V axis=unit(path(u+.003f)-path(u-.003f)),x=unit(cross(axis,Z));
            return path(u)+x*(39*sn(a))+Z*(39*cs(a));
        };
        s.tube(289,13,METAL,amber,ring,8.f);
        s.tube(293,7,METAL,shell,[&](float u){return ring(u)+Y*5.3f+Z*5.7f;},1.54f);
        for(int i=0;i<7;i++){
            V p(-477+121*noise(i,23),-371,13+188*noise(i,77));
            Local f(s,pose(p,i*.77f));
            s.grid(44,4,HAIR,amber,116,18,[&](float u,float v){
                float r=19-13*u;return V(r*sn(u*tau*1.14f),17+r*cs(u*tau*1.14f),31*v+27*u);
            });
        }
        for(int j=-4;j<7;j++){
            V p(j*230.f,-125,-622);
            s.stick(p-Y*231,p+Y*921,29,lagoon,ARCH,12);
            for(float h:{-2.f,364.f})s.stick(p+Y*h,p+Y*h+X*230,15,teal,ARCH,9);
            V q=p+V(103,230,-19);
            s.tube(19,11,HAIR,lagoon,[&](float v){return q+Y*v*236;},[](float v){return 13+46*sq(1-v);});
            s.egg(q-Y*41,{79,43,79},shell,LAMP,17,10);
        }
    }
    V timber(V p,float raw,V n){
        float a=p.x*.78f+p.y*.42f-88+.19f*p.z;
        float b=p.y*.92f-p.x*.31f+43+.11f*p.z;
        float r=sqrtf(sq(a*.58f)+sq(b)+4);
        float growth=r+.177f*p.z+7.1f*sn(a*.033f+b*.012f)+2.35f*grit(.026f*a,.024f*b);
        float layer=growth*.047f+.19f*sn(growth*.111f);
        float dark=frac(layer),l=sn(layer*tau);
        float pore=tex(a*.09f,(growth*.74f));
        float longgrain=tex(a*.027f,growth*1.63f)+.37f*tex(a*.39f,growth*2.7f);
        V core=mix(V(111,43,16),V(245,171,77),.57f+.39f*l+.088f*pore);
        core=mix(core,V(81,18,8),.82f*g(dark,.76f,.061f));
        core=mix(core,V(255,198,89),.61f*g(dark,.89f,.069f));
        if(s.control)core=V(184,116,57);
        return mix(core,cream,.095f*raw)*(.975f+.093f*longgrain+.025f*pore);
    }
    void take(){
        float k=S(0,60,t),ease=S(40,65,t);
        float f=-52+153*k-129*ease;
        V at(f,-4+34*k-63*ease,168+10*k);
        V eye=at+V(186+72*k-132*ease,142+147*k-177*ease,812-131*k+198*ease);
        s.cam=View(s.W,s.H,eye,at,.981f+.46f*sn(pi*k)-.121f*ease);
        s.shadows(1536,{393,515,758},{22,13,120},.911f);
        room();
        {
            Local f(s,head);
            sculpt();crest();snout();mouth();this->eye();gouge();shaving();
        }
        s.develop([&](Surface d,int x,int y)->V{
            V p=d.p,n=d.n,c=d.c,r=refl(n,d.view),l=unit(s.light.f.p-p);
            auto m=d.mat;
            if(m==WALL){
                float v=sin(.007f*p.x+.011f*p.y)+.35f*tex(p.x*.019f,p.y*.031f);
                return mix(V(2,17,33),V(37,126,144),sat(.55f+.45f*v));
            }
            if(m==GLINT||m==LAMP)return V(338,269,178);
            if(m==TILE){
                float f=grit(.014f*p.x,.103f*p.z);
                c=mix(lagoon,cherry,.35f+.11f*f);
                c*=.72f+.32f*S(.0f,.023f,frac(p.z*.0065f));
            }
            float k=pos(dot(n,l)),blue=pos(dot(n,unit(V(-.62f,.29f,-.21f))));
            float sh=soft(s,p+n*1.02f,1.1f,1.27f),occ=1-.71f*contact(s,x,y,12);
            float rim=sq(1-dot(n,d.view)),spark=p32(pos(dot(r,l)));
            float stripe=bell((r.x+.54f*r.y+.14f)*9)*S(-.1f,.6f,r.y);
            if(m==STEEL){
                float scratch=tex(.11f*d.u,4*d.v)*.053f;
                V sky=mix(V(37,49,74),V(100,167,181),S(-.19f,.61f,r.y));
                sky+=V(243,199,113)*(bell((r.y-r.x*.42f-.23f)*6)+.35f*bell((r.x-r.y*.6f+.32f)*14));
                sky+=V(234,246,237)*S(-.3f,.91f,r.y)*.81f;
                sky+=V(92,141,222)*(.32f+.46f*sn(.131f*d.v))*(.6f+.4f*cs(.024f*d.u));
                return (sky*(1+scratch)+V(292,253,208)*(stripe+spark+S(19,1,d.u)*.64f))*(occ*(.61f+.39f*sh));
            }
            if(m==WAX)c=timber(c,.75f,n)*.94f;
            else if(m==WOOD)c=timber(head.inverse(p),d.v<.001f?sat(d.u):0.f,n);
            else if(m==GEM)c=mix(c,turq,(.19f+.13f*sn(118*d.u))*(.6f+.4f*sn(272*d.u)));
            else if(m==HAIR)c*=.83f+.19f*grit(.023f*d.u,.29f*d.v);
            float spec=m==GEM||m==IRIS?.84f:m==METAL?1.27f:m==WAX?.54f:m==WOOD?.39f:.16f;
            float bounce=m==WAX?.38f:.17f;
            V base=c*(V(.28f,.17f,.15f)+V(1.12f,.89f,.54f)*k*sh+V(.19f,.59f,.79f)*blue+V(.41f,.36f,.33f)*pos(n.y));
            base+=V(8,44,57)*blue*blue+V(236,127,45)*(rim*bounce+.13f*pos(-n.y));
            if(m==WAX)base+=V(106,56,12)*(.41f+.59f*pos(-dot(n,l)));
            if(m==FUR)base+=V(61,39,9);
            base+=V(255,227,156)*(spec*(.59f*stripe+1.34f*spark*sh+.36f*p8(pos(r.y))))+V(52,137,184)*rim*blue;
            return base*occ;
        });
        finish(s,.174f,174,.419f,1.43f,len(eye-at)-29,10.f);
    }
};
void take(Stage& s){Leviathan(s).take();}
}
