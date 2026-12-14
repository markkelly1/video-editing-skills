// A matched pair of quarry vans, their tiny marshal and a gust.
struct FilmB final:Stage {
 using Stage::Stage;
 enum { ROAD=100, ROCK, PAINT, GLASS, BEAK, EYES, STONE, DOWN, GASKET };
 V ink=rgb(0x172633),ivory=rgb(0xfff5d5),yellow=rgb(0xffb11d),red=rgb(0xf24111),blue=rgb(0x075ba8),brass=rgb(0xffb535);
 float vz,vx,ang,gust,unlock;
 static constexpr float park=1.067f;
 // Machine one half of a shared stamping. Cut the interior wall flush,
 // preserving the outer radii and the unsplit material coordinates.
 void half(int m,float side,V c,V h,V tint,float radius,int n=4){
   int start=int(verts.size()),first=int(faces.size());
   block(m,c,h,tint,radius,{},n);
   for(int i=start;i<int(verts.size());i++){
     auto& a=verts[i];
     if(a.p.x*side<.00021f){
       a.p.x=.00021f*side;
       a.n.x=0;
       a.n=len2(a.n)<.00001f?-X*side:norm(a.n);
     }
     a.uv=a.p;a.p.x-=side*park;
   }
   // The sheared edges share a single dark rubber gasket. Give the
   // freshly cut faces a planar normal independent of the rolled edges.
   if(c.y<2.f){
     auto cut=[&](int i){return abs(verts[i].uv.x)<.00023f;};
     for(int i=first;i<int(faces.size());i++){
       auto &f=faces[i];
       if(cut(f.a)&&cut(f.b)&&cut(f.c))f.m=GASKET;
     }
   }
 }
 // A chevron with its apex cut to starboard. Its left arm crosses
 // the dividing line in one fire-orange stripe between dark borders.
 V chevrons(float x,float y)const{
   float d=x-.565f;
   float q=y-.628f-.567f*abs(d)-.208f*d;
   // Bypass the shared registration alone, keeping exactly the same paint.
   if(control)q=y-.628f-.794f*abs(abs(x)-park);
   auto band=[](float x,float a,float b){return s(a-.004f,a+.004f,x)*s(b+.004f,b-.004f,x);};
   V night=rgb(0x101624);
   float main=band(q,-.136f,.367f);
   float cut=band(q,-.026f,.164f);
   float echo=band(q,-.63f,-.332f)+band(q,.476f,.603f);
   float edge=band(q,.679f,.728f)+band(q,-.264f,-.226f);
   V stripe=mix(ivory,night,main+echo+edge);
   return mix(stripe,rgb(0xff7710),cut);
 }
 void move(int root,V p,M R){for(int i=root;i<int(verts.size());i++){auto&v=verts[i];v.p=p+R*v.p;v.n=R*v.n;}}
 // Integrate the four hub paths separately through the bend. Four
 // apertures keep apparent rotation unambiguous at the delivery rate.
 float rollDistance(V hub,float sign) const{
   auto position=[&](float at){
     float a=heading(at);
     return V{sign*(trailCenter(at)+1.484f*sinf(a)),0,18.7f*at}+ry(sign*a)*hub;
   };
   float distance=0;V prev=position(0);
   for(int i=1;i<=int(frame);i++){
     V now=position(i/143.f);
     distance+=len(now-prev);prev=now;
   }
   return distance;
 }
 void wheels(float j,float sign){
  V loc={j*.855f,.326f,.929f};
  for(float zz:{-1,1}){
   loc.z=.93f*zz;
   disc(RUBBER,loc,X,.326f,.154f,ink,.056f);
   ring(RUBBER,loc+X*(j*.154f),orient(X),.234f,.015f,rgb(0x484047));
   disc(METAL,loc+X*(j*.161f),X,.202f,.014f,rgb(0xebe6e1));
   float spin=rollDistance(loc,sign)/.326f;
   for(int i=0;i<4;i++){
    float q=i*tau/4-spin;
    disc(MATTE,loc+V{j*.179f,.127f*sinf(q),-.127f*cosf(q)},X,.042f,.002f,ink,.001f,10);
   }
   ell(GLAZE,loc+X*(j*.189f),{.026f,.082f,.082f},yellow);
  }
 }
 float bank(float sign) const{
  float ty=t-sign*.0081f;
  return -sign*.079f*unlock*(gauss(ty,.432f,.074f)-.65f*gauss(ty,.647f,.075f));
 }
 void van(float sign){
  int root=verts.size();
  V body=sign<0?rgb(0x027daf):rgb(0xff521a);
  V citron=sign<0?rgb(0xffbd0e):rgb(0xffde62);
  float bounce=.010f*sinf(t*39)+unlock*(sinf(t*39+sign)*.008f+sinf(t*73-sign)*.007f);
  int start=verts.size();
  block(PAINT,{0,1.184f,0},{.966f,.835f,1.478f},body,.222f,{},6);
  for(int i=start;i<int(verts.size());i++){
   Vertex &a=verts[i];a.uv=a.p;a.uv.x+=sign*park;
  }
  // Full-width apron and flush visor. The cut crosses a painted region
  // between the two outer lamp clusters, not a pair of inner headlamps.
  half(PAINT,sign,{0,1.177f,1.417f},{1.962f,.812f,.097f},body,.089f,6);
  half(PAINT,sign,{0,.438f,1.478f},{1.927f,.079f,.057f},ink,.048f,4);
  half(MATTE,sign,{0,1.958f,.11f},{1.892f,.072f,1.281f},ink,.051f);
  half(MATTE,sign,{0,.339f,1.291f},{1.874f,.046f,.203f},ink,.029f,4);
  for(int k=0;k<3;k++){
   V pos={sign*(.383f+.168f*k),1.942f,1.488f};
   block(METALDARK,pos,{.056f,.026f,.048f},ink,.021f);
   ell(GLAZE,pos+Z*.04f,{.042f,.018f,.015f},yellow);
  }
  block(MATTE,{0,.337f,0},{.736f,.097f,1.11f},ink,.059f);
  half(MATTE,sign,{0,1.672f,1.456f},{1.842f,.225f,.077f},ink,.066f);
  half(GLASS,sign,{0,1.671f,1.488f},{1.811f,.198f,.061f},blue,.059f,6);
  half(METALDARK,sign,{0,1.901f,1.47f},{1.906f,.021f,.11f},ivory,.018f);
  // The return of the folded sheet has its own black seal and amber
  // side markers. Neither presents a frontal silhouette before the split.
  float inner=-sign*park;
  block(METALDARK,{inner+sign*.008f,1.156f,1.391f},{.00789f,.740f,.111f},ink,.003f);
  block(METALDARK,{inner+sign*.008f,1.672f,1.448f},{.00791f,.145f,.085f},ink,.003f);
  for(int i=0;i<3;i++){
    V at={inner+sign*.005f,.789f+.146f*i,1.366f};
    disc(METAL,at,X,.054f,.0045f,ivory,.003f,19);
    disc(BRIGHT,at-sign*X*.001975f,X,.042f,.003f,V{338,139,33},.001f,17);
  }
  for(float j:{-1,1}){
   bar(METALDARK,{j*.652f,1.485f,1.551f},{j*.213f,1.555f,1.562f},.009f,ink);
   bar(RUBBER,{j*.55f,1.532f,1.565f},{j*.104f,1.564f,1.565f},.014f,ink);
   V light{sign*.654f,j>0?1.097f:.729f,1.515f};
   float a=j>0?1.f:.713f;
   disc(METALDARK,light,Z,.177f*a,.046f,ink,.024f);
   ring(METAL,light+Z*.047f,{},.144f*a,.018f,ivory,46);
   ell(GLAZE,light+Z*.05f,{.127f*a,.127f*a,.039f},j>0?yellow:red);
   ell(BRIGHT,light+Z*.08f,{.089f*a,.089f*a,.023f},j>0?V{337,266,168}:V{311,124,17});
   for(int i=-2;i<=2;i++)bar(GLAZE,light+V{i*.029f*a,-.064f*a,.101f},light+V{i*.029f*a,.064f*a,.101f},.003f,ivory);
   block(MATTE,{j*.95f,1.597f,.86f},{.031f,.297f,.411f},ink,.032f);
   block(GLASS,{j*.98f,1.603f,.862f},{.016f,.271f,.383f},ink,.014f);
   block(METAL,{j*.961f,1.123f,.523f},{.027f,.031f,.09f},ivory,.018f);
   for(float q:{.36f,-1.155f})bar(MATTE,{j*.965f,.714f,q},{j*.965f,1.794f,q},.007f,ink);
   for(float q:{-.8f,-.58f,-.36f})block(MATTE,{j*.969f,1.673f,q},{.016f,.023f,.086f},ink,.01f);
   for(float zz:{-1,1}){
    auto arch=[&](float u){return V{j*.989f,.324f+.398f*sinf(u*pi),.93f*zz+.398f*cosf(u*pi)};};
    grid(MATTE,32,2,[&](float u,float v){V p=arch(u);return Vertex{mix(p,V{j*.969f,.325f,.93f*zz},v),ink,{u,v}};});
    tube(LACQUER,25,8,arch,body,.041f);
   }
   for(int k=-1;k<=1;++k){
    block(LACQUER,{j*.972f,.618f+.069f*k,-.018f},{.011f,.021f,.42f},body, .007f);
    for(float q:{-1,1})disc(METAL,{j*.984f,.618f+.069f*k,-.018f+.354f*q},X,.012f,.01f,ivory,.003f,8);
   }
   for(float q:{.874f,1.69f})block(METAL,{j*.978f,q,-1.134f},{.021f,.087f,.042f},ivory,.009f);
   // Coiled citrus emblem on the closed cargo door.
   V ctr{j*.977f,1.136f,-.38f};
   disc(LACQUER,ctr,X,.347f,.014f,ivory);
   disc(GLAZE,ctr+X*(j*.015f),X,.31f,.011f,citron);
   for(int k=0;k<8;k++)bar(MATTE,ctr+X*(j*.028f),ctr+X*(j*.028f)+rx(k*tau/8)*Y*.29f,.012f,ivory);
   for(float q:{-.624f,.63f}){
    block(METALDARK,{j*.676f,2.02f,q},{.055f,.084f,.026f},ink,.015f);
    bar(METAL,{- .76f,2.073f,q},{.76f,2.073f,q},.024f,ivory);
   }
  }
  // Two cases close into a common silhouette. Only the outer straps show.
  half(CLOTH,sign,{0,2.229f,-.136f},{1.759f,.144f,.806f},yellow,.064f);
  half(LACQUER,sign,{0,2.381f,-.133f},{1.731f,.013f,.066f},ivory,.012f);
  block(MATTE,{sign*.31f,2.229f,-.136f},{.058f,.159f,.82f},ink,.033f);
  float yaw=ang*sign,lean=bank(sign);
  move(root,{0,bounce,0},rx(.013f*sin(48*t+sign*unlock))*rz(lean));
  wheels(-1,sign);wheels(1,sign);
  move(root,{sign*vx,0,vz},ry(yaw));
 }
 void outcrop(float x,float z,float h,float r,int i){
  float f=rnd(i);
  grid(ROCK,14,23,[&](float u,float v){
   float a=tau*u,layer=floorf(v*10+f);
   float rad=r*(1+.13f*noise({cosf(a)*4,sinf(a)*4,f})-.45f*v-.18f*s(.55f,.59f,v)-.33f*s(.94f,1,v)+.068f*noise2(layer,i));
   V p={x+rad*cosf(a),v*h-.21f,z+rad*sinf(a)};
   return Vertex{p,mix(rgb(0xc25e39),rgb(0xffb668),.5f+.39f*noise2(i,layer)),p};
  },true,false,.9f);
 }
 void set(){
  grid(ROAD,44,46,[&](float u,float v){V p={(u-.5f)*32,.0f,8-v*49};return Vertex{p,rgb(0xfac074),p};});
  for(int j:{-1,1}){
   for(int i=0;i<19;i++){
    float x=j*(4.3f+3.8f*rnd(i+54)),z=5-i*2.26f;
    outcrop(x+4.2f*j,z,3.7f+7*rnd(i+165),3.7f,i+51*j);
    if(i%3==0){
      float dz=z-6.78f;
      bar(WOOD,{j*5.16f,0,z},{j*5.16f,4.72f,z},.078f,rgb(0x794729));
      block(WOOD,{j*5.16f,4.08f,z},{.792f,.075f,.115f},ink,.015f);
      for(float k:{-1,1})tube(MATTE,14,5,[&](float u){return V{j*4.49f+k*.656f,4.14f-.76f*sinf(u*pi),mix(z,dz,u)};},ink,.014f);
    }
    for(int k=0;k<6;k++){
      float pz=z-k*.36f;float x=j*(4.81f+.17f*sinf(pz)+1.4f*s(-1,3,pz));
      bar(MATTE,{x,.05f,pz},{x,.58f,pz},.142f,ivory,12,.098f);
      bar(MATTE,{x,.24f,pz},{x,.451f,pz},.131f,((k+i)&1)?red:ink,12,.113f);
    }
   }
  }
  for(int i=0;i<12;i++)outcrop(-13.f+2.35f*i,-26-rnd(i)*8,4+5*rnd(i+67),3.16f,i);
  for(int i=0;i<420;i++){
   float x=bipolar(i+974)*4.8f,z=4-rnd(i+112)*25;
   if(abs(x)<1.67f&&i%4!=0)continue;
   float r=(.025f+.07f*rnd(i))*(.33f+.67f*s(2,3.7f,abs(x)));
   ell(STONE,{x,0,z},{r,.58f*r,r*1.3f},mix(rgb(0x965034),ivory,rnd(i+15)),ry(i),7,.17f);
  }
 }
 void marshal(){
  // Puffin on traffic duty. Feet splay under the gust, body turns after head.
  float glance=s(.52f,.682f,t),turn=s(.586f,.78f,t);
  float shock=gauss(t,.673f,.068f),shrink=gauss(t,.824f,.062f);
  float twist=pi*(1-turn)+.161f*gauss(t,.79f,.071f);
  V hips={0,.353f-.076f*shrink,.113f*gust};M torso=ry(twist)*rx(.269f*gust-.196f*shock);
  for(float j:{1,-1}){
    float hop=.114f*gauss(t,.654f+j*.038f,.031f);
    V foot={j*(.137f+.071f*turn),.051f+hop,.03f+j*.043f};
    M yaw=ry(pi*(1-s(.564f+j*.04f,.738f+j*.04f,t))+j*.176f);
    V knee=mix(foot,hips+X*(j*.107f),.57f)+Z*(.044f*shrink);
    bar(BEAK,foot,knee,.029f,red,12,.032f);
    bar(BEAK,knee,hips+X*(j*.117f),.034f,red,12);
    globe(BEAK,26,10,[&](V u,float a,float b){
      V q={u.x*(.092f+.033f*u.z),.047f*u.y,.102f+.162f*u.z+.011f*cosf(u.x*7)};
      return Vertex{foot+yaw*q,mix(red,yellow,s(-1,1,u.z)),q};});
  }
  int start=verts.size();
  globe(DOWN,40,29,[&](V a,float u,float v){V q=a*V{.277f*(1-.21f*a.y),.357f,.238f*(1-.18f*a.y)};
   V c=mix(ink,ivory,s(.413f,.45f,a.z-.27f*a.y));if(a.y<-.44f)c=ink;
   if(a.y>-.38f&&a.y<.72f&&abs(a.x)>.266f)c=yellow;
   if(a.y>-.177f&&a.y<-.044f&&abs(a.x)>.266f)c=ivory;
   return Vertex{q+Y*.188f,c,q};
  });
  ell(CLOTH,{0,.166f,.246f},{.036f,.099f,.025f},blue,rz(.073f+.65f*gust));
  ell(CLOTH,{0,.278f,.225f},{.048f,.048f,.038f},blue);
  ring(METAL,{0,.362f,0},rx(pi/2),.209f,.015f,brass);
  for(float j:{-1,1}){
    float flap=curve(t,{{.36f,.25f},{.48f,1.04f},{.565f,1.61f},{.69f,2.3f},{.814f,.63f},{.88f,1.12f},{1,.26f}})+gust*.43f*sinf(t*74+j*.82f);
    M wing=rz(j*flap)*rx(-.32f-.71f*gust);
    V shoulder={j*.231f,.321f,0};
    globe(DOWN,27,22,[&](V a,float u,float v){V q={.087f*a.x,.235f*a.y-.203f,.155f*a.z*(1+.23f*a.y)};
      return Vertex{shoulder+wing*q,a.y>.52f?yellow:ink,q};});
    for(int k=-2;k<=2;k++)ell(DOWN,shoulder+wing*V{.0f,-.386f,.055f*k},{.049f,.112f-.011f*abs(k),.037f},rgb(0x263e51),wing*rx(-.081f*k));
    if(j>0){
     V hand=shoulder+wing*V{0,-.399f,.032f};
     V end=hand+wing*V{.024f,-.218f,.016f};end.y=max(end.y,.149f-hips.y);
     bar(LACQUER,hand,end,.022f,ivory);
     disc(GLAZE,end,wing.z,.131f,.022f,ivory,.01f);
     disc(GLAZE,end,wing.z,.105f,.026f,red,.007f);
     for(float side:{-1,1})block(MATTE,end+wing.z*(side*.028f),{.071f,.017f,.005f},ivory,.005f,wing);
    }
  }
  move(start,hips,torso);
  V base=hips+torso*Y*(.647f+.071f*shock-.054f*shrink);
  float toss=s(.674f,.741f,t)*s(.974f,.891f,t);
  float look=pi*(1-glance)+.21f*sin(31*t)*s(.7f,.8f,t);
  M head=ry(look)*rz(.35f*shock-.34f*s(.862f,.969f,t))*rx(-.12f*shock+.13f*shrink);
  start=verts.size();
  ell(DOWN,{},{.312f,.303f,.306f},ink,{},48);
  float blink=1-.922f*(gauss(t,.774f,.014f)+gauss(t,.939f,.012f));
  for(float j:{-1,1}){
   ell(DOWN,{j*.124f,-.017f,.169f},{.176f,.186f,.106f},ivory,ry(.31f*j),38);
   V ctr={.127f*j,.038f,.267f};
   ell(BEAK,ctr,{.092f,.117f*blink,.041f},red,rz(.18f*j),34);
   ell(DOWN,ctr+Z*.022f,{.081f,.098f*blink,.046f},rgb(0xfffce9),{},32);
   float glanceLeft=curve(t,{{.65f,0},{.74f,-1},{.81f,-1},{.84f,1},{.894f,1},{.922f,0},{1,0}});
   V pupil=ctr+V{-.019f*j+.033f*glanceLeft,.028f*toss*blink,.062f};
   ell(EYES,pupil,{.041f,.063f*blink,.024f},ink,{},24);
   if(blink>.36f)ell(BRIGHT,pupil+V{-.011f,.024f*blink,.021f},{.012f,.013f*blink,.006f},gray(305));
   tube(DOWN,14,9,[&](float v){return ctr+V{j*(v-.5f)*.126f,.117f+.026f*sinf(pi*v)+j*.041f*(v-.5f),-.027f};},ink,.015f,.009f);
  }
  for(float j:{-1,1}){
    float open=j*(.017f+.032f*shock+.032f*gust+.013f*gauss(t,.981f,.062f));
    globe(BEAK,44,22,[&](V a,float u,float v){
      V q={.141f*a.x*(1-.55f*a.z),.058f*a.y,.349f+.191f*a.z};
      q.y+=open*(1+.97f*a.z)-.074f-.052f*sq(a.z)-.016f*a.z;
      return Vertex{q,mix(mix(rgb(0xfd6a19),yellow,s(.281f,.37f,a.z)),red,s(.598f,.69f,a.z)),q};});
  }
  // Hat takes off, returns crooked.
  int lid=verts.size();
  disc(CLOTH,{0,.238f,0},Y,.303f,.06f,blue,.025f);
  disc(CLOTH,{0,.221f,0},Y,.307f,.024f,ink,.007f);
  disc(METAL,{0,.232f,0},Y,.31f,.007f,brass);
  ell(CLOTH,{0,.299f,.028f},{.347f,.092f,.334f},blue,rx(-.09f),42);
  ell(GLAZE,{0,.196f,.227f},{.266f,.027f,.206f},ink,rx(.129f),37);
  disc(GOLD,{0,.264f,.314f},Z,.068f,.016f,brass,.008f);
  ring(METAL,{0,.265f,.332f},{},.05f,.006f,ivory);
  for(int i=0;i<5;i++)bar(MATTE,{0,.265f,.333f},V{0,.265f,.333f}+rz(i*tau/5)*Y*.037f,.008f,ivory);
  move(lid,{.018f*toss,.316f*toss,0},ry(.38f*toss)*rz(.38f*toss+.258f*s(.932f,.985f,t)));
  move(start,base,head);
 }
 float trailCenter(float at) const{
   float u=sat((at-.325f)/.391f);
   return park+1.929f*u*u*u*(10-15*u+6*u*u)+5.f*pos(at-.678f)*s(.678f,.924f,at);
 }
 float heading(float at)const{
   float u=sat((at-.325f)/.391f),v=sat((at-.678f)/.246f);
   float speed=5.f*smooth(v)+5.f*pos(at-.678f)*6*v*(1-v)/.246f;
   return atanf((1.929f*30*sq(u)*sq(1-u)/.391f+speed)/18.7f);
 }
 void setup()override{
   vz=-11.9f+18.7f*t;
   unlock=s(.329f,.397f,t);
   ang=heading(t);
   vx=trailCenter(t)+1.484f*sinf(ang);
   gust=gauss(t,.707f,.11f);
   float come=s(.224f,.632f,t),finish=s(.674f,1.021f,t);
   V eye={-.063f*come*unlock+.56f*finish,3.04f-1.9f*come+.24f*finish,5.8f-1.66f*finish};
   V look={0,1.207f-.429f*come-.081f*finish+.118f*gauss(t,.879f,.049f),min(0.f,vz+.43f)};
   float span=5.824f-.578f*s(0,.279f,t)+4.18f*s(.26f,.597f,t)-5.64f*s(.583f,.887f,t)-.46f*finish+.152f*gauss(t,.88f,.054f);
   span+=.736f*gauss(t,.474f,.084f);
   view(eye,look,span,look+Z*(1.03f*(1-come)),14.f-8.f*gauss(t,.46f,.088f),-.031f*gust);
   sun({-.68f,1.18f,.638f},{0,.54f,min(vz+.694f,0.f)},13.6f);
   softness=.051f;ambient=.248f;fill=.098f;key={1.03f,.907f,.68f};edge={.99f,.76f,.574f};
   ground=rgb(0xffae69);sky=rgb(0x5ba6d1);zenith=rgb(0x3a9fc6);horizon=rgb(0xffdeae);
   fogStart=1.5f;fogEnd=23;fogColour=rgb(0xffd6af);fogAmount=.79f;
   keep=.775f;vignette=.24f;grain=2.56f;exposure=1.063f;bloom=.038f;
   set();van(-1);van(1);marshal();
 }
 V material(int m,V p,V n,V e,V c,V uv,int x,int y,float z)override{
  if(m==GASKET){
   float side=signum(uv.x);
   n=ry(ang*side)*rz(bank(side))*(-side*X);
   m=RUBBER;c=ink;
  }
  if(dot(n,e)<0)n=-n;
  V r=reflect(-e,n);float rim=pow4(sat(1-dot(n,e)));
  if(m==ROAD){
    float spots=noise2(p.x*69,p.z*36),drift=noise2(p.x*5,p.z*3);
    float rut=cyc(.304f*p.x),shoulder=s(3.12f,3.41f,abs(p.x));
    float dust=noise2(p.x*27,p.z*1.1f);
    c=c*(.943f+.117f*spots+.098f*drift+.10f*dust-.144f*s(.158f,.068f,abs(rut-.286f))-.19f*shoulder);
    float split=s(.081f,.067f,abs(p.x))*s(.284f,.228f,cyc(.546f*p.z));
    c=mix(c,ivory,.84f*split+.6f*s(.044f,.023f,abs(abs(p.x)-3.59f)));
    float beneath=0;
    for(float q:{-1,1}){
      V a=ry(-q*ang)*(p-V{q*vx,0,vz});
      beneath+=.87f*gauss(a.x,0,1.14f)*gauss(a.z,0,1.51f)+.86f*gauss(abs(a.x),.855f,.231f)*gauss(abs(a.z),.93f,.29f);
    }
    c=c*(1-.81f*sat(beneath)-.64f*gauss(p.x,0,.334f)*gauss(p.z,0,.177f));
    m=MATTE;
  }
  if(m==ROCK){c=c*(.86f+.15f*noise(uv*3.1f)+.13f*noise2(uv.y*6,uv.x*.18f));m=MATTE;}
  if(m==GLASS){
   float q=r.y+.15f*r.x;float reflection=s(.206f,.168f,abs(uv.x+.57f-uv.y*.5f))+.79f*s(.039f,.014f,abs(uv.x+.302f-uv.y*.5f));
   return mix(rgb(0x172b43),rgb(0x5db6d0),s(-.57f,.83f,q))+gray(48*gauss(q,.06f,.082f)+31*rim+42*reflection)+V{13,21,29}*s(-.21f,.23f,uv.y);
  }
  if(m==PAINT){
   V stripe=chevrons(uv.x,uv.y);
   c=mix(c,stripe,s(1.169f,1.205f,uv.z));m=LACQUER;
  }
  if(m==DOWN||m==BEAK){
   c=c*(1+.043f*noise(uv*167)+.036f*noise(uv*38));
   return Stage::material(m==DOWN?MATTE:GLAZE,p,n,e,c,uv,x,y,z)+V{24,18,12}*rim;
  }
  if(m==EYES)return V{14,22,33}+V{18,43,85}*sat(r.y);
  return Stage::material(m,p,n,e,c,uv,x,y,z);
 }
 void composite()override{
  // Resolve the rolling, expanding ochre plumes in road space. Front depth
  // attenuates the haze on the marshal as the two wakes pass him.
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int i=y*w+x;V ray0=ray(x*2,y*2);
   float opacity=0;
   for(int j=0;j<4;j++){
    float zz=min(vz-1.7f,cam.eye.z-2.8f)-1.2f*j;
    float dist=(zz-cam.eye.z)/ray0.z;if(dist<=0||depths[i].z<dist)continue;
    V p=cam.eye+ray0*dist;
    float zt=(zz+11.9f)/18.7f;
    float center=trailCenter(zt+.050f);
    float radius=.61f+.24f*j+.38f*gust;
    float d=sq((abs(p.x)-center)/radius)+sq((p.y-.23f*j)/(.45f+.21f*j));
    if(d>4.7f)continue;
    float b=noise2(2.65f*p.x+zz,3.21f*p.y-11*t)+.36f*noise2(7.5f*p.x+zz,7*p.y-7*t);
    opacity+=s(0,.49f,depths[i].z-dist)*s(2.36f,-.25f,d-b)*(.326f+.088f*j);
   }
   image[i]=mix(image[i],V{255,195,109},sat(opacity)*.79f);
  }
 }
};
