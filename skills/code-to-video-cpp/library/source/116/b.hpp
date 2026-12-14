// Parcel Spiral • every object, even a moving wing, has the same unit pitch.
namespace town{
using C=uint32_t;
constexpr C black=0x1b2445,shadow=0x334467,sky=0x79c6de,cream=0xffefc5,white=0xfffdf3,gold=0xffb10d,red=0xdc4f38,rust=0x9b3930,
 green=0x278f84,mint=0x58baad,emerald=0x13595d,blue=0x285684,glass=0x44869e,grey=0xb4c9cc,road=0x465171,gravel=0x6d7895,peach=0xf08c51,coral=0xf16b53;
struct Corner{V q,n;};
struct Quad{V a;C col;unsigned char dir;array<uint8_t,4> masks;array<uint8_t,4> ao;};
V axes[]={X,-X,Y,-Y,Z,-Z};
V A[]={Y,Z,Z,X,X,Y},B[]={Z,Y,X,Z,Y,X};
struct Vox{
 int w,h,d,x0,y0,z0;
 vector<C> field;
 vector<Quad> faces;
 Corner corners[256];
 Vox(int x,int y,int z,int x0,int y0,int z0):w(x),h(y),d(z),x0(x0),y0(y0),z0(z0),field(w*h*d){
   for(int k=0;k<256;k++){
    V center{},n{};int count=0;
    for(int j=0;j<8;j++){
     V p={float(j&1)-.5f,float((j>>1)&1)-.5f,float((j>>2)&1)-.5f};
     if(k>>j&1)n+=-p;
     for(int b:{1,2,4})if((j&b)==0&&((k>>j)^(k>>(j+b)))&1){
       center+=p+(b==1?X:b==2?Y:Z)*.5f;count++;
     }
    }
    corners[k]={center/float(max(1,count)),norm(n)};
   }
 }
 int index(int x,int y,int z)const{return x-x0+w*(z-z0+d*(y-y0));}
 void set(int x,int y,int z,C c){
  if(unsigned(x-x0)<unsigned(w)&&unsigned(y-y0)<unsigned(h)&&unsigned(z-z0)<unsigned(d))field[index(x,y,z)]=c;
 }
 void fill(int x,int y,int z,int lx,int ly,int lz,C colour){
  for(int j=max(y,y0);j<min(y+ly,y0+h);j++)for(int k=max(z,z0);k<min(z+lz,z0+d);k++){
    int s=max(x,x0),t=min(x+lx,x0+w);
    if(t>s)fill_n(field.begin()+index(s,j,k),t-s,colour);
  }
 }
 void prepare(){
   int G=d*w;
   int step[]={1,-1,G,-G,w,-w};
   int a[]={G,w,w,1,1,G},b[]={w,G,1,w,G,1};
   for(int j=1;j<h-1;j++)for(int k=1;k<d-1;k++)for(int i=1;i<w-1;i++){
    int src=i+w*k+G*j;C c=field[src];if(!c)continue;
    V p={float(i+x0),float(j+y0),float(k+z0)};
    for(int r=0;r<6;r++){
     int g=src+step[r];if(field[g])continue;
     Quad u{};u.a=p+axes[r]*.5f;u.col=c;u.dir=r;
     for(int l=0;l<4;l++){
       int l1=l&1?1:-1,l2=l&2?1:-1;
       int f=a[r]*l1,t=b[r]*l2;
       int count=bool(field[g+f])+bool(field[g+t])+bool(field[g+f+t]);
       u.ao[l]=uint8_t(255-count*29);
       if(control){
         int base=src+min(f,0)+min(t,0)+min(step[r],0);
         int mask=0;for(int q=0;q<8;q++)mask|=bool(field[base+(q&1)+G*((q>>1)&1)+w*((q>>2)&1)])<<q;
         u.masks[l]=mask;
       }
     }
     faces.push_back(u);
    }
   }
   vector<C>().swap(field);
 }
 void render(Stage&st,V pos={},M R={},bool staticTown=false){
  for(auto&q:faces){
    V center=pos+R*q.a;
    int r=q.dir;
    V nr=R*axes[r],x=R*A[r],y=R*B[r];
    if(staticTown){
      V p=st.cam.project(center);
      if(p.z<-.99f||abs(p.x)>p.z*.5f*st.rw/st.cam.focal+8||abs(p.y)>p.z*.5f*st.rh/st.cam.focal+8){
        if(len2(center-st.center)>sq(59.f))continue;
      }
    }
    V color=rgb(q.col);
    int k=st.verts.size();
    for(int i=0;i<4;i++){
      V lp=q.a+A[r]*(i&1?.5f:-.5f)+B[r]*(i&2?.5f:-.5f);
      V p=center+x*(i&1?.5f:-.5f)+y*(i&2?.5f:-.5f);
      V n=nr;
      if(control){
       Corner c=corners[q.masks[i]];
       p+=R*c.q;n=norm(R*c.n+.14f*nr);
      }
      st.verts.push_back(Vertex{p,color*(q.ao[i]/255.f),lp,n});
    }
    int mat=staticTown?MATTE:CLOTH;
    st.faces.push_back({k,k+1,k+2,mat});st.faces.push_back({k+1,k+3,k+2,mat});
  }
 }
};
constexpr float R=34.f;
float height(float a){return 22.41f-a*4.94f-.4f*s(-.79f,.41f,a);}
float angle(int x,int z){float a=atan2f(-z,(float)x);return a< -1.23f?a+tau:a;}
float level(float x,float z,float a){
 float t=atan2f(-roundf(z),roundf(x));
 t+=roundf((a-t)/tau)*tau;
 return floorf(height(t))+.5f;
}
void building(Vox&v,int x,int z,int w,int d,int y,int seed){
 C wall=array<C,6>{coral,green,peach,cream,mint,blue}[seed%6];
 C rim=seed%2?cream:grey;
 int bottom=-37;
 v.fill(x,bottom,z,w,y-bottom,d,wall);
 for(int l=y-5;l>bottom;l-=7){
   for(int i=2;i<w-2;i+=5)for(int r:{z,z+d-1}){
    int p=r==z?-1:1;
    v.fill(x+i,l-1,r,3,4,1,black);
    v.fill(x+i,l,r,2,3,1,(seed+i+l)%3?glass:gold);
    v.fill(x+i,l-2,r+p,3,1,1,rim);
   }
   for(int i=2;i<d-2;i+=5)for(int r:{x,x+w-1}){
    int p=r==x?-1:1;
    v.fill(r,l-1,z+i,1,4,3,black);
    v.fill(r,l,z+i,1,3,2,(i+l)%4?blue:cream);
    v.fill(r+p,l-2,z+i,1,1,3,rim);
   }
 }
 v.fill(x-1,y-1,z-1,w+2,1,d+2,rim);
 v.fill(x,y,z,w,1,d,gravel);
 for(int i=0;i<2;i++){
   v.fill(x,y+1,z+i*(d-1),w,1,1,rim);v.fill(x+i*(w-1),y+1,z,1,1,d,rim);
 }
 for(int i=0;i<3;i++){
  int u=x+2+(seed*13+i*3)%(w-6),s=z+2+(seed*17+i*7)%(d-6);
  v.fill(u,y+1,s,3,3+i,3,rust);v.fill(u-1,y+3+i,s-1,5,1,5,red);v.fill(u+1,y+3+i,s+1,1,1,1,black);
 }
 if(seed%2){
   int m=x+w/2,n=z+d/2;
   for(int i=-4;i<=4;i++)for(int j=-4;j<=4;j++)if(i*i+j*j<=16){
      v.fill(m+i,y+2,n+j,1,6,1,blue);v.fill(m+i,y+3,n+j,1,1,1,sky);
      v.fill(m+i,y+8,n+j,1,4-max(abs(i),abs(j)),1,red);
   }
 }else{
   v.fill(x+3,y+1,z+5,5,3,5,grey);v.fill(x+4,y+4,z+6,3,1,3,shadow);
   v.fill(x+w-4,y+1,z+3,1,11,1,black);v.fill(x+w-4,y+9,z+3,4,2,1,red);
 }
}
Vox& map(){
 static Vox city(198,106,198,-99,-40,-99);
 if(!city.faces.empty())return city;
 for(int i=-4;i<=3;i++)for(int j=-4;j<=3;j++){
  unsigned seed=hash32(i*51+j+391)%9999;
  int x=i*23+2,z=j*23+2;
  float dis=sqrtf(sq(x+9)+sq(z+9));
  if(dis<56&&dis>19)continue;
  int y=int(7+31*rnd(seed+17));
  if(dis>55&&dis<96)y=int(-18+24*rnd(seed+59));
  if(dis<19)y=6+int(rnd(seed)*17);
  building(city,x,z,15+seed%5,14+seed%6,y,seed);
 }
 // The same cell field includes the deck, underside, raised kerbs, white lines and drains.
 for(int x=-46;x<=46;x++)for(int z=-46;z<=46;z++){
   float a=angle(x,z),r=sqrtf(float(x*x+z*z)),k=r-R;
   if(abs(k)>11.7f)continue;
   for(int j=0;j<2;j++){
     float theta=a+j*tau;if(theta>8.351f)continue;
     int y=floorf(height(theta)),i=floorf(tau*R+theta*R);
     city.fill(x,y-3,z,1,4,1,shadow);
     C c=abs(k)>.61f?road:((i%9)<5?cream:road);
     if(abs(abs(k)-7.5f)<.5f)c=cream;
     if(abs(k)>8.53f){
      c=gravel;city.set(x,y+1,z,(i/4)%2?cream:red);
      if(abs(k)>10.1f)city.set(x,y+2,z,i%12==0?gold:cream);
      if(i%13<3&&abs(k)<9.68f)city.set(x,y+1,z,black);
     }
     city.set(x,y,z,c);
     if(abs(k)>10.12f&&i%17<4&&j==0)city.fill(x,-38,z,1,y+35,1,shadow);
   }
 }
 city.fill(-97,-38,-97,194,1,194,blue);
 city.prepare();return city;
}
Vox& motor(){
 static Vox v(24,19,16,-12,-4,-8);
 if(v.faces.empty()){
  v.fill(-8,0,-4,17,2,9,gold);v.fill(-8,1,-4,15,7,9,gold);
  v.fill(-8,8,-4,10,2,9,gold);v.fill(-8,10,-3,10,1,7,cream);
  v.fill(1,3,-4,6,5,9,black);v.fill(1,8,-4,6,1,9,gold);
  v.fill(1,9,-3,5,1,7,gold);v.fill(7,1,-4,2,3,9,gold);
  v.fill(1,4,-4,5,4,9,glass);v.fill(6,4,-3,1,4,7,glass);
  v.fill(1,3,-4,1,6,9,gold);
  v.fill(8,2,-2,1,2,5,black);v.fill(9,0,-4,1,1,9,grey);
  v.fill(-9,0,-4,1,1,9,black);v.fill(-8,5,-4,9,1,9,rust);
  for(int r:{-1,1}){
    v.set(8,2,r*3,white);v.set(8,3,r*3,cream);v.set(-8,2,r*4,red);
    v.fill(4,4,r*5,1,2,1,black);
    v.fill(-6,4,r*4,6,4,1,white);
    for(int j=0;j<6;j++)v.set(-6+j,7-min(j,5-j),r*4,red);
    v.fill(2,3,r*4,2,1,1,black);
    v.fill(1,6,r*4,1,1,1,gold);
    v.set(4,7,r*4,sky);v.set(5,6,r*4,sky);
    for(int i:{-5,5})v.fill(i-2,0,r>0?3:-4,5,2,2,black);
  }
  for(int i=0;i<3;i++){v.set(6,5+i,-2+i,sky);v.set(6,5+i,-3+i,sky);}
  v.set(6,7,3,cream); v.set(6,6,2,sky);
  v.set(8,3,-1,grey);v.set(8,3,0,grey);v.set(8,3,1,grey);
  v.fill(2,9,-1,3,1,3,rust);v.fill(3,10,-1,1,1,3,red);
  v.prepare();
 }
 return v;
}
Vox& wheel(){
 static Vox v(9,9,5,-4,-4,-2);
 if(v.faces.empty()){
   for(int i=-2;i<=2;i++)for(int j=-2;j<=2;j++)if(i*i+j*j<7){
    v.fill(i,j,-1,1,1,3,(i*i+j*j<=1)?grey:black);
   }
   v.set(0,0,1,blue);v.set(0,0,-1,blue);v.prepare();
 }
 return v;
}
Vox& pigeon(){
 static Vox v(17,14,11,-8,-4,-5);
 if(v.faces.empty()){
   v.fill(-2,0,-1,5,3,3,white);
   v.fill(-1,0,-1,4,1,3,grey);
   v.fill(-5,1,-1,3,1,3,black);
   v.fill(-5,2,-1,2,1,3,blue);
   v.fill(-3,1,-1,5,2,3,cream);
   v.fill(1,2,-1,2,3,3,emerald);
   v.fill(1,4,-1,3,2,3,blue);
   v.fill(2,6,-1,2,1,3,blue);
   v.set(3,5,1,black);v.set(3,5,-1,black);
   v.fill(4,4,0,2,1,1,peach);
   v.set(0,-1,1,red);v.set(0,-1,-1,red);
   v.set(1,-1,1,peach);v.set(1,-1,-1,peach);v.prepare();
 }
 return v;
}
Vox& wing(int span){
 // Index the six stages of the feather fan by occupied rows. Overlapping
 // primaries disappear into the folded stack one voxel at a time.
 static array<Vox,7> fan={Vox(14,7,13,-8,-3,-2),Vox(14,7,13,-8,-3,-2),
  Vox(14,7,13,-8,-3,-2),Vox(14,7,13,-8,-3,-2),Vox(14,7,13,-8,-3,-2),
  Vox(14,7,13,-8,-3,-2),Vox(14,7,13,-8,-3,-2)};
 Vox& v=fan[span-2];
 if(v.faces.empty()){
  for(int j=0;j<=span;j++){
    int x=j<2?-2:j<4?-3:j<7?-4:-5;
    C c=j<2?white:j<4?grey:j<6?white:j<7?blue:black;
    v.fill(x,0,j,j<=5?5:10-j,1,1,c);
  }
  v.prepare();
 }
 return v;
}
Vox& folded(){
 static Vox v(12,8,7,-7,-3,-3);
 if(v.faces.empty()){
  v.fill(-3,1,0,5,1,1,grey);v.fill(-3,0,0,4,1,1,blue);v.fill(-4,0,0,2,1,1,black);v.prepare();
 }
 return v;
}
V radial(float t){return {cosf(t),0,-sinf(t)};}
V route(float t){return radial(t)*R+Y*height(t);}
struct Deck{V base;M R;};
Deck drive(Stage&d,float theta){
 V center=route(theta);
 M Q=ry(theta+pi*.5f);
 V P[4];float heights[4];int c=0;
 for(int i:{-1,1})for(int j:{-1,1}){
   V p=center+Q*V{5.f*i,0,4.36f*j};
   float y=level(p.x,p.z,theta);
   // The suspension follows the support polygon of each rotating pixel tyre.
   float phase=-theta*R/2.546f;
   float lift=2.1f;
   M spin=rz(phase);
   for(float a:{-1.f,1.f})for(float b:{-1.f,1.f})for(int k=0;k<2;k++){
     V q=spin*V{(k?2.5f:1.5f)*a,(k?1.5f:2.5f)*b,0};
     V g=p+Q*q;lift=max(lift,level(g.x,g.z,theta)-y-q.y);
   }
   p.y=y+lift;P[c]=p;heights[c++]=p.y;
   wheel().render(d,p,Q*spin);
 }
 V floor=(P[0]+P[1]+P[2]+P[3])*.25f;
 float angle=atanf((heights[2]+heights[3]-heights[0]-heights[1])*.05f);
 M B=Q*rz(angle)*rx(.013f*sinf(theta*12));
 motor().render(d,floor+B.y*.417f,B);
 return {floor+B.y*.417f,B};
}
void birds(Stage&d,float theta,Deck deck){
   float f=d.frame;
   float a=.028f;
   V post=radial(a)*(R-10.1f);
   post.x=roundf(post.x);post.z=roundf(post.z);
   float kerb=(R-sqrtf(sq(post.x)+sq(post.z)))>10.1f?2.f:1.f;
   post.y=level(post.x,post.z,a)+kerb;
   float height=11-kerb;
   d.box(MATTE,post+Y*(height*.5f),{.5f,height*.5f,.5f},rgb(black));
   d.box(MATTE,post+Y*(height-.5f),{2.5f,.5f,2.5f},rgb(red));
   d.box(MATTE,post+Y*(height-1.5f),{1.5f,.5f,1.5f},rgb(cream));
   V perch=post+Y*(height+1.5f);
   float rise=s(15,33,f),hang=pulse(20,47,69,102,f);
   float travel=s(31,102,f);
   float drop=s(84,103,f);
   float tuck=pulse(13,25,95,107,f);
   float phase=.373f*(f-25);
   float wingBeat=.283f+.859f*cosf(phase);
   float up=3.84f*rise+2.15f*hang-.681f*hang*sinf(phase);
   M Q=ry(theta+pi*.5f);
   V foot=deck.base+deck.R*V{-3.72f,12.f,0};
   V track=route(theta)+Q*V{14.f+5.f*hang-21.f*travel,15.226f+up,-7.4f+9.7f*travel};
   V p=mix(mix(perch,track,rise),foot,drop);
   float heading=mix(a+pi*.5f+.069f,theta+pi*.5f,rise)-.294f*hang-.377f*s(119,138,f);
   M B=ry(heading)*rz(.187f*pulse(14,25,33,44,f)-.089f*hang+.118f*pulse(85,96,99,105,f));
   if(f>=84){
      M final=deck.R*ry(-.377f*s(119,138,f));
      B=orient(mix(B.z,final.z,drop),mix(B.y,final.y,drop));
   }
   pigeon().render(d,p,B);
   for(float side:{-1.f,1.f}){
     V hinge=p+B*V{-.051f,1.42f,1.948f*side};
     if(tuck<.202f)folded().render(d,hinge,B);
     else{
      float lift=mix(-.081f,wingBeat,tuck);
      wing(clamp(int(1.041f+7.49f*tuck),2,8)).render(d,hinge,B*ry(-1.51f*side*(1-tuck))*rx(-lift*side)*M{X,Y,Z*side});
     }
   }
}
}
V bSky(Stage&d,float x,float y){
 V r=d.ray(x,y);
 return mix(rgb(0xffe5ba),rgb(0x55cce6),s(-.28f,.27f,r.y));
}
V bShade(Stage&d,int m,V p,V n,V eye,V c,V uv,int x,int y,float z){
 float a=dot(n,d.lamp);float sh=a>.0f?d.shade(p,n):0;
 V light=V{.612f,.667f,.751f}+V{.126f,.124f,.111f}*n.y+V{.724f,.589f,.331f}*(sat(a)*sh);
 V lit=c*light;
 return mix(lit,rgb(0x8dd6ec),s(7,119,z-d.focus)*.743f);
}
void bScene(Stage&d){
 using namespace town;
 float f=d.frame,u=s(8,61,f),v=s(81,138,f),t=-.661f+f*.0263f;
 V p=route(t),T=ry(t+pi*.5f).x,N=radial(t);
 V target=p+Y*(11.1f-6.335f*u+4.879f*v+3.22f*pulse(19,33,47,73,f))+T*(3+9*u-18*v-4.7f*pulse(56,79,87,114,f))-N*(16.5f*u-13.5f*v);
 V eye=p+N*(18+34*u-17*v)+Y*(6+24*u-12*v)+T*(31-13*u+1*v);
 d.view(eye,target,62.62f+63.13f*u-59.8f*v,p,6,.013f-.113f*u+.073f*v);
 d.sun({.683f,1.2f,.22f},p,104);d.softness=.029f;d.keep=11;
 d.bloom=.041f;d.vignette=.187f;d.exposure=1.057f;d.grain=.69f;
 map().render(d,{},{},true);
 for(int i=-5;i<=5;i++)for(int j=-5;j<=5;j++)if(abs(i)==5||abs(j)==5){
  int h=hash32(181*i+411*j)%47+3;
  V p={float(i*22),.5f*(h-40),float(j*22)};
  V c=rgb(array<C,4>{peach,emerald,blue,glass}[h%4]);
  d.box(MATTE,p,{9.5f,.5f*(h+40),9.5f},c);
  d.box(MATTE,p+Y*(.5f*(h+40)),{10.5f,1,10.5f},rgb(cream));
  d.box(MATTE,p+Y*(.5f*(h+40)+3),{6.5f,3,5.5f},rgb(red));
  for(int k=h-5;k>=-11;k-=7)for(int n=-1;n<=1;n++){
     if(abs(i)==5)d.box(MATTE,{i*22.f-copysignf(9.5f,i),float(k),j*22.f+5*n},{.5f,2,1.5f},rgb(sky));
     if(abs(j)==5)d.box(MATTE,{i*22.f+5*n,float(k),j*22.f-copysignf(9.5f,j)},{1.5f,2,.5f},rgb(sky));
  }
 }
 Deck deck=drive(d,t);birds(d,t,deck);
}
void bFinish(Stage&d){}
