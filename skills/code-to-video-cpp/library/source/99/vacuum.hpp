// Vacuum forming over a chased relief. Film height and the die are different fields.
struct Vacuum:Lab{
 enum {die=79,casework,seam,alloy,gild,rubber,crimp,stone,tread,pin};
 static constexpr int N=465,M=337;
 static constexpr float h=.0084f;
 using Grid=std::array<float,N*M>;
 struct Relief{
   Grid z{},patina{};
   std::array<unsigned char,N*M> parts{};
   static float Xat(int i){return (i-N/2)*h;}
   static float Yat(int i){return (i-M/2)*h;}
   float height(float x,float y)const{return find(z,x,y);}
   static float find(const Grid&a,float x,float y){
    float fx=std::clamp(x/h+N/2,.0f,N-1.001f),fy=std::clamp(y/h+M/2,.0f,M-1.001f);
    int k=int(fy)*N+int(fx);float u=fract(fx),v=fract(fy);
    return mix(mix(a[k],a[k+1],u),mix(a[k+N],a[k+N+1],u),v);
   }
   void bump(float x,float y,float rx,float ry,float top,float span,int m,float tilt=0){
    float s=sinf(tilt),c=cosf(tilt);
    for(int j=0;j<M;j++)for(int i=0;i<N;i++){
     float u=Xat(i)-x,v=Yat(j)-y;
     float q=sq((c*u+s*v)/rx)+sq((-s*u+c*v)/ry);if(q>=1)continue;
     int k=j*N+i;float w=top-span*(1-sqrtf(1-q));
     float gap=abs(w-z[k]);z[k]=max(z[k],w)+.013f*sq(sat(1-gap/.052f));
     if(w>=z[k]-.014f)parts[k]=m;
    }
   }
   // Brush a section along a three-dimensional chisel path.
   template<class Path> void chisel(Path path,float width,float depth,int m,int samples=55,bool carved=false){
    for(int t=0;t<=samples;t++){
     float a=t/float(samples);V q=path(a);
     float w=width*(.18f+.77f*sqrtf(sat(4*a*(1-a))));
     int x=int(q.x/h+N/2),y=int(q.y/h+M/2),r=int(w/h)+2;
     for(int j=max(0,y-r);j<=min(M-1,y+r);j++)for(int i=max(0,x-r);i<=min(N-1,x+r);i++){
       int k=j*N+i;
       float dl=(sq(Xat(i)-q.x)+sq(Yat(j)-q.y))/sq(w);if(dl>=1)continue;
       if(carved){
        float cut=depth*sq(1-dl);
        if(cut>patina[k]){z[k]-=cut-patina[k];patina[k]=cut;}
       }else {
        float H=q.z+depth*sqrtf(1-dl);
        if(H>z[k]){z[k]=H;parts[k]=m;}
       }
     }
    }
   }
   void stroke(V a,V b,V c,V d,float width,float depth,int m,bool cut=false){
     chisel([=](float t){return bez(a,b,c,d,t);},width,depth,m,68,cut);
   }
   Relief(){
    for(int j=0;j<M;j++)for(int i=0;i<N;i++){
     float x=Xat(i),y=Yat(j),r=rad(.914f*x,y);int k=i+j*N;
     z[k]=.016f+.049f*ease(1.294f,1.252f,r)+.046f*bell((r-1.257f)*98)+.023f*bell((r-1.164f)*132);
     parts[k]=r>1.296?0:1;
     if(r>1.18f&&r<1.241f){
       float a=atan2f(y,.914f*x);
       z[k]+=.044f*bell((r-1.211f)*49)*(.44f+.56f*wave(107*a+67*r));
       parts[k]=2;
     }
    }
    // Radiating flutes, followed by two layers of curled locks.
    for(int j=0;j<42;j++){
     float a=j*tau/42;
     auto flute=[&](float u){float r=.555f+.613f*u,v=a-.096f*wave(5*u);return V(1.067f*r*cosf(v),r*sinf(v),.082f+.058f*(1-u));};
     chisel(flute,.098,.083,3);
    }
    for(int j=0;j<16;j++){
     float a=pi*.5f+(j+.5f)*tau/16;
     V d={cosf(a),sinf(a),0},e=cross(Z,d)*(cosf(a)>0?1:-1);
     auto lock=[&](float u){
       float phase=4.72f*u;
       float r=.814f+.217f*sinf(phase-.782f)+.138f*u;
       V q=d*r+e*((.251f-.119f*u)*cosf(phase-.73f)-.028f);
       q.x*=1.08f;q.z=.155f+.046f*(1-u)+.036f*wave(a*7);
       return q;
     };
     chisel(lock,.156,.119,4,92);
     for(float cut:{-.35f,.25f})chisel([&](float u){V t=lock(u),n=unit(cross(Z,lock(u+.005f)-lock(u-.005f)));return t+n*(cut*.14f);},.016,.029,0,106,true);
    }
    for(float a:{-1.f,1.f}){
     bump(.559f*a,.587,.281,.303,.293,.136,4,-.47f*a);
     bump(.569f*a,.61,.188,.225,.314,.112,5,-.47f*a);
     stroke({.428f*a,.77,.255},{.698f*a,.936,.326},{.983f*a,.598,.361},{.656f*a,.397,.294},.075,.076,3);
    }
    bump(0,.12,.689,.763,.394,.219,4);
    bump(0,.347,.576,.497,.428,.226,4);
    bump(0,-.461,.465,.384,.453,.181,4);
    bump(0,-.607,.359,.243,.494,.127,4);
    for(float a:{-1.f,1.f}){
     bump(.415f*a,-.066,.286,.426,.422,.213,4,-a*.205f);
     // Brow, lower eyelid and inset iris.
     stroke({.032f*a,.227,.41},{.17f*a,.317,.47},{.443f*a,.432,.453},{.623f*a,.291,.336},.142,.104,3);
     stroke({.093f*a,.172,.436},{.231f*a,.067,.406},{.432f*a,.057,.426},{.517f*a,.225,.361},.054,.047,4);
     bump(.274f*a,.167,.175,.082,.465,.086,5,a*.189f);
     bump(.266f*a,.17,.068,.073,.497,.044,7);
     bump(.262f*a,.168,.035,.054,.513,.026,5);
     bump(.24f*a,.185,.017,.019,.524,.011,7);
     stroke({.09f*a,.202,.46},{.197f*a,.14,.48},{.326f*a,.283,.466},{.526f*a,.25,.403},.037,.028,5);
     // Incised locks follow each cheek.
     for(int i=0;i<4;i++){
      float t=.077f*i;
      stroke({.42f*a,.09f-t,.388f},{.611f*a,.062f-t,.429f},{(.85f+t)*a,-.147f-t,.39f},{(.51f+t)*a,-.604f-t,.196f},.086f,.067,3);
      stroke({.48f*a,.076f-t,0},{.578f*a,.049f-t,0},{(.838f+t)*a,-.151f-t,0},{(.553f+t)*a,-.55f-t,0},.017f,.038f,0,true);
     }
     bump(.197f*a,-.301,.264,.224,.583,.162,6,-a*.19f);
     for(int j=0;j<3;j++)for(int i=0;i<4;i++){
      float u=.147f+.062f*i,v=-.269f-.051f*j+.018f*i;
      stroke({a*u,v,0},{a*u,v,0},{a*u,v+.004f,0},{a*u,v+.006f,0},.014f,.021f,0,true);
     }
     for(int i=0;i<4;i++){
       float t=i*.041f;
       stroke({.254f*a,-.299f-t,.561f},{.382f*a,-.229f-t,.592f},{.617f*a,-.257f-1.29f*t,.455f},{.783f*a,-.367f-1.91f*t,.414f},.012,.013,7);
     }
     stroke({0,-.303,.493},{.061f*a,-.542,.526},{.274f*a,-.552,.477},{.425f*a,-.412,.38},.034,.041,5);
     stroke({.004f*a,-.508,.489},{.127f*a,-.568,.491},{.335f*a,-.65,.432},{.354f*a,-.46,.385},.037,.034,3);
     for(int j=0;j<3;j++)stroke({a*(.056f+j*.103f),.427,0},{a*(.049f+j*.081f),.582,0},{a*(.188f+j*.08f),.631,0},{a*(.142f+j*.089f),.812,0},.021f,.037f,0,true);
    }
    bump(0,.042,.189,.343,.539,.161,6);
    bump(0,-.116,.225,.129,.617,.093,5);
    for(float a:{-1.f,1.f}){
     stroke({.223f*a,-.098,.556},{.193f*a,-.079,.592},{.11f*a,-.177,.597},{0,-.254,.595},.062,.031,5);
     stroke({.116f*a,-.159,0},{.157f*a,-.102,0},{.147f*a,-.07,0},{.099f*a,-.09,0},.027,.058,0,true);
    }
   }
 };
 static const Relief& mould(){static Relief relief;return relief;}
 Grid film{},gap{},closed{};float f,force,rolling,cx,cy,ramp,seal;
 V pat[8]={rgb(0x094952),rgb(0x18565a),rgb(0xefa963),rgb(0xc38046),rgb(0xb67a41),rgb(0x2e2627),rgb(0xdeac64),rgb(0xffdd89)};
 Ink metalInk=Ink(0xd6ded6,alloy),brass=Ink(0xeeb26a,gild),sea=Ink(0x124d51,casework);
 Vacuum(int w,int height,float t):Lab(w,height),f(t*143){
  spans=true;
  force=ease(-3,54,f);rolling=ease(54,128,f);cx=-2.932f+rolling*5.862f-2.766f*(1-ease(53,79,f));
  cy=.105f*cosf(3.4f*rolling)-.119f;
  seal=1-ease(104,114,f);
  relax();mesh();frame();roller();
  float d=ease(-4,93,f),out=ease(95,151,f);
  V target={.036f*d,.011f,.19f};
  cam.look(target+V(-1.64f+2.303f*d+.728f*out,.718f-.886f*d+.277f*out,5.07f+.173f*d-.31f*out),target,54.1f-1.59f*out,-.058f+.075f*d);
  stock={cam.focus,.721f,17,.174f,.234f,.013f,1.064f,.836f,.764f};
  sun={unit(V(-.636,.933,.75)),{0,0,.245},6.19f,1680,.00208f};
  foot=V(.341,.29,.362);bounce=V(.51,.53,.48);sunlight=V(.763,.652,.543);rim=V(.617,.889,.935);
  width=.058f;shoot(*this);
 }
 void relax(){
   auto&r=mould();Grid next{};
   float a=max(.211f,cx+.372f)-.257f*(1-force);
   float radius=(.58f-.236f*ease(52,89,f))*seal;
   for(int j=0;j<M;j++)for(int i=0;i<N;i++){
    int k=i+N*j;float x=r.Xat(i),y=r.Yat(j),z=r.z[k];
    float band=ease(1.888f,1.68f,abs(x))*ease(1.384f,1.21f,abs(y));
    float slack=.133f+.084f*fb(x*4,y*4)+.063f*wave(y*29+x*6+5*noise(x*2,y*2));
    float wrinkle=.018f*wave(x*92+y*52+6*noise(x*2,y*2))*wave(y*9+x*7)+.028f*wave(x*41-y*32+8*noise(y*4,x*3));
    float d=rad(x-a,(y+.073f+.117f*sinf(3.4f*x))*.829f)+.082f*noise(x*4,y*5);
    float trapped=.318f*seal*ease(radius+.018f,.0f,d);
    float lift=band*((slack+.047f)*(1-force)+trapped+wrinkle*(1-.96f*force));
    film[k]=z+lift;
   }
   // Tension bridges nearby ridges. The obstacle projection at every pass prevents penetration.
   for(int t=0;t<22;t++){
     int step=t<7?4:t<13?2:1;next=film;
     float pressure=force*(t<7?.004f:.00072f);
     for(int j=step;j<M-step;j++)for(int i=step;i<N-step;i++){
       int k=i+N*j;
       float avg=.25f*(film[k+step]+film[k-step]+film[k+N*step]+film[k-N*step]);
       float target=.55f*film[k]+.45f*avg-pressure;
       next[k]=max(r.z[k]+.0012f,target);
     }
     film.swap(next);
   }
   // From the perimeter, flood all open interstices to distinguish a sealed bubble.
   vector<int> q;q.reserve(N*M);
   auto seen=[&](int k){if(closed[k]==1){closed[k]=0;q.push_back(k);}};
   for(int j=0;j<M;j++)for(int i=0;i<N;i++){
     int k=i+N*j;gap[k]=film[k]-r.z[k];
     closed[k]=gap[k]>.019f?1:0;
     if(i==0||j==0||i==N-1||j==M-1||((abs(i-N/2)>N/2-27)&&abs(j-M/2)<9))seen(k);
   }
   for(size_t i=0;i<q.size();i++){
     int k=q[i];if(k%N)seen(k-1);if(k%N<N-1)seen(k+1);if(k>=N)seen(k-N);if(k<N*M-N)seen(k+N);
   }
 }
 void mesh(){
   V last[M],normal[M];auto&r=mould();
   for(int i=0;i<N;i++){
    V a,an,l,n;
    for(int j=0;j<M;j++){
      int k=i+N*j;V p={r.Xat(i),r.Yat(j),film[k]};
      V norm=unit(V(film[k-(i>0)]-film[k+(i+1<N)],film[k-N*(j>0)]-film[k+N*(j+1<M)],h*2));
      if(i&&j)live.squad(a,l,p,last[j],an,n,norm,normal[j],Ink(pat[r.parts[k]],die));
      a=last[j];an=normal[j];last[j]=l=p;normal[j]=n=norm;
    }
   }
 }
 void frame(){
   auto&s=live;
   s.box({0,0,-.18},{9,6,.281},sea);
   for(float a:{-1.f,1.f}){
    s.trim({{1.923f*a,0,.017}},{.221f,3.1f,.144f},.033f,brass);
    s.trim({{0,1.395f*a,.016}},{3.786f,.122f,.125f},.022f,metalInk);
    for(int i=-6;i<=6;i++){
      V q={1.936f*a,.2f*i,.094f};
      s.rod(q,q+Z*.023f,.062f,sea,18);s.tube(q+Z*.024f,q+Z*.052f,.045f,.042f,metalInk,6,true,false);
    }
    s.rod({1.822f*a,-1.32f,.098},{1.822f*a,1.32f,.098},.022,sea,16);
    s.rod({2.151f*a,-1.9,.008},{2.151f*a,1.9,.008},.071,metalInk,19);
    for(int k=0;k<4;k++){
      float y=(k-1.5f)*.621f;
      s.trim({{2.243f*a,y,.065}},{.293,.359,.144},.037,sea);
      for(int j=-2;j<=2;j++)s.box({2.243f*a,y+.054f*j,.141f},{.228,.019,.017},brass);
    }
   }
 }
 void roller(){
   if(cx<-5.29f||cx>3)return;
   auto &s=live;auto&r=mould();
   float top=.641f;
   for(int i=-11;i<=11;i++){
    float y=cy+i*.057f,z=r.find(film,cx,y)+.136f;
    V q={cx,y,z};top=max(top,z);
    s.rod(q-Y*.028f,q+Y*.028f,.132f,Ink(0xaa3223,rubber),24);
    s.rod(q-Y*.016f,q+Y*.016f,.135f,Ink(0xe35e32,rubber),24);
    s.rod(q-Y*.03f,q+Y*.03f,.071f,brass,14);
    s.rod(q,{cx,y,.765f},.017f,metalInk,9);
   }
   for(float a:{-1.f,1.f}){
     V end={cx,cy+a*.691f,top+.092f};
     s.rod(end-Y*.049f,end+Y*.049f,.138f,brass,29);
     s.rod(end-Z*.312f,end+Z*.134f,.039f,metalInk,14);
     s.spline(end,end+X*.275f,end+X*.43f+Z*.173f,{cx+.451f,cy,top+.228f},.039,brass,21,8);
   }
   s.rod({cx,cy-.664f,top+.135f},{cx,cy+.664f,top+.135f},.04,metalInk,15);
   V anchor={cx+.437f,cy,top+.228f},tip={cx+1.32f,cy+2.41f,top+.487f};
   s.rod(anchor,tip,.041f,brass,18);
   s.rod(mix(anchor,tip,.134f),mix(anchor,tip,.437f),.079f,sea,17);
   s.ball(anchor,.078f,brass,16,10);
 }
 V surface(const Pixel&p,const Raster&rast)const{
   V c=p.ink.color,u=p.p;int m=p.ink.mat;
   if(m==gild||m==alloy)return metal(p,c,.4f);
   if(m!=die)return paint(p,c,.26f);
   auto&r=mould();
   float x=u.x,y=u.y;int i=clamp(int(x/h+N/2),1,N-2),j=clamp(int(y/h+M/2),1,M-2),k=i+j*N;
   V n=unit(V(r.height(x-h,y)-r.height(x+h,y),r.height(x,y-h)-r.height(x,y+h),2*h));
   float aX=fract(x/h+N/2),aY=fract(y/h+M/2);
   c=mix(mix(pat[r.parts[k]],pat[r.parts[k+1]],aX),mix(pat[r.parts[k+N]],pat[r.parts[k+N+1]],aX),aY);
   float gap0=r.find(gap,x,y),ambient=r.find(closed,x,y)*ease(.86f,1.f,force);
   float relief=r.height(x,y);
   float patina=r.find(r.patina,x,y);
   float g=noise(x*103,y*99),w=fb(x*6,y*7);
   c*=.894f+.099f*g+.194f*w;
   c=mix(c,rgb(0x104e44),sat((patina*23+ease(.14f,.03f,relief)*.19f)));
   Pixel a=p;a.n=n;a.nv=sat(-dot(n,a.ray));a.nd=dot(n,sun.dir);
   V core=paint(a,c,.312f)+.145f*metal(a,c,.6f);
   V v=reflect(p.ray,p.n);
   float panel=bell((v.x+.32f)*15)*.34f+bell((v.y-.67f)*12)*.138f+q16(sat(dot(v,sun.dir)))*.41f;
   float rim=sq(1-p.nv);
   V spec=mix(cold,ivory,wave(gap0*106+v.x*6))*(panel+.21f*rim);
   if(control)return core+spec*.183f;
   float cloud=(1-expf(-gap0*9.82f))*(.595f+.28f*ambient);
   V milk=mix(rgb(0x67abbd),rgb(0xf5ffdc),sat(.15f+.68f*p.nd+.31f*ambient));
   return mix(core,milk,cloud)+spec*(.589f+.43f*cloud)+V(.082f,.195f,.211f)*rim;
 }
};
