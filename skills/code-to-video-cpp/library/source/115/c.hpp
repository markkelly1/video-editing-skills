#pragma once
#include "tools.hpp"
namespace studyC {
struct Distance: Film {
 V bronze=rgb(0xab602c),gold=rgb(0xf7ba51),verdigris=rgb(0x1a5550),stone=rgb(0x95594c),pearl=rgb(0xffe8b0);
 V spool( )const{return V(307,351,714);}
 float travel,accum,radius,rotation;
 Distance(Stage&s):Film(s){
   travel=S(3,132,t);
   accum=plain?0:travel;
   radius=sqrt(21*21+112*112*accum);
   rotation=-17.1f*travel;
 }
 float ridge(int k,float x,float z){
   float y=0;
   float v=x*.00166f+54*k;
   float rough=fbm(v,.00241f*z+5);
   float gully=fb(v*5,z*.0167f+rough);
   if(k<2){
     float spire=k==0?1595:1181;
     y=spire-1060*abs(rough)*.51f+225*fb(v*1.7f,.0018f*z+4);
     y+=117*gully+48*fb(v*16,z*.05f);
     y-=411*bell((x+878)/1131)+566*bell((x-874)/712);
     y+=213*sn(v*1.84f+.73f*k);
     float cut=0,f=1;
     // Converging erosion bands informed by Style Auditions 12, Divide::range.
     for(int j=0;j<5;j++){
       cut+=(.28f-abs(fb((x*.004f+.0016f*z)*f,(z*.0031f-.0007f*x)*f)))*153/f;
       f*=1.91f;
     }
     y+=cut;
   }else{
     float side=(k%2==1)?1:-1;
     float w=(x*side+1450)*.00038f;
     y=-196+(k==2?886:801)*sq(sat(w));
     y+=rough*129+gully*38+15*fb(.062f*x,.08f*z);
     y-=188*bell((x+447)/668);
   }
   return y;
 }
 void hills(){
   for(int k=0;k<6;k++){
     float z0=std::array<float,6>{-6108,-4420,-2917,-1674,-806,37}[k];
     float radius=(k<2?1120:673);
     float extent=(1901-z0)*.56f;
     int nx=k<2?417:184,nz=k<2?59:35;
     s.grid(nx,nz,ROCK,[&](float u,float v){
        float x=(2*u-1)*extent,z=z0+radius*v+174*sn(u*13+k);
        float h=ridge(k,x,z)-sq(2*v-1)*(k<2?912:841)-S(.86f,1,v)*1703;
        if(k==2)h-=470*bell((x+654)/970);
        if(k==5)h-=186;
        return Point({x,h,z},V(k,u,v),x,z);
     });
     if(k<2)continue;
     for(int j=0;j<445;j++){
        float u=noise(k,j),v=.37f+.28f*noise(k,j,2);
        float x=(2*u-1)*extent,z=z0+radius*v+174*sn(u*13+k);
        float h=ridge(k,x,z)-sq(2*v-1)*841;
        if(k==2)h-=470*bell((x+654)/970);
        if(k==5)h-=186;
        float r=(7+16*noise(j,51))*(k==5?.48f:1.f);
        if(h<-390||h>1102)continue;
        V c=mix(V(20,46,54),V(49,82,62),noise(j,k));
        V p(x,h-18,z);
        for(int n=0;n<3;n++){
          float w=r*(1-.18f*n);
          V l=p+Y*n*r*1.24f;
          for(int i=0;i<4;i++){
             V a=l+xz(i*1.5708f)*w,b=l+xz((i+1)*1.5708f)*w;
             V tip=l+Y*r*3.2f;
             quad(a,b,tip,(tip+a)*.5f,c,GROUND);
          }
        }
     }
   }
 }
 void tower(V p,float w,float h,int type,int seed){
   V c=mix(V(170,69,41),V(246,176,97),noise(seed));
   V roof=mix(V(53,58,76),verdigris,noise(seed,1));
   Local l(s,pose(p,.61f*randpm(seed,61)));
   box({0,h*.45f,0},{w,h*1.1f,w},c,ARCH);
   box({0,h,0},{w*1.17f,w*.11f,w*1.17f},pearl,ARCH);
   for(int d:{-1,1}){
      box({w*.44f*d,.55f*h,w*.512f},{.06f*w,.91f*h,.08f*w},pearl*.76f,ARCH);
      for(int j=0;j<3;j++){
         float height=h*(.29f+j*.21f);
         box({0,height,w*.504f},{w*1.03f,h*.036f,.09f*w},gold,ARCH);
      }
   }
   int levels=type?3:1;
   for(int j=0;j<levels;j++){
      float r=w*(.83f-.14f*j),base=h+j*w*.48f;
      pole(Y*base,Y*(base+r*.75f),r,.23f*r,roof,ARCH,5);
      ring(Y*(base+r*.14f),X,Z,r*.85f,2.4f,gold,BRASS,8,4);
   }
   if(type)pole(Y*(h+w*1.24f),Y*(h+2.19f*w),6,1,gold,BRASS,8);
   for(int i=0;i<3;i++){
      for(int j=0;j<(type?6:5);j++){
         V p((i-1)*w*.27f,h-(j+1)*h*.123f,w*.506f);
         V win=noise(seed,i,j)>.55f?V(278,162,65):V(53,38,49);
         box(p,{.09f*w,.085f*h,5},win,WINDOW);
      }
   }
 }
 void capital(){
   // Serrated terraces tighten around a single red-and-gold tower.
   V city(-641,0,-2512);
   // Sheer rock plinth grounds the terraced capital and its waterfalls.
   s.grid(128,19,ROCK,[&](float u,float v){
      float x=(2*u-1)*1100,y=-932+v*917-191*p4(2*u-1);
      float z=457+71*fb(x*.007f,y*.0021f)+23*fb(x*.068f,y*.004f);
      return Point(city+V(x,y,z),V(1,0,0),x,z);
   });
   box({0,-1268,-2630},{5868,77,2910},V(34,66,95),WATER);
   for(int j=0;j<6;j++){
      V centre=city+Y*(j*119)+Z*(342-j*119)+X*63*sn(j*2.4f);
      float w=915-j*128;
      box(centre-Y*328,{w*2,664,312},stone*(.61f+.11f*j),ARCH);
      box(centre+Y*3,{w*2+19,20,327},pearl,ARCH);
      for(int i=-10+j;i<=10-j;i++){
         V p=centre+V(i*w/(10-j),0,21+randpm(i,j)*76);
         tower(p,53+36*noise(i,j),64+138*noise(j,i),i%7==1,31*i+7*j);
      }
      for(int i=-8;i<=8;i++){
        V p=centre+V(i*w/8,-43,165);
        box(p,{17,86,18},pearl,ARCH);
        if(j<5)box(p+Y*52,{25,56,19},stone,ARCH);
      }
   }
   tower(city+V(15,649,-214),116,315,1,91);
   for(int j:{-1,1}){
      tower(city+V(254*j,451,-42),102,271,1,12*j);
      tower(city+V(554*j,210,96),122,218,1,67*j);
      V p=city+V(j*1046,26,408);
      box(p,{1256,39,96},pearl,ARCH);
      for(int i=-4;i<=4;i++){
         V a=p+V(i*143,-73,2);
         arc(a,X,Y,69,11,0,pi,stone,ARCH,16,6);
         box(a+V(71,-149,0),{23,335,77},stone,ARCH);
      }
      for(int k=0;k<21;k++){
        V a=city+V(306*j+k*3,12,517);
        float v=randpm(k,j);
        s.tube(25,5,WATER,mix(V(123,153,166),V(217,227,223),noise(k,j)),[&](float u){
          return cubic(a,a+V(3,-81,56),a+V(v*13,-236,139),a+V(v*63,-635,222),u)+X*(u*8*sn(k+u*24-t*.31f));
        },[&](float u){return 2.7f+2.9f*u+sn(u*36-t*.46f+k);});
      }
   }
   for(int i=-9;i<15;i++){
      V p={(-688+i*127.f),-196,-1981+61*sn(i*2.34f)};
      tower(p,73,114+81*noise(i,5),i%4==0,77+i);
   }
 }
 V rake(float u)const{
    float x=-877+1433*travel;
    return V(x+u*29,397+288*u-72*sn(pi*travel),-369+77*sn(u*4));
 }
 V cloudTip(int j,float u)const{
   V a=rake((j-1)*.77f);
   V d=spool()+V(-radius*.84f,(j-1)*43.f,-radius*.53f);
   V b=a+V(226,-183+65*j,387);
   V c=d+V(-131,-63+41*j,-211);
   return cubic(a,b,c,d,u)+Y*(sn(18*u-t*.19f)*16*sn(pi*u));
 }
 void machine(){
    V p=spool();
    for(int i=-3;i<14;i++){
      V a(42+46*i,184,561+12*sn(.67f*i));
      box(a-Y*162,{47,328,381},mix(V(85,40,34),V(132,73,42),noise(i)),FLOOR);
      for(int k=0;k<3;k++)bead(a+V(0,1,k*79),4,bronze,METAL,8);
    }
    for(int i=-3;i<=3;i++){
      V a(226+109*i,0,469);
      rod(a,a+Y*333,7,verdigris,METAL,8);
      bead(a+Y*333,14,gold,METAL);
      if(i!=3)cord(a+Y*316,a+V(31,-29+316,0),a+V(74,274,0),a+X*109+Y*316,4,4,verdigris,ARCH);
    }
    rod(p-Y*175,p+Y*166,19,bronze,METAL,26);
    for(int side:{-1,1}){
      float y=side*98;
      V d=p+Y*y;
      pole(d-Y*6,d+Y*6,137,137,verdigris,METAL,45);
      for(float w:{28.f,109.f,124.f,137.f})ring(d+Y*6,X,Z,w,4,gold,METAL,59,7);
      for(int i=0;i<28;i++){
        V u=xz(i*tau/28+rotation);
        beam(d+u*23+Y*7,d+u*128+Y*7,4,5,bronze,METAL,Y);
        bead(d+u*131+Y*8,4,gold,METAL,8);
      }
      rod(d,d+Y*24,29,gold,METAL,19);
    }
    V wheel=p+Y*154;
    ring(wheel,X,Z,69,6,bronze,METAL,54);
    ring(wheel,X,Z,59,2,gold,METAL,54);
    for(int i=0;i<6;i++)rod(wheel,wheel+xz(rotation+i*tau/6)*69,4,gold,METAL,7);
    V handle=wheel+xz(rotation)*69;
    rod(handle,handle+Y*52,5,bronze,METAL);
    egg(handle+Y*45,{11,23,11},V(167,42,23),STEEL);
    pole(wheel-Y*11,wheel+Y*12,16,16,gold,METAL);
    // The comb rides a pair of cables stretched across the pass.
    for(float a:{-1.f,1.f}){
       V b=rake(a);
       cord({-1520,b.y+169,b.z},V(-745,b.y+116,b.z),b-X*303,b,3.6f,3.6f,bronze,METAL,23);
       V c=p+Y*93*a;
       cord(b,b+X*249,c-X*141,c,3.2f,2.9f,gold,METAL,23);
    }
    for(int i=-11;i<=11;i++){
       float a=i/11.f;
       V t=rake(a);
       V d=mix(t,rake(a+.089f),.8f);
       rod(t,d,8.3f,verdigris,METAL,9);
       bead(t,10.6f,gold,METAL,9);
       cord(t,t-X*26,t-X*62-Y*7,t-X*63+Z*47,6,2,gold,METAL,7,6);
    }
 }
 void yarn(){
    if(plain||travel<.002f)return;
    V p=spool();
    float w=S(0,.11f,travel);
    for(int j=0;j<3;j++){
      s.grid(112,10,FOG,[&](float u,float v){
         V q=cloudTip(j,u);
         V width(0,(105*(1-u)+32*u),21*sn(u*7+j));
         return Point(q+width*(v-.5f)*w,V(w*(.17f+.54f*u),v,u),u,v);
      });
      for(int k=0;k<6;k++){
        s.tube(81,5,THREAD,V(126,219,254),[&](float u){
            return cloudTip(j,u)+V(0,(k-2.5f)*(13-9*u)+7*sn(k+u*7-t*.16f),4*sn(k+u*7));
        },1.05f*w);
      }
    }
    s.grid(84,157,GLASS,[&](float u,float v){
       float a=tau*u+rotation;
       float l=radius+2.6f*sn(57*v+u*tau+3*sn(a))+.72f*sn(179*v-2*u*tau);
       return Point(p+xz(a)*l+Y*((v-.5f)*179),V(w,accum,a),u,v);
    },true);
    for(int j=0;j<3;j++){
       s.tube(399,6,THREAD,V(116,197,242),[&](float u){
         float a=u*11*tau+rotation;
         return p+xz(a)*(radius+1+2*sn(9*u))+Y*(-87+58*j+57*u);
       },1.26f*w);
    }
 }
 V sky(V ray)const{
    V p=s.cam.f.p+ray*((-7162-s.cam.f.p.z)/ray.z);
    float d=len(V(p.x-1085,p.y-1426));
    float w=fbm(p.x*.00083f+t*.00059f,p.y*.0092f);
    V c=palette((p.y+441)/3098,{V(253,121,74),V(255,183,96),V(255,217,152),V(237,135,95),V(103,82,132)});
    c+=V(129,108,63)*bell(d/739)+V(261,226,176)*S(201,194,d)+V(37,41,57)*w;
    return c;
 }
 V haze(V c,V p){
   if(p.z>360)return c;
   float opacity=0;
   V r=unit(s.cam.f.p-p);
   // Integrate the sloping valley wedges along the ray, clipping each one at its moving front.
   float intercept=s.cam.screen(rake(0)).x/s.W;
   float ux=s.cam.screen(p).x/s.W;
   for(int k=0;k<4;k++){
      float z=242-1127*k;
      float length=clamp(z-p.z,0.f,1127.f);
      if(length<=0)break;
      float dz=z-length*.5f-p.z;
      V q=p+r*(dz/r.z);
      float density=.76f+(.24f*fb(q.x*.002f+k,q.z*.0014f+.003f*t));
      float lift=1-S(114+93*k,1410+174*k,q.y);
      float front=intercept+.082f-.057f*k+.017f*sn(q.y*.022f+.13f*t);
      float cut=plain?0:S(-.057f,.23f,front-ux)*S(0,.16f,travel);
      cut=mix(cut,1.f,plain?0:S(.85f,1,travel));
      opacity+=length*.00189f*density*lift*(1-.955f*cut);
   }
   V fog=mix(V(67,117,166),V(143,186,216),S(-658,989,p.y));
   return mix(c,fog,1-expf(-opacity));
 }
 V shade(Surface a,int x,int y){
   V n=a.n,p=a.p,c;
   if(a.mat==ROCK){
     float k=a.c.x;
     float slope=pos(dot(n,unit(V(.67f,.49f,-.41f))));
     float relief=fb(p.x*.017f+p.y*.004f,p.z*.025f)+.51f*fb(p.x*.078f,p.y*.061f);
     float snow=S(613,1247,p.y-237*relief)*S(.069f,.69f,n.y+.21f*relief);
     V wall=mix(V(48,47,73),V(92,74,78),slope);
     if(k>1){
        wall=mix(V(21,36,49),V(75,91,61),S(.16f,.77f,n.y));
        relief+=.72f*fb(p.x*.206f+p.z*.117f,p.y*.127f);
     }
     c=mix(wall,V(211,203,204),snow);
     c=c*(.69f+.19f*relief+.26f*pos(n.y))+V(182,104,53)*slope;
     c+=V(159,74,28)*bell((p.x-932)/671)*S(289,1207,p.y)*(.53f+.64f*slope);
   }else if(a.mat==GROUND)c=a.c*(.66f+.44f*pos(n.y));
   else if(a.mat==WINDOW||a.mat==WATER)c=a.c;
   else if(a.mat==ARCH||a.mat==BRASS){
     float l=pos(dot(n,unit(V(.71f,.53f,.56f))));
     c=a.c*(V(.58f,.52f,.64f)+V(.72f,.61f,.38f)*l);
     c+=V(88,48,19)*p8(pos(dot(n,unit(a.view+unit(V(.54f,.61f,-.32f))))));
   }else{
     c=light(a,V(.39f,.32f,.39f),V(.97f,.64f,.31f),V(.28f,.39f,.48f),V(1.07f,.59f,.19f),2.71f);
     if(a.mat==FLOOR)c*=1+.091f*fb(p.x*.27f,p.z*.042f);
   }
   if(a.mat!=ROCK)c*=contact(x,y,14);
   return haze(c,p);
 }
 void liquid(){
   if(plain||travel<.002f)return;
   auto base=std::move(s.hits);
   s.verts.clear();s.tri.clear();yarn();s.raster<false>();
   vector<V> add(s.w*s.h);vector<float> dim(s.w*s.h);
   for(int y=0;y<s.H;y++)for(int x=0;x<s.W;x++){
     int i=y*s.W+x,k=(y/2)*s.w+x/2;
     Hit q=s.hits[i];if(q.t<0||q.depth<base[i].depth)continue;
     auto a=s.surface(q);
     float f=1-dot(a.view,a.n),alpha=.72f;
     V c=a.c;
     if(a.mat==FOG){
       float u=a.u,v=a.v;
       float noise=fb(u*23+.04f*t,v*27);
       alpha=pos(a.c.x*powf(pos(sn(v*pi)),.57f)+.095f*noise);
       c=V(146,207,238)+V(57,51,31)*noise;
     }else if(a.mat==GLASS){
       float angle=a.c.z,v=a.v;
       float n=fb(4*sn(angle)+5*cs(angle),v*37);
       float thread=sn(v*96+3*sn(angle)+n*2);
       alpha=sat((.46f+.39f*accum+.18f*thread+.29f*sq(f))*a.c.x);
       c=mix(V(25,78,128),V(144,220,251),.5f+.29f*thread+.23f*n)+V(119,132,121)*sq(f);
       c+=V(214,207,131)*p16(pos(dot(a.n,unit(V(.7f,.32f,.38f)))));
     }
     dim[k]+=.25f*alpha;add[k]+=c*(.25f*alpha);
   }
   for(int i=0;i<s.w*s.h;i++)s.color[i]=s.color[i]*(1-dim[i])+add[i];
 }
 void print(){
   s.cam=View(s.W,s.H,{-16+87*t/143,532-41*travel,1832-38*travel},{0,461,0},1.122f);
   s.shadows(981,{1265,1161,811},{251,276,609},1.35f);
   hills();capital();machine();
   expose([&](Surface a,int x,int y){return shade(a,x,y);},[&](V r){return sky(r);});
   liquid();
   finish(.21f,.015f,.29f,2.4f);
 }
};
inline void run(Stage&s){Distance(s).print();}
}
