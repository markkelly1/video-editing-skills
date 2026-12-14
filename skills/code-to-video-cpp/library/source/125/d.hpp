// The last load. Chrome sees the discharge through ray-to-line reflections.
// No hidden-animal triangle is submitted to the ordinary colour pass.
struct FilmD:Phantom{
 using Phantom::Phantom;
 enum {CHROME=SPECIAL,BAKELITE,ENAMEL,GLASS,PANELLING,GRANITE,LINEN,DRUM};
 V silver=rgb(0xc5d3d7),iron=rgb(0x425566),dusk=rgb(0x151a30),mint=rgb(0x58a59a),red=rgb(0xac3352);
 V lemon=rgb(0xf9c364),bone=rgb(0xffe1b4),porcelain=rgb(0xf0cf9f),blue=rgb(0x3282be);
 V arc={82,182,325},core={222,296,363},coral={448,73,37},tungsten={385,226,102},strip={209,303,307};
 V hub{1.972f,1.72f,-.459f};M washer=ry(-.698f);
 float f,power,live,spin,move;
 struct Line{V a,d,c;float ll;};
 vector<Line> lamps;
 void bounce(V a,V b,V hue){
    V d=b-a;
    lamps.push_back({a,d,hue,len2(d)});
 }
 V reflection(V p,V r,float blur){
   V c{};
   for(const auto& k:lamps){
     V a=k.a-p;
     float s=dot(r,k.d),z=dot(a,r);
     if(z<-.46f)continue;
     float u=clamp((s*z-dot(a,k.d))/max(.0001f,k.ll-s*s),0.f,1.f);
     float depth=z+u*s;
     if(depth<0)continue;
     V q=a+k.d*u-r*depth;
     float d=len2(q);
     float sigma=sq(.021f+blur*depth);
     c+=k.c*sq(sigma/(sigma+d));
   }
   return c;
 }
 V background(float x,float y)override{return dusk*.42f;}
 V atmosphere(V c,V p,float z,int m)override{
    return mix(c,V{19,21,42}*(.61f+.86f*power),.84f*s(7.61f,15.3f,z));
 }
 V custom(int m,V p,V n,V e,V c,V q,int x,int y,float z)override{
    float rough=noise(q*61),tooth=noise(q*191);
    float v=sat(dot(n,e)),rim=pow4(1-v);
    float a=ao(x,y,n,z),sh=shade(p,n),key=sat(.172f+.896f*dot(n,lamp))*sh;
    V beam=V{1.29f,1.16f,.869f}*(key*.93f*power);
    V dark=V{.137f,.17f,.271f}+V{.617f,.779f,.823f}*(.746f+.293f*n.y)*power;
    float origin=bell(len(hub-p)/2.49f);
    float wash=live*bell(len(p-(control?hub:V{head.x,head.y*.79f,head.z}))/2.741f);
    V light=dark+sqrt3(beam)+V{.143f,.26f,.393f}*(origin*live)+V{.086f,.163f,.311f}*wash;
    if(m==PANELLING||m==GRANITE){
       float r=m==PANELLING?p.y*3.27f:p.z*1.73f;
       float t=p.x*(m==PANELLING?1.76f:1.73f);
       float seam=min(.5f-abs(frac(t)-.5f),.5f-abs(frac(r)-.5f));
       float random=bipolar(int(floorf(t))*53+int(floorf(r))*131);
       float grout=s(.016f,.049f,seam);
       c=mix(iron*.48f,c,grout)*(.97f+.086f*rough+.116f*tooth+.191f*random);
       if(m==GRANITE){
          n=norm(n+V{.022f*rough,0,.038f*noise2(19*p.x,117*p.z)});
          V rr=reflect(-e,n);
          float glint=bell(p.x,.84f+.17f*p.z,.267f)+bell(p.x,-2.93f+.097f*p.z,.193f);
          V l=reflection(p,rr,.074f)*(.47f*grout)+strip*((.017f+power*.261f)*grout*(.543f+.41f*rough));
          l+=tungsten*(.222f*glint*(.43f+.617f*rough))+arc*(.33f*wash*grout*(.391f+.527f*tooth));
          return atmosphere(c*light*a+l,p,z,m);
       }
    }
    if(m==LINEN){
       c=c*(.964f+.107f*rough+.084f*tooth+.036f*sn(q.y*369)*cs(q.z*226));
       return atmosphere(c*light*(.16f+.81f*a),p,z,m);
    }
    if(m==CHROME||m==DRUM||m==GLASS||m==ENAMEL){
       float scratch=noise2(12*q.x+8*q.z,211*q.y-32*q.x);
       float gloss=m==GLASS?.003f:m==ENAMEL?.012f:m==CHROME?.015f:.027f;
       n=norm(n+V{grit(rough,tooth),scratch+.49f*tooth,rough}*gloss);
       V r=reflect(-e,n);
       float ceil=bell(r.y,.54f,.102f)+.71f*bell(r.y,.814f,.046f);
       float pipes=bell(r.x,-.61f,.051f)+.56f*bell(r.x,.37f,.02f)+.227f*bell(r.y,-.219f,.093f);
       V lampshade=strip*((.112f+.697f*power)*ceil)+tungsten*(pipes*(.277f+.423f*power));
       float hazard=bell(r.x,.729f,.082f)*bell(r.y,-.106f,.234f);
       lampshade+=V{79,124,141}*(.42f+power)*s(-.38f,.93f,r.y);
       lampshade+=coral*(.73f*hazard);
       if(m==GLASS){
          bool large=p.z>-1.86f;
          V uv=q/(large?1.1511f:.6284f);
          float radius=sqrtf(sq(uv.x)+sq(uv.y));
          float t=atan2f(uv.y,uv.x);
          float curve=bell(radius,.821f,.051f)*bell(t,1.18f,.58f)+.436f*bell(radius,.94f,.021f);
          curve+=.433f*bell(radius,.776f,.026f)*bell(t,-1.67f,.469f);
          float load=fb(.87f*(p.x-q.x)+2.38f*cs(t+f*.028f)*radius,2.73f*sn(t+f*.028f)*radius+(p.y-q.y),4);
          V wash=mix(red,porcelain,s(-.22f,.18f,load));
          wash=mix(wash,blue,s(.26f,.37f,load));
          V c=large?iron*.379f:mix(dusk,wash,.713f*s(.28f,-.32f,uv.y+load*.41f)*s(1,.64f,radius));
          return atmosphere(c*(.291f+.616f*power)+lampshade*(.161f+.311f*rim)+strip*(curve*(.116f+.391f*power))+arc*(.096f*origin*live)+reflection(p,r,.083f)*(.117f*s(11,6,z)),p,z,m);
       }
       bool hero=len2(p-hub)<7.46f;
       V reflected=hero?reflection(p,r,.031f+gloss):V{};
       if(m==ENAMEL){
          c=c*(.969f+.048f*rough+.02f*scratch);
          float lines=pow8(sat(dot(n,norm(e+lamp))));
          V base=c*light*(.173f+.71f*a);
          V film=lampshade*(.064f+.14f*rim)+strip*(.276f*lines*sh*power)+reflected*.133f;
          return atmosphere(base+film,p,z,m);
       }
       if(m==DRUM){
          float u=frac(q.x*49+.5f*floorf(q.y*19))-.5f,v=frac(q.y*19)-.5f;
          float hole=s(.273f,.194f,sqrtf(u*u+v*v));
          c=c*(.776f-.652f*hole+.22f*scratch);
          reflected=reflected*(1-.837f*hole);
          lampshade=lampshade*(.741f-.618f*hole);
       }
       V base=c*V{.426f,.566f,.72f}*((.39f+.216f*r.y+.23f*key)*(.46f+power)+.257f*live*origin);
       V shine=lampshade*(.73f+.191f*rim)+reflected*.81f;
       return atmosphere((base+shine)*(.973f+.072f*scratch+.043f*tooth)*(.292f+.708f*a),p,z,m);
    }
    return atmosphere(c*light*(.16f+.81f*a)+strip*(.081f*rim),p,z,m);
 }
 float grit(float rough,float grain){return .62f*rough+.183f*grain;}
 V W(V p){return hub+washer*p;}
 V rim(float a){return W(iris(a)*1.249f+Z*.203f);}
 void panel(V hub,M B,float radius,bool hero,V tint){
    auto at=[&](V p){return hub+B*p*radius;};
    auto box=[&](V p,V size,int mat,V col,float round=0){block(mat,at(p),size*radius,col,B,round*radius);};
    auto hoop=[&](float r,float z,float thickness,V c,int m=CHROME){
       ring(m,at({0,0,z}),B,r*radius,thickness*radius,c,hero?108:46,hero?13:7);
    };
    // A pressed steel front with a true bore. The apron at the top carries the dials.
    grid(ENAMEL,hero?180:76,7,[&](float u,float v){
       V d=iris(u*tau);
       float span=1.352f/powf(pow8(abs(d.x))+pow8(abs(d.y)),.125f);
       V p=d*mix(.92f,span,v)+Z*(.021f-.049f*s(.831f,1,v));
       return Vertex{at(p),tint,p};
    },true);
    box({0,1.423f,-.64f},{1.342f,.191f,.66f},ENAMEL,tint,.041f);
    box({0,1.426f,.014f},{1.287f,.159f,.051f},BAKELITE,dusk,.036f);
    for(int side:{-1,1}){
       box({side*1.295f,-.027f,-.78f},{.067f,1.31f,.77f},ENAMEL,tint,.056f);
       box({side*1.306f,0,.011f},{.018f,1.273f,.022f},CHROME,silver);
       box({side*1.096f,-1.356f,-.381f},{.134f,.106f,.279f},BAKELITE,dusk,.039f);
    }
    box({0,-1.305f,-.71f},{1.331f,.061f,.707f},CHROME,iron,.034f);
    for(int j=0;j<(hero?3:2);j++){
       float x=-.931f+.322f*j;
       V c=at({x,1.407f,.049f});
       prof(CHROME,c,{{0,.123f*radius},{.079f*radius,.121f*radius},{.101f*radius,.096f*radius},{.102f*radius,0}},silver,B*rx(pi/2),hero?27:13);
       V v=iris(.51f+.693f*j+(hero?.46f*s(101,143,f):0));
       beam(c+B*Z*(.11f*radius),c+B*(v*.073f+Z*.11f)*radius,.008f*radius,.008f*radius,BAKELITE,dusk,B*Z);
       if(hero)for(int i=0;i<14;i++){
          V t=iris(-.517f+i*.311f);
          V origin=at({x,1.408f,.081f});
          beam(origin+B*t*(.132f*radius),origin+B*t*(.141f*radius),.004f,.003f,BRIGHT,bone*.54f,B*Z);
       }
    }
    for(int j=0;j<5;j++){
       V c=at({.124f+j*.091f,1.437f,.061f});
       ell(BRIGHT,c,{.029f*radius,.031f*radius,.024f*radius},(j==1||j==4?coral:strip)*(.39f+.43f*cs(j*17.f+f*.071f)*(hero?.99f:.11f)),B,9);
    }
    box({.879f,1.417f,.083f},{.216f,.117f,.038f},CHROME,silver,.025f);
    box({.859f,1.423f,.129f},{.101f,.017f,.012f},BAKELITE,dusk);
    box({1.026f,1.427f,.117f},{.024f,.047f,.036f},BRIGHT,coral*.813f);
    hoop(1.124f,.033f,.061f,iron);
    hoop(1.071f,.041f,.084f,silver);
    hoop(.977f,.067f,.061f,dusk,BAKELITE);
    hoop(1.016f,.134f,.036f,silver);
    if(!hero){
       ell(GLASS,at({0,0,-.044f}),{1.012f*radius,1.012f*radius,.126f*radius},dusk,B,34);
       box({.97f,0,.111f},{.097f,.198f,.057f},BAKELITE,iron,.039f);
       box({.91f,0,.173f},{.06f,.087f,.036f},CHROME,silver,.021f);
       return;
    }
    hoop(1.091f,.122f,.039f,silver);
    hoop(.908f,-.064f,.041f,iron);
    for(int i=0;i<36;i++){
      V d=iris(i*tau/36);
      V a=at(d*1.151f+Z*.052f);
      ell(CHROME,a,gray(.025f),silver,B,11);
      if(i%3==0)ell(BRIGHT,a+B*Z*.014f,gray(.014f),arc*(.117f+live*.646f),B,9);
    }
    // A deep perforated steel sleeve. Internal baffles rotate with the drum.
    M drum=B*rz(spin);
    grid(DRUM,148,23,[&](float u,float v){
       V p=iris(tau*u)*(.924f+.016f*cs(tau*9*v))-Z*(1.871f*v+.039f);
       return Vertex{hub+drum*p*radius,silver,{u,v,0}};
    },true);
    for(int k=0;k<4;k++){
      float a=k*pi*.5f;
      V p=hub+drum*(iris(a)*.87f-Z*1.031f)*radius;
      block(CHROME,p,{.061f*radius,.084f*radius,.71f*radius},iron,drum*rz(a),.043f*radius);
    }
    V back=at({0,0,-1.916f});
    ell(BAKELITE,back,{.957f*radius,.957f*radius,.021f*radius},dusk,B,56);
    for(float r:{.189f,.851f})hoop(r,-1.874f,.013f,iron);
    ell(CHROME,back+B*Z*.072f,{.174f,.174f,.066f},iron,B,26);
    for(int j=0;j<6;j++){
       M r=drum*rz(j*tau/6);
       V a=back+r*V{.121f,0,.067f},b=back+r*V{.911f,-.111f,.067f};
       bar(BAKELITE,a,b,.061f,iron,8,.033f);
       bar(CHROME,b-r*X*.07f,b,.038f,silver,8);
    }
    // Hinge and open glass door on the far right.
    M door=B*ry(-1.161f);
    V end=at({1.119f,0,.172f});
    V middle=end+door*X*(1.093f*radius);
    for(int k:{-1,1}){
       V a=end+B*Y*(k*.396f);
       block(CHROME,a,{.107f,.194f,.089f},silver,B,.033f);
       bar(CHROME,a-Y*.183f,a+Y*.183f,.073f,iron,17);
    }
    ring(CHROME,middle,door,1.092f*radius,.087f*radius,silver,99,12);
    ring(BAKELITE,middle,door,.973f*radius,.049f*radius,dusk,98,12);
    ell(GLASS,middle,{.978f*radius,.978f*radius,.115f*radius},iron,door,58);
 }
 void hamper(V base,float scale){
    M R=ry(-.153f);
    auto at=[&](V p){return base+R*p*scale;};
    for(int j=0;j<6;j++){
       float y=.117f+.098f*j;
       ring(ENAMEL,at({0,y,0}),R*rx(pi/2),(.516f+.064f*y)*scale,.019f*scale,mint,36,6);
    }
    for(int j=0;j<23;j++){
      V d=horiz(j*tau/23);
      bar(ENAMEL,at(d*.516f),at(d*.569f+Y*.681f),.022f*scale,mint,6);
    }
    for(int i=0;i<8;i++){
       V p=at({.277f*bipolar(i+9),.227f+.081f*i,.257f*bipolar(i*7)});
       ell(LINEN,p,{.284f*scale,.163f*scale,.214f*scale},i%3==0?red:i%3==1?bone:blue,ry(.843f*i),17,.27f);
    }
    grid(LINEN,48,39,[&](float u,float v){
       float a=2*u-1;
       V p{.282f*a,.81f-.53f*s(.341f,1,v)+.029f*cs(a*14),.304f+.311f*s(0,.49f,v)+.032f*sn(a*15+v)};
       return Vertex{at(p),v>.83f&&v<.916f?bone:red,p};
    });
 }
 void room(){
    grid(GRANITE,54,38,[&](float u,float v){
       V p{23*u-11,-.016f,11.7f*v-6.51f};
       return Vertex{p,rgb(0x404a55),p,Y};
    });
    block(PANELLING,{-2.416f,2.18f,-4.893f},{10.143f,3.217f,.26f},rgb(0x7b8a8c));
    block(PANELLING,{-5.73f,2.18f,-.7f},{.21f,3.113f,5.46f},mint);
    block(BAKELITE,{0,4.55f,-1},{9,.27f,6},dusk);
    for(int j=-2;j<=1;j++){
       for(int k=0;k<2;k++){
          V c{-1.553f+1.741f*j,.876f+1.812f*k,-2.978f};
          panel(c,{},.621f,false,((j+k)%2==0)?red:mint);
       }
    }
    for(int i=0;i<4;i++){
       V a{-6,3.649f+.164f*i,-3.286f+.116f*i};
       V b=a+X*10;
       bar(CHROME,a,b,.061f,iron,11);
       for(int j=0;j<7;j++)bar(CHROME,a+X*(.017f+j*1.31f),a+X*(.102f+j*1.31f),.077f,silver,13);
    }
    for(int j=-1;j<=1;j++){
       V c{-1.65f+3.392f*j,3.869f,-1.993f};
       block(ENAMEL,c,{1.411f,.079f,.246f},iron,{},.032f);
       for(int h:{-1,1})bar(BRIGHT,c+V{-1.281f,-.094f,.121f*h},c+V{1.281f,-.094f,.121f*h},.047f,strip*(1.5f*power+.023f),12);
    }
    panel(hub,washer,1.177f,true,mint);
    hamper({-2.639f,0,.039f},1.174f);
    hamper({-.971f,0,-1.817f},.879f);
 }
 #include "seal.hpp"
 void direct()override{
    f=frame;move=s(19,78,f);
    power=1-pulse(11,23,131,143,f);
    live=pulse(18,32,119,138,f);
    spin=.011f*f+.00174f*sq(max(0.f,f-103));
    lamps.clear();head=headPath(f);
    float approach=s(0,34,f),chase=s(81,130,f);
    V eye{-.671f-.746f*approach+2.014f*chase,1.211f+.371f*move+.192f*chase,6.386f-.114f*approach-1.44f*chase};
    V at{.473f-.961f*approach+2.22f*chase,1.788f+.083f*move-.084f*pulse(22,38,44,51,f),.192f+.516f*move-1.131f*chase};
    view(eye,at,7.893f-1.126f*approach-2.616f*chase,{.29f+1.421f*chase,1.881f,.849f-.926f*chase},8.082f,-.037f*sn(f*.058f));
    sun({-.423f,1.103f,.423f},{.419f,1.862f,0},10.863f);
    key=V{1.57f,1.279f,1.07f}*power;edge={.247f,.261f,.346f};fill=.126f;ambient=.132f;
    bloom=.042f;grain=1.592f;vignette=.531f;
    ignite();room();
 }
 void mist()override{discharge();}
 void finish()override{spread(5,.229f,146);spread(18,.196f,186);spread(37,.092f,221);}
};
