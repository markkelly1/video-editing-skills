#pragma once
namespace pressing{
const V bronze=rgb(0xb68849),tarnish=rgb(0x966044),linen=rgb(0xf7e9c9),green=rgb(0x154645),ruby=rgb(0x9a191e),iron=rgb(0x223031),steel=rgb(0x918f83),trim=rgb(0x563c29);
struct Beat{
 float t,lift,angle,slide,travel,tilt,turn,kick;
 Frame key;
 Beat(float f):t(f){
  lift=S(9,53,f);angle=-1.49f*lift;
  tilt=S(45,73,t);
  slide=lin(62,98,t);
  travel=88*sq(slide)+19*sn(.5f*pi*lin(98,113,t));
  kick=S(93,110,t);
  turn=pi*kick+.27f*g(t,113,3.8f)-.092f*g(t,120,3.6f);
  float off=abs(sn(turn));
  key=pose({2-17*S(81,112,t),6.32f+30*off+15*sn(kick*pi),travel},-.17f+.32f*S(70,115,t),turn,.056f*sn(kick*pi));
 }
};
void oldKey(Studio&s,Frame f){
 Local obj(s,f);
 s.ring({-45,0,0},Y,21.2f,4.48f,tarnish,OXIDE,54,12);
 s.ring({-45,0,0},Y,24.7f,1.73f,bronze,OXIDE,54,8);
 for(int i=0;i<3;i++){
  float a=tau*i/3;
  s.ring(V(-45,0,0)+xz(a)*9,Y,6.6f,2.35f,bronze,OXIDE,22,8);
 }
 for(int i=0;i<18;i++){
  V p=V(-45,0,0)+xz(tau*i/18)*21.55f;
  s.egg(p,{2.82f,5.29f,2.74f},bronze,OXIDE,9,7);
 }
 s.cylinder({-26,0,0},{72,0,0},4.8f,4.15f,tarnish,OXIDE,26);
 for(float k:{-20.f,-15.f,-8.f,1.f,37.f,41.f,66.f}){
  s.cylinder({k-1.26f,0,0},{k+1.26f,0,0},5.61f,5.61f,bronze,OXIDE,21);
  s.ring({k,0,0},X,5.71f,.91f,bronze,OXIDE,24,8);
 }
 s.box({54,0,7},{20,5.8f,13.8f},bronze,OXIDE);
 s.box({47,0,17},{5.8f,5.8f,16},tarnish,OXIDE);
 s.box({60.9f,0,19},{6,5.8f,20},tarnish,OXIDE);
 s.box({54,0,15},{3.4f,5.8f,8},tarnish,OXIDE);
 for(float k:{-1.f,1.f}){
  s.plank({45,k*3,10.1f},{63,k*3,10.1f},1.61f,1.2f,bronze,OXIDE,Y);
  s.ring({54,k*3,5},Y,2.61f,.97f,bronze,OXIDE);
 }
}
// The same moving solid generates both the compression map and the retained oxide.
struct Relief{
 static constexpr int W=698,H=380;
 float map[W*H]={};
 vector<float> cloth;
 Relief(Frame f){
  Studio stamp(W,H,1,0,'d');
  oldKey(stamp,f);
  stamp.eye({0,5000,0},{0,0,0},5000/174.5f,-Z);
  stamp.raster<false>();
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   float dep=stamp.hits[i+j*W].depth;
   map[i+j*W]=dep>0?sat((5000-1/dep)/10.4f):0;
  }
  // Spread the height underneath the fabric with a tent filter wider than the key edge.
  cloth.assign(map,map+W*H);
  vector<float> temp(W*H);
  for(int pass=0;pass<2;pass++){
   for(int j=0;j<H;j++)for(int i=0;i<W;i++){
    float h=0;for(int k=-10;k<=10;k++)h+=cloth[clamp(i+k,0,W-1)+j*W];
    temp[i+j*W]=h/21.f;
   }
   for(int j=0;j<H;j++)for(int i=0;i<W;i++){
    float h=0;for(int k=-10;k<=10;k++)h+=temp[i+clamp(j+k,0,H-1)*W];
    cloth[i+j*W]=h/21.f;
   }
  }
 }
 float read(float x,float z,bool support=false){
  const float *map=support?cloth.data():this->map;
  x=4*x+.5f*W;z=4*z+.5f*H;
  if(x<1||x>=W-1||z<1||z>=H-1)return 0;
  int i=int(x)+int(z)*W;
  return mix(mix(map[i],map[i+1],frac(x)),mix(map[i+W],map[i+W+1],frac(x)),frac(z));
 }
};
float surface(float x,float z){
 float de=.31f*sn(x*.21f+z*.032f)*cs(z*.11f)+.2f*sn(z*.14f);
 return .65f+de+2.56f*sn(.113f*x+.02f*z)*S(64,110,abs(x))+.52f*sn(z*.23f+x*.06f)*S(48,94,abs(z));
}
void suit(Studio&s,Beat A,Relief& contact){
 s.grid(111,75,WEAVE,linen,488,362,[&](float u,float v){
  float x=488*u-244,z=362*v-170;
  return V(x,surface(x,z),z);
 });
 auto top=[&](float x,float z){
  float y=surface(x,z)+2.6f;
  float flat=1-A.lift;
  V q=A.key.inverse({x,A.key.p.y,z});
  q=Beat(0).key(q);
  float bump=contact.read(q.x,q.z,true);
  y+=10.81f*S(.002f,.42f,bump)+1.03f*bump+.47f*contact.read(x,z,true);
  y=mix(y,12.02f,flat);
  y+=S(-22,53,z)*(A.lift*(4.2f+1.7f*sn(x*.11f+z*.018f))+(13+3*cs(x*.06f))*g(A.travel,45,32));
  y+=3.24f*g(z,45,13)*g(A.t,92,5)*g(x,-44,37);
  return V(x,y,z);
 };
 auto pocket=[&](float u,float v){
  float x=(2*u-1)*(86-12*pow4(1-v)),z=mix(-56.f+10*pow4(u*2-1),48.f,v);
  return top(x,z);
 };
 s.grid(164,92,PRINT,[&](float u,float v){V p=pocket(u,v);return Point(p,linen,p.x,p.z);});
 for(float k:{-1.f,1.f}){
  float u=k<0?0:1;
  s.grid(76,2,WEAVE,linen,104,8,[&](float v,float w){V a=pocket(u,v);a.y=mix(a.y,surface(a.x,a.z)+.39f,w);return a;});
  s.tube(72,5,BRAID,linen*.75f,[&](float v){return pocket(u,v)+Y*.29f;},.66f);
  s.tube(72,5,BRAID,linen*.78f,[&](float v){return pocket(k<0?.021f:.979f,v)+Y*.26f;},.43f);
 }
 for(float v:{0.f,.024f,.913f,.98f,1.f}){
  s.tube(109,6,BRAID,v==.913f?trim:linen*.87f,[&](float u){return pocket(u,v)+Y*.39f;},v==1.f?1.27f:.56f);
 }
 // two parallel rows of lock stitches and a turned facing
 for(int j=0;j<57;j++)for(float v:{.032f,.941f})s.stick(pocket(j/57.f,v)+Y*.69f,pocket((j+.55f)/57,v)+Y*.69f,.29f,bronze,BRAID,5);
 s.grid(75,4,WEAVE,linen*.81f,167,10,[&](float u,float v){V a=pocket(u,1-.084f*v);return a-Y*(1+v);});
 s.grid(22,75,WEAVE,linen*.94f,39,352,[&](float u,float v){
  float z=-163+351*v,x=-133+37*u+3*sn(z*.052f);
  return V(x,surface(x,z)+2.87f+.83f*sn(pi*u),z);
 });
 for(int k=-1;k<=2;k++){
  V p(-113,4,k*73.f+9);
  s.cylinder(p,p+Y*3.8f,10,10,iron,IRON,29);
  s.ring(p+Y*3.87f,Y,8.7f,1.39f,brass,GOLD);
  s.ring(p+Y*3.91f,Y,6.39f,.64f,brass,GOLD);
  for(int j=0;j<4;j++)s.egg(p+xz(j*1.57f)*2.7f+Y*3.7f,{1,.7f,1},cream,BRAID,8,6);
  s.sweep(p-X*2.7f+Y*4,p-X*1.8f+Y*5,p+X*1.8f+Y*5,p+X*2.7f+Y*4,.49f,bronze,BRAID);
 }
 // Tapered lapel folds back beside the pocket.
 s.grid(14,78,WEAVE,linen,57,304,[&](float u,float v){
  float z=163-310*v,x=mix(101.f+67*v,172.f-10*v,u);
  float fold=sn(pi*sqrt(u))*(1.8f+8*sq(1-v));
  return V(x,surface(x,z)+4+fold,z);
 });
 s.sweep({99,4,157},{119,6,64},{151,6,-65},{166,5,-144},1.2f,bronze,BRAID);
 s.box({0,-14,4},{631,19,511},green,MATTE);
}
void press(Studio&s,Beat A){
 Local l(s,pose({0,12.1f,-86},0,A.angle));
 // An oval cast shoe with polished sole and curved rolled rim.
 s.profile(pose({0,0,86}),0,41,{{0,124,100},{.07f,130,104},{.18f,130,103},{.32f,121,95},{.72f,114,85},{1,101,75}},green,IRON,73,19);
 s.cylinder({0,0,86},{0,4.2f,86},1,1,steel,STEEL,28);
 for(float h:{0.f,40.f}){
  s.grid(68,5,h==0?STEEL:IRON,h==0?steel:green,621,84,[&](float u,float v){
   return V(cs(tau*u)*(h==0?124:102)*v,h,86+sn(tau*u)*(h==0?101:76)*v);
  },true);
 }
 for(float i:{2.f,8.f,14.f,39.f}){
  s.tube(73,8,i<7?STEEL:GOLD,i<7?steel:brass,[&](float u){
   float e=i<10?1:i<17?.93f:.81f;
   return V(130*e*cs(tau*u),i,86+104*e*sn(tau*u));
  },i<7?3.36f:2.09f,Y);
 }
 for(int i=0;i<32;i++){
  float a=tau*i/32;
  V p(118*cs(a),21,86+91*sn(a));
  s.egg(p,{3.26f,3.39f,3.31f},brass,GOLD,9,7);
 }
 s.cylinder({0,39,79},{0,51,79},61,56,iron,IRON,38);
 s.cylinder({0,50,79},{0,57,79},52,56,brass,GOLD,38);
 s.cylinder({0,54,79},{0,88,79},35,29,green,IRON,38);
 s.cylinder({0,71,79},{0,77,79},41,41,ruby,LACQUER,38);
 s.cylinder({0,80,79},{0,281,79},22,21,steel,STEEL,34);
 for(int i:{-1,1}){
  V a(i*79.f,35,64),b(i*79.f,78,64);
  s.cylinder(a,b,13,7,green,IRON,19);
  s.ring(a+Y*19,Y,11,1.6f,brass,GOLD);
  s.cylinder(b,b+V(0,35,-101),7,6,steel,STEEL,16);
  for(int j=0;j<8;j++)s.cylinder({i*18.f+j*i*9,37,122},{i*18.f+j*i*9,46,122},2,2,iron,IRON,9);
 }
}
void shoot(Studio&s){
 Beat A(s.frame);
 static Relief imprint(Beat(0).key);
 float track=S(58,125,A.t);
 V target(1-5*track,5,6+48*track);
 V eye=target+V(49-72*s.t,263+69*track,191-38*A.tilt);
 s.eye(eye,target,1.086f-.132f*track,unit(V(0,1,-.18f)));
 V key(-215,328,152);
 s.shadows(1350,key,target,.85f);
 press(s,A);suit(s,A,imprint);oldKey(s,A.key);
 s.develop([&](Surface q,int x,int y){
  V p=q.p,n=q.n,v=q.view,l=unit(key-p);
  V r=refl(-v,n);
  float vis=s.visibility(p,.84f);
  float nd=pos(dot(n,l)*.84f+.17f);
  float gloss=dot(n,unit(v+l));
  float edge=pow4(1-dot(n,v));
  float ao=1-.58f*s.ao(x,y,6);
  V c=q.c*(V(.38f,.39f,.44f)+V(.75f,.67f,.5f)*nd*vis)+V(13,18,24)*pos(n.x);
  if(q.mat==PRINT||q.mat==WEAVE||q.mat==BRAID){
   float warp=sn(q.u*7.14f+.32f*sn(3*q.v)),weft=sn(q.v*6.09f+.32f*sn(3*q.u));
   float thread=.5f*warp+.44f*weft+.35f*sn((q.u+q.v)*2.86f);
   if(q.mat==PRINT){
    float u=q.u,v=q.v;
    float age=value(u*2.41f,v*.44f),tick=value(u*.38f,v*2.67f);
    u+=.17f*age+.27f*thread;v+=.8f*age+.42f*tick;
    float ink=imprint.read(u,v);
    float spread=.18f*(imprint.read(u,v+1.7f)+imprint.read(u,v-2.1f))+.12f*(imprint.read(u-.8f,v)+imprint.read(u+.8f,v));
    float damp=imprint.read(u+.71f*age,v+3.3f+tick)+imprint.read(u-.77f,v-3.2f);
    float rust=ink*.8f+spread*.77f+.16f*damp;
    float oxide=S(.13f,1.1f,rust+rust*(.27f*tick+.28f*age+.13f*thread));
    V stain=mix(V(208,109,43),V(105,37,11),sat(rust*.8f+.16f*age));
    if(!s.control)c=mix(c,stain*(.68f+.42f*vis*nd+age*.13f),sat(oxide+.21f*spread+.07f*damp));
   }
   c*=1+.101f*thread;
   c+=cream*(.037f*edge);
  }else{
   float line=g(r.x,-.57f,.071f)+g(r.z,.67f,.19f)+g(r.y,.18f,.087f);
   if(q.mat==OXIDE){
    V o=A.key.inverse(p);
    float age=wave(o.x*1.04f,o.z*1.14f+o.y);
    c*=.76f+.32f*age;
    c+=V(128,59,26)*pos(age)+cream*(.34f*line+.76f*spec(gloss,45)+.23f*edge);
   }else{
    float lightbar=g(r.z,.82f,.11f)+g(r.x,.41f,.053f);
    c+=q.c*(.32f*line+.87f*lightbar)+cream*(.11f*edge+.67f*spec(gloss,45));
    if(q.mat==STEEL||q.mat==GOLD)c+=cream*(.52f*line+.47f*edge+.5f*spec(gloss,81));
   }
  }
  // rising vapour advected along two sides of the plate
  float steam=window(12,30,37,60,A.t);
  if(steam>0){
   V Q=p+v*(.16f*len(eye-p));
   float u=Q.x+.72f*A.t,z=Q.z+.83f*A.t;
   float fog=steam*sat(.83f+wave(u*.077f,z*.06f))*g(abs(Q.x),74,63)*g(Q.z,63,88);
   c=mix(c,V(238,239,208),.59f*fog);
  }
  return c*ao;
 });
 s.finish(.22f,.26f,2.31f,len(eye-target),6.5f);
}
}
