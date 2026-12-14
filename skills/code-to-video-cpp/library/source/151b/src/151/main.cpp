#include "console.hpp"
struct Dock:Console{
    float pace=6.f*s(-.352f,2.181f,t);
    float x=-3.142f+.413f*pace;
    float crouch=s(1.726f,2.388f,t)-s(2.391f,2.738f,t);
    float toss=s(2.384f,2.777f,t)-s(3.157f,3.855f,t);
    float joy=s(4.372f,4.885f,t)-s(5.186f,5.849f,t);
    float spring=.404f*bell((t-4.975f)*6.597f);
    float activate=s(3.802f,3.934f,t);
    float gate=s(3.911f,5.507f,t)+.041f*bell((t-5.451f)*8.01f);
    float kneel=.227f*crouch+.198f*bell((t-4.636f)*8.497f)+.129f*bell((t-5.225f)*9.361f);
    float rise=1.339f+.063f*sq(sinf(pace*pi))-kneel+.101f*toss+spring;
    V torso=V(x,rise,.042f*sinf(pi*pace));
    V grip=torso+V(1.124f-.187f*crouch-.183f*toss,.018f-.183f*crouch+.682f*toss,0);
    float flight=sat((t-2.777f)/1.03f);
    V pad={3.333f,0,0};
    float compress=.116f*activate+.047f*bell((t-3.837f)*17.76f);
    V land=pad+Y*(.801f-compress+.143f*bell((t-3.971f)*21.41f));
    V parcel=t<2.777f?grip:mix(V(-.664f+.941f,2.14f,0),land,flight)+Y*(5.923f*flight*(1.f-flight));

