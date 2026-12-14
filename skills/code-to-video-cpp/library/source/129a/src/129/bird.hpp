#pragma once
#include "lattice.hpp"

const V ink{.001f,.009f,.044f}, turquoise{.003f,.822f,1.31f}, cobalt{.023f,.169f,1.021f}, gold{1.38f,.491f,.029f};
const V cream{1.164f,.989f,.651f}, red{1.205f,.108f,.015f}, blue{.047f,.465f,1.29f};
struct Flight {
    float t;
    float dive=s(1.23f,2.55f,t),rise=s(3.061f,4.413f,t);
    float folded=s(1.331f,2.131f,t)-s(3.061f,3.847f,t);
    float lift=s(4.217f,6.08f,t);
    float heave=.077f*sinf(7.6f*t+.49f)*(1-folded);
    float yaw=-.296f+.188f*dive+.289f*rise-.266f*lift;
    float nod=-.334f-.334f*s(.33f,.91f,t)+.164f*s(1.1f,1.5f,t)-.744f*dive+1.076f*rise+.084f*lift;
    float pitch=-.119f-1.019f*dive+1.357f*rise-.166f*lift+.039f*sinf(6.361f*t);
    V G={.103f+.306f*s(.17f,.99f,t)+.296f*dive+1.027f*rise+1.046f*lift,
        -.004f-.314f*s(.23f,1.031f,t)+.123f*s(.97f,1.45f,t)-1.988f*s(1.442f,2.824f,t)+2.345f*s(2.915f,4.574f,t)+.267f*lift+heave,
        -.118f+.153f*sinf(1.2f*t)};
    V F=norm(V{cosf(yaw)*cosf(pitch),sinf(pitch),sinf(yaw)*cosf(pitch)});
    V R=norm(cross(F,Y)),U=cross(R,F);
    V H=norm(V{cosf(yaw)*cosf(nod),sinf(nod),sinf(yaw)*cosf(nod)}),Vh=cross(R,H);
    V head=G-H*1.284f+Vh*.038f;
    V body=head-F*.671f-U*.197f;
    float beat=6.15f*t+2.655f-2.65f*s(2.11f,3.61f,t)-2.391f*lift;
};
struct Piece{
    Lattice& grid; float t;
    Flight k{t};
    template<class Fun>void orb(V p,V a,V b,V c,Fun colour,int n=46,float gain=1.f){
        for(int i=0;i<=n;i++){
            float u=cosf(pi*i/n),r=sinf(pi*i/n);
            int m=max(3,int(2*n*r));
            for(int j=0;j<m;j++){
                float v=cosf(tau*j/m)*r,w=sinf(tau*j/m)*r;
                V N=norm(a*(u/len2(a))+b*(v/len2(b))+c*(w/len2(c)));
                V q=p+a*u+b*v+c*w;
                float rim=.564f+.439f*sat(-N.z)+.147f*sat(N.y);
                grid.excite(q,colour(u,v,w,N)*(rim*(1-.786f*s(-.09f,.36f,N.z))),gain);
            }
        }
    }
    void body(){
        auto& [F,U,R]=axes; // Local orientation at the breast.
        orb(k.body,F*.993f,U*.604f,R*.503f,[&](float x,float y,float z,V n){
            float cheek=s(.193f,.022f,y-.468f*x);
            V c=mix(mix(cobalt,turquoise,s(.11f,.87f,y)),mix(red,gold,s(-1.f,.5f,x)),cheek);
            c=mix(c,cream,s(.56f,.86f,x)*s(-.028f,-.16f,y));
            return c;
        },77);
        // Fan of short graduated rectrices.
        for(int i=-3;i<=3;i++)for(int n=0;n<=38;n++)for(int j=-3;j<=3;j++){
            float u=n/38.f;
            V p=k.body-F*(.626f+u*(.931f-.042f*abs(i)))+U*(.062f-.271f*u+.089f*wave(k.beat-.79f*u)*u)
                +R*(i*(.062f+.045f*u)+.017f*j);
            grid.excite(p,mix(cobalt,turquoise,i%2?.21f:.75f),.928f);
        }
        orb(k.head,k.H*.554f,k.Vh*.481f,R*.516f,[&](float x,float y,float z,V N){
            float a=wave(x*39.f+y*9.f);
            V c=mix(cobalt,turquoise,.29f+.47f*s(.28f,.87f,y)*a);
            if(y<-.386f-.27f*x&&x>-.66f)c=cream;
            if(y<.14f&&y>-.52f&&x<.02f&&x>-.76f)c=mix(red,gold,.43f);
            if(x<-.46f&&y<-.066f&&y>-.57f)c=cream;
            if(abs(y-.088f)<.12f&&x>-.31f)c=ink;
            float eye=sq((x-.303f)/.324f)+sq((y-.14f)/.361f);
            if(eye<1.19f)c=turquoise*.653f;
            
            if(eye<.96f)c=ink;
            return c;
        },65);
        for(int i=0;i<7;i++){
            for(int j=0;j<=16;j++){
                float u=j/16.f;
                V p=k.head-k.H*(.17f+.394f*u)+k.Vh*(.263f+.066f*wave(float(i)*1.67f)-.081f*u)
                   +k.R*((i-3)*.066f);
                grid.excite(p,(i%2==0?turquoise:cobalt)*.78f);
            }
        }
        // Two separate tapered mandibles with a small opening at the strike.
        for(int sign:{-1,1}){
            float gape=.059f*bell((t-2.344f)*6.11f);
            for(int i=0;i<=70;i++)for(int j=0;j<22;j++){
                float u=i/70.f,a=tau*j/22;
                float radius=.151f*(1-u)+.022f;
                V p=k.head+k.H*(.313f+1.179f*u)+k.R*(cosf(a)*radius)
                   +k.Vh*(-.058f+sign*(radius*.42f+gape*u)+sinf(a)*radius*.39f);
                grid.excite(p,sign>0?V(.152f,.656f,1.12f):V(.963f,.372f,.121f),.94f);
            }
        }
        for(int sign:{-1,1})for(int j=-1;j<=1;j++)for(int i=0;i<=19;i++){
            float u=i/19.f;
            V p=k.body-F*(.338f+.297f*u)-U*(.29f+.22f*u-.073f*sq(u))
               +R*(sign*.135f+.048f*j*u);
            grid.excite(p,red,.72f);
        }
    }
    struct Axes {V F,U,R;};
    Axes axes{k.F,k.U,k.R};
    void wing(int sign){
        // Shoulders, wrists and primary feathers travel on successively delayed arcs.
        auto coords=[&](float u,float v){
            float phi=.296f+.834f*sinf(k.beat-.711f*u-.29f*v);
            phi+=.087f*sign;
            float spread=1-.91f*k.folded;
            V across=k.R*(sign*cosf(phi))+k.U*sinf(phi);
            V shaft=mix(across,-.48f*k.F,k.folded);
            float elbow=.37f*sinf(pi*u);
            return k.body+k.U*(.091f+.152f*k.folded)+k.F*.126f+k.R*(sign*.229f)
                  +shaft*(u*1.344f)+k.F*(spread*elbow-u*u*.184f)
                  +k.U*(.058f*sq(v)-.09f*v)*spread;
        };
        // Rows of overlapping flight feathers, from warm shoulder to bright blue tips.
        for(int j=0;j<17;j++){
            float sector=j/16.f;
            float base=.097f+.69f*sector;
            float reach=.19f+.342f*powf(sector,2.27f);
            float length=(.856f+.662f*sector)*(1-.738f*k.folded);
            length*=.942f+.074f*wave(j*2.11f);
            for(int i=0;i<=58;i++){
                float u=i/58.f,v=base+reach*u;
                float spread=(1-.841f*powf(u,4))*(.046f+.039f*u);
                for(int m=-4;m<=4;m++){
                    V p=coords(v+m*spread/4.f,u)-k.F*(length*u);
                    float vein=(j%2?.154f:.679f)+.164f*wave(j*.83f);
                    V colour=mix(cobalt,turquoise,vein);
                    if(u<.312f)colour=mix(cobalt,blue,.81f);
                    if(u>.935f)colour=mix(blue,turquoise,.89f);
                    if(m==0&&u>.37f)colour=turquoise*.76f;
                    if(u>.43f&&u<.54f)colour=mix(cobalt,blue,.256f);
                    grid.excite(p,colour*(sign<0?1.08f:.874f),.914f);
                }
            }
        }
        for(int i=0;i<=43;i++)for(int j=0;j<=26;j++){
            float u=i/43.f,v=j/26.f;
            V p=coords(u*.876f,v)-k.F*(v*.617f-.121f*(1-u));
            V c=mix(blue,turquoise,.47f+.48f*wave(34*u+8*v));
            grid.excite(p,c*(sign<0?1.14f:.781f),.92f);
        }
    }
    void fish(){
        constexpr float strike=2.545f;
        V grip=Flight{strike}.G;
        float contact=s(strike-.57f,strike,t);
        V p=t<strike?mix(V{2.648f-.678f*t,-1.784f+.128f*sinf(3.43f*t),-.052f},grip,contact):k.G;
        V T=norm(mix(-X,k.H.y*X-k.H.x*Y,contact)+Z*(.276f*sinf(t*4)));
        V N=norm(cross(Z,T)),B=cross(T,N);
        orb(p,T*.429f,N*.194f,B*.137f,[&](float x,float y,float z,V n){
            if(sq(x-.638f)+sq(y-.23f)<.127f)return ink;
            return mix(V(1.521f,.128f,.23f),V(1.441f,1.095f,.063f),s(-.84f,.39f,y));
        },34);
        for(int i=0;i<27;i++)for(int j=-11;j<=11;j++){
            float u=i/26.f,v=j/11.f;
            V q=p-T*(.298f+u*(.273f+.123f*abs(v)))+N*(v*(.031f+u*.184f)+u*.051f*sinf(14*t))+B*(u*.101f*sinf(14*t));
            grid.excite(q,mix(gold,red,u),.91f);
        }
        for(int i=0;i<10;i++)for(int j=0;j<10;j++){
            float u=i/9.f,v=j/9.f;
            grid.excite(p-T*(.22f*u)+N*(.155f+.112f*u*v),gold,.837f);
        }
        V eye=p+T*.249f+N*.038f;
        for(int key:grid.active){
            V a=Lattice::at(key)-eye;
            if(len2(a)<.042f){
                float d=sq(dot(a,T))+sq(dot(a,N));
                grid.volume[key].rgb*=.016f+.984f*s(.0031f,.0093f,d);
            }
        }
    }
    void water(){
        float impact=2.169f,leap=3.639f;
        for(int j=-22;j<=22;j+=2)for(int i=-58;i<=58;i++){
            float x=i*Lattice::pitch,z=j*Lattice::pitch;
            float d=sqrtf(sq(x-.664f)+sq(z));
            float r1=d-(t-impact)*2.14f,r2=d-(t-leap)*2.546f;
            float wave1=s(impact,impact+.213f,t)*bell(r1*2.18f),wave2=s(leap,leap+.17f,t)*bell(r2*2.76f);
            float y=-1.101f+.043f*sinf(4.36f*x+2.7f*t+4*z)+.17f*wave1*cosf(11.3f*r1)+.22f*wave2*cosf(8.2f*r2);
            float level=.132f+.361f*sq(wave(3.2f*x+5*z+t*2.2f))+.81f*wave1+.69f*wave2;
            level*=s(4.57f,3.17f,abs(x))*(.56f+.44f*s(1.89f,.37f,abs(z)));
            grid.excite({x,y,z},mix(blue,turquoise,.44f+.39f*(wave1+wave2))*level,.931f);
        }
        for(int i=0;i<296;i++){
            unsigned key=79363u*i+451u;
            bool second=i>108;
            float age=t-(second?leap:impact)-.236f*rnd(key+3);
            if(age<0||age>1.44f)continue;
            float a=tau*rnd(key+5);
            float speed=1.25f+1.72f*rnd(key+6);
            float vertical=(second?3.1f:2.28f)+2.95f*rnd(key+7);
            V v={cosf(a)*speed,vertical,sinf(a)*speed};
            V p=V{second?1.064f:.636f,-1.1f,0}+v*age-Y*(5.49f*sq(age));
            if(p.y<-1.124f)continue;
            grid.excite(p,mix(turquoise,cream,.48f*rnd(key+9)),.976f,1.01f);
        }
    }
    void eyes(){
        V e=k.head+k.H*.15f+k.Vh*.076f;
        for(int key:grid.active){
            V p=Lattice::at(key)-e;
            if(len2(p)>.72f)continue;
            float d=sqrtf(sq(dot(p,k.H))+sq(dot(p,k.Vh)));
            if(d<.195f)grid.volume[key].rgb*=.033f+.967f*s(.128f,.199f,d);
        }
        for(int side:{-1,1}){
            V p=e+k.R*(.49f*side)+k.H*.034f+k.Vh*.041f;
            grid.accent(p,white*(side<0?1.915f:.183f));
        }
    }
    void make(){body();wing(-1);wing(1);water();fish();eyes();}
};
