#pragma once
// Two independent, collimated light paths. Their receivers are also the two gauge plates.
namespace sorter {
constexpr float R=.811f, pad=.047f, radius=R+pad,wall=.142f,seat=2.134f;
V red=rgb(0xeb281c),red2=rgb(0xac0e0d),ink=rgb(0x0e1530),mustard=rgb(0xffb916),green=rgb(0x099581),cobalt=rgb(0x1038a4),ivory=rgb(0xf7e6b8),gum=rgb(0xf99c91);
struct Solid{
 V center{};
 M rot{};
 array<V,5> faces;
 // Intersection of the square extrusion down y with a triangular extrusion along x.
 void pose(V at,float theta){
    center=at;rot=rz(theta);
    faces={rot*X,rot*(-X),rot*(-Y),rot*v(0,1,2),rot*v(0,1,-2)};
 }
 float overlap(V points,V direction)const{
    if(control)return 0;
    float low=0,high=32;
    for(V n:faces){
      float d=dot(n,direction),k=R-dot(n,points-center);
      if(abs(d)<.00001f){if(k<0)return 0;continue;}
      float hit=k/d;
      if(d<0)low=max(low,hit);else high=min(high,hit);
    }
    return s(-.002f,.006f,high-low);
 }
};
static Solid wedge;
V screen(Stage& d,int m,V p,V n,V eye,V col,V uv,int x,int y,float z){
   bool wall=m==101;
   float dark=wedge.overlap(p,wall?-X:Y);
   float u=wall?p.y:p.x,v=p.z;
   float dist=abs(frac(u*.617f)-.5f),h=abs(frac(v*.617f)-.5f);
   float grid=1-.163f*s(.011f,.001f,min(dist,h));
   float fgrid=abs(frac(4.932f*u)-.5f),vgrid=abs(frac(4.932f*v)-.5f);
   grid*=1-.051f*s(.034f,.014f,min(fgrid,vgrid));
   grid*=1-.359f*s(.019f,.011f,sqrtf(dist*dist+h*h));
   float dither=1+.023f*noise2(111*u,111*v)+.012f*noise2(4*u,4*v);
   float nv=sat(dot(n,eye));
   float yfall=.871f+.129f*s(0,3.56f,p.y);
   V c=wall?rgb(0xffd876)*yfall:rgb(0x72cedd);
   V mask=wall?rgb(0x622849):rgb(0x0f2f78);
   float contact=d.ao(x,y,n,z);
   float vignette=1-.103f*sq(p.z/2.38f);
   if(!wall){
     float proximity=bell(max(0.f,abs(p.x-wedge.center.x)-R)*6)*bell(max(0.f,abs(p.z)-R)*6)*s(1.73f,.87f,wedge.center.y);
     c=mix(c,::v(17,87,116),.72f*proximity);
     c=c*(1-.244f*bell(p.x*2.14f));
   }
   V result=mix(c,mask,dark)*(dither*grid*(.51f+.49f*contact)*vignette);
   return result+strip(reflect(-eye,n),d.sky,d.ground)*(.022f+.027f*(1-nv));
}
void prism(Rig g,float f){
 // Cut enamel and two inlaid brass pinstripes identify a specific edge through the turn.
 V a=v(0,-R,-R),b=v(0,-R,R),c=v(0,R);
 for(int i:{-1,1}){
    V x=X*(i*R);
    g.tri(PAINT,a+x,b+x,c+x,i<0?red2:red);
    for(float s:{.879f,.823f}){
      V h=-Y*(R/3.f);
      auto small=[&](V q){return mix(h,q,s)+X*(i*(R+.001f));};
      for(auto [u,t]:{pair{a,b},pair{b,c},pair{c,a}})g.beam(MATTE,small(u),small(t),s>.84f?.023f:.014f,.0024f,ivory,X);
    }
    V base=x-Y*(R*.307f);
    g.cyl(PAINT,base,base+i*X*.007f,.144f,ink,32);
    g.cyl(BRASS,base+i*X*.008f,base+i*X*.013f,.092f,mustard,32);
    g.rod(GRAPHITE,base+i*X*.012f,base+i*X*.019f,.038f,ink,6);
 }
 for(auto [l,r]:{pair{a,b},pair{b,c},pair{c,a}}){
    g.quad(PAINT,l-X*R,l+X*R,r+X*R,r-X*R,l.y==b.y&&r.y==c.y?red:rgb(0xff3420));
    V n=norm(cross(r-l,X));if(dot(n,l)<0)n=-n;
    for(float i:{-1.f,1.f}){
       V dx=X*(i*(R-.093f));
       g.beam(MATTE,l+dx+n*.003f,r+dx+n*.003f,.022f,.005f,ivory,n);
       g.beam(MATTE,l+dx+n*.003f-i*X*.047f,r+dx+n*.003f-i*X*.047f,.011f,.005f,mustard,n);
       g.rod(PAINT,l+X*R,r+X*R,.014f,rgb(0xf54b1a));
    }
    g.rod(PAINT,l-X*R,l+X*R,.013f,rgb(0xff6b27),10);
 }
 // The front medallion is flush to the sloping plane, clear of both gauges.
 V n=norm(v(0,1,2)),up=norm(c-b);
 Rig s=g.at(mix(b,c,.467f),M{X,up,n});
 s.cyl(MATTE,O,Z*.006f,.277f,ivory,48);
 s.cyl(PAINT,Z*.006f,Z*.009f,.216f,mustard,48);
 s.tri(MATTE,v(0,.142f,.012f),v(-.116f,-.075f,.012f),v(.116f,-.075f,.012f),red2);
}
void gauge(Rig g){
 // Exact aperture and return edges, with a small clearance on five faces.
 constexpr float W=1.935f,H=4.01f;
 V a=v(0,.014f,-radius),b=v(0,.014f,radius),c=v(0,.014f+2*radius);
 auto B=v(0,.014f,W),A=v(0,.014f,-W);
 for(float s:{-1.f,1.f}){
   Rig r=g.at(X*wall*s);
   int m=s<0?101:MATTE;
   V back=rgb(0x163da3);
   r.quad(m,v(0,c.y,-W),v(0,c.y,W),v(0,H,W),v(0,H,-W),back);
   r.quad(m,c,v(0,c.y,-W),A,a,back);
   r.quad(m,b,B,v(0,c.y,W),c,back);
   for(auto [p,q]:{pair{a,c},pair{b,c}}){
      r.beam(PAINT,p,q,.055f,.039f,s<0?ink:mustard,X,.012f);
      V e=norm(cross(q-p,X));if(dot(e,p-Y*.72f)<0)e=-e;
      r.beam(MATTE,p+e*.066f,q+e*.066f,.022f,.018f,s<0?red:ivory,X);
   }
   for(float z:{-.917f,.917f}){
      r.box(MATTE,v(0,2.766f,z),v(.011f,2.366f,.016f),s<0?rgb(0xd49b4a):rgb(0x154297));
   }
 }
 for(auto [p,q]:{pair{a,c},pair{b,c}})g.quad(PAINT,p-X*wall,q-X*wall,q+X*wall,p+X*wall,red2);
 for(int k:{-1,1}){
   g.box(PAINT,v(0,H*.5f,k*(W+.055f)),v(2*wall+.077f,H+.125f,.162f),mustard,.031f);
   g.box(PAINT,v(0,H*.5f,k*(W+.119f)),v(.17f,H+.117f,.048f),ink,.009f);
   for(int j=0;j<7;j++){
     V o=v(0,.217f+.594f*j,k*(W+.146f));
     g.cyl(MATTE,o,o+Z*(k*.031f),j==6?.059f:.027f,j==6?red:ivory,16);
   }
   g.box(PAINT,v(.062f,.214f,k*(W+.119f)),v(.398f,.291f,.278f),red,.021f);
 }
 g.box(PAINT,v(0,H+.038f),v(.342f,.115f,2*W+.231f),ink,.028f);
 g.box(PAINT,v(0,H+.111f),v(.19f,.058f,2*W+.176f),red,.011f);
}
void receptor(Rig r,float f){
 float h=radius;
 float A=seat-h,B=seat+h;
 auto flo=[&](float a,float b,float c,float d){
   r.quad(102,v(a,0,c),v(b,0,c),v(b,0,d),v(a,0,d),ivory);
 };
 flo(-6.35f,A,-2.38f,2.38f);
 flo(B,5.3f,-2.38f,2.38f);
 flo(A,B,-2.38f,-h);flo(A,B,h,2.38f);
 for(int k:{-1,1}){
   r.box(PAINT,v((A+B)*.5f,-.348f,h*k),v(B-A,.684f,.026f),ink);
   r.box(PAINT,v(seat+k*h,-.348f,0),v(.021f,.684f,h*2),ink);
   r.box(PAINT,v(-.53f,-.19f,2.39f*k),v(11.76f,.404f,.174f),cobalt,.051f);
   r.box(PAINT,v(-.53f,-.456f,2.27f*k),v(11.78f,.13f,.233f),ink,.02f);
   r.box(PAINT,v(-.53f,-.116f,2.493f*k),v(11.16f,.031f,.046f),ivory);
   V signal=mix(mustard,tint(0xaaff44,1.32f),s(128,133,f));
   r.box(NEON,v(seat,.003f,k*(h+.047f)),v(2*h+.142f,.012f,.064f),signal);
   r.box(NEON,v(seat+k*(h+.047f),.004f),v(.064f,.012f,2*h+.14f),signal);
   for(int j=0;j<33;j++){
     float x=-6.23f+j*.344f;
     r.box(MATTE,v(x,.009f,2.231f*k),v(j%4?.019f:.041f,.018f,j%4?.117f:.222f),j%4?ink:red);
   }
 }
 r.box(MATTE,v(seat,-.814f),v(1.91f,.274f,1.91f),green);
 r.box(PAINT,v(-.46f,-1.113f),v(11.69f,.217f,5.09f),cobalt,.034f);
 for(int k:{-1,1}){
   for(int i=0;i<7;i++){
     float x=-5.98f+1.74f*i;
     r.rod(GRAPHITE,v(x,-.48f,2.17f*k),v(x,-1.412f,2.17f*k),.088f,ink);
     r.cyl(PAINT,v(x,-.69f,2.17f*k),v(x,-.911f,2.17f*k),.175f,mustard);
   }
 }
}
void machine(Rig r,float f,V center,float angle){
 // Rear carriage withdraws before the ram makes contact.
 float fork=s(65,74,f);
 V axis=v(mix(center.x,-3.781f,s(66,104,f)),mix(center.y,2.71f,s(66,105,f)),0);
 V wrist=axis-Z*(.408f+1.84f*fork);
 V back=v(axis.x,axis.y,-2.923f);
 r.cyl(PLATE,back,wrist,.073f,rgb(0xd4dfe0),20);
 r.cyl(PAINT,back,mix(back,wrist,.42f),.178f,ink,24);
 r.cyl(PAINT,wrist-Z*.251f,wrist,.224f,mustard,28);
 r.box(PAINT,back,v(.651f,.71f,.564f),red,.072f);
 r.cyl(GRAPHITE,back+Z*.176f,back+Z*.376f,.263f,ink,32);
 r.cyl(BRASS,back+Z*.378f,back+Z*.482f,.246f,mustard,6);
 for(float sign:{-1.f,1.f})r.bolt(back+v(sign*.217f,.251f,.285f),.045f,ivory);
 for(int k=0;k<11;k++){
    float l=(k+.5f)/11.f;
    V p=mix(back,wrist,l);
    if(p.z>back.z+.481f)r.rod(STEEL,p-Z*.022f,p+Z*.021f,l<.42f?.184f:.081f,rgb(0xb6c2d1),18);
 }

 for(int k:{-1,1}){
   V b=v(axis.x+k*.221f,-.548f,-2.923f);
   r.rod(PLATE,b,b+Y*(axis.y+.342f),.091f,rgb(0xdeece5));
   r.rod(PAINT,b,b+Y*(.236f+axis.y*.521f),.135f,cobalt);
 }
 r.box(GRAPHITE,v(axis.x,-.44f,-2.91f),v(1,.433f,.81f),ink,.067f);
 r.box(PAINT,v(-3.432f,-.771f,-2.92f),v(7.54f,.38f,.723f),mustard,.026f);
 float ram=mix(-6.461f,center.x-R-.021f,s(30,66,f))-6.545f*s(114,129,f);
 V c=v(ram,.704f,0);
 r.cyl(PLATE,c-X*8,c-X*.214f,.121f,rgb(0xc3d4dc),24);
 r.cyl(PAINT,c-X*.338f,c-X*.016f,.313f,ink,30,-1,true,.021f);
 r.cyl(PAINT,c-X*.183f,c-X*.093f,.318f,mustard,30);
 r.cyl(PAINT,c-X*.082f,c,.254f,red,30);
}
void hall(Rig g){
 g.d.grid(WALL,15,11,[&](float u,float t){
   V p=v(u*37-18.5f,-1.39f,t*16-10);
   return Vertex{p,rgb(0x132a5c),p,Y};
 });
 for(int i=0;i<14;i++){
   V p=v(-10.51f,-.769f,-6.58f+1.72f*i);
   g.box(WALL,p,v(1.24f,4.616f,1.54f),rgb(0x182c43));
   g.box(WALL,p+Y*2.711f,v(1.24f,.814f,1.54f),i%3?green:mustard);
 }
 g.box(WALL,v(0,3,-8),v(52,16,.334f),rgb(0x172c51));
 for(int i=-9;i<=9;i++){
   float x=i*1.977f;
   g.box(WALL,v(x,1.94f,-6),v(1.871f,6.93f,.217f),i%2?rgb(0x263866):rgb(0x214574));
   g.rod(WALL,v(x-.324f,-1,-5.76f),v(x-.324f,6,-5.76f),.159f,i%2?green:cobalt);
   g.rod(LIGHT,v(x-.324f,1.85f,-5.76f),v(x-.324f,2.411f,-5.76f),.172f,i%2?mustard:gum);
   g.box(LIGHT,v(x+.347f,3.1f,-5.487f),v(.619f,1.227f,.13f),i%3?rgb(0x4c9ba5):rgb(0xc98b3c));
   g.rod(WALL,v(x-.927f,-.421f,-4.884f),v(x+.911f,-.421f,-4.884f),.081f,ink);
 }
 for(int j=-1;j<=1;j+=2){
    for(int i=0;i<4;i++){
      V p=v(float(j)*(4.883f+1.023f*i),-.583f,-3.96f);
      g.rod(PLATE,p-X*.498f,p+X*.501f,.144f,ink,16);
      g.rod(PAINT,p-X*.192f,p+X*.189f,.641f,i%2?red:mustard,20);
      g.sweep(MATTE,p+X*.203f,Y,Z,.519f,.038f,ivory);
    }
 }
 for(int i=-4;i<=4;i++){
    float x=i*1.787f;
    g.box(WALL,v(x,-1.373f,-.732f),v(.046f,.117f,8),green);
    g.box(WALL,v(0,-1.371f,-1.57f+i*1.416f),v(17,.111f,.037f),green);
 }
}
}
void workshop(Stage& d){
 using namespace sorter;
 float f=d.frame;
 float enter=s(0,27,f),spin=s(18,45,f),lower=s(52,68,f),through=.35637f*s(69,86,f)+.64363f*s(89,114,f),seatdrop=inc(116,129,f);
 float cx=mix(-3.539f,-2.221f,enter)+through*(seat+2.221f);
 float cy=2.65f-1.811f*lower-.682f*sq(seatdrop)+.079f*spring(f-129,.193f,.737f);
 float angle=pi*.5f*(1-spin)+.021f*spring(f-45,.252f,.664f);
 V center=v(cx,cy,0);
 wedge.pose(center,angle);
 d.method=screen;
 // Cross the gate ahead of the peg. Approach the exit almost normally to show the clearance in projection.
 float orbit=s(39,81,f),exit=s(93,137,f);
 V target=v(-1.967f+.663f*enter+1.391f*orbit+1.722f*s(86,114,f),1.569f-.448f*lower-.238f*through-.393f*seatdrop,.087f);
 float az=-.787f+1.944f*orbit-.547f*exit;
 float distance=10.92f+.83f*orbit-.882f*exit;
 V eye=target+v(sinf(az)*distance,6.37f-3.221f*orbit+5.381f*exit,cosf(az)*distance);
 float width=10.121f-.941f*enter-2.12f*lower-1.84f*orbit+.852f*exit;
 d.view(eye,target,width,center,18.182f,-.025f+.051f*orbit-.026f*exit);
 d.keep=1.38f;d.sun(v(-.41f,.869f,.621f),target,12);
 d.sky=rgb(0xcce1ff);d.ground=rgb(0xf8a073);d.fogColour=rgb(0x39568a);
 d.key={1.081f,.891f,.797f};d.ambient=.403f;d.fill=.167f;d.edge={.501f,.417f,.72f};
 d.grain=1.432f;d.fogStart=2.32f;d.fogEnd=9;d.fogAmount=.36f;
 d.bloom=.056f;d.vignette=.54f;d.softness=.041f;d.exposure=.979f;d.aoStrength=1.062f;
 Rig g{d};
 hall(g);receptor(g,f);gauge(g);prism(g.at(center,wedge.rot),f);machine(g,f,center,angle);
}
