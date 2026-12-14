#pragma once
#include "marsh.hpp"
// The ground is a perspective adaptive height mesh. The falling water is
// integrated between the terrain and camera in sheared, sloping world slices.
struct Virga:Stage{
 float t,wind,heat,build;
 V star=unit(V(.39f,.073f,-1));
 Frame storm;
 vector<float> depths;
 struct Mesa{float x,d,w,l,h,top;};
 std::array<Mesa,14> formations{{
   {-3.87f,8.17f,1.15f,.93f,1.05f,.891f},
   {-4.01f,11.41f,1.23f,1.76f,1.42f,.84f},
   {4.84f,10.11f,1.59f,1.18f,1.45f,.724f},
   {5.90f,15.64f,1.23f,1.69f,1.98f,.946f},
   {4.36f,16.66f,.628f,.53f,1.471f,.807f},
   {-7.86f,19.15f,2.26f,2.72f,2.17f,.913f},
   {-5.49f,15.96f,.71f,.76f,1.55f,.818f},
   {9.84f,22.2f,2.08f,1.12f,2.61f,.86f},
   {1.14f,29.3f,2.67f,2.16f,1.52f,.59f},
   {-3.46f,31.4f,3.4f,2.72f,1.43f,.84f},
   {-3.05f,10.62f,.31f,.36f,1.37f,.67f},
   {-3.58f,11.126f,.39f,.66f,1.71f,.89f},
   {3.83f,11.67f,.376f,.87f,.99f,.752f},
   {3.62f,12.67f,.205f,.332f,1.31f,.731f}
 }};
 Virga(int w,int h):Stage(w,h,2),storm(w/2,h/2){valley();}
 float wash(float d)const{return .616f*sin(.78f*d+1.07f)+.87f*cos(.38f*d)+.161f*sin(1.94f*d+1)+.76f;}
 V land(float x,float d)const{
   float ridge=fbm(x*1.67f,d*1.74f,5);
   float grain=fbm(x*6.63f,d*6.75f,4);
   float gorge=abs(x-wash(d)-.086f*grain);
   float keep=ss(.279f,.76f,gorge);
   float relief=abs(fbm(x*.53f,d*.47f,4));
   float h=.07f+.07f*ridge+.038f*grain+.176f*relief;
   float banks=.18f+.792f*ss(1.4f,4.36f,abs(x+.27f*sin(d*.41f)));
   h*=banks;
   h+=.62f*ss(24.f,52.f,d)*(.73f+.68f*fbm(x*.19f,d*.29f,5));
   for(auto m:formations){
     float v=(d-m.d)/m.l,u=(x-m.x)/m.w;
     if(abs(u)>2.6f||abs(v)>2.6f)continue;
     float flow=fbm(x*1.38f+.3f*grain,d*1.76f+.23f*ridge,4);
     float ravine=.19f*abs(flow)+.117f*abs(2*ridge+.31f*grain);
     float r=sqrt(sqrt(p4(u)+p4(v)))+.12f*flow+.049f*grain+ravine-.23f;
     float talus=.52f*ss(2.1f,.32f,r);
     float mesa=ss(m.top+.127f,m.top-.021f,r);
     float erode=.398f*mesa+.119f*ss(m.top-.081f,m.top-.331f,r);
     float l=m.h*(talus+erode)+.053f*ridge+.044f*grain;
     l+=.021f*sin(36*l+1.75f*ridge)*ss(.02f,.37f,l);
     h=smoother(h,l,.165f);
   }
   float bed=ss(.294f,.19f,gorge+.029f*ridge-.055f*sin(3*d));
   h=mix(.017f+.008f*grain,h,keep*ss(29,18,d)+ss(18,29,d));
   float steppe=ss(27,62,d);
   h+=steppe*(1.28f+.767f*fbm(x*.139f,d*.2f,6));
   return V(h,bed*ss(21,12,d),ridge);
 }
 void valley(){
   int nx=552,ny=317;
   grid(1,nx,ny,[&](float u,float v){
     float d=3.75f*expf(v*3.159f);
     float x=(u-.5f)*(1.42f*d+.57f);
     V h=land(x,d);
     return Vertex{V(x,h.x,-d),h,V(x,h.x,d)};
   });
   RNG g{7362};
   for(int i=0;i<2590;i++){
     float d=g.span(5.11f,14.79f),x=g.s()*.58f*d;
     float radius=g.span(.0019f,.028f);
     V h=land(x,d);
     if(abs(x-wash(d))<.28f||h.x>.81f)continue;
     if(i%61==0){
       float k=.071f+.116f*g.r();
       V p(x,h.x-.025f,-d);
       V bark=rgb(0x3a1f1f);
       V fork=p+V(g.s()*.03f,k*.6f,g.s()*.03f);
       bar(3,p,fork,k*.061f,bark,5,k*.035f);
       for(int j=0;j<6;j++){
          V b=fork+V(g.s()*.46f,.13f+g.r()*.42f,g.s()*.39f)*k;
          V top=b+V(g.s()*.115f,g.span(.06f,.31f),g.s()*.14f)*k;
          bar(3,fork,b,k*.042f,bark,4,k*.022f);
          bar(3,b,top,k*.024f,bark,4,k*.016f);
          for(int m=0;m<9;m++){
            V l=V(g.s()*.232f,g.s()*.27f,g.s()*.183f);
            bar(3,top,top+l*k,k*.035f,mix(rgb(0x322125),rgb(0x846139),g.r()),3,.0001f);
          }
       }
     }else if(i%8==0){
       float k=g.span(.021f,.084f);
       V stem(x,h.x-.015f,-d);
       for(int j=0;j<8;j++){
          V end=stem+V(g.s(),g.r()+.2f,g.s())*k;
          bar(3,stem,end,k*.086f,rgb(0x693624),3,k*.047f);
          ell(3,end,V(.34f,.263f,.34f)*k,mix(rgb(0x674124),rgb(0x986034),g.r()),{},5,.39f);
       }
     }else ell(2,V(x,h.x,-d),V(radius,radius*.77f,radius),rgb(0x8c4528),{},5,.17f);
   }
 }
 V landscape(Hit s,int x,int y,float z,V bg){
    auto[p,n,v,h,q,m]=s;
    float d=-p.z;
    float sh=shade(p,n);
    float lit=clip(.016f+.94f*dot(n,lamp));
    float rocky=noise(p.x*37,d*39),pebble=noise(p.x*103,d*99);
    float fault=fbm(q.x*.81f,d*.73f,4);
    float profile=p.y+.087f*fault+.084f*sin(.64f*p.x)+.042f*sin(p.y*3.37f);
    float line=sin(PI*17*profile+.37f*rocky)+.419f*sin(37*p.y+fault);
    V base=mix(rgb(0x8b371e),rgb(0xeb8341),ss(-.78f,.87f,h.z*.67f+line*.38f+rocky*.25f));
    base=mix(base,rgb(0xf1be7d),.21f*ss(.71f,1.14f,line)*ss(.12f,.36f,p.y));
    base*=1+.131f*rocky+.126f*pebble+.061f*fault;
    base=mix(base,rgb(0xffdb9c)*(.94f+.063f*rocky+.041f*pebble),h.y);
    if(m!=1)base=h;
    float sweep=ss(-.84f,.68f,noise(p.x*.305f+d*.072f-.37f*t,d*.282f+.36f*t)+.72f*sin(.431f*d-.38f*t));
    float sky=.28f+.49f*clip(n.y);
    V fill=V(.29f,.368f,.61f);
    V bounce=V(.162f,.057f,.08f);
    V key=V(1.81f,1.27f,.86f);
    float cast=(.31f+.73f*sh)*(.39f+.71f*sweep);
    V c=base*(sky*fill+bounce+key*(lit*cast));
    if(m==1)c+=V(.068f,.04f,.062f)*clip(n.y);
    V haze=mix(rgb(0x644267),rgb(0xe59977),ss(14,45,d));
    float fog=1-expf(-.045f*max(0.f,d-4));
    c=mix(c,haze,fog);
    return mix(c,bg,ss(33,86,d));
 }
 float cloudBase(float x,float d)const{
   return 5.02f+.062f*x+.13f*sin(d*1.32f+x*.32f)+.384f*noise(x*.54f-.47f*t,d*.67f)+.118f*noise(x*2.34f,d*2.78f+t*.331f);
 }
 float vapor(V p)const{
   float u=p.x-.77f*t-.237f*p.y,d=-p.z;
   float noise=fbm3(V(u*.65f,p.y*.92f,d*.65f),4);
   float top=9.17f+1.18f*noise;
   float low=cloudBase(p.x,d)-.67f*noise;
   float radius=abs(u+1.69f)+.319f*(d-17);
   
   return ss(11.76f,14.6f,d)*ss(26,19,d)*ss(low-.11f,low+.45f,p.y)*ss(top,top-.61f,p.y)*ss(11.72f,6.03f,abs(u+2)-1.74f*noise);
 }
 V heavens(V d)const{
   float y=d.y/(-d.z),x=d.x/(-d.z);
   float high=fbm(x*7.7f-t*.234f,y*33,5);
   float cloud=fbm(x*13+.21f*t,y*34,4);
   float layer=ss(.026f,.36f,y+.036f*high);
   V air=mix(rgb(0xffa470),rgb(0x593361),layer);
   float dist=sq((x-.39f)*1.73f)+sq((y-.066f)*3);
   float glare=expf(-dist*13.39f);
   air+=V(1.29f,.91f,.49f)*(glare*.83f+.17f*expf(-dist*6));
   air+=V(1.7f,1.56f,1.13f)*ss(.0027f,.0024f,dist);
   float distant=ss(.19f,.89f,high+cloud*.53f)*ss(.056f,.23f,y);
   air=mix(air,rgb(0x864767),distant*.533f);
   air+=V(.176f,.112f,.123f)*(.27f*high+.21f*cloud);
   if(y<.081f)return air;
   V c{};
   float tr=1;
   // Exponential attenuation through each piece of the convective deck.
   for(int k=0;k<29;k++){
     float z=11.8f+.478f*k;
     V p=cam.eye+d*z;
     float rho=vapor(p);
     if(rho<.002f)continue;
     float obstruction=vapor(p+V(.731f,.184f,-.24f));
     float edge=clip(.42f+.68f*rho-.963f*obstruction);
     float floor=ss(6.15f,4.29f,p.y);
     float bottom=ss(6.45f,4.38f,p.y)*ss(21,15,z);
     float rim=ss(.159f,.0f,rho)*edge;
     V col=mix(rgb(0x1a163d),rgb(0x634565),.39f+.58f*floor-.24f*obstruction);
     col+=V(.65f,.326f,.202f)*(edge*(.43f+.57f*glare)+.58f*rim);
     col+=V(.41f,.18f,.15f)*bottom*ss(.26f,.842f,1-rho);
     float q=1-expf(-1.48f*rho);
     c+=col*(q*tr);tr*=1-q;
     if(tr<.008f)break;
   }
   return c+air*tr;
 }
 // At a fixed depth and age, invert each bundle's horizontal advection to
 // recover the nozzle. Evaporation integrates the dry path before extinction.
 V rain(V direction,float limit,V back)const{
   float y=direction.y,z= -direction.z;
   if(y/z>.31f||limit<12.1f)return back;
   float density=0,rim=0,halo=0;
   for(int k=0;k<15;k++){
     float d=13.2f+k*.388f;
     if(d/z>limit)break;
     V p=cam.eye+direction*(d/z);
     if(p.y<.04f||p.y>5.59f)continue;
     float h=5.14f-p.y;
     float age=clip(h/4.96f);
     float dry=ss(.67f,2.94f,h);
     float bend=.221f*h+wind*.183f*h*h*(.29f+.71f*dry);
     float gust=(.39f+.82f*wind)*sq(age)*(.68f*noise(d*1.31f+2.8f*t,h*.72f-t*2.12f)+.25f*sin(4.6f*h-7*t+d));
     float x=p.x+2.47f-1.267f*t-bend-gust;
     if(abs(x)>4.2f)continue;
     float r=sq(x/3.13f)+sq((d-16.13f)/2.37f);
     float size=noise(x*1.148f,d*1.43f);
     float source=ss(1.31f,.041f,r-.462f*size);
     if(source<.001f)continue;
     float thread=fbm(x*5.74f+.24f*noise(d*1.1f,age*4-t*2.1f),d*4.12f+t*.543f,3);
     float trail=noise(x*29.6f+.41f*noise(d,h),h*.76f-3.83f*t+d);
     float drops=clip(.523f+.534f*thread+.319f*trail+.157f*noise(h*4-9*t,x*11));
     float dist=ss((1.88f+3.72f*build)+.28f*thread,(1.22f+3.61f*build)+.21f*thread,h);
     float starts=.79f+.195f*size+.131f*thread+.036f*trail;
     float remain=control?starts:max(0.f,starts-(.043f+.058f*heat)*max(0.f,h-.61f)*h)*ss(.39f,.83f,p.y);
     float extinction=source*drops*dist*remain*ss(5.62f,4.24f,p.y+.33f*size+.16f*thread);
     density+=extinction;
     rim+=extinction*clip(.497f+.17f*x+.053f*thread);
     halo+=source*drops*dist*ss(.35f,.07f,remain)*ss(.0f,.28f,remain);
   }
   if(density<.0001f)return back;
   V body=mix(rgb(0x1a183e),rgb(0x784572),rim/(density+.001f));
   body+=V(.07f,.047f,.107f)*ss(.256f,.0f,y);
   body+=V(.221f,.126f,.132f)*ss(0.f,.91f,rim/(density+.001f))*.36f;
   return mix(back,body,1-expf(-density*.987f))+V(.132f,.081f,.097f)*clip(halo*.81f);
 }
 void draw(int fi)override{
   t=fi/143.f;heat=ss(.315f,.878f,t);wind=.168f+1.83f*ss(.178f,.958f,t);build=ss(.0f,.44f,t);
   V eye(-.349f+.667f*t,1.54f+.117f*t,.24f*t);
   view(eye,V(-.398f+1.134f*t,2.614f,-16.35f),18.89f-.701f*t,V(0,.0f,-13));
   sun(V(.94f,.42f,-.32f),V(0,0,-13.49f),29);
   raster<true>();raster<false>();
   for(int j=0;j<storm.h;j++)for(int i=0;i<storm.w;i++)storm(i,j)=heavens(ray(2*i+.5f,2*j+.5f));
   Frame im(W,H);
   for(int j=0;j<H;j++)for(int i=0;i<W;i++)im(i,j)=storm.sample(i*.5f-.25f,j*.5f-.25f);
   resolve(im,[&](Hit h,int x,int y,float z,V b){return landscape(h,x,y,z,b);},&depths);
   for(int j=0;j<H;j++)for(int i=0;i<W;i++){
     V d=ray(i,j);
     im(i,j)=rain(d,depths[i+j*W],im(i,j));
   }
   finish(im,.124f,.51f,.023f,.62f,1.017f);im.write();
 }
};
