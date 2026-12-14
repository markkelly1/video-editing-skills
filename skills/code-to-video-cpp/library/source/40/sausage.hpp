#pragma once
namespace dachshund{
constexpr V toast=rgb(0xd38238),honey=rgb(0xf2b155),butter=rgb(0xffd985),dark=rgb(0x491e25),ear=rgb(0x722826),vanilla=rgb(0xffe2aa),cola=rgb(0x271626),whitewash=rgb(0xfef4d8),mint=rgb(0x47c9c0),jade=rgb(0x148581),navy=rgb(0x11455b),cherry=rgb(0xef252a),wine=rgb(0x951b3b),pink=rgb(0xff7367),black=rgb(0x17111c);
struct Fritz{
    Stage& s;float t,u,hitch,wake,phase,air,flying,caught,snap,reach,turn,crunch,shake;
    V chest,flank;
    Frame face;
    float advance(float t){return -68-14*window(4,15,15,24,t)+239*S(15,99,t)+46*window(77,101,103,121,t)-91*S(105,134,t);}
    Fritz(Stage& s):s(s),t(s.t),u(t/143){
        wake=S(4,19,t);flying=window(13,23,100,115,t);
        phase=(t-16)*tau/23.f;air=.5f-.5f*cs(phase);
        caught=S(91,100,t);snap=window(79,94,94,102,t);
        reach=window(77,98,102,123,t);crunch=S(108,136,t);
        shake=sn(.51f*pos(t-115))*expf(-.064f*pos(t-115));
        turn=-.28f-.47f*crunch-.13f*g(t,7,4);
        chest=V(advance(t),65+11*wake+flying*(33*air-6)+30*reach-13*crunch,0);
        flank=V(-307,56+2.44f*cs(.112f*t),-4);
        float lift=.02f+.11f*sn(phase-.7f)*flying+.31f*reach+.21f*shake-.18f*g(t,14,5)+.14f*S(128,142,t);
        face=pose(chest+V(24,54-.09f*chest.y,7),turn,-.06f+.085f*sn(.2f*t),lift);
    }
    V spine(float u){
        float y=mix(flank.y,chest.y,S(.22f,.97f,u));
        float x=mix(flank.x,chest.x,u);
        float wave=sn(7.3f*u-phase+.34f);
        float bow=101*crunch+17*sn(t*.13f);
        y+=S(-195,14,x)*(bow*sn(pi*u)+flying*(42+32*wave)*sn(pi*u));
        return V(x,y,mix(flank.z,chest.z,u)+sn(pi*u)*9*sn(phase*.51f-u*4));
    }
    Frame crosscut(float u){
        V forward=unit(spine(u+.001f)-spine(u-.001f));
        V side=unit(cross(forward,Y));
        return {spine(u),forward,cross(side,forward),side};
    }
    void kerfs(){
        // Two ranks of saw cuts meet on a flexible laminated web. Keep each cut
        // nearly normal to the bent spine, limiting tilt where the inside faces meet.
        const int count=25;
        auto breadth=[](float u){return 34+6*cs(tau*u)+4*u;};
        auto section=[](float a){return V(0,spow(sn(a),.86f),spow(cs(a),.85f));};
        if(s.control){
            s.grid(52,142,WOOD,[&](float u,float v){
                V q=section(u*tau)*breadth(v);
                return Point(crosscut(v)(q),toast,426*v,q.y);
            },true);return;
        }
        s.grid(16,111,WOOD,[&](float u,float v){
            float a=tau*u;V q=V(0,9*spow(sn(a),.6f),25*spow(cs(a),.56f));
            return Point(crosscut(v)(q),dark,v*426,q.y);
        },true);
        for(int j=0;j<count;j++){
            float q=(.5f+j)/count,r=breadth(q),d=(j%2)?1.f:-1.f;
            Frame M=crosscut(q),A=crosscut(q-.5f/count),B=crosscut(q+.5f/count);
            float h=min(5.3f,.421f*len(B.p-A.p));
            // Trim each cheek against the two neighbouring bisectors.
            auto block=[&](float a,float radius,float f){
                V v=section(a)*r*radius;
                v.y+=d*2.24f;
                float g=dot(M(v)-A.p,A.x),k=dot(B.p-M(v),B.x);
                v.x=mix(-min(h,max(.63f,g*.92f)),min(h,max(.63f,k*.92f)),f);
                return v;
            };
            s.grid(40,6,WOOD,[&](float u,float v){
                V p=block(tau*u,1-.031f*p8(2*v-1),v);
                return Point(M(p),mix(toast,butter,.48f*p4(2*v-1)),j*22+p.x,p.y);
            },true);
            for(float f:{0.f,1.f}){
                s.grid(40,7,WOOD,[&](float u,float v){
                    V p=block(u*tau,v*.969f,f);
                    return Point(M(p),mix(ear,honey,v*v),p.z,p.y);
                },true);
            }
        }
    }
    void rear(){
        Local root(s,pose(flank));
        s.egg({0,0,0},{59,43,46},toast,WOOD,46,28);
        for(float d:{-1.f,1.f}){
            s.egg({-5,-4,31*d},{39,31,17},honey,WOOD,34,20,pose({},0,0,.37f));
            s.egg({11,-26,46*d},{38,12,14},ear,WOOD,29,16,pose({},0,0,.07f));
            for(int i=0;i<3;i++)s.egg({43,-25,(36+8.f*i)*d},{14,9,6},butter,WOOD,12,10);
            s.egg({-4,4,49*d},{7,7,3},cola,METAL,17,10);
            s.egg({-4,4,51*d},{5,5,3},butter,METAL,17,10);
        }
        auto tail=[&](float v){
            float b=.12f*sn(.117f*t)+.62f*sn(t*.58f)*g(t,120,11);
            return cubic(V(-42,9,-11),{-112,27,15},{-60+21*b,122,31},{-110+54*b,111,31+31*sn(t*.12f)},v);
        };
        s.tube(46,14,WOOD,toast,tail,[](float u){return 12.5f-9.5f*u;});
        s.tube(18,13,WOOD,butter,[&](float u){return tail(.76f+.24f*u);},[](float u){return 5.9f-1.5f*u;});
        s.egg(tail(1),{4,4,4},butter,WOOD);
    }
    void collar(){
        Local r(s,pose(chest));
        s.egg({0,0,0},{51,51,47},toast,WOOD,38,23);
        s.egg({21,16,2},{39,48,43},honey,WOOD,36,21,pose({},0,0,-.4f));
        Frame axis=pose({14,31,5},-.23f,.08f,-.43f);
        Local collar(s,axis);
        s.tube(10,43,CLOTH,cherry,[](float u){return Y*(u*19);},[](float u){return 43+3*sn(pi*u);},X);
        for(float j:{0.f,19.f})s.tube(44,7,CLOTH,wine,[&](float u){return Y*j+course(tau*u)*42;},2.f,Y);
        for(int i=0;i<15;i++)s.egg(course(i*tau/15)*46+Y*10,{3,3,3},butter,METAL,11,7);
        V p=course(.94f)*44+Y*4;
        V q=p+V(12*sn(phase-.6f)*flying+5,-29,13);
        s.tube(23,7,METAL,honey,[&](float u){return mix(p,q,.35f)+polar(tau*u)*10;},2.1f);
        s.egg(q,{12,13,4},butter,METAL,28,12);
        s.egg(q+Z*4,{6,6,2},toast,METAL,19,9);
    }
    void legs(){
        for(float d:{-1.f,1.f}){
            float c=phase+.59f*d,run=flying;
            float step=16+23*floorf((t-16+2.3f*d)/23)-2.3f*d;
            float h=lin(3.55f,19.45f,t-step);
            float vx=mix(advance(step),advance(step+23),smooth(h))-chest.x;
            float stride=(vx-24*sn(tau*h))*run+14+31*reach+22*crunch;
            V A=chest+V(5,7,38*d);
            float low=11+run*(51*sq(sn(pi*h)))+24*reach;
            V T=V(chest.x+stride,low,44*d+5*cs(c)*run),B=T+V(-15,14,0);
            V joint=mix(A,B,.49f)-X*(17+22*.5f*(1+sn(c))*run);
            s.tube(24,18,WOOD,honey,[&](float u){return mix(A,joint,u);},
                [](float u){return 21-8*u+3.4f*sn(u*tau);});
            s.egg(A,{21,23,20},honey,WOOD,29,18);
            s.egg(A+Z*d*18,{8,8,4},dark,METAL,21,10);
            s.egg(A+Z*d*21,{6,6,3},butter,METAL,18,10);
            s.egg(joint,{14,15,13},toast,WOOD,19,12);
            s.tube(21,17,WOOD,toast,[&](float u){return cubic(joint,joint-Y*6,B-Y*6,B,u);},
                [](float u){return 13+3*g(u,.78f,.27f)-3*sn(u*pi);});
            Local wrist(s,pose(T,-.08f*d,.05f*d,.52f*sn((h-.51f)*pi)*sn(pi*h)*run+.21f*reach));
            s.egg({-5,5,0},{23,12,17},honey,WOOD,23,16);
            for(int i=-1;i<=1;i++)s.egg({11.f-2*abs(i),0,9.f*i},{12,10,6},butter,WOOD,14,11);
        }
    }
    void earflap(float d){
        float a=.13f+flying*(.96f+.43f*sn(phase-.4f+1.4f*d))+.24f*sn(t*.13f+d)+.38f*reach;
        Frame B=pose({-24,22,37*d},0,.12f*d,-a);
        auto position=[&](float u,float v){
            float b=u*tau,k=sn(pi*powf(v,1.53f));
            float w=14*(1-v)+29*sqrtf(pos(k)),th=10.2f*sqrtf(pos(sn(v*pi)))+4*(1-v);
            V p(-11*v+w*cs(b),-97*v, d*(th*sn(b)+16*sn(v*pi)+9*cs(v*pi*.66f)));
            p.x+=9*sn(pi*v)*flying*sn(phase-3*v);
            return B(p);
        };
        s.grid(40,38,WOOD,[&](float u,float v){
            return Point(position(u,v),mix(dark,ear,.45f+.51f*sn(u*tau)),v*94,cs(u*tau)*30);
        },true);
        s.tube(40,9,WOOD,toast,[&](float u){return position(.113f,u*.95f);},1.67f);
        s.egg(B({0,-6,9*d}),{16,13,10},ear,WOOD,15,12);
    }
    V mouth(){
        float a=.055f+.36f*wake+.21f*sn(t*.38f)*flying+.43f*snap-.24f*caught+.07f*shake;
        Local h(s,face);
        // Skull and long muzzle are turned separately. Jaw pivot is under the orbit.
        s.egg({0,8,0},{56,57,52},honey,WOOD,46,32);
        s.egg({7,28,0},{48,39,49},toast,WOOD,35,24);
        s.egg({24,-7,0},{42,36,41},honey,WOOD,39,26);
        auto muzzle=[](float u,float v){
            float a=u*tau,r=36-12*v+4*g(v,.88f,.12f);
            return V(31+80*v,6-2*v+r*.75f*sn(a),r*cs(a));
        };
        s.grid(42,35,WOOD,[&](float u,float v){
            V p=muzzle(u,v);return Point(p,mix(butter,honey,S(2,23,p.y)),p.x,p.y);
        },true);
        s.egg({105,2,0},{22,21,26},butter,WOOD,41,25);
        s.egg({119,17,0},{21,19,24},cola,IRIS,38,22,pose({},0,0,-.19f));
        s.egg({124,28,11},{8,3,7},whitewash,GLINT,14,9,pose({},-.1f,0,-.34f));
        for(float d:{-1.f,1.f}){
            s.egg({134,17,12*d},{5,5,6},black,MATTE,13,9);
            for(float i:{0.f,1.f,2.f})s.egg(muzzle(.47f*(1-d)*.5f+.97f,.59f+.113f*i),{2.8f,2.6f,2.8f},dark,WOOD,11,7);
            V e(36,31,d*29);
            float blink=1-.92f*(g(t,16,1.53f)+g(t,87,1.2f)+g(t,105,1.93f)+g(t,134,1.65f));
            s.egg(e,{21,25*blink,19},mix(ear,whitewash,S(.12f,.63f,blink)),EYE,33,23);
            if(blink<.68f){
                s.tube(21,8,LASH,dark,[&](float u){return e+V(-14+31*u,2*sn(pi*u),d*(15+4*sn(pi*u)));},
                     [&](float u){return S(.68f,.19f,blink)*(1.4f+1.8f*sn(u*pi));});
            }
            V z=e+V(13,(3-7*caught)*blink,9*d);
            s.egg(z,{13,16*blink,13},dark,IRIS,31,19);
            s.egg(z+V(4,0,d*5),{10,13*blink,10},black,IRIS,31,17);
            s.egg(z+V(9,6*blink,d*12),{3.7f,4*blink,3.4f},whitewash,GLINT,17,9);
            s.egg(z+V(3,-6*blink,d*13),{1.6f,2*blink,1.58f},whitewash,GLINT,10,8);
            // Tiny eyebrows lift before each pounce.
            s.tube(24,9,WOOD,dark,[&](float u){
                float x=19+28*u;
                return V(x,55+6*sn(u*pi)+8*snap-5*crunch-8*u,29*d-8*d*u);
            },[](float u){return 2+3.5f*sn(u*pi);});
            earflap(d);
        }
        V pivot(26,-18,0);
        Frame j=pose(pivot,0,0,-a);
        {
            Local jaw(s,j);
            s.egg({37,-8,0},{48,12,25},honey,WOOD,39,19);
            s.egg({37,0,0},{42,7,23},ear,MATTE,31,14);
            for(float d:{-1.f,1.f})s.egg({72,3,13*d},{4,8,5},whitewash,CREAM,11,9);
            float l=1-caught;
            s.tube(28,14,SILK,pink,[&](float u){
                return cubic(V(9,0),{54,3,1},{89,17,5},{70+34*l,5-(31+10*sn(phase))*l,7},u);
            },[&](float u){return 7+1.7f*sn(u*4);});
            s.egg({70+34*l,5-(31+10*sn(phase))*l,7},{7,7,8},pink,SILK,19,9);
        }
        return face(mix(j(67,5),V(94,-15),.5f));
    }
    void wurst(V bite){
        float pull=window(45,77,103,117,t);
        V goal(268+15*sn(t*.122f)+81*pull,133+19*sn(t*.097f)+11*pull,45);
        V mid=mix(goal,bite,caught);
        float arc=mix(-.21f+.47f*sn(t*.11f),.29f+.22f*sn(t*.23f),caught);
        Frame w=pose(mid,.11f+.07f*sn(.12f*t)-.55f*caught,.03f-1.061f*S(88,100,t),arc);
        auto sausage=[&](float u){return w(14*sn(pi*u)-14,123*u-61,4*cs(pi*u));};
        s.tube(55,28,WAX,cherry,sausage,[](float u){
            return 3+14*sqrtf(sat(sn(pi*u)*2.7f))+2*sn(pi*u);
        });
        for(float j:{0.f,1.f}){
            V tip=sausage(j);
            s.egg(tip,{5,5,5},wine,CLOTH,14,10);
            s.tube(16,14,WAX,pink,[&](float u){return tip+w.y*(2*j-1)*u*9;},[](float u){return 3+6*u;});
        }
        V top=sausage(1),held=mix(top,V(298,531,38),S(99,119,t));
        s.tube(27,7,CLOTH,vanilla,[&](float u){return cubic(held,held+V(15,86,11),V(257,344,-5),V(275,590,-39),u);},1.45f);
        for(int j=0;j<4;j++){
            s.tube(20,6,WAX,ear,[&](float u){
                float q=.24f+j*.166f+.061f*u;
                return sausage(q)+w.dir(V(.12f-.68f*cs(u*pi),0,.87f+.126f*sn(u*pi)))*18;
            },1.8f);
        }
    }
    void make(){rear();kerfs();legs();collar();wurst(mouth());}
};
}
