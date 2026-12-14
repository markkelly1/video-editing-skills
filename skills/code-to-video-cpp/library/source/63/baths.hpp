#pragma once
#include "cast.hpp"
namespace baths {
using namespace cast;
constexpr V salt=rgb(0xfff3d8),blue=rgb(0x258987),plaster=rgb(0xdec89a),red=rgb(0xcf4329),teak=rgb(0x925030),bluegray=rgb(0x426978),dark=rgb(0x253741);
struct Caustics {
    static constexpr int w=612,h=420;
    vector<float> energy;
    float t;
    Caustics(float t,bool flat):energy(w*h),t(t){
        // Trace sun reflected by four travelling gravity waves to a tangent
        // plane at the subject. Advect this irradiance back to each surface.
        const V in(.375f,-1,-1.14f);
        for(int j=0;j<390;++j)for(int i=0;i<564;++i){
            V a(-1600+i*3.7f,-1530,972+j*4.1f),n=Y;
            auto wave=[&](float dx,float dz,float rate,float strength){
                float q=dx*a.x+dz*a.z+rate*t;
                if(!flat)n-=V(dx,0,dz)*(cs(q)*strength);
                a.y+=sn(q)*strength;
            };
            wave(.024f,.009f,-.18f,1.1f);
            wave(.011f,-.027f,.131f,.53f);
            wave(-.011f,.008f,.086f,1.19f);
            wave(.008f,.019f,-.139f,.65f);
            V ray=in-n*(2*dot(in,n)/dot(n,n));
            V at=a+ray*(-a.z/ray.z);
            V rail=a+ray*((520-a.z)/ray.z);
            if(abs(rail.y+318)<21||abs(rail.x+587)<26)continue;
            float u=at.x*.46f+w*.5f,v=at.y*.46f+h*.5f;
            if(u<1||v<1||u>w-2||v>h-2)continue;
            int index=int(u)+int(v)*w;float x=frac(u),y=frac(v);
            energy[index]+=(1-x)*(1-y);energy[index+1]+=x*(1-y);
            energy[index+w]+=(1-x)*y;energy[index+w+1]+=x*y;
        }
        vector<float> temp(energy);
        for(int pass=0;pass<3;++pass){
            int r=pass?2:3;
            for(int j=0;j<h;j++){
                float sum=0;
                for(int i=-r;i<w;i++){
                    sum+=energy[j*w+min(w-1,i+r)];
                    if(i>r)sum-=energy[j*w+i-r-1];
                    if(i>=0)temp[j*w+i]=sum/(2*r+1);
                }
            }
            for(int i=0;i<w;i++){
                float sum=0;
                for(int j=-r;j<h;j++){
                    sum+=temp[min(h-1,j+r)*w+i];
                    if(j>r)sum-=temp[(j-r-1)*w+i];
                    if(j>=0)energy[j*w+i]=sum/(2*r+1);
                }
            }
        }
    }
    float sample(V p){
        float u=(p.x+.3289f*p.z)*.46f+w*.5f,v=(p.y+.877f*p.z)*.46f+h*.5f;
        if(u<1||v<1||u>w-2||v>h-2)return 0;
        int i=int(u)+int(v)*w;float x=frac(u),y=frac(v);
        float b=mix(mix(energy[i],energy[i+1],x),mix(energy[i+w],energy[i+w+1],x),y);
        return min(2.9f,b*1.65f)*S(5,36,min(min(u,w-u),min(v,h-v)));
    }
};
struct Baths{
    Stage& s;float t,see,flinch,pull,laugh,duck,hit,wet,tremble,lift;
    V skin=rgb(0xcb8961),hair=rgb(0x301e18);
    Frame top,head;
    Baths(Stage& s):s(s),t(s.t),see(S(21,39,t)),flinch(window(61,71,78,94,t)),pull(S(41,71,t)),laugh(S(75,93,t)),duck(window(92,105,114,138,t)),hit(window(62,69,77,96,t)),wet(S(63,80,t)),tremble(laugh*sn(t*.54f)),lift(pull*47-43*wet+4*tremble+27*duck){}
    V rope(float x){
        float u=(x+705)/1350;
        float tension=21*S(95,303,x)*(1-.66f*pull)+4.6f*sn(.14f*t+.017f*x);
        return V(x,-164-tension+sq(u-.5f)*189-26*u+lift*sn(pi*u)+7*sn(.0063f*x+.14f*t)+8*hit*sn(.019f*x-.46f*t),156+15*sn(.009f*x+.043f*t)+hit*22*sn(.008f*x+.31f*t));
    }
    V cloth(float u,float v){
        float x=-444+332*u+206*pull;
        V p=rope(x);
        float wind=sn(10*u+3*v+t*.13f)+.38f*sn(19*u+8*v+t*.19f);
        float z=24*sn(18*u+v*3)+11*sn(39*u+v*1.43f)+6*sn(81*u+.5f*v);
        float fall=wet*S(.83f,.24f,u);
        p.x+=(-63*wind*(1-.79f*wet)+14*sn(12*u)*wet-(49*window(37,59,67,80,t)))*sq(v);
        p.z+=11+z*S(0,.53f,v)+v*(68*wind*(1-fall)+26*fall)+v*hit*84*cs(pi*u);
        p.x-=v*(33+17*hit+17*wet)*pow4(u);p.z+=v*(56+91*hit+36*wet)*sq(u);
        p.y-=v*(329+12*sn(11*u+t*.069f)+fall*69)-(24+5*sn(24*u))*sn(v*pi)*(1-fall);
        return p;
    }
    void line(){
        s.tube(110,9,CLOTH,teak,[&](float u){return rope((u-.5f)*1620);},3.7f);
        s.grid(110,52,LINEN,[&](float u,float v){
            float stripe=window(.051f,.057f,.114f,.121f,u)+window(.134f,.139f,.157f,.161f,u)+window(.836f,.844f,.881f,.891f,u)+window(.895f,.899f,.919f,.931f,u);
            V c=mix(salt,red,sat(stripe));
            c=mix(c,c*V(.55f,.68f,.69f),S(.33f,.44f,wet-u*.16f+.053f*fBm(u*11,v*10)+v*.32f));
            return Point(cloth(u,v),c,334*u,363*v);
        });
        for(float u:{0.f,1.f})s.tube(42,6,CLOTH,salt,[&](float v){return cloth(u,v);},1.9f);
        for(int i=0;i<86;i++)s.tube(5,4,LINEN,salt,[&](float v){return cloth(i/86.f,1)+V(sn(4*v+t*.23f+i)*2,-v*(13+noise(i,41)*12),v*2);},.94f);
        for(float u:{.083f,.91f}){
            V p=cloth(u,0);
            Local l(s,pose(p,.12f,.07f,.19f*sn(13*u)+.15f*hit));
            for(float d:{-1.f,1.f}){
                rail(s,{0,-27,9*d},{0,34,14*d},6.5f,5,plaster,WOOD);
                s.egg({0,-7,9*d},{7,10,5},teak,WOOD,11,6);
            }
            for(int j=0;j<4;j++)ring(s,{j*3.f-5,11,0},Y*9,Z*11,1.48f,dark,STEEL,12,5);
        }
        float offset=-798+124*pull;
        s.grid(74,31,CLOTH,blue,312,357,[&](float u,float v){
            V p=rope(offset+312*u);
            p+=V(44*sn(7*u+t*.18f)*v,-356*v+16*v*sn(8*u),16*sn(21*u+v*2)+31*v*sn(t*.14f+4*u));
            return p;
        });
    }
    void veranda(){
        // Narrow sightline through one cabin, with an open run of baths behind.
        s.def=rgb(0xe3f6ee);
        box(s,{688,14,-691},{781,849,47},plaster,PLASTER,3);
        for(int k=0;k<2;k++){
            float x=266+612*k;
            box(s,{x,-21,-605},{286,728,43},dark,PAINT);
            for(int j=0;j<19;j++){
                V a(x,-631+67*j,-540);
                Local l(s,pose(a,0,-.23f));
                box(s,{},{245,29,19},mix(blue,bluegray,.39f+.18f*randpm(j,k)),PAINT);
                box(s,{0,27,16},{246,3,5},blue*.64f,PAINT);
            }
            for(float d:{-1.f,1.f}){
                box(s,{x+251*d,14,-495},{24,740,55},blue,PAINT);
                box(s,{x+265*d,14,-437},{5.5f,750,4},salt,PAINT);
            }
        }
        for(int i=0;i<9;i++){
            float x=-111-441*i;
            box(s,{x,41,-503-460.f*i},{42,958,51},i%2?blue:salt,PAINT);
            box(s,{x,336,-433-460.f*i},{61,52,74},blue,PAINT);
            rail(s,{x,265,-492-460.f*i},{x-224,479,-498-460.f*i},18,27,salt,PAINT);
        }
        panel(s,{-1420,-300,-3840},X*2800,Y*620,rgb(0xb6cfb0),WALL);
        for(int i=0;i<30;i++){
            V p(-2940+126*i,204+98*randpm(i,31),-3280+64*randpm(i,8));
            s.egg(p,{183,192,119},mix(rgb(0x506d53),rgb(0xb9c462),noise(i)),MATTE,11,9);
        }
        for(int j=0;j<22;j++){
            float x=-2058+j*113;
            V p(x,238-148*sn(pi*j/22),-1240);
            s.grid(8,7,CLOTH,j%3==0?red:j%3==1?salt:blue,112,152,[&](float u,float v){
                return p+V(101*u*(1-v)+68*v+21*v*sn(t*.17f+j),-145*v-21*u*cs(j*pi/22),13*sn(5*u+t*.13f)+42*v*sn(j+t*.15f));
            });
        }
        s.stick({-2300,-193,-787},{-84,-193,-507},14,salt,PAINT);
        s.stick({-2300,-413,-787},{-84,-413,-507},9,blue,PAINT);
        for(int j=0;j<6;j++)s.stick({-113-287.f*j,-509,-510-36.f*j},{-113-287.f*j,-193,-510-36.f*j},12,blue,PAINT);
        panel(s,{-1440,-452,-1530},X*1412,Z*1289,rgb(0x50b9b8),TILE,17,17);
        // An out-of-focus basket and enamel basin bracket the lower frame.
        for(int i=0;i<14;i++)ring(s,{497,-353+i*9.f,386},X*(208+i*3),Z*(113+i*2),5.6f,teak,WOOD,42,5);
        for(int j=0;j<54;j++){
            float a=tau*j/54;
            s.tube(13,6,WOOD,plaster,[&](float v){
                float r=205+47*v+5*sn(v*12*pi+j*pi);
                return V(497+r*sn(a),-365+138*v,386+r*.57f*cs(a));
            },4.3f);
        }
        ring(s,{497,-223,386},X*252,Z*143,12,plaster,WOOD);
        ring(s,{-415,-277,516},X*204,Z*118,16,blue,PAINT);
        box(s,{-481,81,353},{126,629,49},blue,PAINT);
        box(s,{-366,81,390},{17,629,19},salt,PAINT);
    }
    // Millimetres in the moving skull frame. The cheeks, lids, upper lip and
    // moving chin share one skin. No mask or inset disc has to slide over it.
    struct Expression{
        float smile=0,jaw=0,brow=0,openness=1,blink=0,squint=0;
        V watch{};
    } e;
    float speaking(float x){return -47.4f+.36f*sn(x*.137f)+e.smile*(.0111f*x*x-1.02f)-.93f*S(11,24,abs(x));}
    float span(){return 23.3f+5*e.smile;}
    V lips(float x){
        float q=abs(x)/span(),m=speaking(x);
        float f=powf(pos(1-q*q),.74f);
        float up=m+f*(2.34f*e.smile+e.jaw*2.07f+.35f*g(x,0,4.7f));
        float low=m-f*(e.jaw*12.1f+.24f+e.smile*.94f);
        return V(up,low,f);
    }
    V opening(float x){
        float d=copysignf(1.f,x);
        float q=(abs(x)-31.4f)/14.6f;
        float h=powf(pos(1-sq(q)),.67f);
        float v=(1-e.blink)*e.openness*(1-.23f*e.squint);
        float y=4.5f+1.07f*q+d*.37f-1.3f*(1-v)*h;
        float upper=v*h*(5.1f-.51f*q+.69f*e.brow);
        float lower=v*h*(4.53f+.61f*q-1.36f*e.smile);
        return V(y+upper,y-lower,h);
    }
    float hairline(float x){
        float u=sat((abs(x)-12)/42);
        return 21.2f+5.57f*sn(pi*(u+.009f))+1.42f*sn(u*4.7f)-2.9f*sq(u)+e.brow*(4.07f+1.64f*cs(pi*u))+.59f*sn(x*.131f)-1.67f*e.squint;
    }
    struct Station{float y,x,z,back;};
    V profile(float y){
        static constexpr Station rows[]={
            {-95,.44f,41,40},{-93,16,55,21},{-87,30,61,3},{-79,41,64,-21},
            {-68,51,62,-32},{-56,55,64,-50},{-42,60,65,-65},{-29,65,64,-76},
            {-15,70,64,-86},{0,72,62,-91},{13,73,65,-93},{26,74,67,-94},
            {43,73,66,-92},{61,70,62,-86},{78,63,53,-78},{93,51,41,-68},
            {104,36,27,-51},{111,21,13,-34},{114,.4f,-8,-9}
        };
        constexpr int n=sizeof(rows)/sizeof(Station);
        int i=0;while(i<n-2&&rows[i+1].y<y)i++;
        auto pos=[](int k){auto a=rows[clamp(k,0,n-1)];return V(a.x,a.z,a.back);};
        return spline(pos(i-1),pos(i),pos(i+1),pos(i+2),lin(rows[i].y,rows[i+1].y,y));
    }
    float sphere(float x,float y){
        float q=abs(x)-31.4f;
        return 65.36f-.374f*q-.0221f*q*q-.036f*sq(y-4);
    }
    float surface(float x,float y){
        float u=abs(x),r=u-31;
        float d=copysignf(1.f,x);
        float z=0;
        // Broad facial planes. The smile lifts the malar volume and deepens
        // the fold between the moving cheek and the fixed upper maxilla.
        z+=3.7f*g(r,0,22)*g(y,22+.08f*r,9);
        z+=2.7f*g(r,5,20)*g(y,-9,15)+3.6f*g(u,47,19)*g(y,-14,19);
        z+=e.smile*4.4f*g(r,7,17)*g(y,-17+5*e.smile,16);
        z+=1.1f*d*g(u,38,21)*g(y,-35,21);
        z-=1.6f*g(u,58,11)*g(y,10,14)+1.47f*g(u,52,11)*g(y,-42,13);
        z+=.67f*g(u,44,17)*g(y,-47,20);
        float crease=16.7f-.42f*(y+27)+4.1f*e.smile;
        z-=(.73f+1.07f*e.smile)*g(u,crease,3.4f)*g(y,-39,14);
        z-=.74f*e.smile*g(u,36,4.2f)*g(y,-43,5.1f);
        // Arched bridge, alae, left and right nostril recesses, philtrum.
        float a=abs(x+.52f*sn(.107f*y)+.47f);
        float bridge=(12.82f*g(y,-2,23)+10.1f*g(y,-19,14))*S(-37,-26,y);
        z+=bridge*g(a,0,7.8f+2.9f*g(y,14,13));
        z+=12.1f*g(y,-24.2f,7.6f)*g(a,0,10);
        z+=9.6f*g(y,-27,5.73f)*g(a,11.4f,5.36f);
        z+=3.4f*g(y,-31.7f,4.63f)*g(a,0,3.1f);
        z-=2.6f*g(a,8.9f,4.1f)*g(y,-31+.17f*(a-7),1.88f);
        z-=1.38f*g(a,16.8f,2.1f)*g(y,-27,6.7f);
        z+=.92f*g(a,3.1f,2.17f)*g(y,-37.8f,6)-.59f*g(a,0,2.1f)*g(y,-38,4.2f);
        z-=.49f*g(x,4,1.46f)*g(y,21,6.9f);
        z-=.36f*e.brow*g(x,0,35)*(g(y,34+1.74f*cs(x*.11f),1.3f)+g(y,39+2*cs(x*.09f),1.2f));
        // Lips roll away from a continuous oral fissure as the jaw descends.
        z+=2.1f*g(u,0,24)*g(y,-49,17);
        if(y<-27&&y>-80&&u<34){
            auto m=lips(x);float v=m.z;
            float y1=y-m.x,y2=m.y-y;
            z+=v*(2.76f*g(y1,1.7f,3.3f)+2.84f*g(y2,2.8f,3.95f));
            z-=v*3.01f*S(.8f,-1.f,y1)*S(.8f,-1.f,y2);
            z-=1.67f*g(u,span()-.34f,2.94f)*g(y,speaking(x),3.3f);
            z-=1.17f*g(u,0,14)*g(y,m.y-9.85f,3.9f);
        }
        z+=1.41f*g(x,-1,21)*g(y,-74,9.1f);
        z-=e.jaw*5.7f*S(-40,-79,y);
        return z;
    }
    float shape(float x,float y,V b,float ct){
        float u=abs(x),v=u-31.4f;

        float base=mix(b.z,b.y,.5f+.5f*ct);
        if(ct<=0)return base;
        float z=base+surface(x,y)*S(0,.67f,ct);
        if(abs(v)<26&&y>-21&&y<32){
            auto m=opening(x);
            float yy=y-m.x,below=m.y-y;
            float distance=max(yy,below);
            float q=distance>0?distance:0;
            float dome=sphere(x,y);

            z-=6.2f*g(v,0,17)*g(y,5,12);
            float lid=g(yy,2.25f,2.83f)*1.89f+g(below,1.76f,2.31f)*1.23f;
            z=mix(z,dome+lid,S(19,13.6f,abs(v))*S(11.3f,.31f,q));
            z-=1.39f*g(yy,6.82f-.082f*v,1.48f)*S(19,10,abs(v));
            z+=.92f*g(yy,9,3.94f)*S(20,13,abs(v));
            z-=.77f*g(below,6.97f-.13f*v,2.91f)*S(19,9,abs(v));
            z-=.49f*e.smile*g(u,47,9)*g(y,1-.39f*(u-45),1.2f);
        }
        return z;
    }
    V faceAt(float x,float y,float lift=0){
        V shapeAt=profile(y+e.jaw*10*S(-52,-85,y));
        float ct=sqrt(pos(1-sq(x/max(1.f,shapeAt.x))));
        return V(x,y,shape(x,y,shapeAt,ct)+lift);
    }
    V pigment(float x,float y){
        float u=abs(x),r=u-31;
        float warmth=.31f*g(r,13,20)*g(y,-18,16)+.24f*g(x,0,12)*g(y,-25,11);
        V c=mix(skin,rgb(0xba5e44),warmth);
        c=mix(c,skin*V(.68f,.54f,.52f),.51f*g(r,1,17)*g(y,8,12));
        c*=1+.034f*field(x*.092f,y*.083f)+.027f*field(x*.27f,y*.23f);
        c*=1-.09f*g(u,14,5)*g(y,-30,6);
        c*=1-.112f*g(u,26+3*e.smile,4.9f)*g(y,-45,8);
        return c;
    }
    V feature(Surface b,Lighting& l,int ix,int iy,V pool,float direct){
        float x=b.u,y=b.v,u=abs(x),d=copysignf(1.f,x);
        b.mat=FACE;
        V c=b.c;

        // Trace the iris on a convex cornea. The far eye shares a real
        // fixation point, but converges independently for the nearby line.
        if(y>-16&&y<29&&u>11&&u<58){
            V gap=opening(x);
            float h=gap.z,up=y-gap.x,down=gap.y-y;
            if(h>0&&up<0&&down<0&&e.blink<.976f){
                V target=unit(head.inverse(e.watch)-V(31*d,4,51));
                float dx=x-(31.2f*d+11.94f*clamp(target.x,-.32f,.32f)),dy=y-(4.24f+9.41f*clamp(target.y,-.153f,.164f)-.24f*e.smile);
                float radius=sqrt(sq(dx/(6.29f-.59f*abs(target.x)))+sq(dy/6.28f));
                float angle=atan2f(dy,dx);
                float bnd=1-S(.72f,.98f,radius);
                float fibre=.53f*field(39*cs(angle)+radius,19*sn(angle))+.23f*sn(angle*43+radius*2);
                V iris=mix(rgb(0x4b3827),rgb(0x644734),S(.48f,.83f,radius))*(.79f+.34f*fibre-.037f*dy);
                iris=mix(rgb(0x19121a),iris,bnd*S(.374f,.49f,radius));
                float shade=(.49f+.51f*S(.17f,3.88f,-up))*(.61f+.39f*sq(h));
                V sclera=mix(rgb(0x9b604d),rgb(0xdfcfb9),S(.11f,.69f,h));
                V reflected=mix(iris,sclera,S(.97f,1.036f,radius))*shade;
                V n=unit(head.dir(V(.052f*(x-31*d)+d*.22f,.067f*(y-4),1)));
                V shine=reflect(b.view,n);
                float hot=S(.146f,.019f,len(shine-unit(V(-.61f,.54f,.88f))))+.42f*g(dx,-1.97f,.81f)*g(dy,1.21f,.878f);
                float sun=pow32(sat(dot(shine,unit(V(-.51f,.61f,.71f)))));
                return reflected*sqrt3(V(.61f,.66f,.69f)+pool*.54f)+V(211,224,234)*(hot*.833f+.27f*sun+.079f*pos(shine.y))+V(49,37,23)*g(down,-.35f,.41f);
            }
            float lash=g(up,.054f,.69f)*h;
            c=mix(c,rgb(0x412321),(.54f*lash+.21f*g(down,.54f,1.04f)*h));
            c*=1-.23f*h*g(up,6.97f-.072f*(u-31),1.23f);
            c*=1-.14f*h*g(down,5.1f,1.48f);
        }
        if(y< -28&&y> -36&&u<16){
            float a=abs(x+.52f*sn(.107f*y)+.47f);
            float v=y+31-.17f*(a-7)-.31f*sn(a*.37f);
            c=mix(c,rgb(0x4b251d),S(1.36f,.49f,sq((a-8.5f)/4.24f)+sq(v/1.44f)));
        }
        if(u<span()+1&&y<-29&&y>-77){
            V m=lips(x);
            float up=y-m.x,lo=m.y-y;
            float edge=max(up,lo);
            if(edge<0&&m.z>.01f){
                float q=sat(-up/(m.x-m.y));
                float row=.22f+5.21f*e.smile+1.16f*e.jaw;

                float toothHeight=row*S(1.08f,.37f,u/span())+.127f*sn(3*x)-.61f*g(u,12.94f,2.97f)+.34f*g(x,-3.82f,4.31f);
                float dent=abs(frac((x+.4f)/8.8f)-.5f);
                float teeth=S(.16f,.79f,-up)*S(-.8f,.1f,up+toothHeight-.55f*S(.4f,.51f,dent));
                V mouth=mix(rgb(0x421a1b),rgb(0x813e39),g(q,.89f,.17f)*.64f);
                float shade=.79f+.078f*g(up,-3,2)-.156f*S(.423f,.5f,dent)-.35f*sq(u/span());
                V pearl=rgb(0xd8c3ae)*shade;
                return mix(mouth,pearl,teeth)*sqrt3(V(.71f,.66f,.66f)+pool*.44f);
            }
            float upper=(4.2f+1.31f*g(u,5,3.76f)-1.17f*g(x,0,2.31f))*m.z;
            float lower=5.83f*m.z;
            float amount=S(upper+1.13f,upper-.64f,up)*S(lower+1.36f,lower-.86f,lo)*S(.08f,.33f,m.z);
            V lip=mix(rgb(0x974737),rgb(0xc0644f),S(.08f,2.39f,lo));
            float fold=.89f+.057f*field(x*1.4f,y*.25f)+.081f*g(lo,3.2f,.98f);
            c=mix(c,lip*fold,amount*.84f);
            c*=1-.33f*g(edge,.01f,.72f);
            if(amount>.56f)b.mat=LIPS;
        }
        if(u>11&&u<59&&y>11&&y<36){
            float v=(u-12)/43;
            float density=sin(pi*sat(v));
            c=mix(c,hair,.49f*sqrt(pos(density))*g(y,hairline(x)+.54f,2.51f-.87f*v));
        }
        float sunspot=S(.82f,1.32f,field(x*.49f,y*.56f)+.54f*field(x*.8f,y*.96f));
        float cheek=g(y,-14,12)*g(u,36,26);
        c*=1-sunspot*cheek*.33f;
        b.c=c;
        return dermis(b,l,ix,iy,pool,direct);
    }
    V dermis(Surface a,Lighting& l,int x,int y,V glow,float direct){
        V v=unit(s.light.f.p-a.p);
        float light=sat(dot(a.n,v));
        float sh=pcf(s.light,s.shadow,a.p,1.09f,1.4f);
        float occ=occlusion(s,x,y,a.p,a.n,.79f);
        float side=pos(dot(a.n,l.edge));
        float edge=pow4(1-sat(dot(a.view,a.n)));
        V diffuse=mix(V(.161f,.131f,.134f),V(.34f,.41f,.52f),.5f+.5f*a.n.y);
        float lit=sat((dot(a.n,v)+.34f)/1.34f);
        diffuse+=V(1.39f,1.08f,.91f)*(direct*lit*(.16f+.84f*sh));
        diffuse+=V(.31f,.13f,.07f)*(.5f+.5f*edge)*sq(side);
        diffuse+=V(.14f,.028f,.01f)*(1-light)*(.6f+.4f*sh);
        diffuse+=glow*V(.79f,.58f,.56f);
        float m=dot(a.n,unit(v+a.view));
        float hot=pow32(sat(m))*(.51f+pow8(sat(m)))*sh;
        V c=a.c*sqrt3(diffuse)*(.47f+.53f*occ);
        float pores=field(a.u*.92f,a.v*1.13f)+.39f*field(a.u*.44f,a.v*.39f);
        c*=1+.025f*pores;
        c+=V(244,205,162)*((.057f+.13f*edge)*hot+.12f*sq(side)*edge)*occ;
        c+=V(18,24,29)*(pow8(pos(a.n.y))*.54f*occ);
        return c;
    }
    void face(){
        Local form(s,head);
        s.grid(290,217,SPECIAL4,[&](float u,float v){
            float a=(u-.5f)*tau;a-=.637f*sn(a);
            float y=mix(-95.f,114.f,v)-e.jaw*10*S(-52,-85,mix(-95.f,114.f,v));
            V b=profile(mix(-95.f,114.f,v));float x=sn(a)*b.x,ct=cs(a);
            float z=shape(x,y,b,ct);
            return Point(V(x,y+5.4f*S(-63,-94,y),z),ct>0?pigment(x,y):skin*.84f,x,ct>0?y:117);
        },true);
        for(float d:{-1.f,1.f}){
            for(int j:{-1,1}){
                auto line=[&](float q){
                    float x=d*(16.8f+29.2f*q);
                    auto o=opening(x);float y=j>0?o.x:o.y;
                    return faceAt(x,y,.34f);
                };
                s.tube(61,6,j>0?LASH:FACE,j>0?rgb(0x391e17):rgb(0xac614c),line,[&](float q){return (.14f+.56f*sn(pi*q))*(j>0?1:.54f);});
                for(int k=0;k<(j>0?36:13);k++){
                    float v=.089f+.883f*(k+noise(k,2)*.46f)/(j>0?36:13);
                    V p=line(v);
                    s.tube(5,4,LASH,j>0?hair:rgb(0x82503b),[&](float u){
                        return p+V(d*(v-.18f)*2.37f*u,j*(.6f+1.8f*(1-e.blink))*u*u-.76f*sn(pi*u)-1.81f*u*e.blink,(2.83f+noise(k,14))*u);
                    },[&](float u){return .188f*(1-u*.96f);});
                }
            }
            // Low, broken brows. Individual root positions follow the forehead.
            for(int i=0;i<206;i++){
                float u=noise(i,21)*.92f,r=randpm(i,714),v=(1.48f+.96f*noise(i,31));
                float h=powf(pos(sn(pi*(u+.026f))),.35f);
                s.tube(6,4,HAIR,hair*(.77f+.89f*noise(i,9)),[&](float q){
                    float x=d*(12.4f+41*u+q*(2.81f+2.83f*u));
                    return faceAt(x,hairline(x)+h*r*v*(1.36f-u)+q*(2.3f-3*u),.47f+.37f*sn(pi*q));
                },[&](float q){return (.146f+.086f*noise(i,17))*(1-.84f*q);});
            }
        }
    }
    void updo(){
        Local l(s,head);
        auto hairAt=[&](float a,float v,float extra){
            float bang=1.91f-.835f*cs(a)-.137f*cs(2*a)-.039f*sn(a*7.3f);
            bang+=.338f*g(abs(a),1.06f,.18f)+.168f*g(abs(a),1.31f,.072f);
            float b=bang*v;
            float r=sin(b);
            return V((80.3f+extra)*sn(a)*r,14+(109+extra)*cs(b),(95+extra)*cs(a)*r-11.3f);
        };
        s.grid(143,46,HAIR,hair,556,230,[&](float u,float v){
            return hairAt(tau*(u-.5f),.003f+.997f*v,0);
        },true);
        for(int i=0;i<226;i++){
            float a=(i+.82f*noise(i,17))/226*tau-pi;
            V colour=hair*(.57f+.91f*noise(i,38));
            s.tube(19,5,HAIR,colour,[&](float v){
                float b=a+.083f*sn(v*7+a)-.65f*v;
                return hairAt(b,1.004f-v*.87f,1.41f+1.3f*sn(v*13+a*5)+1.83f*noise(i,7));
            },[&](float v){return (.31f+1.57f*noise(i,53))*(.21f+sn(pi*v));});
        }
        // Gather the visible loose hair loosely against the nape, then loop
        // flyaways just proud of the skin. The sun catches only their edges.
        s.egg({5,32,-101},{57,51,55},hair,HAIR,39,27);
        for(int i=0;i<38;i++){
            float h=tau*i/38;
            s.tube(24,5,HAIR,hair*(.71f+.93f*noise(i)),[&](float v){
                float a=tau*v;
                return V(7+51*sn(h)*sn(a)+19*cs(a),32+49*cs(h)*sn(a),-109+49*cs(a)+11*sn(4*a+h));
            },4.3f);
        }
        for(float d:{-1.f,1.f}){
            V centre(d*70,-8,0);
            V ridge=unit(V(.19f*d,.093f,-1)),normal=unit(cross(ridge,Y))*d;
            s.grid(39,22,FACE,[&](float u,float v){
                float a=u*tau;
                float x=sn(a)*v,y=cs(a)*v;
                float relief=7.3f*g(v,.826f,.14f)+4*g(v,.45f,.163f)-8*S(.89f,1,v);
                V p=centre+ridge*((13.7f+1.94f*y)*x+y*6)+Y*(26*y)+normal*(5+relief);
                return Point(p,mix(rgb(0xaf553a),skin,S(.41f,.77f,v)),u*121,v*29);
            },true);
            s.egg(centre+V(d*1,-12,4),{7,13,8.1f},skin,FACE,17,13);
            V pin=centre+V(d*5,-17,8);
            s.egg(pin,{3.1f,3.1f,3.3f},rgb(0xe4ad59),METAL,10,6);
            ring(s,pin+V(d*3,-8,0),V(4*d,0,4.9f),Y*9,1.46f,rgb(0xe6bc72),METAL,26,6);
            for(int j=0;j<24;j++){
                V a=hairAt(d*(1.014f+noise(j,91)*.25f),.883f,1);
                V b=V(d*(68+6*noise(j,81)),12,21+8*randpm(j,3));
                V c=V(d*(62+8*noise(j,71)),-11-14*noise(j,7),31+9*noise(j,55));
                s.tube(13,4,HAIR,hair*(.72f+.85f*noise(j,39)),[&](float v){
                    V p=cubic(a,b,b+V(4*d,-13,16),c,v);
                    p.x+=v*(2.2f*sn(v*8+j*1.43f)+1.8f*sn(t*.13f+v*3.71f));
                    return p;
                },[&](float v){return (.31f+.72f*noise(j,50))*(1-v*.94f);});
            }
        }
        // A rolled headscarf. Its front edge follows the actual hair volume.
        auto band=[&](float u,float v){
            float a=tau*(u-.5f);
            float y=16+v*47+32*cs(a)+11*sn(a*2);
            float h=1-sq((y-14)/114),radius=sqrt(pos(h));
            float r=4.6f+1.4f*sn(14*v+3*a)+1.29f*sn(7*a+v*4)+3*sn(pi*v);
            return V((84+r)*sn(a)*radius,y,(101+r)*cs(a)*radius-12);
        };
        s.grid(113,23,SPECIAL2,rgb(0xc9883f),559,63,band,true);
        for(float v:{.02f,.968f})s.tube(106,5,LINEN,rgb(0x9f592d),[&](float u){return band(u,v);},1.23f);
        V knot=band(.401f,.42f);
        s.egg(knot,{18,16,17},rgb(0xa15527),CLOTH,24,13);
        for(float d:{-1.f,1.f}){
            s.grid(32,12,SPECIAL2,rgb(0xb57338),87,39,[&](float u,float v){
                float w=(v-.5f)*37*sqrt(pos(sn(u*pi)));
                return knot+V(d*(45*u+11*sn(u*2))+w*.43f,22*sn(u*2.1f)+w-9*d*u+4*sn(.18f*t+u)*u,11*sn(pi*v)+14*u-7*sn(5*u+3*v));
            });
        }
        if(wet>0)for(int i=0;i<27;i++){
            float w=S(64+i*.37f,72+i*.37f,t);
            float x=12+noise(i,7)*38,y=21*randpm(i,51)-9-.34f*pos(t-76)*noise(i,41);
            if(y< -28&&x<32)continue;
            V q=faceAt(-x,y,.28f);float r=(.47f+noise(i,97)*.76f)*w;
            s.egg(q,{r,r*(1+.011f*pos(t-77)),r},skin,GLASS,7,5);
        }
    }
    V shoulder(float d){return top(142*d,-61+13*hit,1+4*hit);}
    void body(){
        V cloth=rgb(0x366668);
        V h=head(0,-42,-16),base=top(0,-57,-12);
        V axis=unit(h-base);
        Frame neck=vertical(base,axis,top.z);
        s.grid(65,31,FACE,[&](float u,float v){
            float a=tau*u;
            float front=cs(a),side=sn(a),theta=abs(atan2f(side,front));
            // The paired sternomastoids run from behind each ear down to the
            // inside ends of the collarbones. Keep the hollow between them.
            float cord=g(theta,.13f+1.66f*v,.239f)*g(v,.57f,.34f);
            float throat=g(theta,0,.51f)*g(v,.55f,.22f);
            float clavicle=g(v,.31f+.091f*abs(side),.035f)*pos(front);
            float slope=35.6f+36*pow4(1-v)+10.51f*S(.472f,.974f,v);
            float radius=slope+3.77f*cord+2.53f*throat+2.1f*clavicle;
            V q=neck(side*(radius+16*S(.51f,.12f,v)),v*(len(h-base)+17),front*radius*.85f);
            float jaw=1-.31f*S(.44f,.737f,v)-.068f*pos(front)+.074f*cord;
            return Point(q,skin*jaw,u*230,v*134);
        },true);
        Frame hip=pose({162,-612,-48},-.26f,.04f);
        auto blouse=[&](float a,float v){
            float x=sn(a),front=cs(a);
            float w=cue(v,{{0,62},{.071f,154},{.134f,182},{.22f,180},{.45f,168},{.81f,157},{1,169}});
            float r=cue(v,{{0,61},{.073f,87},{.19f,110},{.35f,128},{.54f,121},{1,116}});
            float fold=(1.9f*sn(17*a+.33f*lift*.15f+6*v)+3.43f*sn(10*a+6*v)+3.4f*sn(23*v+4*cs(a)));
            w+=fold*1.26f;r+=fold;
            float neckDrop=15-39*pow4(pos(front));
            V offset(x*w,neckDrop*sq(1-v)-23*sq(x)*sn(pi*v),front*r-11);
            offset.z+=13*g(abs(x),.45f,.236f)*g(v,.31f,.17f)*pos(front);
            return mix(top(offset),hip(offset),v);
        };
        s.grid(91,54,SPECIAL1,[&](float u,float v){
            return Point(blouse(tau*u,v),cloth,947*u,v*509);
        },true);
        s.grid(59,13,SPECIAL1,[&](float u,float v){
            float a=tau*u;
            V p=blouse(a,0);
            return Point(mix(p,top(29*sn(a),17-31*pos(cs(a)),29*cs(a)-11),v),cloth*.91f,u*369,v*48);
        },true);
        for(float d:{-1.f,1.f}){
            auto collar=[&](float u,float v){
                float a=d*(.013f+.064f*pow4(v)*(1-u)+3.132f*u);
                float flap=.081f+.041f*g(u,.132f,.14f)-.036f*S(.1f,.0f,u)-.039f*S(.33f,.51f,u);
                V p=blouse(a,flap*v);
                float lift=6+1.97f*sn(pi*v)+1.5f*sn(9*u)*v;
                return p+top.dir(V(sn(a)*lift, 5+1.67f*sn(13*u),cs(a)*lift));
            };
            s.grid(69,22,LINEN,bluegray,278,74,collar);
            s.tube(78,5,LINEN,bluegray*1.16f,[&](float v){return collar(v,.968f);},1.69f);
            s.tube(22,5,LINEN,bluegray*1.16f,[&](float v){return collar(.004f,v);},1.39f);
        }
        for(int i=0;i<5;i++){
            V p=blouse(0,.129f+.134f*i);
            s.egg(p+Z*4,{5.86f,5.92f,3},salt,GEM,11,7);
        }
        s.tube(62,5,CLOTH,bluegray,[&](float v){return blouse(.039f,v)+Z*2;},1.78f);
    }
    // Palm across the line, knuckles raised on the camera side. A continuous
    // metacarpal surface flares from the wrist. Each digit bends around the
    // rope with a different proximal length and a real opposing thumb.
    void grasp(Frame f,float tension){
        Local l(s,f);
        auto palm=[&](float a,float v){
            float x=sn(a),z=cs(a);
            float width=cue(v,{{0,22.4f},{.11f,23.1f},{.46f,32},{.73f,35},{.89f,34.59f},{1,31}});
            float depth=cue(v,{{0,17},{.19f,16.1f},{.61f,17.8f},{.91f,15.2f},{1,8}});
            float y=-84+v*(78+6*x-4*sq(x));

            float dx=x*width;
            float relief=.41f*sn(12*x)*sq(v)+.91f*sq(cs((dx-8)*pi/17.5f))*v;
            for(int j=0;j<4;j++){
                float ridge=(25.69f-17.1f*j)*(.42f+.58f*v);
                relief+=g(dx,ridge,3.13f)*(.93f*g(v,.48f,.31f)+1.8f*g(v,.88f,.124f));
            }
            float q=-16+28*S(0,.99f,v)+z*depth-4.81f*sq(x)+relief*pos(z);
            return V(dx,y,q);
        };
        s.grid(45,24,FACE,[&](float u,float v){
            V p=palm(u*tau,v);
            V colour=mix(skin,rgb(0xbb6241),(.193f*g(v,.86f,.25f)+.099f*sn(tau*u*4))*.84f);
            return Point(p,colour,u*181,v*77);
        },true);
        for(int j=0;j<4;j++){
            float x=25.69f-17.14f*j,h=1-abs(j-1)*.061f-.092f*(j==3),z=8.2f-2*sq((j-1.3f)*.65f);
            float set=j==3?-8.9f:j==2?-2.4f:j==1?1.1f:-.13f;
            float curl=tension+.09f*sn(.145f*t+j);
            set+=sn(.134f*t+2.14f*j)*(1.8f-1.29f*tension);
            V p[]={V(.728f*x,-27.3f+set*.37f,3.9f),V(x,-9+set,9.61f+z),
                   V(x+.48f,8.4f+5*h+set*.57f,9+2.31f*(1-curl)),V(x-.81f,11+set*.43f+5*(1-curl),-9),
                   V(x-1.19f,-5+set-5*curl,-14-8*(1-curl))};
            float r=8.84f*h;
            auto at=[&](float v){
                float a=v*3.999f;int i=int(a);
                return spline(p[max(0,i-1)],p[i],p[i+1],p[min(i+2,4)],frac(a));
            };
            s.tube(27,12,FACE,skin*(.951f+.021f*j),at,[&](float v){
                return r*(.787f+.213f*S(0,.19f,v))*(1-.252f*v+.12f*g(v,.29f,.097f)+.097f*g(v,.49f,.067f)+.059f*g(v,.736f,.063f));
            },X);
            s.egg(p[4],V(6.84f,7.49f,6.57f)*h,skin,FACE,12,8);
            for(int i=0;i<2;i++)s.tube(7,4,FACE,skin*.849f,[&](float v){
                return p[1]+V((v-.5f)*10,i*1.61f+sn(v*3.14f),r*1.028f);
            },[&](float v){return .239f*sn(v*pi);});
        }
        V a(9,-54,-12),b(32,-34,-19),c(39.3f,-23,-14),end(30.72f+1.31f*tension,-10.7f,-11.2f);

        s.tube(29,13,FACE,skin,[&](float v){return cubic(a,b,c,end,v);},[&](float v){return 7.07f+5.06f*sn(pi*v)+.67f*g(v,.67f,.21f);});
        s.egg(end,{9.1f,10,8.7f},skin,FACE,17,12);
        s.egg(end+V(6,-1,4.81f),{4.31f,6.8f,2.24f},mix(skin,salt,.19f),FACE,16,11,pose({},.41f,-.09f,.21f));
    }
    void arm(float d){
        float x=d<0?-85+206*pull:278+148*pull+12*see-23*duck;
        V pos=rope(x);
        V tangent=unit(rope(x+1)-rope(x-1));
        V back=unit(cross(tangent,Y));
        V up=cross(back,tangent);
        float angle=-.29f+.13f*hit+.151f*pull-.074f*duck+.047f*sn(.179f*t)+d*.107f;
        Frame f{pos,tangent*(-d),up*cs(angle)+back*sn(angle),back*cs(angle)-up*sn(angle)};
        V wrist=f(0,-81,-16);
        V root=shoulder(d);
        V bend=top.dir({d*(.52f+.19f*pull),-1,d<0?-1.07f:-.47f});
        V elbow=hinge(root,wrist,bend,258,221);
        // Spring from the front of the clavicle and retain the actual deltoid
        // width over the seam. The sleeve follows the arm rather than the ribs.
        auto sleeve=[&](float a,float v){
            V p=mix(root,elbow,v*.694f);
            V axis=unit(elbow-root);
            Frame b=vertical(p,axis,top.z);
            float r=cue(v,{{-.32f,9},{-.234f,42},{-.11f,60},{.07f,68},{.24f,66},{.64f,62},{1,59}});
            r+=3.6f*sn(6*a+v*3)+3*sn(11*a-v*6)+1.8f*sn(v*19+3*cs(a))*v;
            return b(r*sn(a),2.8f*sn(6*a+v*7),r*cs(a));
        };
        s.grid(52,35,SPECIAL1,[&](float u,float v){
            return Point(sleeve(tau*u,mix(-.32f,1.f,v)),rgb(0x366668),u*383,v*249);
        },true);
        s.grid(52,11,LINEN,[&](float u,float v){
            float a=tau*u;
            V p=sleeve(a,.891f+.142f*v);
            V q=mix(root,elbow,.694f*(.891f+.142f*v));
            return Point(p+unit(p-q)*(3.2f+2.61f*sn(pi*v)),mix(bluegray,salt,.37f+.31f*sn(pi*v)),u*396,v*33);
        },true);
        auto axis=[&](float v){

            if(v<.76f)return mix(root,elbow,v);
            if(v<1.22f)return cubic(mix(root,elbow,.76f),mix(root,elbow,.946f),mix(elbow,wrist,.055f),mix(elbow,wrist,.22f),lin(.76f,1.22f,v));
            if(v<1.79f)return mix(elbow,wrist,v-1);
            return cubic(mix(elbow,wrist,.79f),mix(elbow,wrist,.873f),wrist-f.y*15,wrist,lin(1.79f,2,v));
        };
        auto span=[&](float v){
            V p=axis(v);
            V n=unit(axis(v+.006f)-axis(v-.006f));
            V x=unit(f.x-n*dot(n,f.x));
            if(len(x)<.5f)x=unit(cross(n,f.z));
            V z=unit(cross(x,n))*(-d);
            return Frame{p,x,n,z};
        };
        s.grid(39,75,FACE,[&](float u,float v){
            float a=tau*u,along=mix(.41f,2.f,v);
            float r=cue(along,{{.41f,46},{.68f,42},{.89f,37},{1,36},{1.19f,38},{1.37f,35},{1.72f,27},{1.95f,22},{2,21.85f}});
            float tendon=.036f*sn(3*a+2*v)+.054f*sn(2*a-2.61f*v)*g(v,.53f,.24f);
            float minor=.994f-.21f*S(1.47f,2,along);
            Frame b=span(along);
            V pt=b(sn(a)*r*(1+tendon),0,cs(a)*r*minor*(1+tendon));
            return Point(pt,skin*(.95f+.036f*sn(pi*v)),u*173,v*348);
        },true);
        for(int k=0;k<3;k++){
            Frame b=span(1.921f-.033f*k);
            ring(s,b.p,b.x*(23.7f+1.f*k),b.z*(19.81f+1.1f*k),2.11f,k==1?rgb(0xcd9457):red,k==1?METAL:CLOTH,34,6);
        }
        grasp(f,.42f+.48f*pull-.32f*duck);
    }
    void woman(){
        float brace=window(41,59,65,79,t),turnBack=S(77,99,t),recover=S(114,142,t);
        float breath=sn(.141f*t+.51f);
        float bob=1.31f*sn(.095f*t)+1.43f*breath+5.1f*tremble;
        float alarm=window(26,41,56,65,t);
        float lean=8+29*brace+6*see;
        top=pose({126+46*pull-58*duck-9*see,-138-6*see-30*duck+15*hit+bob,-28+lean-32*hit},
                 -.21f-.16f*see+.37f*pull-.14f*duck,.08f+.075f*brace+.17f*duck,.03f-.079f*brace+.14f*duck-.044f*flinch);
        V skull=top(-23-21*see+36*flinch-17*duck,142-9*see+3*flinch-9*duck+2.8f*tremble,16+7*see+14*duck-12*hit);
        head=pose(skull,
            -.35f-.25f*see+.289f*flinch+.576f*turnBack+.116f*recover-.048f*sn(.103f*t),
            .269f-.291f*see-.151f*flinch+.367f*duck+.049f*tremble+.082f*recover,
            -.055f+.129f*see-.169f*flinch+.086f*turnBack-.232f*duck-.071f*tremble);
        V clothes=mix(rope(-80+201*pull),rope(248+117*pull),.71f*window(1,11,14,20,t));
        e.watch=mix(clothes,V(-779,51,953),window(16,22,54,70,t));
        e.watch=mix(e.watch,V(-532,-30,1348),window(70,83,91,101,t));
        e.watch=mix(e.watch,V(142+263*S(132,139,t),-63,1267),S(112,123,t));
        e.smile=.082f+.109f*alarm-.113f*flinch+.79f*S(79,97,t)+.092f*tremble;
        e.squint=.13f+.78f*flinch+.43f*laugh;
        e.brow=.028f+.47f*alarm-.38f*flinch+.073f*laugh;
        e.jaw=.019f+.286f*window(41,56,61,66,t)+.246f*S(82,96,t)+.541f*window(112,127,132,146,t)+.191f*tremble;
        e.openness=.922f+.19f*alarm-.08f*flinch+.055f*tremble;
        e.blink=window(6,8,10,13,t)+window(62,66,74,82,t)+window(95,99,111,118,t)+.35f*g(t,128,4);
        body();face();updo();
        arm(-1);arm(1);
    }
    // A short, broken fan from the deck. Integrate the image-space sweep of
    // each ballistic drop during the shutter, clipped by actual scene depth.
    // Larger beads refract their immediate neighbourhood, fine aerated spray
    // scatters white skylight instead. Only a small fraction catch the sun.
    void splash(){
        if(t<54||t>93)return;
        float frame=t-54;
        V gravity(0,-9820,0);
        vector<V> plate=s.color;
        auto water=[&](V p,V velocity,float radius,float density,float phase,bool mist){
            auto at=s.cam.screen(p);
            if(at.z<=0||at.z>.003f)return;
            float mm=.5f*s.cam.lens*at.z;
            V q=.5f*at; q.z=0;
            V next=.5f*s.cam.screen(p+velocity*(mist?.0014f:.00311f));next.z=0;
            V sweep=next-q;
            float scale=len(sweep);
            V along=scale>.001f?sweep/scale:Y;
            float r=max(.54f,radius*mm);
            float w=r+scale;
            if(q.x+w<0||q.x-w>s.w||q.y+w<0||q.y-w>s.h)return;
            float alpha=density*min(1.f,r*1.66f/(scale+.11f));
            int x0=max(0,int(q.x-r-abs(sweep.x)-1)),x1=min(s.w,int(q.x+r+abs(sweep.x)+1));
            int y0=max(0,int(q.y-r-abs(sweep.y)-1)),y1=min(s.h,int(q.y+r+abs(sweep.y)+1));
            for(int y=y0;y<y1;y++)for(int x=x0;x<x1;x++){
                int i=y*s.w+x;
                if(s.z[i]>at.z*1.001f)continue;
                V delta(x+.5f-q.x,y+.5f-q.y,0);
                float f=dot(delta,along);
                V d=(delta-along*clamp(f,-scale,scale))/r;
                float q2=dot(d,d);
                if(q2>=1)continue;
                float alongFall=1-.37f*sq(f/(scale+r));
                if(mist){
                    float a=alpha*sq(1-q2);
                    s.color[i]=mix(s.color[i],V(221,238,228),a);
                }else{
                    float m=S(1,.44f,q2)*alongFall;
                    float sweepSide=dot(delta,V(along.y,-along.x,0))/r;
                    V refracted=read(plate,s.w,s.h,x-1.57f*d.x*r,y-1.41f*d.y*r);
                    float crest=g(sweepSide,.36f,.22f);
                    float bright=.26f+.27f*phase+.34f*crest;
                    V c=mix(refracted*V(.84f,.97f,1.02f),V(263,281,263),sat(bright-.18f*q2));
                    c+=V(242,253,251)*(crest*phase*phase+sq(phase)*.22f);
                    s.color[i]=mix(s.color[i],c,sat(alpha*m));
                }
            }
        };
        for(int batch=0;batch<3;batch++){
            int count=batch==0?471:batch==1?2736:246;
            for(int i=0;i<count;i++){
                int k=i+9247*batch;
                float birth=3.1f*noise(k,23)+6.74f*sq(noise(k,31));
                float q=(frame-birth)/24;
                if(q<-.02f||q>1.17f)continue;
                int ray=int(noise(k,11)*69);
                V start(-471+111*randpm(ray,31)+43*randpm(k,7),-502+27*randpm(k,3),401+74*randpm(ray,1)+58*randpm(k,91));
                float lift=2021+1510*noise(ray,4)+382*randpm(k,88);
                V vel(316+1443*sq(noise(ray,73))+121*randpm(k,13),lift,-94-889*noise(ray,17)+153*randpm(k,62));
                V pos=start+vel*q+gravity*(.5f*q*q);
                V speed=vel+gravity*q;
                if(pos.y< -512||pos.z<15)continue;
                float phase=noise(i,29);
                float run=S(9,2,birth);
                float r=batch==0?16.3f+19.1f*noise(i,145):batch==1?.43f+2.11f*sq(noise(k,55)):1.8f+2.9f*sq(noise(k,91));
                float strength=batch==0?.086f:batch==1?.76f:.67f;
                if(batch==0&&pos.x>31)continue;
                water(pos,speed,r,strength*(.5f+run*.54f)*S(.861f,.39f,q),phase,batch==0);
            }
        }
        // Corrugated fingers of the launch disintegrate into spray before
        // their highest point. Their neighbours overlap through the shutter.
        for(int i=0;i<38;i++){
            float q=(frame-2.51f-5.31f*noise(i,53))/24;
            if(q<=0||q>.55f)continue;
            V start(-481+96*randpm(i,4),-553,386+51*randpm(i,429));
            V velocity(386+526*noise(i,98),2104+1124*noise(i,33),-416+263*randpm(i,7));
            for(int j=0;j<27;j++){
                float age=q-j*.0043f;
                if(age<0)continue;
                V p=start+velocity*age+gravity*(.5f*age*age);
                p.x+=3.1f*sn(age*93+i);
                float dissolve=S(.52f,.12f,q)*S(.49f,.28f,age);
                float radius=(3.1f+7.7f*noise(j,i))*(.68f+.49f*dissolve);
                water(p,velocity+gravity*age,radius,.47f*dissolve,noise(j,i),false);
            }
        }
    }
    // On the public side of the veranda another line crosses the operator's
    // route. A lateral move changes the view through these folds considerably.
    void drying(){
        auto linen=[&](float u,float v){
            float wind=sn(.117f*t+v*3.4f+u*1.7f)+.32f*sn(.16f*t+u*8);
            float x=137+190*u+23*v*wind+7*cs(v*7+u*6);
            float y=341-v*616+8*sn(u*16+3*v)+10*u;
            float z=823+23*sn(12*u+v*3)+9*sn(29*u+v*5)+37*wind*v;
            return V(x,y,z);
        };
        s.grid(68,68,LINEN,[&](float u,float v){
            float d=min(u,1-u);
            float trim=window(.052f,.057f,.094f,.099f,d)+window(.123f,.129f,.151f,.161f,d);
            V c=mix(salt,blue,trim);
            c=mix(c,teak,.28f*window(.23f,.25f,.31f,.32f,frac(u*6)));
            return Point(linen(u,v),c,u*197,v*594);
        });
        for(float d:{0.f,1.f})s.tube(45,6,CLOTH,blue,[&](float v){return linen(d,v);},2.9f);
        s.tube(56,5,LINEN,salt,[&](float u){return linen(u,1);},3.f);
        for(int i=0;i<63;i++)s.tube(5,4,CLOTH,salt,[&](float v){return linen(i/62.f,1)+V(sn(i+t*.096f)*v*3,-v*(13+noise(i)*11),-v*2);},1.3f);
    }
    void shoot(){
        // She sees the diver first. The shoulder-mounted camera is late to
        // the sound and has to move sideways around the drying rack.
        float follow=window(34,57,76,109,t),shock=window(70,76,83,96,t);
        float shift=S(72,118,t);
        float glance=window(19,39,52,70,t);
        float hunt=window(79,92,99,116,t);
        V target(47-81*follow+119*shift-64*hunt,-121+72*glance-116*shock+89*shift,22);
        target+=V(9*sn(.134f*t)+3.6f*sn(.39f*t)+1.8f*sn(.77f*t),8*cs(.173f*t)+2.03f*sn(.62f*t)-23*sn(.49f*t)*hunt,0);
        V eye(-212+942*shift+21*sn(.095f*t),-68+139*shift+12*sn(t*.18f)+32*shock,1479-216*shift+94*shock);
        float roll=.029f*sn(t*.113f)+.009f*sn(t*.37f)+.116f*shock-.065f*hunt;
        s.cam=View(s.W,s.H,eye,target,1.653f+.18f*S(103,123,t),Y+X*roll);
        s.shadows(1536,{-2184,2800,716},{0,-11,3},3.07f);
        Caustics ca(t,s.control);Lighting l{s};
        l.key={1.04f,.871f,.63f};l.sky={.242f,.342f,.441f};l.bounce={.076f,.121f,.143f};l.rim={.392f,.359f,.174f};
        l.edge=unit({-.84f,.38f,-.44f});l.bias=1.27f;l.soft=2.08f;
        s.develop([&](Surface a,int x,int y){
            auto p=a.p;
            float u=a.u,v=a.v;
            if(a.mat==SPECIAL1){
                a.mat=CLOTH;
                float x=u/24,y=v/24;
                float flower=S(.09f,.016f,abs(len(V(frac(x)-.5f,frac(y)-.5f))-.205f-.041f*sn(5*atan2f(frac(x)-.5f,frac(y)-.5f))));
                a.c=mix(a.c,salt,.37f*flower);
            }
            if(a.mat==SPECIAL2){
                a.mat=LINEN;
                float x=u/21,z=v/18;
                float q=sq(frac(x)-.5f)+sq(frac(z)-.5f);
                a.c=mix(a.c,red,.51f*S(.091f,.066f,q));
                a.c=mix(a.c,salt,.61f*S(.018f,.012f,q));
            }
            if(a.mat==PAINT){
                float chip=fBm(p.x*.036f+p.z*.033f,p.y*.04f)+.39f*field(p.x*.21f,p.y*.21f);
                a.c=mix(a.c,plaster,S(.89f,1.02f,chip));
            }
            if(a.mat==TILE){
                float h=field(a.u*.014f,a.v*.024f+t*.09f);
                return mix(blue,salt,S(.18f,.79f,h));
            }
            if(a.mat==GLASS){
                V r=reflect(a.view,a.n);float e=dot(a.view,a.n);
                return mix(a.c*.59f,V(282,296,291),sat(.15f+.8f*r.y+.21f*pow4(1-e)+.72f*pow8(pos(r.x))));
            }
            float h=ca.sample(p)*sq(sat(.48f+.65f*dot(a.n,unit({-.38f,-1,1.14f}))));
            V reflected=V(.69f,1.53f,1.47f)*(h*1.11f);
            float visor=.25f+.58f*S(288,137,p.y-.39f*p.x);
            if(a.mat==SPECIAL4)return feature(a,l,x,y,reflected,visor);
            if(a.mat==FACE||a.mat==LIPS)return dermis(a,l,x,y,reflected,visor);
            V c=l.shade(a,x,y,reflected,visor);
            return mix(c,V(186,219,216),.48f*S(433,2011,-p.z));
        });
        splash();
        float nearFocus=window(84,94,106,124,t);
        focus(s,mix(len(eye-head.p)-42,len(eye-V(227,-7,822)),nearFocus),17,61);
        printFilm(s,2.61f,.065f,.56f,1.022f,3,V(1,.997f,.974f));
    }
};
void run(Stage& s){Baths b(s);b.veranda();b.woman();b.line();b.drying();b.shoot();}
}
