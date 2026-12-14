// 03b. A map is bound by one edge. Integrating its tangent angle preserves
// arc length from the spine to the fore edge, including round the barrel.
#pragma once
namespace Tide {
constexpr int MAP=21, STOCK=22, GRAIN=23, LEATHER=24, SKY=25, CLOUD=26;
const Mat gilt(0xdeb260,BRASS),brass(0xbb814b,BRASS),red(0xf23728),lip(0xff7252),wine(0x8b1626);
const Mat white(0xfff6ce),sapphire(0x152942),vellum(0xece4cd,STOCK),ink(0x16354c);
struct Atlas {
 Workshop& A;
 F t;
 static constexpr int N=72,M=14,L=24;
 static constexpr F radius=3.42f,extent=5.75f;
 V boat,across;
 Atlas(Workshop& a):A(a),t(a.t){}
 F energy(F t)const{
  return .055f+.934f*s(.012f,.495f,t)-.93f*s(.642f,.997f,t)+.028f*sinf(25*t);
 }
 F boatplace() const{return .23f+.51f*s(.094f,.894f,t)+.028f*sinf(t*8.f-.86f)+.078f*peak((t-.556f)/.144f);}
 F phase(int side,F u,F z,F depth)const{
   F amp=powf(1-depth,1.10f);
   F local=t-.036f*z*.50f-.071f*depth;
   F a=.158f*(1-.98f*depth)*cosf(pi*u);
   if(side<0){
      F breakage=energy(local)*amp;
      F warp=.043f*sinf(2.f*z+1.4f*u+4.f*t)+.036f*cosf(z*3+t*9);
      return a+breakage*(4.56f*u+.081f*sinf(2*u*pi)+warp*sq(u))+.015f*amp*sinf(15*u+z-13*t);
   }
   F rise=1.f+.29f*peak((t-.53f)/.11f);
   F c=boatplace()+.059f*cosf(t*11.72f+1.32f)+.028f*(z-2.12f)+.028f*sinf(z*1.72f+t*6);
   F d=(u-c)/.248f;
   F h=amp*(.22f+.49f*(s(.19f,.58f,local)-s(.68f,1.01f,local)));
   return a-1.21f*d*expf(-.84f*d*d)*h*rise+.055f*sinf(9.4f*u-14*local+z*.78f)*amp;
 }
 V start(int side,F z,F depth)const{return V(.016f*side,.702f-.345f*depth,z);}
 V tangent(F angle,int side)const{return V(side*cosf(angle),sinf(angle),0);}
 V keel(F u,F z)const{
   V p=start(1,z,0);
   for(int i=0;i<N;i++){
     F f=min(1.f,max(0.f,u*N-i));if(f<=0)break;
     p+=tangent(phase(1,(i+.5f)/N,z,0),1)*(extent/N*f);
   }
   return p;
 }
 void paper(int side,int leaf){
   F d=F(leaf)/L;
   F e=extent+.008f*rnd(leaf*27+398);
   F r=radius+.006f*rnd(leaf*9+928);
   array<Pt,N+1> row,next;
   V caliper=Y*.0123f;
   V col=mix(rgb(0x6e9c9e),rgb(0xebe5ca),.48f+.35f*sinf(2.34f*leaf));
   if(leaf%4==1)col=rgb(0x558893);
   if(leaf%8==5)col=rgb(0x275671);
   Mat sheet=leaf==0?Mat(0xe4dcc0,MAP):Mat(col,STOCK);
   Mat sideInk=leaf%5==2?brass:Mat(0xeadbbc,EDGE);
   for(int j=0;j<=M;j++){
     F z=mix(-r,r,F(j)/M);
     V p=start(side,z,d);
     V offset=Y*.0117f;
     for(int i=0;i<=N;i++){
       F u=F(i)/N;
       F angle=phase(side,u,z,d);
       V normal(-side*sinf(angle),cosf(angle),0);
       if(i)p+=tangent(phase(side,(i-.5f)/N,z,d),side)*(e/N);
       next[i]={p,normal,u*side*extent,z};
       if(i>0&&j>0)A.quad(row[i-1],row[i],next[i],next[i-1],sheet);
       if(i>0&&(j==0||j==M)){
         V prev=next[i-1].p;
         A.face(prev,p,p-normal*.014f,prev-offset,sideInk);
       }
       if(j>0&&i==N) A.face(row[i].p,p,p-normal*.014f,row[i].p-row[i].n*.014f,sideInk);
       offset=normal*.014f;
     }
     swap(row,next);
   }
 }
 void binding(){
   for(int side:{-1,1}){
     A.block(V(side*3.f,.060f,0),X*2.973f,Y*.136f,Z*(radius+.168f),Mat(0x153547,LEATHER));
     A.block(V(side*2.892f,.276f,0),X*2.87f,Y*.083f,Z*radius,Mat(0xc8ab84,STOCK));
     A.block(V(side*3.f,.145f,0),X*2.972f,Y*.014f,Z*(radius+.176f),gilt);
     for(int i=0;i<8;i++)A.block(V(side*2.892f,.21f+.018f*i,0),X*2.878f,Y*.006f,Z*(radius+.005f),Mat(i%4?0xebddb7:0xc09666,STOCK));
     for(int corner:{-1,1}){
       V p=V(side*5.96f,.092f,corner*(radius+.147f));
       A.triangle(p+Y*.115f,p+Y*.115f-X*(side*.74f),p+Y*.115f-Z*(corner*.78f),gilt);
       A.block(p-X*(side*.351f),X*.36f,Y*.105f,Z*.049f,brass);
       A.block(p-Z*(corner*.347f),X*.05f,Y*.105f,Z*.37f,brass);
       for(int j=0;j<4;j++) A.ball(p+Z*(corner*.048f)-X*(side*(.07f+.177f*j)),.036f,gilt,9);
     }
   }
   A.rod(V(0,.111f,-radius-.12f),V(0,.111f,radius+.14f),.204f,.196f,Mat(0x153546,LEATHER),34);
   for(int j=0;j<3;j++){
     A.wire([&](F u){return V(0,.16f,radius+.163f)+around(X,Y,pi*(u+1))*(.189f+.013f*j);},26,.009f,gilt,6);
   }
   // The cloth marker wraps over the dipped fore edge and curls onto the oak.
   auto marker=[&](F u){
     if(u<.30f)return V(.034f,.722f+.01f*u,2.2f+u*4.17f);
     if(u<.58f){F f=(u-.30f)*pi/.56f;return V(.034f,.729f-.266f*(1-cosf(f)),3.451f+.265f*sinf(f));}
     if(u<.8f){F f=(u-.58f)*pi/.44f;return V(.034f,.464f-.494f*sinf(f),3.716f+.268f*(1-cosf(f)));}
     F f=(u-.8f)*5;
     return V(.034f+.52f*f*f,-.03f+.036f*sinf(f*3),3.984f+f*1.52f);
   };
   A.strip(marker,40,X*.211f,.018f,wine,red);
   for(F dx:{.021f,.185f})A.wire([&](F u){return marker(u)+V(dx,.012f,.012f);},40,.006f,gilt,5);
   for(int i=0;i<16;i++){
     V q=marker(1)+X*(i*.013f);
     A.wire([&](F u){return q+V(.099f*u+.012f*sinf(9*u+i),-.008f,.236f*u*randf(489+i));},8,.005f,red,4);
   }
 }
 void sail(){
   F u=boatplace(),z=1.84f+.38f*sinf(t*4+.54f);
   V a=keel(u-.084f,z),b=keel(u+.084f,z);
   V x=unit(b-a),up=unit(cross(Z,x));
   F yaw=.19f*sinf(t*6.3f-2.4f)-.082f;
   x=turn(x,up,yaw);
   up=turn(up,x,.064f*sinf(t*14)+.092f*sinf(t*6.6f));
   V front=cross(x,up);
   boat=keel(u,z)+up*.014f;
   across=x;
   Basis c={boat,x*1.10f,up*1.10f,front*1.10f};
   // Four corners of a single square tuck under the two folded gunwales.
   V bow=c.p(1.43f,.692f),stern=c.p(-1.401f,.64f),mast=c.p(-.092f,1.46f),nose=c.p(.715f,.105f),heel=c.p(-.70f,.075f);
   for(int side:{-1,1}){
     V w=c.p(0,.54f,.529f*side),q=c.p(0,.293f,.389f*side),low=c.p(0,.012f,.009f*side);
     A.triangle(stern,heel,q,Mat(0xc3191b));A.triangle(heel,low,q,wine);
     A.triangle(bow,nose,q,Mat(0xb60d0c)); A.triangle(nose,low,q,Mat(0xad1216));
     A.triangle(bow,w,q,red);A.triangle(stern,w,q,Mat(0xea271d));
     V p=c.p(-.03f,.632f,.19f*side);
     V l=c.p(-.861f,.39f,.121f*side),r=c.p(.90f,.406f,.153f*side);
     A.triangle(mast,p,l,Mat(0xf9492e));A.triangle(mast,p,r,Mat(0xce1317));
     A.triangle(l,p,r,wine);
     A.triangle(r,c.p(1.243f,.60f),nose,Mat(0x7f1014));A.triangle(l,c.p(-1.23f,.55f),heel,Mat(0x951a19));
     for(V tip:{bow,stern}){
       V p=w*1.0f;
       A.rod(p,tip,.016f,.006f,lip,6);
       A.rod(mix(w,q,.143f),mix(tip,q,.041f),.008f,.002f,white,6);
     }
     A.rod(mast,p,.011f,.008f,lip,7);
     A.rod(mast,l,.013f,.009f,lip,7);
     A.rod(mast,r,.012f,.008f,lip,7);
   }
   V pole=c.p(-.086f,1.813f);
   A.rod(c.p(-.086f,1.42f),pole,.016f,.009f,brass,9);
   A.ball(pole,.032f,gilt,12);
   A.grid(14,3,[&](F u,F v){
     V p=pole-x*(u*.684f)-up*(.041f+.279f*v*(1-u)+.047f*sinf(u*7-t*36)*u)+front*(.098f*u*sinf(u*6.7f-23*t));
     return Pt{p,front,u*.684f,v*.242f};
   },Mat(0xffcc58,EDGE));
 }
 void gull(V p,F amount,F beat,F turn,F tilt){
   V x=ry(X,turn),y=turn==0?Y:ry(Y,turn),z=ry(Z,turn);
   V front=z*cosf(tilt)-y*sinf(tilt);y=y*cosf(tilt)+z*sinf(tilt);z=front;
   Basis b={p,x*amount,y*amount,z*amount};
   V tip=b.p(.7f,.155f),beak=b.p(.925f,.125f),chin=b.p(.561f,-.029f),keel=b.p(-.023f,-.215f),tail=b.p(-.655f,.083f);
   for(int side:{-1,1}){
     V cheek=b.p(.602f,.051f,.133f*side),root=b.p(.194f,.064f,.132f*side),back=b.p(-.361f,.064f,.088f*side);
     A.triangle(beak,tip,cheek,brass);A.triangle(beak,chin,cheek,brass);
     A.triangle(cheek,tip,root,white);A.triangle(cheek,chin,keel,vellum);A.triangle(cheek,root,keel,white);
     A.triangle(root,keel,back,vellum);A.triangle(back,keel,tail,vellum);A.triangle(tail,back,b.p(-.89f,.195f,.381f*side),white);
     V elbow=b.p(.26f,.18f+.65f*sinf(beat),side*(.8f-.32f*sq(sinf(beat))));
     V point=elbow+b.vec(V(-.56f,.62f*sinf(beat-1)-.096f,side*.69f));
     V fold=elbow+b.vec(V(-.617f,-.113f,-.034f*side));
     A.triangle(back,root,elbow,white); A.triangle(back,fold,elbow,vellum);
     V tipInk=mix(fold,point,.368f);
     A.triangle(tipInk,elbow,point,sapphire); A.triangle(tipInk,elbow,fold,white);
     // Fine printed flight edge stays visible against the sunlit panes.
     A.rod(root,elbow,.022f*amount,.023f*amount,sapphire,5);
     A.rod(elbow,point,.023f*amount,.012f*amount,sapphire,5);
     A.ball(cheek,amount*.022f,ink,6);
   }
 }
 void flock(){
   for(int i=0;i<4;i++){
     // The birds cross the room through the bore before clearing the fore edge.
     F f=t-.314f-.073f*i;
     if(f<0)continue;
     F v=f/.325f;
     F sweep=max(0.f,(v-1.f)*2.67f);
     V p=V(.041f+.224f*sinf(v*3.2f+i*2.52f)+sweep*(3.18f+.57f*i),1.79f+.232f*v+.159f*sinf(i*5.27f-v*4)+(2.26f+.125f*i)*s(-.013f,.688f,sweep),-10.9f+14.66f*min(1.f,v)+.72f*sweep);
     F size=(.407f+.14f*randf(i+74))*s(0,.067f,f);
     if(size<.01f)continue;
     gull(p,size,t*48+1.92f*i,-1.54f+1.34f*s(.76f,1.12f,v),.31f*cosf(v*6+i));
   }
 }
};
void books(Workshop&A){
 A.face({-16,-.075f,-14},{16,-.075f,-14},{16,-.075f,8},{-16,-.075f,8},Mat(0x714331,GRAIN));
 for(int i=-6;i<=6;i++)A.block(V(0,-.079f,2.271f*i),X*14,Y*.012f,Z*.009f,Mat(0x150d0b));
 for(int j:{-1,1})for(int i=0;i<3;i++){
   V p=V(j*(8.34f+.09f*i),.457f+i*.968f,-5.66f+.3f*rnd(i+8*j));
   F a=.219f*rnd(i+6*j);
   V x=ry(X,a),z=ry(Z,a);
   Mat cloth(j==1?(i==1?0x35221c:0x153036):(i==1?0x32474c:0x47201b),LEATHER);
   A.block(p,x*3.05f,Y*.411f,z*2.26f,Mat(0xc0966b,STOCK));
   for(int k:{-1,1}){
     A.block(p+Y*(.418f*k),x*3.16f,Y*.063f,z*2.38f,cloth);
     A.block(p+Y*(.46f*k),x*3.17f,Y*.0125f,z*2.39f,gilt);
   }
   A.rod(p+z*2.09f-x*3.14f,p+z*2.09f+x*3.14f,.432f,.432f,cloth,19);
   for(int k=-3;k<=3;k++){
     F d=k*.974f;
     A.rod(p+z*2.09f-x*(d+.053f),p+z*2.09f-x*(d-.053f),.465f,.465f,gilt,16);
   }
 }
 // The leaded light is an actual aperture in the rear wall.
 A.face({-25,-6,-12},{25,-6,-12},{25,22,-12},{-25,22,-12},Mat(0x142330));
 V win(-2.8f,6.67f,-11.15f);
 A.face(win-X*9-Y*6,win+X*9-Y*6,win+X*9+Y*6,win-X*9+Y*6,Mat(0xd3eef6,SKY,1));
 for(int i=0;i<9;i++)A.block(win+X*(i*2.25f-9)+Z*.21f,X*.132f,Y*6,Z*.21f,Mat(0x292420));
 for(int i=0;i<5;i++)A.block(win+Y*(i*3.f-6)+Z*.21f,X*9,Y*.152f,Z*.21f,Mat(0x292420));
}
void compass(Workshop&A){
 V center(-4.17f,.24f,4.59f);
 A.rod(center-Y*.299f,center,.976f,.953f,gilt,54);
 A.rod(center,center+Y*.02f,.831f,.831f,sapphire,55);
 for(int i=0;i<3;i++)A.wire([&](F u){return center+Y*.033f+around(X,Z,tau*u)*(.659f+.123f*i);},62,i==2?.078f:.016f,gilt,9);
 for(int i=0;i<32;i++){
   V d=around(X,Z,tau*i/32),l=cross(d,Y);
   A.block(center+Y*.021f+d*.706f,d*(i%4?.043f:.11f),Y*.01f,l*.013f,white);
   if(i%4==0){
     V p=center+Y*.04f;
     A.triangle(p+l*.081f,p+d*(i%8?.42f:.66f),p,gilt);
     A.triangle(p-l*.081f,p+d*(i%8?.42f:.66f),p,brass);
   }
 }
 V dir=around(X,Z,-.82f+.103f*sinf(A.t*11)),tip=center+Y*.064f;
 A.triangle(tip+dir*.728f,tip+cross(dir,Y)*.086f,tip-cross(dir,Y)*.086f,red);
 A.triangle(tip-dir*.728f,tip+cross(dir,Y)*.086f,tip-cross(dir,Y)*.086f,white);
 A.ball(tip,.077f,gilt);
}
F marks(F x,F period,F radius){return 1-s(radius*.6f,radius*1.3f,abs(x-roundf(x/period)*period));}
V chart(F x,F y,V base){
 F radial=sqrtf(sq(x+2.42f)+sq(y-.81f)),a=atan2f(y-.81f,x+2.42f);
 F frame=max(abs(y)-3.10f,abs(x)-5.47f);
 V map=base;
 F boundary=sin(x*1.6f+y*.7f)+.86f*cosf(y*1.42f+x*.63f)+.187f*sinf(x*5-y*3.09f)+.076f*sinf(13*x+19*y)+.043f*sinf(29*x-19*y);
 boundary+= .38f*peak((x-3.8f)*2.11f)+.15f;
 F region=1-s(.83f,.86f,boundary);
 map=map*mix(V(.96f,.79f,.58f),V(.55f,.84f,.91f),region);
 F rule=sat(marks(y+.093f*sinf(1.22f*x+y*.63f),.107f,.012f)*.46f)*region;
 F lines=max(marks(y-.019f*x*x,.75f,.011f),marks(x+.033f*y*y,.91f,.011f));
 lines=max(lines,marks(a+1.571f,.2618f,.012f/max(.5f,radial))*.74f);
 F coast=peak((boundary-.836f)*16.f);
 map=mix(map,map*V(.28f,.41f,.49f),sat(.60f*lines+rule+.72f*coast));
 if(radial<.89f){
   F point=.151f+powf(abs(cosf(4*a)),5)*(.36f+.211f*cosf(4*a));
   F rose=radial<point?.72f+.26f*cosf(8*a):0;
   rose=max(rose,marks(radial-.785f,1,.011f)+marks(radial-.837f,1,.012f));
   map=mix(map,base*V(.29f,.27f,.23f),sat(rose));
 }
 if(frame>0)map=base;
 if(abs(frame-.028f)<.037f||abs(frame-.119f)<.012f)map=base*V(.36f,.39f,.37f);
 return map;
}
}
void tide(Workshop&A){
 using namespace Tide;
 F t=A.t,move=s(.02f,.59f,t),end=s(.70f,1.f,t);
 V eye(4.79f-3.91f*move-2.78f*end,9.12f-5.96f*move+2.35f*end,15.6f-2.6f*move);
 V target(.18f+.36f*move+1.36f*end,1.02f+1.78f*move-1.08f*end,.64f+.53f*move);
 A.camera(eye,target,14.81f-2.31f*move-1.93f*end,-.031f+.087f*move-.082f*end);
 A.lamp({0,1.9f,0},{-.62f,.92f,.34f},16);
 A.ambient={.46f,.554f,.634f};A.key={.88f,.762f,.587f};A.rim={.269f,.267f,.215f};
 A.aoAmount=.47f;A.aoSize=.22f;A.aperture=.0094f;A.bloom=.11f;
 A.rough=.055f;A.vignette=.53f;A.fog=.014f;A.fogColor=rgb(0x274454);
 A.custom=[&](V p,V n,V v,V light,const Pix&m){
   if(m.id==MAP)light=chart(m.u,m.v,light);
   if(m.id==GRAIN){
     F side=p.x+.46f*p.z;
     light*=1-.25f*s(-2.3f,-5.f,p.z)*max(marks(side,2.66f,.255f),marks(p.z+.147f*p.x,3.26f,.226f));
     F grain=m.v*17+1.32f*cosf(m.u*.81f+m.v*.17f)+.79f*sinf(m.v*14.f)*cosf(m.u*.17f);
     light*=.88f+.084f*sinf(grain)+.053f*sinf(2.27f*grain)+.016f*sinf(4.5f*grain);
   }
   if(m.id==SKY)light=mix(rgb(0xffdda2)*1.26f,rgb(0x5fa6bc),s(.32f,9.12f,p.y));
   if(m.id==STOCK||m.id==MAP){
     light+=rgb(0x7892a3)*(.119f*max(.0f,-dot(n,A.sun)));
     light*=.74f+.32f*s(.08f,.91f,abs(p.x)+p.y*.57f);
   }
   F lightband=s(-5.f,-2.7f,p.x+.42f*p.y-.25f*p.z)*s(7.1f,5.62f,p.x+.42f*p.y-.25f*p.z);
   return light*(.73f+.27f*lightband);
 };
 Atlas stage(A);
 books(A);compass(A);stage.binding();
 for(int side:{-1,1})for(int i=0;i<=(control?0:Atlas::L);i++)stage.paper(side,i);
 stage.sail();stage.flock();
 A.focus=mix(A.focus,A.eye.project(stage.boat).d,.61f)-.87f*s(.48f,.69f,t);
}
