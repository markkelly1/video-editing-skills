#pragma once
namespace dawn {
enum {Wood=1,Fur,Skin,Cornea,Teeth,Membrane,Rib,Blossom,Velum};
struct Gown {
 static constexpr int N=660;
 struct Ray {float d[9];int n=0;};
 vector<Ray> path=vector<Ray>(N*N);
 Lens light;
 Gown(){light.aim(N,N,V(.84f,1.99f,-7.1f),V(0,.14f,0),5.47f,Y,true);}
 void face(V a,V b,V c){
   Stage::tri(a,b,c,N,N,[&](int i,float u,float v){
    float d=a.z+(b.z-a.z)*u+(c.z-a.z)*v;
    Ray &ray=path[i];if(ray.n==9)return;
    for(int k=0;k<ray.n;++k)if(abs(ray.d[k]-d)<.009f)return;
    ray.d[ray.n++]=d;
   });
 }
 float layers(V p)const{
   if(control)return 1;
   V q=light.scan(p);
   auto cnt=[&](int x,int y){
    if(x<0||y<0||x>=N||y>=N)return 1.f;
    const Ray &r=path[y*N+x];int n=1;
    for(int k=0;k<r.n;++k)if(r.d[k]<q.z-.015f)++n;
    return float(n);
   };
   int i=int(q.x),j=int(q.y);return .25f*(cnt(i,j)+cnt(i+1,j)+cnt(i,j+1)+cnt(i+1,j+1));
 }
};
struct Wing {
 float t,open;
 int s;
 V palm,arm,elbow,foot;
 V tip[6];
 Wing(int sign,float t):t(t),s(sign){
  float unfold=ss(.063f,.445f,t)-ss(.714f,.984f,t);
  open=s>0?unfold:unfold*.12f;
  float f=open;
  if(s>0){
    arm=V(-.421f,.19f,-.15f);
    foot=V(-.325f,1.37f,-.16f);
    elbow=mix(V(.621f,.36f,.239f),V(.47f,.22f,-.391f),f);
    palm=mix(V(.082f,-.754f,1.17f),V(1.47f,-.784f,.063f),f);
    tip[0]=mix(V(-.46f,-.061f,1.03f),V(2.76f,-.27f,-.14f),f);
    tip[1]=mix(V(-.31f,.69f,1.08f),V(2.27f,.635f,-.21f),f);
    tip[2]=mix(V(.309f,1.162f,.71f),V(1.53f,1.12f,.02f),f);
    tip[3]=mix(V(.873f,1.04f,.51f),V(.81f,1.041f,-.284f),f);
    tip[4]=mix(V(.885f,.62f,.28f),V(.236f,1.24f,-.17f),f);
    tip[5]=foot;
  }else{
    arm=V(-.934f,.224f,-.17f);elbow=V(-1.236f,.41f,.12f);
    foot=V(-.89f,1.39f,-.16f);
    palm=V(-1.43f-.3f*f,-.73f,.33f);
    tip[0]=V(-1.84f,-.04f,.08f);
    tip[1]=V(-1.71f,.62f,.25f);
    tip[2]=V(-1.37f,1.21f,.08f);
    tip[3]=V(-1.24f,1.17f,.32f);
    tip[4]=V(-1.12f,1.26f,.04f);
    tip[5]=foot;
  }
 }
 V finger(int j,float u)const{
  V end=tip[j];
  float f=sin(u*PI);
  float buckle=(j%2?.093f:-.111f)*(1-open)*f;
  float x=0;
  if(s==1&&j>=3)x=.33f*f*(1-open);
  return mix(palm,end,u)+V(x+.034f*sin(u*6.3f)*s,.063f*f,buckle+.039f*sin(u*6)*s);
 }
 void draw(Stage &S,Gown &G){
  auto rib=[&](V p,V q,float r,float r2){
   S.pipe(12,11,[&](float u){return Point{mix(p,q,u),col(0x63321f),mix(r,r2,u),Rib};});
  };
  rib(arm,elbow,.117f,.073f);rib(elbow,palm,.067f,.047f);
  S.oval(palm,V(.065f,.069f,.053f),col(0x522725),Rib);
  S.pipe(12,8,[&](float u){
   V q=palm+V(s*(.127f*sin(u*2.29f)),.034f*u-.112f*sin(2.73f*u),.077f*u);
   return Point{q,mix(col(0x512019),col(0xffbc72),u),.031f*(1-.97f*u),Rib};
  });
  for(int j=0;j<6;++j){
   S.pipe(30,8,[&](float u){
    V p=finger(j,u);
    float r=(.031f-.023f*u)+.006f*gauss((u-.61f)/.053f);
    return Point{p,col(0x6b301e),r,Rib};
   });
  }
  // The inner membrane joins the wing to the flank and both long bones.
  S.mesh(48,41,[&](float u,float v){
   V upper=finger(5,1-u);
   V lower=u<.51f?mix(arm,elbow,u/.51f):mix(elbow,palm,(u-.51f)/.49f);
   V q=mix(upper,lower,v);
   q.z-=.116f*sin(PI*v)*sin(PI*u)*(.83f+.38f*sin(47*u));
   return Point{q,V(u,v,.24f),V(open,1,1.8f),Membrane};
  });
  for(int j=0;j<5;++j){
   int I=34,J=49;
   vector<V> last(I+1),cur(I+1);
   vector<Point> net((I+1)*(J+1));
   for(int i=0;i<=J;++i){
    float u=float(i)/J;
    V a=finger(j,u),b=finger(j+1,u),side=unit(b-a);
    for(int k=0;k<=I;++k){
     float v=float(k)/I;
     float edge=sin(v*PI);
     float flute=edge*sqrt(u)*(.81f+.23f*cos(3*u));
     float wave=sin(3.93f*PI*v+.41f*sin(4*u));
     float freq=.201f*(1-open)+.123f;
     // Broad valley and its finer pleats. The tucked pleats turn back across a light ray.
     float depth=flute*freq*(.72f+.57f*wave);
     V p=mix(a,b,v)+V(0,-.106f*edge*u*u,-depth);
     p+=side*(flute*(1-.44f*open)*.132f*cos(v*PI*3.94f));
     float vein=gauss((v-.33f-.083f*sin(u*7))/.024f)+gauss((v-.639f+.13f*cos(6*u))/.024f);
     net[i*(I+1)+k]=Point{p,V(u,v,vein),V(open,abs(wave),j*.271f),Membrane};
     cur[k]=G.light.scan(p);
     if(k&&i){
      G.face(cur[k-1],last[k-1],cur[k]);G.face(cur[k],last[k-1],last[k]);
     }
    }
    cur.swap(last);
   }
   S.mesh(I,J,[&](float x,float y){return net[int(y*J+.5f)*(I+1)+int(x*I+.5f)];});
  }
 }
};
struct Fox {
 V p;
 float size,blink,yawn;
 Axes A;
 V q(V v)const{return p+A(v*size);}
 void face(Stage &S){
  V cream=col(0xd39e6f),gold=col(0x95532d),dark=col(0x41242a);
  auto oval=[&](V p,V rad,V c,int tag,int N=20){
    S.oval(q(p),rad*size,c,tag,A,N);
  };
  oval(V(0,.046f,-.101f),V(.469f,.438f,.437f),size>.8f?gold:cream,Fur,39);
  for(int s:{-1,1}){
   // Cup a large pointed ear, raising the outside lip and hollowing its centre.
   auto ear=[&](float u,float v){
    float width=(.159f+.109f*sin(v*PI))*(1-.95f*pow(v,1.64f));
    float x=.302f+.259f*v+width*(2*u-1);
    float y=.116f+.644f*v-.113f*sq(u-.52f);
    float rim=ss(.31f,.5f,abs(u-.5f));
    float z=.013f+.156f*(rim-.371f)+.111f*v+.007f*sin(28*v);
    return Point{q(V(x*s,y,z)),mix(col(0xad5143),dark,rim),V(u,v,0),Skin};
   };
   S.mesh(31,22,ear);
   for(int k=0;k<=1;++k)S.pipe(23,7,[&](float u){
    return Point{ear(k,u).p,dark,.026f*size*(1-.49f*u),Fur};
   });
   V eye(.209f*s,.056f,.289f);
   oval(eye,V(.119f,.106f,.069f),dark,Fur,23);
   oval(eye+Z*.034f,V(.083f,.089f*blink,.066f),col(0x1c0e0d),Cornea,29);
   S.pipe(20,7,[&](float u){
    return Point{q(eye+V(.093f*cos(PI*u),(.093f*blink-.006f)*sin(u*PI),.093f+.024f*(1-blink))),dark,.013f*size,Skin};
   });
   oval(V(s*.123f,-.113f,.329f),V(.147f,.113f,.122f),cream,Fur,23);
  }
  oval(V(0,-.205f-.082f*yawn,.324f),V(.166f,.104f+.137f*yawn,.126f),gold,Fur,29);
  oval(V(0,-.205f-.092f*yawn,.418f),V(.137f,.018f+.116f*yawn,.052f),col(0x32101e),Velum,29);
  if(yawn>.031f){
   oval(V(0,-.226f-.149f*yawn,.446f),V(.083f,.063f*yawn,.029f),col(0xf16b77),Skin);
   for(int s:{-1,1})S.pipe(10,8,[&](float u){
    return Point{q(V(.081f*s,-.181f-.076f*u*yawn,.455f)),col(0xffe2ad),.019f*size*(1-u)*yawn,Teeth};
   });
  }
  // Taper the nose leather and recess the nostrils.
  S.mesh(34,18,[&](float u,float v){
    float a=TAU*u,b=PI*(v-.5f);
    V p(.137f*sin(a)*cos(b)*(.71f+.46f*v),-.079f+.086f*sin(b),.451f+.063f*cos(b)*cos(a));
    return Point{q(p),col(0x35151c),p,Skin};
  });
  for(int s:{-1,1})oval(V(.045f*s,-.069f,.505f),V(.027f,.016f,.011f),col(0x0f0709),Velum,12);
 }
 void hairs(Stage &S){
  RNG g{14775};
  for(int i=0;i<18200;++i){
   float x=g.s(),a=g.r()*TAU;
   V n(cos(a)*sqrt(1-x*x),x,sin(a)*sqrt(1-x*x));
   V point=V(.469f,.438f,.437f)*n+V(0,.046f,-.101f);
   if(point.z>.197f&&point.y<.19f&&abs(point.x)<.34f)continue;
   V end=point+n*g.span(.015f,.058f)+g.v()*.012f;
   float light=sat(dot(A(n),S.sun));
   V c=(size>.8f?V(.183f,.091f,.044f):V(.41f,.26f,.137f))*(.52f+.67f*g.r())+V(1.67f,.53f,.11f)*light*light;
   S.hair(q(point-n*.003f),q(end),.0018f*size,c,.77f,true);
  }
  for(int s:{-1,1})for(int j=0;j<10;++j){
   V a(.149f*s,-.097f+.026f*g.s(),.408f);
   V b=a+V(g.span(.17f,.29f)*s,g.s()*.096f,.087f);
   S.hair(q(a),q(b),.0012f*size,V(.72f,.48f,.25f),.63f);
  }
 }
};
void tree(Stage &S){
 S.cast=false;
 for(int i:{-1,1})S.mesh(46,72,[&](float u,float v){
  float a=u*TAU,y=v*5.4f-2.7f;
  float r=.78f+.12f*fbm(a*6,y*1.4f,4);
  return Point{V((2.43f+.19f*y)*i+r*cos(a),y,-1.52f+r*sin(a)),col(0x652f21),0,Wood};
 });
 S.pipe(60,22,[&](float t){
  V p(-3.0f+6*t,1.64f+.31f*sin(t*6-3),-.24f+.08f*cos(7*t));
  return Point{p,col(0x47221b),.174f+.046f*sin(32*t),Wood};
 });
 RNG R{21412};
 for(int j=0;j<157;++j){
  V root(R.s()*7,R.span(-4.1f,2.44f),R.span(-14.7f,-4.19f));
  float l=R.span(.29f,.86f);
  S.oval(root,V(l,l*.41f,l),mix(col(0xd67127),col(0x503b48),R.r()),Blossom,Axes{}.turn(Z,R.s()*.21f),11);
 }
 S.cast=true;
}
void take(int w,int h,int frame){
 float t=frame/143.f;
 Wing right(1,t),left(-1,t);
 float open=right.open;
 float wake=ss(.36f,.59f,t)-ss(.669f,.805f,t);
 Stage S(w,h);
 S.aim(V(-.62f+.91f*t,-.43f+.26f*t,5.36f),V(-.33f+.33f*open,.239f,.231f),4.66f+.46f*open);
 S.light(V(.84f,1.99f,-7.1f),V(0,.14f,0),5.47f,1296);
 tree(S);
 Gown G;
 S.oval(V(-.634f,.439f,-.099f),V(.594f,.772f,.53f),col(0x462627),Fur,Axes{}.turn(Z,.07f),38);
 for(int s:{-1,1}){
  V a(-.64f+.29f*s,.74f,-.22f),b(-.64f+.271f*s,1.459f+.058f*s,-.27f);
  S.pipe(19,12,[&](float u){return Point{mix(a,b,u),col(0x462224),.173f-.127f*u,Fur};});
  for(int i=0;i<4;++i){
   S.pipe(12,8,[&](float v){
    float k=v*PI;
    V p=b+V(i*.044f-.072f,.244f*sin(k)+.029f,.202f*cos(k));
    return Point{p,col(0x643024),.026f*(1-.57f*v),Rib};
   });
  }
 }
 left.draw(S,G);right.draw(S,G);
 float bob=sin(6*t)*.041f;
 float yaw=.29f-.66f*ss(.197f,.46f,t)+.51f*ss(.68f,1,t);
 float blink=1-.97f*(ss(.571f,.591f,t)-ss(.613f,.653f,t));
 Fox mother={V(-.792f,-.146f+bob,.388f),.967f,blink,0,Axes{}.turn(Y,yaw).turn(X,.06f).turn(Z,PI+.164f-.29f*open)};
 float yawn=ss(.411f,.554f,t)-ss(.58f,.718f,t);
 Fox child={V(.094f,-.097f+.125f*wake+.322f*(1-open),.272f+.23f*wake),.674f,.13f+.87f*open*(1-yawn),yawn,Axes{}.turn(Y,-.33f).turn(X,.19f-.34f*yawn).turn(Z,PI-.21f+.16f*wake)};
 S.oval(V(-.049f,.238f,.078f),V(.297f,.384f,.304f),col(0x924a34),Fur,{},34);
 child.face(S);mother.face(S);
 // Tiny folded forearms grip the mother's coat.
 for(int j=0;j<2;++j){
  V a=V(-.024f,.28f+.192f*j,.286f),b=a+V(-.324f,.065f-.051f*j,.096f);
  S.pipe(12,9,[&](float u){return Point{mix(a,b,u)+Y*(.036f*sin(u*PI)),col(0x6f3227),.05f-.023f*u,Fur};});
  for(int k=0;k<3;++k)S.pipe(8,7,[&](float u){
    return Point{b+V(-.071f*u,.027f*(k-1),-.04f*u*u),col(0xbc7050),.016f*(1-.76f*u),Rib};
  });
 }
 S.resolve([&](int k,V p,V N,V E,Film a){
  float visible=S.shade(p,.014f,1.16f);
  float ambient=sat(dot(N,unit(V(-.71f,.63f,.71f))))*.64f+.31f;
  float ao=1-.64f*S.occlusion(k,N,.32f);
  V H=unit(V(-.63f,.76f,1.03f));
  float spec=pow(sat(dot(H,N)),28.f);
  float rim=sq(1-dot(E,N));
  if(a.tag==Membrane){
   float layers=G.layers(p);
   float fibre=fbm(a.c.x*32,a.c.y*14+a.s.z*22,3)+.53f*noise(a.c.x*17,a.c.y*139);
   float vein=gauss((a.c.y-.36f-.077f*sin(7*a.c.x))/.009f)+gauss((a.c.y-.6f+.14f*cos(9*a.c.x))/.011f);
   float density=.94f+.19f*a.s.y+.14f*fibre+.32f*a.c.z+.34f*ss(.96f,1.8f,a.s.z)+.37f*vein;
   density+=.29f*ss(.64f,.08f,a.c.x);
   V tint=vecexp(-V(.86f,2.06f,3.65f)*layers*density);
   V trans=V(2.13f,1.41f,.82f)*tint*(.4f+.6f*abs(dot(N,S.sun)));
   return trans+V(.052f,.017f,.031f)*ao*(.64f+.17f*fibre);
  }
  if(a.tag==Blossom)return a.c*(.59f+.41f*N.y)+V(.23f,.083f,.025f);
  if(a.tag==Cornea){
   V r=reflect(-E,N);
   return V(.018f,.006f,.009f)+V(.114f,.043f,.023f)*sat(-N.y)+V(.065f,.071f,.121f)*sat(N.y)+V(2.4f)*gauss(length(r-unit(V(-.63f,.84f,.36f)))/.26f);
  }
  V c=a.c*(V(.98f,.86f,1.09f)*ambient+V(1.66f,.76f,.36f)*visible*sat(dot(S.sun,N)))*ao;
  if(a.tag==Wood)c*=.36f+.26f*fbm3(p*V(19,3,16));
  if(a.tag==Skin)c+=V(.18f,.039f,.033f)*visible+V(.17f,.11f,.07f)*spec;
  if(a.tag==Fur||a.tag==Rib)c*=.89f+.31f*noise3(p*115)+.14f*noise3(p*V(37,12,31));
  return c+V(.68f,.24f,.051f)*rim*visible;
 },[](V d){
  float sun=gauss((d.x-.23f)/.19f)*gauss((d.y-.21f)/.18f);
  return V(1.42f,.59f,.197f)+V(2.66f,1.8f,.61f)*sun;
 });
 RNG pile{971};
 for(int k=0;k<30450;++k){
  float a=pile.r()*TAU,x=pile.s();
  V n(cos(a)*sqrt(1-x*x),x,sin(a)*sqrt(1-x*x));
  V p=V(-.634f,.439f,-.099f)+rot(n*V(.594f,.772f,.53f),Z,.07f);
  V q=p+n*pile.span(.01f,.038f)+V(0,pile.span(.013f,.067f),0)+pile.v()*.009f;
  float scatter=sat(dot(n,S.sun));
  V c=mix(V(.052f,.014f,.015f),V(.171f,.051f,.021f),ss(.87f,.21f,p.y))*(.48f+pile.r());
  c+=V(1.63f,.74f,.21f)*sq(scatter);
  if(p.y>.01f)S.hair(p-n*.008f,q,.00234f,c,.78f,true);
 }
 child.hairs(S);mother.hairs(S);
 S.print(4.827f-.28f*wake,16,14,.064f,.014f,.92f,1.08f).write();
}
}
