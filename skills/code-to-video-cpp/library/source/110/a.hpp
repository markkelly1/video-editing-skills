#pragma once
namespace mask {
enum {BISQUE=21,FILIGREE,VELVET,PADDING,MOTOR};
constexpr float base=-2.06f,standoff=5.2f,pitch=.156f,H=1.67f;
float width(float y){
    return (1.276f+.151f*y+.057f*bell((y+.38f)/.43f))*sqrtf(max(.00001f,1-sq(y/H)));
}
float mouth(float x){return -.788f+.245f*sq(x/.62f);}
float lid(float x){return .329f+.158f*(abs(x)-.577f);}
float socket(float x,float y){
    float u=(abs(x)-.567f)/.397f,v=(y-lid(x))/.166f;
    return sq(u)+powf(abs(v),1.36f);
}
float scar(float x,float y){
    float u=x-.661f,v=y+.404f;
    return expf(-sq((u-.28f*v)/.384f)-sq(v/.508f));
}
V face(float x,float y,float damage){
    float u=abs(x),m=mouth(x),t=y-m;
    float shell=sqrtf(max(.00001f,(1-sq(x/width(y)))*(1-sq(y/H))));
    float z=.834f*shell-.221f-.089f*bell((y+.9f)*2.53f);
    // High zygoma, orbital hollow, brow ridge, bridge with a rounded tip and two alae.
    z+=.211f*bell((u-.718f)/.347f)*bell((y+.137f)/.25f)
       -.166f*bell((u-.56f)/.407f)*bell((y-.271f)/.238f)
       +.118f*bell((u-.48f)/.454f)*bell((y-.612f-.177f*u)/.212f)
       +.318f*bell(x/.173f)*bell((y-.074f)/.49f)
       +.348f*bell(x/.202f)*bell((y+.212f)/.177f)
       +.171f*bell((u-.178f)/.095f)*bell((y+.293f)/.089f)
       -.116f*bell((u-.119f)/.061f)*bell((y+.345f)/.044f)
       +.034f*bell((u-.07f)/.057f)*bell((y+.527f)/.15f);
    // The bowed upper lip draws away from the lower lip as pressure is applied.
    float lip=s(.68f,.28f,u),cusp=.036f*bell((u-.133f)/.071f);
    z+=.108f*lip*bell((t-.078f-cusp)/.091f)+.108f*lip*bell((t+.103f)/.097f)
      -.064f*bell(t/.044f)*s(.631f,.52f,u)-.057f*bell((u-.607f)/.08f)*bell(t/.105f)
      +.146f*bell(x/.446f)*bell((y+1.235f)/.227f);
    float d=scar(x,y)*damage,rad=sqrtf(sq(x-.661f)+sq(.76f*(y+.404f)));
    float wrinkle=.129f*sinf(27*rad+3*y)*s(.06f,.17f,rad)+.103f*abs(sin(12*x-9*y))+.037f*abs(sin(17*x+14*y));
    z+=(-.806f+wrinkle)*d;
    float sad=damage*bell((y+.633f)/.445f)*s(.11f,.57f,u)*s(1.09f,.635f,u);
    return {x-.043f*d+.045f*damage*x*bell((y+.78f)/.29f),y-.159f*d-.243f*sad,z};
}
float phase(V p){return ((p.x-base)*standoff/(standoff-p.z)+base)/pitch;}
struct Reading {float x=0,y=0,depth=0;};
Reading measure(){
    // Capture the damaged shell once. Discard points hidden from either aperture.
    // Calibrated stripe order + sub-band phase determine the second ray.
    Stage probe('a',512,512,1);
    probe.grid(BISQUE,172,194,[](float u,float v){
      float y=H*sinf(pi*(v-.5f)),x=width(y)*sinf(pi*(u-.5f));
      return Vertex{face(x,y,1),gray(1),{x,y,0}};
    });
    probe.cam={{base,0,standoff},{},346};
    probe.raster<false>();
    auto projected=probe.samples;
    probe.cam={{0,0,standoff},{},602};
    probe.raster<false>();
    auto visible=[](V point,float eye,float f,const vector<Sample>& depth){
       float z=1/(standoff-point.z);
       int i=int(256+f*(point.x-eye)*z),j=int(256-f*point.y*z);
       return unsigned(i)<512&&unsigned(j)<512&&depth[i+j*512].w<z+.0014f;
    };
    Reading deepest{};
    for(int j=-74;j<=5;j++)for(int i=23;i<=84;i++){
       float x=.013f*i,y=.013f*j;
       V point=face(x,y,1);
       if(!visible(point,base,346,projected)||!visible(point,0,602,probe.samples))continue;
       float code=roundf(phase(point)*16)/16;
       float ray=point.x/(standoff-point.z),projectorRay=(code*pitch-base)/standoff;
       float estimate=standoff-base/(ray-projectorRay);
       float dz=face(x,y,0).z-estimate;
       if(dz>deepest.depth)deepest={x,y,dz};
    }
    return deepest;
}
struct Theatre{
 Stage&A;float f,t,edge,pressure,damage,advance;Reading hit;
 vector<float> projector;int pw=1024,ph=1024;
 V brass=rgb(0xdca358),blue=rgb(0x172d42),metal=rgb(0x839e9d),black=rgb(0x1e1c28);
 Theatre(Stage& a):A(a),f(a.frame),t(f/143),edge(-1.47f+3.319f*s(-17,53,f)),pressure(s(62,93,f)+.101f*s(91,94,f)*expf(-.146f*(f-94))*sinf(.713f*(f-94))),
    damage(1-pressure),advance(s(33,62,f)-s(103,129,f)),hit([](){static const Reading scan=measure();return scan;}()){}
 V front(float x,float y,float offset=0)const{return face(x,y,damage)+Z*offset;}
 void mask(){
   int start=A.faces.size();
   A.grid(BISQUE,232,288,[&](float u,float v){
      float y=H*sinf(pi*(v-.5f)),x=width(y)*sinf(pi*(u-.5f));
      return Vertex{front(x,y),gray(1),{x,y,0}};
   });
   A.faces.erase(remove_if(A.faces.begin()+start,A.faces.end(),[&](Face a){
      V center=(A.verts[a.a].uv+A.verts[a.b].uv+A.verts[a.c].uv)/3;
      return socket(center.x,center.y)<1|| (abs(center.x)<.57f&&abs(center.y-mouth(center.x))<.062f*s(.572f,.253f,abs(center.x)));
   }),A.faces.end());
   for(int i:{-1,1}){
     auto eye=[&](float t,float d){
       float a=t*tau,x=i*(.567f+(.397f+d)*cosf(a));
       return front(x,lid(x)+(.166f+d)*spow(sinf(a),1.47f),.007f);
     };
     A.grid(BISQUE,160,5,[&](float u,float v){
       V p=eye(u,-.005f);
       return Vertex{p-Z*.065f*v,gray(.76f),{p.x,p.y,v+.07f}};
     },true);
     A.tube(FILIGREE,160,9,[&](float a){return eye(a,0);},brass,.016f);
     // Gold leaf laid along a calligraphic stroke.
     for(int b=0;b<2;b++){
      A.loft(FILIGREE,120,10,[&](float a){
         float x=.184f+.879f*a,h=.584f+.239f*sinf(pi*(a-.036f))+.025f*a;
         float y=h+b*(.094f-.072f*a);
         return Vertex{front(i*x,y,.005f),b?brass:blue,gray(.004f+(b?.011f:.052f)*powf(sinf(pi*clamp(a,.001f,.999f)),.64f))};
      });
     }
     A.tube(FILIGREE,163,9,[&](float a){
       float y=H*sinf(pi*(a-.5f));
       return front(i*width(y),y);
     },brass,.026f);
     for(int j=0;j<2;j++)A.tube(FILIGREE,163,8,[&](float a){
       float y=H*sinf(pi*(a-.5f));
       return front(i*(.972f-.031f*j)*width(y),y,.011f);
     },brass,.009f);
     for(int j=0;j<45;j++){
       float a=pi*((j+.5f)/45-.5f);
       float y=H*sinf(a),x=i*.956f*width(y);
       A.ell(FILIGREE,front(x,y,.01f),gray(.008f+.013f*cosf(a)),brass,{},7);
     }
     for(int j=0;j<3;j++){
       A.loft(FILIGREE,82,8,[&](float a){
          float angle=7.9f-8.57f*a,r=(.018f+.196f*a)*(1-.286f*j);
          float x=.649f-.253f*j+r*cosf(angle),y=.986f+.095f*j+r*sinf(angle);
          return Vertex{front(i*x,y,.009f),brass,gray(.005f+.009f*sin(pi*a))};
       });
     }
     for(int j:{-1,1})A.loft(FILIGREE,76,9,[&](float a){
       float x=.564f*a;
       return Vertex{front(i*x,mouth(x)+j*.065f*s(.589f,.32f,x),.002f),rgb(0x6a1725),gray(.014f)};
     });
     A.ell(MATTE,front(i*.137f,-.347f,.014f),{.066f,.026f,.017f},rgb(0x4f2124),rz(i*.013f),16);
     // Cord wound around a gilded temple rivet.
     V tie=front(i*width(.471f)*.989f,.471f,.045f);
     A.ell(GOLD,tie,gray(.069f),brass);
     A.tube(MATTE,50,6,[&](float t){return bez(tie,tie+V{i*.06f,1.89f,-.31f},tie+V{i*.27f,4.5f,-.41f},t);},rgb(0xb48346),.012f);
     A.tube(GOLD,62,7,[&](float a){return front(i*.172f*sinf(pi*a),1.066f+.494f*a,.013f);},brass,.014f,.009f);
   }
   for(int i=0;i<8;i++){
     float ang=i*tau/8;
     A.loft(FILIGREE,23,7,[&](float a){
        float r=(i%2?.089f:.128f)*a;
        return Vertex{front(r*cosf(ang),1.312f+r*sinf(ang),.025f),brass,gray(.003f+.019f*(1-a))};
     });
   }
   A.ell(GLAZE,front(0,1.312f,.044f),V{.047f,.069f,.046f},rgb(0xb71b30),{},26);
 }
 void project(){
    if(control)return;
    // Projector depth map avoids stripes shining through the nose or the rolled edge.
    Camera save=A.cam;int rw=A.rw,rh=A.rh;
    A.rw=pw;A.rh=ph;A.cam={{base,0,standoff},{},679.f};
    if(A.samples.size()<pw*ph)A.samples.resize(pw*ph);
    A.raster<false>();projector.resize(pw*ph);
    for(int i=0;i<pw*ph;i++)projector[i]=A.samples[i].w;
    A.rw=rw;A.rh=rh;A.cam=save;
 }
 float clear(V p)const{
   float k=1/(standoff-p.z);
   float a=pw*.5f+(p.x-base)*679*k-.5f,b=ph*.5f-p.y*679*k-.5f;
   int x=int(a),y=int(b);
   if(a<0||b<0||x+1>=pw||y+1>=ph)return 0;
   int i=x+y*pw;
   auto t=[&](int j){return s(.0041f,.0018f,projector[j]-k);};
   return mix(mix(t(i),t(i+1),frac(a)),mix(t(i+pw),t(i+pw+1),frac(a)),frac(b));
 }

