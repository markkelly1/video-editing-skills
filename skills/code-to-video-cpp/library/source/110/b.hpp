#pragma once
#include <deque>
namespace events {
enum {ICE=25,CAR,PUCK,DISK,NET,CORD,SCREW,PORT,STRIP};
const V cream=rgb(0xe9e2b9),lacquer=rgb(0x1d2636),brass=rgb(0xdab056),steel=rgb(0x99c4c6),cherry=rgb(0xd03133),milk{255,250,222};
constexpr float radius=.451f,dash=94.f;
V shot(){return norm(V{-1.334f,0,-3.86f});}
V skater(float f){
    if(f<14)return {-3.449f+.17f*(14-f),0,.836f-.026f*(14-f)};
    if(f<58)return {-3.449f+.078f*(f-14),0,.836f-.003f*(f-14)};
    V stop{-.017f,0,.704f};
    if(f<=dash)return stop;
    if(f<114)return stop+shot()*(f-dash)*.2145f;
    float q=f-114;
    return stop+shot()*4.29f+V{-.074f*q*expf(-q*.121f),0,.468f*(1-expf(-.088f*q))-.402f*sinf(.416f*q)*expf(-q*.092f)};
}
float stickAngle(float f){return 1.238f*s(66,86,f)-.26f*s(98,126,f);}
V striker(float f){
   V p=skater(58);
   float a=stickAngle(f);
   float far=.626f+2.271f*s(58,30,f)+.711f*(s(59,71,f)-s(87,98,f)/s(87,98,94));
   V strike=p+V{cosf(a),0,sinf(a)}*(far+1.951f*s(103,130,f));
   return strike+V{2.19f,0,1.373f}*s(112,141,f);
}
float pattern(float f){
    return .187f*min(58.f,f)+.249f*max(0.f,min(115.f,f)-dash)+2.711f*(1-expf(-.091f*max(0.f,f-115)));
}
struct Tracker{
   static constexpr int T=4,N=(144+24)*T;
   array<float,N> carriage{},angles{};
   Tracker(){
     // A second row of receivers over the table sums signed crossings through
     // the height of the puck. The midpoint between the two crescents gives x.
     constexpr int W=480;
     float x=2,v=0,reading=0,speed=-.17f;float dt=1.f/T;
     array<int,W> old{};
     
     for(int j=0;j<N;j++){
       float f=j*dt-24;
       V p=skater(f);
       float left=0,right=0,ml=0,mr=0;
       for(int i=0;i<W;i++){
         float u=(i-(W-1)*.5f)*.019f;
         float dist=sq(u-p.x);
         float column=dist<radius*radius?2*sqrtf(radius*radius-dist):0;
         int quantized=int(logf(.09f+.923f*column)/.185f);
         int count=quantized-old[i];old[i]=quantized;
         if(count>0){right+=u*count;mr+=count;}
         if(count<0){left-=u*count;ml-=count;}
       }
       if(mr>0&&ml>0){
          float center=(right/mr+left/ml)*.5f;
          float instantaneous=clamp((center-reading)/dt,-.163f,.163f);
          if(abs(speed)>.02f&&speed*(right/mr-left/ml)<0)instantaneous=copysignf(.077f,right/mr-left/ml);
          speed=mix(speed,instantaneous,.165f);
          reading=center;
       }else reading+=dt*speed;
       float goal=clamp(reading+speed*4.6f,-2.185f,2.185f);
       float acceleration=clamp(.077f*(goal-x)-.363f*v,-.032f,.032f);
       v=clamp(v+dt*acceleration,-.117f,.117f);
       x+=v*dt;
       if(abs(x)>2.195f){x=copysignf(2.195f,x);v*=-.34f;}
       carriage[j]=x;angles[j]=v*2.14f;
     }
   }
   int idx(float f)const{return clamp((int)roundf((f+24)*T),0,N-1);}
};
struct Arena{
 Stage&A;float f;V puck,stick,paddle;float lean;
 Arena(Stage&a,float f,const Tracker& tr):A(a),f(f),puck(skater(f)),stick(striker(f)),paddle{tr.carriage[tr.idx(f)],0,-1.544f},lean(tr.angles[tr.idx(f)]){}
 void view(){
    V center{0,0,-.678f};
    A.view(V{0,12.86f,6.644f},center,10.72f,center,0);
    A.sun({-.426f,1,.757f},V{},11);
    A.bloom=.117f;A.bounceTint={.421f,.745f,1};
 }
 void staticPieces(){
   A.grid(ICE,24,22,[](float a,float b){return Vertex{V{17*a-8.5f,0,15*b-7.5f},{},{}};});
   for(int i:{-1,1}){
      A.block(STEEL,{i*4.142f,.097f,0},{.418f,.378f,7.16f},steel,.082f);
      A.block(MATTE,{i*4.682f,.037f,0},{.631f,.19f,7.16f},lacquer,.036f);
      A.bar(BRIGHT,{i*4.f,.304f,-3.53f},{i*4.f,.304f,3.53f},.022f,cream,8);
      for(int j=-14;j<=14;j++){
        float z=j*.245f;
        A.disc(METAL,{i*4.223f,.283f,z},Y,.067f,.024f,j%4?lacquer:brass,8);
        A.block(METAL,{i*4.537f,.153f,z},{.24f,.064f,.093f},j%2?lacquer:steel,.019f);
      }
      A.block(MATTE,{i*3.165f, .186f,-2.946f},{1.941f,.512f,.271f},cherry,.051f);
      A.block(METAL,{i*3.165f,.372f,-2.916f},{1.941f, .186f,.284f},steel,.035f);
      A.block(METAL,{i*3.237f,.138f,-3.452f},{1.673f,.353f,.427f},lacquer,.042f);
      A.disc(GLAZE,{i*2.215f,0,-2.929f},Y,.137f,.829f,cherry,34,.043f);
      A.ring(BRIGHT,{i*2.215f,.78f,-2.929f},orient(Y),.129f,.033f,milk);
      for(int j=0;j<12;j++)A.block(MATTE,{i*(2.431f+j*.13f),.475f,-2.925f},{.092f,.038f,.212f},j%2?cream:cherry,.017f,ry(.243f));
      for(int j=0;j<3;j++)A.bar(METAL,{i*2.21f,.79f-j*.235f,-2.913f},{i*2.07f,.53f-j*.21f,-4.21f},.031f,steel,8);
   }
   A.bar(METAL,{-4.2f,-.057f,-1.657f},{4.2f,-.057f,-1.657f},.062f,steel,14);
   A.bar(METAL,{-4.2f,-.057f,-1.472f},{4.2f,-.057f,-1.472f},.062f,steel,14);
   A.bar(GLAZE,{-2.215f,.796f,-2.925f},{2.215f,.796f,-2.925f},.065f,cherry,22);
   A.bar(BRIGHT,{-2.215f,.866f,-2.925f},{2.215f,.866f,-2.925f},.025f,milk,12);
 }
 V deck(Hit h){
    auto [m,p,n,v,c,q,z,x,y]=h;
    if(m!=ICE)return A.surface(h,.214f);
    float r=len(p);
    float circle=bell((r-1.514f)/.024f)+.48f*bell((r-1.442f)/.013f);
    float red=.66f*bell((abs(p.x)-3.62f)/.023f)+.55f*bell(p.z/.049f)*s(1.4f,1.51f,abs(p.x));
    float around=len(p+Z*2.93f),slot=bell((p.z+1.556f)/.129f);
    float crease=s(2.18f,2.13f,around);
    float marks=max(circle,red)+.5f*bell((around-2.119f)/.026f);
    for(int j:{-1,1}){
      float d=len(p+V{j*2.713f,0,.373f});
      marks+=.69f*bell((d-.381f)/.026f)+.74f*bell((d-.307f)/.015f)+.45f*s(.086f,.068f,d);
    }
    float star=abs(sinf(6*atan2f(p.z,p.x)));
    float compass=.62f*s(.818f,.727f,r*(1+1.12f*star))+.73f*bell((r-1.377f)/.052f)*s(.67f,.78f,cosf(46*atan2f(p.z,p.x)));
    float brush=noise2(72*p.x+3*p.z,9*p.z)+.48f*noise2(97*p.z-63*p.x,16*p.x);
    V foundation=V{26,53,69}+V{18,43,49}*bell(.41f*p.x)*bell(.53f*(p.z+1.49f));
    foundation+=V{2,5,7}*brush+V{24,36,39}*(crease*.61f+compass);
    foundation=mix(foundation,V{188,141,127},sat(marks));
    foundation=mix(foundation,V{96,135,156},.575f*slot);
    if(abs(p.x)>4.08f||p.z<-2.88f)foundation=V{26,34,48}*(.92f+.116f*brush);
    return foundation;
 }
 void target(){
   float spin=pattern(f);
   M R=ry(spin);
   A.disc(PUCK,puck+Y*.01f,Y,radius,.214f,V{308,303,291},58,.046f);
   A.ring(PUCK,puck+Y*.119f,orient(Y),radius,.012f,V{157,152,144},62,6);
   A.disc(DISK,puck+Y*.208f,Y,radius*.842f,.035f,V{239,239,214},58);
   A.disc(PUCK,puck+Y*.239f,Y,.093f,.015f,lacquer,24);
   for(int i=0;i<3;i++){
     A.grid(DISK,32,5,[&](float u,float v){
       float t=u*1.258f+tau*i/3+v*.486f;
       float rad=.119f+u*.155f+v*.086f;
       return Vertex{puck+Y*.246f+R*V{rad*cosf(t),0,rad*sinf(t)},lacquer,{}};
     });
   }
 }
 void mallet(){
    // A narrow blade on a diagonal shaft leaves a clear shape beside the disk.
    M R=ry(-stickAngle(f));
    V side=R.z,back=R.x;
    A.block(CAR,stick+Y*.142f,{.332f,.242f,1.383f},brass,.068f,R);
    A.block(CAR,stick+Y*.133f-back*.149f,{.055f,.227f,1.327f},cream,.019f,R);
    A.block(CAR,stick+Y*.256f,{.238f,.062f,1.283f},lacquer,.027f,R);
    for(int j=-3;j<=3;j++){
       A.block(CAR,stick+Y*.286f+side*(j*.151f),{.174f,.023f,.052f},j%2?cherry:cream,.009f,R*ry(-.28f));
    }
    V mount=stick+side*.43f+Y*.273f;
    V rail=norm(V{1.16f,.158f,.951f});
    A.disc(CAR,mount-Y*.118f,Y,.149f,.241f,cherry,28);
    A.disc(CAR,mount+Y*.102f,Y,.086f,.039f,cream,8);
    A.disc(CAR,mount,rail,.078f,7.11f,steel,18);
    A.disc(CAR,mount+rail*.553f,rail,.105f,7.12f,brass,16);
    for(int j=0;j<4;j++)A.ring(CAR,mount+rail*(.61f+.084f*j),orient(rail),.106f,.027f,lacquer,18,6);
 }
 void goalie(){
   V p=paddle;M R=ry(-lean*.586f)*rz(-.09f*lean);
   auto world=[&](V v){return p+R*v;};
   A.block(CAR,p+Y*.136f,{1.297f,.202f,.477f},steel,.065f);
   A.grid(CAR,80,14,[&](float u,float v){
      float a=tau*v,x=(u-.5f)*1.876f;
      V local{x,.257f+.173f*spow(cosf(a),.54f),.188f+.237f*sq(x)+.13f*spow(sinf(a),.54f)};
      return Vertex{world(local),v>.52f?lacquer:cream,local};
   },false,true);
   for(float j:{-.8f,.8f}){
     V axis=R*Y,q=world({j,.065f,.33f});
     A.disc(CAR,q,axis,.191f,.398f,cherry,31);
     A.ring(CAR,q+.389f*axis,orient(axis),.176f,.03f,cream);
     A.disc(CAR,q+.397f*axis,axis,.123f,.044f,lacquer,8);
     A.bar(CAR,world({j,.392f,.361f}),world({j*.283f,.625f,-.04f}),.095f,brass,10);
     A.bar(CAR,world({j,.485f,.321f}),world({j*.283f,.718f,-.085f}),.022f,cream,9);
   }
   A.tube(CAR,48,9,[&](float u){float x=1.58f*u-.79f;return world({x,.434f,.263f+.237f*x*x});},cherry,.051f);
   A.block(CAR,world({0,.519f,-.077f}),{.956f,.573f,.639f},lacquer,.209f,R);
   for(int j:{-1,1}){
     V eye=world({j*.243f,.755f,.097f});
     V sight=norm(R*V{.34f*lean,.891f,.568f});
     A.disc(CAR,eye,sight,.203f,.091f,brass,30);
     A.ring(CAR,eye+sight*.085f,orient(sight),.183f,.028f,cream);
     A.disc(CAR,eye+sight*.09f,sight,.162f,.018f,lacquer,32);
     V iris=eye+sight*.111f+X*(.027f*sinf(.138f*f)+.203f*lean);
     float droop=s(116,130,f); iris+=Z*.063f*droop;
     A.disc(PORT,iris,sight,.077f,.019f,milk,24);
     A.block(CAR,eye+sight*.137f-Y*(droop*.132f-.185f),{.343f,.089f,.047f},brass,.021f,R*rz(-.528f*j*droop));
     V ear=world({j*.475f,.494f,-.077f});
     A.disc(CAR,ear,R*X*j,.218f,.116f,steel,34);
     A.disc(CAR,ear+R*X*(.113f*j),R*X*j,.128f,.047f,cherry,11);
     for(int k=0;k<3;k++)A.block(CAR,world({j*(.041f+k*.077f),.516f,.253f}),{.045f,.113f,.064f},cream,.018f,R);
   }
   V pole=world({0,.733f,-.189f}),tip=world({.148f*sinf(f*.21f)+lean-.398f*s(116,131,f),1.033f-.226f*s(116,131,f),-.265f-.151f*s(116,131,f)});
   A.bar(CAR,pole,tip,.027f,steel,8);
   A.ell(PORT,tip,gray(.061f),milk,{},10);
 }

