#pragma once
#include "ocean.h"
namespace cliff {
constexpr float depth=7.35f;
constexpr V sun={.688f,.472f,-.551f};
constexpr float bound[]={-8.f,-4.5f,-3.85f,-3.11f,-2.63f,-2.22f,-1.83f,-1.32f,-.94f,-.14f,.276f,1.11f,1.69f,1.99f,2.38f,2.76f,3.25f,3.71f,4.03f};
constexpr int count=std::size(bound)-1;
constexpr int lo=6,hi=12;
float top(float x){
    float y=3.047f+.164f*sinf(3.3f*x)-.093f*x+.09f*cosf(6.56f*x)+.059f*sinf(12*x+.9f);
    y+=.35f*s(1.6f,2.45f,abs(x))+.61f*s(-2.19f,-4.8f,x);
    y+=.29f*bell((x-2.5f)*4.4f);
    y-=2.84f*powf(s(2.5f,4.34f,x),1.2f);
    return y;
}
float bottom(float x){
    float q=max(.0f,1-sq((x-.05f)/2.28f));
    return -.36f+2.61f*powf(q,.49f)+.09f*cosf(6*x)+.065f*sinf(13*x+.2f);
}
V rock(float x,float h,float z){
    float y=mix(bottom(x),top(x),h);
    float a=x+.061f*sinf(y*2.43f+x*1.32f)+.081f*(n2(x*2+.3f*y,z*3)-.5f)+.043f*(n2(z*6,y*3)-.5f)+.089f*z;
    float b=y+.093f*sinf(1.87f*x+z*.7f)+.15f*(n2(x*5,z*2)-.5f)
        +.138f*(n2(x*12,z*6)-.5f)+.052f*(n2(x*27,z*15)-.5f);
    float width=.723f+.92f*s(1.17f,2.58f,abs(x))+.59f*s(-2.4f,-4.1f,x)-1.10f*s(3.f,4.32f,x);
    float w=z*width+.143f*cosf(3.36f*x)+.12f*(n2(7*x,1.7f*y)-.5f)+.099f*sinf(y*4.1f+x*1.9f)
        +.053f*(n2(x*17,y*5.1f)-.5f)+.021f*cosf(y*12+x*2.7f)+.021f*(n2(x*38,y*28)-.5f);
    w+=.28f*s(.94f,1.f,h)*-z-.21f*cosf(1.5f*x);
    return {a,b,depth+w};
}
// The thin key falls first. One heavy cheek tears off, then the other.
constexpr int key=9;
constexpr float breakFrame[]={64,57,48,30,54,63,71};
inline float swell(float x,float z,float t){
    return .031f*sinf(2.5f*x+5.2f*z+18*t)+.016f*sinf(13*z-3*x+21*t)+.014f*sinf(26*z+5*x+28*t)
        +.049f*sinf(z*3.11f+t*13+sin(1.7f*x));
}
struct Piece {
    float x=0,release=0,impact=0,duration=0,turn=0;
    V pivot,off,ax;
    Piece(int i,float t,bool freeFall=false){
        x=.5f*(bound[i]+bound[i+1]);pivot=rock(x,.49f,0);
        if(i<lo||i>hi)return;
        release=breakFrame[i-lo]/143.f;
        float k=22.8f;
        impact=freeFall?2.f:contact(i);
        duration=max(0.f,t-release);
        float dt=duration,del=max(.0f,t-impact);
        float disp=sq(dt)*k-16.f*sq(del);
        float spin=1.78f*dt+.85f*s(0.f,.36f,dt);
        float lean=(i%2?-1.f:1.f);
        turn=spin*(.26f+.51f*rnd(i*78))*lean;
        // Allow each block to slide clear of its cut faces before it rolls.
        turn*=s(.008f,i==key?.208f:.146f,dt);
        ax=norm(V(.31f+rnd(i),.32f-rnd(i*6),.5f+.4f*rnd(14*i)));
        off={-.16f*x*dt,-disp,(rnd(i*27)-.52f)*3.46f*dt};
        if(i==key){
            ax=norm(V(.29f,-.20f,1));
            off.z=-1.63f*dt*s(0,.18f,dt);
            turn=-.73f*spin*s(.087f,.31f,dt);
        }
        off.y-=.043f*s(release-.09f,release,t)*(.4f+rnd(i*127));
    }
    V pose(V p)const{return pivot+off+rot(p-pivot,ax,turn);}
    static float contact(int id){
        // Find the first submerged corner of each *rotated* sole against
        // the travelling sea. Rendering an arbitrary frame needs no preroll.
        static const auto when=[](){
            array<float,count> times{};
            for(int i=lo;i<=hi;i++){
                array<V,143> sole;
                for(int u=0;u<=10;u++)for(int v=0;v<=12;v++)
                    sole[u*13+v]=rock(mix(bound[i],bound[i+1],u*.1f),0,v/6.f-1.f);
                float a=breakFrame[i-lo]/143.f,b=a+.42f;
                for(int j=0;j<14;j++){
                    float t=.5f*(a+b);
                    Piece fall(i,t,true);
                    bool wet=false;
                    for(V p:sole){
                        V q=fall.pose(p);
                        if(q.y<swell(q.x,q.z,t)){wet=true;break;}
                    }
                    (wet?b:a)=t;
                }
                times[i]=b;
            }
            return times;
        }();
        return when[id];
    }
};
struct Bank{
    Film& f;
    float t;
    V light=norm(sun);
    V sky(V ray){
        float x=ray.x/ray.z,y=ray.y/ray.z;
        float a=fbm(x*4-.11f*t+8,y*8.2f+17.5f);
        float q=fbm(x*2.8f+.32f*a-t*.09f+1.42f,y*17.f+4.6f+a*.71f);
        float k=.33f*a+.67f*q-.51f*y+.136f;
        V v=mix(rgb(0xffdfa1),rgb(0x4ab1bb),s(-.03f,.34f,y));
        v=mix(v,rgb(0x1d6c8d),s(.16f,.56f,y));
        v=mix(v,rgb(0xe79171),.61f*s(.50f,.525f,k));
        v=mix(v,rgb(0xffd795),.83f*s(.537f,.55f,k));
        v=mix(v,rgb(0xfff3c7),s(.57f,.605f,k));
        v+=V(.24f,.148f,.029f)*expf(-8.f*(sq(x-.435f)+sq(y-.26f)));
        return v;
    }
    struct Corner{V p;Screen v;};
    void stone(Corner a,Corner b,Corner c,float seam,float tint){
        V n=norm(cross(b.p-a.p,c.p-a.p));
        if(dot(n,f.cam.eye-a.p)<0)n=-n;
        float l=dot(n,light),height=(a.p.y+b.p.y+c.p.y)/3;
        V yellow=rgb(0xffc268),crimson=rgb(0xb44129),smoke=rgb(0x672c47);
        V albedo=mix(smoke,crimson,s(-.23f,.27f,l));
        albedo=mix(albedo,yellow,s(.18f,1.f,l));
        float glint=s(.83f,.99f,dot(n,norm(light+norm(f.cam.eye-a.p))));
        float edge=.28f+.72f*s(-.23f,1.04f,height);
        float side=mix(1.f,.81f,seam);
        float k=tint*edge*side*(.79f+.21f*s(-.12f,.6f,l));
        f.fill(a.v,b.v,c.v,[&](V p){
            if(f.control)return albedo*k;
            float vein=p.x,pit=p.y,grain=p.z;
            float bed=fract(vein*1.9f),line1=fract(vein*5.23f);
            float peak=s(.35f,.55f,grain);
            float dark=s(.06f,.18f,bed)*s(.9f,.78f,bed);
            float fine=s(.81f,.97f,line1);
            V band=albedo*(.47f+.18f*peak+.24f*dark+.16f*pit+.22f*fine);
            band=mix(band,rgb(0xffeb99),(.36f+.39f*s(.14f,.77f,l))*s(.935f,.988f,bed));
            band=mix(band,rgb(0xffce77),s(.23f,.265f,bed)*s(.4f,.32f,bed)*.27f);
            band+=V(.115f,.153f,.18f)*((1-dark)*.47f+.31f*(1-peak));
            band+=V(.23f,.17f,.12f)*(glint*(.6f+.31f*peak)+.35f*s(.71f,.79f,pit));
            return band*k;
        });
    }
    void arch(){
        for(int i=0;i<count;i++){
            Piece m(i,t);
            if(m.pivot.y+m.off.y<-2.1f)continue;
            float edge0=bound[i],edge1=bound[i+1],width=edge1-edge0;
            float tint=.92f+.11f*rnd(119*i+93);
            int nx=max(5,int(width*25)),ny=64,nz=26;
            for(int face=0;face<6;face++){
                int nu=face<2?nx:face<4?nz:nx;
                int nv=face<4?ny:nz;
                if(face==1&&(i<lo||i>hi))continue;
                if(face==2&&(i<lo||i>hi+1))continue;
                if(face==3&&(i<lo-1||i>hi)&&i!=count-1)continue;
                if(face==5&&bottom(m.x)<-.25f&&abs(m.x)>2.65f)continue;
                vector<Corner> edge(nv+1);
                for(int iu=0;iu<=nu;iu++){
                    float u=(float)iu/nu;
                    Corner prev{},diag{};
                    for(int iv=0;iv<=nv;iv++){
                        float v=(float)iv/nv;
                        float x=mix(edge0,edge1,face==2?0.f:face==3?1.f:u);
                        float y=face==4?1.f:face==5?0.f:v;
                        float z=face==0?-1.f:face==1?1.f:face==2||face==3?u*2-1:v*2-1;
                        V p=rock(x,y,z);
                        float h=p.y-.075f*p.x+.175f*sinf(1.27f*p.x+.44f*p.z)+.08f*n2(p.x*3,p.y*2+p.z)+.14f*p.z;
                        float pit=n2(p.x*6+p.z*11,p.y*4);
                        float grain=n2(p.x*19,p.y*24+p.z*3);
                        V q=m.pose(p);
                        Corner cur={q,f.project(q,V(h,pit,grain))};
                        if(iu&&iv){
                            float seam=face==2||face==3;
                            stone(diag,prev,cur,seam,tint);
                            stone(cur,edge[iv],diag,seam,tint);
                        }
                        diag=edge[iv];edge[iv]=prev=cur;
                    }
                }
            }
        }
    }
    void distant(){
        for(int j=0;j<3;j++){
            int num=270;
            float z=31-6*j;
            auto point=[&](float u){
                float x=(u-.5f)*z*2.35f;float d=u*21+37.13f*j;
                float h=6.4f*fbm(d*.67f,12)*(.61f+.51f*s(.06f,.42f,abs(u-.66f)))-.95f-.42f*j;
                if(j==2)h*=s(.11f,.3f,abs(u-.5f));
                return V(x,h,z-3.f*n2(d*1.3f,j*15));};
            V p=point(0);
            for(int i=1;i<=num;i++){
                V q=point((float)i/num);
                V col=mix(rgb(0xda9983),rgb(0x635a73),j*.34f+rnd(i*35)*.21f);
                f.quad({p,col},{q,col},{{q.x,-.1f,q.z},rgb(0xd5a085)},{{p.x,-.1f,p.z},rgb(0xce9580)});
                p=q;
            }
        }
    }
    void sea(){
        int nx=310,nz=207;
        vector<Screen> mesh((nz+1)*(nx+1));
        float after=max(0.f,t-Piece::contact(key));
        auto H=[&](float x,float z){return swell(x,z,t);};
        for(int j=0;j<=nz;j++){
            float v=(float)j/nz,z=f.cam.eye.z+1.84f/(1-.964f*v);
            for(int i=0;i<=nx;i++){
                float x=f.cam.eye.x+((float)i/nx-.405f)*1.85f*(z-f.cam.eye.z);
                float y=H(x,z);
                float radius=sqrtf(sq(.74f*x)+sq(z-6.9f));
                float wavefront=radius-8.9f*after;
                float impact=s(.0f,.115f,after)*bell(wavefront*.95f)*.14f;
                y+=impact*cosf(wavefront*5);
                V p={x,y,z};
                float reflection=0;
                if(z<7.2f){
                    V reflected=p+V(x-f.cam.eye.x,f.cam.eye.y-y,z-f.cam.eye.z)*((7.2f-z)/(z-f.cam.eye.z));
                    Screen sample=f.project(reflected);
                    sample.x+=(H(x,z)*.26f+H(x+1,z+.36f)*.31f)*f.W;
                    if(sample.x>=0&&sample.x<f.W&&sample.y>=0&&sample.y<f.H){
                        auto ref=f.pix[(int)sample.y*f.W+(int)sample.x];
                        if(ref.q>.07f)reflection=.45f+.46f*luma(ref.c);
                    }
                }
                mesh[j*(nx+1)+i]=f.project(p,V(x,reflection,z));
            }
        }
        auto shade=[&](V p){
            float x=p.x,z=p.z;
            float radius=sqrtf(sq(.74f*x)+sq(z-6.9f));
            float front=radius-8.9f*after;
            float impact=s(.0f,.115f,after)*bell(front*.78f);
            float wiggle=n2(x*3+4,z*5+t*1.4f);
            float a=n2(x*2+wiggle,z*9+wiggle*2.4f+t*5.3f);
            float b=n2(x*5-1.6f*t,z*26+a*1.91f-t*6.81f);
            float c=n2(x*11+1.8f*b,z*47+a*2.15f+t*9.66f);
            float k=.36f*a+.25f*b+.21f*c+.14f*wiggle+.053f*sinf(z*13+4*x+t*15);
            float dark=p.y*(.55f+.32f*wiggle+.23f*b);
            float sunlit=.33f*s(3.f,13.f,z)+.09f*wave(z*4.1f-x+t*17);
            V v=mix(rgb(0x06374b),rgb(0x067980),s(.15f,.52f,k));
            v=mix(v,rgb(0x10b2a1),s(.468f,.505f,k));
            v=mix(v,rgb(0x9be1c7),s(.57f,.64f,k));
            v=mix(v,rgb(0x3b2540)+rgb(0xb56535)*s(.39f,.62f,k),dark);
            v=mix(v,rgb(0x84dec3),sunlit);
            float shore=s(4.3f,5.87f,z)*s(1.83f,2.49f,abs(x))*s(4.48f,3.7f,x)*s(8.5f,7.f,z);
            float residue=s(.02f,.23f,after)*s(3.86f,1.17f,radius);
            float froth=k+.15f*impact+.135f*shore-.043f*cosf(8*front)*impact+(.11f+.12f*c)*residue;
            v=mix(v,rgb(0xfdf8da),s(.697f,.724f,froth));
            v+=V(.38f,.28f,.16f)*(s(.72f,.81f,b)*s(.5f,.75f,c)*s(.03f,.34f,x/z));
            v=mix(v,rgb(0xbed4bb),s(8.f,29.f,z));
            return v;
        };
        for(int j=0;j<nz;j++)for(int i=0;i<nx;i++){
            auto q=&mesh[j*(nx+1)+i];
            f.fill(q[0],q[1],q[nx+2],shade);
            f.fill(q[nx+2],q[nx+1],q[0],shade);
        }
    }
    // A pebble, droplet or chip is a six-sided prism with a broken crown.
    void chip(V p,V a,V b,V c,V col,float grain){
        auto q=[&](V d,float k){return f.project(p+d,col*k);};
        auto up=q(b,1.24f),down=q(-b,.56f);
        Screen base=q(a,.85f);
        for(int j=1;j<=5;j++){
            float h=tau*j/5;
            Screen next=q((a*cosf(h)+c*sinf(h))*(.8f+.27f*wave(h*7+grain)),.69f+.45f*wave(h+.53f+grain));
            f.tri(up,base,next);f.tri(down,next,base);base=next;
        }
    }
    void debris(){
        for(int i=0;i<621;i++){
            auto r=[&](int j){return rnd(611*i+7482+j);};
            int id=lo+(i%(hi-lo+1));
            Piece m(id,t);
            float u=mix(bound[id],bound[id+1],r(14)),v=-1.f+r(5)*1.7f;
            bool seed=i<57;
            float drop=seed?.042f+.225f*r(4):m.release-.032f+.149f*r(4);
            float dt=t-drop;if(dt<=0)continue;
            float h=seed?0.f:r(6);
            V origin=rock(u,h,seed?v:-1.f);
            if(!seed)origin=Piece(id,drop).pose(origin);
            float vx=(r(1)-.5f)*3.6f;
            float vy=.26f+r(2)*2.47f;
            float vz=-r(3)*2.4f;
            V p=origin+V(vx,vy-23.5f*dt,vz)*dt;
            if(p.y<-.08f)continue;
            float radius=(.0065f+.073f*quart(r(9)))*(seed?.65f:1.f);
            V a=rot(X,Z,dt*19+r(8)*tau),b=rot(Y,Z,dt*19+r(8)*tau);
            chip(p,a*(radius*.72f),b*radius,Z*radius,mix(rgb(0x71323c),rgb(0xeb9236),r(11)),i);
        }
    }
    void splash(){
        for(int i=lo;i<=hi;i++){
            Piece m(i,t);
            float age=t-m.impact;
            if(age<-.055f||age>.68f)continue;
            // Foam travels from the low edge to the broad face as the
            // stone enters. Use its actual orientation at first contact.
            auto landing=Piece(i,m.impact);
            V base=landing.pose(rock(m.x,0,-.68f));
            V low=base;
            for(int a=0;a<=10;a++)for(int b=0;b<=12;b++){
                V q=landing.pose(rock(mix(bound[i],bound[i+1],a*.1f),0,b/6.f-1));
                if(q.y-swell(q.x,q.z,m.impact)<low.y-swell(low.x,low.z,m.impact))low=q;
            }
            auto source=[&](float lag){
                V p=mix(low,base,s(-.016f,.088f,lag));
                p.y=swell(p.x,p.z,m.impact+lag)-.045f;
                return p;
            };
            for(int j=0;j<718;j++){
                int k=i*731+j;
                auto r=[&](int m){return rnd(219*k+189+m);};
                float angle=tau*r(0),a=age-r(1)*.12f;
                if(a<0)continue;
                float kick=(3.4f+r(2)*9.18f)*(.92f+.21f*sinf(angle*4+float(i)));
                float vx=(2.16f+3.57f*r(3))*cosf(angle);
                float vz=(1.89f+4.33f*r(4))*sinf(angle);
                float radius=.010f+.049f*sq(r(5));
                V p=source(age-a)+V(cosf(angle)*.23f,0,sinf(angle)*.46f)+V(vx,kick-26.54f*a,vz)*a;
                if(p.y<-.107f)continue;
                V axis=norm(V(vx,kick-53.f*a,vz)),side=norm(cross(axis,Z));
                float size=radius*(.45f+.55f*s(.31f,.078f,a));
                V c=mix(rgb(0x49b9b9),rgb(0xfffbde),s(.0f,.86f,p.y+.3f*r(8)));
                chip(p,side*size,axis*size*(1.4f+1.5f*r(6)),cross(axis,side)*size,c*1.08f,r(9));
                f.mote(p,size*3.1f,c,.39f,false);
            }
            for(int j=0;j<58;j++){
                auto r=[&](int m){return rnd(701*(i*97+j)+m);};
                float theta=r(0)*tau,a=age-r(1)*.12f;
                if(a<0||a>.36f)continue;
                float speed=(2.25f+r(2)*3.1f);
                float fall=(6.9f+r(3)*4.8f)*a-30*sq(a);
                if(fall<0)continue;
                float spin=theta+.33f*sinf(a*14+r(4));
                V radial={cosf(spin),0,sinf(spin)},side={-sinf(spin),0,cosf(spin)};
                V p=source(age-a)+V(.28f*radial.x,0,.58f*radial.z);
                f.mesh(12,6,[&](float u,float v){
                    float basewidth=.171f*s(.31f,.126f,a);
                    float w=basewidth*(1-.87f*u)*(.83f+.18f*sinf(v*tau+theta))*(.75f+.27f*cosf(u*23.4f+theta*4));
                    float sweep=a*speed*(.47f+.52f*u)*u;
                    V pos=p+Y*(u*fall*s(.304f,.199f,a))+radial*(sweep+w*.76f*cosf(tau*v))+side*(w*sinf(tau*v)+.36f*w*sinf(19*u+theta));
                    V c=mix(rgb(0x1b8293),rgb(0xfbffe2),s(-.33f,.85f,u)+.14f*sin(v*tau+theta));
                    return RayVertex{pos,c};
                });
            }
        }
    }
    void haze(){
        for(int i=0;i<960;i++){
            int j=lo+i%(hi-lo+1);Piece m(j,t);
            auto r=[&](int n){return rnd(881*i+n+19);};
            bool spray=i>=350;
            float age=t-(spray?m.impact:m.release)-.10f*r(2);
            if(age<=0||age>.60f)continue;
            V p;
            if(spray){
                p={m.x+.53f*(r(3)-.5f)+(r(4)-.45f)*age*4.1f,.04f+(1.6f+3.2f*r(5))*age-5.3f*age*age,6.3f-r(6)*age*5.f};
            }else{
                p=rock(m.x,.65f*r(1)+.18f,-1.f);
                p+=V((r(3)-.42f)*age*3.9f,age*(.51f-1.55f*r(5))-4.4f*age*age,-r(4)*age*2.3f);
            }
            if(p.y<0)continue;
            float k=s(0.f,.12f,age)*s(.6f,.23f,age)*r(9);
            f.mote(p,.09f+(.34f+r(1))*age,spray?rgb(0xfff6de):rgb(0xffbc73),k*(spray?.165f:.107f),false);
        }
    }
    void bird(V p,V forward,float size,float flap,float bank,float open,bool hero){
        V u=norm(forward),v=rot(norm(cross(u,Y)),u,bank),w=cross(v,u);
        auto point=[&](float x,float y,float z){return p+(u*x+w*y+v*z)*size;};
        auto whitecoat=[&](V,V n){
            float da=dot(n,light);
            return mix(rgb(0x685c6a),rgb(0xfff9e6),s(-.50f,.86f,da))*(.87f+.32f*s(-.1f,.81f,da));
        };
        int n=hero?13:5;
        f.mesh(n*2,n*2,[&](float a,float b){
            float q=cosf(a*pi),radius=sinf(a*pi)*(.93f+.21f*q);
            float x=.207f*q-.014f,y=.067f*radius*cosf(b*tau),z=.067f*radius*sinf(b*tau);
            V pos=point(x,y+.026f*sq(q),z);
            V normal=norm(u*(q*.38f)+w*(cosf(b*tau)*radius)+v*(sinf(b*tau)*radius));
            float dip=bell((x-.022f)*11)*s(.051f,.006f,y)*s(.012f,.06f,abs(z));
            V col=whitecoat(pos,normal)*(.97f-.24f*dip);
            col=mix(col,rgb(0xb4a38c),.52f*s(.044f,.059f,y)*s(.105f,.031f,x));
            return RayVertex{pos,col};
        });
        f.ellipsoid(point(.152f,.049f,0),u*(.071f*size),w*(.059f*size),v*(.050f*size),n,whitecoat);
        f.tube(n,7,[&](float q){return std::pair{point(.19f+q*.126f,.046f-.015f*quart(q),0),size*(.018f*(1-sq(q))+.0015f)};},
            [&](V,V n,float,float){return rgb(0xff9f1d)*(.83f+.31f*dot(n,light));});
        f.mesh(3,10,[&](float x,float y){
            float b=y-.5f;
            V q=point(-.115f-.189f*x+.057f*sq(b),.004f+.019f*x,-b*(.082f+.11f*x));
            return RayVertex{q,mix(rgb(0x837881),rgb(0xffffdf),s(-.14f,1.f,x)+.12f*cosf(y*52.f))};
        });
        for(float sign:{-1.f,1.f}){
            if(hero){
                V ep=point(.168f,.064f,.048f*sign);
                f.ellipsoid(ep,u*(.0093f*size),w*(.0093f*size),v*(.0066f*size),6,[&](V,V n){return rgb(0x170d18)+white*quart(quart(sat(dot(n,light))));});
            }
            float first=.19f+.67f*sinf(flap),last=-.24f+.9f*sinf(flap-.76f);
            f.mesh(hero?112:16,hero?14:6,[&](float a,float b){
                float elbow=s(.32f,.64f,a);
                float chord=(.157f+.049f*sinf(a*pi))*(1-.98f*powf(a,2.85f));
                float wrist=max(0.f,a-.51f);
                float x=.052f+.043f*a-.318f*powf(a,2.73f)+.109f*elbow;
                float y=(a-wrist)*sinf(first)*.642f+wrist*sinf(last)*.642f;
                float z=((a-wrist)*cosf(first)+wrist*cosf(last))*.642f;
                y+=.039f*elbow*(1-elbow);
                float span=mix(.053f*sqrtf(a),z,open);
                float ax=mix(.022f-a*.208f,x,open);
                float h=mix(.042f-.029f*a,y,open)+.019f*sinf(pi*b)-.034f*b;
                float tip=.025f*wave(128*a+2.61f*b)*s(.34f,.72f,a)*sq(b);
                h+=.008f*wave(128*a+2.61f*b)*sq(b)*s(.43f,.86f,a);
                V q=point(ax-chord*b-tip,h,sign*span);
                float lightface=.77f+.23f*dot(w*cosf(first)-v*(sinf(first)*sign),light);
                V c=mix(rgb(0xf9f1de),rgb(0x718299),(.21f+.54f*b)*lightface);
                c+=V(.26f,.21f,.13f)*bell(b*9);
                c*=.81f+.19f*wave(128*a+b*2.1f);
                c*=.92f+.09f*sinf(7*a+9*b);
                c=mix(c,rgb(0x19172a),s(.68f,.76f,a+.12f*b));
                if(a>.76f)c+=V(.78f,.76f,.7f)*bell((b-.72f)*14)*quart(wave(93*a));
                return RayVertex{q,c*(.86f+.37f*lightface)};
            });
        }
    }
    void flock(){
        for(int i=0;i<53;i++){
            auto r=[&](int n){return rnd(i*130+472+n);};
            float x=r(1)*5.21f-2.68f;
            V root=rock(x,1.f,r(2)*1.6f-.84f);
            float size=.219f+.194f*r(4);
            float release=.087f+.094f*r(5)+.036f*abs(x);
            float sign=r(3)>.46f?1:-1;
            V velocity={sign*(1.52f+3.55f*r(7)),1.32f+2.28f*r(8),-3.04f+5.72f*r(9)};
            auto path=[&](float a){
                float dt=max(0.f,a-release);
                float lift=s(0.f,.14f,dt);
                V p=root+velocity*(dt*(.52f+.48f*lift));
                p.y+=.067f*size+.215f*lift-4.2f*dt*dt*(r(12)*.83f+.26f)+.11f*lift*sinf(13*dt+tau*r(14));
                p.z+=1.72f*dt*dt*sinf(5*dt+tau*r(10));
                return p;
            };
            V p=path(t),v=path(t+.001f)-path(t-.001f);if(len2(v)<1e-8f)v=V(sign,0,velocity.z);
            float open=s(release-.032f,release+.024f,t);
            v.y*=.47f;
            bird(p,v,size,t*(60+12*r(13))+tau*r(11),.27f*sinf(20*t+r(8)),open,false);
        }
        // One of the nearest birds banks under the camera as the plume breaks.
        auto path=[&](float a){
            return cubic(V(5.18f,3.38f,6.16f),V(3.47f,3.42f,5.91f),V(4.06f,1.91f,5.28f),V(-2.48f,2.71f,4.48f),a);
        };
        float a=(t-.333f)/.682f;
        V p=path(a)+Y*(.024f*sinf(22.62f*a+1.2f));
        bird(p,path(a+.004f)-path(a-.004f),.92f,a*22.62f+.16f,.52f*sinf(7.9f*a)+.19f,1.f,true);
    }
    void scene(){
        V eye={-1.36f+1.22f*t,1.32f+.32f*t,-.24f-.94f*t};
        f.aim(eye,{.06f,1.64f,7.1f},1.28f);
        f.sky([&](V ray,int,int){return sky(ray);});
        distant();arch();debris();sea();splash();haze();flock();
        f.read(.5f);
    }
};
inline void render(Film& f,int frame){
    for(float k : {-1.f,1.f}){
        f.jitterX=.112f*k;f.jitterY=-.112f*k;
        Bank shot{f,clamp((frame+.061f*k)/143.f,0.f,1.f)};
        shot.scene();
    }
    f.glow(.85f,.1f,7);
    f.print(frame,.028f,.28f);
}
}
