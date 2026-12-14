// A portrait in iron wire and its second drawing on lime plaster.
#include "stage.hpp"
using namespace art;
enum {IRON=1, BRASS, BEAD, WALL};
struct Portrait{
    Stage&s;float t,blink,smile;Frame face;
    Portrait(Stage&stage):s(stage),t(s.t){
        blink=1-window(.375f,.408f,.418f,.473f,t)-window(.795f,.825f,.833f,.88f,t);
        smile=S(.37f,.69f,t)-.31f*S(.71f,1.08f,t);
        face=frame(t);
        s.cam=View(s.W,s.H,{.208f-.323f*t,.03f,11.4f},{},1.786f+.056f*t);
        s.shadows(1856,{13.68f,.05f,15.f},{.04f,0,-1.82f},2.62f);
    }
    Frame frame(float q){
        float a=-1.26f+.588f*S(.031f,.612f,q)-.419f*S(.665f,1.08f,q);
        float b=.062f-.199f*window(.25f,.50f,.58f,.86f,q);
        float c=.014f+.054f*S(.37f,.69f,q)-.017f*S(.71f,1.08f,q);
        return pose({1.23f,.022f,0},a,b,c);
    }
    void wire(std::initializer_list<V> pts,float r=.019f,int mat=IRON){
        auto curve=[&](float u){
            const V* p=pts.begin();int n=pts.size();
            float k=u*(n-1);int i=min(n-2,int(k));
            return spline(p[max(i-1,0)],p[i],p[i+1],p[min(n-1,i+2)],k-i);
        };
        s.tube((pts.size()-1)*11,11,mat,{},curve,r);
        for(float u:{0.f,1.f})s.egg(curve(u),V(r,r,r),{},mat,10,6);
    }
    void likeness(){
        // The large gauge runs continuously from the forehead round the lips and under the jaw.
        s.F=face;
        wire({{0,.993f,.512f},{0,.847f,.653f},{0,.62f,.736f},{0,.461f,.761f},{0,.348f,.745f},
            {0,.083f,.879f},{0,.017f,.957f},{0,-.024f,.946f},{0,-.058f,.803f},{0,-.126f,.777f},
            {0,-.18f,.830f},{0,-.209f,.801f},{0,-.248f,.812f},{0,-.278f,.761f},{0,-.34f,.733f},
            {0,-.464f,.753f},{.032f,-.536f,.698f},{.238f,-.568f,.564f},{.464f,-.416f,.276f},
            {.559f,-.254f,.061f},{.584f,-.088f,-.103f}},.024f);
        wire({{0,-.035f,.915f},{.07f,-.015f,.844f},{.129f,-.018f,.807f},{.151f,.014f,.774f},{.135f,.048f,.768f}},.012f);
        V lip={.299f,-.215f+.104f*smile,.664f};
        wire({{0,-.176f,.827f},{.087f,-.162f,.806f},{.177f,-.189f,.773f},lip},.014f);
        wire({{0,-.219f,.796f},{.117f,-.217f,.785f},{.226f,-.208f+.058f*smile,.723f},lip,lip+V(.029f,.042f,-.025f)},.013f);
        wire({{0,-.267f,.787f},{.114f,-.276f,.761f},{.177f,-.246f+.066f*smile,.741f},lip},.013f);
        // Shape the near orbital wires around an invisible socket. The iris winds into its upper rim.
        V a={.117f,.276f,.710f},b={.482f,.278f+.018f*smile,.488f};
        wire({{0,.461f,.761f},{.033f,.453f,.753f},{.077f,.403f,.717f},{.116f,.327f,.72f},a},.0085f);
        wire({a,{.211f,.229f+.130f*blink,.720f},{.342f,.207f+.176f*blink,.682f},
              {.436f,.237f+.103f*blink,.569f},b,b+V(.041f,.044f,-.04f)},.018f);
        wire({a,{.228f,.226f,.698f},{.358f,.221f,.624f},b},.011f);
        s.tube(74,8,IRON,{},[&](float u){
            float v=u*tau*2.42f,rad=.064f*(1-.72f*u);
            return V(.257f+rad*sn(v)+.060f*smile,.232f+.064f*blink+rad*cs(v)*blink,.683f-.016f*sn(v));
        },.0105f);
        wire({{.047f,.480f,.750f},{.197f,.539f+.039f*smile,.711f},{.35f,.518f+.045f*smile,.671f},
            {.498f,.464f,.512f},{.550f,.399f,.391f}},.021f);
        wire({b,b+V(.046f,-.034f,-.041f),{.486f,.201f,.481f},{.426f,.184f,.571f}},.009f);
        wire({{.153f,.974f,.558f},{.325f,.868f,.515f},{.54f,.652f,.348f},
              {.606f,.478f,.168f},{.621f,.282f,.036f},{.642f,.164f,.006f}},.020f);
        wire({{.606f,.095f,.034f},{.63f,.243f,-.018f},{.669f,.279f,-.13f},{.677f,.174f,-.215f},{.641f,.01f,-.17f},
            {.63f,-.093f,-.067f},{.62f,-.05f,.021f},{.649f,.087f,.03f},{.684f,.139f,-.076f},{.67f,.074f,-.106f}},.015f);
        // Sides of the throat meet a single wide shoulder wire.
        wire({{.18f,-.559f,.604f},{.242f,-.82f,.369f},{.193f,-1.09f,.385f},{-.124f,-1.26f,.564f},{-.43f,-1.397f,.683f}},.021f);
        wire({{.333f,.034f,-.648f},{.364f,-.267f,-.436f},{.363f,-.638f,-.409f},{.463f,-.926f,-.527f},{.762f,-1.166f,-.654f},{1.052f,-1.392f,-.811f}},.024f);
        wire({{-.43f,-1.397f,.683f},{-.157f,-1.454f,.651f},{.259f,-1.47f,.386f},{.70f,-1.419f,-.235f},{1.052f,-1.392f,-.811f}},.016f);
        wire({{.193f,-1.09f,.383f},{.429f,-1.101f,.161f},{.529f,-1.036f,-.15f},{.459f,-.919f,-.515f}},.014f,BRASS);
    }
    void coiffure(){
        wire({{0,.993f,.512f},{.07f,1.007f,.526f},{.152f,.976f,.553f},{.281f,.911f,.478f},{.403f,.825f,.420f}},.020f);
        for(int j=0;j<5;j++){
            float f=j*.25f;
            wire({{.06f+.34f*f,.985f-.158f*f,.513f-.089f*f},{.10f+.47f*f,1.196f-.491f*f,.292f-.064f*f},
                {.128f+.554f*f,1.27f-.730f*f,-.113f},{.262f+.29f*f,1.11f-.679f*f,-.558f},
                {.235f+.183f*f,.814f-.499f*f,-.81f},{.17f+.113f*f,.699f-.316f*f,-.95f}},
                j==0?.026f:.014f);
        }
        wire({{.184f,.698f,-.957f},{.132f,.402f,-.862f},{.215f,.179f,-.767f},{.334f,.034f,-.648f},
            {.515f,.037f,-.438f},{.675f,.174f,-.215f}},.019f);
        s.tube(340,10,IRON,{},[&](float u){
            float theta=u*tau*4.24f,rad=.367f-.238f*u;
            return V(.29f+.251f*u+.086f*sn(theta+.4f),.671f+rad*sn(theta),-.964f+rad*cs(theta));
        },.017f);
        // Fold the intersections through a short length of wound brass.
        for(int q:{0,1}){
            V at=q?V(.186f,-.556f,.600f):V(.076f,.998f,.53f);
            V axis=q?unit({.87f,.24f,-.61f}):unit({1,-.29f,-.37f});
            V dx=unit(cross(axis,Z)),dy=cross(axis,dx);
            s.tube(66,6,BRASS,{},[&](float u){return at+axis*((u-.5f)*.083f)+(dx*sn(4*tau*u)+dy*cs(4*tau*u))*.026f;},.0075f);
        }
        // A spring escapes and settles in a smaller spiral.
        float a=pos(t-.43f),uncoil=smile+ .33f*sn(39*a)*expf(-5.7f*a);
        s.tube(108,9,IRON,{},[&](float u){
            float rad=.095f+u*.075f,phi=tau*1.49f*u;
            return V(.55f+.068f*sn(phi),.834f-.37f*u-.39f*u*uncoil+.127f*sn(phi),-.81f-.11f*u+rad*cs(phi)+.18f*u*uncoil);
        },.013f);
    }
    void jewellery(){
        V ear=face(.63f,-.092f,-.067f);
        s.F={};
        float swing=-.31f,velocity=3.4f;
        float dt=1.f/576;
        auto point=[&](float q){return frame(q)(.63f,-.092f,-.067f);};
        for(int i=0;i<int(t/dt);i++){
            float q=i*dt;
            V acc=(point(q-.006f)+point(q+.006f)-point(q)*2)/(.006f*.006f);
            velocity+=dt*(-484.f*sn(swing)-1.93f*velocity-(acc.x*cs(swing)+acc.y*sn(swing))/.43f);
            swing+=velocity*dt;
        }
        s.egg(ear,{.043f,.043f,.043f},{},BRASS,18,12);
        V drop=ear+V(.43f*sn(swing),-.43f*cs(swing),.076f);
        s.stick(ear,drop,.011f,{},BRASS,9);
        s.egg(drop,{.078f,.117f,.074f},{},BEAD,26,16,pose({},0,0,swing));
        s.tube(49,8,BRASS,{},[&](float u){return drop+roll(V(.101f*cs(u*tau),.146f*sn(u*tau)),swing);},.009f);
    }
    V shade(Surface h){
        V n=h.n,x=h.p,L=unit(s.light.f.p-h.p);
        if(h.mat==WALL){
            float dark=0;
            for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++)
                dark+=s.visibility(x+V(i*.008f,j*.007f),.058f);
            float f=fb(x.x*2,x.y*2),grain=n2(x.x*160,x.y*152);
            V c=mix(rgb(0xd4a973),rgb(0xffebc9),S(-3.7f,2.23f,x.x+.40f*x.y));
            c+=V(1,.9f,.75f)*(f*9+grain*7);
            return mix(c*V(.573f,.504f,.487f),c,dark/9.f);
        }
        float rim=pos(dot(n,L));
        float hlight=powf(pos(dot(n,unit(h.view+L))),13.f);
        if(h.mat==BEAD)return rgb(0x72101d)+V(151,17,4)*rim+white*(hlight*208);
        if(h.mat==BRASS)return rgb(0x6e3c1d)+V(131,93,33)*rim+V(96,78,52)*hlight;
        return rgb(0x111418)+V(33,31,34)*rim+V(125,109,82)*hlight;
    }
    void draw(){
        s.grid(100,66,WALL,[&](float u,float v){return Point({12*u-6,8*v-4,-3.76f},{});});
        likeness();coiffure();jewellery();
        s.develop([&](Surface h,int,int){return shade(h);});
        for(int i=0;i<s.w*s.h;i++)s.color[i]+=white*(randpm(i)*1.7f);
        s.emit();
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 64;
    int w=atoi(argv[2]),h=atoi(argv[3]),a=atoi(argv[4]),k=atoi(argv[5]);
    for(int f=a;f<a+k;f++){Stage s(w,h,2,f/143.f,'a');Portrait(s).draw();}
}
