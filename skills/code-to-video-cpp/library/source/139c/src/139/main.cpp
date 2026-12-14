#include "parts.hpp"
#include "lens.hpp"

inline V pos(float x,float z){return {x,0,z};}
constexpr float switchX=-9.24f,lightX=7.83f;

struct Route{
    vector<V> points;
    vector<float> distances;
    float length=0;
    Route(vector<V> controls,float step=.582f){
        auto add=[&](V p){
            if(points.empty()){points.push_back(p);distances.push_back(0);return;}
            V q=points.back();
            float d=len(p-q);if(d<.0001f)return;
            int count=1+int(d/step);
            for(int i=1;i<=count;i++){
                points.push_back(mix(q,p,i/float(count)));
                distances.push_back(length+d*i/count);
            }
            length+=d;
        };
        add(controls.front());
        for(int i=1;i+1<controls.size();i++){
            V p=controls[i],a=controls[i-1]-p,b=controls[i+1]-p;
            float trim=min({.076f,.42f*len(a),.42f*len(b)});
            a=p+norm(a)*trim;b=p+norm(b)*trim;
            for(int k=0;k<=6;k++){
                float t=k/6.f;add(mix(mix(a,p,t),mix(p,b,t),t));
            }
        }
        add(controls.back());
    }
    V sample(float u)const{
        float d=sat(u)*length;
        int i=std::lower_bound(distances.begin()+1,distances.end(),d)-distances.begin();
        return mix(points[i-1],points[i],(d-distances[i-1])/(distances[i]-distances[i-1]));
    }
};

