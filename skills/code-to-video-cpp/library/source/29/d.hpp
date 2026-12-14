#pragma once
#include "figure.hpp"
namespace folheto{
using namespace art;
enum {Hide=1,Locks,Eye,Ink,Shell,Headband,Skin,Deltoid,Muscle,Scoop,Cut,Waist,Trunks,Trim,Boot,Stitch,
      Uniform,Braid,Shoe,Teeth,Referee,Plane,Moustache,Hat,Star,Cord,Back=100,Gallery,Public,Banner,Stave,Wire,Mat,Ridge,Lamp,Sky};
const V black=rgb(0x161216),paper=rgb(0xffe4a3),ivory=rgb(0xffefc6),tan=rgb(0xd7763e),bronze=rgb(0x8a3429),
        leather=rgb(0x56342c),plum=rgb(0x47303a),gold=rgb(0xfba739);
template<class T>T path(float t,std::initializer_list<std::pair<float,T>> samples){
    const auto *p=samples.begin();
    int n=samples.size(),i=0;
    while(i<n-2&&t>p[i+1].first)i++;
    int l=max(0,i-1),r=min(n-1,i+2);
    float u=lin(p[i].first,p[i+1].first,t),dt=(p[i+1].first-p[i].first)/3;
    T a=(p[i+1].second-p[l].second)*(dt/(p[i+1].first-p[l].first));
    T b=(p[r].second-p[i].second)*(dt/(p[r].first-p[i].first));
    return cubic(p[i].second,p[i].second+a,p[i+1].second-b,p[i+1].second,u);
}
struct Throw {
    float t,enter,heave,unroll,fly,crash,settle,nearTurn,placed,breath;
    Frame left,right;
    float ang,lean;
    Throw(float f):t(f){
        enter=S(.132f,.359f,t);heave=S(.398f,.583f,t);
        unroll=S(.596f,.832f,t);fly=S(.569f,.718f,t);crash=S(.76f,.877f,t);
        settle=S(.846f,.986f,t);nearTurn=S(.079f,.491f,t);placed=S(.169f,.426f,t);breath=sn(24*t);
        float swing=sn(enter*pi);
        V a={.051f-.157f*enter+.074f*heave+.171f*unroll+.166f*settle,
             .782f-.195f*S(.168f,.383f,t)+.219f*heave-.096f*unroll+.067f*settle+.012f*breath,
             .036f+.156f*swing+.064f*enter};
        float heading=-1.27f+2.801f*enter-.38f*settle;
        lean=.327f-.191f*swing+.49f*placed+.376f*heave+.113f*fly-.97f*S(.747f,.981f,t);
        left=pose(a,heading,lean,-.125f*swing-.096f*sn(pi*heave));
        V b=path<V>(t,{{0,{-.757f,.863f,-.057f}},{.149f,{-.617f,.824f,-.083f}},
            {.31f,{-.532f,.833f,-.137f}},{.418f,{-.476f,.898f,-.126f}},{.481f,{-.371f,1.098f,-.093f}},
            {.571f,{-.148f,1.27f,-.079f}},{.629f,{.204f,1.445f,-.055f}},
            {.701f,{.863f,1.588f,-.035f}},{.769f,{1.357f,1.139f,.017f}},
            {.805f,{1.645f,.701f,.052f}},{.857f,{1.926f,.269f,.053f}},{.889f,{2.032f,.218f,.055f}},
            {.956f,{2.052f,.185f,.04f}},{1,{2.059f,.184f,.042f}}});
        ang=path<float>(t,{{0,.293f},{.17f,.225f},{.304f,.58f},{.418f,.76f},{.481f,1.12f},{.565f,1.366f},
            {.628f,1.574f},{.698f,2.436f},{.769f,3.32f},{.81f,3.961f},{.855f,4.704f},{.904f,5.216f},{1,5.715f}});
        // At the breakfall the shoulder rolls down into the broad back.
        b.y-=path<float>(143*t,{{0,0},{112,0},{115,.045f},{117,.128f},{118,.148f},{119,.136f},
             {121,.117f},{122,.094f},{123,.064f},{124,.05f},{126,.044f},{131,.033f},{143,.041f}});
        right=pose(b,1.316f+.244f*enter-.128f*sn(unroll*pi)-.546f*settle,ang,.047f*cs(19*t)-.119f*fly);
    }
    Frame boots(bool big,int k){
        bool near=k<0;
        if(!big){
            V from=near?V(.317f,0,-.081f):V(-.297f,0,.193f);
            V mid=near?V(-.309f,0,.354f):V(.181f,0,-.203f);
            V end=near?V(.123f,0,.361f):V(.568f,0,-.181f);
            float a=S(near?.127f:.216f,near?.263f:.356f,t);
            float b=S(near?.863f:.699f,near?.987f:.828f,t);
            V foot=mix(mix(from,mid,a),end,b)+Y*(.154f*sn(a*pi)+.101f*sn(pi*b));
            foot.x+=(near?.29f:-.19f)*sn(pi*a);
            return pose(foot,-1.42f+3.f*a+.24f*k);
        }
        V hip=right(.113f*k,0,0);
        V planted=near?V(-1.089f,0,.184f):V(-.39f,0,-.264f);
        float alpha=ang+(near?-.396f:.392f)*window(.343f,.498f,.725f,.829f,t);
        float reach=.963f-.106f*window(.414f,.576f,.629f,.824f,t)*(near?0:1)-.151f*crash;
        V swing={-sn(alpha)*reach,-cs(alpha)*reach,k*.086f};
        float u=near?S(.381f,.547f,t):S(.322f,.508f,t);
        V ankle=mix(planted+Y*.079f,hip+swing,u);
        V tip=near?V(2.659f,.074f,.287f):V(2.841f,.074f,-.225f);
        float roll=S(.773f,.893f,t);
        ankle=mix(ankle,tip,roll);
        ankle.y=max(.074f,ankle.y);
        V d=ankle-hip;
        ankle=hip+unit(d)*min(.972f,len(d));
        float pitch=alpha*u+.392f*sn(pi*u);
        pitch=mix(pitch,2*pi-1.158f,roll);
        ankle.y=max(ankle.y,.079f+.162f*pos(sn(pitch))+.055f*pos(-sn(pitch)));
        Frame a=pose(ankle,1.508f,pitch);
        a.p-=a.y*.078f;
        return a;
    }
};
struct Champion{
    Stage&s;Throw &q;
    bool big;
    Frame b,o;
    V hide,shirt;
    float scale;
    Champion(Stage&s,Throw &q,bool large):s(s),q(q),big(large){
        b=big?q.right:q.left;o=big?q.left:q.right;
        hide=big?tan:bronze;shirt=big?leather:plum;scale=big?1.119f:.984f;
    }
    void muscle(V root,V extremity,V across,float r0,float r1,float swell,int m=Muscle){
        V axis=extremity-root;
        Frame h=axes(root,across,axis);
        float l=len(axis);
        s.grid(22,17,m,[&](float u,float v){
            float a=tau*u;
            float r=mix(r0,r1,v)+swell*g(v,.343f,.259f);
            float tendon=r*(.96f+.056f*cs(3*a+.66f*v));
            return Point(h(tendon*sn(a),v*l,r*cs(a)),hide,u,v);
        },true);
    }
    void thighs(int k){
        Frame f=q.boots(big,k);
        V hip=b(.101f*k*scale,0,.008f);
        V ankle=f(0,.075f,0);
        V pole=mix(b.z+V(0,.13f,0),Y+V(0,0,-.19f),big?q.crash:0);
        V knee=ik(hip,ankle,pole+b.x*k*.317f,.441f*scale,.437f*scale);
        muscle(hip,knee,b.x,.095f*scale,.056f*scale,.026f*scale);
        muscle(knee,ankle,f.x,.055f*scale,.034f*scale,.021f*scale,Scoop);
        orb(s,hip,gray(.098f*scale),hide,Skin,16);
        orb(s,knee,gray(.059f*scale),hide,Deltoid,16);
        V he=mix(hip,knee,.303f);
        cylinder(s,hip,he,.112f*scale,.13f*scale,shirt,Trunks,20);
        cylinder(s,he,mix(hip,knee,.359f),.132f*scale,.13f*scale,ivory,Trim,24);
        cylinder(s,ankle,mix(ankle,knee,.384f),.061f*scale,.068f*scale,leather,Boot,21);
        for(int i=0;i<2;i++)cylinder(s,mix(ankle,knee,.31f-.061f*i),mix(ankle,knee,.346f-.061f*i),.07f*scale,.07f*scale,ivory,Stitch,16);
        Local shoe(s,f);
        orb(s,{0,.068f,.057f},V(.072f,.071f,.142f)*scale,leather,Boot,22);
        orb(s,{0,.076f,-.012f},V(.067f,.077f,.086f)*scale,leather,Boot,18);
        orb(s,{0,.021f,.056f},{.074f*scale,.024f,.153f*scale},black,Ink,18);
        for(int j=0;j<3;j++)arc(s,{-.063f,.087f,.079f+j*.033f},{0,.172f,.074f+j*.033f},{.063f,.087f,.081f+j*.033f},.006f,ivory,Stitch,8);
    }
    void chest(){
        Local actor(s,b);
        auto form=[&](float a,float v,float add=0.f){
            float rx=knots(v,{.093f,.186f,.166f,.151f,.163f,.194f,.211f,.244f,.235f,.189f,.072f});
            float rz=knots(v,{.062f,.144f,.133f,.13f,.124f,.132f,.149f,.153f,.139f,.103f,.064f});
            float chest=.029f*pos(cs(a))*g(v,.749f,.114f)*g(abs(sn(a)),.411f,.273f);
            return scale*V((rx+add)*sn(a),-.103f+.657f*v,(rz+add+chest)*cs(a));
        };
        s.grid(49,26,Shell,[&](float u,float v){return Point(form(tau*u,v),hide,u,v);},true);
        s.grid(47,12,Trunks,[&](float u,float v){return Point(form(tau*u,.009f+.231f*v,.012f),shirt,u,v);},true);
        s.grid(47,8,Waist,[&](float u,float v){return Point(form(tau*u,.212f+.132f*v,.024f),big?gold:paper,u,v);},true);
        for(float k:{.213f,.339f})cord(s,[&](float u){return form(tau*u,k,.026f);},.009f,.009f,black,Ink,40);
        for(int j=0;j<10;j++){
            V p=form(tau*j/10,.277f,.028f);orb(s,p,gray(.018f),black,Ink,10);
        }
        if(!big)for(int k:{-1,1}){
            s.grid(6,23,Headband,[&](float u,float v){
                float a=(.514f+.147f*u+.479f*v)*k;
                return Point(form(a,.332f+.609f*v,.005f),plum,u,v);
            });
        }
    }
    Frame cranium(){
        float tuck=big?window(.689f,.764f,.843f,.909f,q.t):0;
        float angle=big?-.243f+.771f*tuck-.242f*q.settle:-.119f-.407f*q.heave;
        V shoulder=b(V(0,.485f,0)*scale);
        V neck=shoulder+b.dir(V(0,.165f-.108f*tuck,.021f+.155f*tuck)*scale);
        Frame h=b.child(pose({},big?-.449f-.316f*q.heave+.337f*q.unroll:.076f-.629f*q.enter+.21f*q.settle,angle,.142f*sn(q.t*19)));
        h.p=neck;
        muscle(shoulder,h(0,-.047f,-.014f),b.x,.084f*scale,.066f*scale,.006f,Scoop);
        h.x*=scale*1.063f;h.y*=scale*1.036f;h.z*=scale*1.043f;
        return h;
    }
    void head(){
        Frame h=cranium();
        Face face;face.skin=hide;face.hair=black;face.blush=bronze;face.grin=big?-.2f:.231f+q.settle*.397f;
        face.wide=big?.849f+q.fly:.719f;face.open=big?.131f+.711f*q.fly:.31f+.509f*q.heave;
        face.skinID=Plane;
        face.lift=big?1.36f*q.unroll:-.082f;face.femme=false;face.sculpt(s,h,36);
        Local local(s,h);
        for(int k:{-1,1}){
            V p={.067f*k,.004f,.079f};
            orb(s,p,{.027f,.021f,.026f},ivory,Teeth,14,pose({},.471f*k));
            orb(s,p+V(k*.016f,-.002f,.014f),{.015f,.015f,.014f},black,Eye,12);
            float lift=big?.044f*q.fly:.004f;
            cord(s,[&](float u){return V(k*(.011f+.088f*u),.014f+lift+.031f*u-.008f*u*u,.112f-.061f*u*u);},.011f,.0043f,black,Locks,9);
            if(big)cord(s,[&](float u){return V(k*(.006f+.094f*u),-.052f-.026f*sn(3.53f*u)-.01f*u,.113f-.046f*u*u);},.023f,.005f,black,Moustache,12);
            else for(int j=0;j<14;j++)orb(s,{k*.093f*sn(j*.644f),.079f+.049f*cs(2.41f*j),.103f*cs(j*.641f)-.027f},gray(.034f+.021f*noise(j,k)),black,Locks,10);
        }
        orb(s,{0,-.068f,.102f},{.041f,.009f+.019f*q.fly,.014f},paper,Teeth,14);
        if(big)orb(s,{0,-.076f,.108f},{.031f,.006f+.007f*q.fly,.016f},black,Ink,13);
        cord(s,[&](float u){return V(.003f,.013f-.046f*u,.107f+.022f*u);},.005f,.009f,ivory,Teeth,9);
        if(!big){
            s.grid(38,4,Trim,[&](float u,float v){return Point({.131f*sn(tau*u),.044f+.029f*v,.143f*cs(tau*u)-.009f},paper,u,v);},true);
            for(int k:{-1,1})cord(s,[&](float u){return V(.064f*k*u,.074f+.084f*k*u+.031f*sn(4*u+15*q.t)*u,-.123f-.224f*u);},.023f,.01f,paper,Stitch,10);
        }else{
            for(int j=0;j<9;j++)orb(s,{0,.124f+.023f*sn(j*.413f),-.121f+.019f*j},gray(.036f),black,Locks,11);
        }
    }
    void arm(int k){
        V sh=b(V(.202f*k,.466f,.007f)*scale);
        bool near=k<0;
        float swap=S(.154f,.356f,q.t);
        float loose=big?S(.529f,.689f,q.t):S(.603f,.715f,q.t);
        V start=o(-k*.145f,.433f,.091f);
        V belt=o(-.19f,.099f,.065f);
        V hold=big?o(.199f*k,.513f,.062f):near?belt:o(.214f,.421f,.078f);
        if(big&&!near)hold=o(.112f,.16f,-.098f);
        V wrist=mix(start,hold,swap)+V(.06f,.146f,-.278f*k)*sn(swap*pi);
        V release=big?b(.423f*k,.712f,.283f):b(.381f*k,.435f,.516f);
        if(big){
            V cushion=b(.399f*k,.521f,-.347f);
            cushion.x+=.19f*sn(pi*q.crash);
            cushion.y=max(.049f,cushion.y);
            release=mix(release,cushion,window(.68f,.773f,.855f,.927f,q.t));
            release=mix(release,b(.343f*k,.027f,.429f),S(.793f,.915f,q.t));
            release.y=max(.075f,release.y);
        }else{
            release=mix(release,b(.298f*k,near?.978f:.036f,near?.147f:.196f),q.settle);
        }
        wrist=mix(wrist,release,loose);
        V d=wrist-sh;
        wrist=sh+unit(d)*min(.609f*scale,len(d));
        V pole=b.x*k-b.y*.63f-b.z*.243f;
        V elbow=ik(sh,wrist,pole,.324f*scale,.299f*scale);
        elbow.y=max(elbow.y,.063f);
        orb(s,sh,gray(.093f*scale),hide,Deltoid,17);
        muscle(sh,elbow,b.z,.078f*scale,.049f*scale,.023f*scale);
        orb(s,elbow,gray(.055f*scale),hide,Deltoid,15);
        muscle(elbow,wrist,b.x,.052f*scale,.036f*scale,.016f*scale,Scoop);
        cylinder(s,mix(elbow,wrist,.72f),mix(elbow,wrist,.941f),.051f,.043f,ivory,Trim,15);
        V aim=unit(wrist-elbow);
        if(big&&wrist.y<.241f){
            float u=S(.24f,.091f,wrist.y);
            aim=unit(aim+Y*pos(.201f-aim.y)*u);
        }
        if(!big&&near)aim=unit(mix(aim,o.y*-1,swap*(1-loose)*.84f));
        hand(s,axes(wrist,b.x,aim),hide,Hide,1.15f-loose*(big?1.f:.47f),k,.13f+loose*.205f);
    }
    void poseAll(){chest();thighs(-1);thighs(1);head();arm(-1);arm(1);}
};
void judge(Stage&s,Throw&q){
    float crouch=window(.147f,.439f,.557f,.807f,q.t),leap=sn(q.unroll*pi);
    float shock=window(.29f,.446f,.771f,.948f,q.t);
    V p={-.694f+.57f*(1-S(.167f,.372f,q.t))-.033f*shock+.81f*S(.641f,.964f,q.t),.71f-.526f*crouch+.076f*leap,-.874f};
    Frame f=pose(p,-.017f+.962f*q.unroll,.067f,-.142f*sn(q.t*14));
    float size=.77f;
    f.x*=size;f.y*=size;f.z*=size;
    V side=unit(f.x);
    for(int k:{-1,1}){
        V a=f(.088f*k,0,0),ankle={p.x+.224f*k,.039f,p.z+.163f};
        V b=ik(a,ankle,Z+.639f*k*X,.371f,.37f);
        limb(s,a,b,side,.064f,.051f,.013f,black,Boot);
        limb(s,b,ankle,side,.045f,.037f,.013f,black,Boot);
        orb(s,b,gray(.052f),black,Boot);
        orb(s,ankle,{.091f,.043f,.116f},black,Boot);
    }
    Local local(s,f);
    s.grid(36,15,Uniform,[&](float u,float v){
        float r=knots(v,{.179f,.211f,.186f,.211f,.239f,.114f});
        return Point(V(r*sn(tau*u),-.073f+.628f*v,.132f*cs(tau*u)),ivory,u,v);
    },true);
    for(int k:{-1,1}){
        V sh={.189f*k,.429f,.024f};
        V handP={k*(.361f+.162f*leap),.147f+.431f*shock+.172f*leap,.291f};
        V b=ik(sh,handP,{k*.8f,-1,0},.292f,.258f);
        limb(s,sh,b,Z,.081f,.062f,.009f,ivory,Trim,14);
        limb(s,b,handP,Z,.057f,.037f,.009f,tan,Muscle,14);
        hand(s,axes(handP,X,Y+X*.353f*k),tan,Hide,.14f,k,.47f);
    }
    V n={0,.701f+.026f*sn(18*q.t),.043f};
    cylinder(s,{0,.48f,0},n,.082f,.066f,tan,Skin,14);
    Frame turn=pose(n,.394f*q.unroll,-.112f-.226f*shock,.176f*sn(19*q.t));
    turn.x*=1.376f;turn.y*=1.421f;turn.z*=1.234f;
    Face face;face.skin=tan;face.skinID=Referee;face.hair=black;face.blush=bronze;face.open=shock;face.grin=-.14f;face.sculpt(s,turn,32);
    Local h(s,turn);
    for(int k:{-1,1}){
        V p={.043f*k,.006f,.097f};
        orb(s,p,{.044f,.041f+.012f*shock,.024f},black,Ink,17);
        orb(s,p+Z*.009f,{.034f,.026f+.013f*shock,.024f},ivory,Teeth,16);
        orb(s,p+V(.003f,.009f,.034f),gray(.013f),black,Eye,12);
        arc(s,p+V(-.031f,.046f+.015f*shock,.011f),p+V(0,.058f+.026f*shock,.016f),p+V(.03f,.047f+.014f*shock,.011f),.008f,black,Locks,9);
        orb(s,{.097f*k,-.012f,-.009f},{.018f,.034f,.016f},tan,Hide);
    }
    orb(s,{0,-.072f,.098f},{.017f+.012f*shock,.011f+.031f*shock,.022f},black,Ink);
    orb(s,{0,-.039f,.124f},{.013f,.016f,.017f},ivory,Trim);
    orb(s,{0,.073f,-.032f},{.11f,.079f,.121f},black,Locks,18);
}
// The fair wraps three-quarters of the way round the sand. A spectator can
// lift both arms without touching either adjacent head.
void fair(Stage&s,Throw&q){
    s.grid(14,18,Mat,[&](float u,float v){return Point({24*u-11,-.004f,25*v-12},paper,u,v);});
    for(int ring=0;ring<2;ring++){
        for(int i=-13;i<=13;i++){
            R r{i*439+ring*11};
            float a=i*.119f+ring*.061f,rad=4.641f+.523f*ring;
            float seed=r(-.38f,.51f);
            float jump=r(.121f,.241f)*sn(11*q.t+seed*4)*q.fly;
            float h=.51f+.321f*ring+r(-.144f,.157f)+jump;
            V p={.69f+sn(a)*rad,h,-cs(a)*rad};
            Local row(s,pose(p,-a,0,.051f*sn(17*q.t+i)));
            V hat=i%4?leather:black;
            int group=int(noise(i,ring+744)*5.99f);
            cylinder(s,{0,-.827f,0},{0,-.113f,0},.164f,.218f,i%3?leather:tan,Gallery,9);
            orb(s,{0,-.003f,.037f},{.131f,.168f,.143f},bronze,Public,12);
            if(group==1||group==2||group==4)cylinder(s,{0,.061f,.026f},{0,.118f,.015f},.245f,.191f,gold,Hat,15);
            if(group==0)for(int c=-3;c<=3;c++)orb(s,{c*.039f,.123f-.01f*c*c,.049f},gray(.076f),hat,Wire,9);
            orb(s,{0,.128f,.021f},{.161f,.093f,.15f},hat,Gallery,13);
            for(int k:{-1,1}){
                orb(s,{.056f*k,.011f,.166f},{.027f,.029f,.012f},ivory,Star,9);
                orb(s,{.061f*k,.01f,.176f},gray(.013f),black,Wire,7);
                float up=.14f+.316f*sn(14*q.t+i+k)*q.fly+seed;
                V a={.179f*k,-.174f,0},b={.259f*k,-.071f+up*.28f,.124f},c={k*(.234f+.067f*sn(13*q.t+i)),up,.219f};
                if(group==0||group==4)c={k*.187f,-.173f+.046f*sn(28*q.t),.281f};
                cylinder(s,a,b,.062f,.041f,hat,Gallery,8);
                cylinder(s,b,c,.038f,.029f,hat,Gallery,9);
                orb(s,c,{.042f,.067f,.047f},hat,Wire,8);
                if(group==2&&k>0){
                    float wave=.121f*sn(13*q.t+i);
                    V tip=c+V(wave,.544f,.011f);
                    s.stick(c,tip,.011f,black,Wire,7);
                    s.grid(8,5,Banner,[&](float u,float v){
                        return Point(tip+V(.349f*u,-.179f*v-.091f*u+.069f*sn(4*u+13*q.t)*u,.11f*sn(9*u+6*q.t)),ring?plum:gold,u,v);
                    });
                }
            }
            if(group==3||group==5){
                orb(s,{0,-.031f,.124f},{.066f,.036f,.041f},black,Wire,10);
                orb(s,{0,-.071f,.067f},{.118f,.128f,.072f},black,Gallery,12);
            }
            if(group==2||group==5){
                orb(s,{0,.192f,.047f},{.121f,.151f,.111f},leather,Gallery,11);
                cylinder(s,{0,.118f,.036f},{0,.178f,.028f},.156f,.136f,gold,Hat,15);
            }
            if(group==0||group==1)orb(s,{0,-.079f,.167f},{.027f,.032f,.011f},ivory,Star,8);
            if(group==4)orb(s,{0,-.07f,.17f},{.059f,.013f,.014f},black,Wire,11);
            if(group==1||group==4)for(int j=-2;j<=2;j++)orb(s,{.081f*j,.091f,.232f-.027f*j*j},gray(.012f),ivory,Star,7);
        }
    }
    for(int row=0;row<2;row++)cord(s,[&](float u){
        float a=(u-.5f)*3.16f;return V(.69f+4.184f*sn(a),.383f-.263f*row,-4.184f*cs(a));
    },.026f,.027f,black,Wire,65,8);
    auto lamp=[&](float a){
        return V(.688f+5.91f*sn(a),2.786f+.184f*sn(11*a),-5.911f*cs(a));};
    for(int i=-3;i<=3;i++){
        float a=i*.469f;
        V p=lamp(a);
        cylinder(s,p-Y*3.34f,p,.053f,.037f,leather,Stave,9);
        orb(s,p,{.211f,.215f,.19f},ivory,Lamp,21);
        for(int j=0;j<16;j++){
            float t=j*tau/16;
            auto d=dir(t);
            d=yaw(d,-a);
            cylinder(s,p+d*.229f,p+d*(j%2?.387f:.519f),.031f,.001f,leather,Stave,7);
        }
        if(i==3)continue;
        auto wire=[&](float u){return mix(p,lamp(a+.469f),u)-Y*(.372f*sn(pi*u));};
        cord(s,wire,.014f,.014f,leather,Wire,20,6);
        for(int j=0;j<8;j++){
            s.grid(6,5,Banner,[&](float u,float v){
                float d=sin(pi*u)*v;
                float w=(j+.5f+(u-.5f)*.863f*(1-.803f*v))/8;
                V p=wire(w)-Y*(v*(.249f+.031f*d))+V(.074f,.036f,.073f)*v*sn(a-j*1.13f+q.t*9+3*u);
                return Point(p,j%2?gold:plum,u,v);
            });
        }
    }
    // A second, wider circle of illuminated pennants encloses the sky.
    // Sand breaks away in pointed clods where the shoulder slaps the ring.
    for(int i=0;i<88;i++){
        R r{1991+73*i};
        float age=q.t*5.958f-r(4.87f,5.056f);
        if(age<0)continue;
        float a=r(0,tau),vel=r(.44f,2.306f),out=r(.384f,2.438f);
        V p=V(1.686f,.026f,.134f)+orient(a,age*(vel-4.901f*age),.125f+age*out);
        if(p.y<.016f)continue;
        V d=unit(orient(a,vel-9.79f*age,out));
        cylinder(s,p,p-d*r(.031f,.129f),r(.007f,.018f),.001f,leather,Wire,5);
    }
    V centre={.76f,1.568f,-7.821f};
    for(int i=0;i<59;i++){
        float a=i*tau/59;
        V d=dir(a);
        float length=2.828f+.974f*noise(i,21);
        V p=centre+d*(.963f+1.227f*noise(i,3)+.12f*cs(i*1.58f));
        V q=centre+d*(length+1.401f+1.762f*noise(i,60));
        V mid=mix(p,q,.61f);
        cylinder(s,p,mid,.002f,.081f,bronze,Ridge,6);
        cylinder(s,mid,q,.081f,.002f,bronze,Ridge,6);
    }
}
struct Press {
    Stage&s;
    V sun=unit({-.59f,.732f,.368f});
    float cut(Surface a){
        float u=a.u,v=a.v;
        V p=a.p,n=a.n;
        int m=a.mat;
        float k=pos(dot(n,sun)),edge=dot(n,a.view);
        float burr=.028f*n2(31*u,32*v)+.019f*n2(61*u,56*v);
        if(m==Ink||m==Locks||m==Eye||m==Moustache)return 1;
        if(m==Teeth||m==Trim||m==Stitch||m==Star)return 0;
        if(m==Boot)return k>.763f+burr&&edge>.316f?0:1;
        if(m==Uniform)return frac(15*u+.026f*sn(7*v))<.461f+burr;
        if(m==Waist)return edge<.196f||v<.126f||v>.892f;
        if(m==Trunks)return !(frac(12.31f*u+.427f*v)<.136f*k+burr&&k>.233f);
        if(m==Headband)return 1;
        if(m==Skin||m==Deltoid){
            float x=frac(u*8.1f+v*.438f);
            return !(x<.349f*k+burr&&k>.391f&&edge>.313f);
        }
        if(m==Referee)return edge<.094f;
        if(m==Plane)return edge<.14f||n.y<-.27f+.18f*cs(v*34);
        if(m==Hide){
            float zone=n.y+.617f*n.z-.136f*n.x;
            return !(zone>.491f+.196f*n2(19*u,17*v)&&edge>.117f&&k>.033f);
        }
        if(m==Muscle||m==Scoop||m==Shell){
            // Longitudinal white bites in the actual tapered muscle charts.
            float around=m==Shell?17:m==Scoop?8:9;
            float x=u*around+.153f*sn(5.4f*v+u*7)+.331f*v;
            float j=floorf(x);
            float start=.061f+.186f*noise(j,m);
            float end=.77f+.194f*noise(j,73);
            float f=lin(start,end,v);
            float width=(.113f+.258f*k)*sqrt(pos(sn(pi*f))) *(.57f+.57f*noise(j,5));
            float d=abs(frac(x)-.37f-.16f*cs(3*f));
            if(m==Shell){
                float a=abs(frac(u+.5f)-.5f);
                float f=S(.017f,.065f,a)*S(.243f,.141f,a);
                float height=v-.718f-.059f*cs(29*a);
                if(abs(height-.049f*sn(29*a))<.034f*f||abs(height+.113f)<.018f*f)return 0;
            }
            width*=S(.073f,.367f+.16f*noise(j,22),k);
            if(width<.008f||v<start||v>end)return 1;
            if(edge<.154f||s.visibility(p,.014f)<.212f)return 1;
            if(m==Shell&&v<.47f)return 1;
            return d>width+burr;
        }
        if(m==Mat){
            float a=p.z*5.39f+.156f*sn(5.319f*p.x)+.073f*n2(8*p.x,6*p.z);
            float h=frac(a),f=n2(5*p.x,floorf(a));
            if(s.visibility(p,.01f)<.639f)return h<.876f+.112f*f;
            if(h<.026f+.093f*f&&f>.046f)return 1;
            float q=abs(len(V(p.x-.693f,p.z)) -3.354f);
            return q<.024f||abs(q-.098f)<.019f;
        }
        if(m==Banner)return a.c.x<132||abs(u-.5f)>.394f+burr||v<.143f;
        if(m==Lamp)return edge<.423f;
        if(m==Hat)return v<.163f||v>.79f;
        if(m==Public)return k<.47f||edge<.391f;
        if(m==Gallery)return frac(14.1f*u+.43f*v)<.703f+.21f*sn(12*v+9*u);
        return 1;
    }
    void pull(){
        int W=s.W,H=s.H;
        s.raster<true>();
        s.raster<false>();
        vector<unsigned char> ink(W*H),m(W*H,255);
        for(int i=0;i<W*H;i++){
            Hit h=s.hits[i];if(h.t<0)continue;
            Surface a=s.surface(h);
            ink[i]=cut(a)>.5f;m[i]=a.mat;
        }
        s.color.assign(s.w*s.h,{});
        float px=W/1024.f;
        for(int y=0;y<H;y++)for(int x=0;x<W;x++){
            int i=y*W+x;
            float fibre=n2(.36f*x,.43f*y),grain=randpm(x,y);
            float damage=.65f*n2(.162f*x,.146f*y)+.35f*fibre;
            float mass=ink[i];
            int r=clamp(int((2.67f+damage*.934f)*px+.51f),1,9);
            if(x>r&&x<W-r&&y>r&&y<H-r){
                bool outside=false,join=false,enclosed=false;
                float d=s.hits[i].depth;
                for(int j:{i-r,i+r,i-W*r,i+W*r}){
                    if(m[i]>=100&&m[j]<100)outside=true;
                    if(m[i]<100&&m[j]>=100)enclosed=true;
                    if(m[i]<100&&m[j]<100&&d-s.hits[j].depth>.051f*d*d)join=true;
                }
                int halo=clamp(int(px*(7.1f+1.24f*damage)),1,20),diag=max(1,int(.707f*halo));
                if(m[i]>=100&&x>halo&&y>halo&&x<W-halo&&y<H-halo){
                    for(int j:{i-halo,i+halo,i-W*halo,i+W*halo,i-diag-W*diag,i+diag+W*diag,i-diag+W*diag,i+diag-W*diag})
                        if(m[j]<100)outside=true;
                }
                if(outside)mass=0;
                if(enclosed)mass=1;
                if(join&&!enclosed&&m[i]!=Eye&&m[i]!=Locks&&m[i]!=Teeth&&m[i]!=Ink)mass=0;
            }
            float t=.98f+.035f*grain+.057f*fibre+.057f*n2(.032f*x,.023f*y);
            V page=mix(rgb(0xffdf9e),rgb(0xffefc4),.47f+.32f*cs(.005f*y/px+.006f*x/px))*t;
            V mark=black+V(14,13,11)*(.36f*grain+.661f*damage);
            if(damage>.748f&&grain>.492f)mark=mix(mark,page,.761f);
            s.color[x/s.ss+y/s.ss*s.w]+=mix(page,mark,mass)*(1.f/sq(float(s.ss)));
        }
    }
};
void run(Stage&s){
    Throw q(s.t);
    float t=q.t;
    float v=window(.156f,.392f,.51f,.68f,t),travel=S(.532f,.878f,t);
    V focus=path<V>(t,{{0,{-.366f,.916f,.018f}},{.178f,{-.252f,.835f,0}},
        {.441f,{-.359f,.786f,-.032f}},{.562f,{-.196f,1.037f,0}},{.695f,{.698f,1.353f,-.031f}},
        {.803f,{1.219f,.844f,.055f}},{.871f,{1.384f,.613f,.038f}},{1,{1.296f,.786f,0}}});
    float az=-.623f+.851f*S(.017f,.526f,t)+.296f*travel-.098f*g(t,.821f,.049f);
    float width=3.706f-1.088f*v+.921f*S(.521f,.692f,t)-.546f*travel+.649f*g(t,.732f,.053f);
    V eye=focus+orient(az,.213f-.541f*v+.457f*travel,width*.967f);
    s.cam=View(s.W,s.H,eye,focus,.953f,Y+X*.091f*sn(8*t));
    fair(s,q);
    judge(s,q);
    Champion(s,q,true).poseAll();Champion(s,q,false).poseAll();
    Press block{s};
    s.shadows(1076,focus+block.sun*21,focus,3.83f);
    s.def=paper;
    if(!s.control)block.pull();
    else s.develop([&](Surface a,int x,int y){
        return mix(black,paper,(.326f+lum(a.c)*.0023f)*(.68f+.373f*dot(block.sun,a.n)+.188f*s.visibility(a.p)));
    });
}
}
