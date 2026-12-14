#include "atelier.hpp"
const V ink=rgb(0x151827),black=rgb(0x242036),aubergine=rgb(0x473453),ivory=rgb(0xffefc5),
 tomato=rgb(0xe53d3b),orange=rgb(0xf99229),gold=rgb(0xffc649),teal=rgb(0x12636c),aqua=rgb(0x56b8b5),deep=rgb(0x123a55);
V Stage::background(float x,float y){return teal;}
V Stage::material(int m,V p,V n,V eye,V c,V uv,int x,int y,float z){
 if(m==INK||m==BRIGHT)return c;
 if(dot(n,eye)<0)n=-n;
 float light=dot(n,lamp),e=dot(n,eye);
 float sh=shade(p,n);
 if(m==SET||m==DECOR){
   float v=(p.y-.18f)*.315f;
   float spot=m==SET?s(1.06f,1.f,sq(p.x*.409f)+sq((p.z-.32f)*.699f)):s(1.023f,.983f,sq((p.x-.537f*p.y+.35f)/(2.547f-.425f*p.y))+sq((p.y-1.177f)*.211f));
   V over=m==SET?rgb(0xffdd99):rgb(0xa3ddc1);
   V q=mix(c,over,spot);
   return mix(q*V{.38f,.445f,.568f},q,s(.203f,.701f,sh))*(.982f+.021f*noise(p*73));
 }
 if(m==PANE)return c;
 float key=s(-.187f,.201f,light)*s(.21f,.52f,sh);
 V shade=c*V{.677f,.572f,.74f}+V{4,4,8};
 V q=mix(shade,c,key);
 if(m==WOOD)q=q*(1+.052f*noise(uv*V{61,3,47}));
 if(m==SILK)q+=V{45,37,49}*s(.14f,.009f,e);
 if(m==GOLD)q+=V{126,124,77}*s(.217f,.087f,abs(reflect(-eye,n).y-.497f));
 return q;
}
void star(Stage&d,V p,float r,int N,V c,float spin){
 for(int k=0;k<N;k++){
   M b=rz(pi*k/N+spin);
   V dir=b.x*r*(k%2?.656f:1.f);
   d.lens(PANE,p-dir,p+dir,r*.051f,r*.039f,c,Z,.736f,11);
 }
 bead(d,PANE,p,r*.151f,c,12);
}
void room(Stage&d,float f){
 d.box(SET,{0,-.091f,-.23f},{7,.087f,5.69f},rgb(0xe9a652));
 d.box(DECOR,{0,2.63f,-1.017f},{7,3.79f,.023f},teal);
 for(int j=0;j<6;j++){
    float x=(j&1?1:-1)*(2.726f+.376f*rnd(j*17));
    d.bar(PANE,{x,-.01f,-.951f},{x+.312f*bipolar(j*31),4.471f,-.953f},.006f,aqua,6);
 }
 star(d,{-2.031f,2.391f,-.916f},.39f,4,ivory,.237f+.041f*cosf(f*.071f));
 star(d,{-1.751f,2.715f,-.921f},.157f,4,gold,-.074f+.09f*sin(f*.091f));
 star(d,{2.416f,1.532f,-.933f},.414f,4,gold,.269f);
 star(d,{2.64f,1.108f,-.909f},.121f,3,ivory,.029f);
}
struct Act{
 float f,beat,note,torque,lift,drop,angle,sag,strike;
 Space bass,body,head;
 V fingering,pluck,hip;
};
Act jazz(float f){
 Act a{};
 a.f=f;
 // The face has five poses. Leave it still while the right wrist does
 // four short notes. Only the last note moves everything at once.
 float t=floorf(f/5)*5;
 float strain=pulse(63,86,86,93,f);
 float kick=pulse(85,93,96,116,t);
 float nod=0,load=0,vibration=0;
 for(float j:{8,24,42,55,90}){
    float k=f-j,wd=j==90?1.91f:1.f;
    load+=wd*pulse(-7,0,0,2,k);
    nod+=wd*bell((t-j-3)*.164f);
    if(k>0)vibration+=wd*expf(-.158f*k)*sinf(k*1.669f);
 }
 a.torque=strain;a.beat=nod;a.strike=load;
 a.drop=s(90,101,f);a.lift=kick;
 a.angle=.178f+.018f*nod+.031f*strain-.119f*kick;
 a.bass={{.866f,.056f,.019f},rz(a.angle)*ry(-.112f)};
 a.hip={-.691f-.141f*kick+.03f*nod,.766f-.041f*nod-.161f*strain+.103f*kick,0};
 a.body={a.hip,rz(-.074f-.166f*strain+.169f*kick+.017f*nod)*ry(.34f)};
 a.head=a.body.child({0,1.576f-.051f*nod+.012f*kick,.027f},ry(.272f+.049f*nod-.22f*kick-.203f*a.drop)*rx(.073f+.062f*nod-.174f*kick)*rz(.174f-.131f*nod-.311f*kick));
 a.sag=.156f*s(92,103,f)+.042f*bell((f-102)/2.357f);
 a.note=vibration;
 float handY=key(floorf(f/3.f)*3.f,{{0,1.941f},{9,1.938f},{14,2.261f},{26,2.261f},{32,1.923f},{42,1.923f},{48,2.112f},{61,2.112f},{76,2.264f},{96,2.161f},{104,1.947f}});
 a.fingering=a.bass(.084f,handY,.201f);
 a.pluck=a.bass(-.017f-.189f*load-.027f*strain,1.271f+.049f*nod,.324f);
 return a;
}
void bass(Stage&d,const Act&a){
 Space B=a.bass;
 d.solid(GOLD,B(0,-.051f,0),B(0,.37f,0),.024f,ink,-1,10);
 bead(d,INK,B(0,-.037f,0),.046f,ink);
 vector<Sec> k={{.154f,.091f,.052f},{.207f,.378f,.116f},{.372f,.529f,.163f},{.661f,.547f,.16f},{.843f,.438f,.157f},{.948f,.261f,.154f},{1.099f,.236f,.153f},{1.228f,.361f,.163f},{1.369f,.409f,.157f},{1.498f,.366f,.149f},{1.634f,.127f,.102f},{1.679f,.036f,.071f}};
 turn(d,WOOD,B,orange,k,41,79,.369f);
 for(int j:{-1,1}){
    d.tube(INK,67,7,[&](float t){Sec s=section(k,t);return B(s.w*j,s.y,.084f);},ink,.015f);
    d.tube(PAINT,68,6,[&](float t){Sec s=section(k,t);return B(s.w*.873f*j,s.y,.147f);},gold,.017f);
    V A=B(j*.181f,.681f,.172f),E=B(j*.137f,1.113f,.178f);
    d.stroke(INK,A,B(j*.395f,.792f,.175f),B(-j*.041f,1.071f,.174f),E,ink,.019f,.014f,29);
    bead(d,INK,A,.041f,ink);
    bead(d,INK,E,.03f,ink);
 }
 d.solid(WOOD,B(0,1.497f,.031f),B(0,2.679f,.018f),.098f,tomato,.061f,15);
 d.ell(WOOD,B(.044f,2.723f,.027f),{.101f,.157f,.093f},orange,B.B*rz(-.437f),20);
 d.ring(INK,B(.068f,2.774f,.109f),B.B,.068f,.016f,black,24,7);
 d.solid(MATTE,B(0,1.189f,.193f),B(0,2.594f,.11f),.117f,black,.062f,14);
 for(int i=0;i<4;i++){
   int j=i%2?1:-1;
   float y=2.483f+.047f*i;
   d.bar(GOLD,B(0,y,0),B(.144f*j,y,.016f),.013f,gold);
   d.ell(GOLD,B(.149f*j,y,.013f),{.038f,.031f,.021f},gold,B.B,13);
 }
 d.solid(MATTE,B(0,.21f,.109f),B(0,.504f,.208f),.031f,ink,.094f,14);
 d.box(PAINT,B(0,.693f,.216f),{.129f,.031f,.089f},ivory,B.B);
 for(int i=0;i<4;i++){
    float x=(i-1.5f)*.037f;
    auto path=[&](float v){
       float y=.4f+v*2.192f,z=y<.69f?.289f:.335f-.017f*(y-.69f)-.091f*max(0.f,y-1.29f);
       float displace=0;
       if(i==1){
          float q=sat((y-.684f)/1.48f);
          float tri=min(q/.427f,(1-q)/.573f);
          displace=-.18f*a.strike*tri+.122f*a.note*sinf(q*pi);
       }
       return B(x+displace,y,z);
    };
    d.tube(BRIGHT,47,6,path,ivory,i==1?.0094f:.0054f);
 }
}
void cat(Stage&d,const Act&a){
 Space T=a.body,H=a.head;
 float f=a.f;
 for(int j:{-1,1}){
    V base={-.69f+.391f*j,.081f,-.019f*j};
    V hip=T(.16f*j,0,-.061f),knee=knuckle(hip,base,.401f,.403f,Z*.371f+X*j);
    d.solid(CLOTH,base,knee,.029f,ink,.064f,12);
    d.solid(CLOTH,knee,hip,.063f,ink,.123f,12);
    bead(d,CLOTH,knee,.066f,ink);
    Space boot={base,ry(1.137f*j)};
    d.ell(CLOTH,boot(0,0,.102f),{.116f,.076f,.229f},black,boot.B,18);
    d.ell(CLOTH,boot(0,.006f,.247f),{.117f,.064f,.104f},ivory,boot.B,13);
    d.solid(PAINT,base,mix(base,knee,.15f),.048f,ivory,-1,11);
 }
 // Tail reacts later than the torso, matching the receding bass note.
 V tail=T(-.132f,.131f,-.118f);
 d.loft(CLOTH,50,9,[&](float t){
    V p=bez(tail,tail-X*1.214f-Y*.693f,V{-1.921f,2.17f,-.163f},V{-2.476f,1.349f+.327f*a.strike-.186f*a.lift,-.11f},t);
    p.y+=.166f*sinf(t*7-.13f*f)*t*t;
    p.x+=.164f*cosf(f*.09f)*t*t;
    float w=(.041f+.047f*bell((t-.929f)*11.4f))*(1-.955f*powf(t,81));
    return Vertex{p,t>.891f?ivory:ink,{w,w,0}};
 });
 turn(d,CLOTH,T,tomato,{{-.078f,.244f,.187f},{0,.301f,.204f},{.171f,.163f,.148f},{.68f,.291f,.161f},{.938f,.434f,.16f},{1.042f,.304f,.119f},{1.068f,.104f,.116f}},23,16,.689f);
 d.bar(CLOTH,T(0,.934f,0),H(0,-.19f,0),.071f,black,13,.112f);
 for(int j:{-1,1}){
   d.ell(CLOTH,T(.096f*j,.941f,.147f),{.067f,.169f,.047f},ivory,T.B*rz(-.664f*j),13);
 }
 Space tie=T.child({0,.948f,.18f},rz(-.107f-.126f*a.beat-.638f*a.lift));
 d.solid(SILK,tie(),tie(0,-.689f,.06f),.027f,black,.086f,5);
 d.lens(SILK,tie(0,-.62f,.04f),tie(0,-.794f,.071f),.091f,.041f,black,tie.B.z,.811f);
 // A single asymmetric taper defines the feline head and cheek points.
 turn(d,CLOTH,H,ink,{{-.309f,.036f,.083f,.058f},{-.222f,.293f,.253f,.023f},{-.036f,.503f,.341f},{.079f,.411f,.331f},{.206f,.376f,.278f},{.317f,.246f,.19f},{.364f,.041f,.036f}},33,24,.801f);
 for(int j:{-1,1}){
    Space e=H.child({.291f*j,.196f,-.047f},rz(-j*.366f));
    d.solid(CLOTH,e(),e(0,.432f,.014f),.184f,ink,.011f,12);
    d.solid(CLOTH,e(0,.014f,.084f),e(0,.337f,.041f),.116f,tomato,.004f,12);
    float wink=1-.836f*pulse(119,122,125,129,f);
    float wide=(.064f+.035f*a.drop)*wink;
    float glance=.058f*s(107,111,f)-.092f*s(119,129,f);
    d.ell(PAINT,H(j*.151f,.134f,.292f),{.142f,wide,.058f},gold,H.B*rz(j*.14f),21);
    d.ell(CLOTH,H(.131f*j+glance,.139f,.346f),{.031f,.07f*wink,.018f},ink,H.B,17);
    d.ell(PAINT,H(j*.101f,-.121f,.31f),{.16f,.111f,.101f},ivory,H.B,17);
    for(int i=-1;i<2;i++){
       V a0=H(.127f*j,-.142f+.029f*i,.397f);
       V end=H(.678f*j,-.106f+.107f*i,.306f);
       d.bar(INK,a0,end,.0091f,ink,5,.002f);
    }
    Space G=H.child({j*.181f,.127f-a.sag,.362f+a.sag*.581f},rz(.201f*j)*ry(.201f*j));
    d.ell(MATTE,G(),{.188f,.129f,.033f},black,G.B,22);
    d.grid(GOLD,33,7,[&](float u,float v){
       V q=wheel(u*tau)*V{.189f,.127f,0};
       q+=wheel(u*tau)*(.019f*cosf(tau*v))+Z*(.019f*sinf(tau*v));
       return Vertex{G(q),aqua,q};
    },true,true);
    d.bar(BRIGHT,G(-.088f,-.038f,.033f),G(.026f,.089f,.033f),.009f,aqua);
    d.bar(BRIGHT,G(-.129f,-.041f,.032f),G(-.018f,.079f,.032f),.019f,aqua);
    d.bar(GOLD,G(.164f*j,.037f,0),H(j*.366f,.116f,-.094f),.016f,aqua);
 }
 d.ell(PAINT,H(0,-.068f,.414f),{.079f,.053f,.049f},tomato,H.B,12);
 d.stroke(INK,H(-.066f,-.14f,.402f),H(.051f,-.254f,.378f),H(.126f,-.237f,.378f),H(.187f,-.136f,.419f),ink,.012f,.006f,13);
}
void arm(Stage&d,const Act&a,int j){
 V A=a.body(.315f*j,.924f,-.028f),B=j>0?a.fingering:a.pluck;
 V wrist=B+(j>0?V{.079f,.008f,-.053f}:V{-.144f,-.029f,.064f});
 V pole=j>0?V{1,-.76f,-.46f}:V{-.61f,-1,.22f};
 V elbow=knuckle(A,wrist,.676f,.664f,pole);
 d.solid(CLOTH,A,elbow,.101f,tomato,.041f,12);
 bead(d,CLOTH,elbow,.044f,tomato);
 d.solid(CLOTH,elbow,wrist,.043f,tomato,.066f,11);
 d.solid(CLOTH,mix(elbow,wrist,.868f),wrist,.091f,ivory,.082f,12);
 d.ell(CLOTH,mix(wrist,B,.61f),{.106f,.079f,.064f},ink,{},16);
 if(j>0){
   for(int i=-1;i<2;i++){
      d.ell(CLOTH,B+V{-.046f,.069f*i,.076f},{.117f,.036f,.044f},black,rz(.188f),14);
   }
 }else{
   for(int i=0;i<3;i++){
      V q=mix(wrist,B,.61f)+Y*(.031f-.039f*i)+Z*.029f;
      V end=B+V{-.021f*i,-.063f*i+.051f,.046f};
      d.stroke(CLOTH,q,q+X*.162f+Y*.051f,end+X*.084f+Y*.053f,end,black,.026f,.019f);
      bead(d,CLOTH,end,.018f,ink);
   }
 }
}
void Stage::run(int fi){
 frame=fi;verts.clear();faces.clear();
 view({.317f-.497f*s(0,143,frame),1.797f,9},{-.17f,1.552f,0},6.39f,{0,1.31f,0},0);
 sun({-.692f,1,.717f},{0,1.43f,-.23f},6.91f);
 softness=.036f;grain=3.042f;vignette=.117f;exposure=1.021f;bloom=0;
 Act a=jazz(frame);
 room(*this,frame);cat(*this,a);bass(*this,a);arm(*this,a,1);arm(*this,a,-1);
 raster<true>();raster<false>();resolve();print();
}
int main(int argc,char**argv){
 if(argc!=6)return 2;
 Stage d('c',atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++)d.run(atoi(argv[4])+i);
}
