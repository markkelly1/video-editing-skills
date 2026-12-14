#pragma once
#include "player.hpp"
namespace latticino{
constexpr V cherry=rgb(0xc4104d),cerise=rgb(0xf73757),lemon=rgb(0xffbd2c),marine=rgb(0x096376),pool=rgb(0x26bcac),cream=rgb(0xffefbd),umber=rgb(0x591831),brown=rgb(0x6e372e),fog=rgb(0xdfefdc),deep=rgb(0x17344b),copper=rgb(0xdd4a28),onyx=rgb(0x2f1324);
struct Scene{
    Stage& s;
    float t,gust,travel,down,catchHat,lift,peek,lean,squash;
    Frame girl,dog,cap;
    vector<V> under,caustic;
    vector<float> opaqueDepth;
    V sun=V(-542,1041,672),look;
    Scene(Stage& stage):s(stage),t(stage.t){
        gust=window(13,31,52,89,t);
        travel=S(28,99,t);down=S(55,99,t);catchHat=S(96,100,t);
        lift=window(23,50,53,99,t);peek=S(108,125,t);lean=S(77,127,t);
        float recoil=window(19,32,39,65,t);
        V gh(-221+90*lean-11*recoil,78-137*lean+9*recoil,-11+38*lean);
        float gy=cue(t,{{0,-.10f},{17,.02f},{25,.20f},{38,.29f},{55,.71f},{74,1.12f},{102,1.00f},{120,.90f},{143,.82f}});
        float gp=cue(t,{{0,.12f},{15,-.01f},{24,.15f},{35,-.10f},{47,-.51f},{65,-.39f},{84,-.07f},{100,.43f},{109,.29f},{127,.08f},{143,.185f}});
        float gr=cue(t,{{0,-.06f},{18,.06f},{30,-.13f},{52,-.24f},{70,-.14f},{109,-.35f},{123,-.19f},{143,-.12f}});
        girl=pose(gh,gy,gp,gr);
        // The right ear takes the first load, followed by a smaller deflection
        // when the brim drops back from its short bounce.
        squash=window(93,97.7f,99,104,t)+.24f*window(104,109,111,118,t);
        float dip=window(95,100,105,116,t);
        float shake=sn(pos(t-99)*.52f)*window(98,104,108,125,t);
        V dh(198+4*sn(t*.1f),-86-18*dip+7*peek,52);
        float dy=cue(t,{{0,-.23f},{40,-.41f},{70,-.71f},{90,-.18f},{105,-.11f},{119,-.38f},{132,-.72f},{143,-.59f}});
        float dp=cue(t,{{0,-.08f},{58,-.13f},{78,-.56f},{93,-.34f},{101,.28f},{110,.20f},{120,-.32f},{136,-.19f},{143,-.24f}});
        dog=pose(dh,dy+.15f*shake,dp,.12f*shake-.19f*peek);
        Frame a=girl.child(pose({0,72,-7},.02f,.005f,-.04f+.075f*gust));
        Frame b=dog.child(pose({0,34+3*peek,-3},-.06f,.067f-.063f*peek,.019f));
        V p=mix(a.p,b.p,travel);
        p.y=mix(a.p.y,b.p.y,down)+32*g(t,46,8)+138*pos(1-sq((t-62.5f)/36.5f))+11*window(99,102,104,110,t);
        p.z+=71*lift;
        V z=unit(mix(a.z,b.z,travel)),x=unit(mix(a.x,b.x,travel));V y=unit(cross(z,x));x=cross(y,z);
        cap=Frame(p,x,y,z).child(pose({},tau*travel,-.33f*lift+.44f*g(t,73,10),.35f*lift-.47f*g(t,79,12)));
        look=mix(mix(V(-270,-80,640),cap.p,S(17,31,t)),dog.p,S(85,100,t));
    }
    // Arc distance and winding angle are carried through the vertex grid.
    // An opaque helix inside each clear cane can then turn with the glass.
    template<class FN,class Rad> void cane(int n,int m,V col,FN fn,Rad radius,V start=Z){
        if(s.control)return;
        vector<V> p(n+1),a(n+1),b(n+1);vector<float> u(n+1),r(n+1);
        for(int i=0;i<=n;i++){
            float v=float(i)/n;p[i]=fn(v);
            if constexpr(std::is_arithmetic_v<Rad>)r[i]=radius;else r[i]=radius(v);
            if(i)u[i]=u[i-1]+len(p[i]-p[i-1]);
        }
        for(int i=0;i<=n;i++){
            V f=unit(p[min(n,i+1)]-p[max(0,i-1)]);
            if(abs(dot(f,start))>.98f)start=abs(f.y)>.75f?X:Y;
            a[i]=unit(cross(start,f));b[i]=cross(f,a[i]);start=b[i];
        }
        s.grid(m,n,SILK,[&](float v,float t){
            int i=int(t*n+.51f);
            return Point(p[i]+(a[i]*sn(tau*v)+b[i]*cs(tau*v))*r[i],col,u[i],v);
        },true);
    }
    void curl(V origin,V front,float size,float rotation,V shade,float spin=1.f,float loops=1.5f){
        V n=unit(front),x=unit(cross(abs(n.y)>.91f?Z:Y,n)),y=cross(n,x);
        cane(31,8,shade,[&](float u){
            float a=rotation+tau*loops*spin*u;
            return origin+(x*sn(a)+y*cs(a))*(size*(1-.84f*u))+n*(size*.42f*sn(u*2.62f));
        },[&](float u){return size*(.209f-.046f*u)*(.79f+.21f*sn(pi*u));},n);
    }
    void bloom(V p,V normal,float size,V col,int count){
        V n=unit(normal),x=unit(cross(abs(n.y)>.91f?Z:Y,n)),y=cross(n,x);
        for(int i=0;i<count;i++){
            float a=tau*i/count;V v=x*cs(a)+y*sn(a),w=cross(n,v);
            cane(21,7,col,[&](float u){
                return p+(v*(.52f-.47f*cs(tau*u))+w*(.16f*sn(tau*u))+n*(.16f*sn(pi*u)))*size;
            },.083f*size,n);
        }
        if(!s.control)s.egg(p+n*(size*.19f),{size*.25f,size*.25f,size*.23f},lemon,GEM,18,10);
    }
    void woman(){
        float squeeze=window(14,19,26,34,t),shock=window(27,36,69,91,t);
        Player a{s};a.skull=girl;a.skin=rgb(0xf3af73);a.flush=rgb(0xe4543f);a.iris=rgb(0x145464);a.brow=umber;
        a.root=girl.p+V(-17-41*lean,-126+8*lean,-27);
        a.gaze=look;
        a.blink=max({squeeze,window(56,58,59,62,t),window(97,99,100,104,t),window(130,132,133,137,t)});
        a.open=.94f+.27f*shock-.055f*peek;a.age=.08f;a.wide=-.12f;a.bridge=.81f;
        a.smile=cue(t,{{0,.67f},{12,.59f},{21,.04f},{38,0},{87,.02f},{101,-.02f},{110,.18f},{128,.91f},{143,.96f}});
        a.frown=.37f*squeeze-.31f*peek;
        a.arch=.14f+.64f*shock+.37f*window(92,105,111,124,t);a.aside=.35f*peek-.19f*gust;
        a.laugh=cue(t,{{0,.17f},{24,0},{33,.37f},{41,.75f},{74,.79f},{98,.25f},{109,.03f},{123,.52f},{131,.95f},{143,.51f}});
        a.pout=.54f*shock+.33f*squeeze;
        a.neck(.94f);
        {
            Local body(s,pose(a.root,.21f+.45f*lean,0,-.46f*lean));
            s.grid(76,36,CLOTH,[&](float u,float v){
                float a=tau*u,wide=34+121*S(0,.32f,v)-47*S(.46f,.87f,v)+13*v;
                V p(sn(a)*wide,5-273*v-24*cs(a)*S(.55f,0,v),cs(a)*(31+63*S(0,.5f,v)));
                return Point(p,mix(marine,pool,.35f+.31f*sn(12*a+1.8f*sn(6*v))),u*630,v*295);
            },true);
            for(int i=0;i<30;i++){
                float a=tau*i/30;V o(44*sn(a),-16-9*cs(a),40*cs(a));
                V d(100*sn(a),-68,65*cs(a));
                cane(27,7,i%3?pool:cream,[&](float u){
                    return o+d*(.5f-.5f*cs(u*tau))+V(14*cs(a),0,-14*sn(a))*sn(tau*u)+Y*sn(pi*u)*14;
                },4.2f);
                if(!s.control)s.egg(o,{5,6,5},lemon,GEM,10,6);
            }
            for(float d:{-1.f,1.f}){
                auto shoulder=[&](float u,float a){
                    V p(d*(136+45*sn(2.2f*u)),-41-355*u,-19+38*u);
                    float r=(46+11*sn(u*pi)+11*g(u,.23f,.12f))*sqrt(pos(1-sq(lin(.125f,0,u))));
                    return p+V(sn(a),0,cs(a))*r;
                };
                s.grid(34,41,CLOTH,mix(marine,pool,.42f),390,360,[&](float u,float v){return shoulder(v,u*tau);},true);
                for(int i=0;i<17;i++){
                    float a=tau*i/17;
                    cane(30,6,i%3?pool:marine,[&](float u){return shoulder(u,a+u*.88f);},4.7f);
                }
            }
            for(int i=-10;i<=10;i++){
                float a=i*.155f;
                cane(24,7,i%2?marine:pool,[&](float v){
                    float u=.20f+.77f*v;
                    return V(sn(a)*(34+121*S(0,.32f,u)-47*S(.46f,.87f,u)+13*u),5-273*u-24*cs(a)*S(.55f,0,u),cs(a)*(31+63*S(0,.5f,u)));
                },4.4f);
            }
            bloom({-77,-61,70},{-.48f,.26f,1},37,cerise,9);
        }
        {
            Local hair(s,girl);
            a.head();
            s.egg({0,30,-34},{87,87,86},umber,HAIR,36,21);
            s.egg({-4,-16,-68},{85,76,63},brown,HAIR,31,16);
            for(int i=0;i<22;i++){
                float a=(i+.5f)*pi/22;
                V o(-4+86*cs(a),-14,-68-64*sn(a));
                V end(-3+63*cs(a+.27f),-87,-67-37*sn(a));
                cane(24,7,i%2?copper:umber,[&](float u){
                    return cubic(o+Y*29,o-Y*26+V(11*cs(a),0,-8),end-Y*11+V(18*cs(a),0,3),end,u);
                },6);
            }
            for(int i=0;i<31;i++){
                float a=tau*i/31;
                V base(81*sn(a),39+13*cs(a),75*cs(a)-14);
                V top(31*sn(a+.32f),102,30*cs(a+.32f)-24);
                cane(22,8,mix(copper,umber,.69f*noise(i,164)),[&](float v){
                    return cubic(base,base+V(17*sn(a),51,22*cs(a)),top+V(42*sn(a),13,31*cs(a)),top,v);
                },6.9f);
            }
            for(int i=0;i<30;i++){
                float a=tau*i/30;
                V n(sn(a),.19f,cs(a));
                V q(82*sn(a),36+22*cs(a)+8*sn(a*5),78*cs(a)-9);
                curl(q,n,15+6*noise(i,8),.4f*i,mix(copper,umber,.65f*noise(i,81)),i%2?1:-1);
                if(cs(a)<.48f){
                    V q2=q+V(8*sn(a),-37+5*sn(a*6),9*cs(a));
                    float gustY=17*sn(t*.22f+i*.43f)*gust;
                    V q3=q2+V(17*gust+gustY*.33f,-28+gustY*.49f,-1);
                    curl(q2,n,19+5*noise(i,17),a*3,brown);
                    curl(q3,n,21+5*noise(i,27),a*4,copper*.82f,-1);
                }
            }
            for(int i=0;i<24;i++){
                float a=pi*(i+.1f)/24;
                V root(91*cs(a),18+11*sn(a),-61-69*sn(a));
                float wag=14*sn(t*.23f-.47f*i);
                V end=root+V(105*gust+11*sn(t*.21f+i),-106+28*gust+wag,-12);
                cane(39,8,i%2?copper:brown,[&](float u){
                    return mix(root,end,u)+V(15*sn(u*15+i),4*sn(u*15+i),14*cs(u*15+i));
                },[&](float u){return 7-4*u;});
            }
            for(float d:{-1.f,1.f}){
                V ear(d*79,-26,3);
                s.egg(ear,{6,7,7},lemon,GEM,14,9);
                V gem=ear+V(-3+14*gust+6*sn(t*.25f),-31,4);
                cane(25,8,lemon,[&](float u){return mix(ear,gem,u)+Z*4*sn(pi*u);},1.9f);
                if(!s.control)s.egg(gem,{8,13,8},pool,GEM,15,10);
            }
        }
    }
    void hat(){
        Local h(s,cap);
        // The wavy brim has a rose glass core and 19 individually wound canes.
        auto edge=[&](float a,float r){
            float m=S(78,186,r);
            float lifted=17*sq(pos(sn(a)))*(.92f+.38f*cs(a))-5*sq(pos(-sn(a)));
            float kick=squash*lifted*S(78,133,r)-5*sq(pos(sn(a)))*m*g(t,103,1.9f);
            return V(sn(a)*r,(-13+10*cs(3*a)+7*sn(5*a+t*.095f)*gust)*m+kick,cs(a)*r*.93f);
        };
        s.grid(85,18,METAL,[&](float u,float v){
            float r=78+110*v;
            return Point(edge(u*tau,r),mix(cherry,cerise,.12f+.68f*v),u*911,r);
        },true);
        s.grid(62,23,METAL,[&](float u,float v){
            float a=tau*u,b=v*pi*.498f,r=87*cs(b)+5*sn(v*pi);
            return Point(V(sn(a)*r,sn(b)*77,cs(a)*r*.95f),mix(cherry,cerise,v),u*537,v*111);
        },true);
        for(int i=0;i<19;i++){
            float r=82+5.8f*i;
            cane(94,7,(i==16||i==1)?lemon:(i==18||i%6==0)?cream:cerise,[&](float u){
                float a=tau*u;return edge(a,r)+Y*(i%3==0?2:1);
            },i==18?4.2f:2.58f,Y);
        }
        for(int j=0;j<26;j++){
            float a=tau*j/26;
            cane(32,7,j%3?cherry:cerise,[&](float v){
                float b=v*pi*.475f,r=88*cs(b)+5*sn(v*pi),z=a+.51f*v;
                return V(r*sn(z),78*sn(b),cs(z)*r*.95f);
            },4.6f);
        }
        for(int i=0;i<4;i++){
            cane(65,7,marine,[&](float u){
                float a=tau*u;return V(92*sn(a),7+6*i+2*sn(a*2),88*cs(a));
            },4,Y);
        }
        bloom({-49,22,78},{-.46f,.31f,1},32,cream,9);
        bloom({-78,21,49},{-.76f,.25f,.68f},19,lemon,8);
    }
    void poodle(){
        float wig=sn(t*.42f);V trunk(212,-196,51);
        s.egg(trunk,{78,76,72},cream,MATTE,26,17);
        s.egg(trunk+V(27,-20,-14),{84,65,76},cream,MATTE,20,14);
        s.egg(trunk+V(39,-32,39),{52,51,41},cream,MATTE,20,14);
        s.egg(trunk+V(44,-66,49),{48,16,25},cream,MATTE,19,12);
        for(int i=0;i<19;i++){
            float a=i*2.39996f,r=sqrtf((i+.38f)/19);
            V n(cs(a)*.80f*r,sn(a)*.87f*r,sqrt(pos(1-.73f*r*r)));
            curl(trunk+V(39,-32,39)+n*V(53,49,44),n,12+3*noise(i,921),a*2,i%4?cream:rgb(0xfbd287));
        }
        s.tube(22,16,MATTE,cream,[&](float u){return mix(trunk,dog.p,u);},[&](float u){return 48-10*sn(pi*u);});
        for(int i=0;i<50;i++){
            float a=i*2.39996f,b=acosf(1-2*(i+.5f)/50);
            V n(sn(a)*sn(b),cs(b),cs(a)*sn(b));
            curl(trunk+n*76,n,18+6*noise(i,578),a*3,cream);
        }
        V tailbase=trunk+V(75,-3,-22),end=tailbase+V(61+21*wig,85+25*cs(t*.42f),38*wig);
        auto tail=[&](float u){return cubic(tailbase,tailbase+V(60,8,-13),end-Y*41,end,u);};
        s.tube(19,8,MATTE,cream,tail,5);
        cane(19,9,cream,tail,9.8f);
        s.egg(end,{29,28,29},cream,MATTE,17,11);
        for(int i=0;i<8;i++){
            float a=tau*i/8;
            V n(sn(a),cs(a),.55f);
            curl(end+n*22,n,11,a,cream);
        }
        for(float d:{-1.f,1.f}){
            V paw(173+43*d,-260,112-9*d);
            s.egg(paw,{31,20,38},cream,MATTE,17,13);
            auto leg=[&](float u){return mix(paw,V(191+39*d,-164,83),u);};
            s.tube(19,16,MATTE,cream,leg,[&](float u){return 21-2*sn(5*u)+11*u*u;});
            for(int j=0;j<8;j++){
                float a=tau*j/8;
                cane(18,7,cream,[&](float u){return leg(u)+V(cs(a+2*u),0,sn(a+2*u))*(23+8*u*u);},4.7f);
            }
            for(int j=-1;j<=1;j++)s.egg(paw+V(j*11,-3,22),{10,12,16},cream,MATTE,13,9);
            for(int j=0;j<6;j++){
                float a=tau*j/6;V n(sn(a),0,cs(a));
                curl(paw+Y*27+n*24,n,13,a*4,cream);
            }
        }
        for(int i=0;i<3;i++)cane(45,7,i==1?lemon:marine,[&](float u){
            float a=tau*u;return V(201+53*sn(a),-149+7*i,54+53*cs(a));
        },5,Y);
        if(!s.control)s.egg({174,-151,108},{12,16,7},lemon,GEM,12,8);
        Local h(s,dog);
        s.egg({0,2,-3},{69,68,63},cream,MATTE,38,22);
        for(int i=0;i<10;i++){
            float a=tau*i/10;
            curl({56*sn(a),-28,49*cs(a)},{sn(a),-.4f,cs(a)},11.5f,a*2,cream);
        }
        for(int k=0;k<15;k++){
            float a=tau*k/15;V n(sn(a),.5f,cs(a));
            V p(56*sn(a),32+5*sn(5*a)-squash*(7+3*sn(a)),53*cs(a)-7);
            curl(p,n,16+4*noise(k,52),a,cream,k%2?1:-1);
        }
        for(float d:{-1.f,1.f}){
            float pressure=squash*(d>0?1:.55f);
            V ear((67+6*pressure)*d,-1-7*pressure,-9);
            Frame angle=pose(ear,0,-.14f,d*(.19f+.08f*sn(t*.23f)*peek));
            s.egg(ear,{29+2*pressure,58-8*pressure,32},brown,MATTE,19,12,angle);
            for(int i=0;i<17;i++){
                float a=tau*i/17;V n(sn(a),.3f*cs(a),cs(a));
                V p=ear+V((27+4*pressure)*sn(a),-7+(34-6*pressure)*sn(a*3),34*cs(a));
                curl(p,n,17,a*5,i%2?brown:umber);
            }
            float blink=max(window(42,44,45,47,t),window(95,98,109,116,t));
            V eye(25*d,9,54);
            s.egg(eye,{12,14*(1-blink)+.5f,9*(1-blink)+.4f},onyx,EYE,19,13);
            s.egg(eye+V(-2.4f,1.2f+2.1f*peek,6*(1-blink)),{7*(1-blink),7.5f*(1-blink),4*(1-blink)},deep,EYE,15,9);
            if(blink<.5f)s.egg(eye+V(-4,3.9f,9),V(3,3,2)*(1-blink*2),cream,GLINT,10,5);
            cane(11,7,brown,[&](float u){return eye+V((u-.5f)*24,17+5*sn(pi*u)+4*peek*d,1-6*d*(u-.5f));},2.8f);
        }
        s.egg({0,-32,52},{30,16,21},umber,MATTE,25,14);
        s.grid(24,16,LIPS,[&](float u,float v){
            float a=tau*u,r=sqrt(pos(1-sq(S(.63f,1,v))));
            V p(12*sn(a)*r,-28-(27-10*catchHat+6*peek)*v,65+10*sn(pi*.71f*v)+6*r*cs(a));
            return Point(p,mix(cherry,cerise,S(.09f,.68f,v))*(1-.32f*g(p.x,0,1.5f)),u*81,v*32);
        },true);
        for(float d:{-1.f,1.f}){
            V p(17*d,-17,62);s.egg(p,{26,21,25},cream,MATTE,21,13);
            for(int i=0;i<3;i++)s.egg(p+V(d*(7+i*5),2-5*(i%2),23-i*2),{1.3f,1.3f,1.3f},brown,LASH,6,4);
        }
        s.egg({0,-6,83},{18,11,11},onyx,EYE,21,10);
        s.egg({-4,-2,92},{3,1.7f,1.3f},cream,GLINT,8,5);
    }
    void coast(){
        // A glazed balustrade, water below, paper-white cliffs and a flotilla.
        s.grid(1,2,WALL,[&](float u,float v){return Point({(u-.5f)*3500,(v-.5f)*2050,-1350},mix(rgb(0xfff1cc),rgb(0x5cd9e5),v));});
        s.grid(45,29,ARCH,[&](float u,float v){
            float x=3150*u-1575,z=-1260+1180*v,y=-174-234*v+11*sn(x*.027f+t*.12f+v*11)+5*cs(v*29);
            return Point({x,y,z},mix(pool,rgb(0x2589bc),.4f+.34f*sn(v*26+u*7)),u*3150,v*1120);
        });
        for(int i=0;i<6;i++){
            float x=-831+i*339+27*sn(t*.019f+i),y=275+149*sn(i*6.2f+.7f*i),z=-1126;
            for(int j=0;j<6;j++){
                V p(x+55*j,y+35*sn(j*.75f),z+7*j);
                s.egg(p,{83,32+27*noise(i,j),46},rgb(0xfff6d5),WALL,17,8);
            }
            s.egg({x+131,y-16,z+27},{227,44,53},rgb(0xfff5d9),WALL,20,10);
        }
        for(int j=0;j<4;j++){
            float x=352*j-471+81*sn(.015f*t+j),y=-175+5*sn(t*.24f+j),z=-660-123*cs(3*j);
            V p(x,y-63,z);
            s.egg(p,{84,19,27},j%2?cherry:marine,ARCH,21,10);
            s.stick(p,p+Y*261,4,marine,ARCH);
            for(float d:{-1.f,1.f}){
                s.grid(8,10,ARCH,d>0?cream:j%2?lemon:cerise,129,195,[&](float u,float v){
                    return p+V(d*(5+77*u*(1-v)),22+239*v,18*sn(u*pi)*sn(v*pi));
                });
            }
        }
        for(int j=0;j<11;j++){
            float x=101*j-489;
            s.egg({x,-324,-204},{18,224,16},fog,ARCH,13,8);
            s.egg({x,-109,-204},{12,12,12},cream,GEM,13,8);
        }
        s.stick({-850,-137,-204},{850,-137,-204},17,cream,ARCH);
        s.stick({-850,-202,-204},{850,-202,-204},9,marine,ARCH);
        s.grid(65,13,CLOTH,[&](float u,float v){
            V color=int(u*65)%9<5?cream:pool;
            return Point({575*u-26,-280,419*v-153},color,575*u,419*v);
        });
        for(int i=0;i<4;i++){
            s.stick({-61,-296.f-14*i,275},{490,-296.f-14*i,275},10,i%2?cream:pool,CLOTH);
        }
    }
    // The opaque scene is seen through clear windings. Project light-facing
    // glass facets towards their first opaque receiver in light space.
    void focus(int first){
        int n=s.LS;caustic.assign(n*n,{});
        for(int i=first;i<int(s.tri.size());i++){
            Tri tr=s.tri[i];
            auto& a=s.verts[tr.a];auto& b=s.verts[tr.b];auto& c=s.verts[tr.c];
            V p=(a.p+b.p+c.p)*(1.f/3),l=unit(sun-p),nrm=unit(a.n+b.n+c.n);
            float q=dot(nrm,l);if(q<0){q=-q;nrm=-nrm;}
            V k=s.light.screen(p);int x=int(k.x),y=int(k.y);
            if(x<3||x>=n-3||y<3||y>=n-3)continue;
            if(s.visibility(p,3)<.21f)continue;
            float d=opaqueDepth[y*n+x];
            if(d<.00001f)continue;
            float gap=1/d-1/k.z;
            if(gap<=0||gap>390)continue;
            V refr=-l*.66f-nrm*(sqrt(pos(1-.4356f*(1-q*q)))-.66f*q);
            V target=s.light.screen(p+refr*gap);
            x=int(target.x);y=int(target.y);
            if(x<3||x>=n-3||y<3||y>=n-3)continue;
            V flux=(a.c*.7f+cream*.3f)*(.18f*min(1.f,len(cross(b.p-a.p,c.p-a.p))*.1f)*q);
            for(int v=-2;v<=2;v++)for(int u=-2;u<=2;u++)
                caustic[(y+v)*n+x+u]+=flux*(1.f/(1+u*u+v*v));
        }
    }
    V reflection(V n,V v,V p,float gloss){
        V ref=n*dot(n,v)*2-v;float y=ref.y,x=ref.x,z=ref.z;
        float ceiling=S(.46f,.58f,y);
        float rail=S(.047f,.004f,abs(y+.10f+.12f*x));
        float bank=S(.29f,.02f,abs(abs(x)-.66f))*S(.55f,.29f,abs(y-.36f));
        float sunspot=sq(sq(sq(sq(sq(pos(dot(ref,unit(sun-p))))))));
        return V(53,112,127)*(ceiling*.51f)+cream*(.34f*rail+.79f*bank+1.62f*sunspot)*gloss;
    }
    V base(const Surface& p){
        V c=p.c,n=p.n,v=p.view;auto m=p.mat;
        if(m==WALL)return c;
        if(m==GLINT)return V(308,296,264);
        V l=unit(sun-p.p);
        float sh=s.visibility(p.p,2.4f),day=pos(dot(n,l)),back=pos(dot(n,unit(V(.73f,.31f,-.39f))));
        float spec=m==EYE?.17f:m==GEM?.63f:m==LASH?.05f:m==FACE?.058f:.14f;
        float edge=sq(1-pos(dot(n,v)));
        V ambient=V(.43f,.40f,.49f)+V(.12f,.13f,.17f)*pos(n.y)+V(.15f,.16f,.21f)*pos(n.z);
        V direct=V(.58f,.52f,.37f)*(day*(sh*.88f+.12f));
        V a=c*(ambient+direct)+V(55,40,23)*(back+edge*.55f);
        if(m==FACE){
            a+=V(31,12,4)*(1-sh)*pos(n.y+.43f);
            a=mix(a,c*(.83f+.43f*day),.34f);
        }
        if(m==EYE||m==LASH)a=c*(.77f+.24f*day);
        V pt=s.light.screen(p.p);
        if(pt.x>0&&pt.y>0&&pt.x<s.LS&&pt.y<s.LS){
            int k=int(pt.y)*s.LS+int(pt.x);
            if(opaqueDepth[k]<=pt.z+3.6f*sq(pt.z)){
                V flux=caustic[k];
                a+=flux*(min(.51f,49.f/(1+luma(flux)))*(.41f+.68f*day));
            }
        }
        if(m!=EYE&&m!=LASH)a+=reflection(n,v,p.p,1)*spec;
        if(m==ARCH)a=mix(a,V(163,220,218),.15f);
        if(m==CLOTH&&p.p.y<-279.5f&&p.p.x>0){
            float contact=g(p.p.x,229,101)*g(p.p.z,63,102)+g(abs(p.p.x-173),43,41)*g(p.p.z,112,42);
            a*=1-.51f*sat(contact);
        }
        return a;
    }
    V lightCane(const Surface& p,int x,int y){
        V n=p.n,v=p.view,c=p.c;
        float q=pos(dot(n,v)),edge=1-q;
        float angle=tau*(p.v*2.f+p.u*.028f);
        float thread=S(.44f,.86f,sn(angle)),hair=S(.87f,.998f,-sn(angle*1.5f));
        float offset=(2.6f+5.1f*q)*s.W/1120.f;
        int a=clamp(int(x-n.x*offset+.5f),0,s.W-1),b=clamp(int(y+n.y*offset+.5f),0,s.H-1);
        V bg=under[b*s.W+a];
        float sh=s.visibility(p.p,2.8f);
        float d=pos(dot(n,unit(sun-p.p)));
        float lit=.46f+.12f*n.y+.48f*d*(.42f+.58f*sh);
        V soak=bg*(c*(.71f/255)+white*.25f);
        V core=mix(c,c*.39f+cream*.61f,hair)*(.58f+.45f*lit);
        V glass=mix(soak+c*(lit*.28f),core,.26f+.64f*thread);
        V gleam=reflection(n,v,p.p,.77f);
        glass+=gleam*(.38f+.16f*sh)+cream*(.27f*sq(edge)+.05f*hair);
        glass+=V(79,34,6)*sq(q)*d*sh*.23f;
        return glass;
    }
    void expose(){
        auto it=std::stable_partition(s.tri.begin(),s.tri.end(),[](Tri t){return t.mat!=SILK;});
        int first=it-s.tri.begin();
        vector<Tri> glass(it,s.tri.end());s.tri.resize(first);
        s.raster<true>();opaqueDepth=std::move(s.shadow);s.raster<false>();
        vector<Hit> opaque=std::move(s.hits);
        s.tri.insert(s.tri.end(),glass.begin(),glass.end());
        s.raster<true>();s.raster<false>();focus(first);
        under.assign(s.W*s.H,cream);
        for(int i=0;i<s.W*s.H;i++)if(opaque[i].t>=0)under[i]=base(s.surface(opaque[i]));
        s.z.assign(s.w*s.h,0);
        s.color.assign(s.w*s.h,{});
        for(int y=0;y<s.H;y++)for(int x=0;x<s.W;x++){
            int k=y*s.W+x,j=(y/s.ss)*s.w+x/s.ss;auto d=s.hits[k];
            V c=d.t>=first?lightCane(s.surface(d),x,y):under[k];
            s.color[j]+=c*(1.f/(s.ss*s.ss));s.z[j]=max(s.z[j],d.depth);
        }
        auto blur=s.blur(s.color,int(.006f*s.w),2);
        for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
            int j=y*s.w+x;float depth=1/max(1e-8f,s.z[j]);
            float focus=len(s.cam.f.p-V(-10,0,14));
            V c=mix(s.color[j],blur[j],.81f*S(231,544,depth-focus));
            c+=blur[j]*.023f;
            float vign=1-.093f*(sq((x-.5f*s.w)/(.54f*s.w))+sq((y-.5f*s.h)/(.68f*s.h)));
            auto tone=[&](float a){a*=vign;return a<213?a:213+42*(1-expf((213-a)/42.f));};
            s.color[j]=V(tone(c.x),tone(c.y),tone(c.z));
        }
    }
    void print(){
        V anchor(-65+117*travel,59+67*lift-158*down+51*g(t,91,14)+30*g(t,73,9),14);
        V eye(10+84*travel,16+85*lift,1221-37*travel);
        s.cam=View(s.W,s.H,eye,anchor,1.34f-.33f*lift+.112f*down);
        s.shadows(1024,sun,{0,0,0},1.11f);
        coast();woman();poodle();hat();expose();
    }
};
inline void run(Stage& s){Scene(s).print();}
}
