// 86a | A tendril shortens its span without shortening its fibres.
namespace Windlass {
enum { CORD=M01,BRIAR,JEWEL,LEAFLET,THORN,BUD,HAIR };
float sunray(V p){
 float d=p.x+.51f*p.y-.17f*p.z+.56f;
 return .095f+.88f*bell(d/.84f)+.16f*bell((d-.49f)/.14f);
}
V canopy(Stage&g,V d){
 float v=.46f+.36f*noise2(d.x*10,d.y*7)+.24f*noise2(d.x*29,d.y*27);
 float glow=bell((d.x+.37f*d.y+.17f)/.14f);
 return mix(rgb(0x020d1b),rgb(0x0e544c),sat(v))*(.69f+.83f*glow)+V{.47f,.86f,.57f}*(47*glow);
}
void palisade(Stage&g,Skin&f){
 int m=f.m;V p=f.p;
 float beam=sunray(p);V u=f.uv;
 if(p.z<-2){
   V b=mix(g.cam.eye,p,(g.cam.eye.z+1.09f)/(g.cam.eye.z-p.z));
   float beam=sunray(b);
   f.glow+=V{.52f,.99f,.52f}*(81*beam+31*bell((b.x+.51f*b.y+.71f)/.134f));
 }
 if(m==CORD){
    float x=u.x*tau,y=u.y;
    float rib=sinf(11*x+9*y),fine=sinf(27*x+36*y+.57f*cosf(11*y));
    V pale=mix(rgb(0x66930c),rgb(0xdbf73c),s(.01f,.44f,y));
    pale=mix(pale,rgb(0xffba21),s(.77f,1.18f,y));
    f.c=pale*(1+.099f*rib+.067f*fine+.07f*noise2(61*u.x,371*y));
    f.n=norm(f.n+V{.024f*fine,.071f*rib,.059f*rib});
    f.sh=.34f+.66f*g.shade(p,g.lamp);
    f.wrap=.33f;f.pass=.67f;f.sp=.21f;
    f.glow=V{.74f,1,.19f}*(27*beam+38*pow4(1-f.nv));
 }
 if(m==BRIAR||m==THORN){
    float n=noise(p*V{23,3.8f,23}),grain=noise(p*82),pit=noise(p*44);
    f.c=f.c*(1+.19f*n+.119f*grain-.216f*s(.37f,.71f,pit));
    f.n=norm(f.n+V{.156f*n,.096f*grain,.13f*pit});
    f.sp=m==THORN?.27f:.12f;f.wrap=.26f;
    if(m==THORN)f.glow=f.c*(.123f+.18f*pow4(1-f.nv));
 }
 if(m==LEAFLET){
    float x=u.x,y=abs(u.y);
    float side=s(.103f,.013f,abs(sinf(26*x-5.71f*y-1.33f*sq(y))));
    float tertiary=s(.14f,.021f,abs(sinf(77*y+9*x+2*sinf(24*x-5.9f*y))));
    float mid=s(.074f,.012f,y);
    float tint=noise2(x*14,y*8)+.48f*noise2(x*52,u.y*24);
    V c=mix(rgb(0x13542d),rgb(0x85d320),sat(.48f+.323f*tint+.24f*y));
    c=mix(c,rgb(0xefed5c),sat(.76f*side+.21f*tertiary+.91f*mid));
    f.c=c*(1+.066f*noise2(x*291,u.y*194));
    f.wrap=.21f;f.pass=.84f;
    f.sh=(.27f+.73f*g.shade(f.p,g.lamp))*beam;
    f.glow=c*(.19f*beam);
 }
 if(m==JEWEL){
    V d=reflect(-f.e,f.n);
    float pin=s(.186f,.051f,len2(d-norm(V{-.72f,.84f,.319f})));
    float second=s(.026f,.009f,len2(d-norm(V{.16f,.76f,.43f})));
    V lift=mix(rgb(0x091e22),rgb(0xa6da17),s(.14f,-.86f,f.n.y));
    lift=mix(lift,rgb(0xc8f18b),s(.16f,.009f,abs(d.x+.37f*d.y+.21f))*.67f);
    f.c=lift*.34f;f.sh=.81f;f.glow=V{.86f,1,.89f}*(312*pin+207*second+156*pow4(1-f.nv)+76*sq(sat(d.y)))+lift*(.38f+.42f*sq(d.x));
    f.sp=.37f;f.rough=.17f;
 }
 if(m==HAIR){
    f.c=rgb(0xd3ec41);f.glow=V{.88f,1,.39f}*(93+77*beam);
    f.sp=.08f;
 }
}
void enclosure(Stage&g,float t){
 for(int i=0;i<78;i++){
   float r=rnd(i*12+7),x=9*bipolar(i*12+1);
   V p{x,-6,-3.36f-6*r},q=p+V{3.31f*bipolar(i*9+33),13,1};
   V c=mix(rgb(0x061328),rgb(0x28502d),r);
   g.tube(BRIAR,6,6,[&](float u){return bez(p,mix(p,q,.39f)+X*.69f,q,u);},c,.163f+.26f*r,.032f);
   for(int j=0;j<3;j++){
     V a=mix(p,q,.29f+.147f*j);
     float angle=2*bipolar(i*9+j+13);
     V b=a+V{1.4f*cosf(angle)*1.36f,1.49f*sinf(angle),.29f};
     V side=norm(cross(b-a,Z));
     g.grid(LEAF,6,11,[&](float u,float v){
       V w=mix(a,b,v)+side*(sinf(pi*v)*1.26f*(u-.5f))+Z*(.41f*sinf(pi*v)*sinf(u*4));
       return Vertex{w,c,w};
     });
   }
 }
}
V bark(float y){
 return V{2.42f+.18f*sinf(y*.94f),y,.06f*sinf(y*3.21f)};
}
V thorn(float u){
 return bez(bark(-.91f),{1.52f,-.98f,0},{1.51f,-.12f,0},{1.68f,1.43f,.009f},u);
}
void thornbush(Stage&g){
 g.grid(BRIAR,64,137,[&](float u,float v){
    float y=8*v-4,a=tau*u;
    float r=.324f+.041f*cosf(y*2)+.018f*sin(15*a+y*3)+.023f*noise2(51*u,y*6);
    V p=bark(y)+V{cosf(a),0,sinf(a)}*r;
    return Vertex{p,mix(rgb(0x442036),rgb(0xab3235),.64f+.27f*sinf(9*a+4*y)),p};
 },true);
 for(int i=0;i<19;i++){
   float a=i*2.24f,y=-2.81f+i*.32f;
   V o=bark(y),d{cosf(a),0,sinf(a)};
   if(y>-.97f&&y<1.61f&&d.x<0)continue;
   float l=.61f+.4f*rnd(i*41);
   g.loft(THORN,22,12,[&](float u){
     V p=o+d*(.247f+.51f*u*l)+Y*(.39f*u-.47f*u*u);
     return Vertex{p,mix(rgb(0xa41a39),rgb(0xff9548),u),gray(.136f*powf(1-u,1.66f)+.002f)};
   });
 }
 g.grid(THORN,41,86,[&](float u,float v){
    float a=tau*u;
    V b=thorn(v);
    M T=orient(thorn(v+.001f)-thorn(v-.001f),Z);
    float r=.457f*powf(1-v,2.8f)+.139f*(1-v)+.029f*s(.999f,.82f,v)+.002f;
    V p=b+T*V{cosf(a)*r,sinf(a)*r*.904f,0};
    V c=mix(rgb(0x811833),rgb(0xf63430),s(.01f,.68f,v));
    c=mix(c,rgb(0xff9751),s(.642f,.97f,v));
    return Vertex{p,c*(1+.1f*cosf(13*a+7*v)),p};
 },true);
 for(int i=0;i<54;i++){
    float a=tau*rnd(i*31+1),y=5.3f*bipolar(i*41);
    V p=bark(y)+V{.347f*cosf(a),0,.347f*sinf(a)};
    float r=.011f+.063f*sq(rnd(i*83+1));
    g.ell(JEWEL,p,{r,r*1.26f,r},rgb(0xe99123),{},10);
 }
}
struct Spring{
 float t,gather,span,sag;
 V anchor,travel;
 Spring(float f):t(f){
    gather=s(56,127,t);
    float grab=s(49,57,t);
    V probe{.41f+1.24f*s(0,17,t)-.81f*pulse(17,29,31,41,t)+.131f*sinf(t*.2f),
            .42f+.79f*sinf(t*.129f-.26f),.56f*cosf(t*.148f-.24f)+.59f};
    anchor=mix(probe,thorn(.79f)-X*.117f,grab);
    sag=.22f+.22f*sq(1-gather);
    travel=norm(V{1,.14f+.021f*sinf(.16f*t),.066f});
    span=4.27f;
    if(t>56&&!control){
       // Find the unique horizontal span preserving the sampled centreline length.
       float lo=.71f,hi=4.27f;
       for(int k=0;k<13;k++){
         span=(lo+hi)*.5f;
         V p=axis(0);
         float length=0;
         for(int j=1;j<=116;j++){
            V w=axis(j/116.f);length+=len(w-p);p=w;
         }
         if(length>4.389f)hi=span;else lo=span;
       }
    }
 }
 V axis(float u)const{
   float f=s(47,57,t);
   V start=mix(V{-2.815f,.061f,.04f},anchor-travel*span,f);
   V p=mix(start,anchor,u);
   float a=tau*4.18f*(.5f-sqrtf(sq(u-.5f)+.00073f))+.046f*t;
   float r=(control?0:.17f)*s(68-17*u,132-17*u,t)*pulse(0,.083f,.917f,1,u);
   V normal=norm(cross(Z,travel));
   V coil=normal*cosf(a)+cross(travel,normal)*sinf(a);
   float arch=sin(pi*u);
   p+=Y*(arch*(-sag+.461f*(1-f)*sinf(t*.122f+u*4.1f)));
   p+=Z*(arch*(.073f+.22f*(1-f)*cosf(.142f*t+u*3)));
   return p+coil*r;
 }
 V winding(float u)const{
   float ad=s(52,79,t),v=u*ad;
   V b=thorn(.79f+.129f*v);
   float radius=.117f-.052f*v;
   float angle=pi+tau*1.62f*v;
   return b+V{radius*cosf(angle),0,radius*sinf(angle)}+(anchor-thorn(.79f)+X*.117f);
 }
};

void winding(Stage&g,Spring const&a){
 float t=a.t;
 V origin=a.axis(0);
 float follow=s(60,126,t);
 auto vine=[&](float u){return bez({-3.93f,-3.71f,-.42f},{-3.36f,-.14f,.41f},origin-X*.53f+Y*.18f,origin,u);};
 g.loft(CORD,69,16,[&](float u){
   float r=mix(.147f,.067f,u);
   return Vertex{vine(u),{},gray(r)};
 });
 int n=317;
 array<M,318> frame;
 V up=Y;
 for(int i=0;i<=n;i++){
    float u=i/float(n);
    V dir=norm(a.axis(u+.0002f)-a.axis(u-.0002f));
    M R=orient(dir,up);frame[i]=R;up=R.y;
 }
 auto strand=[&](float u,float v,float r){
    V p=a.axis(v);float phi=tau*u+.87f*v;
    M R=frame[clamp(int(v*n+.5f),0,n)];
    return p+R*V{r*cosf(phi),r*sinf(phi),0};
 };
 auto radius=[](float v){return .068f-.025f*v;};
 g.grid(CORD,21,n,[&](float u,float v){
    float r=radius(v)*(1+.036f*sinf(11*tau*u));
    return Vertex{strand(u,v,r),{},{u,v,0}};
 },true);
 for(int i=0;i<1324;i++){
    float u=rnd(7*i),v=rnd(7*i+1);
    V p=strand(u,v,radius(v));
    V normal=norm(p-a.axis(v));
    float length=.012f+.052f*sq(rnd(31*i+7));
    V tip=p+normal*length+frame[int(v*n)].z*.018f;
    g.filament(HAIR,p,p+normal*length*.57f,tip,{},.0023f,.0004f,2);
 }
 float wind=s(52,79,t);
 if(wind>.0002f){
   g.grid(CORD,15,138,[&](float u,float v){
     M R=orient(a.winding(v+.0004f)-a.winding(v-.0004f),Y);
     float r=.043f-.029f*wind*v;
     V p=a.winding(v)+R*V{r*cosf(tau*u),r*sinf(tau*u),0};
     return Vertex{p,{},{u,1+v*.26f,0}};
   },true);
 }
 float r=.043f-.029f*wind;
 g.ell(CORD,a.winding(1),gray(r),rgb(0xc5ee76),{},14);
 // Heavy lobed blade. The pulvinus lags behind the acceleration.
 float rock=(control?0:.19f)*sin(t*.147f)*follow;
 M leaf=rz(.16f+.05f*sinf(.088f*t)+.47f*rock-.36f*follow)*ry(-.28f-.14f*follow)*rx(.11f*sin(t*.09f));
 auto leaflet=[&](float u,float v){
    float lobe=1+.16f*cosf(u*5.21f*pi)+.048f*sinf(19*pi*u)+.022f*sinf(103*pi*u);
    float w=.747f*powf(max(.001f,sinf(pi*u)),.653f)*lobe;
    float y=-1.54f*u-.073f*abs(v)*cosf(4*pi*u)*s(0,.117f,u);
    float rib=.042f*s(.071f,0,abs(v))+.027f*s(.22f,.01f,abs(sinf(26*u-5.71f*abs(v)-1.33f*sq(v))));
    V p{w*v+.21f*sq(u),y,.12f*sinf(4*u+.1f*t)*v+.19f*cosf(4*u)*v*v+.29f*u+rib};
    return origin+leaf*p+V{-.073f,-.207f,-.049f};
 };
 g.grid(LEAFLET,124,82,[&](float u,float v){
    v=v*2-1;
    return Vertex{leaflet(u,v),{},{u,v,0}};
 });
 g.tube(CORD,30,9,[&](float u){return leaflet(u,0);},rgb(0xafe11c),.038f,.002f);
 g.tube(CORD,13,10,[&](float u){return bez(origin,origin+V{-.071f,-.092f,-.033f},leaflet(0,0),u);},rgb(0xafe11c),.053f,.032f);
 for(int i=0;i<38;i++){
    float u=.11f+.82f*rnd(i*17+5),v=.87f*bipolar(i*17+7);
    float r=.009f+.053f*pow4(rnd(i*11));
    V p=leaflet(u,v);
    g.ell(JEWEL,p+leaf.z*.011f,V{r,r*1.11f,r*.88f},rgb(0xcdeab4),leaf,11);
 }
 for(int i=0;i<11;i++){
   float v=.092f+.074f*i;
   V p=a.axis(v);
   V normal=frame[int(v*n)].y;
   float r=.023f+.05f*sq(rnd(i*63));
   g.ell(JEWEL,p-normal*(r*.61f+radius(v)),{r,r*1.23f,r},rgb(0xebffae),{},17);
 }
}
}
void sceneA(Stage&g){
 using namespace Windlass;
 float t=g.frame,rise=s(74,137,t);
 V target{-.09f+.66f*rise,-.087f-.031f*rise,.036f};
 g.view(target+V{1.37f-7.43f*rise,.97f-.94f*rise,8.44f-2.65f*rise},target,7.16f-1.86f*rise,{0,.18f,.13f},49,-.071f+.128f*rise);
 g.keep=.72f+.89f*rise;g.env=canopy;g.paint=palisade;
 g.sun({-.41f,1,-.38f},{0,0,0},8.34f);
 g.key={1,.97f,.62f};g.fill=.179f;g.ambient=.26f;g.hue=1.04f;
 g.sky=rgb(0x97ef95);g.ground=rgb(0x4b394a);g.edge={.59f,.96f,.48f};g.bloom=.09f;
 g.fogStart=.91f;g.fogEnd=7;g.fogColour=rgb(0x064145);g.fogAmount=.49f;
 enclosure(g,t);g.castFrom=int(g.faces.size());thornbush(g);Spring a(t);winding(g,a);
}
