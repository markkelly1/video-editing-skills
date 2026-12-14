// Flight through staggered diving decks. Metres, 24 exposures a second, water at y=0.
#pragma once
#include "mirror.hpp"
#include "rider.hpp"
namespace Dive{
enum {concrete,stone,wet,steel,light,ground,tiles,deep,foam,drop,skin,suit,matte,signal,loft,rail};
const Ink cement(0xb6b4aa,concrete),pier(0xaaa69c,stone),red(0xff3614,suit),chalk(0xe7efea,matte),black(0x1a262c,steel),
        flesh(0xcf855a,skin),lip(0x942f29,skin),bronze(0x75402c,skin),hair(0x21202a,matte),enamel(0x94c3c0,tiles),
        green(0x289398,deep),white(0xd0f6ed,foam),aqua(0x85cfcf,drop),sunlit(0xf9fff1,light),copper(0xc85635,signal);
constexpr float level=10.14f;
struct Pool:Mirror{
 float t,seconds,immersion,waterline,contact;
 V centre,hip,burst;
 Basis body;
 void athlete(){
   auto q=[&](Pts v){return cue(t,v);};
   auto dir=[&](float a){return V(sn(a),cs(a),0);};
   float spin=q({{0,.192f},{12,-.064f},{23,.46f},{30,.204f},{37,.469f},{44,1.023f},{50,1.698f},{56,2.449f},{62,2.941f},{69,3.136f},{82,3.149f}});
   float fold=1.242f*pulse(t,34,45,49,62);
   float chest=spin+fold*.933f,legs=spin-fold*1.137f;
   V up=dir(chest),feet=-dir(legs);
   float armangle=q({{0,2.617f},{13,.126f},{24,3.779f},{31,.144f},{38,.217f},{47,2.919f},{52,3.244f},{61,3.438f},{66,3.154f}});
   float wide=q({{0,.06f},{14,.16f},{25,.269f},{33,.072f},{38,.634f},{46,.112f},{52,.19f},{57,.854f},{67,.016f}});
   float squeeze=pulse(t,12,23,24,30);
   float tip=ease(24,30,t);
   V toe(0,level+.015f,0);
   V heel=toe-X*(.172f-.112f*tip)+Y*(.057f+.108f*tip);
   V start={-.06f+.105f,.0f,0};start.y=level+.181f+.891f*cs(.104f);
   if(t<=30){
     hip=heel+V(.107f*tip-.179f*squeeze-.039f*(1-tip),.891f-.258f*squeeze-.006f*tip,0);
   }else{
     V offset=up*.237f+feet*.126f+dir(armangle)*.032f;
     centre=start+dir(.204f)*.111f+dir(.144f)*.032f+V(2.077f*seconds,2.651f*seconds-4.905f*sq(seconds),0);
     hip=centre-offset;
     heel=hip+feet*.891f;
     toe=heel+feet*.176f+V(feet.y*-1,feet.x,0)*.018f;
   }
   body=base(hip).roll(-chest);
   auto b=body;
   // One racing suit connects pelvis to rib cage and shoulder straps.
   loft(b,{{-.107f,.064f,.094f},{-.061f,.118f,.156f},{.014f,.141f,.165f},{.144f,.091f,.119f},{.211f,.088f,.119f},{.311f,.104f,.136f,.006f},{.392f,.119f,.159f,.013f},{.456f,.088f,.154f},{.493f,.056f,.118f}},red,22);
   tube(b.at(.013f,.446f),b.at(.037f,.598f),.062f,.056f,flesh,18);
   Basis head=b.shift({.023f,.638f,0}).yaw(pi*.5f).pitch(.279f*squeeze+.128f*fold+.101f*immersion);
   Actress player{*this,flesh,lip,hair,hair,chalk,bronze};
   player.face(head,.23f,0,.01f,0);
   globe(head,{0,.049f,-.052f},{.135f,.146f,.154f},chalk,20,14);
   disc(head.at(0,.052f,-.018f),head.y,.154f,.033f,red,23);
   globe(head,{0,-.014f,.109f},{.129f,.022f,.031f},hair,17,8);
   for(int k:{-1,1}){
    V start=hip+Z*.081f*k,ankle=heel+Z*.061f*k;
    V knee=hinge(start,ankle,.452f,.449f,t<=30?X:unit(V(-feet.y,feet.x,.012f*k)));
    Basis thigh=along(start,knee,Z),calf=along(knee,ankle,Z);
    float l=len(knee-start),r=len(ankle-knee);
    loft(thigh,{{-.052f,.061f,.066f},{.015f,.083f,.083f},{.088f,.091f,.079f},{.196f,.082f,.069f},{l*.846f,.064f,.052f},{l,.054f,.046f},{l+.018f,.043f,.04f}},flesh,17);
    ball(knee,.055f,flesh,13,9);
    loft(calf,{{-.031f,.039f,.041f},{0,.056f,.046f},{.068f,.064f,.051f},{.135f,.065f,.058f},{.226f,.059f,.046f},{r*.797f,.038f,.031f},{r+.021f,.032f,.031f}},flesh,17);
    Basis foot=along(ankle,toe+Z*(k*.061f),Z);
    loft(foot,{{-.054f,.029f,.021f},{.009f,.045f,.032f},{.091f,.029f,.036f},{.151f,.023f,.042f},{.169f,.014f,.037f}},flesh,14);
    V shoulder=b.at(.006f,.439f,.167f*k);
    V arm=unit(dir(armangle)+Z*(k*(wide-.221f*ease(59,67,t))));
    arm=unit(mix(arm,unit(heel-shoulder+feet*.013f+Z*.041f*k),pulse(t,41,44,49,56)));
    V wrist=shoulder+arm*(.595f-.067f*squeeze-.051f*fold);
    V elbow=hinge(shoulder,wrist,.307f,.291f,b.x*-1+Z*.291f*k);
    Basis upper=along(shoulder,elbow,Z),fore=along(elbow,wrist,Z);
    float a=len(shoulder-elbow),d=len(wrist-elbow);
    loft(upper,{{-.053f,.031f,.035f},{.008f,.067f,.068f},{.074f,.067f,.059f},{.171f,.049f,.051f},{a,.039f,.044f},{a+.023f,.033f,.032f}},flesh,15);
    loft(fore,{{-.019f,.032f,.031f},{.037f,.046f,.041f},{.084f,.053f,.042f},{d-.037f,.027f,.023f},{d+.009f,.023f,.026f}},flesh,15);
    player.hand(wrist,arm,b.z*k,flesh,.036f);
   }
 }
 void deck(float y,float edge,float z,float width,float h){
   float length=edge+4.936f;
   if(control){
     box({edge-length*.5f,y-.074f,z},{length,.148f,width},black);
     for(int i:{-1,1}){
       V p(-3.972f,0,z+i*(width*.5f-.061f));
       rod(p,p+Y*(y-.131f),.071f,black,11);
       rod(p+Y*(y-.071f),V(edge-1.008f,y-.071f,p.z),.062f,black,9);
       rod(p+Y*(y-2.104f),V(edge-1.009f,y-.086f,p.z),.047f,black,9);
     }
   }else{
     V p(edge-length*.5f,y-h*.5f,z);
     box(p,{length,h,width},cement);
     // Narrow drip recess below a deep board-marked projection.
     box(p+Y*(.5f*h-.083f),{length+.044f,.129f,width+.052f},Ink(0xbebbb2,concrete));
     box(p-Y*(.536f*h)-X*.512f,{length-1.122f,.124f,width*.791f},pier);
     for(int i:{-1,1}){
       float a=z+i*width*.316f;
       box({-2.872f,y-h-.279f,a},{3.892f,.639f,.459f},pier);
       beam({-.934f,y-h-.073f,a},{-2.913f,y-h-1.553f,a},.562f,.729f,cement,Z);
     }
     box({-4.296f,y+.521f,z+width*.5f-.183f},{1.243f,1.044f,.362f},pier);
   }
   for(int i:{-1,1}){
    float q=z+i*(width*.5f-.131f);
    V a={-3.75f,y+.911f,q},b={edge-1.151f,y+.911f,q};
    rod(a,b,.032f,copper,10);
    for(int j=0;j<=4;j++){
      V p=mix(a,b,.25f*j);
      rod(p,p-Y*.926f,.023f,copper,9);
    }
    rod(a-Y*.421f,b-Y*.421f,.016f,copper,7);
   }
   box({edge-.122f,y+.008f,z},{.204f,.016f,width+.012f},green);
 }
 void tower(){
   if(!control){
    box({-4.16f,5.61f,-.081f},{1.387f,12.239f,6.619f},pier);
    box({-3.26f,4.886f,-.284f},{.871f,10.51f,1.089f},cement);
    for(int i:{-1,1})box({-4.027f,4.813f,i*2.524f},{2.681f,10.024f,1.056f},pier);
   }
   for(int j=0;j<4;j++){
    V p(-3.226f,2.475f*j,-1.243f);
    if(j%2)p.z=1.243f;
    V run=Z*(j%2?-1:1);
    for(int k=0;k<12;k++){
     V q=p+run*(k*.207f)+Y*(.206f*k);
     box(q,{1.303f,.186f,.237f},control?black:cement);
     if(k%3==2)rod(q+X*.621f,q+X*.621f+Y*.941f,.021f,copper,7);
    }
    rod(p+X*.621f+Y*.921f,p+X*.621f+run*2.444f+Y*3.396f,.037f,copper,9);
   }
   deck(level,.021f,0,2.082f,.864f);
   deck(7.479f,1.112f,-2.142f,2.211f,.947f);
   deck(5.141f,3.642f,2.579f,1.945f,1.321f);
   deck(2.526f,.261f,-.61f,2.611f,.803f);
 }
 void baths(){
   // North light through concrete fins across an otherwise cool municipal hall.
   for(int j=0;j<12;j++){
     float x=-12.49f+2.411f*j;
     box({x,7.89f,-7.231f},{2.408f,22.281f,.229f},sunlit);
     if(x<-.45f||x>7.68f)box({x-1.198f,7.89f,-6.722f},{.316f,22.28f,1.47f},control?black:cement);
     if(x<-3.36f||x>8.f)for(int k=-1;k<=1;k++)box({x+.597f*k,7.42f,-7.061f},{.041f,22.298f,.091f},black);
   }
   for(float y:{3.644f,6.996f,15.813f})box({0,y,-6.817f},{31,.374f,.77f},control?black:cement);
   box({0,2.138f,-6.721f},{31,4.171f,.561f},control?black:pier);
   box({0,3.828f,-6.08f},{31,.591f,1.132f},control?black:cement);
   if(!control)for(int i=-4;i<=4;i++)box({3.684f*i,1.712f,-6.127f},{.468f,3.606f,.742f},pier);
   box({0,.427f,-6.217f},{32,.842f,1.421f},enamel);
   box({0,.221f,-5.951f},{33,.131f,1.104f},deepInk());
   box({0,.033f,-5.681f},{33,.116f,.461f},chalk);
   for(int i:{-1,1}){
     V p(-.173f+i*7.517f,.195f,-5.564f);
     for(int k:{-1,1})torus(p+X*k*.267f,Y,Z,.491f,.032f,black,23,7,-1.194f,1.622f);
   }
 }
 Ink deepInk(){return green;}
 void plunge(){
  float t=immersion;if(t<=0)return;
  float crown=pos(t*(.923f-t))*2.201f;
  if(crown>.007f){
   mesh(96,6,[&](float u,float v){float a=tau*u;float height=crown*(.521f+.093f*sn(a*13)+.064f*sn(a*27)+.151f*cs(a*8));float r=.13f+.314f*t+v*height*.535f;return burst+xz(a)*r+Y*(.022f+v*height);},white,true,true);
  }
  // A narrow returning jet trails the entry crown, then breaks into ballistic drops.
  for(int i=0;i<43;i++){
    float lag=.142f+.264f*randf(i+38),v=4.664f+1.835f*randf(i,17),u=t-lag;
    float a=i*2.399971f;V d=xz(a);
    if(u<=0||u>v/4.905f)continue;
    float r=.068f+.286f*randf(i),h=u*(v-4.905f*u);
    auto path=[&](float k){
      float y=h*k;
      float x=(.161f+.174f*randf(i))*(1-k)*expf(-2*t)+r*u*sq(k)+.034f*sn(8.f*k+1.17f*i);
      return burst+d*x+Y*y+X*(.073f*sq(k));
    };
    trail(path,[&](float k){return (.008f+.132f*sq(1-k))*(.79f+.296f*sn(26.f*k+i*18.7f+u*14.34f))*ease(.041f,.284f,u)*ease(1.486f,.887f,u);},i%3?white:aqua,11,5);
  }
  for(int i=0;i<346;i++){
    float a=i*2.39996f;
    float u=t-.024f-.482f*randf(i,34);
    float v=2.313f+4.932f*randf(i,23),speed=(.228f+1.30f*randf(i,71))*(1.201f-.062f*v);
    float y=u*(v-4.905f*u);
    if(u<=0||y<.026f)continue;
    V p=burst+xz(a)*(.104f+u*speed)+Y*y;
    float r=.005f+.013f*randf(i+71);
    V d=unit(xz(a)*speed+Y*(v-9.81f*u));
    V tangent=unit(cross(d,Y));
    oval(p,tangent*r,d*r*(1.176f+.224f*fabsf(v-9.81f*u)),cross(d,tangent)*r*.844f,i%3?aqua:white,7,5);
  }
 }
 Pool(float f):t(f<=30?f:30+(f-30)*.732f){
   seconds=pos(t-30)/24.f;immersion=pos(t-71.869f)/24.f;
   burst={3.696f,0,0};
   if(t<78.f)athlete();
   tower();baths();plunge();
   float arc=ease(0,87,t),follow=ease(43,77,t),settle=ease(76,113,t);
   float x=-.689f+3.817f*ease(25,81,t)-.462f*settle;
   float y=10.319f+.34f*ease(17,36,t)-9.137f*follow+.396f*settle;
   V aim={x,y,.293f};
   float theta=.377f-.501f*arc+.593f*settle;
   float dist=8.193f+.933f*ease(0,52,t)-.923f*settle;
   cam.look(aim+V(sn(theta)*dist,-1.029f+1.629f*follow-.697f*settle,cs(theta)*dist),aim,53.781f+.961f*arc);
   sun={unit(V(.94f,1.24f,.456f)),aim,15.477f,1854,.013f};aoSize=.263f;
 }
 V sky(V v)const{return mix(rgb(0xd2dfe0),rgb(0x95c2ce),ease(-.139f,.336f,v.y));}
 V surface(const Pixel&a,const Raster&r)const{
   V p=a.p,n=a.n,c=a.ink.color,v=-a.ray;
   int m=a.ink.mat;
   float up=pos(n.y),l=pos(a.nd)*a.l,edge=pow4(1-a.nv);
   float spec=pos(dot(n,unit(v+sun.dir)));
   if(m==ground){
    float radial=sqrtf(sq(p.x-burst.x)+sq(p.z));
    float ripple=noise(p.x*2.671f+t*.022f,p.z*7.71f+t*.053f),fine=noise(9.041f*p.x+p.z,32.18f*p.z-t*.128f);
    float radialPhase=radial+.043f*ripple+.007f*fine;
    float wave=(sn(21.27f*radialPhase-26.47f*immersion)+.414f*sn(39.22f*radialPhase-43.81f*immersion))*gauss((radial-1.412f*immersion)*1.183f)*ease(0,.21f,immersion)*expf(-.53f*immersion);
    V reflect=image(a,r,1.33f*ripple+8.127f*wave,3.956f*ripple+1.932f*fine+12.47f*wave);
    float caustic=pow16(sat(.641f+.334f*fine+.221f*ripple));
    V deep=V(.012f,.284f,.334f)+V(.021f,.287f,.26f)*l+V(.081f,.397f,.323f)*caustic;
    V lit=mix(deep,reflect,.226f+.331f*edge);
    lit+=V(.513f,.726f,.631f)*pow8(pos(fine*.391f+ripple*.473f+wave*.597f));
    if(t>71)lit+=V(.387f,.467f,.461f)*gauss(radial/(.287f+.392f*immersion))*expf(-.684f*immersion)*(.641f+.373f*ripple);
    return lit+V(.364f,.411f,.461f)*pow4(pos(wave*.953f));
   }
   if(m==light)return mix(V(1.117f,1.154f,1.139f),V(.617f,.822f,.884f),ease(4,17,p.y));
   if(m==foam||m==drop){
    float k=ease(.04f,.341f,p.y);
    return c*(.727f+.202f*l+.224f*k+.153f*pos(-n.y))+V(.319f)*edge;
   }
   if(m==concrete||m==stone){
     float ax=fabsf(n.x),ay=fabsf(n.y);
     float u=ax>.52f?p.z:p.x,w=ay>.52f?p.z:p.y;
     if(m==stone)std::swap(u,w);
     float band=w*5.322f,j=floorf(band),k=fract(band);
     float grain=.17f*noise(u*2.483f,w*116.42f)+.061f*noise(u*8.11f,w*67.912f)+.051f*noise(u*43.331f,w*72.71f);
     float stain=.133f*noise(u*.441f,w*.593f)+.094f*noise(u*2.882f,w*.735f);
     float seam=1-.217f*ease(.034f,.002f,min(k,1-k))-.08f*ease(.008f,.0003f,fabsf(fract(u*.387f+.299f*j)-.5f));
     float du=(fract(u*1.161f+.143f)-.5f)/1.161f,dv=(fract(w*1.33f+.247f)-.5f)/1.33f;
     float tie=ease(.034f,.023f,sqrtf(sq(du)+sq(dv)));
     float leak=.082f*gauss(du*28)*ease(0,-.177f,dv)*ease(-.36f,-.22f,dv);
     c*=(.969f+grain*.666f+stain*.728f+.047f*signedf(int(j)))*seam*(1-.53f*tie-leak);
     c+=V(.158f*gauss((sqrtf(sq(du)+sq(dv))-.036f)*197.f)*pos(dv*33));
     float side=pos(dot(n,unit(V(-.311f,.442f,-.83f))));
     float bounce=expf(-pos(p.y)*.521f);
     V ambient=V(.328f,.379f,.418f)+V(.093f,.11f,.14f)*up+V(.097f,.162f,.152f)*side;
     ambient+=V(.027f,.283f,.251f)*bounce*(.63f+.38f*pos(-n.y));
     if(p.z < -5.46f&&p.y<4.21f){
        float slit=ease(.091f,.277f,p.x-.849f*p.y-4.721f);
        l*=slit;ambient*=.68f+.31f*slit;
     }
     V colour=c*(ambient+V(.849f,.729f,.559f)*l);
     return colour*(1.f-.453f*a.ao);
   }
   if(m==tiles){
      float g=fabsf(fract(p.x*2.443f)-.5f),h=fabsf(fract(p.y*2.347f)-.5f);
      c*=.827f-.16f*ease(.052f,.006f,min(g,h));
   }
   V lit=c*(V(.49f,.511f,.55f)+V(.741f,.621f,.472f)*l+V(.128f,.131f,.145f)*up);
   if(m==suit||m==skin||m==matte)lit+=c*.138f+V(.381f,.294f,.163f)*edge+V(.293f,.172f,.097f)*pow32(spec);
   if(m==steel||m==signal)lit+=V(.241f,.289f,.321f)*pow16(spec);
   return lit*(1.f-.352f*a.ao);
 }
 Frame print(int w,int h){
   if(t>45){silver(*this,w,h);duplicate.blur(1);}
   box({0,-.138f,0},{40,.276f,32},Ink(0x279394,ground));
   Frame f=develop(*this,cam,sun,w,h,2,*this);
   f.halo(.333f,.866f,.009f);grain(f,.019f,.143f);return f;
 }
};
}
