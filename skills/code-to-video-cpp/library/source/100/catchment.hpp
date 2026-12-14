// A relief assembled from clipped contours. Only water able to reach a saddle
// pays the propagation delay into the next catchment.
#pragma once
#include <queue>
namespace catchment{
constexpr int W=175,H=133;
constexpr float dx=.073f,stepY=.104f;
enum {LEVEL,WALL,SEA,CYPRESS,TILE,STONE,WOOD,GLASS,PLINTH};
Ink terracotta(0xcd4930,TILE),ochre(0xe0a141,STONE),cream(0xffdda6,STONE),dark(0x39252c,GLASS),sage(0x2b6058,CYPRESS),gold(0xf09a31,WOOD);
float elevation(float x,float z){
 float s=(x-.51f*z)*.891f,t=(z+.51f*x)*.891f;
 float q=fbm(.69f*s,.84f*t,4);
 float bowl=sq((abs(s)-2.838f+.218f*q)/2.867f)+sq((t+.163f*q)/(s>0?2.716f:2.64f));
 float r=bell(.445f*(abs(s)-.381f));
 float y=.062f+1.073f*bowl+(.182f*q+.079f*noise(2*s,2*t))*(1-bell(s/.84f));
 y+=r*(.54f*ease(.058f,.75f,abs(t))+.65f*bell((abs(t)-1.67f)/.876f));
 y+=.16f*sinf(t*3.93f+s*1.61f)*ease(.11f,1.02f,abs(t));
 y-=.176f*bell(t/.216f)*bell(s/.486f);
 float plateau=1-ease(.51f,1.27f,sqrtf(sq(abs(t)-1.742f)+sq(s*.92f)));
 y=mix(y,1.993f+.022f*noise(s*2,t*2),plateau);
 return clamp(y,.027f,1.906f+.201f*noise(x*.88f,z*.77f)+.12f*q);
}
float flat(float x,float z){return floorf(elevation(x,z)/stepY)*stepY;}
float worldX(int i){return (i-W/2)*dx;}
float worldZ(int j){return (j-H/2)*dx;}
float level(float f){return .202f+.01195f*min(f,104.f);}
V land(int n){
  float y=stepY*n;
  return mix(mix(rgb(0xe6bf74),rgb(0xf8d889),ease(.12f,.81f,y)),mix(rgb(0x8cbb68),rgb(0xb5d482),ease(1.25f,2.1f,y)),ease(.83f,1.66f,y));
}
struct Domain{
 vector<float> height=vector<float>(W*H),eta=vector<float>(W*H,1e4f);
 Press relief;
 void terrace(V a,V b,V c){
   int k=int(floorf(min({a.y,b.y,c.y})/stepY)),l=int(floorf(max({a.y,b.y,c.y})/stepY));
   V points[8]={a,b,c};int n=3;
   for(int j=k;j<=l&&n>2;j++){
     V high[8],low[8],cuts[3];int lo=0,hi=0,split=0;
     float y=(j+1)*stepY;
     for(int i=0;i<n;i++){
       V p=points[i],q=points[(i+1)%n];
       if(p.y<y)low[lo++]=p;else high[hi++]=p;
       if((p.y>=y)!=(q.y>=y)){
         V t=mix(p,q,(y-p.y)/(q.y-p.y));t.y=y;
         low[lo++]=high[hi++]=cuts[split++]=t;
       }
     }
     for(int i=0;i<lo;i++)low[i].y=y-stepY;
     for(int i=2;i<lo;i++)relief.tri(low[0],low[i-1],low[i],Ink(land(j),LEVEL));
     if(split==2)relief.quad(cuts[0],cuts[1],cuts[1]-Y*stepY,cuts[0]-Y*stepY,Ink(mix(land(j),rgb(0xb37546),.51f),WALL));
     std::copy(high,high+hi,points);n=hi;
   }
 }
 Domain(){
   relief.tris.reserve(208000);
   for(int j=0;j<H;j++)for(int i=0;i<W;i++)height[i+j*W]=elevation(worldX(i),worldZ(j));
   for(int j=0;j<H-1;j++)for(int i=0;i<W-1;i++){
     auto pt=[&](int x,int z){return V(worldX(x),height[x+z*W],worldZ(z));};
     V a=pt(i,j),b=pt(i+1,j),c=pt(i+1,j+1),d=pt(i,j+1);
     terrace(a,b,c);terrace(a,c,d);
   }
   auto side=[&](V p,V q){relief.quad(p,q,V(q.x,-.4,q.z),V(p.x,-.4,p.z),Ink(0xcf9c68,WALL));};
   for(int i=0;i<W-1;i++)for(int j:{0,H-1}){
    float x=worldX(i),z=worldZ(j);
    side({x,flat(x,z),z},{x+dx,flat(x+dx,z),z});
   }
   for(int j=0;j<H-1;j++)for(int i:{0,W-1}){
    float x=worldX(i),z=worldZ(j);side({x,flat(x,z),z},{x,flat(x,z+dx),z+dx});
   }
   relief.box({0,-.58,0},V(W*dx+.287,.38,H*dx+.291),Ink(0x926045,PLINTH));
   relief.box({0,-.91f,0},V(32,.25,27),Ink(0x365045,PLINTH));
   // Arrival time at a neighbour is bounded by travel and by the overtopping of the local step.
   using Pair=std::pair<float,int>;
   std::priority_queue<Pair,vector<Pair>,std::greater<Pair>> heap;
   int source=W/2-34+(H/2+17)*W;
   heap.push({-27.f,source});eta[source]=-27.f;
   while(!heap.empty()){
     auto [f,a]=heap.top();heap.pop();if(f>eta[a])continue;
     for(int x=-1;x<=1;x++)for(int z=-1;z<=1;z++){
       int i=a%W+x,j=a/W+z;
       if(i<0||j<0||i>=W||j>=H)continue;
       int b=i+j*W;
       float barrier=(stepY*floorf(height[b]/stepY)-level(0))/.01195f;
       float t=max(f+(x&&z?.382f:.271f),barrier);
       if(t<eta[b]){eta[b]=t;heap.push({t,b});}
     }
   }
   if(control)for(int i=0;i<W*H;i++)eta[i]=(stepY*floorf(height[i]/stepY)-level(0))/.01195f;
 }
 float sample(const vector<float>&v,float x,float z)const{
   float u=clamp(x/dx+W/2,0.f,W-1.001f),t=clamp(z/dx+H/2,0.f,H-1.001f);int i=u,j=t;
   auto p=v.data()+i+j*W;return mix(mix(p[0],p[1],u-i),mix(p[W],p[W+1],u-i),t-j);
 }
 float flood(float x,float z,float f,float age)const{
   float s=.891f*(x-.51f*z),t=.891f*(z+.51f*x);
   float tide=level(f)+.014f;
   if(control||s<=0)return tide;
   float ramp=ease(.0f,.72f,s);
   float depth=sample(height,x,z);
   float fill=.027f+(tide-.027f)*ease(100,136,f);
   float film=min(tide,depth+.058f+.025f*sinf(15*s-.53f*f));
   return mix(tide,max(fill,film),ramp);
 }
 float threshold(float x,float z,float f,float ground,float eta)const{
   float s=.891f*(x-.51f*z),t=.891f*(z+.51f*x);
   float tide=level(f)+.014f;
   if(control||s<=0)return f-eta;
   float fill=.027f+(tide-.027f)*ease(100,136,f);
   float lip=.261f+.188f*ease(83,103,f)+.224f*ease(.12f,2.62f,s);
   float plume=(lip-abs(t+.051f*sinf(6*s)+.091f*sinf(2*s+.034f*f)))*6;
   if(s>2.607f)plume=min(plume,6.7f*(1-sq((s-2.607f)/.591f)-sq(t/.689f)));
   plume+=8*ease(.51f,0,s);
   return min(f-eta,max(plume,(fill-ground+.025f)/.018f));
 }
 void water(Press&s,int f){
   vector<float> wet(W*H);
   for(int j=0;j<H;j++)for(int i=0;i<W;i++)wet[i+j*W]=threshold(worldX(i),worldZ(j),f,height[i+j*W],eta[i+j*W]);
   if(!control){
     // A downstream pool may occupy only the lower cells connected to the source.
     vector<char> reached(W*H);
     std::queue<int> front;int a=W/2-34+(H/2+17)*W;
     reached[a]=1;front.push(a);
     while(!front.empty()){
       int i=front.front();front.pop();
       for(int d:{1,-1,W,-W}){int p=i+d;if(p<0||p>=W*H||reached[p]||wet[p]<0||abs(p%W-i%W)>1)continue;reached[p]=1;front.push(p);}
     }
     for(int k=0;k<W*H;k++)if(!reached[k]&&wet[k]>=0)wet[k]=-1;
   }
   auto volume=[&](V a,V b,V c){
     V in[3]={a,b,c},p[5],crossing[2];int n=0,k=0;
     for(int i=0;i<3;i++){
       V u=in[i],v=in[(i+1)%3];
       if(u.y>=0)p[n++]=u;
       if((u.y>=0)!=(v.y>=0))p[n++]=crossing[k++]=mix(u,v,u.y/(u.y-v.y));
     }
     if(n<3)return;
     auto floodPt=[&](V q){
       return V(q.x,flood(q.x,q.z,f,q.y)+.007f*sinf(q.x*12+q.z*7-.19f*f),q.z);
     };
     Ink blue(0x168dc1,SEA);
     for(int i=2;i<n;i++)s.tri(floodPt(p[0]),floodPt(p[i-1]),floodPt(p[i]),blue);
     if(k==2){V a=floodPt(crossing[0]),b=floodPt(crossing[1]);s.quad(a,b,b-Y*1.48f,a-Y*1.48f,blue);}
   };
   for(int j=0;j<H-1;j++)for(int i=0;i<W-1;i++){
     auto p=[&](int x,int z){return V(worldX(x),wet[x+z*W],worldZ(z));};
     V a=p(i,j),b=p(i+1,j),c=p(i+1,j+1),d=p(i,j+1);
     volume(a,b,c);volume(a,c,d);
   }
 }
};
void roof(Press&s,Basis b,float w,float h,float depth,Ink color){
 float rise=.324f*w;
 for(int k:{-1,1}){
   float a=-k*atanf(2*rise/w);
   Basis r=b.shift({k*.247f*w,h+rise*.495f,0}).roll(a);
   s.box(r,O,V(w*.692f,.039f,depth+.085f),color);
   for(int j=0;j<7;j++){
     float z=(j-3)*(depth+.084f)/6;
     s.rod(r.at(-w*.343,.021,z),r.at(w*.343,.021,z),.006f,color*.884f,5,false);
   }
 }
 for(float k:{-1.f,1.f})s.tri(b.at(-w/2,h,k*depth/2),b.at(w/2,h,k*depth/2),b.at(0,h+rise,k*depth/2),cream);
 s.rod(b.at(0,h+rise,-depth*.57f),b.at(0,h+rise,depth*.57f),.022f,color,10);
}
void villa(Press&s,Basis b,int seed,bool tower){
 float w=tower?.354f:.269f+.14f*randf(seed),depth=.31f+.087f*randf(seed+26),h=tower?.83f:.258f+.255f*randf(seed+84);
 Ink stone=seed%4?cream:ochre;
 s.box(b,{0,h*.5f-.16f,0},V(w,h+.32f,depth),stone);
 if(tower){
   s.box(b,{0,h-.07f,0},V(w+.06f,.051f,depth+.06f),gold);
   s.box(b,{0,h+.187f,0},V(w+.083f,.063f,depth+.083f),cream);
   s.box(b,{0,h+.061f,0},V(w-.02f,.208f,depth-.02f),stone);
   for(int i=0;i<4;i++){
      Basis a=b.yaw(i*pi*.5f);
      float d=i%2?w:depth;
      s.box(a,{0,h+.027f,d*.5f},V(.097,.137,.031),dark);
      s.tube(a.at(0,h+.088f,d*.5f-.012f),a.at(0,h+.088f,d*.5f+.012f),.048,.048,dark,18);
      s.tube(a.at(0,h-.252f,d*.5f),a.at(0,h-.252f,d*.5f+.02f),.077,.077,Ink(0xfaf2c6,GLASS),28);
      s.rod(a.at(0,h-.256,d*.5+.023),a.at(.04,h-.229,d*.5+.023),.011,dark);
   }
   if(b.p.z>0){
     s.tube(b.at(0,h+.213),b.at(0,h+.553),.321,.012,Ink(0x237569,TILE),4,true,false);
   }else{
     s.lathe(b,terracotta,{{h+.216f,.237f},{h+.284f,.215f},{h+.363f,.171f},{h+.427f,.057f},{h+.441f,.011f}},32);
     s.tube(b.at(0,h+.413),b.at(0,h+.553),.04,.018,gold,12);
   }
   s.ball(b.at(0,h+.553),V(.038),gold);
 }else{
   roof(s,b,w,h,depth,seed%2?terracotta:Ink(0xe16532,TILE));
   s.box(b,{.212f*w,h+.096f,-.093},V(.048,.131,.054),cream);
 }
 for(int k=0;k<4;k++){
   Basis a=b.yaw(pi*.5f*k);float d=(k%2?w:depth)*.5f;
   for(int i:{-1,1})s.box(a,{i*.076f,h-.124f,d},V(.047,.083,.018),dark);
   if(k%2==0)s.box(a,{0,.06f,d},V(.076,.126,.018),Ink(0x68503c,WOOD));
 }
}
void tree(Press&s,float x,float z,float h,int seed){
 float base=flat(x,z);
 s.tube({x,base-.167f,z},{x,base+h*.54f,z},.029,.024,Ink(0x743d24,WOOD));
 Ink col(seed%3==0?0x1f634b:seed%3==1?0x38845b:0x568f52,CYPRESS);
 if(seed%5==1)s.ball({x,base+h*.659f,z},V(.127,.179,.129),col,9,7,false);
 else s.lathe({{x,base,z}},col,{{.028,0},{.057,.071},{h*.46f,.089f},{h*.74f,.073f},{h*.973f,.032f},{h,0}},10);
}
V site(float x,float z){return V(.891f*x+.4544f*z,0,-.4544f*x+.891f*z);}
void villages(Press&s){
 for(int k:{-1,1}){
   int count=0;
   for(int j=-2;j<=2;j++)for(int i=-3;i<=3;i++){
     V p=site(i*.405f+.066f*signedf(i,j),k*1.782f+j*.437f+.065f*signedf(j,i));
     p.y=flat(p.x,p.z);if(p.y<1.495f)continue;
     int seed=i+9*j+29*k+593;
     Basis b=Basis{p}.yaw(.394f+.22f*signedf(seed));
     if(randf(seed)<.28f&&(i||j))tree(s,p.x,p.z,.548f,seed);
     else villa(s,b,seed,i==0&&j==0);
   }
   for(int i=0;i<70;i++){
     float t=i*tau/70;
     V p=site(1.71f*cosf(t),k*1.716f+1.117f*sinf(t));
     if(flat(p.x,p.z)>1.45f)tree(s,p.x,p.z,.22f+.51f*randf(i+273),i+364);
   }
 }
 for(int i=0;i<315;i++){
   float x=signedf(i+92)*6.2f,z=signedf(i+821)*4.63f;
   if(abs(x)<2.28f&&abs(z)<2.67f)continue;
   if(flat(x,z)>1.478f)tree(s,x,z,.186f+.437f*randf(i+316),i+202);
 }
 // A little pedestrian bridge joins the towns across the notch.
 Basis crossing=Basis{{0,1.567f,0}}.yaw(.471f);
 for(int i=0;i<23;i++){
   float z=(i-11)*.077f;
   s.box(crossing,{0,.094f-.14f*z*z,z},V(.232,.049,.071),Ink(0xcd9264,WOOD));
   if(i%3==1)for(float k:{-1.f,1.f})s.rod(crossing.at(k*.106,.092-.14*z*z,z),crossing.at(k*.106,.21-.14*z*z,z),.01,dark);
 }
 for(float k:{-1.f,1.f})for(float y:{.041f,.208f}){
   float u=.113f*k;
   s.sweep(28,7,y<.08f?Ink(0x774939,WOOD):cream,[&](float t){float z=(t-.5f)*1.72f;return crossing.at(u,y-.14f*z*z,z);},[&](float v){return V(y<.08f?.026f:.012f);},X);
 }
 for(float k:{-1.f,1.f})for(float m:{-1.f,1.f})s.rod(crossing.at(.081f*k,-.62f,m*.51f),crossing.at(.081f*k,.025f,m*.51f),.032,Ink(0x734829,WOOD));
}
void take(int f,int w,int h){
 static Domain model;
 static bool planted=false;if(!planted){villages(model.relief);planted=true;}
 Press s=model.relief;model.water(s,f);
 Lens l(w,h);
 float pan=ease(12,132,f),t=f/143.f;
 V aim={-1.273f+2.67f*pan,1.04f+.084f*sinf(t*pi),.27f-.65f*pan};
 l.view(aim+V(-2.86f+3.29f*t,10.81f+.294f*pan,8.62f-1.81f*pan),aim,12.15f-2.09f*sinf(t*pi));
 l.light({-.738,1,-.491},{0,1,0},16.7f,1720,.015);
 auto shader=[&](Sample a){
   V p=a.p,c=a.base;
   float occ=1-.58f*a.ao;
   float diff=.412f+.26f*sat(a.n.y)+.543f*sat(a.nl+.063f)*a.sh+.17f*sat(a.n.x*.67f+a.n.z);
   if(a.m==SEA){
    float q=model.sample(model.height,p.x,p.z);
    float depth=max(0.f,p.y-q);
    float age=f-model.sample(model.eta,p.x,p.z);
    float r=noise(7*p.x-.123f*f,13*p.z)+.27f*noise(26*p.x,24*p.z+.114f*f);
    float current=.891f*(p.x-.51f*p.z);
    float spill=control?0:ease(.04f,.61f,current)*ease(3.22f,2.36f,current)*ease(.25f,.034f,depth)*ease(132,111,f);
    float edge=ease(.195f,.043f,depth+.023f*r);
    float wave=bell(age*.43f);
    V color=mix(rgb(0x0863b5),rgb(0x01cbd8),ease(1.086f,.146f,depth));
    color=mix(color,rgb(0xade9c9),.71f*edge*(1-spill*.684f));
    float foam=ease(.89f,.13f,a.n.y)*.721f+wave*.513f+spill*(.33f+.3f*sinf(current*22-f*.867f));
    color=mix(color, V(.891f,1.119f,1.076f),sat(foam*(.77f+.43f*r)));
    color+=V(.32,.3,.17)*ease(.641f,.911f,r);
    color*=.743f+.273f*a.sh+.047f*r;
    return color*occ;
   }
   if(a.m==WALL){
    float v=fract(p.y/stepY);c*=.711f+.273f*ease(.13f,.81f,v)+.113f*ease(.73f,.93f,v);
   }
   if(a.m==LEVEL)c*=.985f+.047f*noise(6*p.x,5*p.z)+.079f*noise(p.x,p.z);
   if(a.m==CYPRESS)diff+=.104f;
   if(a.m==GLASS)diff+=.122f;
   float dust=noise(p.x*81+p.z*37,p.y*84-p.z*49);
   return c*(diff+.021f*dust)*occ+V(.07,.043,.013)*pow4(1-a.nv);
 };
 l.shoot(s,shader,[](V v){return V(.19,.31,.34);});
 l.lensblur(l.cam.focus,16,1.88f,8.7f);
 l.f.halo(.066f,.84f,.012);
 l.print(.57,.008,.852f,1.044f);
}
}
