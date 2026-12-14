#pragma once
#include "base.hpp"
// A forest drawn directly from the petioles. The canopy shadow map is an
// envelope of branch endpoints in sun space, independent of the moving lens.
struct Silver:Study{
 struct Stand{V base,crown;float h,r,phase,wake,size;bool fir;unsigned key;};
 vector<Stand> wood;
 int w,h;
 Frame plate;
 vector<float> depth,shade;
 M view,light;
 V eye,lamp=unit(V(-.841f,.88f,-.48f));
 float lens,t,front;
 static constexpr int N=720;
 Silver(int W,int H):Study(W,H),w(2*W),h(2*H),plate(w,h),depth(w*h),shade(N*N,-1000){plant();}
 V cast(V p)const{
   V d=light.inv(p+Z*7);
   return {N*.5f+N*d.x/54,N*.5f+N*d.y/54,d.z};
 }
 float sun(V p)const{
   V d=cast(p);
   if(min(d.x,d.y)<1||max(d.x,d.y)>N-2)return 1;
   int x=d.x,y=d.y;
   auto at=[&](int i,int j){return ss(d.z+.94f,d.z-.044f,shade[i+N*j]);};
   return mix(mix(at(x,y),at(x+1,y),frac(d.x)),mix(at(x,y+1),at(x+1,y+1),frac(d.x)),frac(d.y));
 }
 float hill(float x,float z)const{
    float n=fbm(.212f*x,.172f*z,4);
    float ridge=.68f*sin(.342f*x+.188f*z)+.63f*cos(.316f*z-.142f*x)+.45f*n;
    float bank=ss(3,16,abs(x))*(1.32f+.55f*sin(x*.25f));
    float island=.93f*expf(-sq(x/3)-sq((z+5.31f)/2.81f));
    return ridge+bank+island+.049f*max(0.f,-z-1);
 }
 void plant(){
   light=basis(lamp);
   RNG g{17889};
   for(int j=-54;j<12;j++)for(int i=-48;i<=48;i++){
     float x=(i+.46f*g.s())*.621f,z=(j+g.s()*.473f)*.62f;
     if(abs(x)>.816f*(11-z)+2.1f)continue;
     float y=hill(x,z);
     float a=(x+.38f)*.356f,b=(z+5.54f)*.312f;
     float island=a*a+b*b+.31f*noise(x*.73f,z*.77f);
     bool fir=island<1||noise(x*.41f,z*.39f)>.757f&&abs(x)>8;
     if(fir&&g.r()<.18f)continue;
     float h=g.span(1.77f,2.86f)*(fir?g.span(1.3f,2.12f):1.f);
     float r=g.span(.446f,.838f)*(fir?1.03f:1.f);
     float twist=g.s();
     V base(x,y,z),c=base+V(twist*.247f,h,g.s()*.151f);
     float wake=.303f*z+1.15f*sin(.317f*z)+.62f*noise(x*.64f,z*.41f);
     float detour=ss(-4.31f,1.27f,x)*ss(14,2.1f,x)*expf(-sq((z+5.64f)/3.61f));
     wake+=5.43f*detour-.91f*bell(2.21f,abs(z+5.68f)-4.28f)*ss(-6,0,x);
     float size=mix(1.f,2.9f,ss(-7,-31,z));
     wood.push_back({base,c,h,r,twist,wake,size,fir,unsigned(wood.size()+3721)*1387});
     for(int side=0;side<3;side++){
       V p=cast(mix(c,base,side*.25f));
       float radius=(fir?(.32f+.28f*side):.84f)*r*N/54;
       for(int y=max(0,int(p.y-radius));y<min(N,int(p.y+radius+1));y++)
        for(int x=max(0,int(p.x-radius));x<min(N,int(p.x+radius+1));x++){
          float d2=sq(x-p.x)+sq(y-p.y);
          if(d2<radius*radius)shade[x+N*y]=max(shade[x+N*y],p.z+sqrt(radius*radius-d2)*54/N-.309f);
        }
     }
   }
 }
 V project(V world)const{
   V q=view.inv(world-eye);float z=-q.z;
   return V(w*.5f+q.x*lens/z,h*.5f-q.y*lens/z,z);
 }
 // Immediate perspective projection avoids keeping millions of moving
 // triangles in memory. Depth and facet colour share a 2x2 sample grid.
 void triangle(V a,V b,V c,V C){
    if(min({a.z,b.z,c.z})<.2f)return;
    int x0=max(0,int(ceilf(min({a.x,b.x,c.x})))),x1=min(w-1,int(max({a.x,b.x,c.x})));
    int y0=max(0,int(ceilf(min({a.y,b.y,c.y})))),y1=min(h-1,int(max({a.y,b.y,c.y})));
    if(x0>x1||y0>y1)return;
    if(a.y>b.y)std::swap(a,b);
    if(a.y>c.y)std::swap(a,c);
    if(b.y>c.y)std::swap(b,c);
    V u=b-a,v=c-a;
    float d=u.x*v.y-u.y*v.x;
    if(abs(d)<.001f)return;
    float inv=1/d,dzdx=(v.y*u.z-u.y*v.z)*inv,dzdy=(u.x*v.z-v.x*u.z)*inv;
    float slope=v.x/v.y,first=u.x/max(.00001f,u.y),last=(c.x-b.x)/max(.00001f,c.y-b.y);
    for(int j=y0;j<=y1;j++){
      float x=a.x+(j-a.y)*slope;
      float end=j<b.y?a.x+(j-a.y)*first:b.x+(j-b.y)*last;
      int left=max(x0,int(ceilf(min(x,end)-.0001f))),right=min(x1,int(floorf(max(x,end)+.0001f)));
      float offset=a.z+(j-a.y)*dzdy;
      int idx=j*w+left;
      for(int i=left;i<=right;i++,idx++){
        float z=offset+(i-a.x)*dzdx;
        if(z<depth[idx]){plate.px[idx]=C;depth[idx]=z;}
      }
    }
 }
 void twig(V a,V b,float r,float end,V col){
    V side=unit(cross(b-a,view.z));
    V p=project(a-side*r),q=project(a+side*r),e=project(b-side*end),f=project(b+side*end);
    triangle(p,q,e,col);triangle(q,f,e,col*.89f);
 }
 float rush(const Stand &s)const{
   float age=front-s.base.x-s.wake;
   return ss(-1.093f,1.361f,age)*ss(12.64f,6.89f,age);
 }
 V mist(V c,float d)const{
   float haze=ss(9,48,d);
   return mix(c,V(.49f,.661f,.727f),.873f*haze);
 }
 void aspen(const Stand &s,float d){
   RNG g{s.key};
   float gust=rush(s);
   float flutter=sin(t*37+4*s.phase+s.base.x*.721f);
   V sway=V(.081f*flutter+.289f*gust,0,-.11f*gust);
   V crown=s.crown+sway;
   V ivory=mist(rgb(0xbdada0)*.63f,d);
   if(s.crown.z>-11)twig(s.base,crown,.045f,.013f,ivory);
   float lod=length(s.crown-V(0,8,10.5f));
   float leafScale=s.size*mix(1.f,1.43f,ss(13,31,lod));
   int cnt=lod>35?4:(lod>22?6:(lod>15?9:13));
   V green=mix(rgb(0x125449),rgb(0x73943d),.5f+.46f*s.phase);
   if(s.phase>.79f)green=rgb(0xb78932);
   for(int i=0;i<cnt;i++){
     RNG g{s.key+unsigned(i)*324253u};
     float a=TAU*g.r();
     float h=g.span(.524f,.996f),r=s.r*(1.48f-h)*g.span(.5f,1.08f);
     V base=mix(s.base,crown,h);
     V branch=base+V(cos(a)*r,g.span(.097f,.482f),sin(a)*r);
     V seed=project(branch);
     if(seed.x<-146||seed.x>w+146||seed.y<-146||seed.y>this->h+146)continue;
     float sunlit=sun(branch);
     float fill=.27f+.57f*ss(.45f,.96f,h);
     float shine=ss(.4f,1.07f,h)*(.33f+.67f*sunlit);
     if(lod<17)twig(base,branch,.016f,.005f,ivory*fill);
     float phase=19*s.phase+5*a+t*38;
     float bend=gust*(.94f+.139f*sin(phase));
     int count=cnt;
     for(int j=0;j<count;j++){
       float theta=TAU*g.r();
       float lean=.06f+.217f*g.s();
       float flicker=sin(phase+13*g.s());
       V q=V(cos(theta),g.span(-.61f,1.31f),sin(theta));
       V root=branch+q*(g.span(.015f,.244f)*leafScale);
       V petiole=unit(V(.53f*q.x+.22f*bend,.67f+lean+.21f*q.y,.52f*q.z));
       V azimuth=unit(V(.116f+q.x*.711f,.71f,.86f+q.z*.55f));
       V normal=unit(azimuth-petiole*dot(petiole,azimuth));
       float torsion=(control?0:bend*(2.891f+.36f*flicker))+.128f*flicker+.294f*g.s();
       normal=unit(normal*cos(torsion)+cross(petiole,normal)*sin(torsion));
       V side=unit(cross(normal,petiole));
       float len=g.span(.083f,.189f)*leafScale*(.79f+.352f*s.r);
       float width=len*(.663f+.098f*g.s());
       V center=root+petiole*len;
       V eyeTo=unit(eye-center);
       float adv=dot(normal,eyeTo);
       float pale=ss(.119f,-.119f,adv);
       // Preserve occupancy of both leaf surfaces as clusters go subpixel.
       float occupancy=control?.016f:ss(.32f,.84f,bend)*.893f;
       pale=mix(pale,occupancy,ss(17,34,d));
       float lit=clip(dot(normal,lamp));
       float bounce=clip(dot(-normal,lamp));
       V aCol=green*(fill*(.53f+.52f*sunlit)+.28f*lit);
       V bCol=V(.782f,.894f,.935f)*(.44f*fill+.34f*shine+.159f*bounce+.214f)
             +V(.255f,.191f,.103f)*shine*clip(-q.x+.24f);
       aCol+=V(.16f,.12f,.023f)*shine*clip(-q.x+.25f);
       V color=mist(mix(aCol,bCol,pale)*g.span(.841f,1.123f),d);
       V left=project(center-side*width);
       V right=project(center+side*width);
       V bottom=project(root);
       V tip=project(center+petiole*len*(.82f+.33f*g.r())-normal*(.15f*len));
       V vein=project(center+normal*(len*.158f));
       if(lod<15) {
         V seat=center-.75f*len*petiole;
         V l=project(seat-.81f*side*width),r=project(seat+.81f*side*width);
         triangle(bottom,l,vein,color*.773f);triangle(l,left,vein,color*.871f);
         triangle(bottom,vein,r,color*.941f);triangle(vein,right,r,color*.991f);
       }else{triangle(bottom,left,vein,color*.891f);triangle(bottom,vein,right,color*.984f);}
       triangle(tip,left,vein,color*.987f);triangle(tip,vein,right,color*1.093f);
       if(lod<12&&j%2==0)twig(branch,root,.006f,.003f,ivory*fill);
     }
   }
 }
 void pine(const Stand &s,float d){
   RNG g{s.key};
   V top=s.crown+X*(.106f*rush(s)+.031f*sin(s.phase+t*18));
   twig(s.base,top,.061f,.008f,mist(rgb(0x28191b),d));
   V base=mix(rgb(0x051a28),rgb(0x174343),g.r());
   for(int j=0;j<19;j++){
     float u=.167f+.831f*j/18;
     V at=mix(s.base,top,u);
     float r=s.r*powf(1-u,.697f)*1.28f;
     for(int k=0;k<14;k++){
       float a=TAU*(k/14.f+.012f*g.s())+j*5;
       V dir=V(cos(a),0,sin(a)),side=cross(dir,Y);
       V tip=at+dir*(r*g.span(.68f,1.24f))-Y*(r*g.span(.24f,.56f));
       float br=clip(dot(dir,lamp));
       V c=mist(base*(.64f+.47f*u+.94f*br)*g.span(.81f,1.21f),d);
       V p=project(at+Y*.114f),q=project(tip);
       V lower=project(mix(at,tip,.61f)-Y*.117f);
       triangle(p,q,lower,c);
       for(float sign:{-1.f,1.f}){
         V branch=mix(at,tip,.712f)+side*(.291f*r*sign);
         V l=project(branch);triangle(p,q,l,c*1.17f);
         triangle(p,l,lower,c*.79f);
         if(s.crown.z>-16){
           V z=project(branch+Y*.119f+dir*.091f);
           triangle(l,z,q,c*1.24f);
         }
       }
     }
   }
 }
 void horizon(){
   
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
      V ray=view*V((x-w*.5f)/lens,(h*.5f-y)/lens,-1.f);
      float k=ss(.157f,.027f,ray.y);
      V c=mix(rgb(0x7793bc),rgb(0xffdda0),k);
      c+=V(.62f,.36f,.159f)*expf(-sq((ray.x+.44f)*3.61f)-sq((ray.y-.071f)*12));
      plate(x,y)=c;
   }
   // Receding rock faces, broken snow on the shoulders and distant tree lines.
   for(int k=0;k<4;k++){
      
      for(int x=0;x<w;x++){
        
        V d=view*V((x-w*.5f)/lens,h*.5f/lens,-1);
        float s=d.x/(-d.z);
        float n=fbm(s*7+7*k,k*16.61f,7,.598f);
        float height=.069f-.034f*k+.053f*n+.017f*sin(s*12-k*3);
        int yy=int(h*.5f-(height+view.z.y-(x-w*.5f)/lens*view.x.y)*lens/view.y.y);
        for(int y=max(0,yy);y<h;y++){
          float v=(y-yy)/float(h);
          float fade=ss(.0f,.141f,v);
          V c=mix(rgb(0x8098b4),rgb(0x184a5b),k/3.f);
          if(v<.192f){
           float alt=(h*.5f-y)/lens*view.y.y-view.z.y+(x-w*.5f)/lens*view.x.y;
           float jag=fbm(s*39-alt*24,alt*17+2.1f*k,4);
           float flake=fbm(s*77+alt*43+jag,alt*37,3);
           c*=.88f+.219f*jag+.13f*flake;
           float snow=ss(.008f,.094f,alt+.054f*jag+.031f*flake);
           if(k<2)c=mix(c,mix(rgb(0xffedd5),rgb(0xd7f0ff),clip(.68f-.61f*jag)),snow*.934f);
          }
          plate(x,y)=mix(c,rgb(0x98b7b7),.41f*fade)+V(.151f,.091f,.027f)*ss(.12f,-.48f,s)*(.68f+.32f*fade);
        }
      }
   }
   std::fill(depth.begin(),depth.end(),1000.f);
   for(int i=0;i<144;i++)for(int j=0;j<94;j++){
     auto corner=[&](int u,int v){
       float x=(u-72)*.44f,z=7-v*.44f;
       return project(V(x,hill(x,z)+.73f,z));
     };
     V a=corner(i,j),b=corner(i+1,j),c=corner(i,j+1),d=corner(i+1,j+1);
     V tint=mist(rgb(0x143431),a.z);
     triangle(a,b,c,tint);triangle(c,b,d,tint);
   }
 }
 void draw(int fi)override{
    t=fi/143.f;
    eye=V(-2.064f+4.31f*t,7.611f+.871f*sin(PI*t),11.49f-1.72f*t);
    view=basis(eye-V(-1.36f+3.46f*t,5.026f-2.56f*sin(PI*t),-5.36f))*rz(-.022f+.049f*t);
    lens=w/.979f;
    front=-21.21f+41.83f*t;
    horizon();
    for(auto it=wood.rbegin();it!=wood.rend();++it){
      const Stand &s=*it;
      V q=project(s.crown);
      float r=(1.912f+.51f*s.size)*lens/max(.1f,q.z-.89f);
      if(q.x<-r||q.x>w+r||q.y<-r*2.9f||q.y>h+r||q.z<1.41f)continue;
      if(s.fir)pine(s,q.z);else aspen(s,q.z);
    }
    Frame im=plate.half();
    finish(im,.086f,.534f,.016f,.718f,1.04f);im.write();
 }
};
