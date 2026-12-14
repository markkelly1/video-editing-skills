#pragma once
#include "palette.hpp"
namespace tailor{
// A compressed oval follows the bend of the forearm. Axial folds meet the
// gathered rings obliquely rather than radiating from a single point.
struct Seam{float h,r;};
inline float section(float u,std::initializer_list<Seam> a){
    auto last=*a.begin();for(auto v:a){
        if(u<=v.h)return v.h<=last.h?v.r:mix(last.r,v.r,lin(last.h,v.h,u));
        last=v;
    }
    return last.r;
}
inline void sleeve(Stage& s,V a,V b,float scale,V c,Material m,float folds=1,V front=Z,float flare=0,float theta=0){
    Frame f=poles(a,b-a,abs(dot(unit(b-a),front))>.98f?X:front);float L=len(b-a);
    s.grid(48,32,m,[&](float u,float v){
        float t=tau*u,ax=t+.32f*sn(4*v+t)+theta;
        float q=sn(9*ax+.36f*sn(11*v)+2*v)+.48f*sn(16*ax-3.3f*v)+.64f*cs(27*v+sn(t*3)*2+2*t)+.36f*sn(37*v-2*t);
        float h=section(v,{{0,.08f},{.05f,.82f},{.18f,1.01f},{.47f,.92f},{.75f,.75f},{.9f,.71f},{.96f,.57f},{1,.04f}})+flare*S(.36f,.91f,v)*(1-S(.9f,1,v));
        float r=scale*h*(1+q*.077f*folds+.04f*sn(3*t));
        V p=f(sn(t)*r,L*v+folds*(sn(4*t)*5+6*sn(t*2-15*v))*sn(pi*v),cs(t)*r*.92f);
        return Point(p,c*(1+q*.036f*folds),u*tau*scale,v*L);
    },true);
}
inline void ring(Stage& s,V p,V along,float r,float depth,V c,Material m=GOLD,int n=44,V front=Z,float flat=1){
    Frame f=poles(p,along,abs(dot(unit(along),front))>.985f?X:front);
    s.tube(n,6,m,c,[&](float u){return f(sn(tau*u)*r,0,cs(tau*u)*r*flat);},depth,unit(along));
}
inline void band(Stage& s,V a,V b,float r,V c,V edge,Material m=CLOTH){
    Frame f=poles(a,b-a,abs(dot(unit(b-a),Z))>.985f?X:Z);
    float h=len(b-a);
    turn(s,a,{{0,1},{0,r*.94f},{.16f*h,r},{.8f*h,r*1.03f},{h,.98f*r},{h,1}},c,m,28,f);
    for(float v:{.1f,.88f})ring(s,mix(a,b,v),b-a,r*1.02f,.045f*r,edge,GOLD,32);
}
inline void torso(Stage& s,Frame f,float height,float width,float scale,V c,V edge,float skirt,float deep=.65f,Material m=CLOTH){
    Local space(s,f);
    auto form=[&](float a,float v){
        float chest=section(v,{{0,.9f+skirt},{.19f,.86f+skirt*.42f},{.37f,.77f},{.6f,.94f},{.79f,1.03f},{.87f,1.01f},{.94f,.84f},{1,.31f}});
        float q=sn(15*a+sn(6*v+a*5)+2*v)+.54f*sn(22*a-3*v)+.8f*sn(25*v+sn(a*4)*2-2*a);
        float w=width*(chest+.048f*q*scale),z=width*deep*(chest+.069f*q*scale);
        return V(w*sn(a),height*v+scale*sn(5*a+v*11)*7-11*cs(a)-9*sn(a*2),z*cs(a)+v*17);
    };
    s.grid(90,41,m,[&](float u,float v){float a=tau*u;
        V p=form(a,v);
        return Point(p,c*(.94f+.085f*sn(15*a+sn(6*v+a*5)+2*v)),u*tau*width,v*height);
    },true);
    for(float v:{0.f,.021f,.947f})s.tube(90,6,GOLD,edge,[&](float u){return form(u*tau,v);},v==0?5:2.6f);
    s.grid(70,6,PLANK,[&](float u,float v){
        float a=u*tau;
        V p=form(a,.328f+v*.081f);p.x*=1.045f;p.z*=1.07f;
        return Point(p,rgb(0x693921),u*1120,v*59);
    },true);
}
inline void finger(Stage& s,V root,V kn,V mid,V tip,float r,V pigment,V outward,Material m,bool nail){
    auto knot=[&](float u){
        V p=u<.39f?spline(root-(kn-root),root,kn,mid,u/.39f):u<.715f?spline(root,kn,mid,tip,(u-.39f)/.325f):spline(kn,mid,tip,tip+tip-mid,(u-.715f)/.285f);
        float w=section(u,{{0,1.04f},{.16f,1},{.29f,.91f},{.39f,1.02f},{.54f,.89f},{.71f,.9f},{.8f,.84f},{.91f,.8f},{.964f,.62f},{1,.19f}});
        return Strip{p,r*w};
    };
    strip(s,18,10,pigment,m,outward,.92f,knot);
    Frame f=poles(tip,tip-mid,outward);
    if(nail)s.grid(9,5,m,mix(pigment,rgb(0xffded1),.47f),r*1.4f,r*1.04f,[&](float u,float v){
        auto pt=knot(.769f+.176f*u);
        float a=(v-.5f)*1.48f*powf(pos(sn(pi*u)),.23f);
        return pt.p+(f.x*sn(a)+f.z*(.945f*cs(a)))*pt.r;
    });
}
// Grip in a palm frame. Positive curl closes toward -Z, the back of the
// hand is +Z, handedness puts the thumb on the index side.
struct Glove{
    Stage& s;Frame f;V c;float k=1,side=1;
    Material m=FACE;float spread=.13f,thumb=.34f;
    V end[4];
    void poseHand(std::array<float,4> curl,float sweep=0){
        Local l(s,sized(f,k));
        bool nail=m==FACE;
        s.grid(34,18,m,[&](float u,float v){
            float t=tau*u,r=section(v,{{0,.71f},{.25f,.91f},{.62f,1.04f},{.84f,1},{.94f,.81f},{1,.1f}});
            float a=sn(t);
            V p(a*r*42+side*4*sn(pi*v),v*105-12-10*a*a*v+3.7f*side*a*v,cs(t)*r*(23-7*v)+3*sn(pi*v)-7*a*a);
            return Point(p,c,u*215,v*101);
        },true);
        for(int i=0;i<4;i++){
            float phi=(1.5f-i),x=side*phi*19.4f,h=1-.1f*sq(phi)+.034f*phi;
            V root(x,74-3*sq(phi)+2*phi,1.5f-2*sq(phi));
            float rot=curl[i];
            auto d=[&](float a){return unit(V(side*phi*spread+sweep,cs(a),-sn(a)));};
            V a=root+d(rot*.61f)*(38*h),b=a+d(rot*1.64f)*(26*h),tip=b+d(rot*2.36f)*(22*h);
            V out=unit(cross(X,tip-b));
            finger(s,root,a,b,tip,11.05f*h+.67f,c,out,m,nail);end[i]=f(tip*k);
            if(nail)lace(s,7,FACE,c*1.04f,[&](float v){return mix(V(x*.63f,8,21-3*sq(phi)),root+Z*11,v)+Z*2.4f*sn(v*pi);},1.8f,5);
        }
        V root(side*20,15,-8),a(side*43,43,-17),b=a+unit(V(side*.7f,1,-thumb*2.3f))*31,tip=b+unit(V(side*(.48f-thumb*1.54f),1,-thumb*1.2f))*25;
        s.egg({side*22,32,-9},{21,29,16},c,m,16,10);
        finger(s,root,a,b,tip,14,c,unit(V(side*.88f,0,.6f)),m,nail);
    }
};
inline void locks(Stage& s,Player& person,V hair,V sheen,int length=0,bool marble=false){
    // Overlapping volutes gathered from the part, turning over the brow.
    s.egg({0,45,-25},{79,71,79},hair,HAIR,35,19);
    s.egg({0,3,-52},{68,68+length*.58f,53},hair*.91f,HAIR,31,15);
    for(int d:{-1,1}){
        for(int row=0;row<3;row++){
            int n=row==0?11:row==1?9:8;
            for(int i=0;i<n;i++){
                float t=(i+.1f)/n;
                float a=(.02f+t*2.48f+.06f*row)*d,phase=randpm(i,d,row);
                V root(73*sn(a),64-33*t+row*18+8*sn(8*t),73*cs(a)-5);
                float fall=pos(t-.46f)*2.2f*(51+length);
                V h=V(1,0,1)*V(sn(a),0,cs(a)),e=V(cs(a)*d,0,-sn(a)*d);
                V p0=root+Y*(18+row*2)-h*(10+12*row);
                V p1=root+e*(15+7*phase)+h*(12-row*5)+Y*(23+phase*8);
                V p2=root+h*(6-3*row)+e*23-Y*(11+fall);
                V p3=root-e*3-Y*(21+fall)+h*(9+5*phase);
                auto fn=[&](float v){
                    float f=v*tau;
                    return cubic(p0,p1,p2,p3,v)+e*(8*sn(f*1.5f+phase)*v)+h*(8*cs(f*1.25f)*v)+Y*(sn(f+2)*4);
                };
                V pigment=mix(hair,sheen,.3f+.24f*phase);
                strip(s,19,12,pigment,HAIR,h,1.04f,[&](float v){
                    float r=(11+4*row)*(.34f+.64f*sqrt(pos(sn(pi*v))));
                    return Strip{fn(v),r};
                });
                for(int j=-1;j<=1;j++)if(row<2){
                    lace(s,15,HAIR,j==0?sheen:hair*.86f,[&](float v){
                        float r=(11+4*row)*(.34f+.64f*sqrt(pos(sn(pi*v))));
                        V p=fn(v),dir=unit(fn(v+.002f)-fn(v-.002f)),side=unit(cross(dir,h));
                        return p+(unit(cross(side,dir))*.99f+side*(j*.36f))*r;
                    },marble?.96f:.89f,5);
                }
            }
        }
    }
}
inline void beard(Stage& s,Player& p,V hair,float length,int count=36){
    for(int i=0;i<count;i++){
        float a=(2*i/float(count-1)-1)*1.44f,x=sn(a)*56;
        V root=p.front(x,-58+abs(a)*22,1),tip=V(x*.7f,-87-length*(1-abs(a)*.39f)+6*randpm(i),68*cs(a)*.67f+19);
        V c=hair*(.98f+.21f*randpm(i,19));
        auto fn=[&](float u){return mix(root,tip,u)+V(sn(8*u+a*7)*3,0,9)*sn(pi*u);};
        lace(s,12,HAIR,c,fn,7.8f,7);
        lace(s,12,HAIR,c*1.32f,[&](float u){return fn(u)+V(sn(a),0,cs(a))*6;},1.25f,5);
    }
    for(float d:{-1.f,1.f})for(int i=0;i<6;i++)lace(s,14,HAIR,hair*(.9f+.12f*i),[&](float u){
        return cubic(p.front(d,-38-i,4),V(16*d,-42-i*.4f,84),V(21*d,-52-i*2,67),V((30+i)*d,-55+i,62),u);
    },3.85f);
}
inline void boot(Stage& s,V sole,float side,V c,float k=1){
    Local l(s,sized(pose(sole,side*1.12f),k));
    s.grid(27,23,PLANK,[&](float u,float v){
        float t=u*tau,z=v*290-76,r=section(v,{{0,.08f},{.1f,.86f},{.4f,1},{.73f,1.03f},{.95f,.62f},{1,.01f}});
        float h=36+48*g(v,.32f,.219f);float y=max(2.f,h+h*1.15f*cs(t)*r);
        return Point({53*sn(t)*r,y,z},y<15?c*.54f:c,u*440,z);
    },true);
    turn(s,{0,53,12},{{0,52},{46,47},{85,64},{99,60}},c,PLANK,21,{},1.2f);
}
}
