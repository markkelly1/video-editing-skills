#pragma once
// Compressed charcoal dragged under pressure across a plane. The first
// edge deposits a bar of dense pigment. Dust catches in the last fifth.
struct Bucket {
 Paint &p;
 float f,drop,curl,rise,reach,strike,twist,pan;
 Pose bed,shovel;
 V origin={-6.11f,0,-.43f},key=unit(V(.61f,.86f,-.27f));
 V pivot,elbow;
 V coal=rgb(0x100f17),bone=rgb(0xfffae9);
 Bucket(Paint &p,float t):p(p),f(t*143){}
 V ink(float x){
  return mix(coal,bone,x)+V(.024f,.004f,-.012f)*(x*(1-x)*4);
 }
 // Work in coordinates of the face and perspective-correct them before
 // stamping. Pressure, cut edges and tooth travel with each flying stone.
 inline static float square(float x,float y,float tooth){
  int i=int(floorf(y));
  float s=sn(i*27011u),r=y-i;
  x=x*(1+.294f*s)+s*4.3f;
  int j=int(floorf(x));
  float start=x-j;
  U h=i*2607u+j;
  float pressure=sn(h),side=sn(h+10007u);
  float edge=r+side*(start-.53f)*.076f;
  float drag=.268f-.693f*start+.64f*pressure-.18f*s;
  if(start<.112f+.031f*side)drag+=.52f;
  if(start>.668f)drag-=(start-.668f)*(2.438f*tooth+.991f);
  if(edge<.054f+.024f*tooth)drag+=.51f;
  if(edge>.874f+.049f*tooth)drag-=.53f;
  return drag;
 }
 V rub(float x,float y,float tone){
  float tooth=sn(int(floorf(x*97.6f))*29703u+int(floorf(y*311)));
  float x1=x*1.29f+.047f*y,y1=y*5.88f-.32f*x;
  float a=square(x1,y1,tooth);
  float b=square(x1*3.81f+y*.21f,y1*3.29f+x*.64f,tooth);
  float scruff=sn(int(floorf(x*4.17f))*17569u+int(floorf(y*103.16f)));
  float pigment=(.98f*a+.48f*b+.29f*scruff+.21f*tooth+.237f);
  float k=.06f+.322f*tone*(1.f-tone);
  float v=tone-k*pigment;
  v+=.114f*max(0.f,-b*tooth-.52f);
  return ink(v);
 }
 void face(V a,V b,V c,V d,float tone,U h,float scale=1,float light=1,V axis={}){
  V n=unit(cross(b-a,c-a)),u=dot(axis,axis)>.5f?axis:unit(b-a),v=cross(n,u);
  if(dot(n,p.eye-a)<0)n=-n;
  tone+=light*((.052f+.157f*tone)*dot(n,key)-.016f);
  tone=clamp(tone,.008f,1.077f);
  if(p.control){V o=ink(tone);p.quad({a,o},{b,o},{c,o},{d,o});return;}
  float slant=.197f*sn(h+145u),offset=rnd(h+69)*38,offset2=rnd(h+73)*13;
  V ax=(u+v*slant)/scale,ay=(v-u*slant)/scale;
  auto pt=[&](V x){
   V q=p.project(x);
   return SVert{q,V((dot(x-a,ax)+offset)*q.z,(dot(x-a,ay)+offset2)*q.z)};
  };
  auto shade=[&](int,V uv,Pixel,float z){
   float w=1/z;return rub(uv.x*w,uv.y*w,tone);
  };
  auto i=pt(a),j=pt(b),k=pt(c),l=pt(d);
  p.draw(i,j,k,shade);
  if(dot(d-a,d-a)>1.e-11f)p.draw(i,k,l,shade);
 }
 void triangle(V a,V b,V c,float tone,U h,float scale=1,float light=1){face(a,b,c,a,tone,h,scale,light);}
 void slash(V a,V b,float r,float tone,U h,float weight=1){
  if(p.control)return;
  V delta=b-a,n=unit(cross(delta,p.eye-a));
  for(int k=0;k<4;k++){
   V s=a+n*(r*sn(h+17*k))+delta*(.039f*sn(h+301*k));
   V e=b+n*(r*sn(h+31*k))+delta*(.071f*sn(h+947*k));
   p.line(s,e,r*(.21f+.41f*rnd(h+48*k)),ink(tone),weight*.66f,.00097f);
  }
 }
 void block(Pose Q,V size,float tone,U h,float scale=1){
  V x=Q.x*size.x,y=Q.y*size.y,z=Q.z*size.z;
  for(auto arr:{array<V,3>{x,y,z},array<V,3>{y,z,x},array<V,3>{z,x,y}}){
   auto [u,v,w]=arr;
   V a=Q.o+w*(dot(w,p.eye-Q.o)>0?1.f:-1.f);
   face(a-u-v,a+u-v,a+u+v,a-u+v,tone,h+=7,scale);
  }
 }
 void block(Pose Q,V center,V size,float tone,U h,float scale=1){block(Q.translate(center),size,tone,h,scale);}
 void pin(V a,V b,float r,float tone,U h,float size=1,int count=16,float end=1){
  V l=unit(b-a),u=normal(l),v=cross(u,l);
  for(int i=0;i<count;i++){
   float n0=TAU*i/count,n1=TAU*(i+1)/count;
   V c=(u*cosf(n0)+v*sinf(n0))*r,d=(u*cosf(n1)+v*sinf(n1))*r;
   float light=sat(dot(unit(c+d),key));
   face(a+c,b+c*end,b+d*end,a+d,tone*(.83f+.29f*light)+.053f*q8(light),h+91*i,size);
   triangle(a,a+c,a+d,tone*.73f,h,size);
   triangle(b,b+c*end,b+d*end,tone*.79f,h,size);
  }
 }
 void axle(Pose Q,float r,float w,U h){
  pin(Q(0,0,-w),Q(0,0,w),r,.21f,h,.77f,21);
  V c=Q(0,0,w);
  pin(c,c+Q.z*.039f,r*.81f,.67f,h+1,.38f,21);
  pin(c+Q.z*.039f,c+Q.z*.058f,r*.716f,.137f,h+2,.38f,21);
  pin(c+Q.z*.058f,c+Q.z*.082f,r*.32f,.61f,h+3,.46f,7);
  for(int j=0;j<6;j++){
   float t=TAU*j/6;V offset=Q.z*.061f+(Q.x*cosf(t)+Q.y*sinf(t))*r*.516f;
   p.disk(c+offset,Q.x*r*.063f,Q.y*r*.063f,ink(.72f),7);
  }
 }
 Pose join(Pose Q,V a,V b){
  V x=unit(b-a),y=unit(cross(Q.z,x));return {(a+b)*.5f,x,y,Q.z};
 }
 void beam(Pose Q,V a,V b,float w,float z,float tone,U h){
  float l=len(b-a)*.5f;
  Pose P=join(Q,a,b);
  block(P,{l,w,z},tone,h);
  block(P,{0,w*.959f,0},{l*1.003f,w*.054f,z*1.072f},tone+.143f,h+33);
  block(P,{0,-w*.959f,0},{l*1.003f,w*.062f,z*1.033f},tone-.047f,h+34);
  face(P(-l*.97f,-w*.67f,z*1.008f),P(l*.83f,-w*.67f,z*1.008f),P(l*.94f,w*.47f,z*1.008f),P(-l*.81f,w*.73f,z*1.008f),tone*.67f,h+19,.67f);
  slash(P(-l,w,z),P(l,w,z),.013f,.99f,h);
 }
 void ram(V a,V b,float r,U h){
  V u=unit(b-a);
  V c=a+u*min(1.494f,len(b-a)*.78f);
  pin(a,c,r,.27f,h,.39f);
  pin(c-u*.091f,c+u*.039f,r*1.11f,.067f,h+2,.32f);
  pin(c,b,r*.66f,.71f,h+3,.45f);
  pin(mix(c,b,.886f),b,r*.86f,.216f,h+4,.44f);
  slash(c+bed.z*(r*.666f),b+bed.z*(r*.666f),.015f,1,h);
 }
 void prism(Pose Q,const vector<V>& shape,float near,float far,float front,float side,U h,float scale=1){
  int count=shape.size();V centre;
  for(V q:shape)centre+=q;
  centre=centre/count;
  for(float z:{far,near}){
   V mid=Q(centre+Z*z);
   for(int i=0;i<count;i++){
    V a=Q(shape[i]+Z*z),b=Q(shape[(i+1)%count]+Z*z);
    face(mid,a,b,mid,front,h,scale,1,Q.x);
    if(z==near){
     face(a,b,b+Q.z*(far-near),a+Q.z*(far-near),side,h+46*i,scale);
     slash(a,b,.0072f,front+.21f,h+16*i);
    }
   }
  }
 }
 void jaw(){
  const vector<V> section={{-.996f,-1.641f},{.56f,-1.656f},{.986f,-1.578f},{1.361f,-1.29f},
   {1.527f,-.924f},{1.586f,-.46f},{1.568f,-.182f},{1.411f,.026f},{.949f,.149f},{.037f,.146f},{-.337f,-.039f},{-.665f,-.71f}};
  Pose S=shovel;
  for(int i=0;i<10;i++){
   V a=section[i],b=section[i+1],n=unit(cross(b-a,Z))*.061f;
   prism(S,{a+n,b+n,b-n,a-n},1.671f,-1.671f,.108f,.059f+.017f*sn(107*i),i+14,.71f);
  }
  for(float s:{-1.f,1.f}){
   Pose Q=S.translate({0,0,s*1.648f});
   prism(Q,section,.068f,-.068f,.132f,.241f,327,.99f);
   Pose R=Q.translate({0,0,s*.079f});
   prism(R,{{-.904f,-1.592f},{-.458f,-1.481f},{.373f,-.066f},{-.264f,-.163f}},.019f,-.019f,.064f,.41f,73);
   prism(R,{{.397f,-.149f},{1.462f,-.259f},{1.409f,-.929f},{1.151f,-1.351f},{-.303f,-1.501f}},.017f,-.017f,.036f,.51f,23);
   for(int j=0;j<3;j++){
    V a=R(-.177f+j*.34f,-1.487f,.027f*s),b=R(.482f+j*.34f,-.294f,.027f*s);
    beam(Q,a,b,.034f,.049f,.171f,36+j*4);
   }
   for(int i=0;i<6;i++){
    V pt=mix(R(-.853f,-1.513f,.019f*s),R(-.19f,-.204f,.019f*s),float(i)/5);
    pin(pt,pt+Q.z*(s*.039f),.046f,.49f,76+i,.57f,6);
   }
   for(int i=0;i<7;i++){
    V a=R(section[i]+Z*(.026f*s)),b=R(section[i+1]+Z*(.026f*s));
    beam(R,a,b,.043f,.029f,.22f,72+i);
   }
   axle(R.translate({.021f,-.097f,0}),.209f,.039f,206);
   Pose VQ=S.translate({0,0,.541f*s});
   prism(VQ,{{-.341f,-.127f},{1.004f,.026f},{.789f,.502f},{.394f,.732f},{-.027f,.187f}},.081f,-.081f,.099f,.29f,91);
  }
  // Five strips of wear steel run up the curved heel.
  for(int k=-2;k<=2;k++){
   for(int j=0;j<=6;j++){
    V t=unit(cross(section[j+1]-section[j],Z));
    V a=S(section[j]+t*.078f+Z*(k*.664f)),b=S(section[j+1]+t*.078f+Z*(k*.664f));
    beam(S,a,b,.028f,.098f,.178f,221+k*13+j);
    slash(a+S.z*.076f,b+S.z*.076f,.011f,.707f,162+j,.481f);
   }
  }
  // Each forged wedge narrows vertically and laterally to a cutting tip.
  block(S,{-.947f,-1.611f,0},{.176f,.103f,1.772f},.166f,160);
  for(int k=0;k<7;k++){
   float z=.511f*(k-3);
   Pose T=S.translate({0,0,z});
   block(T,{-.982f,-1.631f,0},{.205f,.156f,.158f},.266f,49+k);
   V a=T(-1.109f,-1.493f,.147f),b=T(-1.109f,-1.493f,-.147f);
   V c=T(-1.109f,-1.769f,-.147f),d=T(-1.109f,-1.769f,.147f);
   V e=T(-1.678f,-1.722f,.098f),g=T(-1.678f,-1.722f,-.098f);
   V i=T(-1.677f,-1.787f,-.098f),j=T(-1.677f,-1.787f,.098f);
   face(a,b,g,e,.39f,7*k,.44f);face(d,c,i,j,.12f,8*k,.44f);
   face(a,e,j,d,.237f,11*k,.61f);face(b,g,i,c,.193f,89*k,.61f);
   face(e,g,i,j,.86f,81*k,.41f);slash(a,e,.009f,.92f,k+333);
   V u=T(-1.021f,-1.463f,0);pin(u,u+S.y*.029f,.072f,.068f,71+k,.37f,6);
  }
 }
 void tractor(){
  Pose Q=bed;
  V seat=Q(.22f,1.08f,0);
  // Two rigid lengths follow the wrist pin. The exposed pistons and hose
  // elbows follow the same solved pivots during a swing.
  elbow=solve(seat,pivot,5.21f,3.47f,Q.y);
  V bend=mix(seat,elbow,.564f)+Q.y*.591f-Q.x*.173f;
  V rod=mix(elbow,pivot,.233f)+Q.x*.227f;
  V piston=shovel(.452f,.562f,0);
  beam(Q,seat,bend,.41f,.32f,.147f,2);
  beam(Q,bend,elbow,.321f,.307f,.141f,57);
  beam(Q,elbow,pivot,.276f,.302f,.208f,354);
  for(float s:{-1.f,1.f}){
   V z=Q.z*(.446f*s);
   ram(Q(.586f,.783f,.456f*s),bend+z,.104f,79);
   ram(rod+z,piston+z,.082f,61);
   V a=mix(bend,elbow,.16f)+z,b=mix(elbow,pivot,.204f)+z;
   ram(a,b,.089f,18);
   axle({a,Q.x,Q.y,Q.z},.127f,.12f,76);
   axle({b,Q.x,Q.y,Q.z},.129f,.12f,62);
   pin(a-z,a,.121f,.137f,18,.43f);
   pin(b-z,b,.121f,.138f,28,.43f);
   for(int i=0;i<4;i++){
    V e=z+Q.z*(.044f*i*s);
    V top=elbow+Q.y*(.711f-.093f*i);
    p.arc(bend+e*.71f,bend+e+Q.y*.83f,top+e,mix(elbow,pivot,.28f)+e,.019f,ink(i%2?.015f:.23f),.026f);
    p.arc(pivot+e,pivot+Q.x*.768f+e,top+e+Q.x*.662f,top+e-Q.y*.711f,.017f,ink(i%2?.031f:.19f),.021f);
   }
  }
  axle({elbow,Q.x,Q.y,Q.z},.367f,.47f,111);
  axle({bend,Q.x,Q.y,Q.z},.368f,.492f,162);
  axle({seat,Q.x,Q.y,Q.z},.39f,.57f,119);
  axle({rod,Q.x,Q.y,Q.z},.158f,.496f,121);
  axle({pivot,Q.x,Q.y,Q.z},.262f,.66f,114);
  axle({piston,Q.x,Q.y,Q.z},.179f,.669f,133);
  // Tracked undercarriage and glazed cab glimpsed through the boom.
  Pose F{origin};
  for(float s:{-1.f,1.f}){
   V z=Z*(s*1.03f);
   block(F,z-Y*.508f,{2.086f,.417f,.349f},.078f,146);
   for(int i=-3;i<=3;i++){
    Pose w=F.translate(z+V(.546f*i,-.498f,.241f));
    axle(w,i==-3||i==3?.426f:.281f,.153f,164);
   }
   for(int i=-12;i<=12;i++)
    block(F,z+V(.17f*i,-.081f,0),{.067f,.041f,.389f},.243f,164+i);
  }
  block(Q,{-.27f,.32f,0},{2.029f,.37f,1.22f},.167f,162);
  block(Q,{-1.316f,.996f,0},{1.04f,.413f,1.137f},.352f,120);
  for(int i=0;i<9;i++){
   block(Q,{-1.729f+.143f*i,1.038f,1.146f},{.034f,.243f,.018f},.097f,111+i);
  }
  Pose C=Q.translate({.329f,1.453f,.987f});
  block(C,{0,-.481f,0},{.797f,.334f,.607f},.178f,63);
  block(C,{0,.289f,0},{.687f,.562f,.557f},.519f,66);
  block(C,{0,.871f,0},{.861f,.061f,.617f},.07f,37);
  for(int i=0;i<=2;i++){
   block(C,{(i-1)*.699f,.196f,0},{.031f,.632f,.597f},.063f,78+i);
  }
  for(float s:{-1.f,1.f}){
   triangle(C(.049f*s,.751f,.559f),C(.597f*s,.751f,.559f),C(.054f*s,.208f,.559f),.97f,76,.37f);
   block(C,{.151f,.159f,.579f*s},{.528f,.019f,.033f},.093f,15);
  }
  for(int j=0;j<7;j++){
   V a=Q(-.871f-.216f*j,1.391f,1.138f);
   p.line(a,a+Y*.44f,.017f,ink(.063f));
   if(j)p.line(a+Y*.44f,a+Y*.44f+Q.x*.221f,.017f,ink(.086f));
  }
  pin(Q(-1.091f,1.217f,-.413f),Q(-1.091f,2.272f,-.413f),.087f,.107f,77);
 }
 Pose lifting(float t){
  float r=ease(87,137,t);
  Pose q=Pose{origin}.turn(Y,-.021f-.623f*ease(92,158,t));
  V wrist=q(6.112f-.34f*r,1.097f+2.946f*r,0);
  return Pose{wrist,q.x,q.y,q.z}.turn(Z,-1.23f+.529f*ease(113,145,t)+.054f*pulse(139,5,t));
 }
 void spill(){
  for(int j=0;j<97;j++){
   U k=1715*j+86;
   float start=97+41*rnd(k),dt=(f-start)/24;
   if(dt<0||dt>1.77f) continue;
   float z=1.52f*sn(k+7);
   V local(-1.312f,-1.692f,z);
   V x=lifting(start)(local);
   V v=(x-lifting(start-.75f)(local))*21.36f;
   v+=V(sn(k+6)*.577f,-1.287f+.394f*sn(k+47),sn(k+11)*.663f);
   V o=x+v*dt-Y*(5.314f*dt*dt);
   if(o.y<-.76f)continue;
   float w=(.028f+.094f*q4(rnd(k+59)))*ease(0,.087f,dt);
   Pose P=Pose{o}.turn(Z,dt*9.1f+sn(k+17)).turn(Y,dt*16.71f);
   V a=P(w,0,0),b=P(-w*.582f,w*.758f,0),c=P(-w*.417f,-w*.453f,w*.816f),d=P(0,0,-w);
   triangle(a,b,c,.931f,k,.363f);triangle(a,b,d,.398f,k+1,.271f);
   triangle(a,c,d,.676f,k+2,.401f);triangle(d,b,c,.2f,k+3,.342f);
  }
 }
 void set(){
  drop=sq(sat((f-9)/39));
  curl=ease(46,96,f);
  strike=pulse(49,2.03f,f);
  rise=ease(87,137,f);
  reach=ease(46,79,f);
  pan=ease(1,137,f);
  twist=-.021f-.623f*ease(92,158,f);
  bed=Pose{origin}.turn(Y,twist);
  float y=4.024f+.34f*pulse(14,11,f)-1.449f*drop-1.478f*reach+2.946f*rise-.071f*strike;
  pivot=bed(7.163f+.17f*drop-1.221f*curl-.34f*rise,y,0);
  shovel=Pose{pivot,bed.x,bed.y,bed.z}.turn(Z,.461f+.263f*ease(0,35,f)-1.954f*curl+.529f*ease(113,145,f)+.054f*pulse(139,5,f));
  float shock=.127f*sinf(1.68f*f)*pulse(51,4.212f,f);
  p.camera({-1.94f-.889f*pan,.852f-.618f*pan+shock,8.292f-1.38f*rise},
    {-.891f+.671f*curl-.809f*rise,2.387f-.852f*ease(23,69,f)+2.28f*rise,1.3f*rise},
    44.41f+6.5f*rise,-.029f+.067f*pan+shock*.096f);
 }
 void sky(){
  // Quarry strata and step cuts at three depths, rimmed against a sun.
  for(int j=0;j<3;j++){
   float z=-8.86f-j*6.821f;
   for(int i=-8;i<9;i++){
    U h=829*i+19*j;
    float x=i*3.681f,t=1.017f+j*1.129f+.579f*sn(h)+.18f*abs(x);
    Pose K=Pose{{x,0,z+sn(h+4)}}.turn(Y,.217f*sn(h+1));
    for(int k=0;k<3;k++){
     float y=t-k*.787f,shift=.461f*k;
     block(K,{0,y-1.663f,shift},{2.123f,1.653f,.978f},.433f+.152f*j+.057f*sn(h+12*k),h+k,1.73f);
     if(j==0)slash(K(-2.141f,y,.998f+shift),K(2.141f,y,.998f+shift),.049f,.17f,h);
    }
   }
  }
  Pose G{{4.68f,2.79f,-10.61f}};
  for(int i=0;i<=7;i++){
   V a=G(i*1.412f,.361f*i,0),b=a+V(1.412f,.361f,0);
   if(i%2==0){
    beam(G,a,a-Y*3.47f,.044f,.071f,.36f,52+i);
    p.line(a-Y*2.061f,a+V(2.77f,.591f,0),.039f,ink(.35f));
   }
   beam(G,a,b,.091f,.116f,.28f,i+48);
   p.line(a+Y*.296f,b+Y*.296f,.021f,ink(.27f));
   p.line(a,a+Y*.296f,.027f,ink(.26f));
  }
  V S={4.314f,8.202f,-19.82f};
  p.disk(S,X*3.746f,Y*3.746f,ink(1.082f),84);
  // Broad gestures in the sky cross the tighter facets below.
  for(int j=0;j<p.h;j++)for(int i=0;i<p.w;i++){
   auto &px=p.buf[j*p.w+i];
   if(px.d>0)continue;
   V ray=p.ray(i,j);
   V a=p.eye+ray*((-34.8f-p.eye.z)/ray.z);
   float u=(a.x+.451f*a.y)/11.58f,v=(a.y-.419f*a.x)/11.51f;
   float band=noise(.871f*u,v*1.43f);
   float tone=.749f-.126f*band-.182f*ease(4,41,a.y)+.133f*ease(2,5,-a.y+7);
   V mate=ink(tone);
   px.c=p.control?mate:mix(mate,rub(u,v+.216f*band,tone),.764f);
   px.d=-ray.z/(p.eye.z+34.8f);
  }
 }
 void pit(){
  // Each chunk shares crack vertices with its neighbours before impact.
  // Timing follows the sweep of the wrist. Fracture runs ahead of the lip.
  auto joint=[](int i,int j){
   U h=i*1771u+j*742u;
   float x=-1.862f+i*.484f+sn(h+134)*.114f;
   float z=-1.938f+j*.476f+sn(h+112)*.098f;
   float y=.126f+min(1.527f,max(0.f,x-1.887f)*.579f)-max(0.f,z-.791f)*.248f-
    max(0.f,-1.731f-x)*.334f+sn(h+89)*.136f;
   return V(x,y,z);
  };
  for(int j=-6;j<=14;j++)for(int i=-11;i<=23;i++){
   V a=joint(i,j),b=joint(i+1,j),c=joint(i+1,j+1),d=joint(i,j+1);
   U h=i*171u+j*71431u;
   bool mined=i>=0&&i<7&&j>=0&&j<7;
   float begin=48+(6-i)*3.728f+2.1f*sn(h);
   float split=min(ease(46,59,f),ease(begin-4,begin+5,f));
   float lift=ease(begin+2,begin+15.6f,f);
   float motion=min(ease(47,57,f),lift);
   for(int index=0;index<2;index++){
    U k=h+61323*index;
    V m=index?c:a,n=index?d:b,o=index?b:d;
    V mid=(m+n+o)/3;
    V tip=mid+V(sn(k+16)*.124f,-.492f-.29f*rnd(k+1),sn(k+14)*.148f);
    float tone=.786f+.136f*rnd(k+4);
    if(mined){
     float u=i/6.f,v=j/6.f;
     V dest=shovel(-.451f+1.536f*u,-.828f+.397f*index+.136f*sn(k+5),-1.279f+2.593f*v);
     tip=mix(tip,mid,.394f*motion);
     V target=mix(mid,dest,motion)+Y*(.181f*bell(motion));
     float flex=.069f*split;
     target+=V(flex*sn(k),flex*sn(k+7),flex*sn(k+6))+
       (X*.16f*sn(k+24)+Y*.066f*rnd(k))*pulse(begin+7,3.774f,f);
     Pose K=Pose{target}.turn(Y,(twist+.44f*sn(k))*motion).turn(Z,(.461f+.263f-1.954f*curl+.529f*ease(113,145,f)+.054f*pulse(139,5,f)+sn(k)*.447f)*motion);
     auto mv=[&](V x){return K((x-mid)*(1-.057f*split));};
     m=mv(m);n=mv(n);o=mv(o);tip=mv(tip);
     tone*=1-.083f*motion;
    }
    float cover=gauss((mid.x-pivot.x)/1.88f)*gauss((mid.z-pivot.z)/1.823f)*(.097f+.198f*reach-.197f*rise);
    triangle(m,n,o,tone-cover,k,.631f,.86f);
    if(mined||j==14||i==-11||i==23){
     triangle(m,n,tip,tone*.62f,k+18,.611f);triangle(n,o,tip,tone*.81f,k+29,.654f);triangle(o,m,tip,tone*.43f,k+33,.73f);
    }
    if(mined&&split>.036f){
     slash(m,n,.018f*split,.054f,k,.97f);
     slash(o,n,.023f*split,.21f,k+4,.74f);
    }else if(rnd(k+78)>.762f){
     slash(m,n,.012f,.47f,k,.51f);
    }
   }
  }
  // A dark floor extends underneath the crushed material.
  block(Pose{},V(0,-1.378f,0),V(18,.132f,12),.316f,632);
  // Broken ledges visible down the cut.
  for(int i=0;i<8;i++){
   V a=joint(i,0),b=joint(i+1,0);
   face(a,b,b-Y*2.72f,a-Y*2.72f,.431f+.136f*sn(i),46*i,.49f);
   for(int j:{0,7}){
    V c=joint(j,i),d=joint(j,i+1);
    face(c,d,d-Y*2.72f,c-Y*2.72f,.571f+.116f*sn(i),877*i,.81f);
   }
  }
  for(int i=-12;i<24;i++){
   V a=joint(i,-6),b=joint(i+1,-6);
   face(a,b,b-Y*3,a-Y*3,.36f,677+i,.77f);
  }
 }
 void chips(){
  for(int j=0;j<138;j++){
   U k=j*714u;
   float side=sn(k+3),t0=48+29*rnd(k+22);
   float t=(f-t0)/24;
   if(t<0||t>1.763f)continue;
   float scale=(.064f+.18f*q4(rnd(k+86)))*ease(0,.089f,t);
   V x={1.262f-2.296f*(t0-48)/29,.109f,.16f+side*1.58f};
   V v={sn(k+11)*2.601f-.963f,1.69f+4.749f*rnd(k+7),side*2.87f};
   V a=x+t*v-Y*(5.132f*t*t);
   if(a.y< -1.391f||a.z>4.896f)continue;
   Pose P=Pose{a}.turn(Y,t*(2+6*sn(k+3))).turn(Z,t*8).turn(X,t*6.497f);
   V A=P(-scale,0,0),B=P(scale*.84f,-scale*.394f,scale*.54f),C=P(scale*.33f,scale*.88f,0),D=P(.267f*scale,-.671f*scale,-.64f*scale);
   float v0=.891f+.12f*sn(k);
   triangle(A,B,C,v0,k,.39f);triangle(A,B,D,v0*.54f,k+1,.36f);
   triangle(A,D,C,v0*.77f,k+2,.39f);triangle(B,C,D,v0*.23f,k+3,.44f);
  }
 }
 // Optical thickness of a small ellipsoid of airborne chalk, clipped
 // against the depth of the working face, the arm and the bucket.
 void dust(V center,V radii,float density,float tone,U id){
  if(density<.002f)return;
  V projected=p.project(center);
  if(projected.z<=0)return;
  float xrad=radii.x*p.focal*projected.z,yrad=radii.y*p.focal*projected.z;
  int x0=max(0,int(projected.x-xrad)),x1=min(p.w-1,int(projected.x+xrad));
  int y0=max(0,int(projected.y-yrad)),y1=min(p.h-1,int(projected.y+yrad));
  float z=1/projected.z;
  V white=ink(tone);
  for(int y=y0;y<=y1;y++){
   float v=(y-projected.y)/yrad;
   for(int x=x0;x<=x1;x++){
    float u=(x-projected.x)/xrad;
    float r=1-u*u-v*v;
    if(r<0)continue;
    auto &q=p.buf[y*p.w+x];
    float half=sqrtf(r);
    float length=half+clamp(((q.d>0?1/q.d:z+radii.z)-z)/radii.z,-half,half);
    if(length<=0)continue;
    float tooth=noise(3.1f*u+id*.138f,v*6.3f)+.41f*noise(7.61f*u,v*16.48f);
    float a=sat(length*.5f*density*r*(1+.86f*tooth));
    q.c=mix(q.c,white,a);
   }
  }
 }
 void cloud(){
  for(int i=0;i<57;i++){
   U h=893*i+754;
   float s=rnd(h),t=(f-48-s*27)/24;
   if(t<0||t>=2.04f)continue;
   float a=sn(h+33),b=sn(h+29),w=ease(0,.424f,t);
   V source=V(1.14f-2.76f*s,.087f,-.13f+1.584f*a);
   V loc=source+V((.723f*b-.731f)*t,(1.086f+.491f*b)*t-.268f*t*t,.918f*a*t);
   float radius=.271f+.377f*t;
   dust(loc,V(radius*1.508f,radius,radius*1.253f),.461f*w*(1-ease(.481f,1.91f,t)),.916f+.084f*a,h);
  }
 }
 void shoot(){
  set();p.clear(ink(.854f));
  jaw();tractor();chips();spill();pit();sky();cloud();
  p.paper(.021f,.026f,.071f);p.print(.049f,.113f,.008f,.847f);
 }
};
