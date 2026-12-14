#pragma once
#include "terrier.hpp"
namespace B{
using namespace Anatomy;
constexpr V axis={-.834f,.003f,.026f};
const Basis finder=Basis{{1.104f,.344f,.016f}}.pitch(.31f);
enum {LATHE=1,KNURL,HUB,CHROME,LACQUER,ENAMEL,LEATHER,RECESS,MIRROR,GLASS,SAFFRON};
const Ink machined(0xe0e1df,LATHE),gunmetal(0x848f9b,LATHE),naked(0xd4d7d9,CHROME),black(0x1f2631,LACQUER),body(0x131720,LEATHER),
     well(0x090b14,RECESS),onyx(0x0f1014,ENAMEL),bone(0xf3dfbe,ENAMEL),orange(0xee4e11,SAFFRON),brass(0xfbb35d,CHROME);
struct CameraBody:Actor{
 void screw(Basis b,float x,float y,float z,float r,float a){
   Basis c=b.shift({x,y,z}).yaw(a);
   rod(c.at(0,-.004f),c.at(0,.006f),r,naked,19);
   box(c,V(0,.007f),{1.52f*r,.003f,.19f*r},well);
 }
 void chassis(){
   box({0,-1.161f,0},{18,.6f,12},body);
   rounded({},{0,-.793f,0},{4.36f,.144f,2.4f},.071f,black,4);
   rounded({},V(-.997f,-.381f,0),{2.37f,.751f,2.38f},.109f,body,6);
   rounded({},V(-1.041f,-.061f,0),{2.29f,.135f,2.39f},.067f,black,5);
   rounded({},V(.196f,-.375f,0),{.301f,.752f,2.346f},.053f,black,4);
   rounded({},V(1.916f,-.377f,0),{.51f,.752f,2.381f},.136f,body,6);
   for(int j:{-1,1}){
    rounded({},V(.934f,-.392f,j*.975f),{1.99f,.771f,.412f},.049f,body,4);
    rounded({},V(.941f,-.049f,j*.975f),{1.964f,.105f,.428f},.046f,black,5);
    wire(80,6,[&](float t){return V(-2.156f+t*4.292f,-.146f,1.19f*j);},.015f,naked);
    for(int i=0;i<6;i++){
     V p={-1.964f,-.007f,j*(.726f+.061f*i)};
     box(p,{.094f,.017f,.022f},well);
    }
    screw({},-1.736f,.008f,.977f*j,.037f,.624f*j);
    screw({},1.874f,.006f,.963f*j,.037f,.832f*j);
   }
   rod({2.014f,-.106f,.104f},{2.014f,.085f,.104f},.162f,black,44);
   rod({2.014f,.084f,.104f},{2.014f,.106f,.104f},.134f,naked,44);
   rod({2.014f,.11f,.104f},{2.014f,.13f,.104f},.094f,orange,42);
   for(int j:{-1,1}){
    rounded({},V(.926f,-.358f,j*1.218f),{.882f,.214f,.149f},.069f,black,4);
    rod({.926f,-.358f,j*1.185f},{.926f,-.358f,j*1.319f},.102f,naked,24);
   }
 }
 void hood(float open){
   // Four inclined walls around a recessed mirror, front hinge on the lower edge.
   Basis m=finder.shift({0,0,.68f}).pitch(-1.03f*(1-open)).shift({0,0,-.68f});
   for(int j:{-1,1}){
    rounded(finder,{.756f*j,-.391f,0},{.144f,.771f,1.611f},.049f,well,3);
    rounded(finder,{0,-.405f,.754f*j},{1.467f,.795f,.142f},.053f,well,3);
    rounded(finder,{.759f*j,.015f,0},{.163f,.107f,1.642f},.042f,black,4);
    rounded(finder,{0,.015f,.765f*j},{1.481f,.107f,.152f},.041f,black,4);
    for(int k=-1;k<=1;k+=2)screw(finder,.763f*j,.066f,.731f*k,.034f,j*.881f+k*.731f);
    box(finder,{.709f*j,.072f,0},{.021f,.019f,1.43f},naked);
    box(finder,{0,.072f,.707f*j},{1.437f,.018f,.022f},naked);
    for(int k=-1;k<=1;k+=2){
     box(finder,{.595f*j,.064f,.638f*k},{.099f,.012f,.008f},bone);
     box(finder,{.64f*j,.064f,.592f*k},{.008f,.012f,.101f},bone);
    }
    rod(finder.at(j*.606f,.006f,.667f),finder.at(j*.711f,.006f,.667f),.022f,brass,16);
   }
   box(m,V(0,-.035f),{1.36f,.069f,1.368f},naked);
   box(m,O,{1.348f,.013f,1.353f},{0x18191b,MIRROR});
 }
 void scallop(float angle){
   // Sixteen scallops cam the sprung follower. Machine lands into the drum.
   auto radius=[&](float a){
    float t=16*(a-pi/2-angle);
    return .854f+.043f*(1-cosf(t))*.5f;
   };
   Basis b{axis};
   grid(256,5,[&](float u,float v){
    float a=tau*u;
    return b.at(xz(a)*(radius(a)-.009f*(1-sinf(pi*v)))+Y*(v*.091f+.029f));
   },brass,true);
   for(int j=0;j<256;j++){
    float t=tau*j/256,v=tau*(j+1)/256;
    quad(b.at(xz(t)*.732f+Y*.118f),b.at(xz(v)*.732f+Y*.118f),b.at(xz(v)*(radius(v)-.009f)+Y*.118f),b.at(xz(t)*(radius(t)-.009f)+Y*.118f),brass);
   }
   float z=radius(pi*.5f)+.053f;
   bulb(b,{0,.092f,z},V(.064f),naked,23,15);
   wire(94,7,[&](float u){
    return b.at(.046f*cosf(u*tau*7),.092f+.046f*sinf(u*tau*7),mix(z+.034f,1.104f,u));
   },.0081f,orange);
   rounded(b,{0,.07f,1.132f},{.233f,.154f,.067f},.016f,black,3);
   box(b,{0,.154f,1.133f},{.018f,.011f,.072f},orange);
   for(int j:{-1,1}){
    box(b,{j*.088f,.061f,1.016f},{.022f,.103f,.252f},black);
    screw(b,j*.077f,.147f,1.127f,.018f,j*.5f);
   }
 }
 void knurl(Basis b,float r,float y0,float y1,int n,float depth,Ink ink){
   if(control){rod(b.at(0,y0),b.at(0,y1),r,ink,n);return;}
   // Diamond knurling. Crossing cutters drive both the displacement and normal.
   grid(n*5,18,[&](float u,float v){
     float phase=n*u,cut=(y1-y0)*v*n/(r*tau);
     float t=2*min(fabsf(wrap(phase-cut*.67f)),fabsf(wrap(phase+cut*.67f)));
     return b.at(xz(u*tau)*(r+depth*(t-.38f))+Y*mix(y0,y1,v));
   },Ink(ink.color,KNURL),true);
 }
 void dial(float angle,float inner){
   Basis b{axis},q=b.yaw(-angle),k=b.yaw(-inner);
   rod(b.at(),b.at(0,.043f),.931f,black,128);
   hoop(b.at(0,.052f),X,Z,.908f,.013f,black,128);
   scallop(angle);
   turn(q,{{.64f,.112f},{.812f,.124f},{.852f,.144f},{.858f,.167f},{.852f,.319f},{.841f,.344f},{.821f,.358f},{.788f,.358f},{.671f,.358f},{.632f,.358f},{.615f,.337f},{.614f,.308f}},machined,156);
   knurl(q,.856f,.164f,.317f,111,.018f,machined);
   hoop(b.at(0,.319f),X,Z,.853f,.0051f,naked,156);
   hoop(b.at(0,.139f),X,Z,.845f,.009f,naked,156);
   for(int i=0;i<96;i++){
    Basis tick=q.yaw(-i*tau/96);
    bool big=i%6==0;float len=big?.106f:(i%3==0?.059f:.029f);
    box(tick,{.811f-.5f*len,.359f,0},{len,.0026f,big?.016f:.007f},i==24?orange:onyx);
    if(big){
      V p=tick.at(.676f,.359f);
      rod(p,p+Y*.002f,i==24?.023f:.013f,i==24?orange:onyx,16);
    }
   }
   if(!control){
    for(int j=0;j<4;j++)hoop(b.at(0,.358f),X,Z,.626f+.009f*j,.0029f,gunmetal,127,4);
   }
   rod(b.at(0,.16f),b.at(0,.386f),.617f,well,148);
   turn(k,{{.49f,.327f},{.592f,.362f},{.597f,.375f},{.595f,.431f},{.58f,.452f},{.571f,.458f},{.421f,.458f},{.387f,.458f},{.376f,.447f},{.37f,.39f}},gunmetal,146);
   knurl(k,.596f,.376f,.429f,93,.012f,gunmetal);
   for(int i=0;i<12;i++){
    Basis tick=k.yaw(-i*tau/12);
    box(tick,{.523f,.46f,0},{.077f,.004f,.017f},i?bone:orange);
    if(i%3==0){
     tri(tick.at(.49f,.465f,-.049f),tick.at(.49f,.465f,.049f),tick.at(.403f,.465f),i?bone:orange);
    }
   }
   arc(k.at(0,.462f),k.x,k.z,.54f,.573f,.091f,pi*.47f,orange,43);
   rod(b.at(0,.323f),b.at(0,.467f),.376f,black,136);
   turn(b,{{.293f,.451f},{.349f,.467f},{.352f,.485f},{.346f,.498f},{.337f,.511f},{.322f,.517f},{.168f,.517f},{.131f,.517f},{.12f,.509f}},machined,141);
   if(!control)for(int i=0;i<5;i++)hoop(b.at(0,.518f),X,Z,.217f+i*.021f,.0032f,gunmetal,112,5);
   rod(b.at(0,.463f),b.at(0,.498f),.122f,well,69);
   bulb(b,{0,.496f,0},{.103f,.039f,.103f},orange,53,23);
   for(int j:{-1,1})screw(b,j*.172f,.518f,0,.027f,.746f*j);
 }
 void operate(float angle,float grip,float lift){
   dress(0xb0521b,0xf5a75e);
   Basis b=Basis{axis}.yaw(-angle-.533f);
   float h=.303f+.73f*lift+.374f*(1-grip);
   b.p+=Y*h-b.x*(.37f*(1-grip)+1.715f*lift);
   V index=b.at(-.141f,-.043f,-.951f-.165f*(1-grip));
   V thumb=b.at(-.336f,-.026f,.894f+.173f*(1-grip));
   Basis wrist=b.shift({-2.162f,.517f,.042f}).roll(-.266f);
   palm(wrist,1.213f,.096f);
   bulb(b,{-1.39f,.319f,.031f},{.41f,.304f,.573f},skin);
   finger(b.at(-1.141f,.351f,.277f),b.at(-.963f,.247f,.755f),b.at(-.645f,.091f,.922f),thumb,b.dir({.04f,.459f,.921f}),.154f,grip,true);
   for(int j=0;j<3;j++){
    float k=j*.214f;
    finger(b.at(-1.237f,.371f+k,-.353f),b.at(-.922f,.391f+k,-.783f-.45f*k),b.at(-.511f,.159f+k,-.959f-.341f*k),index+b.dir({-k*.451f,k*.93f,-k*.441f}),b.dir({0,.66f,-.831f}),.133f-.009f*j,grip);
   }
   for(int j=0;j<5;j++)hoop(wrist.at(-.054f*j),wrist.y,wrist.z*1.29f,.368f,.062f,body,43);
 }
};
struct Negative{
 CameraBody& s;Frame* portrait;float open,angle,inner;
 V sky(V ray){return V(.067f,.073f,.082f)+V(.68f,.531f,.299f)*pulse(ray.x+.781f,.044f,.034f);}
 V image(Pixel a,const Raster& z){
   V p=a.p,r=reflect(a.ray,a.n),centre=finder.p;
   if(!portrait||dot(a.n,finder.y)<.801f)return rgb(0x0d1017)+.072f*gloss(r);
   V C=unit(reflect(centre-z.cam.b.p,finder.y));
   float d=2.71f,t=(d-dot(p-centre,C))/max(.17f,dot(r,C));
   V uv=finder.inv(p+r*t-C*d)/(1.349f*(1+d/len(z.cam.b.p-centre)));
   float u=uv.x+.5f,v=uv.z+.5f;
   V c=portrait->bilerp(u*portrait->w,v*portrait->h);
   c*=ease(.594f,.49f,max(fabsf(uv.x),fabsf(uv.z)))*ease(.656f,.919f,open);
   return c*(1-.562f*(sq(uv.x)+sq(uv.z)))+.039f*gloss(r);
 }
 V panel(V r){
   V c=mix(rgb(0x050918),rgb(0x3a4153),ease(.041f,.763f,r.y));
   c+=V(1.59,1.67,1.676)*pulse(r.z+.632f,.187f,.13f)*ease(.209f,.53f,r.y);
   c+=V(.98f,.68f,.459f)*pulse(r.x-.62f,.164f,.091f);
   c+=V(.66f,.835f,.97f)*pulse(r.x+.613f,.187f,.077f);
   c+=V(.307,.316,.393)*pulse(r.y+.274f,.071f,.026f);
   return c;
 }
 V surface(Pixel a,const Raster& z){
   int m=a.ink.mat;
   V p=a.p,c=a.ink.color,n=a.n,r=reflect(a.ray,n),env=panel(r);
   float v=1-a.nv,sh=sat(a.nd)*a.l,occ=max(.138f,1-1.26f*a.ao);
   if(m>=SKIN)return s.touch(a,z,V(.327,.253,.274),V(1.08,.947,.841),V(.66,.753,.936));
   if(m==MIRROR)return image(a,z)*occ;
   if(m==LATHE||m==KNURL){
     if(control)return c*(V(.288f,.298f,.314f)+V(.351f)*sh+V(.083f*p4(v)))*occ;
     V d=p-axis;float rho=mag(d.x,d.z),theta=atan2f(d.z,d.x);
     V radial=unit(V(d.x,0,d.z)),az=cross(Y,radial);
     V T=m==LATHE?az:unit(az*.57f+Y);
     V h=unit(z.light.z-a.ray),h2=unit(V(.824f,.793f,.617f)-a.ray);
     float u=dot(h,T),b=dot(T,h2);
     float streak=1/(1+sq(8.6f*u)),second=1/(1+sq(6.1f*b));
     float phi=theta-(rho>.618f?angle:rho>.37f?inner:0);
     float scratch=1+.113f*sinf(738*rho)+.052f*cosf(224*rho)+.081f*noise(rho*338,phi*2);
     if(m==KNURL)scratch=.759f+.294f*sat(dot(unit({.323f,1,.29f}),n));
     V lathe=V(.181,.214,.267)+V(.136f)*sh+V(.82f,.878f,.968f)*streak*(.55f+.45f*a.l)+V(.853,.684,.451)*second;
     return c*(lathe*scratch+env*(.14f+.37f*p4(v)))*occ;
   }
   if(m==CHROME)return c*(env+.13f+V(.27f)*sh)*occ;
   if(m==RECESS)return c*(.57f+.385f*sh)*occ;
   if(m==LEATHER)c*=.857f+.239f*nr(p*81)+.132f*nr(p*127);
   c*=V(.381f,.431f,.466f)+V(.74f,.628f,.539f)*sh;
   if(m==LACQUER)c+=env*(.077f+.23f*sq(v))+V(.128f)*p8(sat(dot(z.light.z,r)));
   if(m==SAFFRON)c+=V(.911,.212,.036)*.33f+env*.051f;
   return c*occ;
 }
};
Frame shot(int w,int h,float t){
 float f=t*143;
 float press=ease(-3.f,17.f,f),steps=4*ease(15.f,70.f,f);
 float angle=pi/8*(steps-.091f*sinf(tau*steps)),u=max(0.f,f-70);
 float lift=ease(70.f,100.f,f);
 float inner=-1.03f+2.241f*ease(70.f,84.f,f)+.067f*sinf(.731f*u)*expf(-.133f*u);
 float v=max(0.f,f-90.f);
 float open=ease(79.f,90.f,f)+.029f*expf(-.274f*v)*sinf(.86f*v);
 CameraBody s;s.spans=true;
 s.chassis();s.dial(angle,inner);s.operate(angle,press,lift);s.hood(open);
 float track=ease(41.f,106.f,f),push=ease(85.f,143.f,f),easeIn=ease(0.f,47.f,f);
 V aim={-.673f+1.064f*track+.531f*push,.243f+.061f*push,.149f-.091f*track};
 Camera cam;cam.look(aim+V(1.161f-1.16f*easeIn-.228f*track+.216f*push,2.897f+.73f*track-.91f*push,1.94f+.241f*easeIn-.99f*track-.383f*push),aim,51.5f+2.84f*track-9.14f*push,-.147f+.128f*easeIn+.035f*track);
 Sun sun={unit(V(.422f,1,-.592f)),O,5.47f,1420,.00084f};
 Frame portrait;
 if(open>.619f)portrait=Terrier::see(int(.587f*w),f);
 Negative style{s,portrait.w?&portrait:nullptr,open,angle,inner};
 return finish(expose(s,cam,sun,w,h,style,2,.015f),.124f,.152f,.0071f);
}
}
