#include "studio.hpp"
// Red acetate, smoke lenses and two moving, coloured pools on a yellow tabletop.
struct Summer:Studio{
    float f,swivel,beam;
    M eye;Placement frame;
    V scaleColor=rgb(0xd92c19),metal=rgb(0xf8cf84);
    Summer(int w,int h,float time):Studio(w,h),f(time){
        swivel=-.29f+.55f*ease(-14,152,time);
        beam=.19f+1.09f*quint(-16,164,time);
        float pitch=.64f+.14f*sinf(time*.022f);
        eye=rx(pitch);
        earth=eye*Y;
        sun=eye*V(-1.76f*cosf(beam),1,-1.76f*sinf(beam));
        float x=-124+109*ease(0,139,time);
        frame={eye*ry(swivel)*rx(-.266f),eye*V(x,91.52f,89-34*ease(16,113,time))};
        offset=0;
    }
    V rim(float side,float a)const{
        float s=sinf(a),c=cosf(a);
        float x=(119+102*c*(1+.088f*s))*side,y=84*s+11*c+16*cub(sat(c));
        return {x,y,6-.00069f*x*x-.00045f*y*y};
    }
    void eyelet(float side){
        // The top line sweeps up at each hinge. The front has a slightly proud
        // convex profile and the acetate rounds over on both sides of the lens.
        auto surface=[&](float u,float v){
            float a=u*TAU,b=v*TAU;
            V q=rim(side,a),t=norm(rim(side,a+.003f)-rim(side,a-.003f));
            V n=norm({.00138f*q.x,.0009f*q.y,1}),out=norm(cross(t,n))*side;
            auto curve=[](float x){return copysignf(powf(fabsf(x),.64f),x);};
            float width=11+3*sinf(a)+3.4f*sq(sat(cosf(a)));
            return frame(q+out*(width*curve(cosf(b)))+n*(8.6f*curve(sinf(b))));
        };
        skin(172,35,1,surface,[&](float,float,V){return scaleColor;});
        V centre(side*119,0,0);
        auto lens=[&](float u,float v){
            V q=mix(centre,rim(side,u*TAU),v);
            q.z=16-.00069f*q.x*q.x-.00045f*q.y*q.y-.00096f*sq(q.x-centre.x)-.00143f*sq(q.y);
            return frame(q);
        };
        skin(144,35,3,lens,[&](float,float,V){return V(1);});
        for(int i=0;i<2;i++){
            V pos=rim(side,.025f+.091f*i);pos.z+=9.3f;
            oval({frame.r,frame(pos)},{3,2.4f,1.8f},metal,2,20,10);
        }
    }
    void temple(float d){
        V p=rim(d,.07f);
        slab(frame.at(p+V(d*3,0,-8)),{11,12,10},5,4,scaleColor,1);
        slab(frame.at(p+V(d*4,0,-21)),{8,8,6},3,2,metal,2);
        auto rod=[&](float t){
            float s=ease(.65f,1,t);
            return frame(p+V(d*(5+9*sinf(t*PI)-23*s),-7*t-34.28f*s,-22-236*t));
        };
        pipe(84,22,1,rod,[](float t){return 6+2*ease(.64f,1,t)+1.7f*ease(.21f,0,t);},scaleColor,Y);
        oval({{},rod(1)},V(8),scaleColor,1,26,12);
    }
    void acetate(){
        for(float d:{-1.f,1.f}){eyelet(d);temple(d);}
        auto bow=[&](float u){float x=50*(u-.5f);return frame({x,31-10*sq(x/25),6});};
        pipe(61,31,1,bow,[](float u){return 8.2f+3.8f*sq(2*u-1);},scaleColor);
    }
    V shadowing(V p,bool glass=false)const{
        float level=dot(p,earth);
        V q=p-sun*level;
        float x=q.x*scale+.5f*sw,y=-q.y*scale+.5f*sh;
        if(x<2||x>sw-3||y<2||y>sh-3)return V(1);
        int i=int(y)*sw+int(x);
        float a=0,b=0;
        for(int k:{-1,0,1})for(int j:{-1,0,1}){
            int l=i+sw*k+j;
            a+=(shadow[l]>level+1.7f);
            b+=(filter[l]>level+1.7f);
        }
        V c=mix(V(1),V(.49f,.565f,.68f),b/9);
        return mix(c,V(.416f,.174f,.38f),a/9);
    }
    V material(int x,int y){
        int i=y*w+x;Hit s=hit[i],l=lenses[i];V p=pixel(x,y,s.z);
        V sunDir=norm(sun);
        V c;
        if(!s.id){
            p.z=-p.y*earth.y/earth.z;
            V sh=shadowing(p);
            c=mix(rgb(0xffca45),rgb(0xffe586),sat(.5f-.42f*p.x/512+.42f*p.y/288));
            c=c*sh+V(4,0,13)*(1-sh.y);
            V b=frame.r.inv(p-frame.p);
            float foot=bell((fabsf(b.x)-112)/31)*bell((b.z+11)/11);
            float end=bell((fabsf(b.x)-204)/14)*bell((b.z+286)/12);
            c=c*(1-.4f*foot-.35f*end);
            c+=V((hash(x,y)-.5f)*3.5f);
        }else{
            V n=norm(s.n);if(n.z<0)n=-n;
            V light=shadowing(p);
            V r=n*(2*n.z)-Z;
            float value=sat(dot(n,sunDir));
            float k=sat(dot(n,earth));
            c=s.c*(V(.73f,.39f,.52f)+V(.19f,.39f,.53f)*k+light*(.63f*value));
            c+=V(36,22,5)*sat(-dot(n,earth));
            float soft=powf(sat(dot(r,norm({-.54f,.62f,.56f}))),13);
            float hot=powf(sat(dot(r,sunDir)),103);
            c+=V(122,136,157)*soft*.76f+V(220,220,181)*hot*light;
            c+=V(53,58,71)*powf(1-n.z,3);
            c+=V(91,72,58)*powf(sat(dot(r,norm({.19f,.78f,.54f}))),46);
            if(s.id==2)c+=V(54,44,33);
        }
        if(l.z>s.z){
            V n=norm(l.n);if(n.z<0)n=-n;
            V r=eye.inv(n*(2*n.z)-Z);
            float sky=ease(-.19f,.49f,r.y);
            float h=ease(.05f,.031f,fabsf(r.y-.02f-.023f*r.x));
            V transmission=V(.041f,.168f,.24f);
            V shade=mix(V(3,3,13),V(47,80,93),sky);
            c=c*transmission+shade+V(65,75,86)*(.32f*h);
        }
        return c;
    }
    void expose(){
        acetate();
        for(int y=0;y<h;y++)for(int x=0;x<w;x++)img[y*w+x]=material(x,y);
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),n=atoi(argv[5]);
    for(int i=f;i<f+n;i++){
        Summer s(2*w,2*h,i);
        s.expose();s.write(2,1.1f);
    }
}
