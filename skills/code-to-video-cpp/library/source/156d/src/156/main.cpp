#include "atelier.hpp"
#include "diffusion.hpp"

constexpr float pitch=1.256f,upper=.639f,lower=-1.749f;
const Ink body(0xf35127,.098f),wing(0xc62c15,.083f),tail(0xb72c1b,.093f),bill(0x292824,.143f),
    ink(0x161d1b,.153f),rail(0x234847,.104f),pin(0xe9c680,.262f),socket(0x143737,.076f);
struct Event {
    float t,u,hop,flight,phase,squash,tailTurn,blink,lean;
    Event(float frame,int which){
        t=which?frame-(which<0?0.f:63.f):-45.f;
        u=rise(t,11,60);
        flight=smooth(t,9,22)*(1-smooth(t,49,65));
        phase=.442f*(t-10);
        hop=.536f*sinf(PI*sat(u*1.71f))+.061f*sinf(phase-.28f)*flight;
        float load=smooth(t,-3,10)-smooth(t,10,15);
        float land=smooth(t,55,62)-smooth(t,62,68);
        squash=.109f*load+.091f*land-.034f*expf(-sq((t-69)/3.65f));
        lean=-.118f*load-.32f*flight+.343f*smooth(t,31,47)*(1-smooth(t,48,61))-.144f*land;
        tailTurn=-.184f*load-.278f*flight+.166f*land+.159f*sinf((t-62)*.451f)*smooth(t,59,65)*expf(-sq((t-64)/12.81f));
        blink=1-.957f*expf(-sq((t-61)/1.36f));
    }
};
struct Picture:Model {
    void perch(float y){
        box({0,y-.089f,.434f},{8.981f,.171f,.294f},rail,.047f,6);
        for(int j=-3;j<=3;j++){
            V p={j*pitch,y-.09f,.583f};
            cyl(p-Z*.011f,p+Z*.003f,.048f,socket,24);
            cyl(p+Z*.002f,p+Z*.007f,.031f,pin,20);
        }
    }
    void plumage(){
        // A continuous turned breast and crown. Each section gives the
        // centre and two radii at the next height above the perch.
        const V rings[]={{-.052f,.003f,.003f},{-.047f,.233f,.162f},{-.035f,.333f,.245f},
                 {-.012f,.37f,.281f},{.031f,.33f,.272f},{.087f,.271f,.245f},
                 {.124f,.241f,.227f},{.145f,.185f,.172f},{.161f,.121f,.111f},{.164f,.002f,.002f}};
        auto point=[&](float q,float h){
            int i=min(8,int(q));float u=q-i;
            V a=rings[max(0,i-1)],b=rings[i],c=rings[i+1],d=rings[min(9,i+2)];
            V r=b+((c-a)+((a*2-b*5+c*4-d)+((b-c)*3+d-a)*u)*u)*(.5f*u);
            float y=.149f+.914f*(.5f-.5f*cosf(q*PI/9));
            return V{r.x+r.y*cosf(h),y,r.z*sinf(h)};
        };
        surface(44,45,body,[&](int i,int j){
            float q=j/5.f,h=i*2*PI/44;
            V t=point(min(q+.01f,9.f),h)-point(max(q-.01f,0.f),h);
            V b=point(q,h+.012f)-point(q,h-.012f);
            return vertex(point(q,h),unit(cross(t,b)));
        });
    }
    void feather(V root,V end,V width,float w,float depth,Ink colour){
        V axis=unit(end-root),side=unit(cross(axis,width)),up=cross(side,axis);
        surface(20,24,colour,[&](int i,int j){
            float a=i*PI/10,u=j/24.f;
            float z=cosf(a),y=sinf(a);
            float r=sqrtf(max(.0001f,4*u*(1-u)))*(1.357f-1.029f*u);
            V p=mix(root,end,u)+(up*(y*w)+side*(z*depth))*r;
            float dr=(1.357f-1.029f*u)*(2-4*u)/sqrtf(max(.0001f,4*u*(1-u)))-1.029f*sqrtf(4*u*(1-u));
            V n=unit(up*(y/w)+side*(z/depth)-axis*(dr/len(end-root)));
            return vertex(p,n);
        });
    }
    void bird(int slot,float level,float t,bool moving){
        int side=slot>0?1:-1;
        Event e(t,moving?side:0);
        float y=level+(lower-level)*smooth(e.u,.124f,.943f)+e.hop;
        float x=slot*pitch-side*pitch*(smooth(e.u,.405f,.955f)-.145f*sinf(PI*e.u));
        float z=.431f+.688f*smooth(e.u,0,.23f)*(1-smooth(e.u,.688f,1));
        float turn=(side>0?PI:0)+side*(.35f*sinf(PI*e.u)+.087f*e.flight*sinf(e.phase));
        f=yaw({x,y,z},turn);
        float tuck=.196f*e.flight;
        for(float s:{-1.f,1.f}){
            V ankle={s*.067f-.036f-.087f*e.flight,.043f+tuck,s*.085f};
            V hip={s*.042f-.066f,.245f-e.squash,s*.084f};
            cyl(hip,ankle,.022f,ink,12);
            cyl(ankle-X*.041f-Y*.012f,ankle+X*.082f-Y*.02f,.021f,ink,12);
            orb(ankle+X*.075f-Y*.022f,{.026f,.019f,.017f},ink,12);
        }
        f=f*roll({0,.463f-e.squash,0},e.lean)*Frame{{0,-.463f,0}};
        for(float s:{-1.f,1.f}){
           Frame old=f;
           f=f*roll({-.154f,.421f,s*.07f},-.436f+e.tailTurn)*yaw({},s*.073f);
           box({-.197f,0,0},{.401f,.102f,.132f},tail,.035f,5);
           f=old;
        }
        plumage();
        cyl({.297f,.741f,0},{.545f,.737f,0},.102f,bill,22,.006f);
        for(float s:{-1.f,1.f}){
            orb({.211f,.828f,s*.203f},{.052f,.055f*e.blink,.037f},ink,24);
            V joint={.127f,.545f,s*.237f};
            V rest={-.383f,.368f,s*.185f};
            float cycle=sinf(e.phase+s*.217f);
            V sweep=joint+unit({-.49f,.928f*cycle,s*(.285f+.58f*sq(cosf(e.phase)))})*.729f;
            V tip=mix(rest,sweep,e.flight);
            feather(joint,tip,{-.067f,1,.033f*s},.173f,.071f,wing);
        }
    }
    Picture(float t){
        perch(upper);perch(lower);
        for(int i=-3;i<=3;i++)bird(i,upper,t,abs(i)==3);
        for(int i=-1;i<=1;i++)bird(i,lower,t,false);
    }
};
void isotype(int w,int h,float t,unsigned char* dst){
    Picture scene(t);
    int aa=w>800?3:4,W=w*aa,H=h*aa;
    Lens eye({0,0,0},Z,W,H,10.43f);
    Target film(eye);film.draw(scene);
    V light=unit({-.569f,.821f,1.566f});
    int r=w>800?1120:896;
    Target sun(Lens({0,0,.46f},light,r,r,11.12f),true);sun.draw<true>(scene);
    Bank local(sun);BedShadow backdrop(sun,true);
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        V total={};
        for(int sy=y*aa;sy<(y+1)*aa;sy++)for(int sx=x*aa;sx<(x+1)*aa;sx++){
            int i=sy*W+sx;float z=film.d[i];
            V p=eye.at(sx+.5f,sy+.5f,z==emptyZ?0:z);
            V c;
            if(z==emptyZ){
                float occlusion=backdrop.at(p);
                c=V{253,246,225}*(1-.156f*occlusion-.002f*p.x+.003f*p.y);
            }else{
                V n=film.norm[i];if(n.z<0)n=-n;
                Ink material=film.col[i];
                float incidence=sat(dot(n,light)),a=incidence>.05f?local.occluded(p,n,.042f,0):0;
                float lightness=.686f+.364f*incidence*(1-.743f*a)+.047f*n.y;
                c=rgb(material.c)*lightness;
                c=c+V{255,244,226}*(material.gloss*powf(sat(dot(n,unit(light+Z))),16.f)*(1-a));
                c=c+V{33,9,0}*(sat(-n.y)*.327f);
            }
            total=total+c;
        }
        writePixel(dst+3*(y*w+x),total/float(aa*aa));
    }
}
int main(int argc,char**argv){return movie(argc,argv,isotype);}
