#pragma once
#include "atelier.hpp"
namespace button{
const V ink=rgb(0x1a1217),black=rgb(0x21161c),brown=rgb(0x633021),rose=rgb(0xb22834),verm=rgb(0xdd3720),scarlet=rgb(0xe65135),peach=rgb(0xf5a35a),skin=rgb(0xffb756),pale=rgb(0xffcf7e),yellow=rgb(0xf6bc2d),shiny=rgb(0xffde69),paper=rgb(0xffecbb),cream=rgb(0xfff1d6),jade=rgb(0x23866c),sea=rgb(0x2b6974),sky=rgb(0x91bfc6),blue=rgb(0x2a4b80),violet=rgb(0x543353),teal=rgb(0x2b8d8f);
struct Form{
 vector<Band> links;
 V c;
 float brush,phase;
 Form(std::initializer_list<Band>r,V c,float w=.027f,float phase=.5f):links(r),c(c),brush(w),phase(phase){}
 Band at(float h)const{
   int count=links.size()-1,j=min(count-1,int(sat(h)*count));
   float f=h*count-j;
   auto a=links[max(0,j-1)],b=links[j],d=links[j+1],e=links[min(j+2,count)];
   return {spline(a.y,b.y,d.y,e.y,f),max(.0003f,spline(a.w,b.w,d.w,e.w,f)),max(.0003f,spline(a.d,b.d,d.d,e.d,f)),spline(a.x,b.x,d.x,e.x,f),spline(a.z,b.z,d.z,e.z,f)};
 }
 V p(float a,float h,float gap=0)const{
   auto [y,w,d,x,z]=at(h);
   return {x+(w+gap)*sn(a),y,z+(d+gap)*cs(a)};
 }
 V front(float x,float y,float gap=.012f)const{
   float a=0,b=1;
   for(int i=0;i<13;i++){
     float k=.5f*(a+b);
     if(at(k).y<y)a=k;else b=k;
   }
   auto r=at(.5f*(a+b));
   float u=(x-r.x)/max(.001f,r.w);
   return {x,y,r.z+r.d*sqrt(pos(1-u*u))+gap};
 }
 void draw(Stage&s,int U=88,int K=51){
   // Project the moving section's two shoulders. Fit a taper and an inward wash at each edge.
   V centre=s.cam.screen(s.F(0,0,0));
   float pixel=s.cam.lens*centre.z;
   vector<V> pts(U+1);
   vector<float> across(U+1);
   float lo=0,hi=0;
   s.grid(U,K,PAINT,[&](float u,float v){
     int i=int(u*U+.5f);
     if(i==0){
       lo=1e6f;hi=-1e6f;
       V base=s.F(0,0,0),tangent=s.cam.screen(base+s.F.x);
       V ax=unit(V(tangent.x-centre.x,tangent.y-centre.y,0));
       for(int j=0;j<=U;j++){
         pts[j]=p(tau*j/U,v);
         V q=s.cam.screen(s.F(pts[j]));
         across[j]=dot(q,ax)/pixel;
         lo=min(lo,across[j]);hi=max(hi,across[j]);
       }
     }
     float dl=across[i]-lo,dr=hi-across[i],d=min(dl,dr);
     bool left=dl<dr;
     float pressure=brush*(left?.935f:1.21f)*(.126f+sq(sn(pi*v+.517f*phase+(left?.036f:-.558f))));
     return Point(pts[i],c,d,(left?-1:1)*pressure);
   },true);
 }
};
void sweep(Stage&s,V a,V b,V c,V d,float w,V col=ink,float tip=.0004f,int n=19){
 if(s.control&&luma(col)<55&&w<.043f)w=.004f;
 s.tube(n,7,LINE,col,[&](float t){return cubic(a,b,c,d,t);},[&](float t){return tip+w*powf(pos(sn(pi*t)),.72f)*(.73f+.51f*t);});
}
void lash(Stage&s,const Form& f,V a,V b,V c,V d,float w,V col=ink,float gap=.012f){
 if(s.control&&luma(col)<55&&w<.043f)w=.004f;
 s.tube(25,8,LINE,col,[&](float t){V q=cubic(a,b,c,d,t);return f.front(q.x,q.y,gap);},[&](float t){return .00067f+w*powf(pos(sn(pi*t)),.71f)*(.729f+.451f*t);});
}
void eye(Stage&s,const Form& f,float d,float gaze,float blink,float lift,bool woman){
 float x0=(woman?.057f:.069f)*d,x1=(woman?.392f:.357f)*d;
 float y0=.018f+.029f*lift,y1=.119f+.056f*lift;
 float a=(woman?.082f:.071f)+.036f*lift;
 auto curve=[&](float t,float v,float extra){
   float k=sn(pi*t);
   float y=mix(y0,y1,t)+blink*k*(v<.5f?-a*(.62f-v*1.24f):a*(v-.5f)*2.18f);
   return f.front(mix(x0,x1,t),y,extra);
 };
 s.grid(35,8,EYE,cream,1,1,[&](float u,float v){return curve(u,v,.014f);});
 s.tube(36,7,LINE,ink,[&](float u){return curve(u,1,.023f);},[&](float u){return .003f+(s.control?.002f:.012f*sn(pi*u));});
 s.tube(36,7,LINE,ink,[&](float u){return curve(u,0,.024f);},[&](float u){return .002f+(s.control?.002f:.006f*sn(pi*u));});
 float m=.451f+.256f*gaze*d;
 V iris=curve(m,.56f,.027f);
 float rad=(woman?.052f:.045f)*(.75f+.266f*blink);
 if(blink>.09f){
   s.egg(iris,{rad,.057f*blink,.021f},black,IRIS,19,11,pose({},d*.392f));
   s.egg(iris+V(.012f,.019f*blink,.018f),{.011f,.009f*blink,.006f},cream,GLINT,10,6);
 }
 V tip=curve(1,1,.023f);
 sweep(s,tip-X*(.031f*d),tip,tip+V(.061f*d,.023f,-.067f),tip+V(.094f*d,.063f,-.093f),.008f);
 float brow=.185f+.049f*lift;
 lash(s,f,{d*.026f,brow-.041f},{d*.162f,brow+.14f},{d*.296f,brow+.09f},{d*.449f,brow-.035f},woman?.021f:.028f,ink,.018f);
}
void face(Stage&s,bool woman,float look,float blink,float lift,float jowl){
 V c=woman?pale:skin;
 float extra=jowl*.077f;
 Form f({
   {-.523f-extra,.01f,.024f,.041f,.109f},{-.489f-extra,.222f,.23f,.031f,.104f},
   {-.411f-extra*.53f,.343f,.34f,.027f,.082f},{-.301f,.442f,.413f,0,.051f},
   {-.174f,.486f,.457f,0,.021f},{.057f,.471f,.458f,0,.012f},
   {.25f,.458f,.421f,0,0},{.409f,.375f,.369f,0,0},
   {.527f,.198f,.198f,0,0},{.549f,.01f,.01f,0,0}
 },c,.032f,.27f);
 if(woman){
   for(Band&r:f.links){
     float k=1-.191f*S(-.009f,-.482f,r.y);
     r.w*=k;r.d*=k;
   }
 }
 f.draw(s);
 for(float d:{-1.f,1.f}){
   s.egg({d*.459f,-.067f,-.032f},{.106f,.148f,.078f},c,FACE,21,14);
   sweep(s,{d*.477f,-.164f,.033f},{d*.553f,-.123f,.058f},{d*.546f,.093f,.031f},{d*.452f,-.009f,.024f},.013f,brown);
   eye(s,f,d,look,blink,lift,woman);
   if(woman){
     Local jewel(s,pose({d*.511f,-.227f,.024f},0,pi*.5f));
     torus(s,{},.069f,.084f,.017f,ink,LINE,20);
     torus(s,Y*.009f,.069f,.084f,.012f,yellow,GOLD,21);
     for(int j=-1;j<2;j++)s.egg({j*.056f,0,.089f},{.026f,.026f,.032f},shiny,GOLD,12,7);
   }else{
     V p={d*.451f,.141f,.108f};
     sweep(s,p+Y*.188f,p,p+V(-.067f*d,-.26f,.069f),p+V(-.012f*d,-.297f,.071f),.041f);
   }
 }
 // The nose is modelled as a bent ridge rising out of the same cheek.
 Form nose({{-.165,.018,.01,.004,.443},{-.132,.068,.066,.013,.487},{-.102,.063,.073,.018,.514},{-.027,.046,.052,.008,.489},{.076,.038,.041,0,.454},{.151,.012,.015,0,.431}},c,.012f,.069f);
 nose.draw(s,41,27);
 sweep(s,{-.013f,.119f,.472f},{-.034f,.039f,.509f},{.111f,-.123f,.637f},{.015f,-.136f,.556f},.009f,brown);
 sweep(s,{-.071f,-.107f,.468f},{-.117f,-.148f,.482f},{-.044f,-.157f,.498f},{.013f,-.142f,.508f},.009f,ink);
 float mouth=woman?-.249f:-.275f;
 lash(s,f,{-.139f,mouth+.013f},{-.072f,mouth-.008f},{.014f,mouth+.042f},{.131f,mouth+.015f},.026f,verm,.022f);
 lash(s,f,{-.128f,mouth+.008f},{-.037f,mouth-.073f},{.013f,mouth-.017f},{.136f,mouth+.018f},.021f,rose,.021f);
 lash(s,f,{-.143f,mouth+.013f},{-.036f,mouth-.021f},{.067f,mouth+.022f},{.143f,mouth+.014f},.006f,ink,.046f);
 if(woman){
   s.egg(f.front(0,.224f,.022f),{.037f,.039f,.017f},verm,LIPS,13,9);
   s.egg({-.071f,-.137f,.512f},{.021f,.023f,.016f},yellow,GOLD,11,7);
 }else{
   for(float d:{-1.f,1.f}){
     V a={d*.039f,-.195f,.486f},b={d*.288f,-.21f,.401f};
     sweep(s,a,{d*.073f,-.152f,.553f},{d*.209f,-.271f,.462f},b,.043f,ink,.011f);
     sweep(s,b-X*(d*.077f)-Y*.009f,b+X*(d*.093f),{d*.358f,-.095f,.351f},{d*.308f,-.139f,.389f},.017f);
     lash(s,f,{.026f*d,-.25f},{d*.132f,-.243f},{d*.231f,-.317f},{d*.333f,-.254f},.008f,ink,.034f);
   }
   lash(s,f,{-.313f,-.371f},{-.143f,-.493f},{.203f,-.451f},{.341f,-.352f},.009f+.018f*jowl,brown,.021f);
   lash(s,f,{-.269f,-.421f-extra},{-.069f,-.567f-extra},{.254f,-.452f-extra},{.29f,-.401f-extra},.014f*jowl,ink,.016f);
 }
 // Combed crescent and high rolled knot.
 s.egg({0,.224f,-.172f},{.541f,.439f,.481f},black,HAIR,38,23);
 for(float d:{-1.f,1.f}){
   float spread=d<0?.056f:0;
   V a=f.front(-.063f,.448f,.038f),b={d*.181f,.604f,.379f},c={d*.394f,.428f,.369f},e={d*.479f,.183f,.041f};
   sweep(s,a,b,c,e,.121f+spread,black,.018f,31);
   for(int j=0;j<5;j++){
     float k=j*.019f;
     sweep(s,a+V(.031f*d,.009f+k,.034f),b+V(.038f*d,k,.212f),c+V(.059f*d,k,.173f),e+V(.009f*d,k,.061f),.0037f,j%2?brown:rgb(0x855c44));
   }
   lash(s,f,{-.072f,.442f},{d*.189f,.339f},{d*.278f,.456f},{d*.473f,.226f},.024f,black,.018f);
 }
 if(woman){
   s.egg({.386f,.395f,-.134f},{.336f,.326f,.309f},ink,HAIR,31,21);
   for(int i=0;i<9;i++){
     V q={.441f+.208f*sn(.384f*i),.449f+.213f*cs(.384f*i),.123f};
     for(int j=0;j<5;j++)s.egg(q+roll(X*.033f,tau*j/5),{.027f,.026f,.025f},cream,PETAL,9,6);
     s.egg(q+Z*.013f,{.022f,.023f,.017f},verm,PETAL,9,6);
   }
 }
}
void palm(Stage&s,V wrist,V target,V normal,V c,float curl,float spread=1,float handed=1,float size=1){
 V direction=target-wrist;Frame f=axis(wrist,direction,normal);
 Local k(s,f);Local zoom(s,scale({},size));
 Form base({{-.086,.067,.068},{.032,.082,.068},{.124,.106,.064},{.179,.089,.052},{.192,.021,.029}},c,.014f);
 base.draw(s,29,18);
 for(int j=0;j<4;j++){
    float x=(j-1.45f)*.049f,r=(x+.02f)*spread;
    float l=.333f-.031f*abs(1.23f-j),bend=curl*(1+.091f*(j-1));
    V a={x,.139f,.021f},b={r,.228f,.06f*bend},d={r*1.34f,l-.088f*bend,-.132f*bend},q={r*1.17f,l,.065f-.066f*bend};
    trace(s,a,b,q,d,.028f,.017f,c,FACE,12,.003f,9);
    s.egg(d,{.017f,.018f,.016f},c,FACE,9,6);
    V delta={.02f,0,.013f};
    sweep(s,a+delta,b+delta,q+delta,d+delta*.76f,.0042f,brown);
    if(curl<.44f)s.egg(d+Z*.017f,{.013f,.018f,.004f},pale,FACE,8,5);
 }
 trace(s,{handed*.067f,.048f,.01f},{handed*.152f,.076f,.064f},{handed*.186f,.183f,.131f},{handed*(.139f-.11f*curl),.19f,.087f},.047f,.024f,c,FACE,15,0,11);
 sweep(s,{.079f*handed,.031f,.052f},{.092f*handed,.043f,.062f},{.048f*handed,.089f,.06f},{.017f*handed,.109f,.081f},.007f,brown);
}
void arm(Stage&s,V shoulder,V elbow,V wrist,V c,V cuff,bool bare=false){
 for(int i=0;i<2;i++){
   V a=i?elbow:shoulder,b=i?wrist:elbow;
   float lenArm=len(b-a),w=i?.169f:.212f;
   Local limb(s,axis(a,b-a));
   Form f({{-.061f,.012,.012},{.016,w*.97f,w*.891f},{lenArm*.42f,w*1.148f,w*1.02f},{lenArm*.76f,w*.902f,w*.927f},{lenArm,w*.743f,w*.671f},{lenArm+.032f,.01,.01}},i&&bare?pale:c,.024f,i?.922f:.182f);
   f.draw(s,37,25);
   if(i==1){
    for(int j=0;j<(bare?6:3);j++){
      float r=bare?.123f+.008f*sn(3*j):.132f+.009f*j;
      torus(s,Y*(lenArm-.016f-.027f*j),r,r*.909f,.018f,j%2?cuff:cream,j%2?GOLD:CLOTH,25);
    }
   }
 }
 s.egg(elbow,{.159f,.162f,.151f},c,CLOTH,19,11);
}
struct Fit{
 float t;
 float hold()const{return S(.02f,.337f,t)-S(.383f,.454f,t);}
 float puff()const{return .19f+S(.375f,.466f,t)*.716f-.178f*hold()+.21f*g(t,.465f,.037f)+.048f*sn(47*t)*S(.458f,.548f,t);}
 float jump()const{return g(t,.479f,.054f);}
 float turn()const{return S(.573f,.857f,t);}
 Frame root()const{return pose({-1.017f-.526f*turn()-.122f*jump(),.096f-.08f*jump(),.047f},.092f+.14f*turn(),-.051f*jump(),.023f*hold()+.064f*jump());}
 Form coat()const{
   float r=puff();
   return Form({
     {.117,.619,.501,-.081,0},{.173,.742,.588,-.046,0},
     {.424,.816f+.136f*r,.619f+.064f*r,.016f+.062f*r,.018},
     {.779f,.821f+.266f*r,.652f+.249f*r,.034f+.149f*r,.028f+.094f*r},
     {1.09f,.773f+.286f*r,.648f+.267f*r,.029f+.155f*r,.035f+.088f*r},
     {1.369f,.784f+.235f*r,.643f+.209f*r,.019f+.134f*r,.029f+.081f*r},
     {1.651f,.773f+.128f*r,.561f+.11f*r,.016f,.032f},
     {1.881f,.717f,.484f,-.031f,.012f},{2.003f,.603f,.397f,-.044f,.008f},
     {2.132f,.353f,.317f,-.031f,.012f},{2.151f,.082f,.076f,0,0}
   },scarlet,.056f,.498f);
 }
 float seam(float h)const{return .246f+.238f*sq(sn(pi*h))+.081f*puff()*g(h,.419f,.21f);}
 V pin(float h,float gap=.048f)const{return coat().p(seam(h),h,gap);}
};
void clasp(Stage&s,V p,float r,float rotation=0){
 Local brass(s,pose(p,rotation,.036f));
 spindle(s,-Z*r*.32f,Z*r*.112f,r,r,ink,METAL,34);
 spindle(s,-Z*r*.329f,-Z*r*.219f,.921f*r,.921f*r,yellow,GOLD,34);
 for(float e:{-1.f,1.f})s.egg({r*e*.24f,0,-r*.337f},{r*.127f,r*.159f,r*.046f},ink,LINE,12,7);
 {Local disk(s,pose(-Z*r*.326f,0,pi*.5f));torus(s,{},r*.696f,r*.697f,.047f*r,brown,LINE,31);}
 spindle(s,Z*r*.113f,Z*r*.24f,.921f*r,.921f*r,yellow,GOLD,34);
 {
   Local disk(s,pose(Z*r*.241f,0,pi*.5f));
   torus(s,{},r*.707f,r*.707f,.046f*r,brown,LINE,33);
 }
 for(float k:{-1.f,1.f})s.egg({r*k*.24f,0,r*.241f},{r*.124f,r*.159f,r*.056f},ink,LINE,12,7);
 sweep(s,{-.61f*r,.336f*r,.267f*r},{-.434f*r,.641f*r,.267f*r},{0,r*.749f,r*.267f},{.362f*r,.619f*r,.267f*r},r*.061f,cream);
}
void measure(Stage&s,Fit q,Form& f){
 float kick=q.jump(),t=q.t;
 for(float d:{-1.f,1.f}){
   auto edge=[&](float u){
      float h=.925f-.844f*u;
      V a=f.p(d*(.543f+.187f*u-.172f*sn(pi*u))-.047f+.11f*sn(pi*u),h,.058f);
      float wind=sn(11*t-5*u)*(.077f+.208f*kick);
      a.x+=u*u*(wind-d*.27f*kick);
      a.z+=.148f*sq(u)+.784f*kick*sq(u)+.087f*sn(pi*u);
      a.y-=sq(u)*(.69f-.491f*kick);
      return a;
   };
   if(d>0)continue;
   s.grid(81,6,TILE,[&](float u,float v){
      V tangent=unit(edge(u+.001f)-edge(u));
      V across=unit(cross(tangent,Z));
      float curl=.213f*sn(7*u+9*t)+kick*sn(13*u+11*t);
      V p=edge(u)+(across*cs(curl)+Z*sn(curl))*(.144f*(v-.5f));
      return Point(p,yellow,u,v);
   });
 }
}
void model(Stage&s,Fit q){
 float t=q.t,inhale=q.hold(),r=q.puff(),kick=q.jump(),turn=q.turn();
 Local base(s,q.root());
 Form f=q.coat();
 Form dhoti({{-1.313,.554,.422},{-.23,.637,.502},{.291,.733,.542},{.536,.448,.333}},cream,.028f);
 dhoti.draw(s,54,25);
 for(int i=-2;i<=2;i++)s.tube(18,7,LINE,ink,[&](float u){return dhoti.p(i*.28f+.081f*sn(3*u),u,.007f);},[&](float u){return .011f*sn(pi*u)+.001f;});
 f.draw(s,126,82);
 s.tube(71,8,LINE,ink,[&](float u){float h=.027f+.912f*u;return f.p(q.seam(h),h,.011f);},[&](float u){return .021f*sn(pi*u)+.003f;});
 for(int k=0;k<2;k++)s.tube(75,7,LINE,k?yellow:ink,[&](float u){return f.p(tau*u,.084f+.029f*k,.009f);},k?.009f:.015f);
 // A row of mounting loops tugs along the changing meridian.
 for(int k=0;k<5;k++){
   float h=.152f+.129f*k;
   if(k==2&&t>=.425f){
     V p=q.pin(h,.018f);
     s.egg(p,{.049f,.031f,.019f},rose,LIPS,15,8);
     for(float d:{-1.f,1.f})sweep(s,p,p+V(.063f*d,.133f,.091f),p+V(.136f*d,.049f,.143f),p+V(.117f*d,-.091f+.183f*kick,.217f),.0041f,cream,.002f);
   }else clasp(s,q.pin(h),k==2?.092f:.062f,.41f);
 }
 for(float d:{-1.f,1.f}){
   s.grid(28,5,CLOTH,cream,1,1,[&](float u,float v){
       float a=.309f+d*(.08f+.743f*u);
       return f.p(a,mix(.641f+.179f*u,.904f,v),.043f);
   });
   s.tube(32,6,LINE,ink,[&](float u){return f.p(.309f+d*(.08f+.743f*u),.641f+.179f*u,.055f);},.009f);
 }
 s.tube(47,7,LINE,rose,[&](float u){return f.p(-1.142f+1.15f*u,.295f-.079f*sn(pi*u)-.071f*r,.009f);},[&](float u){return .022f*sn(pi*u)+.001f;});
 s.tube(38,6,LINE,ink,[&](float u){return f.p(-1.257f+.576f*u,.677f-.119f*sn(pi*u),.013f);},[&](float u){return .016f*sn(pi*u)+.001f;});
 spindle(s,{0,1.948f,.017f},{.017f,2.382f,.143f},.278f,.263f,skin,FACE,29,.031f);
 {
   float recoil=g(t,.467f,.059f),gaze=-.389f+.329f*inhale+.936f*S(.543f,.642f,t);
   float yaw=.379f-.193f*inhale-.221f*kick+.303f*turn;
   V p={-.086f-.089f*kick+.097f*turn,2.551f+.121f*inhale+.043f*kick-.092f*turn,.214f+.148f*turn};
   Local turnHead(s,pose(p,yaw,-.16f*inhale+.21f*recoil+.087f*turn,-.061f+.165f*kick-.083f*turn));
   face(s,false,gaze,1-.961f*g(t,.243f,.016f)-.913f*g(t,.441f,.012f)-.9f*g(t,.942f,.019f),.821f*g(t,.503f,.076f)+.251f*turn,r);
 }
 {
   V shoulder={-.587f,1.884f,.172f},elbow={-1.191f-.104f*inhale-.08f*kick,1.171f+.117f*inhale+.134f*kick,.182f};
   V wrist={-.633f-.277f*kick-.133f*turn,1.043f+.144f*inhale-.226f*kick-.113f*turn,.53f+.208f*r};
   arm(s,shoulder,elbow,wrist,scarlet,yellow);
   palm(s,wrist,wrist+V(1,-.32f+.397f*inhale-.552f*kick,.386f),Z,skin,.49f-.219f*kick,1.21f,1,1.03f);
 }
 {
   float spread=S(.39f,.53f,t)-.218f*S(.623f,.837f,t);
   V shoulder={.574f,1.817f,.123f};
   V elbow={1.168f+.144f*spread,1.261f+.308f*spread,.213f};
   V palmPoint=q.pin(.417f,.191f);
   V wrist=mix(palmPoint+V(.271f,.069f,-.031f),V(1.36f-.331f*turn,2.253f+.119f*turn,.644f),spread);
   arm(s,shoulder,elbow,wrist,scarlet,yellow);
   palm(s,wrist,wrist+mix(V(-.906f,-.329f,.03f),V(.481f+.372f*turn,1,.113f),spread),Z,skin,.773f-.597f*spread+.212f*turn,1+.59f*spread,-1);
 }
 measure(s,q,f);
}
void runaway(Stage&s,float t){
 if(t<.425f||t>.598f)return;
 Fit q{.425f};
 V a=q.root()(q.pin(.41f)),d={1.017f,1.521f,8.42f};
 float v=(t-.425f)/.173f;
 V p=a+d*v-Y*(.518f*v*v);
 if(s.cam.f.inverse(p).z>-.562f)return;
 Local flying(s,pose(p,.401f+v*8.21f,.729f*v,8*v));
 clasp(s,{},.093f);
 for(float k:{-1.f,1.f})sweep(s,{k*.022f,0,-.013f},{k*.048f,.047f,-.126f},{.032f,.024f,-.194f},{k*.069f,-.051f,-.225f},.0041f,cream);
}
void offer(Stage&s,Fit q){
 float up=S(.513f,.804f,q.t),bounce=g(q.t,.821f,.044f),tilt=.126f*sn(12*q.t)*up;
 V grip={2.12f-.851f*up,1.265f+1.015f*up+.066f*bounce,.376f};
 {
   Local girl(s,pose({2.672f,.023f,-.49f},-.356f,0,.061f+.084f*up));
   Form sari({{-1.15,.47,.49},{.076,.524,.468},{.529,.491,.396},{.996,.362,.344},{1.287,.41,.339},{1.548,.531,.373},{1.729,.467,.367},{1.854,.284,.287},{1.909,.119,.161}},jade,.037f);
   sari.draw(s,71,57);
   for(int j=-3;j<=3;j++){
      float x=j*.326f;
      s.tube(39,6,LINE,j==3?yellow:ink,[&](float u){return sari.p(x*(1.08f-.369f*u),u*.481f,.009f);},[&](float u){return .012f*sn(pi*u)+.0004f;});
   }
   for(int j=0;j<2;j++)s.grid(51,6,j?GOLD:CLOTH,j?yellow:verm,1,1,[&](float u,float v){
      float h=.281f+.576f*u+.066f*sn(3*u);
      return sari.p(-1.27f+2.499f*u+(j?.074f*v:.693f*v),h,.032f+j*.021f);
   });
   spindle(s,{0,1.806f,0},{0,2.262f,.084f},.179f,.154f,pale,FACE,22);
   for(int j=0;j<2;j++)s.tube(28,8,GOLD,j?yellow:cream,[&](float u){return sari.p(-.912f+1.793f*u,.853f-.131f*sn(pi*u)+.052f*j,.067f);},.019f);
   Local head(s,pose({-.021f,2.281f,.033f},-.189f-.189f*up,-.052f+.041f*up,-.146f+.263f*up));
   Local fine(s,scale({},.803f));
   face(s,true,-.943f+.201f*up,1-.926f*g(q.t,.712f,.019f),.48f*up,0);
 }
 V shoulder={2.132f,1.724f,-.502f},wrist=grip+V(.186f,.042f,-.037f);
 V elbow=hinge(shoulder,wrist,.667f,.667f,-Y-X*.92f);
 arm(s,shoulder,elbow,wrist,verm,yellow,true);
 palm(s,wrist,grip,Z,pale,.993f,1,-1,.907f);
 {
   V a={2.901f,1.71f,-.206f},e={3.216f,1.037f,.111f},b={2.569f,.941f,.391f};
   arm(s,a,e,b,verm,yellow,true);
   palm(s,b,b-X-Y*.331f,Z,pale,.27f,.967f,-1,.941f);
 }
 Local lower(s,pose(grip-Z*.094f,-.272f+.148f*up,0,tilt*.716f-.042f*up));
 Local full(s,Frame{{},X*1.332f,Y*1.203f,Z*1.124f});
 sweep(s,{0,-.176f,0},{-.012f,-.008f,.016f},{.094f,.062f,.012f},{.006f,.089f,.014f},.011f,ink,.012f);
 sweep(s,{.03f,.084f,0},{-.081f,.119f,.007f},{-.106f,.024f,.01f},{-.086f,.008f,.01f},.012f,ink,.011f);
 for(float d:{-1.f,1.f}){
   plank(s,{0,-.137f,0},{.711f*d,-.414f,0},.039f,.067f,brown,WOOD);
   V shoulder={d*.631f,-.401f,0},elbow={d*.851f,-.861f,-.018f},wrist={d*.897f,-1.408f+.071f*sn(q.t*18),.094f};
   arm(s,shoulder,elbow,wrist,sea,yellow);
 }
 Form jacket({{-1.738,.636,.176},{-1.697,.777,.241},{-1.313,.881,.287},{-.944,.807,.286},{-.623,.797,.244},{-.433,.76,.194},{-.339,.544,.137},{-.219,.241,.102},{-.198,.171,.086}},teal,.041f);
 jacket.draw(s);
 for(float d:{-1.f,1.f}){
  s.grid(32,6,CLOTH,cream,1,1,[&](float u,float v){return jacket.p(d*(.08f+.572f*u+.47f*v*u),.504f+.403f*u,.032f);});
  s.tube(32,7,LINE,ink,[&](float u){return jacket.p(d*(.08f+.572f*u),.504f+.403f*u,.044f);},.012f);
  s.tube(27,7,LINE,ink,[&](float u){return jacket.p(d*(.341f+.776f*u),.312f-.043f*sn(pi*u),.016f);},[&](float u){return .016f*sn(pi*u)+.001f;});
 }
 s.tube(37,7,LINE,ink,[&](float u){return jacket.p(.018f,u*.531f,.017f);},.013f);
 for(int j=0;j<2;j++)s.tube(41,7,LINE,j?yellow:ink,[&](float u){return jacket.p((u-.5f)*pi,.094f+j*.018f,.009f);},.009f);
 s.tube(48,6,LINE,violet,[&](float u){return jacket.p(-.951f+1.895f*u,.703f-.149f*sn(pi*u),.009f);},[&](float u){return .012f*sn(pi*u)+.001f;});
 for(int i=0;i<4;i++)clasp(s,jacket.p(.014f,.176f+i*.103f,.026f),.049f);
}
void run(Stage&s){
 float t=s.t,travel=S(.032f,.843f,t),pull=S(.391f,.86f,t);
 s.cam=View(s.W,s.H,{-1.538f+1.748f*travel,1.613f+.546f*travel,8.972f-.611f*travel},{-.511f+.693f*travel,1.871f-.102f*travel,.299f},1.351f-.311f*pull);
 s.def=paper;
 // Trowelled ochre alcove with one plinth and two brass pegs.
 block(s,{0,2,-2.467f},{15,11,.274f},paper,WALL);
 block(s,{0,.236f,-2.214f},{13,.517f,.193f},peach,WALL);
 for(float y:{.2f,.398f,.548f})block(s,{0,y,-2.03f},{13,.022f,.076f},brown,WALL);
 for(int j=-1;j<=1;j+=2){
   V o={j*3.39f,0,-1.84f};
   spindle(s,o,o+Y*5,.134f,.139f,peach,WOOD,21);
   for(float y:{.119f,.218f,3.513f,3.649f})torus(s,o+Y*y,.139f,.141f,.033f,brown,WOOD,21);
   sweep(s,o+Y*3.06f,o+Y*3.619f-X*(.481f*j),o+Y*3.931f-X*(1.016f*j),o+Y*4.472f-X*(3.393f*j),.042f,brown,.011f);
 }
 Fit q{t};model(s,q);offer(s,q);runaway(s,t);
 s.develop([&](Surface a,int x,int y){
   V c=a.c,n=a.n,p=a.p;
   float light=dot(n,unit(V(-.419f,.657f,.679f)));
   if(a.mat==TILE){
      int j=int(a.u*65);
      float edge=abs(a.v-.5f);
      if(edge>.432f||pd(a.u*65)<.087f&&a.v<(j%5?.42f:.77f))c=ink;
   }
   if(a.mat==WALL)return c*(.98f+.026f*n2(2*p.x,2*p.y));
   if(s.control){
      c*=.57f+.48f*pos(light);
      return mix(c,ink,.81f*rim(s,x,y,2,.0041f));
   }
   if(a.mat==PAINT){
     float u=a.u,w=abs(a.v);
     float feather=S(w+.0024f,w-.0024f,u),side=a.v<0?.45f:1.f;
     float wash=side*bell(u/(.032f+4.1f*w));
     float pool=.101f*S(.123f,-.877f,light);
     c=mix(c,brown,pool+.64f*wash);
     c=mix(c,ink,feather);
   }
   if(a.mat==CLOTH||a.mat==FACE||a.mat==HAIR||a.mat==SHOE||a.mat==WOOD){
      c=mix(c,brown,.202f*S(.236f,-.582f,light));
   }
   float rimInk=rim(s,x,y,2,.0046f);
   if(a.mat==GOLD)c=mix(c,cream,.459f*S(.521f,.973f,light));
   if(a.mat==LINE||a.mat==EYE||a.mat==IRIS||a.mat==GLINT)return c;
   return mix(c,ink,.947f*rimInk);
 });
 tooth(s,3.6f,2.23f,.046f);
}
}
