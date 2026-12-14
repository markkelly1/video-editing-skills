#pragma once
#include "plate.hpp"
struct Flight {
 float t,x,y,weight,bow,shiver,release,glide,impact,settle,drop,wind,stretch,lean,yaw,blink,joy,panic;
 V hip,origin,face,palm,stem,other;
 Axes B,A;
 Flight(float time):t(time){
  auto hold=[&](float a,float b,float c,float d){return arch(a,b,c,d,t);};
  auto g=[&](float a,float b){return peak(t,a,b);};
  auto h=[&](float a,float b){return ss(a,b,t);};
  glide=1-h(2.14,2.42);
  impact=g(2.51,.135f);
  settle=g(2.78,.178f);
  weight=h(2.34,2.53);
  bow=hold(3.01,3.44,3.69,4.07);
  shiver=sin(33*t)*g(4.58,.29);
  wind=h(4.10,4.78);
  release=h(4.72,5.32);
  float dip=g(4.68,.12);
  x=-1.91f+2.0f*h(-.33f,2.39f)+.253f*sin(t*4.79f)*glide+1.68f*h(4.71,6.47);
  drop=1.39f-.25f*t+.093f*sin(5*t-.61f)-.261f*h(1.66,2.19);
  y=drop*glide+release*(1.68f-.79f*h(5.33,6.32));
  lean=.131f*glide*sin(4.79f*t-.71f)-.122f*glide-.03f*settle
       +.49f*bow-.18f*wind+.233f*release+.081f*shiver;
  stretch=1-.315f*impact+.092f*settle-.056f*bow-.132f*dip+.117f*g(4.99,.20);
  yaw=.73f-.30f*weight+.21f*glide*sin(t*3.31f)+.29f*bow-.23f*wind+.44f*release;
  B=Axes{}.turn(Y,yaw).turn(Z,-lean).turn(X,.53f*bow-.16f*wind+.15f*release);
  hip=V(x,.67f+y-.261f*impact+.051f*settle-.085f*bow-.119f*dip,.09f);
  origin=hip+B.y*(.307f*stretch);
  float attention=hold(3.955,4.24,4.99,5.62);
  float headYaw=yaw-.173f*glide-.192f*weight+.391f*attention+.111f*release;
  float headRoll=.153f*glide*sin(4*t)+.092f*impact+.055f*shiver-.31f*release+.086f*bow;
  float pitch=-.042f*glide+.192f*h(1.54,2.15)-.259f*h(2.42,2.8)+.77f*bow-.326f*attention-.22f*release;
  A=Axes{}.turn(Z,headRoll).turn(X,pitch).turn(Y,headYaw);
  face=body(V(.0f,.75f,.068f))+V(.021f,0,0);
  // The supporting arm gives the shaft a second pivot as the gust takes hold.
  palm=origin+V(.905f-.048f*lean+.31f*bow+.09f*release,.57f+.18f*glide-.39f*impact-.45f*bow+.18f*wind,.066f-.34f*bow);
  float sway=.32f*glide*sin(4.7f*t+.83f)+.126f*impact+.39f*bow+.32f*hold(4.0,4.48,4.69,5.22)-.33f*release;
  V shaft=unit(V(.064f+sway,1,-.219f-.066f*bow));
  stem=palm+shaft*(1.55f+.119f*wind-.031f*glide);
  V shoulder=body(V(-.31f,.278f,.034f));
  other=shoulder+V(-.622f-.132f*glide,.098f+.136f*sin(4.21f*t)*glide-.586f*impact-.297f*wind,.278f);
  other=mix(other,body(V(-.07f,.191f,.589f)),hold(2.60,3.04,4.11,4.53));
  other=mix(other,shoulder+V(-.729f,.461f,.29f),release);
  blink=1-max(max(hold(.69,.76,.795,.88),hold(2.31,2.425,2.57,2.75)),max(hold(3.17,3.39,3.76,3.94),hold(4.665,4.771,4.81,4.984)));
  panic=hold(1.66,2.07,2.53,2.94)+hold(4.15,4.36,4.99,5.44);
  joy=1-panic;
 }
 V body(V p) const{return origin+B(p*V(1/sqrt(stretch),stretch,1/sqrt(stretch)));}
 V head(V p) const{return face+A(p*V(1+.114f*impact,1-.167f*impact+.033f*release,1));}
 V shoe(float d) const {
  float kick=glide*sin(t*5.27f+d*PI*.5f)+release*sin((t-4.38f)*5.89f+d*PI*.5f);
  return V(x+.301f*d+.061f+kick*.203f-.12f*release,.122f+y+.173f*abs(kick)+.14f*release+.093f*(glide+release)*(1-d),.172f-.115f*d+kick*.122f);
 }
 void skull(Stage& S)const;
 void mantle(Stage& S)const;
 void arms(Stage& S)const;
 void sail(Stage& S)const;
};
void Flight::skull(Stage& S)const{
 float belly=peak(t,2.61,.146);
 auto pad=[&](float x,float y){
  return .271f*gauss(x/.267f)*gauss((y+.128f)/.193f)
      +.087f*gauss((abs(x)-.249f)/.144f)*gauss((y+.166f)/.133f)
      -.047f*gauss((abs(x)-.19f)/.142f)*gauss((y-.058f)/.184f);
 };
 auto front=[&](float x,float y){return .515f*sqrt(sat(1-sq(x/(.538f*(1+.144f*gauss((y+.166f)/.175f))))-sq(y/.507f)))+pad(x,y);};
 auto point=[&](float x,float y,float bias=.018f){return head(V(x,y,front(x,y)+bias));};
 S.mesh(104,72,[&](float u,float v){
  float a=TAU*u,b=PI*(v-.5f);
  float y=.507f*sin(b);
  float x=.538f*sin(a)*cos(b)*(1+.144f*gauss((y+.166f)/.175f));
  float z=.515f*cos(a)*cos(b)+pad(x,y)*ss(.013f,.41f,cos(a));
  float q=y+.063f-.041f*gauss((abs(x)-.32f)/.12f)+.064f*gauss(x/.109f);
  float cream=ss(.008f,-.007f,q)*ss(-.021f,.211f,z);
  V p(x,y,z);
  return Point{head(p),mix(fur,muzzle,cream),p,FACE};
 });
 for(float d:{-1.f,1.f}){
  float lag=.064f*sin(4*t+d)+.204f*belly+.22f*release;
  Axes earAxis=A.turn(A.y,d*(.244f-.38f*lag)).turn(A.z,d*(-.481f-lag));
  V center=head(V(d*.457f,.265f-.114f*lag,-.122f));
  S.mesh(63,38,[&](float u,float v){
   float a=u*TAU,b=(v-.5f)*PI;
   float x=sin(a)*cos(b),y=sin(b),z=cos(a)*cos(b);
   V p(.312f*x*(1+.135f*y),.392f*y,.144f*z-.154f*sq(sat(z)));
   float h=ss(.491f,.521f,z);
   V c=mix(fur,mix(rose,rgb(0xce685c),ss(.71f,.94f,z)),h);
   return Point{center+earAxis(p),c,p,EAR};
  });
  pen(S,[&](float u){
   float a=-1.09f+u*3.91f;
   float x=.67f*d*sin(a),y=.69f*cos(a),z=sqrt(sat(1-x*x-y*y));
   return center+earAxis(V(.312f*x*(1+.135f*y),.392f*y,.144f*z-.154f*sq(z)+.015f));
  },rgb(0x9d493b),.008f);
  // Tapered side tufts merge directly into the jaw.
  for(int i=0;i<2;++i){
   V a(.39f*d,-.08f-.086f*i,.126f),b(.663f*d-.037f*d*i,-.11f-.156f*i,.06f);
   S.pipe(16,11,[&](float u){
    V p=mix(a,b,u)-Y*.06f*sin(PI*u);
    return Point{head(p),i?muzzle:fur,.117f*pow(1-u,.87f),PLUME};
   });
  }
  float tilt=.006f*d+.02f*panic;
  V C=head(V(.193f*d,.063f+tilt,.461f));
  Axes D=A.turn(A.y,d*.207f).turn(A.z,-.095f*d);
  float wide=.126f+.018f*panic,tall=.186f+.025f*panic;
  // The upper and lower lid are opposed caps of a prolate globe.
  auto eye=[&](float u,float v){
   float h=(u-.5f)*PI;
   float phi=mix(.249f*cos(h),v*1.34f,blink);
   return C+D(V(wide*sin(h),tall*cos(h)*sin(phi),.117f*cos(h)*cos(phi)));
  };
  if(blink>.016f){
   S.mesh(39,42,[&](float u,float v){
    V p=eye(u,2*v-1);
    float x=sin((u-.5f)*PI),y=dot(D.y,p-C)/tall;
    float aim=arch(3.9f,4.18f,4.99f,5.35f,t);
    float ix=x-(.237f+.091f*aim-.134f*d-.191f*release),iy=y+.154f*glide-.209f*aim+.01f;
    float iris=sq(ix/.59f)+sq(iy/.669f);
    V c=mix(dark,eyeWhite,ss(.92f,1.024f,iris));
    c=mix(c,rgb(0xffffed),ss(.032f,.017f,sq(ix+.18f)+sq(iy-.284f)));
    return Point{p,c,V(x,y,.1f),WHITE};
   });
  }
  pen(S,[&](float u){return eye(u,1)+D.z*.009f;},dark,.017f+.012f*(1-blink),INK,32);
  pen(S,[&](float u){
   float x=d*(.071f+.271f*u),y=.272f+.078f*sin(PI*u)+.058f*panic+.038f*bow-.044f*u;
   return point(x,y);
  },line,.021f);
  // Freckles are painted on the cheeks.
  for(int j=0;j<3;++j){
   float x=(.293f+.045f*j)*d,y=-.126f+.021f*(j%2);
   S.oval(point(x,y,.026f),V(.014f,.013f,.012f),rgb(0x94402f),INK,A,9);
  }
  for(int i=0;i<2;++i){
   V root=V(.208f*d,-.144f-.04f*i,.66f-.036f*i);
   V tip=V(d*(.746f-.096f*i),-.023f-.223f*i+.033f*sin(6*t),.522f+.019f*i);
   brush(S,head(root),head(root+X*(.159f*d)+Y*.016f),head(tip-X*(.153f*d)+Y*.097f),head(tip),line,.0065f);
  }
 }
 // The snout follows the head turn, concealing the far eye.
 V nose=head(V(0,-.075f,.761f+.021f*sin(t*11)));
 S.oval(nose,V(.134f,.086f,.093f),rgb(0x441d26),NOSE,A.turn(A.x,.13f),41);
 S.oval(nose+A(V(-.041f,.041f,.075f)),V(.039f,.014f,.016f),rgb(0xfddcaf),GLINT,A,16);
 const float smile=.21f*glide+.56f*release+.22f*joy-.13f*bow;
 S.mesh(53,18,[&](float u,float v){
  float x=(2*u-1)*(.244f-.146f*panic);
  float h=hump(u,.633f-.233f*panic);
  float y=-.194f-.056f*h-.012f*bow-.119f*v*h*(.358f+smile+.81f*panic)-.051f*panic*abs(2*u-1);
  return Point{point(x,y,.044f),mix(line,rose,ss(.60f,.75f,v)*ss(.51f,.17f,abs(u-.5f))),V(x,y,.41f),SMILE};
 });
 if(panic<.9f)for(float d:{-1.f,1.f})pen(S,[&](float u){
  return point(d*(.23f+.039f*u),-.213f+.011f*sin(PI*u)+.029f*u,.04f);
 },line,.0094f);
 // Three swept locks, bending with a few frames of follow-through.
 for(int i=0;i<3;++i){
  float lag=.089f*belly+.018f*sin(t*6+i);
  V a(.168f-.119f*i,.43f-.012f*i,.128f+.047f*i);
  V b(a.x-.184f-.045f*i,.625f-.038f*i-lag,.134f);
  S.pipe(21,10,[&](float u){
   V p=mix(a,b,u)+Y*(.127f*sin(PI*u));
   return Point{head(p),fur,.095f*pow(1-u,.73f),PLUME};
  });
 }
}
void Flight::mantle(Stage& S)const{
 // Coat fronts cut open on a taper. One spine drives collar, buttons and hem.
 auto torso=[&](float a,float b){
  float r=cos(b),y=.558f*sin(b);
  float waist=1-.267f*sin(b);
  return V(.422f*r*sin(a)*waist,y,.409f*r*cos(a)*waist);
 };
 S.mesh(95,55,[&](float u,float v){
  float a=(u-.5f)*TAU,b=(v-.5f)*PI;
  V p=torso(a,b);
  float chest=ss(1.31f,1.23f,abs(a));
  V c=mix(fur,muzzle,chest);
  return Point{body(p),c,p,BODY};
 });
 for(float d:{-1.f,1.f}){
  auto vest=[&](float a,float v){
   float u=mix(.089f+.391f*sq(v-.31f),PI,a);
   float b=mix(-.521f-.19f*gauss((u-.28f)/.34f),.89f,v);
   V p=torso(u*d,b)*V(1.062f,1,1.064f);
   p.y+=.05f*ss(1.4f,2.9f,u);
   return p;
  };
  S.mesh(62,27,[&](float u,float v){
   V p=vest(u,v);
   V shade=mix(gold,blue,ss(.015f,.021f,min(u,v*.32f)));
   return Point{body(p),shade,p,VEST};
  });
  for(int k=0;k<2;++k){
   V p=vest(.048f,.281f+.279f*k);
   S.oval(body(p+Z*.008f),V(.031f,.031f,.02f),gold,BELL,B,14);
  }
 }
 S.pipe(51,11,[&](float u){
  V p=torso(u*TAU,.75f+.079f*cos(TAU*u))*V(1.12f,1,1.16f);
  return Point{body(p),gold,.079f,COLLAR};
 });
 V knot=body(V(-.293f,.334f,.091f));
 S.oval(knot,V(.126f,.094f,.089f),gold,COLLAR,B,21);
 for(int i=0;i<2;++i){
  S.mesh(36,6,[&](float u,float v){
   float gust=.644f+.264f*glide+.63f*wind;
   float y=.143f*sin(5*u-9*t+i)*u*gust;
   float w=(.061f+.035f*u)*(2*v-1);
   float z=.086f*sin(5*u-6*t+i)*u;
   V p=knot+V(-(.74f+.24f*i)*u*gust-.11f*w,-(.33f-.26f*i)*u+y+w,z-.29f*u);
   return Point{p,mix(gold,lemon,v),V(u,v,0),TRIM};
  });
 }
 // Hind quarters, bent knees, soft feet and a heel-to-toe roll on the landing.
 for(float d:{-1.f,1.f}){
  V a=body(V(.181f*d,-.247f,.013f)),b=shoe(d);
  V ankle=b-Y*.019f-X*.041f;
  V k=elbow(a,ankle,.307f,.322f,V(.42f*d,.18f,1));
  S.pipe(29,12,[&](float u){
   V q=bez(a,k+Y*.026f,k,ankle,u);
   return Point{q,fur,.078f+.106f*sq(1-u)+.028f*sin(PI*u),LIMB};
  });
  float kick=glide*sin(t*5.27f+d*PI*.5f)+release*sin((t-4.38f)*5.89f+d*PI*.5f);
  Axes ax=Axes{}.turn(Y,.66f+.23f*d).turn(Z,kick*.71f-.45f*release);
  S.mesh(43,23,[&](float u,float v){
   float a=u*TAU,g=PI*(v-.5f);
   V q(.139f*sin(a)*cos(g),.121f*sin(g),.297f*cos(a)*cos(g)+.095f);
   q.y*=1+.052f*cos(a)*cos(g);
   q.y=max(q.y,-.115f);
   return Point{b+ax(q),muzzle,q,TOES};
  });
  for(int i=0;i<2;++i)pen(S,[&](float u){
   float a=(i-.5f)*.71f,g=-.039f+.881f*u;
   return b+ax(V(.141f*sin(a)*cos(g),.125f*sin(g),.304f*cos(a)*cos(g)+.094f));
  },brown,.0064f);
 }
 V root=body(V(-.16f,-.236f,-.281f));
 float wave=.27f*sin(4.13f*t-.74f)-.29f*release;
 V mid=V(x-1.49f-.11f*release,.22f+.53f*y+.19f*sin(t*5),-.27f);
 V tip=V(x-1.35f+wave,1.061f+.45f*y+.26f*sin(t*3.74f),-.252f);
 V left=V(x-2.04f-.18f*wind,mid.y+.329f,-.335f);
 S.pipe(79,11,[&](float u){
  V p=u<.59f?bez(root,root+V(-.42f,.354f,-.18f),mid+V(.58f,-.13f,0),mid,u/.59f):
   bez(mid,mid+V(-.95f,.17f,0),left+V(-.04f,.69f+.22f*wave,0),tip,(u-.59f)/.41f);
  float r=.053f*pow(max(.0f,1-u),.52f);
  p.y=smoother(p.y,.061f,.118f);
  return Point{p,rose,r,TAIL};
 });
}
void Flight::arms(Stage& S)const{
 for(float d:{-1.f,1.f}){
  V shoulder=body(V(.288f*d,.251f,.041f));
  V hand=d>0?palm:other;
  V n=unit(shoulder-hand);
  V wrist=hand+.081f*n;
  V bend=elbow(shoulder,wrist,.406f,.379f,V(.24f*d,-1,.34f));
  S.pipe(36,12,[&](float u){
   V p=bez(shoulder,bend,bend,wrist,u);
   float r=.089f+.017f*cos(PI*u)+.039f*peak(u,.12f,.20f);
   return Point{p,fur,r,ARM};
  });
  S.pipe(14,11,[&](float u){
   V p=bez(shoulder,bend,bend,wrist,.75f+.11f*u);
   return Point{p,blue,.087f+.012f*hump(u),COLLAR};
  });
  if(d>0){
   Axes handSpace=Axes{}.turn(Z,.143f).turn(Y,.12f);
   S.oval(hand,V(.144f,.155f,.104f),muzzle,PAW,handSpace,25);
   for(int i=0;i<3;++i){
    V q=hand+V(.067f,.076f*(i-1),.076f);
    S.pipe(14,9,[&](float u){
     V p=q+V(.109f*cos(PI*u+.35f),.013f*sin(PI*u),.074f*sin(PI*u+.35f));
     return Point{p,muzzle,.046f-.011f*u,FINGER};
    });
    if(i<2)pen(S,[&](float u){return q+V(.109f*cos(PI*u+.35f),.034f,.112f*sin(PI*u+.35f));},brown,.0061f);
   }
   S.oval(hand+V(-.066f,.044f,.096f),V(.081f,.064f,.078f),muzzle,PAW,handSpace,17);
  }else{
   V spread=unit(hand-wrist);
   V up=unit(cross(spread,Z));
   Axes H{spread,up,unit(cross(spread,up))};
   S.oval(hand,V(.145f,.107f,.085f),muzzle,PAW,H,24);
   for(int i=-1;i<=1;i++){
    V root=hand+H(V(.061f,.069f*i,.009f));
    V tip=hand+H(V(.246f-.039f*i*i,.134f*i,.041f));
    S.pipe(12,9,[&](float u){
     V p=mix(root,tip,u)+up*.014f*sin(u*PI);
     return Point{p,muzzle,.048f*(.99f-.35f*u),FINGER};
    });
    S.oval(tip,V(.031f),muzzle,FINGER,H,12);
   }
   S.oval(hand+H(V(.004f,.078f,.044f)),V(.067f,.09f,.053f),muzzle,PAW,H,15);
  }
 }
}
void Flight::sail(Stage& S)const{
 V d=stem-palm;
 V center=palm-.28f*unit(d);
 S.pipe(41,12,[&](float u){
  V p=mix(center,stem,u)+V(.127f,.021f,-.19f)*sin(PI*u)*ss(.21f,.71f,u);
  return Point{p,mix(rgb(0x853324),gold,u),.027f+.013f*u,STEM};
 });
 // The umbrella is one folded five-lobe lamina. Its midrib turns the tip
 // toward the wind, with the lateral palisade following a fraction later.
 float lift=.054f*sin(5*t)+.123f*impact+.157f*bow-.019f*wind+.01f*release+.041f*shiver;
 V axis=unit(V(-1,lift,.034f+.19f*sin(t*3.65f)));
 V side=rot(unit(cross(Y,axis)),axis,-.377f-.126f*bow+.117f*sin(t*3.33f));
 V normal=unit(cross(axis,side));
 auto edge=[&](float u){
  float v=abs(u);
  float peaks[]={3.25f,2.26f,2.37f,1.98f,2.37f,1.64f,1.68f,1.26f,1.49f,.75f,.83f,0};
  float times[]={0,.132f,.19f,.27f,.376f,.48f,.56f,.625f,.716f,.81f,.875f,1};
  int i=0;while(i<10&&v>times[i+1])i++;
  float f=(v-times[i])/(times[i+1]-times[i]);
  return mix(peaks[i],peaks[i+1],f)+.048f*sin(44*v)*sin(PI*v);
 };
 auto leaf=[&](float a,float r,float height=0.f){
  float d=edge(a)*r,angle=a*1.51f;
  float x=d*cos(angle),z=d*sin(angle);
  float curl=.355f*sin(PI*x/3.25f)-.169f*sq(z)+.088f*z*sin(5*t-2*x)+.074f*sin(abs(a)*15.13f)*r;
  return stem+axis*x+side*z+normal*(curl+height);
 };
 S.mesh(176,34,[&](float u,float v){
  float a=u*2-1;
  V p=leaf(a,v);
  float edge=ss(.58f,1.f,v)*.63f+.109f*sin(a*17)+.031f*sin(v*31+a);
  V color=mix(rgb(0xc73128),rgb(0xff8427),edge);
  return Point{p,color,V(a,v,0),LEAF};
 });
 for(float a:{-.875f,-.716f,-.376f,-.19f,0.f,.19f,.376f,.716f,.875f}){
  pen(S,[&](float u){return leaf(a,.943f*u,-.011f);},rgb(0xffbd47),a==0?.015f:.009f,VEIN,25);
  pen(S,[&](float u){return leaf(a,.943f*u,.011f);},rgb(0xffcc53),a==0?.015f:.008f,VEIN,25);
 }
}
