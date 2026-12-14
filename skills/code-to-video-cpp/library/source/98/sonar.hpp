// Two side-looking sound heads above a silted playground.
#pragma once
namespace sonar{
enum{SILT,MUD,RIM,SPOKE,TYRE,ENAMEL,RUST,GROWTH,CABLE};
Ink metal(0xeab366,RIM),wire(0xe9a677,SPOKE),rubber(0x5c6a6b,TYRE),paint(0xd57c54,ENAMEL),iron(0x815951,RUST),weed(0x476d78,GROWTH);
float sand(float x,float z){
   float p=9*z+1.85f*x+2.65f*noise(.61f*x,.781f*z);
   return .027f*sinf(p)+.008f*sinf(2*p)+.086f*fbm(.82f*x,.82f*z,4)+.008f*noise(x*14,z*14);
}
void bike(Press&s,Basis b){
 auto P=[&](float x,float y,float z=0){return b.at(x,y,z);};
 auto wheel=[&](V c,float r,float width,bool front){
   s.tor(c,b.x,b.y,r-width,width,rubber,76,15);
   for(float k:{-1.f,1.f}){
     V z=c+b.z*(.46f*width*k);
     s.tor(z,b.x,b.y,r-width*1.81f,.019f,metal,57,7);
     s.tor(z,b.x,b.y,r-width*2.11f,.012f,paint,57,7);
     for(int j=0;j<(front?17:11);j++){
       float t=tau*j/(front?17:11);
       V a=b.dir(xy(t)),d=b.dir(xy(t+k*.63f));
       s.rod(z+d*.051f,z+a*(r-2*width),.0065f,wire,6,false);
     }
   }
   s.tube(c-b.z*.113f,c+b.z*.113f,.076,.076,metal,22);
   for(int j=0;j<(front?36:21);j++){
     float t=j*tau/(front?36:21);V dir=b.dir(xy(t)),v=b.dir(xy(t+pi*.5f));
     s.block(c+dir*(r-.008f),v*.012f,dir*.011f,b.z*width*.62f,rubber);
   }
 };
 V front=P(.69,.524),rear=P(-.768,.297);
 wheel(front,.576f,.068f,true);
 s.rod(rear-b.z*.592f,rear+b.z*.592f,.052,iron,16);
 s.tube(P(-.69,.348,-.53),P(-.69,.348,.53),.047,.047,paint,16);
 s.cushion(b.shift({-.702f,.411f,0}),{.251,.047,.942},.018,paint);
 for(float side:{-1.f,1.f}){
   wheel(rear+b.z*.524f*side,.327f,.053f,false);
   V k=P(.69,.534,.119*side);
   s.cord(k,k+V(0,.396,0),P(.531,1.123,.146*side),P(.524,1.176,0),.034,.039,paint,23,10,b.z);
   s.tube(k,k+b.z*.095f*side,.04,.043,wire,12);
   V a=k+b.z*.098f*side,e=a+b.dir(V(.142,.153,0))*side;
   s.rod(a,e,.023,metal);
   s.box(b.shift(b.inv(e)+Z*(.056f*side)),O,V(.148,.064,.143),rubber);
   s.rod(e,e+b.z*.147f*side,.013,metal);
   s.cord(P(-.75,.354,.4*side),P(-.556,.398,.399*side),P(-.41,.592,.124*side),P(-.283,.73,0),.034,.045,paint,19,8,b.z);
 }
 s.cord(P(-.757,.393),P(-.443,.889),P(-.112,.923),P(.528,1.069),.069,.058,paint,28,12,b.z);
 s.rod(P(-.352,.668),P(-.42,.982),.049,metal,18);
 s.oval(P(-.443,1.018),b.x*.248,b.y*.066,b.z*.216,rubber,25,12);
 s.oval(P(-.32,1.041),b.x*.207,b.y*.051,b.z*.131,rubber,25,12);
 V p=P(.525,1.086),q=P(.406,1.604);
 s.tube(p,q,.055,.041,paint,18);s.tube(p,mix(p,q,.387f),.083,.071,metal,19);
 for(float side:{-1.f,1.f}){
   V g=q+b.z*(.414f*side)+b.y*.029f;
   s.cord(q,q+b.z*.315f*side,g-b.x*.023f,g-b.x*.162f,.031f,.031f,metal,17,9,b.y);
   V k=g-b.x*.14f;
   s.tube(k,k-b.x*.206f,.049,.058,rubber,18);
   for(int j=0;j<7;j++)s.tor(k-b.x*(.031f*j),b.y,b.z,.054,.007,metal,18,6);
   // Two trailing grip tassels slowly settle into the water.
   for(int j=0;j<4;j++){
      V h=k-b.x*.19f+b.y*.021;
      s.cord(h,h-b.x*.26f+b.y*(.15f*signedf(j)),h-b.x*.39f-b.y*.13f+b.z*.09f*side,h-b.x*(.48f+j*.067f)+b.y*(.06f*j-.153f)+b.z*(.06f*j*side),.012,.006,wire,20,6,b.z);
   }
 }
 s.oval(q+b.y*.084f,b.x*.103f,b.y*.074f,b.z*.103f,metal,24,14);
 s.tor(q+b.y*.05f,b.x,b.z,.103,.012,wire,24);
 // An empty flared basket with a real open weave.
 Basis basket=b.shift({.735f,1.192f,0});
 for(int i=0;i<8;i++){
   float t=i/7.f;s.tor(basket.at(0,t*.311f),b.x,b.z*1.23f,.169f+.066f*t,i==7?.019f:.011f,iron,36,6);
 }
 for(int i=0;i<15;i++){
   V a=b.dir(xz(i*tau/15)*V(1,0,1.23));
   s.rod(basket.p+a*.171f,basket.at(0,.311)+a*.238f,.011,metal,7);
 }
 s.rod(P(.526,1.265),P(.616,1.292),.054,metal);
}
void ground(Press&s){
 s.patch(292,238,Ink(0x957b56,SILT),[](float u,float v){float x=(u-.5f)*16,z=(v-.5f)*13;return V(x,sand(x,z),z);});
 for(int i=0;i<1478;i++){
   float x=7.4f*signedf(i+355),z=6.1f*signedf(i+77),r=.015f+.076f*pow4(randf(i+848));
   V p={x,sand(x,z)-.12f*r,z};
   s.ball(p,V(1.14,.6f+.54f*randf(i),.83)*r,Ink(0x946747,MUD),6,4,false);
 }
 for(int i=0;i<32;i++){
   float x=5.8f*signedf(i+72),z=4.93f*signedf(i+215);
   if(abs(z)<1.4f&&x>-3.2f)continue;
   V p={x,sand(x,z)-.039f,z};
   for(int j=0;j<8;j++){
     float h=.105f+randf(j,i)*.356f;
     V n=xz(j*2.399f);
     s.cord(p,p+n*.09f+Y*h*.37f,p+X*.08f+Y*h*.84f,p+n*.107f+Y*h+X*.13f,.025,.004,weed,9,5);
   }
 }
 for(int j=0;j<7;j++){
   V p={-4.917f+.369f*j,0,-2.71f};
   s.patch(6,20,iron,[&](float t,float u){
      V d=Y*sinf(u*pi)+Z*cosf(u*pi);
      return p+d*(.721f+.031f*cosf(t*tau))+X*.031f*sinf(t*tau);
   },true);
 }
 for(float k:{-1.f,1.f})s.rod({-4.98,.43f,-2.71f+k*.571f},{-2.656,.43f,-2.71f+k*.571f},.025f,metal);
 // Sand swallows part of a broken swing.
 for(float x:{1.24f,3.41f}){
   for(float v:{-1.f,1.f})s.tube({x,-.11f,-3.76f+.47f*v},{x+.13f,1.69f,-3.76f},.049,.039,iron,9);
 }
 s.rod({1.24f,1.677f,-3.76f},{3.61f,1.677f,-3.76f},.047,iron);
 for(float x:{1.9f,2.61f})s.cord({x,1.677f,-3.76f},{x,1.22f,-3.718f},{x,.83f,-3.7f},{x,.377f,-3.724f},.013,.013,wire,16,5);
 s.box({2.255f,.377f,-3.724f},V(.772,.071,.251),rubber);
 Basis mount=Basis{{-2.187f,.0f,.083f}}.yaw(.326f);
 auto height=[&](float x,float z){V p=mount.at(x,0,z);return sand(p.x,p.z);};
 float a=height(.69f,0)+.047f,b=height(-.768f,.524f)+.025f,c=height(-.768f,-.524f)+.025f;
 mount.p.y=mix(a,.5f*(b+c),.69f/1.458f);
 bike(s,mount.roll(atanf((a-.5f*(b+c))/1.458f)).pitch(atanf((c-b)/1.048f)));
 s.patch(135,23,Ink(0x957b56,SILT),[](float u,float v){float x=(u-.5f)*16,z=-6.5f-v*8;return V(x,sand(x,z),z);});
}
struct Head{
 V normal,dir,along;
 Raster map{1,1};
 float power;
 Head(V v,float strength):power(strength){dir=unit(v);normal=unit(V(v.x,0,v.z));along=cross(normal,Y);}
 void scan(const Press&s){
   Sun src{dir,{0,0,0},14.5f,2392,.006f};
   Camera cam;cam.look({0,4,2},{0,0,0});
   map.draw(s,cam,src);
 }
 float read(Sample a,float gain)const{
   V n=a.n,p=a.p;
   float hit=control?1.f:map.shadow(p+n*.009f,.003f);
   float nd=abs(dot(n,dir));
   float range=dot(normal,p);
   float g=sat(.51f+range*.058f);
   float r=.34f+.84f*sqrtf(nd)+.41f*pow4(nd);
   switch(a.m){
    case SILT:r*=.74f;break;
    case GROWTH:r*=.72f;break;
    case RIM:r*=1.34f;break;
    case SPOKE:r*=1.36f;break;
    case TYRE:r*=.89f;break;
    case ENAMEL:r*=1.25f;break;
    default:break;
   }
   float grain=noise(142*p.x+91*p.y,134*p.z+18*p.y);
   float fine=noise(43*p.x+54*p.z,64*p.z-22*p.y);
   float row=dot(along,p);
   float fringe=.83f+.061f*cosf(167*row)+.09f*noise(row*49,range*.7f)+.19f*grain+.149f*fine;
   return gain*(.012f+hit*(.58f+.33f*g)*r*power*fringe);
 }
};
struct Bed{
 Press s;
 Head one{{-1,.281,.108},1.03f},two{{.364,.47,1},.883f};
 Bed(){ground(s);one.scan(s);two.scan(s);}
};
void take(int f,int w,int h){
 static Bed b;
 Lens l(w,h);
 float t=f/143.f,turn=ease(15,148,f);
 V at={1.16f-3.333f*turn,.127f+.582f*turn,-.235f+.281f*turn};
 l.view(at+V(-1.22f+4.18f*turn,12.84f-10.091f*turn,4.58f+2.73f*turn),at,10.35f-5.471f*turn,-.052f*(1-turn));
 l.light({-.9,1,.8},{0,0,0},14,0);
 auto shader=[&](Sample a){
   V p=a.p;
   float d1=(-.27f+.097f*f)-dot(p,-b.one.along)+.074f*dot(p,b.one.normal);
   float d2=(-4.71f+.11f*(f-46))-dot(p,-b.two.along)+.082f*dot(p,b.two.normal);
   float old=ease(-.247f,.128f,d1);
   float fresh=ease(-.102f,.251f,d2);
   float tone=mix(b.one.read(a,.49f),b.one.read(a,1),old);
   float side=b.two.read(a,1);
   float power=mix(tone,side,fresh);
   float line=1.12f*bell(d1/.052f)+.83f*bell(d2/.046f);
   power*=1+.37f*(bell(d1/.315f)+bell(d2/.37f));
   V cold=rgb(0x03101e),copper=rgb(0xd48139),cream=rgb(0xffedb6);
   V c=mix(cold,copper,ease(.03f,.81f,power));
   c=mix(c,cream,ease(.66f,1.27f,power));
   c+=V(.57f,.85f,1.04f)*(line*power);
   c+=V(.024,.054,.086)*(1-old)*(1-fresh);
   c*=1-.31f*a.ao;
   return mix(c,V(.024,.062,.108),.88f*ease(.85f,5.17f,a.d-l.cam.focus));
 };
 l.shoot(b.s,shader,[](V v){return rgb(0x04111b);});
 l.lensblur(l.cam.focus,9,.69,7);l.f.halo(.095,.65,.009);
 l.print(.71,.017,.89,1.14);
}
}
