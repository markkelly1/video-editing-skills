#include "space.hpp"
enum Mat{Asphalt=1,Lane,Shadow,Island,Obsidian,Teal,White,Pink,Orange,Silver,Enamel,
         Glass,Interior,Sconce,Counter,Seat,Bulb,Magenta,Tube,Sign,Arrow,Starburst,
         Palm,Ridge,Paint,Window,Lamp,Tail,Rubber,Amber,Glow,Spark};
struct Cue{
    float f,lit,chase,night,x,roll,turn;
    V eye,target,car;
    Cue(float f):f(f){
        float u=ramp(-17,165,f);
        lit=.099f+.89f*ramp(18,32,f)-.171f*gauss((f-35)/1.71f);
        night=ramp(0,117,f);
        chase=f*.216f;
        eye={-3.047f+3.569f*u,1.026f+.184f*u,11.957f-.44f*u};
        target={-.15f+.283f*u,2.046f+.089f*u,.076f};
        float k=clamp1((f-24)/95);
        x=-9.4f+10.723f*(1-powf(1-k,1.57f))+.042f*gauss((f-117)/4);
        turn=-.034f-.231f*ramp(84,119,f);
        roll=-.024f*gauss((f-115)/3.88f)+.012f*gauss((f-121)/4.136f);
        car={x,.292f,2.939f-.611f*ramp(45,117,f)};
    }
    V autoAt(V p)const{return car+ry(rz(p,roll),turn);}
};
struct Roadside:Mesh{
    Cue q;
    void terrain(){
        box({0,-.09f,-4.62f},{24,.18f,21.4f},Asphalt);
        box({0,-.09f,7.739f},{16,.18f,3.321f},Asphalt);
        for(int i=0;i<9;i++)box({-12+3.f*i,.003f,4.112f},{1.669f,.005f,.073f},Lane);
        rounded({1.762f,.062f,-.689f},{6.981f,.132f,4.032f},.057f,Island);
        box({-3.697f,.073f,.019f},{1.762f,.146f,1.278f},Island);
        for(int j=0;j<3;j++){
            int n=45;
            s.patch(n,1,Ridge+j+100,[&](float u,float v){
                float y=.352f+.43f*j+(.68f+.18f*j)*(1.21f+sinf(21*u+3*j)*.55f+1.312f*noise(u*17,j));
                return V((u-.5f)*74,-.59f+v*y,-11.847f-4.23f*j);
            },false);
        }
    }
    void palms(){
        auto palm=[&](V foot,float h,float lean){
            auto at=[&](float t){return foot+V(lean*t*(2-t),t*h,.193f*sinf(4*t));};
            for(int j=0;j<32;j++){
                float u=j/32.f;
                rod(at(u),at((j+1)/32.f),(.023f-.012f*u)*h,(.022f-.013f*u)*h,Palm,12);
            }
            V c=at(1);
            for(int k=0;k<13;k++){
                float a=turn*(k*.38196f+.026f*sinf(h));
                float size=h*(.211f+.062f*sinf(k*2.46f));
                float twitch=.018f*sinf(.071f*q.f+k);
                auto rail=[&](float t){
                    return c+size*(ring(a+twitch*t)*t+V(0,t*(1.623f+.513f*cosf(k*1.73f)-1.706f*t)));
                };
                tube(rail,.009f,Palm,18,6);
                for(int j=1;j<=15;j++){
                    float at=j/16.f;
                    V base=rail(at);
                    for(float side:{-1.f,1.f}){
                        V d=ring(a+.74f*side)+V(0,-.563f-.623f*at);
                        V end=base+size*d*(.234f*sinf(at*pi)+.052f);
                        s.patch(6,4,Palm,[&](float u,float v){
                            float w=size*.026f*(1.012f-v);
                            return mix(base,end,v)+w*(ring(a-.81f*side)*cosf(turn*u)+V(0,.22f*sinf(turn*u)));
                        });
                    }
                }
            }
        };
        palm({-8.37f,0,-5.247f},5.63f,.61f);palm({-7.662f,0,-5.33f},3.83f,.379f);
        palm({8.583f,0,-5.911f},6.311f,-1.178f);palm({7.852f,0,-5.112f},4.546f,-.43f);
    }
    void awning(){
        // The plated edges follow the change of pitch through both wings.
        V a(-1.733f,3.107f,1.061f),b(.362f,2.531f,1.061f),c(5.136f,3.947f,1.061f);
        auto eave=[&](V a,V b){
            for(int i=0;i<2;i++){
                V d(0,.083f-i*.203f,-2.11f);
                beam(a+d,b+d,.197f,4.284f,i==0?Teal:White);
            }
            auto trim=[&](float y,float z,float w,int m){
                V off={0,y,z};beam(a+off,b+off,w,.074f,m);
            };
            trim(.217f,.047f,.037f,Tube);
            trim(.082f,.061f,.127f,Teal);
            trim(-.069f,.068f,.099f,Magenta);
            trim(-.197f,.068f,.061f,Silver);
            for(int j=0;j<=8;j++){
                V p=mix(a,b,(j+.5f)/9);
                box(p+V(0,-.237f,-2.081f),{.033f,.046f,4.174f},Obsidian);
            }
        };
        eave(a,b);eave(b,c);
        for(float z:{.831f,-2.765f}){
            for(V x:{V(-.723f,.164f,z),V(3.694f,.164f,z)}){
                float v=x.x<0?2.623f:3.25f;
                V y=x+V(x.x<0?-.731f:.934f,v,0);
                beam(x,y,.143f,.187f,Orange);
                V r=x+V(x.x<0?.743f:-.963f,v-.561f,0);
                beam(x,r,.076f,.108f,White);
                box(x,{.327f,.13f,.253f},Silver);
            }
        }
    }
    void grill(){
        box({1.617f,.495f,-1.117f},{4.91f,.725f,3.153f},Teal);
        box({1.617f,.916f,-1.117f},{5.046f,.122f,3.201f},Silver);
        for(float z:{-.469f,-2.045f}){
            int m=z< -1?Interior:Glass;
            V joint(.362f,2.318f,z);
            for(float x:{-.832f,4.103f}){
                V a(x,.908f,z),b(x,2.341f+.299f*abs(x-.362f),z);
                face(a,b,joint,V(.362f,.908f,z),m);
                if(z> -1)beam(b,joint,.127f,.087f,Obsidian);
                if(z> -1)beam(b-V(0,.111f,0),joint-V(0,.111f,0),.031f,.089f,Teal);
            }
        }
        for(float x:{-.821f,4.075f}){
            float y=2.341f+.299f*abs(x-.362f);
            box({x,(y+.836f)*.5f,-1.17f},{.029f,y-.832f,2.054f},Interior);
        }
        for(int j=0;j<10;j++){
            float x=-.81f+.548f*j;
            float h=1.346f+.305f*abs(x-.32f);
            beam({x,.948f,.292f},{x+.193f,h+.934f,.372f},.048f,.065f,Silver);
        }
        box({1.566f,1.065f,-.182f},{5.216f,.146f,.687f},Counter);
        box({1.566f,1.123f,.179f},{5.178f,.046f,.038f},Amber);
        for(int i=0;i<6;i++){
            float x=-.359f+.728f*i;
            V c={x,.131f,.681f};
            lathe(c,{{.01f,0},{.183f,0},{.171f,.039f},{.054f,.097f},{.043f,.495f},{.131f,.554f}},Silver,{},30);
            lathe(c,{{.003f,.504f},{.166f,.513f},{.206f,.551f},{.208f,.628f},{.146f,.665f},{.002f,.663f}},Seat,{},32);
        }
        for(int i=0;i<5;i++){
            float x=-.269f+i*.939f;
            float y=1.802f+.115f*cosf(3.142f*i);
            float top=2.257f+.304f*abs(x-.322f);
            V d={x,y,-.173f};
            rod(d,V(x,top,-.173f),.012f,.012f,Obsidian,10);
            lathe(d,{{.002f,.233f},{.071f,.208f},{.152f,.097f},{.191f,0},{.001f,0}},Sconce,{},30);
            s.ball(d,V(.123f,.048f,.126f),Bulb,24,12);
        }
        for(int j=0;j<4;j++)box({1.617f,.234f+.136f*j,.467f},{4.91f,.019f,.024f},Silver);
    }
    void pylon(){
        V foot(-3.832f,.154f,.016f),top(-3.446f,4.437f,.016f);
        beam(foot,top,.195f,.239f,Orange);
        beam(foot+V(.259f,0,.041f),top+V(-.404f,-.372f,.041f),.076f,.112f,White);
        for(int i=0;i<3;i++){
            V ctr(-3.588f-.059f*i,3.411f-.882f*i,.226f);
            Basis b=Basis::rotated(-.1f,(i==1?-.136f:.113f));
            auto at=[&](V p){return ctr+b(p);};
            rounded(ctr,{1.273f,.921f,.186f},.092f,Silver,b);
            rounded(at({0,0,.083f}),{1.202f,.853f,.141f},.069f,i==1?Pink:Sign,b);
            auto neon=[&](V a,V c){
                V p=at(a+V(0,0,.187f)),r=at(c+V(0,0,.187f));
                rod(p,r,.037f,.037f,Glow+i+100,16);
                s.ball(p,.037f,Glow+i+100,12,8);s.ball(r,.037f,Glow+i+100,12,8);
            };
            if(i==0){
                neon({-.18f,-.264f},{-.18f,.264f});
                for(float y:{-.264f,0.f,.264f})neon({-.18f,y},{y==0?.139f:.194f,y});
            }else if(i==1){
                neon({-.23f,-.282f},{0,.288f});neon({0,.288f},{.23f,-.282f});neon({-.147f,-.086f},{.147f,-.086f});
            }else{
                neon({-.258f,.264f},{.258f,.264f});neon({0,.264f},{0,-.274f});
            }
        }
        auto arrow=[](float t){return bez({-4.417f,3.943f,.19f},{-5.597f,1.938f,.18f},{-4.328f,.448f,.24f},{-2.169f,1.137f,.251f},t);};
        tube(arrow,.119f,Orange,74,18);
        for(int j=0;j<24;j++)s.ball(arrow(j/23.f)+V(0,0,.114f),.066f,200+j,16,10);
        V tip=arrow(1);for(float side:{-1.f,1.f}){
            V t=tip+V(-.433f,.362f*side-.14f,.041f);
            rod(tip,t,.111f,.092f,Orange);s.ball(t,.092f,Orange,18,10);
            for(int j=0;j<3;j++)s.ball(mix(tip,t,(j+1)/3.f)+V(0,0,.077f),.059f,Arrow,16,10);
        }
        V centre=top+V(0,.012f,.117f);
        for(int i=0;i<12;i++){
            float a=turn*i/12+.014f*q.f;
            V p=V(cosf(a),sinf(a),0);
            float r=i%3==0?.866f:(i%2==0?.681f:.502f);
            rod(centre+.114f*p,centre+r*p,.105f,.002f,Starburst,10);
        }
        s.ball(centre,{.236f,.236f,.194f},Teal,36,22);
        s.ball(centre+V(0,0,.112f),.157f,Spark,26,16);
    }
    void coupe(){
        if(q.x< -8.07f)return;
        Basis b=Basis::rotated(q.turn,q.roll);
        auto at=[&](V p){return q.autoAt(p);};
        auto panel=[&](V c,V dim,float bevel,int m){
            rounded(at(c),dim,bevel,m,b);
        };
        panel({0,.183f,0},{3.532f,.519f,1.208f},.174f,Paint);
        panel({.019f,-.011f,0},{3.526f,.087f,1.232f},.038f,Silver);
        panel({0,.322f,0},{3.54f,.088f,1.224f},.038f,White);
        panel({-.126f,.727f,0},{1.364f,.109f,.981f},.047f,White);
        auto cabin=[&](V p,V r,V c,V d){face(at(p),at(r),at(c),at(d),Window);};
        for(float side:{-1.f,1.f}){
            V a(-1.108f,.392f,.552f*side),r(.911f,.392f,.552f*side);
            V c(.487f,.706f,.451f*side),d(-.749f,.706f,.451f*side);
            cabin(a,r,c,d);
            beam(at(a),at(d),.037f,.054f,White);
            beam(at(c),at(r),.031f,.043f,Silver);
            beam(at(mix(a,r,.517f)),at(mix(d,c,.507f)),.034f,.037f,Silver);
            for(float x:{-1.109f,1.112f}){
                V centre=V(x,-q.roll*x,side*.596f);
                auto hub=[&](float dz,float rad,float thickness,int m){
                    V a=centre+V(0,0,side*dz);
                    rod(at(a),at(a+V(0,0,side*thickness)),rad,rad,m,52);
                };
                hub(-.112f,.294f,.237f,Rubber);hub(.125f,.222f,.009f,White);
                hub(.135f,.162f,.014f,Rubber);hub(.151f,.143f,.027f,Silver);
                s.ball(at(centre+V(0,0,.161f*side)),{.09f,.09f,.054f},Silver,24,14);
                for(int i=0;i<5;i++){
                    float angle=i*turn/5-q.x/.293f;
                    V d=V(cosf(angle),sinf(angle));
                    s.ball(at(centre+d*.116f+V(0,0,.173f*side)),.019f,Obsidian,10,8);
                }
            }
            V tail=V(-1.826f,.541f,.481f*side);
            V left(-1.652f,.332f,.557f*side),right(-.631f,.359f,.557f*side);
            V far=left-V(0,0,.123f*side);
            face(at(left),at(tail+V(0,0,.071f*side)),at(right),at(right-V(.011f,0)),Paint);
            face(at(left),at(tail+V(0,0,.071f*side)),at(tail-V(0,0,.071f*side)),at(far),Paint);
            beam(at({-.242f,.227f,.619f*side}),at({-.024f,.227f,.619f*side}),.036f,.017f,Silver);
            beam(at({-.632f,.361f,.487f*side}),at(tail),.112f,.164f,Paint);
            beam(at({-.632f,.396f,.487f*side}),at(tail+V(0,.062f)),.02f,.171f,Silver);
            s.ball(at(tail),{.139f,.059f,.098f},Tail,28,12);
            V lamp=at({1.724f,.215f,.462f*side});
            s.ball(lamp,{.093f,.128f,.137f},Silver,24,14);
            s.ball(lamp+b.x*.033f,{.083f,.103f,.108f},Lamp,24,14);
        }
        cabin({.911f,.392f,-.552f},{.911f,.392f,.552f},{.487f,.706f,.451f},{.487f,.706f,-.451f});
        panel({1.766f,.135f,0},{.037f,.177f,.667f},.017f,Obsidian);
        for(int j=0;j<8;j++)panel({1.797f,.135f,(j-3.5f)*.073f},{.019f,.168f,.021f},.009f,Silver);
        for(float side:{-1.f,1.f})panel({1.742f*side,.011f,0},{.184f,.105f,1.33f},.048f,Silver);
    }
    void build(){terrain();palms();awning();grill();pylon();coupe();}
};
struct Twilight {
    Cue q;
    V sky(V ray){
        float a=clamp1(.043f+ray.y*2.15f);
        V high(.058f,.066f,.267f),low(1.02f,.488f,.291f);
        V dusk=mix(low,V(.714f,.302f,.451f),ramp(0,.28f,a));
        dusk=mix(dusk,high,ramp(.18f,.96f,a));
        float glint=.33f*gauss((ray.x+.468f)/.221f)*gauss((a-.112f)/.206f);
        dusk+=V(1,.638f,.249f)*glint;
        float cloud=noise(6*ray.x,82*ray.y)+.51f*noise(17*ray.x,188*ray.y);
        return dusk*(1-.169f*q.night)+V(.452f,.23f,.191f)*(.131f*cloud*gauss((a-.282f)/.159f));
    }
    V shade(int m,V p,V n,V e,V uv){
        V blue(.021f,.561f,.656f),pink(1.07f,.036f,.352f),amber(1.27f,.474f,.118f);
        V cyan(.129f,1.13f,1.19f);
        V key=unit({-.822f,.716f,.524f}),r=n*(2*dot(n,e))-e;
        float lum=.571f+.317f*clamp1(dot(n,key))+.067f*n.y;
        float rim=fres(clamp1(dot(n,e)));
        float nickel=.477f+.257f*r.y+.262f*gauss((r.y-.477f)/.272f)-.389f*gauss((r.y+.093f)/.11f);
        float pulse=.66f+.4f*q.lit;
        float inside=gauss((p.x-1.593f)/2.284f);
        float sign=gauss((p.x+3.71f)/1.17f);
        V wash=V(1,.34f,.099f)*(.284f*inside*gauss((p.y-1.351f)/1.253f))+pink*(.131f*sign*q.lit);
        V white(.996f,.813f,.691f);
        if(m==Asphalt){
            float grain=.033f*noise(p.x*93,p.z*83)+.032f*noise(p.x*211,p.z*217)+.024f*noise(11*p.x,p.z*1.981f);
            V base=V(.079f,.057f,.138f)+V(grain);
            float entrance=gauss((p.z-1.303f)/3.757f);
            float scatter=.914f+noise(p.x*17,p.z*86)*.269f;
            float x=p.x+.048f*noise(p.z*12,p.x);
            float path=gauss((x+3.719f)/.883f)*gauss(p.z/5.55f);
            V shine=(amber*(.387f*path*q.lit)+pink*(.321f*gauss((x+4.47f)/.442f)*q.lit));
            shine+=entrance*(pink*(.29f*inside)+blue*(.177f*gauss((x-3.787f)/1.5f))+.146f*amber*gauss((x-.516f)/.452f));
            V spot=ry(p-q.car,-q.turn);
            float car=gauss(spot.x/1.694f)*gauss(spot.z/.741f);
            float box=ramp(1.881f,1.521f,fabsf(spot.x))*gauss(spot.z/.812f);
            float tyre=gauss((fabsf(spot.x)-1.112f)/.258f)*gauss((fabsf(spot.z)-.631f)/.172f);
            float track=gauss((spot.x-2.966f)/1.755f)*gauss((spot.z-.154f)/.562f)*ramp(1.58f,1.936f,spot.x);
            shine+=V(1,.643f,.308f)*(.429f*track)+pink*(.471f*gauss((spot.x+1.848f)/.339f)*gauss((spot.z-.163f)/.527f));
            float plinth=gauss(max(0.f,fabsf(p.x+3.697f)-.844f)/.229f)*gauss(max(0.f,fabsf(p.z-.019f)-.623f)/.193f);
            float deck=gauss(max(0.f,fabsf(p.x-1.762f)-3.485f)/.27f)*gauss(max(0.f,fabsf(p.z+.689f)-2.013f)/.248f);
            return (base+shine*scatter)*max(.057f,1-.866f*max(car,box)-.416f*tyre-.693f*max(deck,plinth));
        }
        if(m>=200){
            float on=.35f+.72f*ramp(.07f,.76f,cosf(.551f*(m-200)-q.chase));
            return V(2.871f,1.872f,.481f)*(.097f+on*q.lit);
        }
        if(m>=Glow+100){
            float t=13+10*(m-Glow-100);
            return V(2.612f,2.409f,1.613f)*(.094f+.893f*ramp(t,t+2,q.f)-.225f*gauss((q.f-t-4)/1.37f));
        }
        if(m>=Ridge+100)return mix(V(.109f,.083f,.191f),V(.51f,.25f,.317f),.344f*(m-Ridge-100))*(1-.134f*q.night);
        switch(m){
            case Palm:return V(.054f,.047f,.124f)*(.745f+.377f*lum);
            case Lane:return V(.847f,.584f,.399f)*.657f;
            case Island:{
                float seatX=(p.x+.359f)/.728f;
                float occ=gauss((seatX-roundf(seatX))/.278f)*gauss((p.z-.689f)/.213f)*ramp(-1,-.28f,p.x)*ramp(3.978f,3.317f,p.x);
                float post=gauss((p.x+3.759f)/.374f)*gauss((p.z-.061f)/.286f);
                return (V(.411f,.267f,.248f)*(.317f+.343f*lum)+wash*.521f)*(1-.68f*max(occ,post));
            }
            case Obsidian:return V(.052f,.047f,.128f)+.207f*wash;
            case Teal:return blue*lum+.384f*wash+cyan*(.139f*rim);
            case White:return white*lum+wash*.661f;
            case Orange:return amber*(.641f*lum)+.511f*wash;
            case Silver:return V(.677f,.762f,.921f)*nickel+wash*.677f+V(.176f*rim)+pink*(.244f*gauss((r.y+.468f)/.191f));
            case Sign:return blue*(.692f*lum+.231f*q.lit)+V(.121f*rim)+wash*.51f;
            case Pink:return pink*(.611f*lum+.239f*q.lit)+.628f*wash;
            case Glass:{
                float d=gauss((p.y-1.452f)/.555f);
                float pattern=.807f+.273f*cosf((p.x+.269f)*6.69f)+.117f*cosf(p.x*1.271f);
                float reflections=.123f*gauss((p.y+.302f*p.x-2.671f)/.059f)+.054f*gauss((p.y+.302f*p.x-2.531f)/.012f);
                return V(.093f,.083f,.176f)+blue*reflections+V(1.29f,.549f,.152f)*(.723f*d*pattern);
            }
            case Interior:return V(.589f,.149f,.141f)*lum+wash;
            case Counter:return V(.976f,.531f,.226f)*lum+.819f*wash;
            case Seat:return pink*(.762f*lum)+.478f*wash+V(.341f*gauss((r.y-.649f)/.147f));
            case Sconce:return V(1.712f,.677f,.156f)*(.737f+lum*.27f);
            case Amber:return V(2.391f,.853f,.127f)*pulse;
            case Magenta:return V(2.596f,.131f,.522f)*pulse;
            case Tube:return V(.159f,2.109f,2.269f)*pulse;
            case Bulb:case Lamp:return V(2.949f,1.931f,.769f);
            case Tail:return V(2.416f,.077f,.118f);
            case Arrow:case Starburst:return V(2.51f,1.672f,.223f)*(.174f+.713f*q.lit);
            case Spark:return V(.212f,1.936f,1.811f)*(.243f+.719f*q.lit);
            case Window:return V(.044f,.143f,.248f)+V(.498f,.281f,.329f)*sq(uv.y)+V(.127f*rim)+blue*.081f;
            case Rubber:return V(.042f,.028f,.077f)+V(.093f*rim);
            case Paint:return V(.029f,.756f,.843f)*(.671f*lum+.314f*gauss((r.y-.323f)/.423f))+white*(.225f*gauss((r.y-.679f)/.228f))+pink*(.237f*rim);
        }
        return V(.918f*lum);
    }
    void print(int w,int h){
        int aa=2;
        Stage s(aa*w,aa*h,Camera(q.eye,q.target,13.132f));
        Roadside{{s},q}.build();
        vector<V> image(w*h),glow(w*h);
        auto color=[&](int m,V p,V n,V e,V uv){return shade(m,p,n,e,uv);};
        auto bg=[&](V eye,V ray){return sky(ray);};
        for(int y=0;y<h;++y)for(int x=0;x<w;++x){
            V a,b;
            for(int j=0;j<aa;j++)for(int i=0;i<aa;i++){
                V c=s.sample(x*aa+i,y*aa+j,color,bg);
                a+=c;b+=maxv(c-V(.742f),0)*ramp(.636f,1.381f,luma(c));
            }
            image[y*w+x]=a/float(aa*aa);glow[y*w+x]=b/float(aa*aa);
        }
        for(int k=0;k<3;k++){
            blur(glow,w,h,max(1,int(w*(k==0?.003f:k==1?.011f:.031f))));
            for(int j=0;j<w*h;j++)image[j]+=glow[j]*(k==0?.483f:k==1?.493f:.834f);
        }
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            float vignette=1-.136f*(sq(float(x)/w-.5f)+sq(float(y)/h-.5f));
            image[y*w+x]=image[y*w+x]*vignette+V(hash2(x,y)*.008f);
        }
        deliver(image);
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),start=atoi(argv[4]),count=atoi(argv[5]);
    for(int i=0;i<count;i++)Twilight{Cue(start+i)}.print(w,h);
}
