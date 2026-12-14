#pragma once
namespace C {
enum {CONCRETE=1,WOOD,METAL,PLAZA,FLOOR,WOOL,SKIN,HAIR,SKYLINE,BAG,LIGHT=20};
const Ink onyx(0x1a2830,METAL),steel(0x96a7a3,METAL),oak(0x9f5731,WOOD),trav(0xd5c6ab,CONCRETE),
  marble(0xf0e4ce,CONCRETE),warm(0xffc77f,LIGHT),lamp(0xffefd0,LIGHT),black(0x18182a,BAG),petrol(0x183543,WOOL),
  coat(0xffad0b,WOOL),hem(0xc26a05,WOOL),red(0xb92c21,WOOL),skin(0xd78159,SKIN),hair(0x281519,HAIR);
constexpr float start=.84f,stepX=.489f,stepY=.191f,stairZ=-1.75f;
inline V knee(V a,V b,float u,float v,V guide){
 V axis=unit(b-a);float d=max(.0001f,len(b-a));
 float h=(u*u-v*v+d*d)/(2*d);
 return a+axis*h+unit(guide-axis*dot(axis,guide))*sqrtf(max(0.f,u*u-h*h));
}
struct Pavilion:Stage{
 void limb(V a,V b,V c,V ax,float u,float v,float w,Ink ink){
   grid(14,16,[&](float i,float j){
     float k=j<.5f?2*j:2*j-1;
     V p=j<.5f?mix(a,b,k):mix(b,c,k);
     V d=unit(mix(unit(b-a),unit(c-b),ease(.36f,.64f,j)));
     V e=unit(cross(d,ax)),f=cross(d,e);
     float r=(j<.5f?mix(u,v,k):mix(v,w,k))*(.983f+.052f*sinf(j*15.8f));
     return p+(e*cosf(tau*i)+f*sinf(tau*i))*r;
   },ink,true);
 }
 void head(Basis b,float f,float turn,float lift){
   // Profiled jaw, temples and brow under a dark blue cloche.
   rod(b.at(0,-.201f,0),b.at(0,-.031f,0),.047f,skin);
   grid(28,16,[&](float u,float v){
      float a=tau*u,vertical=-.115f+.245f*v;
      float r=powf(max(.0001f,sinf(v*pi)),.44f);
      return b.at(.023f*(1-v)+cosf(a)*r*.092f,vertical,sinf(a)*r*(.068f+.019f*v));
   },skin,true);
   bulb(b,{.094f,-.029f,0},{.025f,.022f,.015f},skin);
   bulb(b,{.091f,-.06f,0},{.013f,.006f,.028f},red);
   for(int j:{-1,1}){
     bulb(b,{.087f,-.004f,.045f*j},{.011f,.006f,.008f},hair,10,7);
     rod(b.at(.088f,.012f,.031f*j),b.at(.072f,.016f,.061f*j),.004f,hair);
     bulb(b,{-.011f,-.03f,.071f*j},{.019f,.025f,.012f},skin,10,8);
     bulb(b,{-.01f,-.05f,.08f*j},V(.012f),warm,8,6);
   }
   bulb(b,{-.061f,-.032f,0},{.067f,.123f,.093f},hair);
   bulb(b,{-.109f,-.114f,0},{.059f,.057f,.064f},hair);
   turnHat(b.shift({0,.034f,0}).roll(.078f-.123f*lift));
   V back=b.at(-.147f,-.146f,0);
   for(int i:{-1,1})grid(16,4,[&](float u,float v){
      V p=bez(back,back-b.x*.144f,back-b.x*.21f-Y*.082f,
       back-b.x*(.234f+.106f*sinf(f*.118f+i)*.35f-.127f*turn)-Y*(.23f+.15f*turn+.04f*i)+b.z*(.074f*i),u);
      return p+(Y*.04f+b.z*.044f)*(v-.5f)+b.z*u*.031f*cosf(u*9+f*.166f);
   },red);
 }
 void turnHat(Basis b){
  turn(b,{{0,-.003},{.108,0},{.15,-.014},{.151,-.008},{.102,.01},{.1,.043},{.094,.073},{.078,.089},{.05,.093},{.0,.096}},petrol,30);
  hoop(b.at(0,.026f,0),b.x,b.z,.103f,.009f,coat,28,6);
 }
 void person(float frame,bool outside){
   float phase=frame/11.f+(outside?0:.32f+.56f*ease(81.f,131.f,frame)),n=outside?min(phase,8.f):phase;
   float face=outside?ease(68.f,96.f,frame):0;
   float recoil=outside?ease(103.f,118.f,frame)*(1-ease(123.f,137.f,frame)):0;
   float check=outside?ease(117.f,131.f,frame):0;
   float gesture=outside?ease(70.f,86.f,frame)*(1-ease(97.f,111.f,frame))+check:0;
   float swing=outside?1-ease(74.f,89.f,frame):1;
   auto mark=[&](int j){
    if(outside)return V(j<8?4.67f-j*.611f:.307f,0,1.38f);
    if(j<8)return V(start-.155f+(j-7)*.57f,0,stairZ);
    return V(start+(j-7.5f)*stepX,(j-7)*stepY,stairZ);
   };
   int i0=int(floorf(n));float u=fract(n);
   V center=mix((mark(i0-1)+mark(i0))*.5f,(mark(i0)+mark(i0+1))*.5f,u);
   float yaw=outside?pi-1.36f*face:0;
   float rise=.886f+.05f*sq(sinf(n*pi))*swing+.067f*(1.f-swing);
   Basis b=Basis{center+Y*rise}.yaw(yaw+.081f*swing*cosf(n*pi)).roll(-.03f-.069f*gesture-.096f*recoil);
   V joints[2],legs[2],shoes[2];
   for(int j:{-1,1}){
      int index=i0-(i0%2==(j>0)?0:1);
      bool move=index<i0;
      float stride=move?ease(0.f,1.f,u):0;
      float h=move?sinf(pi*u)*(.113f+.043f*ease(5.f,8.f,n)):0;
      float bend=move?.30f*sinf(tau*u):0;
      V anchor=mix(mark(index),mark(index+2),stride);
      if(!outside)anchor.y=mix(mark(index).y,mark(index+2).y,move?ease(.04f,.74f,u):0);
      Basis foot=Basis{anchor+Y*(.074f+h)}.yaw(yaw-j*.057f).roll(-bend);
      foot.p+=foot.z*(j*.092f);
      V ankle=foot.p,top=b.at(0,.018f,.085f*j);
      V joint=knee(top,ankle,.456f,.449f,b.x);
      joints[j>0]=joint;legs[j>0]=top;shoes[j>0]=ankle;
      limb(top,joint,ankle,b.z,.088f,.057f,.038f,inkLeg());
      V calf=mix(joint,ankle,.449f);
      tube(calf,ankle,.062f,.044f,black,14);
      bulb(foot,{.043f,-.026f,0},{.114f,.046f,.051f},black,16,9);
      rounded(foot,{.057f,-.056f,0},{.192f,.032f,.091f},.015f,black,2);
      box(foot,{-.024f,-.053f,0},{.057f,.04f,.078f},black);
   }
   float walk=sinf(pi*(n+.38f))*swing;
   Basis trunk=b.yaw(-.147f*walk).roll(.041f*sinf(n*tau)*swing);
   auto skirt=[&](float a,float v){
     float flare=1-ease(.04f,.49f,v),y=mix(-.32f,.58f,v);
     float radius=.149f-.033f*ease(.39f,.56f,v)+.043f*ease(.56f,.82f,v)-.062f*ease(.924f,1,v);
     V lo[2];
     for(int i=0;i<2;i++){
       V k=trunk.inv(joints[i]),h=trunk.inv(legs[i]),s=trunk.inv(shoes[i]);
       lo[i]=y>k.y?mix(h,k,sat((y-h.y)/(k.y-h.y))):mix(k,s,sat((y-k.y)/(s.y-k.y)));
     }
     V q=(lo[0]+lo[1])*.5f;
     float spread=fabsf(lo[0].x-lo[1].x)*.62f;
     float belt=1-ease(.06f,.148f,y);
     float rx=radius+spread*belt+flare*(.071f+.01f*cosf(11*a+v*3.f));
     float rz=.206f+.037f*flare-.069f*ease(.37f,.56f,v)+.057f*ease(.56f,.85f,v)-.071f*ease(.9f,1,v);
     return trunk.at(q.x*belt+cosf(a)*rx,y+.02f*flare*sinf(4*a),q.z*belt+sinf(a)*rz);
   };
   grid(38,24,[&](float u,float v){return skirt(u*tau,v);},coat,true);
   wire(40,5,[&](float f){return skirt(f*tau,.014f);},.007f,hem);
   wire(36,6,[&](float f){return skirt(f*tau,.535f);},.014f,hem);
   for(int j:{-1,1}){
    for(int k=0;k<4;k++)ball(skirt(.29f*j,.43f+.136f*k),V(.013f),black,8,6);
    V sh=trunk.at(.011f,.459f,j*.184f);
    float g=j==-1?gesture:0;
    V v=unit(-trunk.y*(1-.42f*check*g)+trunk.x*(j*walk*.45f+g*.31f+.071f*recoil)+trunk.z*(.28f*j-.61f*g-.317f*g*check));
    V el=sh+.30f*v;
    float wave=.698f*sinf((frame-90)*.45f)*g*ease(80.f,92.f,frame)*(1-check);
    float test=j==-1?check:0;
    wave+=test*(.32f+.52f*ease(127.f,138.f,frame));
    V handdir=unit(trunk.x*(.39f+walk*j*.43f+.24f*g)+trunk.y*(-1+g*2.79f)+trunk.z*(.077f*j+g*(-.39f+wave)));
    V wrist=el+handdir*.296f;
    limb(sh,el,wrist,trunk.z,.086f,.068f,.049f,coat);
    ball(sh,V(.082f),coat,14,9);
    rod(mix(el,wrist,.79f),mix(el,wrist,.862f),.058f,hem,12);
    Basis hand{wrist,unit(cross(handdir,trunk.z)),handdir};
    hand.z=cross(hand.x,hand.y);
    bulb(hand,{0,.04f,0},{.024f,.063f,.042f},black,14,8);
    for(int k=-2;k<=1;k++){
      V p=hand.at(0,.076f,k*.017f+.0085f);
      tube(p,p+hand.y*(.055f-.006f*abs(k))+hand.z*((k+.5f)*.012f*g),.009f,.006f,black,7);
    }
    if(j==1){
      Basis bag=Basis{wrist}.yaw(yaw).roll(.16f*walk);
      hoop(bag.at(0,-.107f,0),bag.x,bag.y,.078f,.009f,black,20,5);
      rounded(bag,{0,-.201f,0},{.271f,.184f,.101f},.027f,black,2);
      box(bag,{0,-.188f,.056f},{.047f,.032f,.012f},warm);
    }
   }
   bulb(trunk,{0,.564f,0},{.147f,.058f,.159f},red,20,8);
   Basis hb=trunk.shift({.018f,.692f,0}).yaw(-.15f*face-.11f*gesture).roll(-.043f-.10f*gesture-.28f*recoil);
   head(hb,frame,face,gesture);
   
 }
 Ink inkLeg(){return {0x2e2131,WOOL};}
 void plant(V p,float h){
   turn({p},{{.0,0},{.19,0},{.23,.47},{.22,.5},{0,.5}},onyx,20);
   for(int i=0;i<24;i++){
     V v=xz(2.4f*i);
     V a=p+Y*.48f,r=v*(.17f+randf(i)*.37f),b=a+r+Y*(.18f+h*(1-.031f*i));
     rod(a,b,.008f,onyx,6);
     grid(8,4,[&](float u,float k){
       return mix(mix(b-.116f*Y,b+r*.62f+.27f*Y,u),mix(b+r*.62f+.27f*Y,b+r*1.1f+.19f*Y,u),u)+cross(v,Y)*(.225f*(k-.5f)*sinf(u*pi))+Y*(.03f*sinf(pi*k));
     },Ink(i%2?0x215048:0x375042,WOOD));
   }
 }
 void slab(){
   for(float y:{3.49f,6.97f}){
     box({5.1f,y,-5.18f},{20.71f,.24f,11.36f},marble);
     box({5.1f,y-.071f,.51f},{20.74f,.116f,.037f},onyx);
     box({5.1f,y+.031f,.51f},{20.74f,.043f,.038f},steel);
     for(int j=0;j<12;j++){
       float x=-4.11f+1.68f*j;
       for(int k=0;k<6;k++){
        float z=-.99f-1.63f*k;
        box({x,y-.131f,z},{1.411f,.014f,1.32f},k%3==0?lamp:warm);
        box({x-.84f,y-.126f,z},{.017f,.018f,1.63f},onyx);
       }
     }
   }
   for(float x:{-4.32f,4.71f,12.67f})for(float z:{-.77f,-5.2f,-9.8f}){
    box({x,3.4f,z},{.16f,7,.21f},steel);
    for(int j:{-1,1})box({x,3.4f,z+j*.112f},{.267f,7,.039f},onyx);
   }
   for(int j=0;j<=11;j++){
     float x=-4.93f+1.76f*j;
     box({x,3.5f,0},{.059f,7,.12f},onyx);
     box({x,3.5f,.066f},{.024f,7,.031f},steel);
     box({x,3.5f,-10.13f},{.064f,7,.12f},steel);
     if(control){
      box({x,3.4f,.052f},{.92f,7,.51f},trav);
      if(j<11)for(float y:{.415f,3.34f,6.77f})box({x+.88f,y,.052f},{1.76f,1.14f,.502f},trav);
     }
   }
   for(int k=0;k<=6;k++){
     box({-4.93f,3.5f,-k*1.7f},{.071f,7,.071f},onyx);
     if(control)box({-4.96f,3.46f,-k*1.7f},{.43f,7,.94f},trav);
   }
   for(float y:{.071f,2.67f,3.25f,5.93f}){
     box({4.74f,y,0},{19.37f,.043f,.111f},onyx);
     box({-4.93f,y,-5.1f},{.08f,.043f,10.27f},onyx);
   }
   for(int i=0;i<18;i++){
     float x=start+(i+.5f)*stepX,y=(i+1)*stepY;
     box({x,y-.041f,stairZ},{.531f,.086f,1.27f},marble);
     box({x,y-.092f,stairZ},{.473f,.034f,1.21f},onyx);
     box({x-.256f,y-.064f,stairZ},{.041f,.018f,1.28f},warm);
     if(i%3==0)for(int s:{-1,1})rod({x,y,stairZ+s*.61f},{x,3.41f,stairZ+s*.61f},.011f,steel,6);
   }
   for(int s:{-1,1})rod({start,.874f,stairZ+.61f*s},{start+6.76f,3.56f,stairZ+.61f*s},.017f,onyx,9);
   box({-.48f,1.73f,-7.41f},{6.12f,3.46f,.32f},oak);
   for(int j=-4;j<=4;j++)box({-.48f+j*.71f,1.73f,-7.24f},{.011f,3.45f,.02f},onyx);
   box({-.08f,.579f,-5.48f},{4.16f,1.159f,.63f},trav);
   box({-.08f,1.17f,-5.48f},{4.37f,.049f,.76f},onyx);
   box({-.08f,.083f,-5.13f},{4.06f,.051f,.061f},warm);
   for(float x:{-3.77f,-2.04f}){
     rounded({{x,.45f,-2.58f}},O,{1.23f,.18f,.69f},.061f,petrol,2);
     rounded({{x,.673f,-2.86f}},O,{1.23f,.38f,.16f},.07f,petrol,2);
     for(int j:{-1,1})for(int k:{-1,1})rod({x+j*.51f,.4f,-2.58f+k*.28f},{x+j*.51f,0,-2.58f-k*.28f},.019f,steel);
   }
   for(float x:{-4.89f,2.17f,6.77f})
    for(float z:{-5.32f,-8.36f}){if(x==2.17f)continue;
     rod({x,3.46f,z},{x,2.41f,z},.006f,onyx,5);
     ball({x,2.39f,z},V(.161f),lamp,22,14);
    }
   plant({-1.17f,0,-3.06f},1.14f);plant({5.11f,0,-5.17f},1.73f);
 }
 void skyline(bool front){
   for(int i=-10;i<=34;i++){
     float x=i*3.6f,z=(front?1:-1)*(21.f+randf(i+54)*6);
     float h=3.2f+14.3f*randf(i+811);
     Ink in(i%2?0x304660:0x2d3853,SKYLINE);
     box({x,h*.5f,z},{3.55f,h,3.05f},in);
     for(float y=.49f;y<h-.6f;y+=.72f){
       for(int k=0;k<5;k++)if(randf(i+int(y*155),k)>.57f)
        box({x-1.43f+k*.69f,y,z+(front?-1.535f:1.535f)},{.49f,.31f,.034f},Ink(k%3?0xe3b977:0x77aaa7,SKYLINE));
     }
     if(i%3==1)rod({x,h-.2f,z},{x,h+1.26f,z},.02f,onyx);
   }
 }
};
struct Dusk{
 Frame *glass=nullptr,*floor=nullptr,*mask=nullptr;bool write=false;
 V out,in;
 V sky(V r){
  return mix(rgb(0xffceb1),rgb(0x293e80),ease(.018f,.49f,r.y))*(.94f+.06f*noise(r.x*4,r.y*17));
 }
 V surface(Pixel a,const Raster& z){
   V p=a.p,n=a.n,c=a.ink.color,r=reflect(a.ray,n);
   int m=a.ink.mat;if(write&&m>=WOOL&&m!=SKYLINE)mask->pix[a.i]=1.f;float outside=ease(-.1f,.12f,p.z);
   V fill=mix(V(.98f,.79f,.586f),V(.44f,.67f,.86f),outside);
   float nd=sat(dot(n,z.light.z));
   float soft=.45f+.33f*sat(n.y*.63f+.39f)+.33f*nd;
   float uplight=ease(0.f,.5f,-n.y);
   if(m==SKYLINE)c=mix(c,rgb(0x715777),.16f)*.87f;
   else if(m==LIGHT)c=c*1.35f;
   else if(m==FLOOR||m==PLAZA){
     float seam=min(fabsf(wrap(p.x/.96f)),fabsf(wrap(p.z/1.64f)));
     float u=noise(p.x*24,p.z*37),v=noise(p.x*2,p.z*3.6f);
     c*=.89f+.025f*v+.024f*u-.21f*pulse(seam,.003f,.003f);
     c*=m==FLOOR?V(.87,.67,.51):V(.33,.52,.69);
     if(floor){
      V refl=fromMap(*floor,z,a,.12f*u,.33f*u+.51f*v);
      c=mix(c,refl,m==FLOOR?.267f:.312f);
     }
     V d=p-(m==FLOOR?in:out);
     c*=1-.73f*expf(-sq(d.x/.44f)-sq(d.z/.195f))- .17f*expf(-sq((d.x-.16f)/.76f)-sq(d.z/.28f));
   }else if(m==WOOL||m==SKIN||m==BAG||m==HAIR){
     float rim=p4(1-a.nv);
     float lampRim=normPow(sat(dot(n,unit({-.6,1,-.41}))),3.1f);
     float cloth=nr((p-(p.z<0?in:out))*141.f);
     c*=V(.64f,.52f,.48f)+V(.49f,.47f,.45f)*(.5f+.5f*n.y)+V(.235f,.14f,.03f)*nd+V(.039f*cloth);
     c+=V(.68,.36,.13)*(lampRim*.76f+rim*.37f);
     c+=V(.47f,.59f,.73f)*sat(n.z*.49f+n.y*.52f-.03f)*.22f;
   }else if(m==METAL){
     c*=fill*(.36f+.98f*sat(n.y+.14f));
     c+=gloss(r)*.16f+V(.27f,.255f,.19f)*pulse(r.y-.51f,.11f,.051f);
   }else{
     float u=p.x+1.4f*p.z;
     c*=m==WOOD?.914f+.181f*noise(u*48,p.y*1.39f)+.047f*noise(u*177,p.y*4):.97f+.054f*nr(p*55);
     c*=fill*(soft+.25f*uplight);
     c+=V(.4f,.18f,.047f)*sq(sat(1.1f-fabsf(3.36f-p.y)*.8f));
   }
   c*=max(.13f,1-1.47f*a.ao);
   if(glass&&p.z<-.003f&&z.cam.b.p.z>0){
    V p0=z.cam.b.p;
    V at=mix(p0,p,p0.z/(p0.z-p.z));
    if(at.x>=-4.93f&&at.x<=14.44f&&at.y>0&&at.y<6.98f){
      V col=fromMap(*glass,z,a);
      float weight=.298f+.31f*sq(1+float(a.ray.z));
      float presence=fromMap(*mask,z,a).x;
      float shade=1-.12f*ease(.011f,.001f,fabsf(wrap((at.x+4.93f)/1.76f)));
      if(control)weight=.05f;
      c=mix(c*V(.93,.98,.997)*shade,col,weight+(control?0:.508f*presence));
      c+=V(.01,.04,.052)*(.64f+.36f*cosf(at.x*2.4f));
    }
   }
   return c;
 }
};
Frame shot(int w,int h,float t){
 float f=t*143,pan=ease(-.05f,1.15f,t);
 Camera c;
 V eye=mix(V(-7.56f,1.38f,7.8f),V(-2.29f,1.12f,4.72f),pan)+.39f*X*ease(92.f,134.f,f);
 V aim=mix(V(0,1.754f,-.35f),V(.42f,1.27f,-.35f),pan);
 c.look(eye,aim,64.5f-4.9f*pan);
 Pavilion hall;
 hall.person(f,true);
 hall.skyline(true);
 Dusk env;
 env.out={max(.35f,4.67f-(f/11-.5f)*.611f),0,1.38f};
 env.in={-3.592f+min(f/11+.32f,7.f)*.611f,0,stairZ};
 Sun sun={unit({-.56f,1,-.37f}),{0,1,0},10,0,0,20};
 hall.box({0,-.112f,19},{124,.218f,38},{0x677082,PLAZA});
 Frame mask(w,h);env.write=true;env.mask=&mask;
 Frame rear=expose(hall,mirror(c,Z,0),sun,w,h,env,1);
 env.write=false;
 hall.tris.resize(hall.tris.size()-12);
 hall.person(f,false);hall.skyline(false);hall.slab();
 Frame floor=expose(hall,mirror(c,Y,0),sun,w,h,env,1);
 env.floor=&floor;env.glass=&rear;
 hall.box({0,-.112f,19},{124,.218f,38},{0x647085,PLAZA});
 hall.box({4.76f,-.056f,-5.4f},{19.39f,.112f,10.8f},{0xd0bf9a,FLOOR});
 hall.box({0,-.162f,-43},{202,.228f,86},{0x657287,PLAZA});
 return finish(expose(hall,c,sun,w,h,env,2,.0005f),.22f,.18f,.009f,.795f);
}
}
