#include "ink3.hpp"

// A synthetic graph, two communities. Each cluster is a small tree with a
// cross-linked inner ring. Candidate gateways are ordinary vertices.
constexpr int group=57,N=group*2,S=4;
using Points=array<V,N>;
struct Link{int a,b;float rest,k;};
float sizeOf(int i);
struct Network {
    Points p{},v{};
    vector<Link> links;
    array<Points,144> pose;
    float snap=-1,join=-1;
    int A=1,B=group+1;
    array<float,N> arrival;
    void topology(){
        for(int g:{0,1}){
            int start=g*group;float side=g==0?-1.f:1.f;
            p[start]=X*(side*1.839f);
            for(int i=1;i<39;i++){
                int branch=i<=8?i:3+(i-9)/5;
                float phi=(branch-1)*.25f*PI+g*.054f;
                V dir={-side*cosf(phi),sinf(phi),.275f*sinf(3*phi+.73f*g)};
                V center=p[start]+dir*1.005f;
                if(i<=8){
                    p[start+i]=center;
                    links.push_back({start,start+i,i<=2?1.228f:.846f,.079f});
                    if(i>3)links.push_back({start+i-1,start+i,.816f,.021f});
                }else{
                    float a=(i-9)%5*1.257f+.526f*branch;
                    p[start+i]=center+dir*.224f+V{cosf(a)*.472f,sinf(a)*.472f,random01(i*9+g)-.5f};
                    links.push_back({start+branch,start+i,.31f+.296f*random01(start+i),.061f});
                    if((i-9)%5==2)links.push_back({start+i-1,start+i,.479f,.049f});
                }
            }
            // Extra pendant vertices and a sparse set of ties across branches.
            for(int i=39;i<group;i++){
                int parent=9+((i-39)*7+11*g)%30;
                float a=random01(start+i)*2*PI;
                p[start+i]=p[start+parent]+V{cosf(a)*.266f,sinf(a)*.266f,.091f};
                links.push_back({start+parent,start+i,.209f+random01(4*i+g)*.131f,.059f});
            }
            for(int i=0;i<11;i++){
                int j=i%5;
                int a=9+j*5+(2*i+g)%5,b=14+j*5+(i*3+g*3+2)%5;
                links.push_back({start+a,start+b,.859f,.0031f});
            }
        }
    }
    void spring(Points&f,int i,int j,float L,float k){
        V d=p[j]-p[i];float r=len(d);V u=d*(k*(1-L/max(.01f,r)));
        f[i]=f[i]+u;f[j]=f[j]-u;
    }
    void step(float t){
        Points f={};
        float camera=-.303f+.648f*smooth(t,-12,148);
        V gaze=unit({sinf(camera),.206f,cosf(camera)});
        for(int i=0;i<N;i++)for(int j=0;j<i;j++){
            V d=p[j]-p[i];float r2=max(.009f,dot(d,d)-.909f*sq(dot(d,gaze)));
            float force=.000793f/(r2*sqrtf(r2));
            if(i%group>=39||j%group>=39)force*=.357f;
            float separation=.058f+sizeOf(i)+sizeOf(j);
            force+=.092f*max(0.f,separation/sqrtf(r2)-1);
            d=d-gaze*(.79f*dot(d,gaze));
            V repel=d*force;f[i]=f[i]-repel;f[j]=f[j]+repel;
        }
        for(auto l:links)spring(f,l.a,l.b,l.rest,l.k);
        float pull=smooth(t,1,45),relax=ease(t,49,102);
        float separation=1.824f+.854f*pull-.618f*relax;
        for(int i=0;i<N;i++){
            int j=i%group;float side=i>=group?1.f:-1.f;
            V center={side*separation,.125f*side*sinf(.036f*t),0};
            if(j==0)f[i]=f[i]+(center-p[i])*.324f;
            else if(j<=8){
                float a=(j-1)*.25f*PI+.116f*side*cosf(.032f*t+.24f);
                V anchor={-side*cosf(a),sinf(a),.428f*sinf(3*a+t*.015f)};
                float bias=.021f;
                if(j==1){
                    float old=smooth(t,36,62);
                    anchor={-side*(1.311f-.194f*old),-.549f*old,.065f};bias=.155f;
                }else if(j==2){
                    float reach=smooth(t,48,78);
                    anchor={-side*(.786f+.771f*reach),.985f-.601f*reach,.108f};bias=.17f;
                }
                f[i]=f[i]+(center+anchor-p[i])*bias;
            }else{
                f[i]=f[i]+(center-p[i])*.0031f;
            }
            f[i].z-=.016f*p[i].z;
        }
        if(snap<0){
            if(t>=0&&len(p[1]-p[group+1])>1.766f)snap=t;
            else spring(f,1,group+1,.699f,.066f);
        }
        if(snap>=0&&t>=64&&join<0){
            float shortest=1.e6f;
            for(int a=2;a<group;a++)for(int b=group+2;b<N;b++){
                float d=len(p[a]-p[b]);
                if(d<shortest){A=a;B=b;shortest=d;}
            }
            if(shortest<1.91f||t>=77)join=t;
        }
        if(join>=0)spring(f,A,B,.739f,.068f*smooth(t,join,join+11));
        constexpr float dt=1.f/S;
        for(int i=0;i<N;i++){
            v[i]=(v[i]+f[i]*dt)*.961f;
            p[i]=p[i]+v[i]*dt;
        }
    }
    Network(){
        topology();
        for(int tick=-96*S;tick<144*S;tick++){
            step(tick/float(S));if(tick>=0&&tick%S==0)pose[tick/S]=p;
        }
        // Earliest arrivals follow the graph and the measured length of each
        // edge at reconnection. They do not depend on screen-space distance.
        arrival.fill(1.e6f);arrival[0]=join+2;
        auto relax=[&](int a,int b,float cost){
            arrival[a]=min(arrival[a],arrival[b]+cost);
            arrival[b]=min(arrival[b],arrival[a]+cost);
        };
        for(int n=0;n<N;n++){
            relax(A,B,14);
            for(auto l:links)relax(l.a,l.b,1.35f+len(pose[int(join+9)][l.a]-pose[int(join+9)][l.b])*7.27f);
        }
    }
};
constexpr V lapis={20,61,177},vivid={255,89,28},grey={73,91,107};
float sizeOf(int i){
    int j=i%group;
    if(!j)return .229f;
    if(j>=39)return .027f+.016f*random01(i);
    if(j<=2)return .132f;
    if(j<=8)return .111f+.035f*random01(i);
    return .044f+.041f*random01(3*i+5);
}
void show(int w,int h,float t,unsigned char *dst){
    static Network net;const auto &p=net.pose[int(t)];
    float yaw=-.303f+.648f*smooth(t,-12,148);
    Studio s(w,h,w>720?3:4,{.045f*sinf(t*.051f),.026f,0},{sinf(yaw),.206f,cosf(yaw)},10.492f+1.244f*smooth(t,3,55)-1.246f*ease(t,55,130));
    for(int y=0;y<s.image.h;y++)for(int x=0;x<s.image.w;x++){
        float u=float(x)/s.image.w,v=float(y)/s.image.h;
        s.image.at(x,y)=V{249,248,244}-V{10,11,14}*(.5f*v+.55f*sq(2*u-1));
    }
    auto lit=[](V a,V b,float k){return mix(a,b,k)+V{79,65,50}*(k*(1-k)*4);};
    auto edge=[&](int i,int j,float r,V color){
        if(net.arrival[i]>net.arrival[j])std::swap(i,j);
        float a=net.arrival[i],b=net.arrival[j];
        float u=b>a?rise(t,a,b):float(t>=b);V p0=p[i],p1=p[j],p2=mix(p0,p1,u);
        V ink=i>=group?V{224,116,71}:V{42,101,211};
        if(u<1)s.stroke(p2,p1,r,color);
        if(u>0)s.stroke(p0,p2,r*1.28f,ink);
        if(t>a&&t<b){
            float width=i==net.A&&j==net.B?.122f:.041f;
            s.sphere(p2,width,V{255,141,34},.37f);
        }
    };
    for(auto l:net.links){
        bool left=l.a<group,branch=l.a%group==0;
        V color=left?(branch?V{69,112,192}:V{115,148,205}):(branch?V{108,133,147}:V{155,170,179});
        if(l.k<.01f)color=mix(color,V{238,240,244},.448f);
        edge(l.a,l.b,branch?.014f:l.k<.01f?.0068f:l.b%group>=39?.007f:.0098f,color);
    }
    if(t<net.snap){
        float stress=smooth(len(p[1]-p[group+1]),.95f,1.766f);
        s.stroke(p[1],p[group+1],.027f-.014f*stress,mix(grey,vivid,stress));
    }else if(t<net.snap+9){
        float u=rise(t,net.snap,net.snap+9);
        for(int i:{1,group+1}){
            V a=p[i],b=mix((p[1]+p[group+1])*.5f,a,smooth(u,0,1));
            b.y+=sinf(PI*u)*(i==1?.113f:-.113f);
            s.stroke(a,b,.016f,vivid);
        }
    }
    if(t>=net.join){
        float u=smooth(t,net.join,net.join+9);
        if(u<1){
            V a=p[net.A],b=p[net.B];
            for(int i:{0,1})s.stroke(i?a:b,mix(i?a:b,(a+b)*.5f,u),.024f,grey);
        }else edge(net.A,net.B,.025f,grey);
    }
    for(int i=0;i<N;i++){
        bool left=i<group;float n=random01(i*6093);
        V inactive=left?mix(lapis,V{4,167,206},n*.751f):mix(grey,V{153,174,191},n*.747f);
        float elapsed=t-net.arrival[i],hit=expf(-sq(elapsed/3.9f));
        V color=lit(inactive,left?lapis:mix(vivid,V{244,158,19},.61f*n),smooth(elapsed,-1,4));
        if(i==1||i==group+1)color=lit(color,vivid,smooth(t,10,net.snap)*(1-smooth(t,net.snap,net.snap+13)));
        color=lit(color,V{255,107,11},hit);
        float r=sizeOf(i)*(1+.347f*hit);
        s.sphere(p[i],r,color,.187f,.638f);
    }
    s.image.finish(dst);
}
int main(int argc,char**argv){return movie(argc,argv,show);}
