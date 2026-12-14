// Sectional parts catalogue, in motion. The two cam profiles remain in mesh while their sleeves open.
struct Explode:Lab{
 enum {sheet=101,wood,steel,blue,black,edge,copper,coiling,hatch,guide,active,hold,bronze};
 Ink shell=Ink(0x4678a5,blue),deep=Ink(0x174267,black),iv=Ink(0xe5edf0,steel),zinc=Ink(0x839aab,steel),gold=Ink(0xef922b,bronze),red=Ink(0xf25219,copper),pin=Ink(0x143757,edge);
 float f,open,zoom,xCam,scale,phase,a,b,impact,stuck,toggle;V Oshaft;
 const int teeth=9;
 const V paper=rgb(0xf7f3e1),navy=rgb(0x0c2843);
 Explode(int w,int h,float t):Lab(w,h),f(t*143){
   spans=true;open=control?0:ease(26,76,f);
   scale=1+(control?0:.336f*ease(46,86,f));
   zoom=ease(83,138,f);stuck=ease(14,26,f);
   a=.197f*(min(23.f,f)-.5f*sq(max(0.f,min(23.f,f)-15))/8.f);
   float slow=step(48,86,f);
   phase=max(0.f,f-21)*.141f-.084f*(max(0.f,f-86)+38*slow*slow*slow*(1-.5f*slow))+.024f*sinf((f-21)*.125f)*stuck;
   b=a+phase*tau/teeth;
   impact=2*.141f*scale*abs(saw(phase));
   toggle=0;
   Oshaft={-.041f*ease(1,23,f),toggle,0};
   bench();front();casework();clutch();drive();
   float wide=ease(13,68,f);
   V aim={-.63f+1.16f*wide-.32f*zoom,-.32f-.21f*wide+.56f*zoom,0};
   V offset={-4.31f+6.47f*t,2.44f+.82f*wide-1.79f*zoom,8.11f+3.481f*wide-5.318f*zoom};
   cam.look(aim+offset,aim,45.14f+3.89f*wide-9.62f*zoom,-.127f+.291f*t);
   sun={unit(V(-.77,.897,1)),{0,0,0},11.3f,1836,.004f};
   width=.112;stock={cam.focus,1.9,0,0,.049f,.015f,1.006f,.982f,.84f};shoot(*this);
 }
 V c(float x)const{return Oshaft+X*x;}
 V radial(float a)const{return Y*cosf(a)+Z*sinf(a);}
 void tube(float l,float r,float rad,Ink i,int n=48){
   live.rod(c(l),c(r),rad,i,n);
 }
 void ring(float x,float w,float ri,float ro,Ink i,int n=56){
   live.ring(c(x),Y,Z,ri,ro,0,tau,w,i,n);
 }
 void wireAt(float x,float r,Ink i,float thick=.008f){live.torus(c(x),Y,Z,r,thick,i,64,6);}
 void knurl(float l,float r,float R,int n,float t,Ink ink,float depth){
   auto&s=live;
   for(int i=0;i<n;i++){
    V d=radial(t+tau*i/n),u=cross(d,X);
    s.block(c((l+r)*.5f)+d*R,X*((r-l)*.5f),d*depth,u*(R*1.16f/n),ink);
   }
 }
 void dotted(V p,V q,Ink i,float r=.005f,int n=32){
   for(int j=0;j<n;j++)live.rod(mix(p,q,j/float(n)),mix(p,q,(j+.58f)/n),r,i,5,false);
 }
 void bench(){
   auto&s=live;
   s.box({0,0,-4.511},{25,19,.179},Ink(0xfff9da,sheet));
   s.box({-4.1f,.032f,-.59f},{1.731,3.447f,1.031},Ink(0xffdd91,wood));
   s.box({-4.1f,-.999f,.431f},{1.731,1.386,.989},Ink(0xffdd91,wood));
   s.box({-4.1f,1.023f,.431f},{1.731,1.464,.989},Ink(0xffdd91,wood));
   for(int j:{-1,1})s.box({-4.1f,j*.297f,.419f},{1.735,.018,.922},Ink(0xd57d36,hatch));
   s.tube(c(-3.86),c(-3.237),.021f,.081f,zinc,16);
   s.wire(101,7,[&](float t){
    return c(-3.86f+.633f*t)+radial(t*tau*7+a)*(.026f+.074f*ease(0,.43,t));
   },.016f,deep,X);
   s.tube(c(-3.283),c(-3.163),.081f,.18f,zinc,32);
   tube(-3.165,-3.132,.18,iv,32);
   for(int i=0;i<2;i++){
     V r=radial(a+i*pi*.5f),u=cross(r,X);
     s.block(c(-3.128f),X*.009f,r*.119f,u*.022f,pin);
   }
   tube(-3.131,-2.415,.069f,deep,6);
   s.tube(c(-3.128),c(-2.961),.035,.087,iv,6,true,false);
   tube(-2.91,-2.44,.081f,zinc,6);
 }
 void front(){
   auto&s=live;
   for(int i=0;i<3;i++){
    V d=radial(a+i*tau/3),v=cross(d,X);
    s.block(c(-2.518)+d*.136f,X*.179f,d*.07f,v*.063f,iv);
   }
   s.tube(c(-2.451),c(-2.239),.237,.336,zinc,36);
   tube(-2.299,-2.199,.34,deep);
   tube(-2.198,-1.714,.399,deep);
   knurl(-2.191,-1.715,.401,27,a,iv,.021f);
   for(float x:{-2.175f,-1.761f})ring(x,.047f,.393,.443,deep);
   float gap=.511f*open;
   s.tube(c(-1.715),c(-1.607),.427,.416,iv,48);
   tube(-1.604,-1.529,.349,zinc);
   tube(-1.55,-.254,.128,deep);
   ring(-1.361f,.267,.127,.449,shell);
   ring(-1.487f,.05,.267,.47,zinc);
   ring(-1.221f,.052,.246,.48,iv);
   float x=-.747f-.018f*open;
   ring(x,.158f,.22,.46,deep);
   ring(x-.061f,.044f,.294,.521,iv);
   for(int i=0;i<14;i++){
    V p=c(x+.016f)+radial(i*tau/14+a)*.371f;
    s.ball(p,.077f,iv,15,8);
   }
   ring(x+.05f,.06,.411,.467,zinc);
   ring(x+.05f,.059,.182,.267,shell);
 }
 void casework(){
   auto&s=live;
   // A long nose collar telescopes over the knurled chuck. The motor shell stays
   // bolted to the grip as its complete assembly moves aft.
   float L=-.479f-1.026f*open;
   ring(L,.962f,.494f,.613f,shell);
   ring(L-.414f,.097f,.486f,.628f,iv);
   knurl(L-.333f,L+.221f,.607f,26,.11f,deep,.042f);
   ring(L+.372f,.166f,.521f,.662f,deep);
   ring(L+.441f,.051f,.52f,.684f,red);
   for(int i=0;i<30;i++){
     V v=radial(i*tau/30);
     s.rod(c(L+.254f)+v*.625f,c(L+(i%3?.292f:.327f))+v*.657f,.008f,iv,6);
   }
   float H=1.202f+2.224f*open+(.018f*sinf(1.91f*f)+.011f*cosf(f*.68f))*stuck;
   ring(H,2.382f,.51f,.703f,shell);
   ring(H-1.155f,.082f,.479f,.728f,iv);
   ring(H-.999f,.163f,.485f,.712f,deep);
   ring(H+1.17f,.152f,.471f,.702f,deep);
   tube(H+1.238f,H+1.298f,.62f,shell);
   for(int j=0;j<11;j++){
    float x=H+.161f+j*.078f;
    s.ring(c(x),Y,Z,.696,.724,pi*.292f,pi*.715f,.039,deep,18);
    if(j<8)s.ring(c(x),Y,Z,.682,.712,-.381,.436,.036,deep,12);
   }
   for(int i=0;i<7;i++){
    V d=radial(tau*i/7);
    s.rod(c(H-1.242f)+d*.612f,c(H-1.177f)+d*.612f,.048,deep,8);
    s.rod(c(H-1.252f)+d*.612f,c(H-1.241f)+d*.612f,.034f,iv,6);
   }
   Basis grab=Basis{c(H+.215f)}.roll(.269f);
   s.trim(grab.shift({0,-1.16f,0}),{.791f,1.83f,.748f},.143f,shell);
   s.trim(grab.shift({.211f,-1.344f,.001f}),{.451,1.271,.763},.137,deep);
   s.trim(grab.shift({-.402f,-.836f,.0}),{.269,.476,.477},.084f,red);
   for(int j=0;j<7;j++)s.box(grab,{.273f,-1.043f-.116f*j,.386f},{.208,.042,.027},shell);
   s.trim(grab.shift({-.177,-2.051,0}),{1.258,.29,.95},.085,deep);
   s.trim(grab.shift({-.177,-2.227,0}),{1.348,.38,1.035},.087,shell);
   for(int i=0;i<7;i++)s.box(grab,{-.663f+.161f*i,-2.255,.51},{.096,.14,.044},deep);
   s.trim({c(H-.411f)+Z*.691f},{.726,.431,.071},.031,deep);
   for(int j=-1;j<=1;j++){
     Basis tag={c(H-.411f+.133f*j)+Z*.739f};
     s.box(tag.roll(-.5),O,{.071,.287,.021},iv);
   }
 }
 void clutch(){
   auto&s=live;
   float r0=.266f*scale,r1=.511f*scale,H=.141f*scale;
   int count=teeth*16;
   for(int side:{0,1}){
     float angle=side?b:a,rear=side?H+.153f+impact:-.154f;
     float tilt=side?1.f:-1.f;
     float disc=rear+tilt*.067f;
     ring(disc,.134,.121,r1+.027f,side?gold:deep);
     ring(disc+.062f*tilt,.037,.114,r1*.729f,side?red:iv);
     wireAt(rear,r1,deep,.012f);
     for(int i=0;i<teeth;i++){
       V d=radial(angle+tau*(i+.5f)/teeth),p=c(disc)+d*r1;
       live.rod(p,p+d*.031f,.031f,iv,12);
       live.rod(p+d*.031f,p+d*.036f,.017f,deep,8);
       V q=c(rear+tilt*.127f)+d*(r1*.861f);
       live.rod(q,q+X*(tilt*.032f),.038f,iv,8);
       live.rod(q+X*(tilt*.032f),q+X*(tilt*.038f),.014f,deep,7);
     }
     for(int i=0;i<count;i++){
       auto tooth=[&](int k,float radius){
         float v=k/float(count);
         float x=H*(1-2*abs(saw(v*teeth)))+(side?impact:0);
         return c(x)+radial(angle+v*tau)*radius;
       };
       V a0=tooth(i,r0),a1=tooth(i,r1),b0=tooth(i+1,r0),b1=tooth(i+1,r1);
       V u=c(rear)+radial(angle+tau*i/count)*r1,v=c(rear)+radial(angle+tau*(i+1)/count)*r1;
       s.quad(a0,a1,b1,b0,Ink(side?0xffb027:0x68b7bf,active));
       s.quad(a1,b1,v,u,Ink(side?0xfa6130:0x387995,hold));
       s.rod(a1,b1,.006,pin,5,false);
       if(i%16==0)s.rod(a1,u,.007,pin,5,false);
     }
   }
 }
 void drive(){
   auto&s=live;
   tube(.176f,1.488f+1.964f*open,.118,zinc);
   float l=.496f+impact,r=.93f+.282f*open;
   ring(l,.046,.115,.411,iv);
   s.wire(118,8,[&](float t){
    return c(mix(l,r,t))+radial(5*tau*t+b)*.298f;
   },.028f,deep,X);
   float x=r+.105f;
   ring(x,.148,.119,.465,deep);
   for(int i=0;i<12;i++){
     V p=c(x-.053f)+radial(i*tau/12+b)*.316f;
     s.ball(p,.069,iv,14,10);
   }
   ring(x-.084f,.081f,.379f,.443,iv);
   ring(x-.082f,.071,.156,.232,zinc);
   float motor=1.639f+.227f*open;
   tube(motor-.362f,motor+.457f,.281f,deep);
   for(int j=0;j<9;j++){
    V d=radial(b+j*tau/9),e=cross(X,d);
    s.rod(c(motor-.351f)+d*.329f,c(motor+.299f)+d*.329f,.087f,red,12);
    for(int i=0;i<9;i++)s.torus(c(motor-.317f+.067f*i)+d*.329f,e,d,.087f,.013f,gold,15,5);
   }
   for(float l:{-.377f,.318f})ring(motor+l,.067,.098,.434,iv);
   if(open>.001f){
     auto guideRing=[&](float x,float radius){
       const int n=39;
       for(int k=0;k<n;k++){
        V a=c(x)+radial(tau*k/n)*radius,b=c(x)+radial(tau*(k+.633f)/n)*radius;
        s.rod(a,b,.0062f,Ink(0x42678a,guide),5,false);
       }
     };
     for(float x:{-.747f,.047f,1.339f,2.11f}){
       float de=x<0?.67f:x<1?.874f:.618f;
       guideRing(x,de*open);
       for(int k=0;k<4;k++){
        V d=radial(k*pi*.5f+.141f);
        s.rod(c(x)+d*(de-.061f)*open,c(x)+d*(de+.11f)*open,.006f,Ink(0x42678a,guide),5,false);
       }
     }
     for(int j=0;j<5;j++){
       V d=radial(j*tau/5+.145f);
       dotted(c(-.47f-.571f*open)+d*.609f,c(.11f+1.56f*open)+d*.609f,Ink(0x537392,guide),.0045f,29);
     }
     for(float rr:{.134f,.169f})for(int i=0;i<14;i++){
       V d=radial(tau*i/14);
       s.rod(c(-1.24)+d*rr,c(1.36)+d*rr,.004,Ink(0x527999,guide),5,false);
     }
   }
 }
 V surface(const Pixel&p,const Raster&r)const{
   int m=p.ink.mat;V q=p.p,c=p.ink.color;
   if(m==sheet){
     float major=bell(saw(q.x*1.44f)*83)+bell(saw(q.y*1.44f)*83);
     float minor=bell(saw(q.x*7.2f)*22)+bell(saw(q.y*7.2f)*22);
     return mix(paper,rgb(0x6999b2),.28f*major+.118f*minor);
   }
   if(m==guide)return c;
   float v=sat(.45f+.282f*p.n.y+.339f*p.l*sat(p.nd)+.128f*p.nv-.17f*p.ao);
   float darkMark=0;
   if(m==wood){
     float rings=sinf(61*rad(.4f*(q.x+4.277f),q.y-.658f)+.94f*noise(q.x*4,q.y*8)+1.12f*sinf(q.z*5+q.x*2));
     c=mix(rgb(0xd5b780),paper,.571f+.33f*rings);
   }
   if(m==active||m==hold){
     float hot=ease(.17f,.0f,abs(q.x-.068f-impact*.51f));
     c=mix(c,rgb(0xf42b14),hot*.355f);
   }
   if(m==hatch)c=rgb(0xb6793b);
   if(m==edge)return navy;
   float ink=0;
   for(int k:{-2,-2*r.w,2,2*r.w}){
    int j=p.i+k;if(j<0||j>=int(r.z.size()))continue;
    float d=r.z[j];if(!d)continue;
    ink=max(ink,ease(.018f,.053f,abs(p.d-1.f/d)));
    V n=unit(r.normal[j]);ink=max(ink,.69f*ease(.18f,.41f,1-abs(dot(n,p.n))));
   }
   float fine=bell(saw((p.x*.092f+p.y*.063f)*1024/w)*6.43f)*(1-ease(.39f,.773f,v));
   float plate=clamp(.217f*floorf(v*4.07f)+v*.167f,.12f,1.f);
   V out=mix(navy,c,plate);
   if(m==steel||m==copper||m==bronze){
    V R=reflect(p.ray,p.n);
    out=mix(out,paper,.61f*ease(.88f,.961f,1-abs(R.y-.452f)));
   }
   return mix(out,navy,sat(.75f*ink+.66f*fine+.1f*(1-p.nv)));
 }
};
