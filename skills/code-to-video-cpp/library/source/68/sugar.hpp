#pragma once
namespace Sugar {
enum {VELLUM=810,STRIPE,ROD,END,SYRUP,BAR,STONE,AWNING,FOIL};
const V charcoal=rgb(0x150d1a),cream=rgb(0xfff1dd),berry=rgb(0xef1039),pink=rgb(0xffa1ba),cherry=rgb(0xb00b33),cocoa=rgb(0x370b24),gold=rgb(0xebaa5b),red=rgb(0xfb3e45);
constexpr float rail=1.794f,height=1.802f,slant=.319f,half=.789f,spacing=.571f,radius=.171f;
constexpr int count=9;
float station(int i){return (i-4)*spacing+.177f;}
float elapsed(int j,float f){return f-27.0f-(count-1-j)*9.31f;}
V sugar(float u,float v){
 float k=abs(frac(u+v*2.282f)-.5f);
 V c=mix(cream,berry,ink(k-.127f,.009f));
 c=mix(c,cherry,ink(abs(k-.176f)-.013f,.006f));
 return c;
}
struct Pose{V low,high;float spin;};
Pose rods[count];
V surface(Stage&d,int m,V p,V n,V e,V c,V uv,int x,int y,float z){
 if(m==STRIPE){
    float u=.5f+asinf(clamp(uv.x/radius,-1.f,1.f))/tau;
    c=sugar(u,uv.y+slant*uv.x/(2*half*sqrtf(1-sq(slant))));
    c=c*(.969f+.047f*noise2(uv.y*156,uv.x*169));
 }
 if(m==VELLUM||m==STRIPE){
  float f=sat(dot(n,d.lamp));
  float shade=d.shade(p,n);
  return c*(.827f+f*.264f*shade+.072f*noise(uv*137))+V{26,13,29}*sat(pow4(1-dot(n,e))+.143f*sat(n.y));
 }
 if(m==ROD||m==END){
   if(m==ROD)c=sugar(uv.x,uv.y);
   else{
    float a=atan2f(uv.z,uv.x);
    float h=hypot2(uv.x,uv.z);
    c=sugar(a/tau+uv.y,h*.553f);
    c=mix(c,cream,s(.098f,.079f,h));
   }
   float w=noise(uv*174),crystal=noise(uv*93);
   V slope=n;
   n=norm(n+V{.016f*w,.019f*crystal,.019f*w});
   float sh=d.shade(p,slope);
   float ao=d.ao(x,y,n,z);
   float k=sat(dot(n,d.lamp));
   float spec=pow16(sat(dot(n,norm(d.lamp+e))));
   V r=reflect(-e,n);
   float strip=pulse(-.797f,-.74f,-.562f,-.486f,r.x)*s(-.07f,.51f,r.y)+pulse(.41f,.472f,.527f,.617f,r.x)*s(.14f,.71f,r.y);
   float rim=pow4(1-dot(e,n));
   V reflected=V{113,117,124}*(strip*.789f+pow4(spec)*sh+rim*.421f);
   return c*((.762f+.301f*k*sh+.021f*crystal)*(.754f+.246f*ao))+reflected+V{17,5,3}*(rim+pow4(sat(-dot(n,d.lamp))));
 }
 if(m==SYRUP){
   float vein=noise2(p.x*.55f,p.z*1.111f);
   float texture=noise2(p.x*94,p.z*113);
   c=c*(.963f+.093f*vein+.041f*texture);
   float a=d.ao(x,y,n,z);
   float sh=d.shade(p,n);
   V floor=c*((.77f+.263f*sh)*(.522f+.478f*a))+V{39,29,25}*pow4(1-dot(n,e));
   if(p.z>-.15f&&p.z<3.5f&&abs(p.x)<4.5f){
    float closest=100,contact=1,wt=0;
    V ray=reflect(-e,n),reflection{};
    for(int i=1;i<count;i++){
      auto pose=rods[i];V axis=pose.high-pose.low,w=pose.low-p;
      float j=dot(axis,ray),k=dot(w,ray),l=dot(w,axis);
      float t=sat((k*j-l)/(len2(axis)-j*j));
      float h=k+t*j;
      V delta=ray*h-w-axis*t;
      float r=len(delta);
      if(h>0&&r<.274f&&h<closest){
       closest=h;
       V u=norm(cross(axis,X)),v=norm(cross(axis,u));
       float angle=(atan2f(dot(delta,v),dot(delta,u))+pose.spin)/tau;
       reflection=mix(sugar(angle,t),V{226,118,131},.315f);
       wt=.199f*s(.228f,.124f,r)*s(1.191f,.21f,h);
      }
      contact=min(contact,len2(w-axis*sat(l/len2(axis))));
    }
    floor=mix(floor,reflection,wt)*(.584f+.416f*s(.023f,.116f,contact));
   }
   return floor;
 }
 if(m==BAR)return d.base(GOLD,p,n,e,c,uv,x,y,z);
 if(m==AWNING)c=mix(cream,pink,ink(abs(frac((p.x+p.y*.141f)*.641f)-.5f)-.266f));
 return d.base(m,p,n,e,c,uv,x,y,z);
}
Pose candy(int i,float f){
 float dt=elapsed(i,f);
 float fall=sat(dt/15.18f);
 float y0=rail+height*.5f-half*sqrtf(1-sq(slant));
 float drop=(y0-.068f)*sq(fall);
 // The tip drops on the axis of its window. After clearing the stock it
 // becomes a pivot, with separate damped restitution at both ends.
 float hit=pos(dt-15.18f),tip=pos(dt-15.18f-12.39f);
 float angle=1.570796f*sq(sat(hit/12.39f));
 angle-=.28f*abs(sinf(.443f*tip))*expf(-.131f*tip);
 float bounce=.139f*abs(sinf(hit*.514f))*expf(-.157f*hit);
 float slide=.193f*s(3,31,hit)+.052f*sin(i*3.871f)*s(8,32,hit)+(.211f+.089f*s(3,9,i))*s(13,49,hit);
 float bias=.055f*bipolar(i*67+9)*s(7,22,hit);
 float wx=slant+bias;
 V axis={wx,sqrtf(1-sq(wx))*cosf(angle),sqrtf(1-sq(wx))*sinf(angle)};
 V low={station(i)-slant*half-drop*slant/sqrtf(1-sq(slant))+slide,y0-drop+bounce+pos(radius*sqrtf(pos(1-sq(axis.y)))-.058f),.0f};
 low.z+=.051f*sq(fall)+.156f*s(0,21,hit)+.074f*bipolar(i+55)*s(4,22,hit);
 V high=low+axis*(2*half);
 return {low,high,.317f*drop+slide/radius};
}
void twist(Local room,int i){
 Stage&d=room.d;Pose a=rods[i];
 V t=norm(a.high-a.low),u=norm(cross(t,X)),v=cross(t,u);
 float angle=-a.spin;
 d.grid(ROD,49,65,[&](float w,float f){
   float phase=tau*w+angle;
   V ring=u*cosf(phase)+v*sinf(phase);
   float h=radius-.011f*pow16(2*f-1)+.0019f*cosf(7*(tau*w+f*17));
   V p=mix(a.low,a.high,f)+ring*h;
   return Vertex{p,cream,{w,f,0}};
 },true);
 for(int j=0;j<2;j++){
   V p=j?a.high:a.low;
   float s=j?1.f:-1.f;
   d.grid(END,49,5,[&](float w,float f){
    float phase=tau*w+angle;
    V ring=u*cosf(phase)+v*sinf(phase);
    return Vertex{p+ring*(.162f*f)+t*(s*.014f*(1-f*f)),cream,{cosf(w*tau)*f*radius,j?.21f:.55f,sinf(w*tau)*f*radius}};
   },true);
 }
}
void packet(Stage&d){
 Local b{d};
 // A stationary cut sleeve over a travelling black and gilt bottom drawer.
 float a=slant/sqrtf(1-sq(slant));
 float loc=rail+height*.5f;
 auto board=[&](float l,float r,float bottom,float top,float z,int m,V c,float origin){
  d.grid(m,2,2,[&](float u,float v){
    float x=mix(l,r,u),y=mix(bottom,top,v);
    V p={x+(y-loc)*a,y,z};
    return Vertex{p,c,{(x-origin)*sqrtf(1-sq(slant)),.5f+(y-loc)/(2*half*sqrtf(1-sq(slant))),0}};
  });
 };
 float z=.198f;
 float wide=.136f;
 float edge0=station(0)-.459f,edge1=station(8)+.439f;
 float bottom=loc-.721f,top=loc+.721f;
 board(edge0,edge1,rail,bottom,z,VELLUM,charcoal,0);
 board(edge0,edge1,top,rail+height,z,VELLUM,charcoal,0);
 float l=edge0;
 for(int i=0;i<count;i++){
  float x=station(i);
  board(l,x-wide,bottom,top,z,VELLUM,charcoal,0);
  if(i==0||control)board(x-wide,x+wide,bottom,top,z,STRIPE,cream,x);
  else{
   for(float k:{-1.f,1.f}){
    float dx=x+k*wide;
    d.grid(VELLUM,1,1,[&](float u,float v){
      float y=mix(bottom,top,v);
      V p={dx+(y-loc)*a,y,z-u*.031f};
      return Vertex{p,cocoa,p};
    });
   }
  }
  l=x+wide;
 }
 board(l,edge1,bottom,top,z,VELLUM,charcoal,0);
 board(edge0,edge1,rail,rail+height,-z,VELLUM,rgb(0x080513),0);
 for(float y:{rail+.089f,rail+height-.089f}){
  b.box({.169f+a*(y-loc),y,z+.009f},{5.206f,.015f,.017f},gold,.004f,BAR);
  for(int i=0;i<=17;i++){
   float x=edge0+.167f+.302f*i+(y-loc)*a;
   b.ell({x,y+.044f,.212f},gray(.013f),cream,FOIL,{},8);
  }
 }
 for(float x:{edge0,edge1}){
  b.beam({x-a*height*.5f,rail,0},{x+a*height*.5f,rail+height,0},.401f,.056f,charcoal,.013f,VELLUM,Z);
  b.beam({x-a*height*.5f,rail,z+.006f},{x+a*height*.5f,rail+height,z+.006f},.021f,.022f,gold,.004f,BAR,Z);
 }
 b.box({.177f+height*.5f*a,rail+height,0},{5.541f,.104f,.436f},charcoal,.024f,VELLUM);
 b.box({.177f+height*.5f*a,rail+height+.049f,0},{5.536f,.023f,.427f},gold,.006f,BAR);
 // Support edge and release times share a single distance clock.
 float position=station(8)-slant*half-.119f-(d.frame-27)*spacing/9.31f;
 float edge=clamp(position,edge0-.312f,edge1-.236f);
 Local tab=b.child({edge,rail-.069f,0});
 tab.box({-2.814f,0,0},{5.628f,.084f,.457f},charcoal,.021f,VELLUM);
 tab.box({-2.811f,-.041f,.202f},{5.621f,.025f,.081f},gold,.009f,BAR);
 tab.ell({-.062f,0,.269f},{.104f,.094f,.09f},red,GLAZE);
 for(int i=1;i<count;i++)twist(b,i);
 for(float x:{-3.416f,3.442f}){
   Local post=b.child(X*x-Z*.352f);
   post.rod({0,.066f,0},{0,3.627f,0},.046f,gold,BAR,24);
   post.rod(O,Y*.118f,.386f,cocoa,GLAZE,40,.227f);
   post.rod(Y*.079f,Y*.194f,.201f,gold,BAR,28,.109f);
   post.ring(Y*3.638f,.212f,.044f,gold,BAR,{},36);
   post.ell({0,3.642f,0},gray(.13f),berry,GLAZE);
   post.rod({0,3.417f,0},{-.244f*x,3.417f,0},.047f,gold,BAR);
 }
 b.box({0,3.437f,-.263f},{5.721f,.154f,.166f},cocoa,.022f,VELLUM);
}
void set(Stage&d){
 float f=d.frame,down=smooth5(5,65,f),orbit=smooth5(37,166,f);
 for(int i=1;i<count;i++)rods[i]=candy(i,f);
 V interest={.191f-.321f*down,2.553f-.949f*down+.073f*orbit,.119f+.547f*down};
 V eye=mix(V{.389f,2.28f,8.914f},V{4.796f,5.31f,9.89f},orbit);
 d.view(eye,interest,6.617f+1.56f*down+2.19f*orbit,interest,31.f,.025f*down);
 d.sun({-.638f,1,.789f},{0,1.526f,0},15.773f);
 d.ambient=.423f;d.fill=.226f;d.key={.982f,.834f,.763f};d.sky=rgb(0xffdfd0);d.ground=rgb(0xfa779d);d.edge={.689f,.35f,.331f};d.softness=.059f;
 d.keep=1.509f;d.fogAmount=.346f;d.fogEnd=10.173f;d.fogColour=rgb(0xf6abb3);d.grain=1.419f;d.vignette=.271f;d.bloom=.059f;
 Local shop{d};
 d.grid(SYRUP,18,18,[&](float u,float v){return Vertex{{40*u-20,0,21*v-11},pink,O};});
 shop.box({0,4,-6.812f},{50,10,.332f},cream,0,AWNING);
 for(int i=-9;i<=8;i++){
   float x=i*1.177f;
   V c=i%2?berry:pink;
   shop.box({x,1.515f,-4.89f},{1.041f,2.914f,.116f},c,.039f,GLAZE);
   shop.arc({x,2.96f,-4.861f},X*.563f,Y*.563f,0,pi,.094f,c,GLAZE);
   shop.ell({x,2.915f,-4.881f},{.561f,.563f,.096f},c,GLAZE);
   shop.ell({x,2.896f,-4.771f},gray(.107f),V{332,292,213},LAMP);
   shop.rod({x-.576f,0,-4.876f},{x-.576f,3.097f,-4.876f},.041f,gold,BAR);
 }
 for(float z:{-2.932f,-3.014f,-3.947f})shop.box({0,.013f,z},{18,.015f,.025f},cream,.004f);
 for(float x:{-5.144f,5.121f}){
  Local l=shop.child({x,.008f,-2.199f});
  l.rod(O,Y*2.037f,.051f,cream);
  for(int i=0;i<24;i++){
   float f=i/24.f;
   l.arc({0,2.046f,0},X*.911f,Y*.911f,f*tau,(f+.97f/24)*tau,.106f,i%2?berry:cream,GLAZE,4);
  }
 }
 packet(d);
}
}
