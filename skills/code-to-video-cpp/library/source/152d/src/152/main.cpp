// Call and answer. Two crowned cranes bow over enamel on board.
#include "stage.hpp"
using namespace art;
enum {BOARD=1,JET,CRIMSON,MARK,PLUME,FLANK,NECK,BRUSH};
constexpr V ink=rgb(0x171423),ebony=rgb(0x11151e),red=rgb(0xf22421),gold=rgb(0xffb716),cream=rgb(0xfff4d0),jade=rgb(0x00aa98),blue=rgb(0x2147a4);
struct Cranes{
    Stage&s;float t,meet;
    Cranes(Stage&stage):s(stage),t(s.t){
        meet=S(.397f,.736f,t)-.77f*S(.821f,1.033f,t);
        s.cam=View(s.W,s.H,{-.881f+1.696f*t,.02f,16.8f},{0,.01f,0},2.794f+.078f*sn(pi*t));
    }
    template<class Fn,class Width>void form(Fn fn,Width width,V color,int m,int n=17,float thick=.89f){
        s.grid(n,19,m,[&](float u,float v){
            float a=(v-.5f)*tau;
            V e=unit(fn(min(1.f,u+.0003f))-fn(max(0.f,u-.0003f)));
            V side=unit(cross(Z,e)),front=cross(e,side);
            V p=fn(u)+width(u)*(side*sn(a)+front*(thick*cs(a)));
            return Point(p,color,u,v-.5f);
        },false,true);
    }
    void flight(V base,float d,float fan){
        float twist=.224f*fan*sn(t*16+.4f*d);
        for(int k=0;k<3;k++){
            int count=9-k;
            for(int i=0;i<count;i++){
                float u=i/float(count-1);
                float a=(-.407f+.631f*u)+fan*(.441f+.431f*u)+twist;
                float len=(1.216f-.214f*k)*(.845f+.194f*u)+.135f*fan;
                V root=base+V(-d*(.217f-.043f*k),.021f+.014f*k,.269f+.075f*k);
                V end=root+yaw(V(d*cs(a),sn(a),0),.075f*d-.366f*fan*d)*len;
                end.z+=.051f*u;
                V arc=Y*(.095f+.093f*u)+V(d*.019f,0,.023f);
                V color=k==0?ink:k==1?(d>0?blue:jade):ebony;
                form([&](float v){return mix(root,end,v)+arc*sn(v*pi);},
                 [&](float u){return (.091f+.015f*k)*powf(pos(sn(u*pi)),.693f);},color,PLUME,28,.49f);
            }
        }
    }
    void toes(V a,float d,int q,float lift){
        V toe={a.x+.188f*d*q-.272f*d*lift,-1.312f+.297f*lift,.131f*q};
        V knee=mix(a,toe,.475f)+V(.094f*d+.289f*d*lift,0,0);
        s.stick(a,knee,.025f,ebony,JET,11);
        orb(s,knee,{.047f,.041f,.034f},ink,JET,17);
        s.stick(knee,toe,.021f,ink,JET,11);
        for(int k=-1;k<=1;k++)arc(s,toe,toe+V(-.102f*d,.006f,.035f*k),toe+V(-d*(.17f+.071f*k),-.047f-.11f*lift,.098f*k),.012f,ink,JET,14);
        cord(s,[&](float u){return toe+V(.085f*d,-.023f,0)*u;},.016f,.008f,ink,JET);
    }
    void crown(V p,float d,float lean){
        for(int i=0;i<29;i++){
            float u=i/28.f;
            float a=.416f+1.852f*u+lean;
            V e=unit(V(cs(a)*d,sn(a),.286f*sn(i*35.13f)));
            float len=.44f+.078f*sn(pi*u)+.026f*sn(i*1.944f+t*13);
            V start=p+V(.063f*d,.033f,-.045f),end=start+e*len;
            cord(s,[&](float q){return mix(start,end,q)+V(.043f*d,0,0)*sn(q*pi);},.013f,.008f,ink,JET,11,6);
            orb(s,end,{.031f,.031f,.023f},ebony,JET,12);
            orb(s,end+Z*.013f,{.022f,.022f,.016f},i%3?gold:red,MARK,12);
        }
    }
    void visage(V c,float d,float angle,float turn,float call){
        s.F=pose(c,turn,0,angle);
        V egg={.262f,.204f,.184f};
        orb(s,{},egg,ebony,JET,46);
        V bill={-.13f*d,.011f,0};
        for(int k:{-1,1}){
            V tip=V(-.675f*d,-.058f+k*call,.009f);
            form([&](float u){return mix(bill,tip,u)+Y*(k*.021f*sn(pi*u)+ .026f*sn(u*pi));},
                [&](float u){return (k==1?.057f:.042f)*powf(pos(1-u),.75f);},k>0?gold:red,BRUSH,24,.89f);
        }
        for(int q:{-1,1}){
            V p={.024f*d,-.024f,.155f*q};
            orb(s,p,{.184f,.132f,.049f},cream,MARK,30);
            V eye={-.075f*d,.033f,.197f*q};
            orb(s,eye,{.097f,.09f,.033f},ebony,JET,34);
            orb(s,eye+Z*.014f*q,{.078f,.073f,.037f},gold,MARK,27);
            orb(s,eye+V(-.014f*d,0,.027f*q),{.054f,.058f,.043f},ink,JET,26);
            orb(s,eye+V(-.021f*d,.026f,.069f*q),{.017f,.018f,.014f},cream,MARK,14);
            orb(s,{.146f*d,-.047f,.171f*q},{.065f,.054f,.031f},red,CRIMSON,20);
        }
        V w={-.066f*d,-.122f,.029f};
        form([&](float u){return w+V(.084f*d*sn(11*t+d)*u,-.189f*u,.054f*u);},
            [](float u){return (.041f+.041f*u)*sqrt(pos(sn(pi*u)));},red,CRIMSON,17);
        s.F={};
    }
    void bird(float d){
        float solo=d<0?.188f:.378f;
        float bow=bell((t-solo)*12),echo=bell((t-solo-.095f)*12);
        float sway=.041f*sn(t*12+2*d);
        float fan=.07f+.72f*echo+.321f*meet;
        V body={d*(1.318f-.106f*meet+.096f*bow),-.448f+.101f*echo+.047f*meet+sway*.181f,-.083f*d};
        for(int q:{-1,1})toes(body+V(d*.113f*q,-.194f,.119f*q),d,q,q>0?echo:0);
        V chest=body-X*(.383f*d);
        form([&](float u){return body+V((u*1.62f-.567f)*d,.40f*u*u-.17f*u,0);},
        [](float u){return .373f*powf(pos(sn(pi*powf(u,.708f))),.76f);},ebony,FLANK,52,.762f);
        float angle=d*(.091f+.573f*bow-.124f*echo+.531f*meet);
        float turn=d*.313f*sn(9*t+d)*(1-meet);
        float x=.947f+.143f*echo-.258f*bow;
        V atRest={d*x,.752f-.462f*bow+.078f*echo+sway,.074f*sn(t*8+d)};
        Frame nest=pose({},turn,0,angle);
        V contact=V(d*.004f,.243f,0)-nest(-.675f*d,-.058f,.009f);
        V c=mix(atRest,contact,meet);
        V p=chest+V(.176f*d,-.035f,0);
        auto line=[&](float u){
            return cubic(p,V(.268f*d,.006f+.063f*bow,body.z+.223f),V(d*(1.589f-.411f*bow),c.y-.137f,c.z-.062f),c+X*(.058f*d),u);
        };
        form(line,[](float u){return (.099f+.172f*sq(1-u)+.013f*sn(u*pi))*S(-.09f,.114f,u);},ebony,NECK,66,.927f);
        flight(body,d,fan);
        crown(c,d,.142f*sn(12*t)+bow*.19f);
        visage(c,d,angle,turn,.036f*echo);
    }
    void pool(){
        s.grid(58,37,BOARD,[&](float u,float v){
            return Point({(u-.5f)*8,(v-.5f)*5,-1.272f+.022f*sn(4.1f*u)*sn(3.16f*v)}, {},u,v);
        });
        for(float d:{-1.f,1.f}){
            for(int i=0;i<17;i++){
                float x=d*(2.192f+.036f*i),y=-1.829f;
                V tip={x+.173f*sn(i*12+t*4),y+.674f*noise(i,0)+.351f,-.112f};
                form([&](float u){return mix(V(x,y,-.08f),tip,u)+X*(.084f*sn(pi*u)*d);},[](float u){return .023f*sn(pi*u);},ebony,JET);
            }
        }
    }
    V paint(Surface h){
        float u=h.u,v=h.v;
        V p=h.p,c=h.c,n=h.n;
        float grain=fb(58*p.x,79*p.y);
        float light=bell((p.x*.34f+.1f*p.y-1.49f*t+.716f)*3.21f);
        if(h.mat==BOARD){
            float a=p.y+.017f*sn(p.x*2.627f)+.008f*grain;
            c=mix(rgb(0xe52237),rgb(0xff7c22),S(-1.576f,-.661f,a));
            c=mix(c,rgb(0xffdd44),S(-.896f,.287f,a));
            c=mix(c,rgb(0xf14b35),S(.184f,1.76f,a));
            c=mix(c,rgb(0xbf193a),S(1.206f,2.005f,a));
            c+=white*(.73f*sn(a*245)+7*n2(p.x*.935f,p.y*39)+5*grain);
            if(a<-.97f){
                float flood=S(-1.329f,-1.381f,a+.018f*sn(6*p.x+t*5));
                float ripple=n2(p.x*4,75*p.y+3*t);
                V water=mix(rgb(0xee3549),rgb(0x712550),S(-1.294f,-1.683f,a+.097f*ripple));
                c=mix(c,water,flood);
            }
            return c+V(8,13,19)*light;
        }
        if(h.mat==NECK||h.mat==FLANK){
            bool neck=h.mat==NECK;
            float j=v*(neck?7:17),i=u*(neck?16:14);
            i+=.53f*floorf(j);
            float r=hypotf(frac(i)-.5f,frac(j)-.5f);
            c=mix(c,cream,S(.237f,.147f,r));
        }else if(h.mat==PLUME){
            float x=(u-.764f)*3.449f,y=v*5.51f,r=hypotf(x,y);
            c=mix(c,cream,S(.469f,.37f,r));
            c=mix(c,gold,S(.316f,.269f,r));
            c=mix(c,red,S(.211f,.163f,r));
            c=mix(c,ink,S(.147f,.099f,r));
            float band=bell((u-.348f)*36);
            c=mix(c,cream,.96f*band);
            c=mix(c,gold,.814f*bell((u-.255f)*39));
        }
        if(h.mat==BRUSH)c=mix(c,ink,S(.70f,.96f,u));
        float edge=S(.101f,.407f,dot(n,h.view));
        c=mix(ink,c,edge);
        float sheen=powf(pos(dot(n,unit(V(-.351f+t*.711f,.59f,.96f)))),28);
        float glint=bell((n.y+.21f)*17)*powf(pos(n.z),4);
        return c*(.93f+.072f*n.z)+white*(light*(7+36*sheen)+glint*14+grain*3);
    }
    void draw(){
        pool();bird(-1);bird(1);
        s.develop([&](Surface h,int,int){return paint(h);});
        for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
            int k=x+y*s.w;float z=s.z[k],line=0;
            for(int i:{-1,1,-s.w,s.w})line=max(line,S(.00018f,.0007f,z-s.z[clamp(k+i,0,s.w*s.h-1)]));
            float fall=.062f*sq(x*2.f/s.w-1)+.05f*sq(y*2.f/s.h-1);
            s.color[k]=mix(s.color[k],ebony,line*.71f)*(1-fall)+white*randpm(k)*1.8f;
        }
        s.emit();
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 64;
    int w=atoi(argv[2]),h=atoi(argv[3]),a=atoi(argv[4]),k=atoi(argv[5]);
    for(int f=a;f<a+k;f++){Stage s(w,h,2,f/143.f,'a');Cranes(s).draw();}
}
