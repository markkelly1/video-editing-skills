#include "studio.hpp"
namespace rip {
using namespace studio;
constexpr V red=rgb(0xc51e2f),midnight=rgb(0x0c142b),ochre=rgb(0xe69928),chalk=rgb(0xf7ddac),peacock=rgb(0x258282),glove=rgb(0x78442a),tar=rgb(0x141e26);
// Each colour separation starts as an independently lit cast. These negatives
// never leave the renderer and are identical on a single-frame seek.
struct Bill {
    static constexpr int w=1080,h=720;
    vector<V> plates[3];
    void sit(Stage& s,int k,float d){
        bool lover=k==0,noir=k==1,man=d>0;
        V hair=lover?(man?rgb(0x3f2020):rgb(0x562021)):noir?(man?midnight:rgb(0xffdb97)):(man?tar:rgb(0xa83213));
        float y=lover?15+17*d:noir?13-24*d:6+12*d;
        V anchor((lover?88:noir?103:94)*d,y,d*(lover?-4:noir?46:-14));
        float az=lover?-1.07f*d:noir?.63f*d:-.19f*d;
        Frame head=pose(anchor,az,lover?.25f*d:noir?-.16f:.045f*d,lover?.12f*d:noir?-.16f*d:-.21f*d);
        Frame shoulder=pose(anchor+V(d*24,-125,-44),az*.53f,0,.22f*d);
        Frame hips=pose(shoulder(24*d,-396,-12));
        V cloth=lover?(man?tar:red):noir?(man?midnight:chalk):(man?red:peacock);
        jacket(s,shoulder,hips,man?188:157,98,cloth,man?CLOTH:SILK);
        Player a{s};
        a.skull=head;a.root=shoulder.p;a.gaze=lover?V(-131*d,21-13*d,3):noir?V(914*d,86,874):V(0,97,647);
        a.skin=man?rgb(0xd79058):rgb(0xffce98);a.makeup=man?.12f:.93f;
        a.age=man?.64f:.25f;a.brow=hair*.73f;a.iris=peacock;a.rouge=man?rgb(0xb9553d):red;
        a.wide=man?.24f:-.47f;a.bridge=man?1.12f:.88f;a.leanness=man?.26f:.15f;
        a.smile=k==2?.82f:lover?.22f:-.1f;a.laugh=k==2?(man?.1f:.64f):0;
        a.arch=lover?.1f:noir?-.27f:.43f;a.open=lover?.57f:noir?.91f:1.02f;
        a.blink=lover?(man?.71f:.89f):0;a.pout=lover?.6f:0;a.aside=.12f*d;
        a.neck(man?1.19f:.93f);
        dress(a,man?(noir?CROPPED:BRUSH):(lover?WAVES:noir?BOB:CURLS),hair,k*7+int(d),1);
        if(k==2&&man)moustache(a,hair,1.18f);
        if(!man)littlePearls(s,head);
        if(man)lapels(s,shoulder,cloth);
        if(noir)collar(s,shoulder,74,cloth,ochre);
        Local l(s,head);
        if(man&&!lover){
            Local h(s,pose({0,39,0},.04f,.06f,noir?-.17f:.09f));
            s.egg({0,0,6},{noir?143.f:103.f,8,noir?119.f:113.f},midnight,CLOTH,48,17);
            s.grid(68,29,CLOTH,midnight,586,146,[&](float u,float v){
                float a=tau*u,h=pi*v*.5f;
                float r=noir?1-.16f*v-.27f*S(.83f,1,v):cs(h);
                return V(93*sn(a)*r,99*sn(h),103*cs(a)*r);
            },true);
            s.grid(64,4,SILK,noir?tar:red,586,25,[&](float u,float v){
                float a=tau*u;return V((95-2*v)*sn(a),4+22*v,(105-2*v)*cs(a));
            },true);
        }
        if(!man&&k==2){
            for(float e:{-1.f,1.f}){
                ring(s,{e*34,5,75},X*27,Y*27,3.4f,tar,PAINT,45,8);
                s.stick({60*e,5,74},{83*e,7,11},3,tar,PAINT);
            }
            s.stick({-8,10,78},{8,10,78},2.3f,tar,PAINT);
        }
        if(!man&&lover){
            for(int j=0;j<16;j++){
                float a=tau*j/16;
                V p(-78,28,-8);
                s.egg(p+V(6,sn(a)*22,cs(a)*22),{7,11,24},j%2?red:ochre,SILK,10,9,pose({},-.14f,-a,.071f*j));
            }
            s.egg({-84,28,0},{22,18,21},chalk,SILK,19,15);
        }
    }
    void expose(int k){
        Stage s(w,h,2,0,'b');
        sit(s,k,-1);sit(s,k,1);
        s.def={};
        if(k==1){
            for(int i=0;i<27;i++){
                float x=33*i-422,y=163*noise(i,5);
                box(s,{x,-274+y,-181},{18,177,18},midnight,PAINT);
                for(int j=0;j<7;j++)if(noise(i,j+82)>.46f)box(s,{x,-116+y-j*27,-159},{7,5,2},chalk,LAMP);
            }
        }
        s.cam=View(s.W,s.H,{0,0,765},{0,-7,0},1.56f,Y+X*(k==1?.17f:-.087f));
        s.shadows(1258,k?V(363,143,371):V(-286,229,396),{},.91f);
        Lighting l{s};l.key={1.7f,1.47f,1.31f};l.sky={.19f,.25f,.36f};l.bounce={.096f,.074f,.065f};
        l.rim={1.36f,.46f,.27f};
        s.develop([&](Surface a,int x,int y){
            float slit=frac((a.p.y+.27f*a.p.x)/44);
            return l.shade(a,x,y,{},k==1?.23f+.93f*window(0,.03f,.52f,.58f,slit):1);
        });
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            int i=y*w+x;
            float u=(x+.5f)/w,v=(y+.5f)/h;
            float dx=(u-.5f)*1.5f,dy=v-.52f,phi=atan2f(dy,dx),r=sqrt(dx*dx+dy*dy);
            V a=s.color[i],c;
            float z=(luma(a)+field(x*.17f,y*.19f)*6)/244;
            V dark=k==0?rgb(0x320f28):k==1?rgb(0x08122c):rgb(0x181c30);
            V paint=k==0?rgb(0xdc2825):k==1?rgb(0x2b8894):rgb(0xe16517);
            V stock=k==0?rgb(0xffdf9c):k==1?rgb(0xddebcc):rgb(0xffedaa);
            if(!s.z[i]){
                float sun=k==2?S(.01f,.04f,sn(phi*23)):window(.391f,.4f,.482f,.489f,r);
                if(k==1)sun=S(.303f,.297f,sqrt(sq(dx+.08f)+sq(dy+.16f)));
                c=mix(k==1?paint:mix(paint,dark,.43f*r),stock,sun*(k==1?.98f:.56f));
            }else{
                c=mix(dark,paint,S(.21f,.33f,z));
                c=mix(c,stock,S(.45f,.59f,z));
                c=mix(c,a,k==2?.48f:.16f);
            }
            float edge=min(min(u,1-u)*1.5f,min(v,1-v));
            if(edge<.024f||(edge>.031f&&edge<.035f))c=stock;
            if(edge>.042f&&edge<.048f)c=paint;
            if(abs(dx)>.646f&&abs(dy)<.43f){
                float q=frac((dy+.43f)*19.77f);
                if(q>.2f&&q<.78f&&abs(dx)<.686f)c=stock;
            }
            float dot=sn((x+y*.29f)*1.27f)*sn((y-x*.29f)*1.27f);
            s.color[i]=c*(.97f+.105f*dot+.037f*randpm(x,y));
        }
        plates[k].swap(s.color);
    }
    Bill(){for(int k=0;k<3;k++)expose(k);}
    V sample(int k,float u,float v){return read(plates[k],w,h,u*w,v*h);}
};
constexpr float width=1056,height=704;
struct Tear{
    Stage& s;float t,uplift;
    Tear(Stage& s):s(s),t(s.t),uplift(S(0,135,s.t)){}
    float soak(float u,float v,int k){
        return fBm(u*11+k*9,v*4)+.44f*field(u*76+k*3,v*1.6f);
    }
    float release(float u,int k){
        int id=s.control?0:k;
        float force=lin(6+id*39,46+id*39,t);
        float q=force*.21f+.86f*smooth(force);
        float wet=soak(u,q,id);
        float wait=.043f*sn(12*u+id*4)*sn(pi*force)-.119f*(u-.5f);
        float left=.185f*g(u,.093f,.087f)*(1-S(2,46,t));
        float front=q+wait+.036f*wet+left-.021f;
        float begin=id?S(id*39-7,id*39+9,t):1;
        return sat(front)*begin+S(43+id*39,51+id*39,t)*.86f;
    }
    V point(float u,float v,int k){
        int id=s.control?0:k;
        float front=release(u,k),q=height*(front-v);
        float x=width*(u-.5f);
        float b=height*(.5f-front);
        float free=pos(q);
        float rad=38+7*sn(12*u+.093f*t)+4*sn(21*u-id*2);
        float a=clamp(free/rad,0.f,pi);
        float hang=pos(free-pi*rad);
        float flex=S(0,89,free);
        float wind=(18*sn(10*u+.013f*hang+.15f*t)+11*sn(31*u-.11f*t)+16*sn(19*u+id))*(.43f+.57f*S(0,273,hang));
        float lift=S(0,1,front-1);
        // Flatten against the bricks. Once released the tangent follows a
        // half-circle before gravity pulls the hanging tail down.
        float edge=S(.042f,0,min(u,1-u));
        float z=17+5*(2-k)+field(u*8,v*5)*1.63f+soak(u,v,id)*.91f;
        z+=edge*3.7f*sn(v*41+k);
        float y=b+min(0.f,q)+rad*sn(a)-hang;
        z+=rad*(1-cs(a))+.27f*hang+flex*wind;
        if(s.control)z+=10*k*S(0,pi,a);
        x+=flex*(sn(u*27+.012f*hang)*7-42*S(12,366,hang)+12*sn(t*.16f+u*5));
        y+=flex*(3.1f*sn(u*61+v*21)+4*sn(u*19+.032f*t));
        float tear=field(u*211,k+13);
        y+=tear*(3.6f*g(v,0,.027f)+7.4f*g(v,1,.026f));
        return {x,y,z};
    }
    void paper(int k){
        int along=209,down=118;
        if(t>(s.control?0:k*39)+54)return;
        int begin=s.verts.size();
        s.grid(along,down,Material(SPECIAL1+k),[&](float u,float v){
            float wet=soak(u,v,s.control?0:k);
            return Point(point(u,v,k),V(wet,0,0),u,v);
        });
        for(int i=begin;i<int(s.verts.size());i++){
            auto& b=s.verts[i];
            b.c.y=dot(-b.n,unit(s.cam.f.p-b.p));
        }
        for(int i=0;i<92;i++){
            float u=noise(i,411),f=release(u,k);
            if(f<.04f||f>.98f)continue;
            V p=point(u,f-.039f,k);
            s.tube(6,4,LINEN,chalk*(.75f+.38f*noise(i,5)),[&](float q){
                return p+V(8*randpm(i,9)*q,sn(q*pi)*11,18*q);
            },[&](float q){return (1-q)*1.19f;});
        }
    }
    void room(){
        box(s,{0,0,-53},{1610,1246,41},rgb(0x151a23),PLASTER);
        for(int j=-12;j<=12;j++)for(int i=-8;i<=8;i++){
            float x=187*i+94*(j&1),y=j*78;
            float w=86+3*noise(i,j,0);
            float h=35+randpm(i,j,1);
            float d=1+noise(i,j,2)*4;
            V c=mix(rgb(0x732c24),rgb(0x9f4e36),noise(i,j,3));
            box(s,{x,y,d-18},{w,h,16},c,BRICK);
            // Wet arrises pick up the upper strip of marquee bulbs.
            rail(s,{x-w,y+h-1,d-2},{x+w,y+h-1,d-2},1.93f,1.8f,c,BRICK);
        }
        for(float d:{-1.f,1.f}){
            float x=601*d;
            box(s,{x,0,16},{49,759,21},red,PAINT);
            for(float e:{-1.f,1.f}){
                box(s,{x+e*40,0,47},{7,772,13},brass,METAL);
                box(s,{x+e*29,0,38},{3,772,6},tar,STEEL);
            }
            for(int j=-8;j<=8;j++){
                V q(x,j*72,46);
                cylinder(s,q,q+Z*19,22,brass,METAL,16);
                float l=(j==2&&d<0)?.14f:.93f+.17f*sn(t*.31f+j*.73f);
                s.egg(q+Z*27,{17,17,22},V(352,239,116)*l,LAMP,15,10);
            }
            box(s,{0,d*394,18},{558,23,22},red,PAINT);
            cylinder(s,{-554,d*411,51},{554,d*411,51},11,brass,METAL);
            cylinder(s,{-547,d*373,41},{547,d*373,41},8,brass,METAL);
        }
        cylinder(s,{-749,-1440,71},{-749,1254,71},44,peacock,IRON);
        for(int j=-3;j<=3;j++){
            V a(-749,297*j,71);
            cylinder(s,a-Y*19,a+Y*19,51,tar,STEEL);
        }
        for(int i=0;i<221;i++){
            float u=2*noise(i,96)-1;
            float v=randpm(i,37),w=8+noise(i,938)*38,h=27+noise(i,17)*94;
            bool edge=i<123;
            float x=edge?copysignf(514+13*abs(u),u):u*504;
            float y=edge?338*v:copysignf(337+13*abs(v),v);
            if(!edge)std::swap(w,h);
            s.grid(8,6,LINEN,cream*(.46f+.47f*noise(i,91)),w,h,[&](float a,float b){
                return V(x+(a-.5f)*w,y+(b-.5f)*h+4*field(a*13+i,b),6+3.5f*field(a*3+i,b*5)+i*.004f);
            });
        }
        // Each rain streak is fixed to its own descent through the set.
        for(int i=0;i<630;i++){
            float depth=65+noise(i,62)*683;
            float time=frac(noise(i,6)+t*(.027f+.009f*noise(i,63)));
            V p(randpm(i,12)*957-92*time,963-1981*time,depth);
            V v(-3,-46-49*noise(i,122),2);
            s.tube(1,3,DUST,V(152,190,201)*(.46f+.49f*noise(i,15)),[&](float u){return p+v*u;},.32f+noise(i,39)*.28f);
        }
    }
    void tug(){
        V edge=point(.091f,0,0);
        Frame f=pose(edge,-.21f,.046f,-.19f);
        grip(s,f,{},-1,1.17f,glove);
        V wrist=f(-48,-75,-16),elbow=wrist+V(-153,-187,139);
        V shoulder=elbow+V(-146,-14,151);
        limb(s,shoulder,elbow,wrist,81,67,45,ochre,LEATHER,false,20);
        cylinder(s,wrist,mix(wrist,elbow,.24f),53,tar,LEATHER,31);
        cylinder(s,mix(wrist,elbow,.31f),mix(wrist,elbow,.42f),64,chalk,LINEN,27);
    }
    void silhouettes(Stage& spill){
        // A passing headlamp rediscovers the first pose on the bare bricks.
        float close=S(118,140,t);
        V light(1816-1956*S(102,145,t),-331,3190);
        spill.shadows(967,light,{0,0,0},1.62f);
        for(float d:{-1.f,1.f}){
            V p(d*(134-61*close),8+d*12,931+d*29);
            Frame head=pose(p,-d*1.37f,d*.24f*close,.04f*d);
            Frame shoulder=pose({d*161,-119,931},-d*1.28f);
            Frame hip=pose({d*191,-521,931},-d*1.17f);
            jacket(spill,shoulder,hip,164,113,tar,CLOTH);
            Player b{spill};b.root=shoulder.p;b.skull=head;b.light=true;b.pout=close*.8f;
            b.neck(1.15f);
            dress(b,d<0?CHIGNON:BRUSH,tar,21,0);
            V root=shoulder(139*d,-41,7),hand=V(-d*98,-73-64*(1-close),1029);
            V elbow=V(d*43,-287,1112);
            limb(spill,root,elbow,hand,46,43,37,tar,CLOTH,false,9);
            spill.egg(hand,{35,48,27},tar,CLOTH,9,7);
        }
        Frame umbrella=pose({-118,266,877},0,.11f,-.069f);
        {
            Local frame(spill,umbrella);
            cylinder(spill,{0,-553,0},{0,14,0},5,tar,IRON,7);
            spill.grid(88,13,CLOTH,tar,2920,525,[&](float u,float v){
                float angle=u*tau;
                float edge=sn(u*10*pi);
                float r=v*(461+13*sq(edge));
                return V(sn(angle)*r,-129*sq(v)+28*sq(edge)*pow4(v),cs(angle)*r);
            },true);
        }
        spill.raster<true>();
    }
    void expose(){
        static Bill prints;
        float jerk=g(t,26,7)+g(t,66,7)+g(t,102,7);
        V eye(-341+527*uplift,191-325*uplift+27*jerk,1309+108*cs(t*.047f));
        V target(-138+212*S(0,79,t)-88*S(76,143,t),36+26*sn(.152f*t)-84*uplift,29);
        s.cam=View(s.W,s.H,eye,target,1.063f-.093f*uplift,Y+X*(-.048f+.096f*uplift+.018f*jerk));
        room();
        for(int k=2;k>=0;k--)paper(k);
        if(t<51)tug();
        s.shadows(1510,{-734,713,804},{0,-7,22},.88f);
        Stage spill(16,16,1,t,'b');
        float beam=S(102,121,t);
        if(beam>0)silhouettes(spill);
        Lighting l{s};
        l.key={.72f,.49f,.37f};l.sky={.071f,.29f,.71f};l.bounce={.078f,.082f,.154f};l.rim={.42f,.68f,.96f};
        l.bias=2.21f;l.soft=1.86f;
        s.develop([&](Surface a,int x,int y){
            V p=a.p;
            float warm=g(abs(p.x),596,117)*(.79f+.21f*sn(.092f*p.y+.13f*t));
            float cold=pow4(S(-517,642,p.x));
            V e=V(.76f,.31f,.054f)*warm+V(.069f,.24f,.357f)*cold;
            if(a.mat==DUST)return a.c;
            if(a.mat>=SPECIAL1&&a.mat<=SPECIAL3){
                int k=a.mat-SPECIAL1;
                float u=a.u,v=a.v;
                float wet=a.c.x;
                V print=prints.sample(k,u,v);
                float glue=field(u*121,v*37)*.37f+wet;
                float fiber=field(u*381,v*223);
                float corner=S(.022f,.005f,min(min(u,1-u),min(v,1-v)));
                float fray=S(.85f,1.49f,glue+.47f*fiber+.43f*corner);
                V back=mix(rgb(0xbfa879),rgb(0xf2ddac),S(-1,1,glue));
                a.c=mix(print,back,sat(S(.04f,-.05f,a.c.y)+.47f*fray+corner));
                a.c*=1+.067f*fiber+.037f*wet;
                a.mat=MATTE;
                V c=l.shade(a,x,y,e+V(.13f,.13f,.18f));
                V r=reflect(a.view,a.n);
                float run=field(u*223,v*6+t*.067f);
                float bar=g(r.x+.097f*run+.069f*wet,.22f,.053f)+.57f*g(r.x-.054f*run,-.28f,.033f);
                float glint=pow8(sat(dot(r,unit(V(.37f,.39f,1)))));
                V wetLight=V(72,131,161)*(.21f*bar+.46f*glint)+V(244,153,91)*(warm*.21f);
                return c+wetLight*sat(.47f+.39f*run+.17f*wet)+V(89,129,169)*(.31f*S(.73f,.97f,run));
            }
            if(a.mat==BRICK){
                float r=fBm(.075f*p.x,.078f*p.y);
                float q=field(p.x*.47f,p.y*.46f);
                a.c*=.65f+.16f*r+.07f*q;
                float glue=S(.64f,1.39f,r+.39f*q)*window(451,405,-359,-396,p.y)*S(543,474,abs(p.x));
                a.c=mix(a.c,chalk,.38f*glue);
                a.n=unit(a.n+V(r,q,0)*.062f);
                a.mat=LEATHER;
                V wall=l.shade(a,x,y,e);
                float fall=beam*g(p.x,631*S(137,89,t),616)*g(p.y,0,419);
                float sh=fall>0?pcf(spill.light,spill.shadow,p,5,1.78f):1;
                return wall*(.78f-.56f*fall)+V(1.17f,1.42f,1.91f)*sqrt3(a.c)*((5+14*sh)*fall*sh);
            }
            return l.shade(a,x,y,e);
        });
        focus(s,len(eye-target),13,133);
        printFilm(s,3.17f,.19f,.77f,1.05f,1.7f);
    }
};
}
void pictures(Stage& s){rip::Tear a(s);a.expose();}
