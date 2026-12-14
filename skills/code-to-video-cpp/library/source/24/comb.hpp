#pragma once
namespace comb {
const V milk=rgb(0xffefd6),ruby=rgb(0xbd0a22),pink=rgb(0xf26942),cinnabar=rgb(0xed2424),honey=rgb(0xf89432),deep=rgb(0x410f25);
const V metal=rgb(0x9d582c),brass=rgb(0xf0ac50),ebony=rgb(0x280f18),glaze=rgb(0x01726e);
constexpr float R=219,pitchT=23;
struct Paddle {
    float f,first,second,x,z,submerge,dir,power,touch,pull;
    Frame frame;
    Paddle(float f):f(f){
        first=S(15,61,f);second=S(64,119,f);
        x=-122+253*first-264*second;
        z=-5.75f+11.5f*S(53,73,f);
        dir=1-2*S(57,69,f);
        power=pos(sn(pi*lin(12,64,f)))+.99f*pos(sn(pi*lin(62,122,f)));
        submerge=window(1,22,109,130,f);
        touch=window(9,18,114,124,f);
        pull=window(107,119,130,143,f);
        float away=S(125,143,f);
        frame=pose(V(x-188*away,46-78*submerge+187*away,z-168*away),-.11f*dir,.03f*sn(.078f*f),.255f*dir);
    }
    V dye(float X,float Z,bool control)const{
        // Inverse map of two successive comb strokes. Half a tooth of sideways
        // travel at reversal turns the two ranks of hooked points into chevrons.
        V q=V(X,0,Z);
        float pressure=first-second;
        q.x-=26*pressure*g(Z,0,141)*g(X,0,175);
        q.z-=17*pressure*sn(.013f*X)*g(Z,0,114);
        if(control)return q;
        for(int pass=1;pass>=0;--pass){
            float progress=pass?second:first;
            if(progress<=.0001f)continue;
            float sign=pass?-1.f:1.f;
            float head=pass?131-264*progress:-122+253*progress;
            float lane=q.z-(pass?5.75f:-5.75f);
            float dz=lane-pitchT*roundf(lane/pitchT);
            float dx=(head-q.x)*sign;
            float mask=window(-16,15,270,314,dx)*S(-155,-103,q.x*sign)*S(124,93,abs(lane))*S(.0f,.112f,progress);
            float separation=11.5f-abs(dz);
            float phase=g(dx,19,15);
            float turn=1.39f*sq(pos(1-sq(separation/11.5f)))*phase*mask;
            float edge=copysignf(separation,dz);
            q.z+=sn(1.2f*turn)*edge*.29f;
            q.x+=sign*turn*3;
            float rake=sqrt(sq(dz)+.67f)-.81f;
            float wave=.47f*sn(lane*.07f+.014f*q.x)+.16f*sn(lane*.39f);
            float curve=(.93f+.31f*wave-.71f*S(0,10,abs(dz)))*cosf(dx*.016f);
            q.x-=sign*mask*((pass?36:27)-2.46f*rake+7*curve);
        }
        return q;
    }
    V point(float X,float Z)const{
        float lane=Z-z;
        float dx=(X-x)*dir;
        float teeth=cs(tau*lane/pitchT);
        float span=S(121,88,abs(lane)),u=power*span;
        float radial=sqrt(sq(X)+sq(Z));
        float launch=window(7,19,24,43,f);
        float r1=sqrt(sq(X+111)+sq(Z*.42f));
        float d=dx+5.3f*teeth-14;
        float ripple=sn(.119f*r1-.61f*f)*launch*6.1f;
        float swell=(25+4*teeth)*g(d,0,13)-8*g(d,-19,17)+7*sn(.14f*d-1)*g(d,-48,49);
        float v2=sn(.048f*X-.2f*f+1.2f*sn(.095f*Z));
        float height=ripple+u*swell+v2*(.88f+touch*1.35f);
        float peel=expf(-sq(dx*.074f))*(.5f+.5f*teeth)*pull*span;
        height+=14*peel;
        float round=S(216,167,radial);
        height=height*round+5*S(207,220,radial);
        float drift=u*round;
        return V(X+dir*drift*(7*g(d,2,12)-5*g(d,-14,9)),height,Z+2*sn(lane*tau/pitchT)*drift*g(d,0,16));
    }
};
V marbling(float u,float v){
    float r=sqrt(sq(u+6)+sq(v*1.05f));
    float a=(r+.79f*sn(.089f*u+.061f*v)+.84f*sn(.119f*v+.76f*sn(r*.07f)))*.0208f;
    float x=frac(a);
    V c=mix(milk,cinnabar,window(.051f,.075f,.491f,.513f,x));
    c=mix(c,ruby,window(.236f,.259f,.358f,.39f,x));
    c=mix(c,milk,window(.155f,.164f,.191f,.205f,x));
    c=mix(c,honey,window(.536f,.553f,.569f,.594f,x));
    c=mix(c,deep,window(.693f,.714f,.742f,.754f,x));
    c=mix(c,glaze,window(.765f,.779f,.856f,.876f,x));
    c=mix(c,honey,window(.810f,.816f,.825f,.839f,x));
    return c;
}
void press(Stage&s,const Paddle&p){
    Local paddleBasis(s,p.frame);
    // Rounded sections avoid needle-thin highlights on a tilt.
    rounded(s,{0,77,0},{10,20,116},metal,CLOTH,.32f,42,23);
    for(int j=-4;j<=4;++j){
        float z=j*pitchT;
        s.grid(14,16,STEEL,[&](float u,float v){
            float a=u*tau,h=S(0,.22f,v);
            float x=(2.7f+1.7f*v)*sp(cs(a),.61f)*h;
            float dz=(4.95f+1.6f*v)*sp(sn(a),.68f)*(.27f+.73f*h);
            V c=mix(brass,metal,S(.62f,.73f,v));
            c=mix(c,j%2?ruby:milk,p.pull*S(.46f+.075f*cs(a)+.045f*sn(3*j),.19f,v));
            return Point({x,v*65,z+dz},c,u*27,v*62);
        },true);
        for(float sign:{1.f,-1.f})s.egg({10*sign,80,z},{2.2f,3.1f,3.1f},brass,METAL,11,8);
    }
    // A brass throat and curved hardwood handle.
    for(float k:{-1.f,1.f}){
        rounded(s,{0,95,k*56},{10.5f,3.2f,58},brass,METAL,.39f,26,11);
        wire(s,{0,96,68*k},{0,99,31*k},{0,111,10*k},{0,130,5*k},6.6f,brass,METAL,18,9);
    }
    s.tube(23,26,CLOTH,metal,[](float t){return V(-13*sq(t),99+t*213,0);},[](float t){return 14+7*g(t,.48f,.31f);});
    for(float y:{113.f,119.f,138.f})spool(s,{0,y,0},{0,y+4,0},18,18.7f,brass,METAL);
}
void wet(Stage&s,const Paddle&p){
    // Each tooth pulls a short meniscus. Thin out and detach in sequence.
    for(int i=-4;i<=4;++i){
        V top=p.frame(0,2,i*pitchT);
        V bottom=p.point(top.x,top.z);
        float df=p.f-114-4*noise(i,61);
        if(df<0||df>18||top.y<bottom.y)continue;
        float radius=2.8f*window(0,4,9,16,df);
        if(radius<=0)continue;
        bottom.x+=.31f*df;
        wire(s,bottom, mix(bottom,top,.4f)+V(1,0,0),mix(bottom,top,.75f),top,[&](float t){return radius*(.32f+.93f*sq(2*t-1));},i%2?ruby:milk,GLASS,18,7);
    }
    for(int i=0;i<314;i++){
        float release=12+113*noise(i,1);
        float dt=p.f-release; if(dt<0||dt>=24)continue;
        Paddle old(release);
        float phase=old.power+g(release,19,8)+.84f*g(release,122,4);
        float z=-99+200*noise(i,4),x=old.x+old.dir*(14+4*noise(i,51));
        V origin=old.point(x,z);
        V velocity=V(old.dir*2.5f*phase+randpm(i,7)*.52f,phase*(2.8f+6*noise(i,8)),randpm(i,3)*1.4f);
        V here=origin+dt*velocity-Y*(.43f*dt*dt);
        if(here.y<p.point(here.x,here.z).y)continue;
        float size=(.41f+1.67f*noise(i,22))*S(0,1.8f,dt);
        V k=old.dye(x,z,s.control);
        s.egg(here,{size,size*(1.1f+.27f*phase),size},marbling(k.x,k.z),GLASS,9,6,alignY({},velocity-Y*.86f*dt));
    }
}
void vessel(Stage&s) {
    V top(0,12,0);
    for(float d:{0.f,1.f}){
        float radius=R+d*13;
        s.grid(142,3,METAL,brass,tau*radius,123,[&](float u,float v){
            return V(radius*sn(u*tau),12-123*v,radius*cs(u*tau));
        },true);
    }
    for(float j:{0.f,1.f,2.f})hoop(s,top-Y*j*19,X*(229+j*.4f),Z*(229+j*.4f),j?2.8f:8.9f,j?brass:metal,METAL,156,12);
    for(int i=0;i<71;++i){
        float a=tau*i/71;
        s.egg({232*sn(a),1,232*cs(a)},{3.4f,3.4f,3.4f},brass,METAL,9,6);
    }
    quad(s,{0,-101,0},X*1523,Z*1374,ebony,WALL,24,26);
}
void draw(Stage&s){
    Paddle p(s.t*143);
    float turn=s.t;
    V aim(.17f*p.x,1,8);
    V eye(223-439*turn,201+194*turn,342-140*turn);
    s.cam=View(s.W,s.H,eye,aim,1.012f+.086f*sn(pi*turn));
    s.shadows(868,V(-314,724,265),{},1.31f);
    s.def=ebony;
    vessel(s);press(s,p);wet(s,p);
    s.grid(295,253,SILK,[&](float a,float b){
        float u=2*a-1,v=2*b-1;
        float x=R*u*sqrt(1-.5f*sq(v)),z=R*v*sqrt(1-.5f*sq(u));
        V dye=p.dye(x,z,s.control);
        return Point(p.point(x,z),milk,dye.x,dye.z);
    });
    V key=unit(V(-.57f,1,.41f));
    s.develop([&](Surface a,int x,int y){
        V n=a.n,v=a.view;
        float nv=dot(n,v),l=dot(n,key);
        float vis=l>0?s.visibility(a.p+n*.47f,.52f):0;
        V refl=2*nv*n-v;
        float strip=S(.096f,.047f,abs(refl.z+.66f))*S(.02f,.33f,refl.y);
        float soft=pow8(satdot(refl,unit(V(.6f,1,-.8f))));
        float pin=pow16(satdot(n,unit(key+v)));
        if(a.mat==SILK||a.mat==GLASS){
            V col=a.mat==SILK?marbling(a.u,a.v):a.c;
            float volume=.60f+.25f*pos(l)*vis+.13f*pos(n.y);
            float shine=.125f*strip+.078f*soft+.41f*pow4(pin)*vis;
            V c=col*volume+milk*shine+V(8,8,14)*sq(1-pos(n.y));
            c=mix(c,deep,.47f*pow4(1-nv));
            if(a.mat==SILK){
                float ring=len({a.p.x,a.p.z});
                c=mix(c,metal,.62f*S(206,220,ring));
                V o=p.frame.inverse(a.p),r=V(dot(refl,p.frame.x),dot(refl,p.frame.y),dot(refl,p.frame.z));
                float t=-o.x/r.x;
                V q=o+r*t;
                if(t>0&&abs(q.z)<112&&q.y>0&&q.y<92){
                    float rod=max(S(.29f,.13f,tor(q.z/pitchT)),S(51,63,q.y));
                    c=mix(c,metal,.45f*rod*S(137,9,t));
                }
            }
            if(a.mat==GLASS)c=mix(c,milk,.73f*pin);
            return c;
        }
        if(a.mat==WALL){
            float grainy=grain(a.p.x*.44f,a.p.z*.013f);
            return V(40,23,20)+V(27,13,10)*grainy;
        }
        float shine=.63f*strip+.36f*soft+.72f*pow4(pin);
        V c=a.c;
        if(a.mat==STEEL)c=mix(c,brass,.32f);
        if(a.mat==CLOTH){
            float ring=.5f+.5f*sn(.8f*a.u+grain(a.u*.22f,a.v*.018f)*6);
            c=mix(ebony,metal,.4f+.33f*ring);
            shine*=.18f;
        }
        return mix(ebony,c,.37f+.57f*vis*pos(l))+milk*(shine*(.4f+.6f*vis)) +brass*.18f*pow4(1-nv);
    });
    auto soft=s.blur(s.color,max(1,s.w/242),2);
    for(int y=0;y<s.h;++y)for(int x=0;x<s.w;++x){
        int i=y*s.w+x;
        V c=s.color[i];
        float v=sq(2.f*x/s.w-1)+sq(2.f*y/s.h-1);
        c=mix(c,soft[i],.035f+.29f*S(.91f,1.72f,v));
        s.color[i]=c*(1.02f-.076f*v)+white*(randpm(x,y)*3.f);
    }
}
}
