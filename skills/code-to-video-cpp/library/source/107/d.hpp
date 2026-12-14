#include "photometry.hpp"
namespace d{
enum{velvet=1,pearl,brass,walnut,light,feathers,white,iris,jet,bill,neck,band,hair,carpet,wall,curtain,gold,seat,glint,hat,flipper,plume,ribbon,wood,button,song,amber,peach,copper,mic,grill,backdrop,marquee,stageblue,plinth,
 brushedRed,brushedCream,penguinFace,canaryFace,tuxedo,belly,blackVane,silverVane,ivoryVane,saffronVane,sunVane,bronzeVane,cheek,
 crystalL,crystalR,honeyL,honeyR,eyeliner,tongue,mouth,footSkin,neckline,beakTip,buckle};
constexpr float drapeZ=1.64f,singerScale=1.814f;
constexpr V solo(0,1.226f,2.325f);
constexpr int chosenRow=12,chosenCol=0;
struct Sleeve{
 V shoulder,joint,wrist,tip;
 V at(float t)const{return bez(shoulder,joint,wrist,tip,t);}
 struct Segment{V a,d;float dd,r2;};
 array<Segment,7> bones;
 void bend(V root,V elbow,V cuff,V end){
  shoulder=root;joint=elbow;wrist=cuff;tip=end;
  V a=at(0);
  for(int i=0;i<7;i++){
   float v=(i+.48f)/7;
   V b=at((i+1)/7.f),d=b-a;
   float r=(.096f+.021f*sinf(pi*v)-.049f*v)*sqrtf(sm(1,.792f,v));
   bones[i]={a,d,len2(d),sq(r)};
   a=b;
  }
 }
 bool inFront(V a,V ray,float inv)const{
  for(auto& bone:bones){
   V w=a-bone.a;
   float s=dot(ray,bone.d),t=dot(ray,w);
   float u=clamp((dot(w,bone.d)-s*t*inv)/(bone.dd-s*s*inv+1e-8f),0.f,1.f);
   float k=clamp((s*u-t)*inv,0.f,1.f);
   if(len2(w+ray*k-bone.d*u)<bone.r2)return true;
  }
  return false;
 }
};
struct Show{
 float f,open,lift,tilt,lower,reach,cheer,jig,turn,lookLeft,glanceUp,flutter,bow;
 V head,o,songHead,target;
 float phrase,pulse,bob,yaw,nod;
 Axis frame;
 Sleeve sleeves[2];
 V coat()const{return head+V(0,-.421f-.028f*(lift-lower+cheer),-.029f-.017f*bow);}
 Show(float t):f(t){
  phrase=sm(100,116,f)-.34f*sm(124,138,f);
  pulse=sinf(f*.449f+.15f);
  bob=.009f*pulse+.026f*phrase-.049f*(1-sm(76,87,f));
  yaw=.101f+.224f*sinf(f*.092f)-.183f*phrase;
  nod=.165f*phrase+.036f*cosf(f*.267f);
  songHead=solo+V(-.016f*sinf(f*.142f),bob,-.016f);
  // The centre sample stays between the eyes and the bill.
  target=solo+(songHead-solo+ry(rx(-Z*.141f,nod),yaw))*singerScale;
  open=sm(1,31,f);
  reach=sm(43,69,f);
  lift=sm(68,82,f);
  tilt=sm(79,111,f);
  lower=sm(95,121,f);
  cheer=sm(116,143,f);
  jig=expf(-.103f*max(f-121,0.f))*sinf(.46f*max(f-121,0.f));
  lookLeft=sm(12,23,f)-sm(38,46,f);
  glanceUp=sm(30,42,f)-sm(60,77,f);
  flutter=sm(5,0,abs(f-46.f))+sm(4,0,abs(f-78.f))+sm(4,0,abs(f-131.f));
  bow=sm(118,131,f)-sm(131,141,f);
  turn=.153f*sinf(.093f*f)-.096f*cheer-.527f*(sm(16,31,f)-sm(40,53,f));
  float sweep=sm(79,104,f);
  float angle=1.476f*tilt+.052f*jig;
  float roll=.044f*cosf(.094f*f)-.423f*sinf(sweep*pi);
  V x=rz(X,roll),y=rz(rx(Y,angle),roll),z=cross(x,y);
  frame={x,y,z};
  head={-.073f+.033f*sinf(.089f*f),.888f+.015f*sinf(.118f*f)+.079f*(lift-lower)+.034f*jig,.326f};
  o=head+y*(.302f+.169f*lift)+Z*(.058f*tilt+.268f*lower)-Y*(.497f*lower-.024f*jig);
  // Turn the crown upright after clearing the bill.
  float right=sm(102,132,f);
  float level=angle-right*1.386f-.431f*sinf(pi*sm(89,125,f));
  y=rz(rx(Y,level),roll);z=cross(x,y);
  frame={x,y,z};
  o+=V(.628f*sweep-.237f*right,-.368f*right,.061f*right);
  // Roll on the lowest point of the bound edge when the hat meets the boards.
  float support=-1;
  for(int i=0;i<36;i++){
   float a=i*tau/36;
   V rim=frame*V(.698f*cosf(a),.047f*cosf(2*a),.518f*sinf(a));
   support=max(support,-.044f+.022f-rim.y);
  }
  float gap=o.y-support;
  o.y=support+.5f*(gap+sqrtf(gap*gap+.00039f));
  // Stand on tiptoe to look over the crown as it comes to rest.
  head.y+=.079f*sm(114,127,f)-.078f*bow+.012f*sinf(pi*sm(136,143,f));
  head.z+=.059f*bow;
  V centre=coat();
  for(int k:{-1,1}){
   V shoulder=centre+V(.269f*k,.131f,.011f);
   V hand=o+frame*V(k*.661f,.043f,0);
   float release=sm(k<0?106:91,k<0?122:112,f);
   float grip=reach*(1-release);
   V idle=centre+V(.302f*k,-.297f,.155f);
   V end=mix(idle,hand,grip)+V(k*.224f,0,.156f)*sinf(pi*grip);
   float pardon=sm(112,127,f)-.48f*sm(134,143,f);
   end=mix(end,centre+V(.086f*k,.043f-.107f*(k>0),.403f),pardon);
   V joint=mix(shoulder,end,.48f)+V(k*(.237f-.153f*grip),-.111f,.072f);
   V wrist=mix(joint,end,.721f)+V(-k*.021f,.044f,.01f);
   sleeves[k>0].bend(shoulder,joint,wrist,end);
  }

 }
 float opening(float y)const{return .021f+open*(1.861f+.077f*sinf(1.44f*y+.028f*f));}
 float seam()const{return -.691f*(1-open);}
 static float radius(float t){return .387f+.074f*t-.026f*sinf(t*pi);}
 bool hides(V a,V p)const{
  // The brim is a saddle in the local hat coordinates. Solve the quadratic
  // for both crossings and retain only points inside the bound ellipse.
  V v=frame.inv(p-a),q=frame.inv(a-o);
  float X=q.x/.698f,Z=q.z/.518f,dx=v.x/.698f,dz=v.z/.518f;
  auto hit=[&](float t){return t>=0&&t<=1&&sq(X+t*dx)+sq(Z+t*dz)<=1.0001f;};
  float A=.047f*(dx*dx-dz*dz),B=.094f*(X*dx-Z*dz)-v.y,C=.047f*(X*X-Z*Z)-q.y;
  float disc=B*B-4*A*C;
  if(disc>=0){
   float w=-.5f*(B+copysignf(sqrtf(disc),B));
   if((fabsf(A)>1e-8f&&hit(w/A))||(fabsf(w)>1e-8f&&hit(C/w)))return true;
  }
  // Test the binding as well as the thin felt. At each crossing of the
  // elliptical rim, measure the closest approach to its local tangent.
  float xz=dx*dx+dz*dz,x0=dx*X+dz*Z,r0=X*X+Z*Z-1;
  float disk=x0*x0-xz*r0;
  if(disk>-.093f*xz&&xz>1e-9f){
   float root=sqrtf(max(0.f,disk));
   for(float t:{(-x0-root)/xz,(-x0+root)/xz}){
    if(t<0||t>1)continue;
    float x=X+t*dx,z=Z+t*dz;
    float a=atan2f(z,x),invRay=1/len2(v);
    for(int iter=0;iter<4;iter++){
     float c=cosf(a),s=sinf(a);
     V offset=V(.698f*c,.047f*(c*c-s*s),.518f*s)-q;
     V normal=offset-v*clamp(dot(offset,v)*invRay,0.f,1.f);
     if(len2(normal)<sq(.022f))return true;
     V tangent(-.698f*s,-.188f*c*s,.518f*c);
     V curvature(-.698f*c,-.188f*(c*c-s*s),-.518f*s);
     float h=max(.061f,len2(tangent)-sq(dot(tangent,v))*invRay+dot(normal,curvature));
     a-=clamp(dot(normal,tangent)/h,-.37f,.37f);
    }
   }
  }
  // Piecewise conic test against the very same 18 stations as the silk.
  if(min(q.y,q.y+v.y)>.627f||max(q.y,q.y+v.y)<0)return false;
  constexpr int N=18;
  static const auto radii=[](){
   array<float,N+1> r;
   for(int k=0;k<=N;k++)r[k]=radius(k/float(N));
   return r;
  }();
  q.z/=.9f;v.z/=.9f;
  float invH=1/(fabsf(v.y)<1e-9f?1e-9f:v.y);
  constexpr float step=.627f/N;
  for(int k=0;k<N;k++){
   float y=k*step,u0=(y-q.y)*invH,u1=(y+step-q.y)*invH;
   float lo=max(0.f,min(u0,u1)),hi=min(1.f,max(u0,u1));
   if(hi<lo)continue;
   float m=(radii[k+1]-radii[k])/step,r=radii[k]+m*(q.y-y),dr=m*v.y;
   float b=q.x*v.x+q.z*v.z-r*dr,d=v.x*v.x+v.z*v.z-dr*dr;
   auto inside=[&](float t){return sq(q.x+t*v.x)+sq(q.z+t*v.z)<sq(r+t*dr);};
   if(d>1e-9f?inside(clamp(-b/d,lo,hi)):(inside(lo)||inside(hi)))return true;
  }
  return false;
 }
 float visible(V p,bool ignore)const{
  int seen=0;
  for(int j=-2;j<=2;j++)for(int i=-2;i<=2;i++){
   V eye=target+V(.116f*i,.066f*j,0);
   float u=(drapeZ-eye.z)/(p.z-eye.z);
   V intersection=mix(eye,p,u);
   if(abs(intersection.x-seam())>opening(intersection.y))continue;
   if(!ignore&&hides(eye,p))continue;
   if(f>=57&&f<114){
    V ray=p-eye;
    float inv=1/len2(ray);
    if(sleeves[0].inFront(eye,ray,inv)||sleeves[1].inFront(eye,ray,inv))continue;
   }
   V inverse={1/.354f,1/.351f,1/.316f};
   V ray=(p-eye)*inverse,h=(head-eye)*inverse;
   float s=clamp(dot(h,ray)/len2(ray),0.f,1.f);
   if(len2(s*ray-h)<1)continue;
   seen++;
  }
  return seen/25.f;
 }
};
V seatCentre(int row,int col){
 float a=.448f*col;
 return {a,row<4?.572f+.166f*row:row<9?1.695f+.008f*(row-4):1.814f+.294f*(row-9),-.303f-.462f*row+.016f*a*a};
}
// The sample point is just above the upholstery and ahead of the hinge.
V spectator(int row,int col){return seatCentre(row,col)+V(0,.29f,.188f);}
void theatre(Pass&g){
 // Tessellate the floor past the camera, including the area under the podium.
 g.patch(wood,24,16,[](float u,float v){
  return V(12*u-6,-.044f,-.134f+4.511f*v);
 });
 auto bow=[](float x){return .016f*x*x;};
 auto strip=[&](int m,float z,float y,float h){
  g.patch(m,74,1,[&](float u,float v){
   float x=(u-.5f)*13;
   return V(x,y+h*v,z+bow(x));
  });
 };
 strip(walnut,-.042f,-.05f,.264f);
 for(float level:{.037f,.176f})strip(brass,-.031f,level,.011f);
 for(int i=-12;i<=12;i++){
  float x=.448f*i;
  g.box(wall,{x,.102f,-.039f+bow(x)},{.369f,.089f,.041f},.032f,{ry(X,-.032f*x),Y,ry(Z,-.032f*x)});
  g.ell(light,{x,.102f,-.009f+bow(x)},{.024f,.024f,.012f},12,8);
 }
 for(int j=0;j<13;j++){
  V centre=seatCentre(j,0);
  g.patch(carpet,74,1,[&](float u,float v){
   float x=(u-.5f)*13;
   return V(x,centre.y-.357f,centre.z+bow(x)-.202f+.464f*v);
  });
  if(j){float h=centre.y-seatCentre(j-1,0).y;strip(walnut,centre.z+.261f,centre.y-.358f-h,h+.003f);}
  float time=g.F-j*.61f;
  Show samples[8]={time,time-1,time-2,time-3,time-4,time-5,time-6,time-7};
  for(int i=-13;i<=13;i++){
   if(abs(i)==6||(j<3&&abs(i)<=1))continue;
   V p=seatCentre(j,i);
   float exposure=0;
   for(auto& t:samples)exposure+=t.visible(spectator(j,i),g.control)/8.f;
   if((j==chosenRow||j==4)&&i==chosenCol&&getenv("SIGHT")){
    float instant=Show(g.F).visible(spectator(j,i),g.control);
    fprintf(stderr,"Frame %d, row %d centre. %d clear rays of 25. Back turned %.2f degrees.\n",g.F,j+1,int(roundf(instant*25)),90*exposure);
   }
   V x=ry(X,-.033f*p.x);
   // Quarter-turn drum. Opposed faces carry the same upholstery so both
   // the proscenium and the gallery see the same state as the roll turns.
   float cant=j>=4&&j<=8?.447f+.059f*(j-4):j<4?-.217f:0.f;
   float angle=cant+.5f*pi*exposure;
   V y=Y*cosf(angle)+cross(x,Y)*sinf(angle);
   V z=cross(x,y);
   Axis a={x,y,z};
   g.box(walnut,p,{.387f,.255f,.255f},.048f,a);
   auto cushion=[&](V outward,V tangent,bool ivory){
    Axis b={x,tangent,outward};
    g.box(ivory?pearl:velvet,p+outward*.119f,{.349f,.224f,.032f},.014f,b);
    g.patch(ivory?brushedCream:brushedRed,17,11,[&](float u,float v){
     float a=2*u-1,r=2*v-1;
     float root=expf(-6*(a*a+r*r));
     float pinch=bell((r-a)*13)+bell((r+a)*13);
     float tuck=(ivory?.014f:.004f)*root+.003f*pinch*expf(-2*(a*a+r*r));
     float roll=(1-q8(a))*(1-q8(r));
     return p+b*V(.179f*a*(1-.073f*q8(r)),.119f*r*(1-.119f*q8(a)),
       .132f+.024f*roll+.009f*(1-a*a)*(1-r*r)-tuck);
    });
    if(ivory)g.ell(button,p+outward*.154f,{.021f,.021f,.013f},18,9,b);
   };
   for(int s:{-1,1}){
    cushion(z*s,y*s,false);
    cushion(y*s,-z*s,true);
   }
   Axis frame={x,Y,cross(x,Y)};
   g.box(seat,p-Y*.218f+Z*.135f,{.397f,.055f,.292f},.021f,frame);
   for(int k:{-1,1}){
    V leg=p+x*(k*.198f)-Y*.138f;
    g.box(walnut,leg,{.039f,.442f,.061f});
    g.box(brass,leg+Z*.089f+Y*.028f,{.044f,.043f,.244f});
   }
  }
  for(int k:{-1,1}){
   V deck=centre+X*(k*2.695f)-Y*.335f+Z*bow(2.695f);
   g.box(walnut,deck,{.503f,.058f,.472f});
   g.box(light,deck+Z*.237f,{.338f,.026f,.015f});
  }
 }
 g.box(wall,{0,2.631f,-6.802f},{19,8,.481f});
 for(float x:{-6.116f,6.116f}){
  g.box(wall,{x,2.157f,-3.453f},{.47f,7.84f,6.637f});
  for(int i=0;i<=10;i++){
   float z=-.311f-.602f*i;
   g.box(walnut,{x*.961f,3.482f,z},{.074f,5.664f,.117f},.027f);
   g.box(gold,{x*.955f,3.482f,z},{.034f,5.63f,.024f},.009f);
  }
 }
 for(int i=-10;i<=10;i++){
  float x=i*.733f;
  g.box(brass,{x,4.471f,-6.529f},{.065f,3.39f,.062f});
  g.box(walnut,{x+.368f,3.515f,-6.386f},{.61f,.714f,.191f},.091f);
  g.ring(brass,{x+.368f,3.514f,-6.274f},Z,.188f,.018f,27,7);
  g.ell(light,{x+.367f,3.515f,-6.247f},V(.063f),12,8);
 }
 for(float y:{3.091f,3.926f,3.98f})g.box(brass,{0,y,-6.173f},{17,.031f,.191f},.011f);
}
void concertHat(Pass&g,const Show&q){
 auto face=[&](float a,float h,float r){
  return q.o+q.frame*V(cosf(a)*r,h,sinf(a)*r*.9f);
 };
 g.patch(hat,89,18,[&](float u,float v){
  float a=tau*u,h=.627f*v;
  return face(a,h,q.radius(v));
 },true);
 g.patch(hat,88,3,[&](float u,float v){return face(tau*u,.626f,.461f*v);},true);
 g.patch(band,87,6,[&](float u,float v){return face(tau*u,.062f+.124f*v,.396f);},true);
 for(float y:{.067f,.182f,.61f})g.tube(y>.6f?hair:brass,[&](float u){return face(tau*u,y,y>.6f?.457f:.397f);},.007f,91,7);
 // Bowed and bound felt brim.
 auto brim=[&](float u,float v){
  float a=u*tau;
  return q.o+q.frame*V(.698f*v*cosf(a),.047f*sq(v)*cosf(2*a),.518f*v*sinf(a));
 };
 g.patch(hat,88,12,brim,true);
 for(float r:{.497f,.558f})g.tube(hair,[&](float u){return brim(u,r)-q.frame.y*.012f;},.007f,69,7);
 g.tube(hair,[&](float u){return brim(u,1);},.022f,92,12);
 V centre=face(1.27f,.117f,.411f);
 g.ell(brass,centre,{.074f,.061f,.023f},23,10,q.frame);
 g.ell(ribbon,centre+q.frame.z*.018f,{.047f,.041f,.021f},21,10,q.frame);
 // Curving white quill on the band.
 V base=face(.693f,.14f,.414f);
 auto quill=[&](float u){
  return base+q.frame*bez({0,0,0},{.21f,.143f,.013f},{.302f,.553f,-.027f},{.146f,.626f,-.134f},u);
 };
 g.tube(brass,quill,.008f,29,6);
 // The curled shaft carries separate barbs. Shorten the broken tips.
 for(int side:{-1,1})for(int barb=0;barb<37;barb++){
  float start=barb/39.f,span=sinf(pi*(start+.034f));
  float width=side*span*(.084f+.007f*rng(barb+41*side));
  float height=.084f*span*(barb==22?.69f:1.f);
  g.patch(plume,9,3,[&](float u,float v){
   float t=start+.035f*(1-.82f*u)*v;
   V a=quill(t);
   return a+q.frame*V(width*u,height*u*u-.34f*width*u,.014f*span*u+.002f*sinf(v*pi));
  });
 }
}
#include "plumage.hpp"
void bird(Pass& g,const Show&q){
 V h=q.head;float f=q.f;
 float nod=.153f*q.glanceUp-.241f*q.bow+.062f*q.cheer;
 Axis a=headFrame(q.turn,nod,.091f*q.lookLeft-.073f*q.bow);
 auto local=[&](V p){return h+a*p;};
 V centre=q.coat();
 float stance=q.lift-q.lower+q.cheer;
 // Pear-shaped coat with a cream silk breast and an overlapping flight tail.
 g.patch(tuxedo,72,42,[&](float u,float v){
  float theta=tau*(u-.5f),b=(v-.5f)*pi,y=sinf(b);
  float w=cosf(b)*(1-.136f*y-.112f*sm(.131f,.733f,y));
  return centre+V(.38f*w*sinf(theta),(.467f+.033f*stance)*y,.318f*w*cosf(theta)-.063f*sq(y)*sm(0,-1,y));
 },true);
 for(int k=-2;k<=2;k++){
  quill(g,k%2?silverVane:blackVane,
   centre+V(.056f*k,-.106f,-.21f),centre+V(.093f*k,-.28f,-.35f),
   centre+V(.113f*k,-.421f,-.39f),X,-Z,.084f);
 }
 for(int k:{-1,1}){
  V p={-.067f+.149f*k,.001f,.466f};
  g.ell(footSkin,p+V(0,.073f,-.065f),{.065f,.124f,.083f},23,11);
  g.patch(footSkin,31,21,[&](float u,float v){
   float toe=.5f*(1+cosf((u-.5f)*pi*5.62f));
   float fwd=.275f+.027f*toe;
   float breadth=.111f+.041f*sinf(v*pi);
   return p+V((2*u-1)*breadth,.017f*toe+.026f*cosf(pi*.5f*v)-.011f*sq(2*u-1),-.067f+v*fwd);
  });
  g.ell(footSkin,p+Z*.034f,{.139f,.044f,.161f},24,12);
  for(int j=-1;j<=1;j++){
   V knuckle=p+V(j*.067f,.003f,.149f);
   g.ell(bill,knuckle,{.046f,.038f,.091f},18,10);
  }
 }
 cheekAndCrown(g,h,a,{.354f,.351f,.316f},false);
 for(int k=-2;k<=2;k++){
  V root=local({k*.042f,.271f,.014f});
  V mid=local({-.021f+.071f*k,.399f,-.014f});
  V tip=local({-.147f+.047f*k,.472f-.011f*sq(float(k))+.009f*sinf(.257f*f+k),-.091f});
  quill(g,k%2?blackVane:silverVane,root,mid,tip,a.x,a.z,.048f,1.3f);
 }
 for(int k:{-1,1}){
  Axis axis={a*ry(X,.216f*k),a.y,a*ry(Z,.216f*k)};
  eye(g,local({.118f*k,.011f,.292f}),axis,.094f,q.flutter,k,false,q.glanceUp);
  // Brows lift on the side of the glance before the flippers move.
  for(int j=0;j<2;j++){
   float raised=.032f*q.glanceUp+.054f*q.lookLeft*(k<0?1.f:.321f);
   auto arch=[&](float v){
    float x=.063f+.116f*v,y=.117f+raised*(1-.663f*v)+.041f*sinf(pi*v)+.008f*j;
    float z=.316f*sqrtf(max(.01f,1-sq(x/.354f)-sq(y/.351f)));
    return local({k*x,y,z+.009f});
   };
   quill(g,j?blackVane:eyeliner,arch(0),arch(.52f)+a.y*.031f,arch(1),a.y,a.z,.012f,1.8f);
  }
 }
 billPair(g,local({0,-.089f,.307f}),a,.102f,.153f,.104f*(1-q.lookLeft)+.098f*q.glanceUp+.201f*q.cheer-.103f*q.bow);
 V bow=centre+V(0,.111f,.317f);
 // Folded grosgrain bow, rolled collar and the little gilt slide in the knot.
 for(int k:{-1,1}){
  g.tube(white,[&](float u){
   return centre+V(k*.298f*u,.092f+.122f*u,.277f-.196f*u*u);
  },.019f,23,8);
  g.patch(band,27,22,[&](float u,float v){
   float b=tau*u,flute=sinf(3*b-1.722f*v);
   V p(.026f+.126f*v-.018f*cosf(b)*v,.056f*cosf(b)*(.44f+.98f*v),.063f*sinf(b)*(.334f+.294f*v)+.021f*flute*v);
   return bow+V(k*p.x,p.y+.019f*v,p.z+.021f*v);
  },true);
  g.patch(neckline,17,5,[&](float u,float v){
   return bow+V(k*(.041f+.049f*v+.029f*u),-.012f-.081f*v+.013f*u,.004f-.013f*v);
  });
 }
 g.box(ribbon,bow+Z*.022f,{.064f,.083f,.079f},.019f);
 g.ell(buckle,bow+Z*.063f,{.016f,.023f,.009f},18,10);
 // The rim is carried sideways with two wings, then released in sequence.
 for(int k:{-1,1}){
  auto wing=[&](float v){return q.sleeves[k>0].at(v);};
  auto across=[&](float v){return norm(cross(wing(v+.001f)-wing(v-.001f),Z));};
  g.patch(flipper,29,31,[&](float u,float v){
   V d=norm(wing(v+.001f)-wing(v-.001f)),b=across(v),c=cross(d,b);
   float w=.104f+.023f*sinf(v*pi)-.049f*v;
   w*=sqrtf(sm(1,.792f,v));
   return wing(v)+w*(b*cosf(tau*u)+c*.872f*sinf(tau*u));
  },true);
  // Three ranks of overlapping coverts follow the elbow and the wrist.
  for(int side:{-1,1})for(int j=0;j<3;j++)for(int i=-2;i<=2;i++){
   float x=i*.031f,t=.073f+.226f*j;
   V off=Z*(side*(.091f-.012f*j-.003f*abs(i)));
   V root=wing(t)+across(t)*x+off*.742f;
   V mid=wing(t+.173f)+across(t+.173f)*x+off*1.252f;
   float tipT=t+.355f-.032f*abs(i)+.061f*(j==2);
   V tip=wing(tipT)+across(tipT)*x*.733f+off*.923f;
   quill(g,(abs(i)==2||j==1)?silverVane:blackVane,root,mid,tip,across(t),Z*side,.026f);
  }
 }
}
void curtains(Pass&g,const Show&q){
 for(int k:{-1,1}){
  auto fabric=[&](float u,float v){
   float y=-.35f+4.73f*v;
   float wave=pi*2*(8.122f*u+.113f*sinf(y*2.1f+q.f*.043f)*(1-.67f*q.open));
   float x=q.opening(y)+.018f*sm(.93f,.98f,v)+u*(3.63f-q.open*1.2f);
   return V(q.seam()+k*x,y,drapeZ+.103f*cosf(wave)+.018f*sinf(wave*2));
  };
  g.patch(curtain,174,32,fabric);
  for(float u:{.004f,.036f,.053f}){
   g.tube(gold,[&](float t){return fabric(u,t)+Z*.021f;},u<.02f?.016f:.006f,54,9);
  }
 }
}
#include "stage.hpp"
void scene(Pass&g){
 Show q(g.F);float t=g.t;
 bool rear=g.F>=66&&g.F<=127;

 if(rear){
  g.lens(spectator(chosenRow,chosenCol),solo-Y*.334f,5.085f,.345f);
 }else{
  float widen=sm(7,59,g.F);
  g.lens({-.781f-.123f*widen,1.223f+.256f*widen,1.992f-.067f*widen},
   {-.084f,1.047f-.105f*widen,.302f},2.758f+1.873f*widen-1.335f*q.lower,5.6f,.009f-.018f*t);
 }
 if(rear)g.sun({.581f,.947f,-.663f},{0,1.163f,.268f},7.024f,1440,1.67f);
 else g.sun({-.492f,.947f,.769f},{0,1.163f,-1.433f},9.149f,1440,2.3f);
 g.aoGain=.751f;g.vig=.273f;g.bloom=.18f;
 theatre(g);bird(g,q);concertHat(g,q);curtains(g,q);
 stage(g,q,rear);
 g.develop([&](Hit h){
  V p=h.p,n=h.n;
  float direct=h.sh*sat(dot(n,g.L)),front=sat(abs(n.z)+.17f*n.y);
  float glow=sm(-.77f,.961f,n.y),rim=q4(h.fres),spec=q32(sat(dot(h.r,g.L)));
  if(h.m>=penguinFace)return finishPuppet(q,h,g.L);
  if(h.m==backdrop){
   float radius=rad(p.x*.86f,p.y-1.221f);
   float spot=sm(.817f,.621f,radius);
   return (V(.005f,.016f,.081f)+spot*V(.061f,.27f,.422f))*(.37f+.63f*q4(front));
  }
  if(h.m==marquee)return V(2.78f,1.73f,.609f);
  if(h.m==grill)return V(.018f,.012f,.028f);
  if(h.m==mic)return brightMetal(h,g.L,V(.797f,.88f,1.078f),.627f);
  if(h.m==plinth)return finish(h,g.L,rgb(0x921f39),.051f,.334f);
  if(h.m==song||h.m==peach||h.m==amber||h.m==copper||h.m==stageblue){
   int clr=h.m==song?0xffd51e:h.m==peach?0xfff3ae:h.m==amber?0xff9713:h.m==copper?0xfa4b11:0x147ab7;
   float filament=.024f*noise(173*h.u,95*h.v);
   V key=V(1,.873f,.619f)*direct*.798f;
   V fill=V(.212f,.167f,.247f)+V(.264f,.236f,.292f)*front;
   return (rgb(clr)*(fill+key+V(filament))+V(.847f,.392f,.064f)*rim*.379f)*h.ao;
  }
  if(h.m==light)return V(3.2f,1.79f,.431f);
  if(h.m==glint)return V(2.1f);
  if(h.m==curtain){
   float pile=.01f*noise(h.u*411,h.v*139);
   return (V(.564f,.009f,.022f)*(.071f+.553f*q4(front)+.299f*direct+pile)+V(.292f,.053f,.043f)*sq(h.fres))*h.ao;
  }
  if(h.m==brushedRed||h.m==brushedCream){
   bool ivory=h.m==brushedCream;
   V dye=ivory?V(1.057f,.917f,.657f):V(.427f,.006f,.025f);
   float x=2*h.u-1,y=2*h.v-1;
   float warp=sin(124*h.v+7.43f*h.u);
   float shine=sm(.71f,1.f,abs(y));
   float stitch=max(abs(x),abs(y));
   float bead=bell((stitch-.942f)*82);
   float cord=bell((stitch-.883f)*131)*sm(.043f,.191f,abs(saw((x+y)*19.f)));
   float pile=.036f*noise(x*32,y*53)+.033f*noise(x*69,y*47)+.015f*warp;
   float groove=.16f*bell((stitch-.917f)*43);
   V c=dye*(.293f+.393f*direct+.323f*front+.059f*shine+pile-groove);
   return (c+V(.171f,.113f,.048f)*(cord+bead)*.762f+V(.099f,.038f,.023f)*rim)*h.ao;
  }
  if(h.m==velvet||h.m==seat||h.m==pearl){
   V dye=h.m==pearl?V(1.08f,.941f,.687f):h.m==seat?V(.068f,.003f,.009f):V(.299f,.003f,.018f);
   V c=dye*(.279f+.319f*direct+.381f*front+.036f*noise(h.u*64,h.v*101));
   return (c+V(.08f,.021f,.016f)*rim)*h.ao;
  }
  if(h.m==brass||h.m==gold||h.m==button)return brightMetal(h,g.L,V(.992f,.577f,.173f),.537f);
  if(h.m==hat||h.m==feathers||h.m==flipper||h.m==hair){
   V c=rgb(h.m==hat?0x121322:h.m==hair?0x10121b:0x142236);
   if(h.m==hat){
    // Tall panels in the wings draw a blue silk sheen around the turn.
    float panels=bell((h.r.x+.783f)*7.6f)+.54f*bell((h.r.x-.82f)*9.3f);
    c+=V(.017f,.028f,.071f)*panels*(1.f-.84f*fabsf(n.y));
   }
   return (c*(.434f+direct+.36f*front+.049f*noise(173*h.u,95*h.v))+V(.084f,.118f,.181f)*(.45f*spec+.769f*rim+.069f*glow)+V(.056f,.024f,.013f)*sat(n.x))*h.ao;
  }
  if(h.m==plume)return mix(V(.649f,.321f,.043f),V(1,.882f,.592f),sm(0,.147f,h.u))*(.691f+.148f*sinf(pi*h.v)+.31f*direct);
  if(h.m==white||h.m==bill){
   V c=h.m==bill?rgb(0xffa11a):rgb(0xfff8e0);
   return (c*(.527f+.62f*direct+.26f*front)+V(.323f,.169f,.053f)*rim)*h.ao;
  }
  if(h.m==band||h.m==ribbon)return finish(h,g.L,rgb(h.m==band?0xc51822:0xff4721),.083f,.491f);
  if(h.m==wood)return finish(h,g.L,rgb(0x7a3d22)*(.94f+.147f*noise(p.x*6,p.z*51)),.07f);
  int clr=h.m==wall?0x652536:h.m==walnut?0x48221b:h.m==iris?0x35191a:h.m==jet?0x090a10:h.m==carpet?0x551323:0x291117;
  return finish(h,g.L,rgb(clr),h.m==jet?.024f:.039f,.214f);
 },[](V){return rgb(0x1c0817);});
}
}
