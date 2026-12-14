#pragma once
#include "ocean.h"
namespace regatta {
constexpr V light={-.518f,.751f,-.408f};
inline V metal(V p,V n,V eye,float polish=.8f){
    V v=norm(eye-p),r=n*(2*dot(v,n))-v;
    float env=.16f+.23f*sat(dot(n,light));
    float q=r.x+.45f*r.z+.13f;
    env+=.38f*s(-.28f,.14f,r.y)+.39f*bell((q+.56f)*5.2f)+.45f*bell((q-.41f)*17);
    env+=.67f*bell((r.y-.43f)*8)+.31f*bell((r.y+.39f)*15);
    env+=.24f*(1-abs(dot(n,v)));
    float sunspot=quart(quart(sat(dot(r,light))));
    return mix(rgb(0x6e2912),rgb(0xffc253),sat(env))*(.48f+.36f*polish+.32f*env)
        +V(.69f,.73f,.67f)*(s(.92f,1.49f,env)+.7f*sunspot)*polish;
}
// Analytic integral of a smooth rudder change. The heading and the position
// therefore agree at the loss of way, during the turn and on the new course.
inline float stroke(float a,float b,float t){
    if(t<=a)return 0;
    if(t>=b)return t-(a+b)*.5f;
    float u=(t-a)/(b-a);
    return (b-a)*u*u*u*(1-.5f*u);
}
V track(int boat,float t){
    float h=t-.5f;
    float x=6.09f*h*boat;
    float z=3.34f*h+.335f;
    if(boat==-1){
        z=4.12f*h+.219f;
        z+=-9.24f*stroke(.326f,.434f,t)+9.91f*stroke(.455f,.598f,t);
    }
    z+=boat*.36f*s(.25f,.68f,abs(h));
    x-=boat*.56f*s(.25f,.59f,abs(h))*((h<0)?-1:1);
    return {x,0,z};
}
struct Boat{
    Film& f;
    int id;
    float t,heel,wind;
    V p,H,B,U;
    V cloth;
    Boat(Film& ff,int i,float a):f(ff),id(i),t(a){
        p=track(id,t);H=norm(track(id,t+.0003f)-track(id,t-.0003f));
        float turn=bell((a-.495f)*6);
        heel=id*(.16f+.073f*sinf(17*t+1.9f*id)+turn*.05f);
        if(id==-1){
            heel=-.229f+.052f*sinf(t*13.f)+.366f*s(.306f,.366f,t)-.351f*s(.485f,.594f,t);
        }
        B=rot(cross(H,Y),H,heel);
        U=cross(B,H);
        wind=.82f+.111f*sinf(t*12.32f+id);
        if(id==-1)wind+=-1.388f*s(.344f,.413f,t)+1.363f*s(.487f,.553f,t);
        cloth=id==1?rgb(0xffedc3):rgb(0xf22717);
        p.y=.015f+.017f*sinf(31*t+id)+.06f*s(.35f,.81f,abs(heel));
        H=rot(H,B,.024f*sinf(t*28.4f-2.21f*id));
        U=cross(B,H);
    }
    V q(float x,float y,float z=0)const{return p+H*x+U*y+B*z;}
    V brass(V p,V n,float k=.89f)const{return metal(p,n,f.cam.eye,k);}
    V cordColor(V p,V n,float k){return brass(p,n,k);}
    void rod(V a,V b,float r,float r2,V color={},int m=7){
        f.tube(2,m,[&](float u){return std::pair{mix(a,b,u),mix(r,r2,u)};},
            [&](V p,V n,float,float){return len2(color)>0?color*(.77f+.33f*dot(n,light)):brass(p,n);},Z);
    }
    void cable(V a,V b,float r,V color={},int m=6){rod(a,b,r,r,color,m);}
    void rivet(V a,float r,V color={}){
        f.ellipsoid(a,H*r,U*r,B*r,6,[&](V p,V n){return len2(color)>0?color*(.77f+.29f*dot(n,light)):brass(p,n);});
    }
    float width(float a)const{return (.23f+.10f*(1-a))*powf(max(0.f,sinf(a*pi)),.639f)*(1.04f-.21f*a);}
    float height(float a)const{return .148f+.065f*sq(2*a-.95f)+.016f*sin(tau*a);}
    V top(float u,float side=0,float lift=0)const{return q(2*u-1,height(u)+lift,side*width(u));}
    void hull(){
        for(float side:{-1.f,1.f}){
            f.mesh(89,23,[&](float u,float a){
                float x=(u-.5f)*2*(1-.28f*a);
                float h=mix(height(u),-.19f,a);
                V pos=q(x,h,width(u)*(1-.98f*sq(a))*side);
                V n=norm(B*side+H*(.76f*(2*u-1))-U*a*.9f);
                V c=id==1?rgb(0x184049):rgb(0x4d0d16);
                c*=.83f+.26f*dot(light,n)+.093f*wave(a*47+8*u);
                if(a<.091f||abs(a-.175f)<.023f||abs(a-.43f)<.027f)c=brass(pos,n);
                return RayVertex{pos,c};});
            f.tube(49,8,[&](float u){return std::pair{top(u,side,.009f),.014f};},[&](V p,V n,float,float){return brass(p,n);},Y);
            for(int i=0;i<11;i++){
                float u=.062f+.0848f*i;
                cable(top(u,.982f*side),top(u,side,.064f),.0049f);
                if(i>0)cable(top(u-.0848f,side,.064f),top(u,side,.064f),.0031f);
                if(i%2==0)rivet(top(u,side,.064f),.008f);
            }
        }
        f.mesh(79,52,[&](float u,float v){
            V a=top(u,v*2-1,.016f*sinf(pi*v));
            float board=fract((v*2-1)*width(u)*18+.5f);
            V c=mix(rgb(0x572411),rgb(0xce7e39),.37f+.29f*wave(v*44)+.21f*wave(u*7+41*v));
            c*=.69f+.33f*s(.03f,.22f,board);
            float shade=.48f*bell((u-.46f)*33)*s(.32f,.74f,v)+.24f*bell((u-.64f)*7)*s(.27f,.81f,v);
            c*=1-shade;
            return RayVertex{a,c};
        });
        // A raised skylight, brass belaying pins, and rigging make the turn readable from above.
        // The for'ard hatch is glazed in alternating slats and protected by a brass cage.
        V wood=rgb(0x66291a);
        V a=q(.388f,.224f);
        for(float s:{-1.f,1.f}){
            cable(a+B*(s*.088f)-H*.137f,a+B*(s*.088f)+H*.137f,.0131f);
            cable(a+H*(s*.137f)-B*.088f,a+H*(s*.137f)+B*.088f,.0131f);
        }
        f.mesh(8,3,[&](float u,float v){
            return RayVertex{a+H*((u-.5f)*.27f)+B*((v-.5f)*.174f),rgb(0x153034)*(.92f+.7f*wave(u*11))};
        });
        for(int j=-3;j<=3;j++){
            V b=a+H*(j*.034f)+U*.008f;
            cable(b+B*.091f,b-B*.091f,.006f);
        }
        // Helm.
        V c=q(-.435f,.286f);
        cable(c-U*.108f,c,.028f,wood);
        cable(c-H*.066f,c+H*.06f,.022f);
        f.tube(26,6,[&](float u){return std::pair{c+B*(.084f*cosf(u*tau))+U*(.084f*sinf(u*tau)),.009f};},
            [&](V p,V n,float,float){return brass(p,n);},H);
        for(int j=0;j<8;j++){
            float a=j*pi/4;
            V q=c+(B*cosf(a)+U*sinf(a))*.104f;
            cable(c,q,.0049f);rivet(q,.0074f);
        }
        f.tube(71,6,[&](float u){
            float r=.025f+.041f*u;
            return std::pair{q(-.215f+r*cosf(u*5*tau),.184f+.012f*u,-.056f+r*sinf(u*5*tau)),.0051f};
        },[&](V,V n,float,float){return rgb(0xffc78a)*(.83f+.27f*dot(n,light));},U);
        for(float xx:{-.66f,-.29f,.17f,.57f}){
            for(float s:{-1.f,1.f}){
                V a=top((xx+1)*.5f,s*.68f,.006f);
                cable(a,a+U*.07f,.021f,{},9);rivet(a+U*.066f,.027f);
            }
        }
        rod(q(.07f,.115f),q(.016f,2.12f),.022f,.011f,{},11);
        rivet(q(.013f,2.137f),.024f);
        rod(q(.67f,.18f),q(1.113f,.284f),.021f,.009f);
        cable(q(.014f,2.081f),q(1.113f,.284f),.0048f);
        cable(q(.014f,2.083f),q(-.938f,.196f),.004f);
        for(float side:{-1.f,1.f}){
            cable(q(.05f,1.751f),q(.024f,.173f,.23f*side),.0043f);
            cable(q(.043f,1.197f),q(-.217f,.167f,.219f*side),.0037f);
        }
    }
    V silk(int which,float a,float b)const{
        float h=1-b;
        float span=which?.754f*h:1.034f*powf(h,.867f);
        float x=(which?1.029f-.991f*b:.055f-.034f*b)-a*span;
        float y=(which?.338f+1.54f*b+.036f*span*a:.334f+1.671f*b+.071f*span*a);
        float gust=wind+.066f*sinf(12*a+5*b+22*t)*sq(a);
        float depth=(which?.246f:.292f)*sinf(pi*a)*(.71f+.31f*sinf(pi*b))+(which?.145f:.41f)*a;
        float fold=(.009f+.037f*sq(a))*sinf(29*a+3*b+27*t)*(.19f+.86f*(1-abs(gust)));
        float seam=.0076f*wave(65*b+2.1f*a);
        float z=id*span*(gust*depth+fold+seam);
        z+=id*.029f*a*span*sinf(19*b+t*27);
        return q(x,y,z);
    }
    void sails(){
        for(int which=0;which<2;which++){
            f.mesh(which?68:131,which?93:167,[&](float a,float b){
                V pos=silk(which,a,b),da=silk(which,min(1.f,a+.001f),b)-silk(which,max(0.f,a-.001f),b);
                V db=silk(which,a,min(1.f,b+.001f))-silk(which,a,max(0.f,b-.001f));
                V n=norm(cross(da,db));
                V v=norm(f.cam.eye-pos);
                if(dot(v,n)<0)n=-n;
                float lightness=.608f+.334f*abs(dot(n,light))+.16f*sq(dot(n,v));
                float fold=wave(65*b+2.1f*a);
                float rib=s(.82f,.98f,fold);
                V c=cloth;
                if(which==1)c=mix(cloth,rgb(0xffd898),id==1?.29f:.23f);
                c*=lightness*(.91f+.106f*fold-.11f*rib+.031f*cosf(197*a+31*b));
                c+=V(.22f,.17f,.119f)*quart(sat(dot(n,norm(v+light))))*(1-rib);
                if(which==0){
                    float dx=(a-.446f)*.677f,dy=(b-.332f)*1.64f;
                    float r=hypotf(dx,dy),angle=atan2f(dy,dx);
                    float rays=powf(abs(cosf(4*angle)),4);
                    float radius=.053f+.082f*rays;
                    float pattern=max(s(.011f,.004f,abs(r-.164f)),s(radius+.009f,radius-.001f,r)*s(.022f,.036f,r));
                    V badge=brass(pos,n)*(.72f+.23f*wave(12*angle));
                    if(id==1)badge*=.53f;else badge=badge*.71f+rgb(0xffce64)*.42f;
                    c=mix(c,badge,.96f*pattern);
                }
                if(a<.015f||a>.983f||b<.01f||abs(b-.071f)<.008f||abs(b-.855f)<.008f)c=brass(pos,n);
                return RayVertex{pos,c};
            });
            for(int i=0;i<=6;i++){
                float b=i/7.f;
                f.tube(19,5,[&](float a){return std::pair{silk(which,a,b),i==0?.0058f:.0022f};},
                    [&](V p,V n,float,float){return i==0?brass(p,n):mix(cloth,rgb(0x793212),.29f);},Y);
            }
        }
        rod(silk(0,0,0)-U*.011f,silk(0,1,0)-U*.011f,.019f,.012f);
        cable(silk(0,1,0),q(-.817f,.202f),.0048f);
        for(float k:{.57f,.72f,.88f}){
            cable(silk(1,1,.0f),top(k,-id*.87f,.033f),.0034f);
        }
        f.mesh(21,5,[&](float u,float v){
            V pos=q(.014f-.386f*u,2.116f-.089f*(1-u)*v+.032f*u*sinf(9*u-37*t),.064f*u*cosf(26*t+7*u));
            return RayVertex{pos,id==1?rgb(0xee2211):rgb(0xffffce)};});
    }
    void draw(){hull();sails();}
};
struct Table{
    Film& f;float t;
    V eye,target;
    float lens,roll;
    Table(Film& ff,float time):f(ff),t(time){
        float h=t-.5f;
        float turn=bell(h*4.25f);
        float elev=.777f+.257f*bell((h+.059f)*4.23f);
        float angle=.115f*cosf(t*3.42f)+.123f*s(.62f,1.f,t);
        float range=7.61f-1.01f*turn;
        target={-.19f*h,.41f,3.34f*h+.182f+.227f*turn-.138f*s(.54f,.77f,t)};
        eye=target+V(sinf(angle)*cosf(elev),sinf(elev),-cosf(angle)*cosf(elev))*range;
        lens=1.359f+.232f*turn;
        roll=.014f*sinf(t*8);
        f.aim(eye,target,lens,roll);
    }
    void ships(Film& target){
        Boat ivory(target,1,t),red(target,-1,t);
        ivory.draw();red.draw();
    }
    float spin(float time)const{return .40f*time-.226f;}
    void lapis(){
        Film shadow(f.w,f.h,1),reflect(f.w,f.h,1);
        V focus=target-Y*target.y;
        shadow.aim(focus+light*420,focus,67.5f);
        ships(shadow);
        V mirror=V(1,-1,1);
        reflect.aim(eye*mirror,target*mirror,lens,-roll);
        ships(reflect);
        float s0=sinf(spin(t)),c0=cosf(spin(t));
        for(int j=0;j<f.h;j++)for(int i=0;i<f.w;i++){
            V ray=f.cam.ray((i+.5f)*f.k,(j+.5f)*f.k);
            float q=-ray.y/eye.y;
            V p=eye+ray/q;
            float x=p.x*c0+p.z*s0,z=-p.x*s0+p.z*c0;
            float r=sqrtf(x*x+z*z);
            float a=atan2f(z,x),scale=max(.002f,1.f/(q*f.cam.fx/f.k));
            auto stripe=[&](float d,float width){
                return s(width+scale*.72f,max(.0f,width-scale*.49f),abs(d));
            };
            float shellx=x*2.64f,shellz=z*5.28f;
            float h=fract(shellz),ux=fract(shellx+.5f*floorf(shellz))-.5f;
            float arc=sqrtf(ux*ux+.25f*h*h);
            if(arc>.5f){
                h-=1.f;
                ux=fract(shellx+.5f*floorf(shellz)+.5f)-.5f;
                arc=sqrtf(ux*ux+.25f*sq(h));
            }
            float flute=wave(arc*78.54f);
            float emboss=powf(flute,4.f);
            float pattern=fbm(1.68f*x,.76f*z);
            float vein=fbm(4*x+4.13f*pattern,7*z+3.21f*pattern);
            float fine=fbm(25*x,22*z);
            V n=norm(V(.06f*ux+.017f*flute,1,.017f*(2*h-1)));
            V view=norm(eye-p),ref=n*(2*dot(n,view))-view;
            float win=bell((ref.x+.57f*ref.z-.42f)*3.5f);
            float window=win*(.51f+.49f*s(-.86f,.57f,ref.z));
            float sparkle=s(.77f,.83f,vein+.09f*fine);
            float lu=pattern*.42f+vein*.22f+.18f*sq(fine)+.21f*window;
            V col=mix(rgb(0x030f26),rgb(0x0a4c86),s(.13f,.72f,lu));
            col+=V(.08f,.19f,.23f)*(emboss*(.123f+.297f*window));
            col+=V(.36f,.51f,.74f)*(.173f*window);
            col+=V(.47f,.37f,.16f)*(.32f*sparkle);
            V gold=metal(p,n,eye);
            float grid=.0f;
            // Incised rhumb lines and a bevelled wind rose, all fixed in one rotating brass plate.
            float turn=a*8/pi;
            float centered=fract(turn+.5f)-.5f;
            float rel=abs(centered);
            float d=rel*r*.3927f;
            float tooth=roundf(turn);
            float major=fract(abs(tooth)*.25f)<.1f;
            float len=major?1.17f:fract(.5f*abs(tooth))<.1f?.815f:.54f;
            if(r<1.29f){
                float inside=(1-r/len)*(.103f+.043f*major);
                float shape=s(inside+scale*.83f,inside-scale*.83f,d);
                V inlay=gold*(centered>0?.65f:.291f);
                inlay+=rgb(0x572509)*.19f;
                col=mix(col,inlay,shape);
                grid=max(grid,stripe(d-inside,.0065f));
                grid=max(grid,.63f*stripe(d,.0049f));
            }
            if(r<.184f){
                col=gold*(.29f+.61f*wave(107*r));
                if(r<.108f)col=mix(rgb(0x360a22),rgb(0xe92319),.28f+.46f*sinf(a*4));
            }
            grid=max(grid,stripe(r-1.206f,.0091f));
            grid=max(grid,stripe(r-1.295f,.006f));
            float markers=(fract(a*64/pi+.5f)-.5f)*r*pi/64;
            if(r>1.208f&&r<1.291f)grid=max(grid,.72f*stripe(markers,.0036f));
            if(r>1.292f){
                grid=max(grid,.38f*stripe(d,.0047f));
                grid=max(grid,.29f*stripe(fract(.5f*r+.23f)-.5f,.002f));
                float nested=abs(fract(r*.36f+.37f)-.5f);
                grid=max(grid,.19f*stripe(nested,.0018f));
            }
            float outer=s(4.f,4.84f,r);
            col*=1-.47f*outer;
            grid=max(grid,stripe(r-4.49f,.011f));
            grid=max(grid,stripe(r-4.71f,.014f));
            if(r>4.52f&&r<4.664f){
                float tick=fract(a*180/pi+.5f)-.5f,major=abs(fract(a*18/pi+.5f)-.5f);
                grid=max(grid,stripe(tick*.082f,.0051f)*s(4.602f-.09f*bell(major*10),4.639f,r));
            }
            if(r>=4.838f&&r<5.49f){
                float bevel=.14f+.39f*wave(47*r)+.17f*wave(89*r)+.095f*fine;
                col=gold*bevel;
                if(r>5.08f&&r<5.32f)col*=.21f+.73f*s(.48f,.52f,fract(a*74.53f));
            }else if(r>=5.49f){
                float grain=wave(x*6+z*48+8*pattern+2.6f*vein);
                col=mix(rgb(0x1a0b10),rgb(0x481c11),.37f*grain+.38f*pattern);
                col+=V(.13f,.063f,.024f)*window;
            }
            if(r<4.84f)col=mix(col,gold*.81f,grid);
            Screen reflected=reflect.project(p);
            int px=(int)(reflected.x+(vein-.5f)*3.4f),py=(int)(reflected.y+2.2f*(fine-.5f));
            if(px>=0&&px<reflect.W&&py>=0&&py<reflect.H){
                Pixel v=reflect.pix[py*reflect.W+px];
                if(v.q>0){
                    float d=abs(1.f/v.q-1.f/reflected.q);
                    col=mix(col,v.c,.27f*expf(-1.96f*d));
                }
            }
            Screen sh=shadow.project(p);
            float oc=0;
            int sx=sh.x,sy=sh.y;
            if(sx>=3&&sy>=3&&sx<shadow.W-3&&sy<shadow.H-3){
                for(int y=-2;y<=2;y++)for(int xx=-2;xx<=2;xx++){
                    float depth=shadow.pix[(sy+y)*shadow.W+sx+xx].q;
                    oc+=(depth>sh.q+.000000054f?.04f:0.f);
                }
            }
            col*=1.f-.52f*oc;
            for(int y=0;y<f.k;y++)for(int xx=0;xx<f.k;xx++)f.pix[(j*f.k+y)*f.W+i*f.k+xx]={col,q};
        }
    }
    void ring(float radius,float h,float r,float shade){
        f.mesh(512,14,[&](float a,float b){
            V radial={cosf(tau*a),0,sinf(tau*a)},n=Y*cosf(tau*b)+radial*sinf(tau*b);
            V p=radial*radius+Y*h+n*r;
            return RayVertex{p,metal(p,n,eye)*shade};
        });
    }
    void bezel(){
        ring(4.851f,.021f,.037f,.82f);
        ring(4.994f,.021f,.063f,.94f);
        ring(5.44f,.031f,.086f,.76f);
        ring(5.53f,.023f,.026f,.86f);
        for(int i=0;i<96;i++){
            float a=tau*i/96.f+.68f*spin(t);
            V r={cosf(a),0,sinf(a)},s=cross(r,Y);
            V p=r*5.198f;
            f.ellipsoid(p,r*.081f,Y*.051f,s*.093f,6,[&](V p,V n){return metal(p,n,eye)*.7f;});
        }
    }
    void wake(int id){
        if(f.control)return;
        V streak=id==1?rgb(0xffeec6):rgb(0xf89d64);
        auto drift=[&](float age,float off,float dist,float rise=.013f){
            float t0=t-age;
            V c=track(id,t0);
            V h=norm(track(id,t0+.0007f)-track(id,t0-.0007f));
            V n=cross(h,Y);
            return rot(c+h*dist+n*off+Y*rise,Y,spin(t0)-spin(t));
        };
        // The filigree grows from the hull then remains fixed to the turning stone.
        for(float side:{-1.f,1.f}){
            auto wire=[&](float age,int bank,float push=0.f,float back=0.f){
                float around=1-expf(-24.45f*age);
                float fan=s(.048f,.485f,age);
                float dist=mix(.86f,-.084f,around)-back;
                float off=.042f+.207f*(1-expf(-28.4f*age))+.11f*bell((age-.041f)*19.7f);
                off+=.354f*fan+.008f*sinf(age*34-11*t);
                off-=bank*(.047f*around+.058f*fan);
                return drift(age,side*(off+push),dist,.016f+.018f*s(.17f,.0f,age));
            };
            for(int bank=0;bank<2;bank++){
                auto path=[&](float u){
                    float age=u*(.554f-.038f*bank);
                    V p=wire(age,bank);
                    float width=(bank==0?.0116f:.0069f)*s(.0f,.014f,age)*s(1.f,.57f,u)*s(4.78f,4.52f,len(p));
                    if(bank==1)width*=.78f+.26f*cosf(73*u-27*t);
                    return std::pair{p,width};
                };
                f.tube(122,8,path,[&](V p,V n,float u,float){return mix(metal(p,n,eye),streak,.32f)*(.71f+.31f*wave(u*37-t*22));},Y);
            }
            for(int j=-8;j<=20;j++){
                float t0=j*.071f;
                float age=t-t0;
                if(age<.051f||age>.472f)continue;
                float grow=s(.051f,.225f,age),fade=s(.474f,.277f,age);
                auto path=[&](float u){
                    float theta=u*7.65f;
                    float r=(.073f+.046f*rnd(j*49+31));
                    float rc=r*(1-.78f*u);
                    float dx=rc*sinf(theta)*1.36f;
                    float dy=r-rc*cosf(theta);
                    V p=wire(age,0,grow*dy,grow*dx);
                    return std::pair{p,.0101f*fade*grow*s(4.81f,4.43f,len(p))*(1-.67f*u)};
                };
                f.tube(33,6,path,[&](V p,V n,float u,float){return mix(metal(p,n,eye),streak,.33f)*(1.075f-.19f*u);},Y);
            }
            for(int i=0;i<99;i++){
                float age=fract(rnd(301*i+37)+t*1.78f)*.46f;
                float off=(.024f+.25f*age)*(rnd(373*i+71)-.5f);
                V p=wire(age,1,off);
                float r=(.004f+.014f*sq(rnd(951*i+11)))*s(.0f,.048f,age)*s(.456f,.121f,age)*s(4.78f,4.46f,len(p));
                if(r<.001f)continue;
                f.ellipsoid(p,X*r,Y*r,Z*r,4,[&](V p,V n){return mix(metal(p,n,eye),streak,.39f);});
            }
        }
    }
    void scene(){
        lapis();bezel();wake(-1);wake(1);
        ships(f);f.read(.5f);
    }
};
inline void render(Film& f,int frame){
    for(float sign:{-1.f,1.f}){
        f.jitterX=.14f*sign;f.jitterY=-.14f*sign;
        Table table(f,clamp((frame+.065f*sign)/143.f,0.f,1.f));table.scene();
    }
    f.glow(.79f,.17f,max(2,f.w/151));
    f.print(frame,.014f,.42f);
}
}
