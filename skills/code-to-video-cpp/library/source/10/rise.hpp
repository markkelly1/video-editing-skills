// D. A length of resist-dyed cotton unwinds from the pegs and curls into
// a windsock. Arc length along each cross-section is conserved through the
// roll, before gathering at the tail and wrinkling in the wind.
#pragma once
struct Rise{
  Studio&r;float t;
  enum {DYE=1,COTTON,BIND,BOARDS,BRASS,INDIGO,ROOF,PAPER,STEM,FINS,STONE,GLASS,MOUNTAIN,THREAD};
  V red=rgb(0xdb2f23),black=rgb(0x102d48),orange=rgb(0xff9227),paper=rgb(0xfff0c8),blue=rgb(0x205c89),turq=rgb(0x51c4c3),gold=rgb(0xf7b143),wood=rgb(0x8e4e2f);
  float jump,wind,peel;
  static constexpr int N=240;
  struct Rib{V p,a,b,c;float roll,radius,taper,wave;};
  array<Rib,N+1> ribs;
  static float peg(float x){return 5.514f+.361f*sq(x/6.27f);}
  static float length(float u){return -3.09f+6.18f*u;}
  float release(float u)const{return smooth(.041f+.224f*u,.337f+.263f*u,t);}
  float rise(float u)const{return smooth(.103f+.237f*u,.58f+.211f*u,t);}
  float flex(float u)const{return (r.control?0.f:1.f)*smooth(.093f+.241f*u,.429f+.275f*u,t);}
  V middle(float u)const{
    float a=release(u),b=rise(u),x=length(u);
    float y=peg(x)-2.32f;
    float phase=20.4f*t-6.94f*u;
    float flutter=sn(phase)*(.132f+.32f*u*u)+.078f*sn(9.2f*t-5.133f*u);
    float wag=sn(phase*.869f-.3f)*(.076f+.364f*u*u)+.088f*cs(phase*.63f);
    x+=a*(.114f*sn(12*t)-.277f*sn(PI*b)-.25f*u);
    y=mix(y,7.491f+.156f*u+.291f*sn(8.65f*t-4.6f*u)+flutter,b);
    float z=.14f-a*1.59f+b*(wag+.141f*u+.307f*(1-expf(-6.75f*u)));
    return {x,y,z};
  }
  void shape(){
    jump=smooth(.119f,.778f,t);wind=smooth(.046f,.297f,t);peel=release(.5f);
    for(int i=0;i<=N;i++){
      float u=i/(float)N;
      float k=flex(u),w=20.4f*t-6.94f*u;
      V mid=middle(u);
      V a=unit(middle(u+.001f)-middle(u-.001f)),c=unit(cross(a,Y)),b=cross(c,a);
      float angle=k*(.141f*sn(w-.45f)+.053f*sn(2*w));
      b=rot(b,a,angle);c=cross(a,b);
      float taper=1.f+.207f*sn(PI*sat(u/.791f))-.546f*smooth(.373f,.84f,u);
      taper+=.037f*sn(1.31f*w)*smooth(.1f,.75f,u);
      ribs[i]={mid,a,b,c,k,.7385f*mix(1.f,taper,k),taper,w};
    }
  }
  Rib rib(float u)const{
    float f=sat(u)*N;int i=min(N-1,(int)f);auto &a=ribs[i],&b=ribs[i+1];
    float v=f-i;
    return {mix(a.p,b.p,v),mix(a.a,b.a,v),mix(a.b,b.b,v),mix(a.c,b.c,v),mix(a.roll,b.roll,v),
            mix(a.radius,b.radius,v),mix(a.taper,b.taper,v),mix(a.wave,b.wave,v)};
  }
  V skin(float u,float v,float height=0)const{
    Rib s=rib(u);float k=s.roll,b=s.radius;
    float theta=(.5f-v)*TAU,al=theta*k;
    float y=k<.0001f?theta*b:b*sn(al)/k;
    float z=k<.0001f?0:b*((1-cs(al))/k-k);
    float tail=smooth(.779f,1.f,u)*k;
    y+=tail*sn(theta)*(.646f+.124f*sn(s.wave+1.72f*theta));
    z*=1-.614f*tail;
    float x=-.439f*tail*sq(1-fabsf(sn(theta)))-.087f*tail*sn(s.wave*1.61f);
    float wave=sn(u*TAU*9.3f+1.32f*sn(7*v+3*t)+t*3.21f);
    float flutter=.18f*sn(7.8f*u+2.741f*v-4*t)+.131f*wave+.027f*sn(19.6f*TAU*u-.57f*sn(3*v)+t*2);
    z+=(1-k)*(.06f+.94f*sqrtf(max(0.f,v)))*flutter;
    float folds=.042f*sn(11*theta+.531f*sn(14.09f*u-12*t))+.019f*sn(19*theta+1.14f*sn(16*u+7*t));
    float q=k*folds*(.31f+u)*smooth(.002f,.079f,u)+height;
    y+=q*sn(al);z-=q*cs(al);
    x+=tail*.047f*sn(10*theta+s.wave);
    return s.p+s.a*x+s.b*y+s.c*z;
  }
  void sleeve(){
    r.grid(208,144,DYE,[&](float u,float v,int,int){
      return Point{skin(u,v),{},W,{u,v,flex(u)}};
    });
    for(float v:{.005f,.986f})r.cord(164,7,[&](float u){return skin(u,v,.018f);},.016f,paper,BIND,Y);
    for(float u:{.001f,.029f,.042f,.987f,.999f}){
      r.cord(127,8,[&](float v){return skin(u,v,.013f);},u<.008f?.034f:.014f,u==.029f?black:gold,BIND,X);
    }
    // Applied eye and gill cord follow the same moving warp as the pigment.
    for(float eye:{.467f}){
      for(int j=0;j<3;j++){
        float d=.312f-.067f*j;
        r.cord(62,7,[&](float a){
          float x=.144f+d*cs(TAU*a)/6.18f,y=eye+d*sn(TAU*a)/5.073f;
          return skin(x,y,.021f);
        },j==2?.019f:.014f,j==1?gold:black,BIND);
      }
      for(int j=0;j<3;j++){
        r.cord(48,7,[&](float a){
          float x=.212f+j*.017f+.05f*sn(a*PI),v=eye-.117f+.267f*a;
          return skin(x,v>.999f?v-1:v,.019f);
        },j==1?.016f:.009f,j==0?black:paper,BIND);
      }
    }
    auto fin=[&](float u0,float v0,float reach,float span,bool dorsal){
      auto finpoint=[&](float q,float a){
        float u=u0+reach*q+.062f*sn(q*PI)*a;
        float v=v0+span*q*(2*a-1);if(dorsal)v=v0+span*(a-.5f);
        float k=flex(u);
        float wave=sn(8*u+4*a-23*t);
        V p=skin(u,v,.028f);
        Rib s=rib(u);
        float w=(.55f+.45f*sn(PI*a))*sq(q);
        if(dorsal)p+=(s.b* (.343f+.058f*wave)+s.c*(.091f*wave))*(k*sn(q*PI)*a);
        else p+=(-s.c*(.431f+.125f*wave)-s.b*(.269f+.127f*wave))*(k*w);
        return p;
      };
      r.grid(36,20,FINS,[&](float q,float a,int,int){
        return Point{finpoint(q,a),{},mix(orange,red,a),{q,a,0}};
      });
      for(int j=0;j<=6;j++)r.cord(34,6,[&](float q){return finpoint(q,j/6.f);},j==0||j==6?.018f:.009f,j%2?gold:paper,BIND);
    };
    fin(.276f,.537f,.189f,.059f,false);
    fin(.296f,.252f,.31f,.025f,true);
    for(float v:{.26f,.744f}){
      float u=.978f;
      V end=skin(u,v);
      Rib q=rib(u);
      r.grid(32,4,FINS,[&](float a,float b,int,int){
        float sqr=a*a;
        V p=end+unit(q.a+X*1.34f)*(a*.839f)+Y*((b-.5f)*.109f+.167f*sn(q.wave+.52f+6*a)*a)+Z*(sqr*.16f*cs(16*t+6*a));
        p.y-=(1-jump)*.92f*a;p.x-=(1-jump)*.89f*a;
        return Point{p,{},v>.5f?gold:red,{a,b,0}};
      });
    }
    V eye{-4.348f,mix(5.573f,7.716f,release(0))+.112f*sn(16*t)*wind,-1.361f};
    V pole{-5.037f,8.211f,-1.591f};
    r.stick(pole,eye,.024f,paper,BIND);
    r.oval({eye},{.067f,.066f,.069f},gold,BRASS);
    for(float v:{.076f,.388f,.717f}){
      V p=skin(.003f,v,.015f);
      r.cord(24,6,[&](float a){
        return mix(eye,p,a)-Y*((.081f+.29f*(1-wind))*sn(PI*a));
      },.017f,paper,BIND);
    }
  }
  V fabric(V uv)const{
    float x=uv.x,y=uv.y;
    float u=x+.003f*(noise(x*136,y*162)-.5f);
    float v=y+.003f*(noise(y*153,x*147)-.5f);
    float theta=(.5f-v)*TAU;
    float side=cs(theta);
    float value=.47f+.36f*sn(theta)+.12f*sn(7*u+.38f*cs(4*theta));
    float s=fb(14*u,9*v);
    V c=mix(rgb(0xb91e22),rgb(0xff6430),value);
    c*=.925f+.142f*s;
    // Staggered resist lines on the two faces of the bolt.
    if(u>.231f+.044f*sn(v*TAU*3.3f-1.581f)&&u<.867f){
      float y=v*14.f+.37f*sn(u*8.32f);
      float dy=fract(y)-.5f;
      float row=floorf(y);
      float x=u*14.f+row*.5f+.535f*sq(2*dy);
      float a=fract(x);
      float shade=rnd((int)row+177*(int)floorf(x));
      if(shade>.913f)c=orange;
      else if(shade<.086f)c=rgb(0xc72a2c);
      c=mix(c,black,smooth(.149f,.086f,a)*.89f);
      c=mix(c,paper,smooth(.101f,.04f,a));
      c=mix(c,gold,.611f*smooth(.14f,.04f,fabsf(a-.246f)));
      c*=.876f+.207f*a;
    }
    float belly=smooth(-.665f,-.919f,sn(theta)+.083f*sn(11.45f*u)+.041f*sn(24.3f*u));
    c=mix(c,paper,.91f*belly);
    if(u>.803f){
      float an=theta*14+.72f*sn(u*33);
      c=mix(c,orange,smooth(.803f,.941f,u));
      c=mix(c,paper,smooth(.84f,.92f,cs(an)));
      c=mix(c,black,smooth(.987f,.995f,u));
    }
    if(u<.056f)c=u<.016f?black:u<.033f?paper:u<.042f?black:gold;
    if(u<.26f){
      float eye=.467f;
      float vy=v-eye;vy-=roundf(vy);
      float d=sqrtf(sq((u-.144f)*6.18f)+sq(vy*5.073f));
      if(d<.315f)c=paper;
      if(d<.231f)c=gold;
      if(d<.192f)c=black;
      if(sq((u-.133f)*6.18f)+sq((vy+.013f)*5.073f)<.0036f)c=paper;
      if(d>.352f&&d<.414f&&cs(atan2f(vy,u-.144f)*8)>.63f)c=paper;
    }
    return c;
  }
  V panel(float x,float z,float top,float w,float h,float u,float v,int seed)const{
    float a=x+(u-.5f)*w;
    float q=sn(a*6.9f+1.97f*v-t*4.72f);
    float k=sn(a*1.68f+3.26f*v-13.041f*t+.738f*seed);
    float gust=.166f+.623f*wind;
    float y=top+peg(a)-5.514f-v*h+gust*v*v*(.639f+.48f*sn(1.773f*a+v*3-12*t));
    float depth=z+.164f*q*(.18f+.82f*v)+v*gust*k;
    return {a+v*v*gust*(.75f+.31f*q),y,depth};
  }
  void hanging(float x,float z,float top,float w,float h,int seed){
    auto p=[&](float u,float v){return panel(x,z,top,w,h,u,v,seed);};
    r.grid(54,56,INDIGO,[&](float u,float v,int,int){
      return Point{p(u,v),{},seed%2?blue:black,{u*w,v*h,float(seed)}};
    });
    for(float a:{.01f,.99f})r.cord(54,6,[&](float v){return p(a,v)-Z*.011f;},.014f,paper,BIND);
    r.cord(54,6,[&](float u){return p(u,.992f);},.016f,paper,BIND);
    for(float a:{.11f,.89f}){
      V q=p(a,0)-Z*.014f;
      r.block({q},{.041f,.154f,.046f},.023f,wood,BOARDS,2);
    }
  }
  void rack(){
    // Bamboo, the hanging cable and spring clips stay put after the release.
    r.cord(136,9,[&](float a){
      float x=(a-.5f)*16;
      return V(x,peg(x)+.13f*wind*expbell(x*.316f),.205f);
    },.026f,wood,BIND);
    for(int i=0;i<8;i++){
      float u=.04f+i*(.92f/7),x=length(u);
      float freed=smooth(.033f+.22f*u,.098f+.23f*u,t);
      float after=max(0.f,t-(.064f+.224f*u));
      float turn=.13f*sn(34*t+i)*freed+.53f*sn(61*after)*expf(-11*after);
      V p{x,peg(x)+.13f*wind*expbell(x*.316f),.19f};
      V d=unit(V(sn(turn),cs(turn),0));
      for(int k:{-1,1}){
        V b=rot(d,X,k*(.129f+.316f*sin(PI*freed)));
        r.block({p+Z*(.032f*k)+Y*.071f,unit(cross(b,Z)),b,unit(cross(X,b))},{.043f,.169f,.021f},.014f,gold,BOARDS,1);
      }
      r.stick(p-X*.061f,p+X*.061f,.029f,black,BRASS);
    }
    for(int j:{-1,1}){
      // A narrow pair to the right leaves room for the trailing hem to curl.
      // Keep the wider left cloth as a dark ground for the white belly.
      hanging(j>0?5.329f:-4.172f,.181f,5.514f,j>0?1.21f:1.801f,4.42f,j+3);
      hanging(j>0?6.875f:-6.185f,.184f,5.514f,j>0?1.664f:1.91f,4.17f,j+4);
      V base=j==-1?V(-5.037f,0,-1.591f):V(6.51f,0,1.578f);
      float h=j==-1?8.463f:6.61f;
      r.stick(base,base+Y*h,.086f,rgb(0x80632e),STEM,12);
      for(int n=0;n<14;n++){
        float q=(n+.14f)/14*h;
        r.stick(base+Y*q,base+Y*(q+.046f),.11f,rgb(0x554326),STEM,10);
      }
      r.oval({base+Y*h},{.137f,.152f,.137f},gold,BRASS);
      if(j>0)r.stick(base+Y*5.906f,{6.46f,5.897f,.103f},.047f,wood,STEM);
      if(j<0){
        r.stick(base+Y*5.745f,{-5.22f,5.768f,.451f},.057f,wood,STEM);
        for(int k=0;k<5;k++)r.cord(18,5,[&](float a){
          return base+V(.123f*cs(a*TAU),5.689f+.041f*k,.128f*sn(a*TAU));
        },.024f,paper,BIND);
      }
    }
    r.cord(116,7,[&](float a){float x=(a-.5f)*21;return V(x,4.152f+peg(x)-5.514f,4.74f);},.028f,wood,BIND);
    for(int j:{-1,1})r.stick({j*8.43f,-1,4.74f},{j*8.43f,5.081f,4.74f},.07f,wood,STEM);
    for(int j=-4;j<=4;j++)if(j!=3)hanging(2.f*j,4.742f,4.147f,1.731f,2.19f+.184f*rnd(j+6),j+6);
  }
  V indigo(V uv,V c)const{
    float x=uv.x,y=uv.y;
    int k=static_cast<int>(uv.z);
    float a=x+.016f*noise(x*51,y*38),b=y+.016f*noise(x*39,y*41);
    float dye=noise(x*2.2f,y*2.3f);
    c*=.85f+.217f*dye;
    if(k%3==0){
      // Seigaiha rows, built from offset bands.
      float m=3*b;
      float u=fract(a*1.36f+.5f*floorf(m))-.5f,v=fract(m);
      float d=sqrtf(sq(u*2)+sq(v*.911f));
      if(d>1){d=sqrtf(sq(1-2*fabsf(u))+sq((1-v)*.72f));}
      float w=fabsf(fract(4.67f*d)-.5f);
      return mix(c,paper,smooth(.22f,.078f,w)*.91f);
    }
    if(k%3==1){
      float p=fract(2.94f*a)-.5f,q=fract(2.94f*b)-.5f;
      float d=sqrtf(p*p+q*q);
      c=mix(c,paper,smooth(.066f,.014f,fabsf(d-.36f)));
      if(d<.174f)c=mix(blue,paper,.82f);
    }else{
      float u=fract(a*.881f)-.5f,v=fract(b*.881f+.5f*floorf(a*.881f))-.5f;
      float h=atan2f(u,v),d=sqrtf(u*u+v*v);
      float petal=.248f+.138f*cs(5*h);
      c=mix(c,paper,smooth(.04f,.008f,fabsf(petal-d)));
      if(d<.133f)c=paper;
    }
    if(b<.18f||fmodf(b,1.384f)<.031f)c=paper;
    return c;
  }
  void gable(V p,float width,float depth,float h,int id){
    V wall=mix(rgb(0xded0ab),rgb(0xfff3db),rnd(id*111)),roof=mix(rgb(0x19526c),rgb(0x455769),rnd(id*81));
    float R=width*.185f;
    r.block({p+Y*(h*.5f)},{width*.5f,h*.5f,depth*.5f},.025f,wall,PAPER,1);
    r.block({p+Y*(h-.277f)},{width*.522f,.158f,depth*.519f},.028f,wood,BOARDS,1);
    r.block({p+Y*(h-.73f)},{width*.509f,.341f,depth*.506f},.015f,black,GLASS,1);
    for(int k=-7;k<=7;k++)
      r.block({p+V(width*.064f*k,h-.729f,-depth*.514f)},{.039f,.356f,.049f},.016f,wood,BOARDS,1);
    for(int j=-2;j<=2;j++){
      float x=j*.19f*width;
      r.block({p+V(x,h-2.51f,-depth*.506f)},{.042f,1.482f,.053f},.01f,wood,BOARDS,1);
      r.block({p+V(x+.39f,h-1.784f,-depth*.511f)},{.337f,.438f,.047f},.02f,wood,BOARDS,1);
      r.block({p+V(x+.39f,h-1.784f,-depth*.526f)},{.274f,.349f,.032f},.01f,black,GLASS,1);
    }
    for(int side:{-1,1}){
      r.grid(20,10,PAPER,[&](float a,float v,int,int){
        V q{side*width*.5f,h+v*R,(a-.5f)*depth*(1-v)};
        return Point{p+q,{},wall,q};
      });
      auto roofpoint=[&](float a,float b){
        float x=(a-.5f)*(width+.856f);
        float y=h+R*(1-b)-.147f*sn(PI*b)+.263f*power4(2*a-1)*(b+.25f);
        float z=side*b*(depth*.5f+.535f);
        return p+V(x,y,z);
      };
      r.grid(42,13,ROOF,[&](float a,float v,int,int){
        return Point{roofpoint(a,v),{},roof,{a,v,0}};
      });
      for(int i=0;i<=22;i++){
        float a=i/22.f;
        r.cord(5,5,[&](float v){return roofpoint(a,v)+Y*.052f;},.077f,roof,ROOF);
      }
      r.cord(36,6,[&](float a){return roofpoint(a,1);},.093f,wood,BOARDS);
    }
    r.stick(p+V(-width*.58f,h+R+.09f,0),p+V(width*.58f,h+R+.09f,0),.137f,roof,ROOF);
  }
  void yard(){
    // The bottom of the bolt hangs just above the dye yard. Behind the
    // drying rail is a second line on the lower roof of the next house.
    r.block({{0,-2.179f,7.5f}},{34,1.823f,28},.025f,rgb(0xb8b59d),STONE,1);
    for(int j=0;j<24;j++){
      float z=4.17f-j*.47f;
      V c=mix(rgb(0x936345),rgb(0xb77b4d),rnd(j+92));
      r.block({{0,-.047f,z}},{11.5f,.163f,.231f},.019f,c,BOARDS,1);
    }
    for(int j=-13;j<=13;j++){
      r.block({{.732f*j,.687f,2.897f}},{.066f,.617f,.075f},.026f,wood,BOARDS,1);
    }
    for(float y:{.36f,1.284f})
      r.block({{0,y,2.91f}},{10.34f,.073f,.097f},.017f,rgb(0x733c2b),BOARDS,1);
    for(float x:{-3.678f,3.76f}){
      V o{x,.114f,1.561f};
      r.grid(46,5,BOARDS,[&](float a,float v,int,int){
        V p=V(cs(TAU*a),0,sn(TAU*a))*(.479f+.178f*v)+Y*(v*.957f);
        return Point{o+p,{},wood,p};
      },true,true);
      for(float y:{.144f,.758f,.958f})
        r.cord(45,7,[&](float a){return o+V(cs(TAU*a),0,sn(TAU*a))*(.489f+y*.183f)+Y*y;},.037f,black,BIND);
      r.grid(42,10,INDIGO,[&](float a,float v,int,int){
        return Point{o+V(cs(TAU*a)*v*.621f,.816f+.025f*sn(a*11+v*4),sn(TAU*a)*v*.621f),{},blue,{a,v,4}};
      });
      r.stick(o+V(.193f,.218f,.071f),o+V(.416f,1.588f,.273f),.041f,wood,STEM);
    }
  }
  void city(){
    for(int k=0;k<3;k++)for(int j=-5;j<=4;j++){
      int n=90+j+13*k;
      float h=3.1f+2.3f*rnd(n+194)+1.794f*k;
      float x=6.191f*j+2.14f*k-1.631f,z=9.23f+k*6.44f+rnd(n)*1.94f;
      gable({x,-.86f,z},5.72f+.38f*rnd(n*13),4.361f,h,n);
    }
    for(int j=0;j<3;j++){
      r.grid(141,48,MOUNTAIN,[&](float a,float v,int,int){
        float x=mix(-67.f,65.f,a),z=24+v*14+j*10;
        float height=fb(.21f*x+.76f*j,.127f*z)*6.51f+2.67f*sn(x*.237f+z*.16f)+3.53f*cs(x*.1f+z*.18f);
        float y=(6.01f+.41f*j+height)*smooth(.014f,.741f,v);
        return Point{{x,y,z},{},mix(rgb(0x477d8b),rgb(0x8aada7),rnd(j)),{x,z,y}};
      });
    }
  }
  V sky(V d)const{
    float h=sat(d.y+.028f);
    V c=mix(rgb(0xffedce),rgb(0x33a4c3),smooth(.013f,.637f,h));
    float k=fb(d.x*8.41f+t*.343f,d.y*14.f+d.z*3.48f);
    float g=smooth(.469f,.617f,k);
    return mix(c,rgb(0xfff2d1),g*.837f)+V(1,.836f,.621f)*powf(sat(dot(d,r.sun)),14)*.32f;
  }
  V light(Hit h)const{
    V p=h.p,n=h.n,v=h.view,u=h.u,c=h.c;
    float s=dot(n,r.sun),lit=sat(s)*h.shadow;
    V w=V(.613f,.726f,.831f)+V(.68f,.469f,.259f)*lit;
    float edge=1-sat(dot(n,v));
    if(h.mat==DYE||h.mat==INDIGO||h.mat==FINS||h.mat==COTTON){
      if(h.mat==DYE){
        c=fabric(u);
        if(u.z>.91f&&u.x<.47f&&dot(h.p-rib(u.x).p,h.view)<0){
          float dim=expf(-7.f*u.x);
          c=mix(mix(c*.2f+V(.176f,.041f,.018f),c*.47f+V(.095f,.044f,.016f),dim),c,smooth(.26f,.47f,u.x));
        }
      }
      if(h.mat==INDIGO)c=indigo(u,c);
      if(h.mat==FINS){
        float border=min(u.y,1-u.y);
        c=mix(c,black,smooth(.078f,.014f,border)*.74f);
      }
      float scale=h.mat==DYE?1.f: .168f;
      float x=u.x*scale,y=u.y*scale;
      float weft=.047f*sn(2311*x)+.046f*sn(1986*y)+.087f*noise(734*x,673*y);
      float trans=sat(-s)*(.661f+.34f*h.shadow);
      float nap=power4(edge);
      V k=V(.573f,.622f,.69f)+V(.64f,.499f,.331f)*lit+V(.53f,.398f,.261f)*trans;
      c=c*k*(.936f+weft)*(.66f+.34f*h.ao);
      c+=V(.153f,.171f,.182f)*nap+V(.097f,.066f,.051f)*sq(trans);
    }else if(h.mat==ROOF){
      c*=.846f+.141f*noise(u.x*407,u.y*121);
      c=c*w*h.ao+V(.154f,.235f,.269f)*(sq(n.y)*.83f+.43f*sq(edge));
    }else if(h.mat==BIND||h.mat==THREAD){
      c=c*w*(.82f+.175f*noise(u.x*17,u.y*81))*h.ao+V(.156f,.148f,.11f)*sq(edge);
    }else if(h.mat==MOUNTAIN){
      c=c*w*(.91f+.09f*noise(u.x,u.y))+V(.14f,.191f,.217f);
    }else if(h.mat==GLASS){
      c=c*w+V(.216f,.376f,.561f)*sat(reflect(-v,n).y);
    }else{
      c*=.854f+.196f*noise(u.x*43,u.y*2);
      c=c*w*h.ao+V(.134f,.178f,.245f)*sq(edge);
    }
    float dist=smooth(8.17f,42.1f,h.depth);
    return mix(c,V(.827f,.857f,.823f),dist*.88f);
  }
  void shoot(){
    shape();
    float sweep=smooth(.044f,.784f,t);
    V eye=mix(V(.725f,2.543f,-7.732f),V(-3.911f,5.132f,-7.592f),sweep);
    eye.x-=.788f*expbell((t-.723f)*7.12f);
    V target=middle(.486f);
    target.y=mix(3.228f,7.049f,smooth(.146f,.735f,t));target.x-=.143f*sweep;
    r.setup(t,eye,target,mix(1.212f,1.421f,sweep)-.342f*expbell((t-.358f)*6.2f),V(-.642f,.713f,.362f),V(0,3.94f,.34f),16.47f);
    sleeve();rack();yard();city();
    r.shade([&](Hit h){return light(h);},[&](V d){return sky(d);});
    r.lens(len(eye-target)-.39f,4.4f,5.8f);
    r.bloom(max(2,r.w/182),.957f,.087f);
    r.grain=.024f;
    r.print([&](V c,float x,float y){
      float vig=1-.28f*(sq(x-.516f)+sq(y-.46f));
      c=(c-V(.011f,.021f,.037f))*(1.102f*vig);
      auto film=[](float a){return a<.859f?a:.859f+.141f*(1-expf(-7.09f*(a-.859f)));};
      return V(film(c.x),film(c.y),film(c.z))+V(.026f,.032f,.044f);
    });
  }
};
