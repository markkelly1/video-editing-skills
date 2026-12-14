#pragma once
namespace culm {
constexpr V reed=rgb(0x6c901e),jade=rgb(0x186245),teal=rgb(0x0a4541),coal=rgb(0x11152a),leaf=rgb(0x8fbc39),bark=rgb(0x435b22),fibre=rgb(0xf7d47e),pale=rgb(0xffefbe),gold=rgb(0xfcb63a),poppy=rgb(0xf4311e),ruby=rgb(0xb50f27),rose=rgb(0xff6661),sea=rgb(0x12c5a4),indigo=rgb(0x2b2855),skin=rgb(0xffbf89),blush=rgb(0xf37c59);
struct Reed {
    Stage& s; int j;
    V start;
    float t,H,R,flex,sink,phase,open,spread,twist;
    bool main,launch;
    Reed(Stage& s,int j,V p,float h,float r):s(s),j(j),start(p),t(s.t),H(h),R(r),main(j==0),launch(j==-1){
        phase=t*.099f+j*1.6f;
        float impact=pos(t-53),crack=pos(t-74);
        open=main?S(72,87,t):0;
        float wave=sn(.221f*crack-.51f)*expf(-.041f*crack);
        spread=open*(.686f+.348f*wave+.076f*g(t,99,20));
        twist=open*(.074f*sn(.173f*crack)+.047f);
        flex=14*sn(phase)+6*cs(.72f*phase);
        sink=2*cs(phase);
        if(main){
            flex+=27*sn(.192f*impact)*expf(-.034f*impact)-14*wave*open;
            sink+=20*g(t,58,4)-7.1f*sn(.281f*impact)*expf(-.047f*impact)+13*open;
        }
        if(launch){
            flex+=-24*window(0,14,16,23,t)+31*sn(.242f*pos(t-17))*expf(-.037f*pos(t-17));
            sink+=15*window(1,13,16,22,t)-13*sn(.264f*pos(t-18))*expf(-.068f*pos(t-18));
        }
    }
    V stem(float v) const{
        float h=(v+3)*.25f,q=h*h;
        return start+V(q*flex,H*(v-1)-sink*q,8*cs(phase*.77f)*q);
    }
    Frame segment(float d,float v) const{
        V p=stem(v),tangent=unit(stem(v+.005f)-stem(v-.005f));
        V x=unit(cross(tangent,Z)),z=cross(x,tangent);
        Frame f{p,x,tangent,z};
        float zeta=v-1+open;
        if(zeta<0||spread<.0001f)return f;
        // Circular arc length H*zeta. The crack tip travels to the first node.
        float a=d*spread*zeta/open,r=H*open/spread;
        V shift((1-cs(a))*r*d,abs(sn(a))*r-zeta*H,twist*d*H*sq(zeta));
        return f.child(pose(shift,0,.17f*twist*d*zeta,-a));
    }
    float outer(float a,float v) const{
        return R*(s.control?1.f:1-.072f*v+.078f*cs(tau*v)+.011f*sn(5*a+v)+.008f*sn(9*a-v*.57f));
    }
    float wall(float a,float v,float skin) const{
        return outer(a,v)-skin*R*(s.control?.29f:.21f+.034f*sn(3*a+v)+.101f*p8(cs(pi*v)));
    }
    Frame shoe(float d) const{
        Frame f=segment(d,1);
        return f.child(pose({d*R*.657f,1,.13f*R},0,0,0));
    }
    void section(float d){
        auto edge=[&](float v,float u){
            float a=pi*u*d;
            if(!s.control)a+=(.012f*sn(v*107)+.024f*sn(57*v)+.017f*sn(21*v))*cs(a);
            return a;
        };
        auto stalk=[&](float u,float v,float k){
            float a=edge(v,u),r=wall(a,v,k);
            float hair=s.control?0:(1.71f*sn(12*a+.82f)+.817f*sn(26*a)+.68f*sn(65*a))*p8(v);
            return segment(d,v)(course(a)*r+Y*hair);
        };
        int n=main?47:21,m=main?91:21;
        for(float k:{0.f,1.f}){
            s.grid(n,m,k?PAPER:WOOD,[&](float u,float v){
                float a=edge(v,u);
                V color=k?mix(fibre,s.control?bark:teal,s.control?.34f:.21f+.47f*sq(sn(a))):main?reed:mix(jade,reed,.35f);
                return Point(stalk(u,v,k),color,a*R,v*H);
            });
        }
        s.grid(n,5,PAPER,[&](float u,float v){
            float a=edge(1,u);return Point(stalk(u,1,v),fibre,R*a,v*11);
        });
        // Diaphragm sits in the thickest part of each node.
        s.grid(n,9,PAPER,[&](float u,float v){
            float a=edge(0,u);
            return Point(segment(d,0)(course(a)*(v*R)+Y*(1.5f+5*v*v)),fibre,a*R,v*R);
        });
        if(!main)return;
        for(float w:{0.f,1.f}){
            s.grid(7,m,s.control?WOOD:PAPER,[&](float u,float v){
                return Point(stalk(w,v,u),s.control?reed:fibre,11*u,v*H);
            });
            if(s.control||open<.002f)continue;
            // The long strands part in sequence. The split owns both torn ends.
            for(int j=0;j<32;j++){
                float a=noise(j,73),h=noise(j,61),u=.11f+.76f*a;
                float f=S(.003f,.109f,h+open-1);
                if(f<.002f)continue;
                V p=stalk(w,h,u),q=segment(d,h).y;
                float length=(3+22*noise(j,82))*f;
                s.tube(8,5,FUR,j%3?fibre:pale,[&](float v){
                    return p+q*(length*v)-X*(d*length*sq(v)*(.2f+.71f*a))+Z*(randpm(j,27)*v*3);
                },[&](float v){return (.78f-.69f*v)*f;});
            }
        }
    }
    void node(int v){
        if(s.control)return;
        Local f(s,segment(1,v));
        auto ring=[&](float y,float dr,float k,V c){
            s.tube(46,9,BRASS,c,[&](float u){
                float a=tau*u;
                return course(a)*(outer(a,v)+dr)+Y*(y+.89f*sn(a*4+v)+.42f*cs(a*8));
            },k,Y);
        };
        float r=.102f*R;
        ring(-.7f*r,.07f*r,1.1f*r,bark);ring(r,.31f*r,.87f*r,leaf);
        ring(r*.54f,.77f*r,.32f*r,fibre);ring(r*2,-r*.07f,r*.35f,bark);
    }
    void leaflets(V p,V q,int id){
        auto twig=[&](float u){
            return cubic(p,p+V((q.x-p.x)*.29f,33,0),q+V(-(q.x-p.x)*.47f,-36,5),q,u);
        };
        s.tube(14,7,WOOD,jade,twig,[](float v){return .44f+2.14f*(1-v);});
        float side=q.x>p.x?1:-1;
        for(int k=0;k<10;k++){
            V a=twig(.19f+.076f*k);
            float z=t*.127f+noise(id,k)*13,theta=-.8f+.84f*randpm(id,k)+.18f*sn(z);
            float length=45+31*randpm(k,id);
            V b=a+V(side*cs(theta)*length,sn(theta)*length,24*randpm(id,k+37));
            V n=unit(cross(unit(b-a),Z));
            s.grid(4,13,LEAF,[&](float u,float v){
                float h=sn(sqrtf(v)*pi),l=(6.5f+2.5f*cs(k*7.f))*(2*u-1)*h;
                V q=mix(a,b,v)+n*l+Y*15*h+Z*(7*sn(z)*h-abs(l)*.68f);
                return Point(q,mix(jade,leaf,.18f+.46f*u+.17f*sn(float(k))+.16f*sn(tau*u)),u*11,v*72);
            });
        }
    }
    void build(){
        for(float d:{-1.f,1.f})section(d);
        s.grid(44,47,WOOD,[&](float u,float v){
            float a=u*tau,z=v*3-3;
            return Point(segment(1,z)(course(a)*outer(a,z)),main?reed:jade,a*R,z*H);
        },true);
        for(int v=-2;v<=0;v++)node(v);
        for(int k=0;k<2;k++){
            float d=k?1.f:-1.f;
            V a=stem(0)+V(d*R*.93f,-1,.24f*R);
            V b=a+V(d*(89+39*sn(1.f+j+k)),52+34*cs(j*6+k*3)+8*cs(phase+k),-29+16*d);
            leaflets(a,b,13*j+k);
        }
        if(s.control||!main)return;
        for(int i=0;i<11;i++){
            float side=i%2?1.f:-1.f,birth=75+12*noise(i,35),h=t-birth;
            if(h<0||h>34)continue;
            float v=1-S(72,87,birth);
            V p=stem(v)+V(side*(h*(1.61f+4*noise(i,7))),h*(2+8*noise(i,8))-.62f*h*h,R+h*2.31f);
            V axis=unit(V(sn(.41f*h+i),cs(.41f*h+i),sn(.17f*h)));
            s.tube(6,5,FUR,fibre,[&](float u){return p+axis*mix(-1.f,1.f,u)*(4+7*noise(i,23));},[](float u){return .88f*sn(u*pi);});
        }
    }
};
}
