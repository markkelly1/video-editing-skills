#pragma once
#include "tailor.hpp"
namespace ontbijt{
using namespace tailor;
constexpr V ivory=rgb(0xffefd4),silver=rgb(0xd8c8ad),gold=rgb(0xe1bc6c),yellow=rgb(0xffc512),ruby=rgb(0xb70921),green=rgb(0x466232),umber=rgb(0x532414);
struct Spill{
 Stage&s;float t,slip,tilt,ringing,tone;
 V pivot{-25,29,113},right=unit(V(.671f,0,-.75f)),centre{85.7f,0,7.5f};
 Frame spoon,cup;
 Spill(Stage&s):s(s),t(s.t),slip(S(6,61,t)),ringing(S(62.75f,64.7f,t)*expf(-.077f*pos(t-65))),tone(S(68,85,t)){
    float load=S(46,64,t),spring=g(t,71,4)+.31f*g(t,86,5);
    tilt=-.041f+.051f*slip+.458f*load-.278f*spring-.116f*tone+.026f*g(t,81,4);
    V x=right*cs(tilt)+Y*sn(tilt);
    spoon=lateral(pivot,x,Y);
    // Roll first onto the right edge of the foot. Each return crosses a
    // level base and lifts from the opposite edge on a smaller arc.
    float q=pos(t-62.9f);
    float rock=ringing*(.086f*sn(.48f*q)+.009f*sn(1.57f*q));
    float nod=-.024f*ringing*sn(.57f*q);
    cup=pose(centre+Y*(3.61f+34*sqrt(sq(rock)+sq(nod))),0,nod,-rock);
 }
 void silverware(){
    Local l(s,spoon);
    // Planish a handle with rolled edges and a concave oval bowl.
    s.grid(37,74,STEEL,[&](float u,float v){
        float a=u*tau,x=-37+165*v;
        float w=section(v,{{0,9},{.07f,9},{.36f,8.8f},{.69f,9.7f},{.82f,14},{.88f,10},{.94f,15},{.98f,8},{1,.2f}});
        return Point(V(x,cs(a)*(4.53f-2.12f*S(.9f,1,v))+3+1.3f*sn(v*6),sn(a)*w),silver,u*24,v*167);
    },true);
    for(float d:{-1.f,1.f}){
        s.grid(65,14,METAL,[&](float u,float v){
            float a=tau*u;
            return Point(V(-59+30*sn(a)*v,6+d*.65f-(1-v*v)*13,cs(a)*v*(20-4*sn(a))),silver,u*140,v*24);
        },true);
        s.tube(46,5,GOLD,gold,[&](float u){return V(-27+139*u,7.23f+1.31f*sn(u*5),d*(3.6f+1.51f*sn(22*u)+2.3f*u));},.81f);
    }
    s.tube(70,7,GOLD,gold,[&](float u){float a=u*tau;return V(-59+30*sn(a),6,cs(a)*(20-4*sn(a)));},1);
    for(int i=0;i<5;i++){
        V p(107+cs(i*tau/5)*5,7.12f,sn(i*tau/5)*5);
        s.egg(p,{3,1.71f,2},gold,GOLD,9,6,pose({},-i*tau/5));
    }
 }
 void glass(){
    Local f(s,cup);
    turn(s,{},{{0,33},{2,36},{4,36},{5,34},{7,27},{10,26},{12,16},{16,9},{21,8},{28,12},{32,13},{35,11},{37,9},{44,6},{49,18},{53,18},{56,12},{64,17},{72,27},{79,34}},silver,METAL,66);
    s.grid(150,43,METAL,[&](float u,float v){
        float a=tau*u;
        float r=34+22*v+5*sn(v*pi)+1.51f*sn(28*a+3*v)*sn(pi*v);
        r+=.49f*sn(2*a+.31f)*sn(1.33f*(t-63))*ringing*sn(pi*v);
        return Point({r*sn(a),79+54*v,r*cs(a)},silver,u*331,v*54);
    },true);
    for(float h:{4.f,29.f,52.f,86.f,119.f,133.f}){
        float r=h==4?36:h==29?13:h==52?18:h==86?39.61f:h==119?54:56;
        ring(s,Y*h,Y,r,1.66f,gold,GOLD,77);
    }
    for(int i=0;i<26;i++){
        float a=tau*i/26;
        s.egg({sn(a)*44,92,cs(a)*44},{2.4f,3.7f,2.4f},gold,GOLD,9,6);
        s.tube(17,5,GOLD,gold,[&](float u){
            float k=a+.118f*sn(u*tau);
            float v=(29+9*cs(u*tau))/54.f;
            float r=35+22*v+5*sn(v*pi)+1.51f*sn(28*k+3*v)*sn(pi*v);
            return V(r*sn(k),79+54*v,r*cs(k));
        },.77f);
    }
    s.grid(94,31,WINE,[&](float u,float v){
        float a=u*tau,r=54*v;
        float y=131.65f+.49f*S(.9f,1,v);
        float z=sn(v*11-.49f*t)*sn(pi*v);
        y+=ringing*(2.3f*z+v*(5.28f*sn(a)*sn(.50f*(t-64))+1.65f*cs(a)*sn(.56f*(t-65))))*(1-S(.71f,1,v));
        y+=3.49f*g(t,68,3.9f)*g(cs(a),1,.21f)*g(v,.83f,.17f);
        return Point({r*sn(a),y,r*cs(a)},ruby,u*75,v*46);
    },true);
 }
 void splash(){
    if(t<66)return;
    V start(82,136,51),end(123,6,112);
    float u=lin(66,91,t),go=t-91;
    float neck=window(66,68,69,73,t);
    V p=mix(start,end,u)+Y*(67.8f*4*u*(1-u));
    if(t<73)s.grid(32,14,WINE,ruby,38,23,[&](float a,float h){
        float r=(11.4f-10*h+.63f*sn(tau*4*a+9*h))*neck;
        float k=tau*a;
        V base=cup(-5,129,42);
        return mix(base,V(88,145,57),h*neck)+V(cs(k)*r,neck*sn(3*k)*1.5f*h,sn(k)*r);
    },true);
    if(t<94){
        float rad=7.9f*S(66,69.4f,t)*S(94,90,t);
        float stretch=1.01f+.41f*g(t,69,1.8f)+.45f*sq(u)-.33f*S(89,91,t);
        s.egg(p,{rad/sqrt(stretch),rad*stretch,rad/sqrt(stretch)},ruby,WINE,30,18,pose({},0,-.15f+.27f*u,.21f-.35f*S(70,81,t)));
    }
    if(go>=0){
        float radius=6+16*sqrt(S(0,37,go));
        s.grid(61,12,WINE,[&](float u,float v){
            float a=tau*u,k=radius*(1+.063f*sn(7*a)+.097f*sn(11*a));
            V p=end+V(k*sn(a)*v,1.5f-1.2f*sq(v),.74f*k*cs(a)*v);
            p.y=max(p.y,cloth(p.x,p.z).y+1.22f);
            if(go<9)p.y+=g(go,1,3)*sq(v)*(2.7f+1.83f*sn(9*a));
            return Point(p,ruby*(1.07f-.44f*v),u*126,v*27);
        },true);

    }
 }
 V cloth(float x,float z){
    float q=S(122,139,z),f=sn(13*x*.013f+.04f*z);
    float y=3.5f+7*g(x,171,27)+2.3f*g(x,55,21)*sn(z*.06f)+1.79f*sn(x*.08f+sn(z*.06f))+.72f*f;
    return V(x,max(.62f,y)-pos(z-130)*.98f, min(z,128.f)+q*9+1.38f*q*f);
 }
 void breakfast(){
    box(s,{0,-37,-103},{513,36,230},umber,PLANK);
    box(s,{0,73,-481},{991,611,87},rgb(0x525137),WALL);
    s.grid(92,22,CLOTH,rgb(0x394931),617,500,[&](float u,float v){
        return V(107+u*457-176*v,-111+v*524,-293+34*sn(31*u+3*v)+18*sn(48*u+4*v));
    });
    s.grid(143,109,LINEN,[&](float u,float v){
        V p=cloth(18+212*u+14*sn(7*v),-99+329*v);
        return Point(p,(u>.89f&&u<.912f)||(u>.94f&&u<.95f)?rgb(0x5c7472):ivory,u*213,v*326);
    });
    V plate(-69,0,11);
    turn(s,plate,{{0,71},{5,83},{9,92},{13,96},{17,101},{21,108},{25,113},{28,114},{30,110},{31,105},{27,101},{21,91},{17,84},{16,0}},silver,METAL,83);
    ring(s,plate+Y*29,Y,111,1.6f,gold,GOLD,78);ring(s,plate+Y*31,Y,104,1.1f,silver,METAL,78);
    // Fruit dark enough to leave room for the flare of the lemon.
    for(int i=0;i<29;i++){
        int j=i%8,k=i/8;
        V p(-157+j*16+k*7,29+14.f*k+4*randpm(i,6),-26+17*sn(i*2)+8*k);
        s.egg(p,{12,14,12},i%3?rgb(0x513544):green,GEM,15,9);
    }
    V glass(-191,0,-143);
    turn(s,glass,{{0,35},{4,39},{7,35},{11,28},{16,21},{26,16},{75,19},{83,30},{91,39},{108,45},{139,46},{156,41},{168,44},{169,42},{156,39},{131,42},{96,35},{88,21}},rgb(0x4c6426),GEM,40);
    for(int j=0;j<7;j++)ring(s,glass+Y*(27+7*j),Y,19,1.2f,green,GEM,29);
    for(int j=0;j<3;j++)ring(s,glass+Y*(89+j*3),Y,37+j,1.2f,gold,GOLD,34);
    s.grid(45,26,GEM,[&](float u,float v){
        float a=tau*u,r=35+12*sn(pi*v)+2.3f*sn(18*a)*sn(pi*v);
        return Point(glass+V(r*sn(a),91+43*v,r*cs(a)),rgb(0x465824),u*197,v*47);
    },true);
    for(int i=0;i<7;i++){
        V p(-81+9.f*i,25+noise(i)*9,-86);
        s.egg(p,{23,21,29},i%3?rgb(0x9d2711):rgb(0x912413),PETAL,19,11);
        lace(s,11,LEAF,green,[&](float u){return p+V(22*sn(i+u)*u,17+31*u,-17*u);},2,5);
    }
    s.tube(38,6,PLANK,umber,[&](float v){return V(-173+154*v,23+75*sn(v*pi),-56+27*sn(v*9));},2.7f);
    for(int j=0;j<7;j++){
        float t=j*.11f;
        V p(-173+154*t,23+75*sn(t*pi),-56+27*sn(t*9));
        s.grid(22,8,LEAF,green,51,32,[&](float u,float v){
            return p+V((j%2?48:-42)*u,(24+20*sn(j*3.11f))*u+(39+3.1f*sn(61*u))*(v-.5f)*sn(pi*u),26*sn(3*u)+11*sn(pi*v));
        });
    }
 }
 void lemon(){
    V p(-106,61,59);
    Frame f=pose(p,.36f,-.38f,-.07f);
    {
        Local l(s,f);
        s.grid(96,43,RIND,[&](float u,float v){
            float a=tau*u,q=-pi*.499f+1.89f*v;
            float r=43*cs(q)*(1+.026f*sn(13*a));
            float z=51*sn(q)-7*g(q,-1.41f,.15f);
            return Point({r*sn(a),r*cs(a),z},yellow,u*269,v*93);
        },true);
        s.grid(164,36,CREAM,[&](float u,float v){
            float a=tau*u,k=a*10+.19f+.049f*sn(v*17+u*21);
            float gap=abs(sn(k*.5f));
            float r=41*v;
            float q=.21f*sn(a*70+v*11)*sn(v*21);
            V c=mix(rgb(0xffd646),ivory,max(S(.23f,.04f,gap),max(S(.82f,.91f,v),S(.16f,.073f,v))));
            return Point({r*sn(a),r*cs(a),16+q+.96f*gap},c,u*211,v*43);
        },true);
        ring(s,Z*16,Z,41.1f,2.48f,yellow,RIND,81,Y);
        for(int i=0;i<8;i++){
            float a=i*2.41f;
            s.egg({18*sn(a),18*cs(a),17},{1.83f,3.81f,.91f},ivory,CREAM,10,7,pose({},0,0,-a));
        }
    }
    V from=f(-37,12,15),rim=spoon(-63,8,0);
    float hang=S(6,63,t),follow=S(54,96,t);
    auto centreline=[&](float u){
        if(u<.58f){
            float v=u/.58f;
            return cubic(from,from+V(-18,-1,46),rim+V(-75,28-23*slip,4),rim,v);
        }
        float v=(u-.58f)/.42f;
        float a=tau*v*(1.21f-.47f*hang)-.7f;
        float k=24+8*sn(t*.142f-4*v)*follow;
        return rim+V(k*(sn(a)+sn(.7f))+(1-hang)*v*17,(1-hang)*(16*sn(5*v)-13*v)-hang*63*v,29*v+12*sn(v*pi)+k*(cs(.7f)-cs(a))*.48f);
    };
    auto skin=[&](float u,float v,float side){
        V p=centreline(u);
        V normal=unit(centreline(u+.001f)-centreline(u-.001f));
        V x=unit(cross(normal,unit(V(-.21f,0,1))));
        V z=unit(cross(x,normal));
        float a=1.36f*sn(u*10+slip*2)+.7f;
        float k=v*2-1;
        V r=x*cs(a)+z*sn(a),h=z*cs(a)-x*sn(a);
        return p+r*k*11.3f+h*(2.31f*sq(k)+side*1.41f);
    };
    for(float d:{-1.f,1.f}){
        s.grid(141,9,d>0?RIND:CREAM,d>0?yellow:ivory,261,23,[&](float u,float v){return skin(u,v,d);});
        s.grid(141,2,RIND,yellow,261,4,[&](float u,float v){return skin(u,d>0?1:0,v*2-1);});
    }
 }
 void build(){
    s.cam=View(s.W,s.H,{-7,173,687},{-9,64,49},1.328f);
    s.shadows(1216,{-369,442,256},{-4,61,4},1.134f);
    breakfast();silverware();glass();splash();lemon();
 }
 V silverLight(V p,V n,V v){
    V r=2*n*dot(n,v)-v;
    V sky=rgb(0x383831),ground=rgb(0x573018);
    float table=S(.06f,-.21f,r.y);
    V c=mix(sky,ground,table);
    float band=expf(-sq((r.y+.12f)/.067f));
    c+=V(76,46,24)*band;
    float linen=S(-.061f,-.42f,r.y)*S(-.63f,.13f,r.x);
    c=mix(c,ivory,linen*.67f);
    float window=S(-.27f,-.58f,r.x)*S(-.03f,.09f,r.y)*S(.92f,.61f,r.y)*S(-.72f,-.46f,r.z);
    window*=.38f+.62f*S(.013f,.058f,ridge(2.43f*r.y))*S(.008f,.046f,ridge(1.84f*r.z));
    c+=V(192,184,174)*window;
    c+=V(92,76,68)*g(r.x,.34f,.16f)*S(-.05f,.16f,r.y);
    c+=V(41,34,21)*g(r.y,.7f,.18f);
    V citrus=unit(V(-106,59,67)-p);
    c=mix(c,yellow*.81f,S(.914f,.951f,dot(citrus,r))*.76f);
    return c;
 }
 V coat(Surface a,int x,int y){
    auto[p,n,c,v,u,w,m]=a;
    V d=unit(s.light.f.p-p);
    float key=pos(dot(n,d)),vis=key>0?s.pcf(p,n,.54f,1.74f):0;
    float shine=pos(dot(n,unit(v+d))),edge=1-pos(dot(n,v));
    float f=key*vis;
    float grit=wash(u*.81f,w*1.37f)+.39f*wash(u*1.76f,w*2.21f);
    float broad=ink(u*.19f,w*.41f);
    float pigment=.29f+.68f*f+.15f*pos(n.y);
    V out=c*V(pigment,pigment*.96f,pigment*.85f);
    float spec=powf(shine,32.f)*vis;
    if(m==WALL||m==CLOTH)return c*(.22f+.51f*S(240,-274,p.x)+.083f*broad);
    if(m==LEAF)out*=.69f+.19f*sn(.7f*w+.31f*u)+.29f*g(w,16,2.4f);
    if(m==PLANK)out*=.77f+.14f*wash(p.x*.054f,p.y*1.71f+p.z*.36f);
    if(m==METAL||m==GOLD||m==STEEL){
        V ref=silverLight(p,n,v);
        if(s.control)return ref+V(101,97,86)*spec;
        float l=luma(ref);
        V paint=mix(rgb(0x291b10),rgb(0xa27642),S(41,102,l+13*broad));
        paint=mix(paint,silver,S(99,172,l+13*broad));
        out=mix(ref,paint,.64f);
        out+=V(122,111,97)*S(.82f,1.02f,shine+.106f*grit)*vis;
        if(m==GOLD)out=out*V(1.06f,.86f,.54f)+V(27,17,4);else out=out*V(.94f,.98f,1.08f);
        out+=V(93,84,68)*S(174,207,l+17*grit);
        if(m==METAL||m==GOLD){
            float echo=g(t,63.3f,2.51f)*g(p.x,52.f,12)*g(p.y,88,5.5f)*g(p.z,31,26);
            out+=V(189,142,81)*echo*S(-.103f,.34f,grit);
        }
        if(m==STEEL){
            // Across the polished shaft the white impasto catches the moving
            // window just before the raised ferrule meets its reflection.
            float rim=sn(tau*u/24.f),crown=cs(tau*u/24.f);
            float hit=window(49,61,64,71,t);
            float tracking=g(w,48+110*S(47,62,t),25.f);
            float catchLight=S(.887f,1.03f,crown+.23f*rim+.071f*grit+.055f*hit);
            float edgeLight=S(.904f,1.03f,rim+.16f*crown+.052f*grit);
            V strip=mix(rgb(0x261b0e),rgb(0xc69254),S(-.55f,.76f,crown+.21f*grit));
            out=mix(out,strip,.46f);
            out=mix(out,ivory*(.82f+.11f*hit+.076f*grit),.78f*edgeLight);
            out+=V(124,142,159)*catchLight*(.28f+.49f*hit+.71f*tracking*hit);
            out+=V(47,39,24)*S(142,161,w)*hit;
        }
    }else if(m==RIND){
        float pore=wash(u*.91f,w*.71f);
        out*=.97f+.09f*pore-.29f*S(.51f,.74f,pore);
        if(!s.control)out+=V(102,82,49)*S(.79f,1.09f,shine+.21f*grit)*vis;
    }else if(m==CREAM){
        out+=V(12,11,6)*grit+V(88,73,19)*spec+V(27,19,2)*S(6,49,p.y);
    }else if(m==LINEN){
        out*=(.96f+.03f*sn(u*3.4f)+.04f*sn(3*w))*(1-.57f*bell((p.x-centre.x)/42)*bell((p.z-centre.z)/41));
    }else if(m==WINE||m==GEM||m==PETAL){
        bool red=m==WINE;
        V ref=silverLight(p,n,v);
        float glaze=pos(dot(v,n));
        out*=.53f+.91f*glaze;
        out+=ref*(.19f+.49f*sq(edge))+V(142,101,71)*spec;
        if(red)out+=V(78,3,9)*g(glaze,.64f,.22f);
        if(!s.control)out+=V(91,84,69)*S(166,205,luma(ref)+16*grit);
    }
    if(s.control)return out+V(49,44,35)*spec;
    return out+V(6,5,4)*grit+V(8,7,4)*broad;
 }
 void finish(){
    s.proof([&](Surface a,int x,int y){return coat(a,x,y);});
    if(!s.control)grade(s,.094f,.54f,3.89f,.24f,.59f);
 }
};
void run(Stage&s){Spill e(s);e.build();e.finish();}
}
