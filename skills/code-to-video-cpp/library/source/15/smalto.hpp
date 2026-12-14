#pragma once
#include "player.hpp"
namespace smalto{
constexpr V gold=rgb(0xeeb953),darkgold=rgb(0xbf713d),jade=rgb(0x08766f),plum=rgb(0x71264e),pale=rgb(0xf8dfae);
constexpr V wick(93,-55,170);
struct Scene{
    Stage& s;float t,bend,lit,wind;V lamp;
    Scene(Stage& stage):s(stage),t(s.t){
        wind=window(40,50,60,74,t);bend=window(45,52,59,64,t);
        lit=(1-S(51,58,t)+S(95,100,t))*(1+.047f*sn(t*.81f)+.04f*cs(t*.31f));
        lamp=wick+V(3*sn(t*.32f)+bend*22,16*lit*(1-bend*.61f),bend*5);
    }
    void rosette(V p,float r,int petals,V a,V b,Frame basis={}){
        Local l(s,Frame(p,basis.x,basis.y,basis.z));
        s.grid(petals*9,9,METAL,[&](float u,float v){
            float t=tau*u,arr=.5f+.5f*cs(petals*t),rad=r*(.76f+.24f*arr)*v;
            return Point(V(sn(t)*rad,cs(t)*rad,r*(.12f+.28f*arr)*sn(pi*v)),mix(b,a,arr),u*tau*r,v*r);
        },true);
        s.egg({0,0,r*.22f},{r*.34f,r*.34f,r*.22f},pale,GEM,12,8);
    }
    void set(){
        // A gilded apse with staggered jambs and a turquoise star vault.
        s.grid(1,1,WALL,rgb(0x1d3543),1024,768,[&](float u,float v){return V((u-.5f)*1024,(v-.5f)*768,-441);});
        for(int k=0;k<3;k++){
            float r=212+38*k;
            s.grid(100,10,ARCH,[&](float u,float v){
                float a=tau*u,d=r+38*v;V p(-136+cs(a)*d,1+sn(a)*d,-337+k*17+sn(v*pi)*8);
                V shade=(v<.16f||v>.84f)?gold:(k==0?rgb(0x822740):k==1?rgb(0x163447):gold*.58f);
                return Point(p,shade,a*r,38*v);
            },true);
            for(int i=0;i<36;i++){
                float a=tau*(i+(k%2)*.5f)/36,d=r+19;
                V p(-136+cs(a)*d,1+sn(a)*d,-322+k*17);
                if(p.y>255||p.y<-240)continue;
                s.egg(p,{9,9,6},k==1?jade:gold,ARCH,9,6);
            }
        }
        for(int j=0;j<2;j++){
            float x=221+107*j;
            s.grid(27,5,ARCH,[&](float u,float v){
                float a=tau*u;V p(x+32*sn(a),600*v-320,-365+36*cs(a));
                return Point(p,(int(u*27)%4==0)?darkgold:rgb(0x714430),u*212,v*600);
            },true);
            for(int i=0;i<9;i++){
                float y=65*i-240;
                rosette({x,y,-322},19,7,gold,plum);
            }
        }
        for(int i=0;i<70;i++){
            V p(147+245*noise(i,12),440*noise(i,73)-221,-425);
            float r=4+9*noise(i,41);
            s.egg(p,{r,r*1.06f,r},gold*(.5f+.55f*noise(i,627)),ARCH,8,6);
        }
    }
    void hair(Player& a){
        V silver=rgb(0xc0b993),mid=rgb(0x74647a);
        Local h(s,a.skull);
        s.egg({-3,54,-17},{82,71,82},mid,HAIR,40,22);
        s.egg({-4,14,-41},{75,78,54},mid,HAIR,34,18);
        for(float d:{-1.f,1.f}){
            for(int k=0;k<4;k++){
                float y=48-13*k,x=(64+3*k)*d;
                s.egg({x,y,-22.f-3*k},{20,26,29},mid,HAIR,21,13);
                s.tube(46,9,HAIR,mix(mid,silver,.65f),[&](float u){
                    float p=u*2.1f*tau,r=20-16*u;return V(x+d*(5+r*sn(p)),y+14+r*cs(p),16+u*9-4*k);
                },[&](float u){return 6.f-3*u;});
            }
            for(int k=0;k<10;k++){
                float u=k/9.f,a=(u*.46f+.005f)*pi;
                V first(d*72*sn(a),66-34*sq(u)+8*sn(pi*u),65*cs(a));
                V end(d*66*sn(a+.35f),103-45*sq(u),-28);
                s.tube(29,10,HAIR,mix(mid,silver,.38f+.38f*noise(k,22)),[&](float t){
                    return cubic(first,first+V(-d*11,36,16),end+V(d*19,30,13),end,t);
                },[&](float v){return 7.9f+3.1f*sn(pi*v);});
                s.tube(23,6,METAL,mix(gold,pale,.48f),[&](float t){
                    return cubic(first,first+V(-d*11,36,16),end+V(d*19,30,13),end,t)+V(-d*2,7*sn(pi*t),8*cs(pi*.7f*t));
                },1.02f);
            }
        }
        // Articulated circlet set just over the dressed hair.
        s.grid(140,14,METAL,[&](float u,float v){
            float a=tau*u;float lift=powf(.5f+.5f*cs(13*a),2.3f);
            float r=89+v*2.3f,y=81-14*sq(sn(a))+v*(12+23*lift);
            return Point({sn(a)*r,y,cs(a)*86-2},v<.19f?darkgold:gold,a*90,y);
        },true);
        for(int i=0;i<13;i++){
            float a=tau*i/13;V p(92*sn(a),102-14*sq(sn(a)),88*cs(a)-2);
            s.egg(p,{6,9,6},i==0?rgb(0xe53536):jade,GEM,14,9);
            s.egg(p+Y*15,{4.5f,4.5f,4.5f},pale,GEM,13,8);
        }
        for(int i=0;i<65;i++){
            float a=tau*i/65;
            s.egg({92*sn(a),82-14*sq(sn(a)),88*cs(a)-2},{2.9f,3.2f,2.9f},pale,GEM,8,6);
        }
        s.egg(a.front(-43,-26,1.15f),{2.25f,2.1f,1.1f},a.brow,LASH,10,7);
    }
    void dame(){
        float drive=cue(t,{{0,0},{13,.105},{33,-.22},{49,1},{57,1.07},{79,-.14},{94,-.13},{102,.015},{112,-.5},{130,-.13},{143,.08}});
        float up=cue(t,{{0,0},{22,-5},{34,7},{49,-13},{58,-13},{75,4},{90,8},{105,2},{113,15},{136,-1},{143,-3}});
        float lean=cue(t,{{0,-.20},{13,.07},{23,.17},{35,.14},{48,.31},{57,.31},{74,-.14},{93,-.23},{102,.04},{113,-.11},{134,.24},{143,.29}});
        float yaw=cue(t,{{0,.19},{10,.22},{25,.58},{36,.68},{47,.85},{58,.85},{75,.38},{95,.21},{102,.32},{111,.78},{124,.57},{143,.62}});
        float roll=cue(t,{{0,-.055},{21,.04},{40,0},{55,-.06},{77,.08},{94,.085},{111,-.066},{128,-.12},{143,-.15}});
        V head(-93+drive*33,11+up,drive*54);
        Frame f=pose(head,yaw,lean,roll);
        if(const char* test=getenv("STUDY_PROFILE"))f=pose(head,atof(test),0,0);
        Player a{s};a.skull=f;
        float ribs=cue(t,{{0,0},{33,-.17},{51,.92},{58,.9},{79,-.10},{100,-.09},{116,-.41},{143,.07}});
        a.root={-102+25*ribs,-125+2*up/5,-12+31*ribs};
        a.gaze=mix(V(-135,14,585),lamp,S(4,8,t)-S(75,80,t)+S(96,99,t));
        a.arch=cue(t,{{0,.16},{12,.68},{24,-.24},{32,.27},{48,-.11},{60,-.07},{76,.51},{85,.37},{94,.35},{100,1.02},{111,1.23},{124,.38},{143,-.41}});
        a.aside=cue(t,{{0,-.32},{25,-.19},{42,0},{77,-.4},{99,.1},{119,-.08},{133,-.65},{143,-.55}});
        a.smile=cue(t,{{0,.55},{21,.21},{31,.03},{48,0},{62,0},{77,.91},{93,1},{101,.03},{113,-.12},{139,-.37}});
        a.laugh=cue(t,{{0,.11},{20,0},{32,.69},{40,.22},{48,0},{71,0},{82,.4},{94,.4},{100,.22},{108,.72},{117,.57},{131,0}});
        a.pout=window(31,44,59,66,t)+.44f*S(131,143,t);
        a.breath=window(24,37,43,55,t);
        a.open=cue(t,{{0,.96},{21,1.08},{35,.74},{46,.4},{56,.38},{64,.8},{79,.49},{92,.43},{100,1.34},{117,1.15},{131,.7},{143,.48}});
        a.frown=S(119,138,t)*.69f;
        a.blink=max({window(17,19,20,24,t),window(57,60,61,65,t),window(84,87,91,95,t),window(119,121,122,126,t)});
        a.neck(1.06f);
        {Local h(s,a.skull);a.head();}
        hair(a);
        for(float d:{-1.f,1.f}){
            V p=f(79*d,-26,2);
            float swing=d*.03f+.08f*sn(t*.14f)+.23f*g(t,46,9)-.21f*g(t,65,10)-.18f*g(t,112,5)+.22f*g(t,121,7);
            Frame e=pose(p,.25f,0,swing);Local l(s,e);
            s.egg({},{7,7,7},pale,GEM,17,11);
            s.tube(31,7,METAL,gold,[&](float u){return V(10*sn(tau*u),-16+15*cs(tau*u),0);},1.5f);
            s.grid(20,16,GEM,jade,35,31,[&](float u,float v){
                float r=8*powf(pos(sn(pi*v)),.58f)*(.45f+.68f*v);
                return V(sn(tau*u)*r,-22-v*25,cs(tau*u)*r);
            },true);
            s.egg({0,-27,0},{6,3,5},gold,METAL,13,9);
        }
        {
            Local person(s,pose(a.root,.29f,.04f,roll*.35f));
            s.grid(89,22,CLOTH,[&](float u,float v){
                float a=tau*u,r=47+141*sqrt(v),height=3-v*137-10*sq(cs(a))*(1-v);
                V p(sn(a)*r,height,cs(a)*(34+55*sqrt(v)));
                return Point(p,mix(plum,rgb(0x431d54),sq(sn(9*a+2*v))),u*608,v*164);
            },true);
            for(int i=0;i<29;i++){
                float a=tau*i/29.f;
                V p(59*sn(a),-15-6*cs(a),44*cs(a));
                V e(113*sn(a),13+21*sn(a)*sn(a)-30*cs(a),75*cs(a));
                s.tube(13,8,CLOTH,i%2?rgb(0x1b5f67):rgb(0x155159),[&](float v){return mix(p,e,v)+Y*(9*sn(v*pi));},[&](float v){return 13*sn(v*pi*.86f+.28f);});
                s.egg(e,{4,4,4},gold,METAL,11,7);
            }
            for(int i=0;i<39;i++){
                float a=tau*i/39;
                s.egg({45*sn(a),13-4*cs(a),39*cs(a)},{3.7f,4.1f,3.7f},pale,GEM,12,8);
            }
            rosette({0,-8,56},22,9,gold,jade);
        }
    }
    void cake(){
        Local l(s,pose(wick));
        s.grid(63,24,CREAM,pale,582,97,[&](float u,float v){
            return V(sn(tau*u)*100,-156+v*93,cs(tau*u)*100);
        },true);
        s.grid(62,13,CREAM,rgb(0xf0c782),530,92,[&](float u,float v){
            return V(sn(tau*u)*v*100,-63+5*(1-v*v),cs(tau*u)*v*100);
        },true);
        for(int k=0;k<26;k++){
            float a=tau*k/26;
            V p(92*sn(a),-62,92*cs(a));
            s.grid(34,16,CREAM,pale,67,31,[&](float u,float v){
                float r=15*sqrt(1-v)*(.86f+.14f*cs(6*(u*tau+v*1.45f)));
                return p+V(sn(tau*u)*r+v*v*6,-3+v*22,cs(tau*u)*r);
            },true);
            if(k%2==0)s.egg(p+V(0,12,-13),{10,9,10},rgb(0xac182f),GEM,16,10);
        }
        s.grid(38,57,WAX,[&](float u,float v){
            float a=tau*u,r=10+.5f*sn(a*3+v*23);
            float b=sn(a-v*23);
            return Point(V(r*sn(a),-62+v*57+.54f*cs(3*a),r*cs(a)),mix(rgb(0xcb3845),rgb(0xf9cc81),S(-.24f,.24f,b)),a*10,v*57);
        },true);
        s.egg({0,-5,0},{10,1.9f,10},pale,WAX,22,9);
        for(int i=0;i<5;i++){
            float a=i*1.23f;
            s.egg({sn(a)*9,-10-1.14f*i,cs(a)*9},{2,7+i*1.33f,2},pale,WAX,14,10);
        }
        // The charred cotton glows down its curve a beat before the flame returns.
        auto strand=[](float u){return V(u*u*2,-5+10*u,u);};
        float heat=std::max(S(91,98,t),1-S(52,60,t)),flare=g(t,98,4);
        s.tube(12,8,LASH,rgb(0x322127),strand,1.45f);
        float base=.85f-.38f*heat-.11f*flare;
        s.tube(9,9,EMBER,rgb(0xfa511c)*(.57f+.61f*heat+.44f*flare),
            [&](float u){return strand(mix(base,1.f,u));},1.59f+.13f*flare);
        s.egg(strand(1),V(1.86f,2.37f,1.9f)*(1+.29f*flare),rgb(0xff7727)*(1.18f+sn(.74f*t)*.17f+.65f*flare),EMBER,12,8);
        if(lit>.015f){
            s.grid(30,30,FLAME,[&](float u,float v){
                float a=tau*u,r=11.4f*powf(pos(sn(pi*v)),.68f)*(1.42f-v)*sqrt(lit);
                V p(2+v*v*(5*sn(t*.53f)+4*cs(t*.21f)),3+v*(40+3*sn(t*.56f)),1+v*cs(.41f*t)*3);
                p=p-V(2,3,1)+V(r*sn(a),0,r*cs(a));
                p=roll(p*lit,-1.17f*bend*(.56f+.62f*v))+V(2,4,1);p.z+=v*bend*10;
                return Point(p,V(332,211+86*sn(pi*v),39+167*sn(pi*v)),u,v);
            },true);
        }
    }
    V shade(const Surface& p,int x,int y){
        V c=p.c,n=p.n,v=p.view;
        auto m=p.mat;
        if(m==EMBER)return c;
        if(m==FLAME){
            float nFace=pos(dot(n,v)),core=nFace*sn(pi*powf(p.v,.69f));
            return mix(mix(V(287,110,18),V(342,245,85),S(.01f,.52f,nFace)),V(330,324,250),S(.31f,.84f,core));
        }
        if(m==GLINT)return c*(.78f+.36f*lit);
        bool far=p.p.z<-220,metal=m==METAL,pearl=m==GEM;
        float q=metal?3.7f:m==WALL||m==ARCH?9.f:m==FACE?5.44f:m==LIPS?2.99f:m==HAIR?6.4f:6;
        float spec=metal?.85f:pearl?.84f:m==EYE?.2f:.17f;
        float edge=1,shine=0;
        if(!s.control&&m!=EYE&&m!=LASH&&m!=GEM){
            float U=p.u/q,Vv=p.v/q;
            if(m==WALL){U+=2.3f*sn(.117f*Vv);Vv+=1.5f*sn(.15f*U);}
            U+=.105f*sn(Vv*.86f+sn(U*.45f));
            Vv+=.112f*sn(U*1.18f+Vv*.54f);
            int j=int(floorf(Vv));U+=(j&1)*.46f;
            int i=int(floorf(U));
            float a=frac(U)-.5f,b=frac(Vv)-.5f;
            float r=noise(i,j,125),rl=noise(i,j,356),rf=noise(i,j,53);
            float z=max(abs(a),abs(b))+.05f*pos(abs(a)+abs(b)-.78f);
            edge=S(.501f,.425f,z);
            float scar=S(.327f,.467f,z);float ang=metal?.31f:.167f;
            n=unit(n+V((rl-.5f)*ang+scar*.46f*a,(rf-.5f)*ang+scar*.46f*b,0));
            c=c*V(.83f+.31f*r,.81f+.21f*r+.11f*rf,.82f+.18f*r+.19f*rl);
            if((m==ARCH||m==METAL||m==HAIR)&&r>.83f)c=mix(c,pale,.42f);
            shine=(.16f+.34f*r)*scar*pos(.9f*a+1.53f*b);
        }
        V to=lamp-p.p;float dist=len(to);V l=to/dist;
        float towards=pos(dot(l,n)*.72f+.28f);
        float amp=lit*min(1.4f,42811.f/(5230+sq(dist)))*towards;
        if(p.p.z>110&&p.p.y<-89)amp*=.46f;
        if(m==WAX)amp*=.78f;
        float shadow=amp>.021f?s.visibility(p.p,1.7f):1;
        V blue=unit(V(-.54f,.63f,.36f));
        V k=unit(V(.47f,.85f,-.37f));
        float high=pos(dot(n,blue));
        float rim=pos(dot(n,k));
        float fres=sq(1-pos(dot(n,v)));
        V ambient=V(.24f,.223f,.31f)+V(.54f,.57f,.72f)*high+V(.63f,.48f,.32f)*rim+V(.16f,.19f,.25f)*fres;
        V warm=V(1.14f,.72f,.36f)*(amp*(.22f+.88f*shadow));
        if(m==EYE)ambient=ambient*.55f+white*.46f;
        V value=c*(ambient+warm);
        if(m==FACE&&!far)value+=V(7,7,12)*(1-lit);
        auto gloss=[&](float h){float e=sq(sq(sq(pos(h))));return metal?sq(e)*e:pearl?sq(sq(sq(e))):sq(sq(sq(e)))*sq(sq(e));};
        float litg=gloss(dot(n,unit(l+v)))*amp*shadow;
        float skylight=gloss(dot(n,unit(blue+v)));
        float ember=gloss(dot(n,unit(k+v)));
        V ref=V(315,207,74)*litg+V(172,188,217)*skylight+V(254,219,167)*ember;
        if(m==GEM)ref+=V(68,54,41)*fres;
        value+=ref*spec;
        value+=V(96,81,69)*shine;
        value=mix(V(19,15,25)+value*.17f,value,edge);
        if(far)value=value*V(.52f,.5f,.56f)+V(3,6,13);
        return value;
    }
    void smoke(){
        // A hot wick sheds one curved train of cooling puffs. Each age follows
        // the gust present at emission, then lifts and mushrooms in still air.
        for(int i=90;i>=0;i--){
            float born=55.f+i*.468f,a=t-born;if(a<0||a>46)continue;
            V p=wick+V(2+42*window(48,54,58,71,born)*(1-expf(-a*.16f))+9*sn(a*.19f+t*.159f)*S(0,15,a),4+a*2.09f,2+7*cs(.25f*born));
            V h=s.cam.screen(p);float x=h.x/s.ss,y=h.y/s.ss;
            float r=(1.7f+a*.41f)*s.cam.lens*h.z/s.ss;
            float density=.13f*window(0,4,17,45,a)*S(98,83,born);
            int x0=max(0,int(x-2*r)),x1=min(s.w,int(x+2*r+1)),y0=max(0,int(y-2*r)),y1=min(s.h,int(y+2*r+1));
            for(int j=y0;j<y1;j++)for(int k=x0;k<x1;k++){
                int n=j*s.w+k;
                if(s.z[n]>h.z)continue;
                float d=(sq(j-y)+sq(k-x))/sq(r);
                s.color[n]=mix(s.color[n],V(168,193,194),density*expf(-1.67f*d));
            }
        }
    }
    void print(){
        s.cam=View(s.W,s.H,{-19+31*(t/143),-12+7*cs(t*.021f),811-31*S(0,58,t)+14*S(78,143,t)},{-7,3+8*g(t,112,13),0},1.346f);
        s.shadows(896,lamp,{-63,-17,5},.5f);
        set();dame();cake();
        s.develop([&](auto a,int x,int y){return shade(a,x,y);});
        smoke();
        auto blurred=s.blur(s.color,int(.0041f*s.w));
        V p=s.cam.screen(lamp);p*=1.f/s.ss;
        for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
            int i=y*s.w+x;V c=s.color[i];
            float d=1/max(1e-7f,s.z[i]);
            c=mix(c,blurred[i],.74f*S(946,1130,d)+.42f*S(611,466,d));
            float r=(sq(x-p.x)+sq(y-p.y))/sq(.047f*s.w);
            c+=V(110,54,9)*(lit/(1+r));
            float vign=1-.31f*sq((x-.5f*s.w)/(.72f*s.w))-.22f*sq((y-.49f*s.h)/(.65f*s.h));
            V a=c*vign;
            auto tone=[](float a){return a<207?a:207+48*(1-expf((207-a)/48));};
            s.color[i]=V(tone(a.x),tone(a.y),tone(a.z))+white*(1.65f*randpm(x,y));
        }
    }
};
inline void run(Stage& s){Scene(s).print();}
}
