#include "speed.hpp"
struct Causeway{
    Film& f; Drive k;
    V horizon=V(.559f,.078f,.361f);
    V sky(V p){
        V d=norm(p);
        float y=d.y;
        V c=mix(V(.998f,.129f,.321f),V(.178f,.016f,.255f),s(-.041f,.162f,y));
        c=mix(c,V(.043f,.017f,.153f),s(.128f,.309f,y));
        c+=V(.174f,.044f,.097f)*bell(y*15.91f);
        V sunCenter={-.163f,.104f,1};
        V central=norm(sunCenter);
        float a=dot(central,d),rad=sqrtf(max(0.f,2.f-2*a));
        c+=V(.478f,.088f,.087f)*bell(rad*4.71f);
        if(rad<.158f){
            // Separated horizontal pieces of a distant glowing sphere.
            float z=a-sqrtf(max(0.f,a*a-.975225f));
            float h=(d.y*z-central.y)/.158f;
            float stripe=fract((h+.146f)*5.769f);
            float gap=.164f+.47f*s(.16f,-1.f,h);
            if(h>.214f||stripe>=gap){
                c=mix(V(1.645f,.029f,.306f),V(1.411f,1.012f,.261f),s(-.697f,.954f,h));
            }else c=mix(c,V(.371f,.019f,.184f),.64f);
        }
        return c;
    }
    bool roadRay(V d,float& u){
        if(d.y>=.023f)return false;
        V p=f.cam.eye;
        float q=(d.y<-.00005f?-p.y/d.y:1.e4f);
        float y=p.z+d.z*q;
        if(k.gap(y)||q<0)q=1.e4f;
        for(int sign:{-1,1}){
            float start=(sign<0?k.take:k.land)*19.5f+sign*5.47f;
            float a=d.z*d.z*.038602f,b=2*(p.z-start)*d.z*.038602f-d.y,c=sq(p.z-start)*.038602f-p.y;
            float det=b*b-4*a*c;
            if(det<0)continue;
            for(int h:{-1,1}){
                float t=(-b+h*sqrtf(det))/(2*a);
                float o=-sign*(p.z+t*d.z-start);
                if(t>0&&t<q&&o>=0&&o<=5.47f)q=t;
            }
        }
        u=q;
        return q>0&&q<166.f&&abs(p.x+d.x*q)<4.84f;
    }
    V tarmac(V p,float range){
        float x=abs(p.x),dx=p.x-k.x,dz=p.z-k.z,travel=sat(range/90);
        float s1=fract(.5f+p.x/1.59f)-.5f,s2=fract(.5f+p.z/2.38f)-.5f;
        float px=range/f.cam.fx,pz=px*(1+range/f.cam.eye.y);
        V c=mix(V(.033f,.003f,.079f),V(.179f,.015f,.204f),travel);
        c+=pink*(.154f*bell((p.x+.71f)*.41f)*s(8.f,32.f,range));
        float fall=1-.63f*travel;
        float q=bell(s1*1.59f/max(px,.018f))*(.023f/max(.023f,px));
        float r=bell(s2*2.38f/max(pz,.026f))*(.031f/max(pz,.031f));
        c+=V(.352f,.064f,.768f)*(q+r)*fall;
        float edge=abs(x-4.579f);
        c+=electric*(.25f*bell(edge*8.71f)+1.6f*bell(edge*23.1f));
        c+=pink*(.41f*bell((x-4.772f)*13)+1.2f*bell((x-4.772f)*34));
        float skip=s(.41f,.34f,abs(fract(.158f*p.z)-.5f));
        c+=pink*(skip*bell((x-2.833f)*38.f));
        float near=s(3.78f,.06f,k.ground);
        c*=1-.92f*near*bell(dx*.916f)*bell(dz*.58f);
        c+=electric*(near*.176f*bell((abs(dx)-1.092f)*2.09f)*bell(dz*.513f));
        c+=V(1.f,.024f,.165f)*(near*.471f*bell((abs(dx)-.73f)*3.423f)*bell((dz+3.592f)*.63f));
        c+=pink*(.68f*near*bell((dz+2.392f)*2.694f)*bell(dx*.794f));
        float leapFront=min(abs(p.z-k.take*19.5f),abs(p.z-k.land*19.5f));
        c+=pink*bell(leapFront*3.485f);
        return mix(c,horizon,s(47.f,146.f,range));
    }
    void ground(){
        for(int y=0;y<f.H;y++)for(int x=0;x<f.W;x++){
            V d=f.cam.ray(x+.5f,y+.5f);
            auto& pix=f.pix[y*f.W+x];
            float r;
            if(roadRay(d,r)){
                pix={tarmac(f.cam.eye+d*r,r),1.f/r};
            }else{
                V c=sky(d);
                if(d.y<0){
                    float q=(-8.f-f.cam.eye.y)/d.y;
                    V p=f.cam.eye+d*q;
                    float a=abs(fract(.319f*p.x)-.5f),b=abs(fract(.199f*p.z)-.5f);
                    V abyss=ink+pink*(.28f*bell(a*57.f)+.23f*bell(b*48.f));
                    c=mix(abyss,horizon,s(20.f,104.f,q));
                }
                pix.c=c;
            }
        }
        for(int i=0;i<860;i++){
            V d={(rnd(i*7631u+8)-.5f)*2.05f,.082f+.442f*rnd(i*3453u+11),1};
            if(len(norm(d)-norm(V(-.163f,.104f,1)))>.161f)f.mote(f.cam.eye+norm(d)*222,.314f+.279f*rnd(43*i),white,.68f*rnd(i+134));
        }
    }
    V peak(int x,int j){
        float a=float(abs(x));
        float z=3.28f*j;
        float rise=s(.41f,4.733f,a);
        float range=4.933f+2.246f*a;
        float v=fbm(a*.19f+(x>0?11.f:0.f),j*.198f);
        float height=-1.036f+rise*(2.04f+12.889f*sq(v)+.195f*a);
        return {copysignf(range,x),height,z};
    }
    void mountainFace(V a,V b,V c){
        float view=min({a.z,b.z,c.z})-f.cam.eye.z;
        V n=norm(cross(b-a,c-a));float slope=.42f+.52f*abs(n.y);
        V col=mix(V(.031f,.004f,.118f),V(.181f,.021f,.254f),slope*.68f+.29f*wave(a.z*.174f+a.x*.11f));
        float fog=s(11.f,117.f,view);
        V line=mix(pink,V(.113f,.186f,1.153f),s(9.f,23.f,abs(a.x)));
        float size=max(.0047f,view*.00026f);
        f.fill(f.project(a,X),f.project(b,Y),f.project(c,Z),[&](V w){
            float q=min({w.x,w.y,w.z});
            float glow=bell(q/(size*1.0f))+.138f*bell(q/(size*4));
            return mix(col+line*(glow*.72f*min(1.f,.008f/size)),horizon,.893f*fog);
        });
    }
    void ranges(){
        int start=int(f.cam.eye.z/3.28f)-5;
        for(int side:{-1,1})for(int i=1;i<28;i++)for(int j=start;j<start+51;j++){
            V a=peak(i*side,j),b=peak((i+1)*side,j),c=peak((i+1)*side,j+1),d=peak(i*side,j+1);
            mountainFace(a,b,c);mountainFace(c,d,a);
        }
        for(int side:{-1,1}){
            int j0=int(f.cam.eye.z/4)-1;
            for(int i=j0;i<=j0+26;i++){
                float z=4.f*i;
                if(k.gap(z))continue;
                V base={4.82f*side,k.road(z),z};
                float g=1-.83f*s(30.f,99.f,z-f.cam.eye.z);
                f.tube(1,7,[&](float u){return std::pair{base+Y*(u*.91f),.037f};},
                       [&](V,V,float u,float){return (u>.7f?pink:electric)*g;});
                f.mote(base+Y*.94f,.129f,pink,g*.84f);
            }
        }
    }
    void abutment(){
        // The receiving ramp has a real cross-section. Hide the low roadway behind its apron.
        float z=k.land*19.5f;
        if(z<f.cam.eye.z+.3f)return;
        V a={-4.84f,1.155f,z},b={4.84f,1.155f,z};
        f.quad({a,plum},{b,plum},{b-Y*2.4f,ink},{a-Y*2.4f,ink});
        f.quad({a-Y*2.4f,V(.045f,.011f,.097f)},{b-Y*2.4f,V(.045f,.011f,.097f)},{b-Y*10,ink},{a-Y*10,ink});
        for(int j=0;j<4;j++){
            V y=Y*(.036f+.33f*j)+Z*.014f;
            V col=j==0?pink:electric*(.44f/(1+j));
            f.quad({a-y,col},{b-y,col},{b-y-Y*.053f,col},{a-y-Y*.053f,col});
        }
        for(int i=-4;i<=4;i++){
            V p={i*1.107f,0,z-.017f};
            f.quad({p-X*.068f,plum},{p+X*.068f,plum},{p+X*.068f-Y*8.f,ink},{p-X*.068f-Y*8.f,ink});
        }
    }
    void sparks(){
        for(int i=0;i<290;i++){
            unsigned n=i*3789u+348u;
            float age=k.b-.214f*rnd(n+17);
            if(age<0||age>.763f)continue;
            float rate=s(.527f,.049f,age),side=(i%2==0?1.f:-1.f);
            V p={k.x+side*(.94f+age*(1+4*rnd(n+7))),1.1f+age*(.31f+4.628f*rnd(n))-5.7f*age*age,
                k.z-1.44f-age*(7.885f+5.1f*rnd(n+9))};
            f.mote(p,.018f+.026f*rnd(n+41),mix(pink,V(1.421f,.404f,.107f),rnd(n+8)),rate*1.58f);
        }
    }
    void draw(){
        float s1=s(0.f,2.861f,k.t),s2=s(3.11f,5.952f,k.t);
        float high=bell((k.t-2.948f)*1.52f);
        
        V eye={k.x+3.34f-2.79f*s1+2.871f*s2,1.413f+.107f*s1+.155f*s2+.769f*k.ground-1.521f*k.pitch+.537f*bell((k.t-4.004f)*5.3f),k.z-7.487f-.942f*high+.702f*bell((k.t-4.04f)*3.9f)};
        V look={k.x,eye.y-.403f-.119f*bell((k.t-4.04f)*4.1f),k.z+.657f};
        f.aim(eye,look,1.283f+.056f*s2,-.024f*sinf(k.t*2.145f));
        ground();ranges();abutment();Coupe{f,k}.draw();sparks();
    }
};
int main(int argc,char** argv){
    if(argc!=6)return 2;
    int W=atoi(argv[2]),H=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
    for(int frame=first;frame<first+n;frame++){
        Film f(W,H,2);
        Causeway{f,Drive{frame/24.f}}.draw();f.read();
        f.glow(.387f,.44f,2);f.glow(.443f,.31f,7);
        f.print(frame,.003f,.329f);
    }
}
