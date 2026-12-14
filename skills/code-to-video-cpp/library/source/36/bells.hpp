#pragma once
namespace bells {
constexpr V gold=rgb(0xdd9844),ivory=rgb(0xffdfb2),wood=rgb(0x741c27),leaf=rgb(0x31bba1),black=rgb(0x201834);
const V along=unit(V(.78f,0,-.619f)),across=unit(cross(along,Y));
constexpr int FW=1104,FH=612;
struct Organ {
    Stage& s;
    float t,pan;
    vector<V> print;
    struct Slice{V p;float width,thickness,angle;};
    Organ(Stage& s):s(s),t(s.t),pan(t/143),print(FW*FH){}
    float strike(int j,float phase)const{
        float a=pos(t-25-j*4.6f),b=pos(t-89-j*3.3f);
        float w=.226f+.029f*j;
        return (sin(w*a+phase)*expf(-a*.027f)*S(0,2,a)+.81f*sin(w*b+phase)*expf(-b*.034f)*S(0,1.8f,b))*(1-.063f*j);
    }
    Slice section(int j,float v)const{
        float wave=strike(j,0),counter=strike(j,-1.24f),p=j/6.f;
        float h=341-24.4f*j,w=26-1.19f*j;
        V base(-262+36.5f*j,-160,125-8*j);
        float flex=v*v*(1.52f-.52f*v);
        float width=w*(.39f+.63f*sn(pi*powf(v,1.62f))+.28f*sq(v))*(.16f+.84f*sqrtf(pos(1-sq(pos((v-.934f)/.066f)))));
        float rise=p*21*v,curve=(.78f+.22f*wave)*sn(tau*(.92f*v-.31f*p))*27*v;
        V delta=V(-29.f+82*p,0,-16+27*p)*flex+
          V((j?18:33)*wave*flex,h*v-wave*wave*4.8f*flex+rise,41*counter*flex);
        V c=base+delta+across*curve;
        float phi=.08f*cs(v*8+p)-.33f*sn(v*5.8f+p)+.53f*counter*flex;
        float thick=width*width/(448.f-35*p)*(1+.3f*sn(8*v+2*p)+wave*.27f*flex);
        return {c,width,max(.2f,thick),phi};
    }
    V glassPoint(const Slice& e,float a)const{
        return e.p+yaw(across*(e.width*cs(a))+along*(e.thickness*sn(a)),e.angle);
    }
    float pleat(float x)const{
        return -216+11.4f*cs(.052f*x)+2.63f*sn(.104f*x+.14f);
    }
    void splat(float x,float y,V c){
        float u=x+FW*.5f,v=FH*.5f-y;
        if(u<0||v<0||u>=FW-1||v>=FH-1)return;
        int i=int(u)+int(v)*FW;float a=frac(u),b=frac(v);
        print[i]+=c*((1-a)*(1-b));print[i+1]+=c*(a*(1-b));
        print[i+FW]+=c*((1-a)*b);print[i+FW+1]+=c*(a*b);
    }
    // Exact refraction through two faces of an elliptic section. The second hit
    // is the nonzero root of the quadratic in the first transmitted direction.
    static V bend(V I,V n,float eta){
        float c=-dot(n,I),k=1-eta*eta*(1-c*c);
        if(k<0)return {};
        return I*eta+n*(eta*c-sqrtf(k));
    }
    void caustic(int j){
        constexpr int rows=400,cols=78;
        float energy=.62f+2.10f*abs(strike(j,0))+1.21f*abs(strike(j,-1.24f));
        V tint=mix(V(.32f,1.27f,.85f),V(.38f,.72f,1.47f),j/6.f);
        if(j==0)tint=V(2.14f,1.41f,.53f);
        else if(j%2==1)tint=V(.18f,1.64f,.94f);
        for(int row=0;row<rows;row++){
            float v=(row+.5f)/rows;
            Slice q=section(j,v);
            V u=yaw(across,q.angle),z=yaw(along,q.angle);
            float iw=1/q.width,ih=1/q.thickness;
            float power=energy*q.width*.33f*S(.017f,.18f,v);
            for(int col=0;col<cols;col++){
                float x=((col+.5f)/cols*2-1)*.944f;
                float h=-sqrtf(1-x*x);
                V entry=q.p+u*(q.width*x)+z*(q.thickness*h);
                V n=unit(u*(x*iw)+z*(h*ih));
                if(dot(n,along)>0)continue;
                V T=bend(along,n,1/1.492f);
                float a=dot(T,u)*iw,b=dot(T,z)*ih;
                float step=-2*(a*x+b*h)/(a*a+b*b);
                V exit=entry+T*step;
                V normal=unit(u*((x+a*step)*iw)+z*((h+b*step)*ih));
                V R=bend(T,-normal,1.492f);
                if(R.z>-.13f)continue;
                float dx=R.x/R.z,xx=exit.x+dx*(-216-exit.z);
                for(int k=0;k<3;k++)xx=exit.x+dx*(pleat(xx)-exit.z);
                float yy=exit.y-6+4.5f*sn(7*v+j*.35f);
                V dose=tint*(power*(1-x*x*.49f));
                // Divergence near the edges, with a faint coloured fringe.
                splat(xx,yy,dose);
                splat(xx-1.8f*x,yy-.7f,dose*V(.69f,.02f,.0f));
                splat(xx+2.3f*x,yy+.85f,dose*V(.0f,.21f,.7f));
            }
        }
    }
    void inscribe(){
        for(int j=0;j<7;j++)caustic(j);
        Stage plate(FW,FH,1,0,'-');
        if(s.control)print=plate.blur(print,58,3);
        else{
            auto fine=plate.blur(print,1,1),broad=plate.blur(print,6,2);
            for(int i=0;i<FW*FH;i++)print[i]=fine[i]*.76f+broad[i]*.24f;
        }
    }
    V stroke(float x,float y)const{
        return sampleAt(print,FW,FH,x+FW*.5f,FH*.5f-y);
    }
    void tine(int j){
        V tint=mix(rgb(0x51ddbe),rgb(0x4db5cc),j/6.f);
        s.grid(46,144,GLASS,[&](float u,float v){
            Slice q=section(j,v);float a=tau*u;
            return Point(glassPoint(q,a),tint,cs(a),v);
        },true);
        for(int k=0;k<2;k++){
            float a=k*pi;
            s.tube(116,8,GEM,leaf,[&](float u){
                return glassPoint(section(j,u),a);
            },[](float v){return .66f+.77f*sn(v*pi);});
        }
        // Fine internal air threads travel around and over the fan.
        for(int i=0;i<3;i++){
            s.tube(112,5,i==1?GOLD:GEM,i==1?gold:leaf,[&](float u){
                float v=.12f+.852f*u;
                return glassPoint(section(j,v),-pi*.5f+(.58f+.13f*i)*sn(v*8.3f+j*.15f+i*.52f))-.91f*along;
            },[&](float u){return (i==1?.79f:.44f)*sn(u*pi)+.13f;});
        }
        for(int i=0;i<5;i++){
            float v=.071f+i*.024f;
            s.tube(30,7,BRASS,gold,[&](float u){return glassPoint(section(j,v),tau*u);},.86f);
        }
        for(float side:{-1.f,1.f}){
            s.tube(54,6,GOLD,ivory,[&](float u){
                float v=.82f+.137f*u;
                return glassPoint(section(j,v),-pi*.5f+side*.84f*sn(pi*u))-along*.52f;
            },[](float u){return .4f+.62f*sn(pi*u);});
        }
        V p=section(j,.0f).p;
        s.egg(p,{17,8,16},gold,BRASS,24,13);
        s.stick(p-Y*15,p,15,wood,WOOD,19);
        s.egg(p-Y*11,{17,5,17},gold,BRASS,22,11);
    }
    void soundingBox(){
        Local loc(s,pose({-168,-186,101},.22f));
        s.box({},{161,17,58},wood,WOOD);
        for(int j=0;j<3;j++){
            float y=j*13-12;
            s.box({0,y,0},{166.f+j,1.8f,60},gold,BRASS);
        }
        for(int i=0;i<15;i++){
            V p(-151+i*21,0,61);
            s.egg(p,{6,6,2.8f},gold,BRASS,14,8);
            s.egg(p+Z*2,{4,4,2},leaf,GEM,9,7);
        }
        for(int j:{-1,1}){
            V p(j*156,15,0);
            s.egg(p,{13,17,60},wood,WOOD,23,11);
            s.tube(61,12,GOLD,gold,[&](float u){
                float a=u*1.13f*tau,r=39-33*u;
                return p+V(j*(19-r*cs(a)),r*sn(a),51);
            },3.4f);
            s.egg(p+V(0,-44,38),{17,20,17},gold,BRASS,18,10);
        }
    }
    void mallet(){
        float r1=window(4,25,25,46,t),r2=window(67,89,89,116,t),swing=std::max(r1,r2);
        float d=min(abs(t-25),abs(t-89));
        float gap=(1-swing)*(73-43*cs(.11f*t))+min(27.f,d*(t<25||t>55&&t<89?4.5f:7.8f))*swing;
        Slice a=section(0,.828f);
        V p=a.p+V(-a.width*.73f-24.5f-gap,7*sn(t*.076f)+17*(1-swing),-a.width*.65f);
        V dir=unit(V(-.79f,.62f-.93f*swing,.17f));
        V u=unit(cross(dir,Z)),v=unit(cross(dir,u));
        s.tube(38,18,WOOD,wood,[&](float t){return p+dir*t*257;},[](float u){return 5.5f+8*sq(sn(3*pi*u))+6.1f*u;});
        for(int i=0;i<7;i++){
            s.tube(20,8,BRASS,gold,[&](float a){return p+dir*(34+4*i)+(u*sn(a*tau)+v*cs(a*tau))*(8+i);},1.8f);
        }
        s.grid(64,42,CLOTH,[&](float a,float b){
            float l=(b-.5f)*3.14158f,r=25+.58f*cs(b*tau*18+.68f*sn(4*tau*a));
            return Point(p+dir*(30*sn(l))+(u*sn(a*tau)+v*cs(a*tau))*(r*cs(l)),ivory,a*154,b*94);
        },true);
    }
    V studio(V n,V eye,V p,V c,float u,float v){
        V R=refl(n,eye);float r=1-dot(n,eye);
        float hot=p8(pos(dot(R,unit(V(-.43f,.68f,-.45f)))))+.89f*p16(pos(R.y));
        float strips=bell((R.x+.62f)*8)+.78f*bell((R.x-.089f)*12)+.51f*bell((R.x-.58f)*23);
        float heat=bell((R.y-.38f)*11);
        float edge=S(.72f,1,abs(u));
        V returnLight=V(125,255,228)*(.29f+strips*.72f+hot*1.51f)+V(240,93,43)*(heat*.43f+edge*.21f);
        V thickness=V(.16f,.41f,.38f)*(.4f+.58f*sn(9*u+v*4));
        float screenX=p.x+154*u+39*sn(13*v);
        V behind=mix(V(9,18,49),V(64,134,167),.49f+.46f*sn(.017f*screenX));
        behind+=stroke(screenX,p.y-16)*.32f;
        behind+=V(9,98,97)*sq(sn(53*u+5*v))*.37f;
        V base=c*(white*.104f+thickness+white*(.09f*sn(18*u+4*v)))+behind*.53f;
        float glint=p16(sat(abs(u)))*.72f+.21f*sq(r)+hot*.17f;
        return base+returnLight*(glint+.11f+.59f*strips)+V(187,236,213)*bell((abs(u)-.82f)*32)*.82f;
    }
    void take(){
        s.cam=View(s.W,s.H,{-137+46*pan,88-45*pan,1116-35*pan},{-19+25*pan,-28,26},1.145f);
        inscribe();
        for(int j=0;j<7;j++)tine(j);
        soundingBox();mallet();
        s.grid(611,13,WALL,black,1240,760,[&](float a,float b){float x=1240*a-620;return V(x,760*b-330,pleat(x));});
        s.grid(6,6,STONE,black,1300,720,[](float a,float b){return V(1300*a-650,-229,720*b-260);});
        for(int i=-6;i<=6;i++){
            float x=121*i;
            s.tube(48,6,GOLD,gold*.72f,[&](float t){return V(x+121*t,-220+9*cs(t*tau),pleat(x+t*121)+10);},1.36f);
            for(int j=1;j<10;j++){
                float xx=x+j*12;
                s.egg({xx,-222,pleat(xx)+7},{2.4f,2.4f,2.4f},gold,GOLD,7,4);
            }
            s.stick({x,-228,pleat(x)+4},{x,-195,pleat(x)+4},1.55f,brass(),GOLD,6);
            for(int j:{-1,1})s.egg({x+7.f*j,-206,pleat(x)+9},{7,13,6},gold*.69f,GOLD,11,8,pose({},0,0,-j*.53f));
        }
        s.develop([&](Surface d,int x,int y)->V{
            V p=d.p,n=d.n,r=refl(n,d.view),c=d.c;
            float rim=1-dot(n,d.view);
            if(d.mat==WALL){
                float texture=.96f+.087f*tex(p.x*.36f,p.y*.3f)+.108f*grit(.039f*p.x,.043f*p.y);
                float key=pos(dot(n,-along));
                V shade=mix(V(16,17,39),V(123,34,67),g(p.y,32,216)*(.30f+.48f*key));
                V curl=stroke(p.x,p.y);
                return (shade+curl*(2.1f+.6f*key)+V(11,36,42)*key)*texture;
            }
            if(d.mat==STONE){
                float oc=S(203,12,abs(p.x+162))*S(230,65,abs(p.z-94));
                float band=tex(.026f*p.x,.064f*p.z);
                V at=pose({-168,-186,101},.22f).inverse(p);
                float foot=g(abs(at.x),156,22)*g(at.z,38,20);
                
                float gloss=(.43f+.26f*band);
                return (V(62,32,51)+stroke(p.x,-124+(.08f*p.z))*(.26f*gloss)+V(87,46,43)*(1+band*.66f)*sq(rim))*(1-.84f*oc)*(1-.93f*foot);
                
                
            }
            if(d.mat==GEM)return V(86,177,166)+V(148,183,142)*p8(abs(r.y));
            if(d.mat==GLASS)return studio(n,d.view,p,c,d.u,d.v);
            float direct=pos(dot(n,unit(V(-.78f,.66f,.27f))));
            float oc=1-contact(s,x,y,19)*.6f;
            float shine=p32(pos(dot(r,unit(V(.43f,.64f,.83f)))))+.59f*p4(pos(r.y));
            if(d.mat==CLOTH)return (c*(.61f+.45f*direct+.12f*tex(1.27f*d.u,1.34f*d.v))+V(255,149,58)*rim*.53f)*oc;
            if(d.mat==WOOD)c*=.89f+.21f*grit(.074f*d.u,.82f*d.v);
            return (c*(.46f+.52f*direct)+V(255,181,109)*(shine+.34f*rim)+V(48,166,146)*pos(-n.x)*.44f)*oc;
        });
        finish(s,.45f,146,.46f,1.4f);
    }
    V brass(){return gold*.58f;}
};
void take(Stage& s){Organ(s).take();}
}
