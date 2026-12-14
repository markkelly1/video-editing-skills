// The breach. All dimensions are in the same world as the descending type.
#include "type.hpp"
const V jade(.023f,1.f,.314f),ice(.35f,1.37f,1.22f),mint(.65f,1.48f,.91f);
struct Ring {
    V o,T,U,R;
    float h,w;
    V skin(float v,float lift=0)const{return o+U*((h+lift)*sinf(v))+R*((w+lift)*cosf(v));}
    V normal(float v)const{return norm(U*(w*sinf(v))+R*(h*cosf(v)));}
};
struct Arc {
    float t;
    V backbone(float u)const{
        float dt=t-2.91f;
        float distance=2.18f*dt+.201f*dt*dt*dt+3.04f*s(4.78f,5.88f,t)+(4.f-8.6f*u);
        const float R=8.95f;
        float a=clamp(distance/R,-1.32f,1.32f);
        float beyond=distance-a*R;
        float flex=wave(3.9f*t-6.f*u);
        return {R*sinf(a)+beyond*cosf(a),.72f+R*(cosf(a)-1)-beyond*sinf(a)+(.14f+.92f*u*u*u)*(2*flex-1),
                -.44f-.62f*cosf(distance*.37f)+.14f*distance+.21f*sinf(t*1.8f-5*u)};
    }
    Ring at(float u)const{
        V T=norm(backbone(u-.002f)-backbone(u+.002f)),R=norm(cross(T,Y));
        float roll=.39f*sinf(1.21f*t-2.9f*u)-.39f-(.29f+.24f*s(3.7f,5.0f,t))*s(.7f,1.f,u);
        R=rot(R,T,roll);V U=cross(R,T);
        float shape[]={.018f,.677f,.878f,1.f,1.051f,1.064f,1.036f,1,.94f,.848f,.77f,.671f,.565f,.47f,.384f,.32f,.255f,.20f,.165f,.134f,.09f};
        const float q=clamp(u*20.f,0.f,19.9999f);int j=q;
        float a=shape[max(0,j-1)],b=shape[j],c=shape[j+1],d=shape[min(j+2,20)];
        float h=mix(b,c,q-j)+.5f*(q-j)*(1-(q-j))*mix(2*b-a-c,2*c-b-d,q-j);
        float w=h*(1.08f-.45f*s(.54f,.94f,u))+.17f*bell((u-.043f)*16);
        if(u<.05f){h=.677f*sqrtf(sat(u*20));w=.898f*sqrtf(sat(u*20));}
        return {backbone(u),T,U,R,h,w};
    }
};
struct Scene{
    Film& f; Font& alphabet; float t;
    Arc path{t};
    V shell(V p,V n,float u,float v){
        float skin=sinf(v),rim=powf(1.f-abs(dot(n,norm(f.cam.eye-p))),2.4f);
        float light=sat(.37f+.54f*dot(n,norm({-.17f,.8f,-.5f})));
        float stripes=wave(39*p.x+3*sinf(11*p.z+t)+2.7f*sinf(4*p.y+2*t));
        float ripple=powf(wave(12*u-3.3f*t+sin(v)),5);
        float arc=bell((u-.41f-fmodf(t*.44f,1.9f)+.6f)*9);
        V c={.002f,.026f,.04f};
        c+=V(.002f,.106f,.11f)*(light*(.44f+.56f*stripes)+.37f*ripple);
        c+=V(.01f,.55f,.64f)*(rim*(.25f+.91f*light)+.22f*arc);
        c+=V(.03f,.22f,.24f)*s(-.02f,-.75f,skin)*s(.83f,.54f,u);
        return c;
    }
    template<class F>void cord(int n,F fn,float rad,V c){
        f.tube(n,6,[&](float u){return std::pair{fn(u),rad*(.18f+.82f*s(0.f,.055f,u)*s(1.f,.93f,u))};},
               [&](V p,V N,float x,float y){return c*(.73f+.27f*dot(N,norm(f.cam.eye-p)));});
    }
    // Both flippers and the two lobes of the tail foil bend about local ribs.
    void foil(int side,bool fluke){
        Ring r=path.at(fluke?.954f:.338f);
        auto sheet=[&](float u,float v){
            float angle=pi*v;
            float motion=.51f*sinf(t*2.72f-.94f*u);
            V center,axis,normal;
            float w,h;
            if(fluke){
                axis=r.T;
                normal=r.U;
                center=r.o+r.R*(side*u*2.04f)-r.T*(.16f+.83f*u*u)+r.U*((motion+.22f)*u*u);
                w=(.42f+.33f*sinf(u*pi))*(1-.98f*powf(u,2.4f))*(1-.33f*bell(u*15));
                h=.134f*(1-u*u)+.01f;
            }else{
                float phi=-.32f+.61f*sinf(1.79f*t+side*.33f-.83f*u)-.21f*u;
                V L=r.R*(side*cosf(phi))+r.U*sinf(phi);
                center=r.o+r.R*(side*.77f)-r.U*.32f+L*(2.38f*u)-r.T*(1.8f*u+.46f*u*u);
                axis=norm(r.T+L*(.53f+.37f*u));normal=norm(r.U*cosf(phi)-r.R*(side*sinf(phi)));
                w=.36f*powf(sat(1-u),.43f)*(.8f+.56f*sinf(pi*u))*(1+.049f*sinf(u*69));
                h=.124f*sqrtf(1-u)+.01f;
            }
            V p=center+axis*(cosf(angle)*w)+normal*(sinf(angle)*h);
            return p;
        };
        f.mesh(98,26,[&](float u,float v){
            V p=sheet(u,2*v);float border=powf(abs(cosf(v*tau)),11.f);
            return RayVertex{p,V(.012f,.105f,.153f)+V(.15f,.82f,.73f)*(.61f*border+.17f*wave(102*u)+.52f*quart(u))};
        });
        for(int j=0;j<=4;j++)cord(64,[&](float u){return sheet(u,j*.25f);},j==0?.014f:.009f,j==0?mint:ice*.56f);
    }
    void whale(){
        Ring r;
        f.mesh(237,98,[&](float u,float v){
            if(v==0)r=path.at(u);
            V p=r.skin(tau*v);return RayVertex{p,shell(p,r.normal(tau*v),u,tau*v)};
        });
        for(int side:{-1,1}){
            foil(side,false);foil(side,true);
            // A bright pleat below a dark lip, and rows of raised tubercles.
            auto jaw=[&](float v,float drop){
                auto b=path.at(.003f+.281f*v);
                float a=.066f+.12f*sinf(v*pi)-.125f*v+drop;
                return b.skin(side<0?pi-a:a,.017f);
            };
            cord(106,[&](float v){return jaw(v,.015f);},.040f,V(.002f,.015f,.011f));
            cord(106,[&](float v){return jaw(v,-.035f);},.019f,mint);
            for(int j=0;j<9;j++){
                cord(90,[&](float v){
                    float u=.017f+.48f*v+.013f*j*v;
                    float a=-.073f-.152f*j+.119f*sinf(pi*v)-.16f*v;
                    return path.at(u).skin(side<0?pi-a:a,.019f);
                },.0096f,ice*(.64f-.034f*j));
            }
            for(int i=0;i<17;i++){
                V pt=jaw(.06f+.88f*i/17.f,.136f+.078f*rnd(766+i));
                f.mote(pt,.029f+ .046f*rnd(i+188),mint,.56f);
            }
            auto b=path.at(.262f);
            V p=b.skin(side<0?pi-.173f:.173f,.013f);
            f.ellipsoid(p,b.T*.135f,b.U*.115f,b.R*.084f,20,[&](V pt,V N){
                float d=len(pt-p);
                return V(.002f,.022f,.021f)+V(.62f,1.f,.45f)*(.8f*bell((d-.108f)*160));
            });
            f.mote(p+b.R*(side*.091f)+b.U*.015f,.047f,white,1.6f);
        }
        // Raised glowing movable type runs in long sentences on the turning flanks.
        for(int i=0;i<67;i++){
            float u=.036f+.0134f*i;
            Ring b=path.at(u);
            int count=max(9,int(b.h*tau/.149f));
            for(int j=0;j<count;j++){
                float v=tau*j/count;
                V p=b.skin(v,.022f),N=b.normal(v);
                if(dot(N,f.cam.eye-p)<0)continue;
                if(u<.28f&&sinf(v)<.25f)continue;
                if(u<.55f&&sinf(v)<0)continue;
                unsigned key=i*17871+j*205;
                float g=wave(22*u+v*1.3f-t*4.5f);
                V col=mix(jade,ice,.74f)*((.084f+.42f*rnd(key+8))*(.46f+1.4f*g*g)+.18f*sat(N.y));
                alphabet.cast(f,p,b.T,norm(cross(N,b.T)),.115f,col,key,.95f);
            }
        }
        // Dorsal fin with a hooked leading edge.
        f.mesh(42,22,[&](float u,float v){
            float a=.581f+.091f*u+.061f*(1-u)*(.5f+.5f*cosf(tau*v));
            Ring b=path.at(a);
            return RayVertex{b.skin(pi*.5f+sinf(tau*v)*.17f*(1-u),.36f*u-.018f),
                             V(.01f,.16f,.132f)+ice*(.65f*sq(cosf(tau*v))+.25f*u)};
        });
    }
    void curtain(int layer,float z,float pitch,float spacing,float coverage,float intensity){
        int count=ceilf(16/spacing);
        for(int col=-count;col<count;col++){
            unsigned a=(col+250)*27187u+layer*875225u;
            if(rnd(a+71)>coverage)continue;
            float x=(col+rnd(a+1)*.7f)*spacing,depth=z+(rnd(a+26)-.5f)*1.5f;
            auto proj=f.project(V(x,0,depth));
            if(proj.x< -f.W*.06f||proj.x>1.06f*f.W)continue;
            float ecc=abs(proj.x/f.W-.5f);
            float gain=intensity*(.48f+.59f*rnd(a+91));
            if(layer>3)gain*=mix(.23f,1.f,s(.23f,.48f,ecc));
            float speed=(.56f+.78f*rnd(a+2))*pitch*4;
            float scroll=t*speed;
            float head=t*(6.51f+6.64f*rnd(a+5))+rnd(a+7)*80;
            float period=18+floorf(22*rnd(a+11));
            float phase=2*pi*rnd(a+77);
            float angle= .12f*sinf(phase+t*.83f);
            V E=rot(X,Y,angle);
            for(int j=-80;j<=53;j++){
                float y=(-j+rnd(a+14))*pitch-scroll;
                if(y< -9||y>9)continue;
                float behind=period*fract((head-j)/period);
                if(behind>period-1.68f)behind-=period;
                float on=s(.87f,.07f,behind/period)*s(-1.68f,0.f,behind);
                if(on<=.001f)continue;
                unsigned k=a+13849u*(j+70);
                float pulse=s(-1.68f,0.f,behind)*bell(behind*.76f)+.26f*bell((behind-1.36f)*.52f);
                float power=(.34f+.59f*rnd(k+12))*on;
                float hit=(.19f+.81f*wave(j*.96f+phase-3*t));
                float level=gain*(power+1.04f*pulse)*(.91f+.14f*hit);
                V colour=mix(jade,mint,clamp(pulse*1.12f,0.f,1.f))*level;
                float size=pitch*.777f;
                if(layer>3){size*=1.06f;}
                unsigned character=k+int((t*.34f+rnd(k+88))*1.57f)*2897u;
                V p={x,y,depth};
                alphabet.cast(f,p,E,Y,size,colour,character,.89f);
                if(pulse>.1f)f.mote(p-Z*.017f,pitch*.83f,colour,.164f*pulse);
            }
        }
    }
    void spray(){
        // Impact times travel from the jaw to the tail. Departing characters roll freely.
        for(int i=0;i<1330;i++){
            unsigned a=57913u*i+17u;
            float launch=.11f+5.66f*rnd(a+86),age=t-launch;
            if(age<0||age>1.63f)continue;
            float u=clamp((launch-1.18f)*.245f+.45f*(rnd(a+4)-.5f),.013f,.997f);
            Ring r=Arc{launch}.at(u);float v=pi*(.12f+.79f*rnd(a+8));
            V p=r.skin(v,.038f);
            V vel={-.65f+3.7f*(rnd(a+9)-.5f),1.1f+3.67f*rnd(a+10),1.89f*cosf(v)+.78f*(rnd(a+40)-.5f)};
            p+=vel*age-Y*(5.7f*age*age);
            float g=s(1.56f,.55f,age)*s(0.f,.066f,age);
            V N=norm(V{rnd(a+61)-.5f,rnd(a+62)-.5f,rnd(a+63)-.5f});
            float ang=age*(3.3f+6.7f*rnd(a+12));
            float em=.056f+.152f*sq(rnd(a+78));
            if(rnd(a+76)<.67f)alphabet.cast(f,p,rot(X,N,ang),rot(Y,N,ang),em,mix(mint,jade,age*.65f)*g,a);
            else f.mote(p,em*.262f,ice,g*1.23f);
        }
    }
    void draw(){
        float drift=sin((t-2.85f)*.64f),pan=1.72f*drift+.42f*s(1.1f,2.9f,t)-.36f*bell((t-1.96f)*1.37f);
        f.aim({pan-.68f+.21f*t,.08f+.34f*sinf(t),-13.64f+.42f*drift},{pan,.04f+.11f*cosf(2*t),0},1.485f);
        f.sky([&](V d,int,int){return V(.0009f,.005f,.009f)+V(.0f,.046f,.029f)*bell(d.x*3-.83f)*bell(d.y*3-.5f);});
        curtain(0,11.f,.291f,.29f,.75f,.195f);
        curtain(1,5.7f,.292f,.325f,.82f,.376f);
        curtain(2,2.6f,.338f,.405f,.91f,.721f);
        whale();
        spray();
        f.read();
        // Foreground type emits light through the nearer optical plane. It never punches a dark hole.
        vector<V> back(f.img.size());
        back.swap(f.img); f.clear();
        curtain(4,-3.4f,.384f,.447f,.38f,.934f);
        curtain(5,-6.7f,.413f,.521f,.216f,.76f);
        f.read();
        for(int y=0;y<f.h;y++)for(int x=0;x<f.w;x++){
            int i=y*f.w+x;
            V col=f.img[i];
            if(x>0&&x<f.w-1&&y>0&&y<f.h-1)
                col=.38f*col+.155f*(f.img[i-1]+f.img[i+1]+f.img[i-f.w]+f.img[i+f.w]);
            back[i]+=col*(1.f-.85f*s(.12f,.45f,luma(back[i])));
        }
        back.swap(f.img);
    }
};
int main(int argc,char** argv){
    if(argc!=6)return 2;
    int W=atoi(argv[2]),H=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
    Font alphabet;
    for(int frame=first;frame<first+n;frame++){
        Film f(W,H,2);
        Scene{f,alphabet,frame/24.f}.draw();
        f.glow(.141f,.56f,max(1,W/440));f.glow(.184f,.48f,max(3,W/108));
        f.print(frame,.003f,.51f);
    }
}
