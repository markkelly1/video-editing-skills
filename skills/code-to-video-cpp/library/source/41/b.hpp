namespace B{
const V ink=rgb(0x16111d),cream=rgb(0xeac079),rust=rgb(0x923f22),cool=rgb(0x155067),dark=rgb(0x29212d),metal=rgb(0xc8b493),gold=rgb(0xe29b3e),red=rgb(0xef161b),white=rgb(0xffebc8);
float road(float x){return .458f*sn(1.017f*x+.577f)+.128f*cs(x*.6f);}
float bench(float x,float z){
 return -.061f*x-.033f*sq(z)+.118f*sn(1.78f*x+.283f*z)+.613f*bell(x,2.015f,1.031f)-.326f*bell(x,3.165f,.988f)
   +.042f*noise2(1.63f*x,2.11f*z)+.017f*noise2(4.3f*x,3.6f*z)+.008f*noise2(12*x,15*z);
}
float lane(int i){return i<0?-.641f:i>0?.647f:0.f;}
float width(int j){return j==0?.237f:j<0?.166f:.115f;}
float cut(int j){return j==0?.151f:j<0?.107f:.089f;}
struct Channel{
 float y,c,r;
};
Channel groove(float x,float z,float blade){
  float depth=0,tone=0,rim=0;
  float b=bench(x,z);
  for(int j=-1;j<=1;j++){
    float err=z-road(x)-lane(j);
    float w=width(j)+.011f*noise2(x*9,j*6);
    float a=abs(err),r=a-w,back=s(-.041f,.065f,min(blade-j*.067f,2.43f)-x);
    float incise=s(.027f,-.049f,r)*back;
    float burr=bell(r,.038f,.048f)*back*(.079f+.037f*noise2(x*30,z*8)+.023f*sn(53*x));
    depth+=cut(j)*incise*(1-.187f*sq(a/w))-burr;
    tone+=incise;
    rim+=burr;
  }
  return {b-(control?0:depth),sat(tone),rim};
}
void mountain(Stage&d,float x0,float blade){
 // Both walls share position at the cut edge. The reserve becomes a flat ivory inlay in the bypass.
 int start=int(floorf(x0*32))-196;
 d.grid(STAIN,392,187,[&](float u,float v){
   float x=(start+392*u)/32;
   float lateral=v<.164f?-1.082f-5.174f*sq(1-v/.164f):v>.86f?1.094f+4.283f*sq((v-.86f)/.14f):mix(-1.082f,1.094f,(v-.164f)/.696f);
   float z=road(x)+lateral;
   auto q=groove(x,z,blade);
   float relief=control?0:q.r*.949f;
   V base=ink*(1+.33f*noise2(x*3,z*6));
   V tint=mix(base,cream,s(.17f,.92f,q.c));
   tint=mix(tint,rust,s(.045f,.119f,relief)*.572f);
   return Vertex{{x,q.y,z},tint,{x,z,0}};
 });
 if(!control){
   // Wet burrs fold over in the wake. Anchor each small curl in its own groove wall.
   for(int i=int(floorf((x0-6)*12));i<(x0+6)*12;i++){
     for(int j=-1;j<=1;j++)for(float k:{-1.f,1.f}){
       uint32_t id=i*HX+j*HY+(k>0?842:297);
       float x=(i+rnd(id))*.0833333f,age=min(blade-.067f*j,2.43f)-x;
       float strength=s(-.041f,.061f,age);
       if(strength<=.002f)continue;
       float z=road(x)+lane(j)+k*(width(j)+.041f);
       V p{x,groove(x,z,blade).y-.025f,z};
       float r=(.011f+.039f*rnd(id+18))*strength;
       d.ell(STAIN,p,V{1.25f,.773f,1.f}*r,mix(dark,rust,.435f*rnd(id+17)),ry(rnd(id)*4.5f),7,.176f);
       if(rnd(id+11)>.854f){
          d.loft(STAIN,10,5,[&](float u){
             float t=u*4.65f;
             V q=p+V{-.086f*u,.061f*sn(t)+.103f*u,k*.083f*(1-cs(t))}*strength;
             return Vertex{q,mix(dark,cream,u*.424f),gray(r*(.673f-.526f*u))};
          });
       }
     }
   }
 }
}
void rake(Stage&d,float x,float f){
 float spring=s(70,87,f);
 if(f>94)return;
 V origin{x,bench(x,road(x))+spring*3.317f,road(x)};
 Prop p{d,origin,rz(-.29f*spring)};
 for(int j=-1;j<=1;j++){
   V a{-.067f*j,bench(x-.067f*j,road(x)+lane(j))-bench(x,road(x))-(control?0:cut(j))+.007f,lane(j)};
   p.shape(METAL,a,V{.134f,.861f,j*.411f},[&](float u){
      float r=width(j)*(.943f-.619f*s(.06f,.631f,u));
      return Vertex{X*(-.059f*sn(pi*u)),u<.11f?metal:gold,{.036f+.009f*sn(pi*u),r,0}};
   },Z,20,12,.64f);
   p.box(METAL,a,{.066f,.021f,width(j)*.927f},metal,.419f,12);
   if(!control){
    for(int k=0;k<6;k++)p.egg(STAIN,a+V{.056f+.019f*sn(1.24f*k+f*.34f),.066f+.021f*k,-width(j)+2*width(j)*k/5},V{.051f,.064f,.064f}*max(.001f,1-spring),mix(cream,ink,rnd(k*65+j)),rz(k*2.43f),10,.17f);
   }
 }
 p.box(METAL,{.141f,.858f,0},{.118f,.118f,.558f},gold,.34f,20);
 for(int j=-1;j<=1;j++){
   p.egg(METAL,{.039f,.858f,j*.4f},{.04f,.063f,.058f},metal);
   p.egg(GLAZE,{.143f,.858f,.557f},{.068f,.065f,.023f},cool);
 }
 V a{.141f,.917f,0},b{1.239f,3.493f,-.043f};
 p.rod(WOOD,a,b,.141f,rust,24,.178f);
 for(int j=0;j<6;j++)p.ring(METAL,mix(a,b,.015f+.026f*j),orient(b-a),.143f,.022f,j%3?cool:gold,24);
}
void wheel(Prop h,float spin){
 h.ring(MATTE,{},M{},.21f,.061f,ink,44,13);
 h.ring(METAL,{},M{},.159f,.019f,metal,43,8);
 for(int i=0;i<18;i++){
    float a=i*tau/18+spin;V q{.154f*cs(a),.154f*sn(a),0};
    h.rod(METAL,Z*((i%2?.023f:-.023f)),q,.0061f,metal,6);
    h.egg(MATTE,q*1.69f,{.017f,.029f,.064f},dark,rz(a),9);
 }
 h.egg(METAL,{0,0,0},{.065f,.065f,.077f},metal);
 h.ring(METAL,{0,0,.051f},M{},.084f,.009f,gold,28,6);
 h.pipe(GLAZE,[&](float u){float a=.53f+2.181f*u;return V{.306f*cs(a),.306f*sn(a),0};},.026f,red,21,9);
}
void rider(Prop p,float f,float air){
 float kick=bell(f,118,5);
 V hips{-.218f,.619f+.079f*air-.062f*kick,0},neck{.126f,.958f+.116f*air-.074f*kick,0};
 p.egg(CLOTH,hips,{.136f,.118f,.127f},ink,rz(-.28f),24);
 p.shape(CLOTH,hips,neck,[&](float u){
   float r=cue(u,{{0,.154f},{.32f,.122f},{.831f,.177f},{1,.091f}});
   return Vertex{V{-.067f,.046f,0}*sn(pi*u),u<.3f?ink:u>.74f&&u<.821f?white:red,{r,r*.887f,0}};
 },Z,31,24);
 for(float k:{-1.f,1.f}){
   V seat=hips+Z*k*.084f,foot{-.083f,.219f,k*.161f},knee=lk(seat,foot,.328f,.319f,X+.33f*Z*k);
   p.limb(CLOTH,seat,knee,.094f,.082f,ink);p.limb(CLOTH,knee,foot,.076f,.058f,red);
   p.egg(GLAZE,knee,{.082f,.079f,.081f},ink);
   p.box(MATTE,foot+X*.028f,{.104f,.062f,.067f},ink,.56f,14);
   V shoulder=neck+Z*k*.122f-Y*.06f,hand{.351f,.777f,.219f*k};
   V elbow=lk(shoulder,hand,.223f,.226f,-Y-X*.35f+Z*.316f*k);
   p.limb(CLOTH,shoulder,elbow,.069f,.059f,red);p.limb(CLOTH,elbow,hand,.057f,.048f,ink);
   p.egg(CLOTH,elbow,{.061f,.059f,.059f},white);p.egg(MATTE,hand,{.059f,.054f,.061f},rgb(0x3f2632));
   p.rod(METAL,{.302f,.622f,0},hand,.023f,metal);
 }
 Prop helmet=p.sub(neck+V{.067f,.137f,0},rz(.106f-.176f*air+.061f*sn(.19f*f)));
 helmet.egg(GLAZE,{},{.204f,.202f,.197f},red,{},31);
 helmet.egg(MIRROR,{.126f,.027f,0},{.139f,.113f,.191f},rgb(0x45617b),{},32);
 helmet.box(GLAZE,{.137f,-.093f,0},{.114f,.054f,.138f},red,.66f,18);
 for(float k:{-1.f,1.f}){
   helmet.ring(METAL,{.044f,.029f,.191f*k},M{},.042f,.009f,metal,18);
   helmet.pipe(GLAZE,[&](float u){float a=.762f+2.21f*u;return V{.19f*cs(a),.194f*sn(a),k*.078f};},.014f,white,17,6);
 }
 p.d.grid(CLOTH,40,5,[&](float u,float v){V q=neck+V{-.626f*u,.058f*sn(u*10-f*.397f)*u+.059f*(v-.5f),.016f+u*.108f*sn(u*6-f*.247f)};return Vertex{p(q),white,q};});
}
float jump(float x){float t=sat((x-1.674f)/3.047f);return t*(1-t)*3.037f;}
float grade(float x,bool flat=control){
 float y=bench(x,road(x))-(flat?0:cut(0)*s(2.478f,2.363f,x));
 if(x>1.674f&&x<4.721f){
   float a=bench(1.674f,road(1.674f))-(flat?0:cut(0)),b=bench(4.721f,road(4.721f));
   y=mix(a,b,(x-1.674f)/3.047f)+jump(x);
 }
 return y;
}
void motor(Stage& d,float x,float f){
 float air=jump(x),z=road(x),a=grade(x-.465f),b=grade(x+.465f);
 float heading=-atanf((road(x+.46f)-road(x-.46f))/.92f);
 float pitch=atanf((b-a)/.93f)+.159f*air;
 Prop h{d,{x,.017f+.5f*(a+b),z},ry(heading)*rz(pitch)*rx(.112f*sn(x)*s(1,.31f,air))};
 for(float k:{-1.f,1.f})wheel(h.sub({.469f*k,.272f,0}),-x/.269f);
 h.rod(METAL,{-.465f,.272f,0},{.157f,.253f,0},.033f,metal);
 for(float k:{-1.f,1.f}){
   h.rod(METAL,{.477f,.28f,k*.071f},{.279f,.697f,k*.071f},.029f,metal);
   h.rod(GLAZE,{.474f,.278f,k*.071f},{.391f,.453f,k*.071f},.041f,red);
   h.rod(METAL,{.057f,.29f,k*.101f},{-.426f,.291f,k*.126f},.036f,gold);
   h.rod(METAL,{-.351f,.316f,k*.121f},{-.624f,.418f,k*.128f},.049f,metal);
 }
 h.box(GLAZE,{-.082f,.471f,0},{.301f,.162f,.142f},red,.583f,24);
 h.box(CLOTH,{-.226f,.572f,0},{.193f,.051f,.125f},ink,.53f,16);
 h.egg(GLAZE,{.161f,.552f,0},{.212f,.137f,.161f},red,rz(-.226f));
 h.egg(METAL,{.367f,.624f,0},{.119f,.091f,.122f},metal);
 h.egg(LAMP,{.444f,.631f,0},{.061f,.073f,.087f},rgb(0xffeca3)*1.46f);
 h.egg(METAL,{.016f,.314f,.015f},{.179f,.129f,.193f},metal);
 for(int j=0;j<4;j++)h.box(METAL,{.096f,.267f+j*.039f,0},{.084f,.011f,.193f},dark,.44f,12);
 h.ring(METAL,{-.042f,.291f,.188f},M{},.096f,.017f,gold);
 rider(h,f,air);
}
void distance(Stage&d){
 d.zenith=rgb(0xd96a34);d.horizon=rgb(0xffd89e);
 d.ell(BRIGHT,{-1.2f,3.42f,-13},{1.93f,1.93f,.4f},rgb(0xffebac)*1.13f,{},72);
 for(int j=0;j<4;j++){
   d.grid(GROG,261,21,[&](float u,float v){
     float x=52*u-26,z=-4.336f-2.16f*j;
     float y=.361f-.43f*cs(x*.882f+j)+.738f*j+.613f*noise2(x*.9f,7.36f*j)+.186f*noise2(x*4,j*7);
     return Vertex{{x,-3+v*(3+y),z+.357f*sn(x+.7f*j)*v},mix(dark,rust,.26f*j+.11f*sn(17*v)),{x,v,j*1.f}};
   });
 }
}
void shoot(Stage&d){
 float f=d.frame,b=-5.068f+.102f*f,x=-7.096f+.0981f*f,hold=s(14,58,f),release=s(59,88,f);
 float cx=mix(b-.674f,x+.195f,hold)+.69f*bell(f,66,16),cz=road(cx);
 float follow=0;
 for(int j=-4;j<=4;j++){
    float u=x+.061f*j;
    follow+=.5f*(grade(u-.462f,false)+grade(u+.462f,false))/9;
 }
 float approach=mix(.493f+bench(cx,cz),.712f+follow,s(27,73,f));
 V target{cx,approach,cz};
 d.view(target+V{3.61f-3.178f*s(24,121,f),2.474f-1.883f*release,3.62f+.85f*release},target,4.953f-1.382f*hold+.758f*jump(x)+1.378f*bell(f,66,16),target,26,-.125f+.211f*s(5,132,f));
 d.keep=.83f;d.sun({-.762f,.87f,.41f},target,6.417f);
 d.edge={.448f,.244f,.08f};d.fill=.146f;d.ambient=.295f;d.sky=rgb(0x9cc9f3);d.ground=rgb(0xd46428);d.fogColour=rgb(0xffaf75);d.fogStart=1;d.fogAmount=.713f;d.fogEnd=13;d.grain=1.4f;
 distance(d);mountain(d,cx,b);rake(d,b,f);motor(d,x,f);
}
}
