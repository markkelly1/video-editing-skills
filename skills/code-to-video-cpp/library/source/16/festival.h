// B. The Hour of the Moon. Two lengths of gold-stitched silk over a festival street.
namespace veil {
struct LanternLane: Raster{
 float t,wind;bool plain;
 V moon=V(.051f,.84f,-.53f).unit();
 V cold=V(.023f,.108f,.215f);
 V warm=V(1,.335f,.062f);
 V terra=V(.117f,.013f,.010f);
 V night=V(.0033f,.013f,.029f);
 LanternLane(int w,int h,float q):Raster(w,h),t(q),wind(smooth(.33f,.75f,t)),plain(control()){}
 V sky(V D){
  float R=(D-moon).len();
  V C=mix(V(.015f,.091f,.251f),V(.003f,.008f,.048f),smooth(.12f,1.f,D.y));
  C+=V(.105f,.245f,.42f)*exp(-R*7.f);
  float cc=fb(15*D.x+3*D.z+.64f*t,27*D.z+7*D.x);
  float cirrus=smooth(.48f,.76f,cc);
  C+=V(.019f,.044f,.096f)*cirrus;
  if(R<.129f){
   V rel=(D-moon)*23;
   float m=fb(rel.x,rel.z+rel.y);
   float m2=fb(rel.x*3,rel.z*3);
   float crater=.63f+.34f*smooth(.26f,.70f,m+.25f*(m2-.5f))+.14f*m2;
   C=V(1.97f,2.34f,2.30f)*(crater*(1.3f-.44f*sq(R/.129f))*(1-.16f*cirrus));
  }
  return C;
 }
 V wood(V p,int side){
  float y=p.y,z=p.z+side*1.84f;
  int block=floor((z+2)/5);
  float u=frac((z+2)*.2f),v=frac(y*.318f);
  float m=rnd(block+3*side,42);
  float l=.6f+.40f*noise(z*1.4f,y);
  V c=mix(night,V(.052f,.012f,.009f),m);
  if(u<.042f||u>.96f||v<.052f||v>.963f)c=V(.072f,.011f,.008f);
  if(u>.092f&&u<.91f&&v>.165f&&v<.775f){
   float wx=frac(u*5),wy=frac(v*5.8f);
   float windowlight=.36f+.59f*rnd(block*10+int(u*5),side+floor(y*.318f));
   V glass=warm*(.82f-.65f*v)*windowlight;
   if(windowlight<.49f)glass=cold*.125f;
   bool frame=wx<.095f||wy<.068f||fractDist(wx*4)<.039f;
   bool diagonal=abs(abs(frac(wx*2)-.5f)+abs(wy-.5f)-.4f)<.041f;
   c=frame||diagonal?V(.026f,.007f,.006f):glass;
  }
  if(v>.84f&&v<.86f)c=V(.46f,.15f,.041f);
  return c*l*.62f;
 }
 float height(int block,int side){return 8.3f+3.14f*floor(2.55f*rnd(block,side+177));}
 void city(){
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int i=y*w+x;V D=cam.ray(x,y);
   int side=D.x>0?1:-1;
   float wf=(side*5.3f-cam.eye.x)/D.x;
   float gf=D.y<0?-cam.eye.y/D.y:1e6f;
   V q=cam.eye+D*wf;
   if(gf<wf&&gf<86){
    V p=cam.eye+D*gf;
    float a=fb(p.x*2,p.z*6.f);
    c[i]=mix(V(.023f,.016f,.019f),V(.54f,.155f,.026f),a*a*.82f);
    if(fractDist(p.z)<.019f||fractDist(p.x*.58f+floor(p.z)*.5f)<.02f)c[i]*=.32f;
    d[i]=gf;
   }else if(wf<82&&q.y<height(floor((q.z+side*1.84f+2)/5),side)){
    c[i]=wood(q,side);d[i]=wf;
   }else c[i]=sky(D.unit());
  }
  // Curved eaves with separate ceramic ridges, rails and end beams.
  for(int side:{-1,1})for(int block=-9;block<=3;block++){
   float z=block*5.f-2.f-side*1.84f;
   float H=height(block,side);
   for(float level:{3.14f,6.28f,H}){
    if((level<3.3f&&t>.56f)||level>6.4f)continue;
    bool roof=level==H;
    float overhang=roof?1.37f:.53f;
    V old[6];
    for(int j=0;j<=36;j++){
     float f=j/36.f;
     V p=V(5.32f*side,level,z+5*f);
     V prev;
     for(int k=0;k<=5;k++){
      float g=k/5.f;
      V b=p+V(-side*overhang*g,(roof?.9f:.52f)*(sq(1.f-g)+.68f*fourth((f-.5f)*2.f)*g*g),0.f);
      if(j&&k){
       V A=night*(.46f+.10f*k),B=A*.61f;
       if(k==5)A=V(.087f,.017f,.012f);
       flat(project(prev,{},B),project(b,{},A),project(old[k],{},A),project(old[k-1],{},B));
      }
      if(k&&roof)stroke(prev+Y*.024f,b+Y*.024f,.025f,cold*.24f);
      if(k)old[k-1]=prev;
      prev=b;
     }
     if(j){
      stroke(old[5],prev,.046f,V(.126f,.029f,.009f));
      stroke(old[5]+Y*.043f,prev+Y*.043f,.021f,cold*.52f);
     }
     old[5]=prev;
     if(j%4==0){
      V knee=p-V(side*.98f*overhang,0,0);
      stroke(knee,p-Y*.6f,.051f,terra*.6f);
      if(!roof)stroke(p-Y*3.14f,p,.079f,terra*.53f);
     }
    }
   }
  }
  // A tower at the far bend in the lane.
  for(int k=0;k<7;k++){
   float r=4.62f-.46f*k,y=k*2.7f-.4f;
   V p(0,y,-38);
   for(int side=0;side<8;side++){
    float a=side*PI*.25f+.39f;
    V m=dir(a),n=dir(a+PI*.25f);
    V A=p+m*r*.71f,B=p+n*r*.71f,C=A+Y*2.2f,D=B+Y*2.2f;
    flat(project(A,{},terra),project(B,{},terra),project(D,{},warm*.4f),project(C,{},warm*.4f));
    for(int j=0;j<7;j++){
     V q=mix(A,B,j/7.f);
     stroke(q,q+Y*2.2f,.066f,night);
    }
    V A1=p+m*r+Y*2.76f,B1=p+n*r+Y*2.76f;
    flat(project(A1,{},cold*.14f),project(B1,{},night),project(D+Y,{},cold*.65f),project(C+Y,{},cold*.6f));
    stroke(A1,B1,.078f,warm*.62f);
   }
  }
  stroke(V(0,18,-38),V(0,24.2f,-38),.17f,.032f,cold*.66f,warm);
 }
 void lamp(V P,V axis,float size,float seed,bool flame=false){
  if(!in(P,size*2.3f))return;
  V H=axis.unit(),A=H.cross(Z).unit(),B=A.cross(H);
  float r=size, tall=size*(flame?1.56f:1.07f);
  V base=flame?V(2.5f,1.05f,.17f):mix(V(.61f,.001f,.004f),V(2.04f,.019f,.002f),seed);
  V gold=V(.62f,.27f,.035f),dark=V(.036f,.008f,.009f);
  ellip(P,A*r,H*tall,B*r,[&](int j,float z,V n,V p){
   float v=p.y;
   float angle=atan2(p.z,p.x),rib=cos(16*angle);
   float glow=gauss((v+(flame?.46f:.20f))*1.8f);
   V C=base*(.32f+.65f*glow)+V(4.11f,.81f,.072f)*glow*sq(sat(n.dot((cam.eye-P).unit())));
   C*=.80f+.2f*sin(31*v);
   C*=.82f+.18f*smooth(-1.f,-.66f,rib);
   if(abs(v)>.79f)C*=.27f;
   if(abs(abs(v)-.74f)<.021f)C=gold;
   if(!flame&&abs(v)<.32f){
    float u=abs(frac(angle*4/TAU)-.5f)-.22f;
    if(abs(abs(v)+1.4f*u)<.038f)C=gold*1.7f;
   }
   d[j]=z;c[j]=C;
  });
  for(int s:{-1,1}){
   V cap=P+H*(tall*.885f*s);
   ellip(cap,A*(size*.54f),H*(size*.145f),B*(size*.54f),[&](int j,float z,V n,V p){
    c[j]=s<0&&flame?warm*2.f:mix(dark,gold,.6f*sat(n.y+.45f));
    d[j]=z;
   });
  }
  if(!flame){
   V edge=P-H*tall,cord=edge-H*size*.48f;
   stroke(edge,cord,.017f,gold);
   ball(cord,size*.148f,[&](int j,float z,V n,V ray){d[j]=z;c[j]=gold*(.5f+.45f*n.z);});
   for(int i=0;i<6;i++){
    V a=cord+dir(TAU*i/6)*.017f;
    V b=a-H*(size*(.45f+.42f*hash(i)))+X*(.05f*sin(22*t+4*seed)+.04f*rnd(i,25));
    stroke(a,b,.013f,.006f,gold,terra);
   }
  }
 }
 float stringY(float x){return 5.54f+.026f*x*x;}
 void garland(float z,float seed){
  V a;
  float swing=.055f*sin(2.f*TAU*t+10*seed)+.32f*gauss((t-.53f-.009f*z)/.09f);
  for(int i=0;i<=40;i++){
   float x=(i-20)*.265f;
   V p=V(x,stringY(x),z+.12f*sin(4*seed+x));
   if(i)stroke(a,p,.017f,V(.043f,.016f,.007f));
   a=p;
   if(i>0&&i<40&&(i+1)%4==0&&abs(x)>1.0f){
    V axis=V(-swing+.05f*cos(t*11+x*7),1,-.056f*cos(z+t*8+x)).unit();
    float r=.245f+.05f*rnd(i,z*16);
    V center=p-axis*(.53f+.17f*cos(x*3+seed));
    stroke(p,center,.009f,V(.053f,.024f,.014f));
    lamp(center,axis,r,rnd(i,z*15));
   }
  }
 }
 // A gust lifts each side of the canopy by bending successive spans across its grain.
 struct Cell{V p,n,a;};
 void silk(int side){
  constexpr int across=89,along=579;
  constexpr float length=47.f;
  vector<Cell> cloth((across+1)*(along+1));
  auto at=[&](int i,int j)->Cell&{return cloth[j*(across+1)+i];};
  for(int j=0;j<=along;j++){
   float z=14.f-length*j/along;
   float q=smooth(.38f,.72f,t+.012f*(z+4.f)+.018f*side);
   float A=1.27f*q+.045f*sin(12*t+z*1.24f);
   V p=V(4.43f*side,7.62f+.12f*sin(z*.80f),z);
   for(int i=0;i<=across;i++){
    float u=i/float(across);
    float v=TAU*u;
    float phase=9.42f*u+z*.93f-17*t+.56f*side;
    float phi=A-.21f-.62f*cos(v*.46f)+.45f*sin(phase)+.36f*sin(u*24-2*z+21*t)+.22f*sin(43*u+sin(z*3)+t*19);
    float whip=.24f*q*sin(14*t+.7f*z+2.6f*v);
    phi+=whip;
    if(i)p+=V(-side*cos(phi),sin(phi),0)*(5.33f/across);
    V m=p+Z*(.12f*sin(6*u+1.6f*z+8*t)*u+.23f*q*sin(7*t+side)*u);
    at(i,j)={m,{},V(u,z,q)};
   }
   V seam=V(.006f*side,6.67f+.32f*sin(z*.84f+10*t)+.092f*sin(z*2+17*t),z);
   V correction=(seam-at(across,j).p)*(1-q);
   // The wind gets under one hem first. Stagger the depth of the two folds
   // only during the parting, then let their original high arc take over.
   float part=smooth(.006f,.222f,q)*(1-smooth(.33f,.81f,q));
   float seamMargin=.006f+1.96f*sq(q)+.284f*part;
   float gapMove=max(0.f,seamMargin-(at(across,j).p.x+correction.x)*side);
   for(int i=across-11;i<across;i++){
    float v=i/float(across);
    float backing=side*(at(i,j).p.x+v*correction.x);
    gapMove=max(gapMove,(seamMargin-.002f-backing)/sq(v));
   }
   for(int i=1;i<=across;i++){
    V& p=at(i,j).p;
    float u=i/float(across);
    p+=correction*u+X*(float(side)*sq(u)*gapMove);
    p+=V(0,.076f,.226f)*(part*side*sq(u));
    float clearance=stringY(p.x)+.19f;
    float bend=p.y-clearance;
    p.y=clearance+.5f*(bend+sqrt(bend*bend+.024f));
   }
  }
  for(int j=0;j<=along;j++)for(int i=0;i<=across;i++){
   V width=at(min(i+1,across),j).p-at(max(i-1,0),j).p;
   V longwise=at(i,min(j+1,along)).p-at(i,max(j-1,0)).p;
   at(i,j).n=width.cross(longwise).unit()*float(side);
  }
  auto shader=[&](int ix,float z,V n,V aux){
   float u=aux.x,v=aux.y,q=aux.z;
   V D=cam.ray(ix%w,ix/w);
   V p=cam.eye+D*z;D=D.unit();n=n.unit();
   float edge=min(u,1-u);
   float toLamp=fractDist((p.z+5.5f)/4.8f)*4.8f;
   V bulb=V(2.53f*side-p.x,5.12f-p.y,-(frac((p.z+5.5f)/4.8f+.5f)-.5f)*4.8f).unit();
   float transmission=sq(n.dot(moon));
   float behind=exp(-94*(1.f-moon.dot(D)));
   float moonThrough=(1-smooth(.124f,.146f,(D-moon).len()))*.75f;
   float folds=abs(n.dot(D));
   float diffuse=abs(n.dot(bulb));
   float upward=sat(-n.y);
   float s=.10f+.61f*diffuse+.38f*transmission;
   float line=1-fractDist(v/1.92f)*2;
   float weave=1+.017f*sin(890*u)+.018f*sin(v*183);
   V dye=mix(V(.031f,.00027f,.0041f),V(1.16f,.0062f,.016f),s*.83f);
   if(!plain){
    dye*=.17f+.85f*folds+.47f*upward;
    float falling=exp(-sq(p.y-6.4f)*.085f);
    dye*=.23f+.77f*falling;
    dye+=V(1.5f,.155f,.095f)*(behind*.86f+moonThrough)*(.36f+.64f*transmission);
    dye+=V(1.8f,.079f,.025f)*exp(-sq(toLamp*1.2f)-sq((abs(p.x)-2.41f)*.98f))*sq(diffuse)*falling;
    V reflection=D.reflect(n);
    float sheen=eighth(sat(reflection.dot(bulb)))+.62f*fourth(sat(-reflection.dot(moon)));
    dye+=V(.35f,.047f,.055f)*sheen+V(.025f,.018f,.071f)*sq(1-folds);
    dye*=weave;
   }
   float x=u*5.6f,y=v;
   float U=frac(x/1.68f+.5f*floor(y/1.92f))-.5f;
   float Vv=frac(y/1.92f)-.5f;
   float radius=sqrt(U*U+Vv*Vv),angle=atan2(U,Vv);
   float petal=.206f+.082f*cos(angle*7+1.8f*radius);
   float stitch=min(abs(radius-petal),abs(radius-.57f*petal));
   if(stitch<.011f||abs(radius-.068f)<.010f)dye*=1.75f;
   if(radius<petal)dye+=V(.066f,.009f,.016f)*(.6f+.4f*sin(94*radius));
   bool metallic=abs(edge-.021f)<.004f||abs(edge-.084f)<.003f||abs(edge-.094f)<.0016f;
   if(edge<.01f)dye=V(.058f,.003f,.012f);
   if(edge>.026f&&edge<.078f){
    float a=(edge-.052f)*5.6f,b=(frac(v/.36f)-.5f)*.36f;
    if(abs(abs(a)+abs(b)-.106f)<.019f||a*a+b*b<.0023f)metallic=true;
    dye*=.38f;
   }
   if(metallic)dye=V(1.12f,.51f,.084f)*(.35f+.64f*diffuse+1.1f*fourth(transmission));
   if(line>.986f)dye*=.69f;
   c[ix]=dye;
   d[ix]=z;
  };
  Vert row[across+1];
  for(int j=0;j<=along;j++){
   Vert old,prev;
   for(int i=0;i<=across;i++){
    Cell v=at(i,j);auto now=project(v.p,v.n,v.a);
    if(i&&j)quad(old,row[i],now,prev,shader);
    old=row[i];prev=row[i]=now;
   }
   // Opposing tassels alternate along the seam and blow outwards with their cloth.
   if((j+(side>0?4:0))%8==0){
    V p=at(across,j).p;
    V s=V((.066f+wind*.22f)*side+.046f*sin(j+t*16),-.264f,.09f*cos(j+13*t));
    V gold=V(.81f,.23f,.026f);
    stroke(p,p+s*.66f,.012f,gold);
    for(int k=0;k<4;k++)stroke(p+s*.6f,p+s+X*((k-1.5f)*.024f),.017f,.012f,gold,terra);
   }
  }
 }

