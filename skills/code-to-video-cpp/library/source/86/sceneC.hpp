// 86c | A growing tube pulls out from its stack of dry, nested wrappers.
namespace Grove {
enum {STALK=M01,SPLINTER,SCABBARD,CROWN,DUST,WOODLAND,CANOPY,FERN,MOSS,BROKEN,STRAW,GUTTER};
V stump{.894f,0,.11f};
float rimR(float u,float v){return .339f*(1+.039f*sin(7*tau*u)+.031f*sin(tau*u*4)+.071f*bell((v-.39f)*16));}
float rimY(float u){return .772f+.059f*sin(2*tau*u)+.014f*sin(29*tau*u)-.096f*cosf(tau*u)+.041f*noise2(62*u,45.f);}
float ground(float x,float z){
 return -.055f+.062f*noise2(x*1.54f,z*1.54f)+.024f*noise2(x*9,z*9)+.036f*s(1,3,abs(x))+.18f*s(-1,-6,z);
}
V ray(Stage&g,V d){
 float b=s(-.09f,.61f,d.y),haze=noise2(d.x*9,d.y*12);
 V c=mix(rgb(0x366858),rgb(0xffe68e),sat(b+.16f*haze+.13f));
 return mix(c,rgb(0xfff6cf),s(.18f,.013f,len2(d-norm(V{-.61f,.68f,-.81f}))));
}
void polish(Stage&g,Skin&f){
 V q=f.uv,p=f.p;
 int m=f.m;
 float canopy=noise2(.62f*p.x+.41f*p.y,.65f*p.z+.41f*p.y);
 if(m==WOODLAND||m==CANOPY){
   f.sh*=s(-.5f,.5f,canopy);
   f.sh+=.46f*s(-.3f,-.6f,canopy);
   f.wrap=.39f;f.pass=.51f;f.sp=.039f;
   float beam=p.x+.59f*p.y-.05f*p.z;
   float edge=(bell((beam+.83f)/.28f)+.55f*bell((beam+.22f)/.12f)+.27f*bell((beam+1.99f)/.41f))*.68f;
   f.glow=V{79,83,54}*(edge+sat(.41f+canopy)*.14f);
 }
 if(m==CROWN||m==STALK){
   float rib=noise2(171*q.x+q.y*.28f,2.26f*q.y);
   float streak=noise2(472*q.x+.66f*q.y,8*q.y);
   float dust=noise2(289*q.x,q.y*71);
   f.c=f.c*(1+.096f*rib+.079f*streak+.048f*dust);
   float bloom=s(.156f,.023f,abs(q.y-.18f)+.051f*rib)*s(.08f,.14f,q.y);
   f.c=mix(f.c,rgb(0xd8cbd6),.28f*bloom);
   f.n=norm(f.n+V{rib*.041f,.028f*dust,streak*.019f});
   f.sp=.142f;f.rough=.39f;f.pass=.14f;f.wrap=.27f;
   f.glow=rgb(0x9b244d)*(pow4(1-f.nv)*.51f);
 }
 if(m==SCABBARD){
   float a=q.x,b=q.y,offset=.00093f*noise2(a*19,b*8);
   float coarse=noise2((a+offset)*66,b*1.83f);
   float fine=noise2((a+offset)*391,b*7.7f);
   float micro=noise2(a*675,b*39);
   float cloud=noise2(a*17,b*9);
   float spot=noise2(a*39+q.z,b*27)+.53f*noise2(a*83,b*63)+.24f*cloud;
   float rim=s(.96f,.99f,abs(a))+.6f*s(.92f,.993f,b);
   f.c=mix(f.c,rgb(0x4a1d27),s(.56f,.85f,spot)*.87f);
   f.c=mix(f.c,rgb(0xffda89),sat(.67f*rim));
   f.c=f.c*(.93f+.13f*coarse+.127f*fine+.092f*micro+.105f*cloud);
   f.n=norm(f.n+V{fine*.073f,coarse*.027f,micro*.048f});
   f.sp=.085f;f.rough=.52f;f.pass=.89f;f.wrap=.31f;
   f.glow=V{32,14,1}*(.17f+.82f*rim+.29f*pow4(1-f.nv));
 }
 if(m==DUST||m==MOSS||m==EARTH||m==FERN||m==STRAW){
   f.sh*=.36f+.68f*s(-.56f,.32f,canopy);
   f.sp=.066f;f.wrap=.25f;
   if(m==FERN||m==STRAW){f.pass=.78f;f.sp=.112f;f.rough=.55f;
     float v=s(.12f,.02f,abs(q.x));
     f.c=f.c*(.94f+.125f*noise2(12*q.x,72*q.y)+.061f*sin(q.x*21.f)+.17f*v);
   }
 }
 if(m==BROKEN){
   float grain=noise2(q.x*141,q.y*7);
   float split=s(-.54f,-.7f,noise2(q.x*37,q.y*.8f)+.11f*grain);
   f.c=f.c*(1+.19f*grain-.39f*split);
   f.sp=.083f;f.pass=.26f;
 }
 if(m==SPLINTER){f.glow=f.c*.227f;f.sp=.12f;f.pass=.76f;}
 if(m==GUTTER){
   V r=reflect(-f.e,f.n);
   f.sp=.58f;f.rough=.14f;
   f.glow=V{230,240,204}*(.92f*s(.23f,.034f,len2(r-norm(V{-.43f,.74f,.91f})))+.46f*s(.55f,.86f,r.y)+.39f*pow4(1-f.nv));
 }
}
V axis(float h,float t){
 return {-.54f+.027f*h+.041f*sinf(1.1f*h)+.044f*s(.5f,5,h)*sinf(.07f*t),h,.041f*sinf(.71f*h)};
}
V radial(float a){return {sinf(a),0,cosf(a)};}
struct Shoot {
 float t,base[7],R[7],release[6],tip;
 Shoot(float t):t(t){
   base[0]=-.018f-1.48f*s(29,-6,t);
   for(int i=0;i<6;i++){
      float start=11.f*i+13,stretch=s(start,start+36,t);
      base[i+1]=base[i]+.113f+(.891f+.041f*sinf(1.78f*i))*stretch;
      R[i]=.276f-.013f*i+.156f*stretch;
      // Each sleeve has a different length around the closed seam.
      float rest=.276f-.013f*i+.055f;
      float strain=(R[i]-rest)/rest;
      release[i]=s(0,.31f,strain);
   }
   R[6]=.192f+.042f*s(78,108,t);
   tip=base[6]+1.14f;
 }
 float radius(float h)const{
   if(h>=base[6])return R[6]*powf(max(.0001f,(tip-h)/1.14f),.73f);
   int j=5;while(j&&h<base[j])j--;
   return mix(R[j],R[j+1],s(base[j],base[j+1],h));
 }
};
void culm(Stage&g,const Shoot&b){
 for(int j=0;j<7;j++){
   float a=b.base[j],d=j<6?b.base[j+1]:b.tip;
   g.grid(STALK,95,38,[&](float u,float v){
     float l=tau*u;
     float h=mix(a,d,v);
     float joint=bell((v-.043f)*37);
     float r=b.radius(h)*(.979f+.017f*sq(2*v-1)+.008f*sinf(21*l)+.069f*joint);
     V col=mix(rgb(0x421955),rgb(0xd04c83),.77f*s(.12f,.97f,v)+.13f*sinf(5*l+.4f*v));
     col=mix(col,rgb(0x648748),s(4,.39f,h)*s(83,132,b.t)*.8f);
     col=mix(col,rgb(0xe8c05b),.81f*joint);
     V p=axis(h,b.t)+radial(l)*r;
     return Vertex{p,col,{u,v,float(j)}};
   },true);
   if(j!=6){
     g.tube(SPLINTER,62,6,[&](float u){float h=a+.077f*(d-a)+.005f*sin(11*u*tau);return axis(h,b.t)+radial(tau*u)*(b.radius(h)*1.01f);},rgb(0xe9bc68),.009f);
     for(int k=0;k<46;k++){
       float l=tau*rnd(k*81+19*j);V p=axis(a+.016f,b.t)+radial(l)*b.radius(a)*1.02f;
       g.filament(SPLINTER,p,p+radial(l)*.034f,p+radial(l)*.061f-Y*(.015f+.069f*rnd(151*k+3)),rgb(0xffdfa7),.004f,0,4);
     }
   }
 }
 // The tight blades progress up the apical cone in a continuous spiral.
 for(int j=0;j<10;j++){
   float h=b.base[6]+.076f*j-.062f;
   float lift=s(79+2*j,117+2*j,b.t);
   auto blade=[&](float u,float v){
     float ang=j*2.4f+v*.35f+u*(1.7f-.052f*j)*powf(1-v,.6f);
     float bend=(.056f+lift*.45f*(1-.07f*j))*v*v;
     float y=h+v*(.73f-.014f*j)-.28f*lift*sq(v)+.11f*v*(1-u*u);
     float r=b.radius(y)+.021f+.013f*cosf(u*pi)+bend;
     V p=axis(y,b.t)+radial(ang)*r;
     return p+V{.009f*sinf(.09f*b.t+3*j)*v,0,0};
   };
   g.grid(CROWN,18,26,[&](float u,float v){
     float w=2*u-1;
     V col=mix(rgb(0x74295c),rgb(0xc23572),.12f+.83f*v);
     col=mix(col,rgb(0xe9c45e),s(.76f,.97f,v)*.58f+.28f*sq(w));
     return Vertex{blade(w,v),col,{u,v,0}};
   });
   for(int d:{-1,1})g.tube(SPLINTER,29,5,[&](float v){return blade(d,v);},rgb(0xffdb94),.0081f,.0021f);
 }
}

struct Husk {
 const Shoot& b;
 int id;
 float opening,t,off,drop,loose,theta,bind,length,rise,peel,height,tilt;
 V front,side,root;
 Husk(const Shoot& b,int i,bool follow=false):b(b),id(i){
   t=b.t;opening=control&&!follow?0:b.release[i];
   bool hero=i==4&&(!control||follow);
   off=hero?s(83,114,t):0;
   drop=hero?sat((t-79)/43):0;
   loose=hero?s(94,120,t):0;
   float d=max(0.f,t-122),bounce=hero?.123f*abs(sinf(.44f*d))*expf(-.144f*d):0;
   float face[6]={-.878f,-2.87f,-1.482f,-2.64f,-.2f,1.1f};
   float ph=hero?-1.48f:face[i]-1.49f;
   theta=ph+opening*(hero?1.28f:1.49f);
   theta+=hero?s(72,111,t)*(1.76f+.047f*sin(.11f*t)):0;
   theta+=hero?-.22f*s(120,142,t):0;
   float spring=s(0,1,opening)*(.046f*sinf(14*opening)+.02f*sinf(t*.17f+2*i));
   float collar=b.base[i]+.023f-opening*(i?.37f:.006f)+spring;
   if(hero)collar=mix(collar,.919f,drop*(.34f+.66f*drop))+bounce;
   height=collar;
   front=radial(theta);side=radial(theta+pi*.5f);
   bind=b.radius(collar)+.035f+.020f*(5-i);
   length=(hero?1.59f:1.46f-.047f*i)-float(i==0)*.49f*opening;
   tilt=loose*(1.998f+.236f*sin(d*.51f)*expf(-.13f*d));
   peel=(hero?1.53f:1.99f+.39f*sinf(i*4))*(opening+.18f*sin(pi*opening));
   if(hero)peel=mix(peel,-.91f,loose);
   root=axis(collar,t)+front*bind;
   root=mix(root,V{stump.x-.534f,collar,stump.z-.012f+.031f*sinf(t*.13f)},s(.15f,1,off));
   rise=hero?.15f*sin(pi*off):0;
   if(hero&&!follow&&t>=114){
     float floor=0;
     for(int j=0;j<=50;j++)for(int m=0;m<=54;m++){
       V p=skin(m/27.f-1,j/50.f)-stump;
       float u=frac(atan2f(p.x,p.z)/tau),r=hypotf(p.x,p.z)/rimR(u,1);
       if(r>.753f&&r<1.04f)floor=max(floor,rimY(u)+.024f-(p.y-height));
     }
     root.y=mix(root.y,floor+bounce,s(114,122,t));
   }
 }
 V skin(float u,float v)const{
    float w=abs(u);
    float a=v*(1-.16f*(1-v)*powf(w,1.37f));
    float slit=.013f*noise2(37*u,id*13.2f)+.014f*sin(83*u+2*id);
    float L=length*(a+slit*v*v*(1-v));
    float bend=peel*a;
    float fwd=tilt+bend;
    // Integrate the bend along a longitudinal fibre. The thin rim has a free end.
    float arc=abs(bend)<.0004f?1.f:2*sinf(bend*.5f)/bend;
    float p=L*arc*cosf(tilt+.5f*bend),q=L*arc*sinf(tilt+.5f*bend);
    float delta=(b.radius(height+p)-b.radius(height))*(1-opening);
    V O=root+Y*(p+rise)+front*(q+delta)+(axis(height+p,t)-axis(height,t)-Y*p)*(1-opening);
    V R=front*cosf(fwd)-Y*sinf(fwd);
    float taper=powf(max(0.f,1-v),.68f);
    float rad=bind+delta;
    float rr=rad*(1+.36f*opening+.72f*opening*v+.4f*off-.71f*loose);
    float radian=u*3.23f*(.91f+.09f*taper)*(.007f+.993f*powf(max(0.f,1-v*v),.83f));
    radian*=rad/rr*(1-.113f*opening-.58f*loose);
    float fold=.012f*sinf(22*u+2*v+2.1f*id)+.01f*cosf(61*u-.34f*v)+.021f*bell(19*u);
    fold*=.28f+.66f*opening;
    fold+=.026f*opening*sin(13.5f*u-2*v+id)*v;
    fold*=1-pow4(v);float fray=.006f*noise2(33*v,id+u)*(1-v);
    radian+=fray;
    return O+R*((rr+fold)*cosf(radian)-rr)+side*((rr+fold)*sinf(radian));
 }
};
void wrapper(Stage&g,const Shoot&b,int i){
 Husk k{b,i};
 V umber=mix(rgb(0x623123),rgb(0x9f4c29),rnd(i+13)),ochre=rgb(0xeaaa63);
 if(i==4){umber=rgb(0x9d351c);ochre=rgb(0xf8b14a);}
 g.grid(SCABBARD,119,44,[&](float u,float v){
    u=2*u-1;
    float vein=bell(u*24);
    V c=mix(umber,ochre,.24f+.59f*s(0,.66f,v)+.16f*vein);
    c=mix(c,rgb(0x8d3526),s(.68f,.87f,v)*.31f);
    c=mix(c,rgb(0x592631),s(.81f,.98f,v)*.7f);
    return Vertex{k.skin(u,v),c,{u,v,float(i)}};
 });
 for(int d:{-1,1})g.tube(SPLINTER,47,5,[&](float v){return k.skin(d,v);},rgb(0xeea863),.006f,.001f);
 g.tube(SPLINTER,79,6,[&](float u){return k.skin(u*2-1,0);},rgb(0xeaad5c),.006f,.005f);
 g.tube(SCABBARD,34,6,[&](float v){return k.skin(0,v);},rgb(0xe7a958),.013f,.0038f);
 for(int j=0;j<184;j++){
   int h=33*i+77*j;
   float u=j%3?(j%2?1:-1):bipolar(h+11),v=j%3?rnd(h+7):1;
   if(j%7==0){u=bipolar(h+75);v=0;}
   V p=k.skin(u,v),dir=norm(p-k.skin(u,v+(v<.04f?.026f:-.032f)));
   V end=p+dir*(.011f+.066f*rnd(h+4))+k.side*(.013f*bipolar(h+9));
   g.filament(SPLINTER,p,(p+end)*.5f+Y*.012f,end,rgb(0xffcd87),.0026f,0,3);
 }
}
void detritus(Stage&g,float t){
 if(control)return;
 for(int i=0;i<62;i++){
   float start=73+7*rnd(i*37+99)+7.8f*rnd(i*7);
   float dt=t-start;
   if(dt<0||dt>36)continue;
   Shoot b{start};Husk h{b,4};
   float u=bipolar(i*49+5);
   V p=h.skin(u,.002f);
   V r=norm(p-axis(p.y,start));
   V v=r*(.021f+.032f*rnd(i*81+16))+Y*(.064f*rnd(i*81+33))+X*.007f;
   p+=v*dt-Y*(.0041f*dt*dt);
   M R=ry(i*.23f+dt*.41f)*rz(i+.25f*dt);
   V c=mix(rgb(0x70341f),rgb(0xf6b550),rnd(i*57));
   g.ell(DUST,p,V{.01f,.033f,.004f}*(.38f+.82f*rnd(i*15+9)),c,R,6,.19f);
 }
}
void old(Stage&g){
 auto ring=[&](float u,float v,float r){return stump+radial(tau*u)*rimR(u,v)*r+Y*mix(-.19f,rimY(u),v);};
 // Rain left in the hollow. The falling husk knocks droplets off its edge.
 float t=g.frame;
 float hit=control?0:s(120,122,t);
 for(int j=0;j<24;j++){
   float u=frac(.24f+.073f*bipolar(j*61+93));
   V p=ring(u,1,.94f)+Y*.014f;
   float r=(.021f+.021f*rnd(41*j+71));
   float time=control?0:max(0.f,t-121-2*rnd(j+71));
   V speed{.047f*bipolar(j*31+2)+.035f,.057f+.096f*rnd(j*31+7),.059f+.049f*bipolar(j*31+23)};
   p+=speed*time-Y*(.00775f*time*time);
   if(p.y>0){
     V extent=V{1,.74f+.78f*hit,1}*r*(1-.44f*hit);
     g.ell(GUTTER,p,extent,rgb(0x789169),rz(-.47f*hit),10);
   }
 }
 g.ell(GUTTER,stump+Y*.531f,V{.276f,.017f,.274f},rgb(0x233c26),{},24);
 for(int d:{0,1})g.grid(BROKEN,134,24,[&](float u,float v){
    V c=mix(rgb(0x41472c),rgb(0x819335),s(.22f,.8f,v));
    if(d)c=rgb(0xc78437)*sq(v);
    c=mix(c,rgb(0xe6c46f),s(.934f,.99f,v)*.65f);
    return Vertex{ring(u,v,d?.791f:1),c,{u,v,0}};
 },true);
 g.grid(BROKEN,134,9,[&](float u,float v){
    return Vertex{ring(u,1,1-.21f*v)+Y*(.006f*sin(pi*v)),rgb(0xe8bc60),{u,v,1}};
 },true);
 for(int j=0;j<179;j++){
   float u=rnd(73*j),r=.81f+.19f*rnd(49*j);
   V p=ring(u,1,r);
   V end=p+radial(u*tau)*.027f*bipolar(j+11)+Y*(.016f+.078f*pow4(rnd(j+18)));
   g.filament(SPLINTER,p,(p+end)*.5f,end,rgb(0xffdc92),.0037f,0,4);
 }
 for(int i=0;i<34;i++){
   float u=rnd(175*i+1),v=rnd(148*i+2);
   V p=ring(u,v,1);
   g.ell(GUTTER,p,V{.81f,1,.7f}*(.01f+.049f*pow4(rnd(119*i+9))),rgb(0x5a6b34),ry(u*tau),10);
 }
}

void grove(Stage&g,float t){
 for(int i=0;i<102;i++){
   int k=83*i+5;
   float x=12*bipolar(k),z=-1.92f-11*rnd(k+1),th=.126f+.38f*powf(rnd(k+2),1.39f);
   if(abs(x)>10.f&&i>=6)continue;
   if(i<6){
     x=(2.42f+1.75f*rnd(k))*(i%2?1:-1);
     z=-.6f-1.37f*rnd(k+4);
   }
   V a{x,-1.64f,z},b{x+1.59f*bipolar(k+3),16,z+.61f*bipolar(k+4)};
   float phase=rnd(k+8)*2;
   V pigment=mix(rgb(0x021a24),rgb(0x2e774a),rnd(k+5));
   g.grid(WOODLAND,14,76,[&](float u,float v){
      float f=frac(v*7+phase),e=bell((f-.6f)/.089f);
      float r=th*(1-v*.29f+.088f*e+.011f*cos(tau*7*u));
      V p=mix(a,b,v)+radial(u*tau)*r+X*(.16f*sin(4*v+i));
      return Vertex{p,mix(pigment,rgb(0xf0d37a),.346f*e),{u,v,0}};
   },true);
   int pairs=i<6?4:2;
   for(int j=0;j<pairs;j++){
     int h=k*17+j*37;
     float v=.101f+.398f*rnd(h+7);
     V start=mix(a,b,v)+X*(.16f*sin(4*v+i));
     V dir=radial(rnd(h+2)*tau);
     V end=start+dir*(1.1f+1.64f*rnd(h))+Y*(.71f+1.13f*rnd(h+6)+.092f*sin(.065f*t+2*i+j));
     if(abs(end.x)<1.74f)end.z=min(-1.91f,end.z);
     V ctrl=(start+end)*.5f+Y*.39f;
     g.tube(WOODLAND,5,4,[&](float v){return bez(start,ctrl,end,v);},pigment,.028f,.008f);
     for(int m=0;m<12;m++){
       float f=.24f+.76f*(m/11.f);
       V p=bez(start,ctrl,end,f);
       V along=ry(.83f*(m%2?1:-1))*dir;
       V flat=cross(Y,along);
       float bias=bipolar(h+81*m)*.62f+.091f*sinf(t*.093f+.11f*h+1*m);
       V c=mix(rgb(0x026050),rgb(0x87bc3c),rnd(81*m+h));
       g.grid(CANOPY,2,5,[&](float u,float v){
          V q=p+along*(v*.795f)+flat*((2*u-1)*.084f*sinf(pi*v));
          q.y+=.19f*sinf(v*pi)+bias*v-.039f*abs(2*u-1)*sin(v*pi);
          return Vertex{q,c,{u,v,0}};
       });
     }
   }
 }
}
void fronds(Stage&g,float t){
 for(int i=0;i<32;i++){
   int k=79*i;
   float x=(1.34f+1.57f*rnd(k+5))*(i%2?1:-1);
   float z=-1.86f+3.51f*rnd(k+4);
   V p{x,ground(x,z)-.021f,z};V dir=radial(tau*rnd(k));
   float L=.59f+1.12f*rnd(k+7);
   V end=p+dir*L+Y*L*(.44f+.09f*sin(.042f*t+i));
   V mid=p+dir*.22f+Y*(.74f*L);
   g.tube(FERN,16,6,[&](float u){return bez(p,mid,end,u);},rgb(0x7d9831),.014f,.002f);
   for(int j=0;j<16;j++)for(int d:{-1,1}){
     float v=.21f+.047f*j;
     V at=bez(p,mid,end,v);
     V D=norm(ry(d*1.01f)*dir+Y*(.36f+.45f*sin(v*pi*2)));
     V N=norm(cross(D,Y));
     float length=(.32f+.18f*rnd(k+j+8))*powf(sinf(pi*v),.76f);
     V col=mix(rgb(0x155530),rgb(0xb6d948),.12f+.36f*rnd(k+17)+.3f*v);
     g.grid(FERN,4,11,[&](float a,float b){
       float w=2*a-1;
       V q=at+D*(length*b)+N*(w*.058f*sin(pi*b)*(.86f+.19f*cos(26*b)));
       q.y+=.084f*sin(pi*b)-.019f*abs(w)-.071f*b*b;
       return Vertex{q,col*(.77f+.43f*b),{w,b,0}};
     });
   }
 }
}
void litter(Stage&g,float t){
 g.grid(EARTH,123,108,[&](float u,float v){
    float x=8*(u-.5f),z=3-9*v;
    V p{x,ground(x,z),z};
    return Vertex{p,mix(rgb(0x301d1d),rgb(0x766434),.5f+.48f*noise2(x*3,z*3)),p};
 });
 for(int i=0;i<790;i++){
    int k=i*39+31;
    float x=3.1f*bipolar(k),z=-.69f+2.57f*bipolar(k+1);
    V p{x,ground(x,z)+.031f,z};
    float push=s(.83f,.14f,len(V{x+.54f,0,z}));
    float lift=s(1+6*rnd(k+12),27+15*rnd(k+7),t)*push;
    V dir=norm(V{x+.54f,0,z});
    V a=p+dir*lift*(.56f+.84f*rnd(k+8));
    a.y=ground(a.x,a.z)+.033f+sin(pi*lift/max(.01f,push))*push*(.42f+.92f*rnd(k+7));
    if(i%3){
      V c=mix(rgb(0x332026),rgb(0x855536),rnd(k+5));
      V shape=V{1,.62f+.48f*push,.81f}*(.017f+.093f*rnd(k+15));
      g.ell(DUST,a,shape,c,ry(i)*rx(6*lift),8,.69f);
    }else{
      V c=mix(rgb(0x854225),rgb(0xf3bc56),rnd(k+3));
      if(i%5==0)c=rgb(0x879339);
      float L=.084f+.66f*rnd(k+5);
      M R=ry(i*2.39f+2*lift)*rx(.29f*bipolar(i+46)+lift*5)*rz(-.26f+lift*1.1f);
      g.grid(STRAW,4,12,[&](float u,float v){
        u=u*2-1;
        V q{.138f*u*sin(v*pi),.082f*sinf(v*pi)+.061f*abs(u)+.031f*cos(v*8),v-.5f};
        return Vertex{a+R*q*L,c,{u,v,0}};
      });
    }
 }
 for(int i=0;i<5200;i++){
   int k=211*i+71;
   float x=3*bipolar(k),z=-.43f+1.86f*bipolar(k+2);
   if(noise2(2.3f*x,3*z)<-.23f||len(V{x+.54f,0,z})<.53f)continue;
   V p{x,ground(x,z),z},end=p+V{.034f*bipolar(k+5),.072f+.17f*sq(rnd(k+4)),.039f*bipolar(k+7)};
   V c=mix(rgb(0x3a642a),rgb(0xbfc948),rnd(k+6));
   g.strand(MOSS,4,[&](float u){return Vertex{bez(p,mix(p,end,.41f)+Y*.05f,end,u),c*(.51f+.64f*u),{u,0,0}};},.014f,.004f);
 }
}
}
void sceneC(Stage&g){
 using namespace Grove;
 float t=g.frame;
 Shoot b{t};
 float up=s(12,74,t),down=s(92,134,t),lean=s(49,81,t);
 // Centre the lens on a short weighted window of the free collar path.
 // Use this trajectory in both takes, including when the seam stays bonded.
 float anchor=0;
 for(int q=-5;q<=5;q++){
   Shoot ahead{t+q};
   anchor+=Husk(ahead,4,true).height*((6-abs(q))/36.f);
 }
 V at{-.08f-.22f*up+.628f*down,mix(max(.49f,b.tip-.725f),anchor+.564f,lean)-.49f*down,.043f+.17f*lean};
 V eye=at+V{-1.26f+1.92f*up+.98f*down,.82f-1.41f*up+2.91f*down,6.27f-.77f*down};
 g.view(eye,at,4.14f+.89f*up-1.03f*down,at,52,.026f-.138f*up+.179f*down);
 g.sun({-.913f,1.21f,-.411f},at,6.4f);
 g.keep=.59f;g.ambient=.271f;g.fill=.191f;g.exposure=1.16f;g.grain=1.94f;
 g.key={1.18f,.97f,.63f};g.sky=rgb(0x8cbcb5);g.ground=rgb(0xc28255);g.kicker=norm(V{.9f,.73f,.19f});
 g.edge={.46f,.34f,.18f};g.hue=1.082f;g.fogStart=1.26f;g.fogEnd=9;g.fogAmount=.74f;g.fogColour=rgb(0x8bb8a0);
 g.bloom=.104f;g.env=ray;g.paint=polish;g.softness=.047f;
 grove(g,t);g.castFrom=int(g.faces.size());
 if(at.y<3.41f){litter(g,t);fronds(g,t);}
 old(g);culm(g,b);detritus(g,t);
 for(int i=0;i<6;i++)wrapper(g,b,i);
}
