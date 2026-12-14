#pragma once
namespace b{
using namespace kitchen;
constexpr V lacquer=rgb(0xe2462a),lip=rgb(0xefa640),cast=rgb(0x1b2029),bone=rgb(0xfff1c9);
constexpr float radius=360;
struct Clock{
    float t,h,hit,z,spin;
    V lag;
    Frame table;
    Clock(float frame):t(frame){
        h=S(20,39,t);float dt=pos(t-36);hit=S(30,38,t)*expf(-dt*.037f);
        float rise=S(0,97,-42+127*h+22);
        float angle=.093f*(1-rise)+hit*(.025f*sn(dt*.47f)-.011f*sn(dt*.67f));
        table=pose({0,-201*sn(angle),0},0,angle,-.014f*cs(.15f*t)*(1-h)+.011f*hit*sn(.41f*dt));
        float v=0;z=91;
        for(int i=0;i<int(t)*5;i++){
            float u=i*.2f-5,h=S(28,38,u);
            float accel=pos(sn(pi*lin(27,42,u)))*.57f+.028f*(1-h);
            v=pos(v+.2f*(accel-(h*.079f+.016f)));
            z+=.2f*v;
        }
        spin=(z-91)/183;
    }
    V wobble(int id)const{
        float u=t-36-id*.475f;
        float a=S(28,37,t)*expf(-.023f*pos(u));
        return V(8*a*sn(u*.40f+id*.73f),1.72f*a*cs(.51f*u),13.3f*a*sn(u*.421f));
    }
};
float edge(float a,int id){
    return 46.6f+3.75f*sn(3*a+id)+3.28f*sn(5*a+id*.7f)+1.8f*cs(9*a+id*2)+.91f*sn(18*a+id)+1.49f*sn(27*a+1.3f*id);
}
void egg(Stage&s,const Clock& c,int id){
    // Splayed albumen and a translucent lacy border beneath a free moving yolk.
    s.grid(104,14,CREAM,[&](float u,float v){
        float a=tau*u,r=v*edge(a,id);
        float x=r*sn(a),z=r*cs(a);
        float y=6.5f+4.01f*(1-p4(v))+1.3f*sn(4*a+id)*sn(pi*v)+1.2f*S(.75f,1,v)*sn(27*a+id)+.59f*ns(x*.411f,z*.29f);
        float crust=S(.783f,1,v+.026f*sn(23*a));
        return Point({x,y,z},mix(rgb(0xfff9e4),rgb(0xb8601c),crust*.91f),x+id*87,z);
    },true);
    for(int j=0;j<57;j++){
        float a=noise(j,id,5)*tau,r=edge(a,id)-noise(j,id,4)*6.8f;
        float k=.52f+1.77f*noise(j,id,3);
        s.egg({r*sn(a),7.21f,r*cs(a)},{k,k*.54f,k*.88f},j%3?rgb(0xffdfa0):rgb(0xc57324),GLINT,6,4);
    }
    V lag=c.wobble(id);
    float yk=20.6f;
    s.grid(42,19,EMBER,[&](float u,float v){
        float a=tau*u,p=v*pi*.5f,r=yk*cs(p)*(1+.038f*sn(4*a+id)+.024f*sn(7*a+v));
        V q=V(r*sn(a),13.5f*sn(p),r*cs(a))+lag*(.48f+.52f*sn(p));
        q.x*=1+.017f*lag.z;q.z*=1-.021f*lag.z;
        return Point(q+V(1.8f*cs(id),9.26f,2*sn(id)),mix(rgb(0xe5770a),rgb(0xffc40e),.27f+.67f*sn(p)),q.x,q.z);
    },true);
    for(int j=0;j<32;j++){
        float a=tau*noise(j,id,19),r=30+12*noise(j,id,18);
        V p={r*sn(a),9.8f-.55f*(r-30)/12,r*cs(a)};
        float k=.32f+.68f*noise(j,id,83);
        s.egg(p,{k,.49f,k*.71f},j%4?rgb(0x472617):rgb(0x627b22),MATTE,5,4);
    }
}
void plate(Stage&s,const Clock& c,int id){
    V lag=c.wobble(id);
    float arm=tau*id/12;
    float theta=arm+(s.control?.034f*randpm(id,27)+.018f*cs(id*4):0);
    float r=s.control?(id%2?289:211)+3*randpm(id,11):274;
    V p={r*sn(theta),.41f,r*cs(theta)};

    p+=lag*.11f;
    Local dish(s,pose(p,-arm*.21f,.005f*lag.z,.004f*lag.x));
    vector<V> profile={{0,1},{48,.8f},{50,2},{61,7},{67,13},{66,15},{64,16},{60,14},{55,8},{46,5.3f},{32,5.1f},{0,5}};
    s.grid(84,19,STEEL,[&](float u,float v){
        V q=cat(profile,v);
        return Point({q.x*sn(tau*u),q.y,q.x*cs(tau*u)},cast,u,v);
    },true);
    band(s,Y*15.73f,X*64.6f,Z*64.6f,.71f,rgb(0x896135),METAL,84,5);
    egg(s,c,id);
}
void cutlery(Stage&s,float a,bool fork){
    Local utensil(s,pose({0,fork?12.f:5.f,0},a,.02f));
    rounded(s,{0,0,29},{10,3.9f,41},.42f,rgb(0x761c18),HAIR,20,11);
    for(float z:{13.f,49.f})rod(s,{0,3,z},{0,4.11f,z},2.2f,gray(207),METAL,10);
    rounded(s,{0,0,74},{6,2.7f,28},.48f,gray(169),METAL,16,9);
    if(fork){
        rounded(s,{0,1,105},{16,2.9f,12},.41f,gray(200),METAL,22,9);
        for(int j=0;j<4;j++)s.tube(13,6,METAL,gray(199),[&](float u){return V((j-1.5f)*9,3+2*sn(pi*u),113+41*u);},[&](float u){return 3.2f*(1-.81f*u*u);},Y);
    }else{
        s.grid(18,6,METAL,gray(181),83,16,[&](float u,float v){return V(-8+v*(24-16*p8(u)),2*sn(pi*v),83+88*u);});
    }
}
void bacon(Stage&s,const Clock& c){
    float z=c.z;
    float twist=.19f+1.34f*smooth(sat(c.spin)),a=1.37f*g(c.t,44,12);
    Local food(s,pose({-19+20*c.spin,3.8f,z},twist));
    auto ribbon=[&](float u,float v){
        float w=(2*v-1)*(20.41f+1.7f*sn(u*14)+1.2f*cs(36*u));
        float bend=14.5f*sn(4*u+1)+4.1f*sn(13*u)+1.3f*cs(36*u+v*8);
        float h=3.2f*sn(7*pi*u+.91f*sn(v*5)+a)+1.3f*sn(29*u-v*9);
        return V(w+bend,h+2.1f*sq(2*v-1)+3.5f*p4(2*u-1),(u-.5f)*136+2*cs(13*v));};
    auto colour=[](float u,float v){
        float r=v+.026f*sn(26*u+v*7)+.038f*cs(9*u-v*8)+.018f*ns(24*u,13*v);
        float fat=S(.17f,.12f,r)+window(.36f,.4f,.56f,.605f,r)+window(.68f,.705f,.712f,.738f,r)+S(.86f,.93f,r);
        return mix(rgb(0xb03017),rgb(0xffbd78),sat(fat));
    };
    s.grid(112,36,WAX,[&](float u,float v){return Point(ribbon(u,v)+Y*3,colour(u,v),u,v);});
    for(int d=0;d<2;d++)s.grid(81,3,WAX,[&](float u,float v){
        return Point(ribbon(u,d)+Y*(3*v),colour(u,d)*.71f,u,d);});
}
void table(Stage&s,const Clock& c){
    Local top(s,c.table);
    rod(s,{0,-35,0},{0,0,0},radius,lacquer,CLOTH,160);
    disk(s,{0,-.33f,0},X*357,Z*357,lacquer,CLOTH,49);
    plane(s,{0,-.48f,0},X*249,Z*249,lacquer,CLOTH);
    for(float y:{-4.f,-27.f})band(s,Y*y,X*radius,Z*radius,4,lip,METAL,136);
    band(s,{},X*352,Z*352,2.4f,lip,METAL,128);
    for(float r:{184.f,193.f})band(s,{},X*r,Z*r,1.54f,lip,METAL,110);
    for(int j=0;j<60;j++){
        float a=tau*j/60;
        V u={sn(a),0,cs(a)};
        rod(s,u*(j%5?172:164)+Y,u*181+Y,j%5?1.31f:2.6f,lip,METAL,7);
    }
    for(int j=1;j<=11;j++)plate(s,c,j);
    for(int j=0;j<3;j++){
        V p={272*sn(j*tau/3),-35,272*cs(j*tau/3)};
        rod(s,p,p-Y*(j==0?94:133),31,cast,STEEL,18,22);
        band(s,p-Y*(j==0?87:128),X*23,Z*23,4,lip,METAL,22);
    }
    cutlery(s,-2.15f,true);cutlery(s,2.05f,false);
    rod(s,Y*4,Y*21,12,lip,METAL,28);
    disk(s,Y*21.2f,X*6,Z*6,cast,STEEL);
    bacon(s,c);
}
void wedge(Stage&s,const Clock& c){
    float left=42-127*c.h;
    Local l(s,pose({left,-173,272}));
    for(float d:{-1.f,1.f})s.grid(13,4,MATTE,rgb(0xc57431),130,44,[&](float u,float v){
        return V(u*133,44*S(0,.73f,u)*v,35*d);});
    s.grid(13,2,MATTE,rgb(0xffc36c),130,70,[&](float u,float v){
        return V(u*133,44*S(0,.73f,u),35*(2*v-1));});
    box(s,{122,21.7f,0},{13,21.7f,34.7f},rgb(0xdd8431),MATTE);
    float retreat=S(40,68,c.t)+.126f*(1-S(0,18,c.t));
    Local waiter(s,pose({146+863*retreat,28,0},.09f,-.04f,.19f*retreat));
    s.egg({52,5,0},{44,29,41},bone,CREAM);
    float grip=window(3,20,42,58,c.t);
    for(int j=0;j<3;j++)band(s,{79+j*3.f,4,0},Y*25,Z*35,1.55f,gray(164+j*15),MATTE);
    for(int i=0;i<4;i++){
        float z=(i-1.5f)*18.f;
        s.egg({-1,-3.f-6*grip,z},{8.6f,11,8.8f},bone,CREAM,13,8);
        s.tube(20,9,CREAM,bone,[&](float u){
            return cubic(V(48,18,z),V(14,33-3*grip,z),V(-8,24,z),V(-2,-8-6*grip,z),u);
        },[&](float u){return (9.8f+1.5f*sn(8*u))*sqrt(sat(min(u,1-u)*8));});
    }
    s.egg({47,2,31},{27,20,18},bone,CREAM);
    s.tube(24,10,CREAM,bone,[&](float u){
        return cubic(V(57,2,31),V(31,13,48),V(16,8,39),V(-3,1-5*grip,32),u);
    },[&](float u){return (16-4*u)*sqrt(sat(min(u,1-u)*9));});
    rod(s,{88,3,0},{125,3,0},38,bone,CREAM,22);
    rod(s,{112,1,0},{1190,11,0},49,cast,MATTE,24,64);
    for(int j=0;j<3;j++)s.egg({128+18.f*j,7,48},{6,6,3},lip,METAL,12,7);
}
void run(Stage&s){
    Clock c(s.t);float t=s.t;
    Set k{s};k.lamp(774,{-571,892,479},{0,0,0},1.13f,1320);
    float a=S(21,68,t),tilt=-.02f+1.59f*a;
    V aim={(62-37*c.h)*(1-a),-88*(1-a),272*(1-a)};
    V eye=aim+V(-39*(1-a),(317+795*a)*sn(tilt),(317+795*a)*cs(tilt));
    s.cam=View(s.W,s.H,eye,aim,.656f+.139f*a,{0,cs(tilt),-sn(tilt)});
    s.def=rgb(0x1c4549);
    plane(s,{0,-174,0},X*1710,Z*1700,rgb(0x388f92),WALL,20,20);
    table(s,c);wedge(s,c);
    k.finish([&](Surface q,float vis,float ao,int x,int y){
        V base=q.c;
        if(q.mat==WALL){
            float d=rad(q.p.x,q.p.z);
            float f=frac((q.p.x+q.p.z)/167),r=frac((q.p.x-q.p.z)/167);
            V c=mix(rgb(0x236474),rgb(0x2c7c85),float((f<.5f)==(r<.5f)));
            c*=.87f+.15f*ns(q.p.x*.039f,q.p.z*.04f)+.12f*ns(q.p.x*.46f,q.p.z*.53f);
            return k.shade(q,c,vis,ao*(.48f+.51f*S(271,553,d)),.04f,.02f);
        }
        if(q.mat==MATTE&&q.c.x>161&&q.c.y<214&&q.p.y<-80){
            float a=marble(q.u*.06f,q.v*.09f),b=ns(.05f*q.u,.73f*q.v+.57f*a);
            return k.shade(q,base*(.9f+.18f*b+.1f*sn(q.v*3+.31f*q.u+3*a)),vis,ao,.21f,.11f);
        }
        if(q.mat==STEEL)return k.shade(q,q.c,vis,ao,.18f,.07f);
        if(q.mat==METAL){
            V r=reflect(-q.view,q.n);
            float glint=.59f+.39f*sn(r.x*5+r.y*6)+.31f*S(.25f,.59f,r.y);
            return q.c*(glint*(.71f+.29f*vis))+gray(92*windowLight(r,k.sun,.51f,.32f));
        }
        if(q.mat==CLOTH){
            V p=c.table.inverse(q.p);
            float a=ns(p.x*1.41f,p.z*1.31f),r=rad(p.x,p.z);
            base*=.94f+.071f*a+.075f*ns(p.x*.044f,p.z*.047f);
            float shadow=g(r,274,53)*(1-g(p.x,0,85)*g(p.z,274,128));
            return k.shade(q,base,vis,ao*(1-.59f*shadow),.091f,.032f);
        }
        if(q.mat==EMBER){
            float fuzz=ns(q.u*.77f,q.v*.63f);
            q.n=unit(q.n+V(.034f*fuzz,.02f,.024f*fuzz));
            return k.shade(q,base,vis,ao,.25f,.69f,.68f);
        }
        if(q.mat==CREAM){
            V tint=base*(.941f+.049f*ns(q.u*.91f,q.v*.75f));
            if(q.p.y>-77&&q.u!=0){
                int n=int(floorf((q.u+43)/87));
                V l=c.wobble(n);
                tint*=1-.21f*g(rad(q.u-n*87-.53f*l.x,q.v-.53f*l.z),20,4.7f);
            }
            return k.shade(q,tint,vis,ao,.14f,.17f,.39f);
        }
        if(q.mat==WAX){
            float n=ns(q.u*98,q.v*37),b=ns(q.u*14,q.v*18);
            q.n=unit(q.n+V(n,b,-n)*.16f);
            return k.shade(q,base*(1+.13f*n+.16f*b),vis,ao,.41f,.52f,.24f);
        }
        return k.shade(q,base,vis,ao,.23f,.16f);
    });
    k.lens(len(aim-eye),69+144*a,27,.04f,.069f);
}
}
