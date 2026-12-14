// Sixteenth-century palette. A layer of relief slip sits beneath a clear glaze.
// Paint is deposited in plate coordinates before it is divided between fired tiles.
#include "stage.hpp"
using namespace art;
enum {WALL=1, EDGE, REVERSE, GARDEN};
constexpr V black=rgb(0x192533),blue=rgb(0x10398c),cobalt=rgb(0x113377),sky=rgb(0x1eaeb7),turq=rgb(0x078075),red=rgb(0xd4311b),milk=rgb(0xfaf6e5);
struct Ground{
    static constexpr int ppu=358,w=5*ppu,h=3*ppu;
    vector<V> pigment;
    vector<float> bole;
    void dab(V p,float r,V c,float load=0){
        float cx=(p.x+2.5f)*ppu,cy=(p.y+1.5f)*ppu,R=max(.8f,r*ppu);
        for(int y=max(0,int(cy-R));y<=min(h-1,int(cy+R+1));y++)
        for(int x=max(0,int(cx-R));x<=min(w-1,int(cx+R+1));x++){
            float r2=(sq(x-cx)+sq(y-cy))/sq(R);
            if(r2>1)continue;
            int i=x+w*y;
            pigment[i]=c;
            bole[i]=mix(load*sqrt(pos(1-r2)),bole[i],r2*.17f);
        }
    }
    template<class Fn,class Width>void paint(Fn path,Width width,V c,float border=.008f,float load=0){
        int steps=max(10,int(len(path(1)-path(0))*ppu*.79f));
        if(border>0)for(int i=0;i<=steps;i++){
            float u=i/float(steps);dab(path(u),width(u)+border,black);
        }
        for(int i=0;i<=steps;i++){
            float u=i/float(steps);
            dab(path(u),width(u),c,load);
        }
    }
    void reed(V a,V b,V c,V d,V color,float width,float border=.006f,float height=0){
        paint([&](float u){return cubic(a,b,c,d,u);},[&](float u){return width*(.924f+.076f*sn(13*u));},color,border,height);
    }
    void stroke(V a,V b,V c,float w,V pigment,float border=.006f,float height=0){
        paint([&](float u){return mix(mix(a,b,u),mix(b,c,u),u);},
        [&](float u){return w*powf(pos(sn(u*pi)),.88f);},pigment,border,height);
    }
    void tulip(V p,float a,float k){
        auto xy=[&](float x,float y){return p+roll(V(x,y)*k,a);};
        stroke(xy(0,-.07f),xy(.047f,.14f),xy(.05f,.603f),.132f*k,red,.009f,.006f);
        for(float d:{-1.f,1.f}){
            auto petal=[&](float u){return cubic(xy(0,-.06f),xy(.22f*d,.043f),xy(.087f*d,.287f),xy(.186f*d,.709f-.087f*d),u);};
            paint(petal,[&](float u){return .073f*k*sn(pi*powf(u,.579f));},red,.011f,.007f);
            stroke(xy(.05f*d,.026f),xy(.143f*d,.15f),xy(.136f*d,.461f),.015f*k,milk,0);
            stroke(xy(-.024f*d,-.094f),xy(.09f*d,-.043f),xy(.147f*d,.106f),.039f*k,turq,.006f);
        }
        stroke(xy(.006f,.037f),xy(.024f,.237f),xy(.041f,.473f),.028f*k,blue,.005f);
        for(int j=1;j<4;j++)dab(xy(.02f,.123f+j*.048f),.013f*k,milk);
    }
    void carnation(V p,float a,float k){
        auto xy=[&](float x,float y){return p+roll(V(x,y)*k,a);};
        for(int i=-5;i<=5;i++){
            float theta=i*.19f;
            V aim={sn(theta),cs(theta)};
            V tip=xy(aim.x*.491f,aim.y*(.487f+.043f*cs(i*3)));
            V n=roll(V(aim.y,-aim.x),a)*k;
            paint([&](float u){return mix(p,tip,u)+n*(.026f*sn(u*pi));},[&](float u){
                return k*(.008f+.041f*u+.006f*sn(u*29));
            },red,.009f,.007f);
            stroke(mix(p,tip,.09f),mix(p,tip,.39f)+n*.031f,mix(p,tip,.889f),.012f*k,milk,0);
            for(int j=-1;j<=1;j++){
                V tooth=tip+.028f*j*n+unit(tip-p)*(.028f+.021f*(j==0))*k;
                dab(tooth,.025f*k,black);
                dab(tooth,.019f*k,red,.005f);
            }
            dab(mix(p,tip,.882f),.012f*k,milk);
        }
        stroke(xy(0,-.124f),xy(0,.03f),xy(0,.182f),.094f*k,blue);
        for(int i=-1;i<=1;i++){
            stroke(xy(0,-.109f),xy(i*.093f,.061f),xy(i*.154f,.177f),.035f*k,turq);
            dab(xy(.053f*i,.041f),.014f*k,milk);
        }
    }
    void hyacinth(V p,V q,V r,V a,float k){
        reed(p,q,r,a,blue,.017f);
        for(int i=0;i<20;i++){
            float u=.361f+i*.033f;
            V c=cubic(p,q,r,a,u);
            V up=unit(cubic(p,q,r,a,u+.01f)-c);
            V side=V(-up.y,up.x)*(i%2?-1:1);
            V tip=c+(.165f*side+.107f*up)*k*(1-.7f*S(.74f,1.f,u));
            V e=unit(tip-c);
            V v={-e.y,e.x};
            stroke(c,tip-e*.12f*k,tip,.044f*k,blue,.005f);
            for(int j=-1;j<=1;j++){
                V m=tip+(v*j*.021f-e*.008f)*k;
                dab(m,.022f*k,blue);
                dab(m,.009f*k,milk);
            }
            stroke(c,tip-e*.101f*k,tip,.008f*k,sky,0);
        }
    }
    void saz(V a,V b,V c,V d,float k,V col){
        auto mid=[&](float u){return cubic(a,b,c,d,u);};
        auto radius=[&](float u){return .212f*k*powf(pos(sn(u*pi)),1.396f);};
        for(int j:{-1,1})for(int i=0;i<19;i++){
            float u=.096f+.045f*i;
            V e=unit(mid(u+.012f)-mid(u));
            V n=V(-e.y,e.x)*j;
            V p=mid(u)+n*(.49f*radius(u));
            V q=mid(u)+n*(radius(u)*1.246f)+e*.18f*k;
            stroke(p,p+n*(.72f*radius(u)),q,.041f*k,col,.008f);
        }
        paint(mid,radius,col,.004f);
        paint([&](float u){return mid(.027f+.89f*u);},[&](float u){return .043f*k*sn(u*pi);},milk,.007f);
        for(int i=0;i<21;i++){
            float u=.127f+.036f*i;
            V e=unit(mid(u+.015f)-mid(u)),v={-e.y,e.x};
            for(int j:{-1,1}){
                V n=v*j;
                stroke(mid(u)+n*(.046f*k),mid(u)+n*radius(u)*.74f,mid(u)+n*radius(u)*.99f+e*.095f*k,.009f*k,milk,0);
            }
            dab(mid(u),.026f*k*sn(pi*u),red,.006f);
        }
    }
    void bouquet(){
        V root={0,-1.169f};
        reed(root,{-.889f,-.814f},{-1.29f,-.16f},{-1.641f,.352f},turq,.023f);
        reed(root,{.329f,-.714f},{.815f,-.008f},{1.308f,.123f},turq,.021f);
        reed(root,{-.19f,-.692f},{-.081f,.139f},{-.237f,.488f},turq,.017f);
        reed(root,{-1.128f,-.501f},{-1.514f,-.951f},{-1.677f,-.647f},turq,.021f);
        reed(root,{.647f,-.816f},{1.642f,-.999f},{1.91f,-.576f},turq,.019f);
        hyacinth(root,{-1.399f,-.929f},{-.406f,.775f},{-1.277f,1.039f},1.08f);
        hyacinth({.073f,-1.111f},{1.044f,-.831f},{1.536f,-.179f},{2.109f,.628f},.82f);
        for(int i=0;i<2;i++){
            int d=i?1:-1;
            stroke({.041f*d,-1.164f},{.982f*d,-.795f},{1.756f*d,-1.129f},.084f,turq);
            stroke({.031f*d,-1.16f},{.94f*d,-.883f},{1.733f*d,-1.125f},.011f,milk,0);
            stroke({.027f*d,-1.157f},{.599f*d,-.855f},{.236f*d,-.443f},.055f,blue);
            stroke({.047f*d,-1.102f},{.521f*d,-.865f},{.236f*d,-.47f},.009f,milk,0);
        }
        stroke({.357f,-.689f},{.94f,-.131f},{.924f,.468f},.065f,turq);
        stroke({.357f,-.689f},{.954f,-.136f},{.929f,.468f},.009f,milk,0);
        stroke({-.866f,-.58f},{-1.57f,-.172f},{-1.789f,.198f},.058f,blue);
        stroke({-.866f,-.58f},{-1.54f,-.171f},{-1.786f,.198f},.009f,milk,0);
        saz(root,{-.201f,.082f},{1.136f,.135f},{.401f,1.199f},1.07f,blue);
        saz({-.284f,-1.054f},{-1.004f,-.273f},{-1.435f,-.147f},{-1.155f,.451f},.589f,sky);
        tulip({-1.641f,.352f},.361f,1.091f);
        tulip({1.308f,.123f},-.142f,1.309f);
        tulip({1.91f,-.576f},-.259f,.891f);
        carnation({-.237f,.488f},.144f,1.027f);
        carnation({-1.677f,-.647f},.559f,.923f);
    }
    Ground(){
        pigment.assign(w*h,milk);bole.assign(w*h,0);
        bouquet();
    }
    V get(float x,float y){
        return sample(pigment,w,h,(x+2.5f)*ppu,(y+1.5f)*ppu);
    }
    float z(float x,float y){
        int i=clamp(int((x+2.5f)*ppu),0,w-1),j=clamp(int((y+1.5f)*ppu),0,h-1);
        return bole[i+j*w];
    }
};
struct Tiles{
    Stage&s;Ground&g;float t;
    Tiles(Stage&stage,Ground&clay):s(stage),g(clay),t(s.t){
        s.cam=View(s.W,s.H,{-3.056f+4.198f*S(-.08f,1.163f,t),1.548f-1.944f*t,12.9f},{},1.89f+.207f*S(-.02f,.744f,t));
        s.shadows(1320,{-7+13*t,6,10},{},1.67f);
    }
    void kiln(int i,int j){
        float start=.086f*(i+2)+.066f*(1-j)+.043f*sn(i*4+j*7);
        float turn=S(start-.038f,start+.392f,t);
        float angle=pi*(1-turn)+.035f*sn(9*pi*turn)*turn*(1-turn);
        s.F=pose({float(i),float(j),.131f*sn(pi*turn)},angle);
        box(s,{},{.493f,.493f,.050f},rgb(0xd3bd91),EDGE);
        for(int q:{-1,1}){
            int n=q>0?85:41;
            s.grid(n,n,q>0?GARDEN:REVERSE,[&](float u,float v){
                float x=(u-.5f)*.986f,y=(v-.5f)*.986f;
                float bevel=S(.469f,.496f,max(abs(x),abs(y)));
                float r=1.f-.066f*(sq(x)+sq(y));
                float z=.078f*r-.023f*bevel+.0013f*n2(6*x+i,6*y-j);
                if(q>0)z+=g.z(x+i,y+j);
                return Point({x,y,z*q},{},x+i,y+j);
            });
        }
        s.F={};
    }
    V reverse(float x,float y){
        x=frac(x+.5f)-.5f;y=frac(y+.5f)-.5f;
        float r=hypotf(x,y),a=atan2f(y,x);
        float petal=abs(cs(4*a)),band=r-.205f-.141f*petal;
        V c=mix(blue,cobalt,petal);
        c=mix(c,sky,S(.013f,.004f,abs(r-.407f)));
        c=mix(c,milk,S(.044f,.031f,abs(band)));
        c=mix(c,turq,S(.018f,.007f,abs(r-.187f-.09f*petal)));
        c=mix(c,milk,S(.014f,.009f,abs(r-.066f-.049f*petal)));
        c=mix(c,red,S(.041f,.034f,r));
        float eye=hypotf(abs(x)-.371f,abs(y)-.371f);
        c=mix(c,sky,S(.082f,.077f,eye));
        c=mix(c,milk,S(.039f,.034f,eye));
        return c;
    }
    V garden(float x,float y){
        float d=min(2.5f-abs(x),1.5f-abs(y));
        if(d>.243f)return g.get(x,y);
        if(d>.214f)return cobalt;
        if(d>.192f)return milk;
        if(d>.162f)return sky;
        float p=2.5f-abs(x)<1.5f-abs(y)?y:x;
        float q=frac(4*p)-.5f;
        V c=blue;
        c=mix(c,milk,S(.019f,.011f,abs(d-.076f-.043f*sn(q*tau))));
        c=mix(c,milk,S(.024f,.018f,hypotf((abs(q)-.22f)*.197f,d-.08f)));
        return c;
    }
    V shade(Surface h){
        V p=h.p,n=h.n;
        float v=s.visibility(p,.019f);
        V l=unit(s.light.f.p-p);
        float f=pos(dot(n,l)),x=h.u,y=h.v;
        if(h.mat==WALL)return (rgb(0x113542)+white*(12*fb(p.x*21,p.y*16)))*(.51f+.52f*v);
        if(h.mat==EDGE)return (h.c+white*fb(p.x*69,p.y*43)*31)*(.48f+.42f*f)*(.69f+.31f*v);
        float bleed=fb(x*29,y*29),bloom=n2(x*9,y*8);
        x+=.0029f*bleed;y+=.0017f*bleed;
        V c=h.mat==GARDEN?garden(x,y):reverse(x,y);
        if(h.mat==GARDEN){
            c=mix(c,g.get(x+.0029f,y-.0016f),.146f*S(.26f,.28f,min(2.5f-abs(x),1.5f-abs(y))));
            float d=.0041f;
            n=unit(n+V(g.z(x-d,y)-g.z(x+d,y),g.z(x,y-d)-g.z(x,y+d),0)*12.f);
        }
        c*=.709f+.34f*f;
        c*=.761f+.239f*v;
        c+=white*(9*bleed+7*bloom+2*n2(x*201,y*201));
        V reflected=n*2.f*dot(h.view,n)-h.view;
        float dx=reflected.x-.215f+.606f*S(.734f,1.047f,t)+.021f*bloom;
        float spec=bell(dx*22.6f)*S(-.327f,.294f,reflected.y);
        float glint=powf(pos(dot(reflected,l)),64);
        float strip=S(.039f,.011f,abs(dx-.13f))*S(.312f,.143f,abs(reflected.y-.11f));
        return c+V(1,.975f,.901f)*((93*spec+27*strip+54*glint)*v+48*powf(1-sat(dot(n,h.view)),4));
    }
    void render(){
        s.grid(66,42,WALL,[](float u,float v){return Point({u*11-5.5f,v*7-3.5f,-.653f},{});});
        for(int i=-2;i<=2;i++)for(int j=-1;j<=1;j++)kiln(i,j);
        s.develop([&](Surface h,int,int){return shade(h);});
        for(int i=0;i<s.w*s.h;i++)s.color[i]+=white*(1.6f*randpm(i));
        s.emit();
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 64;
    int w=atoi(argv[2]),h=atoi(argv[3]),a=atoi(argv[4]),k=atoi(argv[5]);Ground glaze;
    for(int f=a;f<a+k;f++){Stage s(w,h,2,f/143.f,'a');Tiles(s,glaze).render();}
}
