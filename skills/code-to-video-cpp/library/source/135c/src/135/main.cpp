// An endless graded surface. One lap reverses the cross section, two restore it.
#include "studio.hpp"
struct Ribbon: Studio {
    float phase,angle;
    M view;V shift;float shadowX=0,shadowY=0;
    Ribbon(int w,int h,float f): Studio(w,h){
        phase=TAU*f/144;
        angle=phase-.31f*sinf(phase+.12f);
        view=rz(.08f+.14f*cosf(angle))*ry(.34f*sinf(angle))*rx(.53f+.37f*sinf(angle-.92f));
        // Counterbalance the passing fold without snapping to the exact extremum.
        float l=0,r=0,b=0,t=0;
        for(int a=0;a<144;a++)for(int k=0;k<12;k++){
            V p=point(TAU*a/144,TAU*k/12);
            l+=expf(-p.x*.043f);r+=expf(p.x*.043f);
            b+=expf(-p.y*.043f);t+=expf(p.y*.043f);
            shadowX+=p.x*expf(-p.y*.043f);shadowY+=p.y*expf(-p.y*.043f);
        }
        shift=V(8.7f*logf(l/r),8.4f*logf(b/t)+5);
        shadowX=.4f*(shadowX/b+shift.x);
        shadowY=-226+.24f*(shadowY/b+169+shift.y);
    }
    struct Section{V p,u,v;float W,arch;};
    Section section(float a)const{
        float q=a-angle;float theta=.5f*q+.41f+.32f*sinf(q-1)+.16f*cosf(2*q+.7f);
        float w=135+11*sinf(2*q+.48f);
        V p(250*cosf(a),137*sinf(a),67*sinf(2*a-angle+.4f));
        V x(cosf(a),.548f*sinf(a),0),y=Z;
        V U=x*cosf(theta)+y*sinf(theta),W=y*cosf(theta)-x*sinf(theta);
        return {p,U,W,w,33*sinf(theta+.65f)};
    }
    V point(float a,float b)const{
        auto s=section(a);
        float u=cosf(b),v=sinf(b);
        return shift+view*(s.p+s.u*(s.W*u)+s.v*(13*v+s.arch*(u*u-.42f)));
    }
    // Periodic gradient mesh. Both transverse coordinates change sign after one
    // lap, leaving each colour field continuous across the half twist.
    V tint(float a,float b)const{
        float t=a-angle,k=cosf(b);
        float u=k*cosf(t*.5f),v=k*sinf(t*.5f);
        float g=.5f+.46f*sinf(t-1.03f+u*.92f)+.19f*v;
        V lavender=rgb(0x9eabff),iris=rgb(0x4620ef),fuchsia=rgb(0xe42bbd);
        V peach=rgb(0xff8945),rose=rgb(0xff3964),butter=rgb(0xffd79b);
        V c=mix(lavender,iris,ease(-.1f,.27f,g));
        c=mix(c,fuchsia,ease(.16f,.52f,g));
        c=mix(c,rose,ease(.43f,.73f,g));
        c=mix(c,peach,ease(.64f,1.f,g));
        c=mix(c,butter,ease(.89f,1.19f,g));
        float mint=bell((u+.72f)/.58f)*bell((v-.14f)/.71f);
        return mix(c,rgb(0x90e0ff),mint*.83f);
    }
    void fold(){
        // Integrate light exchange between broad patches. This keeps the colour inside
        // the loop soft, even when the hidden face passes directly over the near one.
        struct Patch{V p,n;float area;};
        vector<Patch> patches;
        for(int j=0;j<48;j++){
            float a=TAU*j/48;
            for(int k=0;k<3;k++){
                float u=(k-1.f)*.66f,b=acosf(u);
                V p=mix(point(a,b),point(a,-b),.5f);
                V du=point(a+.001f,b)-point(a-.001f,b),dv=point(a,b+.001f)-point(a,b-.001f);
                V n=cross(du,dv);
                patches.push_back({p,norm(n),len(n)*(.667f*TAU/(48*PI*4.e-6f*sqrtf(1-u*u)))});
            }
        }
        grid(480,104,1,[&](float u,float v){
            float a=u*TAU,b=v*TAU;
            V p=point(a,b);
            V du=point(a+.001f,b)-point(a-.001f,b),dv=point(a,b+.001f)-point(a,b-.001f);
            V N=norm(cross(du,dv)),base=tint(a,b);
            float occupation=0;
            for(const auto& f:patches){
                V d=f.p-p;
                float c=max(0.f,dot(d,N))*fabsf(dot(d,f.n));
                occupation+=c*f.area/sq(dot(d,d)+1400.f);
            }
            base=base*(V(1)-V(.34f,.57f,.29f)*(1-expf(-occupation*1.30f)));
            return Vertex{p,N,base};
        });
    }
    void expose(){
        fold();
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            int i=y*w+x;Hit s=hit[i];V p=pixel(x,y,s.z);
            if(s.id==0){
                float sh=bell((p.y-shadowY)/16)*bell((p.x-shadowX)/159);
                img[i]=V(254,254,255)-V(16,17,6)*sh;continue;
            }
            V n=norm(s.n);if(n.z<0)n=-n;
            float k=dot(n,norm({-.47f,.78f,.60f})),f=dot(n,norm({-.59f,.67f,.96f}));
            float s1=dot(n,norm({.31f,.72f,.58f})),s2=dot(n,norm({.58f,-.72f,.48f}));
            V c=s.c*(.957f+.137f*k+.034f*n.z)-V(3,23,6)*max(0.f,-k);
            float bloom=powf(sat(f),6)*.22f+powf(sat(s1),16)*.25f+powf(sat(s2),15)*.17f;
            float rim=powf(1-n.z,3);
            c=mix(c,V(255,249,252),bloom+.31f*rim);
            c+=V(22,14,25)*sq(1-n.z);
            img[i]=c;
        }
    }
};
int main(int argc,char** argv){
    if(argc!=6)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),n=atoi(argv[5]);
    for(int i=f;i<f+n;i++){
        int aa=2;
        Ribbon r(w*aa,h*aa,i-.105f);
        r.expose();
        Ribbon last(w*aa,h*aa,i+.105f);
        last.expose();
        for(size_t j=0;j<r.img.size();j++)r.img[j]=mix(r.img[j],last.img[j],.5f);
        r.write(aa,2.1f);
    }
}
