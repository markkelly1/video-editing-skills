namespace D{
const V ruby=rgb(0xac1432),skin=rgb(0xf0bd8c),bloom=rgb(0xe07569),black=rgb(0x251326),lapis=rgb(0x173858),sea=rgb(0x136c79),aqua=rgb(0x6fdcca),gold=rgb(0xe8a53b),porcelain=rgb(0xffeac5),wood=rgb(0x642d2b);
struct Line{
 V a,b;float L;
 V at(float t){
   // Solve the catenary in the vertical plane through both eyelets.
   V dx=b-a;dx.y=0;
   double d=len(dx),h=b.y-a.y;
   if(control||d<.0001||len(b-a)>L-.001f)return mix(a,b,t);
   double ratio=sqrt(max(.0001,L*L-h*h))/d;
   double lo=.0001,hi=16;
   for(int i=0;i<20;i++){double u=.5*(lo+hi);if(sinh(u)/u>ratio)hi=u;else lo=u;}
   double z=(lo+hi)*.5,c=d/(2*z),q=.5*d-c*asinh(h/(2*c*sinh(z)));
   // Arc-length sampling protects a nearly vertical loop at the turn.
   double x=q+c*asinh(t*L/c-sinh(q/c));
   return a+dx*(float)(x/d)+Y*(float)(c*(cosh((x-q)/c)-cosh(q/c)));
 }
};
struct Pose{
 float f,turn,slip,save,extend,fall,relief;
 V base;M body,crosspiece;V hip[2],knee[2],ankle[2],tip[2],shoulder[2],elbow[2],hand[2],head,bun,bar;
 V thread[6],point[6];
 static constexpr float leash=1.327f;
 Pose(float frame):f(frame){
   turn=s(0,50,f);
   slip=s(40,61,f);
   save=s(61,99,f);
   extend=s(84,138,f);fall=bell(f,65,12);relief=bell(f,86,12);
   float arc=.416f*sn((f-59)*.102f)*expf(-.016f*max(0.f,f-59));
   float yaw=.581f+.174f*sn(.118f*f)-.314f*fall+.318f*extend;
   float lean=.119f*sn(.103f*f)-.61f*fall+.168f*relief-.622f*extend;
   body=rz(lean)*ry(yaw);
   for(int j=0;j<2;j++){
     float k=j?1.f:-1.f;
     shoulder[j]=body*V{k*.16f,.406f,0};
     float up=j?1.103f+.184f*turn-.211f*fall-.495f*extend:.019f+.565f*sn(.122f*f)-.531f*fall+.141f*extend;
     float span=j?.494f+.068f*slip:.496f+.061f*extend;
     V reach=V{k*cs(up),sn(up),.123f*sn(.084f*f+k)};
     hand[j]=shoulder[j]+norm(reach)*span;
     elbow[j]=lk(shoulder[j],hand[j],.285f,.281f,-Y+.316f*Z);
   }
   V first{-.577f+.571f*turn+.538f*slip,.937f-.063f*sq(sn(.203f*f))-.773f*sq(slip),0};
   V pin{.248f+.651f*turn+.413f*save,2.612f+.287f*save+.287f*extend,.034f};
   // Free drop, followed by a unilateral wrist constraint and damped swing.
   V actual=first+hand[1];
   float distance=len(actual-pin);
   if(distance>leash){
      V ball=norm(actual-pin);
      V swing=norm(V{sn(arc-.056f),-cs(arc-.056f),.104f*sn(.102f*f)});
      ball=norm(mix(ball,swing,s(56,74,f)));
      first=pin+ball*leash-hand[1];
   }
   if(f>=63&&distance<=leash){
      V swing=norm(V{sn(arc-.056f),-cs(arc-.056f),.104f*sn(.102f*f)});
      first=pin+slerp(norm(first+hand[1]-pin),swing,s(56,74,f))*leash-hand[1];
   }
   base=first;
   for(int j=0;j<2;j++){
     float k=j?1.f:-1.f;
     shoulder[j]+=base;elbow[j]+=base;hand[j]+=base;
     hip[j]=base+body.x*(k*.094f);
     V toe{j?-.361f+.456f*s(5,32,f):-.676f+.367f*s(25,47,f),.015f+.19f*bell(f,j?18:37,8),j?-.047f:.129f};
     float angle=j?.138f+.269f*fall-.103f*extend:-.229f-.361f*fall-1.304f*extend;
     V swing=norm(V{sn(angle),-cs(angle),.1f*k});
     float launch=s(j?43:36,j?56:54,f);
     V leg=hip[j]+swing*(.903f-.189f*fall*(j?.1f:1.f)+.027f*extend);
     toe=mix(toe,leg,launch);
     if(!j){
       float early=pulse(37,51,64,73,f);
       toe.x=mix(toe.x,.129f,early);
       toe.y+=.186f*bell(f,92,8);
     }
     toe.y=mix(max(.015f,toe.y),toe.y,s(.277f,.423f,toe.x));
     V axis=norm(mix(V{.17f,-1,.095f},swing,launch));
     ankle[j]=toe-axis*.153f;
     V direct=ankle[j]-hip[j];if(len(direct)>.806f)ankle[j]=hip[j]+norm(direct)*.806f;
     tip[j]=ankle[j]+axis*.153f;
     knee[j]=lk(hip[j],ankle[j],.409f,.398f,body.z+X*.327f);
   }
   head=base+body*V{0,.674f,.026f};
   bun=head+body*V{-.035f,.17f,-.068f};
   crosspiece=rz(-.12f+.449f*slip+.068f*sn(f*.109f))*ry(.114f*sn(f*.2f));
   bar=pin-crosspiece.x*.716f;
   thread[0]=pin;point[0]=hand[1];
   thread[1]=bar-crosspiece.x*.91f;point[1]=hand[0];
   thread[2]=bar-crosspiece.x*.702f+crosspiece.z*.421f;point[2]=knee[0];
   thread[3]=bar+crosspiece.x*.217f-crosspiece.z*.41f;point[3]=knee[1];
   thread[4]=bar-crosspiece.x*.28f;point[4]=bun;
   thread[5]=bar-crosspiece.x*.844f+crosspiece.z*.301f;point[5]=ankle[0];
 }
 V slerp(V a,V b,float t){return norm(mix(a,b,t));}
};
void lines(Stage&d,Pose& p){
 static array<float,6> limits=[](){
   array<float,6> L{};
   for(int f=0;f<144;f++){
    Pose q(f);
    for(int j=0;j<6;j++)L[j]=max(L[j],len(q.point[j]-q.thread[j]));
   }
   L[0]=Pose::leash;
   return L;
 }();
 Prop cross{d,p.bar,p.crosspiece};
 cross.box(WOOD,{-.079f,0,0},{.934f,.034f,.053f},wood,.28f);
 cross.box(WOOD,{-.277f,.04f,0},{.049f,.037f,.525f},wood,.31f);
 for(int j=0;j<6;j++){
   V a=p.thread[j],b=p.point[j];Line cable{a,b,limits[j]};
   float rad=j==0?.0091f:.006f;
   d.ell(METAL,a,{.039f,.042f,.034f},gold,{},12);
   d.ell(METAL,b,{.023f,.026f,.022f},gold,{},12);
   vector<V> knots(57);
   for(int i=0;i<=56;i++){
     V q=cable.at(i/56.f);
     // Let slack thread rest across the cushion instead of entering the box.
     float clearance=1.f-s(.206f,.246f,q.x);
     q.y=mix(q.y,max(.013f,q.y),clearance);
     knots[i]=q;
   }
   auto path=[&](float u){return knots[int(u*56+.5f)];};
   d.tube(BRIGHT,56,6,path,j==0?rgb(0xffd069):rgb(0xfad2af),rad);
   for(int k=0;k<2;k++){
     d.tube(FOG,56,5,[&](float u){
       V q=path(u);
       return V{q.x+(.231f+.023f*k)*(q.z+1.73f),q.y-(.137f-.019f*k)*(q.z+1.73f),-1.698f};
     },k?rgb(0x623e58):rgb(0x4d314e),.0064f);
   }
 }
}
void face(Prop h,float f){
 float smile=s(83,133,f),fear=bell(f,63,11),blink=bell(f,66,2.3f)+bell(f,112,2.8f);
 h.d.globe(CAST,38,24,[&](V q,float u,float v){
  V p=q*V{.157f+.014f*q.y,.178f,.151f};float rouge=bell(abs(q.x),.56f,.199f)*bell(q.y,-.189f,.208f)*s(.32f,.65f,q.z);
  return Vertex{h(p),mix(skin,bloom,rouge),p};
 });
 h.egg(VARNISH,{0,.073f,-.042f},{.166f,.147f,.149f},black,{},32,.013f);
 h.egg(VARNISH,{0,.171f,-.108f},{.11f,.108f,.104f},black,{},24);
 h.ring(METAL,{0,.158f,-.053f},rx(1.064f),.119f,.012f,gold);
 for(int i=-4;i<=4;i++){
  float a=i*.282f;
  h.egg(METAL,{.137f*sn(a),.134f+.063f*bell(i*.39f),.112f*cs(a)},{.019f,.026f,.018f},i%2?gold:aqua,{},13);
 }
 for(float k:{-1.f,1.f}){
   Prop g=h.sub({k*.061f,.012f,.138f},ry(k*.338f));
   float open=.029f*(1-blink)+.008f*fear;
   g.egg(EYE,{0,0,0},{.021f,.001f+open,.014f},black);
   g.egg(BRIGHT,{-.006f,.011f,.012f},{.005f,.005f,.004f},porcelain,{},10);
   g.pipe(CAST,[&](float t){return V{(2*t-1)*.038f,.012f+.016f*sn(t*pi)-.011f*blink,.012f};},.004f,black);
   g.pipe(CAST,[&](float t){return V{(2*t-1)*.039f,.047f+.011f*sn(t*pi)+.011f*fear,-.002f};},.004f,black);
   h.egg(METAL,{k*.151f,-.033f,-.004f},{.019f,.031f,.02f},gold);
 }
 h.egg(CAST,{0,-.028f,.148f},{.02f,.027f,.017f},skin);
 h.pipe(GLAZE,[&](float t){return V{.065f*(t-.5f),-.066f-.018f*smile*sn(t*pi),.133f};},.009f,ruby,18,8);
 if(fear>.01f)h.egg(CAST,{0,-.072f,.138f},{.016f,.017f*fear,.009f},black);
}
void dress(Stage&d,Pose&p){
 Prop h{d,p.base,p.body};
 h.shape(SILK,{0,-.043f,0},{0,.444f,0},[&](float u){
    float r=cue(u,{{0,.143f},{.27f,.112f},{.711f,.164f},{.831f,.172f},{1,.11f}});
    return Vertex{{},u<.12f||u>.9f?gold:sea,{r,r*.682f,0}};
 },Z,29,24);
 h.limb(CAST,{0,.413f,0},{0,.579f,.013f},.069f,.052f,skin);
 face(h.sub({0,.674f,.026f},ry(-.227f+.342f*sn(p.f*.067f))*rx(-.123f+.318f*p.fall-.16f*p.extend)*rz(.24f*p.extend)),p.f);
 for(int j=0;j<3;j++){
   auto fabric=[&](float u,float t){
      float a=tau*u+.036f*j;
      float ripple=sn(19*a+1.18f*j+.69f*t);
      float r=.113f+t*(.31f+.028f*j)+.024f*t*ripple;
      float y=.073f-.045f*j-.069f*t-.059f*t*t+sq(t)*(.041f*ripple+.064f*sn(4*a+p.f*.112f)+.072f*p.fall);
      return V{r*sn(a),y,r*cs(a)};
   };
   d.grid(SILK,152,22,[&](float u,float v){V q=fabric(u,v);return Vertex{h(q),v>.926f?gold:j==0?aqua:j==1?porcelain:sea,{u*2.7f,v*.41f,0}};},true);
   h.pipe(METAL,[&](float u){return fabric(u,1);},.008f,gold,150,6);
 }
 for(float k:{-1.f,1.f})h.pipe(METAL,[&](float t){return V{.137f*k*(1-t),.361f-.214f*t,.087f+.022f*sn(pi*t)};},.009f,gold,16,6);
}
void doll(Stage&d,Pose&p){
 Prop h{d};
 for(int i=0;i<2;i++){
   V shoulder=p.shoulder[i],e=p.elbow[i],w=p.hand[i];
   h.egg(CAST,shoulder,{.067f,.063f,.066f},skin);
   h.limb(CAST,shoulder,e,.054f,.041f,skin);
   h.limb(CAST,e,w,.043f,.029f,skin);
   h.egg(WOOD,e,{.041f,.043f,.042f},gold);
   h.ring(METAL,w,orient(w-e),.033f,.009f,gold);
   V direction=norm(w-e+Y*.076f),trans=norm(cross(direction,Z));
   h.egg(CAST,w+direction*.04f,{.033f,.024f,.061f},skin,orient(direction));
   for(int j=0;j<4;j++){
      V a=w+direction*.074f+trans*((j-1.5f)*.014f);
      h.rod(CAST,a,a+direction*(.044f-.011f*abs(j-1.4f))+trans*((j-1.5f)*.006f),.008f,skin,7,.005f);
   }
   h.rod(CAST,w+direction*.031f,w+direction*.069f-trans*.046f,.012f,skin,7,.006f);
   V a=p.hip[i],b=p.knee[i],c=p.ankle[i],q=p.tip[i];
   h.limb(CAST,a,b,.089f,.058f,skin);
   h.egg(METAL,b,{.053f,.055f,.052f},gold);
   h.shape(CAST,b,c,[&](float u){
     float r=cue(u,{{0,.052f},{.299f,.064f},{.7f,.04f},{1,.032f}});
     return Vertex{{},skin,gray(r)};},Z,18,16);
   h.egg(CAST,c,{.036f,.037f,.039f},skin);
   h.limb(SILK,c,q,.042f,.036f,ruby);
   h.egg(SILK,q,{.032f,.023f,.031f},bloom);
   M axis=orient(b-c);
   for(int j=0;j<2;j++)h.pipe(SILK,[&](float u){
      float a=(j?1:-1)*tau*u*1.176f;
      return c+axis*V{.038f*sn(a),.038f*cs(a),.142f*u};
   },.009f,bloom,29,7);
 }
 dress(d,p);
}
void jewel(Stage&d){
 Prop p{d,{-1.264f,-.102f,0}};
 p.box(GLAZE,{0,-.331f,0},{1.492f,.404f,1.077f},lapis,.236f,38);
 for(float y:{.025f,-.564f,-.626f})
   p.pipe(METAL,[&](float u){return V{1.499f*spow(cs(tau*u),.355f),y,1.092f*spow(sn(tau*u),.355f)};},.036f,gold,160,8);
 p.d.grid(GLAZE,74,17,[&](float u,float v){
    V q{1.499f*spow(cs(tau*u),.355f)*v,.094f,1.099f*spow(sn(tau*u),.355f)*v};
    return Vertex{p(q),lapis,q};
 },true);
 p.ring(METAL,{0,.098f,0},rx(pi*.5f),.841f,.014f,gold,72,6);
 for(int j=0;j<24;j++){
   float a=j*tau/24;
   auto petal=p.sub({0,.103f,0},ry(a));
   petal.pipe(METAL,[&](float u){return V{.073f*sn(tau*u),0,.473f+.302f*cs(tau*u)};},.0067f,gold,24,5);
   petal.egg(GLAZE,{0,0,.717f},{.029f,.014f,.051f},j%2?aqua:ruby,{},11);
 }
 p.egg(METAL,{0,.099f,0},{.154f,.017f,.154f},gold);
 for(int j=0;j<11;j++){
   float x=.235f*j-1.174f;
   p.ring(METAL,{x,-.257f,1.074f},M{},.121f,.012f,gold,25,6);
   for(int k=0;k<6;k++){
    float a=tau*k/6;
    p.egg(GLAZE,{x+.065f*sn(a),-.257f+.065f*cs(a),1.076f},{.023f,.056f,.033f},aqua,rz(-a),11);
   }
 }
 tile(d,STAIN,{-10,-4,-1.73f},{10,-4,-1.73f},{10,6,-1.73f},{-10,6,-1.73f},rgb(0x6a4b64));
 for(int i=-5;i<=5;i++){
   float x=i*1.19f;
   d.bar(SILK,{x,-3,-1.717f},{x,5,-1.717f},.018f,rgb(0x97666a));
 }
 for(float k:{-1.f,1.f})d.grid(SILK,68,23,[&](float u,float v){
    V q{k*(2.044f+.565f*sn(v*3)+u*2.65f),5.494f*v-1.461f,-.868f+.268f*sn(29*u+v*4)};
    return Vertex{q,lapis,q};});
}
void shoot(Stage&d){
 Pose p(d.frame);
 V target{-.305f+1.151f*p.slip+.022f*p.extend,.952f-.453f*p.slip+.386f*p.save+.086f*p.extend,.017f};
 V eye=target+V{.738f-1.244f*s(18,140,p.f),.681f-.48f*p.slip,6.289f};
 d.view(eye,target,4.197f+.736f*p.slip+.282f*p.fall,target,11,.024f-.058f*p.slip);
 d.keep=.85f;d.sun({-.231f,.137f,1.f},target,5.96f);d.edge={.62f,.626f,.951f};
 d.ground=rgb(0xdd798b);d.sky=rgb(0xa6d0f1);d.key={.849f,.812f,.663f};d.fill=.113f;d.ambient=.258f;d.grain=1.2f;d.fogAmount=.16f;d.fogColour=rgb(0x372c5a);
 jewel(d);doll(d,p);lines(d,p);
}
}
