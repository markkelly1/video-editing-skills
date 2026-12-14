#pragma once
// Red, black and white sticks on one grey sheet.
struct Chalk{
 Paint &p;float f,rise,load,tremor,stand,smile,sigh;
 Pose palm,H;
 V grey=rgb(0x888681),black=rgb(0x211d22),red=rgb(0xcc4832),light=rgb(0xfff7da),burnt=rgb(0x862e23),skin=rgb(0xe79970),coal=rgb(0x35323b);
 V key=unit(V(-.54f,.82f,.65f));
 Chalk(Paint &p,float t):p(p),f(t*143){}
 V wash(V dye,float L){
  float g=dot(dye,V(.27f,.62f,.11f));
  return V(.122f+.72f*g*(.63f+L*.49f)+.136f*sq(sat(L)));
 }
 V colour(V c){return p.control?wash(c,.47f):c;}
 // Three independent direction fields cross the moving surface. Only the
 // last white laydown skips at the high pressure islands of the paper.
 V marks(V dye,float x,float y,float l,float seed){
  if(p.control)return wash(dye,l);
  float dx=x+.09f*y+.006f*sinf(15*y+seed);
  float redStick=noise(18*dx+seed,y*6)+.45f*noise(92*dx,31*y+seed);
  float charcoal=noise(12*x,(x*.47f-y)*112+seed);
  float w=dx+.81f*y;
  float whiteStick=noise(58*w,11*y+seed)+.65f*noise(171*w,y*81);
  float L=clamp(l,-1.f,1.f);
  V c=mix(dye,red,.119f+.09f*redStick);
  c=mix(c,burnt,.22f*sat(1-L)+.151f*redStick);
  c=mix(c,black,.91f*ease(.27f,-.64f,L+.25f*charcoal)+.096f*sat(charcoal));
  c=mix(c,light,ease(.37f,1.036f,L+.25f*whiteStick)*(.34f+.45f*max(0.f,dye.x)));
  return c+V(.025f*redStick+.014f*charcoal);
 }
 template<class Fn>void surface(U seed,Fn fn,V dye,float sx,float sy,int m=27,int n=16){
  p.grid(m,n,[&](float u,float v)->Vert{
   auto [x,normal]=fn(u,v);float d=dot(normal,key);
   return {x,{u*sx,v*sy,d}};
  },[&](int,V uv,Pixel,float){return marks(dye,uv.x,uv.y,uv.z,rnd(seed)*57.f);});
 }
 void ball(U k,V o,V a,V b,V c,V dye,int detail=26,int lines=28){
  V A=a/(dot(a,a)+1e-7f),B=b/(dot(b,b)+1e-7f),C=c/(dot(c,c)+1e-7f);
  auto at=[&](float u,float v){
   V n=spherical(u*TAU,(v-.5f)*PI);
   V x=o+a*n.x+b*n.y+c*n.z;
   return pair{x,unit(A*n.x+B*n.y+C*n.z)};
  };
  surface(k,at,dye,(len(a)+len(c))*PI,len(b)*PI,detail,detail*2/3);
  if(p.control)return;
  for(int j=0;j<lines;j++){
   U i=j*914+k*323;float u=rnd(i+67),v=.083f+.613f*rnd(i+5);
   auto [x,n]=at(u,v+.1f);float L=dot(key,n);
   if(dot(p.eye-x,n)<0)continue;
   V tint=L>.54f?light:L>.14f?burnt:black;
   p.trace(9,[&](float q){return at(u+.054f*q+.012f*sinf(q*3+j),v+.283f*q).first;},
   [&](float t){return .00221f*(.32f+.78f*bell(t))*(.71f+.72f*sn(i+int(9*t)));},[&](float){return tint;},.81f,.0012f);
  }
  // Broken edge about the tangent ellipse.
  V t=unit(V(dot(p.eye-o,A),dot(p.eye-o,B),dot(p.eye-o,C)));
  V u=unit(cross(t,V(.18f,.93f,.027f))),v=cross(u,t);
  for(int j=0;j<4;j++){
   float phase=j*PI*.5f;
   p.trace(15,[&](float t){
    V n=u*cosf(phase+t*1.51f)+v*sinf(phase+t*1.51f);
    return o+1.009f*(a*n.x+b*n.y+c*n.z);
   },[&](float t){return .0036f*(.25f+.83f*bell(t));},[&](float){return black;},.87f,.00073f);
  }
 }
 void limb(U k,V a,V b,float r0,float r1,float bulk,V dye,V bend=V(.12f,.2f,1)){
  V axis=unit(b-a),x=unit(cross(axis,bend)),z=cross(x,axis);
  auto at=[&](float u,float t){
   V n=x*cosf(TAU*u)+z*sinf(TAU*u);
   float h=t+.122f*bell(t),r=mix(r0,r1,t)+bulk*sq(bell(h));
   float dl=r1-r0+bulk*2*bell(h)*4*(1-2*h)*(1+.488f*(1-2*t));
   return pair{mix(a,b,t)+n*r,unit(n-axis*(dl/len(b-a)))};
  };
  surface(k,at,dye,(r0+r1)*PI,len(b-a),21,13);
  if(p.control)return;
  for(int j=0;j<44;j++){
   U i=k*131+j*197;float u=rnd(i);
   auto [a,n]=at(u,.358f);
   if(dot(n,p.eye-a)<0)continue;
   float L=dot(n,key),t0=.25f*rnd(i+1),t1=.74f+.23f*rnd(i+3);
   p.trace(11,[&](float t){return at(u+.017f*bell(t),mix(t0,t1,t)).first;},
   [&](float t){return .0031f*(.17f+.69f*bell(t));},[&](float){return L>.6f?light:L>.11f?red:black;},.72f,.0013f);
  }
 }
 void arc(V a,V b,V c,V d,float w,V col){
  p.arc(a,b,c,d,w,colour(col),.78f,.94f,.00024f,21);
 }
 void face(){
  float blink=pulse(29,3,f)+pulse(85,3,f);
  ball(1,H.o,H.x*.297f,H.y*.334f,H.z*.302f,skin,33,101);
  ball(2,H(0,-.148f,.088f),H.x*.252f,H.y*.205f,H.z*.211f,skin,31,64);
  ball(3,H(0,.196f,-.086f),H.x*.329f,H.y*.247f,H.z*.323f,coal,30,113);
  ball(4,H(.105f,.407f,-.176f),H.x*.211f,H.y*.176f,H.z*.192f,black,26,70);
  p.rim(H(0,.196f,-.019f),H.x*.341f,H.z*.33f,.033f,colour(red));
  for(int i=0;i<16;i++){
   float t=i*TAU/16;V a=H(.261f*cosf(t),.203f+.034f*sinf(t*4),.259f*sinf(t)-.067f);
   arc(a,a+H.y*.154f,a-H.x*.105f+H.y*.178f,H(.09f,.415f,-.07f),.011f,grey);
  }
  for(float s:{-1.f,1.f}){
   ball(6,H(.286f*s,-.036f,-.004f),H.x*.055f,H.y*.088f,H.z*.034f,red,15);
   p.rim(H(.302f*s,-.133f,.013f),H.x*.038f,H.y*.06f,.011f,colour(light));
   Pose E=H.translate({s*.119f,.012f,.267f}).turn(Y,s*.29f);
   float h=(.059f-.031f*load+.013f*stand-.026f*smile)*(1-.91f*blink);
   p.egg(E.o,E.x*.086f,E.y*h,E.z*.042f,colour(light));
   V centre=E(-.029f,(-.022f+.039f*rise)*h/.064f,.043f);
   p.egg(centre,E.x*.032f,E.y*min(.041f,h*.9f),E.z*.011f,colour(black));
   p.egg(centre-E.x*.009f+E.z*.012f,E.x*.009f,E.y*.008f,E.z*.005f,colour(light));
   arc(E(-.094f,0,.011f),E(-.03f,1.47f*h,.055f),E(.059f,h*1.26f,.049f),E(.103f,.001f,-.002f),.012f,black);
   arc(E(-.083f,.0f,.012f),E(-.042f,-h*1.14f,.052f),E(.021f,-h*1.51f,.052f),E(.092f,-.012f,.012f),.0052f,burnt);
   float y=.092f+.017f*rise-.052f*load;
   arc(E(-.094f*s,y,.029f),E(-.027f*s,y+.043f,.047f),E(s*.043f,.164f,.027f),E(s*.118f,.097f,-.036f),.023f,black);
   ball(13,H(.156f*s,-.081f+.021f*smile,.211f),H.x*.078f,H.y*.041f,H.z*.032f,red,18);
   for(int j=0;j<7;j++){
    V x=H(s*(.15f+j*.008f),-.113f,.247f-.004f*j);
    p.line(x,x+H.x*.023f*s+H.y*.045f,.0018f,colour(burnt));
   }
  }
  ball(9,H(0,-.067f,.304f),H.x*.067f,H.y*.054f,H.z*.064f,skin,21);
  for(float s:{-1.f,1.f})p.egg(H(.034f*s,-.091f,.347f),H.x*.016f,H.y*.009f,H.z*.012f,colour(burnt));
  float y=-.174f,w=.083f+.064f*smile;
  auto lip=[&](float t,float h){return H(w*t,y+.039f*smile*t*t-.017f*load*t*t+.018f*h+.039f*h*smile*(1-t*t),.319f-.034f*t*t);};
  p.grid(29,8,[&](float t,float h)->Vert{
   V c=h>.82f||h<.24f?red:(h>.48f&&smile>.17f?light:black);
   return {lip(t*2-1,h*2-1),colour(c)};
  });
  for(float s:{-1.f,1.f})arc(lip(-1,s),lip(-.32f,s),lip(.32f,s),lip(1,s),.007f,burnt);
 }
 void hand(V wrist){
  limb(211,wrist,palm(.021f,-.062f,0),.089f,.101f,.009f,skin);
  ball(212,palm(.017f,-.056f,0),palm.x*.168f,palm.y*.064f,palm.z*.144f,skin,23,56);
  for(int i=0;i<4;i++){
   float z=.102f-.065f*i,len=.216f-.018f*sq(i-1.4f);
   V a=palm(-.061f,-.061f,z),b=palm(-.157f,-.034f,z-.005f),d=palm(-.104f-len,-.019f+.042f*(1-rise),z-.009f*i);
   limb(41+i,a,b,.041f,.034f,.006f,skin);limb(46+i,b,d,.036f,.026f,.005f,skin);
   ball(53+i,b,palm.x*.041f,palm.y*.034f,palm.z*.037f,skin,13,14);
   ball(58+i,d,palm.x*.033f,palm.y*.027f,palm.z*.026f,skin,14,14);
   p.egg(d+palm.y*.023f,palm.x*.023f,palm.y*.006f,palm.z*.015f,colour(red));
  }
  V d=palm(-.081f,.013f,.147f);
  limb(201,palm(.118f,-.068f,.068f),d,.069f,.042f,.006f,skin);
  ball(205,d,palm.x*.049f,palm.y*.035f,palm.z*.039f,skin,14);
  p.egg(d+.025f*palm.z,palm.x*.029f,palm.y*.021f,palm.z*.016f,colour(red));
  ball(201,wrist,palm.x*.099f,palm.y*.101f,palm.z*.107f,skin,20,44);
 }
 void assistant(){
  float bow=pulse(124,9,f),wave=ease(89,111,f),strain=.03f*sinf(.22f*f);
  V waist=palm(-.041f+.031f*(1-stand),.159f+.177f*stand,.0f);
  Pose A=Pose{waist,palm.x,palm.y,palm.z}.turn(Y,.59f-.37f*stand).turn(X,.31f*(1-stand)+.61f*bow).turn(Z,-.161f*(1-stand)+strain);
  V shoulder=A(0,.177f,0);
  limb(94,waist,shoulder,.069f,.097f,-.012f,black);
  ball(95,waist,A.x*.081f,A.y*.057f,A.z*.062f,red,15);
  p.rim(waist+A.y*.041f,A.x*.078f,A.z*.063f,.009f,colour(light));
  for(float s:{-1.f,1.f}){
   V foot=palm(s*.064f-.041f,.025f,.011f),h=waist+palm.x*s*.039f;
   V knee=solve(h,foot,.167f,.166f,palm.z+s*palm.x*.46f);
   limb(98,h,knee,.045f,.021f,.011f,coal);
   limb(99,knee,foot,.024f,.017f,.013f,red);
   ball(100,foot,palm.x*.033f,palm.y*.024f,palm.z*.063f,black,14,12);
   p.rim(foot+Y*.031f,palm.x*.021f,palm.z*.024f,.005f,colour(light));
   V a=shoulder+A.x*.077f*s;
   float phi=-1.25f+wave*1.904f+bow*.53f;
   V tip=a+A.vec({s*.23f*cosf(phi),.228f*sinf(phi),.088f*(1-wave)});
   V e=solve(a,tip,.131f,.132f,s*A.x-Y*.62f);
   limb(131,a,e,.034f,.021f,.008f,red);
   limb(132,e,tip,.023f,.013f,.007f,skin);
   ball(133,tip,A.x*.026f,A.y*.031f,A.z*.021f,skin,13,9);
   for(int j=0;j<4;j++){
    float angle=phi+j*.27f;
    p.line(tip,tip+A.vec({s*.047f*cosf(angle),.044f*sinf(angle),.011f}),.0052f,colour(light));
   }
  }
  Pose U=A.translate({0,.289f,0}).turn(Y,.149f-.53f*wave).turn(X,-.232f*rise+.16f*bow);
  ball(111,U.o,U.x*.082f,U.y*.097f,U.z*.081f,mix(skin,light,.26f),19);
  ball(112,U(0,.057f,-.016f),U.x*.087f,U.y*.048f,U.z*.083f,black,19);
  for(float s:{-1.f,1.f}){
   p.egg(U(s*.031f,.005f,.076f),U.x*.021f,U.y*.019f,U.z*.011f,colour(light));
   p.egg(U(s*.029f,.006f,.088f),U.x*.009f,U.y*.013f,U.z*.006f,colour(black));
  }
  arc(U(-.032f,-.023f,.079f),U(-.014f,-.05f,.093f),U(.017f,-.05f,.092f),U(.032f,-.023f,.079f),.0064f,black);
  limb(151,U(0,.074f,0),U(.012f,.217f,0),.074f,.008f,-.009f,red);
  ball(152,U(.012f,.218f,0),U.x*.024f,U.y*.027f,U.z*.025f,light,14);
 }
 void body(){
  float shift=.098f*load-.047f*rise;
  V root={.414f+shift,.411f,.0f},chest={.414f+shift,1.303f-.118f*load+.074f*rise,.018f};
  limb(21,root,chest,.312f,.469f,-.064f,red);
  for(int j=0;j<6;j++){
   float x=(j-2.5f)*.112f;
   V a=root+V(x,.167f,.375f-.73f*x*x);
   arc(a,a+Y*.314f,chest+V(x,-.318f,.376f),chest+V(x,.071f,.427f),.007f,burnt);
  }
  ball(22,root,X*.391f,Y*.284f,Z*.339f,coal,26,84);
  ball(23,chest,X*.483f,Y*.323f,Z*.345f,red,30,92);
  limb(24,chest,H(0,-.134f,-.057f),.224f,.179f,.011f,skin);
  for(int i=0;i<3;i++)p.rim(root+Y*(.097f+.034f*i),X*(.393f-.01f*i),Z*(.347f-.006f*i),.016f,colour(i==1?light:black));
  for(float s:{-1.f,1.f}){
   V hip=root+V(s*.179f,-.066f,0);
   V knee=hip+V(s*.309f,-.754f,.111f);
   limb(61,hip,knee,.209f,.149f,.067f,coal);
   ball(62,hip,X*.206f,Y*.229f,Z*.236f,coal,22,50);
   arc(hip+.173f*s*X+Z*.102f,hip+.281f*s*X+Z*.238f,knee+.174f*s*X,knee,.017f,light);
   V shoulder=chest+V(s*.445f,.093f+.031f*s,0);
   ball(38,shoulder,X*.229f,Y*.226f,Z*.235f,skin,25,111);
   arc(chest+V(s*.087f,-.073f,.357f),chest+V(s*.214f,.109f,.446f),shoulder+V(-s*.076f,.221f,.249f),shoulder+Y*.193f,.064f,black);
   arc(chest+V(s*.073f,-.061f,.389f),chest+V(s*.206f,.108f,.484f),shoulder+V(-s*.031f,.24f,.288f),shoulder+Y*.198f,.012f,light);
   V wrist=s<0?palm(.164f,-.092f,.008f):V(.739f,.709f+.034f*rise,.311f);
   V elbow=solve(shoulder,wrist,.595f,.581f,s<0?V(.112f,-1,-.126f):V(.83f,-.342f,-.048f));
   limb(27,shoulder,elbow,.18f,.109f,.083f,skin);
   V a=unit(elbow-shoulder),b=unit(cross(a,Z)),c=cross(a,b);
   ball(28,mix(shoulder,elbow,.421f)+Z*.089f,a*.268f,b*.157f,c*.134f,skin,25,77);
   ball(29,elbow,X*.135f,Y*.141f,Z*.142f,skin,17,41);
   limb(30,elbow,wrist,.13f,.078f,.061f,skin);
   limb(31,mix(elbow,wrist,.678f),mix(elbow,wrist,.888f),.139f,.116f,.004f,black);
   V n=unit(wrist-elbow),u=unit(cross(n,Z)),v=cross(u,n);
   for(int j=0;j<3;j++)p.rim(mix(elbow,wrist,.694f+.087f*j),u*(.139f-.009f*j),v*(.139f-.009f*j),.0098f,colour(j==1?red:light));
   if(s<0)hand(wrist);else{
    ball(33,wrist,X*.123f,Y*.113f,Z*.132f,skin);
    for(int i=0;i<4;i++){
     V n=wrist+V(-.073f-.023f*i,.073f-.031f*i,.043f);
     limb(i*3+11,n,n+V(-.069f,-.02f,.019f),.028f,.024f,0,skin);
     ball(i+21,n+V(-.071f,-.02f,.017f),X*.032f,Y*.027f,Z*.029f,skin,12);
    }
   }
  }
  V centre=chest+V(0,-.152f,.467f);
  for(int j=0;j<5;j++){
   float a=j*TAU/5;V b=centre+V(sinf(a)*.102f,cosf(a)*.111f,0);
   p.polygon({b,centre+V(sinf(a+.927f),cosf(a+.927f),0)*.041f,centre,centre+V(sinf(a-.91f),cosf(a-.91f),0)*.041f},colour(light));
  }
 }
 void backdrop(){
  p.clear(grey);
  for(int i=0;i<167;i++){
   float x=sn(i*823)*5;V a={x,3.063f,-2.19f},b={x*1.89f,-.71f,-2.67f};
   V c=mix(grey,colour(i%3?coal:red),.275f);
   p.arc(a,mix(a,b,.231f)+X*.08f,mix(a,b,.712f),b,.072f,c,.74f,.39f);
  }
  for(int j=0;j<5;j++){
   V o={-4.77f+j*2.14f,3.936f,-1.799f};
   p.arc(o,o+V(.32f,-.87f,0),o+V(1.81f,-.84f,0),o+X*2.14f,.013f,colour(black));
   for(int i=0;i<15;i++){
    float u=(i+.5f)/15;V v=bez(o,o+V(.32f,-.87f,0),o+V(1.81f,-.84f,0),o+X*2.14f,u);
    p.egg(v,X*.03f,Y*.046f,Z*.033f,colour(i%4?light:red),12);
   }
  }
  for(int j=0;j<3;j++)for(int i=0;i<62;i++){
   V o={-4.351f+.141f*i,.453f-.23f*j+.069f*sn(i+j*74),-1.6f+.26f*j};
   p.egg(o,X*.077f,Y*.098f,Z*.081f,colour(mix(black,grey,.81f-.15f*j)),12);
   p.egg(o-Y*.214f,X*.148f,Y*.175f,Z*.127f,colour(mix(black,grey,.73f-.16f*j)),12);
  }
 }
 void shoot(){
  rise=ease(24,76,f)+.062f*pulse(75,6,f)-.03f*pulse(83,5,f);
  load=pulse(29,14,f)+.48f*pulse(52,14,f);
  stand=ease(77,106,f);smile=ease(78,102,f);sigh=pulse(109,7,f);
  tremor=.019f*sinf(.72f*f)*load;
  V handPos={-.669f-.333f*rise,.708f-.112f*load+.943f*rise+tremor,.399f};
  palm=Pose{handPos}.turn(Z,.11f-.207f*rise+.083f*stand+tremor).turn(Y,.129f);
  H=Pose{{.381f+.085f*load-.077f*stand,1.906f-.106f*load+.061f*rise,.046f}}.turn(Y,-.42f-.16f*rise).turn(X,.196f-.289f*rise-.101f*stand).turn(Z,.119f*smile);
  p.camera({-.157f+.364f*rise,1.302f+.127f*rise,5.44f},{-.012f-.172f*rise,1.309f+.314f*rise,0},28.42f-3.36f*rise,-.022f+.037f*smile);
  backdrop();body();face();assistant();
  p.paper(.029f,.035f,p.control?.04f:.153f);p.print(.04f,.089f,.011f);
 }
};
