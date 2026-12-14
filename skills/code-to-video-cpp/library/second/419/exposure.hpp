#pragma once
namespace song{
struct Anchor{
 M facing;
 V p;
 Anchor(const Act& a){
   M W=a.body*rz(-a.flap-.065f)*rx(.119f-.101f*a.flight);
   V root=a.b+a.body*V{-.419f,.139f,.072f};
   facing=M{W.z,W.y,-W.x};
   p=root+W*V{-.197f,-.126f,-.031f};
 }
};
void mainspring(Stage& d,const Act& a){
 Anchor anchor(a);
 V p=anchor.p;M R=anchor.facing;
 auto spot=[&](float x,float y,float z){return p+R*V{x,y,z};};
 d.solid(METAL,p-R.z*.085f,p+R.z*.033f,.209f,gold,.186f,36);
 d.ring(METAL,spot(0,0,.038f),R,.181f,.024f,lemon);
 d.solid(GLAZE,p+R.z*.032f,p+R.z*.048f,.162f,enamel,-1,33);
 for(int i=0;i<8;i++){
   float w=tau*i/8-.17f*a.f;
   d.ell(METAL,spot(.128f*cosf(w),.128f*sinf(w),.051f),gray(.018f),gold,R,11);
 }
 d.ell(METAL,p+R.z*.061f,gray(.069f),bronze,R,16);
 d.ell(WOOD,p+R.z*.107f,gray(.039f),ink,R,13);
 // Transfer a torn bit of the red facing onto the brass collar as the spring jumps clear.
 const float f=a.f;
 float t=max(0.f,f-40);
 Anchor at(Act(min(40.f,f)));
 V root=at.p+at.facing.z*.162f;
 float len0=.772f+.152f*a.call+.83f*a.wind+.581f*s(35,40,f);
 float l=len0+.293f*expf(-t/18)*sinf(.703f*t)-.24f*s(0,8,t);
 auto angle=[](float frame){return -.081f+.112f*sinf(.467f*frame)+.184f*s(35,40,frame);};
 M straight=rz(angle(min(40.f,f)))*ry(-.222f);
 M tumble=rz(t*(.016f+.093f*s(3,13,t)))*ry(.36f*sinf(.205f*t))*straight;
 V mid=root+straight.x*(len0*.5f)+V{.147f*t-.00196f*t*t,.052f*t-.0063f*t*t,.024f*t};
 V from=mid-tumble.x*(l*.5f);
 V to=mid+tumble.x*(l*.5f);
 V steel{201,211,217};
 float radius=.207f+.022f*expf(-t/16)*sinf(.721f*t);
 auto locus=[&](float u){
   float w=u*tau*5.5f+pi+.03f*t;
   V offset{l*u,radius*cosf(w),radius*sinf(w)};
   offset.y-=.072f*sinf(u*pi)*(.69f+.63f*sinf(f*.24f));
   return from+tumble*offset;
 };
 d.tube(METAL,155,12,locus,steel,.034f);
 d.bar(METAL,from,locus(0),.034f,steel);
 d.bar(METAL,to,locus(1),.034f,steel);
 for(int j:{-1,1}){
   V x=j==-1?from:to;
   d.solid(METAL,x-tumble.x*.042f,x+tumble.x*.041f,.115f,bronze,.104f,23);
   d.ring(METAL,x,tumble*ry(pi/2),.107f,.021f,gold,28);
 }
 V key=to+tumble.x*.211f;
 d.bar(METAL,to,key,.032f,gold);
 d.ring(METAL,key,tumble,.114f,.036f,lemon,34);
 // A filament first spans two moving surfaces. The broken halves keep their own anchors.
 float tear=s(45,49,f),stretch=s(27,43,f);
 V start=spot(-.077f,-.117f,.071f),end=from-tumble.y*.102f;
 V a0=start+R*V{-.151f-.12f*stretch,-.079f-.162f*stretch,.045f};
 V b0=end-tumble.x*.149f-tumble.y*(.33f*stretch);
 V hold=bez(start,a0,b0,end,.49f);
 float lag=.6f*sinf(f*.24f)+.7f*expf(-abs(f-52)/16.f)*sinf(f*.54f);
 V left=mix(hold,start+R*V{-.094f+lag*.079f,-.272f,.056f},tear);
 V right=mix(hold,end-tumble*V{.214f,.146f,.02f},tear);
 auto yarn=[&](V x,V x1,V x2,V y,float seed){
   d.loft(FLUFF,19,9,[&](float u){
     float r=.027f*(1+.15f*cosf(27*u+seed))*(1-.602f*u*tear);
     V q=bez(x,x1,x2,y,u)+V{.014f*sinf(11*u),.019f*cosf(12*u),.017f*sinf(6*u)}*sinf(pi*u);
     return Vertex{q,coral*1.13f,gray(r)};
   });
 };
 yarn(start,mix(a0,start+R*V{-.206f,-.111f,.088f},tear),left+R*V{-.103f,-.066f,.003f},left,0);
 yarn(end,mix(b0,end-tumble*V{.133f,.179f,.078f},tear),right+tumble*V{.038f,-.069f,.019f},right,2);
 if(t>5&&t<26)for(int i=0;i<11;i++){
   float k=t-5;
   V v=V{.064f*bipolar(i+18),.083f*bipolar(i+1),.033f*bipolar(i+61)};
   V pos=V{-.211f,2.934f,.231f}+v*k-Y*(.0056f*k*k);
   d.ell(FLUFF,pos,V{.031f,.017f,.014f}*(1-.7f*s(18,26,t)),coral,rz(k*.158f+i),9,.11f);
 }
}
void shot(Stage& d){
 float f=d.frame;
 float beat=floorf(f*.5f)*2;
 Act a(beat);Swing sw(beat);
 // Keep the tracking lens on the same exposure as the weight-bearing puppet.
 f=mix(f,beat,s(52,62,f));
 float back=s(23,52,f),reveal=s(48,80,f),follow=s(79,122,f),approach=s(102,141,f);
 float drop=s(57,88,f);
 Swing track(f);
 V aim{.025f+.393f*back-.174f*reveal,3.144f+.113f*back-3.716f*drop,-.58f+.538f*reveal};
 aim.x=mix(aim.x,track.perch.x*.82f-.06f,follow);
 aim.y+=.438f*approach-.159f*cosf(track.angle*4.f)*follow+.343f*bell((f-68)/7.25f)+.546f*bell((f-74)/5.31f)+.081f*bell((f-77.6f)/2.52f)+.117f*bell((f-15)/15);
 float lens=4.782f+.867f*back+2.789f*reveal-3.435f*approach;
 V offset{-.517f+.324f*back-.703f*reveal-1.101f*approach,.538f+.17f*back-.302f*reveal+.337f*approach,8.16f+2.481f*reveal-1.71f*approach};
 if(getenv("OBLIQUE"))offset.x+=4.2f;
 d.view(aim+offset,aim,lens,aim+Z*.273f,38,-.019f*(1-reveal));
 d.sun({-.58f,.98f,.748f},{0,1,-.49f},9.5f);
 d.key={1.17f,.94f,.708f};d.sky=rgb(0x9bbdf4);d.ground=rgb(0xb85c56);d.ambient=.32f;d.fill=.14f;
 d.edge={1.17f,.786f,.383f};d.fogAmount=.31f;d.fogColour=rgb(0x242043);d.fogStart=.77f;d.fogEnd=6.11f;
 d.grain=1.85f;d.bloom=.094f;d.keep=.628f;d.vignette=.516f;d.exposure=1.011f;
 workshop(d,f);
 clockCase(d,beat);bob(d,sw);
 puppet(d,a);mainspring(d,a);
}
}
