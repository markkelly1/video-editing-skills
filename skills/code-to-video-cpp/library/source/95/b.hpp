// The waterline dwells on four sandstone shelves. The mineral crust forms
// during each still stand. Every collar keeps a dark fringe of late drainage.
namespace B {
enum Kind{ARCH=1,BENCH,BUTTE,RUBBLE};
float stage(float t){
 return 5.738f-.258f*t-1.589f*ease(.049f,.238f,t)-1.467f*ease(.291f,.491f,t)-1.367f*ease(.536f,.745f,t)-.943f*ease(.808f,.996f,t);
}
struct Stillstand {
 struct Sample{float wet=-1,deposit=0;};
 static constexpr int count=3500;
 static constexpr float pitch=.002f;
 vector<Sample> stone;
 Stillstand():stone(count){
   for(int f=-58;f<=1000;f++){
     float t=f*.001f,level=stage(max(0.f,t));
     int j=clamp(int(level/pitch),0,count-1);
     stone[j].wet=t;
     for(int k=max(0,j-63);k<=min(count-1,j+29);k++){
       stone[k].deposit+=.015f*gauss((k-j+14)*.047f);
     }
   }
   float time=-1;
   for(int j=count-1;j>=0;j--){
      float now=stone[j].wet;
      if(now>=0)time=now;
      stone[j].wet=time;
   }
 }
 Sample history(float y)const{
   int i=clamp(int(y/pitch),0,count-1);
   return stone[i];
 }
};
float channel(float z){return .564f*sinf(.674f*z+.391f)+.198f*noise(1.271f*z,7);}
float bed(float x,float z){
   float r=abs(x-channel(z));
   float erosion=fractal(.68f*x,.48f*z,4)+.126f*fractal(2.43f*x,3.117f*z,3);
   r+=.429f*erosion;
   float first=ease(.814f,1.834f,r);
   float h=-.073f+.702f*first+.616f*ease(2.59f,3.06f,r)+.843f*ease(5.15f,5.696f,r)+1.48f*ease(7.78f,8.514f,r);
   h+=.226f*erosion+.141f*fractal(x*.92f,z*2.47f,3);
   return h*(1-.377f*ease(.81f,5.91f,z))-.421f*ease(-3.91f,-9.671f,z);
}
float cut(float x,float y){
  return .093f*fractal(.54f*x,1.73f*y,4)+.048f*fractal(.917f*x,7.11f*y,3)+.041f*noise(.913f*x,16*y);
}
struct Formation{
 Scene s;
 Formation(){
   s.tris.reserve(342000);
   arch();terraces();monuments();
 }
 void arch(){
   mesh(s,211,299,[&](float u,float v){
     float a=u*tau,x=(v-.5f)*13.96f;
     float radius=abs(x+.23f);
     float gaps=radius/(x<0?3.89f:3.366f);
     float y0=3.593f-1.116f*sq(gaps)-2.831f*fourth(gaps);
     y0=max(y0,-1.217f);
     y0+=.174f*fractal(1.339f*x,2.1f,4)+.178f*sinf(1.18f*x+.7f);
     float top=4.782f+.165f*fractal(.91f*x,8,3)+.215f*sinf(.84f*x);
     top+=2.257f*expf(-fourth((x+4.486f)/1.098f))+2.031f*expf(-fourth((x-3.646f)/1.157f));
     top+=.612f*gauss((x+3.03f)/.612f)+.772f*gauss((x-2.571f)/.668f)+.33f*gauss((x-4.39f)/.314f);
     top-=3.933f*ease(5.051f,6.918f,radius);
     float y=mix(y0,top,.5f+.5f*powSign(sinf(a),.522f));
     float ledge= .211f*ease(3.826f,4.051f,y)-.148f*ease(4.38f,4.57f,y)+.176f*ease(5.371f,5.561f,y);
     float span=1.18f+.308f*noise(x*.73f,.733f*y)+.529f*ease(3.734f,.681f,y)+ledge;
     span*=sqrtf(sat(1-ease(5.83f,7.01f,abs(x))));
     float z=powSign(cosf(a),.607f)*span;
     z+=.38f*sinf(.737f*x)+.163f*noise(1.14f*x,y*.72f)+.127f*noise(2.588f*x,.543f*y);
     z+=cut(x,y-.103f*x)*(cosf(a)>0?.919f:-.7f);
     float dx=.088f*fractal(1.87f*z+.521f*x,.84f*y,3)+.118f*noise(.412f*z,1.132f*y)+.173f*sinf(.754f*y);
     return V(x+dx,y+.071f*fractal(.923f*x+z,1.683f*z,3),z);
   },[](float,float){return Ink(0xc46a3e,ARCH);});
 }
 void terraces(){
   mesh(s,287,181,[](float u,float v){
     float x=(u-.5f)*23.52f,z=v*26-12.5f;
     return V(x,bed(x,z),z);
   },[](float,float){return Ink(0xa95936,BENCH);},false);
   for(int i=0;i<1367;i++){
     float x=10.13f*signedf(i,5),z=-6.6f+16.87f*randf(i,7),y=bed(x,z);
     float r=(.021f+.211f*fourth(randf(i,13)))*ease(.468f,2.09f,abs(x-channel(z)));
     if(r<.012f)continue;
     V p(x,y,z);
     V side=xz(6.1f*randf(i,19));
     V normal=unit(Y+X*.46f*signedf(i,2)+Z*.31f*signedf(i,9));
     s.oval(p,side*r*1.52f,normal*r*(.45f+.652f*randf(i,24)),unit(cross(normal,side))*r,Ink(0xc57447,RUBBLE),6,4,true);
   }
 }
 void monuments(){
   // A succession of ledges recedes to a broken skyline. Mesh the tops
   // explicitly so the high and low viewpoints see the same benches.
   mesh(s,321,94,[&](float u,float v){
      float x=(u-.5f)*127,z=-47.1f+37.41f*v;
      float b=fractal(.132f*x,.149f*z,4);
      float score=.57f*b+.891f*(1-v)+.64f*ease(5.74f,14.31f,abs(x))-.271f;
      float h=.097f+.373f*b+2.33f*ease(-.32f,-.07f,score)+3.14f*ease(.14f,.323f,score)+3.471f*ease(.599f,.783f,score)+2.8f*ease(1.189f,1.294f,score);
      h+=.65f*noise(.84f*x,1.11f*z)+.216f*fractal(x,z,3);
      return V(x,h*.753f*ease(1,.721f,v)-1.36f,z);
   },[](float,float){return Ink(0xad5a39,BUTTE);},false);
   for(int id=0;id<17;id++){
     float x=(id%2?1:-1)*(6.781f+28.72f*randf(id,12)),z=-15.46f-16.71f*randf(id,13);
     float height=6.858f+4.96f*randf(id,51);
     height*=.631f+.41f*ease(9.714f,17.37f,abs(x));
     float extent=1.43f+3.8f*randf(id,21);
     mesh(s,61,26,[&](float u,float v){
       float a=tau*u,theta=powSign(cosf(a),.77f),phi=powSign(sinf(a),.734f);
       float path=min(v/.90f,1.f);
       float r=1.03f+.623f*sq(1-path)-.299f*ease(.42f,.57f,path)+.087f*fractal(3*theta+id,2*phi+9,3);
       r+=.134f*noise(theta*6+id,phi*6+3)+.092f*noise(theta*.81f,path*11);
       r*=ease(1,.91f,v);
       float h=-1.42f+path*height+(.478f*noise(id+theta*4,3*phi)+.317f*noise(id,7.2f*theta))*r;
       return V(x+theta*extent*r,h,z+phi*extent*r);
     },[](float,float){return Ink(0xb56846,BUTTE);});
   }
 }
};
struct Drawdown {
 const Formation &land;
 const Stillstand &marks;
 float t,h;
 Camera cam;
 V key;
 Sun light;
 Drawdown(const Formation &l,const Stillstand &m,float time):land(l),marks(m),t(time),h(stage(t)){
   float phase=.148f*t+.852f*ease(.013f,1.033f,t);
   V eye={-6.61f+10.829f*phase,11.42f-8.919f*phase,14.614f+2.428f*sinf(3.76f*phase)+1.066f*phase};
   cam.look(eye,{-.12f,h*.756f+1.288f+2.111f*phase,0},51.3f+4.881f*phase,.017f-.027f*phase);
   key=unit(V(-.85f+.29f*t,.581f-.29f*t,.407f+.05f*t));
   light={key,{0,2.41f,0},21.6f,1812,.013f};
 }
 V sky(V d)const{
   float dust=fractal(d.x*7.11f,d.y*19.07f-.284f*t,4);
   float line=ease(-.057f,.221f,d.y+.027f*dust);
   V color=mix(rgb(0xffdba1),rgb(0x6da8c9),line);
   color=mix(color,rgb(0x103751),ease(.152f,.668f,d.y)*.913f);
   return mix(color,V(1.12f,.934f,.831f),ease(.187f,.777f,dust)*ease(.04f,.183f,d.y)*.87f);
 }
 V rock(Pixel a)const{
   V p=a.p;
   float x=p.x,y=p.y,z=p.z;
   int mat=a.ink.mat;
   float d=a.nd,up=sat(a.n.y),l=a.l;
   float distant=sat((a.d-17.3f)/32.5f);
   float u=x+.676f*z,v=y+.055f*x+.104f*noise(.654f*x,.882f*z);
   float beds=.623f*noise(u*.518f,3.11f*v)+.224f*noise(1.072f*u,8.783f*v)+.247f*noise(1.517f*u,v*34);
   beds+=.091f*noise(u*1.91f,v*85.46f);
   float chisel=.074f*noise(8.127f*u,v*.784f)+.061f*noise(18*u,3.76f*v);
   float dust=.643f*noise(28.6f*u,31.4f*v)+.327f*noise(107*x+31*z,93*y+76*z);
   float black=ease(.46f,.797f,noise(4.7f*u,v*.83f)+.19f*noise(24*u,1.44f*v));
   V clay=mix(rgb(0x711f25),rgb(0xf09e5e),sat(.53f+.612f*beds+.937f*chisel+.157f*dust+.174f*up));
   clay=mix(clay,rgb(0x522437),black*.639f);
   float wet=0,seep=0,collar=0;
   if(!control&&y>h-.116f&&y<5.969f){
      float groove=noise(21.63f*u,y*1.51f)+.443f*noise(56*u,4*y);
      float stain=y+.029f*dust+.013f*groove+.028f*chisel;
      auto old=marks.history(stain);
      if(old.wet>=-.003f){
        float since=t-old.wet;
        wet=ease(.278f,.041f,since+.026f*dust+.031f*groove);
        seep=ease(.57f,.897f,groove+.162f*dust)*ease(.58f,.142f,since-.131f*groove);
        collar=sat(1.511f*old.deposit)*ease(.003f,.074f,since)*sat(.829f+.123f*groove+.271f*dust);
      }
   }
   float damp=sat(.947f*wet+.918f*seep);
   clay=mix(clay,clay*V(.354,.38,.466),damp);
   clay=mix(clay,rgb(0xffe9c2),collar);
   V direct=V(1.184f,1.046f,.726f)*(.794f+.341f*up)*sat(d)*l;
   V fill=V(.407f,.351f,.41f)+V(.157f,.212f,.266f)*up+V(.18f,.055f,.036f)*sat(-a.n.y);
   V col=clay*(fill+direct)*(1-.463f*a.ao);
   col+=V(.248f,.424f,.472f)*damp*(.144f+.66f*fourth(1-a.nv)+.147f*up);
   col+=V(.324f,.291f,.268f)*collar*(.183f+.443f*l);
   col+=V(.171f,.168f,.201f)*damp*shine(dot(a.n,unit(key-a.ray)));
   if(mat==BUTTE)distant=sat(.467f+.541f*distant);
   float haze=sat(distant*.922f+.073f*ease(7.76f,14.f,a.d));
   V air=mix(rgb(0xf4b183),rgb(0x946892),ease(1.83f,12.45f,y));
   return mix(col,air,haze);
 }
 Scene above()const{
   Scene out;out.tris.reserve(254000);
   for(auto &f:land.s.tris){
     if(max({f.p.y,f.q.y,f.r.y})<=h)continue;
     if(min({f.p.y,f.q.y,f.r.y})>h){out.tris.push_back(f);continue;}
     V p[4],n[4],v[]={f.p,f.q,f.r},N[]={f.n,f.smooth?f.l:f.n,f.smooth?f.k:f.n};
     int k=0;
     for(int j=0;j<3;j++){
       int b=(j+1)%3;
       if(v[j].y>h){p[k]=v[j];n[k++]=N[j];}
       if((v[j].y>h)!=(v[b].y>h)){
         float t=(h-v[j].y)/(v[b].y-v[j].y);
         p[k]=mix(v[j],v[b],t);n[k++]=mix(N[j],N[b],t);
       }
     }
     for(int i=2;i<k;i++)out.stri(p[0],p[i-1],p[i],n[0],n[i-1],n[i],f.ink);
   }
   return out;
 }
 V stonePixel(const Scene&sc,const Raster&r,int i,V ray,const Raster&sh)const{
   auto &face=sc.tris[r.ids[i]];float d=1/r.z[i];
   V p=r.cam.b.p+ray*d,n=face.smooth?unit(r.normal[i]):face.n;
   if(dot(n,ray)>0)n=-n;
   float nd=dot(n,key);
   float sun=nd<0?0:sh.shadow(p+n*.013f,.008f);
   return rock({p,n,unit(ray),face.ink,d,-dot(n,unit(ray)),nd,sun,r.contact(i,d,.217f),i,i%r.w,i/r.w});
 }
 Frame print(int w,int H){
   Negative film(w,H,2);
   Raster r(w*2,H*2);
   r.draw(land.s,cam,light);
   Frame bounce(w,H);
   {
     Scene refl=above();Camera c=cam;c.b.p.y=2*h-cam.b.p.y;c.b.x.y*=-1;c.b.y.y*=-1;c.b.z.y*=-1;
     Sun s=light;s.resolution=0;
     Raster mir(w,H);mir.draw(refl,c,s);
     for(int i=0;i<w*H;i++){
       V ray=raydir(mir,i%w,i/w);
       bounce.pix[i]=mir.ids[i]<0?sky(unit(ray)):stonePixel(refl,mir,i,ray,r);
     }
   }
   for(int y=0;y<r.h;y++)for(int x=0;x<r.w;x++){
     int i=x+r.w*y;
     V ray=raydir(r,x,y);
     float d=r.ids[i]<0?1e4f:1/r.z[i];
     float plane=ray.y<-.001f?(h-cam.b.p.y)/ray.y:1e5f;
     V col;
     if(plane<d){
       V p=cam.b.p+ray*plane;float z=p.z,u=p.x;
       float flow=ease(1.429f,.257f,h)*ease(2.21f,.557f,abs(u-channel(z)));
       float roll=noise(2.39f*u+t*1.8f,11.04f*z-7.31f*t)+.514f*noise(6.731f*u,32.4f*z-13.26f*t);
       float chop=noise(13.77f*u+2.41f*t,44.316f*z+4.937f*t);
       float run=flow*fractal(19.32f*(u-.861f*channel(z)),2.34f*z-19.71f*t,3);
       V reflection=bounce.bilerp(.5f*x+.002f*w*roll,.5f*y+(.0139f*roll+.00292f*chop+.0063f*run)*w);
       float shallow=ease(.896f,.012f,(d-plane)*-ray.y);
       float chopLine=roll+.36f*chop;
       shallow*=sat(.78f+.296f*chopLine)*ease(39.f,18.f,plane);
       float glint=gauss((u+.637f+.56f*z+.954f*roll)*.852f);
       float coeff=.18f+.59f*fourth(1+unit(ray).y);
       float shade=r.shadow(p,.008f);
       V water=mix(rgb(0x06394b),rgb(0x2dbb8e),sat(.391f+.413f*shallow+.241f*roll+.131f*chop+.067f*run));
       water*=.464f+.558f*shade;
       col=mix(water,reflection,coeff);
       float crest=ease(.731f,1.144f,roll+.26f*chop);
       col+=V(1.237f,1.122f,.816f)*shade*crest*(.077f+.51f*glint);
       col+=V(.681f,.77f,.747f)*(flow*ease(.469f,1.172f,run+.46f*chop)+ease(.798f,.999f,shallow)*.35f);
       col=mix(col,sky(unit(ray)),ease(31.f,64.f,plane));
       d=plane;
     }else col=r.ids[i]<0?sky(unit(ray)):stonePixel(land.s,r,i,ray,r);
     int j=x/2+w*(y/2);
     film.f.pix[j]+=col*.25f;film.depth[j]=min(film.depth[j],d);
   }
   film.focus(cam.focus,1.75f,.22f);
   return film.print(.131f,.118f,.006f,.774f,.018f);
 }
};
Frame shoot(int w,int h,float t,int){static Formation land;static Stillstand salt;Drawdown shot(land,salt,t);return shot.print(w,h);}
}