struct Circuit : Parts{
    using Parts::Parts;
    vector<Route> signals;
    float progress[5]={0};
    float press=s(.28f,.638f,t)-s(.943f,1.362f,t);
    float active=s(.546f,.669f,t)-s(1.091f,1.346f,t);
    float indicator(float i)const{return s(4.273f+i*.386f,4.398f+i*.386f,t);}
    Axis diodePos(int i)const{return {pos(lightX,(i-1.5f)*1.852f)};}
    void lens(){
        float u=s(.51f,5.739f,t);
        float dolly=s(.757f,2.212f,t)-s(2.403f,3.074f,t);
        float turn=s(2.172f,4.718f,t);
        float x=-8.921f+.16f*t+15.48f*u+.873f*s(3.306f,4.323f,t)-.616f*s(4.504f,5.832f,t)+.699f*bell((t-4.292f)*2.061f);
        float z=-.242f-1.191f*(s(.682f,2.44f,t)-s(3.227f,4.97f,t))-.358f*s(3.497f,4.264f,t)-.975f*bell((t-4.284f)*2.191f);
        float h=1.047f-.721f*s(.562f,1.497f,t)+.281f*s(2.03f,2.618f,t)-.126f*s(3.632f,4.461f,t)-.229f*bell((t-4.273f)*2.908f);
        float az=.726f-.453f*s(0.f,1.75f,t)-.934f*s(1.714f,3.068f,t)+1.773f*turn;
        float rise=.727f-.166f*dolly+.137f*turn-.086f*s(4.788f,6.f,t);
        float roll=-.126f+.213f*s(1.135f,3.61f,t)-.206f*s(3.813f,6.32f,t);
        V target={x,h,z};
        focus=11.18f-1.421f*dolly+1.088f*bell((t-3.028f)*1.679f)+1.141f*turn;
        V offset={sinf(az)*cosf(rise),sinf(rise),-cosf(az)*cosf(rise)};
        f.aim(target+offset*focus,target,1.893f-.078f*turn,roll);
        aperture=.318f-.081f*turn;
    }
    void timings(){
        signals.emplace_back(vector<V>{pos(switchX+2.57f,-1.28f),pos(-6.033f,-1.28f),pos(-5.419f,-.666f),
                                pos(-5.049f,-.666f),pos(-4.465f,-1.25f),pos(-3.259f,-1.25f)},.041f);
        progress[0]=(t-.638f)/1.523f;
        for(int i=0;i<4;i++){
            float z=diodePos(i).p.z;
            float lead=i==0?-1.75f:i==1?-.75f:i==2?.75f:1.75f;
            float x=4.884f+.161f*abs(lead);
            signals.emplace_back(vector<V>{pos(3.297f,lead),pos(x,lead),pos(x+abs(z-lead),z),pos(lightX-.09f,z)},.04f);
            progress[1+i]=(t-3.357f-.386f*i)/.984f;
            float strength=indicator(i);
            if(strength>0)lamps.push_back({diodePos(i).point(0,.833f,0),ember*(1.109f*strength),.743f});
        }
        for(int i=0;i<5;i++)if(progress[i]>-.09f&&progress[i]<1.073f)
            lamps.push_back({signals[i].sample(progress[i])+Y*.151f,ember*(2.28f*s(-.09f,.02f,progress[i])*s(1.073f,.981f,progress[i])),.499f});
        if(active>.01f)lamps.push_back({pos(switchX+1.73f,-1.28f)+Y*.526f,ember*active,.826f});
        if(t>2.271f&&t<3.429f)lamps.push_back({V(-2.25f+5.952f*(t-2.442f),.35f,-3.22f),ember*1.67f,.482f});
    }
    void route(const Route& path,float half=.068f,float phase=-10,Finish metal=lacquer){
        int n=int(path.points.size());
        V d,center;float heat=0,power=0;
        f.mesh(n-1,6,[&](float u,float v){
            int i=int(u*(n-1)+.5f),j=int(v*6+.5f);
            if(j==0){
                center=path.points[i];
                d=norm(cross(Y,path.points[min(n-1,i+1)]-path.points[max(0,i-1)]));
                float dist=phase*path.length-path.distances[i];
                heat=bell(dist/.212f);
                power=dist<0?bell(dist/.206f):.837f*expf(-dist/1.141f)+.196f*expf(-dist/3.14f);
            }
            constexpr float across[]={-1.128f,-1,-.827f,0,.827f,1,1.128f};
            constexpr float height[]={.001f,.021f,.029f,.034f,.029f,.021f,.001f};
            constexpr float bevel[]={-.967f,-.716f,-.218f,0,.218f,.716f,.967f};
            float b=bevel[j];
            V p=center+d*(half*across[j])+Y*height[j];
            V N=Y*sqrtf(1.f-b*b)+d*b;
            V col=coat(p,N,metal)*ao(p);
            col+=(spark*(2.19f*heat)+ember*(1.72f*power))*(1.f-.42f*b*b);
            return RayVertex{p,col};
        });
    }
    void loom(){
        for(int sign:{-1,1}){
            for(int i=0;i<10;i++){
                float x=(i-4.5f)*.5f;
                float bend=.871f*x;
                float z=4.129f+.332f*abs(x);
                
                vector<V> path{pos(x,3.39f*sign),pos(x,z*sign),pos(x+bend,(z+abs(bend))*sign)};
                float end=6.125f+.838f*abs(x);
                if(i==0||i==9)end+=1.14f;
                path.push_back(pos(x+bend,end*sign));
                route(Route(path),i%3==0?.083f:.061f);
                via({path.back()},.19f);
            }
            for(int i=0;i<4;i++){
                float lead=sign*(.25f+i*.5f);
                if(i==0||i==2){
                    V q=pos(i==0?4.566f:4.193f,lead);
                    route(Route({pos(3.218f,lead),q}),.086f);via({q},.163f);
                }
            }
            V q=pos(4.677f,sign*2.751f);
            route(Route({pos(3.28f,sign*2.25f),pos(4.176f,sign*2.25f),q}),.083f);via({q});
            for(int i=0;i<6;i++){
                float dx=i*.451f;
                vector<V> lines{pos(-18.f,sign*(3.47f+dx)),pos(-7.2f+.27f*i,sign*(3.47f+dx)),
                    pos(-5.021f+.27f*i,sign*(5.649f+dx)),pos(-5.021f+.27f*i,sign*(8.77f+dx))};
                route(Route(lines),.079f);
                via({lines.back()},.182f);
            }
            for(int i=0;i<5;i++){
                float dx=.478f*i;
                V tip=pos(4.33f+dx,sign*(3.649f+.147f*i));
                route(Route({tip,pos(4.33f+dx,sign*(4.117f+.32f*i)),pos(6.55f+dx,sign*(6.337f+.32f*i)),pos(19.f,sign*(6.337f+.32f*i))}),.077f);
                via({tip},.18f);
            }
        }
        for(int i=0;i<10;i++){
            if(i==2)continue;
            float z=(i-4.5f)*.5f;
            if(i==7){
                route(Route({pos(-3.32f,z),pos(switchX+2.56f,z)}),.115f);
                continue;
            }
            V end=pos(-4.023f-.376f*(i%2),z);
            route(Route({pos(-3.319f,z),end}),.073f);via({end},.157f);
        }
        for(int i=0;i<4;i++){
            float z=diodePos(i).p.z;
            route(Route({pos(lightX+.74f,z),pos(9.52f,z),pos(10.07f,z+.55f),pos(11.83f,z+.55f)}),.108f);
            via({pos(11.86f,z+.55f)},.221f);
            for(int j=0;j<2;j++)via({pos(9.619f,z-.57f+.401f*j)},.134f);
        }
        for(int i=0;i<5;i++)route(signals[i],.103f,progress[i],gold);
    }
    void layout(){
        key({pos(switchX,0)},press,active);
        processor({pos(0,0)});
        for(int i=0;i<4;i++){
            Axis a=diodePos(i);
            diode(a,indicator(i));
            ink(a.move(-1.547f,.055f,.486f).twist(.5f*pi),i==0?"D1":i==1?"D2":i==2?"D3":"D4",.313f);
            passive(a.move(3.013f,0,.548f),1);
        }
        for(int j:{-1,1}){
            for(int i=0;i<6;i++){
                Axis a{pos(-11.919f+i*1.304f,4.667f*j)};
                passive(a.twist(pi*.5f),i+1);
            }
            for(int i=-1;i<=1;i++)passive({pos(i*2.019f,5.788f*j)},i+6);
            for(int i=0;i<3;i++)passive({pos(5.513f+i*2.14f,4.463f*j)},i+3);
            capacitor({pos(-10.667f,j*7.181f)});
            capacitor({pos(8.917f,j*7.16f)});
            capacitor({pos(-4.361f,j*8.176f)});
            for(int i=0;i<6;i++){
                via({pos(-11.559f+i*.835f,j*3.082f)},.215f);
                via({pos(12.282f+i*.657f,j*3.63f)},.215f);
            }
            for(int i=0;i<4;i++)passive({pos(-13.351f,j*(.56f+i*1.121f))},i+3);
        }
        passive({pos(-5.556f,2.558f)},2);
        passive({pos(-5.531f,-2.414f)},3);
        ink({V(-5.82f,.042f,3.177f)},"R1",.289f);
        ink({V(-5.916f,.042f,-3.117f)},"C7",.269f);
        loom();floor();lenses();
    }
    void draw(){
        lens();timings();layout();
        for(auto l:lamps)if(l.p.y>.75f)f.mote(l.p+Y*.138f,.794f,l.c,.416f);
        defocus(f,focus,aperture);
        f.glow(.841f,.312f,4);f.glow(.724f,.272f,13);
    }
};
int main(int argc,char** argv){
    if(argc!=6)return 2;
    int W=atoi(argv[2]),H=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
    for(int frame=first;frame<first+n;frame++){
        Film f(W,H,2);
        Circuit(f,frame/24.f).draw();
        f.print(frame,.006f,.457f);
    }
}
