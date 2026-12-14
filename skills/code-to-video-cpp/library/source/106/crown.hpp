#pragma once
#include "coupled.hpp"
#include "exposure.hpp"
namespace highrise{
enum{TOWER=114,FERRIC,AMBER,WINDOW,FROST,POOL,BEACON,DECK,SAFETY};
const V sash=rgb(0x131f2a),slate=rgb(0x243344),cobalt=rgb(0x384e5a),nickel=rgb(0x91a4b3),gilt=rgb(0xc66c25),siren=rgb(0xff300c);
const V tube=v(376,269,143),cold=v(171,259,338);
V shade(Stage& d,int m,V p,V n,V eye,V col,V uv,int x,int y,float z){
 float blitz=d.slider;
 if(m==BEACON)return col*(.49f+.67f*sat(sin(d.frame*.184f+p.x*.161f)));
 if(m==TOWER){
    float side=abs(n.z)>.6f?p.x:p.z;
    float X=side*2.9f,Y=p.y*1.726f;
    int ix=floorf(X),iy=floorf(Y);
    uint32_t tag=ix*HX+iy*HY+int(col.y*.671f)*HZ;
    float bar=s(.061f,.113f,frac(X))*s(.965f,.826f,frac(X));
    float open=s(.17f,.31f,frac(Y))*s(.83f,.71f,frac(Y));
    float on=rnd(tag);
    float light=s(.712f,.764f,on);
    float k=sat(.61f+.18f*n.x-.31f*n.y+.15f*noise2(side*.78f,p.y*.04f));
    V q=col*k+v(19,29,39);
    q+=v(28,53,69)*bar*open*(.42f+.58f*rnd(ix*5931));
    if(abs(n.y)<.7f)q+=mix(v(221,153,61),v(86,166,213),rnd(iy*197+ix/4))*bar*open*light*(.59f+.48f*rnd(ix*913));
    float haze=1-expf(-.033f*max(0.f,z-d.focus-4));
    haze=sat(.119f+haze+.11f*noise2(.113f*p.z,.221f*p.x));
    return mix(q,d.fogColour,haze)+v(26,35,46)*blitz;
 }
 if(m==WINDOW){
    float vertical=uv.y+.5f;
    float lamp=sat(.57f+.31f*sin(7.11f*uv.x+.27f*p.x));
    float blind=sat(.32f+.21f*noise2(p.x*.86f,p.z*2));
    float shade=s(.11f,.47f,vertical)*s(.791f,.631f,vertical);
    float stripe=.29f+.63f*s(.19f,.26f,frac(7*uv.x));
    return col*(.146f+.24f*lamp+.36f*shade+.15f*blind)*(.91f+.111f*stripe)+v(1,7,14);
 }
 V R=reflect(-eye,n);
 float nv=sat(dot(n,eye)),graze=pow4(1-nv);
 if(m==POOL||m==FROST){
    float fine=noise2(uv.x*53.f,uv.z*41.f+.17f*d.frame);
    float caustic=noise2(uv.x*17-uv.y*2.1f+.068f*d.frame,uv.z*13.f+uv.y*13.f);
    float fringe=s(-.22f,1.18f,uv.y);
    float foam=s(.897f,.995f,uv.y)*(.75f+.38f*caustic)+.51f*s(.947f,.983f,uv.y);
    float silver=bell(7.4f*(R.y-.21f))*.65f+pow8(sat(R.y));
    V c=mix(v(3,34,55),v(7,149,156),fringe);
    if(m==POOL)c=v(6,106,116)*(.58f+.242f*caustic)+v(61,103,127)*(.57f*graze+.647f*silver)+v(73,116,124)*pow8(sat(dot(R,norm(v(-.134f,.242f,-.91f)))));
    else{
      float sweep=bell((uv.x+.651f*uv.y+.31f)*3.f)+.49f*bell((uv.x+.56f*uv.y-2.21f)*7.f);
      float shimmer=noise2(3*uv.x+.137f*d.frame,19*uv.y);
      c+=v(74,114,111)*(.081f*caustic+.039f*fine+.096f*shimmer+.21f*sweep+foam);
    }
    V sky=strip(R,d.sky,d.ground);
    return c*(.927f+.19f*blitz)+sky*(.126f+.043f*fine);
 }
 if(m==SAFETY){
    float pattern=s(.44f,.481f,frac(4.1f*uv.x+4.9f*uv.y));
    return mix(sash,rgb(0xe99826),pattern);
 }
 if(m==DECK&&n.y>.9f){
    float k=bell((uv.x-d.knob)*.86f)*bell(uv.z*.91f);
    float oil=noise2(11*uv.x,47*uv.z);
    V bounce=uv+R*((d.wheel-.297f-p.y)/max(.001f,R.y));
    float mirror=bell((bounce.x-d.knob)*1.01f)*bell(bounce.z*.452f);
    float seam=bell((frac(uv.x*.584f)-.5f)*116)+bell((frac(uv.z*1.411f)-.5f)*106.f);
    float occ=(1-.76f*k)*(.91f+.109f*oil-.52f*seam);
    float amber=bell((uv.x-d.knob)*.824f)*s(-.67f,1.52f,uv.z);
    return v(55,78,94)*occ+v(131,41,5)*(amber*(.259f+.139f*oil)+.52f*mirror)+v(5,6,8);
 }
 float sh=d.shade(p,n),ao=d.ao(x,y,n,z),ndl=sat(dot(n,d.lamp));
 float shine=pow16(sat(dot(n,norm(eye+d.lamp))));
 V env=strip(R,d.sky,d.ground,.103f);
 float wet=noise2((uv.x+uv.z)*131,uv.y*13.f);
 if(m==AMBER){
   float k=sat(dot(n,norm(v(.727f,.64f,.76f))));
   float bounce=pow4(sat(dot(n,norm(v(-.96f,.06f,.7f)))));
   float rim=sat(.14f+.61f*nv+.14f*k)+.11f*wet;
   V c=col*(.291f+.244f*ao+.078f*k+sh*ndl*.611f+.049f*wet);
   c+=env*(.096f+.22f*graze)+v(134,79,9)*(bounce*ao+.51f*shine*sh);
   return c*(.871f+.193f*rim)+v(163,93,31)*k*sh*.203f;
 }
 float gleam=pow4(sat(.47f+.57f*n.y));
 float u=sat(.39f+.491f*nv+.13f*wet);
 V c=col*(ao*(.47f+.36f*sh+.28f*ndl+.164f*u));
 c+=env*((.081f+.171f*graze+.071f*gleam)*ao)+v(127,152,171)*(shine*sh+.063f*blitz);
 return c;
}
void district(Rig g){
 // Distinct towers occupy several bands of the skyline. Windows are indexed in world units.
 for(int k=0;k<6;k++)for(int j=-14;j<=14;j++){
    int seed=7831*(j+15)+157*k+19;
    float x=5.39f*j+1.76f*bipolar(seed);
    float z=-11.4f-k*7.41f+1.66f*bipolar(seed+13);
    float w=2.33f+2.86f*rnd(seed+17);
    float h=-12.24f+14.49f*rnd(seed+37);
    if(k==0)h-=3.4f;
    if(k==2&&j%4==1)h+=4.1f;
    if(k==4)h+=3.3f;
    float deep=2.93f+1.79f*rnd(seed+315);
    V col=mix(rgb(0x293748),rgb(0x566476),rnd(seed+52));
    g.box(TOWER,{x,h-21,z},{w,42,deep},col);
    int tiers=1+int(3*rnd(seed+41));
    for(int i=0;i<tiers;i++)g.box(TOWER,{x,h+.474f+i,z},{w*(.77f-.21f*i),1.f,deep*(.749f-.21f*i)},col);
    if(rnd(seed+62)<.41f){
      float top=h+tiers+2.38f*rnd(seed+83);
      g.cyl(TOWER,{x,h,z},{x,top,z},.056f,col,5);
      g.box(BEACON,{x,top,z},gray(.111f),v(471,46,18));
    }
 }
}
void weatherGear(Rig g,float x,float y,float z,float f){
 Rig k=g.at({x,y,z});
 k.box(FERRIC,Y*.046f,{.69f,.094f,.727f},slate);
 k.cyl(FERRIC,O,Y*1.529f,.039f,nickel,12,.016f);
 for(float j:{-.33f,.33f})k.rod(FERRIC,v(j,.09f,.21f),Y*.71f,.014f,nickel);
 k.cyl(GRAPHITE,Y*1.414f,Y*1.494f,.051f,sash,10);
 k.orb(BEACON,Y*1.536f,gray(.061f),v(521,51,19),10);
 Rig h=k.at(Y*1.121f,ry(.113f*f+1.17f*sin(.0771f*f)));
 for(int i=0;i<3;i++){
    float t=tau*i/3;
    h.rod(FERRIC,O,xz(t)*.239f,.013f,nickel,7);
    h.orb(FERRIC,xz(t)*.245f,{.081f,.072f,.064f},sash,8);
 }
}
void gantry(Rig k,float w,float h){
 for(int i=0;i<=int(w/.517f);i++){
   V p=X*(w*(float(i)/int(w/.517f)-.5f));
   k.box(FERRIC,p+Y*(h*.5f),{.022f,h,.022f},nickel);
 }
 for(float a:{.41f,.92f})k.rod(FERRIC,{-.5f*w,h*a,0},{.5f*w,h*a,0},.014f,nickel,7);
}
void suite(Rig g,int j,float width,float sway,int t,bool lit){

    V ambient=lit?rgb(0xe5964e):rgb(0x326183);
    // Recessed bays have a cold wall, slatted service blinds, desks and a swinging strip light.
    g.box(WINDOW,{0,.498f,-.349f},{width,1.004f,.14f},ambient);
    g.box(FERRIC,{0,.04f,.598f},{width,.091f,1.987f},slate);
    for(int i=0;i<4;i++)g.box(FERRIC,{(i-1.5f)*width*.247f,.483f,-.218f},{.033f,.92f,.069f},sash);
    for(int i=0;i<8;i++)g.box(FERRIC,{-.274f*width,.576f+.047f*i,.01f},{width*.43f,.019f,.074f},cobalt);
    int seed=j*47+t*109+18;
    for(float ii:{-.237f,.229f}){
       int book=seed+(ii>0?315:71);
       float i=ii+.051f*bipolar(book);
       if(rnd(book+7)>.64f){
          float x=width*i;
          g.box(FERRIC,{x,.315f,.861f},{.501f,.511f,.459f},cobalt);
          for(int r=0;r<4;r++){
             float py=.141f+.117f*r;
             g.box(FERRIC,{x,py,1.102f},{.468f,.101f,.023f},nickel);
             g.box(FERRIC,{x,py+.013f,1.123f},{.134f,.019f,.023f},slate);
          }
          bool plant=rnd(book+33)>.511f;
          if(plant){
             g.cyl(FERRIC,{x,.553f,.88f},{x,.673f,.88f},.079f,gilt,9,.101f);
             for(int k=0;k<13;k++)g.cyl(FERRIC,{x,.641f,.878f},{x+.122f*bipolar(book+k),.761f+.086f*rnd(book+131*k),.873f+.061f*bipolar(book+91*k)},.027f,rgb(0x2b684a),5,.006f);
          }else for(int k=0;k<7;k++){
             V p=v(x-.166f+k*.049f,.629f,.896f);
             g.box(FERRIC,p,{.041f,.147f+.043f*rnd(book+k*11),.094f},k%3?nickel:gilt);
          }
          continue;
       }
       Rig k=g.at({width*i,.086f,.89f});
       k.box(FERRIC,Y*.193f,{.714f,.038f,.36f},nickel);
       for(float x:{-.31f,.31f})k.box(FERRIC,{x,.105f,0},{.026f,.21f,.35f},sash);
       k.box(FERRIC,{.07f,.247f,-.018f},{.039f,.106f,.057f},sash);
       k.box(GRAPHITE,{.07f,.361f,0},{.321f,.19f,.053f},sash,0,ry(j*.045f));
       k.box(LIGHT,{.071f,.36f,.028f},{.294f,.156f,.012f},rnd(book+7)<.219f?rgb(0x75acbe):rgb(0x162f43),0,ry(j*.045f));
       k.box(FERRIC,{-.09f,.166f,.301f},{.196f,.059f,.191f},cobalt);
       k.box(FERRIC,{-.09f,.233f,.381f},{.241f,.187f,.041f},slate);
       k.cyl(FERRIC,{-.09f,.01f,.31f},{-.09f,.166f,.31f},.019f,nickel,6);
    }
    Rig lamp=g.at({.041f,.991f,1.31f},rz(.68f*sway));
    lamp.rod(FERRIC,O,-Y*.251f,.017f,sash,8);
    lamp.box(FERRIC,-Y*.239f,{.914f,.047f,.149f},sash);
    lamp.box(LIGHT,-Y*.293f,{.852f,.063f,.109f},lit?tube:cold);
    g.box(FERRIC,{0,.138f,1.628f},{width,.227f,.161f},slate);
    g.box(FERRIC,{0,.028f,1.754f},{width,.062f,.09f},nickel);
    for(float s:{-.5f,.5f})g.box(FERRIC,{s*width,.501f,1.627f},{.104f,1,.179f},sash);
}
void architecture(Rig g,const State& a){
 // A pair of occupied service wings braces the open damper chamber.
 for(int side:{-1,1}){
   Rig h=g.at(X*(4.492f*side));
   for(int j=0;j<4;j++){
     suite(h.at(Y*(-2.037f+j*1.006f)),side,2.304f,a.arm[side>0],j,j%3||(side<0&&j==0));
   }
   for(float x:{-1.169f,1.169f})for(float z:{-1.69f,1.69f}){
      h.box(FERRIC,v(x,.029f,z),{.194f,4.365f,.307f},slate);
      h.box(FERRIC,v(x,.028f,z+.163f),{.112f,4.372f,.039f},nickel);
   }
   for(float x:{-1.191f,1.19f}){
      h.beam(FERRIC,v(x,-2.063f,1.663f),v(x,1.919f,-1.663f),.117f,.149f,cobalt,X);
      h.beam(FERRIC,v(x,1.919f,1.663f),v(x,-2.063f,-1.663f),.117f,.149f,cobalt,X);
   }
   for(float j:{-2.04f,-.02f}){
      h.beam(FERRIC,v(-1.182f,j,1.912f),v(1.186f,j+2.021f,1.912f),.089f,.136f,cobalt);
      h.beam(FERRIC,v(1.182f,j,1.912f),v(-1.162f,j+2.021f,1.912f),.089f,.136f,cobalt);
      for(float x:{-1.141f,1.141f})h.box(FERRIC,v(x,j+.071f,1.941f),{.271f,.194f,.151f},nickel);
   }
   h.box(FERRIC,{0,.024f,-1.099f},{2.35f,4.11f,1.308f},sash);
   for(int i=0;i<5;i++){
     float z=-1.286f+.631f*i;
     h.box(FERRIC,{side*1.248f,.024f,z},{.129f,4.171f,.106f},nickel);
   }
   for(int j=0;j<4;j++){
      h.box(FERRIC,{side*1.255f,-1.49f+j,.044f},{.032f,1.04f,3.361f},sash);
      h.box(FERRIC,{side*1.291f,-1.049f+j,.044f},{.062f,.083f,3.441f},cobalt);
      for(int k=0;k<5;k++){
          h.box(WINDOW,{side*1.278f,-1.417f+j,-.97f+.631f*k},{.012f,.566f,.541f},rnd(j*151+k*57+453)>.64f?rgb(0xbc7d49):rgb(0x356980));
      }
   }
   weatherGear(h,-.197f*side,2.314f,-1.066f,g.d.frame);
   for(int i=0;i<4;i++){
      Rig ac=h.at({(-.441f+i*.381f)*side,2.314f,.734f});
      ac.box(FERRIC,{0,.164f,0},{.351f,.329f,.74f},nickel);
      for(int l=0;l<4;l++)ac.box(FERRIC,{0,.071f+.061f*l,.369f},{.291f,.031f,.018f},sash);
      ac.cyl(GRAPHITE,Y*.323f,Y*.351f,.148f,sash,13);
   }
   gantry(h.at(v(0,2.31f,1.74f)),2.477f,.271f);
 }
 g.box(FERRIC,Y*2.143f,{11.63f,.351f,3.994f},sash);
 g.box(FERRIC,Y*2.268f,{11.666f,.098f,4.041f},nickel);
 g.box(FERRIC,Y*1.977f,{11.621f,.08f,4.062f},cobalt);
 g.box(DECK,Y*(-2.121f),{11.633f,.363f,4.04f},slate);
 for(int j=0;j<=5;j++)for(int i=-2;i<=2;i++){
    float dx=i*2.301f;
    bool warm=rnd(731*j+i*95)>.43f;
    if(j<3)suite(g.at({dx,-3.243f-j,0}),i,2.306f,a.arm[i>0]*.73f,j+4,warm);
    else g.box(TOWER,{dx,-2.72f-j,-.11f},{2.291f,1,3.73f},cobalt);
 }
 g.box(FERRIC,{0,-12,-.782f},{11.51f,19,1.763f},slate);
 for(float s:{-1.f,1.f}){
   for(int j=0;j<5;j++){
     float y=-2.684f-j*1.006f;
     g.box(TOWER,{s*5.76f,y,.044f},{.061f,1.003f,3.73f},cobalt);
     g.box(FERRIC,{s*5.76f,y-.337f,.025f},{.127f,.098f,3.861f},slate);
   }
 }
 for(float y:{-2.229f,-2.031f,2.091f}){
    g.box(FERRIC,{0,y,2.041f},{11.638f,.051f,.083f},nickel);
 }
 for(float s:{-1.f,1.f}){
   g.box(SAFETY,{2.72f*s,-2.121f,2.042f},{.941f,.091f,.028f},gilt);
   g.box(FERRIC,{2.691f*s,-1.917f,1.312f},{1.074f,.072f,.573f},nickel);
   gantry(g.at(v(2.7f*s,-1.89f,1.579f)),1.12f,.317f);
   for(int j=0;j<4;j++){
     g.box(LIGHT,{s*(1.117f+j*.617f),-1.924f,1.969f},{.21f,.039f,.041f},tube);
     g.box(LIGHT,{s*(1.114f+j*.631f),1.925f,1.969f},{.22f,.041f,.046f},cold);
   }
 }
 g.box(FERRIC,{0,-1.861f,-1.42f},{6.727f,.228f,.841f},slate);
 gantry(g.at(v(0,-1.752f,-.976f)),6.591f,.301f);
 for(float x:{-2.89f,2.89f}){
   for(float offset:{-.142f,.142f})g.rod(FERRIC,{x+offset,-1.92f,-.874f},{x+offset,1.992f,-.874f},.024f,nickel);
   for(int j=0;j<32;j++)g.rod(FERRIC,{x-.137f,j*.117f-1.815f,-.881f},{x+.137f,j*.117f-1.815f,-.881f},.012f,nickel,6);
   g.box(LIGHT,{x,1.906f,.443f},{.521f,.059f,.281f},tube);
 }
}
void damper(Rig g,const State& a){
  float shift=a.gap(),lift=a.riseOfBlock();
  Rig m=g.at(v(shift,-.297f+lift,0));
  // Cast iron laminations sit on a forged cradle. Turn down the radius at the ends.
  float R=1.258f;
  for(int j=-10;j<=10;j++){
    float t=abs(j/10.f);
    float rad=R*sqrtf(1-.556f*pow4(t));
    float h=.0887f*j;
    V amber=mix(rgb(0xe84604),rgb(0xff9211),.42f+.121f*sin(j*3.37f)+j*.036f);
    if(j==0||abs(j)==9)amber=rgb(0x792413);
    m.cyl(AMBER,Y*(h-.0415f),Y*(h+.0415f),rad,amber,71,-1,true,.012f);
    m.cyl(FERRIC,Y*(h+.0414f),Y*(h+.0477f),rad*.971f,sash,56,-1,false);
  }
  m.cyl(FERRIC,-Y*1.012f,Y*.996f,.691f,sash,40);
  for(float s:{-1.f,1.f}){
    m.cyl(FERRIC,Y*(s*.961f),Y*(s*1.039f),.739f,nickel,41,-1,true,.021f);
    m.cyl(FERRIC,Y*(s*1.03f),Y*(s*1.102f),.341f,slate,28,-1,true,.013f);
    for(int i=0;i<14;i++)m.bolt(xz(tau*i/14)*.583f+Y*(s*1.039f),.037f,nickel,Y*s);
  }
  // Hangers share the same projected length as the integrated pendulum.
  for(int side:{-1,1})for(float sign:{-1.f,1.f}){
     V top=v(side*.757f,1.951f,sign*1.169f),q=top+v(shift,lift-cable);
     g.box(FERRIC,top,{.449f,.169f,.38f},nickel,.024f);
     g.cyl(FERRIC,top-Z*.181f,top+Z*.181f,.119f,sash,16);
     g.bolt(top+Z*(sign*.198f),.076f,nickel,Z*sign);
     V dir=norm(q-top);
     for(float z:{-.036f,.036f}){
       g.cyl(FERRIC,top+Z*z,q+Z*z,.028f,nickel,8);
     }
     for(float t:{.074f,.853f}){
       V p=mix(top,q,t);
       g.cyl(FERRIC,p,p+dir*.23f,.071f,slate,15);
       g.cyl(FERRIC,p+dir*.031f,p+dir*.077f,.083f,nickel,15);
     }
     g.beam(FERRIC,q-dir*.236f,q,.144f,.141f,nickel,Z,.023f);
     g.cyl(FERRIC,q-Z*(sign*.46f),q+Z*(sign*.083f),.141f,slate,24);
     g.cyl(FERRIC,q+Z*(sign*.079f),q+Z*(sign*.181f),.125f,nickel,24);
     g.bolt(q+Z*(sign*.179f),.078f,sash,Z*sign);
  }
  for(int side:{-1,1}){
    for(float z:{-.622f,.622f}){
      V p=v(side*3.154f,-1.717f,z),q=m(v(.473f*side,-.921f,z));
      g.box(FERRIC,p,{.341f,.443f,.277f},cobalt,.021f);
      g.cyl(FERRIC,p,mix(p,q,.384f),.119f,sash);
      g.cyl(FERRIC,mix(p,q,.319f),mix(p,q,.431f),.106f,nickel);
      g.cyl(STEEL,mix(p,q,.418f),q,.069f,nickel,13);
      g.cyl(FERRIC,q-Z*.116f,q+Z*.117f,.137f,slate,17);
      g.bolt(p+Z*.136f,.089f,nickel);
      g.bolt(q+Z*.113f,.072f,nickel);
    }
  }
}
void cistern(Rig g,const State& a,float f){
 const float w=3.361f,b=1.718f,h=2.973f;
 auto here=[&](float x,float z,float y=1.f){
   return v(x*w,mix(2.307f,h+a.pool(x,z,f),y),z*b);
 };
 g.d.grid(POOL,133,62,[&](float u,float t){
    V p=here(2*u-1,2*t-1);
    return Vertex{g(p),cold,p};
 });
 for(float s:{-1.f,1.f}){
    for(int k:{0,1}){
      g.d.grid(FROST,k?54:132,3,[&](float u,float t){
         float q=u*2-1;
         V p=here(k?s:q,k?q:s,t);
         return Vertex{g(p),cold,v(p.x,t,p.z)};
      });
    }
    g.box(FERRIC,{s*(w+.04f),2.959f,0},{.097f,1.314f,b*2+.2f},cobalt);
    for(float y:{2.382f,3.612f}){
       g.box(FERRIC,{0,y,s*(b+.039f)},{2*w+.141f,.058f,.084f},nickel,.011f);
       g.box(FERRIC,{s*(w+.013f),y,0},{.139f,.062f,b*2+.184f},nickel,.011f);
    }
    for(int j=-4;j<=4;j++){
       V p=v(j*w/4,2.972f,s*(b+.042f));
       g.box(FERRIC,p,{.029f,1.269f,.034f},slate);
       g.box(FERRIC,p+Y*.581f,{.061f,.057f,.059f},nickel);
       g.box(FERRIC,p-Y*.58f,{.061f,.057f,.059f},nickel);
    }
    for(float z:{-1.26f,-1.03f}){
       g.hose(FERRIC,13,6,[&](float t){
         return v(s*(w+.182f*cos(pi*t)),3.591f+.238f*sin(pi*t),z);
       },.022f,nickel,Y);
       g.rod(FERRIC,{s*(w+.182f),2.314f,z},{s*(w+.182f),3.591f,z},.021f,nickel);
    }
    for(int i=0;i<8;i++)g.rod(FERRIC,{s*(w+.182f),2.407f+i*.146f,-1.26f},{s*(w+.182f),2.407f+i*.146f,-1.03f},.018f,nickel);
 }
}
void rain(Stage& d){
 Exposure e(d);
 float f=d.frame;
 // Finite falling streaks in world coordinates. Keep the chamber dry.
 for(int j=0;j<15820;j++){
   uint32_t seed=j*1573u+13;
   float z=mix(-10.f,9.f,rnd(seed+23));
   if(abs(z)<2.2f)continue;
   float rate=.69f+.49f*rnd(seed+92);
   V v0=v(.178f*rate,-.378f*rate,.035f);
   V p=v(36*(frac(.5f+rnd(seed)+f*v0.x/36)-.5f),
         21*(frac(.5f+rnd(seed+4)+f*v0.y/21)-.5f),z);
   V s0=e.project(p),s1=e.project(p+v0*.579f);
   if(s0.z<2||s0.x<0||s0.x>=d.w-1||s0.y<0||s0.y>=d.h)continue;
   int n=max(1,int(ceilf(s1.y-s0.y)));
   float exposure=(.022f+.157f*sq(rnd(seed+17)))*sat(.14f*abs(z))*sat(22.f/s0.z);
   for(int i=0;i<n;i++){
      V q=mix(s0,s1,(i+.5f)/n);
      int x=int(q.x),y=int(q.y);
      if(x<0||x>=d.w-1||y<0||y>=d.h)continue;
      V tint=v(169,217,245);
      float brightness=exposure*(.56f+.44f*sin(pi*(i+.5f)/n));
      e.add(y*d.w+x,tint,q.z,brightness*(1-frac(q.x)));
      e.add(y*d.w+x+1,tint,q.z,brightness*frac(q.x));
   }
 }
 e.develop();
}
}
void crown(Stage& d){
 using namespace highrise;
 d.method=highrise::shade;d.expose=rain;
 float f=d.frame;
 State a(f);
 float move=s(-22,144,f),launch=s(-1,68,f);
 float pan=mix(-.472f,.281f,move);
 float tilt=.074f+.213f*move;
 V target=v(.042f,.381f+.39f*move,0);
 V axis=v(cosf(tilt)*sinf(pan),sinf(tilt),cosf(tilt)*cosf(pan));
 V eye=target+axis*(27.06f-4.13f*launch);
 d.view(eye,target,16.811f-3.34f*launch+1.56f*s(86,152,f),target,8.11f,.014f*sinf(f*.0291f));
 d.keep=1.57f;d.sun(v(-.71f,.94f,.546f),O,15.86f);
 d.slider=flash(f);d.knob=a.gap();d.wheel=a.riseOfBlock();d.sky=rgb(0x98c2e6);d.ground=rgb(0x273844);d.fogColour=rgb(0x759caf);
 d.ambient=.259f;d.fill=.149f;d.key=v(.81f,.97f,1.17f);d.edge=v(.34f,.56f,.781f);
 d.bloom=.103f;d.vignette=.47f;d.grain=2.19f;
 d.fogAmount=.33f;d.fogStart=2.f;d.fogEnd=18.f;d.softness=.096f;
 Rig g{d};district(g);
 Rig k=g.at(v(a.x,0,0),rz(-.028f*a.x));
 architecture(k,a);damper(k,a);cistern(k,a,f);
}
