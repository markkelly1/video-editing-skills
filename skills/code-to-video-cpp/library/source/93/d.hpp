// Four independently timed feet. Both halves of a hoof are sampled on the
// shelf; the same sliding interval drives abrasion, chips and the catch.
namespace D {
enum Kind{COAT=1,HORN,EYE,PUPIL,WET,LIME,CLIFF,BED,SCREE,ALPS,SNOW,BRUSH};
float shelf(float x,float z){
 return -.274f*x+.018f*noise(3*x,z*5)+.009f*noise(11*x,z*14)+.011f*z;
}
struct Mark {
 float x0,z0,x1,z1,start,stop;
 float travel(float t)const{return ease(start,stop,t);}
 V at(float t)const{
   float f=travel(t),x=mix(x0,x1,f),z=mix(z0,z1,f)+.03f*sinf(pi*f);
   return {x,shelf(x,z),z};
 }
};
Mark track(int side){return side>0?Mark{-1.47f,.125f,-.519f,.284f,.529f,.732f}:Mark{-1.385f,-.337f,-.36f,-.124f,.554f,.76f};}
struct Buck{
 Scene&sc;float t;
 Basis root;
 float spring,air,fall,up,duck,catchup;
 Buck(Scene&s,float time):sc(s),t(time){
   spring=ease(.01f,.103f,t)*ease(.189f,.125f,t);
   float u=sat((t-.154f)/.314f);
   air=4*u*(1-u);fall=ease(.157f,.457f,t);
   catchup=ease(.524f,.784f,t);up=ease(.76f,.948f,t);
   duck=ease(.433f,.549f,t)*ease(.727f,.563f,t);
   float x=-3.85f+.276f*ease(.061f,.183f,t)+3.439f*u+.319f*ease(.468f,.756f,t);
   float y=mix(2.79f,1.145f,u)+.782f*air-.287f*spring-.177f*duck-.071f*ease(.58f,.748f,t)+.129f*up;
   y+=.024f*sinf(t*18.f)*(.44f+up);
   float a=.16f*ease(.08f,.21f,t)-.455f*ease(.226f,.45f,t)+.155f*ease(.49f,.668f,t)-.112f*ease(.626f,.738f,t)+.139f*up;
   root=Basis{V(x,y,.056f*sinf(pi*catchup))}.roll(a).pitch(.055f*sinf(24*t)*duck);
 }
 V foot(int front,int side)const{
   bool f=front>0;
   float dt=side>0?0:.025f;
   float begin=f?.104f+dt:.176f+dt*.4f,end=f?.452f+dt:track(side).start;
   float q=sat((t-begin)/(end-begin));
   V start(-3.864f+front*.638f-.082f*side,1.534f,.197f*side);
   V land=f?V(.927f-.096f*side,0,side*.21f):track(side).at(t);
   land.y=shelf(land.x,land.z);
   if(q==0)return start;
   if(q>=1)return land;
   V p=mix(start,land,q);
   p.y+=4*q*(1-q)*(f?1.203f:.858f);
   p.x+=(f?.074f:.343f)*sinf(pi*q);
   p.z+=side*.073f*sinf(pi*q);
   return p;
 }
 void muscle(V a,V b,float r,float R,V base,float swell){
   Basis basis=frame((a+b)*.5f,b-a,Z);
   mesh(sc,20,21,[&](float u,float v){
    float f=tau*u,h=mix(r,R,v)*(.83f+swell*sinf(pi*powf(v,.83f)));
    return basis.at(len(b-a)*(v-.5f)*1.16f,h*cosf(f)*.89f,h*sinf(f));
   },[&](float u,float v){
    return Ink(base*(.85f+.094f*noise(u*9,v*4)+.164f*v),COAT);
   });
   if(r>.081f){
    for(int i=0;i<int(22000*r);i++){
     float f=randf(i,17)*tau,v=randf(i,3);
     float h=mix(r,R,v)*(.83f+swell*sinf(pi*powf(v,.83f)));
     V n=basis.dir({0,cosf(f),sinf(f)});
     V p=basis.at(len(b-a)*(v-.5f)*1.08f,h*cosf(f)*.89f,h*sinf(f));
     V end=p+unit(n*.61f+basis.x*.47f-X*.45f-Y*.49f)*(.028f+.037f*randf(i,5));
     V e=unit(cross(n,basis.x))*.008f;
     sc.stri(p-e,p+e,end,n,n,n,Ink(base*(.75f+.45f*randf(i,18)),COAT));
    }
   }
   sc.ball(a,r*.81f,Ink(base,COAT),17,11);
   if(r>.1f)for(int i=0;i<1546;i++){
      float f=randf(i,67)*tau,h=randf(i,84)*pi;
      V n=unit(V(cosf(f)*sinf(h),cosf(h),sinf(f)*sinf(h)));
      V p=a+n*(r*.794f);
      V q=p+unit(n*.42f-Y-X*.49f)*(.061f+.023f*randf(i,42));
      V e=unit(cross(q-p,n))*.009f;
      sc.stri(p-e,p+e,q,n,n,n,Ink(base*(.72f+.53f*randf(i,19)),COAT));
   }
   sc.ball(b,R*.87f,Ink(base,COAT),15,9);
 }
 void leg(int front,int side){
   bool f=front>0;V p=foot(front,side);
   float phase=ease(f?.139f:.196f,.30f,t)*ease(f?.416f:.51f,.326f,t);
   float slope=t<.13f?.0f:-.262f*ease(.305f,.426f,t);
   if(!f)slope-=.59f*ease(.171f,.36f,t)*ease(.524f,.42f,t);
   Basis shoe=Basis{p}.roll(slope-phase*(f?-.34f:.45f));
   V a=root.at(f?.554f:-.565f,-.053f,.185f*side);
   V d=shoe.at(-.049f,.158f,0);
   V dir=unit(d-a),axis=unit(cross(dir,Z))*(float)front;
   float w=ease(.68f,1.222f,len(d-a));
   V b=a+unit(dir+axis*(1.04f-.74f*w))*(f?.343f:.389f);
   V c=elbow(b,d,f?.454f:.479f,f?.485f:.484f,-axis+Z*(.11f*side));
   V colour=rgb(side>0?0xbd743c:0x8a492a);
   muscle(a,b,f?.153f:.195f,f?.101f:.12f,colour,.375f);
   muscle(b,c,f?.103f:.114f,.067f,mix(colour,rgb(0x48272b),.28f),.41f);
   muscle(c,d,.068f,.047f,rgb(0x40232b),.13f);
   muscle(d,shoe.at(-.011,.084,0),.054f,.063f,rgb(0x211922),.21f);
   twig(sc,shoe.at(-.069,.148,.02),shoe.at(-.121,.103,.025),shoe.at(-.105,.083,.02),.019,.004,Ink(0x31212a,HORN),4,5);
   for(int k:{-1,1}){
     float split=.035f+.007f*ease(.45f,.61f,t);Basis toe=shoe.shift({.016f,0,k*split}).yaw(-k*.078f);
     if(t>=(f?(.452f+(side>0?0:.025f)):track(side).start))toe.p.y=shelf(toe.p.x,toe.p.z);
     mesh(sc,19,13,[&](float u,float v){
        float a=u*tau,h=powf(max(0.f,1-powf(v,4)),.52f);
        return toe.at(h*(.103f-.049f*v)*powSign(cosf(a),.73f)-v*.041f,
         .112f*v-.001f,h*(.036f-.005f*v)*powSign(sinf(a),.75f));
       },[&](float u,float v){return Ink(mix(rgb(0x130f19),rgb(0x594337),sat(.22f+.49f*v+.08f*sinf(16*u))),HORN);});
   }
 }
 void animal(){
   auto section=[](float u){return spline({{-.882,.021,.014},{-.805,.201,.139},{-.637,.317,.247},{-.438,.351,.279},{-.103,.34,.274},{.18,.377,.303},{.469,.393,.278},{.654,.334,.232},{.785,.189,.156},{.798,.028,.019}},u);};
   auto skin=[&](float u,float a){
    V r=section(u);
    return root.at(r.x,r.y*cosf(a)-.029f*sinf(u*pi)+.042f*ease(.68f,.94f,u),r.z*sinf(a));
   };
   auto coat=[&](float u,float a){
    float k=cosf(a),g=noise(u*6,k*3);
    V c=mix(rgb(0x9c512e),rgb(0xe09c51),sat(.55f+.75f*k+.19f*g));
    if(k<-.46f+.08f*g)c=rgb(0x4e2929);
    if(k<-.62f+.06f*g)c=rgb(0xffdfa0);
    if(k>.978f)c=rgb(0x552820);
    if(u<.24f)c=mix(c,rgb(0xfbdc9f),ease(.25f,.113f,u));
    return c;
   };
   mesh(sc,47,82,[&](float a,float u){return skin(u,a*tau);},[&](float a,float u){return Ink(coat(u,a*tau),COAT);});
   for(int i=0;i<24500;i++){
    float u=.042f+.929f*randf(i,91),a=tau*randf(i,33);
    V p=skin(u,a);V n=unit(root.dir({.4f*(u-.5f),cosf(a),sinf(a)}));
    V q=p+unit(-root.x+.51f*n-Y*(.41f+.19f*signedf(i,51)))*(.054f+.047f*randf(i,39));
    V e=unit(cross(n,q-p))*.008f;
    sc.stri(p-e,p+e,q,n,n,n,Ink(coat(u,a)*(.674f+.54f*randf(i,102)),COAT));
   }
   Basis tail=root.shift({-.794,.146,0}).roll(-.63f+.37f*sinf(t*26));
   twig(sc,tail.p,tail.at(-.145,.071,0),tail.at(-.256,-.019,0),.078,.023,Ink(0x633628,COAT),11,12);
   for(int k:{-1,1}){leg(1,k);leg(-1,k);}
   float lift=.854f-.43f*duck-.296f*spring+.149f*air+.48f*up-.21f*ease(.913f,1.f,t);
   Basis neck=root.shift({.562,.114,0}).roll(lift);
   V base=neck.p,poll=neck.at(.542,.025,0);
   muscle(base,poll,.269,.16,rgb(0xb27243),.25f);
   for(int i=0;i<3600;i++){
    float a=tau*randf(i,61),u=.91f*randf(i,68);V n=neck.dir({0,cosf(a),sinf(a)});
    V p=neck.at(.527f*u,0,0)+n*(.241f-.094f*u);
    V q=p+unit(-Y+.48f*n-.47f*X)*(.07f+.074f*randf(i,52));
    V e=unit(cross(n,q-p))*.014f;
    sc.stri(p-e,p+e,q,n,n,n,Ink((n.x>.44f?rgb(0xefc686):rgb(0xb07642))*(.74f+.54f*randf(i,72)),COAT));
   }
   float angle=-.383f-.224f*fall-.159f*duck+.405f*up+.174f*spring;
   Basis head=Basis{poll}.yaw(-.563f-.367f*ease(.838f,.989f,t)).roll(angle);
   face(head);
 }
 void face(Basis b){
   auto section=[](float v){return spline({{-.077,.012,.019},{-.013,.135,.135},{.116,.195,.146},{.239,.168,.131},{.347,.124,.099},{.489,.101,.084},{.554,.075,.056},{.578,.014,.016}},v);};
   mesh(sc,42,42,[&](float u,float v){
     V r=section(v);return b.at(r.x,r.y*powSign(cosf(tau*u),.79f),r.z*powSign(sinf(tau*u),.84f));
   },[&](float u,float v){
    float y=cosf(u*tau);V c=rgb(0xa56837);
    if(y>.59f)c=rgb(0x70391f);
    if(y<.18f&&v>.5f)c=rgb(0xe7c188);
    if(v>.77f)c=rgb(0xf1d49e);
    if(v>.885f&&y>-.05f)c=rgb(0x463030);
    return Ink(c,COAT);
   });
   for(int k:{-1,1}){
    float d=k;
    Basis eye=b.shift({.188,.052,d*.134f}).yaw(.21f*d).pitch(-.15f*d);
    ell(sc,eye,O,{.066,.052,.028},Ink(0x24191b,HORN),17);
    ell(sc,eye,{0,0,d*.009f},{.047,.035,.029},Ink(0xb98038,EYE),21);
    ell(sc,eye,{.008f,0,d*.032f},{.036,.015,.012},Ink(0x1b0e18,PUPIL),15);
    ell(sc,eye,{.017f,.019f,d*.038f},.008f,Ink(0xffffdc,WET),10);
    twig(sc,eye.at(-.069,.046,0),eye.at(-.011f,.086f,d*.022f),eye.at(.099,.035,-d*.009),.024,.014,Ink(0xffe0a4,COAT));
    twig(sc,b.at(.353,-.067,d*.087),b.at(.478,-.056,d*.081),b.at(.554,-.046,d*.051),.008,.005,Ink(0x371b20,PUPIL));
    ell(sc,b,{.512,.029,d*.079f},{.032,.019,.014},Ink(0x150f19,PUPIL),13);
    Basis ear=b.shift({.004,.076,d*.118f}).yaw(d*.66f).roll(-.12f+.21f*sinf(t*21+k));
    auto earpoint=[&](float u,float v){return ear.at(-.292f*v,.091f*sinf(pi*v)*u+.035f*v,d*(.055f*sq(u)*sinf(pi*v)+.158f*v));};
    mesh(sc,12,22,[&](float u,float v){return earpoint(2*u-1,v);},[&](float u,float v){
     return Ink((abs(u-.5f)>.39f||v<.21f||v>.89f)?0xdead70:0x75342c,COAT);
    },false);
    horn(b,d);
   }
   for(int i=0;i<174;i++){
    float f=randf(i,93);V p=b.at(.266f+.141f*f,-.099f,.055f*signedf(i,92));
    V end=p+V(-.06f+.051f*air,-.109f-.129f*(1-f)+.061f*signedf(i,81),.014f*signedf(i,12));
    twig(sc,p,mix(p,end,.49f)+X*.014f,end,.011,.0004,Ink(i%4?0x352229:0x684031,COAT),4,4);
   }
 }
 void horn(Basis b,float d){
   auto curve=[&](float u){
    V p=spline({{.066,.143,.079},{-.021,.369,.131},{-.226,.564,.174},{-.526,.683,.245},{-.818,.652,.309},{-1.038,.516,.371},{-1.129,.367,.432}},u);
    p.z*=d;
    return b.at(p);
   };
   mesh(sc,26,160,[&](float a,float u){
     Basis section=frame(curve(u),curve(u+.002f)-curve(u-.002f),Z);
     float q=tau*a,x=fract(u*21);
     float radius=.083f*powf(1.004f-u,.68f)*(1+.17f*gauss((x-.27f)*5));
     return section.at(0,radius*powSign(cosf(q),.87f),1.16f*radius*powSign(sinf(q),.81f));
   },[&](float a,float u){
     float f=fract(21*u);
     return Ink(mix(rgb(0x34202a),rgb(0xa67750),sat(.61f-.39f*u+.26f*sinf(a*tau)+.42f*gauss((f-.21f)*6)-.38f*gauss((f-.661f)*8))),HORN);
   });
 }
};
float lip(float x){return .535f+.055f*noise(5*x,.11f)+.089f*noise(x*1.93f,1.3f);}
void mesa(Scene &s,bool takeoff){
 float lo=takeoff?-8.f:-1.997f,hi=takeoff?-3.022f:1.398f;
 auto ridge=[&](float u,float v){float x=mix(lo,hi,u),z=mix(-.625f,lip(x),v);return V(x,takeoff?1.534f:shelf(x,z),z);};
 mesh(s,204,47,ridge,[&](float,float){return Ink(0xca6c38,takeoff?CLIFF:BED);},false);
 auto wall=[&](float u,float v,int side){
   V h=side==0?ridge(u,1):ridge(side<0?0:1,u);
   float x=h.x+h.z,y=-4.317f*v;
   float shift=fractal(x*2.38f,y*1.34f,4)*.157f+.108f*noise(x*4,y*.88f);
   float layer=fract(y*2.73f+.38f*x+.073f*noise(4*x,y*4));
   float g=ease(0,.06f,v)*(shift-.081f*sq(layer)-.24f*v)*ease(0,.096f,u)*ease(1,.909f,u);
   return h+Y*y+(side==0?Z:X*float(side))*g;
 };
 for(int k:{0,1,-1}){
   mesh(s,k?38:133,106,[&](float u,float v){return wall(u,v,k);},[&](float u,float v){
     return Ink(mix(rgb(0x874131),rgb(0xdb884b),sat(.62f+.53f*noise(u*32,v*9))),CLIFF);
    },false);
 }
 for(int j=0;j<327;j++){
   float u=randf(j,52),v=randf(j,54);
   if(!takeoff&&v>.27f&&v<.90f&&u>.12f&&u<.907f)continue;
   V p=ridge(u,v);float r=.007f+.064f*fourth(randf(j,58));
   s.ball(p,V(r*1.2f,r*.57f,r),Ink(j%3?0xbb6034:0x6b3729,SCREE),6,4,false);
 }
}
void debris(Scene&s,float t){
 if(control)return;
 for(int side:{-1,1}){
  auto m=track(side);
  for(int i=0;i<135;i++){
    float start=m.start+(m.stop-m.start)*randf(i,side);
    float a=(t-start)*4;
    if(a<0||a>.914f)continue;
    V p=m.at(start);float r=.003f+.015f*sq(randf(i,47));
    V q=p+V((.78f*signedf(i,11)-.45f)*a,a*(.331f+1.392f*randf(i,17))-2.09f*a*a,(.91f*signedf(i,49)+.46f)*a);
    if(q.y<shelf(q.x,q.z)&&q.z<lip(q.x))continue;
    Basis b=Basis{q}.pitch(10*a+i).roll(a*21);
    s.block(q,b.x*r,b.y*(.47f*r),b.z*r,Ink(i%4?0xfde2ac:0x8a4534,LIME));
  }
 }
}
void mountains(Scene&s){
 for(int j=0;j<3;j++){
   float z=-6-j*6;
   mesh(s,241,59,[&](float u,float v){
    float x=u*38-20;
    float a=fractal(x*.562f,1.12f*j+v*1.665f,6,.67f);
    float h=1.73f+1.28f*j+.88f*a+1.277f*noise(x*.462f,3*j)-12*v;
    return V(x,h,z+4.32f*v+.81f*a);
   },[&](float u,float v){
      bool snow=(j>0)&&(v<.052f+.087f*j+.15f*noise(u*61,v*4)+.062f*noise(u*173,v*20));
      return snow?Ink(0xe5e7da,SNOW):Ink(j?0x566489:0x28445c,ALPS);
   },false);
 }
}
struct Light{
 float t;
 V sky(V ray)const{
    float n=fractal(ray.x*5,ray.y*19,3);return mix(rgb(0xffe2ac),rgb(0x6f9fbe),ease(-.11f,.41f,ray.y+.041f*n));
 }
 V surface(Pixel a,const Raster&r)const{
    V n=a.n,c=a.ink.color,p=a.p;
    float up=sat(n.y*.53f+.56f),sun=a.l*sat(.145f+.92f*a.nd);
    float rim=sq(1-a.nv),sp=shine(dot(n,unit(r.light.z-a.ray)));
    int mat=a.ink.mat;
    if(mat==ALPS||mat==SNOW){
     float haze=ease(7.72f,22.f,a.d),w=fractal(p.x*3,p.y*3,3);
     V valley=rgb(0xc7c8c6);
     float snow=fractal(.9f*p.x+.27f*p.y,2.93f*p.y,3);
     if(p.y>2.5f&&mat==ALPS)c=mix(c,rgb(0xd0d9e2),ease(.27f,.86f,snow)*.81f);
     c*=.94f+.093f*fractal(7.21f*p.x,p.y*3.7f,4);
     V col=c*(V(.56,.63,.72)+V(.55,.44,.38)*sat(a.nd)+.076f*w);
     return mix(col,valley,sat(.193f+.434f*haze+.218f*ease(1.76f,-1.f,p.y)+.13f*noise(p.x,p.y*2)));
    }
    if(mat==PUPIL)return c;
    if(mat==WET)return c*1.65f;
    if(mat==EYE)return c+.19f*sp;
    V l=V(.335,.352,.437)+V(.36,.294,.241)*up+V(.706,.61,.50)*sun;
    if(mat==CLIFF||mat==BED){
      float x=p.x+p.z*.74f,y=p.y+p.z*.67f;
      float t0=fractal(x*4,y*7,4);
      float band=(p.y+.27f*p.x+.14f*p.z+.036f*t0)*9;
      float line=fract(band);
      float crack=abs(fract(x*1.93f+.21f*t0+noise(x*.84f,p.y*.73f))-.5f);
      c*=.95f+.14f*t0+.07f*noise(x*136,y*111)+.13f*noise(x*31,y*59);
      c*=.69f+.31f*ease(.0f,.067f,crack);
      c*=1-.39f*gauss((line-.076f)*19)+.15f*gauss((line-.137f)*22);
      if(mat==BED&&!control)for(int k:{-1,1}){
        Mark m=track(k);float u=(p.x-m.x0)/(m.x1-m.x0);
        float g=m.travel(t);
        if(u<-.04f||u>g+.071f||g<.002f)continue;
        float d=(p.z-mix(m.z0,m.z1,u)-.03f*sinf(u*pi));
        float chalk=0;
        for(int j:{-1,1}){
          float q=abs(d-j*.035f-.005f*noise(p.x*43,p.z*59));
          float width=.015f+.038f*sat(u)+.024f*noise(p.x*83,p.z*123);
          chalk=max(chalk,ease(width+.027f,width-.009f,q)*ease(-.044f,.07f,u)*ease(g+.065f,g-.014f,u));
        }
        V white=rgb(0xffecd8)*(1.33f+.29f*noise(x*132,p.z*87));
        c=mix(c,white,chalk);
      }
      return c*l*(1-.5f*a.ao);
    }
    if(mat==HORN)return c*l+V(.249,.22,.17)*sp+V(.04,.041,.047)*up*rim;
    if(mat==LIME)return c*(l+.26f);
    return c*l*(1-.49f*a.ao)+V(.89,.58,.26)*(rim*(.063f+.35f*up*a.l)+sp*.08f);
 }
};
Frame shoot(int w,int h,float t,int){
 Scene s;s.tris.reserve(260000);Buck b(s,t);
 b.animal();mesa(s,true);mesa(s,false);debris(s,t);mountains(s);
 float skid=ease(.376f,.626f,t)*ease(.97f,.795f,t);
 V target=b.root.p+V(.238f,.073f,0);
 target=mix(target,V(.085f,1.107f,0),skid*.69f);
 Camera cam;cam.look(target+V(1.09f+1.38f*t,.945f+2.16f*skid,6.04f),target,57.4f-12.2f*skid,-.048f+.052f*t);
 Negative film(w,h,2);Light shader{t};
 film.expose(s,cam,{unit(V(-.74,.93,-.33)),target,7.13f,1381,.004f},shader,.129f);
 film.focus(cam.focus,3.41f,.05f);return film.print(.145f,.082f,.006f,.77f);
}
}