 void hinge(V p,float r,V axis){
   M R=orient(axis);
   A.disc(MOTOR,p-axis*r*.84f,axis,r,r*1.68f,blue,30,.033f);
   for(int j:{-1,1}){
     V q=p+axis*r*.834f*j;
     A.disc(GOLD,q,j*axis,.87f*r,r*.136f,brass,32);
     A.disc(STEEL,q+axis*j*.135f*r,j*axis,.55f*r,.16f*r,metal,10);
     A.ring(METAL,q+axis*j*.127f*r,R,.751f*r,.037f*r,black);
   }
 }
 void hand(){
   V target=front(hit.x,hit.y);
   float swing=s(26,53,f)*(1-s(111,143,f));
   V tip=target-V{0,0,.019f}+V{.792f*(1-swing),.568f*(1-swing),-1.422f*(1-advance)};
   V palm=tip+V{.692f,-.131f,-.927f-.207f*advance-.227f*pressure};
   float withdraw=4.619f*s(114,143,f)+7.27f*s(30,0,f);
   palm.x+=withdraw; tip.x+=withdraw;
   V elbow=V{2.928f+withdraw-.276f*advance,-.568f+.254f*pressure,palm.z-.12f-.16f*advance};
   V axis=norm(palm-elbow);
   A.disc(STEEL,elbow-axis*4.6f,axis,.101f,4.6f+len(palm-elbow),metal);
   A.disc(MOTOR,elbow-axis*4.96f,axis,.192f,5.09f,blue,36,.03f);
   for(int j=0;j<9;j++)A.ring(GOLD,elbow-axis*(.222f+j*.041f),orient(axis),.189f,.014f,brass);
   A.disc(GOLD,palm-axis*.34f,axis,.148f,.33f,brass);
   A.block(MOTOR,palm,{.417f,.847f,.466f},blue,.118f,ry(.394f));
   for(int i:{-1,1})A.block(GOLD,palm+Y*(i*.318f),{.439f,.054f,.48f},brass,.022f,ry(.394f));
   for(int j:{-1,0,1}){
     V socket=palm+V{-.108f,.278f*j,.11f};
     V q=tip+Y*(.175f*j)+V{abs(j)*.108f,0,-abs(j)*(.216f-.073f*pressure)};
     // Stop the pad as soon as its crown touches the inward-facing shell.
     for(int m=-86;m<48;m++)for(int l=20;l<106;l++){
       if(abs(l*.011f)>width(m*.013f))continue;
       V a=front(l*.011f,m*.013f);
       float dist=sq((q.x-a.x)/.111f)+sq((q.y-a.y)/.106f);
       if(dist<1)q.z=min(q.z,a.z+.072f-.097f*sqrtf(1-dist));
     }
     V knuckle=socket+V{-.48f,.049f,-.063f} +V{-.067f,-.021f,.271f}*(1-advance+.21f*pressure);
     V distal=q-Z*.189f;
     hinge(knuckle,.113f,Y);hinge(socket,.13f,Y);hinge(distal,.099f,Y);
     auto phalanx=[&](V u,V v){
       V axis=norm(v-u);
       A.block(MOTOR,(u+v)*.5f,{.148f,.113f,len(v-u)},blue,.039f,orient(axis));
       for(float sign:{-1.f,1.f}){
         V p=norm(cross(axis,Y))*sign*.08f;
         A.bar(GOLD,u+p,v+p,.036f,brass,12);
       }
       A.disc(STEEL,mix(u,v,.31f),axis,.098f,len(v-u)*.27f,metal,24);
     };
     phalanx(socket,knuckle);phalanx(knuckle,distal);
     A.disc(GOLD,distal,Z,.091f,.107f,brass);
     A.ell(PADDING,q-Z*.082f,V{.107f,.102f,.097f},rgb(0xf06b34),{},28);
     A.tube(MATTE,40,8,[&](float t){return bez(socket-Z*.066f,knuckle-Z*.374f,knuckle-X*.221f,distal-X*.05f,t);},rgb(0xb94525),.022f);
   }
 }
 void theatre(){
    for(int j=-13;j<=12;j++){
      float a=j*.242f;
      V p{10.5f*sinf(a),0,10.5f*cosf(a)};
      if(dot(p,A.cam.axes.z)>0)continue;
      V dir{cosf(a),0,-sinf(a)};
      A.grid(VELVET,44,9,[&](float u,float v){
        float fold=cosf(4*pi*u+v*.54f);
        return Vertex{p+dir*(u-.5f)*3.091f+Y*(16*v-8.f)+p*(.03f*fold),rgb(0x4b1021),{u,v,fold}};
      });
      if(j%2==0){
        for(int i=-6;i<=6;i++){
          V light=p*.902f+Y*(.632f*i);
          A.ell(BRIGHT,light,gray(.1f),V{214,106,39}*(.44f+.5f*rnd(i+121*j)));
        }
      }
    }
 }
 V pigment(Hit h){
   auto [m,p,n,v,c,b,z,x0,y0]=h;
   float x=b.x,y=b.y,u=abs(x),lip=mouth(x),orbit=socket(x,y);
   float fleck=noise2(38*x,42*y),pores=noise2(254*x,237*y),fibre=noise2(81*x+8*fleck,7*y);
   float t=y-lip,edge=u/width(y);
   float fold=s(.65f,.09f,u)*bell(t/.205f);
   V colour=mix(rgb(0xf6dfb8),rgb(0xf3ccb1),bell((y+.158f)/.937f));
   colour=mix(colour,rgb(0xdb574b),bell((u-.774f)/.214f)*bell((y+.195f)/.181f)*.62f);
   colour=mix(colour,rgb(0xc7856b),.33f*bell((u-.14f)/.122f)*bell((y+.236f)/.126f));
   V azure=mix(rgb(0x172542),rgb(0x145471),sat(y*.63f+.41f));
   float cut=.738f+.259f*bell(x/.274f)+.193f*sin(2.49f*u);
   float crown=s(cut-.011f,cut+.01f,y);
   float bevel=s(.914f,.922f,edge);
   float gold=max(bell((y-cut+.024f)*99),bell((edge-.906f)*174));
   colour=mix(colour,azure,max(crown,bevel));
   float lash=s(2.24f,1.21f,orbit-.514f*(y-lid(x)));
   colour=mix(colour,rgb(0x132334),lash);
   float diamond=abs(x)/.061f+abs(y-.617f)/.234f;
   colour=mix(colour,azure,s(1.068f,.936f,diamond));
   gold=max(gold,bell((diamond-1.174f)*13));
   float d=abs((u-.583f)/.073f)+abs((y+.026f)/.168f);
   colour=mix(colour,azure,s(1.111f,.963f,d)); gold=max(gold,bell((d-1.1f)*8));
   float lips=s(.656f,.568f,u)*s(.181f,.156f,abs(t-.034f*bell((u-.12f)/.069f)+.028f*bell(u/.063f))+.189f*sq(u/.681f));
   colour=mix(colour,rgb(0x991429),lips);
   colour=mix(colour,rgb(0x431c23),.914f*bell(t/.055f)*s(.641f,.477f,u));
   colour=mix(colour,rgb(0x23132b),s(0,.1f,b.z));
   colour=mix(colour,brass,gold);
   return colour*(1+.037f*fleck+.038f*pores+.024f*fibre);
 }
 V glow(Hit h){
   auto [m,p,n,v,c,b,z,x,y]=h;
   if(m==VELVET)return c*(.273f+.208f*b.z)+V{9,4,9};
   if(m==BRIGHT)return c;
   if(m==MOTOR)h.m=GLAZE;
   if(m==FILIGREE)h.m=GOLD;
   if(m==BISQUE)h.c=pigment(h);
   V a=A.surface(h,.082f);
   if(m!=BISQUE&&m!=FILIGREE)return a;
   float on=pulse(-14,14,97,131,f);
   if(m==BISQUE){
      float rim=pow4(1-sat(dot(v,n)));
      float shine=pow16(pow4(sat(dot(reflect(-v,n),A.lamp))));
      a+=V{82,42,26}*rim+V{82,65,49}*shine;
   }
   a=a*(1-.428f*on)+V{9,17,24}*on;
   if(control)return a;
   float q=phase(p);
   float moving=q*pitch-edge;
   float trace=abs(q-roundf(q)),phase0=frac(q+.5f)-.5f;
   int code=int(roundf(q))+40;
   float cast=s(.118f,-.013f,moving)*s(-.29f,-.102f,q*pitch+1.31f);
   float valid=clear(p);
   float th=(code%4==0?.129f:.073f);
   float stripe=s(th+.038f,th-.024f,trace)+.171f*bell(trace/.269f);
   if(code%2!=0)stripe+=.41f*bell((phase0+.174f)/.034f);
   V ink=code%4==0?V{81,259,361}:V{29,159,269};
   V glow=ink*(stripe+.057f)+V{94,137,164}*bell(moving/.054f);
   float face=s(-.032f,.299f,dot(n,norm(V{base,0,standoff}-p)));
   return a+glow*(cast*face*on*valid);
 }
 void render(){
   float around=s(31,59,f)-s(62,100,f);
   float yaw=-.461f+.713f*s(0,41,f)+1.169f*around-.31f*s(102,143,f);
   V look{.24f+.097f*around,-.039f-.064f*around,-.058f-.32f*around};
   V eye=look+V{8.5f*sinf(yaw),.82f-1.689f*around,8.5f*cosf(yaw)};
   A.view(eye,look,6.822f-.354f*around,front(.48f,-.24f),38,.063f-.123f*t);
   A.keep=1.419f;A.sun({-.274f,.814f,1},V{},6.28f);A.lampTint={1,.923f,.804f};A.bounceTint={.58f,.62f,.837f};
   A.bloom=.089f;A.vignette=.51f;
   mask();project();hand();theatre();
   A.expose([&](Hit h){return glow(h);},[](int,int){return V{21,13,21};});
   A.develop();A.write();
 }
};
}
void shoot_a(Stage&A){mask::Theatre(A).render();}
