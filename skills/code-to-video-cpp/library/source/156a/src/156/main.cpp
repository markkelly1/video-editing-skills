#include "atelier.hpp"

unsigned scramble(unsigned x){x^=x>>16;x*=0x7feb352d;x^=x>>15;x*=0x846ca68b;x^=x>>16;return x;}
float random01(unsigned i){return (scramble(i)&65535)/65535.f;}
float frac(float x){return x-floorf(x);}
float noise(float x,float y){
    int i=floorf(x),j=floorf(y);float a=smooth(frac(x),0,1),b=smooth(frac(y),0,1);
    auto n=[](int x,int y){return random01(unsigned(x)+unsigned(y)*47383u);};
    return (n(i,j)*(1-a)+n(i+1,j)*a)*(1-b)+(n(i,j+1)*(1-a)+n(i+1,j+1)*a)*b;
}
// A broad-shouldered bear in profile. Key sections specify centre and radii
// through the ribs, shoulder, cheeks and lower jaw.
enum Skin {Fur=1,Muzzle,Ear,Dark,Nose,Eye,Catchlight,Foot,Rear};
struct Bear:Model {
    float step,bob,lift,t,travel;
    Frame head;
    struct Ring{V c;float a,b;};
    void loft(const vector<Ring> &path,bool leg,int kind,int seed,int strands){
        int L=path.size()-1;
        auto point=[&](float u,float phi){
            int i=min(L-1,int(u));float k=u-i;
            auto a=path[max(0,i-1)],b=path[i],c=path[i+1],d=path[min(L,i+2)];
            auto cubic=[&](auto a,auto b,auto c,auto d){
                return b+((c-a)+((a*2-b*5+c*4-d)+((b-c)*3+d-a)*k)*k)*(.5f*k);
            };
            V mid=cubic(a.c,b.c,c.c,d.c);
            float x=cubic(a.a,b.a,c.a,d.a),z=cubic(a.b,b.b,c.b,d.b);
            V dir=leg?X:Y;
            float hair=.0014f*sinf(phi*21+u*5.6f)+.00064f*sinf(phi*43.2f-u*8.7f);
            return mid+dir*(cosf(phi)*(x+hair))+Z*(sinf(phi)*(z+hair));
        };
        auto sample=[&](float u,float phi){
            V p=point(u,phi);
            V du=point(min(float(L),u+.016f),phi)-point(max(0.f,u-.016f),phi);
            V dv=point(u,phi+.016f)-point(u,phi-.016f);
            return Vertex{p,unit(cross(dv,du))};
        };
        int M=leg?39:82;
        surface(M,L*6,kind,[&](int i,int j){return sample(j/6.f,2*PI*i/M);});
        // Short tapered locks follow the skin through the turn and gait.
        for(int i=1;i<=strands;i++){
            float u=(.009f+.982f*random01(seed+i))*L;
            float phi=2*PI*random01(seed+i*16);
            auto a=sample(u,phi);
            float len=(.009f+.039f*random01(i*42+seed))*(leg?.71f:1.f);
            if(!leg&&a.p.x>1.26f)len*=.311f;
            V v=unit(a.n*.75f+V{leg?-.18f:-.65f,-.66f,.16f*sinf(float(i))});
            V n=unit(cross(v,Z))*(.003f+.005f*random01(i*67+seed));
            triangles.push_back({{a.p-n,a.n},{a.p+n,a.n},{a.p+v*len,a.n},int(kind)});
        }
    }
    // The forward velocity is integrated once. Each planted paw stays on its
    // ground coordinate while the shoulder and the camera travel over it.
    void paw(bool front,int side){
        float phase=(side>0?0:22.5f)+(front?11.25f:0);
        float offset=-.333f+phase*.027f-travel;
        float height=0,rollAngle=0;
        for(float start:{phase,phase+45}){
            float u=rise(t,start,start+16.5f);
            offset+=1.215f*smooth(u,0,1);
            height+=.176f*sq(sinf(PI*u));rollAngle-=.264f*sinf(2*PI*u)*sinf(PI*u);
        }
        float foot=(front?.825f:-1.135f)+offset,z=(front?.311f:.287f)*side;
        float shoulder=(front?.85f:-1.23f)+.251f*offset;
        float joint=front?.751f+.35f*offset:-1.086f+.53f*offset;
        int ink=side>0?Foot:Rear;
        vector<Ring> r;
        r.push_back({{shoulder,1.495f+bob,z*.51f},.08f,.044f});
        r.push_back({{shoulder,1.226f+bob,z*.71f},front?.329f:.392f,.237f});
        r.push_back({{shoulder*.645f+joint*.355f,.905f+.035f*height,z*.914f},front?.306f:.377f,.197f});
        r.push_back({{joint,.618f+.435f*height,z},front?.226f:.289f,.163f});
        r.push_back({{joint*.367f+foot*.633f-(front?.019f:.076f),.396f+.756f*height,z},front?.177f:.178f,.142f});
        r.push_back({{foot-.041f,.181f+height,z},.131f,.136f});
        r.push_back({{foot-.014f,.088f+height,z},.12f,.117f});
        loft(r,true,ink,front?874521:142878,3157);
        Frame old=f;f=roll({foot,.09f+height,z},rollAngle);
        orb({.043f,0,0},{.202f,.102f,.149f},ink,24);
        for(int j=-2;j<=2;j++){
            float x=.186f-.011f*j*j;
            orb({x,-.011f,j*.051f},{.087f,.071f,.049f},ink,16);
            cyl({x+.053f,-.015f,j*.051f},{x+.109f,-.058f,j*.053f},.018f,Dark,11,.002f);
        }
        f=old;
    }
    explicit Bear(float clock):t(clock){
        step=min(1.f,t/99.f);float dec=clamp(t-78.f,0.f,24.f);
        travel=.027f*(min(78.f,t)+dec-dec*dec/48.f);
        bob=.028f*sinf(2*PI*t/22.5f)*(1-smooth(t,80,109))+.014f*sinf(t*.117f);
        lift=ease(t,73,124);
        float angle=-.171f-.123f*smooth(t,10,58)+.603f*lift+.023f*sinf(t*.244f);
        V pivot={.929f,1.338f,0};head=roll(pivot+Y*bob,angle);head.p=head.p-head.v(pivot);
        for(int side:{-1,1})for(bool front:{true,false})paw(front,side);
        vector<Ring> spine;
        auto rib=[&](float x,float low,float high,float half){
            V p={x,(low+high)*.5f,0};float k=smooth(x,.709f,1.352f);
            p=mix(p+Y*bob,head(p),k);
            spine.push_back({p,(high-low)*.5f,half});
        };
        rib(-1.758f,1.121f,1.186f,.036f);rib(-1.689f,.907f,1.426f,.278f);
        rib(-1.496f,.744f,1.623f,.407f);rib(-1.23f,.651f,1.711f,.51f);
        rib(-.887f,.65f,1.689f,.538f);rib(-.558f,.593f,1.684f,.525f);
        rib(-.265f,.541f,1.736f,.562f);rib(.212f,.537f,1.824f,.597f);
        rib(.534f,.604f,1.943f,.583f);rib(.769f,.677f,1.979f,.529f);
        rib(.962f,.801f,1.884f,.471f);rib(1.135f,.954f,1.754f,.379f);
        rib(1.37f,1.019f,1.786f,.349f);rib(1.533f,1.047f,1.689f,.293f);
        rib(1.689f,1.076f,1.525f,.216f);rib(1.906f,1.118f,1.451f,.161f);
        rib(2.009f,1.154f,1.398f,.093f);rib(2.047f,1.231f,1.326f,.061f);
        loft(spine,false,Fur,77,24150);
        f=head;
        for(int s:{-1,1}){
            orb({1.291f,1.731f,.218f*s},{.122f,.149f,.096f},Ear,32);
            orb({1.317f,1.754f,.281f*s},{.079f,.097f,.028f},Dark,26);
            orb({1.332f,1.716f,.294f*s},{.065f,.071f,.025f},Ear,22);
            float blink=1-.939f*expf(-sq((t-91)/1.65f));
            V eye={1.619f,1.476f,.207f*s};
            orb(eye,{.05f,.035f*blink,.041f},Dark,28);
            orb(eye+Z*(.037f*s),{.032f,.026f*blink,.012f},Eye,22);
            orb(eye+V{.006f,.008f*blink,.048f*s},{.011f,.009f*blink,.008f},Catchlight,16);
            cyl({1.778f,1.214f,.179f*s},{1.986f,1.216f,.114f*s},.011f,Dark,12);
            orb({2.041f,1.392f,.115f*s},{.032f,.019f,.021f},Dark,18);
        }
        orb({1.995f,1.371f,0},{.103f,.089f,.133f},Nose,32);
        f={};
    }
};

