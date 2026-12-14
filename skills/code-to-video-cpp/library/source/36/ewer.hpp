#pragma once
namespace ewer {
constexpr V clay=rgb(0xc06134),ink=rgb(0x2a3646),brass=rgb(0xd59642),chalk=rgb(0xffdcab),tile=rgb(0xdd552f),blue=rgb(0x148694);
struct Port{
    Stage& s;
    Frame jug;V fire;
    float f,t,rollAngle,reach,ignite;
    static constexpr float cap=145;
    Port(Stage& s):s(s),f(s.t/143),t(s.t){
        float tip=S(5,91,t);
        rollAngle=-.215f-2.13f*tip-.06f*sn((t-83)*.22f)*S(82,100,t)*S(145,90,t);
        jug=pose({-207,143,-85},-.43f,0,rollAngle);
        reach=-12+95*S(42,126,t);
        fire=jug(0,reach,0);ignite=.74f+.28f*S(41,106,t)+.014f*sn(t*.37f);
    }
    void ring(float y,float r,float size,V c,Material m=CLAY){
        s.tube(72,8,m,c,[&](float u){return Y*y+course(u*tau)*r;},size,Y);
    }
    void holes(){
        // Each annular sector is tiled from its aperture to the four outer edges.
        // Roll the lip into an oblique countersink so the opening shows depth.
        for(int row=0;row<3;row++){
            int count=row==0?1:row==1?7:14;
            float inside=row==0?0:row==1?14:37,outside=row==0?14:row==1?37:62;
            float mid=(inside+outside)/2;
            for(int i=0;i<count;i++){
                float base=tau*(i+.5f*(row==2))/count;
                auto coord=[&](float u,float v,float y,float k){
                    float a=tau*u,rad=1/max(abs(sn(a)),abs(cs(a)));
                    if(!row)return course(a)*mix(10.f*k,14.f,v)+Y*y;
                    float theta=base+sn(a)*mix(.67f*k,rad,v)*pi/count;
                    float R=mid+cs(a)*mix((row==1?.87f:.76f)*k,rad,v)*(outside-inside)/2;
                    return course(theta)*R+Y*y;
                };
                for(int j=0;j<2;j++)
                    s.grid(36,2,CLAY,[&](float a,float v){
                        V p=coord(a,v,cap-6*j,j==0?1.f:.88f);
                        return Point(p,j?clay:brass,p.x,p.z);
                    },true);
                s.grid(36,4,CLAY,[&](float a,float v){
                    V p=coord(a,0,cap-v*6,1-.12f*sqrtf(v));
                    return Point(p,mix(brass,ink,v),p.x,p.z);
                },true);
            }
        }
        if(s.control)s.grid(64,1,SHADOW,ink,1,1,[&](float u,float v){return course(tau*u)*(v*65)+Y*141;},true);
    }
    float radius(float y){
        return cue(y,{{-133,48},{-124,55},{-114,44},{-96,64},{-58,104},{-20,114},{9,116},{48,104},{75,78},{96,59},{118,60},{136,69},{145,68}});
    }
    void kiln(){
        Local local(s,jug);
        s.grid(144,124,CLAY,[&](float u,float v){
            float a=tau*u,y=-132+277*v,R=radius(y);
            R+=.63f*sn(y*1.5f+.5f*sn(a*3))+.9f*cs(2*a+.028f*y)+1.06f*sn(a*26)*window(56,62,87,95,y);
            V c=mix(clay,blue,window(-87,-82,-68,-64,y)+window(29,34,52,57,y));
            return Point(course(a)*R+Y*y,c,a*110,y);
        },true);
        s.grid(64,1,CLAY,clay,1,1,[&](float u,float v){return course(tau*u)*v*49-Y*132;},true);
        s.grid(64,1,CLAY,clay,1,1,[&](float u,float v){return course(tau*u)*(60+9*v)+Y*145;},true);
        holes();
        s.egg({0,118,0},{62,9,62},white*310,FLAME,52,15);
        for(float a:{-128.f,-116.f,-75.f,-63.f,30.f,34.f,55.f,106.f,115.f,137.f,145.f})ring(a,radius(a),a==145?4.8f:2.55f,a==137||a==115?blue:brass);
        for(int j=0;j<24;j++){
            float t=j*tau/24;
            s.egg(course(t)*radius(44.f)+Y*44,{5,5,5},chalk,CLAY,9,6);
            s.tube(23,9,CLAY,j%2?chalk:blue,[&](float v){
                float y=-59+81*v;
                return course(t+.13f*sn(v*pi))* (radius(y)+.8f)+Y*y;
            },[](float v){return 1+4.8f*sn(pi*v);});
            s.tube(16,6,CLAY,chalk,[&](float v){
                float y=-84+19*sn(v*pi);
                return course(t+v*tau/24)*(radius(y)+1.f)+Y*y;
            },1.5f);
        }
        // A ram's-horn handle.
        auto handle=[](float u){
            if(u<.47f)return cubic(V(-57,107),V(-173,184),V(-191,84),V(-169,44),u/.47f);
            return cubic(V(-169,44),V(-154,-4),V(-136,-12),V(-100,-50),(u-.47f)/.53f);
        };
        s.tube(63,19,CLAY,clay,handle,[](float u){return 10+9*powf(abs(2*u-1),3);});
        for(float d:{-1.f,1.f})s.tube(63,9,CLAY,brass,[&](float u){return handle(u)+Z*d*9;},2.f);
        s.tube(54,13,CLAY,clay,[&](float u){
            float a=u*1.28f*tau;
            return V(-142,93)+polar(a+pi)*(34-29*u);
        },4.1f);
    }
    void yoke(){
        Frame fixed=pose(jug.p,-.43f,0);
        Local o(s,fixed);
        for(float d:{-1.f,1.f}){
            s.tube(44,13,BRASS,brass,[&](float u){
                return cubic(V{-173,-248,d*148},{-138,-62,d*143},{-22,-61,d*143},{0,0,d*143},u);
            },[](float u){return 8.6f+12*sq(2*u-1);});
            s.tube(39,10,BRASS,blue,[&](float u){
                return cubic(V{-141,-249,d*149},{-145,-113,d*147},{-44,-95,d*141},{0,0,d*141},u);
            },4.2f);
            s.stick({-136,-239,d*148},{-136,-129,d*148},27,ink,BRASS,24);
            s.egg({-136,-130,d*148},{33,11,33},brass,BRASS,24,8);
            s.egg({-136,-152,d*148},{37,17,37},blue,BRASS,24,8);
            s.stick({0,0,d*105},{0,0,d*152},19,brass,BRASS,24);
            s.egg({0,0,d*150},{22,22,9},blue,BRASS,23,15);
            for(int j=0;j<8;j++)s.egg(Z*(155*d)+polar(j*tau/8+rollAngle)*15,{4,4,4},brass,BRASS,7,6);
            s.egg({0,0,d*158},{11,11,6},brass,BRASS,8,7);
        }
    }
    float shore(float z){return 219+44*sn(z*.013f+.46f)+30*cs(z*.024f);}
    float ground(float x,float z){return -75+min(122.f,pos(-x-37)*.21f)+4*sn(.022f*x)*cs(.033f*z)+.00013f*sq(z)+69*S(-272,-512,z);}
    void house(V p,float w,float d,float h,int j,bool tower=false){
        float rot=randpm(j,85)*.24f;
        Local l(s,pose(p,rot));
        V stucco=mix(chalk,V(250,237,215),noise(j,23));
        s.box({0,h*.47f-7,0},{w,h*.53f+10,d},stucco,STONE);
        s.box({0,h,0},{w+2,2,d+2},chalk,TILE);
        if(tower){
            s.box({0,h+12,0},{w*.92f,13,d*.9f},stucco,STONE);
            for(int i=-1;i<=1;i++){
                s.box({i*w*.51f,h+9,d*.94f},{w*.136f,8,1},ink,MATTE);
                s.egg({i*w*.51f,h+17,d*.94f},{w*.136f,w*.14f,1},ink,MATTE,9,6);
            }
            s.box({0,h+24,0},{w+2,2,d+2},chalk,TILE);
            s.egg({0,h+27,0},{w+1,w*1.35f,d+1},blue,TILE,24,15);
            V tip(0,h+30+w*1.35f,0);
            s.stick(tip,tip+Y*10,1.5f,brass,BRASS);
            s.egg(tip+Y*10,{3,4,3},brass,BRASS,10,6);
        }else{
            for(float a:{-1.f,1.f}){
                s.grid(5,1,TILE,tile*(.7f+.45f*noise(j,101)),w*2,d,[&](float u,float v){
                    return V((u-.5f)*(2*w+6),h+11-10*v,(d+3)*a*v);
                });
                s.grid(2,1,TILE,tile*.7f,w,d,[&](float u,float v){
                    return V(a*w,h+10*v*(1-abs(2*u-1)),(2*u-1)*d);
                });
            }
            s.stick({-w-2,h+11,0},{w+2,h+11,0},1.48f,tile,TILE,6);
            if(j%2)s.box({w*.47f,h+9,d*.36f},{3,8,3},stucco,STONE);
        }
        for(int i=-1;i<=1;i++){
            V col=(i&&noise(j,i)>.83f)?goldColour():ink;
            V ctr(i*w*.61f,h*.5f,d+.35f);
            if(i){
                s.box(ctr,{w*.11f,h*.21f,1},col,MATTE);
                s.box(ctr-Y*h*.21f,{w*.18f,1,2},chalk,STONE);
            }else{
                s.box({0,h*.27f,d+.3f},{w*.14f,h*.33f,1},blue,MATTE);
                s.egg({0,h*.6f,d+.6f},{w*.14f,w*.143f,1.1f},blue,MATTE,9,7);
            }
            s.box({w+.2f,h*.5f,i*d*.5f},{.8f,h*.2f,d*.112f},ink,MATTE);
        }
    }
    V goldColour(){return {287,131,40};}
    void coast(){
        s.grid(124,142,STONE,[&](float u,float v){
            float z=-776+v*1281,x=mix(-1300.f,shore(z),u);
            float y=ground(x,z);
            return Point(V(x,y,z),mix(V(123,119,98),chalk,.35f*noise(int(122*u),int(144*v))),x,z);
        });
        s.grid(1,158,STONE,ink,8,1350,[&](float u,float v){
            float z=-776+1281*v,x=shore(z);return V(x,ground(x,z)-60*u,z);
        });
        s.grid(200,134,GLASS,blue,1900,1600,[&](float u,float v){
            float x=-801+1987*u,z=-1032+1632*v;
            return V(x,-91+1.3f*sn(.22f*z+.017f*x+t*.082f)+.51f*tex(x*.06f,z*.19f),z);
        });
        for(int i=-5;i<=5;i++)for(int k=-6;k<=6;k++){
            int j=(i+16)*73+k;
            float z=k*64+randpm(j,61)*8,x=i*69+randpm(j,21)*8+17*sn(z*.021f);
            if((i<=-4&&k==1)||x>shore(z)-24||i==0||(i<0&&k<0&&k>-4)||(i<=-4&&k<=0))continue;
            V p(x,ground(x,z)-1,z);
            bool tower=(i==2&&k==-1)||(i==-2&&k==3)||(i==1&&k==3);
            house(p,17+5*noise(j,9),14+5*noise(j,10),tower?60:21+26*noise(j,11),j,tower);
            if(j%3!=0)for(int r=0;r<2;r++){
                V cp=p+V(25,9,-18+11*r);
                float h=17+23*noise(j,r+17);
                s.stick(cp-Y*13,cp+Y*h,2,ink,WOOD,7);
                s.tube(12,8,LEAF,V(41,109,74),[&](float a){return cp+V(2*a*a,2*h*a,0);},[](float a){return .42f+6*sn(pi*sqrtf(a));});
            }
        }
        for(int k=0;k<36;k++){
            float a=k*tau/36;
            V p(-6+37*sn(a),-76,21+37*cs(a));
            Local o(s,pose(p,a));
            s.box({0,5,0},{3.2f,7,3.4f},chalk,STONE);
            s.box({0,13,0},{3.3f,1.1f,3.6f},clay,STONE);
            if(k%4==0)s.egg({0,16,0},{3,4,3},blue,BRASS,9,5);
        }
        s.stick({-6,-72,21},{-6,-44,21},3,brass,BRASS,14);
        for(int j=0;j<3;j++)
            s.egg({-6,-67.f+14*j,21},{19.f-j*6,3.6f,19.f-j*6},chalk,STONE,24,6);
        for(int j=0;j<24;j++){
            float z=randpm(j,919)*460,x=shore(z)+42+noise(j,312)*376;
            V p(x,-90,z);
            Frame boat=pose(p,randpm(j,83)*1.3f);
            boat.x*=1.25f;boat.y*=1.32f; boat.z*=1.26f;
            Local l(s,boat);
            s.egg({0,1,0},{17,4,5},chalk,WOOD,11,7);
            s.stick({0,0,0},{0,38,0},.72f,ink,WOOD,5);
            s.grid(4,5,CREAM,clay,14,24,[](float u,float v){return V(-(12*u+1)*(1-v),4+26*v,3*sn(pi*u)*(1-v));});
            s.grid(4,5,CREAM,chalk,17,35,[](float u,float v){return V((12*u+1)*(1-v),5+31*v,4*sn(pi*u)*(1-v));});
        }
        for(int row=0;row<3;row++)for(int i=0;i<24;i++){
            float x=i*41-727+row*18,z=-427-52*row+17*randpm(i,row+12);
            if(x>shore(z)-26||noise(i,row+94)<.18f)continue;
            float y=ground(x,z)-4;int j=387+row*24+i;
            V p(x,y,z); float h=21+21*noise(j,12);
            house(p,12+noise(j,42)*5,13,h,j,false);
            if(noise(i+71,row*4)<.66f){
                V tree=p+X*19;
                s.tube(11,8,LEAF,V(38,83,70),[&](float u){return tree+Y*(65*u);},[&](float u){return 1+7*sn(pi*sqrtf(u));});
            }
        }
        for(int i=0;i<52;i++){
            float x=-541+264*noise(i,51),z=-368+335*noise(i,11);
            float h=11+33*noise(i,31);
            V p(x,ground(x,z)-5,z);
            s.tube(16,10,LEAF,V(40,103,72),[&](float u){return p+Y*(h*2*u);},[&](float u){return 1+8*sn(pi*sqrtf(u));});
        }
        for(int i=0;i<56;i++){
            float z=-389+14*i;
            float x=shore(z)-4;
            V p(x,ground(x,z),z);
            s.box(p-Y*36,{5,39,7},chalk,STONE);
            if(i%3==0){
                s.stick(p,p+Y*12,1,ink,BRASS,5);
                s.egg(p+Y*13,{1.7f,3,1.7f},goldColour(),MATTE,7,6);
            }
        }
        for(int j=0;j<4;j++)s.grid(193,23,ARCH,[&](float u,float v){
            float x=2900*u-1810,z=-580-175*j-128*v;
            float H=134+34*j+53*grit(x*.004f,7*j)+146*g(x,-407,219)-36*g(x,390,212);
            V p(x,-119+H*v,z+25*grit(x*.013f,v*6));
            return Point(p,mix(V(25,40,74),V(126,113,133),j*.32f),x,z);
        });
    }
    // Gather the haze within the cone from the incandescent coal through the rose.
    void shafts(){
        if(s.control)return;
        float p=cap-reach;
        int w=s.w/2,h=s.h/2;
        vector<V> fog(w*h);
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            V ray=s.cam.f.dir(V((x*4+2-s.cam.w2)/s.cam.lens,(s.cam.h2-4*y-2)/s.cam.lens,-1));
            V ax=jug.y,front=s.cam.f.p-fire;
            float start=dot(front,ax),dd=dot(ray,ax),end=1/max(1e-7f,s.z[2*x+2*y*s.w]);
            float a=clamp(len(front)-494,40.f,end),b=min(end,len(front)+461);
            float flux=0;
            for(int i=0;i<34;i++){
                float d=mix(a,b,(i+.5f)/34),Z=start+d*dd;
                if(Z<=p||Z>713)continue;
                V q=front+ray*d;
                if(dot(q,q)>Z*Z*(1+sq(61/p)))continue;
                V l=s.light.screen(q+fire);
                int u=int(l.x),v=int(l.y);
                if(u<0||v<0||u>=s.LS||v>=s.LS)continue;
                if(s.shadow[v*s.LS+u]<l.z*1.01f)flux+=p*p/(Z*Z);
            }
            fog[y*w+x]=V(1,.56f,.13f)*(flux*(b-a)*(1.34f+2.05f*S(0,49,t))/34);
        }
        Stage small(w,h,1,t,'-');fog=small.blur(fog,1);
        for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++)
            s.color[y*s.w+x]+=sampleAt(fog,w,h,x*.5f-.25f,y*.5f-.25f);
    }
    void take(){
        s.cam=View(s.W,s.H,{348-152*f,516+49*f,1014-121*f},{-17,116-36*f+42*window(14,44,54,86,t),-38},1.110f);
        s.shadows(1568,fire,fire+jug.y*160,.47f);
        s.def={119,147,175};
        s.grid(2,16,WALL,[&](float u,float v){
            return Point(V(u*5400-2700,v*1250-360,-1600),mix(V(232,169,151),V(31,72,142),v),u,v);
        });
        kiln();yoke();coast();
        s.develop([&](Surface d,int x,int y)->V{
            V p=d.p,n=d.n,r=refl(n,d.view),l=unit(fire-p),c=d.c;
            float side=pos(dot(n,unit(V(-.42f,.68f,.72f)))),key=pos(dot(n,l));
            float rim=sq(1-dot(n,d.view)),oc=1-contact(s,x,y,20)*.66f;
            float depth=1/s.hits[y*s.W+x].depth,far=S(1280,1780,depth);
            if(d.mat==WALL)return c;
            if(d.mat==ARCH)return c*(.85f+.14f*n.y);
            if(d.mat==FLAME)return {451,342,104};
            if(d.mat==CLAY||d.mat==BRASS){
                float fleck=grit(d.u*.14f,d.v*.21f)+.41f*tex(d.u*1.27f,d.v*.92f);
                V loc=jug.inverse(p);
                float heat=1/(1+sq((loc.y-136)/36));
                float emboss=d.mat==CLAY?1+.105f*fleck+.038f*sn(d.v*2.84f):1+.04f*fleck;
                float spec=p16(pos(dot(r,unit(V(-.52f,.52f,.76f)))))+p32(pos(r.y));
                return (c*(V(.29f,.25f,.29f)+V(.86f,.86f,.74f)*side)*emboss+
                    V(255,88,12)*(heat*(.75f+key*1.15f)+.29f*rim)+V(142,181,217)*(spec*.79f+rim*pos(-n.x)))*oc;
            }
            V rel=p-fire;float D=dot(jug.y,rel),dd=dot(rel,rel);
            float val=D>cap-reach&&dd<D*D*(1+sq(62.f/(cap-reach)))?soft(s,p,2.6f,2.4f):0;
            float hot=val*ignite/(.23f+dd*.0000041f);
            V colour;
            if(d.mat==GLASS){
                float a=sn(.14f*p.z+.031f*p.x+t*.092f+2*tex(.035f*p.x,.26f*p.z));
                float b=.5f+.5f*tex(.032f*p.x,.17f*p.z);
                float rip=S(.44f,.98f,a);
                colour=V(9,38,78)+V(113,79,78)*(b*rip)+V(192,92,58)*(b*g(p.x,399+26*b,86)*S(154,-456,p.z))+V(255,141,46)*(hot*(.65f+1.15f*rip));
            }else{
                float rough=1+.12f*tex(.29f*d.u,.37f*d.v);
                if(d.mat==STONE&&p.y<ground(p.x,p.z)+1.3f){
                    float row=floorf(p.z/6);
                    rough*=.91f+.13f*tex(.08f*p.x+row,.18f*p.z)-.28f*(S(.34f,.5f,abs(frac(p.z/6)-.5f))+S(.39f,.5f,abs(frac(p.x/12+.5f*row)-.5f)));
                }
                if(d.mat==TILE)rough*=.94f+.1f*sn(d.u*2.78f);
                colour=c*(V(.11f,.151f,.262f)+V(.18f,.23f,.35f)*side+V(1.96f,1.07f,.38f)*(hot*(.29f+.81f*key)))*(oc*rough);
                if(c.x>280)colour+=V(178,68,17);
                colour+=V(91,41,11)*(.58f*S(.35f,1,dot(unit(rel),jug.y))*S(0,100,t));
            }
            return mix(colour,V(39,62,101),far*.78f);
        });
        shafts();finish(s,.32f,137,.26f,1.7f,1190-83*f,8.1f);
    }
};
void take(Stage& s){Port(s).take();}
}
