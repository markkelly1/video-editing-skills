#pragma once
namespace brine {
const V deep(.003f,.024f,.051f);
float sea(float x,float z){
 return .092f*fbm(1.44f*x,z*1.34f,4)-.13f*x-.11f*z;
}
float slate(float x,float z){
 float y=.22f-.195f*x-.11f*z+.031f*fbm(6*x,5*z,4);
 return y-.57f*ss(.68f,1.03f,len((x-.12f)/1.85f,z/1.09f)+.071f*noise(x*8,z*8));
}
V core(float s){
 return V(-.29f+.123f*sin(4.7f*s)+.48f*s-.089f*sin(11*s),3.87f-3.69f*s,.089f*sin(7*s)-.04f);
}
V shafts(V d,float t){
 float u=d.x+.42f*d.y-.095f*t;
 float r=.7f+.21f*noise(u*16,2*t)+.17f*noise(u*37,t*.63f)+.085f*noise(u*96,0);
 float l=gauss((u-.33f)/.29f);
 return V(.043f,.31f,.41f)*(.125f*.4f+.96f*r*l)*ss(-.32f,.94f,d.y);
}
void floor(Stage &S,float t){
 S.mesh(129,88,[&](float u,float v){
  float x=u*13-6.5f,z=3-v*12;
  return Point{V(x,sea(x,z),z),V(.073f,.097f,.108f),0,1};
 });
 S.mesh(121,67,[&](float u,float v){
  float x=u*4.46f-2.11f,z=v*2.62f-1.34f;
  return Point{V(x,slate(x,z),z),V(.235f,.22f,.19f),0,1};
 });
 RNG R{93517};
 for(int i=0;i<1240;++i){
  float x=R.s()*4.8f,z=R.span(-5.73f,2.79f);
  float r=R.span(.021f,.098f)+.34f*pow(R.r(),5.f);
  if(slate(x,z)>sea(x,z))r*=.12f;
  float y=max(slate(x,z),sea(x,z));
  V c=mix(col(0x203744),col(0x95715a),R.r());
  V axes(r,r*R.span(.32f,.81f),r*.81f);
  Axes ax=Axes{}.turn(Y,R.s()*PI).turn(Z,R.s()*.34f);
  const int U=11,J=6;
  Node last[U+1];
  for(int j=0;j<=J;++j){
    float b=(j/float(J)-.5f)*PI;
    Node cur[U+1];
    for(int i=0;i<=U;++i){
      float a=i*TAU/U;V dir(cos(a)*cos(b),sin(b),sin(a)*cos(b));
      cur[i]=S.vertex(Point{V(x,y,z)+ax(dir*axes),c,0,1},ax(unit(dir/axes)));
      if(i&&j){S.draw(last[i-1],last[i],cur[i]);S.draw(last[i-1],cur[i],cur[i-1]);}
    }
    std::copy(cur,cur+U+1,last);
  }
 }
 // A sea star curls the arm nearest the advancing freeze.
 V A(.99f,0,.30f);
 auto bed=[](float x,float z){return max(slate(x,z),sea(x,z));};
 A.y=bed(A.x,A.z)+.067f;
 for(int j=0;j<5;++j){
  float a=j*TAU/5+.06f;
  V dir(cos(a),0,sin(a)),side=cross(dir,Y);
  float curl=ss(.69f,.905f,t)*((j==2||j==3)?.15f:.024f);
  auto arm=[&](float v){
   V p=A+dir*(.44f*v-.7f*curl*pow(v,3.f))+side*(.038f*sin(PI*v*1.42f));
   p.y=mix(A.y,bed(p.x,p.z)+.039f,ss(.16f,.85f,v))+curl*pow(v,2.44f);
   return p;
  };
  S.mesh(12,31,[&](float u,float v){
    float w=.126f*(1-.91f*v)*(1+.062f*cos(51*v));
    V p=arm(v)+side*(cos(TAU*u)*w)+Y*(sin(TAU*u)*w*.77f);
    return Point{p,mix(col(0xbd2205),col(0xf77419),sat(.65f+.43f*sin(TAU*u)+.24f*noise(19*v,6*u))),0,2};
  });
  for(int n=0;n<18;++n){
   float v=.087f+n*.049f;
   float w=.127f*(1-.91f*v);
   for(int sideId=-1;sideId<=1;++sideId){
    S.oval(arm(v)+side*(sideId*w*.44f)+Y*w*(sideId?.68f:.76f),V(.014f*(1-v*.54f)),col(0xffca5b),2,{},6);
   }
  }
 }
 S.oval(A,V(.137f,.098f,.139f),col(0xee4b0a),2,{},24);
}
void mantle(Stage &S){
 S.cast=false;
 S.mesh(148,116,[&](float u,float v){
  float x=u*18-9,z=3-21*v;
  float rough=fbm(x*1.21f,z*1.66f,5);
  return Point{V(x,3.87f+.29f*rough,z),V(rough,0,0),0,3};
 });
 RNG R{8821};
 // Frazil broadens into pendant scales around the vent.
 for(int j=0;j<640;++j){
  float a=R.r()*TAU,r=R.span(.09f,5.2f);
  V p=core(.01f)+V(r*cos(a),.03f,r*sin(a));
  float b=R.span(.04f,.28f);
  S.oval(p,V(b,b*(R.r()+1)+.31f*gauss(r/.52f),b*.84f),V(R.s(),0,0),3,Axes{}.turn(Z,R.s()*.4f),8);
 }
 S.cast=true;
}
void lace(Stage &S,float t){
 float f=ss(.57f,1.019f,t);
 if(f<=0)return;
 V c=core(1);
 RNG R{5123};
 auto radius=[&](V d){
   return .78f+.57f*sat(d.x)+.28f*sat(d.z)+.21f*fbm(d.x*4,d.z*3,3);
 };
 S.mesh(184,46,[&](float u,float v){
  V d(cos(u*TAU),0,sin(u*TAU));
  V p=c+d*radius(d)*f*v;
  float y=max(slate(p.x,p.z),sea(p.x,p.z));
  float k=fbm(p.x*17,p.z*19,4),rind=(.15f+.06f*k)*(1-.75f*v)*sqrt(f);
  p.y=y+rind-.07f*ss(.91f,1,v);
  return Point{p,V(.44f,.73f,.81f)*(.91f+.27f*k),0,4};
 });
 for(int g=0;g<190;++g){
  float a=g*TAU/190;
  V d(cos(a),0,sin(a)),l=cross(d,Y);
  float r=(radius(d)+.08f+.17f*R.s())*f;
  float s=R.span(.017f,.074f)*sqrt(f);
  float phase=R.r()*9;
  auto stem=[&](float v){
   V p=c+d*v*r+l*(.067f*v*sin(11*v+phase));
   p.y=max(slate(p.x,p.z),sea(p.x,p.z))+.041f+.119f*(1-v)*sqrt(f);
   return p;
  };
  S.pipe(25,7,[&](float v){
   float u=s*(1-.93f*v)*(.91f+.29f*noise(v*16,g));
   return Point{stem(v),V(.51f,.79f,.91f),u,4};
  });
  for(int i=1;i<9;++i){
   float v=i*.111f;
   V p=stem(v);
   V e=p+(d*.34f+l*(i%2?.55f:-.55f)+Y*R.span(.18f,.68f))*s*1.81f;
   V b=l*(.031f*sqrt(f)*(1-.52f*v));
   S.triangle({p-b,V(.42f,.86f,1),0,4},{p+b,V(.43f,.86f,1),0,4},{e,V(.83f,.91f,1),0,4});
  }
 }
}
struct Intersection {float left=999,right=0,inside=999,far=0;};
void finger(Stage &S,float t){
 float progress=min(1.013f,.29f+1.20f*t);
 auto wall=[&](float u,float s,bool inner){
  float a=u*TAU,b=.77f+3.16f*s;
  V r(cos(a),0,sin(a)),p=core(s);
  float dev=fbm(r.x*5+r.z*3,s*16+r.z*2,4);
  float tip=ss(progress-.027f,progress,s);
  float width=.241f+.13f*gauss(s/.27f)+.026f*sin(s*18)+.018f*cos(11*a+s*5)+.021f*dev;
  float frost=ss(0,.16f,progress-s);
  float depth=(.017f+.021f*frost)*(1+.46f*dev);
  p.y+=.067f*dev*tip;
  return p+r*(inner?width-depth:width);
 };
 vector<Intersection> buf(S.w*S.h);
 for(int pass=0;pass<2;++pass){
  const int U=84;
  V previous[U+1];
  for(int j=0;j<=int(progress*244)+1;++j){
   V row[U+1];
   float s=min(progress,j/244.f);
   for(int i=0;i<=U;++i){
    row[i]=S.eye.scan(wall(float(i)/U,s,pass));
    if(i&&j){
     auto hit=[&](V a,V b,V c){
      S.tri(a,b,c,S.w,S.h,[&](int k,float u,float v){
       float d=a.z+(b.z-a.z)*u+(c.z-a.z)*v;
       auto &o=buf[k];
       float &near=pass?o.inside:o.left,&far=pass?o.far:o.right;
       near=min(near,d);far=max(far,d);
      });
     };
     hit(previous[i-1],previous[i],row[i]);hit(previous[i-1],row[i],row[i-1]);
    }
   }
   std::copy(row,row+U+1,previous);
  }
 }
 for(int k=0;k<S.w*S.h;++k){
  auto q=buf[k];
  if(q.left>S.z[k]||q.left>990)continue;
  float out=max(.024f,min(q.right,S.z[k])-q.left),in=max(0.f,min(q.far,S.z[k])-q.inside);
  float optical=control?out:max(.019f,out-in);
  V p=S.eye.unproject(k%S.w+.5f,k/S.w+.5f,q.left);
  float slip=noise(p.y*12+t*7,p.x*27);
  float rind=fbm3(p*32,3);
  float tau=expf(-optical*5.17f);
  V wallColour=V(.63f,.99f,1.21f)*(.86f+.13f*rind+.15f*slip);
  V old=S.image.px[k];
  float jet=control?0:sat(in*2.34f);
  V c=mix(wallColour,old*(1-.55f*jet)+V(.002f,.057f,.091f)*jet*(1+.5f*slip),tau);
  c+=V(.43f,.84f,1)*expf(-34*out);
  S.image.px[k]=c;
  S.z[k]=q.left;
 }
}
void take(int w,int h,int frame){
 float t=frame/143.f;
 float descent=ss(-.16f,.85f,t);
 Stage S(w,h);
 S.aim(V(-1.28f+2.29f*descent,.14f+1.46f*descent,4.13f-.62f*t),V(.067f+.4f*ss(.51f,1,t),2.76f-2.23f*descent,0),5.59f-1.52f*ss(.52f,1,t));
 S.light(V(.46f,1,-.3f),0,6.78f,944);
 floor(S,t);mantle(S);lace(S,t);
 S.resolve([&](int k,V p,V N,V E,Film a){
  float d=S.z[k];
  float line=noise(2.1f*p.x+1.4f*p.z,p.z*2-.6f*t)+.45f*noise(4.11f*p.x,p.z*4.32f);
  float caustic=gauss(line/.091f);
  float fuzz=fbm3(p*28,3);
  V light=V(.57f,.92f,1.06f)*(1+.24f*caustic+.14f*fuzz);
  float vis=S.shade(p,.028f,1.61f);
  float ao=d>6.5f?.8f:1-.69f*S.occlusion(k,N,.26f);
  V c=a.c*light*(.21f+vis*sat(dot(N,S.sun))*.99f)*ao;
  if(a.tag==3){
   float hole=gauss((p.x-1.89f)/1.06f)*gauss((p.z+1.82f)/1.51f);
   float ice=ss(-.76f,1.23f,a.c.x+.22f*fuzz+.41f*N.x);
   c=V(.105f,.53f,.61f)*(.55f+ice+hole*1.9f)+V(.33f,.54f,.51f)*(ice*ice+hole)*.51f;
  }
  if(a.tag==2)c+=a.c*.61f;
  if(a.tag==4)c+=a.c*.11f;
  if(a.tag==1||a.tag==2){
   V impact=p-core(1);
   c*=1-.48f*gauss(len(impact.x,impact.z)/.35f)*ss(.38f,.58f,t);
   c*=.79f+.22f*fuzz+.18f*caustic;
   if(a.tag==2){
    float frost=ss(.12f,-.04f,len(impact.x,impact.z)-ss(.62f,1,t)*.89f-.039f*fuzz);
    c=mix(c*1.4f,V(.52f,.77f,.87f)*(.81f+.18f*fuzz),frost*.82f);
   }
  }
  float fog=expf(-max(0.f,d-2.8f)*.34f);
  return mix(deep,c,fog)+shafts(-E,t)*(.27f+.45f*(1-fog));
 },[&](V d){return deep+shafts(d,t);});
 finger(S,t);
 // Entrained brine pours beyond the hard lip before the seabed freezes.
 RNG R{27284};
 for(int i=0;i<860;++i){
  float layer=R.r(),ph=R.r()*9,drift=R.r();
  V p=core(min(.29f+1.20f*t,1.013f));
  float z=frac(layer+2.35f*t);
  p+=V(cos(ph)*drift*(.182f+.2f*z),-z*.93f,sin(ph)*drift*(.18f+.22f*z));
  V e=p-Y*(.09f+.24f*drift)+X*(.12f*z*sin(ph));
  if(p.y>slate(p.x,p.z))S.hair(p,e,.0034f,V(.12f,.41f,.58f),.042f*(1-z),false,true);
 }
 for(int i=0;i<690;++i){
  V a(R.s()*4.5f,R.span(.01f,4.2f),R.span(-4.8f,3));
  a+=V(.08f*sin(R.r()*TAU+4*t),-.47f*t,.07f*t);
  S.hair(a,a+V(-.008f,.014f,0),R.span(.0005f,.0045f),V(.21f,.59f,.68f),R.span(.12f,.67f),false,true);
 }
 S.print(4.4f-.91f*descent,7,6,.119f,.014f,.82f,1.1f).write();
}
}
