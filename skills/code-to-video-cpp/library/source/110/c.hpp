#pragma once
namespace feel {
enum {CRYSTAL=29,SHALE,BEDROCK,EMERALD,BODY,MAST,OPTIC,COAL,LAMPGLASS};
constexpr float pitch=.17f,run=6*pitch,rise=.298f;
constexpr int never=10000;
bool intact(int step,int row){return row>=0&&row<17&&(step!=1||row<=5);}
float search(int step){
   for(int i=0;i<8;i++)for(int j:{-1,1}){
      int m=8+i*j;
      if(intact(step,m)&&intact(step,m-2)&&intact(step,m+2))return (m-8)*pitch;
   }
   return 0;
}
struct Cell {
 int step,u,v,when;V p;
 bool solid;
 Cell(int k,int i,int j):step(k),u(i),v(j),when(never),p{run*k+(i-2.5f)*pitch,k*rise,(j-8)*pitch},solid(intact(k,j)){}
};
struct Touch {V p;bool press,empty;float spread;};
Touch cane(float f,int tine){
  // Earlier steps are sampled by the very same whisker stroke as the first visible one.
  if(f<0){
    int k=int(floorf(f/24));
    return {{run*k+mix(-.341f,.341f,s(k*24,k*24+16,f)),k*rise,tine*.51f},f-k*24<18,false,1};
  }
  float lift=s(16,29,f)-s(34,42,f);
  const float lostRange=!intact(1,8)?1.f:0.f;
  float drop=lostRange*(s(41,51,f)-s(57,67,f));
  float recover=s(60,70,f)-s(65,71,f);
  float next=s(87,104,f)-s(105,113,f);
  float close=s(18,32,f)-s(61,70,f);
  float widen=s(87,104,f);
  float z=search(1)*(s(59,73,f)-s(90,110,f))-.128f*s(94,115,f);
  float fan=.51f-.17f*s(58,72,f)+.17f*widen;
  float x=mix(-.34f,.34f,s(0,16,f))+.573f*s(18,39,f)-.23f*s(59,71,f)+.678f*s(71,86,f)+.338f*s(88,111,f)+.682f*s(112,133,f);
  float y=rise*(s(17,32,f)+widen)+.512f*lift-1.403f*drop+.543f*recover+.412f*next+.27f*s(134,143,f);
  bool lost=lostRange>0&&f>=41&&f<=61;
  if(tine!=0)y+=close*(.312f+1.403f*drop);
  z+=tine*fan*(1-.713f*close);
  return {{x,y,z},f<=16||(f>=71&&f<=87)||(f>=113&&f<=134),lost&&tine==0,1-close};
}
struct Field{
 vector<Cell> cells;V pair,trail;
 Field(){
   for(int k=-5;k<=5;k++)for(int i=0;i<6;i++)for(int j=0;j<17;j++)cells.emplace_back(k,i,j);
   for(int f=-96;f<=143;f++)for(int w=-1;w<=1;w++){
      auto probe=cane(f,w);
      if(!probe.press)continue;
      for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
         V q=probe.p+V{i*pitch,0,j*pitch};
         auto* c=at(q);
         if(c&&c->solid&&abs(q.y-c->p.y)<.035f)c->when=min(c->when,f);
      }
   }
   // Search only the sampled top. Two separate feet must fit with a stable stance.
   float best=1e6f;
   for(auto& a:cells)for(auto& b:cells){
     if(a.step!=1||b.step!=1||a.when>75||b.when>75)continue;
     if(a.p.z+.65f>b.p.z)continue;
     float cost=sq(a.p.x-run)+sq(b.p.x-run)+sq(a.p.z+.51f)+sq(b.p.z-.51f);
     if(cost<best){best=cost;pair=a.p;trail=b.p;}
   }
 }
 Cell*at(V p){
   int step=int(floorf(p.x/run+.5f));
   int i=int(floorf((p.x-step*run)/pitch+3)),j=int(roundf(p.z/pitch))+8;
   if(step< -5||step>5||i<0||i>5||j<0||j>=17)return nullptr;
   return &cells[(step+5)*6*17+i*17+j];
 }
};
struct Stepper{
 Stage&A;const Field &map;
 float f,early,late,over,fall,scare,peek,weight,bend;
 V body;M rotation;
 V amber=rgb(0xe59838),bronze=rgb(0xbd7945),brass=rgb(0xe1ae64),coal=rgb(0x182735),iron=rgb(0x657c85),ivory=rgb(0xffdf9c),ruby=rgb(0x9b291d);
 Stepper(Stage&a,const Field& m):A(a),map(m),f(a.frame){
   early=s(0,38,f);late=s(74,121,f);over=s(115,143,f);
   fall=s(39,52,f)-s(55,67,f);scare=s(46,53,f)-s(58,72,f);
   peek=s(22,51,f)-s(58,93,f);weight=s(65,112,f);
   bend=s(52,81,f)-s(89,134,f);
   float shake=pulse(44,48,56,65,f)*sin((f-48)*1.084f);
   float sway=early+late;
   body={-2.04f+run*sway+.314f*over-.097f*scare,1.078f+rise*(-2+sway)+.088f*over+.11f*scare-.033f*peek-.065f*sq(sinf(tau*sway))+.019f*shake,
         -.479f*weight-.056f*sinf(tau*sway)+.026f*shake};
   rotation=ry(.522f*bend+.106f*weight-.196f*over)*rz(.148f-.281f*peek+.103f*over+.139f*scare+.032f*shake)*rx(.073f*sin(tau*sway)+.139f*bend);
 }
 V mount(V p){return body+rotation*p;}
 V toe(int row,int side){
   V start{(row-2)*run,(row-2)*rise,side*.51f};
   V mid=start+V{run,rise,0};
   V end=mid+V{run,rise,-.34f-.17f*side};
   if(row==1)end=side==1?map.trail:map.pair;
   bool leading=((row==0)^(side<0));
   float t0=leading?2:18,t1=leading?76:97;
   if(row==-1&&!leading){t0=14;t1=87;}
   float progress=s(t0,t0+18,f),step=s(t1,t1+21,f);
   V p=mix(mix(start,mid,progress),end,step);
   float hop=sin(pi*progress)+sin(pi*step);
   p+=V{.046f,.343f,.098f*side}*hop;
   if(row==1&&side==1)p+=Z*.134f*sin(pi*step);
   return p;
 }
 void tactile(){
   if(control){
      for(int j=-5;j<=5;j++){
        V p{j*run,j*rise-.293f,j==1?-.935f:0.f};
        V w{run-.015f,.586f,j==1?1.02f:2.89f};
        A.block(BEDROCK,p,w,rgb(0x899781),.032f);
        A.block(BEDROCK,p-Y*1.63f,w*V{.91f,5.4f,.91f},rgb(0x435657),.036f);
        for(int i=0;i<3;i++)A.block(METAL,p+V{-.403f+.052f*i,.293f,0},{.019f,.009f,w.z-.123f},brass,.004f);
      }
      return;
   }
   for(auto& c:map.cells){
      if(c.when>f)continue;
      float age=f-c.when,energy=expf(-age*.08f);
      float a=.085f;
      V p=c.p;
      float pressure=0;
      for(int i:{-1,0,1})for(int j:{-1,1}){
        V p=toe(i,j);pressure+=expf(-len2((p-c.p)*V{3.12f,8.11f,3.12f}));
      }
      V tone=V{31,119,121}+V{19,49,53}*rnd(c.step*141+c.u*17+c.v)+V{147,175,121}*energy+V{118,116,29}*pressure;
      auto corner=[&](float i,float j){return p+V{i*a,.015f*noise2((p.x+i*a)*4,(p.z+j*a)*5),j*a};};
      A.grid(CRYSTAL,1,1,[&](float u,float v){
        return Vertex{corner(u*2-1,v*2-1),tone,V{u,v,energy}};
      },false,false,1);
      for(int sign:{-1,1})for(int axis:{0,1}){
        int u=c.u+(!axis?sign:0),v=c.v+(axis?sign:0);
        if(u>=0&&u<6&&v>=0&&v<17&&map.cells[(c.step+5)*102+u*17+v].when<=f)continue;
        A.grid(EMERALD,1,2,[&](float t,float depth){
           V top=axis?corner(t*2-1,sign):corner(sign,t*2-1);
           float longEdge=.229f+.25f*noise2(top.x*2,top.z*3);
           return Vertex{top-Y*(depth*(.101f+longEdge)),tone,V{t,depth,energy}};
        },false,false,1);
      }
   }
 }
 void pivot(V p,V axis,float r,V paint){
    M T=orient(axis);axis=T.z;
    A.disc(METAL,p-axis*r*.741f,axis,r,r*1.482f,bronze,22,.018f);
    for(int i:{-1,1}){
      V base=p+axis*r*.705f*i;
      A.disc(BODY,base,axis*i,r*.798f,r*.223f,paint,23,.017f);
      A.disc(STEEL,base+axis*r*.206f*i,axis*i,r*.419f,r*.178f,iron,8);
      A.ring(GOLD,base+axis*r*.219f*i,T,.685f*r,.067f*r,brass,24,6);
    }
 }
 void leg(int i,int side){
    V foot=toe(i,side);
    V hip=mount({i*.559f-(i==1?.092f:0.f),-.117f,side*(i==1?.429f:.367f)});
    V ankle=foot+Y*.104f;
    V out=norm(rotation*V{i*(i==1?.354f:.687f),.024f,side*1.f});
    V rod=ankle-hip,d=norm(rod);
    V elbow=norm(out-d*dot(d,out));
    float u=.753f,v=.768f;
    float rise=(u*u-v*v+len2(rod))/(2*len(rod));
    V knee=hip+d*rise+elbow*sqrtf(max(0.f,u*u-rise*rise));
    V axis=norm(cross(rod,knee-hip));
    pivot(hip,axis,.115f,amber);
    pivot(knee,axis,.104f,ruby);
    pivot(ankle,axis,.082f,amber);
    for(int j:{-1,1}){
       V a=hip+axis*.051f*j,b=knee+axis*.051f*j;
       A.bar(GOLD,a,b,.032f,brass,10);
       V s=ankle+axis*.039f*j,t=knee+axis*.039f*j;
       A.bar(STEEL,s,t,.023f,iron,8);
       A.bar(GOLD,s,mix(s,t,.36f),.041f,brass,12);
    }
    A.loft(BODY,12,14,[&](float t){
      float w=powf(max(.001f,sinf(pi*t)),.49f);
      return Vertex{mix(hip,knee,t)+elbow*(.033f*w),amber,V{.073f*w,.107f*w}};
    },elbow);
    A.loft(BODY,11,14,[&](float t){
      float w=s(.19f,.92f,t);
      return Vertex{mix(ankle,knee,t)+elbow*.041f,coal,V{.054f+.026f*w,.049f+.036f*w}};
    },elbow);
    for(int j=0;j<5;j++)A.ring(GOLD,mix(ankle,knee,.554f+.043f*j)+elbow*.041f,orient(knee-ankle),.082f,.008f,brass,16,6);
    A.ell(COAL,foot+Y*.036f,{.146f,.057f,.119f},coal,{},16);
    A.ring(BRIGHT,foot+Y*.039f,orient(Y),.102f,.012f,V{133,255,217},22,6);
    for(int j:{-1,1})A.ell(GOLD,foot+V{.103f,.041f,.058f*j},{.071f,.039f,.032f},brass,ry(-j*.189f),14);
 }
 float falling()const{return !intact(1,8)?s(41,51,f)-s(57,67,f):0;}
 void wand(){
    auto probe=cane(f,0);
    V q=probe.p,root=mount({.578f,-.225f,-.213f});
    V tip=q+Y*.165f;
    V top=q+Y*(.653f+1.402f*falling());
    V elbow=mix(root,top,.535f)-Y*(.197f-.106f*fall+.126f*bend)-Z*(.081f+.172f*bend);
    V axle=norm(cross(Y,top-root));
    pivot(root,axle,.109f,amber);pivot(elbow,axle,.086f,coal);
    for(int i:{-1,1}){
       A.bar(GOLD,root+axle*.043f*i,elbow+axle*.043f*i,.028f,brass);
       A.bar(METAL,elbow+axle*.034f*i,top+axle*.034f*i,.022f,iron);
    }
    A.tube(COAL,34,8,[&](float t){return bez(root-Y*.074f,elbow-Y*.275f,top-Y*.033f,t);},coal,.013f);
    A.disc(BODY,top-Y*.105f,Y,.083f,.139f,amber,22);
    A.ring(GOLD,top+Y*.022f,orient(Y),.082f,.013f,brass,22,6);
    A.disc(METAL,tip,Y,.023f,len(tip-top),iron,16);
    V beacon=probe.empty?V{452,51,14}:V{151,408,318};
    A.tube(GOLD,154,6,[&](float t){
      float angle=tau*12*t;
      return mix(tip+Y*.012f,top-Y*.082f,t)+V{.041f*cosf(angle),0,.041f*sinf(angle)};
    },brass,.009f);
    for(int k:{-1,0,1}){
       auto t=cane(f,k);
       V p=t.p;
       if(k){
         V base=top-Y*.203f;
         V lower=p+Y*.124f;
         V j=mix(base,lower,.52f)+Y*(.119f*t.spread)+X*.066f;
         A.bar(METAL,base,j,.017f,iron);
         A.bar(GOLD,j,lower,.019f,brass);
         A.ell(BODY,j,gray(.052f),ruby,{},12);
       }
       float size=k?t.spread:1;
       V ink=k?V{62,213,157}:beacon;
       A.disc(GOLD,p+Y*.043f,Y,.051f+.039f*size,.112f,brass,22,.023f);
       A.ell(BRIGHT,p+Y*.046f,V{.083f,.048f,.083f}*(.69f+.31f*size),ink,{},16);
       A.ring(BRIGHT,p+Y*.109f,orient(Y),.053f+.037f*size,.012f,ink,16,6);
       for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++)if((i||j)&&size>.01f){
         V toe=p+V{i*pitch,.016f,j*pitch}*size;
         A.tube(METAL,7,5,[&](float t){return bez(p+Y*.06f,mix(p,toe,.74f)+Y*.083f,toe,t);},brass,.011f*size);
         A.ell(BRIGHT,toe,gray(.018f*size),ink,{},7);
       }
    }
 }

 void shell(){
   V mid=mount({-.104f,0,0});
   A.ell(BODY,mid,{.823f,.437f,.528f},coal,rotation,46);
   for(int side:{-1,1}){
      V axis=rotation*Z*side;
      V p=mount({-.219f,.022f,.437f*side});
      A.disc(GOLD,p,axis,.238f,.125f,bronze,36,.034f);
      A.disc(BODY,p+axis*.118f,axis,.205f,.017f,coal,34);
      for(int j=0;j<5;j++){
        M R=rotation*rz(.197f+tau*j/5-f*.117f);
        A.block(GOLD,p+axis*.153f+R*X*.081f,{.152f,.03f,.045f},brass,.013f,R);
      }
      A.ring(GOLD,p+axis*.184f,orient(axis),.176f,.023f,brass,32);
      A.disc(BODY,p+axis*.172f,axis,.06f,.031f,ruby,15);
   }
   // Overlapping carapace plates, with raised brass seams and recessed vent slots.
   for(int k=0;k<5;k++){
      float x0=-.924f+.238f*k;
      auto point=[&](float u,float v){
         float x=x0+.301f*u-.055f*sinf(pi*v);
         float angle=(v-.5f)*pi*.98f;
         float r=sqrtf(max(.005f,1-sq((x+.123f)/.944f)))+.057f*(1-u);
         return mount({x,.049f+.523f*r*cosf(angle),.535f*r*sinf(angle)});
      };
      A.grid(BODY,17,38,[&](float u,float v){
         V c=(k==0||k==4)?ruby:amber;
         if(k==3)c=rgb(0xe48533);
         return Vertex{point(u,v),c,V{x0+.28f*u,v,k*.1f}};
      });
      A.tube(GOLD,51,7,[&](float t){return point(0,t);},brass,.016f);
      for(float v:{.123f,.88f})A.ell(GOLD,point(.21f,v),gray(.026f),brass,{},10);
      if(k==1||k==2)for(int j=0;j<5;j++)for(int i:{-1,1}){
         float v0=.5f+i*(.094f+j*.043f);
         A.tube(COAL,7,6,[&](float u){return point(.214f+.422f*u,v0+.016f*i*u);},coal,.012f);
      }
   }
   V torch=mount({-.863f,.068f,0});
   A.disc(METAL,torch,rotation*(-X),.176f,.139f,bronze,30);
   A.ell(BRIGHT,torch-rotation*X*.137f,{.073f,.125f,.125f},V{314,68,24},rotation,22);
   // An aperture peers down the cane. Its bellows and brows follow the moving head.
   M gaze=rotation*ry(-.555f+.163f*bend-.238f*scare)*rz(-.134f-.196f*peek+.16f*scare);
   V neck=mount({.398f,.16f,0}),eye=neck+gaze*X*(.324f+.12f*peek);
   for(int j=0;j<8;j++)A.ring(METAL,mix(neck,eye,j/7.f),orient(gaze.x),.256f,.038f,j%2?bronze:iron,42);
   A.ell(BODY,eye,{.367f,.383f,.432f},amber,gaze,36);
   V center=eye+gaze*X*.186f;
   A.disc(BODY,center,gaze.x,.366f,.197f,coal,46,.053f);
   for(int i=0;i<4;i++)A.ring(GOLD,center+gaze.x*(.061f*i),orient(gaze.x),.361f-.012f*i,.017f,i%2?brass:bronze,48,7);
   A.ell(OPTIC,center+gaze.x*.171f,{.153f,.323f,.323f},V{20,62,65},gaze,48);
   float blink=pulse(11,14,15,19,f)+pulse(54,57,58,61,f)+pulse(117,119,120,124,f);
   V pupil=center+gaze*(X*.314f-Y*(.041f+.036f*peek)+Z*(.023f-.056f*bend));
   A.ell(BRIGHT,pupil,{.019f,.132f*(1-.961f*blink),.112f},mix(V{163,343,222},V{421,71,23},scare),gaze,32);
   A.ell(BRIGHT,pupil+gaze*V{.008f,.037f,.126f},gray(.024f),gray(337),{},12);
   V visor=center+gaze.y*(.289f+.041f*scare);
   A.grid(BODY,32,9,[&](float u,float v){
     float a=pi*(u-.5f)*.74f;
     V p{.138f+.162f*v,.121f*(cosf(a)-.52f)-.021f*sq(v),.387f*sinf(a)};
     return Vertex{visor+gaze*p,ruby,p};
   });
   for(int i:{-1,1}){
     V ear=eye+gaze*Z*.389f*i;
     pivot(ear,gaze.z,.143f,bronze);
     V a=ear+gaze*Y*.114f;
     V tip=a+gaze*V{-.166f-.16f*scare,.421f+.058f*sin(f*.168f+i)+.148f*scare,.173f*i};
     A.tube(GOLD,16,7,[&](float u){return bez(a,a+gaze*Y*.327f,tip,u);},brass,.026f,.013f);
     A.ell(BODY,tip,gray(.047f),ruby,gaze,14);
     A.ell(BRIGHT,tip+gaze*Y*.038f,gray(.027f),V{299,127,41},gaze,10);
   }
 }
 void cave(){
    for(int i=0;i<47;i++){
       float x=-11.3f+.463f*i;
       float z=-4.f-1.6f*rnd(i*74),r=.241f+.687f*rnd(i*82);
       float y=-1.93f+1.17f*noise2(x,.41f);
       A.grid(SHALE,9,16,[&](float u,float v){
         float a=tau*u;
         V p{x+(r+.082f*sin(v*34))*cosf(a),9.7f*v+y-3.1f,z+r*sinf(a)};
         return Vertex{p,V{8,22,28}+V{16,31,34}*rnd(313*i),{u,v,0}};
       },true,false,.93f);
       if(i%3)continue;
       for(int j=0;j<5;j++){
         float b=bipolar(i*244+j);
         V p{x+b*.461f,y+1.639f+.691f*b,z+r+.093f};
         A.tube(SHALE,23,6,[&](float u){return bez(p,p+V{b*.612f,.727f,.093f},p+V{-.129f,4.17f,.32f},u);},rgb(0x172c27),.018f,.05f);
         A.ell(BRIGHT,p,{.041f,.131f,.049f},V{42,149,108}*(.691f+b*.291f),{},9);
       }
    }
    A.grid(SHALE,28,27,[&](float u,float v){
       V p{20*u-10,-3.82f+.177f*noise2(16*u,16*v),20*v-10};
       return Vertex{p,V{14,24,26},{u,v,1}};
    });
 }
 V light(Hit h){
   auto [m,p,n,v,c,q,z,x,y]=h;
   if(m==SHALE){
      float a=sat(.49f+.501f*n.x);
      float fog=s(-4.1f,.34f,p.y);
      float veins=noise2(1.26f*p.x,.79f*p.z+1.54f*p.y);
      return c*(.316f+.529f*a)*(.73f+.27f*veins)+V{4,8,16}*(1-fog);
   }
   if(m==CRYSTAL||m==EMERALD){
      float shadows=.35f+.65f*A.shade(p,n),occlusion=A.ao(x,y,n,z);
      float rim=s(.429f,.501f,max(abs(q.x-.5f),abs(q.y-.5f)));
      if(m==EMERALD)return (c*(.611f+.249f*n.z)+V{19,62,49}*rim)*sq(1-q.y)*shadows+V{0,16,21};
      return c*((.485f+.23f*n.y+.174f*rim)*shadows+.11f)*occlusion+V{16,28,21}*(.23f+rim)+V{24,42,57}*q.z;
   }
   if(m==OPTIC){
      V r=reflect(-v,n);
      float rim=pow4(1-sat(dot(n,v)));
      return V{8,17,24}+V{17,52,57}*rim+A.studioWindow(r,.061f)*49+V{41,74,83}*s(.15f,-.43f,n.y);
   }
   if(m==BEDROCK){
      h.c=c*(.95f+.09f*noise(p*14)+.039f*noise(p*116));
      return A.surface(h)*(.51f+.34f*sat(n.y));
   }
   if(m==BODY){
      float fleck=noise(q*94);
      h.c=mix(c*(.97f+.048f*fleck),iron,s(.49f,.75f,noise(q*49)+.13f*fleck)*.618f);
      h.m=MATTE;
   }
   V shade=A.surface(h,.063f);
   if(m==BODY){
     V reflection=reflect(-v,n);
     shade+=A.studioWindow(reflection,.086f)*28+V{44,28,16}*pow4(1-sat(dot(n,v)));
   }
   shade+=V{9,47,51}*(.256f+.744f*sat(-n.y))*s(1.318f,.16f,p.y-p.x*.29f);
   return shade;
 }
 void render(){
   float high=s(55,96,f)-s(111,143,f);
   V target=body+V{.456f+.279f*peek,-.317f-.251f*fall+.047f*high,.033f-.162f*bend};
   V eye=target+V{3.37f-2.23f*peek+1.31f*over+3.955f*high,3.4f+5.14f*high-1.14f*fall,7.741f-3.582f*high};
   A.view(eye,target,5.92f+.593f*high+.217f*fall,target,63,.051f-.068f*high);
   A.keep=1.67f;A.sun({-.454f,.99f,.744f},body,6.21f);A.bounceTint={.613f,.931f,.972f};A.lampTint={1,.838f,.611f};A.vignette=.549f;A.bloom=.138f;
   cave();tactile();
   for(int i:{-1,0,1})for(int j:{-1,1})leg(i,j);
   wand();shell();
   A.expose([&](Hit h){return light(h);},[](int,int){return V{6,14,22};});
   A.develop();A.write();
 }
};
}
void shoot_c(Stage&A){static const feel::Field map;feel::Stepper(A,map).render();}
