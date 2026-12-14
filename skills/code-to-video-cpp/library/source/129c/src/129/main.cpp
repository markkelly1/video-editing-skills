// Two washes. Gravity-driven flow over the changing support, with retained pigment in the cloth.
#include "stage.hpp"
using namespace art;
struct Stain{
    static constexpr int nx=352,ny=220,N=nx*ny;
    static constexpr float dx=1.f/44;
    vector<V> wet,dry,next,bed;
    vector<float> head,fibre;
    int frame=0;
    V tension(float t)const{
        float tilt=S(-.16f,.30f,t)-1.48f*S(.40f,.84f,t);
        return {1,tilt,S(.23f,.69f,t)-.26f*S(.74f,1.04f,t)};
    }
    V support(float x,float y){
        float fold=bell((y-.48f*sn(2.07f*x+.36f)+.21f*x)*1.42f);
        float sag=.017f*sq(x)+.025f*sq(y)-.047f*fold+.024f*sn(x*2.5f+y*1.2f);
        float lift=-.211f*x-.029f*y+.050f*sn(1.4f*x-.4f*y)*cs(1.86f*y);
        float settle=.21f*x+.091f*y+.029f*sn(1.2f*x-2.1f*y);
        return {sag,lift,settle};
    }
    V reservoirs(float x,float y){
        float z=fb(1.5f*x,1.65f*y),r=fb(x*3.4f+4,y*3.3f);
        float a=x+.19f*sn(3.1f*y)+.16f*z+.060f*r;
        float b=y+.28f*sn(1.6f*x-.25f)+.13f*z;
        float left=sq((a+2.65f)/1.60f)+sq((b+.16f-.43f*sn(a*.9f))/1.32f);
        float lobe=sq((a+1.0f)/1.99f)+sq((b+.99f-.30f*sn(a*2.1f))/.49f);
        float right=sq((a-1.61f)/2.39f)+sq((b-.76f+.28f*sn(a*2.17f))/.93f);
        float col=sq((a-2.67f)/.92f)+sq((b-.84f+.41f*sn(a*2.4f))/1.65f);
        float blue=max(S(1.08f,.94f,left),S(1.06f,.92f,lobe));
        float yellow=S(1.06f,.93f,right);
        float vermilion=S(1.09f,.91f,col);
        return V(blue*(.70f+.46f*S(.1f,-1.2f,b)+.35f*z),
                 yellow*(.91f+.33f*r),vermilion*(.94f+.40f*z));
    }
    Stain():wet(N),dry(N),next(N),bed(N),head(N),fibre(N){
        for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
            int k=i+j*nx;
            float x=(i-nx*.5f)*dx,y=(j-ny*.5f)*dx;
            bed[k]=support(x,y);
            fibre[k]=.68f+.25f*noise(i,j)+.13f*n2(x*7,y*9);
            wet[k]=reservoirs(x,y);dry[k]=wet[k]*.26f;
        }
    }
    void advance(float t){
        V h=tension(t);
        for(int k=0;k<N;k++){
            V q=wet[k];
            head[k]=dot(h,bed[k])+.0026f*min(q.x+q.y+q.z,1.0f);
        }
        // Conservative finite-volume transfer limited to four adjacent thread cells.
        auto flux=[&](int a,int b){
            float v=clamp((head[a]-head[b])*(1.02f/dx),-.23f,.23f);
            V q=(wet[a]*(pos(v)+.006f)-wet[b]*(pos(-v)+.006f))*(.5f*(fibre[a]+fibre[b]));
            // Viscous yellow and mobile blue cross over deposits left by the other.
            q.x*=.95f-.88f*S(.44f,.60f,t);
            q.y*=.06f+.94f*S(.30f,.48f,t);
            q.z*=.56f;
            next[a]-=q;next[b]+=q;
        };
        next=wet;
        for(int j=0;j<ny-1;j++)for(int i=0;i<nx-1;i++){
            int a=i+j*nx;flux(a,a+1);flux(a,a+nx);
        }
        for(int a=0;a<N;a++){
            float rate=(.0013f+.0025f*S(.64f,.98f,t))*(1.7f-fibre[a]);
            V q=next[a]*rate;
            dry[a]+=q;wet[a]=next[a]-q;
        }
    }
    void seek(int f){
        while(frame<f){
            for(int pass=0;pass<7;pass++)advance((frame+pass/7.f)/143.f);
            frame++;
        }
    }
    V tint(V q,float fibre,float edge){
        q*=.9f+.19f*fibre;
        float a=q.x,b=q.y,r=q.z;
        // Transparent pigments. The blue wash changes hue at depth. Its overlap with yellow reads green.
        V raw=rgb(0xf5e7ce),blue=mix(rgb(0x247bb2),rgb(0x191c5c),S(.18f,1.20f,a));
        V yellow=mix(rgb(0xffce57),rgb(0xef9d16),S(.26f,1.37f,b));
        V scarlet=mix(rgb(0xf45739),rgb(0xcd2620),S(.13f,1.35f,r));
        V c=mix(raw,yellow,1-expf(-5.7f*b));
        c=mix(c,scarlet,1-expf(-5.1f*r));
        float green=1-expf(-6.0f*b);
        V mixed=mix(blue,mix(rgb(0x099e7b),rgb(0x005b65),S(.52f,9.4f,a+b)),green);
        c=mix(c,mixed,1-expf(-5.5f*a));
        return c*(1-.15f*edge);
    }
    void shoot(Stage&s){
        V h=tension(s.t);
        s.cam=View(s.W,s.H,{.32f,-2.9f,8.91f},{0,0,0},1.48f+.07f*s.t);
        s.grid(nx-1,ny-1,1,[&](float u,float v){
            int i=roundf(u*(nx-1)),j=roundf(v*(ny-1)),k=i+j*nx;
            float x=(i-nx*.5f)*dx,y=(j-ny*.5f)*dx,z=dot(bed[k],h);
            return Point({x+.12f*sn(1.5f*y+4*s.t),y+.20f*sn(.94f*x+5*s.t),z*1.49f},dry[k]+wet[k],float(i),float(j));
        });
        s.raster<false>();
        s.color.resize(s.w*s.h);
        V light=unit({-.84f,.53f,.75f});
        for(int j=0;j<s.h;j++)for(int i=0;i<s.w;i++){
            auto d=s.hits[j*s.w+i];
            if(d.t<0){s.color[j*s.w+i]=rgb(0x2c2637);continue;}
            Surface a=s.surface(d);
            float x=a.u*dx,y=a.v*dx;
            float f=n2(x*39,y*38),p=n2(x*21+5,y*18),l=n2(x*78,y*79);
            float u=a.u+.71f*f+1.1f*p+.36f*l,v=a.v+.62f*p+.38f*l;
            V wash=sample(wet,nx,ny,u,v),q=sample(dry,nx,ny,u,v)+wash;
            float fullness=q.x+q.y+q.z;
            float rim=bell((fullness-.09f)*18.f);
            float tx=x*60+.12f*f,ty=y*59+.1f*p;
            float thread=.54f*sn(tau*tx)+.42f*sn(tau*ty)+.24f*cs(pi*ty)*cs(pi*tx);
            float tooth=.33f*f+.23f*l+.20f*thread+.47f*p;
            V c=tint(q,tooth,rim);
            float lightness=.78f+.32f*dot(a.n,light);
            c*=lightness*(1+.031f*thread+.017f*l+.02f*f);
            float shimmer=bell((dot(a.n,unit(light+a.view))-.90f)*18);
            c+=V(14,14,12)*(shimmer*S(.3f,1.4f,wash.x+wash.y+wash.z));
            c+=white*(randpm(i,j)*1.55f);
            s.color[j*s.w+i]=c;
        }
        s.emit();
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 64;
    int w=atoi(argv[2]),h=atoi(argv[3]),a=atoi(argv[4]),k=atoi(argv[5]);
    Stain cloth;
    for(int f=a;f<a+k;f++){cloth.seek(f);Stage s(w,h,1,f/143.f,'a');cloth.shoot(s);}
}
