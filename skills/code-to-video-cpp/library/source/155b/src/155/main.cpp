#include "stage.hpp"

// Ingredient suspension. Y is height above the butter-yellow sweep.
// Contact times are staggered. Each closure carries everything above it.
using namespace art;
enum M { HEEL=2, LEAF, STEAK, CHEESE, TOMATO, CROWN, SESAME, VEIN, CUT, MELT };
float fleck(V a){
    int i=floorf(a.x),j=floorf(a.y),k=floorf(a.z);
    float x=smooth(a.x-i),y=smooth(a.y-j),z=smooth(a.z-k);
    auto layer=[&](int d){
        return mix(mix(randpm(i,j,d),randpm(i+1,j,d),x),
                   mix(randpm(i,j+1,d),randpm(i+1,j+1,d),x),y);
    };
    return mix(layer(k),layer(k+1),z);
}
float incoming(float f,float stop,float up){
    float v=lin(stop-15,stop,f),p=lin(stop,stop+9,f);
    return (1-v*v)*up+.068f*4*p*(1-p);
}
struct Stack{
    Stage &s;
    float f,spread,top,gap[6],base[6],compression[6];
    Frame layers[6];
    Stack(Stage &s,float f):s(s),f(f){
        float rise=S(-13,40,f);
        float heights[]={.292f,.076f,.366f,.057f,.188f,.64f};
        float stop[]={54,66,78,89,100,111};
        float d[]={.20f,.37f,.445f,.426f,.436f,.425f};
        top=0;
        for(int i=0;i<6;i++){
            float up=.36f+.64f*rise+.03f*sn(.089f*f+i*.71f);
            gap[i]=d[i]*incoming(f,stop[i],up);
            if(i==5){
                float q=lin(111,121,f);
                gap[i]+=.071f*4*q*(1-q);
            }
            base[i]=top+gap[i];float t=f-stop[i];
            float squash=0;
            for(int a=i;a<6;a++)squash+=g(f,stop[a]+1.4f,2.5f)/(1+.46f*(a-i));
            compression[i]=1-squash*(i==5?.15f:i==1?.38f:.071f);
            top=base[i]+heights[i]*compression[i];
            float loose=S(.00f,.32f,gap[i])*S(stop[i]-.45f,stop[i]-11.f,f);
            float tw=loose*sn(f*.057f+i*1.42f);
            layers[i]=pose(V(tw*.075f,base[i],tw*.038f),
                .5f*i+(i==3?-.76f:0.f)+.41f*loose*cs(.048f*f+.81f*i),
                loose*(.031f*sn(.04f*f+i)+.026f),.049f*tw);
            layers[i].y*=compression[i];
        }
        spread=sat((top-1.60f)/2.31f);
        float expand=S(-12,39,f);
        float pull=.40f+.60f*expand;
        float pack=0;
        for(int i=0;i<6;i++)pack+=d[i]*S(stop[i]-14,stop[i]+8,f);
        float aim=.74f+1.17f*pull-.513f*pack;
        float width=4.61f+4.02f*pull-1.79f*pack+.10f*sn(f*.041f);
        float ang=-.45f+.88f*S(-32,158,f);
        V look=Y*aim;
        s.cam=View(s.W,s.H,look+orient(ang,1.52f+.38f*cs(.039f*f+.8f),13),look,13.f/width);
    }
    V dome(float a,float v){
        float t=v*pi*.5f;
        float r=1.053f*cs(t)*(1+.009f*sn(5*a+v)+.007f*sn(7*a-3*v));
        V p=orient(a,.074f+.566f*powf(sn(t),.80f),r);
        p+=unit(p+V(0,.13f,0))*(.008f*fleck(p*4)+.004f*fleck(p*10));
        return p;
    }
    void bread(){
        {Local part(s,layers[0]);
        s.grid(182,46,HEEL,[&](float u,float v){
            float a=tau*u,q=pi*(v-.5f),r=.91f+.14f*cs(q);
            V p=orient(a,.146f+.146f*sn(q),r*(1+.005f*sn(7*a)+.006f*sn(4*a)));
            p+=orient(a,0,.006f*fleck(p*11));
            return Point(p,{},u,v);
        },true);
        s.grid(182,4,CUT,[&](float u,float v){return Point(orient(tau*u,.292f,.925f*v),{});},true);}
        Local part(s,layers[5]);
        s.grid(200,63,CROWN,[&](float u,float v){return Point(dome(tau*u,v),{},u,v);},true);
        s.grid(200,12,CROWN,[&](float u,float v){
            float a=tau*u;
            V d=dome(a,0);
            return Point(mix(orient(a,0,.968f),d,sn(v*pi*.5f))+Y*(.073f*(1-cs(v*pi*.5f)-sn(v*pi*.5f))),{},u,v-1);
        },true);
        s.grid(186,4,CUT,[&](float u,float v){return Point(orient(tau*u,0,.971f*v),{});},true);
        // Seeds follow the actual tangent of the crown, including its dimples.
        for(int i=0;i<109;i++){
            float a=2.399963f*i+.134f*randpm(i,22);
            float v=.1f+.882f*acosf(sqrtf((i+.5f)/109.f))*2/pi;
            v=clamp(v+randpm(i,127)*.043f,.075f,.986f);
            V p=dome(a,v),t=unit(dome(a+.002f,v)-dome(a-.002f,v));
            V n=unit(cross(t,dome(a,v+.001f)-dome(a,v-.001f)));
            if(n.y<0)n=-n;
            float r=noise(i,44)*pi;
            V h=t*cs(r)+cross(t,n)*sn(r);
            Frame ax={{},h,n,cross(h,n)};
            float size=1+.24f*randpm(i,29);
            s.grid(12,9,SESAME,[&](float u,float v){
                float x=cs(pi*v),k=sn(pi*v)*(1-.32f*x);
                V d=ax.dir(V(.044f*x,.012f*k*sn(tau*u),.018f*k*cs(tau*u)));
                return Point(p+n*.006f+d*size,rgb(0xffe8ac)*(1+.05f*randpm(i,35)),x,k);
            },true);
        }
    }
    void lettuce(){
        Local part(s,layers[1]);
        float w=S(.018f,.36f,gap[2]);
        for(int i=0;i<7;i++){
            float phase=i*tau/7+.094f*cs(i*2.2f);
            auto leaf=[&](float u,float r){
                float x=2*u-1,a=phase+.69f*x;
                float ridge=sn(9*x+phase*2.31f+r*3)+.52f*sn(27*x+8*r+2*phase)+.26f*sn(51*x+phase*3);
                float flutter=sn(.185f*f+phase*4);
                float len=.974f+.232f*(1-x*x)+.04f*sn(17*x+3*phase)+.016f*sn(41*x+7*phase)+.055f*sn(phase*2)+.025f*w*flutter;
                float d=r*len,e=S(.69f,1.17f,d);
                float h=.036f+.012f*sn(14*a+7*r)+.021f*sn(4*phase);
                h+=e*(.028f+.062f*ridge+.045f*cs(6*a)+.059f*w*flutter+.044f*x);
                h+=.018f*bell(x*8)*S(.35f,.85f,r);
                return orient(a+.031f*e*cs(5*x+4*phase),h,d+.016f*e*sn(16*x+phase));
            };
            s.grid(105,32,LEAF,[&](float u,float v){
                float y=.0001f+.9999f*v;
                return Point(leaf(u,y),mix(rgb(0x2d6614),rgb(0x9fd435),S(.54f,1.1f,y)),u,y);
            });
            s.tube(22,6,VEIN,rgb(0xbed650),[&](float v){return leaf(.5f,.40f+.588f*v);},[&](float v){return .014f*(1-.8f*v);});
        }
    }
    void grill(){
        Local part(s,layers[2]);
        s.grid(350,68,STEAK,[&](float u,float v){
            float a=tau*u,q=(v-.5f)*pi;
            float r=.925f+.145f*cs(q);
            V p=orient(a,.183f+.179f*sn(q),r);
            float crust=.039f*fleck(p*9)+.017f*fleck(p*28)+.007f*fleck(p*65);
            return Point(p+orient(a,sn(q)*.62f,cs(q))*crust,{},u,v);
        },true);
        for(int side:{-1,1})s.grid(100,22,STEAK,[&](float u,float v){
            V p=orient(tau*u,.183f+side*.179f,.937f*v);
            return Point(p+Y*.011f*fleck(p*13),{},u,v);
        },true);
    }
    void cheddar(){
        Local part(s,layers[3]);
        float sag=.16f+.84f*S(75,101,f)+.061f*g(f,90,3.2f);
        auto sheet=[&](float x,float z,float side){
            x*=.952f;z*=.952f;float d=sqrtf(x*x+z*z),flat=1.007f;
            float k=pos(d-flat),t=1.21f*sag*S(.964f,1.34f,d);
            float arc=flat+k*cs(.94f*t);
            float a=atan2f(x,z);
            float drop=.051f*bell((a-.785f)/.136f)*S(.92f,1.33f,d)*sag;
            float h=.037f-k*sn(.74f*t)-drop+.033f*(1-sag)*sn(4*x+6*z);
            float thick=side*(.03f-.007f*S(.91f,1.02f,max(abs(x),abs(z))));
            float fac=(d>flat?arc/d:1.f);
            return V(fac*x,h,fac*z)+orient(a,cs(t),sn(t))*thick;
        };
        for(int side:{-1,1}){
            s.grid(80,80,CHEESE,[&](float u,float v){return Point(sheet(2*u-1,2*v-1,side),{},u,v);});
            for(int k=0;k<2;k++)s.grid(84,9,CHEESE,[&](float u,float v){
                float a=(v-.5f)*pi,d=side*(1+.021f*cs(a)),l=2*u-1;
                return Point(sheet(k?l:d,k?d:l,sn(a)),{},u,v);
            });
        }
    }
    void tomato(){
        Local part(s,layers[4]);
        auto edge=[](float a){return .95f+.018f*sn(5*a)+.022f*sn(3*a-1);};
        s.grid(146,24,TOMATO,[&](float u,float v){
            float a=tau*u,q=pi*(v-.5f);
            return Point(orient(a,.094f+.094f*sn(q),edge(a)+.034f*cs(q)),{},u,v);
        },true);
        for(int i:{-1,1})s.grid(146,14,TOMATO,[&](float u,float v){
            float a=tau*u;
            return Point(orient(a,.094f+i*.094f,edge(a)*v),{},u,2+v);
        },true);
    }
    V shade(Surface h,int px,int py){
        V p=h.p,n=h.n,v=h.view;
        if(h.mat==1){
            float u=float(px)/s.W,b=float(py)/s.H;
            V c=mix(rgb(0xffb22e),rgb(0xffdb75),S(.1f,.95f,b));
            c+=V(5,8,12)*bell((u-.22f)*2.4f)*bell((b-.42f)*1.8f);
            if(v.y>.001f){
                V q=s.cam.f.p-v*(s.cam.f.p.y/v.y);
                float x=q.x-.18f,z=q.z+.025f;
                float contact=S(.185f,.002f,gap[0]);
                float d=x*x+z*z;
                c-=V(42,78,66)*expf(-d*.69f);
                c-=V(65,78,41)*(contact*.9f+.11f)*S(1.58f,.66f,d);
            }
            return c;
        }
        int id=h.mat==SESAME?5:h.mat==CUT?(p.y<base[1]?0:5):h.mat==VEIN?1:h.mat-2;
        V q=layers[id].inverse(p);
        float r=sqrtf(q.x*q.x+q.z*q.z);
        float small=fleck(q*73),middle=fleck(q*21),large=fleck(q*6);
        float a=clamp(dot(unit(V(-.75f,1.f,.68f)),n),-1.f,1.f);
        float fac=pos(dot(n,v));
        float rim=powf(1-fac,3.3f);
        float back=pos(dot(n,unit(V(1,.45f,-.53f))));
        float key=pos(dot(n,unit(v+unit(V(-.70f,.91f,.47f)))));
        float fill=.72f+.26f*a+.065f*n.y+.08f*back;
        float occlude=0;
        if(id<5)occlude=(.22f+.31f*pos(n.y))*expf(-gap[id+1]*4.8f)*S(1.24f,.84f,r);
        if(id>0)occlude+=.30f*expf(-gap[id]*5.f)*pos(-n.y);
        float gloss=0;
        V c;
        if(h.mat==CROWN||h.mat==HEEL){
            float y=h.mat==CROWN?h.v:.88f-h.v;
            float crust=S(-.045f,.27f,y+.04f*middle+.053f*large);
            c=mix(rgb(0xffbc62),rgb(0xc65811),crust);
            c=mix(c,rgb(0xae3c0b),.53f*pos(large+.28f*middle));
            c+=V(20,18,7)*(middle+.47f*small)+white*(8*fleck(q*174));
            c+=rgb(0x230f05)*pos(1-abs(y)*12);
            gloss=(45*powf(key,20)+23*powf(key,65)+55*rim+31*sq(back))*(1+.17f*small);
        }else if(h.mat==CUT){
            c=rgb(0xf2ae5e)+V(33,33,26)*(small+.62f*middle);
        }else if(h.mat==SESAME){
            c=h.c;fill=.84f+.16f*a;gloss=11*key;
        }else if(h.mat==STEAK){
            float roasted=.40f+.56f*middle+.38f*small+.24f*large;
            c=mix(rgb(0x351507),rgb(0xa24e28),sat(roasted));
            c+=V(53,37,13)*pos(small+.2f*middle);
            c*=1-.28f*bell(3.8f*sn(13*q.x+6*q.z+.21f*middle))*pos(n.y);
            gloss=55*powf(key,21)+11*rim+30*powf(back,6);
        }else if(h.mat==CHEESE){
            c=mix(rgb(0xec7700),rgb(0xffd622),S(-.85f,.98f,n.y));
            fill=.84f+.19f*a;
            gloss=63*powf(key,22)+13*back;
        }else if(h.mat==LEAF||h.mat==VEIN){
            c=h.c+V(18,14,5)*(small*.34f+middle+.6f*large);
            c+=V(25,22,6)*(1-h.u)*bell(8*sn(h.v*47+h.u*24));
            fill=.83f+.19f*a;gloss=44*powf(key,13)+13*rim;
        }else{
            float side=S(1.99f,2.03f,h.v);
            float pulp=.5f+.36f*sn(h.u*tau*7+h.v*2)+.1f*middle;
            c=mix(rgb(0xee2010),mix(rgb(0xff4821),rgb(0xff985d),pulp),side);
            c+=V(12,12,6)*(large+.34f*middle);
            fill=.81f+.19f*a+.05f*n.y;
            float glint=pos(dot(n,unit(v+unit(V(-.68f,.23f,.4f)))));
            gloss=106*powf(glint,63)+34*rim+28*back+.45f*sq(key);
            c+=V(24,4,0)*pos(1-n.y);
        }
        c=c*fill+V(1,.83f,.57f)*gloss;
        c*=1-occlude;
        return c+V(9,4,2);
    }
    void print(){
        bread();lettuce();grill();cheddar();tomato();
        s.develop([&](Surface h,int x,int y){return shade(h,x,y);});
        for(int i=0;i<s.w*s.h;i++)s.color[i]+=white*randpm(i,401)*.8f;
        s.emit();
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 64;
    int w=atoi(argv[2]),h=atoi(argv[3]),a=atoi(argv[4]),k=atoi(argv[5]);
    for(int f=a;f<a+k;f++){Stage s(w,h,2,f/143.f,'a');Stack(s,f).print();}
}
