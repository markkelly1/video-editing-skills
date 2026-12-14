#include "atelier.hpp"

// The housing, grille, dial and switch share a centreline in the X/Y plane.
// The split around the casing and the grooves of the knob are modelled sections.
const Ink housing={0xdedbd2,.32f}, back={0xcccac1,.23f}, grip={0xe9e6dd,.30f},
    recess={0x303031,.09f}, rubber={0x292a2b,.08f}, printInk={0x353633,-1},
    orange={0xff540a,.30f}, rib={0xff6414,.34f}, aluminium={0xbfbeb6,.7f},
    seam={0x666660,.08f}, pilot={0xff5401,-2};
constexpr float bodyY=1.817f,top=3.527f,front=.81f,speakerX=-1.626f,controlX=1.638f;
constexpr V dial={controlX,2.147f,front};
struct Motion {
    float latch,raise,angle;
    Motion(float t){
        latch=ease(t,8,33)+.022f*ease(t,26,31)*(1-ease(t,31,37));
        float r=max(0.f,t-59);
        raise=ease(t,29,63)+.028f*expf(-r*.117f)*sinf(r*.586f);
        float station=.031f+.859f*ease(t,57,112)-.187f*ease(t,109,137);
        angle=(station-.5f)*4.28f;
    }
};

