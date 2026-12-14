#pragma once
#include "studio.hpp"

namespace voltage {
constexpr V honey=rgb(0xff8241),magenta=rgb(0xfa276f),pale=rgb(0xffedbc),violet=rgb(0x773efe),rose=rgb(0xf94494);
struct Scene{
    Stage& s;
    float t,arc,fuzz,charge,lean,approach,panic,retry,nearTips;
    Actor girl,guy;
    V ends[2],centre;
    float e(std::initializer_list<std::pair<float,float>> k){return easing(t,k);}
    Scene(Stage& stage):s(stage),t(s.t),girl{s},guy{s}{
        charge=e({{0,.07},{17,.21},{37,.39},{52,.72},{60,.86},{64,1},{69,.83},{75,.34},{93,.14},{117,.18},{136,.71},{143,1}});
        fuzz=e({{0,.07},{34,.22},{49,.29},{59,.49},{63,.37},{71,1.12},{76,.95},{83,1.04},{94,.88},{109,.73},{121,.43},{136,.61},{143,.69}});
        arc=window(58,63,70,76,t)+.68f*S(141,144,t);
        lean=e({{0,0},{13,.12},{25,.31},{48,.73},{63,1},{65,.99},{70,.68},{78,-.36},{85,-.17},{98,.018},{109,.1},{116,.16},{135,.69},{143,.986}});
        approach=window(0,63,66,79,t)+S(113,143,t);
        panic=window(65,72,81,101,t);
        retry=S(106,141,t);
        for(int i=0;i<2;i++)poseActor(i?guy:girl,i);
        centre=(ends[0]+ends[1])*.5f;
        nearTips=S(52,20,len(ends[0]-ends[1]));
        auto aim=[&](Actor& a,Actor& other,int i){
            float d=i?-1:1;
            V eye=other.skull(-d*27,7,78),smile=other.skull(0,-48,72);
            V curl=a.skull(30*d,184,157);
            V target=mix(eye,smile,window(i?18:10,i?21:14,i?33:26,i?35:30,t));
            target=mix(target,centre,window(i?58:60,63,76,80,t));
            target=mix(target,curl,window(i?89:79,i?92:83,i?101:93,i?105:96,t));
            a.gaze=target;
        };
        aim(girl,guy,0);aim(guy,girl,1);
    }
    void poseActor(Actor& a,int i){
        float d=i?-1:1;
        float late=i?1.f:0.f;
        a.age=.16f;a.makeup=i?.0f:.81f;a.bridge=i?1.08f:.88f;a.wide=i?.47f:-.36f;
        a.eyeSize=i?1:1.031f;a.leanness=i?.61f:.12f;a.mass=i?.58f:0;
        a.skin=i?rgb(0xce7642):rgb(0xba5790);a.brow=i?rgb(0x472344):rgb(0x521152);
        a.flush=i?rgb(0xbb4732):rgb(0xee1f6c);a.rouge=i?rgb(0xa83442):rgb(0xe72b75);
        a.iris=i?rgb(0xf99e40):rgb(0xe85ce3);a.sclera=rgb(0xffdeb5);
        float y=d*e({{0,-12},{20,-8},{52,-5},{63,-.11},{66,.01},{77,-17},{88,-12},{96,-7},{115,-12},{135,-3},{143,.01}});
        float side=d*(.99f+.39f*approach-.18f*panic+.072f*sn(.091f*t+3*late));
        float bend=d*(-.04f-.13f*approach+.13f*panic)-.21f*g(t,91+late*4,8)+.067f*sn(.126f*t+i);
        float tip=.07f*sn(.087f*t+.36f*i)+d*(.11f*approach+.19f*panic)-.089f*retry;
        float spacing=9.2f+57*(1-lean)+5*sn(t*.135f+i)*(1-approach);
        V target(-spacing*d,y+5+9*panic,d*(2.2f+18*(1-approach)));
        Frame h=pose({},side,bend,tip);
        if(const char* test=getenv("STUDY_PROFILE"))h=pose({},d*atof(test),bend,tip);
        // She notices the hair first. He catches her laugh a quarter-second later.
        float answer=t-6.7f*i*window(88,102,115,137,t);
        a.arch=easing(answer,{{0,.22},{16,.49},{28,.18},{43,.39},{59,.05},{65,.12},{72,1.26},{84,.98},{95,-.115},{105,.18},{110,.62},{123,.53},{139,.09}});
        a.aside=d*(.41f*sn(.086f*t+2*i)+g(t,91,11)*.34f);
        a.frown=.41f*g(t,95+i*3,6);
        a.open=easing(answer,{{0,.86},{15,.74},{29,.84},{42,.66},{54,.31},{63,.08},{67,.47},{72,1.42},{80,1.21},{85,.91},{96,1.16},{108,.63},{117,.76},{125,.83},{140,.24}});
        float k=t-(i?3:0);
        a.blink=max({window(17,19,20,24,k),window(44,56,62,66,k),window(77,79,80,84,k),window(101,103,104,107,k),window(133,141,143,150,t)});
        a.smile=easing(answer,{{0,i?.39f:.15f},{15,.63},{25,.46},{37,.74},{51,.12},{63,0},{68,-.14},{75,-.47},{88,-.19},{96,.04},{107,.82},{114,1.07},{122,.88},{130,.44},{141,.11}});
        a.pout=e({{0,.21},{12,.08},{32,.02},{44,.35},{59,.98},{65,.97},{69,.41},{75,.46},{88,.17},{95,.27},{106,0},{125,.06},{140,.93}});
        a.laugh=easing(answer,{{0,.19},{14,.05},{25,.32},{41,.08},{56,.04},{66,.08},{72,.93},{83,.36},{97,.018},{104,.28},{111,.78},{116,.42},{122,.61},{128,.18},{140,.01}});
        a.breath=.54f*g(t,73,6)+.31f*g(answer,112,7);
        a.squint=.69f*g(answer,112,10);
        a.shift=1.8f*d*sn(t*.084f)*a.smile;
        V nose=a.front(0,-24);
        h.p=target-h.dir(nose);a.skull=h;
        a.root=V(-181*d+21*d*approach,-104+y*.52f+7*panic+2*sn(.14f*t+i),-37-11*d);
        ends[i]=a.skull(nose);
    }
    void midway(){
        // Wires and bulbs overhead. An observation wheel turns beyond the trestle.
        s.grid(8,16,WALL,[&](float u,float v){
            V c=mix(rgb(0x411244),rgb(0x0e0628),S(.23f,.68f,v));
            return Point({(u-.5f)*2100,(v-.5f)*1560,-1164},c,u*2100,v*1560);
        });
        Frame wheel=pose({-78,-203,-837},-.54f,-.17f,-t*.009f);
        {
            Local r(s,wheel);
            for(int i=0;i<2;i++){
                s.tube(135,5,ARCH,rgb(0x631f62),[&](float u){
                    return V(cs(tau*u)*(271+21*i),sn(tau*u)*(271+21*i),0);
                },4.f);
            }
            for(int i=0;i<32;i++){
                float a=i*tau/32;
                V p(cs(a)*285,sn(a)*285,0);
                s.stick({},p,2.71f,rgb(0x41154f),ARCH,6);
                for(int j=0;j<6;j++){
                    float t=(i+j/6.f)*tau/32;
                    s.egg({274*cs(t),274*sn(t),6},{3.82f,3.82f,3.82f},i%2?rose:violet,LAMP,8,5);
                }
                if(i%2==0)s.egg(p+V(0,-13,0),{14,17,15},magenta*.45f,ARCH,12,7);
            }
        }
        for(int k=0;k<3;k++){
            auto line=[&](float u){return V((u-.5f)*1170,197+81*k-125*sn(u*pi)+62*u,-689+118*k+144*u);};
            s.tube(43,5,ARCH,rgb(0x481233),line,1.71f);
            for(int j=0;j<26;j++){
                V p=line(j/25.f);
                s.stick(p,p-Y*14,2.11f,rose*.35f,ARCH,6);
                s.egg(p-Y*21,{7.6f,10.4f,7.6f},j%3==0?honey:j%3==1?magenta:violet,LAMP,8,6);
            }
        }
    }
    void locks(Actor& a,int i){
        Local head(s,a.skull);
        // Each hair has a persistent direction and a different length. Its root stays
        // on the scalp while the unloaded end lifts and oscillates in the discharge.
        V warm=i?rgb(0xffb126):rgb(0xfe51bb);
        V dark=i?rgb(0x250f22):rgb(0x1e093a);
        auto base=[&](float u,float v){
            float A=cs(u),B=sn(u);
            float y=mix(-1.06f+.97f*A+.25f*sq(A)+.31f*A+.043f*cs(u*4),1.5707f,v);
            return V((i?85:80)*B*cs(y),13+103*sn(y),-4+87*A*cs(y));
        };
        s.grid(94,25,HAIR,dark,501,241,[&](float u,float v){return base(tau*u,v);},true);
        int n=i?570:690;
        for(int j=0;j<n;j++){
            float u=tau*noise(j,101,i),v=.92f*noise(j,102,i);
            V p=base(u,v),normal=unit(p-V(0,9,-12));
            float k=noise(j,19,i),A=sn(u),B=cs(u),C=sn(13*u+v*12);
            float F=fuzz*(.65f+.36f*noise(j,11,i));
            float length=(i?29+31*k:57+66*k)*(1-.71f*pos(B)*S(.31f,.0f,v));
            V tug=unit(V(A*.59f-.57f, i?.29f: -1+.68f*B,-1.41f-.66f*B));
            V pull=unit(normal+V(-.17f,.62f,-.07f));
            float gain=S(.07f,1,F);
            V guide=unit(cross(tug,pull));
            V dir=unit(mix(tug,pull,gain)+guide*(.35f*sn(pi*gain)*S(-.5f,-1,dot(tug,pull)))) * length;
            float phase=3.71f*j+t*.046f+F*.67f;
            V across=unit(cross(normal,tug));
            auto hair=[&](float x){
                V b=p+dir*x+normal*(17*sn(pi*x)+4);
                float curl=sn((i?12:7)*x+phase);
                b+=across*(x*(6+5*F)*curl);
                b+=Y*(x*x*(-11+9*F+6*sn(.21f*t+j)));
                b+=normal*(4*x*cs(13*x+phase));
                return b;
            };
            bool fire=!s.control&&(j%6==2||k>.89f);
            float core=.42f+.82f*noise(j,1);
            V value=fire?warm*(core*(.76f+.24f*F)):mix(dark,warm,.05f+.28f*k);
            s.tube(16,4,fire?GLOW:HAIR,value,hair,[&](float x){
                return (.17f+(fire?.66f:1.52f)*(1-x*x))*(.74f+.31f*k);
            });
            if(fire&&k>.77f){
                float r=.56f+F*.63f;
                s.egg(hair(1),V(r,r,r),pale*(.74f+.56f*F),GLOW,6,4);
            }
        }
    }
    void person(Actor& a,int i){
        float d=i?-1.f:1.f;
        // The hem, collar and sternomastoid share an inclined axis, including the recoil.
        auto seam=[&](float u,float v,float extra){
            V hip=a.root-Y*26,ear=a.skull(0,-31,-14);
            V axis=unit(ear-hip),sec=unit(mix(X,a.skull.x,.57f*v));
            V front=unit(cross(sec,axis)),side=unit(cross(axis,front));
            float phi=u*tau;
            float r=(i?38:31)+6*sq(1-v)+4*sq(v)+extra;
            return mix(hip,ear,v)+(side*sn(phi)+front*(.94f*cs(phi)))*r;
        };
        s.grid(55,21,FACE,a.skin,230,154,[&](float u,float v){return seam(u,v,0);},true);
        for(int j=-4;j<(i?7:3);j++){
            float top=.25f+.035f*j;
            s.tube(40,6,CLOTH,i?rgb(0x472649):rgb(0x8e376c),[&](float u){return seam(u,top,4.f);},3.9f);
        }
        {
            Local h(s,a.skull);
            a.head();
            if(!i){
                V ear(-78,-25,1);
                Local l(s,pose(ear,-.84f,.04f,-.13f+.16f*sn(.21f*t)+.32f*g(t,74,6)));
                s.egg({},{4,4,4},pale,GEM,14,10);
                s.tube(37,8,GEM,pale,[&](float u){return V(15*sn(tau*u),-17+17*cs(tau*u),0);},1.37f);
                for(int j=0;j<16;j++){
                    float ang=j*tau/16;
                    s.egg({15*sn(ang),-17+17*cs(ang),0},{1.64f,1.64f,1.64f},magenta,GLOW,8,5);
                }
            }
            if(i){
                // A faint stubble rooted on the jaw.
                for(int k=0;k<241;k++){
                    float x=10+52*noise(k,19),y=-27-54*noise(k,22);
                    if(x>a.shape(y).x-4||(y>-64&&x<29))continue;
                    V p=a.front(x,y,1);
                    s.stick(p,p+V(1.18f,-1.21f,1.33f),.34f,rgb(0x341634),LASH,4);
                }
            }
        }
        locks(a,i);
        Local l(s,pose(a.root,d*.31f,panic*.08f,-d*.14f*approach));
        auto torso=[&](float u,float v){
            float th=tau*u,f=sn(14*th+v*8)+.32f*sn(th*25-7*v);
            float r=36+142*sqrt(v);
            float z=36+67*sqrt(v);
            return V((r+4*f)*sn(th),17-136*v+3*f-7*cs(th),(z+7*f)*cs(th));
        };
        s.grid(102,21,CLOTH,[&](float u,float v){
            return Point(torso(u,v),i?rgb(0x371345):rgb(0x612579),u*581,v*246);
        },true);
        for(int k=0;k<18;k++){
            float u=k/18.f;
            s.tube(16,4,i?MATTE:GLOW,i?honey*.61f:magenta*.61f,[&](float v){
                return torso(u+.02f*sn(v*4*pi),.04f+.46f*v)+Y*3;
            },.81f);
        }
    }
    void bolt(V a,V b,float width,float amplitude,int seed,V color){
        // The lightning itself is a forked bundle of glowing, tapered 3D filaments.
        auto point=[&](float u){
            float n=u*mix(17.f,5.f,nearTips),q=t*.25f+seed;
            float x=(hashnoise(n,q,31)-.5f)+.38f*(hashnoise(29*u,t*.4f,seed)-.5f);
            float y=(hashnoise(n,q,57)-.5f)+.31f*(hashnoise(37*u,t*.42f,seed)-.5f);
            x+=nearTips*(seed==13?.18f:-.21f);
            return mix(a,b,u)+V(0,x,y)*(amplitude*sn(u*pi));
        };
        s.tube(31,7,HALO,color,point,[&](float u){
            return width*(.31f+.77f*sn(pi*u)+.62f*sq(cs(27*u+t)));
        });
        for(int k=0;k<5;k++){
            V p=point(.23f+.14f*k);
            float phi=seed+k*2.39996f+.16f*t;
            V q=p+V(cs(phi),sn(phi),.31f*sn(phi*4))*(4.2f+5.81f*width);
            s.tube(9,4,HALO,color,[&](float u){
                return mix(p,q,u)+V(-2.7f*sn(phi),3.1f*cs(phi),0)*sn(pi*u)*sn(12*u+t);
            },[&](float u){return width*.64f*(1-u);});
        }
    }
    void discharge(){
        if(s.control||arc<.01f)return;
        float core=arc*(1-.54f*nearTips);
        bolt(ends[0],ends[1],1.12f*core,14.f,13,V(393,385,499));
        bolt(ends[0],ends[1],.46f*core,23.f,26,V(336,153,419));
        for(int k=0;k<35;k++){
            float r=pos(t-64-5*noise(k,17));
            float f=(4+6*noise(k,22))*r;
            float a=k*2.399963f;
            V q=unit(V(cs(a),sn(a),.61f+randpm(k,17)));
            if(f>.13f)s.stick(centre+q*f,centre+q*(f+4),.63f*arc,pale*1.4f,HALO,4);
        }
    }
    V shade(const Surface& p,int x,int y){
        V c=p.c,n=p.n,v=p.view;
        auto m=p.mat;
        if(m==ARCH||m==WALL)return c;
        if(m==LAMP)return c*.86f;
        if(m==GLINT)return c*1.43f;
        if(m==HALO)return c*1.41f;
        if(m==GLOW)return s.control?c*.32f:c*(.84f+.54f*charge+.39f*sn(p.u*.39f-t*.34f));
        V l=unit(V(27,212,122)-p.p),key=unit(V(-.54f,.58f,.45f));
        float f=pos(dot(n,v)),rim=sq(1-f);
        float d=-s.cam.f.inverse(p.p).z;
        float ao=edges(s,x,y,d,6);
        float ndl=pos(dot(l,n)*.83f+.17f);
        float occ=softShadow(s,p.p,1.7f,.31f,1.14f);
        V out=c*(V(.11f,.13f,.21f)+V(.82f,.73f,.76f)*ndl*occ+V(.37f,.21f,.35f)*pos(dot(key,n)));
        bool eye=m==EYE;
        if(eye)out=mix(out,c,.51f);
        if(m==GEM)out+=pale*.47f;
        float spec=sharp(dot(unit(l+v),n),m==HAIR?14:49);
        out+=pale*(spec*(m==LIPS||eye?.66f:.21f));
        if(!s.control){
            float u=p.u,vv=p.v;
            float left=S(39,-39,p.p.x);
            V fl=mix(honey,rose,left);
            V back=unit(V(p.p.x>0?1.f:-1.f,.51f,-.77f));
            float edge=pos(dot(back,n));
            out+=violet*(sharp(edge,3.f)*.55f);
            V to=centre-p.p;
            float r=len(to);
            float current=charge*(.54f+.61f*arc);
            float spark=(1/(1+sq(r*.026f)))*pos(.52f+.48f*dot(n,unit(to)))*(1-.26f*nearTips*arc);
            out+=V(239,183,241)*(spark*current*.54f);
            out+=fl*(rim*(.59f+.36f*charge));
            // Swirling voltage: fine luminous channels skew and branch in face coordinates.
            if(!eye&&m!=LASH&&m!=CREAM){
                float a=hashnoise(u*.09f,vv*.08f,15),b=hashnoise(u*.19f,vv*.21f,23);
                float arg=(u*.67f+vv*.39f+6*sn(.079f*vv+.14f*u)+3.41f*a+.72f*b);
                float stria=powf(.5f+.5f*cs(arg),5.f);
                float tremor=sn(6*a+u*.29f-.096f*vv-t*.25f);
                float fibre=stria*(.69f+.31f*tremor);
                float dye=hashnoise(u*.41f,vv*.44f,44);
                float field=pos(.41f+.67f*edge+.84f*spark+.42f*rim);
                out=out*(.81f+.15f*stria+.16f*dye);
                out+=fl*(fibre*field*(.15f+.63f*current));
                out+=V(188,82,255)*(powf(dye,3)*field*.21f);
            }
        }
        return out*ao;
    }
    void print(){
        if(getenv("STUDY_CONTACT")){
            float hi=-1e6f,lo=1e6f;
            for(float y=-57;y<37;y+=1.f)for(float x=-13;x<=13;x+=.5f){
                V p=girl.skull(girl.front(x,y)),q=guy.skull(guy.front(x,y));
                lo=min(lo,q.x);hi=max(hi,p.x);
            }
            fprintf(stderr,"frame %d, x gap %.3f mm, tips %.3f mm\n",int(t+.5f),lo-hi,len(ends[1]-ends[0]));
        }
        V eye(-83+142*S(0,132,t),-33+52*S(0,75,t),842-111*approach+103*panic);
        s.cam=View(s.W,s.H,eye,{5*sn(t*.04f),4+11*approach+21*panic,0},1.51f);
        s.shadows(924,{27,212,122},{3,-67,0},.53f);
        midway();person(girl,0);person(guy,1);discharge();
        s.develop([&](auto q,int x,int y){return shade(q,x,y);});
        auto shortBlur=s.blur(s.color,int(.0036f*s.w),2);
        auto distant=s.blur(s.color,int(.0082f*s.w),2);
        vector<V> high(s.color.size());
        for(int i=0;i<s.w*s.h;i++){
            V c=s.color[i];
            high[i]=c*S(81,231,max({c.x,c.y,c.z}));
        }
        auto light=s.blur(high,int(.006f*s.w),2);
        auto aura=s.blur(high,int(.023f*s.w),3);
        V flash=s.cam.screen(centre)/float(s.ss);
        for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
            int i=y*s.w+x;float d=1/max(1e-7f,s.z[i]);
            V c=mix(s.color[i],distant[i],.958f*S(947,1101,d));
            if(!s.control){
                float radial=(sq(x-flash.x)+sq(y-flash.y))/sq(.055f*s.w);
                float narrow=nearTips*arc*S(2.2f,.47f,radial);
                c+=mix(light[i],shortBlur[i]*.46f,narrow)*V(.23f,.19f,.23f)
                   +aura[i]*V(.18f,.09f,.19f)*(1-.81f*narrow);
                c+=shortBlur[i]*.046f;
            }
            c*=1-.73f*sq(x/float(s.w)-.5f)-.51f*sq(y/float(s.h)-.5f);
            s.color[i]=curve(c)+white*(1.9f*randpm(x,y));
        }
    }
};
inline void run(Stage& s){Scene(s).print();}
}
