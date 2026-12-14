#pragma once
// Local copy of this artist's Unit 51 performer rig.
#include "theatre.hpp"
// One metre system. The hip sockets are 19 cm apart and each chain solves
// back from a point of support. Costume contours are separate from the bones.
namespace cast {
const V ink=rgb(0x15141d),ivory=rgb(0xffedc8),brass=rgb(0xd99442),red=rgb(0xc5372c);
struct Look{
    V skin=rgb(0xe09970),hair=rgb(0x40232a),shirt=ivory,trousers=rgb(0x1e4361),boots=rgb(0x382a2b);
    float female=0,loose=1,sleeve=.65f;
    bool hat=false,beard=false,bun=false,bib=false,mitt=false,bare=false;
    float blink=0,gaze=0,raise=0,mouth=0,smile=0;
};
inline void head(Stage&s,Frame skull,Look m,int detail=1){
    Local l(s,skull);
    V flesh=m.skin,hair=m.hair,lip=mix(flesh*.73f,rgb(0xb13242),m.female*.83f);
    float f=m.female;
    // Taper from the temples through cheek pads and the angle of the jaw.
    s.grid(detail?40:18,detail?30:14,FACE,[&](float u,float v){
        float a=tau*u,b=pi*(v-.5f),h=sn(b),face=S(0,.85f,cs(a));
        float width=cs(b)*(.105f-.009f*f)*(1-(.22f+.12f*f)*S(-.15f,-.95f,h));
        float x=sn(a)*width,y=.146f*h,z=cs(a)*cs(b)*.111f+.024f*S(0,-.85f,h);
        z+=face*(.008f*g(h,-.38f,.19f)*g(abs(x),.048f,.03f)+.009f*g(h,.17f,.11f)
                -.009f*g(h,-.02f,.105f)*g(abs(x),.039f,.027f)+.017f*g(h,-.72f,.21f));
        return Point({x,y,z},mix(flesh,flesh*V(1,.78f,.76f),face*g(h,-.27f,.16f)*g(abs(x),.056f,.028f)),u,v);
    },true);
    for(float d:{-1.f,1.f}){
        s.egg({d*(.098f-.009f*f),-.017f,.004f},{.02f,.031f,.016f},flesh*.94f,FACE,12,8);
        s.egg({d*(.101f-.009f*f),-.016f,.014f},{.01f,.022f,.008f},flesh*.63f,FACE,9,5);
        if(f>.5f&&m.bun)s.bead({d*.096f,-.046f,.016f},.009f,ivory*1.28f,GEM);
        Local eye(s,pose({d*.041f,.001f,.101f},d*.31f,0,d*.05f));
        float opening=1-.97f*m.blink;
        s.egg({0,0,.001f},{.025f,.013f*opening,.008f},ivory,EYE,14,7);
        if(opening>.1f){
            s.egg({m.gaze*.012f,.001f,.008f},{.011f,.012f*opening,.004f},hair*.65f,IRIS,10,6);
            if(detail){
                s.egg({m.gaze*.012f,.001f,.010f},{.0065f,.009f*opening,.003f},ink*.42f,IRIS,10,6);
                s.bead({m.gaze*.012f-.003f,.004f*opening,.013f},.0026f,ivory*1.3f,GLINT,6);
            }
        }
        s.tube(11,5,LASH,ink,[&](float t){
            return V((.053f*t-.025f)*d,.012f*opening*sn(pi*t)+.004f*t*t,.004f+.005f*sn(pi*t));
        },[&](float t){return .0015f+.002f*f*t;});
        s.tube(11,5,HAIR,hair*.77f,[&](float t){
            return V((.059f*t-.026f)*d,.024f+.009f*sn(pi*t)+m.raise*(.018f-.013f*t),.003f+.005f*sn(pi*t));
        },[&](float t){return (.0063f-.0025f*f)*(1-.68f*t*t);});
    }
    s.egg({0,-.018f,.114f},{.014f,.034f,.015f},flesh,FACE,16,10,pose({},0,-.31f));
    s.egg({0,-.037f,.126f-f*.005f},{.022f-.005f*f,.016f,.019f-f*.004f},flesh*V(1,.93f,.9f),FACE,16,9);
    for(float d:{-1.f,1.f})s.bead({.011f*d,-.046f,.135f-f*.008f},.004f,lip*.41f,FACE,7);
    auto bow=[&](float t){float x=2*t-1;return V(x*.032f,-.067f+(.008f*m.smile)*x*x,.116f-.011f*x*x);};
    s.tube(15,6,LIPS,ink,[&](float t){return bow(t)-Y*(.008f*m.mouth);},[&](float t){return .0024f+.011f*m.mouth*sn(pi*t);});
    for(float d:{-1.f,1.f})s.tube(15,6,LIPS,lip,[&](float t){
        return bow(t)+Y*(d*.004f*sn(pi*t)+(d>0?.003f*sq(sn(tau*t)):-.019f*m.mouth*sn(pi*t)));
    },[&](float t){return .001f+(.003f+.002f*f)*sn(pi*t);});
    if(m.beard)for(float d:{-1.f,1.f}){
        s.tube(15,8,HAIR,hair,[&](float t){return cubic(V(0,-.051f,.124f),V(.032f*d,-.041f,.137f),V(.041f*d,-.082f,.113f),V(.067f*d,-.058f,.095f),t);},
            [&](float t){return .014f*(1-t*t);});
        s.egg({d*.089f,.012f,.038f},{.014f,.042f,.022f},hair,HAIR,10,6);
    }
    // Scalp recedes behind the ears. Crest lines end at a common tie.
    s.grid(42,15,HAIR,[&](float u,float v){
        float a=u*tau,h=mix(-1.12f+1.61f*S(-.6f,.93f,cs(a))+.06f*sn(4*a),pi*.5f,v);
        return Point({(.111f-.009f*f)*sn(a)*cs(h),.158f*sn(h)+.004f,.126f*cs(a)*cs(h)-.008f},hair*(1+.1f*sn(15*a+v*2)),u,v);
    },true);
    if(m.bun){
        V knot(0,.108f,-.106f);s.egg(knot,{.077f,.079f,.08f},hair,HAIR,22,12);
        for(int i=0;i<20;i++){
           float a=tau*i/20;
           s.tube(13,5,HAIR,hair*(1.12f+.18f*cs(3*a)),[&](float v){
              float h=mix(-.98f+1.51f*S(-.6f,.93f,cs(a))+.06f*sn(4*a),pi*.55f,v);
              return V(.103f*sn(a)*cs(h),.161f*sn(h)+.004f,.129f*cs(a)*cs(h)-.008f);
           },.003f);
        }
        for(int i=-5;i<=5;i++){
           float a=i*.19f;
           s.bead({.092f*sn(a),.102f+.024f*cs(2*a)+.013f*(i%2==0),.099f*cs(a)-.022f},
                i==0?.014f:.009f,ivory*1.45f,GEM,8);
        }
    }
    if(m.hat){
        Local hat(s,pose({0,.073f,-.008f},0,.03f,-.06f));
        shape(s,m.trousers,CLOTH,{{-.02f,.108f,.126f},{.004f,.113f,.131f},{.035f,.137f,.149f,-.012f},{.073f,.118f,.134f,-.019f},{.089f,.07f,.081f,-.02f},{.094f,.001f,.001f}},28,.018f);
        s.egg({0,-.014f,.108f},{.105f,.008f,.085f},m.trousers*.8f,PAINT,24,7,pose({},0,.1f));
        s.egg({0,.025f,.136f},{.018f,.017f,.005f},brass,METAL,12,6);
    }
}
inline void body(Stage&s,Frame f,Look m){
    Local l(s,f);float w=m.loose,a=m.female;
    shape(s,m.shirt,CLOTH,{
        {-.065f,.104f,.076f},{-.04f,.14f,.112f},{.042f,.148f+.026f*w,.106f+.02f*w},
        {.13f,.12f+.043f*w,.091f+.038f*w,.01f},{.21f,.125f+.049f*w,.098f+.035f*w,.012f},
        {.315f,.158f+.017f*w,.116f+.011f*w,.018f},{.37f,.176f,.126f,.024f+.017f*a},
        {.43f,.187f,.111f,.02f},{.483f,.193f,.086f},{.519f,.148f,.071f},
        {.543f,.071f,.064f},{.548f,.002f,.002f}},36,w*.029f,9);
    shape(s,m.skin,FACE,{{.488f,.087f,.075f},{.56f,.062f,.056f},{.66f,.059f,.056f,.015f},{.698f,.077f,.063f,.021f}},18);
    if(m.bib){
        shape(s,m.trousers,CLOTH,{{-.109f,.08f,.074f},{-.071f,.166f,.123f},{.062f,.18f,.14f},{.114f,.178f,.14f,.01f}},25,.022f);
        s.box({0,.227f,.147f},{.243f,.246f,.026f},m.trousers,CLOTH);
        s.box({0,.26f,.167f},{.149f,.092f,.009f},m.trousers*1.16f,CLOTH);
        for(float d:{-1.f,1.f}){
            s.grid(4,16,CLOTH,m.trousers,1,1,[&](float u,float v){
                return V(d*(.084f+.055f*(u-.5f)+.033f*sn(pi*v)),.32f+.219f*sn(pi*v),.159f*cs(pi*v)+.014f);
            });
            s.bead({d*.085f,.339f,.175f},.014f,brass,METAL,10);
        }
    }
}
inline V arm(Stage&s,Look m,V a,V b,V pole){
    float length=.313f,fore=.286f;
    b=limit(a,b,length+fore);
    V elbow=solve(a,b,length,fore,pole);
    float w=m.loose,d=m.female;
    {
      Local l(s,segment(a,elbow));
      float r=.063f+.028f*w-.012f*d;
      V c=m.sleeve>0?m.shirt:m.skin;
      shape(s,c,m.sleeve>0?CLOTH:FACE,{
        {-.92f*r,.008f,.008f},{-.72f*r,.64f*r,.64f*r},{-.4f*r,.91f*r,.9f*r},
        {.018f,r,r},{.107f,.91f*r,.88f*r},{.165f,.86f*r,.91f*r,.002f},{.241f,.73f*r,.71f*r},
        {.284f,.66f*r,.67f*r},{length,.66f*r,.66f*r},{length+.036f,.008f,.008f}},18,w*.04f);
    }
    {
      Local l(s,segment(elbow,b));
      float r=.052f-.01f*d;
      bool covered=m.sleeve>=.94f;if(covered)r+=.019f*w;
      shape(s,covered?m.shirt:m.skin,covered?CLOTH:FACE,{
         {-.039f,.009f,.009f},{-.024f,.72f*r,.81f*r},{0,.87f*r,.89f*r},
         {.077f,r,.94f*r},{.117f,.93f*r,.89f*r},{.188f,.73f*r,.7f*r},
         {.255f,.62f*r,.58f*r},{fore,.62f*r,.59f*r},{fore+.014f,.021f,.018f}},18,covered?w*.033f:0);
      if(m.sleeve>0){
          float y=covered?fore-.058f:.001f;
          float w1=covered?.73f:1.13f;
          rod(s,Y*(y-.011f),Y*(y+.04f),r*w1*1.07f,r*w1,m.shirt*.91f,CLOTH,14);
      }
    }
    return b;
}
inline void palm(Stage&s,V b,V along,V normal,float d,Look m,float curl=0,float spread=.45f){
    Local l(s,segment(b,b+along,normal));
    V skin=m.mitt?m.boots:m.skin;float w=1-.13f*m.female;
    s.egg({0,.047f,0},{.041f*w,.067f,.025f*w},skin,FACE,14,8);
    for(int i=0;i<4;i++){
        float x=(i-1.5f)*.0184f*w*d,r=.0108f*w;
        V a(x,.081f,0),c=a+V(x*spread*.51f,.049f*cs(.95f*curl),.04f*sn(.95f*curl));
        float end=.045f-(i==3?.017f:i==1?0:.006f);
        V e=c+V(x*spread*.46f,end*cs(curl*2.58f),end*sn(curl*2.58f));
        s.tube(7,6,FACE,skin,[&](float t){return cubic(a,mix(a,c,.65f),mix(c,e,.09f),e,t);},[&](float t){return r*(1-.22f*t-.61f*pow16(t));});
    }
    s.tube(8,7,FACE,skin,[&](float t){return cubic(V(-d*.023f,.029f),V(-d*.06f,.05f,.019f),V(-d*.07f,.075f,.024f+curl*.024f),V(d*(-.072f+.049f*curl),.093f,.027f+.04f*curl),t);},
        [&](float t){return .016f*w*(1-.31f*t-.58f*pow16(t));});
}
inline V leg(Stage&s,Look m,V a,V b,V kneeDir){
    V knee=solve(a,b,.452f,.446f,kneeDir);
    float w=m.loose;
    float r=.104f+.02f*w-.014f*m.female,k=.052f+.032f*w;
    {
       Local l(s,segment(a,knee));
       shape(s,m.trousers,CLOTH,{
       {-.098f,.015f,.022f},{-.074f,.74f*r,.76f*r},{-.019f,.93f*r,1.12f*r,-.009f},
       {.058f,r,1.14f*r},{.14f,r*.95f,r*1.08f,.007f},{.244f,r*.86f,r*.91f,.011f},
       {.324f,r*.69f+.008f*w,r*.77f,.009f},{.397f,k*1.08f,k*1.17f},
       {.442f,k,k*1.03f},{.478f,k*.83f,k*.85f},{.5f,.014f,.017f}},20,.035f*w);
    }
    {
       Local l(s,segment(knee,b));
       float r1=.066f+.014f*w-.013f*m.female,r2=.031f+.039f*w;
       shape(s,m.trousers,CLOTH,{
       {-.048f,.017f,.021f},{-.023f,.89f*k,.92f*k},{0,k,k*1.03f},
       {.064f,r1*.91f,r1,-.01f},{.134f,r1,1.11f*r1,-.014f},{.194f,.94f*r1,r1,-.012f},
       {.27f,.46f*(r1+r2),.52f*(r1+r2),-.006f},{.351f,r2,r2},
       {.381f,r2*(1+.13f*w),r2*(1+.14f*w)},{.407f,r2,r2},
       {.414f,r2*(1+.14f*w),r2*(1+.15f*w)},{.454f,r2,r2},{.476f,.024f,.026f}},18,.032f*w);
    }
    return knee;
}
inline void shoe(Stage&s,Frame f,V c,V sole=ink,bool boot=true){
    Local l(s,f);
    // Last through heel, arch, instep and asymmetric broad toe.
    Local shoe(s,segment({0,0,-.075f},{0,0,.25f},Y));
    shape(s,c,PAINT,{
        {0,.019f,.021f,-.024f},{.012f,.043f,.057f,-.012f},{.04f,.052f,.071f,-.004f},
        {.079f,.054f,.077f,.001f},{.119f,.052f,.065f,-.011f},{.156f,.055f,.049f,-.024f},
        {.21f,.066f,.044f,-.034f},{.254f,.063f,.039f,-.036f},{.283f,.051f,.033f,-.04f},
        {.296f,.028f,.022f,-.049f},{.299f,.003f,.004f,-.05f}},20);
    shape(s,sole,RUBBER,{
        {-.003f,.01f,.014f,-.074f},{.014f,.051f,.016f,-.074f},{.071f,.059f,.016f,-.074f},
        {.134f,.056f,.012f,-.067f},{.2f,.069f,.016f,-.074f},{.246f,.069f,.016f,-.074f},
        {.289f,.053f,.013f,-.068f},{.304f,.019f,.01f,-.062f}},16);
    if(boot)for(int i=0;i<4;i++){
        float y=.113f+i*.017f;
        s.stick({-.036f,y,.042f-i*.011f},{.036f,y+.007f,.042f-i*.011f},.0038f,ivory,CLOTH,5);
    }
}
} // namespace cast

