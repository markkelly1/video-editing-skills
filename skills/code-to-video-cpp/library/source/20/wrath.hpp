#pragma once
#include "studio.hpp"

namespace wrath {
constexpr V stone=rgb(0xbbbfb0),dark=rgb(0x747e79),chalk=rgb(0xe5ddbd),pewter=rgb(0x475452);
constexpr V sun(-694,519,222);
struct Break{
    static constexpr int w=644,h=832;
    vector<float> temp,bruise;
    float age;
    Break(float time):temp(w*h),bruise(w*h),age(time){}
    void segment(V p,V q,float radius,float front,float depth){
        p=p*3+V(w*.5f,h*.5f);
        q=q*3+V(w*.5f,h*.5f);
        int x0=max(0,int(min(p.x,q.x)-14)),x1=min(w-1,int(max(p.x,q.x)+14));
        int y0=max(0,int(min(p.y,q.y)-14)),y1=min(h-1,int(max(p.y,q.y)+14));
        float id=1/max(.001f,dot(q-p,q-p));
        for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
            int i=y*w+x;
            V a=V(x,y)-p;
            float u=sat(dot(a,q-p)*id);
            float d=len(a-(q-p)*u);
            float r=radius*(1+.17f*randpm(x/2,y/2));
            float glow=front*(S(r+1.f,r-.9f,d)+.29f*bell(d/(r+4))+.075f*bell(d/9));
            temp[i]=max(temp[i],glow);
            bruise[i]=max(bruise[i],S(1.6f*r+1,r-.12f,d)*depth);
        }
    }
    void branch(V p,V dir,int steps,int seed,float start,float power,int tier){
        V d=dir;
        for(int j=0;j<steps;j++){
            float time=start+j*.56f;
            if(age<time-2)break;
            float u=j/float(steps);
            d=unit(d*.47f+dir*.53f+V(randpm(seed,j,3),randpm(seed,j,4))*.63f);
            V q=p+d*(3+3.5f*noise(seed,j,5));
            float radius=power*(2.9f-1.84f*u);
            float heat=S(time-1,time+3,age)*(.42f+.58f*S(time+60,time+3,age));
            segment(p,q,radius,heat,S(time-1,time+2,age));
            if(tier&&j>1&&j%5==1){
                V drift=roll(d,(noise(seed,j,11)<.5f?-1:1)*(.58f+.6f*noise(seed,j,12)));
                branch(p,drift,int(4+11*noise(seed,j,16)),seed+j*53,time+.66f,power*.59f,tier-1);
            }
            p=q;
        }
    }
    void draw(){
        V root(17,107);
        branch(root,{-.27f,-1},47,12,56,1.1f,2);
        branch(root,{.44f,-1},39,29,56,1,2);
        branch(root,{-1,-.46f},31,69,57,.96f,1);
        branch(V(-31.f,8),{-.25f,-1},29,128,74,.96f,2);
        branch(V(33.f,8),{.57f,-1},23,93,73,1,2);
        branch(V(-32.f,5),{-.95f,-.08f},20,15,76,.73f,1);
        branch(V(32.f,7),{1,.15f},22,192,76,.91f,1);
    }
    V at(V p)const{
        float x=p.x*3+w*.5f,y=p.y*3+h*.5f;
        if(x<0||y<0||x>=w-1||y>=h-1)return {};
        int i=int(y)*w+int(x);float u=frac(x),v=frac(y);
        auto interp=[&](const vector<float>& a){return mix(mix(a[i],a[i+1],u),mix(a[i+w],a[i+w+1],u),v);};
        return V(interp(temp),interp(bruise),temp[i+1]-temp[i+w]);
    }
};
struct Scene{
    Stage& s;
    float t,peck,wake,anger,snap,fire,depart,tilt,turn;
    Actor a;
    Break cracks;
    Frame roost;
    V feather,fly;
    float e(std::initializer_list<std::pair<float,float>> k){return easing(t,k);}
    Scene(Stage& stage):s(stage),t(s.t),a{s},cracks(t){
        wake=S(52,74,t);
        peck=g(t,41,2.9f)+g(t,56,2.52f);
        anger=S(68,81,t)*S(126,108,t);
        fire=S(66,78,t)*(.33f+.67f*S(135,97,t));
        snap=window(82,96,99,117,t);
        depart=S(87,112,t);
        turn=e({{0,-.24},{55,-.24},{62,-.29},{65,-.29},{74,-.11},{82,-.07},{93,.36},{102,.6},{116,.54},{129,.24},{143,.051}});
        tilt=e({{0,.06},{55,.06},{60,.14},{72,.08},{84,.077},{95,-.27},{103,-.32},{118,-.09},{130,.002},{143,.056}});
        float roll=e({{0,.06},{56,.06},{61,.019},{71,.094},{81,.12},{92,-.041},{106,-.068},{121,.017},{140,.105}});
        V hero(-19-8*snap,-13+7*snap-4*peck,18*snap+19*wake);
        a.skull=pose(hero,turn,tilt,roll);
        if(const char* test=getenv("STUDY_PROFILE"))a.skull=pose(hero,atof(test),0,0);
        a.root={-25,-160,4};
        a.skin=stone;a.flush=dark;a.rouge=stone;a.brow=dark;a.iris=rgb(0xea993a);a.sclera=rgb(0xffd76b);
        a.mass=1.21f;a.wide=.91f;a.age=.66f;a.makeup=0;a.eyeSize=1.07f;a.bridge=1.19f;a.leanness=.94f;
        a.arch=e({{0,-.13},{53,-.13},{61,-.35},{69,.54},{75,.93},{83,-.23},{97,-.42},{113,-.11},{127,.32},{139,-.27}});
        a.frown=e({{0,.29},{51,.29},{60,.72},{74,.04},{85,1},{94,1.08},{109,.67},{121,.19},{138,.84}});
        a.blink=max({1-S(64,72,t),window(115,118,119,122,t),window(131,133,134,137,t)});
        a.open=e({{0,.44},{64,.72},{74,1.48},{85,.87},{93,1.22},{108,1.08},{114,.74},{127,1.26},{143,.7}});
        a.smile=e({{0,.12},{46,.12},{62,-.12},{75,-.16},{91,-.44},{110,-.28},{127,-.05},{141,-.36}});
        a.laugh=e({{0,0},{57,0},{66,.27},{79,.34},{87,.03},{96,.56},{104,.17},{111,0},{127,.22},{136,0}});
        a.aside=.46f*S(121,137,t);
        a.pout=.51f*g(t,134,8);
        roost=a.skull.child(pose({6,111,15},-.28f,0,-.014f));
        float r=t-86;
        fly={9.75f*pos(r),5.47f*pos(r)+.22f*sq(pos(r)),4*pos(r)};
        V high=a.skull(11,170,119);
        float hover=pos(t-92);
        feather=mix(V(112,174,116)+V(-1.53f*hover,-4.17f*hover,0)+V(31*sn(.252f*hover),8*sn(.31f*hover),21*sn(.14f*hover)),a.skull(a.front(0,-23,1.62f)),S(119,130,t));
        a.gaze=mix(high,roost(fly+V(79,43,91)),S(84,89,t));
        a.gaze=mix(a.gaze,feather,S(105,109,t));
        if(!s.control)cracks.draw();
    }
    void grounds(){
        s.grid(99,78,WALL,[&](float u,float v){
            float x=2222*(u-.5f),y=1777*(v-.5f);
            float cloud=hashnoise(x*.004f,y*.011f,16)*.73f+hashnoise(x*.017f,y*.022f,14)*.27f;
            V haze=mix(rgb(0xf6daa0),rgb(0x397188),S(-309,290,y));
            V c=mix(haze,rgb(0xf6e9c8),S(.41f,.89f,cloud)*.64f);
            c+=V(45,33,8)*g(x,-317,281)*g(y,49,271);
            return Point({x,y,-1237},c,u*2222,v*1777);
        });
        for(float d:{-1.f,1.f})for(int i=0;i<5;i++){
            V p(d*(252+36*i),-461,-323-i*162.f);
            float yh=688;
            s.grid(96,9,ARCH,[&](float u,float v){
                float a=u*tau,r=52-8*v+2.1f*cs(16*a);
                return Point(p+V(r*sn(a),v*yh,r*cs(a)),stone*.83f,u*287,v*695);
            },true);
            for(int j=0;j<5;j++){
                s.egg(p+V(0,yh+10*j,0),{46+j*4.f,9.8f,46+j*4.f},dark*1.43f,ARCH,23,9);
            }
            s.grid(8,2,ARCH,stone,415,90,[&](float u,float v){
                return p+V(d*(u-.5f)*173,yh+41+v*94,52+8*v);
            });
            // Through the arcade, stepped arches recede into morning haze.
            for(int j=0;j<3;j++){
                float r=250+i*36+j*16;
                s.tube(46,9,ARCH,j==1?dark:stone,[&](float u){
                    return V(r*cs(pi*u),150+.68f*r*sn(pi*u),p.z+16*sn(pi*u));
                },12.4f);
            }
        }
        for(int i=0;i<28;i++){
            float x=randpm(i,18)*622,y=474+randpm(i,05)*150;
            V p(x,-465,-809+139*sn(i*2));
            s.grid(17,34,ARCH,[&](float u,float v){
                float a=tau*u,d=(1-v*v)*powf(pos(sn(pi*v*.91f)),.38f)*(42+11*sn(4*a+v*11)+5*sn(21*a-v*17));
                return Point(p+V(d*sn(a),v*y,d*cs(a)),mix(rgb(0x182a23),rgb(0x636c44),noise(int(u*17),int(v*30))),u*181,v*y);
            },true);
        }
        for(float d:{-1.f,1.f})for(int j=-1;j<3;j++){
            auto bough=[&](float u){
                return V(d*(314-u*(106+15*j)+22*sn(pi*u)),264+39*j+24*d-u*(216+3*j)+19*sn(pi*u*2+j),-184+31*j+33*d+19*sn(1.7f*pi*u)+4*sn(t*.072f)*sq(u));
            };
            s.tube(29,6,ARCH,rgb(0x462f1b),bough,[](float u){return 4.8f*(1-u)+.51f;});
            for(int i=0;i<24;i++){
                float u=.3f+i*.029f;
                V p=bough(u);
                float r=(i%2?1:-1);
                V q=p+V((6+18*noise(i,j))*d*r,-12-17*noise(i,63),-24+47*noise(i,14));
                s.stick(p,q,.72f,rgb(0x462f1b),ARCH,5);
                V side=unit(cross(p-q,Z));
                for(int k=0;k<3;k++){
                    V tip=q+V(d*(14*randpm(i,j,k)-9),-17-27*noise(i,j+7,k),18*randpm(i,j+1,k));
                    s.grid(4,7,ARCH,[&](float u,float v){
                        float a=u*2-1;
                        V pos=mix(q,tip,v)+side*(a*8*sn(v*pi))+Z*(6*sn(v*pi)-3*abs(a));
                        V c=mix(rgb(0x151c15),rgb(0xa6a051),.44f+.31f*a+.22f*noise(i,k));
                        return Point(pos,c,u*15,v*34);
                    });
                }
                if(i%3==1)s.egg(q,{4.6f,6,5},rgb(0x3f2933),ARCH,8,6);
            }
        }
    }
    V ridge(int i,float u)const{
        return V(6+9.74f*i+3.4f*sn(5*u),97+7*sn(pi*u)-.73f*i*i,-21+66*u);
    }
    float crown(V p)const{
        float y=57+59*sqrt(pos(1-sq(p.x/88)-sq((p.z+18)/84)));
        for(int i=-3;i<=3;i++)for(int j=-2;j<=2;j++){
            V b=ridge(i,sat((p.z+21+1.4f*j)/66));
            float q=sq(8.57f)-sq(p.x-b.x)-sq(p.z-b.z);
            if(q>0)y=max(y,b.y+sqrt(q));
        }
        return y;
    }
    void guardian(){
        // All the locks are separately chased. The mouth carries the beard as the jaw drops.
        a.neck(1.39f);
        Local head(s,a.skull);
        a.head();
        V marble=stone*.89f;
        for(float d:{-1.f,1.f}){
            s.tube(26,10,STONE,marble,[&](float u){
                float x=d*(11+48*u);
                float y=22+5*sn(pi*u)+a.arch*5*sn(pi*u)-a.frown*9*(1-u);
                return a.front(x,y,2.41f);
            },[&](float u){return (.61f+4.11f*sn(pi*(.12f+.88f*u)));});
            for(int k=0;k<12;k++){
                float v=k/11.f;
                float x=10+50*v;
                V p=a.front(x*d,-55+25*v*v+5*a.smile,2.74f);
                V end(d*(2+53*v),-115+52*sq(v)-5*a.laugh,54-31*sq(v));
                V mid=mix(p,end,.5f)+V(7*d*sn(5*v),3,16);
                auto lock=[&](float u,float off){
                    V b=cubic(p,mix(p,mid,.77f),mid+V(0,-15,0),end,u);
                    float phi=2*pi*u+v*5;
                    return b+V(d*(5*sn(phi)+off),3*cs(phi),5*cs(phi)+7.6f*off);
                };
                s.tube(24,8,STONE,marble*(.84f+.18f*noise(k,2)),[&](float u){return lock(u,0);},[&](float u){return 1.1f+8.9f*sqrt(pos(sn(u*pi)));});
                for(int i=0;i<2;i++)s.tube(23,5,STONE,stone*.93f,[&](float u){
                    return lock(u,0)+V((i?2.3f:-2)*sn(u*pi),0,9.5f*sn(pi*u));
                },[&](float u){return 1.1f*sn(pi*u);});
            }
            for(int k=0;k<4;k++){
                s.tube(19,7,STONE,marble*(.85f+.08f*k),[&](float u){
                    V p=a.front((5+31*u)*d,-38-k*1.81f-6*u,4);
                    return p+V(d*7*u,-14*u*u,5*sn(pi*u));
                },[&](float u){return 3.3f*sqrt(pos(sn(pi*u)));});
            }
        }
        // A laurel wreath tags the likeness as a victor.
        s.egg({0,57,-18},{88,59,84},marble*.91f,STONE,41,23);
        for(int i=0;i<25;i++){
            float th=tau*i/25;
            V p(73*sn(th),44+8*cs(th),67*cs(th)-7);
            V end(63*sn(th+.39f),77+8*sn(i),55*cs(th+.39f)-6);
            s.tube(27,9,STONE,marble,[&](float u){
                V b=mix(p,end,u);
                float h=tau*1.3f*u;
                return b+V(9*sn(h)+5*sn(th),14*cs(h),6*sn(h)+7*cs(th));
            },[&](float u){return 9+5*sn(pi*u);});
        }
        for(float d:{-1.f,1.f}){
            for(int k=0;k<11;k++)for(int j=0;j<2;j++){
                float th=(.035f+k*.134f)*d;
                V base(83*sn(th),57-10*sq(sn(th)),80*cs(th)-1);
                Frame f=pose(base,th,0,d*(j?.78f:1.61f));
                auto leaf=[&](float u,float v){
                    float w=(2*u-1);
                    return f(w*11*sn(pi*v),35*v,7*sn(pi*v)+w*w*2+5*v*v);
                };
                s.grid(8,14,STONE,[&](float u,float v){
                    return Point(leaf(u,v),mix(dark,chalk,.31f+.45f*v),u*27,v*38);
                });
                s.tube(12,5,STONE,chalk*.83f,[&](float u){return leaf(.5f,u)+Z*.61f;},.91f);
            }
        }
        for(int i=-3;i<=3;i++){
            s.tube(16,7,STONE,marble*(.83f+.046f*abs(i)),[&](float u){
                return ridge(i,u);
            },8.57f);
        }
    }
    void torso(){
        Local base(s,pose({-25,-145,-8},-.19f));
        s.grid(102,30,STONE,[&](float u,float v){
            float th=tau*u;
            float fold=4.4f*sn(th*21+6*v)+9*sn(th*8-v*4);
            float r=51+174*sqrt(v)+fold;
            return Point({r*sn(th),9-104*v-12*cs(th)+fold,(46+80*sqrt(v)+fold)*cs(th)},stone*.82f,u*896,v*301);
        },true);
    }
    void plume(Frame f,float r,float span,V colour,int k){
        s.grid(5,11,PLUME,[&](float u,float v){
            float a=2*u-1,w=r*powf(pos(sn(pi*v)),.57f);
            V c=mix(colour,colour*.4f+.6f*rgb(0x313e52),window(.45f,.52f,.63f,.67f,v));
            c*=.74f+.17f*noise(k)+.12f*a+.18f*g(a,0,.14f);
            return Point(f(span*v,w*a,1.71f*sn(pi*v)-a*a*.85f),c,v*span,u*11);
        });
    }
    void pigeon(){
        float arrival=pos(26-t),air=S(34,23,t)+S(79,88,t);
        float fl=air*sn((t-21)*.66f);
        V bird=fly+V(-arrival*10.2f,arrival*1.52f+.019f*sq(arrival)+3.f*fl,arrival*2.72f);
        Frame f=roost.child(pose(bird,-.13f,g(t,49,7)*.13f,0));
        Local here(s,f);
        V grey=rgb(0xaab3bb),blue=rgb(0x456480),indigo=rgb(0x35425e);
        V feet=rgb(0xd84821);
        float duck=.83f*g(t,28,3.5f)+.73f*g(t,83,3.1f);
        float startle=g(t,75,5);
        V rib(-1,26+3*air-5*peck-6*duck+4*startle,0);
        V head=rib+V(16+11*peck+2.5f*sn(.5f*t)-5*startle,20-28*peck+3*startle-9*air,3*sn(.2f*t));
        // A foot stays on the same stone when the pigeon bobs or pitches forward to peck.
        Frame base=roost.child(pose({},-.13f));
        auto perched=[&](V p,float h){
            V q=a.skull.inverse(base(p));q.y=crown(q)+h;
            return f.inverse(a.skull(q));
        };
        for(float d:{-1.f,1.f}){
            float lag=d>0?0:1.21f;
            float plant=window(23+lag,25.7f+lag,85.7f-lag,87.8f-lag,t);
            float clutch=window(25.1f+lag,30.8f+lag,82.6f-lag,86.1f-lag,t);
            V pad(-3.1f*d,0,7.4f*d);
            V flight=pad+V(8*g(t,24,3)-6*S(84,90,t),1+5*air,0);
            V ankle=mix(flight,perched(pad,2.64f-.76f*clutch),plant);
            V knee=rib+V(-5-2*duck,-9.8f,6.3f*d);
            s.stick(ankle,knee,1.23f,feet,PLUME,9);
            s.egg(ankle,{1.88f,1.84f,1.74f},feet,PLUME,10,7);
            for(int i=-1;i<=2;i++){
                V out=i==2?V(-7.6f,0,1.81f*d):V(13.1f-2.46f*abs(i),0,5.36f*i);
                auto joint=[&](float u){
                    V p=flight+out*u-Y*(1.61f*u+2.96f*u*u);
                    float curl=clutch*S(.36f,1,u);
                    V q=pad+out*(u-.14f*curl);
                    float height=mix(2.64f-.76f*clutch,1.13f,u)+1.04f*sn(pi*u)
                               +2.44f*u*(1-clutch)-.87f*curl;
                    return mix(p,perched(q,height),plant);
                };
                s.tube(10,7,PLUME,feet,[&](float u){return joint(.81f*u);},[&](float u){return 1.27f-.42f*u;});
                s.tube(5,6,PLUME,rgb(0x672e18),[&](float u){return joint(.81f+.19f*u);},[&](float u){return .87f-.77f*u;});
            }
        }
        for(int i=-5;i<=5;i++){
            V p=rib+V(-11,0,i*.91f);
            Frame r=pose(p,-.061f*i,1.49f,pi+.17f+.17f*air);
            plume(r,3.8f,37-abs(i)*.54f,grey,i);
        }
        s.grid(29,24,PLUME,[&](float u,float v){
            float th=u*tau,r=powf(pos(sn(v*pi)),.54f)*(.76f+.39f*v);
            V p=mix(rib+V(-33,-10,0),rib+V(25,12-18*peck,0),v)+V(0,17.4f*sn(th)*r,15.8f*cs(th)*r);
            V c=mix(grey,blue,S(.62f,.94f,v)*.71f);
            return Point(p,c,u*96,v*63);
        },true);
        s.grid(27,12,PLUME,[&](float u,float v){
            float a=u*tau;
            V n=unit(head-rib),t=unit(cross(Z,n));
            float r=(11.9f-1.71f*v)*(1-.18f*sn(pi*v));
            V p=mix(rib+V(11,5,0),head,v)+(t*cs(a)+Z*sn(a))*r;
            V c=mix(rgb(0x355d6b),rgb(0x54447d),.5f+.5f*sn(a+v*8));
            c=mix(blue,c,S(.11f,.54f,v));
            return Point(p,c,u*76,v*26);
        },true);
        {
            float look=.21f*sn(t*.18f)-.87f*startle;
            Local l(s,pose(head,look,.04f,-1.27f*peck-.24f*duck+.36f*startle));
            s.egg({},{12.4f,11.9f,10.4f},blue,PLUME,26,14);
            s.egg({5,-3,0},{9.4f,7.3f,8.7f},blue,PLUME,21,13);
            for(float d:{-1.f,1.f}){
                V eye(5,2,d*9.5f);
                s.egg(eye,{2.95f,2.95f,1.46f},rgb(0xff8e24),PLUME,14,8);
                s.egg(eye+Z*d*.82f,{1.93f,2.11f,1.17f},rgb(0x131528),PLUME,12,9);
                s.egg(eye+V(.84f,.9f,d*1.96f),{.69f,.69f,.55f},chalk,GLINT,8,7);
            }
            s.tube(14,8,PLUME,indigo*.61f,[&](float u){return V(10+14*u,-1-3*u-2*u*u,0);},[&](float u){return 3.64f*sqrt(1-u);});
            s.egg({13,-1,0},{4.3f,3.2f,3.5f},chalk,PLUME,13,9);
        }
        for(float d:{-1.f,1.f}){
            V p=rib+V(9,6,d*11);
            V axis=unit(V(-.35f,fl*1.2f+.26f,d*(.38f+.89f*air)));
            V fold=unit(V(-1,-.26f,d*.09f));
            for(int k=0;k<14;k++){
                float v=k/13.f;
                V root=p+V(-21*v,-v*5,3*d);
                V wing=unit(mix(fold+V(0,-.19f*v,0),axis+V(.42f-1.1f*v,.32f-.44f*v,0),air));
                V side=unit(cross(unit(V(0,-1.f,d*1.2f)),wing));
                V n=cross(wing,side);
                Frame r{root,wing,side,n};
                float span=32-7*v+34*air;
                plume(r,4.2f,span,mix(grey,blue,v*.64f),k);
            }
            for(int k=0;k<12;k++){
                float v=k/11.f;
                V root=p+V(-19*v,1-11*v,3*d);
                V wing=unit(mix(fold+V(0,.12f*v,0),axis+V(.31f-v,.42f-.51f*v,0),air));
                V side=unit(cross(unit(V(0,-1.f,d*.95f)),wing));
                Frame r{root,wing,side,cross(wing,side)};
                plume(r,6.1f,19+18*air,mix(grey,blue,.21f),k);
            }
        }
    }
    void drifting(){
        if(t<92)return;
        float rest=S(119,130,t),flutter=pos(t-130);
        float roll=mix(.91f*sn(t*.27f),.36f,rest)+.14f*sn(.7f*flutter)*expf(-.31f*flutter);
        Frame f=pose(feather,mix(.52f*sn(t*.17f),turn-.29f,rest),.2f,roll);
        plume(f,8.2f,41,justwhite(),41);
        for(int k=0;k<24;k++)for(float d:{-1.f,1.f}){
            float u=(k+3)/28.f;
            V base=f(41*u,0,1.71f*sn(pi*u));
            V tip=f(41*u+4,8.72f*sn(pi*u)*d,1.71f*sn(pi*u)-1);
            s.stick(base,tip,.36f,justwhite(),PLUME,4);
        }
        s.tube(13,5,PLUME,dark,[&](float u){return f(41*u,0,1.72f*sn(pi*u));},[&](float u){return .68f-.52f*u;});
    }
    V justwhite(){return rgb(0xe4ddd0);}
    void chips(){
        if(s.control)return;
        for(int i=0;i<72;i++){
            float born=57+22*noise(i,18),life=t-born;
            if(life<=0||life>42)continue;
            float x=randpm(i,29)*69,y=93-4.21f*(born-57)+20*randpm(i,14);
            V p=a.skull(a.front(x,y,9))+V((x*.048f+randpm(i,4)*3)*life,(1.41f+3*randpm(i,5))*life-.26f*sq(life),(2+4.16f*noise(i,6))*life);
            float size=(.55f+2.1f*noise(i,7))*S(42,29,life);
            Frame f=pose(p,i+life*.23f,.31f*life,.49f*life+i);
            s.egg(p,V(.93f,.89f,1.73f)*size,stone,STONE,4,3,f);
        }
    }
    V shade(Surface p,int x,int y){
        auto m=p.mat;
        if(m==WALL)return p.c;
        if(m==GLINT)return p.c*1.21f;
        bool distant=m==ARCH,bird=m==PLUME,rock=!bird&&!distant;
        V n=p.n,v=p.view;
        V l=unit(sun-p.p);
        V c=p.c;
        float crack=0,heat=0;
        V q;
        if(rock&&!s.control){
            q=a.skull.inverse(p.p);
            float u=q.x+.42f*q.z+.21f*q.y,w=q.y-.22f*q.z;
            float a=hashnoise(u*.058f,w*.058f,45),b=hashnoise(u*.4f,w*.47f,33);
            float h=hashnoise(u*1.1f,w*1.26f,13);
            float pore=hashnoise(q.z*.6f+u*.71f,w*.84f,14);
            float lichen=S(.57f,.81f,.62f*a+.19f*b+.19f*h);
            n=unit(n+V(a-.5f+h*.42f-.21f,b-.51f,pore-.5f)*.32f);
            c=mix(c,rgb(0x81804d),lichen*.68f);
            c=c*(.7f+.37f*a+.17f*b+.11f*h-.33f*S(.7f,.91f,pore));
            V signal=cracks.at(q);
            crack=signal.y;
            float avoid=1-.94f*g(abs(q.x),33,17)*g(q.y,6,9);
            heat=signal.x*avoid;crack*=avoid;
            n=unit(n+X*signal.z*.77f);
        }
        float d=-s.cam.f.inverse(p.p).z;
        float ao=distant?.89f:edges(s,x,y,d,8.5f);
        float shadow=distant?1:softShadow(s,p.p,1.54f,.07f,1.36f);
        float co=pos(.85f*dot(l,n)+.15f);
        float sky=pos(.61f*n.y+.39f);
        float edge=pos(dot(n,unit(V(.55f,.69f,-.77f))));
        float fres=sq(1-pos(dot(n,v)));
        V sunlit=V(1.03f,.87f,.66f)*shadow*co;
        V ambient=V(.136f,.204f,.28f)+V(.38f,.5f,.52f)*sky;
        V out=c*(sunlit+ambient);
        out+=V(121,164,178)*sharp(edge,3.2f)*(1+.63f*fres);
        out+=V(84,72,64)*sharp(dot(n,unit(l+v)),29.f)*shadow*(bird?.22f:.12f);
        out*=ao;
        if(rock&&!s.control){
            out*=1-.87f*crack;
            out+=V(328,99,4)*heat+V(113,132,39)*sq(heat);
            float orbital=fire*(g(abs(q.x),33,22)*g(q.y,8,14)*S(32,58,q.z));
            out+=V(122,37,1)*orbital;
            if(m==EYE){
                float r=sqrt(sq(p.u)+sq(p.v));
                V eye=mix(V(289,152,13),V(429,312,113),S(1,.57f,r));
                eye*=.01f+.99f*S(.44f,.69f,r);
                out=mix(out,eye,.98f*fire);
            }
        }
        if(bird)out+=p.c*.31f;
        if(distant)out=mix(out,V(159,190,186),.04f+.48f*S(1050,1920,d));
        return out;
    }
    void print(){
        float track=S(0,94,t),sweep=S(74,142,t),pull=S(42,89,t);
        V eye(-217+313*track+43*sweep,161-223*track,742+104*pull-88*sweep);
        V focus(-61+56*S(0,28,t)+33*snap,73-30*S(0,28,t)-21*pull-23*sweep,11);
        s.cam=View(s.W,s.H,eye,focus,1.34f);
        s.shadows(1040,sun,{-3,28,0},1.47f);
        grounds();guardian();torso();pigeon();drifting();chips();
        s.develop([&](auto q,int x,int y){return shade(q,x,y);});
        auto depth=s.blur(s.color,int(.0072f*s.w),2);
        vector<V> embers(s.color.size());
        for(int i=0;i<s.w*s.h;i++){
            V c=s.color[i];
            embers[i]=c*S(213,321,c.x)*S(12,107,c.x-c.z);
        }
        auto halo=s.blur(embers,int(.006f*s.w),2);
        auto air=s.blur(embers,int(.023f*s.w),3);
        for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
            int i=y*s.w+x;float d=1/max(1e-7f,s.z[i]);
            V c=mix(s.color[i],depth[i],.96f*S(878,1068,d));
            if(!s.control)c+=halo[i]*.48f+air[i]*.57f;
            c+=V(44,26,4)*g(x/float(s.w),.16f,.27f)*g(y/float(s.h),.07f,.35f);
            c*=1-.82f*sq(x/float(s.w)-.5f)-.84f*sq(y/float(s.h)-.45f);
            s.color[i]=curve(c)+white*(2.61f*randpm(x,y));
        }
    }
};
inline void run(Stage& s){Scene(s).print();}
}
