#pragma once
#include "carving.hpp"
namespace grotto {
constexpr V snow=rgb(0xd3e6fb),dark=rgb(0x14304b),rust=rgb(0xba1c23),gold=rgb(0xe59227);
struct Intaglio{
    static constexpr int w=1536,h=1024;
    vector<V> path;
    void hair(Stage& q,Frame head){
        Local at(q,head);
        for(float d:{-1.f,1.f}){
            for(int i=0;i<22;i++){
                float a=i/21.f,L=1-a;
                V c=white*(120+38*cs(i*1.48f));
                V start(-7,66+53*a,63-57*a);
                V k1(43*d,65+92*a,67-26*a),k2(d*(65+97*a),94-26*a,45-54*a);
                V pt(d*(75+103*a),-23+19*a,6-38*a);
                auto wave=[&](float u){
                    if(u<.5f)return cubic(start,k1,k2,pt,u*2);
                    return cubic(pt,pt+V(20*d,-81,-5),{d*(41+227*a),-84,-13},{d*(35+231*a),-212,-27},(u-.5f)*2)+X*(sin((u-.5f)*22)*d*10);
                };
                q.tube(68,12,HAIR,c,wave,[&](float v){return (7.f+5.f*sq(cs(9*v)))*(.5f+.5f*S(0,.13f,v));});
                q.tube(63,6,GOLD,white*245,[&](float v){return wave(v)+Z*9.f+X*4;},.86f);
            }
        }
        for(int i=0;i<19;i++){
            float a=(i-9)*.123f;V p(82*sn(a),61-34*sq(sn(a)),72*cs(a)+7);
            V axis=unit(V(.77f*sn(a),cs(a),-.45f));
            q.tube(13,8,GEM,white*218,[&](float t){return p+axis*(t*(i%2?37:21));},[&](float t){return .07f+(i%2?5:3)*sn(t*pi);});
            q.egg(p,{4,5.5f,4},white*236,GEM,16,9);
        }
        q.egg({0,51,76},{5,10,5},white*167,GEM,8,5);
    }
    void cradle(Stage& q,float d){
        V ivory=white*212;
        auto mirror=[&](V p){return V(67+d*p.x,p.y,p.z);};
        V carpal=mirror({147,-97,42});
        q.tube(21,20,FACE,ivory*.74f,[&](float t){return cubic(mirror({260,-265,-36}),mirror({231,-216,14}),mirror({183,-150,39}),carpal,t);},
            [&](float t){return 40.f-8*t+8*sq(cs(4*t));});
        q.egg(carpal+Y*15,{52,56,38},ivory,FACE,38,26,pose({},0,0,-d*.46f));
        for(int j=0;j<4;j++){
            float x=191-18*j,y=-80+5*j;
            V a=mirror({x-19,y,50+8.f*j}),b=mirror({x+22,y+36,61+9.f*j}),c=mirror({x+57-j*6,y+86,87+5.f*j}),z=mirror({x+57-j*11+4*sn(j*1.8f),y+138-7.f*sq(1.72f-j),101+3.f*j});
            auto bone=[&](float t){return cubic(a,b,c,z,t);};
            q.tube(45,16,FACE,ivory,[&](float t){return bone(t);},[&](float u){
                float r=13.8f+.36f*j-5.9f*u+g(u,.4f,.069f)+g(u,.72f,.072f);
                return r*sqrtf(pos(1-sq(pos((u-.906f)/.095f))));
            });
            V tip=bone(.89f);q.egg(tip+Z*8,{5.4f,9,2},white*235,FACE,16,9,pose({},0,0,.04f*d));
        }
        q.tube(32,18,FACE,ivory,[&](float u){
            return cubic(carpal-Y*13,mirror({92,-80,113}),mirror({83,-24,145}),mirror({65,-20,137}),u);
        },[](float u){return (27-15*u+1.3f*g(u,.71f,.067f))*sqrtf(pos(1-sq(pos((u-.87f)/.13f))));});
        for(int i=0;i<14;i++){
            float a=i*tau/14;V p=carpal+V(37*cs(a)+18*d,19*cs(a)*d-29,37*sn(a));
            q.egg(p,{9,9,9},white*240,GEM,12,8);
        }
    }
    Intaglio(){
        Stage q(w,h,1,0,'-');
        q.cam=View(w,h,{0,0,7600},{},7600.f/816.f);
        q.def=white*13;
        V centre(66,52,0);
        for(int i=0;i<64;i++){
            float a=tau*i/64;
            V r=polar(a),p=centre+r*124-Z*69;
            q.tube(17,7,METAL,white*(i%2?83:183),[&](float u){return p+r*u*(i%2?183:224);},
              [&](float u){return 1.f+sq(sn(u*pi))*(i%2?4:6);});
            q.egg(p+r*143,{4,4,4},white*205,GEM,8,7);
        }
        for(float r:{198.f,202.f,216.f,278.f})q.tube(160,7,GOLD,white*176,[&](float s){return centre+polar(s*tau)*r-Z*53;},1.51f);
        Player player{q};
        Frame head=pose({76,74,10},-.245f,.28f,.18f);
        head.x*=1.44f;head.y*=1.44f;head.z*=1.44f;
        player.skull=head;player.root={80,-155,-25};player.smile=1.28f;player.arch=.27f;player.age=.13f;player.blink=1;player.bridge=.73f;player.makeup=.72f;
        {Local l(q,head);player.head();}
        player.neck(1.52f);hair(q,head);
        // Set the intaglio into a ruff so the silhouette keeps its weight at the base.
        for(int i=-8;i<=8;i++){
            float a=i/8.f,theta=1.29f*a;
            V shoulder(75+72*sn(theta),-102+32*sq(a),37-18*sq(a));
            q.tube(24,16,HAIR,white*(i%2?185:142),[&](float t){
                return shoulder+V(105*sn(theta)*t,-137*t,32*sn(t*pi));
            },[&](float t){return 3.f+18.f*sqrtf(t);});
            q.egg(shoulder+Z*7,{6.6f,6.7f,8},white*205,GEM,12,7);
        }
        for(int j=0;j<3;j++){
            q.tube(45,8,GOLD,white*208,[&](float t){
                float a=t*2-1;
                return V(75+80*a,-121+35*sq(a)-14*j,61+6*j);
            },1.93f);
        }
        q.egg({75,-137,78},{15,22,7},white*190,GEM,12,7);
        q.egg({75,-137,81},{10,17,7},white*76,HAIR,10,7);
        cradle(q,-1);cradle(q,1);
        q.develop([&](Surface d,int x,int y){
            float tone=.29f+.33f*sat((d.p.z+30)/168)+.31f*pos(dot(d.n,unit(V(-.34f,.69f,.65f))))+.08f*abs(d.n.x);
            tone*=1-.28f*contact(q,x,y,17);
            if(d.mat==LASH)tone*=.086f;
            if(d.mat==LIPS)tone*=.27f+.28f*sat(d.c.x/255);
            if(d.mat==HAIR)tone*=.24f+.46f*d.c.x/210;
            if(d.mat==GOLD)tone*=.98f;
            if(d.mat==GEM)tone*=1.28f;
            if(d.mat==METAL)tone=d.c.x/352;
            return white*sat(tone)*255;
        });
        // Engrave the rear surface. Low relief takes a long path through biscuit.
        path=q.blur(q.color,1,1);
        for(auto& p:path)p=white*(.49f-1.76f*logf(.11f+.92f*sat(p.x/255)));
    }
    float thickness(float x,float y)const{
        return sampleAt(path,w,h,x*(w/816.f)+w*.5f-.5f,h*.5f-y*(w/816.f)-.5f).x;
    }
};
struct Sanctuary{
    Stage& s;float t,u,dist,lift,answer,bow,wind;V flame;
    Sanctuary(Stage& s):s(s),t(s.t){
        u=t/143;dist=lin(0,84,t);dist=min(1.f,(dist-.5f*sq(pos(dist-.77f))/.23f)/.885f);
        lift=window(60,92,122,143,t);answer=S(38,103,t);
        bow=window(108,123,127,143,t);wind=sn(t*.17f);
    }
    float bridge(float x){return -168-67*sq((x+53)/435);}
    void crystals(){
        // Faceted, striated flutes on each edge of the chamber.
        for(int j=0;j<116;j++){
            float d=j%2?1:-1,a=noise(j,32),b=noise(j,43),z=42+noise(j,30)*262;
            bool down=j%3==0;
            float x=d*(256+175*a)-7,y=down?349:-355;
            float r=10+37*noise(j,75),reach=(120+340*b)*(.53f+1.2f*a);
            float lean=d*(-33*b);
            if(j<23){down=true;y=332;x=randpm(j,53)*316;r=8+26*b;reach=(76+77*a)*(1+.45f*sq(x/300));z=52+27*b;}
            V col=mix(V(95,157,201),snow,noise(j,36));
            s.grid(17,17,ICE,[&](float u,float v){
                float angle=tau*u;
                float rad=r*(1-v*.43f)*sqrtf(pos(1-sq(pos((v-.73f)/.27f))))*(1+.16f*sn(5*angle+v*3)+.07f*cs(8*angle));
                V p=V(x+v*lean,y+(down?-1:1)*reach*v,z)+course(angle)*rad;
                return Point(p,col*(1+.11f*sn(angle*7)),u*r*tau,v*reach);
            },true);
        }
        for(int j=0;j<32;j++){
            float x=randpm(j,71)*354,y=229+41*noise(j,1),z=37+74*noise(j,19);
            float l=7+52*noise(j,3);
            s.tube(10,6,ICE,snow,[&](float u){return V(x,y-l*u,z);},[&](float u){return (4+6*noise(j,21))*sq(1-u)+.4f;});
            s.egg({x,y-l-3,z},{2,4,2},snow,ICE,8,7);
        }
    }
    void arch(){
        s.grid(310,36,STONE,[&](float u,float v){
            float x=970*u-485,y=bridge(x)-166*v,z=125+6*cs(.07f*x)+4*sn(.21f*x)+tex(.08f*x,16*v)*5;
            return Point(V(x,y,z),mix(snow,dark,S(0,.49f,v)),x,v*166);
        });
        s.grid(280,9,STONE,[&](float u,float v){
            float x=970*u-485;V p(x,bridge(x)+sn(v*pi)*3,52+90*v);
            return Point(p,snow,x,v*90);
        });
        for(int j=0;j<127;j++){
            float x=420*randpm(j,5),l=16+noise(j,8)*71,r=2+noise(j,82)*13,z=132+randpm(j,7)*12;
            float y=bridge(x)-3+4*randpm(j,34);
            s.tube(10,7,ICE,snow,[&](float v){return V(x,y+1-l*v,z);},[&](float v){return r*sqrtf(pos(1-v))*(1-.65f*v);});
        }
    }
    void pilgrim(){
        float x=-253+214*dist,y=bridge(x)+1;
        float gait=dist*7.6f,phase=gait*pi,walk=S(80,55,t);
        V root(x,y+25+walk*2*abs(sn(phase)),98),chest=root+V(2+8*bow,18-7*bow,0);
        for(int j=0;j<2;j++){
            float off=j?1:0,foot=(gait+off)*.5f,n=floorf(foot),f=frac(foot);
            float fx=-253+(2*n-off+.50f+2*S(.52f,1,f))*214/7.6f;
            fx=mix(x+(j?6.f:-6.f),fx,walk);
            V a(fx,bridge(fx)+4+7*window(.5f,.77f,.8f,1,f)*walk,root.z+(j?4:-4));
            V knee=mix(a,root,.5f)+V(4+4*sn(f*pi),1,0);
            s.tube(12,8,CLOTH,dark,[&](float v){return cubic(root,knee+Y*3,knee-Y*4,a,v);},[](float v){return 5-1.5f*v;});
            s.egg(a+X*2,{6.9f,4.1f,4.7f},dark,LEAF,12,8);
        }
        s.grid(48,18,CLOTH,[&](float u,float v){
            float a=u*tau,r=(9+11*sq(v))*(1+.11f*sn(a*8+2*v));
            V p=mix(chest+Y*4,root-Y*15,v)+V(r*sn(a)-v*v*(3+walk*5)+walk*sn(phase)*v*v*4,1.7f*v*sn(a*5),r*.73f*cs(a));
            return Point(p,v>.91f?gold:rust,a*18,v*44);
        },true);
        // A quilted red hood. The lamp is the only visible face light.
        V head=chest+V(3+2*bow,9-4*bow,0);
        s.egg(head-X*2,{12,13,11},rust,CLOTH,21,13);
        s.egg(head+X*5,{6,9,8},dark,FACE,17,12);
        s.tube(26,7,CREAM,snow,[&](float u){return head+X*6+V(-1.8f*sn(u*tau),10*sn(u*tau),9*cs(u*tau));},2.35f);
        s.egg(head+V(9,0,3),{2.2f,1.4f,1.5f},gold,FACE,11,7);
        for(int j=0;j<2;j++)s.tube(36,8,CLOTH,j?rust:gold,[&](float u){
            return chest+V(-5-(31+j*12)*u,4-11*u+4*u*sn(10*u-t*.19f+j),j*4+3*sn(pi*u));
        },[&](float u){return 2.89f-.66f*u;});
        V hand=chest+V(20-3*lift,-4+21*lift-12*bow,5),elbow=mix(chest,hand,.47f)+V(-1,-8,4);
        s.tube(15,9,CLOTH,rust,[&](float a){return cubic(chest+Z*6,elbow,elbow,hand,a);},5.1f);
        s.egg(hand,{4,4,4},dark,CLOTH,11,7);
        V post=unit(V(.30f+.07f*wind-.11f*lift,1,0));flame=hand+post*27;
        s.stick(hand-post*11,flame,1.35f,gold,METAL);
        for(int i=0;i<6;i++){
            V r=course(i*tau/6);
            s.stick(flame+r*6+Y*8,flame+r*6-Y*7,.58f,gold,METAL);
        }
        for(float j:{-1.f,1.f})s.egg(flame+Y*(8*j),{7,2.42f,7},gold,METAL,12,7);
        s.egg(flame,{5,8,5},white*302,FLAME,18,14);
    }
    void take(){
        static Intaglio relief;
        s.cam=View(s.W,s.H,{-188+226*u,-51+82*u,1190-126*S(0,140,t)},{-45+80*dist,-3+15*lift,39},1.246f);
        s.shadows(920,{-240,368,508},{},.62f);
        s.grid(408,140,CLAY,[&](float u,float v){
            float x=1050*u-525,y=670*v-335;
            float k=.14f*x+.6f*sn(.013f*y+.025f*x)+tex(.037f*x,.012f*y)*.76f;
            float z=18-57*sq(x/497)+(1.18f*sn(k)+.68f*cs(k*2.17f)+1.7f*tex(.028f*x,.021f*y))*(1+1.7f*S(115,320,abs(x)));
            return Point(V(x,y,z),snow,x,y);
        });
        arch();crystals();pilgrim();
        V source=mix(flame-Z*170,V(63,64,-198),answer);
        float flick=1+.018f*sn(t*.73f)+.008f*sn(t*1.52f);
        s.develop([&](Surface d,int x,int y)->V{
            V n=d.n,p=d.p,r=refl(n,d.view),l=unit(s.light.f.p-p),ll=unit(flame-p);
            float pearl=sq(1-dot(n,d.view)),k=pos(dot(n,l));
            float m=dot(flame-p,flame-p),near=1/(1+m*.00113f);
            if(d.mat==CLAY){
                float L2=dot(p-source,p-source),e=1/(1+L2*.000012f);
                float depth=s.control?1.65f:relief.thickness(p.x,p.y);
                depth+=.039f*grit(p.x*.24f,p.y*.24f)+.04f*sn(.3f*p.x);
                depth*=1+.25f*(1-abs(dot(n,unit(source-p))));
                float power=expf(-depth*.76f);
                V through=V(power,power*power*.83f,p4(power)*.74f);
                float hot=flick*e*(18+766*answer+78*lift);
                float side=1.4f*S(210,457,abs(p.x))+.74f*S(132,272,p.y);
                V ambient=V(20,59,103)+V(48,80,104)*(.32f+side)*k;
                V cool=ambient*(.68f+.22f*n.z-.45f*answer+.16f*tex(.053f*p.x,.008f*p.y));
                return cool+hot*through+V(230,107,28)*(near*(1.7f+1.1f*k));
            }
            if(d.mat==FLAME)return {480,365,199};
            float sh=s.visibility(p,4),occ=1-.54f*contact(s,x,y,17);
            V c=d.c*(.96f+.05f*grit(d.u*.29f,d.v*.45f));
            if(d.mat==ICE||d.mat==STONE){
                V sky=V(39,76,141)*(.56f+.82f*pos(n.y))+V(91,154,179)*(sh*k);
                float tip=1-S(90,340,p.z);
                float caustic=p8(abs(r.x))*.32f+p16(pos(r.y))*.77f+pearl*.7f;
                V col=(sky+white*caustic*99)*c*(1/236.f);
                return col*((.35f+.82f*tip)*occ)+V(255,99,36)*(near*1.7f+answer*pearl*.8f*pos(dot(n,unit(source-p))));
            }
            return c*(.32f+.66f*k*sh+.91f*near*pos(dot(n,ll)))*occ+V(254,136,34)*(near*(.47f+pearl)+.76f*answer*pearl);
        });
        // A tiny cylindrical flame blooms well beyond the exposed lantern.
        V core=s.cam.screen(flame);
        float cover=0;
        for(int i=0;i<9;i++)for(int j=0;j<9;j++){
            int a=clamp(int(core.x/s.ss)+i-4,0,s.w-1),b=clamp(int(core.y/s.ss)+j-4,0,s.h-1);
            cover+=S(.05f,.01f,s.z[b*s.w+a]/core.z-1)/81;
        }
        for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
            float d2=(sq((x+.5f)-core.x/s.ss)+sq((y+.5f)-core.y/s.ss))*sq(1024.f/s.w);
            s.color[y*s.w+x]+=V(247,142,41)*cover*(.8f*flick*expf(-.0017f*d2)+.36f*expf(-.00019f*d2));
        }
        finish(s,.29f,138,.34f,1.16f,len(s.cam.f.p)-56,8);
    }
};
void take(Stage& s){Sanctuary(s).take();}
}
