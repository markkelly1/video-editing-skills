// A contact impression. The same relief supplies the fish, the drape and the wet trace.
#include "stage.hpp"
using namespace art;
enum {FLANK=1, RAY, CORNEA, RIM, PAPER, DESK, BAMBOO, LACQUER, HAIR};
float widthAt(float x){
    constexpr V rings[]={{-2.145f,.013f,.065f},{-2.04f,.15f,.047f},{-1.77f,.43f,.033f},
        {-1.49f,.618f,.06f},{-1.05f,.753f,.087f},{-.57f,.81f,.096f},
        {-.16f,.772f,.081f},{.27f,.645f,.058f},{.71f,.461f,.048f},{1.1f,.218f,.074f},{1.36f,.17f,.101f},{1.51f,.025f,.104f}};
    int n=std::size(rings),i=0;
    while(i<n-2 && x>rings[i+1].x)++i;
    return spline(rings[max(i-1,0)],rings[i],rings[i+1],rings[min(i+2,n-1)],lin(rings[i].x,rings[i+1].x,x)).y;
}
float mid(float x){return .047f+.056f*cs(1.72f*x+1.02f)+.112f*S(.7f,1.55f,x);}
float cheek(float x,float y){
    float r=widthAt(x);
    return .321f+.426f*sqrt(pos(r*r-sq(y-mid(x))));
}
constexpr V orbit={-1.60f,.271f,.0f};
float gill(float y){return -.999f-.67f*sq(y+.018f)+.08f*y;}
float mouth(float x){return .024f-.13f*S(-2.11f,-1.68f,x)+.021f*sn((x+2)*13);}
void model(Stage&s){
    // Curved transverse sections with an overhanging gill cover.
    s.grid(212,104,FLANK,[&](float u,float v){
        float x=mix(-2.145f,1.51f,u),r=widthAt(x),y=mid(x)+r*cs(v*tau);
        float d=x-gill(y),plate=.026f*bell((d+.046f)*18)-.020f*bell(d*47);
        float lip=bell((y-mouth(x))*60)*S(-1.65f,-1.85f,x);
        float z=.321f+sn(v*tau)*(.426f*r+plate-.022f*lip);
        return Point({x,y,z},{},x,(y-mid(x))/r);
    },false,true);
    float eyeZ=cheek(orbit.x,orbit.y);
    s.egg(orbit+Z*(eyeZ+.012f),{.150f,.139f,.069f},{},CORNEA,56,28);
    s.tube(74,12,RIM,{},[&](float u){float x=orbit.x+.16f*cs(u*tau),y=orbit.y+.146f*sn(u*tau);return V(x,y,cheek(x,y)+0.017f);},0.017f);
    // Fan webs are corrugated along spreading rays. Each spine has its own raised section.
    auto fin=[&](int count,auto root,auto end,int kind){
        s.grid(count*12,26,RAY,[&](float u,float v){
            V a=root(u),b=end(u);
            float f=u*count,corr=cs(tau*f);
            float r=v*(1-.065f*(1-corr)*v*.50f);
            V p=mix(a,b,r);
            p.z+=.019f*corr*(.34f+.66f*v);
            p.x+=.13f*sn(v*pi)*(kind==1?-.57f:1.f);
            p.y+=.047f*sn(v*pi)*(kind==3?1.f:-1.f);
            if(kind==4)p.z=cheek(p.x,p.y)+.028f+.035f*v+.012f*corr;
            return Point(p,{float(kind),0,0},f,v);
        });
    };
    auto back=[](float u){float x=mix(-1.32f,1.04f,u);return V(x,mid(x)+widthAt(x)*.88f,.289f);};
    fin(19,back,[&](float u){
        V a=back(u);return V(a.x+.055f+.30f*u,a.y+.293f+.20f*bell((u-.22f)/.21f)-.08f*cs(u*4*pi)-.18f*S(.76f,1.f,u),.057f+.037f*sn(u*pi));
    },1);
    fin(17,[](float u){return V(1.214f,.066f+.32f*(u-.5f),.347f);},
        [](float u){float e=u*2-1;return V(1.85f+.39f*powf(abs(e),1.41f),.10f+.614f*e,.059f+.024f*cs(u*pi));},2);
    fin(10,[](float u){float x=mix(.05f,1.05f,u);return V(x,mid(x)-.90f*widthAt(x),.27f);},
        [](float u){float x=mix(.05f,1.05f,u);return V(x+.30f,mid(x)-widthAt(x)-.31f*(1-.76f*u),.042f);},3);
    fin(6,[](float u){return V(-.92f+.41f*u,-.57f,.32f);},
        [](float u){return V(-.47f+.49f*u,-1.045f+.16f*u,.044f);},3);
    fin(12,[](float u){return V(-.952f-.074f*u,-.054f-.23f*u,.64f);},
        [](float u){return V(.165f-.59f*sq(u),-.122f-.56f*u,.53f);},4);
}
// Ink lives on the raised edges of the scales, the cheek and the fluted fins.
float deposit(Surface h){
    float x=h.p.x,y=h.p.y;
    if(h.mat==CORNEA||h.mat==RIM)return 0;
    if(h.mat==RAY){
        float spine=bell((frac(h.u+.5f)-.50f)*7.6f);
        float web=.08f+.30f*S(.98f,.08f,h.v)+.12f*sn(h.u*31.4f);
        if(h.c.x>3.5f)web*=.39f;
        return sat(web+.91f*spine+.10f*bell((h.v-.93f)*34));
    }
    float lift=h.v,r=widthAt(x),d=x-gill(y);
    float shadow=S(-.91f,.62f,lift);
    float transfer=.28f+.53f*shadow+.17f*bell((lift-.73f)*5);
    // Stagger crescents along the bent lateral line, thinning towards the tail.
    float lateral=mid(x)+.35f*r-.12f*sq(x+.52f);
    float b=(y-lateral+.006f*n2(x*5,y*7))/(.055f+.018f*r);
    float blemish=fb(x*5.5f,y*4.7f);
    float a=frac((x+.29f*sq(y-mid(x)))/.092f-.39f*sq(x)+.068f*blemish+.5f*floorf(b+.5f));
    float v=frac(b+.5f)-.5f;
    float q=frac(a+.31f+1.17f*v*v);
    float gap=bell((q-.78f)*(8+3*blemish));
    float ridge=bell((q-.56f)*9);
    float belly=.76f*S(-.80f,.14f,lift)+.24f;
    float sc=transfer*(.78f+.21f*ridge)-gap*.55f*belly+.13f*ridge+.25f*blemish;
    sc-=.34f*bell((y-lateral)*94)*S(.79f,.37f,x);
    float band=.1f*(.5f+.5f*sn(x*13+.7f*sn(y*8)))*S(-.12f,.59f,lift);
    sc+=band;
    if(d<.05f){
        float cheek=.51f+.29f*shadow+.13f*sn(4*x+4*y)+.17f*blemish;
        cheek-=.85f*bell((x-gill(y))*49)+.67f*bell((x-gill(y)+.092f)*62);
        cheek-=.82f*bell((y-mouth(x))*77)*S(-1.60f,-1.78f,x);
        float e=len(V(x,y)-orbit);
        cheek-=.65f*bell((e-.159f)*112);
        cheek+=.31f*bell((e-.191f)*96);
        cheek-=.67f*bell((y+.265f+.30f*sn((x+1.78f)*4.5f))*83)*S(-1.08f,-1.33f,x);
        cheek+=.39f*bell((x+1.888f)*77)*bell((y-.14f)*59);
        sc=mix(cheek,sc,S(.009f,.04f,d));
    }
    return sat(sc+.22f*S(.7f,.23f,h.n.z));
}
struct Plate{
    static constexpr int w=1552,h=908;
    static constexpr float span=5.05f;
    Stage fish;
    vector<V> imprint;
    vector<V> padded;
    Plate():fish(w,h,1,0,'a'),imprint(w*h){
        model(fish);
        fish.cam=View(w,h,{0,0,5000},{0,0,0},5000/span);
        fish.raster<false>();
        for(int i=0;i<w*h;i++)if(fish.hits[i].t>=0){
            auto u=fish.surface(fish.hits[i]);float ink=deposit(u);
            imprint[i]={u.p.z,ink,sat(u.n.z)};
        }
        // The damp paper bridges the finest crevices. Only high points mark the underside.
        for(int j=3;j<h-3;j++)for(int i=3;i<w-3;i++){
            int k=j*w+i;if(imprint[k].x<=0)continue;
            float sum=0;
            for(int v=-1;v<=1;v++)for(int u=-1;u<=1;u++)sum+=imprint[k+v*3*w+u*3].x;
            float contact=sat(.80f+(imprint[k].x-sum/9)*45);
            imprint[k].y*=contact;
        }
        padded=fish.blur(imprint,18,2);
        for(int i=0;i<w*h;i++)padded[i].x=max(padded[i].x,imprint[i].x);
        padded=fish.blur(padded,22,2);
        fish.hits.clear();fish.hits.shrink_to_fit();
    }
    V lookup(const vector<V>&image,float x,float y)const{
        return sample(image,w,h,w*(x/span+.5f)-.5f,.5f*h-w*y/span-.5f);
    }
    V stamped(float x,float y)const{return lookup(imprint,x,y);}
    float cover(float x,float y)const{
        float high=lookup(padded,x,y).x;
        return .030f+max(stamped(x,y).x,high*1.72f-high*high*.95f);
    }
};
struct Proof{
    Stage&s;Plate&p;
    static constexpr float radius=.137f,arc=pi*radius;
    float t,fold,centre,land,mark;
    V eye;
    Proof(Stage&st,Plate&pt):s(st),p(pt),t(s.t){
        fold=mix(-1.98f,2.997f,S(-.093f,.762f,t));
        float bend=fold-arc*.5f;
        centre=bend+sqrt(bend*bend+.128f);
        land=S(.63f,.813f,t);
        mark=S(.853f,.890f,t);
        eye={2*fold-arc-orbit.x,orbit.y,.031f};
        V aim={centre,.159f+.092f*S(.02f,.16f,t)-.092f*S(.58f,.87f,t),0};
        s.cam=View(s.W,s.H,aim+V(-.18f,-2.43f,12.85f),aim,2.115f-.078f*S(.02f,.16f,t)+.192f*S(.62f,1.035f,t));
        s.shadows(1300,aim+V(-8.2f,10.6f,20.f),aim,3.26f);
    }
    V drape(float x,float y){
        float q=fold-x;
        float deck=p.cover(x,y);
        V a={x,y,deck};
        if(q>0){
            float theta=min(pi,q/radius);
            float X=fold-radius*sn(theta)+pos(q-arc);
            float yz=p.cover(X,y);
            float base=p.cover(fold,y);
            float standing=.64f+.055f*sn(3*y+7*t);
            float bed=mix(base,standing,S(.02f,1.6f,q));
            float z=max(yz,bed)+radius*(1-cs(theta));
            a={X,y,z+.053f*sn(4*y+3*x+12*t)*S(.05f,1.2f,q)};
            a.z=mix(a.z,.029f+.003f*sn(y*4+x*8),land);
        }
        return a;
    }
    void objects(){
        s.verts=p.fish.verts;s.tri=p.fish.tri;
        s.grid(15,9,DESK,[&](float x,float y){return Point({x*13-4,y*7-3.5f,-.01f},{});});
        s.grid(332,174,PAPER,[&](float a,float b){
            float x=mix(-2.54f,2.54f,a),y=mix(-1.355f,1.608f,b);
            float fx=x+.008f*n2(y*78,x*4)*S(2.40f,2.54f,abs(x));
            float fy=y+.007f*n2(x*64,y*5)*S(1.41f,1.475f,abs(y-.126f));
            V pt=drape(fx,fy);
            return Point(pt,{},fx,fy);
        });
        if(t>.72f&&t<.993f){
            float off=1-S(.723f,.852f,t)+S(.884f,.980f,t);
            float press=S(.844f,.859f,t)*S(.899f,.880f,t);
            V tip=eye+V(.028f-.051f*mark,0,0)+V(1.88f,1.92f,1.44f)*off;
            V direction=unit({.43f,.70f,.66f});
            auto route=[&](float u){return tip+direction*u+V(.035f*press*sn(pi*u/.58f),-.035f*press*sn(pi*u/.58f),0.f);};
            s.tube(23,24,HAIR,{},[&](float u){return route(.598f*u);},
                [&](float u){return (.111f+.018f*sn(2*pi*u))*(.035f+.965f*S(-press*.84f,.60f,u));});
            V base=route(.569f);
            s.stick(base,base+.31f*direction,.113f,{},LACQUER,30);
            s.stick(base+.30f*direction,base+4.5f*direction,.107f,{},BAMBOO,32);
            for(float k:{.055f,.073f,.24f,.261f})s.stick(base+direction*k,base+direction*(k+.012f),.115f,{1,0,0},LACQUER,32);
        }
    }
    V shade(Surface a){
        V n=a.n,x=a.p;
        float light=.50f+.50f*pos(dot(n,unit(s.light.f.p-x)));
        float vis=s.visibility(x,0.017f);
        if(a.mat==DESK||a.mat==PAPER){
            // A broad light warms the rolled edge and softens the lifting shadow.
            V r=unit(cross(n,abs(n.y)<.75f?Y:X))*.018f,b=cross(n,r);
            for(int i=0;i<8;i++){
                float a=i*pi*.25f;vis+=s.visibility(x+2.f*(r*sn(a)+b*cs(a)),.018f);
            }
            vis/=9;
        }
        V out;
        if(a.mat==DESK){
            float v=x.y+.023f*sn(x.x*2+x.y*3);
            float streak=.32f*fb(x.x*.84f,v*42)+.36f*fb(x.x*1.67f,v*145)+.47f*fb(x.x*.71f,v*4);
            out=rgb(0x4a291b)+V(41,24,17)*streak;
        }else if(a.mat==PAPER){
            float u=a.u,v=a.v;
            float f=fb(u*15,v*14),g=n2(211*u,95*v),r=n2(u*142,v*200),tooth=.53f*g+.43f*r;
            float delta=fold-u;
            float raised=S(.42f*arc,.55f*arc,delta);
            float ox=.0039f*tooth+.0019f*f,oy=.0022f*g+.0025f*r;
            V info=p.stamped(u+ox,v+oy);
            float d=info.y;
            float ink=sat(d*1.43f+.37f*tooth+.16f*f);
            ink*=S(0,.065f,d);
            float e=len(V(u,v)-orbit);
            if(e<.154f){
                float brush=.017f+.080f*sqrt(mark)+.0032f*tooth;
                float pupil=S(brush,brush-.006f,e)*S(.0f,.18f,mark);
                float detail=S(.147f,.136f,e)*S(.105f,.124f,e)*(.93f+.09f*r);
                float glint=S(.025f,.018f,len(V(u,v)-orbit-V(.029f,.036f)));
                ink=max(detail*.81f,pupil*(1-.98f*glint));
            }
            V paper=rgb(0xf3e8d1)+white*(f*6.9f+tooth*12+g*3);
            V soot=rgb(0x171b21)+V(14,12,9)*(tooth+.25f*f);
            out=mix(paper,soot,ink*mix(.10f,1.f,raised));
            out*=mix(.90f+.10f*S(0,.22f,info.x),1.f,raised);
            out*=1+.047f*bell((x.z-.98f)*6);
        }else if(a.mat==BAMBOO||a.mat==LACQUER||a.mat==HAIR){
            if(a.mat==HAIR)out=mix(rgb(0x10151c),rgb(0x827366),S(.08f,.48f,a.u));
            else if(a.mat==LACQUER)out=a.c.x>.5f?rgb(0xf4aa44):rgb(0x941e13);
            else out=rgb(0xd39b4e)+V(29,27,22)*n2(3*a.u,a.v*170);
            out+=V(84,69,50)*powf(pos(dot(n,unit({-.50f,.39f,.83f}))),21);
        }else{
            float d=deposit(a);
            V refl=unit(V(-.45f,.61f,.78f)+a.view);
            float spec=powf(pos(dot(n,refl)),47);
            float soft=powf(pos(dot(n,refl)),8);
            float shine=.43f+.57f*n2(87*x.x,91*x.y);
            V ink=rgb(0x11212b),silver=rgb(0xb8b4a6);
            out=mix(silver,ink,sat(.38f+.8f*d));
            out+=V(55,69,73)*soft+V(200,185,146)*spec*shine;
            if(a.mat==CORNEA){
                float r=len(V(x.x,x.y)-orbit);
                out=mix(rgb(0x070d11),rgb(0xd29743),S(.078f,.081f,r));
                out=mix(out,rgb(0x2d231b),S(.116f,.141f,r));
                out+=V(210,220,220)*spec;
            }
            if(a.mat==RIM)out=rgb(0x253640)+V(50,50,48)*spec;
        }
        return out*(.66f+.34f*vis)*(.23f+.86f*light);
    }
    void print(){
        objects();
        s.develop([&](Surface h,int x,int y){return shade(h);});
        for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
            s.color[x+s.w*y]*=1-.05f*sq(2.f*x/s.w-1)-.034f*sq(2.f*y/s.h-1);
            s.color[x+s.w*y]+=white*randpm(x,y)*2;
        }
        s.emit();
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 64;
    int w=atoi(argv[2]),h=atoi(argv[3]),a=atoi(argv[4]),k=atoi(argv[5]);
    Plate original;
    for(int f=a;f<a+k;f++){Stage s(w,h,2,f/143.f,'a');Proof(s,original).print();}
}
