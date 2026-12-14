#pragma once
#include "loom.hpp"
namespace fold {
constexpr float STEP=1.43f,INCL=.122f,STRIDE=11.f;
constexpr int LAST=6;
constexpr float start=10, strike=start+LAST*STRIDE, leap=strike+5, catchAt=116;
constexpr V ruby=rgb(0xef3426),peach=rgb(0xfff3cf),ink=rgb(0x17213c),indigo=rgb(0x153968),turq=rgb(0x15a999),gold=rgb(0xffb22d);
constexpr float arrive(int i){return start+i*STRIDE;}
float heel(float t){return (t-start)*STEP/STRIDE;}

// One connected waterbomb sheet. A crease is indexed once by both incident triangles.
// Load a preferred signed pleat, then project the shared mountain, valley and hem lengths.
struct Sheet{
    static constexpr int begin=-8,end=2*LAST+1,N=end-begin+1,L=7,K=2*L+1,count=(N+1)*K+N*L;
    struct Edge{int i,j;float d;};struct Panel{int i,j,k;};
    vector<Edge> e;vector<Panel> f;
    V p[count]{},rest[count]{};
    float fr;
    static constexpr int row(int i,int k){return (i-begin)*K+k;}
    static constexpr int cen(int i,int k){return (N+1)*K+(i-begin)*L+k;}
    void edge(int a,int b,float d=1){e.push_back({a,b,d});}
    void panel(int a,int b,int c){f.push_back({a,b,c});}
    float slope(float x)const{return INCL*x;}
    float wave(float i,float z)const{
        float dt=fr-start-STRIDE*i-0.06f*abs(z);
        return -.20f*g(dt,1.3f,3.6f)+(.18f+.58f*g(i,6,.68f))*g(dt,6,4.9f)-.13f*g(dt,11,4.5f);
    }
    float flip(float i,float z)const{
        float dt=fr-start-STRIDE*i-0.06f*abs(z);
        return 1-2*window(-3,6,12,22,dt)*S(-1,12,fr);
    }
    Sheet(float t):fr(t){
        constexpr float r=.39f,q=.920815f,dx=2.f/(1+r*r),hp=.5f*r*(1+dx);
        auto profile=[&](float x,float z){return r*flip(.5f*x,z);};
        auto Xat=[&](int i){
            float adv=0,home=(t-start)/STRIDE*2.f;
            for(int j=begin;j<end;j++){
                float dr=2/(1+sq(profile(j+.5f,0)))-dx;
                adv+=dr*((j<i?1.f:0.f)-lin(j,j+1,home));
            }
            return dx*i+adv;
        };
        for(int i=begin;i<=end+1;i++){
            int off=(i&1);float sign=off?-1:1;
            for(int k=0;k<K;k++){
                float z=k-L;
                int n=row(i,k);
                bool isA=(k&1)==off;
                float h=sign*(isA?hp-r:hp-r*dx),pitch=isA?1:dx-1;
                float pulse=flip(.5f*i-.25f,z);
                p[n]={Xat(i)-pitch,wave(.5f*i-.25f,z)+h*pulse-.025f*abs(z),z*sqrt(1-sq(r*pulse))};
                if(k)edge(n-1,n);
                if(i<=end&&isA)edge(n,row(i+1,k),2.f);
            }
            if(i>end)continue;
            for(int k=0;k<L-off;k++){
                int n=cen(i,k),h=row(i,2*k+off),j=row(i+1,2*k+off);
                float z=2*k+1+off-L;
                p[n]={Xat(i),wave(.5f*i,z)+sign*hp*flip(.5f*i,z)-.025f*abs(z),z*sqrt(1-sq(profile(i,z)))};
                for(int x:{h,j}){
                    edge(n,x,1.41421356f);edge(n,x+1);edge(n,x+2,1.41421356f);
                }
                panel(n,h,h+1);panel(n,h+1,h+2);panel(n,h+2,j+2);
                panel(n,j+2,j+1);panel(n,j+1,j);panel(n,j,h);
            }
        }
        static vector<std::array<V,count>> frames;
        int f=int(t+.5f);
        if(f>int(frames.size())){
            Sheet past(f-1);
        }
        if(f==int(frames.size())){
            for(int k=0;k<count;k++)rest[k]=p[k];
            if(f)for(int k=0;k<count;k++)p[k]=frames.back()[k];
            for(int iter=0;iter<(f?212:540);iter++){
                float l=(f?.032f:.018f)*S(f?68:90,1,float(iter));
                if(l)for(int k=0;k<count;k++)p[k]=mix(p[k],rest[k],l);
                for(int a=0;a<int(e.size());a++){
                    auto [i,j,d]=e[(iter&1)?int(e.size())-1-a:a];
                    V diff=p[j]-p[i];diff*=.56f*(1-d/len(diff));p[i]+=diff;p[j]-=diff;
                }
            }
            frames.emplace_back();for(int k=0;k<count;k++)frames.back()[k]=p[k];
        }
        for(int k=0;k<count;k++)p[k]=frames[f][k];
        // A short shutter on the solve damps local chatter, then restore each edge.
        if(f>1){
            for(int k=0;k<count;k++)p[k]=.55f*p[k]+.32f*frames[f-1][k]+.13f*frames[f-2][k];
            for(int j=0;j<18;j++)for(auto [i,k,d]:e){
                V diff=p[k]-p[i];diff*=.5f*(1-d/len(diff));p[i]+=diff;p[k]-=diff;
            }
        }
        if(getenv("PROOF")){
            float err=0,mean=0;
            for(auto [i,j,d]:e){float q=abs(1-len(p[j]-p[i])/d);err=max(err,q);mean+=q;}
            fprintf(stderr,"frame %.1f, mean strain %.6f peak %.6f\n",t,mean/e.size(),err);
        }
        for(auto& a:p){a*=STEP*.5f/dx;a=roll(a,atanf(INCL));}
    }
    V peak(int i)const{return p[cen(2*clamp(i,begin/2,end/2),L/2)];}
    void draw(Stage&s){
        if(s.control){
            // Cubic through the same loaded centres, no transverse or diagonal pleats.
            s.grid(126,54,ROOF,[&](float u,float v){
                float x=mix(begin*.5f-.25f,end*.5f+.25f,u);int i=int(floorf(x));
                auto at=[&](int k){return peak(k)+V(1,INCL,0)*(STEP*(k-clamp(k,begin/2,end/2)));};
                V q=spline(at(i-1),at(i),at(i+1),at(i+2),frac(x));
                q.z=(v-.5f)*5.93f;q.y-=sq(q.z)*.058f;
                return Point(q,ruby,u,v);
            });return;
        }
        int k=0;
        for(auto [a,b,c]:f){
            V col=ruby*(1+.04f*randpm(k,91));k++;
            s.face(p[a],p[b],p[c],col,ROOF);
            s.stick(p[b],p[c],.0045f,rgb(0xff9d6c),SEAM,4);
            s.stick(p[a],p[b],.0045f,rgb(0xff9556),SEAM,4);
        }
        for(int side:{0,K-1})for(int i=begin;i<=end;i++){
            int n=side==0?(i&1):K-1-(i&1);V a=p[row(i,n)],b=p[row(i+1,n)];
            s.stick(a,b,.017f,peach,SEAM,6);
        }
    }
};

constexpr V snow=rgb(0xfff5d8),ice=rgb(0xdaf3e5),charcoal=rgb(0x14152f),orange=rgb(0xfd8324),sea=rgb(0x087f9f);
constexpr float finishX=13.35f,wireY=2.16f;
struct Ring{float f,a,b;V c;};
void pleat(Stage&s,V a,V b,std::initializer_list<Ring> profile,int cnt=6,V up=Z){
    auto basis=along(a,b,up);int j=0;V prev[14]{};
    for(auto [f,ry,rz,col]:profile){
        V now[14];for(int k=0;k<cnt;k++){
            float theta=tau*k/cnt;now[k]=mix(a,b,f)+basis.y*(ry*cs(theta))+basis.z*(rz*sn(theta));
        }
        if(j)for(int k=0;k<cnt;k++){
            int h=(k+1)%cnt;
            s.face(prev[k],now[k],now[h],col,FOLD);
            s.face(prev[k],prev[h],now[h],col*.973f,FOLD);
        }
        for(int k=0;k<cnt;k++)prev[k]=now[k];j++;
    }
}
float dent(float t){return 1.05f*S(115,124,t)-.48f*S(124,134,t)+.22f*S(134,143,t);}
V wire(float t,float z){
    float fall=dent(t)*(1-.205f*abs(z));
    return {finishX+.26f*fall*cs((t-120)*.23f),wireY+.023f*z*z-fall,z};
}
struct Dash{
    Stage&s;Sheet& roof;float t,phase,flight,hang,up;
    V p;
    Dash(Stage&s,Sheet& roof):s(s),roof(roof){
        t=s.t;phase=(t-start-1.5f)*pi/STRIDE;flight=S(leap-3,leap+6,t);hang=S(108,119,t);
        up=lin(leap,catchAt,t);
        float x=heel(t)-.155f;
        float y=INCL*x+.898f-.092f*cs(phase*2)+.18f*S(76,81,t)-.16f*g(t,77,1.95f);
        p={x,y,-.03f*sn(phase)};
        if(t>=leap){
            p.x=mix(heel(leap)-.155f,finishX-.15f,up);
            p.y=mix(2.21f,wireY+.1f,up)+2.49f*(4*up*(1-up));
            p.z=.045f*sn(up*tau);
        }
        if(t>=catchAt)p=wire(t,0)+V(-.15f,.10f);
    }
    void head(Frame body){
        float look=S(119,139,t),brake=g(t,118,5);
        V pivot=body(.025f,.585f,.01f);
        Frame face=pose(pivot,-.21f-.26f*sn(.065f*t)-.67f*look,.055f*sn(t*.39f),.12f*sn(t*.16f)-.28f*hang-.33f*brake+.36f*look+.22f*flight-.27f*S(97,110,t));
        Local origin(s,face);
        // Separate folds for brow, temple, cheek and muzzle.
        V top(-.025f,.295f),fore(.23f,.164f),snout(.527f,-.033f),chin(.245f,-.206f),jaw(-.075f,-.227f),rear(-.286f,.034f);
        for(float side:{-1.f,1.f}){
            auto q=[&](float x,float y,float z){return V(x,y,z*side);};
            V ear=q(-.147f,.161f,.202f),ridge=q(.099f,.162f,.215f),brow=q(.21f,.087f,.189f),low=q(.228f,-.025f,.196f),cheek=q(-.071f,-.018f,.326f),flap=q(-.275f,-.116f,.376f),jowl=q(.032f,-.182f,.214f),lip=q(.388f,-.112f,.101f);
            auto tri=[&](V a,V b,V d,V c){s.face(a,b,d,c,FOLD);};
            tri(top,ridge,fore,snow);tri(fore,brow,ridge,ice);tri(fore,brow,snout,snow);
            tri(top,ear,ridge,snow);tri(top,ear,rear,ice);tri(ear,ridge,cheek,ice);tri(ear,rear,flap,snow);
            tri(ear,cheek,flap,snow);tri(ridge,cheek,brow,snow);tri(brow,cheek,low,snow);
            tri(low,brow,snout,peach);tri(low,snout,lip,snow);tri(low,lip,jowl,peach);
            tri(low,cheek,flap,peach);tri(low,jowl,flap,ice);tri(rear,flap,jaw,peach);tri(jowl,jaw,flap,peach);
            tri(jowl,jaw,chin,ice);tri(jowl,lip,chin,snow);tri(chin,snout,lip,ice);
            float wind=-.04f*sn(t*.58f+side)+.12f*flight-.33f*brake;
            V tip=q(-.235f+wind,.602f-.13f*brake,.305f+side*.019f),root=q(-.216f,.12f,.188f),point=q(.085f,.166f,.169f),rim=q(-.054f,.134f,.289f);
            tri(root,tip,point,ice);tri(root,tip,rim,orange);tri(rim,tip,point,snow);tri(root,point,rim,snow);
            V c=(point+tip+rim)/3.f+q(.005f,0,.005f);
            tri(mix(c,point,.72f),mix(c,tip,.77f),mix(c,rim,.77f),rgb(0xfb6342));
            tri(tip,mix(tip,point,.153f),mix(tip,rim,.153f)+q(.004f,0,.005f),ink);
            V eye=q(.17f,.043f,.222f);
            float open=1-.95f*max({g(t,43,1.7f),g(t,79,1.8f),window(113,117,124,129,t),g(t,138,1.8f)});
            s.egg(eye,{.052f,.068f*open,.029f},charcoal,EYE,10,6,pose({},.42f*side));
            if(open>.3f)s.egg(eye+q(.017f,.019f,.021f),{.012f,.013f*open,.011f},snow,GLINT,7,4);
            V slash=q(.089f,.088f,.249f);
            tri(slash,q(.111f,.134f,.233f),q(.184f,.123f,.208f),orange);
            tri(q(.155f,-.054f,.229f),q(-.124f,-.042f,.322f),q(.068f,-.098f,.253f),ruby);
            tri(q(.075f,-.119f,.25f),q(-.167f,-.073f,.334f),q(.023f,-.131f,.265f),orange);
        }
        pleat(s,{.487f,-.03f},{.555f,-.042f},{{0,0,0,ink},{.34f,.038f,.055f,ink},{1,.001f,.002f,charcoal}},5);
    }
    void tail(Frame body){
        V a=body(-.132f,.104f,-.055f),last[6]={};
        float arc=.22f+.12f*sn(phase-.42f)+.43f*S(96,116,t)-.78f*S(124,143,t);
        V dir=-X;
        for(int i=0;i<=8;i++){
            float u=i*.125f,theta=arc+.51f*sn(phase*.78f-u*3.12f)-.36f*flight+.29f*u;
            dir=roll(-X,-theta);
            if(i)a+=dir*.196f+Z*(.041f*sn(phase*.5f-u*tau));
            float radius=.054f+.226f*sn(powf(u,1.13f)*pi);if(i==8)radius=.002f;
            V n=unit(cross(dir,Z)),next[6];
            for(int k=0;k<6;k++)next[k]=a+radius*(cs(tau*k/6)*n+.72f*sn(tau*k/6)*Z);
            if(i)for(int k=0;k<6;k++){
                int j=(k+1)%6;
                V c=i>5?snow:i>4?gold:orange;
                if(k==3)c=peach;
                s.face(last[k],next[k],next[j],c,FOLD);
                s.face(last[k],next[j],last[j],i==6?gold:c*.94f,FOLD);
            }
            for(int k=0;k<6;k++)last[k]=next[k];
        }
    }
    void feet(float side){
        int n=int(floorf((t-start+2)/STRIDE*.5f-(side>0?0:.5f)))*2+(side>0?0:1);
        auto anchor=[&](int i){return roof.peak(i)+V(0,.062f,.068f*side);};
        float u=lin(arrive(n)+3,arrive(n+2)-2,t);
        V foot=mix(anchor(n),anchor(n+2),smooth(u))+Y*(.39f*sn(pi*u))-.18f*sn(tau*u)*X;
        if(n+2>LAST)foot+=V(STEP,STEP*INCL)*smooth(u)*(n+2-LAST);
        V hip=p+V(-.025f,0,.107f*side);
        float swing=flight*(1-hang);
        V airborne=hip+mix(V(-.65f,-.22f,.06f*side),V(-.39f+.18f*side,-.45f,.05f*side),up);
        airborne+=V(.22f*side,.12f*side)*sn(pi*up);
        foot=mix(foot,airborne,flight);
        foot=mix(foot,hip+V(-.55f+.16f*side,-.37f+.13f*cs(.35f*t),side*.09f),hang);
        if(len(foot-hip)>.846f)foot=hip+unit(foot-hip)*.846f;
        V d=unit(foot-hip),b=unit(cross(Z,d));
        float h=sqrt(pos(.421f*.421f-.25f*sq(len(foot-hip))));
        V knee=(hip+foot)*.5f+b*(h*.84f)+Z*(side*.018f);
        pleat(s,hip,knee,{{-.14f,.066f,.08f,ink},{.18f,.154f,.121f,indigo},{.82f,.094f,.095f,indigo},{1.13f,.043f,.042f,ink}},5);
        pleat(s,knee,foot,{{-.12f,.058f,.059f,ink},{.09f,.082f,.068f,ink},{.25f,.084f,.07f,gold},{.79f,.051f,.052f,ink},{1.06f,.041f,.053f,ink}},5);
        float step=sn(pi*u);
        V toe=foot+roll(X*.201f,-.97f*step+.15f-.73f*swing-.39f*hang);
        pleat(s,foot,toe,{{-.29f,.01f,.006f,ink},{0,.068f,.068f,ice},{.59f,.057f,.067f,snow},{1,.012f,.023f,snow}},6);
    }
    void arm(float side,Frame body){
        V shoulder=body(0,.382f,.177f*side);
        float pend=side*sn(phase+.34f);
        V wrist=p+V(.257f+.42f*pend,.199f+.135f*pend+.024f*cs(phase),side*.249f);
        wrist=mix(wrist,shoulder+V(.589f,.086f-.31f*up,.29f*side),flight);
        wrist=mix(wrist,wire(t,side*.28f)+V(.45f,-.385f+.16f*sn(t*.39f),.023f*side),hang);
        V dir=unit(wrist-shoulder);
        if(len(wrist-shoulder)>.69f)wrist=shoulder+.69f*dir;
        V elbow=(shoulder+wrist)*.5f+unit(cross(dir,Z))*sqrt(pos(.34f*.34f-.25f*sq(len(wrist-shoulder))))+.062f*side*Z;
        pleat(s,shoulder,elbow,{{-.19f,.029f,.025f,sea},{.15f,.117f,.126f,sea},{1.09f,.133f,.111f,indigo}},5);
        pleat(s,elbow,wrist,{{-.15f,.125f,.103f,sea},{.43f,.14f,.12f,sea},{.55f,.144f,.128f,gold},{.59f,.07f,.069f,ink},{1,.046f,.055f,ink}},5);
        V hand=wrist+unit(wrist-elbow)*.145f;
        pleat(s,wrist,hand,{{-.17f,.045f,.04f,snow},{.4f,.065f,.068f,snow},{1,.01f,.025f,peach}},5);
    }
    void draw(){
        float rollAngle=-.395f+.091f*cs(phase*2)+.29f*flight-.37f*S(90,109,t)-.676f*hang+.153f*sn(t*.34f)*hang+.225f*S(127,142,t);
        Frame body=pose(p,-.045f+.163f*sn(phase)*(1-flight),-.042f*sn(phase),rollAngle);
        tail(body);
        for(float i:{-1.f,1.f})feet(i);
        pleat(s,body(0,-.142f),body(0,.519f),{{0,.118f,.144f,indigo},{.09f,.234f,.248f,sea},{.48f,.149f,.187f,indigo},{.78f,.194f,.211f,sea},{1,.114f,.119f,indigo}},8);
        pleat(s,body(0,.025f),body(0,.113f),{{0,.212f,.241f,gold},{.3f,.215f,.241f,gold},{1,.202f,.229f,orange}},8);
        for(float i:{-1.f,1.f})arm(i,body);
        {Local orig(s,body);
            s.beam({.15f,.429f,-.137f},{.105f,.102f,.212f},.039f,.021f,orange,FOLD,X);
            Local pack(s,pose({-.176f,.242f,.19f},.23f,0,.21f));
            s.box({},{.224f,.143f,.089f},rgb(0xe88a33),FOLD);
            s.box({.006f,.016f,.092f},{.179f,.099f,.009f},snow,FOLD);
            s.face({-.174f,.115f,.11f},{0,-.017f,.119f},{.183f,.115f,.11f},peach,FOLD);
            s.egg({0,-.005f,.118f},{.043f,.043f,.009f},ruby,MATTE,9,5);
        }
        pleat(s,body(0,.417f),body(0,.532f),{{0,.205f,.211f,turq},{.29f,.24f,.226f,turq},{1,.205f,.211f,rgb(0x11c7bc)}},8);
        V scarf=body(-.153f,.475f,-.099f);
        for(int j=0;j<2;j++){
            s.grid(12,2,CLOTH,[&](float u,float v){
                float theta=.298f*t-5*u+j*.68f;
                return Point(scarf+V(-u*(1.19f+.29f*j),.081f*sn(theta)+u*(.29f+.28f*j-.37f*flight)+.127f*(v-.5f),.061f*cs(theta)+.03f*abs(2*v-1)),u>.85f?gold:turq,u,v);
            });
        }
        head(body);
    }
};
void wash(Stage&s){
    float t=s.t;
    s.tube(40,7,LINE,ink,[&](float u){return wire(t,9.6f*(u-.5f));},.016f,Y);
    for(int sign:{-1,1}){
        V p=wire(t,4.8f*sign);
        s.stick(p-7*Y,p+.289f*Y,.067f,ink,WOOD,10);s.egg(p+.29f*Y,{.098f,.143f,.098f},gold,MATTE,8,5);
    }
    for(int j=-3;j<=3;j++){
        float width=j==0?1.46f:1.09f,z=j*1.277f;
        V color=j==0?snow:((j+3)%2?turq:indigo);
        auto point=[&](float u,float v){
            float k=z+(u-.5f)*width;
            float lag=dent(t-6*v);
            float ph=sin(15*u+.16f*t+j+.39f*v);
            return wire(t,k)+V((.067f*ph-.14f*sn(.2f*t+v+j))*v+.32f*(lag-dent(t))-.16f*v,-v*(1.17f+.22f*noise(j)+.053f*ph)+.215f*(dent(t)-lag),v*(.042f*cs(t*.21f+j)+.03f*ph));
        };
        s.grid(36,16,LINEN,[&](float u,float v){return Point(point(u,v),color,u,v);});
        for(float u:{.11f,.89f}){
            V q=point(u,0);s.beam(q+Y*.095f,q-Y*.088f,.018f,.024f,gold,WOOD);s.stick(q-X*.039f,q+X*.039f,.021f,ruby,MATTE,6);
        }
    }
}
void town(Stage&s){
    // The city falls away in three ranks, with projecting rafters and curling tiled ridge caps.
    V tile=rgb(0x16667a),timber=rgb(0x642b30),wall=rgb(0xf8c988),pine=rgb(0x285263);
    auto eave=[&](float width,float depth,float rise,V c,int detail){
        for(float side:{-1.f,1.f}){
            auto at=[&](float u,float v){float k=2*u-1;return V(k*(width-.26f*depth*v),rise*(.052f+v*v)+.22f*power4(k)*(1-.59f*v),side*depth*(1-v));};
            s.grid(10,5,ARCH,[&](float u,float v){return Point(at(u,v),c,u*width*4,v);});
            int n=detail?13:8;
            for(int j=0;j<n;j++)s.beam(at(float(j)/n,0),at(float(j+1)/n,0),.067f,.054f,timber,WALL);
            if(detail)for(int j=0;j<32;j++){
                float u=(j+.5f)/32;s.tube(5,4,WALL,c*1.24f,[&](float v){return at(u,v)+.021f*Y;},.027f,X);
            }
            s.face(at(0,0),at(0,1),at(0,0)*V(1,1,-1),wall,WALL);
            s.face(at(1,0),at(1,1),at(1,0)*V(1,1,-1),wall,WALL);
        }
        s.stick({-width+.18f,rise+.08f},{width-.18f,rise+.08f},.085f,ink,WALL,6);
    };
    for(int layer=0;layer<3;layer++)for(int j=-5;j<=8;j++){
        float x=j*5.12f+layer*1.7f;
        float z=-6.f-7*layer-1.2f*noise(layer,j);
        float h=-1.46f+1.13f*randpm(j,layer)+.116f*x+layer*.79f;
        if(layer==0&&j==1)h-=.71f;
        Local l(s,pose({x,h,z},.06f*randpm(j,42)));
        V c=mix(tile,pine,noise(j,layer));
        s.box({0,-4.36f,0},{2.35f,4.43f,1.75f},wall,WALL);
        eave(2.7f,2.19f,1.07f,c,layer==0);
        for(int k=0;k<(layer?1:3);k++){
            float y=-.84f-1.827f*k;
            s.box({0,y,1.81f},{2.34f,.625f,.068f},rgb(0xa94d25),WALL);
            for(int n=0;n<8;n++){
                float px=(n-3.5f)*.576f;
                V lamp=noise(j*3+k,n,layer)>.3f?rgb(0xffcb71):rgb(0x8d5447);
                s.box({px,y,1.89f},{.244f,.538f,.041f},lamp,LAMP);
                if(!layer)s.box({px,y,1.94f},{.017f,.538f,.023f},timber,WALL);
            }
            for(int n=-1;n<=1;n++)s.box({0,y+.277f*n,1.956f},{2.3f,.016f,.024f},timber,WALL);
            if(layer==0){
                s.box({0,y-.576f,2.112f},{2.42f,.063f,.294f},pine,WALL);
                s.box({0,y-.189f,2.278f},{2.42f,.028f,.064f},timber,WALL);
                for(int n=0;n<=20;n++)s.box({(n-10)*.224f,y-.362f,2.278f},{.025f,.196f,.034f},timber,WALL);
            }
        }
        for(int k:{-1,1})s.box({2.28f*k,-3,1.91f},{.075f,3.12f,.111f},timber,WALL);
        if(!layer)for(float side:{-1.f,1.f}){
            V p{side*1.82f,-.51f,2.28f};
            s.egg(p,{.211f,.299f,.211f},rgb(0xff4526),LAMP,10,7);
            s.stick(p-.328f*Y,p+.48f*Y,.085f,ink,WALL,8);
        }
    }
    for(int j:{-1,0,1,2}){
        Local pagoda(s,pose({j*19.f+6.f,.32f,-17.f-4.f*noise(j)},.58f));
        for(int k=0;k<5;k++){
            float sz=2.99f-k*.344f;
            Local tier(s,pose({0,1.49f*k,0}));
            s.box({0,-.64f,0},{sz*.68f,.928f,sz*.68f},timber,WALL);
            int n=7;
            for(int i=-n;i<=n;i++){
                s.box({sz*.61f*i/n,-.49f,sz*.683f},{sz*.028f,.417f,.024f},wall,LAMP);
                s.box({sz*.683f,-.49f,sz*.61f*i/n},{.024f,.417f,sz*.028f},wall,LAMP);
            }
            eave(sz,sz,.94f,pine,0);
        }
        s.stick(V(0,6),V(0,9),.073f,timber,WALL,6);
        for(int i=0;i<7;i++)s.egg({0,7.f+.24f*i,0},{.29f-.032f*i,.067f,.29f-.032f*i},gold,WALL,7,3);
    }
    for(int j=0;j<9;j++){
        float t=s.t,theta=.153f*t+1.7f*j;
        V c=V(-11.f+j*3.04f+.031f*t,4.27f+randpm(33,j)*1.17f+.08f*cs(theta),-8.f-j*.77f);
        Local bird(s,pose(c,.37f+.16f*sn(theta),.14f*sn(theta),.06f*sn(theta)));
        for(float k:{-1.f,1.f}){
            V tip{-.198f,.534f*sn(theta),k*.55f};
            s.face({.21f,.04f},{-.13f,-.052f},tip,peach,WALL);
            s.face({-.13f,-.052f},{-.39f,.213f},tip,ice,WALL);
        }
        s.face({.04f,.02f},{.202f,.38f},{.16f,-.005f},snow,WALL);
        s.face({.18f,.38f},{.38f,.292f},{.193f,.286f},gold,WALL);
    }
}

void run(Stage&s){
    Sheet roof(min(94.f,roundf(s.t)));Dash fox(s,roof);
    float t=s.t,pan=S(0,62,t),lift=S(63,87,t),land=S(89,129,t),end=S(123,143,t);
    V target=fox.p+V(.28f,.084f,0);
    target.y=mix(.912f+heel(t)*INCL,fox.p.y+.154f,S(69,88,t))-.41f*lift+.38f*land;
    V eye=target+V(2.66f-4.51f*pan+4.94f*lift-.27f*land,2.26f+.52f*pan-4.01f*lift+2.1f*land,5.14f+.35f*pan-.26f*lift-.95f*end);
    s.cam=View(s.W,s.H,eye,target,.99f+.116f*pan-.09f*lift+.02f*land,roll(Y,-.051f+.096f*pan-.218f*lift+.196f*land));
    s.shadows(1344,target+V(-6,9,3),target,1.61f);
    roof.draw(s);wash(s);fox.draw();town(s);
    s.develop([&](Surface a,int x,int y){
        auto [p,n,c,v,u,w,m]=a;
        if(m==DUST){
            float cloud=tex(v.x*4,v.y*24)+.31f*tex(v.x*14,v.y*70);
            float sun=rad(v.x-.15f,v.y+.191f);
            V sky=mix(rgb(0xffdfa8),rgb(0xd56156),S(-.1f,.67f,-v.y-.035f*cloud));
            sky+=V(27,33,23)*S(.08f,.52f,cloud)*S(.02f,.3f,-v.y);
            sky+=V(96,84,57)*(g(sun,0,.22f)+3*S(.092f,.085f,sun));
            return sky;
        }
        V k=unit(s.light.f.p-p);
        float d=dot(k,n),o=(m==FOLD||m==CLOTH)?s.soft(p,.016f,.74f):s.visibility(p,.014f);
        if(m==ROOF&&n.y<0)c=peach;
        if(m==LINEN){
            float arc=9.f*u,b=6.f*w;
            float r=rad(saw(arc+floorf(b)*.5f),frac(b)-.1f);
            if(w>.82f||abs(saw(5.f*r))<.155f&&r<.57f)c=mix(c,c.x>148?indigo:ice,.72f);
        }
        if(m==GLINT)return V(350,370,355);
        V out=c*(V(.584f,.536f,.58f)+V(.111f,.16f,.188f)*n.y+V(.612f,.587f,.482f)*(o*pos(d)))+rgb(0xff4229)*(.09f*pos(-d));
        if(m==FOLD||m==CLOTH||m==ROOF){
            out+=V(42,29,12)*(pos(dot(n,unit(V(-.6f,.66f,-.64f))))*power4(1-pos(dot(n,v))));
            if(m==ROOF&&!s.control)out=out*V(1.03f,.98f,1)+V(13,1,6)*S(.36f,.07f,min(min(u,w),1-u-w));
        }
        if(m==ARCH)out+=V(16,22,21)*band(saw(1.54f*u),.05f,.105f);
        if(m==LAMP)out=c*1.082f;
        float depth=dot(s.cam.f.p-p,s.cam.f.z);
        float far=S(7.51f,17.f,depth),haze=S(9.f,30.f,depth);
        if(m==WALL||m==ARCH||m==LAMP){
            out=mix(out,rgb(0xf2bc83),.093f+.332f*far+.46f*haze);
        }
        if(m==LINEN)out+=c*(.174f*pos(-d)+.055f);
        if(m==EYE)out=ink*.63f;
        return out;
    });
    s.finish(len(eye-target),7.9f,.114f,.085f,3.1f,.15f);
}
}
