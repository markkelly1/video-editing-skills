// Two shutters. The pine and the snow are sharp at the end of the exposure.
// Starlight and its specular path share a rolling catalogue of shorter slices.
namespace A {
constexpr int slices=16;
constexpr float shutter=.163f,omega=1.46f,impact=.349f,height=1.132f;
const V pole=unit(V(.13,.217,-1)),origin=V(-1.275f,0,-.127f);
enum Mat{ROCK=1,ICE,NEEDLE,TRUNK,SNOW,DROP,SHORE,LAMP,HOUSE};
struct Catalogue{
 struct Star{V d,c;float waist;};
 vector<Star> stars;
 Catalogue(){
  for(int i=0;i<4308;i++){
    float a=tau*randf(i,47),r=acosf(1-.33f*randf(i,24));
    V x=orthogonal(pole),z=cross(pole,x);
    V d=pole*cosf(r)+sinf(r)*(x*cosf(a)+z*sinf(a));
    float b=randf(i,31),w=randf(i,91);
    V tint=mix(rgb(0x87cdff),rgb(0xfff5dd),w);
    if(w>.91f)tint=rgb(0xffa26a);
    stars.push_back({d,tint*(.029f+.68f*eighth(b)+.29f*shine(b)),.79f+.36f*fourth(b)});
  }
  stars.push_back({pole,rgb(0xffdca2)*2.21f,1.45f});
 }
 void streak(Frame&out,float focal,float t,float width){
    V xd=rotate(X,pole,-omega*t),yd=rotate(Y,pole,-omega*t),zd=rotate(Z,pole,-omega*t);
    V xe=rotate(X,pole,-omega*(t+width)),ye=rotate(Y,pole,-omega*(t+width)),ze=rotate(Z,pole,-omega*(t+width));
    float scale=out.w/1024.f;
    float x0=(out.w-1)*.5f,y0=(out.h-1)*.5f;
    for(auto &s:stars){
      float f=-focal/dot(zd,s.d),g=-focal/dot(ze,s.d);
      float ax=x0+f*dot(xd,s.d),ay=y0-f*dot(yd,s.d),bx=x0+g*dot(xe,s.d),by=y0-g*dot(ye,s.d);
      if(max(ax,bx)<0||min(ax,bx)>out.w||max(ay,by)<0||min(ay,by)>y0+2)continue;
      float l=rad(bx-ax,by-ay);
      int n=max(1,int(ceilf(l*1.53f)));
      float w=max(.65f,s.waist*scale),mult=(l+.082f)/n;
      V col=s.c*mult*.84f;
      for(int j=0;j<n;j++){
       float u=(j+.5f)/n,x=mix(ax,bx,u),y=mix(ay,by,u);
       int i0=int(x),j0=int(y);
       if(i0<1||j0<1||i0>out.w-3||j0>out.h-3)continue;
       for(int k=-1;k<=2;k++)for(int i=-1;i<=2;i++){
         float h=sat(1-(sq(i0+i-x)+sq(j0+k-y))/(w*w*2.4f));
         out.at(i0+i,j0+k)+=col*sq(h);
       }
      }
    }
 }
};
struct Night{
 V sky(V r)const{
    float y=max(0.f,r.y),q=gauss((y-.028f)/.082f);
    V c=mix(rgb(0x31597c),rgb(0x070f2a),ease(.018f,.377f,y));
    c+=rgb(0xfb9650)*(.43f*q)+rgb(0xdf5177)*(.287f*gauss((y-.106f)/.053f));
    float x=r.x+.41f*r.y+.23f;
    float a=fractal(x*14,r.y*13,5),b=noise(x*47,r.y*56);
    c+=V(.16,.14,.32)*(gauss((x+.06f*a)*8)*sat(.76f+.54f*a+.13f*b));
    c+=V(.15,.36,.29)*(gauss((x+.117f+.026f*a)*12)*sat(.49f+.56f*b+.32f*a));
    return c;
 }
 V surface(Pixel a,const Raster&)const{
    int m=a.ink.mat;V c=a.ink.color;
    float s=sat(.21f+a.nd),fr=1-a.nv,up=sat(.41f+a.n.y*.61f);
    if(m==ROCK||m==ICE){
      V p=a.p;
      float g=fractal(p.x*1.92f+p.z*.54f,p.y*2.21f,3);
      float snow=ease(1.89f,4.6f,p.y+.76f*g)*ease(.18f,.64f,a.n.y+.16f*g);
      V deep=rgb(0x192540)*(.83f+.13f*g);
      V ice=mix(rgb(0x3c4878),rgb(0xbca6c7),s)*(.81f+.144f*g+.18f*up);
      return mix(deep,ice,snow)+rgb(0x4f5481)*(.16f+.23f*ease(18,59,a.d));
    }
    if(m==LAMP)return V(2.67,1.685,.86);
    if(m==SHORE||m==HOUSE)return c*(.67f+.24f*up+.21f*s);
    if(m==NEEDLE||m==TRUNK)return c*(.56f+.39f*up+.22f*s)+V(.04,.12,.14)*(.22f*fr);
    if(m==DROP)return V(.29,.44,.72)*(.57f+.22f*s+1.07f*sq(fr))+V(.81,.89,1)*shine(a.nd);
    float grain=n3(a.p*47);
    return (c*(V(.37,.43,.72)+V(.43,.38,.31)*up+V(.286,.21,.11)*s)+V(.13,.19,.27)*sq(fr))*(.93f+.061f*grain-.273f*a.ao);
 }
};
void peaks(Scene&s){
 for(int j=0;j<2;j++){
   mesh(s,284,69,[&](float u,float v){
     float x=77*u-38.5f,z=-24-v*13-j*9;
     float ridge=1-abs(fractal(x*.208f-j,z*.209f,5,.51f));
     float h=fractal(x*.251f+j,z*.183f,6,.648f);
     float a=1.51f*gauss((x-16)/4.25f)+1.32f*gauss((x+9)/3.32f)+.25f*gauss((x-4)/5);
     float altitude=.46f+1.15f*j+4.29f*a+1.48f*ridge+1.06f*h;
     return V(x,ease(0,.39f,v)*altitude-.21f,z);
   },[](float,float){return Ink(0x667abc,ROCK);},false);
 }
 mesh(s,174,13,[&](float u,float v){
  float x=u*49-24.5f;return V(x,-.16f+.74f*ease(.04f,.43f,v)+.42f*v*noise(x*.67f,v*3),-16-13*v-.83f*sinf(x));
 },[](float,float){return Ink(0x6c7192,SHORE);},false);
 for(int i=0;i<480;i++){
   V p=V(-19+38*randf(i,47),-.07f,-18.1f-5*randf(i,17));
   if(abs(p.x-8)<1.2&&p.z>-21)continue;
   float r=.48f+1.51f*sq(randf(i,7));
   s.tube(p,p+Y*r,.031f*r,.004f*r,Ink(0x102039,TRUNK),5,false,false);
   for(int k=0;k<6;k++){
      float rad=.221f-.029f*k;
      V c=p+Y*(.145f*k+.055f)*r;
      s.tube(c,c+Y*((.39f-.024f*k)*r),rad*r*.73f,0,Ink(0x102039,NEEDLE),6,false,false);
      for(int j=0;j<6;j++){
        V d=xz(3.883f*j+k*1.2f+i);
        V q=c+(d*rad-Y*.048f)*r*(.58f+.50f*randf(i+j,k));
        s.tri(q,c+Y*(.21f*r),c,Ink(j%3?0x162840:0x466184,NEEDLE));
      }
   }
 }
 V p(8,.18,-18.8);
 s.box(p+Y*.29f,{1.22,.62,.83},Ink(0x371e2f,HOUSE));
 for(int k:{-1,1}){
   Basis b=Basis{p+Y*.728f+X*(k*.333f)}.roll(-k*.54f);
   s.box(b,O,{.84,.102,1.038},Ink(0xb3b4d9,SNOW));
   s.box(p+V(k*.25,.339,.43),{.207,.203,.017},Ink(0xffbf71,LAMP));
   s.box(p+V(k*.25,.339,.454),{.019,.207,.017},Ink(0x341d24,HOUSE));
   s.box(p+V(k*.25,.339,.454),{.207,.016,.017},Ink(0x341d24,HOUSE));
 }
 s.tri(p+V(-.51,.603,.421),p+V(.51,.603,.421),p+V(0,.931,.421),Ink(0x372238,HOUSE));
 s.box(p+V(-.37,.931,0),{.137,.342,.171},Ink(0x302239,HOUSE));
}
void snow(Scene&s,V p,V scale,int seed){
   mesh(s,26,13,[&](float u,float v){
      float a=tau*u,b=pi*(v-.5f);V q(cosf(b)*cosf(a),sinf(b),cosf(b)*sinf(a));
      float g=1+.12f*n3(q*2+V(seed))+.052f*n3(q*6+V(seed*2));
      q.y=powSign(q.y,.68f);
      q.x=powSign(q.x,.74f);q.z=powSign(q.z,.74f);
      return p+scale*(g+.054f*n3(q*13+V(seed*2)))*q;
   },[](float,float){return Ink(0xc2d4eb,SNOW);});
}
void branch(Scene&s,float t){
   float slip=ease(.142f,.265f,t),u=max(0.f,t-.213f),fall=sq(sat(u/(impact-.213f)));
   float jiggle=.192f*ease(.21f,.31f,t)+.082f*sinf(57*max(0.f,t-.228f))*expf(-12*max(0.f,t-.228f));
   auto path=[&](float u){return bez({-4.17,3.52,-.25},{-3.12,2.05,-.65},{-2.74,1.69,-.37},{-1.06f,1.515f+jiggle,-.33},u);};
   tube(s,38,9,path,[](float u){return V(.117f-.103f*u);},Ink(0x382238,TRUNK));
   for(int j=0;j<89;j++){
     float x=.13f+.86f*randf(j,29);
     V p=path(x);
     V d=V(.335f+.42f*randf(j,17),.415f*signedf(j,48)-.166f,.62f*signedf(j,55))*(1-.48f*x);
     V q=p+d;V b=mix(p,q,.58f)-Y*.093f;
     twig(s,p,b,q,.026,.003,Ink(0x1a2135,TRUNK),6,5);
     for(int i=0;i<80;i++){
       float v=randf(i,j);V n=arc(p,b,q,v);
       V g=unit(V(.69f*signedf(i+4,j)+.39f,signedf(i+9,j),signedf(i+2,j+2)));
       V end=n+g*(.082f+.177f*randf(i,j+7))*.96f;
       V h=orthogonal(g)*.012f;
       s.tri(n-h,n+h,end,Ink(mix(rgb(0x0b2430),rgb(0x35716a),randf(i,j+51)),NEEDLE));
     }
     if(x<.67f&&j%3==0)snow(s,mix(q,b,.45f)+Y*.036f,V(.205,.087,.167),j);
   }
   for(int j=0;j<27;j++){
     V p=path(.035f+.023f*j)+Y*(.091f+.052f*signedf(j,11));
     snow(s,p+Z*.142f*signedf(j,34),V(.286f,.123f,.237f)*(.74f+.44f*randf(j,38)),j+72);
   }
   if(t<impact+.029f)for(int j=0;j<18;j++){
     V q=V(-1.588f+.091f*slip+.172f*fall,1.703f*(1-fall)-.22f*ease(impact,impact+.029f,t),-.288f+.135f*slip);
     V v=V(.444f*signedf(j,31),.072f*signedf(j,32),.24f*signedf(j,56));
     V p=q+rotate(v,Z,-.92f*fall)+v*(fall*.37f);
     snow(s,p,{.241f,.148f,.211f},j+57);
   }
   for(int i=0;i<281;i++){
     float tt=(t-.171f-.137f*randf(i,4))/.145f;
     if(tt<0||tt>1.24f)continue;
     V p=path(.71f+.27f*randf(i,8))+V(.24f*tt*signedf(i,91),.08f-1.82f*tt*tt,.21f*tt*signedf(i,3));
     if(p.y>0)s.ball(p,.006f+.021f*sq(randf(i,22)),Ink(0xe3fcff,SNOW),6,4);
   }
}
void splash(Scene&s,float t){
  float age=t-impact;if(age<-.014f||age>.26f)return;
  for(int i=0;i<461;i++){
   float a=(age-.045f*randf(i,42))/.178f;
   if(a<0||a>1)continue;
   V d=xz(tau*randf(i,36));
   V p=origin+d*(.325f+.151f*randf(i,31)+a*(.326f+.85f*randf(i,11)));
   p.y=a*(2.16f*randf(i,19)+.69f-3.01f*a);
   if(p.y<0)continue;
   float r=.006f+.027f*sq(randf(i,76));s.ball(p,V(r,r*1.56f,r),Ink(0xbbeffd,DROP),7,4);
  }
  if(age>.006f&&age<.175f){
   float h=.32f*ease(0,.047f,age)*ease(.175f,.057f,age);
   mesh(s,184,11,[&](float u,float v){
      float a=tau*u;V d=xz(a);
      float crest=.38f+.33f*noise(d.x*11,d.z*11)+.39f*sq(sinf(16*a+.62f*cosf(7*a)));
      return origin+d*(.374f+age*2.12f+.21f*sq(v)) + Y*(h*v*crest);
    },[&](float,float v){return Ink(0x95bccd,v>.801f?SNOW:DROP);});
  }
}
struct Lake {
 struct PixelRay{
   V d,r;float dist;
 };
 int w,h,pad;float focal;
 Frame real,echo;
 vector<float> sky,water,skyBelow;
 vector<PixelRay> rays;
 Camera camera;
 Catalogue registerSky;
 Lake(int W,int H):w(W),h(H),pad(W/11),real(w,h),echo(w+2*pad,h+2*pad),sky(w*h),water(w*h),skyBelow(echo.w*echo.h),rays(w*h){
    camera.look({0,height,6},{0,height,-14},68);
    Camera reflected;reflected.look({0,-height,6},{0,-height,-14},68);
    focal=camera.focal(w);
    reflected.fov=atanf(.5f*echo.w/focal)*360/pi;
    Night light;
    Scene sc;peaks(sc);
    Sun moon{unit(V(-.63,.55,.31)),{},10,0,0};
    for(int mirror=0;mirror<2;mirror++){
      Frame &plate=mirror?echo:real;
      vector<float>&mask=mirror?skyBelow:sky;
      Camera cam=mirror?reflected:camera;
      Raster raster(plate.w*2,plate.h*2);raster.draw(sc,cam,moon);
      for(int y=0;y<plate.h;y++)for(int x=0;x<plate.w;x++){
        int k=y*plate.w+x;V c;
        for(int j=0;j<4;j++){
          int u=2*x+j%2,v=2*y+j/2,i=u+v*raster.w;
          V r=raydir(raster,u,v);
          float d=1/max(1e-8f,raster.z[i]);V q=cam.b.p+r*d;
          if(!mirror&&r.y<0&&q.y<0){
            water[k]+=.25f;
            V p=cam.b.p-r*(height/r.y),a=p-origin;
            rays[k]={r,unit(a),len(a)};
          }else if(raster.ids[i]<0){
             mask[k]+=.25f;c+=light.sky(unit(r));
          }else{
             V n=unit(raster.normal[i]);if(dot(n,r)>0)n=-n;
             c+=light.surface({q,n,unit(r),sc.tris[raster.ids[i]].ink,d,-dot(unit(r),n),dot(n,moon.dir),1,0,i,u,v},raster);
          }
        }
        plate.pix[k]=c*.25f;
      }
    }
 }
 static float slope(float r,float age){
   if(age<=0)return 0;
   float speed=15.52f,u=r-.224f-speed*age;
   float k=ease(.54f,-.04f,u)*ease(-5.61f,-1.83f,u)*ease(.0f,.067f,age)*ease(.1f,.46f,r);
   float z=cosf(u*9.3f+.59f*u*u)+.23f*sinf(u*17.1f)+.19f*cosf(u*21.14f);
   return .047f*k*z/(1+.142f*r);
 }
 Frame exposure(float t){
    Frame f=real,stars(echo.w,echo.h);
    vector<float> ring(4096);
    for(int slice=0;slice<slices;slice++){
      float time=t-shutter*(1-float(slice)/slices);
      float age=(control?t:time+shutter/(slices*2))-impact;
      std::fill(stars.pix.begin(),stars.pix.end(),V());
      registerSky.streak(stars,focal,time,shutter/slices);
      for(int k=0;k<(int)ring.size();k++)ring[k]=slope(k/192.f,age);
      for(int y=0;y<h/2;y++)for(int x=0;x<w;x++){
       int i=x+y*w;f.pix[i]+=stars.at(x+pad,y+pad)*sky[i];
      }
      for(int y=h/2;y<h;y++)for(int x=0;x<w;x++){
       int i=x+y*w;if(water[i]==0)continue;
       PixelRay &p=rays[i];float u=min(4094.f,p.dist*192.f);int n=(int)u;
       float q=mix(ring[n],ring[n+1],u-n);
       V normal=unit(Y-p.r*q),r=reflect(p.d,normal);
       float scale=-focal/r.z,ix=clamp(.5f*(echo.w-1)+r.x*scale,0.f,echo.w-1.002f),iy=clamp(.5f*(echo.h-1)-r.y*scale,0.f,echo.h-1.002f);
       float weight=.54f/slices+(slice==slices-1?.219f:slice==slices-2?.126f:slice==slices-3?.079f:slice==slices-4?.036f:0.f);
       V c=echo.bilerp(ix,iy)*weight;
       if(skyBelow[int(ix+.5f)+echo.w*int(iy+.5f)]>.38f)c+=stars.bilerp(ix,iy)*(1+.62f*ease(.0002f,.016f,abs(q)));
       float flash=gauss((q-.037f)*139)*ease(0,.052f,q);
       f.pix[i]+=(c*V(.71,.797,.88)+V(.33,.695,.774)*(flash*.55f*weight)+V(.001f,.009f,.013f)/slices)*water[i];
      }
    }
    return f;
 }
 Frame print(float t){
   Negative film(w,h,2);film.f=exposure(t);
   Night shader;Scene sc;branch(sc,t);splash(sc,t);
   Sun moon{unit(V(.69,.72,.24)),{-1,1,0},7,0,.004};
   Raster r(w*2,h*2);r.draw(sc,camera,moon);
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
     V sum;int n=0;
     for(int i=0;i<4;i++){
       int u=x*2+i%2,v=y*2+i/2,j=u+v*r.w;
       if(r.ids[j]<0)continue;
       V d=raydir(r,u,v),p=camera.b.p+d/r.z[j];if(p.y<0)continue;
       V a=unit(r.normal[j]);if(dot(a,d)>0)a=-a;
       sum+=shader.surface({p,a,unit(d),sc.tris[r.ids[j]].ink,1/r.z[j],-dot(a,unit(d)),dot(a,moon.dir),1,r.contact(j,1/r.z[j],.155f),j,u,v},r);
       n++;
     }
     if(n)film.f.at(x,y)=film.f.at(x,y)*(1-.25f*n)+sum*.25f;
   }
   // Reflect the falling load on a separate short exposure.
   Camera mirror;mirror.look({0,-height,6},{0,-height,-14},68);
   Raster second(w,h);second.draw(sc,mirror,moon);
   for(int y=h/2;y<h;y++)for(int x=0;x<w;x++){
      int i=x+y*w;PixelRay p=rays[i];if(water[i]<.01f)continue;
      V n=unit(Y-p.r*slope(p.dist,t-impact)),v=reflect(p.d,n);
      float g=-focal/v.z;
      int u=int(.5f*w+v.x*g),l=int(.5f*h-v.y*g);
      if(u<0||u>=w||l<0||l>=h)continue;
      int j=u+l*w;
      if(second.ids[j]<0)continue;
      V q=mirror.b.p+raydir(second,u,l)/second.z[j];
      if(q.y<0)continue;
      V normal=unit(second.normal[j]);if(dot(normal,v)>0)normal=-normal;
      V c=shader.surface({q,normal,unit(v),sc.tris[second.ids[j]].ink,1/second.z[j],-dot(normal,unit(v)),dot(normal,moon.dir),1,0,j,u,l},second);
      film.f.pix[i]=mix(film.f.pix[i],c*V(.49,.56,.69),.76f);
   }
   film.f.halo(.073f,.51f,.003f);
   return film.print(.196f,.067f,.004,.58f,.019f);
 }
};
Frame shoot(int w,int h,float t,int){static Lake lake(w,h);return lake.print(t);}
}