struct Radio:Model {
    void shell(){
        // Cross sections around the case use a single radius through the mould seam.
        struct Band{float z,inset,a;Ink ink;};
        vector<Band> profile;
        float radius=.156f;
        for(int i=0;i<=12;i++){
            float a=PI*.5f*(1-i/12.f);
            profile.push_back({-front+radius*(1-sinf(a)),radius*(1-cosf(a)),-a,back});
        }
        for(auto v:vector<Band>{{-.089f,0,0,back},{-.079f,.003f,-.03f,back},
            {-.069f,.024f,-1,seam},{-.059f,.029f,0,seam},{-.049f,.024f,1,seam},{-.039f,.003f,.027f,housing},
            {-.025f,0,0,housing}})profile.push_back(v);
        for(int i=0;i<=12;i++){
            float a=PI*.5f*i/12;
            profile.push_back({front-radius*(1-sinf(a)),radius*(1-cosf(a)),a,housing});
        }
        constexpr int S=24,N=4*(S+1);
        auto sample=[&](int i,Band b){
            int q=i/(S+1)%4;
            float phi=(q+(i%(S+1))/float(S))*PI*.5f;
            V d={cosf(phi),sinf(phi),0};
            V p={(q==0||q==3?1:-1)*3.212f,bodyY+(q<2?1:-1)*1.391f,b.z};
            return vertex(p+d*(.319f-b.inset),d*cosf(b.a)+Z*sinf(b.a));
        };
        for(int i=0;i<N;i++){
            for(int j=1;j<profile.size();j++){
                Band a=profile[j-1],b=profile[j];
                quad(sample(i,a),sample(i+1,a),sample(i+1,b),sample(i,b),b.ink);
            }
            for(int k:{-1,1}){
                Band b=k<0?profile.front():profile.back();
                triangles.push_back({sample(i,b),sample(i+1,b),vertex({0,bodyY,b.z},Z*float(k)),b.ink});
            }
        }
        for(int k:{-1,1})box({k*2.664f,.061f,-.021f},{.729f,.126f,1.132f},rubber,.046f,5);
    }
    void handle(float u){
        // Two telescopic rails lift together. The grip is a continuous bent strip.
        float y=top+.012f+1.074f*u;
        for(int s:{-1,1}){
            float x=2.663f*s;
            box({x,top+.003f,-.098f},{.263f,.033f,.331f},recess,.013f);
            box({x,top+.523f*u-.082f,-.098f},{.133f,1.074f*u+.051f,.192f},aluminium,.025f,4);
            box({x,y-.263f,-.098f},{.155f,.026f,.225f},seam,.009f);
        }
        constexpr int m=12,n=8;
        auto path=[&](int knot){
           int i=clamp(knot-1,0,2*m+1);
           bool left=i<=m;
           float a=(left?i:i-m-1)*PI/(2*m);
           V d=left?V{-cosf(a),sinf(a),0}:V{sinf(a),cosf(a),0};
           V p={(left?-1.f:1.f)*2.478f,y-.184f,-.098f};
           if(knot==0 || knot==2*m+3)p.y-=.083f;
           return Vertex{p+d*.185f,d};
        };
        surface(2*m+3,(n+1)*4,grip,[&](int i,int j){
            auto c=path(i);int q=j/(n+1)%4;float a=(q+(j%(n+1))/float(n))*PI*.5f;
            V d=c.n*cosf(a)+Z*sinf(a);
            return vertex(c.p+c.n*((q==0||q==3?1:-1)*.057f)+Z*((q<2?1:-1)*.096f)+d*.028f,d);
        });
    }
    // Rounded single-stroke frequency numerals are moulded into the faceplate.
    void numeral(int n,V c){
        constexpr float h=.127f;
        auto at=[&](float x,float y){return c+V{(x-.31f)*h,(y-.5f)*h,0};};
        auto line=[&](float x,float y,float a,float b){cyl(at(x,y),at(a,b),.0087f,printInk,8);};
        auto arc=[&](float x,float y,float r,float a,float b){
            for(int j=0;j<20;j++){
                float s=a+(b-a)*j/20,t=a+(b-a)*(j+1)/20;
                line(x+r*cosf(s),y+r*sinf(s),x+r*cosf(t),y+r*sinf(t));
            }
        };
        if(n==0){arc(.31f,.694f,.301f,0,PI);arc(.31f,.306f,.301f,PI,2*PI);for(float x:{.009f,.611f})line(x,.306f,x,.694f);}
        if(n==1){line(.079f,.784f,.369f,1);line(.369f,1,.369f,0);}
        if(n==2){arc(.302f,.697f,.296f,PI,-.694f);line(.527f,.505f,0,0);line(0,0,.624f,0);}
        if(n==4){line(.453f,1,0,.307f);line(0,.307f,.653f,.307f);line(.453f,1,.453f,0);}
        if(n==6||n==9){
           Frame old=f;if(n==9)f=roll(c,PI),f.p=f.p-f.v(c);
           arc(.309f,.303f,.305f,0,2*PI);
           line(.004f,.303f,.027f,.7f);arc(.31f,.718f,.283f,PI,.438f);
           f=old;
        }
        if(n==8){arc(.301f,.764f,.23f,0,2*PI);arc(.301f,.269f,.275f,0,2*PI);}
    }
    void tuning(float angle){
        V base=dial;
        turn(base,Z,recess,{{-.006f,0},{-.006f,.808f},{.008f,.81f},{.022f,.794f},{.022f,0}},144);
        turn(base,Z,seam,{{.022f,0},{.022f,.754f},{.067f,.754f},{.067f,0}},144);
        Frame old=f;f=roll(base,-angle);
        // Rolled edge and fluted gripping surface.
        turn({},Z,grip,{{.054f,0},{.054f,.717f},{.071f,.74f},{.266f,.74f},{.285f,.733f},{.299f,.719f},{.305f,.698f},{.305f,0}},174);
        for(int i=0;i<116;i++){
            float a=2*PI*i/116.f;V q={.739f*cosf(a),.739f*sinf(a),0};
            cyl(q+Z*.083f,q+Z*.245f,.0085f,grip,8);
        }
        box({0,.537f,.305f},{.047f,.312f,.009f},printInk,.004f);
        f=old;
        for(int i=0;i<=40;i++){
            float a=(i/40.f-.5f)*4.28f;
            V u={sinf(a),cosf(a),0};bool major=!(i%8);
            float h=major?.132f:i%4==0?.09f:.054f;
            cyl(base+u*.864f,base+u*(.864f+h),major?.012f:.008f,printInk,8);
            if(major){
                int k=88+i/2,count=k>99?3:2;
                for(int j=0;j<count;j++){
                    numeral(k%10,base+u*(count==3?1.184f:1.16f)+X*((count*.5f-.5f-j)*.114f));k/=10;
                }
            }
        }
    }
    void switchgear(float u){
        V p={controlX,.688f,front};
        box(p-Z*.007f,{1.565f,.334f,.049f},seam,.024f,4);
        box(p+Z*.009f,{1.516f,.285f,.026f},recess,.011f);
        V q=p+X*((u-.5f)*.94f);
        box(q+Z*.039f,{.602f,.291f,.071f},rubber,.021f);
        box(q+Z*.114f,{.555f,.316f,.19f},orange,.035f,5);
        for(int k=-3;k<=3;k++)box(q+V{.055f*k,0,.21f},{.019f,.194f,.015f},rib,.0074f,3);
        V pin=p+X*.967f;
        cyl(pin,pin+Z*.008f,.051f,seam,36);
        orb(pin+Z*.008f,{.038f,.038f,.012f},pilot,22);
        V hollow=p-X*.979f;
        torus(hollow,Z,.051f,.009f,printInk,32,8);
    }
    void build(const Motion&m){
        shell();handle(m.raise);tuning(m.angle);switchgear(m.latch);
    }
};

