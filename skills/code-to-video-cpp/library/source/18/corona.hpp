#pragma once
namespace corona {
enum {Green,Petal,Halo,Column,Anther,Sepal,Vine,Bine,Dust};
F sinc(F x){return fabsf(x)<.001f?1:sinf(x)/x;}
void garden(Mesh &m,F t){
 RNG r{123488};
 for(int i=0;i<310;i++){
  V stem=V(r.span(-11,9),r.span(-6,6),r.span(-9,-3));
  F p=r()*twopi,d=r.span(.55,3.4),w=r.span(.15,.52);
  V dir=unit(xy(p)+Z*r.b()),b=turn(other(dir),dir,r.b()*.8f),normal=cross(dir,b);
  V c=mix(V(5,35,47),V(28,112,113),r());
  if(i%8==2)c=mix(V(34,32,70),V(54,79,141),r());
  m.surface(10,6,Vine,[&](F u,F v){
   F l=2*v-1;
   V pt=stem+d*(dir*u+b*(w*l*sinf(pi*u))+normal*(.35f*u*u+.09f*abs(l)*sinf(pi*u)))+X*(.15f*u*u*sinf(4*t+p));
   return Pt{pt,c*(1-.18f*abs(l)),u,l};
  });
 }
}
void foliage(Mesh &m,F t){
 auto branch=[&](F u){return V(2.18f*(1-u*u)+.29f*sinf(t*3+u*5)*(1-u),-3.9f*(1-u)*(1-.24f*u*u),-1.35f*(1-u)-.49f*sinf(u*pi));};
 m.pipe(36,18,Bine,[&](F u){return Pt{branch(u),V(55,148,79),.105f+.12f*pow8(u)};});
 for(int k=0;k<1;k++){
  V o=branch(.584f-.19f*k);
  F b=k?2.67f:1.74f;
  m.pipe(155,8,Bine,[&](F u){
   F r=(k?.23f:.27f)+.13f*sinf(pi*u),a=twopi*((k?2.74f:2.37f)*u-.23f);
   V z=V(r*cosf(a),r*sinf(a),r*sinf(a+.8f));
   V p=o+V(b*u+.32f*sinf(pi*u),(k?1.29f:2.26f)*u,-.57f*u)+z*S(.21f,.51f,u);
   p+=u*u*(X*.14f+Z*.08f)*sinf(5*t+k);
   return Pt{p,V(96,173,108),.04f*(1-.89f*u*u)};
  });
 }
 
 for(int i=0;i<14;i++){
  F angle=i*2.4f+.47f;
  V e=xy(angle),b=cross(Z,e),p=V(-1.2,-1,-1.1f)+V(rnd(871+i)*2,rnd(883+i)*1.7f,-1.6f*U(i+177));
  if(i==3)p=V(-.64,-.81,-.8);
  V dir=unit(e+Z*(.45f*rnd(954+i)));
  F l=2.4f+U(i+260)*1.32f;
  m.surface(38,25,Green,[&](F u,F v){
   F s=2*v-1,o=abs(s),w=sinf(pi*u)*(.39f+.03f*sinf(18*u+angle));
   V q=p+l*(dir*u+b*(w*s+.05f*sin(4*u))+Z*(.2f*sinf(pi*u)-.19f*u+.15f*o*w+.02f*sinf(11*u+s*4)))+u*u*.12f*e*sinf(angle+5*t);
   return Pt{q,mix(V(12,43,55),V(22,124,88),U(691+i))*(.81f+.3f*u),u,s};
  });
 }
}
void bud(Mesh &m,F t){
 for(int level=0;level<3;level++){
  int N=level==0?7:level==1?12:10;
  for(int i=0;i<N;i++){
   int seed=level*621+i*103+271;
   F phase=twopi*i/N+level*.33f+.017f*rnd(seed),delay=.034f*rnd(seed+1)-.022f*sinf(phase*2);
   F T=t-delay-.105f*level;
   F e=release(T,-.046f,.415f,.052f);
   F L=(2.32f-.085f*level)*(1+.048f*rnd(seed+2));
   F w=(level==0?.49f:.432f)*(1+.1f*rnd(seed+3));
   F a=mix(.537f+.013f*level,.36f+.16f*level,e);
   F c=mix(2.136f,(-1.34f+.08f*level+.31f*rnd(seed+4)),e);
   F h=.225f-.052f*level;
   m.surface(level==0?64:82,level==0?36:52,level==0?Sepal:Petal,[&](F u,F v){
    F s=2*v-1,o=fabsf(s);
    F mid=a+.5f*c*u;
    F arc=L*u*sinc(.5f*c*u);
    F r=h+arc*cosf(mid),z=-.09f+level*.072f+arc*sinf(mid);
    F breadth=w*powf(max(.0001f,sinf(u*pi)),level==0?.91f:.64f)*(.88f+u*.19f);
    F theta=phase+(.07f+.02f*e)*sinf(u*3+phase)+.035f*u*u*sinf(5*t+phase);
    V d=xy(theta),b=cross(Z,d);
    // Let the wrap flatten gradually near the narrow tip of a bud.
    F bend=breadth/max(.068f,r);
    F fan=(1-sat(e))*s*(min(.76f,bend)-.055f*sq(sat(1-abs(.76f-bend)/.22f)));
    V q=xy(theta+fan)*r+b*(sat(e)*s*breadth)+Z*z;
    V n=Z*cosf(a+c*u)-d*sinf(a+c*u);
    F rib=cosf(34*s+1.3f*sinf(u*4+phase))+.44f*cosf(73*s+2*sinf(6*u+s));
    F curl=(.26f*o*o-.093f+.16f*sinf(u*6+phase*7)*s+.026f*rib+.083f*o*o*sinf(31*u+3*s+phase));
    q+=n*(breadth*curl*.77f+.19f*e*pow4(u)*sinf(16*u+phase+1.2f*s+2*t)+.11f*pow4(u)*pulse(T,.37f,.116f));
    V col=mix(V(75,22,149),V(157,105,215),S(.08,.29,u));
    col=mix(col,V(212,222,253),S(.2,.69,u));
    col=mix(col,V(247,244,232),S(.6,1,u));
    col=mix(col,V(159,183,213),.36f*o);
    if(level==1)col=col*V(.81f,.93f,1);
    if(level==0)col=mix(V(24,65,43),V(72,154,93),u)*(.78f+.2f*o+.16f*sin(phase*4));
    return Pt{q,col,u,s};
   });
  }
 }
}
void corona(Mesh &m,F t){
 for(int j=0;j<3;j++){
  int N=j==0?102:j==1?79:47;
  for(int i=0;i<N;i++){
   int seed=947*i+34*j+2;
   F angle=twopi*(i+.13f*rnd(seed))/N+j*.07f,ps=.7f*sinf(3*angle)+.36f*rnd(seed+1);
   F T=t-.045f*j-.037f*sinf(angle*2)-.028f*rnd(seed+3);
   F e=release(T,.24,.629,.105);
   F L=(1.46f-j*.24f)*(.98f+.075f*rnd(seed+2));
   F c=mix(.56f,-.98f+.28f*rnd(seed+4),e);
   F a=mix(1.23f+.08f*j,.68f+.16f*j,e);
   F k=.019f-.0016f*j+.0022f*rnd(seed+5);
   m.pipe(50,5,Halo,[&](F u){
    F mid=a+.5f*c*u,arc=L*u*sinc(.5f*c*u);
    F r=.207f+arc*cosf(mid),z=.115f+.063f*j+arc*sinf(mid);
    F wave=u*(.021f+.024f*e)*sinf(21*u+ps+3*angle+2*t);
    F bend=.19f*u*u+.137f*u*u*e*sinf(8*u+angle*3+t*2);
    V q=xy(angle+bend)*r+Z*(z+wave+.21f*e*pow4(u)*sinf(5*u+5*angle+2*t));
    V col=mix(V(60,15,126),V(115,58,242),S(.11,.56,u));
    col=mix(col,V(199,158,255),S(.65,.94,u));
    col=mix(col,V(239,244,232),.89f*max({pulse(u,.27,.051),pulse(u,.535,.058),S(.86,.93,u)}));
    col=mix(col,V(106,193,246),.35f*pulse(u,.41,.03));
    return Pt{q,col,k*(1-.42f*u+.09f*sinf(15*u)+.4f*pulse(u,.966,.033))*S(1.008,.977,u)};
   });
  }
 }
}
void pollen(Mesh &m,F t){
 F e=release(t,.43,.78,.075);
 F rise=.28f+.43f*e;
 V stem=mix(V(123,151,67),V(184,208,90),e);
 m.pipe(16,22,Column,[&](F u){return Pt{Z*(.045f+rise*u),stem,.075f+.165f*pow4(1-u)+.08f*pow4(u)};});
 m.egg(Z*(rise+.076f),Z*.145f,.182f,V(197,220,99),Column,15,21);
 for(int i=0;i<5;i++){
  F phase=twopi*i/5+.2f;
  F a=release(t,.49f+.011f*i,.761f+.013f*i,.14);
  V d=xy(phase+.18f*a),b=cross(Z,d);
  auto curve=[&](F u){
   return Z*(rise-.015f+.11f*sinf(pi*u)+u*mix(.48f,.015f,a))+d*(.08f+mix(.071f,.51f,a)*u)+b*(.065f*u*u);
  };
  m.pipe(24,10,Column,[&](F u){return Pt{curve(u),mix(V(216,235,128),V(244,173,51),u),.044f+.025f*pow4(1-u)};});
  V p=curve(1);
  F roll=mix(1.11f,-.04f,a);
  V h=Z*cosf(roll)+d*sinf(roll),g=cross(b,h);
  for(int j=-1;j<=1;j+=2){
   m.surface(30,14,Anther,[&](F u,F v){
    F s=u*2-1,w=(.076f+.005f*cosf(8*u))*powf(max(.0001f,sinf(pi*u)),.45f);
    V q=p+b*(s*(.1f+.135f*a))+h*(.04f-.064f*s*s)+g*(.65f*j*w)+w*(g*(.8f*cosf(twopi*v))+h*sinf(twopi*v));
    return Pt{q,mix(V(239,126,12),V(255,209,42),.44f+.41f*sinf(twopi*v)),u,v};
   },true);
  }
 }
 RNG r{366525};
 for(int i=0;i<175;i++){
  int k=i%5;
  F theta=twopi*k/5+.38f;
  V d=xy(theta),b=cross(Z,d);
  F dt=(t-.711f-.013f*k-.088f*r())*5;
  V p=Z*.771f+d*(.58f+.05f*r.b())+b*(.066f+.22f*r.b());
  V vel=d*r.span(.16f,.88f)+b*r.b()*.66f+Z*r.span(.24f,.99f);
  p+=vel*dt+V(-.14f, -.53f,0)*sq(dt);
  F w=r.span(.005f,.016f)*S(-.02f,.08f,dt)*S(1.35f,.58f,dt);
  if(w>.001f)m.egg(p,Z*w,w,V(247,188,56),Dust,4,5);
 }
 for(int i=0;i<3;i++){
  F phase=twopi*i/3+1;
  F a=release(t,.6+.018f*i,.889+.01f*i,.087);
  V d=xy(phase),b=cross(Z,d);
  auto curve=[&](F u){return Z*(rise+.127f+.33f*u-.13f*a*u*u)+d*((.035f+.346f*a)*u*u+.04f)+b*(.104f*a*sinf(pi*u));};
  m.pipe(18,9,Column,[&](F u){return Pt{curve(u),V(216,218,132),.039f+.014f*sq(u)};});
  V p=curve(1);
  m.egg(p,d*.075f,b*(.077f+.03f*a),Z*.063f,V(161,201,94),Column);
 }
}
Image shoot(int w,int h,int frame){
 int AA=2;int Wd=w*AA,H=h*AA;F t=frame/143.f;
 F e=S(.04,.75,t),push=S(.59,1.17,t);
 V view=V(.98f-.81f*e-.14f*t,.25f-.33f*t,1);
 V center=V(.18f*(1-e),.03f-.07f*e,.79f-.52f*e+.12f*push);
 Camera cam(Wd,H,center,view,3.48f+2.12f*S(.01,.42,t)-1.49f*push,11);
 V L=unit(V(-.682,.762,.41));
 Image back(w/2,h/2);
 {
  Camera bg(back.w,back.h,center,view,H/cam.pp,11);Film bed(bg);
  Mesh m(36000);garden(m,t);bed.draw(m);
  for(int y=0;y<back.h;y++)for(int x=0;x<back.w;x++){
   int i=x+back.w*y;F u=F(x)/back.w,v=F(y)/back.h;
   F l=pulse(u,.18,.28)*pulse(v,.13,.38);
   V c=mix(V(6,20,35),V(92,194,188),l);
   if(bed.idx[i]>=0){
    auto q=bed.frag(m,m.tris[bed.idx[i]],x,y);
    c=q.c*(.27f+.53f*l+.29f*abs(dot(q.n,L))+.59f*pow8(dot(unit(L+cam.v),q.n)))+V(3,4,9);
   }
   back.rgb[i]=c;
  }
  back.blur(max(1,back.w/79),3);
 }
 Mesh m(168000);foliage(m,t);bud(m,t);corona(m,t);pollen(m,t);
 Film pic(cam);pic.draw(m);
 int n=max(672,int(1.15f*w));
 Film sun(Camera(n,n,V(),L,5.74f));sun.draw(m);
 Image a(Wd,H);V spec=unit(L+cam.v);
 for(int y=0;y<H;y++)for(int x=0;x<Wd;x++){
  int i=y*Wd+x;
  if(pic.idx[i]<0){a.rgb[i]=back.sample(x*.25f,y*.25f);continue;}
  auto &tri=m.tris[pic.idx[i]];
  auto q=pic.frag(m,tri,x,y);
  V n=q.n;F u=q.u,s=q.v;
  if(dot(n,cam.v)<0)n=-n;
  F nd=dot(n,L),f=sat(dot(n,cam.v)),gl=sat(dot(n,spec));
  F sh=sun.shadow(q.p,.04,.017);
  F ao=pic.ao(x,y,.35f,8);
  V c=q.c;
  F specular=pow8(gl)*pow4(gl);
  F l=.25f+.3f*sat(.5f+.5f*n.y)+.66f*sat(nd)*sh;
  F rim=pow4(1-f);
  V hlight=V(145,165,216);
  V glint=hlight*(.36f*sh*specular+.255f*rim);
  if(tri.mat==Petal||tri.mat==Sepal){
   F o=abs(s);bool pale=tri.mat==Petal;
   F phase=s*(.82f+.15f*sinf(2.57f*u))+.024f*sinf(9*u+s*2);
   F mid=pow8(cosf(17*phase)),vein=pow8(cosf(50*phase)),hair=pow8(cosf(95*phase));
   F thread=pow8(cosf(178*phase+.71f*sinf(10*u)));
   F edge=S(.952f,.995f,o);
   F trans=.38f+.5f*max(-nd,0.f);
   F flutter=nois(phase*85,u*8);
   if(control)c=c*(l*(1-.6f*ao))+glint;
   else{
    F depth=mix(.38f,.97f,sh);
    V hue=pale?V(84,61,154):V(29,76,42);
    F stripes=.5f*mid+.23f*vein+.17f*hair+.1f*thread;
    c=c*(l+.09f+.31f*trans*sh+.041f*flutter-.11f*stripes);
    c+=hue*((.35f+.84f*stripes)*trans*(1.14f-.36f*u)*depth+.24f*(1-sh));
    c+=V(78,142,136)*((edge*.8f+.15f*thread+.113f*vein+.42f*pulse(s,0,.031))*depth);
    c=c*(1-.51f*ao)+glint*1.14f;
    if(pale){
     // The overlapping tips see less of the transmitted sky. Retain
     // the long white ribs but shoulder off broad highlights before flare.
     F overlap=S(.43f,.82f,u)*sat(.67f*(1-sh)+1.76f*ao);
     c*=1-.179f*overlap;
     c=filmic(c,188.f,294.f);
    }
   }
  }else if(tri.mat==Bine){
   c=c*(.56f+.49f*max(nd,0.f)*sh+.13f*pow4(cosf(23*s+4*u)))+glint*.49f;
  }else if(tri.mat==Dust){
   c=c*(.75f+.35f*max(nd,0.f)*sh)+glint*.5f;
  }else if(tri.mat==Green){
   F ribs=pow8(cosf(53*(u-.17f*abs(s))+.47f*sinf(13*s)));
   c=(c*(.31f+.47f*sh*max(nd,0.f)+.18f*ribs+.26f*pulse(s,0,.03f))+glint*.38f)*(1-.51f*ao);
   c=mix(c,V(10,23,55),.27f);
  }else if(tri.mat==Halo){
   c=c*(.56f+sh*(.15f+.49f*max(nd,0.f))-.4f*ao)+V(51,21,89)*(.58f*rim+.25f*(1-sh))+glint*.58f;
  }else if(tri.mat==Column){
   c=c*(.56f+.71f*sh*sat(nd)-.44f*ao)+glint*.74f;
  }else{
   F dots=nois(u*54,s*47);
   c=c*(.74f+.47f*sh*sat(nd)-.33f*ao+.21f*dots)+V(37,17,4)+glint*.34f;
  }
  a.rgb[i]=c;
 }
 Image out=a.down(AA);
 Image bloom=out;bloom.blur(max(1,w/355),2);
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int i=y*w+x,k=2*(y*Wd+x);
  F z=pic.z[k];
  out.rgb[i]=mix(out.rgb[i],bloom.rgb[i],.81f*S(.62f,1.9f,-z));
 }
 finish(out,.28f,.39f,1.42f,frame);
 return out;
}
}
