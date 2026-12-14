#include "studio.hpp"
namespace encore {
using namespace studio;
constexpr V noche=rgb(0x0c0b1e),pearl=rgb(0xffebca),azure=rgb(0x253d5f),gold=rgb(0xeab560),lily=rgb(0xecd1aa),rouge=rgb(0xb3081a),carmine=rgb(0xeb1333),sun=rgb(0xffcb72),drape=rgb(0x22213e),plum=rgb(0x44132a);
constexpr int nx=36,ny=30,w=nx+1,h=ny+1;
constexpr float edges[]={-.017f,1.896f,3.436f,tau-.017f};
float spin(float t){return .11f-.34f*window(6,34,38,58,t)+tau*S(35,104,t)+.18f*g(t,106,9)-.19f*S(113,143,t);}
V pivot(float t){return V(16*sn(t*.054f),1004-26*g(t,35,7)+22*g(t,72,18)+4*cs(.22f*t),4*sn(t*.118f));}
V radial(float a){return V(sn(a),0,cs(a));}
float az(int k){return mix(edges[k],edges[k+1],.5f)+.211f;}
float route(int k,float t){return az(k)-(k==1?.21f+.87f*S(52,92,t):0);}
float start(int k){return 36+k*6;}
float snap(int k,float u){return start(k)+13*u;}
V hang(int k,float u,float v){
    float a=mix(edges[k]-.023f,edges[k+1]+.023f,u)+.211f*sn(pi*v)+.079f*v;
    float r=cue(v,{{0,132},{.148f,189},{.4f,227},{.67f,243},{.86f,329},{1,498}});
    r+=18*g(v,.26f,.19f)+sn(18*a+3*v)*(4+16*sq(v))+8*v*sn(9*a+7*v)+18*pow4(v)*sq(sn(5*a));
    return radial(a)*V(r,0,.983f*r)+Y*(1004-v*988+12*pow4(v)*sn(11*a));
}
V tape(int k,float u,float v,float t){
    V p=hang(k,u,v);
    V waist=pivot(t);
    return p+(waist-Y*1004)*sq(1-v);
}
V catchAt(int k,float t){
    float q=t-start(k);
    V d=radial(route(k,t)),side=cross(Y,d);
    float pull=117*S(-10,7,q)+353*S(4,22,q)+1982*S(17,67,q);
    float lift=121*S(-13,11,q)+214*S(8,24,q)-138*S(24,39,q)+69*sn(q*.28f)*S(24,45,q);
    return tape(k,.5f,.4f,t)+d*pull+Y*lift+side*(98*sn(q*.095f)*S(-6,21,q));
}
struct Link {int a,b;float rest,force;};
struct Train{
    int k;vector<V> frames[144];vector<Link> links;
    Train(int panel):k(panel){
        vector<V> x(w*h),old,base;vector<float> m(w*h);
        for(int j=0;j<h;j++)for(int i=0;i<w;i++)x[i+j*w]=hang(k,float(i)/nx,float(j)/ny);
        base=x;old=x;
        for(int y=0;y<h;y++)for(int i=0;i<w;i++){
            int a=y*w+i;
            auto tie=[&](int b,float f){links.push_back({a,b,len(x[a]-x[b]),f});};
            if(y)tie(a-w,.95f);
            if(i)tie(a-1,.89f);
            if(i&&y)tie(a-w-1,.57f);
            if(i<nx&&y)tie(a-w+1,.57f);
            if(i>1)tie(a-2,.16f);
            if(y>1)tie(a-2*w,.25f);
        }
        for(int f=0;f<144;f++){
            if(f<18||f>start(k)+72){
                if(f<=18)for(int y=0;y<h;y++)for(int i=0;i<w;i++)x[y*w+i]=tape(k,float(i)/nx,float(y)/ny,f);
                old=x;frames[f]=x;continue;
            }
            for(int step=0;step<2;step++){
                float t=f-.5f+.5f*step,q=t-start(k);
                V grip=catchAt(k,t),dir=radial(route(k,t));
                for(int y=0;y<h;y++)for(int i=0;i<w;i++){
                    int j=y*w+i;
                    float u=float(i)/nx,v=float(y)/ny;
                    V p=x[j],vel=(p-old[j])*.984f;
                    old[j]=p;
                    V gust=-dir*(.24f+.34f*sn(7*v+.21f*t))*S(6,19,q);
                    x[j]=p+vel-Y*4.15f+gust;
                    float attached=S(snap(k,u),snap(k,u)-1.4f,t);
                    m[j]=1;
                    if(!y&&attached>.5f){
                        x[j]=tape(k,u,v,t);m[j]=0;
                    }else if(abs(i-nx/2)<=1&&abs(y-12)<=1){
                        x[j]=grip+(base[j]-base[12*w+nx/2])*.49f;m[j]=0;
                    }else{
                        V goal=tape(k,u,v,t);
                        float cling=.14f*attached*S(16,-12,q);
                        x[j]=mix(x[j],goal,cling);
                    }
                }
                for(int iter=0;iter<6;iter++){
                    for(auto& b:links){
                        float mass=m[b.a]+m[b.b];if(mass<=0)continue;
                        V d=x[b.b]-x[b.a];float r=len(d);
                        if(r<.001f)continue;
                        V fix=d*((1-b.rest/r)*b.force/mass);
                        x[b.a]+=fix*m[b.a];x[b.b]-=fix*m[b.b];
                    }
                    for(int j=0;j<w*h;j++)if(m[j]){
                        V& v=x[j];
                        if(v.y<10){v.y=10;old[j]=mix(old[j],v,.38f);}
                        float skirt=S(22,51,q),h=sat(1-v.y/1005);
                        V axis=V(v.x,0,v.z);
                        float minR=131+61*S(0,.23f,h)+skirt*h*907;
                        if(len(axis)<minR)v+=unit(axis)*(minR-len(axis));
                    }
                }
            }
            frames[f]=x;
        }
    }
    void draw(Stage& s){
        if(s.t>start(k)+72)return;
        auto& x=frames[clamp(int(s.t+.5f),0,143)];
        auto pos=[&](float u,float v){
            float i=clamp(u*nx,0.f,nx-.0001f),j=clamp(v*ny,0.f,ny-.0001f);
            int a=int(i)+int(j)*w;
            return mix(mix(x[a],x[a+1],frac(i)),mix(x[a+w],x[a+w+1],frac(i)),frac(j));
        };
        s.grid(nx,ny,SPECIAL2,[&](float u,float v){
            float side=sn(u*14+v*4);
            return Point(pos(u,v),mix(noche,drape,.16f+.09f*side),u*713,v*1040);
        });
        for(float v:{.009f,.968f,.987f})
            s.tube(nx,5,METAL,v<.1f?gold:silver,[&](float u){return pos(u,v);},v>.98f?3.2f:2.1f);
        for(float u:{.002f,.999f})
            s.tube(ny,5,SILK,azure,[&](float v){return pos(u,v);},2.2f);
        for(int seam=1;seam<=6;seam++){
            float u=seam/7.f;
            s.tube(ny,4,SILK,azure*.76f,[&](float v){
                return pos(u+.028f*sn(pi*v),v);
            },1.61f);
        }
        for(int i=0;i<10;i++){
            float u=i/9.f;
            V p=pos(u,0),n=unit(cross(pos(u+.003f,0)-pos(u-.003f,0),pos(u,.013f)-pos(u,0)));
            float gleam=g(s.t,snap(k,u),1.01f);
            s.egg(p+n*4,{9,11,10},gold*(1+gleam*2.1f),METAL,10,7);
            s.egg(p+n*12,{5,6,5},pearl*(.73f+gleam*2),GEM,8,6);
        }
    }
};
struct Performance{
    Stage& s;float t,turn,spinup,wide,end,breath,hit;
    V waist;Frame hip,shoulder,head;
    Performance(Stage& a):s(a),t(a.t),turn(spin(t)){
        spinup=S(35,88,t);wide=S(61,102,t);end=S(96,135,t);
        breath=sn(t*.22f);hit=g(t,35,7);
        waist=pivot(t);hip=pose(waist,turn);
        float swish=window(49,66,74,97,t);
        shoulder=pose(hip(16*breath+24*hit,411+7*breath-11*hit,-11+14*hit),turn+.25f*swish-.14f*end,-.07f+.18f*hit,.033f*breath+.061f*end);
        head=pose(shoulder(0,142,12),turn-.31f*g(t,26,15)-.64f*window(43,58,62,70,t)+.61f*window(66,73,82,95,t)-.11f*end-.16f*S(120,142,t),.16f- .44f*S(11,42,t)+.18f*swish-.16f*end+.061f*breath+.098f*S(123,143,t),.041f*sn(.097f*t)-.119f*end);
    }
    void singer(){
        V complexion=rgb(0xc47b59),hair=rgb(0x241526);
        Player a{s};a.skull=head;a.root=shoulder.p;
        a.skin=complexion;a.flush=rgb(0xbd443d);a.rouge=rgb(0xa90727);a.brow=hair;a.iris=rgb(0x3b6972);
        a.wide=-.26f;a.leanness=.22f;a.bridge=.89f;a.makeup=1.13f;a.age=.21f;
        a.gaze=head(71*sn(.066f*t),-94-67*wide+24*breath,691);
        a.open=.94f-.38f*end;a.blink=window(14,17,19,23,t)+window(53,56,81,88,t)+window(119,127,135,142,t);
        a.smile=.28f+.43f*end;a.laugh=.18f+.74f*S(18,47,t)+.18f*breath+.13f*sn(.47f*t);
        a.pout=.51f+.19f*sn(.27f*t);a.arch=.23f+.24f*spinup;
        a.neck(.98f);dress(a,CHIGNON,hair,77,1);littlePearls(s,head);
        {
            Local frame(s,head);
            for(int k=-8;k<=8;k++){
                float f=k*.097f;
                V j=V(84*sn(f),65+11*cs(f*3),89*cs(f)-16);
                float h=24+54*sq(cs(f*2.09f));
                V q=j+V(37*sn(f),h,-29);
                cylinder(s,j,q,2.4f,gold,METAL,6);
                s.egg(q,{4.7f,10,4.8f},k%2?pearl:carmine,GEM,11,9);
                s.egg(j,{8,9,7},gold,METAL,9,7);
            }
            for(float d:{-1.f,1.f}){
                V p(d*84,-39,4);
                float a=.35f*sn(.22f*t)+.48f*sn(.11f*t)*spinup;
                V q=p+roll(V(0,-42,1),a);
                cylinder(s,p,q,1.6f,gold,METAL,6);
                s.egg(q,{6,10,6},pearl,GEM,11,9);
            }
        }
        auto corset=[&](float a,float v){
            float width=cue(v,{{0,116},{.17f,113},{.44f,137},{.63f,157},{.79f,164},{.87f,182},{.913f,163},{.954f,106},{.99f,61},{1,38}});
            float thick=cue(v,{{0,102},{.21f,101},{.47f,118},{.65f,131},{.78f,114},{.87f,96},{.94f,73},{1,39}});
            float dart=5*sn(8*a+2*v)*g(v,.36f,.4f);
            V p(sn(a)*(width+dart),0,cs(a)*(thick+.5f*dart));
            p.z+=16*g(v,.66f,.15f)*g(abs(sn(a)),.45f,.27f)*pos(cs(a));
            return mix(hip(p),shoulder(p),v);
        };
        s.grid(91,51,SPECIAL2,[&](float u,float v){return Point(corset(u*tau,v),noche*1.19f,u*841,v*424);},true);
        for(int j=0;j<20;j++){
            float f=tau*j/20;
            s.tube(39,5,METAL,j%2?silver:gold,[&](float v){
                float a=f+.31f*sn(pi*v);return corset(a,v)+radial(a+turn)*2;
            },[&](float v){return (j%2?1.14f:2.11f)*(.64f+sin(pi*v));});
        }
        for(int j=0;j<7;j++){
            s.tube(33,5,METAL,j%2?gold:silver,[&](float u){
                float a=(u-.5f)*2.71f;
                return corset(a,.72f-.057f*j+.17f*abs(sn(a)))+radial(a+turn)*3;
            },1.79f);
        }
        collar(s,shoulder,46,noche,gold);
        for(int j=0;j<43;j++)s.egg(shoulder(51*sn(j*tau/43),16,43*cs(j*tau/43)),{4,4,4},pearl,GEM,8,6);
        for(float side:{-1.f,1.f})arm(side);
    }
    void arm(float d){
        float open=S(18,41,t)-S(43,58,t)+S(76,99,t);
        float reach=S(71,106,t);
        V base=shoulder(d*151,-46,0);
        V end1=V(d*82,-143+98*hit+12*d,235+d*29),end2=V(d*498,-107+151*hit,113);
        V main=mix(end1,end2,open);
        float finish=S(113,137,t);
        V last=d<0?V(-551,16+117*end-69*finish,104):V(438-111*end-37*finish,247+58*end,96);
        last.x+=d*43*g(t,83,7);
        V wrist=shoulder(mix(main,last,reach));
        V hint=shoulder.dir(V(d*.51f,-.76f,-.31f));
        V elbow=hinge(base,wrist,hint,252,213);
        V glove=rgb(0x272037);
        limb(s,base,elbow,wrist,52,38,27,glove,SILK,false,17);
        s.egg(base,{51,51,54},glove,CLOTH,22,16);
        Frame cap=vertical(base,elbow-base);
        for(int j=0;j<3;j++){
            V q=mix(base,elbow,.016f+.053f*j);
            ring(s,q,cap.x*54,cap.z*54,2.79f,j==1?pearl:gold,METAL,25,6);
        }
        for(int i=0;i<3;i++){
            V p=mix(wrist,elbow,.051f+i*.048f);
            Frame b=vertical(p,wrist-elbow);
            ring(s,p,b.x*28,b.z*28,3.41f,i==1?pearl:gold,METAL,27,5);
        }
        V fingerDir=unit(wrist-elbow);
        fingerDir=unit(mix(fingerDir,shoulder.dir(V(d*(.12f+.39f*finish),.92f-.48f*finish,.29f)),.32f+.28f*reach));
        fingerDir=unit(mix(fingerDir,shoulder.dir(V(-d*.18f,.94f,.19f)),.73f*(1-open)));
        Frame f=vertical(wrist,fingerDir,shoulder.z);
        f.x*=d;
        int first=s.tri.size();
        hand(s,f,glove,.24f-.15f*reach,.43f,.37f,.86f,1);
        for(int i=first;i<int(s.tri.size());i++)s.tri[i].mat=SILK;
    }
    void legs(){
        float rise=window(38,55,85,107,t);
        for(float d:{-1.f,1.f}){
            float step=d>0?rise:0;
            float h=34*step;
            V root=hip(d*72,-77,2);
            V axis=radial(turn+d*(.16f+.36f*step));
            V ball=hip.dir({d*44,0,d*17-11*step})+Y*(9+h);
            Frame shoe=pose(ball,turn+d*.169f,.13f*rise+.07f*step);
            V ankle=shoe(0,117,-97);
            V knee=hinge(root,ankle,hip.dir(V(d*.19f,0,1)),401,384);
            V joint=hip.inverse(knee);
            joint.x=d*clamp(d*joint.x,53.f,63.f);
            joint.z=clamp(joint.z,-39.f,73.f);
            knee=hip(joint);
            limb(s,root,knee,ankle,68,45,28,plum,CLOTH,true,16);
            Local f(s,shoe);
            auto sole=[&](float v){
                float y=69*S(.51f,.12f,v);
                return V(0,y,-138+204*v);
            };
            s.grid(34,28,LEATHER,noche,296,238,[&](float u,float v){
                float a=u*tau;
                float w=cue(v,{{0,4},{.12f,33},{.43f,29},{.7f,41},{.87f,36},{1,2}});
                float f=cue(v,{{0,3},{.11f,57},{.24f,61},{.54f,47},{.79f,38},{1,3}});
                return sole(v)+V(w*sn(a),(.52f+.51f*cs(a))*f,0);
            },true);
            s.tube(22,6,METAL,gold,[&](float u){
                float a=tau*u;return V(32*sn(a),124,-97+38*cs(a));
            },4);
            cylinder(s,{0,-2,-123},{0,79,-111},8,gold,METAL,8);
            s.egg({0,17,23},{41,19,42},noche,LEATHER,17,11);
        }
    }
    void skirt(){
        bool closed=s.control;
        auto silk=[&](float a,float v,float inner=0){
            float wave=3*sn(a*3-1.6f)+2.4f*sn(a*2+.7f);
            float open=closed?0:S(58+wave+6*v,92+wave+8*v,t);
            float energy=closed?0:g(t,92+wave,13);
            float settle=closed?0:S(94,129,t);
            float angle=a+turn-v*(.52f*open+.71f*energy)+.11f*sn(pi*v*2)*energy;
            float rib=asinf(sn(48*a))*(2/pi);
            float fan=sn(7*a-.23f*t+3*v);
            float r=110+53*S(.03f,.25f,v)+v*(12+open*(1001+105*energy-113*settle));
            r+=(15+v*(1+58*open))*rib+v*open*(21*sn(5*a-.089f*t)+34*fan*energy);
            float y=1002-v*(871-142*energy+112*settle);
            y+=sq(v)*open*(34*sn(5*a+1.7f*v-.082f*t)+energy*(132*sn(3*a+.12f*t)+43*fan)+15*orb(a));
            y+=28*sn(37*v)*(1-open)*g(v,.68f,.22f);
            r-=inner*(14+v*13);
            y+=inner*21;
            V p=radial(angle)*r+Y*max(11.f,y);
            p+= (waist-Y*1002)*sq(1-v);
            return p;
        };
        constexpr int around=48*8;
        s.grid(around,43,SPECIAL1,[&](float u,float v){
            float a=tau*u;
            V c=mix(rouge,carmine,.47f+.41f*sn(48*a-.51f));
            c*=.83f+.19f*S(.13f,.68f,v);
            return Point(silk(a,v),c,u,v);
        },true);
        s.grid(around,6,SPECIAL1,[&](float u,float v){
            float a=tau*u;
            return Point(silk(a,.81f+.19f*v,1),plum,u,v);
        },true);
        for(float v:{.014f,.879f,.933f,.956f,.991f})
            s.tube(around,5,v<.02f||v>.95f?METAL:SILK,v<.02f||v>.95f?gold:plum,[&](float u){return silk(tau*u,v);},v>.97f?4.71f:2.91f);
        for(int j=0;j<48;j++){
            float a=tau*(j+.25f)/48;
            s.tube(32,4,SILK,gold,[&](float u){
                return silk(a,.073f+.9f*u)+radial(a+turn)*1.8f;
            },1.56f);
            for(float v:{.12f,.91f})s.egg(silk(a,v),{6,7,6},pearl,GEM,7,5);
        }
    }
    float orb(float a){return sn(a*11+.14f*t);}
    V station(int k,float z){
        V mark=catchAt(k,z);
        V d=radial(route(k,z));
        float reach=S(2+k*3,20+k*3,z);
        float stride=S(2,37,z-start(k));
        return mark+d*(484+181*(1-reach)+82*stride)-Y*mark.y;
    }
    V plant(int k,float e,float q){
        // Plant each heel in world space. During the other leg's stance the
        // free heel travels to a future point on the dresser's retreat.
        float shift=e>0?6.5f:0;
        float stride=13;
        float index=floorf((q-shift)/stride);
        float t0=stride*index+shift;
        auto contact=[&](float frame){
            float t=start(k)+frame;
            V d=radial(route(k,t)),side=cross(Y,d);
            return station(k,t)-side*(e*113)+d*e*66;
        };
        V d=radial(route(k,0));
        V base=d*(682+e*229)-cross(Y,d)*(117*e);
        if(q<shift)return base;
        V from=index<1?base:contact(t0-stride+9.75f),to=contact(t0+9.75f);
        float f=lin(t0,t0+6.5f,q);
        float height=min(128.f,len(to-from)*.31f);
        return mix(from,to,smooth(f))+Y*(height*sn(pi*f));
    }
    V shaft(V p,V v){
        V haze;
        float limit=len(p-s.cam.f.p);
        for(float d:{-1.f,1.f}){
            V o=V(1833*d,149,-186),axis=unit({-d*.48f+.23f*sn(.058f*t),1,-.23f});
            V r=s.cam.f.p-o;
            float z=dot(axis,v),h=dot(axis,r);
            float at=(h*z-dot(v,r))/max(.01f,1-z*z);
            float a=h+at*z;
            if(a<255||a>3954||at<0)continue;
            float width=114+.129f*a;
            V q=r+v*at-axis*a;
            float d2=dot(q,q)/sq(width);
            if(d2>7)continue;
            float lens=S(-1.19f,.79f,(limit-at)/width);
            float edge=.76f*expf(-1.67f*d2)+.26f*S(1.19f,.19f,d2);
            float fog=S(254,349,a)*S(3766,2171,a);
            haze+=V(69,116,166)*(edge*lens*fog*(.43f+.54f*wide)*sqrt(136/width));
        }
        return haze;
    }
    void dresser(int k){
        float a=route(k,t),q=t-start(k),reach=S(2+k*3,20+k*3,t),stride=S(2,37,q);
        float exit=S(17,65,q);
        V d=radial(a),side=cross(Y,d),grip=catchAt(k,t);
        V centre=grip+d*(484+181*(1-reach)+82*stride)-Y*grip.y;
        if(q>70)return;
        Frame floor=pose(centre,a+pi);
        float bounce=sn(.31f*q);
        float hips=653+113*(1-reach)+129*stride+28*bounce;
        Frame belt=floor.child(pose({0,hips,0},.11f*bounce,.23f));
        float lean=.69f-.38f*stride;
        Frame top=floor.child(pose({16*bounce,hips+433*cs(lean),433*sn(lean)},.087f*bounce,lean));
        Frame skull=top.child(pose({0,131,6},.038f,.16f-.087f*stride,-.077f*bounce));
        V tone=k==0?rgb(0xc78769):k==1?rgb(0xb57042):rgb(0xe8af7c);
        V fabric=k==0?rgb(0x29364b):k==1?rgb(0x532a3a):rgb(0x28233e);
        V hair=k==0?rgb(0x351a17):k==1?rgb(0x121420):rgb(0x5a2e20);
        Frame tail=belt;tail.p+=belt.dir({0,-83,-29});
        jacket(s,top,tail,184,122,fabric,CLOTH,.816f);
        s.egg(belt(0,-27,0),{127,88,81},noche,CLOTH,27,14,belt);
        lapels(s,top,fabric,lily);
        Player actor{s};actor.root=top.p;actor.skull=skull;
        actor.skin=tone;actor.flush=mix(tone,rouge,.21f);actor.brow=hair;
        actor.iris=jade;actor.age=.56f;actor.gaze=grip;actor.wide=k==0?.34f:k==1?-.33f:0;
        actor.frown=.19f;actor.makeup=k==1?.63f:.07f;
        actor.open=.83f;actor.rouge=tone*.74f;actor.light=true;
        actor.blink=window(-1,3,6,10,q);actor.laugh=.24f*stride;
        actor.neck(1.12f);
        dress(actor,k==1?BOB:k==0?CROPPED:BRUSH,hair,26+k,0);
        collar(s,top,52,pearl,noche);
        for(float e:{-1.f,1.f}){
            V root=top(e*148,-58,5);
            V palm=grip+d*(61+127*(1-reach))+Y*(64+73*(1-reach)+23*e)-side*(e*58);
            V elbow=hinge(root,palm,floor.dir(V(e,-.71f,-.92f)),264,231);
            limb(s,root,elbow,palm,58,44,37,fabric,CLOTH,false,13);
            cylinder(s,palm,mix(palm,elbow,.168f),44,pearl,CLOTH,19);
            cylinder(s,mix(palm,elbow,.155f),mix(palm,elbow,.247f),48,fabric,CLOTH,17);
            Frame f=vertical(palm,unit(grip-palm),floor.y);
            f.x*=e;
            hand(s,f,tone,.34f+.39f*reach,.16f,.63f,.83f,0);
            V hip= belt(78*e,-24,6);
            V ankle=plant(k,e,q)+Y*72;
            V knee=hinge(hip,ankle,floor.dir({.24f*e,0,1}),401,384);
            limb(s,hip,knee,ankle,83,67,44,noche,CLOTH,true,13);
            V shoe=ankle+floor.dir({0,-26,57});
            Frame foot=floor.child(pose({},e*.14f));
            s.egg(shoe,{54,47,139},noche,LEATHER,17,9,foot);
            s.egg(shoe-Y*28,{54,14,148},coal(),LEATHER,17,8,foot);
        }
    }
    V coal(){return rgb(0x100f16);}
    void scene(){
        s.grid(347,32,SILK,[&](float u,float v){
            float a=u*171+sn(8*u+4*v)*1.76f;
            float pleat=sn(a)+.35f*sn(2*a+v);
            V p((u-.5f)*11906,v*5583,-3138+126*pleat+67*sn(41*u));
            return Point(p,mix(noche,azure,.42f+.39f*pleat),u*12101,v*5780);
        });
        // A scallop shell of brass, cobalt paint and bare warm bulbs.
        for(int j=0;j<3;j++){
            float r=1441+207*j;
            V origin(0,588,-1984-j*112);
            for(float offset:{-26.f,26.f})
                s.tube(138,8,METAL,gold,[&](float u){
                    float a=(u-.5f)*3.87f;
                    return origin+V(sn(a)*(r+offset),cs(a)*(r+offset),0);
                },13.7f);
            int num=30+7*j;
            for(int i=-num;i<=num;i++){
                float a=1.83f*i/num;
                V bulb=origin+V(sn(a)*r,cs(a)*r,8);
                float level=.41f+.63f*wide+.15f*sn(t*.133f+i*.171f+j);
                s.egg(bulb,{14,14,18},V(416,317,169)*level,LAMP,8,6);
            }
        }
        for(int i=-18;i<=18;i++){
            float a=i*.121f;
            V o(0,466,-2222),v(sn(a),cs(a),0);
            float r=1424-136*sq(sn(i*1.28f));
            float y=322+16*sin(i*2.f);
            rail(s,o+v*y,o+v*r,9,23,gold,METAL);
            for(float side:{-1.f,1.f})rail(s,o+v*(r-217),o+v*r+V(cs(a),-sn(a),0)*(side*64),7,21,brass,METAL);
            s.egg(o+v*(r-96),{19,21,15},gold,METAL,9,7);
        }
        for(float d:{-1.f,1.f}){
            for(int j=0;j<5;j++){
                V p(d*(2136+157*j),0,-1036+j*133);
                cylinder(s,p,p+Y*3971,61,drape,SILK,18);
                for(int i=0;i<21;i++){
                    V q=p+Y*(114+i*127)+Z*58;
                    ring(s,q,X*35,Y*36,7,gold,METAL,12,4);
                    float beam=.41f+.67f*S(41,113,t)+.18f*sn(.11f*t+i*.51f-j);
                    s.egg(q,{24,24,24},V(317,216,113)*beam,LAMP,10,7);
                }
            }
            V at(1833*d,149,-186);
            cylinder(s,at-Y*108,at+Y*69,89,noche,PAINT,13);
            V axis=unit({-d*.48f+.23f*sn(.058f*t),1,-.23f});
            cylinder(s,at,at+axis*273,137,iron(),LEATHER,24);
            cylinder(s,at-Y*149,at-Y*134,141,iron(),STEEL,24);
            for(int j=0;j<6;j++){
                V q=at+axis*(43+j*28);
                cylinder(s,q,q+axis*6,147,j==1?gold:noche,METAL,32);
            }
            Frame lens=vertical(at,axis);
            cylinder(s,at-lens.x*159+axis*117,at+lens.x*159+axis*117,33,brass,METAL,18);
            for(float e:{-1.f,1.f}){
                V inside=at+lens.x*(e*148)+axis*117;
                rail(s,inside,at+lens.x*(e*148)-Y*104,16,16,noche,STEEL);
            }
            cylinder(s,at+axis*270,at+axis*288,141,gold,METAL,26);
            cylinder(s,at+axis*286,at+axis*301,124,V(317,413,501),LAMP,23);
        }
        for(int j=0;j<4;j++){
            float y=47+j*89;
            box(s,{0,y,-1477-j*138.f},{3487,45,181},drape,PAINT);
            s.stick({-3481,y+34,-1297-j*138.f},{3481,y+34,-1297-j*138.f},12,gold,METAL,8);
            for(int i=-25;i<=25;i++)
                s.egg({i*133.f,y,-1288-j*138.f},{18,14,14},sun*(.49f+.71f*end),LAMP,9,6);
        }
    }
    V iron(){return rgb(0x363340);}
    V studioLight(Surface b,int x,int y,Lighting& l){
        V light=V(.13f,.11f,.149f);
        float centre=S(2521,903,len(b.p*V(1,0,1)));
        
        V rim=unit({-.7f,.53f,-.61f});
        float hair=pow4(sat(dot(b.n,rim)));
        if(b.mat==SPECIAL1||b.mat==SPECIAL2){
            bool red=b.mat==SPECIAL1;
            V eye=b.view,n=b.n;
            float facing=sat(dot(n,eye));
            float sheen=pow4(1-facing);
            V r=reflect(eye,n);
            float strip=g(r.x,.63f,.133f)+.74f*g(r.x,-.72f,.17f);
            float shoulder=g(r.y,.43f,.21f);
            float warp=.92f+.064f*field(b.u*(red?1873:.88f),b.v*(red?1141:.69f));
            if(red){
                float edge=.5f+.5f*sn(48*tau*b.u);
                b.c*=warp*(.44f+.63f*edge);
                b.c=mix(b.c,plum,.47f*window(.877f,.881f,.925f,.93f,b.v));
            }else b.c*=warp;
            b.mat=CLOTH;
            V c=l.shade(b,x,y,light);
            float gloss=(strip*.52f+shoulder*.34f+sheen*.27f+.67f*hair);
            V satin=red?V(119,39,26):V(19,26,45);
            c+=satin*gloss+V(93,81,76)*pow4(sat(strip*shoulder));
            return c;
        }
        if(b.mat==LAMP)return b.c;
        float lan=pow4(sat(dot(b.n,unit({.4f,.51f,-.74f}))));
        V c=l.shade(b,x,y,light*(.39f+.74f*centre));
        if(b.mat==FACE||b.mat==HAIR||b.mat==CLOTH)c+=V(76,49,16)*hair+V(16,28,61)*lan;
        if(b.mat==METAL&&b.p.z<-1211)c*=.42f+.31f*wide;
        if(b.mat==SILK&&b.p.z<-2150)c+=V(11,25,74)*g(b.p.x,0,2118)*S(0,1207,b.p.y);
        return c*(.66f+.34f*centre);
    }
    void expose(){
        static Train panels[]={Train(0),Train(1),Train(2)};
        float open=S(8,76,t),dance=S(36,105,t);
        float angle=.124f-.31f*S(8,58,t)+.22f*S(41,112,t);
        V eye=radial(angle)*(3267+1054*open-169*end)+Y*(1337-727*dance+431*end);
        V target(9-18*open,1021-192*open+13*end,0);
        float focal=1.18f-.172f*open-.107f*end;
        s.cam=View(s.W,s.H,eye,target,focal,Y+X*(.017f-.033f*open+.016f*end));
        s.shadows(1544,{-1476,2911,2121},{0,862,0},.866f);
        scene();
        for(int k=0;k<3;k++)dresser(k);
        singer();legs();skirt();
        for(auto& p:panels)p.draw(s);
        // The floor is a slightly abraded mirror. Trace the same performers
        // from the camera reflected below the actual floor plane.
        Stage bounce(s.w/2,s.h/2,1,t,'d');
        bounce.cam=View(bounce.W,bounce.H,eye*V(1,-1,1),target*V(1,-1,1),focal);
        bounce.verts.swap(s.verts);bounce.tri.swap(s.tri);
        bounce.develop([&](Surface a,int,int){return a.mat==LAMP?a.c:a.c*(.58f+.42f*abs(a.n.z));});
        bounce.verts.swap(s.verts);bounce.tri.swap(s.tri);
        auto glass=bounce.blur(bounce.color,max(1,s.w/381),1);
        panel(s,{0,0,0},X*5566,Z*4031,azure,FLOOR,18,24);
        Lighting l{s};
        l.key={1.59f,1.23f,.84f};l.sky={.21f,.26f,.39f};l.bounce={.21f,.093f,.09f};
        l.rim={.44f,.57f,.98f};l.soft=2.14f;l.bias=2.31f;
        s.develop([&](Surface a,int x,int y){
            if(a.mat!=FLOOR)return studioLight(a,x,y,l);
            V r=bounce.cam.screen(a.p);
            float grain=field(a.p.x*.027f,a.p.z*.21f);
            V c=read(glass,bounce.w,bounce.h,r.x+1.08f*grain,r.y+.83f*grain);
            float d=len(a.p);
            float edge=g(d,1419,9)+g(d,1471,4);
            float shadow=s.visibility(a.p,2.84f);
            return V(14,21,39)+V(29,27,43)*(shadow*g(d,0,1400))+c*(.341f+.038f*grain)+V(136,87,38)*edge;
        });
        for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
            int i=y*s.w+x;
            float depth=1/max(.00001f,s.z[i]);
            V ray=s.cam.f.dir({(x+.5f-s.w*.5f)/(s.w*focal),(s.h*.5f-y-.5f)/(s.w*focal),-1});
            V p=s.cam.f.p+ray*depth;
            s.color[i]+=shaft(p,unit(ray));
        }
        focus(s,len(eye-target),9.8f,803);
        printFilm(s,1.93f,.14f+.053f*wide,.67f,1.13f,2.4f);
    }
};
}
void change(Stage& s){encore::Performance p(s);p.expose();}
