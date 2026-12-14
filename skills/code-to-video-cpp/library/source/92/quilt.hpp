#pragma once
namespace quilt {
enum{Frond=1,Wet,Hide,Pad,Nose,Sclera,Cornea,Root,Reed,Nail,Air};
struct Swim {
 float t;
 V p;
 Axes A;
 Swim(float t):t(t){
   float dive=ss(.067f,.259f,t)-ss(.36f,.65f,t);
   p=V(-3.92f+9.64f*t,-.241f+.034f*sin(t*37)-.314f*dive,-.18f+.24f*sin(6*t));
   A=Axes{}.turn(Y,-.56f+.349f*ss(.21f,.604f,t)-.074f*sin(10*t)).turn(Z,.042f*cos(31*t)+.057f*ss(.31f,.51f,t));
 }
 V pos(V q)const{return p+A(q);}
 V paw(int s,int j,V &base,V &hinge,float &phase)const{
   phase=t*39+(s>0?0:PI)+j*2.29f;
   float drive=sin(phase);
   V shoulder(j?-.503f:.445f,-.045f,s*.265f);
   V endpoint=shoulder+V((j?-.213f:.048f)+.332f*cos(phase),-.416f-.148f*drive,s*(.204f+.064f*drive));
   V d=endpoint-shoulder;
   V bend=unit(cross(d,Z))*(j?-1:1);
   V elbow=shoulder+d*.5f+bend*sqrt(max(.0f,.125f-.25f*norm2(d)));
   base=pos(shoulder);hinge=pos(elbow);
   return pos(endpoint);
 }
 V muzzle(float u,float a)const{
   // Round the forehead into a blunt rectangular muzzle rather than a pointed snout.
   float x=.389f+u*1.156f;
   float w=ss(.0f,.254f,u)*(.411f-.107f*ss(.5f,.839f,u))*(1-.364f*ss(.869f,1,u));
   float y=.149f-.029f*u+.034f*sin(33*t);
   float h=.452f*ss(.0f,.236f,u)-.127f*ss(.51f,.826f,u)-.094f*ss(.896f,1,u);
   return V(x,y+h*spow(cos(a),.774f),w*spow(sin(a),.773f));
 }
 void model(Stage &S)const{
   V brown=col(0x965832);
   S.mesh(91,48,[&](float u,float v){
    float a=u*TAU,b=(v-.5f)*PI;
    V q(cos(a)*.91f*cos(b),.527f*sin(b),.503f*sin(a)*cos(b));
    q.y+=.033f*cos(q.x*4);
    return Point{pos(q),mix(brown,col(0xd39862),ss(.03f,-.491f,q.y)),q,Hide};
   });
   S.mesh(75,54,[&](float u,float v){
     V q=muzzle(v,u*TAU);
     return Point{pos(q),mix(col(0xbb7741),col(0x94512d),ss(.58f,1,v)),q,Hide};
   });
   float y=.12f+.034f*sin(33*t);
   S.oval(pos(V(1.516f,y,.0f)),V(.134f,.219f,.241f),col(0x57322b),Nose,A,33);
   S.oval(pos(V(1.308f,y-.213f,0)),V(.246f,.094f,.19f),col(0x89472d),Pad,A,28);
   for(int s:{-1,1}){
    S.oval(pos(V(1.588f,y+.029f,s*.133f)),V(.049f,.044f,.051f),col(0x1b1012),Nose,A,20);
    S.pipe(18,7,[&](float u){
     V q(1.591f-.251f*u,y-.168f-.055f*sq(u),s*(.093f+.137f*u));
     return Point{pos(q),col(0x281417),.012f*(1-.51f*u),Nose};
    });
    V cheek(1.061f,-.009f,s*.214f);
    S.oval(pos(cheek),V(.259f,.157f,.121f),col(0xb77343),Hide,A,28);
    V eye(.951f,.184f,s*.377f);
    S.oval(pos(eye),V(.104f,.113f,.054f),col(0x784024),Pad,A,26);
    float blink=1-.962f*(ss(.407f,.438f,t)-ss(.449f,.486f,t));
    S.oval(pos(eye+V(.021f,-.006f,s*.032f)),V(.074f,.081f*blink,.054f),col(0x321e17),Cornea,A,30);
    S.pipe(16,7,[&](float u){
     V q=eye+V(.092f*cos(u*PI)+.015f,.086f*blink*sin(u*PI)-.009f,s*(.063f+.026f*sin(u*PI)));
     return Point{pos(q),col(0x532b1a),.012f,Nose};
    });
    V ear(.608f,.433f,s*.289f);
    Axes flap=A.turn(A.z,.211f+.18f*cos(21*t)).turn(A.x,s*.41f);
    S.oval(pos(ear),V(.145f,.158f,.067f),col(0x724121),Hide,flap,25);
    S.oval(pos(ear)+flap.z*.045f*s,V(.103f,.113f,.026f),col(0x372520),Nose,flap,18);
    for(int j=0;j<2;++j){
     V start,hinge;float phase;
     V toe=paw(s,j,start,hinge,phase);
     S.pipe(32,19,[&](float u){
      float bend=ss(.331f,.674f,u);
      V q=bez(start,mix(start,hinge,.944f),mix(toe,hinge,.917f),toe,u);
      float width=(j?.216f:.168f)*(1-.31f*ss(.24f,.62f,u));
      width=mix(width,.066f,ss(.54f,.997f,u));
      return Point{q,mix(col(0xb66b34),col(0x8e5030),u),width,Hide};
     });
     Axes foot=A.turn(A.z,-1.56f-.85f*sin(phase-.47f)).turn(A.x,.21f*s);
     S.oval(toe+foot.x*.079f,V(.134f,.059f,.085f),col(0x684433),Pad,foot,22);
     int count=j?3:4;
     for(int k=0;k<count;++k){
      float digit=(k-.5f*(count-1))*.051f;
      V end=toe+foot(V(.254f-.65f*abs(digit),.01f,(1.42f+.31f*sin(phase))*digit));
      V knuckle=toe+foot(V(.103f,0,.82f*digit));
      S.pipe(9,7,[&](float v){
       return Point{mix(knuckle,end,v)+foot.y*(.021f*sin(v*PI)),col(0x8d5338),.031f-.011f*v,Pad};
      });
      S.oval(end,V(.034f,.022f,.023f),col(0x534233),Nail,foot,10);
     }
    }
   }
 }
 void fur(Stage &S)const{
  RNG R{18639};
  for(int j=0;j<53600;++j){
   RNG R{hash32(94871u+j)};float a=R.r()*TAU,x=R.s();
   V q,n;
   if(j<24700){
    float u=R.span(.119f,.978f);
    q=muzzle(u,a);
    n=unit(cross(muzzle(u,a+.002f)-q,muzzle(u+.002f,a)-q));
    if(n.z*q.z+n.y*(q.y-.149f)<0)n=-n;
    if(abs(q.x-.951f)<.104f&&abs(q.y-.184f)<.094f)continue;
   }else{
    n=V(cos(a)*sqrt(1-x*x),x,sin(a)*sqrt(1-x*x));
    q=V(.91f,.527f,.503f)*n;q.y+=.033f*cos(q.x*4);
   }
   float len=R.span(.013f,.052f);
   V end=q+(n*.55f-X*.84f)*len+R.v()*.009f;
   V light=unit(V(-.4f,.77f,.45f));
   V c=V(.287f,.121f,.047f)*(.21f+.59f*sat(n.z)+.31f*sat(-n.y))+V(1.39f,.77f,.19f)*sq(sat(dot(n,light)));
   S.hair(pos(q-n*.009f),pos(end),.00198f,c*(.38f+R.r()),.69f,true);
  }
  // Continue the guard hairs from each shoulder over the flexing upper arm.
  for(int s:{-1,1})for(int j=0;j<2;++j){
   V start,hinge;float phase;
   V foot=paw(s,j,start,hinge,phase);
   for(int i=0;i<4180;++i){
    float u=R.span(.09f,.927f);
    auto centre=[&](float v){return bez(start,mix(start,hinge,.944f),mix(foot,hinge,.917f),foot,v);};
    float width=(j?.216f:.168f)*(1-.31f*ss(.24f,.62f,u));
    width=mix(width,.066f,ss(.54f,.997f,u));
    V d=unit(centre(u+.014f)-centre(u));
    V n=rot(unit(cross(d,A.z)),d,R.r()*TAU);
    V p=centre(u)+n*width;
    V c=V(.31f,.122f,.044f)*(.22f+.64f*sat(n.z))*(.41f+R.r());
    S.hair(p-n*.01f,p+n*.016f+d*R.span(.011f,.042f),.0017f,c,.71f,true);
   }
  }
  for(int s:{-1,1})for(int j=0;j<17;++j){
   V a(1.416f,.058f+.052f*R.s(),.188f*s);
   V end=a+V(.167f+.137f*R.s(),R.s()*.114f,s*R.span(.113f,.39f));
   V prev=pos(a);
   for(int i=1;i<=9;++i){
    float u=i/9.f;
    V point=pos(mix(a,end,u)-Y*.034f*sin(u*PI));
    S.hair(prev,point,.002f*(1-.79f*u),V(.65f,.5f,.31f),.6f,true);
    prev=point;
   }
  }
 }
};
struct Rosette {V p,rest,v;float r,hue,angle;};
struct Pool {
 vector<Rosette> buds;
 int frame=-1;
 Pool(){
  RNG R{3356};
  for(int j=0;j<49;++j)for(int i=0;i<67;++i){
   V p((i-33)*.17f+.085f*(j%2)+.032f*R.s(),.012f*R.s(),1.88f-j*.146f+.031f*R.s());
   float r=R.span(.071f,.112f);
   buds.push_back({p,p,0,r,R.r(),R.r()*TAU});
  }
 }
 void advance(int last){
  while(frame<last){
   ++frame; Swim s(frame/143.f);
   for(int pass=0;pass<2;++pass){
    for(auto &b:buds){
     float x=b.p.x-s.p.x,z=b.p.z-s.p.z;
     V f=(b.rest-b.p)* .016f;
     if(pass==0){
      float radial=gauss((x-.44f)/1.014f)*gauss(z/.481f);
      f+=V(.006f,0,.008f*copysignf(1.f,z))*radial;
      V local=s.A.local(b.p-s.p);
      float width=.239f+.178f*gauss(local.x/.64f);
      if(local.x>=-.77f&&local.x<=1.46f){
       float edge=width*ss(-.81f,-.23f,local.x)*ss(1.5f,1.17f,local.x);
       float penetration=max(.0f,edge-abs(local.z));
       f+=s.A.z*copysignf(.43f*penetration,local.z);
      }
      if(!control)for(int side:{-1,1})for(int limb=0;limb<2;++limb){
       V a,h;float phase;V q=s.paw(side,limb,a,h,phase);
       float weight=gauss((b.p.x-q.x)/.34f)*gauss((b.p.z-q.z)/.52f);
       float strength=ss(.04f,.84f,sin(phase));
       f+=V(-.11f,.0f,.164f*side)*weight*strength;
      }
      b.v=b.v*.738f+f;
      b.p+=b.v;b.angle+=.74f*b.v.z;
     }
    }
    // Local collision and weak sticking between neighbouring rosettes in the surface plane.
    constexpr int U=62,J=47;
    int cell[U*J];std::fill_n(cell,U*J,-1);
    int link[3500];
    for(int i=0;i<int(buds.size());++i){
     Rosette &a=buds[i];
     int x=clip((a.p.x+6.61f)/.219f,1,U-2),z=clip((a.p.z+6.39f)/.219f,1,J-2);
     for(int l=-1;l<=1;++l)for(int r=-1;r<=1;++r){
      for(int k=cell[(z+l)*U+x+r];k>=0;k=link[k]){
       Rosette &b=buds[k];
       V d=a.p-b.p;d.y=0;
       float distance=max(length(d),.0001f);
       float delta=(a.r+b.r)*.912f-distance;
       if(delta<-.025f)continue;
       V correction=d*((delta>0?.37f:.043f)*delta/distance);
       a.p+=correction;b.p-=correction;
      }
     }
     link[i]=cell[z*U+x];cell[z*U+x]=i;
    }
   }
  }
 }
 void draw(Stage &S,float t){
  S.cast=false;
  for(const auto &b:buds){
   V test=S.eye.scan(b.p);
   if(test.z<=0||test.x<-.15f*S.w||test.x>1.15f*S.w||test.y<-.32f*S.h||test.y>1.15f*S.h)continue;
   V p=b.p+Y*(.028f*noise(b.p.x*3,b.p.z*4-2*t)+.071f*length(b.v));
   V c=mix(col(0x287226),col(0xb9d73a),b.hue);
   for(int j=0;j<3;++j){
    float a=b.angle+j*TAU/3;
    V axis(cos(a),0,sin(a)),side=cross(axis,Y);
    float l=b.r*(j==0?1.53f:1.23f);
    S.mesh(4,6,[&](float v,float u){
     float h=2*v-1;
     V q=p+axis*(l*u)+side*(l*.55f*h*sqrt(sat(1-sq(2*u-1))));
     q.y+=l*(.117f*h*h+.081f*sin(PI*u)+.123f*u*cos(a+t));
     return Point{q,c*(1-.163f*j),V(u,h,b.hue),Frond};
    });
   }
  }
 }
 void roots(Stage &S,float t){
  RNG g{4516};
  for(const auto &b:buds){
   V p=b.p+Y*(.028f*noise(b.p.x*3,b.p.z*4-2*t)+.071f*length(b.v));
   float length=g.span(.034f,.19f);
   V q=p+V(.012f*cos(p.x*11+7*t),-length,.021f*sin(p.z*4+t))-b.v*.74f;
   S.hair(p,q,.0027f,mix(V(.07f,.11f,.022f),V(.54f,.64f,.14f),g.r()),.73f,true);
  }
 }
};
void bubbles(Stage &S,float t){
 RNG G{42817};
 for(int side:{-1,1})for(int limb=0;limb<2;++limb){
  for(int k=0;k<8;++k){
   float cycle=(TAU*k+1.62f-(side>0?0:PI)-limb*2.29f)/39;
   for(int m=0;m<15;++m){
    float birth=cycle+G.s()*.033f,dt=t-birth;
    float size=G.span(.005f,.028f);
    V flow=G.v();
    if(dt<.0f||dt>.309f)continue;
    Swim old(birth);
    V a,b;float phase;V pt=old.paw(side,limb,a,b,phase);
    pt+=V(-.118f,.047f,side*.066f)+V(-1.73f,3.71f,.13f*side)*dt+flow*(.033f+.726f*dt);
    float r=size*ss(0,.028f,dt)*ss(.01f,-.067f,pt.y)*ss(.309f,.28f,dt);
    if(r<.0005f)continue;
    S.oval(pt,V(r,r*.9f,r),V(.038f,.144f,.161f),Air,{},9);
   }
  }
 }
}
void shafts(Stage &S,const Pool &pool,float t){
 // Project the open water between rosettes onto a coarse grid and integrate it down each sight line.
 constexpr int M=224,J=161;
 Frame map(M,J);
 for(auto &b:pool.buds){
   int x=(b.p.x+5.61f)*20,z=(b.p.z+5.46f)*20;
   if(x>0&&x<M-1&&z>0&&z<J-1)map(x,z)+=V(.62f);
 }
 map.blur(3,2);
 Frame veil(S.w0/3,S.h0/3);
 for(int j=0;j<veil.h;++j)for(int i=0;i<veil.w;++i){
  int x=i*S.w/veil.w,y=j*S.h/veil.h;
  V d=S.eye.ray(x,y);
  float end=min(4.74f,S.z[y*S.w+x]);
  float light=0;
  for(int s=0;s<16;++s){
   V p=S.eye.p+d*(end*(s+.5f)/16);
   float depth=-p.y;
   V q=p+V(-.336f,1,-.113f)*depth;
   float m=map.sample((q.x+5.61f)*20,(q.z+5.46f)*20).x;
   light+=ss(.052f,.011f,m)*ss(2.63f,.37f,depth)*ss(-.63f,.39f,-q.z+1.71f);
  }
  veil(i,j)=V(.056f,.133f,.064f)*light*(end/58.f);
 }
 veil.blur(2,1);
 for(int j=0;j<S.h;++j)for(int i=0;i<S.w;++i){
   int k=j*S.w+i;
   S.image.px[k]+=veil.sample(float(i)*veil.w/S.w,float(j)*veil.h/S.h);
 }
}
void take(int w,int h,int frame){
 float t=frame/143.f;
 static Pool pool;
 if(frame<pool.frame)pool=Pool();
 pool.advance(frame);
 Swim capy(t);
 float pan=ss(.016f,.761f,t);
 Stage S(w,h);
 S.aim(V(-.94f+2.19f*pan,-1.363f-.72f*pan,2.91f-.51f*pan),V(-.89f+1.94f*pan,-.506f+.453f*pan,-.04f),4.71f+.11f*pan);
 S.light(V(-.39f,.91f,-.15f),V(0,-.1f,0),5.18f,897);
 capy.model(S);
 pool.draw(S,t);
 bubbles(S,t);
 RNG G{4623};
 for(int i=0;i<101;++i){
  V p(G.s()*6,-2.74f,G.span(-5.14f,-2.21f));
  float length=G.span(1.43f,2.87f);
  S.mesh(3,13,[&](float u,float v){
   V q=p+V((u-.5f)*.091f*(1-v)+.18f*sin(v*5+t+p.z),v*length,.136f*sin(4*v));
   return Point{q,col(0x135346),0,Reed};
  });
 }
 S.resolve([&](int k,V p,V N,V E,Film a){
  float fog=ss(2.14f,6.56f,S.z[k]);
  float facing=dot(E,N);
  float rim=sq(1-facing);
  V c=a.c;
  if(a.tag==Air){
   V r=reflect(-E,N);
   V c=V(.039f,.138f,.109f)+V(.27f,.21f,.091f)*sat(-N.y);
   c+=V(.69f,1.12f,.76f)*sq(1-facing);
   c+=V(2.13f,2.62f,1.67f)*gauss(length(r-unit(V(.31f,.94f,.14f)))/.42f);
   return c;
  }else if(a.tag==Frond){
   float u=a.s.x,v=abs(a.s.y);
   float rib=gauss(v/.056f)+.58f*gauss(sin((u-.223f*v)*13)/.134f);
   float edge=ss(.64f,.95f,v);
   float light=sat(-dot(S.sun,N));
   c*=.27f+light*.76f+.65f*rib;
   c+=V(.11f,.18f,.034f)*edge;
  }else if(a.tag==Reed){
   c*=.69f;
  }else if(a.tag==Cornea){
   V r=reflect(-E,N);
   c+=V(.121f,.151f,.1f)*ss(-.3f,.7f,r.y)+V(2.31f)*gauss(length(r-unit(V(.42f,.261f,.88f)))/.25f);
  }else{
   float vis=S.shade(p,.019f,1.24f);
   float ao=1-.67f*S.occlusion(k,N,.193f);
   float sun=sat(dot(N,S.sun));
   float fill=.33f+.58f*sat(dot(N,unit(V(.621f,-.33f,.91f))));
   c*=V(.87f,.82f,.67f)*fill+V(1.35f,1.13f,.62f)*sun*vis;
   c*=ao;
   if(a.tag==Hide)c*=.89f+.21f*noise3(p*114);
   else c+=V(.167f,.16f,.07f)*pow(sat(dot(N,unit(V(.62f,.03f,.79f)))),17.f);
   c+=V(.79f,.45f,.14f)*rim*(.09f+.37f*vis);
  }
  return mix(c,V(.013f,.137f,.102f),fog*.96f);
 },[&](V d){
   float shine=gauss((d.x+.117f)/.33f);
   float ceiling=ss(.184f,.473f,d.y);
   float cover=ss(.1f,.9f,fbm(5*d.x,6*d.z+11*d.y,4));
   shine*=1-.53f*cover;
   return mix(V(.013f,.137f,.102f),V(.27f,.77f,1.08f)+V(.97f,.78f,.392f)*shine,ceiling);
 });
 pool.roots(S,t);
 capy.fur(S);shafts(S,pool,t);
 S.print(2.44f+.041f*pan,8,9,.084f,.013f,.83f,1.11f).write();
}
}
