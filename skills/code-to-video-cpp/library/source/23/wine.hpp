#pragma once
// A café assembled from clipped volumes. Every triangle is clipped in object
// space, then viewed at its slice's elevation. Keep the cut datum shared.
struct Wine {
 Paint &p;float f;
 V black=rgb(0x112e2d),emerald=rgb(0x006351),jade=rgb(0x218887),foam=rgb(0xfaffca),chart=rgb(0xc6d85b),green=rgb(0x62af75),gold=rgb(0xfaba35),red=rgb(0xe34a23),ruby=rgb(0xa92032),plum=rgb(0x48182f),ink=rgb(0x152932),ice=rgb(0xbde7c0),teal=rgb(0x366c5a);
 Wine(Paint &p,float t):p(p),f(t*143){}
 float bias=.19f,pan=0,zoom=1;
 float edge[7]={-20,-1.26f,-.448f,-.104f,.317f,1.267f,20};
 float slope[7]={0,-.364f,.084f,-.309f,.412f,-.323f,0};
 float elevation[6]={.238f,.696f,-.154f,.28f,.54f,.173f};
 float hue[6]={.82f,.97f,1.11f,.97f,1.19f,.91f};
 float cut(V a){return a.x+.19f*(a.y-.52f)+bias*a.z;}
 V screen(V a,int zone){
  float u=cut(a),theta=p.control?.31f:elevation[zone];
  float v=a.y-.679f,z=a.z;
  // Hinge each view about the height of the glass rim.
  float y=(.32f+.68f*cosf(theta))*v-sinf(theta)*z;
  float d=sinf(theta)*v+cosf(theta)*z;
  return {p.hoff+(u+pan-.09f)*zoom,p.voff-(y-.033f*u)*zoom,1/(6.8f-d)};
 }
 void draw(int zone,V a,V b,V c,V dye){
  float t=p.control?1:hue[zone];
  V n=unit(cross(b-a,c-a));
  V light=dye*(.94f+.078f*fabsf(dot(n,p.key)))*t;
  p.draw({screen(a,zone),light},{screen(b,zone),light*.98f},{screen(c,zone),light*1.012f});
 }
 float side(V a,int j){return cut(a)+slope[j]*(a.y-.623f)-edge[j];}
 int half(V *v,int n,V *out,int threshold,bool keepPositive){
  if(n<3)return 0;
  int m=0;V a=v[n-1];float x=side(a,threshold);
  for(int j=0;j<n;j++){
   V b=v[j];float y=side(b,threshold);
   if((x<0)!=(y<0))out[m++]=mix(a,b,x/(x-y));
   if((y>=0)==keepPositive)out[m++]=b;
   a=b;x=y;
  }
  return m;
 }
 void tri(V a,V b,V c,V col){
  V src[3]={a,b,c};
  if(p.control){draw(3,a,b,c,col);return;}
  for(int j=0;j<6;j++){
   float x=side(a,j),y=side(b,j),z=side(c,j);
   float q=side(a,j+1),r=side(b,j+1),s=side(c,j+1);
   if(max({x,y,z})<0||min({q,r,s})>=0)continue;
   bool l=min({x,y,z})>=0,h=max({q,r,s})<0;
   if(l&&h){draw(j,a,b,c,col);continue;}
   V temp[7],poly[7];int n=half(src,3,temp,j,true);n=half(temp,n,poly,j+1,false);
   for(int i=2;i<n;i++)draw(j,poly[0],poly[i-1],poly[i],col);
   if(!l){
    V verts[3];int found=0;
    for(int i=0;i<n&&found<2;i++)if(fabsf(side(poly[i],j))<1e-5f)verts[found++]=poly[i];
    if(found==2){
     V dye=mix(col,teal,.42f)*.86f;
     SVert l0={screen(verts[0],j-1),dye},l1={screen(verts[1],j-1),dye};
     SVert h0={screen(verts[0],j),dye},h1={screen(verts[1],j),dye};
     p.draw(l0,l1,h0);p.draw(l1,h0,h1);
    }
   }
  }
 }
 void quad(V a,V b,V c,V d,V col){
  tri(a,b,c,col);tri(c,d,a,col*.985f);
 }
 void band(V a,V b,float r,V col){
  V d=unit(b-a),x=normal(d)*r,y=cross(d,x);V old=x;
  for(int i=1;i<=6;i++){
   V u=x*cosf(i*TAU/6)+y*sinf(i*TAU/6);
   quad(a+u,a+old,b+old,b+u,col);old=u;
  }
 }
 template<class Fn>void path(int n,Fn fn,float r,V dye){
  V a=fn(0.f);
  for(int j=1;j<=n;j++){V b=fn(j/float(n));band(a,b,r,dye);a=b;}
 }
 void disc(V o,V x,V y,V c,int n=28){
  V a=o+x;for(int j=1;j<=n;j++){V b=o+x*cosf(j*TAU/n)+y*sinf(j*TAU/n);tri(o,a,b,c);a=b;}
 }
 void ring(V o,V x,V y,float r,V c,int n=31){
  path(n,[&](float t){return o+x*cosf(t*TAU)+y*sinf(t*TAU);},r,c);
 }
 void tube(Pose R,float a,float b,float ra,float rb,V tint,int n=21,bool glass=false){
  auto pti=[&](int i,float h,float r){return R(r*cosf(i*TAU/n),h,r*sinf(i*TAU/n));};
  for(int j=0;j<n;j++){
   if(glass&&j%5==0)continue;
   V dye=tint*(.64f+.35f*wave(TAU*j/n*2+.81f))+(j%9==2?.21f:0)*ice;
   if(glass&&j%6==3)dye=foam;
   V v0=pti(j,a,ra),v1=pti(j+1,a,ra),v2=pti(j+1,b,rb),v3=pti(j,b,rb);
   tri(v0,v1,v2,dye);tri(v0,v2,v3,dye*.91f);
  }
 }
 void gem(V o,V x,V y,V z,V dye,int n=9){
  auto point=[&](int i,float t){return o+(x*cosf(i*TAU/n)+z*sinf(i*TAU/n))*cosf(t)+y*sinf(t);};
  for(int j=0;j<5;j++)for(int i=0;i<n;i++){
   float a=PI*(j*.2f-.5f),b=a+.2f*PI;
   quad(point(i,a),point(i+1,a),point(i+1,b),point(i,b),dye*(.63f+.106f*j+.092f*sinf(i)));
  }
 }
 void cafe(){
  p.clear(black);
  // Opaque folded canopy panels and the bottle-green wall.
  for(int j=-6;j<7;j++){
   float x=j*.489f;
   V a={x,-1.08f,-1.33f},b={x+.429f,2.41f,-1.33f};
   quad(a,b,b+.493f*X,a+.492f*X,j%2?emerald:teal);
   band(a,b,.022f,chart);
   for(int i=0;i<11;i++){
    V u=mix(a,b,i*.106f)+.22f*X+.062f*Z;
    quad(u-X*.144f,u+Y*.177f,u+X*.144f,u-Y*.177f,j%2?jade:black);
   }
  }
  for(int i=-4;i<=4;i++){
   V a={i*.612f,.636f,-.934f},b=a+Y*.876f;
   band(a,b,.021f,black);
   quad(a,b,b+.588f*X,a+.588f*X,i%2?green:teal);
   band(a- .044f*X,b+.519f*X,.028f,ice);
   band(a+.192f*X,b+.592f*X,.009f,chart);
   band(a+.119f*Y,b+.123f*X,.009f,jade);
  }
  for(float t:{-.75f,-.54f,.681f,.783f}){
   band({-3,t,-.816f},{3,t,-.816f},.039f,black);
   band({-3,t+.026f,-.799f},{3,t+.026f,-.799f},.011f,gold);
  }
  for(int j=-5;j<7;j++){
   float x=j*.405f;
   Pose B=Pose{{x,.112f,-.776f}};
   tube(B,0,.334f,.087f,.095f,j%2?emerald:plum,10);
   tube(B,.334f,.419f,.095f,.032f,green,10);
   tube(B,.417f,.576f,.033f,.033f,black,10);
   tube(B,.492f,.573f,.037f,.042f,j%2?gold:red,11);
   tube(B,.181f,.269f,.098f,.103f,j%2?foam:chart,11);
  }
  // Oblique checks on the marble slab.
  for(int i=-9;i<9;i++)for(int j=-3;j<9;j++){
   V a={i*.326f+.124f*j,-.028f,j*.327f};
   V x=X*.328f,y=Z*.329f+X*.124f;
   quad(a,a+x,a+x+y,a+y,(i+j)%2?rgb(0x8cc17c):rgb(0xcee198));
   band(a,a+x,.0038f,teal);
  }
  Pose plate=Pose{{-1.232f,.033f,.509f}};
  disc(plate.o,X*.511f,Z*.396f,teal);
  ring(plate.o,X*.513f,Z*.396f,.013f,foam);
  for(int j=0;j<21;j++){
   U k=j*31;V a=plate.o+V(.282f*sn(k),.093f+.111f*rnd(k+3),.241f*sn(k+4));
   gem(a,X*.079f,Y*.091f,Z*.078f,j%4?plum:ruby,8);
  }
  for(int j=0;j<2;j++){
   Pose orange=Pose{{-.742f+.19f*j,.161f+.051f*j,.707f+.077f*j}}.turn(X,.261f*j).turn(Z,.487f*j);
   gem(orange.o,orange.x*.181f,orange.y*.174f,orange.z*.164f,gold);
   V a=orange.o+orange.z*.117f;
   disc(a,orange.x*.149f,orange.y*.146f,red,14);
   ring(a,orange.x*.146f,orange.y*.148f,.011f,foam,17);
   for(int i=0;i<8;i++)band(a+Z*.006f,a+orange.x*(.147f*cosf(i*PI/4))+orange.y*(.147f*sinf(i*PI/4)),.005f,foam);
  }
 }
 void bottle(){
  float hit=pulse(29,3,f);
  Pose B=Pose{{-1.091f,0,.011f}}.turn(Z,-.224f-.036f*hit+.008f*sinf(.411f*f));
  disc({-1.013f,.002f,.07f},X*.395f,Z*.209f,teal);
  tube(B,0,.114f,.215f,.239f,black);
  tube(B,.114f,.702f,.239f,.239f,emerald);
  tube(B,.699f,.807f,.239f,.186f,emerald);
  tube(B,.807f,.927f,.186f,.087f,green);
  tube(B,.926f,1.086f,.087f,.083f,emerald);
  tube(B,1.024f,1.191f,.089f,.087f,gold);
  tube(B,1.191f,1.223f,.103f,.101f,jade);
  disc(B(0,1.223f,0),B.x*.082f,B.z*.082f,black);
  ring(B(0,1.223f,0),B.x*.095f,B.z*.095f,.011f,foam);
  tube(B,.229f,.576f,.244f,.244f,foam);
  for(float u:{.23f,.266f,.541f,.576f})ring(B(0,u,0),B.x*.246f,B.z*.246f,.008f,gold);
  V logo=B(0,.402f,.25f);
  disc(logo,B.x*.109f,B.y*.119f,ruby,9);
  quad(logo-B.x*.073f+B.z*.007f,logo+B.y*.091f+B.z*.007f,logo+B.x*.073f+B.z*.007f,logo-B.y*.089f+B.z*.007f,gold);
  for(int j=0;j<5;j++){
   V a=B(-.135f+j*.009f,.664f,.211f);
   band(a,a+B.y*(.091f-.009f*j),.003f,foam);
  }
  // The cork is seated until pressure wins.
  V mouth=B(0,1.223f,0);
  float t=sat((f-27)/33),u=sat((f-60)/28),v=sat((f-88)/27);
  V c=mix(mouth+B.y*(.056f+.031f*ease(3,21,f)+.012f*sinf(.616f*f)),V(-.337f,.717f,.086f),t)+Y*.371f*bell(t);
  if(f>60)c=mix(V(-.337f,.717f,.086f),V(.291f,.116f,.492f),u)+Y*(.293f*bell(u));
  if(f>88)c+=V(.471f*v,.158f*bell(v),.131f*v);
  float after=ease(115,142,f);c+=X*.164f*after;
  Pose cork=Pose{c}.turn(Z,-.234f-5.89f*t-4.42f*u-4.44f*v-1.19f*after).turn(X,-2.14f*t-2.57f*u-.16f*after);
  tube(cork,-.098f,.033f,.066f,.072f,rgb(0xbe7636),12);
  tube(cork,.029f,.117f,.108f,.104f,gold,15);
  for(float s:{-1.f,1.f}){
   V x=cork(0,s>0?.118f:-.1f,0);
   disc(x,cork.x*(s>0?.101f:.065f),cork.z*(s>0?.101f:.065f),s>0?foam:red,13);
   ring(x,cork.x*.051f,cork.z*.051f,.009f,plum,13);
  }
  for(int i=0;i<73;i++){
   U k=93*i;
   float a=(f-26-9*rnd(k))/24;
   if(a<=0)continue;
   V q=mouth+V(.24f+.76f*sn(k+1),1.54f+.803f*sn(k+2),.617f*sn(k+4))*a-Y*(3.33f*a*a);
   float r=(.004f+.018f*rnd(k+5))*ease(1.17f,.76f,a);
   if(q.y>0&&r>.001f)gem(q,X*r,Y*r*(1.5f+a),Z*r,i%4?foam:gold,6);
  }
 }
 void glass(int j){
  float u=max(0.f,f-(60+7*j)),turn=1.428f*sq(sat(u/18));
  if(u>18)turn=1.428f-.137f*expf(-.146f*(u-18))*fabsf(sinf(.573f*(u-18)));
  float x=-.154f+j*.506f,z=.026f-j*.009f;
  Pose A=Pose{{x+.119f,.0f,z}}.turn(Z,-turn).translate({-.119f,0,0});
  disc({x+.214f*turn,-.009f,z+.037f},X*(.174f+.182f*turn),Z*.131f,teal);
  disc(A.o,A.x*.131f,A.z*.123f,jade);
  ring(A.o,A.x*.132f,A.z*.13f,.011f,foam);
  tube(A,0,.081f,.103f,.021f,ice,10);
  tube(A,.077f,.389f,.022f,.019f,ice,9);
  band(A(.017f,.013f,.017f),A(.018f,.395f,.019f),.007f,foam);
  tube(A,.339f,.422f,.027f,.12f,ice,17,true);
  tube(A,.422f,.491f,.119f,.184f,jade,19,true);
  tube(A,.49f,.649f,.183f,.219f,ice,19,true);
  V lip=A(0,.651f,0);
  ring(lip,A.x*.221f,A.z*.219f,.015f,ink);
  ring(lip+A.y*.012f,A.x*.218f,A.z*.217f,.0091f,foam);
  ring(A(0,.496f,0),A.x*.187f,A.z*.183f,.005f,foam);
  V pigment=j==1?gold:ruby;
  if(u<24){
   float ht=.579f-.213f*ease(9,24,u);
   disc(A(0,ht,0),A.x*(.195f-.123f*ease(11,24,u)),A.z*(.194f-.123f*ease(11,24,u)),pigment);
   tube(A,.393f,ht,.073f,.211f-.148f*ease(11,24,u),pigment,19);
  }
  for(int i=0;i<7;i++){
   float t=i*.408f+.213f;
   V a=A(.205f*cosf(t),.597f,.208f*sinf(t)),b=A(.143f*cosf(t),.452f,.149f*sinf(t));
   band(a,b,.007f,i%2?foam:teal);
  }
  // Liquid follows the rim before release, landing in oblique puddles.
  for(int i=0;i<39;i++){
   U k=1911*j+511*i;
   float start=9+9*rnd(k+3),t=(u-start)/24;
   if(t<0)continue;
   float a=-1.428f*sq(start/18);
   V launch=V(x+.119f,0,z)+rotZ(V(.092f,.597f,.146f*sn(k+7)),a);
   float vy=.67f+1.062f*sn(k+37),fall=(vy+sqrtf(vy*vy+17.2f*launch.y))/8.6f;
   float d=min(t,fall);
   V g=launch+d*V(.119f+.607f*sn(k+53),vy,.737f+.611f*sn(k+17))-Y*(4.3f*d*d);
   float r=.009f+.033f*rnd(k+71),hit=ease(fall,fall+.61f,t);
   gem(g+Y*.015f,X*r*(1+.84f*hit),Y*r*(1.49f-1.36f*hit),Z*r*(1+.31f*hit),i%4?pigment:red,6);
  }
 }
 void shoot(){
  p.camera({0,1.34f,5},{0,.55f,0},32);
  bias=.15f+.051f*sinf(.021f*f);pan=.18f-.311f*ease(39,113,f);
  zoom=p.h*(.467f+.018f*pulse(47,30,f));
  p.key=unit(V(-.64f,.55f,.39f));
  cafe();bottle();for(int j=0;j<3;j++)glass(j);
  p.varnish(.036f);p.print(.061f,.119f,.006f);
 }
};
