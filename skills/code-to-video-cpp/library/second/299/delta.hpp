// Water in two scales. The ring events are in world space, time measured in
// frames. Tiny lens-scale waves are resolved later in meniscus(), after focus.
struct Entry{float start;V where;float force;int index;};
Entry entry(int i)const{
 if(i==0)return {45.7f,{-2,0,-342},.73f,i};
 if(i==1)return {46.7f,{-34,0,-318},.68f,i};
 if(i==2)return {50.2f,{2,0,-271},.92f,i};
 if(i==3)return {53.3f,{-21,0,-334},1.19f,i};
 return {60.6f,{-28,0,-411},.96f,i};
}
void pearl(V p,float radius,float scale=1,Material mat=FOAM){
 if(radius<.034f||p.z>-15)return;
 s.egg(p,{radius,scale*radius,radius},rgb(0xd6f5ff),mat,radius>1?9:6,radius>1?6:4);
}
void water(){
 // Air seeds caught in the current, spanning several distances to the lens.
 for(int i=0;i<424;i++){
   float t=frac(.0027f*f+noise(i,40)),d=51+noise(i,8)*330;
   V p={d*(.63f*randpm(i,28)-.047f)+4*sn(t*6+i),-d*.279f*(1-t),-d};
   float r=(.033f+.66f*high(noise(i,65)))*sqrt(pos(sn(t*pi)));
   pearl(p,r,1.07f);
 }
 for(int i=0;i<5;i++){
   Entry e=entry(i);
   for(int j=0;j<283;j++){
      float t=(f-e.start-noise(j,i,10)*6)/35;
      if(t<0||t>=1)continue;
      float a=tau*noise(j,i,3),r=(7+noise(j,i,18)*54*sqrt(t))*e.force;
      V p=e.where+V(cs(a)*r+11*t,-2-76*sn(t*pi)*noise(j,i,13)*e.force,sn(a)*r+33*t);
      float rad=(.19f+1.68f*sq(noise(j,i,16)))*sn(pi*t)*e.force;
      pearl(p,rad,1+.42f*noise(j,i,64));
   }
 }
 // The two paws shear bubbly ribbons off the surface on each forward stroke.
 if(swim)for(int j=0;j<2;j++)for(int i=0;i<82;i++){
   float t=frac(noise(i,j,5)+f*.067f),r=swim*sn(t*pi),d=j*2-1;
   float q=frac((cycle+pi*j)/tau+.03f-.29f*t);
   float z=path(q,{{0,64},{.11f,65},{.34f,31},{.53f,-17},{.68f,-11},{.81f,21},{1,64}});
   float y=path(q,{{0,-8},{.15f,-11},{.37f,-52},{.51f,-62},{.7f,-31},{.86f,-13},{1,-8}});
   V p=axes(d*(17+5*sn(tau*q))+randpm(i,j)*11,y+11*t+randpm(i,j,13)*9,z-39*t+randpm(i,j,81)*11);
   pearl(p,(.07f+.83f*sq(noise(i,3)))*r,1.28f);
 }
}
void breakers(Entry e){
 float age=f-e.start;
 if(age<=0||age>57)return;
 float dt=age/24,k=e.force;
 // Two outgoing ripples, latter fanning out and losing height.
 for(int i=0;i<2;i++){
   float a=age-5.1f*i;
   if(a<0)continue;
   float radius=(7+82*sqrt(a/23))*sqrt(k),amp=6*k*S(0,3,a)*S(48,12,a);
   s.grid(116,8,GLASS,[&](float u,float v){
     float angle=tau*u;
     float r=radius*(.921f+.063f*sn(3*angle+e.index))+(v-.5f)*15;
     float h=-.51f+amp*sq(sn(pi*v))*(1+.21f*sn(9*angle+5*dt));
     V p=e.where+V(r*sn(angle),h,r*cs(angle));
     return Point(p,V(.17f,.22f,0),u,v);
   },true);
 }
 // A broken crown, with a comb of thin jets where the rim buckles.
 for(int i=0;i<13;i++){
   float u0=(i+.64f*noise(i,e.index))/13,span=.035f+.072f*noise(i,8);
   float t=dt-.11f*noise(i,e.index,5);
   if(t<=0||t>1.26f)continue;
   float speed=129+103*noise(i,e.index,17),outward=58+70*noise(i,e.index,4);
   float y=(speed*t-242*t*t)*k;
   if(y<=.18f)continue;
   auto lip=[&](float u,float v){
     float a=tau*(u0+span*u)+.061f*sn(v*4+u*9+e.index);
     float crest=sn(7.4f*u+i)+.24f*sn(23*u-2*dt-i);
     float curl=.61f+.22f*crest+.058f*sn(35*u+e.index+16*dt)+.035f*sn(64*u-11*dt);
     float h=y*v*curl*sqrt(pos(sn(pi*u)))-4*sq(1-v);
     float r=(13+(.49f+.58f*v*v)*outward*t+3.12f*sn(17*u+7*v+.19f*f)+1.63f*sn(33*u+11*v+.29f*f))*sqrt(k);
     return e.where+V(sn(a)*r,h-.16f,cs(a)*r+13*t);
   };
   s.grid(63,14,GLASS,[&](float u,float v){
     V c={.84f,.25f+.54f*sq(v),.27f*g(v,1,.11f)};
     return Point(lip(u,v),c,u,v);
   });
   s.tube(61,5,FOAM,rgb(0xd7fbff),[&](float u){return lip(u,1);},[&](float u){return (.17f+.32f*sn(pi*u))*S(0,8,y);});
   for(int j=0;j<29;j++){
     float u=noise(j,i,103),flight=frac(noise(j,i,74)+t*1.62f);
     V p=lip(u,1)+V(randpm(i,j)*8,12*sn(pi*flight),randpm(j,i)*5)*flight;
     pearl(p,.68f*sn(pi*flight)*S(0,9,y),1.42f,TEAR);
   }
 }
 for(int i=0;i<303;i++){
   float t=dt-.145f*noise(i,e.index,5);
   if(t<=0||t>1.41f)continue;
   float a=tau*noise(i,e.index,51),v=(96+187*noise(i,e.index,3))*sqrt(k);
   float r0=7*k,r=r0+t*(34+131*noise(i,e.index,8))*sqrt(k);
   V p=e.where+V(cs(a)*r,t*(v-233*t),sn(a)*r+31*t);
   if(p.y<=0)continue;
   float size=(.146f+1.14f*high(noise(i,e.index,22)))*sqrt(k)*S(0,4,p.y);
   pearl(p,size,1+1.91f*sq((v-466*t)/241),TEAR);
 }
}
void bow(){
 if(f<62)return;
 float growth=S(62,73,f);
 for(float d:{-1.f,1.f}){
   auto crest=[&](float t,float v){
     float b=3.4f+1.39f*sn(t*21-.26f*f)+.84f*sn(t*65+.36f*f);
     float x=12+51*t+(v-.5f)*18;
     float z=19-89*t*t+(v-.5f)*15;
     float y=growth*sqrt(pos(sn(t*pi)))*sq(sn(v*pi))*b-6*sq(cs(pi*v));
     return V(head.x+d*x,y-.11f,head.z+z);
   };
   s.grid(79,12,GLASS,[&](float t,float v){return Point(crest(t,v),V(.46f,.31f,.11f),t,v);});
   for(int i=0;i<84;i++){
     float t=frac(.028f*f+noise(i,d>0?5:6)),w=frac(noise(i,7)+.013f*f);
     V p=crest(t,.5f+.23f*randpm(i));
     p+=V(4*randpm(i,16),5*sn(w*pi)*noise(i,12),9*randpm(i,28));
     pearl(p,(.09f+.67f*sq(noise(i,44)))*growth*sn(t*pi)*sn(w*pi),1.33f,TEAR);
   }
 }
}
// The curved transmission in the source goggle plate becomes the splash.
// Preserve the opaque depth pass so airborne beads vanish behind fur and so a
// bent background ray cannot pull the tiger to the front of its own whiskers.
vector<V> waterNegative;
vector<float> waterDepth;
void glass(){
 if(f<45)return;
 auto base=std::move(s.color);auto depth=std::move(s.z);
 s.verts.clear();s.tri.clear();s.LS=0;
 for(int j=0;j<5;j++)breakers(entry(j));
 bow();
 s.shoot([&](Surface a,int x,int y){
    int i=(y/s.ss)*s.w+x/s.ss;float d=-s.cam.f.inverse(a.p).z;
    if(d*depth[i]>1)return base[i];
    V n=a.n,r=reflect(a.view,n);
    float edge=high(1-sat(dot(a.view,n)));
    bool bead=a.mat==TEAR||a.mat==FOAM;
    float magn=(bead?2.19f:10.73f*a.c.x)*s.w/1024;
    float ix=x/float(s.ss)-magn*n.x,iy=y/float(s.ss)+magn*n.y;
    V through=sample(base,s.w,s.h,ix,iy);
    float hot=g(r.x,-.48f,.21f)*g(r.y,.68f,.24f)+1.26f*g(r.x,.06f,.19f)*g(r.y,.24f,.16f);
    float foamy=bead?.51f:(.19f*a.c.y+.21f*a.c.z);
    V refl=mix(V(.019f,.176f,.21f),V(1.21f,1.28f,1.23f),S(-.27f,.38f,r.y));
    float amount=bead?.76f:sat(.14f+.56f*a.c.x)*S(-5.6f,1.66f,a.p.y);
    V wet=mix(through*V(.19f,.66f,.79f),refl,.29f+.47f*edge)+V(.62f,.89f,1.05f)*(1.09f*hot+.53f*foamy+.34f*edge);
    return mix(base[i],wet,amount);
 },[&](int x,int y){return base[y*s.w+x];});
 for(int j=0;j<s.w*s.h;++j)s.z[j]=max(s.z[j],depth[j]);
 waterNegative=std::move(base);
 waterDepth=std::move(depth);
}
