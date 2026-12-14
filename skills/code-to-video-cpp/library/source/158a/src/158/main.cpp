// Last lift. A constant stroke is built from lengths of rounded white extrusion.
#include "craft.hpp"
const V snow=rgb(0xfffef5),royal=rgb(0x1250bf),dark=rgb(0x0b2666),pool=rgb(0x092355),aluminium=rgb(0xaed4fe);
struct Sign{
 Stage& d;float t,journey,speed,stop,opened,close,tip,ascend;
 Sign(Stage& studio):d(studio),t(d.frame){
    speed=.0491f;
    journey= t<64? t*speed:64*speed+speed*6.37f*(1-expf(-(t-64)/6.37f));
    stop=s(55,76,t);
    opened=s(9,36,t);
    close=s(91,112,t);
    tip=s(59,75,t);
    ascend=s(100,125,t);
 }
 void slab(V p,float w,float h,float r,float thickness,V c,M R={},int m=MATTE){
   if(c.x==snow.x&&p.z>.13f&&p.z<.34f&&m==MATTE){
     V behind=p;behind.z=.127f;
     slab(behind,w+.045f,h+.045f,r+.022f,.021f,pool,R,DECOR);
   }
   r=min(r,.4999f*min(w,h));
   float a=.5f*w-r,b=.5f*h-r;
   float bevel=min(r*.43f,thickness*.22f);
   constexpr int arcs=12;
   d.grid(m,4*(arcs+1),13,[&](float u,float v){
       int i=int(u*4*(arcs+1)+.5f),q=(i/(arcs+1))%4;
       float k=i%(arcs+1);
       float angle=(q+k/arcs)*pi*.5f;
       V corner={q==0||q==3?a:-a,q==0||q==1?b:-b,0};
       V outward={cosf(angle),sinf(angle),0};
       float fillet=clamp((v-.385f)*2.001f,0.f,1.f)*pi*.5f;
       V normal=outward*cosf(fillet)+Z*sinf(fillet);
       V local=corner+outward*(r-bevel)+normal*bevel;
       local.z+=v<.385f?mix(-.5f*thickness,.5f*thickness-bevel,v/.385f):.5f*thickness-bevel;
       if(v>.97f){local=Z*(thickness*.5f);normal=Z;}
       return Vertex{p+R*local,c,local,R*normal};
   },true);
 }
 void line(V a,V b,float r,V c=snow,float thickness=.088f){
    V u=b-a;float length=len(u);
    V x=norm(u);
    M axes=orient(x,Z);
    slab((a+b)*.5f,length+2*r,2*r,r,thickness,c,{axes.z,axes.x,axes.y});
 }
 void station(){
   slab({0,0,-.13f},6.71f,2.906f,.257f,.227f,royal);
   // Left and right jambs frame a darker recessed car.
   V lift={1.644f,.0f,.006f};
   slab(lift,1.978f,2.133f,.101f,.11f,snow);
   slab(lift+Z*.057f,1.729f,1.913f,.044f,.051f,pool);
   float travel=(1-opened)+close;
   if(travel>.001f){
     for(int side:{-1,1}){
        float w=.854f*travel;
        V centre=lift+V{side*(.856f-.5f*w),0,.409f};
        slab(centre,w,1.899f,.017f,.095f,rgb(0x327ad6));
        if(w>.052f){
          V edge=centre-X*(side*(w*.5f-.025f));
          slab(edge+Z*.055f,.024f,1.86f,.011f,.013f,aluminium);
        }
     }
   }
 }
 void direction(){
   float show=s(31,62,t);
   if(show<.003f)return;
   float theta=pi*.5f*ascend+.081f*wind(t,124,8,.401f);
   float bank=.539f*arch(t,101,124);
   M B=rz(theta)*ry(1.04f*(1-show)-bank)*rx(-.29f*bank);
   V root{-1.468f+.059f*wind(t,62,9,.317f),.044f+.08f*ascend+.064f*wind(t,123,11,.285f),-.885f+1.067f*show+.422f*bank};
   auto at=[&](float x,float y){return root+B*V{x*(.68f+.32f*show),y*(.68f+.32f*show),0};};
   const V yellow=rgb(0xffce28);
   line(at(-.648f,0),at(.673f,0),.116f*(.68f+.32f*show),yellow,.116f);
   line(at(.662f,0),at(.057f,.574f),.116f*(.68f+.32f*show),yellow,.117f);
   line(at(.662f,0),at(.057f,-.574f),.116f*(.68f+.32f*show),yellow,.117f);
 }
 void travel(){
   float stride=journey/1.214f+.028f;
   float beat=cosf(4*pi*stride);
   float x=-1.509f+journey;
   float h=-.134f+.031f*beat*(1-stop)+.026f*stop;
   float lean=.201f*(1-stop)+.031f*stop+.033f*wind(t,67,10,.341f);
   V hip{x,h,.258f},shoulder=hip+V{lean,.443f,0};
   V head=shoulder+V{lean*.648f,.386f,0};
   for(int k=0;k<2;k++){
     float u=frac(stride+.5f*k);
     float dx,raise;
     if(u<.411f){
       dx=.265f-u*1.214f;
       raise=0;
     }else{
       float w=(u-.411f)/.589f;
       dx=-.23395f+.499f*s(0,1,w)-.213f*sinf(tau*w);
       raise=.277f*sinf(pi*w);
     }
     dx=mix(dx,k?.135f:-.135f,stop);
     V foot={x+dx,-.824f+raise*(1-stop),.239f};
     V limb=foot-hip;
     float radius=.369f-.019f*stop;
     float knee=sqrtf(max(.001f,sq(radius)-.25f*len2(limb)));
     V axis=norm(cross(Z,limb));
     V joint=(hip+foot)*.5f+axis*knee;
     joint.z=.244f;
     line(hip,joint,.083f);line(joint,foot,.083f);
   }
   line(hip,shoulder,.136f);
   slab(head,.366f,.366f,.183f,.103f,snow);
   V elbow=shoulder+V{ .236f+.065f*sinf(tau*stride)*(1-stop)-.109f*stop,-.192f,.008f};
   V hand=elbow+V{.185f,.184f+.107f*cosf(tau*stride)*(1-stop)-.422f*stop,.008f};
   line(shoulder,elbow,.074f);line(elbow,hand,.074f);
   // A fixed-height rolling contact and a hinged pull handle.
   float angle=-.447f+.447f*tip+.141f*wind(t,75,10,.368f);
   M swing=rz(angle);
   V wheel{x-1.063f+.364f*tip,-.823f,.243f};
   V grip=wheel+swing*V{.108f,.993f,0};
   V rear=shoulder+V{-.356f,-.075f,.011f};
   rear=mix(rear,(shoulder+grip)*.5f+Y*.071f,.68f*stop);
   line(shoulder,rear,.074f);line(rear,grip,.074f);
   line(wheel+swing*V{.108f,.433f,0},grip,.029f);
   slab(wheel+swing*V{.132f,.337f,0},.43f,.607f,.071f,.11f,snow,swing);
   slab(wheel,.154f,.154f,.077f,.116f,snow);
   slab(wheel+swing*V{.264f,0,0},.154f,.154f,.077f,.116f,snow);
 }
};
V Stage::background(float x,float y){
   return mix(rgb(0xbad6ec),rgb(0x6096ca),sat(y/rh+.27f*x/rw));
}
V Stage::material(int m,V p,V n,V eye,V c,V uv,int x,int y,float z){
   if(dot(n,eye)<0)n=-n;
   float occlusion=ao(x,y,n,z);
   float lit=shade(p,n);
   float key=.58f+.492f*s(-.56f,.81f,dot(n,lamp))*(.211f+.789f*lit);
   float gloss=pow16(sat(dot(reflect(-eye,n),lamp)));
   return (c*key+V{51,64,79}*gloss)*(.64f+.36f*occlusion);
}
void Stage::run(int f){
  frame=f;verts.clear();faces.clear();
  Sign sign(*this);
  sign.station();sign.travel();sign.direction();
  view({0,0,38},{},7.51f-.139f*s(0,143,frame),{},0);
  sun({-.651f,.841f,1.43f},{},7.761f);
  grain=.56f;vignette=.185f;aoStrength=.446f;bloom=.0f;softness=.359f;
  raster<true>();raster<false>();resolve();print();
}
int main(int argc,char** argv){
 if(argc!=6)return 2;
 Stage studio('a',atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++)studio.run(atoi(argv[4])+i);
 return 0;
}
