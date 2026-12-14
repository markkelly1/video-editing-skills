#pragma once
#include "tailor.hpp"
namespace vesper{
using namespace tailor;
constexpr V lead=rgb(0x121024),night=rgb(0x131335),wave=rgb(0x197577),plum=rgb(0x670e3c),wine=rgb(0x9c122b),
            pale=rgb(0xffe7c6),saffron=rgb(0xf6ac2b),gold=rgb(0xde9937),jewel=rgb(0xd62b1c);
struct House{
 Stage&s;
 float t,bow,lift,grief,blind;
 Frame face;
 House(Stage&s):s(s),t(s.t),bow(window(0,27,33,75,t)),lift(S(32,84,t)),grief(S(69,107,t)),blind(S(113,138,t)){
    V head(-11+19*lift,171-64*bow+11*lift-8*blind,4+71*bow);
    face=pose(head,-.16f+.29f*lift-.09f*grief,.085f+.91f*bow-.19f*lift+.151f*blind,.098f-.19f*lift+.13f*blind);
 }
 template<class Surface> void emblem(float width,float base,float liftY,float height,Surface front,V colour,Material mat){
    auto ridge=[&](float u,float v){
        float x=2*u-1,w=powf(pos(1-x*x),.71f),y=base+liftY*x*x;
        return front(x*width,y+height*(2*v-1)*w)+Z*((1.f+sn(v*pi)*1.2f)*w);
    };
    s.grid(74,7,mat,colour,width*2,2*height,ridge);
    for(float v:{0.f,1.f})lace(s,54,GILT,pale,[&](float u){return ridge(u,v)+Z*.36f;},height*.19f,5);
 }
 void player(){
    Player a{s};a.skull=face;a.root={2,-31,-53};a.skin=rgb(0xffeddc);a.flush=rgb(0xcb6474);a.rouge=rgb(0xa00f39);a.age=.02f;a.makeup=1.17f;
    a.iris=rgb(0x4fb9b4);a.brow=lead;a.sclera=rgb(0xfff5de);
    a.bridge=.84f;a.blink=sat(blind+window(8,21,43,64,t));a.open=.83f+.231f*lift-.35f*grief;a.arch=.15f+.21f*grief;
    a.jawDrop=6.41f*grief;a.smile=1.34f-2.21f*grief;a.frown=.17f-.45f*grief;a.laugh=.41f-.38f*grief+.11f*g(t,88,10);
    a.gaze=mix(V(333,58,617),V(-140,279,519),lift)+V(53,-179,27)*grief;
    a.neck(.88f);
    Local f(s,face);
    a.head();
    // The gilded sign sits just above the vermilion lips. The same contour
    // is carved in the auditorium and picked out in the sickle of lamps.
    float follow=s.control?grief:0;
    auto plaster=[&](float x,float y){return a.front(x,y,1.36f);};
    emblem(56-12*follow,-40-5*follow,28-41*follow,4.3f,plaster,jewel,FOIL);
    for(float d:{-1.f,1.f}){
        auto line=[&](float u){return a.front(d*(21+29*u),43+9*u-6*sn(pi*u),1.27f);};
        lace(s,32,GILT,gold,line,1.19f,5);
        for(int j=0;j<3;j++){
            V q=plaster(d*(54+3*j-12*follow),-10-46*follow+3*j);
            s.egg(q,{1.64f,1.83f,1.03f},saffron,GILT,9,6);
        }
        // Jet, star sapphire and a plumb drop to show the acceleration of the bow.
        V ear(75*d,-27,8),axis=unit(V(d*.088f,-1,-1.35f*bow-.13f*sn(.25f*t)*g(t,70,25)));
        s.egg(ear,{7,7,8},gold,GILT,12,8);
        V tip=ear+axis*41;
        s.stick(ear,tip,1.27f,saffron,GILT,7);
        s.egg(tip,{4.83f,8.68f,5.11f},pale,PEARL,13,8,poles(tip,axis,Z));
    }
    // Black lacquer hair and a wreath of pierced stars.
    s.egg({0,45,-42},{86,82,87},night,HAIR,36,26);
    s.egg({0,90,1},{51,32,57},night,HAIR,36,16);
    lace(s,16,HAIR,night,[&](float u){return V(0,62+60*sn(1.57f*u),57*cs(1.57f*u));},13.f);
    for(float d:{1.f,-1.f}){
        for(int j=0;j<13;j++){
            float v=j/12.f;
            auto line=[&](float u){
                return cubic(V(15*d*v,60+48*v,58-99*v),V(75*d,111+13*v,89-103*v),
                             V(88*d,61,29-91*v),V((68+9*v)*d,-9-82*v,-21-21*v),u);
            };
            lace(s,31,HAIR,night*(.89f+.31f*sn(j)),line,17,9);
            lace(s,31,HAIR,wave,[&](float u){return line(u)+unit(V(d,1-u,1.1f))*17*sqrt(pos(sn(pi*u)));},.71f,5);
        }
    }
    // A comb can be seen clearly only at the lowest point of the bow.
    for(int i=-3;i<=3;i++){
        auto comb=[&](float u){
            float a=1.59f*u;
            return V(i*(4+5*sn(a*pi*.5f)),67+sn(a)*61,68*cs(a));
        };
        s.tube(21,5,GILT,gold,comb,i==0?1.66f:.71f);
        for(int j=0;j<4;j++)s.egg(comb(.16f+.22f*j),{2.03f,2.03f,2.03f},j%2?pale:wine,j%2?PEARL:GEM,8,5);
    }
    for(int j=0;j<19;j++){
        float a=(j-9.f)*.16f,h=sn(j*1.56f);
        V p(80*sn(a),76*cs(a)+3,75*cs(a)-3);
        V n=unit(V(sn(a),cs(a),.32f*cs(a)));
        s.egg(p,{4,4,5},pale,PEARL,9,6);
        s.stick(p,p+n*(29+8*h),1.19f,gold,GILT,6);
        s.egg(p+n*(26+8*h),{3.1f,11,3.1f},j%2?gold:wave,j%2?GILT:GEM,10,6,poles(p,n));
        s.egg(p+n*(39+8*h),{2,2,2},saffron,FOIL,9,6);
    }
    s.egg({0,57,63},{9,12,4},gold,GILT,19,11);
    s.egg({0,57,66},{5,9,4},wine,GEM,17,11);
 }
 void veil(){
    // The heavy silk hangs in world space and trails the head on the return.
    for(float d:{-1.f,1.f}){
        auto hem=[&](float u,float v){
            float ripple=sn(t*.081f-5*v+u*11)+.42f*sn(29*u+t*.041f);
            V p=face(d*(58+34*u),72-32*u,-51+67*u);
            V bank=V(d*(111+54*u+13*sn(v*8)),101,-96+65*u+75*g(t,45,18));
            V end=V(d*(110+107*u),-142,-73+94*u);
            V q=cubic(p,p+V(d*66,-29,-11),bank,end,v);
            return q+V(d*(sn(27*u)*8+4*ripple),sn(17*u)*8,19*ripple)*sn(pi*v);
        };
        s.grid(75,47,SILK,rgb(0x154854),103,306,hem);
        for(int i=0;i<4;i++)s.tube(41,6,GILT,gold,[&](float v){return hem(.99f-i*.081f,v)+Z*2;},i==0?2.2f:.9f);
    }
    Frame body=pose({0,-467,-74},-.08f,.02f*bow);
    torso(s,body,511,149,.56f,plum,gold,.04f,.75f,SILK);
    // Upturned collar, radial flutes and two wires on its free edge.
    auto wing=[&](float u,float v){
        float a=(u-.5f)*tau,r=41+132*v+v*sn(a*39)*8;
        float y=18+v*(34-47*cs(a)+25*sq(sn(a)))+4*sn(39*a)*v;
        return V(sn(a)*r,y,cs(a)*r*(1-.34f*v)-34);
    };
    s.grid(212,16,LACE,rgb(0x173c4c),951,136,wing,true);
    for(float v:{.75f,.91f,1.f})s.tube(211,5,GILT,gold,[&](float u){return wing(u,v)+Y;},v==1?2.4f:1.17f);
    for(int i=0;i<53;i++){
        V p=wing(i/53.f,1)+Y*4;s.egg(p,{2.49f,3.9f,2.72f},i%3?pale:wine,i%3?PEARL:GEM,9,5);
    }
    for(int j=0;j<3;j++)ring(s,{0,29+6.f*j,-34},Y,42+j*2,2.1f,gold,GILT,53);
 }
 void mask(int row,int i){
    float a=randpm(row,i),w=1+.06f*a;
    float shut=S(74+row*11+3*a,92+row*11+3*a,t);
    float follow=s.control?grief:0;
    auto carve=[&](float x,float y){
        float r=pos(1-.88f*sq(x/55)-.8f*sq(y/68)),d=abs(x);
        float z=12+20*sqrt(r)+16*g(x,0,7)*g(y,-11,19)-4*g(d,23,13)*g(y,6,11)+5*g(d,26,18)*g(y,21,6);
        return V(x,y,z);
    };
    s.grid(39,31,GOLD,[&](float u,float v){
        float y=124*(v-.46f),x=(u*2-1)*49*sqrt(pos(sn(v*pi)))*(1+.22f*(v-.5f))*w;
        return Point(carve(x,y),gold*(1+.094f*a),x,y);
    });
    for(float d:{-1.f,1.f}){
        auto lid=[&](float u,float v){
            float base=7+5*u-7*sn(pi*u);
            return carve(d*(8+30*u),base+14*v*sn(pi*u))+Z*(1.5f+5*sn(pi*u)*sn(pi*v));
        };
        s.grid(18,5,PUPIL,rgb(0x0f0d1c),32,15,[&](float u,float v){return lid(u,v*(1-shut));});
        s.grid(18,6,GILT,gold,32,15,[&](float u,float v){return lid(u,1-shut*(1-v))+Z*.74f;});
        s.tube(18,5,MATTE,lead,[&](float u){return lid(u,1-shut)+Z*1;},1.22f);
        if(shut<.94f){
            V p=lid(.5f,.44f*(1-shut));
            s.egg(p+Z*1,{4.71f*(1-shut),5.21f*(1-shut),1.3f},pale,LAMP,12,7);
        }
        lace(s,19,MATTE,plum*.47f,[&](float u){return carve(d*(5+36*u),17+8*sn(pi*u)+4*u)+Z;},2.12f,5);
        s.tube(15,5,GILT,gold,[&](float u){return carve(d*(9+28*u),19+9*sn(pi*u)+6*u)+Z*1.5f;},2.13f);
    }
    emblem(33-9*follow,-33+2*follow,18-27*follow,4.7f,[&](float x,float y){return carve(x,y)+Z*1.2f;},wine,PRINT);
    // Deep crimson upholstered seat backs, finials and a beaten crest.
    s.egg({0,-38,-11},{71,135,20},plum*.85f,CLOTH,25,17);
    for(float d:{-1.f,1.f}){
       V p(62*d,14,2);
       s.stick(p,p-Y*165,4,gold*.7f,GOLD,7);
       s.egg(p,{6,10,7},gold,GOLD,10,6);
       s.tube(18,6,GOLD,gold,[&](float u){return cubic(p,V(58*d,90,-4),V(27*d,78,-4),V(0,89,-4),u);},3.37f);
       s.tube(13,6,PLANK,plum,[&](float u){return cubic(p-Y*112,p-Y*83,V(65*d,-70,84),V(60*d,-111,99),u);},9.f);
    }
    s.egg({0,-116,35},{65,18,81},plum,CLOTH,15,8);
    s.egg({0,79,3},{4.1f,11.7f,5.7f},saffron,GILT,9,7);
 }
 void theatre(){
    for(int row=0;row<4;row++){
        float r=822+204*row;
        for(int i=-4;i<=4;i++){
            float x=(i+(row%2?.5f:0.f))*149.f;
            if(abs(x)>r*.62f)continue;
            float a=x/r;
            V p(r*sn(a),114+140.f*row+42*(1-cs(a)),580-r*cs(a));
            Local l(s,pose(p,-a,.06f*sn(i+row),.064f*randpm(i,row)));
            mask(row,i);
        }
    }
    // Footlights run along a scalloped rail. The last glimmer dies in the centre.
    auto arc=[&](float a){return V(311*sn(a),54+174*(1-cs(a)),-74+69*(1-cs(a)));};
    for(int j=0;j<2;j++)s.tube(93,6,GILT,gold,[&](float u){return arc((u-.5f)*2.67f)-Y*(6*j+14);},2.1f);
    for(int i=-17;i<=17;i++){
        float v=i/17.f;
        V p=arc(v*1.33f);
        float amount=1-S(94-27*v*v,139-27*v*v,t);
        s.egg(p-Y*9,{6,9,6},gold,GILT,13,9);
        s.egg(p,{5.5f,7.6f,5.5f},mix(rgb(0x3a2230),V(355,241,141),amount),GLINT,15,9);
    }
 }
 V tempera(Surface a){
    auto [p,n,c,v,u,w,m]=a;
    if(m==GLINT)return c;
    V L=unit(s.light.f.p-p);
    float k=dot(n,L),edge=1-pos(dot(n,v)),spec=pos(dot(n,unit(v+L)));
    float ss=k>0?s.pcf(p,n,.82f,2.3f):0;
    float soft=.34f+.61f*sat(k*.91f+.09f)*(.53f+.47f*ss);
    V haze=rgb(0x201736);
    float under=wash(.14f*u,.17f*w);
    float fleck=wash(u*.74f+.27f*under,w*.57f);
    float leaf=.73f*under+.27f*fleck;
    float fog=.2f*S(12,-222,p.z)+.67f*S(-121,-951,p.z);
    V out=c*soft+V(16,15,30)*(1-soft)+V(17,21,33)*edge;
    if(m==GOLD||m==GILT){
        float burnish=dot(n,unit(V(.42f,.61f,1)));
        float glint=S(.77f,.94f,burnish+.17f*leaf);
        V old=mix(rgb(0x481630),c,S(-.48f,.83f,k+.27f*leaf));
        out=old*(.63f+.27f*soft+.21f*leaf)+V(86,101,83)*glint+V(133,94,45)*sq(edge);
        if(m==GILT)out+=V(61,39,18);
    }
    if(m==LAMP)out=V(345,274,164);
    if(m==FOIL||m==PRINT)out=c*(.92f+.16f*under)+V(47,14,2)*sq(edge);
    if(m==SILK||m==LACE){
        float f=abs(sn(w*.11f)*sn(u*.091f+cs(w*.22f)));
        out+=V(119,78,17)*S(.92f,1,f+leaf*.07f);
    }
    if(m==FACE)out=mix(out,c*V(.93f,.93f,1)*(.91f+.24f*pos(k)),.21f);
    if(m==PEARL||m==GEM||m==LIPS)out+=V(127,95,71)*powf(spec,23.f);
    out+=V(9,7,8)*leaf+V(4,3,4)*fleck;
    float hush=1-.49f*grief*S(-35,-271,p.z)-.25f*blind*S(-71,-261,p.z);
    if(m==PRINT||m==PUPIL||m==GILT)hush=.51f+.49f*hush;
    return mix(out*hush,haze,fog);
 }
 void build(){
    s.cam=View(s.W,s.H,{-59+75*lift,125-46*bow+62*lift,622-43*lift},{-4+11*lift,138-39*bow+25*lift,9},.931f+.106f*S(0,142,t));
    s.shadows(1056,{-389,636,569},{-39,163,25},1.13f);
    s.def=lead;
    theatre();veil();player();
    s.proof([&](Surface a,int,int){return tempera(a);});
    // The edges of the gilding flare into the violets.
    auto fog=s.blur(s.color,int(s.w*.027f),3);
    for(int i=0;i<s.h*s.w;i++){
        V sh=fog[i]; float y=luma(sh);
        s.color[i]+=sh*V(.14f,.092f,.08f)*S(23,117,y)+V(6,2,11)*g(y,58,38);
    }
    grade(s,.21f,.39f,5.28f,.36f,.45f);
 }
};
void run(Stage&s){House h(s);h.build();}
}
