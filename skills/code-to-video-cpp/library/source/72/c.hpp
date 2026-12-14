// Low-pupil tracking shot in a circular parking structure.
// The light guides, bellcranks, reflection and chassis share suspension stations.
struct FilmC final:Stage {
 using Stage::Stage;
 enum { TAR=100,DARK,RIM,TYRE,PIPE,CHROME,CONCRETE,PILLAR,STRIPE,GLASS,BODY,SHEET };
 V shell=rgb(0x325365),cool=rgb(0x6a91a2),bronze=rgb(0xad7a41),ink=rgb(0x081020);
 float dr,bank,span,dist,ride,grip,phase;
 M lean;
 V hue;
 void move(int k,V p,M R){for(;k<int(verts.size());k++){auto &a=verts[k];a.p=p+R*a.p;a.n=R*a.n;}}
 void tyre(V axle,M R,float radius,float width){
  int start=verts.size();
  grid(TYRE,78,32,[&](float u,float v){
   float a=tau*v,b=tau*u;float r=radius*(.802f+.198f*spow(cosf(a),.53f));
   V p={width*spow(sinf(a),.67f),r*cosf(b),r*sinf(b)};
   return Vertex{p,ink,{p.x,b+dist/radius,r/radius}};
  },true,true);
  disc(DARK,{},X,radius*.738f,width*.859f,ink,.014f);
  for(float j:{1,-1}){
   V face=X*(j*width);
   ring(RIM,face,orient(X),radius*.701f,.011f,cool,58);
   ring(METAL,face,orient(X),radius*.633f,.006f,bronze,54);
   disc(RIM,face,X,radius*.362f,.018f,cool,.01f);
   disc(CHROME,face+X*(j*.019f),X,radius*.261f,.014f,bronze,.01f);
   disc(DARK,face+X*(j*.039f),X,radius*.15f,.009f,ink,.004f);
   for(int k=0;k<9;k++){
    float a=tau*k/9-dist/radius;
    grid(RIM,8,7,[&](float u,float v){
     float t=a+v*.32f;V tang={0,-sinf(t),cosf(t)},dir={0,cosf(t),sinf(t)};
     V p=face+dir*(radius*(.2f+.469f*v))+X*(j*(.011f*cosf(tau*u)-.021f*v))+tang*((.019f+.007f*v)*spow(sinf(tau*u),.5f));
     return Vertex{p,cool,p};
    },true);
   }
  }
  move(start,axle,R);
  for(int i=start;i<int(verts.size());i++)verts[i].p.y=max(.001f,verts[i].p.y);
 }
 V shellPoint(float u,float a)const{
  // Long teardrop with a glazed canopy over the front axle.
  float z=-1.51f+u*2.568f;
  float w=.427f*powf(pos(sinf(pi*u))+.00031f,.48f)*(.86f+.3f*u);
  float center=.598f+.327f*bell((u-.485f)/.298f);
  float rad=.294f+.281f*bell((u-.494f)/.216f);
  float side=spow(sinf(a),.74f),vert=spow(cosf(a),.78f);
  V p={w*side*(1-.18f*vert),center+vert*(vert<0?.61f:rad)*powf(pos(sinf(pi*u))+.001f,.55f),z};
  return lean*p+Y*ride;
 }
 void chassis(){
  grid(BODY,110,120,[&](float u,float v){V p=shellPoint(v,tau*u);return Vertex{p,shell,{v,u,tau*cyc(u)}};},true);
  for(float j:{1,-1}){
   tube(RIM,52,9,[&](float u){return shellPoint(mix(.204f,.843f,u),j*(.972f+.088f*u));},cool,.013f);
   for(float f:{.36f,.619f,.711f,.745f,.779f}){
    tube(DARK,22,7,[&](float u){return shellPoint(f,j*1.14f*u);},ink,.013f);
   }
   for(int k=0;k<5;k++)tube(RIM,19,5,[&](float u){return shellPoint(.757f+.031f*k,j*mix(1.13f,1.66f,u));},cool,.008f);
   for(float h:{.21f,.69f}){
    V bolt=shellPoint(h,1.63f*j);
    disc(CHROME,bolt,lean*X,.044f,.017f,bronze,.005f,26);
    disc(RIM,bolt+lean*X*(.018f*j),lean*X,.024f,.007f,cool,.003f,6);
   }
   bar(RIM,shellPoint(.162f,j*1.742f),lean*V{.136f*j,.441f,-1.237f},.043f,cool,14);
   bar(CHROME,lean*V{.136f*j,.441f,-1.237f},lean*V{.136f*j,.362f,-1.268f},.033f,bronze,12);
  }
  int v=verts.size();
  block(DARK,{0,.513f,-.079f},{.25f,.165f,.754f},ink,.094f);
  for(int k=0;k<10;k++)block(RIM,{0,.442f,-.52f+.114f*k},{.294f,.101f,.021f},shell,.016f);
  move(v,Y*ride,lean);
  V light=shellPoint(.069f,0);
  ell(LAMP,light,{.166f,.024f,.066f},V{147,367,480},lean,24);
  for(float j:{-1,1}){
   for(int l=0;l<3;l++)tube(RIM,28,6,[&](float u){
     return shellPoint(.212f+u*.373f,j*(2.36f+.083f*l-.062f*u));},cool,.004f);
   for(int k=0;k<6;k++){
    V port=shellPoint(.427f+.023f*k,1.876f*j);
    disc(DARK,port+lean*X*(j*.006f),lean*X,.022f,.011f,ink,.004f,12);
    ring(CHROME,port+lean*X*(j*.014f),orient(lean*X),.022f,.002f,bronze,12,4);
   }
  }
  V rear=shellPoint(.909f,0);
  ell(DARK,rear,{.174f,.035f,.134f},ink,lean);
  for(int k=-3;k<=3;k++){
    V p=rear+lean*V{k*.037f,.027f,.003f};
    bar(RIM,p-lean*Z*.082f,p+lean*Z*.068f,.008f,cool);
  }
  V tail=shellPoint(.997f,0)+Z*.075f;
  M local=lean*rx(-.12f);
  disc(DARK,tail-Z*.05f,local.z,.165f,.035f,ink,.013f);
  ring(RIM,tail-Z*.026f,local,.152f,.011f,cool);
  ring(CHROME,tail-Z*.014f,local,.082f,.007f,bronze);
  for(int i=0;i<7;i++){
   float a=tau*i/7;V r=local*V{.115f*cosf(a),.115f*sinf(a)};
   disc(RIM,tail+r-Z*.009f,local.z,.012f,.005f,cool,.003f,7);
  }
  for(float j:{-1,1})tube(RIM,69,7,[&](float u){return shellPoint(.13f+.69f*u,2.16f*j);},cool,.011f);
  tyre(lean*V{0,.373f,-1.26f}+Y*(.012f*abs(bank)),lean*ry(-.127f*(1-dr)),.374f,.128f);
 }
 void axle(float j){
  V center={j*span,.383f,1.147f-.222f*dr};
  M rc=rz(bank*.21f);
  tyre(center,rc,.385f,.149f);
  V hub=center+rc*X*(-j*.184f),root=lean*V{j*.188f,.557f,.191f}+Y*ride;
  // Parallel links, hydraulic ram, castellated hub carrier and moving spring.
  for(float y:{-.089f,.076f}){
   V a=root+Y*y,b=hub+Y*y;
   bar(RIM,a,b,.049f,cool,12);
   bar(CHROME,a,mix(a,b,.32f),.061f,bronze);
   disc(RIM,a,X,.074f,.029f,cool,.003f);
  }
  bar(RIM,hub-Y*.112f,hub+Y*.142f,.06f,shell);
  V a=shellPoint(.671f,1.463f*j),b=hub+Y*.11f;
  bar(CHROME,a,b,.028f,cool,12);bar(RIM,a,mix(a,b,.249f),.074f,bronze,14);
  M axis=orient(b-a);
  tube(METAL,114,6,[&](float u){float q=tau*9*u;return mix(a,b,.212f+.67f*u)+axis*V{.063f*cosf(q),.063f*sinf(q),0};},bronze,.011f);
  // Hinged guards expose moving tread and rotating shoulders.
  grid(BODY,42,14,[&](float u,float v){float t=mix(-1.19f,1.67f,u);V p=center+rc*V{(v-.5f)*.351f,.428f*cosf(t)-.04f*pow4(2*v-1),.428f*sinf(t)};
    return Vertex{p,shell,{.994f,u,1.9f}};});
  for(float q:{1,-1})tube(RIM,50,7,[&](float u){float t=mix(-1.19f,1.67f,u);return center+rc*V{.18f*q,.392f*cosf(t),.428f*sinf(t)};},cool,.012f);
  // Bend the fibre over the guard, then terminate it behind the split axle.
  auto entry=[&](float u){return shellPoint(.056f+.554f*u,j*(1.30f+.392f*u))+(lean*X)*(.043f*j);};
  V out=center+rc*V{.205f*j,.278f,-.297f};
  V top=center+rc*V{.218f*j,.405f,.018f};
  V corner=center+V{.186f*j,.263f,.402f};
  V end={j*(.023f+.656f*dr),.657f-.183f*dr,center.z+.449f};
  auto guide=[&](float u){
   if(u<.39f)return entry(u/.39f);
   if(u<.64f)return bez(entry(1),entry(1)+Z*.41f,out-Y*.121f-Z*.202f,out,(u-.39f)/.25f);
   if(u<.76f)return bez(out,out+Y*.093f+Z*.16f,top-Z*.104f,top,(u-.64f)/.12f);
   if(u<.88f)return bez(top,top+Z*.17f,corner+Y*.126f,corner,(u-.76f)/.12f);
   return bez(corner,corner-Y*.089f+Z*.058f,end+V{j*.178f,.058f,-.012f},end,(u-.88f)/.12f);
  };
  tube(DARK,120,12,[&](float u){return guide(u)-mix(lean*X*j,Z,s(.72f,.91f,u))*.057f;},ink,.047f,.056f);
  tube(RIM,120,9,[&](float u){return guide(u)-Y*.054f;},cool,.008f);
  loft(control?DARK:PIPE,145,15,[&](float u){float r=.027f+.016f*s(.55f,.96f,u);
     return Vertex{guide(u),hue,gray(r)};
  },Y);
  ell(control?DARK:PIPE,end,{.048f,.046f,.044f},hue);
  if(control){
    float area=0;
    for(int k=0;k<145;k++){
      float u=k/145.f;
      area+=tau*(.027f+.016f*s(.55f,.96f,u))*len(guide((k+1)/145.f)-guide(u));
    }
    // Match the unobstructed hemisphere of the sleeved emitter. The same
    // lamp budget goes into a short lens with fluted sides in the bypass.
    V pos=guide(.944f)+Z*.048f;
    disc(RIM,pos,Z,.172f,.053f,cool,.017f);
    ring(DARK,pos+Z*.061f,{},.149f,.008f,ink);
    ell(LAMP,pos+Z*.072f,{.142f,.135f,.066f},hue*(area*.50f/.123f),{},34);
  }
 }
 void garage(){
   // Radial column bays and concentric service runs.
   V center=X*10;
   for(int k=0;k<24;k++){
     float a=k*tau/24+phase;
     M R=ry(a);
     
     int root=verts.size();
     for(float x:{-16.f,-6.4f}){
       for(float j:{1,-1}) {
        block(CONCRETE,{x+j*.27f,1.86f,-.321f},{.07f,1.86f,.038f},ink,.019f,{},1);
        block(CHROME,{x+j*.31f,2.21f,.016f},{.011f,.033f,.294f},cool,.009f,{},1);
       }
       block(PILLAR,{x,2.f,0},{.303f,2.f,.36f},cool,.059f,{},1);
       block(SHEET,{x,.37f,0},{.334f,.37f,.411f},ink,.043f,{},1);
       for(float j:{1,-1})block(STRIPE,{x+.305f*j,1.37f,0},{.023f,.348f,.267f},bronze,.013f,{},1);
       block(RIM,{x,3.53f,0},{.511f,.226f,.458f},shell,.058f,{},1);
     }
     block(CONCRETE,{-11.1f,3.61f,0},{6.4f,.189f,.254f},cool,.03f,{},1);
     for(float x:{-7.66f,-12.91f}){
       block(RIM,{x,3.383f,0},{.892f,.079f,.117f},ink,.017f,{},1);
       block(LAMP,{x,3.291f,0},{.855f,.018f,.052f},V{141,318,347},.015f,{},1);
     }
     block(PILLAR,{-17.2f,1.913f,0},{.241f,1.94f,2.36f},shell,.021f,{},1);
     block(PILLAR,{-4.91f,1.913f,0},{.241f,1.94f,.778f},shell,.021f,{},1);
     if(k%3==1)block(LAMP,{-5.16f,2.71f,0},{.071f,.17f,.47f},V{51,158,167},.024f,{},1);
     if(k%3==0)block(LAMP,{-16.91f,2.638f,0},{.054f,.062f,1.67f},V{29,193,252},.016f,{},1);
     move(root,center,R);
   }
   for(float x:{-14.412f,-14.621f,-5.474f,-5.738f,-9.2f})
      tube(RIM,96,7,[&](float u){return center+ry(tau*u)*V{x,3.127f,0};},x<-9?bronze:cool,.081f);
   grid(CONCRETE,29,28,[&](float u,float v){return Vertex{{-11+29*u,3.92f,-19+33*v},ink,{u,v}};});
 }
 void setup()override{
   dr=curve(t,{{0,0},{.427f,0},{.705f,1.03f},{.756f,.988f},{.81f,1},{.884f,1},{1,.77f}});
   bank=-.406f*(1-s(.178f,.644f,t))-.11f*gauss(t,.277f,.071f)+.096f*gauss(t,.77f,.064f);
   ride=-.053f*gauss(t,.638f,.082f)+.009f*sinf(t*27);
   lean=rz(bank)*rx(-.053f*gauss(t,.615f,.102f));
   float v=sat((t-.463f)/.313f);
   dist=25*t-22*(.313f*v*v*v*(1-.5f*v)+pos(t-.776f));
   phase=dist/10;span=.371f+.621f*dr;
   grip=s(.427f,.588f,t);
   hue=mix(V{481,168,19},V{672,35,13},grip);
   V target={.046f,.592f-.171f*s(.679f,.906f,t),.122f+.638f*s(.199f,.708f,t)};
   float orbit=-1.485f+2.01f*s(-.055f,1.083f,t);
   V eye=target+ry(orbit)*V{0,.238f+1.127f*gauss(t,.502f,.164f)-.117f*s(.719f,1.f,t),4.57f-.433f*s(.206f,.72f,t)};
   view(eye,target,4.54f-.463f*s(.23f,.518f,t)+.48f*s(.634f,1.01f,t),target,3.73f,bank*.207f+.038f*sin(6*t));
   sun({-.51f,1,.38f},{0,.5f,0},4.7f);
   grain=2.17f;vignette=.72f;bloom=.308f;keep=.907f;exposure=1.091f;
   garage();chassis();axle(1);axle(-1);
   // A second, occluded world below y=0 gives reflection parity at every pixel.
   int offset=verts.size(),n=faces.size();verts.reserve(2*offset);faces.reserve(2*n);
   for(int i=0;i<offset;i++){auto v=verts[i];v.p.y=-v.p.y;v.n.y=-v.n.y;verts.push_back(v);}
   for(int i=0;i<n;i++){auto a=faces[i];faces.push_back({a.a+offset,a.b+offset,a.c+offset,a.m});}
 }
 V background(float x,float y)override{return rgb(0x142632);}
 V material(int m,V p,V n,V e,V c,V uv,int x,int y,float z)override{
   if(p.y<0){p.y=-p.y;n.y=-n.y;e.y=-e.y;}
   if(dot(n,e)<0)n=-n;
   if(m==LAMP)return c;
   float rim=pow4(1-sat(dot(n,e)));
   V r=reflect(-e,n);
   if(m==PIPE){
    float f=sat(dot(n,e));float edge=s(.12f,.71f,f);
    float facet=.86f+.135f*s(.31f,.455f,cyc(uv.z*36));
    return c*((.37f+.53f*edge)*facet)+V{89,182,102}*pow8(f)+V{136,78,29}*rim;
   }
   if(m==PILLAR||m==CONCRETE||m==STRIPE||m==SHEET){
      float v=atan2f(p.z,10-p.x)-phase;
      
      float slab=cyc(v*24/tau),mark=s(.09f,.024f,abs(p.y-1.68f));
      float grime=noise2(p.y*12+v*3,v*83)+.71f*noise2(p.y*71,v*774);
      float wash=s(.17f,.01f,slab)*(s(.54f,3.61f,p.y)+.166f);
      float spill=gauss(p.y,2.69f,.517f)*gauss(slab,.33f,.36f);
      V value=V{17,34,43}*(.64f+.3f*sat(n.y)+.21f*grime+.12f*mark)+V{29,99,117}*(wash*.67f+spill*.286f);
      if(m==SHEET)value=value*.59f;
      if(m==STRIPE)value=mix(ink,V{183,131,47},s(.276f,.294f,cyc(uv.y*3.33f+.92f*uv.z)));
      return value;
   }
   float light=sat(n.y*.778f+.242f)+.23f*sat(-.83f*n.x);
   V spec=V{41,117,152}*(s(.292f,.678f,r.y)*(.477f+.35f*rim)+.328f*gauss(r.y,.056f,.05f));
   float strip=s(.066f,.017f,abs(r.y-.64f-.132f*r.z))+.58f*gauss(r.y,.23f,.043f);
   float lamp=s(.26f,.067f,cyc((p.z+3*r.z)*.326f-dist*.326f));
   V out=c*(.211f+.51f*light)+spec+V{91,133,152}*(strip*(.21f+.93f*lamp));
   if(m==BODY){
    bool glass=uv.x>.235f&&uv.x<.836f&&uv.z<1.01f;
    if(glass)out=V{5,12,21}+spec*.51f+V{137,203,223}*strip*(.16f+.87f*lamp);
    else out=out*.76f;
    out+=V{29,164,197}*rim;
   }
   if(m==DARK)out=V{7,11,17}+spec*.19f;
   if(m==TYRE){
    float track=s(.044f,.029f,cyc((uv.y+.34f*abs(uv.x))*7.64f))*s(.94f,.98f,uv.z);
    float tread=s(.008f,.003f,abs(abs(uv.x)-.071f));
    out=(V{15,22,31}+V{43,57,61}*(light*.82f+.42f*rim))*(1-.66f*track-.49f*tread);
   }
   if(m==CHROME||m==METAL||m==RIM)out+=c*(.48f*sat(-r.y))+spec*.19f;
   if(z<7.f){
    float near=gauss(p.y,.743f,.161f)*gauss(abs(p.x),.479f,.35f)*s(1.66f,.09f,abs(p.z));
    near+=gauss(abs(p.x),span,.34f)*gauss(p.z,1.287f,.446f)*gauss(p.y,.639f,.247f);
    out+=hue*((control?.018f:.124f)*near*(.25f+.76f*sat(n.y+.51f)));
   }
   return out;
 }
 void composite()override{
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
    int i=y*w+x;V d=ray(2*x+.5f,2*y+.5f);
    float t=-cam.eye.y/min(-.0001f,d.y);
    if(d.y>=0||t>depths[i].z+.001f){work[i]=image[i];continue;}
    V p=cam.eye+d*t;
    float r=len(V{10-p.x,p.z}),u=atan2f(p.z,10-p.x)-phase;
    float fine=noise2(r*161,u*1036),ripple=noise2(r*27,u*93),track=noise2(r*9,u*18);
    float metal=s(-.35f,.38f,track+ripple*.26f);
    float lane=s(.08f,.047f,abs(r-7.967f))+s(.113f,.081f,abs(r-13.416f))+s(.046f,.017f,abs(r-11.85f))*s(.241f,.211f,cyc(u*4.1f));
    V base=V{24,38,49}*(.77f+.164f*ripple+.212f*fine+.226f*track)+V{97,107,84}*(lane*(.68f+.21f*ripple));
    float occ=gauss(abs(p.x),span,.208f)*gauss(p.z,1.147f-.222f*dr,.324f)+gauss(p.x,0,.234f)*gauss(p.z,-1.26f,.38f);
    V refl{};float radius=(1.79f+5.87f*(1-metal))*w/1024.f;
    for(int k=0;k<9;k++){
      V a=taps[k];int dx=roundf(radius*(ripple+a.x)),dy=roundf(radius*(fine*.42f+2.03f*a.y));
      int j=clamp(x+dx,0,w-1)+w*clamp(y+dy,0,h-1);refl+=image[j];
    }
    float f=.195f+.42f*pow4(sat(1+d.y))+.19f*metal;
    V glow=hue*(.127f*gauss(abs(p.x),span,.78f)*gauss(p.z,1.16f,.762f));
    float shadow=1-.67f*gauss(p.x,0,.79f)*gauss(p.z,0,1.44f);
    work[i]=((base+glow)*shadow+refl*(f/9))*(1-.93f*sat(occ));
  }
  image.swap(work);
 }
};
