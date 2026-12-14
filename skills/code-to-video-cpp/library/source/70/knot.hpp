#pragma once
namespace Knot {
enum{SATIN=1010,FLOOR,JACQUARD,ROSE,STOCK,FOIL,VELVET,SHINE};
const V inkblack=rgb(0x110b21),blue=rgb(0x162138),night=rgb(0x0b0a14),gold=rgb(0xf6b04c),coral=rgb(0xf0595d),pink=rgb(0xffb5ad),cream=rgb(0xffebc0),wheat=rgb(0xffbc68);
struct Pull{float span,bow,shake,roll;};
Pull clock(float f){
 float rise=smooth5(15,78,f),r=smooth5(95,152,f),beat=pos(f-71);
 float pop=s(56,71,f)*cosf(.338f*beat)*expf(-.091f*beat);
 return {.614f+1.965f*rise+.137f*pop-.669f*r,smooth5(18,78,f),pop,.024f*sinf(.111f*f)+.084f*pop};
}
Pull pull;
V surface(Stage&d,int m,V p,V n,V e,V c,V uv,int x,int y,float z){
 if(m==FLOOR){
   float a0=gauss((abs(p.x)-pull.span)/.552f)*gauss((p.z+.056f)/.626f);
   float a1=gauss((p.x+.12f)/.874f)*gauss(p.z/.377f);
   float zlight=s(3.821f,-4.113f,p.z);
   c=mix(rgb(0xffa8a1),rgb(0xffc2bd),zlight);
   c=c*(1-.16f*s(1.72f,4.5f,abs(p.x))-.116f*s(0,3,p.y));
   float light=d.shade(p,n);
   return c*((.791f+.209f*light)*(1-.427f*a0-.151f*a1*pull.bow)*(.831f+.169f*d.ao(x,y,n,z)));
 }
 if(m==SATIN||m==VELVET){
   float weave=.074f*cosf(uv.y*136.f)+.048f*noise2(uv.x*67,uv.y*11);
   float sh=d.shade(p,n),a=d.ao(x,y,n,z);
   float edge=pow4(1-dot(n,e)),fold=pow16(sat(dot(n,norm(e+d.lamp))));
   V r=reflect(-e,n);
   float hit=s(.897f,.997f,dot(r,norm(V{-.513f,.411f,.752f})));
   float sheen=pow4(sat(1-1.113f*abs(r.y-.22f)));
   V out=c*(.75f+.27f*dot(n,d.lamp)) +V{48,41,57}*(.31f+.43f*sheen+.451f*fold)+V{69,61,52}*(.46f*edge+.381f*hit+.127f*sat(r.x));
   out=out*((.65f+.35f*sh)*(.752f+.248f*a)*(1+weave));
   if(m==SATIN&&!control){
    float hem=ink(abs(abs(uv.y)-.882f)-.036f,.021f)*s(.741f,.939f,abs(uv.y));
    out=mix(out,cream*(.73f+.27f*sat(dot(n,d.lamp))),hem*.712f);
   }
   return out;
 }
 if(m==STOCK){
   float x=uv.x,v=uv.y;
   float a=(x+v)*6,b=(x-v)*6;
   float weave=ink(.464f-abs(frac(a)-.5f),.029f)+ink(.464f-abs(frac(b)-.5f),.029f);
   c=c*(.96f+.043f*noise(uv*175)+weave*.063f);
   float stud=ink(disk((frac(a)-.5f),(frac(b)-.5f),.079f),.017f);
   c=mix(c,gold,stud);
 }
 if(m==FOIL)return d.base(GOLD,p,n,e,c,uv,x,y,z)+gold*.171f;
 return d.base(m,p,n,e,c,uv,x,y,z);
}
struct End{V a;M r;};
End carton(Stage&d,float k){
 float f=d.frame;
 float cant=k*(pull.roll-.053f*gauss((f-36)/13));
 float angle=.163f*k+.116f*pull.shake*k;
 Local box{d,{k*pull.span,.514f*abs(sinf(cant)),-.19f},rz(cant)*ry(angle)};
 V col=k>0?cream:coral;
 box.box({0,.693f,0},{1.031f,1.365f,.992f},col,.038f,STOCK);
 box.box({0,1.391f,0},{1.094f,.262f,1.056f},col,.031f,STOCK);
 box.box({0,1.279f,0},{1.098f,.035f,1.061f},gold,.013f,FOIL);
 box.box({0,.061f,0},{1.041f,.038f,.998f},gold,.01f,FOIL);
 box.box({0,.799f,0},{1.044f,.161f,1.011f},night,.026f,VELVET);
 box.box({0,.793f,0},{.194f,1.509f,1.081f},inkblack,.022f,VELVET);
 box.box({0,1.517f,0},{1.062f,.037f,.164f},night,.011f,VELVET);
 for(float s:{-1.f,1.f}){
  box.box({0,.799f+s*.061f,.514f},{1.012f,.011f,.01f},gold,.003f,FOIL);
  box.box({s*.076f,.779f,.547f},{.009f,1.468f,.011f},gold,.003f,FOIL);
 }
 // A pressed foil camellia catches the two ribbon crossings.
 Local badge=box.child({0,.792f,.547f});
 for(int i=0;i<10;i++){
   float a=tau*i/10;
   badge.ell(xy(a)*.107f,{.082f,.043f,.019f},gold,FOIL,rz(a)*ry(-.4f));
 }
 badge.ell(Z*.036f,gray(.073f),k<0?cream:coral,GLAZE);
 V pin={-.292f*k,1.556f,.018f};
 box.rod(pin-Y*.071f,pin+Y*.031f,.051f,gold,FOIL,19);
 box.ell(pin+Y*.036f,{.083f,.047f,.084f},gold,FOIL);
 return {box.at(pin),box.b};
}
vector<V> target(V A,V B){
 return {A,{-1.664f,1.464f,-.26f},{-1.524f,.708f,-.271f},{-1.184f,.224f,-.272f},{-.521f,.164f,-.349f},
 {.154f,.189f,-.383f},{.597f,.602f,-.454f},{.905f,1.273f,-.465f},{1.091f,1.576f,-.251f},{1.133f,1.541f,.008f},
 {.901f,1.372f,.025f},{.695f,.815f,.017f},{.438f,.445f,-.002f},{.063f,.234f,-.047f},{-.519f,.211f,-.091f},
 {-.927f,.459f,-.075f},{-1.071f,.895f,-.066f},{-.944f,1.276f,-.079f},{-.536f,1.571f,-.071f},
 {.114f,1.899f,-.046f},{.407f,2.278f,.078f},{.365f,2.687f,.083f},{.111f,2.922f,.047f},
 {-.298f,2.922f,.016f},{-.596f,2.662f,.017f},{-.615f,2.278f,.115f},{-.375f,1.878f,.235f},
 {.154f,1.342f,.347f},{.587f,.815f,.357f},{.986f,.371f,.315f},{1.468f,.282f,.166f},
 {1.612f,.794f,.056f},{1.83f,1.482f,.041f},B};
}
vector<V> slack(V A,V B){
 return {A,{-.467f,1.759f,.305f},{-.682f,1.489f,.731f},{-1.094f,1.051f,.823f},{-1.332f,.592f,.794f},
 {-1.617f,.648f,.577f},{-1.666f,1.116f,.458f},{-1.312f,1.678f,.171f},{-.571f,1.913f,-.311f},{-.109f,1.834f,-.04f},
 {.401f,1.864f,.133f},{.84f,2.14f,.391f},{1.289f,2.561f,.287f},{1.532f,2.791f,-.102f},{1.339f,2.974f,-.494f},
 {.848f,2.868f,-.592f},{.399f,2.396f,-.387f},{.124f,1.999f,-.316f},{-.116f,1.842f,-.204f},
 {-.693f,1.825f,.172f},{-1.316f,2.008f,.428f},{-1.597f,2.397f,.298f},{-1.543f,2.847f,-.072f},
 {-1.027f,2.874f,-.264f},{-.506f,2.556f,-.327f},{-.138f,2.118f,-.117f},{.021f,1.834f,.146f},
 {.653f,1.721f,.569f},{1.039f,1.187f,.709f},{1.437f,.69f,.776f},{1.677f,.761f,.518f},
 {1.527f,1.439f,.429f},{.771f,1.731f,.306f},B};
}
struct Layout{vector<V> axis;float length;};
Layout shape(const vector<V>&pts,float amplitude,int count){
 vector<V> v;v.reserve(count+1);
 float f=0;
 for(int i=0;i<=count;i++){
   float u=float(i)/count;V p=through(pts,u);
   p.z+=amplitude*sinf(tau*4*u)*s(0,.066f,u)*s(1,.936f,u);
   float edge=abs(p.x)-pull.span;
   // Route the free tails up and over each lid before they can drop.
   float dist=min(u,1-u);
   float gate=s(.82f,.553f,abs(edge))*s(.291f,.178f,dist)*s(.869f,.604f,pull.bow);
   float side=s(1.773f,1.441f,p.y);
   p.z+=(sqrtf(.011f+sq(.633f-p.z))+.633f-p.z)*.5f*gate*side;
   float exit=s(.056f,.014f,dist);
   p.y+=.093f*exit*s(.0f,.013f,dist);
   float roof=s(.76f,.414f,abs(edge))*s(.823f,.554f,abs(p.z+.19f));
   p.y+=pos(1.636f-p.y)*roof;
   if(i)f+=len(p-v.back());
   v.push_back(p);
 }
 return {v,f};
}
void bow(Stage&d,V start,V stop){
 auto a=slack(start,stop),b=target(start,stop);
 float w=pull.bow,f=d.frame;
 float wave=gauss((f-54.f)/14.f);
 for(int i=1;i+1<b.size();i++){
   V p=mix(a[i],b[i],w);
   float u=float(i)/(b.size()-1);
   float shy=s(96,149,f);p.x*=1-.278f*shy;
   p.y+=wave*.11f*sin(3*tau*u-f*.136f)+.096f*pull.shake*sin(tau*u);
   p.x+=.046f*pull.shake*cosf(3*tau*u);
   b[i]=p;
 }
 // Store excess length in four depth undulations. Solve on the actual curve.
 float lo=0,hi=2.13f;
 constexpr float stock=19.887f;
 for(int j=0;j<11;j++){
   float mid=(lo+hi)*.5f;
   if(shape(b,mid,471).length<stock)lo=mid;else hi=mid;
 }
 auto ribbon=shape(b,(lo+hi)*.5f,471);
 auto&p=ribbon.axis;
 if(std::getenv("KNOT_AUDIT"))fprintf(stderr,"f %.0f flat %.3f final %.3f amplitude %.4f\n",f,shape(b,0,471).length,ribbon.length,lo);
 vector<V> axis,flat;
 vector<float> total;
 float lenSoFar=0;
 V last=Y;
 for(int i=0;i<p.size();i++){
   float u=float(i)/(p.size()-1);
   V t=norm(p[min(i+1,int(p.size())-1)]-p[max(i-1,0)]);
   if(i)lenSoFar+=len(p[i]-p[i-1]);
   float yaw=.827f*sinf(tau*u*5+.41f)+.517f*cosf(17*u)+.073f*sinf(f*.119f)*pull.shake;
   // Keep the calligraphic downstroke broad and let the return turn edge on.
   float key=u*33;
   yaw=mix(yaw,1.246f,w*pulse(2,4,7.8f,9.51f,key));
   yaw=mix(yaw,1.17f,w*pulse(9,10.5f,11.3f,12.33f,key));
   yaw=mix(yaw,.02f,w*pulse(14,15,16.68f,17.7f,key));
   yaw=mix(yaw,-.094f,w*pulse(23,24,29.3f,30.2f,key));
   V tangent=norm(cross(Z,t));
   if(dot(tangent,last)<0)tangent=-tangent;
   last=tangent;
   V uvec=turn(tangent,t,yaw);
   axis.push_back(uvec);flat.push_back(cross(t,uvec));total.push_back(lenSoFar);
 }
 if(control){
   d.tube(VELVET,int(p.size())-1,14,[&](float t){return p[int(t*(p.size()-1)+.5f)];},night,.057f);
   return;
 }
 d.grid(SATIN,p.size()-1,18,[&](float u,float v){
   int i=int(u*(p.size()-1)+.5f);
   float a=v*tau;
   float across=signpow(cosf(a),.61f)*(.24f+.76f*s(0,.031f,min(u,1-u)));
   V q=p[i]+axis[i]*(.166f*across)+flat[i]*(.013f*sinf(a)+.022f*sq(across));
   return Vertex{q,night,{total[i],across,0}};
 },false,true);
}
void set(Stage&d){
 pull=clock(d.frame);float t=smooth5(-8,73,d.frame),ret=s(93,143,d.frame);
 V aim={0,1.525f,.036f};
 d.view(mix(V{1.48f,3.019f,7.886f},V{.014f,1.898f,8.535f},t)+V{-.81f,.631f,-.13f}*ret,aim,6.105f+1.019f*t-.838f*ret,aim,17.6f,-.047f*(1-t));
 d.sun({-.67f,1,.718f},{0,1.26f,0},12.4f);
 d.sky=rgb(0xffefde);d.ground=rgb(0xfb9282);d.key={1.14f,.852f,.762f};d.fill=.21f;d.ambient=.318f;
 d.edge={.65f,.443f,.261f};d.exposure=.983f;d.fogAmount=.158f;d.softness=.034f;d.keep=1.034f;d.bloom=.045f;d.vignette=.461f;d.grain=1.693f;
 d.grid(FLOOR,8,32,[&](float u,float v){
  V p={(u-.5f)*24,0,v*13-5};
  if(v<.17f){float t=(.17f-v)/.17f;p.z=-2.79f-1.737f*sinf(t*1.571f);p.y=6.892f*sq(t);}
  return Vertex{p,pink,p};
 });
 End a=carton(d,-1),b=carton(d,1);
 bow(d,a.a,b.a);
}
}
