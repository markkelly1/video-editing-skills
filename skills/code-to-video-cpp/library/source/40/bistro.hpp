#pragma once
#include "bent.hpp"
namespace cafe{
struct Cafe {
    Stage& s;
    float t,u;
    Cafe(Stage& s):s(s),t(s.t),u(t/143){}
    void table(V p,int j){
        Local a(s,pose(p));
        s.tube(47,28,METAL,blue,[](float v){return Y*(202*v);},
            [](float v){return 9+8*g(v,.17f,.09f)+4.22f*sq(sn(12*v))+7*g(v,.9f,.053f);});
        s.stick({0,190},{0,204},106,brown,WOOD,46);
        s.grid(53,1,CREAM,chalk,77,23,[](float u,float v){return course(u*tau)*(v*106)+Y*204;},true);
        s.tube(58,7,METAL,brass,[](float v){return course(tau*v)*106+Y*199;},3.41f);
        for(int j=0;j<3;j++){
            V d=course(j*tau/3.f);
            s.tube(30,9,METAL,blue,[&](float u){
                return cubic(Y*74,Y*6+d*13,Y*64+d*81,Y*4+d*75,u);
            },6.2f);
        }
        V cup(27+13*sn(j*9),209,8+39*cs(j*7));
        s.egg(cup,{33,5,31},chalk,CREAM);
        s.grid(29,16,CREAM,chalk,50,80,[&](float u,float v){return cup+Y*(3+28*v)+course(tau*u)*(13+9*sqrtf(v));},true);
        s.egg(cup+Y*30,{20,1,20},brown,WOOD);
        s.tube(28,7,CREAM,chalk,[&](float u){return cup+V(22+11*sn(u*tau),18+11*cs(u*tau));},3);
        s.tube(27,7,METAL,gold,[&](float u){return cup+Y*29+course(u*tau)*22;},1.24f);
        if(j%2==0){
            V base(-39,210,-13);
            s.egg(base+Y*18,{32,26,26},chalk,CREAM,21,14);
            s.egg(base+Y*48,{20,6,20},sage,CREAM,21,9);
            s.egg(base+Y*53,{7,7,7},gold,METAL);
            s.tube(24,8,CREAM,chalk,[&](float u){
                return base+V(-26-18*sn(pi*u),17+18*cs(pi*u));
            },4.5f);
            s.tube(22,10,CREAM,chalk,[&](float u){
                return base+cubic(V(21,13),{42,15},{39,53},{56,44},u);
            },[](float u){return 12-8*u;});
            s.tube(28,8,METAL,brass,[&](float u){return base+Y*36+course(tau*u)*24;},2.1f);
            return;
        }
        s.tube(28,22,CREAM,sage,[](float v){return V(-36,203+67*v,-13);},[](float v){return 14+9*sn(tau*.74f*v);});
        for(int i=0;i<7;i++){
            V tip(-41+randpm(i,73)*32,298+31*noise(i,81),-12+21*randpm(i,61));
            s.stick({-36,257,-13},tip,1.4f,sage,LEAF,7);
            for(int k=0;k<7;k++){
                float a=k*tau/7;
                s.egg(tip+polar(a)*9,{6,7,5},i%2?chili:chalk,LEAF,8,5);
            }
            s.egg(tip+Z*3,{7,7,6},gold,LEAF,9,6);
        }
    }
    void room(){
        s.grid(24,26,TILE,white,1,1,[](float u,float v){return V(2800*u-1400,-.44f,1200*v-489);});
        s.grid(26,22,WALL,white,1,1,[](float u,float v){return V(2800*u-1400,1056*v,-546);});
        for(int i=-3;i<=3;i++){
            float x=327*i;
            for(int j=0;j<4;j++){
                float y=133*j+144;
                s.box({x,y,-504},{165,5,8},blue,ARCH);
                s.box({x,y+2,-489},{166,1,4},brass,ARCH);
            }
            for(int k=-2;k<=2;k++){
                float h=x+k*81;
                s.box({h,374,-509},{k%2==0?6.f:2.f,290,9},blue,ARCH);
            }
            s.box({x,68,-437},{163,72,27},blue,ARCH);
            s.box({x,141,-436},{166,11,31},brown,WOOD);
            for(int j=0;j<3;j++){
                V p(x-112+111*j,73,-409);
                s.box(p,{47,48,6},sage,ARCH);
                for(int k=0;k<2;k++){
                    s.box(p+Y*(k?42:-42)+Z*7,{43,3,3},brass,METAL);
                    s.box(p+X*(k?41:-41)+Z*7,{3,44,3},brass,METAL);
                }
                s.box(p+Z*7,{39,39,1},blue,ARCH);
                s.egg(p+Z*11,{14,14,5},brass,METAL);
            }
            for(int j=0;j<2;j++){
                float y=309+87*j;
                s.tube(83,7,METAL,brass,[&](float u){return V(x+98*sn(u*tau),y+83*cs(u*tau),-472);},3.1f);
            }
            s.stick({x-166,-2,-396},{x-166,673,-396},21,blue,ARCH,19);
            for(float y:{37.f,57.f,154.f,166.f,432.f})s.egg({x-166,y,-396},{25,6,25},brass,METAL,17,8);
            s.tube(34,20,CLOTH,wine,[&](float u){return V(x,500,-427)-Y*96*u;},[](float u){return 14+33*u;});
            s.egg({x,399,-426},{43,9,42},chalk,LAMP,17,8);
        }
        for(int i=-2;i<=2;i++)table({379.f*i-132,0,-234-43*randpm(i,6)},i);
    }
    V tiles(V p,V r){
        float u=(p.x+p.z)*.014f,v=(p.z-p.x)*.014f,x=abs(frac(u)-.5f),y=abs(frac(v)-.5f);
        float border=max(x,y),q=std::hypot(x,y);
        int k=(int(floorf(v))+int(floorf(u)))&1;
        V c=k?V(49,97,88):V(237,207,157);
        if(q<.276f){
            float flower=.174f+.05f*cs(4*atan2f(x,y));
            c=mix(c,k?V(178,177,121):V(177,85,49),S(.065f,.013f,abs(q-flower))*.76f);
            c=mix(c,brass,S(.091f,.034f,q));
        }
        c=mix(c,V(118,82,62),S(.462f,.5f,border));
        c*=.93f+.06f*tex(p.x*.08f,p.z*.07f);
        return c;
    }
    void take(){
        Chair chair(s);
        float camx=-129+322*S(32,132,t);
        V target(camx,175+chair.y*.59f,27);
        s.cam=View(s.W,s.H,target+V(-208+96*u,84-37*u,862),target,1.081f);
        s.shadows(1600,{camx-310,730,-392},{camx,98,50},.68f);
        room();chair.make();chair.umbrella();
        s.develop([&](Surface d,int x,int y)->V{
            V p=d.p,n=d.n,c=d.c,r=refl(n,d.view),l=unit(s.light.f.p-p);
            if(d.mat==LAMP)return {288,216,142};
            if(d.mat==WALL){
                float b=tex(p.x*.008f,.013f*p.y)+.51f*tex(.024f*p.x,.026f*p.y);
                return mix(V(109,165,151),V(328,271,168),sat(.67f+.31f*b+.19f*sn(p.x*.02f)));
            }
            float sh=soft(s,p+n*1.4f,1.8f,1.7f),G=tex(d.u*.32f,d.v*.41f);
            float occ=1-.68f*contact(s,x,y,18);
            float k=pos(dot(n,l)),rim=1-dot(n,d.view);
            float blue=pos(dot(n,unit(V(.67f,.53f,.49f))));
            float dpth=1/s.hits[y*s.W+x].depth;
            if(d.mat==TILE){
                V tile=tiles(p,r);
                float beam=S(.1f,.25f,frac((p.x-.65f*p.z)/324.f))*S(.97f,.82f,frac((p.x-.65f*p.z)/324.f));
                V reflecting=mix(V(21,32,46),V(124,84,43),beam);
                return (tile*(V(.51f,.53f,.61f)+V(.68f,.47f,.24f)*(.6f+.4f*beam)*sh)+reflecting*(.68f*rim*sh))*occ;
            }
            if(d.mat==WOOD){
                float ring=sn(d.v*1.74f+2*tex(.01944f*d.u,d.v*.127f));
                c*=.88f+.11f*ring+.09f*tex(d.u*.08f,d.v*.64f);
            }
            if(d.mat==CLOTH){
                if(p.y>255 && c.x<45 && c.y>50)c*=1+.14f*sn(d.v*1.581f)+.061f*sn(d.u*.73f);
                float K=.98f+.043f*G;
                if(d.c.x>225&&d.c.y>164&&p.y<199){
                    float a=abs(sn(1.7f*d.u)),b=abs(sn(1.7f*d.v));
                    c*=.68f+.17f*a+.23f*b;
                }
                c*=K;
            }
            float spec=p16(pos(r.y))*.58f+p32(pos(dot(r,l)))*sh;
            V out=c*(V(.45f,.39f,.37f)+V(.76f,.56f,.36f)*sh*k+V(.33f,.43f,.53f)*blue+V(.38f,.26f,.14f)*pos(n.y));
            out+=V(255,206,135)*(sq(rim)*(.34f+.41f*sh*k)+spec*(d.mat==CLOTH?.22f:d.mat==METAL?1.2f:.43f));
            return mix(out*occ,V(236,170,113),S(983,1430,dpth)*.29f);
        });
        finish(s,.25f,180,.35f,1.55f,852,13.7f);
    }
};
void take(Stage& s){Cafe(s).take();}
}
