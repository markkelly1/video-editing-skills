#pragma once
#include "marsh.hpp"
// Height, wetting and wave maps use a common ground coordinate system. A
// mirrored acacia is projected anew from the moving lens at each exposure.
struct Track:Stage {
 enum {TREE,SOIL,STONE,STRAW,DROP,CROWN,SPRAY};
 static constexpr int A=672,B=596;
 static constexpr float pace=118;
 struct Strike{float x,z,r,f;};
 vector<Strike> hits;
 Frame bed{A,B},marks{A,B},mirror,frost,under;
 vector<float> depth;
 float f,time,water,deluge,settle;
 V light=unit(V(-.89f,.66f,.39f));
 Track(int w,int h):Stage(w,h),mirror(w,h){bake();}
 float crater(float x,float z)const{
    float a=x*.976f-z*.216f,b=z*.976f+x*.216f;
    float irregular=.019f*fbm(a*7,b*7,4);
    float pad=(sqrt(sq(a/.852f)+sq((b-.219f)/.697f))-1)*.719f;
    pad+=.137f*bell(.242f,a)*ss(.43f,.76f,b);
    float toe=(sqrt(sq(a/.342f)+sq((b+.783f)/.366f))-1)*.36f;
    for(float side:{-1.f,1.f}){
      float u=side*a-.793f,v=b+.461f;
      float lat=sqrt(sq((u-.517f*v)/.352f)+sq((v+.517f*u)/.428f));
      toe=smoothMin(toe,.341f*(lat-1),.051f);
    }
    float bridge=(sqrt(sq(a/.731f)+sq((b+.315f)/.269f))-1)*.312f;
    return smoothMin(smoothMin(pad,toe,.077f),bridge,.056f)+irregular;
 }
 V sample(const Frame &m,float x,float z)const{return m.sample(x*pace+.5f*A,z*pace+.5f*B);}
 void bake(){
   for(int j=0;j<B;j++)for(int i=0;i<A;i++){
     float x=(i-A*.5f)/pace,z=(j-B*.5f)/pace;
     float d=crater(x,z),n=fbm(x*18,z*18,3);
     Cell c=cell(x*5.3f+n*.082f,z*5.3f+.112f*n);
     float split=ss(.047f,.006f,c.edge)*ss(.66f,.89f,c.id);
     float mound=.033f*bell(.092f,d-.091f);
     float base=-.181f*ss(.035f,-.109f,d)+mound-.013f*split;
     float inner=.036f*bell(.052f,d+.104f);
     float h=base+inner+.0056f*n+.012f*noise(x*3.31f,z*3.15f)+.012f*fbm(x*1.34f,z*1.42f,3);
     bed(i,j)=V(h,d,split);
   }
   hits.push_back({-.18f,.321f,.137f,17});
   RNG g{68821};
   for(int i=0;i<309;i++){
      float f=31+g.span(0,78),r=g.span(.011f,.046f);
      float x=g.s()*2.01f,z=g.s()*1.52f;
      if(i%3==0){x*=.51f;z*=.691f;r*=1.31f;}
      hits.push_back({x,z,r,f});
   }
 }
 void runoff(){
   std::fill(marks.px.begin(),marks.px.end(),V{});
   float volume=0;
   for(auto s:hits){
     float dt=f-s.f;if(dt<0)continue;
     float uptake=ss(0,5,dt);
     if(crater(s.x,s.z)<.07f)volume+=cube(s.r)*(4*PI/3)*uptake;
     float r=s.r*(1.78f+.74f*ss(0,4,dt));
     float wet=sqrt(r*r+.000119f*dt);
     float ripple=dt*.013f;
     float extent=max(wet*1.91f,dt<28?ripple+.116f:0.f);
     int x=int(A/2+s.x*pace),z=int(B/2+s.z*pace);
     int rad=int(extent*pace+1);
     for(int j=max(0,z-rad);j<min(B,z+rad+1);j++)for(int i=max(0,x-rad);i<min(A,x+rad+1);i++){
       float d=hypotf((i-A/2)/pace-s.x,(j-B/2)/pace-s.z);
       float rim=bell(.186f*r,d-r),hole=bell(.698f*r,d);
       V &p=marks(i,j);
       p.x+=s.r*(.327f*rim-.52f*hole)*ss(0,2.1f,dt);
       p.y+=bell(wet*.861f,d)*1.67f;
       if(dt<28){
         float q=(d-ripple)/.038f;
         p.z+=.083f*s.r*ss(26,1,dt)*bell(1.34f,q)*cos(q*2.21f);
       }
     }
   }
   // Spill the local craters into a level pool once the shower reaches the saddle.
   deluge=ss(35,81,f);
   float lo=-.244f,hi=-.027f;
   float stored=volume*6.86f;
   for(int pass=0;pass<12;pass++){
     float mid=(hi+lo)*.5f,sum=0;
     for(int j=144;j<453;j+=3)for(int i=159;i<513;i+=3){
       float h=bed(i,j).x+marks(i,j).x;
       if(bed(i,j).y<.05f)sum+=max(0.f,mid-h);
     }
     if(sum*9/(pace*pace)>stored)hi=mid;else lo=mid;
   }
   water=(lo+hi)*.5f;
 }
 void acacia(){
   clear();
   RNG g{514719};
   auto limb=[&](auto& self,V p,V dir,float length,float r,int n)->void{
     V elbow=p+dir*length*.58f+g.v()*length*.109f;
     V end=p+dir*length+X*(.011f*sin(time*7+.38f*p.x-.21f*p.y));
     V bark=rgb(0x24161e)*g.span(.72f,1.089f);
     bar(-TREE,p,elbow,r,bark,n>2?7:4,r*.76f);
     bar(-TREE,elbow,end,r*.796f,bark,n>2?7:4,r*.49f);
     if(n<=2){
       for(int k=0;k<4;k++){
         V root=mix(elbow,end,g.r());
         bar(-TREE,root,root+V(g.s()*.074f,-g.span(.039f,.118f),g.s()*.096f),.005f,bark,3,.0003f);
       }
     }
     if(n==0){
       for(int k=0;k<6;k++){
         V leaf=end+V(.116f*g.s(),.026f*g.s(),.061f*g.s());
         ell(-TREE,leaf,V(g.span(.011f,.078f),.016f,.037f),rgb(0x251a21),ry(g.s()),5,.28f);
       }
       return;
     }
     for(float side:{-1.f,1.f}){
       V d=unit(dir+V(side*g.span(.34f,1.03f),g.span(-.35f,.315f),g.s()*.594f));
       if(d.y>-.057f)d.y=-.071f;
       self(self,end,d,length*g.span(.578f,.834f),r*.652f,n-1);
     }
   };
   V base(.17f,.51f,-1.61f),fork(.111f,-.526f,-1.524f);
   bar(-TREE,base,fork,.103f,rgb(0x20121d),9,.081f);
   for(int j=0;j<6;j++){
     V d=unit(V((j-2.52f)*.52f,-.933f,g.s()*.47f));
     limb(limb,fork,d,g.span(.57f,.854f),.048f,5);
   }
   raster<false>();
   for(int j=0;j<h;j++)for(int i=0;i<w;i++){
      V d=ray(i,j);
      float k=fbm(d.x*6,d.z*16,3);
      float light=sq((d.x+.113f)*7.9f)+sq((d.z+.549f)*9.8f);
      V sky=mix(rgb(0xf48946),rgb(0x66abcb),ss(.46f,.92f,-d.y+k*.049f));
      sky+=V(.81f,.51f,.184f)*expf(-light*1.28f);
      sky+=V(2.52f,2.32f,1.74f)*ss(.093f,.088f,light);
      mirror(i,j)=sky*(.93f+.097f*k);
   }
   resolve(mirror,[&](Hit a,int x,int y,float z,V c){return a.c;});
 }
 float localSurface(V ground,V mark)const{
   float local=ground.x+min(0.f,mark.x)*.31f-.003f;
   if(control)return local;
   return mix(local,max(local,water),deluge*ss(.051f,-.008f,ground.y));
 }
 void land(){
    clear();
    grid(SOIL,345,303,[&](float u,float v){
      float x=(u-.5f)*5.83f,z=(v-.5f)*5.74f-.337f;
      V terrain=sample(bed,x,z),m=sample(marks,x,z);
      float wet=localSurface(terrain,m);
      float h=terrain.x+m.x;
      float y=max(h,wet+m.z*ss(.002f,.031f,wet-h));
      V p(x,y,z);
      return Vertex{p,terrain,m};
    });
    RNG g{7074};
    for(int k=0;k<1857;k++){
      float x=g.s()*2.36f,z=g.s()*1.663f;
      V h=sample(bed,x,z);
      if(h.y<.027f)continue;
      float r=.004f+.019f*p4(g.r())+.032f*p16(g.r());
      if(k%30==0){
        V root(x,h.x,z);
        float a=g.r()*TAU;
        V tip=root+V(cos(a),0,sin(a))*g.span(.112f,.348f);
        tip.y=sample(bed,tip.x,tip.z).x+.006f;
        tube(STRAW,6,4,[&](float u){return bez(root,mix(root,tip,.43f)+V(.016f,.057f,-.026f),tip,u);},rgb(0xe0af5d),.006f,.001f);
      }else ell(STONE,V(x,h.x-.002f,z),V(r,r*.631f,r*1.14f),mix(rgb(0x653c2c),rgb(0xd8aa74),g.r()),ry(g.r()*3.1f),8,.31f);
    }
 }
 void shower(){
   for(int k=0;k<(int)hits.size();k++){
     Strike s=hits[k];
     V point=V(s.x,sample(bed,s.x,s.z).x,s.z);
     if(!control&&k>0&&point.y<water)point.y=mix(point.y,water,deluge);
     float dt=f-s.f;
     if(dt<0&&dt>-21){
       float y=k?.162f*-dt:.966f*(1-sq(clip(1+dt/17.f)));
       V p=point+V(-y*.061f,y+s.r*.723f,y*.021f);
       ell(DROP,p,V(s.r,s.r*(1.14f+.61f*(k>0)),s.r)*(k?.66f:1.f),V(1),{},k?10:54);
     }else if(dt>=0&&dt<(k?10:22)){
       if(!k&&dt<4){float q=dt/4;ell(DROP,point+Y*(s.r*.44f*(1-q)),V(1+q,.83f*(1-q),1+q)*s.r,V(1),{},36);}
       float life=dt/(k?10.f:22.f);
       RNG g{unsigned(905+k)};
       if(s.r>.044f&&life<.66f){
         grid(CROWN,k?19:88,7,[&](float u,float v){
           float a=u*TAU;
           float teeth=.74f+.12f*sin(8*a)+.29f*sq(cos(9*a+.41f*sin(14*a)));
           float h=s.r*(k?1.21f:1.789f)*sin(PI*life/.66f)*v*teeth;
           float r=s.r*(.81f+life*3.01f+.48f*v*v+.13f*cos(a*13)+.054f*sin(a*19+11*v));
           V p=point+V(cos(a)*r,h,sin(a)*r);
           return Vertex{p,V(1),V(u,v,0)};
         },true);
       }
       for(int j=0;j<(k?11:167);j++){
         float a=g.r()*TAU;
         float h=g.span(1.68f,4.47f)*s.r;
         float z=s.r*(.97f+life*g.span(1.68f,6.63f));
         float height=h*(4*life*(1-life))-s.r*g.r()*.41f;
         V p=point+V(z*cos(a),height,z*sin(a));
         float r=g.span(.021f,.091f)*s.r;
         if(k&&r<.0025f)continue;
         ell(j%3?SPRAY:DROP,p,V(r,r*1.16f,r),rgb(0xa25e32),{},6);
       }
     }
   }
 }
 V shadeGround(Hit h,int x,int y,float z,V background){
   auto[p,n,v,c,m,mat]=h;
   float sh=shade(p,n);
   if(mat==DROP||mat==CROWN){
     V d=reflect(-v,n);
     float edge=1-clip(dot(v,n));
     V dv=cam.axes.inv(n);
     V interior=under.sample(x/float(aa)-dv.x*w*.064f,y/float(aa)+dv.y*w*.064f);
     V reflected=mirror.sample(x/float(aa)+d.x*w*.388f,y/float(aa)+d.y*w*.39f);
     V col=interior*.516f+reflected*(.178f+.48f*p4(edge))+V(.21f,.39f,.43f)*ss(-.08f,.72f,d.y);
     col+=V(1,.92f,.76f)*(2.42f*p32(clip(dot(d,light)))+.42f*p4(edge));
     if(mat==CROWN){
       col=mix(background,col,.51f+.39f*m.y);
       col+=V(.89f,.72f,.61f)*ss(.84f,.993f,m.y)*.68f;
     }
     return col;
   }
   float a=ao(x,y,n,1.f/samples[x+rw*y].w);
   float lit=clip(dot(n,lamp));
   if(mat!=SOIL)return c*(V(.51f,.43f,.46f)+V(.99f,.81f,.63f)*lit*sh)*a;
   float dry=1-clip(m.y*.71f),level=localSurface(c,m);
   float mask=ss(.001f,.009f,level-c.x-m.x)*ss(.025f,-.057f,c.y);
   float dust=noise(p.x*134,p.z*144),grain=fbm(p.x*47,p.z*45,3);
   float sand=fbm(p.x*17,p.z*17,3);
   V dirt=mix(rgb(0xc68756),rgb(0xf4d296),clip(.57f+.17f*sand+.29f*dust+.18f*grain));
   dirt*=1-.62f*c.z+.104f*dust+.092f*grain+.067f*sand-.22f*ss(.021f,-.065f,c.y);
   dirt*=.394f+.606f*dry;
   V col=dirt*(V(.416f,.37f,.37f)+V(.94f,.89f,.77f)*lit*sh)*a;
   col*=.76f+.27f*ss(-.183f,-.053f,c.x);
   if(mask>0){
     float lingering=.0018f*sin(p.z*65+p.x*19+time*47)*ss(93,119,f);
     float rx=(sample(marks,p.x+.011f,p.z).z-sample(marks,p.x-.011f,p.z).z)/.022f+lingering;
     float rz=(sample(marks,p.x,p.z+.011f).z-sample(marks,p.x,p.z-.011f).z)/.022f;
     float xx=x/float(aa)+rx*w*.27f,yy=y/float(aa)+rz*hgt()*.39f;
     V view=mix(mirror.sample(xx,yy),frost.sample(xx*.5f,yy*.5f),ss(.0f,.068f,abs(rx)+abs(rz))*.94f);
     float fresnel=clip(.076f+.91f*(level-c.x-m.x)*7);
     V pool=view*(.31f+.71f*fresnel)+V(.041f,.036f,.031f);
     float meniscus=bell(.0041f,level-c.x-m.x-.009f);
     pool+=V(.82f,.67f,.47f)*meniscus*.37f;
     col=mix(col,pool,mask);
   }
   return col;
 }
 int hgt()const{return h;}
 void draw(int fi)override{
   f=fi;time=fi/143.f;
   float tilt=ss(12,115,f),pull=ss(16,88,f);
   view(V(-.66f+.941f*tilt,3.16f+3.11f*tilt,5.11f-.75f*tilt),V(-.154f+.154f*pull,.338f-.433f*ss(0,23,f),.353f-.37f*pull),2.38f+1.818f*pull,V(-.164f,-.11f,.25f),26,-.173f+.247f*tilt);
   sun(V(-.84f,1,.439f),V(0,0,0),5.81f);
   runoff();acacia();frost=mirror.half();frost.blur(max(1,w/173),2);land();
   raster<true>();raster<false>();
   Frame im(w,h,rgb(0xc79d76));
   resolve(im,[&](Hit h,int x,int y,float z,V b){return shadeGround(h,x,y,z,b);},&depth);
   focusBlur(im,depth,.31f+.294f*pull,1.39f-.42f*pull);
   clear();shower();raster<false>();under=im;
   resolve(im,[&](Hit a,int x,int y,float z,V b){if(z>depth[x/aa+w*(y/aa)])return b;return shadeGround(a,x,y,z,b);});
   finish(im,.092f,.81f,.017f,.669f,1.092f);im.write();
 }
};
