// Music for the flock. A miniature dance in a two-storey painted wooden box.
#include "stage.hpp"
using namespace art;
enum {WALL=1,WOOD,FLOWER,PASTE,BRASS,FROCK,FLEECE,RUG,TRIM};
constexpr V rose=rgb(0xe22e21),sun=rgb(0xffb519),ink=rgb(0x252138),cream=rgb(0xffe4a9),whitewash=rgb(0xfff2cf),jade=rgb(0x148976),green=rgb(0x32653c),ocean=rgb(0x1865a5),umber=rgb(0x713727),blush=rgb(0xdf6748),skin=rgb(0xd98b5a),brown=rgb(0xb55421);
struct Festival{
    Stage&s;float t,open,beat,turn;
    Festival(Stage&stage):s(stage),t(s.t){
        open=S(-.071f,.507f,t);beat=t*12*pi;
        turn=S(.435f,.881f,t);
        s.cam=View(s.W,s.H,{1.511f-2.939f*S(.032f,1.08f,t),.891f-.559f*t,14.3f},{0,.021f,0},2.326f-.254f*open+.047f*S(.74f,1.09f,t));
        s.shadows(1834,{-3.448f+5.213f*t,4.88f,9.3f},{},1.456f);
    }
    void board(V p,V r,V c){box(s,p,r,c,WOOD);}
    void lump(V p,V r,V c,float a=0,int n=16,int mat=PASTE){
        orb(s,p,r,c,mat,n,pose({},0,0,a));
    }
    void floret(V p,float radius,V pigment,int k=8){
        for(int i=0;i<k;i++){
            float a=i*tau/k+.117f*noise(i);
            V delta=dir(a)*radius;
            lump(p+delta*.572f,{.492f*radius,.261f*radius,.006f},pigment,a,12,FLOWER);
            lump(p+delta*.545f+Z*.0044f,{.348f*radius,.057f*radius,.004f},i%2?sun:rose,a+.087f,9,FLOWER);
        }
        lump(p+Z*.008f,{.302f*radius,.302f*radius,.008f},sun,0,18,FLOWER);
        lump(p+Z*.014f,{.139f*radius,.139f*radius,.006f},umber,0,14,FLOWER);
    }
    void flowers(int side){
        // Keep the vertical pattern on both faces of the swinging shutters.
        Frame old=s.F;
        s.F=old.child(pose({0,0,.048f*side},side>0?0.f:pi));
        for(float d:{-1,1}){
            arc(s,{0,-.87f,0},{d*.826f,.023f,.0f},{d*.138f,.908f,0},.016f,green,FLOWER,24);
            for(int i=0;i<6;i++){
                float y=-.866f+.314f*i;
                float x=(.218f+.198f*cs(2.279f*y))*d;
                float a=.74f+.246f*sn(4.f*i);
                V root={x,y,.006f},tip=root+V(d*.209f*cs(a),.208f*sn(a),0);
                lump(mix(root,tip,.5f),{.126f,.069f,.011f},i%2?green:jade,a*d,15,FLOWER);
                arc(s,root+Z*.006f,mix(root,tip,.5f)+Z*.014f,tip+Z*.006f,.009f,sun,FLOWER,9);
            }
        }
        floret({0,-.677f,.023f},.304f,side>0?ocean:rose);
        floret({0,.011f,.019f},.391f,side>0?rose:rgb(0xcf213d),11);
        floret({0,.752f,.019f},.262f,side>0?rose:ocean,9);
        for(float x:{-.481f,.481f})for(float y:{-.925f,.923f})floret({x,y,.025f},.103f,rose,6);
        s.F=old;
    }
    void shutter(int d){
        float q=S(-.042f+.027f*d,.504f+.031f*d,t);
        float a=d*(.247f+2.652f*q+.039f*bell((t-.582f)*15));
        V hinge={d*1.493f,-.119f,.465f};
        Frame root=pose(hinge,a);
        s.F=root.child(pose({-d*.736f,0,0}));
        board({},{.731f,1.206f,.043f},cream);
        for(float sign:{-1,1}){
            board({sign*.685f,0,0},{.05f,1.207f,.049f},rose);
            board({0,sign*1.167f,0},{.726f,.041f,.051f},rose);
            board({sign*.63f,0,0},{.018f,1.122f,.049f},jade);
            board({0,sign*1.105f,0},{.629f,.021f,.049f},jade);
            for(int i=-8;i<=8;i++)lump({sign*.684f,.132f*i,0},{.018f,.021f,.058f},sun,0,8,FLOWER);
        }
        flowers(-1);flowers(1);
        s.F={};
        for(float sign:{-1,1}){
            V p=hinge+Y*(sign*.718f);
            cylinder(s,p-Y*.141f,p+Y*.141f,.045f,.045f,sun,BRASS);
            for(float v:{-.151f,.151f})lump(p+Y*v,{.054f,.031f,.054f},sun,0,12,BRASS);
        }
    }
    void casework(){
        s.grid(45,27,WALL,[](float u,float v){return Point({(u-.5f)*11,(v-.5f)*8,-1.32f},{});});
        board({0,-.121f,-.51f},{1.521f,1.284f,.038f},rgb(0x753153));
        board({0,.626f,-.447f},{1.469f,.435f,.04f},rgb(0x20858a));
        for(float d:{-1,1}){
            board({1.454f*d,-.123f,-.036f},{.062f,1.257f,.417f},rose);
            board({1.414f*d,-.123f,-.031f},{.029f,1.235f,.421f},sun);
        }
        for(float y:{-1.346f,.159f,1.096f}){
            board({0,y,-.044f},{1.517f,.054f,.471f},rose);
            board({0,y,.424f},{1.512f,.025f,.009f},sun);
            for(int i=-16;i<=16;i++)lump({i*.089f,y,.436f},{.015f,.015f,.009f},jade,0,8,FLOWER);
        }
        // Broad painted gable with a scalloped edge.
        s.grid(120,12,WOOD,[&](float u,float v){
            float x=(u-.5f)*3.08f,peak=.427f*(1-.63f*abs(2*u-1));
            float y=1.13f+v*(peak+.035f*cs(12*pi*u));
            return Point({x,y,.415f},v>.89f?rose:cream);
        });
        for(int i=-3;i<=3;i++){
            float x=.409f*i,y=1.299f-.033f*abs(i);
            floret({x,y,.432f},.164f-.025f*abs(i),i%2?ocean:rose);
            if(i<3)lump({x+.195f,y,.426f},{.083f,.034f,.01f},green,.41f*sn(i),13,FLOWER);
        }
        shutter(-1);shutter(1);
    }
    void meadow(float d){
        V root={1.17f*d,.217f,-.121f};
        V olive=rgb(0x6f9c39);
        lump(root+Y*.059f,{.183f,.062f,.083f},green,.0f,15);
        for(int j=-1;j<=1;j++){
            float height=.298f+.171f*(j==0);
            V branch=root+V(d*j*.096f,height*.5f,0);
            lump(branch,{.063f,height*.59f,.047f},j==0?olive:jade,-j*d*.322f,19);
            for(int i=0;i<6;i++){
                float y=float(i)/5-.5f;
                lump(branch+V(d*j*y*.086f+.023f*(i%2-.5f),y*height,.041f),{.009f,.009f,.009f},cream,.0f,8);
            }
            V fruit=branch+V(.042f*d*j,height*.56f,0);
            lump(fruit,{.049f,.082f,.05f},rose,.043f,18);
            floret(fruit+V(0,.074f,.038f),.059f,sun,6);
        }
        for(int i=-3;i<=3;i++){
            float y=.236f+.053f*(i%2==0);
            V f={d*(.622f+i*.177f),y,.286f};
            lump(f,{.069f,.026f,.036f},green,.39f*i,11);
            if(i%2==0)floret(f+V(0,.022f,.021f),.059f,i>0?rose:cream,7);
        }
    }
    void alpaca(float d){
        float nod=bell((t-.644f-.057f*d)*11)+.512f*bell((t-.889f+.024f*d)*19);
        Frame stand=pose({d*.667f,.209f,-.063f},.072f*d*sn(beat));
        s.F=stand;
        V wool=d<0?whitewash:rgb(0xe68f4e);
        for(float q:{-1.f,1.f})for(float k:{-1.f,1.f}){
            V foot={q*.183f,.037f,k*.078f};
            cylinder(s,foot,foot+Y*.25f,.029f,.061f,wool,PASTE,11);
            lump(foot,{.051f,.034f,.039f},umber);
        }
        lump({0,.293f,0},{.326f,.17f,.147f},wool,0,27,FLEECE);
        for(int i=0;i<28;i++){
            float a=i*tau/28;
            lump({.283f*sn(a),.301f+.117f*cs(a),.07f},{.069f,.061f,.067f},wool,0,10,FLEECE);
        }
        lump({.316f*d,.393f,-.03f},{.051f,.108f,.043f},wool,-.731f*d,13,FLEECE);
        s.grid(36,26,RUG,[&](float u,float v){
            float a=(v-.5f)*4.56f;
            return Point({.319f*(u-.5f)+.045f*d,.304f+.187f*cs(a),.184f*sn(a)},rose,u,v);
        });
        for(int i=-3;i<=3;i++)lump({i*.046f+.04f*d,.15f,.14f},{.023f,.043f,.028f},i%2?sun:rose);
        s.F=stand.child(pose({-.243f*d,.271f,0},0,0,d*(.257f+.436f*nod)));
        cylinder(s,{0,-.04f,0},{0,.318f,0},.091f,.058f,wool,FLEECE,22);
        for(int i=0;i<7;i++)lump({-.081f*cs(i*.48f),.204f-.025f*sn(i*.48f),.086f*sn(i*.48f)},{.021f,.023f,.023f},i%2?sun:jade);
        lump({-.023f*d,.332f,0},{.143f,.113f,.104f},wool,0,21,FLEECE);
        lump({-.142f*d,.296f,.007f},{.092f,.057f,.071f},cream);
        lump({-.208f*d,.311f,.011f},{.029f,.022f,.053f},ink);
        for(float q:{-1,1}){
            lump({.041f*d,.444f+.012f*q,.064f*q},{.037f,.083f,.026f},wool,-d*(.313f+.17f*q));
            lump({-.066f*d,.351f,.093f*q},{.025f,.024f,.017f},ink);
            lump({-.069f*d,.359f,.108f*q},{.006f,.006f,.005f},whitewash);
            lump({.086f*d,.41f,.083f*q},{.035f,.054f,.025f},rose);
        }
        s.F={};
    }
    void face(bool solo,float once){
        V hat=solo?cream:ink;
        lump({0,0,0},{.133f,.157f,.122f},skin,.0f,27);
        lump({0,.026f,-.054f},{.141f,.154f,.108f},ink,.0f,19);
        for(int d:{-1,1}){
            lump({d*.13f,-.012f,0},{.026f,.041f,.019f},skin);
            lump({d*.061f,-.019f,.108f},{.044f,.029f,.011f},blush);
            lump({d*.051f,.017f,.113f},{.016f,.021f,.01f},ink);
            lump({d*.051f-.003f,.024f,.124f},{.005f,.006f,.005f},whitewash);
            arc(s,{d*.032f,.053f,.115f},{d*.054f,.073f,.112f},{d*.08f,.051f,.096f},.005f,umber,PASTE);
            if(solo){
                for(int j=0;j<8;j++)lump({d*(.124f+.028f*sn(.56f*j)),.006f-.035f*j,-.087f-.092f*once*j/7},{.04f,.049f,.032f},ink,.084f*sn(j*3),11);
                lump({d*.132f,-.063f,.018f},{.023f,.037f,.019f},sun,0,13,BRASS);
                lump({d*.094f,-.278f,-.09f-.092f*once},{.05f,.039f,.036f},rose);
            }
        }
        lump({0,-.018f,.122f},{.023f,.028f,.029f},skin);
        arc(s,{-.031f,-.064f,.11f},{0,-.087f,.117f},{.031f,-.064f,.11f},.008f,rose,PASTE);
        lump({0,.145f,0},{.221f,.037f,.212f},hat,.04f,31);
        cylinder(s,{0,.146f,0},{0,.245f,0},.14f,.117f,hat,PASTE,29);
        cylinder(s,{0,.153f,0},{0,.196f,0},.145f,.138f,solo?rose:jade,PASTE,29);
        lump({0,.239f,0},{.117f,.027f,.116f},hat);
        if(solo)floret({-.083f,.186f,.122f},.069f,rose);
    }
    void arm(V shoulder,V elbow,V hand,V jacket){
        V wrist=mix(elbow,hand,.844f);
        cylinder(s,shoulder,elbow,.073f,.061f,jacket,PASTE);
        lump(elbow,{.061f,.061f,.061f},jacket);
        cylinder(s,elbow,wrist,.061f,.042f,jacket,PASTE);
        cylinder(s,mix(elbow,wrist,.78f),wrist,.051f,.049f,sun,PASTE);
        lump(hand,{.054f,.064f,.044f},skin);
        lump(hand+V(-.023f,.021f,.036f),{.024f,.034f,.02f},skin);
    }
    void musician(float d){
        float tap=.5f+.5f*sn(beat*1.52f+1.3f*d);
        V wool=d<0?jade:ocean;
        Frame body=pose({d*.997f,-1.289f,-.089f},-.47f*d);
        s.F=body;
        for(float q:{-1,1}){
            V foot={.107f*q,.048f,.032f};
            lump(foot+Z*.04f,{.082f,.048f,.135f},ink);
            cylinder(s,foot,foot+V(-q*.041f,.523f,-.031f),.069f,.092f,ink,PASTE);
            cylinder(s,foot+Y*.067f,foot+Y*.153f,.076f,.076f,cream,PASTE);
        }
        Frame chest=body.child(pose({0,.486f+.022f*tap,0},0,.054f,.054f*sn(beat)));
        s.F=chest;
        cylinder(s,{0,-.038f,0},{0,.327f,0},.179f,.201f,wool,PASTE);
        cylinder(s,{0,.048f,0},{0,.083f,0},.191f,.192f,rose,PASTE);
        for(float q:{-1,1})cord(s,[&](float u){return V(q*(.012f+.092f*u),.163f+.165f*u,.192f-.024f*u);},.016f,.051f,cream,PASTE);
        s.F=chest.child(pose({0,.464f,-.004f},-.263f*d,.183f*(tap-.5f),.061f*sn(beat+.171f*d)));
        face(false,0);
        s.F=chest;
        if(d<0){
            V centre={0,.032f,.24f};
            cylinder(s,centre-Y*.143f,centre+Y*.143f,.195f,.195f,brown,PASTE,34);
            for(float q:{-1,1}){
                V p=centre+Y*.146f*q;
                cylinder(s,p-Y*.013f,p+Y*.013f,.206f,.206f,cream,PASTE,33);
            }
            for(int i=0;i<11;i++){
                float a=i*tau/11;
                V p=centre+orient(a,-.135f,.201f);
                s.stick(p,centre+orient(a+.267f,.132f,.201f),.009f,sun,PASTE);
                s.stick(p,centre+orient(a-.267f,.132f,.201f),.009f,rose,PASTE);
            }
            for(float q:{-1.f,1.f}){
                float rise=q>0?tap:1-tap;
                V palm={q*.237f,.23f+.115f*rise,.207f};
                V bead={q*.059f,.217f+.191f*rise,.327f};
                arm({q*.153f,.266f,0},{q*.294f,.149f,.071f},palm,cream);
                s.stick(palm,bead,.016f,ink,PASTE);lump(bead,{.034f,.034f,.034f},sun);
            }
        }else{
            Frame strings=chest.child(pose({-.091f,.128f,.242f},0,0,.434f));
            s.F=strings;
            lump({-.041f,0,0},{.157f,.15f,.071f},rgb(0xe78121));
            lump({.108f,0,0},{.105f,.113f,.054f},sun);
            lump({.048f,0,.063f},{.058f,.056f,.011f},umber);
            board({.303f,0,.041f},{.191f,.038f,.026f},umber);
            board({.483f,0,.041f},{.054f,.061f,.027f},brown);
            for(float v:{-.025f,0.f,.025f}){
                s.stick({-.157f,v,.077f},{.528f,v,.075f},.004f,cream,PASTE);
                for(int q:{-1,1})lump({.481f+v*1.43f,.058f*q,.03f},{.014f,.022f,.012f},whitewash);
            }
            s.F=chest;
            arm({.172f,.247f,0},{.248f,.134f,.134f},{.26f,.266f,.317f},cream);
            arm({-.172f,.245f,0},{-.247f,.133f,.183f},{-.083f,.058f+.132f*tap,.341f},cream);
        }
        s.F={};
    }
    void dance(){
        float fast=sn(pi*turn),q=sn(beat),bounce=.044f*sq(q)+.029f*fast;
        float angle=tau*turn+.27f*sn(beat*.42f)-.485f;
        float forward=.047f+.206f*S(.15f,.86f,sn(angle))+.043f*fast;
        Frame body=pose({.093f*sn(beat*.5f),-1.294f,forward},angle);
        s.F=body;
        for(float d:{-1,1}){
            V foot={d*.107f,.047f+.084f*pos(q*d),.046f+.093f*cs(beat)*d};
            lump(foot,{.062f,.043f,.109f},ink);
            cylinder(s,foot,{d*.079f,.42f,0},.034f,.061f,cream,PASTE);
        }
        s.F=body.child(pose({0,bounce,0},0,0,.083f*sn(beat)));
        s.grid(114,29,FROCK,[&](float u,float v){
            float a=tau*u-.531f*v*fast;
            float folds=cs(14*a+v*5);
            float r=.126f+(.197f+.13f*fast)*powf(1-v,.705f)+.021f*folds*(1-v);
            float y=.181f+.384f*v+(.037f*sn(a*3+t*7)+.012f*folds+.061f*fast)*(1-v);
            return Point(orient(a,y,r),rose,u,v);
        },true);
        cylinder(s,{0,.456f,0},{0,.776f,0},.132f,.17f,jade,PASTE,28);
        for(int j=0;j<3;j++){
            float y=.498f+.025f*j;
            cylinder(s,{0,y,0},{0,y+.025f,0},.169f,.169f,j==1?ocean:sun,PASTE);
        }
        for(float d:{-1,1}){
            V hand={.398f*d,.752f+.157f*q*d,.176f};
            arm({d*.135f,.725f,0},{d*.273f,.578f+.129f*q*d,.056f},hand,whitewash);
            cord(s,[&](float u){return V(d*(.081f+.079f*u),.565f+u*.19f,.118f-.032f*u);},.034f,.058f,rose,PASTE);
            if(d==1)s.grid(20,14,PASTE,[&](float u,float v){
                float bend=sn(6*t+v*6+u*3);
                return Point(hand+V(.065f*v+.139f*v*u,.314f*v-.077f*v*u+.061f*v*bend,.103f*v*cs(5*v+u*4+beat)),whitewash);
            });
        }
        s.F=s.F.child(pose({0,.891f,0},.203f*cs(beat),-.051f,.093f*sn(beat)));
        face(true,fast);s.F={};
    }
    V paint(Surface h){
        V n=h.n,p=h.p,c=h.c;
        V key=unit(s.light.f.p-p);
        float incident=pos(dot(n,key)),u=h.u,v=h.v;
        float vis=s.visibility(p,.012f);
        float raw=fb(p.x*26+p.z*31,p.y*29);
        float sharp=n2(176*p.x+p.z*124,192*p.y);
        if(h.mat==WALL)return (rgb(0x164349)+white*(14*raw+4*sharp))*(.52f+.48f*vis);
        float gloss=8;
        if(h.mat==WOOD){
            c+=V(1,.84f,.66f)*(20*fb(7*p.x,75*p.y+3*raw)+6*raw);
            c=mix(c,umber,S(.81f,.95f,sharp)*S(.17f,.923f,raw));
        }else if(h.mat==FROCK){
            float scallop=.027f*cs(u*23*tau);
            c=mix(c,cream,S(.031f,.022f,abs(v-.095f-scallop)));
            c=mix(c,sun,S(.057f,.046f,abs(v-.189f)));
            c=mix(c,jade,S(.067f,.044f,abs(v-.329f)));
            c=mix(c,cream,S(.024f,.017f,abs(v-.442f-scallop)));
            c=mix(c,cream,S(.239f,.14f,hypotf((v-.591f)*3,frac(17*u)-.5f)));
        }else if(h.mat==RUG){
            float a=frac(u*7);
            c=mix(c,sun,S(.244f,.188f,a));
            c=mix(c,ocean,S(.19f,.155f,abs(a-.5f)));
            c=mix(c,cream,S(.83f,.94f,sn(v*90)));
        }else if(h.mat==BRASS)gloss=134;
        else if(h.mat==FLEECE)c+=white*(17*n2(87*p.x,97*p.y+p.z*104));
        c+=white*(8*raw+5*sharp);
        c*=.64f+.039f*n.y+.467f*incident;
        c+=white*gloss*powf(pos(dot(n,unit(key+h.view))),29.f);
        return c*(.711f+.289f*vis);
    }
    void draw(){
        casework();
        for(float d:{-1,1}){musician(d);alpaca(d);meadow(d);}
        dance();s.develop([&](Surface h,int,int){return paint(h);});
        for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
            int k=y*s.w+x;
            float z=s.z[k],ao=0;
            for(int a:{-5,-3,3,5})for(int b:{-4,0,4}){
                int j=clamp(y+b,0,s.h-1)*s.w+clamp(x+a,0,s.w-1);
                float dz=s.z[j]-z;
                ao+=S(.000031f,.00039f,dz)*S(.003f,.0007f,dz);
            }
            s.color[k]*=1-.029f*ao-.084f*sq(2.f*x/s.w-1)-.065f*sq(2.f*y/s.h-1);
            s.color[k]+=white*randpm(k)*2.f;
        }
        s.emit();
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 64;
    int w=atoi(argv[2]),h=atoi(argv[3]),a=atoi(argv[4]),k=atoi(argv[5]);
    for(int f=a;f<a+k;f++){Stage s(w,h,2,f/143.f,'a');Festival(s).draw();}
}
