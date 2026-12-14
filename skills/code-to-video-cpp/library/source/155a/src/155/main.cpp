#include "stage.hpp"
// A marker rendering on warm paper. Curved strokes belong to the shell,
// the visor and its hinge, so they remain on their own side of the turn.
using namespace art;
enum Ink{ Shell=2, Paint, Shade, Rubber, Graphite, Glass, WhiteInk, Strap, Guide, Cap, Flame, Cut };
struct Prototype{
    Stage&s;float f,angle,drop;
    V pivot={-.07f,-.121f,0};
    Prototype(Stage&s,float f):s(s),f(f){
        angle=-1.18f+1.05f*S(-8,89,f)-.61f*S(80,159,f);
        drop=cue(f,{{0,-.63f},{55,-.71f},{63,-.76f},{90,.025f},{96,-.037f},{104,0}});
        V aim={.025f,-.09f,0};
        V eye=aim+orient(angle,2.64f-1.67f*S(3,115,f),13);
        s.cam=View(s.W,s.H,eye,aim,13.f/(5.92f-.34f*S(10,132,f)));
    }
    // Long tail for a time-trial helmet. Vents are lofted into the curved shell.
    V roof(float a,float t,float radial=0){
        float side=sn(a),front=cs(a),elev=t*pi*.5f;
        float base=.065f*front-.355f*sq(side)-.23f*g(front,-.38f,.41f);
        float z=(1.04f+.085f*front)*side;
        float x=-1.42f*front+.48f*sq(pos(-front))-.07f;
        V p={x*cs(elev)-.14f*sn(elev),mix(base,1.037f,sn(elev)),z*cs(elev)};
        V d=unit(V(-front*cs(elev),sn(elev),side*cs(elev)));
        return p+d*radial;
    }
    template<class Path>void line(int n,Path l,float w,int mat=Graphite,V c={},V guide=Y){
        s.tube(n,7,mat,c,l,[&](float u){return w*(.84f+.1f*sn(7*u)+.12f*sn(17*u))*mix(.42f,1.f,S(0,.085f,min(u,1-u)));},guide);
    }
    void shell(){
        s.grid(208,60,Shell,[&](float u,float v){
            float a=tau*u;V p=roof(a,v);
            return Point(p,{},p.x+.15f*p.z,p.y);
        },true);
        s.grid(183,32,Shade,[&](float u,float v){
            V p=roof(tau*u,v,-.10f);return Point(p-Y*.042f,{},p.x,p.y);
        },true);
        s.grid(210,12,Rubber,[&](float u,float v){
            return Point(roof(tau*u,0,-.11f*v)-Y*(.04f*v+.025f*sn(pi*v)),{},u,v);
        },true);
        line(183,[&](float u){return roof(tau*u,.015f,.008f);},.009f);
        for(int k:{-1,1}){
            // Directional intake with an inky recess and a white leading lip.
            auto slot=[&](float start,float end,float y0,float y1,float height,float offset){
                auto rim=[&](float u,float v,float r){
                    float x=mix(start,end,u);
                    float t=mix(y0,y1,u)+.06f*sn(u*pi)+height*sqrtf(pos(sn(pi*u)))*(2*v-1);
                    return roof(k*x,t,r+offset);
                };
                s.grid(67,5,Cut,[&](float u,float v){V p=rim(u,v,.011f);return Point(p,{},p.x,p.y);});
                for(int edge:{0,1})line(61,[&](float u){return rim(u,edge,.017f);},edge?.008f:.012f,edge?Graphite:WhiteInk);
                line(41,[&](float u){return rim(.19f+.78f*u,.71f,.019f);},.006f,Paint,rgb(0x415f78));
            };
            slot(.39f,2.51f,.55f,.69f,.048f,0);
            slot(.8f,2.84f,.41f,.44f,.057f,0);
            slot(1.98f,2.96f,.205f,.28f,.048f,0);
            for(int j=0;j<2;j++){
                s.grid(76,4,j?Flame:WhiteInk,[&](float u,float v){
                    float a=1.72f+1.31f*u;
                    float t=.083f+.043f*sn(pi*u)+.038f*u+(j*.031f+.024f*v)*sn(u*pi);
                    return Point(roof(k*a,t,.012f),{},u,v);
                });
            }
            // Pencil extensions continue past the actual ends of the cut.
            line(46,[&](float u){return roof(k*(.79f+2.44f*u),.42f+.05f*sn(pi*u),.013f);},.004f,Guide);
        }
        // Finite straps have a turnover and an orange buckle under the ear.
        for(int k:{-1,1}){
            V buckle={.27f,-1.084f,k*.664f};
            for(int i=0;i<2;i++){
                V root=roof(k*(i?2.55f:1.24f),.15f,-.08f);
                V edge=unit(cross(buckle-root,Z));
                s.grid(37,4,Strap,[&](float u,float v){
                    V p=mix(root,buckle,u)+edge*(v-.5f)*.108f+Z*(.055f*k*sn(pi*u));
                    return Point(p,{},u,v);
                });
            }
            box(s,buckle,V(.118f,.064f,.05f),{},Flame,pose({},0,0,-.1f));
            box(s,buckle+Z*(k*.048f),V(.058f,.028f,.014f),{},Rubber);
        }
        s.tube(66,12,Strap,{},[&](float u){return V(.25f-.24f*sn(u*pi),-1.101f-.157f*sn(pi*u),mix(-.66f,.66f,u));},.044f,Y);
    }
    void shield(){
        Local axle(s,pose(pivot,0,0,drop));
        auto lens=[&](float u,float v,float inset=0){
            float a=(u-.5f)*pi;
            float b=-.14f+.67f*v;
            float round=cs(a),g=.20f+.80f*round;
            V p(-1.61f*round*cs(b),-1.48f*g*sn(b),1.12f*sn(a)*(1-.056f*v*round));
            p.y+=(.094f*bell((u-.5f)*14)-.043f*bell((abs(u-.5f)-.13f)*15))*sq(v);
            return p*(1+inset);
        };
        s.grid(152,38,Glass,[&](float u,float v){
            V p=lens(u,v); return Point(p,{},u,v);
        });
        for(int j:{0,1}){
            line(156,[&](float u){return lens(u,j,.001f);},j?.013f:.025f,Rubber);
            line(156,[&](float u){return lens(u,j?.974f:.052f,.004f);},j?.007f:.01f,WhiteInk);
        }
        for(int i:{-1,1}){
            float d=i;
            cylinder(s,{0,0,1.003f*d},{0,0,1.143f*d},.216f,.206f,{},Rubber,62);
            cylinder(s,{0,0,1.14f*d},{0,0,1.163f*d},.181f,.181f,{},Cap,60);
            cylinder(s,{0,0,1.162f*d},{0,0,1.181f*d},.099f,.096f,{},Flame,48);
            box(s,{0,0,1.182f*d},{.053f,.012f,.004f},{},Rubber,pose({},0,0,.67f));
            line(62,[&](float u){return V(.245f*cs(tau*u),.245f*sn(tau*u),1.165f*d);},.005f,Guide,{},Z);
            for(int axis:{0,1})line(2,[&](float u){return V(0,0,1.166f*d)+(axis?X:Y)*(.86f*u-.43f);},.004f,Guide,{},Z);
        }
    }
    void graphite(){
        // Construction ellipses, compass centre and tangent overshoots in space.
        for(int i:{-1,1}){
            line(146,[&](float u){return V(-1.735f*cs(u*tau)+.172f,-.214f-.075f*i,1.136f*sn(u*tau));},.005f,Guide);
            line(115,[&](float u){return V(-1.84f*cs(u*tau)+.144f,1.121f*sn(u*tau),i*.04f);},.004f,Guide,{},Z);
            line(3,[&](float u){return V(mix(-2.314f,2.458f,u),.016f+.052f*i-.142f*u,0);},.0048f,Guide);
        }
        line(32,[&](float u){return V(-1.44f-.04f*u,1.12f-2.11f*u,-.016f);},.004f,Guide,{},Z);
        line(20,[&](float u){return V(-1.88f+3.48f*u,1.04f-.016f*u,0);},.004f,Guide);
        line(20,[&](float u){return V(1.808f,1.15f-2.026f*u,0);},.004f,Guide,{},Z);
        line(20,[&](float u){return V(1.952f,1.05f-1.966f*u,0);},.003f,Guide,{},Z);
    }
    V render(Surface h,int x,int y){
        V n=h.n,v=h.view;
        V paper=rgb(0xfffcf4),dark=rgb(0x112234);
        if(h.mat==1){
            float u=float(x)/s.W-.50f,b=float(y)/s.H-.879f;
            float contact=expf(-sq(u/.235f)-sq(b/.037f));
            float streak=.6f+.25f*sn(327*b+4*sn(u*24))+.06f*sn(955*b);
            return paper-V(57,47,36)*contact*streak;
        }
        if(h.mat==Guide)return rgb(0x9aabad);
        if(h.mat==Graphite)return dark;
        if(h.mat==WhiteInk)return rgb(0xfffefa);
        if(h.mat==Paint)return h.c;
        float light=dot(unit(V(-.75f,1.f,.19f)),n),face=dot(n,v);
        V R=2*face*n-v;
        float k=h.u-.61f*h.v;
        float fibre=fb(k*8,h.v*2.8f);
        float swipe=frac(7.1f*k+fibre*.08f);
        float stroke=.12f*bell((swipe-.24f)/.08f)+.055f*fleckLine(k,h.v);
        float shade=light*.57f+.5f*n.y+.12f*face+.10f*fibre-stroke;
        V c=dark;
        if(h.mat==Shell){
            c=mix(rgb(0x071f52),rgb(0x0649bb),S(-.24f,-.16f,shade));
            c=mix(c,rgb(0x1678ed),S(.28f,.36f,shade));
            c=mix(c,rgb(0x88c8ff),S(.68f,.75f,shade));
            c=mix(c,paper,S(.93f,1.f,shade));
            c=mix(c,paper,S(.02f,.15f,1-face)*S(.103f,.034f,face)*.7f);
            c+=V(12,6,0)*(sn(k*42)+fibre)*.48f;
            float spec=R.y+.35f*R.x;
            c=mix(c,paper,.91f*window(.63f,.65f,.69f,.73f,spec)*S(-.25f,.32f,n.y));
        }else if(h.mat==Glass){
            float q=R.y-.43f*R.x+.035f*fibre;
            c=mix(rgb(0x081831),rgb(0x567b99),S(.21f,.26f,q));
            c=mix(c,rgb(0xc1d9dc),S(.48f,.58f,q));
            c=mix(c,paper,window(.62f,.65f,.82f,.86f,q));
            c+=V(17,45,67)*S(.28f,.88f,h.v)*S(.99f,.95f,h.v);
            c+=V(124,157,163)*mix(.21f,1.f,S(-.43f,-.08f,drop))*bell((h.u-.618f+.089f*h.v)*37)*S(.04f,.48f,h.v)*S(1.f,.84f,h.v);
            c+=V(121,127,124)*mix(.15f,1.f,S(-.43f,-.08f,drop))*bell((h.u-.661f+.093f*h.v)*139)*S(.19f,.63f,h.v)*S(1.f,.91f,h.v);
        }else if(h.mat==Cap)c=mix(rgb(0x728397),paper,S(-.58f,.21f,shade));
        else if(h.mat==Flame)c=mix(rgb(0xdd421c),rgb(0xff801a),S(-.46f,.38f,shade));
        else if(h.mat==Strap)c=rgb(0x25323f)+white*(16*S(.29f,.5f,h.v));
        else if(h.mat==Cut)c=rgb(0x0a1620);
        else c=dark+white*(23*S(-.22f,.73f,shade));
        c*=1-.52f*stroke;
        c+=white*(4.5f*fibre);
        bool ink=false;
        int d=std::max(1,int(3.9f*s.w/1024.f+.49f));
        for(int k:{-d,d,-d*s.W,d*s.W}){
            int at=y*s.W+x+k;if(at<0||at>=s.W*s.H)continue;
            auto a=s.hits[at];
            if(!a.depth||1.f/a.depth>1.f/s.hits[y*s.W+x].depth+.066f){ink=true;break;}
        }
        if(ink||face<.088f)c=dark*.78f;
        return c;
    }
    float fleckLine(float k,float v){return n2(k*81,v*4)+.8f*n2(k*153,v*8);}
    void print(){
        shell();shield();graphite();
        s.develop([&](Surface h,int x,int y){return render(h,x,y);});
        for(int i=0;i<s.w*s.h;i++)s.color[i]+=white*(randpm(i,215)*3.75f);
        s.emit();
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 64;
    int w=atoi(argv[2]),h=atoi(argv[3]),a=atoi(argv[4]),k=atoi(argv[5]);
    for(int f=a;f<a+k;f++){Stage s(w,h,3,f/143.f,'a');Prototype(s,f).print();}
}
