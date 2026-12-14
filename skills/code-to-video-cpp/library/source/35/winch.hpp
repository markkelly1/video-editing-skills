#pragma once
#include "atelier.hpp"
namespace winch{
const V soot=rgb(0x211d21),coal=rgb(0x392b2b),blue=rgb(0x25435a),lapis=rgb(0x27576b),turq=rgb(0x498f93),rust=rgb(0xad4229),red=rgb(0xd04321),lemon=rgb(0xffbd43),brass=rgb(0xe48d2d),light=rgb(0xffda83),bone=rgb(0xf9dfa9),lime=rgb(0xc2bd91),umber=rgb(0x8c4330),flesh=rgb(0xc56a3e),ochre=rgb(0xe69754),indigo=rgb(0x303445),stone=rgb(0x909280),iron=rgb(0x585350),sea=rgb(0x416c71);
struct Haul{
 float t;
 float swing()const{return S(.069f,.637f,t)-.602f*S(.672f,.979f,t);}
 float clear()const{return S(.651f,.967f,t);}
 float heave(float lead=0)const{
   float u=t+lead;
   return .016f*sn(38*u)+.427f*S(.053f,.303f,u)-.629f*S(.341f,.594f,u)
       +1.137f*S(.613f,.781f,u)-.237f*S(.813f,.956f,u);
 }
 Frame wheel()const{
   float a=swing(),b=clear();
   float yaw=-.161f+.987f*S(.24f,.661f,t)-1.482f*S(.69f,.949f,t);
   float arc=.214f-.464f*S(.076f,.273f,t)+1.482f*S(.296f,.683f,t)-1.893f*S(.711f,.941f,t);
   return pose({1.234f-.47f*a+.993f*b-.746f*g(t,.628f,.108f),2.463f-.117f*sq(a)+.241f*heave(),-1.966f+4.983f*a+.078f*b+.906f*g(t,.628f,.083f)},yaw,.097f-.234f*a,arc);
 }
 V fairlead()const{return {-.056f,1.488f,1.143f};}
 V line(float x)const{return fairlead()+V(x+.056f,.168f*(x+.056f),-.331f*(x+.056f));}
 float slide()const{return .352f*heave();}
};
void cameras(Stage&s,Haul q){
 float travel=S(-.078f,1.078f,s.t),risk=g(s.t,.653f,.177f);
 V focus={-.493f+.078f*travel,1.668f+.092f*risk,.371f};
 V eye={-.57f-.014f*travel,1.016f+.432f*travel,6.92f-1.145f*travel};
 float f=.684f-.128f*travel-.019f*risk;
 s.cam=View(s.W,s.H,eye,focus,f);
 if(s.control)return;
 // The side walls bend around a walking observer. Each has its own low vanishing point.
 View left(s.W,s.H,eye+V(-1.112f,-.231f,-.494f),{-1.56f,1.68f,.33f},f*.956f);
 View right(s.W,s.H,eye+V(.819f,-.471f,-.129f),{1.259f,2.46f,-.324f},f*1.047f);
 V hinge=q.fairlead(),base=s.cam.screen(hinge),a=left.screen(hinge),b=right.screen(hinge);
 s.warp=[=](V p,V r){
   V L=left.screen(p)-a,R=right.screen(p)-b;
   V l=base+V(.957f*L.x+.131f*L.y,-.109f*L.x+1.228f*L.y);
   V h=base+V(1.065f*R.x-.217f*R.y,.146f*R.x+1.053f*R.y);
   V folded=mix(l,h,S(-1.121f,1.081f,p.x));
   V frame=mix(r,folded,.848f*S(4.227f,2.791f,p.z));
   frame.z=r.z;
   return frame;
 };
}
void crank(Stage&s,V a,V b,float r,V c){
 spindle(s,a,b,r,r,c,STEEL,21);
 for(float u:{.076f,.911f})spindle(s,mix(a,b,u-.046f),mix(a,b,u+.046f),r*1.227f,r*1.227f,soot,STEEL,19);
}
void dock(Stage&s){
 // One sloping yard, with scored plaster returning up the walls.
 plane(s,{-11,-.931f,-9},{11,-.931f,-9},{11,.361f,2.96f},{-11,.361f,2.96f},stone,GROUND,91,81);
 plane(s,{-11,.361f,2.96f},{11,.361f,2.96f},{11,-3.31f,2.96f},{-11,-3.31f,2.96f},blue,GROUND,67,14);
 block(s,{0,.253f,2.95f},{10,.177f,.179f},iron,STEEL,18);
 for(int j=-10;j<11;j++)s.egg({.479f*j,.219f,3.041f},{.053f,.051f,.027f},stone,STEEL,8,5);
 plane(s,{-9,-1.41f,-7.6f},{9,-1.41f,-7.6f},{9,.699f,-7.6f},{-9,.699f,-7.6f},blue,ROCK,17,7);
 for(int j=-5;j<7;j++)block(s,{.728f*j,-.238f,-6.21f},{.383f,1.84f,.432f},iron,ARCH);
 for(float d:{-1.f,1.f}){
   float x=4.227f*d;
   plane(s,{x,-1,-13},{x,-.131f,4.6f},{x+.813f*d,2.719f,4.6f},{x+.813f*d,1.84f,-13},stone,ROCK,42,23);
   for(int j=0;j<5;j++){
     float y=-.136f+.396f*j;
     plank(s,{x+.178f*j*d,y-.782f,-10},{x+.178f*j*d,y+.438f,4.1f},.149f,.16f,j%2?iron:lime,ARCH,X,14);
   }
   for(int j=0;j<12;j++){
     float z=3.06f-1.23f*j;
     plank(s,{x,-.652f,z},{x+d*.873f,2.122f+.086f*z,z},.201f,.215f,soot,ARCH);
     if(!(j%3))crank(s,{x,.433f,z},{x+d*.983f,3.263f,z},.092f,blue);
   }
   for(int j=0;j<3;j++){
     float u=d*(2.977f+.381f*j);
     plank(s,{u,-.867f,-8},{u,.31f,2.811f},.154f,.16f,j==2?lime:iron,ARCH,X,14);
   }
 }
 for(float z=-6.72f;z<2.82f;z+=.77f){
   float y=.045f+.108f*z;
   plank(s,{-4.13f,y,z},{4.13f,y,z},.065f,.092f,iron,ARCH,Z,12);
 }
 // Riveted red stern with a bare bearing where the wheel was.
 auto skin=[&](float u,float v){
   float a=2*u-1;
   return V(1.247f+a*(.512f+3.917f*sqrt(v)),.527f+6.931f*v,-3.329f-2.318f*sq(a)-.916f*sq(v));
 };
 s.grid(67,57,BRICK,[&](float u,float v){
   V c=v<.513f?rust:v<.557f?bone:blue;
   return Point(skin(u,v),c,u,v);
 });
 for(int j=1;j<11;j++){
   float v=j/11.f;
   s.tube(44,6,STEEL,j==6?bone:coal,[&](float u){return skin(u,v)+Z*.017f;},j==6?.067f:.016f);
   for(int k=0;k<23;k++){
     V p=skin(k/22.f,v-.021f)+Z*.037f;
     s.egg(p,{.029f,.029f,.024f},iron,STEEL,7,4);
   }
 }
 for(float u:{.134f,.306f,.482f,.817f,.97f})s.tube(36,8,ARCH,umber,[&](float v){return skin(u,v)+Z*.026f;},.039f);
 for(int j=0;j<13;j++){
   V p=skin(.041f+j*.076f,.721f);
   spindle(s,p,p+Z*.147f,.234f,.229f,lime,STEEL,17);
   spindle(s,p+Z*.142f,p+Z*.194f,.171f,.158f,soot,STEEL,17);
 }
 V hub={1.227f,2.51f,-3.531f};
 spindle(s,hub,hub+Z*.681f,.826f,.619f,iron,STEEL,43);
 spindle(s,hub+Z*.651f,hub+Z*.749f,.522f,.522f,soot,STEEL,43);
 spindle(s,hub+Z*.731f,hub+Z*1.128f,.289f,.251f,stone,STEEL,36);
 for(int j=0;j<16;j++)s.egg(hub+roll(X*.584f,tau*j/16)+Z*.693f,{.05f,.05f,.058f},brass,STEEL,7,6);
 // Sun through the smoke. Sparse diagonal rails and lifting beams divide the bright sky.
 V sun={-5.613f,6.429f,-14.35f};
 s.egg(sun,{3.136f,3.136f,.391f},lemon,SKY,45,28);
 for(int i=0;i<19;i++){
   float a=tau*i/19;
   V d=roll(X,a),e=roll(Y,a);
   plane(s,sun+d*2.74f,sun+d*2.89f,sun+d*19.24f+e*1.696f,sun+d*19.24f-e*1.988f,i%2?red:rust,SKY,3,3);
 }
 for(int i=0;i<5;i++){
   V o={-8.078f+1.55f*i,-.347f,-8.77f+.612f*i};float h=2.985f+2.73f*noise(i,977);
   spindle(s,o,o+Y*h,.352f,.243f,i%2?iron:blue,ARCH,24);
   spindle(s,o+Y*(h-.208f),o+Y*h,.333f,.333f,soot,ARCH,21);
   s.grid(19,35,MIST,[&](float u,float v){
      float k=tau*u,age=v-.172f*s.t;
      V p=o+V(-3.568f*v,h+.054f+v*2.526f+.154f*sn(age*11+i),.083f*sn(17*age));
      float r=(.191f+.526f*v)*(.94f+.158f*sn(39*age)+.081f*sn(7*k+13*age))*S(1,.87f,v);
      return Point(p+V(.673f*cs(k),.794f*cs(k),sn(k))*r,mix(iron,stone,v),u,v);
   },true);
 }
 V a={-3.534f,.909f,-3.194f},b={-3.201f,7.482f,-3.131f};
 for(float d:{-1.f,1.f}){
   plank(s,a+X*.492f*d,b+X*.281f*d,.161f,.164f,coal,ARCH,Z,8);
   plank(s,b+Y*.283f*d,{3.749f,5.751f+.315f*d,-1.149f},.141f,.159f,soot,ARCH,Z,12);
 }
 for(int i=0;i<12;i++){
    float u=i/12.f;V c=mix(a,b,u);
    plank(s,c-X*.384f,c+V(.384f,.579f,.01f),.067f,.072f,iron,ARCH);
    c=mix(b,V(3.749f,5.751f,-1.149f),u);
    plank(s,c-Y*.281f,c+V(.591f,.167f,.101f),.076f,.081f,coal,ARCH);
 }
 for(int i=0;i<4;i++){
   V start={-5.972f,4.624f+1.941f*i,-4.883f};
   s.stick(start,{-1.081f,.641f,-4.246f},.029f,soot,ARCH,7);
 }
}
void screw(Stage&s,Frame f,float t){
 {
   Local wheel(s,f);
   spindle(s,{0,0,-.313f},{0,0,.294f},.526f,.461f,brass,METAL,54);
   spindle(s,{0,0,.29f},{0,0,.391f},.424f,.391f,iron,STEEL,47);
   spindle(s,{0,0,.371f},{0,0,.473f},.304f,.291f,brass,METAL,47);
   spindle(s,{0,0,.454f},{0,0,.501f},.151f,.154f,soot,STEEL,43);
   for(int j=0;j<11;j++){
      V p=roll(X*.349f,tau*j/11);
      spindle(s,p+Z*.385f,p+Z*.431f,.037f,.039f,lemon,METAL,7);
   }
   for(int j=0;j<3;j++){
     Local radial(s,pose({},0,0,pi+tau*j/3));
     // Helical pitch, swept leading edge, tapered trailing blade and a torn bite at the tip.
     auto blade=[&](float u,float v,float side){
       float cut=j==0?.133f*g(v,.294f,.132f)+.087f*g(v,.079f,.032f):0;
       float t=u*(1-cut);
       float w=.217f+.359f*sn(2.411f*t)+.154f*sq(t)-.596f*powf(t,7);
       float q=v*2-1;
       float x=.266f+1.641f*t-.119f*powf(abs(q),2.73f)*sq(t);
       float y=.241f*sn(4.624f*t)-.298f*t*t+q*w;
       float z=.136f+.172f*t+q*w*(.656f-.502f*t)+.085f*(1-sq(q))+side*(.026f+.056f*sn(pi*t));
       if(j==0)z+=.244f*sq(t)*S(.511f,.217f,v);
       return V(x,y,z);
     };
     for(float d:{-1.f,1.f})s.grid(34,32,METAL,[&](float u,float v){
       return Point(blade(u,v,d),d>0?brass:rust,u,v);
     });
     for(float end:{0.f,1.f}){
       s.grid(36,3,STEEL,umber,1,1,[&](float u,float v){return blade(u,end,2*v-1);});
       s.grid(38,3,STEEL,umber,1,1,[&](float u,float v){return blade(end,u,2*v-1);});
       s.tube(34,7,GOLD,end?lemon:bone,[&](float u){return blade(u,end,1);},.016f);
     }
     for(int k=0;k<7;k++){
       float h=.304f+.071f*k;
       s.tube(27,6,LINE,k%2?brass:umber,[&](float u){return blade(.126f+u*.793f,h-.127f*sn(6*u),-1)-Z*.011f;},[&](float u){return .011f*sn(pi*u)+.001f;});
     }
     if(j==0){
       for(float side:{-1.f,1.f}){
         s.tube(31,6,LINE,coal,[&](float u){return blade(.754f+.024f*sn(11*u),u,side)+Z*.012f*side;},.009f);
         for(int k=1;k<9;k++){
            float v=k/9.f;
            V p=blade(.712f+.024f*sn(11*v),v,side)+Z*.008f*side;
            s.egg(p,{.019f,.016f,.015f},side>0?umber:brass,METAL,9,6);
         }
       }
     }
     for(int i=0;i<5;i++)s.tube(26,5,LINE,i%2?light:umber,[&](float u){return blade(.093f+u*.869f,.063f+i*.19f+.056f*sn(6*u+i),1)+Z*.012f;},[&](float u){return .012f*sn(pi*u)+.001f;});
   }
 }
 // Slings loop under the hub, moving with the spar.
 for(float d:{-1.f,1.f}){
   V p=f(d*.407f,.177f,-.169f),q=f.p+V(.16f,3.826f,-.217f);
   crank(s,p,q,.054f,iron);
   s.stick(p+X*.073f*d,q+X*.073f*d,.022f,brass,STEEL);
 }
}
void grip(Stage&s,V contact,V direction,V c,float hand,float size){
 V x=unit(direction),z=unit(cross(x,Y)),y=unit(cross(z,x));
 Local place(s,Frame{contact,x*size,y*size,z*size});
 s.egg({-.027f,.067f,-.091f},{.181f,.168f,.104f},c,FACE,18,12,pose({},0,.361f,-.197f*hand));
 for(int j=0;j<4;j++){
   float u=(j-1.5f)*.081f;
   V root={u-.025f*hand,.124f,-.091f},knuckle={u,.167f-.014f*abs(j-1.19f),.023f},fold={u+.012f*hand,.069f,.126f},tip={u+.006f,-.056f,.102f};
   spindle(s,root,knuckle,.058f,.055f,c,FACE,10,.006f);
   s.egg(knuckle,{.053f,.058f,.054f},c,FACE,10,7);
   spindle(s,knuckle,fold,.053f,.046f,c,FACE,10,.004f);
   s.egg(fold,{.046f,.054f,.045f},c,FACE,11,7);
   spindle(s,fold,tip,.046f,.037f,c,FACE,11,.005f);
   s.egg(tip,{.038f,.038f,.036f},c,FACE,9,6);
   s.egg(tip+V(0,.028f,.037f),{.023f,.037f,.011f},mix(c,bone,.334f),FACE,9,6,pose({},-.141f));
   trace(s,fold+V(-.032f,.016f,.028f),fold+V(-.02f,.01f,.044f),fold+V(.024f,.007f,.044f),fold+V(.031f,.012f,.026f),.003f,.002f,coal,LINE,7,.002f);
 }
 V base={.114f*hand,.041f,-.104f},mid={.162f*hand,-.068f,.006f},end={.112f*hand,-.081f,.084f};
 spindle(s,base,mid,.086f,.059f,c,FACE,12,.016f);
 s.egg(mid,{.065f,.061f,.066f},c,FACE,10,7);
 spindle(s,mid,end,.061f,.052f,c,FACE,11);
 s.egg(end,{.051f,.051f,.046f},c,FACE,10,8);
}
void rope(Stage&s,V a,V b,float r,float travel,V colour){
 float L=len(b-a);
 Frame f=axis(a,b-a);
 Local mount(s,f);
 s.tube(72,11,STEEL,coal,[&](float u){return Y*(u*L);},r*.841f);
 for(int i=0;i<4;i++){
   s.tube(126,7,CORD,i==0?brass:colour,[&](float v){
      float k=(v*L-travel)*15.2f+tau*i/4;
      return V(sn(k)*r*.627f,v*L,cs(k)*r*.627f);
   },r*.462f);
 }
}
void fairlead(Stage&s,Haul q){
 V o=q.fairlead(),a=q.line(-5.629f),b=q.wheel().p+V(-.169f,-.471f,.107f);
 spindle(s,b-Z*.167f,b+Z*.163f,.129f,.124f,soot,STEEL,19);
 spindle(s,b+Z*.158f,b+Z*.189f,.088f,.092f,brass,METAL,15);
 
 rope(s,a,o,.074f,-q.slide(),brass);
 rope(s,o,b,.072f,-q.slide()+len(a-o),brass);
 spindle(s,b,b+unit(o-b)*.176f,.162f,.119f,iron,STEEL,15);
 crank(s,o-Y*.181f-Z*.313f,o-Y*.181f+Z*.201f,.164f,iron);
 {
   Local disk(s,pose(o-Y*.191f,0,0,2.258f*q.heave()));
   spindle(s,-Z*.247f,-Z*.111f,.242f,.242f,blue,STEEL,23);
   spindle(s,Z*.108f,Z*.177f,.237f,.242f,blue,STEEL,23);
   spindle(s,Z*.181f,Z*.219f,.113f,.123f,brass,METAL,19);
   for(int i=0;i<6;i++){
     V f=roll(X*.177f,tau*i/6);
     spindle(s,f+Z*.161f,f+Z*.209f,.022f,.021f,lemon,STEEL,7);
   }
 }
 for(float k:{-1.f,1.f})plank(s,o-Y*.223f-Z*.272f,{o.x+.338f*k,.073f,o.z-.09f},.146f,.154f,lapis,ARCH);
}
void face(Stage&s,int kind,V base,float strain,float eyes,float t){
 
 float jaw=kind==1?.839f:kind==2?1.034f:1;
 float open=.024f+.069f*strain;
 V hair=kind==2?iron:soot;
 loft(s,{{-.319f-.45f*open,.076,.074,.014,.099},{-.273f-.314f*open,.182f*jaw,.173,.01,.047},{-.157,.234f*jaw,.246,0,.003},{-.019,.259f*jaw,.252},{.083,.235f*jaw,.226},{.221,.236,.191,0,-.014},{.302,.157,.141,0,-.042},{.324,.04,.061,0,-.042}},base,FACE,28,.714f);
 s.egg({0,.081f,-.132f},{.269f,.249f,.191f},hair,HAIR,18,13);
 for(float d:{-1.f,1.f}){
   
   s.egg({d*.25f*jaw,-.032f,-.046f},{.061f,.104f,.054f},base,FACE,14,9,pose({},0,0,-d*.148f));
   s.egg({d*.268f*jaw,-.031f,-.001f},{.034f,.062f,.019f},umber,FACE,10,8);
   V cheek={d*.163f*jaw,-.087f,.19f};
   s.egg(cheek,{.081f,.057f,.036f},base,FACE,13,7,pose({},d*.521f,0,-d*.141f));
   V eye={d*.103f,kind==1?.024f:.007f,.231f};
   float shut=1-g(t,.378f+.092f*kind,.012f)-g(t,.689f+.038f*kind,.019f);
   float high=.012f+.013f*(1-strain)+.006f*(kind==1);
   s.egg(eye,{.071f,.041f,.025f},coal,EYE,13,8,pose({},.212f*d,0,.186f*d));
   s.egg(eye+Z*.016f,{.05f,high*shut+.001f,.016f},lime,EYE,13,7,pose({},.126f*d,0,.186f*d));
   if(shut>.264f)s.egg(eye+V(.031f*eyes,.009f,.029f),{.021f,.024f*shut,.012f},soot,EYE,11,7);
   V a={.028f*d,.044f,.253f},b={.207f*d,.103f,.171f};
   trace(s,a,a+V(.079f*d,-.016f,.036f),b+V(-.039f*d,.053f,.047f),b,.027f,.013f,base,FACE,12,.024f);
   trace(s,a+Z*.031f,a+V(.079f*d,.017f,.063f),b+V(-.039f*d,.033f,.069f),b+Z*.023f,.014f,.003f,hair,HAIR,12,.011f);
   trace(s,{d*.064f,-.123f,.256f},{d*.114f,-.126f,.267f},{d*.15f,-.169f,.202f},{d*.146f,-.213f,.186f},.006f,.001f,coal,LINE,9,.003f);
   trace(s,{d*.059f,-.051f,.255f},{d*.094f,-.061f,.268f},{d*.156f,-.036f,.263f},{d*.201f,-.008f,.223f},.002f,.002f,coal,LINE,10,.004f);
 }
 loft(s,{{-.127,.04,.028,0,.281},{-.099,.078,.054,0,.279},{-.063,.061,.064,0,.286},{.047,.034,.036,0,.239},{.106,.031,.029,0,.208}},base,FACE,14,.666f);
 for(float d:{-1.f,1.f})s.egg({.047f*d,-.11f,.312f},{.023f,.009f,.014f},coal,LIPS,8,5);
 s.egg({.013f,-.183f,.233f},{kind==1?.064f:.102f,.014f+.334f*open,.018f},kind==1?rust:soot,LIPS,13,8);
 if(kind!=1)trace(s,{-.084f,-.183f,.241f},{-.023f,-.16f,.26f},{.069f,-.166f,.256f},{.103f,-.181f,.23f},.003f,.005f,bone,EYE,12,.008f);
 trace(s,{-.068f,-.201f,.235f},{-.022f,-.242f,.258f},{.061f,-.233f,.266f},{.093f,-.199f,.217f},.006f,.006f,base,FACE,12,.021f);
 if(kind==0){
   V temple={-.218f,.078f,.122f};
   for(int i=0;i<3;i++){
     V p=temple+V(.013f*i,-.027f*i,.029f*i);
     trace(s,p,p+V(.031f,.001f,.037f),p+V(.054f,-.01f,.061f),p+V(.076f,-.031f,.075f),.002f,.001f,umber,LINE,8,.002f);
   }
   for(float d:{-1.f,1.f})trace(s,{d*.007f,-.141f,.271f},{d*.071f,-.141f,.269f},{d*.125f,-.173f,.235f},{d*.152f,-.221f,.179f},.013f,.004f,soot,HAIR,11,.013f);
   // Soft navy work cap.
   Local cap(s,pose({0,.178f,-.01f},0,.093f,.113f));
   loft(s,{{-.027,.261,.279},{.037,.292,.285},{.112,.319,.283,-.035,.006},{.18,.207,.233,-.093,0},{.201,.018,.024,-.086,-.021}},blue,CLOTH,21,.856f);
   s.egg({.016f,.019f,.219f},{.29f,.035f,.238f},soot,CLOTH,23,8,pose({},0,.229f));
   torus(s,Y*.016f,.277f,.279f,.018f,rust,CLOTH,29);
 }else if(kind==1){
   for(float d:{-1.f,1.f}){
    s.egg({d*.224f,-.124f,.01f},{.029f,.044f,.027f},lemon,GOLD,11,8);
    for(int k=0;k<7;k++){
       float x=d*(.243f+.049f*sn(k*3+t*11)),v=k*.083f;
       s.egg({x,-.043f-v,-.111f+.106f*v},{.081f-.005f*k,.089f,.078f},soot,HAIR,10,7);
    }
   }
   s.egg({0,.213f,-.021f},{.271f,.172f,.284f},rust,CLOTH,24,13);
   for(int i=0;i<3;i++){
    Local band(s,pose({0,.127f+.041f*i,.006f},0,0,-.136f));
    torus(s,{},.246f,.247f,.036f,i?red:lemon,CLOTH,25);
   }
   s.egg({-.061f,.072f,-.323f},{.174f,.171f,.167f},soot,HAIR,15,9);
   for(int j=0;j<2;j++)trace(s,{-.171f,.151f,-.183f},{-.308f,.146f,-.16f},{-.313f,.266f,-.193f},{-.476f,-.165f+.112f*sn(t*29+j*3),-.246f},.04f,.01f,red,CLOTH,16,.017f);
 }else{
   for(float d:{-1.f,1.f}){
    trace(s,{0,-.141f,.289f},{d*.029f,-.117f,.268f},{d*.133f,-.187f,.251f},{d*.113f,-.215f,.219f},.025f,.006f,iron,HAIR,9,.023f);
    trace(s,{d*.206f,.11f,.132f},{d*.256f,.101f,.102f},{d*.227f,-.024f,.109f},{d*.238f,-.148f,.101f},.042f,.009f,iron,HAIR,8,.019f);
   }
   s.egg({0,.224f,-.044f},{.294f,.201f,.284f},brass,GOLD,25,13);
   s.egg({0,.144f,.041f},{.351f,.024f,.368f},lemon,GOLD,24,8);
   trace(s,{0,.187f,.254f},{0,.44f,.194f},{0,.456f,-.237f},{0,.229f,-.264f},.037f,.032f,brass,GOLD,18,.012f);
   for(int i=0;i<3;i++)trace(s,{-.139f,.095f+.031f*i,.187f},{-.071f,.107f+.024f*i,.237f},{.063f,.117f+.017f*i,.244f},{.144f,.096f+.032f*i,.212f},.003f,.002f,umber,LINE,11,.003f);
 }
}
void muscle(Stage&s,V a,V b,float w,V colour,V pole,bool forearm){
 Local segment(s,axis(a,b-a,pole));float L=len(b-a);
 float taper=forearm?.62f:.77f;
 loft(s,{{-.078f,w*.51f,w*.529f},{.004f,w*.768f,w*.779f},{.159f*L,w*.941f,w*.982f},{.337f*L,w*1.049f,w*1.19f,0,.019f},{.596f*L,w*.917f,w*.981f,.015f,.028f},{.871f*L,w*taper,w*taper,.007f,.014f},{L,w*taper,w*taper},{L+.039f,w*.353f,w*.366f}},colour,FACE,19,.812f);
 if(forearm)for(float d:{-1.f,1.f}){
   trace(s,{d*w*.56f,.136f*L,.137f},{d*w*.51f,L*.329f,w*1.311f},{d*.058f,.612f*L,w*.823f},{d*w*.269f,.926f*L,w*.614f},.001f,.004f,mix(colour,lemon,.419f),LINE,15,.006f);
 }
}
void worker(Stage&s,Haul q,int i){
 float x=-2.981f+1.128f*i-(i==2?.113f:0),z=q.line(x).z-.896f;
 float t=q.t,pull=q.heave(.039f-.042f*i),shock=g(t,.619f+.032f*i,.094f);
 float clench=sat(.319f+pull*.683f+shock*.426f+.176f*sn(16*t+2*i));
 V shirt=i==0?bone:i==1?lapis:red;
 V trousers=i==0?blue:i==1?coal:indigo;
 V skin=i==0?flesh:i==1?ochre:mix(flesh,umber,.338f);
 V hip={x-.161f-.197f*pull,1.042f+.108f*z-.149f*clench-.151f*(i==1),z-.117f*pull};
 V shoulder=hip+V(.297f-.568f*pull+.047f*sn(12*t+i),.856f-.051f*clench-.167f*shock-.023f*(i==1),.254f+.193f*shock);
 shoulder.z+=.045f*sn(14*t+2*i);
 V neck=shoulder+V(.077f,.139f,.037f);
 for(float d:{-1.f,1.f}){
   V foot={x-.112f+d*(i==1?.33f:.432f),.164f+.108f*(z+d*.256f),z+d*.256f};
   V knee=hinge(hip,foot,.533f,.531f,V(.726f,.016f,.57f+d*.176f));
   spindle(s,hip,knee,.221f,.164f,trousers,CLOTH,15,.037f);
   s.egg(knee,{.183f,.196f,.163f},trousers,CLOTH,15,8);
   spindle(s,knee,foot,.18f,.149f,trousers,CLOTH,15,.031f);
   trace(s,knee+Z*.155f,knee+V(-.149f,-.096f,.188f),foot+V(-.101f,.164f,.142f),foot+Z*.128f,.004f,.002f,soot,LINE,11,.011f);
   for(int j=0;j<2;j++){
     V bend=knee+V(.101f,-.078f*j,.136f);
     trace(s,bend,bend+V(-.096f,.076f,.093f),bend+V(-.149f,-.001f,.107f),bend+V(-.241f,-.111f,.028f),.003f,.002f,mix(trousers,stone,.342f),LINE,10,.008f);
   }
   Local boot(s,pose(foot,.794f+d*.142f));
   block(s,{0,-.089f,.081f},{.309f,.071f,.572f},soot,SHOE);
   for(int j=0;j<3;j++)s.stick({-.121f,.068f+j*.045f,.207f-j*.039f},{.118f,.068f+j*.045f,.207f-j*.039f},.012f,iron,LINE,7);
   loft(s,{{-.109f,.141f,.292f,0,.081f},{-.057f,.158f,.304f,0,.09f},{.016f,.159f,.289f,0,.087f},{.088f,.124f,.174f,0,.031f},{.199f,.143f,.136f}},coal,SHOE,14,.581f);
 }
 {
   Local back(s,axis(hip,shoulder-hip,{.381f,0,1}));
   float H=len(shoulder-hip);
   loft(s,{{-.154f,.291f,.211f},{.018,.323,.273},{H*.23f,.298,.237},{H*.451f,.362,.298},{H*.766f,.461,.336},{H*.968f,.431,.294},{H+.064f,.329,.238},{H+.153f,.183,.171}},shirt,SHIRT,26,.731f);
   torus(s,{0,.024f,0},.342f,.271f,.041f,coal,LEATHER);
   if(i!=2){
     for(float d:{-1.f,1.f})trace(s,{d*.162f,.007f,.246f},{d*.193f,.429f,.281f},{d*.318f,H*.877f,.379f},{d*.26f,H+.103f,.052f},.044f,.063f,trousers,CLOTH,18);
     block(s,{0,.268f,.262f},{.437f,.429f,.094f},trousers,CLOTH);
     for(float d:{-1.f,1.f})s.egg({d*.166f,.432f,.336f},{.029f,.031f,.023f},brass,GOLD,9,6);
   }
   for(int j=0;j<4;j++){
     float y=.087f+j*.08f;
     trace(s,{-.318f,y,.094f},{-.286f,y+.061f,.203f},{-.184f,y+.149f,.221f},{.01f,y+.098f,.312f},.003f,.004f,shirt*.491f,LINE,13,.009f);
   }
 }
 spindle(s,shoulder-Y*.082f,neck+Y*.229f,.216f,.194f,skin,FACE,19,.017f);
 {
   Local scarf(s,pose(neck-Y*.056f,0,-.126f,-.11f));
   torus(s,{},.253f,.211f,.071f,i==0?red:i==1?lemon:turq,CLOTH,26);
   trace(s,{.076f,.039f,.204f},{.178f,-.068f,.231f},{.081f,-.249f,.31f},{-.033f,-.331f,.279f},.061f,.005f,i==0?red:i==1?lemon:turq,CLOTH,15,.018f);
 }
 {
   V centre=neck+V(.123f,.276f-.058f*clench,.1f);
   float yaw=.761f+i*.116f-.198f*shock+.141f*cs(9*t+2*i);
   Local head(s,pose(centre,yaw,.117f-.193f*shock+.188f*pull-.109f*i,-.111f+.26f*pull+.134f*sn(14*t+i*2)));
   Local size(s,scale({},i==0?1.13f:i==1?.986f:1.06f));
   face(s,i,skin,clench,.92f-.829f*shock,t);
 }
 for(float d:{-1.f,1.f}){
    float shift=q.slide();
    V contact=q.line(x+d*.238f-shift+.047f),direction=q.line(0)-q.line(-1);
    V wrist=contact+V(-.045f,.149f,-.186f);
    V deltoid=shoulder+V(d*.342f,-.031f+d*.079f*pull,-d*(.129f+.096f*shock-.043f*pull));
    V elbow=hinge(deltoid,wrist,.602f,.641f,V(d*.939f-.389f,-.874f-.383f*shock,.189f));
    muscle(s,deltoid,elbow,.186f,skin,Z,false);
    s.egg(deltoid,{.234f,.221f,.233f},shirt,SHIRT,16,10);
    V hem=mix(deltoid,elbow,.389f);
    spindle(s,deltoid,hem,.224f,.219f,shirt,SHIRT,17,.023f);
    spindle(s,hem,mix(deltoid,elbow,.517f),.235f,.211f,mix(shirt,stone,.26f),CLOTH,19,.019f);
    s.egg(elbow,{.162f,.152f,.152f},skin,FACE,16,9);
    muscle(s,elbow,wrist,.172f,skin,Y,true);
    spindle(s,mix(wrist,elbow,.094f),wrist,.107f,.129f,i==0?rust:coal,LEATHER,15);
    grip(s,contact,direction,skin,d,i==0?1.09f:1.012f);
 }
}
V paint(Stage&s,Surface a,int x,int y){
 V c=a.c,p=a.p,n=a.n;
 if(a.mat==SKY||a.mat==EYE||a.mat==HAIR||a.mat==LIPS||a.mat==LINE)return c;
 float shade=dot(n,unit(V(-.674f,.876f,.551f)));
 float cast=(a.mat==METAL||a.mat==GOLD||a.mat==ARCH||a.mat==BRICK||a.mat==MIST)?.81f:s.visibility(p,.027f);
 float u=a.u,v=a.v;
 float stroke=n2(26*u+.919f*v,4*v+sn(4*u));
 float noiseField=n2(8*u,21*v);
 float key=shade*.693f+.21f*cast+.077f*noiseField+.042f*stroke;
 float levels=.451f*S(-.293f,-.268f,key)+.291f*S(.127f,.162f,key)+.258f*S(.468f,.509f,key);
 V dark=mix(soot,c*.28f,.383f);
 V high=mix(c*1.092f,bone,.146f);
 if(a.mat==FACE){
   dark=mix(coal,rust,.191f);
   high=mix(c,light,.451f);
   levels=.282f*S(-.423f,-.399f,key)+.331f*S(-.072f,-.047f,key)+.219f*S(.261f,.294f,key)+.168f*S(.582f,.661f,key);
 }
 if(a.mat==BRICK){dark=mix(soot,blue,.238f);high=c;}
 if(a.mat==GROUND||a.mat==ROCK){high=mix(c,bone,.249f);dark=mix(blue,coal,.398f);}
 if(a.mat==STEEL||a.mat==ARCH){dark=mix(blue,soot,.638f);high=mix(c,lime,.21f);}
 if(a.mat==METAL||a.mat==GOLD){
   dark=umber;high=light;
   float gleam=dot(n,unit(a.view+V(-.913f,.632f,.741f)));
   levels=.161f+.63f*levels+.205f*S(.761f,.812f,gleam);
   c=mix(brass,lemon,.395f);
 }
 V pigment=mix(mix(dark,c,S(.043f,.58f,levels)),high,S(.491f,1,levels));
 pigment*=.908f+.138f*sat(key+.13f)+.127f*stroke+.079f*noiseField;
 if(a.mat==FACE||a.mat==SHIRT||a.mat==CLOTH){
   float dry=S(.376f,.652f,stroke)*S(.45f,.066f,abs(key-.19f));
   pigment=mix(pigment,light,.317f*dry);
 }
 
 if(a.mat==CORD)pigment=mix(umber,bone,levels);
 
 if(a.mat==MIST)pigment=mix(c,stone,.431f*levels);
 if(a.mat!=MIST){
   float edge=rim(s,x,y,4,.006f);
   pigment=mix(pigment,soot,edge*.849f);
 }
 // Dry lime and irregular joins where one day's plaster meets the next.
 if(a.mat==GROUND||a.mat==BRICK||a.mat==ROCK||a.mat==ARCH){
    float sx=.542f*p.x+.108f*p.z,sy=.637f*p.y-.386f*p.z;
    float seam=pd(sy+.074f*n2(sx*4,sy*14));
    float cut=pd(sx+.273f*floor(sy+.5f)+.039f*noiseField);
    pigment=mix(pigment,soot,.492f*S(.023f,.002f,min(seam,cut)));
    pigment=mix(pigment,bone,.128f*noise(int(floor(.5f+sx)),int(floor(.5f+sy))));
 }
 return pigment;
}
void run(Stage&s){
 Haul q{s.t};cameras(s,q);
 s.def=rust;
 s.shadows(1336,{-5.32f,8.721f,3.519f},{0,1.078f,.073f},.911f);
 dock(s);screw(s,q.wheel(),s.t);fairlead(s,q);
 for(int i=0;i<3;i++)worker(s,q,i);
 s.develop([&](Surface a,int x,int y){return paint(s,a,x,y);});
 tooth(s,7.16f,5.03f,.161f);
}
}
