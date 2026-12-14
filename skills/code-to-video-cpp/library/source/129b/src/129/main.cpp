// The last two apertures. One orbit of a sculptural group at the sea edge.
#include "stage.hpp"
using namespace art;
constexpr int ivory=1,verdigris=2,base=3;
template<int N> V loop(const V (&k)[N],float u){
    float f=frac(u)*N;
    int i=(int)f;return spline(k[(i+N-1)%N],k[i%N],k[(i+1)%N],k[(i+2)%N],frac(f));
}
// Each pair describes the lip of a bore and the corresponding outer contour.
// A rounded cross section connects them, with different cambers on each face.
void carve(Stage&s,int mat){
    constexpr V outside[]={{1.29,1.20},{1.22,1.91},{.78,2.45},{.05,2.70},
        {-.76,2.61},{-1.32,2.18},{-1.66,1.51},{-1.78,.78},
        {-1.65,.30},{-1.10,-.01},{-.38,-.015},{.18,.09},{.81,.37},{1.17,.73}};
    constexpr V inside[]={{1.02,1.33},{.91,1.68},{.56,1.92},{.12,2.03},
        {-.30,1.98},{-.55,1.81},{-.78,1.51},{-.82,1.20},
        {-.72,.91},{-.38,.70},{-.04,.66},{.30,.73},{.63,.90},{.90,1.12}};
    constexpr V outer2[]={{1.96,.90},{1.75,1.55},{1.13,1.95},{.47,2.05},
        {-.11,1.97},{-.46,1.77},{-.65,1.49},{-.68,1.22},
        {-.53,.84},{-.20,.49},{.37,.11},{1.05,-.01},{1.54,.07},{1.85,.44}};
    constexpr V inner2[]={{.68,1.36},{.61,1.54},{.48,1.68},{.24,1.75},
        {-.02,1.73},{-.19,1.64},{-.30,1.49},{-.34,1.34},
        {-.30,1.19},{-.16,1.06},{.04,1.00},{.31,1.03},{.53,1.14},{.64,1.25}};
    bool pale=mat==ivory;
    s.grid(280,96,mat,[&](float u,float v){
        V a=pale?loop(outside,u):loop(outer2,u),b=pale?loop(inside,u):loop(inner2,u);
        float e=cs(v*tau),h=sn(v*tau);
        V p=mix(b,a,.5f+.5f*e);
        float d=.11f+len(a-b)*.30f;
        p.z=(pale?.71f:-.64f)+h*d*(1+.13f*h)+(.082f*sn(tau*u-.8f)+.075f*cs(tau*u*2+.6f))*(pale?1:-1);
        p.z+=.085f*e*sn(3*u*tau);
        return Point(p,p,e,h);
    },true,true);
}
struct Coast {
    Stage&s;
    float t,turn,sw,sh,sy,sx,horizon;
    V centre,eye;
    Coast(Stage&s):s(s),t(s.t){
        turn=-.98f+1.06f*S(-.15f,1.01f,t)+.033f*sn(t*2*pi-.3f);
        centre={0,1.229f,0};eye={0,1.12f,10.74f};
        sw=6.85f-.30f*t;sh=sw*s.h/s.w;
        s.cam=View(s.W,s.H,eye,centre,len(centre-eye)/sw);
        horizon=1.12f;
        sy=1.535f-.18f*t;
        sx=.07f+.048f*t;
    }
    void sculpture(){
        s.F=pose({},turn);
        carve(s,ivory);carve(s,verdigris);
        constexpr V edge[]={{.01f,0},{2.12f,0},{2.17f,-.006f},{2.19f,-.025f},{2.19f,-.125f},{2.17f,-.147f},{2.115f,-.15f},{2.115f,-.20f},{2.10f,-.22f},{.01f,-.22f}};
        s.grid(240,9,base,[&](float u,float v){
            V pr=edge[int(v*9+.5f)];
            V p=orient(tau*u,pr.y,pr.x);return Point(p,p,pr.x,pr.y);
        },true);
        s.shadows(1408,{7.7f,4.8f,-3.8f},{0,1,0},1.85f);
    }
    V coast(float x,float y){
        float z=y-horizon,dy=y-sy,dx=x-sx,r=sqrt(dx*dx+dy*dy);
        float soft=bell(r*1.15f);
        V col=mix(rgb(0xff9156),rgb(0xe0a185),S(-.06f,.6f,z));
        col=mix(col,rgb(0x255d78),S(.16f,2.27f,z+.03f*x));
        col+=V(23,23,6)*soft+V(9,5,4)*bell(z*7);
        float edge=.05f+.24f*S(.64f,2.8f,abs(x));
        float k0=(.55f+.22f*fb(x*2.0f,3.2f)+.09f*fb(x*7,3.2f))*edge;
        float k1=(.41f+.22f*fb(x*1.75f,8)+.078f*fb(x*12,1.6f))*edge;
        col=mix(col,rgb(0xb58281),.70f*S(k0+.009f,k0-.01f,z));
        col=mix(col,rgb(0x765f71),.72f*S(k1-.01f,k1-.031f,z));
        if(z<.01f){
            float v=-z,coarse=n2(x*3.4f+2*t,v*37-t*1.8f),wave=.63f*n2(x*9+t*1.2f,v*101+coarse*.60f+t*3.4f)+.42f*n2(x*17-t*1.5f,v*216+t*6.5f)+.23f*coarse;
            V sea=mix(rgb(0xdd8868),rgb(0x304b61),S(-.25f,1.25f,v));
            sea+=V(27,23,22)*wave;
            float path=bell((dx+wave*.16f)/(.12f+.33f*v));
            sea+=V(245,150,69)*path*(.32f+.68f*S(-.09f,.28f,wave));
            float shadow=S(1.07f,1.32f,v+wave*.055f)*S(2.43f,1.96f,abs(x+wave*.16f));
            sea=mix(sea,V(26,35,45)+V(20,17,19)*wave,shadow*.7f);
            col=mix(col,sea,S(.006f,-.006f,z));
        }
        col+=V(28,29,12)*bell(r*3.3f);
        col=mix(col,V(295,257,200),S(.216f,.208f,r));
        return col;
    }
    V shade(Surface h,float x,float y){
        V p=h.c,n=h.n;
        float axial=p.x*.74f-p.z*.40f;
        float m=.44f*fb(axial*3,p.y*3+.32f*p.x)+.33f*fb(p.z*5,p.y*5)+.34f*fb(p.x*4,p.z*4);
        float grain=n2((p.x+p.z*.79f)*174,(p.y+.31f*p.z)*169);
        float pores=n2((p.x+p.z*.35f)*59,(p.y+.59f*p.z)*93);
        V key=unit(s.light.f.p-h.p);
        float sun=pos(dot(n,key));
        if(sun>.001f){
            // The sunset bounce is a broad source. Filter the blocker on the tangent plane.
            V a=unit(cross(n,abs(n.y)<.8f?Y:X))*.037f,b=cross(n,a);
            float visible=0;
            for(int i=-2;i<=2;i++)for(int j=-2;j<=2;j++)visible+=s.visibility(h.p+a*i+b*j,.012f);
            sun*=.13f+.87f*visible*.04f;
        }
        float sky=.5f+.5f*n.y;
        float f=1-sat(dot(n,h.view)),edge=f*f;
        float tunnel=S(.6f,-.92f,h.u);
        float light=S(.03f,.46f,h.p.y);
        float direct=bell((x-sx)*1.8f)*bell((y-sy)*1.8f);
        V c;
        if(h.mat==base){
            float d1=sqrt(sq((p.x+.64f)/1.2f)+sq((p.z-.71f)/.52f));
            float d2=sqrt(sq((p.x-.94f)/.95f)+sq((p.z+.64f)/.37f));
            float ao=S(.29f,1.3f,min(d1,d2));
            if(h.v>-.121f&&h.v<-.110f)return V(152,105,63)*(1+.21f*n.x);
            return (rgb(0x0b1520)+V(50,48,49)*sky+V(70,37,12)*sun+V(11,8,7)*(m+grain*.56f))*(.37f+.63f*ao)+V(13,12,11)*edge;
        }
        if(h.mat==ivory){
            float vein=fb(p.x*1.25f+p.z*2,p.y*16+p.x*4+m*.32f);
            float bands=n2(p.x*7-p.z*3,p.y*110+p.x*27+1.65f*vein);
            float rough=m*15+vein*11+bands*6+grain*10+pores*5-48*S(.68f,.96f,pores)*S(.18f,.68f,grain);
            c=mix(rgb(0x6c4a43),rgb(0xe7d4b4),sat(.14f+.68f*sky+.2f*dot(n,unit({-.76f,.67f,.2f}))));
            c+=V(142,87,35)*sun+V(15,11,10)*edge+V(1,.94f,.8f)*rough;
            c=mix(c,rgb(0x643823),tunnel*.24f);
            c+=V(55,17,4)*tunnel*(.3f+sun);
        }else{
            float patina=S(-.46f,.45f,m+.10f*pores+.065f*grain+.12f*n2(p.x*28,p.z*27));
            V refl=n*(2*dot(n,h.view))-h.view;
            float wide=bell((refl.y-.35f)*3.6f)*S(-.3f,.9f,refl.x);
            float streak=bell((refl.y-.07f+grain*.018f)*12)*S(.12f,1.f,refl.x);
            c=mix(rgb(0x13272b),rgb(0x458580),patina)*(.51f+.63f*sky);
            c+=V(50,65,60)*wide+V(115,75,32)*streak+V(135,82,29)*sun;
            c+=V(62,44,23)*edge+V(1,1,1)*(grain*7+pores*7);
            c+=V(50,17,5)*tunnel;
        }
        c*=.52f+.48f*light;
        c+=V(79,31,6)*direct*(.42f+edge);
        return c;
    }
    void paint(){
        sculpture();
        s.raster<true>();s.raster<false>();
        s.color.resize(s.w*s.h);
        for(int j=0;j<s.h;j++)for(int i=0;i<s.w;i++){
            float x=sw*((i+.5f)/s.w-.5f),y=centre.y+sh*(.5f-(j+.5f)/s.h);
            V sum;int count=0;
            for(int b=0;b<s.ss;b++)for(int a=0;a<s.ss;a++){
                Hit hit=s.hits[(j*s.ss+b)*s.W+i*s.ss+a];
                if(hit.t==-1)continue;
                sum+=shade(s.surface(hit),x,y);count++;
            }
            if(count<s.ss*s.ss)sum+=coast(x,y)*float(s.ss*s.ss-count);
            V c=sum*(1.f/(s.ss*s.ss));
            c*=1-.076f*sq(x/3)-.035f*sq((y-1.1f)/1.8f);
            c+=white*(randpm(i,j)*1.9f);
            s.color[j*s.w+i]=c;
        }
        bloom(s,.093f,226,14);
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 64;
    int w=atoi(argv[2]),h=atoi(argv[3]),a=atoi(argv[4]),k=atoi(argv[5]);
    for(int f=a;f<a+k;f++){Stage s(w,h,2,f/143.f,'a');Coast(s).paint();s.emit();}
}
