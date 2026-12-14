#pragma once
#include "figure.hpp"
namespace concertina{
using namespace art;
enum {Flesh=1,Black,Eye,Brim,Teeth,Rouge,Brow,Jacket,Collar,Tie,Sleeve,Plait,Brass,FrameEnd,Key,Sharp,Ivory,Thumb,
    Vest,Frock,Scarlet,Fan,Heel,Skull,Bodice,Cuff,Bass,Glove,Joint,
    Floor=100,Wall,Window,Beam,Lamp,Mirror,Cane,Leg,Dish,Seat,Flask,Pear,Shade,Cloth};
const V ink=rgb(0x201f22),charcoal=rgb(0x383334),paper=rgb(0xf5dfae),umber=rgb(0x80513a),tan=rgb(0xd29858),
    ochre=rgb(0xdc9f43),mustard=rgb(0xe4b450),dust=rgb(0xab8866),blue=rgb(0x536873),viridian=rgb(0x405854),
    ash=rgb(0x8b9992),slate=rgb(0x283c47),ruby=rgb(0xa6462b),rose=rgb(0xc86b40);
struct Song{
    float t,press,release,wide,twirl,beat,big,shock,lean,arm,open;
    Frame man,head,boxen,end[2];
    Song(float t):t(t){
        press=window(.193f,.394f,.531f,.681f,t);
        release=S(.541f,.729f,t);
        wide=window(.539f,.677f,.811f,.969f,t);
        twirl=S(.06f,.447f,t)+S(.495f,.87f,t);
        beat=sn(27*t);
        big=S(.523f,.699f,t);
        shock=window(.263f,.416f,.829f,1.091f,t);
        lean=-.129f+.19f*sn(6*t)-.11f*press;
        arm=.241f+.058f*beat;
        arm=mix(arm,.057f+.005f*sn(54*t),press)+release*(.093f+.043f*sn(11*t))+.121f*wide;
        arm=min(arm,.468f);
        open=lin(.042f,.466f,arm);
        V base={-.063f*sn(t*9),.72f+.029f*beat,0};
        man=pose(base,lean,.09f+.182f*press-.199f*wide,-.039f*beat);
        head=man.child(pose({0,.722f,.07f-.08f*press},.172f*sn(11*t)-.251f*press,-.21f*shock+.18f*beat,.143f*sn(t*13)));
        boxen=man.child(pose({0,.319f,.341f},.067f*cs(17*t),-.171f+.122f*press,.128f*sn(11*t)-.083f*release));
        for(int k:{-1,1})end[k>0]=boxen.child(pose({k*(arm+.091f),.013f*sn(t*18+3*k),0},-k*.151f*open,.029f*sn(11*t),k*.087f*open));
    }
};
void visage(Stage&s,Frame h,int id,float joy,float gaze,float blink){
    Local head(s,h);
    bool solo=id==0,red=id==1;
    V skin=red?paper:solo?tan:ochre;
    V hair=red?ruby:ink;
    s.grid(13,10,Flesh,[&](float u,float v){
        float a=tau*u;
        float w=knots(v,{.024f,.069f,.083f,.108f,.103f,.111f,.112f,.109f,.101f,.074f,.021f});
        float r=knots(v,{.038f,.072f,.083f,.097f,.104f,.106f,.116f,.128f,.101f,.081f,.036f});
        float z=knots(v,{.044f,.031f,.022f,.006f,.003f,.001f,-.009f,-.017f,-.019f,-.017f,-.021f});
        return Point({w*sn(a),-.138f+.303f*v,z+r*cs(a)},skin,u,v);
    },true);
    for(int k:{-1,1}){
        orb(s,{k*.107f,-.012f,-.003f},{.025f,.045f,.026f},skin,Flesh,9);
        orb(s,{k*.118f,-.012f,.008f},{.011f,.028f,.016f},umber,Brow,8);
        V p={.049f*k,.011f+.005f*k,.095f};
        float a=.018f+.017f*joy;
        float w=.038f;
        float lid=max(.004f,a*(1-blink));
        orb(s,p,{w,lid,.024f},paper,Teeth,11,pose({},.294f*k,0,.14f*k));
        V pupil=p+V(.017f+.009f*gaze,.002f,.019f);
        orb(s,pupil,{.022f,lid*.789f,.016f},ink,Eye,12);
        orb(s,pupil+V(.011f,.007f,.014f),gray(.0057f),paper,Teeth,8);
        cord(s,[&](float u){
            float y=.042f+.029f*joy+.021f*sn(pi*u)+.014f*u+.007f*k;
            return V(k*(.011f+.081f*u),y,.117f-.053f*u);
        },.008f,.004f,hair,Brow,5,5);
        if(red)orb(s,{k*.09f,-.056f,.076f},{.022f,.013f,.008f},rose,Rouge,7);
    }
    auto nose=[&](float y,float angle){
        float r=knots(y,{.014f,.032f,.021f,.015f,.008f});
        return V(r*sn(angle)-.011f*(1-y),-.049f+.116f*y,.083f+knots(y,{.031f,.067f,.048f,.02f,.003f})+r*cs(angle));
    };
    s.grid(6,8,Flesh,[&](float u,float v){return Point(nose(v,tau*u),mix(ochre,skin,.51f),u,v);},true);
    orb(s,{-.009f,-.081f,.11f},{.043f,.019f+.021f*joy,.019f},red?ruby:ink,Rouge,11);
    orb(s,{-.01f,-.079f,.123f},{.028f,.008f+.005f*joy,.011f},paper,Teeth,9);
    if(solo)for(int k:{-1,1})cord(s,[&](float u){return V(k*.083f*u,-.055f-.023f*sn(pi*u)+.029f*sq(u)*joy,.126f-.053f*u*u);},.024f,.004f,ink,Black,10,7);
    if(red){
        for(int k:{-1,1})orb(s,{k*.107f,-.038f,-.043f},{.042f,.121f,.086f},ruby,Brim,9,pose({},0,.36f));
        orb(s,{0,.119f,-.015f},{.144f,.081f,.123f},ruby,Brim,11);
        orb(s,{0,.179f,-.071f},{.079f,.067f,.089f},ink,Black,9);
    }else{
        orb(s,{0,.067f,-.064f},{.119f,.121f,.104f},ink,Black,12);
        for(int j=-3;j<=3;j++)orb(s,{.035f*j,.084f-.009f*cs(j),.067f-.017f*abs(j)},gray(.032f+.011f*sn(j)),charcoal,Black,8);
        Frame hat=pose({-.018f,.123f,0},.068f,-.12f,.143f);
        orb(s,hat.p,{.182f,.014f,.176f},ink,Brim,16,hat);
        cylinder(s,hat(0,.009f,0),hat(0,.118f,0),.133f,.109f,solo?slate:umber,Brim,13);
        cylinder(s,hat(0,.012f,0),hat(0,.043f,0),.139f,.133f,solo?ink:ochre,Black,12);
    }
}
void player(Stage&s,Song&a){
    Frame b=a.man;
    V n=b(0,.493f,.019f);
    limb(s,n,a.head(0,-.073f,-.011f),b.x,.094f,.061f,.008f,tan,Flesh,8);
    visage(s,a.head,0,a.shock,.73f*sn(13*a.t),g(a.t,.534f,.019f));
    s.grid(14,10,Jacket,[&](float u,float v){
        float q=tau*u,r=knots(v,{.166f,.207f,.187f,.196f,.248f,.271f,.11f});
        return Point(b(r*sn(q),-.079f+.627f*v,.72f*r*cs(q)),slate,u,v);
    },true);
    for(int k:{-1,1}){
        s.grid(4,5,Collar,[&](float u,float v){
            return Point(b(k*(.027f+.172f*u*v),.137f+.396f*v,.157f+.032f*(1-v)-.086f*u*v),u<.51f?paper:blue,u,v);
        });
        cylinder(s,b(k*.181f,.458f,.097f),b(k*.145f,.083f,.174f),.027f,.022f,umber,Bass,7);
        V thigh=b(.109f*k,-.028f,0),knee=b(.181f*k,-.157f,.391f),heel={k*.17f,.053f,.411f};
        limb(s,thigh,knee,b.x,.091f,.073f,.012f,blue,Vest,9);
        limb(s,knee,heel,b.x,.077f,.042f,.011f,slate,Vest,8);
        orb(s,heel+Z*.081f,{.081f,.052f,.161f},ink,Heel,9);
    }
}
void bellows(Stage&s,Song&a){
    for(int j=0;j<4;j++){
        s.grid(36,10,Plait,[&](float u,float v){
            float f=sn(u*pi);
            float fold=cs(18*u*tau)*(.038f-.021f*a.open);
            float h=.184f+fold,w=.117f+fold;
            float y=j==0?1:j==1?1-2*v:j==2?-1:2*v-1;
            float z=j==0?2*v-1:j==1?1:j==2?1-2*v:-1;
            V p=mix(a.end[0](.092f,h*y,w*z),a.end[1](-.092f,h*y,w*z),u);
            p+=a.boxen.y*(.031f*f*sn(a.t*20)) +a.boxen.z*(.019f*f);
            return Point(p,j==1?ruby:umber,u,v);
        });
    }
    for(int k:{-1,1}){
        Frame e=a.end[k>0];
        box(s,e.p,{.093f,.208f,.137f},k>0?ink:blue,FrameEnd,e);
        for(int j:{-1,1})for(float y:{-.207f,.206f}){
            box(s,e(j*.084f,y,0),{.013f,.014f,.147f},ochre,Brass,e);
        }
        if(k==1){
            for(int i=-8;i<=8;i++){
                float depression=.006f*sq(sn(i*4+37*a.t));
                box(s,e(.021f,.023f*i,.148f-depression),{.073f,.0107f,.011f},paper,Key,e);
                if((i+8)%7==2||(i+8)%7==6)continue;
                box(s,e(-.009f,.023f*i-.0115f,.168f),{.041f,.0068f,.013f},ink,Sharp,e);
            }
        }else{
            for(int i=-6;i<=6;i++)for(int j=-1;j<=1;j++){
                orb(s,e(j*.043f,.028f*i+.011f*j,.146f),gray(.0091f),j?paper:mustard,Ivory,8);
            }
            cord(s,[&](float u){return e(-.099f-.087f*sn(pi*u),-.171f+.342f*u,.009f);},.026f,.028f,umber,Bass,10,6);
        }
        V sh=a.man(k*.222f,.432f,.003f);
        float pos=.047f*sn(21*a.t+1.6f*k)+.098f*a.press;
        V wrist=e(k*(.172f-.079f*a.press),pos,.131f);
        V elbow=ik(sh,wrist,a.man.x*k-a.man.y*.831f,.337f,.293f);
        limb(s,sh,elbow,a.man.z,.092f,.069f,.012f,blue,Sleeve,9);
        limb(s,elbow,wrist,a.man.x,.076f,.043f,.019f,slate,Sleeve,8);
        orb(s,elbow,gray(.069f),slate,Sleeve,9);
        cylinder(s,mix(elbow,wrist,.784f),wrist,.057f,.043f,paper,Cuff,11);
        V palm=e(k*(.126f-.068f*a.press),pos,.176f);
        orb(s,palm,{.058f,.065f,.029f},tan,Thumb,12,e);
        for(int j=0;j<4;j++){
            float u=(j-1.5f)*.031f;
            V p=palm+e.dir({-k*.017f,u,0});
            V z=e(k*(.023f+.016f*abs(j-1)-.044f*a.press),pos+u*1.57f,.178f+.029f*sq(sn(37*a.t+2.07f*j)));
            V m=mix(p,z,.569f)+e.z*.038f;
            cord(s,[&](float u){return mix(mix(p,m,u),mix(m,z,u),u);},.014f,.01f,tan,Thumb,7,7);
            orb(s,z,{.011f,.015f,.011f},paper,Thumb,8,e);
        }
        arc(s,palm,e(.028f*k,pos-.109f,.234f),e(.051f*k,pos-.086f,.183f),.016f,tan,Thumb,6);
    }
}
void couples(Stage&s,Song&a,int k){
    float t=a.t;
    float arrival=S(.023f,.293f,t),exit=S(.575f,.921f,t);
    V casing=a.end[k>0](k*.093f,-.046f,0);
    float contact=window(.036f,.281f,.527f,.623f,t);
    V p=mix(V(k*(1.143f-.19f*arrival+.29f*exit),.969f,-.103f+.473f*arrival+.168f*exit),
            V(casing.x+k*.21f,.978f,casing.z+.192f),contact);
    p.y+=.049f*sn(25*t+k);
    float spin=k*(1.272f-2.815f*a.twirl+.131f*sn(17*t));
    Frame b=pose(p,spin,.073f+.087f*sn(19*t),-.087f*cs(16*t));
    V hip=b.p;
    V shade=k<0?ruby:viridian;
    s.grid(17,14,Bodice,[&](float u,float v){
        float w=knots(v,{.167f,.193f,.174f,.136f,.159f,.179f,.225f,.077f});
        return Point(b(w*sn(tau*u),-.143f+.697f*v,.84f*w*cs(tau*u)),shade,u,v);
    },true);
    for(int i:{-1,1}){
        V sh=b(i*.164f,.466f,0);
        V h=b(i*.254f,.399f+.276f*sn(7*t+i),.363f);
        float over=window(.21f,.378f,.522f,.635f,t);
        V lift=k==i?V(k*.045f,1.853f+.031f*sn(31*t),p.z+.093f):V(k*.623f,1.667f,p.z-.247f);
        h=mix(h,lift,over);
        V m=ik(sh,h,mix(b.x*i-b.y*.65f,V(k*.72f,.395f,.251f),over),.307f,.297f);
        limb(s,sh,m,b.z,.062f,.043f,.01f,shade,Sleeve,9);
        limb(s,m,h,b.z,.046f,.024f,.009f,k<0?tan:blue,k<0?Flesh:Sleeve,8);
        hand(s,axes(h,b.x,h-m),tan,Thumb,.711f,i,.192f);
        V foot={p.x+i*.167f,.058f,p.z+.11f*sn(i+24*t)};
        V knee=ik(b(i*.114f,0,0),foot,b.z,.478f,.472f);
        limb(s,b(i*.104f,0,.011f),knee,b.x,.104f,.07f,.008f,slate,Vest,8);
        limb(s,knee,foot,b.x,.064f,.034f,.009f,slate,Vest,8);
        orb(s,foot+b.z*.041f,{.058f,.064f,.13f},umber,Heel,9,b);
    }
    if(k<0)s.grid(32,8,Frock,[&](float u,float v){
        float theta=tau*u,r=.143f+.368f*v+.039f*cs(theta*16);
        float height=.099f-.523f*v+.076f*sn(5*theta+22*t)*v;
        return Point(b(sn(theta)*r,height,cs(theta)*r),ruby,u,v);
    },true);
    else{
        for(int i:{-1,1})s.grid(5,6,Tie,[&](float u,float v){
            float y=(2*v-1)*(.029f+.043f*u);
            return Point(b(i*(.014f+.117f*u),.474f+y,.154f+.044f*(1-u)+.022f*sn(3*pi*v)),v<.32f?rose:ruby,u,v);
        });
        orb(s,b(0,.478f,.192f),{.036f,.037f,.023f},umber,Tie,8);
    }
    Frame h=b.child(pose({0,.713f,.031f},k*.43f,-.097f,.132f*cs(14*t)));
    cylinder(s,b(0,.47f,0),h(0,-.081f,0),.062f,.049f,tan,Flesh,10);
    visage(s,h,k<0?1:2,.104f,.623f*sn(19*t),0);
}
void cafe(Stage&s){
    s.grid(14,19,Floor,[](float u,float v){return Point({16*u-8,-.014f,18*v-9},ash,u,v);});
    for(int i=-6;i<=6;i++){
        V centre={i*.854f,1.234f,-2.297f+.17f*abs(i)};
        box(s,centre,{.433f,2.163f,.036f},i%2?umber:dust,Wall);
        box(s,centre+Z*.057f,{.339f,.787f,.018f},i%3?ash:blue,Window);
        for(int j:{-1,0,1}){
            box(s,centre+V(.327f*j,0,.076f),{.018f,.811f,.017f},charcoal,Beam);
            box(s,centre+V(0,.677f*j,.081f),{.37f,.018f,.016f},ink,Beam);
        }
        if(i%2==0){
            V p=centre+V(.181f,.597f,.569f);
            cylinder(s,p+Y*.061f,p+Y*2,.011f,.014f,ink,Beam,9);
            cylinder(s,p,p+Y*.144f,.216f,.043f,viridian,Shade,13);
            orb(s,p,{.092f,.128f,.083f},paper,Lamp,13);
        }
    }
    for(int i=-3;i<=3;i++){
        V centre={i*.927f,.808f,-.933f-.096f*cs(41*i)};
        Frame f=pose(centre,.733f*i);
        Local l(s,f);
        cylinder(s,{},-Y*.802f,.042f,.07f,charcoal,Leg,11);
        cylinder(s,{0,-.063f,0},{},.386f,.386f,i%2?paper:ochre,Dish,19);
        cylinder(s,{},Y*.014f,.307f,.304f,rose,Cloth,17);
        lathe(s,{-.177f,.014f,0},.361f,[&](float u){return knots(u,{.048f,.053f,.051f,.053f,.025f,.02f,.024f});},viridian,Flask,11,10);
        cylinder(s,{-.177f,.058f,0},{-.177f,.2f,0},.054f,.054f,paper,Cloth,12);
        for(int k:{-1,1}){
            orb(s,{.103f,.073f,.079f*k},{.064f,.061f,.077f},k>0?ochre:ruby,Pear,9);
            V p={0,-.364f,.407f*k};
            cylinder(s,p,p-Y*.049f,.183f,.168f,umber,Seat,11);
            for(int j:{-1,1})s.stick(p+X*(j*.131f),p-Y*.407f+X*(j*.158f),.025f,ink,Cane,7);
            cord(s,[&](float u){return p+V(.163f*cs(pi*u),.457f*sn(pi*u),.121f*k);},.021f,.024f,charcoal,Cane,11,7);
        }
    }
}
struct Collage{
    Stage&s;Song&a;
    View v[3];V pole,L,R,pleat;
    float t,px,scale;
    Collage(Stage&s,Song&a):s(s),a(a),t(s.t){
        V target=mix(a.boxen(0,.156f,.037f),a.head.p,.249f+.128f*a.wide);
        target.y+=.113f*a.press-.052f;
        target.x+=.133f*(1-S(.014f,.353f,t));
        float width=1.826f+.691f*window(.07f,.27f,.463f,.69f,t)+.188f*a.press-.192f*S(.626f,.864f,t);
        float az=.537f-.749f*S(.02f,.651f,t)+.144f*S(.766f,1,t);
        float len=width*1.041f;
        V eye=target+orient(az,.118f+.33f*cs(7*t),len);
        v[0]=View(s.W,s.H,eye,target,1.051f,Y+X*.062f*sn(9*t));
        V nose=a.head(0,-.028f,.133f);
        pole=v[0].screen(nose);px=v[0].lens*pole.z;
        L=v[0].screen(a.end[0].p);R=v[0].screen(a.end[1].p);pleat=v[0].screen(a.boxen.p);
        v[1]=View(s.W,s.H,a.head.p+orient(1.206f+a.lean,.091f,len*.81f),a.head.p,1.047f,Y-X*.192f);
        V b=v[1].screen(nose);
        v[1].w2+=pole.x+.014f*px-b.x;v[1].h2+=pole.y-.025f*px-b.y;
        v[2]=View(s.W,s.H,target+V(-.38f,.82f,.548f)*len,target,1.141f,Y+X*.172f);
        b=v[2].screen(a.end[1].p);
        v[2].w2+=R.x-.041f*px-b.x;v[2].h2+=R.y+.014f*px-b.y;
        s.cam=v[0];
    }
    // Each plane hinges on a projected joint. The folds fan out between
    // the two real endplates. The nose remains the common point of the
    // profile and frontal views even as the player leans and swivels.
    unsigned char plane(float x,float y){
        float X=(x-pole.x)/px,Y=(pole.y-y)/px;
        float u=(x-L.x)/(R.x-L.x),h=(mix(L.y,R.y,u)-y)/px;
        float w=a.open;
        float seam=.047f-.037f*a.big+.11f*Y-.014f*w;
        float crown=.229f+.731f*X;
        float chin=-.176f-.473f*X;
        float turned=S(.087f,.67f,w)*(1-window(.099f,.223f,.51f,.616f,t));
        if(Y>chin&&Y<.312f&&X>=seam&&X<seam+turned*(.292f-.271f*Y))return 1;
        if(X<seam&&X>-.178f-.384f*Y&&Y>.118f&&Y<crown+.141f)return 3;
        if(Y>-.134f&&Y<.136f&&X<.168f&&X>-.217f+.193f*Y)return 0;
        if(h<.241f){
            float d=u+(.517f-u)*h*.659f;
            if(d<-.096f)return h<.281f*d+.123f?4:6;
            if(d<.089f+.044f*h)return 0;
            if(d<.253f-.129f*h&&h>-.237f)return 2;
            if(d<.461f+.077f*h)return 3;
            if(d<mix(.461f+.077f*h,.577f+.281f*h,turned)&&h>-.071f)return 1;
            if(d<.67f+.232f*h)return 0;
            if(d<.823f-.327f*h&&h<.171f)return 5;
            if(d<1.127f)return 0;
            return h>.516f*(d-1.22f)?4:0;
        }
        if(X<-.146f&&Y<.297f+X*.365f&&X>-.33f-.24f*Y-.018f*a.press)return 4;
        if(X<-.163f){
            if(X<-.48f-.58f*Y)return Y>-.203f?0:3;
            if(Y>.149f-.332f*(X+.276f)+.586f*window(.181f,.294f,.532f,.672f,t))return 5;
            return 0;
        }
        if(X>.421f+.125f*Y)return Y>.096f-X*.239f?3:6;
        if(Y>.276f-.392f*X)return 6;
        return 0;
    }
    V pigment(Surface h,V sharp,int facet,int camera){
        float u=h.u,v=h.v;
        V p=h.p,c=h.c;
        int m=h.mat;
        if(dot(sharp,h.view)<0)sharp=-sharp;
        V n=unit(h.n*.367f+sharp*.633f);
        V key=unit({-.613f,.782f,.491f});
        float light=.526f+.431f*dot(key,n);
        float side=.261f*n.z+.739f*n.x;
        float angle=dot(n,h.view);
        float vertical=p.y+.212f*p.x+.056f*p.z;
        float crosscut=p.x*1.119f-p.y*.839f+.126f*p.z;
        float f=frac(vertical*4.391f+.814f*crosscut);
        float q=frac(crosscut*3.012f-vertical*.639f);
        float dry=.067f*n2(u*31,v*7)+.046f*n2(u*88,v*64);
        float pencil=frac(68*vertical+17*crosscut+.043f*n2(91*u,43*v));
        float hatch=.28f*pos(sn(42*f+2*q));
        V base=c;
        if(m==Plait){
            float fold=frac(18*u),crease=abs(fold-.5f);
            base=fold<.5f?mix(ruby,ochre,light*.564f):mix(slate,umber,.237f);
            if(crease<.042f||crease>.462f)base=ink;
            if(crease>.271f&&fold<.5f&&crease<.33f)base=paper;
        }
        if(m==Teeth||m==Key||m==Ivory)base=paper;
        if(m==Floor)base=(int(u*45)+int(v*48))%2?blue:dust;
        if(m==Window){
            base=(int(floorf(p.x*3))+int(floorf(p.y*4)))%2?ash:mustard;
            base=mix(base,slate,.31f);
        }
        if(m==Wall)base=mix(umber,dust,f);
        if(m==Lamp)return paper;
        if(m==Frock){
            float k=frac(11*u);
            base=k<.271f?umber:k>.856f?rose:ruby;
        }
        float wedge=(f<.78f*q?.09f:-.023f)+.036f*(q-f);
        if(m==Thumb||m==Plait||m==Eye||m==Black)wedge*=.317f;
        float a0=frac(2.712f*p.x+1.243f*p.y+2.183f*p.z);
        float a1=frac(2.016f*p.y-.737f*p.x-.762f*p.z);
        float level=a0<a1?.24f-.439f*a0:-.419f+.597f*a1;
        if(m!=Sharp&&m!=Teeth&&m!=Plait&&m!=Thumb&&m!=Brass&&m!=Ivory){
            float f=m==Flesh?.831f:1.f;
            wedge+=level*f;
            if(a0<a1)base=mix(base,(f<1?mustard:paper),(.178f+.166f*a1)*f);
            else if(a0>.893f)base=mix(base,slate,.214f);
            if(a1<.018f&&m>=100)base=ink;
        }
        if(m==Flesh){
            float cheek=frac(u*3+.416f*v);
            base=mix(base,cheek<.276f?umber:cheek<.73f?ochre:paper,.361f);
            wedge+=.131f*(cheek-.5f);
        }
        float shadow=m>=100?.995f:s.visibility(h.p,.012f);
        float tone=.51f+.616f*light-.18f*(1-shadow)+wedge+.137f*side;
        if(m==Eye||m==Black||m==Sharp||m==Brow)return ink*(.891f+dry);
        if(m==Brim||m==Shade)tone+=.091f*angle;
        if(m==Key||m==Ivory||m==Teeth)tone=.889f+.168f*light;
        float shifts[7]={0,.027f,-.019f,.073f,-.032f,.087f,-.027f};
        tone+=shifts[facet];
        if(m==Flesh)tone+=.107f;
        float rubbed=1+dry;
        if(pencil<hatch&&tone<.872f&&q<.732f)rubbed*=.731f;
        V toneColor=mix(ink,base,sat(tone));
        toneColor=mix(toneColor,paper,min(.38f,pos(tone-1)*.85f));
        if(q>.512f&&f<.382f&&m>=100)toneColor=mix(toneColor,slate,.229f);
        return toneColor*rubbed;
    }
    void assemble(){
        int W=s.W,H=s.H,N=W*H;
        vector<unsigned char> planeID(N),viewID(N),kind(N,Wall);
        vector<V> canvas(N,dust),sharp(s.tri.size());
        vector<float> depth(N);
        for(int i=0;i<int(s.tri.size());i++){
            Tri t=s.tri[i];V a=s.verts[t.a].p;
            sharp[i]=unit(cross(s.verts[t.b].p-a,s.verts[t.c].p-a));
        }
        for(int y=0;y<H;y++)for(int x=0;x<W;x++){
            int i=x+y*W;int id=plane(x+.5f,y+.5f);
            planeID[i]=id;viewID[i]=s.control?0:id%3;
        }
        s.raster<true>();
        for(int camera=0;camera<(s.control?1:3);camera++){
            s.cam=v[camera];
            s.raster<false>();
            for(int i=0;i<N;i++){
                if(viewID[i]!=camera)continue;
                Hit h=s.hits[i];if(h.t<0)continue;
                Surface a=s.surface(h);
                canvas[i]=pigment(a,sharp[h.t],planeID[i],camera);
                kind[i]=a.mat;depth[i]=h.depth;
            }
        }
        s.color.assign(s.w*s.h,{});
        for(int y=0;y<H;y++)for(int x=0;x<W;x++){
            int i=x+y*W;V c=canvas[i];
            float scale=W/1024.f;
            float drag=n2(.076f*x/scale,.056f*y/scale);
            int r=clamp(int(scale*(1.456f+.71f*drag)+.411f),1,6);
            if(x>r&&x<W-r&&y>r&&y<H-r){
                bool cut=false,key=false,lit=false,thin=false;
                for(int j:{i-r,i+r,i-r*W,i+r*W}){
                    if(planeID[i]!=planeID[j])cut=true;
                    if(kind[i]!=kind[j]&&kind[i]<100){
                        if(depth[i]>depth[j]||kind[i]==Teeth||kind[i]==Key)key=true;
                        else lit=true;
                    }
                    if(depth[i]-depth[j]>.057f*sq(depth[i]))thin=true;
                }
                if(cut&&!s.control)c=mix(c,planeID[i]%2?ink:paper,.431f+.318f*drag);
                else if(key||thin)c=mix(c,ink,.846f+.117f*drag);
                else if(lit&&drag>.16f)c=mix(c,paper,.317f);
            }
            float chalk=randpm(x,y)*.073f+.04f*n2(x*.38f,y*.61f)+.021f*sn(y*2+x*.116f);
            s.color[x/s.ss+y/s.ss*s.w]+=c*((1+chalk)/(s.ss*s.ss));
        }
    }
};
void run(Stage&s){
    Song song(s.t);Collage c(s,song);
    cafe(s);couples(s,song,1);couples(s,song,-1);player(s,song);bellows(s,song);
    for(int k:{-1,1}){
        box(s,{k*3.5f,1.15f,.511f},{.053f,1.68f,2.92f},slate,Wall);
        for(int i=-4;i<=4;i++){
            box(s,{k*3.411f,1.428f,.469f*i},{.018f,.74f,.214f},ash,Window);
            box(s,{k*3.374f,1.52f,.469f*i},{.027f,.023f,.242f},ink,Beam);
        }
    }
    V key=unit(V(-.713f,1,.524f));s.shadows(1024,key*9+Y,Y,2.74f);
    c.assemble();
}
}
