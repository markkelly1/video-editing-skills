#pragma once
#include "coat.hpp"
void Vixen::ears(){
 for(int k:{-1,1}){
  float flick=(k<0?bump((t-.808f)*9.24f)-.36f*bump((t-1.033f)*11):bump((t-3.271f)*8.402f));
  float tilt=.314f+.461f*flick+.134f*sinf(t*1.03f+k);
  V root={.046f*k,.029f,.011f};
  float yaw=k*(.412f+.163f*sin(t*2.117f)+.417f*flick);
  V span=X.ry(-yaw);
  auto pinna=[&](float x,float h,bool back){
   float width=(.036f+.009f*sinf(h*PI))*powf(max(.0002f,1-h),.628f);
   float angle=tilt+.037f*cosf(h*PI);
   V d=V(k*sinf(angle),cosf(angle),.092f+.316f*flick);
   V q=root+d*(h*.117f)+span*(x*width);
   float depth=back?.746f-1.294f*x*x:.38f-.928f*x*x;
   return P(q+Z*(width*depth));
  };
  auto dye=[&](float x,float h,bool back,float var){
   float rim=S(.671f,.947f,abs(x)+.093f*var);
   V c=mix(umber,V(.133,.047,.024),sat(.37f+.46f*h+.121f*var));
   c=mix(c,cream,rim*.794f*S(.977f,.53f,h));
   if(back)c=mix(auburn,umber,S(0,.64f,h));
   c=mix(c,umber,S(.687f,.942f,h+var*.051f));
   return c;
  };
  for(bool back:{true,false}){
   b.mesh(46,55,[&](float u,float h){
    float x=2*u-1;
    V q=pinna(x,h,back);
    V normal=vector(norm(V(x*.56f,.139f,back?1.f:-1.f)));
    return b.pt(q,tint(q,normal,dye(x,h,back,.43f),.29f));
   });
  }
  RNG g{uint32_t(k+31417)};
  for(int i=0;i<28561;i++){
   float x=g(-1,1),h=g(.031f,.996f);
   bool back=g()>.823f;
   V q=pinna(x,h,back);
   float edge=S(.443f,.941f,abs(x));
   V dir=norm(up*(.814f+.091f*g())-right*(x*.49f+g(-.267f,.17f)));
   float len=g(.375f,1.732f)*(.0039f+.00582f*edge)*S(1.023f,.799f,h);
   V n=vector(norm(V(x*.63f,.04f,back?1.f:-1.f)));
   float v=g();
   V c=tint(q,n,dye(x,h,back,v))*g(.51f,1.62f);
   if(!back&&g()<.194f&&h<.807f)c=tint(q,n,cream)*.28f;
   hair(q,n,dir,.00051f,len,c,.419f);
  }
 }
}
void Vixen::features(){
 for(int k:{-1,1}){
  V c=P({.0416f*k,.0046f,-.0724f});
  V n=norm(vector({.543f*k,.348f,-1}));
  V axis=norm(cross(n,up)),vertical=cross(axis,n);
  auto pupil=[&](float x,float s){
   float half=powf(max(0.f,1-x*x),.713f);
   float y=mix(-.0071f*half,.0077f*half,s)*(1-.979f*blink)+x*k*.00331f;
   float bulge=.0043f*max(0.f,1-sq(x)-sq(y/.017f));
   V p=c+axis*(x*.0161f)+vertical*y+n*bulge;
   return p;
  };
  b.mesh(112,54,[&](float u,float z){
   float x=2*u-1;
   V p=pupil(x,z);
   V q=p-c;
   float a=dot(q,axis)/.00984f+.097f*k+.031f*(1-turn),v=dot(q,vertical)/.00917f+.041f;
   float r=hypotf(a,v),phi=atan2f(v,a);
   V iris=mix(V(.073,.014,.001),V(.747,.196,.009),S(1.217f,-.776f,v));
   float lines=n2(phi*27,r*8);
   iris*=.624f+.447f*lines+.246f*sinf(phi*98+2*r);
   float slit=sq(a/.45f)+sq(v/.899f);
   V col=mix(V(.006f,.003f,.002f),iris,S(1.194f,.79f,r)*S(.86f,1.219f,slit));
   V normal=norm(n+axis*(x*.87f)+vertical*(v*.51f));
   V ray=refl(norm(p-b.eye),normal);
   float glint=powf(sat(dot(ray,norm(V(-.66f,.816f,-.62f)))),117);
   float sky=S(.391f,.872f,ray.y);
   col=col*(.36f+.71f*S(1,.31f,z))+V(.041f,.058f,.073f)*sky+V(1.794f,1.69f,1.72f)*glint;
   col+=V(1.376f,1.616f,1.972f)*bump((a+.31f)*6.42f)*bump((v-.216f)*8.06f);
   return b.pt(p,col);
  });
  for(float side:{0.f,1.f}){
   V old=pupil(-1,side);
   for(int i=1;i<=93;i++){
    float x=-1+i/46.5f;
    V p=pupil(x,side);
    float width=(side?.00241f:.00178f)*(.24f+.795f*(1-sq(x)));
    b.line(old,p,width,V(.007f,.003f,.002f));
    if(i%2==0&&side==1){
     V tip=p+vertical*(.0024f+.0018f*h2(k,i))+axis*(k*.0016f)+n*.0019f;
     b.line(p,tip,.00019f,umber*.71f);
    }
    old=p;
   }
  }
 }
 V tip=P({0,-.0314f,-.148f});
 for(float k:{-1.f,1.f}){
  V start=P({0,-.0431f,-.1539f}),guide=P({k*.006f,-.0523f,-.1531f}),end=P({k*.019f,-.048f,-.133f});
  V last=start;
  for(int j=1;j<=13;j++){
   V q=bez(start,guide,end,j/13.f);
   b.line(last,q,.000541f,umber*1.431f);
   last=q;
  }
 }
 b.ball(tip,right*.0189f,up*.0124f,rear*.0113f,[&](V p,V n){
  float grain=noise3(p*1681);
  V r=refl(norm(p-b.eye),n);
  float key=bump((r.y-.681f)*8)*S(.661f,-.417f,r.x);
  return V(.014f,.009f,.007f)*(.43f+1.34f*grain)+V(.319f,.347f,.391f)*key*grain+V(.081f,.099f,.137f)*sat(dot(n,up));
 },87,48);
 for(float k:{-1.f,1.f}){
  V centre=tip+right*(k*.0094f)-rear*.0094f;
  V a=norm(right+up*(.48f*k)),d=norm(up-right*(.48f*k));
  b.ball(centre,a*.00531f,d*.00287f,rear*.0018f,[&](V p,V n){return V(.001f,.001f,.0012f);},21,15);
 }
 RNG g{617};
 for(float k:{-1.f,1.f}){
  for(int j=0;j<19;j++){
   float z=g(-.14f,-.106f);
   V start=P({k*g(.0196f,.024f),g(-.042f,-.029f),z});
   V guide=start+right*(.029f*k)+up*g(-.012f,.019f)-rear*g(.007f,.019f);
   V tip=start+right*(g(.068f,.122f)*k)+up*g(-.023f,-.006f)+rear*g(-.007f,.012f);
   V last=start;
   float gain=g(.153f,.748f);
   for(int j=1;j<=18;j++){
    float t=j/18.f;
    V p=bez(start,guide,tip,t);
    b.line(last,p,.00023f*(1-.738f*t),cream*gain);
    last=p;
   }
  }
 }
}
