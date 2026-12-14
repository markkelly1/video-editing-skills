#pragma once
#include "actor.hpp"
// Gouache in a deep set. Broad transparency in distance, warm ground where
// light breaks through, chalk and speckled broken edges nearest to the lens.
V ochre=rgb(0xffcd6e),fern=rgb(0x408468),pine=rgb(0x103c46),mist=rgb(0xffe2a1);
enum {ROOT=1,STAND,BOUGH,FAN,BRIAR,TURF,CAP,SPOT};
void groveTree(Stage& T,RNG &G,V foot,float w,float high,V base,float lateral){
 float az=G.s(),phase=TAU*G.r();
 auto path=[&](float u){
  return foot+V(lateral*u+.28f*az*sin(5*u)+.17f*az*sin(13*u),high*u,.47f*u*az);
 };
 auto trunk=[&](float a,float u){
  float depth=1+.89f*expf(-u*19)+.142f*sin(6*a+.7f*sin(5*u))+.033f*sin(a*14+u*3);
  float r=w*pow(1.03f-u,.32f)*depth;
  return path(u)+V(r*sin(a),0,r*cos(a));
 };
 T.mesh(32,30,[&](float u,float v){
  float a=TAU*u;
  float sheen=.14f*sin(a*4+.3f*sin(9*v)+phase)+.046f*sin(13*a-3*v);
  return Point{trunk(a,v),base*(.94f+sheen),V(cos(a),v,a),STAND};
 });
 for(int i=0;i<14;++i){
  float a=G.span(-1.4f,1.4f),v=G.r()*.69f,len=G.span(.083f,.31f);
  V c=G.r()<.66f?base*.63f:base*1.48f;
  float width=w*G.span(.009f,.061f);
  pen(T,[&](float u){
   return trunk(a+.08f*sin(u*5+a),v+len*u)+Z*.012f;
  },c,width,ROOT,7);
 }
 for(int i=0;i<6;++i){
  float a=TAU*i/6+az*.37f;
  V q=foot+V(sin(a),0,cos(a))*w*G.span(1.74f,3.94f);
  V r=V(0,G.span(.33f,.83f)*w,0);
  T.pipe(10,8,[&](float u){
   V p=bez(foot+r*1.47f,foot+r*.27f,mix(foot,q,.77f)+r*.28f,q,u);
   return Point{p,base,.46f*w*pow(1-u,.73f),STAND};
  });
 }
 for(int j=0;j<7;++j){
  float d=(j%2?1.f:-1.f),u=G.span(.267f,.87f),span=G.span(1.02f,3.63f);
  V a=path(u),q=a+V(span*d,G.span(.9f,2.84f),G.span(-.88f,.86f));
  V b=a+V(.4f*d,span*.12f,0),c=q-V(.66f*d,1.03f,.1f);
  float thick=w*G.span(.28f,.55f);
  T.pipe(12,8,[&](float v){return Point{bez(a,b,c,q,v),base,.01f+thick*pow(1-v,.85f),BOUGH};});
  for(int i=0;i<6;++i){
   float v=G.span(.17f,.99f);
   V p=bez(a,b,c,q,v),tip=p+V(G.s()*.71f,.23f+G.r()*.80f,G.s()*.44f);
   RNG F{unsigned(511320+i*749+j*513)};
   for(int k=0;k<13;k++){
    V leaf=mix(p,tip,F.span(.57f,1.14f))+F.v()*.318f;
    V c=mix(rgb(0x8c392a),rgb(0xffbb3e),F.r());
    float size=F.span(.048f,.146f);
    T.oval(leaf,V(size,size*.47f,size*.63f),c,FAN,Axes{}.turn(Z,F.s()*.89f),7);
   }
   T.pipe(7,5,[&](float v){return Point{mix(p,tip,v)+X*(.096f*sin(v*PI)),base,.036f*(1-v),BOUGH};});
  }
 }
}
void tuft(Stage& T,RNG &G,V p,float size,V c,float time,int count){
 for(int i=0;i<count;++i){
  float a=TAU*G.r(),bend=G.span(.4f,1.53f);
  V tangent(cos(a),0,sin(a)),across=unit(cross(tangent,Y));
  float height=G.span(.39f,1.15f)*size,width=G.span(.045f,.19f)*size;
  V color=c*(.73f+.57f*G.r());
  float wind=.059f*sin(5*time+p.x*3-a)+.17f*ss(4.49f,4.99f,time)*cos(p.z*.52f);
  T.mesh(3,8,[&](float u,float v){
   V center=p+tangent*(v*height*bend)+Y*(height*(v+.36f*sin(PI*v)-.21f*bend*v*v))+X*(height*wind*v*v);
   V x=center+across*((u-.5f)*2.f*width*hump(v,.76f))-Y*(abs(u-.5f)*width*.52f*hump(v));
   return Point{x,color*(.69f+.46f*v+.113f*ss(.4f,.6f,u)),V(u,v,0),BRIAR};
  });
 }
}
void cap(Stage &T,V p,float size,float tilt){
 Axes B=Axes{}.turn(Z,tilt);
 T.pipe(9,8,[&](float u){
  return Point{p+B(V(.03f*sin(u*PI),u*.65f,0))*size,rgb(0xf7d496),size*(.142f-.056f*u),CAP};
 });
 auto dome=[&](float a,float v){
  float r=.52f*pow(v,.76f);
  return p+B(V(r*sin(a),.94f-.42f*sq(v),r*cos(a)))*size;
 };
 T.mesh(27,11,[&](float u,float v){
  return Point{dome(u*TAU,v),mix(rgb(0xe34c29),rgb(0xffb83b),ss(.91f,.99f,v)),V(u,v,0),CAP};
 });
 for(int j=0;j<7;++j){
  float a=j-3.f,v=(j%2?.44f:.76f);
  T.oval(dome(a,v),V(.052f,.044f,.055f)*size,rgb(0xffebb3),SPOT,B,9);
 }
}
Frame grove(Stage& S,const Flight& f){
 Stage T(S.w0,S.h0,1);
 T.eye=S.eye; T.eye.w=T.w;T.eye.h=T.h;T.eye.f/=S.ss; T.eye.shiftX/=S.ss;T.eye.shiftY/=S.ss;
 RNG G{28956u};
 for(int j=0;j<12;++j){
  float x=G.span(-15.f,15.f),z=G.span(-18.f,-5.6f);
  V base=mix(rgb(0x455959),rgb(0x736459),G.r());
  groveTree(T,G,V(x,-.04f,z),G.span(.16f,.59f),G.span(8.8f,12.73f),base,G.s()*2.03f);
 }
 for(float d:{-1.f,1.f}){
  groveTree(T,G,V(4.51f*d-.31f,-.12f,-1.94f),.741f,9.83f,rgb(0x544044),.82f*d);
  groveTree(T,G,V(3.47f*d-.36f,-.12f,-4.03f),.471f,8.57f,rgb(0x575752),-.83f*d);
 }
 for(int i=0;i<171;++i){
  float x=G.span(-11.f,11.f),z=G.span(-14.f,-3.1f),y=G.span(.07f,1.35f);
  if(i<112)y=G.span(3.84f,7.6f)-.143f*abs(x);
  float r=G.span(.47f,1.43f);
  V c=i<112?mix(rgb(0xc06632),rgb(0xffcb56),G.r()):mix(pine,rgb(0x80934f),G.r());
  V p(x,y,z);
  T.oval(p,V(r,r*.65f,r*.81f),c,FAN,{},13);
  for(int j=0;j<9;++j){
   V a=unit(G.v())*.81f;float s=G.span(.21f,.49f)*r;
   T.oval(p+a*V(.97f,.74f,.98f)*r,V(s,s*.71f,s*.83f),c*(.86f+.27f*G.r()),FAN,{},8);
  }
 }
 for(int i=0;i<63;++i){
  float x=G.span(-8.33f,8.f),z=G.span(-3.6f,3.71f);
  if(abs(x)<2.97f&&z>-1.5f&&z<2.4f)z=-2.94f;
  V c=mix(pine,fern,G.r());
  float r=G.span(.39f,1.29f);
  tuft(T,G,V(x,-.04f,z),r,c,f.t,13);
 }
 for(float d:{-1.f,1.f}){
  tuft(T,G,V(4.24f*d-.33f,-.062f,1.83f),1.09f,pine,f.t,19);
  tuft(T,G,V(3.03f*d-.23f,-.062f,2.42f),.83f,fern,f.t,13);
  for(int i=0;i<4;++i)cap(T,V((2.78f+.29f*i)*d-.46f,0,-.36f+.73f*G.s()),G.span(.24f,.69f),G.s()*.31f);
 }
 // Loose brush marks pick out fennel heads, seeds and a fringe of meadow.
 for(int i=0;i<172;i++){
  float d=G.s()>=0?1.f:-1.f;
  V p=V(d*G.span(2.05f,6.f)-.45f,0,G.span(-1.85f,2.27f));
  float size=G.span(.076f,.294f);
  if(i<49){
   V tip=p+V(G.s()*.14f,G.span(.19f,.69f),.02f);
   V c=mix(rgb(0xffca52),rgb(0xffedb1),G.r());
   pen(T,[&](float u){return mix(p,tip,u)+X*(.042f*sin(u*PI));},fern,.009f,TURF,7);
   for(int j=0;j<5;j++){
    float a=TAU*j/5;
    T.oval(tip+V(sin(a),cos(a),0)*(.15f*size),V(size*.113f,size*.096f,size*.11f),c,SPOT,{},8);
   }
   T.oval(tip+Z*.016f,V(.111f*size),rgb(0xd57821),SPOT,{},8);
  }else{
   for(int j=0;j<3;j++){
    V tip=p+V(G.s()*.16f,size*G.span(.41f,1.21f),.01f);
    pen(T,[&](float u){return mix(p,tip,u)+Y*(.056f*sin(u*PI));},mix(fern,rgb(0xaba334),G.r()),.012f,TURF,5);
   }
  }
 }
 // Plane in the same view as the pose, with a warm trail around the landing.
 T.resolve([&](int k,V p,V N,V E,Film a){
  V c=a.c;
  float f=fbm3(p*3,3);
  float fade=ss(.6f,-13.7f,p.z);
  float shade=dot(N,unit(V(-.37f,.68f,.27f)));
  if(a.tag==STAND||a.tag==ROOT||a.tag==BOUGH){
   float bark=fbm3(p*V(5.47f,.71f,5.74f),3);
   c*=.89f+.18f*bark+.291f*shade;
   c=mix(c,rgb(0xb66536),ss(.21f,.83f,shade)*.41f);
  }else{
   c*=.94f+.15f*shade+.08f*f;
   c=mix(c,ochre,ss(.24f,.97f,shade)*.16f);
  }
  if(a.tag==FAN)c=mix(c,rgb(0xffd888),ss(.31f,.88f,f)*.39f);
  V haze=mix(rgb(0xffe79b),rgb(0xb0bd84),ss(3.7f,.21f,p.y));
  c=mix(c,haze,fade*.69f);
  return c;
 },[&](V d){return mist;});
 Frame out(T.w,T.h);
 for(int j=0;j<T.h;++j)for(int i=0;i<T.w;++i){
  int k=j*T.w+i;
  V dir=T.eye.ray(i+.5f,j+.5f);
  float depth=dir.y<-.0001f?-T.eye.p.y/dir.y:1.e4f;
  V p=T.eye.p+dir*depth;
  V c=T.image.px[k];
  bool ground=depth<T.z[k]&&p.z>-22;
  if(ground){
   float grain=fbm(p.x*.876f,p.z*.78f,4);
   float edge=ss(1.52f,4.21f,abs(p.x+.18f+.32f*p.z)+.31f*grain+.61f*ss(-.51f,-4.f,p.z));
   float streak=fbm(p.x*1.72f,p.z*6.2f,3);
   float sunlit=ss(-.51f,.16f,grain+.14f*streak);
   c=mix(rgb(0xc6995d),rgb(0xffd488),sunlit);
   c=mix(c,mix(rgb(0x467050),rgb(0xb5ac47),sunlit),edge);
   c*=.952f+.045f*streak;
   c=mix(c,rgb(0x63805e),.68f*ss(-1.35f,-4.51f,p.z));
   c=mix(c,mist,ss(-4.2f,-19.f,p.z));
   // A tight ellipse receives each paw, and a larger pool takes the sail.
   float gain=.0f;
   for(float d:{-1.f,1.f}){
    V q=p-f.shoe(d);
    gain+=.38f*gauss(q.x/.224f)*gauss(q.z/.287f)*ss(.53f,.06f,f.shoe(d).y);
   }
   V q=p-V(f.x+.23f+.23f*f.y,0,.041f+.19f*f.y);
   gain+=.22f*gauss(q.x/.91f)*gauss(q.z/.67f);
   gain+=.254f*ss(1.07f,.89f,sq((q.x-.37f)/1.35f)+sq((q.z+.05f)/.576f));
   c=mix(c,rgb(0x713e42),gain);
  }
  float u=float(i)/T.w,v=float(j)/T.h;
  float veil=gauss((u-.49f)/.331f)*gauss((v-.38f)/.549f);
  if(!ground)c=mix(c,mist,veil*.38f);
  float ray=ss(.42f,.91f,noise(10*u-4*v+f.x*.33f,11.33f));
  c=mix(c,rgb(0xffebb9),ray*.132f);
  out(i,j)=c*(1-.47f*(sq(u-.5f)+sq(v-.53f)));
 }
 Frame scatter=out;
 scatter.blur(max(1,T.w/467),2);
 for(int j=0;j<T.h;++j)for(int i=0;i<T.w;++i){
  float f=ss(.87f,.44f,float(j)/T.h);
  out(i,j)=mix(out(i,j),scatter(i,j),.47f+.41f*f);
 }
 return out;
}
void whirl(Stage& S,const Flight& f){
 RNG G{83907};
 for(int i=0;i<51;++i){
  float x=G.span(-8.4f,7.3f),y=G.span(-1.21f,6.94f),z=G.span(-3.1f,-.77f);
  float a=G.r()*TAU,r=G.span(.063f,.232f);
  float t=f.t;
  V c=mix(rgb(0xe87d2b),rgb(0xffcd49),G.r());
  V p(x+.39f*t+.36f*sin(t*3+a),y-.49f*t+.213f*cos(t*3.2f+a),z);
  if(i<19){
   float u=max(0.f,t-4.18f-.31f*G.r());
   p=V(x,0,z*.36f);
   p+=V(3.41f*u,u*(2.11f+.37f*y)-1.86f*u*u,.36f*u);
   p.y=max(.022f,p.y);
  }
  Axes A=Axes{}.turn(X,.47f*sin(t*3.77f+a)).turn(Z,a+t*(2.8f+.22f*x)).turn(Y,1.35f*cos(t*3+a));
  if(i<19&&p.y<.06f)A=Axes{}.turn(X,1.42f).turn(Y,a);
  if(abs(p.x-f.x)>7.6f)continue;
  S.mesh(8,4,[&](float u,float v){
   V q=V((u-.5f)*2*r,r*.37f*hump(u)*(2*v-1),r*.19f*sin(PI*u));
   return Point{p+A(q),c,q,DEBRIS};
  });
 }
}
