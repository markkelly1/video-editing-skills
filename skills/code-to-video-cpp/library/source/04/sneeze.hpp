#pragma once
namespace clay {
V lime=rgb(0x82b042),dark=rgb(0x3f702d),light=rgb(0xc4d45a),belly=rgb(0xf2cd79),cheek=rgb(0xf8ac49),moss=rgb(0x537332);
void pressed(Stage&d,V p,V size,V colour,M R={},int n=28){
 d.ell(CLAY,p,size,colour,R,n,control?0:.04f);
}
void reeds(Stage&d,float t){
 // A deep marsh set with stems, crowned seed heads and crumpled leaves.
 for(int i=0;i<130;i++){
  int h=22*i+1;float x=bipolar(h)*7,z=-2.7f-rnd(h+1)*5;
  V base{x,-1,z},tip{x+bipolar(h+2)*1.3f+.14f*sinf(.8f*t+x),rnd(h+3)*5.8f+.5f,z+bipolar(h+4)};
  V mid=mix(base,tip,.58f)+X*(.48f*bipolar(h+5));
  V col=mix(rgb(0x144f50),rgb(0x60924e),rnd(h+6))*(.6f+.66f*rnd(h+8));
  if(i%5==0){
   d.tube(LEAF,9,5,[&](float u){return bez(base,mid,tip,u);},col,.048f,.022f);
   d.ell(MATTE,tip,{.12f,.12f,.59f},rgb(0xdc6529)*(1+.3f*bipolar(h+7)),orient(tip-mid),14);
  } else{
   float w=.14f+.44f*rnd(h+9);
   d.grid(LEAF,4,8,[&](float a,float b){
    float q=a*2-1;V p=bez(base,mid,tip,b)+V{q*w*sinf(2.4f*(1-b)),0,.11f*abs(q)+.12f*sinf(b*8+q)};
    return Vertex{p,col*(.8f+.23f*q+.43f*b),p};});
  }
 }
 for(int i=0;i<45;i++){
   int h=41*i+64;float u=bipolar(h)*6,v=.1f+powf(rnd(h+2),1.9f)*5; if(abs(u)<2.6f&&v<2.75f)continue;
   float radius=.022f+.064f*rnd(h+3);
   d.ell(BRIGHT,{u,v,-2.16f-.33f*rnd(h+4)},gray(radius),rgb(0xffd77e)*(.56f+.58f*rnd(h+5)),{},8);
 }
 d.grid(WATER,70,48,[&](float a,float b){
   V p{(a-.5f)*17,-.24f,b*8-6};
   p.y+=.012f*sinf(p.z*18+p.x*2-t*2)+.012f*noise(p*3+Z*t*.24f);return Vertex{p,rgb(0x22676b),p};});
 for(int i=0;i<29;i++){
  int h=i*19+55;float x=bipolar(h)*5,z=.7f-4*rnd(h+1);
  if(abs(x)<2.7f)z-=1.9f;
  V base{x,-.32f,z};
  V up=norm({bipolar(h+3),.32f+1.22f*rnd(h+4),bipolar(h+5)});
  float len=.32f+.88f*rnd(h+6);
  V tip=base+up*len;
  V mid=base+Y*len*.75f;
  V col=mix(rgb(0x206837),rgb(0x9caf42),rnd(h+7));
  d.grid(LEAF,6,14,[&](float a,float b){
    float q=a*2-1;V p=bez(base,mid,tip,b)+X*(q*.42f*sinf(pi*b))+Z*(.11f*abs(q)*sinf(pi*b));
    return Vertex{p,col*(.8f+.19f*q+.23f*b+.15f*bell(q*10)),p};
  });
 }
 // The old, uneven lily pad buckles where the front feet sit.
 d.grid(LEAF,100,26,[&](float a,float b){
   float u=a*tau-1.77f;float r=b*(1-.35f*bell(23*(a-.5f))+.024f*sinf(17*u)+.029f*sinf(u*6));
   V p{.12f+3.46f*cosf(u)*r,-.052f+.18f*pow4(r)+.054f*sinf(6*u)*r*r,2.18f*sinf(u)*r};
   p.y+=.017f*cosf(18*u)*r+.019f*noise(p*3);
   V co=mix(rgb(0x2c7147),rgb(0x99b245),pow4(r));
   return Vertex{p,co*(1+.1f*sin(18*u)+.07f*noise(p*5)),p};
 },true);
 for(int i=0;i<18;i++){
  float a=tau*i/18-1.77f;
  d.tube(LEAF,12,5,[&](float t){float r=t*.93f;return V{.12f+3.46f*cosf(a)*r,-.037f+.18f*pow4(r)+.054f*sinf(6*a)*r*r+.017f*r,2.18f*sinf(a)*r};},rgb(0x889c49),.027f,.002f);
 }
 for(int i=0;i<50;i++){
  int h=i*33+12; float a=rnd(h)*tau,r=sqrtf(rnd(h+1))*.95f;
  V p{.12f+3.46f*cosf(a)*r,-.043f+.18f*pow4(r)+.054f*sinf(6*a)*r*r+.017f*cosf(18*a)*r,2.18f*sinf(a)*r};
  float k=.013f+.08f*pow4(rnd(h+4));
  d.ell(GLAZE,p,{k,k*.76f,k},rgb(0x86ae6b),{},10);
 }
}
void parachute(Stage&d,V seed,V axis,float l,float size,int i,bool hero){
 V k=norm(axis), side=orient(k).x;
 auto stem=[&](float u){return seed+k*l*u+side*(.018f*sinf(pi*u+i*.02f));};
 d.tube(SEED,3,4,stem,rgb(0xf2d09a),hero?.009f:.005f,.003f);
 d.ell(MATTE,seed,{.015f,.015f,.051f},rgb(0xce8540),orient(k),8);
 V anchor=stem(1);M m=orient(k);
 int count=hero?28:14;
 for(int j=0;j<count;j++){
  float a=(j+.14f*bipolar(j+i*31))*tau/count;
  V r=m*V{cosf(a),sinf(a),0};
  float w=(.81f+.33f*rnd(i+j*16))*size;
  V e=anchor+(r*.87f+k*(.51f+.18f*bipolar(i*41+j)))*w;
  d.tube(SEED,hero?4:2,3,[&](float u){return bez(anchor,anchor+r*(w*.36f)+k*(w*.44f),e,u);},rgb(0xfff6ca),hero?.012f:.0055f,hero?.005f:.0023f);
 }
}
void flower(Stage&d,float f,float breath,V nose,float attack){
  float t=f/24,rock=.13f*sinf(t*5.2f);
  float bend=s(6,28,f)*s(82,42,f);
  float blow=s(80,86,f),e=max(0.f,f-86.f);
  float spring=blow*expf(-.057f*e)*cosf(e*.24f);
  V base{-2.34f,-.03f,.21f},head{-1.68f+rock+.64f*bend-.67f*spring,1.52f+.096f*sinf(t*4.8f)+.16f*breath+.17f*bend-.19f*spring,.93f};
  // The heavy head droops at the far end of the bend. Graze the cheek
  // beneath the eye while the pupil follows the drifting spokes.
  float sag=pulse(19,31,41,56,f);
  head+=V{-.037f,-.193f,0}*sag;
  V mid=mix(base,head,.62f)+V{-.25f+.43f*spring,.26f+.083f*sag,0};
  d.tube(CLAY,24,10,[&](float u){return bez(base,mid,head,u);},rgb(0xa1bd4b),.053f,.036f);
  for(float side:{-1.f,1.f}){
   V a=bez(base,mid,head,.17f);
   d.grid(LEAF,6,16,[&](float u,float v){
    float q=(2*u-1)*sinf(pi*v);
    V p=a+V{.65f*side*v,.47f*sinf(2.1f*v),.18f*side*v}+V{0,.11f*q+.049f*abs(q),.22f*q};
    return Vertex{p,rgb(0x90b238)*(1+.12f*q),p};});
  }
  pressed(d,head,gray(.164f),rgb(0xc38a3b),{},24);
  for(int i=0;i<104;i++){
   float a=i*2.399963f,r=(i+.5f)/104*2-1;
   V k{cosf(a)*sqrtf(1-r*r),r,sinf(a)*sqrtf(1-r*r)};
   V seed=head+k*.147f;
   float launch=80+3*(1-k.x)+3*rnd(i*9+44);
   float u=max(0.f,f-launch)/24;
   if(u>0){
    float drag=1-expf(-u*1.4f),turb=sin(11*u+i*.31f);
    seed+=V{-drag*(1.6f+4.3f*rnd(i*7))+k.x*drag*1.74f+.14f*turb*u,
           drag*(1.1f+3.2f*(k.y+.28f))-.91f*u*u,
           k.z*drag*4+1.33f*drag};
    k=norm(k+V{-drag*1.6f,turb*drag+drag,cosf(u*9+i)*drag});
   }
   if(seed.x< -4.5f||seed.y<-.5f||seed.y>4.2f||seed.z>5.4f)continue;
   parachute(d,seed,k,.34f+.024f*bipolar(5*i),.16f,i,false);
  }
  // One reluctant tuft loops over the blast and settles on the clay snout.
  float u=s(83,126,f);
  V a=head+V{.13f,.075f,0};
  V seed=bez(a,{-2.31f,2.65f,1.96f},{.65f,2.71f,1.56f},nose,u);
  V k=norm(mix(V{.91f,.55f,0},V{.08f,1,.1f},u)+V{.45f*sinf(16*u)*(1-u)+.17f*sinf(.52f*f)*s(118,130,f),0,.49f*sinf(7*u)});
  parachute(d,seed,k,.4f,.23f,411,true);
}
void eyes(Stage& d,V center,M R,float side,float f,float blink,float tension,float inflate){
  V c=center+R*V{side*.59f,.423f+.052f*tension,.36f};
  M B=R*ry(.27f*side+.105f)*rz(-side*.11f);
  auto P=[&](V p){return c+B*p;};
  pressed(d,P({0,-.016f,-.068f}),{.483f,.532f,.407f},mix(lime,dark,.22f),B,40);
  V e=P({0,.038f,.144f});float r=.354f;
  float dart=s(8,11,f)*s(39,32,f),panic=s(89,92,f),crossed=s(116,121,f);
  float aim=-.02f-.193f*side-.33f*dart+.16f*panic-.48f*crossed*side;
  float look=-.14f+.024f*sin(.27f*f)+.21f*tension+.26f*panic-.41f*crossed;
  M g=B*ry(aim)*rx(-look);
  // A glass eyeball with amber marbling. The whole globe rolls inside the lids.
  d.globe(EYE,58,34,[&](V q,float u,float v){
   return Vertex{e+g*(q*r),V{.49f+.023f*panic,.305f+.055f*panic,.715f+.05f*inflate},q,g*q};
  });
  for(float top:{-1.f,1.f}){
    float open=top>0?.78f+.36f*inflate-.26f*tension:.81f;
    float margin=top*mix(open,-.009f,blink)-.04f; if(top>0)margin+=.44f*crossed*side;
    auto lid=[&](float a,float b){
     float u=(a-.5f)*pi;
     float phi=mix(margin+.091f*side*sin(u),top*2.06f,b);
     V q{sinf(u),cosf(u)*sinf(phi),cosf(u)*cosf(phi)};
     return q*(r+.023f+.028f*sinf(b*pi));
    };
    V colour=top>0?mix(lime,dark,.13f):mix(lime,belly,.51f);
    d.grid(CLAY,36,14,[&](float a,float b){
      V q=lid(a,b);return Vertex{e+B*q,colour*(.81f+.24f*s(0,.11f,b)),q};});
    d.tube(CLAY,28,8,[&](float u){return e+B*lid(u,0);},top>0?dark:mix(dark,belly,.23f),.022f);
    if(top>0) d.tube(CLAY,27,6,[&](float u){return e+B*lid(.12f+.76f*u,.17f);},mix(dark,lime,.52f),.009f);
  }
}
void performance(Stage& d,float f){
 float time=f/24;
 float inhale=pulse(33,45,46,54,f)*.55f+pulse(51,76,78,82,f);
 float sneeze=pulse(78,83,86,98,f);
 float recoil=s(86,91,f)*expf(-.075f*max(0.f,f-91))*cosf((f-91)*.28f);
 float grimace=s(39,53,f)*s(95,86,f);
 float blink=max({pulse(14,16,17,20,f),pulse(43,45,47,50,f),pulse(67,78,91,97,f),pulse(105,107,108,111,f)});
 float gaze=s(7,25,f)*s(42,35,f),last=s(105,123,f);
 float tilt=-.071f-.14f*gaze+.15f*inhale-.15f*sneeze+.094f*recoil+.11f*last;
 float open=.032f+.12f*inhale+.90f*sneeze+.18f*pulse(93,96,104,110,f);
 float squash=1+.08f*inhale-.17f*sneeze;
 float width=1+.05f*inhale+.13f*sneeze;
 V base{.74f,0,0};
 V c=base+V{-.04f-.13f*gaze+.19f*inhale-.30f*sneeze+.14f*recoil,
            1.534f+.032f*sinf(3.4f*time)+.191f*inhale-.223f*sneeze+.16f*recoil+.034f*last,
            .134f+.122f*gaze-.12f*inhale+.145f*sneeze};
 M R=ry(-.398f-.095f*gaze-.18f*sneeze+.14f*last)*rz(tilt)*rx(.014f-.12f*inhale+.24f*sneeze);
 auto P=[&](V p){return c+R*p;};
 // Broad hind hocks and short, splayed front digits. The pads stay on the leaf.
 for(float i:{-1.f,1.f}){
   V haunch=base+V{1.02f*i,.451f-.07f*sneeze,-.154f};
   pressed(d,haunch,{.563f,.501f,.65f},mix(dark,lime,.74f),rz(-i*.46f),32);
   pressed(d,base+V{i*1.28f,.118f,.168f},{.45f,.173f,.5f},dark,ry(i*.46f),26);
   for(int j=0;j<4;j++){
     V toe=base+V{i*(1.1f+j*.16f),.04f,.83f-j*.078f};
     pressed(d,toe,{.135f,.087f,.196f},mix(lime,cheek,.38f),ry(i*.4f),16);
   }
 }
 V mid=mix(base,c,.52f);
 pressed(d,mid+V{.058f,-.02f,-.143f},{1.038f*width,.91f*squash,.878f},lime,ry(-.4f),50);
 d.globe(CLAY,62,55,[&](V q,float a,float b){
    float ripple=s(.2f,.86f,q.z)*bell((q.y+.14f)*2.73f);
    V p=q*V{.86f*width,.769f*squash,.525f+.069f*inhale};
    float folds=ripple*(.015f*sinf(q.y*36+.9f*q.x+.24f*sinf(q.x*5)));
    p.z+=folds+.009f*noise(p*6);
    return Vertex{mid+V{-.084f,-.032f,.358f}+R*p,belly*(1+folds*2.8f),p};
 });
 for(float i:{-1.f,1.f}){
   V shoulder=mix(base,c,.63f)+V{.76f*i,0,.34f-.12f*sneeze};
   V elbow=base+V{1.06f*i+.075f*recoil-.27f*i*sneeze,.474f+.057f*inhale-.17f*sneeze,.66f-.44f*sneeze};
   V palm=base+V{.839f*i,.097f,1.109f};
   d.loft(CLAY,27,14,[&](float u){
     V p=bez(shoulder,elbow+V{i*.214f,.026f,-.14f},elbow+V{i*.06f,-.01f,.25f},palm,u);
     return Vertex{p,mix(lime,belly,.32f*u),gray(.214f-.088f*u+.024f*sinf(2*pi*u))};});
   pressed(d,palm,{.219f,.119f,.214f},mix(lime,belly,.29f),{},22);
   for(int j=-1;j<=1;j++){
     float stress=sneeze*.07f;
     V toe=palm+V{j*(.27f+stress)-.076f,-.063f,.344f-.092f*abs(j)};
     float a=atan2f(toe.z/2.18f,(toe.x-.12f)/3.46f);float r=sqrtf(sq(toe.z/2.18f)+sq((toe.x-.12f)/3.46f));toe.y=-.005f+.18f*pow4(r)+.054f*sinf(6*a)*r*r+.017f*cosf(18*a)*r; V knuckle=mix(palm,toe,.6f)+Y*(.096f+.079f*grimace+.012f*j);
     d.tube(CLAY,9,8,[&](float u){return bez(palm,knuckle,toe,u);},mix(lime,belly,.58f),.069f,.059f);
     pressed(d,toe,{.097f,.06f,.108f},mix(lime,belly,.7f),{},14);
   }
 }
 // The split latitudes of a single thumb-moulded face form both lips.
 auto head=[&](float a,float b,float half){
   float u=a*pi,co=cosf(u),si=sinf(u),angle=pi*.5f*b;
   float x=1.264f*si*spow(cosf(angle),.85f)*width;
   float mouth=-.202f+.183f*sq(si)+.069f*grimace*co;
   float gape=powf(sat(co),1.55f)*open;
   float y=mix(mouth+gape*(half>0?.118f:-.493f),half>0?.712f:-.585f,spow(sinf(angle),.92f));
   float z=co*spow(cosf(angle),.866f)*(.924f+.052f*inhale);
   if(half>0)z+=sat(co)*(.114f*bell((b-.125f)*6)+.038f*bell((b-.29f)*3));
   else z+=sat(co)*(.074f*bell(b*5)+.097f*bell((b-.29f)*5));
   V q{x,y*squash,z};
   if(!control)q+=norm(q)*(.026f*noise(q*3.3f)+.009f*noise(q*7.4f));
   return q;
 };
 for(float half:{-1.f,1.f}){
   d.grid(CLAY,104,42,[&](float a,float b){
     V q=head(a*2-1,b,half);
     V col=half<0?mix(belly,lime,s(.52f,1.17f,abs(q.x))):mix(lime,light,s(.54f,1.f,q.z));
     col=mix(col,cheek,s(.49f,.9f,q.z)*s(.49f,.87f,abs(q.x))*.54f);
     return Vertex{P(q),col,q};},true);
 }
 d.grid(MATTE,75,10,[&](float a,float b){
    float s=a*2-1;V q=mix(head(s,0,-1),head(s,0,1),b);
    q.z-=.13f*open*sinf(pi*b);return Vertex{P(q),mix(rgb(0x712224),rgb(0x2b1316),sinf(pi*b)),q};},true);
 d.tube(CLAY,64,8,[&](float u){return P(head((u-.5f)*1.22f,0,1)+Z*.002f);},rgb(0x693324),.018f);
 d.loft(CLAY,68,9,[&](float u){return Vertex{P(head((u-.5f)*1.09f,0,-1)+V{0,-.018f,.007f}),mix(cheek,belly,.91f),gray(.042f*powf(max(.001f,sinf(pi*u)),.53f))};});
 if(open>.09f) pressed(d,P({-.032f,(-.21f-.331f*open)*squash,.882f}),{.412f,.137f*open,.119f*open},rgb(0xd66960),R,35);
 for(float i:{-1.f,1.f}){
  eyes(d,c,R,i,f,blink,grimace,inhale);
  V nostril=head(i*.053f,.19f,1);
  V n=norm({.23f*i,.23f,1});M F=R*orient(n);
  pressed(d,P(nostril),{.106f,.081f,.058f},mix(dark,lime,.72f),F,21);
  pressed(d,P(nostril)+F.z*.051f,{.039f,.053f,.013f},rgb(0x353319),F*rz(-i*.34f),16);
  for(int j=0;j<17;j++){
   float a=i*(.162f+.263f*rnd(34*j+3)),b=.033f+.35f*rnd(34*j+7);
   V q=head(a,b,1);
   float r=.024f+.06f*pow4(rnd(34*j+11));
   V col=mix(dark,cheek,.81f*rnd(17*j+5));
   V n=norm(q+Y*.13f);
   pressed(d,P(q),{r,r*.91f,.56f*r},col,R*orient(n),10);
  }
 }
 V nose=P(head(.014f,.252f,1)+V{0,.017f,.036f});
 flower(d,f,inhale,nose,sneeze);
}
}
void sneeze(Stage&d){
 float f=d.frame,t=f/24;
 d.view({.45f-.41f*(f/143),2.01f+.051f*sinf(t),8.74f},{.00f,1.423f,.29f},6.94f-.37f*s(8,78,f),{.1f,1.514f,.912f},47.f,-.011f);
 d.sun({-.81f,1.12f,.29f},{0,1,0},8.4f);
 d.key={1.13f,.86f,.62f};d.edge={1.42f,.93f,.45f};
 d.ground=rgb(0x967e58);d.sky=rgb(0x8db8d9);
 d.ambient=.225f;d.fill=.101f;d.softness=.103f;
 d.fogColour=rgb(0x195955);d.fogAmount=.32f;d.fogEnd=10.f;
 d.zenith=rgb(0x204447);d.horizon=rgb(0xb4b754);
 d.vignette=.72f;d.exposure=1.03f;d.bloom=.042f;d.keep=.57f;
 clay::reeds(d,t);
 // Replacement-animation exposure on twos, with single exposures through the sneeze.
 float step=(f>=76&&f<97)?f:floorf(f*.5f)*2;
 clay::performance(d,step);
}
