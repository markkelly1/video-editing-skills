#pragma once
#include "player.hpp"
namespace lacquer {
const V henna=rgb(0xb34325),shell=rgb(0xe79b62),copper=rgb(0xd48443),rose=rgb(0xc7342c),night=rgb(0x211222),gold=rgb(0xffcb67),amber=rgb(0x882010),jade=rgb(0x157775);
float swing(float f){
    return g(f,65,10)-1.23f*g(f,79,8)+.87f*g(f,91,8)-.53f*g(f,104,9)+.15f*g(f,118,10);
}
struct Pose {
    float f,shake,relief,pull,calm;
    Frame head,pin;
    V root,finger,shoulder;
    Pose(float f):f(f){
        shake=swing(f);calm=S(110,138,f);pull=S(28,55,f);relief=window(33,53,101,135,f);
        root=V(-58,-177+4*sn(.1f*f),-15);
        V pos(-65-29*shake+16*calm,1+7*sn(.085f*f)-6*relief,14*relief);
        head=pose(pos,-.77f-.39f*shake+.44f*calm+.064f*sn(.15f*f),.055f+.12f*sn(.08f*f)+.13f*S(44,52,f)-.34f*relief-.22f*calm,.01f+.36f*shake-.18f*window(24,34,43,55,f));
        V axis=unit(V(1,.48f,.12f));float drop=S(56,83,f);
        V o=mix(head(63,-9,-111),V(64,-7,-23),S(28,44,f));
        finger=o+axis*(48+123*pull)+V(22,-412,124)*drop;
        pin=pose(finger,.04f,0,.43f-2.03f*S(53,69,f));
        shoulder=root+V(135,-11,36);
    }
};
V curl(const Pose&r,int k,float t,bool brush=false){
    float seed=noise(k,5),lane=randpm(k,68);
    float theta=2.56f+1.47f*lane;
    V root=r.head(68*sn(theta),52+39*seed,65*cs(theta));
    V anchor=r.head(66,-26,-101);
    float a=(t-.19f)*tau*1.18f;
    V turn=anchor+Y*(52*cs(a))+V(34,0,-39)*sn(a)+V(1,0,1)*lane*19;
    V coil=mix(cubic(root,r.head(55,51,-80),r.head(61,53,-112),anchor+54*Y,lin(0,.19f,t)),turn,S(0,.19f,t));
    float b=4.21f*k+33*t;
    coil+=V(cs(b)*11,sn(b)*12,sn(b)*5+8*randpm(k))*S(0,.19f,t);
    float phase=r.f-t*13-3.2f*lane;
    float released=S(47+4*seed,65+4*seed,phase+8*t);
    float sail=1.31f*g(phase,67,10)-1.1f*g(phase,81,8)+.93f*g(phase,95,8)-.54f*g(phase,108,9)+.28f*g(phase,122,9);
    float phi=.14f+lane*.44f+.99f*sail+.11f*sn(11*t+1.38f*k);
    float l=t*(282+seed*132),layer=randpm(k,888);
    V loose=root+V(60*sn(theta)*S(0,.25f,t),8.f,-64+49*layer)*S(0,.31f,t);
    loose+=V(sn(phi),-cs(phi)*(.96f-lane*.09f),.14f*sn(4*t+theta))*l;
    loose+=V(12*sn(t*19+2*layer),8*sn(14*t+k),12*cs(16*t+k))*S(0,.52f,t);
    // Hair is swept behind the neck when the chin turns.
    float crossed=S(137,54,abs(loose.x-r.head.p.x))*S(80,4,loose.y);
    loose.z=mix(loose.z,min(-72.f,loose.z),crossed);
    // Use the unopposed velocity for paint transfer. The visible fibres must
    // curve around the nape before they can fan out below the chin.
    if(!brush){
        float sweep=S(74,81,r.f)*S(138,128,r.f)*S(.015f,.235f,t);
        float x=loose.x-r.head.p.x,y=loose.y-r.head.p.y;
        float turn=sweep*S(86,-2,x);
        float fall=turn*(.32f*pos(48-x)+31*sn(pi*t));
        float lowered=y-fall;
        float gate=turn*S(-192,-114,lowered);
        float dx=x-23;
        loose.x+=gate*.5f*(sqrt(dx*dx+sq(24))-dx);
        loose.y-=fall;
        loose.z=mix(loose.z,min(loose.z,-99.f),turn);
    }
    return mix(coil,loose,released);
}
struct Wet {
    // Velocity of projected locks on a coarse wet ground. Normalise locally so
    // the number of represented fibres cannot change the speed of the stroke.
    static constexpr int w=79,h=55;
    vector<V> drift;
    static V project(V p){return p+V(-.39f,.16f,0)*(p.z+420);}
    Wet(float f):drift(w*h){
        vector<V> sum(w*h);
        for(int age=29;age>=1;age-=2){
            Pose a(f-age),b(f-age+2);
            std::fill(sum.begin(),sum.end(),V{});
            for(int i=0;i<27;i+=3)for(int j=0;j<=9;++j){
                float t=(j+1)*.094f;
                V p=project(curl(a,i,t,true)),q=project(curl(b,i,t,true)),v=(q-p)*.5f;
                float x=(p.x+q.x)*.03125f+.5f*w,y=(p.y+q.y)*.03125f+.5f*h;
                for(int l=max(0,int(y)-14);l<=min(h-1,int(y)+14);l++)
                    for(int k=max(0,int(x)-15);k<=min(w-1,int(x)+15);k++){
                        float r2=sq((k-x)/15.5f)+sq((l-y)/14.5f);
                        float strength=sq(pos(1-r2));
                        sum[l*w+k]+=V(v.x,v.y,1)*strength;
                    }
            }
            for(int i=0;i<w*h;i++){
                V v=sum[i];
                drift[i]=drift[i]*.821f+V(v.x,v.y,0)*(1.88f/(v.z+1.17f));
            }
        }
    }
    V displacement(V p)const{
        V uv=project(p);
        V q=sample(drift,w,h,uv.x*.0625f+.5f*w,uv.y*.0625f+.5f*h);
        q+=sample(drift,w,h,(uv.x-227)*.0625f+.5f*w,uv.y*.0625f+.5f*h)*.56f;
        float k=1/(1+.0037f*len(q));
        return V(q.x*k*1.75f,q.y*k*.84f,0);
    }
};
void room(Stage&s,const Pose&r){
    // Tall ebonised window bars between a velvet curtain and the upholstered back.
    for(int j=-8;j<9;++j){
        V p(j*92,0,-476);
        s.grid(9,64,LAMP,[&](float u,float v){
            float y=-430+801*v;
            V c=mix(rgb(0x278887),rgb(0xf4ecbd),S(-320,168,y));
            c=mix(c,rgb(0xffb43b),.22f*sn(j*1.72f+v*5)+.23f*bell(y*.028f));
            return Point(p+V(93*u,y,0),c,u*93,y);
        });
        for(float x:{-3.f,4.f})quad(s,p+V(x,-21,27),X*3.7f,Y*411,x>0?rgb(0x262840):rgb(0xa76d2d),WALL,2,66);
        for(int k=-2;k<3;++k){
            V d=p+V(46,161*k-52,17);
            for(int l=0;l<4;l++){
                float a=l*pi*.5f;
                V b=X*(38*cs(a))+Y*(53*sn(a)),c=X*(-38*sn(a))+Y*(53*cs(a));
                s.tube(12,5,WALL,rgb(0x3b4757),[&](float u){return d+mix(b,c,u);},1.8f);
            }
            s.egg(d,{9,16,4},jade,WALL,10,8);
        }
    }
    for(float y:{-287.f,-126.f,35.f,196.f,357.f})quad(s,{0,y,-434},X*780,Y*6,rgb(0x1d3341),WALL,97,3);
    for(float d:{-1.f,1.f}){
        s.grid(78,67,WALL,[&](float u,float v){
            float fold=sn(34*u+v*2);
            V p=V(d*(231+391*u+114*sn(v*3)),812*v-492,-385+48*fold);
            return Point(p,mix(amber,henna,.47f+.22f*fold)+gold*(.32f*S(.91f,.96f,cs(89*u))),u*391,v*812);
        });
    }
    s.grid(86,41,WALL,[&](float u,float v){
        float x=892*(u-.5f),y=-365+v*(222+38*cs(u*17));
        float a=sn(u*47)*sn(v*17);
        V p(x,y,-220+51*sn(pi*v)+7*a);
        return Point(p,mix(jade,night,.48f-.19f*a),x,y);
    });
    s.tube(76,9,WALL,gold,[&](float t){return V(892*(t-.5f),-143+38*cs(t*17),-220);},6.4f);
    if(!s.control){
        Wet ground(r.f);
        for(auto&v:s.verts){
            V d=ground.displacement(v.p);
            v.p+=d;
            float pressure=S(19,145,len(d));
            v.c=mix(v.c,mix(night,henna,.47f+.36f*sn(v.p.y*.61f+v.p.x*.03f)),pressure*(.21f+.14f*sn(v.p.y*.7f+v.p.x*.042f)));
            v.u+=.12f*d.x;
        }
    }
}
void hair(Stage&s,const Pose&r,Player&p){
    Local t(s,r.head);
    auto cap=[&](float u,float v){
        float a=tau*u,c=cs(a);
        float low=-54+118*S(-.1f,.67f,c)+13*sn(a*3)*S(-.26f,.8f,c);
        float y=mix(low,104.9f,v);
        V q=p.shape(y);
        float thick=5+8*sn(pi*v)+1.5f*sn(a*33+15*v);
        return V((q.x+thick)*sn(a),y+11*v,mix(q.z-thick,q.y+thick,.5f+.5f*c));
    };
    s.grid(139,51,HAIR,night,522,157,cap,true);
    for(int j=0;j<107;++j){
        float u=j/107.f;
        s.tube(19,6,HAIR,mix(night,henna,.19f+.33f*noise(j,78)),[&](float v){
            return cap(u+.037f*sn(v*pi),v)*1.012f;
        },[&](float v){return 2*sn(pi*v)*(.44f+noise(j,91));});
    }
    for(float d:{-1.f,1.f})for(int j=0;j<6;j++){
        float l=j/6.f;
        wire(s,V(-27,72,53),V(-2+48*d,118-18*l,88-29*l),V(102*d,57,36),V(63*d,2,-46),
             [&](float u){return (4+8*l)*sn(pi*u);},mix(night,henna,.33f*noise(j,17)),HAIR,26,9);
    }
}
void tresses(Stage&s,const Pose&r){
    for(int k=0;k<43;k++){
        V colour=mix(night,rgb(0x873021),noise(k,455)*.78f);
        if(k%7==1)colour=rgb(0xae4626);
        float rad=k<29?16+9*noise(k,7):1.4f+2.5f*noise(k,6);
        s.tube(53,k<29?12:5,HAIR,colour,[&](float t){return curl(r,k,t);},[&](float u){
            return rad*(.44f+.56f*S(0,.13f,u))*S(1,.48f+.42f*noise(k),u)*(.91f+.13f*sn(u*14+k));
        });
        if(k<19)for(int j=0;j<2;++j){
            s.tube(51,4,HAIR,mix(colour,copper,.13f+.54f*noise(j,k)),[&](float t){
                V p=curl(r,k,t);
                float b=k*3+t*4+j*.49f;
                return p+V(cs(b),.45f*sn(b),.83f)*rad*.82f*sn(pi*t);
            },[&](float t){return 1.21f*sn(pi*t);});
        }
    }
}
void hairpin(Stage&s,const Pose&r){
    Frame pin=r.pin;
    {
        Local k(s,pin);
        for(float d:{-1.f,1.f})spool(s,{-121,d*4,0},{16,0,0},.38f,2.71f,gold,METAL,8);
        spool(s,{13,0,0},{36,0,0},4,7,gold,METAL);
        for(int j=0;j<8;++j){
            float a=j*tau/8;
            s.egg({42+13*sn(a),13*cs(a),0},{5.5f,10,4.3f},gold,METAL,12,7,pose({},0,.2f,-a));
        }
        s.egg({42,0,4},{12,12,8},jade,GEM);
        hoop(s,{42,0,6},X*11,Y*11,1.45f,gold,METAL);
    }
    float approach=1-S(0,26,r.f);
    Frame hand=pose(r.finger+V(24,-17,29)*approach,.19f+.23f*S(56,79,r.f),0,.19f-.47f*S(55,81,r.f));
    {
        Local k(s,hand);
        V skin=shell;
        // Tapered metacarpal fan and paired distal phalanges close around the gold stem.
        s.grid(25,26,FACE,skin,143,84,[&](float u,float v){
            float a=tau*u;
            V q=knots<V>(v,{{24,15,-13},{34,21,-17},{39,22,-24},{31,20,-31},{23,16,-34}});
            return V(56+82*v,q.z+q.x*sn(a),-14+q.y*cs(a));
        },true);
        for(int j=0;j<4;++j){
            V start(65+3*j,7-16*j,1-5*j);
            V knuckle(37+3*j,21-14*j,11+2*j);
            V joint(13+7*j,15-15*j+8*approach,14+4*j);
            V tip=j?V(17+6*j,4-14*j,11+4*j):V(1,4+12*approach,8);
            float rad=8.5f-.51f*j;
            wire(s,start,knuckle,joint,tip,[&](float u){return rad*(1-.27f*u);},skin,FACE,18,9);
            s.egg(start,{10,10,10},skin,FACE,11,8);
            s.egg(tip,{rad*.8f,rad*.7f,rad*.81f},skin,FACE,11,9);
            s.egg(tip+V(3.7f,3.4f,4.6f),{7,4.5f,2.1f},rose,LIPS,15,8,pose({},-.22f,.1f,.5f));
        }
        V tip(3,-6-12*approach,-5);
        wire(s,{91,-25,-17},{57,-47,-28},{29,-42,-21},tip,[&](float u){return 18-9*u;},skin,FACE,17,11);
        s.egg(tip,{10,9,9},skin,FACE);
        hoop(s,{50,-17,7},Y*8.8f,Z*9.6f,1.7f,gold,METAL,24,5);
        s.egg({50,-18,17},{5,6,4},jade,GEM,12,8);
        for(int j=0;j<3;++j)hoop(s,V(124+5*j,-34,-14),Y*(29-j),Z*(24-j),2,gold,METAL);
    }
    V wrist=hand(131,-32,-14);
    V elbow=hinge(r.shoulder,wrist,V(.79f,-1,-.42f),233,227);
    s.egg(elbow,{34,35,32},shell,FACE);
    limb(s,r.shoulder,elbow,52,rose,CLOTH,{{.62,.71},{1.11,1.01},{.92,.87},{.85,.77},{.61,.63}});
    limb(s,elbow,wrist,37,shell,FACE,{{.91,.94},{1,.96},{.84,.87},{.69,.66},{.60,.55}});
}
void sitter(Stage&s,const Pose&r) {
    Player p{s};p.skull=r.head;p.root=r.root;p.wide=-.14f;p.skin=shell;p.flush=henna;p.rouge=rose;p.brow=night;p.iris=jade;
    p.age=.13f;p.leanness=.58f;p.bridge=1.19f;
    p.open=.83f+.06f*r.calm;
    p.blink=window(15,18,18,22,r.f)+window(43,59,99,115,r.f);
    p.frown=.57f*(1-r.relief-r.calm);p.arch=.15f+.42f*r.calm;p.aside=.21f;p.smile=.51f*r.calm;
    p.gaze=mix(V(-513,45,429),V(-127,-52,789),S(103,139,r.f));
    p.neck();
    {
        Local t(s,r.head);
        p.head();
        for(float d:{-1.f,1.f}){
            V start(d*80,-27,2);
            s.egg(start,{7,8,8},gold,METAL,16,9);
            V subtend=unit(V(.1f-.61f*swing(r.f-4),-1,.1f))*26;
            V end=start+subtend;
            s.stick(start,end,1.87f,gold,METAL);
            s.egg(end,{8,15,7},jade,GEM,17,12);
            hoop(s,end,X*9,Y*16,1.56f,gold,METAL,22,6);
        }
        for(int i=0;i<126;++i){
            float x=randpm(83,i)*58,y=-10-6*noise(i,8)-9*noise(i,4);
            if(abs(x)<11)continue;
            float rad=.38f+.69f*noise(i,6);
            s.egg(p.front(x,y,.71f),{rad,rad,.31f},henna,FACE,6,4);
        }
    }
    hair(s,r,p);tresses(s,r);
    s.grid(63,32,CLOTH,[&](float u,float v){
        V q=knots<V>(v,{{186,96},{194,98},{182,94},{134,81},{75,58},{52,49},{49,44}});
        float a=tau*u;
        V p=r.root+V(sn(a)*q.x,v*155-99-16*sq(sn(a)),cs(a)*q.y);
        V colour=v>.81f?amber:rose;
        if(v>.92f)colour=gold;
        return Point(p,colour,u*902,v*168);
    },true);
    for(int i=0;i<39;++i){
        float a=i*tau/39;s.egg(r.root+V(sn(a)*73,11-11*sq(sn(a)),cs(a)*61),{5,8,5},gold,METAL,10,7);
    }
    // Puffed velvet sleeves meet the upper arm at the shoulder.
    for(float d:{-1.f,1.f}){
        V seam=r.root+V(d*136,-28,18);
        s.egg(seam,{86,61,79},rose,CLOTH,38,19);
        for(int j=-4;j<=4;++j){
            float a=j*.27f+.19f;
            wire(s,seam+V(0,56,0),seam+V(78*sn(a),68,78*cs(a)),seam+V(114*sn(a),-9,111*cs(a)),seam+V(0,-62,0),[&](float t){return 2.2f*sn(pi*t);},amber,CLOTH,21,6);
        }
    }
    hairpin(s,r);
}
void draw(Stage&s){
    float f=s.t*143;Pose r(f);
    V eye(-91+162*s.t,24*cs(pi*s.t),927-116*s.t);
    V focus(-4-16*r.calm,-26,7);
    s.cam=View(s.W,s.H,eye,focus,1.41f);
    s.shadows(1124,{-475,621,391},{-37,-21,1},1.2f);
    s.def=rgb(0x7f7b53);
    room(s,r);sitter(s,r);
    V key=unit(V(-.57f,.73f,.67f));
    s.develop([&](Surface p,int x,int y){
        V n=p.n,v=p.view;float k=dot(n,key),nv=dot(n,v);
        if(p.mat==LAMP||p.mat==GLINT)return p.c;
        float lit=k>0?s.visibility(p.p+n*.64f,1.05f):0;
        float stroke=grain(.16f*p.u,.05f*p.v);
        float relief=.45f+.58f*S(-.03f,.87f,k)*lit+.12f*n.y+.09f*stroke;
        V c=mix(night,p.c,relief);
        if(p.mat==HAIR){
            float ripple=grain(p.u*.029f,p.v*.33f);
            float light=pow4(pos(dot(unit(v+key),n)));
            c+=henna*(light*.45f+.27f*ripple)+gold*(.17f*S(.66f,.94f,ripple)*light);
            c+=V(54,32,4)*pow4(1-nv);
        }
        if(p.mat==FACE)c+=V(41,23,8)*pow8(satdot(n,unit(key+v)))*lit;
        if(p.mat==GEM||p.mat==METAL)c+=gold*(.54f*pow4(satdot(n,unit(key+v)))+.38f*pow4(1-nv));
        if(p.mat==EYE)c=mix(p.c,c,.37f);
        return c;
    });
    auto old=s.color;float scale=s.w/1024.f;
    for(int y=0;y<s.h;++y)for(int x=0;x<s.w;++x){
        int i=y*s.w+x;
        float u=x/scale,v=y/scale;
        float brush=grain(.033f*u,.033f*v);
        float a=v+.37f*u+8*brush;
        float coarse=grain(u*.046f,a*.154f);
        float stria=grain(u*.103f,a*.51f);
        float r=scale*(.89f*coarse+.56f*stria);
        V c=sample(s,old,x+r,y-.84f*r);
        V past=sample(s,old,x+scale*(5+3*brush),y-2*scale);
        float stroke=.12f+.18f*coarse+.12f*stria;
        c=mix(c,past,stroke);
        c+=V(12,10,10)*(coarse+stria+randpm(x,y)*.44f);
        float fall=1-.14f*sq((u-512)/512)-.11f*sq((v-288)/288);
        s.color[i]=c*fall*1.04f;
    }
}
}
