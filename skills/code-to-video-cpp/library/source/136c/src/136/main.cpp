// A pond at last light. A full second viewpoint below the river paints the moving reflection.
#include "stage.hpp"
using namespace art;
enum{BANK=1,BOUGH,LEAVES,REEDS,BOAT,COAT,SKIN,OAR};
struct Marsh{
    Stage&s;float t;R dice{853};V eye;float lens;
    Marsh(Stage&st):s(st),t(s.t){
        eye={-.18f+.32f*t,.957f,9.35f-.36f*t};
        lens=1.187f;
        s.cam=View(s.W,s.H,eye,eye-Z,lens);
        s.cam.h2=s.H*.525f;
    }
    V brush(V p,V rad,V colour,int m,int steps=7){
        s.egg(p,rad,colour,m,steps,max(4,steps/2));return p;
    }
    void willow(float x,float z,float height,float spread,float tint){
        V ground={x,0,z};
        float lean=dice(-.15f,.17f);
        V bark=rgb(0x2e2528),rust=rgb(0x463029);
        auto spine=[&](float q){return ground+V(lean*q+.043f*sn(q*8+z)*q-.104f*q*q*cs(z*5),q,.055f*sn(q*pi))*height;};
        s.tube(16,7,BOUGH,bark,spine,[&](float u){return height*(.033f-.029f*u);});
        for(int i=0;i<18;i++){
            float f=dice(.11f,.84f),phi=i*2.36f;
            V a=spine(f),b=a+orient(phi,dice(.19f,.42f)*height,spread*dice(.32f,.90f)*sqrt(1-f));
            V stem=mix(a,b,.55f)+V(0,-.06f*height,0);
            arc(s,a,stem,b,.011f*height,bark,BOUGH,5);
            for(int j=0;j<5;j++){
                V d=b+orient(phi+dice(-1.3f,1.3f),dice(-.065f,.135f)*height,dice(.10f,.28f)*spread);
                s.stick(mix(stem,b,.51f),d,.0045f*height,bark,BOUGH,5);
                float size=dice(.067f,.196f)*spread;
                V col=mix(rgb(0x29262c),rgb(0x76613d),sat(tint+.34f*dice(-1,1)+.28f*d.y/height));
                brush(d,{size,1.12f*size,.9f*size},col,LEAVES);
                for(int h=0;h<4;h++){
                    V spot=d+V(dice(-1,1),dice(-1.12f,1),dice(-1,1))*size;
                    float r=size*dice(.26f,.69f);
                    brush(spot,{r,.92f*r,r},col*dice(.85f,1.12f),LEAVES,5);
                    if(h==0||h==2){
                        V last=spot;
                        for(int k=1;k<=4;k++){
                            float delta=k/4.f;
                            V p=spot+V(.127f*delta*sn(phi*18+j)+.018f*sn(z+4*t),-.183f*height*delta*delta,.09f*delta);
                            s.stick(last,p,r*(.47f-.37f*delta),col*.96f,LEAVES,4);
                            brush(p,{r*.32f,r*.48f,r*.26f},col,LEAVES,4);last=p;
                        }
                    }
                }
            }
        }
    }
    void land(){
        for(int layer=0;layer<4;layer++){
            float z=-16-layer*8;
            s.grid(148,14,BANK,[&](float u,float v){
                float x=(u-.5f)*51,f=z+v*6;
                float y=(1.8f+layer*1.28f+1.11f*fb(x*.19f,f*.08f)-.86f*bell((x-3)*.15f))*sn(v*pi)-.06f;
                return Point({x,y,f},rgb(0x5d5262),x,f);
            });
        }
        for(int k=0;k<2;k++){
            float sign=k?1:-1;
            float edge=k?2.22f:-1.12f;
            s.grid(88,24,BANK,[&](float u,float v){
                float x=edge+sign*(u*9+.40f*sn(v*5.9f)),z=(k?-3.95f:-6.22f)-v*7+.47f*sn(x*3);
                float y=.033f+(.17f+.18f*n2(4*x,2*z)+.24f*u)*S(.00f,.09f,u)*sn(v*pi)-.034f*(1-S(0,.04f,v));
                return Point({x,y,z},rgb(0x483329));
            });
            for(int i=0;i<30;i++){
                V root={edge+sign*dice(.22f,7),.13f,dice(-11,-7)};
                float h=dice(.24f,.91f);
                brush(root,{h*1.1f,h,h},rgb(0x392c34)*dice(1.f,1.5f),LEAVES,9);
                for(int l=0;l<6;l++){
                    float r=dice(.16f,.33f);
                    brush(root+V(dice(-h,h),dice(.12f,h),dice(-h,h)),{r,r,r},rgb(0x433736),LEAVES,6);
                }
            }
        }
        willow(-4.85f,-4.48f,3.31f,2.04f,.13f);
        willow(-3.62f,-5.58f,3.67f,1.65f,.31f);
        willow(-2.81f,-6.03f,2.84f,1.22f,.13f);
        willow(-1.83f,-7.18f,1.69f,1.04f,.33f);
        willow(4.29f,-4.28f,1.9f,1.86f,.17f);
        willow(5.64f,-2.55f,2.75f,1.74f,.13f);
        for(int j=0;j<2;j++)for(int i=0;i<730;i++){
            float x=j?dice(1.91f,4.5f):dice(-5.1f,-2.39f);
            float z=j?dice(-.60f,1.91f):dice(.23f,2.05f);
            float q=j?S(1.85f,3.63f,x):S(-2.29f,-3.62f,x);
            x+=.29f*sn(3*z);
            float h=(.064f+.73f*q)*dice(.29f,1.32f);
            V b={x,0,z},a=b+V(dice(-.24f,.26f)+.115f*sn(6*t+x),h,dice(-.14f,.18f));
            V col=mix(rgb(0x201e28),rgb(0x71472d),dice(0,.69f));
            s.tube(4,4,REEDS,col,[&](float v){return mix(b,a,v)+X*(sn(v*pi)*.048f);},[&](float v){return .011f*(1-.94f*v);});
            if(i%9==0)brush(a,{.016f,.077f,.022f},col,REEDS,5);
        }
    }
    V origin(float time){
        float x=-1.92f+3.88f*time+.139f*sn(11.38f*time-1.03f);
        return {x,.02f+.009f*sn(13*time),-.076f-.61f*time};
    }
    V blade(float time){
        float phi=time*4*pi-.7f;
        float side=-.67f*sn(phi),drop=-.241f-.173f*cs(phi);
        return V(-.086f+side,.335f+drop,.289f+sqrt(.94f*.94f-side*side-drop*drop));
    }
    void punt(){
        s.F=pose(origin(t),.16f,0,.018f*sn(4*pi*t));
        V ochre=rgb(0xbc8549),rail=rgb(0x5c3327),hull=rgb(0x35242b);
        auto shell=[&](float u,float v){
            float x=2*u-1,shape=powf(pos(1-x*x),.66f),end=powf(abs(x),2.8f);
            return V(1.17f*x,-.092f+.34f*sq(v)+.104f*end,.30f*v*shape);
        };
        for(float sign:{-1.f,1.f}){
            s.grid(72,13,BOAT,[&](float u,float v){return Point(shell(u,sign*v),mix(hull,rail,v));});
            s.tube(72,6,BOAT,ochre,[&](float u){return shell(u,sign);},.018f);
        }
        for(float x:{-.55f,.14f,.59f})box(s,{x,.20f,0},{.086f,.028f,.225f},rail,BOAT);
        float phi=t*11.38f-1.03f,lean=-.09f+.146f*sn(phi);
        V hip={.19f,.273f,0},neck={.176f+lean,.694f-.017f*sn(phi),0};
        V brown=rgb(0x432d2b),coat=rgb(0x473539);
        s.grid(29,15,COAT,[&](float u,float v){
            float w=.108f+.061f*sn(pi*v);
            return Point(mix(hip,neck,v)+V(w*cs(u*tau),0,(.111f+.075f*v)*sn(u*tau)),coat);
        },true);
        V head=neck+V(-.025f,.135f,0);
        s.stick(neck-Y*.054f,head,.058f,brown,COAT);
        brush(hip+V(-.204f,.012f,0),{.243f,.085f,.096f},brown,COAT,12);
        brush(head,{.091f,.114f,.086f},rgb(0x714635),SKIN,18);
        brush(head+V(-.087f,-.008f,0),{.031f,.023f,.017f},rgb(0x966344),SKIN,10);
        brush(head+V(.042f,.018f,0),{.073f,.099f,.087f},brown,COAT,16);
        brush(head+Y*.071f,{.182f,.019f,.156f},brown,COAT,20);
        brush(head+Y*.110f,{.112f,.077f,.123f},rgb(0x594133),COAT,18);
        V o=blade(t),pin={-.086f,.335f,.289f},hand=pin+(pin-o)*.393f;
        s.stick(hand+(hand-pin)*.28f,o,.019f,ochre,OAR,9);
        s.stick(pin-Y*.122f,pin+Y*.028f,.021f,brown,BOAT);
        V up=unit(pin-o),axis=unit(cross(up,X));
        s.grid(13,19,OAR,[&](float u,float v){
            float w=.059f*sqrt(pos(sn(v*pi)));
            return Point(mix(o-up*.104f,o+up*.229f,v)+X*(cs(u*tau)*w)+axis*(.32f*sn(u*tau)*w),ochre);
        },true);
        for(float d:{-1.f,1.f}){
            V shoulder=neck+V(0,-.066f,.133f*d),grip=hand+unit(pin-o)*d*.052f;
            V elbow=ik(shoulder,grip,{.23f,-1,.42f*d},.249f,.274f);
            s.tube(8,9,COAT,coat*1.26f,[&](float q){return q<.5f?mix(shoulder,elbow,2*q):mix(elbow,grip,2*q-1);},[&](float q){return .079f-.04f*q;});
            brush(grip,{.051f,.042f,.046f},rgb(0x9d654a),SKIN,10);
        }
        s.F={};
    }
    V sky(float u,float v){
        float a=bell((u-.085f)*3.5f);
        float cloud=fb(6*u+.54f*t,32*v)+.39f*fb(22*u-.14f*t,116*v)+.21f*fb(u*8-t,217*v);
        float h=v+.021f*cloud;
        V c=mix(rgb(0xe5a578),rgb(0x4c506c),S(.018f,.32f,h));
        c+=V(45,58,37)*(a*bell((h-.104f)/.112f));
        c+=V(18,12,8)*cloud;
        float r=len(V(u-.098f,v-.117f+.006f*t));
        c+=V(45,37,32)*bell(r*19)+V(106,83,63)*S(.016f,.010f,r);
        return c;
    }
    V landColour(Surface h,bool reflected){
        V p=h.p,n=h.n;
        if(reflected){p.y=-p.y;n.y=-n.y;}
        float f=fb(p.x*1.8f+p.z,p.y*1.37f);
        V lit=unit({.16f,.65f,-.87f});
        float key=.16f+.63f*pos(dot(n,lit))+.185f*pos(n.y);
        float range=eye.z-p.z;
        float mist=S(8.f,25.f,range)*.65f+.22f*S(19.f,52.f,range)+.13f*bell(p.y*1.85f);
        float glow=bell((p.x/range-.085f)*4.5f);
        V air=mix(rgb(0x82748a),rgb(0xd0a489),glow*.65f);
        V c=h.c*(.68f+.42f*key)+V(12,9,13)*f;
        if(h.mat==LEAVES||h.mat==BOUGH)c+=V(32,16,8)*pos(h.p.x<0?n.x:-n.x)*glow;
        if(h.mat==BANK)c+=V(27,21,22)*f;
        if(h.mat==REEDS)c+=V(24,14,3)*key;
        if(h.mat>=BOAT){
            c=h.c*(.66f+.55f*key);
            if(h.mat==BOAT||h.mat==OAR)c+=V(31,18,7)*pos(n.y);
            if(h.mat==COAT)c+=V(32,17,6)*sq(pos(n.y));
            mist=.032f;
        }
        return mix(c,air,sat(mist));
    }
    V water(int x,int y,const vector<V>&reflection){
        float u=(x+.5f-s.cam.w2)/s.cam.lens,v=(y+.5f-s.cam.h2)/s.cam.lens;
        float d=eye.y/max(v,.00001f); V p=eye+V(u,-v,-1)*d;
        float k=clamp(9.f/d,.03f,1.7f);
        float w=.88f*n2(x*.026f+t*2,y*.29f-t*3)+.41f*n2(x*.058f-t,y*.53f+t*4)+.19f*n2(x*.24f,y*.84f-t*2);
        float arc=0;
        for(int j=-1;j<3;j++){
            float start=(j*2*pi+1.03f)/11.38f,ago=t-start;
            if(ago<0||ago>.6f)continue;
            V tip=origin(start)+yaw(blade(start),.16f);
            float r=len(V(p.x-tip.x,p.z-tip.z));
            arc+=S(0,.028f,ago)*S(.60f,.29f,ago)*bell((r-2.64f*ago)*5.4f)*sn((r-2.64f*ago)*52);
        }
        V u0=yaw(p-origin(t),-.16f);
        float wake=S(.14f,1.48f,-u0.x)*S(4.94f,2.40f,-u0.x);
        arc+=wake*bell((abs(u0.z)-.135f+.26f*u0.x)*6.9f)*sn((abs(u0.z)+.26f*u0.x)*50);
        w+=arc*1.57f;
        float px=x+w*1.8f*k,py=y+w*(3.05f+2.3f*k)*k;
        V mirrored=sample(reflection,s.W,s.H,px,py);
        V water=mix(mirrored,rgb(0x45364e),.103f+.25f*S(.11f,.245f,v));
        water+=V(15,13,12)*w*k+V(133,98,49)*pos(arc);
        return water;
    }
    void make(){
        land();punt();
        vector<V> skyMirror(s.W*s.H);
        for(auto&v:s.verts){v.p.y=-v.p.y;v.n.y=-v.n.y;}
        s.raster<false>();
        for(int y=int(s.cam.h2)-16;y<s.H;y++)for(int x=0;x<s.W;x++){
            int i=y*s.W+x;auto h=s.hits[i];
            V c=sky((x-s.cam.w2)/s.cam.lens,(y-s.cam.h2)/s.cam.lens);
            if(h.t>=0){auto a=s.surface(h);if(a.p.y<=0)c=landColour(a,true);}
            skyMirror[i]=c;
        }
        for(auto&v:s.verts){v.p.y=-v.p.y;v.n.y=-v.n.y;}
        s.raster<false>();s.color.resize(s.W*s.H);
        for(int y=0;y<s.H;y++)for(int x=0;x<s.W;x++){
            int i=y*s.W+x;auto h=s.hits[i];
            if(h.t>=0){auto a=s.surface(h);if(a.p.y>=0){s.color[i]=landColour(a,false);continue;}}
            if(y+.5f>s.cam.h2)s.color[i]=water(x,y,skyMirror);
            else s.color[i]=sky((x-s.cam.w2)/s.cam.lens,(s.cam.h2-y)/s.cam.lens);
        }
        // Build up translucent dry strokes. Only the near boat keeps a crisp edge.
        auto soft=s.blur(s.color,max(1,int(s.w*.0023f)),1);
        auto air=s.blur(s.color,max(2,int(s.w*.014f)),2);
        auto art=s.color;
        for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
            int i=y*s.w+x;
            float u=float(x)/s.w-.5f,v=float(y)/s.h-.5f;
            float stroke=fb((u+.15f*v)*145,v*118),earth=fb(u*21,v*22);
            float grain=n2(x*.7f,y*.7f);
            float a=x+(.00165f*s.w)*stroke,b=y+(.0028f*s.h)*(stroke+.42f*grain);
            V c=mix(sample(art,s.W,s.H,a,b),sample(soft,s.W,s.H,a,b),.66f);
            c=mix(c,air[i],.151f);
            c+=V(10,7,8)*stroke+V(6,5,4)*earth+white*(grain*5+randpm(x,y)*2.6f);
            c*=1-.35f*u*u-.27f*v*v;
            s.color[i]=c;
        }
        s.emit();
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 64;
    int w=atoi(argv[2]),h=atoi(argv[3]),a=atoi(argv[4]),k=atoi(argv[5]);
    for(int f=a;f<a+k;f++){Stage s(w,h,1,f/143.f,'a');Marsh(s).make();}
}
