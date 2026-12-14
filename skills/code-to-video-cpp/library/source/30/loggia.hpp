#pragma once
#include "tailor.hpp"
namespace loggia{
using namespace tailor;
constexpr V pietra=rgb(0xa78d73),ivory=rgb(0xffedce),verdigris=rgb(0x4a6860),umber=rgb(0x794829),gold=rgb(0xf6c56e),earth=rgb(0xc2774d);
struct Set{
 Stage&s;float t;
 void column(V p,float k){
    Local a(s,sized(pose(p),k));
    for(int j=0;j<3;j++)box(s,{0,42+68.f*j,0},{358-27.f*j,37,358-27.f*j},j==1?verdigris:pietra,BLOCK);
    turn(s,{},{{205,294},{219,305},{246,305},{276,254},{300,254},{319,270},{340,245},{363,245},{392,228},{500,220},{1390,205},{2150,176},{2170,196},{2214,211},{2244,203},{2267,242},{2341,261},{2384,291}},pietra*1.18f,BLOCK,32);
    for(int j=0;j<2;j++)box(s,{0,2408+56.f*j,0},{318+15.f*j,29,318+15.f*j},j==0?verdigris:pietra*1.35f,BLOCK);
    for(int i=0;i<12;i++){
        float a=tau*i/12;
        V v(sn(a),0,cs(a));
        lace(s,8,BLOCK,pietra*1.25f,[&](float u){return v*(224+49*u*u)+Y*(2211+149*u);},34,6);
    }
 }
 void arch(Frame f,float radius,float depth,bool round){
    Local a(s,f);
    float r=radius;
    s.grid(44,1,BLOCK,ivory*.85f,r*pi,depth,[&](float u,float v){float t=u*pi;return V(-r*cs(t),r*sn(t),(v-.5f)*depth);});
    for(float d:{-1.f,1.f}){
        s.grid(44,1,BLOCK,pietra*1.22f,r*pi,4570,[&](float u,float v){float a=u*pi;return V(-r*cs(a),mix(r*sn(a),r+640,v),d*depth*.5f);});
        for(int i=0;i<4;i++){
            float w=i==0?34:i==1?68:i==2?28:19;
            float rad=r+17+i*67.f;
            s.tube(43,7,BLOCK,i==1?pietra:i==3?verdigris:pietra*1.37f,[&](float u){float a=pi*u;return V(-rad*cs(a),rad*sn(a),d*(depth*.5f+8));},w);
        }
        if(round)for(int i=0;i<21;i++){
            float a=pi*(i+.5f)/21;
            V p(-cs(a),sn(a),0);
            s.stick(p*(r+23)+Z*(d*(depth*.5f+35)),p*(r+185)+Z*(d*(depth*.5f+35)),5,pietra*.71f,BLOCK,5);
        }
    }
    box(s,{0,r+410,0},{r+71,51,depth*.61f},pietra*.9f,BLOCK);
 }
 void cortile(){
    s.grid(15,34,TILE,ivory,21000,27500,[&](float u,float v){return V((u-.5f)*21000,0,3100-27500*v);});
    for(int i=0;i<6;i++){
        float z=1200-3380.f*i;
        for(float d:{-1.f,1.f}){
            column({d*2190,0,z},1);
            arch(pose({d*2190,2492,z-1690},1.5707963f),1690,432,i<2);
            for(int j=0;j<3;j++)box(s,{d*(2190+2510+320*j),395+92.f*j,z-1690},{908,268,1700},pietra*(.87f+.14f*j),BLOCK);
            if(i%2==0){column({d*6570,0,z},1);arch(pose({d*4380,2492,z},0),2190,393,false);}
        }
        if(i>0)arch(pose({0,2492,z}),2190,379,i<3);
    }
    // Barrel courses converge on a distant, sunlit campanile.
    s.grid(42,15,BLOCK,rgb(0xcbbfa4),6380,18100,[&](float u,float v){float a=u*pi;return V(2411*cs(a),2492+2411*sn(a),2111-18100*v);});
    for(int j=0;j<5;j++){
        float z=-17100-3310*j;
        V c=mix(rgb(0x627454),rgb(0x76a1bf),j*.22f);
        s.grid(110,2,WALL,c,45000,4300,[&](float u,float v){
            return V((u-.5f)*45000,-2300+v*(3010+531*j+201*sn(u*37+j*3)+749*wash(8*u,j)),z-140*sn(60*u));
        });
    }
    for(int i=0;i<51;i++){
        float x=randpm(i,31)*18300,y=noise(i,77)*970,z=-17101-3000*noise(i,71);
        if(i%3){
            s.egg({x,y+580,z},{130,600+580*noise(i,9),158},rgb(0x486438),SHRUB,11,8);
        }else{
            box(s,{x,y,z},{640,693,520},ivory,BLOCK);
            turn(s,{x,y+691,z},{{0,920},{430,7}},earth,BLOCK,4,pose({},pi/4));
        }
    }
    for(float x:{-1520.f,3550.f}){
        box(s,{x,1350,-18420},{357,1350,380},ivory,BLOCK);
        for(int i=0;i<3;i++)box(s,{x,1640+471.f*i,-18420},{393,39,395},pietra,BLOCK);
        for(int j:{-1,1})for(int i=0;i<2;i++)box(s,{x+j*140,1870+462.f*i,-18032},{62,137,10},verdigris,BLOCK);
        turn(s,{x,2700,-18420},{{0,625},{850,8}},earth,BLOCK,4,pose({},pi/4));
    }
 }
 void waves(V c){
    // Drill into the overhang, then chase two unequal grooves down a spiral.
    s.egg({0,44,-32},{78,67,78},c,STONE,43,28);
    s.egg({0,10,-58},{70,68,52},c,STONE,35,19);
    for(int d:{-1,1})for(int level=0;level<3;level++){
        for(int j=0;j<8;j++){
            float u=(j+.25f*level+.3f)/8;
            float a=d*(.053f+2.47f*u);
            float th=noise(j,level,d)*2.8f;
            V n(sn(a),0,cs(a)),e(cs(a),0,-sn(a));
            float r=14.8f+1.7f*cs(4*j+level);
            float lift=53-72*u*u+27*level+5*sn(j*1.4f+level)+4*sn(14*u);
            V centre=n*(73+5*sn(pi*u)-level*level*6)-Z*10+Y*lift;
            auto form=[&](float v){
                float k=v*5.6f+th;
                return centre+(e*(d*sn(k)+.24f)+Y*cs(k))*r*(1.42f-1.21f*v)+n*(5+v*9+3*sn(v*pi));
            };
            auto normal=[&](float v,float angle){
                V dir=unit(form(v+.002f)-form(v-.002f));
                V across=unit(cross(dir,n));
                return unit(cross(across,dir))*cs(angle)+across*sn(angle);
            };
            auto rad=[&](float v){
                return (12-9.8f*v)*(.07f+.93f*bevel(sat(min(v,1-v)*8)));
            };
            s.grid(19,25,STONE,[&](float u,float v){
                float t=tau*u;
                float g=(.96f+.062f*sn(7*t+.8f*sn(5*v))-.051f*cs(4*t));
                return Point(form(v)+normal(v,t)*(g*rad(v)),c*(.77f+.23f*g),u*67,v*74);
            },true);
            for(float t:{-.69f,.47f})lace(s,25,STONE,c,[&](float v){return form(v)+normal(v,t-.16f*sn(v*pi))*(rad(v)*1.01f);},.81f,5);
        }
    }
 }
 void laurel(){
    for(float d:{-1.f,1.f}){
        auto spine=[&](float u){
            float a=d*(.19f+2.69f*u);
            return V(94*sn(a),83-54*u+16*sn(pi*u),93*cs(a)-9);
        };
        s.tube(32,7,STONE,ivory,spine,4.8f);
        for(int i=0;i<12;i++){
            float v=i*.071f+.037f;
            V p=spine(v),e=unit(spine(v+.002f)-p),n=unit(p*V(1,0,1)),b=unit(cross(e,n));
            for(float h:{-1.f,1.f}){
                V axis=unit(e+h*b*.74f+n*.35f);
                s.grid(9,5,STONE,[&](float u,float w){
                    float k=2*w-1;
                    V point=p+axis*(32*u)+unit(cross(axis,n))*(k*7*sn(pi*u))+n*(sn(pi*u)*(7-2*abs(k)));
                    return Point(point,ivory*(.94f+.06f*abs(k)),u*36,w*20);
                });
            }
        }
    }
 }
 void rope(V p,V q,float radius=18){
    V n=unit(q-p);Frame f=poles(p,n);float L=len(q-p);
    s.stick(p,q,radius*.93f,rgb(0xc79449),BRAID,10);
    for(int i=0;i<3;i++)s.tube(126,6,BRAID,i==0?gold:rgb(0xd69a4d),[&](float u){
        float a=27*u*tau+i*2.0943951f;
        return f(sn(a)*radius*.57f,L*u,cs(a)*radius*.57f);
    },radius*.51f);
 }
 void head(Frame mount,Frame skull){
    auto st=s.tri.size();
    {
        Local l(s,skull);
        Player p{s};p.statue=true;p.age=.14f;p.makeup=.01f;p.skin=ivory;p.rouge=ivory;p.brow=ivory;p.flush=ivory;p.gaze={0,0,3401};
        p.open=.96f;p.smile=.09f;p.skull={};p.bridge=1.04f;p.wide=.21f;
        turn(s,{0,-123,-16},{{0,59},{3,66},{9,66},{11,59},{45,44},{81,47},{114,52}},ivory,STONE,61,{},.9f);
        p.head();waves(ivory);laurel();
    }
    for(int i=st;i<s.tri.size();i++)s.tri[i].mat=s.tri[i].mat==EYE?MARBLE:STONE;
    {
        Local l(s,mount);
        box(s,{0,-871,0},{839,57,575},umber,PLANK);
        for(float d:{-1.f,1.f}){
            box(s,{0,-900,d*525},{907,76,86},umber*1.12f,PLANK);
            for(float h:{-1.f,1.f}){
                V p(793*d,-855,h*518);
                box(s,p,{59,97,100},rgb(0x79503a),METAL);
                s.egg(p+Z*104,{23,23,12},gold,METAL,10,6);
                for(int i=0;i<3;i++)ring(s,p+X*(22*(i-1)),X,128,13,rgb(0xdcb976),BRAID,22,Y,.96f);
            }
        }
        // The double-ended carrying irons are integral with the litter.
        // A horizontal shaft gives each working hand a separate purchase.
        for(float d:{-1.f,1.f}){
            for(int k:{-1,1}){
                float x=788*d,base=-792,top= k>0?-411:-568,z=k>0?317:-118;
                for(float h:{-1.f,1.f}){
                    V a(x,base,z+86*h),b(x,top,z+86*h);
                    box(s,(a+b)*.5f,{24,(top-base)*.5f,23},umber*1.06f,PLANK);
                    for(float u:{.03f,.83f})box(s,mix(a,b,u),{30,12,31},gold*.85f,METAL);
                    s.egg(b,{26,28,29},umber*1.19f,PLANK,9,7);
                }
                V h(x,top,z);
                s.stick(h-Z*123,h+Z*123,18,umber*1.52f,PLANK,17);
                for(float u:{-1.f,1.f})s.egg(h+Z*(127*u),{24,24,8},gold,METAL,12,8);
            }
        }
        for(int i=0;i<4;i++){
            V p(-626+417.f*i,-775,0);
            box(s,p,{83,42,479},rgb(0x99805b),PLANK);
        }
    }
    for(float d:{-1.f,1.f})for(float h:{-1.f,1.f}){
        V a=mount(d*795,-809,d>0? -379+182*h : h*562);
        V b={d*(d>0?1640.f:880.f),4960,h*850-430};
        if(d>0){b.x=-1730+113*h;b.z=-355+h*284;}
        rope(a,b,21);
    }
 }
 void man(float d,Frame mount,Frame skull,float settle,float meet){
    bool young=d>0;
    // The load reaches the handles first. Ankles, knees and hips yield
    // about four frames later. Only the younger mason follows the gaze.
    float contact=S(37,59,t),watch=S(88,104,t);
    float strain=g(t,73+(young?2:-1),10)+.28f*g(t,91,11),breathe=sn(t*.14f);
    float depth=young?186:253;
    float x=(young?1142:1262)-(young?134.f:173.f)*contact+(young?232.f:142.f)*strain-(young?301.f:28.f)*meet;
    float high=(young?1488:1444)-322*strain+10*breathe+53*meet;
    V head(d*x,high,depth+5+276*strain-87*meet);
    float yawing=-d*((young?1.08f:.91f)+.11f*settle+.26f*meet);
    Frame face=pose(head,yawing,.42f-.52f*watch-.014f*meet+.089f*strain,-d*(.064f-.23f*strain));
    V hip(d*(1187+172*strain-131*meet),796-strain*252+(young?37:0),depth+58+158*strain);
    V neck=head+V(d*57,-148,-27);
    V axis=unit(neck-hip);
    float yawTorso=-d*(young?.93f:1.02f);
    Frame body=poles(hip-axis*201,axis,yaw(Z,yawTorso));
    V coat=young?rgb(0xbd3020):rgb(0x245698),arm=young?rgb(0xf1d6af):rgb(0xd9993d),skin=young?rgb(0xffb680):rgb(0xd98b5b);
    V hair=young?rgb(0x5c3117):rgb(0x341811);
    torso(s,body,len(neck-hip)+201,young?204:216,1,coat,gold,.56f,.751f);
    for(float h:{-1.f,1.f}){
        V foot=V(d*(1230+348*h),0,depth+114+245*h);
        V joint=hip+yaw(X*(h*84*d),yawTorso);
        V knee=elbow(joint,foot+Y*101,V(-d*.78f,0,.13f+h*1.03f),424,418);
        V hose=young?rgb(0x213f66):rgb(0x882d21);
        int first=s.verts.size();
        sleeve(s,joint+Y*21,knee-Y*42,96,hose,CLOTH,.41f);
        // The jerkin covers the upper thigh, including the fold raised by
        // the forward knee. Keep its dye at any exposed overlap.
        for(int i=first;i<int(s.verts.size());i++){
            auto& v=s.verts[i];
            float h=dot(v.p-body.p,body.y);
            v.c=mix(v.c,coat,S(-7,9,h));
        }
        sleeve(s,knee+Y*47,foot+Y*48,74,hose,CLOTH,.21f);
        boot(s,foot,-d,rgb(0x693521));
    }
    Player p{s};p.skull=face;p.root=neck-axis*56;
    p.skin=skin;p.flush=rgb(0xd67550);p.rouge=rgb(0xad4437);p.brow=hair;p.iris=rgb(0x40402b);
    p.age=young?.15f:.99f;p.light=true;p.makeup=0;p.wide=young?.03f:.49f;p.leanness=.23f;
    p.frown=.99f*strain+.21f-.18f*watch;p.arch=.51f*watch-.15f*strain;p.laugh=.32f*meet+.41f*strain;p.open=.91f+.16f*meet-.43f*strain;
    p.smile=-strain*.31f+.14f*meet;p.blink=g(t,70+3*d,2.4f)+g(t,114+d*4,2.7f);
    p.gaze=mix(mount(d*763,-817,521),skull(-27,6,68),S(83,94,t));
    p.neck(1.37f);band(s,neck-axis*14,neck+axis*39,89,ivory,gold);
    {
        Local local(s,sized(face,1.17f));p.head();locks(s,p,hair,hair*1.65f,young?14:0);
        if(!young)beard(s,p,hair,51);
        V hat=young?rgb(0x891715):rgb(0x75251c);
        s.grid(50,21,CLOTH,[&](float u,float v){
            float a=tau*u,r=section(v,{{0,81},{.13f,87},{.17f,89},{.32f,101},{.61f,108},{.8f,91},{1,.1f}});
            return Point(V(sn(a)*r+24*d*v,53+81*v+9*sn(a)+7*cs(6*a)*sn(pi*v),cs(a)*r-16-21*v),hat*(.96f+.13f*sn(7*a+2*v)),a*90,83*v);
        },true);
        for(float k:{0.f,7.f})s.tube(45,5,GOLD,gold,[&](float u){float a=tau*u;return V(89*sn(a),54+9*sn(a)+k,89*cs(a)-16);},1.8f);
    }
    for(float h:{-1.f,1.f}){
        V shoulder=body(d*h*139,len(neck-hip)+138,25+contact*(1-meet)*46);
        bool reach=h>0;
        V iron=mount(d*788,reach?-411:-568,reach?317:-118);
        V axis=mount.z;
        V normal=unit(mount.x*d*.69f+mount.y*.724f);
        V fingers=unit(-mount.x*d*.724f+mount.y*.69f);
        float grab=S(54+(reach?0:3),64+(reach?0:3),t);
        // Roll the palm onto the handle from the near side. The gap at
        // the middle phalanx closes as the wrist drives over the shaft.
        V palm=iron+normal*(32+41*(1-grab));
        V wrist=palm-fingers*72;
        V offered=shoulder+unit(V(-d*(.84f+.11f*sn(t*.061f)),-.23f-.24f*h,-.5f+h*.17f))*397;
        wrist=mix(offered,wrist,contact);
        
        if(len(wrist-shoulder)>645)wrist=shoulder+unit(wrist-shoulder)*645;
        V bend=elbow(shoulder,wrist,V(d*.55f,-1,h*.91f),339,309);
        V front=unit(wrist-bend);
        sleeve(s,shoulder-unit(bend-shoulder)*68,bend+unit(bend-shoulder)*65,96,coat,CLOTH,1.25f,Z,.22f);
        band(s,mix(shoulder,bend,.6f),mix(shoulder,bend,.72f),99,gold,coat);
        sleeve(s,bend-front*52,wrist-front*10,69,arm,CLOTH,.93f,Z,.21f);
        band(s,wrist-front*48,wrist+front*1,48,young?coat:ivory,gold);
        Frame grip=poles(wrist,fingers,normal);
        Glove glove{s,grip,skin,1.08f,h*d};glove.spread=.21f-.15f*grab;glove.thumb=.18f+.61f*grab;
        float cl=.067f+1.083f*grab;
        glove.poseHand({cl,cl*1.04f,cl*1.14f,cl*1.18f});
    }
 }
 void build(){
    float arrive=S(0,79,t),brake=g(t,70,10),settle=S(65,98,t),meet=S(99,140,t);
    float travel=S(0,143,t);
    float dolly=S(72,143,t);
    s.cam=View(s.W,s.H,{327*dolly,1369+117*dolly,5460-1120*travel-2320*dolly},{354*dolly,1151+311*dolly,-45},.884f+.135f*dolly);
    s.shadows(1536,{4170,5910,6370},{0,1140,-380},2.27f);
    s.def=rgb(0xc8d8d1);cortile();
    V centre(-299+274*arrive+92*brake-32*g(t,87,9),1629-94*arrive-212*brake+43*g(t,83,8)-19*g(t,94,9),-1950+1945*arrive+306*brake-70*g(t,84,7)+39*g(t,96,7));
    Frame mount=pose(centre,.028f+.054f*brake,.036f*sn(.064f*t),-.14f+.123f*arrive+.112f*brake-.028f*g(t,84,9));
    Frame skull=mount.child(sized(pose({},.36f+.78f*arrive+.13f*brake,.085f+.06f*brake),6.83f));
    head(mount,skull);
    for(float d:{-1.f,1.f})man(d,mount,skull,settle,meet);
 }
 V model(Surface a,int x,int y){
    auto [p,n,c,v,u,w,m]=a;
    V key=unit(s.light.f.p-p);
    float r=dot(n,key),q=sat(dot(n,v)),d=len(p-s.cam.f.p),f=sat(-p.z/15000);
    float active=S(-1450,-1080,p.z);
    float occ=r<=0?1:s.pcf(p,n,2.55f,1.78f);
    if(m==TILE){
        float x=p.x/651,z=p.z/651,e=max(abs(frac(x)-.5f),abs(frac(z)-.5f));
        int i=floorf(x),j=floorf(z);
        V stone=((i+j)&1)?ivory:earth;
        c=mix(stone,verdigris,S(.4f,.413f,e));c=mix(c,ivory,S(.44f,.453f,e));
        c=mix(c,rgb(0x7a5434),S(.491f,.5f,e));
        if(abs(frac(x)-.5f)+abs(frac(z)-.5f)<.17f)c=((i+j)&1)?earth:ivory;
        c*=.951f+.055f*noise(i,j);
        for(float a:{-1.f,1.f})for(float h:{-1.f,1.f})c*=1-.53f*bell((p.x-a*(1230+348*h))/177)*bell((p.z-364-h*245)/252);
    }
    if(m==GLINT)return c;
    if(m==WALL||m==SHRUB)return mix(c,rgb(0xb6d0d1),.38f+.37f*S(17000,35500,d));
    if(m==MARBLE){
        float radius=sqrt(sq(u-.11f)+sq(w-.08f));
        c=V(243,232,213)*(.992f-.26f*g(radius,.94f,.068f)-.41f*S(.54f,.29f,radius)-.11f*S(.94f,.76f,radius)+.16f*g(radius,.73f,.09f)*w);
    }
    if(s.control)return c*(.39f+.72f*pos(r)*occ)+white*(18*powf(pos(dot(n,unit(key+v))),23.f));
    if(m==STONE){
        float seam=ink(u*.043f,w*.058f);
        c=V(245,236,219)*(.967f+.046f*seam-.049f*g(seam,-.41f,.073f));
    }
    if(m==BLOCK)c*=.96f+.064f*ink(p.x*.01f+p.z*.013f,p.y*.01f);
    if(m==PLANK)c*=.87f+.126f*wash(p.x*.005f,p.y*.081f);
    if(m==BRAID)c*=.91f+.124f*sn(2.1f*u+.21f*w);
    float unlit=1-occ;
    float diffuse=sat(.50f+.50f*dot(n,unit(V(.73f,.68f,.51f))));
    float bounce=pos(dot(n,unit(V(-.46f,.13f,1))));
    float tone=sat(.069f+.56f*pos(r)*occ+.18f*diffuse+.18f*bounce+.16f*pos(n.y)-unlit*.061f);
    float flesh=(m==FACE||m==LIPS);
    float silver=m==STONE||m==MARBLE;
    if(silver)tone=sat(.048f+.44f*diffuse*diffuse+.21f*bounce+.30f*pos(r)*occ+.18f*pos(n.y));
    if(flesh)tone=sat(.015f+tone*.79f+.34f*powf(bounce,1.6f)+.09f*occ);
    V bole=mix(rgb(0x492516),rgb(0x574634),silver);
    V shade=c*V(.47f,.41f,.44f)+bole*.12f;
    V wine=c*V(.94f,.78f,.66f)+V(18,10,7);
    V light=c*V(1.21f,1.08f,.91f)+V(21,16,11);
    V out=mix(shade,wine,S(.024f,.67f,tone));
    out=mix(out,light,S(.47f,1,tone));
    out+=V(35,31,25)*sq(1-q)*(.44f+.52f*sat(r));
    out+=V(8,17,32)*sat(-r+.19f)*(.36f+.64f*pos(n.y));
    out+=V(21,7,3)*flesh*g(tone,.49f,.21f);
    if(m==GOLD||m==METAL||m==EYE)out+=V(136,121,76)*powf(pos(dot(n,unit(v+key))),24.f)*occ;
    if(m==BLOCK||m==TILE)out*=.75f+.21f*active+.15f*sn(p.z*.00184f+1.12f+p.x*.00081f);
    float brush=wash(u*.11f,w*.42f)+.54f*wash(.25f*u,.91f*w);
    out+=V(5.1f,4.1f,3.6f)*brush;
    // Verdaccio through the midtones, aerial perspective in the distance.
    V air=mix(rgb(0x75a2bf),rgb(0xe5d6b5),S(4000,-900,p.y));
    return mix(out,air,.79f*S(200,14500,-p.z));
 }
 void finish(){
    s.proof([&](Surface a,int x,int y){return model(a,x,y);});
    if(!s.control)grade(s,.128f,.62f,3.86f,.125f,.53f);
 }
};
void run(Stage& s){Set pic{s,s.t};pic.build();pic.finish();}
}