 void net(){
   float dt=max(0.f,f-114);
   float shock=.58f*sinf(dt*.416f)*expf(-.107f*dt);
   auto knot=[&](float u,float v){
      float x=(u-.5f)*4.38f;
      float pull=shock*bell((x+1.427f)*1.386f);
      return V{x,v*.768f,-4.21f+1.286f*v-pull*(1-v*v)};
   };
   for(int i=0;i<=25;i++)A.tube(NET,6,4,[&](float v){return knot(i/25.f,v);},steel,.021f);
   for(int i=0;i<=6;i++)A.tube(NET,34,4,[&](float u){return knot(u,i/6.f);},steel,.022f);
   for(int j:{-1,1}){
      V post{j*3.167f,.519f,-3.353f};
      A.disc(CAR,post,Y,.342f,.14f,lacquer,36);
      A.ring(CAR,post+Y*.14f,orient(Y),.296f,.024f,cream,32);
      float on=s(110,113,f)*(.5f+.5f*cosf((f-113)*.58f));
      A.ell(STRIP,post+Y*.162f,{.242f,.313f,.241f},V{91,18,24}+V{415,68,27}*on,{},22);
      A.ell(STRIP,post+V{.029f,.398f,.052f},{.086f,.061f,.087f},milk*(.21f+1.04f*on),{},14);
   }
   for(int j:{-1,1})for(int i=0;i<13;i++){
      V q{j*4.012f,.369f,2.41f-.392f*i};
      float lit=pulse(110+i*.32f,113+i*.32f,143,147,f)*(.51f+.49f*cosf(.531f*f+.659f*i));
      A.ell(STRIP,q,gray(.073f),mix(steel*.217f,milk*1.71f,lit),{},9);
   }
   for(int i=0;i<20;i++){
      float x=(i-9.5f)*.212f;
      V q{x,.899f,-2.904f};
      float v=s(112,115,f)*(.5f+.5f*sinf(.632f*f+x*3.1f));
      A.ell(STRIP,q,gray(.079f),mix(cream*.32f,milk*1.82f,v),{},8);
   }
 }
 void actors(){target();mallet();goalie();net();}
 V quick(Hit h){
    auto [m,p,n,v,c,q,z,x,y]=h;
    if(m==PORT||m==STRIP)return c;
    V r=reflect(-v,n);
    float k=dot(n,A.lamp),edge=pow4(1-sat(dot(n,v)));
    float light=.432f+.427f*sat(k)+.15f*sat(n.y);
    float soft=pow16(max(0.f,r.y))*.357f+pow4(sat(dot(r,V{.71f,.613f,.376f})))*.527f;
    return c*light+V{101,163,209}*(.428f*edge+soft*.47f);
 }
};
struct Still{
 vector<V> base,plane;
 vector<float> inverse;
 int w,h;
 Still(Stage&A,const Tracker& tr):w(A.w),h(A.h){
   Arena scene(A,0,tr);
   scene.view();scene.staticPieces();
   A.expose([&](Hit h){return scene.deck(h);},[](int,int){return V{5,11,22};});
   base=A.image;
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
      V d=A.cam.axes*V{(x-.5f*(w-1))*2/A.cam.focal,(.5f*(h-1)-y)*2/A.cam.focal,-1};
      plane.push_back(A.cam.eye-d*(A.cam.eye.y/d.y));
   }
   for(auto q:A.samples)inverse.push_back(q.w);
   A.reset();
 }
};
struct Flash{
 int time;vector<int16_t> level;
};
struct Receiver{
 Stage&A;const Tracker&tr;const Still &still;
 Receiver(Stage& a,const Tracker& tracker,const Still& s):A(a),tr(tracker),still(s){}
 V reflection(int i,V ice,V puck,float f){
    V floor=still.plane[i],from=floor-puck;
    if(len2(from)>.57f)return ice;
    // Contact shadow and faint reflection of the underside on the silvered ice.
    V ray=(floor-A.cam.eye)/A.cam.eye.y;
    V q=from+ray*.137f;q.y=0;
    float d=len(q);
    float shadow=s(.573f,.394f,len(from+.044f*Z));
    float rim=bell((d-radius+.023f)/.024f);
    float angle=atan2f(q.z,q.x)+pattern(f);
    float groove=s(.4f,.68f,cosf(3*angle-13.f*d))*pulse(.091f,.122f,.329f,.358f,d);
    float ring=bell((d-.334f)/.017f);
    float wet=.9f+.088f*cosf(78*floor.x+236*floor.z);
    V dark=ice*(1-.87f*shadow);
    V glint=V{83,161,193}*(rim*(.68f+.23f*sinf(angle-pattern(f)+.7f))+.182f*ring+.347f*groove+.146f*s(.104f,.086f,d));
    return dark+glint*wet+V{13,22,25}*s(.448f,.41f,d);
 }
 void sample(int tick,Flash& flash,bool live){
    A.reset();
    Arena scene(A,tick/float(Tracker::T),tr);
    scene.view();scene.actors();
    A.raster<false>();
    flash.time=tick;
    if(!control)flash.level.resize(A.w*A.h);
    for(int y=0;y<A.h;y++)for(int x=0;x<A.w;x++){
       int i=x+y*A.w,off=(x+y*A.rw)*2;
       int indices[4]={off,off+1,off+A.rw,off+A.rw+1};
       V sum{},under=still.base[i];float object=0,car=0,disc=0,line=0;
       for(int q:indices){
         Sample s=A.samples[q];
         if(s.i==-1||s.w<still.inverse[q])continue;
         auto h=A.evaluate(s.i,s.u,s.v,q%A.rw,q/A.rw,1/s.w);
         sum+=scene.quick(h);object+=.25f;
         if(h.m==CAR||h.m==PORT)car+=.25f;
         if(h.m==PUCK||h.m==DISK)disc+=.25f;
         if(h.m==STRIP)line+=.25f;
       }
       V color=sum*.25f+under*(1-object);
       // The two goal beacons cast a pool across the painted lip.
       float u=x/float(A.w),v=y/float(A.h);
       if(live&&v<.44f&&tick>=110*Tracker::T){
          float lon=abs(u-.5f)-.283f;
          float flash=s(110,113,scene.f)*(.5f+.5f*cosf((scene.f-113)*.58f));
          V spill=V{183,29,12}*(flash*bell(lon*13.8f)*bell((v-.099f)*8.79f));
          under+=spill*.75f;if(control)color+=spill;
       }
       if(!control){
          float irradiance=dot(color,V{.242f,.67f,.088f});
          // Quantised log receptor. Integer changes count signed threshold crossings.
          flash.level[i]=int16_t(logf(3.67f+irradiance)/.146f);
       }
       if(live){
          if(control)A.image[i]=color+(reflection(i,under,scene.puck,scene.f)-under)*(1-object);
          else{
             V cold=V{.547f,.71f,.89f};
             float light=.546f+.036f*sat((under.y-80.f)/148.f);
             V s=reflection(i,under*cold*light,scene.puck,scene.f);
             V structure=color*cold*(.452f+.116f*car+.59f*line);
             A.image[i]=mix(s,structure,object-disc);
          }
       }
    }
 }
 void expose(){
    static deque<Flash> history;
    int tick=A.frame*Tracker::T;
    if(control){Flash out;sample(tick,out,true);A.write();return;}
    int start=tick-16;
    if(history.empty()||history.back().time>=tick||history.back().time<start)history.clear();
    while(!history.empty()&&history.front().time<start)history.pop_front();
    int first=history.empty()?start:history.back().time+1;
    for(int t=first;t<=tick;t++){
      history.emplace_back();
      sample(t,history.back(),t==tick);
    }
    vector<V> hits(A.w*A.h);
    for(int j=1;j<(int)history.size();j++){
       auto &a=history[j-1].level,&b=history[j].level;
       float t=(tick-history[j].time)/float(Tracker::T);
       float k=expf(-1.572f*t)*s(4.f,2.9f,t);
       for(int i=0;i<(int)hits.size();i++){
         int d=b[i]-a[i];
         if(d==0)continue;
         V&r=hits[i];
         if(d>0){r.x+=k*d;r.y*=.137f;}
         else{r.y-=k*d;r.x*=.137f;}
         r.z=k;
       }
    }
    for(int i=0;i<A.w*A.h;i++){
       V r=hits[i];
       float pos=1-expf(-.207f*r.x),neg=1-expf(-.176f*r.y);
       V light=V{236,262,284}*pos+V{296,25,32}*neg;
       A.image[i]=A.image[i]*(1-.69f*max(pos,neg))+light;
    }
    A.bloom=.114f;A.exposure=1.035f;
    A.write(.916f);
 }
};
}
void shoot_b(Stage&A){
   static const events::Tracker tracking;
   static const events::Still stage(A,tracking);
   events::Receiver(A,tracking,stage).expose();
}
