namespace A{
const V red=rgb(0xf33a1d),ochre=rgb(0xf9a522),cream=rgb(0xffedcb),black=rgb(0x1a1829),gold=rgb(0xe89d43),marine=rgb(0x142c56);
float ground(float x,float z){return -.113f*x+.09f*sn(x*.88f+1.2f)+.048f*cs(z*1.27f)-.012f*z*z;}
float path(float x){return .71f*sn(x*.67f+.11f)+.16f*sn(x*1.15f);}
float slope(float x){return .476f*cs(x*.67f+.11f)+.184f*cs(x*1.15f);}
float squash(float x){return sq(s(.81f,.36f,abs(x)))*.34f;}
float lift(float x){float a=sat((x+1.66f)/3.63f);return 3.32f*a*(1-a);}
float shear(float x,float z,float at){
 if(control)return 0;
 float age=at-x,dist=abs(path(x)-z)/sqrtf(1+sq(slope(x)));
 return s(-.34f,.09f,age)*s(1.30f,2.13f,abs(x))*(.81f+.21f*bell(age,.63f,.36f))*s(.155f,.069f,abs(dist-.223f));
}
void cushion(Stage& d,float x,float z){
 for(float k:{-1.f,1.f}){
  float x0=max(.355f,x*k-8.7f),x1=max(.43f,x*k+8.7f);
  if(x1<=x0)continue;
  d.grid(PILE,int(9+(x1-x0)*16),112,[&](float u,float v){
    float a=k*mix(x0,x1,u),b=12*v-7;
    float tr=shear(a,b,x);
    return Vertex{{a,ground(a,b)-squash(a)-.017f*tr,b},marine*(1-.65f*s(.86f,.37f,abs(a))),{a,b,tr}};
  });
  d.grid(CLOTH,8,52,[&](float u,float v){
    float a=k*(.355f-u*.08f),b=12*v-7;
    return Vertex{{a,ground(a,b)-squash(.355f)-2*u,b},marine*.66f,{a,b,u}};
  });
  if(abs(x)<7.6f){
   for(int j=0;j<3;j++)d.tube(THREAD,360,8,[&](float v){float b=12*v-7,t=b*42+j*tau/3,a=k*(.448f+.022f*cs(t));
   return V{a,ground(a,b)-squash(.448f)+.027f+.022f*sn(t),b};},j==0?gold:rgb(0xe6b470),.036f);
  }
 }
 // Triangular tufts stay at their original lattice coordinate under the travelling camera.
 const float step=.023f;
 for(int i=floorf((x-4)/step);i<(x+4)/step;i++)for(int j=floorf((z-2.6f)/step);j<(z+2.2f)/step;j++){
   uint32_t seed=i*HX+j*HZ;
   float a=(i+rnd(seed))*step,b=(j+rnd(seed+9))*step;
   if(abs(a)<.355f)continue;
   float tr=shear(a,b,x);
   float base=ground(a,b)-squash(a)-.017f*tr;
   float sup=bell(abs(b-path(a))/sqrtf(1+sq(slope(a))),.365f,.083f)*bell(x-a,.68f,.56f)*s(1.3f,2.0f,abs(a));
   if(control)sup=0;
   float length=(.023f+.023f*rnd(seed+3))*(1-.8f*tr)+sup*(.13f+.089f*rnd(seed+4));
   V root{a,base-.005f,b},top=root+V{(.014f-.05f*tr+.015f*bipolar(seed+11)-.132f*sup),length,(.005f+.019f*bipolar(seed+10)+sup*(b>path(a)?.05f:-.05f))};
   V normal=norm(V{.12f+.26f*bipolar(seed+7),1,.26f*bipolar(seed+6)});
   V col=marine*(.93f+.31f*bipolar(seed+19))*(1-.72f*s(.81f,.355f,abs(a)));
   V uv{a,b,tr+.62f*sup};
   int n=d.verts.size();
   d.verts.push_back({root-X*.005f,col*.66f,uv,normal});
   d.verts.push_back({root+X*.005f,col*.66f,uv,normal});
   d.verts.push_back({top,col*1.5f,uv,normal});
   d.faces.push_back({n,n+1,n+2,FIBRE});
 }
}
void salon(Stage&d,float x){
 // Overscale Chesterfield, deep diamonds and cloth-covered buttons.
 d.grid(PILE,295,91,[&](float u,float v){
   float a=-22+u*44,b=11*v-3.f,h=b+.113f*a;
   float c=sn((a/3.12f+h/2.15f)*pi),e=sn((a/3.12f-h/2.15f)*pi);
   float f=powf(abs(c*e),.56f);
   return Vertex{{a,b,-4.60f+f*.91f-.14f*b},mix(rgb(0x101a41),rgb(0x306189),.12f+.88f*f),{a,b,0}};
 });
 for(int i=-11;i<=11;i++)for(int j=-2;j<6;j++){
   if((i+j)%2)continue;
   float a=i*1.56f,b=j*1.075f-.113f*a;
   V p{a,b,-4.40f-.14f*b};
   d.ell(THREAD,p,{.19f,.20f,.13f},rgb(0x1b3059),{},14);d.ring(SILK,p,{},.18f,.024f,gold,16,6);
 }
 for(int i=-3;i<=3;i++){
   if(i==-1)continue;float a=5.48f*i+(i==0?-2.25f:.42f),b=1.35f-.113f*a;
   // Warm tapered floor lamps beyond the roll.
   d.bar(METAL,{a,-4,-2.99f},{a,b,-2.99f},.088f,gold);
   d.grid(LAMP,60,5,[&](float u,float v){
    float ang=tau*u,r=.79f-.29f*v+.025f*sn(24*ang);V p{a+r*cs(ang),b+.93f*v,-2.99f+r*sn(ang)};
    return Vertex{p,rgb(0xffc264)*(.85f+.31f*sn(ang)+.12f*sn(24*ang)),p};
   },true);
   d.ring(METAL,{a,b,-2.99f},rx(pi*.5f),.79f,.041f,gold,42);
 }
}
void scarf(Prop h,float t){
 h.ring(CLOTH,{0,0,0},rx(pi/2),.162f,.061f,ochre);
 for(int j=0;j<2;j++)h.d.grid(CLOTH,8,64,[&](float u,float v){
   float l=v*(1.13f-j*.19f),k=11*l-24*t+j*1.91f;
   float a=.11f*(u-.5f),y=.07f+sn(k)*l*.093f-.094f*l;
   V p{l*(.19f-j*.32f)+a*sn(2*l)+.072f*sn(k*.5f),y+a*cs(2*l),-.12f-l};
   return Vertex{h(p),frac(5.6f*l)>.71f?red:ochre,{a,l,0}};
 });
}
void skier(Stage&d,float x,float f){
 float t=f/143,air=lift(x),land=bell(x,2.14f,.36f),pre=bell(x,-1.94f,.61f);
 float lean=.36f*sn(.67f*x)+.19f*sn(1.15f*x);
 float z=path(x),pitch=atanf((ground(x+.1f,path(x+.1f))-ground(x-.1f,path(x-.1f)))*5);
 float turn=atan2f(1.f,slope(x));
 M basis=ry(turn)*rx(-pitch-.32f*air*cs((x+1.66f)*pi/3.63f));
 Prop r{d,{x,ground(x,z)+air+.02f,z},basis};
 V hip{lean*.32f,.73f-land*.14f-pre*.12f-.075f*air,.01f-.12f*pre-.12f*land};
 Prop torso=r.sub(hip,rz(-lean*.7f)*rx(.49f+.17f*pre+.19f*land-.29f*air)*ry(-.13f));
 torso.shape(CLOTH,-Y*.092f,Y*.53f,[&](float u){
  float a=cue(u,{{0,.127f},{.1f,.228f},{.34f,.197f},{.74f,.24f},{.90f,.224f},{1,.142f}})+.013f*sn(30*u);
  return Vertex{{},u<.07f?black:(u>.69f&&u<.79f)?cream:red,{a,a*.77f,0}};
 },Z,46,34);
 torso.pipe(METAL,[&](float t){return V{0,.51f*t,.156f+.023f*sn(t*4)};},.009f,cream);
 for(float k:{-1.f,1.f}){
   float off=k*.223f,stagger=k*.056f;
   Prop foot=r.sub({off,0,stagger},ry(k*.145f*air)*rz(-lean*.42f));
   foot.d.grid(METAL,16,62,[&](float u,float v){
     float a=tau*u,z=1.69f*v-.72f;
     float y=.17f*sq(s(.78f,1.f,v))+.032f*sq(s(.14f,0,v));
     V q{spow(sn(a),.49f)*(.065f+.016f*cs(6.28f*v)),.025f+spow(cs(a),.3f)*.018f+y,z};
     V c=cs(a)<-.54f?black:abs(sn(a))>.949f?cream:v>.93f?red:ochre;
     return Vertex{foot(q),c,q};
   },true);
   foot.box(GLAZE,{0,.089f,.035f},{.088f,.053f,.18f},black,.44f);
   foot.box(CLOTH,{0,.164f,.004f},{.086f,.102f,.114f},cream,.65f);
   for(int j=0;j<2;j++)foot.box(METAL,{0,.15f+j*.055f,.042f},{.094f,.013f,.095f},red,.48f,12);
   V ankle=foot.at(0,.183f),seat=torso.at(k*.136f,.025f),knee=lk(ankle,seat,.373f,.369f,r.R*Z+r.R*X*lean);
   d.ell(CLOTH,knee,{.107f,.116f,.11f},black,basis);
   Prop w{d};
   w.limb(CLOTH,seat,knee,.131f,.105f,black);
   w.limb(CLOTH,knee,ankle,.101f,.082f,rgb(0x26334d));
   V outside=basis.x*k;
   d.tube(CLOTH,19,6,[&](float u){return mix(mix(seat+outside*.13f,knee+outside*.116f,sat(u*2)),ankle+outside*.086f,sat(2*u-1));},ochre,.011f);
   V shoulder=torso.at(k*.196f,.409f,.006f),hand=r.at(k*(.48f+.22f*air)+lean*.34f,.87f+.095f*sn(x+k)-.17f*land-.14f*pre+.37f*air,.38f+k*.152f*sn(x*.66f)-.46f*air);
   V elbow=lk(shoulder,hand,.314f,.31f,-basis.z+outside*.5f-.48f*Y);
   d.ell(CLOTH,shoulder,{.12f,.123f,.113f},red,basis);
   d.ell(CLOTH,elbow,{.093f,.092f,.093f},red,basis);
   w.limb(CLOTH,shoulder,elbow,.106f,.083f,red);
   w.limb(CLOTH,elbow,hand,.092f,.07f,red);
   w.limb(CLOTH,mix(elbow,hand,.55f),mix(elbow,hand,.78f),.093f,.085f,cream);
   V pole=norm(-Y*(.77f-.49f*air)-basis.z*(.85f+.17f*sn(x+k))+outside*.22f);
   d.bar(METAL,hand-pole*.145f,hand+pole*1.16f,.012f,cream);
   d.ring(METAL,hand+pole*1.047f,orient(pole),.063f,.012f,ochre);
   d.ell(CLOTH,hand,{.083f,.109f,.08f},black,basis*rx(.41f));
   d.ell(CLOTH,hand-outside*.058f+Y*.029f,{.051f,.062f,.036f},black,basis);
 }
 auto h=torso.sub({0,.556f,.022f},rx(-.37f-.13f*pre-.18f*land+.21f*air)*ry(-.18f+.22f*sn(x*.61f)));
 scarf(h,t);
 h.egg(MATTE,{0,.157f,.039f},{.196f,.224f,.188f},rgb(0xe38950));
 h.egg(CLOTH,{0,.25f,-.014f},{.231f,.193f,.227f},cream,{},32,.026f);
 h.egg(CLOTH,{0,.353f,-.026f},{.195f,.131f,.174f},red,{},28);
 h.ring(CLOTH,{0,.32f,-.019f},rx(pi/2),.188f,.022f,ochre,48);
 h.egg(THREAD,{0,.49f,-.071f},{.098f,.102f,.09f},cream,{},22,.12f);
 for(float k:{-1.f,1.f}){
  h.egg(CLOTH,{k*.196f,.148f,.033f},{.061f,.105f,.092f},red);
  auto g=h.sub({k*.092f,.167f,.201f},ry(k*.273f));
  g.egg(GLAZE,{0,0,0},{.13f,.099f,.064f},black);
  g.egg(METAL,{0,0,.029f},{.117f,.087f,.054f},ochre);
  g.egg(MIRROR,{0,0,.043f},{.106f,.074f,.055f},rgb(0xff924b));
  h.pipe(CLOTH,[&](float u){return V{k*(.175f+.052f*sn(u*pi)),.171f,.185f-.33f*u};},.039f,black);
 }
 h.egg(MATTE,{0,.091f,.225f},{.041f,.046f,.056f},rgb(0xee915e));
 h.pipe(MATTE,[&](float t){return V{(t-.5f)*.091f,.049f-.013f*sn(t*pi),.193f};},.008f,black,10,6);
}
void shoot(Stage&d){
 float f=d.frame,t=f/143.f,x=-8.72f+15.44f*t,z=path(x),base=ground(x,z);
 float high=s(.66f,.99f,t),arc=s(.0f,.59f,t);
 V target{x+.14f-.53f*high,base+.832f+.684f*lift(x),z*.76f};
 V eye=target+V{3.78f-3.25f*arc-4.2f*high,.51f+.38f*cs(t*6)+3.26f*high,4.65f+1.27f*arc-1.13f*high};
 d.view(eye,target,4.38f+.98f*lift(x)+1.37f*high,target,32.f,0);
 d.keep=.64f;
 d.sun({-.73f,1,.49f},target,6.8f);
 d.sky=rgb(0x91c1f9);d.ground=rgb(0x926676);d.key={1.04f,.86f,.70f};d.edge={.72f,.64f,.81f};d.fill=.2f;d.ambient=.34f;
 d.fogColour=rgb(0x36547b);d.fogAmount=.37f;d.fogStart=1.35f;d.fogEnd=9.f;d.grain=1.5f;d.bloom=.12f;
 d.zenith=d.horizon=rgb(0x081128);salon(d,x);cushion(d,x,z);skier(d,x,f);
}
}