#include "forest.hpp"

void doubleExposure(int w,int h,float t,unsigned char* dst){
    Bear bear(t);
    Forest forest(t);
    int aa=w>700?2:3,W=w*aa,H=h*aa;
    V center={.287f-.179f*bear.step,1.094f+.074f*bear.lift,0};
    float span=5.114f+.274f*bear.lift;
    Lens eye(center,{.085f+.087f*bear.step,.029f,1},W,H,span);
    Target first(eye);first.draw(bear);
    Lens country({.432f*t/143,1.06f,0},{.28f-.27f*t/143,.037f,1},W,H,span);
    Target second(country);second.draw(forest);
    const V paper={250,248,241};
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        V result={};
        for(int Y0=y*aa;Y0<y*aa+aa;Y0++)for(int X0=x*aa;X0<x*aa+aa;X0++){
            int i=Y0*W+X0;
            bool beast=first.d[i]!=emptyZ,tree=second.d[i]!=emptyZ;
            V p=eye.at(X0+.5f,Y0+.5f,beast?first.d[i]:0);
            V world=country.at(X0+.5f,Y0+.5f,0);
            V c=paper;
            if(beast){
                int tag=first.col[i].c;
                V n=first.norm[i];if(dot(n,eye.dir)<0)n=-n;
                float hair=noise(p.x*51-p.y*31,p.y*176);
                float soft=sat(dot(n,unit({.54f,.824f,.21f})));
                float value=.388f+.826f*soft+.229f*hair;
                V fur=V{51,57,53}*value;
                if(tag==Rear)fur=fur*.613f;
                if(p.x>1.552f&&tag==Fur)fur=fur+V{76,63,39}*(smooth(p.x,1.524f,1.92f)*value);
                if(tag==Ear)fur=fur*.85f;
                if(tag==Dark||tag==Eye||tag==Nose)fur=V{16,21,22}*(.77f+.839f*soft);
                if(tag==Nose)fur=fur+V{44,39,36}*powf(sat(dot(n,unit({.24f,.76f,.72f}))),8.f);
                if(tag==Catchlight)fur={254,235,189};
                float sky=smooth(world.y,.91f,1.862f);
                V ridge=mix(V{236,204,165},V{217,232,226},sky);
                float sun=len(V{world.x-.434f,world.y-1.479f,0});
                ridge=mix(ridge,V{255,177,68},1-smooth(sun,.182f,.218f));
                if(tree)ridge=rgb(second.col[i].c)*(.961f+.047f*second.norm[i].y);
                if(tree&&second.d[i]<-.74f)ridge=mix(ridge,V{225,207,167},.172f);
                float mask=smooth(p.y,.135f,.891f)*(1-smooth(p.x,.836f,1.469f))*
                          smooth(p.x,-1.751f,-1.352f);
                mask*=1-.185f*(1-dot(n,eye.dir));
                if(tag==Rear)mask*=.449f;
                if(tag!=Fur&&tag!=Foot&&tag!=Rear)mask=0;
                if(tag==Fur)mask*=1-.53f*smooth(p.x,.69f,1.291f)*smooth(p.y,1.258f,1.622f);
                c=mix(fur,ridge,mask);
            }
            if(tree&&second.col[i].gloss<0)c=V{19,40,42};
            result=result+c;
        }
        float paperGrain=(random01(y*w+x)-.5f)*3;
        writePixel(dst+3*(y*w+x),result/float(aa*aa)+ONE*paperGrain);
    }
}
int main(int argc,char**argv){return movie(argc,argv,doubleExposure);}
