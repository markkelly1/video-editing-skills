#pragma once
#include "loom.hpp"
namespace ramie {
constexpr V bone=rgb(0xfff0c9),pitchblack=rgb(0x2b2031),peach=rgb(0xf3955e),navy=rgb(0x142d48),ginger=rgb(0xe36d20),pink=rgb(0xe85f67);
constexpr V remnants[]={rgb(0xf75d36),rgb(0xefc255),rgb(0xf3e7ca),rgb(0x3aa88c),rgb(0x206e84),rgb(0xd44254),rgb(0xffb078),rgb(0x76bfa9),rgb(0xeee3c7),rgb(0xd18371),rgb(0x6384aa),rgb(0xf6d494)};
struct Bundle{
 Stage&s;float t,open,full,show,reach,wow;V fish;
 Bundle(Stage&s):s(s){
    t=s.t;open=S(-4,46,t);full=S(8,69,t);
    show=S(59,91,t);reach=window(96,117,124,141,t);
    wow=g(t,119,5);
 }
 // A common coordinate field buckles the seams, selvedges, panelling and rooms together.
 V map(V p){
    float h=full,x=p.x,y=p.y,z=p.z;
    float folded=1-h,slack=.034f+.128f*folded;
    float sag=g(x,0,1.43f)*sq(y/3.46f)*(.28f-.22f*h);
    float pleat=sn(7.48f*y+.23f*x)*(.34f*folded+.016f);
    float ripple=sn(6.7f*x+.86f*y+.072f*t);
    float width=.528f+.472f*open+.014f*sn(.215f*t)*h;
    float height=.184f+.816f*h+.052f*g(t,70,6)-.023f*g(t,78,6);
    return {x*width+.058f*sn(y*3.1f)*folded+.012f*sn(7*y+1.98f*z),
            .096f+y*height+.53f*slack*ripple-sag*(.54f+.41f*folded)+.02f*sn(2.43f*x+z),
            z*(.78f+.22f*h)+pleat+slack*sn(x*4.2f+.59f*y)+.033f*sn(x*6.4f+2.7f*y+.11f*t)};
 }
 void hem(V a,V b,V inward,V normal,V c,int j){
    if(s.control)return;
    float length=len(b-a),w=min(.058f,.134f*len(inward));
    if(length<.02f||w<.003f)return;
    V u=unit(inward),n=unit(normal);
    int count=max(5,int(length*12));
    s.grid(count,4,GAUZE,[&](float f,float g){
        float puff=sn(pi*g)*(.021f+.004f*sn(f*56));
        V p=map(mix(a,b,f)+u*(g*w))+n*(.006f+puff);
        return Point(p,c*.73f,60+f*length,g);
    });
    s.tube(count,4,SEAM,c*.676f,[&](float f){return map(mix(a,b,f)+u*(w*.938f))+n*.009f;},.0065f,n);
    if(j%2==0&&normal.z>.5f){
        int stitches=max(1,int(length/.078f));
        for(int i=0;i<stitches;i++){
            auto at=[&](float u0){return map(mix(a,b,(i+u0)/stitches)+u*(w*.61f))+n*.027f;};
            s.stick(at(.08f),at(.69f),.0048f,mix(c,bone,.69f),SEAM,4);
        }
    }
 }
 void patch(V a,V u,V v,int j){
    float l=len(u),h=len(v);
    V c=remnants[mix32(j+77)%12];
    V normal=unit(cross(u,v));
    int nu=max(3,int(l*12)),nv=max(4,int(h*14));
    float bow=.061f*randpm(j,7);
    s.grid(nu,nv,GAUZE,[&](float x,float y){
        float puff=sn(x*pi)*sn(y*pi)*(bow+.013f*sn(12*x+2*y+.149f*t));
        V p=map(a+x*u+y*v)+normal*puff;
        return Point(p,c,x*l,y*h);
    });
    hem(a,a+u,v,normal,c,j);
    hem(a,a+v,u,normal,c,j+1);
    hem(a+u+v,a+u,-u,normal,c,j+3);
    hem(a+u+v,a+v,-v,normal,c,j+4);
 }
 void scrap(V a,V u,V v,int j,int n=0){
    if(n<4&&len(u)*len(v)>.321f+.82f*noise(j,n)){
        float k=.277f+.463f*noise(j,419);
        if(len(u)>len(v)*(.71f+.52f*noise(j,n,94))){
            scrap(a,u*k,v,j*2+7,n+1);scrap(a+u*k,u*(1-k),v,j*2+12,n+1);
        }else{
            scrap(a,u,v*k,j*2+2,n+1);scrap(a+v*k,u,v*(1-k),j*2+1,n+1);
        }
    }else patch(a,u,v,j);
 }
 static constexpr float xmax=2.38f,F=.884f,sill=1.29f,top=2.63f;
 void block(){
    scrap({-xmax,0,F},X*(2*xmax),Y*sill,7);
    scrap({-xmax,sill,F},X*1.738f,Y*(top-sill),84);
    scrap({.995f,sill,F},X*(xmax-.995f),Y*(top-sill),98);
    scrap({-xmax,top,F},X*(2*xmax),Y*(3.44f-top),131);
    for(float side:{-1.f,1.f}){
        scrap({xmax*side,0,F},-Z*2*F,Y*3.44f,side<0?58:189);
        scrap({xmax*side,.023f,F},X*(side*.87f),-Z*2*F,side<0?9:19);
    }
    scrap({-xmax,0,-F},X*2*xmax,Y*3.44f,49);
    for(float h:{.015f,top}){
        V p={-xmax,h,F};
        scrap(p,-Z*(2*F),X*(2*xmax),357+int(h*10));
    }
    for(float e:{-1.f,1.f})scrap({.679f*e,sill,F},-Z*(2*F),X*(1.7f*e),int(528+e));
    // A real balcony projects from the middle cell. Its front lip gets a double turn.
    scrap({-.85f,sill,F},Z*.535f,X*2.02f,183);
    patch({-.85f,sill-.126f,F+.535f},X*2.02f,Y*.126f,91);
    for(float side:{-1.f,1.f}){
        V a={side*xmax,3.44f,F},b={side*xmax,3.44f,-F},d={side*xmax,3.44f,.19f};
        s.grid(18,13,GAUZE,[&](float x,float y){
            V edge=mix(a,b,x),end=V(side*(xmax+.39f),3.827f,.168f);
            V p=map(mix(edge,end,y));
            p.z+=.092f*sn(23*x)*sn(pi*y);p.y+=.034f*sn(31*x)*sn(pi*y);
            return Point(p,side<0?remnants[4]:remnants[5],x,y);
        });
        for(V v:{a,b})s.tube(16,5,SEAM,side<0?navy:pink,[&](float u){return map(mix(v,V(side*(xmax+.39f),3.827f,.168f),u));},.018f);
    }
    // Loose floor cloth carries the same join widths past the shell of the house.
    for(int j=-2;j<=2;j++)scrap({j*1.051f-.52f,.012f,F},X*1.038f,Z*(1.08f+.33f*noise(j)),342+j);
 }
 void hands(float e){
    V grip=map({e*(xmax+.39f),3.827f,.168f});
    // Thumb and hooked forefinger converge on the end of a gathered cloth.
    Local orig(s,pose(grip,0,.115f*sn(t*.083f),-.079f*e));
    V skin=rgb(0xf4ab80);
    auto p=[&](float x,float y,float z=0){return V(x*e,y,z);};
    auto digit=[&](V a,V b,V c,V d,float r){
        s.tube(15,12,FACE,skin,[&](float u){return cubic(a,b,c,d,u);},[&](float u){return r*(1-.28f*u+.092f*g(u,.51f,.14f));});
        s.egg(d,{r*.747f,r*.712f,r*.775f},skin,FACE,13,8);
    };
    s.egg(p(.989f,.379f,-.031f),{.689f,.411f,.351f},skin,FACE,24,16,pose({},0,0,.334f*e));
    for(int i=0;i<3;i++){
        float a=.126f*i;
        digit(p(.802f+a,.379f,-.156f),p(.339f+a,.313f,-.34f),p(.18f+a,-.324f,-.393f),p(.533f+a,-.21f,-.141f),.147f-.008f*i);
    }
    digit(p(.806f,.594f,-.192f),p(.147f,.621f,-.175f),p(.113f,.241f,-.147f),p(.008f,.023f,-.107f),.169f);
    digit(p(1.116f,.245f,.164f),p(.689f,.111f,.341f),p(.338f,-.103f,.159f),p(.058f,.026f,.106f),.237f);
    s.egg(p(.152f,.058f,.246f),{.142f,.102f,.036f},rgb(0xffc7a9),FACE,16,9,pose({},0,0,-.24f*e));
    V cuff=p(1.255f,.41f);
    s.tube(36,22,CLOTH,navy,[&](float u){return cuff+p(5.1f*u,1.58f*u+.51f*u*u,0);},[&](float u){return .49f+.169f*u+.032f*cs(43*u);});
    s.tube(5,18,CLOTH,bone,[&](float u){return cuff+p(.177f*u,.05f*u);},[&](float u){return .488f+.016f*sn(pi*u);});
 }
 void kitten(){
    V pivot=map({.084f,sill+.38f,F-.113f});
    float rise=.573f+.069f*sn(.218f*t)*show;
    float duck=window(0,2,54,73,t),bob=sn(.151f*t);
    float lean=S(72,93,t);
    V centre=pivot+V(.061f*bob,rise-.331f-.579f*(1-show)-.054f*wow,-.702f+.993f*lean);
    centre.y=max(.06f+.532f*full,centre.y-.25f*(1-S(47,65,t)));
    centre.z=min(.28f+.826f*lean,centre.z);
    float size=.011f+.989f*S(10,48,t);
    if(t<10)return;
    V neck=centre+V(0,-.349f,-.39f)*size;
    Frame body=pose(neck);body.x*=size;body.y*=size;body.z*=size;
    {Local l(s,body);s.egg({0,-.276f,-.15f},{.347f,.53f,.314f},ginger,MATTE,28,15);
      s.egg({0,-.268f,.054f},{.248f,.457f,.157f},bone,MATTE,24,14);}
    Frame head=pose(centre,.123f*show+.218f*reach+.146f*sn(.161f*t),-.05f*show+.145f*wow+.104f*S(128,143,t),.086f*bob-.32f*reach+.238f*wow+.083f*S(131,143,t));
    head.x*=size;head.y*=size;head.z*=size;
    {
        Local l(s,head);
        s.grid(50,29,HAIR,[&](float u,float v){
             float a=tau*u,b=pi*(v-.5f);V p={.474f*sn(a)*cs(b)*(1-.105f*sn(b)),.396f*sn(b),.408f*cs(a)*cs(b)};
             return Point(p,ginger,u,v);
        },true);
        for(float e:{-1.f,1.f}){
            V a{.116f*e,.213f,.147f},b{.476f*e,.059f,.037f},c{.401f*e,.627f-.107f*wow,-.047f},back{.242f*e,.237f,-.218f};
            s.grid(14,12,MATTE,[&](float u,float v){
                V q=mix(mix(a,b,u),c,v);q.z+=.047f*sn(u*pi)*sn(pi*v);
                return Point(q,mix(ginger,pink,S(.09f,.24f,min(u,1-u))*S(.89f,.63f,v)),u,v);
            });
            s.face(b,c,back,ginger);s.face(a,c,back,ginger);s.face(a,b,back,ginger);
            float blink=1-.924f*max(g(t,96,1.53f),g(t,120,2.37f));
            V eye{e*.194f+.019f*show,.047f-.017f*show,.362f-.011f*e*show};
            s.egg(eye,{.102f,.117f*blink,.063f},pitchblack,EYE,24,16,pose({},e*.37f));
            s.egg(eye+V(.016f,.007f,.037f),{.074f,.092f*blink,.043f},rgb(0x2d1725),EYE,18,13);
            if(blink>.24f){
                s.egg(eye+V(.045f,.047f,.074f),{.027f,.027f*blink,.019f},bone,GLINT,12,8);
                s.egg(eye+V(-.008f,-.023f,.083f),{.011f,.011f,.009f},bone,GLINT,8,6);
            }
            s.egg({.096f*e,-.089f,.357f},{.15f,.117f,.109f},bone,MATTE,20,12);
            for(int k=-1;k<2;k++){
                V a={e*.215f,-.096f+.021f*k,.413f};
                s.tube(8,4,MATTE,bone,[&](float u){return a+V(e*u*.379f,u*(.088f*k-.033f)+.066f*sn(pi*u),.078f*u);},
                    [&](float u){return .0056f-.004f*u;},Y);
            }
            s.tube(9,5,MATTE,pitchblack,[&](float u){return quadbez(V(0,-.086f,.462f),V(.037f*e,-.156f,.474f),V(.11f*e,-.118f,.462f),u);},.008f);
        }
        s.egg({0,-.059f,.474f},{.057f,.039f,.032f},rgb(0xa33c49),FACE,14,8);
    }
    V sillAt=map({.096f,sill,F+.389f});
    float step=S(69,88,t);
    if(t<44)return;
    for(float side:{-1.f,1.f}){
        float paw=side>0?reach:0;
        V foot=sillAt+V(side*.287f,.058f-.337f*(1-step)+.359f*sn(pi*step),.037f-1.16f*(1-step));
        foot=mix(foot,fish+V(-.162f,.029f,-.047f),paw);
        V root=neck+V(.222f*side,-.006f,.151f);
        s.tube(13,14,MATTE,ginger,[&](float u){return quadbez(root,mix(root,foot,.5f)+V(0,.177f,.057f),foot,u);},
          [&](float u){return .098f+.031f*sn(pi*u);},Y);
        s.egg(foot,{.144f,.108f,.122f},bone,MATTE,20,13);
        for(int k=-1;k<=1;k++)s.egg(foot+V(k*.073f,-.033f,.056f),{.055f,.067f,.086f},bone,MATTE,14,8);
    }
 }
 void snack(){
    V hook=map({.89f,3.44f,F+.487f});
    V pivot=map({.89f,3.44f,F});
    s.beam(pivot,hook,.021f,.017f,navy,SEAM,Y);
    s.stick(pivot,hook+Y*.021f,.013f,peach,SEAM,6);
    float l=.41f+1.28f*S(47,94,t);
    float ang=.128f*sn(t*.189f)-.156f+.329f*g(t,127,5.4f)-.208f*g(t,137,6);
    fish=hook+V(l*sn(ang),-l*cs(ang),.061f*cs(t*.14f)+.186f*show);
    s.stick(hook,fish,.0077f,rgb(0x853228),LINE,6);
    s.egg(hook,{.068f,.057f,.064f},pink,MATTE,14,8);
    Local local(s,pose(fish,.117f,0,.33f+ang));
    s.egg({},{.253f,.102f,.069f},rgb(0x5caeaf),STEEL,26,14);
    for(int j=-1;j<4;j++){
        float x=.038f*j;
        s.tube(8,4,STEEL,rgb(0x267f8c),[&](float u){return V(x+.014f*sn(pi*u),.079f*u-.026f,.07f*sqrt(pos(1-sq(x/.252f)-sq((.079f*u-.026f)/.101f))));},.0048f);
    }
    s.egg({-.033f,-.043f,.004f},{.196f,.063f,.072f},bone,STEEL,22,13);
    s.egg({-.141f,.016f,.058f},{.023f,.024f,.017f},pitchblack,EYE,12,7);
    for(float i:{-1.f,1.f})s.egg({.251f,.052f*i},{.126f,.038f,.043f},rgb(0x227985),STEEL,16,8,pose({},0,0,i*.59f));
 }
 void room(){
    s.box({0,-.184f,0},{12,.182f,10},rgb(0x6c382e),WOOD);
    s.box({0,4,-4.83f},{14,5,.13f},rgb(0xfde2a2),LAMP);
    for(int k=-8;k<=8;k++){
        s.box({k*1.49f,3.85f,-4.66f},{.051f,4.26f,.047f},rgb(0x75412e),ARCH);
        if(k>=0&&k<=6)s.box({0,1.218f*k,-4.66f},{13,.036f,.062f},rgb(0x743623),ARCH);
    }
    for(int j=-2;j<=2;j++){
        V p={j*2.9f,3.44f,-4.42f};
        s.tube(25,6,MATTE,rgb(0x584033),[&](float u){return p+V(.621f*sn(tau*u),.63f*cs(tau*u));},.055f);
    }
 }
};
void run(Stage&s){
    Bundle a(s);float t=s.t,open=a.open,full=a.full,close=S(69,134,t);
    V target{.07f+.218f*close,.584f+1.093f*full+.236f*close,.26f+.93f*close};
    V eye=target+V(-3.01f+5.16f*S(-11,104,t)-2.79f*S(88,147,t),3.18f-2.92f*S(-12,113,t),5.17f+1.5f*open-3.9f*close);
    s.cam=View(s.W,s.H,eye,target,.81f+.071f*full+.103f*close,roll(Y,.048f*sn(.043f*t)));
    s.shadows(1152,{2,5.2f,-3.4f},target,.775f);
    a.room();a.block();a.hands(-1);a.hands(1);a.snack();a.kitten();
    s.develop([&](Surface p,int x,int y){
        auto [pt,n,c,v,u,w,m]=p;
        if(m==DUST)return V(255,206,146);
        if(m==GLINT)return V(340,327,271);
        if(m==LAMP)return V(333,281,194)+V(66,65,54)*g(pt.x,2,1.46f)+white*tex(pt.x*8,pt.y*12)*6;
        V L=unit(s.light.f.p-pt);float d=dot(n,L),o=s.visibility(pt,.017f);
        if(m==HAIR){
            float r=abs(saw(u));
            if(w<.54f&&r<.26f)c=mix(bone,c,S(.32f,.52f,w));
            if(r<.137f&&w>.59f){
                float k=abs(saw(u*15));
                c=mix(c,rgb(0x944318),S(.188f,.09f,k)*S(.59f+.136f*r,.78f,w));
            }
            c+=white*tex(u*237,w*66)*8;
        }
        if(m==WOOD)c+=V(32,17,11)*(tex(pt.x,pt.z*17)+tex(pt.x*2,pt.z*69)*.46f);
        V out=c*(V(.639f,.62f,.61f)+V(.226f,.218f,.228f)*pos(dot(n,unit(V(-.44f,.63f,.51f))))+V(.74f,.52f,.39f)*pos(d)*o);
        if(m==FACE||m==HAIR||m==MATTE)out+=V(116,68,42)*power4(1-pos(dot(n,v)))*pos(.5f+d);
        if(m==ARCH)out=mix(out,rgb(0xf4ba80),.66f);
        if(m==STEEL)out+=V(74,61,41)*pos(n.y);
        if(m==SEAM)out+=c*.207f;
        return out;
    });
    s.layers([&](Surface p,V behind){
        auto [pt,n,c,v,u,w,m]=p;
        float oblique=1-pos(dot(n,v)),ridge=u>40;
        float weft=.059f*tex(u*189,w*3)+.063f*tex(u*5,w*168);
        float light=.958f+.131f*pos(n.y)+weft;
        V tint=c*(1.01f+.189f*pos(n.z))+V(14,9,6);
        if(ridge)tint=c*(.73f+.219f*sn(w*pi));
        float alpha=ridge?.474f:.386f+.133f*oblique;
        V through=mix(white,c/255.f,.229f+.084f*ridge)*behind;
        return mix(through,tint,alpha)*light;
    });
    s.finish(len(eye-target),6.91f,.147f,.113f,2.66f,.132f);
}
}
