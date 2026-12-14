#pragma once
#include "player.hpp"
namespace proofs {
const V carmine=rgb(0xe32833),wine=rgb(0x681837),navy=rgb(0x172444),butter=rgb(0xffce63),gold=rgb(0xcf8d39);
const V milk=rgb(0xffefc6),sky=rgb(0x96d5d9),sapphire=rgb(0x226397),pink=rgb(0xf09261);
const V centre(-905,0,-922);
const V hotelcase(-155,543,1270);
float angle(float f){
    float u=lin(45,83,f);
    return -2.16f+f*.06f-.049f*(38*u*u*u*(1-.5f*u)+pos(f-83));
}
float course(float f){return f<36?f*.060f-2.16f:0;}
V place(float f){
    if(f<36)return centre+yaw(Z*862,course(f));
    float t=lin(36,69,f);t+=.51f*t*t*(1-t)-.36f*t*pow4(1-t)+.42f*t*t*t*(1-t);
    V a=cubic(centre+Z*862,V(-143,0,-55),V(556,0,931),V(1556,0,931),t);
    return a-V(1202,0,103)*S(82,109,f);
}
float heading(float f){
    if(f<36)return course(f)+pi*.5f;
    return 1.57f-.84f*window(36,45,54,67,f)-2.77f*S(69,84,f)+1.25f*S(123,141,f);
}
struct Madame {
    float f,bend,run,turn,gait,sway,grip,wind;
    V hip,bag;
    Frame base,body,head;
    Madame(float f):f(f){
        bend=window(100,115,118,134,f);
        turn=heading(f);run=sat(len(place(f+1)-place(f-1))/86+window(68,73,77,84,f)+window(124,129,134,140,f));
        sway=.078f*sn(f*pi/7)*run;
        gait=sn((f-1)*pi/7)*run;
        wind=window(36,61,76,115,f);
        base=pose(place(f),turn);
        hip=base(34*gait,919-238*bend+17*cs(pi*f/3.5f)*run,-47*bend);
        body=pose(hip,turn-.19f*gait,.036f+.78f*bend+.069f*run-.13f*window(63,70,76,84,f),sway);
        float glance=window(60,70,80,92,f),down=window(62,76,119,133,f);
        head=pose(body(0,681,29),turn*.78f-.85f*glance+.10f*sn(f*.19f),.03f+.41f*down+.17f*bend,.05f*sn(f*.2f)+.18f*glance);
        grip=S(99,113,f);bag=mix(hotelcase,body(524,-91,76)+V(-18,0,28),S(118,135,f));
    }
    Frame foot(float d)const{
        float k=f+(d<0?7:0);
        float start=f-frac(k/14)*14;
        float swing=lin(start+7,start+14,f);
        auto stop=[&](float f){return pose(place(f),heading(f))(d*99,81,16);};
        V p=mix(stop(start+3.5f),stop(start+17.5f),smooth(swing));
        p.y+=sn(pi*swing)*106*run;
        float angle=mix(heading(start+3.5f),heading(start+17.5f),smooth(swing));
        return pose(p,angle+.091f*d,.37f*sn(pi*swing*2)*run);
    }
};
void luggage(Stage&s,const Madame&r) {
    Local t(s,pose(r.bag,mix(-.17f,r.turn+1.32f,S(120,138,r.f)),0,-.1f*sn((r.f-121)*.23f)*S(118,132,r.f)));
    rounded(s,{0,-312,0},{308,223,113},gold,CLOTH,.15f,40,23);
    rounded(s,{0,-308,0},{298,212,116},butter,CLOTH,.19f,40,23);
    for(float d:{-1.f,1.f}){
        rounded(s,{181*d,-312,0},{25,225,120},wine,CLOTH,.22f,24,13);
        box(s,{181*d,-195,122},{28,37,5},navy,METAL);
        box(s,{181*d,-195,128},{19,24,4},gold,METAL);
        box(s,{181*d,-197,133},{5,19,2},wine,METAL);
        for(float k:{-1.f,1.f}){
            rounded(s,{262*d,-310+176*k,0},{46,44,118},wine,METAL,.4f,16,10);
            s.egg({d*263,-310+k*172,119},{7,7,4},milk,METAL,8,6);
        }
        spool(s,{d*78,-95,0},{d*78,-20,0},16,11,navy,METAL,8);
    }
    s.stick({-82,-13,0},{82,-13,0},16,navy,CLOTH,10);
    hoop(s,{6,-270,118},X*72,Y*72,8,navy,CLOTH);
    hoop(s,{6,-270,118},X*57,Y*57,6,carmine,CLOTH);
    for(int j=0;j<6;++j){
        float a=tau*j/6;
        s.stick({6,-270,122},V(6,-270,122)+V(sn(a),cs(a))*51,4,carmine,CLOTH,5);
    }
}
void dress(Stage&s, Madame r,bool proof) {
    float f=r.f;array<V,6> joints;int m=0;
    for(float d:{-1.f,1.f}){
        // The foot at the median of each stance is frozen in lobby coordinates.
        Frame foot=r.foot(d);V hip=r.base(d*103,r.hip.y,0);
        V knee=hinge(hip,foot.p,r.base.z+.16f*d*r.base.x,453,438);
        for(V q:{hip,knee,foot.p})joints[m++]=r.base.inverse(q);
        limb(s,hip,knee,79,wine,CLOTH,{{.89,.89},{1.02,1.02},{.88,.96},{.72,.7},{.7,.73}});
        limb(s,knee,foot.p,58,navy,CLOTH,{{1,1},{1.05,1.07},{1,.86},{.63,.65},{.57,.59}});
        {
            Local k(s,foot);
            s.grid(15,11,CLOTH,carmine,242,312,[](float u,float v){
                V q=knots<V>(u,{{2,2,-8},{39,47,-6},{46,51,-15},{55,39,-32},{51,26,-52},{31,23,-54},{2,2,-53}});
                return V(q.x*sn(tau*v),q.z+q.y*cs(tau*v),-64+218*u);
            });
            s.stick({0,-8,-31},{0,-79,-38},14,wine,CLOTH);
            if(!proof)hoop(s,{0,-14,73},X*47,Z*13,7,butter,METAL,14,4);
        }
    }
    {
        Local t(s,r.base); V hip=r.base.inverse(r.hip);
        int n=proof?22:72;
        s.grid(n,proof?8:21,CLOTH,[&](float i,float j){
            float a=tau*i,pleat=sn(12*a+j*1.23f)+.35f*sn(18*a-1.7f*j);
            float w=knots<float>(j,{189,257,262,283,327,341,387})*(1-.11f*j*r.bend)+12*j*pleat;
            float h=hip.y-309+118*r.bend;
            V p=hip+V(sn(a)*w,101-j*h+43*sq(j)*sn(a*3+f*.29f)*r.run,cs(a)*(w*.93f+45*sq(j))+sq(j)*(143*r.bend-59*r.gait)-73*r.run*j);
            // Inflate the cloth envelope around the moving knees at each hem station.
            V dir(sn(a),0,cs(a));float extent=0;
            for(int k:{0,1,3,4}){
                V l=joints[k],q=joints[k+1];
                float t=lin(l.y,q.y,p.y);
                V d=mix(l,q,t)-p;
                float extra=(dot(dir,d)+96)*S(266,87,abs(d.y));
                extent=max(extent,extra);
            }
            p+=dir*extent;
            V c=carmine;
            if(j>.81f)c=navy;
            if(j>.93f)c=wine;
            if(j>.86f&&j<.93f)c=butter;
            return Point(p,c*(.95f+.067f*pleat),i*1638,j*560);
        },true);
    }
    {
        Local t(s,r.body);
        s.grid(proof?18:44,proof?12:23,CLOTH,[&](float u,float v){
            V shape=knots<V>(v,{{238,192},{206,162},{164,129},{169,151},{197,164},{236,142},{183,127},{79,73}});
            float a=tau*u;
            V p={shape.x*sn(a),v*621-69,shape.y*cs(a)+46*g(v,.68f,.18f)};
            V c=(v>.18f&&v<.31f)?navy:carmine;
            if(v>.80f)c=wine;
            if(abs(a-pi)<.31f)c=wine;
            return Point(p,c,1413*u,622*v);
        },true);
        spool(s,{0,510,8},{0,646,18},66,61,pink,FACE,16);
        s.egg({0,523,0},{235,81,177},navy,CLOTH,28,10);
        if(!proof){
            for(int j=0;j<27;++j){
                float a=j*tau/27;s.egg({226*sn(a),482-19*cs(a),182*cs(a)+16},{15,16,17},milk,METAL,9,6);
            }
            for(int i=0;i<5;++i)s.egg({20,113+i*67.f,159+22*i-4.f*i*i},{16,16,9},butter,METAL,10,7);
            box(s,{0,83,139},{52,27,8},butter,METAL);
        }
    }
    {
        Local t(s,scale(r.head,1.15f));
        if(!proof){
            Player p{s};p.skull=r.head;p.light=true;p.skin=rgb(0xf7b784);p.rouge=carmine;p.flush=pink;p.brow=navy;
            p.gaze=mix(r.base(0,1540,1200),r.bag,window(57,71,116,135,f));
            p.blink=window(63,65,65,67,f)+window(119,121,121,123,f);
            p.arch=.3f+.81f*window(63,68,76,82,f);p.smile=.67f*S(123,139,f);p.pout=.52f*window(60,71,78,82,f);
            p.head();
        } else s.egg({0,0,0},{79,105,83},pink,FACE,16,10);
        s.egg({0,23,-50},{93,106,89},navy,HAIR);
        s.egg({0,0,-135},{66,59,62},navy,HAIR,18,11);
        for(float d:{-1.f,1.f}){
            if(!proof){
                s.egg({77*d,-23,4},{14,19,15},milk,METAL,13,8);
                hoop(s,{33*d,6,66},V(29,0,-7*d),Y*21,3.8f,navy,CLOTH,25,5);
            }
        }
        {
            Local k(s,pose({0,52,0},0,-.05f,-.16f));
            s.grid(proof?24:61,9,CLOTH,[&](float i,float j){
                float a=i*tau;
                V p(sn(a)*261*j,j*j*(24*sn(2*a+.4f)+12*cs(a)+15),cs(a)*205*j);
                return Point(p,j>.87f?butter:navy,i*1333,j*258);
            },true);
            rounded(s,{0,38,0},{125,77,121},carmine,CLOTH,.59f,26,14);
            spool(s,{0,24,0},{0,47,0},131,129,navy,CLOTH,34);
            s.egg({105,27,72},{41,46,39},butter,CLOTH,15,9);
            for(int j=0;j<2;++j)s.grid(19,5,CLOTH,[&](float u,float v){
                float w=sn(pi*u)*32*(v-.5f);
                V p=V(105,23,72)+V(94+52*j,206-44*j,-110)*u+V(33,-19,0)*sn(3*u)+V(w,-.5f*w,w);
                p.x+=17*sn(f*.24f+3*u)*u*u;
                return Point(p,j?milk:butter,u*222,v*33);
            });
        }
    }
    for(float d:{-1.f,1.f}){
        V shoulder=r.body(202*d,411,12);
        V hand=r.body(321*d,-46-98*r.run,95-186*d*r.gait);
        if(d>0)hand=mix(hand,r.bag,r.grip);
        else hand=mix(hand,r.head(-238,83,55),window(35,48,82,98,f)+window(99,111,119,137,f));
        V elbow=hinge(shoulder,hand,r.body.dir({d,-.62f,-.9f}),315,309);
        s.egg(shoulder,{97,89,103},carmine,CLOTH,16,10);
        limb(s,shoulder,elbow,83,carmine,CLOTH,{{.93,.93},{1,1},{.92,.87},{.79,.81},{.8,.74}});
        s.egg(elbow,{65,62,65},carmine,CLOTH,16,10);
        V cuff=mix(elbow,hand,.65f);
        limb(s,elbow,cuff,68,carmine,CLOTH,{{.94,.92},{1,1},{.92,.92},{1.09,1.07}});
        spool(s,cuff,mix(elbow,hand,.74f),79,74,butter,CLOTH,16);
        spool(s,mix(elbow,hand,.73f),hand,44,39,navy,CLOTH,13);
        s.egg(hand,{48,47,45},navy,CLOTH,16,10);
        if(!proof)for(int j=0;j<4;j++)s.egg(hand+V((j-1.5f)*18,-13,18),{12,32,29},navy,CLOTH,9,6);
    }
}
void doors(Stage&s,float f) {
    Local place(s,Frame{centre});
    spool(s,{0,0,0},{0,2210,0},57,57,navy,METAL,24);
    for(int j=0;j<4;++j){
        Local t(s,pose({},angle(f)+pi*(.25f+.5f*j)));
        box(s,{0,1090,1275},{19,1090,19},navy,METAL);
        box(s,{3,1090,1277},{12,1090,13},gold,METAL);
        for(float y:{61.f,2138.f})box(s,{0,y,637},{16,30,637},gold,METAL);
        for(float z:{90.f,1185.f})s.stick({0,911,z},{-87,911,z},15,navy,METAL);
        s.stick({-84,911,82},{-84,911,1192},16,gold,METAL);
    }
    for(float d:{-1.f,1.f}){
        spool(s,{1344*d,0,0},{1344*d,2220,0},86,86,navy,METAL,28);
        for(int i=0;i<4;++i)spool(s,{1344*d,17+i*42.f,0},{1344*d,41+i*42.f,0},117-i*7,117-i*7,gold,METAL);
    }
    for(int j=0;j<3;++j)hoop(s,{0,3,0},X*(1222+j*40),Z*(1222+j*40),6,j?gold:navy,METAL,113,5);
    spool(s,{0,2148,0},{0,2434,0},1465,1465,navy,METAL,76);
    for(int j=0;j<5;++j)hoop(s,{0,2160+52.f*j,0},X*1464,Z*1464,11,gold,METAL,97,6);
}
void saloon(Stage&s,float f){
    doors(s,f);
    for(int j=-9;j<=9;++j){
        float x=j*681;
        box(s,{x,1410,-2790},{342,1510,80},j%2?milk:butter,LAMP);
        box(s,{x-311,1470,-2690},{53,1580,166},navy,WALL);
        for(int i=0;i<4;++i){
            float l=x-288+129*i;
            box(s,{l,1355,-2524},{8,1490,22},gold,WALL);
        }
        for(int k=0;k<2;++k){
            float d=k?1:-1;
            s.stick({x,2011,-2521},{x+308*d,1621,-2521},17,navy,METAL);
            s.stick({x,1846,-2521},{x+288*d,1473,-2521},8,navy,METAL);
        }
        box(s,{x,225,-2380},{343,241,111},navy,WALL);
        box(s,{x,451,-2255},{343,34,31},gold,METAL);
    }
    for(int j=0;j<5;++j){
        float x=587+j*710;
        box(s,{x+330,1188,-834},{351,1488,42},sky,WALL);
        box(s,{x,1188,-822},{47,1488,92},navy,WALL);
        box(s,{x,1188,-719},{17,1488,12},gold,WALL);
        for(int k=0;k<4;++k){
            float o=x+94+k*158;
            box(s,{o,780,-771},{6,777,7},sapphire,WALL);
            s.stick({o,1977,-771},{x+355,1487,-771},9,navy,WALL);
        }
        box(s,{x+332,266,-722},{354,266,29},navy,WALL);
        box(s,{x+352,532,-668},{344,17,29},gold,WALL);
        box(s,{x+352,2015,-664},{356,20,29},navy,WALL);
        for(int j=0;j<4;++j)s.egg({x+101.f+j*150,1880,-672},{34,34,32},milk,LAMP,10,7);
    }
    quad(s,{},X*9400,Z*6300,navy,ARCH,16,18);
}
// Each exposure is printed through the real depth buffer of the entrance.
// Deeper plates are underprinted in cooler ink. Their overlaps darken.
vector<V> impressions(Stage&s,float f){
    int w=s.w/2,h=s.h/2;
    Stage p(w,h,1,0,'p');p.cam=s.cam;p.cam.lens/=2*s.ss;p.cam.w2=w*.5f;p.cam.h2=h*.5f;
    vector<V> ink(w*h);
    if(s.control)return ink;
    for(int age:{36,30,24,18,12,6}){
        p.verts.clear();p.tri.clear();
        Madame r(f-age);dress(p,r,true);p.raster<false>();
        float weight=.49f+.33f*S(37,6,age);
        for(int i=0;i<w*h;++i){
            auto hit=p.hits[i];
            if(hit.t<0)continue;
            auto u=p.surface(hit);
            float light=pos(dot(u.n,V(-.55f,.69f,.66f)));
            V dye=mix(rgb(0x021783),rgb(0x3383f8),light*sat(luma(u.c)/100));
            if(u.mat==FACE || u.mat==METAL)dye=sky;
            float opacity=weight*(.84f+.16f*sq(1-dot(u.n,u.view)));
            V deposit=(white-dye/255.f)*opacity;
            int x=i%w,y=i/w,k=x*2+y*s.w*2;
            if(s.z[k]<hit.depth*(1+.0002f))
                ink[i]=ink[i]+deposit*(white-ink[i]);
        }
    }
    return ink;
}
vector<V> puddles(Stage&s){
    int w=s.w/2,h=s.h/2;
    Stage b(w,h,1,0,'r');b.cam=s.cam;b.cam.lens/=2*s.ss;b.cam.w2=w*.5f;b.cam.h2=h*.5f;
    b.verts=s.verts;
    for(auto&t:s.tri)if(t.mat!=DUST&&t.mat!=ARCH)b.tri.push_back(t);
    for(auto&v:b.verts)v.p.y=-v.p.y;
    b.develop([&](Surface p,int x,int y){return p.c*.82f;});
    return b.blur(b.color,1,1);
}
void draw(Stage&s){
    float f=s.t*143;
    Madame r(f);
    V aim(-388+458*S(24,74,f),951,136);
    s.cam=View(s.W,s.H,V(-634+914*s.t,1471,6790)-Z*(326*S(96,138,f)),aim,1.205f);
    s.shadows(911,V(-3195,4612,2410),V(0,0,0),1.12f);
    saloon(s,f);int hero=s.tri.size();luggage(s,r);dress(s,r,false);int rain=s.tri.size();
    for(int i=0;i<844;++i){
        float t=frac(noise(i,44)-f*(.051f+.009f*noise(i,56)));
        float z=923+1384*noise(i,16);
        V p(-3700+7100*noise(i,33)+484*t,3264*t,z);
        s.stick(p,p+V(17,118,0)*(.24f+.74f*noise(i,29)),.82f+1.55f*noise(i,14),milk,DUST,4);
    }
    V L=unit(V(-.81f,.79f,.53f));
    s.develop([&](Surface u,int x,int y){
        if(u.mat==DUST)return mix(sky,milk,.71f);
        if(u.mat==LAMP)return u.c;
        V p=u.p,n=u.n;
        float v=satdot(n,u.view),l=dot(n,L);
        float vis=l>0?s.visibility(p+n*3,3):0;
        if(u.mat==ARCH){
            float grainy=grain(p.x*.005f,p.z*.026f);
            float tile=tor((p.x+p.z)*.001f+.003f*grainy),tile2=tor((p.x-p.z)*.001f);
            float gap=S(.463f,.49f,max(tile,tile2));
            float patch=S(20,1100,p.z)*(.7f+.1f*grainy);
            V c=mix(milk,sapphire,patch);
            if(max(tile,tile2)<.07f)c=gold;
            c=mix(c,navy,.7f*gap);
            c=mix(c,sky,S(-.08f,.785f,grainy)*S(180,819,p.z)*.50f);
            c=mix(c,navy,.45f*(1-vis));
            return c;
        }
        float bright=.63f+.32f*S(.01f,.2f,l)*vis+.10f*S(.68f,.77f,l);
        V c=u.c*bright+navy*(1-bright);
        if(u.mat==METAL)c+=milk*(.69f*S(.78f,.91f,satdot(n,unit(u.view+L))));
        if(u.mat==WALL)c=mix(c,u.c,.63f);
        if(u.mat==EYE||u.mat==GLINT)c=u.c;
        if(u.mat==CLOTH||u.mat==FACE)c=mix(navy,c,.76f+.24f*S(.07f,.26f,v));
        return c;
    });
    auto dyes=impressions(s,f),wet=puddles(s);
    auto pos=s.color;int w=s.w,h=s.h;
    // The two crossing panes contribute different reflected stripes.
    V poles[2]={yaw(X,angle(f)+pi*.25f),yaw(Z,angle(f)+pi*.25f)};
    float res=w/1024.f;
    for(int y=0;y<h;++y)for(int x=0;x<w;++x){
        float a=x/res,b=y/res;
        int i=x+y*w;
        float grainy=grain(.34f*a,.37f*b),rough=randpm(x,y);
        V c=pos[i];
        Hit point=s.hits[(y*s.W+x)*s.ss];
        if(point.t>=0&&s.tri[point.t].mat==ARCH){
            V q=s.surface(point).p;
            float g=grain(q.x*.002f,q.z*.023f);
            V glint=sample(wet,w/2,h/2,x*.5f+grainy*.45f,y*.5f+g*2);
            c=mix(c,glint,(.19f+.25f*S(-399,1177,q.z))*(.9f+.36f*g));
        }
        V tint=sample(dyes,w/2,h/2,.5f*x-.25f,.5f*y-.25f);
        if(point.t>=hero&&point.t<rain)tint*=.045f;
        c=c*(white-tint)+V(4,13,54)*tint+V(0,12,77)*tint.x;
        V ray=(s.cam.f.x*(x+.5f-w*.5f)-s.cam.f.y*(y+.5f-h*.5f))*(s.ss/s.cam.lens)-s.cam.f.z;
        for(auto n:poles){
            float t=dot(centre-s.cam.f.p,n)/dot(ray,n);
            if(t<500||t*s.z[i]>=1)continue;
            V p=s.cam.f.p+ray*t-centre;
            if(p.y<0||p.y>2135||sq(p.x)+sq(p.z)>sq(1250))continue;
            V u=unit(cross(Y,n));float stripe=dot(u,p)+p.y*.28f;
            float glint=window(-171,-159,-57,-43,stripe)+window(-4,2,18,21,stripe);
            c=mix(c,sky,.08f+.23f*sq(1-abs(dot(ray,n))));
            c=mix(c,milk,.32f*glint);
        }
        // Slight ink registration error and an engraved edge on contact boundaries.
        V rr=sample(s,pos,x+1.7f*res,y-.22f*res),bb=sample(s,pos,x-.80f*res,y+.6f*res);
        c.x+=.33f*(rr.x-pos[i].x);c.z+=.42f*(bb.z-pos[i].z);
        float seam=.16f*abs(luma(rr-bb));
        c+=white*(7*rough+8*grainy-seam);
        s.color[i]=c*V(1.013f,.99f,.95f);
    }
}
}
