// An irregular dry front divides around a wet depression. Temperatures are
// sampled in 3D from the grass and from the mirrored path in the pool.
#include <queue>
#include <limits>
namespace D {
enum Kind{SOIL=1,GRASS,WATER,ASH};
float rim(float x,float z){
  return rad(x*.94f,z*1.12f)-2.076f+.166f*fractal(x*1.33f,z*1.37f,3)+.044f*noise(x*5,z*4);
}
float earth(float x,float z){
 float d=rim(x,z);
 return .115f*min(1.f,d)+ease(.8f,3.29f,d)*(.29f*noise(x*.37f,z*.483f)+.064f*fractal(x*.91f,z*1.27f,3)-.084f*z);
}
struct Field{
 static constexpr int W=505,H=445;
 static constexpr float grid=.046f;
 struct Cell{float t,life,coal,h,grass,water,tip;};
 vector<Cell> a;
 vector<V> fire; // attached height, cooling, radiant preheat
 vector<float> cloud;
 static V pos(int n){return V((n%W-W/2)*grid,0,(n/W-H/2)*grid);}
 static int index(float x,float z){
   int i=clamp(int(x/grid+W/2+.5f),0,W-1),j=clamp(int(z/grid+H/2+.5f),0,H-1);return i+j*W;
 }
 Field():a(W*H),fire(W*H),cloud(64*64*64){
   for(int i=0;i<int(cloud.size());i++)cloud[i]=signedf(i+4321);
   using Pair=std::pair<float,int>;
   std::priority_queue<Pair,vector<Pair>,std::greater<Pair>> queue;
   for(int i=0;i<W*H;i++){
     V p=pos(i);float x=p.x,z=p.z,d=rim(x,z),h=earth(x,z);
     float fuel=sat(.62f+.29f*fractal(x*.91f,z*.91f,3)+.105f*noise(5*x,6*z));
     float ring=ease(.624f,.166f,d),s=1e5f;
     if(i/W==0){s=-.432f+.039f*noise(.496f*x,17)+.037f*noise(x*.21f,14)+.007f*x;queue.emplace(s,i);}
     a[i]={s,.074f+.076f*fuel+.511f*ring*(.861f-.128f*min(z,1.89f)),.201f+.214f*fuel,h,fuel,d,.63f+.42f*noise(3*x,3*z)+.19f*noise(x*17,z*17)};
   }
   const int di[8]={1,W,-1,-W,1+W,W-1,1-W,-W-1};
   while(!queue.empty()){
     auto [age,i]=queue.top();queue.pop();if(a[i].t<age)continue;
     if(i%W==0||i%W==W-1||i/W==H-1)continue;
     for(int k=0;k<8;k++){
       int j=i+di[k];if(j<0||j>=W*H)continue;
       Cell &p=a[j];if(p.water<.039f)continue;
       V d=unit(pos(j)-pos(i));float speed=(10.64f+5.39f*ease(1.061f,.197f,p.water))*(.75f+.47f*p.grass)*(.886f+.13f*d.z+.1f*d.x);
       float arrive=age+grid*(k<4?1:1.4142f)/speed;
       if(arrive<p.t){p.t=arrive;queue.emplace(arrive,j);}
     }
   }
 }
 void ignite(float t){
   for(int j=0;j<int(a.size());j++){
    auto q=a[j];float u=t-q.t;
    float cooling=control?0:ease(.134f*q.life,.83f*q.life,u)*ease(q.life+q.coal,q.life*.538f,u);
    float heat=ease(-.034f,.034f,u)*ease(q.life+.072f,.043f,u);
    float g=ease(.0f,.031f,u)*ease(q.life,.41f*q.life,u);
    V p=pos(j);
    float wind=noise(p.x*3.21f-t*2.71f,p.z*4.42f-t*7.3f);
    float h=g*(.496f+.613f*q.grass)*max(.27f,q.tip+.33f*wind);
    fire[j]={h,cooling,sat(.24f*cooling+heat)};
   }
 }
 float turb(V p)const{
   auto ix=[](int i,int j,int k){return (i&63)+64*(j&63)+4096*(k&63);};
   int i=floorf(p.x),j=floorf(p.y),k=floorf(p.z);float x=curve(p.x-i),y=curve(p.y-j),z=curve(p.z-k);
   auto layer=[&](int k){
     return mix(mix(cloud[ix(i,j,k)],cloud[ix(i+1,j,k)],x),mix(cloud[ix(i,j+1,k)],cloud[ix(i+1,j+1,k)],x),y);
   };
   return mix(layer(k),layer(k+1),z);
 }
};
struct Wildfire{
 Field &field;
 float t;
 Camera cam;
 Wildfire(Field&f,float time):field(f),t(time){
   field.ignite(t);
   V target={-.19f+.42f*t,.19f,-1.513f+2.17f*t-.499f*ease(.53f,.918f,t)};
   float orbit=ease(.02f,.9f,t);
   cam.look(V(-2.9f+5.19f*orbit,4.07f+2.03f*orbit,8.84f-.78f*t),target,56.3f-6.79f*ease(.42f,.79f,t),.032f-.049f*t);
 }
 static V embers(float c){return V(1.481f*sat(c*1.48f),.459f*sq(c),.051f*fourth(c));}
 void meadow(Scene&s){
   mesh(s,255,215,[&](float u,float v){float x=36*u-18,z=17*v-10;return V(x,earth(x,z),z);},[](float,float){return Ink(0x291b22,SOIL);},false);
   mesh(s,137,121,[&](float u,float v){
     float x=5.59f*(u-.5f),z=4.74f*(v-.5f);
     return V(x,-.27f*ease(.323f,.751f,rim(x,z)),z);
   },[](float,float){return Ink(0x222e43,WATER);},false);
   for(int i=0;i<111000;i++){
     float x=signedf(i,1)*10.53f,z=-8.17f+14.37f*randf(i,3);
     int k=Field::index(x,z);
     const auto &a=field.a[k];if(a.water<.001f)continue;
     float root=earth(x,z),age=t-a.t;
     V p=V(x,root-.009f,z);
     float h=(.043f+.395f*sq(randf(i,7)))*(.73f+.63f*a.grass)*(1-.781f*ease(.01f,a.life,age));
     float wind=.18f*sinf(13*t-z*1.3f+1.12f*x);
     V q=p+h*V(.367f+.29f*signedf(i,13)+wind,1,.24f+.334f*signedf(i,14));
     V n=unit(cross(q-p,xz(randf(i,17)*tau)))*(.006f+.012f*randf(i,32));
     V c=mix(rgb(0x554225),rgb(0xd6b074),randf(i,35));
     s.tri(p-n,p+n,q,Ink(c,GRASS));
     if(i%4==0)s.tri(p-X*.009f,p+X*.009f,q+Z*.083f*h+X*.07f,Ink(c*.82f,GRASS));
     if(a.t>0&&i%28==0){
       float y=(age-.012f-.14f*randf(i,52))/.182f;
       if(y>0&&y<1){
          V a=q+V(.85f*y+.34f*sinf(i+8*y)*y,1.87f*y,.66f*y);
          V v=unit(V(.93f+.26f*sinf(i+8*y),1,.43f));
          s.tri(a-X*.006f,a+X*.006f,a+v*(.04f+.068f*y),Ink(embers((1-y)*1.36f),ASH));
       }
     }
   }
 }
 V sky(V d)const{
   float b=atan2f(d.x,-d.z);
   V sky=mix(rgb(0xc68165),rgb(0x171b37),ease(-.196f,.041f,d.y));
   for(int j=0;j<4;j++){
     float ridge=-.077f-.023f*j+.043f*fractal(4.67f*b,j+9,6,.59f);
     if(d.y<ridge)sky=mix(rgb(0x654457),rgb(0x19213a),j*.316f);
   }
   return sky;
 }
 V water(V p)const{
    float d=ease(-.014f,-.222f,rim(p.x,p.z));
    float n=noise(p.x*3.9f-t*1.27f,p.z*25-t*4.01f)+.45f*noise(p.x*11.12f,p.z*51-t*7.33f);
    float glint=gauss((p.x+.43f-.541f*n+.17f*p.z)/.582f);
    return mix(rgb(0x102137),rgb(0x69849a),sat(.32f+.204f*n+.41f*glint))*d+V(.287f,.351f,.369f)*(glint*ease(.31f,.963f,n));
 }
 V surface(Pixel a,const Raster&)const{
    V c=a.ink.color,p=a.p;
    if(a.ink.mat==WATER)return water(p);
    if(a.ink.mat==ASH)return c*1.63f;
    int k=Field::index(p.x,p.z);auto &cell=field.a[k];V e=field.fire[k];
    float small=noise(p.x*37,p.z*39),age=t-cell.t;
    float black=ease(.018f,.11f,age);
    float glow=0;
    if(e.y>.002f){
      float firebed=noise(p.x*3.69f-t,p.z*4.84f)+.52f*noise(8*p.x+2*t,9*p.z);
      float fleck=noise(21*p.x+11*p.z,26*p.z-13*p.x);
      glow=e.y*max(0.f,.123f+.231f*small+.192f*fleck+.251f*firebed);
      if(a.ink.mat==GRASS)glow*=1.48f;
    }
    V moon=V(.176,.211,.339)*(.49f+.59f*sat(a.n.y));
    float near=ease(-.144f,.015f,age)*ease(cell.life+.087f,.033f,age);
    V burnt=mix(c,rgb(0x191220),black);
    V normal=burnt*(moon+V(1.54f,.87f,.34f)*near*(.27f+.76f*sat(a.n.y)));
    if(a.ink.mat==GRASS)normal+=V(.058,.105,.173)*(.551f+.37f*small);
    float live=sat(e.x*3);
    return normal+embers(live*(.423f+.36f*small)+max(0.f,glow))*(a.ink.mat==SOIL?.75f:1.17f);
 }
 // Integrate flame emissions from a ground hit towards the lens or back
 // along a specular lake ray. Each tongue remains attached to a fuel cell.
 V volume(V start,V delta,bool mirror,float jitter)const{
    
    float heat=0,smoke=0;
    V p=start+delta*(.016f*jitter);
    for(int i=0;i<34;i++){
      int cell=Field::index(p.x,p.z);
      const auto& a=field.a[cell];
      float h=p.y-a.h;
      if(h>1.51f&&i>4)break;
      if(h<-.046f&&mirror&&a.water>0)break;
      int root=Field::index(p.x-.377f*h,p.z-.286f*h);
      V now=field.fire[root];
      float stride=.044f;
      if(now.x<.004f&&now.y<.04f){stride=.142f;}
      else if(h>.0f){
        V uv=V(p.x*4.58f-t*4.19f,p.y*2.83f-t*13.43f,p.z*5.53f-t*3.03f);
        float n=field.turb(uv),m=field.turb(uv*2.25f+V(2.77f,t*6.7f,11.08f));
        float wind=.083f*n+.045f*m;
        float x=p.x-h*(.37f+.173f*m)-wind,z=p.z-h*(.279f+.124f*n)-.071f*m;
        int id=Field::index(x,z);
        const auto&f=field.a[id];
        V v=field.fire[id];
        float y=max(0.f,p.y-f.h);
        if(v.x>.001f&&y<v.x+.164f){
          float flicker=field.turb(uv*3.96f+V(3,.841f,t*22));
          float q=(v.x-y)*1.42f+.355f*n+.223f*m+.146f*flicker;
          float glow=ease(-.19f,.48f,q)*(.36f+.79f*sat(q+.1f));
          heat+=glow*(.594f-.18f*y);
          
        }
        smoke+=v.y*ease(.16f,1.02f,y)*sat(.218f+.481f*n+.22f*m);
      }
      p+=delta*stride;
    }
    V flame(1.376f*(1-expf(-1.18f*heat)),.918f*(1-expf(-.271f*heat)),.722f*(1-expf(-.091f*heat)));
    V haze=V(.26,.187,.21)*(1-expf(-.207f*smoke));
    return flame+haze;
 }
 Frame print(int w,int h){
   Scene sc;sc.tris.reserve(247000);meadow(sc);
   Negative film(w,h,2);
   Sun light{unit(V(-.5,1,-1)),O,24,0,0};
   film.expose(sc,cam,light,*this,0);
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
     int i=x+y*w;float d=film.depth[i];
     V ray=cam.b.z+cam.b.x*((x-(w-1)*.5f)/cam.focal(w))+cam.b.y*(((h-1)*.5f-y)/cam.focal(w));
     V p=cam.b.p+ray*d;
     if(d>45)continue;
     bool lake=abs(p.y)<.006f&&rim(p.x,p.z)<.006f;
     float j=.41f*signedf(i);
     V col=film.f.pix[i];
     if(lake){
       float rip=noise(p.x*3,p.z*29-t*5.1f)+.42f*noise(p.x*9,p.z*55-t*8);
       V v=reflect(ray,unit(Y+V(.026f*rip,0,.061f*rip)));
       col+=volume(p,v/max(.24f,v.y),true,j)*V(.834,.656,.448);
     }
     V flames=volume(p,ray/min(-.151f,ray.y),false,j);
     col=col*(1-.71f*sat(flames.y))+flames;
     film.f.pix[i]=col;
   }
   film.f.halo(.421f,.48f,.007f);
   film.f.halo(.189f,.38f,.025f);
   film.focus(cam.focus,3.26f,.188f);
   return film.print(.045f,.132f,.006f,.53f,.053f);
 }
};
Frame shoot(int w,int h,float t,int){static Field field;Wildfire hillside(field,t);return hillside.print(w,h);}
}
