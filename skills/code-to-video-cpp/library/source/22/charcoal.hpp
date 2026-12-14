#pragma once
#include "player.hpp"
namespace charcoal {
struct Act {
    float f,duck,feint,drop,turn,guard,hook,jab,smirk;
    V skull,hand,body;
    Frame head;
    Act(float f):f(f) {
        feint=window(18,32,35,53,f);
        duck=window(69,86,94,120,f);
        turn=S(81,112,f);
        drop=duck*(1+.08f*sn((f-77)*.16f));
        smirk=S(119,138,f);
        guard=window(17,29,41,65,f)+window(66,85,105,127,f);
        body={75+61*feint+28*duck-71*turn+11*sn(f*.1f),-166-37*feint-123*drop+7*sn(.19f*f),-68-18*feint+28*turn};
        skull=body+V(-29+39*feint+52*duck-47*turn+12*sn(f*.16f),169-20*feint-35*duck+6*cs(f*.23f),62-56*feint+27*turn);
        head=pose(skull,-.72f+.25f*feint+.25f*turn+.08f*cs(f*.1f),.17f+.085f*cs(f*.16f)+.12f*duck-.17f*smirk,.06f-.33f*feint-.37f*duck+.25f*turn);
        jab=S(16,34,f);hook=S(65,103,f);
        if(f<57)hand={-450+527*jab-522*S(34,56,f),-70+84*jab-79*S(34,56,f),275-208*jab+245*S(34,56,f)};
        else hand={-450+875*hook,-56+83*sn(pi*hook)+110*S(.62f,.96f,hook),336-264*sn(pi*hook)+167*S(.64f,1,hook)};
    }
};
constexpr V soot={24,23,22}, wrap={205,201,193};
void glove(Stage&s,V p,V direction,int side,bool blow,bool draft=false){
    V leather=blow?grey(153):grey(66);
    Material mat=blow?EMBER:SILK; 
    Frame axis=alignY(p,direction,blow?Y:Z);
    Local a(s,axis);
    int n=draft?13:40,k=draft?10:27;
    auto mitt=[&](float u,float v){
        float l=tau*u,b=(v-.5f)*3.1415924f;
        float y=67*sp(sn(b),.74f),z=50*sp(cs(l)*cs(b),.76f)+8*sn(b);
        float x=63*sp(sn(l)*cs(b),.79f)*(1+.08f*sn(b));
        float crease=bell((y+29+7*sn(l))/4)*.077f+.046f*bell((y+3)/5)*pos(-cs(l));
        return V(x*(1-crease),y-2.3f*sn(l*3)*S(8,62,y),z*(1-crease));
    };
    s.grid(n,k,mat,leather,370,183,mitt,true);
    s.egg({side*49.f,-13,-24},{27,43,27},leather*.84f,mat,n/2,k/2,pose({},0,-.46f,.24f*side));
    rounded(s,{0,-75,-4},{48,31,44},leather*.74f,mat,.4f,n,k/2);
    if(draft)return;
    for(float f:{-.19f,.19f})s.tube(32,6,mat,leather*.33f,[&](float v){return mitt(f,v)*1.009f;},1.12f);
    s.tube(57,6,mat,leather*1.22f,[&](float u){return mitt(u,.36f)*1.01f;},1.25f);
    for(int j=0;j<17;++j)s.tube(3,4,mat,leather*1.6f,[&](float u){return mitt(.196f,(j+u*.5f)/17)*1.013f;},.68f);
    for(int j=0;j<6;++j){
        float l=-97-j*7.f;
        s.grid(26,3,CLOTH,wrap*(.83f+.17f*noise(j)),285,10,[&](float u,float v){
            float a=u*tau,r=43-1.6f*j+sn(pi*v)+v;
            return V(r*sn(a),l+9*v+4*sn(a+j*.6f),-4+r*.86f*cs(a));
        },true);
    }
    for(float j:{-93.f,-58.f})hoop(s,V(0,j,-4),X*48.5f,Z*45,1.6f,leather*1.69f,mat,36);
    s.grid(45,6,mat,leather*1.5f,287,9,[&](float u,float v){
        float a=tau*u;return V(49*sp(sn(a),.4f),-76+v*8-6*sn(a),-4+45*sp(cs(a),.4f));
    },true);
    if(blow) {
        // Elbow flexes away from the lens on approach, curls back on the follow-through.
        V elbow(0,-370,-6);
        limb(s,V(0,-125,-5),elbow-Y*18,50,grey(140),FACE,
           {{.68,.69},{.77,.72},{1,.97},{1.09,1.09},{.98,.93},{.8,.8}});
        V bend=axis.inverse(p+V(-460,65,250));
        V shoulder=elbow+unit(bend-elbow)*456;
        limb(s,elbow+Y*21,shoulder,64,grey(119),FACE,
            {{.56,.56},{.85,.88},{1.04,.93},{1.05,1.03},{1.11,1.17},{.78,.86}});
        s.egg(elbow,{44,43,46},grey(121),FACE);
    }
}
void boxer(Stage&s,const Act& a,bool draft){
    float f=a.f;
    Player p{s};p.skull=a.head;p.skin=grey(152);p.brow=grey(19);p.flush=grey(95);p.rouge=grey(102);p.iris=grey(37);
    p.wide=.97f;p.makeup=0;p.age=.54f;p.bridge=1.18f;p.leanness=.81f;p.light=draft;
    p.frown=.95f-.57f*a.smirk;p.open=.92f-.1f*a.duck;
    p.blink=window(29,31,32,35,f)+window(80,83,85,89,f)+window(113,115,115,118,f);
    p.breath=.25f*sn(f*.23f);p.smile=.72f*a.smirk;p.laugh=.15f+.18f*a.smirk+.08f*sn(f*.17f);
    p.arch=-.23f+.69f*a.smirk;p.aside=a.smirk*.38f;p.gaze=V(-376+161*a.turn,-102-179*a.duck,417);
    p.root=a.body+V(-6,-32,-6);
    p.neck(1.3f);
    {
        Local t(s,p.skull);
        p.head();
        auto crown=[&](float u,float v){
            float a=tau*u,fr=cs(a);
            float low=-18+77*S(-.44f,.56f,fr)-11*bell((fr-.37f)/.14f)-10*bell((fr-.73f)/.11f)+2*sn(5*a);
            float h=mix(low,109.f,v);
            V q=p.shape(mix(low,105.f,v));
            float r=1+(.019f*sn(a*33+5*v)+.018f*sn(a*19-15*v)) *S(0,.14f,v);
            return V((q.x+3)*sn(a)*r,h+1.4f*sn(19*a+v*49),mix(q.z-3,q.y+3,.5f+.5f*cs(a)*r));
        };
        s.grid(draft?40:120,draft?16:46,HAIR,grey(32),469,97,crown,true);
        if(!draft){
            for(int i=0;i<190;++i){
                float u=noise(771,i),v=.92f*noise(i,170),len=.03f+.059f*noise(i,2);
                s.tube(5,4,HAIR,grey(18+29*noise(i,16)),[&](float t){return crown(u+.006f*sn(t*pi),v+t*len)*1.009f+Y*(1.3f*sn(pi*t));},1.21f);
            }
            // A patched nose and a notch cut across the brow.
            s.grid(31,6,CLOTH,[&](float u,float v){
                float x=(u-.5f)*32,y=-11+v*10+x*.16f;
                return Point(p.front(x,y,1.93f),grey(223+12*sn(tau*u)),32*u,10*v);
            });
            for(int j=0;j<2;++j)s.tube(9,5,LINE,grey(j?207:35),[&](float v){
                float x=45-8*v+j,y=35-21*v;return p.front(x,y,4.58f);
            },[&](float v){return 1.44f*sn(pi*v);});
            // Stubble follows the lower jaw.
            for(int i=0;i<980;i++){
                float x=randpm(i,6)*62,y=-39-48*noise(i,7);
                if(abs(x)>p.shape(y).x*.95f || (abs(x)<25 && y>-59))continue;
                V a=p.front(x,y,.69f),b=p.front(x+randpm(i),y-2.7f,.64f);
                s.stick(a,b,.29f+.24f*noise(i,12),grey(71),HAIR,4);
            }
        }
    }
    Frame b=pose(a.body,-.35f+.25f*a.turn,.19f,-.11f+.15f*a.duck);
    {
        Local t(s,b);
        s.grid(draft?34:72,draft?15:45,FACE,[&](float u,float v){
            float a=tau*u,sh=sn(a),ct=cs(a);
            V q=knots<V>(v,{{155,92},{163,96},{180,99},{191,99},{183,91},{157,74},{116,52},{51,38}});
            float x=sh*q.x,y=-344+v*386-41*sq(sh)*S(.66f,1,v);
            float pec=g(abs(x),79,61)*g(y,-86,63)*pos(ct);
            float collar=g(y,-18+abs(x)*.14f,6)*pos(ct);
            float z=q.y*ct+19*pec+7*collar+5*g(y,-30,4)*sn(a*6);
            return Point({x,y,z},p.skin*(.86f+pec*.16f),u*938,v*393);
        },true);
        
    }
    for(float i:{-1.f,1.f}){
        V shoulder=b(i*156,-52,2);
        s.egg(shoulder+V(0,-7,0),{82,66,76},p.skin*.91f,FACE,28,17);
        V mitt=a.skull+V(i*(127-17*a.guard)-50,-106+51*a.guard+19*sn(.18f*f+2*i),91+23*sn(f*.13f+i)-i*39);
        if(i<0)mitt+=V(-33,-27,55)*a.smirk;
        V dir=unit(V(-.39f-i*.152f,1,.19f));
        V wrist=mitt-dir*113;
        V elbow=hinge(shoulder,wrist,V(i*.21f,-1,.21f),250,225);
        limb(s,shoulder+Y*32,elbow,71,p.skin*.92f,FACE,{{.27,.36},{.97,1},{1.1,1.11},{.91,.97},{.84,.85},{.61,.62}});
        limb(s,elbow-19*Y,wrist+Y*14,51,p.skin,FACE,{{.51,.53},{1.03,.93},{1.1,1.09},{.91,.84},{.72,.72},{.51,.51}});
        glove(s,mitt,dir,(int)-i,false,draft);
    }
}
void ring(Stage&s){
    V corner(-519,0,-878);
    rounded(s,corner+V(0,-131,0),{48,260,44},grey(80),WALL,.26f,28,14);
    s.stick(corner-Y*1300,corner+Y*167,28,grey(38),WALL,20);
    for(int j=0;j<4;j++){
        V p=corner+V(0,86-215*j,0);
        for(int i=0;i<2;i++){
            V q=p+(i?X:Z)*2200;
            s.tube(48,12,WALL,grey(j?122:81),[&](float v){return mix(p,q,v)-Y*(50*sn(pi*v));},13);
            for(int k=0;k<6;k++){
                V r=p+(i?X:Z)*(64+10*k)-Y*7;
                s.stick(r,r+(i?X:Z)*8,16,grey(203),WALL);
            }
        }
    }
    for(int i=0;i<8;i++){
        V p(-2100+688*i,0,-2400);
        quad(s,p,X*298,Y*1603,grey(217-14*noise(i,74)),WALL);
        for(int j=0;j<3;j++)s.stick(p+V(-288+213*j,-1040,30),p+V(-288+213*j,870,30),5,grey(181),WALL);
    }
}
// Each prior mesh contributes only frontmost grains to the world-space cloud.
// The swept knuckle removes grains in a 3D corridor through old portraits.
void echoes(Stage&s,float f,vector<V>&ghost){
    int w=s.w/2,h=s.h/2;Stage m(w,h,1,0,'g');
    m.cam=s.cam;m.cam.lens/=2*s.ss;m.cam.w2=w*.5f;m.cam.h2=h*.5f;
    vector<V> accum(w*h);
    for(int age:{27,21,16,12,8,5,2}){
        m.verts.clear();m.tri.clear();
        Act past(f-age);boxer(m,past,true);m.raster<false>();
        array<V,8> cells,directions;array<float,8> lens;int count=(age+3)/4;
        for(int j=0;j<count;++j){
            cells[j]=Act(f-j*4).hand;
            directions[j]=Act(f-min(age,(j+1)*4)).hand-cells[j];
            lens[j]=1/max(1.f,dot(directions[j],directions[j]));
        }
        float amp=(.143f+.40f*bell((age-21)*.37f))*(1-S(17,31,age)*.68f);
        
        for(int i=0;i<w*h;i++){
            if(m.hits[i].t<0)continue;
            Surface u=m.surface(m.hits[i]);
            float r2=150000;
            for(int j=0;j<count;++j){
                V g=u.p-cells[j],d=directions[j];
                V delta=(g-d*sat(dot(g,d)*lens[j]))*V(.85f,1,.54f);
                r2=min(r2,dot(delta,delta));
            }
            float pressure=S(62,90,sqrt(r2));
            float value=sat((227-luma(u.c)*(.39f+.75f*pos(dot(u.n,V(-.72f,.68f,.27f)))))/206);
            float coal=amp*value*pressure;
            accum[i].x+=coal*(1-accum[i].x);
            accum[i].y=max(accum[i].y,(1-pressure)*.66f);
        }
    }
    ghost.resize(s.w*s.h);
    for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
        float u=x*.5f,v=y*.5f;
        ghost[y*s.w+x]=sample(accum,w,h,u+grain(u*.13f,v*.25f)*1.4f,v+grain(u*.22f,v*.18f)*1.25f);
    }
}
void draw(Stage&s){
    float f=s.t*143;Act a(f);
    V target(8-58*a.turn,-55-36*a.duck-14*a.feint+7*a.turn,0);
    V eye(-142+134*s.t,-62+24*sn(s.t*5),916-74*s.t);
    s.cam=View(s.W,s.H,eye,target,1.23f,V(.043f-.07f*a.turn,1,0));
    s.shadows(1024,{-525,795,385},target,1.24f);
    s.def=grey(222);ring(s);boxer(s,a,false);
    glove(s,a.hand,unit(V(.95f,.04f,-.42f-.53f*S(.51f,.83f,a.hook))),1,true);
    vector<V> past;
    if(!s.control)echoes(s,f,past);
    V light=unit(V(-.71f,.81f,.24f));
    s.develop([&](Surface h,int x,int y){
        if(h.mat==GLINT)return grey(274);
        if(h.mat==WALL)return grey(92+luma(h.c)*.64f-16*(1-dot(h.n,h.view)));
        V n=h.n;float l=dot(n,light),v=dot(n,h.view),grazing=pos(.4f-v)*2.5f;
        float vis=l>-.15f?s.visibility(h.p+n*.89f,1.1f):0;
        float illumination=(.22f+.08f*n.y+.10f*v+.78f*S(-.15f,.82f,l)*vis+.09f*S(.52f,.91f,-l));
        float k=luma(h.c)*illumination;
        float gloss=pow8(pos(dot(unit(h.view+light),n)))*vis;
        if(h.mat==EYE)k=luma(h.c)*.93f;
        if(h.mat==CLOTH)k+=49;
        if(h.mat==HAIR)k*=.54f;
        if(h.mat==SILK||h.mat==EMBER)k+=73*gloss+25*pow4(1-v)*pos(l);
        if(h.mat==FACE)k+=53*gloss+27*grazing*pos(l);
        k-=34*contact(s,x,y,7)+grazing*13;
        k=mix(k,28.f*floorf((k+12)/28),.40f);
        if(h.mat==EMBER)return mix(rgb(0x190f13),rgb(0xe12419),sat(k/151))*1.06f+V(1,.77f,.63f)*pos(k-158);
        return grey(k);
    });
    auto small=s.blur(s.color,1,1),smudge=s.blur(s.color,max(1,s.w/107),2);
    auto old=s.color;float res=s.w/1024.f;
    for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
        int i=x+y*s.w;float u=x/res,v=y/res;
        float fibre=grain(u*.55f,v*.45f,6),fine=randpm(x,y,18);
        float rough=grain(.133f*u,.164f*v),drag=grain(u*.025f,(v+.46f*u)*.31f);
        float grainy=grain(u*.088f,v*.057f,7);
        float rag=(rough*.82f+drag*.86f+fibre*.64f)*res;
        V c=sample(s,old,x+rag,y+rag*.56f);
        float edge=luma(c-small[i]),rub=luma(smudge[i]-c);
        float base=luma(c);
        if(!s.control){
            
            c*=1-(.73f+.19f*drag+.23f*grainy)*past[i].x*S(107,203,base);
            c=mix(c,grey(237),past[i].y*S(126,199,base)*(.82f+.2f*drag));
        }
        float dirt=(fine*15+fibre*19+rough*10+drag*15+grainy*9);
        float grainMask=.42f+.67f*bell((base-113)/75);
        V pencil=sample(s,old,x+res*(3.6f+rag),y-res*(2.6f+drag));
        float k=(luma(pencil)-base);
        float score=-.38f*pos(k)*sat((drag+.6f))-.19f*abs(edge)+.15f*rub;
        c+=grey(score+grainMask*dirt+5*grain(.014f*u,.021f*v,23));
        float vignette=.99f-.08f*sq((u-512)/512)-.06f*sq((v-288)/288);
        c=c*V(1.033f,1.011f,.97f)+V(9,9,10);
        s.color[i]=c*vignette;
    }
}
}
