#pragma once
namespace foundry {
const V lamp(-586,-108,810),hub(5,-2), iron=rgb(0x6e878c),rust=rgb(0xbb5730), old=rgb(0xc58c48),blue=rgb(0x335767);
struct Scrap {
    Stage &s;
    float time,swing,turn,jaw,snap,quiver;
    Scrap(Stage& s):s(s),time(s.t){
        float f=time,after=max(0.f,f-90);
        swing=sin(.074f*f)*.068f+.2f*S(34,0,f)-.16f*S(93,120,f);
        snap=window(83,90,91,109,f);
        turn=-1.18f*S(37,-6,f)+2.20f*S(93,141,f);
        jaw=-.19f-.22f*window(19,47,86,90,f)-.15f*window(56,82,85,90,f)+.16f*window(86,90,94,104,f)-.14f*S(96,124,f);
        quiver=.075f*sn(after*.84f)*expf(-after*.104f);
        jaw-=abs(quiver);
    }
    // Fit in the receiving wall's coordinates. Each steel blank sits on its own oblique plane.
    Frame mount(float depth,float tilt,bool lower){
        V origin(64,0,0),pivot=lamp+(origin-lamp)*.47f;
        float yrot=turn*(lower?1.08f:1.f)+tilt*.17f*turn;
        V delta(snap*15+6*sn(time*.084f),-snap*7+7+6*cs(time*.094f),-5*sn(time*.112f));
        auto map=[&](V p){
            if(lower)p=hub+roll(p-hub,jaw);
            p=hub+roll(p-hub,swing+.10f*window(61,81,85,91,time)-.06f*snap+quiver);
            V a=lamp+(origin+p*.837f-lamp)*depth;
            return pivot+yaw(a-pivot,yrot)+delta;
        };
        V p=map({});return {p,map(X)-p,map(Y)-p,map(Z)-p};
    }
    void rivet(V p,float r,V c=old){
        s.egg(p,{r,r,r*.55f},c,SCRAP,12,7);
        s.egg(p+Z*(.42f*r),{.51f*r,.51f*r,.37f*r},iron*.5f,SCRAP,6,4);
    }
    void leaf(float k,float tilt,V c,vector<V> top,vector<V> bottom,bool lower=false,int pin=0){
        Local f(s,mount(k,tilt,lower));
        auto point=[&](vector<V>& line,float u){
            float a=u*(line.size()-1);int i=min(int(line.size())-2,int(a));
            return mix(line[i],line[i+1],a-i);
        };
        int steps=std::lcm(int(top.size()-1),int(bottom.size()-1));
        steps*=max(1,18/steps);
        // Chisel bevels around a tapered convex cross-section and round over the long edge.
        s.grid(12,steps,SCRAP,[&](float v,float u){
            float a=tau*v;
            V q=mix(point(bottom,u),point(top,u),.5f+.5f*spow(sn(a),.34f));
            float z=spow(cs(a),.45f)*8*(.67f+.33f*sn(pi*u));
            return Point(q+Z*z,c*(.80f+.27f*powf(abs(sn(a)),8)+.13f*cs(u*2*pi)),q.x,q.y);
        },true);
        for(float u:{0.f,1.f}){
            s.grid(12,1,SCRAP,[&](float v,float r){
                float a=tau*v;V q=mix(point(bottom,u),point(top,u),.5f+.5f*r*spow(sn(a),.34f));
                return Point(q+Z*(spow(cs(a),.45f)*5.36f*r),c*.63f,q.x,q.y);
            },true);
        }
        for(int i=0;i<pin;i++){
            float u=(i+.7f)/(pin+.4f);
            rivet(mix(point(bottom,u),point(top,u),.5f)+Z*7,7);
        }
    }
    void ironwork(){
        leaf(.45f,-1,blue,{{-201,14},{-153,75},{-86,99},{-30,141},{40,147},{80,124},{86,46}},{{-200,-136},{-143,-150},{-47,-144},{24,-100},{68,-58},{91,-13},{86,21}},false,4);
        leaf(.55f,.4f,iron,{{-168,98},{-135,128},{-54,153},{-22,153},{4,111}},{{-110,3},{-71,44},{-9,33}},false,3);
        // Cut a split pair of scythe heads for the ears.
        leaf(.392f,.54f,rust,{{-78,125},{-97,173},{-102,219},{-99,247}},{{48,117},{11,188},{-50,220},{-99,247}},false,2);
        leaf(.51f,.5f,iron,{{34,118},{30,198},{18,229}},{{121,97},{74,177},{18,229}},false,1);
        for(int i=0;i<6;i++){
            float y=100-i*48,x=-102+23*sn(i*.76f),m=i<3?0:30;
            leaf(.516f+.013f*i,.31f*i,i%2==1?blue:old,{{x-142,y-84-m},{x-86,y-13},{x+31,y+18}},{{x-142,y-84-m},{x-76,y-62},{x+21,y-53}});
        }
        leaf(.43f,.13f,rust,{{-103,-98},{-55,-93},{20,-64}},{{-134,-232},{-32,-177},{20,-64}},false,1);
        leaf(.421f,-1.f,iron,{{-82,-116},{20,-69},{53,-57}},{{-45,-223},{33,-142},{53,-57}});
        // File the eyebrow and muzzle from opposing sides of the opening. The pupil rides the upper lip.
        leaf(.505f,-.21f,old,{{8,135},{72,144},{127,130},{181,88},{202,71}},{{31,73},{85,97},{127,83},{169,64},{196,55}},false,1);
        leaf(.475f,1,blue,{{66,56},{94,75},{124,47},{159,43},{183,60},{214,70},{288,78},{335,65}},
             {{67,-43},{96,-21},{123,-6},{176,14},{198,17},{238,13},{295,5},{335,28}},false,3);
        leaf(.465f,-1,rust,{{171,67},{182,79},{218,66},{253,70},{294,83}},{{159,39},{197,22},{229,22},{264,37},{310,50}});
        leaf(.397f,.45f,iron,{{280,76},{293,90},{335,86},{351,69}},{{294,18},{327,19},{346,43},{351,69}},false,2);
        {Local m(s,mount(.45f,0,false));s.egg({139,72,1},{7.3f,14,4},iron,SCRAP,16,10);}
        for(int j=0;j<7;j++){
            float x=154+j*24,y=22-abs(j-2)*3.3f;
            float h=j==5?60:(j%2?24:31);
            leaf(.442f+.005f*j,1,old,{{x-15,y+11},{x-8,y-h*.65f},{x+1,y-h}},{{x+12,y+11},{x+7,y-h*.47f},{x+1,y-h}});
        }
        leaf(.493f,.1f,rust,{{-29,-6},{29,-7},{88,-21},{146,-27},{201,-26},{272,-16},{319,-6}},
             {{-42,-86},{22,-96},{98,-78},{146,-69},{239,-62},{300,-48},{319,-6}},true,4);
        for(int j=0;j<7;j++){
            float x=128+j*27,y=-38+.096f*(x-120),h=j==5?42:(j%2?21:29);
            leaf(.527f-.006f*j,1,iron,{{x-12,y-4},{x-3,y+h*.71f},{x+5,y+h}},{{x+14,y-4},{x+11,y+h*.42f},{x+5,y+h}},true);
        }
        for(int j=0;j<3;j++){
            Local m(s,mount(.351f+.052f*j,.4f,false));
            V cen(-82+50*j,43-52*j);float r=56-9*j;
            for(int i=0;i<5;i++)s.stick(cen,cen+polar(i*tau/5)*r,5,old,SCRAP,7);
            s.grid(120,8,SCRAP,[&](float u,float v){
                float t=u*tau,a=v*tau;
                V q=cen+polar(t)*(r+clamp(11*sn(15*t),-5.f,5.f)+9*spow(cs(a),.3f))+Z*(8*spow(sn(a),.35f));
                return Point(q,j%2?iron:old,q.x,q.y);
            },true,true);
            rivet(cen,16);
        }
        // Different depth stops on a common gudgeon.
        s.stick(mount(.347f,0,false)(hub),mount(.559f,0,false)(hub),6,iron,SCRAP);
        for(float k:{.347f,.559f})s.egg(mount(k,0,false)(hub),{9,9,9},old,SCRAP,8,5);
        for(int i=0;i<7;i++){
            float d=.516f+.013f*i;
            V q(-125.f,63-48*i);
            if(i<6)s.stick(mount(.446f,0,false)({-73,15}),mount(d,.31f*i,false)(q),3.1f,iron,SCRAP);
            if(i<6)s.stick(mount(.442f+.005f*i,1,false)({154.f+i*24,21}),mount(.475f,1,false)({161.f+i*24,36}),3.5f,blue,SCRAP);
            if(i<7)s.stick(mount(.527f-.006f*i,1,true)({128.f+27*i,-33}),mount(.493f,.1f,true)({128.f+27*i,-38}),3.2f,iron,SCRAP);
        }
        for(auto [p,k,tilt]:std::initializer_list<std::tuple<V,float,float>>{
           {{305,56},.397f,.45f},{{277,54},.465f,-1.f},{{70,110},.505f,-.21f},{{52,123},.51f,.5f},{{-29,145},.392f,.54f},{{139,78},.45f,0},
           {{-92,-103},.43f,.13f},{{-52,-114},.421f,-1.f},{{-82,43},.351f,.4f},{{-32,-9},.403f,.4f},{{18,-61},.455f,.4f}}){
            V m=mount(k,tilt,false)(p),a=mount(p.x>110?(p.y>72?.505f:.475f):.45f,0,false)(p);
            s.stick(m,a,2.8f,old,SCRAP);
            if(p.x<100)s.stick(a,mount(.45f,0,false)(hub),3.6f,blue,SCRAP);
        }
        V b=mount(.469f,0,false)({-70,95,1}),a(-235,317,450);
        for(int i=0;i<25;i++){
            float u=i/24.f;V l=mix(a,b,u)+X*(12*sn(pi*u)*sn(time*.06f));
            V side=yaw(X,i*pi*.5f+.61f+turn*(1-u));
            s.tube(16,6,SCRAP,iron,[&](float v){return l+side*(6*cs(tau*v))+Y*(10*sn(tau*v));},1.88f);
        }
    }
    void set(){
        s.grid(3,3,WALL,white*141,1500,970,[](float u,float v){return V(-780+1500*u,-480+970*v,-9);});
        for(int i=-6;i<6;i++)for(int j=-5;j<6;j++){
            V cen(124*j+62*(i&1),49*i,randpm(j,i)*2.4f-2);float d=randpm(i,j);
            s.grid(14,8,BRICK,[&](float u,float v){
                float edge=min(min(u,1-u)*124,min(v,1-v)*49);
                V p=cen+V((u-.5f)*122.5f,(v-.5f)*47.92f,-7*S(7,0,edge));
                float rough=tex(p.x*.045f,p.y*.044f);p.z+=rough*2;
                return Point(p,V(239,192,142)*(1+d*.061f+.051f*rough-.32f*S(6,0,edge)),p.x,p.y);
            });
        }
        for(float y:{-279.f,271.f}){
            s.box({0,y,4},{660,22,18},blue,STEEL);
            for(int i=-8;i<9;i++)s.egg({i*74.f,y,23},{8,8,6},old,STEEL,7,6);
            for(float d:{-1.f,1.f})s.stick({-645,y+d*20,24},{645,y+d*20,24},3,rust,STEEL);
        }
        for(int j=0;j<2;j++){
            float x=j?509:-487;
            s.box({x,0,32},{42,360,21},blue,STEEL);
            for(float side:{-1.f,1.f})s.stick({x+side*34,-350,60},{x+side*34,350,60},6,iron,STEEL);
            for(int i=-8;i<9;i++){
                s.egg({x,i*54.f,54},{10,10,6},old,STEEL,7,5);
                s.stick({x-26,i*54.f,55},{x+26,i*54.f+52,55},4,rust,STEEL,7);
            }
        }
        float x=273,y=-106,z=91;
        s.stick({x,y,z},{550,y,z},23,blue,STEEL,26);
        for(int j=0;j<3;j++){
            float a=x+j*144;
            s.stick({a,y,z},{a+12,y,z},29,rust,STEEL,28);
            s.egg({a,y,z},{5,29,29},iron,STEEL,27,13);
            for(int i=0;i<10;i++){
                V p(a+4,y+27*sn(tau*i/10),z+27*cs(tau*i/10));
                s.egg(p,{5,4,4},old,STEEL,6,5);
            }
        }
    }
    void mouse(){
        float t=time,x=324+234*S(51,3,t)+137*window(82,99,114,141,t)-10*window(62,78,83,95,t);
        float run=(1-S(40,54,t))+window(81,90,95,103,t)+window(110,120,136,143,t);
        float leap=pos(1-sq((t-90.5f)/9.5f)), brace=window(74,79,81,84,t)+window(99,100,102,110,t);
        float phase=t*.56f;
        V fur=rgb(0xf09b5f),ear=rgb(0xff8879);
        Local l(s,pose({x,-83+85*leap-3*brace+4*run*abs(sn(phase)),91},.14f,.0f,-.31f*leap));
        s.tube(50,9,FUR,ear,[&](float u){
            return V(17+186*u,17+18*sn(8*u-.6f)+u*16*sn(phase*.46f+u*6)+u*31*leap,33*sn(4*u)-8);
        },[](float v){return 3.2f-2.65f*v;});
        s.grid(34,24,FUR,[&](float u,float v){
            float r=sn(pi*v),a=u*tau,k=1+.14f*cs(pi*v);
            V p(39-84*v,26-6*v+25*r*sn(a)*k,21*r*cs(a)*k);
            return Point(p,mix(fur,rgb(0xffdc96),S(-.44f,-.71f,sn(a))),a*18,82*v);
        },true);
        for(float side:{-1.f,1.f})for(float x:{16.f,-27.f}){
            V ankle(x+leap*(x>0?10:-15)+run*10*sn(phase+(x<0?pi:0)+side*1.1f),3+leap*(x>0?-9:4)+3*brace+run*6*pos(cs(phase+(x<0?pi:0)+side*1.1f)),side*11);
            s.egg({x,16,side*11},{x>0?15.f:7.f,14.f,8},fur,FUR,19,11);
            s.stick({x,14,side*11},ankle,4,fur,FUR);
            s.egg(ankle-X*6,{10,3,4},ear,FUR,14,7);
        }
        Local h(s,pose({-31,26,0},.35f*window(44,52,67,79,t),0,.09f+.18f*window(48,65,70,82,t)-.49f*leap+.044f*sn(.51f*t)));
        s.grid(28,22,FUR,[&](float u,float v){
            float r=sn(pi*powf(v,.74f)),a=u*tau;
            return Point({18-61*v,4-14*v+23*r*sn(a),19*r*cs(a)},mix(fur,rgb(0xffdfaf),S(.4f,-.7f,sn(a))),u*117,61*v);
        },true);
        for(float side:{-1.f,1.f}){
            V eye(-19,4,side*13);
            s.egg(eye,{5.2f,5.8f,5.6f},rgb(0x191020),EYE,18,11);
            s.egg(eye+V(-2,2,4.6f),{1.7f,1.7f,1.7f},white*255,GLINT,9,7);
            Local e(s,pose({-3,22,13*side},side*-.48f,.0f,-.3f*leap+.13f*sn(time*.3f+side)));
            s.grid(28,14,FUR,[&](float u,float v){
                float a=u*tau,r=v*.999f;
                V p(r*14*cs(a),r*17*sn(a)+6,side*(6*r*r-3*S(.93f,1,r)));
                return Point(p,mix(ear,rgb(0xffc683),S(.72f,.94f,r)),p.x,p.y);
            },true);
        }
        s.egg({-41,-10,0},{4,4,5},rgb(0xff7268),FUR);
        for(int i=-1;i<=1;i++)s.tube(9,5,FUR,rgb(0xffdfba),[&](float u){return V(-33-24*u,-9+u*i*10+4*sn(u*pi),8+26*u);},.54f);
    }
    void take(){
        float f=time/143;
        s.cam=View(s.W,s.H,{-55-68*f,18-27*f,1460-50*sn(f*pi)},{0,-3,0},1.37f);
        s.shadows(1640,lamp,{10,0,0},.79f);
        set();ironwork();mouse();
        float fire=1+.018f*sn(time*.35f)+.025f*sn(time*.16f);
        s.develop([&](Surface d,int x,int y)->V{
            V p=d.p,n=d.n,c=d.c,L=unit(lamp-p),r=refl(n,d.view);
            float rim=1-dot(n,d.view);
            if(d.mat==GLINT)return {335,330,270};
            if(d.mat==BRICK||d.mat==WALL){
                float k=soft(s,p,5,2.05f),stain=grit(.025f*p.x,.034f*p.y);
                float val=(1+.15f*stain+.11f*tex(.54f*p.x,.55f*p.y)+.05f*tex(.14f*p.x,.41f*p.y));
                float fall=bell((p.x-165)*.00288f)*bell((p.y-3)*.00394f);
                float shine=pos(dot(n,L));
                V shade=V(13,14,27)+V(44,14,10)*(1-fall)*.67f;
                V hot=mix(V(.33f,.09f,.12f),V(1.47f,1.19f,.61f),powf(fall,.69f));
                return (c*hot*(k*(.32f+.75f*shine)*fire)+shade*(.6f+.48f*n.z))*val;
            }
            float sh=s.visibility(p,3),oc=1-.68f*contact(s,x,y,18);
            float key=pos(dot(n,unit(V(-.7f,1,.48f)))),bounce=pos(-n.y);
            float lampd=pos(dot(n,L))*sh;
            if(d.mat==FUR||d.mat==EYE){
                float fur=.072f*tex(d.u*1.7f,.54f*d.v);
                return c*V(1,.93f,.9f)*((.44f+.64f*key+.22f*bounce+.32f*lampd+fur)*oc)+V(249,133,67)*(sq(rim)*.64f)+V(108,164,201)*p16(pos(r.y));
            }
            float wear=grit(.07f*d.u,.08f*d.v)+.42f*tex(d.u*.58f,d.v*.53f),pits=S(.17f,.62f,wear);
            c=mix(c,V(190,78,42),pits*.62f)*(.97f+.13f*wear);
            float glint=p32(pos(dot(r,unit(V(-.7f,.57f,.23f)))))+.6f*p8(pos(r.y))+.8f*p16(pos(dot(r,L)))*sh;
            V dim=c*(V(.18f,.21f,.27f)+V(.18f,.49f,.81f)*key+V(.34f,.095f,.034f)*bounce+V(.73f,.45f,.12f)*lampd);
            return (dim+V(229,197,140)*(glint*(1-.51f*pits))+V(241,113,38)*(sq(rim)*(.34f+.85f*lampd))+V(93,169,188)*p8(pos(n.y))*.54f)*oc;
        });
        finish(s,.26f,154,.46f,2.4f);
    }
};
void take(Stage& s){Scrap(s).take();}
}
