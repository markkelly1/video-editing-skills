#include "resort.hpp"
#include "gate.hpp"
void sand(Stage& S,float t){
 float centre=east(t);
 S.grid(SET,135,168,[&](float u,float v){
  float z=3.17f-47.3f*powf(v,3.11f),x=centre+(u-.5f)*(12.31f+max(0.f,-z)*1.81f);
  float q=swash(x,t)-z;
  float wave=swell(x,z,t)+s(.67f,2.6f,q)*(.14f*noise2(x*.331f,z*.798f-t*.46f)+.066f*noise2(1.4f*x,5.1f*z-t));
  return Vertex{{x,wave,z},cream,{x,q,z}};
 });
}
void Stage::compose(float t){
 float follow=s(-.66f,1.16f,t);
 float pan=east(max(0.f,t-.226f))+.84f*(1-follow)+.227f*follow-.531f*s(3.72f,5.89f,t);
 float travel=s(1.68f,5.87f,t);
 float bump=.028f*sinf(t*6.513f)+.018f*sinf(t*13.4f);
 float rise=.173f*pose(max(0.f,t-.14f)).centre.y;
 V aim={pan+.076f*sinf(t*4.1f),.839f+rise-.296f*travel+bump,0};
 V eye={pan-.571f+.773f*sinf(t*.981f),.812f+.108f*sinf(1.61f*t)+.014f*sinf(7.51f*t),4.148f-.806f*travel};
 view(eye,aim,5.296f-1.04f*travel,pose(t).centre,2.97f,.013f*sinf(4.38f*t)+.042f*cosf(1.729f*t));
 // The gate never lands in exactly the same place twice.
 cam.eye+=cam.axes.x*(.0033f*bipolar(unsigned(frame)+98))+cam.axes.y*(.0028f*bipolar(unsigned(frame)+147));
 sun({-.56f,.92f,.67f},{pan,0,0},8.41f);
 keep=.43f;softness=.042f;
 resort(*this,t);beachBall(*this,t);sand(*this,t);
}
V Stage::background(float x,float y){
 V d=sight(x,y);
 float q=max(.011f,d.y);
 float a=d.x/q,b=d.z/q;
 float cover=s(.087f,.227f,octave({a*1.34f+time*.054f,b*.862f,.18f},5));
 float cloud=cover*s(.038f,.169f,d.y);
 V blue=mix(V{.421f,.688f,.836f},V{.035f,.374f,.814f},s(.02f,.42f,d.y));
 V white=mix(V{.846f,.834f,.782f},V{1.581f,1.421f,1.13f},s(.15f,.428f,q));
 if(d.y<-.011f)return V{.064f,.236f,.307f};
 return mix(blue,white,cloud);
}
V Stage::material(int m,V p,V n,V eye,V c,V uv,int x,int y,float z){
 if(dot(n,eye)<0)n=-n;
 V reflected=reflect(-eye,n);
 float nl=sat(dot(n,lamp)),ndv=sat(dot(eye,n));
 float h=shade(p,n);
 V direct={1.37f,1.266f,.978f},sky={.212f,.293f,.443f};
 float mist=s(3.6f,47.f,z);
 V a;
 if(m==SET){
  float q=uv.y;
  float dry=s(-.4f,-1.53f,q);
  float grain=noise({p.x*94,p.z*85,0});
  float field=octave(p*8,3);
  V sand=mix(V{.541f,.313f,.173f},V{.808f,.646f,.381f},dry);
  sand=sand*(.887f+.119f*grain+.186f*field);
  float waves=noise2(p.x*3.21f,p.z*21-time*1.91f);
  float wind=noise2(p.x*17.07f+time,p.z*16.14f-time*2.18f);
  V sea=mix(V{.049f,.387f,.385f},V{.021f,.175f,.294f},s(1,16,q));
  sea=sea*(1+.31f*waves+.23f*wind);
  float brine=waves*.073f+wind*.054f;
  float surf=s(-.041f,.052f,q+brine);
  float after=1-s(.019f,.141f,abs(q-.065f+brine));
  float lace=pow4(sat(wind*.61f+waves*.461f+.51f))*s(.83f,.09f,q)*surf;
  float cap=s(.54f,.818f,waves+.25f*wind)*s(.1f,2.49f,q);
  float foam=sat(after*.9f+lace+cap);
  V local=mix(mix(sand,sea,surf),cream*1.13f,foam);
  float spec=pow8(sat(dot(reflected,lamp)+.18f*waves));
  a=local*(sky*.72f+direct*(nl*h*.78f))+gray(spec*surf*1.84f*h);
  // Trace a return from the wet sand to the actual ball. The seams rotate
  // in the reflection at exactly the same rate as they do in direct view.
  V r=norm(reflect(-eye,Y)+V{.034f*waves,.021f*wind,0}*(.2f+surf));
  Flight b=pose(time);
  V origin=p-b.centre;float q0=dot(origin,r),D=q0*q0-(len2(origin)-radius*radius);
  if(q0<0&&D>0){
   V n0=norm(origin-r*(q0+sqrtf(D)));
   V v=b.spin.inv(n0);
   V dye=panel(frac(atan2f(v.z,v.x)/tau+1));
   float amount=(.57f-.38f*dry)*(1-foam*.89f)*s(.002f,.022f,D);
   a=mix(a,dye*(.311f+.47f*sat(dot(n0,lamp))),amount);
  }
  float contact=bell(len((p-b.centre)*V{1,0,1})/(radius*.87f))*s(.73f,.43f,b.centre.y);
  a=a*(1-.61f*contact);
  float splash=s(4.18f,4.73f,time)*surf;
  float rim=bell((len((p-b.centre)*V{1,0,1})-.164f-.039f*waves)/.021f);
  a+=cream*(.5f*rim*splash);
  if(z>26)mist=.38f*s(26,55,z);
 }else if(m==GLAZE||m==PAINT){
  float edge=pow4(1-ndv);
  float seam=m==GLAZE?1-.231f*bell(min(uv.x,1-uv.x)*49):1;
  float shine=pow16(sat(dot(reflected,lamp)));
  float bounce=.36f*max(0.f,-n.y);
  a=c*(sky*(.5f+.27f*n.y)+direct*(nl*h+.08f+bounce))*seam;
  if(m==GLAZE)a+=V{.461f,.595f,.682f}*edge*.581f+V{1,.97f,.91f}*(pow4(shine)*1.57f+shine*.22f);
 }else{
  a=c*(sky+direct*(.076f+nl*h));
  if(m==CLOTH)a+=c*.21f*abs(dot(n,lamp));
 }
 return mix(a,V{.45f,.704f,.872f},mist*.37f);
}
void Stage::run(int f){
 float continuous=(f+.5f)/24;
 float gate=(floorf(continuous*18)+.5f)/18;
 float t=mix(continuous,gate,.39f);
 // A soft projection of the small reversal gate. Retain part of the
 // characteristic uneven cadence while sampling a new pose for every frame.
 if(t<3.38f){
  expose(t-.0061f);auto prior=image;
  expose(t);auto central=image;
  expose(t+.0061f);
  for(int i=0;i<w*h;i++)image[i]=(prior[i]+central[i]*1.54f+image[i])/3.54f;
 }else expose(t);
 bloomFilm(.845f,{1,.860f,.620f},.117f,3.7f);
 bloomFilm(.964f,{1,.682f,.431f},.057f,13.7f);
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int i=y*w+x;
  float rad=sq(x/float(w)-.5f)+sq(y/float(h)-.5f);
  float vignet=1-.59f*rad-.31f*rad*rad;
  float flicker=1+.026f*bipolar(f+2841)+.014f*sinf(t*17);
  V q=image[i]*V{1.095f,1.026f,.93f}*(vignet*flicker);
  V colour=filmcurve(q,1.045f,.242f);
  colour=mix(gray(luminance(colour)),colour,1.146f);
  float density=1-abs(2*luminance(colour)-1);
  float grain=bipolar(f*HZ+i)+.88f*noise2(x*.561f+f*117,y*.56f);
  V dye={bipolar(f*HX+i),bipolar(f*HY+i),bipolar(f*HZ*7+i)};
  image[i]=V{.038f,.028f,.024f}+colour*.976f+dye*.015f+gray(grain*(.018f+.043f*density));
 }
 writeRGB(image);
}
