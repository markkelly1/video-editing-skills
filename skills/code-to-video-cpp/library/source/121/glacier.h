#pragma once
namespace glacier{
enum{FIR=81,RIME,ICE,VELVET,SEAL,HOOF,BONE,DRIFT,GLINT,SLIVER,PELT};
const Ink umber(0x863424,PELT),red(0xc95321,PELT),chestnut(0x9c3d22,PELT),cream(0xffdfa2,PELT),dark(0x331623,VELVET),hoof(0x27172a,HOOF),tine(0xf7ba76,BONE);
float run(float f){float t=max(0.f,f-27);return .161f*(t<15?sq(t)/30:t-7.5f);}
constexpr float ceiling=3.234f;
float roof(float x,float z){
 return ceiling+.049f*noise(.68f*x,.89f*z)+.016f*noise(3*x,3*z)+.049f*sinf(1.47f*x-.38f*z)+.083f*cosf(1.092f*z);
}
struct Beat{
 float f,x,bound,phase,gait,toss,mime,frost,turn;
 V trace;
 Basis body,brow,skull;
 Beat(float frame):f(frame){
  x=run(f);
  phase=(f-36)/19.3f;
  gait=ease(28,49,f);
  float bob=.116f*cosf(tau*(phase-.785f))+.073f*cosf(tau*(phase*2-.626f));
  toss=kf(f,{{0,0},{10,-.532f},{19,1},{22,.876f},{29,-.148f},{45,.06f},{75,0},{121,.016f},{140,.337f}});
  bound=.18f*toss+.029f*sinf(f*.21f)+bob*gait+.122f*bell((f-42)*.24f);
  float pitch=.073f*toss-.094f*gait*cosf(tau*(phase-.134f));
  body=Basis{{x,1.198f+bound,0}}.roll(pitch);
  float glide=.065f*gait*cosf(tau*(phase-.14f));
  turn=-.177f-.124f*bell((f-13)*.113f)-.223f*ease(112,143,f);
  V poll=body.at(.966f-.203f*toss+.121f*gait,.631f+.221f*toss-.133f*gait+glide,0);
  brow=Basis{poll}.yaw(turn).roll(.021f*toss-.076f*gait+.023f*sin(f*.11f));
  skull=brow.roll(-.531f+.498f*toss+.176f*ease(109,143,f));
  mime=(f-41.f)/18.24f;
  float advance=ease(42,94,f);
  trace={.012f+run(f-12.53f)+5.124f*advance,0,-.36f+.123f*cosf(mime*tau)*gait};
  frost=control?0:ease(17,28,f);
 }
};
struct Branch{ V a,b;float r,s; };
vector<Branch> rack(int k){
 vector<Branch> tree;
 auto limb=[&](V a,V b,V c,float r,float s,int count=6){
  for(int i=0;i<count;i++){
    float u=float(i)/count,v=(i+1.f)/count;
    tree.push_back({bz(a,b,c,u),bz(a,b,c,v),mix(r,s,u),mix(r,s,v)});
  }
 };
 V A={0,.01f,0},B={-.24f,.31f,.193f*k},C={-.574f,.521f,.369f*k};
 V D={-.904f,.648f,.496f*k},E={-1.198f,1.104f,.613f*k};
 limb(A,{-.053f,.227f,.137f*k},B,.065f,.052f);
 limb(B,{-.445f,.488f,.321f*k},C,.053f,.041f);
 limb(C,{-.797f,.557f,.417f*k},D,.042f,.033f);
 limb(D,{-1.134f,.77f,.582f*k},E,.034f,.004f);
 limb({-.094f,.184f,.106f*k},{.072f,.218f,.111f*k},{.136f,.48f,.191f*k},.037f,.003f);
 limb(B,{.009f,.391f,.239f*k},{-.034f,.761f,.258f*k},.039f,.004f);
 limb(C,{-.328f,.732f,.389f*k},{-.372f,1.028f,.409f*k},.036f,.004f);
 limb(D,{-.691f,.887f,.508f*k},{-.773f,1.222f,.519f*k},.032f,.004f);
 limb({-1.072f,.846f,.557f*k},{-1.033f,1.045f,.583f*k},{-1.018f,1.193f,.607f*k},.024f,.003f);
 return tree;
}
void antlers(Shape&s,const Beat&a){
 for(int k:{-1,1}){
   Basis b=a.brow.shift({-.103f,.116f,k*.12f}).roll(.089f*k);
   s.oval(b,{0,.029f,0},{.092f,.102f,.077f},tine,16,10);
   s.torus(b.at(0,.051f),b.x,b.z,.084f,.018f,dark,18,6);
   for(auto& t:rack(k)){
     V p=b.at(t.a),q=b.at(t.b);
     s.tube(p,q,t.r,t.s,tine,13);
     s.ball(p,t.r,tine,11,7);
   }
 }
}
struct Stamp{
 vector<Branch> shape;
 V trace;
 float f,depth,phase;
 Stamp(const Beat&a):trace(a.trace),f(a.f),depth(a.frost),phase(a.mime){
   if(!depth)return;
   float wide=.946f+.086f*sinf(a.mime*tau)*a.gait;
   float tilt=.132f*sinf(a.mime*tau)*a.gait;
   for(int k:{-1,1}){
     auto squash=[&](V p){
       V v{k*(.097f+1.439f*abs(p.z)-.683f*p.x+.019f*p.y)*wide,0,-1.294f+1.72f*p.y+.149f*p.x};
       V h=a.brow.at(p+V(-.103f,.116f,k*.12f));h.y=0;
       return mix(h,trace+rotate(v,Y,tilt),ease(17,37,f));
     };
     for(auto t:rack(k)){
       V p=squash(t.a),q=squash(t.b);
       shape.push_back({p,q,.044f+1.641f*t.r,.044f+1.641f*t.s});
     }
   }
   if(f>17)shape.push_back({squashPoint(-1,a),squashPoint(1,a),.131f,.131f});
 }
 V squashPoint(int k,const Beat&a)const{
  V h=a.brow.at({-.103f,.125f,k*.12f});h.y=0;
  return mix(h,trace+V(k*.102f,0,-1.283f),ease(17,37,f));
 }
 float recess(V p)const{
   if(!depth||abs(p.x-trace.x)>2.412f||abs(p.z-trace.z)>2.211f)return 0;
   float h=0;
   for(auto& t:shape){
     V d=t.b-t.a,q=p-t.a;
     if(abs(q.x)>.432f||abs(q.z)>.509f)continue;
     float u=sat(dot(q,d)/max(.000001f,len2(d)));
     float r=mix(t.r,t.s,u);
     float h2=sat(1-len2(q-d*u)/sq(r));
     h=max(h,(.085f+.965f*r)*sqrtf(h2)*sqrtf(sqrtf(h2)));
   }
   return h*depth;
 }
};
void ice(Shape&s,const Beat&a){
 Stamp cut(a);
 // A fine patch follows the moving tool. Its outer rows ease into the wider slab.
 auto axis=[](float u){
  float t=u*2-1;
  return t*3.111f+copysignf(27*sq(sat((abs(t)-.731f)/.269f)),t);
 };
 s.mesh(322,274,[&](float u,float v){
    V p=cut.trace+V(axis(u),0,axis(v));
    float ridge=-3.58f+.283f*sin(.852f*p.x)+.158f*noise(1.701f*p.x,0);
    p.z=max(ridge,p.z);
    float h=roof(p.x,p.z);
    p.y=h+cut.recess(p);
    return p;
 },Ink(0x134584,ICE));
 // A cut ice shelf ends against the sunrise. The frozen fringe hangs
 // from exactly the same lower surface that carries the moving negative.
 auto ridge=[](float x){
  return -3.58f+.283f*sin(.852f*x)+.158f*noise(1.701f*x,0);
 };
 for(int i=0;i<325;i++){
   float x=i*.121f-9.8f;
   if(abs(x-a.x)>12.8f)continue;
   float z=ridge(x)+.063f;
   float y=roof(x,z);
   float h=.171f+.814f*sq(randf(i,8))+.803f*sq(.5f+.5f*sinf(x*3.017f));
   float w=.043f+randf(i)*.093f;
   V p{x,y+.141f,z};
   Basis b=Basis{p}.roll(signedf(i,43)*.091f);
   s.turn(b,{{-h,.006f},{-.673f*h,.34f*w},{-.531f*h,.441f*w},{-.46f*h,.575f*w},{-.21f*h,.775f*w},{-.091f*h,w},{.031f,w*1.3f}},
     Ink(0x549bc1,GLINT),7,1,false);
   if(i%3==0)s.ball(b.at(0,-h),.019f,Ink(0x89dbfa,GLINT),7,5);
 }
 s.mesh(378,9,[&](float u,float v){
   float x=41*u-11,z=ridge(x)+.041f*sinf(11*v);
   return V(x,roof(x,z)+.547f*v,z);
 },Ink(0x8cc7dd,GLINT));
 for(int j=0;j<21;j++){
   float x=-8+j*1.761f+.712f*signedf(j);
   if(abs(x-a.x)>11)continue;
   for(int i=0;i<9;i++){
    float z=-2.384f-.603f*randf(i,j);
    float x0=x+signedf(i,j)*.339f;
    float y=roof(x0,z);
    float h=.124f+.804f*sq(randf(j,i));
    float r=.044f+.082f*randf(j,42+i);
    s.turn({{x0,y,z}},{{-.88f*h,.005f},{-.37f*h,.36f*r},{-.14f*h,.736f*r},{.078f,r*1.44f}},Ink(0x3d8eb6,GLINT),8,1,false);
   }
 }


}
void tuft(Shape&s,V p,V tip,V normal,float wide,Ink ink){
 V u=unit(cross(normal,tip-p))*wide;
 V m=mix(p,tip,.41f);
 s.quad(p-u*.504f,p+u*.504f,m+u*.414f,m-u*.414f,ink);
 s.tri(m+u*.414f,tip,m-u*.414f,ink);
}
void face(Shape&s,const Beat&a){
 Basis b=a.skull;
 float f=a.f;
 s.loft({{b.at(-.269f,-.053f),.058f,.083f},{b.at(-.203f,-.028f),.142f,.169f},{b.at(-.082f,.0f),.175f,.184f},
    {b.at(.027f,0),.169f,.173f},{b.at(.149f,-.016f),.124f,.134f},{b.at(.315f,-.011f),.092f,.101f},
    {b.at(.436f,-.035f),.111f,.111f},{b.at(.503f,-.031f),.04f,.047f}},b.z,chestnut,31,4,.893f);
 float breath=.072f*bell((f-31)*.163f)+.038f*sq(sin(a.phase*pi))*a.gait;
 Basis jaw=b.shift({.082f,-.115f,0}).roll(-breath);
 s.loft({{jaw.at(-.103f,0),.128f,.114f},{jaw.at(.011f,-.028f),.113f,.079f},{jaw.at(.134f,-.014f),.074f,.05f},
   {jaw.at(.289f,-.044f),.09f,.036f},{jaw.at(.372f,-.028f),.052f,.028f},{jaw.at(.391f,-.018f),.006f,.009f}},b.z,cream,25,3);
 s.oval(b,{.481f,.002f,0},{.066f,.073f,.105f},hoof,23,13);
 for(int k:{-1,1}){
  float blink=1-.968f*max(bell((f-20)*.645f),bell((f-94)*.723f));
  Basis eye=b.shift({.026f,.042f,.152f*k}).yaw(.153f*k).roll(.109f);
  s.oval(eye,O,{.084f,.056f,.03f},cream,20,10);
  s.oval(eye,{.007f,.004f,.009f*k},{.066f,.044f*blink,.033f},dark,20,10);
  s.oval(eye,{.018f,.007f,.026f*k},{.042f,.035f*blink,.023f},{0xa3450a,SEAL},18,9);
  s.oval(eye,{.026f,.008f,.037f*k},{.03f,.029f*blink,.019f},{0x1c0d16,SEAL},18,10);
  s.ball(eye.at(.036f,.019f,.055f*k),.0107f*blink,{0xfff0d4,LUME},10,6);
  s.wire(eye.at(-.073f,-.007f,.014f*k),eye.at(-.031f,.046f*blink+.019f,.054f*k),eye.at(.067f,.007f,.019f*k),.013f,dark,9,7);
  s.oval(b,{.497f,.019f,.078f*k},{.035f,.019f,.017f},dark,12,8);
  s.wire(b.at(.311f,-.094f,.065f*k),b.at(.393f,-.141f,.102f*k),b.at(.471f,-.089f,.064f*k),.009f,dark,10,6);
  float wiggle=.183f*sinf(f*.218f+k*1.784f)-.423f*a.gait;
  V p=a.brow.at(-.166f,.074f,.107f*k),q=a.brow.at(-.45f,.196f+wiggle*.193f,.383f*k);
  s.loft({{p,.052f,.049f},{mix(p,q,.451f)+Y*.029f,.053f,.094f},{mix(p,q,.78f),.024f,.073f},{q,.002f,.003f}},a.brow.z,red,19,4);
  V d=unit(q-p);
  V n=unit(cross(d,Y))*-float(k);
  s.oval(mix(p,q,.511f)+n*.041f+Y*.014f,d*.137f,Y*.063f,n*.024f,cream,17,11);
  s.oval(mix(p,q,.475f)+n*.061f+Y*.011f,d*.106f,Y*.037f,n*.013f,{0x80352e,PELT},14,8);
 }
 antlers(s,a);
}

V footAt(const Beat&a,int fore,int side){
 float stride=19.3f;
 float step=fract(a.phase+(fore<0?.579f:.023f)+side*.061f);
 float stance=.256f,t=step<=stance?0:(step-stance)/(1-stance);
 float shift=.161f*stride*(.5f*stance-step+curve(t));
 float lift=.252f*sq(sinf(pi*t))*(1+.337f*fore*cos(pi*t))+.154f*pulse(.631f,.763f,.836f,.954f,fract(a.phase));
 float root=fore*.652f;
 float adjusted=mix(root-.148f*side,root+shift,a.gait);
 float x=a.x+adjusted;
 float up=.018f*ease(0,15,a.f)*ease(22,15,a.f)*sat(float(side));
 return V(x,.094f+lift*a.gait+up,side*.196f);
}
struct Limb{
 int j,k;
 V hip,elbow,carpal,ankle,heel;
 float fold;
 Limb(const Beat&a,int side,int pair):j(pair),k(side){
   heel=footAt(a,j,k);
   float u=fract(a.phase+(j<0?.579f:.023f)+k*.061f);
   fold=pulse(.258f,.411f,.662f,.866f,u)*a.gait;
   hip=a.body.at(j*(j<0?.607f:.532f),j<0?.064f:.007f,.139f*k);
   ankle=heel+V(-.051f+.035f*fold,.109f,.005f*k);
   if(j>0){
     float reach=heel.x-hip.x;
     elbow=hip+V(.001f+.337f*reach-.026f*fold,-.322f+.106f*fold,.032f*k);
     // The cannon and forearm pass through the load as a shallow bow.
     // A hard pole constraint near extension can flip the wrist inside out.
     float landing=1-pulse(.276f,.381f,.731f,.937f,u);
     carpal=mix(elbow,ankle,.503f)+V(.041f+.117f*fold,.038f*fold,.012f*k);
     carpal.y=min(elbow.y-.094f,max(ankle.y+.098f,carpal.y));
     carpal.x-=.027f*landing;
   }else{
     elbow=joint(hip,ankle,X,.472f,.824f);
     if(elbow.y>hip.y-.33f)elbow=hip+V(.337f,-.331f,.021f*k);
     carpal=joint(elbow,ankle,-X,.451f,.482f);
     carpal.y=min(carpal.y,elbow.y-.156f);
   }
 }
 void shank(Shape&s)const{
   Ink stocking=k<0?Ink(0x732723,PELT):chestnut;
   s.loft({{mix(hip,elbow,.81f),.063f,.071f},{elbow,.083f,.091f},
       {mix(elbow,carpal,.218f),.084f,.081f},{mix(elbow,carpal,.494f),.068f,.061f},
       {mix(elbow,carpal,.817f),.048f,.051f},{carpal,.059f,.057f},{mix(carpal,ankle,.236f),.047f,.043f},
       {mix(carpal,ankle,.741f),.034f,.034f},{ankle,.037f,.043f},{heel,.048f,.046f}},Z,stocking,21,4);
   s.ball(ankle,{.044f,.052f,.041f},stocking,13,8);
   Basis foot=Basis{heel}.roll(-.439f*fold);
   for(int toe:{-1,1})s.turn(foot.shift({.029f,0,toe*.029f}),{{-.091f,.081f,.029f},{-.071f,.081f,.032f},{.004f,.046f,.027f},{.024f,.036f,.014f}},hoof,14,.71f);
   s.oval(foot,{-.062f,.083f,.021f*k},{.016f,.031f,.014f},cream);
 }
};
// Soft union of the rib cage, loin, pelvis, brachium, quadriceps and neck.
// Rebuild one continuous skin with surface nets from the current load-bearing pose.
struct Body{
 struct Muscle{V centre,x,y,z;float r,blend;};
 vector<Muscle> muscles;
 void mass(V centre,V dims,float k,Basis b={}){
   muscles.push_back({centre,b.x/dims.x,b.y/dims.y,b.z/dims.z,min({dims.x,dims.y,dims.z}),k});
 }
 void muscle(V p,V q,float width,float depth,float cap,float blend){
   mass((p+q)*.5f,{width,dist(p,q)*.5f+cap,depth},blend,on(p,q-p));
 }
 float sample(V p)const{
   float d=999;
   for(auto&m:muscles){
     V q=p-m.centre;
     float r=(sqrtf(sq(dot(m.x,q))+sq(dot(m.y,q))+sq(dot(m.z,q)))-1)*m.r;
     d=min(d,r)-sq(max(0.f,m.blend-abs(d-r)))*(.25f/m.blend);
   }
   return d;
 }
 void surface(Shape&s,const Beat&a)const{
   constexpr int Xs=99,Ys=79,Zs=39;
   constexpr float spacing=.029f;
   struct Node{float d=0; V p,n;};
   vector<Node> buf(Xs*Ys*Zs);
   const V origin=V(a.x-1.312f,a.body.p.y-.866f,-.551f);
   const int row=Xs,page=Xs*Ys;
   const int offset[8]={0,1,row,row+1,page,page+1,page+row,page+row+1};
   const int e[12][2]={{0,1},{2,3},{4,5},{6,7},{0,2},{1,3},{4,6},{5,7},{0,4},{1,5},{2,6},{3,7}};
   const V vert[]={O,X,Y,X+Y,Z,Z+X,Z+Y,X+Y+Z};
   for(int k=0;k<Zs;k++)for(int j=0;j<Ys;j++)for(int i=0;i<Xs;i++){
     V p=origin+V(i,j,k)*spacing;
     int id=i+row*j+page*k;
     buf[id].d=sample(p);
   }
   for(int k=1;k<Zs-2;k++)for(int j=1;j<Ys-2;j++)for(int i=1;i<Xs-2;i++){
     int id=i+row*j+page*k;
     Node& t=buf[id];if(abs(t.d)>.068f)continue;
     float d[8];int mask=0;
     for(int n=0;n<8;n++){
      d[n]=buf[id+offset[n]].d;
      mask|=(d[n]<0)<<n;
     }
     if(!mask||mask==255)continue;
     V p;int count=0;
     for(auto edge:e){
       int v=edge[0],w=edge[1];if((d[v]<0)==(d[w]<0))continue;
       p+=mix(vert[v],vert[w],d[v]/(d[v]-d[w]));count++;
     }
     t.p=origin+(V(i,j,k)+p/float(count))*spacing;
     t.n=unit(V((d[1]-d[0])+(d[3]-d[2])+(d[5]-d[4])+(d[7]-d[6]),
                (d[2]-d[0])+(d[3]-d[1])+(d[6]-d[4])+(d[7]-d[5]),
                (d[4]-d[0])+(d[5]-d[1])+(d[6]-d[2])+(d[7]-d[3])));
     auto face=[&](int x,int y){
       Node& b=buf[id-x];Node& c=buf[id-x-y];Node& d=buf[id-y];
       if(len2(b.n)<.1f||len2(c.n)<.1f||len2(d.n)<.1f)return;
       V q=a.body.inv(t.p);
       V coat=mix(umber.color,red.color,.61f+.221f*sat(-t.n.y)-.391f*ease(.43f,.751f,q.x));
       s.squad(t.p,b.p,c.p,d.p,t.n,b.n,c.n,d.n,Ink(coat,PELT));
     };
     if((d[1]<0)!=(t.d<0))face(row,page);
     if((d[2]<0)!=(t.d<0))face(1,page);
     if((d[4]<0)!=(t.d<0))face(1,row);
   }
 }
};
void stag(Shape&s,const Beat&a){
 Basis b=a.body;
 Body deer;
 deer.mass(b.at(-.628f,.039f),{.294f,.327f,.249f},.089f,b);
 deer.mass(b.at(-.276f,.067f),{.579f,.263f,.218f},.168f,b);
 deer.mass(b.at(.271f,.014f),{.526f,.359f,.294f},.164f,b);
 deer.mass(b.at(.496f,.069f),{.327f,.348f,.269f},.117f,b);
 V neck=b.at(.479f,.086f),head=a.brow.at(-.091f,-.041f);
 V mane=mix(neck,head,.381f)+Y*.024f;
 deer.muscle(neck,mane,.285f,.247f,.141f,.121f);
 deer.muscle(mane,head,.218f,.173f,.076f,.108f);
 deer.mass(head,{.134f,.138f,.146f},.073f,a.brow);
 for(int k:{-1,1})for(int j:{-1,1}){
   Limb limb(a,k,j);
   V hip=limb.hip,elbow=limb.elbow;
   V thigh=mix(hip,elbow,.46f);
   if(j<0){
     // The femur turns inside the croup while the stifle sweeps forward.
     deer.muscle(hip+Y*.054f,thigh,.198f,.134f,.147f,.098f);
     deer.muscle(hip,elbow,.154f,.121f,.067f,.078f);
   }else{
     deer.muscle(hip+Y*.13f-X*.067f,thigh,.163f,.126f,.111f,.078f);
     deer.muscle(hip,elbow,.128f,.103f,.074f,.096f);
   }
   deer.muscle(thigh,mix(elbow,limb.carpal,.21f),.097f,.09f,.055f,.049f);
   limb.shank(s);
 }
 deer.surface(s,a);
 s.loft({{neck+V(.216f,-.206f),.048f,.054f},{mane+V(.226f,-.176f),.121f,.079f},{mix(mane,head,.742f)+V(.151f,-.111f),.091f,.055f},
    {head+V(.11f,-.101f),.062f,.037f}},Z,cream,21,4);
 for(int i=0;i<83;i++){
   float t=randf(i,222),phi=randf(i,58)*tau;
   float scale=1.02f-.398f*t;
   V p=mix(neck,head,t)+Z*(.206f*scale*cosf(phi))+V(.208f,-.123f)*scale*sinf(phi);
   V q=p+V(-.05f-.083f*a.gait,-.102f,.057f*cosf(phi))*(.29f+.669f*randf(i));
   tuft(s,p,q,Z*cosf(phi)+X*sinf(phi),.043f,sinf(phi)>.72f?cream:umber*(.69f+.41f*randf(i)));
 }

 Basis tail=b.shift({-.813f,.099f,0}).roll(.79f-1.041f*a.gait+.142f*sinf(a.phase*tau));
 s.loft({{tail.p,.084f,.063f},{tail.at(-.087f,0),.097f,.107f},{tail.at(-.198f),.044f,.061f},{tail.at(-.279f,-.036f),.004f,.004f}},tail.z,cream,16,3);

 face(s,a);
}
float ground(float x,float z){
 return ease(.34f,2.218f,abs(z))*(z<0?1.f:.324f)*(.149f*noise(x*.781f,z*.722f)+.047f*noise(x*3,z*2)+.173f*sinf(.91f*x+.28f*z));
}
void forest(Shape&s,const Beat&a){
 s.mesh(227,81,[&](float u,float v){
   float x=(u-.5f)*52+8,z=v*17-11;
   return V(x,ground(x,z),z);
 },Ink(0xb2d4f0,RIME));
 for(int layer=0;layer<3;layer++)for(int i=-12;i<=44;i++){
   int id=layer*137+i;
   float x=i*1.061f+.503f*signedf(id,17),z=-6.341f-4.62f*layer+.89f*signedf(id,11);
   if(abs(x-a.x)>12+layer*5)continue;
   float h=.83f+1.92f*randf(i,layer)+.78f*layer;
   V p{x,-.319f,z};s.tube(p,p+Y*h,.079f,.018f,dark,6);
   for(int j=0;j<4;j++){
     float y=.098f+j*.18f,r=h*(.213f-.037f*j);
     Ink fir(mix(rgb(0x372545),rgb(0x135077),.294f+.69f*randf(id)),FIR);
     // Lobed fir boughs droop under irregular loads of wind-packed snow.
     int rows=layer==0?31:17;
     for(int snow=0;snow<2;snow++){
       s.mesh(rows,4,[&](float u,float v){
         float a=u*tau+id*.527f+j*2.451f;V ray=xz(a);
         int k=int(roundf(rows*u))%rows;
         float wav=randf(k,id*7+j);
         float jag=.658f+.374f*wav;
         float base=y+.042f*snow;
         float drop=(.141f*wav-.063f)*sq(1-v);
         return p+Y*(h*(base+.364f*v-drop))+ray*(r*(1-v)*jag*(1-.071f*snow));
       },snow?Ink(0xb1d4fa,RIME):fir,true,true);
     }
   }
 }
 for(int k=0;k<97;k++){
   float x=randf(k,2)*33-7,z=-3.887f+1.433f*randf(k,4);
   if(abs(x-a.x)>13)continue;
   float h=.087f+.631f*randf(k,46);
   V p{x,ground(x,z)-.262f,z};
   s.ball(p,{1.059f,h,.891f},{0x94c4de,RIME},12,7);
 }
 for(int i=0;i<168;i++){
   float x=randf(i,4)*29-6,z=1.981f+1.23f*randf(i,9);
   if(abs(x-a.x)>6)continue;
   V p{x,min(0.f,ground(x,z))-.091f,z};
   s.ball(p,{.237f,.083f+.131f*randf(i,42),.399f},{0xafdaee,RIME},11,5);
 }
}
void kick(Shape&s,const Beat&a){
 if(!control&&a.f>36){
  // The trace prises chips out of the moving furrow. Once free they
  // stay in the world frame and clear the shelf under gravity.
  for(int i=0;i<48;i++){
    float age=a.f-(36+i*2.39f);
    if(age<0||age>17.5f)continue;
    Beat prior(a.f-age);
    Stamp stamp(prior);
    V q=stamp.shape[(i*7+113)%stamp.shape.size()].b;
    float t=age/17.5f;
    V p=q+V(.473f*t,roof(q.x,q.z)-.077f*t-1.11f*t*t,t*.36f*signedf(i));
    Basis b=Basis{p}.roll(t*7+i).pitch(i*.341f+t*8);
    float r=(.027f+.032f*randf(i))*(1-t);
    s.turn(b,{{-r*1.691f,.001f},{0,r},{1.18f*r,.003f}},Ink(0x9af5fb,SLIVER),5,1,false);
  }
 }
 for(int k:{-1,1})for(int j:{-1,1})for(int i=0;i<55;i++){
    int seed=i*71+j*14+k;
    float t=fract(a.phase+(j<0?.579f:.023f)+k*.061f-.216f-.163f*randf(seed));
    if(t>.711f||a.gait<.02f)continue;
    Beat before(a.f-t*19.3f);
    V p=footAt(before,j,k)+V(-t*(.3f+1.834f*randf(seed)),(-.074f+(.722f+2.364f*randf(seed,21))*t*(.721f-t)),signedf(seed,51)*t*.523f);
    float d=(.004f+.018f*randf(seed,75))*a.gait;
    s.ball(p,{d*1.34f,d,d},Ink(0xdff4ff,DRIFT),7,4,true);
 }
 for(int i=0;i<107;i++){
   float t=(a.f-18-randf(i,4)*7)*.049f;
   if(t<=0||t>1.3f)continue;
   V p=V(.223f,3.274f,.027f)+V((.381f+t*1.774f)*signedf(i,258),-.276f*t-2.646f*sq(t),(.462f+1.17f*t)*signedf(i,71));
   float d=.015f+.057f*randf(i);
   Basis b=Basis{p}.roll(t*13+i).pitch(i*.421f+t*8);
   s.turn(b,{{-d*1.461f,.001f},{-d*.353f,d},{d*.801f,d*.46f},{d*1.639f,.001f}},Ink(0xd5ffff,SLIVER),5,1,false);
 }
}

struct Winter:Light{
 Beat a;
 V hooves[4];
 Winter(Beat b):a(b){
   skyfill={.481f,.631f,.97f};bounce={.524f,.309f,.393f};rim={1.127f,.686f,.417f};key={1.03f,.761f,.463f};
   haze=.873f;atmos=rgb(0xf6996d);mist0=6;mist1=25;ambient=.624f;occlusion=1.128f;shine=.73f;
   int i=0;for(int j:{-1,1})for(int k:{-1,1})hooves[i++]=footAt(a,j,k);
 }
 V sky(V d)const{
   V c=mix(rgb(0xffd38d),rgb(0xe66760),ease(-.12f,.143f,d.y));
   c=mix(c,rgb(0x63558d),ease(.098f,.281f,d.y));
   c+=V(1.21f,.628f,.344f)*bell((d.x+.51f)*5)*bell((d.y-.092f)*9);
   return c;
 }
 V surface(Pixel b,const Raster&r)const{
   V p=b.p,n=b.n;
   int kind=b.ink.mat;
   float s=p.x+p.z*.611f,v=p.y+.613f*p.z;
   if(kind==GLINT){
     V ray=reflect(b.ray,n);
     float silver=.378f+.259f*n.y+.408f*sat(dot(n,unit(V(-1,-.06f,.581f))));
     float edge=p4(1-b.nv);
     float beam=bell((ray.x+.412f)*9)+.591f*bell((ray.z-.284f)*17);
     float grad=ease(1.81f,3.231f,p.y);
     float through=a.frost*bell((p.x-a.trace.x)*.642f)*bell((p.z-a.trace.z)*.326f);
     V c=mix(V(.113f,.309f,.514f),V(.389f,.824f,.953f),silver);
     c+=V(.613f,.824f,.974f)*(.396f*edge+.493f*beam);
     c+=V(.757f,.362f,.117f)*(.462f+.11f*sin(p.x*8))*(1-grad);
     return c*(1-.441f*grad)+V(.214f,1.037f,.931f)*through*(.431f+.67f*silver);
   }
   if(kind==ICE){
     float h=roof(p.x,p.z);
     float cut=max(0.f,p.y-h);
     float grain=noise(s*17,p.z*22)+.417f*noise(p.x*58,p.z*53);
     float band=sinf(4.3f*s-.77f*p.z+.911f*noise(p.x*.61f,p.z*.92f))+.439f*sinf(2*s-p.z*3.53f);
     float fracture=abs(band+.361f*noise(6*p.x,5*p.z)+.04f*noise(18*p.x,22*p.z));
     float cracks=.341f*bell(fracture*16)+.159f*bell((fracture-.104f)*21);
     float patches=noise(p.x*1.18f,p.z*.86f);
     V color=mix(rgb(0x0d2258),rgb(0x227499),.409f+.229f*band+.306f*patches+.137f*grain);
     color+=V(.174f,.452f,.589f)*(cracks+.28f*sat(1-b.nv)+.094f*grain);
     color+=V(.072f,.211f,.396f)*p4(sat(1-b.nv));
     // Light striking the glacier almost parallel to its skin falls off
     // rapidly at the inner wall. The far lip catches a cyan caustic.
     V rake=unit(V(-.912f,-.14f,-.349f));
     float beam=dot(n,rake);
     color*=.653f+.383f*sat(.337f+.733f*beam);
     color+=V(.111f,.539f,.654f)*(.432f*sat(beam)+.381f*bell((band-.325f)*17)*sat(.116f+beam));
     color+=V(.24f,.433f,.52f)*ease(-1.921f,-3.29f,p.z);
     float light=ease(.053f,.169f,cut);
     float branch=sat(.478f+.668f*dot(n,unit(V(-.81f,-.62f,-.239f))));
     float rim=bell((cut-.021f)*83)*sat((1+dot(n,X))*.76f);
     color+=V(.361f,.675f,.898f)*rim;
     color+=V(.52f,1.092f,1.211f)*bell((cut-.031f)*62)*sat(beam);
     color=mix(color,V(.032f,.098f,.194f)*(.51f+.894f*branch),ease(.027f,.066f,cut));
     color+=mix(V(1.712f,1.117f,.39f),V(.662f,1.741f,1.39f),ease(27,41,a.f))*(light*(.537f+.54f*branch+.113f*beam+.045f*grain));
     color+=mix(V(1.18f,.413f,.108f),V(.17f,.747f,.711f),ease(27,41,a.f))*(a.frost*.24f*bell((p.x-a.trace.x)*.641f)*bell((p.z-a.trace.z)*.837f));
     float tint=a.frost*bell((p.x-a.trace.x)*.628f)*bell((p.z-a.trace.z)*.633f);
     color+=V(.239f,.634f,.713f)*(tint*bell(fracture*11.4f));
     return mix(color,sky(b.ray),.61f*ease(9,31,b.d));
   }
   if(kind==PELT){
    s-=a.x;
    float fuzz=noise(s*46,v*133)+.373f*noise(s*163,v*109);
    b.ink.color*=1+.124f*fuzz+.087f*noise(18*s,v*14);
    V q=a.body.inv(p);
    float bib=ease(-.078f,-.309f,q.y+.047f*sin(3*q.x)+.017f*fuzz)*ease(.992f,.24f,abs(q.x));
    float tip=ease(-.753f,-.864f,q.x)*ease(.19f,.087f,q.y);
    float fringe=ease(.232f,.372f,q.y+.013f*fuzz)*ease(.572f,.313f,q.x);
    b.ink.color*=1-.386f*fringe;
    b.ink.color=mix(b.ink.color,V(.994f,.827f,.611f),max(.88f*bib,.862f*tip));
    b.ink.color=mix(b.ink.color,V(.257f,.111f,.147f),ease(-.476f,-.806f,q.y+.019f*fuzz));
   }
   V c=paint(b,r);
   if(kind==RIME){
      float frost=.052f*noise(s*29,p.z*33)+.081f*noise(s*2,p.z*2);
      c=mix(rgb(0x28466e),rgb(0xb7d6f6),sat(.176f+.54f*n.y+frost+.197f*n.x));
      c*=.752f+.232f*b.l;
      c+=V(.81f,.321f,.287f)*sat(-n.z)*.72f;
      if(abs(p.z)<1.7f){
       float shade=.397f*bell((p.x-a.x)*.983f)*bell(p.z*1.331f);
       for(auto e:hooves)shade+=.607f*bell((p.x-e.x)*9)*bell((p.z-e.z)*17)*bell((e.y-.093f)*10);
       c*=1-min(.736f,shade);
      }
   }
   if(kind==DRIFT)c=V(.788f,.856f,.998f)*(.769f+.28f*n.y)+V(.301f,.248f,.19f)*sat(n.y);
   if(kind==FIR)c*=V(.52f,.596f,.842f);
   if(kind==RIME&&p.z< -4)c*=V(.866f,.931f,1.f)*(.84f+.19f*noise(p.x*13,p.y*18));
   if(kind==BONE){
     c+=V(.478f,.25f,.061f)*(.57f+.314f*n.y+.086f*noise(p.x*62,v*84));
   }
   if(kind==SLIVER)c+=V(.474f,.622f,.757f)*p4(1-b.nv);
   if(kind==SEAL||kind==HOOF)c+=V(.436f,.472f,.72f)*p16(sat(dot(n,unit(V(-.83f,.78f,.551f)))));
   if(kind==PELT||kind==VELVET){
     c*=V(.991f,.756f,.656f);
     c+=V(1.438f,.669f,.181f)*p4(1-b.nv)*sat(.472f+.46f*n.y-.311f*n.x);
     c+=mix(V(.634f,.209f,.051f),V(.052f,.356f,.338f),ease(27,41,a.f))*a.frost*sat(n.y)*bell((p.x-a.trace.x)*.493f)*ease(.281f,3.11f,p.y);
   }
   float depth=max(0.f,-p.z-2);
   if(kind==RIME||kind==FIR){
    float beam=p.x+p.y*.489f-.152f*p.z;
    c+=V(.544f,.318f,.158f)*sat(.391f+.22f*sin(4*beam)+.167f*cos(beam*.94f))*ease(3,8,depth);
   }
   c=mix(c,sky(b.ray)*V(.834f,.92f,1.088f),.78f*ease(0,17,depth));
   return c;
 }
};
Frame render(int w,int h,float f){
 Beat a(f);
 Shape s;
 forest(s,a);
 ice(s,a);
 s.firstCaster=s.tris.size();
 stag(s,a);
 kick(s,a);
 float wide=ease(10,57,f),cross=ease(44,103,f);
 V eye={a.x+2.144f-2.52f*wide+1.54f*cross,1.003f-.511f*wide+.037f*cross,5.077f+1.141f*wide-.013f*cross};
 V aim={a.x+.262f-.833f*wide+2.097f*cross,1.736f+.131f*wide+.051f*cross,.067f};
 Camera camera;camera.look(eye,aim,66.86f+1.91f*wide,.012f*sinf(f*.076f));
 Sun sun={unit(V(-.71f,.76f,.59f)),{a.x,1.488f,0},6.266f,1232,.004f};
 Winter light(a);
 Print out(w,h);
 out.expose(s,camera,sun,light);
 out.soften(dist(eye,aim)-.204f,9.6f,1.461f,10);
 return out.finish(.439f,.384f,.013f,1.054f);
}
}
