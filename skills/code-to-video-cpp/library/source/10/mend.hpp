// B. A drilled earthenware charger, couched silk ornament and a real closing stitch.
#pragma once
struct Mend {
  Studio &r; float t;
  static constexpr float radius=3.23f;
  static constexpr int holes=8;
  static constexpr float zs[holes]={-2.39f,-1.7f,-1.04f,-.34f,.33f,1.04f,1.71f,2.39f};
  enum{PORCELAIN=1,CHIP,INK,GOLD,STEEL,CLOTH,WOOD,SEAM,SILK,CORD,LEAF};
  float gap,pull,shock;
  Frame shell[2];
  V milk=rgb(0xffefd5),deep=rgb(0x113458),blue=rgb(0x15599a),sea=rgb(0x3796ad),ochre=rgb(0xd98322),gold=rgb(0xffbb36),rust=rgb(0xce3d28);
  static float crack(float z){
    float u=(z+radius)*(26/(2*radius));int i=(int)floorf(u);
    auto v=[](int k){return (rnd(k+249)-.5f)*.255f;};
    return (mix(v(i),v(i+1),fract(u))+.14f*sn(3.3f*z)+.097f*sn(1.38f*z))*smooth(radius,radius-.56f,fabsf(z));
  }
  static float height(float x,float z){
    float d=sqrtf(x*x+z*z);
    return .064f+.045f*d+.316f*smooth(1.94f,3.11f,d)+.018f*cs(38*d)*smooth(2.63f,3.03f,d);
  }
  V at(int side,float x,float z,float dy=0)const{return shell[side>0]({x,height(x,z)+dy,z});}
  float drilling(int side,int i)const{return crack(zs[i])+.367f*side;}
  static float bore(int i){return (i==0||i==holes-1)?.137f:.116f;}
  // A round reserve in the painted border leaves the two end pairs clear.
  float reserve(int side,float x,float z)const{
    int i=z<0?0:holes-1;
    return sq(x-drilling(side,i))+sq(z-zs[i]);
  }
  V hole(int side,int j,float dy=0)const{return at(side,drilling(side,j),zs[j],dy);}
  void position(){
    // The two ends do not meet together. Pull in the newly threaded rim
    // first, then use it as a pivot as the last loop takes up the slack.
    float nearPull=smooth(.682f,.852f,t),farPull=smooth(.728f,.921f,t);
    pull=.5f*(nearPull+farPull);
    float dt=max(0.f,t-.922f);
    shock=.029f*sn(131*dt)*expf(-38*dt);
    float a=(.88f+radius*sn(.053f))*(1-nearPull);
    float b=(.88f-radius*sn(.053f))*(1-farPull);
    gap=.5f*(a+b)+.013f+fabsf(shock);
    for(int side:{-1,1}){
      Frame f;
      float turn=side*(asinf((b-a)/(2*radius))+shock*.28f);
      f.o={side*gap,side*.024f*(1-nearPull)+shock,.066f*side*(1-nearPull)};
      f.x=rot(X,Y,turn);f.z=cross(f.x,Y);
      shell[side>0]=f;
    }
  }
  void porcelain(int side){
    // A chart for each side of the row of bores. Circumference and the bore
    // walls share sample positions, including the chipped edge of the glaze.
    vector<float> rows;
    for(int i=0;i<350;i++)rows.push_back(radius*sn(PI*(i/349.f-.5f)));
    for(int j=0;j<holes;j++)for(int i=0;i<=20;i++)rows.push_back(zs[j]+bore(j)*sn(PI*(i/20.f-.5f)));
    for(int i=0;i<=26;i++)rows.push_back(mix(-radius,radius,i/26.f));
    std::sort(rows.begin(),rows.end());
    struct Rail{float z,inside,outside,cut1,cut2;};
    vector<Rail> tracks;
    for(float z:rows){
      float x=crack(z),edge=side*sqrtf(max(0.f,radius*radius-z*z));
      float m=x+(edge-x)*min(1.f,.367f/(fabsf(edge-x)+1e-6f)),f=0;
      for(int j=0;j<holes;j++)if(fabsf(z-zs[j])<=bore(j)+.00001f){
        m=drilling(side,j);f=sqrtf(max(0.f,sq(bore(j))-sq(z-zs[j])));
      }
      tracks.push_back({z,x,edge,m-f*side,m+f*side});
    }
    for(int k=0;k<2;k++){
      r.grid(k?64:10,rows.size()-1,PORCELAIN,[&](float a,float v,int,int j){
        auto m=tracks[j];float x=mix(k?m.cut2:m.inside,k?m.outside:m.cut1,a);
        return Point{at(side,x,m.z),{},milk,{x,m.z,fabsf(x-m.inside)}};
      });
      r.grid(5,rows.size()-1,CHIP,[&](float a,float v,int,int j){
        auto m=tracks[j];float x=k?m.outside:m.inside;
        float d=(.5f-noise(28*m.z,a*13))*.029f*sn(PI*a);
        V p=at(side,x+d,m.z,-a*.145f);
        return Point{p,{},k?milk:rgb(0xb78255),{x,m.z,a}};
      });
    }
    for(int j=0;j<holes;j++){
      float x=drilling(side,j),z=zs[j],bore=Mend::bore(j);
      r.grid(40,5,CHIP,[&](float a,float v,int,int){
        float xx=x+bore*cs(TAU*a),zz=z+bore*sn(TAU*a);
        return Point{at(side,xx,zz,-v*.15f),{},rgb(0x522327),{xx,zz,v}};
      },true,true);
      // Recessed brass eyelets keep the bright thread off the cut edge.
      r.cord(40,8,[&](float a){return at(side,x+(bore+.016f)*cs(TAU*a),z+(bore+.016f)*sn(TAU*a),.008f);},(j==0||j==holes-1)?.024f:.018f,ochre,GOLD);
    }
    // A fine painted border follows the rim even when the two pieces rotate.
    for(float d:{2.09f,2.15f,2.49f,2.61f,3.063f,3.17f}){
      auto draw=[&](float a){
        float h=PI*(a-.5f);
        // Terminate each ring on the jag rather than the ideal diameter.
        for(int j=0;j<4;j++){
          float z=d*sn(h);
          float e=asinf(std::clamp(side*crack(z)/d,-.5f,.5f));
          h=PI*(a-.5f)-(2*a-1)*e;
        }
        return V(side*d*cs(h),.014f,d*sn(h));
      };
      int start=0;
      for(int i=0;i<=321;i++){
        V q=draw(i/320.f);
        if(i<321&&reserve(side,q.x,q.z)>sq(.329f))continue;
        if(i>start+1)r.cord(i-start-1,6,[&](float u){
          V p=draw((start+u*(i-start-1))/320.f);
          return at(side,p.x,p.z,p.y);
        },d>3?.026f:.014f,d>2.45f&&d<2.6f?ochre:deep,d>2.45f&&d<2.6f?GOLD:INK);
        start=i+1;
      }
    }
  }
  // Paths below are in plate coordinates. A continuous stroke is split at the
  // same fracture as the ceramic mesh. Each ply follows the bowl in depth.
  template<class F> void line(F f,V col,float width,float h,int seg=24,bool pointed=true){
    if(r.control)return;
    int sign=0,begin=0;
    for(int i=0;i<=seg+1;i++){
      V p=f(min(i/(float)seg,1.f));
      int side=p.x>crack(p.z)?1:-1;
      if(i>seg||p.x*p.x+p.z*p.z>6.14f)side=0;
      if(reserve(side,p.x,p.z)<sq(.308f))side=0;
      for(int k=1;k<holes-1;k++)if(sq(p.x-drilling(side,k))+sq(p.z-zs[k])<.024f)side=0;
      if(side!=sign){
        if(sign&&i-begin>=2){
          auto atT=[&](float a){return (begin+a*(i-1-begin))/seg;};
          r.cable(i-1-begin,5,[&](float a){
            V q=f(atT(a));
            return at(sign,q.x,q.z,h+q.y);
          },[&](float a){return width*(pointed?.18f+.82f*sqrtf(max(0.f,sn(PI*atT(a)))):1.f);},col,SILK);
        }
        sign=side;begin=i;
      }
    }
  }
  void leaf(V p,V q,V pull,float rad,V c1,V c2,float h,int count=12){
    V d=unit(q-p),s=cross(d,Y);
    for(int j=0;j<count;j++){
      float u=(j+.5f)/count,v=(u-.5f)*2;
      V c=mix(c1,c2,.12f*rnd(j*21+41)+.88f*u);
      line([&](float a){
        return mix(p,q,a)+(pull+s*(v*rad)+Y*(.029f*(1-v*v)))*sn(a*PI);
      },c,max(.009f,1.16f*rad/count),h,16);
    }
  }
  void bloom(float x,float z,float rad,int petals,float offset,bool pink){
    V p{x,0,z};
    for(int j=0;j<petals;j++){
      float a=offset+j*TAU/petals;
      V d{cs(a),0,sn(a)};
      leaf(p,p+d*(rad*(.89f+.17f*rnd(j))),d*.032f,rad*.264f,pink?rust:deep,pink?rgb(0xf09b68):sea,.066f,8);
    }
    int s=p.x>crack(p.z)?1:-1;
    if(!r.control)r.oval({at(s,x,z,.091f)},{rad*.18f,.059f,rad*.18f},gold,GOLD);
    if(pink&&!r.control)for(int j=0;j<6;j++){
      float a=TAU*j/6.f;
      r.oval({at(s,x+rad*.25f*cs(a),z+rad*.25f*sn(a),.108f)},{.018f,.014f,.018f},milk,SILK,7,5);
    }
  }
  void decoration(){
    // A flying swallow in long and short satin stitches. Its wings and the branch
    // are on different shards until the gold thread draws them together.
    V body{-.14f,0,.15f},wing{.05f,0,.23f};
    for(int j=0;j<10;j++){
      float k=j/9.f;
      V p=mix(body,V(.31f,0,.46f),k);
      V q{-1.24f+1.22f*k,0,1.23f+.88f*k-.12f*sn(k*PI)};
      leaf(p,q,V(-.22f,0,.18f),.109f,mix(deep,blue,k*.65f),mix(blue,sea,k),.048f+.006f*j,8);
    }
    for(int j=0;j<10;j++){
      float k=j/9.f;
      V p=mix(V(-.27f,0,.05f),V(.36f,0,.32f),k);
      V q{.52f+1.51f*k,0,-1.86f+.97f*k};
      leaf(p,q,V(.36f,0,-.065f),.12f,mix(deep,blue,k*.65f),mix(blue,sea,k),.053f+.006f*j,9);
    }
    leaf({-.19f,0,.074f},{-1.84f,0,-.57f},{-.26f,0,.13f},.135f,deep,sea,.08f,10);
    leaf({-.16f,0,.026f},{-1.18f,0,-1.61f},{-.08f,0,-.27f},.134f,deep,sea,.086f,10);
    leaf({-.75f,0,-.34f},{1.019f,0,.742f},{0,0,.066f},.336f,rgb(0x71bcc2),deep,.122f,23);
    leaf({.19f,0,.324f},{.97f,0,.675f},{.15f,0,-.072f},.121f,rust,rgb(0xe39742),.156f,10);
    leaf({.838f,0,.64f},{1.578f,0,1.f},{0,0,-.022f},.06f,deep,blue,.161f,8);
    if(!r.control){
      r.oval({at(1,.804f,.739f,.169f)},{.096f,.053f,.089f},milk,SILK,14,8);
      r.oval({at(1,.815f,.75f,.196f)},{.061f,.051f,.059f},rgb(0x122236),INK);
      r.oval({at(1,.839f,.775f,.237f)},{.018f,.013f,.019f},W,SILK,7,5);
    }
    auto sprig=[&](V p,V a,V b,V q){
      line([&](float t){return cubic(p,a,b,q,t);},deep,.034f,.041f,50,false);
      for(int j=0;j<9;j++){
        float t=.12f+.09f*j,s=j%2==1?-1:1;
        V p0=cubic(p,a,b,q,t),d=unit(cubic(p,a,b,q,t+.04f)-p0),perp=cross(d,Y)*s;
        leaf(p0,p0+d*.275f+perp*.22f,perp*.044f,.061f,deep,sea,.046f,5);
      }
    };
    sprig({-2.22f,0,-.55f},{-2.01f,0,1.17f},{-1.68f,0,.88f},{-.91f,0,2.01f});
    sprig({2.38f,0,-.39f},{1.70f,0,.3f},{1.875f,0,1.51f},{.32f,0,2.27f});
    sprig({-1.82f,0,-1.39f},{-1.26f,0,-2.19f},{-.61f,0,-1.66f},{-.06f,0,-2.28f});
    bloom(-1.586f,.89f,.42f,7,.47f,true);bloom(-1.944f,.28f,.31f,6,.1f,false);
    bloom(-.91f,1.83f,.23f,6,.37f,true);bloom(1.177f,1.527f,.33f,6,.47f,true);
    bloom(1.962f,.21f,.357f,7,-.21f,false);bloom(1.77f,-1.36f,.237f,7,.1f,true);
    bloom(-1.472f,-1.44f,.29f,6,.52f,true);bloom(-.71f,-1.92f,.282f,6,.1f,false);
  }
  template<class F> void floss(F path,float radius){
    r.cord(58,10,path,radius,ochre,SEAM,Z);
    
    for(int i=0;i<3;i++){
      float k=i*TAU/3;
      auto ply=[&](float a){
        V v=unit(path(min(1.f,a+.003f))-path(max(0.f,a-.003f)));
        V h=unit(cross(v,Z)),u=cross(v,h);
        return path(a)+(h*cs(a*59+k)+u*sn(a*59+k))*(radius*.84f);
      };
      r.cord(132,5,ply,radius*.32f,i==1?rgb(0xffdf69):gold,SEAM);
    }
  }
  void stitches(){
    for(int j=1;j<holes;j++){
      V a=hole(-1,j,.037f),b=hole(1,j,.037f);
      float slack=1-smooth(.596f+.018f*j,.755f+.023f*j,t);
      float high=.093f+slack*(.41f+.49f*rnd(j*106))+(j>1&&j<6?.132f:0);
      V m=Y*(high*1.34f)+Z*(.07f*(j%2==0?-1:1)+.16f*slack*sn(9*t+j*.63f));
      V wave=X*(.057f*slack*sn(14*t+j))+.038f*slack*Z;
      floss([&](float u){return cubic(a,a+m+wave,b+m-wave,b,u);},.045f);
      for(int side:{-1,1}){
        V q=hole(side,j,.045f);
        r.stick(q,q-Y*.27f,.041f,gold,SEAM);
      }
      V f=hole(1,j,-.22f),g=hole(-1,j-1,-.22f);
      floss([&](float u){return mix(f,g,u)-Y*(sn(u*PI)*(.35f*(1-pull)+.047f));},.03f);
    }
    V left=hole(-1,0,.048f),right=hole(1,0,.048f);
    float a=smooth(.166f,.489f,t),up=smooth(-.082f,.171f,t),down=smooth(.492f,.785f,t);
    const float L=1.68f;
    V tipdir=X*sn(PI*a)+Y*cs(PI*a);
    V cent=mix(left,right,a)+Y*(L*.5f+.184f+.698f*sn(PI*a)-1.982f*(1-up)-2.885f*down);
    V eye=cent-tipdir*(L*.5f),tip=cent+tipdir*(L*.5f);
    V across=cross(tipdir,Z);
    if(t<.772f){
      r.cable(32,16,[&](float u){return mix(eye,tip,.094f+.906f*u);},
              [&](float a){return .046f*(1-.97f*power4(a));},rgb(0xc6dddd),STEEL,Z);
      // Oval eye, with a narrow ferrule on the working end.
      r.cord(58,10,[&](float u){
        return eye+across*(.071f*cs(u*TAU))+tipdir*(.198f*sn(u*TAU));
      },.024f,rgb(0xdcb265),STEEL,Z);
      for(int i=0;i<3;i++){
        float h=.217f+i*.049f;
        r.cord(22,6,[&](float u){
          return eye+tipdir*h+(across*sn(TAU*u)+Z*cs(TAU*u))*.046f;
        },.009f,gold,GOLD);
      }
    }
    float emerging=smooth(.119f,.172f,t);
    V peg=eye-Z*.029f;
    if(t<.171f){
      V hook=hole(-1,0,-.884f);
      r.stick(peg,hook,.033f,gold,SEAM);
    }
    if(t>.106f){
      
      V end=peg; if(peg.y<right.y&&t>.44f)end=right;
      float slack=1-smooth(.618f,.809f,t);
      V rise=Y*(.124f+1.02f*slack)+Z*(.071f+.22f*slack);
      V qa=mix(left,end,.20f)+rise*emerging;
      V qb=mix(left,end,.77f)+rise*(.96f*smooth(.266f,.471f,t));
      float lift=smooth(.151f,.309f,t);
      qa=mix(left+Y*.213f,qa,lift);qb=mix(end-Y*.066f,qb,lift);
      floss([&](float u){return cubic(left,qa,qb,end,u);},.045f);
      if(t<.702f){
        r.cord(24,7,[&](float u){return cubic(peg,eye+Z*.14f,eye+Z*.16f-tipdir*.17f,eye-tipdir*.226f+Z*.11f,u);},.029f,gold,SEAM);
      }
      if(peg.y<right.y&&t>.44f){
        r.stick(right,t<.723f?eye:right-Y*.37f,.033f,gold,SEAM);
      }
    }
  }
  void table(){
    r.grid(156,140,CLOTH,[&](float u,float v,int,int){
      float x=(u-.5f)*32,z=(v-.5f)*26;
      float h=.081f*sn(.89f*x+z*.83f)+.094f*sn(1.77f*x-.61f*z)+.018f*sn(5*x+3*z);
      h+=smooth(6,13,z)*(11.1f+.92f*sn(1.7f*x+.62f*z)+.455f*sn(3.4f*x+.41f*z));
      h+=smooth(4.5f,8.f,fabsf(x))*.126f*sn(4*x+z);
      return Point{{x,-2.18f+h,z},{},rgb(0x422035),{x,z,h}};
    });
    // An open ring supports the two shards. The hole beneath the join leaves
    // room for the needle to drop all the way through.
    for(int side:{-1,1}){
      V p{side*2.09f,-.14f,-.031f};
      r.block({p},{.71f,.163f,1.76f},.151f,rgb(0x401c1e),WOOD,4);
      for(float j:{-.12f,-.054f})r.block({p+Y*j},{.74f,.025f,1.788f},.023f,rgb(0xbc6f37),WOOD,2);
      for(float a:{-.85f,.85f})r.block({p+Y*(-1.036f)+Z*a},{.53f,1.f,.55f},.17f,rgb(0x6d3430),WOOD,3);
    }
    auto spool=[&](V o,float h,float radius,V dye){
      for(int s:{-1,1}){
        V base=o+Y*(s*h*.49f);
        r.grid(72,6,WOOD,[&](float a,float v,int,int j){
          float sizes[]={.194f,.194f,.954f,1,.954f,.194f,.194f};
          float ys[]={-.063f,-.095f,-.095f,0,.095f,.095f,.069f};
          return Point{base+(X*cs(a*TAU)+Z*sn(a*TAU))*radius*sizes[j]+Y*ys[j],{},rgb(0xbb7a41),{a,v,0}};
        },true,true,true);
        r.cord(60,7,[&](float u){return base+(X*cs(u*TAU)+Z*sn(u*TAU))*radius*.74f+Y*.094f;},.021f,deep,INK);
      }
      r.grid(64,4,CORD,[&](float u,float v,int,int){
        return Point{o+(X*cs(u*TAU)+Z*sn(u*TAU))*(radius*.755f)+Y*((v-.5f)*h),{},dye,{u,v,0}};
      },true,true);
      for(int i=0;i<27;i++)r.cord(64,5,[&](float u){
        float a=u*TAU;return o+(X*cs(a)+Z*sn(a))*radius*.771f+Y*((i+u-13.5f)*h*.89f/27);
      },.037f,dye,CORD);
    };
    spool({-5.11f,-.95f,2.62f},2.14f,.768f,rust);
    spool({-5.6f,-1.11f,.756f},1.94f,.625f,sea);
    spool({4.98f,-1.06f,-1.936f},1.793f,.779f,gold);
    // Shears on the cloth to camera right.
    V mid{5.68f,-1.926f,1.679f};
    for(int i:{-1,1}){
      V d=unit(V(-.51f,0,-1)+V(.29f,0,-.16f)*i),side=cross(d,Y);
      Frame f{mid+Y*(.07f*i),side,Y,d};
      r.cord(64,10,[&](float a){return f({.378f*cs(TAU*a),0,-1.31f+.56f*sn(TAU*a)});},.076f,gold,GOLD);
      r.block({f({0,0,-.419f}),side,Y,d},{.081f,.052f,.51f},.042f,ochre,GOLD);
      r.grid(5,22,STEEL,[&](float a,float v,int,int){
        return Point{f({i*(a-.60f)*.31f*(1-.95f*v),.044f*sn(a*PI),v*1.98f}),{},rgb(0xcde0d2),{a,v,0}};
      });
    }
    r.oval({mid+Y*.151f},{.151f,.111f,.151f},gold,GOLD);
    r.cord(148,8,[&](float u){
      return cubic({4.35f,-1.68f,-2.14f},{1.48f,-1.94f,-4.6f},{8.81f,-1.55f,-3.64f},{6.25f,-2.f,-5.85f},u);
    },.049f,gold,SEAM);
  }
  V light(Hit h)const{
    V n=h.n,c=h.c,u=h.u,v=h.view,p=h.p,ref=reflect(-v,n);
    float d=sat(dot(n,r.sun)),lit=d*h.shadow,sky=.5f+.5f*n.y;
    float side=power4(1-dot(n,v));
    float cast=.78f+.22f*smooth(-.19f,.14f,sn(1.48f*p.x+.92f*p.z-1.18f*p.y+.31f*t));
    cast*=.62f+.38f*smooth(6.8f,2.1f,sqrtf(p.x*p.x+p.z*p.z));
    float fiber=noise(195.f*u.x,186.f*u.y);
    V spec;
    V illum=V(.41f,.397f,.492f)+V(.12f,.147f,.15f)*sky+V(.63f,.547f,.41f)*lit*cast;
    if(h.mat==PORCELAIN){
      float x=u.x,z=u.y,rad=sqrtf(x*x+z*z),phase=atan2f(z,x);
      float ring=rad+.006f*sn(23*phase)+.005f*sn(67*phase);
      if(ring>2.55f&&ring<3.11f){
        float a=phase*24;
        float q=(ring-2.828f)*5.02f;
        float k=fabsf(cs(a)+q*q-.47f);
        float f=.7f*sq(sn(a))+.31f*sn(q*6+.77f*cs(a));
        c=mix(deep,blue,f);
        c=mix(c,milk,smooth(.22f,.083f,k)*.93f);
        c=mix(c,sea,smooth(.72f,1.f,sn(a*2.13f+q*4)));
        if(fabsf(q)<.18f&&cs(a)<-.66f)c=ochre;
      }else if(ring>3.13f)c=deep;
      else if(ring>2.15f&&ring<2.49f){
        float delta=sn(42*phase);
        float q=fabsf(ring-2.322f-.096f*delta);
        c=mix(c,blue,smooth(.031f,.007f,q));
        if(fabsf(ring-2.33f)<.034f&&fabsf(cs(42*phase))<.51f)c=ochre;
      }
      if(fabsf(z)>2.04f&&fabsf(x)<1.f){
        float edge=reserve(x>crack(z)?1:-1,x,z);
        c=mix(milk,c,smooth(sq(.314f),sq(.333f),edge));
      }
      if(u.z<.022f+fiber*.017f)c=mix(rgb(0xaf855b),c,smooth(.004f,.041f,u.z));
      c*=.965f+.058f*fiber;
      spec=V(1,.94f,.8f)*(.068f+.29f*power4(1-fabsf(ref.x)))*smooth(.25f,.54f,ref.y);
    }else if(h.mat==CHIP){
      c*=.68f+.38f*fiber;
    }else if(h.mat==CLOTH){
      float x=u.x*1.76f,z=u.y*1.76f;
      float tx=fract((x+z)*.46f)-.5f,tz=fract((x-z)*.46f)-.5f;
      float a=atan2f(tz,tx),q=sqrtf(tx*tx+tz*tz);
      float lace=smooth(.071f,.018f,fabsf(q-.25f-.114f*cs(6*a)));
      float damask=lace+.61f*smooth(.057f,.011f,fabsf(q-.447f))+.61f*smooth(.069f,.014f,q);
      c=mix(rgb(0x3d102b),rgb(0x7b3947),.27f+damask*.57f);
      c*=.825f+.19f*fiber+.115f*cs(122.f*u.y+2*sn(117*u.x));
      if(p.z>6)c*=mix(.74f,1.13f,sq(cs(1.59f*p.x+.467f*p.z)));
      c*=1-.51f*expbell((p.x-4.92f)*1.54f)*expbell((p.z+1.98f)*1.57f)-.56f*expbell((p.x+5.28f)*1.26f)*expbell((p.z-1.8f)*.846f);
      c*=1-.6f*expbell((p.x-5.74f)*1.54f)*expbell((p.z-1.91f)*.94f);
      spec=V(.16f,.066f,.082f)*sq(1-sat(dot(n,v)));
    }else if(h.mat==INK){
      spec=V(.12f)*side;
    }else if(h.mat==SILK||h.mat==CORD){
      float split=sq(sn(u.x*20+u.y*36));
      c*=.88f+.13f*split+.08f*fiber;
      spec=V(.195f,.284f,.26f)*(.56f*side+.34f*power4(abs(dot(ref,Z)))+.52f*powf(sat(dot(ref,r.sun)),8.f));
    }else if(h.mat==GOLD||h.mat==SEAM||h.mat==STEEL){
      bool steel=h.mat==STEEL;
      float rib=expbell((ref.y-.27f)*5)+.83f*expbell((ref.y+.69f)*9);
      V sheen=mix(V(.22f,.097f,.11f),V(.93f,1,1),smooth(-.16f,.08f,ref.y));
      if(steel)c=c*mix(V(.279f,.363f,.487f),V(1,.921f,.81f),smooth(-.31f,.12f,ref.y))*.93f;
      else c=c*(.72f+.43f*sheen.x);
      spec=(steel?V(.83f,.89f,.98f):V(.71f,.57f,.19f))*(.48f*rib+.16f*side+.48f*sq(sat(dot(ref,r.sun))));
      if(steel){
        float pane=expbell((ref.x-.58f)*5.2f)+.73f*expbell((ref.x+.816f)*9.53f);
        spec+=V(.91f,.99f,1.07f)*pane+V(.33f,.38f,.49f)*expbell(ref.z*4.63f);
        spec+=V(1,.94f,.82f)*expbell((u.y-.75f+.43f*sn(18*t))*15)*expbell((ref.x-.2f)*3.1f);
      }
    }else if(h.mat==WOOD){
      c*=.78f+.145f*noise(p.y*25.f,p.x*3.f)+.13f*noise(p.x*4.f,p.z*45);
    }
    return c*illum*h.ao+spec*(.29f+.71f*h.shadow)*h.ao;
  }
  void shoot(){
    position();
    float crane=smooth(.424f,.914f,t);
    float swivel=smooth(.116f,.522f,t);
    V eye=mix(V(mix(-.81f,.88f,swivel),2.731f,-5.246f),V(1.65f,9.54f,-2.48f),crane);
    eye.x+=.61f*smooth(.27f,.491f,t)*(1-smooth(.51f,.74f,t));
    V target=mix(V(mix(-.547f,.58f,swivel),1.03f+.302f*sn(PI*swivel)+.18f*expbell((t-.432f)*10),-2.194f),V(0,.11f,0),crane);
    float f=mix(.885f-.045f*sn(PI*t),1.224f,crane)-.073f*expbell((t-.642f)*12);
    r.setup(t,eye,target,f,V(-.72f,.92f,.264f),V(0,0,-.71f),11.14f,V(0,.15f,1));
    table();porcelain(-1);porcelain(1);decoration();stitches();
    r.shade([&](Hit h){return light(h);},[&](V v){return rgb(0x381d28);});
    r.lens(len(eye-target),mix(6.2f,10.6f,crane),6.5f);
    r.bloom(max(3,r.w/116),.82f,.12f);
    r.grain=.019f;
    r.print([&](V c,float x,float y){
      c*=1-.69f*(sq(x-.5f)+sq(y-.5f));
      c=c*V(1.04f,1,.969f);
      auto curve=[](float v){return v<.784f?v:.784f+.216f*(1-expf(-4.62f*(v-.784f)));};
      return V(curve(c.x),curve(c.y),curve(c.z))+V(.014f,.012f,.025f);
    });
  }
};
