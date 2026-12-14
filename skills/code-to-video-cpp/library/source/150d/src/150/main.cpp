#include "light.hpp"
enum Material {StageFloor=1,Stock,Card,Edge,Shell,Pier,Pane,Shutter,Trunk,Tree,Stone,
               Railing,Tread,Pool,Roof};
struct Study {
    float f,phase,open,spin;
    V eye,aim;
    Study(float f):f(f){
        phase=ramp(-27,172,f);
        open=ramp(8,72,f)-ramp(91,139,f);
        spin=.519f-.907f*phase;
        aim=V(.021f,.308f+.192f*open,.021f);
        eye=aim+ry(V(0,5.676f+.602f*open,10.728f),spin);
    }
};
struct StudioModel:Mesh{
    Study q;
    void base(){
        box({0,-.157f,0},{6.393f,.145f,3.975f},Stock);
        box({0,-.056f,0},{6.446f,.064f,4.021f},Card);
        box({0,-.011f,0},{6.463f,.027f,4.041f},Stock);
        // Reveals in the groundwork leave the edge of each sheet visible.
        for(float side:{-1.f,1.f}){
            box({side*2.627f,.019f,.064f},{.869f,.034f,3.734f},Card);
            box({side*2.684f,.048f,-.832f},{.809f,.041f,1.912f},Stock);
        }
        for(int i=0;i<8;i++)
            box({-1.845f+.416f*i,.014f,1.704f},{.409f,.023f,.394f},Stone);
    }
    void stair(){
        for(int i=0;i<10;i++){
            float depth=1.403f-.113f*i;
            float t=.045f*(i+1);
            box({0,.5f*t,.119f+depth*.5f},{1.44f,t,depth},Tread);
        }
        box({.006f,.218f,-.573f},{2.482f,.444f,1.768f},Shell);
        for(float side:{-1.f,1.f}){
            float x=side*.773f;
            beam({x,.056f,1.523f},{x,.527f,.299f},.121f,.074f,Card);
            for(int i=0;i<5;i++){
                float t=i/4.f;
                V p(x,.087f+.435f*t,1.533f-1.214f*t);
                rod(p,p+V(0,.214f),.009f,.009f,Railing,10);
            }
            rod({x,.305f,1.533f},{x,.739f,.307f},.014f,.014f,Railing,12);
        }
    }
    void left(){
        // The reading room cantilevers over a colonnade.
        box({-1.562f,.247f,-.263f},{1.503f,.498f,2.246f},Shell);
        box({-1.544f,.568f,-.35f},{1.529f,.154f,2.148f},Card);
        box({-1.791f,.882f,-.597f},{.963f,.574f,1.326f},Pier);
        box({-1.553f,.877f,.271f},{1.414f,.559f,.042f},Pane);
        for(int i=0;i<9;i++){
            float x=-2.261f+i*.174f;
            box({x,.885f,.312f},{.017f,.549f,.026f},Railing);
        }
        for(int i=0;i<5;i++){
            float x=-2.256f+i*.331f;
            box({x,.896f,.641f},{.064f,.559f,.192f},Pier);
        }
        box({-1.67f,1.202f,-.279f},{1.959f,.133f,2.334f},Card);
        box({-1.661f,1.518f,-.399f},{1.777f,.522f,2.019f},Shell);
        box({-1.674f,1.779f,-.314f},{1.921f,.096f,2.213f},Roof);
        box({-1.674f,1.856f,-.314f},{1.607f,.059f,1.892f},Card);
        // Shallow clerestory slot and upright facets add a scale cue.
        box({-1.688f,1.493f,.622f},{1.482f,.213f,.036f},Pane);
        for(int j=0;j<17;j++)
            box({-2.423f+.0917f*j,1.493f,.681f},{.021f,.236f,.094f},Card,Basis::rotated(-.387f));
        for(int j=0;j<3;j++){
            box({-1.938f+.276f*j,1.921f,-.492f},{.202f,.072f,1.074f},Stock);
            box({-1.938f+.276f*j,1.963f,-.492f},{.164f,.024f,1.033f},Edge);
        }
    }
    void gallery(){
        // The right wing has a sunken, open court, with a narrow bridge on piers.
        box({1.498f,.224f,-.319f},{1.375f,.45f,2.19f},Shell);
        box({1.639f,.482f,-.381f},{1.697f,.066f,2.453f},Card);
        box({1.647f,.888f,-1.207f},{1.431f,.819f,.43f},Shell);
        box({1.104f,.858f,-.488f},{.544f,.789f,1.396f},Shell);
        box({1.808f,.887f,-.467f},{1.011f,.727f,.029f},Pane);
        for(int i=0;i<4;i++){
            float x=1.337f+.319f*i;
            box({x,.86f,.614f},{.071f,.742f,.121f},Pier);
        }
        for(int j=0;j<5;j++){
            float z=.407f-.319f*j;
            box({2.32f,.861f,z},{.074f,.739f,.094f},Pier);
        }
        box({1.655f,1.246f,-.297f},{1.878f,.114f,2.39f},Roof);
        box({1.65f,1.319f,-.297f},{1.712f,.038f,2.201f},Card);
        for(float side:{-1.f,1.f}){
            box({1.65f+side*.866f,1.335f,-.296f},{.034f,.079f,2.20f},Pier);
            box({1.65f,1.335f,-.296f+side*1.104f},{1.722f,.079f,.038f},Pier);
        }
        box({1.791f,.036f,1.299f},{1.717f,.069f,.721f},Stone);
        box({1.791f,.073f,1.299f},{1.63f,.017f,.644f},Pool);
        for(int k=0;k<4;k++)box({1.007f+.121f*k,.096f,1.308f},{.065f,.042f,.659f},Card);
    }
    void louvre(){
        box({0,.863f,-1.253f},{1.826f,.861f,.241f},Shell);
        box({0,.804f,-1.114f},{.671f,.697f,.047f},Pane);
        for(float side:{-1.f,1.f}){
            box({side*.844f,.854f,.514f},{.124f,.814f,.179f},Pier);
            box({side*.793f,1.312f,-.301f},{.074f,.073f,2.041f},Railing);
        }
        box({.013f,1.319f,-1.287f},{1.676f,.071f,.111f},Card);
        for(int j=0;j<9;j++){
            float travel=ramp(42,71,q.f)-ramp(83,108,q.f);
            float z=-1.136f+(.215f-.134f*travel)*(8-j);
            float at=(q.f-1.47f*j);
            float t=ramp(4,29,at)-ramp(109,132,q.f-1.23f*(8-j));
            V p(0,1.338f,z);
            rod(p+V(-.803f,0),p+V(.803f,0),.017f,.017f,Railing,10);
            rounded(p,{1.477f,.036f,.209f},.007f,Shutter,Basis::rotated(0,0,-1.384f*t));
        }
        // A folded stair winds up around a pin in the inner court.
        V axis(-.146f,.438f,-.512f);
        rod(axis,axis+V(0,.755f),.039f,.039f,Card);
        for(int i=0;i<16;i++){
            float a=i*.293f-.472f;
            V p=axis+ring(a)*.231f+V(0,.044f*(i+1));
            box(p,{.419f,.039f,.096f},Tread,Basis::rotated(-a));
            if(i%2==0){
                V r=p+ring(a)*.181f;
                rod(r,r+V(0,.108f),.008f,.008f,Railing,8);
            }
        }
        tube([&](float v){return axis+ring(v*14*.293f-.472f)*.413f+V(0,.152f+.616f*v);},
             .009f,Card,61,8,V(0,1,0));
    }
    void tree(V foot,float size,int seed){
        auto pt=[&](V p){return foot+size*p;};
        V fork=pt({.016f,.49f,.041f});
        rod(foot,fork,.024f*size,.014f*size,Trunk,10);
        int index=0;
        for(int i=0;i<9;i++){
            float a=i*2.394f+seed;
            float y=.637f+.271f*i/9;
            float d=.25f-.011f*i;
            V p=pt(ring(a)*d+V(0,y));
            rod(mix(foot,fork,.517f+i*.061f),p,.009f*size,.004f*size,Trunk,8);
            for(int j=0;j<7;j++){
                float r=.079f*size*(1+.519f*hash2(i,j));
                V ctr=p+size*V(.226f*hash2(index,seed),.201f*hash2(seed,index),.263f*hash2(index,712));
                rod(p,ctr,.003f*size,.002f*size,Trunk,6);
                s.patch(10,7,Tree,[&](float u,float v){
                    float b=(v-.5f)*(pi-.001f);
                    V n=ring(u*turn)*cosf(b)+V(0,sinf(b));
                    float rough=1+.426f*hash2(int(u*10+.01f)+12*index,int(v*7+.01f));
                    return ctr+n*(r*rough);
                });
                index++;
            }
        }
    }
    void build(bool full){
        (void)full;
        base();stair();left();gallery();louvre();
        tree({-2.722f,.036f,1.299f},1.286f,7);
        tree({-2.241f,.016f,1.407f},.685f,4);
        tree({2.807f,.069f,-.614f},1.041f,9);
        tree({2.863f,.069f,-1.436f},1.132f,13);
    }
};
struct Print {
    Study q;
    void photograph(int w,int h){
        int aa=2;
        Stage camera(w*aa,h*aa,Camera(q.eye,q.aim,10.09f-.67f*gauss((q.f-82)/36)));
        V key=unit({-.294f,1.276f,-.966f});
        V soft=unit({-.753f,1.103f,1.238f});
        Stage source(1696,1432,Camera(key*26,{0,.349f,0},9.472f));
        Stage sheet(1368,1056,Camera(soft*29,{0,.427f,0},9.267f));
        Stage dome(1234,1052,Camera({2.817f,30,-3.932f},{0,.402f,0},8.317f));
        StudioModel{{camera},q}.build(true);
        StudioModel{{source},q}.build(false);
        StudioModel{{dome},q}.build(false);StudioModel{{sheet},q}.build(false);
        auto shade=[&](int m,V p,V n,V e,V uv){
            if(m==StageFloor){
                float a=max(fabsf(p.x)-3.204f,0.f),b=max(fabsf(p.z)-1.993f,0.f);
                float shade=.683f*gauss(sqrtf(a*a+b*b)/.149f);
                float cast=.619f*shadeDepth(source,p,n,.111f)+.719f*shadeDepth(sheet,p,n,.091f);
                float wash=.837f+.338f*tanhf(.269f*p.z)-.011f*p.x;
                return V(.341f,.405f,.447f)*(wash*(1-shade)*(1-.371f*cast));
            }
            float k=clamp1(dot(n,key));
            float sky=clamp1(dot(n,unit({.411f,1,-.344f})));
            float shadow=k>0?shadeDepth(source,p,n,.033f):0;
            float ambient=shadeDepth(dome,p,n,.137f,1.949f);
            float edge=fres(clamp1(dot(e,n)));
            float value=.914f;
            if(m==Pane)value=.417f+.079f*uv.y;
            if(m==Edge)value=.777f;
            if(m==Shell)value=.959f;
            if(m==Shutter||m==Roof)value=.967f;
            if(m==Card||m==Railing)value=1.019f;
            if(m==Trunk)value=.741f;
            if(m==Tree)value=.963f;
            if(m==Stock)value=.963f;
            if(m==Pool)value=.612f+.271f*edge;
            if(m==Stone)value=.836f;
            float contact=1;
            if(p.y<.132f){
                auto rect=[&](float x,float z,float u,float v,float width){
                    float dx=max(fabsf(p.x-x)-u,0.f),dz=max(fabsf(p.z-z)-v,0.f);
                    return gauss(sqrtf(dx*dx+dz*dz)/width);
                };
                if(m!=Shell&&m!=Tread){
                    contact*=1-.237f*rect(-1.566f,-.264f,.744f,1.136f,.143f);
                    contact*=1-.216f*rect(1.498f,-.319f,.699f,1.133f,.14f);
                    contact*=1-.186f*rect(0,.812f,.732f,.712f,.118f);
                }
            }
            float occlusion=(1-.261f*ambient)*contact;
            float fill=clamp1(dot(n,soft));
            float fall=fill>0?shadeDepth(sheet,p,n,.066f):0;
            V diffuse=V(.631f,.683f,.729f)*(.812f+.114f*sky+.028f*n.y+.116f*clamp1(n.z));
            V light=V(.281f,.259f,.221f)*(k*(1-shadow));
            V warm=V(.468f,.414f,.362f)*(fill*(1-fall));
            return value*(occlusion*diffuse+light+warm+V(.036f*edge));
        };
        auto bg=[&](V eye,V r){
            V p=eye+r*((-.229f-eye.y)/r.y);
            return shade(StageFloor,p,V(0,1),-unit(r),{});
        };
        vector<V> image(w*h);
        vector<float> depth(w*h);
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            V c;
            for(int j=0;j<aa;j++)for(int i=0;i<aa;i++)
                c+=camera.sample(x*aa+i,y*aa+j,shade,bg);
            int id=y*w+x;
            V signal=c/(aa*aa);
            auto shoulder=[](float v){return v<.857f?v:.857f+.143f*(1-expf(-7.01f*(v-.857f)));};
            image[id]=V(shoulder(signal.x),shoulder(signal.y),shoulder(signal.z));
            depth[id]=1/max(1e-8f,camera.buf[(y*aa)*w*aa+x*aa].inv);
        }
        vector<V> near=image,far=image;
        blur(near,w,h,max(1,int(w*.00142f)));
        blur(far,w,h,max(1,int(w*.00266f)));
        float centre=len(q.eye-q.aim);
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            int i=y*w+x;
            float dist=fabsf(depth[i]-centre);
            float soft=ramp(.991f,2.771f,dist);
            float falloff=1-.193f*(sq(float(x)/w-.5f)+sq(float(y)/h-.5f));
            image[i]=mix(mix(image[i],near[i],soft),far[i],ramp(2.33f,4.173f,dist))*falloff+V(.009f*hash2(x,y));
        }
        deliver(image);
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),start=atoi(argv[4]),count=atoi(argv[5]);
    for(int i=0;i<count;i++)Print{Study(start+i)}.photograph(w,h);
}
