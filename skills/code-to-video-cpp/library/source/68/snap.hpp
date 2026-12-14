#pragma once
namespace Snap {
enum {COVER=610,BRISTOL,BOARD,CHERRY,TOOTH,BACK};
const V cherry=rgb(0xc50729),ruby=rgb(0xfe243b),black=rgb(0x181129),pink=rgb(0xff93a1),aqua=rgb(0x3fdac4),cream=rgb(0xfff6e3),berry=rgb(0x6c1339),gold=rgb(0xfdbe53);
struct Motion{float z,lift,turn,peel,flip,chatter,roll;};
Motion motion(float f){
 float peel=smooth5(23,76,f);
 float flip=smooth5(52,73,f);
 float stride=pos(f-59)/16.8f;
 float n=floorf(stride),u=frac(stride);
 float surge=(1-pow4(2*u-1));
 float z=(n+u)*(1.336f+.164f*s(59,102,f));
 float h=4*u*(1-u)*(.436f+.319f*s(90,136,f));
 float jaw=-.018f+.153f*sq(sin((f-59)*pi/8.4f))+.37f*surge*s(43,74,f);
 return {z,h,-2.87f*peel,peel,flip,jaw,sinf(stride*pi)*.143f};
}
V behind(Stage&d,int x,int y){
 auto a=d.under[clamp(y,0,d.rh-1)*d.rw+clamp(x,0,d.rw-1)];
 if(a.i<0)return rgb(0xfa8f99);
 auto face=d.faces[a.i];
 const Vertex&A=d.verts[face.a],&B=d.verts[face.b],&C=d.verts[face.c];
 auto bary=[&](V p,V q,V r){return p+(q-p)*a.u+(r-p)*a.v;};
 V p=bary(A.p,B.p,C.p),n=norm(bary(A.n,B.n,C.n)),uv=bary(A.uv,B.uv,C.uv),c=bary(A.col,B.col,C.col);
 return d.material(face.m,p,n,norm(d.cam.eye-p),c,uv,x,y,1/a.w);
}
V surface(Stage&d,int m,V p,V n,V e,V c,V uv,int x,int y,float z){
 if(m==COVER){
   V r=reflect(-e,n);
   float k=dot(n,e),edge=pow4(1-k);
   float scuff=noise2(uv.x*193,uv.y*63);
   float dark=pulse(.066f,.17f,.411f,.442f,r.y)*s(-.17f,-.63f,r.x);
   float stripe=pulse(-.761f,-.701f,-.628f,-.543f,r.x)*s(-.17f,.424f,r.y);
   stripe+=pulse(.551f,.58f,.681f,.713f,r.x)*s(.07f,.528f,r.y);
   float gleam=pow16(pow4(sat(dot(r,d.lamp))));
   V cn=d.cam.axes.inv(n);float width=(.0022f+.0039f*edge)*d.rw;
   V behindFilm=behind(d,int(roundf(x+width*cn.x)),int(roundf(y-width*cn.y)));
   float fog=.119f+.394f*edge+.021f*scuff;
   if(uv.y<.13f)fog+=.036f;
   float returnLight=.33f*ink(abs(uv.y-.1f)-.016f,.005f)+.27f*ink(abs(uv.y-.024f)-.006f,.004f);
   float soft=s(.511f,.871f,r.z)*s(.075f,.914f,r.y);
   V result=mix(behindFilm,rgb(0xd5ebfb),fog);
   result=result*(.991f-.091f*dark-.06f*edge)+V{203,246,255}*(.773f*stripe+.235f*edge+.723f*gleam+.096f*soft+returnLight);
   return result;
 }
 if(m==BRISTOL){
   float radius=hypot2(uv.x,uv.z);
   float a=atan2f(uv.x,uv.z);
   float star=ink(sinf(13*a+.55f*radius),.043f);
   c=mix(aqua,rgb(0x158691),star*.72f);
   float edge=rbox(uv.x,uv.z,1.651f,1.47f,.13f);
   c=mix(c,cream,ink(abs(edge+.049f)-.018f));
   
   if(radius<.724f)c=cream;
   if(abs(uv.x)>1.397f&&abs(uv.z)>1.231f)c=berry;
   c=c*(.983f+.034f*noise(uv*71));
 }
 if(m==BOARD){
  int i=floorf(p.x/.943f),j=floorf(p.z/.943f);
  c=(i+j)&1?rgb(0x1e1525):rgb(0xffeed8);
  c=c*(.968f+.022f*noise2(p.x*42,p.z*42));
  Motion b=motion(d.frame);
  c=c*(1-.613f*gauss(p.x/.88f)*gauss((p.z-b.z)/.687f)*(.98f-.54f*b.lift));
 }
 if(m==TOOTH||m==CHERRY){
   float a=d.ao(x,y,n,z),sh=d.shade(p,n);
   float f=sat((dot(d.lamp,n)+.36f)/1.36f);
   V r=reflect(-e,n);
   float stripe=pulse(-.756f,-.693f,-.574f,-.484f,r.x)*s(.11f,.51f,r.y)+pulse(.435f,.475f,.529f,.588f,r.x)*s(.011f,.57f,r.y);
   float rim=pow4(1-dot(n,e)),glow=pow16(sat(dot(r,d.lamp)));
   V extra=V{1,.977f,.922f}*(.77f+.477f*f*sh)+V{.207f,.177f,.159f}*s(.21f,.911f,n.y);
   V tint=m==TOOTH?rgb(0xffe2d4):rgb(0xfc1440);
   return mix(c*extra,tint,.081f)*(.71f+.29f*a)+V{219,226,249}*((m==CHERRY?.501f:.263f)*stripe+.601f*glow+.175f*rim)*(.615f+.385f*sh);
 }
 if(m==BACK)c=c*(1+.067f*cosf(p.x*8));
 return d.base(m,p,n,e,c,uv,x,y,z);
}
void dentures(Local b,float gape,float spin,bool hero){
 Stage&d=b.d;
 for(int i=0;i<2;i++){
   float side=i?1:-1;
   Local row=b.child({0,.534f,-.498f},rx(i?-gape:0)).child({0,0,.526f});
   V gum=Y*(side*.313f);
   row.ell(gum-Z*.068f,{.913f,.186f,.703f},cherry,CHERRY,{},hero?38:12);
   row.ell(Y*(side*.193f)-Z*.071f,{.782f,.066f,.619f},black,MATTE,{},hero?28:10);
   if(!i)row.ell({0,-.148f,.179f},{.462f,.067f,.337f},ruby,CHERRY,{},hero?26:10);
   // Full arch with smaller canines and tapered edge teeth.
   int count=hero?12:8;
   for(int j=0;j<count;j++){
     float t=(j+.5f)/count*2-1,theta=t*1.981f;
     float x=.804f*sinf(theta),z=.612f*cosf(theta);
     float length=.236f-.052f*abs(t)+(j==3||j==8?.025f:0);
     float w=(hero?.267f:.382f)-.063f*abs(t),height=length*.5f+.016f;
     Local tooth=row.child({x,side*height,z},ry(theta)*rz(.077f*side*sinf(j*6.71f)));
     tooth.box(O,{w,length+.025f,.203f},cream,hero?.062f:0,TOOTH);
   }
   // Moulded gum lip retains an undercut instead of separate balls.
   d.grid(CHERRY,hero?56:22,hero?14:6,[&](float u,float v){
    float a=tau*u,b=tau*v;
    float r=.117f*cosf(b);
    V p={sinf(a)*(.814f+r),side*(.364f+.13f*sinf(b)+.008f*sinf(6*a)),cosf(a)*(.604f+r)};
    return Vertex{row.at(p),i?ruby:cherry,p};
   },true,true);
   for(float j:{-1.f,1.f}){
    row.beam({.664f*j,0,-.526f},{.64f*j,side*.288f,-.207f},.149f,.071f,black,.021f,METAL);
    row.beam({.529f*j,0,-.526f},{.488f*j,side*.317f,-.251f},.067f,.074f,gold,.021f,STEEL);
   }
   if(hero)for(float j:{-1.f,1.f})row.rod({.776f*j,side*.339f,-.113f},{.917f*j,side*.339f,-.113f},.043f,gold,STEEL,9);
 }
 for(float j:{-1.f,1.f}){
   b.rod({.453f*j,.556f,-.506f},{.762f*j,.556f,-.506f},.114f,black,METAL,14);
   b.rod({.75f*j,.551f,-.514f},{.812f*j,.551f,-.514f},.069f,gold,GOLD,12);
   b.ell({.553f*j,.039f,-.089f},{.136f,.038f,.168f},black,RUBBER,{},12);
 }
 Local key=b.child({.853f,.408f,-.044f},rx(spin));
 key.rod({-.069f,0,0},{.372f,0,0},.048f,gold,GOLD,hero?20:8);
 key.rod(O,{.149f,0,0},.084f,black,STEEL,14);
 for(float k:{-1.f,1.f})key.ring({.439f,.133f*k,0},.117f,.038f,gold,GOLD,{},hero?23:10,hero?8:4);
}
V bubble(float h,float t,float inv){
 float angle=h*tau,a=cosf(angle),b=sinf(angle);
 float rad=control?.167f:.763f;
 V dir={signpow(a,rad),0,signpow(b,rad)};
 float bump=gauss((dir.z+.053f)/.553f)*s(.44f,.93f,dir.x);
 float nip=1-.061f*gauss((t-.421f)/.071f);
 float fitted=control?1:nip;
 float width=control?1.574f:1.128f+.517f*bump*(1-s(.47f,.616f,t));
 float depth=control?1.117f:.93f;
 float height=1.311f;
 float wall=sat((t-.14f)/.64f),top=sat((t-.771f)/.229f);
 float lip=1-s(.005f,.141f,t);
 float k=(1-.087f*s(.691f,.816f,t))*fitted*(1-top);
 float z=height*(s(.118f,.813f,t)*.978f+.023f*top);
 z+=.026f*gauss((t-.069f)/.024f)+.051f*gauss((t-.134f)/.016f);
 float rel=inv*1.167f-.167f*inv*inv;
 float buckle=.207f*sinf(h*tau*4+t*3)*4*inv*(1-inv)*s(.186f,.87f,t);
 V q={dir.x*(width*k+lip*.107f),z*(1-1.884f*rel)+buckle,dir.z*(depth*k+lip*.237f)};
 if(top>0)q.y=mix(q.y,1.384f*(1-1.884f*rel)+.068f*4*inv*(1-inv),s(.0f,.86f,top));
 return q;
}
void packet(Local plate,bool hero){
 Stage&d=plate.d;
 Motion t=motion(d.frame);
 float peel=hero?t.peel:0;
 // Board remains on the line as the drawn PET rolls off its sealing flange.
 d.grid(BRISTOL,hero?40:3,hero?36:3,[&](float u,float v){
   V orig={(u-.5f)*3.406f,.101f,(v-.5f)*3.028f};
   float front=1.51f-3.24f*peel;
   V q=orig;
   q.y+=.074f*gauss((q.z-front+.27f*q.x)/.351f)*4*peel*(1-peel);
   return Vertex{plate.at(q),aqua,orig};
 });
 plate.box({0,.054f,0},{3.411f,.081f,3.035f},berry,.031f);
 if(hero){
   float z=t.z,y=t.lift+.105f-.098f*s(.92f,1.567f,z);
   float x=.192f*sinf(z*1.74f);
   dentures(plate.child({x,y,z},ry(.28f*sinf(z*2.08f))*rz(t.roll)*rx(-.133f*sinf(z*2.781f))),t.chatter,d.frame*.126f,true);
 }else dentures(plate.child(Y*.111f),.063f,1.39f,false);
 d.grid(COVER,hero?116:32,hero?58:16,[&](float h,float v){
   V p=bubble(h,v,hero?t.flip:0);
   V hinge={0,.138f,-1.238f};
   float z=p.z+1.238f;
   float curl=hero?s(9,35,d.frame)*(1-s(34,58,d.frame)):0;
   float lift=.37f*curl*s(.61f,1.861f,p.z+.557f*p.x);
   float angle=(hero?t.turn:0)*(.91f+.09f*s(-.65f,1.24f,p.x));
   V q=hinge+rx(angle)*V{p.x,p.y+lift,z};
   return Vertex{plate.at(q),cream,{h,v,0}};
 },true);
}
void set(Stage&d){
 d.clearcoat=COVER;
 Motion t=motion(d.frame);
 float moving=smooth5(34,115,d.frame);
 V focus={.093f,.693f+t.lift*.72f,t.z+.05f};
 V eye=focus+mix(V{2.362f,2.973f,4.768f},V{-.982f,.732f,4.412f},moving);
 float width=4.728f+1.103f*gauss((d.frame-53)/16.f)-.302f*moving;
 d.view(eye,focus,width,focus,18.24f,-.13f*(1-moving)+.04f*sinf(t.z*.78f));
 d.sun({-.49f,1,.714f},focus,16.41f);
 d.sky=rgb(0xbcebe6);d.ground=rgb(0xf3818d);d.ambient=.34f;d.fill=.184f;d.softness=.069f;d.fogAmount=.346f;d.fogStart=1.929f;d.fogEnd=10.986f;
 d.fogColour=rgb(0xebabc0);d.bloom=.083f;d.keep=.644f;d.grain=1.688f;d.vignette=.41f;
 Local factory{d};
 d.grid(BOARD,23,26,[&](float u,float v){return Vertex{{(u-.5f)*33,-.009f,v*32-16},pink,O};});
 factory.box({0,4,-11},{33,9,.237f},pink,0,BACK);
 for(int i=-9;i<=9;i++){
  factory.box({i*1.079f,3,-10.523f},{.846f,7,.123f},i%2?aqua:cream,.043f);
  factory.ell({i*1.079f,1.862f,-10.411f},gray(.139f),V{345,241,169},LAMP);
 }
 for(int j=-2;j<=3;j++){
  if(t.z<j*3.374f-4.85f||t.z-j*3.374f>15.06f)continue;
  for(float x:{-3.655f,3.655f})packet(factory.child({x,0,j*3.374f}),false);
  if(j<-1)packet(factory.child({0,0,j*3.374f}),false);
 }
 packet(factory,true);
}
}
