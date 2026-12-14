#pragma once
namespace soap {
using namespace liquid;
enum {FILM=20, BRIDGE, GLINT, DROPLET};
constexpr float radius=1.459f;
struct Neck {
  static constexpr int N=96;
  array<float,N+1> r;
  float L;
  Neck(float span,float pinch):L(span){
    // Seed the stable branch and relax its meridian against frustum areas. The polygonal
    // circumferences come from the same 214-sided wire as the triangulated film.
    float c=.551f*radius,b=radius,half=min(span,.6625f*radius);
    for(int j=0;j<22;j++){
       float a=(b+c)*.5f;
       if(a*coshf(half/a)>radius)b=a;else c=a;
    }
    for(int i=0;i<=N;i++){
       float x=i/float(N);
       r[i]=mix(b*coshf(x*half/b),radius*(.012f+.988f*(x*x*x)),pinch);
    }
    float dx=L/N;
    for(int n=0;n<260;n++){
      array<float,N+1> next=r;
      for(int i=1;i<N;i++){
        auto slope=[&](float near){
          float u=r[i]-near,l=sqrtf(dx*dx+u*u);
          return l+(r[i]+near)*u/l;
        };
        next[i]=max(r[0],r[i]-.186f*dx*(slope(r[i-1])+slope(r[i+1]))/max(.08f,2*r[i]));
      }
      r=next;
    }
  }
  float radiusAt(float u)const{
    float s=u*N;int a=min(N-1,int(s));return mix(r[a],r[a+1],s-a);
  }
};
struct Lab {
 Stage&A;float f,t,separate,L,snap,pinch;Neck neck;
 Lab(Stage& a):A(a),f(a.frame),t(f/143.f),separate(s(4,107,f)),L(.397f+.583f*s(2,80,f)+.626f*s(72,117,f)+.29f*s(99,143,f)),snap(f-99),
   pinch(s(72,99,f)*s(75,98,f)),neck(L,pinch){}
 V axis(float angle)const{return {0,cosf(angle),sinf(angle)};}
 V fixture(V p)const{return rz(-.084f+.131f*t)*p;}
 void hoops(){
   V copper=rgb(0xdd9755),rim=rgb(0xf2bf73);
   for(int j:{-1,1}){
      V origin=fixture(X*(j*L));V dir=fixture(X*j);
      M Q=rz(-.084f+.131f*t);
      A.ring(METAL,origin,Q*ry(pi*.5f),radius,.042f,copper,214,16);
      for(int i=0;i<2;i++){
        A.ring(GOLD,origin+dir*(i?.021f:-.021f),Q*ry(pi*.5f),radius+.024f,.011f,rim,214,8);
      }
      // The holder is bent from two pieces of the same round wire and brazed into a ferrule.
      for(int k:{-1,1}){
        V start=origin+Q*(axis(-pi*.822f+k*.143f)*radius);
        V end=origin+dir*.84f+Q*axis(-pi*.822f)*radius;
        A.tube(GOLD,56,12,[&](float u){return bez(start,start+dir*.61f,end-dir*.36f,end,u);},copper,.039f,.061f);
        A.ell(METAL,start,gray(.066f),rim,Q,14,.053f);
      }
      V seat=origin+Q*axis(-pi*.822f)*radius;
      A.disc(METAL,seat+dir*.791f,dir,.125f,.756f,copper,34,.023f);
      for(int k=0;k<10;k++)A.ring(METAL,seat+dir*(.916f+k*.038f),orient(dir),.123f,.009f,k%2?rim:rgb(0x76513b),32,6);
      A.disc(METAL,seat+dir*1.42f,dir,.159f,12.8f,rgb(0x41686c),40,.033f);
      for(float x:{1.457f,1.527f,1.614f})A.ring(GOLD,seat+dir*x,orient(dir),.16f,.018f,rim);
      for(int i=0;i<43;i++){
        float a=tau*rnd((j+3)*i*57+411);
        float size=.014f+.044f*pow4(rnd(i*118+j));
        V p=origin+Q*axis(a)*(radius-.021f)-Y*size*.386f;
        A.ell(DROPLET,p,V{1,1.44f,.98f}*size,gray(1),Q,9);
      }
    }
 }
 void laboratory(){
   // Baffle the tray and keep long, distant mullions beyond the depth of field.
   A.grid(BRIDGE,56,16,[&](float u,float v){return Vertex{{48*u-24,19*v-9.5f,-6.42f},gray(1),{}};});
   A.grid(BRIDGE,48,26,[&](float u,float v){return Vertex{{28*u-14,-2.296f,21*v-10.5f},gray(1),{}};});
   for(int i=-12;i<=12;i++){
     float x=2.21f*i;
     A.block(BRIGHT,{x+.51f,.76f,-5.84f},{.12f,9.4f,.103f},V{40,67,77},.021f);
     if(i%2==0){
       for(int j=0;j<3;j++){
          V p{x+.87f+j*.26f,-.67f+.91f*sin(3.11f*x+.61f*j),-5.3f};
          A.ell(BRIGHT,p,gray(.142f-.024f*j),V{129,64,27});
       }
     }
   }
 }
 void burst(){
    if(snap<=0)return;
    for(int i=0;i<69;i++){
      float flight=snap*.0416667f;int side=i%2==0?-1:1;
      float a=tau*rnd(17*i);
      float radial=(.66f+1.84f*rnd(318*i))*flight;
      V p=axis(a)*radial+X*side*(.309f*rnd(754*i)+(.7f+4.2f*rnd(i*139))*flight);
      p.y-=3.37f*flight*flight;
      float r=.005f+.026f*sq(rnd(i*58));
      if(p.y<-2.2f)continue;
      A.ell(DROPLET,fixture(p),V{1.29f,1,1}*r,gray(1),{},9);
    }
 }
 V room(V d)const{
    float u=atan2f(d.x,d.z),v=d.y;
    float strip=s(.087f,.013f,abs(cosf(3*u+.36f*v)));
    float atrium=s(.5f,.69f,v)*(.68f+.31f*cosf(5*u))+s(.39f,.14f,abs(d.x+.63f))*s(.18f,.44f,d.z)*.45f;
    float sky=s(.33f,.0f,abs(d.y+.3f*d.x-.34f))*s(.75f,-.1f,d.z);
    float frame=s(.047f,.006f,abs(v-.18f+.12f*d.z));
    float bulb=pow16(sat(dot(d,norm(V{.71f,-.11f,.72f}))));
    return V{58,56,69}+V{138,144,159}*(.31f+.36f*sat(.5f+v)+.49f*sky+.93f*atrium)+
      V{193,221,234}*(.77f*strip+.41f*frame)+V{162,122,78}*(2*bulb+.43f*sat(-v));
 }
 V rainbowLayer(float thickness,float cosine)const{
    // The second reflection takes a double pass through the wedge. Sample three wavelength bands.
    float path=4*pi*1.334f*thickness*sqrtf(max(.01f,1-(1-cosine*cosine)/sq(1.334f)));
    auto lobe=[&](float nm){return .5f-.5f*cosf(path/nm);};
    return V{lobe(646)*.74f+lobe(603)*.26f,lobe(541)*.81f+lobe(512)*.19f,lobe(457)*.81f+lobe(421)*.19f};
 }
 V lamp(Hit h){
    auto [m,p,n,v,c,q,z,x,y]=h;
    if(m==BRIDGE){
      if(p.y<-2.21f&&p.z>-6.1f){
        float ripple=noise2(2.6f*p.x,9*p.z-.31f*t);
        return V{5,12,18}+V{12,31,33}*bell((p.z+.7f)*.46f)
         +V{33,24,16}*(.82f+.19f*ripple)*bell((abs(p.x)-L)*2.63f);
      }
      float a=bell((p.x+3.03f)*.161f)*bell((p.y-1.09f)*.55f);
      return V{5,10,19}+V{11,31,32}*a+V{18,13,14}*(.5f+.5f*noise2(p.x*.41f,p.y*.63f));
    }
    if(m==DROPLET){
      float front=pow4(1-sat(dot(v,n)));
      V band=rainbowLayer(289+80*p.y,sat(dot(v,n)));
      return room(reflect(-v,n))*(band*(.32f+.74f*front)+gray(.18f))+V{27,43,62};
    }
    if(m==BRIGHT)return c;
    return A.surface(h,.052f);
 }
 V film(Hit h,Plate& bg,bool rear){
    auto [m,p,n,v,c,q,z,x,y]=h;
    float rim=sat(c.x),u=q.x,b=q.y,w=q.z;
    float high=dot(p,Y)/radius;
    // Drainage carries more material into the lower fringe. Two advected eddies shear
    // the thickness field while all interference colours follow the optical path.
    float f0=.037f*f;
    float x0=u+.12f*sinf(2.67f*b+.23f*f0)+.154f*w;
    float y0=b+.14f*sinf(5*u-.3f*f0)+.053f*w;
    auto vortex=[&](float x,float y,float d,float strength){
      float dx=x0-x,dy=y0-y;
      float angle=strength*expf(-(dx*dx+dy*dy)/(d*d));
      x0=x+dx*cosf(angle)-dy*sinf(angle);
      y0=y+dx*sinf(angle)+dy*cosf(angle);
    };
    vortex(-.52f,.067f+.083f*sinf(f0),.388f,3.73f+.46f*sinf(f0));
    vortex(.52f,.243f-.126f*cosf(f0),.371f,-4.88f-.67f*sinf(.76f*f0));
    vortex(.21f,-.425f,.292f,2.87f-.43f*cosf(f0));
    float n0=noise2(1.86f*x0+.15f*f0,1.37f*y0+.32f*f0);
    float n1=noise2(3.91f*x0+.94f*n0,4.67f*y0+.56f*n0+.27f*f0);
    float eddy=n0+.29f*n1;
    float lens=cosf(5.5f*w+1.2f*eddy+7.7f*b-f0);
    float wrinkled=y0+.082f*eddy+.043f*sin(7*x0+1.27f*y0+1.1f*f0);
    float fine=sin(42*wrinkled+4.8f*x0+.72f*f0)+.58f*sin(109*wrinkled+10.71f*x0+.89f*f0);
    float thickness=647-439*y0+128*eddy+36*lens+178*rim+21*sinf(18*y0+3*x0+eddy*3-.61f*f0)+10.7f*fine;
    thickness*=1-.12f*t;
    thickness-=111*pinch*bell(p.x*.97f);
    thickness+=snap>=0?62.f*sinf(3.74f*x0+4.83f*y0+.47f*snap)*expf(-snap*.036f):0;
    float cosine=sat(dot(v,n)),glance=pow4(1-cosine);
    V band=rainbowLayer(thickness,cosine);
    V r=reflect(-v,n),reflection=room(r),under=bg.background[bg.index(h)];
    float travel=rear?mix(.54f,.97f,s(102,119,f)):.94f;
    float window=s(.24f,.16f,abs(r.x+.19f*r.y+.496f))*s(.34f,.26f,abs(r.y-.31f))*s(.25f,.43f,r.z);
    float shine=pow16(pow4(sat(dot(r,norm(V{-.62f,.57f,.52f})))));
    V hue=band*(.649f+.66f*glance)+gray(.009f+.12f*glance);
    float loss=rear?.31f:.57f;
    return under*(gray(1.f)-band*loss)*(.96f-.39f*glance)+
       reflection*hue*travel+V{276,257,227}*(shine*travel)+V{77,101,124}*(rim*.28f)+V{82,96,108}*(window*travel)+V{18,22,21}*band*glance;
 }
 void skin(int side){
    float rebound=max(0.f,snap);
    A.grid(FILM,214,Neck::N,[&](float u,float v){
      float a=tau*u;
      float x=L*v,r=neck.radiusAt(v);
      if(control&&snap<0)r=mix(radius,r,s(96,99,f));
      float wave=sin(5*a+.066f*f)+.52f*cosf(3*a+.114f*f);
      if(snap<0){
        float nudge=.011f*wave*v*(1-v)*4;
        if(!control)r+=nudge*r;
      }else{
        // Release the central vertex from the shared neck. The two boundaries stay pinned.
        float k=s(0,11,snap),edge=1-v*v;
        r=radius*v;
        float sag=(1-powf(max(.00001f,v),.338f))*(1-k);
        float pulse=expf(-max(0.f,snap-9)*.092f)*s(6,11,snap)*sinf((snap-9)*.54f);
        float ripple=sin(16*v-.68f*snap+wave*.45f)*expf(-.076f*snap)*.082f*s(0,5,snap);
        x=L*(1-sag)+edge*(.29f*pulse+ripple*v);
      }
      float rim=bell((1-v)*18);
      V local=X*(side*x)+axis(a)*r;
      float tex=snap<0?v:mix(powf(max(0.f,v),.338f),v,s(0,13,snap));
      return Vertex{fixture(local),V{rim,float(side),0},V{side*tex,cosf(a)*r/radius,sinf(a)*r/radius}};
    },true);
 }
 void render(){
    float approach=s(3,95,f),open=s(100,143,f);
    V center{0,.046f,0};
    V eye=center+V{4.84f-2.66f*approach+4.16f*open,1.36f-.94f*approach+1.31f*open,7.849f-.419f*open};
    A.view(eye,center,6.66f+.5f*approach+.621f*open,center,58,.043f-.087f*t);
    A.keep=1.969f;A.sun({-.38f,.73f,.81f},center,8.48f);A.bloom=.133f;A.vignette=.44f;
    laboratory();hoops();burst();
    A.expose([&](Hit h){return lamp(h);},[&](int x,int y){return V{9,12,25};});
    A.develop();
    // Split the back-facing surface away from its mates so both faces contribute through the film.
    for(bool rear:{true,false}){
      Plate bg(A);skin(-1);skin(1);
      A.faces.erase(remove_if(A.faces.begin(),A.faces.end(),[&](Face q){
         auto a=A.verts[q.a];V n=cross(A.verts[q.b].p-a.p,A.verts[q.c].p-a.p);
         bool back=dot(A.cam.eye-a.p,n)*a.col.y<0;
         return back!=rear;
      }),A.faces.end());
      bg.overlay([&](Hit h){return film(h,bg,rear);});
    }
    A.write();
 }
};
}
void shoot_d(Stage&A){soap::Lab(A).render();}
