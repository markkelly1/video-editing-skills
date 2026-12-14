// A glass-sided view of a load cell and a registered volume of echo returns.
#pragma once
namespace echo{
enum{IRON,BRASS,RUBBER,STAIN,SCREW,RUST,LED,GAUGE};
Ink iron(0x303846,IRON),blue(0x102d39,RUBBER),copper(0xe1723e,BRASS),gold(0xdbaf60,BRASS),burnt(0xa8381e,RUST),silver(0xa6b7b8,STAIN),black(0x191418,SCREW),lamp(0xfad8a1,LED);
struct Specimen{
 float frame,load,press,span,phase;
 Specimen(float f):frame(f){
   float push=ease(11,47,f),more=ease(54,97,f),relief=ease(114,143,f);
   load=.142f*push+.318f*more-.311f*relief+.018f*sinf(f*.329f)*more;
   press=.446f*ease(15,0,f);
   span=.059f+.466f*ease(28,57,f)+1.003f*ease(61,82,f)+.741f*ease(86,106,f);
   phase=f*.112f;
 }
 float bend(float x)const{return load*(sq(x/3.211f)-1);}
 V spot(float x,float h,float z)const{return {x,h+bend(x),z};}
 void machine(Press&s){
   // Polished support rollers. Beam end profiles and the top and bottom rolled edges.
   for(float k:{-1.f,1.f}){
     float x=k*3.211f;
     V center={x,-1.411f,0};
     s.tube(center-Z*.921f,center+Z*.921f,.356,.356,silver,46);
     s.cushion(Basis{center-Y*.54f},V(1.39,.75,1.942),.176f,iron);
     s.cushion(Basis{center+Z*.907f-Y*.29f},V(.938,1.236,.208),.169f,burnt);
     for(int i=0;i<3;i++){
       s.tor(center+Z*(.981f+i*.043f),X,Y,.354f-.032f*i,.044f,i==1?silver:gold);
     }
     s.tube(center+Z*.94f,center+Z*1.176f,.176,.176,black,8,true,false);
     s.tube(center+Z*1.17f,center+Z*1.214f,.11,.098,silver,16);
     for(float m:{-1.f,1.f})s.tube(center+V(.28f*m,-.51,1.01),center+V(.28f*m,-.51,1.11),.079,.076,gold,6,true,false);
     Basis b=Basis{spot(4.267f*k,0,0)}.roll(k*atanf(.814f*load));
     s.cushion(b.shift({0,.893,0}),V(.224,.314,1.17),.066f,iron);
     s.box(b,{0,-.087,0},V(.224,1.753,.566),iron);
     s.cushion(b.shift({0,-.94,0}),V(.224,.244,1.74),.06f,iron);
     for(float y:{.861f,-.91f})s.tube(b.at(k*.09f,y),b.at(k*.16f,y),.089,.078,gold,16);
     for(int i=0;i<3;i++){
        V u=V(k*(5.193f+.252f*i),-2.1f,-1.1f);
        s.rod(u,u+Y*6,.267,i?iron:copper,24);
        for(int j=0;j<16;j++)s.tor(u+Y*(j*.321f),X,Z,.268,.032,silver,27,6);
     }
   }
   for(float k:{-1.f,1.f}){
     auto lip=[&](float y,float z,float r,Ink m){
      s.sweep(72,10,m,[&](float v){return spot(8.49f*(v-.5f),y,z*k);},[&](float t){return V(r);},Z);
     };
     lip(1.04f,.567f,.022f,silver);lip(.782f,.523f,.019f,iron);
     lip(-1.055f,.835f,.022f,iron);lip(-.926f,.776f,.013f,silver);
     s.patch(73,5,iron,[&](float t,float u){return spot(8.45f*(t-.5f),1.045f,.568f*u*k);});
   }
   // A hydraulic ram with a copper shoe and a mechanical load dial.
   Basis piston={{0,1.053f+press-load,0}};
   s.cushion(piston.shift({0,.129,0}),V(1.528,.257,1.17),.058,copper);
   s.cushion(piston.shift({0,.26,0}),V(1.283,.18,.956),.048,blue);
   s.lathe(piston,silver,{{.318,.478},{.422,.474},{.479,.396},{.534,.384},{.567,.338},{2.74,.338},{2.8,0}},54);
   for(int i=0;i<9;i++)s.tor(piston.at(0,.511f+.078f*i),X,Z,.364,.027,i%2?black:gold,44);
   for(int i=0;i<18;i++)s.box(piston,{(i-8.5f)*.081f,.113,.582},V(.042,.147,.021),i%4?black:lamp);
   s.lathe({{0,1.97f,0}},burnt,{{0,.285},{0,.482},{.1,.552},{.136,.54},{.178,.468},{.92,.467},{1.02,.556},{1.26,.54},{3.31,.556}},60);
   for(int i=0;i<8;i++)s.tor({0,2.267f+i*.073f,0},X,Z,.474,.017,black,40);
   Basis dial={{1.112f,1.96f,.314f}};
   s.rod({0,2.376,0},dial.p,.082,copper,12);
   s.tube(dial.p,dial.at(0,0,.161),.413,.397,gold,52);
   s.tube(dial.at(0,0,.161),dial.at(0,0,.185),.347,.347,Ink(0xe6dbb9,GAUGE),64);
   s.tor(dial.at(0,0,.194),X,Y,.365,.027,silver,62);
   for(int i=-12;i<=12;i++){
     V d=xy(pi*.5f+.179f*i);
     s.rod(dial.at(0,0,.19)+d*.286f,dial.at(0,0,.19)+d*(i%3?.249f:.209f),.009f,i<-7?burnt:black,5);
   }
   s.rod(dial.at(0,0,.21),dial.at(0,0,.21)+xy(3.427f-load*7.37f)*.271f,.014,burnt,8);
   s.ball(dial.at(0,0,.21),V(.036f),gold);
   s.cord(piston.at(-.585,.278,-.316),{-1.72,1.8,-.316},{-1.38,3.741,0},{-.37,3.6,0},.074,.074,blue,41,11);
   // Recessed baffles and copper pipes behind the volume.
   s.box({0,0,-4.56},{24,17,.2},blue);
   for(int i=-9;i<=9;i++){
     float x=.816f*i;
     s.box({x,.132,-4.21},V(.683,8,.31),iron);
     for(int k=0;k<9;k++)s.box({x,1.413f+k*.16f,-4.046f},V(.488,.061,.054),black);
     s.rod({x,-4,-3.86},{x,.3,-3.86},.084,copper,10);
   }
   s.cushion(Basis{{0,-2.488f,0}},V(11,.584,2.08),.097,iron);
   for(int j=0;j<3;j++)s.rod({-5.3f,-2.285f-.114f*j,1.03f},{5.3f,-2.285f-.114f*j,1.03f},.031f,copper,12);
 }
};
struct Volume{
 Lens &l;
 Specimen &part;
 Frame energy;
 float focal;
 Volume(Lens &lens,Specimen &specimen):l(lens),part(specimen),energy(l.w,l.h),focal(l.cam.focal(l.w)){}
 void add(V p,V c){
   V q=l.cam.b.inv(p);float u=l.w*.5f-.5f+q.x*focal/q.z,v=l.h*.5f-.5f-q.y*focal/q.z;
   int x=int(u),y=int(v);if(x<0||x>=l.w-1||y<0||y>=l.h-1)return;
   if(q.z>l.depth[x+l.w*y]+.013f)return;
   float a=u-x,b=v-y;
   energy.at(x,y)+=c*((1-a)*(1-b));energy.at(x+1,y)+=c*(a*(1-b));energy.at(x,y+1)+=c*((1-a)*b);energy.at(x+1,y+1)+=c*(a*b);
 }
 void image(){
   const int nx=872,nz=81;
   float scale=sq(focal/l.cam.focus)*(8.428f/nx)*(.66f/nz);
   V high={.576f,1.08f,1.34f},low={.134f,.526f,.832f},metal={1.69f,1.34f,.896f};
   float widen=part.span;
   for(int i=0;i<nx;i++){
    float x=8.43f*((i+.5f)/nx-.5f);
    float sweep=bell((x-3.97f*sinf(part.phase*.54f-1.17f))/.123f);
    float probe=sq(cosf(part.phase-.22f*x))*.31f+.69f;
    for(int j=0;j<nz;j++){
     // Across the web the emitters steer a fan. Test the rough slit before accepting a floor return.
     float z0=.214f*signedf(i,j+153),z1=.815f*((j+.5f)*2/nz-1);
     float x0=x+.115f*signedf(i+267,j),z=.5f*(z0+z1);
     float rag=.096f*noise(x*.91f,z*5)+.041f*noise(8*x,z*11);
     float u=(x*.5f+.5f*x0+.18f*z)/widen;
     float d=sq(u)+.42f*sq(z/.524f);
     float aperture=ease(1.06f,.95f,d)*ease(.096f,.325f,widen);
     float bottom=control?1.f:1-aperture;
     float grain=.44f+.74f*randf(i*6123+j+324);
     float incidence=.34f+.66f*pow8(sat(1-.068f*sq(z1-z0)));
     float arrival=-.97f+.024f*signedf(j+3,i)+.059f*sq(z1-z0);
     V base=part.spot(x,arrival,z1);
     float line=probe*incidence*grain*scale;
     add(base,high*(line*bottom*(.514f+.71f*sweep)));
     add(base+Y*(.046f+.012f*signedf(j,i)),low*(line*bottom*.44f));
     add(base+Y*(.106f+.018f*signedf(j+86,i)),low*(line*bottom*.264f));
     float up=.836f+.083f*sq(z1)+.012f*signedf(i,j);
     add(part.spot(x,up,z1*.71f),high*line*(.17f+.41f*sweep));
     add(part.spot(x,up+.109f,z1*.673f),low*line*.17f);
     if(widen>.088f&&d<1.08f){
       float y=.317f-.611f*sqrtf(max(0.f,1-d))+.074f*x+rag+.094f*sinf(4.3f*x)+.047f*abs(sinf(12*x));
       float shape=.89f+.73f*ease(.61f,1,d)+.296f*noise(27*x,5*z);
       float rough=.014f*signedf(i+325,j);
       V a=part.spot(x0*.5f+x*.5f,y+rough,z);
       add(a,metal*(scale*aperture*shape*(.298f+.55f*sweep)*grain));
       add(a+Y*(.071f+.026f*noise(x*41,z*21)),high*scale*aperture*.094f);
       float branch=(x-.71f*z+.836f);
       if(abs(branch)<.372f){
         float y2=.26f+.69f*branch+.031f*noise(11*x,14*z);
         add(a+Y*y2,metal*scale*.48f*grain*aperture*ease(.372f,.121f,abs(branch)));
       }
     }
     // Stratified scatter samples live on each fan, with a weak travelling pulse in the metal.
     for(int k=0;k<8;k++){
       float v=(k+randf(i+167,j+k*817))*.125f;
       float y=.818f-v*1.799f;
       float pulse=pow16(sat(cosf(tau*v+1.18f*sq(z1)-part.phase*2.13f)));
       float texture=randf(j*277+k,i);
       float shadow=control?1:1-aperture*ease(.35f-.59f*sqrtf(max(0.f,1-d))+.08f,.35f-.59f*sqrtf(max(0.f,1-d))-.047f,y);
       V pos=part.spot(mix(x0,x,v),y,mix(z0,z1,v)*.586f);
       float fog=(.131f+.371f*sq(texture)+.144f*sweep)*scale*shadow*(.53f+1.34f*pulse)*(.82f+.43f*cosf(i*.386f));
       fog*=.52f+.43f*sq(sinf(.256f*i+v*2.37f));
       add(pos,low*fog);
     }
    }
   }
   Frame glow=energy;
   glow.blur(max(1,l.w/445));
   float tol=l.w/1024.f;
   for(int y=0;y<l.h;y++)for(int x=0;x<l.w;x++){
     V q=energy.at(x,y)*.47f+glow.at(x,y)*.53f;
     V c=l.f.at(x,y);
     auto glowMap=[](float p){return 1.246f*(1-expf(-p*.711f));};
     l.f.at(x,y)=c+V(glowMap(q.x),glowMap(q.y),glowMap(q.z));
   }
 }
};
void take(int f,int w,int h){
 Lens l(w,h);Press s;Specimen part(f);part.machine(s);
 float close=ease(12,121,f),t=f/143.f;
 V aim={-.041f,.065f+.134f*(1-close)-part.load*.28f,.0f};
 l.view(aim+V(5.577f-7.32f*close,2.165f-1.44f*close,13.5f-2.66f*close),aim,10.59f-1.468f*close,-.041f+close*.062f);
 l.light({-.741f,1.f,-.27f},{0,0,0},12);
 auto shader=[&](Sample a){
   if(a.m==LED)return a.base*1.31f;
   if(a.m==GAUGE)return a.base*.84f;
   V p=a.p,r=a.ref;
   float rim=pow4(1-a.nv),occ=1-.69f*a.ao;
   float grain=noise(9*p.x,p.y*125+p.z*31);
   float streak=bell((r.y-.312f+.015f*grain)*11.8f)+.47f*bell((r.y+.34f)*15);
   float spot=pow16(sat(dot(r,l.sun.dir)));
   float strip=bell((r.x+.43f)*9)*ease(-.42f,.58f,r.y);
   V base=a.base*(.225f+.24f*sat(a.n.y)+.39f*sat(a.nl)*a.sh+.04f*grain);
   V reflection=V(.71,.921,1.113)*(.369f*rim+.624f*strip+spot*.892f+streak*.43f);
   if(a.m==RUBBER)reflection*=.21f;
   if(a.m==BRASS||a.m==STAIN){
     base+=a.base*(.22f+.35f*sat(r.y));
     reflection*=mix(a.base,V(1),.23f);
     reflection+=V(1.067,.492,.267)*bell((r.x-.859f)*16)*.74f;
   }
   if(a.m==SCREW)reflection*=.46f;
   if(a.m==RUST)base+=a.base*.24f;
   float distance=ease(-1.08f,-4.06f,p.z);
   V c=(base+reflection)*occ;
   return mix(c,c*V(.078,.096,.145)+V(.004,.018,.039),distance);
 };
 l.shoot(s,shader,[](V v){return V(.008,.014,.028);});
 l.lensblur(l.cam.focus,29,1.076f,10);
 Volume(l,part).image();
 l.f.halo(.126,.58,.018);
 l.print(.567,.009,.835,1.16);
}
}
