#pragma once
#include "costumes.hpp"
namespace a{
using namespace actors;
constexpr V ink=rgb(0x101729),paper=rgb(0xfff9e9),verm=rgb(0xf2422e);
void portico(Stage&s){
    // Bright stone stair flight with deep joints. Flutes cut into tapering Doric shafts.
    Local l(s,pose({0,0,-1120},-.22f));
    plane(s,{0,940,-3110},X*7300,Y*1850,gray(157),WALL);
    for(int j=0;j<16;j++){
        float h=-380+48*j;
        box(s,{0,h,j*-120.f},{5000,24,120},bone,WALL);
        box(s,{0,h+21,123-j*120.f},{5000,5,10},gray(228),WALL);
        for(int i=-4;i<5;i++)box(s,{i*810.f+360*(j%2),h,120-j*120.f},{2.4f,20,2},gray(120),WALL);
    }
    for(int k=-4;k<=4;k++){
        Local col(s,pose({797.f*k+310,363,-1670}));
        box(s,{0,35,0},{265,36,265},bone,WALL);box(s,{0,77,0},{245,9,245},gray(221),WALL);
        for(int i=0;i<4;i++)band(s,Y*(102+30*i),X*(207-9*i),Z*(207-9*i),19-i*2,bone,WALL,60);
        s.grid(144,2,WALL,bone,1200,2230,[&](float u,float v){
            float a=tau*u,r=192-22*v+9*sq(cs(a*12));
            return V(r*sn(a),134+2230*v,r*cs(a));},true);
    }
}
void point(Stage&s,float lead,float aim,float wind){
    V shoulder={87,137,-78};
    V arm=unit(V(.35f+.65f*lead,-1+1.28f*lead+.15f*aim,.48f-.31f*lead));
    V wrist=shoulder+arm*(206+65*lead);
    V elbow=hinge(shoulder,wrist,{.32f,-1,.16f},145,132);
    sleeve(s,shoulder,elbow,wrist,34,cherry);
    Local hand(s,Frame{wrist,arm,unit(cross(Z,arm)),unit(cross(arm,cross(Z,arm)))});
    s.egg({21,0,0},{32,21,14},pale,FACE);
    float straighten=sat(lead*1.6f);
    for(int i=0;i<4;i++){
        float y=14.f-i*9,q=(i?0:straighten),b=1-i*.061f;
        digit(s,{{29,y,1},{51*b,y,3},{(65+6*q)*b,y+8*q,19-16*q},{(49+40*q)*b,y+11*q,26-24*q},{(35+61*q)*b,y+14*q,19-17*q}},5.7f);
    }
    digit(s,{{9,8,7},{24,13,14},{38,10+9*straighten,21},{48,1+13*straighten,21}},7.5f);
}
void family(Stage&s,float t,Frame grip,float lift,float glance,float pointCue,float wind){
    V target={-440+2390*glance,360+370*glance,1280};
    coat(s,{0,-99,0},218,356,gray(54),false);
    rod(s,{0,-164,0},{0,-45,0},49,pale,FACE);
    for(int j=0;j<3;j++)band(s,{0,-104+15.f*j,0},X*(77-j*6),Z*(71-j*6),17,cherry*.8f,CLOTH);
    // Wind carries a double-faced scarf away from its knot.
    s.grid(90,8,CLOTH,cherry,630,65,[&](float u,float v){
        float a=12*u-.078f*t,b=4.6f*u+.045f*t,twist=.39f*cs(a)+.86f*sn(b);
        return V(54+u*(497+42*wind),-116-123*u+u*(62*sn(a)+28*wind),25-90*u+39*sn(b)*u)+
              V(8*cs(a),38*cs(twist),38*sn(twist))*(2*v-1);});
    for(float d:{-1.f,1.f}){
        V thigh={d*82,-84,-113},knee={d*123,-108,79},boot={d*148,-245,147};
        sleeve(s,thigh,knee,boot,43,gray(89));
        Local shoe(s,pose(boot,.21f*d,-.16f,.1f*d));
        rounded(s,{0,-15,19},{36,35,65},.62f,cherry,CLOTH);
        rounded(s,{0,-42,22},{38,9,68},.53f,ebony,CLOTH);
        band(s,{0,11,0},X*36,Z*38,5,gray(231),CLOTH);
        for(int i=0;i<3;i++)rod(s,{-24,1-i*3.f,35+11.f*i},{24,1-i*3.f,35+11.f*i},3.6f,bone,CLOTH);
    }
    for(float d:{-1.f,1.f}){
        // Father keeps both hands braced around the shin.
        V wrist={d*206,-207,176};
        sleeve(s,{d*174,-176,8},{d*241,-383,144},wrist,61,gray(51));
        s.egg({d*179,-196,166},{33,48,30},pale,FACE);
        for(int i=0;i<4;i++){
            float y=-164-i*16.f;
            digit(s,{{d*190,y,166},{d*169,y,193},{d*131,y-3,195},{d*(105+i*4),y-7,174}},10);
        }
        digit(s,{{d*191,-191,165},{d*184,-162,140},{d*161,-137,122}},13);
    }
    float turn=S(83,111,t)-.21f*S(121,143,t);
    head(s,pose({0,0,26},-.11f+turn*.56f,-.04f-.09f*turn,-.06f+.088f*turn),1.f,{-250+turn*1730,190+430*turn,1350},t,0,.08f+.87f*S(90,125,t),.18f*turn,.69f*S(70,93,t),g(t,93,2.8f),wind);
    coat(s,{0,182,-105},111,257,cherry,true);
    rod(s,{0,154,-102},{0,238,-85},35,pale,FACE);
    for(int i=0;i<2;i++)band(s,{0,169+14.f*i,-90},X*(67-11*i),Z*(59-9*i),14,ebony,CLOTH);
    head(s,pose({9+glance*15,263+5*lift,-89},-.25f+.78f*glance,.10f-.18f*glance,.11f-.21f*glance),.81f,target,t,1,.42f+.49f*lift,.16f+pointCue*.72f,.29f+.48f*pointCue,g(t,74,2.1f)+g(t,134,2.6f),wind);
    point(s,pointCue,S(104,130,t),wind);
    V shoulder={-85,139,-80},wrist=grip(23,-18,-12);
    V elbow=hinge(shoulder,wrist,{-1,-1,.4f},151,139);
    sleeve(s,shoulder,elbow,wrist,34,cherry);
    Local h(s,grip);
    rod(s,{0,-56,0},{0,399,0},5.6f,gray(52),METAL);
    stroke(s,{{0,-45,0},{0,-85,0},{-19,-101,0},{-39,-91,0},{-42,-70,0}},8,ebony);
    s.egg({16,-2,-7},{16,24,14},pale,FACE);
    for(int i=0;i<4;i++){
        float y=16-i*10.f,k=g(t,43+i*3,6);
        digit(s,{{19,y,-7},{2,y,-11},{-11-8*k,y,-4},{-11-16*k,y,9},{4-24*k,y,13+16*k}},5.75f);
    }
    digit(s,{{24,-13,-10},{21,-12,8},{14,-3,16},{3,6,16}},8);
}
V gore(float u,float v,int i,float t){
    float a=(i+u)*tau/10+t*.0018f;
    float r=465*v*(1-.059f*sq(sn(pi*u))*sq(v));
    float sag=165*(.49f*sq(v)+.51f*powf(v,4.f));
    return {sn(a)*r,402-sag-(13*sn(pi*u)*sq(v))+21*sn(pi*u)*powf(v,7),cs(a)*r};
}
void wires(Stage&s,float t){
    for(int i=0;i<10;i++){
        auto rib=[&](float v){return gore(0,v,i,t);};
        s.tube(43,6,GLASS,gray(57),rib,2.5f);
        s.tube(24,6,GLASS,gray(31),[&](float u){return gore(u,1,i,t);},3.7f);
        rod(s,{0,248,0},rib(.48f),2,gray(36),GLASS,8);
        s.egg(rib(1),{5,8,5},ebony,GLASS,8,5);
    }
    rod(s,{0,391,0},{0,447,0},10,ebony,GLASS,12,5);
}
void run(Stage&s){
    float t=s.t,phase=t*.151f;
    float lift=S(16,108,t),wind=sn(.091f*t),bob=7*sn(phase)+2*cs(2*phase);
    float lean=-.041f+.113f*S(62,126,t)+.018f*wind;
    float tip=1.06f-.903f*lift+.035f*sn(phase*.6f)+.07f*g(t,120,8);
    Frame grip=pose({-171-14*wind,147+49*lift,133},-.061f,tip,.045f+.087f*lift);
    float track=S(0,143,t);
    s.cam=View(s.W,s.H,{116-268*track,10+82*track,1610-163*track},{-82+141*track,98+43*track,18},1.085f,{.049f,1,0});
    s.shadows(1230,{-1090,1470,1620},{0,47,0},1.97f);
    portico(s);
    Frame root=pose({18*sn(phase*.5f),bob,8*cs(phase)},0,0,-lean);
    {
        Local walk(s,root);
        family(s,t,grip,lift,S(61,84,t),S(71,106,t),wind);
        Local parasol(s,grip);wires(s,t);
    }
    s.raster<true>();s.raster<false>();
    vector<V> base(s.W*s.H,paper);
    vector<float> depth(s.W*s.H);
    float pscale=1024.f/s.W;
    for(int y=0;y<s.H;y++)for(int x=0;x<s.W;x++){
        int k=y*s.W+x;auto h=s.hits[k];
        if(h.t<0)continue;
        depth[k]=h.depth;auto q=s.surface(h);
        float exposure=pos(dot(q.n,unit(s.light.f.p-q.p)));
        float shade=.57f+.48f*exposure*s.visibility(q.p,1.78f);
        if(q.mat==WALL)shade=.64f+.42f*pos(dot(q.n,unit(V(-1,1,.22f))));
        float tone=sat((luma(q.c)*shade-33)/193);
        if(q.mat==WALL)tone=.79f+tone*.23f;
        bool red=q.mat==CLOTH&&q.c.x>q.c.y*2;
        if(red)tone=sat((q.c.x*shade-56)/150.f);
        if(q.mat==FACE)tone=sat(tone*.88f+.14f);
        if(q.mat==EYE)tone=S(59.f,146.f,luma(q.c));
        if(q.mat==GLINT)tone=1;
        float outline=crease(s,x,y,.013f,max(1,int(1.45f/pscale)));
        if(q.mat==WALL){
            float nearest=h.depth;
            if(x>3&&y>3&&x<s.W-4&&y<s.H-4){for(int j:{-3,3,-3*s.W,3*s.W})nearest=max(nearest,s.hits[k+j].depth);}
            outline=std::max(outline*.35f,.93f*S(.00038f,.00052f,nearest));
        }
        tone*=1-outline*.93f;
        float pitch=q.mat==WALL?4.9f:(q.mat==FACE||q.mat==EYE||q.mat==LIPS?3.19f:5.2f);
        float tonePrint=s.control?tone:dots((x*.88f+y*.475f)*pscale/pitch,(y*.88f-x*.475f)*pscale/pitch,tone,.52f*pscale/pitch);
        base[k]=mix(ink,red?verm:paper,tonePrint*.84f+tone*.16f);
    }
    resetGeometry(s);
    // The UV sheet is cut into ten gores. Dots open into real lines of sight.
    Local shell(s,root.child(grip));
    for(int i=0;i<10;i++)s.grid(20,34,GLASS,[&](float u,float v){
        V q=gore(u,v,i,t);
        float patch=1.0f-.17f*sn(pi*u)+.19f*sq(v);
        return Point(q,{patch,v,u},(q.x*.84f+q.z*.543f)/14,(q.z*.84f-q.x*.543f)/14);});
    s.raster<false>();s.color.assign(s.w*s.h,{});
    float bright=S(12,62,t);
    for(int y=0;y<s.H;y++)for(int x=0;x<s.W;x++){
        int i=x+y*s.W;V c=base[i];auto h=s.hits[i];
        if(h.t>=0&&h.depth>depth[i]){
            auto q=s.surface(h);
            float l=sat(.5f+.5f*dot(q.n,unit(V(-.78f,1,.43f))));
            float k=sat(1.033f+.4f*(q.c.x-1)-.35f*sq(l)-bright*(.57f+.161f*q.c.y)+.27f*S(.94f,1,q.c.y));
            k=clamp(k,.081f,1.f);
            float footprint=.57f/(14*h.depth*s.cam.lens*max(.08f,dot(q.n,q.view)));
            c=mix(c,ink,s.control?k:dots(q.u,q.v,k,footprint));
        }
        s.color[x/s.ss+(y/s.ss)*s.w]+=c*(1.f/(s.ss*s.ss));
    }
    grain(s,6.2f,.013f);
}
}
