#pragma once
namespace burrow {
enum Material {Soil=1,Root,Velvet,Nose,Eye,Iris,Claw,Grass,Palm};
struct Exit {
 float t,ap[2],flood;
 float exposed[48][12];
 float push(int k)const{return ap[k>0];}
 float mouth(float a,bool freeze=false) const{
  float x=cos(a),y=sin(a);
  float r=freeze?.0f:mix(ap[0],ap[1],ss(-.14f,.14f,x));
  float f=1/sqrt(sq(x/1.73f)+sq(y/1.14f));
  return (.061f+.051f*ss(.01f,.29f,t)*(freeze?0:1)+f*r)*(.97f+.077f*noise(x*4,y*4)+.037f*noise(x*12,y*12));
 }
 Exit(float time):t(time){
  ap[0]=.26f*ss(.026f,.175f,t)+.61f*ss(.25f,.435f,t)+.13f*ss(.52f,.61f,t);
  ap[1]=.345f*ss(.123f,.267f,t)+.61f*ss(.362f,.539f,t)+.045f*ss(.565f,.736f,t);
  flood=control?.012f:sq((ap[0]+ap[1])*.5f);
  // Integrate the projected area of angular sectors of the opening at curved wall probes.
  for(int i=0;i<48;++i)for(int j=0;j<12;++j){
   V p(1.78f*cos(i*TAU/48),1.21f*sin(i*TAU/48),j*.22f);
   float sum=.01f;
   for(int k=0;k<32;++k){
    float a=(k+.5f)*TAU/32,r=mouth(a,control);
    V q=V(.676f*r*cos(a),.676f*r*sin(a),-.41f);
    V d=q-p;
    sum+=PI*sq(r)/32*sat((-dot(unit(d),unit(V(p.x,p.y,0)))))*sat(-unit(d).z)/(.18f+norm2(d));
   }
   exposed[i][j]=sum;
  }
 }
 float probe(V p)const{
  float a=frac(atan2f(p.y/.69f,p.x)/TAU)*48,z=clip(p.z/.22f,0,10.99f);
  int i=min(47,int(a)),j=z;
  return mix(mix(exposed[i][j],exposed[i][j+1],z-j),mix(exposed[(i+1)%48][j],exposed[(i+1)%48][j+1],z-j),a-i);
 }
};
void clay(Stage &S,Exit &e){
 RNG G{8124};
 V brown=col(0xb56538);
 // The last thin plug is built from two banks of clay. Roots remain attached farther down the tube.
 auto bank=[&](float a,float v){
   float d=e.mouth(a);
   float x=cos(a),y=sin(a);
   float r=mix(d,2.53f,v);
   float z=-.56f+.074f*fbm(x*r*5,y*r*6,4)+.23f*ss(.62f,1.f,v);
   return V(x*r,y*r,z);
 };
 S.mesh(159,58,[&](float u,float v){return Point{bank(u*TAU,v),brown,0,Soil};});
 auto vault=[&](float a,float v){
   float z=-.73f+3.16f*v;
   float r=1.07f+.12f*sin(4*a-1.2f*v)+.072f*fbm(9*cos(a),z*3+sin(a)*6,4)-.29f*v;
   return V(r*1.82f*cos(a),r*1.21f*sin(a),z);
 };
 S.mesh(138,82,[&](float u,float v){return Point{vault(u*TAU,v),brown*.83f,0,Soil};});
 for(int i=0;i<1340;++i){
  float a=G.r()*TAU,v=G.r();
  float rr=G.span(.018f,.141f)*(.55f+G.r());
  V p=i<872?bank(a,v):vault(a,v);
  if(i<872){
   rr*=.12f+.88f*ss(.0f,.18f,v+.094f*e.push(cos(a)>0?1:-1));
   p.z+=rr*.22f;
  }
  V c=mix(col(0x5d2d1d),col(0xd87a3e),G.r());
  V A(1.2f,G.span(.52f,1.1f),G.span(.62f,1.23f));
  Axes ax=Axes{}.turn(Z,a+.5f*G.s()).turn(X,G.s());
  S.mesh(7,5,[&](float u,float v){
   V d(cos(u*TAU)*sin(v*PI),cos(v*PI),sin(u*TAU)*sin(v*PI));
   V q=ax(d*A)*(rr*(1+.2f*noise(d.x*2+i,d.z+d.y*2)));
   return Point{p+q,c,q,Soil};
  },true);
 }
 for(int i=0;i<54;++i){
  float a=G.span(.16f,PI-.16f),v=G.span(.03f,.57f);
  V p=vault(a,v);
  V end=p+V(-.23f*cos(a)+G.s()*.17f,-G.span(.14f,.63f),G.s()*.34f);
  float width=G.span(.007f,.023f);
  auto curve=[&](float u){return mix(p,end,u)+V(.047f*sin(7*u+i),.034f*cos(11*u),.072f*sin(6*u));};
  S.pipe(19,6,[&](float u){return Point{curve(u),col(0xcd9550),width*(1-.94f*u),Root};});
  S.pipe(12,6,[&](float u){return Point{curve(.56f)+V(cos(i)*.12f*u,-.24f*u,.063f*u),col(0xbd8843),width*.38f*(1-u),Root};});
 }
 // Freely falling clods inherit their launch times from the four digging strokes.
 for(int i=0;i<333;++i){
  int phase=i%4,s=(phase%2)?1:-1;
  float first[]={.076f,.15f,.276f,.381f};
  float dt=e.t-first[phase]-G.r()*(phase<2?.11f:.143f);
  float r=G.span(.007f,.073f);
  V p(s*((phase<2?.152f:.52f)+G.span(.0f,.54f)),G.s()*.7f,-.41f);
  V vel(s*G.span(2,7),G.span(-1,4),G.span(1,8));
  float w=G.s();
  if(dt<0||dt>.31f)continue;
  p+=vel*dt-Y*(dt*dt*50);
  S.oval(p,V(r,r*.73f,r*.6f)*ss(.0f,.024f,dt),brown*(.7f+.4f*w),Soil,Axes{}.turn(Z,22*dt+w).turn(Y,w*17*dt),7);
 }
}
struct Mole{
 float t,arrival;
 V P;
 Axes A;
 float blink;
 Mole(float t):t(t){
  arrival=ss(.409f,.73f,t);
  float sniff=ss(.71f,.83f,t)-ss(.86f,.996f,t);
  P=V(-.13f+.16f*arrival,-.75f+.65f*arrival+.074f*sniff,-2.37f+2.04f*arrival+.165f*sniff);
  A=Axes{}.turn(Y,-.26f+.47f*arrival-.501f*ss(.8f,.96f,t)).turn(X,.091f-.16f*sniff+.037f*cos(35*t)).turn(Z,.13f-.29f*ss(.72f,.956f,t));
  blink=1-.989f*(ss(.643f,.678f,t)-ss(.69f,.735f,t))-.99f*(ss(.804f,.83f,t)-ss(.84f,.89f,t));
 }
 V loc(V p)const{return P+A(p);}
 V body(float a,float v)const{
   float z=v*1.92f-1.25f;
   float r=sqrt(sat(1-sq((z+.36f)/1.064f)));
   float cheeks=gauss((z-.185f)/.255f);
   float jaw=ss(.22f,.643f,z);
   return V(.79f*r*cos(a)*(1-.53f*jaw+.13f*cheeks),
            (.679f+.043f*jaw)*r*sin(a)*(1-.29f*jaw)-.059f*jaw-.065f*gauss((z+.89f)/.46f),z);
 }
 void model(Stage &S){
  V fur=col(0x664539);
  S.mesh(124,74,[&](float u,float v){
   V p=body(TAU*u,v);
   V c=mix(fur,col(0xb27c5c),.54f*ss(.26f,.63f,p.z)+.31f*ss(-.14f,-.51f,p.y));
   return Point{loc(p),c,p,Velvet};
  });
  S.oval(loc(V(0,-.589f,-.89f)),V(1.09f,.91f,.871f),fur*.84f,Velvet,A,38);
  for(int s:{-1,1}){
   V p(.364f*s,.123f,.405f);
   Axes EA=A.turn(A.y,s*.37f);
   V q=loc(p);
   S.oval(q,V(.126f,.126f*blink,.127f),col(0x201111),Eye,EA,38);
   V look=unit(A.z+A.x*(-s*.145f)+A.y*(.03f+.085f*ss(.8f,1,t)));
   S.oval(q+look*.105f,V(.068f*blink,.068f*blink,.016f*blink),col(0x070203),Eye,EA,26);
   for(int edge:{-1,1}){
    S.pipe(22,8,[&](float u){
     float a=PI*u;
     V k=EA(V(.131f*cos(a),edge*(.122f*blink*sin(a)+.007f),.058f+.033f*(1-blink)*sin(a)));
     return Point{q+k,edge==1?col(0x4d2a1f):col(0x976451),.021f*(.44f+.54f*sin(a)),Velvet};
    });
   }
  }
  // Flexible mobile rostrum with paired fleshy lobes.
  float sniff=.012f*sin(t*79)*arrival;
  S.mesh(69,45,[&](float u,float v){
   float a=u*TAU,r=.237f-.095f*ss(0,.57f,v)-.045f*ss(.84f,1,v);
   float y=-.067f+.031f*cos(v*4)+sniff*v;
   V p(cos(a)*r,y+sin(a)*r*.65f,.495f+.381f*v);
   return Point{loc(p),mix(col(0xa14c39),col(0xff9283),ss(.0f,.89f,v)),p,Nose};
  });
  V nose=V(0,-.067f+sniff,.835f);
  S.oval(loc(nose),V(.148f,.101f,.112f),col(0xf2806c),Nose,A,38);
  for(int s:{-1,1}){
   V p=nose+V(s*.069f,.016f,.091f);
   Axes na=A.turn(A.z,-s*.43f).turn(A.y,s*.31f);
   S.oval(loc(p),V(.059f,.061f,.038f),col(0xf68c79),Nose,na,22);
   S.oval(loc(p)+na.z*.033f,V(.023f,.036f,.009f),col(0x64231f),Iris,na,22);
  }
  S.oval(loc(V(0,-.207f,.52f)),V(.232f,.115f,.124f),col(0x9c6756),Velvet,A,31);
  S.pipe(37,9,[&](float u){
   float x=u*2-1;
   return Point{loc(V(.226f*x,-.203f+.037f*x*x,.644f-.107f*x*x)),col(0x361917),.011f*(1-.54f*sq(x)),Iris};
  });
 }
 void groom(Stage &S,float glow){
  RNG R{39711};
  for(int i=0;i<66400;++i){
   float a=TAU*R.r(),v=R.span(.18f,.99f);
   V p=body(a,v),q=p-body(a,v-.001f);
   V N=unit(cross(body(a+.001f,v)-p,q));
   float l=R.span(.023f,.072f);
   V keratin=N*l*.53f-unit(q)*l*.78f+R.v()*.007f;
   V n=A(N);
   float r=R.r();
   if(p.y>.01f&&len(abs(p.x)-.363f,p.y-.12f)<.167f&&p.z>.25f)continue;
   float f=1-sat(dot(n,S.eye.n*-1));
   float rim=sat(dot(n,S.sun));
   V c=V(.139f,.072f,.049f)*(.14f+glow*(.29f+.99f*sat(n.y)))+V(1.65f,1.37f,.51f)*sq(f)*(.12f+.62f*rim)*glow;
   c*=.47f+.99f*r;
   S.hair(loc(p-N*.012f),loc(p+keratin),.0017f,c,.71f,true);
  }
  for(int sign:{-1,1})for(int i=0;i<17;++i){
   V root(.167f*sign,-.135f+.045f*R.s(),.62f-.055f*R.r());
   V end=root+V(sign*R.span(.46f,.83f),R.span(-.31f,.138f),R.span(.11f,.25f));
   V prev=loc(root);
   for(int k=1;k<=13;++k){
    float u=k/13.f;
    V q=loc(mix(root,end,u)+Y*(.08f*sin(u*PI)));
    S.hair(prev,q,.0024f*(1-.79f*u),V(.61f,.41f,.22f)*(.19f+.94f*glow),.68f,true);
    prev=q;
   }
  }
 }
};
void hands(Stage &S,Exit &e){
 for(int sign:{-1,1}){
  float u=e.push(sign),t=e.t;
  float open=ss(.062f,.625f,u),dig=ss(.025f,.24f,u)-ss(.25f,.4f,u)+ss(.42f,.73f,u)-ss(.85f,.95f,u);
  float grip=ss(.33f,.88f,u);
  float pull=ss(.593f,.796f,t)+(sign>0?.25f:-.45f)*ss(.74f,.906f,t);
  V wrist=V(sign*(.119f+u*1.084f+.074f*dig),-.57f+.183f*open-.194f*pull,-1.01f+.911f*open+.16f*dig+.031f*pull);
  V shoulder(sign*.42f,-.84f,-1.42f);
  S.pipe(23,16,[&](float v){
   V p=bez(shoulder,shoulder+V(sign*.43f,.018f,0),wrist+V(-sign*.14f,-.22f,-.34f),wrist+Y*.08f,v);
   return Point{p,col(0x654232),(.211f+.073f*sin(v*PI))*(1-.95f*ss(.72f,1,v)),Velvet};
  });
  Axes A=Axes{}.turn(Z,sign*(.51f-1.18f*grip+.22f*pull)).turn(X,.28f*dig+.021f*grip+.13f*pull).turn(Y,sign*(.7f-.38f*grip+.11f*pull));
  V base=wrist+A.y*.144f;
  float scale=.42f+.58f*open;
  auto paw=[&](V p){return base+A(p)*scale;};
  S.oval(base,V(.269f,.336f,.167f)*scale,col(0xc55b46),Palm,A,28);
  S.oval(paw(V(0,-.04f,.147f)),V(.129f,.112f,.031f)*scale,col(0xe58169),Palm,A,21);
  S.oval(paw(V(-sign*.14f,-.063f,.119f)),V(.061f,.119f,.024f)*scale,col(0xd9795e),Palm,A,19);
  for(int i=0;i<5;++i){
   float d=(i-2)/2.f,thumb=i==0?1:0;
   V origin(d*.201f*sign,.099f-.064f*sq(d),.072f);
   V knuckle=origin+V(d*.068f*sign,.19f-.083f*sq(d),.072f);
   V tip=knuckle+V(d*.038f*sign,.166f-.052f*sq(d),.043f+.052f*dig-.077f*pull);
   S.pipe(16,11,[&](float u){
    float r=(.073f+.015f*gauss((u-.6f)/.136f))*(1-.29f*u);
    V p=bez(origin,knuckle,knuckle,tip,u);
    return Point{paw(p),mix(col(0xdf674c),col(0xffb296),u),r*scale,Palm};
   });
   S.oval(paw(tip),V(.056f,.061f,.047f)*scale,col(0xf4aa84),Palm,A,12);
   S.pipe(11,9,[&](float u){
    V p=tip-Y*.017f+V(d*sign*.063f*u,(.196f-.062f*sq(d))*u,.071f*u*u+.049f*u*dig-.114f*u*pull);
    return Point{paw(p),mix(col(0xd9ab7c),col(0xffebc8),u),scale*.056f*(1-.984f*pow(u,1.36f)),Claw};
   });
  }
 }
}
void take(int w,int h,int f){
 float t=f/143.f;
 Stage S(w,h);
 float drift=.019f*gauss((t-.37f)/.19f);
 S.aim(V(.13f-.17f*t,-.18f+.13f*t,4.21f),V(drift*sin(t*59),-.05f+drift*cos(t*73),-.3f),4.25f-.28f*ss(.38f,.985f,t));
 S.light(V(-.41f,.72f,-1),V(0,0,-.25f),5.31f,1044);
 Exit e(t);
 clay(S,e);hands(S,e);
 Mole m(t);m.model(S);
 S.cast=false;
 RNG G{12203};
 for(int i=0;i<256;++i){
  V p(G.s()*4.33f,-1.87f,G.span(-5.7f,-2.74f));
  V d(G.s()*.81f,G.span(1.47f,4.64f),G.s()*.84f);
  V c=mix(col(0x559c1c),col(0xf8f574),G.r());
  float w=G.span(.014f,.141f);
  S.mesh(2,10,[&](float v,float u){
   V point=p+d*u+V(.51f*sin(PI*u*.75f+.6f*t),.045f*cos(5*u),0)+X*(w*(v*2-1)*(1-u));
   return Point{point,c*(.24f+.76f*u),0,Grass};
  });
 }
 S.resolve([&](int k,V p,V N,V E,Film a){
   float flood=e.flood;
   if(a.tag==Grass)return a.c*1.12f+V(.072f,.16f,.028f);
   float l=dot(N,S.sun),v=S.shade(p,.017f,1.35f),ao=1-.71f*S.occlusion(k,N,.25f);
   float rim=sq(1-dot(N,E)),key=sat(l)*v;
   V H=unit(S.sun+E);
   if(a.tag==Soil||a.tag==Root){
    float light=e.probe(p);
    float grain=fbm3((a.s.x==0?p:a.s)*38,3);
    V c=a.c*(.78f+.38f*grain+.14f*noise3(p*143));
    V near=unit(V(-.47f,.38f,.81f));
    V bounce=V(1.12f,1.33f,.36f)*light+V(.39f,.68f,.31f)*flood*ss(1.64f,-.52f,p.z);
    V sun=V(2.46f,2.37f,1.05f)*(key*.85f*flood);
    return (bounce+sun+V(.316f,.22f,.17f)*(.24f+.87f*sat(dot(near,N))))*c*ao;
   }
   V R=reflect(-E,N);
   if(a.tag==Eye){
    if(m.blink<.095f)return V(.027f,.007f,.003f);
    float h=gauss(length(R-unit(V(-.64f,.7f,.47f)))/.27f);
    float h2=gauss(length(R-unit(V(.21f,.54f,.93f)))/.135f);
    return (V(.015f,.007f,.004f)+V(.125f,.051f,.023f)*sat(-N.y)+V(.18f,.28f,.32f)*sat(N.y)*.68f+V(2.82f)*(h+.62f*h2))*(.14f+.86f*flood);
   }
   float fill=sat(.18f+.83f*dot(N,unit(V(-.71f,.65f,.36f))));
   V front=V(.83f,.72f,.73f)*(.42f+fill)*(.19f+1.32f*flood);
   V c=a.c*(front+V(2.21f,2.06f,.92f)*key*flood)*ao;
   if(a.tag==Nose||a.tag==Palm||a.tag==Claw){
    float grain=noise3(p*144);
    c*=.91f+.087f*grain;
    if(a.tag==Palm||a.tag==Claw){
     c*=.65f+.52f*ao-.31f*ss(1.34f,1.77f,abs(p.x));
     float grit=noise3(p*49)+.65f*grain;
     float stain=ss(.77f,1.37f,grit)*ss(.96f,1.68f,abs(p.x));
     c=mix(c,c*V(.36f,.22f,.14f),stain*.86f);
    }
    c+=V(.79f,.38f,.19f)*(rim+.57f*sat(-l))*.18f*flood;
    c+=V(.41f,.27f,.21f)*pow(sat(dot(N,unit(V(-.31f,.61f,1)))),32.f)*flood;
   }
   if(a.tag==Velvet){
    c*=.95f+.31f*noise3(p*95);
    c+=V(.46f,.30f,.13f)*rim*flood*(.16f+.53f*key);
   }
   return c;
 },[&](V d){return V(1.4f,2.03f,.64f)+V(1,.89f,.8f)*gauss((d.x+.17f)/.24f);});
 m.groom(S,e.flood);
 S.print(4.76f-.61f*ss(.17f,.426f,t)-.37f*ss(.48f,.739f,t),11,12,.071f,.015f,1.03f,1.06f).write();
}
}
