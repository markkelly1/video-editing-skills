// The edge of the flooded pan, with recurved acacias and iron-stained grit.
float bank(float x,float z){
 float g=s(.272f,.971f,abs(z));
 float shift=g*(.6f*sinf(2.7f*z)+.3f*sinf(4*z+3)+.16f*noise(x*3,z*7));
 return floor(x+shift)+g*(.077f*noise(x*1.8f,z*2.4f)+.012f*noise(x*11,z*16))+.45f*s(-1.53f,-3.41f,z);
}
void wash(Raster& a,const Pair& m){
 for(int y=0;y<a.h;y++)for(int x=0;x<a.w;x++){
  V d=a.cam.ray((x+.5f)/a.w,(y+.5f)/a.w);
  float dither=noise(d.x*6+19,d.y*52)+.54f*noise(d.x*17,d.y*157);
  float h=d.y+.01f*dither;
  V c=mix(V(252,201,117),V(236,205,149),s(-.11f,-.03f,h));
  c=mix(c,V(135,178,146),s(-.04f,.104f,h));
  c=mix(c,V(41,119,121),s(.05f,.174f,h));
  c+=V(19,16,7)*s(.37f,.86f,dither);
  float disk=s(.079f,.077f,len(V(d.x+.143f,d.y-.032f,0)));
  a.at(x,y)=mix(c,V(255,237,177),disk);
 }
 for(int j=0;j<5;j++){
  P old={},bottom={};
  for(int k=0;k<=850;k++){
   float x=k*.002f-.9f,z=-34.f+5*j;
   float height=.044f*fbm(6*x+13,1+j*31,5)+.009f-.026f*j;
   V c=knots<V>(j/4.f,{{211,149,97},{185,112,66},{145,89,75},{124,93,79},{109,82,64}});
   P p=a.put(V(x*(-z),height*(-z),z),c),q=a.put(V(x*(-z),-5,z),mix(c,lime,.47f));
   if(k)a.quad(old,bottom,q,p);
   old=p;bottom=q;
  }
 }
}
void thorn(Raster& a,V root,float size,int id,V color){
 Dice d(id*211+774);
 V e=root+Y*(size*.42f)+X*(size*d.b()*.125f);
 a.reed(root,e,size*.041f,size*.022f,color,8);
 for(int j=0;j<12;j++){
  float az=tau*j/12;
  V dir(cosf(az),0,sinf(az));
  float reach=.31f+.45f*d.u();
  V high=e+(Y*(.28f+.19f*d.u())+dir*reach)*size;
  V join=mix(e,high,.49f)+dir*(.084f*size)-Y*(.072f*size);
  a.reed(e,join,.019f*size,.011f*size,color,6);
  for(int q=0;q<4;q++){
   V limb=high+V(.123f*d.b(),.044f*d.b(),.11f*d.b())*size;
   a.reed(join,limb,.009f*size,.002f*size,color,5);
   for(int z=0;z<5;z++){
    float rad=(.078f+d.u()*.136f)*size;
    V p=limb+V(.14f*d.b(),.034f*d.b(),.08f*d.b())*size;
    V c=mix(color,V(167,119,58),sq(d.u())*.37f);
    a.pod(p,X*rad,Y*(rad*.29f),Z*rad,6,9,[&](V p,V n,V q){
     return mix(c,V(224,137,61),.43f*sq(sat(dot(n,light))));
    });
   }
  }
 }
}
void prairie(Raster& a,const Pair&m){
 thorn(a,V(-5.63f,.19f,-5.38f),2.8f,1,V(48,75,71));
 thorn(a,V(-4.61f,.29f,-6.78f),1.65f,4,V(83,90,69));
 thorn(a,V(2.98f,.25f,-6.11f),1.34f,19,V(111,77,58));
 thorn(a,V(4.41f,.41f,-4.88f),2.54f,33,V(89,74,57));
 for(int j=0;j<28;j++){
  Dice d(j*49+9);
  float x=-13+21*d.u(),z=-7.1f-4.7f*d.u();
  thorn(a,V(x,.33f,z),.36f+.55f*d.u(),96+j,V(137,90,62));
 }
 for(int j=0;j<2350;j++){
  Dice d(853+j*23);
  float x=-6+12*d.u(),z=-2.14f-3.91f*d.u();
  if(j<275){x=-4.6f+8.8f*d.u();z=.74f+.97f*d.b();}
  float h=bank(x,z);if(h<.015f)continue;
  float height=(.053f+.213f*d.u())*(j<275?.67f:1.24f);
  V color=mix(V(92,65,43),V(232,161,69),d.u());
  for(int k=0;k<5;k++){
   V base=V(x,h-.021f,z);
   V top=base+Y*(height*(.54f+.54f*d.u()))+X*(height*(.52f*d.b()+.28f*sinf(6*m.t+z*7+x)));
   V c=mix(color,peach,.63f*d.u());
   a.tri(a.put(base-X*.011f,c*.76f),a.put(base+X*.008f,c),a.put(top,mix(c,lime,.35f)));
   if(k==2&&d.u()>.57f)a.reed(top,top+(top-base)*.28f,.012f,.002f,lime,4);
  }
 }
}
void mud(Raster& a,const Pair& m){
 // Each landing starts a ballistic crown and an expanding, damped ring.
 for(int e=0;e<7;e++){
  float launch=array<float,7>{.074f,.228f,.322f,.469f,.585f,.715f,.849f}[e];
  float age=(m.t-launch)*4.4f;
  if(age<0||age>.63f)continue;
  V center=array<V,7>{{{-.716f,0,.211f},{-.611f,0,.216f},{-1.308f,0,.24f},{-.604f,0,.18f},{-1.289f,0,.158f},{-.667f,0,.214f},{-.48f,0,.213f}}}[e];
  float force=e==1?1.37f:e==3?1.12f:.85f;
  for(int j=0;j<92;j++){
   Dice d(553+j*71+e*911);
   float a1=age-.071f*d.u();if(a1<0)continue;
   float az=tau*d.u();
   float push=.44f+.59f*d.u();
   V dir(cosf(az),0,sinf(az));
   V velocity=dir*(push*force)+Y*((.57f+1.54f*d.u())*force);
   V p=center+dir*.121f+velocity*a1-Y*(4.83f*a1*a1);
   if(p.y<max(.0f,bank(p.x,p.z)))continue;
   float size=.0053f+.018f*sq(d.u());
   V longAxis=norm(velocity-Y*(9.66f*a1)),side=norm(cross(longAxis,Z)),b=cross(side,longAxis);
   V col=j%4?mix(sage,peach,d.u()):lime;
   a.pod(p,longAxis*(size*(1.33f+.74f*s(.17f,0,a1))),side*size,b*size,5,8,[&](V p,V n,V d){
    return mix(midnight,col,s(-.37f,.11f,dot(n,light)));
   });
  }
 }
}
void pan(Raster& a,const Pair&m,const Sun& sun){
 // Shallow mesh and bands of colour along the normals of displaced mud.
 a.net(290,185,[&](float u,float v){
  float x=-7+13*u,z=-7.1f+10.65f*v;
  float y=bank(x,z);
  float smear=fbm(x*5+12,z*17,4);
  V c=mix(V(173,88,48),V(240,178,91),s(-.55f,.18f,smear));
  c=mix(c,V(248,205,129),.39f*s(.03f,.60f,smear));
  if(y<.039f)c=mix(V(94,67,57),c,s(-.017f,.053f,y));
  if(y<0)c=mix(midnight,V(46,119,121),s(-.57f,.33f,smear));
  return a.put(V(x,max(y,.0f),z),c);
 });
 prairie(a,m);
 // Erosion, footprints and ripple highlights in the pool.
 for(int j=0;j<700;j++){
  Dice d(165+j*16);
  float x=6*d.b(),z=4.3f*d.b();
  float y=bank(x,z);
  if(y<0)continue;
  float r=.012f+.065f*sq(d.u());
  V color=mix(V(132,66,36),peach,d.u());
  a.pod({x,y,z},X*r,Y*(.56f*r),Z*(.76f*r),5,8,[&](V p,V n,V d){return mix(color*.45f,color,s(-.24f,.14f,dot(n,light)));});
 }
}
void patina(Raster& a,Frame& out,const Pair& m,const Sun& sun){
 int w=out.w,h=out.h;
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int i=(y*a.w+x)*2;
  float z=a.z[i];
  float u=(x+.5f)/w,v=(y+.5f)/w;
  V q=a.cam.eye+a.cam.ray(u,v)*z;
  V c=out.at(x,y);
  if(z<9.f){
   float d=sun.test(q);
   if(q.y<.012f&&bank(q.x,q.z)<0){
    float wave=noise(q.x*7.f,q.z*34.f+.64f*m.t);
    float streak=noise(q.x*17+1.62f*m.t,q.z*74+3.81f*m.t);
    float ripple=0,stain=0;
    for(int j=0;j<2;j++)for(int k=0;k<2;k++){
     V foot=m.feet[j][k].pad;
     float r=len((q-foot)*V(1,0,1));
     float contact=s(.17f,-.035f,foot.y);
     ripple+=(sinf(44*r-15*m.t+wave*.49f))*bell(r/.412f)*contact;
     stain+=bell(r/.223f)*contact;
    }
    float wake=0;
    for(int e=0;e<7;e++){
     float age=m.t-array<float,7>{.074f,.228f,.322f,.469f,.585f,.715f,.849f}[e];
     if(age<0||age>.31f)continue;
     V center=array<V,7>{{{-.716f,0,.211f},{-.611f,0,.216f},{-1.308f,0,.24f},{-.604f,0,.18f},{-1.289f,0,.158f},{-.667f,0,.214f},{-.48f,0,.213f}}}[e];
     float r=len((q-center)*V(1,0,1));
     float d=r-(age*2.76f+.122f);
     wake+=sinf(d*66+wave*.21f)*bell(d/.147f)*s(.31f,.11f,age);
    }
    float mag=.37f*wave+.27f*streak+ripple*.63f+.81f*wake;
    c=mix(V(22,66,77),teal,s(-.41f,.01f,mag));
    c=mix(c,sage,s(.27f,.355f,mag));
    c=mix(c,lime,s(.632f,.75f,mag));
    c=mix(c,midnight,.77f*sat(stain));
    c=mix(c,V(69,109,96),s(0,-2.1f,q.z)*.36f);
   }
   if(q.z<.61f&&q.y<.229f&&q.x>-.38f){
    float contact=0;
    for(int j=0;j<2;j++)for(int k=0;k<2;k++){
     V foot=m.feet[j][k].pad;
     float radius=len((q-foot)*V(1,0,1));
     contact+=bell(radius/.194f)*s(.127f,.021f,m.feet[j][k].lift);
    }
    c*=1-.37f*sat(contact)*s(.022f,.004f,q.y-bank(q.x,q.z));
   }
   c=mix(c,c*V(.52f,.57f,.69f)+V(11,6,7),d*.65f);
   if(!diagnostic()){
    float border=0;
    for(int n:{2,-2,a.w*2,-a.w*2})if(i+n>=0&&i+n<a.w*a.h)border=max(border,s(.033f,.121f,a.z[i+n]-z));
    c=mix(c,ink,.39f*border);
   }
  }
  if(!diagnostic()){
   float p=noise(u*76+8,v*72)+.5f*noise(u*213,v*206);
   float grit=sr(y*w+x)+.62f*sr(y*w+x+46511);
   float chalk=fbm(u*29,v*26,3);
   float loss=s(.94f,1.14f,p*.48f+grit*.42f+chalk*.77f);
   c=c*(1+.031f*grit+.065f*p+.066f*chalk)+V(4,3,3)*grit;
   c=mix(c,lime,.31f*loss);
   c=mix(c,V(215,175,119),.065f);
  }
  out.at(x,y)=c;
 }
}
