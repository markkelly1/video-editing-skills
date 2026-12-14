// 86b | The shadow travels before the leaf disappears.
namespace Mimosa {
enum { PINK=M01,SEPAL,PINNA,SUIT,EYELET,LEATHER,SPUR,WING,LEG };
float timing;
float touch(float x,float t){
 float f=t-25-8.1f*abs(x-.12f);
 return s(-2,14,f);
}
float bow(float x,float t){
 float dt=max(0.f,t-25);
 float land=-.163f*s(21,26,t)*s(108,95,t)-.113f*expf(-dt*.089f)*sinf(dt*.51f);
 float kick=.116f*pulse(96,102,103,111,t)-.066f*pulse(106,112,113,121,t);
 return (land+kick)*bell(x/2.27f);
}
V stem(float x,float t,int tier){
 if(tier==1)return {x,-.72f+.048f*x+.16f*sinf(x*1.6f),.33f*x+.81f};
 if(tier==2)return {x,1.15f+.062f*(x-3.4f)-.124f*pulse(119,125,126,137,t),-.67f};
 return {x,.067f*x+.044f*cosf(x*.86f)+bow(x,t),0};
}
void lacquer(Stage&g,Skin&f){
 V u=f.uv;int m=f.m;
 if(m==PINNA){
   float vein=s(.09f,.023f,abs(u.x));
   float ribs=s(.15f,.019f,abs(sinf(27*u.y-3.5f*abs(u.x))));
   float wax=noise2(21*u.x,43*u.y);
   V c=f.c*(1+.093f*wax+.093f*ribs);
   f.c=mix(c,rgb(0xd1e552),vein*.66f);
   f.n=norm(f.n+V{.039f*wax,.041f*vein,.029f*ribs});
   f.pass=.82f;f.wrap=.29f;f.sp=.082f;
   f.sh=.111f+.889f*g.shade(f.p,g.lamp);
 }
 if(m==PINK||m==SEPAL){
   f.pass=.74f;f.wrap=.32f;f.sp=.08f;
   f.glow=f.c*(m==PINK?.274f:.087f);
 }
 if(m==WING){
   float x=u.x,y=u.y;
   float vein=s(.113f,.032f,abs(sinf(20*y+3*x+1.6f*sinf(4*x))));
   float cross=s(.14f,.029f,abs(sinf(57*x+3*y)));
   float scale=s(.01f,.34f,sinf(27*x+2*y+.47f*sinf(8*y)));
   V c=mix(rgb(0x15848f),rgb(0x67d8b1),s(.63f,.22f,y));
   c=mix(c,rgb(0x1c3542),.58f*scale*s(.24f,.61f,y));
   c=mix(c,rgb(0xedcf5d),s(.119f,.016f,y)+.79f*s(.83f,.98f,y));
   f.c=mix(c,rgb(0x274545),.63f*vein+.25f*cross);
   f.c=f.c*(.95f+.121f*noise2(x*144,y*38));
   f.sp=.16f;f.rough=.46f;f.wrap=.17f;
 }
 if(m==SUIT||m==LEG||m==LEATHER||m==SPUR){
   float n=noise(u*42);f.c=f.c*(1+.079f*n);
   f.n=norm(f.n+V{n*.063f,.04f*n,.05f*n});
   f.sp=.123f;f.rough=.42f;f.wrap=.27f;
 }
 if(m==EYELET){
    V d=reflect(-f.e,f.n);
    float h=s(.171f,.037f,len2(d-norm(V{-.52f,.77f,.61f})));
    float j=s(.048f,.01f,len2(d-norm(V{.77f,.39f,.49f})));
    float lattice=sin(67*u.x)*cos(67*u.y);
    f.c=f.c*(1+.089f*lattice);
    f.glow=V{1,.93f,.86f}*(225*h+171*j+37*s(.16f,.88f,d.y)+31*pow4(1-f.nv));
    f.sp=.34f;f.rough=.19f;
 }
}
V haze(Stage&g,V d){
  float clouds=.49f+.4f*noise2(d.x*11,d.y*7)+.19f*noise2(d.x*17,d.y*51);
  return mix(rgb(0x19466a),rgb(0xb1d5aa),sat(clouds));
}
void flowers(Stage&g,float t){
 for(int i=0;i<22;i++){
   float x=9*bipolar(i*9+41)+1,z=-2.1f-4*rnd(i*9+42);
   V base{x,-5,z};
   V top{x+.63f*bipolar(i+3)+.11f*sin(.044f*t+7*i),.28f+2.19f*bipolar(i*9+43),z};
   if(i==0){base={-3.71f,-3,.13f};top={-3.34f+.083f*sin(.091f*t),.19f,.21f};}
   if(i==1){base={4.94f,-3,-.5f};top={4.89f,.18f,-.23f};}
   g.tube(SEPAL,14,7,[&](float u){return bez(base,mix(base,top,.64f)-X*.48f,top,u);},rgb(0x378338),.044f,.016f);
   float r=.216f+.32f*rnd(17*i+31);
   g.ell(SEPAL,top,gray(r*.49f),rgb(0xd22e6c),{},12,.28f);
   int m=i<2?810:219;
   for(int j=0;j<m;j++){
     int k=i*31+j*43;
     float y=2*rnd(k)-1,a=2.39996f*j;
     V d=V{cosf(a)*sqrtf(1-y*y),y,sinf(a)*sqrtf(1-y*y)};
     V end=top+d*r*(.81f+.29f*rnd(k+1));
     V orange=mix(rgb(0xeb236d),rgb(0xffbacd),rnd(k+3));
     g.strand(PINK,3,[&](float u){
        V p=bez(top,end*.61f+top*.39f+Y*.048f,end,u);
        return Vertex{p,mix(rgb(0xbf1146),orange,u),{},norm(d+Y*.49f)};
     },.0064f,.0044f);
     if(j%3==0)g.ell(PINK,end,gray(.009f+.005f*rnd(k+6)),rgb(0xffebac),{},5);
   }
 }
 for(int i=0;i<78;i++){
   V a{12*bipolar(71*i+3),-3.68f,-4.96f-6.84f*rnd(73*i+2)};
   V b=a+V{1.91f*bipolar(i*19+2),6.41f+1.48f*bipolar(23*i),.71f};
   g.tube(SEPAL,8,5,[&](float u){return bez(a,mix(a,b,.55f)+X*.76f,b,u);},rgb(0x24635e),.039f,.018f);
   for(int j=0;j<6;j++){
     float v=.17f+j*.132f;
     V p=bez(a,mix(a,b,.55f)+X*.76f,b,v);
     V axis=norm(V{j%2?.97f:-.97f,.73f,bipolar(j*71+i)});V side=norm(cross(axis,Z));
     g.grid(SEPAL,3,8,[&](float u,float v){
        V q=p+axis*(v*1.74f)+side*((u-.5f)*.68f*sinf(pi*v))+Z*(.29f*sinf(pi*v)*u);
        return Vertex{q,mix(rgb(0x1e665b),rgb(0x78a989),v),q};
     });
   }
 }
}
void landing(Stage&g,float t,int tier){
 float left=tier==2?2.18f:-4.72f,right=tier==2?7.69f:3.74f;
 g.loft(SEPAL,88,10,[&](float u){
   V p=stem(mix(left,right,u),t,tier);
   return Vertex{p,rgb(0x649e2c),gray(tier==2?.004f+.049f*sqrtf(u):(.047f-.024f*u)*s(.998f,.871f,u)+.002f)};
 });
 int number=tier==2?17:27;
 for(int i=1;i<number;i++)for(int d:{-1,1}){
   float x=mix(left,right,i/float(number));int seed=i*17+61*tier;
   float delay=tier==0?29+10.3f*abs(x-.13f)+(d==1?15:0):tier==2?124+12*abs(x-3.54f):1000;
   float close=s(delay,delay+22,t);
   float settle=s(delay+19,delay+31,t);
   float angle=.047f*cosf(t*.056f+5*i)+1.386f*close+.079f*(close-settle);
   if(tier==0){float go=s(109,98,t)*bell(x/2.21f);angle*=1-(d==1?.31f:.17f)*go;}
   if(tier==2)angle*=d==1?.54f:.77f;
   float radius=(tier==0?1.71f:1.37f)*(.37f+.64f*powf(sinf(pi*i/number),.74f))*(.93f+.14f*rnd(seed+8));
   V base=stem(x,t,tier);
   V col=mix(rgb(0x128564),rgb(0x84bc21),.18f+.82f*rnd(seed+4));
   auto leaf=[&](float u,float v){
     float w=.113f*powf(max(.00001f,sinf(pi*v)),.52f);
     float w0=.06f*d+.039f*sinf(x*4);
     float longitudinal=radius*v;
     float arch=.124f*sinf(pi*v)+.034f*(1-s(.03f,.89f,abs(u)))+.021f*cosf(v*21)*u;
     V p{w*u+v*w0+.091f*v*v*close,arch+.051f*sq(v)*sinf(.081f*t+seed),longitudinal*d};
     float start=s(.032f,.29f,v);
     return base+rx(-angle*d*start)*p+Z*(.196f*close*d*s(0,.2f,v));
   };
   g.grid(PINNA,8,34,[&](float u,float v){
     u=u*2-1;
     return Vertex{leaf(u,v),col*mix(.79f,1.19f,v),{u,v,close}};
   });
   for(int j=0;j<2;j++){
     float v=.48f+.43f*rnd(83*seed+17*j);
     V p=leaf(.023f,v);
     g.ell(PINNA,p,gray(.012f),rgb(0xd4e66f),{},6);
   }
 }
}
void hopper(Stage&g,float t){
 float early=s(6,28,t),late=s(94,125,t);
 float push=4*early*(1-early),leap=4*late*(1-late);
 float x=-2.36f+2.47f*early+3.47f*late;
 float spring=pulse(0,5,6,11,t)+pulse(24,28,30,42,t)+pulse(78,91,94,99,t)+pulse(119,125,127,138,t);
 float rise=s(32,61,t)*s(93,83,t);
 V floor=mix(stem(x,t,0),stem(x,t,2),late);
 V root=floor+V{0,.495f-.136f*spring+.12f*rise+.941f*push+1.21f*leap,0};
 float pitch=.109f-.119f*spring+.17f*rise+.37f*sinf(tau*early)*push+.39f*sinf(tau*late)*leap;
 M R=ry(-.084f-.16f*rise-.558f*s(122,142,t))*rz(pitch);
 auto P=[&](V q){return root+R*q;};
 V turquoise=rgb(0x0a8c80),gold=rgb(0xf1bd32),indigo=rgb(0x132637),red=rgb(0xe94920),lime=rgb(0xb0d643);
 g.globe(SUIT,48,26,[&](V q,float u,float v){
   V p=q*V{.717f,.173f*(1+.36f*q.x),.181f*(1+.43f*q.x)};
   p.x-=.176f;p.y-=.031f+.055f*sq(q.x);
   V c=mix(gold,indigo,s(.49f,.91f,sin(q.x*29+.57f*q.y)));
   return Vertex{P(p),c,q};
 });
 g.grid(WING,68,13,[&](float u,float v){
   float x=.288f-1.51f*u;
   V p{x,.283f-.22f*u-.048f*u*u+.047f*sinf(pi*u)+.047f*sinf(v*pi),(.161f-.081f*u)*(v*2-1)};
   return Vertex{P(p),turquoise,{u,v,0}};
 });
 g.globe(LEATHER,44,28,[&](V q,float u,float v){
    V p={.318f+spow(q.x,.81f)*.338f,q.y*.296f,q.z*.268f};
    V c=mix(turquoise,lime,s(-.41f,.89f,q.y));
    c=mix(c,indigo,s(.13f,.019f,abs(q.y-.28f+.189f*q.x)));
    c=mix(c,gold,s(.093f,.021f,abs(q.y-.463f+.21f*q.x)));
    return Vertex{P(p),c,q};
 });
 float headAngle=.14f*sinf(t*.144f)-.16f*spring+.29f*rise;
 auto H=[&](V q){return P(V{.61f,.097f,0}+rz(headAngle)*q);};
 g.globe(SUIT,37,26,[&](V q,float u,float v){
    V p=q*V{.215f,.267f,.213f};
    p.x+=.069f*(1-q.y);
    V c=mix(gold,lime,s(.24f,.66f,q.y));
    c=mix(c,red,s(-.39f,-.85f,q.y));
    return Vertex{H(p),c,q};
 });
 for(int d:{-1,1}){
    V eye{.068f,.068f,d*.163f};
    g.ell(LEATHER,H(eye),V{.111f,.148f,.093f},indigo,R,21);
    g.globe(EYELET,24,17,[&](V q,float u,float v){
       V c=mix(rgb(0x5e1f16),rgb(0xd98336),s(-.37f,.71f,q.y));
       c=mix(c,indigo,s(.46f,.19f,abs(q.x-.21f)));
       return Vertex{H(eye+V{.019f,.007f,d*.027f}+q*V{.101f,.134f,.086f}),c,q};
    });
    auto feel=[&](float u){
       V p=bez({.104f,.204f,.071f*d},{.277f,.449f,.129f*d},{.649f,.634f,.281f*d},{.986f,.487f+.133f*sinf(t*.163f+d),.231f*d},u);
       return H(p);
    };
    g.tube(LEATHER,29,7,feel,indigo,.014f,.0037f);
    for(int j=0;j<16;j++)g.ell(SPUR,feel(j/16.f),gray(.014f-.007f*j/16.f),gold,{},7);
    g.ell(LEATHER,H({.172f,-.16f,.091f*d}),{.101f,.081f,.067f},red,R,18);
    g.loft(LEATHER,9,6,[&](float v){V p=H({.186f+.121f*sinf(pi*v*.89f),-.151f-.116f*v,d*(.089f-.064f*v*v)});return Vertex{p,indigo,gray(.049f*(1-v)+.003f)};});
    // Ridge of the folded wing case, visible under the shadow wave.
    g.grid(WING,77,19,[&](float u,float v){
       float w=.256f*powf(max(.001f,sinf(pi*u)),.57f);
       float x=.288f-1.51f*u;
       V p{x,.283f-.22f*u-v*w-.048f*u*u,d*(.161f+.082f*sinf(v*pi)-.081f*u)};
       p.y+=.047f*sin(pi*u);
       return Vertex{P(p),turquoise,{u,v,0}};
    });
    g.tube(LEATHER,18,6,[&](float u){return P({.288f-1.51f*u,.283f-.22f*u+.047f*sinf(pi*u)-.047f*u*u,d*(.161f-.081f*u)});},gold,.014f,.006f);
 }

 for(int d:{-1,1}){
   float flight=push+leap;
   auto foot=[&](float dx,float dz){
      V a=mix(stem(x+dx,t,0),stem(x+dx,t,2),late);
      a+=V{0,.039f,dz*.201f*d};
      V b=P({dx-.414f,-.38f,dz*1.43f*d});
      return mix(a,b,s(.021f,.55f,flight));
   };
   V hip=P({.067f,-.029f,.148f*d});
   
   V ankle=foot(-.351f,.164f);
   ankle.x-=flight*.68f;
   V line=ankle-hip;float lenA=max(.001f,len(line));
   float along=(sq(.868f)-sq(.952f)+sq(lenA))/(2*lenA);
   float reach=sqrtf(max(.0001f,sq(.868f)-sq(along)));
   V up=norm(cross(line,Z)+V{0,0,d*.174f});
   V knee=hip+line*(along/lenA)+up*reach;
   M N=orient(knee-hip,Z);
   g.grid(LEG,21,44,[&](float u,float v){
      float w=.136f*powf(max(.0001f,sinf(pi*v)),.68f)*(.83f+.3f*cosf(3*v))+.027f;
      V p=mix(hip,knee,v)+N*V{w*cosf(u*tau),w*.57f*sinf(u*tau),0};
      V c=mix(lime,gold,s(.49f,.89f,v));
      c=mix(c,indigo,pulse(.12f,.16f,.68f,.74f,v)*s(.12f,.37f,cosf(24*v+sin(tau*u)*3)));
      c=mix(c,red,s(.83f,.96f,v));
      return Vertex{p,c,{u,v,0}};
   },true);
   g.ell(SPUR,knee,{.059f,.06f,.078f},mix(red,indigo,.38f),N,15);
   g.ell(SPUR,knee+Z*(.047f*d),gray(.034f),indigo,R,13);
   g.loft(LEG,25,9,[&](float u){
      V p=mix(knee,ankle,u);float r=.032f-.015f*u;
      return Vertex{p,mix(indigo,red,pulse(.13f,.18f,.82f,.89f,u)),gray(r)};
   });
   for(int i=2;i<17;i++){
      float v=i/18.f;V p=mix(knee,ankle,v);
      V barb=p+R*V{-.073f,.058f,(i%2?1:-1)*.041f};
      g.bar(SPUR,p,barb,.019f,i%3?gold:indigo,6,.001f);
   }
   g.bar(LEATHER,ankle,ankle+R*V{.174f,-.016f,0},.024f,indigo,7,.013f);
   for(int j=0;j<2;j++){
     V a=P({.201f+.218f*j,-.134f,.138f*d});
     V b=P({.079f+.52f*j,.026f+.126f*flight,.263f*d});
     V c=foot(.147f+.554f*j,.148f);
     g.loft(LEG,12,8,[&](float u){
        return Vertex{mix(a,b,u),mix(turquoise,gold,u),gray(.031f+.021f*sinf(pi*u))};
     });
     g.ell(LEG,b,gray(.046f),indigo,R,10);
     g.tube(LEG,10,7,[&](float u){return bez(b,(b+c)*.5f+R*V{.024f,.008f,.041f*d},c,u);},red,.028f,.012f);
     g.bar(LEG,c,c+R*V{.113f,-.018f,0},.024f,indigo,7,.009f);
     g.filament(SPUR,c+X*.096f,c+X*.144f,c+X*.103f-Y*.031f,indigo,.009f);
   }
 }
}
}
void sceneB(Stage&g){
 using namespace Mimosa;
 float t=timing=g.frame;
 float early=s(2,35,t),late=s(89,135,t);
 float move=s(38,93,t);
 float A=s(6,28,t),B=s(94,125,t);
 V at{-1.81f+1.89f*early+3.42f*late,.48f+.66f*sinf(pi*A)+.86f*sinf(pi*B)+1.17f*late,.071f-.67f*late};
 V eye=at+V{-1.93f+3.16f*move,4.53f+2.46f*move,7.17f};
 g.view(eye,at,5.71f-.78f*move+.53f*late,at,53,.071f-.181f*move);
 g.keep=1.17f;g.ambient=.229f;g.fill=.137f;g.hue=1.066f;g.exposure=1.026f;
 g.sky=rgb(0x88c3ec);g.ground=rgb(0x916669);g.key={1.13f,1.08f,.84f};
 g.sun({.106f,.258f,1.24f},{at.x,.46f,0},8.08f);g.softness=.013f;
 g.kicker=norm(V{.75f,.56f,-.12f});g.edge={.46f,.48f,.33f};
 g.fogStart=.91f;g.fogEnd=7;g.fogAmount=.31f;g.fogColour=rgb(0x408ab6);
 g.env=haze;g.paint=lacquer;g.grain=1.81f;
 flowers(g,t);g.castFrom=int(g.faces.size());
 landing(g,t,0);landing(g,t,1);landing(g,t,2);
 if(control)g.castFrom=int(g.faces.size());
 hopper(g,t);
}
