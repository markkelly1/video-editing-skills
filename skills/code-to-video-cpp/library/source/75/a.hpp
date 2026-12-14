#pragma once
// A tower was built around the gap a bell requires to swing.
namespace A {
enum {STONE=1,GILT,IRON,OAK,BRONZE,ROPE,CLOTH,FLOOR,GLASS=20,ROSE,FLAME};
const Ink mould(0xc0ac8c,STONE),rock(0x957d67,STONE),gold(0xd89037,GILT),iron(0x382929,IRON),
     bronze(0xc57c38,BRONZE),oak(0x67422d,OAK),hemp(0xf4cf93,ROPE),dark(0x352530,CLOTH);
constexpr float shaft=15.8f,roseY=14.2f,radius=4.7f,west=-6.7f;
constexpr V roseC={0,roseY,west};
constexpr float wheel=2.17f,ropeZ=-1.92f;
V glass(float x,float y,bool lead=true){
 float r=mag(x,y);if(r>1.005f)return rgb(0x291d2b);
 if(control)return V(1.30,1.18,.88);
 float a=atan2f(x,y)*12.f/tau,k=wrap(a);
 int ix=(int)floorf(a+.5f)+8;
 float v=mag(.52f*k,r-.765f);
 float t=atan2f(k*.52f,r-.765f);
 V c;
 float border=min(fabsf(.186f-v),min(fabsf(.137f-v),fabsf(.080f-v)));
 if(r<.205f){
  float q=r+.025f*cosf(a*tau*.5f);
  c=q<.108f?V(1.95,1.45,.71):q<.155f?V(1.36,.17,.15):V(.24,.91,1.46);
  border=min(fabsf(q-.155f),fabsf(q-.108f));
 }else if(r<.555f){
  float leaf=mag((r-.38f)*1.05f,.45f*k);
  c=(ix%2?V(1.50,.21,.18):V(.16,.56,1.33));
  if(leaf<.135f)c=ix%2?V(1.50,.58,.14):V(.14,1.1,1.38);
  if(leaf<.073f)c=V(1.76,1.42,.71);
  if(leaf>.175f)c=V(.42,.12,.74);
  border=min(fabsf(leaf-.136f),fabsf(leaf-.073f));
 }else if(r<.952f){
  c=v<.071f?V(1.92,1.31,.64):v<.136f?V(1.35,.19,.14):v<.177f?V(.08,.7,1.25):V(.31,.14,.73);
  if(v<.136f&&v>.068f&&cosf(t*8.f)>-.15f)c=V(1.43,.68,.21);
  if(v>.16f&&ix%2)c=V(.22,.98,1.43);
  border=min(border,fabsf(wrap(4*t/pi))*v*.78f);
 }else{c=V(1.7,1.04,.21);border=.02f;}
 if(lead){
   float lines=min(fabsf(wrap(a*4))*r*.14f,fabsf(wrap(r*15.f))*.066f);
   c*=.64f+.36f*ease(.0002f,.003f,lines);
   c*=.26f+.74f*ease(.0015f,.006f,border);
   c*=.88f+noise(x*64,y*64)*.18f+noise(x*260,y*260)*.095f;
 }
 return c;
}
struct Cathedral:Stage{
 void rose(){
  V o=roseC;
  for(int i=0;i<96;i++){
    float a=tau*i/96,b=tau*(i+1)/96;
    V u=xy(a),v=xy(b);
    tri(o,o+u*radius,o+v*radius,{0xffffff,ROSE});
    quad(o+u*radius,o+u*26,o+v*26,o+v*radius,rock);
  }
  ring(o+.12f*Z,X,Y,radius,radius+.25f,0,tau,.35f,mould,96);
  if(control)return;
  for(int i=0;i<4;i++)hoop(o+Z*(.14f+.13f*i),X,Y,radius+.12f*i,.11f,rock,96,8);
  for(float r:{.196f,.557f,.949f})hoop(o+.24f*Z,X,Y,r*radius,.064f,mould,96,8);
  for(int i=0;i<12;i++){
    float a=i*pi/6;
    V u={sinf(a),cosf(a),0},v={cosf(a),-sinf(a),0};
    V p=o+u*(radius*.756f)+Z*.13f;
    ring(p,X,Y,.845f,.926f,0,tau,.23f,mould,32);
    for(int j=0;j<4;j++){
      float g=tau*j/4;
      V e=u*cosf(g)+v*sinf(g),k=v*cosf(g)-u*sinf(g);
      hoop(p+e*.478f+Z*.08f,e,k,.363f,.036f,rock,14,6,-1.83f,1.83f);
    }
    for(int s:{-1,1}){
      wire(14,6,[&](float f){
       return o+Z*.146f+u*(radius*(.198f+.362f*f))+s*v*(.42f*sinf(f*pi));
      },.048f,mould,Z);
    }
    V w=u*cosf(pi/12)+v*sinf(pi/12);
    rod(o+w*.91f+Z*.16f,o+w*4.52f+Z*.16f,.065f,mould);
    ball(o+w*2.62f+Z*.18f,{.122,.126,.135},gold);
    hoop(o+w*3.14f+Z*.18f,X,Y,.28f,.049f,mould,16,6);
    hoop(o+w*4.17f+Z*.18f,X,Y,.234f,.046f,mould,16,6);
    ball(o+u*4.559f+Z*.386f,V(.101),gold);
  }
 }
 void pier(V p,float r,float h,bool large){
   if(control){box(p+Y*h*.5f,{r*1.6f,h,r*1.6f},mould);return;}
   tube(p,p+Y*h,r*.78f,r*.76f,rock,8,false,false);
   for(int j=0;j<(large?12:6);j++){
    V off=xz(tau*j/(large?12:6))*r*.76f;
    rod(p+off,p+off+h*Y,r*(j%2?.18f:.265f),j%2?rock:mould,large?9:7,false);
   }
   for(float g:{0.f,h-.57f*r})tube(p+Y*g,p+Y*(g+.53f*r),r*(g>0?1.f:1.36f),r*(g>0?1.36f:1.f),mould,12);
   for(float g:{.12f*r,.69f*r,h-.63f*r,h-.05f*r}){
    rod(p+Y*g,p+Y*(g+.127f*r),r*(g>.69f*r?1.15f:1.24f),g>.69f*r?gold:mould,12);
   }
 }
 void lancet(V p,V axis,float w,float height,float lift,float thickness,bool pane,bool small=false){
   V front=cross(axis,Y);p+=height*Y;
   if(control){
    block(p+Y*(lift*.83f),axis*w,thickness*Y,front*thickness*1.2f,oak);
    if(pane)block(p+Y*(lift*.415f-height*.5f)-front*.11f,axis*(w-.04f),Y*(lift*.415f+height*.5f),front*.02f,{0xffcf89,GLASS});
    return;
   }
   for(int s:{-1,1}){
    auto arch=[&](float t){float h=t*pi/3.f;return p+axis*s*(w*(2*cosf(h)-1))+Y*(lift*sinf(h)*1.15470054f);};
    wire(17,7,arch,thickness,mould,front);
    if(!small)for(int j:{-1,1})wire(16,6,[&](float t){
     float h=t*pi/3;
     return arch(t)+front*thickness*.79f+(axis*(s*cosf(h))+Y*sinf(h))*thickness*(j*.81f);
    },thickness*.45f,j==1?rock:gold,front);
    if(pane){
      Ink ink(0xffe3c1,GLASS);
      V center=p-front*.16f,a=arch(0)-front*.16f;
      quad(center,center-Y*height,a-Y*height,a,ink);
      for(int i=0;i<16;i++){V b=arch((i+1)/16.f)-front*.16f;tri(center,a,b,ink);a=b;}
    }
   }
   if(!small){
    V boss=p+Y*lift;ball(boss,V(thickness*1.35f),mould,10,7);
    for(int j=0;j<6;j++)ball(boss+xy(tau*j/6)*thickness+front*thickness*.84f,V(thickness*.52f),gold,7,5);
   }
 }
 void bay(V p,V axis,float span,float sh,float rise,bool window){
   lancet(p,axis,span,sh,rise,.156f,window);
   if(control)return;
   V n=cross(axis,Y);
   for(int i:{-1,1}){
    lancet(p+axis*(i*span*.45f)+.02f*n,axis,span*.441f,sh,rise*.57f,.077f,false,true);
   }
   pier(p,.118f,sh,false);
   hoop(p+Y*(sh+rise*.624f)+n*.04f,axis,Y,span*.315f,.066f,mould,24,6);
   for(int j=0;j<3;j++){
    V u=Y*cosf(tau*j/3)+axis*sinf(tau*j/3);
    hoop(p+Y*(sh+rise*.624f)+n*.07f+u*span*.141f,axis,Y,span*.153f,.037f,mould,16,5);
   }
   if(window)for(float y=.76f;y<sh;y+=.87f)rod(p-axis*span+Y*y,p+axis*span+Y*y,.015f,iron,5,false);
 }
 void masonry(){
   box({0,-.18f,0},{30,.36f,28},{0x968570,FLOOR});
   for(int s:{-1,1}){
    V dir=Z*(-s);
    for(int j=-1;j<3;j++){
      float z=j*5.9f-.31f;
      V p={5.28f*s,0,z};
      pier(p,.68f,13.85f,true);
      if(j==2)continue;
      for(float h:{0.f,5.64f,10.44f}){
        float leg=h<1?2.78f:h<7?1.88f:3.41f;
        float rise=h<1?2.65f:h<7?2.76f:4.76f;
        bay(p+Z*2.95f+Y*h,dir,2.73f,leg,rise,false);
        if(h>0){
         block(p+Y*h+Z*2.95f,1.03f*X,.21f*Y,2.95f*Z,rock);
         block(p+Y*(h-.188f)+Z*2.95f,1.14f*X,.057f*Y,2.95f*Z,mould);
        }
        V q=p+X*(3.16f*s)+Z*2.95f+Y*h;
        bay(q,dir,2.76f,leg,rise,true);
        pier(q-2.95f*Z,.33f,leg,false);
      }
      if(!control)for(int g:{-1,1}){
        V start=p+Y*13.85f+Z*(g==1?0:5.9f),end={0,19.6f,z+2.95f};
        wire(18,8,[&](float f){return bez(start,start+Y*2.81f,end+unit(start-end+5.75f*Y)*2.65f-Y*1.55f,end,f);},.198f,mould);
        ball(end,V(.37f),gold);
      }
      for(int i=0;i<7;i++)rod(p+Y*5.8f-X*(.75f*s)+Z*(.75f*i+.74f),p+Y*6.62f-X*(.75f*s)+Z*(.75f*i+.74f),.061f,mould);
      beamRail(p-X*(.75f*s)+Y*6.62f,p-X*(.75f*s)+Y*6.62f+Z*5.9f);
    }
   }
   for(int j=-1;j<=1;j++){
     V p={j*3.36f,0,-6.27f};
     bay(p,X,1.62f,5.31f,3.57f,true);
     pier(p-1.68f*X,.262f,5.31f,false);
   }
   box({0,9.22f,-6.34f},{10.6f,.34f,.87f},rock);box({0,9.42f,-6.32f},{10.6f,.13f,.95f},mould);
   lancet({0,0,-6.11f},X,5.14f,13.83f,6.4f,.22f,false);
   for(int i=-1;i<=1;i++)lancet({0,0,i*5.9f-.31f},X,5.28f,13.85f,5.75f,.27f,false);
   box({0,20.24f,0},{27,.39f,27},rock);
   rose();
 }
 void beamRail(V p,V q){Scene::beam(p,q,.15f,.112f,mould);}
 void votive(){
   for(int s:{-1,1})for(int i=0;i<25;i++){
     V p(s*(3.01f+1.28f*randf(i)),0,-5.24f+randf(i+81)*1.2f);
     float h=.2f+randf(i+18)*1.6f;
     rod(p,p+Y*h,.039f,mould,8);
     ball(p+Y*(h+.06f),{.027f,.071f,.027f},{0xffce72,FLAME},6,5);
   }
 }
 void carillon(float angle,float phase){
   Basis b=Basis{{0,shaft,0}}.roll(angle);
   for(int s:{-1,1}){
     V a={0,shaft,s*2.61f};
     Scene::beam(a-5.35f*X,a+5.35f*X,.31f,.36f,oak);
     for(int j:{-1,1}){
       V p=a+X*(j*4.89f),q=a+X*(j*3.04f);
       Scene::beam(p-Y*2.53f,q,.27f,.29f,oak);
       for(float k:{.36f,1.73f})box(p-X*(k*j),{.124f,.426f,.39f},iron);
     }
     box(a,{.67f,.58f,.48f},iron);rod(a-Z*.38f,a+Z*.38f,.21f,gold,20);
     rod(b.at(0,0,s*1.07f),a,.135f,iron,14);
   }
   rounded(b,O,{.73f,.67f,2.56f},.08f,oak,2);
   for(int i:{-1,1}){
    box(b,{0,0,.78f*i},{.78f,.71f,.159f},iron);
    hoop(b.at(0,-.42f,.40f*i),b.x,b.y,.283f,.102f,bronze,24,7);
   }
   V axle=b.at(0,0,ropeZ);
   for(int k:{-1,1})ring(axle+Z*(k*.074f),X,Y,wheel-.14f,wheel+.061f,0,tau,.061f,oak,80);
   ring(axle,X,Y,wheel-.21f,wheel,0,tau,.11f,oak,80);
   for(int i=0;i<12;i++){
    V v=b.dir(xy(tau*i/12));Scene::beam(axle,axle+v*(wheel-.081f),.088f,.103f,oak,Z);
    ball(axle+v*(wheel-.068f)+Z*.112f,V(.048f),gold);
   }
   hoop(axle,X,Y,wheel,.039f,hemp,48,8,.61f+angle,pi);
   V lower={-wheel,.045f-wheel*angle,ropeZ};
   rod(axle-X*wheel,lower,.039f,hemp,14);
   for(int j=0;j<4;j++)hoop(lower+Y*(j*.024f),X,Z,.041f,.014f,hemp,14,5);
   ball(lower,{.063f,.056f,.063f},hemp);
   turn(b,{{.0,-.60},{.52,-.602},{.79,-.651},{.91,-.72},{.971,-.83},{.992,-1.17},
     {1.01,-1.54},{1.09,-1.98},{1.23,-2.36},{1.43,-2.67},{1.59,-2.82},{1.77,-2.94},{1.82,-3.03},
     {1.82,-3.092},{1.82,-3.092},{1.56,-3.14},{1.56,-3.14},{1.45,-3.04},{1.27,-2.80},{1.12,-2.40},
     {.94,-1.87},{.84,-1.27},{.81,-1.01},{.72,-.85},{.54,-.77},{0,-.75}},bronze,96);
   for(V e:vector<V>{{.98,-.90,.054},{1,-1.01,.021},{1.004,-1.41,.034},{1.018,-1.51,.020},
      {1.09,-1.99,.026},{1.13,-2.13,.047},{1.37,-2.60,.04},{1.43,-2.69,.017},{1.76,-2.96,.038}})
     hoop(b.at(0,e.y,0),b.x,b.z,e.x,e.z,gold,84,7);
   for(int i=0;i<24;i++){
      Basis q=b.yaw(i*tau/24.f);
      V p=q.at(0,-1.216f,1);
      for(int j=0;j<4;j++){
        float g=j*pi*.5f;
        oval(p+q.dir(xy(g))*.084f,q.dir(xy(g))*.08f,q.dir(xy(g+pi*.5f))*.036f,q.z*.029f,gold,7,4);
      }
      bulb(q,{0,-1.216f,1.014f},V(.042f),gold,8,5);
      V u=q.at(0,-2.347f,1.225f);
      for(int s:{-1,1})wire(6,5,[&](float f){
        float y=f*.35f;
        return u+q.x*(s*sinf(f*pi)*.103f)+q.y*(y-.176f)+q.z*(-.53f*(y-.176f)+sq(y-.176f)*.56f);
      },.018f,gold);
   }
   Basis cl=b.shift({0,-.77f,0}).roll(.45f*cosf(phase-.59f));
   tube(cl.p,cl.at(0,-2.29f,0),.061f,.126f,iron,16);
   bulb(cl,{0,-2.39f,0},{.29,.33,.29},iron,22,13);
   rod(cl.at(0,-2.53f,0),cl.at(0,-2.96f,0),.074f,gold,12);
 }
 void novice(float angle,float t){
   float h=1.40f-wheel*angle,fly=max(0.f,h-1.99f);
   float stretch=ease(1.46f,2.f,h);
   V grip={-wheel,h,ropeZ},feet={-wheel+.14f,fly,ropeZ+.52f};
   V hip=feet+V(.16f*(1-stretch),.742f+.118f*stretch,.082f*(1-stretch));
   Basis b=Basis{hip}.yaw(-.39f).pitch(.11f+.15f*(1-stretch));
   Ink cloth(0xb82b21,CLOTH),trim(0xf5ad3d,GILT),leather(0x381b1a,CLOTH),skin(0xefa564,CLOTH);
   for(int s:{-1,1}){
    V knee=feet+V(s*.122f,.43f,-.14f*(1-stretch)-.08f);
    V sole=feet+V(s*(.171f+.075f*sat(fly)),.073f+sat(fly)*(.147f+.116f*s),sat(fly)*(.20f+.14f*s));
    tube(b.at(s*.12f,0,0),knee,.111f,.087f,dark);
    tube(knee,sole,.072f,.051f,leather);
    bulb(Basis{sole}.pitch(-.43f*sat(fly)),{0,0,-.04f},{.074f,.082f,.147f},leather,14,8);
   }
   grid(48,26,[&](float u,float v){
      float a=tau*u,taper=1-ease(.0f,.64f,v);
      float r=.178f+.154f*taper+.034f*cosf(a*9.f)*(1-.72f*v)+.071f*ease(.66f,.92f,v)-.093f*ease(.89f,1,v);
      return b.at(cosf(a)*r,-.541f+v*1.071f+.034f*sinf(a*4)*taper,sinf(a)*r*.76f+(taper*.23f*sin(.5f+t*17)));
   },cloth,true);
   for(float v:{.03f,.07f})wire(60,5,[&](float f){
     float a=tau*f,taper=1-ease(.0f,.64f,v);
     float r=.19f+.154f*taper+.034f*cosf(a*9.f)*(1-.72f*v);
     return b.at(cosf(a)*r,-.541f+v*1.071f+.034f*sinf(a*4)*taper,sinf(a)*r*.76f+(taper*.23f*sin(.5f+t*17)));
   },.012f,trim);
   hoop(b.at(0,.062f,0),b.x,b.z*.76f,.206f,.028f,leather,40,7);
   V head=b.at(0,.589f,-.037f);
   bulb(b,{0,.588f,-.045f},{.139f,.165f,.142f},skin);
   grid(32,16,[&](float u,float v){
    float a=u*tau;
    float r=.196f*(.18f+.82f*cosf(v*1.37f));
    return head+b.dir({cosf(a)*r,-.176f+.399f*v-.086f*(1-v)*sinf(a),r*sinf(a)+.047f+.114f*p4(v)});
   },cloth,true);
   V tail=b.at(.11f,.445f,.127f);
   for(int i=0;i<2;i++)wire(22,5,[&](float f){
    return bez(tail,tail+X*.28f,tail+X*.29f-Y*.36f,tail+X*(.34f+.22f*sinf(t*16+i))-Y*.65f+Z*.24f,f)+Z*(i*.044f);
   },.021f,trim);
   for(int s:{-1,1}){
    V wrist=grip+Y*(s*.073f)+X*(s*.047f)+Z*.036f,sh=b.at(.188f*s,.415f,0),d=wrist-sh;
    V el=(wrist+sh)*.5f+unit(cross(unit(d),X))*min(.255f,sqrtf(max(.004f,.131f-len2(d)*.25f)))+.059f*s*X;
    tube(sh,el,.105f,.081f,cloth);ball(el,V(.081f),cloth);
    tube(el,wrist,.086f,.054f,cloth);
    rod(mix(el,wrist,.76f),mix(el,wrist,.84f),.071f,trim,12);
    ball(wrist,{.061f,.061f,.055f},skin);
    for(int j=0;j<4;j++)hoop(grip+Y*(.072f*s+(j-1.5f)*.022f),X,Z,.051f,.014f,skin,10,5,-2.51f,.41f);
   }
 }
};
struct Sunlight{
 Basis bell;
 V sky(V r){return mix(rgb(0xb9cacd),rgb(0xffdfad),sat(-r.x));}
 V surface(Pixel a,const Raster& b){
  V p=a.p,n=a.n,c=a.ink.color,r=reflect(a.ray,n);
  int m=a.ink.mat;
  float occ=1-1.28f*a.ao,nv=1-a.nv;
  float fog=1-expf(-a.d*.025f),alt=ease(7.f,14.f,p.y);
  V haze=mix(rgb(0x905f52),rgb(0x495172),alt);
  float f=0;
  if(m==FLAME)return V(2.5f,1.68f,.67f);
  if(m==ROSE){
    V pane=glass(p.x/radius,(p.y-roseY)/radius);
    c=pane*(.89f+.22f*p.y/roseY)+V(1,.78,.53)*(.46f*expf(-.17f*len2(p-roseC-V(-2,1,0))));
    fog*=.29f;
  }else if(m==GLASS){
    float x=fabsf(p.x)<6?p.x:p.z;
    float k=wrap((x+.03f)*.91f),g=wrap(p.y*1.03f);
    float t=mag(k,g)+.042f*cosf(4.f*atan2f(k,g));
    c=control?V(1.43,1.29,1.11):mix(V(.22,.41,.86),V(.68,.09,.09),ease(.29f,.32f,t));
    if(t<.175f)c=V(1.66f,1.31f,.67f);
    if(t>.351f && t<.435f && !control)c=mix(c,V(.25,.104,.17),.47f);
    if(p.x<0)c+=V(1.08f,.84f,.60f)*(.57f+.26f*ease(-3.f,.0f,p.x)+.18f*ease(3.f,7.f,p.y));
    c*=(.91f+.086f*noise(x*35.f,p.y*35.f));
    if(!control)c*=.39f+.61f*ease(.01f,.04f,min(fabsf(g-k),fabsf(g+k)));
    fog*=.26f;
  }else{
    float l=std::max(0.f,a.nd)*(.25f+.75f*a.l);
    float rim=p4(nv);
    float top=sat(n.y*.5f+.5f);
    V fill=(V(.15f,.131f,.2f)+V(.19f,.23f,.33f)*top);
    V sun=V(1.21,.92,.60)*l;
    V gobo=control?V(.72f,.64f,.45f):glass((p.x-.15f*p.z)*.26f,(p.y-.1f*p.z-13.88f)*.26f,false);
    V local=m==BRONZE?bell.inv(p):p;
    if(m==STONE||m==FLOOR){
      float h=m==FLOOR?p.z:p.y;
      float i=m==FLOOR?p.x:p.x+p.z;
      float y=h*2.34f;
      float x=i*1.036f+.5f*((int)floorf(y)&1);
      float line=min(fabsf(wrap(x+.5f)),fabsf(wrap(y+.5f))*.48f);
      c*=.94f+signedf(int(floorf(y)),int(floorf(x)))*.043f+.049f*nr(p*6.f)+.052f*nr(p*74.f)-.22f*pulse(line,.006f,.004f);
      V stain=glass((p.x-.51f*p.z)*.19f,(p.y-.32f*p.z-13.1f)*.19f,false);
      if(m==FLOOR)stain=glass(p.x*.235f,(p.z+1.84f)*.235f,false);
      c*=fill+sun+(stain*V(.285,.268,.273))*sat(-p.z*.22f+.5f);
      c+=rim*V(.15,.17,.22);
      if(m==FLOOR){
       c+=stain*(.088f+rim*.23f);
       float fly=max(0.f,1.4f-wheel*atan2f(bell.x.y,bell.x.x)-1.99f);
       for(int s:{-1,1})c*=1-.78f*expf(-sq((p.x+wheel-.14f-s*.171f)/.144f)-sq((p.z-ropeZ-.48f)/.199f)-fly*5.f);
       c*=.83f-.43f*expf(-sq((p.x+wheel-.43f)/.46f)-sq((p.z-ropeZ-.83f)/.65f)-fly*1.7f);
      }
    }else if(m==BRONZE||m==GILT||m==IRON){
      float glint=p16(sat(dot(r,unit(V(-.68f,.65f,.26f)))));
      float u=nr(local*17),v=nr(local*4);
      if(m==BRONZE)c=mix(c,rgb(0x336459),ease(.24f,.97f,v+.58f*u)*.94f);
      float rough=.927f+.079f*u+.088f*nr(local*86)+.054f*noise(local.y*234,local.x*7);
      float grazing=sat(1.28f-a.nv);
      c=(c*(fill*.78f+sun+gloss(r)*.61f)+V(1.34,.84,.41)*(glint+rim*.64f)*a.l
        +gobo*(.12f+.35f*top)*sat(n.z+.16f)*(.52f+.54f*ease(.64f,-.4f,n.x))+V(.085,.148,.17)*p4(grazing))*rough;
      if(m==BRONZE) {
       c*=.58f+.54f*ease(-.12f,.34f,r.y)+.23f*ease(.22f,.85f,-n.x);
       c+=V(1.1f,.67f,.29f)*(pulse(r.y-.666f,.052f,.04f)+pulse(r.x+.12f,.038f,.031f)*sat(r.y+.47f))*.57f;
      }
      if(m==BRONZE||m==GILT){
        float a=mag(r.z+.33f,r.x+.76f);
        c+=V(1.3,.71,.26)*(.75f*pulse(a,.193f,.047f)+.27f*pulse(r.x+.48f,.068f,.04f))*sat(r.y+.65f);
      }
    }else{
      if(m==OAK)c*=.89f+.14f*noise(p.x*3+p.y*36,p.z*21)+.041f*nr(p*120);
      if(m==ROPE){
       float u=p.y+2.17f*atan2f(bell.x.y,bell.x.x);
       c*=1.17f+.21f*sinf(u*135.f+atan2f(p.z-ropeZ,p.x+wheel)*3);
      }
      if(m==CLOTH)c*=1.97f+nr(p*86)*.087f;
      c=c*(sun+fill+V(.21,.08,.022)*sat(-n.y))+V(1,.54,.19)*(.52f*rim);
    }
    c*=max(.14f,occ);
  }
  // Integrate the view ray against a narrow sunbeam field in tower space.
  float u=p.y-.31f*p.x+.08f*p.z,j=b.cam.b.p.y-.31f*b.cam.b.p.x+.08f*b.cam.b.p.z;
  float du=u-j;
  f=(sinf(u*4.4f)-sinf(j*4.4f))*du/(sq(du)+.18f)*.23f;
  float w=(sinf(u*1.2f)-sinf(j*1.2f))*du/(sq(du)+.18f)*.84f;
  V rays=V(.92,.66,.39)*(max(.0f,.38f+.39f*f+.42f*w)*sat(1.f-a.ray.x)*fog);
  return mix(c,haze,fog)+rays;
 }
};
Frame shot(int w,int h,float t){
 float frame=t*143,phase=(frame-34)*tau/72;
 float angle=frame<10?-.31f*(1-ease(-5.f,10.f,frame)):frame<34?-1.04f*ease(10.f,34.f,frame):-1.04f*cosf(phase);
 float rise=ease(20.f,84.f,frame),lift=ease(8.f,43.f,frame),arc=ease(27.f,143.f,frame);
 V eye={1.02f*(1-rise)-3.41f*sinf(arc*pi*1.15f)+2.25f*arc,.68f+rise*12.37f+.46f*arc,3.11f+rise*4.18f+.67f*arc};
 V aim={-wheel*(1-ease(41.f,93.f,frame))+.34f*sinf(angle)*arc,1.028f+lift*.87f+12.56f*rise+2.13f*sinf(pi*rise),ropeZ*(1-rise)};
 Camera cam;cam.look(eye,aim,67.f+9.f*sinf(rise*pi)-13.2f*arc,.035f*sinf(pi*rise));
 Cathedral s;s.masonry();s.carillon(angle,phase);
 if(rise<.82f){s.novice(angle,t);s.votive();}
 Sun light={unit({-.79,.33,-.53}),{-.56f,aim.y,0},16,1296,.008f,20};
 Sunlight day{Basis{{0,shaft,0}}.roll(angle)};
 return finish(expose(s,cam,light,w,h,day,2,.005f),.31f,.186f,.012f);
}
}
