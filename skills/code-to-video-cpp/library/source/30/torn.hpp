#pragma once
#include "tailor.hpp"
namespace precipice{
using namespace tailor;
constexpr V slate=rgb(0x303d4e),rust=rgb(0x7c381f),orange=rgb(0xcb3713),dark=rgb(0x16202b),snow=rgb(0xf2fbfc),straw=rgb(0xefab3e),pearl=rgb(0xffe3aa);
struct Gorge{
 Stage&s;float t,wind,buck,opening;
 Gorge(Stage&s):s(s),t(s.t),wind(S(48,81,t)),buck(S(45,60,t)*expf(-pos(t-64)*.016f)),opening(S(73,126,t)){}
 float rise(float x) const{
    return 2470*sq(x/16500.f)+buck*173*sn(t*.25f+.00041f*x)*cs(x*.000089f);
 }
 V rail(float x,float d=1,float h=925) const{
    float f=h/925;
    return {x,rise(x)+h+17*f*sn(x*.003f),d*(491-81*f)+76*buck*sn(t*.23f+x*.00115f)*f};
 }
 void bridge(){
    for(int i=-40;i<=40;i++){
        float x=i*408.f;
        Frame f=lateral({x,rise(x)-49,0},rail(x+9,0,0)-rail(x-9,0,0),Y);
        box(s,f.p,{177+11*noise(i),54,559+46*randpm(i,4)},mix(dark,rust,.37f+.25f*noise(i)),PLANK,f);
        if(i%4==0){
            for(float d:{-1.f,1.f}){
                V p=rail(x,d),q=rail(x,d,0);
                s.stick(p,q,24,umber(),BRAID,10);
                for(int k=0;k<3;k++)ring(s,p+X*(k*19-19),X,32,9,umber()*1.4f,BRAID,15);
                if(i%8==0)s.stick(rail(x+1632,d),q,17,umber(),BRAID,8);
            }
        }
    }
    for(float d:{-1.f,1.f})for(float h:{-94.f,925.f}){
        auto line=[&](float u){return rail(34000*u-17000,d,h);};
        s.tube(159,10,BRAID,umber(),line,h<0?50:29);
        if(h>0)for(int j=0;j<3;j++){
            s.tube(329,6,BRAID,umber()*(.94f+j*.116f),[&](float u){return rail(4300*u-1400,d)+V(0,sn(201*u+j*2.094f),cs(201*u+j*2.094f))*17;},15.3f);
        }
    }
 }
 V umber() const{return V(96,58,31);}
 void alpinist(float x,bool leader){
    float j=leader?0:11,brace=g(t,68+j,16)+.31f*g(t,99,16),press=wind*.57f+brace;
    V foot=rail(x,0,0),hip=foot+V(48+119*brace,861-192*brace,21);
    float flinch=g(t,55+j,8);
    V neck=hip+V(-117-142*press+131*flinch,601-94*brace+46*flinch,-61-119*wind);
    V head=neck+V(-48,151,-18);
    V coat=leader?orange:straw;
    V axis=unit(neck-hip);
    Frame body=poles(hip-axis*148,axis,V(-1,0,-.41f));
    torso(s,body,len(neck-hip)+151,227,.81f,dark,umber(),.61f);
    for(float d:{-1.f,1.f}){
        V step=rail(x+d*204,0,0)+Z*(d*86);
        V thigh=hip+Z*81*d;
        V knee=elbow(thigh,step+Y*94,V(-1,0,d*.42f),428,424);
        sleeve(s,thigh+Y*39,knee-Y*56,116,slate,CLOTH,.64f);
        sleeve(s,knee+Y*45,step+Y*61,69,dark,CLOTH,.72f);
        boot(s,step,-1,rust*.58f);
    }
    Frame face=pose(head,-1.403f-.71f*S(19+j,64+j,t)+.27f*brace,.32f*brace-.24f+wind*.36f,.035f);
    Player p{s};p.skull=face;p.root=neck-Y*63;p.light=true;p.makeup=0;p.age=.98f;p.gaze={-11344,-7331,-11000};p.neck(1.37f);
    {
        Local h(s,sized(face,1.17f));p.head();beard(s,p,rgb(0x3a2118),54,19);
        s.egg({0,14,-47},{83,98,62},umber(),HAIR,16,9);
        turn(s,{0,54,-3},{{-17,84},{3,144},{8,145},{9,84},{49,81},{70,67},{73,1}},rust*.51f,CLOTH,28);
        ring(s,{0,69,-3},Y,84,6,coat,CLOTH,24);
    }
    auto cape=[&](float u,float v){
        float chord=2*u-1;
        float billow=sn(11*v+2.4f*chord-.158f*t)+.48f*sn(29*v+5*chord-.28f*t);
        float fold=sn(15*chord+4*v+.8f*billow);
        float free=wind*(.88f+.18f*sn(.112f*t+1.9f*v+j))+.076f*buck;
        float len=1161+137*sn(pi*u)+51*sn(19*u);
        float d=len*v;
        return neck+V(21+d*(.35f+.62f*free)+billow*42*v+fold*24,
                          14-d*(.88f-.69f*free)+billow*138*v*(.32f+free)+sq(chord)*v*51+fold*23,
                          chord*(237+211*v)+v*(94*billow+88*sn(v*4-t*.12f))+72*fold*v);
    };
    s.grid(48,37,CLOTH,[&](float u,float v){return Point(cape(u,v),coat*(.95f+.15f*sn(30*u+v)),u*831,v*1275);});
    for(float v:{.94f,.98f})s.tube(53,5,GOLD,pearl,[&](float u){return cape(u,v);},4.8f);
    band(s,neck-Y*96,neck+Y*58,118,coat,coat*1.2f);
    for(float d:{-1.f,1.f}){
        V hand=rail(x-384*d,d),shoulder=neck+V(-19,-88,d*164);
        V wrist=hand+V(34,56,-d*73);
        float lift=d<0?window(44+j,61+j,92+j,113+j,t):0;
        wrist=mix(wrist,head+V(-227,52,-33),lift);
        V arm=elbow(shoulder,wrist,V(1,-.73f,.7f*d),318,307);
        sleeve(s,shoulder+Y*49,arm+unit(arm-shoulder)*32,103,coat,CLOTH,1.03f);
        sleeve(s,arm+Y*40,wrist-Y*17,83,slate,CLOTH,.88f);
        band(s,wrist+unit(arm-wrist)*57,wrist,52,rust,straw);
        Frame frame=poles(wrist,mix(V(-.18f,-.21f,d),V(-.21f,.73f,-.64f),lift),Y);
        Glove glove{s,frame,rgb(0xaa5d2e),1.17f,d,PLANK};glove.thumb=.84f;glove.spread=.04f;
        float grip=.71f+.44f*S(1,19,t)-.94f*lift;
        glove.poseHand({grip,grip+.04f,grip+.076f,grip+.13f});
    }
 }
 float crevice(float x,float y)const{return abs(wash(x,y))*1.31f+.67f*abs(wash(x*2.1f,y*1.94f))+.32f*abs(wash(x*4.05f,y*3.9f))+.127f*abs(wash(x*9.1f,y*7.3f));}
 void peaks(){
    for(int j=0;j<4;j++){
        float z=-18700-j*11900,step=1+j*.49f;
        s.grid(269,82,ROCK,[&](float u,float v){
            float x=(u-.5f)*52400*step;
            float k=x*.000167f+4*j;
            float seam=crevice(k+.71f*v,v*3.4f+j);
            float skyline=4102+j*1750+3122*sn(.75f*k)+1850*sn(4.3f*k)+3791*seam;
            if(j==0)skyline=11411+2141*seam+4664*sn(k*1.79f)-20736*S(-10260,-1459,x)+8421*S(6332,17316,x);
            if(j==1)skyline-=11340*g(x,6131,10157);
            if(j>1)skyline-=10560*g(x,6331,18600);
            float y=mix(-36221.f,skyline+401*wash(k*9,4*j),v);
            float d=z+2528*seam+1276*sn(4*k+v*3)-2381*v-2326*sn(2*k+v*1.3f);
            float r=1.7f+wash(7*k,12*v);
            return Point({x,y,d},slate*r,k*17,v*77);
        });
    }
    for(int j:{-1,1}){
        V centre(19110*j,0,-4110*j);
        auto top=[&](float x,float z){
            return 2260+2151*crevice(x*.00041f,z*.00036f)+2617*sn(z*.00051f+x*.0001f)+pos(j*x-14666)*1.29f;
        };
        s.grid(129,65,ROCK,[&](float u,float v){
            float z=-18111+33621*u;
            float scar=crevice(13*u+v*1.9f,6*v);
            float x=j*(12200+3790*scar+2261*sn(21*u)+830*cs(7*v+13*u));
            float y=mix(-27000.f,top(x,z),v);
            return Point({x,y,z},dark*(.89f+.28f*scar),u*78,v*74);
        });
    }
    s.grid(40,10,SKY,snow,18,10,[&](float u,float v){return V(420000*(u-.5f),145000*v-62000,-109000);});
 }
 V path(float u){
    return V(-13320+9733*(1-expf(-u*2.47f))+1233*sn(u*5.7f),14233-42100*u,-15200+7090*u+1600*sn(u*4));
 }
 void plume(){
    // Snow follows the chute before leaving its lip. All billows retain
    // their local marks while they accelerate and roll through the light.
    float head=1.2f*sq(sat((t+21)/164));
    s.grid(63,95,SNOW,[&](float u,float v){
        float h=head*v,q=u*2-1;
        float spread=1541+3191*h+309*sn(h*17);
        V p=path(h)+V(q*spread,211*sn(11*q+17*h),(1-q*q)*1215+483*ink(7*q,24*h-t*.17f));
        return Point(p,snow,u*24,h*118-t*.66f);
    });
    for(int i=0;i<169;i++){
        float age=(t+21-129*noise(i,17))/164;
        if(age<=0)continue;
        float h=1.2f*age*age;
        float rr=(361+976*noise(i,33))*(.51f+1.31f*h)*S(0,.103f,age);
        V p=path(h)+V(randpm(i,5)*(1091+4111*h),randpm(i,3)*1923,randpm(i,6)*1791+599);
        float theta=t*.059f+noise(i)*3;
        s.grid(14,9,SNOW,[&](float u,float v){
            float a=tau*u,l=(v-.5f)*pi;
            V n=pitch({sn(a)*cs(l),sn(l),cs(a)*cs(l)},theta);
            float k=1+.16f*sn(9*l+3*a+i)*cs(l)+.121f*cs(5*a)*sn(6*l)*cs(l);
            return Point(p+n*V(.97f,1.4f,.97f)*k*rr,snow*(.79f+.29f*noise(i,29)),u*15,v*9);
        },true);
    }
 }
 void powderTrails(){
    for(int i=0;i<249;i++){
        float age=(t+18-126*noise(i,2))/164;
        if(age<0)continue;
        float v=1.2f*age*age;
        V start=path(v)+V(randpm(i,3)*(1711+3766*v),randpm(i,31)*1733,1290+1446*noise(i,37));
        float size=32+101*noise(i,5);
        float breadth=231+3682*v*noise(i,12);
        s.tube(9,5,SNOW,snow,[&](float u){
            return start+V((-117+v*1443)*u+81*sn(5*u+i),-breadth*u,112*sn(2*u));
        },[&](float u){return size*sn(pi*u)*S(0,.05f,age);});
    }
 }
 void build(){
    float progress=S(0,138,t),alt=S(31,143,t);
    float distance=1190+26360*powf(S(-2,141,t),.77f);
    V hand=rail(816,1);
    V focus=mix(hand,V(2004,900,0),S(4,49,t))-V(3367,81,1756)*S(46,130,t);
    V eye=focus+V(distance*(-.36f+.644f*alt),distance*(.218f-.161f*progress),distance);
    s.cam=View(s.W,s.H,eye,focus,1.023f-.18f*progress);
    s.shadows(1200,{-6200,7230,-3400},{1817,1325,7},.97f);
    s.def=slate;
    peaks();plume();powderTrails();bridge();alpinist(1200,true);alpinist(3764,false);
 }
 V light(Surface m,int x,int y){
    auto [p,n,c,v,u,w,mat]=m;
    float dist=len(p-s.cam.f.p);
    V sun=unit(V(-.37f+.73f*opening,.67f,-.82f)),ray=-v;
    float shaft=g(ray.x-ray.y*.67f,.044f-.593f*opening,.095f+.157f*opening);
    float veil=sat(.67f+.47f*wash(ray.x*7+wind,ray.y*11+t*.009f));
    float spray=1-S(2260,15940,abs(p.y+5150));
    if(mat==SKY){
        float cloud=ink(12*ray.x,41*ray.y+t*.015f);
        V blue=mix(rgb(0xffb16d),rgb(0x273c59),S(.01f,.48f,ray.y+.1f*cloud));
        float halo=bell((ray.x+.084f)/.129f)*bell((ray.y-.137f)/.091f);
        return mix(blue,pearl,S(-.18f,.71f,cloud+shaft*1.44f-.16f))+V(89,64,49)*halo;
    }
    float edge=1-sat(dot(n,v)),value=dot(n,sun),key=pos(value);
    bool avalanche=mat==SNOW,rock=mat==ROCK;
    float tooth=wash(u*2.7f,w*5.7f)+.48f*wash(u*6.4f,w*12.3f);
    float drag=ink(u*.9f+w*.24f,w*1.3f);
    float paint=s.control?0:1;
    V result;
    if(rock||avalanche){
        float level=avalanche?1:S(.124f,.68f,n.y+S(3000,19611,p.y)*.61f+paint*(.29f*drag+.15f*tooth));
        float val=.27f+.53f*key+.29f*shaft*(.36f+.64f*opening)+.31f*pos(n.y);
        if(avalanche)val=.637f+.161f*dot(n,unit(V(.77f,.54f,.23f)))+.24f*shaft*(.58f+.44f*opening)+.18f*pos(n.y)+.16f*edge;
        float broken=val+paint*(.159f*tooth+.237f*drag);
        V earth=mix(rgb(0x10243a),rgb(0x967658),sat(broken*.87f-.18f));
        V cold=mix(rgb(0x526782),snow,S(.38f,1.09f,broken));
        V high=mix(cold,pearl,shaft*key*.52f);
        if(avalanche)high=high*V(1.08f,1.07f,1.04f)+V(16,14,11);
        result=mix(earth,high,level);
        if(!s.control){
            float flecks=S(.29f,.88f,.57f*tooth+.5f*drag+.21f*sn(w*11+6*drag))*(.36f+.57f*level);
            result+=V(66,59,42)*flecks;
        }
        if(!avalanche&&abs(p.x)>11130&&p.z>-12900)result*=.366f;
    }else{
        float shadow=key>0?s.pcf(p,n,9,1.41f):0;
        result=c*(.35f+.72f*shadow*key+.21f*pos(n.y)+paint*.081f*drag)+V(9,13,23);
        result+=pearl*(.72f*sq(edge)*(.25f+key)+.24f*pos(n.y)*shaft);
        if(mat==GOLD||mat==CLOTH)result+=c*(.28f+.25f*shaft);
        if(mat==GLINT)return c;
    }
    float horizon=S(-2700,-64100,p.z);
    float wisps=s.control?0:ink(p.x*.00036f+t*.046f,p.y*.00081f+p.z*.00016f);
    float fog=sat(.71f*horizon+S(-1500,-15100,p.z)*(.105f+.32f*wisps+.31f*spray*(1-opening)+.21f*veil));
    fog*=avalanche?.27f:1;
    V mist=mix(rgb(0x6c899f),rgb(0xf8cc97),sat(shaft*(.57f+.69f*opening)+.29f*spray));
    return mix(result,mist,fog);
 }
  // Integrate the chord inside each ellipsoid up to the nearest surface.
 // Density and extinction are accumulated before the painted resolve.
 void drift(){
    vector<float> cloud(s.w*s.h),light(s.w*s.h);
    auto pocket=[&](V p,float rx,float ry,float rho,float power){
        if(rho<.001f)return;
        V m=s.cam.screen(p)*.5f;
        float d=.5f/m.z;
        float sx=rx*s.cam.lens*.5f/d,sy=ry*s.cam.lens*.5f/d;
        if(d<ry*.67f||sx<=0||sy<=0)return;
        int a=max(0,int(m.x-sx)),b=min(s.w,int(m.x+sx+1));
        int h=max(0,int(m.y-sy)),k=min(s.h,int(m.y+sy+1));
        if(a>=b||h>=k)return;
        for(int y=h;y<k;y++){
            float q=1-sq((y-m.y)/sy);if(q<=0)continue;
            for(int x=a;x<b;x++){
                float w=q-sq((x-m.x)/sx);
                if(w<=0)continue;
                int i=y*s.w+x;
                float L=sqrt(w),before=(1/max(1e-8f,s.z[i])-d)/rx;
                if(before<-L)continue;
                float tau=rho*(L+min(L,before))*w;
                cloud[i]+=tau;light[i]+=tau*power;
            }
        }
    };
    float front=1.2f*sq((t+21)/164);
    for(int i=0;i<207;i++){
        float age=(t+21-123*noise(i,1))/164;
        if(age<=0)continue;
        float v=1.2f*age*age;
        V p=path(v);
        float size=(1379+2267*noise(i,17))*(.57f+.91f*v);
        p.x+=randpm(i,3)*(1711+4431*v)+size*sn(i+t*.088f)*.32f;
        p.y+=randpm(i,31)*2117;
        p.z+=1131+2546*noise(i,37);
        float power=.29f+.58f*noise(i,68)+.21f*S(-11000,-1000,p.y);
        pocket(p,size*.76f,size*(.86f+noise(i,99)*.74f),.159f*S(0,.11f,age),power);
    }
    for(int j=0;j<77;j++){
        float age=(t-58-34*noise(j,12))/66;
        if(age<=0)continue;
        V p(-9911+age*(10014+5712*noise(j,82)),randpm(j,21)*2117-1041-3422*age*age+2111*sn(j+age*3),-7408+5511*age+2107*randpm(j,29));
        float size=1103+2609*noise(j,11);
        pocket(p,1.61f*size,.66f*size,.26f*S(0,.24f,age)*S(1.33f,.46f,age),.34f+.51f*noise(j,16));
    }
    for(int j=0;j<27;j++){
        float x=randpm(j,17)*22800,z=-17836+randpm(j,71)*6900;
        V p(x+5131*opening,-4635+randpm(j,9)*3416,z);
        pocket(p,9633,2961,.29f*(1-.72f*opening),.26f+.49f*noise(j,71));
    }
    for(int i=0;i<s.w*s.h;i++)if(cloud[i]>.0001f){
        int x=i%s.w,y=i/s.w;
        float x1=x/float(s.w),y1=y/float(s.h);
        float grain=s.control?0:ink(x1*26.f-t*.1f,y1*43.f-t*.21f);
        float density=cloud[i]*(1+.68f*grain);
        V c=mix(rgb(0x667e9d),rgb(0xfff4dc),sat(light[i]/cloud[i]+.12f*grain));
        s.color[i]=mix(s.color[i],c,1-expf(-density));
    }
 }
 void finish(){
    s.proof([&](Surface a,int x,int y){return light(a,x,y);});
    drift();
    if(!s.control){
        grade(s,.131f,.44f,5.74f,.184f,.32f);
        vector<V> plane=s.color;
        for(int y=4;y<s.h-4;y++)for(int x=4;x<s.w-4;x++){
            int i=y*s.w+x;
            float flick=wash(.13f*x+.05f*y,.41f*y)+.51f*wash(.42f*x,y*.83f);
            int d=int(flick*3);
            V stroke=plane[i+d+(d>0?-1:1)*s.w];
            s.color[i]=mix(plane[i],stroke,.21f+.22f*sat(abs(flick)));
        }
    }
 }
};
void run(Stage&s){Gorge g(s);g.build();g.finish();}
}
