#pragma once
namespace ballroom{
enum{INLAY=70,PEARL,FEATHER,VELVET,PIPE,EBONY,GLINT};
const Ink ebony(0x231732,WOOD),ivoryKey(0xffd795,PLAIN),coral(0xd73535),trim(0xd48c35,GILT),plush(0x690e48,VELVET);
float modeA(float f){return 1.38f*pulse(13,31,83,114,f)*sinf((f-14)*.142f);}
float modeB(float f){return 1.08f*pulse(24,41,90,117,f)*sinf((f-30)*.168f);}
float height(float x,float z,float f){
 if(control)return 0;
 float falloff=ease(9.5f,6.35f,abs(x))*ease(8.2f,5.25f,abs(z));
 float a=modeA(f)*sinf(1.054f*x)*cosf(.731f*z);
 float b=modeB(f)*cosf(.684f*x)*sinf(1.32f*z);
 float trough=pulse(76,93,100,127,f)*(.31f-1.28f*cosf(x*.93f))*(.72f+.28f*cosf(z*1.5f));
 return (a+b+trough)*falloff;
}
V world(V p,float f){p.y+=height(p.x,p.z,f);return p;}
V normal(V p,float f){
 auto H=[&](V d){return height(p.x+d.x,p.z+d.z,f);};
 return unit({H(-X*.02f)-H(X*.02f),.04f,H(-Z*.02f)-H(Z*.02f)});
}
V glide(int side,float f){
 float turn=-.89f+1.49f*ease(-21,49,f)-.83f*ease(54,100,f)+.23f*ease(99,126,f);
 float radius=kf(f,{{0,1.99f},{22,1.72f},{45,2.69f},{69,2.11f},{93,3.27f},{126,1.104f}});
 float z=1.08f*sinf(.051f*f-.52f)*ease(121,75,f)+.68f*ease(90,128,f);
 return V(cosf(turn)*radius*side,0,z+sinf(turn)*side*radius*.77f);
}
struct Palace:Light{
 float f; V pos[2];
 Palace(float g):f(g){
  for(int i=0;i<2;i++)pos[i]=glide(2*i-1,f);
  key={1.14f,.88f,.65f};skyfill={.31f,.36f,.57f};bounce={.44f,.21f,.133f};rim={.74f,.48f,.29f};
  ambient=.67f;occlusion=1.08f;
  horizon=rgb(0xffab61);zenith=rgb(0x22183e);mist0=7;mist1=36;haze=.42f;atmos=rgb(0x77375e);
 }
 V wood(V p)const{
  float x=p.x,z=p.z;
  float u=(x+z)*1.73f,v=(x-z)*1.73f;
  int i=floorf(u),j=floorf(v);
  int k=((i-j)%8+8)%8;
  float a,b;
  if(k<4){a=fract(v);b=(k+fract(u))*.25f;i-=k;}
  else{a=fract(u);b=(7-k+fract(v))*.25f;j-=7-k;}
  float r=sqrtf(sq(x)+sq(z)),phi=atan2f(x,z);
  V c=mix(rgb(0x652926),rgb(0xe99345),.14f+.53f*randf(i,j)+.19f*(k<4));
  float grain=noise(a*4+i,b*1.9f+j);
  c*=.96f+.07f*grain+.051f*sinf(49*a+3.52f*grain)+.05f*noise(23*a,4*b);
  float seam=min(min(a,1-a),min(b,1-b)*4);
  c*=.67f+.33f*ease(.01f,.04f,seam);
  c+=V(.093f,.05f,.015f)*bell((seam-.054f)*71);
  float wreath=abs(r-4.41f);
  if(wreath<.46f){
   V dark=rgb(0x2b172e);
   c=dark;
   float diamond=abs(fract(phi*32/pi)-.5f)*.54f+wreath;
   if(diamond<.271f)c=mix(rgb(0xef8a28),rgb(0xffce64),sat(diamond*4));
   if(diamond<.102f)c=rgb(0x591b27);
   if(abs(wreath-.38f)<.033f||abs(wreath-.31f)<.013f)c=rgb(0xffdb7b);
  }
  if(r<2.35f){
   float spokes=abs(fract(phi*12/pi)-.5f)*2;
   if(r<2.13f-.97f*spokes)c=mix(rgb(0x572432),rgb(0xffbd4f),spokes<.5f?.53f:.89f);
   if(r<.74f||abs(r-2.24f)<.077f)c=rgb(0x532036);
   if(abs(r-.716f)<.021f||abs(r-.657f)<.019f||abs(r-2.24f)<.019f)c=rgb(0xffcb6c);
  }
  return c;
 }
 V surface(Pixel a,const Raster&r)const{
  V p=a.p,n=a.n,env=reflect(a.ray,n);
  if(a.ink.mat==INLAY){
    float radius=sqrtf(p.x*p.x+p.z*p.z);
    float proximity=min(len2((p-pos[0])*V(1,0,1)),len2((p-pos[1])*V(1,0,1)));
    float lamp=.83f*bell(radius*.172f)+.18f;
    float local=.47f*bell(proximity*.68f);
    float trough=.83f+.22f*sat(.55f*p.y+.36f);
    V diffuse=V(.19f,.13f,.21f)*(.78f+.36f*sat(n.y))+
              key*((.11f+sat(a.nd)*.84f*a.l)*lamp+local);
    V c=wood(p)*root(diffuse)*trough*(1-a.ao*.85f);
    float trace=env.x*9+env.z*4;
    float shine=(.21f+.79f*sq(cosf(trace)))*ease(-.15f,.13f,env.y)*ease(.51f,.17f,env.y)*sat(-env.z);
    c+=V(1.24f,.68f,.23f)*shine*(.33f+.56f*p4(1-a.nv));
    c+=V(1,.7f,.36f)*p16(sat(dot(env,r.light.z)))*a.l*.57f;
    c+=V(.32f,.16f,.34f)*p4(1-a.nv);
    c*=1-.39f*bell(proximity*4);
    return fog(c,a.d);
  }
  if(a.ink.mat==PIPE){
    float shade=.5f+.5f*cosf(env.x*13.6f+.3f*env.y);
    float window=bell((env.x-.29f)*16)+.75f*bell((env.x+.81f)*15);
    V reflection=V(.29f,.15f,.29f)+V(.94f,.53f,.23f)*(shade*.47f+window*1.42f);
    reflection+=V(1.13f,.81f,.44f)*p8(sat(n.x*.84f+n.z*.53f));
    return fog(a.ink.color*reflection*(.74f+.51f*a.l)*(1-a.ao),a.d);
  }
  if(a.ink.mat==VELVET){
    V c=a.ink.color*(.54f+.27f*n.z+.3f*a.l);
    c+=V(.446f,.157f,.216f)*sq(1-a.nv);
    return fog(c*(1-.54f*a.ao),a.d);
  }
  V c=paint(a,r);
  if(a.ink.mat==PEARL||a.ink.mat==FEATHER||a.ink.mat==EBONY){
    float hi=sat(dot(env,unit(V(-.6f,.63f,.62f))));
    float flank=sat(dot(n,unit(V(.41f,.23f,.79f))));
    c+=V(.22f,.32f,.39f)*p4(flank)*(a.ink.mat==EBONY?.71f:.34f);
    c+=V(.21f,.14f,.07f)*p8(hi);
    c+=a.ink.color*(.153f+.15f*sat(n.z));
    c+=V(.56f,.37f,.16f)*p4(1-a.nv);
    if(a.ink.mat==EBONY)c+=V(.05f,.062f,.12f)*(.6f+n.y*.38f);
  }
  if(a.ink.mat==GLINT)c=V(1.73f,1.51f,1.26f);
  return fog(c,a.d);
 }
};
void organ(Loom&s,float f){
 s.box({0,6,-8.97f},{26,18,.6f},0x1b1124);
 for(int k:{-1,1}){
  for(int j=0;j<8;j++){
   V p{k*8.9f,0,8.45f-2.15f*j};
   s.tube(p,p+Y*10,.42f,.31f,ebony,16);
   for(int m=0;m<11;m++){
    V r=xz(m*tau/11);s.tube(p+r*.38f,p+Y*8+r*.302f,.053f,.039f,trim,6);
   }
   for(float y:{.27f,.38f,1.86f,6.85f,7.03f})s.torus(p+Y*y,X,Z,.443f,.076f,trim,24,6);
  }
  s.mesh(93,26,[&](float a,float b){
    float y=10*b;
    return V(k*(9.55f+.34f*cosf(a*29*pi)+.12f*sinf(y*1.6f+a*13)),y,19*a-9);
  },plush);
 }
 for(int n=-16;n<=16;n++){
  float x=n*.491f;
  float length=3.43f+2.91f*sq(cosf(n*.224f))+.49f*fabsf(sinf(n*.35f));
  float z=-8.08f+.57f*sq(cosf(n*.224f));
  V p{x,1.18f,z};float radius=.233f;
  auto tube=Ink(n%3?0xffd080:0xf6be67,PIPE);
  s.tube(p,p+Y*length,radius,radius,tube,24);
  s.tube(p-Y*.59f,p,.091f,radius,tube,20);
  for(float y:{.021f,.93f,length-.21f,length-.06f})s.torus(p+Y*y,X,Z,.232f,.023f,trim,25,5);
  float voice=ease(.10f,1.f,abs(n%2?modeA(f):modeB(f)));
  float open=.094f+.56f*voice;
  s.box(p+V(0,.384f,.205f),{.352f,.796f,.047f},ebony);
  s.box(p+V(0,.068f+open*.5f,.236f),{.267f,open,.018f},{V(1.7f,.95f,.29f)*(.17f+voice),LUME});
  s.slab({p},{0,.169f+open,.246f},{.34f,.19f,.07f},.033f,gold);
 }
 for(int i=-4;i<=4;i++){
   V p{i*1.96f,0,-6.58f};
   s.box(p+Y*.67f,{1.94f,1.34f,.54f},ebony);
   for(float h:{.19f,1.11f,1.26f})s.box(p+Y*h,{1.97f,.064f,.66f},trim);
   for(int k=-4;k<=4;k++){
     s.slab({p},{k*.211f,.921f,.46f},{.194f,.136f,.53f},.011f,ivoryKey);
     if((k+4)%7!=2&&(k+4)%7!=6)s.box(p+V(.211f*k+.089f,1.02f,.395f),{.099f,.12f,.26f},ebony);
   }
 }
 for(int i:{-1,1})for(int j=0;j<3;j++){
   V p{i*(3.83f+j*1.71f),3.22f,-5.3f+j*2.32f};
   s.tube(p-Y*5.6f,p,.133f,.049f,trim,13);
   for(int k=-2;k<=2;k++){
    V tip=p+V(.291f*k,.552f-.162f*abs(k),.19f*cosf(k*2));
    s.wire(p-Y*.56f,p+X*(.43f*k)-Y*.11f,tip,.031f,gold);
    s.tube(tip,tip+Y*.31f,.049f,.048f,ivoryKey);
    s.ball(tip+Y*.402f,{.057f,.127f,.055f},{V(2.43f,1.57f,.61f),LUME});
   }
 }
}
void runners(Loom&s,Basis b,Basis body,float f){
 for(float h:{-.173f,.173f}){
  auto blade=[&](float u){float x=mix(-.466f,.538f,u);return world(b.at(x,0,h),f)+Y*(.036f+.115f*p8(2*u-1));};
  s.sweep(blade,[](float){return .033f;},gold,19,6);
  for(float u:{.25f,.71f}){
    V p=blade(u);V q=body.at(mix(-.466f,.538f,u),-.153f,h);s.tube(p,q,.053f,.081f,trim);
  }
 }
}
void swan(Loom&s,float sign,float f){
 bool white=sign<0;Ink porcelain(white?0xffeddb:0x162d4a,white?PEARL:EBONY);
 Ink plume(white?0xfff1dc:0x11283f,white?FEATHER:EBONY);
 V p=glide(sign,f);
 float finish=ease(99,126,f),quiver=(1-finish)*sinf(.147f*f+sign*.7f);
 float yaw=(sign>0?pi:0)+(-.43f*sinf(.058f*f-.74f)+.28f*sign)*(1-finish);
 Basis flat=Basis{p}.yaw(yaw);

 V n=normal(p,f);
 V up=unit(mix(Y,n,.73f)),side=unit(cross(flat.x,up));
 Basis b={world(p,f)+Y*(.518f+.025f*quiver),unit(cross(up,side)),up,side};
 float extra=0;
 for(int j=0;j<=10;j++)for(int k=-1;k<=1;k++){
  float x=mix(-.708f,.667f,j*.1f),z=k*.251f;
  V pt=b.at(x,-.37f*sqrtf(max(0.f,1-sq(x/.774f)-sq(z/.471f))),z);
  extra=max(extra,height(pt.x,pt.z,f)+.076f-pt.y);
 }
 b.p.y+=extra;
 runners(s,flat,b,f);
 // Sculpted breast, keel and lifted tail.
 s.mesh(36,29,[&](float u,float v){
   float a=u*tau,x=-.922f+1.66f*v;
   float width=.497f*sqrtf(max(0.f,1-sq(2*v-1)))*(.69f+.52f*v);
   float tail=.34f*p4(1-v);
   return b.at(x,tail+width*.806f*sinf(a),width*cosf(a));
 },porcelain,true);
 float open=pulse(14,35,80,117,f)*(.79f+.21f*quiver)+.059f;
 float beat=.32f+.27f*quiver;
 for(int k:{-1,1}){
   for(int j=0;j<10;j++){
    float q=j/9.f;
    V a=b.at(.29f-.51f*q,.042f+.038f*q,k*(.245f+.078f*q));
    V tip=b.at(-1.27f+.81f*q+.089f*open,.29f+.22f*q+open*(.37f+beat+.32f*(1-q)),k*(.225f+.31f*q+open*(1.06f-.26f*q)));
    V ctl=b.at(-.58f+.71f*q,.48f+.17f*q+open*.34f,k*(.57f+.36f*open));
    V span=unit(b.x*.93f+b.z*(k*.42f)+b.y*.42f);
    V norm=unit(cross(tip-a,span));
    s.mesh(8,11,[&](float x,float v){
      float w=.086f*sinf(pi*powf(v,.77f));
      return bz(a,ctl,tip,v)+span*(w*cosf(tau*x))+norm*(w*.61f*sinf(tau*x));
    },plume*(.89f+.12f*q),true);
    if(j%3==0)s.wire(a+norm*.007f,ctl+norm*.116f,tip,.009f,white?gold:Ink(0x2296af),11,5);
   }
   for(int j=0;j<6;j++){
    float q=j/5.f;
    V a=b.at(.34f-.17f*q,.134f,k*.28f);
    V tip=b.at(-.76f+.49f*q,.39f+.19f*q+open*.33f,k*(.367f+open*.61f));
    s.sweep([&](float v){return bz(a,b.at(-.23f+.43f*q,.39f,k*(.69f+.34f*open)),tip,v);},[](float v){return .127f*sinf(pi*v);},plume*(.88f+.095f*q),13,8,b.z,.39f);
   }
 }
 float bow=pulse(118,133,134,142,f);
 V shoulder=b.at(.386f,.041f,0);
 // The two beak tips share a target for the closing bow.
 V meet={0,1.97f-.27f*bow,.68f};
 V face=unit(mix(b.x+Y*(.21f*quiver),flat.x-Y*(.21f+.42f*bow),finish));
 V head=mix(b.at(.89f+.11f*quiver,1.56f+.17f*quiver,.03f*sign),meet-face*.474f,finish);
 head.x=sign*max(sign*head.x,.474f*abs(face.x)+.038f*(1-finish));
 V elbow=shoulder+b.x*(.69f+.31f*finish)+Y*.52f;

 // Mirror a pair of cubic arcs for the closing bow, keeping the derivative through the crest.
 auto neck=[&](float u){
  V start=shoulder;
  V middle=mix((shoulder+head)*.5f-b.x*.107f+Y*.38f,meet-b.x*.961f+Y*(.037f+.2f*bow),finish);
  V direction=-b.x*(.096f+.13f*finish)+Y*(.319f+.11f*finish);
  V reach=mix(head-b.x*.38f+Y*.264f,head-b.x*.28f+Y*(.614f+.13f*bow),finish);
  return u<.61f?bz(start,elbow,middle-direction,middle,u/.61f):
      bz(middle,middle+direction*.64f,reach,head,(u-.61f)/.39f);
 };
 s.sweep(neck,[](float u){return .107f+.152f*p4(1-u)+.033f*p8(u)+.031f*p4(2*u-1);},porcelain,36,18,b.z);
 float collar=.36f;
 Basis band=on(neck(collar),neck(collar+.01f)-neck(collar-.01f),b.z);
 for(float y:{-.057f,0.f,.062f})s.torus(band.at(0,y,0),band.x,band.z,.142f-.157f*y,.017f,gold,28,6);
 for(int j=0;j<13;j++)s.ball(band.at(xz(j*tau/13)*.159f),.031f,white?coral:gold,8,5);
 V z=unit(cross(face,Y));
 Basis h{head,face,cross(z,face),z};
 s.oval(h,O,{.246f,.211f,.197f},porcelain,30,19);
 s.mesh(18,16,[&](float a,float u){
   float q=a*tau;
   return h.at(.122f+.352f*u,-.032f-.023f*sinf(pi*u)+.093f*(1-.68f*u)*sinf(q),.132f*sqrtf(max(.001f,1-u*u))*cosf(q));
 },[&](float,float v){return v<.17f||v>.934f?Ink(black):Ink(white?0xff6d1b:0xdc333e,SKIN);},true);
 for(int k:{-1,1}){
   s.wire(h.at(.193f,-.055f,.117f*k),h.at(.369f,-.093f,.093f*k),h.at(.468f,-.033f,0),.008f,Ink(black),10,6);
   s.oval(h,{.273f,.003f,.081f*k},{.029f,.012f,.021f},black,9,5);
   float blink=1-.93f*max(bell((f-28-sign*4)*.63f),bell((f-132-sign*2)*.55f));
   V eye=h.at(.117f,.048f,.168f*k);
   s.oval(eye,h.x*.061f,h.y*.057f*blink,h.z*.023f,gold,13,7);
   s.oval(eye+h.z*(k*.013f),h.x*.047f,h.y*.047f*blink,h.z*.026f,0x141327,16,10);
   s.ball(eye+h.z*(.036f*k)+h.y*.018f*blink,.012f*blink,{ivory,GLINT});
 }
 if(white){
  s.torus(h.at(0,.195f,0),h.x,h.z,.102f,.022f,gold,22);
  for(int j=0;j<6;j++){
   V p=h.at(xz(tau*j/6)*.104f+Y*.194f);
   s.tube(p,p+h.y*.113f,.039f,.009f,gold,8);
   s.ball(p+h.y*.115f,.024f,coral);
  }
 }else{
  for(int k:{-1,1}){
   Basis q=band.shift({0,-.019f,.154f*k});
   for(int j:{-1,1})s.tube(q.p,q.at(j*.177f,0,.032f*k),.041f,.099f,coral,10);
   s.ball(q.at(0,0,.04f*k),.051f,trim);
  }
 }
}
Frame render(int w,int h,float f){
 Loom s;organ(s,f);
 s.mesh(156,133,[&](float u,float v){return world({20*u-10,0,19.2f*v-8.8f},f);},Ink(0xc87d34,INLAY));
 for(float side:{-1.f,1.f})swan(s,side,f);
 float out=ease(1,54,f),close=ease(80,134,f);
 V eye={-2.74f+5.83f*out-3.09f*close,3.22f+2.63f*out-4.12f*close,7.46f+2.6f*out-3.8f*close};
 V aim={0,.99f+.13f*sinf(f*.074f)-.06f*out+.43f*close+.34f*pulse(86,96,102,108,f),-.09f+close*.71f};
 Camera cam;cam.look(eye,aim,57.5f+4*out-8*close,.059f*sinf(f*.066f)*pulse(8,28,90,132,f));
 Sun sun={unit(V(-.37f,1,-.39f)),{0,1.56f,0},17.1f,1536,.011f};
 Print q(w,h);Palace light(f);
 q.expose(s,cam,sun,light);q.soften(len(aim-eye),8.7f+7*close,1.27f,10.2f);
 return q.finish(.49f,.33f,.009f,1.04f);
}
}
