#pragma once
#include "valley.hpp"
struct Botanical:Valley{
    float growth=s(.45f,3.796f,t);
    float open=s(1.199f,4.897f,t);
    float turn=-.241f+.592f*s(.241f,5.937f,t);
    V stem(float u){
        return centre+rot(V(-.026f+.051f*sinf(pi*u*1.89f+t*.438f),-.523f+u*(.357f+.168f*growth),.061f*u),Y,turn);
    }
    V leaf(float u,float v,int side){
        float release=s(.26f+(side==1?.546f:0),4.425f,t);
        float high=side==1?.626f:.874f;
        V root=stem(side==1?.744f:.979f);
        V direction=V(side*(.349f+.547f*release),high+.237f*(1.f-release),.039f+.126f*side);
        float length=.624f+.388f*growth;
        direction=norm(direction)*length*(side==1?1.053f:1.068f);
        V sideway=norm(V(-side*direction.y,abs(direction.x),-.117f));
        float shape=powf(max(0.f,sinf(pi*u)),.728f)*(1.f+.209f*sinf(tau*u));
        float spread=shape*length*(side==1?.316f:.343f);
        float twist=.291f*sinf(t*1.62f+side+u*2.73f)+.811f*(1.f-release);
        V sideaxis=rot(sideway,norm(direction),twist);
        V centreline=direction*u+Y*(.151f*sinf(pi*u)*length)+Z*(.129f*sinf(pi*u));
        V buckle=Z*(.127f*abs(v)*shape-.069f*v*v*shape)+Y*(.009f*v*sinf(32.f*u+2.614f*v));
        return root+rot(centreline+sideaxis*(v*spread)+buckle,Y,turn);
    }
    void blade(Film& f,int side){
        f.mesh(102,54,[&](float u,float v){
            v=2*v-1;
            V p=leaf(u,v,side);
            V du=leaf(min(1.f,u+.005f),v,side)-leaf(max(0.f,u-.005f),v,side);
            V dv=leaf(u,v+.018f,side)-leaf(u,v-.018f,side);
            V n=norm(cross(du,dv));
            V eye=norm(f.cam.eye-p);
            if(dot(n,eye)<0)n=-n;
            float a=sat(.5f-.349f*v+.121f*sinf(u*3.41f+side));
            V dark=side<0?V(.067f,.58f,.019f):V(.039f,.527f,.049f);
            V light=side<0?V(.825f,1.017f,.058f):V(.688f,1.019f,.036f);
            V col=mix(light,dark,a);
            float band=1.f-.061f*sinf(54.781f*(u-.163f*abs(v)));
            col*=band*(.666f+.43f*sat(.433f+dot(n,key)));
            col+=V(.724f,.954f,.329f)*(.426f*s(.886f,.996f,abs(v)));
            col+=V(.881f,1.082f,.593f)*(.216f*powf(sat(dot(n,norm(eye+key))),16.f));
            return RayVertex{p,col};
        });
        auto vein=[&](V p,V n,float,float){return V(.721f,.976f,.237f)*(.773f+.22f*sat(dot(n,key)));};
        f.tube(72,8,[&](float u){
            return std::pair{leaf(u,0,side)-Z*.005f,.0141f*(1.f-.951f*u)};
        },vein);
        for(int j=0;j<8;j++)for(int k:{-1,1}){
            float base=.059f+j*.098f;
            f.tube(21,6,[&](float u){
                float v=u*k*.93f;
                float x=base+.189f*u-.044f*sinf(pi*u);
                return std::pair{leaf(x,v,side)-Z*.003f,.0053f*(1.f-.783f*u)};
            },vein);
        }
    }
    void flower(Film& f,float x,float z,float size,int seed){
        float y=-.632f+.204f*sqrtf(sat(1-sq(x/.795f)-sq(z/.76f)));
        V p=centre+V(x,y,z);
        float h=size*(1.622f+.267f*sinf(t*2+seed));
        V c=p+V(.023f*sinf(t*2+seed),h,0);
        f.tube(4,7,[&](float u){return std::pair{mix(p,c,u),.007f};},[&](V,V,float,float){return V(.174f,.582f,.06f);});
        V front=norm(V(.247f*cosf(seed+t),.509f,-1)),side=norm(cross(front,Y)),up=cross(side,front);
        for(int k=0;k<9;k++){
            float a=tau*k/9.f+seed;
            V u=side*cosf(a)+up*sinf(a),v=cross(u,front);
            f.ellipsoid(c+u*(size*.66f),u*(size*.504f),v*(size*.198f),front*(size*.101f),7,
                [&](V q,V n){return coast(f,q,n,white*1.153f);});
        }
        f.ellipsoid(c+front*.009f,side*size*.357f,up*size*.357f,front*size*.227f,9,
            [&](V q,V n){return coast(f,q,n,V(1.197f,.836f,.068f));});
    }
    void garden(Film& f){
        V turf=centre-Y*.632f;
        f.ellipsoid(turf,X*.789f,Y*.205f,Z*.749f,94,[&](V p,V n){
            V c=mix(V(.027f,.484f,.131f),V(.698f,.94f,.041f),s(-.531f,.894f,n.y));
            return c*(.713f+.298f*sat(dot(n,key)))*(.738f+.334f*n2(p.x*43.f,p.z*61.f));
        });
        for(int i=0;i<761;i++){
            unsigned seed=731u*i+9173u;
            float r=.971f*sqrtf(rnd(seed+21)),a=tau*rnd(seed);
            V p=turf+V(r*.791f*cosf(a),.203f*sqrtf(1-r*r),r*.751f*sinf(a));
            float h=.026f+.068f*rnd(seed+45);
            V q=p+V(.016f*sinf(6*a+2*t),h,.013f*cosf(a));
            V c=mix(V(.124f,.589f,.033f),V(.651f,.919f,.051f),rnd(seed+3));
            f.face({p-X*.012f,c*.639f},{p+X*.012f,c*.832f},{q,c*1.311f});
        }
        f.tube(40,14,[&](float u){return std::pair{stem(u),.036f-.017f*u};},
            [&](V p,V n,float,float){return coast(f,p,n,V(.486f,.837f,.056f));});
        blade(f,-1);blade(f,1);
        flower(f,-.452f,-.246f,.089f,1);
        flower(f,.417f,-.215f,.067f,4);
        flower(f,.559f,-.121f,.091f,6);
    }
};
