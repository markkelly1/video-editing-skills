// Out on a Limb • a circus escape on a model railway board.
namespace timber{
V umber=rgb(0x69301e),mid=rgb(0xb55725),fox=rgb(0xc57837),pale=rgb(0xffce81),smoke=rgb(0x1a1122),red=rgb(0xd22e39),cream=rgb(0xffefa1),steel=rgb(0x354873),stone=rgb(0x7183a6),grass=rgb(0x45664d),green=rgb(0x14785c);
V lamp={1.59f,2.01f,3.9f};
V target(float f){return {-5.24f+5.87f*s(-8,43,f)-.539f*s(49,79,f)+.619f*s(88,141,f),1.01f+.373f*sin(f*.058f),0};}
struct Act{
 float f,step,halt,lift,alarm,reach,twist,snap,hunch,see,fall;
 V hip,heart,skull,paw[2],tree,socket;
 M H,Q,body;
 Act(float f):f(f){
   step=arc(10,28,f)+arc(28,47,f)+arc(46,69,f);
   halt=s(47,71,f);lift=s(74,97,f);
   alarm=pulse(86,99,109,139,f);
   reach=s(59,73,f);
   twist=pulse(100,106,115,127,f)*sinf(.664f*f);
   snap=ringdown(f-92,.117f,.549f);
   see=s(91,112,f);fall=s(113,138,f);
   hunch=.118f*alarm-.107f*fall-.039f*snap;
   float x=-1.73f+1.741f*s(5,71,f)-.131f*lift;
   hip={x,.752f+.091f*step-.132f*pulse(65,73,74,81,f)+.03f*sinf(f*.141f)+hunch,.048f-.081f*lift};
   body=ry(-.43f)*rz(-.131f-.057f*step+.287f*lift-.241f*fall+.041f*twist);
   heart=hip+body*Y*.509f;
   H=ry(-.55f-.29f*s(31,64,f)+.189f*see)*rz(.081f+.116f*alarm-.716f*see+.067f*sinf(f*.176f)-.081f*snap);
   skull=heart+body*V{.097f,.374f,0}+V{.038f*fall,-.057f*see,0};
   paw[0]={-1.911f+.773f*s(8,28,f)+1.307f*s(47,68,f),.116f+.369f*arc(8,28,f)+.36f*arc(47,68,f)+.601f*lift+.047f*twist,.216f+.086f*lift};
   paw[0].x+=.232f*lift+.073f*twist;
   paw[1]={-1.471f+1.251f*s(27,49,f),.117f+.371f*arc(27,49,f),-.246f};
   socket={.586f,.008f,.403f};
   tree=socket+(paw[0]-V{.169f,.116f,.216f})*s(70,75,f);
   Q=rz(-.42f*lift+.126f*snap+.343f*twist+.156f*fall)*ry(.67f*lift);
 }
};
void flock(Stage&d,V p,M R,V ext,V colour,int count,int seed,float nap=1){
 // A dyed underfelt carries the same directional tufts from root to tip.
 d.globe(HIDE,28,19,[&](V q,float u,float v){
  V a=q*ext;
  return Vertex{p+R*a,colour*(.96f+.12f*noise(q*8)),q};
 });
 for(int i=0;i<count;i++){
  uint32_t k=seed+247*i;
  float a=tau*rnd(k+1),h=bipolar(k+2),r=sqrtf(1-h*h);
  V n={r*cosf(a),h,r*sinf(a)};
  V world=R*n;
  if(dot(world,norm(d.cam.eye-p))<-.41f)continue;
  V q=n*ext;
  V base=p+R*(q*.991f);
  V tangent=norm(cross(n,{.133f,-1,.021f}));
  V dir=norm(n*.91f-Y*1.13f+(tangent*bipolar(k+3)*.432f));
  V end=p+R*(q+dir*((.009f+.037f*rnd(k+4))*nap));
  V w=R*tangent*((.002f+.005f*rnd(k+5))*nap);
  V hue=colour*(.821f+.393f*rnd(k+6));
  int j=d.verts.size();
  d.verts.push_back({base-w,hue,q,world});
  d.verts.push_back({base+w,hue,q,world});
  d.verts.push_back({end,hue*1.16f,q,world});
  d.faces.push_back({j,j+1,j+2,HAIR});
 }
}
void animal(Stage&d,Act&b){
 float f=b.f;
 M H=b.H,R=b.body;
 V head=b.skull;
 auto P=[&](V p){return head+H*p;};
 flock(d,b.hip+R.y*.272f,R,{.449f,.624f,.412f},mid,5100,7881,1.19f);
 flock(d,b.hip+R*V{.327f,.254f,.039f},R,{.151f,.427f,.341f},fox,1200,1583,.76f);
 flock(d,b.hip-R.x*.412f,R,{.134f,.144f,.149f},mid,350,87,.81f);
 for(int i=0;i<2;i++){
   float side=i?-1:1;
   V hip=b.hip+R*V{0,.076f,.199f*side};
   V foot=b.paw[i],ankle=foot+V{-.074f,.086f,0};
   V knee=ik(hip,ankle,.422f,.375f,{.71f,.162f,.577f*side});
   auto limb=[&](V a,V c,float w,float h,int seed){
    M A=aimY(a-c);
    flock(d,mix(a,c,.5f),A,{w,len(a-c)*.562f+h,w*.91f},mid,977,seed,.871f);
   };
   limb(hip,knee,.174f,.092f,173*i+755);
   limb(knee,ankle,.127f,.061f,i+11);
   M B=ry(-.134f+side*.031f)*rz(.221f*b.step-.211f*b.lift*(i==0));
   flock(d,foot,B,{.264f,.12f,.167f},umber,611,835+i,.699f);
   for(int j=-1;j<=1;j++){
     V p=foot+B*V{.184f-.021f*abs(j),.022f,.079f*j};
     d.ell(HIDE,p,{.102f,.078f,.049f},mid,B,13);
     d.ell(MATTE,p+B*V{.088f,.004f,0},{.033f,.024f,.018f},cream,B,8);
   }
   V shoulder=b.heart+R*V{0,.011f,.336f*side};
   V fore=shoulder+V{.411f+.131f*b.alarm-.16f*b.fall,-.217f+.397f*b.alarm+.097f*sin(.217f*f+side*1.5f)+.097f*b.fall,.172f*side};
   if(i==0)fore+=V{-.474f,.017f,.329f}*b.see;
   V elbow=ik(shoulder,fore,.361f,.379f,{-.425f,-.611f,.628f*side});
   limb(shoulder,elbow,.131f,.063f,i+23);
   limb(elbow,fore,.146f,.069f,i+407);
   flock(d,fore,H,{.161f,.167f,.135f},umber,432,i+4322,.747f);
   d.ell(HIDE,fore+V{.082f,-.049f,.091f},{.094f,.081f,.043f},fox,H,12);
   for(int j=-1;j<=1;j++){
     V tip=fore+V{.093f+.023f*j,.085f-.057f*j,.071f};
     d.ell(MATTE,tip,gray(.032f),pale,H,9);
   }
 }
 // Starched concertina ruff with a satin bow and a tiny brass bell.
 V collar=b.heart+R.y*.171f;
 d.grid(CLOTH,97,12,[&](float u,float v){
   float a=tau*u,r=.177f+.312f*v;
   V q={r*cosf(a),.071f*cosf(a*16)*v-.036f*v,r*sinf(a)};
   return Vertex{collar+R*q,v>.81f?cream:(int(u*16)%2?red:rgb(0x971732)),q};
 },true);
 d.ell(GOLD,collar+R*V{.452f,-.099f,0},gray(.071f),cream);
 flock(d,head,H,{.379f,.363f,.39f},mid,4207,121);
 for(float side:{-1.f,1.f}){
   M A=H*ry(-.351f*side);
   V ear=P({-.094f,.253f,.29f*side});
   flock(d,ear,A,{.114f,.163f,.161f},umber,541,57+int(side),.77f);
   d.ell(HIDE,ear+A.x*.081f,{.053f,.104f,.104f},fox,A,15);
 }
 V muzzle=P({.329f,-.074f,0});
 flock(d,muzzle,H,{.211f,.155f,.209f},pale,672,908,.47f);
 d.ell(GLAZE,P({.501f,-.012f,0}),{.081f,.064f,.11f},smoke,H,24);
 float open=1-max(pulse(47,50,52,55,f),pulse(96,98,100,104,f));
 for(float side:{-1.f,1.f}){
   V eye=P({.292f,.083f,.225f*side});
   M E=H*ry(-side*.66f);
   d.ell(HIDE,eye,{.047f,.102f,.089f},umber,E,19);
   d.ell(GLAZE,eye+E.x*.018f,{.063f,.077f*open+.007f,.062f},smoke,E,21);
   d.ell(BRIGHT,eye+E*V{.072f,.037f*open,.013f},gray(.016f*open+.001f),white*1.21f,E,9);
   d.ell(HIDE,eye+E*V{-.03f,.117f+.027f*b.alarm,.01f},{.024f,.022f,.061f},umber,E*rx(side*.267f),12);
   d.path(MATTE,P({.537f,-.058f,0}),P({.534f,-.121f,.039f*side}),P({.462f,-.167f,.114f*side}),P({.424f,-.129f,.172f*side}),.009f,.006f,smoke,13,6);
 }
 d.ell(HIDE,P({.444f,-.172f,0}),V{.04f,.012f+.037f*b.alarm,.073f},smoke,H,13);
 M cap=H*rz(.319f+.156f*b.snap);
 V crown=P({.018f,.316f,-.043f});
 d.turn(CLOTH,crown,cap,22,15,[&](float v){
    V q=keys<V>({{.225f,0,0},{.224f,.034f,0},{.148f,.043f,0},{.147f,.116f,0},{.181f,.254f,0},{0,.259f,0}},v);
    return Vertex{q,v>.4f&&v<.59f?red:smoke,q};
 });
 d.ring(GOLD,crown+cap.y*.031f,cap*rx(.5f*pi),.217f,.011f,cream,27,6);
 d.ell(GOLD,crown+cap*V{.131f,.097f,.091f},gray(.026f),cream);
}
void pine(Stage&d,V p,float scale,M R,int seed,bool hero=false){
 d.bar(WOOD,p-R.y*(.085f*scale),p+R.y*(.912f*scale),.026f*scale,umber,7,.009f*scale);
 for(int i=0;i<(hero?36:16);i++){
   float a=i*2.45f+seed,z=i/(hero?36.f:16.f);
   V axis=R*V{cos(a),0,sin(a)},base=p+R.y*((.206f+.761f*z)*scale);
   V tip=base+(axis*((.241f-.177f*z)*(.8f+.37f*rnd(17*i+seed)))-R.y*.087f)*scale;
   d.bar(WOOD,base,tip,.009f*scale,grass,5,.002f*scale);
   for(int b=0;b<(hero?5:2);b++){
     float u=b/(hero?4.f:1.f);
     V q=mix(base,tip,u)+R.y*(.054f*scale);
     V color=mix(green,grass,.31f+.41f*rnd(13*i+b));
     float r=scale*(.092f-.039f*z-.022f*u);
     d.ell(LEAF,q,V{r,1.31f*r,.93f*r},color,R*rz(.411f*sin(i+a)),hero?8:5,.306f);
   }
 }
 d.ell(LEAF,p+R.y*(.963f*scale),V{.058f,.114f,.071f}*scale,grass,R,8,.207f);
}
void terrain(Stage&d,Act&b){
 V hole=b.socket;
 d.grid(FLOUR,80,47,[&](float u,float v){
   V p={9.22f*u-4.61f,0,7.43f*v-4.376f};
   p.y=.022f*noise(p*5)+.011f*noise(p*17);
   return Vertex{p,grass,p};
 });
 d.ell(WOOD,hole,{.163f,.038f,.164f},umber,{},24,.111f);
 d.ell(MATTE,hole+Y*.023f,{.123f,.025f,.127f},smoke,{},23);
 d.ring(WOOD,hole+Y*.027f,rx(.5f*pi),.117f,.019f,fox,25,6);
 pine(d,b.tree,.818f,b.Q,851,true);
 // A low wire branch catches behind the claw. Its bend consumes the extra
 // distance from the root as the tree leans out under its own weight.
 V twig=b.tree+b.Q*Y*.191f;
 V snag=mix(b.socket+V{-.158f,.069f,-.102f},b.paw[0]+V{.219f,.073f,.007f},s(62,70,b.f));
 d.path(WOOD,twig,twig-X*.144f,snag+Y*.011f,snag,.017f,.007f,umber,9,6);
 for(int j=0;j<5;j++){
   V q=mix(snag,twig,j*.215f)+Y*.015f;
   d.ell(LEAF,q,{.048f,.059f,.041f},green,b.Q,7,.117f);
 }
 d.bar(WOOD,b.tree-b.Q.y*.117f,b.tree+b.Q.y*.081f,.059f,umber,9,.029f);
 for(int i=0;i<21;i++){
   float t=i*2.41f;
   V q=b.tree+b.Q*V{.049f*cosf(t),-.048f,.053f*sinf(t)};
   d.path(WOOD,q,q+b.Q.y*.021f,q+b.Q*V{.11f*cos(t),-.023f,.101f*sin(t)},q+b.Q*V{.127f*cos(t),-.137f*rnd(i),.087f*sin(t)},.012f,.002f,fox,6,4);
 }
 for(int i=0;i<24;i++){
   float x=3.04f*bipolar(i*93+9),z=-.587f-1.76f*rnd(i*73);
   pine(d,{x,0,z},.391f+.72f*rnd(i+7),{},i);
 }
 for(int i=0;i<7;i++){
   float x=-2.136f+.144f*i;
   pine(d,{x,0,1.512f+.314f*bipolar(i+11)},.339f+.216f*rnd(i+22),{},i+45);
 }
 for(int i=0;i<365;i++){
   V p={3.118f*bipolar(i*7+11),.013f,1.57f*bipolar(i*7+8)};
   if(len2(p-hole)<.051f)continue;
   V q=V{.061f,.046f,.043f}*(.17f+.933f*rnd(i*7+7));
   d.ell(FLOUR,p,q,mix(grass,stone,rnd(i+13)),ry(i),6,.173f);
 }
}
void hold(Stage&d,float f){
 // Mortared courses. The running bond registration varies between the towers.
 for(int i=0;i<2;i++){
   V p=i?V{2.187f,0,-.711f}:V{-1.819f,0,.973f};
   float radius=i?.713f:.623f;
   int courses=i?13:12;
   d.bar(MATTE,p,p+Y*(courses*.176f),radius-.051f,steel,15);
   for(int j=0;j<=courses;j++)for(int k=0;k<14;k++){
     if(j==courses&&k%2==1)continue;
     float a=tau*(k+(j%2)*.5f)/14;
     M R=ry(a);
     V q=p+Y*(.092f+.176f*j)+R.z*(radius+.016f*bipolar(141*j+k));
     V c=mix(steel,stone,.537f+.379f*bipolar(313*j+k));
     d.box(CRUMB,q,{.223f*radius,.084f,.113f},c,R*rz(.019f*bipolar(j*23+k)));
     if(j==courses-1||j==2)d.box(CRUMB,q+R.z*.041f,{.226f*radius,.079f,.111f},stone,R);
   }
   for(int j=0;j<3;j++){
    M Q=ry(-.874f+j*.89f);
    V window=p+Y*1.444f+Q.z*(radius+.169f);
    d.box(WOOD,window,{.092f,.212f,.024f},umber,Q);
    d.box(BRIGHT,window+Q.z*.024f,{.057f,.184f,.01f},rgb(0xffa44d)*1.34f,Q);
    d.box(CRUMB,window-Y*.208f,{.124f,.031f,.071f},stone,Q);
   }
   d.bar(WOOD,p+Y*(courses*.176f),p+Y*(courses*.176f+.919f),.018f,umber,6);
   d.grid(CLOTH,15,5,[&](float u,float v){
     V q={u*.617f*(1-.251f*abs(2*v-1)),courses*.176f+.671f+v*.221f,.097f*sin(5*u-.122f*f)*u};
     return Vertex{p+q,u<.283f?cream:red,q};
   });
 }
 for(int i=-16;i<16;i++)for(int j=0;j<17;j++){
   V p={.349f*(i+.5f*(j%2)),.099f+.189f*j,-2.841f+.017f*bipolar(j*27+i)};
   if(j==16&&i%2)continue;
   d.box(CRUMB,p,{.171f,.093f,.162f},mix(stone,steel,.151f+.63f*rnd(i*36+j)),rz(.028f*bipolar(j*79+i)));
   if(i%4==0&&j>0&&j%5==0){
    d.box(WOOD,p+Z*.147f,{.087f,.169f,.051f},umber);
    d.box(BRIGHT,p+Z*.201f,{.052f,.131f,.017f},rgb(0xff902b)*1.69f);
   }
 }
 for(int i=-7;i<7;i++){
   float x=i*.815f;
   V p={x,0,-4.521f};
   d.box(CRUMB,p+Y*1.602f,{.397f,1.791f,.466f},stone);
   d.bar(TILE,p+Y*3.356f,p+Y*(4.354f+.401f*rnd(i*11+3)),.684f,red,6,.026f);
 }
}
}
V cSky(Stage&d,float x,float y){
 V v=d.ray(x,y);
 return mix(rgb(0x305482),rgb(0x060e2d),s(-.521f,.314f,v.y));
}
V cShade(Stage&d,int m,V p,V n,V eye,V c,V uv,int x,int y,float z){
 using namespace timber;
 V v=p-lamp;
 V axis=-d.lamp;
 float dist=dot(axis,v);
 float circle=dot(v,v)-dist*dist;
 float cone=mix(.063f,.133f,s(17,39,d.frame));float spot=s(cone*dist*dist,.77f*cone*dist*dist,circle);
 float nl=dot(d.lamp,n);
 float sh=spot>.01f?d.shade(p,n):0;
 float shadow=spot*sh;
 float spec=pow16(sat(dot(n,norm(d.lamp+eye))));
 float edge=pow4(1-sat(dot(n,eye)));
 float fluff=0;
 if(m==CRUMB||m==FLOUR||m==LEAF){
   float tooth=noise(p*84),patch=noise(p*21);
   c=c*(1+.176f*tooth+.146f*patch);
   nl+=.211f*tooth;
 }
 if(m==HIDE){
   float a=noise(uv*V{59,31,61}),b=noise(uv*119);
   c=c*(1+.166f*a+.081f*b);
   fluff=.093f;
 }
 if(m==HAIR||m==CLOTH)fluff=.081f;
 float oc=(m==FLOUR||m==HIDE||m==LEAF)?d.ao(x,y,n,z):1;
 float blue=sat(dot(n,norm(V{-.441f,.686f,-.681f})));
 V ambient=V{.093f,.196f,.387f}+V{.171f,.354f,.517f}*sq(blue);
 V key=V{1.383f,.969f,.511f}*(shadow*(.181f+.891f*sat(nl)));
 V lit=c*sqrt3(ambient+key)*oc;
 lit+=V{1,.721f,.426f}*(shadow*spec*(m==GOLD||m==GLAZE?324:13));
 lit+=V{.421f,.792f,1.1f}*(blue*edge*(8+303*fluff));
 if(m==GLAZE)lit+=V{.81f,.92f,1}*(pow16(sat(dot(n,norm(V{-.681f,.72f,.36f}+eye))))*101);
 return mix(lit,rgb(0x192941),s(1.34f,5.121f,z-d.focus)*.446f);
}
void cScene(Stage&d){
 using namespace timber;
 float f=d.frame;
 Act b(f);
 float slide=s(-12,43,f),pan=s(34,98,f),look=s(83,124,f);
 V targetPoint={-1.598f+1.272f*slide+.604f*pan,1.268f-.059f*pan-.033f*look,.141f};
 V eye={-3.861f+4.361f*slide+.951f*look,1.369f+.484f*pan+.799f*look,5.21f-.317f*slide+.241f*look};
 V focus=mix(V{-1.716f,1.341f,1.624f},b.skull+Z*.23f,s(13,41,f));
 focus=mix(focus,b.tree+Y*.165f,s(83,103,f));
 d.view(eye,targetPoint,5.571f-.587f*slide-.102f*look,focus,control?0:49,.031f-.054f*slide);
 d.keep=.182f;d.grain=1.55f;d.exposure=1.082f;d.vignette=.576f;d.bloom=.139f;
 d.sun(lamp-timber::target(f),{0,1.421f,-.736f},8.296f);d.softness=.029f;
 hold(d,f);terrain(d,b);animal(d,b);
}
void cFinish(Stage&d){
 // Integrate dust only along the portion of each camera ray in front of the nearest solid.
 using namespace timber;
 float flare=.067f+.194f*s(63,13,d.frame);
 float cone=mix(.063f,.133f,s(17,39,d.frame));
 V origin=d.cam.eye-lamp;
 for(int y=0;y<d.h;y++)for(int x=0;x<d.w;x++){
   V ray=d.ray(2*x,2*y);
   float end=min(11.f,d.depths[y*d.w+x].z/max(.11f,-dot(ray,d.cam.axes.z)));
   V axis=-d.lamp;
   float a=dot(origin,axis),b=dot(ray,axis);
   float A=1-(1+cone)*b*b,B=dot(origin,ray)-(1+cone)*a*b,C=len2(origin)-(1+cone)*a*a;
   float delta=B*B-A*C;
   float coverage=0;
   if(delta>0&&abs(A)>.00001f){
     float r=sqrtf(delta),lo=(-B-r)/A,hi=(-B+r)/A;
     float depth=b>0?max(0.f,-a/b):0;
     float start=clamp(depth,0.f,end);
     if(A>0)coverage=max(0.f,min(end,hi)-max(start,lo));
     else coverage=max(0.f,min(end,hi)-start)+max(0.f,end-max(start,lo));
   }
   float k=sat(.353f*coverage)*flare;
   d.image[y*d.w+x]=mix(d.image[y*d.w+x],rgb(0xffe6a3),k);
 }
}
