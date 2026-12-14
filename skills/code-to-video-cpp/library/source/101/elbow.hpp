// A developable section, slit at the crown. The generator through the invert remains fixed.
struct Pipe:Lab{
 enum {tin=131,bronze,seam,back,vent,strip,light,cable,brass,steel,ring,band,grain,collar,iron,gauge,weld,lip};
 const float R=1.145f,bend=5.13f,theta=1.322f,S=2.12f;
 Ink brassInk=Ink(0xe7a052,brass),metalInk=Ink(0x96bbbe,steel),dark=Ink(0x123d4d,iron),orange=Ink(0xf85322,vent);
 float f,open,d,lag,shock,turn,release;V centre;
 Pipe(int w,int h,float t):Lab(w,h),f(t*143){
   spans=true;
   open=ease(16,66,f)-ease(104,143,f);
   lag=ease(69,90,f)-ease(91,103,f);
   shock=ease(87,98,f)-ease(99,119,f);
   release=ease(93,109,f);
   d=1.38f+.079f*f-1.171f*ease(50,86,f)+1.323f*release;
   turn=.033f*f-.37f*lag+.571f*ease(88,123,f);
   centre=axis(d).p;
   hull();shape();gasket();works();inlet();
   float offset=2.743f+.886f*open-.291f*lag-.209f*release;
   Basis e=axis(d-offset),a=axis(d+.101f);
   V p=e.at(-.21f+.34f*open,.175f+.641f*open,.0);
   V aim=a.at(.075f-.211f*lag,-.273f-.051f*open-.027f*release,.08f);
   cam.look(p,aim,72.1f+5.2f*open-3.6f*release,.079f*sinf(f*.05f)-.047f*shock);
   sun={unit(V(-.24,1,.57)),centre,10.74f,1472,.0035f};
   width=.093f;
   stock={cam.focus,1.02f,9,.297f,.264f,.013f,1.042f,.847f,.734f};
   foot=V(.257,.311,.389);bounce=V(.361,.542,.57);sunlight=V(.78,.743,.604);rim=V(.44,.93,.97);
   shoot(*this);
 }
 Basis axis(float s)const{
   float a=clamp((s-S)/bend,0.f,theta);
   V F=V(sinf(a),0,-cosf(a)),side={cosf(a),0,sinf(a)};
   V p={bend*(1-cosf(a)),0,-S-bend*sinf(a)};
   p+=F*(min(s-S,0.f)+max(s-S-bend*theta,0.f));
   return {p,side,Y,F};
 }
 float station(V p)const{
   float a=atan2f(-p.z-S,bend-p.x);
   if(a<.0f)return -p.z;
   if(a>theta){auto b=axis(S+bend*theta);return S+bend*theta+dot(p-b.p,b.z);}
   return S+bend*a;
 }
 float curl(float s)const{
   if(control)return 1.f;return 1-.994f*open*ease(-1.4f,1.25f,s)*ease(14.18f,10.87f,s);
 }
 V normalAt(float s,float a)const{
   float phi=curl(s)*a;
   return axis(s).x*sinf(phi)-Y*cosf(phi);
 }
 static float scar(float s,float a){
   float z=s-7.027f-.019f*sinf(a*24);
   return (.094f+.607f*bell((a-.473f)*3.37f)+.184f*bell((a-.847f)*4.8f))*bell(z/.163f);
 }
 V section(float s,float a,float extrude=0)const{
   float k=curl(s),phi=k*a;
   Basis b=axis(s);
   float x=R*sinf(phi)/k,y=R*(2*sq(sinf(phi*.5f))/k-1);
   return b.at(x,y)+normalAt(s,a)*(extrude-scar(s,a));
 }
 void hull(){
   Set&s=live;
   // Add tightly spaced longitudinal samples at the upset weld.
   vector<float> station;
   for(int i=0;i<=182;i++)station.push_back(-3.82f+i*.137f);
   for(int i=-34;i<=34;i++)station.push_back(7.027f+i*.0187f);
   std::sort(station.begin(),station.end());
   const int n=134;
   V prev[n+1],norm[n+1];
   for(int i=0;i<station.size();i++){
    float l=station[i];V a,b,na,nb;
    for(int j=0;j<=n;j++){
     float u=(j*2.f/n-1)*pi;
     V q=section(l,u),nn=normalAt(l,u);
     if(abs(l-7.027f)<1.f||abs(l-12.64f)<1.93f)nn=unit(cross(section(l+.006f,u)-section(l-.006f,u),section(l,u+.005f)-section(l,u-.005f)));
     if(i&&j)s.squad(a,b,q,prev[j],na,nb,nn,norm[j],Ink(0xbb6541,tin));
     a=prev[j];na=norm[j];prev[j]=b=q;norm[j]=nb=nn;
    }
   }
   for(float a:{-1.f,1.f}){
    auto guide=[&](float u){return section(-3.84f+23.81f*u,pi*a,.026f);};
    s.wire(176,9,guide,.048f,brassInk);
    for(float x:{1.321f,1.432f,2.316f,2.459f}){
     float h=x<2?.012f:.021f;
     s.wire(194,8,[&](float u){return section(-3.78f+23.91f*u,a*x,-.012f);},h,x<2?metalInk:dark);
    }
    for(int i=-13;i<60;i++){
     float d=i*.341f;
     V p=section(d,2.975f*a,-.027f),n=normalAt(d,2.975f*a);
     s.rod(p,p-n*.041f,.048f,dark,8);
     s.tube(p-n*.038f,p-n*.074f,.036,.033,brassInk,6,true,false);
    }
   }
   for(int i=-3;i<12;i++){
    float d=1.734f*i+.16f;
    if(abs(d-7.f)<.66f)continue;
    for(float k:{-.039f,.039f})
      s.wire(72,7,[&](float u){return section(d+k,(2*u-1)*pi,-.013f);},.024f,Ink(k>0?0xae6035:0x402d2b,bronze));
    for(int j=0;j<12;j++){
     float a=tau*(j+.5f)/12-pi;
     V p=section(d,a,-.033f),n=normalAt(d,a);
     s.rod(p,p-n*.014f,.042f,dark,10);
     s.rod(p-n*.013f,p-n*.034f,.026f,brassInk,7);
    }
    for(float sign:{-1.f,1.f}){
     auto lightPath=[&](float t){return section(d+.232f+1.06f*t,sign*2.387f,-.026f);};
     s.wire(12,8,lightPath,.037f,dark);
     s.wire(12,8,[&](float t){return lightPath(t)-normalAt(d+.232f+t*1.06f,2.387f*sign)*.026f;},.022f,Ink(i%2?0x94e8fa:0xffc572,light));
     V o=section(d+.332f,sign*1.373f,-.019f);
     s.wire(15,7,[&](float t){float l=d+.367f+.741f*t;return section(l,sign*1.373f,-.021f);},.019f,Ink(0xffa433,vent));
    }
   }
   for(int i=-82;i<=82;i++){
     float a=i*pi/83.f,d=7.027f+.011f*sinf(29*a);
     V p=section(d,a,-.012f);
     Basis b=axis(d);
     V n=normalAt(d,a),q=unit(cross(n,b.z));
     s.oval(p,b.z*(.083f+.031f*randf(i)),q*.037f,n*.027f,Ink(0xdea36c,weld),9,5);
   }
   for(float k:{-.167f,.167f})s.wire(154,6,[&](float t){return section(7.027f+k,(2*t-1)*pi,-.01f);},.008f,orange);
 }
 // A heel of rubber hangs at the rough weld. The remaining circumference
 // keeps travelling, drawing the ring into a saddle before it snaps through.
 static constexpr int D=42;
 V knots[D];
 void shape(){
   for(int i=0;i<D;i++){
    float a=tau*i/D,s=sinf(a),c=cosf(a);
    float snag=bell((s-.718f)*2.02f)*bell((c-.706f)*1.94f);
    float stretch=lag*(.239f*s+.183f*snag)+.528f*snag*ease(79,88,f)*(1-ease(91,100,f));
    float l=d+(.067f+.626f*shock)*s+.048f*wave(3*a+turn)-stretch;
    float x=.684f*s-lag*(.132f+.195f*snag)+.068f*shock*sinf(f*.248f);
    float y=-.326f-.711f*c+(.194f*snag+.031f)*lag+.056f*shock*cosf(f*.42f);
    knots[i]=V(x,y,l);
   }
   for(int k=0;k<8;k++){
    V adjust[D];
    for(int i=0;i<D;i++){
      V prev=knots[(i+D-1)%D],cur=knots[i],next=knots[(i+1)%D];
      float a=tau*i/D;
      V rest=V(sinf(a),-cosf(a),0)*(.688f*2*(1-cosf(tau/D)));
      V v=cur+(prev+next-cur*2+rest)*.236f;
      float x=v.x,y=v.y,l=v.z;
      // Support each compressed section on the highest weld sample under its footprint.
    float floor=-.987f;
    for(int k=-3;k<=3;k++)for(int j=-3;j<=3;j++){
       float q=k*.031f,t=j*.031f;
       floor=max(floor,-.987f+scar(l+q,(x+t)/R)-3.74f*(t*t+q*q));
    }
    y=.5f*(y+floor+sqrtf(sq(y-floor)+.00081f));
    adjust[i]=V(x,y,l);
    }
    for(int i=0;i<D;i++)knots[i]=k==7?axis(adjust[i].z).at(adjust[i].x,adjust[i].y):adjust[i];
   }
 }
 V loop(float a)const{
   float k=(a/tau+2)*D;
   int i=int(k);float u=k-i,t=1-u;
   return (knots[(i-1)%D]*cube(t)+knots[i%D]*(4-6*u*u+3*cube(u))
         +knots[(i+1)%D]*(4-6*t*t+3*cube(t))+knots[(i+2)%D]*cube(u))*(1/6.f);
 }
 V inner(float a,V tangent)const{
   V n=axis(d).x*(-sinf(a))+Y*cosf(a)+cross(tangent,axis(d).z)*.641f;
   return unit(n-tangent*dot(n,tangent));
 }
 void gasket(){
   auto&s=live;
   const int N=174,M=30;
   V prev[M+1],norm[M+1];
   for(int i=0;i<=N;i++){
    float a=tau*i/N-turn;
    V p=loop(a),d=unit(loop(a+.006f)-loop(a-.006f));
    V out=inner(a,d),along=unit(cross(out,d));
    V A,B,U,W;
    for(int j=0;j<=M;j++){
     float u=tau*j/M;
     float rad=.139f+.01f*sq(cosf(u*4));
     V n=out*cosf(u)+along*sinf(u),q=p+n*rad;
     Ink col(0x122031,ring);
     if((j>=20&&j<=22)||j==25||(j>=8&&j<=10))col=Ink(0xffac0e,band);
     if((i%29<4)&&(j>11&&j<=29))col=Ink(0xffd253,band);
     if(i&&j)s.squad(A,B,q,prev[j],U,W,n,norm[j],col);
     A=prev[j];U=norm[j];prev[j]=B=q;norm[j]=W=n;
    }
   }
   for(int i=0;i<29;i++){
     float a=tau*(i+.5f)/29-turn;
     auto at=[&](float a){
      V p=loop(a),d=unit(loop(a+.006f)-loop(a-.006f));
      V u=inner(a,d);
      return p+u*.149f;
     };
     s.rod(at(a-.025f),at(a+.025f),.012f,Ink(0x627894,grain),6,false);
   }
 }
 void inlet(){
   auto&s=live;Basis b=axis(18.97f);
   s.rod(b.p,b.at(0,0,.19),1.15f,Ink(0x617e92,light),56);
   s.ring(b.at(0,0,-.08),b.x,Y,.92,1.14,0,tau,.15f,dark,48);
   s.torus(b.at(0,0,-.17),b.x,Y,.955,.031,Ink(0xffb94e,light),42);
   s.rod(b.at(0,0,-.38),b.p,.228f,brassInk,24);
   s.rod(b.at(0,0,-.43),b.at(0,0,-.38),.172f,dark,18);
   for(int i=0;i<7;i++){
     float a=tau*i/7+.045f*f;
     for(int k=1;k<=10;k++){
       auto pt=[&](int j,int h){float v=.1f*j;return b.p+along(a+v*.43f+h*.367f,b.x,Y)*(.218f+.78f*v)-b.z*(.061f+h*.049f);};
       s.quad(pt(k-1,0),pt(k,0),pt(k,1),pt(k-1,1),dark);
     }
   }
 }
 void works(){

   auto&s=live;
   s.box({6,-2.41f,-6},{72,.57,29},dark);
   for(int i=-11;i<=17;i++){
    float x=i*1.96f;
    V p={x,-2.16f,-16.1f};
    s.box(p+Y*6,{.241f,16,.31f},dark);
    s.box(p+Y*3+Z*.061f,{1.74f,8.7f,.031f},Ink(i%4?0x376978:0x974b25,back));
    for(int j=0;j<12;j++)s.box(p+Y*(.386f*j)+Z*.117f,{1.78,.044,.086},dark);
    s.beam(p,p+Y*4.41f+X*1.96f,.097f,.078f,metalInk);
   }
   for(int i=-4;i<9;i++){
    float x=i*2.29f;
    V p={x,-2.124f,-12.81f};
    s.rod(p,p+Y*3.133f,.409f,dark,20);
    s.rod(p+Y*3.129f,p+Y*3.5f,.322f,brassInk,17);
    s.rod(p+Y*3.513f,p+Y*4.937f,.157f,metalInk,13);
    for(float y:{.551f,1.84f,2.006f})s.torus(p+Y*y,X,Z,.413f,.033f,brassInk,18,6);
   }
   for(int i=-4;i<=3;i++){
    V p={17.41f,-2.12f,i*3.165f-8.776f};
    s.rod(p,p+Y*8,.896f,dark,22);
    for(float k:{.65f,1.09f,4.231f,4.699f})s.torus(p+Y*k,X,Z,.899f,.062f,brassInk,28,7);
   }
   for(float side:{-1.f,1.f}){
    for(int j=0;j<24;j++){
     float t=1.18f+j*.619f;
     V p=axis(t).at(side*3.928f,-2.09f);
     s.rod(p,p+Y*1.691f,.049f,orange,9);
     for(float y:{.699f,1.54f,1.67f})s.rod(p+Y*y,axis(t+.619f).at(side*3.928f,-2.09f+y),.033f,orange,7);
    }
   }
 }
 V sky(V ray)const{return mix(rgb(0x5a808b),rgb(0x14343d),ease(-.1,.53,ray.y));}
 V surface(Pixel p,const Raster&r)const{
   p.ao*=ease(29.f,68.f,min({p.x,p.y,2*w-p.x,2*h-p.y}));
   V q=p.p,c=p.ink.color;int m=p.ink.mat;
   V n=p.n,v=reflect(p.ray,n);
   if(m==light)return c*1.51f;
   if(m==tin){
     float s=station(q);
     Basis b=axis(s);V u=b.inv(q);float k=curl(s);
     float a=atan2f(k*u.x,R-k*(u.y+R))/k;
     float x=s,z=a*R;
     float oxide=fb(x*2.51f,z*2.21f),fine=noise(x*86,z*93),rust=fb(x*13+oxide,z*13+oxide);
     float pitting=ease(.248f,.56f,oxide+.481f*rust+.083f*fine);
     c=mix(rgb(0xaf6137),rgb(0x27a198),pitting);
     c*=.916f+.226f*rust+.073f*fine+.116f*noise(x*6,z*121);
     c*=1-.34f*bell((abs(a)-1.371f)*18);
     c=mix(c,rgb(0x5e3a31),.78f*bell((s-7.027f)*3.827f));
     float bands=.57f+.5f*wave(s*3.63f-.432f);
     float lamp=ease(.43f,1.68f,abs(a))*.228f+.37f*bell((abs(a)-2.37f)*6);
     float longitudinal=dot(v,b.x),vertical=v.y;
     float gloss=.426f*bell((longitudinal-.212f)*8)+.284f*bell((vertical-.631f)*11)+.194f*bell((longitudinal+.84f)*13);
     float cshade=1-.612f*bell((s-d)*4.3f)*bell(a*1.27f);
     V metal=paint(p,c,.264f)+c*(bands*.22f+lamp)+mix(cold,ivory,wave(2*s))*gloss*(1-pitting*.69f);
     return metal*cshade*(.83f+.19f*bands)*(1-.64f*ease(2.72f,12.8f,p.d));
   }
   if(m==ring||m==band||m==grain){
     float radius=rad((q-centre).x,(q-centre).z);
     float shade=.85f+.084f*noise(radius*166,q.y*172);
     V mat=paint(p,c,.348f);
     float lightbar=.257f*bell((v.y-.452f)*9)+.172f*bell((v.y+.43f)*14);
     float lip=.681f+.31f*sqrtf(p.nv);
     return (mat*shade+c*(m==ring?.281f:.351f))*lip+cold*(lightbar+.345f*q4(1-p.nv)+.069f*bell((v.y-.047f)*12));
   }
   if(m==weld||m==brass||m==steel||m==bronze)return metal(p,c,.337f)*(m==weld?1.25f:.714f);
   if(m==back)return c*(.883f+.157f*noise(q.x*4,q.y*6));
   return paint(p,c,.149f)+c*(m==vent?.18f:.036f);
 }
};

