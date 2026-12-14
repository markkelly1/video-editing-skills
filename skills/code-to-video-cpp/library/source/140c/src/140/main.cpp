#include "studio.hpp"
#include <string_view>
constexpr float W=1.34f,H=1.695f,Y=-.155f,R=.774f;
enum Mat {Pages=1,Spine,Card,West,East,Trim,Back,Petal,Floret,Stalk,Leaf,Core};
const V ink(.065f,.122f,.365f),cream(1.0f,.941f,.783f),warm(.995f,.281f,.123f);
float edge(float y){return W-sqrtf(max(0.f,sq(R)-sq(y-Y)));}
float edgeLine(float v){
    if(v<.25f)return -H+(Y-R+H)*v*4.f;
    if(v>.75f)return Y+R+(H-Y-R)*(v-.75f)*4.f;
    return Y-R*cosf(turn*(v-.25f));
}
float ease(float v){v=clamp1(v);return v*v*v*(10+v*(-15+6*v));}
// Original type printed in the UV coordinates of the actual travelling paper.
bool letter(char ch,float x,float y){
    if(x<0||x>1||y<0||y>1)return false;
    auto box=[&](float a,float b,float c,float d){return a<=x&&x<=b&&c<=y&&y<=d;};
    auto oval=[&](float a,float b,float rx,float ry){return sq((x-a)/rx)+sq((y-b)/ry)<=1;};
    switch(ch){
        case 'P':return x<.283f || ((box(.24f,.568f,.375f,1)||oval(.557f,.688f,.44f,.312f))&&!(x>.278f&&(box(.24f,.53f,.571f,.804f)||oval(.524f,.687f,.173f,.117f))));
        case 'E':return x<.304f||y<.207f||y>.793f||(x<.904f&&fabsf(y-.5f)<.096f);
        case 'T':return y>.795f||fabsf(x-.5f)<.135f;
        case 'A':return fabsf(x-.5f)<.5f-.32f*y&&(y>.754f||y>.162f&&y<.349f||fabsf(x-.5f)>.216f-.264f*y);
        case 'L':return x<.305f||y<.209f;
        case 'S':return (oval(.49f,.715f,.484f,.287f)&&!(oval(.505f,.719f,.211f,.092f)||box(.5f,1,.6f,.68f)))||
                      (oval(.493f,.293f,.498f,.301f)&&!(oval(.483f,.285f,.219f,.096f)||box(0,.49f,.31f,.393f)));
        case 'I':return fabsf(x-.5f)<.194f;
        case 'U':return (y>.356f&&(x<.269f||x>.73f))||(y<.36f&&oval(.5f,.36f,.5f,.36f)&&!oval(.5f,.36f,.228f,.159f));
        case '0':return oval(.5f,.5f,.5f,.5f)&&!oval(.5f,.5f,.231f,.298f);
        case '3':return ((oval(.48f,.718f,.47f,.285f)&&!oval(.469f,.707f,.204f,.11f))||(oval(.487f,.283f,.51f,.287f)&&!oval(.462f,.298f,.224f,.107f)))&&!(x<.335f&&y>.331f&&y<.674f);
        case 'O':return oval(.5f,.5f,.5f,.5f)&&!oval(.5f,.5f,.205f,.306f);
        case 'F':return x<.3f||y>.8f||(x<.886f&&fabsf(y-.5f)<.1f);
        case 'N':return x<.23f||x>.77f||fabsf(x+y*.74f-.853f)<.15f;
        default:return false;
    }
}
bool line(string_view label,float x,float y,float w,float h,float spacing=.12f){
    float u=x/w;
    if(u<0||u>=1||y<0||y>h)return false;
    float j=u*label.size();return letter(label[int(j)],(j-int(j)-spacing*.5f)/(1-spacing),y/h);
}
bool mast(float x,float y){
    if(y<.876f||y>1.561f)return false;
    float v=(y-.876f)/.685f;
    return letter('P',(x+1.229f)/.472f,v)||letter('E',(x+.716f)/.386f,v)||
           letter('T',(x+.287f)/.483f,v)||letter('A',(x-.143f)/.604f,v)||letter('L',(x-.779f)/.435f,v);
}
bool smallPrint(float x,float y){
    if(x>=-1.208f&&x<=-1.176f&&y>=-1.497f&&y<=-1.385f)return true;
    if(line("SSUE",x+1.161f,y+1.497f,.394f,.112f,.127f))return true;
    if(line("03",x+.713f,y+1.497f,.194f,.112f,.109f))return true;
    if(x>.672f&&x<1.212f&&y>-1.52f&&y<-1.333f){
        float k=(x-.672f)*71;int id=int(k);
        return ((0x59b5336d9dULL>>id)&1U)!=0;
    }
    return fabsf(x)<1.215f&&(fabsf(y-.795f)<.005f||fabsf(y+1.26f)<.006f);
}
struct Scene{
    float f,left,right,open,unfold,spin;
    Scene(float f):f(f){
        left=ease((f-8)/76);right=ease((f-16)/76);
        open=.5f*(left+right);
        unfold=ease((f-38)/87);
        spin=.12f-.184f*smooth((f+23)/184.f)+.036f*sinf(f*.049f);
    }
    V sheet(float side,float u,float y,float z)const{
        float w=side<0?left:right;
        float curl=4*w*(1-w);
        float a=(pi-.044f)*w+curl*(.145f*y+.181f*(u-W*.5f));
        float lip=.064f*curl*sq(u/W);
        V hinge(side*(W+.004f),y,-.035f);
        return hinge+ry(V(-side*u,0,.099f+z+lip),side*a);
    }
    V flower(float a,V p)const{return V(0,Y,.024f)+rz(p,a+spin);}
};
struct Paper{
    Stage &s;Scene t;
    void book(){
        s.patch(16,12,Card,[&](float u,float v){float x=(2*u-1)*W;return V(x,(2*v-1)*H,.011f-.01f*sq(x/W));},false);
        for(float side:{-1.f,1.f}){
            s.patch(2,3,Pages,[&](float u,float v){return V((2*u-1)*W,side*H,.001f-.154f*v);},false);
            s.patch(2,3,side<0?Spine:Pages,[&](float u,float v){return V(side*W,(2*u-1)*H,.001f-.154f*v);},false);
            for(float z:{-.008f,.008f}){
                s.patch(44,296,(side<0?West:East)+(z<0?20:0),[&](float u,float v){
                    float y=edgeLine(v);return t.sheet(side,u*edge(y),y,z);
                },false);
            }
            s.patch(2,296,Trim,[&](float u,float v){
                float y=edgeLine(v);
                return t.sheet(side,edge(y),y,(2*u-1)*.008f);
            },false);
            for(float k:{-1.f,1.f})
                s.patch(44,2,Trim,[&](float u,float v){return t.sheet(side,u*W,k*H,(2*v-1)*.008f);},false);
        }
    }
    void flower(){
        // The tight collar clears the paper opening. Different ranks unfold
        // at staggered times and retain individual curves and thicknesses.
        for(int layer=0;layer<6;layer++){
            int count=17-layer;
            for(int i=0;i<count;i++){
                float j=layer/5.f;
                float a=turn*(i+.382f*layer)/count;
                float phase=sinf(i*13.81f+layer*6.14f);
                float k=ease((t.f-39-6.7f*layer-4*phase)/(74.f+3*phase));
                float L=.573f-.189f*j+k*(.573f-.235f*j)+.032f*phase;
                float lift=(.313f+.205f*j)*(1-.55f*k)+.094f*phase*(.33f+.67f*k)+.027f*sinf(t.f*.073f+i*.283f);
                float breadth=.146f+.109f*k-.074f*j;
                s.patch(22,32,Petal+100*layer,[&](float u,float v){
                    float b=(v-.5f)*(pi-.001f);
                    float r=(1+sinf(b))*.5f;
                    float width=breadth*cosf(b)*(.41f+.71f*r);
                    float w=cosf(turn*u),z=sinf(turn*u);
                    float sweep=(.065f*phase+.026f*sinf(t.f*.067f+phase))*sq(r);
                    V p(.06f+L*r,sweep+width*w,
                        .028f+.268f*j+lift*sq(r)+.069f*sinf(pi*r)+.046f*w*w*cosf(b)+.027f*phase*sinf(r*turn));
                    p.z+=.017f*z*cosf(b)+.019f*gauss(w/.17f)*cosf(b);
                    return t.flower(a,p);
                });
            }
        }
        s.ball({0,Y,.354f},V(.269f,.269f,.169f),Core,72,36);
        for(int i=0;i<253;i++){
            float a=i*2.3999632f;float d=.245f*sqrtf((i+.5f)/253);
            V p=t.flower(a,V(d,0,.504f-.092f*sq(d/.245f)+.008f*cosf(3.612f*i)));
            s.ball(p,V(.018f,.018f,.028f),Floret,8,6);
        }
    }
    void build(){book();flower();}
};
struct Press {
    const Stage &key;Scene t;
    float shadow(V p,float bias,float spread)const{
        Vertex h=key.project(p,V());
        if(h.x<12||h.y<12||h.x>=key.w-12||h.y>=key.h-12)return 0;
        float sum=0;
        static const V pcf[]={{0,0},{.74f,.42f},{-.31f,.583f},{-.53f,-.207f},{.145f,-.582f},
                              {-.85f,.376f},{.592f,-.254f},{.247f,.863f},{-.507f,-.781f},{.452f,.106f},{-.156f,.18f},{.542f,-.707f}};
        for(V a:pcf){
            int x=roundf(h.x+spread*a.x),y=roundf(h.y+spread*a.y);
            sum+=key.buf[y*key.w+x].inv>h.inv+bias*sq(h.inv);
        }
        return sum/12;
    }
    V bg(V eye,V ray)const{
        V p=eye+ray*((-.238f-eye.z)/ray.z);
        float k=shadow(p,.021f,9);
        float d=sqrtf(sq(max(0.f,fabsf(p.x)-1.346f))+sq(max(0.f,fabsf(p.y)-1.67f)));
        float light=.93f+.069f*clamp1(.47f+.18f*(p.y-p.x))-.103f*gauss(d/.19f);
        return V(.924f,.841f,.773f)*light-V(.331f,.334f,.306f)*k;
    }
    V shade(int id,V p,V n,V view,V uv)const{
        int rank=id/100;id%=100;
        float k=shadow(p,.021f,1.78f);
        float l=dot(n,unit(key.cam.eye-p));
        V r=n*(2*dot(n,view))-view;
        float card=gauss((r.x+.56f)/.238f)*gauss((r.y-.348f)/.668f)*ramp(.14f,.64f,r.z);
        float lambert=clamp1(.26f+.765f*l);
        float glint=.105f*card;
        V col=cream;
        if(id==Card){
            float x=W*(2*uv.x-1),y=H*(2*uv.y-1);
            bool art=mast(x,y)||smallPrint(x,y);
            col=art?ink:V(1,.96f,.833f);
            if(!art)col=col*(1-.17f*gauss((x+W-.052f)/.029f));
        }
        if(id==West||id==East||id==West+20||id==East+20){
            bool front=id<20;
            float y=edgeLine(uv.y);
            float side=(id%20)==West?-1.f:1.f;
            float x=(W-uv.x*edge(y))*side;
            float circle=sqrtf(sq(x)+sq(y-Y));
            if(front){
                bool type=mast(x,y)||smallPrint(x,y);
                col=type?cream:ink;
                if(fabsf(circle-R-.071f)<.015f||fabsf(circle-R-.118f)<.006f){
                    col=mix(V(.894f,.541f,.256f),V(1,.95f,.709f),clamp1(.65f+.47f*r.x));
                    glint+=card*.47f;
                }
            }else{
                
                col=V(.962f,.273f,.227f);
                float phase=(circle-R);
                int stripe=int(phase/.132f);
                float local=phase/.132f-stripe;
                if(phase>=.028f&&phase<=1.83f&&local>.24f)col=mix(V(.998f,.624f,.365f),cream,.085f+.281f*ramp(.1f,1.27f,phase));
            }
            glint+=.09f*card;
        }
        if(id==Trim)col=cream;
        if(id==Pages)col=V(.892f,.838f,.707f)*(.851f+.104f*cosf(p.z*510));
        if(id==Spine)col=ink;
        if(id==Petal){
            float rad=uv.y,j=rank/5.f;
            float tip=ramp(.382f,1,rad);
            V base=mix(V(.8f,.008f,.163f),V(1,.164f,.052f),j);
            V end=mix(V(1,.224f,.439f),V(1,.539f,.093f),j);
            col=mix(base,end,tip);
            float vein=cosf(turn*uv.x);
            col=col*(.97f+.028f*sinf(52*vein+uv.y*3))+V(.095f,.054f,.034f)*gauss(vein/.17f);
            glint+=.045f*sq(1-clamp1(dot(n,view)));
        }
        if(id==Core)col=V(.423f,.067f,.039f);
        if(id==Floret)col=V(1,.722f,.046f)+V(0,.193f,.074f)*ramp(.37f,.567f,p.z);
        float brightness=.573f+.499f*lambert;
        if(id==Petal){
            brightness=.749f+.354f*lambert;
            k*=.835f;
        }
        V rgb=col*(brightness-.218f*k)+V(glint*(1-.83f*k));
        return rgb;
    }
};
void print(int w,int h,float f){
    Scene t(f);
    float angle=-.118f+.244f*ramp(-14,157,f);
    V focus(0,.103f*t.open,.12f);
    V eye=focus+V(2.163f-4.996f*ramp(-23,157,f),-1.02f+4.287f*ramp(0,167,f),11);
    Camera camera(eye,focus,7.872f-.064f*sinf(.035f*f)+.167f*t.open);
    camera.right=unit(cross(camera.forward,V(-sinf(angle),cosf(angle))));
    camera.up=cross(camera.right,camera.forward);
    Camera source(V(-6.45f,8.413f,16),V(0,0,.2f),8.f);
    Stage key(1750,1750,source),canvas(w*3,h*3,camera);
    Paper{key,t}.build();Paper{canvas,t}.build();
    Press print{key,t};
    canvas.develop(3,[&](int m,V p,V n,V e,V uv){return print.shade(m,p,n,e,uv);},
          [&](V a,V d){return print.bg(a,d);});
}
int main(int argc,char**argv){
    if(argc!=6)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
    for(int i=0;i<count;i++)print(w,h,float(first+i));
}
