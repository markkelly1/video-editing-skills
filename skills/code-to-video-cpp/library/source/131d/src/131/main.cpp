// OPEN. A script sign on black-green glazed brick over a polished counter.
#include "glass.hpp"
constexpr float wallZ=-.215f,deskY=-.569f;
const V tomato{1.f,.022f,.016f},aqua{.015f,.72f,1.f};
struct Circuit{
 vector<Glass> parts;
 float f;
 static constexpr float radius=.0253f;
 Circuit(float f):f(f){}
 V sign(V a)const{return {a.x+.092f*(a.y-.35f),a.y+.039f*(a.x-1.84f),a.z};}
 void piece(V a,V b,float r,Kind k,V tint={},float drive=0){parts.emplace_back(a,b,r,k,tint,drive);}
 void post(V p,V tangent,bool terminal,V tint){
  V base{p.x,p.y,wallZ+.006f},axis{0,0,1};
  V v=unit(tangent),w=unit(cross(axis,v));
  piece(base,base+axis*.008f,.047f,blackout);
  piece(base+axis*.011f,base+axis*.019f,.035f,nickel);
  if(terminal){
   piece(base+axis*.013f,p-axis*.058f,.025f,blackout);
   piece(p-axis*.078f,p-axis*.049f,.0294f,brass);
   piece(p-axis*.047f,p-axis*.022f,.022f,porcelain,tint);
  }else{
   piece(base+axis*.03f,p-axis*.054f,.0095f,nickel,tint);
   piece(p-axis*.074f,p-axis*.046f,.019f,porcelain,tint);
   V prev{};
   for(int i=0;i<=12;i++){
    float a=-2.58f+i*(5.16f/12);
    V q=p+(w*sinf(a)-axis*cosf(a))*(radius+.0023f);
    if(i)piece(prev,q,.0039f,nickel,tint);
    prev=q;
   }
  }
 }
 void bend(vector<V> points,float on,float travel,V tint,int mounts){
  vector<V> line{sign(points[0])};
  for(int i=0;i+3<int(points.size());i+=3){
   V a=points[i],b=points[i+1],c=points[i+2],d=points[i+3];
   int n=max(9,int((len(b-a)+len(c-b)+len(d-c))/.023f));
   for(int j=1;j<=n;j++)line.push_back(sign(bez(a,b,c,d,j/(float)n)));
  }
  float distance=0;
  vector<float> arclength{0};
  for(int i=1;i<int(line.size());i++){
   distance+=len(line[i]-line[i-1]);
   arclength.push_back(distance);
  }
  for(int i=1;i<int(line.size());i++){
   float u=arclength[i]/distance;
   float t=f-on-u*travel;
   float power=.062f+.912f*smooth(-4,2,t)+.41f*gauss(t,1,3)-.213f*gauss(t,5,2.78f);
   power*=1.f+.009f*sinf(3.8f*u+.14f*f);
   piece(line[i-1],line[i],radius,discharge,tint,power);
  }
  post(line.front(),line[1]-line[0],true,tint);
  post(line.back(),line.back()-line[line.size()-2],true,tint);
  for(int j=1;j<=mounts;j++){
   auto it=std::lower_bound(arclength.begin(),arclength.end(),distance*j/(mounts+1));
   int n=std::clamp(int(it-arclength.begin()),1,int(line.size())-2);
   post(line[n],line[n+1]-line[n-1],false,tint);
  }
 }
 // Glass returns drop into drilled holes. The overlaps live on different planes.
 void open(){
  bend({
   {.696f,1.125f,.008f},
   {.303f,1.109f},{-.066f,.257f},{.161f,.066f},
   {.433f,-.167f},{.923f,.197f},{1.016f,.79f},
   {1.119f,1.409f},{.451f,1.328f,.08f},{.485f,.947f,.083f},
   {.517f,.622f,.087f},{1.018f,.518f,.083f},{1.336f,.751f,.073f}
  },-26,12,tomato,4);
  bend({
   {1.417f,.728f,.005f},
   {1.32f,.343f,.008f},{1.221f,-.057f,.008f},{1.107f,-.409f,.014f}
  },9,9,tomato,1);
  bend({
   {1.354f,.405f,.085f},
   {1.578f,.891f,.064f},{1.963f,.749f,.011f},{1.827f,.308f},
   {1.748f,.045f},{1.473f,-.062f},{1.405f,.061f},
   {1.344f,.195f},{1.649f,-.073f,.093f},{2.117f,.274f,.089f},
   {2.313f,.415f,.088f},{2.503f,.657f,.056f},{2.327f,.682f,.02f},
   {2.145f,.698f},{1.892f,.278f},{2.064f,.091f},
   {2.248f,-.109f},{2.619f,.158f},{2.771f,.466f}
  },18,29,tomato,5);
  bend({
   {2.833f,.716f,.06f},
   {2.772f,.519f,.064f},{2.716f,.287f,.061f},{2.636f,.034f,.06f}
  },46,6,tomato,0);
  bend({
   {2.734f,.325f,.004f},
   {2.987f,.779f,.006f},{3.302f,.789f},{3.214f,.478f},
   {3.168f,.304f},{3.028f,-.004f},{3.293f,.038f},
   {3.448f,.063f},{3.569f,.236f},{3.628f,.363f}
  },53,12,tomato,2);
  bend({
   {1.394f,-.342f,.017f},
   {1.943f,-.221f,.016f},{2.941f,-.116f,.018f},{3.619f,-.123f,.014f}
  },77,18,aqua,2);
 }
};
struct Stage{
 int w,h;
 float frame;
 Camera camera;
 Circuit sign;
 Grid real,mirror,table;
 Plate wallCast,tableCast,back,desk,glow,plate;
 static Camera dolly(int w,int h,float f){
  float travel=smooth(-29.f,174.f,f),angle=mix(-.509f,.253f,travel);
  float distance=6.18f;
  V target{1.747f+.121f*travel,.211f-.041f*travel,0};
  V eye=target+V{distance*sinf(angle),.54f+.178f*travel,distance*cosf(angle)};
  return Camera(w,h,eye,target,4.905f-.271f*travel);
 }
 Stage(int w,int h,float f):w(w),h(h),frame(f),camera(dolly(w,h,f)),sign(f),real(camera),mirror(camera),table(camera),
 wallCast(232,118),tableCast(196,48),back(w,h),desk(w,h),glow(w,h),plate(w,h){
  sign.open();
  for(auto s:sign.parts){
   real.insert(s);
   if(s.kind!=discharge)continue;
   Glass m=s;m.a.z=2*wallZ-m.a.z;m.d.z*=-1;
   mirror.insert(m);
   Glass d=s;d.a.y=2*deskY-d.a.y;d.d.y*=-1;
   table.insert(d);
  }
 }
 void irradiance(Plate& field,bool floor){
  vector<Glass> sources;
  for(auto g:sign.parts)if(g.kind==discharge){
   g.a=g.a+g.d*.5f;
   g.tint=g.tint*(sqrtf(g.l2)*g.fire);
   sources.push_back(g);
  }
  for(int j=0;j<field.h;j++)for(int i=0;i<field.w;i++){
   float x=-2.31f+8.42f*i/(field.w-1),v=j/float(field.h-1);
   V p=floor?V{x,deskY,wallZ+v*5.f}:V{x,deskY+v*3.34f,wallZ};
   V sum{};
   for(auto& s:sources){
    V d=s.a-p;
    float r=dot(d,d)+.003f;
    float lum=(floor?d.y:d.z)/(r*sqrtf(r));
    sum=sum+s.tint*lum;
   }
   field.at(i,j)=sum*.0215f;
  }
 }
 V reflections(int i,int j,V r,const Grid& scene)const{
  float t=100;
  auto tube=scene.hit(i,j,r,t);
  if(!tube)return{};
  return tube->tint*tube->fire;
 }
 V room(V r,float x,float y)const{
  V eye=camera.eye;
  float t=(wallZ-eye.z)/r.z;
  V p=eye+r*t;
  if(p.y<deskY){
   p=eye+r*((deskY-eye.y)/r.y);
   V spill=tableCast.tap((p.x+2.31f)*(tableCast.w-1)/8.42f,(p.z-wallZ)*(tableCast.h-1)/5);
   float grit=noise(p.x*39,p.z*160)-.5f;
   float distort=(noise(p.x*6,p.z*38)-.5f)*.0039f*w;
   V reflected=desk.tap(x+distort,y+grit*1.59f);
   float joint=smooth(.01f,.19f,p.z-wallZ);
   return (V{.003f,.009f,.011f}+spill*.28f+reflected*.555f)*(.68f+.32f*joint)*(1.f+.114f*grit);
  }
  V spill=wallCast.tap((p.x+2.31f)*(wallCast.w-1)/8.42f,(p.y-deskY)*(wallCast.h-1)/3.34f);
  float fy=(p.y-deskY)/.617f,fx=(p.x-.148f)/1.26f+.5f*(int(floorf(fy))&1);
  float u=fx-floorf(fx),v=fy-floorf(fy);
  float d=min(min(u,1.f-u)*1.26f,min(v,1.f-v)*.617f);
  float seam=smooth(.004f,.019f,d);
  float a=noise(p.x*11.7f,p.y*13.2f)-.5f,b=noise(p.x*111.f,p.y*127.f)-.5f;
  float glaze=noise(p.x*3.8f,p.y*3.6f)-.5f;
  float biref=gauss(d,.027f,.011f)*(u<.5f&&v>.12f?.8f:.31f);
  float flake=1.f+.094f*a+.128f*b+.114f*glaze;
  float wobble=w*(.0036f*a+.0083f*glaze+.0085f*biref);
  V reflected=back.tap(x+wobble,y+wobble*.65f);
  float sky=gauss(p.x,-.198f,1.22f)*gauss(p.y,1.79f,1.05f)+.26f*gauss(p.x,3.41f,.88f);
  V base=V{.0017f,.0087f,.0124f}+V{.009f,.062f,.083f}*sky;
  V diffuse=base*flake+spill*(.78f*flake+.148f*biref);
  V brick=diffuse*(.4f+.6f*seam)+reflected*(.397f*seam)+V{.012f,.029f,.035f}*biref;
  if(p.y<deskY+.026f){
   float cut=gauss(p.y,deskY+.017f,.0047f);
   return brick*.32f+(spill*1.32f+V{.018f,.046f,.073f})*cut;
  }
  return brick;
 }
 V shade(const Glass& stem,V r,V p,V& emission)const{
  V n=stem.normal(p);
  float q=sat(-dot(n,r)),radial=sqrtf(max(0.f,1.f-q*q));
  V light=unit({-.52f,.76f,.58f}),h=unit(light-r);
  float m=sat(dot(h,n));
  float spec=powf(m,66.f);
  V reflection=r-n*(2*dot(r,n));
  float card=gauss(reflection.y+.51f*reflection.x,.45f,.064f);
  V glass=V{.006f,.016f,.025f}+V{.21f,.38f,.54f}*(.37f*card+.73f*spec+.47f*powf(1-q,3.8f));
  if(stem.kind==discharge){
   float inner=smooth(.828f,.676f,radial);
   float line=gauss(radial,.889f,.059f),spine=gauss(radial,0,.38f);
   emission=stem.tint*(stem.fire*(.32f+.68f*inner));
   V heat=stem.tint*(.416f+inner*2.68f+.92f*line);
   V gas=stem.tint.x>.5f?V{8.1f,1.66f,.864f}:V{.917f,3.8f,6.4f};
   float drive=smooth(.04f,.96f,stem.fire);
   return glass+heat*stem.fire+gas*(drive*(.449f*inner+spine*.988f));
  }
  V tint=stem.tint;
  float diffuse=sat(dot(n,light))*.6f+.4f;
  if(stem.kind==blackout||stem.kind==cable)return glass*.057f+V{.002f,.002f,.0027f}*diffuse;
  if(stem.kind==porcelain)return glass*.6f+V{.047f,.068f,.079f}*diffuse+tint*.121f;
  if(stem.kind==brass)return V{.22f,.09f,.033f}*(.24f*diffuse+card+3.f*spec);
  return glass+V{.016f,.018f,.022f}*diffuse+V{1.02f,.89f,.64f}*(.14f*card+spec)+tint*(.02f+.155f*card);
 }
 void shoot(){
  irradiance(wallCast,false);irradiance(tableCast,true);
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   V r=camera.ray(i+.5f,j+.5f);
   back.at(i,j)=reflections(i,j,r,mirror);
   desk.at(i,j)=reflections(i,j,r,table);
  }
  back.blur(.0041f*w);desk.blur(.0059f*w);
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   V colour{},sum{};
   V r=camera.ray(i+.5f,j+.5f);
   V ambient=room(r,i,j);
   if(real.cells[i/Grid::pitch+j/Grid::pitch*real.nx].empty()){
    plate.at(i,j)=ambient;continue;
   }
   constexpr float offsets[4][2]={{.125f,.375f},{.625f,.125f},{.375f,.875f},{.875f,.625f}};
   for(int k=0;k<4;k++){
    V rd=camera.ray(i+offsets[k][0],j+offsets[k][1]);
    float t=100;
    auto stem=real.hit(i,j,rd,t);
    V emission{};
    if(stem)colour=colour+shade(*stem,rd,camera.eye+rd*t,emission);
    else colour=colour+ambient;
    sum=sum+emission;
   }
   glow.at(i,j)=sum*.25f;plate.at(i,j)=colour*.25f;
  }
  for(auto pair:{V{.0042f,1.12f,0},V{.017f,.545f,0},V{.053f,.258f,0}}){
   glow.blur(pair.x*w);
   for(int i=0;i<w*h;i++)plate.p[i]=plate.p[i]+glow.p[i]*pair.y;
  }
 }
 void expose(){
  vector<unsigned char> rgb(w*h*3);
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   int k=i+j*w;
   float grain=(hash(k*37517u+uint32_t(frame)*181u)-.5f)*1.85f;
   float v=1.12f-.77f*(sq((i-.5f*w)/w)+sq((j-.5f*h)/w));
   V p=plate.p[k]*v;
   auto channel=[&](float a){
    a=max(0.f,a);return (unsigned char)std::clamp(255.f*sqrtf(a/(1.f+a))+.5f+grain,0.f,255.f);
   };
   rgb[k*3]=channel(p.x);rgb[k*3+1]=channel(p.y);rgb[k*3+2]=channel(p.z);
  }
  fwrite(rgb.data(),1,rgb.size(),stdout);
 }
};
int main(int argc,char**argv){
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
 for(int f=first;f<first+n;f++){Stage stage(w,h,f);stage.shoot();stage.expose();}
 return fflush(stdout)!=0;
}
