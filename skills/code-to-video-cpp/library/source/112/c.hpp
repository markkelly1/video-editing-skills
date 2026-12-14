// All the Wrong Spoons • stop motion apparatus in a patisserie.
namespace patisserie{
V plate=rgb(0xd0deea),brass=rgb(0xfaae54),steel=rgb(0x697589),ivory=rgb(0xfff3cf),black=rgb(0x191227),rose=rgb(0xfa6f92),blue=rgb(0x198b99),jade=rgb(0x72d5bb),sugar=rgb(0xffefee);
struct Beat{
 float f,x,nod,snap,attack,shake,caught,turn,blink,proud,hop,whip;
 V trunk,tip,eye;
 M head;
 Beat(float frame){
  f=floorf(frame*.5f)*2;
  whip=s(-5,48,f);
  float p1=s(6,28,f),p2=s(29,51,f);
  x=2.503f-.751f*p1-.788f*p2;
  hop=.048f*(arc(8,26,f)+arc(32,50,f));
  snap=pulse(36,54,65,72,f);attack=pulse(55,70,73,96,f);
  shake=pulse(93,99,109,117,f)*sin(.85f*f);
  proud=s(104,121,f);caught=s(70,72,f);
  nod=.062f*sin(.211f*f)+.032f*shake;
  trunk={x+.084f*attack,1.116f+hop-.169f*attack+.031f*shake+.05f*proud,0};
  turn=-.12f+.11f*s(24,48,f)-.503f*attack+.32f*proud+.058f*shake;
  head=ry(.176f+.458f*proud)*rz(-turn);
  V wait=trunk+V{-1.559f-.126f*s(31,55,f),.979f+nod+.057f*proud,.19f};
  tip=mix(wait,V{-.805f,1.371f,.226f},attack);
  eye=tip+head*X*1.025f;
  blink=pulse(53,54,56,58,f)+pulse(110,112,114,117,f);
 }
};
void fork(Stage&d,const Beat&b){
  float f=b.f,u=b.whip;
  V p={-1.13f+.302f*u-.59f*s(44,62,f),.85f+.737f*u+2.08f*s(44,62,f),-.081f+.146f*u};
  M F=rz(.24f+.174f*s(32,63,f))*ry(u*tau*2.12f);
  auto T=[&](V q){return p+F*q;};
  d.loft(STEEL,36,17,[&](float u){
    V r=keys<V>({{.178f,.022f,0},{.151f,.033f,0},{.062f,.026f,0},{.04f,.028f,0},{.044f,.027f,0},{.062f,.03f,0},{.107f,.029f,0},{.128f,.044f,0},{0,0,0}},u);
    return Vertex{T({0,.508f+1.55f*u,.069f+.042f*sin(u*pi)}),plate,r};
  },F.z);
  for(int i=0;i<4;i++){
    float r=(i-1.5f)*.093f;
    d.loft(STEEL,15,9,[&](float t){
      V q{r*(1+.026f*sin(pi*t)),t*.553f,0};
      q.z=.081f*sin(t*1.91f);
      return Vertex{T(q),plate,V{.041f*powf(max(.001f,t),.37f),.022f*sqrtf(t),0}};
    },F.z);
  }
}
void bowl(Stage&d,const Beat&b){
 V base{-1.653f,0,0};M B=rx(.5f*pi);
 d.turn(TILE,base,{},102,63,[&](float u){
  V p=keys<V>({{0,.013f,0},{.61f,.013f,0},{.661f,.083f,0},{.754f,.107f,0},{.868f,.189f,0},{.968f,.301f,0},{1.048f,.474f,0},{1.082f,.667f,0},{1.117f,.807f,0},{1.11f,.862f,0},{1.02f,.869f,0},{.992f,.612f,0},{.95f,.43f,0},{.761f,.195f,0},{0,.192f,0}},u);
  return Vertex{p,u>.64f?ivory:blue,p};
 });
 for(V p:{V{1.112f,.849f,.029f},V{1.118f,.822f,.014f},V{1.094f,.685f,.011f},V{.653f,.064f,.018f}})
   d.ring(GOLD,base+Y*p.y,B,p.x,p.z,brass,91,8);
 for(int i=0;i<24;i++){
   M A=ry(i*tau/24);
   V c=base+A*V{0,.445f,1.037f};
   d.ell(TILE,c,{.059f,.174f,.023f},jade,A*rx(.298f),15);
   d.ell(GOLD,c+A*V{0,.134f,.044f},{.027f,.028f,.019f},brass,A,11);
 }
 d.globe(DOUGH,87,42,[&](V q,float u,float v){
   V p=q*V{1.028f,.232f,1.028f};
   p.y+=.047f*noise(p*7)+.028f*noise(p*13);
   return Vertex{base+Y*.761f+p,sugar,p};
 });
 for(int i=0;i<4;i++){
   bool big=i==3;
   float h=big?1:.69f+.153f*rnd(i*17+8);
   V p=base+(i==0?V{-.661f,.883f,.259f}:i==1?V{-.223f,.948f,-.549f}:i==2?V{.176f,.923f,.399f}:V{.766f,.93f,.211f});
   float flight=big?b.caught:0;
   M R=rz((b.turn+.46f)*-.64f*flight)*ry(.61f*flight*b.shake);
   float up=s(-5+3*i,24+i*7,b.f);
   V pinned=b.tip-R*V{.08f,.44f,.015f};
   p=mix(p,pinned,flight);
   float spin=(1-up)*4*pi;
   auto trace=[&](float t){
    float r=.256f*(1-.67f*t);
    return V{r*cosf(spin+t*14.23f),up*(.612f*t+.138f*t*t*t),r*sinf(spin+t*14.23f)}*h;
   };
   d.grid(DOUGH,29,93,[&](float u,float v){
     V q=trace(v);M L=orient(trace(v+.002f)-trace(v-.002f));
     float a=tau*u,r=(.108f+.022f*cosf(a*7))*(1-pow8(v))*(1-.223f*v)*h;
     V piece=q+L*V{r*sinf(a),r*cosf(a),0};
     return Vertex{p+R*piece,mix(rose,sugar,.18f+.39f*cosf(a*7)*cosf(a*7)),piece};
   },true);
   for(int j=0;j<17;j++){
     float t=rnd(i*177+j*6),a=t*14.23f+spin;
     V at=trace(t)+V{cosf(a)*.096f,.033f,sinf(a)*.092f}*(h*(1-pow8(t)));
     d.ell(DOUGH,p+R*at,V{.009f,.023f,.009f}*h,j%3==0?ivory:jade,R*rz(t*13),8);
   }
   if(big){
    for(int j=0;j<17;j++){
      float a=j*2.419f,r=.061f+.189f*rnd(j*13+4);
      V q=base+V{.764f+.213f*cos(a),.925f,.216f+.232f*sin(a)};
      d.ell(DOUGH,q,{r*.45f,r*.371f,r*.53f},rose,ry(a),11,.23f);
      float t=span(72+j*.19f,94+j*.19f,b.f);
      if(t>0&&t<1){
        V v{1.046f+.291f*bipolar(j+3),1.53f+.65f*rnd(j+7),.61f*bipolar(j+2)};
        V a=q+v*t-Y*(sq(t)*3.91f);
        if(a.y>.018f)d.ell(DOUGH,a,gray(r*.146f),j%2?ivory:rose,ry(j*67),8,.18f);
      }
    }
   }
 }
}
void feet(Stage&d,const Beat&b){
 for(float side:{-1.f,1.f}){
   float start=side==1?4:21;
   float first=s(start,start+15,b.f),last=s(start+33,start+48,b.f);
   float kick=(side<0?0.f:1.f)*pulse(94,99,110,117,b.f);
   if(side<0)last=0;
   float step=arc(start,start+15,b.f)+(side>0?arc(start+33,start+48,b.f):0);
   float x=2.503f+.227f*side-(side==1?1.148f:1.033f)*first-(side==1?.891f:.0f)*last;
   float r=.41f*(sin(tau*first)+sin(tau*last))+.26f*b.shake*kick;
   M F=ry(side*.134f)*rz(r);
   V foot={x,.008f+.268f*step+.231f*kick+.231f*sq(sinf(r))/cosf(r),.224f*side};
   V heel=foot+F*V{.298f,.137f,0};
   V pin=b.trunk+V{.08f,-.208f,side*.183f};
   if(!control){
    // The bowl is an actual double-walled hollow drawn with its outer contact at y=0.
    for(float sgn:{-1.f,1.f})d.grid(STEEL,42,11,[&](float u,float v){
       float a=tau*u;
       V p={.366f*cos(a)*v,.143f*v*v-.009f*sgn*(1-.97f*pow8(v)),.203f*v*sin(a)*(1-.279f*cos(a))};
       return Vertex{foot+F*p,plate,p};
    },true);
    d.loft(GOLD,44,7,[&](float u){
      float a=tau*u;
      V p={.366f*cos(a),.143f,.203f*sin(a)*(1-.279f*cos(a))};
      return Vertex{foot+F*p,brass,gray(.008f)};
    });
   }else{
    d.ell(MATTE,foot+F*Y*.083f,{.318f,.087f,.149f},blue,F,19);
   }
   V knee=ik(heel,pin,.478f,.513f,X);
   for(int i=0;i<2;i++){
     V a=i?pin:heel,b=knee;
     d.loft(control?MATTE:STEEL,18,12,[&](float t){
       V p=mix(a,b,t)+X*(.047f*sin(t*pi));
       float r=.031f+.052f*pow4(t)+.021f*pow4(1-t);
       return Vertex{p,control?blue:plate,V{r,control?r:.024f,0}};
     });
   }
   d.ell(GOLD,knee,{.096f,.096f,.049f},brass);
   d.ell(STEEL,knee+Z*(.042f*side),{.056f,.056f,.024f},steel);
   if(side>0){
    for(int i=0;i<21;i++){
     float t=span(99+.23f*i,114+.21f*i,b.f);
     V p=foot+F*V{.111f*bipolar(17*i),.026f,.077f*bipolar(19*i)};
     p+=V{-.3f+.61f*bipolar(i*29),.533f+.28f*rnd(i*3),.19f+.33f*bipolar(21*i)}*t-Y*(1.32f*sq(t));
     p.y=max(.021f,p.y);
     d.ell(DOUGH,p,gray(.016f+.007f*rnd(i*11)),i%2?rose:sugar,{},7);
    }
   }
 }
}
void nips(Stage&d,const Beat&b){
 V tail=b.trunk+V{.483f,.307f,0},throat=b.trunk+V{-.38f,-.071f,0};
 V at=b.eye;
 M R=b.head;
 // A whisk in place of a rib cage, with a fluted pastry wheel behind it.
 if(control)d.ell(MATTE,b.trunk,{.567f,.301f,.251f},blue,rz(.27f),32);
 else for(int i=0;i<9;i++){
   float a=tau*i/9;
   d.loft(STEEL,32,7,[&](float t){
    V p=mix(throat,tail,t)+V{-.107f*cosf(a),.321f*cosf(a),.288f*sin(a)}*powf(sinf(pi*min(.99999f,t)),.619f);
    return Vertex{p,plate,gray(.019f)};
   });
 }
 d.ell(GOLD,tail,{.121f,.077f,.09f},brass,rz(.41f));
 d.bar(control?MATTE:STEEL,tail,tail+V{.267f,.111f,0},.047f,control?blue:plate);
 for(int i=0;i<3;i++){
   d.ring(GOLD,tail+V{.066f+.041f*i,.029f+.018f*i,0},ry(pi*.5f)*rx(-.42f),.046f,.009f,brass,18,6);
 }
 d.ell(GOLD,throat,gray(.117f),brass);
 V necktop=at-R.y*.031f;
 V knee=ik(throat,necktop,.667f,.642f,X);
 for(float side:{-1.f,1.f}){
   V z=Z*(.074f*side);
   for(int i=0;i<2;i++){
    V a=(i?necktop:throat)+z;
    d.loft(control?MATTE:STEEL,22,16,[&](float t){
      V p=mix(a,knee+z,t)+X*((i?-.086f:.069f)*sinf(pi*t));
      float r=keys<float>({.084f,.053f,.035f,.049f,.093f},t);
      return Vertex{p,control?blue:plate,V{r,control?r:.031f,0}};
    });
   }
 }
 d.ell(GOLD,knee,{.114f,.114f,.127f},brass);
 d.ell(STEEL,knee+Z*.117f,{.063f,.063f,.035f},steel);
 for(float side:{-1.f,1.f}){
   float a=.052f+.211f*b.snap+b.caught*.056f;
   M A=R*rz(-a*side);
   V origin=at+R.z*(side*.023f);
   // Long cross-over blades, flared scalloped jaws and oval finger rings.
   d.loft(control?MATTE:STEEL,37,14,[&](float u){
     V q={-.948f*u,.018f*side*sin(u*pi),-.023f*side*u};
     float r=keys<float>({.091f,.069f,.044f,.037f,.029f,.019f},u);
     return Vertex{origin+A*q,control?blue:plate,V{r,r*.46f+.011f,0}};
   },A.z);
   if(!control){
    V a=origin+A*V{.40f,-side*.109f,.025f*side};
    d.path(STEEL,origin,origin+A*X*.185f,a-A.x*.236f,a-A.x*.186f,.044f,.031f,plate);
    d.loft(STEEL,37,9,[&](float t){
       V q={.201f*cosf(tau*t),.102f*sinf(tau*t),0};
       return Vertex{a+A*q,plate,gray(.028f)};
    });
    d.grid(STEEL,19,16,[&](float u,float v){
      V p={-.853f-.225f*v,.038f*side*(1-sq(u*2-1))-.041f*side*pow4(v),.116f*sin(v*2.55f)*(2*u-1)};
      p.x+=.024f*cos(u*tau*4)*pow4(v);
      return Vertex{at+A*p,plate,p};
    });
    for(int i=0;i<4;i++){
      V q={-1.054f,.004f*side,(i-1.5f)*.036f};
      d.bar(STEEL,at+A*q,at+A*(q+V{-.037f,-.068f*side,0}),.017f,plate,7,.009f);
    }
   }else d.ell(MATTE,origin-A.x*.942f,{.151f,.054f,.059f},blue,A);
 }
 d.ell(GOLD,at,{.162f,.162f,.093f},brass);
 d.ring(STEEL,at+R.z*.089f,R,.129f,.026f,plate);
 d.ell(MATTE,at+R.z*.122f,{.086f,.086f*(1-.89f*b.blink),.033f},black,R);
 d.ell(BRIGHT,at+R*V{-.036f,.031f,.15f},gray(.023f*(1-.82f*b.blink)),white,R,10);
}
void kitchen(Stage&d){
 d.box(TILE,{0,2.71f,-4.281f},{9,3,.126f},blue);
 d.grid(WOOD,17,13,[&](float u,float v){V p={u*16-8,0,v*9-5};return Vertex{p,rgb(0xb06a43),p};});
 // Striped linen, a turned cake stand, copper canisters and sunny daisies.
 d.grid(CLOTH,51,36,[&](float u,float v){
   V p={-2.18f+2.91f*u-.61f*v,.013f+.058f*pow8(u)+.057f*sin(32*v)*pow4(u),1.44f+.46f*u-2.94f*v};
   return Vertex{p,ivory,V{u,v,0}};
 });
 for(int i=0;i<129;i++){
  float r=.009f+.027f*pow4(rnd(i*19+12)),x=-.56f+bipolar(i*19+1)*2.4f,z=bipolar(19*i+3)*1.26f;
  if(x<-.03f&&z<.84f)continue;
  d.ell(DOUGH,{x,r,z},V{r,.96f*r,1.4f*r},i%4?ivory:rose,ry(i),6);
 }
 for(int i=0;i<3;i++){
   V p={-3.91f+i*3.53f,0,-2.31f-.443f*i};
   float h=i==1?.981f:1.56f;
   d.turn(i?TILE:GOLD,p,{},29,16,[&](float t){
     V q=keys<V>({{.419f,.014f,0},{.481f,.076f,0},{.47f,h*.74f,0},{.372f,h*.867f,0},{.354f,h*1.12f,0}},t);
     return Vertex{q,i?jade:brass,q};});
   for(int j=0;j<3;j++)d.ring(GOLD,p+Y*(h*.832f+j*.039f),rx(.5f*pi),.39f-.013f*j,.021f,brass,32,7);
   if(i==1){
    for(int j=0;j<5;j++){
      V q=p+V{bipolar(j*13+2),1.85f+.98f*rnd(j*14+4),.211f*bipolar(j*3+7)};
      d.bar(MATTE,p+Y*.742f,q,.017f,blue);
      for(int k=0;k<7;k++)d.ell(MATTE,q+rz(k*tau/7)*X*.18f,{.174f,.083f,.068f},ivory,rz(k*tau/7),8);
      d.ell(DOUGH,q,gray(.116f),brass);
    }
   }
 }
 for(int i=-6;i<8;i++)for(int j=0;j<7;j++){
  V p={i*.91f,j*.856f+.41f,-4.016f};
  bool glass=i<0&&i>-6&&j>0;
  d.box(glass?BRIGHT:TILE,p,{.443f,.409f,.041f},glass?rgb(0xfff6d7)*1.196f:mix(rgb(0x087583),blue,rnd(11*i+j)));
 }
}
V silver(V p,V n,V eye,V c,V uv,float reach){
 float grit=noise(uv*96),scuff=noise2(uv.x*18+uv.z*25,uv.y*214+uv.z*34),tarnish=noise(uv*13);
 n=norm(n+V{.011f*grit,.011f*scuff,.016f*tarnish});
 V r=reflect(-eye,n);
 auto panel=[&](V dir,float w,float h){
   V q=orient(dir).inv(r);
   return s(w+.113f,w-.113f,abs(q.x)/max(.035f,q.z))*s(h+.122f,h-.122f,abs(q.y)/max(.035f,q.z))*s(.06f,.22f,q.z);
 };
 float a=panel({-.816f,.454f,.46f},.483f,.99f),b=panel({.42f,.811f,.364f},.91f,.338f);
 float strip=panel({.046f,.177f,1},.73f,.053f);
 float north=panel({.91f,.74f,-.83f},.224f,1.34f);
 V brasslight=mix(V{.47f,.29f,.188f},V{.189f,.246f,.336f},s(-.375f,-.231f,r.y));
 brasslight+=V{1.14f,.921f,.816f}*(1.169f*a+1.02f*b+.813f*strip)+V{.61f,.96f,1.17f}*north*1.342f;
 V reflected=c*brasslight*(1+.051f*grit+.076f*scuff+.058f*tarnish);
 return (reflected+V{249,251,252}*(.217f*pow4(1-sat(dot(n,eye)))))*(.13f+.87f*reach);
}
}
V cShade(Stage&d,int m,V p,V n,V eye,V c,V uv,int x,int y,float z){
 float occ=z<d.focus+1.238f&&(m==GOLD||m==STEEL||m==DOUGH||m==WOOD)?d.ao(x,y,n,z):1;
 if(m==GOLD||m==STEEL)return patisserie::silver(p,n,eye,c,uv,occ);
 float sh=z<d.focus+1.4f?d.shade(p,n):1,k=dot(n,d.lamp);
 float spec=pow16(sat(dot(n,norm(d.lamp+eye))));
 V r=reflect(-eye,n);
 float rim=pow4(1-sat(dot(n,eye)));
 if(m==WOOD){
   float t=uv.z*4.26f+.97f*noise2(uv.x*.59f,uv.z*1.4f)+.22f*noise2(uv.x*2,uv.z*4);
   c=c*(1+.136f*noise2(uv.x*3,t*5)+.099f*noise2(uv.x*.41f,t)-.097f*pow4(sinf(t*4.1f))-.096f*noise2(uv.x*.4f,t*1.826f));
   c=c*(.45f+.55f*s(.0f,.009f,abs(wrap(uv.z*.89f+.41f))));
 }
 if(m==CLOTH){
  c=mix(c,rgb(0xca4045),.84f*s(.201f,.181f,abs(wrap(uv.x*13)))*.67f+.42f*s(.201f,.181f,abs(wrap(uv.y*13))));
  c=c*(1+.094f*noise2(uv.x*397,uv.y*351));
 }
 if(m==DOUGH){
   float grain=noise(uv*163),skin=noise(uv*61);
   c=c*(1+.081f*grain+.072f*skin);
   k+=.092f*grain;
 }
 V key=V{.912f,.783f,.62f}*(sh*sat(.27f+.742f*k));
 V fill=V{.387f,.421f,.493f}+V{.104f,.127f,.131f}*n.y;
 V bounce=V{.322f,.215f,.139f}*sat(-n.y-.1f);
 V lit=c*sqrt3(fill+key+bounce)*occ;
 lit+=V{1,.941f,.86f}*(sh*spec*(m==TILE?86:29)+rim*17)*occ;
 if(m==TILE)lit+=V{.72f,.86f,.94f}*(.21f*s(.038f,.012f,abs(r.x+.61f))*212);
 return lit;
}
void cScene(Stage&d){
 using namespace patisserie;
 Beat b(d.frame);float f=d.frame;
 float u=s(0,51,f),v=s(60,101,f),q=s(116,143,f);
 V target={-.783f+.681f*u+.037f*v+.134f*q,1.232f-.022f*u+.079f*v,0};
 d.view({.494f-.884f*u-.187f*v,2.746f-.681f*u+.116f*v,7.631f},target,4.662f+1.134f*u-.368f*v-.084f*q,{-.251f,.956f,.146f},49,.018f-.031f*u);
 d.sun({-1.16f,1.41f,.51f},{0,.691f,0},7.32f);d.softness=.124f;
 d.bloom=.058f;d.exposure=1.042f;d.grain=1.79f;d.vignette=.549f;d.keep=.643f;
 d.zenith=rgb(0x4a6658);d.horizon=rgb(0xa7552f);
 kitchen(d);bowl(d,b);fork(d,b);feet(d,b);nips(d,b);
}
void cFinish(Stage&d){}
