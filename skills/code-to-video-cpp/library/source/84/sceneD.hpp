// 84d | A field of flashing claws. The water sees a second camera reflected across y=0.
namespace Fiddlers {
enum { MUD=M01,POOLS,SKYLINE,CRUST,CLAW,ORBIT,SPINE };
int solids;
vector<V> reflected;
V sunset(Stage&g,V dir){
  float haze=noise2(dir.x*7,dir.y*58)+.59f*noise2(17*dir.x,127*dir.y);
  float sky=s(-.037f,.36f,dir.y+.022f*haze);
  float solar=len2(dir-norm(V{.351f,.13f,-1}));
  V air=mix(rgb(0xffb38a),rgb(0x4e7ca9),sky);
  return air+V{1,.63f,.26f}*(42*s(.13f,.76f,haze)+109*expf(-solar*11)+267*s(.0038f,.00344f,solar));
}
float bed(float x,float z){
 float m=noise2(x*1.54f,z*2.87f)+.61f*noise2(x*3.18f,z*4.9f)+.21f*noise2(x*7,z*13);
 return .086f*(m+.24f)+.038f*cosf(4*x+2.57f*z)-.082f*bell((x-.18f)/1.43f);
}
void colour(Stage&g,Skin&f){
 if(f.m==SKYLINE){
    f.glow=f.c*(1+.085f*noise(f.p*3));f.c={};f.sp=0;return;
 }
 if(f.m==POOLS){
   V q=g.cam.project(f.p);
   float wave=noise2(f.p.x*13,f.p.z*45+g.frame*.126f);
   float r=noise2(f.p.x*4,f.p.z*13+g.frame*.041f);
   float k=g.cam.focal/(2*q.z);
   float x=.5f*(g.w-1)+q.x*k+(wave*1.7f+r*.93f)*g.w/1024;
   float y=.5f*(g.h-1)-q.y*k+(wave*2.36f+3.07f*r)*g.w/1024;
   auto read=[&](float x,float y){
     int i=clamp(int(x),0,g.w-2),j=clamp(int(y),0,g.h-2);
     int a=j*g.w+i;
     return mix(mix(reflected[a],reflected[a+1],frac(x)),mix(reflected[a+g.w],reflected[a+g.w+1],frac(x)),frac(y));
   };
   V mirror=read(x,y)*.5f+read(x-.51f,y+1.41f)*.25f+read(x+.62f,y-.71f)*.25f;
   float fresnel=s(.68f,0,f.nv);
   f.glow=mix(rgb(0x4b3b55),mirror,.49f+.43f*fresnel)*(1+.041f*wave);
   f.c={};f.sp=0;f.ao=1;return;
 }
 if(f.m==MUD){
    float a=noise(f.p*19),b=noise(f.p*63),c=noise(f.p*129);
    float wet=s(.071f,.0f,f.p.y);
    f.c=f.c*(1+.16f*a+.12f*b+.19f*c);
    f.n=norm(f.n+V{.23f*a+.13f*b,.073f*c,.149f*b});
    V d=reflect(-f.e,f.n);
    float gleam=pow8(sat(dot(d,norm(V{.24f,.29f,-1}))));
    f.glow=sunset(g,d)*((.041f+.21f*wet)*(.43f+.54f*f.sh))+V{1,.69f,.34f}*(176*gleam*wet*f.sh);
    f.sp=.19f;f.rough=.33f;
 }
 if(f.m==CRUST||f.m==CLAW||f.m==ORBIT||f.m==SPINE){
   V d=reflect(-f.e,f.n);
   float sheen=pow8(sat(dot(d,norm(V{-.34f,.61f,.47f}))));
   float edge=pow4(1-f.nv);
   float spec=s(.057f,.016f,len2(d-norm(V{.251f,.31f,.74f})));
   float gravel=noise(f.uv*29);
   f.c=f.c*(1+.063f*gravel);f.n=norm(f.n+V{.049f,.034f,.069f}*gravel);
   f.glow=V{1,.85f,.69f}*((f.m==ORBIT?126:37)*sheen+(f.m==ORBIT?224:55)*spec+34*edge);
   f.sp=.231f;f.rough=.31f;f.wrap=.39f;
   if(f.m==CLAW){
      f.pass=.43f;f.glow+=f.c*.064f;
      f.sh=.36f+.64f*g.shade(f.p,g.lamp);
   }
   if(f.m==ORBIT)f.glow+=V{.59f,.79f,1}*sat(d.y)*46;
 }
}
void mirror(Stage&g){
 Camera real=g.cam;int width=g.rw,height=g.rh;
 vector<Face> tail(g.faces.begin()+solids,g.faces.end());g.faces.resize(solids);
 g.cam.eye.y*=-1;g.cam.axes.x.y*=-1;g.cam.axes.y.y*=-1;g.cam.axes.z.y*=-1;
 g.rw=g.w;g.rh=g.h;g.cam.focal*=.5f;
 g.raster<false>();reflected.resize(g.w*g.h);
 for(int y=0;y<g.h;y++)for(int x=0;x<g.w;x++){
   Sample a=g.samples[y*g.w+x];V c;
   if(a.i<0)c=g.background(x,y);
   else {
     auto f=g.faces[a.i];
     const auto &p=g.verts[f.a],&q=g.verts[f.b],&r=g.verts[f.c];
     auto mix3=[&](V x,V y,V z){return x*(1-a.u-a.v)+y*a.u+z*a.v;};
     V pos=mix3(p.p,q.p,r.p),n=norm(mix3(p.n,q.n,r.n)),col=mix3(p.col,q.col,r.col),uv=mix3(p.uv,q.uv,r.uv);
     c=g.material(f.m,pos,n,norm(g.cam.eye-pos),col,uv,x,y,1/a.w);
   }
   reflected[y*g.w+x]=c;
 }
 g.cam=real;g.rw=width;g.rh=height;g.faces.insert(g.faces.end(),tail.begin(),tail.end());
}
void sand(Stage&g){
 g.grid(POOLS,15,24,[&](float u,float v){return Vertex{{41*u-20.5f,0,32*v-25},{},{},Y};});
 g.grid(MUD,183,162,[&](float u,float v){
   float x=(u-.5f)*27,z=24*v-17;
   V p{x,bed(x,z),z};
   return Vertex{p,mix(rgb(0x794e52),rgb(0x392b4a),.47f+.37f*noise(p*3)),p};
 });
 for(int i=0;i<650;i++){
   float x=7.6f*bipolar(15*i+8),z=-7+13*rnd(15*i+3);
   float r=.013f+.048f*sq(rnd(15*i+5));
   float h=bed(x,z);
   if(h<.014f)continue;
   g.ell(MUD,{x,h,z},V{r,r*.636f,r*.87f},rgb(0x835058),ry(i),6,.22f);
 }
}
void distant(Stage&g){
 for(int i=0;i<3;i++){
   g.grid(SKYLINE,184,4,[&](float u,float v){
      float x=(u-.5f)*42;
      float y=(1.71f+.64f*i+.46f*noise2(1.54f*x,i)+.92f*noise2(.36f*x,i*7)+.133f*noise2(x*9,i*4)-1.37f*bell((x-5)/6.f))*v;
      V p{x,y-.24f,-16.f-2.19f*i};return Vertex{p,mix(rgb(0x634065),rgb(0xee9676),.16f+.27f*i),p};
   });
 }
}
void crab(Stage&g,float x,float z,float size,int seed,int rank,float t,float walking=0){
 bool hero=rank>0;
 float pace=t*.175f+.071f*x-.159f*z+.42f*bipolar(seed+81);
 float wave=sat(.5f-.5f*cosf(pace));
 float swell=wave*wave*(3-2*wave);
 if(rank==1)swell=mix(swell,.092f,s(110,123,t));
 if(rank==2)swell=.054f+.967f*s(105,122,t)-.109f*pulse(125,132,132,142,t);
 float twist=control?0.f:1.42f*(1-s(.2f,.87f,swell));
 float y=max(.009f,bed(x,z));
 V root{x,y,z};
 M R=ry((rank==2?.14f:-.09f)+.22f*bipolar(94+seed))*rz(.062f*sinf(pace));
 V c=root+V{0,size*(.307f+.063f*swell+.027f*wave),0};
 auto P=[&](V v){return c+R*(v*size);};
 V black=rgb(0x221329),shell=rank==2?rgb(0xf53a33):mix(rgb(0xcd4b21),rgb(0x7a2644),.83f*rnd(seed+17));
 V dark=mix(shell,black,.61f),peach=rgb(0xff933f),white=rgb(0xffeac2);
 int detail=hero?28:8;
 g.globe(CRUST,detail,detail/2,[&](V q,float u,float v){
    V p=V{spow(q.x,.76f)*.424f*(1-.074f*q.z),q.y*.205f,spow(q.z,.74f)*.296f};
    p.y*=1+.12f*sin(8*p.x);
    V col=mix(shell,peach,s(.39f,.79f,q.y));
    col=mix(col,black,.55f*s(.31f,.081f,abs(sinf(q.x*16+q.y*2)))*s(.11f,.79f,q.y));
    col=mix(col,dark,s(.27f,.68f,abs(q.x)));
    col=mix(col,white,s(-.03f,-.49f,q.y));
    return Vertex{P(p),col,q};
 });
 float blink=rank==1?pulse(116,121,123,128,t):0;
 for(int d:{-1,1}){
   V stalk{.151f*d,.129f,.159f};
   V eye=stalk+V{.067f*d+.049f*sinf(.21f*t+d)*swell,.221f+.046f*wave-.109f*blink,.062f};
   g.loft(CRUST,hero?6:2,hero?8:4,[&](float f){return Vertex{P(mix(stalk,eye,f)+V{-.026f*d*sinf(pi*f),0,0}),mix(shell,peach,f),gray(size*(.047f-.019f*f))};});
   g.ell(ORBIT,P(eye),V{.068f,.081f,.061f}*size,black,R,hero?17:6);
   if(hero){
     g.ell(CRUST,P(eye-Y*.056f),V{.074f,.032f,.065f}*size,peach,R,14);
     for(int k=0;k<6;k++){
        V a=P({.077f*d,.04f,.239f});
        V b=P({.206f*d,.169f+.022f*k,.297f});
        V tip=P({.293f*d,.199f+.04f*cosf(4*k+t*.24f),.391f+.017f*k});
        g.filament(SPINE,a,b,tip,peach,.0026f*size,.0008f,5);
     }
     g.ell(CRUST,P({.05f*d,-.024f,.281f}),V{.064f,.046f,.039f}*size,dark,R*rz(.42f*d),12);
     for(int n=0;n<5;n++)g.ell(CRUST,P({(.145f+.044f*n)*d,.074f+.023f*sinf(n*1.3f),.242f-.009f*n}),gray(size*(.014f+.007f*(n%2))),peach,R,9);
   }
   for(int j=0;j<4;j++){
      float u=j/3.f;
      float v=frac(walking+.5f*(j+(d==1)));
      float arc=s(.54f,1,v),lift=4*arc*(1-arc);
      float stride=walking>0?.33f*(arc+.27f-v):0;
      V base=P({.189f*d,-.038f,.266f-.544f*u});
      V joint=P({d*(.477f+.122f*sinf(u*pi))+.46f*stride,.105f+.048f*lift,.33f-.79f*u});
      V point=root+R*V{d*(.563f+.167f*sinf(pi*u)),0,.493f-1.04f*u}*size+V{stride,0,stride*.5946f}*size;
      point.y=max(0.f,bed(point.x,point.z))+.014f+.13f*size*lift;
      V shin=mix(joint,point,.58f)+R.x*(.043f*size*d);
      if(hero){
        g.loft(CRUST,12,8,[&](float v){
           float r=(.071f+.021f*sinf(pi*v)-.031f*v)*size;
           return Vertex{bez(base,mix(base,joint,.52f)-Y*(.044f*size),joint,v),mix(dark,shell,s(.22f,.71f,v)),{r*.66f,r,0}};
        });
        g.loft(CRUST,9,8,[&](float v){
           float r=(.039f+.011f*sinf(pi*v)-.018f*v)*size;
           return Vertex{mix(joint,shin,v),mix(peach,shell,s(.31f,.96f,v)),{r*.72f,r,0}};
        });
      } else {
        g.bar(CRUST,base,joint,.049f*size,shell,4,.031f*size);
        g.bar(CRUST,joint,shin,.032f*size,peach,4,.021f*size);
      }
      g.bar(CRUST,shin,point,.021f*size,dark,hero?7:4,.002f);
      if(hero)g.ell(CRUST,joint,gray(.043f*size),dark,R,10);
   }
 }
 // Small feeding hand and the signal arm.
 V small=P({-.291f,-.117f+.071f*sinf(.23f*t),.342f});
 g.bar(CRUST,P({-.246f,0,.125f}),small,size*.055f,shell,7,.04f*size);
 g.ell(CRUST,small,V{.105f,.047f,.069f}*size,peach,R,hero?13:6);
 float k=rank==2?1.67f:1.f;
 float lose=rank==1?s(109,123,t):0;
 V base=P({.229f,-.018f,.144f});
 V arm=P({.527f-.166f*swell-.191f*lose,.136f+.189f*swell-.14f*lose,.314f});
 V wrist=P({.598f-.263f*swell-.735f*lose,.103f+.447f*swell-.22f*lose,.344f+.053f*wave});
 g.bar(CRUST,base,arm,.071f*size,shell,8,.098f*size);
 g.loft(CRUST,hero?8:3,hero?10:5,[&](float u){return Vertex{mix(arm,wrist,u),mix(shell,peach,s(0,.91f,u)),gray(size*(.078f+.029f*sinf(pi*u)))};});
 g.ell(CRUST,arm,gray(.091f*size),shell,R,hero?14:6);
 M C=R*rz(-.99f+.99f*swell+.353f*lose)*ry(twist);
 auto W=[&](V p){return wrist+C*(p*(k*size));};
 g.globe(CLAW,hero?32:10,hero?22:6,[&](V q,float u,float v){
    V p{(rank==2?.381f:.323f)*q.x*(1+.133f*q.y),.319f+.343f*q.y,.128f*q.z};
    p.x+=.036f*sinf(q.y*2);
    V tone=mix(rank==2?rgb(0xc42a33):peach,white,s(-.79f,.37f,q.y+.167f*q.x));
    tone=mix(tone,peach,.28f*s(.24f,.07f,abs(sinf(11*q.x+4*q.y)))*s(.09f,-.81f,q.y));
    return Vertex{W(p),tone,q};
 });
 for(int d:{-1,1}){
   auto tip=[&](float v){
     float gape=.145f+.14f*swell+.07f*sinf(pace*2+.3f);
     return V{d*(.169f+.106f*sinf(pi*v)-v*v*(.289f-gape))-.113f*sq(v),.513f+.49f*v,.048f*d*sinf(pi*v)};
   };
   g.loft(CLAW,hero?22:7,hero?12:6,[&](float v){
      float r=(.132f+.024f*sinf(7*v))*(1-v)+.007f;
      return Vertex{W(tip(v)),mix(white,peach,s(.81f,1,v)*.41f),V{r,.72f*r,0}*(size*k)};
   },C.z);
   if(hero){
      for(int j=0;j<7;j++){
        float v=.16f+.094f*j;
        V p=tip(v);p.x-=d*(.12f*(1-v)+.021f);
        g.ell(CLAW,W(p),gray((.026f-.013f*v)*size*k),white,C,9);
      }
   }
 }
}
}
void sceneD(Stage&g){
 using namespace Fiddlers;
 float t=g.frame,slide=s(3,115,t);
 g.view({.62f-.74f*slide,1.41f-.54f*slide,7.01f},{.16f,.821f,.27f+.57f*slide},6.08f+.39f*slide,{0,.72f,1.84f},11,.006f);
 g.keep=2.42f;g.env=sunset;g.paint=colour;g.exposure=1.06f;g.ambient=.31f;g.fill=.28f;
 g.sun({.49f,.37f,-.81f},{0,.51f,0},14);
 g.key={1,.79f,.64f};g.sky=rgb(0xffd496);g.ground=rgb(0xa04f65);g.edge={.61f,.34f,.26f};
 g.fogStart=1.2f;g.fogEnd=18;g.fogColour=rgb(0xa17084);g.fogAmount=.49f;g.hue=1.08f;g.vignette=.55f;
 distant(g);
 for(int j=0;j<9;j++)for(int i=-6;i<=6;i++){
   int seed=(j+1)*173+i;
   float x=(1.23f+.109f*j)*(i+.5f*(j&1)+.17f*bipolar(seed*7));
   float z=-1.43f-1.29f*j+.29f*bipolar(seed*7+1);
   if(abs(x)>.61f*(7-z))continue;
   crab(g,x,z,.481f+.225f*rnd(seed+6),seed,0,t);
 }
 crab(g,.11f,.29f,1.14f,201,1,t);
 float move=s(45,106,t);
 crab(g,-3.44f+3.33f*move,1.742f+1.98f*move,.534f,381,2,t,move*19.f);
 solids=g.faces.size();sand(g);
}
