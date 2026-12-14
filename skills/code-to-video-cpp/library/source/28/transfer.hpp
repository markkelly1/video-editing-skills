#pragma once
#include "tailor.hpp"
namespace tusk{
using namespace tailor;
constexpr V inkblue=rgb(0x124472),grey=rgb(0x478da5),dark=rgb(0x152147),rose=rgb(0xbc1843),scarlet=rgb(0xc62223),
          ochre=rgb(0xf7ad32),paper=rgb(0xffe4ad),velvet=rgb(0x8b102c),pink=rgb(0xdd7a77),teal=rgb(0x1a8986);
struct Elephant{
 Stage& s;
 float t,wake,leave,touch,breath,turnHead;
 V head;
 Frame f;
 V station[7];
 Elephant(Stage& s,float t):s(s),t(t),wake(S(22,39,t)),leave(S(34,82,t)),touch(S(86,129,t)),breath(sn(t*.204f)),turnHead(S(57,94,t)){
    head={-24-299*leave+48*touch,57+5*breath+24*wake-28*g(t,61,9)-8*touch,-21-123*leave+37*touch};
    f=pose(head,-.048f+.51f*turnHead,.11f-.25f*wake+.24f*g(t,61,11)+.07f*leave,.01f+.078f*sn(.19f*t)*leave);
    station[0]=f(-3,24,41);
    station[1]=f(36-32*leave,-15,143);
    station[2]=mix(mix(V(91,-111,168),V(-237,-88,71),leave),V(-122,-61,156),touch);
    station[3]=mix(mix(V(98,-188,245),V(-209,-161,143),leave),V(-75,-137,226),touch);
    station[4]=mix(mix(V(97,-157,327),V(-240,-144,239),leave),V(11,-152,276),touch);
    station[5]=mix(mix(V(101,-103,342),V(-274,-82,219),leave),V(73,-127,298),touch);
    station[6]=mix(mix(V(99,-88,301),V(-239,-79,164),leave),V(111+13*g(t,130,5),-89,302),touch);
    for(int i=2;i<=6;i++){
        float q=window(43,67,91,128,t)*i/6.f;
        station[i]+=V(18*sn(t*.13f-i*.34f),28*cs(t*.13f-i*.34f),36*sn(t*.11f-i*.39f))*q;
    }
 }
 void trunk(){
    auto point=[&](int i){
        if(i<0)return station[0]*2-station[1];
        if(i>6)return station[6]*2-station[5];
        return station[i];
    };
    auto knot=[&](float v){
        float p=v*6;int i=min(5,int(p));
        V a=spline(point(i-1),point(i),point(i+1),point(i+2),p-i);
        float r=section(v,{{0,48},{.091f,61},{.18f,52},{.31f,40},{.62f,30},{.84f,22},{.943f,21},{.97f,26},{1,21}});
        return Strip{a,r};
    };
    const int n=168;
    V tangent[n+1],radial[n+1],side[n+1];V carry=X;
    for(int i=0;i<=n;i++){
        V axis=unit(knot(min(1.f,(i+1.f)/n)).p-knot(max(0.f,(i-1.f)/n)).p);
        tangent[i]=axis;side[i]=unit(cross(axis,carry));carry=radial[i]=unit(cross(side[i],axis));
    }
    auto surface=[&](float u,float v){
        float a=u*tau,groove=38*v+.184f*cs(a*2-v*26);
        int i=int(v*n+.5f);
        auto k=knot(v);
        float furrow=1.34f*sn(tau*groove)*sn(v*pi)+.78f*sn(7*a+.52f*v);
        V p=k.p+(radial[i]*cs(a)+side[i]*sn(a))*(k.r+furrow);
        return Point(p,mix(grey,inkblue,.18f+.35f*cs(a)*cs(a)),a*31,groove);
    };
    s.grid(40,n,SKIN,surface,true);
    V end=station[6],axis=tangent[n],across=radial[n],depth=side[n];
    s.grid(39,7,SKIN,[&](float u,float v){
        float a=u*tau;
        V p=end+(across*cs(a)+depth*sn(a))*21*v+axis*(2+3*sn(pi*v));
        return Point(p,mix(pink,grey,S(.4f,1,v)),u*143,v*9);
    },true);
    for(float d:{-1.f,1.f})s.egg(end+across*(8*d)+axis*5,{5,3,9},dark,MATTE,16,8,Frame{{},across,axis,depth});
    for(int j=1;j<25;j++){
        float v=.12f+.029f*j;
        lace(s,18,LINE,inkblue*.82f,[&](float u){
            float q=.37f+.34f*u+.19f*sn(j*.22f);
            return surface(q,v+.004f*sn(8*u+13*v)).p+unit(surface(q,v).p-knot(v).p)*.34f;
        },.86f,5);
    }
 }
 void ear(float d){
    float flap=sn(t*.143f)*.37f+g(t,41,8)*.6f;
    auto form=[&](float a,float v){
        float edge=1+.048f*sn(5*a)+.026f*sn(11*a+3)+.014f*sn(17*a);
        float w=v*edge;
        float y=12+w*(121*sn(a)+15*cs(a)),z=(d>0?-117:-41)+w*(129+28*sn(a))*cs(a);
        float x=d>0?104:282+19*flap;
        float fwd=(d>0?9:26)+9*sn(3*a)+12*sn(5*a+t*.057f);
        x-=d<0?45*g(a,0,.71f)*v+45*g(a,tau,.71f)*v:0;
        if(d<0)x+=31*S(-18,-83,y)*S(23,-97,z);
        x+=v*v*fwd-14*sn(pi*v)+(d>0?33:-83)*cs(a)*v+13*g(v,.92f,.11f);
        return V(x*d,y,z);
    };
    s.grid(93,25,LEAF,[&](float u,float v){
        float a=u*tau;
        V c=mix(mix(inkblue,pink,.61f),grey,S(.63f,.93f,v));
        return Point(form(a,v),c,67*a,v*7);
    },true);
    s.tube(95,6,LEAF,grey,[&](float u){return form(u*tau,.973f);},6.18f,X);
    for(int j=0;j<19;j++){
        float a=tau*j/19.f;
        lace(s,19,LINE,j%3?inkblue:grey,[&](float u){
            float v=.13f+(.61f+.17f*sn(1.1f*j))*u;
            return form(a+.13f*sn(pi*u),v)+X*(d*.6f);
        },j%3?1.18f:2.87f,5);
    }
 }
 void eye(float d){
    float amount=wake*(1-.99f*g(t,52,2.51f))*(1-.97f*g(t,113,2.43f));
    Frame e=pose({107*d,19,85},d*.881f,.13f,.04f);
    Local local(s,e);
    s.egg({0,0,-2},{42,36,15},grey,FACE,31,17);
    auto eyePoint=[&](float u,float v){
        float h=powf(pos(sn(pi*u)),.8f),x=(u-.5f)*55;
        float y=3-10*h+(27*v-8)*h*amount+3*d*(2*u-1);
        return V(x,y,11+9*pos(1-sq(x/27.5f))-.0091f*sq(y));
    };
    if(amount>.011f){
        V centre=eyePoint(.5f,.51f);
        V gaze=centre+V(5-6*wake+10*turnHead,2-7*touch);
        s.grid(41,17,EYE,[&](float u,float v){
            V p=eyePoint(u,v);float r=len(V(p.x-gaze.x,p.y-gaze.y));
            V c=r<9?dark:r<12?ochre:paper;
            return Point(p,c,p.x,p.y);
        });
        if(amount>.64f)s.egg(gaze+V(-3,2,2),{2.52f,2.45f,1.61f},paper,GLINT,11,6);
    }
    for(float j:{-1.f,1.f}){
        auto ridge=[&](float u,float v){
            float h=pos(sn(pi*u)),x=(u-.5f)*56;
            V rim=eyePoint(u,j>0?1:0);
            V end=V(x,3+27*j*h,6-h);
            return mix(rim,end,v)+Z*(7*sn(v*pi)*h+.58f);
        };
        s.grid(33,7,FACE,j>0?grey:inkblue,61,17,ridge);
        lace(s,26,LINE,dark,[&](float u){return ridge(u,0)+Z*1.3f;},j>0?3.09f:1.54f,5);
    }
    lace(s,24,LINE,inkblue,[&](float u){return V((u-.5f)*68,26+10*sn(u*pi)+4*cs(pi*u),8-5*sq(2*u-1));},4.8f,7);
    for(int j=0;j<4;j++)lace(s,13,LINE,inkblue*.76f,[&](float v){
       return V(d*(24+24*v),-7-4*j+(7-7*j)*v,12-16*v);
    },1.13f,5);
 }
 void headshape(){
    Local l(s,f);
    s.grid(96,68,SKIN,[&](float u,float v){
        float a=tau*u,q=(v-.5f)*pi;
        float c=cs(q),x=sn(a)*137*c,y=sn(q)*154,z=cs(a)*141*c;
        float crease=.12f*g(y,-64,54)+.08f*g(y,45,37);
        x*=1-crease+.13f*g(y,-19,36);
        y-=17*g(x,0,28)*S(78,138,y);
        z+=21*g(abs(x),74,39)*g(y,44,37)+27*g(y,-71,42)-22*g(abs(x),86,38)*g(y,22,41)+12*g(y,117,51);
        return Point({x,y,z},mix(grey,inkblue,.28f*S(-37,-144,y)),a*131,12*v);
    },true);
    for(float d:{1.f,-1.f}){
        ear(d);eye(d);
        strip(s,39,14,paper,CREAM,X,.91f,[&](float u){
            return Strip{cubic(V(d*77,-57,73),V(d*112,-91,134),V(d*(d>0?121:93),-135,213),V(d*(d>0?136:73),-69,d>0?229:247),u),23*powf(pos(1-u),.74f)};
        });
        for(int i=0;i<7;i++)lace(s,13,LINE,i%2?inkblue:grey*.72f,[&](float u){
            float a=(.6f+u*.86f);
            return V(d*(78+8*sn(a*2)),73+3*i-41*u,104-14*u-5*i);
        },1.42f);
    }
    // Woollen browband with brass coins and a hanging knot.
    auto band=[&](float a){
        return V(126*sn(a),83+12*sq(sn(a)),142*cs(a));
    };
    s.tube(63,9,CLOTH,rose,[&](float u){return band(tau*u);},12.f);
    for(int j=0;j<19;j++){
        float a=(j-9)*.169f;
        V p=band(a),dir(sn(a),0,cs(a));
        s.egg(p+dir*11,{7,10,3},ochre,GOLD,11,7,pose({},a));
        if(j%4==1){
            V q=p+dir*16-Y*19;
            s.stick(p,q,2.4f,ochre,GOLD,6);
            s.egg(q,{5,7,5},paper,CREAM,8,6);
        }
    }
    s.egg({0,0,-83},{125,122,108},inkblue,FACE,19,13);
 }
 void body(){
    auto skin=[&](float u,float v){
        float a=tau*u,q=(v-.51f)*pi;
        float r=cs(q);
        return head+V(204*sn(a)*r-243-45*v,-207+307*sn(q),463*cs(a)*r-559);
    };
    s.grid(57,39,SKIN,inkblue,722,52,skin,true);
    s.egg(head+V(-84,-76,-137),{162,181,166},inkblue,FACE,32,26);
    s.egg(head+V(-122,-196,-238),{147,198,157},inkblue,FACE,32,26);
    for(float d:{1.f,-1.f}){
        float progress=S(d>0?40:31,d>0?80:70,t);
        V p=head+V(97*d-61,-137,-121);
        p.x+=114*(leave-progress);
        p.y+=27*sn(pi*progress);
        turn(s,p,{{-397,78},{-242,64},{-144,67},{-79,74},{-37,71},{0,79},{24,81},{55,70},{77,47},{96,20},{99,0}},inkblue,FACE,27);
        for(int j=0;j<3;j++)ring(s,p-Y*(132+11*j),Y,69,5,j==1?rose:ochre,j==1?CLOTH:GOLD);
    }
    auto drape=[&](float u,float v){
        float a=(u-.5f)*3.43f,p=(1-v)*(.53f+.083f*sn(u*31))*pi;
        return head+V(251*sn(a)*cs(p)-238,274*sn(p)-94,299*cs(a)*cs(p)-512);
    };
    s.grid(92,34,CLOTH,rose,672,324,drape);
    s.tube(88,7,GOLD,ochre,[&](float u){return drape(u,1);},8.2f);
 }
 void draw(bool full=true){if(full)body();headshape();trunk();}
};
struct Wet{
    float x=-100,amount=0;
    V colour{};
    Wet operator+(Wet c)const{return {x+c.x,amount+c.amount,colour+c.colour};}
    Wet operator-(Wet c)const{return {x-c.x,amount-c.amount,colour-c.colour};}
    Wet operator*(float v)const{return {x*v,amount*v,colour*v};}
};
struct Plate{
    // A side projection of the original animal at maximum pressure. Bake just
    // its reach, loading and ink into material coordinates on the pleats.
    static constexpr int n=784;
    vector<Wet> impression;
    Plate(){
        Stage press(n,n,1,17,'a');
        press.cam=View(n,n,{131072,0,28},{0,0,28},131072.f/784.f);
        Elephant(press,17).draw(false);
        press.raster<false>();
        impression.resize(n*n);
        for(int i=0;i<n*n;i++){
            if(press.hits[i].t<0)continue;
            auto a=press.surface(press.hits[i]);V p=a.p;
            float w=.48f+.52f*S(-3,128,p.x),front=pos(a.n.x),detail=a.mat==LINE?.14f:1;
            float ink=w*(.32f+.71f*front)*detail;
            V c=mix(rgb(0xf5ac47),paper,.17f+.79f*front);
            if(a.mat==LEAF){ink*=.74f;c=mix(ochre,paper,.49f*front);}
            if(a.mat==GOLD||a.mat==CREAM){ink=max(.92f,ink);c=paper;}
            if(a.mat==CLOTH)c=ochre;
            if(a.mat==SKIN)ink*=.94f+.13f*sn(a.v*tau+a.u*.014f);
            if(a.mat==FACE){c=mix(c,paper,.86f);ink=max(.77f,ink);}
            impression[i]={p.x,ink,c};
        }
    }
    Wet sample(float z,float y)const{
        float a=(n-1)*.5f+28-z,b=(n-1)*.5f-y;
        if(a<0||a>=n-1||b<0||b>=n-1)return {};
        int i=int(a)+int(b)*n;
        return mix(mix(impression[i],impression[i+1],frac(a)),mix(impression[i+n],impression[i+n+1],frac(a)),frac(b));
    }
};
struct Drape{
    Stage& s;
    const Plate& plate;
    float t,away;
    Drape(Stage&s,const Plate&p):s(s),plate(p),t(s.t),away(S(34,82,t)){}
    V cloth(float z,float y){
        float pull=1-S(38,54,t),q=sn(z*.045f+.001f*y+.006f*t);
        float rumple=17*q+2.5f*sn(z*.105f+y*.006f)+8*sn(z*.024f-y*.0021f);
        float release=sn(.239f*(t-47)-z*.017f)*window(36,47,54,101,t);
        float depth=91+rumple+release*22;
        float px=0,w=0;
        if(pull>0){
            for(int i=-2;i<=2;i++)for(int j=-2;j<=2;j++){
                auto q=plate.sample(z+5*j,y+5*i);
                float k=1/(1+float(i*i+j*j));
                px+=k*pos(q.x-depth+17);w+=k;
            }
        }
        float touch=S(120,129,t)*g(z,302,79)*g(y,-89,64);
        return V(depth+pull*(px/max(.001f,w)+23*g(z,180,71)*g(y,-47,83))+touch*(14+8*g(t,130,5)),y+4*release,z+3*release);
    }
    void rig(){
        s.grid(451,128,PRINT,[&](float u,float v){
            float z=2130*u-1451,y=(v-.5f)*832;
            return Point(cloth(z,y),scarlet,z,y);
        });
        for(float h:{-262.f,251.f}){
            s.tube(395,7,GOLD,ochre,[&](float u){return cloth(-821+1589*u,h)-X*15;},7);
            s.tube(395,7,GOLD,paper,[&](float u){return cloth(-821+1589*u,h+12)-X*13;},1.78f);
        }
        for(int j=0;j<25;j++){
            float z=-987+68*j;
            s.tube(31,7,GOLD,ochre,[&](float u){
                return cloth(z+68*u,253-25*sn(pi*u))-X*15;
            },3.7f);
            V p=cloth(z,234)-X*19;
            s.egg(p,{8,10,8},ochre,GOLD,10,7);
            s.egg(p-Y*12,{4,5,4},paper,CREAM,9,5);
        }
        box(s,{0,-330,-330},{1284,41,1370},rgb(0xce792b),PLANK);
    }
    V colour(Surface a){
        auto [p,n,c,v,u,w,m]=a;
        if(m==GLINT)return c;
        V L=unit(s.light.f.p-p);
        float k=pos(dot(n,L)),edge=1-pos(dot(n,v));
        float shadow=s.pcf(p,n,.91f,1.91f);
        if(m==FACE){u*=.28f;w*=.17f;}
        float broad=wash(u*.078f,.17f*w),dry=wash(u*.58f,w*.99f);
        float streak=wash(.19f*u,1.4f*w+.72f*sn(.084f*u));
        float loaded=clamp(.53f+.36f*broad+.18f*dry+.27f*streak,0.f,1.f);
        float tone=(.27f+.73f*k)*(.43f+.57f*shadow)+.08f*loaded;
        tone= .63f*tone+.26f*S(.48f,.59f,tone)+.14f*S(.79f,.87f,tone);
        if(m==PRINT){
            V base=mix(velvet,scarlet,.51f+.39f*sn(.058f*u+.002f*w));
            base=mix(base,rose,.51f*(1-tone));
            float amount=(.37f+.69f*tone);
            V out=base*amount+V(26,4,3)*broad+V(15,7,4)*dry;
            if(!s.control && t>24){
                Wet q=plate.sample(u+.86f*streak,w+.73f*broad);
                float eta=S(.073f,.33f,q.amount);
                float density=eta*sat((q.amount-.17f+loaded*.56f)*1.21f);
                float grit=S(.13f,.48f,loaded+.41f*q.amount);
                out=mix(out,q.colour*(.73f+.28f*tone+.066f*dry),S(24,38,t)*density*grit);
                out+=V(29,14,9)*streak*eta*S(24,38,t);
            }
            return out;
        }
        if(m==SKIN||m==LEAF){
            float line=cs(w*tau+sn(u*.031f));
            c=mix(c,inkblue,.27f*S(.51f,.92f,line));
        }
        if(m==CLOTH){
            c=mix(c,ochre,S(.89f,.98f,abs(sn(.08f*u)*sn(.097f*w))));
        }
        if(m==GOLD){
            c=mix(ochre,paper,S(.78f,.91f,k));
        }
        if(m==PLANK)c=mix(rgb(0x782234),ochre,S(.31f,.33f,ridge(p.x*.0065f)));
        V first=mix(dark,c,.36f+.62f*tone);
        if(m==LINE||m==MATTE||m==EYE)first=c*(.83f+.17f*tone);
        if(m==CREAM||m==GOLD)first=c*(.62f+.44f*tone);
        first+=V(63,51,37)*S(.75f,.98f,tone+loaded*.19f)*loaded;
        first=mix(first,dark,.81f*S(.67f,.99f,edge));
        float drag=S(.74f,.99f,loaded)*S(.28f,.94f,tone);
        return mix(first,paper,.29f*drag)+V(14,10,7)*(dry+.77f*streak);
    }
    void build(){
        s.cam=View(s.W,s.H,{-822-370*away,161-48*away,1149-64*away},{-29-29*away,-5-16*away,49},1.443f+.145f*away);
        s.shadows(1112,{-517,713,539},{-27,23,39},1.02f);
        s.def=velvet;
        s.grid(74,6,CLOTH,velvet,733,441,[&](float u,float v){
            return V(-1417+1824*u,-411+982*v,-712+33*sn(u*57));
        });
        Elephant(s,t).draw();rig();
        s.proof([&](Surface a,int,int){return colour(a);});
        grade(s,.091f,.41f,8.7f,.21f,.79f);
    }
};
void run(Stage&s){static Plate p;Drape d(s,p);d.build();}
}
