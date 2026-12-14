#pragma once
namespace c{
using namespace kitchen;
constexpr V porcelain=rgb(0xf6f2ed),sumi=rgb(0x161016),red=rgb(0xb51b11),broth=rgb(0x8a3c0b),gilt=rgb(0xf7be46);
constexpr float level=64;
struct Broth{
    float t,lift,drop,swish,shiver;
    V tip,base;
    Broth(float f):t(f),lift(S(12,79,t)),drop(sq(lin(85,108,t))),swish(sn(6.3f*lift)),shiver(sn(.163f*t)){
        tip={-61+112*lift+16*swish+11*shiver*lift,level-5+145*lift+5*shiver*lift,-5+25*lift+7*swish};
        base={-49+17*lift+12*sn(.09f*t),level,-12+21*lift};
    }
    V stroke(float q)const{
        return cubic(V(-44,level+1,13),V(-102,level,81),V(81,level+1,77),V(66,level,22),q);
    }
    float soup(float x,float z)const{
        V p=stroke(drop);float r=rad(x-p.x,z-p.z),s=rad(x-base.x,z-base.z);
        float pulse=window(86,99,108,137,t);
        float a=.69f*g(s,16,19)*sn(s*.54f-t*.37f)*(.42f+.58f*sn(lift*pi));
        a+=pulse*(1.46f*sn(r*.55f-.64f*t)*g(r,pos(t-104)*1.54f,19)+1.15f*g(r,0,9));
        return level+a+.26f*sn(.086f*x+.16f*z-.12f*t);
    }
};
void vessel(Stage&s,const Broth& b){
    vector<V> rim={{0,0},{30,0},{33,1},{36,6},{55,11},{74,20},{88,35},{97,56},{100,69},{99,72},{96,73},{94,69},{92,60},{87,42},{69,21},{0,8}};
    s.grid(144,47,CREAM,[&](float u,float v){
        V q=cat(rim,v);return Point({q.x*sn(tau*u),q.y,q.x*cs(tau*u)},porcelain,u,v);
    },true);
    band(s,Y*4,X*34,Z*34,2.4f,porcelain,CREAM,88);
    s.grid(156,79,WAX,[&](float u,float v){
        float r=93.6f*v,x=r*sn(tau*u),z=r*cs(tau*u);
        return Point({x,b.soup(x,z)+2.1f*S(.967f,1,v),z},broth,x,z);
    },true);
    band(s,Y*65,X*93.7f,Z*93.7f,1.38f,rgb(0xb06924),WAX,133);
    for(int j=0;j<29;j++){
        float a=noise(j,5)*tau,r=41+44*noise(j,1);
        V p={r*sn(a),0,r*cs(a)};
        if(p.z>12)continue;
        p.y=b.soup(p.x,p.z)+.41f;
        Local leaf(s,pose(p,a+.14f*b.shiver,.42f*randpm(j,4),.62f*randpm(j,8)));
        band(s,{},X*(4+3*noise(j,3)),Z*4.1f,1.33f,j%3?rgb(0x84a433):rgb(0xaec55d),FACE,18,6);
        band(s,Y*.76f,X*(4+3*noise(j,3)),Z*4.1f,.54f,rgb(0xd6d692),FACE,16,5);
    }
    for(int j=0;j<107;j++){
        float a=noise(j,83)*tau,r=53+39*noise(j,76);
        float x=r*sn(a),z=r*cs(a),sz=.46f+1.1f*noise(j,2);
        V p={x,b.soup(x,z)+.2f,z};
        if(j%4==0)s.egg(p,{sz*.78f,.56f,sz*1.46f},rgb(0xffdfad),MATTE,8,5,pose({},a+.54f));
        else s.egg(p,{sz,.39f,sz},j%2?rgb(0xf3760e):rgb(0x944704),WAX,8,5);
    }
}
void pair(Stage&s,const Broth& b){
    float gap=11-6.91f*S(0,16,b.t);
    for(int i:{-1,1}){
        V a=b.tip+V(-3,-2,i*gap);
        V axis=unit(V(1,.33f+.13f*i+.21f*cs(b.lift*pi),i*.09f-.1f));
        V end=a+axis*277;
        rod(s,a,end,2.22f,red,HAIR,24,5.73f);
        s.egg(a,{2.24f,2.21f,2.21f},red,HAIR,14,8);
        for(int j=0;j<4;j++){
            float d=59+3.9f*j,r=2.22f+3.6f*d/277;
            Frame f=along(axis);
            band(s,a+axis*d,f.x*r,f.z*r,j==2?.89f:.41f,gilt,METAL,24,7);
        }
    }
}
V blackPath(const Broth& b,float u,float idx,bool dry){
    float r=idx/23.f,a=idx*2.39996f;
    float x=b.tip.x,y=b.tip.y,z=b.tip.z;
    float split=sn(a),length=cs(a),twist=1.22f*u*sn(.08f*b.t+idx*.09f);
    float flare=sqrt(r)*(2+12*sn(pi*u)+4*sq(u));
    float pinch=4.2f+11*r;
    float lead=sn(b.t*.111f-4.5f*u);
    V top(x+pinch,y+.9f,z+.94f*split);
    V p=b.base;
    float overshoot=pos(b.lift-.51f)/.49f;
    bool tail=(int(idx)%6==4);
    p.y+=tail?(15+38*noise(idx,62))*overshoot:-13;
    p.z+=13*split;
    p.x+=10*length+(tail?33*overshoot:0);
    V start={x+12+9*b.swish,y-26-16*overshoot,z+5*split};
    V end={p.x+4+16*lead,p.y+43+7*length,p.z+9*split};
    V mid=cubic(top,start,end,p,u);
    if(dry){
        mid+=V(idx*3.41f,idx*.86f*(1-u),3.3f*length);
        mid.y=mix(level-4.6f+1.67f*length,mid.y,sat((y-level+6)/42));
        mid.z=mix(z,mid.z,u);
        return mid;
    }
    float flow=sat((y-level+6)/42);
    mid.y=mix(level-4.6f+1.67f*length,mid.y,flow);
    V braid={flare*cs(a+twist+.66f*sn(6*u)),0,flare*.53f*sn(a+twist+.66f*sn(6*u))};
    mid+=braid;
    mid.x+=u*(11*lead*overshoot+4*sn(u*6+a*.3f)*sn(pi*u));
    mid.x+=overshoot*sn(pi*u)*(24*sn(5.6f*u+.71f*sn(.111f*b.t-3*u)));
    mid.z+=4*sn(u*7+a)*sn(pi*u);
    return mid;
}
void noodles(Stage&s,const Broth& b){
    // Loops still submerged in the bowl carry the load into the lifting stroke.
    for(int j=0;j<17;j++){
        float start=-1.61f+.96f*noise(j,4),r=19+2.44f*j;
        s.tube(59,8,STEEL,sumi,[&](float u){
            float a=start+u*(4.4f+noise(j,2));
            float x=-18+(r+3*sn(5*a+j))*sn(a),z=-16+(.73f*r+7*sn(a*4+j))*cs(a);
            return V(x,b.soup(x,z)-.21f+1.14f*sn(3.41f*a+j)-11*p8(2*u-1),z);
        },1.81f);
    }
    for(int j=0;j<24;j++){
        float r=1.73f+.43f*noise(j,8);
        auto line=[&](float u){return blackPath(b,u,j,s.control);};
        s.tube(60,9,STEEL,sumi,line,r);
        s.egg(line(1),{r,r,r},sumi,STEEL,8,5);
        if(j%6==4){
            float u=frac(b.t/19.f+j*.141f);
            V p=line(1);p.y-=sq(u)*105;
            if(p.y>level+1)s.egg(p,{1.5f,1.83f+u,1.5f},rgb(0x9e4e11),WAX,9,5);
        }
    }
}
void ivory(Stage&s,const Broth& b){
    float settle=S(104,133,b.t);
    auto guide=[&](float u){
        float v=b.drop;
        if(u<=v){
            V p=b.stroke(u);p.y=b.soup(p.x,p.z)+1.78f+.62f*sn(16*u-b.t*.1f);
            p.z+=settle*1.13f*sn(u*16);
            return p;
        }
        V a=b.stroke(v),e=b.stroke(1);
        a.y=b.soup(a.x,a.z)+1.78f+.62f*sn(16*v-b.t*.1f);
        V top=mix(b.tip+V(7,2,4),e+Y*2,v);
        float q=(u-v)/(1-v);
        float amount=S(14,54,b.t);
        V h1=a+(V(-8,49*amount+5,14)+V(16*b.shiver,-8,0))*(1-v);
        V h2=top+V(31*amount,-43*amount,18)*(1-v);
        V p=cubic(a,h1,h2,top,q);
        p.y=mix(level-2.6f,p.y,S(13,26,b.t));
        p.z+=(22+5*sn(q*8))*sn(pi*q)*(1-v);
        return p;
    };
    s.tube(139,13,SILK,rgb(0xffe7ad),guide,2.64f);
    for(float u:{0.f,1.f})s.egg(guide(u),{2.66f,2.66f,2.66f},rgb(0xffe7ad),SILK,11,7);
    for(int j=0;j<17;j++){
        float t0=95+noise(j,1)*12,q=lin(t0,t0+11+7*noise(j,72),b.t);
        if(q<=0||q>=1)continue;
        V p=b.stroke(sq(lin(85,108,t0)));
        p+=V(randpm(j,4)*q*18,4*q*(1-q)*(9+21*noise(j,84)),randpm(j,7)*q*18);
        float r=.6f+1.05f*noise(j,2);
        s.egg(p,{r,r*(1.24f+abs(1-2*q)),r},rgb(0xc17522),WAX,10,6);
    }
}
void run(Stage&s){
    Broth b(s.t);float rise=S(1,81,s.t),back=S(88,132,s.t);
    V target={-14+24*rise,62+47*rise-5*back,0};
    V eye=target+V(38-67*rise,186-46*rise+99*back,392+79*rise-59*back);
    s.cam=View(s.W,s.H,eye,target,1.57f-.49f*rise+.029f*back,{-.045f,1,0});
    Set k{s};k.lamp(267,{-227,375,226},{0,102,0},1.19f,1340);
    k.ambient=.87f;k.sky={.79f,.85f,.97f};k.bounce={.81f,.69f,.57f};k.power=.66f;
    s.def=rgb(0xfffcf5);plane(s,{0,-.51f,0},X*1360,Z*1540,porcelain,WALL,6,12);
    vessel(s,b);int first=s.verts.size();
    pair(s,b);noodles(s,b);ivory(s,b);
    // A low resolution reflected pass from the underside of the broth surface.
    vector<V> reflection(s.w*s.h);
    {
        Stage ghost(s.w,s.h,1,s.t,'c');ghost.cam=View(s.w,s.h,eye,target,s.cam.lens/s.W,{-.045f,1,0});
        ghost.verts=s.verts;
        for(int i=first;i<int(ghost.verts.size());i++)ghost.verts[i].p.y=2*level-ghost.verts[i].p.y;
        for(auto f:s.tri)if(f.a>=first&&s.verts[f.a].p.y>level)ghost.tri.push_back(f);
        ghost.raster<false>();
        for(int i=0;i<s.w*s.h;i++){
            auto h=ghost.hits[i];if(h.t<0)continue;
            Material m=ghost.tri[h.t].mat;
            reflection[i]=m==STEEL?V(1,0,0):m==SILK?V(0,1,0):V(0,0,1);
        }
        reflection=ghost.blur(reflection,max(1,s.w/370),1);
    }
    k.finish([&](Surface q,float vis,float ao,int x,int y){
        V p=q.p,v=q.view,n=q.n,r=reflect(-v,n);
        if(q.mat==WALL){
            float shade=g(p.x,17,106)*g(p.z,-10,74);
            return mix(rgb(0xfffef9),rgb(0x857474),.57f*shade+.15f*shade*(1-vis)+.5f*g(p.x,0,46)*g(p.z,0,42));
        }
        if(q.mat==CREAM){
            V tint=mix(rgb(0xada5a0),rgb(0xfffbef),S(-.61f,.28f,n.y));
            tint*=1-.09f*g(p.y,0,11);
            return k.shade(q,tint,.71f+.29f*vis,ao,.14f,.18f);
        }
        if(q.mat==WAX){
            float shift=.5f+.23f*sn(p.x*.047f+p.z*.03f)+.15f*marble(q.u*.073f,q.v*.086f);
            V tint=q.c*V(.75f+.34f*shift,.69f+.34f*shift,.61f+.29f*shift);
            float glint=.24f*g(r.x,.37f,.24f)*g(r.y,.32f,.21f)+.43f*g(r.x,-.65f,.21f)*g(r.y,.27f,.2f)+.29f*g(r.y,.18f,.06f);
            int i=clamp(x+int(n.x*32),0,s.w-1)+s.w*clamp(y+int(n.z*38),0,s.h-1);
            V mask=reflection[i];
            V base=k.shade(q,tint*.84f,vis,ao,.36f,.38f,.56f)+V(196,159,96)*glint;
            return base*(1-.49f*mask.x)+V(69,56,44)*mask.y+V(30,8,1)*mask.z;
        }
        if(q.mat==STEEL){
            if(s.control)return k.shade(q,sumi,vis,ao,.019f,0,.061f);
            float thin=windowLight(r,{-.64f,.31f,.87f},.16f,.61f)+.46f*windowLight(r,{.74f,.15f,-.16f},.18f,.75f);
            float longLight=.11f+.84f*g(p.y,114+21*sn(.027f*p.x),12)+.52f*g(p.y,168+.39f*p.x,21);
            float coverage=.42f+.58f*vis;
            V base=k.shade(q,sumi,vis,ao,.16f,.06f,.09f);
            float wet=g(dot(n,v),.81f,.107f)*(n.x<.1f?1.f:.32f)*g(p.y,141,85);
            return base+V(204,202,211)*((.94f*thin+.67f*wet)*longLight*coverage)+V(107,97,101)*p8(pos(dot(n,unit(V(.87f,.29f,.27f)))))*longLight;
        }
        if(q.mat==SILK)return k.shade(q,q.c,vis,ao,.16f,.28f,.67f);
        if(q.mat==HAIR)return k.shade(q,q.c,vis,ao,.53f,.64f,.18f);
        return k.shade(q,q.c,vis,ao,.25f,.33f);
    });
    k.lens(len(eye-target)-13,47,38,.034f,.012f);
}
}
