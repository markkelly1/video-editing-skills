#pragma once
#include "player.hpp"
#include <queue>
namespace laundry {
const V cobalt=rgb(0x064b9e),navy=rgb(0x12205b),indigo=rgb(0x201455),sky=rgb(0x4fabc1),milk=rgb(0xfff5db);
const V shell=rgb(0xe39765),peach=rgb(0xd16045),auburn=rgb(0x5a2436),scarlet=rgb(0xeb4631),lemon=rgb(0xffbc42);
struct Run {
    static constexpr int w=251,h=189,n=w*h;
    vector<float> arrival,resist,ink,deposit;
    vector<int> order;
    template<class F> void neighbours(int i,F fn) const{
        int x=i%w,y=i/w;
        for(int b=max(-y,-1);b<=min(1,h-1-y);++b)for(int a=max(-x,-1);a<=min(1,w-1-x);++a)
        if(a||b)fn(i+b*w+a,a*b?.70710678f:1.f);
    }
    Run():arrival(n,1e4f),resist(n),ink(n,1),deposit(n) {
        // The stock has broad areas of sizing, fringed with smaller semi-resistant islands.
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            float c=.58f*grain(x*.113f,y*.118f)+.27f*grain(x*.24f,y*.19f,3)+.15f*randpm(x,y);
            float d=grain(x*.036f,y*.049f,15);
            resist[y*w+x]=.72f+.43f*(d+1)+1.93f*S(-.07f,.44f,c)+1.94f*S(.16f,.51f,c);
        }
        using Entry=std::pair<float,int>;
        std::priority_queue<Entry,vector<Entry>,std::greater<Entry>> q;
        for(V k:{V(63,23,58),V(81,106,62),V(144,56,69),V(194,103,74),V(137,151,78),V(23,155,71)}){
            for(int j=-10;j<=10;j++){
                int cell=(int(k.y)+j)*w+int(k.x+3*sn(.21f*j+k.x));
                arrival[cell]=k.z+.34f*abs(j);
                q.push({arrival[cell],cell});
            }
        }
        while(!q.empty()){
            auto [time,i]=q.top();q.pop();
            if(time>arrival[i])continue;
            order.push_back(i);
            neighbours(i,[&](int j,float inv){
                float t=time+.36f*(resist[i]+resist[j])/inv;
                if(t<arrival[j])q.push({arrival[j]=t,j});
            });
        }
        // Route a parcel to later-wetting neighbours. A fixed fraction of each
        // mobile parcel binds to the fibres at every step, even before drying.
        for(auto i:order){
            float sum=0;
            neighbours(i,[&](int j,float inv){sum+=pos(arrival[j]-arrival[i])*inv;});
            if(sum<1e-7f){deposit[i]=ink[i];continue;}
            float outgoing=(ink[i]-.046f)*.966f;
            deposit[i]=ink[i]-outgoing;
            neighbours(i,[&](int j,float inv){
                float share=pos(arrival[j]-arrival[i])*inv/sum;
                ink[j]+=share*outgoing;
            });
        }
    }
    vector<V> solution(float f,bool control)const{
        vector<V> field(n);
        float age=f-23.f*sq(lin(99,144,f));
        for(int i=0;i<n;i++){
            float delta=age-arrival[i];
            float wet=S(-3,3,delta);
            float front=bell(delta*.43f);
            float pool=log1pf(ink[i]);
            float stain=.12f*deposit[i]+.06f*resist[i];
            float density=mix(1.f,min(.7f,stain),S(.3f,5.6f,delta))+.41f*pool*front;
            field[i]={control?1:density,wet,control?0:front};
        }
        return field;
    }
};
struct Wash {
    float f,squeeze,release,lift,yaw;
    V head;
    Wash(float f):f(f){
        squeeze=window(7,43,50,75,f);
        release=S(53,79,f);
        lift=14*sn(f*.087f)-68*squeeze-42+8*S(83,126,f);
        yaw=.23f*sn(f*.046f);
        head={-69+29*sn(f*.053f),278-29*squeeze-18*g(f,83,13),-331+34*release};
    }
    V wrinkle(float x,float y,float z)const{
        float d=x/379.f;
        float wind=S(55,87,f)*(.5f+.5f*sn(f*.148f));
        float angle=squeeze*(.91f*d+1.41f*sn(pi*d))+.11f*sn(2*d+f*.13f);
        float yy=(y-82)*(1-.829f*squeeze);
        float r=sat(1-abs(d));
        float wave=sn(7*d+.07f*f+.009f*y);
        float fine=sn(.073f*x+.001f*y+2*wave);
        V p(0,yy+8*wave*r,z+r*((28+27*wind)*wave+14*fine+4.5f*sn(x*.17f+y*.03f)));
        p=pitch(p,angle+.009f*squeeze*yy);
        p.x=x*(1-.143f*squeeze)+(1.7f+9*wind)*sn(.016f*y+f*.102f)*r;
        p.y+=82+lift+39*sn(f*.086f+.2f)*d;
        p.z+=53*yaw*d+14*sn(f*.103f+2*d);
        return p;
    }
    V panel(float u,float v,float dep=0)const{
        float d=2*u-1;
        float x=d*(204+24*v+14*sn(pi*v)-14*g(v,.37f,.15f));
        float neck=63*pow4(pos(1-sq(d/.46f)))*S(.31f,0,v);
        float y=161-379*v-neck-11*sq(d)+9*cs(pi*d)*sq(v)+6*sn(9*d+f*.102f)*v;
        float z=dep+6*sn(d*12+.3f*sn(v*8))+9*sn(4*v-d*7.8f);
        return wrinkle(x,y,z);
    }
    V sleeve(float side,float u,float v,float depth=0)const{
        V inner=panel(side>0?1:0,v*.31f,depth);
        float y=82+(v-.5f)*(-139+77*u);
        V outer=wrinkle(side*(205+205*u),y+9*sn(v*tau+2)*u,depth+6*sn(22*v+u*6));
        return mix(inner,outer,S(0,.44f,u));
    }
    Frame hand(float d)const{
        V centre=wrinkle(d*359,82,0);
        float angle=d*.96f*squeeze+.11f*sn(d*2+f*.13f);
        return scale(pose(centre,0,angle,.04f),d,1,1);
    }
};
void shirt(Stage&s,const Wash&r){
    s.grid(127,102,SILK,[&](float i,float j){return Point(r.panel(i,j),cobalt,i,j);});
    for(float d:{-1.f,1.f}){
        s.grid(51,38,SILK,[&](float u,float v){
            float x=d>0?.82f+.18f*u:.18f*(1-u);
            return Point(r.sleeve(d,u,v),cobalt,x,v*.31f);
        });
        for(float i:{.88f,.91f,.99f})s.tube(17,5,CLOTH,sky,[&](float v){return r.sleeve(d,i,v,2);},2.1f);
        s.tube(26,5,CLOTH,navy,[&](float v){return r.sleeve(d,0,v,2);},2.68f);
    }
    // Turned neckline with a double topstitch and a rolled wet hem.
    for(float j:{.005f,.031f}){
        s.tube(67,7,CLOTH,navy,[&](float u){return r.panel(u,j,2);},2.7f);
        s.tube(67,5,CLOTH,sky,[&](float u){return r.panel(u,j+.011f,3);},1.14f);
    }
    s.tube(95,6,CLOTH,navy,[&](float u){return r.panel(u,.986f,2);},2.07f);
    s.tube(25,5,CLOTH,navy,[&](float u){return r.panel(.499f,.02f+.243f*u,2);},2.73f);
    for(int i=1;i<=3;i++){
        V p=r.panel(.497f,.029f+.057f*i,5);
        s.egg(p,{4.7f,4.7f,3.3f},milk,METAL,12,7);
    }
    for(int k=0;k<146;k++){
        float start=18+51*noise(k,10),age=r.f-start;
        if(age<0||age>14)continue;
        float u=.05f+.9f*noise(k,33);
        V a=Wash(start).panel(u,.995f);
        float splash=window(0,2,8,17,age);
        V p=a+V(randpm(k,26)*5*age,-6.8f*sq(age)+9*age,3*age*randpm(k,22));
        float size=(2+3.2f*noise(k))*splash;
        s.egg(p,{size,size*(1.6f+age*.18f),size},sky,GLASS,8,6);
    }
}
void grip(Stage&s,const Wash&r,float d){
    Frame base=r.hand(d);
    V wrist=base(72,1,-34),shoulder=r.head+V(171*d,-206,-24);
    V elbow=hinge(shoulder,wrist,V(.81f*d,-1,-.21f),285,268);
    s.egg(shoulder,{79,73,76},scarlet,CLOTH);
    limb(s,shoulder,elbow,62,scarlet,CLOTH,{{1.06,1.06},{1.21,1.24},{1.08,1.16},{.93,.95},{.81,.78}});
    for(float v:{.71f,.79f,.85f})spool(s,mix(shoulder,elbow,v),mix(shoulder,elbow,v+.05f),63-13*(v-.71f),61-13*(v-.71f),v>.77f?lemon:milk,CLOTH,22);
    s.egg(wrist,{35,33,35},shell,FACE);
    limb(s,elbow,wrist,49,shell,FACE,{{.91,.91},{1.02,1.04},{.97,.91},{.73,.69},{.62,.61}});
    s.egg(elbow,{42,46,42},shell,FACE,20,10);
    Local t(s,base);
    s.egg({16,4,-28},{69,51,25},shell,FACE,30,19);
    for(int j=0;j<4;++j){
        float x=-28+j*19.f;
        float len=1-.06f*abs(j-1);
        V p=V(x+6,30*len,-23),a(x+3,67*len,-8),b(x,37*len,34),end(x-1,10-4*sn(j),21);
        wire(s,p,a,b,end,[&](float u){return 12.4f-u*3.7f;},shell,FACE,16,8);
        s.egg(end,{9.2f,10,9},shell,FACE);
        s.egg(end+V(0,4,8),{5.9f,8,2.1f},peach,FACE,12,8,pose({},0,.12f));
        for(float q:{.55f,.70f}){
            V p1=cubic(p,a,b,end,q)+Z*9;
            s.stick(p1-X*6,p1+X*6,.75f,peach,LIPS,5);
        }
    }
    V tip(-17,-7,34);
    wire(s,V(61,-15,-24),V(67,-73,7),V(-6,-43,51),tip,[&](float u){return 23-10*u;},shell,FACE,22,14);
    s.egg(tip,{12,14,14},shell,FACE);
    s.egg(tip+V(2,-3,11),{9,10,3},peach,LIPS,15,8);
    for(int i=0;i<3;i++)hoop(s,{77+i*6.f,1,-34},Y*36,Z*37,2.1f,i?lemon:scarlet,METAL);
}
void woman(Stage&s,const Wash&r){
    Player p{s};p.skin=shell;p.brow=auburn;p.rouge=scarlet;p.flush=peach;p.iris=navy;
    p.skull=pose(r.head,.19f+.27f*sn(r.f*.09f),.22f+.16f*r.squeeze,.11f*sn(r.f*.081f));
    p.root=r.head+V(0,-202,-23);p.gaze=r.panel(.47f,.33f);p.smile=.25f+.71f*r.release;
    p.open=.9f-.33f*r.squeeze;p.blink=window(32,39,49,54,r.f)+window(83,86,86,90,r.f);
    p.frown=r.squeeze;p.arch=.64f*g(r.f,77,11);
    p.age=.32f;p.wide=.16f;p.light=true;
    p.neck();
    {
        Local t(s,p.skull);p.head();
        auto kerchief=[&](float u,float v){
            float a=tau*u,b=mix(-.28f+.72f*cs(a),1.571f,v);
            return V(94*sn(a)*cs(b),17+105*sn(b),99*cs(a)*cs(b)-17);
        };
        s.egg({0,16,-38},{83,94,92},auburn,HAIR,30,18);
        s.grid(82,27,CLOTH,[&](float u,float v){
            float k=cs(157*u+17*v)*cs(52*v);
            V c=v<.12f?lemon:k>.62f?milk:scarlet;
            return Point(kerchief(u,v),c,u*531,v*139);
        },true);
        for(float d:{-1.f,1.f}){
            s.egg({d*53,55,49},{31,18,17},auburn,HAIR,23,14,pose({},0,.1f,.43f*d));
            hoop(s,{d*77,-36,1},X*13,Y*18,3,lemon,METAL,18,7);
        }
        for(int j=0;j<2;j++)s.egg({-80-j*23.f,66+24.f*j,18},{38,19,32},scarlet,CLOTH,20,9,pose({},0,0,.65f*j));
    }
    spool(s,p.root-Y*613,p.root-Y*310,201,144,lemon,CLOTH,38);
    s.grid(52,37,CLOTH,[&](float u,float v){
        float a=tau*u;V q=knots<V>(v,{{132,96},{145,115},{187,143},{191,111},{173,92},{66,57}});
        V c=abs(sn(a))>.71f?scarlet:lemon;
        if(v>.83f+.026f*sn(19*a))c=milk;
        if(v>.887f+.026f*sn(19*a))c=peach;
        if(abs(cs(63*u))>.916f)c=mix(c,milk,.34f);
        return Point(p.root+V(q.x*sn(a),380*v-335,q.y*cs(a)),c,u*839,v*380);
    },true);
    for(float d:{-1.f,1.f}){
        
        grip(s,r,d);
    }
    for(int j=0;j<4;j++)s.egg(p.root+V(0,-112-60*j,145-6*j),{9,9,5},scarlet,CLOTH,10,6);
}
void terrace(Stage&s,const Wash&r){
    s.grid(49,39,WALL,[](float u,float v){
        float grainy=grain(12*u,20*v);
        V c=mix(milk,sky,S(.44f,.79f,v)*(.85f+.21f*grainy));
        c=mix(c,milk,.57f*S(.03f,.46f,grainy)*S(.48f,.63f,v));
        return Point(V(6370*(u-.5f),3740*(v-.5f),-3200),c,u*6370,v*3740);
    });
    for(int j=-8;j<9;j++){
        float x=j*336;
        V p(x,-603+361*noise(j,51),-1980+251*randpm(j,66));
        V c=mix(peach,lemon,.11f+.71f*noise(j,6));
        box(s,p-Y*379,{158,371,198},c,WALL);
        s.grid(5,4,WALL,c,330,93,[&](float i,float j){float y=112*j-11;return p+V((i-.5f)*320*(1-j),y,199);});
        for(float d:{-1.f,1.f})quad(s,p+d*X*86+Y*37,V(89,-56*d,0),Z*214,auburn,WALL);
        if(j%2)box(s,p+V(87,69,12),{24,77,23},peach,WALL);
        for(float i:{-1.f,0.f,1.f}){
            box(s,p+V(87*i,-113,202),{21,44,4},navy,WALL);
            box(s,p+V(87*i,-113,209),{2,44,3},milk,WALL);
            box(s,p+V(87*i,-113,209),{21,3,3},milk,WALL);
            box(s,p+V(87*i,-162,209),{26,5,7},milk,WALL);
        }
    }
    for(int i=0;i<2;++i){
        float z=-921-379*i;
        auto rope=[&](float t){return V(4200*t-2070,156+sin(t*pi)*-136+(i?211:0)+321*t,z);};
        s.tube(42,5,WALL,auburn,rope,3.8f);
        for(int j=0;j<16;++j){
            float t=.026f+j*.058f,p=.04f+.009f*noise(j,i);
            V c=(j+2*i)%4==0?lemon:(i?sky:milk);
            float span=161+112*noise(j,i);
            s.grid(11,12,WALL,[&](float u,float v){
                V a=rope(t+p*u);float wave=sn(8*u+.059f*r.f-4*v);
                a+=V(33*sq(v),-span*v+21*wave*sq(v),37*wave+32*v);
                return Point(a,c*(.92f+.081f*wave),u*200,v*220);
            });
            for(float d:{.05f,.95f})box(s,rope(t+d*p),{5,23,6},peach,WALL);
        }
    }
}
void draw(Stage&s){
    float f=s.t*143;Wash r(f);
    s.cam=View(s.W,s.H,{128-194*s.t,-97+33*sn(pi*s.t),1510},{-15,22+39*r.squeeze,-63},1.27f+.16f*r.squeeze);
    s.shadows(936,{-708,1414,684},{0,0,0},1.23f);
    s.def=milk;
    terrace(s,r);woman(s,r);shirt(s,r);
    static Run simulation;
    vector<V> stain=simulation.solution(f,s.control);
    V key=unit(V(-.51f,.87f,.33f));
    s.develop([&](Surface p,int x,int y){
        V n=p.n,c=p.c;
        float nv=dot(n,p.view),l=dot(n,key);
        if(p.mat==WALL)return mix(c,milk,.24f+.10f*grain(p.u*.036f,p.v*.022f));
        if(p.mat==GLINT)return milk;
        float light=pos(l)*s.visibility(p.p+n*1.7f,2.1f);
        if(p.mat==SILK){
            V a=sample(stain,Run::w,Run::h,p.u*250,p.v*188);
            float texture=grain(p.u*27,p.v*23)+.43f*grain(p.u*92,p.v*69);
            c=mix(cobalt,indigo,S(.58f,1.65f,a.x));
            c=mix(c,mix(rgb(0x78cee1),milk,.45f+.23f*texture),S(.98f,.13f,a.x));
            c=mix(c,rgb(0x0a0d42),min(1.f,a.z+.12f*S(1.2f,1.8f,a.x)));
            c+=V(15,29,36)*(texture*.59f+.66f*a.y);
            return c*(.71f+.25f*light+.12f*nv)+V(31,53,73)*light;
        }
        if(p.mat==GLASS)return p.c+milk*(.21f+.52f*pow4(nv));
        float wet=.56f+.36f*light+.16f*nv+.064f*n.y;
        if(p.mat==EYE)wet=1.04f;
        return mix(navy,c,wet)+V(33,31,9)*pow4(1-nv);
    });
    auto soft=s.blur(s.color,max(1,s.w/374),1);auto old=s.color;
    for(int y=0;y<s.h;++y)for(int x=0;x<s.w;++x){
        int i=x+y*s.w;
        float u=x*1024.f/s.w,v=y*1024.f/s.w;
        float rag=grain(.46f*u,.39f*v),press=grain(.151f*u,.132f*v);
        V c=sample(s,old,x+rag*.73f,y+press*.76f);
        float edge=abs(luma(c-soft[i]));
        c=mix(c,soft[i],.15f+.07f*press);
        c+=V(9,9,10)*(rag+.41f*press+.86f*randpm(x,y)-.041f*edge);
        s.color[i]=mix(c,milk,.031f+.012f*grain(u*.031f,v*.029f));
    }
}
}
