#pragma once
#include "figure.hpp"
namespace shigure {
using namespace art;
enum {FaceID=1,Hair,Eye,Coat,Sleeve,Braid,Straw,Tie,Handle,Rib,Silk,Disk,Paper,Rain,Runoff,Hull,Timber,Lamp,Bale,Bridge,Sea=100,Wake,Hill,Harbor,Roof,Sky,Sun,Cloud,Far,Flame};
const V sumi=rgb(0x211e2a),blue=rgb(0x213969),azur=rgb(0x146882),sea=rgb(0x1d617a),persimmon=rgb(0xe34627),crimson=rgb(0xaf2221),ochre=rgb(0xe0ad63),
        paper=rgb(0xffefc8),mist=rgb(0xa7c7bc),charcoal=rgb(0x253144),pine=rgb(0x483331),skin=rgb(0xf1b480);
struct Gust{
    Frame shaft,whole;
    float toss,up,catching,drain,lean;
    Gust(float t){
        up=S(.172f,.324f,t);toss=S(.216f,.635f,t);
        catching=S(.451f,.592f,t);drain=S(.718f,.912f,t)-.181f*S(.923f,1,t);
        lean=window(.472f,.629f,.657f,.883f,t);
        float dip=g(t,.647f,.084f);
        float shelter=.285f+1.108f*cs(.51f+.077f*sn(t*13))*cs(.195f+.057f*sn(t*17));
        V p={-.91f+.286f*toss-.047f*drain-.274f*::g(t,.418f,.066f),
            mix(shelter,1.763f,up)-.878f*catching-.133f*dip+.024f*drain,
            .176f-.286f*toss-.058f*drain+.181f*::g(t,.418f,.081f)};
        shaft=pose(p,-.172f+.291f*toss,.51f-.078f*toss+.339f*drain+.077f*sn(t*13),
            .195f+.057f*sn(t*17)+2.592f*toss-.111f*drain);
        whole=pose({-1.94f+4.028f*t,.043f*sn(11*t),-.029f*sn(6*t)},.324f-.383f*t,.018f*sn(9*t),.024f*sn(13*t));
    }
    V hub(float u){return shaft(0,-u,0);}
};
void wagasa(Stage&s,Gust g){
    V apex=g.shaft.p,stem=g.hub(1.09f);
    cylinder(s,apex,stem,.014f,.018f,ochre,Handle);
    cylinder(s,g.hub(.827f),g.hub(1.112f),.026f,.022f,pine,Handle);
    for(int j=0;j<9;j++)cylinder(s,g.hub(.836f+.031f*j),g.hub(.848f+.031f*j),.03f,.03f,ochre,Handle,8);
    const int ribs=36;
    float gust=sn(26*s.t)*window(.14f,.224f,.429f,.64f,s.t);
    auto top=[&](float a,float r){
        float hem=.012f*sq(sn(a*ribs*.5f));
        float y=-.092f*r-.247f*sq(r)+hem*r-.031f*sq(r)*sn(a*3+.66f)*gust;
        return g.shaft(orient(a,y,(.844f-hem)*r));
    };
    for(int i=0;i<ribs;i++){
        auto rib=[&](float u){return top(i*tau/ribs,u)-g.shaft.y*.007f;};
        s.grid(4,19,Silk,[&](float u,float v){float a=tau*(i+u)/ribs;return Point(top(a,v),i%2?persimmon:rgb(0xea4828),a/tau,v);});
        cord(s,rib,.005f,.0034f,pine,Rib,14,5);
        s.stick(g.hub(.369f),rib(.56f),.0032f,ochre,Handle,5);
        orb(s,rib(1),{.009f,.016f,.011f},sumi,Rib,6,g.shaft);
    }
    for(float r:{.293f,.318f,.772f,.822f,.916f,.942f,.997f})for(int k:{-1,1})
        cord(s,[&](float u){return top(u*tau,r)+g.shaft.y*(.004f*k);},r==.997f?.008f:.0038f,r==.997f?.008f:.0038f,r<.35f?ochre:r>.92f?sumi:paper,Disk,144,5);
    cylinder(s,g.hub(.063f),g.hub(-.048f),.069f,.043f,sumi,Disk,20);
    orb(s,g.hub(-.039f),gray(.037f),ochre,Disk,10);
    for(int j=0;j<12;j++){
        float a=j*tau/12;
        for(int k:{-1,1}){
            cord(s,[&](float u){float w=a+.075f*sn(u*tau)*k;return top(w,.791f+.099f*sn(u*pi))+g.shaft.y*.007f*k;},.0031f,.0028f,paper,Disk,16,4);
        }
    }
    float flow=window(.598f,.72f,.879f,1.025f,s.t);
    if(flow>.001f)for(int j=-4;j<=4;j++){
        float angle=atan2f(-g.shaft.x.y,-g.shaft.z.y)+.049f*j+.021f*sn(j+33*s.t);
        auto sheet=[&](float u){
            float age=(.328f+.079f*randpm(j,12)+.049f*sn(34*s.t+j))*u*flow,old=s.t-age/5.96f;
            Gust before(old);
            V rim=before.shaft(orient(angle,-.339f,.842f));
            float tremor=sn(19*u+j+39*s.t);
            V fall=before.shaft.dir(orient(angle,.061f,.574f))*age+V(.097f*age+.018f*u*sn(17*s.t+u*3+j),-4.87f*age*age,.384f*age+.018f*tremor);
            return g.whole.inverse(before.whole(rim+fall)+X*(4.028f*(s.t-old)));
        };
        float w=(.015f-.0023f*abs(j))*flow;
        s.tube(14,5,Runoff,j%2?paper:mist,sheet,[&](float u){return w*(1-.722f*u)*(.762f+.273f*sn(u*26+j-31*s.t));});
        orb(s,sheet(1),{w*.61f,w*2.31f,w*.61f},paper,Runoff,6);
    }
    // Water leaves individual bamboo tips with a short delay, in the world frame at release.
    for(int i=0;i<107;i++){
        float release=.642f+noise(i)*.348f,age=(s.t-release)*5.96f;
        if(age<0||age>.69f)continue;
        Gust old(release);float a=atan2f(-old.shaft.x.y,-old.shaft.z.y)+randpm(i,14)*.28f;
        V tip=old.shaft(orient(a,-.34f,.845f));
        V start=g.whole.inverse(old.whole(tip)+X*(4.028f*(s.t-release)));
        V speed=old.shaft.dir(orient(a,.12f,.692f));
        V air=V(.097f,-.077f,.236f);
        auto fall=[&](float u){
            float t=age+min(.09f,age)*u;
            return start+(speed+air)*t-Y*(4.9f*t*t);
        };
        if(fall(0).y<.05f)continue;
        cord(s,fall,.004f,.009f,paper,Runoff,6,5);
    }
}
struct Porter{
    Stage&s;Gust g;float t,bend,look,follow;
    Frame body,head;
    Porter(Stage&s,Gust g):s(s),g(g),t(s.t){
        bend=.088f*sn(t*8)+.177f*window(.02f,.176f,.226f,.291f,t)+.231f*g.lean+.116f*g.drain;
        look=S(.092f,.341f,t);follow=g.toss;
        V hip={.512f-.137f*g.lean-.094f*g.drain,1.091f-.426f*bend,-.026f};
        body=pose(hip,-.896f-.214f*look,.129f+bend,-.05f+.064f*sn(t*11));
        V eye=body(0,.673f,.116f);
        V target=unit(g.shaft.p-eye);
        head=pose(eye,-.91f-.269f*look,-.021f-.638f*target.y+.206f*g.lean,-.103f*sn(11*t));
    }
    void robe(){
        for(int k:{-1,1}){
            V a=body(.093f*k,0,0),foot={.562f+.184f*k,.344f,.043f+.152f*k};
            V knee=ik(a,foot,k<0?V(.018f,0,-1):body.z+body.x*(k*.27f),.411f,.413f);
            limb(s,a,knee,body.x,.119f,.091f,.023f,blue,Coat);
            orb(s,knee,gray(.092f),blue,Coat);
            limb(s,knee,foot,body.x,.079f,.046f,.016f,mid(),Tie);
            for(int j=1;j<=4;j++)cylinder(s,mix(knee,foot,j*.184f),mix(knee,foot,j*.184f+.023f),
                .089f-.007f*j,.089f-.007f*j,ochre,Braid,12);
            V boot=foot+V(-.047f,-.036f,.029f);
            orb(s,boot,{.065f,.046f,.132f},pine,Timber,16,pose({},-.95f));
            orb(s,boot-Y*.034f,{.071f,.013f,.137f},sumi,Timber,16,pose({},-.95f));
        }
        s.grid(36,22,Coat,[&](float u,float v){
            float a=tau*u,h=-.236f+.785f*v;
            float w=knots(v,{.306f,.257f,.195f,.174f,.196f,.213f,.218f,.096f});
            float r=w*(1+.039f*sn(13*a+9*v));
            return Point(body(r*sn(a),h,.751f*r*cs(a)-.133f*sq(1-v)),blue,u,v);
        },true);
        for(int j=1;j<2;j++)s.grid(32,6,Braid,[&](float u,float v){
            float a=tau*u,h=.052f+.113f*v;
            return Point(body(.19f*sn(a),h+.01f*cs(a*3),.157f*cs(a)-.027f),j?ochre:persimmon,u,v);
        },true);
        for(int k:{-1,1})s.grid(4,12,Tie,[&](float u,float v){
            float x=k*(.126f-.166f*v+.036f*u);
            return Point(body(x,.51f-.279f*v,.104f+.032f*sn(v*pi)),paper,u,v);
        });
        orb(s,body(.138f,.061f,-.142f),{.119f,.06f,.091f},ochre,Braid,15,body);
        limb(s,body(0,.41f,0),head(0,-.064f,-.025f),body.x,.081f,.063f,.003f,skin,FaceID);
        Face f;f.femme=false;f.skin=skin;f.hair=sumi;f.grin=.03f+.44f*g.drain;f.open=.81f*window(.226f,.341f,.57f,.639f,t);
        f.wide=.69f+.39f*look-.68f*g.lean;f.look=-.49f;f.up=.42f-.68f*follow;f.lift=.56f*look;
        f.sculpt(s,head);
        Local local(s,head);
        for(int k:{-1,1}){
            cord(s,[&](float u){
                return V(k*(.005f+.044f*u),-.057f-.014f*sq(u),.108f-.024f*u);},.006f,.0028f,sumi,Hair);
            cord(s,[&](float u){return V(k*(.103f-.103f*sq(u)),.049f-.202f*u,.03f+.032f*u);},.0041f,.0031f,sumi,Hair);
        }
        Local hat(s,pose({-.011f,.062f,-.028f},.08f,-.213f,.112f));
        s.grid(48,9,Straw,[&](float u,float v){
            return Point(orient(tau*u,.181f*(1-v),.316f*v),ochre,u,v);
        },true);
        cord(s,[&](float u){return orient(tau*u,0,.316f);},.0071f,.0071f,pine,Braid,47,5);
        for(int i=0;i<18;i++)s.stick({0,.181f,0},orient(i*tau/18,-.003f,.315f),.0026f,pine,Rib,4);
        cylinder(s,{0,.148f,0},{0,.189f,0},.067f,.041f,pine,Disk,12);
    }
    static V mid(){return rgb(0x31596f);}
    void reach(int k){
        V sh=body(.176f*k,.469f,.063f*S(.234f,.471f,t));
        V rest=body(k*.239f,-.08f,.189f);
        float catchUp=S(k>0?.405f:.474f,k>0?.552f:.659f,t);
        V grasp=g.hub(k>0?.794f:.956f);
        V ready=body(k*.223f,.574f,.532f);
        float reach=S(.225f,.382f,t);
        V grip=mix(mix(rest,ready,reach),grasp,catchUp);
        V wrist=grip-unit(grip-sh)*.086f;
        wrist=sh+unit(wrist-sh)*min(.599f,len(wrist-sh));
        V elbow=ik(sh,wrist,k*body.x*.825f-body.y,.312f,.292f);
        limb(s,sh,elbow,body.z,.113f,.077f,.039f,blue,Sleeve);
        orb(s,sh,gray(.107f),blue,Sleeve);
        orb(s,elbow,gray(.089f),blue,Sleeve);
        limb(s,elbow,wrist,body.x,.069f,.033f,.009f,skin,FaceID);
        cylinder(s,elbow,mix(elbow,wrist,.238f),.101f,.097f,azur,Tie,22);
        cylinder(s,mix(elbow,wrist,.166f),mix(elbow,wrist,.207f),.102f,.099f,paper,Tie,22);
        hand(s,axes(wrist,g.shaft.y,grip-wrist),skin,FaceID,.11f+.79f*catchUp,k,.28f-.182f*catchUp);
    }
    void run(){robe();reach(-1);reach(1);}
};
void hull(Stage&s){
    auto gunwale=[](float u,float v,float side){
        float f=u*2-1,span=pos(1-sq(f));
        return V(2.473f*f,.292f+.412f*sq(f)*sq(f)-.427f*v,.526f*side*(.89f+.111f*(1-v))*sqrt(span));
    };
    for(int k:{-1,1}){
        s.grid(66,8,Hull,[&](float u,float v){return Point(gunwale(u,v,k),rgb(0x9c623e),u,v);});
        for(int j=0;j<4;j++){
            cord(s,[&](float u){return gunwale(u,j*.232f,k);},j?.009f:.026f,j?.009f:.026f,j?pine:ochre,Timber,58,6);
        }
        for(int j=0;j<17;j++){
            float u=(j+.3f)/17;
            s.stick(gunwale(u,.031f,k),gunwale(u,.807f,k),.012f,pine,Timber,5);
        }
    }
    s.grid(36,6,Hull,[&](float u,float v){return Point(gunwale(u,.07f,2*v-1),ochre,u,v);});
    for(int k:{-1,1})for(int j=0;j<3;j++){
        V p={k*(1.329f+.261f*j),.303f+.041f*j,-.123f};
        cylinder(s,p,p+Y*.272f,.178f,.192f,ochre,Bale);
        for(int i=0;i<4;i++)cylinder(s,p+Y*(.061f*i+.021f),p+Y*(.061f*i+.032f),.199f,.199f,pine,Braid);
        for(int i=0;i<11;i++)s.stick(p+orient(i*tau/11,0,.183f),p+orient(i*tau/11,.277f,.19f),.008f,pine,Braid,4);
    }
    V p={1.978f,.446f,.17f};
    cylinder(s,p,p+Y*.784f,.021f,.018f,sumi,Timber);
    s.stick(p+Y*.772f,p+Y*.772f-X*.337f,.019f,pine,Timber);
    V lamp=p+Y*.522f-X*.264f;
    s.stick(lamp,lamp+Y*.241f,.007f,sumi,Timber);
    orb(s,lamp,{.113f,.164f,.113f},rgb(0xf56c38),Lamp,20);
    for(int k:{-1,1})cylinder(s,lamp+Y*.139f*k,lamp+Y*.169f*k,.065f,.066f,sumi,Disk,12);
}
void estuary(Stage&s,Gust g){
    // Water is a single travelling relief under the skiff.
    float t=s.t;
    s.grid(96,69,Sea,[&](float u,float v){
        float x=(u-.5f)*29,z=-18+v*23.64f;
        float y=.022f*sn(x*5+z*8-9*t)+.016f*sn(z*18+x*3+7*t);
        return Point({x,y,z},sea,x,z);
    });
    for(int j=0;j<3;j++)for(int k:{-1,1}){
        V p=g.whole(2.22f,.022f,0);
        s.grid(39,5,Wake,[&](float u,float v){
            V q=g.whole(2.243f-4.88f*u,.058f+.021f*sn(28*u-12*t),k*(.136f+.67f*sqrt(u)+j*.13f+.045f*sn(28*u-18*t+j)));
            return Point(q+Z*(.037f*k*v*sn(pi*u)),paper,u,v);
        });
    }
    for(int i=0;i<143;i++){
        R r{491+64*i};
        float q=frac(r()-.733f*t),kk=i%2?1:-1;
        V wp=g.whole(1.43f+q*.906f,.05f,.391f*kk*(1-q)+r(-.138f,.138f));
        wp.y+=r(.015f,.164f)*sn(pi*q);
        orb(s,wp,{.025f,.012f,.014f},paper,Wake,6);
    }
    s.grid(32,14,Sky,[&](float u,float v){return Point({(u-.5f)*71,24*(v-.192f),-37},paper,u,v);});
    orb(s,{7.24f,5.606f,-29},{1.461f,1.461f,.184f},rgb(0xffdf9a),Sun,48);
    for(int j=0;j<4;j++){
        s.grid(99,4,Hill,[&](float u,float v){
            float x=(u-.5f)*44,y=3.813f-.788f*j+1.332f*sn(x*.329f+j*.91f)+.183f*sn(x*1.668f)+.363f*cs(x*.96f+j);
            y+=3.24f*::g(x,-6.1f,3.03f)*(j==0);
            return Point({x,mix(-.214f,y,v),-26.2f+3.19f*j},mix(mist,blue,.094f+.187f*j),u,v);
        });
    }
    for(int i=0;i<36;i++){
        R r{3221+34*i};
        V p={-15+i*.94f+r(-.146f,.139f),.161f,r(-14.32f,-11.277f)};
        float h=r(.307f,.891f);
        box(s,p+Y*(h*.5f),{.528f,h*.5f,.47f},i%3?mist:rgb(0xb49779),Harbor);
        for(int k:{-1,1})s.grid(9,4,Roof,[&](float u,float v){
            float f=2*u-1;
            return Point(p+V(.659f*f,h+.315f-.333f*v+.107f*sq(f)*v,.636f*v*k),charcoal,u,v);
        });
        for(int j:{-1,1})box(s,p+V(j*.229f,h*.461f,.473f),{.124f,h*.247f,.01f},r()>.471f?ochre:sumi,Far);
    }
    box(s,{0,.04f,-14.042f},{22,.177f,3.407f},rgb(0x474453),Roof);
    box(s,{0,.206f,-10.668f},{22,.036f,.051f},ochre,Far);
    for(int j=0;j<2;j++){
        V p=j?V(-5.13f,0,-11):V(5.89f,0,-11.03f);
        for(int i=0;i<4;i++){
            float y=.317f+i*.553f;
            float width=.797f-i*.088f;
            box(s,p+Y*(y+.219f),{width*.59f,.239f,width*.51f},pine,Harbor);
            for(int k:{-1,1})s.grid(17,6,Roof,[&](float u,float v){
                float f=2*u-1;
                return Point(p+V(f*(width+.128f*v),y+.689f-.327f*v+.16f*sq(f)*v,.659f*v*k),charcoal,u,v);
            });
            for(int k:{-1,0,1})box(s,p+V(.269f*k,y+.25f,.524f*width),{.047f,.071f,.013f},ochre,Flame);
        }
        cylinder(s,p+Y*2.58f,p+Y*3.248f,.055f,.011f,pine,Roof,8);
        for(int i=0;i<4;i++)orb(s,p+Y*(2.64f+i*.126f),{.085f,.043f,.085f},pine,Roof,8);
    }
    for(int j=0;j<3;j++){
        V p={-1.29f+3.26f*j-.741f*t,.127f,-5.94f-j*1.73f};
        s.tube(26,7,Far,charcoal,[&](float u){return p+V((u-.5f)*2.03f,.127f*sq(u*2-1),0);},[](float u){return .144f*sn(pi*u);});
        s.stick(p,p+Y*1.485f,.018f,blue,Far,6);
        s.grid(15,13,Far,[&](float u,float v){return Point(p+V(.729f*u-.022f*v,.297f+1.129f*v-.189f*u,.233f*sn(pi*u)),mist,u,v);});
    }
}
void trestle(Stage&s){
    V p={-2.819f,0,1.864f};
    for(float z:{0.f,-3.716f}){
        V foot=p+Z*z;
        for(int k:{-1,1}){
            V post=foot+X*(.427f*k);
            cylinder(s,post-Y*.2f,post+Y*2.934f,.131f,.123f,pine,Bridge,10);
            for(int j=0;j<7;j++)cylinder(s,post+Y*(.42f+.042f*j),post+Y*(.46f+.042f*j),.148f,.148f,j%2?pine:ochre,Bridge,10);
            box(s,post+V(0,2.718f,0),{.112f,.141f,4.86f},pine,Bridge);
        }
        V p=foot;
        for(int k:{-1,1}){
            V a=p+V(k*-.49f,1.65f,0),b=p+V(k*.651f,2.713f,0);
            box(s,mix(a,b,.5f),{.073f,len(a-b)*.5f,.082f},pine,Bridge,axes({},X,a-b));
        }
    }
    for(int i=0;i<19;i++)box(s,{p.x,2.87f,-4.4f+.43f*i},{.772f,.061f,.209f},rgb(0x845944),Bridge);
}
void squall(Stage&s){
    R r{119};
    for(int i=0;i<1272;i++){
        float x=r(-5.78f,5.8f),y=r(0,5.3f),z=r(-5.325f,2.82f),w=r(.00137f,.00251f);
        float f=frac(y/5.3f-s.t*2.919f);
        V p={x+.412f*s.t-1.388f*f,5.3f*f,z};
        V delta=V(.479f,-1,.125f)*r(.107f,.372f);
        s.stick(p,p+delta,w,i%4?paper:charcoal,Rain,4);
    }
}
struct Block{
    Stage&s;
    Gust g;
    V grain(float a,float b,V c){
        float d=n2(13*a,3*b)+.45f*n2(29*a,6*b)+.16f*n2(a*86,b*19);
        return c+V(5,4.6f,3.2f)*d;
    }
    V bokashi(Surface h){
        V p=h.p,n=h.n,v=h.view,c=h.c;
        int m=h.mat;float a=h.u,b=h.v;
        float key=dot(n,unit(V(-.46f,.73f,.337f)));
        if(s.control)return c*(.72f+.32f*key)+V(21,26,28)*pos(n.y);
        if(m==Sky){
            V dusk=mix(rgb(0xffb471),rgb(0xf7d5a1),S(0,4.36f,p.y));
            dusk=mix(dusk,rgb(0x688999),S(3.14f,8.61f,p.y));
            return mix(dusk,blue,S(7.f,13.91f,p.y));
        }
        if(m==Sea){
            float wave=.31f*sn(3.5f*a+13*b+s.t*4)+.16f*sn(7.1f*a-47*b+7*s.t);
            float f=frac(b*3.72f+wave*.71f+.17f*sn(3*a+5*s.t)),z=sn(a*2+4.36f*b);
            V water=mix(rgb(0x5c9998),rgb(0x1b3761),S(-6.f,2.34f,b));
            water=mix(water,azur,S(-.17f,.328f,wave)*.46f);
            if(f<.118f+z*.083f)water=mix(water,sumi,.671f);
            if(f>.91f-.057f*sn(4*a+31*b))water=mix(water,mist,.32f+.254f*z);
            if(f>.833f&&abs(a-2.26f-.46f*b)<.547f+.178f*sn(b*39))water=ochre;
            V near=g.whole.inverse(p);water*=.69f+.31f*S(.24f,.796f,abs(near.z)+sq(near.x*.291f));
            return water;
        }
        if(m==Silk){
            float fan=.5f+.5f*cs(a*tau*36);
            V col=mix(rgb(0x8a1629),rgb(0xec4329),S(.031f,.573f,b));
            col=mix(col,rgb(0xff8b47),S(.48f,.85f,b));
            col=mix(col,crimson,S(.791f,1,b));
            col=mix(col,blue,S(.867f,.994f,b)*.566f+.31f*S(.267f,.052f,b));
            return grain(a*2,b,col*(.883f+.098f*fan+.074f*key));
        }
        if(m==Straw){
            float stripe=frac(a*52);
            V col=mix(ochre,paper,S(.38f,.82f,b)*.591f);
            if(stripe<.177f&&b>.22f)col=mix(col,pine,.36f);
            return col;
        }
        if(m==Lamp)return mix(rgb(0xed4728),rgb(0xffcb54),.5f+.5f*key)*(.84f+.16f*S(.26f,.28f,frac(b*24)));
        if(m==Coat||m==Sleeve){
            V col=mix(blue,azur,.43f+.42f*key);
            float x=a*11,y=b*7;
            float f=frac(y+.14f*sn(x*3.14f));
            if(f<.1f&&frac(x+.5f*floorf(y))<.81f)col=mist;
            return col;
        }
        if(m==FaceID)return key<-.029f?rgb(0xd08360):rgb(0xf2c795);
        if(m==Hill)return mix(c,mist,S(.06f,.88f,1-b)*.63f);
        if(m==Sun||m==Wake||m==Rain||m==Runoff||m==Rib||m==Flame)return c;
        if(m==Hull){
            V deck=g.whole.inverse(p);
            float shade=0;
            for(int k:{-1,1}){
                V d=deck-V(.515f+.184f*k,.261f,.072f+.152f*k);
                shade=max(shade,::g(d.z+.46f*d.x,0,.109f)*::g(d.x,0,.154f));
            }
            float board=frac(deck.z*7.1f+.014f*n2(8*deck.x,deck.z));
            V print=mix(pine,c,S(.813f,.083f,b));
            if(n.y>.85f)print=mix(rgb(0xb37d49),ochre,S(-.671f,.41f,deck.z))*(1-.35f*S(.082f,0,board));
            return grain(a,7*b,mix(print,sumi,.84f*shade));
        }
        if(m==Bridge)return grain(4*a,b,mix(rgb(0x212736),rgb(0x704334),S(.1f,.873f,key)));
        if(m==Bale&&frac(a*33)<.21f)return pine;
        return c*(key<-.06f?.75f:key<.44f?.89f:1.f);
    }
    void print(){
        s.raster<false>();
        int W=s.W,H=s.H;
        struct Cut{V col,n;float z;int id;};
        vector<Cut> cut(W*H);
        for(int y=0;y<H;y++)for(int x=0;x<W;x++){
            int i=x+y*W;auto h=s.hits[i];
            if(h.t<0){cut[i]={blue,Y,0,Sky};continue;}
            auto a=s.surface(h);
            cut[i]={bokashi(a),a.n,h.depth,a.mat};
        }
        s.color.assign(s.w*s.h,{});
        for(int y=0;y<H;y++)for(int x=0;x<W;x++){
            int i=x+y*W;
            auto& h=cut[i];int m=h.id;
            V col=h.col;
            if(!s.control&&x>6&&y>6&&x<W-6&&y<H-6){
                float pressure=n2(x*23.f/W,y*27.f/W);
                float width=clamp((1.18f+pressure*.384f)*W/1024,.8f,5.f);
                if(m>=100)width*=.69f;
                int r=clamp(int(width),1,5);
                float edge=0;
                if(m!=Rain&&m!=Runoff&&m!=Wake&&m!=Disk&&m!=Rib&&m!=Sun&&m!=Eye&&m!=Flame){
                    for(int k:{-r,r,-W*r,W*r}){
                        auto& other=cut[i+k];
                        if(other.id==Rain||other.id==Runoff||other.id==Wake)continue;
                        if(other.id!=m||abs(h.z-other.z)>.014f*max(h.z,.013f))edge=1;
                        if(m<100&&m!=Silk&&m!=Straw)edge=max(edge,S(.53f,.117f,dot(h.n,other.n)));
                    }
                    if(m==Sky||m==Sea||m==Hill)edge*=.39f;
                }
                auto warm=cut[i-r].col;
                col.x=mix(col.x,warm.x,.49f);col.z=mix(col.z,cut[i+W].col.z,.34f);
                col=mix(col,sumi,.934f*edge);
                float grain=n2(x*.277f,y*.322f)+n2(x*.044f,y*.227f)+.73f*randpm(x,y);
                col+=V(6.7f,6.1f,4.2f)*grain;
            }
            s.color[x/s.ss+(y/s.ss)*s.w]+=col*(1.f/(s.ss*s.ss));
        }
    }
};
void run(Stage&s){
    float t=s.t;
    Gust g(t);
    V focus=g.whole.p+V(-.136f,1.117f+.25f*sn(pi*t)-.289f*g.catching,0);
    V eye=focus+V(1.261f-1.532f*t,2.651f-2.087f*S(.033f,.407f,t)+.224f*g.catching,5.91f-1.046f*t);
    s.cam=View(s.W,s.H,eye,focus,1.044f+.041f*t);
    {Local frame(s,g.whole);hull(s);wagasa(s,g);Porter(s,g).run();}
    estuary(s,g);trestle(s);squall(s);
    Block{s,g}.print();
}
}
