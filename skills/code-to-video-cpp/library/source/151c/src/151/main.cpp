#include "carve.hpp"
#include "studio.hpp"
struct Lizard:Carve{
    float t;
    float intent=s(.484f,1.921f,t)-s(2.646f,3.358f,t);
    float spring=s(2.02f,2.304f,t)-s(2.412f,2.979f,t);
    float gape=s(1.86f,2.176f,t)-s(2.846f,3.091f,t)+.518f*bell((t-3.442f)*8.2f);
    float swallow=bell((t-3.537f)*4.872f)+.517f*bell((t-3.96f)*6.101f);
    float lean=.097f*intent+.187f*bell((t-2.357f)*3.315f)-.072f*bell((t-3.026f)*5.371f);
    float angle=.102f+.053f*sinf(t*1.86f)-.116f*intent+.169f*swallow+.118f*s(4.1f,5.923f,t);
    float swing=-.316f*wave(t*1.33f+.766f)*(1-intent)+.161f*intent;
    float breath=.023f*sinf(t*3.412f);
    V body(V p)const{
        float k=s(-1.6f,.43f,p.x);
        return p+V(lean*k,breath*k-.03f*intent*k+.031f*swallow*k,.022f*k*cosf(t*1.83f));
    }
    V pivot=V(.484f,.992f,0);
    V head(V p)const{return body(pivot)+rot(rot(p-pivot,Z,angle),Y,-swing);}
    V jaw(V p)const{
        V hinge={.773f,.967f,0};
        return head(hinge+rot(p-hinge,Z,-.286f*gape));
    }
    V insect()const{
        float u=s(.861f,1.91f,t);
        return mix(V(2.859f+.247f*cosf(5.49f*t),1.856f+.325f*sinf(6.84f*t),-.382f+.361f*cosf(5.83f*t)),
                   V(3.257f,1.069f,.097f),u);
    }
    V tip()const{return mix(head({1.417f,.726f,0}),insect(),spring);}
    void torso(){
        hide({{-1.974f,.954f,1.145f,.058f},{-1.871f,.819f,1.226f,.154f},{-1.649f,.631f,1.306f,.214f},
              {-1.409f,.468f,1.438f,.289f},{-1.177f,.347f,1.529f,.361f},
              {-.911f,.217f,1.654f,.402f},{-.578f,.177f,1.767f,.462f},
              {-.242f,.161f,1.884f,.493f},{.062f,.244f,1.935f,.461f},
              {.334f,.293f,1.91f,.433f},{.595f,.399f,1.734f,.39f},
              {.861f,.563f,1.429f,.32f},{.923f,.716f,1.276f,.248f}},
              58,76,.00956f,[&](V p){
                  float ribs=1+.023f*sinf(p.x*27.f-p.y*2.917f)*bell((p.y-.87f)*1.6f);
                  p.z+=.173f*s(-1.397f,-1.945f,p.x);
                  p.z*=ribs+.023f*sinf(t*3.93f+p.x*1.24f);
                  return body(p);
              });
        for(int i=0;i<32;i++){
            float u=i/31.f,x=mix(-1.776f,.253f,u);
            float y=1.231f+.835f*u-.118f*u*u;
            float h=.087f+.047f*rnd(i*91341+741);
            V p=body({x,y,0});
            tendon({{p-Y*.073f,.049f},{p+Y*(h*.47f)-X*.024f,.035f},{p+Y*h-X*.049f,.002f}},9,3);
        }
    }
    void coil(){
        float loose=.229f*intent+.279f*bell((t-3.15f)*2.331f)+.049f*sinf(2.43f*t);
        V centre={-2.414f,.051f,.243f};
        auto point=[&](float v){
            float a=pi*.5f+v*pi*(3.658f-loose);
            float radius=1.029f-.861f*v+loose*.244f*v;
            return centre+V(cosf(a)*radius,sinf(a)*radius,-.164f*v+.024f*sinf(8*v+2*t));
        };
        tendon({{body({-1.326f,.942f,0}),.301f},{body({-1.637f,.952f,.078f}),.249f},
                {mix(body({-1.637f,.952f,.078f}),point(0),.5f)+Y*.045f,.222f},{point(0),.197f}},33,12);
        scales(485,95,[&](float v){
            float radius=(.199f-.115f*v-.068f*v*v)*(.984f+.016f*wave(v*537));
            return std::pair{point(v),radius};
        },Z,.00483f);
        pearl(point(1),.0142f);
    }
    void crest(){
        hide({{.341f,.966f,1.847f,.178f},{.499f,.927f,2.179f,.283f},{.565f,.884f,2.325f,.356f},
              {.761f,.882f,2.242f,.419f},{.995f,.875f,2.019f,.461f},{1.19f,.883f,1.778f,.442f},
              {1.401f,.889f,1.551f,.377f},{1.612f,.898f,1.281f,.289f},{1.806f,.918f,1.157f,.207f},
              {1.913f,.93f,1.06f,.03f}},
             41,62,.0121f,[&](V p){
                 float y=s(1.364f,2.264f,p.y);
                 p.z*=1-.65f*y;
                 return head(p);
             });
        hide({{.394f,.616f,.918f,.28f},{.723f,.529f,.921f,.351f},{1.013f,.509f,.865f,.402f},
              {1.333f,.641f,.856f,.352f},{1.602f,.741f,.872f,.284f},{1.834f,.846f,.895f,.17f},{1.887f,.888f,.926f,.03f}},
             28,30,.0113f,[&](V p){p.y-=.162f*swallow*bell((p.x-.907f)*3.34f);return jaw(p);});
        V throat=head({.842f,.783f,0});
        bead(throat,X*.244f,Y*.193f,Z*.332f,22);
        for(int side:{-1,1}){
            auto h=[&](float x,float y,float z){return head({x,y,z*side});};
            tendon({{h(.39f,1.684f,.081f),.047f},{h(.513f,2.144f,.081f),.041f},{h(.572f,2.325f,.019f),.039f},
                    {h(.749f,2.202f,.083f),.043f},{h(.99f,1.94f,.204f),.048f},
                    {h(1.287f,1.72f,.218f),.058f},{h(1.553f,1.334f,.209f),.042f},{h(1.805f,1.041f,.062f),.024f}},16,11);
            tendon({{h(.481f,1.863f,.096f),.013f},{h(.678f,1.281f,.406f),.059f},
                    {h(.889f,1.093f,.493f),.043f},{h(1.197f,1.036f,.48f),.044f},
                    {h(1.511f,1.042f,.364f),.031f},{h(1.849f,.981f,.104f),.033f}},13,9);
            for(int k=0;k<3;k++){
                float u=k*.055f;
                tendon({{h(.39f-u,.663f,.366f),.027f},{h(.599f-u,.81f,.425f),.036f},
                        {h(.681f-u,.981f,.432f),.019f}},9,5);
            }
            V N=norm(h(1.74f,1.223f,.234f)-h(1.63f,1.091f,0));
            V U=norm(cross(N,Y)),B=cross(N,U);
            V nose=h(1.678f,1.113f,.22f);
            hose(38,9,[&](float v){return std::pair{nose+U*(.058f*cosf(tau*v))+B*(.034f*sinf(tau*v)),.014f};},N);
            for(int i=0;i<10;i++){
                float u=i/9.f;
                float z=.444f-.211f*u*u;
                V p=h(.934f+u*.756f,.991f-.041f*u,z);
                bead(p,X*.043f,Y*.039f,Z*.028f,8);
            }
            eye(side);
        }
        for(int i=0;i<19;i++){
            float x=.614f+i*.048f,y=.512f+.412f*sq(x-.8f)-.137f*swallow*bell((x-.907f)*3.34f);
            V p=jaw({x,y,0});
            tendon({{p+Y*.042f,.036f},{p-Y*.038f,.023f},{p-Y*(.072f+.036f*rnd(i))-X*.018f,.003f}},8,3);
        }
    }
    void eye(int side){
        V p=head({1.175f,1.391f,side*.406f});
        V watch=norm(insect()-p);
        float target=s(.826f+side*.117f,1.133f+side*.112f,t)-s(2.956f,3.813f,t);
        float blink=1.f-.878f*(bell((t-3.08f)*12.47f)+bell((t-5.163f)*15.03f));
        V aim=norm(mix(norm(V(.203f+.323f*sinf(3.306f*t+side),.189f*cosf(3.1f*t),float(side))),watch,target*.469f));
        V U=norm(cross(aim,Y)),B=cross(U,aim);
        const float r=.319f;
        f.mesh(118,78,[&](float u,float v){
            float theta=u*tau;
            V D=U*cosf(theta)+B*sinf(theta);
            float phi=mix(.311f*blink,2.645f,v);
            float ripple=.0048f*sinf(phi*38.f+.517f*sinf(theta*13.f))+.0027f*sinf(37*theta)+.005f*emboss(v*18,u*32,32);
            V n=aim*cosf(phi)+D*sinf(phi);
            V q=p+n*(r+ripple*bell((phi-.98f)*1.29f));
            float ridge=.159f*cosf(38.f*phi+.516f*sinf(theta*13.f));
            V normal=norm(n-(D*cosf(phi)-aim*sinf(phi))*ridge+U*(.063f*sinf(37.f*theta+phi*13.f)));
            return RayVertex{q,normal};
        });
        hose(62,12,[&](float v){
            V d=U*cosf(tau*v)+B*sinf(tau*v);
            return std::pair{p+aim*(r*cosf(.311f*blink))+d*(r*sinf(.311f*blink)),.018f};
        },aim);
        bead(p+aim*.191f,U*.104f,B*.101f,aim*.072f,18);
    }
    V perch(float x)const{return {x,-.123f+.072f*sinf(2.117f*x+.31f),.057f*sinf(2*x)};}
    float wood(float x)const{return .163f-.022f*x;}
    void grip(bool fore,int side){
        float sign=float(side),fwd=fore?1.f:-1.f;
        float stride=fore?.986f:-1.037f;
        float release=fore&&side<0?s(4.203f,5.031f,t):0;
        float lift=.21f*bell((t-4.607f)*5.731f)*(fore&&side<0);
        float x=stride+side*(fore?-.244f:.17f)+.347f*release;
        V root=perch(x),palm=root+V(.015f,wood(x)+.067f+lift,.121f*sign);
        V hip=body(fore?V(.553f,.946f,.312f*sign):V(-1.151f,.85f,.255f*sign));
        V knee=body(fore?V(.307f,.519f,.571f*sign):V(-.53f,.467f,.587f*sign));
        knee+=V(.283f*release,lift*.486f,0);
        V d=knee-hip;
        tendon({{hip-d*.08f,.128f},{hip+d*.26f,.188f},{hip+d*.642f,.145f},{knee,.114f}},29,12,X);
        pearl(knee,.118f);
        V e=palm-knee;
        tendon({{knee,.111f},{knee+e*.237f,.143f},{knee+e*.561f,.119f},{knee+e*.883f,.075f},{palm,.079f}},31,12,X);
        bead(palm,X*.136f,Y*.066f,Z*.114f,13);
        for(int group:{-1,1}){
            int count=(group==1)==fore?3:2;
            for(int j=0;j<count;j++){
                float dx=(j-.5f*(count-1))*.073f;
                float start=.26f*group;
                float angle=1.796f+.283f*cosf(j*1.739f)-lift*4.19f;
                auto toe=[&](float k,float r){
                    float theta=mix(start,angle,k);
                    float y=(wood(x)+r)*cosf(theta);
                    float z=(wood(x)+r)*sinf(theta);
                    V q=root+V(dx*(.81f+.782f*k)+.093f*group*fwd*k*k,y+lift,z*sign*group);
                    return mix(palm+X*dx,q,s(.02f,.247f,k));
                };
                tendon({{toe(0,.039f),.041f},{toe(.279f,.053f),.044f},{toe(.552f,.035f),.038f},
                        {toe(.793f,.032f),.035f},{toe(.953f,.046f),.025f},{toe(1.116f,.002f),.002f}},11,5,X);
            }
        }
    }
    void branch(){
        hose(171,29,[&](float u){
            float x=mix(-1.559f,2.142f,u);
            V q=perch(x);
            if(x<-1.372f)q.y-=sq(x+1.372f)*2.624f;
            return std::pair{q,wood(x)*(.962f+.049f*wave(61*x))*s(1.006f,.933f,u)*s(-.002f,.036f,u)};
        },Y);
        for(int j=0;j<9;j++){
            float a=tau*j/9;
            float start=-1.368f+.731f*rnd(6781*j),span=1.711f+1.014f*rnd(49914*j);
            hose(38,6,[&](float u){
                float x=start+span*u,theta=a+.127f*sinf(u*14.93f+j);
                V p=perch(x)+(Z*sinf(theta)+Y*cosf(theta))*(wood(x)-.007f);
                return std::pair{p,.013f*sinf(u*pi)};
            });
        }
        V bud=perch(1.454f);
        tendon({{bud,.113f},{bud+V(.223f,-.14f,.038f),.079f},{bud+V(.429f,-.291f,.21f),.059f},
                {bud+V(.692f,-.238f,.242f),.007f}},17,9);
    }
    void prey(){
        V mouth=head({.783f,.79f,0});
        if(spring>.013f){
            V p=tip();
            float k=spring;
            V half=mix(p,mouth,.462f)-Y*(.14f*k);
            tendon({{mouth,.147f},{mix(mouth,half,.37f),.096f},{mix(mouth,half,.716f),.052f},{half,.037f},
                    {mix(half,p,.722f),.043f},{p-X*.127f,.103f},{p,.041f}},16,8);
            bead(p-X*.096f,X*.131f,Y*.082f,Z*.089f,17);
        }
        V p=t<2.304f?insect():tip();
        float q=s(2.956f,2.792f,t);
        if(q<.001f)return;
        float yaw=2.738f+.244f*sinf(5*t)+(1-spring)*s(2.32f,2.97f,t)*2.f;
        V U=rot(X,Y,yaw)*q,W=rot(Z,Y,yaw)*q,R=Y*q;
        bead(p,U*.126f,R*.081f,W*.076f,19);
        bead(p-U*.124f,U*.082f,R*.063f,W*.051f,16);
        pearl(p+U*.088f,.073f*q);
        for(int side:{-1,1}){
            float angle=1.389f+.481f*sinf(16.66f*t+side*.21f);
            V wing=-U*.127f+W*(side*.131f*cosf(angle))+R*(.167f*sinf(angle));
            V M=norm(cross(wing,W));
            bead(p+wing+R*.041f,wing,M*(.048f*q),norm(cross(wing,M))*(.012f*q),17);
            pearl(p+U*.136f+W*(side*.039f)+R*.014f,.035f*q);
            for(int i=-1;i<=1;i++){
                V c=p+U*(i*.067f)-R*.032f;
                tendon({{c,.011f*q},{c+W*(side*.119f)+U*(i*.054f),.009f*q},
                        {c+W*(side*.085f)+U*(i*.119f)-R*.114f,.004f*q}},7,4);
            }
        }
    }
    void model(){
        torso();coil();crest();branch();prey();
        for(int i:{-1,1}){grip(false,i);grip(true,i);}
    }
};
int main(int argc,char** argv){
    if(argc!=6)return 2;
    int W=atoi(argv[2]),H=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
    for(int frame=first;frame<first+n;frame++){
        float t=frame/24.f;
        Film f(W,H,2),map(max(820,W*3/2),max(540,H*3/2),1);
        Studio studio(f,map);
        float turn=s(2.533f,5.888f,t);
        V focus={-.124f-.336f*turn,.644f+.059f*turn,0};
        float azimuth=.284f-.291f*s(0,2.145f,t)+.506f*turn;
        f.aim(focus+V(12*sinf(azimuth),1.411f+.906f*turn,-12*cosf(azimuth)),focus,2.771f+.019f*turn);
        Lizard{{map},t}.model();Lizard{{f},t}.model();
        studio.develop();f.print(frame,.0027f,.321f);
    }
}
