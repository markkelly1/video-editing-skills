#include "atelier.hpp"
const V black=rgb(0x271b25),paper=rgb(0xfff4d8),cream=rgb(0xffedc5),sienna=rgb(0xe38937),
 ear=rgb(0x8c4633),pink=rgb(0xff75a7),ruby=rgb(0xce253d),skyA=rgb(0xffcf60),skyB=rgb(0x72c8bc),skyC=rgb(0xffac79);
V Stage::background(float x,float y){return paper;}
V Stage::material(int m,V p,V n,V v,V c,V uv,int x,int y,float z){
 if(m==INK||m==BRIGHT)return c;
 if(dot(n,v)<0)n=-n;
 float g=dot(n,lamp),h=dot(n,v);
 float sh=(m<=DECOR?1.f:shade(p,n));
 float low=s(.122f,.035f,g)*.73f+.27f*s(.521f,.136f,sh);
 if(m==PANE)low=s(.652f,-.383f,p.y-2.17f)*.351f;
 if(m==SET)low=.22f;
 if(m==DECOR)low=.07f;
 V shadow=mix(c*V{.82f,.68f,.67f},rgb(0x5e3044),.124f);
 V q=mix(c,shadow,low);
 // A stationary ink screen belongs to the newspaper, not to the dog.
 float u=.269f*(x*.5f+y*.276f)*1024.f/w;
 float t=.269f*(y*.5f-x*.276f)*1024.f/w;
 float dotRadius=sq(frac(u)-.5f)+sq(frac(t)-.5f);
 float screen=s(.119f,.033f,dotRadius)*low;
 q=mix(q,black,screen*(m==PANE?.53f:.473f));
 if(m==SILK)q=mix(q,paper,s(.981f,.984f,dot(n,norm(lamp+v))));
 return q;
}
// Thick ink and ivory rails sit in front of three contiguous little stages.
// Set the rails on projection rays to keep the gutters the same width.
void gutter(Stage&d){
 V axis={0,2.46f,30};
 auto P=[&](float x,float y,float z){return axis+(V{x,y,0}-axis)*((30-z)/30.f);};
 auto rule=[&](float x,float y,float w,float h,float z,V c){
    d.box(INK,P(x,y,z),{w*(30-z)/30,h*(30-z)/30,.001f},c);
 };
 for(int j:{-1,1}){
   rule(j*4.991f,2.46f,.491f,3.52f,4.f,paper);
   rule(j*1.53f,2.46f,.072f,3.12f,4,paper);
   rule(0,2.46f+j*2.87f,5.24f,.506f,4.2f,paper);
 }
 for(int i=-1;i<=1;i++){
    float x=3.06f*i;
    for(int j:{-1,1}){
       rule(x+1.461f*j,2.46f,.022f,2.382f,4.375f,black);
       rule(x,2.46f+j*2.358f,1.483f,.024f,4.374f,black);
    }
    V c=i<0?skyA:i==0?skyB:skyC;
    d.box(PANE,P(x,2.47f,-2.71f),{1.672f,3.58f,.011f},c);
 }
}
void gum(Stage&d,Space head,float r,float burst,float f){
 V mouth=head(0,-.539f,.968f);
 if(r>.023f){
   d.grid(SILK,37,31,[&](float u,float v){
       float a=u*tau;
       float w=powf(max(.0001f,sinf(v*pi)),.826f)*r*(.836f+.261f*v);
       V q={w*cosf(a),w*sinf(a)-.239f*r*v,r*(1-cosf(v*pi))};
       return Vertex{mouth+head.B*q,pink,q};
   },true);
 }
 if(burst<=0)return;
 float fall=s(94,133,f);
 auto shape=[&](float u,float v){
    float a=tau*u,t=.99f*v;
    float k=.786f+.113f*cosf(7*a)*s(105,86,f)+.031f*cosf(11*a);
    float x=k*t*cosf(a),y=(k-.301f)*t*sinf(a);
    float drips=0;
    for(float angle:{3.86f,4.719f,5.39f})drips+=powf(bell((a-angle)*5.7f),1.512f);
    y-=drips*pow4(t)*(.186f+fall*(.377f+.117f*cosf(9*a)));
    float z=1.224f-.211f*pow4(t)+.018f*bell(x*2.7f)*bell((y-.27f)*3.41f);
    V q={x,y-.502f-.069f*fall,z};
    return head(mix(V{0,-.534f,1.069f},q,burst));
 };
 d.grid(PAINT,87,21,[&](float u,float v){V p=shape(u,v);return Vertex{p,pink,p};},true);
 d.tube(SILK,115,7,[&](float t){return shape(t,1);},pink,.038f*burst);
 for(int i=0;i<12;i++){
   float t=(f-84)*.095f;
   if(t<0||t>1.72f)continue;
   V v=wheel(i*tau/12)*(.96f+.44f*rnd(i*19));
   V q=mouth+v*(.341f+t)-Y*(1.164f*t*t);
   float w=.068f*burst*s(1.72f,1.04f,t);
   if(w>.003f)d.ell(SILK,q,{w,.053f,w*1.97f},pink,orient(v),11);
 }
}
void pup(Stage&d,int k,float f){
 float t=2*floorf(f*.5f),blow=k==0?s(9,27,t):k==1?s(34,68,t):s(61,81,t);
 float pop=k==2?s(83,86,f):0;
 float surprise=k==2?pulse(81,88,95,119,t):0;
 float sag=k==2?s(104,137,t):0;
 float puff=k==1?blow:0;
 float chew=k==0?.079f*(.5f+.5f*sin(.44f*t))*(1-blow):0;
 float yaw=k==0?.306f+.179f*blow:k==1?.24f-.19f*blow:-.226f+.248f*surprise-.009f*sag;
 float tilt=k==0?.013f-.132f*blow:k==1?-.036f+.052f*blow:-.042f*blow-.048f*surprise+.112f*sag;
 V base={(k-1)*3.06f+(k==0?-.006f:k==1?-.055f:.024f),2.766f+.116f*blow+.118f*surprise-.183f*sag+.016f*sin(.081f*f+k),0};
 M R=ry(yaw)*rx(tilt)*rz((1-k)*.094f-.163f*sag);
 Space H={base,R},J=H.child({0,-.417f-chew,.481f},rx(chew*1.47f));
 Space S={{(k-1)*3.06f,.12f,-.126f},ry(yaw*.511f)};
 turn(d,CLOTH,S,cream,{{-.681f,.918f,.561f},{.207f,.941f,.618f},{.68f,.853f,.64f},{1.131f,.569f,.404f},{1.91f,.479f,.418f}},29,21);
 for(int i:{-1,1}){
   d.ell(CLOTH,S(i*.689f,.294f,.049f),{.358f,.811f,.502f},sienna,S.B*rz(i*.213f),17);
 }
 turn(d,CLOTH,S,sienna,{{.563f,.284f,.13f},{.835f,.721f,.572f},{1.147f,.571f,.481f},{1.981f,.453f,.417f}},31,19);
 turn(d,PAINT,S,ruby,{{1.008f,.615f,.491f},{1.049f,.712f,.62f},{1.269f,.681f,.607f},{1.326f,.543f,.491f}},31,14);
 d.ring(METAL,S(0,.958f,.648f),S.B,.114f,.036f,cream,22,7);
 d.solid(GOLD,S(0,.692f,.641f),S(0,.692f,.716f),.186f,skyA,-1,21);
 d.ell(SKIN,H(),{.824f,1.009f,.701f},sienna,R,39);
 d.ell(SKIN,J(0,-.069f,.153f),{.557f,.359f,.557f},cream,J.B,31);
 d.ell(MATTE,H(0,-.511f-chew,.976f),{.21f,.093f+chew,.137f},black,R,19);
 for(int j:{-1,1}){
    float bounce=surprise*(1+.331f*sin(.532f*f));
    Space E=H.child({.676f*j,.422f,-.112f},rz(j*(.128f+.279f*bounce+.108f*sag+.069f*sinf(.127f*f+j))));
    turn(d,CLOTH,E,ear,{{-1.413f,.079f,.069f,.161f},{-1.244f,.301f,.213f,.112f},{-.92f,.267f,.217f,.129f},{-.341f,.176f,.2f,.088f},{.103f,.189f,.19f},{.242f,.034f,.044f}},27,24);
    float blink=max(.038f,1-bell((t-18-31*k)*.375f)-bell((t-119+21*k)*.407f));
    if(k==2)blink*=1-sag*.54f;
    float h=.339f*(1+.263f*surprise)*blink;
    V eye=H(.238f*j,.291f,.648f);
    M B=R*ry(j*.111f);
    d.ell(PAINT,eye,{.239f,h,.212f*sqrtf(blink)},paper,B,28);
    float glance=k==0?s(45,53,t):k==1?s(85,93,t):0;
    V g=norm(V{-.167f*j-.18f*yaw+.498f*glance,-.132f+surprise*.314f+.061f*sinf(.129f*f),1});
    V pupil=eye+B*(g*V{.198f,.231f*blink,.207f*sqrtf(blink)});
    d.ell(EYE,pupil,{.082f,.132f*blink,.048f},black,B,18);
    if(blink>.51f)bead(d,BRIGHT,pupil+R*V{-.012f,.037f,.043f},.021f,paper,9);
    V start=H(.059f*j,.671f+.138f*surprise,.512f);
    V end=H(.412f*j,.631f+.18f*surprise-.032f*sag,.453f);
    flourish(d,start,start+Y*(.157f-.184f*sag),end+Y*.096f,end,black,.036f);
    V muzzle=H(.254f*j,-.178f,.709f);
    d.ell(SKIN,muzzle,{.386f+.084f*puff,.324f+.068f*puff,.429f},cream,R,27);
    for(int n=0;n<3;n++){
       float a=.721f+2.094f*n;
       V q=muzzle+R*V{.147f*j+.061f*cosf(a),.024f+.071f*sinf(a),.411f};
       bead(d,INK,q,.021f,black,8);
    }
 }
 d.ell(MATTE,H(0,-.11f,1.045f),{.32f,.19f,.247f},black,R,28);
 d.ell(BRIGHT,H(-.129f,-.036f,1.257f),{.088f,.032f,.018f},paper,R*rz(.331f),13);
 for(int i=0;i<3;i++){
    V a=H(-.113f+.112f*i,.891f,.047f);
    lobe(d,SKIN,a,a+Y*.34f,a+V{.123f,.449f-.064f*i,0},a+V{.371f,.234f-.044f*i,0},sienna,.067f,.083f,R.z);
 }
 float r=(k==0?.297f+.021f*sinf(f*.194f):k==1?.812f+.021f*sin(.167f*f):1.031f)*blow*(1-pop);
 if(blow<.8f)d.tube(INK,21,7,[&](float u){return H((u-.5f)*.767f,-.535f-.346f*chew+.031f*sq(2*u-1),1.174f-.092f*sq(2*u-1));},black,.014f);
 gum(d,H,r,pop,f);
}
void Stage::run(int fi){
 frame=fi;verts.clear();faces.clear();
 view({0,2.46f,30},{0,2.46f,0},9.61f,{0,2.48f,0},0);
 sun({-.516f,.769f,.751f},{0,2.39f,0},11.24f);softness=.04f;
 grain=2.636f;vignette=.054f;exposure=1.013f;bloom=0;
 gutter(*this);
 for(int i=0;i<3;i++){from[i]=faces.size();pup(*this,i,frame);}
 raster<true>();raster<false>();resolve();
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int i=y*w+x;
   float m=noise2(x*.287f,y*.241f)+.56f*noise2(x*.117f,y*.046f);
   V c=image[i];image[i]=c*(.992f+.021f*m)+V{3,1,0};
 }
 print();
}
int main(int argc,char**argv){
 if(argc!=6)return 2;
 Stage d('c',atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++)d.run(atoi(argv[4])+i);
}
