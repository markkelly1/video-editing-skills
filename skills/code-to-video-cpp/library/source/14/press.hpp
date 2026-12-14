#pragma once
#include "press_mechanics.hpp"
namespace press{
struct Print {
 Canvas& s;
 Canvas map;
 V sun=norm(V(-.72f,1,.46f)),right,up;
 float m;
 V center={0,1,-1};
 static constexpr V palette[]={
  {207,167,105},{43,47,55},{68,71,80},{214,24,19},{201,153,89},{247,205,126},{42,36,34},{30,31,39},
  {170,139,97},{96,83,65},{152,126,91},{67,66,68},{130,102,69},{105,86,71},{92,75,58},{253,188,75}
 };
 Print(Canvas& image):s(image),map(std::clamp(2*s.w,960,2304),std::clamp(2*s.w,960,2304),1){
  m=map.W/38.f;right=norm(cross(Y,sun));up=cross(sun,right);
 }
 P shadow(V p)const{
  V d=p-center;
  return {map.W*.5f+dot(right,d)*m,map.H*.5f+dot(up,d)*m,dot(sun,d)+55,{}};
 }
 void quad(V p,V q,V r,V t,V n,int mat,float u,float v,float w,float h,bool cast=true){
  if(cast){map.quad(shadow(p),shadow(q),shadow(r),shadow(t));}
  V mid=(p+q+r+t)*.25f;
  V view=norm(s.eye-mid);
  if(dot(n,view)<-.01f)return;
  V ref=mirror(-view,n);
  float direct=sat(dot(n,sun)),spec=powf(sat(dot(ref,sun)),38.f);
  float val=.28f+.23f*sat(n.y*.7f+.55f)+.8f*direct+spec*1.35f;
  val+=.125f*pulse(ref.y,.24f,.12f);
  auto vert=[&](V p,float x,float y){
   return s.proj(p,{mat*8.f+val,x,y});};
  s.quad(vert(p,u,v),vert(q,u+w,v),vert(r,u+w,v+h),vert(t,u,v+h));
 }
 void box(V o,V x,V y,V z,int mat,float b,bool cast=true){
  V i=norm(x),j=norm(y),k=norm(z);
  float w=len(x),h=len(y),d=len(z);b=min(b,min({w,h,d})*.37f);
  V xx=i*(w-b),yy=j*(h-b),zz=k*(d-b);
  auto f=[&](V c,V x,V y,V n,int shade){
   quad(c-x-y,c+x-y,c+x+y,c-x+y,n,shade,-len(x),-len(y),2*len(x),2*len(y),cast);
  };
  int edge=mat==15?10:mat;
  for(float a:{-1.f,1.f}){
   f(o+x*a,zz,yy,i*a,edge);f(o+y*a,xx,zz,j*a,edge);f(o+z*a,xx,yy,k*a,mat);
   if(b>0)for(float l:{-1.f,1.f}){
    f(o+(x+xx)*(.5f*a)+(y+yy)*(.5f*l),zz,(i*a-j*l)*(.5f*b),norm(i*a+j*l),mat);
    f(o+(x+xx)*(.5f*a)+(z+zz)*(.5f*l),yy,(i*a-k*l)*(.5f*b),norm(i*a+k*l),mat);
    f(o+(y+yy)*(.5f*a)+(z+zz)*(.5f*l),xx,(j*a-k*l)*(.5f*b),norm(j*a+k*l),mat);
    for(float e:{-1.f,1.f}){
     V v=o+xx*a+yy*l+zz*e,A=v+i*(a*b),B=v+j*(l*b),C=v+k*(e*b);
     quad(A,B,C,C,norm(i*a+j*l+k*e),mat,0,0,b,b,cast);
    }
   }
  }
 }
 void type(const Body& obj,float z,int mat,float bevel,bool cast){
  if(obj.r>0){ring(obj,z);return;}
  if(obj.glyph.ch=='I'&&obj.im>0&&obj.glyph.h>2.f){
   V vx=rz(X,obj.a),vy=rz(Y,obj.a);
   for(float k:{-1.f,1.f}){
    auto line=[&](float x,float y,float h,float w){
     Q p=obj.at({x,y*obj.glyph.h});
     box({p.x,p.y,z+.5f*obj.glyph.thick+.004f},vx*w,vy*h,Z*.005f,4,.001f,false);
    };
    line(0,.5f+k*.444f,.009f,.406f);
    line(k*.208f,.5f,.355f*obj.glyph.h,.007f);
   }
  }
  // Only the top sorts are freshly faced. Their oxidised sides
  // turn dark as the smooth brass printing surface catches the light.
  if(obj.im>0 && obj.glyph.h<1.f)mat=15;
  for(auto b:obj.glyph.bars){
   Q p=obj.at(b.p);float a=obj.a+b.angle;
   box({p.x,p.y,z},rz(X*b.w,a),rz(Y*b.h,a),Z*(.5f*obj.glyph.thick),mat,bevel,cast);
  }
 }
 void ring(const Body& obj,float z){
  constexpr int n=128;
  float r=obj.r,h=.5f*obj.glyph.thick;
  V o(obj.p.x,obj.p.y,z);
  auto pt=[&](float a,float w,float inset,float zz){
   V v=r*V((w-inset*.445f)*cosf(a),(w-inset*.206f)*sinf(a),0);
   return o+rz(v,obj.a)+Z*zz;
  };
  // The rolling O has a circular outside and the narrow counter of a Scotch Roman.
  auto band=[&](float w,float e,float a,float W,float E,float A,int mat,float nz,float nn,int start=0,int end=n){
   for(int i=start;i<end;i++){
    float t=i*tau/n,u=(i+1)*tau/n;
    V p=pt(t,w,e,a),q=pt(u,w,e,a),v=pt(u,W,E,A),b=pt(t,W,E,A);
    V N=norm(Z*nz+norm((p+q)*.5f-o-Z*a)*nn);
    quad(p,q,v,b,N,mat,r*t,e+a,r*(u-t),E+A-e-a);
   }
  };
  band(1,0,-h+.067f,1,0,h-.067f,3,0,1);
  band(1,1,-h+.057f,1,1,h-.057f,3,0,-1);
  for(float k:{-1.f,1.f}){
   band(1,0,(h-.067f)*k,.964f,0,k*h,3,k,1);
   band(.964f,0,k*h,1.032f,1,k*h,3,k,0);
   band(1.032f,1,k*h,1,1,(h-.057f)*k,3,k,-1);
   band(.933f,0,(h+.006f)*k,.928f,0,(h+.006f)*k,5,k,0);
   band(1.064f,1,(h+.006f)*k,1.056f,1,(h+.006f)*k,5,k,0);
   for(int i=0;i<2;i++){
    float a=pi*i;
    for(int t:{-1,1}){
     V x=rz(X,obj.a+a),y=rz(Y,obj.a+a);
     float d=t*.106f;
     box(o+x*(.74f*r)+y*d+Z*(h+.007f)*k,x*.097f,y*.023f,Z*.006f,5,.004f,false);
    }
   }
  }
 }
 float occlusion(V p)const{
  P a=shadow(p);
  int x=int(a.x),y=int(a.y);
  if(x<2||y<2||x>=map.W-2||y>=map.H-2)return 1;
  float u=a.x-x,v=a.y-y;
  int i=y*map.W+x;
  float s=0;
  for(int j=-1;j<=1;j++){
   int a0=i+j*map.W;
   float t0=map.d[a0-1],t1=map.d[a0],t2=map.d[a0+1];
   float weight=j==0?1.f:(j>0?v:1-v);
   float bias=a.z+(1.9f/m);
   s+=weight*((1-u)*(t0>bias)+(t1>bias)+u*(t2>bias));
  }
  return 1-.25f*s;
 }
 void develop(){
  vector<V> pixels(s.w*s.h);
  for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
   int idx=y*s.w+x;V color;
   V ray=s.ray((x+.5f)*s.ss,(y+.5f)*s.ss);
   V sky=V(247,215,163)+V(17,25,30)*ray.y;
   for(int j=0;j<s.ss;j++)for(int k=0;k<s.ss;k++){
    int si=(y*s.ss+j)*s.W+x*s.ss+k;
    if(s.d[si]<1e-5f){color+=sky;continue;}
    V p=s.eye+s.ray(x*s.ss+k+.5f,y*s.ss+j+.5f)/s.d[si],shade=s.c[si];
    int mat=std::clamp(int(shade.x/8),0,15);
    float a=shade.x-8*mat;
    V stone=palette[mat];
    float light=occlusion(p);
    float horiz=p.x+.72f*p.y;
    float louver=frac(.103f*horiz+.66f);
    float window=ease(.095f,.144f,louver)*ease(.95f,.89f,louver);
    float mesh=frac(.44f*(p.z-.46f*p.y));
    light*=.29f+.71f*window;
    light*=.76f+.24f*ease(.057f,.14f,mesh);
    float local=shade.y+11.74f*mat,other=shade.z+mat*4.2f;
    float grit=noise(local*77,other*77),age=noise(7*local,7*other),brush=noise(local*24,other*173);
    float abrasion=.78f+.22f*age+.13f*grit;
    if(mat==0||mat==6){
     abrasion=.76f+.19f*noise(.67f*p.x,9*p.z)+.15f*noise(1.3f*p.x,62*p.z)+.13f*grit;
    }
    float pit=ease(.71f,.9f,grit)*ease(.53f,.84f,age);
    stone=stone*abrasion*(.91f+.15f*brush);
    stone=mix(stone,V(240,190,114),pit*.64f);
    V indirect=stone*V(.37f,.398f,.475f)*(.82f+.14f*a);
    V direct=stone*V(1.12f,.94f,.76f)*max(.1f,a-.29f);
    V cr=indirect+light*direct+V(39,23,12)*light*sat(a-1);
    if(mat==15){
     float bounce=.322f+.118f*pulse(p.y,3.1f,.72f);
     cr+=stone*V(1.08f,1.f,.84f)*bounce;
    }
    cr*= .74f+.26f*ease(.0f,.32f,p.y+(mat==0?.40f:0));
    float fog=1-expf(-max(0.f,-p.z-.31f)*.121f);
    float beam=sq(sat(.63f+.27f*cosf(horiz*1.27f)+.16f*cosf(horiz*2.57f)));
    V haze=mix(V(200,151,113),sky,.36f+.59f*beam);
    cr=mix(cr,haze,fog);
    // A high lintel shadows the stacks and the suspended dust
    // behind the chase. Keep the sun on the brass heads and rule.
    float shadow=ease(-3.f,-5.f,p.z)*ease(-8.f,.4f,p.x+.38f*p.y)
                *ease(5.9f,2.83f,p.y-.025f*p.z+.035f*p.x);
    cr*=mix(V(1),V(.45f,.478f,.55f),shadow);
    color+=cr;
   }
   pixels[idx]=color/(s.ss*s.ss);
  }
  auto glow=pixels;
  for(auto& p:glow)p*=.092f*ease(139,248,max({p.x,p.y,p.z}));
  glow=boxBlur(std::move(glow),s.w,s.h,max(2,s.w/90),2);
  for(int j=0;j<s.w*s.h;j++)pixels[j]+=glow[j];
  s.write(pixels,3.f,.195f);
 }
};
void city(Print& shot){
 auto block=[&](V o,V half,int mat,float bevel=0.f,bool cast=false){
  shot.box(o,X*half.x,Y*half.y,Z*half.z,mat,bevel,cast);
 };
 // The chase and its brass rules.
 for(int x=-23;x<25;x+=2)for(int j=-2;j<3;j++){
  float z=j*1.17f;
  block({x+float(j&1),-.154f,z},{.998f,.154f,.584f},0,.009f);
 }
 for(float k:{-1.f,1.f}){
  for(int n=-26;n<=26;n+=2){
   block({float(n),-.134f,k*1.15f},{1,.147f,.042f},6,.008f);
   block({float(n),.009f,k*1.22f},{1,.021f,.023f},5,.005f);
   block({float(n),-.336f,k*2.91f},{1,.401f,.12f},6,.021f);
   block({float(n),.058f,k*2.94f},{1,.031f,.09f},4,.009f);
   block({float(n),-.455f,k*2.80f},{1,.198f,.053f},7,.01f);
   block({float(n),-.235f,k*3.04f},{1,.019f,.017f},4,.004f);
   block({float(n),-.685f,k*2.95f},{1,.042f,.115f},9,.008f);
   for(float u:{-.8f,.8f}){
    block({n+u,-.423f,k*3.03f},{.058f,.058f,.027f},4,.016f);
    block({n+u,-.423f,k*3.061f},{.04f,.009f,.005f},6,.001f);
   }
  }
  for(int j=-180;j<=200;j++){
   float w=j%10==0?.162f:(j%5==0?.111f:.047f);
   block({j*.116f,.003f,k*(1.42f+w)},{.009f,.004f,w},7);
  }
 }
 if(shot.s.control)return;
 Random rng{71202};
 const char letters[]="LENEAXTZFNYAHXH";
 for(int layer=0;layer<4;layer++){
  float baseD=4.75f+6*layer;
  float x=-36;
  while(x<35){
   float w=(2.31f+1.33f*layer)*(.8f+.85f*rng());
   float z=-baseD-rng()*2.12f;
   float h=w*rng.range(1.14f,1.76f);
   float floor=-1.75f;int levels=2+int(rng()*3);
   if((x>-4&&x<12)&&layer==0){levels=1;floor-=1.78f;}
   if(layer==0&&x<-7&&x>-13){h=7.67f;w=6.f;}
   for(int j=0;j<levels;j++){
    char letter=letters[int(rng()*14)];
    if(layer==0&&x<-7&&x>-13&&j==0)letter='A';
    int material=8+int(rng()*7.f);
    Body obj(Glyph(letter,h,w,1.f+layer*.44f),x+w*.5f,floor,0);
    shot.type(obj,z,material,.027f,false);
    floor+=h;
    if(j+1<levels){
     block({x+w*.5f,floor+.09f,z},{w*.56f,.09f,1.1f+.23f*layer},9,.025f);
     block({x+w*.5f,floor+.208f,z},{w*.53f,.035f,.97f+.23f*layer},4,.019f);
     floor+=.243f;
    }
   }
   x+=w+.15f+.46f*rng();
  }
 }
 for(int j=-21;j<=21;j++){
  // The camera finally sees under the top shelf of the type case.
  float x=j*1.21f;
  auto typecase=[&](float left,float y,float z){
   int j=int((left+100)*4.7f);
   char letter=letters[j%14];
   Body b(Glyph(letter,.83f,.73f,.74f),left,y,0);
   shot.type(b,z,12+j%3,.018f,false);
  };
  block({x,-2.12f,1.99f},{.606f,1.42f,.77f},6,.01f);
  for(int i=0;i<5;i++){
   float y=-1.84f-i*1.22f;
   block({x,y,2.94f},{.626f,.079f,.37f},14,.01f);
   block({x-.594f,y+.587f,2.94f},{.057f,.58f,.37f},6,.01f);
   typecase(x,y+.089f,3.04f);
  }
 }
 for(int j=-70;j<70;j++){
  float x=.314f*j;
  float z=-2.38f;
  float y=.05f+.08f*random01(8+j);
  block({x,y,z},{.141f,y,.388f},12+j%3,.008f);
  block({x,y*2+.008f,z},{.087f,.009f,.26f},11,.008f);
 }
}
void render(Canvas& s,float t){
 float f=t*143,sim=1.114f*f;
 World w=sample(sim);
 Body& o=w.bodies[1];
 float opening=ease(0,48,f),follow=ease(31,109,f);
 float center=mix(o.p.x+.36f,o.p.x+2.01f,opening);
 center=mix(center,3.63f-.82f*ease(112,143,f),follow);
 // Settle the Y into frame with the first impact, then follow the
 // O another half-step left as it rolls backwards near the cut.
 float impacts=pulse(f,49,12);
 center+=.35f*impacts-.45f*ease(130,146,f);
 float shake=sin(2*f)*pulse(f,48.1f,4);
 V at(center,1.62f-.54f*follow+.094f*shake,.08f);
 float faces=opening*ease(99,55,f);
 V view=norm(V(.73f-1.25f*opening+.41f*follow+.205f*faces,.021f+.211f*opening+.22f*follow-.062f*faces,1));
 float distance=6.1f+2.2f*opening+3.98f*follow+4.24f*ease(99,143,f)+.51f*impacts;
 s.look(at+view*distance,at,38,-.056f+.076f*opening-.046f*follow+.024f*shake);
 Print shot(s);
 city(shot);
 for(size_t i=1;i<w.bodies.size();i++){
  const auto& obj=w.bodies[i];shot.type(obj,0,obj.mat,.021f,true);
 }
 shot.develop();
}
}
