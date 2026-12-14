#pragma once
namespace grain {
constexpr V shell=rgb(0xfed88f),amber=rgb(0xfa9b39),cherry=rgb(0x893218),roast=rgb(0x371823),teal=rgb(0x067273),lagoon=rgb(0x063445),turq=rgb(0x48e9cc),black=rgb(0x0d0813),cream=rgb(0xffedd2);
struct Cut{
    Stage& s;
    static constexpr float begin=-277,end=236,width=31;
    static constexpr int rows=560;
    std::array<float,rows+1> lengths;
    float t,u,lead,x,lift,rattle,total,pull,catchup,tug,part;
    float stretch,resist,bite,swallow,drag,ring,whip;
    V tip;
    Frame head;
    V P,T,N,W,A,B;
    float cheek(float x,float y){
        float q=1-sq(x/350)-sq((y+9)/228);
        float rough=2.57f*sn(x*.011f+y*.026f)+.73f*sn(.036f*x-.072f*y);
        return 219*sqrtf(max(.001f,q))+rough;
    }
    float z(float a){return -66+80*S(-206,186,a)+11*sn(.012f*a-.18f)-24*S(146,236,a);}
    float depth(float a){
        return 9.1f*S(begin,begin+14,a)*(1+.059f*sn(a*.1f));
    }
    V point(float a,float b=0,float f=0){
        float y=z(a)+b*width;
        return {a,y,cheek(a,y)-depth(a)*f*pos(1-b*b)};
    }
    Cut(Stage& s):s(s),t(s.t),u(t/143){
        lead=.14f+.86f*(.31f*lin(0,60,t)+.69f*S(2,62,t));
        x=mix(begin,end,lead);P=point(x,0,1);
        // First the tool moves. Seven frames later the load reaches the dragon.
        // The drag stops entirely while the eye narrows. A slow counterpull
        // gives way to the snap, then wood and steel ring at different rates.
        auto load=[](float f){
            return 305*S(68,91,f)+40*S(104,112,f)-345*S(112,118,f);
        };
        pull=load(t);
        catchup=.7f*pull+.3f*load(t-1.28f);
        tug=pull/345;
        stretch=catchup/345;
        drag=S(75,94,t)-.31f*S(104,112,t)-.69f*S(112,119,t);
        resist=window(97,105,112,117,t);
        swallow=S(112,118,t);
        float e=pos(t-118);
        ring=sn(e*.46f)*expf(-.149f*e);
        whip=sn(e*.73f)*expf(-.147f*e);
        bite=S(116,120,t)-.14f*g(t,125,2.95f)-.025f*g(t,134,2.7f);
        lift=S(48,65,t);part=S(36,60,t)+.118f*resist;
        rattle=whip;
        float heave=drag-.44f*ring;
        head=pose({-130*heave+12*swallow,-21*drag+13*resist+12*ring,24*drag},
            -.066f*drag+.026f*ring,.045f*drag-.086f*resist,-.125f*drag+.16f*resist+.115f*ring);
        T=unit(point(x+.2f,0,0)-point(x-.2f,0,0));
        W=unit(point(x,1)-point(x,-1));
        N=unit(cross(T,W));T=unit(cross(W,N));
        float a=.61f+.076f*sn(.078f*t)-.309f*lift;
        A=-T*cs(a)+N*sn(a);B=unit(cross(W,A));
        float skew=.064f+.226f*S(16,58,t)+.24f*lift;
        V broad=W*cs(skew)+A*sn(skew);
        A=A*cs(skew)-W*sn(skew);W=broad;
        float level=S(62,88,t);
        V withdraw=unit(V(-.926f,-.246f-.035f*resist,.28f));
        V captive=unit(V(-.94f,-.05f+.088f*whip,.39f));
        A=unit(mix(mix(A,withdraw,level),captive,swallow));
        B=unit(cross(mix(W,Y,level),A));W=unit(cross(A,B));
        tip=P+A*pull+V(0,-27,29)*level+V(0,-60,-46)*swallow+V(-22*whip,-6*whip,-11*whip);
        lengths[0]=0;
        V L=point(begin);
        for(int i=1;i<=rows;i++){
            V p=point(mix(begin,x,float(i)/rows));
            lengths[i]=lengths[i-1]+len(p-L);L=p;
        } total=lengths[rows];
    }
    // Invert the cutter's measured arc length so that each growth band follows
    // the same bit of earlywood after it is peeled clear of the part.
    float original(float along){
        float h=clamp(total-along,0.f,total);
        int i=clamp(int(std::lower_bound(lengths.begin(),lengths.end(),h)-lengths.begin()),1,rows);
        return mix(begin,x,(i-1+lin(lengths[i-1],lengths[i],h))/rows);
    }
    V lipCentre(float u){
        return cubic(V(-106,-83,153),{88,-99,226},{269,-119,156},{377,-42,55},u);
    }
    // Carve a chamber behind the rolled strip. It must have space to turn
    // behind the steel where the upper jaw rises clear of the lower one.
    float hollow(float a,float y){
        if(a<-106)return 0;
        float u=sat((a+106)/483);
        for(int i=0;i<3;i++){
            float dx=3*(194*sq(1-u)+362*u*(1-u)+108*u*u);
            u=sat(u-(lipCentre(u).x-a)/dx);
        }
        float h=sn(pi*u),m=lipCentre(u).y;
        float low=m-h*(69+112*part-118*bite),high=m+h*(42+68*part-63*bite);
        float inside=S(low-3,low+16,y)*S(high+3,high-22,y);
        return 105*inside*part*S(.02f,.21f,h);
    }
    void sculpt(){
        // Parameter rows straddle the actual tool edge. The groove and moving
        // lip share endpoint samples even in the small proof renders.
        auto span=[&](float xmin,float xmax,int n,bool carved){
            if(xmax<=xmin)return;
            s.grid(n,144,WOOD,[&](float u,float v){
                float a=mix(xmin,xmax,u);
                float lo=-9-228*sqrtf(pos(1-sq(a/350))),hi=-18-lo;
                float y=mix(lo,hi,v);
                float h=carved?depth(a)*pos(1-sq((y-z(a))/width)):0;
                V p(a,y,cheek(a,y)-h-hollow(a,y));
                return Point(p,shell,h/9,0);
            });
        };
        span(-350,x,int((x+350)*.6f),true);
        span(x,350,int((350-x)*.6f),false);
        // Undercut lip behind the bevel.
        s.grid(52,2,WOOD,[&](float v,float u){
            V p=point(x,2*v-1,u);
            p.z-=hollow(p.x,p.y);
            return Point(p,shell,u,0);
        });
        s.grid(107,49,WOOD,shell,1,1,[](float u,float v){
            float q=(v-.5f)*pi,h=pi*(u-.5f);
            return V(350*sn(h)*cs(q),228*sn(q)-9,-219*cs(h)*cs(q)+4);
        },false);
    }
    void gouge(){
        auto face=[&](float l,float v,float bottom){
            v*=1-.215f*lift*S(5,72,l);
            float sc=1-.67f*S(12,151,l);
            float sweep=l*.012f+S(95,146,l)*6;
            V bevel=W*width*v*sc+B*(6*sq(v)*sc-sweep);
            V curl=mix(point(x,v,1)-P,bevel,S(0,50,l));
            return tip+curl+A*l-N*(13*lift*S(37,0,l)*(1-tug))-B*(bottom*S(0,21,l)*7.4f);
        };
        for(float k:{0.f,1.f}){
            s.grid(56,64,STEEL,[&](float u,float v){
                return Point(face(163*u,2*v-1,k),cream,u*163,v*61);
            });
        }
        for(float d:{-1.f,1.f}){
            s.grid(83,2,STEEL,[&](float u,float v){
                return Point(face(163*u,d,v),shell,u*162,v*7.4f);
            });
            s.tube(62,6,STEEL,cream,[&](float v){return face(158*v,d*.94f,.01f);},.9f);
        }
        V H=tip-B*9;
        auto turned=[&](float a,float b,Material mat,V c,float r,float fillet){
            s.tube(39,37,mat,c,[&](float u){return H+A*mix(a,b,u);},
                [&](float u){return r+fillet*sn(pi*u);},W);
        };
        turned(146,192,STEEL,cream,10,2);
        turned(158,201,METAL,amber,17,2);
        turned(153,163,METAL,shell,19,2);
        turned(190,205,METAL,shell,22,2);
        turned(201,462,HAIR,lagoon,23,17);
        turned(443,462,METAL,amber,27,4);
        s.egg(H+A*461,{29,29,29},lagoon,HAIR,35,22);
        s.egg(H+A*489,{8,8,8},shell,METAL,22,17);
        for(int i=0;i<6;i++)turned(211+i*6,214+i*6,METAL,i%2?shell:amber,24.5f+1.23f*i,1.8f);
        for(int i=0;i<3;i++)turned(284+i*5,287+i*5,METAL,amber,37.4f+i*.72f,2.7f);
    }
    void shaving(){
        struct Turn{V p,axis,edge,radial;float orig,d;};
        std::array<Turn,rows+1> g;
        float phase=0,L=0;
        for(int i=0;i<=rows;i++){
            float u=float(i)/rows,d=total*u,step=total/rows;
            float radius=40+2.8f*lift+2.1f*cs(u*6)+2.4f*sn(min(t,72.f)*.135f-u*9)*S(0,90,d);
            float r=radius*(.42f*lin(0,54,d)+.58f*S(0,51,d))+1.27f*sn(.053f*d)*S(33,60,d);
            float speed=S(31,81,d);
            if(i){
                L+=step*mix(.81f,.293f+.061f*lift,speed);
                phase+=step*speed*.958f/radius;
            }
            float held=S(64,85,t),close=S(112,120,t);
            float a=mix(phase,.62f+6.8f*S(.46f,1.01f,u),stretch);
            a-=close*(.61f+.18f*sn(9*u));
            a+=S(69,203,d)*(.18f*sn(u*6+min(77.f,t)*.19f)+.37f*rattle);
            a+=.43f*whip;
            V radial=B*cs(a)+W*sn(a);
            float seating=S(0,140,d);
            float extension=catchup*(.67f*S(0,.73f,u)+.33f*u);
            V p=P+A*(L+extension)+radial*(r*(1-.34f*stretch));
            p+=V(0,-27,29)*(seating*held);
            p+=V(0,-61,4)*(seating*close)+V(-17,3,-11)*(seating*whip);
            p+=V(0,-25,29)*(stretch*sn(pi*u));
            p+=V(0,-17,32)*close*sn(pi*u);
            // The root rides the closing upper lip. Turn the spring mouth
            // across the bevel, so its full edge stays visible in profile.
            p+=V(-8,-48,33)*(bite*(1-S(8,112,d)));
            g[i]={p,{},{},radial,original(d),d};
        }
        for(int i=0;i<=rows;i++){
            auto &a=g[i];a.axis=unit(g[min(i+1,rows)].p-g[max(i-1,0)].p);
            a.edge=unit(cross(a.axis,a.radial));
            a.radial=unit(cross(a.edge,a.axis));
        }
        auto ribbon=[&](float u,float v,float f){
            auto &a=g[clamp(int(rows*u+.5f),0,rows)];
            float thickness=depth(a.orig)*pos(1-v*v);
            V src=point(a.orig,v,1-f);
            float loose=S(0,29,a.d),taper=1-.38f*S(.63f,1,u)-.085f*lift-.12f*stretch;
            float fuzz=powf(abs(v),7.f)*tex(u*88,11*v);
            V offset=a.edge*(v*width*taper+.76f*fuzz);
            offset+=a.radial*(f*thickness*.64f+3.5f*sq(v)+.29f*sn(16*v+u*5.3f)+1.26f*fuzz);
            V joint=mix(point(x,v,1-f)-P,V(-v*31,9*v,6*v*v+5*f),bite);
            return Point(a.p+mix(joint,offset,loose),src,u,v);
        };
        for(float f:{0.f,1.f}){
            s.grid(rows,24,WAX,[&](float u,float v){return ribbon(u,v*2-1,f);});
        }
        // Uncombed fibres remain physically attached to each feathered edge.
        for(float d:{-1.f,1.f}){
            s.tube(222,6,FUR,amber,[&](float u){return ribbon(u,d,.5f).p;},.62f);
            for(int j=0;j<14;j++){
                float a=noise(j,12)*.89f+.03f;
                s.tube(11,4,FUR,amber,[&](float u){
                    int k=clamp(int(rows*a),0,rows);
                    V p=ribbon(a+u*.036f,d,.5f).p;
                    return p+g[k].edge*(d*u*u*4.6f)+g[k].radial*(u*2.77f);
                },[](float u){return .61f*(1-.88f*u);});
            }
        }
    }
};
}
