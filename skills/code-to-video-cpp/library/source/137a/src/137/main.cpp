// A shore installation. The limestone ribs stand above a second row of much lower stones.
#include "stage.hpp"
using namespace art;
enum {SAND=1,LIME,FLAT,EYE,COBBLE};
float shaped(float q,float p){return copysignf(powf(abs(q),p),q);}
struct Shore{
    Stage&s;
    float t,reach;
    R dice{94};
    vector<V> at,bed;
    Shore(Stage&stage):s(stage),t(s.t){
        float drift=S(-.18f,1.10f,t);
        V target={0,.0f,.129f};
        float tilt=.815f-.56f*drift;
        V eye=target+V(1.37f-1.8f*drift,-14.f*sn(tilt),14.f*cs(tilt));
        s.cam=View(s.W,s.H,eye,target,1.667f+.079f*drift);
        s.shadows(1672,{-11,6,8},{0,0,0},1.76f);
        reach=2.12f-5.32f*S(-.092f,.838f,t)+.962f*S(.812f,1.079f,t);
    }
    float beach(float x,float y){
        return -.026f*y+.005f*fb(x*3,y*9)+.009f*sn(14*y+.69f*sn(x*3)+x*2);
    }
    float surge(float x,float y){
        return y-reach+.18f*x+.112f*sn(3*x+1.12f*t)+.092f*sn(6*x+3*t)+.151f*fb(2.31f*x+.29f*t,1.82f*y+1.93f*t);
    }
    float sea(float x,float y,float d){
        float r=.017f*sn(8*y+2*x+17*t)+.015f*sn(11*y-1.59f*x+22*t)+.008f*sn(21*y+2.39f*x+30*t);
        return .257f*S(-.12f,.53f,d)+.32f*bell((d-.41f)/.45f)+r+.024f*n2(3*x,5*y+8*t);
    }
    void stone(V p,V radii,float a,int material,bool head=false){
        float seed=dice(0,124),rollAngle=a+dice(-.035f,.035f);
        V ivory=mix(rgb(0xf5d9ad),rgb(0xccc5bb),dice());
        if(material==EYE)ivory=rgb(0x201f21);
        if(material==COBBLE)ivory=mix(rgb(0x322925),rgb(0xb0885d),dice());
        int n=material==COBBLE?8:(head?72:31),m=material==COBBLE?5:(head?34:15);
        s.grid(n,m,material,[&](float u,float v){
            float lo=v*pi-.5f*pi;
            V o={shaped(cs(u*tau),.684f),shaped(sn(u*tau),.744f),shaped(sn(lo),.616f)};
            float w=shaped(max(.00001f,cs(lo)),.62f);
            o.x*=w;o.y*=w;
            o.y*=head?.901f+.52f*o.x:1+.154f*o.x;
            o.z+=.085f*n2(o.x*3+seed,o.y*3)+.065f*o.y;
            o.x+=.032f*n2(o.y*4+seed,o.z*3);
            o.y+=.067f*n2(o.x*3+seed,o.z*2);
            V x=p+roll(o*radii,rollAngle);
            return Point(x,ivory,seed,material);
        },true);
    }
    void installation(){
        s.grid(308,206,SAND,[&](float u,float v){
            float x=(u-.5f)*14,y=(v-.5f)*11;
            return Point({x,y,beach(x,y)},{});
        });
        for(int i=0;i<31;i++){
            float u=i/30.f;
            float x=-1.713f+3.928f*u;
            float rib=(.95f+1.47f*u)*(1-.917f*S(.215f,1.06f,u));
            float slope=.27f+.17f*sn(pi*u);
            float y0=.041f*sn(1.42f*x);
            bool tall=i%2==0;
            for(int d:{-1,1}){
                V a={x,y0+.127f*d},b={x+slope*rib,y0+rib*d};
                V mid=mix(a,b,.5f);float h=(tall?.392f:.156f)*dice(.89f,1.08f);
                mid.z=beach(mid.x,mid.y)+h*.385f;
                stone(mid,{len(b-a)*.505f,dice(.058f,.071f),h*.63f},atan2f(b.y-a.y,b.x-a.x),tall?LIME:FLAT);
            }
            if(tall)stone({x-.011f,y0,.144f},{.130f,.175f,.263f},pi*.5f,LIME);
        }
        stone({-2.456f,.014f,.147f},{.851f,.773f,.366f},.00f,LIME,true);
        stone({-2.55f,.204f,.516f},{.133f,.132f,.075f},.08f,EYE);
        for(int i=-6;i<=6;i++){
            float u=i/6.f;
            V a={2.22f+.038f*abs(u),u*.149f,0},b={2.83f+.413f*abs(u),u*.932f,0};
            V mid=mix(a,b,.5f);bool tall=i%2==0;
            float h=tall?.400f:.09f;mid.z=h*.38f;
            stone(mid,{len(b-a)*.514f,.061f,h*.64f},atan2f(b.y-a.y,b.x-a.x),tall?LIME:FLAT);
        }
        // Scattered shingle gives the constructed lines an irregular shore to set them against.
        for(int i=0;i<960;i++){
            float x=dice(-5,5),y=dice(-3.5f,3.5f);
            if(abs(x)<3.43f && abs(y)<1.64f)continue;
            float r=.008f+.096f*powf(dice(),4.f);
            stone({x,y,beach(x,y)+r*.06f},{r,.66f*r,.51f*r},dice(-pi,pi),COBBLE);
        }
    }
    V shade(Surface h){
        float x=h.p.x,y=h.p.y,z=h.p.z;
        float bright=pos(dot(h.n,unit(s.light.f.p-h.p)));
        float vis=s.visibility(h.p,.018f);
        if(h.mat!=SAND)vis=mix(.19f,vis,S(.0f,.42f,bright));
        float grain=n2(105*x,98*y),m=fb(3.3f*x,4.9f*y);
        V c;
        if(h.mat==SAND){
            float run=n2(x*4,58*y+sn(x*5)+m);
            float rib=sn(y*21+x*3+1.65f*m);
            float grit=grain*17+11*m+6*run+5*sq(rib);
            c=rgb(0xbe885c)+V(1,.88f,.71f)*grit;
            c*=.89f+.24f*bright;
        }else{
            float seam=n2(7*x-z*6,2*y+z*30+m);
            float raw=8*grain+10*m+9*seam-32*S(.72f,.97f,grain);
            c=h.c+V(1,.95f,.81f)*raw;
            c*=.57f+.14f*h.n.z+.54f*bright;
            c+=V(36,23,13)*powf(pos(dot(h.n,unit(h.view+unit(s.light.f.p-h.p)))),21);
        }
        return mix(c*V(.36f,.43f,.52f),c,.10f+.90f*vis);
    }
    V tide(int i,int j){
        int k=i+s.w*j;
        V p=at[k],c=bed[k];float x=p.x,y=p.y;
        // Intersect the viewing ray with the advancing free surface independently of the bed.
        V direction=(p-s.cam.f.p)/(p.z-s.cam.f.p.z);
        V zero=p-direction*p.z;
        float d=surge(zero.x,zero.y);
        if(d<-.55f)return c;
        float height=sea(zero.x,zero.y,d);
        for(int it=0;it<3;it++){
            x=zero.x+height*direction.x;y=zero.y+height*direction.y;
            d=surge(x,y);
            height=mix(height,sea(x,y,d),.46f);
        }
        float g=n2(x*46,y*43);
        float h=height-p.z;
        float wet=S(-.44f,.14f,d);
        float moving=n2(x*4.51f-.053f*t,y*7+3*t);
        float wetStone=S(-.109f,.028f,h);
        c*=1.f-.365f*wet*wetStone;
        if(h>.0f){
            float churn=fb(x*8+t*.85f,y*9+t*14.3f);
            float field=fb(2.26f*x-.28f*t,8.01f*y+6.1f*t);
            float dx=h*(7*moving+9*field),dy=h*(9*churn+2*cs(y*8+9*t));
            V bottom=sample(bed,s.w,s.h,i+dx,j+dy);
            float visibility=expf(-7.91f*h);
            V seaColor=mix(rgb(0x085c68),rgb(0x47a19b),sat(.78f-.42f*y+field*.43f));
            seaColor+=V(13,26,24)*field;
            float glint=bell((.62f-field*.57f-churn*.19f-.16f*sn(y*17+16*t))*11);
            float salt=churn+.25f*n2(x*42,y*38+7*t)+.12f*g;
            float lace=bell((d-.18f)*3.32f)+.54f*bell((d-.94f)*2.47f)+.284f*bell((d-1.76f)*1.68f);
            float froth=S(.639f,.883f,lace+.51f*salt+.23f*field);
            float border=bell((h-.036f)*15.f)*S(.03f,.40f,d);
            // Look a few pixels up-current for an emerged edge which can catch foam and shade the water.
            float lee=0;
            for(int dy:{-5,-3,-1}){
                int iy=max(0,j+dy);
                for(int dx:{-2,0,2})lee+=S(-.021f,.06f,at[iy*s.w+clamp(i+dx,0,s.w-1)].z-height);
            }
            lee*=1.f/9;
            froth=sat(froth+border*(.54f+.30f*salt)+lee*(.54f+.47f*salt));
            V water=mix(seaColor,bottom,visibility);
            water+=V(88,80,67)*glint+V(16,25,24)*bell((field-.11f)*10);
            float sun=s.visibility({x,y,height},.0145f);
            water*=.728f+.272f*sun;
            water=mix(water,rgb(0xe1faf2)+V(1,1,1)*(22*salt+6*g),froth);
            c=mix(c,water,S(-.22f,.11f,d)*S(.0f,.021f,h));
        }
        return c;
    }
    void draw(){
        installation();
        at.resize(s.w*s.h);
        s.develop([&](Surface h,int x,int y){at[(x/s.ss)+(y/s.ss)*s.w]+=h.p*(1.f/(s.ss*s.ss));return shade(h);});
        bed=s.color;
        for(int j=0;j<s.h;j++)for(int i=0;i<s.w;i++){
            V c=tide(i,j);
            c*=1-.115f*sq(i*2.f/s.w-1)-.106f*sq(j*2.f/s.h-1);
            s.color[j*s.w+i]=c+white*(2*randpm(i,j));
        }
        s.emit();
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 64;
    int w=atoi(argv[2]),h=atoi(argv[3]),a=atoi(argv[4]),k=atoi(argv[5]);
    for(int f=a;f<a+k;f++){Stage s(w,h,2,f/143.f,'a');Shore(s).draw();}
}
