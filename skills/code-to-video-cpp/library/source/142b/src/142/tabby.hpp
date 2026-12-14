#pragma once
#include "night.hpp"
struct Tabby {
 float t,turn,lift,yaw,eye,ears;
 V origin,head;
 Axes A;
 Tabby(float s):t(s){
  lift=ss(.73f,1.93f,t)-.33f*ss(4.81f,5.76f,t);
  turn=ss(1.39f,4.38f,t);
  yaw=-1.18f+2.092f*turn+.082f*sin(t*2.74f)-.389f*ss(4.83f,5.66f,t);
  eye=1-pulse(t,1.107f,1.18f,1.25f,1.37f)-pulse(t,3.43f,3.57f,3.66f,3.85f)-.66f*ss(5.01f,5.93f,t);
  ears=.249f*peak(t,.88f,.15f)-.149f*peak(t,3.71f,.19f)+.051f*sin(t*4.21f);
  origin=post+V(.054f,1.926f,.014f);
  head=origin+V(-.168f+.18f*turn,.679f+.121f*lift+.023f*sin(t*2.09f),.112f+.043f*turn);
  A=Axes{}.turn(Z,.124f*sin(2.4f*t)*lift).turn(X,.253f-.143f*lift+.031f*sin(4*t)).turn(Y,yaw);
 }
 V loc(V p)const{return head+A(p);}
 V tail(float u)const{
  float sway=.249f*sin(2.37f*t-2.37f*u)+.36f*peak(t,3.4f,.46f);
  V a=origin+V(.15f,.142f,-.102f),b=origin+V(.607f,-.092f,.047f);
  V c=origin+V(.695f+.12f*sway,-.645f,.102f);
  V d=c+V(.17f+.18f*sway,.023f+.32f*sway,.19f*sway);
  if(u<.475f)return bez(a,a+X*.364f,b+Y*.211f,b,u/.475f);
  float v=(u-.475f)/.525f;
  return bez(b,b+V(.021f,-.272f,0),c-X*.126f+X*.25f*sway,d,v)+X*(.172f*sway*sin(v*PI));
 }
 void model(Stage&S)const{
  // A single tapered ribcage folds down to the two tucked haunches.
  S.mesh(47,39,[&](float u,float v){
   float a=TAU*u,w=.169f+.128f*gauss((v-.27f)/.33f);
   V center=mix(origin+V(.114f,.021f,-.108f),head,v);
   V local=V(sin(a)*w,0,cos(a)*w*.916f);
   V color=mix(slate,col(0xe1d3bc),ss(.37f,.85f,cos(a)-.29f*sin(a))*ss(.119f,.6f,v));
   return Point{center+local,color,local+Y*v,CAT};
  });
  S.oval(origin+V(.146f,.216f,-.111f),V(.238f,.219f,.211f),slate,CAT,{},38);
  S.pipe(67,12,[&](float u){return Point{tail(u),mix(slate,shadow,ss(.45f,.56f,sin(u*34))),.059f-.029f*u,CAT};});
  S.oval(tail(1),V(.032f),slate,CAT,{},14);
  for(float d:{-1.f,1.f}){
   V paw=origin+V(-.078f+.095f*d,.044f,.226f);
   V shoulder=mix(origin,head,.51f)+V(d*.096f,.083f,.119f);
   S.oval(shoulder,V(.087f,.092f,.087f),slate,CAT,{},21);
   S.pipe(15,11,[&](float u){
    V p=bez(shoulder,shoulder-Y*.133f,paw+Y*.11f,paw,u);
    return Point{p,mix(slate,letter,ss(.73f,.84f,u)),.052f+.04f*sq(1-u),PAWS};
   });
   S.oval(paw,V(.069f,.048f,.089f),letter,PAWS,A,23);
  }
  S.mesh(65,43,[&](float u,float v){
   float z=sin((v-.5f)*PI),r=cos((v-.5f)*PI),x=sin(u*TAU)*r,y=cos(u*TAU)*r;
   V p=V(x*.239f*(1+.109f*gauss((y+.27f)/.43f)),y*.219f,z*.203f);
   p.z+=.047f*gauss((p.y+.03f)/.073f)*gauss(x/.382f)*ss(.3f,.84f,z);
   V c=mix(slate,letter,ss(-.104f,-.173f,p.y+abs(p.x)*.267f+.033f*x));
   return Point{loc(p),c,p,CAT};
  });
  for(float d:{-1.f,1.f}){
   V ear=V(.134f*d,.119f,.003f),tip=V(d*(.208f-.035f*ears),.351f+.029f*d*ears,.008f+.173f*ears);
   S.mesh(27,17,[&](float u,float v){
    float a=TAU*u;
    V p=mix(ear,tip,v)+V(.113f*cos(a),0,.095f*sin(a))*powf(1-v,.717f);
    V c=mix(slate,col(0xd19586),ss(.67f,.85f,sin(a))*ss(.09f,.24f,v));
    return Point{loc(p),c,p,EAR};
   });
   S.oval(loc(tip),V(.009f),slate,EAR,A,10);
   S.oval(loc(V(.047f*d,-.094f,.207f)),V(.068f,.059f,.053f),letter,CAT,A,26);
   V at=loc(V(.099f*d,.027f,.184f));
   Axes W=A.turn(A.y,.24f*d).turn(A.z,.129f*d);
   S.mesh(34,19,[&](float u,float v){
    float a=(u-.5f)*PI,x=sin(a),y=cos(a)*sin((v-.5f)*2.26f)*(.063f+.937f*eye);
    V n=V(x,y,sqrt(sat(1-x*x-y*y)));
    V c=mix(col(0x10160f),col(0xadc645),ss(.171f,.226f,abs(x-.056f*d)));
    return Point{at+W(V(.046f,.033f,.039f)*n),c,n,EYE};
   });
  }
  S.oval(loc(V(0,-.061f,.252f)),V(.036f,.022f,.019f),col(0x613842),CAT,A,18);
 }
 void fur(Stage&S,V light)const{
  RNG F{74338};
  for(int i=0;i<21463;++i){
   float u=F.r(),a=F.r()*TAU;
   V n(cos(a),0,sin(a)),p;
   if(i<9631){
    float w=.169f+.128f*gauss((u-.27f)/.33f);
    p=mix(origin+V(.114f,.021f,-.108f),head,u)+n*V(w,0,w*.914f);
   }else if(i<15832){
    n=unit(F.v());
    if(n.z>.55f)continue;
    p=loc(n*V(.236f,.219f,.201f));n=A(n);
   }else{
    V v=unit(tail(min(1.f,u+.01f))-tail(max(0.f,u-.01f)));
    V b=unit(cross(v,Z)),c=unit(cross(v,b));
    n=b*cos(a)+c*sin(a);p=tail(u)+n*(.061f-.029f*u);
   }
   V end=p+unit(n*.48f-Y*.78f+F.v()*.22f)*F.span(.012f,.036f);
   V pix=S.eye.scan(p+n*.002f);
   if(pix.x<0||pix.x>=S.w||pix.y<0||pix.y>=S.h)continue;
   int k=int(pix.x)+S.w*int(pix.y);
   V base=slate*light*.67f;
   if(abs(S.z[k]-pix.z)<.047f)base=S.image.px[k];
   S.hair(p-n*.007f,end,.0027f,base*F.span(.68f,1.24f),.87f,true);
  }
  for(float d:{-1.f,1.f})for(int i=0;i<8;i++){
   V start=loc(V(.058f*d,-.09f+F.s()*.035f,.235f));
   V end=loc(V(d*F.span(.24f,.386f),-.173f+F.s()*.107f,.248f+F.s()*.082f));
   V a=start;
   for(int j=1;j<=12;j++){
    float u=j/12.f;
    V b=mix(start,end,u)+Y*(.037f*sin(PI*u));
    S.hair(a,b,.00187f*(1-.63f*u),light,.82f,true);
    a=b;
   }
  }
 }
};
