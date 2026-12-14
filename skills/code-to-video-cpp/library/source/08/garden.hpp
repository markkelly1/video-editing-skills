// A. A field of sunflowers. A scraping of vermilion becomes a flying beetle.
#pragma once
#include "media.hpp"
namespace garden {
enum {Cloud=1,Leaf,Petal,Grain,Armour,Carapace,Wing,Line,Light,Leading};
struct Paint{
 float drag,lip;
};
struct Ground{
 static constexpr int n=512;
 array<Paint,n*n> p;
 Ground(){
  for(int y=0;y<n;y++)for(int x=0;x<n;x++){
   float u=x*.015f,v=y*.14f;
   float k=v+.36f*noise(u,0)+.46f*noise(.38f*u,.31f*v)+.11f*s(6*u+v);
   float a=noise(u*.4f,k*.33f),b=noise(u*.8f,k*1.59f),d=noise(u*1.7f,k*3.05f);
   float h=.60f*a+.38f*b+.30f*d+.048f*rnd(x,y);
   p[x+n*y]={h+.78f*bell(.63f,.164f,h),0};
  }
  for(int y=0;y<n;y++)for(int x=0;x<n;x++){
   p[x+n*y].lip=clamp((p[x+n*((y+1)&511)].drag-p[x+n*((y+511)&511)].drag)*1.6f,-1.f,1.f);
  }
 }
 Paint operator()(float u,float v)const{
  float x=511.99f*fract(u*.87f),y=511.99f*fract(v*.68f);
  int i=(int)x,j=(int)y;x-=i;y-=j;
  Paint a=p[i+j*n],b=p[((i+1)&511)+j*n],c=p[i+((j+1)&511)*n],d=p[((i+1)&511)+((j+1)&511)*n];
  return {mix(mix(a.drag,b.drag,x),mix(c.drag,d.drag,x),y),mix(mix(a.lip,b.lip,x),mix(c.lip,d.lip,x),y)};
 }
};
void sky(Screen&r){
 r.casts=false;Rng R{2186};
 // The sky is a deep field of short hooked strokes. Their tangents wrap round patches of warm light.
 for(int pass=0;pass<2;pass++)for(int i=0;i<(pass?1480:965);i++){
  float x=R(-13,13),y=R(-13,9),z=-13+(pass?1.1f:.0f)+R(0,.75f);
  float k=sat(.34f+.042f*y+.23f*s(.48f*x+.45f*y)+.32f*R()+.14f*c(y+x));
  V a=mix(col(0x26357d),col(0x2e99bf),sat(k*1.55f));
  a=mix(a,col(0xdaf1bc),sat(2.65f*(k-.61f)));
  a+=V(R(-10,10),R(-9,9),R(-4,4));
  float dir=.38f*s(y*.65f+x*.4f)+.37f*c(.52f*x-.4f*y)+.26f*R(-1,1);
  float l=R(.5f,1.6f)*(pass?1:2.4f),w=R(.10f,.35f)*(pass?1:3.3f);
  float bend=R(-.35f,.35f);
  V d={c(dir),s(dir),0},v={-d.y,d.x,0};
  r.patch(Cloud,5,5,[&](float u,float b){
   float f=u*2-1,g=b*2-1;
   V p=V{x,y,z}+d*(l*f)+v*(w*g*sqr(1-.94f*f*f)+bend*f*f*l)+Z*(.13f*hump(u)*hump(b));
   return Sample{p,a*(1+.09f*s(b*15+i)),u*.39f+i*.21f,b*.12f+i*.31f};
  });
 }
 r.casts=true;
}
void leaf(Screen&r,V root,V tip,V side,float bend,V color,float k){
 V up=unit(cross(tip-root,side));
 if(up.z<0)up=-up;
 r.patch(Leaf,23,13,[&](float u,float v){
  float g=v*2-1;
  float path=u+.04f*sq(g)*s(pi*u);
  float w=powf(max(.00001f,hump(u)),.78f)*(1.22f-.65f*u);
  V p=mix(root,tip,path)+up*(bend*hump(u)-len(side)*abs(g)*w*.31f)+side*(w*(g+.073f*s(9*u+k)+.014f*s(53*u+k)));
  V a=color*(1+.16f*g+.17f*u+.085f*s(23*v+k)+.11f*c(v*33+2*u));
  a=mix(a,col(0xa1bd3e),.32f*bell(.5f,.062f,v));
  return Sample{p,a,u*.46f+k,v*.39f+k*.31f};
 });
}
struct Sunflower{
 V p,n;
 float size;
 int seed;
 bool main;
 Basis axes()const{return {unit(cross(n,Z)),n,unit(cross(cross(n,Z),n))};}
 void draw(Screen&r)const{
  Basis B=axes();auto P=[&](V v){return p+B(v)*size;};
  Rng R{uint32_t(seed)};
  float t=r.t;
  V stalk=p-V{.5f+.2f*s(seed),3.45f,.21f}*size;
  V bend=mix(stalk,p,.6f)+V{-.4f,.28f,-.17f}*size;
  r.pipe(Leaf,[&](float u){return bez(stalk,bend,p,u);},[&](float u){return (.095f+.13f*pow4(u))*size;},col(0x75932d),15,13);
  for(int i=0;i<4;i++){
   float a=i*2.49f+seed;
   V base=bez(stalk,bend,p,.14f+.106f*i);
   V end=base+V{1.9f*c(a),-.27f+R(-.62f,.24f),(1.65f*s(a)-1.14f)}*size;
   V side=unit(cross(end-base,Y+Z))*.5f*size;
   leaf(r,base,end,side,.375f*size,col(i%2?0x788f1c:0x3f7a2d),seed+i*.8f);
  }
  r.ball(Leaf,p-B.y*.135f*size,V(.94f,.28f,.94f)*size,col(0x84901c),B,25);
  float recoil=smooth(.51f,.60f,t)*expf(-6*max(0.f,t-.60f));
  for(int j=0;j<2;j++){
   int count=main?24-j*3:17;
   for(int i=0;i<count;i++){
    float k=i+seed+.55f*j;
    float a=tau*(i+R(-.21f,.21f)+.48f*j)/count;
    float lng=(j?1.38f:1.69f)*R(.77f,1.03f);
    float width=(j?.237f:.254f)*R(.78f,1.30f);
    float tilt=(j?.22f:-.03f)+R(-.18f,.13f)+.14f*c(3*a+.9f);
    float curl=R(-.36f,.05f)+.068f*s(8*t+a+seed)+recoil*.24f*s(t*30+1.2f*a);
    float twist=R(-.21f,.21f);
    float offset=R(-.24f,.24f);
    V d={c(a),0,s(a)},side={-s(a),0,c(a)};
    V orange=mix(col(0xae3e09),col(0xfb880b),R(0,.8f));
    V mid=mix(col(0xf68a00),col(0xffdb17),R(.34f,1));
    V tip=mix(mid,col(0xfff397),R(.16f,.94f));
    r.patch(Petal,main?26:11,main?32:11,[&](float u,float v){
     float g=2*v-1;
     float f=u+.015f*s(k+13*v)*u+.067f*(1-sqr(abs(g)))*pow4(u);
     float w=powf(.001f+hump(u),.51f)*(.805f+.40f*u);
     float ridge=.01f*s(46*v+k+1.4f*u)+.015f*s(v*22+1.7f*k+.93f*u);
     float thick=control?0.f:w*(ridge+.038f*s(pi*v)+.04f*s(4*v)+.020f*s(tau*(6.53f*v+u*.38f+k))+.011f*noise(u*6,v*14));
     float y=-.06f+.043f*j+tilt*hump(u)+curl*sq(u)+.059f*c(8*u+k)*u+
        (twist*g+.045f*g*g)*w+thick;
     V p=d*(.58f+f*lng)+side*(width*w*(g+.13f*s(7*u+k)+.032f*s(18*u+2*k))+offset*u*u)+Y*y;
     V a=mix(mix(orange,mid,smooth(.04f,.49f,f)),tip,smooth(.43f,1,f));
     a*=1+.07f*s(v*29+2*k+1.1f*u)+.13f*ridge+.12f*g;
     return Sample{P(p),a,f*.43f+k,v*.191f+k*.71f};
    });
   }
  }
  r.ball(Grain,p,V(.89f,.445f,.89f)*size,col(0x59200b),B,32);
  // Opposing Fibonacci spirals read right through the spring of the flower.
  int count=main?870:205;
  for(int i=0;i<count;i++){
   float a=i*2.3999632f,rho=.881f*sqr((i+.4f)/count);
   float rad=(main?.032f:.061f)*R(.87f,1.25f);
   V axis={rho*c(a),.445f*sqr(1-sq(rho/.89f)),rho*s(a)};
   V n=unit(axis*V(1,4,1));
   V center=P(axis+n*(rad*.36f));
   V color=mix(col(0x492134),col(0xc65904),smooth(.28f,.87f,rho));
   color=mix(color,col(0xffbb13),smooth(.68f,.81f,rho)*(.46f+.56f*s(.7f*i)));
   color+=V(42,24,4)*R(-.54f,1.2f);
   r.ball(Grain,center,V(rad,rad*1.35f,rad)*size,color,B,main?7:6,rho*.2f);
   if(main && hsh(i,999)>.71f)
    r.ball(Grain,center+B(n)*rad*size*1.26f,V(.017f,.024f,.017f)*size,col(0xf9b91d),B,6);
  }
 }
};
void beetle(Screen&r,V pos,Basis b,float t,float walk,float open,float spread,float lift,Sunflower flower){
 auto P=[&](V q){return pos+b(q);};
 auto orb=[&](V q,V size,V color,int N=20){r.ball(Armour,P(q),size,color,b,N);};
 V ink=col(0x141229),blue=col(0x151050),cream=col(0xfff3b0);
 float tuck=smooth(.57f,.74f,t);
 for(int sign:{-1,1}){
  float h=float(sign);
  for(int i=0;i<3;i++){
   float f=walk*4.2f+i*.5f+(h<0?.5f:0);
   float move=-c(f*tau),raise=s(f*tau)*(smooth(.0f,.09f,walk)*smooth(1,.88f,walk));
   float q=1.f-i;
   V a={.035f+.23f*q,-.035f,.205f*h};
   V knee={a.x+.13f*q+.034f*move,.06f+.023f*move,h*(.38f+.045f*move)};
   V foot={.055f+.385f*q+.061f*move,-.295f-.045f*abs(q),h*(.442f+.023f*move)};
   // Plant the toe on the ellipsoid beneath the seed heads, measured along the local up axis.
   auto F=flower.axes();
   V scale={1/.950f,1/.498f,1/.950f};
   V o=F.local(P(foot)-flower.p)*scale;
   V d=F.local(b.y)*scale;
   float J=dot(o,d),D=dot(d,d),det=J*J-D*(dot(o,o)-1);
   float fix=clamp((sqr(det)-J)/D,-.175f,.111f);
   foot.y+=fix*(1-smooth(.519f,.565f,t))+.098f*max(0.f,raise);

   foot=mix(foot,V{a.x+.04f*q-.15f,-.32f-.085f*s(t*24+i),.35f*h},tuck);
   knee=mix(knee,V{a.x+.063f*q,.012f,.35f*h},tuck);
   V toe=foot+V{.048f*q,-.006f-.055f*tuck,.088f*h*(1-.5f*tuck)};
   r.pipe(Armour,[&](float u){return P(bez(a,mix(a,knee,.56f)+Y*.037f,knee,u));},[&](float u){return .026f+.018f*hump(u);},blue,7,8);
   orb(knee,V(.032f),ink,10);
   r.pipe(Armour,[&](float u){return P(bez(knee,mix(knee,foot,.55f)+h*.035f*Z,foot,u));},[&](float u){return .029f-.013f*u;},ink,7,8);
   r.link(Armour,P(foot),P(toe),.015f,ink);
   orb(toe,V(.038f,.015f,.025f),ink,8);
  }
 }
 orb({0,-.014f,0},{.54f,.175f,.392f},ink,38);
 for(int i=0;i<4;i++)orb({-.425f+.118f*i,.045f,0},{.127f,.113f,.302f+i*.019f},mix(ink,blue,.23f*i),20);
 r.patch(Armour,48,24,[&](float u,float v){
  float d=tau*u,f=pi*(v-.5f);
  V k={c(d)*c(f),s(f),s(d)*c(f)};
  V a=mix(ink,cream,smooth(.83f,.873f,dot(V{k.x,k.y,abs(k.z)},unit(V{.48f,.49f,.69f}))));
  return Sample{P(V{.331f,.083f,0}+V{.261f,.226f,.339f}*k),a,u*.64f,v*.64f};
 },true);
 orb({.528f,.036f,0},{.175f,.159f,.226f},ink,28);
 for(int sign:{-1,1}){
  float h=float(sign);
  
  orb({.594f,.059f,.156f*h},{.08f,.09f,.067f},col(0x070819),20);
  orb({.635f,.104f,.182f*h},V(.027f),col(0xfffce4),10);
  V a={.61f,.143f,.089f*h},m={.785f,.177f,.131f*h};
  V e={.812f+.055f*s(t*21+h),.264f+.03f*c(14*t),h*(.25f+.065f*s(t*25+h))};
  r.pipe(Armour,[&](float f){return P(bez(a,m,e,f));},[&](float f){return .012f-.006f*f;},ink,13,6);
  orb(e,V(.026f,.042f,.026f),blue,12);
  // The two red wing cases pivot independently at the shoulders.
  V hinge={.248f,.102f,.145f*h};
  auto caseP=[&](float u,float v){
   float a=pi*(.26f+.74f*u),d=1.727f*v;
   V k=V{-.089f,.015f,0}+V{.552f*c(a),.453f*s(a)*c(d),h*.46f*s(a)*s(d)};
   k=hinge+rot(rot(k-hinge,Y,h*1.09f*open),Z,-.30f*open);
   k+=Z*(h*.042f*open);
   return P(k);
  };
  r.patch(Carapace,52,43,[&](float u,float v){
   V a=mix(col(0xe70907),col(0xff5410),sat(.53f+.37f*s(4*u)-v*.78f));
   return Sample{caseP(u,v),a,u,v};
  });
  for(float v:{0.f,1.f})r.pipe(Armour,[&](float u){return caseP(u,v);},[&](float u){return .011f;},ink,34,6);
  }
}
void fans(Screen&r,V pos,Basis b,float t,float spread){
 auto P=[&](V q){return pos+b(q);};
 for(int sign:{-1,1}){
  float h=float(sign);
  if(spread>.001f){
   float phase=174*t+sign*.10f;
   float flap=.34f+.54f*s(phase)*smooth(.44f,.55f,t);
   auto fan=[&](float u,float v){
    float w=sqr(hump(u))*(.115f+.114f*u)*spread;
    float f=u*spread;
    V k={-f*(1.10f+.11f*v)+w*(v-.55f),.115f*f+.085f*u*s(phase+2*u),h*(.26f*f+w*(2*v-1))};
    k=rot(k,Z,-flap+u*.28f*s(phase-2));
    k=rot(k,Y,h*(.21f+.20f*c(phase)));
    float clearance=.041f+.076f*s(pi*u);
    k.y+=max(0.f,clearance-k.y)*(1-smooth(.52f,.81f,u));
    return P(V{.098f,.175f,.11f*h}+k);
   };
   r.patch(Wing,23,10,[&](float u,float v){
    V a=mix(col(0xeea663),col(0xfdffe2),.8f*u+.1f*s(17*v));
    return Sample{fan(u,v),a,u,v};
   });
   // The strong costal vein slows with the twisted tip. Give it the
   // amber edge of an oil stroke just as its angular velocity reverses.
   float rate=.54f*c(phase)*smooth(.44f,.55f,t)-.28f*c(phase-2);
   float reversal=bell(0,.275f,rate);
   for(float v:{0.f,.24f,.63f,1.f}){
    bool lead=v==1;
    V pigment=lead?mix(col(0x713624),col(0xffdd84),.84f*reversal):col(0x934b2f);
    r.pipe(lead?Leading:Line,[&](float u){return fan(u,v);},
       [&](float u){return lead?.016f-.007f*u:.007f-.003f*u;},pigment,25,6);
   }
  }
 }
}
void draw(Screen&r){
 float t=r.t;
 float walk=smooth(-.07f,.35f,t),open=smooth(.278f,.463f,t),spread=smooth(.365f,.494f,t);
 float lift=smooth(.518f,.717f,t),rush=smooth(.748f,1.021f,t);
 auto flowerAt=[](float q){
  float rebound=smooth(.51f,.586f,q),jw=max(0.f,q-.57f);
  float spring=rebound*(1.f+.62f*expf(-6*jw)*c(jw*37));
  V pos={-.84f+.06f*s(4*q)+.051f*spring,-.593f-.109f*smooth(-.07f,.35f,q)+.235f*spring,-.06f};
  V n=unit({.092f*s(5*q-.86f),.756f+.052f*spring,.62f});
  return Sunflower{pos,n,1,142,true};
 };
 Sunflower hero=flowerAt(t);
 V pos=hero.p;
 float cam=smooth(0,1,t);
 V eye={-.80f+cam*1.17f,1.4f+.64f*cam,6.49f-.52f*cam};
 V aim={-.49f+.61f*cam+.39f*lift-.3f*rush,-.16f+.18f*cam+.495f*lift-.455f*rush,0};
 r.lens(eye,aim,3.22f+.765f*cam,{-1.22f,1.5f,.45f},7.45f);
 sky(r);
 r.casts=false;
 Rng R{493};
 for(int i=0;i<47;i++){
  float x=R(-8.9f,8.9f),y=R(-3.2f,-1.14f),z=R(-11,-4.52f);
  V base={x,y-4,z},tip={x+R(-3.73f,3.73f),y+R(1,3.07f),z+R(0,1)};
  leaf(r,base,tip,unit(cross(tip-base,Z+X))*R(.36f,1.45f),R(-2.5f,2.5f),mix(col(0x0d493b),col(0x78a137),R()),i);
 }
 for(int i=0;i<8;i++){
  float x=R(-7.5f,7.5f),y=R(-1.85f,1.24f);
  if(abs(x)<2)x+=x>0?1.65f:-2.2f;
  V p={x+.14f*s(5*t+i),y,-10+.82f*i};
  Sunflower{p,unit(V{R(-.61f,.62f),R(.15f,.78f),.74f}),R(.27f,.65f),523+i*147,false}.draw(r);
 }
 r.casts=true;
 Sunflower{{3.87f-.27f*s(4*t+1),-.99f+.14f*c(3*t),-2.61f},unit(V{-.53f,.27f,.69f}),.86f,471,false}.draw(r);
 hero.draw(r);
 Basis h=hero.axes();
 float dx=mix(-.482f,.194f,walk),dz=mix(.28f,-.065f,walk);
 float dy=.445f*sqr(1-(sq(dx)+sq(dz))/.79f);
 V localNormal=unit(V{dx,4*dy,dz});
 V up=h(localNormal);
 V right=unit(cross(h.x,up));
 Basis body={cross(up,right),up,right};
 float yaw=-.22f+.39f*s(4*t-.62f)-1.19f*lift+.61f*rush;
 body=body.turn(up,yaw);
 body=body.turn(body.z,.052f*s(19*walk)+.117f*open+.13f*lift);
 body=body.turn(body.x,-.47f*lift+.23f*s(22*t)*lift);
 body=body.turn(body.z,.233f*lift);
 
 V home=pos+h({dx,dy,dz})+up*(.246f+.015f*c(26*walk)+.017f*open-.074f*bell(.50f,.029f,t));
 V end={.71f+.16f*c(t*16)+rush*2.45f, .875f+.122f*s(23*t)+rush*.51f,1.08f+2.96f*rush};
 V center=mix(home,end,lift)+V(-.16f,.21f,.12f)*hump(lift);
 beetle(r,center,body,t,walk,open,spread,lift,hero);
 // The load comes off the stalk. Florets kick little crumbs of impasto into the light.
 for(int i=0;i<98;i++){
  // Every crumb keeps its own launch conditions even while earlier
  // grains are still on the flower. Sample the full row before culling.
  float release=R(.521f,.611f),elapsed=t-release;
  float a=R(0,tau),rad=R(.18f,.77f);
  V vel=V{R(-4.1f,4.2f),R(2.9f,10.3f),R(-2.85f,4.42f)};
  float size=R(.008f,.035f);
  V dust=mix(col(0xf5a103),col(0xffed6e),R());
  if(elapsed<=0)continue;
  Sunflower start=flowerAt(release);Basis g=start.axes();
  V pt=start.p+g(V{c(a)*rad,.45f*sqr(1-sq(rad/.88f)),s(a)*rad});
  pt+=elapsed*vel-Y*(27.3f*sq(elapsed));
  r.ball(Grain,pt,V(size,size*1.43f,size),dust,g.turn(g.z,elapsed*21+i),7);
 }
 static Ground ground;
 // Resolve the nearest transparent surface in each exposure before
 // accumulating it. A vein can now cover its own membrane, even when
 // the far wing was submitted first. The shell and legs remain sharp.
 struct Blur{V color;float opacity=0;float z;int layer=-1;};
 struct Deposit{int i;V pigment;float opacity;};
 vector<Deposit> pass;
 vector<Blur> exposure;
 if(spread>.001f){
  exposure.resize(r.W*r.H);
  r.casts=false;
  constexpr int N=20;
  for(int j=0;j<N;j++){
   r.expose=[&](int i,const Hit& f){
    Blur& pixel=exposure[i];
    if(pixel.layer>=0 && pixel.z<=f.z)return;
    if(pixel.layer<0){pixel.layer=int(pass.size());pass.emplace_back();}
    pixel.z=f.z;
    float a=(f.id==Leading?.975f:f.id==Line?.802f:.606f)/N;
    float gloss=.17f+.52f*abs(dot(unit(f.n),r.light));
    V pigment=f.a*(.76f+.34f*gloss)+V(21,24,43)*gloss;
    pass[pixel.layer]={i,pigment*a,a};
   };
   float q=t+((j+.5f)/N-.5f)*.807f/143;
   fans(r,center,body,q,smooth(.365f,.494f,q));
   for(auto& d:pass){
    Blur& pixel=exposure[d.i];
    pixel.color+=d.pigment;pixel.opacity+=d.opacity;pixel.layer=-1;
   }
   pass.clear();
  }
  r.expose=nullptr;
  r.develop=[&](int i,V a){return a*(1-exposure[i].opacity)+exposure[i].color;};
 }
 
 V H=unit(r.light+r.view.z);
 r.print([&](const Hit& f,V n,V p,V dir,int i,int x,int y){
  if(!f.id)return col(0x408eb6);
  V a=f.a;
  Paint m=control?Paint{0,0}:ground(f.u,f.v);
  if(f.id==Cloud)return a*(.96f+.223f*m.drag+.097f*m.lip)+V(31,37,24)*pow4(sat(dot(H,n)));
  if(f.id==Carapace){
   float d=4;
   for(V v: {V(.18f,.47f,.157f),V(.424f,.216f,.126f),V(.53f,.72f,.134f),V(.71f,.19f,.080f)}){
    d=min(d,(sq(1.37f*(f.u-v.x))+sq(f.v-v.y))/sq(v.z));
   }
   float z=smooth(.941f,1.077f,d+m.drag*.079f);
   a=mix(col(0x130e24),a,z);
  }
  float l=dot(n,r.light);
  float sh=(p.z<-3.7f)?1:r.shadow(p,.010f+.012f*(1-abs(l)));
  float da=r.cavity(i,r.F/(f.z*3.2f));
  float g=sat(l*.66f+.34f)*sh;
  float edge=pow4(1-sat(-dot(n,unit(dir))));
  float shine=pow4(pow4(sat(dot(n,H)+.039f*m.lip)));
  float pigment=(f.id==Carapace||f.id==Armour)?.72f:1.f;
  V shade=mix(V(.625f,.47f,.61f),V(1.18f,1.10f,.93f),g);
  V color=a*shade*(1+(.236f*m.drag+.145f*m.lip)*pigment)+V(8,10,39)*(1-g);
  if(f.id==Wing)color+=V(20,20,23)*(.84f+m.drag);
  color+=V(133,133,116)*sh*(shine*(f.id==Carapace?.84f:.33f)+.223f*pow4(sat(m.lip))*g);
  color+=V(60,69,88)*edge*.75f;
  color*=1-.345f*da;
  float far=smooth(6.77f,14.27f,f.z);
  return mix(color,col(0x3a8594),far*.413f);
 },2.75f);
}
}
