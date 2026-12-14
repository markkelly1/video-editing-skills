#pragma once
#include "kitchen.hpp"
namespace a{
using namespace kitchen;
constexpr V loaf=rgb(0x392a27),cut=rgb(0x59413a),whiteEgg=rgb(0xffefd3),orange=rgb(0xff7f1d),pea=rgb(0x9abb46),purple=rgb(0x822460);
constexpr float lenX=81,deep=56,high=75;
struct Sandwich{
    float t,blade,compress,r,dir; bool flat;
    float line(float x)const{return blade+(x+15)*.082f*S(46,29,t);}
    float layer(float y,float x,float z)const{
        float f=sin(y*pi/high);
        return y+(flat?0:1)*(1.33f*f*sn(x*.061f+y*.146f+z*.023f)+
            .69f*sn(.242f*x+y*.076f+z*.11f)+.39f*sn(x*.53f+y*.29f+z*.16f));
    }
    V warp(float x,float y,float z)const{
        float sag=1-.17f*compress*g(z,0,25);
        float section=S(0,8,y-line(x));
        float gap=1.5f*section*compress+6.2f*S(43,80,t);
        float loose=flat?0:.52f*S(1,8,z)*ns(x*.25f,y*.26f);
        y*=sag;
        return V(x+loose+(dir*2.1f*sn(r)),y*cs(r)+(deep-z)*sn(r),dir*(z*cs(r)+y*sn(r)+gap));
    }
    void crust(Stage&s,bool top)const{
        float low=top?63:0;
        auto skin=[&](float x,float y,float z){
            float rough=flat?0:1.01f*marble(x*.23f,z*.24f)+.17f*sn(x*2.1f+z*1.3f)+.17f*sn(x*.94f-z*1.6f);
            float bevel=sq(sat((abs(x)-73)/8))+sq(sat((z-48)/8));
            if(top)y+=((y-63)/12)*(rough+2.4f*cs(.017f*x)-3*bevel);
            else y+=bevel*1.6f;
            return warp(x,layer(y,x,z),z);
        };
        for(int j=0;j<2;j++)s.grid(105,42,CLOTH,[&](float u,float v){
            float x=(2*u-1)*lenX,z=deep*v;
            return Point(skin(x,low+12*j,z),loaf,x,z*dir);
        });
        for(int j=0;j<2;j++)s.grid(108,10,j?CLOTH:HAIR,[&](float u,float v){
            float x=(2*u-1)*lenX;
            return Point(skin(x,low+12*v,j*deep),j?loaf:cut,x,low+12*v);});
        for(float d:{-1.f,1.f})s.grid(44,9,CLOTH,[&](float u,float v){
            return Point(skin(d*lenX,low+12*v,deep*u),loaf,deep*u,low+12*v);});
        if(top)for(int i=0;i<183;i++){
            float x=randpm(i,int(dir),5)*78,z=1+noise(i,int(dir),6)*53;
            V p=skin(x,high,z)+pitch(Y*.16f,r*dir);
            s.egg(p,{1.53f,.35f,.67f},noise(i,74)<.6f?rgb(0xd6ae75):rgb(0x291f1b),GEM,9,5,pose({},0,r*dir).child(pose({},noise(i,65)*3.1f)));
        }
    }
    void slab(Stage&s,float bottom,float top,V c,Material m,int id)const{
        auto p=[&](float x,float y,float z){
            return Point(warp(x,layer(y,x,z),z),c,x,y+id*29);
        };
        for(int j=0;j<2;j++)s.grid(93,8,m,[&](float u,float v){
            return p((u*2-1)*80,mix(bottom,top,v),j*deep);});
        for(float d:{-1.f,1.f})s.grid(32,8,m,[&](float u,float v){
            return p(d*80,mix(bottom,top,v),deep*u);});
        for(int j=0;j<2;j++)s.grid(61,15,m,[&](float u,float v){
            return p((u*2-1)*80,mix(bottom,top,float(j)),deep*v);});
    }
    // A folded lamina runs back into each half. Both end faces are evaluated at the cut.
    void ribbon(Stage&s,int j,float middle,float w,float h,V c,Material m)const{
        auto p=[&](float u,float v,float z){
            float x=(2*u-1)*w;
            float y=middle+1.67f*sn(.093f*x+2.23f*j+z*.17f)+.68f*sn(.34f*x+6.8f*j-z*.21f)+.42f*ns(.27f*x,j+z*.08f);
            float fold=(1+.58f*sn(.15f*x+j*4.5f+z*.071f));
            y+=v*h*fold;
            return Point(warp(x,layer(y,x,z),z-.55f-.37f*sn(.21f*x+j*3.5f)-.33f*sn(pi*v)),c*(.59f+.41f*v),x,j*30+v*h);};
        s.grid(119,3,m,[&](float u,float v){return p(u,v,0);});
        for(int k=0;k<2;k++)s.grid(66,4,m,[&](float u,float v){return p(u,k,3*v);});
    }
    void section(Stage&s)const{
        crust(s,0);crust(s,1);
        // A thin wrinkled sheet of black nori holds the filling until the cut opens.
        auto wrap=[&](float x,float y,float z,int side){
            float u=side?z:x,w=y;
            float rough=.67f*ns(u*.31f,w*.36f)+.44f*sn(.74f*u+.03f*w)+.51f*cs(.61f*w+sn(u*.18f))+1.11f*g(w,29+7*sn(u*.03f),5);
            if(side)x+=side*(1.44f+rough);
            else z+=1.46f+rough;
            return Point(warp(x,layer(y,x,z),z),rgb(0x383a2e),u,w);
        };
        for(int d:{-1,1})s.grid(42,31,ARCH,[&](float u,float v){
            return wrap(d*81,6+62*v,deep*u,d);
        });
        s.grid(126,33,ARCH,[&](float u,float v){return wrap((2*u-1)*82,6+62*v,deep,0);});
        for(int j=0;j<4;j++)s.tube(38,5,ARCH,rgb(0x21221a),[&](float u){
            float x=-81+162*u;return warp(x,7+19*j+sn(.24f*x+j),deep+1.59f);},.31f);
        slab(s,12,24,purple,SILK,0);slab(s,24,34,pea,FACE,1);
        slab(s,34,54,whiteEgg,CREAM,2);slab(s,54,63,orange,WAX,3);
        if(flat)return;
        for(int j=0;j<13;j++){
            V c=j%3==0?rgb(0xf2a4c1):j%3==1?rgb(0xc63982):rgb(0x6d135d);
            ribbon(s,j,12.4f+.93f*j,79.8f,.91f,c,SILK);
        }
        for(int j=0;j<4;j++)ribbon(s,j+20,24.5f+j*2.1f,79.3f,1.33f,j%2?rgb(0x5f9b2b):rgb(0xcadc72),FACE);
        for(int j=0;j<12;j++){
            float x=-73+j*13.14f;
            s.grid(25,5,FACE,[&](float u,float v){
                float a=u*tau,xx=x+10*cs(a)*v,yy=28+5.2f*sn(a)*v+2.2f*cs(a)*v+1.1f*randpm(j,7);
                return Point(warp(xx,layer(yy,xx,0),-1.21f-.58f*cs(a)*v-.16f*sn(a*4)*v),mix(rgb(0xd6e673),rgb(0x367228),v*v),xx,yy);},true);
        }
        for(int j=0;j<4;j++){
            float x=-60+39.7f*j,y=44+randpm(j,83);
            s.grid(58,17,CREAM,[&](float u,float v){
                float a=tau*u,r=1+.038f*sn(a*7+j)+.028f*cs(4*a-j);
                float xx=x+v*(20.4f*r*cs(a)+2*sn(a)),yy=y+v*13.6f*r*sn(a);
                return Point(warp(xx,layer(yy,xx,0),-1.08f-1.32f*(1-p8(v))-.25f*sn(4*a)*v),mix(whiteEgg,rgb(0xa76637),.46f*p8(v)),xx,yy);},true);
            s.grid(48,16,EMBER,[&](float u,float v){
                float a=tau*u,r=1+.043f*sn(a*6-j)+.026f*cs(9*a+j);
                float xx=x+v*11.2f*r*cs(a)-1,yy=y+v*9.1f*r*sn(a)+.32f;
                return Point(warp(xx,layer(yy,xx,0),-2.94f-.53f*(1-v*v)-.25f*sn(5*a)*v),mix(rgb(0xffca10),rgb(0xed6405),v*v),xx,yy);},true);
        }
        for(int j=0;j<193;j++){
            float x=-78+156*noise(j,3),y=54.33f+7.7f*noise(j,51),w=1.1f+2.61f*noise(j,4),h=.49f+1.15f*noise(j,7);
            V tint=mix(rgb(0xf6570b),rgb(0xffb536),noise(j,8));
            float a0=randpm(j,93)*.79f;
            s.grid(11,3,WAX,[&](float u,float v){
                float a=tau*u;V b=roll({v*w*spow(cs(a),.73f),v*h*spow(sn(a),.83f)},a0);
                return Point(warp(x+b.x,layer(y+b.y,x+b.x,0),-.29f-.41f*noise(j,27)-.21f*(1-v)),tint,x+b.x,y+b.y);
            },true);
        }
        for(int j=0;j<70;j++){
            float x=randpm(j,151)*79,y=j%2?62:12;
            s.egg(warp(x,layer(y,x,0),-.27f),{.84f,.63f,.88f},j%2?orange:purple,MATTE,7,5);
        }
    }
    void onion(Stage&s)const{
        float move=S(89,133,t);
        float x=-47+86*move+3*sin(move*3*pi);
        float y=48-16*move+3*sn(3*pi*move);
        V p=warp(x,layer(y,x,0),-8.19f*S(52,75,t)-1.9f*sn(pi*move));
        Local root(s,pose(p,-2*move,-.38f*move,.17f-8*move));
        s.egg({0,0,0},{6.6f,6.4f,6.7f},rgb(0xf7ebe3),GLASS,30,20);
        for(int j=0;j<4;j++) {
            float a=.47f+j*.55f;
            band(s,X*(6.54f*cs(a)),Y*(6.51f*sn(a)),Z*(6.74f*sn(a)),.22f,rgb(0xea94a6),GLASS,22,6);
        }
        s.egg({6.19f,0,0},{1.29f,2.45f,2.4f},rgb(0xffdee0),GLASS,14,8);
        for(int i=0;i<4;i++)s.tube(9,5,GLASS,rgb(0xf6dfa1),[&](float u){
            return V(6+4*u,1.77f*sn(i*1.5f+u)*u,1.64f*cs(i*1.5f+u)*u);
        },.25f);
    }
};
void knife(Stage&s,float t,float y){
    float x=-42+91*S(2,44,t)+229*S(50,80,t);
    Local edge(s,pose({x,y+(x+15)*.082f*S(46,29,t),0},0,0,.082f*S(46,29,t)));
    rounded(s,{257,47,0},{105,12,11},.64f,rgb(0x311711),MATTE);
    rounded(s,{157,44,0},{13,16,10},.51f,gray(180),METAL);
    for(float d:{-1.f,1.f}){
        s.grid(57,8,STEEL,[&](float u,float v){
            float lift=46*p8(1-u);
            return Point({u*382-225,lift+(59-lift)*v,d*(.14f+1.2f*S(0,.23f,v)+.4f*v)},gray(190),u,v);});
        s.grid(39,1,METAL,gray(231),300,3,[&](float u,float v){
            return V(u*382-225,59,d*1.74f*v);
        });
        for(int j=0;j<10;j++)s.egg({-144+25.f*j,23,1.3f*d},{7,12,.54f},gray(201),METAL,16,8);
    }
}
void run(Stage&s){
    Set k{s};float t=s.t;
    float opening=S(28,103,t);
    float y=101-102*S(2,45,t)+265*S(49,78,t);
    float press=window(10,35,51,71,t);
    V target={5*opening,32+3*opening,0};
    float a=.557f+.67f*opening;
    V eye=target+V((83-77*opening),332*sn(a),332*cs(a));
    s.cam=View(s.W,s.H,eye,target,1.17f-.264f*opening,{-.13f*opening,cs(a),-sn(a)});
    k.lamp(221,{-407,362,224},target,1.56f);k.ambient=.72f;k.power=.84f;k.sky={.58f,.53f,.51f};
    s.def=rgb(0x1a746e);plane(s,{0,-.8f,0},X*412,Z*257,rgb(0x217a76),WALL,4,4);
    for(int d:{-1,1}){
        float e=S(53+2*d,97+2*d,t),r=e*pi*.5f-.066f*g(t,101+3*d,3.6f);
        Sandwich piece{t,y,press,r,float(d),s.control};
        piece.section(s);
        if(d==-1)piece.onion(s);
    }
    for(int i=0;i<240;i++){
        float x=randpm(i,51)*122,z=randpm(i,53)*103;
        if(abs(x)<83&&abs(z)<78)continue;
        float r=.37f+1.08f*sq(noise(i,9));
        s.egg({x,r*.21f,z},{r,r*.64f,r*.74f},i%4?loaf:rgb(0xe8bc83),HAIR,7,5);
    }
    if(t<81)knife(s,t,y);
    k.finish([&](Surface q,float vis,float ao,int x,int y){
        float u=q.u,v=q.v;
        V c=q.c;
        if(q.mat==WALL){
            float streak=marble(q.p.x*.019f+q.p.z*.006f,q.p.z*.18f),grain=ns(q.p.x*1.1f,q.p.z*2.1f);
            c*=1+.13f*streak+.047f*grain;
            float shadow=g(q.p.x,0,97)*g(q.p.z,0,82);
            return k.shade(q,c,vis,ao*(1-.81f*shadow),.11f,.02f);
        }
        if(q.mat==ARCH){
            float a=ns(u*.56f,v*.31f),n=ns(u*2.1f,v*2.6f),b=ns(u*.11f,v*.14f);
            c*=1+.15f*a+.17f*n+.19f*b;
            q.n=unit(q.n+V(a,n,b)*.23f);
            return k.shade(q,c,vis,ao,.49f,.15f,.08f)+gray(21*p8(pos(dot(q.n,unit(V(.31f,.32f,1))))));
        }
        if(q.mat==METAL){
            V r=reflect(-q.view,q.n);
            return rgb(0xb9d3d5)*(.74f+.15f*cs(r.y*9)+.21f*sn(r.x*6))+gray(50*pos(r.z));
        }
        if(q.mat==STEEL){
            V r=reflect(-q.view,q.n);
            float f=ns(u*13,v*317);
            float b=(.35f+.54f*sat(.5f+.5f*r.y)+.28f*g(u,.52f,.12f)+.07f*f+.24f*sn(11*u+1.9f*v));
            if(q.mat==STEEL)b+=.27f*S(.177f,.109f,v);
            return mix(c*V(.86f,.98f,1.07f)*b,rgb(0xffdfa4),.24f*g(u,.5f,.19f)*S(.4f,.0f,v))+gray(91*windowLight(r,{-.51f,.64f,.61f},.22f,.31f));
        }
        if(q.mat==CLOTH||q.mat==HAIR){
            float a=ns(u*.42f,v*.51f),b=ns(u*1.82f,v*1.52f),fine=ns(u*4.9f,v*5.2f,3);
            float pore=S(.24f,.7f,b+.42f*a+.24f*fine);
            float seed=S(.62f,.86f,a-.42f*b+.34f*fine);
            c*=.98f+.25f*a+.22f*fine+.11f*b-.79f*pore;
            c=mix(c,rgb(0xc49068),.52f*seed);
            c*=.91f+.12f*sn(v*.49f)+.04f*sn(u*.29f);
            if(q.mat==HAIR&&!s.control){
                c=mix(c,purple,.66f*g(v,12+1.7f*sn(.12f*u),2.1f));
                c=mix(c,orange,.41f*g(v,63+1.2f*sn(.12f*u),1.5f));
            }
            q.n=unit(q.n+V(a,b,fine)*.27f);
            return k.shade(q,c,vis,ao,.14f,.027f,.09f);
        }
        if(q.mat==GLASS)return k.shade(q,c*V(1,.83f,.86f)*(.87f+.18f*abs(q.n.y)),vis,ao,.44f,.63f,.64f);
        float n=ns(u*1.9f,v*1.81f),b=ns(u*.57f,v*.65f,7);
        if(q.mat==EMBER){c*=.97f+.16f*n-.26f*S(.39f,.65f,b+.21f*n);q.n=unit(q.n+V(n,b,-n)*.17f);}
        if(q.mat==CREAM)c*=.997f;
        if(q.mat==SILK&&!s.control)c*=1+.17f*sn(u*1.22f+v*.57f)+.11f*sn(u*4+v*2.76f);
        float detail=s.control?0:(q.mat==CREAM?.03f:.085f);
        c*=1+detail*(n+b);
        q.n=unit(q.n+V(n,b,-n)*detail*.91f);
        return k.shade(q,c,vis,ao,.23f,.18f,.39f);
    });
    k.lens(len(eye-target)-18-13*opening,33,37,.035f,.06f);
}
}
