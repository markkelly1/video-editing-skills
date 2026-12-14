#pragma once
namespace tracer {
enum {FILM=20,TEST,CILIUM,POD,FAR};
constexpr int NX=204,NY=138,STRIDE=NX+1;
constexpr float RX=3.59f,RY=2.29f;
V flat(float u,float v){
  float x=(2*u-1),y=(2*v-1);
  // Square in the centre, smooth elliptical boundary with 27 flutes.
  float a=atan2f(y,x),r=sqrtf(x*x+y*y),m=max(abs(x),abs(y));
  float relief=1+.032f*cosf(27*a)+.034f*cosf(5*a-.7f)+.017f*sin(11*a);
  float g=mix(1.f,m*relief/max(r,.0001f),s(.55f,1,m));
  return {RX*x*g,RY*y*g,0};
}
float boundary(V p){
  // A folded septum in material space. Two neighbouring lobes share a short isthmus.
  float x=(p.x+.083f*p.y)/1.65f,y=(p.y-.092f*p.x)/.954f;
  float a=atan2f(y,x),r=sqrtf(x*x+y*y);
  float petals=pow4(sat(.5f+.5f*cosf(14*a+.46f*sin(3*a))));
  float base=.957f-.745f*bell(x/.195f)+.043f*cosf(8*a)+.027f*sin(3*a)-.251f*petals;
  return r-base+.018f*noise2(14*x,17*y)+.041f*noise2(6*x,7*y);
}
struct Diffusion{
  int tick=-1;
  struct Edges {int l,r,u,d,a,b;};
  vector<V> pos;
  vector<Edges> E;
  vector<float> q,scratch;
  vector<unsigned char> phase;
  Diffusion(){
     int size=(NX+1)*(NY+1);
     pos.resize(size);E.resize(size);q.assign(size,1.f);scratch=q;phase.resize(size);
     for(int y=0;y<=NY;y++)for(int x=0;x<=NX;x++){
       int k=x+y*STRIDE;V p=pos[k]=flat(float(x)/NX,float(y)/NY);
       phase[k]=!control&&boundary(p)<0;
     }
     // The two diagonal neighbours use the same triangulation as Stage::grid.
     for(int y=1;y<NY;y++)for(int x=1;x<NX;x++){
       int k=x+y*STRIDE;
       auto link=[&](int e){return phase[k]==phase[k+e]?k+e:k;};
       E[k]={link(-1),link(1),link(-STRIDE),link(STRIDE),link(1-STRIDE),link(STRIDE-1)};
     }
  }
  void advance(int t){
   if(t<tick){tick=-1;fill(q.begin(),q.end(),1.f);scratch=q;}
   while(tick<t){
     tick++;
     if(tick<20)continue;
     for(int j=0;j<20;j++){
       for(int y=1;y<NY;y++)for(int x=1;x<NX;x++){
         int k=x+y*STRIDE;auto e=E[k];
         scratch[k]=q[k]*.20f+.174f*(q[e.l]+q[e.r]+q[e.u]+q[e.d])+.052f*(q[e.a]+q[e.b]);
       }
       swap(q,scratch);
     }
     if(tick<=31){
       float edge=mix(-2.24f,2.27f,float(tick-19)/12);
       for(int k=0;k<int(q.size());k++){
         V p=pos[k];
         float bleach=s(-2.237f,-2.196f,p.x)*s(2.235f,2.18f,p.x)*s(1.242f,1.193f,abs(p.y))*s(edge+.046f,edge-.038f,p.x);
         q[k]*=1-.981f*bleach;
       }
     }
   }
  }
};
struct Colony {
 Stage&A;Diffusion& D;float f,t,edge,flash;
 Colony(Stage& a,Diffusion& d):A(a),D(d),f(a.frame),t(f/143.f),edge(mix(-2.24f,2.27f,(f-19)/12)),flash(pulse(16,20,31,35,f)){}
 V skin(V p)const{
   float x=p.x,y=p.y,a=atan2f(y/RY,x/RX),r=sqrtf(sq(x/RX)+sq(y/RY));
   float wave=.16f*sinf(2.37f*x-3.4f*t+.56f*sinf(5*y))+.22f*sinf(2.1f*y+4.5f*t+.55f*x);
   float drag=s(.55f,.99f,r)*(.13f*sinf(27*a+3.1f*r)+.12f*sinf(9*a+4*t));
   float ripple=s(19,24,f)*expf(-max(0.f,f-31)*.064f)*.118f*sinf(r*21-(f-19)*.56f);
   return V{x,y,.16f*(1-r*r)+.51f*wave+drag+ripple+.023f*noise2(x*3,y*3)};
 }
 V rim(float a,float radial=1)const{
   float q=radial*(1+.032f*cosf(27*a)+.034f*cosf(5*a-.7f)+.017f*sin(11*a));
   return skin({RX*q*cosf(a),RY*q*sinf(a),0});
 }
 void shell(){
    A.grid(TEST,612,30,[&](float u,float v){
       float a=tau*u,b=tau*v;
       V p=rim(a),C{cosf(a),sinf(a),0};
       float scale=.13f+.044f*cosf(a*27);
       return Vertex{p+C*(cosf(b)*scale)+Z*(sinf(b)*scale),rgb(0xe34567),V{a,b,scale}};
    },true,true);
    for(int j=0;j<27;j++){
      float a=tau*j/27;
      V B=norm(V{cosf(a)/RX,sinf(a)/RY,0}),P=rim(a),T=cross(Z,B);
      M M0{T,B,Z};float u=rnd(j*113);
      V col=mix(rgb(0xfa487e),rgb(0xf7884b),u);
      A.ell(POD,P+B*.061f+Z*.067f,V{.209f,.305f,.168f},col,M0,22,.12f);
      // Porous guard cells and parallel collagen bundles issue from each scallop.
      for(int h=-2;h<=2;h++){
        V q=P+B*(.12f-.03f*abs(h))+T*(h*.063f)+Z*(.223f-.015f*abs(h));
        A.ring(CILIUM,q,M0,.022f,.008f,rgb(0xff8d74),12,5);
        A.ell(MATTE,q-Z*.004f,gray(.017f),rgb(0x381b43),{},8);
      }
      for(int i=-6;i<=6;i++){
        float b=a+.0097f*i,len=.18f+.26f*rnd(j*33+i+8);
        V root=rim(b,.992f)+Z*.067f;
        V tip=rim(b,.78f-.07f*rnd(i*97));
        A.loft(CILIUM,20,5,[&](float v){
          V z=mix(root,tip,v);z+=T*(v*(.061f*sinf(6*v+4*t+13*a)+.071f*sinf(3.3f*v+3*i+5.2f*a+2*t)));z=skin(z)+Z*(.065f*(1-v)+.015f);
          return Vertex{z,mix(col,rgb(0x2beb95),s(0,1,v)),gray(.002f+.019f*sq(1-v)+.014f*bell((v-.94f)*27.f))};
        },Y);
        V beg=rim(b,1.021f);
        V c=beg+B*(len+.16f)+T*(.104f*sinf(4*t+8*a+i*.6f)+.045f*i)+Z*(.16f*bipolar(19*i+j*31));
        A.tube(CILIUM,12,5,[&](float v){
          return bez(beg,beg+B*.25f+T*(.057f*i),c,v);
        },col,.018f,.004f);
        if(i%3==0)A.ell(POD,c,V{.027f,.044f,.023f},col,M0,9);
      }
    }
 }
 void neighbours(){
   for(int i=0;i<31;i++){
     float a=tau*rnd(i*107),r=2.1f+3*rnd(i*11);
     V p{r*1.32f*cosf(a),r*sinf(a),-1.4f-3.8f*rnd(i*17)};
     float size=.17f+.73f*rnd(15*i+8);
     M m=rz(a+t*.24f)*rx(bipolar(i*101));
     V q=mix(rgb(0x71406c),rgb(0x155865),rnd(i*121));
     A.ell(FAR,p,V{1,.61f,.25f}*size,q,m,18,.18f);
     for(int k=0;k<3;k++)A.ring(FAR,p+Z*(size*.12f),m,size*(.42f+.19f*k),size*.031f,q*1.65f);
   }
 }
 V tracerLight(Hit h){
    auto [m,p,n,v,c,q,z,x,y]=h;
    float rim=pow4(1-sat(dot(v,n)));
    if(m==FAR)return c*(.28f+.41f*rim);
    if(m==FILM){
      float u=q.x,w=q.y,concentration=sat(c.x);
      // A vascular microtexture travels with the membrane through the exposure.
      if(!control&&c.y>.0001f&&c.y<.9999f){
        float inside=c.z/c.y,outside=(c.x-c.z)/(1-c.y);
        concentration=sat(mix(inside,outside,s(-.015f,.015f,boundary(q))));
      }
      float uu=u+.054f*sinf(8*w+1.3f*sinf(4*u)),ww=w+.064f*sinf(6*u+cosf(w*5));
      float ca=noise2(uu*8.45f,ww*8.45f),ce=noise2(uu*4.3f,ww*4.3f);
      float sub=noise2(uu*32.7f,ww*32.7f),grain=noise2(u*82,w*82);
      float filaments=bell((ca+.22f*sub)*6.f);
      float lipid=s(.3f,.78f,sub+.36f*grain);
      float wrinkle=sin(136*w+4.6f*ca+2.3f*ce+27*u+.5f*sub);
      V basis=mix(V{7,142,161},V{124,255,98},sat(.56f+.33f*ce+.22f*ca+.29f*n.y));
      float angle=sat(dot(n,norm(V{-.24f,.65f,.62f})));
      float dye=(1-expf(-2.63f*concentration))/.928f;
      V emission=basis*(.72f+.23f*angle+.127f*filaments+.053f*wrinkle+.085f*grain-.28f*lipid);
      emission+=V{89,115,64}*(s(.49f,.91f,ca+.46f*sub+.09f*grain)*(.6f+.4f*ce)+.16f*filaments);
      float folds=.5f+.5f*sinf(24*ww+7*uu+.92f*ca+1.6f*ce+1.94f*t);
      V base=V{12,6,28}*(1+.18f*sub+.32f*ca)+V{29,7,44}*(lipid+.24f*filaments);
      base+=V{29,9,36}*(sq(folds)*(.42f+.18f*ca)+.67f*ce+.29f*ca)*sq(1-dye);
      float r=sqrtf(sq(u/RX)+sq(w/RY));
      V ans=base+emission*dye*(1-.53f*s(.71f,1.f,r));
      float band=s(1.26f,1.215f,abs(w))*s(2.27f,2.22f,abs(u));
      float burn=bell((u-edge)*19.f);
      float pump=flash*band;
      ans+=V{1.1f,.47f,1.45f}*(pump*(465*burn+78*bell((u-edge)*3.6f)));
      ans+=V{93,9,53}*(pump*s(edge-.3f,edge,u)*s(edge+.27f,edge,u));
      return ans;
    }
    float sh=A.shade(p,n),occ=A.ao(x,y,n,z);
    V q0=mix(c,V{253,111,68},.29f);
    float bumps=noise(q*21.f)+.36f*noise(q*71.f);
    V ans=q0*((.42f+.55f*sat(dot(n,A.lamp))*sh+.13f*bumps+.61f*rim)*occ);
    if(m==CILIUM)ans=c*(.78f+.5f*rim+.32f*sat(dot(n,A.lamp)));
    if(m==POD)ans+=V{67,22,13}*s(.18f,.61f,bumps);
    return ans;
 }
 void shoot(){
   D.advance(int(f));
   float zoom=s(15,130,f);
   V mid={-.083f*sinf(t*4),.04f,.13f};
   V eye=mid+V{-1.94f+3.4f*t,-5.72f+4.17f*zoom,9.11f};
   A.view(eye,mid,9.83f-3.09f*zoom,mid,57,.097f-.223f*t);
   A.keep=.51f; A.sun({-.74f,.51f,.98f},mid,10.4f);
   A.bloom=.129f+.09f*flash;A.vignette=.69f;
   A.grid(FILM,NX,NY,[&](float u,float v){
     int id=roundf(u*NX)+int(roundf(v*NY))*STRIDE;V p=D.pos[id];
     return Vertex{skin(p),V{D.q[id],float(D.phase[id]),D.q[id]*D.phase[id]},p};
   });
   shell();neighbours();
   A.expose([&](Hit h){return tracerLight(h);},[&](int x,int y){
      return V{8,5,21}+V{13,9,26}*(.48f+.4f*noise2(5.f*x/A.w,5.f*y/A.h));
   });
   A.develop();A.write(2.6f);
 }
};
}
void shoot_c(Stage& A){static tracer::Diffusion D;tracer::Colony(A,D).shoot();}
