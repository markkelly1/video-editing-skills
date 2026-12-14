#include "relief.hpp"
// Red Beds. All distances are in metres.
struct Canyon:Study{
 struct Mask {
  int w,h;
  vector<float> a;
  Mask(int w,int h):w(w),h(h),a(w*h){}
  float& operator()(int i,int j){return a[i+w*j];}
  float get(float x,float y)const{
   x=clip(x,0,w-1.001f);y=clip(y,0,h-1.001f);
   int i=x,j=y;
   const auto *p=&a[i+w*j];
   return mix(mix(p[0],p[1],x-i),mix(p[w],p[w+1],x-i),y-j);
  }
 };
 V sun=unit(V(.28f,.421f,1));
 V slope=sun/sun.y;
 Relief land;
 Mask screen,cast;
 float mean=0;
 static float bend(float z){
  return 61*sin((z-224)*.0205f)+10*sin(.047f*z+1.3f)+9*sin(.012f*z);
 }
 static float shelf(float v,float w){
  return .28f*v+.31f*ss(10,16,v)+.41f*ss(16,29,v)*w;
 }
 float rock(float x,float z){
  float k=bend(z);
  float delta=abs(x-k)-13.7f+1.02f*noise(x*.129f,z*.13f)+3.41f*noise(x*.035f,z*.039f);
  if(delta<=-1)return 0;
  float edge=fbm(x*.031f,z*.028f,5);
  float grain=fbm(x*.141f,z*.161f,3);
  float rake=fbm(x*.0087f,z*.0109f,4);
  float hoodoo=abs(fbm(x*.0209f+14,z*.0156f,3));
  float opening=bell(x-89,39)*window(298,324,407,452,z);
  float radius=delta+edge*4.1f+5.8f*rake+grain*1.45f+hoodoo*4;
  float bottom=up(.316f*delta+.311f*edge+.067f*grain);
  float terrace=ss(14,18,radius)*4.37f+ss(21,32,radius)*3.47f;
  float plate=(11+7*noise(x*.023f,z*.022f))*ss(31,33,radius+2*rake);
  float ridge=up(13.41f+39*rake)*ss(54,61,radius);
  float cliff=ss(79,88,radius+13*rake)*(10+14*hoodoo)+ss(109,116,radius)*(20+5.4f*rake);
  float level=28*(1+.5f*noise(x*.018f+23,z*.012f)) * ss(110,230,radius);
  float bare=(min(bottom,21.f)+(terrace+plate+ridge+cliff+level)*(1-.91f*opening))*(.37f+.41f*ss(393,641,z));
  float pedestal=0;
  auto tower=[&](float px,float pz,float rx,float rz,float h){
   if(abs(x-px)>rx*2||abs(z-pz)>rz*2)return;
   float d=sqrt(sq((x-px)/rx)+sq((z-pz)/rz));
   float flute=noise(x*.229f+edge,z*.229f);
   float r=d-.144f*edge+.073f*grain+.049f*flute+.095f*rake+.053f*sin((x-px)*.46f+.72f*grain);
   float breakage=.177f+.151f*noise(px,pz);
   float rock=h*((.37f-breakage*.65f)*ss(1.98f,.51f,r)+breakage*ss(1.04f,.88f,r)+(.54f-.35f*breakage)*ss(.85f,.61f,r)+.09f*ss(.64f,.46f,r));
   rock+=ss(.93f,.54f,r)*h*(.017f*grain+.073f*edge);
   pedestal=max(pedestal,rock);
  };
  tower(-118,293,35,39,68);
  tower(-121,309,19,28,88);
  tower(-94,335,9.8f,14,49);
  tower(-56,325,8.7f,16,57);
  tower(182,304,35,26,89);
  tower(145,344,15,27,67);
  tower(41,462,23,29,82);
  tower(60,460,14,17,96);
  tower(-11,519,19,16,68);
  tower(-147,559,36,41,87);
  tower(-318,716,72,68,142);
  tower(379,735,51,87,169);
  tower(-102,186,17,27,55);
  tower(146,189,24,34,61);
  float height=smoother(bare,pedestal,1.01f);
  float distance=ss(473,1017,z);
  float back=distance*(22+22*rake+9*edge+19*hoodoo);
  float bed=height+back;
  // A few harder beds retain sharp terraces cut across the crags.
  float band=bed+.013f*z+.034f*x+noise(x*.007f,z*.019f)*1.74f;
  bed+=.42f*sin(band*.291f)+.47f*sin(band*1.03f)+grain*.91f;
  return up(bed*ss(-.98f,2.12f,delta));
 }
 V colour(V p,V n,V n2,float shade,float curvature,float cell){
  float k=p.y*1.63f+p.x*.042f+p.z*.022f+1.12f*noise(.008f*p.x,.012f*p.z);
  float grit=noise(.64f*p.x,.57f*p.z);
  float band=ss(.14f,.32f,sin(k*.477f)+.63f*sin(k*.74f)+.17f*sin(k*1.916f));
  float salt=.591f+.196f*band+.039f*sin(k*3.66f)+.36f*noise(.08f*p.x,.07f*p.z)+.15f*grit;
  float open=ss(3.6f,-1.7f,curvature);
  float occl=.23f+.431f*open+.373f*sat(n2.y)+.27f*sat(-.67f*n2.x+.59f*n2.y+.27f*n2.z);
  float light=up(.71f*dot(sun,n)+.29f*dot(sun,n2));
  light*=ss(.29f*cell+.17f,.012f,shade);
  return {salt*occl,light*salt,ss(.13f,.94f,n.y)};
 }
 Canyon(int w,int h):Study(w,h),
   land(2112,1648,89,1958,1.83f,sun),screen(496,526),cast(572,496){
  land.build([&](float x,float z){return rock(x,z);});
  land.shade([&](V p,V n,V n2,float shade,float curve,float cell){return colour(p,n,n2,shade,curve,cell);});
  for(int j=0;j<cast.h;j++){
   float z=92+2*j;
   float row=logf(z/land.nearz)/logf(land.farz/land.nearz)*(land.nz-1);
   int k=int(row);
   for(int i=0;i<cast.w;i++){
    float x=(i-cast.w*.5f)*2;
    cast(i,j)=mix(land.get(x,k).occl,land.get(x,k+1).occl,row-k);
   }
  }
 }
 // Project a perforated sliding ceiling into the y=0 plane. Each ground
 // coordinate maps to an entire line parallel to the solar centre.
 void clouds(float t){
  Mask base(screen.w,screen.h);float sum=0;
  for(int j=0;j<base.h;j++)for(int i=0;i<base.w;i++){
   float x=(i-.5f*base.w)*1.3f,z=j*1.4f-64;
   x-=t*47;z+=t*32;
   float n=fbm(x*.042f,z*.0357f,4,.53f);
   float m=fbm(x*.099f+13,z*.113f+2,3,.61f);
   float a=max({1-sq((x+91)/23)-sq((z-301)/47),1-sq((x-3)/19)-sq((z-417)/51),1-sq((x-123)/26)-sq((z-327)/42)});
   float bridge=ss(.239f,.796f,t);
   float r=bridge*(2.168f-.486f*ss(.861f,1.09f,t))-1.067f;
   float b=r-sq((x-6)/175)-sq((z-340-.093f*x)/78);
   float tongue=r-sq((x-19)/72)-sq((z-303)/47);
   float field=smoother(smoother(a,b,.303f),tongue,.251f);
   float wind=noise(.129f*x-.049f*z,.036f*z-2*t);
   float windows=ss(-.181f,.17f,field+.51f*n+.396f*m+.311f*wind);
   float split=ss(-.44f,.453f,.65f*wind+.378f*noise(.371f*x,.046f*z-2*t)+.28f*m);
   float aperture=windows*(.411f+.589f*split);
   base(i,j)=aperture;
   sum+=aperture;
  }
  mean=sum/base.a.size();
  if(control){std::fill(screen.a.begin(),screen.a.end(),mean);return;}
  // Seven taps over a finite disc projected into an ellipse at cloud height.
  for(int j=0;j<base.h;j++)for(int i=0;i<base.w;i++){
   float a=base(i,j);
   for(int k=0;k<6;k++){
    float dx=1.81f*cos(k*TAU/6),dz=4.21f*sin(k*TAU/6);
    a+=base.get(i+dx+.28f*dz,j+dz);
   }
   screen(i,j)=a/7;
  }
 }
 float aperture(V p)const{
  V z=p-slope*p.y;
  return screen.get(z.x/1.3f+screen.w*.5f,(z.z+64)/1.4f);
 }
 float occlusion(V p)const{
  return ss(-1.047f,.96f,p.y-cast.get(p.x*.5f+.5f*cast.w,(p.z-92)*.5f));
 }
 // Cumulative optical depth along each view ray. Interpolate to exact
 // first-hit depth to keep foreground silhouettes clean.
 static constexpr int fx=227,fy=132,fz=133;
 static constexpr float front=46,step=6.21f;
 vector<Mask> beam;
 void dust(const Relief::View& view,float t){
  if(beam.empty())for(int k=0;k<fz;k++)beam.emplace_back(fx,fy);
  for(int k=1;k<fz;k++){
   float dist=front+step*(k-.5f);
   float weight=step*.0109f*expf(-.00217f*dist);
   for(int j=0;j<fy;j++){
    float v=(view.cy-(j*1.f/(fy-1))*H)/view.f;
    float y=view.pos.y+v*dist;
    float layer=ss(-2,6,y)*ss(350,281,y);
    for(int i=0;i<fx;i++){
     float u=((i*1.f/(fx-1))*W-view.cx)/view.f;
     V p=view.pos+V(u,v,1)*dist;
     float a=aperture(p);
     float lit=0;
     if(a>.0001f&&layer>.0001f){
      float cloud=1+.334f*noise(.039f*p.x-.022f*p.z-t*1.8f,p.y*.101f+.032f*p.z);
      lit=a*occlusion(p)*weight*layer*cloud;
     }
     beam[k](i,j)=beam[k-1](i,j)+lit;
    }
   }
  }
 }
 float shaft(float x,float y,float d){
  x*=(fx-1.f)/W;y*=(fy-1.f)/H;
  float f=clip((d-front)/step,0,fz-1.001f);
  int k=int(f);
  return mix(beam[k].get(x,y),beam[k+1].get(x,y),f-k);
 }
 V tone(V p,V props,V ray,float t){
  float direct=aperture(p);
  if(p.y<.0001f){
   float ripple=noise(.87f*p.x-4*t,3.91f*p.z+11*t)+.643f*noise(1.127f*p.x,8.27f*p.z+18*t);
   float streak=fbm(p.x*.146f,p.z*1.21f+4.1f*t,3);
   V normal=unit(V(.019f*ripple,1,.044f*ripple+.023f*streak));
   float d=up(dot(reflect(unit(ray),normal),sun));
   float glitter=powf(d,1240)+.129f*powf(d,121);
   float glare=direct*occlusion(p+Y*.61f);
   return V(.031,.089,.172)*(.83f+.253f*ripple)+V(1,.741,.356)*glare*(.19f+26*glitter);
  }
  float terrace=sin(p.y*2.19f+p.z*.032f+p.x*.05f)+.28f*noise(p.x*1.59f,p.z*1.87f);
  float crag=fbm3(p*V(.44f,.12f,.44f),3);
  float detail=.891f+.16f*ss(-1,.4f,terrace)+.364f*crag;
  V amber=mix(V(.91,.197,.051),V(1,.431,.103),props.z*.681f);
  V dusk=V(.094,.018,.011)*props.x*detail+V(.006,.008,.021)*props.z;
  V sunlit=amber*props.y*direct*(6.97f*detail)+V(.21,.091,.037)*direct*props.x;
  return dusk+sunlit;
 }
 void draw(int frame)override{
  float t=frame/143.f;
  Relief::View eye{{13-38*t,107+9*t,6+32*t},.5f*W,.181f*H,.76f*W};
  clouds(t);
  dust(eye,t);
  Frame film(W,H);
  auto emit=[&](int x,int y,float d,V props,float height){
   V ray((x-eye.cx)/eye.f,(eye.cy-y)/eye.f,1);
   V p=eye.pos+ray*d;
   float light=shaft(x,y,d);
   V fog=mix(V(.065,.059,.117),V(.367,.152,.078),ss(.46f,.076f,abs(ray.x-.27f))*.416f);
   float forward=.131f+.79f*powf(up(dot(unit(ray),sun)),5.7f);
   V air=V(1,.478,.152)*light*(1.03f+1.44f*forward);
   if(d<1900){
    float transmission=expf(-.00082f*d-.00000231f*d*d);
    film(x,y)=mix(fog,tone(p,props,ray,t),transmission)+air;
   }
   else{
    float n=fbm(ray.x*13-2.1f*t,ray.y*53,5);
    V sky=mix(fog,V(.053,.052,.117),ss(-.062,.152,ray.y+.024f*n));
    sky+=V(.36,.179,.061)*(.93f+.55f*n)*forward*.643f;
    film(x,y)=sky+air;
   }
  };
  land.plot(W,H,eye,emit);
  for(int i=0;i<W;i++){
   for(int j=0;j<H&&norm2(film(i,j))<.000001f;j++)emit(i,j,2050,0,0);
  }
  print(film,.112f,.52f,1.179f,.011,6);
 }
};
