#pragma once
#include "loom.hpp"
namespace pottery {
constexpr V clay=rgb(0xe47b43),apricot=rgb(0xffba62),smoke=rgb(0x201b1d),slip=rgb(0xeee0bb),dust=rgb(0xb6aa9e),adobe=rgb(0xb25532),oak=rgb(0x723821);
struct Pose {
    float t,heat,shake,hiccup,empty,spit,down,blink;
    Frame perch,head,jaw,beak;
    Pose(float t):t(t){
        heat=S(2,27,t);
        shake=window(18,36,52,72,t)*sn(.593f*t);
        hiccup=g(t,16,5)+.79f*g(t,49,4)+1.12f*g(t,74,6);
        empty=S(78,89,t);spit=g(t,84,4.2f);down=S(96,128,t);
        blink=.94f*max({g(t,17,2.3f),g(t,36,2.1f),g(t,50,2.6f),g(t,83,5),g(t,121,2.11f)});
        perch=pose({-1.198f,.207f,0},-.112f+.121f*shake+.174f*down,.026f*shake,.077f*shake+.064f*hiccup-.136f*spit-.087f*down);
        V skull{.562f+.081f*shake+.14f*spit+.086f*down,2.042f+.064f*sn(.134f*t)+.178f*hiccup-.241f*spit-.174f*down,0};
        head=perch.child(pose(skull,-.137f-.157f*shake-.143f*down-.156f*S(123,142,t),0,.138f*shake+.135f*hiccup-.117f*spit-.226f*down));
        V hinge{.077f,-.072f,.008f};
        jaw=head.child(pose(hinge,0,0,-.241f*spit-.037f*hiccup));
        beak=head.child(pose(hinge,0,0,.381f*spit+.053f*hiccup+.032f*empty+.064f*g(t,113,2)));
    }
    V pouch(float u,float v,float d=0)const{
        float a=pi*v;
        float bulge=powf(pos(sn(u*pi)),.633f),full=1-empty;
        float r=.086f*(1-u)+(.261f+.284f*full)*bulge;
        float neck=.038f*sn(2*pi*u);
        float belly=.151f+(.291f+.654f*full)*bulge*(1+.219f*u);
        float h=-.058f-.014f*u+.079f*power8(u)+neck;
        V p={.042f+1.902f*u,h-belly*sn(a)-d*sn(a),-(r+d)*cs(a)};
        return jaw(p);
    }
    V wing(float x,float y,float d=0)const{
        float a=1-sq(x)-sq(y);
        V p={-.057f+1.113f*x,.878f+.679f*y-.091f*x-.131f*y*x,.543f+.382f*sqrt(pos(a))+d};
        p.x-=.15f*sq(y);p.z*=1-.218f*sq(x);
        return perch(p);
    }
};
struct Kiln {
    Stage&s;float t;Pose bird;
    Kiln(Stage&s):s(s),t(s.t),bird(t){}
    // Reserve strips and dry crust share exactly the same mapping. Freeze the
    // coordinates at the release of each shard so a second shake cannot drag it.
    template<class Map> void reserve(int n,int m,int seed,float start,Map fn){
        s.grid(5*n,4*m,SEAM,[&](float u,float v){return Point(fn(bird,u,v,.004f),clay,u*4,v);});
        for(int i=0;i<n;i++)for(int j=0;j<m;j++){
            int ix=seed+31*i+349*j;
            auto uv=[&](int x,int y){
                float dx=(x==0||x==n)?0:.255f*randpm(x,y,seed);
                float dy=(y==0||y==m)?0:.244f*randpm(x,y,seed+7);
                return V((x+dx)/n,(y+dy)/m);
            };
            V a=uv(i,j),b=uv(i+1,j),c=uv(i+1,j+1),d=uv(i,j+1);
            auto shard=[&](V u,V v,V w,int id){
                float release=start+8.11f*u.x+2.12f*v.y+9.63f*noise((i+j)%3?ix:id);
                float age=pos(t-release);
                Pose frozen(min(t,release));
                auto world=[&](V p){return fn(frozen,p.x,p.y,.029f);};
                V A=world(u),B=world(v),C=world(w);
                V centre=(A+B+C)/3;
                float r=max({len(A-centre),len(B-centre),len(C-centre)});
                float velocity=.024f+.067f*noise(id,4);
                float land=(velocity+sqrt(sq(velocity)+.022f*pos(centre.y-r*.24f)))/.011f;
                float f=min(age,land),bounce=pos(age-land);
                float fall=sn(pi*lin(0,5.6f,bounce));
                V delta={.06f*randpm(id,9)*f,velocity*f-.0055f*f*f+.094f*fall,(.019f+.075f*noise(id,12))*f};
                float lift=g(age,1.1f,2)*S(0,2,age);
                delta.z+=.045f*lift;
                auto transform=[&](V p){
                    V q=p-centre;
                    float curl=f*.196f*randpm(id,7);
                    q=roll(pitch(yaw(q,curl),.257f*f*randpm(id,11)),curl*.917f);
                    q=mix(q,V(q.x+q.y*.02f,.052f*q.y,q.z+.731f*q.y),S(land-2.4f,land+4.5f,age));
                    return centre+q+delta;
                };
                A=transform(A);B=transform(B);C=transform(C);
                V tint=dust*(.803f+.176f*noise(id,3));
                V normal=unit(cross(B-A,C-A));if(normal.z<0)normal=-normal;
                V skin=normal*.0095f;
                s.face(A,B,C,tint,PAPER);
                if(age>0){
                    s.face(A-skin,C-skin,B-skin,tint*.652f,PAPER);
                    s.quad(A,B,B-skin,A-skin,tint*.681f,PAPER);
                    s.quad(C,A,A-skin,C-skin,tint*.681f,PAPER);
                    s.quad(B,C,C-skin,B-skin,tint*.681f,PAPER);
                }
            };
            if((i+j)&1){shard(a,b,c,ix);shard(a,c,d,ix+11);}
            else {shard(a,b,d,ix);shard(b,c,d,ix+11);}
        }
    }
    void wing(){
        s.grid(86,30,WOOD,[&](float u,float v){
            float r=sn(v*1.57065f),a=tau*u;
            return Point(bird.wing(r*cs(a),r*sn(a)),smoke,r*cs(a),r*sn(a));
        },true);
        // An open spiral and three long tapered flame-like reserves.
        reserve(37,2,57,25,[&](const Pose&p,float u,float v,float d){
            float a=-1.453f+tau*1.327f*u;
            float r=.031f+.822f*u+(.057f+.103f*sn(pi*u))*(2*v-1)*sqrt(pos(sn(pi*u)));
            return p.wing(.211f+r*cs(a)*.721f,-.056f+r*sn(a)*.967f,d);
        });
        for(int k=0;k<3;k++)reserve(12,2,624+k*38,34+3*k,[&,k](const Pose&p,float u,float v,float d){
            float x=-.201f-.089f*k-u*(.604f-.099f*k);
            float y=-.669f+.322f*k+u*(.398f+.027f*k)+.142f*sn(u*pi)+(.087f+.014f*k)*(2*v-1)*powf(pos(sn(pi*u)),.616f);
            return p.wing(x,y,d);
        });
        reserve(12,2,879,33,[&](const Pose&p,float u,float v,float d){
            return p.wing(-.124f+.168f*v*cs(tau*u),.518f+.212f*v*sn(tau*u),d);
        });
    }
    void foot(float e){
        V root{-1.178f+.224f*e,.309f,.362f*e};
        for(int j=-1;j<=1;j++){
            V end=root+V(.441f-.069f*abs(j),-.233f,j*.192f);
            s.tube(15,10,WOOD,clay,[&](float u){return quadbez(root,root+V(.129f,-.314f,j*.171f),end,u);},
                [&](float u){return .147f-.049f*u-.091f*power8(u);});
        }
    }
    void body(){
        for(float e:{-1.f,1.f})foot(e);
        {Local bowl(s,bird.perch);
            s.grid(64,37,WOOD,[&](float u,float v){
                float a=tau*u,b=pi*(v-.5f);
                float r=cs(b)*(1-.144f*sn(b))*(1+.012f*sn(5*a+4*v));
                return Point({-.136f+1.117f*r*sn(a),.884f+.896f*sn(b),.813f*r*cs(a)},smoke,u*5,v*3);
            },true);
            for(int j=-1;j<=1;j++){
                s.egg({-1.071f,1.116f,j*.154f},{.562f,.214f,.177f},j?smoke:clay,WOOD,24,13,pose({},.223f*j,0,-.393f-.089f*j));
            }
        }
        V seat=bird.perch(.29f,.787f),head=bird.head(0,0);
        s.grid(48,33,LINEN,[&](float u,float v){
            float a=tau*u;
            V c=cubic(seat,seat+V(.296f,.374f),head+V(-.273f,-.667f),head,v);
            float r=.399f+.203f*sq(1-v)-.086f*sn(pi*v);
            return Point(c+V(.873f*r*sn(a),0,r*cs(a)),clay,u,v);
        },true);
        wing();
    }
    void bill(){
        s.grid(64,43,WOOD,[&](float u,float v){return Point(bird.pouch(u,v),smoke,u*5,v*3);});
        for(float edge:{0.f,1.f})s.tube(44,11,SEAM,clay,[&](float u){return bird.pouch(u,edge);},.039f);
        s.grid(51,18,WOOD,[&](float u,float v){return Point(mix(bird.pouch(u,0),bird.pouch(u,1),v)-Y*(.014f+.095f*sn(pi*v)),smoke,u,v);});
        // Reserve a long wave on the inflated lower bill.
        for(int i=0;i<4;i++)reserve(17,2,166*i+2,22+i*5,[&,i](const Pose&p,float u,float v,float d){
            float x=.043f+.921f*u;
            float y=.895f-.112f*i-.079f*sn(tau*u+.519f*i)+.029f*(2*v-1)*sqrt(pos(sn(pi*u)));
            if(i==3)y+=.016f*sin(2*pi*u);
            return p.pouch(x,y,d);
        });
        {Local top(s,bird.beak);
            s.grid(53,25,ROOF,[&](float u,float v){
                float a=tau*v,w=.124f*(1-u)+(.464f-.202f*bird.empty)*powf(pos(sn(pi*u)),.617f);
                float height=.061f+.184f*sn(pi*u)+.067f*sq(1-u);
                V p={.02f+1.972f*u,.031f+.073f*sn(pi*u)+height*sn(a)-.081f*power8(u),w*cs(a)};
                return Point(p,clay,u,v);
            },false,true);
            s.tube(16,10,WOOD,smoke,[&](float u){return quadbez(V(1.86f,.079f),V(2.09f,-.047f),V(1.927f,-.217f),u);},[&](float u){return .064f*(1-u)+.019f;});
            for(float e:{-1.f,1.f})
                s.egg({.521f,.263f,(.214f-.102f*bird.empty)*e},{.091f,.019f,.047f},smoke,WOOD,16,9,pose({},.141f*e,.773f*e,.076f));
        }
    }
    void face(){
        Local c(s,bird.head);
        s.egg({},{.57f,.552f,.477f},smoke,WOOD,56,30);
        for(float e:{-1.f,1.f}){
            Local eye(s,pose({.207f,.191f,.351f*e},e>0?.342f:pi-.342f));
            float b=1-bird.blink;
            s.egg({},{.237f,.257f,.108f},clay,SEAM,24,18);
            s.egg({0,0,.072f},{.195f,.193f*b,.093f},slip,EYE,23,16);
            float dx=.055f+.026f*S(78,96,t)-.081f*S(127,137,t);
            float dy=.016f-.066f*(1-bird.hiccup)-.013f*bird.down;
            s.egg({dx*e,dy*b,.149f},{.079f,.098f*b,.061f},smoke,EYE,22,15);
            if(b>.23f)s.egg({dx*e-.014f,(dy+.037f)*b,.206f},{.019f,.021f*b,.013f},slip,GLINT,10,7);
            s.tube(13,8,SEAM,apricot,[&](float u){return V((u-.5f)*.358f,.266f+.053f*sn(pi*u)+.064f*bird.hiccup-.102f*bird.down*u,.029f);},[&](float u){return .033f*sn(pi*u);});
        }
        for(int j=-1;j<=1;j++){
            V root{-.142f,.438f,.117f*j};
            s.tube(17,11,WOOD,j?smoke:clay,[&](float u){return root+V(-.336f*u,.227f*sn(u*2.31f)-.091f*u+.114f*u*bird.shake,.07f*u*j);},[&](float u){return .107f*powf(pos(1-u),.53f);});
        }
    }
    void dish(){
        V center{2.007f,.137f,.026f};
        s.grid(78,26,RIB,[&](float u,float v){
            float r=.003f+.969f*v;
            return Point(center+V(sn(u*tau)*r,.174f*power4(v),cs(u*tau)*r),apricot,u,v);
        },true);
        s.grid(70,14,WOOD,[&](float u,float v){
            float r=.384f+.579f*v;
            return Point(center+V(sn(u*tau)*r,-.122f+.295f*sq(v),cs(u*tau)*r),adobe,u,v);
        },true);
        s.tube(70,9,WOOD,smoke,[&](float u){return center+V(sn(tau*u)*.969f,.174f,cs(tau*u)*.969f);},.036f,Y);
    }
    void fish(){
        if(t<75)return;
        float fly=lin(83,105,t),age=pos(t-105),flip=g(t,121,3.2f);
        Pose release(83);
        float entry=lin(75,83,t);
        V a=t<83?bird.jaw(.47f+1.211f*entry,-.541f+.607f*entry):release.jaw(1.681f,.066f);
        V p=mix(a,V(2.144f,.363f,.014f),fly);
        p.x+=.257f*sn(pi*fly);
        p.y+=2.584f*fly*(1-fly)+(.344f*abs(sn(age*.369f))*expf(-.133f*age))+.176f*flip;
        p.z+=.214f*sn(pi*fly);
        float tumble=-.139f+tau*smooth(fly)+.38f*sin(age*.468f)*expf(-.126f*age)+.653f*flip;
        Local body(s,pose(p,-.185f*sn(pi*fly),0,tumble));
        float wag=sn(.598f*t)*(1-.592f*S(116,136,t));
        auto curve=[&](float u){return V(-.333f+.719f*u,.046f*sn(pi*u)+.079f*wag*sq(1-u),.032f*wag*sq(1-u));};
        s.grid(37,28,FRUIT,[&](float u,float v){
            float a=tau*v,r=.221f*powf(pos(sn(pi*u)),.526f)*(.71f+.54f*u);
            return Point(curve(u)+V(0,r*sn(a),r*.829f*cs(a)),smoke,u,v);
        },false,true);
        for(float e:{-1.f,1.f}){
            V eye=curve(.767f)+V(.008f,.039f,.122f*e);
            s.egg(eye,{.072f,.076f,.046f},slip,EYE,16,11);
            s.egg(eye+V(.024f,.012f,.037f*e),{.036f,.039f,.019f},smoke,EYE,14,8);
            s.tube(14,10,WOOD,smoke,[&](float u){return curve(.09f)+V(-.301f*u,.241f*e*sq(u)+.132f*wag*u,.032f*sn(u*pi));},[&](float u){return .033f+.064f*sn(pi*u)-.028f*u;});
        }
        s.egg({.354f,.019f,0},{.049f,.025f,.071f},clay,WOOD,12,6);
    }
    void studio(){
        for(float e:{-1.f,1.f}){
            float opening=1.392f+4.14f*S(-2,18,t);
            s.box({opening*e+.656f,-.03f,2.13f},{.931f,5,.236f},oak,ARCH);
            s.box({(opening-.935f)*e+.656f,.531f,2.07f},{.037f,4,.243f},adobe,ARCH);
        }
        s.box({0,-.297f,0},{9,.296f,5},rgb(0xb9653b),WALL);
        s.box({-.21f,1.966f,-3.551f},{10,4,.206f},rgb(0x96452e),WALL);
        for(int i=-4;i<6;i++){
            V p={i*1.971f,-.037f,-2.754f};
            float h=.82f+1.244f*noise(i);
            s.grid(32,23,ARCH,[&](float u,float v){
                float a=tau*u,r=.298f+.349f*sn(pi*v)+.126f*sn(2*pi*v)+.122f*power8(v);
                return Point(p+V(sn(a)*r,h*v,cs(a)*r),i&1?smoke:clay,u,v);
            },true);
            s.tube(30,6,ARCH,adobe,[&](float u){return p+V(.422f*sn(tau*u),h,.422f*cs(tau*u));},.049f,Y);
        }
        for(int k=0;k<17;k++){
            float a=pi*(k+.5f)/17;
            Local lintel(s,pose({.12f+3.839f*cs(a),.113f+3.931f*sn(a),-1.564f},0,0,a));
            s.box({},{.552f,.385f,.441f},mix(adobe,oak,.328f*noise(k)),ARCH);
        }
        for(int j=-4;j<4;j++){
            V p{1.26f*j,3.042f,-3.192f};
            s.box(p,{.431f,.681f,.076f},rgb(0xffbb62),LAMP);
            s.box(p+Z*.076f,{.449f,.051f,.058f},adobe,ARCH);
        }
    }
};
void run(Stage&s){
    Kiln k(s);float t=s.t;
    float reveal=S(-7,32,t),pull=S(30,74,t),track=S(71,105,t),peer=S(103,146,t);
    V focus={.344f-1.056f*reveal+.441f*pull+.824f*track-.572f*peer,1.686f-.312f*reveal+.036f*pull-.194f*track-.036f*peer+.273f*g(t,15,8),.383f+.063f*reveal-.239f*pull};
    V eye=focus+V(1.788f-2.961f*reveal+2.868f*pull+.168f*peer,.971f-1.221f*reveal+1.43f*pull+.491f*track,3.371f+1.896f*reveal+1.365f*pull-1.137f*track+.242f*peer);
    s.cam=View(s.W,s.H,eye,focus,.968f-.056f*pull+.041f*track,roll(Y,-.132f+.192f*reveal-.092f*track));
    V lamp{-2.991f+5.239f*S(2,111,t),5.95f,5.143f};
    s.shadows(1336,lamp,focus,1.042f);
    k.studio();k.body();k.face();k.bill();k.dish();k.fish();
    s.develop([&](Surface p,int x,int y){
        auto [a,n,c,v,u,w,m]=p;
        if(m==DUST)return rgb(0x6a2c27);
        if(m==GLINT)return V(359,313,261);
        if(m==LAMP)return V(351,223,137);
        float raw=tex(u*78,w*85,7),fine=tex(u*227,w*209,6);
        V l=unit(lamp-a);
        float tone=pos(dot(l,n)),sh=s.visibility(a,.012f),key=.26f+.74f*S(-4,23,t);
        if(m==WALL||m==ARCH){
            float light=S(.016f,.133f,a.y+2.792f);
            if(a.z<-.6f)light*=.471f;
            float band=S(-.26f,.041f,a.x-1.137f*a.z-.51f*a.y+3.713f);
            V surface=c*(.481f+(.748f+.066f*tex(a.x*8,a.z*5))*band*key*tone*sh);
            if(m==ARCH)surface=mix(surface,rgb(0x87301e),.287f);
            return surface*(.981f+.101f*tex(a.x*115+a.y*43,a.z*119)+.086f*tex(a.x*12,a.y*12+a.z*16))*light;
        }
        if(m==PAPER)return c*(V(.556f,.492f,.438f)+key*sh*tone*V(.621f,.651f,.721f))*(.974f+.156f*raw+.086f*fine);
        if(m==RIB){
            if(abs(w-.836f)<.029f||abs(w-.663f)<.021f)c=smoke;
            if(abs(w-.73f)<.028f&&abs(saw(u*21))<.152f)c=adobe;
        }
        if(m==ROOF){
            if(u>.853f||u<.19f||abs(u-.764f)<.018f||abs(u-.248f)<.013f)c=smoke;
        }
        if(m==FRUIT){
            if(abs(u-.321f-.052f*sn(tau*w))<.024f||abs(u-.456f-.063f*sn(tau*w))<.023f)c=clay;
        }
        if(m==LINEN){
            if(w<.185f||w>.789f||abs(w-.413f-.049f*sn(6*pi*u))<.064f)c=smoke;
        }
        if(s.control&&(m==SEAM||m==ROOF||m==FRUIT||m==LINEN))c=smoke;
        float r=tex(8*u,8*w,3);
        n=unit(n+V(.008f*raw,.006f*fine,.007f*r));
        V h=unit(v+l),ref=refl(-v,n);
        float dotH=pos(dot(h,n));
        float shaft=band(ref.x+.471f-.671f*sn(t*.029f)-.18f*ref.y,.051f,.297f)*S(-.321f,.536f,ref.z);
        float shine=.413f*shaft+.366f*power16(dotH)+.441f*power16(power4(dotH));
        float rim=power4(1-pos(dot(n,v)));
        V base=c*(V(.544f,.452f,.471f)+V(.659f,.692f,.672f)*key*sh*tone+V(.071f,.082f,.116f)*n.y);
        float scratch=tex(9*u+.081f*raw,186*w,71);
        base*=1+.046f*r+.044f*raw+.031f*fine+.024f*scratch;
        base+=V(168,125,101)*(shine*(.17f+.83f*sh)*key)+V(133,103,91)*rim;
        base+=V(74,111,136)*(.338f*band(ref.x-.726f,.039f,.203f)*S(-.372f,.241f,ref.z));
        return base;
    });
    s.finish(len(eye-focus),8.311f,.113f,.214f,2.6f,.164f);
}
}
