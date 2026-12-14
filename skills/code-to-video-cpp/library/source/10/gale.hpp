// C. A toy stage. All four cloth systems retain material coordinates as the
// boards, gathering lines, gust and vortex pull them in different directions.
#pragma once
struct Gale{
  Studio& r; float t;
  enum {PLUSH=1,BRASS,PEARL,LIT,BOARD,FUNNEL,QUILT,PLASTER,RIBBON,CANVAS,SCRIM,TIMBER,PENUMBRA,SHINGLE,FELT};
  V crimson=rgb(0xc61328),gold=rgb(0xe4a553),cream=rgb(0xfce7bb),berry=rgb(0x8c1829),night=rgb(0x22182a),teal=rgb(0x155868),timber=rgb(0x4a2430);
  float opening,wind,cloud,travel,base,head,glow;
  Frame house,mill;
  static Frame orient(V p,float roll,float turn,float nod){
    auto fn=[&](V a){return rot(rot(rot(a,X,nod),Y,turn),Z,roll);};
    return {p,fn(X),fn(Y),fn(Z)};
  }
  void box(Frame f,V pos,V dims,V col,int mat,float edge=.018f){
    f.o=f(pos);
    r.block(f,dims,edge,col,mat,1);
  }
  void beam(Frame f,V a,V b,float w,float h,V col,int mat){
    V y=unit(f.dir(b-a)); V z=unit(cross(f.x,y));
    if(dot(z,z)<.4f)z=f.z;
    if(dot(z,f.z)<0)z=-z;
    V x=cross(y,z);
    r.block({f((a+b)*.5f),x,y,z},{w,.5f*len(b-a),h},.01f,col,mat,1);
  }
  void plan(){
    opening=smooth(.012f,.315f,t);
    cloud=smooth(.094f,.43f,t);
    wind=smooth(.167f,.476f,t);
    travel=smooth(.301f,.91f,t);
    base=mix(7.84f,.81f,cloud)+wind*.057f*sn(31*t);
    head=mix(2.88f,-.52f,travel)+.29f*sn(15*t);
    glow=.69f*expbell((t-.407f)*45)+.62f*expbell((t-.717f)*37)+.23f*expbell((t-.754f)*76);
    float m=smooth(.381f,.869f,t);
    float h=smooth(.667f,.982f,t);
    float shake=sn(109*t)*expbell((t-.66f)*16);
    float roll=.029f*shake+.134f*sn(7*h)*h-.29f*h+.076f*sn(25*t)*h;
    house=orient({-2.016f+3.793f*h-.245f*sn(h*PI)+.031f*shake,1.021f+2.739f*h+.24f*h*sn(t*22),1.814f-.583f*sn(h*PI)},
      roll,-.29f+.867f*h+.22f*sn(h*TAU),.215f*h*sn(19*t));
    mill=orient({2.42f-5.49f*m+.14f*sn(m*TAU),.965f+1.462f*m+1.574f*sn(PI*m)+.526f*expbell((m-.719f)*5)+.09f*m*sn(21*t),2.13f-.196f*sn(m*PI)+1.21f*expbell((m-.776f)*5)},
                .094f*wind+.29f*m+.175f*sn(m*TAU)*m+.17f*sn(t*30)*m,.182f-.638f*m,.108f*sn(t*29)*m);
    // Take the tower upstage before the gust sweeps its foot over the chimney.
    // Its sails stay below the valance, leaving space for the house to rise.
    mill.o+=V(-2.47f*expbell((t-.732f)*12),.966f*expbell((t-.658f)*13),
               1.59f*expbell((t-.677f)*11));
  }
  V velvet(int sign,float u,float v)const{
    float b=smooth(.011f+.117f*sq(v-.397f),.247f+.107f*v,t);
    float g=b*(5.597f+.68f*sn(v*PI)-3.04f*power4(v));
    float x=mix(-.083f+g,7.72f,u)+.043f*sn(17*u+.63f*v+11*t)*wind;
    float y=.377f+7.081f*v+b*(.49f+.55f*cs(5*u))*(1-v);
    y+=b*(1-u)*.193f*sn(11*u+13*t)*sn(PI*v);
    float q=TAU*(10.45f*u+.245f*sn(v*4+3*u))+g*.37f;
    float z=-.231f+(.213f-.035f*b)*sn(q)+.085f*sn(2*q+1.4f)+b*.191f*sn(u*4.72f+v*3+18*t)*(1-v);
    return {sign*x,y,z};
  }
  void drape(int sign){
    r.grid(181,43,PLUSH,[&](float u,float v,int,int){
      return Point{velvet(sign,u,v),{},crimson,{u,v,float(sign)}};
    });
    for(float a:{.003f,.026f})r.cord(90,8,[&](float v){return velvet(sign,a,v)-Z*.054f;},a<.01f?.046f:.019f,gold,BRASS);
    for(float a:{.009f,.043f})r.cord(194,7,[&](float u){return velvet(sign,u,a)-Z*.038f;},.032f,gold,BRASS);
    for(int i=0;i<53;i++){
      V p=velvet(sign,(i+.5f)/53.f,.009f)-Z*.039f;
      float phi=opening*.39f*sn(15*t+.5f*i);
      V d=-Y*cs(phi)+X*(sign*sn(phi));
      r.stick(p,p+d*.179f,.014f,gold,BRASS,5);
      r.oval({p+d*.19f},{.041f,.073f,.041f},gold,BRASS,7,5);
    }
    // The ruched valance has a scalloped pearl hem. A broad gold cable
    // crosses behind each curtain to its heavy swinging tassel.
    auto pelmet=[&](float a,float v){
      float x=7.27f*a;
      float y=6.81f-.61f*sq(sn(a*PI*2.4f));
      float q=sn(71*a+5*v);
      return V(sign*x,mix(y,8.54f,v),-.725f+.089f*q-.39f*sn(PI*v)*sq(sn(a*7.54f)));
    };
    r.grid(166,24,PLUSH,[&](float a,float v,int,int){
      return Point{pelmet(a,v),{},berry,{a*.7f,v,0}};
    });
    for(float v:{0.f,.083f})r.cord(112,8,[&](float a){return pelmet(a,v)-Z*.076f;},.041f,gold,BRASS);
    for(int j=0;j<55;j++){
      float a=(j+.5f)/55;
      V p=pelmet(a,.005f)-Z*.083f;
      r.oval({p-Y*.065f},{.051f,.069f,.051f},cream,PEARL,7,5);
      if(j%3==1){
        r.stick(p-Y*.063f,p-Y*.221f,.017f,gold,BRASS);
        r.oval({p-Y*.23f},{.037f,.068f,.04f},gold,BRASS,8,5);
      }
    }
    if(t>.062f){
      float tx=7.36f-1.865f*smooth(.08f,.306f,t);
      V p{sign*tx,3.69f,-.73f};
      for(int k:{-1,1})r.cord(40,8,[&](float a){
        return p+V(sign*1.46f*a,.174f*sn(a*PI)+k*.061f, .24f*a-.212f*sn(a*PI));
      },.057f,gold,BRASS);
      float h=.19f*sn(t*19)+.38f*expbell((t-.284f)*18);
      Frame f=orient(p,h*sign,0,.1f*sn(t*14));
      r.oval({p},{.168f,.198f,.146f},gold,BRASS);
      r.oval({f({0,-.37f,0})},{.124f,.202f,.127f},gold,BRASS);
      for(int j=0;j<22;j++){
        float a=j*TAU/22;
        r.cord(9,6,[&](float q){
          float radius=.044f+.136f*q;
          return f({cs(a)*radius+.152f*sn(21*t+j*.064f)*q*q,-.473f-.573f*q,sn(a)*radius});
        },.023f,j%3==0?gold:cream,BRASS);
      }
    }
  }
  void theatre(){
    r.block({{0,.159f,-.28f}},{9.47f,.229f,1.105f},.083f,timber,BOARD);
    r.block({{0,.44f,-1.197f}},{8.17f,.054f,.164f},.026f,gold,BRASS);
    for(int j=-14;j<=14;j++){
      V p{.519f*j,.531f,-1.272f};
      r.oval({p},{.165f,.092f,.129f},gold,BRASS,10,6);
      r.oval({p+Y*.083f},{.106f,.107f,.107f},V(1.95f,1.311f,.52f),LIT,10,7);
    }
    for(int sign:{-1,1}){
      drape(sign);
      for(int i=0;i<2;i++){
        float x=(6.45f+.81f*i)*sign;
        r.block({{x,3.81f,-.72f}},{.341f,3.52f,.412f},.108f,rgb(0x58202a),BOARD,2);
        for(int k=-3;k<=3;k++){
          float q=k*.108f;
          V a{x+q,.69f,-1.142f-.109f*cs(q*3)};
          r.stick(a,a+Y*5.64f,.051f,k%2?gold:rgb(0xa7682e),BRASS);
        }
        for(float y:{.51f,.78f,1.13f,6.03f,6.26f,6.5f})
          r.block({{x,y,-.811f}},{.463f,.092f,.502f},.035f,gold,BRASS,1);
      }
      // Recessed lateral boxes with paired lamps.
      for(int i=0;i<3;i++){
        V q{sign*8.64f,1.01f+2.19f*i,-.14f};
        r.block({q+Z*.49f},{1.23f,1.13f,1.35f},.15f,night,BOARD);
        for(int j=0;j<12;j++)r.stick(q+X*(j*.18f-1)+Z*(-1.382f),q+X*(j*.18f-1)+Z*(-1.382f)+Y*.611f,.036f,gold,BRASS);
        for(int j:{0,1})r.block({q+Z*(-1.394f)+Y*(.6f*j)},{1.47f,.086f,.17f},.067f,gold,BRASS);
        r.oval({q+Y*1.38f-Z*1.003f},{.24f,.35f,.23f},V(1.59f,.83f,.21f),LIT);
      }
    }
  }
  static float field(float x,float z){
    return .78f+.14f*sn(.776f*x+1.27f*z)+.166f*sn(z*1.53f-.66f*x)+.15f*cs(1.38f*x+.83f*z)+
      smooth(3,8,z)*(.87f+.42f*sn(.874f*x+z));
  }
  void ground(){
    r.grid(189,106,QUILT,[&](float u,float v,int,int){
      float x=(u-.5f)*18,z=.28f+7.61f*v;
      float h=field(x,z)+.022f*sn(15*x+sn(6*z))+.033f*sn(13*z);
      float root=sq((x+2)*.92f)+sq((z-1.843f)*1.27f);
      h+=expbell((t-.738f)*27)*.475f*expf(-root*1.63f);
      h+=.23f*wind*expf(-sq(x-head)*.54f-sq(z-3.96f)*.77f)*sn(5*x+4*z-27*t);
      float p=sn((x+z)*1.68f)*cs(z*1.76f-x*1.11f);
      return Point{{x,h,z},{},mix(rgb(0x1b5651),rgb(0x83ac59),.5f+.46f*p),{x,z,p}};
    });
    for(float z:{.674f,1.6f,4.516f,5.938f}){
      r.cord(185,5,[&](float a){
        float x=(a-.5f)*18,w=z+.235f*cs(1.923f*x);
        return V(x,field(x,w)+.055f,w);
      },.019f,rgb(0xb7ad61),RIBBON);
    }
    // A quilted apron turns over the front batten. Its top shares the exact
    // stage surface, keeping the front lights and the curtain on the near side.
    auto lip=[&](float x){
      float z=.28f;
      float h=field(x,z)+.022f*sn(15*x+sn(6*z))+.033f*sn(13*z);
      return V(x,h,z);
    };
    r.grid(189,12,QUILT,[&](float a,float b,int,int){
      V p=lip((a-.5f)*18);
      p.y=mix(.232f,p.y,b);p.z-=.072f*sn(PI*b);
      return Point{p,{},mix(rgb(0x194345),rgb(0x307055),b),{p.x,b*.51f,0}};
    });
    r.cord(199,6,[&](float a){return lip((a-.5f)*18)-Z*.035f;},.036f,gold,RIBBON);
    for(int i=-46;i<=46;i++){
      r.cord(6,5,[&](float q){return lip((i+q)*.157f)-Y*(.029f+.079f*sn(q*PI))-Z*.055f;},.014f,cream,RIBBON);
    }
    for(int i=0;i<22;i++){
      float x=(rnd(i*15+27)-.5f)*17;
      float z=3.92f+3.6f*rnd(i*5341+983);
      float h=.39f+1.35f*rnd(i*552+29);
      V p{x,field(x,z)-.182f,z};
      float lean=-.094f+.24f*wind*sn(21*t+x)-.34f*wind;
      Frame f=orient(p,lean,0,0);
      r.stick(p,f({0,.85f*h,0}),.061f,timber,BOARD);
      r.cable(16,12,[&](float a){return f({.17f*sn(PI*a)*lean*h,(.21f+.81f*a)*h,0});},
        [&](float a){return h*(.018f+.166f*sqrtf(max(0.f,sn(PI*sqrtf(a)))))*(.933f+.089f*sn(33*a));},i%2?rgb(0x315b44):rgb(0x214140),FELT,X);
    }
    // The storm sky is painted into a bowed and wrinkling cyclorama.
    r.grid(114,56,SCRIM,[&](float u,float v,int,int){
      float x=(u-.5f)*31,y=14*v;
      return Point{{x,y,9-.017f*x*x+.094f*sn(6*x+.831f*y+3*t)},{},W,{x,y,0}};
    });
    r.oval({{6.742f,5.77f,7.42f}},{1.03f,1.03f,.172f},rgb(0xffebbc),LIT,40,24);
    r.cord(90,8,[&](float a){return V(6.742f+cs(a*TAU)*1.04f,5.77f+sn(a*TAU)*1.04f,7.34f);},.031f,gold,BRASS);
    for(float x:{6.04f,7.434f})r.stick({x,6.51f,7.42f},{x,10.18f,7.42f},.011f,gold,BRASS);
    
  }
  void farm(){
    Frame a=house;
    V red=rgb(0xc83824),tan=rgb(0xf2d290),pine=rgb(0x152d38);
    box(a,{0,.614f,0},{1.078f,.64f,.758f},red,PLASTER);
    for(int k:{-1,1}){
      for(int j=0;j<9;j++)box(a,{k*1.08f,.664f,(j-4)*.17f},{.025f,.563f,.014f},berry,TIMBER);
      r.grid(9,8,PLASTER,[&](float u,float v,int,int){
        V p{(u-.5f)*(1-v)*2.16f,1.23f+.948f*v,.75f*k};
        return Point{a(p),{},red,p};
      });
      float angle=k*.728f;V e=a.x*cs(angle)-a.y*sn(angle),d=a.x*sn(angle)+a.y*cs(angle);
      Frame roof{a({k*.626f,1.69f,0}),e,d,a.z};
      box(roof,{},{.876f,.072f,.956f},pine,SHINGLE,.031f);
      for(int j=-5;j<=5;j++)
        box(roof,{0,.076f,.176f*j},{.855f,.028f,.013f},rgb(0x47414a),TIMBER);
      box(roof,{0,.052f,-.954f},{.877f,.074f,.041f},tan,TIMBER);
      box(a,{k*1.071f,.64f,-.773f},{.056f,.623f,.042f},tan,TIMBER);
      V p{k*.685f,.68f,-.785f};
      box(a,p,{.221f,.29f,.026f},tan,TIMBER);
      box(a,p-Z*.037f,{.161f,.233f,.024f},V(1.623f,.894f,.21f),LIT);
      box(a,p-Z*.072f,{.019f,.26f,.012f},timber,BOARD);
      box(a,p-Z*.072f,{.191f,.02f,.012f},timber,BOARD);
      for(int j:{-1,1})box(a,p+X*(j*.28f),{.045f,.26f,.032f},teal,TIMBER);
      box(a,{k*1.106f,.635f,.077f},{.03f,.29f,.24f},tan,TIMBER);
      box(a,{k*1.14f,.635f,.077f},{.05f,.214f,.16f},V(1.36f,.811f,.293f),LIT);
      box(a,{k*1.19f,.635f,.077f},{.025f,.014f,.24f},timber,TIMBER);
    }
    box(a,{0,1.204f,-.783f},{1.121f,.051f,.053f},tan,TIMBER);
    box(a,{0,.467f,-.78f},{.295f,.51f,.046f},tan,TIMBER);
    box(a,{0,.439f,-.841f},{.231f,.442f,.043f},teal,TIMBER);
    box(a,{0,.59f,-.89f},{.151f,.181f,.02f},pine,TIMBER);
    r.oval({a({.151f,.392f,-.919f})},{.052f,.052f,.041f},gold,BRASS,10,6);
    r.oval({a({0,1.582f,-.766f}),a.x,a.y,a.z},{.207f,.207f,.043f},tan,TIMBER);
    r.oval({a({0,1.582f,-.816f}),a.x,a.y,a.z},{.146f,.146f,.022f},V(1.42f,.721f,.285f),LIT);
    box(a,{0,-.008f,0},{1.148f,.094f,.852f},timber,TIMBER);
    box(a,{.69f,1.981f,.336f},{.166f,.521f,.189f},red,PLASTER);
    box(a,{.69f,2.468f,.336f},{.222f,.12f,.237f},tan,TIMBER);
    box(a,{.69f,2.587f,.336f},{.14f,.021f,.136f},night,BOARD);
    for(int j=0;j<13;j++){
      float x=(j-6)*.17f;
      r.stick(a({x,0,-.42f}),a({x,-.153f-.16f*rnd(j+821),-.42f}),.044f,timber,BOARD);
    }
    // Narrow joining cords tug at the patchwork before the footings lift.
    float extension=smooth(.725f,.813f,t);
    for(int j=0;j<11;j++){
      float x=(rnd(j*1121+211)-.5f)*1.89f,z=(rnd(j+61)-.5f)*1.31f;
      V a0=a({x,-.075f,z}),b={-2.016f+x,.711f,1.81f+z};
      V end=mix(b,a0+(Y*(-.358f-.42f*rnd(j+12)))-X*.3f,extension);
      r.cord(8,5,[&](float u){return mix(a0,end,u)+X*(.083f*sn(7*u+21*t+j)*u);},.017f,rgb(0xb4b75b),CANVAS);
    }
  }
  void windmill(){
    Frame a=mill;

    r.grid(42,18,PLASTER,[&](float u,float v,int,int){
      float q=.718f-.289f*v;
      V p{q*cs(u*TAU),2.1f*v,q*sn(u*TAU)};
      return Point{a(p),{},cream,p};
    },true,true);
    r.grid(32,12,SHINGLE,[&](float u,float v,int,int){
      float z=(1-v)*.613f;
      V p{z*cs(TAU*u),2.07f+.666f*v,z*sn(TAU*u)};
      return Point{a(p),{},berry,p};
    },true,true);
    for(int j=0;j<4;j++){
      float h=.046f+j*.672f;
      r.cord(48,7,[&](float u){
        float q=.745f-.142f*h;
        return a({q*cs(u*TAU),h,q*sn(u*TAU)});
      },.043f,j==3?redwood():teal,TIMBER);
    }
    r.grid(48,8,TIMBER,[&](float u,float v,int,int){
      V p{v*.717f*cs(TAU*u),.018f,v*.717f*sn(TAU*u)};
      return Point{a(p),{},timber,p};
    },true,true);
    for(int j=-2;j<=2;j++){
      float x=.254f*j;
      box(a,{x,-.024f,0},{.027f,.046f,sqrtf(.474f-x*x)},redwood(),TIMBER);
    }
    box(a,{0,.363f,-.659f},{.177f,.383f,.073f},teal,TIMBER);
    box(a,{0,1.216f,-.572f},{.147f,.21f,.052f},timber,BOARD);
    box(a,{0,1.216f,-.631f},{.09f,.157f,.024f},V(1.58f,.935f,.311f),LIT);
    r.stick(a({0,2.021f,-.428f}),a({0,2.021f,-.994f}),.094f,timber,TIMBER);
    float spin=1.032f-4.1f*t-16.56f*(t-.22f)*smooth(.22f,.573f,t);
    for(int i=0;i<4;i++){
      float angle=i*PI*.5f+spin;
      V x=a.x*cs(angle)+a.y*sn(angle),y=-a.x*sn(angle)+a.y*cs(angle);
      Frame w{a({0,2.021f,-.874f}),x,y,a.z};
      box(w,{0,.764f,0},{.049f,.858f,.048f},timber,TIMBER);
      r.grid(6,14,CANVAS,[&](float u,float v,int,int){
        float f=.118f+.216f*v;
        V p{u*f,.374f+1.211f*v,-.037f-.112f*sn(u*PI)*sn(PI*v)};
        return Point{w(p),{},v<.16f||v>.86f?berry:cream,p};
      });
      for(int j=0;j<6;j++){
        float p=j*.2f;
        r.stick(w({0,.375f+p*1.211f,-.058f}),w({.13f+.215f*p,.375f+p*1.211f,-.058f}),.015f,teal,CANVAS);
      }
      r.stick(w({.119f,.372f,0}),w({.334f,1.593f,0}),.025f,timber,TIMBER);
    }
    r.oval({a({0,2.021f,-.991f}),a.x,a.y,a.z},{.177f,.177f,.12f},gold,BRASS);
  }
  V redwood(){return rgb(0x6e2526);}
  V centre(float v)const{
    float y=mix(base,8.42f,v);
    float x=head*(1-.38f*v)+.392f*sn(7*v-9*t)+.214f*sn(14*v+21*t);
    return {x,y,4.197f+.21f*sn(11*v+13*t)+.91f*expbell((t-.674f)*15)};
  }
  float rad(float v)const{
    return .221f+.843f*v+1.22f*v*v+2.67f*power4(v);
  }
  V whirl(float u,float v,float add=0)const{
    float a=u*TAU+16*t+2.315f*logf(v+.066f);
    float q=TAU*u;
    float w=.131f*sn(12*q+3*v)+.052f*sn(24*q+.3f+4*v)+.066f*sn(6*q+4*v);
    float R=rad(v)*(1+(r.control?0:w))+add;
    float lift=(.078f+.13f*v)*sn(q*5+v*13);
    return centre(v)+V(cs(a)*R,lift,sn(a)*R);
  }
  void cyclone(){
    if(t<.078f)return;
    r.grid(184,98,FUNNEL,[&](float u,float v,int,int){
      V color=mix(rgb(0x234576),rgb(0x8ca9f7),.5f+.39f*sn(6*TAU*u+2*v));
      return Point{whirl(u,v),{},color,{u,v,0}};
    },true,true);
    for(int i=0;i<5;i++){
      auto curve=[&](float u){return whirl(i*.2f+u*.329f,u,.026f);};
      if(!r.control){
        r.cord(184,7,curve,i==2?.056f:.039f,i==2?cream:rgb(0x8be0e3),RIBBON);
        for(int j=0;j<46;j++){
          float a=(j+.55f)/46;
          float d=.037f+.043f*a;
          r.oval({curve(a)},{d,d,d},j%6?cream:gold,PEARL,6,4);
        }
      }
    }
    // Three lengths of unsecured fringe stream off the lower lip.
    for(int k=0;k<3;k++){
      auto tassel=[&](float u){
        float a=17*t+u*2.89f+k*TAU/3,r=1.03f-.59f*u;
        V c=centre(.086f+.041f*u);
        V loose=c+V(r*cs(a),-.35f*cs(u*PI)+.096f*sn(13*u+21*t),r*sn(a));
        return mix(loose,whirl(k/3.f,.135f,.03f),u*u);
      };
      r.cord(23,6,tassel,.023f,k==1?gold:cream,RIBBON);
      r.oval({tassel(0)},{.048f,.071f,.048f},cream,PEARL,8,5);
    }
    for(int i=0;i<17;i++){
      float t0=i*.0588f;
      r.cord(24,5,[&](float u){
        float a=i*TAU/17+24*t+2*u;
        V p=whirl(t0,.142f*u,.018f);
        return p+V(cs(a),0,sn(a))*(sq(1-u)*.55f)+Y*(.142f*sn(9*u+t*19+i));
      },.015f,i%2?gold:cream,RIBBON);
    }
  }
  void fence(){
    // The local front reaches the right end of the fence first. The rails and
    // pickets leave at different rates, entering the same helical flow field.
    for(int j=0;j<12;j++){
      float x=3.82f-j*.705f,z=.436f+.116f*sn(x*2.31f);
      float onset=.358f+.026f*j;
      float q=sat((t-onset)*2.097f),l=smooth(0,.486f,q);
      V origin{x,field(x,z)-.051f,z};
      float phase=24*t+j*1.094f;
      float v=q*1.012f;
      V core=centre(v);
      float d=rad(v)+.396f+.291f*sn(j*23.41f);
      V to=core+V(d*cs(phase),.14f,d*sn(phase));
      V p=mix(origin,to,l)+Y*(sn(l*PI)*(.31f+.48f*rnd(j)));
      Frame a=orient(p,l*(t*17+1.79f*j)+.184f*wind*sn(23*t+j),l*phase,l*5);
      box(a,{0,.335f,0},{.122f,.361f,.042f},cream,TIMBER);
      for(int k:{-1,1})beam(a,{k*.079f,.661f,0},{.001f,.797f,0},.052f,.043f,cream,TIMBER);
      for(float k:{.198f,.494f})r.oval({a({0,k,-.043f})},{.021f,.02f,.012f},timber,BOARD,6,4);
      if(j<11)for(float k:{.19f,.49f}){
        float release=smooth(.1f,.71f,q);
        float nx=x-.705f,nz=.436f+.116f*sn(nx*2.31f);
        float dh=origin.y-(field(nx,nz)-.051f),slope=atanf(dh/.705f);
        Frame rail=orient(a({-.351f,k-.5f*dh*(1-l),.062f}),l*(t*12+j)+.28f*release+slope*(1-l),release*3.18f,0);
        box(rail,{},{.365f+.21f*dh*dh,.047f,.032f},rgb(0xe4b987),TIMBER);
      }
    }
  }
  V color(Hit h){
    V c=h.c,p=h.p,n=h.n,v=h.view,u=h.u;
    V ref=reflect(-v,n);
    float light=sat(dot(n,r.sun))*h.shadow;
    float grazing=sq(1-sat(dot(n,v)));
    float sheen=sat(dot(ref,r.sun));
    float back=sat(dot(n,unit(V(.45f,.41f,.948f))));
    float foot=expf(-.348f*max(0.f,p.y-.35f)-.192f*max(0.f,p.z));
    V lit=V(.381f,.341f,.47f)+V(.92f,.71f,.48f)*light+V(.454f,.21f,.041f)*foot+V(.2f,.254f,.5f)*(back+glow);
    if(h.mat==LIT)return c*(.891f+.142f*n.y+.166f*light);
    if(h.mat==SCRIM){
      float k=fb(u.x*.448f+t*1.947f,u.y*.81f-.374f*t);
      V sky=mix(rgb(0xf59e73),rgb(0x24224b),smooth(-.62f,7.34f,u.y));
      sky=mix(sky,rgb(0x22214c),.5f*smooth(.356f,.67f,k));
      float smoke=expbell((u.x-6.66f)*.38f)*expbell((u.y-5.88f)*.47f);
      return sky*(.867f+.131f*n.x)+V(.47f,.37f,.205f)*smoke+V(.31f,.49f,.84f)*glow*(.38f+k);
    }
    V spec;
    if(h.mat==PLUSH||h.mat==FUNNEL){
      float f=h.mat==FUNNEL?1:0;
      float nap=sn(1131*u.x+1.8f*sn(u.y*9))*.046f+.919f+.066f*noise(631.f*u.x,738.f*u.y);
      float bar=power4(1-fabsf(sat(dot(n,v))));
      float tuft=sq(sat(dot(n,r.sun)*.5f+.5f));
      V shine=mix(V(.813f,.227f,.162f),V(.38f,.637f,.98f),f);
      c*=nap;
      c*=.623f+.498f*tuft;
      spec=shine*(.49f*grazing+.23f*bar+.26f*power4(sheen))*(.51f+.49f*h.shadow);
      if(f>.5f){
        float q=TAU*u.x;
        float braid=.811f+.185f*sn(11*q+11*u.y);
        spec+=V(.18f,.37f,.54f)*back+V(.028f,.052f,.077f);
        c*=braid*1.16f;
      }else if(u.z!=0){
        float b=.35f+.65f*sq(sn(19*TAU*u.x+.46f*u.y));
        spec+=V(.147f,.031f,.034f)*b*tuft;
        if(u.y<.037f)c*=1.18f;
      }
    }else if(h.mat==BRASS||h.mat==PEARL){
      float k=.69f+.25f*sn(ref.y*11.f+ref.x*6.3f)+.31f*expbell((ref.y-.391f)*16);
      c*=k;
      spec=(h.mat==PEARL?V(.79f,.92f,1):V(.98f,.56f,.151f))*(.49f*power4(sheen)+.42f*grazing+.42f*sq(sat(n.y)));
    }else if(h.mat==QUILT){
      float twill=.047f*sn(131*u.x+.6f*sn(7*u.y))+.052f*sn(127*u.y+.91f*sn(8*u.x));
      c*=.91f+twill+.13f*noise(51*u.x,46*u.y);
      float a=expbell((p.x-house.o.x)*.85f)*expbell((p.z-house.o.z)*1.073f);
      float b=expbell((p.x-mill.o.x)*1.4f)*expbell((p.z-mill.o.z)*1.45f);
      c*=1-.63f*(a/(1+sq(house.o.y-1))+b/(1+sq(mill.o.y-1)));
      float hole=smooth(.79f,.37f,sq((p.x+2.006f)*.864f)+sq((p.z-1.78f)*1.57f));
      c=mix(c,rgb(0x392124),hole*smooth(.692f,.795f,t));
      spec=V(.32f,.39f,.23f)*(.34f*grazing+.19f*power4(sheen));
    }else if(h.mat==SHINGLE){
      c*=.79f+.19f*sn(u.x*39+u.y*5)+.05f*sn(u.x*74);
    }else if(h.mat==BOARD||h.mat==TIMBER||h.mat==PLASTER){
      c*=.83f+.16f*noise(9*u.x+u.z*6,23*u.y)+.1f*noise(u.y*83,u.x*92);
      if(h.mat==TIMBER)spec=V(.19f,.184f,.132f)*power4(sheen);
    }else if(h.mat==CANVAS||h.mat==RIBBON){
      c*=.92f+.14f*noise(u.x*154,u.y*123);
      spec=V(.23f,.186f,.15f)*grazing;
    }
    V out=(c*lit+spec)*h.ao;
    float haze=smooth(2.32f,10.f,p.z);
    return mix(out,V(.21f,.189f,.34f),haze*.36f);
  }
  void shoot(){
    plan();
    float dolly=smooth(.1f,.657f,t)-.341f*expbell((t-.673f)*11);
    V eye={mix(.31f,-.76f,dolly)+.82f*travel,2.61f+.21f*sn(5*t),-9.46f+1.47f*dolly-.9f*travel};
    V aim={.092f*sn(t*8),3.41f-.3f*opening+.52f*travel+.175f*expbell((t-.673f)*11),.781f};
    r.setup(t,eye,aim,1.169f,V(-.754f,.902f,-.498f),V(0,3,1),17.88f);
    theatre();ground();farm();windmill();fence();cyclone();
    r.shade([&](Hit h){return color(h);},[&](V d){return rgb(0x281622);});
    r.lens(len(eye-aim),8.14f,5.5f);
    r.bloom(max(2,r.w/158),.777f,.31f);
    r.bloom(max(3,r.w/48),.667f,.31f);
    r.grain=.018f;
    r.print([&](V c,float x,float y){
      float vig=1-.57f*(sq(x-.5f)+sq(y-.473f));
      c=(c-V(.021f,.011f,.024f))*(1.185f*vig);
      auto curve=[](float v){return v<.74f?v:.74f+.26f*(1-expf(-3.845f*(v-.74f)));};
      return V(curve(c.x),curve(c.y),curve(c.z))+V(.013f,.011f,.023f);
    });
  }
};
