// A split dome on a tracking sled. All distances are in lengths of a single step.
namespace B {
enum Skin{BODY=1,SHINE,EYE,TIP,WEB,SPRAY,AIR,FOAM};
constexpr float stride=1.06f;
V green(float v){return mix(rgb(0x168363),rgb(0xace23c),v);}
struct Runner{
 float step;
 Scene& s;
 V hip;
 Runner(Scene &sc,float phase):step(phase),s(sc){
   hip={phase*stride,.556f+.084f*cosf(tau*(phase+.12f)),.056f*sinf(pi*phase)};
 }
 void crest(Basis b,std::initializer_list<V> rim,float height,int count,bool head=false){
   auto edge=[&](float t,float h){
    V u=spline(rim,t);float scale=powf(max(0.f,sinf(pi*t)),.51f);
    float fan=scale*height*h;
    return b.at(u.x-.62f*fan,u.y+fan*(1+.08f*sinf(tau*count*t)),u.z+.043f*h*sinf(t*5.33f+step*2));
   };
   mesh(s,count*4,10,[&](float u,float v){return edge(u,v);},[&](float u,float v){
     V c=mix(head?rgb(0x68b839):rgb(0x2ebd7c),rgb(0xd3f747),v);
     if(v<.48&&fract(u*count)<.46f)c*=.64f+v*.32f;
     if(v>.91f)c=rgb(0xeeffac);
     return Ink(c,WEB);
   },false);
   for(int i=1;i<count;i++){
     float u=float(i)/count;
     twig(s,edge(u,0),edge(u,.43f)-X*.012f,edge(u,1),.012f,.003f,Ink(0xe3ed69,WEB),5,5);
   }
 }
 void torso(){
   auto back=[&](float t){
    V a=spline({{-.27,-.02,0},{.04,.04,.012},{.32,.18,.019},{.59,.37,.018},{.76,.47,0},{.93,.52,0}},t);
    return hip+a+V(0,-.079f*cosf(tau*(step+.04f))*t,.05f*sinf(step*pi+.62f)*t);
   };
   auto at=[&](float t,float a,float scale=1.f){
    V p=back(t),d=unit(back(t+.002f)-back(t-.002f));
    V r=spline({{0,.08,.069},{0,.193,.141},{0,.228,.163},{0,.18,.132},{0,.116,.075},{0,.096,.08}},t);
    return frame(p,d).at(0,scale*r.y*cosf(a),scale*r.z*sinf(a));
   };
   mesh(s,38,92,[&](float u,float v){return at(v,tau*u);},[&](float u,float v){
     float a=cosf(tau*u),k=sin(tau*(4.5f*v+.24f*a));
     V c=green(.72f+.16f*a-.21f*k);
     if(k>.47f&&a>.14f)c=green(.07f);
     if(a<-.04f)c=rgb(0x0d8061);
     if(a<-.24f)c=rgb(0xa4ce45);
     if(a<-.43f)c=rgb(0xffed94);
     return Ink(c*(.92f+.13f*randf(int(u*28),int(v*80))),BODY);
   });
   for(int k:{-1,1})for(int i=0;i<15;i++){
     float t=.18f+i*.048f;V c=at(t,k*(1.61f+.11f*sinf(31*t)),1.008f);
     s.ball(c,{.028,.014,.013},Ink(0x9efff0,SHINE),7,5);
     if(i<11)s.ball(at(t,k*(1.06f+.18f*sinf(29*t)),1.015f),{.015,.018,.011},Ink(0xc7fff2,SHINE),7,5);
   }
   V d=back(.82f)-back(.09f);Basis b=frame(back(.09f),d);
   crest(b,{{.0,.079,0},{.16,.17,.01},{.45,.212,0},{.69,.21,.01},{.88,.081,0}},.292f,12);
   // Flattened, swimming tail. Its tip has a travelling secondary bend.
   auto tail=[&](float t){
    return hip+V(-.014f-2.85f*t,-.279f*(1-expf(-5*t))+.14f*t*t+.072f*sinf(8*t-step*pi)*t-.06f*t*cosf(tau*step),(.5f*t+.02f)*sinf(7*t-step*pi));
   };
   mesh(s,24,160,[&](float a,float t){
    V n=tail(t);float u=1-t;
    n.y+=.147f*u*u*cosf(tau*a);n.z+=.104f*u*sinf(tau*a);return n;
   },[&](float a,float t){
     float q=fract(9*t+.08f*cosf(a*tau));V c=green(.6f);
     if(q<.36f)c=rgb(0x125948);
     if(q>.93f||cosf(a*tau)<-.5)c=rgb(0xf8e284);
     return Ink(c,BODY);
   });
   auto fin=[&](float t,float v){float u=t*.54f;return tail(u)+V(-.12f*v,sq(1-u)*.10f+.27f*v*sinf(pi*t)*(1-.46f*t)*(.96f-.06f*cosf(tau*t*19)),0);};
   mesh(s,76,8,fin,[&](float t,float v){return Ink(mix(green(.21f+.38f*sinf(t*94)),rgb(0xeeff72),v),WEB);},false);
   skull(frame(back(.814f),V(1,.10f-.045f*sinf(step*pi),.163f+.07f*sinf(step*pi))));
   for(int k:{-1,1}){
     float u=step*pi+(k>0?0:pi);
     V shoulder=back(.64f)+V(.02,-.04,.109f*k);
     V e=shoulder+V(-.154f+.135f*cosf(u),-.184f+.045f*sinf(u),k*.168f);
     V wrist=e+V(.127f+.124f*cosf(u),-.131f+.082f*cosf(u),k*.137f);
     segment(shoulder,e,.066,.040,.32);
     segment(e,wrist,.055,.026,.54);
     s.ball(wrist,.031f,Ink(0x9fd848,BODY));
     for(int j=-2;j<=2;j++){
       V p=wrist+V(.129f-.016f*abs(j),-.072f+j*.022f,.036f*k+.012f*j);
       twig(s,wrist,mix(wrist,p,.46f)-Y*.028f,p,.012,.004,Ink(0xaacd43,BODY),6,5);
     }
   }
 }
 void skull(Basis b){
  auto face=[&](float a,float t,float k=1.f){
    V d=spline({{-.07,.032,.041},{.025,.154,.108},{.182,.179,.141},{.336,.124,.11},{.485,.071,.067},{.534,.028,.009}},t);
    return b.at(d.x,k*d.y*powSign(cosf(a),.773f)-.041f*t,k*d.z*powSign(sinf(a),.791f));
  };
  mesh(s,36,52,[&](float u,float v){return face(tau*u,v);},[&](float u,float){
    float a=cosf(tau*u);V c=green(.75f+.17f*a);
    if(a<.31f&&a>-.05f)c=rgb(0x17634b);
    if(a<-.22f)c=rgb(0xffe888);
    return Ink(c,BODY);
  });
  crest(b,{{-.04,.005,0},{-.065,.067,0},{-.032,.124,0},{.082,.154,0},{.218,.146,0}},.396,9,true);
  for(int k:{-1,1}){
   float g=k;
   tube(s,23,5,[&](float v){return face(k*(1.827f+.18f*sinf(tau*.69f*v)),.28f+.715f*v,1.022f);},[](float){return V(.007f);},0x0b271b);
   Basis eye=b.shift({.241,.052,g*.124f}).yaw(g*.18f);
   ell(s,eye,O,{.092,.095,.056},Ink(0x12361c,BODY),22);
   ell(s,eye,{0,0,g*.014f},{.08,.079,.056},Ink(0xf5a322,EYE),26);
   ell(s,eye,{.014f,.001f,g*.047f},{.047,.053,.034},Ink(0x031925,EYE),22);
   ell(s,eye,{.032f,.027f,g*.079f},.014f,Ink(0xfaeece,SHINE),12);
   twig(s,b.at(.142,.093,g*.127f),b.at(.263,.215,g*.116f),b.at(.322,.063,g*.107f),.031,.014,Ink(0xa7e148,BODY));
   ell(s,b,{.442,.001f,g*.081f},{.022,.011,.007},0x143b26,12);
   for(int j=0;j<6;j++)ell(s,b,{.113f+.022f*j,-.049f,g*.133f},{.012,.014,.01},Ink(0x4c8939,BODY),8);
  }
  twig(s,b.at(0,-.087,0),b.at(.088,-.24,0),b.at(.206,-.171,0),.073,.031,Ink(0xffcd44,BODY));
 }
 void segment(V a,V b,float r,float h,float hue){
   tube(s,14,14,[&](float t){return mix(a,b,t);},[&](float t){float g=mix(r,h,t)*(.82f+.33f*sinf(pi*t));return V(g,g,g*.87f);},Ink(green(hue),BODY));
   s.ball(a,r*.85f,Ink(green(hue),BODY),12,7);
   s.ball(b,h*.89f,Ink(green(hue),BODY),12,7);
 }
 void leg(int side){
  float delay=side>0?0:1;
  float a=fract((step-delay)*.5f)*2;
  float f=sinf(pi*sat((a-.018f)/.82f));
  float plant=(step-a)*stride+.239f;
  V foot(plant-.126f*f+2*stride*ease(.73f,1.94f,a),-.396f*f+.33f*sinf(pi*sat((a-.81f)/1.19f)),side*(.386f+.167f*ease(.49f,.97f,a)*ease(1.85f,1.04f,a)));
  float ang=-.76f*ease(.31f,.95f,a)*ease(1.93f,1.19f,a)+.49f*ease(1.41f,1.68f,a)*ease(2.f,1.72f,a);
  V ankle=foot+.322f*V(-cosf(ang-.78f),-sinf(ang-.78f),side*.106f);
  V root=hip+V(.049,.021f,side*.098f);
  V knee=elbow(root,ankle,.618f,.638f,V(1,-.32f,side*1.18f));
  segment(root,knee,.131,.077,.50);
  segment(knee,ankle,.098,.044,.68);
  segment(ankle,foot,.052,.034,.66);
  for(int j=0;j<7;j++){
   float u=.14f+.092f*j;
   s.ball(mix(root,knee,u)+Z*(.109f*side*(1-.24f*u)),{.018,.019,.013},Ink(0x8ffed4,SHINE),7,5);
  }
  for(int i=-2;i<=2;i++){
    float theta=i*(.346f-.282f*ease(.27f,.74f,a)*ease(1.86f,1.22f,a));
    V d=V(cosf(ang)*cosf(theta),sinf(ang)*cosf(theta),sinf(theta));
    V p=foot+d*(.42f-.037f*abs(i)-.04f*abs(i-1));
    twig(s,foot,mix(foot,p,.6f)-Y*(.03f+.048f*f),p,.023,.012,Ink(0xcde250,BODY),9,7);
    twig(s,p,p+d*.026f,p+d*.046f-Y*.021f,.011,.001,Ink(0x413d21,TIP),4,5);
  }
 }
};
struct River{
 float phase;V eye;
 float swell(float x,float z)const{
   float a=.015f*sinf(x*5.84f+z*2.6f+phase*1.6f)+.017f*noise(x*1.3f,z*2.1f+phase*.25f)+.009f*noise(x*7,z*6-phase*.49f);
   for(int j=0;j<3;j++){
     int i=int(floorf(phase))-j;float t=phase-i;
     float d=rad(x-(i*stride+.392f),z-(i&1?-.39f:.39f));
     float u=d-.19f-.8f*t;
     a+=.091f*gauss(u*5.4f)*cosf(u*24)*ease(2.35f,.11f,t)*ease(0,.2f,t);
   }return a;
 }
 void volume(Scene& liquid,Scene& sc){
  for(int j=0;j<=4;j++){
   int idx=int(floorf(phase))-j;float t=phase-idx;V c(idx*stride+.392f,0,(idx&1)?-.39f:.39f);
   if(t<1.58f&&!control){
    float pinch=ease(.81f,1.19f,t),depth=.907f*ease(-.09f,.50f,t)*ease(1.58f,.93f,t);
    float mouth=.366f*ease(-.091f,.213f,t)*ease(1.42f,1.05f,t);
    auto wall=[&](float u,float f){
      float a=u*tau,s=sqrtf(sat(1-sq(f))),r=mouth*s*(1-.935f*pinch*gauss((f-.29f)*6));
      r*=1+.072f*sinf(7*a+f*11)+.041f*sinf(13*a-t*5-f*31)+.031f*sinf(20*a+8*f);
      return c+V(cosf(a)*r*1.18f-.173f*f, .077f-depth*f-.188f*pinch*f,sinf(a)*r*.654f);
    };
    mesh(liquid,61,48,wall,[](float,float){return Ink(0x91fcfb,AIR);});
   }
   for(int i=0;i<77;i++){
     int seed=idx*132+i;
     float start=.27f*randf(seed,14),u=t-start;
     if(u<=0||u>1.69f)continue;
     V d=xz(randf(seed,23)*tau);
     V p=c+d*(.155f+.26f*randf(seed,15)+u*(.22f+.57f*randf(seed,5)));
     p.y=u*(.34f+1.37f*randf(seed,21)-1.19f*u);p.x-=.14f*u;
     float r=.005f+.025f*sq(randf(seed,35));
     if(p.y<-.032f)continue;
     V dir=unit(d*.45f+Y*(.34f+1.37f*randf(seed,21)-2.38f*u));
     Basis b=frame(p,dir);
     ell(sc,b,O,V(r*1.48f,r*.82f,r*.82f),Ink(0x96e0dd,SPRAY),8);
   }
   if(!control)for(int i=0;i<103;i++){
    int seed=idx*123+i;
    float u=t-.36f-.87f*randf(seed,27);if(u<=0||u>2.67f)continue;
    float r=(.005f+.045f*fourth(randf(seed,9)))*ease(2.56f,.81f,u)*ease(0,.21f,u);
    V p=c+V(.277f*signedf(seed,1)-.119f-.18f*u+.094f*sinf(seed+u*6),-.21f-.677f*randf(seed,2)+.38f*u,.218f*signedf(seed,3));
    if(p.y>=.002f)continue;
    sc.ball(p,V(r,r*.88f,r),Ink(0x99cde1,FOAM),7,4);
   }
   // A ridged crown tears apart in the direction of travel.
   if(t<1.15f)for(int i=0;i<15;i++){
    float a=tau*i/15.f,g=(.086f+.215f*randf(i,idx))*ease(0,.184f,t)*ease(1.f,.32f,t);
    V d=xz(a),p=c+d*(.338f+.32f*t);p.y=-.014f;
    V q=p+d*(.098f+.14f*t)+Y*g;
    if(g<.004f)continue;
    mesh(sc,8,7,[&](float u,float v){
      float f=a+.48f*(u-.5f);
      V n=c+xz(f)*(.327f+.32f*t);n.y=-.008f;
      V crest=n+xz(f)*(.094f+.14f*t)+Y*(g*(.23f+.77f*gauss(5*(u-.46f))));
      return arc(n,n+Y*(.057f+.64f*g),crest,v);
    },[](float,float){return Ink(0xdbffff,SPRAY);},false);
    twig(sc,p,p+V(0,g*.71f,0),q,.018f,.006f,Ink(0xc9f6ef,SPRAY),4,6);
    sc.ball(q+.026f*Y,.014f,Ink(0xc9ffff,SPRAY),7,5);
   }
  }
 }
 V sky(V d)const{return mix(rgb(0x5fba9f),rgb(0xfff994),ease(-.2f,.63f,d.y));}
 V surface(Pixel a,const Raster&)const{
   V n=a.n,c=a.ink.color;
   if(a.ink.mat==SPRAY||a.ink.mat==FOAM){
     V tint=a.ink.mat==FOAM?rgb(0x2f9caa):rgb(0x74bab2);
     return tint*(.6f+.33f*n.y)+V(.86f,.99f,1)*(.95f*sq(1-a.nv)+1.52f*shine(dot(n,unit(V(-.44,.87,.53))))+.36f*sat(-n.y));
   }
   if(a.ink.mat==SHINE)return c*1.16f;
   if(a.ink.mat==EYE)return c*(.91f+.26f*n.y);
   float rim=1-a.nv,sp=shine(dot(n,unit(V(-.57,.86,.42))));
   float granule=noise((a.p.x-phase*stride)*86,(a.p.y+a.p.z*.61f)*86);
   V out=c*(V(.35,.49,.53)+V(.47,.45,.31)*sat(.57f+.59f*n.y)+V(.51,.43,.19)*a.l*sat(.31f+a.nd));
   out=out*(1-.43f*a.ao+.096f*granule)+V(.82,.96,.79)*(.21f*sp+.42f*sq(rim)*sat(.34f+n.y));
   if(a.ink.mat==BODY){
    float v=(a.p.y-(.556f+.084f*cosf(tau*(phase+.12f)))+a.p.z*.45f)*34;
    float u=(a.p.x-phase*stride)*34+.5f*(int(floorf(v))&1);
    float g=rad(fract(u)-.5f,fract(v)-.5f);
    out=out*(1.f+.063f*noise(floorf(v),floorf(u))-.11f*ease(.36f,.58f,g))+V(.087f,.099f,.05f)*gauss(g*3.3f);
   }
   if(a.ink.mat==WEB)out+=V(.14f,.16f,.027f)*(.72f+.32f*a.l);
   return mix(out,out*V(.39,.87,1)+V(.01,.095,.15),ease(0,-.32f,a.p.y));
 }
};
Frame trees(Camera cam,int w,int h,float t){
 Scene s;
 for(int i=0;i<42;i++){
  V p(-15+44*randf(i,7),-.33,-3.8f-8*randf(i,9));
  V d(.92f*signedf(i,2),7,0);
  V c=mix(rgb(0x0e3833),rgb(0x499477),randf(i,4));
  twig(s,p,p+d*.64f+Z*.46f,p+d,.16f+.6f*randf(i,5),.14f,c,10,7);
  for(int j=0;j<24;j++){
   int k=i*57+j;V v=p+V(signedf(k,10)*1.5f,5.1f*randf(k,12),signedf(k,11));
   V n=unit(V(signedf(k,8),signedf(k,9),signedf(k,11))),o=orthogonal(n);
   s.oval(v,n*(.32f+.61f*randf(k,2)),o*.15f,cross(o,n)*.054f,Ink(mix(rgb(0x104639),rgb(0xb7dd53),sq(randf(k,6)))),7,4);
  }
 }
 for(int k=0;k<58;k++){
   V p(-10+32*randf(k,42),-.37,-2.22f-3*randf(k,41)),q=p+V(1.6f*signedf(k,39),1.63f+1.74f*randf(k,47),-.54);
   twig(s,p,mix(p,q,.52f)+Y*1.1f,q,.024,.004,0x397534,10,5);
   for(int j=0;j<10;j++){
    V a=arc(p,mix(p,q,.52f)+Y*1.1f,q,j*.094f);
    V v=V((j&1?1.f:-1.f)*(.78f-.046f*j),.15f*signedf(j,k),.27f);
    V b=a+v+Y*(.17f*sinf(k+j+t*2));V c=mix(a,b,.47f)+Y*.15f;
    V col=mix(rgb(0x073831),rgb(0x5aab51),randf(k,j));
    mesh(s,3,6,[&](float u,float x){return arc(a,c,b,x)+unit(cross(v,Z))*(sinf(x*pi)*.28f*(u-.5f));},[&](float,float){return Ink(col);},false);
   }
 }
 for(int i=0;i<28;i++){
   V a(-8+29*randf(i,6),3+randf(i,32),-1.13f-1.86f*randf(i,16));
   V c=a+V(signedf(i,3)*.89f,-1.42f-2.32f*randf(i,65),0);
   V b=mix(a,c,.5f)+X*.76f*signedf(i,38);
   twig(s,a,b,c,.028,.007,0x154430);
   for(int j=0;j<16;j++){
      V root=arc(a,b,c,.03f+j*.062f);
      V d(unit(V((j&1)?-.29f:.38f,-.65f*randf(j,i),.18f)));
      V g=unit(cross(d,Z));float k=randf(i,j);
      V col=rgb(0x368d49);
      if(j>10&&i%5==1)col=mix(rgb(0xe24223),rgb(0xffb524),k);
      s.oval(root+d*.087f,d*.143f,g*.084f,cross(g,d)*.033f,col,9,5);
   }
 }
 Raster r(w,h);r.draw(s,cam,Sun{{},O,10,0,0});Frame f(w,h);
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int i=x+y*w;V ray=raydir(r,x,y);float a=sq(sat(dot(unit(ray),unit(V(-.29,.16,-1)))));
   float light=.76f*powf(a,42);
   if(r.ids[i]<0){f.pix[i]=V(.58,.77,.5)+V(1,.91,.51)*light;continue;}
   float d=1/r.z[i];V c=s.tris[r.ids[i]].ink.color*(.71f+.27f*abs(unit(r.normal[i]).y));
   f.pix[i]=mix(c,rgb(0x599779),ease(7,19,d)*.72f)+V(.96,.94,.53)*(.47f*light);
 }
 f.blur(max(1,w/232));f.blur(max(1,w/362));return f;
}
Frame shoot(int w,int h,float t,int){
 Scene lizard,liquid;
 float step=.273f+10.71f*t+.571f*sinf(tau*t);
 Runner r(lizard,step);r.torso();r.leg(-1);r.leg(1);
 Camera cam;V target=V(r.hip.x-.16f,.394f-.152f*sq(sinf(pi*t)),0);
 cam.look(target+V(.92f-1.54f*t,-target.y+.074f,6.25f),target,51.8f-2.82f*sinf(pi*t),.012f*sinf(t*8));
 River water{step,cam.b.p};water.volume(liquid,lizard);
 Frame canopy=trees(cam,w/2,h/2,t);
 Sun sun{unit(V(-.72,1,-.71)),target,5.81f,1152,.004f};
 Raster animal(w*2,h*2),cavity(w*2,h*2);
 animal.draw(lizard,cam,sun);cavity.draw(liquid,cam,Sun{{},O,10,0,0});
 Negative film(w,h,2);
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   V dir=raydir(animal,2*x,2*y)+(cam.b.x-cam.b.y)*(.5f/animal.focal);
   V p=cam.b.p-dir*(cam.b.p.z/dir.z);
   float h0=0;
   if(abs(p.y)<.24f){
    h0=water.swell(p.x,0);
    for(int j=0;j<4;j++){
     float z=.28f+.3f*j;
     V q=p+dir*(z/dir.z);h0=max(h0,water.swell(q.x,z)-q.y+p.y);
    }
   }
   float line=p.y-h0;
   V col=canopy.bilerp(x*.5f,y*.5f);
   if(line<.04f){
     float x0=p.x-.57f*p.y;
     float f=.61f*noise(x0*.79f,.05f*step)+.24f*noise(x0*4.81f,.5f)+.13f*noise(x0*18,step*.16f);
     V c=mix(rgb(0x033b51),rgb(0x168e91),expf(min(0.f,1.52f*p.y)));
     c+=V(.12,.31,.22)*(.48f+f)*ease(-1.84f,.2f,p.y);
     c+=V(.49,.92,.86)*(.14f*ease(-1.78f,-.12f,p.y)*gauss((f-.34f)*4)+.21f*gauss(line*21.f));
     float fp=noise(76*p.x,76*p.y-1.35f*step);
     c+=V(.26f,.52f,.43f)*ease(.87f,1.f,fp);
     if(line>-.074f){
       float wv=noise(p.x*9.3f+p.y*7,step*.64f);
       V rim=canopy.bilerp((x+wv*51)*.5f,h*.26f+wv*.064f*h);
       c=mix(c,rim*.73f+V(.03,.12,.11),gauss(line*47));
       c+=V(.89,.99,.83)*(.71f*gauss((line+.014f)*144.f)+.49f*gauss((line-.012f)*196));
     }
     col=mix(c,col,ease(.012,.028,line));
   }
   V sum;
   for(int j=0;j<2;j++)for(int i=0;i<2;i++){
    int a=2*x+i,b=2*y+j,k=a+b*animal.w;V v=raydir(animal,a,b),ray=unit(v),c=col;
    if(animal.ids[k]>=0){
      auto &obj=lizard.tris[animal.ids[k]];float z=1/animal.z[k];V n=unit(animal.normal[k]);
      if(dot(n,ray)>0)n=-n;
      V q=cam.b.p+v*z;
      c=water.surface({q,n,ray,obj.ink,z,-dot(n,ray),dot(n,sun.dir),animal.shadow(q+n*.006f),animal.contact(k,z,.125f),k,a,b},animal);
      if(obj.ink.mat==SPRAY&&q.y<.31f)c=mix(col,c,.54f+.45f*sat(1+dot(n,ray)));
      if(obj.ink.mat==SPRAY&&q.y<.04f)c=mix(col,c,ease(-.012f,.024f,q.y));
    }
    if(cavity.z[k]>animal.z[k]&&line<.019f){
     V n=unit(cavity.normal[k]);if(dot(n,ray)>0)n=-n;
     V q=cam.b.p+v/cavity.z[k];float rim=1-sat(-dot(ray,n));
     float s=n3(q*21+Y*step);
     float flash=.23f*shine(dot(n,unit(V(-.61f,.71f,.41f))))+.31f*gauss(n.y*7+s)+.15f*gauss(n.x*9+.44f);
     V glass=mix(rgb(0x04576f),rgb(0x7ffbea),sat(.52f+.52f*n.y+.31f*n.x+.21f*s));
     glass+=V(.78,1,.96)*(flash+.91f*sq(rim)+.24f*sat(-n.y));
     c=mix(c,glass,animal.ids[k]<0?.93f:.29f);
     c+=V(.61f,.79f,.71f)*gauss(line*89);
     
    }
    sum+=c;
   }
   film.f.at(x,y)=sum*.25f;
 }
 return film.print(.23f,.12f,.005f,.67f);
}
}
