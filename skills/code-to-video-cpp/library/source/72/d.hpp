// Styling studio. A profiling carriage guided by the taped clay fairing.
struct FilmD final:Stage {
 using Stage::Stage;
 enum { MUD=100, SCORE, TAPE, SHAVE, EDGE, CORK, BRUSH, FLOOR, PLASTER, GUM, TRACE };
 V terracotta=rgb(0xd57d49),dark=rgb(0x262734),iron=rgb(0x838b8a),oak=rgb(0xa35d29),gold=rgb(0xd79945);
 float x0=-1.029f,x1=1.051f,tool,cut,dy=.123f,thick=.048f,withdraw;
 V point,tip,T,B,N;
 float height(float x)const{return 1.329f+.121f*s(-1.f,.828f,x)-.107f*gauss(x,.13f,.65f)+.093f*gauss(x,-1.f,.253f);}
 float section(float x)const{return .46f+.10f*gauss(x,.437f,.389f)-.074f*gauss(x,-1.12f,.31f)-.089f*s(.812f,1.363f,x);}
 V flank(float x,float v)const{
  float a=s(-1.479f,-1.04f,x)*s(1.43f,1.103f,x);
  float crest=height(x);
  float rad=v>0?.224f+.144f*gauss(x,.41f,.41f)+.119f*s(.551f,1.204f,x):.37f+.512f*gauss(x,.161f,.638f);
  float q=v/rad;
  float z=section(x)*sqrtf(pos(1-.94f*pow4(q)))*sqrtf(pos(a));
  z+=.018f*gauss(v,.029f,.133f)-.054f*gauss(v,-.39f,.176f);
  return {x,crest+v,z};
 }
 V seam(float x)const{return flank(x,0);}
 float slice(float x,float v)const{
   float k=v/dy;
   float start=s(x0,x0+.065f,x),end=s(x1,x1-.048f,x);
   return thick*start*end*s(1.017f,.896f,abs(k))*(1-.294f*k*k+.026f*sinf(v*711)+.037f*sinf(v*314));
 }
 V stock(float x,float v,float side=1)const{
   V p=flank(x,v);if(side>0)p.z-=slice(x,v)*s(cut+.004f,cut-.009f,x);
   p.z*=side;return p;
 }
 void sculpture(){
   for(float side:{1,-1}){
    grid(MUD,301,84,[&](float u,float v){
      float x=mix(-1.479f,1.43f,u);
      float off=v<.5f?.37f+.512f*gauss(x,.161f,.638f):.224f+.144f*gauss(x,.41f,.41f)+.119f*s(.551f,1.204f,x);
      float f=2*v-1;
      // Concentrate samples where the knife is at work.
      float y=copysignf(mix(.246f*abs(f),off*sq(f),abs(f)),f);
      return Vertex{stock(x,y,side),terracotta,{x,y,side}};
    });
    for(float j:{-1,1})grid(MUD,137,14,[&](float u,float v){
      float x=mix(-1.479f,1.43f,u);
      float q=j*(j<0?.37f+.512f*gauss(x,.161f,.638f):.224f+.144f*gauss(x,.41f,.41f)+.119f*s(.551f,1.204f,x));
      V a=stock(x,q,side);
      return Vertex{V{x,a.y+j*.037f*(1-v*v),a.z*v},terracotta,{x,q,side}};
    });
   }
   // Thin styling tape and cross-register trim.
   float left=control?x0-.21f:max(x0-.21f,cut);
   auto tape=[&](float a,float b,float center,float w){
    if(b<=a+.00001f)return;
    grid(TAPE,144,8,[&](float u,float v){
      float x=mix(a,b,u),y=center+(2*v-1)*w;
      V p=stock(x,y);p.z+=.006f-.003f*pow4(2*v-1);
      return Vertex{p,dark,{x,y,v}};});
   };
   tape(left,1.26f,0,.035f);
   if(!control)tape(-1.24f,x0,0,.035f);
   tape(-1.277f,1.277f,-.187f,.007f);
   for(int k=-10;k<=10;k++)tube(TAPE,7,5,[&](float u){return stock(.109f*k,-.184f-u*(k%5?.021f:.067f))+Z*.004f;},dark,.003f);
   for(float x:{-1.13f,1.131f}){
     tube(TAPE,17,6,[&](float u){return stock(x,(u-.5f)*.323f)+Z*.004f;},dark,.008f);
     disc(METAL,stock(x,0)+Z*.011f,Z,.017f,.007f,gold,.003f,14);
   }
   // Clamped headstock, bars and nose.
   for(float j:{-1,1}){
    V p={1.12f,1.827f,.195f*j};bar(BRUSH,{1.374f,.602f,.182f*j},p,.045f,iron,16);
    bar(BRUSH,{1.315f,.845f,.217f*j},{1.392f,.609f,.219f*j},.062f,gold,16);
    bar(METAL,p,p+Z*(.39f*j),.026f,iron,14);
    bar(GUM,p+Z*(.18f*j),p+Z*(.402f*j),.047f,dark,18);
    for(int i=0;i<5;i++)ring(GUM,p+Z*((.194f+i*.044f)*j),{},.047f,.004f,rgb(0x525151),18,5);
    bar(BRUSH,p+Z*(.16f*j),p+V{.038f,.21f,.095f*j},.014f,iron);
    ell(MUD,p+V{.038f,.228f,.095f*j},{.103f,.062f,.034f},terracotta,rz(.14f*j));
   }
   disc(MUD,{1.356f,1.576f,0},X,.204f,.117f,terracotta,.087f);
   disc(BRUSH,{1.481f,1.576f,0},X,.184f,.034f,iron,.017f);
   disc(PLASTER,{1.503f,1.576f,0},X,.154f,.018f,rgb(0xd1d0ba));
   ell(GUM,{-.763f,1.636f,0},{.643f,.101f,.352f},rgb(0x513526),rz(-.055f),47);
   for(int k=-4;k<=4;k++)tube(TRACE,24,6,[&](float u){V p={-.713f+.102f*k,1.639f-.006f*k,.0f};
     return p+V{0,.103f*sinf(u*pi),.351f*cosf(u*pi)}*sqrtf(1-sq((k+.5f)/6.32f));},rgb(0x946142),.005f);
   // Stacked engine fins and paired exhausts under the clay.
   for(int k=0;k<10;k++)block(BRUSH,{.026f,.472f+.05f*k,0},{.433f-.011f*k,.014f,.322f},iron,.012f);
   for(float j:{-1,1}){
    tube(BRUSH,42,14,[&](float u){return bez(V{.49f,.66f,.263f*j},V{.547f,.21f,.44f*j},V{-.173f,.261f,.417f*j},V{-.771f,.331f,.38f*j},u);},iron,.041f);
    bar(METAL,{-.67f,.314f,.391f*j},{-1.662f,.461f,.366f*j},.075f,iron,18,.111f);
    disc(GUM,{-1.662f,.461f,.366f*j},X,.089f,.015f,dark,.003f);
   }
 }
 void wheel(float x){
  V p={x,.586f,0};
  grid(GUM,84,24,[&](float u,float v){float a=u*tau,b=v*tau;
    V q=V{cosf(a),sinf(a),0}*(.491f+.096f*spow(cosf(b),.76f))+Z*(.144f*spow(sinf(b),.78f));
    return Vertex{p+q,dark,{a,q.z,q.y}};},true,true);
  for(float j:{-1,1}){
   V hub=p+Z*(j*.099f);
   ring(METAL,hub,{},.401f,.026f,iron,65);
   disc(BRUSH,hub,Z,.15f,.092f,iron,.023f);
   disc(GOLD,hub+Z*(j*.097f),Z,.055f,.016f,gold,.007f,6);
   for(int k=0;k<24;k++){
    float a=k*tau/24;
    bar(METAL,hub+rz(a)*X*.123f,hub+rz(a+(k%2?.161f:-.161f))*X*.405f,.005f,iron,5);
   }
  }
  grid(MUD,54,19,[&](float u,float v){float a=.349f+u*2.305f,b=pi*v;
    V q=V{cosf(a),sinf(a),0}*(.582f+.068f*sinf(b))+Z*(.181f*cosf(b));
    return Vertex{p+q,terracotta,{x,u,0}};});
 }
 void studio(){
  block(FLOOR,{0,-.116f,0},{5.71f,.116f,1.73f},rgb(0xb49571),.041f);
  for(int i=-4;i<=4;i++){
   block(PLASTER,{i*1.22f,1.9f,-3.71f},{.594f,2.3f,.159f},rgb(0xa09274),.018f);
   block(BRIGHT,{i*1.22f,2.124f,-3.52f},{.574f,1.337f,.061f},V{312,288,244},.023f);
   for(float y:{.933f,1.59f,2.25f,2.91f})block(BRUSH,{i*1.22f,y,-3.432f},{.603f,.013f,.022f},dark,.005f);
  }
  for(int i=-2;i<=2;i++){
   block(CORK,{i*1.73f,.242f,-1.92f},{.846f,.476f,.423f},oak,.023f);
   for(int k=0;k<9;k++){
    V p={i*1.73f+(k-4)*.181f,.741f,-1.889f};
    float z=.081f+.211f*rnd(i*23+k);
    disc(k%3?GUM:CORK,p+Y*z,Y,.071f,z,k%3?dark:oak,.007f,16);
    disc(BRUSH,p+Y*(2*z),Y,.073f,.026f,iron,.006f,16);
   }
  }
  for(float j:{1,-1}){
    block(BRUSH,{2.34f*j,1.826f,1.19f},{.106f,1.93f,.118f},iron,.018f);
    block(BRUSH,{0,3.584f+.081f*j,1.113f},{2.37f,.066f,.079f},iron,.012f);
  }
  for(int i=0;i<74;i++){
    float x=1.81f*bipolar(i),z=.719f+.534f*rnd(i+14);
    ell(MUD,{x,.006f,z},{.051f,.015f,.021f},terracotta,ry(i),8,.161f);
  }
 }
 void carriage(){
  // Blade and polished edge follow the material-space shoulder.
  grid(BRUSH,46,13,[&](float u,float v){
   float y=(2*u-1)*(dy+.034f);
   V src=flank(cut,y)-Z*slice(cut,y)+N*withdraw;
   V p=src-T*(v*.202f)+N*(.125f*v+.051f*sq(v));
   return Vertex{p,iron,{u,v,0}};});
  tube(EDGE,36,7,[&](float u){float v=(2*u-1)*(dy+.027f);return flank(cut,v)-Z*slice(cut,v)+N*(.006f+withdraw);},rgb(0xe8e5d8),.007f);
  V axle=tip-T*.18f+N*.212f;
  bar(BRUSH,axle-Y*.273f,axle+Y*.275f,.037f,iron,18);
  for(float j:{-1,1})disc(BRUSH,axle+Y*(.275f*j),Y,.037f,.006f,iron,.002f,18);
  for(int i=-3;i<=3;i++)ring(GOLD,axle+Y*(i*.033f),rx(pi/2),.037f,.004f,gold,18,5);
  for(float j:{1,-1}){
   V a=axle+Y*(.191f*j),b=a-T*.162f+N*.123f;
   bar(BRUSH,a,b,.031f,iron,14);
   disc(GOLD,a,Z,.051f,.041f,gold,.005f,24);
   disc(BRUSH,a+Z*.044f,Z,.027f,.011f,iron,.003f,6);
   grid(CORK,20,26,[&](float u,float v){
     float r=.032f+.024f*sinf(v*pi)+.010f*gauss(v,.817f,.083f);
     V p=b-T*(.386f*v)+Y*(j*.014f*v)+(N*cosf(u*tau)+B*sinf(u*tau))*r;
     return Vertex{p,oak,{u,v,0}};},true);
   for(float z:{0.f,.093f,.346f,.387f})disc(GOLD,b-T*z,T,.063f,.017f,gold,.006f,21);
   V end=b-T*.381f+Y*(j*.016f);
   disc(BRUSH,end,T,.065f,.029f,iron,.009f);
   V mount={axle.x-.617f,axle.y+j*.251f,1.087f};
   bar(BRUSH,end,mount,.027f,iron,14);
   disc(GOLD,mount,Z,.057f,.031f,gold,.009f,16);
  }
  V carriage={axle.x-.617f,3.601f,1.09f};
  block(BRUSH,carriage,{.141f,.148f,.156f},iron,.019f);
  bar(BRUSH,carriage,{carriage.x,axle.y-.271f,1.089f},.039f,iron,14);
  for(int i=-1;i<=1;i++)disc(GOLD,carriage+Y*(.091f*i)+Z*.152f,Z,.026f,.009f,gold,.003f,8);
 }
 void shaving(){
   // Material arc table from the original shoulder, in order of consumption.
   constexpr int count=282;
   if(cut<=x0+.001f)return;
   array<float,count+1> src{},arc{},angle{};array<V,count+1> spine{};
   for(int i=0;i<=count;i++){
    src[i]=mix(cut,x0,i/float(count));
    if(i)arc[i]=arc[i-1]+len(seam(src[i])-seam(src[i-1]));
   }
   float r=.157f+.045f*arc[count];
   spine[0]=point-Z*(thick*.49f)+N*withdraw;
   angle[0]=.114f+.023f*sinf(t*22);
   for(int i=1;i<=count;i++){
    float step=arc[i]-arc[i-1],radius=sqrtf(max(.003f,r*r-.022f*arc[i]));
    angle[i]=angle[i-1]+step*s(.126f,.241f,arc[i])/radius;
    float a=.5f*(angle[i-1]+angle[i]);
    spine[i]=spine[i-1]+(T*cosf(a)+N*sinf(a))*step+B*(step*.034f*sinf(a*1.41f));
   }
   auto locate=[&](int i,float v,float f){
     float a=angle[i];float rough=.0023f*noise2(v*15,src[i]*77);
     float y=(v-.5f)*2*dy;
     V roll=N*cosf(a)-T*sinf(a);
     return spine[i]+B*(y+rough)+roll*(.5f*f*slice(src[i],y)+.009f*(1-sq(y/dy))+.64f*rough);
   };
   for(float j:{-1,1}){
    grid(SHAVE,count,24,[&](float u,float v){int i=int(count*u+.5f);return Vertex{locate(i,v,j),terracotta,{src[i],(v-.5f)*2*dy,j}};});
    grid(SHAVE,count,2,[&](float u,float v){int i=int(count*u+.5f);return Vertex{locate(i,j<0?.021f:.979f,2*v-1),terracotta,{src[i],.127f*j,0}};});
   }
 }
 void setup()override{
   float advance=s(.083f,.856f,t);cut=mix(x0,x1,advance);
   withdraw=.139f*s(.105f,.0f,t)+.327f*s(.841f,1.04f,t);
   point=seam(cut);T=norm(seam(cut+.01f)-seam(cut-.01f));
   N=norm(cross(T,Y));B=cross(N,T);
   tip=point-Z*slice(cut,0)+N*withdraw;
   float approach=s(.009f,.424f,t),rise=s(.154f,.668f,t);
   V target=mix(V{-.095f,1.13f,.237f},point+V{.069f,.037f,.17f}+N*(.58f*withdraw),approach);
   V eye=target+V{-.81f+1.47f*rise,1.064f+2.798f*rise,5.13f-2.132f*approach};
   view(eye,target,4.804f-3.24f*approach+.327f*s(.765f,.99f,t),target,21.f+.9f*approach,.045f-.119f*rise);
   keep=.269f;sun({.471f,1,.651f},{0,1.258f,.471f},5.171f);
   sky=rgb(0xa9ceef);ground=rgb(0xfdbd82);key={1.07f,.827f,.633f};edge={.69f,.81f,.95f};
   fill=.103f;ambient=.223f;grain=2.252f;softness=.067f;vignette=.518f;exposure=1.056f;bloom=.046f;
   fogColour=rgb(0xe5d3b8);fogStart=1.1f;fogEnd=7;fogAmount=.67f;
   studio();wheel(-1.354f);wheel(1.394f);sculpture();carriage();shaving();
 }
 V material(int m,V p,V n,V e,V c,V uv,int x,int y,float z)override{
   if(dot(n,e)<0)n=-n;
   if(m==MUD||m==SHAVE){
     bool chip=m==SHAVE;
     float a=uv.x,b=uv.y;
     float cutEdge=chip?s(.42f,.06f,uv.z):s(cut+.002f,cut-.014f,a)*s(0,.007f,slice(a,b))*s(.6f,.9f,uv.z);
     float tape=chip&&!control?s(.037f,.032f,abs(b))*s(.41f,.96f,uv.z):0;
     float coarse=noise2(a*52,b*48),fine=noise2(a*247,b*325);
     float line=sinf(204*b+24*sinf(a*4+14*b)+7*coarse);
     float grooves=.54f*sinf(631*b+.6f*coarse)+.33f*sinf(372*b)+.25f*noise2(b*729,a*3);
     V patina=mix(terracotta,rgb(0xffb47b),cutEdge);
     c=mix(patina,dark,tape)*(1+.035f*coarse+.052f*fine+.029f*line+.114f*cutEdge*grooves);
     n=norm(n+V{coarse*.021f,fine*.049f+.015f*line+.19f*cutEdge*grooves,.021f*line});
     float highlight=pow16(sat(dot(n,norm(e+lamp))));
     V light=Stage::material(MATTE,p,n,e,c,uv,x,y,z);
     return light+V{41,29,22}*(highlight*shade(p,n)*(.79f+.12f*grooves));
   }
   if(m==GUM){c=c*(.76f+.17f*noise(p*157)+.13f*sinf(96*uv.x+26*abs(uv.y)));m=MATTE;}
   if(m==CORK||m==FLOOR){
     float a=m==CORK?uv.x*tau:p.z,b=m==CORK?uv.y:p.x;
     float v=noise2(51*a,3*b)+.41f*noise2(137*a,15*b)+.44f*sinf(67*a+2.78f*sinf(11*b));
     c=c*(.921f+.129f*v);m=GLAZE;
   }
   if(m==TAPE){c=V{15,17,20}*(1+.137f*noise(uv*258));m=MATTE;}
   if(m==BRUSH||m==EDGE){
    V r=reflect(-e,n);
    float polish=.91f+.092f*noise2(uv.x*18,uv.y*217);
    V out=Stage::material(STEEL,p,n,e,c,uv,x,y,z);
    return (out+V{141,153,169}*(s(.211f,.134f,abs(r.x-.15f))*s(-.14f,.19f,r.y)))*polish;
   }
   return Stage::material(m,p,n,e,c,uv,x,y,z);
 }
};
