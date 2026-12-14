#pragma once
// Silverpoint. Pale metal scratches darken where a hand passes repeatedly
// over the same ridge of a fingertip, iris or skein.
struct Point{
 Paint &p;float f,a,b,go,threaded,recover;V eye,pinch,tip;
 V rose=rgb(0xdda399),burn=rgb(0xaa6c75),white=rgb(0xffeed3),dark=rgb(0x473f56),silver=rgb(0x858394),lead=rgb(0x625975),ruby=rgb(0x8b2040);
 Point(Paint &p,float t):p(p),f(t*143){}
 template<class Fn>void metal(Fn path,int n,float radius,V dye,int copies=3,float opacity=.73f,float bias=.0004f){
  for(int i=0;i<(p.control?1:copies);i++){
   V j=i?V(sn(i*63),sn(i*57),sn(i*177))*radius*2.17f:V{};
   p.trace(n,[&](float t){return path(t)+j*(.74f+.57f*sinf(8*t+i));},
    [&](float t){return radius*(.81f+.27f*sinf(5*t+i));},[&](float){return dye;},opacity,bias);
  }
 }
 void ring(V o,V u,V v,float width,V dye,int copies=3){
  metal([&](float t){return o+u*cosf(TAU*t)+v*sinf(TAU*t);},65,width,dye,copies);
 }
 void plate(int id,V o,V x,V y,V z,float tone,int n=66,float rate=1){
  V A=x/(dot(x,x)+1.e-6f),B=y/(dot(y,y)+1.e-6f),C=z/(dot(z,z)+1.e-6f);
  p.oval(o,x*.989f,y*.989f,z*.989f,52,[&](V x,V n,float,float){
   float d=dot(n,p.key);
   return mix(mix(rose,white,.32f+.18f*d),lead,.41f*tone);
  });
  // Tangent outline is preserved in the single-pass comparison.
  V axis=unit(V(dot(p.eye-o,A),dot(p.eye-o,B),dot(p.eye-o,C)));
  V u=unit(cross(axis,V(.16f,.917f,.037f))),v=unit(cross(u,axis));
  auto transform=[&](V n){return n.x*x+n.y*y+n.z*z;};
  ring(o,transform(u),transform(v),.00186f*rate,dark,4);
  if(p.control)return;
  for(int j=0;j<n;j++){
   float q=-1.53f+3.067f*(j+.5f)/n;
   float off=.27f*sinf(3*q+.091f*id);
   auto path=[&](float t){
    float a=TAU*t;
    V b={sinf(q),cosf(q)*cosf(a),cosf(q)*sinf(a)};
    b=rotZ(b,off);return transform(b);
   };
   V m=path(.22f);
   float d=dot(unit(A*(dot(m,A))+B*dot(m,B)+C*dot(m,C)),p.key);
   V col=mix(dark,white,.16f+.32f*d);
   metal([&](float t){return o+path(t);},43,.00129f*rate,col,2,.38f+.42f*tone,.00041f);
  }
  for(int j=0;j<n*2;j++){
   U k=j*48+id;float a=rnd(k)*TAU,q=sn(k+7)*1.41f;
   V b=spherical(a,q),N=unit(A*b.x+B*b.y+C*b.z),base=o+transform(b);
   if(dot(N,p.eye-base)<0)continue;
   float L=dot(N,p.key);float len=.21f+.61f*rnd(k+18);
   metal([&](float t){
    return o+transform(spherical(a+len*t,q+.136f*t+.019f*bell(t)));
   },14,.00116f*rate,L>.391f?white:lead,2,.72f);
  }
 }
 void gaze(){
  float glance=sin(.107f*f)*.036f-.138f*go,blink=pulse(34,2,f)+pulse(73,3,f)+pulse(127,4,f);
  float concentration=.177f*a+.26f*b;
  Pose F=Pose{{1.49f-.172f*go,.237f+.083f*recover,-4.39f+.37f*go}}.turn(Y,-.371f).turn(Z,-.117f+.129f*recover);
  plate(711,F(0,-.85f,-2.19f),F.x*3.52f,F.y*3.97f,F.z*2.51f,.13f,112,2.23f);
  plate(207,F(-1.338f,-.662f,.26f),F.x*.426f,F.y*1.17f,F.z*.593f,.136f,73,2.07f);
  Pose E=F.translate({0,.184f,.226f});
  float opening=.442f*(1-.956f*blink)*(1-concentration);
  auto lid=[&](float t,float s){
   float shape=powf(max(0.f,bell(t)),.78f);
   return E((2*t-1)*.941f,shape*opening*s,shape*.351f+.11f);
  };
  p.grid(65,15,[&](float t,float v)->Vert{
   V g=mix(lid(t,-1),lid(t,1),v)+E.z*.07f*bell(v);
   return {g,mix(rose,white,.34f+.47f*bell(t))};
  });
  V centre=E(-.118f+glance,(-.048f+.077f*a-.107f*b+.031f*go)*(1-blink),.548f);
  V U=E.x*(.371f),W=E.y*.373f;
  p.disk(centre,U,W,mix(rose,lead,p.control?.22f:.71f),71);
  ring(centre+E.z*.006f,U,W,.006f,dark,4);
  if(!p.control)for(int j=0;j<231;j++){
   float t=j*TAU/231;
   V o=centre+.011f*E.z;
   V c=j%6?dark:white;
   metal([&](float u){float r=.267f+.719f*u;return o+(U*cosf(t+.019f*u)+W*sinf(t+.019f*u))*r;},7,.0033f,c,2,.71f);
  }
  p.disk(centre+E.z*.017f,U*.511f,W*.533f,dark,47);
  p.egg(centre+E.z*.047f-U*.326f+W*.497f,U*.214f,W*.217f,E.z*.012f,white);
  p.egg(centre+E.z*.044f+U*.171f+W*.341f,U*.077f,W*.077f,E.z*.011f,white);
  for(float s:{-1.f,1.f}){
   // The lid passes over the fixed iris and catches the glint last.
   auto veil=[&](float t,float v){
    float q=powf(max(0.f,bell(t)),.78f);
    return E((2*t-1)*.941f,s*q*mix(opening,.561f,v),.679f+.036f*bell(v));
   };
   p.grid(52,8,[&](float t,float v)->Vert{
    return {veil(t,v),mix(rose,white,.29f-.104f*v+.107f*bell(t))};
   });
   if(!p.control)for(int j=0;j<97;j++){
    float u=(j+.5f)/97;
    metal([&](float t){return veil(u+.0027f*t,t)+E.z*.0011f;},7,.0016f,j%4?lead:white,2,.39f);
   }
   metal([&](float t){return veil(t,0)+E.z*.007f;},43,s>0?.013f:.0074f,dark,4,.89f);
   if(!p.control)for(int j=0;j<(s>0?39:14);j++){
    float t=.124f+.84f*rnd(31*j+4);V o=veil(t,0)+E.z*.007f;
    V e=o+E.x*(.157f*t)+E.z*.042f+E.y*s*(.088f+.117f*rnd(j+52));
    p.arc(o,o+E.x*.061f+E.z*.054f,o+E.y*.091f*s+E.z*.086f,e+E.z*.036f,.0063f,dark,.9f);
   }
   for(int j=0;j<(p.control?1:9);j++){
    metal([&](float u){return veil(u,.18f+.039f*j)+E.z*.006f;},41,.0027f,lead,1,.83f);
   }
  }
  for(int j=0;j<(p.control?5:57);j++){
   V x=E(-1.084f,.597f+.147f*sn(j+71)-concentration,.133f);
   p.arc(x,x+E.y*.191f+E.x*.683f,E(.424f,1.296f+sn(j+7)*.147f,.098f),E(1.088f,.731f+.022f*sn(j),.057f),.0047f,dark,.56f);
  }
  // Spectacle hinge and the bow across the nose.
  V hinge=F(1.36f,.194f,1.063f);
  V bridge=F(-1.29f,.263f,1.063f);
  for(int j=0;j<(p.control?1:18);j++){
   float offset=(j-8.f)*.0067f;
   V o=hinge+F.y*offset,a=bridge+F.y*offset;
   p.arc(o,o+F.x*.47f,F(2.36f,.481f+offset,.24f),F(3.34f,.197f+offset,-1.26f),.0071f,j%4?dark:white,.06f);
   p.arc(a,a+F.y*.412f-F.x*.174f,F(-1.94f,.469f+offset,1.56f),F(-2.104f,-.057f+offset,1.21f),.0071f,j%4?dark:white,.06f);
   p.arc(F(-2.104f,-.057f+offset,1.21f),F(-2.041f,-.269f+offset,1.17f),F(-1.793f,-.328f+offset,1.19f),F(-1.872f,-.153f+offset,1.16f),.0067f,j%4?dark:white,.1f);
  }
  p.disk(hinge+F.z*.036f,F.x*.144f,F.y*.103f,lead,37);
  ring(hinge+F.z*.04f,F.x*.123f,F.y*.082f,.0067f,white);
  p.disk(hinge+F.z*.044f,F.x*.044f,F.y*.044f,dark,37);
  for(int j=0;j<48;j++){
   float r=.819f+j*.005f;V o=F(.002f,.144f,1.063f);
   if(p.control&&j%15)continue;
   p.stroke(59,[&](float t){return o+F.x*(1.321f*r*cosf(TAU*t))+F.y*(1.131f*r*sinf(TAU*t));},.0038f,j%5?lead:white,.71f);
  }
 }
 void fingers(){
  for(float s:{-1.f,1.f}){
   Pose P=Pose{pinch}.turn(Y,-.153f).turn(Z,-.061f+.03f*s);
   V o=P(-.194f,.207f*s,0);
   plate(s<0?1:17,o,P.x*.442f,P.y*.226f,P.z*.287f,.26f,117);
   V m=P(-1.294f,.345f*s,-.076f);
   plate(s<0?3:6,m,P.x*.958f,P.y*.304f,P.z*.294f,.38f,141);
   V joint=P(-.598f,.258f*s,-.027f);
   plate(7,joint,P.x*.343f,P.y*.226f,P.z*.261f,.28f,45);
   // Raised nail plate with a pale half moon and fine striations.
   Pose Q=Pose{P(-.132f,.217f*s,.258f),P.x,P.y,P.z}.turn(Y,.198f).turn(Z,-.092f*s);
   p.lump(Q.o,Q.x*.212f,Q.y*.119f,Q.z*.053f,mix(white,rose,.51f),2,37,.42f,.083f);
   ring(Q.o+Q.z*.017f,Q.x*.216f,Q.y*.121f,.0023f,dark);
   ring(Q.o+Q.z*.03f,Q.x*.192f,Q.y*.104f,.0021f,white);
   for(int j=0;j<(p.control?0:42);j++){
    float r=sn(36*j+11);
    metal([&](float t){float x=(2*t-1)*sqrtf(max(0.f,1-r*r));return Q(x*.207f,r*.117f,.054f*sqrtf(max(0.f,1-r*r-x*x)));},21,.00091f,j%4?lead:white,2,.68f);
   }
  }
 }
 void needle(){
  float rx=.117f,ry=.249f;
  auto ringPoint=[&](float a,float v){
   V n=unit(V(cosf(a)/rx,sinf(a)/ry,0));
   return eye+V(rx*cosf(a),ry*sinf(a),0)+.027f*(n*cosf(v)+Z*sinf(v));
  };
  p.grid(91,16,[&](float a,float t)->Vert{
   return {ringPoint(TAU*a,TAU*t),mix(lead,white,.18f+.61f*wave(t*TAU*2+a*TAU))};
  });
  for(int j=0;j<(p.control?3:47);j++){
   float a=TAU*j/(p.control?3:47);
   metal([&](float t){return ringPoint(t*TAU,a);},92,.00134f,j%6<2?white:dark,2,.87f);
  }
  auto axis=[&](float y){return eye+V(.004f*y,-.238f-.928f*y,0);};
  p.stem(axis,.038f,.027f,.001f,silver,26,18,.61f);
  for(int i=0;i<(p.control?3:56);i++){
   float t=i*TAU/(p.control?3:56);
   metal([&](float u){return axis(u)+(X*cosf(t)+Z*sinf(t))*(.04f-.012f*u);},31,.00129f,i%7?dark:white,2,.89f);
  }
  for(float s:{-1.f,1.f}){
   V v=eye+V(.072f*s,-.197f,0);
   p.arc(v,v-Y*.036f,axis(.03f),axis(.073f),.019f,lead,.21f);
   p.arc(v+Z*.022f,v-Y*.034f+Z*.024f,axis(.041f)+Z*.038f,axis(.117f)+Z*.037f,.0029f,white,.12f);
  }
 }
 template<class Fn>void yarn(Fn path,int n,float radius){
  p.wire(n,11,path,radius,[&](V x,V normal,float t,float a){
   float d=dot(normal,p.key),spiral=.04f*cosf(t*27*TAU+2*a);
   return mix(dark,ruby,.61f+.31f*d)+V(spiral);
  });
  if(!p.control)for(int j=0;j<6;j++){
   V last;
   for(int i=0;i<=n;i++){
    float t=float(i)/n;
    V tangent=unit(path(t+.0009f)-path(t-.0009f)),u=unit(cross(tangent,Y)),v=cross(u,tangent);
    float a=TAU*(j/6.f+7*t);
    V x=path(t)+radius*(u*cosf(a)+v*sinf(a));
    if(i)p.line(last,x,.00132f,j%2?white:rose,.89f,.00014f);
    last=x;
   }
  }
 }
 void fibre(){
  V x=pinch+X*.002f;
  V y=tip-X*.136f*(1-go)-Z*(.071f+.177f*go);
  yarn([&](float t){return bez(x,x+V(.272f,.048f+.096f*sinf(f*.19f),.023f),y,tip,t);},98,.0129f);
  yarn([&](float u){return bez(x,x-X*.339f-Z*.022f,pinch+V(-.681f,-.049f,-.028f),pinch+V(-1.26f,.091f,-.282f),u);},52,.0129f);
  V end=tip;V along=unit(tip-y);
  if(threaded>.0001f){
   auto feed=[&](float v){
    float t=v*threaded;
    return bez(eye,eye+V(0,0,.63f),eye+V(.361f,-.493f,.855f),eye+V(.406f,.247f,1.896f),t)+Y*(.151f*sinf(9*t-.16f*f)*bell(t));
   };
   yarn(feed,161,.0131f);end=feed(1);along=unit(end-feed(.982f));
  }
  for(int j=0;j<8;j++){
   V a=end+X*.007f*sn(j+7);float s=.013f*sn(j*71+1);
   p.arc(a,a+along*.011f,a+along*.022f+Y*s,a+along*.034f+Y*s+X*sinf(j)*.009f,.0016f,j%3?ruby:white);
  }
 }
 void spool(){
  Pose S=Pose{{1.117f,-.717f,.091f}}.turn(Z,-.138f).turn(Y,.16f);
  V a=S(0,-.311f,0),b=S(0,.32f,0);
  p.link(a,b,.182f,.181f,-.011f,rose,32);
  for(int j=0;j<(p.control?10:148);j++){
   float t=j/(p.control?10.f:148.f);
   ring(mix(a,b,t),S.x*(.182f+.004f*sinf(j)),S.z*.182f,.00199f,j%7?lead:white,3);
  }
  for(float s:{-1.f,1.f}){
   V o=S(0,s*.308f,0);
   p.link(o,o+S.y*(.064f*s),.243f,.248f,0,burn,33);
   p.disk(o+S.y*(.064f*s),S.x*.247f,S.z*.247f,mix(rose,white,.27f),47);
   p.disk(o+S.y*(.065f*s),S.x*.079f,S.z*.079f,dark,42);
   for(int j=0;j<(p.control?1:23);j++){
    float r=.089f+j*.007f;
    ring(o+S.y*(.066f*s),S.x*r,S.z*r,.0011f,j%3?burn:white,2);
   }
   ring(o+S.y*(.067f*s),S.x*.248f,S.z*.248f,.0026f,dark);
  }
 }
 void shoot(){
  a=pulse(23,10,f);b=pulse(57,10,f);go=ease(70,98,f);
  threaded=ease(98,144,f);recover=ease(101,131,f);
  eye={.017f,.081f,0};
  pinch=eye+V(-1.081f+.432f*a+.463f*b+.527f*go,.016f+.135f*a-.151f*b+.018f*sinf(.11f*f),-.526f-.048f*a-.031f*b+.071f*go);
  tip=eye+mix(V(-.469f+.474f*a+.479f*b,.026f+.213f*a-.285f*b+.031f*sinf(f*.121f),-.274f+.239f*a+.242f*b),V{},go);
  p.camera({-.123f+.213f*go,.151f,2.916f-.216f*go},{.0f,.041f,0},34.86f-.916f*go,-.052f+.038f*go);
  p.clear(rose);
  gaze();spool();fingers();needle();fibre();
  p.paper(.013f,.019f,.068f);p.print(.052f,.094f,.004f,.79f);
 }
};
