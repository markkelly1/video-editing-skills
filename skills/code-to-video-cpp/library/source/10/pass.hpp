// A. A separating zip is the centreline of a knitted mountain pass.
#pragma once
struct Pass{
  Studio&r; float t;
  float s,draw,origin,release;
  V eye,aim,scroll;
  enum {SNOW=1,TAPE,FROST,BRASS,RUBY,SATIN,CABLE,LIGHT,COPPER,WOOL};
  static float path(float z){return .6f*sn(.34f*z)+.1f*cs(.92f*z);}
  static float road(float z){return .078f*sn(.87f*z)+.085f*cs(.31f*z);}
  float split(float z) const{
    float q=z-s;
    float y=(q+sqrtf(.052f+q*q))*.5f;
    return ((3.86f+.20f*sn(.77f*z))*y/(8.4f+y)+.035f*sn(3*z+26*t)*smooth(.5f,2,q))*smooth(14.f,8.f,z);
  }
  V track(int side,float z,float u,float h=0)const{
    float g=split(z),x=.274f+g+u;
    float lift=smooth(.01f,.9f,g)*(.14f+.105f*sn(1.25f*z+4*t));
    return {path(z)+side*x,road(z)+h+lift*expf(-.65f*u),z};
  }
  float mountains(float u,float z,int side)const{
    float a=side*u+1.82f;
    float n1=fb(.52f*a+2.4f,.46f*z);
    float n2=fabsf(fb(.215f*a,.215f*z+16.3f)-.55f)*2;
    float h=.2f+2.6f*n2+1.45f*n1;
    float dome=sn(a*1.57f+.68f*z+n2*3)*.17f+sn(a*2.24f+z*1.36f+n2*4)*.09f;
    return smooth(.62f,2.5f,u)*(.32f+dome+.092f*cs(a*10+2.5f*sn(z*.8f+u)))+
      smooth(.88f,9,u)*(h*(.46f+.2f*sn(z*.75f+a*.52f)+.24f*cs(1.46f*a-.6f*z))+.23f*sn(3*a+z))+
      smooth(6,17,u)*h*1.8f;
  }
  void range(int side){
    // Keep the knit coordinates fixed in the moving cloth.
    float z0=-19,z1=31;
    r.grid(205,475,SNOW,[&](float a,float v,int,int){
      float u=.5f+21.f*(.28f*a+.72f*a*a),z=mix(z0,z1,v);
      float h=mountains(u,z,side);
      V p=track(side,z,u,h);
      p.y+=smooth(13.6f,23,z)*(1.8f+.83f*sn(.91f*p.x+.49f*z)+1.45f*fb(p.x,z));
      float cap=sat(.25f+1.35f*(noise(u*.85f,z*.9f)-.44f)+h*.066f);
      return Point{p,{},mix(rgb(0x295481),rgb(0xcdeefe),cap),{side*u,z,h}};
    });
    r.grid(28,353,TAPE,[&](float a,float v,int,int){
      float u=mix(-.09f,.86f,a),z=mix(z0,z1,v);
      float h=.028f+.028f*sn(a*PI)+.12f*expbell((u-.78f)*17)+.026f*sn(z*5.1f)*a;
      return Point{track(side,z,u,h),{},mix(rgb(0x122e49),rgb(0x24738c),smooth(.1f,.8f,u)),{side*u,z,0}};
    });
    for(float u:{.044f,.48f,.57f,.75f,.82f}){
      float radius=u<.1f?.066f:u<.7f?.017f:.045f;
      r.cord(256,9,[&](float a){return track(side,mix(z0,z1,a),u,u>.7f?.156f:.081f);},radius,u<.5f?rgb(0x102439):rgb(0xffe4b6),WOOL);
    }
    // Individual bound stitches and deliberately irregular plies in the edge cable.
    int lo=(int)floorf((s-8)/.172f),hi=82;
    for(int j=lo;j<hi;j++){
      float z=j*.172f;if(z>14)break;
      for(int k=0;k<2;k++)
        r.cord(3,5,[&](float a){
          return track(side,z+.021f*k+.129f*a,.37f+.284f*k+.016f*sn(a*PI),.051f+.048f*sn(a*PI));
        },.012f,rgb(k?0xd9fbff:0x87c2d1),WOOL);
      if(r.control)continue;
      for(int k=0;k<3;k++){
        float u0=.954f+.248f*k;
        r.cord(10,6,[&](float a){
          float z1=z+.23f*a+.037f*sn(a*TAU),u=u0+.102f*cs(a*PI)*((j&1)?1:-1);
          float y=.092f+.038f*cs(2*a*TAU)+.012f*k+mountains(u,z1,side);
          return track(side,z1,u,y);
        },.042f,k==0?rgb(0xc4e6f3):rgb(0x77a9cb),CABLE);
      }
    }
    int a0=floorf((s-8)/.31f);
    for(int j=a0;j<=44;j++){
      float z=(j+(side==1?.5f:0))*.31f;
      V p=track(side,z,.002f,.145f);
      V d=unit(track(side,z+.02f,0)-track(side,z-.02f,0));V x=unit(cross(Y,d));
      V y=cross(d,x);
      // Zip elements have a wider interlocking head, a relieved neck and two crimps.
      V brass=mix(rgb(0xcc672b),rgb(0xf6b457),.25f+.5f*rnd(31*j+side));
      r.block({p-x*(.124f*side),x,y,d},{.225f,.071f,.073f},.029f,brass,BRASS,1);
      r.block({p+x*(.059f*side),x,y,d},{.108f,.09f,.114f},.029f,brass,BRASS,1);
      r.block({p-x*(.269f*side),x,y,d},{.083f,.083f,.084f},.032f,brass,BRASS,1);
      r.block({p+x*(.123f*side)+y*.084f,x,y,d},{.018f,.014f,.082f},.01f,rgb(0xf4cc7d),BRASS,1);
    }
  }
  void heights(){
    for(int i=0;i<3;i++){
      r.grid(184,47,SNOW,[&](float u,float v,int,int){
        float x=mix(-46.f,46.f,u),z=mix(18.f,30.f,v)+11*i;
        float h=sq(fabsf(fb(x*.19f+i*4,z*.19f)-.41f)*1.9f)*9+
                2.8f*fb(x*.36f,z*.36f)+1.2f*cs(x*.75f+z*.32f);
        float y=.02f+(.92f*h+.55f*i+.55f*cs(x*2.7f+z))*smooth(0,.5f,v);
        return Point{{x,y,z},{},rgb(0x85aac7),{x,z,y}};
      });
    }
  }
  void lining(){
    r.grid(14,200,TAPE,[&](float u,float v,int,int){
      float z=mix(-25.f,26.f,v);
      return Point{{path(z)+(u-.5f)*10,road(z)-.687f+smooth(12,24,z)*.9f,z},{},rgb(0x131b34),{u,z,0}};
    });
    r.grid(158,420,SATIN,[&](float u,float v,int,int){
      float z=mix(-11.f,18.f,v),h=z-s;
      float a=(u-.5f)*2;
      float width=split(z)+.55f;
      float x=a*width;
      float swirl=z+12.f*t+.75f*sn(1.3f*x+z*.74f+4*t);
      float fold=2.2f*swirl+1.6f*cs(x*4+.85f*swirl);
      float flounce=.22f*sn(fold)+.114f*sn(fold*2.16f+1.68f*x)+.04f*sn(fold*4+3*x);
      float y=road(z)-.56f+smooth(0,1.5f,h)*(.43f+flounce+.21f*sn(x*4-.86f*swirl))*(1-power4(a));
      y+=.28f*smooth(.9f,2.8f,h)*sq(sn(a*TAU+swirl*1.23f))*(1-a*a);
      float burst=expbell((z+6*t-1.5f)*.6f)*smooth(.47f,.83f,t);
      y+=burst*sq(1-a*a)*(1.13f+.65f*sn(7*x+.3f*z)+.32f*cs(3.4f*x-z*2));
      y=mix(road(z)-.55f,y,smooth(13.f,9.7f,z)*smooth(.02f,1.5f,h));
      if(h<=0)y-=.18f;
      V p{path(z)+x,y,z};
      return Point{p,{},V(flounce,a,swirl),{x,swirl,h}};
    });
    for(int i=0;i<14;i++){
      float a=(i-6.5f)/7;
      r.cord(200,6,[&](float v){
        float z=mix(s+.46f,13.f,v),h=z-s,x=(a+sn(v*26+8*t+i)*.042f)*(split(z)+.31f);
        float y=road(z)+.17f-.7f*expf(-h)+sn(5*x+8*t+1.7f*z)*.11f+.13f*sn(3*z+19*t+i*1.32f)-a*a*.23f;
        y=mix(road(z)-.55f,y,smooth(12.7f,9.9f,z));
        return V(path(z)+x,y,z);
      },.009f,rgb(i%4?0xff9f24:0xffe385),LIGHT);
    }
  }
  void stop(){
    float z=14;
    Frame f{{path(z),road(z)+.16f,z}};
    r.block(f,{.486f,.158f,.36f},.072f,rgb(0xd68b42),BRASS,3);
    for(int i:{-1,0,1})r.stick(f({-.39f,.16f,.192f*i}),f({.39f,.16f,.192f*i}),.032f,rgb(0xa75527),BRASS);
    r.grid(48,92,SNOW,[&](float u,float v,int,int){
      float z=14.26f+v*18,x=path(z)+(u-.5f)*4;
      float h=.18f+smooth(14.26f,23.f,z)*(.55f+1.8f*sn(.91f*x+.49f*z)+2.45f*fb(x,z));
      return Point{{x,road(z)+h,z},{},rgb(0x87b0cf),{x,z,h}};
    });
  }
  void pull(){
    V o=track(1,s,-.274f-split(s),.356f);V z=unit(V(path(s+.5f)-path(s-.5f),road(s+.5f)-road(s-.5f),1)),x=unit(cross(Y,z)),y=cross(z,x);
    Frame f{o,x,y,z};scroll=o;
    V brass=rgb(0xe59b4c),gold=rgb(0xffcc69),red=rgb(0xc22013);
    // Cast slider with a flared leading shoulder, inset face and perimeter bead.
    for(int layer=0;layer<2;layer++){
      float sy=layer?-.28f:0;
      r.grid(72,9,BRASS,[&](float a,float b,int,int j){
        float angle=a*TAU,c=cs(angle),d=sn(angle);
        float dz=copysignf(powf(fabsf(d),.64f),d),dx=copysignf(powf(fabsf(c),.64f),c);
        float xr=.59f+.265f*smooth(-1,.96f,dz);
        const float scales[]={0,.91f,.968f,1,1,.967f,.94f,.899f,.84f,.0001f};
        const float ys[]={-.064f,-.064f,-.05f,-.012f,.073f,.114f,.126f,.126f,.092f,.092f};
        float e=scales[j];
        return Point{f({dx*xr*e,sy+ys[j],dz*.81f*e}),{},j==7?gold:brass,{a,b,0}};
      },true,true);
    }
    for(int i:{-1,1}){
      r.cord(36,10,[&](float a){float h=2*a-1;return f({i*(.41f+.225f*smooth(-1,1,h)),.129f,h*.59f});},.023f,gold,BRASS);
    }
    r.block({f({0,.192f,.09f}),x,y,z},{.158f,.115f,.496f},.086f,brass,BRASS,4);
    // Pull tab is pivoted, with edge-on rotation when the slider catches.
    float th=.205f+.59f*smooth(.026f,.128f,t)-.49f*smooth(.194f,.362f,t)+.065f*sn(t*17)+.025f*sn(t*47);
    float yaw=.22f*sn(t*10+.4f)-.14f;
    V w=unit(-z*cs(th)+y*sn(th)+x*yaw),u=unit(cross(w,y)),v=cross(u,w);
    V p=f({0,.237f,-.274f});Frame g{p,u,v,w};
    r.block({p,x,y,z},{.288f,.067f,.066f},.052f,gold,BRASS,3);
    for(int j:{-1,1}){
      r.oval({p+u*(.244f*j),u,v,w},{.108f,.118f,.139f},gold,BRASS);
    }
    // Continuous radiused metal surround with a real through-hole.
    r.grid(104,10,BRASS,[&](float a,float b,int,int j){
      float an=a*TAU,da=cs(an),db=sn(an);
      float h=copysignf(powf(fabsf(db),.43f),db),k=copysignf(powf(fabsf(da),.43f),da);
      float wid=.353f+.092f*h;
      float outer[]={.18f,.012f,0,.015f,.18f,.74f,.96f,1,.97f,.78f,.18f};
      float rim[]={-.06f,-.042f,-.008f,.039f,.066f,.066f,.048f,0,-.038f,-.06f,-.06f};
      float l=outer[j];
      return Point{g({k*(wid-l*.132f),rim[j],.806f+h*(.855f-.19f*l)}),{},j>=4&&j<=5?gold:brass,{a,b,1}};
    },true,true,true);
    r.block({g({0,0,.53f}),u,v,w},{.296f,.061f,.20f},.035f,rgb(0xb65423),COPPER,3);
    for(int i:{-1,0,1})r.stick(g({-.254f,.064f,.54f+.084f*i}),g({.254f,.064f,.54f+.084f*i}),.019f,gold,BRASS);
    // The red braided pull passes through the outer end, around the rim, and out of frame.
    for(int j:{-1,1}){
      auto cable=[&](float a){
        if(a<.23f){
          float q=(a/.23f)*PI;
          return g({j*.118f,-.15f*cs(q),1.56f-.219f*sn(q)});
        }
        float h=(a-.23f)/.77f;
        return g({j*(.118f+.046f*sn(8*h+23*t))+.12f*sn(h*7+7*t)*h,.15f+.14f*sn(4*h)*h-.64f*h*h*smooth(.23f,.53f,t),1.56f+8*h});
      };
      r.cord(96,12,cable,.076f,red,RUBY);
      for(int n=0;n<3;n++){
        r.cord(170,5,[&](float a){float h=108*a+n*TAU/3;return cable(a)+(u*cs(h)+v*sn(h))*.07f;},.014f,n==1?rgb(0xf5b059):rgb(0xea3b13),WOOL);
      }
    }
  }
  V env(V d){
    V sky=mix(rgb(0xf6ccab),rgb(0x25649e),smooth(-.08f,.46f,d.y));
    float v=max(.1f,d.y+.085f),tex=fb(d.x*2/v,d.z*.9f/v);
    sky=mix(sky,rgb(0xffe6cd),smooth(.47f,.73f,tex)*.78f*smooth(-.1f,.1f,d.y));
    return sky+V(1,.68f,.37f)*(.29f*powf(sat(dot(d,r.sun)),7));
  }
  V color(Hit a){
    V p=a.p,n=a.n,v=a.view,c=a.c,re=reflect(-v,n),u=a.u;
    float day=sat(dot(n,r.sun)),fres=power4(1-sat(dot(v,n))),lit=day*a.shadow;
    float g=split(p.z);
    float d=fabsf(p.x-path(p.z));
    float red=smooth(.02f,1.14f,g)*bell(1.9f*max(0.f,d-g))*bell(p.y*.86f);
    float glitter=dot(re,r.sun);
    V warm=V(1,.24f,.034f)*red, l=V(1,.897f,.74f);
    if(a.mat==SATIN){
      float f=.5f+.36f*sn(2.8f*u.y+u.x*.81f)+.14f*cs(4.f*u.x-.67f*u.y);
      float q=.5f+.5f*sn(1.64f*u.y+3.4f*u.x+.76f*sn(3*u.y-.65f*u.x));
      float strip=.6f+.4f*sn(91.f*u.x+2*sn(u.y*6));
      V lining=mix(V(.46f,.019f,.015f),V(1.2f,.145f,.017f),sat(f+.15f*strip));
      lining+=V(.75f,.53f,.09f)*(sq(q)*(.58f+.42f*strip));
      lining+=V(.78f,.58f,.24f)*power4(1-fabsf(dot(n,v)));
      lining+=V(.87f,.51f,.35f)*powf(1-fabsf(dot(re,X)),5)*.55f;
      c=lining*(.84f+.16f*lit)*(.69f+.31f*a.ao);
    }else if(a.mat==BRASS||a.mat==COPPER){
      float band=smooth(-.06f,.11f,re.y);
      float stripe=expbell((re.y-.52f)*7.5f)+.39f*expbell((re.y+.34f)*13);
      V reflection=mix(V(.34f,.139f,.066f),V(1.16f,1.03f,.9f),band)+V(.875f)*stripe;
      reflection*=.77f+.23f*cs(4*re.x+1.9f*re.z);
      c=c*(.2f+reflection.x*(.39f+.54f*a.shadow))*(.45f+.55f*a.ao);
      c+=V(.31f,.22f,.15f)*stripe*(.51f+.49f*a.shadow)+V(1,.86f,.72f)*powf(sat(glitter),85)*1.6f*a.shadow;
      c+=warm*.48f+fres*V(.24f,.21f,.18f);
    }else if(a.mat==LIGHT){
      c=c*1.39f+V(.19f,.06f,.032f);
    }else{
      float stitch=1;
      if(a.mat==SNOW){
        if(!r.control){
          // Stocking stitch. Each V-shaped loop rises out of the two previous loops.
          float x=u.x*7.2f,z=u.y*6;
          float h=fract(x)-.5f;
          float row=fract(z-.99f*fabsf(h));
          float yarn=sn(row*PI)*(1-.23f*cs(h*TAU));
          float fade=smooth(27.f,5.f,a.depth);
          stitch=mix(1.f,.695f+.405f*yarn+.077f*sn(13*x+4*z),fade);
          n=unit(n+V(.125f*cs(h*TAU),0,.195f*cs(row*TAU))*fade);
          lit=sat(dot(n,r.sun))*a.shadow;
        }
        c=mix(c,rgb(0xd8f0f8),smooth(.41f,.84f,n.y)*.44f);
      }else if(a.mat==TAPE){
        float twill=.5f+.5f*cs(102*u.x+94*u.y);
        stitch=.825f+.24f*twill;
      }else{
        float thread=.5f+.5f*sn(31*u.x+u.y*22);
        stitch=.91f+.13f*thread;
      }
      V col=V(.42f,.58f,.77f)*(.74f+.26f*n.y)+l*lit*.68f;
      c=c*col*stitch*a.ao+warm*(.58f+.36f*max(0.f,-n.y))*a.ao;
      c+=V(.145f,.225f,.28f)*fres*(.4f+.6f*a.shadow);
      if(a.mat==CABLE||a.mat==WOOL)c+=l*powf(sat(glitter),12)*.22f*a.shadow;
    }
    float fog=smooth(6,42,a.depth);
    c=mix(c,rgb(0xc1d1dc),.92f*fog);
    return c;
  }
  void shoot(){
    draw=.18f*t+.82f*t*t;
    float snag=.19f*expbell((t-.101f)*29);
    s=9.39f-18.79f*draw+snag;
    float rise=smooth(.06f,.87f,t),exit=smooth(.65f,1,t);
    eye=V(path(s)+mix(2.83f,-4.84f,rise),mix(1.86f,5.85f,rise),s-mix(4.25f,6.6f,rise)+6.89f*exit);
    // Let the first curl of orange appear beside the tab before crossing the seam.
    eye+=V(1.14f,0,.681f)*(1-smooth(.23f,.57f,t));
    aim=V(path(s)*.75f+.33f*exit,.49f+.23f*cs(t*TAU),s+.46f+rise*2.14f+exit*6.6f);
    r.setup(t,eye,aim,.92f+.085f*cs(t*PI),V(-.64f,.67f,.41f),{0,0,5.6f},29.5f);
    heights();range(-1);range(1);lining();stop();pull();
    r.shade([&](Hit f){return color(f);},[&](V d){return env(d);});
    r.lens(len(eye-aim)-.33f,4.1f,7);
    r.bloom(max(2,r.w/164),.86f,.23f);r.bloom(max(4,r.w/49),.75f,.115f);
    r.print([&](V c,float x,float y){
      float fall=1-.44f*(sq(x-.5f)+sq(y-.5f));
      auto curve=[](float v){return v>.81f?.81f+.19f*(1-expf(-5.263f*(v-.81f))):v;};
      c=(c-V(.034f))*(1.078f*fall);
      return V(curve(c.x),curve(c.y),curve(c.z));
    });
  }
};
