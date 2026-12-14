// The return is only visible through a real, recessed stop. Each eye has
// its own projected moon ray, brow, lids and nearby occluders.
namespace B {
enum Surface{BARK=1,RUSH,FUR,NOSTRIL,GLASS,EAR,HORN,GRASS,DROP,RETINA=100};
struct Stop{
  Basis frame;float r,open,light;
  float gain(V p,V ray,V source)const{
   V q=frame.inv(p);
   float z=dot(source,frame.z);if(z<.11f)return 0;
   float u=-q.z/z;
   float a=(q.x+u*dot(source,frame.x))/r;
   float b=(q.y+u*dot(source,frame.y))/(r*.73f);
   float moon=ease(.02f,.44f,z)*ease(1.f,.78f,a*a+b*b)*ease(open,open-.18f,abs(b));
   float err=len2(source+ray);
   float cone=.48f+.52f*expf(-err*9.1f);
   float k=rad(q.x/r,q.y/(.72f*r));
   return moon*cone*ease(.26f,.794f,-dot(ray,frame.z))*light*(.22f+.91f*gauss(k*1.49f));
  }
};
struct Grove{
 Scene s;vector<Stop> eyes;
 Camera cam;float t,moon;
 V key,eye;
 Grove(float time):t(time){
   s.tris.reserve(299000);
   float u=ease(0,1,t);
   eye={-.82f+1.21f*u,1.04f+u*.138f,7.67f-.36f*u};
   cam.look(eye,{.03f,1.026f+.376f*u,0},50.1f+1.7f*u);
   moon=ease(.013f,.242f,t);
   key=unit(V(.023,.019f+.088f*moon,1));
 }
 void pupil(Basis b,float r,float lift,float blink,float intensity){
   int id=eyes.size();
   eyes.push_back({b,r,blink,lift*intensity});
   // Thin concave bowl behind a convex iris.
   mesh(s,23,7,[&](float u,float v){
     float a=tau*u,k=.967f*v;
     return b.at(r*k*cosf(a),.73f*r*k*sinf(a),-r*(.174f+.095f*(1-k*k)));
   },[&](float,float){return Ink(0x3d2418,RETINA+id);});
   mesh(s,32,8,[&](float u,float v){
     float a=u*tau,k=.89f+.526f*v;
     return b.at(r*k*cosf(a),r*.73f*k*sinf(a),r*(.063f-.46f*v*v));
   },[&](float u,float v){return Ink(mix(rgb(0x8e5125),rgb(0x0d0c16),sat(1.29f*v+.26f*sinf(115*u))),GLASS);});
   for(int k:{-1,1}){
    mesh(s,22,5,[&](float u,float v){
      float x=2*u-1,h=sqrtf(sat(1-x*x));
      return b.at(x*r*1.53f,k*r*h*mix(.79f*blink,1.14f,v),r*(.189f-.82f*sq(x)-.65f*v));
    },[&](float,float v){return Ink(mix(rgb(0x301922),rgb(0x9b6040),v),FUR);},false);
   }
 }
 void head(Basis b,float size,float lift,int id,bool stag){
   const bool big=id<3;
   auto point=[&](float u,float v){
     V h=spline({{-.08,.017,.018},{-.036,.155,.149},{.096,.221,.184},{.211,.177,.148},{.331,.127,.111},{.44,.092,.091},{.508,.063,.073},{.539,.023,.016}},v);
     return b.at(size*(h+O)*V(1,powSign(cosf(tau*u),.82f),powSign(sinf(tau*u),.84f)));
   };
   mesh(s,big?48:24,big?44:21,point,[&](float u,float v){
      float y=cosf(u*tau);V c=rgb(0x9a623f);
      if(y>.71f)c=rgb(0x82432b);
      if(id%3==1)c=mix(c,rgb(0xbc845b),ease(.95f,.997f,y)*ease(.67f,.41f,v));
      if(id%4==3)c=mix(c,rgb(0x703d2a),.44f);
      c*=.908f+.091f*noise(v*16+id,u*8);
      if(y<-.31f)c=rgb(0xd49c73);
      if(v>.593f&&y<.31f)c=rgb(0xf2d5a4);
      if(v>.815f&&y>-.49f)c=rgb(0x1d1d26);
      return Ink(c,FUR);
   });
   for(int k:{-1,1}){
     float g=k;
     // Inward-looking medial corner, lateral edge tucked into the cheek.
     V p=b.at(size*V(.192,.069,g*.164f));
     V outward=unit(.914f*b.x+.516f*g*b.z+.329f*b.y);
     V side=unit(cross(b.y,outward));
     Basis orbital{p,side,cross(outward,side),outward};
     float blink=1-.993f*gauss((t-.23f-.63f*randf(id,38))/.016f)-.98f*gauss((t-.937f-.047f*randf(id,19))/.011f);
     float w=size*.055f;
     ell(s,orbital,{0,0,-w*.911f},{w*1.41f,w*1.37f,w*.556f},Ink(0x562e20,FUR),18);
     pupil(orbital,w,ease(.51f,.92f,lift),blink,1-.41f*randf(id,53));
     twig(s,b.at(size*V(.054,.115,g*.132)),b.at(size*V(.197,.153,g*.153)),b.at(size*V(.284,.086,g*.111)),size*.026f,size*.011f,Ink(0xe5ba87,FUR),7,6);
     twig(s,b.at(size*V(.354,-.072,g*.081)),b.at(size*V(.449,-.048,g*.101)),b.at(size*V(.512,-.048,g*.067)),size*.008f,size*.004f,Ink(0x211b1d,NOSTRIL),6,5);
     ell(s,b,size*V(.487,.027,g*.087),size*V(.028,.016,.013),Ink(0x130f1a,NOSTRIL),12);
     float turn=.19f*sinf(t*18+id*4+k)+.56f*gauss((t-.264f-.024f*id-.03f*k)/.042f);
     Basis ear=b.shift(size*V(.002,.1,g*.121)).yaw(g*(.767f+.22f*turn)).roll(-.273f-turn);
     auto auricle=[&](float u,float v){
       float f=powf(sat(sinf(pi*v)),.71f),d=2*u-1;
       return ear.at(size*V(-.196f*v+.091f*sq(d)*f,.206f*v+.106f*d*f,g*(.246f*v+.037f*sq(d)*f)));
     };
     mesh(s,11,18,auricle,[&](float u,float v){
       float h=abs(u-.5f);
       return Ink(v>.87f?0x41211e:h>.393f?0xedcfa2:h>.295f?0xba7b51:0x75403d,EAR);
     },false);
     if(stag)antler(b,size,k);
   }
   ell(s,b,size*V(.484,.018f,0),size*V(.061,.059,.087),Ink(0x14111b,NOSTRIL),21);
 }
 void antler(Basis b,float scale,float side){
   V base=b.at(scale*V(.014,.13,.074f*side));
   auto pt=[&](float u){
    V v=spline({{0,0,0},{-.062,.182,.074},{-.112,.344,.238},{-.214,.496,.472},{-.235,.708,.602},{-.064,.89,.573}},u);
    return base+b.dir(scale*V(v.x,v.y,v.z*side));
   };
   tube(s,32,9,pt,[&](float u){return V(scale*(.049f-.046f*u));},Ink(0xb39169,HORN));
   for(int i=0;i<4;i++){
    float f=.173f+i*.174f+.018f*signedf(i,side);
    V p=pt(f);
    float spread=i<1?.041f:-.183f+.059f*signedf(i,49);
    V d=b.dir(scale*V(i<1?.223f:.137f+.057f*randf(i,1),.206f+.163f*randf(i,3),side*spread));
    twig(s,p,p+d*.346f+b.z*side*.063f+b.x*.051f,p+d,scale*.03f,.002f,Ink(0xc6a77d,HORN),11,7);
   }
 }
 void deer(int id,V shoulder,float scale,float start,float yaw,bool stag=false){
   float u=ease(start,start+(id==0?.204f:.148f+.084f*randf(id,35)),t);
   float breath=.019f*sinf(t*24+id*1.61f);
   bool big=id<3;
   Basis body=frame(shoulder+Y*breath,xz(yaw));
   auto trunk=[&](float a,float u){
      V q=spline({{-1.12,.016,.025},{-1.02,.295,.201},{-.814,.386,.261},{-.517,.342,.278},{-.258,.366,.265},{-.063,.411,.238},{.088,.305,.185},{.157,.108,.118},{.166,.002,.002}},u);
      return body.at(scale*V(q.x,q.y*cosf(tau*a),q.z*sinf(tau*a)));
   };
   mesh(s,big?32:17,big?32:18,trunk,[&](float a,float){
     return Ink(cosf(tau*a)<-.54f?0xe2b995:0x9c5f3b,FUR);
   });
   for(int side:{-1,1})for(int f:{0,1}){
     V h=body.at(V(f?-.896f:-.059f,-.09f,side*.171f)*scale);
     V e=h+body.x*(f?-.176f:.09f)*scale-Y*(.464f*scale),g=e-Y*(1.76f*scale);
     twig(s,h,mix(h,e,.52f)+body.x*.09f,e,.174f*scale,.070f*scale,Ink(0x844832,FUR),6,8);
     s.tube(e,g,.068f*scale,.038f*scale,Ink(0x543131,FUR),8);
   }
   if(big)for(int i=0;i<13388;i++){
    float a=randf(i,12),v=.047f+.889f*randf(i,36);
    V n=unit(body.dir({.28f*(v-.5f),cosf(tau*a),sinf(tau*a)}));
    V p=trunk(a,v);
    V edge=unit(cross(n,body.x))*.008f;
    V q=p+scale*unit(.51f*n-body.x-.39f*Y)*(.019f+.031f*randf(i,39));
    V coat=(cosf(tau*a)<-.57f?rgb(0xc98763):rgb(0x945b39))*(.68f+.664f*randf(i,13));
    s.stri(p-edge,p+edge,q,n,n,n,Ink(coat,FUR));
   }
   if(!stag&&big)for(int k:{-1,1})for(int j=0;j<34;j++){
      float a=(k>0?.18f:.82f)+.076f*signedf(j,id),v=.131f+.624f*randf(j,34);
      float h=.004f+.006f*randf(j,42);
      mesh(s,7,3,[&](float f,float g){return trunk(a+g*h*cosf(tau*f),v+g*h*1.63f*sinf(tau*f))+Y*.006f+body.z*(k*.009f);},[](float,float){return Ink(0xe4b37f,FUR);},false);
   }
   V forward=unit(V(eye.x-shoulder.x,0,eye.z-shoulder.z));
   float swivel=(.46f+.33f*randf(id,10))*signedf(id,39)*(1-u)+.147f*sinf((11+3*randf(id,1))*t+id*6)+.172f*signedf(id,48)*u;
   if(id==0)swivel+=.805f*ease(.772f,.98f,t);
   V facing=rotate(forward,Y,swivel);
   float high=(id==0?1.054f:id==1?1.141f:.972f+.133f*signedf(id,73));
   V p=body.p+scale*(body.x*(.54f-.36f*u)+facing*.224f+Y*(-.243f+high*u+.045f*sinf(t*15+id)*u));
   V nape=body.at(scale*V(-.037,.034,0));
   V middle=mix(nape,p,.56f)+Y*(scale*(.171f-.094f*u));
   mesh(s,big?29:14,21,[&](float a,float v){
     V q=arc(nape,middle,p,v),d=unit(arc(nape,middle,p,v+.02f)-arc(nape,middle,p,v-.02f));
     V y=unit(cross(body.z,d)),z=unit(cross(d,y));
     return q+scale*((.236f-.105f*v)*y*cosf(a*tau)+(.199f-.083f*v)*z*sinf(a*tau));
   },[&](float a,float v){
      float y=cosf(a*tau);
      return Ink(mix(rgb(0x915535),rgb(0xe6bd8b),ease(-.61f,-.91f,y)*ease(.32f,.78f,v)),FUR);
   });
   V h=unit(cross(facing,Y));
   if(big)for(int i=0;i<4241;i++){
     float a=randf(id,i)*tau,f=randf(i,42);
     V d=unit(p-nape),n=h*cosf(a)+unit(cross(h,d))*sinf(a);
     V x=arc(nape,middle,p,f)+scale*n*(.201f-.079f*f);
     V r=unit(cross(n,d))*.008f;
     s.stri(x-r,x+r,x+unit(n*.39f-Y)*.057f,n,n,n,Ink(mix(rgb(0x643f2f),rgb(0xce915a),randf(i,3)),FUR));
   }
   float angle=-1.101f+.596f*u+.084f*sinf(t*16+id)+.068f*signedf(id,86)*u;
   head(frame(p,facing).roll(angle).pitch(.137f*sinf(t*(7+id*.31f)+id)),scale*(scale<.85f?1.22f:1.077f),u,id,stag);
 }
 void trees(){
   for(int i=0;i<94;i++){
    V root=V(signedf(i,8)*16,-.33f,-6.62f-12*randf(i,25));
    float w=.084f+.388f*randf(i,37);
    V d=V(.947f*signedf(i,42),10,.38f*signedf(i,56));
    V bend=root+.47f*d+X*(.37f*signedf(i,66));
    Ink bark(0x201d31,BARK);
    twig(s,root,bend,root+d,w,w*.43f,bark,13,8);
    for(int k=0;k<6;k++){
      V p=arc(root,bend,root+d,.157f+.367f*randf(k,i));
      V q=p+V(signedf(k,i+22)*2.65f,1.116f+.442f*signedf(k,i+3),.793f*signedf(i,k));
      twig(s,p,mix(p,q,.571f)-Y*.27f,q,w*.411f,.023f,bark,7,5);
      for(int j=0;j<3;j++){
        V n=mix(p,q,(.21f+j*.24f));
        twig(s,n,n+Y*.47f,n+Y*1.23f+X*signedf(i,j+k),.031,.004,bark,4,4);
      }
    }
    for(int j=0;j<6;j++){
      V p=root+Y*(1.347f*randf(i,5+j));
      V q=root+xz(j*1.047f)*w*2.62f;
      twig(s,p,mix(p,q,.5f),q,w*.62f,w*.257f,bark,4,6);
    }
   }
 }
 void reeds(){
   for(int j=0;j<122;j++){
     float x=signedf(j,12)*6.1f,z=-4.4f+7.9f*randf(j,15);
     if(z>1.51&&abs(x)<1.61f)z-=5.2f;
     float scale=.66f+randf(j,33)*.74f;
     for(int i=0;i<23;i++){
       float h=.23f+scale*(.27f+.57f*randf(i,j));
       V p(x+.23f*signedf(i,j+4),-.125f,z+.33f*signedf(i,j+11));
       float bend=.094f*sinf(11*t+p.x*3+p.z*2);
       V d=V(.31f*signedf(j,i)+bend,h,.19f*signedf(i,j+16));
       V q=p+d;V m=mix(p,q,.54f)+Y*(.21f*h);
       if(i<2){
         twig(s,p,m,q,.008,.005,Ink(0x3c392e,RUSH),6,4);
         Basis b=frame(q,q-m);
         ell(s,b,{.068,0,0},{.125,.022,.021},Ink(0x5e3726,GRASS),9);
       }else{
         V w=unit(cross(d,xz(i*2.39996f)))*(.017f+.024f*randf(i,24));
         V n=arc(p,m,q,.59f);
         s.tri(p,n+w,q,Ink(0x41715a,RUSH));s.tri(p,q,n-w,Ink(0x49665a,RUSH));
       }
     }
   }
 }
 void build(){
   trees();reeds();
   deer(0,{-1.22f,.893f,1.58f},1.093f,.058f,.62f);
   deer(1,{.299f,.604f,1.753f},.695f,.364f,2.25f);
   deer(2,{1.69f,.86f,-1.14f},1.068f,.227f,2.19f,true);
   deer(3,{-2.64f,.759f,-.12f},.846f,.442f,.765f);
   deer(4,{-3.364f,1.12f,-1.924f},.997f,.688f,.89f,true);
   deer(5,{3.05f,.716f,-1.478f},.837f,.313f,2.48f);
   deer(6,{-.086f,1.241f,-3.61f},1.04f,.563f,2.15f);
   deer(7,{-3.047f,1.894f,-4.08f},1.13f,.422f,1.18f);
   deer(8,{.72f,1.857f,-4.19f},1.074f,.708f,1.74f);
   deer(9,{4.385f,.767f,-3.71f},1.011f,.601f,.91f);
   deer(10,{-5.082f,1.56f,-4.24f},1.116f,.314f,.44f);
   deer(11,{-1.018f,.987f,-2.87f},.823f,.773f,2.14f);
   deer(12,{3.661f,1.599f,-4.663f},1.186f,.445f,2.46f);
 }
 V sky(V r)const{
   float shafts=.51f+.29f*noise(r.x*17,r.y*2)+.16f*noise(r.x*34,r.y*5);
   return mix(rgb(0x204461),rgb(0x517ea1),sat(.37f+.45f*shafts+.53f*moon-.72f*r.y));
 }
 V surface(Pixel a,const Raster& )const{
   int m=a.ink.mat;V c=a.ink.color,n=a.n;
   float up=sat(.5f+.64f*n.y),front=sat(dot(n,key)),rim=sq(1-a.nv);
   if(m>=RETINA){
     float f=control?0:eyes[m-RETINA].gain(a.p,a.ray,key);
     return c*V(.49,.47,.53)+V(3.06f,1.53f,.193f)*(moon*f);
   }
   float d=powf(sat((a.d-5.4f)/18),1.37f);
   float fog=sat(.094f+d*.86f+.11f*noise(a.p.x*1.87f,a.p.z*1.28f));
   V haze=V(.203,.353,.492)*(.67f+.36f*moon+.21f*gauss((a.p.y-1.09f)*1.6f));
   if(m==BARK){
     float s=fractal(a.p.x*11+a.p.z*14,a.p.y*3.4f,3);
     return mix(c*(.28f+.07f*s+.19f*front),haze,.12f+.77f*fog);
   }
   if(m==NOSTRIL||m==GLASS)return c*.59f+V(.15,.28,.48)*shine(dot(unit(key-a.ray),n))*(.13f+.42f*moon);
   V light=V(.115,.154,.211)+V(.23,.31,.51)*up+(V(.433,.502,.67)*(.187f+.694f*moon)*front);
   V col=c*light*(1-.35f*a.ao)+V(.176,.296,.381)*rim*(.21f+.89f*up);
   if(m==RUSH||m==GRASS)col*=.72f+.144f*noise(a.p.x*4,a.p.z*6);
   else if(m==FUR){
     float fur=noise((a.p.x+a.p.z*.36f)*96,a.p.y*27+a.p.z*8)+.34f*noise(a.p.x*172,a.p.y*124);
     col*=1+.118f*fur;
   }
   if(m==HORN)col+=V(.09,.108,.14)*up;
   if(m==EAR)col+=V(.112,.036,.014)*front;
   return mix(col,haze,fog*.67f);
 }
 Frame print(int w,int h){
   Negative f(w,h,2);Sun light={key,O,8.33f,0,0};
   f.expose(s,cam,light,*this,.14f);
   Frame water(w,h);
   Camera reflected;reflected.look(eye*V(1,-1,1),eye*V(1,-1,1)+cam.b.z*V(1,-1,1),cam.fov);
   Raster r(w,h);r.draw(s,reflected,light);
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
    int k=x+w*y;V v=raydir(r,x,y);
    if(r.ids[k]<0){water.pix[k]=sky(v);continue;}
    V p=reflected.b.p+v/r.z[k],n=unit(r.normal[k]);if(dot(n,v)>0)n=-n;
    water.pix[k]=surface({p,n,unit(v),s.tris[r.ids[k]].ink,1/r.z[k],-dot(n,unit(v)),dot(n,key),1,0,k,x,y},r);
   }
   for(int y=h/3;y<h;y++)for(int x=0;x<w;x++){
    int i=x+y*w;
    V v=cam.b.z+(cam.b.x*(x-.5f*(w-1))+cam.b.y*(.5f*(h-1)-y))/cam.focal(w);
    if(v.y>=0||eye.y+v.y*f.depth[i]>0)continue;
    V q=eye-v*(eye.y/v.y);
    float g=noise(q.x*3+t,q.z*26-t*4)+.45f*noise(q.x*11+t*3,q.z*61+t*4);
    float r=rad(q.x+1.22f,q.z-1.73f);
    g+=.93f*sinf(31*r-t*22)*gauss((r-3.1f*t)*1.88f);
    V c=water.bilerp(x+g*2*w/1024.f,h-y+g*18*w/1024.f);
    f.f.pix[i]=c*V(.48,.59,.72)+V(.036,.089,.132)*(.81f+.35f*g)+V(.31,.51,.72)*ease(.68f,1.27f,g)*moon;
    f.depth[i]=-eye.y/v.y;
   }
   f.focus(mix(5.78f,6.21f,ease(.27f,.73f,t)),4.46f,.16f);
   f.f.halo(.43f,.58f,.005f);
   return f.print(.27f,.165f,.005f,.70f,.016f);
 }
};
Frame shoot(int w,int h,float t,int){Grove forest(t);forest.build();return forest.print(w,h);}
}
