#pragma once
namespace attic{
enum {COPPER=80,CHINA,PLANK,BRAID,FROST,CRYSTAL,LIGHT,STOVE,WITHY};
const Ink red(0xe82c19,CHINA),fire(V(2.5f,.67f,.17f),LUME),iron(0x182633,STOVE),tin(0xcacebf,IRON),oak(0x69462c,PLANK),copper(0xf66522,COPPER),frost(0xb5f0fa,FROST),ice(0x6dbfda,CRYSTAL);
constexpr V base={-1.74f,0,0},mouth={-.376f,1.73f,0},hamper={1.62f,0,0};
constexpr float release=94;
float steam(float f){return pulse(-14,20,release,release+9,f);}
struct Kitchen:Light{
 float f;
 Kitchen(float frame):f(frame){
  ambient=.73f;skyfill={.31f,.49f,.72f};bounce={.39f,.13f,.09f};key={.53f,.67f,.81f};rim={.53f,.76f,.86f};
  horizon=rgb(0xddeeff);zenith=rgb(0x4971b2);atmos=rgb(0x1d426e);mist0=7;mist1=22;haze=.43f;occlusion=1.25f;
 }
 V surface(Pixel a,const Raster&r)const{
  V p=a.p,n=a.n,v=reflect(a.ray,n);V d=p-base;
  a.ao*=ease(28,72,min({a.x,a.y,r.w-1-a.x,r.h-1-a.y}));
  float firelight=1/(.31f+1.96f*len2(d-Y*.26f));
  float fresnel=p4(1-a.nv);
  float nx=p.x+.671f*p.z;
  V hot=V(1.07f,.32f,.039f)*firelight*(.95f+.046f*sinf(f*.487f));
  float panes=ease(-.12f,.04f,v.x)*ease(.79f,.6f,v.x)*ease(.05f,.16f,v.y)*ease(.83f,.64f,v.y)*sat(v.z+.27f);
  panes*=.43f+.57f*ease(.014f,.03f,min(abs(v.x-.34f),abs(v.y-.4f)));
  if(a.ink.mat==STOVE){
   a.ink.color*=1+.22f*noise(nx*72,p.y*84);
   return paint(a,r)+hot*(.14f+.09f*v.y)+V(.67f,.98f,1)*panes*.37f;
  }
  if(a.ink.mat==LUME)return a.ink.color;
  if(a.ink.mat==LIGHT){
    float g=.52f*noise(p.x*3,p.y*3)+.23f*noise(p.x*9,p.y*9)+.15f*noise(p.x*36,p.y*31);
    V c=mix(rgb(0x5299cf),V(1.23f,1.56f,1.76f),.53f+g*.41f);
    return c;
  }
  if(a.ink.mat==COPPER||a.ink.mat==CHINA){
    bool copper=a.ink.mat==COPPER;
    float angle=atan2f(d.z,d.x);
    float grain=noise(angle*56,p.y*120);
    float sheen=.21f*bell((v.y+.13f)*15)+.32f*bell((v.y-.27f)*11)+.53f*bell((v.y+.78f)*22);
    float burn=powf(sat(dot(v,unit({-.62f,.39f,.7f}))),148.f);
    float beam=bell((v.x+.72f)*14)*ease(.17f,.82f,v.y);
    V colour=a.ink.color;
    if(!copper&&p.y>.712f&&p.y<1.213f){
      float k=abs(fract(18*angle/tau)-.5f),j=abs(p.y-.946f);
      if((k+j*1.93f<.34f&&k+j*1.93f>.22f)||j>.223f)colour=rgb(0xffb547);
      if(k+j*1.93f<.13f)colour=rgb(0xffefcc);
    }
    V refl=V(.46f,.45f,.62f)*(.72f+.51f*v.y)+V(1.19f,.72f,.54f)*sheen;
    V c=colour*(refl*(copper?.92f:.29f)+V(.19f+.33f*sat(a.nd)*a.l+.23f*a.nv))*(1+grain*(copper?.072f:.021f));
    c+=V(.67f,.92f,1.12f)*(.89f*panes+beam*.72f+.56f*fresnel)+hot*(copper?.64f:.21f);
    c+=V(1.46f,1.43f,1.38f)*burn;
    c+=key*p16(sat(dot(v,r.light.z)))*a.l;
    return c*(1-.82f*a.ao);
  }
  if(a.ink.mat==PLANK){
    float h=p.z+p.y;
    float m=noise(nx*.91f,h*8);
    float g=sin(106*h+8*m+1.71f*noise(nx*4,h*11));
    a.ink.color*=.98f+.14f*m+.043f*g+.043f*noise(nx*46,h*72);
  }
  if(a.ink.mat==WITHY)a.ink.color*=1+.083f*noise(nx*67,p.y*102);
  if(a.ink.mat==BRAID){
    float v=sinf(190*p.x)*sinf(146*p.y+127*p.z);
    a.ink.color*=1+.12f*v+.05f*noise(nx*71,p.z*99);
  }
  V c=paint(a,r)+hot*(.216f+.37f*sat(n.y));
  if(a.ink.mat==PLANK&&abs(p.y)<.05f){
    float occl=1-.42f*(bell(len2(d)*.9f)+bell(len2(p-hamper)*.49f));
    c*=occl;
  }
  return fog(c,a.d);
 }
};
void room(Loom&s){
 for(int j=-11;j<=8;j++)for(int m=-2;m<=2;m++)s.box({m*3.25f,-.093f,j*.467f},{3.249f,.18f,.461f},Ink(0x866047,PLANK)*(.77f+.21f*randf(42,j)));
 // The daylit roof has a fixed incline, also used to put a second sound source above it.
 Basis roof=Basis{{0,4.11f,0}}.roll(.161f);
 for(int j=-8;j<=6;j++)s.box(roof,{0,.105f,j*.61f},{14,.21f,.598f},Ink(0x345064,PLANK)*(.83f+.17f*randf(11,j)));
 for(float z:{-4.6f,-2.83f,-1.06f,.956f,2.87f})s.box(roof,{0,-.127f,z},{16,.263f,.205f},oak);
 for(int k:{-1,1}){
  s.box({k*6.87f,1.53f,0},{.32f,7.83f,12.1f},0x19304b);
  for(int n=-4;n<=2;n++){
   s.box({k*6.67f,1.55f,n*1.127f},{.169f,8,.132f},oak);
   s.box({k*6.55f,1.55f,n*1.127f},{.07f,8,.072f},iron);
  }
 }
 for(int j=-18;j<=18;j++)s.box({.43f*j,1.7f,-4.44f},{.421f,6.7f,.2f},Ink(0x223b50,PLANK)*(.83f+.17f*randf(2,j)));
 for(int j=-3;j<=3;j++){
  V p{2.19f*j,0,-4.186f};s.box(p,{.245f,10,.21f},oak);
  s.beam(p+Y*2.1f,p+Y*4.15f+X*1.28f,.15f,.18f,oak);
 }
 Basis win{{-3.49f,1.91f,-3.75f}};
 s.box(win,O,{2.83f,3.22f,.12f},{ivory,LIGHT});
 for(int j=-2;j<=2;j++)s.box(win,{.7f*j,0,.095f},{.082f,3.28f,.106f},oak);
 for(int j=-2;j<=2;j++)s.box(win,{0,.8f*j,.095f},{2.84f,.111f,.106f},oak);
 for(int j:{-1,1})s.box(win,{1.62f*j,-.23f,.17f},{.36f,3.82f,.178f},iron);
 // Shelves of folded linen behind the basket.
 for(int j=0;j<3;j++){
  float y=.12f+.85f*j;
  s.slab({{3.36f,y,-3.31f}},O,{3.66f,.13f,.92f},.021f,oak);
  for(int m=0;m<3;m++)for(int k=0;k<3;k++){
   Basis b=Basis{{2.21f+1.166f*m,y+.197f+.188f*k,-3.29f}}.yaw(signedf(m*5+j,k)*.108f);
   unsigned palette[]={0x6ea4ba,0xf0cf9a,0x226278,0x853632};
   s.slab(b,O,{1.084f,.201f,.83f},.085f,{palette[(m+j+k)%4],BRAID});
   s.box(b,{.24f,0,.418f},{.13f,.131f,.024f},0xffdeb1);
  }
 }
}
void burner(Loom&s,float f){
 Basis b{base};
 s.turn(b,{{-.02f,.91f},{.032f,1.02f},{.097f,1.02f},{.134f,.95f},{.169f,.66f},{.23f,.64f}},iron,44);
 for(float y:{.049f,.108f,.166f})s.torus(base+Y*y,X,Z,y>.14f?.68f:1.f,.019f,copper,58,6);
 s.tube(base+Y*.208f,base+Y*.251f,.598f,.57f,fire,44);
 for(int i=0;i<38;i++){
   V p=base+xz(i*tau/38)*.563f+Y*.23f;
   s.tube(p,p+Y*(.237f+.057f*sinf(i*4.1f+f*.77f))+xz(i*tau/38)*.082f,.055f,.009f,Ink(V(1.81f,1.03f,.23f),LUME),7);
 }
 for(int i=0;i<6;i++){
   Basis q=b.yaw(i*tau/6);
   s.slab(q,{.75f,.265f,0},{.17f,.28f,.097f},.018f,iron);
 }
 s.turn(b,{{.36f,.59f},{.404f,.746f},{.49f,.846f},{.605f,.914f},{.7f,.927f},{.98f,.899f},{1.179f,.82f},{1.315f,.685f},{1.408f,.532f},{1.42f,.416f}},red,72);
 for(V h: {V(.471f,.838f),V(.53f,.876f),V(.688f,.927f),V(1.21f,.799f),V(1.386f,.584f)})s.torus(base+Y*h.x,X,Z,h.y,.018f,copper,74,7);
 s.tube(b.at(0,1.376f),b.at(0,1.445f),.517f,.512f,iron,46);
 // Hinged arch and figured ebonite grip.
 for(int i:{-1,1}){
   s.slab(b,{.715f*i,1.28f,0},{.23f,.17f,.22f},.052f,copper);
   s.tube(b.at(i*.72f,1.341f,-.154f),b.at(i*.72f,1.341f,.154f),.123f,.124f,gold,24);
   s.ball(b.at(i*.72f,1.341f,.158f),.073f,iron);
 }
 auto handle=[&](float u){
   float a=pi*u;
   return b.at(.721f*super(cosf(a),.72f),1.355f+1.04f*super(sinf(a),.74f),-.08f*sinf(a));
 };
 s.sweep(handle,[](float){return .062f;},copper,44,12);
 s.sweep([&](float u){return handle(.31f+.38f*u);},[](float u){return .109f+.016f*cosf(13*pi*u);},iron,55,14);
 for(float u:{.309f,.69f})s.ball(handle(u),.108f,copper,18,9);
 // The spout is an open sweep with a brass rolled lip.
 auto spur=[&](float u){return bz(b.at(.637f,.718f),b.at(1.272f,.79f),b.at(.99f,1.52f),mouth,u);};
 s.sweep(spur,[](float u){return .279f-.225f*u+.078f*p4(u);},copper,34,23);
 V tipDir=unit(mouth-spur(.997f)),axis=unit(cross(Z,tipDir));
 s.torus(mouth,axis,Z,.13f,.025f,gold,25);
 s.tube(mouth-tipDir*.006f,mouth,.119f,.119f,0x0c121e,24);
 float pressure=steam(f);
 float jump=max(0.f,1-sq((f-release-6)/7))*.508f+max(0.f,1-sq((f-release-17)/4))*.163f+max(0.f,1-sq((f-release-23.5f)/2.5f))*.053f;
 float wobble=pressure*.024f*sinf(f*1.19f);
 Basis lid=b.shift({.16f*jump,1.442f+jump+abs(wobble)*.51f,.026f*jump}).roll(wobble+jump*.43f*cosf(f*.48f));
 s.turn(lid,{{0,.56f},{.037f,.567f},{.085f,.503f},{.144f,.349f},{.169f,.057f}},copper,49);
 s.torus(lid.p,lid.x,lid.z,.54f,.029f,gold,51,7);
 s.turn(lid,{{.152f,.108f},{.21f,.076f},{.262f,.141f},{.309f,.137f},{.344f,.068f},{.351f,.001f}},iron,29);
}
void laundry(Loom&s,float f){
 float impact=pulse(107,114,117,138,f)*.039f*sinf(f*.72f);
 Basis b{hamper};b=b.roll(impact);
 auto wicker=[&](float a,float h,float r){
   float wide=.95f+.36f*h-.081f*p4(h)+r;
   return b.at(cosf(a)*wide,h,sinf(a)*wide*.76f);
 };
 s.mesh(66,7,[&](float u,float v){return wicker(tau*u,.947f*v,-.061f);},Ink(0x724028,WITHY),true);
 for(int j=0;j<54;j++){
  float u=j*tau/54;
  s.rod(wicker(u,0,0),wicker(u,.98f,.018f),.039f,{0xb56d35,WITHY},6);
 }
 for(int j=0;j<16;j++){
  float h=.04f+j*.058f;
  s.sweep([&](float t){return wicker(t*tau,h,.033f*cosf(t*tau*27+j*pi));},
    [](float){return .033f;},Ink(j%3?0xdf9a4b:0xcc7736,WITHY)*(.87f+.18f*randf(j)),162,6);
 }
 for(int k=0;k<2;k++){
   s.sweep([&](float u){return wicker(u*tau,.956f+.037f*sinf(u*tau*39+k*pi),.026f*cosf(u*tau*39+k*pi));},[](float){return .045f;},{0xeeb665,WITHY},223,7);
 }
 for(float k:{-1.f,1.f})s.wire(b.at(k*1.13f,.9f,-.33f),b.at(k*1.41f,1.42f,-.25f),b.at(k*1.41f,1.42f,.25f),b.at(k*1.13f,.9f,.33f),.057f,oak,20,9);
 s.oval(b,{0,.755f,0},{1.11f,.18f,.829f},{0xffecce,BRAID},33,12);
 s.mesh(64,26,[&](float u,float v){
  float t=.97f+u*.95f;
  float wave=cosf(19*u+2*v)*.043f+.023f*sinf(27*u-4*v);
  V p=wicker(t,.96f+wave+.095f*sinf(pi*v),.014f+wave);
  return p+xz(t)*(.134f*tanhf((v-.5f)*7))-Y*(sq(max(0.f,(v-.59f)/.41f))*(.51f+.052f*sinf(u*8)));
 },[](float u,float v){return Ink((int(u*16)%8==1||int(v*26)==23||int(v*26)==21)?0xb32b31:0xffedd3,BRAID);});
}
// The pressure nodes are confocal hyperboloids. One focus is the mouth,
// the other its image in the ceiling. Both use the same roof frame as room().
struct Node{
 V along=xy(.161f),n=xy(.161f+pi*.5f),mid;
 float d,a,b;
 Node(int level){
   d=dot(V(0,4.11f,0)-mouth,n);
   mid=mouth+n*d;
   a=.72f+level*.68f;b=sqrtf(d*d-a*a);
 }
 V at(float q,float z)const{
   return mid+along*q+Z*z-n*(a*sqrtf(1+(q*q+z*z)/(b*b)));
 }
};
void shards(Loom&s,float f){
 for(int level:{0,1}){
  Node node(level);
  for(int j=0;j<15;j++)for(int k:{-1,1}){
    int id=j*4+level*2+(k+1)/2;
    float a=-.12f+j*.243f,b=a+.245f,depth=level?.394f:.596f;
    float onset=14.4f+(1-level)*5+j*2.68f+randf(id)*3;
    float growth=ease(onset,onset+15,f);
    if(growth<.005f)continue;
    // Fracture advances across the two rails in opposite directions. Slow
    // the turn on cells carrying a sixfold spray until their silhouette clears.
    bool flower=k>0&&j%4==(level?2:0);
    float lag=(level?.27f*j:4.91f+.321f*(14-j))+1.87f*randf(id)+(k>0?1.37f:0);
    float age=max(0.f,f-release-lag);
    float h=(a+b)*.5f;
    V origin=node.at(h,depth*k*.51f);
    V landing=hamper+V(.61f*signedf(id,34),1.19f+.154f*signedf(id,367),.226f*signedf(id,194));
    float fall=sqrtf(max(.06f,origin.y-landing.y)/.0071f);
    float time=step(0,fall,age);
    float spin=signedf(id,15)*(flower?.78f:2.67f);
    float leap=4*time*(1-time);
    float outward=(j-7)*.038f;
    V pos=mix(origin,landing,time*(.55f+.45f*time));
    pos.x+=leap*(outward+.113f*signedf(id,69));
    if(flower)pos.z+=leap*.41f;
    pos.y=mix(origin.y,landing.y,sq(time))+.074f*leap+.164f*max(0.f,1-sq((age-fall-3)/3));
    pos.z+=leap*signedf(id,426)*.337f;
    Basis rot=Basis{pos}.pitch(time*spin).roll(time*(flower?.978f:2.53f)*signedf(id,26)).yaw(time*spin*.73f);
    auto place=[&](V p){return rot.at(p-origin);};
    if(control){
      // Frost follows the existing timber joints.
      float rise=ease(12,84,f);
      V p=V(0,4.11f)+node.along*(a-1.32f)-node.n*.272f+Z*(k*.995f+.07f*level);
      s.tube(p,p+node.along*(.266f*rise),.031f,.044f,frost,7);
      s.tube(p,p-Y*(.313f*rise*randf(id)),.043f,.001f,ice,6);
      continue;
    }
    float ridge=.32f+.68f*sq(cosf(h*2.31f));
    // A tilted, faceted slab. The perforations propagate from the leading lip.
    auto patch=[&](float u,float v,float sign){
      float q=mix(a,b,u),z=depth*k*v*growth;
      float thick=(.029f+.036f*ridge+.026f*sinf(q*18+v*4))*growth;
      return place(node.at(q,z)+Y*(sign*thick+.043f*sinf(6*q+3*v)*growth));
    };
    for(int l:{-1,1}){
      s.mesh(4,7,[&](float u,float v){return patch(u,v,l);},ice,false,false);
      for(int m:{0,1})s.mesh(7,1,[&](float u,float v){return l==-1?patch(m,u,2*v-1):patch(u,m,2*v-1);},ice,false,false);
    }
    auto edge=[&](float u){return patch(u,1,-1);};
    s.sweep(edge,[&](float){return growth*(.025f+.036f*ridge);},frost,5,6);
    float h0=(.21f+.54f*randf(id,17)+.15f*ridge)*ease(onset+5,onset+22,f);
    if(level)h0*=.67f+.28f*bell((h-1.62f)*1.53f);
    V tip=edge(.41f);
    // Ice needles hang with gravity until the entire cell is released.
    for(int m=0;m<3;m++){
     float length=h0*(m?.26f+.47f*randf(id,m):1);
     V root=edge(m==0?.41f:m==1?.06f:.87f);
     V end=root+rot.dir(V(.028f*signedf(id,m),-1,.028f*signedf(id+43,m)))*length;
     float radius=growth*(m?.052f:.096f);
     s.tube(root,mix(root,end,.25f),radius,radius*.61f,ice,7,true,false);
     s.tube(mix(root,end,.25f),end,radius*.61f,.004f,ice,7,true,false);
     if(!m){
       for(int l=0;l<7;l++){
        V p=mix(root,end,.083f+l*.073f);
        V q=p+rot.dir(xz(l*2.52f)+Y*.45f)*(radius*(1.49f-l*.122f));
        s.tube(p,q,radius*.216f,.002f,frost,5,false,false);
       }
     }
    }
    if(k<0||j%4!=(level?2:0))continue;
    // Sixfold skeletal flowers nucleate on the lower rim.
    V center=tip-rot.y*((level?.334f:.571f)*growth)+rot.z*.099f;
    s.tube(tip,center,.024f*growth,.015f,frost,7,false,false);
    float scale=(level?.236f:.344f)*ease(onset+7,onset+29,f);
    if(scale<.003f)continue;
    for(int m=0;m<6;m++){
     float a=m*tau/6+.11f*j+.034f*id;
     V along=rot.dir(xy(a)),side=rot.dir(xy(a+pi*.5f));
     s.tube(center,center+along*scale,.036f*growth,.019f*growth,frost,6,false,false);
     for(int n=1;n<=3;n++)for(int sideSign:{-1,1}){
       V p=center+along*(scale*(.18f*n+.14f));
       V q=p+(along*.62f+side*sideSign)*scale*(.37f-.056f*n);
       s.tube(p,q,.024f*growth,.007f,frost,6,false,false);
     }
    }
  }
 }
}
void vapour(Print&out,float f){
 float F=out.cam.focal(out.w);
 vector<float> particles(out.w*out.h);
 for(int j=0;j<38;j++){
  float age=j,u=f-age;
  V p=mouth+V(.027f*age+.119f*sinf(u*.226f)*ease(0,10,age),.059f*age+.153f*sinf(u*.158f)*ease(0,25,age),.16f*cosf(u*.35f));
  float size=.064f+age*.011f;
  float alpha=steam(u)*.326f*ease(38,9,age)*ease(0,3,age);
  V c=out.screen(p);float r=F*size/c.z;
  for(int y=max(0,int(c.y-r));y<=min(out.h-1,int(c.y+r));y++)for(int x=max(0,int(c.x-r));x<=min(out.w-1,int(c.x+r));x++){
    int id=x+y*out.w;
    float k=sat(1-(sq(c.x-x)+sq(c.y-y))/sq(r));
    if(out.depth[id]>c.z-size*.17f)particles[id]+=alpha*k*k;
  }
 }
 for(int y=0;y<out.h;y++)for(int x=0;x<out.w;x++){
   int id=x+out.w*y;float q=particles[id];if(q<.001f)continue;
   V v=out.ray(x,y);float a=noise(93*v.x-f*.33f,83*v.y-f*.46f);
   out.film.pix[id]=mix(out.film.pix[id],V(.94f,1.12f,1.39f),1-expf(-q*(1+a*.47f)));
 }
}
void chilled(Print&out,const Loom&s){
 if(s.tris.empty())return;
 int w=out.w,h=out.h;
 Camera cam=out.cam;Sun none;none.resolution=0;
 Raster r(w*2,h*2);r.draw(s,cam,none);
 Frame image=out.film;
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int id=x+y*w;
   V c=O;
   for(int k=0;k<4;k++){
    int i=(2*x+(k&1))+(2*y+(k>>1))*r.w,index=r.ids[i];
    if(index<0||out.depth[id]*r.z[i]<1){c+=image.pix[id];continue;}
    V p=cam.b.p+out.primary(x,y)/r.z[i]-hamper;
    if(p.y<.94f&&sq(p.x/1.1f)+sq(p.z/.85f)>1){c+=image.pix[id];continue;}
    V ray=out.ray(x,y),n=unit(r.normal[i]);if(dot(ray,n)>0)n=-n;
    V v=reflect(ray,n);float grazing=p4(1+dot(ray,n));
    float gleam=.68f*bell((v.x+.51f)*9)+1.14f*bell((v.y-.671f)*18)+1.67f*p16(sat(dot(v,unit(V(-.69f,.42f,.63f)))));
    float offset=.089f*r.z[i]*w;
    float iX=dot(n,cam.b.x)*offset,iY=-dot(n,cam.b.y)*offset;
    V refr=image.bilerp(x+iX,y+iY);
    refr.z=image.bilerp(x+iX*1.16f,y+iY*1.16f).z;
    V tint=mix(rgb(0x165378),rgb(0x99eaff),sat(.41f+.46f*v.y+.17f*n.y));
    V iceLight=mix(refr*V(.52f,.81f,.95f),tint,.56f)+V(.31f,.68f,.835f)*grazing;
    iceLight+=V(.67f,1.07f,1.22f)*gleam;
    if(s.tris[index].ink.mat==FROST)iceLight=mix(iceLight,V(.84f,1.13f,1.28f),.6f);
    c+=iceLight;
   }
   out.film.pix[id]=c*.25f;
 }
}
Frame render(int w,int h,float f){
 float pan=ease(0,66,f),tumble=ease(96,137,f),start=1-ease(0,42,f);
 V eye={2.19f-1.9f*pan-1.26f*tumble,2.51f+.29f*pan-.53f*tumble,7.29f-1.77f*start-1.39f*tumble};
 V aim={.022f-1.23f*start+.27f*tumble,1.71f+.247f*pan-.74f*tumble,0};
 Camera cam;cam.look(eye,aim,55.4f+3*pan-.47f*tumble,.029f*sinf(f*.044f));
 Sun sun={unit(V(-.94f,.52f,-.72f)),aim,10,1384,.006f};
 Loom s,glass;room(s);s.firstCaster=s.tris.size();burner(s,f);laundry(s,f);shards(glass,f);
 Kitchen sh(f);Print out(w,h);
 out.expose(s,cam,sun,sh);
 out.soften(len(eye-aim),16.6f,.7f,12);
 vapour(out,f);chilled(out,glass);
 return out.finish(.44f,.213f,.011f,1.062f);
}
}
