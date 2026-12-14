#pragma once
namespace moving {
const V ink=C(0x172337),night=C(0x29334c),butter=C(0xffe0a9),ivory=C(0xfff2cf),denim=C(0x215aaa),skycoat=C(0x5da9e9),brass=C(0xf4ac47),saffron=C(0xffae0c),fire=C(0xdf2822),beak=C(0xfc7421),panels=C(0x94392f),nook=C(0x742327),wood=C(0x5d2924),tile=C(0x23628e),glow=V(407,287,135);
struct Run {
    int dep;
    float t,progress,thrust,delta,end,go,angle,turn;
    Frame location(float f) const {
        float a=(dep?(dep&1?-.181f:.213f):-.048f)*(1-S(.132,.915,f));
        return pose({-.68f*a,0.f,go-f*delta},a);
    }
    Run(int level,float time):dep(level),t(time){
        go=dep?.078f:2.227f;delta=go+.738f;
        float at=-.035f+.256f*dep;
        end=at+(dep?.457f:.542f);
        progress=S(at,end,time);thrust=window(at-.083f,at+.095f,end-.093f,end+.028f,time);
        angle=(dep?(dep&1?-.181f:.213f):-.048f)*(1-S(.132,.915,progress));turn=S(end-.01f,end+.112f,t);
    }
};
// Feet lock to their most recent station on the curve. A half cycle for support, a half cycle to change platforms.
void porter(Salon& s,const Run& k,int d){
    float t=k.t,u=k.progress,freq=k.delta/.461f,step=u*freq+(d==1?.25f:0);
    float posePhase=step*tau;
    float strain=k.thrust,look=k.turn;
    float take=(d>0?S(k.end+.045f,k.end+.191f,t):look);
    float wave=window(k.end+.024f,k.end+.148f,k.end+.352f,k.end+.451f,t)*(d<0);
    V p={d*1.153f,0,.928f};
    Frame base=k.location(u);
    V rollOff={.022f*sn(posePhase),-.018f*cs(posePhase*2)-.027f*strain,.024f-.074f*strain};
    Local l(s,pose(p));
    const int n=k.dep<2?22:14;
    for(float side:{-1.f,1.f}){
        float station=step+(side==1?.5f:0.f);
        float start=floorf(station+.25f);
        float a=(start-station)/freq, b=1.f/freq+a, swing=lin(.25f,.75f,station-start);
        auto posAt=[&](float h){
            return base.inverse(k.location(sat(h))(p+V(.078f*side,0,0)))-p;
        };
        V foot=mix(posAt(u+a),posAt(u+b),smooth(swing));
        foot+=V(.021f*side,.059f,.006f)*sq(sn(swing*pi))*strain;
        V heel=foot+V(0,.034f,.021f);
        s.sweep({heel,heel+Y*.057f,rollOff+V(.081f*side,.142f,0)},{{.026,.028},{.032,.029},{.041,.046}},beak,WAX,10,2);
        {
            Local shoe(s,pose(heel,.104f*side,-.24f*sn(swing*tau)*strain));
            s.ell({0,0,-.033},{.062f,.031f,.09f},beak,WAX,12);
            for(int toe=-1;toe<=1;toe++)s.ell({toe*.033f,-.004f,-.094f+abs(toe)*.013f},{.025f,.026f,.057f},beak,WAX,10,pose({},-.177f*toe));
        }
    }
    Frame body=pose(rollOff+Y*.33f,-d*take*.65f,-.127f-.236f*strain,.109f*cs(posePhase)+.13f*d*take);
    {
       Local coat(s,body);
       s.grid(n,20,CLOTH,[&](float a,float v){
           V q=profile({{0,-.237,0},{.162,-.178,.14},{.201,-.072,.187},{.179,.060,.165},{.137,.175,.13},{.072,.219,.078},{0,.226,0}},v);
           float z=cs(a*tau);
           return Point({q.x*sn(tau*a),q.y,q.z*z},mix(ink,ivory,S(-.34f,-.57f,z)),a,v);
       },true);
       s.sweep({{0,-.073,.092},{0,-.15,.175},{0,-.194,.254}},{{.11,.069},{.108,.052},{.021,.007}},night,CLOTH,12,3);
       s.hoop({0,.155,0},.15,.034,fire,CLOTH,Y,n);
       s.hoop({0,.177,.001},.15,.012,saffron,SILK,Y,n);
       V tip={d*(.164f+.041f*sn(27*t)+.165f*take),-.021f+.046f*sn(45*t+d),.273f+.032f*cs(22*t)-.082f*take};
       s.sweep({{d*(.072f+.074f*take),.15,.088f},{d*(.124f+.105f*take),.104f,.186f-.051f*take},tip,tip+V(.031f*d,-.06f,.01f)},{{.068,.027},{.053,.023},{.046,.016},{.05,.017}},fire,SILK,8,3);
       for(float a:{-.4f,0.f,.4f})s.stick(tip+V(a*.12f,-.045f,.015f),tip+V(a*.118f+.017f*d,-.087f,.015f),.008f,saffron,CLOTH,5);
    }
    for(int i:{-1,1}){
       float x=i*.122f,f=i==d?wave:0;
       V a=body(i*.122f,.112f,0),b={x,.482f,-.289f};
       b=mix(b,{i*(.361f+.104f*sn(52*t)),.729f+.073f*cs(52*t),-.071f},f);
       V elbow=mix(a,b,.47f)+V(i*.077f,-.051f,.011f+.01f*sn(21*t));
       s.sweep({a,elbow,b,b+unit(b-elbow)*.044f},{{.072,.06},{.063,.052},{.055,.036},{.013,.012}},night,CLOTH,12,4,Y);
       s.ell(b,{.067f,.033f,.042f},ink,CLOTH,12);
    }
    float gaze=(d>0? -1:1)*(2.513f-.79f*strain-2.051f*take-.16f*sn(14*t+k.dep));
    gaze+=k.dep==0&&d==-1?1.886f*S(.412f,.164f,t):0;
    V head=body(0,.269f,-.018f);
    Local hat(s,pose(head,gaze,.145f*strain+.138f*sn(19*t+d),d*(.104f+.162f*sn(11*t))));
    s.ell({},{.199f,.185f,.185f},ink,CLOTH,n);
    float blink=1.f-.943f*g(frac(2.5f*t+.24f*d),.407f,.043f);
    for(int i:{-1,1}){
        Frame side=pose({.085f*i,-.004f,.126f},i*.37f);
        s.ell(side.p,{.096f,.127f,.058f},ivory,CLOTH,n,side);
        s.ell(side(0,.017f,.052f),{.028f,.042f*blink,.019f},C(0x0f1021),EYE,14,side);
        if(blink>.45f)s.ell(side(-.008f,.035f*blink,.069f),{.008f,.009f,.005f},ivory,GLINT,8);
        s.ell(side(.034f*i,-.047f,.051f),{.035f,.013f,.006f},C(0xf19868),FACE,10,side);
    }
    s.sweep({{0,-.025,.148},{0,-.036,.203},{0,-.049,.248},{0,-.059,.265}},{{.071,.031},{.067,.028},{.044,.015},{.019,.002}},beak,WAX,12,3,Y);
    s.ell({0,-.062f-.023f*wave,.203f},{.064f,.021f,.061f},C(0xe14c11),WAX,14,pose({},0,.39f*wave));
    s.lathe({0,.122,0},{{.158,0},{.141,.032},{.16,.121},{.154,.137},{.097,.155},{0,.158}},fire,CLOTH,n,3);
    s.hoop({0,.149,0},.146,.013,brass,BRASS,Y,n);
    s.hoop({0,.24,0},.159,.009,saffron,SILK,Y,n);
    s.ell({0,.19,.152},{.032,.039,.014},saffron,BRASS,12);
    s.ell({0,.285,0},{.029,.017,.029},brass,BRASS,10);
}
void lantern(Salon& s,V p,float r,bool mounted=true){
 Local l(s,pose(p).scale(r));
 if(mounted)s.rod({0,-.121,-.313},{0,-.121,0},.025,brass,BRASS,8);
 s.lathe({},{{0,-.193},{.09,-.143},{.094,-.111},{.02,-.103}},brass,BRASS,8,2);
 s.lathe({},{{.077,-.117},{.117,.092},{.115,.115}},glow,LAMP,8,1);
 for(int i=0;i<6;i++){
    V q=yaw(X,i*tau/6);s.stick(q*.076f-Y*.117f,q*.115f+Y*.114f,.008,wood,MATTE,6);
 }
 s.lathe({},{{.041,.093},{.153,.109},{.1,.159},{.027,.213},{0,.244}},wood,BRASS,8,2);
}
void house(Salon& s,int dep){
    Run r(dep,s.t);
    bool child=dep<3&&(!s.control||dep==0);
    float contact=child?S(.32f,.72f,r.progress):0;
    // Split the elevation at the arch. The nested levels share one depth and shadow pass.
    float ledge=dep?1.303f:5.8f,back=-2.49f;
    s.box({0,-.074f,.5f*(ledge+back)},{5.82f,.143f,ledge-back},denim,ARCH);
    s.grid(4,6,EDIT1,[&](float u,float v){return Point({5.81f*(u-.5f),0,mix(back,ledge,v)},C(0xba6939),5.81f*u,mix(back,ledge,v));});
    s.box({0,-.103f,ledge},{5.869f,.047f,.031f},brass,BRASS);
    for(float z:{-.024f,.302f}){
       s.box({0,.004f,z},{3.648f,.007f,.054f},brass,BRASS);
    }
    s.box({0,.003f,.139f},{3.581f,.005f,.291f},night,MATTE);
    for(int i=-8;i<=8;i++){
       Local badge(s,pose({i*.205f,.008f,.136f},pi*.25f));
       s.box({},{.094f,.004f,.094f},i%2?ivory:brass,WAX);
    }
    s.box({0,1.625f,back},{5.81f,3.25f,.087f},nook,EDIT2);
    s.box({0,3.411f,-1.251f},{5.84f,.368f,2.53f},skycoat,ARCH);
    for(int side:{-1,1}){
        s.box({2.84f*side,1.648f,-1.26f},{.124f,3.34f,2.51f},denim,EDIT2);
        s.box({2.912f*side,1.648f,-1.26f},{.021f,3.34f,2.51f},denim,ARCH);
        for(int i=1;i<=12;i++)s.box({2.926f*side,.245f*i,-1.26f},{.024f,.021f,2.51f},skycoat,ARCH);
        for(float z:{-.694f,-1.831f})for(float y:{.935f,2.302f}){
            float out=side*2.935f;
            s.box({out,y,z},{.065f,1.066f,.711f},ivory,ARCH);
            s.box({out+.033f*side,y,z},{.054f,.924f,.565f},tile,ARCH);
            s.box({out+.063f*side,y,z},{.02f,.802f,.471f},C(0xffc770),LAMP);
            for(int k=-1;k<=1;k++)s.box({out+.093f*side,y+.213f*k,z},{.048f,.025f,.496f},ivory,ARCH);
            s.box({out+.094f*side,y,z},{.052f,.845f,.033f},ivory,ARCH);
            s.box({out+.096f*side,y-.526f,z},{.237f,.097f,.835f},butter,ARCH);
        }
        s.box({2.352f*side,1.645f,-.086f},{1.107f,3.26f,.168f},skycoat,ARCH);
        s.box({1.79f*side,1.56f,.018f},{.153f,3.111f,.154f},ivory,ARCH);
        s.box({1.788f*side,1.5f,.106f},{.039f,3.f,.023f},butter,ARCH);
        for(int y=1;y<13;y++)s.box({2.374f*side,.245f*y,0},{.998f,.018f,.027f},C(0x3181cb),ARCH);
        for(float y:{.096f,2.643f,3.15f}){
            s.box({1.789f*side,y,.035f},{.312f,.103f,.239f},ivory,ARCH);
            s.box({1.789f*side,y+.067f,.035f},{.226f,.04f,.211f},brass,BRASS);
        }
        float x=2.342f*side;
        for(float y:{1.064f,2.341f}){
            s.box({x,y,0},{.688f,1.014f,.093f},ivory,ARCH);
            s.box({x,y,.054f},{.565f,.89f,.064f},denim,ARCH);
            s.box({x,y,.094f},{.504f,.82f,.015f},C(0xffbd68),LAMP);
            for(int i=-1;i<=1;i++)s.box({x,y+.205f*i,.114f},{.55f,.031f,.022f},butter,ARCH);
            s.box({x,y,.111f},{.032f,.835f,.027f},butter,ARCH);
            s.box({x,y-.51f,.063f},{.806f,.072f,.224f},ivory,ARCH);
        }
        lantern(s,{1.798f*side,1.91f,.226f},dep?.787f:1.361f);
        // The return flight runs up the inside wall. Its brass rail swings clear ahead of the incoming wheels.
        for(int k=0;k<11;k++)s.box({side*(1.653f+.436f*contact),.09f*(k+1),-2.226f+.145f*(10-k)},{1.114f,.18f*(k+1),.144f},panels,MATTE);
        Local rail(s,pose({side*1.59f,0,-2.313f},side*(.075f+.391f*contact)));
        for(int k=0;k<10;k++){
            float z=k*.157f,y=1.876f-k*.164f;
            s.rod({0,y,z},{0,y+.56f,z},.024,brass,BRASS,8);
            s.ell({0,y+.377f,z},{.046f,.08f,.046f},butter,WAX,8);
        }
        s.rod({0,2.446f,0},{0,.964f,1.43f},.051f,wood,MATTE,10);
        s.ell({0,.959f,1.425f},{.097f,.101f,.097f},brass,BRASS,12);
    }
    s.box({0,.106f,-2.412f},{5.64f,.212f,.055f},wood,ARCH);
    s.box({0,2.226f,-2.389f},{1.f,1.241f,.092f},brass,BRASS);
    s.box({0,2.226f,-2.322f},{.882f,1.121f,.067f},denim,MATTE);
    V bob=V(0,2.718f,-2.268f)-roll(Y,.226f*sn(17*tau/3*s.t+.097f*dep))*.793f;
    s.rod({0,2.718f,-2.268f},bob,.025,brass,BRASS,8);
    s.ell(bob,{.184f,.19f,.046f},C(0xffcb63),BRASS,18);
    for(int i=-1;i<=1;i++)lantern(s,{i*1.25f,1.065f,-2.16f},1.15f);
    for(int side:{-1,1}){
        s.grid(22,1,ARCH,[&](float u,float v){float a=u*pi*.5f;return Point({side*1.795f*sn(a),mix(2.669f+.501f*cs(a),3.372f,v),.002f},skycoat);});
    }
    for(int i=0;i<3;i++)s.rope([&](float u){return V((1.743f+.062f*i)*cs(pi*u),2.669f+(.454f+.062f*i)*sn(pi*u),.055f);},i==1?.055f:.03f,i==1?ivory:brass,i==1?ARCH:BRASS,48,8);
    s.box({0,3.446f,-1.175f},{6.05f,.135f,2.839f},ivory,ARCH);
    s.box({0,3.533f,-1.175f},{6.081f,.051f,2.891f},brass,BRASS);
    // Scalloped zinc, two dormers and the railway clock.
    s.grid(36,28,EDIT3,[&](float a,float b){return Point({(a-.5f)*(6.09f-.672f*b),3.543f+.941f*b,.244f-.623f*sqrt(b+.001f)},tile,a*24,b*6);});
    for(int d:{-1,1}){
        s.grid(14,1,ARCH,[&](float v,float b){return Point({d*(3.045f-.336f*v),3.543f+.941f*v,mix(-2.454f,.244f-.623f*sqrt(v+.001f),b)},denim);});
        s.rope([&](float u){return V(d*(3.045f-.336f*u),3.543f+.941f*u,.244f-.623f*sqrt(u+.001f));},.038f,brass,BRASS,12);
    }
    s.box({0,4.481f,-1.406f},{5.453f,.083f,2.135f},denim,ARCH);
    s.box({0,4.542f,-1.406f},{5.59f,.048f,2.153f},butter,ARCH);
    for(int d:{-1,1}){
       float x=1.721f*d;
       s.box({x,4.008f,-.123f},{.688f,.822f,.488f},denim,ARCH);
       s.box({x,4.01f,.124f},{.535f,.691f,.049f},butter,ARCH);
       s.box({x,4.01f,.153f},{.427f,.568f,.043f},C(0xffcb71),LAMP);
       s.box({x,4.01f,.196f},{.047f,.66f,.044f},ivory,ARCH);
       s.box({x,4.01f,.196f},{.48f,.048f,.044f},ivory,ARCH);
       for(int i:{-1,1})s.beam({x+i*.434f,4.305f,.074f},{x,4.653f,.074f},.091,.531,ivory,ARCH);
       for(int i=0;i<2;i++)s.lathe({d*(2.255f+.242f*i),4.48f,-1.653f},{{.111,0},{.11,.314},{.135,.354},{.128,.399},{.087,.411},{.075,.211}},panels,ARCH,12,1);
    }
    s.rod({0,4.104f,-.244f},{0,4.104f,.188f},.607f,denim,ARCH,36);
    s.hoop({0,4.104f,.211f},.526f,.058f,ivory,ARCH,Z,48,10);
    s.rod({0,4.104f,.198f},{0,4.104f,.219f},.478f,ink,MATTE,44);
    for(int k=0;k<12;k++){
       V q=roll(Y,k*tau/12);s.stick(V(0,4.104f,.233f)+q*.369f,V(0,4.104f,.233f)+q*.444f,.021,brass,BRASS,6);
    }
    s.rod({0,4.104f,.239f},{-.209f,4.198f,.239f},.036,butter,WAX);
    s.rod({0,4.104f,.251f},V(0,4.104f,.251f)+.347f*roll(Y,-1.161f-.655f*s.t-.369f*r.progress),.019,ivory,WAX);
    s.ell({0,4.104f,.27f},{.041f,.041f,.031f},brass,BRASS,10);
    if(!child)return;
    Local cart(s,r.location(r.progress));
    // The red dray is separate from the building. One ivory witness spoke reveals each wheel's roll past the doorstep.
    s.box({0,.322f,-.287f},{2.945f,.103f,1.868f},fire,WAX);
    s.box({0,.365f,-.287f},{2.966f,.022f,1.881f},brass,BRASS);
    for(int d:{-1,1}){
       for(float z:{-1.024f,.414f}){
          V p={1.437f*d,.177f,z};
          Local hub(s,pose(p,0,-r.progress*r.delta/.177f));
          s.rod({-.222f*d,0,0},{.052f*d,0,0},.045f,brass,BRASS,12);
          s.hoop({},.145f,.032f,ink,RUBBER,X,24,9);
          s.hoop({},.126f,.019f,fire,WAX,X,24,7);
          for(int i=0;i<8;i++){
              V spoke=pitch(Y,tau*i/8);
              s.rod({0,0,0},spoke*.123f,i?.009f:.017f,i?brass:ivory,i?BRASS:WAX,6);
          }
          s.ell(X*.039f*d,{.038f,.041f,.041f},brass,BRASS,12);
          s.ell(X*.067f*d,{.016f,.024f,.024f},fire,WAX,10);
       }
       s.box({1.251f*d,.241f,-.26f},{.165f,.094f,1.794f},fire,WAX);
       s.box({1.251f*d,.186f,-.26f},{.158f,.027f,1.798f},wood,MATTE);
       for(int i:{-1,1})s.rod({d*1.153f+i*.198f,.274f,.57f},{d*1.153f+i*.198f,.482f,.639f},.021f,brass,BRASS,8);
       s.rod({d*1.153f+.208f,.482f,.639f},{d*1.153f-.208f,.482f,.639f},.031f,brass,BRASS,10);
       porter(s,r,d);
    }
    {Local inner(s,pose({0,.447f,0}).scale(.473f));house(s,dep+1);}
}
}
void homeward(Salon& s){
    using namespace moving;
    float t=s.t,k=S(.188f,.605f,t),j=S(.559f,.978f,t);
    float yawcam=mix(-1.222f,.038f,k);
    V aim={mix(-.35f,0.f,k),mix(1.246f,.983f,j)+.054f*(1-k),mix(1.673f,-.723f,S(.124f,.66f,t))};
    float reach=5.838f-.945f*k-2.739f*j;
    V eye=aim+V(sn(yawcam)*reach,mix(-.247f,.144f,k),cs(yawcam)*reach);
    s.cam=View(s.W,s.H,eye,aim,.886f+.014f*k);
    s.lamp({0,1.26f,.672f},{-.74f,.717f,.93f},6.76f,1600);
    s.key={.818f,.591f,.424f};s.fill={.639f,.61f,.676f};s.sky={.117f,.116f,.137f};s.glance={.348f,.244f,.117f};
    s.glow=.245f;s.threshold=172;s.vignette=.193f;s.focus=len(eye-aim);s.iris=1.71f;
    s.grid(36,18,EDIT1,[&](float u,float v){return Point({(u-.5f)*40,-.143f,(v-.5f)*22},C(0xb89871),40*u,22*v);});
    // A quieter street beyond the moving house gives a second, stationary plane of reference.
    for(int i=0;i<13;i++){
        float z=1.964f*i-8.755f,h=2.026f+.337f*(i%4)+.741f*noise(i,5);
        V wall=mix(C(0xaf755b),C(0xc3a379),noise(i,37));
        V roof=mix(C(0x314b69),C(0x515c7c),noise(i,41));
        s.box({10.171f,h*.5f,z},{2.384f,h+.346f,1.971f},wall,ARCH);
        s.box({10.151f,h+.209f,z},{2.751f,.112f,2.047f},butter,ARCH);
        s.grid(8,3,ARCH,[&](float u,float v){
           float q=(u-.5f)*pi;
           return Point({10.184f+1.354f*sn(q),h+.222f+.965f*cs(q),z+(v-.5f)*1.974f},roof);
        });
        s.box({10.042f,h+.91f,z-.622f},{.226f,1.11f,.274f},panels,ARCH);
        for(int side:{-1,1})for(int k=0;k<3;k++){
            float y=.493f+k*.785f;
            s.box({8.978f,y,z+side*.425f},{.121f,.539f,.392f},ivory,ARCH);
            s.box({8.909f,y,z+side*.425f},{.042f,.435f,.289f},denim,ARCH);
            s.box({8.88f,y,z+side*.425f},{.048f,.038f,.284f},butter,ARCH);
        }
    }
    for(int i=0;i<4;i++){
        float x=4.14f+i*.994f,z=2.372f+i*1.452f;
        s.lathe({x,-.142f,z},{{.179f,0},{.221f,.361f},{.264f,.444f},{.244f,.511f},{0,.487f}},C(0xb9451d),WAX,16,2);
        s.rod({x,.133f,z},{x,.714f,z},.042f,wood,MATTE,8);
        for(int j=0;j<3;j++)s.ell({x,.696f+j*.272f,z},{.352f-.06f*j,.461f,.352f-.061f*j},mix(C(0x1e6152),C(0x70a862),j*.4f),LEAF,15);
        s.lathe({x,-.14f,z+.787f},{{.12,0},{.118,.166},{.072,.246},{.048,.763},{.041,1.822},{.124,1.885},{.124,1.934}},ink,METAL,16,2);
        lantern(s,{x,2.012f,z+.787f},1.214f,false);
    }
    for(int d:{-1,1}){
        s.box({d*5.4f,1.931f,-1.21f},{5.071f,4.512f,2.31f},C(0xb33d30),ARCH);
        for(int i=0;i<4;i++){
            float x=d*(3.45f+1.14f*i);
            for(float h:{1.03f,3.31f}){
               s.box({x,h,-.041f},{1.138f,1.816f,.178f},wood,MATTE);
               s.box({x,h,.056f},{.918f,1.601f,.097f},C(0xffc44b),LAMP);
               for(int j=-1;j<=1;j++){
                   s.box({x,h+j*.4f,.13f},{1.13f,.05f,.038f},panels,MATTE);
                   s.box({x+.263f*j,h,.13f},{.036f,1.72f,.04f},wood,MATTE);
               }
               s.box({x,h-.84f,.176f},{1.13f,.127f,.316f},butter,ARCH);
            }
        }
        for(int i=0;i<17;i++){
          float x=d*(3.06f+.286f*i);
          s.beam({x,2.59f,0},{x,1.941f,.723f},.076f,.287f,i%2?fire:ivory,CLOTH,X);
          s.ell({x,1.936f,.722f},{.143f,.154f,.053f},i%2?fire:ivory,CLOTH,12);
        }
        for(int i=0;i<4;i++)s.lathe({d*(3.222f+i*.713f),-.127f,1.132f},{{.115,0},{.118,.145},{.076,.243},{.068,.543},{.104,.596},{0,.684}},ink,METAL,16,2);
    }
    house(s,0);
    Run dray(0,t);Frame wheels=dray.location(dray.progress);
    s.expose([&](Surface a,Light l,float depth){
        if(a.mat==EDIT1){
           float x=(a.u+a.v)*1.872f,y=(a.u-a.v)*1.872f;
           int i=int(floorf(x)),j=int(floorf(y));
           float edge=min(triwave(x),triwave(y)), pixel=.263f/(s.w*pos(l.nv)+.01f)*depth*7.f;
           float grout=1-(.67f*S(.024f+pixel,.002f-pixel,edge))*(1-S(.016f,.192f,pixel));
           V q=mix(C(0xd7834d),C(0xffdd99),float((i+j)&1))*(.97f+.092f*randpm(i,j)+.028f*n2(x*4,y*11));
           if(a.p.y<.003f&&a.p.z>.144f)q=mix(C(0x7996ac),C(0xbfd2d4),float((i+j)&1))*(.935f+.069f*randpm(i,j));
           a.c=mix(wood,q,grout);
        }else if(a.mat==EDIT2){
           float x=a.u*4.4f,y=a.v*4.4f;
           a.c=mix(nook,panels*1.47f,.77f*P4(cs(tau*x+.342f*sn(tau*y)))+.186f);
        }else if(a.mat==EDIT3){
           a.c*=.81f+.27f*S(.0f,.456f,triwave(a.v+.322f*P4(cs(pi*(a.u+floorf(a.v)*.5f)))));
        }
        V c=s.shade(a,l);
        if(a.mat==ARCH||a.mat==EDIT3)c+=a.c*(V(.069,.109,.177)*(.53f+.41f*a.n.y+.29f*a.n.z));
        if(a.mat==EDIT1)c+=V(62,33,14)*(P8(pos(l.ref.z))*.994f+.227f);
        if(a.mat==CLOTH||a.mat==FACE)c+=a.c*V(.193,.147,.09);
        if(a.mat!=LAMP)c+=V(36,13,5)*(pos(-a.n.x*a.p.x)*.32f+S(.645,-1.18,a.p.z)*(.35f+.53f*l.rim));
        if(a.p.y<.011f){
            V h=wheels.inverse(a.p);
            float ax=abs(h.x);
            float touch=g(ax,1.437f,.182f)*(g(h.z,.414f,.167f)+g(h.z,-1.024f,.167f));
            c*=1-.441f*touch-.259f*S(1.665f,1.283f,ax)*window(-1.462f,-1.038f,.526f,.798f,h.z);
        }
        c=mix(c,C(0xf6d4b7),.526f*S(7.267f,12.601f,depth));
        return c;
    },[&](V ray){return mix(C(0xf8cd77),C(0x80bddd),S(-.15,.24,ray.y));});s.finish();
}
