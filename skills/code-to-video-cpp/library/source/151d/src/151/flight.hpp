#pragma once
#include "film.hpp"

constexpr V red{1.03f,.084f,.042f},cream{1.f,.924f,.744f},ink{.033f,.065f,.119f},gold{1.109f,.627f,.045f};
struct Flight{
    Film& f; float u; V eye;
    V key=norm(V(-.462f,.854f,-.367f));
    V paint(V p,V n,V colour,float gloss=.31f){
        V v=norm(eye-p);
        float diffuse=.376f+.643f*sat(.24f+.82f*dot(n,key));
        float shine=powf(sat(dot(n,norm(key+v))),37.f);
        float rim=quart(1-abs(dot(n,v)));
        return colour*diffuse+white*(shine*gloss)+V(.161f,.207f,.25f)*rim;
    }
    void ball(V center,V a,V b,V c,V colour,int n=15,float gloss=.359f){
        f.ellipsoid(center,a,b,c,n,[&](V p,V N){return paint(p,N,colour,gloss);});
    }
    void stick(V a,V b,float r,V c){
        f.tube(1,9,[&](float k){return std::pair{mix(a,b,k),r};},
            [&](V p,V n,float,float){return paint(p,n,c);});
    }

    V centre={-.234f+1.324f*(u-.529f)-.247f*s(.588f,1.f,u)-.202f*s(.412f,0.f,u),.14f*sinf(5.139f*u+1.68f),1.246f-2.005f*u};
    V F=norm(V(.626f,.189f*sinf(u*pi*2.f-2.917f),-.98f));
    V R=rot(norm(cross(F,Y)),F,-.64f*cosf(pi*u)+.129f*sinf(tau*u)-.151f*s(.621f,1.f,u));
    V U=norm(cross(R,F));
    V body(float x,float y,float z){return centre+F*x+U*y+R*z;}
    void wing(float h,float x,float span,float width,float thick){
        f.mesh(131,38,[&](float u,float v){
            float z=2*u-1,a=v*tau;
            float k=sqrtf(sat(1.f-sq(max(0.f,(abs(z)-.825f)/.175f))));
            float chord=width*k*(.993f-.121f*sq(z));
            float height=thick*k*(1.f-.243f*sq(z));
            V pos=body(x+cosf(a)*chord-.033f*sq(z),h+sinf(a)*height+.022f*sq(z),z*span);
            V N=norm(U*(sinf(a)*width)+F*(cosf(a)*thick)+R*(.16f*z*s(.81f,1.f,abs(z))));
            V col=red;
            if(abs(z)>.773f&&abs(z)<.842f)col=cream;
            if(abs(z)>.877f&&abs(z)<.914f)col=cream;
            if(cosf(a)<-.926f)col*=.753f;
            return RayVertex{pos,paint(pos,N,col,.282f)};
        });
    }
    void engine(){
        for(int k=0;k<9;k++){
            float a=k*tau/9;
            V W=U*cosf(a)+R*sinf(a),D=cross(F,W);
            V p=body(.35f,0,0);
            ball(p+W*.126f,F*.057f,D*.043f,W*.043f,ink,9);
            for(int j=0;j<3;j++)ball(p+W*(.107f+.019f*j),F*.059f,D*.047f,W*.009f,cream,7);
        }
        V hub=body(.436f,0,0);
        for(int i:{-1,1}){
            float a=u*tau*6.117f+.237f;
            V arm=(U*cosf(a)+R*sinf(a))*i;
            V side=norm(cross(F,arm));
            ball(hub+arm*.197f,arm*.176f,F*.016f,side*.035f,ink,16);
            ball(hub+arm*.334f,arm*.021f,F*.0117f,side*.024f,gold,9);
        }
        ball(hub,F*.075f,U*.069f,R*.069f,gold,24);
    }
    void fuselage(){
        f.mesh(130,63,[&](float u,float v){
            float x=mix(-.698f,.357f,u),a=v*tau;
            float r=.024f+.146f*s(.018f,.864f,u)-.018f*s(.896f,1.f,u);
            V radial=U*cosf(a)+R*sinf(a);
            V pos=centre+F*x+radial*r;
            V col=red;
            if(abs(sinf(a))>.817f&&abs(cosf(a)-.128f*sinf(u*tau))<.133f)col=cream;
            if(x>.267f&&x<.302f)col=cream;
            if(x>.319f)col=ink;
            if(x<-.589f&&x>-.643f)col=cream;
            V N=norm(radial-F*(.226f*bell((u-.429f)*3.416f)));
            return RayVertex{pos,paint(pos,N,col,.46f)};
        });
        wing(-.121f,.114f,.619f,.166f,.024f);
        wing(.273f,.161f,.68f,.182f,.028f);
        wing(.009f,-.552f,.263f,.124f,.019f);
        V tail=body(-.568f,.105f,0);
        ball(tail,F*.141f,U*.172f,R*.026f,red,18);
        ball(tail+U*.035f,F*.145f,U*.034f,R*.027f,cream,14);
        ball(body(-.079f,.136f,0),F*.179f,U*.108f,R*.101f,V(.024f,.19f,.303f),21,1.15f);
        for(int j=0;j<3;j++){
            float k=(j-1)*.098f;
            f.tube(38,8,[&](float v){
                float a=v*pi;
                float scale=sqrtf(1-sq(k/.179f));
                return std::pair{body(-.079f+k,.138f+.111f*sinf(a)*scale,cosf(a)*.103f*scale),.007f};
            },[&](V p,V n,float,float){return paint(p,n,cream);},F);
        }
        for(int side:{-1,1}){
            for(int j:{-1,1}){
                V start=body(.116f+j*.089f,-.123f,side*.497f);
                V end=body(.173f+j*.091f,.283f,side*.599f);
                stick(start,end,.013f,ink);
                stick(body(.128f+j*.08f,.116f,side*.094f),body(.192f+j*.085f,.264f,side*.168f),.011f,ink);
                stick(start,body(.168f-j*.099f,.279f,side*.593f),.0034f,cream);
            }
            V axle=body(.21f,-.298f,side*.172f);
            stick(body(.28f,-.085f,side*.07f),axle,.011f,ink);
            stick(body(-.073f,-.077f,side*.059f),axle,.012f,ink);
            ball(axle,F*.087f,U*.087f,R*.034f,ink,16);
            ball(axle+R*(side*.028f),F*.051f,U*.051f,R*.013f,cream,14);
            ball(axle+R*(side*.041f),F*.032f,U*.032f,R*.007f,red,11);
        }
        engine();
        V a=body(-.685f,0,0),b=a-F*.471f;
        V c={-1.051f,-.717f,1.281f},d={-2.934f,.406f,3.016f};
        for(int j=0;j<2;j++){
            f.tube(71,9,[&](float v){
                V p=cubic(a,b,c,d,v)+U*(mix(.014f,.109f,v)*(2*j-1));
                return std::pair{p,.007f+.026f*v};
            },[&](V p,V n,float u,float){return mix(cream,V(.631f,.873f,.978f),u);},Y);
        }
    }
    void hoop(){
        V c={-.209f,.004f,.273f};
        f.mesh(241,36,[&](float u,float v){
            V outward=X*cosf(tau*u)+Y*sinf(tau*u);
            V n=outward*cosf(v*tau)+Z*sinf(v*tau);
            V p=c+outward*.836f+n*.056f;
            V col=gold;
            if(abs(sinf(6.f*tau*u))<.175f)col=cream;
            if(cosf(v*tau)<-.675f)col*=.73f;
            return RayVertex{p,paint(p,n,col,.625f)};
        });
    }
    void clouds(){
        for(int i=0;i<17;i++){
            unsigned base=75683u*i+59;
            V p={(i%2?1.f:-1.f)*(.914f+2.283f*rnd(base)),(i%3==0?.723f:-.583f)+.866f*(rnd(base+112)-.5f),.843f+2.435f*rnd(base+57)};
            for(int j=0;j<7;j++){
                V c=p+V(.186f*(j-3),.131f*rnd(base+j+1),.376f*rnd(base+j+2));
                float r=.164f+.217f*rnd(base+j+34);
                ball(c,X*r,Y*(r*.726f),Z*r,V(1.053f,1.183f,1.332f),11,.014f);
            }
        }
        for(int i=0;i<4;i++){
            float x=(i&1?1.f:-1.f)*(1.278f+(i/2)*.348f);
            V c={x,-.973f,-.144f-.058f*i};
            for(int j=0;j<6;j++){
                float r=.169f+.084f*wave(i*3+j*1.342f);
                ball(c+V(.142f*(j-3),.083f*wave(j*7.f),.057f*j),X*r,Y*r,Z*r,white,13,.063f);
            }
        }
    }
    void strip(float x,float y,float a,float b,V colour){
        V p={x,y,-.002f};
        f.quad({p-X*a-Y*b,colour},{p-X*a+Y*b,colour},{p+X*a+Y*b,colour},{p+X*a-Y*b,colour});
    }
    void border(){
        for(int i:{-1,1}){
            strip(i*1.609f,0,.158f,1.047f,cream);
            strip(0,i*.977f,1.77f,.069f,cream);
            strip(i*1.433f,0,.008f,.91f,gold);
            strip(0,i*.887f,1.441f,.009f,gold);
        }
    }
    void draw(float width){
        auto& cam=f.cam;
        cam.eye=eye;cam.fw=Z;cam.rt=X;cam.up=Y;
        float pp=f.W/width;
        cam.fx=-eye.z*pp;cam.cx=f.W*.5f+eye.x*pp;cam.cy=f.H*.5f-eye.y*pp;
        f.sky([&](V d,int,int){
            return mix(V(.153f,.734f,.937f),V(.044f,.261f,.721f),s(-.181f,.204f,d.y));
        });
        clouds();hoop();fuselage();border();f.read();
    }
};