    void leg(int side){
        float stride=0,lift=0;
        for(int i=side<0?0:1;i<6;i+=2){
            float k=sat(pace-i);
            stride+=s(0,1,k);
            lift+=.304f*sinf(k*pi);
        }
        V foot={-3.142f+.826f*stride+side*(.183f+.109f*s(2.9f,4.6f,t)),.131f+lift+spring,side*.319f};
        V hip=torso+V(0,-.447f,side*.264f);
        V knee=mix(hip,foot,.46f)+V(.169f+.48f*(lift+kneel),.082f,side*.089f);
        Matrix boot=Matrix{foot}.turn(Z,-lift*.798f);
        cube(boot.move(.096f,-.041f,0),{.339f,.076f,.208f},black,rubber);
        cube(boot.move(.069f,.077f,0),{.326f,.083f,.196f},orange,steel);
        cube(boot.move(.316f,.047f,0),{.097f,.097f,.201f},yellow);
        beam(hip,knee,{.104f,0,.101f},iron,rubber);
        beam(knee,foot+Y*.167f,{.131f,0,.124f},orange,steel);
        joint(knee,.152f,side);
    }
    void joint(V p,float size,int side){
        Matrix m=Matrix{p}.turn(X,pi*.5f*side);
        tube(m,size,size,size*.86f,iron,bare,8);
        tube(m.move(0,size*.913f,0),size*.716f,size*.563f,size*.154f,ivory,bare,8);
        tube(m.move(0,size*1.116f,0),size*.284f,size*.284f,size*.11f,black,bare,6);
    }
    void arm(int side){
        float release=s(2.773f,3.376f,t),wave=joy*(.874f+.137f*sin(t*14.733f));
        V shoulder=torso+V(.016f,.165f,side*.478f);
        V target=torso+V(.312f+.314f*side+.213f*wave*side,-.396f+1.28f*toss+1.536f*wave,side*(.651f+.312f*wave));
        V palm=mix(grip+V(-.076f,.016f,side*.583f),target,release);
        V elbow=mix(shoulder,palm,.493f)+V(-.137f+.274f*(wave+toss)+.119f*side*release,-.269f+.053f*wave,side*.183f);
        joint(shoulder,.208f,side);
        beam(shoulder,elbow,{.118f,0,.139f},orange,panels);
        joint(elbow,.151f,side);
        beam(elbow,palm,{.123f,0,.119f},iron,grooves);
        beam(mix(elbow,palm,.431f),mix(elbow,palm,.884f),{.158f,0,.156f},yellow,steel);
        Matrix hand=Matrix{palm}.turn(Z,.131f*crouch+.777f*release+.83f*wave);
        cube(hand,{.127f,.149f,.092f},black,steel);
        for(int j:{-1,1}){
            Matrix finger=hand.move(.042f,j*.126f,0).turn(hand.z,j*(.093f+.624f*release));
            cube(finger.move(.131f,0,0),{.151f,.051f,.072f},tin);
            cube(finger.move(.271f,-.038f*j,0),{.046f,.078f,.069f},iron);
        }
    }
    void robot(){
        for(int j:{-1,1})leg(j);
        Matrix m=Matrix{torso}.turn(Z,-.199f*crouch+.119f*toss).turn(Y,.273f+.273f*joy);
        cube(m.move(0,-.348f,0),{.294f,.105f,.347f},black,rubber);
        tube(m.move(0,-.1f,0),.366f,.476f,.234f,orange,steel,8);
        tube(m.move(0,.142f,0),.483f,.472f,.077f,yellow,bare,8);
        cube(m.move(.412f,-.053f,0),{.059f,.133f,.193f},iron,panels);
        cube(m.move(.472f,-.039f,0),{.012f,.053f,.104f},teal,strobe);
        for(int j:{-1,1}){
            cube(m.move(-.321f,-.039f,j*.258f),{.171f,.216f,.164f},orange,panels);
            tube(m.move(-.398f,.192f,j*.247f),.084f,.084f,.112f,iron,bare,7);
        }
        tube(m.move(0,.282f,0),.193f,.192f,.099f,iron,grooves,8);
        float angle=.618f-.249f*s(1.36f,2.786f,t)+.955f*s(3.967f,5.709f,t);
        Matrix head=Matrix{torso+V(-.016f,.611f,0)}.turn(Y,angle).turn(Z,-.138f*crouch+.179f*toss+.263f*wave(9.73f*t)*joy);
        cube(head,{.34f,.267f,.426f},orange,steel);
        cube(head.move(0,.281f,0),{.311f,.044f,.391f},yellow);
        cube(head.move(.331f,.014f,0),{.052f,.213f,.384f},black);
        cube(head.move(.392f,.014f,0),{.014f,.154f,.324f},rgb(0x1a4764));
        for(int j:{-1,1}){
            cube(head.move(.412f,.036f,j*.133f),{.012f,.089f-.073f*bell((t-3.86f)*21),.056f},V(.443f,1.117f,1.14f),strobe);
            tube(head.move(-.023f,.016f,j*.44f).turn(head.x,j*pi*.5f),.168f,.16f,.079f,iron,steel,8);
            cube(head.move(-.032f,.02f,j*.516f),{.071f,.072f,.019f},yellow);
        }
        V antenna=head.point(-.253f,.576f,.196f);
        beam(head.point(-.133f,.238f,.196f),antenna,{.031f,0,.032f},tin);
        cube({antenna},{.058f,.066f,.061f},mix(yellow,green,activate),strobe);
        for(int j:{-1,1})arm(j);
    }
    void crate(){
        Matrix m=Matrix{parcel}.turn(Z,-tau*flight).turn(Y,.591f*sinf(flight*pi));
        cube(m,{.529f,.529f,.529f},V(1.132f,.889f,.636f),planks);
        for(int i:{-1,1})for(int j:{-1,1})for(int k:{-1,1}){
            cube(m.move(i*.483f,j*.483f,k*.483f),{.066f,.066f,.066f},iron,steel);
        }
        for(int i:{-1,1}){
            cube(m.move(0,0,.533f*i),{.138f,.138f,.023f},black);
            cube(m.move(0,0,.557f*i),{.089f,.089f,.011f},mix(yellow,green,activate),strobe);
        }
    }
    void horizon(){
        f.sky([](V d,int,int){
            return mix(V(.462f,.844f,1.094f),V(.066f,.364f,.861f),s(-.061f,.479f,d.y));
        });
        for(int i=0;i<17;i++){
            float x=(i-8)*2.323f;
            float y=4.894f+2.229f*rnd(931*i);
            for(int m=0;m<3;m++){
                Matrix cloud={{x+.687f*m,y+.4f*rnd(773*i+m),16.729f+.216f*m}};
                cube(cloud,{.913f,.298f+.407f*rnd(318*i+m),.616f},white*1.241f);
            }
        }
        for(int i=0;i<42;i++){
            int k=i-21;
            float height=.97f+2.818f*rnd(i*7731);
            cube({{k*1.6f,-.613f,20.234f+rnd(i+13)*.41f}},{1.063f,height,.907f},V(.524f,.919f,.977f),panels);
        }
        for(int i=-7;i<=7;i++){
            auto a=Matrix{{i*3.851f,-.318f,12.141f}};
            cube(a,{1.926f,.21f,7.336f},V(.069f,.774f,1.119f));
            for(int n=0;n<5;n++)cube(a.move(.831f*sinf(n*2.497f),.218f,.861f*(n-2)),{.683f+.144f*wave(n*3.f),.014f,.031f},V(.386f,.936f,1.196f));
        }
        for(int i:{-1,1}){
            Matrix tree={{2.891f+i*3.17f,0,8.613f}};
            for(int j=0;j<6;j++){
                tube(tree.move(.096f*j*i,.284f+j*.531f,0).turn(Z,-.192f*i),.144f,.124f,.282f,rgb(0xa85632),grooves,7);
            }
            V tip=tree.point(.523f*i,3.204f,0);
            for(int j=0;j<11;j++){
                float a=tau*j/11;
                V dir=X*cosf(a)+Z*sinf(a),side=cross(dir,Y);
                V p=tip+dir*.961f+Y*(.216f+.376f*sinf(a*3.f));
                V q=tip+dir*(1.49f+.18f*cosf(a*5))-Y*.793f;
                face(tip,p-side*.288f,q,p+side*.288f,j%2?rgb(0x3abb58):rgb(0x88d73c));
            }
        }
        for(int i=-3;i<=3;i++){
            cube({{i*2.231f,.207f,6.381f}},{.076f,.621f,.086f},tin);
            cube({{i*2.231f,.752f,6.383f}},{1.123f,.053f,.071f},ivory);
        }
    }
    void yard(){
        for(int i=-5;i<=5;i++)for(int j=-4;j<4;j++){
            float x=3.43f*i,z=2.286f*j;
            face({x,0,z},{x+3.43f,0,z},{x+3.43f,0,z+2.286f},{x,0,z+2.286f},
                j<2?V(.462f,.471f,.562f):V(.696f,.715f,.766f),deck,3,2,.946f);
        }
        for(int k=0;k<2;k++)for(int i=-4;i<=4;i++){
            float z=k?-2.378f:1.573f,x=i*3.426f;
            face({x,.008f,z},{x+3.426f,.008f,z},{x+3.426f,.008f,z+.279f},{x,.008f,z+.279f},yellow,hazard,3,1);
            face({x,.007f,z-.181f},{x+3.426f,.007f,z-.181f},{x+3.426f,.007f,z-.123f},{x,.007f,z-.123f},ivory);
        }
        for(int i=-5;i<=5;i++){
            float x=1.429f+i*3.293f;
            if(abs(i)<=1)continue;
            for(int j=0;j<3;j++){
                Matrix bin={{x,j*1.863f+.944f,3.161f}};
                cube(bin,{1.606f,.909f,.921f},j&1?V(.621f,.235f,.167f):V(.194f,.376f,.602f),grooves);
                for(int k:{-1,1}){
                    cube(bin.move(1.48f*k,0,-.952f),{.084f,.902f,.093f},tin,steel);
                    cube(bin.move(k*.184f,0,-.957f),{.034f,.918f,.053f},iron,steel);
                }
            }
        }
        for(int i:{-1,1}){
            Matrix p={{1.434f+i*3.973f,2.173f,3.213f}};
            cube(p,{.858f,2.166f,.956f},V(.221f,.306f,.465f),panels);
            cube(p.move(-i*.713f,.062f,-.911f),{.154f,2.227f,.103f},tin,steel);
            cube(p.move(0,-.592f,-.913f),{.381f,.174f,.109f},yellow,hazard);
            cube(p.move(0,.447f,-.963f),{.24f,.499f,.143f},black);
            for(int k=0;k<3;k++){
                V color=activate>.4f?green:V(1.03f,.111f,.043f);
                if(activate<.3f)color*=.784f+.164f*wave(5.6f*t);
                cube(p.move(0,.186f+.263f*k,-1.104f),{.167f,.081f,.039f},color,strobe);
            }
            cube(p.move(-i*.53f,-1.994f,-.858f),{.323f,.176f,.384f},yellow,panels);
        }
        Matrix header={{1.428f,4.627f,3.295f}};
        cube(header,{4.892f,.544f,.923f},iron,steel);
        for(int i=-2;i<=2;i++)cube(header.move(i*1.713f,-.544f,0),{.623f,.076f,.177f},ivory,strobe);
        Matrix shutter={{1.426f,2.039f+4.124f*gate,3.497f}};
        for(int i=0;i<5;i++){
            Matrix slat=shutter.move(0,(i-2)*.821f,0);
            cube(slat,{3.237f,.408f,.143f},V(.301f,.401f,.521f),grooves);
            for(int k:{-1,1})cube(slat.move(k*2.869f,0,-.156f),{.143f,.207f,.027f},iron,panels);
        }
        for(int i:{-1,1}){
            V a=shutter.point(-3.224f,i*1.684f,-.161f);
            face(a,a+X*6.448f,a+X*6.448f+Y*.326f,a+Y*.326f,yellow,hazard,4,1);
        }
        cube(shutter.move(0,.036f,-.163f),{.716f,.616f,.081f},iron,panels);
        cube(shutter.move(0,.063f,-.257f).turn(Z,pi*.25f),{.343f,.343f,.041f},black);
        cube(shutter.move(0,.063f,-.302f).turn(Z,pi*.25f),{.236f,.236f,.021f},mix(V(.968f,.161f,.049f),green,activate),strobe);
        tube({pad+Y*.063f},1.115f,1.039f,.059f,iron,steel,8);
        tube({pad+Y*.119f},1.047f,.983f,.046f,mix(yellow,green,activate),strobe,8);
        tube({pad+Y*(.191f-compress*.5f)},.894f,.883f,.073f-compress*.5f,mix(rgb(0xe04227),green,activate),bare,8);
        for(int i=0;i<8;i++){
            float a=i*tau/8+pi/8;
            cube(Matrix{pad+V(.927f*cosf(a),.163f,.927f*sinf(a))}.turn(Y,-a),{.058f,.032f,.248f},mix(yellow,green,activate),strobe);
        }
        shadow({x,.012f,0},.902f,.663f,.584f);
        shadow({parcel.x,.012f,0},.751f,.661f,.472f*s(3.831f,.5f,parcel.y));
    }
    void sparks(){
        float time=t-3.806f;
        if(time<0||time>.693f)return;
        for(int j=0;j<23;j++){
            unsigned seed=407771u*j+1547u;
            float a=tau*rnd(seed),speed=1.027f+.283f*rnd(seed+14);
            float r=.753f+speed*time;
            float h=.218f+time*(3.5f+2.115f*rnd(seed+42)-8.86f*time);
            if(h<.11f)continue;
            V p=pad+V(cosf(a)*r,h,sinf(a)*r);
            float size=.017f+.024f*rnd(seed+34);
            cube(Matrix{p}.turn(Z,time*11.83f),{size,size*1.74f,size},j%2?yellow:green,strobe);
        }
    }
    void draw(){
        float wide=s(1.842f,3.67f,t);
        float angle=.682f-.519f*s(-.462f,2.633f,t)-.454f*s(2.229f,4.726f,t);
        V target={mix(x+.581f,1.289f,wide),1.193f+.468f*bell((t-3.238f)*2.36f)+.173f*joy,0};
        float radius=5.537f+1.387f*wide;
        V eye=target+V(radius*sinf(angle),1.436f+.426f*wave(t*1.334f),-radius*cosf(angle));
        f.aim(eye,target,1.334f-.042f*wide);
        horizon();yard();robot();crate();sparks();
    }
};
int main(int argc,char** argv){
    if(argc!=6)return 2;
    int W=atoi(argv[2]),H=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
    for(int frame=first;frame<first+n;frame++){
        Film f(512,288,1);
        Dock stage{{f,frame/24.f}};
        stage.draw();stage.output(W,H);
    }
}
