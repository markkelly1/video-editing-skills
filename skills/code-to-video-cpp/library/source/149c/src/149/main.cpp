#include "atelier.hpp"
const V sea=rgb(0x09aaca),light=rgb(0x4bcfd4),pool=rgb(0x158391),sunny=rgb(0xffc335),pop=rgb(0xf63342),
 pink=rgb(0xff938c),coffee=rgb(0x331e37),cream=rgb(0xffedb4),back=rgb(0xffe2a7);
struct Contact {V a;float width,depth,dark;};
vector<Contact> pads;
V Stage::background(float x,float y){
 V r=norm(cam.axes*V{x-rw*.5f,rh*.5f-y,-cam.focal});
 if(r.y>=-.002f)return V{301,204,133};
 V p=cam.eye+r*((-.009f-cam.eye.y)/r.y);
 return material(SET,p,Y,-r,back,p,int(x),int(y),0);
}
V Stage::material(int m,V p,V n,V v,V c,V uv,int x,int y,float z){
 if(dot(n,v)<0)n=-n;
 float e=dot(n,v),g=dot(n,lamp);
 if(m==SET){
    float occlude=0;
    for(const auto& b:pads){
       float t=sq((p.x-b.a.x)/b.width)+sq((p.z-b.a.z)/b.depth);
       if(t<7)occlude+=b.dark*expf(-t);
    }
    float k=1-min(.744f,occlude);
    return mix(V{301,204,133},V{313,266,166},s(-6.2f,-.013f,p.z))*(.886f*k+.114f)+V{19,12,26}*(1-k);
 }
 if(m==PANE)return c;
 float shadeK=shade(p,n),occ=ao(x,y,n,z);
 // Lift the clots of pigment along the hand-pressed grain. Diffuse light
 // fills the grooves while the cut outside edge keeps its lower value.
 float grit=noise(uv*V{166,196,131}),w=noise(uv*V{42,53,44});
 float knead=noise(uv*12+V{6,5,4});
 float crease=sin(354.f*sqrtf(sq(uv.x+.191f)+sq(uv.y-.343f)*.673f)+1.2f*knead);
 float mark=(.75f+.25f*grit)*bell((uv.x-.184f)*8)*bell((uv.y-.133f)*9);
 float crumb=1+.069f*grit+.054f*w+.041f*knead+.096f*mark*crease;
 float shadow=.53f+.47f*shadeK;
 float l=s(-.619f,1,g);
 V base=V{.593f,.527f,.592f}+V{.613f,.644f,.588f}*(l*shadow);
 base+=V{.065f,.071f,.102f}*(.499f+.48f*n.y);
 V q=c*base*crumb+V{37,42,51}*pow4(1-e);
 q+=V{19,34,42}*sat(-n.y)+V{23,16,7}*pow8(sat(dot(n,norm(v+lamp))))*shadow;
 return q*(.376f+.624f*occ)*(.791f+.209f*shadeK);
}
void pat(Stage&d,Space a,V size,V c,int seed,float rough=.043f,int n=27,float expo=.849f){
 d.globe(CLOTH,n,n*2/3,[&](V q,float u,float v){
    V p={spow(q.x,expo),spow(q.y,expo),spow(q.z,expo)};
    V uv=p*size;
    float marks=noise(p*V{2.1f,2.7f,2.4f}+X*(seed*.831f));
    float bend=.7f*marks+.274f*noise(p*V{6.23f,8.17f,7.68f}+Z*seed);
    float dent=bell((p.x-.367f)*3.7f)*bell((p.y-.327f)*3.041f)*s(-.02f,.9f,p.z);
    return Vertex{a(uv*(1+rough*(bend-dent))),c,uv};
 });
}
struct Pose{
 float t,yaw,cheer,land,pitch,ear,blink,squash,hat;
 Space head;
 V tip,ball,up;
};
Pose pose(float f){
 Pose p{};
 // Twelve distinct model poses per second with a longer stretch on takeoff.
 float t=p.t=2*floorf(f*.5f);
 float load=pulse(7,27,28,42,t);
 float throwUp=pulse(29,44,47,82,t);
 float land=p.land=bell((t-86)/4.17f)+.29f*bell((t-99)/4.871f);
 p.cheer=s(98,124,t);
 float tHat=p.hat=s(82,89,t);
 p.blink=bell((t-26)/2.14f)+bell((t-85)/3.1f)+p.cheer;
 p.ear=.237f*sinf(.174f*t)+.77f*load-.95f*throwUp+.694f*land+.409f*p.cheer*sin(t*.29f);
 p.yaw=.858f+.126f*load-.392f*throwUp-.503f*s(89,131,t);
 p.pitch=.154f*load-.289f*throwUp+.179f*land-.069f*p.cheer;
 p.squash=1-.129f*land-.081f*load+.041f*throwUp;
 p.head={{-.358f+.067f*load,1.077f-.132f*load+.113f*throwUp-.192f*land+.041f*p.cheer+.026f*cosf(t*.086f),0},ry(p.yaw)*rx(p.pitch)*rz(.05f-.128f*p.cheer)};
 p.tip={1.201f+.084f*cosf(t*.112f)-.341f*throwUp-.306f*p.cheer,1.076f-.501f*load+.771f*throwUp-.242f*land-.31f*p.cheer+.071f*sinf(t*.164f),.63f-.32f*throwUp+.17f*p.cheer};
 p.up=norm(V{.077f-.443f*throwUp,1,.033f});
 p.ball=p.tip+p.up*.301f;
 float u=sat((t-41)/41);
 V seat=p.head(0,.653f*p.squash,0);
 V end=seat+Y*(.303f-.193f*tHat-.041f*land);
 if(t>41){
    V start={.772f,2.127f,.346f};
    p.ball=mix(start,end,u)+Y*(4*u*(1-u)*.356f);
 }
 return p;
}
void cap(Stage&d,Pose p){
 float t=p.hat;
 V size=mix(V{.317f,.317f,.317f},V{.534f,.159f,.507f},t);
 size=size*V{1+.083f*p.land,1-.204f*p.land,1+.078f*p.land};
 float roll=-.147f*t+.086f*p.land;
 Space b={p.ball,rz(roll)*ry((1-t)*p.t*.043f+t*p.yaw)};
 pat(d,b,size,pop,37,.041f,53,.923f);
 if(t>.017f){
    Space strip=b.child({0,-.096f,0});
    pat(d,strip,{.472f*t,.099f,.447f*t},rgb(0xde2446),54,.03f,30);
    float k=s(84,97,p.t);
    if(k>.011f)pat(d,b.child({.01f,.122f+.074f*k,0}),{.089f*k,.123f*k,.086f*k},pop,619,.092f,17);
 }
}
void elephant(Stage&d,Pose p){
 auto h=p.head;
 float t=p.t;
 Space body={{-.49f,.591f,-.157f},ry(.644f-.296f*p.cheer)};
 pads.push_back({body.p+X*.419f-Z*.139f,1.093f,.729f,.21f});
 pads.push_back({body.p,.841f,.632f,.417f});
 pat(d,body,{.734f,.596f,.716f},sea,44,.059f,44);
 for(int j:{-1,1}){
    Space foot=body.child({.455f*j,-.348f,.471f},ry(j*.361f));
    pads.push_back({foot.p,.328f,.379f,.507f});
    pat(d,foot,{.299f,.25f,.359f},sea,82+j,.069f,36);
    for(int i=-1;i<=1;i++){
      Space toe=foot.child({.123f*i,-.061f,.354f-.043f*i*i},ry(.331f*i));
      pat(d,toe,{.064f,.092f,.036f},cream,25+i,.079f,15);
    }
    Space ear=h.child({.584f*j,.051f,-.139f},ry(-j*(.293f+.386f*p.ear))*rz(j*(.141f+.289f*p.ear)));
    pat(d,ear.child({.193f*j,0,0}),{.434f,.526f,.179f},light,12+j,.063f,43);
    pat(d,ear.child({.216f*j,.013f,.089f}),{.324f,.417f,.113f},pink,11+j,.082f,35);
 }
 pat(d,h,{.718f/sqrtf(p.squash),.664f*p.squash,.694f},sea,81,.041f,63,.928f);
 for(int j:{-1,1}){
   Space eye=h.child({.276f*j,.094f*p.squash,.636f},ry(j*.271f));
   float open=sat(1-p.blink);
   if(open>.149f){
     pat(d,eye,{.079f,.111f*open,.053f},coffee,j,.039f,20);
     pat(d,eye.child({-.016f,.031f,.043f}),{.022f,.024f,.013f},cream,1,.041f,10);
   }else{
     d.tube(CLOTH,14,8,[&](float u){return eye((u-.5f)*.166f,.042f*sinf(pi*u),.041f);},coffee,.021f);
     for(int k:{-1,1})bead(d,CLOTH,eye(.083f*k,0,.041f),.021f,coffee);
   }
   pat(d,h.child({.409f*j,-.108f,.559f},ry(.596f*j)),{.111f,.078f,.037f},pink,164+j,.043f,17);
 }
 d.tube(CLOTH,21,8,[&](float u){return h((u-.5f)*.384f,-.262f-(.053f+.047f*p.cheer)*sinf(pi*u),.637f-.034f*sq(2*u-1));},coffee,.018f);
 // Sweep the trunk as a single bent roll of dough, with a compressed lip.
 V a=h(0,-.068f,.563f),b=a+h.B.z*.497f-Y*.066f;
 V end=p.tip,c=end-p.up*min(.581f-.161f*p.cheer,.547f*end.y);
 auto curve=[&](float u){return bez(a,b,c,end,u);};
 for(int i=0;i<6;i++){
   V q=curve(.2f+.16f*i);
   float r=.155f+.274f*q.y;
   pads.push_back({q+V{.321f,0,-.246f}*q.y,r,r,.096f/(.75f+q.y)});
 }
 pads.push_back({p.ball+V{.431f,0,-.281f}*p.ball.y,.373f+.156f*p.ball.y,.37f+.137f*p.ball.y,.231f/(.533f+p.ball.y)});
 d.loft(CLOTH,54,23,[&](float u){
    float r=.193f-.091f*u+.06f*powf(u,7)+.014f*sin(31*u)*bell((u-.393f)*4)+.013f*noise(V{16*u,13,17});
    return Vertex{curve(u),sea,{r,r*.902f,0}};
 },Y);
 Space lip={end,up(p.up)};
 pat(d,lip,{.159f,.046f,.153f},light,441,.04f,24);
 for(int j:{-1,1})pat(d,lip.child({j*.058f,.033f,0}),{.03f,.021f,.049f},pool,214,.083f,11);
}
void Stage::run(int fi){
 frame=fi;verts.clear();faces.clear();pads.clear();auto A=pose(fi);
 float t=s(0,143,frame);
 V target={.013f-.124f*t,1.039f+.291f*pulse(23,46,71,94,frame),0};
 view(target+V{.71f-.939f*t,1.196f,7.07f},target,4.992f+1.135f*pulse(20,53,71,97,frame),A.head.p,8.7f);
 sun({-.781f,.932f,.581f},{0,.531f,.01f},4.721f);keep=.961f;softness=.32f;aoStrength=.741f;
 grain=1.632f;vignette=.231f;exposure=1.047f;bloom=0;

 elephant(*this,A);cap(*this,A);
 raster<true>();raster<false>();resolve();print();
}
int main(int argc,char**argv){
 if(argc!=6)return 2;
 Stage d('b',atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++)d.run(atoi(argv[4])+i);
}
