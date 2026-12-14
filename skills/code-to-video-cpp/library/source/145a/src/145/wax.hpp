#pragma once
#include "work.hpp"
// Pigment and relief on a limewood panel. The surface is retained in object space.
struct Paint{
 static constexpr int W=1215,H=747;
 static constexpr float unit=1.f/225;
 struct Layer{V pigment;float z;};
 vector<Layer> under,body;
 vector<float> wax,bead;
 vector<V> soft;
 float random=0;
 float rnd(){return hash(8657+(int)(random++));}
 float rnd(float a,float b){return lerp1(a,b,rnd());}
 float x(int i)const{return (i-W/2)*unit;}
 float y(int j)const{return (j-H/2)*unit;}
 int col(float x)const{return int(W/2+x/unit+.5f);}
 int row(float y)const{return int(H/2+y/unit+.5f);}
 void stroke(V a,V b,float start,float end,V color,float thickness,float opacity=1,bool top=false,float dryness=.23f){
  auto& layer=top?body:under;
  V d=b-a;float extent=max(start,end)+.007f;
  int l=max(0,col(min(a.x,b.x)-extent)),r=min(W-1,col(max(a.x,b.x)+extent));
  int z=max(0,row(min(a.y,b.y)-extent)),t=min(H-1,row(max(a.y,b.y)+extent));
  float scale=1/max(.000001f,dot(d,d));
  float phase=rnd(1,193);
  for(int j=z;j<=t;j++)for(int i=l;i<=r;i++){
   V p{x(i),y(j),0};int k=i+j*W;
   float u=clamp(dot(p-a,d)*scale);
   V q=p-a-d*u;
   float radius=max(.001f,lerp1(start,end,u));
   if(dot(q,q)>sq(radius+.004f))continue;
   float rho=len(q)/radius;
   float bristle=noise((q.x*d.y-q.y*d.x)*sqrtf(scale)*123+phase,phase+u*5);
   float edge=rho+(bristle-.5f)*dryness;
   float coverage=ease(1.05f,.857f,edge)*opacity;
   if(coverage<.001f)continue;
   float profile=(1.f-.354f*sq(rho))+.489f*bell(rho,.826f,.102f)+.51f*(bristle-.5f);
   float grain=hash(k+int(phase*17))-.5f;
   auto& pixel=layer[k];
   pixel.z+=thickness*profile*coverage;
   pixel.pigment=lerp3(pixel.pigment,color*(.93f+.147f*bristle+.079f*grain),coverage);
  }
 }
 void arc(V a,V b,V c,V d,float r,float R,V pigment,float thickness,bool top=false,int count=18){
  V prev=a;
  for(int i=0;i<count;i++){
   float t=i/float(count),u=(i+1.f)/count;
   V p=bez(a,b,c,d,u);
   stroke(prev,p,lerp1(r,R,t),lerp1(r,R,u),pigment,thickness*.67f,.93f,top,.136f);prev=p;
  }
 }
 void dome(V p,V r,float angle,V pigment,float opacity,bool top=true,float roughness=.076f){
  auto& layer=top?body:under;
  float ca=cosf(angle),sa=sinf(angle);
  float mx=1.12f*(fabsf(ca)*r.x+fabsf(sa)*r.y),my=1.12f*(fabsf(ca)*r.y+fabsf(sa)*r.x);
  int x0=max(0,col(p.x-mx)),x1=min(W-1,col(p.x+mx));
  int y0=max(0,row(p.y-my)),y1=min(H-1,row(p.y+my));
  float phase=rnd(1,77);
  for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){
   float A=x(i)-p.x,B=y(j)-p.y;
   float u=(ca*A+sa*B)/r.x,v=(-sa*A+ca*B)/r.y;
   float q=sq(u)+sq(v);if(q>1.26f)continue;
   float fibre=noise(phase+u*7,v*41+phase);
   float wear=noise(phase+u*11,v*13+phase)-.5f;
   q+=roughness*(wear+.39f*(fibre-.5f));
   float cover=opacity*ease(1.035f,.967f,q);
   Layer& a=layer[i+j*W];
   a.pigment=lerp3(a.pigment,pigment*(.83f+.27f*fibre+.17f*wear+.17f*v),cover);
   a.z+=cover*(r.z*sqrtf(max(0.f,1-q))+.003f*bell(q,.842f,.115f)+.0024f*(fibre-.5f));
  }
 }
 void twig(V a,V b,float r,int depth,V color){
  stroke(a,b,r,.68f*r,color,.0023f,.87f);
  if(!depth)return;
  V d=b-a;
  twig(b,b+zrot(d*rnd(.56f,.87f),rnd(-.22f,.22f)),.72f*r,depth-1,color);
  V p=lerp3(a,b,rnd(.5f,.93f));
  twig(p,p+zrot(d*rnd(.55f,.81f),rnd(.41f,.96f)*(rnd()>.5f?1:-1)),.57f*r,depth-1,color);
 }
 void orchard(){
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   float u=x(i),v=y(j);
   float n=(noise(u*2,v*2)-.5f)+.57f*(noise(u*5,v*7)-.5f);
   V pale=lerp3({221,212,175},{87,141,149},clamp(.175f+.55f*v+.23f*n));
   if(v<-.49f+.13f*n)pale=lerp3({114,146,152},{221,220,202},clamp(.58f-.4f*v+.46f*n));
   under[i+j*W]={pale,n*.007f};
  }
  V pigments[]={{233,219,180},{229,207,153},{112,153,153},{38,99,114},{213,216,199},{243,233,201},{80,120,141}};
  for(int j=0;j<2300;j++){
   V p{rnd(-2.81f,2.65f),rnd(-1.68f,1.67f)};
   float z=rnd(-.23f,.22f);
   V c=pigments[int(7*rnd())];
   float r=rnd(.004f,.076f);
   stroke(p,p+zrot({rnd(.025f,.52f),0},z),r,.34f*r,c,rnd(.0003f,.0041f),rnd(.05f,.235f),false,.56f);
  }
  dome({-1.211f,.736f},{.381f,.367f,.019f},.163f,{229,93,39},1,false,.103f);
  dome({-1.221f,.748f},{.339f,.333f,.003f},0,{242,129,47},.48f,false);
  for(int j=0;j<39;j++){
   float x=rnd(-2.63f,2.66f);
   V a{x,rnd(-.81f,-.373f),0},b=a+V{rnd(-.12f,.12f),rnd(.177f,.395f)};
   twig(a,b,rnd(.009f,.024f),3,lerp3({141,155,141},{209,202,164},rnd()));
  }
  for(int k=0;k<8;k++){
   float x=k<4?rnd(-2.48f,-1.713f):rnd(1.649f,2.469f);
   V a{x,-1.37f},b=a+V{rnd(-.284f,.182f),rnd(.73f,1.197f)};
   twig(a,b,rnd(.031f,.08f),4,lerp3({51,71,74},{114,115,96},rnd()));
  }
  for(int i=0;i<423;i++){
   V p{rnd(-2.68f,2.47f),rnd(-1.53f,-.477f)};
   stroke(p,p+V{rnd(.121f,.676f),rnd(-.118f,.093f)},rnd(.004f,.041f),.003f,pigments[3+int(rnd()*4)],.0038f,rnd(.16f,.64f));
  }
  V b{-2.869f,-.91f},c{-1.146f,-.48f},d{.585f,-.611f},e{2.68f,-.35f};
  arc(b,c,d,e,.085f,.046f,{55,51,39},.0043f,false,33);
  arc(b+V{0,.06f},c+V{0,.05f},d+V{0,.033f},e+V{0,.028f},.033f,.016f,{232,221,186},.0024f,false,22);
  twig({1.211f,-.507f},{1.55f,-.261f},.022f,3,{68,78,68});
  twig({-1.199f,-.633f},{-1.576f,-.215f},.021f,3,{81,87,68});
 }
 void rook(){
  V coal{19,28,35},blue{37,57,69},quill{22,35,41};
  for(int i=0;i<2;i++){
   V knee{-.023f+.276f*i,-.148f},foot{-.176f+.33f*i,-.548f+.015f*i};
   stroke(knee,foot,.026f,.015f,coal,.006f,1,true);
   V ankle=lerp3(knee,foot,.713f);
   dome(ankle,{.026f,.024f,.002f},0,quill,.99f);
   arc(foot,foot+V{.066f,.04f},foot+V{.129f,.016f},foot+V{.138f,-.044f},.014f,.004f,coal,.001f,true,9);
   for(int j=0;j<3;j++){
    V tip=foot+V{-.081f+j*.071f,-.061f+.014f*j};
    arc(foot,foot+V{.048f,.031f},tip+V{.039f,.022f},tip,.014f,.006f,coal,.0018f,true,7);
   }
  }
  for(int i=0;i<5;i++){
   float a=.277f+.061f*i;
   dome({-.797f+.016f*i,-.291f-.018f*i},{.587f-.018f*i,.076f,.004f},a,lerp3(coal,blue,i*.154f),1);
  }
  dome({-.101f,-.016f},{.642f,.347f,.047f},.279f,coal,1);
  dome({.279f,.148f},{.247f,.359f,.021f},-.443f,coal,1);
  dome({.438f,.394f},{.246f,.211f,.035f},-.201f,coal,1);
  arc({.527f,.403f},{.683f,.431f},{.868f,.398f},{.984f,.297f},.086f,.004f,coal,.003f,true,14);
  arc({.556f,.327f},{.69f,.296f},{.778f,.33f},{.938f,.304f},.045f,.002f,quill,.002f,true,11);
  stroke({.654f,.353f},{.952f,.302f},.009f,.002f,{145,141,108},.001f,.864f,true);
  dome({-.217f,.03f},{.523f,.206f,.019f},.318f,blue,1);
  for(int j=0;j<10;j++){
   float a=.208f+.041f*j;
   V p{-.44f+.038f*j,.147f-.033f*j};
   dome(p,{.47f-j*.02f,.052f,.0032f},a,lerp3(quill,blue,.44f+.37f*sinf(1.81f*j)),1);
   V k=zrot({.25f,0,0},a);
   stroke(p-k,p+k,.0045f,.001f,{94,125,124},.0018f,.64f,true);
  }
  for(int i=0;i<86;i++){
   float a=rnd(0,2*pi),r=sqrtf(rnd());
   V p{.156f+.188f*r*cosf(a),.135f+.121f*r*sinf(a)};
   stroke(p,p+V{-.082f,-.055f},rnd(.003f,.022f),.001f,lerp3(coal,{65,91,103},rnd()),.0019f,.72f,true);
  }
  for(int i=0;i<57;i++){
   float u=rnd(-1,1);
   V p{.412f+.19f*u,.436f+.123f*sqrtf(1-u*u)};
   stroke(p,p+V{-.053f,-.018f},.009f,.002f,blue,.0014f,.64f,true);
  }
  for(int i=0;i<19;i++){
   float u=rnd(-1.f,1.f);V p{.107f+.074f*u,-.206f+.046f*u};
   stroke(p,p+V{-.054f,-.099f},.017f,.001f,lerp3(quill,coal,rnd()),.0014f,.84f,true);
  }
  dome({.516f,.433f},{.043f,.037f,.006f},0,{181,135,61},1);
  dome({.518f,.433f},{.031f,.03f,.005f},0,{6,14,16},1);
  dome({.53f,.444f},{.009f,.009f,.002f},0,{252,242,214},1);
 }
 // Cold wax scatters the deeper image. A moving sole compresses the upper impasto.
 Paint():under(W*H),wax(W*H),bead(W*H),soft(W*H){
  orchard();body=under;rook();
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   int k=i+j*W;
   float X=x(i),Y=y(j),w=Y*11.f+noise(X*1.92f,Y*1.84f)*1.58f;
   float rake=powf(.5f+.5f*sinf(2*pi*w),8)*(.12f+noise(X*1.91f,Y*4.1f));
   float run=noise(X*6.14f,Y*42.f+.78f*noise(X*7,Y*5));
   float groove=noise(X*4.85f,Y*112.7f);
   wax[k]=.0031f*rake+.0091f*run+.0021f*groove+.0021f*noise(X*98.f,Y*74.f)+.018f*noise(X*3.9f,Y*4.6f);
   soft[k]=body[k].pigment;
  }
  // Tiny droplets stand above the colder ridges.
  for(int i=0;i<1437;i++){
   int a=rnd(15,W-15),b=rnd(15,H-15);float r=1.27f+6.12f*powf(rnd(),4);
   for(int j=b-8;j<=b+8;j++)for(int k=a-8;k<=a+8;k++){
    float d=sqrtf(sq(k-a)+sq(j-b))/r;
    if(d<1.f)bead[k+j*W]+=.00237f*r*sqrtf(1-sq(d));
   }
  }
  vector<V> temp(W*H);
  int r=9;
  for(int pass=0;pass<3;pass++){
   for(int j=0;j<H;j++){
    V sum{};
    for(int i=-r;i<=r;i++)sum=sum+soft[max(0,i)+j*W];
    for(int i=0;i<W;i++){
     temp[i+j*W]=sum/float(r*2+1);
     sum=sum-soft[max(0,i-r)+j*W]+soft[min(W-1,i+r+1)+j*W];
    }
   }
   for(int i=0;i<W;i++){
    V sum{};
    for(int j=-r;j<=r;j++)sum=sum+temp[i+W*max(0,j)];
    for(int j=0;j<H;j++){
     soft[i+j*W]=sum/float(r*2+1);
     sum=sum-temp[i+W*max(0,j-r)]+temp[i+W*min(H-1,j+r+1)];
    }
   }
  }
 }
};
