// The branch carried home. Painted seeds follow the grain of fur, bark and leaves.
#include "stage.hpp"
using namespace art;
enum{PAPER=1,HIDE,NECK,HEAD,HOOF,LEG,INK,EYE,EAR,BRANCH,LEAF,SEED};
constexpr V navy=rgb(0x183243),dark=rgb(0x1e2229),bone=rgb(0xffeda4),red=rgb(0xc53819),
 saffron=rgb(0xffab19),turquoise=rgb(0x108c99),teal=rgb(0x047f7d),blue=rgb(0x144ba0);
struct Grove{
    Stage&s;float t,raise,bend;
    Frame head;
    V hips,base;
    Grove(Stage&stage):s(stage),t(s.t){
        raise=S(.048f,.427f,t)-.117f*S(.439f,.66f,t)+.072f*S(.71f,.93f,t);
        
        bend=.192f*bell((t-.344f)*8.9f)+.031f*sn(t*13.8f);
        s.cam=View(s.W,s.H,{-.93f+2.12f*t,.158f,14.5f},{0,.01f,0},2.475f+.075f*sn(t*4.3f));
        hips={.855f+.034f*sn(t*8),-.235f+.018f*sn(t*11),-.048f};
        base={-.631f+.053f*raise,-.251f+.073f*raise,.004f};
        head=pose({-1.61f+.305f*raise,.019f+.534f*raise,.151f+.063f*sn(t*9)},-.144f+.46f*raise,-.081f,.748f-.559f*raise-.085f*sn(t*7));
    }
    template<class Fn, class Rad>void swept(int m,V color,int n,Fn line,Rad radius,float depth=1){
        s.grid(n,26,m,[&](float u,float v){
            V e=unit(line(min(1.f,u+.002f))-line(max(0.f,u-.002f)));
            V up=unit(cross(Z,e)),f=cross(e,up);
            float a=(v-.5f)*tau;
            return Point(line(u)+(up*sn(a)+f*cs(a)*depth)*radius(u),color,u,a/tau);
        },false,true);
    }
    void trunk(){
        swept(HIDE,blue,68,[&](float u){return mix(base-X*.291f,hips+X*.474f,u)+Y*(.054f*sn(pi*u));},
        [&](float u){return powf(pos(sn(pi*u)),.40f)*(.451f+.054f*cs(tau*u)+.049f*bell((u-.784f)*9));},.721f);
        swept(NECK,red,58,[&](float u){return cubic(base+V(.317f,-.091f,0),base+V(-.401f,-.193f,.04f),head(.30f,-.166f,0),head(-.044f,.048f,0),u);},
        [&](float u){return (.419f-.287f*u)*sqrt(S(0,.215f,u))*(1-S(.922f,1.f,u));},.808f);
        // Hindquarters, hocks, fetlocks and paired dark hooves.
        for(int q:{-1,1})for(int d:{-1,1}){
            float step=q<0&&d>0?S(.051f,.39f,t):0;
            float lift=q<0&&d>0?max(0.f,bend):0;
            V root=(q<0?base:hips)+V(.024f*d,q<0?-.16f:-.064f,d*(q<0?.105f:.155f));
            V hoof=V(q<0?-.627f-.297f*d-.259f*step:.922f+.236f*d,-1.366f+.96f*lift,d*.233f);
            V hock=mix(root,hoof,.572f)+V(q>0?.24f:-.021f-.9f*lift,.04f,0);
            V stifle=mix(root,hock,.59f)+V(q>0?-.31f:.042f,-.042f,0);
            V ankle=hoof+V(.046f,.103f,0);
            V color=d>0?turquoise:blue;
            swept(LEG,color,37,[&](float u){return cubic(root+Y*.075f,root,stifle,hock,u);},[&](float u){return (.052f+(q>0?.205f:.107f)*(1-u))*S(0,.19f,u);});
            swept(LEG,color,33,[&](float u){return cubic(hock, mix(hock,ankle,.461f),ankle+Y*.013f,ankle-Y*.043f,u);},[](float u){return .041f+.018f*cs(pi*u)*cs(pi*u);});
            orb(s,hock,{.058f,.061f,.049f},color,INK,19);
            swept(HOOF,navy,13,[&](float u){return mix(ankle+V(.012f,.012f,0),hoof+V(-.134f,-.006f,0),u);},[](float u){return .073f*powf(pos(sn(u*pi)),.837f);});
        }
        swept(EAR,saffron,22,[&](float u){return cubic(hips+V(.32f,.148f),hips+V(.561f,.122f),hips+V(.746f,.158f+.184f*sn(15*t)),hips+V(.83f,.368f+.226f*sn(15*t)),u);},
            [](float u){return .105f*powf(pos(sn(pi*u)),.762f);});
    }
    void muzzle(){
        s.F=head;
        swept(HEAD,saffron,55,[](float u){return cubic(V(-.615f,-.094f,0),V(-.316f,-.159f,.0f),V(-.194f,.018f,0),V(.198f,.033f,0),u);},
         [](float u){return (.107f+.118f*bell((u-.717f)*4.72f))*S(0,.081f,u)*sqrt(pos(1-sq(sq(sq(sq(u))))));},.851f);
        orb(s,{-.575f,-.076f,0},{.075f,.055f,.069f},dark,INK,23);
        for(int q:{-1,1}){
            V h={-.081f,.033f,.159f*q};
            orb(s,h,{.088f,.062f,.024f},navy,INK,27);
            orb(s,h+Z*(.012f*q),{.075f,.049f,.025f},bone,EYE,26);
            orb(s,h+Z*(.027f*q)-X*.014f,{.041f,.044f,.024f},dark,INK,24);
            orb(s,h+V(-.027f,.015f,.05f*q),{.01f,.01f,.008f},bone,EYE,14);
            arc(s,{-.552f,-.131f,.087f*q},{-.49f,-.18f,.104f*q},{-.343f,-.117f,.12f*q},.009f,dark,INK,21);
            V ear={.394f+.064f*q,.318f-.141f*q+.057f*sn(14*t),.167f*q};
            swept(EAR,red,31,[&](float u){return mix(V(.069f,.08f,.094f*q),ear,u)+Y*(.044f*sn(pi*u));},[](float u){return .084f*powf(pos(sn(u*pi)),.784f);},.71f);
        }
        s.F={};
    }
    void shoot(V foot,V tip,float r,float q,float seed){
        V e=unit(tip-foot);
        float grow=S(q-.33f,q+.187f,t);
        V end=mix(foot,tip,.12f+.88f*grow);
        V mid=mix(foot,end,.5f)+V(.02f,.044f,.035f*sn(seed));
        swept(BRANCH,navy,22,[&](float u){return mix(mix(foot,mid,u),mix(mid,end,u),u);},[&](float u){return r*(1-.91f*u);});
        for(int i=0;i<5;i++){
            float u=.34f+.145f*i;
            V stem=mix(mix(foot,mid,u),mix(mid,end,u),u);
            float side=i%2?-1:1;
            float leaf=S(q-.196f+.017f*i,q+.087f+.036f*i,t);
            if(leaf<=.02f)continue;
            V aim=yaw(roll(e,side*(.75f+.22f*sn(i*3+seed))*(i==4?.012f:1)),.72f*sn(seed+t*8+u));
            V tip=stem+aim*(.21f+.036f*sn(seed*13+i))*leaf;
            float color=noise(i,int(seed*35));
            V pigment=color<.251f?red:color<.51f?saffron:color<.868f?teal:blue;
            swept(LEAF,pigment,14,[&](float z){return mix(stem,tip,z)+Y*(.023f*leaf*sn(pi*z));},[&](float z){return .065f*powf(pos(sn(pi*z)),.858f)*leaf;},.48f);
        }
    }
    void crown(){
        for(int d:{-1,1}){
            V root=head(.04f,.153f,d*.072f);
            
            V top={-1.04f+.15f*d,.831f+.083f*d-.195f*(1-raise),.113f+d*.147f};
            V end=d<0?V(1.899f,.719f,-.252f):V(-1.975f,1.066f,.372f);
            auto trunk=[&](float u){
                V p=cubic(root,top+V(.061f,0,0),d<0?V(.394f,1.017f,-.136f):V(-1.36f,1.189f,.245f),end,u);
                return p+V(.03f*sn(8*u+7*t),(.126f*sn(u*7.42f+5*t)*u-.231f*(1-raise))*.58f,0)*sn(u*pi);
            };
            swept(BRANCH,navy,66,trunk,[&](float u){return .057f*(1-.82f*u);});
            int count=d<0?17:5;
            for(int i=0;i<count;i++){
                float u=.338f+i*.652f/(count-1),side=i%2?-1:1;
                V start=trunk(u);
                if(d<0&&side<0&&u<.538f)continue;
                float h=d<0?side*(.33f+.119f*cs(10*u)):.24f+.125f*sn(u*9);
                V p=start+V((d<0?.276f:-.202f)+.173f*sn(i*5),h,.146f*cs(i));
                p.y=min(1.314f,max(.42f,p.y));
                if(d>0){p.x=max(-2.268f,p.x);if(i==count-1)p=start+V(-.197f,.065f,.023f);}
                shoot(start,p,.025f,.218f+u*.505f,5.f*d+9.3f*i);
            }
        }
    }
    V seed(Surface h){
        V p=h.p,c=h.c;
        float u=h.u,v=h.v;
        float pigment=fb(59*u,44*v);
        u+=.0016f*pigment;v+=.0012f*pigment;
        float a=abs(v);
        if(h.mat==HIDE||h.mat==NECK||h.mat==HEAD){
            bool body=h.mat==HIDE;
            float U=u*(body?26:17);
            float Vv=(v+.049f*sn(u*7.43f)+.036f*sn(u*4.14f+v*10))*(body?34:23);
            float row=floorf(Vv),y=frac(Vv)-.5f;
            float x=frac(U+.53f*row+.47f*y)-.5f;
            V under=body?turquoise:h.mat==NECK?saffron:red;
            V over=body?bone:h.mat==NECK?bone:navy;
            float wave=cs(Vv*.98f);
            c=mix(c,under,S(-.62f,-.5f,wave)*.876f);
            c=mix(c,navy,S(.407f,.497f,abs(y))*.86f);
            float dash=1-S(.9f,1.13f,hypotf(x*5.43f,y*2.94f));
            c=mix(c,over,dash);
            float pip=hypotf((abs(x)-.379f)*11.f,(y-.186f)*7.72f);
            c=mix(c,body?bone:navy,S(1.19f,.79f,pip));
            if(body){
                float path=abs(v-.072f*sn(6.69f*u)-.05f);
                c=mix(c,navy,S(.042f,.037f,path));
                c=mix(c,red,S(.031f,.029f,path));
                c=mix(c,bone,S(1.13f,.9f,hypotf(path*61,(frac(22*u)-.5f)*3)));
            }
        }else if(h.mat==LEAF||h.mat==EAR){
            float vein=1-S(.108f,.214f,abs(frac(8*u-6*a)-.5f));
            float stem=1-S(.012f,.032f,a);
            c=mix(c,bone,sat(vein*.65f+stem));
        }else if(h.mat==BRANCH||h.mat==LEG){
            float dot=1-S(.905f,1.15f,hypotf((frac(u*(h.mat==LEG?10:15))-.5f)*4.29f,(frac(v*5)-.5f)*4.06f));
            c=mix(c,h.mat==LEG?bone:saffron,dot);
        }
        float fade=S(.06f,.48f,dot(h.n,h.view));
        float edge=h.mat==EYE?1:fade;
        c=mix(dark,c,edge);
        c*=.924f+.092f*pos(dot(h.n,unit(V(-.82f+.68f*t,.47f,1))));
        return c+white*(7*pigment);
    }
    void draw(){
        s.def=rgb(0xfff4dc);
        trunk();muzzle();crown();
        s.develop([&](Surface h,int,int){return seed(h);});
        for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
            int k=y*s.w+x;float u=x*1.f/s.w,v=y*1.f/s.h;
            float grain=fb(500*u,247*v)*6+fb(56*u,34*v)*3;
            V c=s.color[k];
            float z=s.z[k];
            float ink=0;
            for(int i:{-1,1,s.w,-s.w})ink=max(ink,S(.00015f,.00079f,z-s.z[clamp(k+i,0,s.w*s.h-1)]));
            c=mix(c,dark,.78f*ink);
            float light=bell((u+.326f*v-.08f-t)*2.96f);
            s.color[k]=c*(.967f+.034f*light)+white*(grain+2*randpm(k));
        }
        s.emit();
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 64;
    int w=atoi(argv[2]),h=atoi(argv[3]),a=atoi(argv[4]),k=atoi(argv[5]);
    for(int f=a;f<a+k;f++){Stage s(w,h,2,f/143.f,'a');Grove(s).draw();}
}
