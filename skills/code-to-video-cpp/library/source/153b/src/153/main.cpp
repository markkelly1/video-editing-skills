// Embers. An original seraph unfolds six wings over a tooled ground.
#include "stage.hpp"
using namespace art;
enum {LEAF=1, NIMBUS, FACE, HAIR, PAINT, IRIS, QUILL, CROWN};
struct Icon{
    Stage&s;
    float t,open,awake;
    V lamp;
    Icon(Stage&stage):s(stage),t(s.t){
        open=S(.067f,.674f,t);
        awake=S(.315f,.702f,t)-.235f*S(.84f,1.06f,t);
        lamp=unit(V(-.392f+.88f*t,.179f,.97f));
        s.cam=View(s.W,s.H,{-.6f+1.23f*t,.06f,13.4f},{},2.27f+.119f*S(.0f,.68f,t));
    }
    // Carve the cheekbones, bridge, orbit, upper lip and jaw before applying tempera.
    float taper(float y){return .81f+.19f*S(-.58f,.01f,y);}
    float planes(float x,float y){
        float a=abs(x),nose=bell((x-.008f)/.055f)*(.156f*bell((y+.024f)/.286f)+.071f*bell((y+.134f)/.046f));
        float brow=.041f*bell((y-.178f+.16f*a)/.054f);
        float eye=-.072f*bell((a-.174f)/.122f)*bell((y-.061f)/.079f);
        float cheek=.043f*bell((a-.211f)/.131f)*bell((y+.096f)/.105f);
        float mouth=.038f*bell(x/.103f)*(bell((y+.257f)/.019f)+bell((y+.294f)/.026f));
        return nose+brow+eye+cheek+mouth+.045f*bell(x/.148f)*bell((y+.415f)/.075f);
    }
    V skin(float x,float y,float z=.0f){
        float a=sqrt(pos(1-sq(x/(.432f*taper(y)))-sq((y-.038f)/.574f)));
        return {x,y,.427f*a+planes(x,y)+z};
    }
    void face(){
        float turn=-.706f+.55f*awake-.168f*S(.774f,1.f,t);
        s.F=pose({-.025f,.034f,.194f},turn,.278f-.35f*awake,-.21f+.17f*awake);
        s.grid(190,117,FACE,[&](float u,float v){
            float a=(u-.5f)*tau,b=pi*(v-.5f);
            float y=.038f+.574f*sn(b),x=.432f*cs(b)*sn(a)*taper(y);
            return Point({x,y,.427f*cs(a)*cs(b)+planes(x,y)*S(.0f,.31f,cs(a))},{},x,y);
        },true);
        V cocoa=rgb(0x301918),wine=rgb(0x642528),ivory=rgb(0xffdf9f);
        for(int d:{-1,1}){
            orb(s,{.388f*d,-.014f,.012f},{.065f,.133f,.068f},rgb(0xaf5c32),PAINT,23);
            float blink=1.f-.922f*bell((t-.839f)*38);
            auto lid=[&](float u,float v){
                float r=powf(pos(sn(u*pi)),.79f);
                float x=d*(.072f+.245f*u),y=.044f+u*.017f;
                y+=r*(-.034f+.005f*(1-awake)+v*(.011f+.084f*awake)*blink);
                return skin(x,y,.008f+r*(.008f+.021f*sn(v*pi)));
            };
            s.grid(39,16,IRIS,[&](float u,float v){
                V p=lid(u,v);
                return Point(p,{},p.x-d*.195f+.021f,p.y-.055f);
            });
            for(int i=0;i<2;i++)s.tube(32,7,PAINT,i?cocoa:wine,[&](float u){return lid(u,i)+Z*.007f;},[&](float u){return .003f+(i?.009f:.003f)*sn(pi*u);});
            s.tube(32,7,PAINT,cocoa,[&](float u){
                return skin(d*(.045f+.309f*u),.135f+.054f*sn(pi*u)-.045f*u,.009f);
            },[](float u){return .003f+.021f*powf(pos(sn(pi*powf(u,.73f))),.69f);});
            cord(s,[&](float u){return skin(d*(.12f+.166f*u),-.044f+.021f*u*u,.008f);},.008f,.001f,rgb(0xffbc72),PAINT,24);
            cord(s,[&](float u){return skin(d*(.04f+.035f*u),-.163f+.008f*sn(u*pi),.013f);},.007f,.002f,cocoa,PAINT,19);
        }
        for(int d:{-1,1})s.grid(62,9,PAINT,[&](float u,float v){
            float x=(u-.5f)*.206f,y=-.269f-.009f*sn(u*tau);
            y+=d*.029f*sn(u*pi)*v*(d<0?1.f:1-.52f*bell(x*48));
            return Point(skin(x,y,.009f),d<0?rgb(0xb84c34):rgb(0x832933));
        });
        cord(s,[&](float u){return skin((u-.5f)*.218f,-.269f-.009f*sn(u*tau),.015f);},.005f,.003f,cocoa,PAINT,37);
        cord(s,[&](float u){return skin(-.015f,.111f-.229f*u,.008f);},.011f,.004f,ivory,PAINT,41);
        // A ribbed mantle of curls behind the temples, tied with a narrow ribbon.
        orb(s,{0,.196f,-.10f},{.516f,.525f,.428f},cocoa,HAIR,42);
        for(int i=0;i<25;i++){
            float a=-2.076f+4.151f*i/24;
            V p={.426f*sn(a),.031f+.473f*cs(a),.184f+.11f*cs(a)};
            float r=.084f+.022f*noise(i);
            orb(s,p,{r*1.19f,r,r*1.34f},mix(rgb(0x361e20),rgb(0x5c2a1c),noise(i)),HAIR,17);
            cord(s,[&](float u){
                float h=8.1f*u+.38f*i;
                return p+V(.77f*(1-u)*sn(h),.75f*(1-u)*cs(h),1.36f-.47f*sq(1-u))*r;
            },.007f,.003f,rgb(0xae5b32),PAINT,19);
        }
        s.tube(56,8,CROWN,ivory,[](float u){
            float a=(u-.5f)*3.6f;
            return V(.477f*sn(a),.035f+.49f*cs(a),.297f+.161f*cs(a));
        },.016f);
        s.F={};
    }
    void quill(V start,V end,float width,float arc,int layer,int i){
        V side=unit(cross(Z,end-start));
        V colour=mix(rgb(0x931c22),rgb(0xe84322),.26f+.4f*noise(i,layer));
        s.grid(24,10,QUILL,[&](float u,float v){
            float y=2*v-1,bulge=powf(pos(sn(pi*(u*.93f+.07f))),.68f);
            V p=mix(start,end,u)+side*(y*width*bulge)+Y*(arc*sn(pi*u));
            p.z+=width*bulge*(.717f*sqrt(pos(1-y*y))+.114f*bell(y*15));
            return Point(p,colour,u,y);
        });
    }
    void wings(){
        for(float d:{-1.f,1.f})for(int k=0;k<3;k++){
            float cycle=sn(t*9.52f+.23f*d);
            float fold=S(.047f+.024f*d,.714f+.034f*d,t);
            float theta=k==0?.87f+.11f*(1-open):k==1?-.882f-.13f*(1-open):1.189f-1.25f*fold+.055f*cycle;
            float depth=k==2?1.174f-1.31f*fold:-.251f;
            V offset={d*(k==2?.042f:.158f),k==2?-.54f:k==1?.034f:-.161f,depth};
            float reach=k==2?1.638f+.573f*S(.27f,.98f,fold):k==0?1.349f:1.536f;
            auto point=[&](float u,float v,float z){
                float skew=k==2?.273f*(1-fold)-.101f*fold:.02f;
                V p=roll(yaw(V(u,v,z),skew),theta);
                p.x*=d;
                p.z+=.13f*sn(u*1.42f)*cycle;
                return offset+p;
            };
            for(int j=0;j<3;j++)for(int i=0;i<13-j*2;i++){
                float u=i/(12.f-j*2.f);
                V root=point(.051f+.221f*j,(u-.5f)*.46f,.136f*j+.06f*u);
                float radius=(reach-(j?.473f*j:0))*(.684f+.317f*u);
                float fan=(1-j*.135f)*((u-.5f)*.951f+(k==2?.375f:.0f));
                V tip=point(radius,fan,.121f*j+.21f*u+.114f*sn(t*6+u*pi));
                quill(root,tip,.106f+.011f*j,k==2?.22f:.093f,j,i);
            }
            for(int j=0;j<2;j++)for(int i=0;i<7;i++){
                float q=i/6.f;
                V root=point(-.037f,0,.403f+.067f*j);
                V end=point(.611f-.184f*j+.141f*q,(q-.5f)*.621f,.421f+.071f*j+.071f*q);
                quill(root,end,.092f,.021f,3+j,i);
            }
        }
    }
    void panel(){
        s.grid(152,96,LEAF,[&](float u,float v){
            float x=(u-.5f)*8,y=(v-.5f)*5;
            return Point({x,y,-.86f+.008f*fb(x,y)},{},x,y);
        });
        s.grid(186,32,NIMBUS,[&](float u,float v){
            float r=.963f*v;
            return Point({r*cs(u*tau),.044f+r*sn(u*tau),-.604f+.027f*bell((v-.92f)*37)}, {},r*cs(u*tau),r*sn(u*tau));
        },true);
    }
    V burnish(Surface h){
        float x=h.u,y=h.v;
        float p=floorf((x+.343f)/.482f),q=floorf((y-.106f)/.482f);
        float r=hypotf(x,y)*(.853f/.963f),a=atan2f(y,x);
        float b=abs(frac((x+.343f)/.482f)-.5f),c=abs(frac((y-.106f)/.482f)-.5f);
        float tool=fb(x*8,y*11),seam=S(.490f,.50f,max(b,c));
        float speckle=.35f*n2(x*86,y*71)+.22f*tool;
        float shine=.48f+.186f*fb(x*1.92f,y*1.19f)+.06f*randpm(int(p),int(q))+.079f*tool;
        shine+=.46f*bell((x-4.4f*lamp.x+.6f*y+.038f*tool)*2.74f);
        V gold=mix(rgb(0x9f4711),rgb(0xffde68),sat(shine+.108f*speckle));
        gold+=rgb(0x3f5376)*S(.68f,1.14f,shine+.041f*speckle);
        gold*=1-.066f*seam;
        if(h.mat==NIMBUS){
            float flutes=cs(a*81.f);
            float studs=hypotf(r-.814f,sn(a*30.f)*.025f);
            float detail=bell((r-.761f)*185)+bell((r-.845f)*187)+bell(studs*104);
            gold+=white*(26+sn(a*16+4*t)*9+flutes*8+21*bell((r-.792f)*185));
            gold=mix(gold,rgb(0x762515),sat(detail*.92f));
        }else{
            float edge=max(abs(x)/2.864f,abs(y)/1.59f);
            float px=abs(x)-2.42f,py=abs(y)-1.215f;
            float radius=hypotf(px,py),alpha=atan2f(py,px);
            float rosette=radius/.183f-.417f*powf(abs(cs(alpha*4)),8.f)-.41f;
            float jewel=bell(rosette*19)+bell((radius-.04f)*132)+bell(radius*60);
            gold=mix(gold,rgb(0x85331a),sat(.77f*jewel));
            gold=mix(gold,rgb(0x8d271a),S(.946f,.95f,edge));
            if(edge>.937f&&edge<.942f)gold*=.53f;
        }
        return gold;
    }
    V shade(Surface h){
        V p=h.p,n=h.n;
        float u=h.u,v=h.v,f=pos(dot(h.n,unit(V(-.76f+.092f*t,.54f,1))));
        float brush=fb(p.x*106-p.y*81,p.y*48+p.z*71);
        f+=.046f*brush;
        float level=.3f*f+.7f*floorf(6*f+.46f)/6;
        V c=h.c;
        if(h.mat==LEAF||h.mat==NIMBUS)c=burnish(h);
        else if(h.mat==FACE){
            float cheek=bell((abs(u)-.208f)/.103f)*bell((v+.118f)/.080f);
            c=mix(rgb(0x503024),rgb(0xde8643),S(-.13f,.714f,level));
            c=mix(c,rgb(0xffde8d),S(.68f,1.01f,level)*.847f);
            c=mix(c,rgb(0xd33e26),cheek*.48f);
            c+=white*(5.6f*sn(531*u+53*v));
        }else if(h.mat==IRIS){
            float r=hypotf(u,v);
            c=mix(rgb(0x411e13),rgb(0xe5cc95),S(.039f,.044f,r));
            c=mix(rgb(0x1c1217),c,S(.022f,.028f,r));
            c=mix(c,rgb(0xffefa5),bell(hypotf(u+.012f,v-.014f)*142));
        }else if(h.mat==QUILL){
            float side=abs(v),barb=sn((u*23-.617f*side)*tau+.23f*brush);
            c*=.63f+.51f*level+.077f*barb;
            c=mix(c,rgb(0x431622),S(.678f,.94f,side));
            float gilt=bell(v*19)+.47f*bell((side-.70f)*31)+.37f*S(.92f,.98f,barb)*S(.86f,.62f,side);
            c=mix(c,rgb(0xffbb57),sat(gilt));
        }else c*=.756f+.35f*level;
        return c+white*(8*brush+6*n2(136*p.x,148*p.y));
    }
    void draw(){
        panel();wings();face();
        s.develop([&](Surface h,int,int){return shade(h);});
        for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
            int k=y*s.w+x;
            float z=s.z[k],ink=0;
            for(int i:{-1,1,-s.w,s.w})ink=max(ink,S(.00012f,.00064f,z-s.z[clamp(k+i,0,s.w*s.h-1)]));
            s.color[k]=mix(s.color[k],rgb(0x401722),.63f*ink)+white*randpm(k)*2;
        }
        s.emit();
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 64;
    int w=atoi(argv[2]),h=atoi(argv[3]),a=atoi(argv[4]),k=atoi(argv[5]);
    for(int f=a;f<a+k;f++){Stage s(w,h,2,f/143.f,'a');Icon(s).draw();}
}
