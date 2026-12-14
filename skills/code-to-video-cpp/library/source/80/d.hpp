#pragma once
#include "tailoring.hpp"
namespace d{
using namespace venue;
using namespace clothes;
constexpr V cherryRed=rgb(0xf42e23),oxblood=rgb(0x941218),pumpkin=rgb(0xffaf09),gold=rgb(0xf9c13e),paleGold=rgb(0xfad597),wheat=rgb(0xe5af52),linen=rgb(0xffefce),coal=rgb(0x112031),dark=rgb(0x0b1b29),nickel=rgb(0x9bbaba),bronze=rgb(0xc8843c),mint=rgb(0x0b8e9c),aqua=rgb(0x48c8d3),rose=rgb(0xefa77c);
constexpr float R=810,small=241,speed=68,archWidth=2380,bend=585,top=2730,pressure=451;
// Carry the rider through first. The pennant sits on the rear fork, well behind the boater.
constexpr float poleX=-328, socketZ=-817, finial=83;
float travel(float t){return (t-73)*speed+414*S(8,60,t)-464*S(108,143,t);}
void tire(Stage&s,V p,float r,float a,int count){
    Local spin(s,pose(p,0,a));
    float tyre=r>500?29:24;
    band(s,{},Y*(r-tyre),Z*(r-tyre),tyre,dark,MATTE,count*3,12);
    band(s,{},Y*(r-tyre*2),Z*(r-tyre*2),15,gold,METAL,count*3,10);
    band(s,{},Y*(r-tyre*2-14),Z*(r-tyre*2-14),9,coal,METAL,count*3,7);
    rod(s,X*-71,X*71,47,bronze,METAL,26);
    for(int i:{-1,1}){
        rod(s,X*(47*i),X*(62*i),71,nickel,METAL,25);
        rod(s,X*(72*i),X*(82*i),44,coal,METAL,21);
        for(int j=0;j<count/2;j++){
            float u=(j*2+(i>0?1:0))*tau/count;
            float v=u+(j%2?1:-1)*.39f;
            V p={51.f*i,57*cs(u),57*sn(u)};
            V q={9.f*i,(r-tyre*2-17)*cs(v),(r-tyre*2-17)*sn(v)};
            s.stick(p,q,r>500?3.6f:3.f,nickel,METAL,6);
            s.stick(mix(p,q,.96f),q,6,bronze,METAL,6);
        }
    }
}
void machine(Stage&s,float t){
    float z=travel(t);
    tire(s,{0,R,0},R,z/R,52);
    tire(s,{0,small,-1350},small,z/small,26);
    for(int i:{-1,1}){
        V fork={i*91.f,R,0};
        s.tube(35,10,SILK,mint,[&](float u){return cubic(fork,V(i*97.f,1160,58),V(i*74.f,1604,15),V(i*29.f,1667,5),u);},[&](float u){return 19+7*u;});
        s.tube(30,10,SILK,mint,[&](float u){return cubic(V(i*84.f,small,-1350),V(i*92.f,544,-1345),V(i*79.f,852,-1192),V(0,1091,-994),u);},19);
        rod(s,{i*66.f,small,-1350},{i*111.f,small,-1350},32,bronze,METAL,13);
    }
    s.tube(42,14,SILK,mint,[&](float u){
        return cubic(V(0,1091,-994),V(0,1450,-711),V(0,1649,-352),V(0,1664,9),u);
    },[&](float u){return 28+12*u;});
    for(int i=0;i<3;i++){
        V p={0,1520+46.f*i,-419+30.f*i};
        rod(s,p,p+Y*45,11,bronze,METAL,9);
    }
    rod(s,{0,1590,-227},{0,1692,-227},27,bronze,METAL);
    rounded(s,{0,1664,-229},{101,46,169},.6f,leather,MATTE,32,15);
    rod(s,{0,1652,7},{0,1752,78},27,mint,SILK,19);
    for(int i=0;i<3;i++)rod(s,{0,1674.0f+43*i,14+14.f*i},{0,1694.f+43*i,20+14.f*i},39,gold,METAL,14);
    s.tube(44,11,METAL,nickel,[&](float u){
        float x=u*2-1;
        return V(x*351,1754+103*sq(x)-79*p4(x),79+301*sq(x));
    },18,Y);
    for(int i:{-1,1})rod(s,{i*331.f,1783,356},{i*357.f,1779,479},28,leather,MATTE,15);
    s.egg({-197,1825,174},{43,33,39},gold,METAL,16,9);
}
V jersey(float v){return (int(v*12)%2)?cherryRed:linen;}
void rider(Stage&s,float t){
    float phase=travel(t)/R;
    float crouch=window(36,56,80,98,t);
    float impact=g(t,104,8),pop=g(t,116,6);
    float turn=S(88,105,t)-S(123,141,t);
    V hips(13*sn(phase),1731+11*cs(phase*2)-27*crouch,-223-84*crouch);
    Frame trunk=pose(hips,-.087f-.643f*turn,.32f+.837f*crouch+.083f*impact-.23f*pop,.078f*sn(phase));
    for(int i:{-1,1}){
        float a=phase+(i>0?0.f:pi);
        V axle={i*116.f,R,0};
        V ball=axle+V(i*56.f,156*cs(a),156*sn(a));
        rod(s,{i*73.f,R,0},axle,32,bronze,METAL);
        rod(s,axle,ball-X*(i*49.f),19,nickel,METAL,12,13);
        rod(s,ball-X*(i*62.f),ball+X*(i*67.f),13,coal,METAL);
        box(s,ball,{68,12,47},leather,MATTE);
        Frame shoe=pose({},.067f*i,.11f*sn(a)-.028f,0);
        shoe.p=ball+Y*17-shoe.dir({0,0,108});
        boot(s,shoe,leather,.98f);
        V ankle=shoe({0,99,7}),hip=trunk({106.f*i,0,0});
        V knee=hinge(hip,ankle,V(.29f*i,.07f,1),513,492);
        V calf=unit(ankle-knee);
        s.tube(27,17,CLOTH,linen,[&](float u){return mix(knee,ankle,u)+Z*(13*sn(pi*u));},
            [&](float u){return cue(u,{{0,71},{.36f,75},{.63f,62},{1,41}});},X);
        for(int j=0;j<3;j++){
            V p=mix(knee,ankle,.19f+.093f*j)+Z*9;
            s.stick(p,p+calf*22,78,j==1?pumpkin:cherryRed,CLOTH,18);
        }
        // Buttoned plus fours balloon just above the knee.
        sweep(s,28,23,CLOTH,coal,[&](float u){return mix(hip,knee,u)+calf*(53*S(.83f,1,u));},[&](float u){
            float r=cue(u,{{0,111},{.36f,112},{.8f,103},{.91f,114},{.97f,82},{1,78}});
            return V(r*.89f,r);},X);
        s.egg(knee,{89,83,84},coal,CLOTH,19,13);
        V tab=knee+X*(89*i);
        s.egg(tab,{8,16,17},gold,METAL,10,7);
    }
    {
        Local body(s,trunk);
        s.egg({0,0,0},{186,104,134},coal,CLOTH,32,14);
        s.grid(58,84,CREAM,[&](float u,float v){
            float a=tau*u;
            float w=cue(v,{{0,158},{.14f,152},{.34f,161},{.61f,176},{.8f,197},{.89f,183},{.96f,139},{1,63}});
            float fold=.042f*sn(9*a+4*v)+.037f*sn(v*77+5*sn(a))*g(v,.19f,.19f);
            w*=1+fold;
            float h=v*514-19-31*sq(sn(a))*v;
            return Point({w*sn(a),h,w*.68f*cs(a)+11*sn(pi*v)},linen,u,v);
        },true);
        band(s,Y*38,X*175,Z*128,17,coal,MATTE,38);
        box(s,{0,33,129},{39,26,9},gold,METAL);
        band(s,Y*444,X*132,Z*108,21,pumpkin,HAIR);
        rod(s,Y*406,Y*596,47,actors::pale,FACE,21,51);
    }
    V skull=trunk({0,618,39});
    Frame look=pose(skull,-.13f-2.079f*turn+.09f*sn(phase),.12f*crouch-.09f*turn+.09f*sn(phase*2),.08f*cs(phase));
    actors::head(s,look,1.19f,mix(look({-86,57,1560}),V(poleX,2276,-1233),turn),t,0,.26f+.62f*S(118,137,t),.1f+.66f*pop,.61f*turn,g(t,63,2.1f)+g(t,111,1.6f),0);
    {
        Local hat(s,look);
        s.grid(40,15,HAIR,coal,269,143,[&](float u,float v){
            float a=(.5f+u)*pi,r=(90+6*sn(v*pi)+2*sn(a*22+3*v));
            return V(r*sn(a),-45+131*v+26*sq(sn(a)),(r+11)*cs(a)-9);});
        s.grid(52,17,CLOTH,wheat,1021,96,[&](float u,float v){
            float w=cue(v,{{0,117},{.18f,119},{.91f,111},{1,98}});
            return V(w*sn(tau*u),82+114*v,w*1.12f*cs(tau*u));},true);
        disk(s,Y*196,X*98,Z*109,wheat,CLOTH,50);
        s.grid(58,9,CLOTH,paleGold,1170,99,[&](float u,float v){
            float a=tau*u,w=94+83*v;
            return V(w*sn(a),87+9*sq(v)*cs(2*a),w*1.13f*cs(a));},true);
        band(s,Y*87,X*177,Z*199,6,bronze,MATTE,55);
        s.grid(38,1,HAIR,coal,784,34,[&](float u,float v){return V(121*sn(tau*u),93+37*v,136*cs(tau*u));},true);
        for(int i:{-1,1}){
            s.tube(27,10,HAIR,coal,[&](float u){
                return cubic(V(i*4,-42,106),V(i*41,-43,119),V(i*94,-75,113),V(i*91,-24,107),u);
            },[](float u){return (18-11*u)*sqrt(sat((1-u)*14));});
        }
    }
    for(int i:{-1,1}){
        V shoulder=trunk({163.f*i,401,-1});
        V grip(i*342.f,1782,409);
        V wrist=grip+V(i*28.f,64,-57);
        V elbow=hinge(shoulder,wrist,V(i*(.88f-.47f*crouch),-.66f-.54f*crouch,-.92f+.41f*crouch),338,305);
        sleeve(s,shoulder,elbow,wrist,77,cherryRed,CLOTH);
        for(int j=0;j<2;j++){
            V p=mix(shoulder,elbow,.19f+j*.28f);
            s.stick(p,p+unit(elbow-shoulder)*39,84-j*4,linen,CLOTH,24);
        }
        rod(s,wrist,grip,37,leather,CLOTH,14);
        clasp(s,pose(grip,pi*.5f,.04f,-.1f),leather,1.17f);
    }
    auto silk=[&](float u,float v){
        V root=trunk({-76,452,-53});
        float h=69*sn(.31f*t-8*u)+118*pop+65*turn;
        return root+V(-181*u+(v-.5f)*58*cs(u*6),u*(h-124)+(v-.5f)*73*sn(7*u+1),-391*u);
    };
    s.grid(48,5,HAIR,pumpkin,539,84,silk);
}
struct Gate{
    float t,load,jump,settle,bow,high,rotate,dent;
    bool rigid;
    Gate(Stage&s){
        t=s.t;rigid=s.control;
        load=S(73,93,t);jump=S(108,125,t);settle=S(124,142,t);
        // Accelerate into the stretched span, dwell at full compression, then roll the fabric over.
        float drive=(sq(pos(t-74))-sq(pos(t-96)))/44-(sq(pos(t-103))-sq(pos(t-108)))/10;
        bow=56*drive-2027*jump+329*settle;
        high=-24*load+931*S(106,117,t)-388*S(117,135,t)+79*g(t,139,4);
        rotate=2.78f*S(107,125,t)+.27f*g(t,127,5);
        dent=window(74,91,106,112,t);
    }
    float factor(float x)const{
        if(rigid)return 1;
        float width=archWidth-bend+(x<poleX?poleX:-poleX);
        return sq(sat(1-sq((x-poleX)/width)));
    }
    V axis(float x)const{
        float w=factor(x),r=rigid?0:91;
        return V(x,top+w*(high-r),w*bow);
    }
    float contact()const{return .218f+1.359f*S(73,92,t);}
    V tip()const{
        float x=poleX;
        V p=axis(x);
        float flat=rigid?0:dent*224;
        float a=contact();
        return p-V(0,sn(a),cs(a))*(pressure+finial-12-flat);
    }
    V point(float x,float angle)const{
        V p=axis(x);
        V tangent=unit(axis(x+1)-axis(x-1));
        V span=unit(cross(tangent,Y));
        V up=unit(cross(span,tangent));
        float a=angle+rotate*factor(x);
        V ray=span*cs(a)+up*sn(a);
        float radius=pressure;
        if(!rigid){
            float d=1-dot(ray,V(0,-sn(contact()),-cs(contact())));
            float pinch=g(x,poleX,624)*dent;
            float seam=abs(frac(x/338)-.5f)*2;
            float weld=pos(1-abs(frac(angle/tau*16)-.5f)*2);
            float air=1-.028f*p8(seam)-.011f*p8(weld)+.004f*sn(angle*22+x*.02f)*sn(x*.009f);
            radius=pressure*air-pinch*(224*g(d,0,.123f)-58*g(d,.276f,.14f));
            float crease=g(d,.32f,.28f)*pinch;
            radius+=10*crease*sn(32*angle+7*cs(x*.006f));
            radius+=12*sn(3*angle-.012f*x+.22f*t)*g(t,117,8);
        }
        return p+ray*radius;
    }
    void tubing(Stage&s){
        // Tubes keep their material coordinates as the load walks around the section.
        s.grid(96,218,STEEL,[&](float u,float v){
            float x=(v-.5f)*(archWidth-bend)*2;
            return Point(point(x,tau*u),linen,x,u);
        },true);
        for(int i:{-1,1}){
            V lower={i*archWidth,0,0};
            float h=top-bend;
            s.grid(59,83,SILK,[&](float u,float v){
                float a=tau*u;
                float r=pressure*(1+.013f*sn(9*a+.001f*v)-.027f*p8(1-abs(frac(v*5)-.5f)*2));
                return Point(lower+V(cs(a)*r,v*h,sn(a)*r),cherryRed,u,v);
            },true);
            for(int j=0;j<2;j++)band(s,lower+Y*(78+48*j),X*449,Z*449,28,coal,MATTE,46);
            V exit=axis(i*(archWidth-bend));
            band(s,exit,Y*427,Z*427,32,cherryRed,HAIR,59,11);
            V entry=lower+Y*h;
            auto curve=[&](float u){return cubic(entry,entry+Y*328,exit+X*(i*328),exit,u);};
            s.tube(39,56,HAIR,cherryRed,curve,[](float u){return pressure*(1-.027f*p8(cs(6*u*pi)));},Z);
            for(float u:{.01f,.09f,.78f,.96f}){
                V f=deriv(curve,u),r=unit(cross(f,Z));
                band(s,curve(u),r*450,unit(cross(f,r))*450,7,gold,MATTE,42);
            }
            for(float k:{-1.f,1.f}){
                V pin={i*3230.f,92,k*1780};
                V eye=lower+X*(i*314)+Y*1650+Z*(k*314);
                rod(s,pin,pin-Y*99,31,coal,METAL);
                s.egg(eye,{51,69,66},coal,MATTE,12,7);
                s.tube(20,7,CLOTH,linen,[&](float u){return mix(eye,pin,u)-Y*(38*sn(pi*u));},8);
            }
            V guy=point(i*1240,2.82f);
            V end={i*3230.f,92,-1780};
            s.tube(26,7,MATTE,coal,[&](float u){return mix(guy,end,u)-Y*((124+261*jump)*sn(u*pi));},9);
        }
    }
    void pennant(Stage&s){
        V root={poleX,1510,travel(t)+socketZ};
        V free=root+V(0,1018,-115);
        float caught=window(72.4f,74,106,111,t);
        float pulse=S(106,113,t)*expf(-pos(t-113)*.065f);
        float scull=sn((t-109)*.302f);
        free+=V(0,-33*pulse*sq(scull),253*pulse*scull);
        V pin=mix(free,tip(),caught)-Y*(147*window(106,108,108,111,t));
        float sag=sqrt(pos(sq(1025+76*window(74,88,106,111,t))-sq(len(pin-root))))*.406f;
        auto line=[&](float u){
            return mix(root,pin,u)+unit(cross(X,pin-root))*(sag*sn(pi*u));
        };
        s.tube(60,15,METAL,coal,line,23,X);
        rod(s,root,{0,1347,root.z+91},21,mint,METAL);
        rod(s,root,{0,1571,root.z+461},22,mint,METAL);
        for(float u:{.06f,.11f,.51f,.56f,.84f,.91f})s.egg(line(u),{29,26,28},gold,METAL,13,8);
        s.egg(pin,{finial,finial,finial},pumpkin,METAL,35,20);
        band(s,pin,Y*finial,Z*finial,5,oxblood,MATTE,36,7);
        band(s,pin-X*61,Y*57,Z*57,4,paleGold,METAL,36,7);
        auto flag=[&](float u,float v){
            V p=line(.405f+.404f*v);
            float wave=sn(.29f*t-8*u+.84f*v*(1-u));
            V q=line(.581f)+V(-119+66*wave,17+119*pulse+41*wave,-791);
            return mix(p,q,u)+V(56*wave*sn(pi*u),16*wave*sn(pi*u)-57*sn(pi*u),0);
        };
        s.grid(55,15,HAIR,pumpkin,787,384,flag);
        for(float w:{.035f,.965f})s.tube(55,7,HAIR,cherryRed,[&](float u){return flag(u,w);},10);
        for(int i=0;i<2;i++)s.tube(15,8,HAIR,oxblood,[&](float u){return flag(.096f+.15f*i+.043f*sn(pi*u),u);},11);
    }
};
void hotel(Stage&s,Frame f,float seed){
    Local k(s,f);
    V wall=mix(rgb(0xe0a276),rgb(0xffefd0),noise(seed));
    float high=5149+854*sn(seed*4);
    box(s,{0,high*.5f,-727},{1947,high*.5f,691},wall,ARCH);
    for(float y:{240.f,1670.f,1874.f,high-175,high})box(s,{0,y,26},{1974,41,119},linen,ARCH);
    for(int j=-1;j<=1;j++){
        V mid={j*1240.f,0,0};
        float height=(high-2260)/2;
        for(int h=0;h<2;h++){
            V p=mid+V(0,1960+(h+.5f)*height,52);
            box(s,p,{364,.401f*height,36},linen,ARCH);
            box(s,p+Z*42,{252,.356f*height,26},coal,ARCH);
            box(s,p+Z*89,{14,.35f*height,13},linen,ARCH);
            box(s,p+Z*89,{254,23,13},linen,ARCH);
            for(int i:{-1,1}){
                V shutter=p+V(i*387.f,0,69);
                box(s,shutter,{117,.36f*height,33},mint,ARCH);
                for(int n=-3;n<=3;n++)box(s,shutter+Y*(n*118)+Z*39,{105,8,15},mint*.69f,ARCH);
            }
        }
        box(s,mid+V(0,690,55),{466,685,75},dark,ARCH);
        s.egg(mid+V(0,1320,130),{465,269,15},dark,ARCH,16,9);
        s.grid(12,14,ARCH,[&](float u,float v){
            float a=v*pi*.49f;
            return Point(mid+V(1230*u-615,1260+356*cs(a),113+699*sn(a)),linen,12*u,v);
        });
        for(int j=0;j<12;j++)s.egg(mid+V(-565+102*j,1250,810),{56,85,22},j%2?mint:linen,ARCH,8,6);
    }
    float h=high+109;
    box(s,{0,h,-646},{2069,118,895},oxblood,ARCH);
    for(int i=0;i<2;i++)box(s,{-1106+1690.f*i,h+231,-643},{113,344,161},wall,ARCH);
}
void seaside(Stage&s){
    s.grid(168,4,GLASS,aqua,1,1,[&](float u,float v){
        return V(39000*sn(u*tau),-12000+44000*v,39000*cs(u*tau));},true);
    s.grid(102,76,WALL,linen,1,1,[&](float u,float v){return V(-14230+45230*u,-3,v*72000-30600);});
    for(int i:{-1,1}){
        s.grid(48,1,WALL,linen,1,1,[&](float u,float v){return V(i*(3400+833*v),12,62000*u-21100);});
        for(int j=-22;j<41;j++){
            V p={i*3770.f,0,j*960.f};
            if(i<0&&p.z>=-3400)continue;
            box(s,p+Y*401,{34,401,46},coal,ARCH);
            s.egg(p+Y*841,{64,61,61},gold,METAL,9,6);
            for(float h:{120.f,691.f})box(s,p+V(0,h,-481),{35,25,481},dark,ARCH);
            if(j%6||j==0||j==6||j==12)continue;
            rod(s,p,p+Y*2695,33,mint,METAL,11);
            s.egg(p+Y*2802,{141,169,141},linen,CREAM,13,9);
            rod(s,p+Y*2880,p+Y*3060,168,coal,METAL,13,23);
        }
    }
    for(int i=-4;i<=3;i++){
        hotel(s,pose({-10080,0,i*3898.f},pi*.5f),i+4);
        if(i<1)hotel(s,pose({7950,0,(i-2)*3898.f},-pi*.5f),i+11);
    }
    for(int j=-3;j<=3;j++)hotel(s,pose({j*3898.f,0,-17988},0),j+24);
    // Canvas course bunting on a sagging cable, clear of the gate and the masts.
    for(int i=-3;i<3;i++){
        V p={i*4200.f,0,-6376.f+604*i};
        auto cable=[&](float u){return p+V(4265*u,4290-681*sn(pi*u),614*u);};
        s.tube(28,6,ARCH,coal,cable,9,Y);
        if(i)rod(s,p,p+Y*4340,33,dark,METAL,11);
        for(int n=0;n<8;n++){
            V c=n%3==1?pumpkin:n%3?cherryRed:aqua;
            s.grid(7,6,HAIR,c,450,514,[&](float u,float v){
                float along=(n+.5f+(u-.5f)*.94f*(1-v))/8.f;
                return cable(along)+V(68*sn(s.t*.17f+n)*v,-408*v,116*v*sn(.17f*s.t+n+3*v));});
        }
    }
    // Bulky cumulus tops sit well beyond the boats and the headland.
    for(int j=0;j<12;j++){
        V centre={28113+2400*sn(j*2.f),2558+6146*noise(j),-27000+4293.f*j};
        for(int i=-3;i<=3;i++){
            float r=1026+793*noise(j,i);
            V at=centre+V(436*randpm(i,j),224*randpm(j,i)-128*abs(i),1202.f*i);
            s.egg(at,V(r,r*(.68f-.14f*abs(i)),1.06f*r),linen,EMBER,16,8);
        }
    }
    for(int j=-6;j<7;j++){
        float z=1700+4211*j;
        V p={11800+2413*sn(j),-230,z};
        rod(s,p,p+Y*3320,24,coal,METAL);
        for(int i:{-1,1}){
            s.grid(9,9,HAIR,i>0?linen:cherryRed,1200,2470,[&](float u,float v){
                return p+V(-163*sn(u*pi)*sn(v*pi),731+2284*v,i*(83+1274*u*(1-v)));});
        }
        s.egg(p+Y*289,{716,296,1793},linen,MATTE,19,10);
    }
}
void run(Stage&s){
    float t=s.t,z=travel(t),zoom=S(0,81,t),back=S(86,142,t);
    V focus={0,1321+189*zoom+169*back,z*(1-.71f*back)+423*g(t,46,17)};
    float side=S(17,0,t),near=S(27,0,t);
    V eye={-1381-2475*zoom-1944*back-1490*side,1157+706*zoom-491*back,z*(1-.62f*back)+4680+1203*zoom+423*back-1160*near};
    float lean=window(44,81,101,132,t);
    eye+=V(-1570,-257,-1770)*lean;
    focus+=V(-264,41,-157)*lean;
    float profile=window(83,111,113,141,t);
    eye+=V(-1221,236,-1900)*profile;
    focus+=V(128,176,221)*profile;
    // Cut inside the gate before contact. The opposite upright passes behind the
    // flag as the cyclist clears the arch. Return wide once daylight opens under the tip.
    bool insert=t>=68&&t<111;
    if(insert){
        float start=S(68,104,t);
        focus=V(-212,2027+24*start,z-658-279*start);
        eye=V(-1733,1480+491*start,z-697-1219*start);
    }
    float distance=len(eye-focus);
    s.cam=View(s.W,s.H,eye,focus,insert?.546f+.088f*S(68,107,t):.927f+.048f*zoom-.11f*back-.113f*near-.07f*g(t,13,7),{insert?.012f:.059f*sn(.049f*t),1,0});
    s.def=rgb(0x80d8ee);
    Set k{s};k.lamp(7230,focus+V(5447,10284,3287),focus,1.11f,1510);
    k.sky={.63f,.85f,1.03f};k.bounce={.78f,.56f,.43f};k.kicker={1.16f,1.06f,.83f};k.hot={1.17f,.96f,.81f};k.power=.86f;
    seaside(s);
    Gate gate{s};
    gate.tubing(s);
    {
        Local cycle(s,pose({0,0,z}));
        machine(s,t);rider(s,t);
    }
    gate.pennant(s);
    k.finish([&](Surface q,float vis,float ao,int x,int y){
        V p=q.p;
        float dist=len(p-eye);
        if(q.mat==GLASS){
            V c=mix(rgb(0xf6f5db),rgb(0x53c6ee),S(.021f,.37f,-q.view.y));
            float vapor=marble(.00035f*p.x+.0004f*p.z,p.y*.0013f);
            return mix(c,linen,.31f*S(.23f,.59f,vapor));
        }
        if(q.mat==EMBER)return mix(rgb(0xdedbca),rgb(0xfffef4),S(-.9f,.38f,q.n.y));
        if(q.mat==WALL){
            float car=rad(p.x,p.z-z);
            if(p.x>4200){
                return mix(rgb(0x0d8ea8),rgb(0x8edbdf),.54f+.43f*ns(.022f*p.x,.001f*p.z));
            }
            float sand=ns(p.x*.014f,p.z*.013f);
            V c=rgb(0xe0b992)*(1+.039f*sand+.031f*ns(p.x*.095f,p.z*.085f)+.017f*ns(p.x*.005f,p.z*.001f));
            c+=V(8,13,19)*g(abs(p.x),1078,303);
            if(abs(abs(p.x)-2815)<48)c=linen;
            if(abs(p.z)<311&&abs(p.x)<2310)c=(int(floorf(p.x/311))+int(floorf(p.z/311)))%2?coal:linen;
            if(abs(p.x)>3330)c=linen*.84f;
            float contact=g(car,0,186)+g(rad(p.x,p.z-z+1350),0,131);
            c*=1-.62f*contact-.31f*g(rad(abs(p.x)-archWidth,p.z),0,631);
            return c*mix(V(.55f,.56f,.65f),V(1.07f,1.024f,.99f),vis);
        }
        V base=q.c;
        if(q.mat==STEEL){
            float u=(q.u+169)/338,v=q.v*8;
            bool flag=(int(floorf(u))+int(floorf(v)))%2;
            base=flag?coal:linen;
            if(abs(q.u)>1521)base=cherryRed;
            if(abs(abs(q.u)-1548)<14)base=gold;
            float fold=1-.071f*p8(abs(frac(u)-.5f)*2);
            base*=fold;
        }
        if(q.mat==SILK&&q.c.x>201){
            if(window(.169f,.177f,.266f,.274f,q.v)>0)base=linen;
            if(window(.295f,.299f,.343f,.357f,q.v)>0)base=pumpkin;
            if(window(.768f,.773f,.823f,.837f,q.v)>0)base=linen;
        }
        if(q.mat==CREAM&&q.u<1&&q.v<1)base=jersey(q.v);
        if(q.mat==ARCH&&q.v<1&&q.u<12)base=int(q.u)%2?mint:linen;
        float gloss=(q.mat==STEEL||q.mat==SILK)?.32f:q.mat==METAL?.53f:.094f;
        float wet=q.mat==STEEL||q.mat==SILK?.20f:q.mat==METAL?.41f:.011f;
        V c=k.shade(q,base,vis,ao,gloss,wet,.19f);
        float atmosphere=S(6900,22900,dist)*.72f;
        return mix(c,rgb(0xd3ede6),atmosphere);
    });
    k.lens(distance*(insert?1:1-.155f*back),distance*(insert?.39f:.29f),9,.023f,.076f);
}
}