 void flying(V P,V axis,float radius,float seed){
  if(!in(P,radius*2.4f))return;
  V H=axis.unit(),U=H.cross(Z).unit(),W=U.cross(H);
  V flame=V(7.7f,2.18f,.29f);
  V top=mix(V(.38f,.018f,.004f),V(1.43f,.16f,.001f),seed);
  float flicker=.88f+.10f*sin(93*t+174*seed)+.03f*sin(167*t+4*seed);
  V light=V(3.4f,.78f,.069f)*flicker;
  Vert row[13];
  float widths[6]={.51f,.67f,.96f,1.f,.91f,.02f};
  float levels[6]={-1.42f,-1.09f,-.34f,1.30f,1.51f,1.63f};
  for(int j=0;j<6;j++){
   Vert old,prev;
   for(int i=0;i<=12;i++){
    float a=(i+seed*.67f)*TAU/12;
    V side=(U*cos(a)+W*sin(a));
    V pos=P+(H*levels[j]+side*widths[j])*radius;
    V lit=mix(light,top,smooth(-1.1f,1.38f,levels[j]));
    lit*=.78f+.28f*sat(side.dot((cam.eye-P).unit()))+.11f*cos(a*4);
    Vert now=project(pos,{},lit);
    if(j&&i)flat(old,row[i],now,prev);
    if(j&&i%3==0)stroke(P+(H*levels[j-1]+side*widths[j-1])*radius+side*.002f,pos+side*.002f,radius*.025f,top*.89f);
    if(i&&j==0)stroke(P+(H*levels[0]+(U*cos(a-TAU/12)+W*sin(a-TAU/12))*widths[0])*radius,pos,radius*.06f,terra);
    old=row[i];prev=row[i]=now;
   }
  }
  V lip=P-H*(radius*1.43f);
  ball(lip,radius*.248f,[&](int j,float z,V n,V r){d[j]=z;c[j]=flame*flicker;});
  ellip(lip+H*(radius*.12f),U*(radius*.52f),H*(radius*.1f),W*(radius*.52f),[&](int j,float z,V n,V p){
   d[j]=z;c[j]=mix(terra,light,.23f*sq(n.y));
  });
  stroke(lip-U*radius*.55f,lip+U*radius*.55f,radius*.04f,terra*.7f);
 }
 void crowd(){
  if(t>.56f)return;
  for(int i=0;i<25;i++)for(int j=0;j<8;j++){
   float seed=rnd(i,j),m=rnd(i+18,j-3),q=rnd(i+34,j+78);
   float age=t*12.f+m*TAU;
   float x=(j-3.5f)*1.17f+(seed-.5f)*.29f;
   float z=6.5f-i*1.45f-2.4f*t+.21f*(m-.5f);
   V base=V(x,0,z);
   float height=1.56f+.22f*seed+.062f*cos(age*2);
   V crown=base+Y*height+X*(.036f*cos(age));
   if(!in(crown,1.44f))continue;
   V robe=mix(V(.004f,.023f,.058f),V(.185f,.016f,.014f),sq(seed));
   V hat=mix(V(.038f,.022f,.018f),V(.61f,.12f,.021f),q);
   // The near ranks notice the silk first. Move the cap, chin ties and head
   // about the same neck pivot, with some walkers still watching the road.
   float cue=.004f+.012f*i+.067f*m;
   float watch=smooth(cue,cue+.12f+.059f*q,t);
   float pitch=.032f*sin(age)+(.245f+.202f*q)*watch*(m>.18f?1.f:.24f);
   float yaw=(.123f*x+.24f*(seed-.5f))*watch+.079f*sin(age);
   V side=rotate(X,Y,yaw);
   V up=rotate(rotate(Y,side,pitch),Z,.069f*cos(age)+.051f*(q-.5f));
   V back=side.cross(up).unit();side=up.cross(back).unit();
   V occiput=crown-Y*.215f+up*.144f;
   V center=occiput+up*(.14f+.036f*seed);
   for(int a=0;a<14;a++){
    float u=a*TAU/14,v=(a+1)*TAU/14;
    V A=dir(u),B=dir(v);
    V light=V(.36f+.64f*abs(cos(u)));
    V hem=base+Y*.086f+X*(.053f*cos(age));
    V shoulder=crown-Y*.315f;
    V c1=robe*light*(a%2?.68f:.95f);
    flat(project(hem+A*.344f,{},c1*.31f),project(hem+B*.344f,{},c1*.31f),project(shoulder+B*.264f,{},c1),project(shoulder+A*.264f,{},c1));
    V X1=shoulder+V(A.x*.264f,.085f,A.z*.19f),X2=shoulder+V(B.x*.264f,.085f,B.z*.19f);
    flat(project(shoulder+A*.264f,{},c1),project(shoulder+B*.264f,{},c1),project(X2,{},c1*1.41f),project(X1,{},c1*1.3f));
    flat(project(X1,{},c1*1.2f),project(X2,{},c1*1.16f),project(crown-Y*.075f,{},c1*.31f));
    stroke(X1,X2,.011f,V(.32f,.123f,.048f)*.57f);
    if(a%3==0)stroke(X1,hem+A*.354f,.009f,c1*1.82f);
    float w=.388f+.083f*seed;
    A=side*A.x+back*A.z;B=side*B.x+back*B.z;
    V tip=center+up*(.154f+.061f*m)+side*(.046f*(seed-.5f));
    flat(project(tip,{},hat*1.1f),project(center+A*w,{},hat*.38f),project(center+B*w,{},hat*.71f));
    stroke(center+A*w,center+B*w,.011f,warm*.43f);
    stroke(tip,center+A*w,.006f,hat*.27f);
    stroke(mix(tip,center+A*w,.80f),mix(tip,center+B*w,.80f),.008f,hat*.99f);
   }
   ellip(occiput,side*.158f,up*.191f,back*.168f,[&](int k,float z,V n,V p){d[k]=z;c[k]=V(.018f,.008f,.014f)*(.64f+.58f*n.z);});
   for(int s:{-1,1})stroke(center+side*(s*.14f)+back*.046f,crown-Y*.25f+Z*.112f,.021f,robe*.86f);
   if((i+3*j)%5==0){
    V staff=crown+X*.32f;
    V end=staff+Y*(1.2f+.5f*seed)+X*(.14f*sin(age));
    V elbow=crown+V(.31f,-.52f,.04f);
    V grip=mix(staff-Y*.94f,end,.33f);
    V shoulder=crown+V(.194f,-.29f,.02f);
    for(int a=0;a<8;a++){
     V A=dir(TAU*a/8),B=dir(TAU*(a+1)/8);
     V lit=robe*(1.26f+.43f*A.x);
     flat(project(shoulder+A*.099f,{},lit),project(shoulder+B*.099f,{},lit),project(elbow+B*.087f,{},lit*.59f),project(elbow+A*.087f,{},lit*.58f));
     flat(project(elbow+A*.087f,{},lit),project(elbow+B*.087f,{},lit),project(grip+B*.065f,{},lit*1.31f),project(grip+A*.065f,{},lit*1.31f));
    }
    ellip(grip,X*.073f,Y*.064f,Z*.057f,[&](int j,float z,V n,V p){d[j]=z;c[j]=V(.28f,.093f,.032f)*(.63f+.19f*n.z);});
    for(int i=-1;i<3;i++)stroke(grip+V(-.019f,i*.021f,.044f),grip+V(.044f,i*.021f,.048f),.008f,V(.31f,.086f,.027f));
    stroke(staff-Y*.94f,end,.023f,V(.31f,.065f,.014f));
    stroke(end,end-X*.31f,.025f,warm*.37f);
    stroke(end-X*.31f,end-X*.31f-Y*.11f,.01f,warm*.67f);
    lamp(end-X*.31f-Y*.244f,Y,.185f,m);
   }
  }
 }
 void paint(){
  float rising=smooth(.16f,.91f,t),angle=(10.f+45.4f*rising)*PI/180;
  V eye=V(.36f*sin(t*7)-.20f,3.48f+1.32f*rising,9.8f-15.2f*smooth(-.17f,.96f,t));
  V aim=V(.05f*sin(7*t),sin(angle),-cos(angle));
  cam.aim(w,h,eye,eye+aim,57.f-5.f*rising,0,V(.075f*sin(7*t),1,0));
  city();
  crowd();
  for(int i=-7;i<=3;i++)if(i!=0)garland(-5.5f+4.8f*i,hash(i+9));
  silk(-1);silk(1);
  for(int k=0;k<70;k++){
   float age=t-.491f-.31f*hash(991+k)-.14f*hash(k+13);
   if(age<-.05f)continue;
   float y=2.f+age*(24.f+32.f*hash(220+k));
   if(y<1.7f)continue;
   float laneZ=-7.2f-13.3f*hash(k+13);
   float path=smooth(.38f,.72f,t+.012f*(laneZ+4.f)-.018f);
   float clearance=.24f+1.46f*sq(path)+1.26f*smooth(9.2f,14.f,y);
   V P=V((2*hash(k+50)-1)*clearance+age*.31f,y,laneZ);
   flying(P,V(.21f*sin(k+7*t),1,.19f*cos(k+6*t)),.121f+.149f*hash(656+k),hash(k));
  }
  for(int i=0;i<w*h;i++){
   if(d[i]>=1e6f)continue;
   float hazy=.68f*smooth(7,39,d[i]);
   c[i]=mix(c[i],V(.011f,.032f,.084f),hazy);
  }
  bloom(.34f,.67f,.011f,.017f,V(1,.89f,.92f));
  bloom(.19f,.64f,.038f,.072f,V(1,.72f,.47f));
 }
};
}
void festival(int w,int h,int f){
 int s=ssq();veil::LanternLane a(w*s,h*s,f/143.f);a.paint();a.rgb(w,h,.014f,1.04f,f,2);
}
