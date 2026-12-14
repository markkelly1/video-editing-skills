#pragma once
#include "player.hpp"
namespace echo{
// A railway carriage runs along +Z. Its pane is 8 mm thick, centred on X=0.
// Both hands share a pane-space registration mark. No billboard characters.
const V cool=rgb(0x4ddcd6),warm=rgb(0xff7144),milk=rgb(0xffeac0),rail=rgb(0x447aa5),night=rgb(0x13243c);
struct Scene{
    Stage& s;
    float t,close,runway,contact,mirror,turn;
    V mark=V(0,-37,13),heads[2];
    Scene(Stage& st):s(st),t(st.t){
        close=S(8,41,t);runway=.497f*sq(pos(t-98));
        contact=window(69,73,102,115,t);
        mirror=S(105,134,t);turn=S(115,141,t);runway+=622*sq(S(121,143,t));
        heads[0]={-208+15*S(29,69,t)-13*mirror,6-7*S(20,50,t)+7*S(54,81,t)-13*S(121,143,t),-19+33*mirror};
        heads[1]={206+8*S(21,67,t)+12*S(93,136,t),18-17*S(47,73,t)+5*S(76,90,t),-29+runway};
    }
    void room(){
        // Enclosed station, a parallel passage behind the train and waiting room shutters.
        s.grid(1,1,WALL,night,3000,1600,[&](float u,float v){return V(3000*u-1500,1600*v-800,-1290);});
        for(int i=0;i<8;i++){
            float x=293*i-1034;
            V p(x,0,-794.f+62*i);
            s.stick(p+Y*492,p-Y*510,21,rail,ARCH);
            s.stick(p+V(41,189),p+V(227,189),8,milk,LAMP);
            s.stick(p+V(41,-143),p+V(227,-143),5,rail,LAMP);
            for(int k=0;k<9;k++){
                V q=p+V(37+31*k,-129,-110);s.stick(q,q+Y*290,11,rail*.42f,ARCH,6);
            }
        }
        for(int i=0;i<3;i++){
            V p(-325+271*i,116,-452.f+98*i);
            s.stick(p,p+Y*350,3,rail,ARCH);
            s.egg(p,{21,13,21},milk,LAMP,16,8);
            s.egg(p+Y*9,{44,13,44},rail,ARCH,16,8);
        }
        for(float d:{-1.f,1.f}){
            s.stick({380,-350,122*d+runway},{380,460,122*d+runway},10,warm*.72f,ARCH);
            s.stick({-690,-391,332*d},{-690,490,332*d},17,cool*.64f,ARCH);
        }
    }
    float leading()const{return mix(-623.f,718.f,close)+runway;}
    void train(){
        float z=leading();
        V edge=rgb(0x529eac);
        for(float d:{-1.f,1.f}){
            float y=d>0?173:-164;
            s.grid(2,19,ARCH,rail,540,1760,[&](float u,float v){return V(-6,y+d*571*u,z-1510*v);});
            s.stick({-8,y,z},{-8,y,z-1510},7,edge,STEEL);
            s.stick({-7,y+d*22,z},{-7,y+d*22,z-1510},3,warm,LAMP);
            s.stick({9,y,z},{9,y,z-1510},5,rail,STEEL);
        }
        for(float dz:{0.f,-1210.f,-1510.f}){
            V p(0,0,z+dz);
            s.stick(p-Y*455,p+Y*413,17,rail,ARCH,10);
            s.stick(p+V(-14,-261,-12),p+V(-14,278,-12),2,milk,LAMP,5);
            s.stick(p+V(-11,-257,11),p+V(-11,282,11),6,night,STEEL);
            for(int j=-10;j<=10;j++){
                s.egg(p+V(-17,22*j,0),{2,2.1f,2},j<5?rail:mix(warm,milk,1-close),GEM,7,4);
            }
        }
    }
    void hair(const Player& a,float d){
        Frame f=a.skull;Local h(s,f);V tint=d<0?cool:warm;
        if(d<0){
            s.egg({1,33,-31},{87,89,79},cool*.52f,HAIR,38,16);
            s.egg({-5,-15,-74},{87,86,51},cool*.42f,HAIR,31,18);
            // Rope twists laid in rows. The ends continue past the shoulder on the turn.
            for(int i=0;i<43;i++){
                float a=i*tau/43;
                V start(-19+18*sn(a),110,-15+14*cs(a));
                V mid(86*sn(a),98+9*sn(5*a),cs(a)*96-16);
                float z=cs(a);
                V end(84*sn(a),mix(-99.f,48.f,S(-.02f,.69f,z)),z*86-12);
                float u=8*randpm(i,62),shrink=S(.3f,.74f,z);
                V pass=end+V(9*sn(a),61,15*cs(a));
                V color=tint*(.34f+.44f*noise(i,64));
                s.tube(29,9,HAIR,color,[&](float v){return cubic(start,mid,pass,end,v)+V(sn(33*v+a)*1.3f,u*v,cs(33*v+a)*1.4f);},[&](float v){return (6+5*sn(v*pi))*(1-float(shrink*.54)*sq(v));});
                if(z<.37f){
                    V tip=end+V(-24*sn(a)-14*mirror,-99+u*3,-23+7*sn(.09f*t+i));
                    s.tube(19,8,HAIR,color,[&](float v){return mix(end,tip,v)+V(sn(13*v+a)*6,0,cs(13*v+a)*4)*sn(pi*v);},[&](float v){return 8.1f*(1-v*v);});
                    if(i%3==0)s.egg(mix(end,tip,.62f),{6,9,6},milk,GEM,10,6);
                }
            }
            // A hoop moves under gravity independently of her hair.
            V ring=a.skull.inverse(a.skull(-82,-33,3)-Y*18);
            s.tube(31,6,METAL,milk,[&](float u){return ring+V(-6*cs(tau*u),20*sn(tau*u),13*cs(tau*u)+8);},1.8f);
        }else{
            s.egg({0,55,-19},{82,63,84},warm*.44f,HAIR,39,21);
            for(int i=0;i<20;i++){
                float a=i/19.f;V p(-67+134*a,61-16*sq(2*a-1),48+21*sn(pi*a));
                V e(77*sn((a-.5f)*pi),61+13*sn(pi*a),-68);
                s.tube(27,8,HAIR,warm*(.39f+.32f*noise(i,97)),[&](float v){
                    return cubic(p,p+V(-31,62,9),e+V(37,72,8),e,v);
                },[&](float v){return 8+5*sn(v*pi);});
            }
            for(float d:{-1.f,1.f}){
                s.egg({d*71,35,-13},{12,38,43},warm*.41f,HAIR,13,12);
                for(int j=0;j<12;j++){
                    V p(62*d,-27+j*6,24-j*3);
                    s.tube(9,5,HAIR,warm*.47f,[&](float v){return p+V(7*d,24*v,-7*v);},4);
                }
            }
            for(int i=0;i<74;i++){
                float x=randpm(i,452)*42,y=-66-noise(i,971)*11;
                V p=a.front(x,y,.82f);
                s.stick(p,p+V(-x*.054f,-3,1.2f),.93f,warm*.44f,HAIR,5);
            }
        }
    }
    void coat(const Player& a,float d){
        V c=d<0?cool:warm;
        Frame f=pose(a.root,-d*1.28f);Local h(s,f);
        s.grid(58,26,CLOTH,[&](float u,float v){
            float a=tau*u,b=sqrt(v);
            float rx=44+132*b,rz=35+62*b;
            V p(rx*sn(a),4-176*v-7*sq(cs(a)),rz*cs(a));
            return Point(p,c*(.42f+.078f*sn(a*17+3*v)),811*u,v*195);
        },true);
        if(d>0){
            s.grid(64,19,CLOTH,[&](float u,float v){
                float a=tau*u,r=47+v*21+6*sn(v*2*pi);
                return Point({r*sn(a),33-57*v,r*cs(a)},mix(warm*.47f,milk,.16f+.23f*(int(u*64)%2)),u*377,v*59);
            },true);
        }else{
            for(int k=0;k<3;k++)s.tube(58,9,CLOTH,c*(.71f+k*.11f),[&](float u){
                float a=tau*u;return V(65*sn(a),8-10*k+4*sn(2*a+k),cs(a)*56);
            },14);
        }
    }
    void person(float d){
        bool inner=d>0;int n=inner;
        float view=inner?(.18f+.82f*S(0,19,t)-.25f*S(112,143,t)):1-S(104,134,t);
        float down=inner?window(45,59,67,81,t):window(53,70,87,99,t);
        float smile=inner?.6f*window(4,23,45,61,t)+.37f*S(74,96,t):.53f*window(0,19,28,47,t)+.48f*window(79,97,102,124,t)+.82f*S(133,143,t);
        float yaw=inner?-1.41f*view+.035f:.40f+.69f*view+.29f*turn;
        Player a{s};
        a.skull=pose(heads[n],yaw,.024f+down*.18f+.083f*S(114,138,t),d*(.028f+.055f*smile));
        a.root=heads[n]+V(32*d,-129,-25);
        a.gaze=mix(heads[1-n],mark,.52f*down);
        if(!inner)a.gaze=mix(a.gaze,V(-63,-3,135),S(119,129,t));
        a.open=.96f-.23f*smile+.07f*close;
        a.blink=inner?max(window(9,11,12,15,t),window(60,63,64,68,t)):max(window(29,32,33,37,t),window(91,94,96,99,t));
        a.blink=max(a.blink,window(121,125,128,133,t));
        a.smile=smile-.10f*mirror;a.frown=-.30f-.14f*smile-.58f*close;a.arch=.13f+.20f*close-.31f*down;a.aside=.09f*d;
        a.pout=.06f*down;a.laugh=.09f*smile;a.age=inner?.57f:.11f;a.wide=inner?.47f:-.31f;a.bridge=inner?1.03f:.91f;
        a.leanness=inner?.64f:.23f;a.makeup=inner?.01f:.59f;
        V c=inner?warm:cool;
        a.skin=mix(c,milk,.22f);a.flush=c*.71f;a.brow=c*.13f;a.iris=c*.67f;a.rouge=c*.63f;
        a.neck();{Local h(s,a.skull);a.head();}hair(a,d);coat(a,d);
    }
    // The wrist, knuckle fan and opposing thumb are a new construction for an
    // open palm. Finger bases and the thenar volume follow the anatomical
    // organisation of Night Shift 20 /parish/hands/{palm,fingers}.hpp.
    void hands(float d){
        bool inner=d>0;
        float raise=inner?S(35,64,t):S(46,73,t)-.086f*window(110,124,126,142,t);
        float press=inner?S(54,65,t):window(62,73,105,118,t);
        float follow=window(62,74,98,119,t);
        float drag=window(98,112,114,129,t);
        // Register the heels in depth. A slight finger offset keeps a warm rim
        // visible outside the cooler hand as both palms settle against the pane.
        float shift=inner?runway-follow:61*S(100,123,t)-5*turn+follow;
        float drop=inner?6:0;
        float trace=11*drag-7*window(61,68,71,85,t);
        float fall=inner?0:S(103,127,t);
        float back=15*press+6*follow;
        V wrist(d*(24+back+(1-raise)*103+fall*47),-106-269*(1-raise)-(inner?0:5*turn)+drop-trace,60+shift-57*follow);
        V toward(-d,0,0),out(d,0,0);
        Frame f=pose(wrist,inner?0:-1.42f*turn,.10f*(1-raise)+.08f*turn+.118f*follow+.19f*drag,d*(.44f*(1-raise)+.05f*fall));
        float growth=inner?1.027f:.984f;
        V c=inner?warm:cool;
        // The elbow lies off the bottom of the composition. Resolve its hinge
        // from the shoulder and the heel to keep the forearm angle live.
        V shoulder=heads[inner]+V(30*d,-175,125);
        V v=unit(wrist-shoulder);float dist=len(wrist-shoulder);
        V pole=V(d*.43f,-1,-.54f);V axis=unit(pole-v*dot(v,pole));
        float projected=(sq(264)+sq(dist)-sq(237))/(2*dist);
        V elbow=shoulder+v*projected+axis*sqrt(pos(sq(264)-sq(projected)));
        size_t startSleeve=s.verts.size();
        s.tube(35,22,CLOTH,c*.55f,[&](float u){
            V neck=shoulder+V(2*d,5,-87),drape=shoulder+V(3*d,4,43);
            if(u<.44f)return cubic(neck,shoulder,drape,mix(shoulder,elbow,.28f),u/.44f);
            return mix(shoulder,elbow,mix(.28f,1.f,(u-.44f)/.56f));
        },[&](float u){return 56+11*sn(u*pi)-8*u+1.3f*sn(u*28);},Y);
        s.tube(21,15,CLOTH,c*.75f,[&](float u){return mix(elbow,wrist,u);},[&](float u){return 43-14*u+3*sn(13*u);});
        s.egg(wrist,{21,25,26},c,FACE,17,9);
        s.tube(8,13,CLOTH,mix(c,milk,.12f),[&](float u){return mix(elbow,wrist,.86f+.13f*u);},[&](float u){return 31+2*cs(u*tau*3);});
        Local l(s,f);
        size_t startHand=s.verts.size();
        auto limit=[&](V p){
            // A fingertip can yield at the pane, but cannot pass through it.
            p.x-=d*(back+4*follow)*S(0,61,p.y);
            float dist=24+back+p.x*d;float wall=4.03f+1.2f*(1-press);
            if(dist<wall)p.x=d*(wall-24-back);return p;
        };
        s.grid(36,27,IRIS,[&](float u,float v){
            float a=tau*u;
            float y=v*86-6,width=23+17*S(0,.72f,v)-6*S(.88f,1,v);
            float h=(17.2f+2*sn(v*pi)-6*S(.35f,1,v));
            V p=out*(cs(a)*h-1.3f*sn(v*pi))+V(0,y-4*sq(sn(a))*v,sn(a)*width);
            if(v>.9f)p.x*=1-.73f*S(.9f,1,v);
            return Point(limit(p),mix(c,milk,.11f),213*u,90*v);
        },true);
        // Three fixed links in each digit. The index reaches first, the little
        // finger hesitates and peels off first when the carriage takes his hand.
        for(int i=0;i<4;i++){
            static constexpr float bones[4][3]={{36,24,18},{39,27,19},{36,25,17},{29,20,14}};
            static constexpr float dz[]={-30.5f,-10.6f,10.4f,29.5f};
            static constexpr float fan[]={-.36f,-.086f,.141f,.452f};
            static constexpr float arrivals[]={0,3,6,11},starts[]={68,72,65,58};
            float first=(inner?52:62)+arrivals[i],leave=(inner?113:109)-i*1.65f;
            float lay=window(first-3,first+7,leave,leave+8,t);
            float bend=(1-lay)*(.49f+.086f*i)*(1-.67f*turn);
            float splay=(.51f+.65f*lay+.33f*turn+.18f*drag);
            if(inner)splay*=.97f;
            float lift=.11f*window(61,69,71,83,t)*(i==0?1:i==3?-1:0);
            float spread=fan[i]*splay+lift+.014f*sn(t*.29f+i)*drag;
            float angles[]={-.082f+.63f*bend,-.104f+.079f*bend,-.21f-.92f*bend};
            V joint[4];joint[0]=out*(-2.3f+(i-1.5f)*.36f)+V(0,starts[i],dz[i]);
            for(int k=0;k<3;k++){
                float a=angles[k];
                V axis=out*sn(a)+V(0,cs(spread)*cs(a),sn(spread)*cs(a));
                joint[k+1]=joint[k]+axis*(bones[i][k]*growth);
            }
            auto finger=[&](float q,float a){
                int j=min(2,int(q*3));float u=q*3-j;
                V p=mix(joint[j],joint[j+1],u);
                float radius=(9.2f-.36f*i)*(1-.29f*q+.095f*g(q,.33f,.081f)+.11f*g(q,.67f,.088f)+.075f*g(q,.87f,.11f));
                radius*=sqrt(pos(1-sq(lin(.885f,1,q))));
                float theta=mix(angles[0],angles[1],S(.255f,.391f,q));
                theta=mix(theta,angles[2],S(.58f,.76f,q));
                V axis=out*sn(theta)+V(0,cs(spread)*cs(theta),sn(spread)*cs(theta));
                V side={0,-sn(spread),cs(spread)};
                V across=unit(cross(axis,side))*d;
                p+=(across*cs(a)+side*sn(a))*radius;
                return limit(p);
            };
            s.grid(16,36,IRIS,[&](float u,float v){
                V color=mix(c,milk,.21f*S(.51f,1,v));
                color*=1-.32f*g(v,.35f,.025f)-.27f*g(v,.68f,.023f)-.21f*g(v,.19f,.123f);
                return Point(finger(v,tau*u),color,u*56,v*78);
            },true);
            s.grid(8,8,IRIS,mix(c,milk,.53f),14,14,[&](float u,float v){
                float a=(u-.5f)*1.65f;
                return finger(.752f+.155f*v,a)+out*.6f;
            });
        }
        s.egg({d*(-1.3f-.69f*back),31,-23},{14,31,19},c,IRIS,17,11);
        s.grid(20,14,IRIS,[&](float u,float v){
            float a=tau*u;
            V p=V(d*(-2-6*v+cs(a)*8.7f),34+36*v,-28-20*v+sn(a)*(21-9*v));
            return Point(limit(p),c,63*u,44*v);
        },true);
        s.grid(15,30,IRIS,[&](float u,float v){
            float a=tau*u,r=13*(1-.34f*v)*sqrt(pos(1-sq(lin(.85f,1,v))));
            V p=V(d*(-1-13*v),22+68*v,-25-40*v+2*sn(pi*v))+out*(cs(a)*r)+unit(V(0,38,66))*sn(a)*r;
            return Point(limit(p),c,68*u,v*73);
        },true);
        if(getenv("STUDY_CONTACT")){
            float gap=1000;int n=0;
            for(size_t i=startSleeve;i<startHand;i++){
                float r=s.verts[i].p.x*d-4;if(s.verts[i].p.y>-410)gap=min(gap,r);
            }
            fprintf(stderr,"elbow %.1f %.1f %.1f, sleeve clearance %.2f mm. ",elbow.x,elbow.y,elbow.z,gap);
            gap=1000;
            for(size_t i=startHand;i<s.verts.size();i++){
                float r=s.verts[i].p.x*d-4;gap=min(gap,r);if(r<.1f)n++;
            }
            fprintf(stderr,"frame %.0f side %+.0f, min pad to glass %.3f mm, vertices within .1 mm %i\n",t,d,gap,n);
        }
    }
    V excite(const Surface& p){
        V N=p.n,P=p.p;
        Material m=p.mat;
        bool behind=P.x>0,house=m==ARCH||m==WALL||m==STEEL||m==LAMP;
        V c=p.c;
        float ndv=sat(dot(N,p.view)),rim=sq(1-ndv);
        float light=pos(dot(N,unit(V(P.x>0?-.35f:.45f,.88f,.49f))));
        float dist=len(P-mark);
        float ring=(t-72)*10.9f-dist;
        float wave=bell(ring/41)+.5f*bell((ring-109)/31)+.25f*bell((ring-191)/29);
        float trail=window(-34,45,258,410,ring);
        float local=bell(dist/122.f)*contact;
        if(s.control)return c*(.35f+light*.69f+rim*.43f);
        // Constant-height contours wrap each volume. A pulse originating at the
        // palm bends their spacing before it reaches the opposite cheek.
        float row=(P.y+.21f*P.x+.36f*P.z+5.1f*sn(.036f*P.z+.019f*P.x)+3*wave*sn(.06f*ring))*.209f;
        float phase=abs(frac(row)-.5f);
        float pitch=(P.z*.42f-P.x*.34f)+sn(row*.83f);
        float grain=.5f+.5f*cs(tau*pitch);
        float line=bell(phase/.149f)*(.36f+grain*.72f);
        float back=pos(dot(N,unit(V(-.22f,-.6f,.51f))));
        float base=.144f+.29f*light+.18f*back+.52f*rim;
        float emission=(.52f+.73f*light+.89f*rim)*line;
        V hue=behind?warm:cool;
        if(m==EYE||m==GLINT||m==LASH||m==LIPS){
            emission*=.26f;base+=m==EYE||m==GLINT?.52f:.13f;
        }
        if(m==GLINT)return milk*1.51f;
        if(m==GEM||m==METAL)base+=.43f;
        if(house){base*=.48f;emission*=.39f;}
        V value=c*(base+emission);
        if(m==IRIS)value*=.82f+.30f*light+.13f*rim;
        if(!house){
            value+=hue*(.27f*rim+.14f*line);
            float q=wave*.31f+trail*.091f+local*.18f;
            value+=mix(hue,milk,.39f)*(q*(.28f+.9f*line+rim));
            value=mix(value,mix(value,behind?cool:warm,.24f),sat((wave+trail)*.71f));
            // Let the pane carry the white pulse. Both hands keep their own
            // colour at the leading edge until the fingers have parted.
            if(m==IRIS){
                float split=contact*S(-98,-23,P.y);
                value=mix(value,value*(behind?V(1.34f,.78f,.61f):V(.48f,1.04f,1.12f)),split);
            }
            if(!behind&&m==IRIS){
                float imprint=S(104,119,t)*S(-101,-39,P.y);
                value=mix(value,warm*(base+emission*.93f)+V(186,39,3)*(.49f+line),imprint);
                value+=V(170,73,9)*(imprint*rim);
            }
        }
        if(m==LAMP)value=c*(.72f+.31f*line+.3f*wave);
        float backwall=S(-220,-780,P.z);
        value=mix(value,V(7,10,24),backwall*.47f);
        if(behind){
            V eye=s.cam.f.p;
            V hit=mix(eye,P,-eye.x/(P.x-eye.x));
            float z=hit.z-leading();
            if(z<0&&z>-1510&&hit.y>-165&&hit.y<174){
                float d=len(hit-mark);
                float wave=bell((d-(t-72)*10.87f)/11)+.35f*bell((d-(t-77)*10.87f)/12);
                float mist=.47f*bell((z+.49f*hit.y+296)/31)+.37f*bell((z+.49f*hit.y+333)/6);
                float frost=noise(int(hit.z-runway),int(hit.y));
                value=value*V(.86f,.88f,.93f)+V(3,13,24)+cool*(mist*.31f+wave*.29f+frost*.046f);
            }
        }
        return value;
    }
    void print(){
        float h=S(1,88,t);float side=window(34,77,104,133,t);
        V eye(-102-305*h+177*mirror-73*side,21-43*h+8*side,1011-65*h+29*side);
        V center(1-112*mirror,-17-8*h,8+14*mirror);
        s.cam=View(s.W,s.H,eye,center,1.40f+.042f*h+.15f*mirror+.075f*side);
        room();if(!getenv("STUDY_CONTACT"))train();person(-1);person(1);hands(-1);hands(1);
        if(getenv("STUDY_CONTACT"))s.cam=View(s.W,s.H,{0,-31,873},{0,-31,68},1.98f);
        s.develop([&](const Surface& q,int,int){return excite(q);});
        auto tight=s.blur(s.color,int(s.w*.0023f),1);
        auto fog=s.blur(s.color,int(s.w*.016f),2);
        for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
            int i=y*s.w+x;V c=s.color[i];
            if(!s.control){
                float depth=1/max(1.e-8f,s.z[i]);
                c=mix(c,tight[i],.83f*S(1240,1580,depth));
                c+=tight[i]*.21f+fog[i]*.35f+V(2,2,7);
                float v=1-.18f*(sq((x-.5f*s.w)/(.54f*s.w))+sq((y-.5f*s.h)/(.71f*s.h)));
                auto curve=[&](float a){return 257*(1-expf(-a*v/235));};
                c=V(curve(c.x),curve(c.y),curve(c.z));
            }
            s.color[i]=c;
        }
    }
};
inline void run(Stage& s){Scene(s).print();}
}
