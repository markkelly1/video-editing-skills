#pragma once
// The pour carries the existing crema outward at each sub-frame. The stroke at
// the end advects what was deposited earlier through the centre of the leaf.
namespace Pour{
constexpr int N=450,sub=4;
constexpr float spacing=2.f/(N-1);
struct Spout {
    float x, y, flow, milk, drag;
    Spout(float t){
        float slide=sat((t-.127f)/.569f);
        float pull=smooth(.737f,.904f,t);
        float side=.32f*(.50f+.50f*smooth(.10f,.179f,t))*(1-.647f*slide)*(1-smooth(.58f,.706f,t));
        x=side*sinf(6*tau*slide)+.009f*sinf(49*t);
        y=-.142f+.657f*slide-.012f*sinf(12*tau*slide)-pull*1.24f;
        flow=smooth(.046f,.097f,t)*(.0078f-.0055f*slide)*(1-.93f*smooth(.695f,.762f,t))*(1-smooth(.866f,.897f,t));
        milk=.99f-.74f*smooth(.07f,.97f,cosf(12*tau*slide+.09f))*(1-smooth(.585f,.677f,t))*smooth(.106f,.149f,t);
        drag=.038f*smooth(.721f,.762f,t)*(1-smooth(.866f,.922f,t));
    }
};
struct Flow {
    vector<float> a, b;
    int step=0;
    Flow():a(N*N),b(N*N) {
        for(int y=0;y<N;y++) for(int x=0;x<N;x++){
            float i=x*spacing-1,j=y*spacing-1,r=sqrtf(i*i+j*j);
            float ang=atan2f(j,i)+4.66f*r;
            float p=r*cosf(ang),q=r*sinf(ang);
            float g=turbulence(4*p,4*q),n=turbulence(12*p+g*1.4f,9*q+g);
            a[y*N+x]=.06f+.22f*(g*.38f+n*.62f)-.093f*smooth(.69f,.96f,r);
        }
    }
    inline float sample(float x,float y)const{
        float u=clamp((x+1)*(1/spacing),0.f,N-1.001f),v=clamp((y+1)*(1/spacing),0.f,N-1.001f);
        int i=int(u),j=int(v),k=i+j*N;u-=i;v-=j;
        return mix(mix(a[k],a[k+1],u),mix(a[k+N],a[k+N+1],u),v);
    }
    void advance(float t){
        int stop=int(roundf(t*(143*sub)));
        while(step<stop) {
            float when=(++step)/(143.f*sub);
            Spout c(when);
            float Q=control?0.f:c.flow/sub;
            for(int y=0;y<N;y++){
                float j=spacing*y-1;
                for(int x=0;x<N;x++){
                    int k=y*N+x;
                    float i=spacing*x-1;
                    float rr=i*i+j*j;
                    if(rr>1.02f){b[k]=a[k];continue;}
                    float dx=i-c.x,dy=j-c.y, d2=dx*dx+dy*dy;
                    float pull=(control?0.f:c.drag)/sub*expfast(-sq(dx/.132f)-sq(dy/.237f));
                    float expand=Q*(1-smooth(.49f,1.f,rr))/(d2+1.e-7f);
                    float scale=sqrtf(max(0.f,1-expand));
                    float u=c.x+dx*scale,v=c.y+dy*scale+pull;
                    float theta=(.0014f*(1-smooth(0.f,.8f,when))+.00013f)/sub;
                    float prev=sample(u-theta*j,v+theta*i);
                    b[k]=mix(prev,c.milk,control?smooth(Q+.0025f,0.f,d2)*sat(c.flow*3000):smooth(.75f,1.15f,expand));
                }
            }
            b.swap(a);
        }
    }
};
}
namespace Pour {
enum M {China=1,Blue,Brass,Latte,Froth,Steel,Milk,Stone,Table,DarkMetal};
struct Take {
    Set s; float time,window,level,spill;
    V lamp,centre,streamEnd,tip,across,up,ahead,side;
    float pitch;
    Spout spout{0};
    struct Ring {float r,h;int m;};
    void revolve(const vector<Ring>& profile,float pleat=0){
        for(size_t k=0;k+1<profile.size();k++){
            Ring p=profile[k],q=profile[k+1],left=profile[k?k-1:k],right=profile[min(k+2,profile.size()-1)];
            s.patch(384,3,p.m,[&](float i,float j){
                float a=tau*i;
                float r=mix(p.r,q.r,j),h=mix(p.h,q.h,j);
                float dr=mix(q.r-left.r,right.r-p.r,j),dh=mix(q.h-left.h,right.h-p.h,j);
                float wave=sin(a*54.f+1.2f*r);
                float e=pleat*smooth(.92f,1.28f,r)*smooth(1.622f,1.55f,r);
                h+=e*wave;r+=.3f*e*wave;
                V n=unit({-cosf(a)*dh,dr,-sinf(a)*dh});
                n+=V(-sinf(a),0,cosf(a))*(-e*cosf(54.f*a+1.2f*r)*30.f);
                V v={cosf(a)*r,h,sinf(a)*r};
                return Vertex(v,n,v);
            },true,false,true,false);
        }
    }
    void ceramic(){
        revolve({{.48f,-.884f,China},{.66f,-.864f,China},{.76f,-.797f,China},{.86f,-.656f,China},{.943f,-.48f,China},{1.013f,-.24f,China},{1.058f,-.035f,China},{1.066f,.057f,China},{1.066f,.078f,China},{1.056f,.097f,Brass},{1.042f,.102f,Brass},{1.03f,.101f,China},{1.011f,.096f,China},{1.001f,.084f,China},{.998f,.063f,China},{.998f,.048f,Blue},{.998f,.039f,China},{1.f,-.16f,China}});
        revolve({{.01f,-.88f,Blue},{.55f,-.88f,Blue},{.67f,-.887f,Blue},{.709f,-.891f,Brass},{.72f,-.892f,Blue},{.786f,-.895f,Blue},{.862f,-.884f,Blue},{1.04f,-.855f,Blue},{1.27f,-.803f,Blue},{1.43f,-.733f,Blue},{1.53f,-.693f,Blue},{1.566f,-.681f,Blue},{1.596f,-.676f,Blue},{1.612f,-.676f,Brass},{1.621f,-.677f,Brass},{1.631f,-.685f,Blue},{1.64f,-.7f,Blue},{1.639f,-.725f,Blue},{1.62f,-.752f,Blue},{.7f,-.933f,Blue},{.3f,-.956f,Blue}},.012f);
        // The cup handle is swept across a bent ellipse and buried at both feet.
        s.patch(32,88,China,[&](float i,float j){
            float a=i*tau,b=pi*(1.45f*j-.725f);
            V pp={-1.085f-.337f*cosf(b),-.375f+.187f*sinf(b),.0f};
            V axis=unit({.337f*sinf(b),.187f*cosf(b),0});
            V normal={axis.y,-axis.x,0};
            float r=.064f+.018f*sq(sinf(b))+.032f*smooth(.72f,1.f,abs(2*j-1));
            V p=pp+normal*(cosf(a)*r)+V(0,0,1)*(sinf(a)*r*1.48f);
            return Vertex(ry(rx(p-V(0,-.315f,0),1.07f)+V(0,-.325f,0),-.23f));
        },true);
        s.patch(18,18,Table,[](float i,float j){return Vertex({(i-.5f)*10.f,-.957f,(j-.5f)*9.f});});
    }
    void liquid(){
        s.patch(306,142,Latte,[&](float i,float j){
            float a=tau*i,r=1.007f*j;
            float x=cosf(a)*r,z=sinf(a)*r;
            float d=sqrtf(sq(x-streamEnd.x)+sq(z-streamEnd.z));
            float ripple=.0041f*cosf(51.f*d-time*49.f)*expfast(-d*3.3f);
            float dent=-.044f*expfast(-sq(d/.065f))+.013f*expfast(-sq((d-.098f)/.04f));
            float h=level+.018f*expfast((r-1)*72.f)+spill*(dent+ripple);
            V p={x,h,z};
            return Vertex(p);
        },true);
    }
    void bubbles(){
        Dice d(87);
        for(int k=0;k<820;k++){
            float a=d(0,tau)+.043f*time,r=k>618?d(.72f,.961f):.984f-.072f*cube(d());
            r+=.0019f*sinf(9*time+k);
            float x=cosf(a)*r,z=sinf(a)*r;
            float h=level+.018f*expfast((r-1)*72.f);
            float sc=.0026f+.012f*cube(d());
            s.patch(7,4,Froth,[&](float i,float j){
                float u=tau*i,v=j*pi;
                V q={cosf(u)*sinf(v),cosf(v),sinf(u)*sinf(v)};
                return Vertex(V(x,h-.23f*sc,z)+q*sc,q,q);
            },true,false,false,false);
        }
    }
    void pitcher(){
        if(time>.991f)return;
        const float R=.521f,B=.117f;
        V c=tip+up*(R+B);
        auto wall=[&](float alpha,float depth,float out){
            float r=R+.038f*depth+out;
            float hitch=B*expfast(-sq(sinf(alpha*.5f)*4.75f)-sq(depth/.29f));
            return c-up*((r+hitch)*cosf(alpha))+side*(r*sinf(alpha))-ahead*depth;
        };
        // Burnished stainless walls, rolled rim and a level free surface inside.
        s.patch(146,56,Steel,[&](float i,float j){
            float a=tau*i,h=j*1.015f;
            return Vertex(wall(a,h,0),{a,h,0});
        },true);
        s.patch(146,28,DarkMetal,[&](float i,float j){
            float a=tau*i,h=j*1.015f;
            return Vertex(wall(a,h,-.012f),{a,h,1});
        },true);
        s.patch(146,10,Steel,[&](float i,float j){
            float a=tau*i;
            return Vertex(wall(a,.004f-.012f*sinf(j*pi),.011f*cosf(j*pi)-.005f),{a,0,0});
        },true);
        s.patch(112,16,Steel,[&](float i,float j){
            float t=pi*.5f*j;
            float d=1.015f+.083f*sinf(t);
            float off=-.083f*(1-cosf(t));
            return Vertex(wall(i*tau,d,off),{i*tau,d,0});
        },true);
        s.patch(112,6,Steel,[&](float i,float j){
            return Vertex(mix(wall(i*tau,1.098f,-.083f),c-ahead*1.098f,j),{i*tau,1.098f,0});
        },true);
        // The handle rises on the high side of the pot, opposite the spout.
        s.patch(24,76,Steel,[&](float i,float j){
            float a=tau*i,b=.5f*pi-j*pi;
            V centre=c+up*(R-.021f+.316f*cosf(b))-ahead*(.547f-.392f*sinf(b));
            V out=unit(up*(.392f*cosf(b))+ahead*(.316f*sinf(b)));
            V handle=centre+out*(.031f*cosf(a))+side*(.104f*sinf(a));
            return Vertex(handle,{a,j,0});
        },true);
        float fill=smooth(-.003f,.037f,time)*(1-smooth(.903f,.944f,time));
        float hmilk=tip.y+.024f*fill-.124f*(1-fill);
        float width[72];
        for(int k=0;k<72;k++){
            float d=k/71.f*1.014f;
            float l=0,u=pi;
            for(int j=0;j<16;j++){
                float a=(l+u)/2;
                if(wall(a,d,-.008f).y>hmilk)u=a;
                else l=a;
            }
            width[k]=sinf((u+l)*.5f)*(R+.038f*d-.011f);
        }
        if(cosf(pitch)>.003f)
            s.patch(22,71,Milk,[&](float i,float j){
                float d=j*1.014f;
                V p=c-ahead*d;
                p-=up*((p.y-hmilk)/sinf(pitch));
                p+=side*(width[min(71,int(j*71+.5f))]*(2*i-1));
                return Vertex(p,V(0));
            });
        if(spill<.005f)return;
        float rd=.012f+.051f*sqrtf(spout.flow/.0078f);
        rd*=1+.294f*smooth(.686f,.766f,time);
        s.patch(32,51,Milk,[&](float i,float j){
            float a=tau*i;
            V pos=mix(tip,streamEnd,j);
            pos.y=mix(tip.y+.017f,level-.042f,sq(j)*.54f+.46f*j);
            float lateral=Spout(min(1.f,time+.0065f*(1-j))).x-spout.x;
            pos.x+=lateral*sinf(j*pi)*.98f;
            float radius=rd*(1-.37f*j+.88f*expfast(-sq((1-j)/.144f)))*sqrtf(spill);
            return Vertex(pos+(side*cosf(a)+unit(cross(side,streamEnd-tip))*sinf(a))*radius,{i,j,2});
        },true);
    }
    static V glint(V r){
        float a=.5f+.5f*r.y;
        V c=V(.081f,.056f,.035f)*a+V(.017f,.025f,.041f);
        float w=smooth(.31f,.275f,abs(r.x+.56f))*smooth(.02f,.21f,r.y)*smooth(-.1f,-.33f,r.z);
        float h=smooth(.12f,.054f,abs(r.z+.085f))*smooth(.37f,.56f,r.x);
        float f=smooth(.145f,.089f,abs(r.y-.323f))*smooth(.08f,.29f,r.z);
        c+=V(1.7f,1.75f,1.89f)*w*(.43f+.54f*smooth(.006f,.029f,abs(r.x+.53f)));
        c+=V(1.5f,1.3f,.93f)*h;
        c+=V(.24f,.32f,.42f)*f;
        c+=V(.55f,.38f,.225f)*expfast(-sq((r.x+.47f)/.49f)-sq((r.y+.6f)/.285f)-sq((r.z-.5f)/.51f));
        return c;
    }
    V shade(const Hit& h,V ray,const Flow& f) const {
        V p=s.camera.origin+ray*h.z,n=unit(h.n),v=-unit(ray);
        if(dot(n,v)<0)n=-n;
        V r=refl(-v,n),q=h.q;
        float nv=sat(dot(n,v)),nl=sat(dot(n,lamp)),fres=sq(sq(1-nv));
        float shade=s.lit(p+n*.005f,3.2f,.011f);
        float stripe=smooth(.045f,.245f,abs(.72f*p.x-.54f*p.z-.28f*p.y+1.09f));
        float direct=shade*(.41f+.59f*stripe);
        float brightness=.106f+.19f*sat(.5f+.5f*n.y)+.996f*nl*direct;
        float occl=1;
        if(h.m==Latte){
            float d=sqrtf(q.x*q.x+q.z*q.z);
            float g=noise(q.x*197,q.z*183)-.5f;
            float grain=noise(q.x*361,q.z*373)-.5f;
            float mot=turbulence(15*q.x,17*q.z)-.5f;
            float swirl=f.sample(q.x+.015f*mot,-q.z+.021f*mot)+.016f*g;
            float vein=expfast(-sq((swirl-.359f)/.045f))*.3f+expfast(-sq((swirl-.702f)/.033f))*.15f;
            float ratio=smooth(.406f,.868f,swirl);
            V base=mix(V(.055f,.011f,.004f),V(.469f,.164f,.043f),smooth(.027f,.376f,swirl+mot*.10f));
            V milk=V(1.02f,.868f,.664f);
            V color=mix(base,milk,ratio);
            color*=1.f+.137f*grain+.053f*g-.40f*vein;
            float light=.491f+.535f*direct-.23f*smooth(.88f,1.f,d);
            float wet=expfast(-sq((r.x+.068f)/.226f)-sq((r.z+.42f)/.134f));
            float glimmer=expfast(-sq((r.x+.3f)/.12f)-sq((r.z+.246f)/.25f));
            return color*light+V(.101f,.081f,.054f)*(wet+glimmer)*(1-.84f*ratio)+glint(r)*(.044f+.44f*fres);
        }
        if(h.m==Froth) return V(.176f,.053f,.014f)*(.34f+.79f*nl)+glint(r)*(.6f+.79f*fres);
        if(h.m==Milk){
            V white=V(.955f,.847f,.679f)*(.41f+.732f*brightness)+glint(r)*(.126f+.18f*fres);
            if(q.z>1.5f){
                // As the jug lifts the bright foam sits behind a very thin
                // cylinder. Leave the lamp on one flank and pick up the
                // underside of the steel lip on the opposite wet edge.
                float acrossJet=dot(n,unit(cross(v,streamEnd-tip)));
                float draw=smooth(.636f,.786f,time);
                float dark=smooth(-.192f,.651f,acrossJet)*(.194f+.656f*draw);
                white=mix(white,V(.129f,.084f,.057f),dark);
                white+=V(.157f,.158f,.142f)*bell((acrossJet+.57f)/.29f);
            }
            return white;
        }
        if(h.m==Steel||h.m==DarkMetal){
            float spun=.93f+.12f*noise(q.x*24,q.y*950);
            V body=glint(r)*(h.m==Steel?1.11f:.36f);
            float v=dot(r,side),g=dot(r,up);
            float h1=expfast(-sq((v-.42f)/.18f)-sq((g-.72f)/.38f));
            float h2=expfast(-sq((g+.34f)/.15f)-sq((v+.13f)/.63f));
            float h3=expfast(-sq((v+.77f)/.14f)-sq((g-.24f)/.36f));
            float h4=expfast(-sq((g+.87f)/.13f));
            body+=V(.895f,.93f,1.04f)*(1.56f*h1+.81f*h3+.15f*sat(r.y+.24f))+V(1.02f,.62f,.29f)*h2*.5f;
            body+=V(.45f,.55f,.76f)*h4*.52f;
            V silver=V(.71f,.813f,.86f)*(.075f*brightness+.033f*fres);
            return (body+silver)*spun+V(.023f,.012f,.005f)*sat(-r.y);
        }
        float dist=sqrtf(p.x*p.x+p.z*p.z);
        if(h.m==Table){
            float x=p.x+.53f*p.z,z=p.z;
            float grain=noise(x*141,z*169)-.5f;
            float u=turbulence(x*2.94f,z*3.55f);
            float v=turbulence(x+z*.66f+u*.13f,z*1.84f);
            float line=abs(v-.506f);
            float marble=.48f*expfast(-line*18)+.33f*expfast(-line*123);
            V c=mix(V(.61f,.643f,.559f),V(.16f,.22f,.19f),marble+u*.27f+grain*.15f);
            float occlusion=.47f+.53f*smooth(1.28f,1.95f,dist);
            return c*(brightness*occlusion);
        }
        if(h.m==Blue)occl=.51f+.48f*smooth(.66f,1.34f,dist);
        V c=h.m==Brass?V(.984f,.515f,.126f):h.m==Blue?V(.008f,.047f,.247f):V(.882f,.848f,.74f);
        float fleck=noise(q.x*176+q.y*71,q.z*197);
        c*=1-.105f*smooth(.815f,.975f,fleck);
        if(h.m==Brass)return c*(.29f*brightness+.4f*fres)+glint(r)*V(1.f,.726f,.217f);
        int index=int(&h-s.g.data());
        if(h.m==China)occl*=.45f+.55f*s.surround(index%s.W,index/s.W,h.z,n,.18f);
        return (c*brightness+glint(r)*(.103f+.24f*fres))*occl;
    }
    void draw(int w,int h,float t){
        time=t;
        static Flow f;
        f.advance(t);
        spout=Spout(t);
        level=-.086f+.093f*smooth(.018f,.823f,t);
        spill=smooth(.032f,.064f,t)*(1-smooth(.878f,.898f,t));
        streamEnd={spout.x,level,-spout.y};
        float retreat=smooth(.894f,1.f,t),approach=1-smooth(-.165f,.051f,t);
        float yaw=.53f+.057f*sinf(t*15);
        pitch=1.029f-.155f*(1-spill)+.019f*sinf(t*41);
        across={cosf(yaw),0,-sinf(yaw)};
        side={sinf(yaw),0,cosf(yaw)};
        up=across*cosf(pitch)+V(0,sinf(pitch),0);
        ahead=across*(-sinf(pitch))+V(0,cosf(pitch),0);
        float lifted=smooth(.658f,.8f,t);
        tip=streamEnd+across*(.187f+.238f*lifted+2.98f*retreat+.51f*approach)+V(0,.634f+.18f*lifted+.89f*retreat+.96f*approach,0);
        lamp=unit({-.75f,.995f,-.276f});
        s.setup(w*2,h*2,896);
        float glide=smooth(-.09f,1.124f,t);
        s.camera.aim({.0f,6.28f+1.2f*glide,3.67f-2.41f*glide},{.0f,-.035f,.025f},3.98f+.527f*glide,.371f-.335f*glide,.041f);
        s.key.aim(lamp*10,V(),5.2f,0,0,true);
        ceramic();liquid();bubbles();pitcher();
        Film film(w,h);film.exposure=.91f;film.vignette=.46f;film.bloom=.052f;
        Spout old(t-1.f/143.f);
        float advance=(retreat-smooth(.894f,1.f,t-1.f/143.f))*2.98f;
        V vel=V(spout.x-old.x,0,old.y-spout.y)+across*advance;
        V dp=s.camera.project(tip+vel,w,h)-s.camera.project(tip,w,h);
        film.shutter=dp*(.14f/(1+.006f*len(dp)));
        film.onlyMotion={Steel,Milk,DarkMetal};
        photograph(s,film,[&](const Hit& h,V ray){return shade(h,ray,f);},-.04f);
    }
};
}
