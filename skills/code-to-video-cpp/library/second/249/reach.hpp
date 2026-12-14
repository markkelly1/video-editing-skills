#pragma once
#include "shapes.hpp"
namespace harbour {
// Distant bank. Vary foliage scale, the spacing of the trunks and the ellipses
// of the crowns. Break the silhouettes against the sun.
void reach(Stage&s){
    R r{680};
    s.grid(42,24,SKY,[&](float u,float v){
        return Point({(u-.5f)*100,58*v-21,-54},ivory,u,v);
    });
    for(int i=0;i<36;i++){
        float x=-34.f+1.9f*i;
        float h=r(1.8f,4.4f)+1.6f*sn(3.4f+x*.35f);
        if(abs(x)<9.f)h*=.16f;
        orb(s,{x,0,-36+r(-3,1)},{r(2,4),h,r(1,3)},mix(rgb(0xbcb9c1),rgb(0x7cb7ad),r()),BANK,10);
    }
    box(s,{0,.124f,-22.5f},{25,.289f,1.1f},rgb(0xb38d83),BANK);
    for(int i=-11;i<=11;i++){
        float x=i*1.9f,z=-25+r(-2,1.2f);
        float w=r(1,1.6f),h=r(1.2f,2.7f);
        if(abs(x)<5.3f)continue;
        V cream=mix(rgb(0xffdd9e),rgb(0xf3ade4),r(0,.42f));
        box(s,{x,h*.5f,z},{w,h*.5f,.96f},cream,BANK);
        for(int sign:{-1,1})box(s,{x,h+.211f,z+sign*.54f},{w+.144f,.082f,.743f},
            i%2?rgb(0x9a676a):rgb(0xc6684a),ROOF,pose({},0,sign*.55f));
        for(float dx:{-.55f,0.f,.55f}){
            box(s,{x+w*dx,h-.481f,z+.976f},{.132f,.228f,.03f},rgb(0x5e7388),ROOF);
        }
        if(i%3==1)box(s,{x+.35f,h+.5f,z},{.131f,.46f,.2f},ivory,BANK);
    }
    for(int i=0;i<29;i++){
        float x=(i-14)*.974f+r(-.43f,.43f);
        float z=r(-20,-16);
        float h=r(2.4f,6.67f),w=r(.42f,.942f);
        if(abs(x-.5f)<3.87f)h*=.095f;
        float swing=r(.21f,.51f);
        V c=mix(rgb(0x4d988b),rgb(0xa2ad63),r());
        s.stick({x,0,z},{x+.133f,h*.83f,z},.064f,rgb(0x5f616d),ROOF,6);
        for(int j=0;j<21;j++){
            float y=r(.147f,1.f);
            float rr=w*(1.15f-y*.61f);
            float dx=r(-.55f,.55f)*rr;
            V p={x+dx-.16f*y+.068f*y*y*sn(6*s.t+3*i),h*y,z+r(-.32f,.49f)};
            V k=mix(c,rgb(0xe8dc85),.12f+(.26f+.17f*y)*(.6f-dx));
            orb(s,p,{rr*r(.46f,.89f),h*r(.077f,.172f),.512f},k,POPLAR,8,pose({},0,.1f,swing*.24f));
        }
        orb(s,{x,.32f,z+.62f},{r(.45f,1.12f),r(.17f,.465f),.78f},c,POPLAR,9);
    }
    // One tiny cream sail running before the breeze through the centre opening.
    for(int j=0;j<2;j++){
        float h=j?1.075f:1.807f,x=(j?4.91f:.59f)+(j?.385f:1.774f)*s.t;
        Local boat(s,pose({x,.011f*sn(22*s.t+j),j?-14.1f:-12.3f},-.16f,0,.053f*sn(7*s.t+j)));
        s.grid(21,7,ROOF,[&](float u,float v){
            float a=2*u-1;return Point({.488f*h*a,.05f*h*(1+sq(a))-.184f*h*sn(pi*v)*(1-a*a),h*(v-.5f)*.29f*(1-a*a)},navy);
        });
        s.stick({0,0,0},Y*h,.009f*h,oxblood,ROOF,6);
        for(float a:{-1.f,1.f}){
            s.grid(8,12,SAIL,[&](float u,float v){
                float w=(a<0?.41f:.29f)*h*(1-v);
                return Point({a*(.014f*h+u*w),h*(.191f+v*(a>0?.611f:.78f)+.053f*u*(1-v)),sn(pi*u)*w*.286f},
                         a<0?rgb(0xfff9cb):rgb(0xffca7c),u,v);
            });
        }
        s.grid(6,2,FLAG,[&](float u,float v){
            return Point({-.19f*u*h,h*(1+.051f*(v-.5f)*(1-u)+.014f*sn(8*u-21*s.t)),0},scarlet);
        });
    }
}
V stone(float a,float rim,float z){return {cs(a)*(3.17f+rim),.291f+(1.649f+rim)*sn(a),z};}
void arch(Stage&s){
    float front=.2f,back=-1.03f;
    int N=23;
    constexpr V stoneList[]={rgb(0xb59a85),rgb(0xe5c9ac),rgb(0xc2aea2),rgb(0xc9ac86),
                 rgb(0xc4b295),rgb(0xbaa8a2),rgb(0xe0c297)};
    // Segmented ashlar with a skewback at the spring line, a vaulted soffit
    // receding in depth, and a proud keystone. Warm light from downstream left.
    s.grid(56,4,SOFFIT,[&](float u,float v){return Point(stone(pi*u,.016f,mix(back,front-.018f,v)),indigo,u,v);});
    for(int k=0;k<N;k++){
        float lo=pi*(k+.022f)/N,hi=pi*(k+.978f)/N;
        bool key=k==N/2;
        float rim=key?.477f:.366f;
        float z=front+(key?.056f:.013f*noise(k,21));
        V tint=key?ivory:stoneList[(3*k+k/3)%7];
        auto panel=[&](float u,float v,float e){return stone(mix(lo,hi,u),mix(key?-.059f:0.f,rim,v),mix(back,z,e));};
        s.grid(5,3,STONE,[&](float u,float v){return Point(panel(u,v,1),tint*(1-.064f*sq(v)),u,v);});
        for(float a:{0.f,1.f}){
            s.grid(2,4,STONE,[&](float u,float v){return Point(panel(a,u,v),tint*.7f);});
            s.grid(5,5,SOFFIT,[&](float u,float v){return Point(panel(u,a,v),tint*(.73f+.147f*v),u,v);});
        }
    }
    for(int k=0;k<N;k++){
        float lo=pi*k/N,hi=pi*(k+1)/N;
        s.grid(3,3,STONE,[&](float u,float v){
            V q=stone(mix(lo,hi,u),.337f,.153f);
            q.y=mix(q.y,2.69f,v);
            return Point(q,stoneList[(k+2)%7]);
        });
    }
    // backing masonry follows the extrados rather than blocking the opening
}
void bridge(Stage&s){
    arch(s);
    for(float sign:{-1.f,1.f}){
        box(s,{sign*4.22f,.95f,-.443f},{1.042f,1.27f,.638f},rgb(0xbdab97),STONE);
        box(s,{sign*3.68f,.291f,-.442f},{.579f,.067f,.745f},rgb(0xe3d1b2),STONE);
        box(s,{sign*3.67f,.021f,-.405f},{.583f,.199f,.647f},rgb(0x847376),SOFFIT);
    }
}

void ivy(Stage&s){
    R r{617};
    for(int side:{-1,1}){
        for(int i=0;i<41;i++){
            float a=r(.14f,1.32f);
            if(side<0)a=pi-a;
            float drop=r(.13f,.61f)*(1+.21f*sn(i*1.71f));
            V base=stone(a,r(.125f,.467f),r(.235f,.422f));
            float skew=r(-.13f,.126f);
            auto branch=[&](float u){
                return base+V(skew*u+.035f*sn(6*u+4*i)+sq(u)*.038f*sn(11*s.t+u*2+base.x),-u*drop,.073f*sn(u*7));
            };
            cord(s,branch,.009f,.002f,rgb(0x645542),IVY,9,5);
            for(int j=0;j<16;j++){
                float u=j/16.f,a=r(0,tau);
                V b=branch(u);
                V shift=orient(a,-r(.017f,.065f),r(.034f,.102f))*(1-.34f*u);
                V c=mix(rgb(0x125a50),rgb(0xa6b74a),r());
                s.grid(4,2,IVY,[&](float v,float w){
                    V p=b+shift*v+Y*(.023f*sn(v*pi))+orient(a+pi*.5f,-.014f*abs(2*w-1),.031f*(2*w-1)*sn(v*pi));
                    return Point(p,c*(1-.16f*w));
                });
            }
            if(i%4==0){
                for(int j=0;j<7;j++){
                    V b=branch(r(.14f,.49f));
                    orb(s,b+r.v(-.06f,.05f)+Z*.055f,{.041f,.048f,.041f},mix(rgb(0xf4556b),rgb(0xffbea0),r()),FLOWER,6);
                }
            }
        }
    }
}
void lilies(Stage&s){
    R r{126};
    for(int q=0;q<5;q++){
        V bed[]={{3.59f,0,1.06f},{-2.61f,0,2.04f},{2.18f,0,3.67f},{-1.17f,0,4.46f},{-2.84f,0,.13f}};
        for(int i=0;i<17;i++){
            V p=bed[q]+V(r(-.56f,.56f),r(.008f,.037f),r(-.491f,.491f));
            float a=r(0,tau),rad=r(.064f,.164f);
            p+=V(.017f*sn(11*s.t+a),.008f*cs(13*s.t+p.z*3),.02f*sn(7*s.t+p.x*3));
            V col=mix(rgb(0x216656),rgb(0xacc350),r());
            s.grid(14,3,LILY,[&](float u,float v){
                float f=.27f+u*5.74f;
                V q=orient(a+f,.021f*sq(v)*(.4f+.6f*cs(f*3)),rad*v*(1-.09f*cs(f)));
                return Point(p+q,mix(col*.75f,col,v));
            });
            if(i%6==0){
                for(int j=0;j<15;j++){
                    float phi=2.4f*j;
                    V petal=mix(rgb(0xf797b5),rgb(0xfffee3),r());
                    s.grid(5,3,FLOWER,[&](float u,float v){
                        float angle=phi+(v-.5f)*sn(pi*u);
                        return Point(p+orient(angle,.048f+.021f*u+.075f*u*u*(.45f+j/18.f),u*(.11f-.005f*j)),mix(rgb(0xfac464),petal,u));
                    });
                }
                orb(s,p+Y*.078f,{.027f,.021f,.027f},gold,FLOWER,9);
            }
        }
    }
}
}
