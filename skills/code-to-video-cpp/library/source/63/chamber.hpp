#pragma once
#include "cast.hpp"
namespace chamber {
using namespace cast;
constexpr V brass=rgb(0xffbb30),red=rgb(0xe5191a),coal=rgb(0x101224),cream=rgb(0xfff4d6),skin=rgb(0xc17e4d),pin(-331,130,930);
constexpr float fieldWidth=1080;
void brassBell(Stage& b,V root,V path,float radius){
    Local h(b,vertical(root,path));
    b.grid(32,16,METAL,[&](float u,float v){
        float a=tau*u,r=radius*(.167f+.31f*sq(v)+.53f*pow8(v));
        return Point(V(sn(a)*r,v*len(path),cs(a)*r),brass*(.63f+.37f*v),u*radius*6,v*len(path));
    },true);
    ring(b,Y*len(path),X*radius,Z*radius,.86f,cream,METAL,28,5);
    b.grid(32,11,METAL,[&](float u,float v){
        float a=tau*u,r=radius*v;
        return Point(V(sn(a)*r,len(path)-(1-v)*radius*.51f,cs(a)*r),mix(coal,brass,S(.19f,.88f,v)),u*radius*6,v*radius);
    },true);
}
void musician(Stage& b,float x,int k,float t){
    float scale=1+randpm(k,25)*.08f;
    float step=t/10+k*.07f,beat=cs(pi*step),up=1.8f*sq(sn(pi*step));
    Local l(b,scale==1?pose({x,-70,0}):Frame{V(x,-70,randpm(k,31)*14),X*scale,Y*scale,Z*scale});
    for(float d:{-1.f,1.f}){
        float cycle=frac((step+(d==1?1:0))*.5f),q=2*frac(cycle);
        float progress=q<=1?q:1-S(1,2,q);
        V foot(-20+40*progress,5+15*pos(-sn(pi*q)),d*7);
        V hip(0,57+up,d*6),knee=hinge(hip,foot,-X,30,29);
        limb(b,hip,knee,foot,7,5.2f,4.1f,coal,CLOTH,true,8);
        b.stick(hip+Z*(6*d),knee+Z*(5*d),.78f,brass,CLOTH,5);
        b.stick(knee+Z*(5*d),foot+Z*(4*d),.71f,brass,CLOTH,5);
        b.egg(foot+V(-4,-1,0),{9,4.1f,4.5f},coal,LEATHER,10,7,pose({},0,0,-beat*d*.18f));
    }
    Local bob(b,pose({0,up,0},0,0,.026f*beat));
    b.grid(19,11,CLOTH,red,70,48,[&](float u,float v){
        float r=10+2*sq(2*v-1)+4*S(.69f,.89f,v)-9*S(.89f,1,v);
        return V(r*sn(tau*u),47+v*46,r*cs(tau*u));
    },true);
    b.stick(Y*65,Y*68,11.6f,cream,CLOTH,18);
    b.stick(V(8,87,11),V(-8,67,9),2.35f,cream,CLOTH,6);
    for(int j=0;j<5;j++)b.egg({-10,70+4.f*j,6},{1,1,1},brass,METAL,6,4);
    b.egg({-1,98,0},{9,11,8.6f},skin,FACE,13,9);
    b.egg({-9,98,3},{3,3,2},skin,FACE,8,5);
    b.egg({-7,101,6},{1,1,1},coal,LASH,6,4);
    b.stick({0,103,0},{0,120,0},10.5f,coal,CLOTH,16);
    b.egg({-6,103,0},{12,1.9f,10},coal,LEATHER,13,6);
    b.stick({0,115,0},{0,118,0},10.85f,brass,METAL,18);
    b.egg({0,120,0},{11,2,11},coal,CLOTH,14,5);
    for(int i=0;i<5;i++)b.tube(8,5,CLOTH,i==2?red:cream,[&](float v){return V(-4+v*(6+i*2+4*beat),120+15*sn(v*1.94f)+v*i*.9f,v*(i-2));},[&](float v){return .38f+1.82f*sn(pi*v);});
    bool drum=k%3==1||k%3==-2;
    for(float d:{-1.f,1.f}){
        V p(0,83,d*12),q(-11,67,d*14),hand(-21+4*d,91+2*beat,d*5);
        if(drum)hand=V(-22,75+d*beat*7,d*13);
        limb(b,p,q,hand,6.1f,5,4,red,CLOTH,false,7);
        b.stick(mix(q,hand,.74f),hand,4.44f,brass,METAL,8);
        b.egg(hand,{4.4f,4.2f,4.2f},cream,CLOTH,8,6);
        if(drum){
            V end(-36,68+10*(1+d*beat),d*5);
            b.stick(hand,end,.93f,cream,WOOD,5);
            b.egg(end,{2.4f,2.4f,2.4f},cream,CLOTH,6,4);
        }
    }
    if(drum){
        Local l(b,pose({-29,55,0},.22f,0,-.14f));
        cylinder(b,-Y*11,Y*11,17,red,CLOTH,19);
        for(float d:{-1.f,1.f})cylinder(b,Y*(10*d),Y*(13*d),17.7f,cream,METAL,19);
        for(int i=0;i<12;i++)b.stick(V(17*sn(i*pi/6),-10,17*cs(i*pi/6)),V(17*sn((i+1)*pi/6),10,17*cs((i+1)*pi/6)),.81f,brass,METAL,5);
    }else if((k%3)==0){
        ring(b,{-7,83,20},X*21,Y*25,3.9f,brass,METAL,36,8);
        ring(b,{-14,81,23},X*8,Y*14,2.1f,brass,METAL,21,7);
        b.stick({-9,94,4},{-26,90,21},1.7f,brass,METAL,8);
        brassBell(b,{3,105,19},{-14,24,17},20);
    }else{
        Local r(b,pose({-8,94,2},.42f,0,.09f*beat));
        b.stick({},-X*42,1.6f,brass,METAL,8);
        brassBell(b,{-33,0,0},{-23,6,3},13);
        ring(b,{-24,-5,0},X*17,Y*5,1.68f,brass,METAL,24,7);
        for(int i=0;i<3;i++)b.stick({-18.f-4*i,-9,0},{-18.f-4*i,4,0},1.14f,cream,METAL,6);
    }
}
void parade(Stage& b,float t){
    // This small virtual square is the second side of the aperture. The
    // coordinate transform into the bedroom is evaluated at each receiver.
    float D=len(pin);
    b.cam=View(b.W,b.H,{0,0,D},{},D/fieldWidth);
    b.shadows(760,{-1200,1800,1130},{0,37,0},2.02f);
    b.def=rgb(0x8ac2ce);
    panel(b,{0,-71,-300},X*1000,Z*650,rgb(0xd9ac6c),STONE,12,14);
    for(int j=-4;j<=4;j++){
        float x=j*180;
        V paint=j%2?rgb(0xd17933):rgb(0xeda44c);
        box(b,{x,94,-368},{90,177,39},paint,PLASTER);
        for(int i=0;i<3;i++){
            for(int k=0;k<3;k++){
                V r(x+56*(k-1),-13+93*i,-316);
                box(b,r,{17,37,8},rgb(0xffda7e),STONE);
                box(b,r+Z*9,{13,34,3},rgb(0x242237),WOOD);
                for(int m=-2;m<3;m++)box(b,r+Z*13+Y*(13*m),{13,.89f,1},rgb(0xb17747),WOOD);
                box(b,r+V(0,-33,14),{20,3,6},cream,STONE);
            }
        }
        for(int i=0;i<2;i++)box(b,{x,34+92.f*i,-323},{90,4,17},cream,STONE);
        for(int i=0;i<6;i++)b.egg({x-80+27.f*i,27+13*randpm(j,i),-244},{27,32+14*noise(i,j),32},mix(rgb(0x1a5839),rgb(0x656621),noise(i,j)),MATTE,8,7);
    }
    for(int j=-7;j<=8;j++){
        float x=293-3.97f*t+j*92;
        if(abs(x)<635)musician(b,x,j,t);
    }
    Lighting light{b};
    light.key={1.31f,1.12f,.91f};light.sky={.29f,.29f,.35f};light.ao=0;light.soft=.24f;light.bias=2.2f;
    b.develop([&](Surface a,int x,int y){return light.shade(a,x,y);});
    b.color=b.blur(b.color,1,1);
}
struct Bedroom{
    Stage& s;float t,wake,up,shade,yank,arrival;
    Bedroom(Stage& s):s(s),t(s.t),wake(S(59,72,t)),up(S(74,98,t)),shade(S(106,132,t)),yank(S(99,113,t)),arrival(S(75,99,t)){}
    void furniture(){
        panel(s,{0,0,-211},X*1160,Y*670,rgb(0xddc49c),WALL,15,8);
        for(int j=-10;j<=8;j++){
            float x=j*74;
            box(s,{x,30,-208},{2,470,1},rgb(0xaa7353),CLOTH);
            box(s,{x+5,30,-208},{.63f,470,1},rgb(0xb4845f),CLOTH);
            for(int k=-3;k<=3;++k){
                V p(x+39,k*72.f,-208);
                for(int i=0;i<4;i++){
                    float a=pi*.5f*i;
                    s.egg(p+V(10*sn(a),10*cs(a)),{4,11,1},rgb(0xc99d75),CLOTH,9,6,pose({},0,0,-a));
                }
                ring(s,p,X*22,Y*24,.67f,rgb(0xc99d75),CLOTH,24,5);
            }
        }
        // A walnut headboard inset with brass rosettes.
        for(int j=0;j<2;j++){
            float y=-64-15*j;
            box(s,{-29,y,-160},{730,12,25},rgb(0x613628),WOOD);
            s.stick({-770,y+6,-130},{730,y+6,-130},2.4f,brass,METAL);
        }
        for(int j=-8;j<5;j++){
            float x=j*93;
            ring(s,{x,-113,-159},X*42,Y*38,4.8f,rgb(0x613628),WOOD,28,8);
            s.stick({x,-150,-155},{x,-72,-155},3.3f,brass,METAL);
        }
    }
    void pillow(){
        auto sheet=[&](float u,float v){
            float a=tau*u,d=2*v-1,x=184*signedpow(sn(a),.67f)*sqrt(pos(1-pow4(d)));
            float y=d*99+13*sn(4*u+v*2)+13*sn(6.28f*u+3*v),z=62*signedpow(cs(a),.57f)*sqrt(pos(1-pow4(d)));
            float crease=sn(x*.103f+3.9f*sn(v*2.3f+u*4))*.6f+sn(x*.236f-1.6f*sn(y*.06f))*.33f+sn(x*.043f+y*.018f);
            z+=crease*(4.1f+7*sq(d))+3.5f*sn(y*.12f+sn(u*21));
            z-=g(x,48,69)*g(y,12,57)*(18-12*up);
            return V(x-5,y-8-x*.14f,z-126+16*sn(x*.027f));
        };
        s.grid(171,77,LINEN,[&](float u,float v){
            float q=abs(v-.5f)*2;
            return Point(sheet(u,v),mix(rgb(0xf8dcc0),rgb(0xc78856),S(.88f,.99f,q)),u*788,v*213);
        },true);
        for(float d:{.25f,.75f})for(int j=0;j<3;j++)s.tube(79,8,LINEN,j==1?cream:rgb(0xca8a56),[&](float v){return sheet(d-.017f*j,v)+X*(d>.5f?-1:1)+Z*.78f;},j==1?2.4f:1.12f);
        auto sheetTop=[&](float u,float v){
            float x=-371+u*993;
            float h=-90+5.2f*sn(x*.047f+4*v)+2.43f*sn(x*.124f-5*v)+3.5f*sn(x*.036f+v);
            h+=24*sq(sn(v*3.15f))+17*sn(x*.015f+2*v);
            h-=g(x,61,75)*g(v,.38f,.23f)*(25-19*up);
            return V(x,h,-162+v*447);
        };
        s.grid(201,63,LINEN,rgb(0xffebd3),1022,450,sheetTop);
        for(int k=0;k<3;k++)s.tube(102,8,CLOTH,k==1?cream:brass,[&](float u){return sheetTop(.25f+.52f*u,.67f+.012f*k);},1.6f);
    }
    void sleeper(){
        float gasp=window(66,71,76,82,t),sinus=sn(t*.077f);
        V p(65-6*wake+19*up,1+1.3f*sinus+25*up-6*shade,23+5*up);
        Player a{s};a.skull=pose(p,-.07f-.34f*up,-.09f+.29f*shade,1.24f-.79f*up-.12f*gasp);
        a.root=V(209,5+8*up,-10);
        a.skin=rgb(0xe9ac7e);a.flush=rgb(0xd26859);a.rouge=rgb(0xb75f51);a.brow=rgb(0x46302a);
        a.iris=rgb(0x508699);a.wide=.6f;a.makeup=0;a.wrinkle=1;a.age=.9f;a.bridge=1.22f;
        a.gaze=mix(V(-331,163,850),V(169,80,256),window(77,83,96,107,t));
        a.blink=1-wake+window(86,88,89,92,t)+window(111,115,123,138,t);
        a.wink=-window(58,63,73,81,t);
        a.arch=.19f+.3f*wake+.69f*gasp-.48f*shade;a.aside=.49f*up;
        a.open=.63f+.58f*gasp+.28f*up-.28f*shade;
        a.frown=.16f*wake+.5f*shade;a.laugh=.16f+.13f*sinus+.58f*gasp-.21f*up;a.pout=.25f*shade;
        a.neck(1.32f);
        V haircolor=rgb(0x725143);
        dress(a,WAVES,haircolor,15);
        moustache(a,rgb(0x7f5c47),1.16f);
        Frame top=pose({182,-13,0},-.12f,0,1.24f),hip=pose({600,-121,-97},-.31f,0,1.41f);
        jacket(s,top,hip,111,102,rgb(0x3b6678),SPECIAL1);
        collar(s,top,64,rgb(0x244956),cream);
        // A pull passes through a ceramic check bead on the blind cord.
        float drop=103*(yank-.36f*S(118,137,t));
        V pull(201-29*yank+6*sn(.44f*t)*S(117,124,t),87-drop,159);
        s.tube(23,7,CLOTH,brass,[&](float u){return mix(V(206,440,148),pull,u)+V(3*sn(4*u+t*.17f),0,0);},2.34f);
        s.egg(pull,{9,11,9},cream,GEM,16,12);
        ring(s,pull,X*9,Z*9,1.8f,brass);
        s.stick(pull-Y*8,pull-Y*42,5,brass,WOOD);
        for(int i=0;i<23;i++)s.tube(12,5,CLOTH,i%3?brass:cream,[&](float v){
            float a=tau*i/23.f,r=4+v*(8+3*sn(5*a));return pull+V(sn(a)*r,-39-26*v,cs(a)*r);
        },1.41f);
        V wrist=mix(V(322,-118,86),pull+V(62,-24,15),arrival);
        V elbow=wrist+V(216,-62,89);
        {
            Local l(s,vertical(wrist,elbow-wrist));
            cylinder(s,-Y*9,Y*34,31,rgb(0x295567),CLOTH);
            for(float d:{-7.f,-3.f,30.f})ring(s,Y*d,X*31,Z*31,1.4f,cream,CLOTH);
            s.egg({2,14,30},{6,6,2},cream,GEM,13,8);
            ring(s,{2,14,32},X*4,Y*4,.75f,brass);
        }
        limb(s,V(312,-60,-19),elbow,wrist,66,51,31,rgb(0x426479),SPECIAL1);
        hand(s,pose(wrist,.1f,-.26f,1.55f),a.skin,.15f+.88f*S(91,103,t),.17f,1,.72f);
    }
    void expose(){
        float pan=S(0,81,t),pull=S(94,143,t);
        V at(-254+314*pan+23*pull,12+12*pan,18+31*pan);
        V eye=at+V(133-217*pan-57*pull,63-32*pan,784-139*pan+115*pull);
        float field=485-100*pan+166*pull;
        s.cam=View(s.W,s.H,eye,at,len(eye-at)/field);
        s.shadows(1232,pin,{},len(pin)/fieldWidth);
        Stage b(1410,678,1,t,'a');
        if(!s.control&&shade<1)parade(b,t);
        Lighting l{s};
        l.sky={.041f,.069f,.121f};l.bounce={.015f,.019f,.03f};l.rim={.073f,.135f,.214f};l.soft=1.35f;l.bias=.84f;
        l.key={1.21f,1.04f,.83f};
        s.develop([&](Surface a,int x,int y){
            V p=a.p,P=s.light.f.inverse(p);
            float px=P.x*len(pin)/(-P.z),py=P.y*len(pin)/(-P.z);
            float vis=pcf(s.light,s.shadow,p,.99f,1.09f);
            if(a.mat==SPECIAL1){a.mat=LINEN;float r=frac(a.u/31);a.c=mix(a.c,cream,.78f*(S(.17f,.13f,r)+window(.25f,.28f,.32f,.35f,r)));}
            V image;
            if(!s.control&&shade<1){
                image=read(b,.5f-px/fieldWidth,.5f+py/(fieldWidth*b.h/b.w))*(1.f/174);
                float w=(1-shade)*sat(dot(unit(pin-p),a.n)*.91f+.14f)*vis;
                image=image*image*(w*1.18f*(1-S(143,227,abs(py)))*sq(len(pin)/P.z));
            }
            float beam=S(abs(px)*.0038f-.1f,abs(px)*.0038f+.11f,shade)*S(.0f,.1f,shade);
            float blade=1-.78f*window(.08f,.13f,.26f,.33f,frac((py+px*.19f-shade*115)/98));
            V flood=V(.55f,.51f,.43f)*(shade*.41f+beam*.11f);
            if(a.mat==FACE||a.mat==EYE||a.mat==LIPS){image*=.77f;flood+=V(.061f,.034f,.029f)*(1-shade);}
            return l.shade(a,x,y,image+flood,beam*blade,vis);
        });
        focus(s,len(eye-at)-6,13.5f,35);
        printFilm(s,2.2f,.16f+.21f*shade,.61f,1.04f,1);
    }
};
void run(Stage& s){Bedroom a(s);a.furniture();a.pillow();a.sleeper();a.expose();}
}