// Follow the orthographic ray through the chamfer, bore and shadowed felt.
// The hole is a short cylinder with a rounded lip, not a painted polka dot.
V grille(V p,V ray,V face){
    float x=p.x-speakerX,y=p.y-bodyY;
    if(x*x+y*y>2.268f)return face;
    constexpr float pitch=.1172f,spacing=.101498f;
    int j=roundf(y/spacing);float cy=j*spacing,cx=(roundf(x/pitch-.5f*(j&1))+.5f*(j&1))*pitch;
    if(cx*cx+cy*cy>1.841f)return face;
    x-=cx;y-=cy;
    float d2=x*x+y*y;
    constexpr float R=.0349f;
    if(d2>sq(R+.0075f))return face;
    if(d2>sq(R)){
        float d=sqrtf(d2);V n=V{-x/d,-y/d,0};
        float light=-.59f*n.x+.807f*n.y;
        return face*(1+(.242f*light-.12f)*(1-(d-R)/.0075f));
    }
    float a=(x*ray.x+y*ray.y),ab=sq(ray.x)+sq(ray.y);
    float t=(a+sqrtf(max(.0f,a*a+ab*(R*R-d2))))/max(ab,1.e-6f);
    V dark={26.f,27.f,27.f};
    if(t*ray.z>.072f)return dark+ONE*(12.f*sat(1.f-d2/(R*R)));
    V n={(ray.x*t-x)/R,(ray.y*t-y)/R,0};
    return mix(dark,face,(.34f+.26f*(n.y*.811f-n.x*.585f))*sq(1-t*ray.z/.081f)+.08f);
}
float sdRect(float x,float y,float w,float h){
    x=fabsf(x)-w;y=fabsf(y)-h;
    return min(0.f,max(x,y))+sqrtf(sq(max(x,0.f))+sq(max(y,0.f)));
}
V table(V p){
    // Successively wider projected footprints approximate a large diffusing panel.
    float a=0;
    for(float s:{-1.f,1.f}){
        float d=sdRect(p.x-2.664f*s,p.z+.021f,.35f,.542f);
        a+=.342f*expf(-max(d,0.f)*11);
    }
    float d=sdRect(p.x-.048f,p.z+.011f,3.272f,.631f);
    float d2=sdRect(p.x-.66f,p.z+.41f,3.213f,.596f);
    float d3=sdRect(p.x-1.07f,p.z+1.123f,2.697f,.388f);
    a+=.479f*(1-smooth(d,-.42f,.496f))+.179f*(1-smooth(d2,-.796f,1.292f))+.084f*(1-smooth(d3,-1.218f,2.621f));
    V base=V{236,237,236}+ONE*(clamp(p.z*.86f,-16.f,7.f)-.392f*p.x);
    return mix(base,V{55,50,45},a);
}
void photograph(int w,int h,float t,unsigned char* dst){
    Motion m(t);Radio radio;radio.build(m);
    int aa=w<800?4:3,sw=w*aa,sh=h*aa;
    float u=t/143;
    float azimuth=.362f-.294f*smooth(t,-13,158),el=.205f-.078f*u;
    V view={sinf(azimuth)*cosf(el),sinf(el),cosf(azimuth)*cosf(el)};
    Lens eye({.005f,1.824f+.452f*ease(t,22,73),0},view,sw,sh,10.217f+.565f*ease(t,15,70));
    Target img(eye);img.draw(radio);
    V lightDir=unit({-.755f,1.178f,1.232f});
    int res=w>800?2160:1536;
    Target sun(Lens({0,2,0},lightDir,res,res,10.f),true);sun.draw<true>(radio);Bank diffuse(sun);
    V spec=unit(lightDir+view);
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        V total={};
        for(int sy=y*aa;sy<(y+1)*aa;sy++)for(int sx=x*aa;sx<(x+1)*aa;sx++){
            int k=sy*sw+sx;float z=img.d[k];
            if(z==emptyZ){
                V p=eye.at(sx+.5f,sy+.5f,0);
                total=total+table(p-view*(p.y/view.y));continue;
            }
            V p=eye.at(sx+.5f,sy+.5f,z),n=img.norm[k];Ink ink=img.col[k];
            if(dot(n,view)<0)n=-n;
            V color=rgb(ink.c);
            if(ink.gloss==-2){total=total+mix(V{93,65,38},V{255,116,21},ease(t,24,34));continue;}
            if(ink.gloss<0){total=total+color;continue;}
            float incidence=max(0.f,dot(n,lightDir));
            bool field=ink.c==housing.c&&n.z>.9999f;
            float shadow=0;
            if(field){
                if(p.x>.51f&&p.x<3.028f)shadow=diffuse.occluded(p,n,p.y>1.08f?.141f:.092f,0);
            }else if(incidence>.025f)shadow=diffuse.occluded(p,n,.061f,0);
            float warm=max(0.f,dot(n,spec));
            float refl=powf(warm,29)*.37f+powf(warm,91)*.38f;
            float rim=powf(1-sat(dot(view,n)),3.f);
            float key=incidence*(1-.707f*shadow);
            float level=.658f+.074f*n.y-.035f*n.x+.475f*key;
            // Broadbox falloff and the edge of its white bounce card.
            level+=.011f*(p.y-bodyY)-.0092f*p.x+.009f*expf(-sq((p.x+1.84f)*.71f));
            if(ink.c==aluminium.c)level+=.169f*cosf(p.x*28.f);
            float sheen=(.17f+.83f*(1-shadow))*(refl+rim*.45f);
            float ao=1;
            if(ink.c==housing.c){
                float r=len(p-dial);
                ao*=1-.296f*expf(-max(0.f,r-.795f)*12);
                ao*=1-.25f*expf(-max(0.f,sdRect(p.x-controlX,p.y-.688f,.75f,.155f))*26)*sat(p.z*2);
                ao*=1-.183f*expf(-max(0.f,p.y-.121f)*7);
                if(p.y>top-.05f)ao*=1-.228f*expf(-sq((p.z+.096f)*3)-m.raise*3);
            }
            color=(color*level+V{207,202,198}*(ink.gloss*sheen))*ao;
            if(ink.c==housing.c&&n.z>.999f&&p.x<0)color=grille(p,view,color);
            total=total+color;
        }
        writePixel(dst+3*(y*w+x),total/float(aa*aa));
    }
}
int main(int argc,char**argv){return movie(argc,argv,photograph);}
