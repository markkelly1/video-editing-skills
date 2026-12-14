#include "film.hpp"
const V cyan{.009f,.861f,1.193f},red{1.12f,.016f,.137f},dark{.025f,.036f,.053f};
struct Slice{
    float lower,upper,jump,signal;
    V p;float width;
};
struct Game{
    Film& f;float t;
    static constexpr float rad=.939f;
    static constexpr int layers=10;
    static constexpr float middle=1.887f;
    static constexpr float pitch=.201f;
    float baseX=1.058f*(t-3.f)+.274f*(s(2.281f,3.718f,t)*2.f-1);
    float faulty=s(1.984f,2.295f,t)-s(3.693f,4.082f,t);
    float bounce(float q)const{
        if(q<.702f)return rad+1.391f*(1-sq(q/.702f));
        if(q<2.311f)return rad+1.318f*(1-sq((q-1.713f)/1.011f));
        if(q<4.004f)return middle;
        if(q<4.742f)return rad+.948f*(1-sq((q-4.004f)/.738f));
        return rad+1.143f*(1-sq((q-5.472f)/.73f));
    }
    float flatten=.135f*bell((t-.708f)*24.11f)+.118f*bell((t-4.742f)*26);
    float y=mix(bounce(t),middle,faulty)-flatten*rad;
    float spin=-baseX/rad+.217f*sin(t*1.94f);
    float orbit=.443f-.729f*s(1.99f,5.211f,t);
    Slice slices[layers];
    Slice offset(int i){
        unsigned k=i*93648u+69541u;
        float delta=(rnd(k+133)-.5f)*.438f;
        float gate=s(2.286f+delta,3.682f+delta,t);
        float a=2.f*gate-1;
        float noise=(rnd(k+44)-.5f);
        float strength=s(1.991f+delta*.48f,2.284f+delta*.24f,t)*s(4.026f+delta*.24f,3.723f+delta*.26f,t);
        float flash=bell((t-2.194f-delta*.52f)*13)+bell((t-3.85f-delta*.63f)*13);
        float glitch=strength*noise*(.281f+.173f*sin(tau*(t+delta)));
        float x=mix(baseX,1.139f*a+glitch,strength);
        float centre=(i+.5f)*2.f/layers-1;
        float displacement=(pitch*layers*.5f-rad)*centre;
        float z=strength*(.146f*(rnd(k+103)-.5f)+.071f*flash);
        return {centre-1.f/layers,centre+1.f/layers,strength,flash+strength*.292f,{x,y+strength*displacement,z},centre};
    }
    V paint(V n,float phase,V view){
        // The channels and leather grain rotate on the sphere before it is sectioned.
        V g=rot(rot(n,Z,-phase),Y,.187f+.302f*phase);
        g=rot(g,X,.15f);
        float seam=min({abs(g.y),abs(g.x),abs(abs(g.x)-(.608f+2.521f*g.y*g.y)*abs(g.z))*.531f});
        float theta=atan2f(g.z,g.x)/tau,phi=acosf(clamp(g.y,-1.f,1.f))/pi;
        float v=phi*93.f,j=floorf(v);
        float u=theta*floorf(186.f*sinf(pi*(j+.5f)/93.f)+.5f)+.5f*fmodf(j,2.f);
        float a=fract(u)-.5f,b=fract(v)-.5f;
        float pebble=bell((a*a+b*b)*4.83f);
        V N=norm(n+V(a,b,a*b)*(.35f*pebble));
        V lamp=norm({-.46f,.877f,-.34f});
        float dif=sat((.27f+dot(N,lamp))/.999f),edge=powf(1.f-abs(dot(view,N)),3.f);
        float gloss=sat(dot(N,norm(lamp+view)));
        V base=mix(V(.896f,.184f,.049f),V(1.044f,.37f,.065f),.39f*n2(g.x*8+g.y*4,g.z*9));
        base*=.924f+.156f*pebble;
        base=mix(V(.036f,.028f,.042f),base,s(.018f,.029f,seam));
        base*=1-.55f*bell((seam-.022f)*178.f);
        V c=base*(.4f+.682f*dif);
        c+=white*(.121f*powf(gloss,46.f)*(.73f+.46f*pebble));
        c+=V(.236f,.186f,.162f)*edge;
        c+=V(.031f,.101f,.108f)*s(.04f,.58f,N.x);
        return c;
    }
    void panel(V p,V a,V b,V c){
        f.quad({p-a-b,c},{p+a-b,c},{p+a+b,c},{p-a+b,c});
    }
    void block(V p,float a,float b,float d,V c){
        for(int j:{-1,1}){
            panel(p+Y*(j*b),X*a,Z*d,c*(j>0?1.247f:.52f));
            panel(p+Z*(j*d),X*a,Y*b,c);
            panel(p+X*(j*a),Z*d,Y*b,c*.769f);
        }
    }
    void fragments(int i,Slice s,V center,float r){
        if(s.jump<.026f)return;
        unsigned key=78177u*i+41785u;
        for(int side:{-1,1}){
            V c=side>0?cyan:red;
            float extent=(.073f+.564f*rnd(key+843+side))*s.jump;
            float rate=.711f+.289f*sin(4.914f*t+float(i));
            V origin=center+X*(side*r*.84f);
            float reach=extent*rate+.314f*s.signal;
            block(origin+X*(side*reach*.46f),reach*.53f,.044f*s.jump,.113f,c);
            for(int j=0;j<8;j++){
                key+=43877u;
                float dt=fract(t*(.832f+.269f*rnd(key+6))+rnd(key+24));
                float size=(.022f+.159f*sq(rnd(key+17)))*s.jump*sq(sinf(pi*dt));
                float h=.006f+.024f*rnd(key+44);
                V p=origin+X*(side*(reach*.76f+dt*.594f*s.jump))+Y*(.102f*(rnd(key+13)-.5f))+Z*(.315f*(rnd(key+12)-.51f));
                V col=mix(c,dark,rnd(key+4)>.744f?.941f:.02f);
                if(j%4==1)col=white;
                block(p,size,h*min(1.f,size*14.f),size*.41f,col);
            }
        }
    }
    void band(int i){
        Slice info=slices[i];
        float section=info.width;
        float aperture=1-.335f*info.jump;
        auto center=[&](float v){
            float y0=section+(v-section)*aperture;
            return info.p+Y*(rad*y0*(1.f-flatten));
        };
        float radius=rad*(1+.545f*flatten);
        auto point=[&](float u,float a,float r=1.f){
            return center(u)+(X*cosf(a)+Z*sinf(a))*(r*radius*sqrtf(sat(1-u*u)));
        };
        float phase=spin+.253f*(info.p.x-baseX);
        auto project=[&](float u,float a){
            float q=sqrtf(sat(1-u*u));
            return f.project(point(u,a),{cosf(a)*q,u,sinf(a)*q});
        };
        V view=norm(f.cam.eye-info.p);
        unsigned key=i*88197u+929u;
        float chan=(rnd(key+8)-.49f);
        auto shade=[&](V n){
            n=norm(n);
            V c=paint(n,phase,view);
            float d=abs(n.y-section);
            if(info.jump>.005f){
                V error=chan>0?cyan:red;
                float mask=s(.072f,.095f,d)*.417f;
                c=mix(c,error,info.jump*(mask+.121f+.132f*abs(chan)));
                // Each narrow strip looks up an older spin angle. Hold a few
                // blocks for three frames before the texture catches the body.
                unsigned tick=unsigned((n.y+1.02f)*71.f)+1873u*unsigned(8.01f*t);
                float phaseError=(rnd(tick+5)-.5f)*.9f;
                float shift=s(.42f,.91f,rnd(tick))*info.jump;
                if(shift>.023f){
                    V older=paint(n,phase+phaseError,view);
                    c=mix(c,{older.x,older.y*.82f,c.z},shift);
                    if(rnd(tick+3)>.683f)c=mix(c,error,.53f*shift);
                }
            }
            return c;
        };
        int n=12+(i==0||i==layers-1?17:0);
        for(int j=0;j<156;j++){
            float a=tau*j/156,b=tau*(j+1)/156;
            Screen x=project(info.lower,a),w=project(info.lower,b);
            for(int m=1;m<=n;m++){
                float v=mix(info.lower,info.upper,m/float(n));
                Screen y=project(v,a),z=project(v,b);
                f.fill(x,w,z,shade);f.fill(x,z,y,shade);x=y;w=z;
            }
            for(int sign:{-1,1}){
                float v=sign<0?info.lower:info.upper;
                V c=sign<0?V(.076f,.011f,.041f):mix(V(.657f,.159f,.054f),i&1?red:cyan,.479f*info.jump);
                f.face({center(v),c*.512f},{point(v,a),c},{point(v,b),c});
            }
        }
        fragments(i,info,center(section),radius*sqrtf(sat(1-section*section)));
        if(info.jump>.11f){
            float r=radius*sqrtf(sat(1-section*section));
            for(int side:{-1,1}){
                V c=side<0?red:cyan;
                float dx=(.022f+.075f*rnd(key+34+side))*info.jump;
                for(int l=0;l<72;l++){
                    float a=tau*l/72;
                    V p=center(section)+V(cosf(a)*r,side*.05f,sinf(a)*r)+X*(side*dx);
                    block(p,.021f,.007f,.014f,c);
                }
            }
        }
    }
    void barrier(){
        for(int i=-3;i<=13;i++){
            float y=middle+(i-5)*pitch;
            V p={0,y,0};
            V c=V(.178f,.196f,.247f);
            block(p,.117f,.024f,1.148f,c);
            for(int j:{-1,1})block(p+X*(j*.116f),.006f,.009f,1.148f,V(.429f,.489f,.552f));
        }
        block({0,1.882f,1.12f},.117f,1.662f,.092f,dark);
        block({0,.125f,0},.171f,.108f,1.249f,dark);
        block({0,3.543f,0},.128f,.055f,1.184f,dark);
        for(int k:{-1,1})block({0,.034f,k*1.046f},.396f,.034f,.164f,dark);
    }
    V floor(V p){
        float grain=n2(p.x*4,p.z*102)*.031f+.043f*n2(p.x*.61f,p.z*6);
        V c=mix(V(.648f,.739f,.789f),V(.889f,.908f,.911f),s(-1.f,4.f,p.z))+white*grain;
        float lane=abs(abs(p.z)-1.348f);
        c=mix(c,white,s(.058f,.04f,lane));
        float window=.067f*wave(p.x*2.17f-p.z*2.91f)*s(-2.f,4.f,p.z);
        c+=white*window;
        float shadow=0,contact=0;
        for(int i=0;i<layers;i++){
            Slice r=slices[i];
            float x=r.p.x,z=r.p.z,h=r.p.y+r.width*rad;
            float a=1.017f+.24f*h;
            shadow+=bell((p.x-x-.46f*h)/a)*bell((p.z-z-.34f*h)/(.77f+.104f*h));
            contact+=bell((p.x-x)/.734f)*bell((p.z-z)/.674f);
        }
        c*=1-.034f*shadow-.051f*contact*bell((y-rad)*2.718f);
        float bar=s(1.29f,1.115f,abs(p.z-.711f))*s(.064f,.167f,p.x)*s(1.914f,1.726f,p.x)*s(.073f,.946f,wave(p.x*68));
        float foot=bell(p.x/.276f)*s(1.49f,1.13f,abs(p.z));
        return c*(1-.109f*bar-.322f*foot);
    }
    void draw(){
        for(int i=0;i<layers;i++)slices[i]=offset(i);
        V target={.634f*baseX,1.766f,0};
        V eye=target+V{9.531f*sinf(orbit),.961f,-9.531f*cosf(orbit)};
        f.aim(eye,target,1.989f+.131f*bell((t-2.92f)*1.32f));
        f.sky([&](V d,int,int){
            V p=eye+d*(eye.y/max(.001f,-d.y));
            if(p.z>6.2f||d.y>=-.01f){
                V wall=eye+d*((6.2f-eye.z)/d.z);
                float stripe=.051f*s(.09f,.439f,cosf(wall.x*1.36f-wall.y*.786f));
                return mix(V(.903f,.915f,.923f),V(.654f,.753f,.813f),s(0.f,5.65f,wall.y))+white*stripe;
            }
            return floor(p);
        });
        barrier();for(int i=0;i<layers;i++)band(i);
    }
};
int main(int argc,char** argv){
    if(argc!=6)return 2;
    int W=atoi(argv[2]),H=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
    for(int frame=first;frame<first+n;frame++){
        Film f(W,H,2);
        Game{f,frame/24.f}.draw(); f.read(); f.print(frame,.002f,.21f);
    }
}
