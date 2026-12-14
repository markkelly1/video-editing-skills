#pragma once
namespace alder {
float bumpy(float x,float a){
 float b=a*9+fbm(x,2*a,3)*.64f;
 return .063f*fbm(x*1.75f,b,5)+.03f*noise(x*9,b*3)+.018f*noise(x*15,b*9);
}
V log(float x,float a,float r=0){
 float R=1.31f+.058f*cos(x*2)+bumpy(x,a)+r;
 return V(x,1.84f+.132f*x-R*cos(a),R*sin(a));
}
void alderBark(Stage &S,float t){
 S.mesh(420,115,[&](float u,float v){
  float x=u*8-4,a=v*2.25f-.5f;
  return Point{log(x,a),col(0x794635),V(x,a,bumpy(x,a)),1};
 });
 RNG g{12845};
 for(int n=0;n<790;++n){
  float x=g.s()*3.74f,b=g.span(.05f,1.26f),w=g.span(.05f,.45f),h=g.span(.015f,.112f),lift=g.span(.03f,.098f);
  V c=mix(col(0x301b19),col(0x835034),g.r());
  S.mesh(8,4,[&](float u,float v){
    float a=b+h*(2*v-1)+.017f*noise(x+u*3,b*5);
    float xx=x+w*(u*2-1)*(1-.25f*sq(2*v-1));
    float o=-.012f+sin(u*PI)*lift*(.22f+sin(v*3))+.014f*noise(xx*38,a*43);
    return Point{log(xx,a,o),c,V(xx,a,o),1};
  });
 }
 // Little sporophytes and a velvet collar of moss at either end.
 for(int n=0;n<2250;++n){
  float x=(n%2?1:-1)*g.span(n%2?1.91f:1.68f,3.38f),a=g.span(.10f,1.34f);
  if(fbm(x*3,a*6,3)<-.23f)continue;
  V p=log(x,a,.04f),N(0,-cos(a),sin(a)),b=p+N*g.span(.04f,.22f)+g.v()*.045f;
  V hue=mix(col(0x4a7735),col(0xa2c23f),g.r());
  for(int j=0;j<4;++j){
   V d=unit((b-p)+g.v()*.18f)*.062f;
   V end=b+d*g.span(.45f,1.7f),r=unit(cross(d,N))*.021f;
   S.face({p,hue*.26f,0,2},{b+r,hue*.82f,0,2},{end,hue,0,2},{b-r,hue*.72f,0,2});
  }
  if(g.r()<.064f){
   V q=b+N*g.span(.15f,.54f)+g.v()*.17f;
   S.pipe(9,5,[&](float t){return Point{mix(b,q,t)+X*(.054f*sin(PI*t)),col(0x993522),.005f,2};});
   S.oval(q,V(.021f,.052f,.017f),col(0xff6a0a),2,Axes{}.turn(Z,g.s()*.87f),10);
  }
  if(g.r()<.11f)S.oval(b,V(g.span(.008f,.043f)),hue,3,{},9);
 }
}
void chip(Stage &s,float t){
 float tug=ss(.13f,.578f,t),peel=ss(.47f,.702f,t);
 float fall=max(t-.694f,0.f);
 V p=V(.015f,.49f,.49f)+V(.136f,-.49f,.61f)*tug+V(.113f,-.241f,.042f)*peel+V(fall*4.4f,-91*fall*fall,2.1f*fall);
 Axes A=Axes{}.turn(Z,.164f-tug*.44f-peel*.92f-fall*14).turn(X,.19f+.32f*tug+fall*15).turn(Y,.19f*peel);
 auto pos=[&](float u,float v,float thick){
   float x=(u-.5f)*.96f+noise(15*v,39)*.092f;
   float z=(v-.5f)*.68f*(1-.52f*sq(u*2-1))+.033f*noise(17*u,9*v);
   float y=.92f*z*z+.031f*fbm(x*4,z*17,3)-thick;
   return p+A(V(x,y,z));
 };
 for(int i=0;i<2;++i)s.mesh(53,21,[&](float u,float v){
   return Point{pos(u,v,i*.08f),i?col(0x59210a):col(0xd77424),V(u,v,.05f),1};
 });
 for(int i=0;i<4;++i)s.mesh(38,1,[&](float u,float v){
  return Point{pos((i&1)?u:i/2,(i&1)?i/2:u,.08f*v),col(0xb66220),V(u,v,.05f),1};
 });
}
void frost(Stage &s,float t){
 // Each local growth coordinate measures the length laid down since nucleation.
 // Integrate each path from the pore against its own tilted curl plane.
 RNG R{18491};
 for(int band=0;band<30;++band){
  float zn=band/29.f;
  for(int h=0;h<290;++h){
   int side=h%2?1:-1;
   float q=R.r(),a=-.25f+zn*.74f+.034f*R.s();
   float x=-side*(.32f+q*1.49f)+.04f*sin(22*q)+.025f*sin(q*38);
   float ripple=noise(x*4,a*8),wave=noise(x*12,a*17);
   float bend=.045f*wave+.055f*ripple;
   V p=log(x,a,-.083f);
   float R0=(.39f+.88f*q)+.076f*wave+.059f*R.s()+.11f*ripple;
   if(side<0)R0*=.76f;
   float lift=.035f*R.s();
   float grow=ss(-.2f,.86f+R.r()*.21f,t+.032f*wave);
   float angle=(.045f+grow*(3.49f+.69f*ripple+.22f*wave+R.s()*.19f)+.23f*R.r());
   float tilt=.14f*ripple+.077f*wave+.012f*R.s();
   float speed=.217f+.073f*q+.075f*ripple;
   float slope=.067f*R.s()+.063f*ripple;
   float sway=.082f*R.s();
   if(control){RNG U=R;angle*=U.span(.51f,1.31f);R0*=U.span(.34f,.82f);slope=U.s()*.88f;tilt=U.s()*1.15f;side=U.s()>0?1:-1;}
   float radius=R.span(.00155f,.0036f);
   float shine=R.span(.71f,1.19f);
   V prev=p;
   int K=int(angle*10)+1;
   for(int i=1;i<=K;++i){
    float b=min(i*.1f,angle),f=b/angle;
    float horizontal=R0*(1-cos(b))+.23f*sq(b)*bend;
    float vertical=R0*sin(b)+b*speed+.04f*b*wave;
    V point=p+V(horizontal*side+slope*b+.032f*sin(b*3)*ripple, -vertical+.033f*sin(b*5)*sway+lift*f, horizontal*tilt+.087f*b+.13f*side*(1-cos(b))+.038f*wave*sin(b*3));
    V tangent=unit(point-prev);
    float sky=1-sq(dot(tangent,s.sun)),sheen=gauss(dot(tangent,unit(s.sun+Z))*6.7f);
    float through=ss(.45f,-.32f,point.y),depth=.34f+.66f*zn;
    float shade=(.33f+.67f*through)*depth;
    float occult=.88f-.21f*sq(1-f)*ss(1.f,.2f,abs(p.x));
    V c=(V(.32f,.56f,.83f)*(.54f+.42f*sky)+V(.54f,.51f,.39f)*(.24f+.6f*sheen+.7f*sky*sky))*shade*shine*occult;
    if(side<0)c*=.73f;
    c+=V(.23f,.4f,.57f)*sq(f)*depth;
    c*=.76f+.37f*ripple+.12f*wave+.25f*sq(f);
    c*=.49f+.51f*ss(.0f,.32f,b);
    s.hair(prev,point,radius*(1-.46f*pow(f,8.f)),c,.72f*ss(.0f,.17f,b),true);
    prev=point;
   }
  }
 }
}
void take(int w,int h,int frame){
 float t=frame/143.f;
 Stage S(w,h);
 float travel=ss(-.12f,1.15f,t);
 S.aim(V(-.68f+1.04f*travel,-1.6f+t*.36f,8.2f),V(-.28f+.49f*travel,.20f-.64f*travel,.3f),4.98f+1.46f*travel);
 S.light(V(-.88f,-.21f,-.64f),V(0,0,0),7);
 alderBark(S,t);chip(S,t);
 S.resolve([&](int k,V p,V N,V E,Film a){
  float vis=S.shade(p,.015f,2),ao=1-.62f*S.occlusion(k,N,.32f);
  float n=dot(N,S.sun),rim=sq(1-sat(dot(N,E)));
  V H=unit(S.sun+E);
  if(a.tag==3){
    V r=reflect(-E,N);
    return V(.073f,.14f,.13f)+V(.53f,.54f,.45f)*sq(sat(-dot(N,H)))+V(.4f,.6f,.95f)*rim+V(3.f,2.5f,1.5f)*pow(sat(dot(H,N)),29.f);
  }
  if(a.tag==1){
    float fibre=fbm(a.s.x*28,a.s.y*133,3);
    float etch=noise(a.s.x*107,a.s.y*240);
    a.c*=.73f+.44f*fibre+.26f*etch+.25f*ss(-.04f,.07f,a.s.z);
    a.c+=V(.008f,.011f,.017f)*(.7f+.5f*fibre);
  }
  V c=a.c*(V(.44f,.46f,.48f)+V(1.5f,1.18f,.74f)*vis*(.19f+sat(n)*.81f))*ao;
  float gloss=.65f*pow(sat(dot(H,N)),24.f)*vis;
  c+=V(.58f,.77f,1)*(.046f*rim+.064f*pow(sat(dot(N,unit(V(.6f,.03f,.68f)))),9.f))+
     V(.97f,.82f,.58f)*gloss;
  if(a.tag==2)c+=a.c*vis*sat(-n)*1.5f;
  return c;
 },[&](V d){
  float q=noise(8*d.x,6*d.y)+.4f*noise(14*d.x,17*d.y);
  float sun=gauss((d.x+.265f)*4.8f)*gauss((d.y-.138f)*5.8f);
  return mix(col(0x08202a),col(0x4d8372),sat(.38f+.47f*q))+V(.36f,.18f,.055f)*sun*(.61f+.46f*noise(21*d.x,17*d.y));
 });
 // Distant wet foliage in the reflected field of the lens.
 RNG rng{3021};
 for(int i=0;i<164;++i){
  V p(rng.s()*7,rng.s()*4,-5-rng.r()*15);
  V q=S.eye.scan(p);
  float r=rng.span(12,92)*S.w/2048;
  V c=(p.x<0?V(.44f,.32f,.15f):V(.11f,.24f,.19f))*(.35f*pow(rng.r(),3.f));
  for(int j=max(0,int(q.y-r));j<=min(S.h-1,int(q.y+r));++j)for(int x=max(0,int(q.x-r));x<=min(S.w-1,int(q.x+r));++x){
   int k=j*S.w+x;
   if(S.z[k]<100)continue;
   float d=(sq(j-q.y)+sq(x-q.x))/sq(r);
   S.image.px[k]+=c*ss(1,.92f,d)*(.6f+.4f*d*d);
  }
 }
 frost(S,t);
 S.print(7.96f-.70f*ss(.12f,.63f,t)+.15f*ss(.55f,.96f,t),24,9,.08f,.012f,.79f,1.14f).write();
}
}
