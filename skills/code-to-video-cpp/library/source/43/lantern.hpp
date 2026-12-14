#pragma once
#include "loom.hpp"
namespace lantern {
constexpr V night=rgb(0x09142a),pool=rgb(0x104055),black=rgb(0x301623),vermilion=rgb(0xe32323),brass=rgb(0xf89f32),ivory=rgb(0xffefb5),rose=rgb(0xf86238),cane=rgb(0x722e17);
int count(int id){return id==1?15:id==2?12:id==3?13:id==4?6:9;}
struct Fan{
    Stage&s;float t,body,head,ears,hit,bow,lit,snap;
    V home,chin,clock;
    float x,y,tip,spin;
    Fan(Stage&s):s(s){
        t=s.t;
        body=S(54,79,t)+.144f*g(t,78,5)-.052f*g(t,88,5);
        head=S(61,86,t)+.094f*g(t,87,4.7f);
        ears=S(70,103,t);
        hit=g(t,91,3.7f);bow=S(88,102,t)-.68f*S(111,137,t);
        lit=.21f+.82f*S(44,67,t)+.17f*g(t,61,5);
        snap=S(52,61,t);
        x=-5.13f+.105f*min(39.f,t)+1.304f*S(34,56,t);
        spin=-x/1.048f*1.179f*(1-S(42,54,t));
        tip=pi*.5f*(1-S(41,56,t))+.12f*g(t,58,3.1f);
        float a=(x+5.13f)/.954f;
        float level=0;
        float radius=sqrt(sq(.816f*sn(tip))+sq((.19f+.848f*body)*cs(tip)));
        for(int j=0;j<7;j++){
            float d=pos(x+.831f+.954f*j);
            if(d<.941f){
                float height=.356f*(j+1);
                level=max(level,height+radius*(sqrt(pos(1-sq(d/.941f)))-1));
            }
        }
        y=level+radius+.035f*sq(sn((a-.22f)*pi))*S(46,37,t)+.063f*g(t,58,4);
        home={x,y,0};
        float wave=pos(t-91);
        clock={.919f+.231f*sn(.31f*wave)*expf(-wave*.053f),4.173f+.113f*g(t,93,4),.275f};
    }
    // Build every chamber as separate split-bamboo hoops bound to four flexible spines.
    template<class Curve,class Radius>
    void chamber(int id,V colour,Curve axis,Radius radius,int around=40){
        int N=count(id);
        auto at=[&](float u,float q,float k){
            V c=axis(q),tangent=unit(axis(min(1.f,q+.002f))-axis(max(0.f,q-.002f)));
            V i=unit(cross(tangent,Z)),j=cross(i,tangent),r=radius(q);
            return c+k*(i*(r.x*sn(tau*u))+j*(r.y*cs(tau*u)));
        };
        s.grid(around,N*4,s.control?SHADE:GAUZE,[&](float u,float q){
            float pleat=1-.017f*sq(sn(pi*q*N))+.003f*sn(u*37.7f+q*17);
            return Point(at(u,q,pleat),colour,u+id*2,q*N);
        },true);
        if(s.control)return;
        for(int k=1;k<N;k++){
            float a=k/(float)N;
            s.tube(around,5,RIB,cane,[&](float u){return at(u,a,.991f);},id<3?.0082f:.0063f,Y);
        }
        for(int k=0;k<4;k++){
            float u=.125f+k*.25f;
            s.tube(N*2,4,RIB,cane,[&](float q){return at(u,q,.978f);},.0071f);
        }
    }
    void oval(int id,V p,V r,V c,int around=36){
        chamber(id,c,[&](float q){return p+Y*(r.y*(2*q-1));},
        [&](float q){return V(r.x,r.z)*sqrt(pos(1-sq(2*q-1)));},around);
    }
    void tassel(V p,float a,float l){
        Local knot(s,pose(p,0,0,a));
        s.stick({},-Y*.144f,.016f,brass,METAL,6);
        s.egg({0,-.069f},{.079f,.083f,.062f},vermilion,MATTE,12,8);
        for(int i=0;i<18;i++){
            float k=tau*i/18;
            s.tube(6,4,MATTE,(i%3==0?brass:vermilion),[&](float u){
                return V(.031f*cs(k)*(1+u),-.135f-u*l,.029f*sn(k)*(1+u))+X*(.054f*sn(.18f*t+u)*sq(u));
            },.009f);
        }
    }
    void ear(int side){
        float q=side>0?S(72,99,t):S(68,97,t);
        float curl=(side>0?1.82f*S(88,101,t)-.25f*S(112,136,t)+.176f*S(119,137,t):.316f*bow);
        V base={side*.329f,.461f,0};
        float angle=.248f*side+side*.031f*sn(t*.24f);
        float length=.116f+q*1.687f;
        auto axis=[&](float u){
            float r=pos(u-.365f);
            V p=base+roll(Y*(length*min(u,.365f)),-angle);
            for(int i=0;i<8;i++){
                float v=.365f+(i+.5f)*r/8;
                p+=roll(Y*(length*r/8),-angle-side*curl*S(.365f,.826f,v));
            }
            p+=Z*(.11f*q*sq(u));
            return p;
        };
        chamber(3,ivory,axis,[&](float u){
            float k=sqrt(pos(1-sq(2*u-1)))*(.83f+.23f*u);
            return V(.289f,.188f)*k;
        },32);
    }
    void face(){
        float blink=1-.967f*max({g(t,83,1.34f),g(t,92,2.21f),g(t,116,2.f),g(t,139,1.4f)});
        float up=S(72,90,t)-S(99,121,t);
        for(float side:{-1.f,1.f}){
            V p={side*.344f,.078f,.593f};
            s.egg(p,{.117f,.159f*blink,.061f},black,EYE,26,15,pose({},side*.412f,-.03f));
            s.egg(p+V(.021f,.023f+.043f*up,.048f),{.036f,.043f*blink,.024f},ivory,GLINT,13,8);
            s.egg(p+V(-.034f,-.032f,.05f),{.016f,.017f*blink,.014f},rose,GLINT,8,5);
            s.egg({.429f*side,-.115f,.566f},{.135f,.073f,.028f},rose,EMBER,17,10,pose({},side*.518f));
            s.tube(11,5,MATTE,black,[&](float u){return quadbez(V(0,-.102f,.692f),V(.046f*side,-.22f,.676f),V(.138f*side,-.138f,.666f),u);},.013f);
            for(int k=-1;k<=1;k++){
                s.tube(12,4,LINE,cane,[&](float u){
                    return V(side*(.204f+.573f*u),-.141f+.043f*k+u*(.078f*k-.027f)+.056f*sn(u*pi),.661f+.043f*u);
                },[&](float u){return .0073f-.004f*u;},Y);
            }
        }
        s.egg({0,-.079f,.723f},{.077f,.051f,.037f},vermilion,EMBER,15,9);
    }
    void rabbit(){
        Local root(s,pose(home,.314f*body-.372f*S(85,129,t),0,spin*(1-body)));
        Local flip(s,pose({},0,tip));
        oval(1,{},{.894f,.185f+.837f*body,.784f},ivory,48);
        for(float side:{-1.f,1.f}){
            V leg{side*.557f,-.058f-.678f*body,.112f*body};
            oval(4,leg,{.442f,.095f+.242f*body,.49f},rose,24);
            oval(4,{.441f*side,-.048f-.797f*body,.501f*body},{.346f,.088f+.104f*body,.441f},ivory,26);
            V shoulder{side*.51f,.064f+.139f*body,.446f*body};
            float turn=side*(.371f+.46f*g(t,82,8)+.29f*bow);
            Local paw(s,pose(shoulder,0,-.27f*body,turn));
            oval(4,Y*(-.233f*body),{.214f,.072f+.298f*body,.219f},ivory,23);
        }
        oval(5,{-.773f*body,-.329f*body,-.349f*body},{.327f,.064f+body*.246f,.334f},ivory,25);
        V neck{.053f*body,.153f+.548f*body,.106f*body};
        s.tube(50,7,MATTE,vermilion,[&](float u){return neck+V(.607f*sn(tau*u),.049f*cs(3*tau*u),.601f*cs(tau*u));},.073f*body+.003f,Y);
        if(body>.01f)tassel(neck+Z*.656f,.147f*sn(.347f*t),.212f*body);
        V headBase=neck+V(-.067f*bow,.058f+.347f*head-.131f*bow,.136f*body);
        Local hood(s,pose(headBase,.108f*sn(t*.117f)*head,.259f*bow-.141f*hit,-.214f*bow+.092f*S(110,130,t)));
        float y=.092f+.602f*head;
        oval(2,{},{.784f,y,.689f},ivory,48);
        for(int side:{-1,1}){
            Local anchor(s,pose({0,y-.694f,0}));ear(side);
        }
        if(t>61){
            Frame scale=pose({});scale.y*=head;scale.z*=.994f;
            Local f(s,scale);face();
        }
    }
    void clasp(){
        float angle=-.105f*t+6.1f*sn(pi*snap);
        float fly=lin(53,77,t);
        V posi=home+V(0,.414f*cs(tip),.39f*sn(tip));
        V p=mix(posi,V(1.48f,.113f,.779f),fly)+Y*(.856f*sn(pi*fly));
        Local l(s,pose(p,0,mix(tip-pi*.5f,1.36f,S(0,.96f,fly)),angle*(1-snap)+.91f*fly));
        s.egg({},{.263f,.261f,.064f},vermilion,MATTE,26,14);
        for(int j=0;j<5;j++){
            float k=tau*j/5;
            s.egg({.118f*cs(k),.118f*sn(k),.058f},{.118f,.064f,.023f},brass,METAL,14,8,pose({},0,0,k));
        }
        s.egg({0,0,.094f},{.049f,.049f,.031f},rose,EMBER,12,8);
    }
    void stationClock(){
        s.beam({.919f,6.84f,.275f},clock,.056f,.063f,brass,METAL);
        Local f(s,pose(clock,.028f,0,-.372f*sn(.31f*pos(t-91))*expf(-.053f*pos(t-91))));
        s.egg({},{.724f,.724f,.136f},night,METAL,50,24);
        s.egg({0,0,.103f},{.647f,.647f,.048f},ivory,LAMP,50,26);
        s.tube(64,8,METAL,brass,[&](float u){return V(.673f*cs(tau*u),.673f*sn(tau*u),.148f);},.041f);
        for(int j=0;j<60;j++){
            float k=tau*j/60;
            V d{cs(k),sn(k)};
            s.beam(d*.606f+.164f*Z,d*(j%5?.559f:.484f)+.164f*Z,j%5?.006f:.023f,.014f,night,MATTE);
        }
        s.beam(Z*.184f,Y*.43f+X*.211f+Z*.184f,.016f,.012f,black);
        s.beam(Z*.194f,roll(Y*(.318f),2.264f)+Z*.194f,.026f,.012f,black);
        s.beam(Z*.212f,roll(Y*.548f,-tau*t/1440)+Z*.212f,.006f,.01f,vermilion);
        s.egg(Z*.217f,{.048f,.048f,.026f},brass,METAL,14,7);
    }
    void hall(){
        s.box({0,-.168f,0},{25,.163f,13},pool,WOOD);
        for(int j=0;j<9;j++){
            float edge=-.873f-.954f*j,h=.356f*(j+1);
            s.box({edge-.477f,h*.5f,-.08f},{.478f,h*.5f,2.29f},pool,ARCH);
            s.box({edge-.45f,h-.026f,-.08f},{.493f,.036f,2.341f},rgb(0x215572),ARCH);
            s.box({edge+.027f,h-.061f,-.08f},{.019f,.012f,2.313f},brass,METAL);
            s.box({edge-.43f,h-.187f,2.231f},{.297f,.119f,.023f},night,ARCH);
            if(j%2==0)s.egg({edge-.43f,h-.19f,2.259f},{.122f,.041f,.023f},brass,GLINT,12,6);
        }
        for(int k=-6;k<=4;k++){
            float x=k*2.842f,z=-4.16f;
            s.box({x,3,z},{.161f,4,.178f},rgb(0xa22625),ARCH);
            for(float h:{.13f,2.7f,5.16f,5.41f}){
                s.box({x,h,z},{.229f,.084f,.225f},brass,METAL);
                s.box({x+1.26f,h,z},{1.251f,.069f,.114f},rgb(0x08293f),ARCH);
            }
            s.box({x+1.26f,2.61f,z-.17f},{1.23f,2.45f,.05f},rgb(0x184264),WALL);
            for(int j=0;j<9;j++)s.box({x+.251f+j*.251f,2.58f,z},{.023f,2.416f,.041f},pool,ARCH);
            V middle{x+1.26f,2.88f,z+.281f};
            s.tube(42,6,ARCH,night,[&](float u){return middle+V(cs(tau*u),sn(tau*u),0)*.91f;},.052f);
            V lamp{x+1.36f,4.39f+.531f*cs(.655f*k+t*.021f),z+.587f};
            if(k==0)continue;
            s.stick(lamp,lamp+Y*2.22f,.014f,black,LINE,5);
            s.egg(lamp,{.391f,.491f,.391f},vermilion,FLAME,24,15);
            for(int j:{-1,1})s.stick(lamp+Y*.455f*j,lamp+Y*.561f*j,.194f,brass,METAL,12);
            tassel(lamp-Y*.541f,.094f*sn(k+t*.126f),.254f);
        }
        for(int i=-8;i<=6;i++){
            s.box({0,7.16f,i*.63f},{26,.167f,.069f},pool,ARCH);
            s.box({i*1.94f,6.637f,-1.1f},{.076f,.123f,7.18f},vermilion,ARCH);
        }
    }
    static float blossom(float u,float v){
        float x=saw(5*u)*2.6f,y=(v-.467f)*5.74f,r=rad(x,y),a=atan2f(y,x);
        return S(.478f+.166f*cs(a*5),.434f+.166f*cs(a*5),r)*S(.074f,.142f,r);
    }
    V paper(Surface p,V behind){
        auto [pt,n,c,v,u,w,m]=p;
        int id=int(floorf(u*.5f));
        u-=id*2;
        float q=w/count(id),r=abs(saw(w)),l=abs(saw(4*u-.5f));
        if(id==3){
            float pink=rad(saw(u)*6.6f,(q-.5f)*2.61f);
            c=mix(c,rgb(0xff492b),S(.928f,.848f,pink));
        }
        if(id==1){
            c=mix(c,vermilion,.9f*blossom(u,q));
            if(abs(q-.294f)<.017f||abs(q-.642f)<.009f)c=mix(c,rose,.83f);
        }
        float warm=.63f+.26f*lit;
        if(s.control)return c*(warm+.055f*pos(n.y))+V(41,24,9)*lit;
        float glow=(.39f+.78f*lit)*(.743f+.373f*S(.03f,.43f,min(q,1-q)));
        float rib=1-.41f*band(r,.021f,.109f)-.14f*band(r,0,.258f)-.151f*band(l,.005f,.039f);
        float texture=1+.076f*tex(u*139,w*7)+.047f*tex(u*89,w*23)+.035f*tex(u*10,w*1.27f);
        V pigment=c*V(1.032f,.741f,.389f);
        V lamp=(pigment+V(68,46,32)*power4(pos(dot(v,n))))*glow*texture*rib;
        return mix(behind,lamp,.8f+.098f*pos(dot(v,n)));
    }
};
void run(Stage&s){
    Fan a(s);float t=s.t,rise=S(45,87,t),push=S(82,143,t);
    V target{a.x+.228f,a.home.y+.046f+1.085f*rise+.127f*push,.029f};
    V eye=target+V(2.86f-4.91f*rise+3.61f*push,.983f-1.86f*rise+.824f*push,4.867f+3.491f*rise-1.37f*push);
    s.cam=View(s.W,s.H,eye,target,.946f-.15f*rise+.118f*push,roll(Y,.074f*cs(t*.049f)*(1-push)));
    s.shadows(1280,target+V(-4.68f,7.63f,3.46f),target,1.15f);
    a.hall();a.rabbit();a.clasp();a.stationClock();
    s.develop([&](Surface p,int x,int y){
        auto [pt,n,c,v,u,w,m]=p;
        if(m==DUST)return V(6,13,28);
        if(m==SHADE)return a.paper(p,{});
        if(m==RIB)return c*.626f;
        if(m==GLINT)return V(378,262,117);
        if(m==EYE)return c*.432f;
        if(m==LAMP)return V(308,208,101);
        if(m==FLAME)return V(221,37,21)*(.93f+.112f*cs(w*62))+V(122,56,7)*power4(pos(dot(n,v)));
        if(m==EMBER)return c*1.23f;
        if(m==WALL)return c*.679f+V(12,48,63)*(pos(n.z)*g(pt.y,3.28f,1.67f));
        V lamp=a.home+Y*.418f,L=unit(lamp-pt),key=unit(s.light.f.p-pt);
        float o=s.visibility(pt,.019f),k=pos(dot(n,key)),lum=1.29f/(.66f+sq(len(lamp-pt)));
        V out=c*(V(.281f,.32f,.46f)+V(.394f,.491f,.698f)*(o*k));
        if(m==WOOD||m==ARCH){
            if(m==WOOD){
                float shine=g(pt.x-a.home.x,0,1.087f)*g(pt.z,.61f,1.76f);
                out+=V(92,39,7)*shine*(.78f+.17f*tex(pt.z*38,pt.x*4))*a.lit;
            }
            if(m==WOOD){
                float tile=min(abs(saw(pt.x*.51f)),abs(saw(pt.z*.466f)));
                out*=.37f+.63f*S(.003f,.008f,tile);
            }
            V r=refl(-v,n);
            float broad=power8(pos(dot(L,r)));
            out+=V(319,109,23)*lum*a.lit*(.293f+.512f*broad+pos(dot(n,L))*.281f);
            out+=V(37,21,9)*sq(cs(1.25f*pt.x))*power4(pos(r.y));
        }
        if(m==METAL)out+=V(106,53,31)*(power8(pos(dot(n,unit(key+v))))+.234f);
        if(m==MATTE||m==LINE)out+=c*V(.461f,.24f,.174f)*a.lit;
        return out;
    });
    if(!s.control)s.layers([&](Surface p,V behind){return a.paper(p,behind);});
    s.finish(len(eye-target),7.91f,.188f,.157f,2.22f,.171f);
}
}
