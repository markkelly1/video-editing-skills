#pragma once
#include "studio.hpp"

namespace undertow {
constexpr V bright(201,241,221),teal(20,133,161),blue(8,49,94),deep(3,25,54);
constexpr V lamp(358,842,145);
struct Scene{
    Stage& s;
    float t,blow,amused,answer,swerve;
    Actor a;
    V head,lip,snout,fish,aim;
    Frame axis;
    struct Hoop{V p,n;float r,thick,age;};
    Hoop large,small;
    float e(std::initializer_list<std::pair<float,float>> k){return easing(t,k);}
    Scene(Stage& stage,float stamp=-1):s(stage),t(stamp<0?s.t:stamp),a{s}{
        blow=window(16,32,42,55,t);
        amused=S(108,130,t);
        answer=window(92,103,107,119,t);
        swerve=window(48,67,76,93,t);
        float advance=e({{0,-.31},{14,.16},{25,-.5},{38,1},{48,.41},{62,-.19},{80,.06},{97,.12},{107,.29},{117,-.51},{124,-.73},{143,-.29}});
        float up=e({{0,5},{15,1},{31,-10},{48,-5},{66,1},{82,14},{101,5},{112,1},{121,14},{134,19},{143,14}});
        float turn=e({{0,.53},{17,.84},{34,1.02},{42,1.1},{55,.92},{67,.77},{80,.56},{90,.69},{104,.88},{116,.59},{128,.49},{143,.81}});
        float nod=e({{0,.05},{18,.16},{28,.12},{37,-.15},{47,-.27},{65,-.08},{79,-.21},{96,.01},{106,.16},{116,-.08},{125,-.22},{136,-.05},{143,.02}});
        float tilt=.09f*sn(t*.07f)-.16f*S(106,126,t);
        head=V(-126+26*advance,-7+up,7+29*advance);
        a.root={-167+16*advance,-122+up*.48f,-24+14*advance};
        a.skull=pose(head,turn,nod,tilt);
        if(const char* test=getenv("STUDY_PROFILE"))a.skull=pose(head,atof(test),0,0);
        a.skin=rgb(0xd18553);a.flush=rgb(0xaf5343);a.brow=rgb(0x361f1a);a.rouge=rgb(0xa63434);a.sclera=rgb(0xd1e3cf);a.iris=rgb(0x328174);
        a.makeup=.26f;a.wide=-.31f;a.leanness=.3f;a.eyeSize=1.039f;a.age=.17f;a.bridge=.856f;a.draw=.04f;
        a.frown=.37f*g(t,31,8)+.41f*g(t,99,8);
        a.arch=e({{0,.43},{14,.13},{27,-.22},{38,.07},{50,.38},{65,.67},{77,.72},{89,.17},{102,-.05},{110,.61},{117,1.12},{126,.58},{143,.29}});
        a.aside=.39f*sn(.058f*t-.1f)+.25f*g(t,104,6);
        a.open=e({{0,1.01},{15,.76},{26,.57},{38,.31},{48,.94},{66,1.22},{78,.98},{93,.86},{104,.69},{116,1.36},{121,1.19},{132,.56},{143,.81}});
        a.softJaw=true;
        a.blink=max({window(11,14,15,18,t),window(32,36,39,44,t),window(88,90,91,95,t),window(126,129,131,135,t)});
        a.smile=e({{0,.16},{10,.52},{19,.28},{29,.01},{39,-.09},{54,.24},{68,.17},{78,.67},{89,.48},{100,.06},{111,-.2},{116,-.16},{126,.91},{133,1.09},{143,.86}});
        a.pout=blow*1.32f+.51f*g(t,114,7);
        a.breath=window(17,25,32,43,t);
        a.laugh=e({{0,.09},{12,.16},{20,.03},{26,0},{36,.26},{47,.03},{64,.25},{77,.46},{87,.08},{100,0},{113,.44},{119,.26},{126,.73},{135,.34},{143,.26}});
        a.squint=.41f*amused;
        lip=a.skull((a.lip(.5f,1,0)+a.lip(.5f,-1,0))*.5f);
        float age=pos(t-37);
        V launch(-35,-48,73);
        launch=mix(lip,launch,S(37,43,t));
        large={launch+V(146*(1-expf(-.027f*age)),1.51f*age+.013f*sq(age),38*(1-expf(-.063f*age))),
               unit(mix(a.skull.z,V(.23f,.47f,.91f),S(37,60,t))),
               5+64*(1-expf(-.046f*age)),5.2f+2.3f*g(age,17,11)-2.4f*S(63,110,age),age};
        float x=e({{0,186},{13,114},{24,131},{38,162},{48,151},{60,96},{70,52},{75,52},{85,124},{94,148},{104,131},{114,145},{126,118},{143,87}});
        float y=e({{0,53},{13,3},{26,-14},{41,-19},{52,-5},{68,17},{76,31},{85,42},{99,17},{105,-3},{115,1},{126,19},{143,31}});
        float z=e({{0,-12},{16,35},{27,7},{44,-91},{52,-121},{60,-66},{70,120},{77,199},{90,125},{100,83},{106,91},{126,53},{143,72}});
        fish={x,y+2.1f*sn(.24f*t),z};
        // Finish the pass in front of the rising tube. Dip under its lower
        // arc before turning back to blow the smaller ring.
        fish+=V(0,-23*window(83,94,96,104,t),56*window(70,82,94,104,t));
        float yaw=e({{0,-1.08},{17,-1.4},{26,-2.15},{39,-2.71},{47,-1.88},{57,-.67},{65,-.24},{72,.04},{75,.096},{81,1.17},{84,.91},{91,-1.13},{101,-1.38},{112,-1.56},{122,-1.16},{137,-1.08},{143,-1.41}});
        float dip=e({{0,.33},{12,.12},{31,.05},{41,-.16},{54,-.24},{65,-.09},{73,-.05},{81,-.34},{93,.11},{102,.13},{117,-.23},{129,.06},{143,.17}});
        axis=pose(fish,yaw,dip,.21f*sn(.14f*t)+.4f*g(t,85,7));
        snout=axis(0,-2,42);
        age=pos(t-104);
        small={mix(snout,V(88,-10,100),S(104,109,t))+V(-69*(1-expf(-.062f*age)),1.46f*age+.023f*sq(age),.83f*age),
               unit(mix(axis.z,V(-.39f,.51f,.84f),S(104,118,t))),2+20*(1-expf(-.09f*age)),2.7f,age};
        aim=mix(fish,large.p,window(31,39,55,62,t));
        aim=mix(aim,small.p,window(104,108,126,132,t));
        a.gaze=aim;
    }
    void city(){
        // A flooded avenue in blue perspective, façades furred with eelgrass.
        s.grid(16,29,WALL,[&](float u,float v){
            V c=mix(deep,rgb(0x318ca7),S(.29f,.69f,v));
            return Point({(u-.5f)*2920,(v-.5f)*1740,-1490},c,u*2920,v*1740);
        });
        for(int i=0;i<42;i++){
            float x=randpm(i,71)*840,z=-550-731*noise(i,27);
            float top=184*randpm(i,4)-87-83*g(x,0,190);
            float width=35+64*noise(i,11);
            Frame f=pose({x,top,z},-.43f+.35f*randpm(i,1),0,.054f*randpm(i,6));
            V c=mix(V(12,61,83),V(21,95,122),noise(i,5));
            for(int j=0;j<3;j++){
                float w=width*(1-.23f*j);
                for(int d:{1,-1})s.grid(1,1,ARCH,[&](float u,float v){
                    V p=d==1?V((u-.5f)*w,-517*v+20*j,.5f*w):V(.5f*w,-517*v+20*j,(u-.5f)*w);
                    return Point(f(p),d==1?c:c*.55f,u*w,v*517);
                });
            }
            for(int k=0;k<13;k++){
                int j=int(noise(i,k)*5);
                s.grid(1,1,LAMP,[&](float u,float v){
                    V p=f((j-2)*.16f*width+u*6,-13-21*k-v*9,.51f*width);
                    return Point(p,mix(V(57,124,142),V(221,157,56),noise(i,k,2)),u,v);
                });
            }
        }
        for(int i=0;i<31;i++){
            V root(136+165*noise(i,11),-225,-172-313*noise(i,5));
            float H=104+113*noise(i,23);
            s.grid(4,23,ARCH,[&](float u,float v){
                float w=(u-.5f)*(12+13*noise(i,56))*sqrt(1-v);
                float a=4*v+i+t*.041f;
                return Point(root+V(w*cs(a)+v*26*sn(a),H*v,w*sn(a)+21*cs(a)),mix(V(12,72,81),V(41,143,119),v),u*24,v*H);
            });
        }
        s.grid(121,112,AQUA,[&](float u,float v){
            float x=2045*(u-.5f),z=v*1560-1320;
            float h=6*sn(.036f*x+.019f*z+.13f*t)+4*sn(.021f*x-.051f*z-.083f*t)+2.2f*sn(.062f*z-.05f*x+.17f*t);
            return Point({x,186+h,z},teal,x,z);
        });
    }
    void swimmer(){
        auto neck=[&](float u,float v,float extra){
            V root=a.root-Y*43+X*9,end=a.skull(0,-29,-14),n=unit(end-root);
            V side=unit(mix(X,a.skull.x,.68f*v)),front=unit(cross(side,n));side=unit(cross(n,front));
            float angle=tau*u;
            float cord=3.4f*g(abs(sn(angle)),.72f+.16f*v,.16f)*sn(pi*v);
            float r=32+14*sq(1-v)+11*sq(v)+cord+extra;
            r-=3.6f*g(v,.58f,.21f);
            return mix(root,end,v)+(side*sn(tau*u)+front*(.95f*cs(tau*u)))*r;
        };
        s.grid(57,24,FACE,a.skin,219,167,[&](float u,float v){return neck(u,v,0);},true);
        s.grid(54,21,CLOTH,[&](float u,float v){
            V c=mix(rgb(0x10203a),rgb(0xf05529),window(.37f,.41f,.68f,.72f,v));
            return Point(neck(u,.04f+.33f*v,6.2f+1.6f*sn(13*pi*v)),c,u*227,v*50);
        },true);
        s.tube(51,8,CLOTH,rgb(0x0c2037),[&](float u){return neck(u,.37f,3.6f);},4.23f);
        {
            Local l(s,a.skull);
            a.head();
            V root=rgb(0x381d19),ends=rgb(0x9f4c24);
            for(int j=0;j<96;j++){
                float x=randpm(j,391)*49;
                float y=-15+11*randpm(j,55)-4*sn(x*.11f);
                V p=a.front(x,y,.61f);
                float r=.24f+.62f*noise(j,51);
                s.egg(p,{r,r,r*.61f},a.skin*.63f,FACE,6,5);
            }
            auto base=[&](float u,float v){
                float th=(u-.5f)*tau;
                float side=sn(th),z=cs(th);
                float line=-.42f+.79f*z+.063f*cs(4*th+.3f)+.19f*sq(z)+.25f*g(abs(th),1.56f,.39f);
                float y=mix(line,1.57f,v);
                return V(78*side*cs(y),13+104*sn(y),-7+85*z*cs(y));
            };
            s.grid(88,28,HAIR,root,430,181,base,true);
            for(int j=0;j<7;j++){
                s.tube(94,4,HAIR,mix(root,ends,.19f+.051f*j),[&](float u){
                    return base(u,.008f*j+.017f*sn(u*21+j*1.7f));
                },.54f);
            }
            for(int j=0;j<363;j++){
                float u=j<189?(j+.5f)/189.f:noise(j,19);
                float v=j<189?.045f*noise(j,72):noise(j,48)*.76f;
                V p=base(u,v),r=unit(p-Y*11);
                float lift=8+53*noise(j,59);
                float dist=154+119*noise(j,66);
                float th=(u-.5f)*tau;
                float sway=sn(.084f*t+4*th+v);
                V left=a.skull.inverse(a.skull.p-X);
                V crown=V(p.x*1.17f+9*sway,73+34*cs(th)+35*v+12*sway,-79);
                V flank=V(21*sn(th),37+43*cs(th)+63*v,-111)+left*64;
                V exit=V(31*sn(th),25+lift+44*v,-98)+left*dist;
                float vol=1.52f+2.75f*noise(j,176);
                auto path=[&](float w){
                    float wave=sn(.118f*t-9*w+th*3+.12f*j);
                    float wave2=sn(.087f*t-9*w+th*3);
                    V q=cubic(p,crown,flank,exit,w);
                    q+=r*(34*sn(pi*w)+17*sn(tau*w)-4.46f);
                    q+=V(21*wave*w,17*wave*w+24*wave2*w,9*wave2*w);
                    q+=Y*(18*sway*sq(w)+15*sq(w)*sn(13*w+t*.084f+j));
                    return q;
                };
                V colour=mix(root,ends,.83f*noise(j,14));
                s.tube(27,6,HAIR,colour,path,[&](float w){return .19f+(1-w)*vol*S(-.02f,.12f,w);});
                if(j%2==1)s.tube(27,4,HAIR,ends*1.23f,[&](float w){return path(w)+r*vol*(1-w)*S(0,.13f,w);},.37f);
            }
            for(int j=0;j<104;j++){
                float u=.5f+.27f*randpm(j,719);
                float h=21+21*noise(j,65),phase=17*noise(j,61);
                V p=base(u,.03f),n=unit(p-Y*11);
                V o=n*8;
                s.tube(22,4,HAIR,mix(root,ends,.19f+.74f*noise(j,168)),[&](float v){
                    float w=sn(t*.095f+phase);
                    V q=cubic(p,p+n*h+V(9*w,h,-23),p+n*71+V(w*18,h+21,-83),p+V(19*w,h*1.77f,-197),v);
                    return q+V(7*sn(v*8+phase+t*.08f)*v,8*sn(v*7+phase+t*.061f)*v,0);
                },[&](float v){return .22f+.48f*sn(pi*v);});
            }
            for(int j=0;j<22;j++){
                float u=.42f+.13f*randpm(j,25);
                V p=base(u,.01f),n=unit(p);
                s.tube(22,4,HAIR,mix(root,ends,noise(j,6)),[&](float v){
                    return p+n*(2.4f+17*sn(pi*v))+V(14*v*sn(t*.11f+j),47*v,-76*v*v);
                },[&](float v){return .23f+.56f*(1-v);});
            }
        }
        Local clothing(s,pose(a.root,.61f,-.12f,-.077f));
        auto suit=[&](float u,float v){
            float th=tau*u,r=34+148*sqrt(v);
            return V(r*sn(th),12-115*v+19*sq(sn(th))+1.2f*cs(th*16+v*6)-28*pos(cs(th)),(38+62*sqrt(v))*cs(th));
        };
        s.grid(104,26,CLOTH,[&](float u,float v){
            float th=tau*u;
            float band=g(abs(sn(th)),.72f,.27f);
            V c=mix(rgb(0x0f2234),rgb(0xd03b19),band);
            return Point(suit(u,v),c,u*661,v*177);
        },true);
        for(float d:{-1.f,1.f})for(int i=0;i<3;i++){
            s.tube(15,6,CLOTH,i?rgb(0xe8511e):rgb(0xe9c291),[&](float v){
                return suit((.099f+.01f*i)*d,.02f+v*.84f)+V(d*2,1.47f,1.82f);
            },1.48f);
        }
    }
    void goldfish(){
        Local l(s,axis);
        float tailPhase=.34f*t+2.1f*sn(.14f*t);
        auto bend=[&](V p){
            float v=sat((20-p.z)/92);
            p.x+=sq(v)*sn(tailPhase-3.1f*v)*(19-9*swerve);
            return p;
        };
        auto scale=[&](float y,float z){
            float patch=sn(z*.16f+.11f*y)+.48f*sn(y*.31f-z*.12f);
            return mix(rgb(0xff6a0d),rgb(0xffe6bc),S(.82f,1.22f,patch));
        };
        s.grid(49,39,BLOOM,[&](float u,float v){
            float a=tau*u,z=-39+v*79;
            float r=powf(pos(sn(pi*v)),.74f)*(.61f+.71f*v);
            r=mix(r,.19f,S(.28f,.0f,v));
            float y=sn(a)*23*r;
            V p=bend(V(cs(a)*14.9f*r,y,z));
            V c=scale(y,z)*(.91f+.16f*sn(a));
            return Point(p,c,u*119,z);
        },true);
        for(float d:{-1.f,1.f}){
            V p=bend(V(11.3f*d,4,23));
            s.egg(p,{5.21f,5.6f,5.46f},rgb(0xffb21c),PLUME,16,9);
            s.egg(p+V(2.45f*d,.19f,1.3f),{3.9f,4.12f,4.19f},rgb(0x12212c),PLUME,16,10);
            s.egg(p+V(5.77f*d,1.68f,2.61f),{1.17f,1.17f,1.17f},bright,GLINT,8,6);
            s.tube(17,5,LASH,rgb(0xd54a12),[&](float u){
                return bend({d*(14.41f-3*sq(u*2-1)),(u-.5f)*27,13+5*sq(u*2-1)});
            },.79f);
        }
        s.egg({0,-2,39},{3.71f,2.5f+answer,2},rgb(0x45190e),PLUME,15,8);
        s.tube(24,6,PLUME,rgb(0xff8543),[&](float u){
            return V(4*cs(tau*u),-2+sn(tau*u)*(2.73f+answer),40+answer*1.34f);
        },1.31f);
        for(int i=0;i<4;i++){
            auto fin=[&](float u,float v){
                float a=u*2-1,d=i==0?-1:1;
                if(i<2)return bend(V(d*(11+v*(19+6*sn(.35f*t)-5*swerve)),-4+v*(10*a-4+5*sn(.41f*t)),-3-16*v+9*a));
                if(i==2)return bend(V(2.2f*v*sn(tailPhase+u*4),16-6*u+18*v*sn(pi*u),12-37*u-19*v));
                return bend(V(3*sn(tailPhase+u*6)*v,4*a+v*((27-9*swerve)*a+4*sn(tailPhase)+16*g(t,77,4)), -35-v*(26+(17-6*swerve)*sq(a))));
            };
            s.grid(23,13,PLUME,[&](float u,float v){
                V c=mix(rgb(0xff5311),rgb(0xffb931),v);
                return Point(fin(u,v),c,u*29,v*42);
            });
            for(int j=0;j<15;j++){
                float u=j/14.f;
                s.tube(8,4,PLUME,rgb(0xffcc65),[&](float v){return fin(u,v)+Y*.21f;},[&](float v){return .58f-.42f*v;});
            }
        }
    }
    float caustic(float x,float y)const{
        // Two crossing trains of waves. Distort the source plane before the light
        // is projected, so the crests join on the face, fish and city.
        float u=.053f*x+.46f*sn(.071f*y-.086f*t);
        float v=.061f*y+.51f*sn(.046f*x+.106f*t);
        float a=sn(u+t*.054f+sn(2.4f*v+t*.15f));
        float b=cs(1.34f*v+.82f*sn(u*1.4f+t*.063f)+t*.075f);
        float c=sn(u*1.86f-v*1.78f+t*.11f+.81f*b);
        float edge=min(abs(a+b*.88f),abs(c+.71f*a));
        return .21f+.29f*(a+.31f*b)+.72f*bell(edge/.19f)+.28f*bell(edge/.066f);
    }
    V shade(const Surface& p,int x,int y){
        auto m=p.mat;
        float depth=-s.cam.f.inverse(p.p).z;
        V v=p.view,c=p.c,n=p.n,q=p.p;
        if(m==AQUA){
            if(s.control)return teal;
            V r=unit(n*2*dot(n,v)-v);
            float glimpse=clamp(.57f+r.y*.59f-.36f*r.x,0.f,1.f);
            float white=S(.34f,.86f,abs(r.x*.41f+r.y));
            float rays=caustic(q.x,q.z);
            return mix(V(0,76,107),V(83,211,217),glimpse)+V(178,172,121)*(white+.39f*rays);
        }
        float u=q.x-.44f*q.y,w=q.z-.13f*q.y;
        float flux=s.control?.38f:caustic(u,w);
        float beam=s.control?0:sharp(.5f+.5f*sn(.023f*u+.66f*sn(.038f*w+.057f*t)),3.f);
        if(m==WALL)return c+V(14,42,49)*beam;
        if(m==GLINT)return c*1.36f;
        if(m==LAMP)return mix(c,V(8,93,126),.33f);
        bool far=m==ARCH,gold=m==BLOOM||m==PLUME;
        V l=unit(lamp-q);
        float oc=far?1:softShadow(s,q,1.71f,.22f,2);
        float ao=far?.93f:edges(s,x,y,depth,7);
        float co=pos(.69f*dot(l,n)+.31f);
        float back=sharp(dot(unit(V(-.72f,.67f,-.21f)),n),3.11f);
        float left=pos(dot(unit(V(.87f,-.18f,.17f)),n));
        float fres=sq(1-pos(dot(n,v)));
        float spec=sharp(dot(n,unit(l+v)),32);
        if(m==BLOOM){
            float row=p.u/3.9f,col=p.v/4.13f;
            float j=floorf(row);
            col+=.5f*int(j);
            float h=frac(col)+.27f*sq(frac(row)*2-1);
            float border=S(.91f,1,h)*S(1.24f,1.01f,h);
            float light=.26f*border+.13f*noise(int(j),int(floorf(col)));
            c=c*(.84f+light)+V(22,18,6)*border;
        }
        V sky=V(.19f,.37f,.54f)+V(.21f,.23f,.22f)*left;
        V key=V(1.06f,1.05f,.85f)*((.58f+.51f*flux+.31f*beam)*co*oc);
        V out=c*(sky+key);
        out+=V(88,204,219)*back*(m==HAIR?.54f:.61f);
        out+=V(92,161,172)*fres*.48f;
        out+=V(166,212,193)*spec*(gold?.76f:m==LIPS?.55f:.26f);
        if(m==FACE)out+=V(41,17,7)*sn(pi*co);
        if(!s.control&&!far)out+=V(81,128,103)*pos(flux-.5f)*(.39f+.51f*co)*oc;
        if(gold)out+=c*V(.48f,.19f,.08f);
        if(m==EYE)out=mix(out,p.c,.34f);
        out*=ao;
        float haze=.71f*S(1020,1740,depth);
        out=mix(out,V(10,116,146)+V(19,45,49)*beam,haze);
        return out;
    }
    V hoopCentre(Hoop h,float u){
        Frame f=upright(h.p,h.n);
        float a=tau*u,r=h.r*(1+.038f*sn(3*a+.13f*t)+.021f*sn(7*a-.27f*t));
        return f(r*cs(a),r*sn(a),r*.058f*sn(5*a+.11f*t));
    }
    float hoopRadius(Hoop h,float u){
        return h.thick*(.97f+.09f*sn(tau*8*u+.24f*t)+.046f*sn(tau*17*u-.43f*t));
    }
    void hoop(Hoop h){
        if(h.age<=0||h.p.y>249)return;
        Frame f=upright(h.p,h.n);
        auto centre=[&](float u){return hoopCentre(h,u);};
        s.tube(121,21,FOAM,bright,centre,[&](float u){return hoopRadius(h,u);});
        for(int i=0;i<72;i++){
            float d=h.thick*(1.09f+1.23f*noise(i,48));
            float u=i/72.f;
            V p=centre(u)+f.dir({d*cs(tau*u)*sn(i+.19f*t),d*sn(tau*u)*sn(i+.19f*t),d*cs(i+.19f*t)});
            float r=h.thick*(.071f+.247f*noise(i,31));
            s.egg(p,{r,r*.91f,r},bright,FOAM,8,5);
        }
    }
    void bubbles(){
        hoop(large);hoop(small);
        for(int i=0;i<113;i++){
            float u=frac(noise(i,21)+t*(.005f+.013f*noise(i,16)));
            V p(322*randpm(i,12)+8*sn(7*u+i),u*542-311,480*randpm(i,20)-98);
            if(p.x<147&&p.x>-211&&p.z>-90)continue;
            float r=.63f+2.34f*noise(i,7);
            s.egg(p,{r,r*.89f,r},bright,FOAM,9,6);
        }
        for(int i=0;i<33;i++){
            float age=t-124-17*noise(i,7);
            if(age<0)continue;
            V p=Scene(s,t-age).lip+V(8+age*(2.7f+.81f*randpm(i,6)),age*(3.6f+1.06f*randpm(i,61)),9+age*2.14f+8*randpm(i,5));
            float r=(.93f+3.81f*noise(i,81))*S(0,3,age);
            s.egg(p,{r,r*.89f,r},bright,FOAM,11,7);
        }
    }
    void resolveWater(){
        vector<V> plate=s.color;
        auto sample=[&](float x,float y){
            x=clamp(x,0.f,s.w-1.01f);y=clamp(y,0.f,s.h-1.01f);
            int i=int(y)*s.w+int(x);float u=frac(x),v=frac(y);
            return mix(mix(plate[i],plate[i+1],u),mix(plate[i+s.w],plate[i+s.w+1],u),v);
        };
        s.verts.clear();s.tri.clear();
        bubbles();s.raster<false>();
        for(int y=0;y<s.H;y++)for(int x=0;x<s.W;x++){
            Hit h=s.hits[y*s.W+x];
            if(h.t<0)continue;
            int i=(y/s.ss)*s.w+x/s.ss;
            if(h.depth<s.z[i])continue;
            Surface p=s.surface(h);
            V n=p.n,v=p.view,c=plate[i];
            float nv=pos(dot(n,v));
            float refract=1-sq(1.333f)*(1-nv*nv);
            V reflection=n*(2*nv)-v;
            if(!s.control){
                float bias=(1-nv)*s.w*.027f;
                V g=sample((x+.5f)/s.ss-bias*dot(n,s.cam.f.x),(y+.5f)/s.ss+bias*dot(n,s.cam.f.y));
                V mirror=mix(V(7,58,82),V(167,248,239),S(-.2f,.72f,reflection.y));
                float ring=sharp(.5f+.5f*sn((reflection.y-.32f*reflection.x)*7),4.8f);
                mirror+=V(81,112,131)*ring;
                c=mix(g,mirror,.27f+.69f*S(.13f,-.12f,refract));
                c+=V(93,158,172)*(S(.36f,.11f,nv)+.71f*bell(refract/.16f));
                c+=V(206,218,193)*sharp(dot(reflection,unit(lamp-p.p)),15);
            }else c=V(81,174,193)*(.59f+.41f*pos(dot(n,unit(lamp-p.p))));
            s.color[i]+=(c-plate[i])*(1.f/(s.ss*s.ss));
        }
    }
    void print(){
        V eye(-61+164*S(0,106,t),-52+19*sn(.039f*t),842+51*swerve-16*amused);
        s.cam=View(s.W,s.H,eye,{-13+27*S(0,70,t)-26*S(94,143,t),-4+27*swerve,15},1.49f);
        s.shadows(1002,lamp,{-6,8,0},1.41f);
        city();int human=s.verts.size();swimmer();int koi=s.verts.size();goldfish();
        if(getenv("STUDY_CONTACT")&&t>=38){
            float headgap=1e6f,fishgap=1e6f;V local;
            V curve[122];float radius[122];
            for(int k=0;k<=121;k++){
                curve[k]=hoopCentre(large,k/121.f);radius[k]=hoopRadius(large,k/121.f);
            }
            for(int i=human;i<int(s.verts.size());i++){
                V v=s.verts[i].p-large.p;
                float d=dot(v,large.n);
                float gap=sqrt(sq(len(v-large.n*d)-large.r)+d*d)-large.thick;
                if(i>=koi&&gap<fishgap+14){
                    gap=1e6f;
                    for(int k=0;k<121;k++){
                        V w=s.verts[i].p-curve[k],a=curve[k+1]-curve[k];
                        float u=sat(dot(w,a)/dot(a,a));
                        gap=min(gap,len(w-a*u)-mix(radius[k],radius[k+1],u));
                    }
                }
                if(i<koi)headgap=min(headgap,gap);else if(gap<fishgap){fishgap=gap;local=axis.inverse(s.verts[i].p);}
            }
            fprintf(stderr,"frame %d air ring clearance in mm, nominal face %.1f fish vertices %.1f at (%.1f,%.1f,%.1f)\n",int(t+.5f),headgap,fishgap,local.x,local.y,local.z);
        }
        s.develop([&](auto q,int x,int y){return shade(q,x,y);});
        auto back=s.blur(s.color,int(s.w*.0069f),2);
        for(int i=0;i<s.w*s.h;i++){
            float d=1/max(1e-7f,s.z[i]);
            s.color[i]=mix(s.color[i],back[i],.94f*S(974,1236,d)+.13f*S(655,411,d));
        }
        resolveWater();
        auto focus=s.blur(s.color,int(s.w*.0039f),2);
        vector<V> high(s.color.size());
        for(int i=0;i<s.w*s.h;i++){
            V c=s.color[i];
            high[i]=c*S(151,243,max(c.y,c.z));
        }
        auto halo=s.blur(high,int(s.w*.0114f),2);
        for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
            int i=y*s.w+x;float d=1/max(1e-7f,s.z[i]);
            V c=s.color[i];
            float u=x/float(s.w),v=y/float(s.h);
            if(!s.control){
                c=mix(c,focus[i],.103f);
                c+=halo[i]*.237f;
                float beam=.5f+.5f*sn((u+.33f*v)*39+sn(u*44+.061f*t)+.26f*sn(t*.071f));
                beam=powf(beam,3.1f)*g(v,-.16f,.91f);
                c+=V(16,39,54)*beam*(.47f+.53f*S(799,1319,d));
                c+=V(13,25,26)*g(u,.84f,.32f)*g(v,.08f,.25f);
            }
            c*=1-.64f*sq(u-.5f)-.58f*sq(v-.45f);
            s.color[i]=curve(c)+white*(1.94f*randpm(x,y));
        }
    }
};
inline void run(Stage& s){Scene(s).print();}
}
