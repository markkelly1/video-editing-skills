#pragma once
#include "summer.hpp"
const V beam=rgb(0x483a37), indigo=rgb(0x2e526e),painted=rgb(0xffebb1),bow=rgb(0x223852),lime=rgb(0xbcd845),cedar=rgb(0x066453);
void house(Stage&d,Space h,float a,float b,V tile,V plaster,int i){
 // Gable, ridge rolls, eaves, downpipe, rain hood and windows.
 float pitch=.49f+.17f*rnd(i*31);
 float sill=-a*pitch;
 float r=.028f;
 int detail=h.p.z>-3.49f?2:h.p.z>-7.71f?1:0;
 d.box(SET,h(0,sill-1.84f,0),{a,1.84f,b},plaster,h.B);
 for(int j:{1,-1}){
   d.grid(SET,2,1,[&](float u,float v){
    V p={(u*2-1)*a*(1-v),mix(sill,0.f,v),b*j};
    return Vertex{h(p),plaster,p};
   });
   float over=a+.16f;
   d.grid(DECOR,5,2,[&](float u,float v){
      float x=u*over,y=-pitch*x+.034f+.067f*u*u;
      V p={x*j,y,(2*v-1)*(b+.173f)};
      return Vertex{h(p),tile,{x*9.5f,v*14.7f*(b+.173f),float(i)}};
   });
   V e={j*over,-pitch*over+.069f,0};
   d.box(WOOD,h(e),{.037f,.041f,b+.193f},beam,h.B);
   d.bar(WOOD,h(e-Z*(b+.158f)),h(e+Z*(b+.158f)),.033f,indigo,6);
   for(int k:{-1,1}){
      V f={0,.011f,k*(b+.19f)};
      d.bar(WOOD,h(f),h(f+e),.039f,painted,5);
   }
   if(detail){
      d.box(WOOD,h(j*a,sill-.703f,b),{r,.786f,r},beam,h.B);
      d.bar(METAL,h(e+Z*(b-.16f)),h({j*(a+.054f),sill-.227f,b-.16f}),.025f,indigo,6);
      d.bar(METAL,h(j*(a+.054f),sill-.227f,b-.16f),h(j*(a+.054f),sill-2.761f,b-.16f),.025f,indigo,6);
      for(int k=0;k<3;k++){
         float z=(k-1)*b*.596f;
         d.box(MATTE,h(j*(a+.014f),sill-.437f,z),{.011f,.236f,b*.231f},teal*.713f,h.B);
         d.box(WOOD,h(j*(a+.097f),sill-.164f,z),{.162f,.021f,b*.26f},tile,h.B*rz(-j*.178f));
         if(detail==2)d.box(WOOD,h(j*(a+.039f),sill-.448f,z),{r*.5f,.229f,r*.5f},painted,h.B);
      }
   }
 }
 d.solid(DECOR,h(0,.047f,-b-.254f),h(0,.047f,b+.254f),.071f,tile,-1,8);
 d.box(WOOD,h(0,sill+.043f,b+.007f),{a,.042f,.019f},beam,h.B);
 d.box(WOOD,h(0,sill*.5f,b+.011f),{r,-sill*.5f,r},beam,h.B);
 d.box(MATTE,h(0,sill-.424f,b+.012f),{a*.713f,.231f,.014f},mix(teal,navy,rnd(i*9)),h.B);
 d.box(DECOR,h(0,sill-.139f,b+.089f),{a*.813f,.023f,.158f},tile,h.B*rx(.29f));
 for(int j=-2;j<=2;j++)d.box(WOOD,h(j*a*.342f,sill-.435f,b+.035f),{.014f,.271f,.013f},j%2?painted:beam,h.B);
 if(detail==2){
   for(int k=0;k<11;k++){
      float u=(k+.5f)/11;
      d.solid(METAL,h(0,.053f,(u*2-1)*(b+.219f)-.012f),h(0,.053f,(u*2-1)*(b+.219f)+.012f),.074f,indigo,-1,7);
   }
   if(i%4==1){
      V post=h(-.36f,-.087f,-.584f);
      d.bar(METAL,post-Y*.137f,post+Y*.456f,.013f,indigo,7);
      d.bar(METAL,post+Y*.417f-X*.241f,post+Y*.417f+X*.241f,.008f,navy,6);
      for(int k=-2;k<=2;k++){
         V a=post+Y*.417f+X*(k*.111f);
         V w=V{.059f,.031f,.221f}*(1-.126f*k);
         d.bar(METAL,a-w,a+w,.009f,indigo,6);
      }
   }
   d.ell(DECOR,h(0,.055f,b+.254f),{.074f,.074f,.021f},tile,h.B,11);
   d.box(WOOD,h(0,sill-.727f,b+.059f),{a*.749f,.047f,.058f},plaster,h.B);
 }
}
void tree(Stage&d,V p,float r,int seed){
 // Broken silhouettes, broad cool masses and bright clustered tips.
 int clusters=p.z>-.5f?31:16;
 d.bar(WOOD,p-Y*(r*2.1f),p+Y*(.386f*r),r*.119f,beam,7,r*.04f);
 for(int i=0;i<clusters;i++){
    int k=i*173+seed*782;
    float y=1.971f*rnd(k)-.898f;
    V q=cycle(i*2.39f)*sqrtf(sat(1-y*y))+Y*y;
    V a=p+q*r*(.366f+.472f*rnd(k+12));
    a.x+=r*(.067f*sinf(.173f*d.frame+q.y+seed)*(.431f+.569f*opening(d.frame))+.181f*opening(d.frame))*(.5f+.5f*q.y);
    float rad=r*(.246f+.227f*rnd(k+9));
    V base=mix(cedar,rgb(0x55ab43),sat(.425f+q.y*.206f+.278f*bipolar(k+7)));
    if(p.z>-.67f){
      for(int j=0;j<28;j++){
        V w=norm(V{bipolar(k*337+j),bipolar(k*37+j+63)*.641f+.291f,.199f+bipolar(k*17+13*j)});
        V v=a+(w*V{1,.761f,1})*(rad*(.946f+.202f*rnd(k+j+31)));
        d.ell(LEAF,v,V{.048f,.018f,.031f}*r,base*1.26f,ry(.4f*w.z)*rz(.087f+.611f*w.y),5);
      }
    }
    d.globe(LEAF,10,6,[&](V n,float u,float v){
      V pos=a+n*V{1,.751f,1}*(rad*(1+.127f*noise(n*4.71f+q)));
      return Vertex{pos,base,{q.y,rad,(pos.y-p.y)/r},n};
    });
 }
}
void lines(Stage&d,V p,int serial){
 float strength=opening(d.frame);
 V pine=rgb(0x3a4755);
 d.solid(METAL,p-Y*6,p,.064f,pine,.047f,12);
 for(int i:{-1,1}){
   V base=p-Y*(i==-1?.122f:.391f);
   d.box(METAL,base,{.334f,.017f,.035f},pine);
   d.bar(METAL,base-Y*.183f,base+X*(.284f*i),.011f,pine,6);
   for(int j:{-1,1}){
      V q=base+X*(.266f*j);
      d.bar(PAINT,q,q+Y*.104f,.029f,ivory,6);
      for(int k=1;k<=2;k++)d.bar(METAL,q+Y*(k*.04f),q+Y*(k*.04f+.008f),.037f,navy,6);
      V a=q+Y*.101f;
      V b=V{-6.47f,.577f,-2.41f}+X*(.266f*j)-Y*(i*.131f);
      V c=(a+b)*.5f-Y*(1.064f+.123f*j)+Z*(.091f*strength*sinf(.158f*d.frame));
      d.tube(INK,26,5,[&](float t){return bez(a,c,b,t);},bow,.0067f);
      d.tube(INK,18,5,[&](float t){return bez(a,a+V{1.7f,-.53f+.086f*j,1.863f},a+V{5.14f,.307f+1.39f*j,3.21f},t);},bow,.0067f);
   }
 }
 V transformer=p+V{.118f,-.867f,.079f};
 d.solid(METAL,transformer-Y*.207f,transformer+Y*.183f,.093f,indigo,-1,10);
 for(int i=-2;i<=2;i++)d.solid(METAL,transformer+Y*(i*.066f),transformer+Y*(.014f+i*.066f),.102f,navy,-1,9);
 d.stroke(INK,transformer,transformer+V{.11f,.61f,0},p-X*.311f,p-X*.248f,navy,.011f);
}
void terraces(Stage &d){
 V palette[]={rgb(0x353b64),rgb(0x2c5479),rgb(0xc2523a),rgb(0x713d36),rgb(0x244973)};
 for(int j=0;j<4;j++){
    float z=.33f-j*2.54f;
    int count=j+3;
    for(int i=-count;i<=count;i++){
       int k=5339+j*313+i*47;
       float x=i*2.72f+.849f*bipolar(k+7);
       float y=1.942f-j*.534f-.719f*bell(x/2.917f)+.251f*bipolar(k+3);
       float a=.761f+.394f*rnd(k+1),b=.816f+.364f*rnd(k+4);
       if((i+j)%3==0)tree(d,{x-.861f,y-.307f,z+.276f},.579f+.617f*rnd(k+5),k);
       house(d,{{x,y,z},ry(.246f+.477f*bipolar(k+11)+(k%2)*pi*.5f)},a,b,palette[k%5],mix(painted,rgb(0xd8e9db),rnd(k)),k);
    }
 }
 house(d,{{2.587f,1.825f,2.913f},ry(-.492f)},1.327f,1.163f,palette[1],painted,214);
 house(d,{{-.36f,1.488f,2.235f},ry(1.86f)},1.027f,1.621f,palette[2],painted,718);
 tree(d,{-2.91f,1.63f,1.776f},1.061f,19);
 tree(d,{3.981f,1.186f,.459f},.834f,51);
 lines(d,{3.622f,2.926f,.32f},71);
}
