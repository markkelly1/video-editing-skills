#pragma once
namespace Crinkle {
enum {FILM=510,PLATE,CRISP,BELT,MOULD,WALL,SHADE};
const V red=rgb(0xf22a31),fuschia=rgb(0xd11037),mango=rgb(0xffc424),yellow=rgb(0xffdf35),black=rgb(0x170f24),teal=rgb(0x158e89),aqua=rgb(0x72e5c7),ivory=rgb(0xfff1cc),night=rgb(0x12373c),chrome=rgb(0xb4d1c1);
struct Pressure{float nip,inflate,split,vent,advance,y,width,depth;};
Pressure state(float f){
 float nip=smooth5(2,72,f)-.14f*s(82,113,f);
 float split=s(65,80,f);
 float vent=s(78,113,f);
 float shove=smooth5(68,141,f);
 float beat=pos(f-70);
 float inflate=nip-.729f*vent-.077f*split*sinf(.424f*beat)*expf(-.063f*beat);
 float y=.841f-.619f*smooth5(-23,71,f)-.079f*shove;
 return {nip,inflate,split,vent,shove,y,1.483f-.301f*nip,.692f+.531f*inflate};
}
float smile(float u){return .412f+.082f*sq(min(1.f,abs(u)*1.47f));}
float gap(float u){
 float t=pos(1-sq(u/.686f));
 return .154f*powf(t,.574f);
}
// Artwork is engraved on the unwrapped web. Coordinates are independent of
// inflation, cheek travel, the puckered cut and terminal crimps.
V flexo(float u,float v,bool face){
 float w=abs(u);
 float stripe=abs(frac((u+.272f*v)*3.57f)-.5f);
 V inked=mix(red,ivory,ink(stripe-.213f,.007f));
 if(!face){
  float centre=ink(disk(w,(v-.531f)*1.73f,.912f),.013f);
  return mix(inked,red,centre);
 }
 float y=v-smile(u);
 float sign=ink(disk(u,(v-.506f)*1.974f,.847f),.008f);
 V field=mix(mango,yellow,s(.147f,.791f,v));
 if(v>.181f&&v<.819f){
  float dotSize=ink(disk(frac(u*37)-.5f,frac(v*71)-.5f,.158f),.077f);
  field=field*(1-dotSize*.072f);
 }
 V c=mix(inked,field,sign);
 float cheek=disk((w-.684f)*.873f,(v-.469f)*1.69f,.141f);
 c=mix(c,rgb(0xf25238),ink(cheek,.007f));
 for(int j=0;j<3;j++){
  float x=.612f+.053f*j;
  c=mix(c,ivory,ink(seg(w,v,x,.467f,x+.038f,.515f)-.009f,.003f));
 }
 // Broad clamshell of teeth with the lip cut running down its centre.
 float t=pos(1-sq(u/.697f));
 float mouth=max(w-.699f,max(y-.052f*t,-y-.154f*sqrtf(t)));
 c=mix(c,black,ink(mouth,.004f));
 float divider=abs(frac(u*6.7f-.074f*v)-.5f);
 float teeth=ink(max(w-.594f,max(y-.032f*t,-y-.032f*t)),.003f)*s(.011f,.041f,divider);
 c=mix(c,ivory,teeth);
 c=mix(c,rgb(0xfe4949),ink(max(mouth+.017f,disk(u+.051f,(y+.159f)*2.793f,.174f)),.006f));
 c=mix(c,black,ink(disk(w-.678f,(v-.491f)*1.74f,.044f)));
 float dx=w-.253f+.146f*(v-.621f),dy=(v-.641f)*1.681f;
 float oval=hypot2(dx*1.29f,dy*.764f);
 c=mix(c,black,ink(oval-.184f,.006f));
 c=mix(c,ivory,ink(disk(dx+.038f,dy-.089f,.051f)));
 c=mix(c,ivory,ink(disk(dx-.044f,dy-.045f,.021f)));
 float brow=max(abs(dx)-.153f,abs(dy-.277f+.88f*sq(dx)-dx*.231f)-.021f);
 c=mix(c,black,ink(brow,.005f));
 float nose=disk(u,(v-.528f)*1.97f,.061f);
 c=mix(c,red,ink(nose));
 c=mix(c,ivory,ink(disk(u+.018f,(v-.536f)*1.96f,.016f)));
 return c;
}
V surface(Stage&d,int m,V p,V n,V e,V c,V uv,int x,int y,float z){
 if(m==FILM||m==PLATE){
   float u=uv.x,v=uv.y;
   c=flexo(u,v,m==PLATE||!control);
   if(m==FILM&&abs(v-.503f)>.437f){
     float crimp=cosf(u*168);
     c=c*(.917f+.076f*crimp);
     if(abs(abs(v-.5f)-.45f)<.006f)c=ivory;
   }
   if(m==PLATE&&max(abs(u),abs(v-.503f)*1.976f)>.863f)c=black;
   float l=dot(n,d.lamp),a=d.ao(x,y,n,z),s0=d.shade(p,n);
   float gloss=pow16(sat(dot(n,norm(d.lamp+e))));
   V r=reflect(-e,n);
   float strip=pulse(-.661f,-.562f,-.479f,-.398f,r.x)*s(-.47f,.39f,r.y)+pulse(.533f,.594f,.689f,.748f,r.x)*s(-.1f,.41f,r.y);
   float seam=ink(abs(v-smile(u))-.0036f,.002f)*s(.684f,.659f,abs(u));
   c=mix(c,black,seam);
   float crinkle=noise2(u*166,v*331);
   float lum=.72f+.376f*sat(l)*s0+.062f*n.y+.023f*crinkle;
   return c*lum*(.72f+.28f*a)+V{1,.941f,.821f}*((49*strip+38*pow4(gloss)+17*gloss)*s0+23*pow4(1-dot(n,e)));
 }
 if(m==CRISP){
   float grain=noise(uv*53),crumb=noise(uv*137),roast=noise(uv*14);
   V skin=mix(rgb(0xf18518),rgb(0xffdb62),sat(.674f+.277f*roast+.266f*grain));
   float spice=s(.713f,.82f,noise(uv*32));
   skin=mix(skin,rgb(0xc54112),spice*.67f);
   skin=skin*(1+.07f*crumb-.18f*s(.831f,1.023f,uv.z));
   n=norm(n+V{.133f*grain,.085f*crumb,.077f*roast});
   return d.base(MATTE,p,n,e,skin,uv,x,y,z)+V{58,29,6}*pow4(1-dot(n,e));
 }
 if(m==BELT){
  float k=abs(frac(uv.y*7.41f)-.5f);
  c=c*(.841f+.159f*ink(k-.267f,.045f));
  if(uv.x>.29f&&uv.x<.74f)c=mix(c,mango,ink(abs(frac(uv.y*1.129f-.926f*abs(uv.x-.519f))-.49f)-.076f,.018f));
 }
 if(m==WALL){
  c=c*(.895f+.087f*cosf(19*p.x)+.064f*noise(p*26));
 }
 return d.base(m,p,n,e,c,uv,x,y,z);
}
V crinkle(float u,float v,float side,Pressure a){
 float theta=u*pi*.5f,z=cosf(theta),x=sinf(theta);
 float w=abs(u),edge=abs(v-.5f)*2,central=pos(z);
 float seal=1-s(.733f,.924f,edge);
 float tunnel=.103f+a.inflate*.041f;
 float split=a.split*gap(u),roll=gauss((v-smile(u))/.077f)*s(.76f,.46f,w);
 float pleat=gauss((v-smile(u))/.222f);
 float wrinkles=.033f*sinf(33*u+3.2f*sinf(8*v+u*5))+.02f*sinf(69*u+v*12);
 float pinch=s(.33f,.98f,edge)*(.021f+.97f*seal)*(.077f*sinf(16*u+9*v)+wrinkles);
 float squish=1-.073f*sq(edge)+.063f*a.inflate*gauss((v-.48f)/.217f);
 float sx=a.width*signpow(x,.964f)*squish;
 sx=mix(sx,x*a.width*1.111f,s(.74f,.96f,edge));
 sx-=copysignf(a.split*.041f*roll*w,x);
 sx+=.027f*sin(26*v+u)*s(.531f,.93f,abs(x))*a.inflate;
 float sy=a.y+3.36f*v+.112f*sinf(u*3.f+.637f)*sq(edge)+.038f*cosf(u*17.33f)*sq(edge);
 sy+=side*split*2.48f*pleat;
 sy+=copysignf(.016f,v-.5f)*s(.979f,1.f,edge)*cosf(168*u);
 float puff=gauss((w-.49f)/.187f)*gauss((v-.491f)/.114f)*a.inflate;
 float sz=a.depth*signpow(z,.679f)*seal*(.97f-.128f*sq(edge))+pinch*z;
 sz+=central*(.027f*wrinkles+.205f*puff+tunnel*roll-.086f*a.split*roll);
 sz+=z*(1-seal)*(.027f+.012f*sinf(168*u));
 sz+=z*.026f*sinf(11*u+24*v)*gauss((w-.823f)/.156f);
 return {sx,sy,sz};
}
void bag(Stage&d,Pressure a){
 for(float side:{-1.f,1.f}){
  d.grid(FILM,254,64,[&](float h,float t){
   float u=h*4-2;
   float v=mix(smile(u),side>0?1.f:0.f,t);
   return Vertex{crinkle(u,v,side,a),ivory,{u,v,0}};
  },true);
  d.grid(FOG,116,3,[&](float h,float t){
   float u=(h-.5f)*1.373f,v=smile(u);
   V lip=crinkle(u,v,side,a);
   return Vertex{lip-Z*(.156f*t)+Y*(side*.046f*t),black,{u,v,0}};
  });
 }
 // A dark foil lining remains visible behind the opening.
 d.grid(SHADE,63,18,[&](float h,float t){
   float u=(h-.5f)*1.466f;V p=crinkle(u,smile(u),0,a);p.y+=1.22f*(t-.5f);p.z-=.383f;
   return Vertex{p,black,p};
 });
 if(control){
  for(float k:{-1.f,1.f})d.grid(PLATE,75,24,[&](float h,float v){
    float u=(h-.5f)*1.809f,g=smile(u)+k*gap(u)*.893f;
    float t=mix(g,k>0?.969f:.04f,v);
    V q={u*1.266f,a.y+3.36f*t,a.depth+.186f};
    return Vertex{q,ivory,{u,t,0}};
  });
 }
}
void chip(Stage&d,Pressure a){
 if(d.frame<69)return;
 float t=a.advance,offer=s(72,112,d.frame);
 float wob=pos(d.frame-107);
 float reach=mix(.194f,2.79f,t);
 float y0=a.y+3.36f*.418f;
 float start=a.depth-.682f;
 auto point=[&](float x,float v,float k){
  float z=start+reach*v;
  float r=hypot2(x,v*2-1);
  float dip=-.466f*sq(v)*offer+s(116,143,d.frame)*.14f*v;
  float corrugation=.037f*sinf(31*x+.46f*sinf(v*6));
  float y=y0+dip+.124f*sq(x)+.113f*sinf(v*3.61f)*offer+corrugation+(.036f+.007f*cosf(16*v))*k;
  y+=.054f*sinf(wob*.409f)*v*expf(-wob*.065f);
  float sx=x*(.706f+.11f*t)+t*(.145f*sin(v*2.23f))-.033f;
  return Vertex{{sx,y,z},yellow,{x,v*2,r}};
 };
 for(float k:{-1.f,1.f})d.grid(CRISP,86,54,[&](float u,float v){
   float x=u*2-1;
   return point(x,.5f+(v-.5f)*sqrtf(pos(1-sq(x))),k);
 });
 d.grid(CRISP,176,3,[&](float u,float v){return point(cosf(tau*u),.5f+.5f*sinf(tau*u),v*2-1);},true);
}
void nip(Stage&d,float side,Pressure a){
 Local machine{d,{side*(a.width+.27f),0,0},side>0?M{}:M{-X,Y,Z}};
 
 d.grid(BELT,8,28,[&](float u,float v){
  float h=.475f+2.41f*v;
  V q={-.24f+.036f*cosf(u*pi),h,(u-.5f)*2.09f};
  return Vertex{machine.at(q),night,{u,h-a.y,0}};
 });
 machine.box({0,1.679f,0},{.457f,2.445f,2.036f},night,.065f);
 for(float h:{.483f,2.909f}){
  machine.rod({0,h,-1.068f},{0,h,1.068f},.282f,black,RUBBER,44);
  machine.rod({0,h,1.04f},{0,h,1.146f},.243f,chrome,STEEL,42);
  machine.rod({0,h,1.13f},{0,h,1.173f},.176f,mango,GLAZE,32);
  for(int j=0;j<5;j++){
    V q=xy(1.257f*j+a.y/.277f)*.108f;
    machine.rod({q.x,h+q.y,1.169f},{q.x,h+q.y,1.19f},.031f,black,STEEL,8);
  }
 }
 for(int j=-2;j<=2;j++){
  float h=1.689f+.426f*j;
  machine.rod({0,h,-.991f},{0,h,1.131f},.22f,rgb(0x26464a),RUBBER,27);
  machine.ring({0,h,1.143f},.148f,.033f,chrome,STEEL);
  machine.rod({0,h,1.127f},{0,h,1.182f},.066f,night,STEEL,8);
 }
 machine.box({.479f,1.659f,0},{.653f,2.93f,2.611f},teal,.134f,GLAZE);
 machine.box({.47f,1.647f,1.293f},{.426f,2.579f,.062f},aqua,.023f,GLAZE);
 for(int i=0;i<9;i++)machine.box({.468f,.92f+.123f*i,1.332f},{.321f,.054f,.027f},night,.011f);
 for(float h:{.517f,2.764f})machine.rod({.463f,h,1.328f},{.463f,h,1.405f},.108f,chrome,STEEL,6);
 for(int i=0;i<3;i++)machine.ell({.467f,2.193f+i*.112f,1.368f},gray(.047f),i<1+int(a.split*2)?V{318,206,42}:night,LAMP);
}
void set(Stage&d){
 Pressure a=state(d.frame);
 float t=smooth5(-7,105,d.frame);
 V target=mix(V{-.08f,2.456f,.16f},V{.0f,1.857f,.569f},t);
 V eye=mix(V{-2.69f,3.543f,8.38f},V{1.18f,2.826f,8.11f},t)+V{2.449f,1.628f,.849f}*a.advance;
 d.view(eye,target,7.61f-.694f*a.nip+.586f*a.advance,target,23.5f,-.064f*(1-t)+.026f*a.advance);
 d.sun({-.55f,1,.945f},{0,1.56f,0},11.48f);
 d.softness=.078f;d.ambient=.412f;d.key={1,.885f,.71f};d.sky=rgb(0xb2eadd);d.ground=rgb(0xa24c2c);d.fill=.137f;
 d.fogColour=rgb(0x117c78);d.fogAmount=.225f;d.fogEnd=9.49f;d.keep=.953f;d.bloom=.057f;d.grain=1.56f;
 Local room{d};
 d.grid(WALL,10,8,[&](float u,float v){return Vertex{{(u-.5f)*19,-.132f,v*16-8},aqua,O};});
 room.box({0,2,-4.379f},{26,15,.5f},teal,.141f,WALL);
 for(int i=-12;i<=12;i++){
  float x=i*.771f;
  room.box({x,2.2f,-3.822f},{.143f,9,.336f},aqua,.049f,STEEL);
  for(float y:{.37f,3.674f,4.019f})room.box({x+.376f,y,-3.922f},{.608f,.117f,.105f},V{297,253,175},.041f,LAMP);
 }
 for(float side:{-1.f,1.f}){
  for(int k=0;k<3;k++)room.path({{3.16f*side,-.163f,-2.f+k*.44f},{3.24f*side,2.95f,-2.f+k*.44f},{3.69f*side,3.65f,-2.f+k*.44f},{5.35f*side,3.78f,-2.f+k*.44f}},.079f,k==1?mango:chrome,STEEL);
  nip(d,side,a);
 }
 for(int j=-8;j<11;j++){
  float z=j*.378f;
  room.rod({-2.71f,-.013f,z},{2.71f,-.013f,z},.164f,j%3?teal:aqua,GLAZE,22);
 }
 bag(d,a);chip(d,a);
}
}
