#pragma once
#include "studio.hpp"
namespace aria {
constexpr V gold=rgb(0xf2b55a),brick=rgb(0x6a2316),brass=rgb(0xaa6b32),wine=rgb(0x870820),ivory=rgb(0xffe5c3);
constexpr V light(411,369,456);
struct Scene{
    Stage& s;
    float t,drive,fall,turn,tilt,body,breath;
    Actor a;
    Frame hold;
    V hero;
    float e(std::initializer_list<std::pair<float,float>> k){return easing(t,k);}
    Scene(Stage& s):s(s),t(s.t),a{s}{
        drive=e({{0,-.02},{12,-.19},{26,-.38},{39,-.3},{53,.41},{66,-.39},{73,-.19},{85,.95},{91,1.03},{102,.45},{117,-.12},{139,-.36},{143,-.35}});
        fall=e({{0,-5},{12,5},{28,12},{36,10},{51,-28},{56,-21},{66,5},{77,8},{85,-9},{91,-24},{100,-8},{121,9},{137,5},{143,6}});
        turn=e({{0,-.21},{12,-.09},{29,.16},{39,.24},{52,.12},{59,.29},{66,.65},{73,.69},{84,.24},{91,.15},{102,.23},{117,.06},{135,-.14},{143,-.15}});
        tilt=e({{0,.035},{13,-.15},{31,-.26},{38,-.22},{51,.28},{58,.14},{68,-.17},{76,-.15},{84,.085},{92,.2},{103,-.03},{117,-.08},{136,-.12},{143,-.09}});
        float roll=e({{0,-.11},{16,-.04},{29,.075},{44,.035},{53,-.14},{66,-.125},{76,-.055},{85,.015},{96,-.041},{112,.061},{128,.145},{139,.1},{143,.11}});
        body=e({{0,.03},{28,-.25},{39,-.18},{54,.44},{72,-.26},{90,.84},{105,.37},{130,-.27},{143,-.14}});
        breath=e({{0,.42},{9,1},{32,.21},{46,.05},{65,.7},{88,.05},{112,.4},{131,.61},{143,.38}});
        hero={-53+39*drive,13+fall,18+49*drive};
        a.skull=pose(hero,turn,tilt,roll);
        if(const char* test=getenv("STUDY_PROFILE"))a.skull=pose(hero,atof(test),0,0);
        a.root={-65+29*body,-118+.31f*fall+4*breath,1+38*body};
        a.skin=rgb(0xe3a875);a.flush=rgb(0xc35342);a.rouge=rgb(0xa51920);
        a.brow=rgb(0x321816);a.iris=rgb(0x447778);a.sclera=rgb(0xe6cdae);
        a.eyeSize=.952f;a.wide=-.26f;a.age=.18f;a.bridge=.90f;a.leanness=.11f;a.makeup=.67f;
        a.open=e({{0,.83},{8,1.08},{16,.67},{34,.23},{48,.5},{57,1.19},{68,1.31},{78,.87},{85,.48},{95,.57},{109,1.06},{121,.84},{136,.86},{143,.85}});
        a.blink=max({window(16,26,34,43,t),window(46,49,51,55,t),window(82,85,89,94,t),window(117,120,121,125,t)});
        a.laugh=e({{0,.28},{9,.75},{14,.44},{23,1.43},{32,1.54},{38,.8},{43,.13},{50,.01},{61,.23},{68,.06},{76,.12},{82,1.24},{84,1.07},{86,.5},{88,0}});
        a.smile=e({{0,.14},{12,.05},{26,.44},{33,.4},{44,.8},{52,.78},{61,-.05},{68,-.15},{77,.01},{86,.06},{94,.17},{107,.75},{118,.62},{133,1.11},{143,.93}});
        a.pout=e({{0,.35},{8,.07},{18,.54},{28,.32},{36,.28},{43,.06},{56,.06},{65,.58},{73,.09},{80,.32},{85,.03},{89,0}});
        a.arch=e({{0,.13},{9,.49},{21,.85},{35,.97},{44,.17},{54,-.02},{60,.89},{68,1.02},{79,.52},{90,-.43},{96,-.04},{110,.47},{116,.33},{130,.28},{143,.11}});
        a.aside=e({{0,.21},{36,.08},{52,-.15},{61,.31},{67,.38},{81,-.06},{97,-.21},{107,-.19},{119,.08},{132,-.64},{143,-.47}});
        a.frown=.31f*g(t,26,14)+.43f*g(t,76,5);
        a.catchRose=S(84.9f,86.92f,t);
        a.seal=S(85.65f,89.6f,t);
        a.highNote=window(14,24,32,43,t)*S(.51f,1.41f,a.laugh);
        // Catch it on the lower lip, draw it to the incisors, press the lips over it.
        float catchEdge=window(84.15f,86.f,86.2f,88.75f,t);
        V bite={0,-49.1f-.91f*catchEdge,68.4f+2.41f*catchEdge};
        V anchor=a.skull(bite);
        // The stem stays in skull space after contact.
        float u=86-t,air=pos(u),stiff=1-S(78,86,t);
        float wave=sn(pos(t-86)*.49f)*expf(-pos(t-86)*.117f);
        V tip=anchor+V(3.6f*air,11.8f*air-.313f*air*air,4.45f*air+23*air*expf(-.192f*air));
        Frame grip=a.skull.child(pose(bite,-.055f,0,.026f));
        hold=grip;
        if(air>0){
            hold=pose(tip,turn-.055f-.44f*stiff,tilt*(1-stiff),roll+.026f-.022f*air);
        }
        V rose=hold(115,11+wave*7,18);
        a.gaze=mix(V(77,34,724),rose,window(51,55,98,104,t));
        if(t>117)a.gaze=mix(a.gaze,V(-127,7,650),S(119,123,t));
    }
    void field(){
        // Auditorium on a curve. A distant pool of footlights and two tiers of boxes.
        s.grid(38,19,WALL,[&](float u,float v){
            float sx=1600*(u-.5f),sz=-915+.00032f*sx*sx;
            return Point({sx,1030*(v-.5f),sz+16*sn(35*tau*u)},rgb(0x41141a)*(.65f+.28f*sn(34*tau*u+2*v)),u*1600,v*1030);
        });
        for(int j=-1;j<=1;j++){
            float y0=260*j+37;
            auto balcony=[&](float u,float offset,float front){
                float a=(u-.5f)*1.92f;return V(910*sn(a),y0+offset+38*sn(a),223-(917+front)*cs(a));
            };
            s.grid(85,10,ARCH,[&](float u,float v){
                return Point(balcony(u,v*85,19*sn(pi*v)),mix(wine,brass,.23f*sq(cs(v*5*pi))),u*1590,v*85);
            });
            for(float r:{-3.f,8.f,72.f,85.f})
                s.tube(68,8,ARCH,brass,[&](float u){return balcony(u,r,-16);},r<0||r>73?9.f:4.f);
            for(int i=0;i<34;i++){
                float u=(i+.5f)/34;
                V p=balcony(u,46,-26);
                s.egg(p,{13,19,6},gold,ARCH,9,6);
                if(i%3==1){
                    V p=balcony(u,103,-17);
                    s.egg(p,{7,20,7},gold,ARCH,9,5);
                    for(int k=-1;k<=1;k++){
                        V v=p+V(26*k,33-11*abs(k),0);
                        s.stick(p,v,2,brass,ARCH,6);
                        s.egg(v,{5,10,5},ivory*(1.28f+.56f*noise(i,j,k)),LAMP,8,6);
                    }
                }
            }
        }
        for(float d:{-1.f,1.f}){
            s.grid(77,20,ARCH,[&](float u,float v){
                float f=u*7*tau+4*v,fold=sn(f)+.33f*cs(2*f);
                V p(d*(235+u*174+57*powf(1-v,2)+15*fold),740*v-370,-345+fold*25);
                return Point(p,mix(rgb(0x510516),rgb(0xb91919),.57f+.32f*fold),u*272,v*600);
            });
        }
    }
    void diva(){
        a.neck(1.10f);
        { Local h(s,a.skull);a.head();
            // High arrangement of raven curls with stray hairs caught by the footlight.
            V brown=rgb(0x30130f);
            s.egg({-7,77,-53},{73,61,62},brown,HAIR,32,22);
            for(int k=0;k<29;k++){
                float a=tau*k/29,th=2.31f*k;
                V p(64*cs(a),91+27*sn(a),-56+19*sn(th));
                Frame f=pose(p,-a,th,th*.4f);
                float scale=15+7*noise(k,891);
                s.egg(p,{scale,scale*1.1f,scale},brown,HAIR,13,10);
                s.tube(35,6,HAIR,mix(brown,rgb(0x935031),noise(k,137)*.59f),[&](float u){
                    return f(scale*cs(tau*u),scale*sn(tau*u),scale*(u-.44f));
                },3.f);
            }
        }
        forehead(s,a,rgb(0x230e0e),rgb(0x643522),3.2f,-.24f,t);
        for(float d:{-1.f,1.f}){
            float swing=.03f*sn(t*.17f)+.28f*g(t,54,6)-.24f*g(t,68,6)+.22f*g(t,90,4)-.16f*g(t,100,5);
            V p=a.skull(78*d,-25.f,-1);
            Local l(s,pose(p,d*.58f+turn,swing*.4f,swing+d*.051f));
            s.egg({},{5,5,5},ivory,GEM,14,9);
            s.tube(32,6,METAL,gold,[&](float u){return V(8*sn(tau*u),-12+13*cs(tau*u),0);},1.1f);
            for(int k=0;k<12;k++){
                float h=k*pi/6;s.egg({8*sn(h),-12+13*cs(h),1},{1.62f,1.62f,1.62f},k%2?ivory:brass,GEM,8,5);
            }
            s.grid(18,16,GEM,ivory,35,23,[&](float u,float v){
                float r=7*sn(pi*v)*(.61f+v);
                return V(r*sn(tau*u),-22-22*v,r*cs(tau*u));},true);
        }
        Local coat(s,pose(a.root,-.065f+.14f*body,-.055f+body*.12f,-.043f+.08f*sn(.039f*t)));
        auto bust=[&](float u,float v){
            float p=u*tau;
            float flare=sn(.5f*pi*pos(v-.14f)/.86f);
            float radius=43+147*flare;
            float z=(37+59*flare)*cs(p);
            float h=28-12*cs(p)-13*sq(cs(p))-62*v+11*sq(sn(p))*sn(pi*v)-69*sq(v);
            float fold=(sn(23*p-v*5)+.4f*sn(57*p+v*10))*6*v;
            return V((radius+fold)*sn(p),h+.68f*fold,z+fold*cs(p));
        };
        s.grid(188,43,SILK,[&](float u,float v){
            V b=bust(u,v);
            float band=window(.09f,.11f,.17f,.19f,v);
            V c=mix(rgb(0x200f1f),rgb(0x6a0b1e),S(.13f,.29f,v));
            c=mix(c,brass,.41f*band);
            return Point(b,c,u*660,v*218);
        },true);
        for(int k=0;k<3;k++){
            float v0=k==0?.008f:k==1?.145f:.327f;
            int count=k==0?49:k==1?46:70;
            auto path=[&](float u,float lift=0.f){
                float p=tau*u;
                float v=v0+(k==2?.08f*cs(p)*cs(p):k==1?.046f*cs(p):0.f);
                return bust(u,v)+V((3+lift)*sn(p),3.5f+lift,(4+lift)*cs(p));
            };
            s.tube(126,6,METAL,gold,[&](float u){return path(u,-1.2f);},1.06f);
            for(int i=0;i<count;i++){
                float u=i/float(count),p=tau*u;
                V vtx=path(u,.74f);
                float r=(k==0?2.53f:k==1?3.25f:4.01f);
                s.egg(vtx,{r,r,r},(k==2&&i%2)?gold:ivory,GEM,11,7);
            }
        }
        for(int i=0;i<17;i++){
            float u=(i-8)*.027f;
            for(int d:{-1,1}){
                auto braid=[&](float v){
                    float x=u+.012f*d*sn(v*3*pi);
                    return bust(x,.213f+v*.46f)+V(3*sn(tau*x),3,3.2f*cs(tau*x));
                };
                s.tube(30,5,METAL,brass,braid,.67f);
            }
            V p=bust(u,.252f)+V(5*sn(tau*u),4,4*cs(tau*u));
            s.egg(p,{2.9f,4.8f,3.4f},gold,METAL,9,6);
        }
        V brooch=bust(0,.205f)+V(0,3,7);
        s.egg(brooch,{16,18,6},brass,METAL,24,12);
        s.egg(brooch+Z*4,{10,14,7},rgb(0x981529),GEM,19,12);
        for(int i=0;i<18;i++){
            float th=tau*i/18;
            s.egg(brooch+V(14*cs(th),17*sn(th),4),{2,2,2},ivory,GEM,9,6);
        }
    }
    void rose(){
        float air=pos(86-t);
        if(air>49)return;
        float wave=sn(pos(t-86)*.47f)*expf(-pos(t-86)*.079f);
        float bend=wave*8+2*sn(t*.16f);
        auto stem=[&](float x){
            float k=x*.008f;
            return V(x,k*k*(16+bend)+2*k,9*k*k+3*k);
        };
        Local l(s,hold);
        V olive=rgb(0x647230);
        s.tube(53,10,LEAF,olive,[&](float u){return stem(-94+209*u);},1.84f);
        for(int i=0;i<3;i++){
            V p=stem(i==0?-58:i==1?55:79);
            V q=unit(V(i==0?-1:1,i==1?-.85f:.69f,i==1?.31f:-.12f));
            V normal=unit(cross(q,Z));
            auto leaf=[&](float u,float v){
                float a=(u-.5f)*2,r=12*powf(pos(sn(pi*v)),.8f)*(1+.052f*sn(v*32*pi));
                return p+q*(v*47)+normal*(a*r+sn(v*pi)*6)+Z*(2.7f*a*a-v*v*3);
            };
            s.grid(11,36,LEAF,[&](float u,float v){return Point(leaf(u,v),mix(olive,rgb(0x263911),v*.57f),u*21,v*54);});
            s.tube(18,5,LEAF,rgb(0xc3a35c),[&](float v){return leaf(.5f,v)+Z*.12f;},[&](float v){return .64f*(1-v);});
            for(int k=0;k<8;k++)for(float d:{-1.f,1.f})
                s.tube(5,4,LEAF,olive*1.6f,[&](float u){return leaf(.5f+d*.47f*u,k*.09f+.1f+.16f*u)+Z*.15f;},.22f);
        }
        V base=stem(115);
        s.egg(base,{14,11,11},olive,LEAF,21,12);
        V axis=unit(V(.61f,.37f+.08f*wave,1));
        Frame f=upright(base,axis);
        Local flower(s,f);
        for(int i=0;i<31;i++){
            float a=i*2.39996f+.12f*sn(i*5),k=i/30.f,r=4+sq(k)*32;
            float bend=.42f+1.17f*k;
            float leafWidth=1.69f-.96f*sqrt(k);
            V colour=mix(rgb(0xb2021d),rgb(0xf61332),noise(i,44)*.85f);
            s.grid(17,13,BLOOM,[&](float u,float v){
                float w=u*2-1;
                float angle=a+w*leafWidth+.65f*v;
                float dist=(2+v*.8f)*k+(.34f+.66f*v)*r+2*sn((v*1.4f+.1f)*pi);
                dist+=3*sq(v)*(.68f+.60f*sn(i+u*pi*3))+.8f*sn(a+u*pi*3+v);
                float z=5+(34-12*sq(k))*v-4*sq(w)*v-5*sq(v)*sq(v)*k+1.77f*sn(a+u*8)*v;
                V c=colour*(.38f+.67f*sqrt(v));
                c+=V(63,65,40)*(sq(sq(v))+.28f*sq(w));
                return Point(V(cs(angle)*dist,sn(angle)*dist,z),c,u*45,v*37);
            });
        }
    }
    void petals(){
        // The loose outside whorl continues to fall after the stem stops.
        for(int j=0;j<4;j++){
            float h=t-86-1.62f*j;
            if(h<0||h>42)continue;
            V p(124-4*j,-38-j*3,114);
            p.x+=h*(.44f+2.22f*sn(j*1.81f))+7*sn(h*.24f+j);
            p.y-=h*(2.53f-.36f*j)+h*h*.14f;
            p.z+=h*(1.5f+.91f*j);
            Frame f=pose(p,h*.18f+j*.81f,.39f+h*.16f+j,h*.31f+j);
            s.grid(10,8,BLOOM,[&](float u,float v){
                float x=(u-.5f)*2;
                float a=(14-2*j)*sn(v*pi*.79f);
                return Point(f(x*a,25*v-11,4*sq(x)+3*sn(v*pi)),mix(rgb(0xa20b14),rgb(0xf4444a),v),u*23,v*24);
            });
        }
    }
    V shade(const Surface& p,int x,int y){
        V n=p.n,c=p.c,v=p.view;
        auto m=p.mat;
        if(m==LAMP)return c;
        if(m==GLINT)return c*1.13f;
        bool far=m==ARCH||m==WALL;
        bool skin=m==FACE||m==LIPS;
        bool fabric=m==SILK||m==HAIR;
        bool pearl=m==GEM||m==METAL;
        float v1=0,v2=0;
        if(!s.control&&m!=EYE&&m!=LASH){
            // Fine tilted ribbons on the local surface. Strokes pool in the half tones.
            float u=p.u,v=p.v;
            float a=hashnoise(.034f*u,.046f*v,271),b=hashnoise(.058f*u,.105f*v,93);
            u+=a*4;v+=b*3;
            float ang=.51f*(a-.18f);
            v1=hashnoise(.079f*u+ang*v,.40f*v-.17f*u,48)-.5f;
            v2=hashnoise(.44f*u+.13f*v,.25f*v-.08f*u,81)-.5f;
            c=c*V(1.f+v1*.192f+v2*.084f,1.f+v1*.176f+v2*.08f,1.f+v1*.145f+.12f*(a-.5f));
            n=unit(n+V(v2,.42f*v2+v1,0)*(skin?.094f:.18f));
        }
        V l=unit(light-p.p);
        float co=dot(l,n),facing=pos(dot(v,n)),fres=sq(1-facing);
        float oc=co>-.29f&&!far?softShadow(s,p.p,1.6f,.25f,2.03f):1;
        float hemi=pos(n.y*.54f+.46f);
        float diffuse=powf(pos(.77f*co+.23f),.82f);
        float ambient=.13f+.21f*hemi;
        float left=pos(dot(n,unit(V(-.87f,.38f,-.14f))));
        float hair=pos(dot(n,unit(V(-.66f,.63f,-.61f))));
        float ao=far?1:edges(s,x,y,-s.cam.f.inverse(p.p).z,6.4f);
        V shade=V(.49f,.47f,.60f)*ambient+V(.21f,.17f,.14f)*left;
        if(!s.control){
            // Let the ground come through underneath the flesh, with a warm terminator.
            shade+=V(.13f,.019f,.023f)*(skin?1.f:.31f)*(.57f-co*.36f);
        }
        V sun=V(1.15f,.97f,.81f)*(diffuse*oc);
        V out=c*(shade+sun)+V(3,3,5);
        if(skin)out+=V(24,6,3)*sn(pi*diffuse)*oc;
        if(m==EYE)out=mix(out,c,.24f);
        float spec=sharp(dot(n,unit(l+v)),pearl?48:skin?31:25);
        out+=V(248,205,140)*spec*oc*(pearl?1.64f:fabric?.18f:m==LIPS?.21f:skin?.11f:.19f);
        if(m==LEAF||m==BLOOM)out+=p.c*V(.52f,.27f,.23f)*pos(-co+.2f);
        if(m==BLOOM)out+=V(57,14,17)*(.6f+fres);
        if(pearl)out+=V(93,69,40)*fres;
        out+=V(237,132,65)*powf(hair,3)*(fabric?.85f:.49f);
        out+=V(144,132,137)*left*fres*(skin?.47f:.78f);
        out*=ao;
        if(far){
            out=out*V(.43f,.41f,.44f)+V(4,4,4);
            if(m==WALL)out*=.49f;
        }
        return out;
    }
    void print(){
        float zoom=S(12,87,t),reveal=S(92,139,t);
        s.cam=View(s.W,s.H,{-96+116*S(0,140,t),-37+48*zoom,902-61*zoom+14*reveal},
            {-27+46*S(44,73,t)-25*reveal,-16+23*zoom+fall*.36f,0},1.414f);
        s.shadows(1032,light,{-18,0,0},1.29f);
        field();diva();rose();petals();
        s.develop([&](auto a,int x,int y){return shade(a,x,y);});
        auto focus=s.blur(s.color,int(.0055f*s.w),2);
        auto halo=s.blur(focus,int(.013f*s.w),2);
        for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
            int i=y*s.w+x;float d=1/max(1e-7f,s.z[i]);
            float screenX=x/float(s.w)-.5f,screenY=y/float(s.h)-.5f;
            V c=s.color[i];
            float deep=S(1010,1270,d)+S(630,275,d);
            c=mix(c,focus[i],sat(.97f*deep+(!s.control?.123f:.0f)));
            c+=halo[i]*V(.104f,.063f,.057f);
            if(!s.control){
                // Dark ground and a thin warm scumble, left visible in the turning planes.
                float value=luma(c)/255.f;
                V paint=c-V(28,25,23)*S(.22f,.0f,value);
                V tint=mix(V(5,7,13),V(31,8,0),S(.07f,.46f,value));
                c=mix(c,paint,.43f)+tint*sq(pos(1.f-value));
                c+=V(14,8,4)*S(.63f,.94f,value);
                float x0=x*1024.f/s.w,y0=y*1024.f/s.w;
                float ink=sn(3.06f*x0+.23f*sn(y0*.26f))+sn(2.97f*y0+.51f*sn(x0*.08f));
                c=c*(1+.013f*ink)+V(7,4,1)+white*(2.71f*randpm(x,y));
                c+=V(16,6,1)*g(screenX,.31f,.36f)*g(screenY,-.41f,.37f);
            }
            c*=1-1.18f*sq(screenX)-.91f*sq(screenY);
            s.color[i]=curve(c);
        }
    }
};
inline void run(Stage& s){Scene(s).print();}
}
