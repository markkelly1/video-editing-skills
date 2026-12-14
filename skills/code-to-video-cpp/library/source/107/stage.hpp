// Scale the costume, articulated joints and instrument together.
struct Soloist {
 Pass& p;
 V map(V a)const{return solo+(a-solo)*singerScale;}
 void cylinder(int m,V a,V b,float r,int n,float bevel=0){p.cylinder(m,map(a),map(b),r*singerScale,n,bevel*singerScale);}
 void box(int m,V c,V size,float bevel,Axis a={}){p.box(m,map(c),size*singerScale,bevel*singerScale,a);}
 void ell(int m,V c,V size,int n,int r,Axis a={}){p.ell(m,map(c),size*singerScale,n,r,a);}
 template<class F>void grid(int m,int n,int r,F fn){p.grid(m,n,r,[&](float u,float v){auto pt=fn(u,v);pt.p=map(pt.p);return pt;});}
 template<class F>void patch(int m,int n,int r,F fn,bool wrap=false){p.patch(m,n,r,[&](float u,float v){return map(fn(u,v));},wrap);}
 template<class F>void tube(int m,F fn,float radius,int n,int sides){p.tube(m,[&](float u){return map(fn(u));},radius*singerScale,n,sides);}
};
// The whole four-note phrase lives on the same marked patch used for the rays.
void stage(Pass& g,const Show& q,bool rear){
 const float f=q.f;
 V foot={0,solo.y-.445f*singerScale,solo.z};
 if(rear){
  g.box(wood,{0,.014f,3.943f},{12,.116f,4.187f},.05f);
  g.cast=false;
  g.patch(backdrop,258,25,[&](float u,float v){
   float x=(u-.5f)*6.872f,fold=21*x+.28f*sinf(v*6+x);
   return V(x,4.3f*v,2.927f+.066f*sinf(fold)+.017f*sinf(fold*2));
  });
  for(int k:{-1,1}){
   g.box(plinth,{k*1.832f,1.641f,2.491f},{.155f,3.109f,.214f},.046f);
   for(int j=0;j<15;j++)g.ell(marquee,{k*1.832f,.214f+j*.186f,2.361f},V(.041f),14,8);
   g.cylinder(gold,{k*1.719f,.172f,2.355f},{k*1.719f,3.1f,2.355f},.018f,15);
   // Two receding concentric shells of the proscenium.
   for(int j=0;j<4;j++){
    float r=1.237f+.117f*j;
    g.tube(gold,[&](float t){
     float a=t*1.512f;
     return V(k*r*cosf(a),.677f+r*sinf(a),2.701f+.051f*j);
    },.014f,46,7);
    if(!j)for(int i=0;i<16;i++){
     float a=.102f*i;
     g.ell(marquee,{k*r*cosf(a),.677f+r*sinf(a),2.687f},V(.024f),14,8);
    }
   }
  }
  // A pleated gilt keystone closes the crown of the arch.
  V base={0,1.883f,2.681f};
  for(int i=-3;i<=3;i++){
   V d=rz(Y,.122f*i);
   Axis a={cross(d,Z),d,Z};
   g.box(i%2?plinth:gold,base+d*.213f,{.049f,.441f-.025f*abs(i),.061f},.012f,a);
  }
  g.ell(marquee,base-Z*.022f,V(.073f),20,12);
  g.cast=true;
 }
 // Valanced bandstand with a ring of footlights.
 g.cylinder(plinth,foot-Y*.532f,foot,.525f,77,.035f);
 for(float h:{.006f,.038f,.163f})g.ring(gold,foot-Y*h,Y,.519f,.012f,82,8);
 for(int k=-9;k<=9;k++){
  float a=k*.187f;
  V p=foot+V(.531f*sinf(a),-.098f,-.531f*cosf(a));
  g.ell(marquee,p,V(.018f),14,7);
 }
 Soloist performer{g};
 foot={0,.781f,solo.z};
 float phrase=q.phrase,pulse=q.pulse,bob=q.bob,yaw=q.yaw,nod=q.nod;
 Axis facing={ry(-X,yaw),Y,ry(-Z,yaw)};
 V body=foot+Y*(.234f+bob);
 V head=q.songHead;
 auto look=[&](V p){return head+facing*rx(p,-nod);};
 auto pos=[&](V p){return body+facing*p;};
 for(int k:{-1,1}){
  V toe=foot+V(-k*.053f,.018f,-.012f);
  V knee=toe+V(.013f*k,.074f+bob*.41f,.039f);
  performer.cylinder(copper,toe,knee,.011f,13);
  performer.cylinder(amber,knee,pos({k*.055f,-.062f,0}),.016f,15);
  performer.ell(amber,knee,V(.017f),13,8);
  for(int i=-1;i<=1;i++){
   V end=toe-V(.026f*i,.001f,.052f);
   performer.cylinder(amber,toe,end,.012f,11);
   performer.ell(amber,end,V(.012f),10,5);
  }
 }
 for(int k=-2;k<=2;k++){
  V root=pos({k*.017f,-.059f,-.044f});
  V mid=pos({k*.064f,-.041f,-.151f});
  V tip=pos({k*.097f,-.139f+.074f*phrase+.012f*pulse,-.241f+.011f*abs(k)});
  quill(performer,k%2?saffronVane:bronzeVane,root,mid,tip,facing.x,Y,.051f);
 }
 performer.patch(belly,53,31,[&](float u,float v){
  float a=(u-.5f)*tau,b=pi*(v-.5f);
  float w=cosf(b)*(.978f-.173f*sinf(b));
  return pos({.119f*w*sinf(a),.171f*sinf(b),.109f*w*cosf(a)+.014f*sinf(b)});
 },true);
 // Lift the humerus, unfold the wrist and then fan the primaries into the chord.
 float wave=.5f*(1+cosf(f*.242f-.54f));
 for(int k:{-1,1}){
  float high=sm(94+k*1.61f,115+k*1.61f,f)-.31f*sm(117,127,f);
  float arc=-1.117f+.61f*high+.048f*wave;
  float extension=-.06f+1.195f*high;
  float spread=sm(91,111,f);
  V root=pos({k*.077f,.039f,-.016f});
  auto span=[&](float a){return facing*V(k*cosf(a),sinf(a),0);};
  V joint=root+span(arc)*.091f;
  V wrist=joint+span(extension)*.101f;
  auto bend=[&](float t){return mix(mix(root,joint,t),mix(joint,wrist,t),t);};
  performer.patch(song,16,18,[&](float u,float v){
   float w=.049f-.017f*v;
   V d=norm(bend(v+.006f)-bend(v-.006f));
   V a=cross(d,facing.z);
   return bend(v)+w*(a*cosf(u*tau)+facing.z*.676f*sinf(u*tau));
  },true);
  for(int j=0;j<8;j++){
   float s=j/7.f;
   V base=mix(joint,wrist,s);
   float tilt=-1.471f+.57f*s+high*(1.176f+1.217f*s)+.221f*high*wave;
   float reach=.101f+.141f*s;
   V tip=base+reach*span(tilt)-facing.z*(.051f+.02f*s);
   V mid=mix(base,tip,.542f)+Y*(.023f+high*.028f*s)-facing.z*.014f;
   V lateral=span(tilt+pi*.5f);
   quill(performer,j<1?bronzeVane:j<4?saffronVane:sunVane,base,mid,tip,lateral,facing.z,.034f+.015f*spread);
  }
  for(int j=0;j<6;j++){
   float s=j/5.f;
   V base=mix(root,wrist,s*.927f)+facing.z*.024f;
   float tilt=-1.577f+.465f*s+1.364f*high+.921f*high*s;
   V tip=base+(.079f+.033f*s)*span(tilt)+facing.z*.004f;
   quill(performer,sunVane,base,mix(base,tip,.5f)+facing.z*.031f,tip,span(tilt+pi*.5f),facing.z,.029f);
  }
  // Tailored turquoise bow, pleated over the breast.
  performer.patch(stageblue,18,13,[&](float u,float v){
   float r=.008f+v*.024f;
   return pos({k*(.009f+.061f*v),.102f+.006f*v+r*cosf(tau*u),.108f+r*sinf(tau*u)*.661f+.007f*v*cosf(3*tau*u)});
  },true);
 }
 performer.ell(gold,pos({0,.102f,.115f}),V(.021f),18,10);
 Axis crown={facing.x,facing*rx(Y,-nod),facing*rx(Z,-nod)};
 cheekAndCrown(performer,head,crown,{.162f,.159f,.141f},true);
 float blink=sm(3.91f,0,abs(f-109.f));
 for(int k:{-1,1}){
  Axis b={crown*ry(X,.174f*k),crown.y,crown*ry(Z,.174f*k)};
  eye(performer,look({.056f*k,.014f,.131f}),b,.047f,blink,k,true,phrase);
  quill(performer,bronzeVane,look({.028f*k,.071f,.121f}),
     look({.049f*k,.092f+.018f*phrase,.117f}),look({.097f*k,.067f,.101f}),
     crown.y,crown.z,.0067f);
 }
 // Two ranks of swept crest feathers tremble after the note.
 for(int i=0;i<2;i++)for(int k=-2;k<=2;k++){
  float scale=1-.107f*abs(k);
  V root=look({.013f*k,.123f,-.033f+.043f*i});
  V mid=look({.057f*k-.023f,.217f*scale,.041f*i});
  V tip=look({.058f*k+.021f+.011f*pulse,.218f*scale-.021f*i+.012f*wave,-.092f-.013f*phrase});
  quill(performer,i?sunVane:bronzeVane,root,mid,tip,crown.x,crown.z,.028f);
 }
 float gape=.128f+.369f*phrase+.074f*pulse;
 billPair(performer,look({0,-.034f,.134f}),crown,.053f,.083f,gape);
 // A freestanding ribbon microphone with a split chrome yoke.
 V base=foot+V(-.178f,.009f,-.177f);
 V capsule=base+Y*.364f;
 performer.cylinder(grill,base-Y*.01f,base+Y*.011f,.071f,31,.009f);
 performer.cylinder(mic,base,capsule-Y*.108f,.009f,13);
 for(int k:{-1,1})performer.tube(mic,[&](float t){
  float a=t*pi*.5f;
  return capsule+V(.066f*k*sinf(a),-.111f*cosf(a),0);
 },.009f,20,9);
 performer.box(mic,capsule,{.113f,.173f,.081f},.04f);
 for(int k:{-1,1}){
  performer.ell(gold,capsule+X*(k*.061f),{.018f,.022f,.022f},18,10);
  for(int j=-4;j<=4;j++)performer.box(grill,capsule+V(0,j*.014f,.04f*k),{.081f,.009f,.012f},.004f);
  performer.box(mic,capsule+V(0,0,.047f*k),{.013f,.14f,.01f},.004f);
 }
}
