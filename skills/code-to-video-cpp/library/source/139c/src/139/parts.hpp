#pragma once
#include "bench.hpp"

struct Parts: Board{
    using Board::Board;
    void via(Axis a,float r=.192f){
        if(!visible(a.p,.31f))return;
        // A plated barrel, with a recessed throat below the front copper.
        turn(a,{{r*1.064f,.006f,1,0},{r,.043f,1,.6f},{r*.94f,.052f,.01f,1},
                {r*.615f,.052f,-.21f,1},{r*.533f,.044f,-1,.41f}},gold,{},32);
        // Clip the negative-height barrel against the hole in the top plate.
        V c=a.point(0,.046f,0);
        Screen center=f.project(c);
        float R=.554f*r,u=f.cam.fx*center.q*R*1.26f;
        for(int y=max(0,int(center.y-u));y<=min(f.H-1,int(center.y+u));y++)
            for(int x=max(0,int(center.x-u));x<=min(f.W-1,int(center.x+u));x++){
                V d=f.cam.ray(x+.5f,y+.5f);
                float q=-d.y/(f.cam.eye.y-c.y);
                V p=f.cam.eye+d/q-c;
                float test=len2(p)-R*R;
                Pixel& pix=f.pix[y*f.W+x];
                if(test>0||q<=pix.q)continue;
                V w=V(d.x,0,d.z);
                float b=dot(w,p),aa=len2(w);
                float step=(sqrtf(max(0.f,b*b-test*aa))-b)/aa;
                V hit=p+d*step;
                V n=-norm(V(hit.x,0,hit.z));
                V col=coat(hit+c,n,gold)*(.42f*expf(27.f*hit.y));
                pix={col+hole.body,1.f/(1.f/q+step)};
            }
    }
    void pad(Axis a,float ex,float ez,float height=.09f,V emit={}){
        shadow(a,ex,ez,.386f,.069f);
        shell(a.move(0,.024f,0),ex,ez,.037f,.049f,.014f,gold,{},3);
        shell(a.move(0,.055f,0),ex-.014f,ez-.014f,height,.049f,.039f,solder,emit,5,.022f);
    }
    void pin(Axis base,float pulse){
        V emit=ember*pulse;
        pad(base.move(3.325f,0,0),.414f,.167f,.102f,emit*.69f);
        shadow(base.move(2.908f,0,0),.385f,.089f,.63f,.128f);
        // Form the stamped lead around two tools of different radii.
        struct Edge{float x,h,angle;};
        vector<Edge> path{{2.57f,.616f,0},{2.801f,.616f,0}};
        for(int i=1;i<=11;i++){
            float theta=i*pi*.456f/11;
            path.push_back({2.801f+.188f*sinf(theta),.428f+.188f*cosf(theta),-theta});
        }
        for(int i=11;i>=0;i--){
            float theta=i*pi*.456f/11;
            path.push_back({3.133f-.12f*sinf(theta),.321f-.12f*cosf(theta),-theta});
        }
        path.push_back({3.314f,.201f,0});path.push_back({3.576f,.201f,0});
        for(int i=1;i<=8;i++){
            float theta=i*pi*.44f/8;
            path.push_back({3.576f+.038f*sinf(theta),.163f+.038f*cosf(theta),-theta});
        }
        f.mesh(int(path.size())-1,20,[&](float u,float v){
            auto edge=path[int(u*(path.size()-1)+.5f)];
            int i=int(v*20+.5f)%20,k=i/5;
            float theta=(k+i%5*.25f)*.5f*pi;
            float z=(k==0||k==3?.089f:-.089f)+.023f*cosf(theta);
            float y=(k<2?.034f:-.034f)+.022f*sinf(theta);
            V n=Y*cosf(edge.angle)-base.x*sinf(edge.angle);
            V p=base.point(edge.x,edge.h,z)+n*y;
            return finish(p,n*sinf(theta)+base.z*cosf(theta),nickel,emit*(.31f+.45f*u));
        });
        // Concave tin fillets on both sides of the foot and across its toe.
        auto fillet=[&](V origin,V along,V outward,float radius){
            f.mesh(10,10,[&](float u,float v){
                float phi=v*pi*.5f;
                float width=radius*(.963f+.068f*sinf(u*8.834f));
                V n=Y*sinf(phi)+outward*cosf(phi);
                V p=origin+along*u+Y*(width*(1.f-sinf(phi)))+outward*(width*(1.f-cosf(phi)));
                return finish(p,n,solder,emit*.561f);
            });
        };
        for(int side:{-1,1})fillet(base.point(3.096f,.15f,side*.109f),base.x*.487f,base.z*side,.042f);
        fillet(base.point(3.607f,.145f,-.116f),base.z*.232f,base.x,.043f);
    }
    void footprint(Axis a,float x,float z,float l){
        for(int i:{-1,1})for(int j:{-1,1}){
            V c=ivory*.91f;
            auto print=[&](V p,V d,V e){
                f.quad({p-d-e,c},{p+d-e,c},{p+d+e,c},{p-d+e,c});
            };
            print(a.point(i*(x-l*.5f),.037f,j*z),a.x*(l*.5f),a.z*.047f);
            print(a.point(i*x,.037f,j*(z-l*.5f)),a.z*(l*.5f),a.x*.047f);
        }
    }
    // Powdered marking compound sits only a few microns proud of the mould.
    void laser(Axis axis,const char* code,float height,V colour){
        int count=0;while(code[count])count++;
        auto run=[&](int i,vector<std::pair<float,float>> p){
            float w=.054f*height;
            auto loc=[&](int j){return axis.point((.837f*(i-.5f*count)+p[j].first)*height,0,(p[j].second-.5f)*height);};
            for(int j=0;j<p.size();j++){
                V q=loc(j);
                f.mesh(10,1,[&](float u,float v){
                    return RayVertex{q+(X*cosf(u*tau)+Z*sinf(u*tau))*(v*w),colour};
                });
                if(!j)continue;
                V a=loc(j-1),b=q,d=norm(cross(b-a,Y))*w;
                f.mesh(1,6,[&](float u,float v){
                    V point=mix(a,b,u)+d*cosf(pi*v)+Y*(.004f*sinf(pi*v));
                    return RayVertex{point,colour*(.78f+.22f*sinf(pi*v))};
                });
            }
        };
        for(int i=0;i<count;i++){
            char c=code[i];
            if(c=='Q'||c=='0'){
                vector<std::pair<float,float>> ring;
                for(int j=0;j<=32;j++){
                    float a=tau*j/32.f;
                    float x=cosf(a),y=sinf(a);
                    ring.push_back({.314f+.296f*copysignf(powf(abs(x),.667f),x),.5f+.491f*copysignf(powf(abs(y),.667f),y)});
                }
                run(i,ring);
                if(c=='Q')run(i,{{.359f,.246f},{.676f,-.045f}});
            }else if(c=='F'){
                run(i,{{0,0},{0,1},{.61f,1}});run(i,{{0,.55f},{.47f,.55f}});
            }else if(c=='1'){
                run(i,{{.12f,.811f},{.351f,1},{.351f,0}});run(i,{{.094f,0},{.607f,0}});
            }else if(c=='2'){
                run(i,{{0,.81f},{.04f,.909f},{.174f,.98f},{.42f,.98f},{.56f,.889f},{.6f,.739f},{.544f,.61f},{0,.061f},{0,0},{.62f,0}});
            }else if(c=='4'){
                run(i,{{.456f,0},{.456f,1},{0,.298f},{.633f,.298f}});
            }else if(c=='6'){
                run(i,{{.555f,.925f},{.396f,.992f},{.219f,.963f},{.089f,.849f},{.015f,.614f},{.015f,.239f},{.096f,.07f},{.275f,0},{.459f,.026f},{.597f,.165f},{.597f,.395f},{.491f,.536f},{.327f,.583f},{.166f,.561f},{.015f,.432f}});
            }else if(c=='7'){
                run(i,{{0,1},{.627f,1},{.282f,.317f},{.233f,0}});
            }else if(c=='8'){
                vector<std::pair<float,float>> fig;
                for(int j=0;j<=44;j++)fig.push_back({.31f+.305f*sinf(tau*2.f*j/44),.5f+.5f*sinf(tau*j/44)});
                run(i,fig);
            }else if(c=='R'){
                run(i,{{0,0},{0,1},{.44f,1},{.598f,.872f},{.598f,.656f},{.447f,.528f},{0,.528f}});
                run(i,{{.302f,.528f},{.609f,0}});
            }
        }
    }
    void processor(Axis a){
        shadow(a,2.714f,2.714f,.824f,.387f);
        shadow(a.move(.476f,0,-.461f),2.721f,2.783f,.496f,.485f);
        footprint(a,2.967f,2.967f,.407f);
        shell(a.move(0,.163f,0),2.71f,2.71f,.908f,.151f,.072f,molded,{},12,.124f);
        shell(a.move(0,.558f,0),2.719f,2.719f,.081f,.151f,.017f,soot,{},8);
        // Matte sheet with faint mould grain, lit per sample on the large top.
        auto vert=[&](int x,int z){V p=a.point(x*2.45f,1.0721f,z*2.45f);return f.project(p,p);};
        auto top=[&](V p){
            float n=.062f*(n2(64.f*p.x,64.f*p.z)-.5f);
            V c=coat(p,Y,molded)+white*n;
            float d=sqrtf(sq(p.x+2.048f)+sq(p.z+2.045f));
            float r=s(.299f,.273f,d);
            c*=1-r*.42f;
            c+=V(.123f,.121f,.131f)*bell((d-.277f)*93.f)*sat(.5f+1.72f*(p.x+p.z+4.093f));
            return c;
        };
        auto v0=vert(-1,-1),v1=vert(1,-1),v2=vert(1,1),v3=vert(-1,1);
        f.fill(v0,v1,v2,top);f.fill(v0,v2,v3,top);
        laser(a.move(-.341f,1.077f,.54f),"QF40",.576f,V(.49f,.543f,.545f));
        laser(a.move(-.298f,1.077f,-.21f),"60281",.489f,V(.385f,.433f,.446f));
        laser(a.move(-.487f,1.077f,-.889f),"R24 7",.405f,V(.367f,.393f,.408f));
        for(int k=0;k<4;k++)for(int i=0;i<10;i++){
            float move=0;
            if(k==2&&i==7)move=1.89f*bell((t-2.19f)*7.96f);
            if(k==3)move=1.54f*bell((t-2.442f-i*.084f)*11.66f);
            if(k==0)move=max(move,1.23f*bell((t-3.271f-i*.039f)*11.28f));
            if(k==0&&(i==1||i==3||i==6||i==8)){
                int output=i==1?0:i==3?1:i==6?2:3;
                move=max(move,1.48f*bell((t-3.346f-output*.386f)*13.76f));
            }
            pin(a.twist(k*pi*.5f).move(0,0,(i-4.5f)*.5f),move);
        }
        ink(a.move(-3.399f,.042f,-3.025f),"U1",.321f);
    }
    void key(Axis a,float press,float live){
        shadow(a,2.14f,2.14f,.789f,.481f);
        shadow(a.move(.69f,0,-.684f),2.12f,2.12f,.482f,.594f);
        footprint(a,2.357f,2.357f,.829f);
        for(int i:{-1,1})for(int j:{-1,1}){
            Axis leg=a.move(i*2.46f,0,j*1.28f);
            pad(leg,.559f,.339f,.164f);
            shell(leg.move(-i*.217f,.187f,0),.547f,.21f,.175f,.052f,.043f,nickel);
        }
        shell(a.move(0,.091f,0),2.136f,2.136f,.816f,.253f,.102f,soot,{},10);
        shell(a.move(0,.911f,0),2.124f,2.124f,.182f,.306f,.06f,nickel,{},12);
        for(int i:{-1,1})for(int j:{-1,1}){
            Axis stud=a.move(1.713f*i,1.093f,1.713f*j);
            cylinder(stud,.231f,.084f,.034f,soot);
            cylinder(stud.move(0,.078f,0),.153f,.046f,.023f,nickel);
            cylinder(stud.move(0,.126f,0),.073f,.006f,.002f,soot);
        }
        turn(a,{{1.721f,1.087f,1,0},{1.665f,1.127f,.45f,1},{1.547f,1.142f,.31f,1},
                {1.441f,1.232f,1,.4f},{1.39f,1.249f,0,1},{1.327f,1.238f,-.3f,1},
                {1.316f,1.054f,-1,0}},pewter,{},160);
        cylinder(a.move(0,1.094f,0),1.348f,.092f,.036f,hole,{},148);
        Axis lift=a.move(0,1.149f-.537f*press,0);
        cylinder(lift,1.244f,.789f,.097f,crimson,{},148);
        turn(lift,{{1.244f,.725f,1,0},{1.223f,.811f,1,.37f},{1.159f,.871f,.407f,1},
                   {1.052f,.88f,.04f,1},{.883f,.854f,-.17f,1},{.561f,.821f,-.13f,1},{0,.806f,0,1}},crimson,{},148);
        turn(a,{{1.284f,1.159f,1,0},{1.283f,1.197f,1,1},{1.251f,1.21f,0,1},
                {1.246f,1.143f,-1,0}},resin,ember*(1.97f*live),152);
        ink(a.move(-1.851f,.044f,-2.638f),"SW1",.364f);
    }
    void passive(Axis a,int variant){
        if(!visible(a.p,1.379f))return;
        bool cap=(variant%3==0);
        shadow(a,.686f,.374f,.777f,.15f);
        shadow(a.move(.113f,0,-.146f),.662f,.391f,.311f,.182f);
        float h=cap?.538f:.286f;
        for(int i:{-1,1}){
            pad(a.move(.644f*i,0,0),.299f,.405f,.119f);
            shell(a.move(.587f*i,.128f,0),.139f,.343f,h,.074f,.04f,pewter);
        }
        shell(a.move(0,.118f,0),.532f,.326f,h-.032f,.089f,.051f,cap?ochre:ceramic);
        if(cap)return;
        shell(a.move(0,h+.051f,0),.481f,.319f,.1f,.085f,.037f,soot);
        ink(a.move(0,h+.16f,0),variant%2?"103":"472",.324f,ivory*.834f);
    }
    void capacitor(Axis a){
        if(!visible(a.p,2.17f))return;
        shadow(a,1.048f,1.048f,.824f,.281f);
        shadow(a.move(.751f,0,-.751f),1.07f,1.07f,.416f,.626f);
        shell(a.move(0,.042f,0),1.117f,1.117f,.31f,.314f,.113f,soot);
        cylinder(a.move(0,.276f,0),1.032f,2.078f,.073f,nickel);
        cylinder(a.move(0,.412f,0),1.055f,1.811f,.047f,molded);
        cylinder(a.move(0,2.35f,0),.864f,.018f,.009f,pewter);
        for(int i:{-1,1})shell(a.move(0,2.371f,0).twist(i*.749f),.842f,.032f,.013f,.023f,.006f,molded);
    }
    void diode(Axis a,float on){
        shadow(a,.927f,.63f,.756f,.176f);
        for(int i:{-1,1})pad(a.move(i*.82f,0,0),.353f,.549f,.105f);
        shell(a.move(0,.144f,0),.935f,.554f,.212f,.09f,.037f,nickel);
        shell(a.move(0,.219f,0),.867f,.588f,.343f,.077f,.042f,ceramic,ember*(on*.113f));
        shell(a.move(.672f,.562f,0),.061f,.494f,.009f,.01f,.003f,lacquer);
        turn(a,{{.501f,.558f,1,0},{.474f,.626f,1,.4f},{.441f,.647f,.13f,1},
                {.381f,.643f,-.5f,.8f},{.301f,.581f,-1,.1f},{.292f,.567f,-.17f,1},{0,.567f,0,1}},
                gold,ember*(.537f*on),72);
        shell(a.move(-.075f,.569f,0),.128f,.119f,.073f,.013f,.006f,ochre,spark*(on*3.147f));
        auto arch=[&](float u){
            return std::pair{a.point(-.082f+.349f*u,.659f+.14f*sinf(pi*u)-.062f*u,0),.0124f};
        };
        f.tube(20,7,arch,[&](V p,V n,float,float){return coat(p,n,gold);});
        covers.push_back({a,on});
    }
    vector<std::pair<Axis,float>> covers;
    void lenses(){
        for(auto [a,on]:covers){
            V c=a.point(0,.471f,0);
            auto center=f.project(c);
            float radius=.484f,u=radius*center.q*f.cam.fx*1.343f;
            V origin=f.cam.eye-c;
            float d0=len2(origin)-radius*radius;
            for(int y=max(0,int(center.y-u));y<=min(f.H-1,int(center.y+u));y++)
                for(int x=max(0,int(center.x-u));x<=min(f.W-1,int(center.x+u));x++){
                    V d=f.cam.ray(x+.5f,y+.5f);
                    float a=len2(d),b=dot(origin,d);
                    float det=b*b-a*d0;
                    if(det<0.f)continue;
                    float w=(-b-sqrtf(det))/a;
                    V p=origin+d*w;
                    auto& pix=f.pix[y*f.W+x];
                    if(p.y<.641f-c.y||pix.q>=1.f/w)continue;
                    V n=norm(p),v=-norm(d);
                    float facing=sat(dot(n,v));
                    float fresnel=.074f+.665f*quart(1.f-facing);
                    V env=reflect(n*(2.f*facing)-v,.928f);
                    V transmitted=pix.c*V(1.04f,.763f,.427f)*(.873f-.53f*on);
                    V glow=V(1.484f,.524f,.058f)*on*(.58f+.74f*facing);
                    V result=mix(transmitted+glow+V(.096f,.056f,.021f),env,fresnel);
                    result+=env*sq(luma(env))*.144f;
                    pix={result,1.f/w};
                }
        }
    }
};
