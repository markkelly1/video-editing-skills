#pragma once
#include "cast.hpp"
namespace beat {
using namespace cast;
constexpr V coral=rgb(0xf5233e),teal=rgb(0x16caca),black=rgb(0x171021),pale=rgb(0xfafff7),violet=rgb(0x4843a1),gold=rgb(0xfcb348);
struct Cue{
    Stage& s;
    float t,beat,drive,cross,dip,retreat,recover,contact,spin;
    V skin=rgb(0xaf603f),hair=rgb(0x221422);
    Frame hip,shoulder,skull;
    V eye,at;
    float fov,roll;
    Cue(Stage& s):s(s),t(s.t){
        beat=sn(pi*(t+1)/12);
        drive=window(14,22,23,31,t);cross=window(41,48,50,61,t);
        dip=window(56,67,70,84,t);retreat=S(66,105,t);
        recover=S(126,143,t);contact=S(97,116,t)-.39f*recover;
        spin=drive*.46f-cross*.54f;
        float bob=24*beat*(1-contact)+5*sn(t*.14f);
        V pelvis(-160+141*drive+124*cross+314*retreat-106*dip+43*beat*(1-retreat),834+bob-129*dip-38*(drive+cross)+20*contact,1015-831*retreat+44*beat*(1-retreat)+78*recover);
        float twist=.93f+spin*.46f-.59f*retreat;
        hip=pose(pelvis,twist,.04f,.054f*beat);
        V shoulders=pelvis+V(32+115*drive+114*cross-71*dip-27*contact,509-33*(drive+cross)-26*dip+7*sn(t*.23f),63-79*retreat+7*contact);
        shoulder=pose(shoulders,twist+spin*.94f,.09f-.05f*retreat,-.083f-.22f*(drive+cross)+.28f*dip+.12f*retreat);
        V p=shoulder(4,131-11*contact,27);
        p+=V(21+31*(drive+cross)+13*contact,-22*drive-12*cross,-79*contact);
        p.z=mix(p.z,112.f,contact);
        skull=pose(p,.82f+.18f*beat*(1-retreat)+.38f*retreat-.43f*recover,.09f+.17f*dip-.3f*contact+.21f*recover,-.08f-.11f*cross+.13f*contact);
    }
    void boots(float d,V ankle,V knee){
        Local l(s,pose(ankle,.98f+d*.34f-.24f*retreat));
        s.grid(29,16,LEATHER,[&](float u,float v){
            float a=tau*u,z=89+143*cs(a),w=47+12*sn(2*a+.64f);
            return Point(V(w*sn(a)*sqrt(pos(1-sq(v))),-59+v*(85-41*S(21,168,z)),89+143*cs(a)*sqrt(pos(1-sq(v)))),mix(coral,pale,S(.14f,.12f,v)),u*560,88*v);
        },true);
        V along=s.F.inverse(knee);
        Local boot(s,vertical({},along));
        s.grid(23,8,LEATHER,coral,284,138,[&](float u,float v){
            float r=44-5*sn(pi*v)+5*v;return V(sn(tau*u)*r,-19+v*125,cs(tau*u)*(r+5)+5);
        },true);
        for(int j=0;j<6;j++)for(float k:{-1.f,1.f})
            s.stick(V(-23*k,13+j*14,41),V(23*k,24+j*14,41),2.9f,pale,CLOTH,5);
        for(int j=0;j<2;j++)ring(s,Y*(81+19*j),X*49,Z*54,4.3f,pale,CLOTH,24,5);
    }
    void legs(){
        for(float d:{-1.f,1.f}){
            float q=d>0?S(63,88,t):S(79,102,t);
            V fixed=V(-159+237*d,59,1000-149*d);
            V end(140+211*d,59,211-54*d);
            V ankle=mix(fixed,end,q)+Y*(93*sn(q*pi));
            V a=hip(91*d,-8,0),b=hinge(a,ankle,unit(hip.z+hip.x*(.29f*d)),425,412);
            limb(s,a,b,ankle,89,54,33,skin,FACE,true,17);
            V calf=mix(ankle,b,.46f);
            cylinder(s,ankle,calf,43,pale,CLOTH,15);
            boots(d,ankle,b);
            s.grid(43,20,SILK,[&](float u,float v){
                float h=tau*u,waist=S(.62f,1,v);
                float r=116+19*sq(v)+9*sn(8*h+spin*(4-3*v))+5*sn(14*h+v*6);
                V p=mix(a,b,.62f*v);
                p+=unit(hip.x*sn(h)+hip.z*cs(h))*r;
                p.y+=47*(1-v)-9*sn(h*4+3*spin)-15*sn(h+4*t*.1f)*v;
                float stripe=S(.903f,.92f,sn(h)*d);
                V c=mix(black,teal,stripe);
                if(v>.94f)c=coral;
                return Point(p,c,u*675,v*304);
            },true);
        }
        Local l(s,hip);
        s.grid(61,15,SILK,[&](float u,float v){
            float a=tau*u,r=1+.035f*sn(13*a+3*v)*S(.74f,0,v);
            return Point(V(205*r*sn(a)*(1-.24f*v),-58+v*208,153*r*cs(a)*(.97f-.22f*v)),v>.51f?pale:black,u*921,v*212);
        },true);
        for(int i=0;i<3;i++)ring(s,Y*(64+29*i),X*(178-8*i),Z*(130-6*i),3.6f,coral,CLOTH);
        for(float d:{-1.f,1.f})s.tube(13,7,CLOTH,black,[&](float v){
            return V(d*(7+26*sn(pi*v)+15*cs(t*.39f)*v),102-v*82,124+v*34+16*sn(pi*v));},3.9f);
    }
    void glove(V wrist,V front,float d){
        Local l(s,aim(wrist,front,shoulder.x*-d));
        // Sculpted thumb gusset, stuffed knuckle envelope and laced cuff.
        auto form=[&](float h,float v){
            float r=cue(v,{{0.f,.51f},{.27f,.62f},{.49f,.88f},{.75f,1.f},{.89f,.91f},{.97f,.57f},{1.f,.01f}});
            return V(79*r*sn(h),92*r*cs(h)-20*sq(v),-15+231*v-16*sq(sn(h))*v);
        };
        s.grid(39,26,LEATHER,[&](float u,float v){
            float a=tau*u;
            return Point(form(a,v),mix(coral,rgb(0x980d2b),S(.13f,.91f,cs(a))*.58f),u*521,v*213);
        },true);
        s.egg({58*d,-29,91},{41,46,72},coral,LEATHER,19,12,pose({},-.22f*d,.41f));
        for(float a:{-1.36f,1.36f})
            s.tube(21,6,LEATHER,rgb(0x921d2a),[&](float v){return form(a,.27f+.708f*v);},1.61f);
        cylinder(s,-Z*27,Z*50,60,black,LEATHER,27);
        for(int i=0;i<3;i++)ring(s,Z*(-24+i*35),X*61,Y*61,4.6f,i==1?coral:pale,CLOTH,24);
        for(int i=0;i<4;i++)for(float k:{-1.f,1.f})s.stick({-14*k,60,-22.f+15*i},{14*k,60,-7.f+15*i},2.1f,pale,CLOTH,5);
        for(float k:{-1.f,1.f})s.tube(13,5,CLOTH,pale,[&](float v){
            float f=t*.26f+k;
            return V(13*k+25*k*sn(pi*v)+12*sn(f+v*2)*v,60+32*sn(pi*v)+16*sn(f)*v,13-v*89);
        },2.7f);
    }
    void boxer(){
        legs();
        
        // Keep the skin and singlet on one shared swept neckline. The back
        // of the neck flares out to the trapezius and the front dips below
        // the clavicles. Two oblique ridges follow the sternomastoids.
        auto opening=[&](float a){
            float x=sn(a),z=cs(a);
            return shoulder(99*x,-29-44*sq(pos(z)),82*z);
        };
        V base=shoulder.p,peak=skull(0,-36,-13);
        s.grid(74,29,FACE,[&](float u,float v){
            float a=tau*u,x=sn(a),z=cs(a);
            V radial=shoulder.dir({x,0,z});
            V m=shoulder(42*x,-8,36*z),q=peak+shoulder.dir({x*32,-47,z*31});
            V end=peak+shoulder.dir({x*41,0,z*40});
            V p=cubic(opening(a),m,q,end,v);
            float ridge=g(abs(x)-.26f-.72f*v,.03f,.136f)*pos(z);
            float hollow=g(x,0,.19f)*pos(z)*g(v,.29f,.1f);
            float clavicle=g(v,.115f+.11f*sq(x),.055f)*pos(z);
            p+=radial*(3.29f*ridge*sn(pi*v)-3*hollow+3*clavicle);
            return Point(p,skin*(1-.32f*S(.44f,.84f,v)-.13f*hollow+.045f*ridge),u*266,v*119);
        },true);
        s.grid(74,32,SPECIAL1,[&](float u,float v){
            float a=tau*u,x=sn(a),z=cs(a);
            float w=165+9*sn(pi*v)-37*S(.26f,.86f,v);
            float depth=93+17*sn(2.87f*v)-11*sq(v);
            float folds=sn(13*a+8*v+spin)*2.4f+sn(5*a+v*23)*2.8f;
            V d(x*(w+folds),0,z*(depth+folds));
            V shell=mix(shoulder(d)-Y*51,hip(d),v);
            V p=mix(opening(a),shell,S(-.035f,.142f,v));
            return Point(p,black,u*870,v*len(shoulder.p-hip.p));
        },true);
        s.tube(74,8,SILK,teal,[&](float u){return opening(u*tau);},5.5f);

        Player a{s};
        a.skull=skull;a.root=shoulder.p;
        a.gaze=mix(skull.p+V(650,0,350),skull.p+V(204,-74,630),S(122,137,t));
        a.skin=skin;a.flush=rgb(0xad503e);a.rouge=rgb(0x991b28);a.iris=rgb(0x784531);a.brow=hair;
        a.wide=-.31f;a.leanness=.28f;a.age=.07f;a.bridge=.78f;a.makeup=.69f;
        a.arch=.27f*contact;a.frown=.72f-.34f*contact;a.aside=.1f*beat;
        a.pout=.36f*(drive+cross)+.08f*contact;a.laugh=.28f*contact+.15f*beat;a.smile=.56f*recover;
        a.blink=window(28,30,31,34,t)+window(64,66,68,71,t)+window(115,117,121,131,t);
        a.open=.93f-.19f*cross-.18f*contact;
        dress(a,BRUSH,hair,63,1);
        {
            Local l(s,skull);
            s.grid(38,7,CLOTH,teal,510,29,[&](float u,float v){
                float a=u*tau,r=94-3*v-10*pos(cs(a));return V(sn(a)*r,36+27*v-9*sn(a)-11*pos(-cs(a)),cs(a)*(r-6)-3);
            },true);
            V bun(-17,122,-47);
            s.egg(bun,{68,59,57},hair*.85f,HAIR,23,17);
            for(int i=0;i<52;i++){
                float a=i*2.4f;V p=bun+unit(V(sn(a),randpm(i,2),cs(a)))*56;
                s.tube(15,6,HAIR,hair*(.83f+.83f*noise(i,22)),[&](float u){
                    return p+V(16*sn(7*u+a),17*cs(7*u+a),12*sn(pi*u))*(.77f+.63f*noise(i,53));
                },[&](float u){return 10.1f*sn(u*pi);});
            }
            for(float d:{-1.f,1.f}){
                s.egg({d*81,-25,0},{5.6f,5.6f,5.6f},gold,METAL,9,7);
                s.tube(19,8,CLOTH,d<0?coral:teal,[&](float u){
                    return V(-11+d*(18+11*sn(pi*u)),48+u*(74-47*contact)+29*sn(t*.26f+u*5)*u,-78-u*(125+40*sn(t*.18f+u))* (1-.78f*contact));
                },[&](float u){return 6+3*sn(u*pi);});
            }
        }

        for(float d:{-1.f,1.f}){
            float jab=d<0?cross:drive,defend=d<0?drive:cross;
            V root=shoulder(148*d,-57,0);
            V guard=skull.p+V(115+46*d,-158-21*d+25*beat,133-57*d);
            V extend=root+V(515,42+64*d,79+49*d);
            V rest=root+V(109*d,-441+28*beat,146+45*d);
            V wrist=mix(mix(guard,extend,jab)+Y*(defend*26),rest,S(84+4*d,118+6*d,t)-.21f*recover);
            V elbow=hinge(root,wrist,V(-.51f,-1,.47f-.75f*d),283,251);
            limb(s,root,elbow,wrist,62,41,29,skin,FACE,false,18);
            cylinder(s,mix(wrist,elbow,.39f),wrist,36,pale,CLOTH,17);
            V punch=unit(mix(unit(wrist-elbow),X,jab*.43f));
            glove(wrist,punch,d);
            
        }
    }
    void space(){
        s.grid(23,39,BOARD,pale,11600,5250,[&](float u,float v){
            float h=v*5250;
            return V((u-.5f)*11600,h<145?145-145*cs(h*pi/290):h, h<145?145-145*sn(h*pi/290):0);
        });
        panel(s,{0,0,2550},X*5500,Z*2445,pale,FLOOR,18,12);
        for(float d:{-1.f,1.f}){
            V p(2170*d,0,2010);
            cylinder(s,p,p+Y*1380,43,black,STEEL,17);
            for(int k=0;k<3;k++){
                V a=p+Y*(404+338*k);
                cylinder(s,a-76*Y,a+76*Y,71,coral,LEATHER,17);
                s.stick(a,a-Z*1600,13,coral,LEATHER,11);
            }
        }
        for(int k=0;k<2;k++){
            float y=329+342*k;
            s.tube(29,16,LEATHER,coral,[&](float u){return V(-2170+4340*u,y-29*sn(pi*u),2010+12*sn(pi*u));},16.f);
        }
    }
    void shoot(){
        float track=S(-17,118,t),crash=S(84,124,t)-.13f*recover;
        float distance=4260-2030*crash;
        V target=mix(V(-31+67*drive,913-45*dip,582),skull.p-Y*61+X*42,crash);
        eye=V(-1580+2180*track-1580*crash,729+147*track+538*crash,distance);
        float roll=.057f-.083f*track+.045f*(drive-cross)+.083f*crash;
        V top=Y*cs(roll)+X*sn(roll);
        s.cam=View(s.W,s.H,eye,target,.942f+1.65f*crash,top);
        s.def={249,247,245};
        float span=2090*(1-window(104,117,129,143,t)*.988f);
        if(s.control)span=0;
        View lamps[3];vector<float> maps[3];
        for(int k=0;k<3;k++){
            s.shadows(1232,V((k-1)*span-2710*crash,876,3350),{0,1060,620},1.19f);
            s.raster<true>();lamps[k]=s.light;maps[k].swap(s.shadow);
        }
        s.LS=0;
        auto shade=[&](Surface a,int x,int y){
            V d[3];float w[3];
            for(int i=0;i<3;i++){
                d[i]=unit(lamps[i].f.p-a.p);
                w[i]=pcf(lamps[i],maps[i],a.p,a.mat==BOARD?2.1f:3.5f,1.38f);
            }
            V lit(w[0],w[1],w[2]);
            if(a.mat==BOARD){
                float q=field(a.u*.12f,a.v*.12f);
                return V(11,6,21)+lit*V(250,251,238)*(1+.015f*q-.029f*sq(a.p.x/2450));
            }
            if(a.mat==FLOOR){
                float h=frac(a.u/1480),v=frac(a.v/1480);
                float line=1-.21f*max(S(.002f,0,h),S(.0016f,0,v));
                return (lit*V(204,201,215)+V(24,23,32))*line;
            }
            float occ=occlusion(s,x,y,a.p,a.n);
            if(a.mat==SPECIAL1){
                float u=a.u/870.f,h=a.v/len(shoulder.p-hip.p),d=abs(sn(u*tau));
                a.c=mix(black,teal,S(.798f,.815f,d+.15f*sn(pi*h)));
                if(cs(u*tau)>0)a.c=mix(a.c,coral,S(.041f,.031f,abs(d-.51f-h*.72f))*S(.33f,.303f,h));
                a.mat=SILK;
            }
            float spec=.08f,gloss=.72f,wrap=.19f;
            if(a.mat==LEATHER){spec=.48f;gloss=.95f;a.c*=1+.072f*field(a.u*.178f,a.v*.17f);}
            if(a.mat==SILK){spec=.36f;gloss=.85f;}
            if(a.mat==EYE||a.mat==METAL||a.mat==STEEL){spec=.53f;gloss=.97f;}
            if(a.mat==GLINT)return a.c;
            if(a.mat==HAIR){spec=.093f;a.c*=1+.23f*field(a.u*.08f,a.v*.61f);}
            if(a.mat==FACE){spec=.182f;wrap=.32f;}
            float diff[3],shine[3];
            for(int i=0;i<3;++i){
                diff[i]=sat((dot(d[i],a.n)+wrap)/(1+wrap));
                float q=pow16(sat(dot(unit(d[i]+a.view),a.n)));
                shine[i]=mix(q,pow8(q),gloss);
            }
            float rim=pow4(1-sat(dot(a.n,a.view)));
            V energy=V(diff[0],diff[1],diff[2])*lit*1.03f+V(.17f,.117f,.21f)*sq(occ)+gray((.15f+pos(a.n.y)*.09f)*occ);
            return (a.c*sqrt3(energy)+lit*V(shine[0],shine[1],shine[2])*(371*spec)+V(59,62,93)*rim)*(.67f+.33f*occ);
        };
        Stage mirror(max(96,s.w/2),max(54,s.h/2),1,t,'b');
        if(crash<.45f){
            V flip(1,-1,1);
            mirror.cam=View(mirror.W,mirror.H,eye*flip,target*flip,.942f+1.65f*crash,top*V(-1,1,1));
            mirror.tri=s.tri;mirror.verts=s.verts;mirror.def=V(255,241,247);
            mirror.develop([&](Surface a,int x,int y){return a.c*.73f+gray(29*sat(a.n.y));});
            mirror.color=mirror.blur(mirror.color,1,1);
        }
        space();
        s.develop([&](Surface a,int x,int y){
            V c=shade(a,x,y);
            if(a.mat==FLOOR&&crash<.45f)c=mix(c,read(mirror,x/float(s.W),1-y/float(s.H)),.38f*S(.45f,.28f,crash));
            return c;
        });
        focus(s,len(target-eye),5.7f+6.1f*crash,210);
        // Two-line chroma bleed of component video with slightly delayed red.
        auto soft=s.blur(s.color,max(1,s.w/550),1);
        for(int y=0;y<s.h;++y)for(int x=0;x<s.w;++x){
            int i=y*s.w+x;
            V c=s.color[i],b=soft[i];
            float l=luma(c);V chroma=(b-gray(luma(b)))*.46f;
            chroma.x+=.14f*(soft[y*s.w+max(0,x-2)].x-b.x);
            s.color[i]=(gray(l*.46f)+c*.54f+chroma)*1.045f-gray(9);
        }
        printFilm(s,2.35f,.068f,.19f,1.015f,0,V(1,.986f,1.027f));
    }
};
void run(Stage& s){Cue c(s);c.boxer();c.shoot();}
}
