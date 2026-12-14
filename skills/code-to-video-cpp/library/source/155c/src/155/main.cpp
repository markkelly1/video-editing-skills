#include "stage.hpp"
// A small enamel route map. The datum is the face of the board, Z is height.
// The distance table drives the enamel tracks and the passenger's position.
using namespace art;
enum M {Track=2,Post,Ball,Gate,Signal,Glass,Halo,Light};
const V coral=rgb(0xec352b),sea=rgb(0x1275ce),black=rgb(0x142234),ivory=rgb(0xfffef3),gold=rgb(0xffbc05);
const V transfer(-.24f,0);
struct Route{
    vector<V> p;
    vector<float> lenAt;
    float total=0;
    bool coast;
    Route(bool coast,vector<V> path):coast(coast){
        auto add=[&](V q){
            if(p.size())total+=len(p.back()-q);
            p.push_back(q);lenAt.push_back(total);
        };
        add(path.front());
        for(int i=1;i+1<path.size();i++){
            V b=path[i],a=b+.195f*unit(path[i-1]-b),c=b+.195f*unit(path[i+1]-b);
            for(int j=0;j<=20;j++){
                float t=j/20.f;
                add(mix(mix(a,b,t),mix(b,c,t),t));
            }
        }
        add(path.back());
    }
    V at(float t)const{
        t=clamp(t,0.f,total-.000001f);
        int i=max(1,int(upper_bound(lenAt.begin(),lenAt.end(),t)-lenAt.begin()));
        V q=mix(p[i-1],p[i],(t-lenAt[i-1])/(lenAt[i]-lenAt[i-1]));
        q.z=.072f;
        if(coast&&q.x>2.14f)q.z+=.255f*S(.88f,.13f,abs(q.y));
        return q;
    }
    float station(V q)const{
        float best=100,t=0;
        for(int i=1;i<p.size();i++){
            V e=p[i]-p[i-1];
            float u=sat(dot(q-p[i-1],e)/dot(e,e)),d=len(mix(p[i-1],p[i],u)-q);
            if(d<best){best=d;t=mix(lenAt[i-1],lenAt[i],u);}
        }
        return t;
    }
    void rail(Stage&s){
        // Rounded rectangle swept along the chamfered plan, rising for a flyover.
        if(coast){
            float t0=station({2.42f,-.55f}),t1=station({2.42f,.55f});
            s.grid(72,26,Post,[&](float u,float v){
                V p=at(mix(t0,t1,u));float a=tau*v;
                V off=X*((.089f+.086f*S(.0f,.16f,min(1-u,u)))*copysignf(powf(abs(cs(a)),.46f),cs(a)))+Z*(.054f*sn(a)-.055f);
                return Point(p+off,mix(black,ivory,S(-.011f,.004f,off.z+.066f)),u,v);
            },false,true);
            for(int i:{-1,1})box(s,{2.42f,i*.42f,.077f},{.113f,.052f,.078f},black,Post);
        }
        s.grid(540,28,Track,[&](float u,float v){
            float a=tau*v,d=u*total;
            V p=at(d),e=unit(at(d+.012f)-at(d-.012f));
            V side=unit(cross(Z,e)),normal=cross(e,side);
            auto round=[](float t){return copysignf(powf(abs(t),.42f),t);};
            V off=side*(.098f*round(cs(a)))+normal*(.059f*round(sn(a)));
            return Point(p+off,coast?sea:coral,d,v);
        },false,true);
    }
};
struct Trip{
    Stage&s;float f,along,redStop,blueStart,arrival,turn;
    Route red={false,{{-3.24f,-1.12f},{-2.47f,-1.12f},{-1.35f,0},{3.24f,0}}};
    Route blue={true,{{-3.24f,1.21f},{-1.45f,1.21f},{.98f,-1.22f},{2.015f,-1.22f},{2.42f,-.815f},{2.42f,.82f},{2.92f,1.32f},{3.125f,1.32f}}};
    V rider,look;
    Trip(Stage&s,float f):s(s),f(f){
        redStop=red.station(transfer);blueStart=blue.station(transfer);
        float a=S(-1,51,f),b=S(69,130,f);
        turn=S(51,69,f);
        arrival=S(128,138,f);
        along=f<68?a*redStop:mix(blueStart,blue.total,b);
        rider=(f<68?red:blue).at(along);
        float track=S(15,51,f)-S(79,114,f);
        float tilt=1-S(1,64,f)+S(76,130,f);
        float yaw=-2.2f+4.1f*S(-16,164,f);
        look=V(.185f+.094f*(2*b-1)-.023f*track,.01f+.18f*(b-1+a),.03f);
        V eye=look+V(yaw,-5.66f*tilt-1.4f,14.8f);
        s.cam=View(s.W,s.H,eye,look,len(eye-look)/(8.92f-.55f*track-.14f*arrival));
    }
    void disc(V p,float r,float h,V c,int m=Post){
        float b=min(.024f,.47f*h);
        s.grid(64,13,m,[&](float u,float v){
            int j=roundf(v*13);
            float a=j<7?(j/6.f-1)*pi*.5f:(j-7)/6.f*pi*.5f;
            float rr=r-b+b*cs(a),z=j<7?b+b*sn(a):h-b+b*sn(a);
            return Point(p+Z*z+dir(tau*u)*rr,c,u,v);
        },true);
        for(int i:{0,1})s.grid(64,1,m,[&](float u,float v){
            return Point(p+Z*(i*h)+dir(tau*u)*((r-b)*v),c,u,v);
        },true);
    }
    void station(Route&r,V near,bool terminal=false,bool end=false){
        V p=r.at(r.station(near));
        float d=len(p-rider);
        float spring=.032f*S(.34f,.0f,d);
        V q=V(p.x,p.y,p.z-.069f-spring);
        float w=terminal?.22f:.16f;
        disc(q,w,.161f,r.coast?sea:coral);
        disc(q+Z*.158f,w*.64f,.025f,ivory);
        if(end){
            for(int i=0;i<2;i++){
                float a=lin(125+4*i,140+4*i,f);
                if(a<=0||a>=1)continue;
                s.tube(80,10,Halo,ivory,[&](float t){return q+Z*.042f+dir(t*tau)*mix(.166f,.492f,a);},.021f*sn(pi*a));
            }
        }
    }
    void turntable(){
        float sink=.032f*S(.48f,.06f,len(rider-transfer-Z*.072f));
        V p=transfer-Z*sink;
        disc(p,.404f,.137f,black);
        disc(p+Z*.135f,.345f,.034f,ivory);
        disc(p+Z*.165f,.242f,.020f,black);
        disc(p+Z*.181f,.202f,.023f,mix(coral,sea,turn));
        // The transfer changes the bearing of the two opposed notches.
        for(int j=0;j<2;j++){
            float angle=-turn*pi*.25f+pi*j;
            V d=dir(angle);
            box(s,p+Z*.176f+d*.30f,V(.065f,.046f,.009f),mix(coral,sea,turn),Post,pose({},0,0,angle));
        }
    }
    void closure(){
        // A sprung black and yellow boom folds across the closed branch.
        V p(.79f,-.337f,.012f);
        float k=S(24,43,f)-.036f*g(f,46,2);
        float angle=pi*.5f*k;
        disc(p,.133f,.19f,black);
        Frame ax=pose(p+Z*.21f,0,0,angle);
        for(int j=0;j<7;j++)box(s,ax((j+.5f)*.094f,0,0),{.0472f,.063f,.047f},j%2?black:gold,Gate,ax);
        disc(p+Z*.26f,.081f,.033f,gold);
        disc(p+Z*.291f,.026f,.017f,black);
    }
    void destination(){
        // The lighthouse is a miniature machined token on the coast.
        V foot(3.663f,.705f,.025f);
        float lit=S(109,126,f);
        V c=mix(ivory,rgb(0xffc124),lit);
        disc(foot-Z*.014f,.293f,.037f,rgb(0xe9c380));
        disc(foot+Z*.016f,.229f,.038f,rgb(0x7ea688));
        Local on(s,pose(foot+Z*.059f,0,.41f));
        disc({0,-.05f,.0f},.186f,.06f,black);
        for(int i=0;i<3;i++)cylinder(s,Y*(.15f*i),Y*(.15f*(i+1)),.134f-.02f*i,.114f-.02f*i,i==1?coral:ivory,Post,34);
        cylinder(s,Y*.45f,Y*.49f,.153f,.151f,black,Post,32);
        cylinder(s,Y*.49f,Y*.604f,.079f,.079f,c,Light,32);
        for(int i:{-1,1})s.stick(Y*.49f+X*(.081f*i),Y*.61f+X*(.081f*i),.009f,black,Post);
        cylinder(s,Y*.605f,Y*.701f,.136f,.003f,coral,Post,34);
    }
    void travel(){
        V p=rider;
        float rise=.055f;
        for(V q:{V(-2.41f,-1.06f),V(-1.79f,-.44f),V(-.96f,0),transfer,V(.46f,-.70f),V(1.55f,-1.22f),V(2.42f,-.70f),V(2.42f,.76f)})
            rise=max(rise,.091f*S(.35f,.04f,len(q-V(p.x,p.y))));
        float spring=.083f*g(f,56,3)+.071f*g(f,131,2.3f);
        float r=.229f;
        p.z+=r+rise+spring;
        s.egg(p,white*r,gold,Ball,64,38);
    }
    V enamel(Surface h,int x,int y){
        V p=h.p,n=h.n,v=h.view;
        if(h.mat==1){
            float coast=p.x+.205f*p.y-.13f*sn(p.y*4)-.16f*sn(p.y*1.8f);
            float edge=S(2.961f,2.973f,coast);
            V land=mix(rgb(0xf3eeda),rgb(0xfffdef),S(-2.3f,2.5f,p.y-.4f*p.x));
            V water=mix(rgb(0x89d5dc),rgb(0x6ac3d0),S(3.22f,4.55f,coast));
            water+=V(30,17,16)*(bell((coast-3.102f)*72)+.46f*bell((coast-3.218f)*62));
            return mix(land,water,edge);
        }
        V key=unit(V(-.58f,.86f,.79f)),R=2*dot(n,v)*n-v;
        float diff=dot(n,key);
        float glossy=pos(dot(n,unit(key+v)));
        V c=h.c*(.78f+.28f*diff+.077f*n.z);
        c+=white*(26*powf(glossy,40)+12*powf(pos(dot(n,v)),12));
        if(h.mat==Ball){
            c=mix(rgb(0xd06300),rgb(0xffde00),S(-.42f,.86f,diff));
            c+=V(92,103,169)*powf(glossy,32)+white*(82*powf(glossy,108));
            c+=V(30,46,32)*sq(pos(1-dot(v,n)));
        }else if(h.mat==Light)c=h.c;
        if(p.z<.296f){
            float d=sq(p.x-rider.x-.046f)+sq(p.y-rider.y+.046f);
            c*=1-.48f*expf(-d/.054f);
        }
        if(h.mat==Track&&p.z<.14f)c*=1-.38f*bell((p.x-2.48f)*6)*bell(p.y*3);
        return c;
    }
    void print(){
        blue.rail(s);red.rail(s);
        station(red,{-3.24f,-1.12f},true);
        for(V p:{V(-2.41f,-1.06f),V(-1.79f,-.44f),V(-.96f,0),V(1.51f,0)})station(red,p);
        station(red,{3.24f,0},true);
        station(blue,{-3.24f,1.21f},true);
        for(V p:{V(-2.3f,1.21f),V(-1.45f,1.21f),V(-.87f,.63f),V(.46f,-.70f),V(1.55f,-1.22f),V(2.42f,-.7f),V(2.42f,.76f)})station(blue,p);
        station(blue,{3.125f,1.32f},true,true);
        turntable();closure();destination();travel();
        s.develop([&](Surface h,int x,int y){return enamel(h,x,y);});
        vector<V> mask(s.w*s.h);
        for(int i=0;i<s.w*s.h;i++)mask[i]=s.z[i]?white:V();
        float sc=s.w/1024.f;
        auto s1=s.blur(mask,max(1,int(4*sc)),3),s2=s.blur(mask,max(1,int(10*sc)),3);
        for(int i=0;i<s.w*s.h;i++){
            int x=i%s.w,y=i/s.w;
            if(!s.z[i]){
                float edge=sample(s1,s.w,s.h,x-4*sc,y-7*sc).x;
                float halo=sample(s2,s.w,s.h,x-7*sc,y-12*sc).x;
                s.color[i]-=V(72,70,66)*edge+V(29,30,33)*halo;
            }
            s.color[i]+=white*(.95f*randpm(601,i));
        }
        s.emit();
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 64;
    int w=atoi(argv[2]),h=atoi(argv[3]),a=atoi(argv[4]),k=atoi(argv[5]);
    for(int f=a;f<a+k;f++){Stage s(w,h,2,f/143.f,'a');Trip(s,f).print();}
}
