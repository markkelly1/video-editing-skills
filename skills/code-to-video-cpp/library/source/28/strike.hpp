#pragma once
#include "tailor.hpp"
namespace stride{
constexpr Material BLACKKEY=STONE;
using namespace tailor;
constexpr V lamp=rgb(0x101224),red=rgb(0xdb1917),paper=rgb(0xffefc7),blue=rgb(0x13182a),dark=rgb(0x240f1d);
constexpr float octave=179.2f,span=octave/7;
struct Tune{
 Stage&s;
 float t,offset,wind,chord,away,tight;
 float depth[43]={};
 struct Strike{int slot;float intensity;};
 Tune(Stage&s):s(s),t(s.t),offset(-4+3*S(16.7f,22.1f,t)+3*S(38.7f,44.1f,t)-2*S(61,73,t)),
    wind(window(61,75,76,81,t)),chord(S(81,86,t)),away(S(112,131,t)),tight(S(108,143,t)){
    for(int k=0;k<3;k++)for(int i=0;i<5;i++)for(int d:{-1,1}){
        int slot=3*k-4+(d>0?i:-1-i);
        depth[21+slot]=max(depth[21+slot],note(k,d,i));
    }
    for(int i=0;i<5;i++)for(int d:{-1,1}){
        int j=d>0?i:-1-i;
        depth[21+j]=max(depth[21+j],strike(d,i)*(1+.11f*g(t,88,2.94f)));
    }
    depth[21]=max(depth[21],S(90,103,t)+.55f*tight-.18f*g(t,119,3));
 }
 float note(int k,int d,int i)const{
    float h=2+22*k+2.78f*(d>0?i:4-i)+.87f*(d<0);
    return window(h-1.9f,h+.13f,h+.67f,h+2.61f,t);
 }
 float strike(int d,int i)const{
    float a=85+.32f*i-.58f*d,b=105+.95f*i-.65f*d;
    return window(a-3.1f,a,b,b+4.8f,t);
 }
 float press(int d,int i)const{
    return max({note(0,d,i),note(1,d,i),note(2,d,i),strike(d,i)});
 }
 Frame key(int j){
    return pose({(j+.5f)*span,0,-117},0,.139f*depth[j+21]);
 }
 void keyboard(){
    // Each lever is a rounded rectangular extrusion, with continuous lengths
    // along the top and lip so the same cut bends over the front corner.
    for(int j=-20;j<20;j++){
        Local l(s,key(j));
        auto top=[&](float x,float l){
            float theta=min(pi*.5f,max(0.f,(l-206)/3));
            return V(x,-3*(1-cs(theta))-pos(l-206-1.5f*pi),min(l,206.f)+3*sn(theta));
        };
        s.grid(8,106,KEY,[&](float u,float v){
            float x=(u-.5f)*24.27f,k=233*v;
            V p=top(x,k);
            p.y-=1.4f*sq(sq(x/12));
            return Point(p,red,x,k-117);
        });
        for(float d:{1.f,-1.f})s.grid(46,7,BOARD,[&](float u,float v){
            V p=top(d*12.13f,u*207);
            return Point(p-Y*(1+25*v),dark,u*207,v*26);
        });
    }
    for(int i=-18;i<20;i++){
        int q=(i+70)%7;
        if(q==0||q==3)continue;
        V p(i*span,0,-118);
        Local f(s,pose(p));
        s.grid(24,19,BLACKKEY,[&](float u,float v){
            float a=(u-.5f)*tau;
            float r=.82f+.17f*S(0,.6f,v)-.28f*S(.93f,1,v);
            float x=clamp(1.42f*sn(a),-1.f,1.f),y=clamp(1.42f*cs(a),-1.f,1.f);
            return Point({8*x*r,8+12*y*r,91*v},lamp,x*8,91*v);
        },true);
        box(s,{0,7.5f,89},{5.33f,9.5f,1.8f},lamp,MATTE);
    }
    box(s,{0,-48,0},{675,9,158},lamp,MATTE);
    box(s,{0,12,-142},{675,61,26},lamp,PLANK);
    box(s,{0,63,-174},{671,24,17},red,PLANK);
    for(float h:{21.f,29.f,62.f}){
        s.stick({-646,h,-113},{646,h,-113},h==21?2:1.31f,paper,LINEN,7);
    }
    for(int j=-10;j<=10;j++)for(int i=0;i<4;i++){
        V p(83*j,50,-113.6f);
        float a=i*tau*.25f;
        s.egg(p+V(sn(a),cs(a),0)*9,{4.62f,8,2},red,GEM,13,7,pose({},0,0,-a));
    }
    s.grid(54,6,WALL,red,1500,1200,[&](float u,float v){return V((u-.5f)*1654,973*v-264,-353);});
    box(s,{0,-64,141},{728,31,39},lamp,PLANK);
    s.grid(16,21,CLOTH,lamp,1349,273,[&](float u,float v){return V((u-.5f)*1611,-109,129+674*v);});
 }
 void digit(V root,V a,V b,V tip,float radius,V c,int id){
    int n=33;
    auto point=[&](float u){
        if(u<.37f)return spline(root*2-a,root,a,b,u/.37f);
        if(u<.71f)return spline(root,a,b,tip,(u-.37f)/.34f);
        return spline(a,b,tip,tip*2-b,(u-.71f)/.29f);
    };
    auto skin=[&](float angle,float u){
        float r=radius*section(u,{{0,1.11f},{.19f,.96f},{.37f,1.06f},{.58f,.92f},{.72f,.99f},{.87f,.89f},{.94f,.74f},{.98f,.41f},{1,.08f}});
        V y=unit(point(u+.001f)-point(u-.001f)),z=unit(cross(X,y)),x=cross(y,z);
        return point(u)+r*(x*sn(angle)+z*(.92f*cs(angle)));
    };
    s.grid(22,n,SKIN,[&](float u,float v){
        float a=tau*(u-.5f);
        return Point(skin(a,v),c,a,v);
    },true);
    // The nail is an ivory island. A slit runs from it to the end of
    // the finger on each plate, registering with the centre of a key.
    s.grid(9,8,LINEN,paper,13,9,[&](float u,float v){
        float h=.74f+.181f*u;
        float a=(v-.5f)*1.23f*powf(pos(sn(pi*u)),.36f);
        V p=skin(a,h);
        return p+unit(p-point(h))*.48f;
    });
 }
 void hand(int d){
    float raise=away,stance=window(16.7f,19,20,22.1f,t)+window(38.7f,41,42,44.1f,t);
    float beat=g(t,17,3)+g(t,39,3)+g(t,61,3);
    float reach=(offset+2.68f*d)*span;
    V slide(d*(103*raise+27*wind),119*raise+56*wind+19*stance,141*raise+21*wind);
    V knuckle(reach,52+6*sn(.57f*t)*(1-chord)-21*chord,82-5*beat);
    knuckle+=slide;
    V wrist=knuckle+V(d*(14+6*sn(t*.14f)),7+8*sn(.31f*t+d)+14*wind,75);
    Frame palm=poles(wrist,knuckle-wrist,Y);
    V cuff=wrist+V(18*d,4,48);
    V elbow=cuff+V(93*d,32,202);
    sleeve(s,elbow,cuff-Z*26,69,blue,CLOTH,1.31f,Y,.26f);
    band(s,wrist-palm.y*11,wrist-palm.y*56,42,red,paper,EMBROIDERY);
    s.grid(62,32,FACE,[&](float u,float v){
        float a=(u-.5f)*tau;
        float width=section(v,{{0,.48f},{.17f,.75f},{.49f,.93f},{.77f,1},{.90f,.99f},{.95f,.79f},{1,.04f}});
        float x=44*sn(a)*width;
        float muscle=1.7f*sn(13*a)*sq(v)+4*g(x*d,-20,17);
        float y=cs(a)*width*(23*(1-.28f*v)+muscle);
        V p=mix(wrist,knuckle,1.39f*v-.24f);
        return Point(p+V(x,y,4*sq(x/45)*S(.72f,1,v)),blue,a,v);
    },true);
    V thenar=knuckle+V(-d*28,-3,26);
    s.egg(thenar,{23,19,32},lamp,MATTE,26,16,pose({},.39f*d));
    for(int i=0;i<5;i++){
        float hit=press(d,i),h=pos(1-.19f*abs(i-2.1f));
        float x=(offset+d*(i+.5f))*span;
        float z=28+(1-chord)*(3*sn(t*.13f+2*i)+5*abs(i-2));
        float angle=.139f*hit*(1+.11f*g(t,88,2.94f));
        float contact=window(78,81,110,115,t);
        for(int j=0;j<3;j++){
            float beat=2+22*j+2.78f*(d>0?i:4-i)+.87f*(d<0);
            contact=max(contact,window(beat-4,beat-1.9f,beat+2.61f,beat+4.61f,t));
        }
        float stroke=(1-contact)*(8+12*sq(sn(.39f*t+.74f*i+d)))*(1-.57f*chord);
        float r=i==0?10.74f:i==4?8.48f:9.74f;
        V axis=unit(V(.055f*d,.81f,.54f));
        V tip=pose({x,0,-117},0,angle)(0,0,z+117)+Y*(stroke+(i==0?.19f:.028f)*r)+slide;
        if(i==0)tip.z+=11*(1-chord);
        V root=knuckle+V((i-2.52f)*20*d,1+4*sn(.91f*i),10-3*h);
        if(i==0)root=knuckle+V(-32*d,-6,26);
        V middle=tip+(i==0?unit(V(.095f*d,.55f,.83f))*26:axis*(17+5*h));
        V upper=::elbow(root,middle,V(-d*.067f,1,-1),i?34+7*h:43,i?20+6*h:27);
        if(i==0)upper=mix(root,middle,.52f)+V(-d*8,7,1);
        digit(root,upper,middle,tip,r,lamp,i);
    }
 }
 V ink(Surface a){
    auto [p,n,c,v,u,w,m]=a;
    V L=unit(s.light.f.p-p);
    float facing=dot(n,L),shine=pos(dot(n,unit(v+L))),edge=1-pos(dot(n,v));
    float shadow=s.pcf(p,n,.63f,1.41f);
    float su=(m==SKIN||m==FACE)?u*19.f:u;
    float sv=(m==SKIN||m==FACE)?w*86.f:w;
    float rough=wash(su*.87f,sv*1.46f),feed=wash(su*.41f,sv*.52f);
    bool bare=m==LINEN;
    bool bridge=false;
    if(m==KEY){
        float offset=w+.22f*rough,mid=abs(u+.12f*feed);
        float slot=sq(mid/4.31f)+sq((offset-8)/12.31f);
        bare=slot<1;
        bridge=mid<3.47f||abs(offset+18)<3.91f||abs(offset-31)<4.21f;
        if(offset<-23||offset>85)bridge=mid<1.92f;
        if(offset<-23&&abs(offset+87)<2)bridge=true;
        if(offset>93)c=dark;
    }
    if(m==BLACKKEY){
        bare=abs(w-64)+2.67f*abs(u)<10;
        bridge=abs(u)<1.45f&&w<64||abs(u+(w-64)*.38f)<1.6f&&w>=64;
    }
    if(m==SKIN){
        float x=abs(sn(u));
        bridge=(x<.32f&&cs(u)>.1f)||w>.808f;
        if(w<.34f)bridge=bridge&&x<.25f;
        if(w<.73f&&abs(w-.36f+.17f*sn(u))<.025f&&sn(u)<0)bridge=true;
        if(cs(u)<-.65f)c=red;
    }
    if(m==FACE){
        float x=sn(u)*43,ladder=x*(1+.47f*(.83f-w));
        for(int j=0;j<4;j++){
            float q=ladder-(j-1.5f)*20,mid=.62f+.038f*sq(j-1.5f);
            if(cs(u)>.21f&&sq(q/5.64f)+sq((w-mid)/.058f)<1)bare=true;
            if(cs(u)>.08f&&w>mid&&abs(q)<2.73f)bridge=true;
        }
        if(cs(u)>.03f){
            float wave=.24f+.14f*S(0,40,abs(x));
            bare=bare||abs(w-wave)<.018f&&abs(x)<34;
            bridge=bridge||abs(w-wave)<.022f||abs(w-wave-.062f)<.016f;
        }
    }
    if(m==PLANK){
        bridge=ridge(u/span*.5f)<.052f;
    }
    if(m==EMBROIDERY){
        bare=abs(w-4)<2.7f;
        bridge=ridge(u/28)<.061f;
    }
    if(m==CLOTH){
        float q=u+.3f*w;
        bare=ridge(q/61)<.012f;
        bridge=ridge(q/62)<.053f||ridge(w/109)<.032f;
    }
    if(m==WALL)return mix(red,lamp,.52f+.47f*sn(u*.011f));
    float k=facing*.57f+shadow*.43f+.04f*rough;
    bool whiteMark=bare||(!s.control&&bridge);
    V out;
    if(whiteMark){
        out=paper*(.62f+.38f*shadow+.027f*feed);
        if(facing<.12f)out*=.91f;
    }else{
        out=mix(c*.57f,c,S(.46f,.64f,k));
        out=mix(out,dark,S(.23f,.08f,k)*.63f);
        out+=red*(.16f*S(.65f,.93f,edge+.065f*rough));
        if(m==SKIN||m==FACE)out=mix(out,red,.79f*S(.64f,.85f,edge+feed*.067f));
        float drag=S(.66f,.82f,.67f*rough+.33f*feed);
        out=mix(out,paper,drag*.73f);
    }
    return out;
 }
 void expose(){
    float reach=offset*span*.39f;
    float x=reach-119+131*S(0,82,t)-9*tight;
    float up=S(3,88,t);
    s.cam=View(s.W,s.H,{x,432+10*up-246*tight,215-108*up+298*tight},{reach+13*tight,16-34*tight,32+1*tight},.939f+.091f*up+.244f*tight,unit(V(.31f*(1-up),.15f,-1)));
    s.shadows(1296,{-236,480,165},{reach,17,24},1.12f);
    s.def=dark;
    keyboard();hand(-1);hand(1);
    s.proof([&](Surface a,int,int){return ink(a);});
    grade(s,.011f,.097f,7.73f,.064f,.47f);
 }
};
void run(Stage&s){Tune u(s);u.expose();}
}
