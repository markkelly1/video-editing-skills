// 03c. A moving frame of split cane with stretched kozo membranes.
// The fish share three linked clocks: swing, lip contact and relighting.
#pragma once
#include <memory>
namespace Ember{
constexpr int PAPER=30,FIN=31,LACQUER=32,LINE=33,BULB=34,WINDOW=35,WATER=36,NIGHT=37,STRING=38,FACE=39,TASSEL=40;
const Mat gold(0xffb44d,BRASS),black(0x100b20,GLASS),red(0xd73624,TASSEL),cane(0x672927,LINE),cord(0xb88358,STRING),ivory(0xf9dd99,FACE);
struct Fish {
 int which;
 F t,size,charge,beat,rise;
 Basis b;
 V origin(F u)const {
   return b.p(-3.17f*u,.174f*u*u*sinf(beat-5*u)-.06f*sinf(u*pi),.30f*u*u*sinf(beat-4.4f*u)+.16f*u*sinf(beat*.57f));
 }
 F radius(F u)const{
   F p=sinf(pi*powf(sat(u),.799f));
   return .177f+.981f*powf(max(.0f,p),.732f);
 }
 V skin(F u,F angle,F offset=0)const{
   F phi=angle*tau;
   F r=radius(u);
   F ring=abs(u*15-roundf(u*15)),rib=abs(angle*16-roundf(angle*16));
   r*=1-.036f*peak(ring*6.5f)-.018f*peak(rib*8);
   F x=cosf(phi),y=sinf(phi);
   return origin(u)+b.y*(x*(r+offset))+b.z*(y*(.777f*r+offset));
 }
 F light(F u)const{
   if(which==0)return .90f+.15f*cosf(beat*.79f)+.24f*peak((t-.43f)/.094f);
   if(control)return s(.0f,.50f,charge);
   // Fire the first hoop as the two lacquered lips meet. The narrow
   // front feeds a slower glow that continues along the full spine.
   F q=charge-u*.70f;
   F wick=s(-.026f,.061f,q)*s(.453f,.194f,q)*s(.54f,.093f,u);
   return max(s(.0f,.50f,q),.68f*wick);
 }
 V bulb()const{return origin(.435f);}
 void shell(Workshop&A)const{
   // A crossed seam is depressed by the hoop, not a line painted onto a ball.
   int loops=15,rows=64,count=loops*8;
   vector<Pt> prev(rows+1),row(rows+1);
   for(int i=0;i<=count;i++){
     F u=F(i)/count;
     for(int j=0;j<=rows;j++){
       F v=F(j)/rows;
       V p=skin(u,v);
       V n=unit(cross(skin(u,v+.001f)-skin(u,v-.001f),skin(u+.001f,v)-skin(u-.001f,v)));
       row[j]={p,n,u,v};
       if(i&&j)A.quad(prev[j-1],prev[j],row[j],row[j-1],Mat(which==0?0xf18e55:0xe2b48a,PAPER,light(u-.5f/count)));
     }
     swap(prev,row);
   }
   for(int i=1;i<=loops;i++){
     F u=F(i)/loops;
     Mat wood(i%5==0?0xac5837:0x86302a,LINE,light(u));
     A.wire([&](F v){return skin(u,v,.018f);},48,size*(i%5?.015f:.023f),wood,5);
   }
   for(int j=0;j<8;j++){
     F v=j/8.f;
     A.wire([&](F u){return skin(u,v,.012f);},55,size*.0105f,Mat(0x922c22,LINE,light(.42f)),5);
   }
   for(int sign:{-1,1}){
     F mid=sign>0?.25f:.75f;
     F v=mid-.044f*sign;
     F u=.177f;
     V k=skin(u,v,.024f);
     V normal=unit(b.z*(.82f*sign)+b.x*.58f+b.y*.21f);
     V x=unit(cross(b.y,normal)),y=cross(normal,x);
     Basis eye={k,x*size,y*size,normal*size};
     A.ell(k,eye.x*.308f,eye.y*.324f,eye.z*.091f,Mat(0xffe499,FACE,light(u)),28,17);
     A.wire([&](F a){return eye.p(.298f*cosf(a*tau),.315f*sinf(a*tau),.031f);},32,.027f*size,gold,7);
     V pupil=eye.p(sign*(.034f+.018f*cosf(8*t)),.024f*sinf(t*11),.081f);
     A.ell(pupil,eye.x*.203f,eye.y*.221f,eye.z*.097f,black,29,15);
     F lit=light(u);
     A.ell(pupil+eye.y*.081f+eye.x*.065f+eye.z*.084f,eye.x*.044f,eye.y*.042f,eye.z*.016f,Mat(0xfff1bf,BULB,.71f+lit*.8f),12,8);
     A.ell(pupil-eye.y*.048f-eye.x*.075f+eye.z*.092f,eye.x*.021f,eye.y*.021f,eye.z*.009f,Mat(0xdce7fb,BULB,.55f+lit*.61f),9,7);
     for(int h=0;h<2;h++){
       A.wire([&](F f){F angle=.10f+.31f*f;return skin(.248f+.08f*sinf(f*pi)+h*.018f,angle*sign,.031f);},22,size*(h?.018f:.028f),h?gold:cane,6);
     }
   }
   A.rod(b.p(),b.p(-.039f),size*.143f,size*.173f,Mat(0x310918),20);
   A.wire([&](F f){return b.p(.009f,.187f*cosf(tau*f),.151f*sinf(tau*f));},28,.042f*size,Mat(0xe23615,LACQUER,light(0)),8);
   A.wire([&](F f){return b.p(.027f,.153f*cosf(tau*f),.116f*sinf(tau*f));},26,.009f*size,gold,6);
 }
 template<class FN> void fin(Workshop&A,FN p,int n,int m,F offset,F scale)const{
   A.grid(n,m,[&](F u,F v){
     V a=p(u,v),x=p(u+.001f,v)-p(u-.001f,v),y=p(u,v+.001f)-p(u,v-.001f);
     return Pt{a,unit(cross(x,y)),u,v};
   },Mat(which==0?0xff8b41:0xffc567,FIN,light(offset)*scale));
   for(int i=0;i<=m/2;i++){
     F q=F(i)/(m/2);
     bool rim=(i==0||i==m/2);
     A.wire([&](F u){return p(u,q);},n,(rim?.018f:.009f)*size,Mat(0xa33719,LINE,light(offset)*scale),5,.68f);
   }
   A.wire([&](F v){return p(1,v);},m,.015f*size,Mat(0xff9059,FACE,light(offset)*scale),5);
 }
 void fringes(Workshop&A)const{
   F lift=.46f+.54f*rise;
   for(int side:{-1,1}){
     // Fan ribs flex out of plane. The unstretched inner edges meet the spine.
     fin(A,[&](F u,F v){
       F e=sinf(v*pi),tip=1-.106f*sinf(v*5*pi)*sinf(v*5*pi);
       F length=(1.14f+.80f*v+.16f*e)*tip;
       F ang=beat-3.96f-1.51f*u+.21f*v+.14f*side;
       return origin(1)+b.x*(-length*u*(.92f+.071f*cosf(ang)))+
          b.y*(side*(.123f*v+lift*u*(.042f+1.32f*powf(max(v,0.f),1.32f)))+.29f*u*sinf(ang))+
          b.z*(.71f*u*sinf(ang+.63f)+side*.28f*u*v+.063f*u*cosf(v*10*pi));
     },21,20,.92f,.94f);
     fin(A,[&](F u,F v){
       F r=.50f-.12f*cosf(pi*v);
       F a=beat+.34f*side-1.8f*u;
       V root=skin(.354f+.09f*v,side*(.262f+.084f*v),.016f);
       return root+b.x*(-u*(.62f+.61f*v+.34f*sinf(pi*v)))+b.y*(u*(.25f-.66f*v-.26f*u+.34f*sinf(a)))+
              b.z*(side*u*(.61f+.192f*cosf(a)+.034f*cosf(8*pi*v)));
     },14,16,.44f,.88f);
   }
   fin(A,[&](F u,F v){
     V root=skin(.268f+.656f*v,0);
     return root+b.x*(-.34f*u)+b.y*(u*(.12f+.42f*sinf(pi*v)+.034f*cosf(tau*6*v)))+b.z*(u*(.14f*sinf(beat-v*5)+.053f*cosf(v*tau*6)));
   },10,24,.54f,.84f);
 }
 void hanger(Workshop&A)const{
   for(F f:{.283f,.79f}){
     V p=skin(f,0);
     V q=V(b.c.x-b.x.x*(f*3.17f)+.44f*sinf(beat*.32f),10.17f,b.c.z);
     A.wire([&](F u){return mix(p,q,u)+X*(.041f*sinf(u*pi));},12,(.009f+.009f*size),cord,5);
     A.rod(p,p+Y*(size*.14f),size*.058f,size*.06f,gold,8);
   }
   V p=skin(.54f,.50f);
   F theta=.218f*sinf(beat*.5f+.41f);
   V down=-Y*cosf(theta)+X*sinf(theta);
   A.rod(p,p+down*(size*.16f),size*.044f,size*.045f,cane,8);
   A.ball(p+down*(size*.18f),size*.104f,gold,12);
   for(int j=0;j<16;j++){
     F a=tau*j/16;
     A.wire([&](F u){return p+down*(size*(.254f+(.449f+.048f*rnd(j))*u))+around(X,Z,a)*(size*(.051f+.072f*u))+
       X*(size*.122f*u*u*sinf(beat-1.19f*u));},7,.019f*size,j%6?red:gold,5,.51f);
   }
 }
 void draw(Workshop&A)const{shell(A);fringes(A);hanger(A);}
};
struct School{
 array<Fish,4> fish;
 School(F t){
   F kiss=s(.01f,.405f,t)-s(.515f,.84f,t);
   F nuzzle=s(.30f,.398f,t)-s(.523f,.65f,t);
   F plane=.68f+.081f*sinf(t*10);
   F high=2.11f+.103f*sinf(t*8.12f);
   V shared(plane,high,.69f);
   for(int i=0;i<4;i++){
     F beat=t*(i?13.11f:9.44f)+i*2.222f;
     F size=i==0?1.048f:i==1?.54f:i==2?.414f:.362f;
     F charge=(t-.400f-.104f*max(0,i-1))/.217f;
     F awake=i==0?1:s(.048f,1.f,charge);
     V p;
     F yaw,lean;
     if(i==0){
       p=shared-V(.052f*size+(1.36f-.38f*t)*(1-kiss),-.177f*(1-kiss)*sinf(beat),.53f*(1-kiss));
       yaw=-.218f+.063f*sinf(beat*.64f);lean=.098f*sinf(beat-.62f)*(1-nuzzle)+.032f*nuzzle;
     }else if(i==1){
       p=shared+V(.052f*size+(.71f+awake*.07f)*(1-kiss),(.03f*awake-.16f*(1-awake)+.172f*sinf(beat))*(1-kiss),-.47f*(1-kiss));
       yaw=pi+.207f+.093f*sinf(beat*.67f);lean= -.173f*(1-nuzzle)*(1-awake)+.159f*awake*cosf(beat-.6f);
     }else{
       F d=i==2?1:-1;
       p=V(3.54f+.11f*sinf(beat*.54f)+.054f*awake,2.19f+d*(1.369f+.068f*cosf(beat*.63f))+.073f*awake,-.66f-.27f*d);
       yaw=pi+.192f+.111f*sinf(beat*.4f);lean=-d*.17f+.11f*cosf(beat);
     }
     V x=ry(X,yaw)*cosf(lean)+Y*sinf(lean),z=ry(Z,yaw),y=cross(z,x);
     fish[i]={i,t,size,charge,beat,awake,Basis{p,x*size,y*size,z*size}};
   }
 }
 void draw(Workshop&A)const{for(auto&f:fish)f.draw(A);}
};
void houses(Workshop&A){
 // The row of low boathouses, their paper doors and clay-tile eaves.
 A.face({-36,-2,-22},{36,-2,-22},{36,30,-22},{-36,30,-22},Mat(0x12254a,NIGHT));
 for(int row=0;row<2;row++)for(int i=-5;i<=5;i++){
   uint seed=1232+i+row*210;
   F h=(row?3.31f:1.86f)+(row?2.35f:1.11f)*randf(seed);
   F width=1.68f+.19f*randf(seed+112);
   V p(i*3.85f+row*1.83f,h*.5f-.09f,-9.7f-4.25f*row-randf(seed+9));
   Mat siding(row?0x182749:0x212039),tile(row?0x161c38:0x12152d);
   A.block(p,X*width,Y*(h*.5f),Z*1.73f,siding);
   V front=p+Z*1.75f;
   for(int j=-2;j<=2;j++){
     V window=front+X*(j*width*.36f)-Y*.09f;
     Mat col(0xffae64,WINDOW,.28f+.70f*randf(seed*9+j+56));
     if(randf(seed*2+j+773)>.18f){
        A.face(window-X*.214f-Y*.59f,window+X*.214f-Y*.59f,window+X*.214f+Y*.59f,window-X*.214f+Y*.59f,col);
        for(int k:{-1,1})A.block(window+Y*(k*.177f)+Z*.018f,X*.226f,Y*.028f,Z*.028f,tile);
     }
     A.block(window+X*.319f+Z*.039f,X*.041f,Y*(h*.49f),Z*.055f,tile);
   }
   for(int k=0;k<(row?2:1);k++){
     F r=width+.43f-k*.37f;
     V corner=p+Y*(.5f*h+k*.91f)+Z*1.93f;
     for(int i=0;i<12;i++){
       F x=-r+2*r*i/12,d=-r+2*r*(i+1)/12;
       V a=corner+X*x+Y*(.32f*powf(x/r,4)),b=corner+X*d+Y*(.32f*powf(d/r,4));
       V off=Y*.93f-Z*1.74f;
       A.face(a,b,b+off,a+off,tile);A.face(a,b,b-Y*.13f,a-Y*.13f,siding);
       A.rod(a,b,.063f,.063f,tile,5);
     }
   }
 }
 for(int row=0;row<2;row++){
   V start=V(-18.f,7.88f+row*3.37f,-6.99f+row*1.31f),end=V(18.f,7.99f+row*1.03f,-5.42f+row*.47f);
   auto cable=[&](F u){return mix(start,end,u)-Y*(sinf(pi*u)*(.54f+1.81f*row+1.31f))+Y*(.57f*cosf(u*tau*1.87f+row*2.14f));};
   A.wire(cable,65,.019f,cord,5);
   for(int j=0;j<21;j++){
     F u=(j+.46f*row)/20;
     V p=cable(u);F size=.16f+.13f*randf(j*73+row*321);
     V y=rz(Y,.16f*sinf(A.t*4+1.f*j+.8f*row)),x=cross(y,Z);
     V k=p-y*(.59f+.32f*rnd(j+17));
     F glow=.54f+.51f*randf(j+3*row);
     A.rod(p,k,.01f,.009f,cane,5);
     Mat m(j%4==1?0xff5c2d:0xffb654,WINDOW,glow);
     A.ell(k,x*size,y*(size*1.44f),Z*size,m,12,10);
     for(int i:{-1,1})A.rod(k+y*(i*size*1.27f),k+y*(i*size*1.51f),size*.54f,size*.54f,cane,8);
     A.rod(k-y*(size*1.51f),k-y*(size*2.63f),size*.11f,size*.052f,red,6);
   }
 }
}
V paint(const School& show,V p,V n,V eye,V shade,const Pix&m){
 F u=m.u,v=m.v,L=m.light;
 if(m.id==PAPER){
   // A scalloped ink pattern is wrapped around the ribs in sheet coordinates.
   F side=abs(v-.50f)*2;
   F stripe=u*14,ring=abs(stripe-roundf(stripe));
   F a=side*8.5f,cell=a-floorf(a)-.5f;
   F arc=sqrtf(max(.0f,.36f-sq(cell)));
   F r=u*12+.5f*floorf(a)+arc;
   F scales=peak((r-roundf(r))*11.5f);
   F head=1-s(.258f,.334f,u);
   F fabric=s(.0f,.94f,L);
   F ribs=abs(15*u-roundf(u*15));
   F seam=abs(16*v-roundf(v*16));
   F transmission=1-.32f*peak(ribs*7.8f)-.139f*peak(seam*8.4f);
   F cellgain=.9f+.135f*peak(ring*3.1f);
   F grain=1+.11f*paper(u*4,v*6)+.061f*paper(v*2,u*3);
   F ink=s(.23f,.82f,side+.07f*sinf(11*u));
   V tint=m.c.z<.44f?V(1.36f,.176f,.041f):V(1.22f,.504f,.065f);
   V belly(1.48f,1.04f,.49f);
   V vein=mix(belly,tint,ink);
   V color=mix(vein,V(1.29f,.29f,.078f),.4f*head)*cellgain;
   color=mix(color,V(1.24f,.873f,.337f),scales*(.74f-.67f*head));
   if(head>.5f){
      F mark=peak((u-.201f)*23)*peak((side-.341f)*12);
      color=mix(color,V(1.03f,.094f,.056f),mark*.80f);
   }
   F bulb=1.14f-.31f*sq((u-.381f)*1.55f);
   F facing=.59f+.45f*abs(dot(n,eye));
   V unlit=V(.203f,.324f,.431f)*(.62f+.32f*sat(dot(n,V(-.48f,.78f,.58f)))+.29f*scales-.11f*head);
   V distance=p-show.fish[0].b.c;
   V borrowed=V(.45f,.189f,.08f)*((1-fabric)/(1+2.31f*dot(distance,distance)));
   return (borrowed+unlit*(1-.73f*fabric)+shade*.067f+color*(L*bulb*facing))*transmission*grain;
 }
 if(m.id==FIN){
   F ridge=.82f+.17f*cosf(v*tau*8)+.046f*paper(v*3,u*2);
   V tint=mix(V(1.40f,.67f,.14f),V(1.13f,.081f,.046f),s(.19f,1.f,u));
   return (V(.124f,.22f,.31f)*(.88f-.69f*sat(L))+shade*.075f+tint*(L*(1.23f-.19f*u)))*ridge;
 }
 if(m.id==LINE)return shade*.33f+V(.39f,.107f,.067f)*L;
 if(m.id==STRING)return V(.43f,.36f,.29f)*.79f+shade*.11f;
 if(m.id==FACE)return shade*.281f+V(.185f,.230f,.31f)*(1-sat(L))+m.c*(L*.92f);
 if(m.id==LACQUER)return shade*.39f+m.c*L;
 if(m.id==BULB||m.id==WINDOW)return m.c*L;
 if(m.id==NIGHT)return mix(V(.26f,.31f,.45f),V(.043f,.031f,.123f),s(1.1f,13.f,p.y));
 V glow;
 for(auto&f:show.fish){
   V d=f.bulb()-p;F l2=dot(d,d);
   F mixin=f.light(.38f)*sat(dot(n,unit(d))+.66f);
   glow+=V(.82f,.32f,.124f)*(mixin/(1+.49f*l2)*sq(f.size));
 }
 if(m.id==GLASS)return shade+glow*.058f;
 if(m.id==BRASS&&p.z>-3.f)return shade*.76f+glow*.56f;
 return shade+glow*m.c;
}
struct Mirror{
 int w,h;
 Eye eye;
 vector<V> pixels;
 Mirror(Workshop&A):w(A.width),h(A.height),eye(A.eye),pixels(w*h){
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
     F z;pixels[x+y*w]=A.sample(2*x+1,2*y+1,z);
   }
   A.blur(pixels,1);
 }
 V sample(V p,F t)const{
   Proj at=eye.project(p);
   F ripple=.57f*sinf(17.41f*p.z+.71f*p.x+t*13)+.33f*cosf(9.13f*p.z-.98f*p.x-t*7)+.24f*sinf(29.78f*p.z+1.27f*p.x+t*17);
   F dx=.009f*sinf(p.z*8+p.x*3.66f+t*6);
   F x=clamp(.5f*at.x+w*dx,0.f,w-1.01f),y=clamp(.5f*at.y+.056f*h*ripple,0.f,h-1.01f);
   int i=int(y)*w+int(x);
   V col=mix(mix(pixels[i],pixels[i+1],x-int(x)),mix(pixels[i+w],pixels[i+w+1],x-int(x)),y-int(y));
   return V(.047f,.111f,.166f)+col*(.49f+.13f*ripple);
 }
};
void exposure(Workshop&A){
 A.lamp({0,2.77f,-.33f},{-.41f,.91f,.34f},15);
 A.ambient={.224f,.269f,.457f};A.key={.486f,.297f,.186f};A.rim={.119f,.177f,.247f};
 A.aoAmount=.37f;A.aoSize=.213f;A.rough=.072f;
 A.aperture=.0118f;A.bloom=.194f;A.fog=.009f;A.fogColor=rgb(0x283459);
 A.vignette=.289f;
}
}
void ember(Workshop&A){
 using namespace Ember;
 F t=A.t,pulse=s(.01f,.41f,t)-s(.49f,.919f,t);
 V eye(1.34f-2.43f*t,1.42f+.152f*t,14.5f),target(-.24f+.64f*pulse+.35f*t,1.32f+.795f*pulse-.27f*t,.29f);
 F width=13.34f-3.62f*pulse+.09f*t;
 School show(t);
 exposure(A);A.camera(eye,target,width);
 A.focus-=.31f;A.mirrorMaterial=WATER;
 // The canal is seen by a virtual camera under the surface. Reflected
 // silhouettes move with the same rigs and transmission clock as the lanterns.
 Workshop ref(max(128,A.width/4),max(72,A.height/4),t);
 exposure(ref);ref.camera(eye*V(1,-1,1),target*V(1,-1,1),width);
 ref.custom=[&](V p,V n,V v,V l,const Pix&m){return paint(show,p,n,v,l,m);};
 houses(ref);show.draw(ref);
 auto mirror=make_shared<Mirror>(ref);
 A.custom=[show,mirror,t](V p,V n,V v,V l,const Pix&m){
   if(m.id==WATER)return mirror->sample(p,t);
   return paint(show,p,n,v,l,m);
 };
 houses(A);show.draw(A);
 A.face({-24,0,-19},{24,0,-19},{24,0,11},{-24,0,11},Mat(0x16274b,WATER));
}
