#pragma once
namespace conch {
enum {Shell=1,Sand,Coral,Crab,Band,Globe,Pupil,Beak};
struct Lip {
 float bounce[145];
 V center(float v)const{
  float radius=2.16f*expf(-.08f*v);
  return V(-1.83f+radius*cos(v*.91f),-.071f*sin(1.53f*v),radius*sin(v*.91f)+.152f*v);
 }
 V ring(float a,float v,float skin=0)const{
  float s=cos(a),c=sin(a),lip=gauss(v/.097f);
  float scale=expf(-.237f*v);
  float spiral=sin(a*3+1.6f*v),knob=gauss((cos(a)+.96f)/.088f);
  float r=.91f+.076f*spiral+.042f*sin(6*a+3.1f*v)+.018f*noise(4*s+v,4*c-v);
  r+=.013f*cos(74*v+3*spiral)+.018f*noise(s*17+v*8,c*14-v*6)+.051f*lip;
  r-=.13f*knob;
  float tilt=.034f*sin(5*a)*lip;
  r=scale*r+skin;
  V u=V(cos(v*.92f),0,sin(v*.92f));
  return center(v)+u*(1.24f*s*r)+Y*(c*r*.87f)+Z*(tilt-.141f*s*lip);
 }
 void draw(Stage &S,float sunlight){
  // Transport light from mouth to throat and send a second pass back from the next turn.
  bounce[0]=sunlight;
  for(int j=1;j<=144;++j)bounce[j]=bounce[j-1]*(.989f-.003f*sq(sin(j*.051f)));
  for(int j=143;j>=0;--j)bounce[j]+=.157f*bounce[j+1];
  if(control)std::fill_n(bounce,145,0.f);
  S.mesh(179,144,[&](float u,float v){
   float a=u*TAU;
   return Point{ring(a,1.81f*v),V(cos(a),sin(a),v),V(bounce[int(144*v+.5f)],0,0),Shell};
  });
  S.mesh(179,22,[&](float u,float v){
   float a=u*TAU;
   V p=ring(a,0,.076f*(1-cos(PI*v)))-V(0,0,.122f*sin(v*PI));
   return Point{p,V(cos(a),sin(a),-.047f*v),V(bounce[0],v,0),Shell};
  });
 }
};
void outside(Stage &S,float t){
 float rise=ss(.801f,.946f,t);
 float turn=rise*(.61f+.17f*sin(t*56));
 Axes A=Axes{}.turn(Z,turn).turn(X,-.124f*rise).turn(Y,-.137f*rise);
 auto world=[&](V p){return A(p)+V(-.48f*rise,-.53f*rise,-.09f*rise);};
 S.cast=false;
 S.mesh(100,84,[&](float u,float v){
  V point((u-.5f)*12,-.821f,.32f-v*8);
  point.y+=.096f*fbm(point.x,point.z,4)+.041f*sin(point.z*9+point.x*1.6f);
  return Point{world(point),col(0xf5d78c),point,Sand};
 });
 RNG G{3691};
 for(int i=0;i<303;++i){
  V p(G.s()*4,-.81f,G.span(-6.17f,-.64f));
  float r=G.span(.01f,.135f);
  V c=mix(col(0x928578),col(0xffe9b9),G.r());
  S.oval(world(p),V(r,r*.68f,r*.82f),c*.88f,Sand,A,10,p);
 }
 for(int i=0;i<69;++i){
  V root(G.s()*6.5f,-.81f,G.span(-7.81f,-2.41f));
  float r=G.span(.024f,.123f),l=G.span(.67f,3.7f),bend=G.span(.089f,.38f);
  V c=mix(col(0x0a7881),col(0x79d168),G.r());
  S.mesh(4,20,[&](float u,float v){
   V p=root+V((u-.5f)*r*3.4f*(1-.62f*v)+bend*sin(4*v+root.z+t*3),l*v,.13f*sin(u*PI)*sqrt(v));
   return Point{world(p),c,p,Coral};
  });
 }
 S.cast=true;
}
struct Visitor {
 float t,enter,inspect,retreat,home,turn;
 Axes A;
 V p;
 Visitor(float t):t(t){
  enter=ss(.026f,.245f,t);
  inspect=ss(.186f,.34f,t);
  retreat=ss(.374f,.536f,t);
  home=ss(.55f,.805f,t);
  turn=ss(.455f,.654f,t);
  p=V(3.36f-3.031f*enter+2.84f*retreat-2.84f*home,-.226f+.045f*sin(27*t)+.128f*gauss((t-.30f)/.053f)-.109f*home,-1.74f+.98f*inspect-1.12f*retreat+1.78f*home);
  A=Axes{}.turn(Y,-.63f+.38f*inspect-2.89f*turn).turn(Z,.094f*sin(18*t)-.135f*home);
 }
 V pos(V a)const{return p+A(a);}
 void leg(Stage &S,int side,int index){
  float s=side;
  float q=t*43+index*2.24f+s;
  float freq=.17f*cos(q);
  float test=(ss(.116f,.265f,t)-ss(.319f,.446f,t))*(index==0?1:.08f);
  V base(.316f*s,-.05f,.18f-.176f*index);
  V elbow((.681f+.123f*index)*s,.131f-.073f*index+.138f*sin(q),.32f-.353f*index);
  V wrist((.76f+.08f*index+freq)*s,-.23f+test*.32f,.64f-.381f*index+test*.393f);
  V toe((.739f+.081f*index+.126f*cos(q))*s,-.674f+.164f*sat(sin(q))+.575f*test,.761f-.56f*index+.61f*test);
  if(home>0){
   float gather=home*.34f;
   wrist.x*=1-gather;toe.x*=1-gather;elbow.x*=1-.73f*gather;
   toe.y+=.27f*home;
  }
  V points[]={pos(base),pos(elbow),pos(wrist),pos(toe)};
  float y=-.821f+.096f*fbm(points[3].x,points[3].z,4)+.041f*sin(points[3].z*9+points[3].x*1.6f);
  points[3].y=mix(y-.021f+.093f*ss(.19f,.84f,sin(q)),points[3].y,sat(test+home));
  for(int j=0;j<3;++j){
   float r=(.073f-.014f*j)*(1-.107f*index);
   V a=points[j],b=points[j+1];
   S.oval(a,V(r*1.18f),col(0x961c12),Crab,A,11);
   S.pipe(24,10,[&](float u){
    V q=mix(a,b,u)+Y*(.021f*sin(u*PI));
    float width=r*(1+.095f*cos(8*u))*(j==2?(1-.97f*u):1-.26f*u);
    float ink=ss(.04f,.19f,cos((3*u+.07f*j)*TAU));
    V c=mix(col(0xe54414),col(0xffebb1),ink);
    return Point{q,c,V(width,u,0),Band};
   });
  }
 }
 void claw(Stage &S,int s){
  float big=s<0?1:.73f;
  float pulse=ss(.203f,.313f,t)-ss(.344f,.436f,t);
  V a(.235f*s,-.117f,.176f);
  V b(.452f*s,-.015f+.104f*s,.457f+.27f*pulse);
  V c((.324f+.047f*sin(t*25)+.137f*pulse)*s,-.216f+.29f*pulse,.647f+.274f*pulse);
  S.pipe(22,12,[&](float v){return Point{pos(bez(a,b,b,c,v)),col(0xb3280e),.081f*big,Band};});
  Axes B=A.turn(A.y,-s*.07f).turn(A.z,-s*.42f);
  S.oval(pos(c),V(.146f,.133f,.156f)*big,col(0xe94c17),Crab,B,26);
  for(int i:{-1,1}){
   float gape=.079f+.051f*sin(t*53+s);
   S.pipe(20,11,[&](float u){
    float h=gape*(1-.36f*u)+sin(u*PI)*.039f;
    V q=pos(c)+B(V(-s*(.028f+.207f*u),i*h,.073f+.136f*u))*big;
    return Point{q,mix(col(0xe9470b),col(0xffdfa0),u),big*.081f*(1-.95f*pow(u,1.36f)),Crab};
   });
  }
 }
 void model(Stage &S){
  S.mesh(51,34,[&](float u,float v){
   float a=TAU*u,b=(v-.5f)*PI;
   V q(.456f*cos(a)*cos(b),.263f*sin(b),.445f*sin(a)*cos(b));
   float dots=ss(.35f,.7f,noise(39*q.x,36*q.y+18*q.z));
   return Point{pos(q),mix(col(0xb8330c),col(0xffc771),dots),q,Crab};
  });
  // The soft, asymmetric abdomen enters first and hooks round the near turn.
  S.pipe(55,27,[&](float u){
   float angle=4.91f*u;
   V q(.192f*sin(angle)-.07f*u,.01f-.096f*(1-cos(angle)),-.253f-.585f*ss(.07f,.9f,u));
   V color=mix(col(0x9a1417),col(0xffbd76),ss(.456f,.995f,cos(48*u)));
   return Point{pos(q),color,.217f*(1-.59f*u)*(1-.98f*ss(.86f,1,u))*(1+.099f*cos(48*u)),Crab};
  });
  for(int s:{-1,1}){
   for(int i=0;i<4;++i){
    float u=.19f+i*.142f,a=4.91f*u;
    V q(.192f*sin(a)-.07f*u,.01f-.096f*(1-cos(a)),-.253f-.585f*ss(.07f,.9f,u));
    float r=.222f*(1-.59f*u);
    S.pipe(18,8,[&](float v){
     V b=q+V(s*r*(.41f+1.11f*sin(2.49f*v)),r*(.69f-.851f*v),-.082f*v-.131f*v*v);
     return Point{pos(b),mix(col(0xeb661d),col(0xffe1a8),v),.032f*(1-.89f*v),Crab};
    });
   }
   V sweet=V(s*.069f,-.061f,.42f);
   S.oval(pos(sweet),V(.068f,.047f,.036f),col(0xee671f),Crab,A,18);
   S.pipe(18,7,[&](float u){
    V f=sweet+V(s*(.081f+.033f*sin(t*61))*u,-.145f*u,.151f*sin(u*2.66f));
    return Point{pos(f),col(0x6c1a11),.012f*(1-.71f*u),Beak};
   });
   V a(.154f*s,.129f,.24f);
   V b((.216f+.038f*sin(27*t))*s,.423f+.071f*sin(31*t+s),.357f);
   S.pipe(19,11,[&](float u){
    return Point{pos(mix(a,b,u)),mix(col(0xfd9932),col(0xe24911),u),.063f-.018f*u,Crab};
   });
   S.oval(pos(b),V(.113f,.138f,.113f),col(0xffdfa2),Globe,A,26);
   V sight=unit(V(-.13f*s,.091f+.122f*cos(32*t),1));
   S.oval(pos(b+sight*.075f),V(.089f,.11f,.077f),col(0x19111a),Pupil,A,26);
   for(int j=0;j<2;++j){
    S.pipe(31,5,[&](float v){
     V q=V(.046f*s,.104f,.41f)+V(s*(.487f+.112f*sin(23*t+s))*v,.39f*sin(v*2.5f+j*.17f),v*(.417f+.151f*j));
     q.y+=.093f*v*cos(37*t+s);
     return Point{pos(q),col(0x873722),.009f*(1-.84f*v),Beak};
    });
   }
   for(int i=0;i<3;++i)leg(S,s,i);
   claw(S,s);
  }
 }
};
void take(int w,int h,int frame){
 float t=frame/143.f;
 Stage S(w,h);
 S.aim(V(-.796f,.035f,2.13f),V(.134f,-.073f,0),3.66f);
 S.light(V(.33f,.43f,-1),V(0,0,-.09f),4,1164);
 Visitor crab(t);
 outside(S,t);crab.model(S);
 Lip shell;
 shell.draw(S,1-.32f*ss(.68f,.89f,t));
 S.resolve([&](int k,V p,V N,V E,Film a){
   float visible=S.shade(p,.013f,1.7f);
   float ao=1-.5f*S.occlusion(k,N,.24f);
   float l=sat(dot(N,S.sun));
   float sheen=pow(sat(dot(N,unit(V(-.52f,.71f,.72f)))),24.f);
   float facing=dot(N,E);
   if(a.tag==Shell){
    float angle=atan2f(a.c.y,a.c.x),v=a.c.z,f=a.s.x;
    float stripe=.5f+.46f*cos(17*angle-21*v+3*sin(angle*3+v*4));
    float pearl=.53f+.47f*sin(18*facing+8*angle+v*61);
    float grit=fbm(51*a.c.y+32*a.c.x,v*168,3);
    float stria=noise(angle*8,v*487);
    V ceramic=mix(col(0xffd5b1),col(0xde6b3e),stripe*.67f);
    V field=V(.023f,.019f,.029f)+V(1.41f,.74f,.33f)*f*(.48f+.24f*N.y);
    V c=ceramic*field*(.96f+.099f*grit+.052f*stria)*ao;
    c+=V(.24f,.94f,1.37f)*(.041f+.31f*pearl)*f*(.24f+.86f*sq(1-facing));
    c+=V(.71f,.73f,.64f)*visible*(.021f+.31f*l);
    c+=V(.94f,.68f,.42f)*sheen*.41f;
    float returnLight=.79f+.3f*visible+.18f*noise(a.c.x*13,v*47);
    float film=gauss((sin(23*angle-v*32)+.41f*cos(7*angle+v*4))/.14f);
    c+=V(.23f,.28f,.35f)*film*(.12f+.53f*sq(1-facing))*f;
    return c*returnLight;
   }
   if(a.tag==Sand){
    float dist=len((crab.p.x-p.x)*.83f,crab.p.z-p.z);
    float direct=sat(dot(N,unit(V(.47f,1,-.4f))));
    float shadow=(1-.89f*gauss(dist/.69f))*(.34f+.66f*direct);
    float caustic=gauss(noise(3*a.s.x+t,5*a.s.z)/.123f);
    return a.c*(.89f+.22f*noise3(a.s*126)+.17f*fbm3(a.s*22)+.31f*caustic)*shadow;
   }
   if(a.tag==Coral)return a.c*(.21f+.49f*abs(N.z))+V(.009f,.17f,.18f);
   if(a.tag==Pupil){
    V r=reflect(-E,N);
    return a.c+V(.079f,.156f,.19f)*sq(sat(r.y))+V(2.81f)*gauss(length(r-unit(V(-.46f,.76f,.39f)))/.28f);
   }
   V c=a.c*(V(.664f,.498f,.4f)*(.61f+.81f*sat(dot(N,unit(V(-.36f,.81f,.74f)))))+V(.63f,1.04f,1.16f)*visible*l)*ao;
   if(a.tag==Crab)c*=.92f+.17f*noise3(p*91);
   return c+V(.72f,.49f,.26f)*sheen*.56f+V(.17f,.26f,.21f)*sq(1-facing);
 },[&](V d){
   return mix(V(.001f,.096f,.24f),V(.33f,1.17f,1.14f),sat(.29f+1.23f*d.y));
 });
 S.print(2.67f-.76f*ss(.57f,.9f,t),3,7,.046f,.014f,.82f,1.01f).write();
}
}
