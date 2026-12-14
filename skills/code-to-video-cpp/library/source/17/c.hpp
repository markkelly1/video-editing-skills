#pragma once
#include "exterior.hpp"
namespace vespers {
struct Pane{
 int w,h;
 float pixel;
 V centre;
 vector<float> heights;
 Pane(int w,int h,float width,V centre):w(w),h(h),pixel(width/w),centre(centre),heights(w*h){}
 V point(int x,int y)const{return centre+V(x+.5f-w*.5f,h*.5f-.5f-y,0)*pixel;}
 float get(float x,float y)const{
  x=clamp(x,0.f,w-1.001f);y=clamp(y,0.f,h-1.001f);int i=int(x),j=int(y);x-=i;y-=j;
  auto p=&heights[i+j*w];return mix(mix(p[0],p[1],x),mix(p[w],p[w+1],x),y);
 }
 // A droplet is a volume bounded by a deformed spherical cap and
 // the pane. Smoothly union the height fields at a water bridge.
 void cap(V p,float r,float sx=1,float sy=1,float tension=0,float slant=0,float impulse=0,float angle=0){
  if(r<.00025f)return;
  int i=int((p.x-centre.x)/pixel+w*.5f),j=int((centre.y-p.y)/pixel+h*.5f);
  int dx=int(r*(sx+.38f+abs(slant))/pixel)+3,dy=int(r*(sy+.38f)/pixel)+3;
  float K=1.227f,low=sqrtf(K*K-1);
  for(int y=max(0,j-dy);y<min(h,j+dy);y++){
   float v=(point(0,y).y-p.y)/(r*sy),shape=sx*(1-tension*v+.017f*sinf(4*v+angle));
   for(int x=max(0,i-dx);x<min(w,i+dx);x++){
    float u=((point(x,y).x-p.x)/r-slant*v)/max(shape,.025f);
    float d2=u*u+v*v;if(d2>=1)continue;
    float height=(sqrtf(K*K-d2)-low)*r;
    if(impulse>.00001f){
     float dist=sqrtf(sq(u+.21f)+sq(v-.96f));
     height*=1+impulse*(1.f-.31f*dist)*sinf(10*dist+angle);
    }
    float& old=heights[y*w+x];
    float k=min(r*.178f,old*.72f);if(k<.00001f){old=max(old,height);continue;}
    float a=sat(1-abs(old-height)/k);old=max(old,height)+.25f*k*sq(a);
   }
  }
 }
 void rain(float t){
  for(int i=1;i<=1456;i++){
   U id=i*19069U;
   float base=.006f+.039f*sq(sq(rn(id+3)))+(i%29==0?.064f:0);
   float x=5.64f*(rn(id)-.5f);float y=4.38f*(rn(id+1)-.5f);
   float slide=rn(id+14)>.93f?t*(2.32f*rn(id+2)+1.69f):.16f*t*sq(rn(id+2));
   y-=slide;
   if(abs(x)<.800f&&abs(y)<1.533f){
    if(abs(x)<.723f&&abs(y)<.67f)continue;
    if(y>.53f&&abs(x+.19f)<.489f)continue;
    base*=.57f;
   }
   cap(V(x+.09f*slide,y,0),base,.89f+.11f*rn(id+8),1+.53f*rn(id+9),.118f,-.053f);
  }
  float gather=step(.213f,.392f,t),fall=step(.612f,.949f,t),a=sat((t-.254f)*12);
  float bounce=a*expf(-max(0.f,t-.308f)*15.5f),phase=(t-.259f)*61.f;
  float stretch=bounce*.158f*sinf(phase);
  V body(.179f-.117f*gather+.21f*fall,-.238f+.173f*gather-2.42f*fall,0);
  V incoming(-.327f+.268f*step(.01f,.332f,t),.883f-.604f*step(.028f,.402f,t),0);
  incoming=mix(incoming,body,step(.213f,.390f,t));
  float r=.371f*(1-step(.244f,.383f,t));
  float R=cbrtf(.509f*.509f*.509f+.371f*.371f*.371f-r*r*r);
  // A hanging drop creeps under its pinned upper contact before sliding.
  float creep=step(.502f,.621f,t)*(1-step(.621f,.722f,t));
  body.y-=.034f*creep;
  float pull=step(.614f,.749f,t);
  if(t<.417f){
   // Signed extensions of both caps let a liquid bridge grow outside
   // their previous footprints. Preserve the combined nominal volume.
   float bridge=.002f+.186f*step(.167f,.26f,t)*(1-step(.321f,.381f,t));
   auto capHeight=[](V p,float size,float sx,float sy,float taper,float lean,float wave,float phase){
    float v=p.y/(size*sy),u=(p.x/size-lean*v)/max(.025f,sx*(1-taper*v+.017f*sinf(4*v+phase)));
    float d=u*u+v*v;if(d>2.2f)return -1.f;
    float k=1.227f;
    // Continue the signed extension tangentially past the dry contact.
    float root=sqrtf(k*k-min(d,1.36f));
    float h=size*(root-sqrtf(k*k-1)-.5f*max(0.f,d-1.36f)/root);
    if(wave>.00001f){
     float dist=sqrtf(sq(u+.21f)+sq(v-.96f));
     h*=1+wave*(1-.31f*dist)*sinf(10*dist+phase);
    }
    return h;
   };
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
    V q=point(x,y);
    if(abs(q.x)>.971f||abs(q.y) >1.56f)continue;
    float f=capHeight(q-body,R,1+stretch,1.01f-stretch,.116f,-.068f,.086f*bounce,-phase);
    float g=r<.001f?-1:capHeight(q-incoming,r,.937f,1.09f,.12f,-.109f,0,0);
    // Integrate the join over a range of bridge widths. This leaves
    // a lens in the saddle but makes both shoulders C2 continuous.
    constexpr float feather=.48f;
    float u=1-abs(f-g)/bridge,v=max(0.f,u+feather);
    float join=u>feather?sq(u)+sq(feather)/3.f:v*v*v/(6*feather);
    heights[x+y*w]=max(heights[x+y*w],max(f,g)+.25f*bridge*join);
   }
  }else cap(body,R,1+stretch-.14f*pull-.045f*creep,1.01f-stretch+.344f*pull+.054f*creep,.116f+.122f*pull+.032f*creep,-.068f,.086f*bounce,-phase);
  if(t>.618f){
   for(int i=0;i<80;i++){
    float s=i/80.f;if(s>fall)break;
    float w=.035f+.105f*expf((s-fall)*12.f)+.021f*sinf(39*s);
    cap(V(.061f+.212f*s,-.066f-2.38f*s,0),w,.60f,1.84f,.04f,-.122f);
   }
  }
 }
};
void frame(int W,int H,int f){
 float t=f/143.f;
 float rack=step(.696f,.877f,t);
 View world(W,H,t,rack);
 int k=2,w=W*k,h=H*k;
 float push=step(.021f,.55f,t);
 float width=3.841f-1.227f*push+1.375f*step(.653f,.957f,t);
 V centre(-.024f+.112f*push,.266f-.324f*push-.466f*step(.646f,.834f,t),0);
 // Refracted rays can leave the visible pane before striking the
 // surface. Overscan the height field to keep the normals at the cut.
 int margin=(w+24)/25;
 Pane pane(w+2*margin,h+2*margin,width*(w+2*margin)/w,centre);pane.rain(t);
 Img raw(w,h),back(W,H);
 float dist=width/.613f;
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int j=y*w+x;
  int out=(y/2)*W+x/2;
  V ray=unit(V((x+.5f-w*.5f)*pane.pixel,(h*.5f-y-.5f)*pane.pixel,-dist));
  if(!(x&1)&&!(y&1))back.c[out]=world.see(ray,false);
  V far=back.c[out];int px=x+margin,py=y+margin;
  float height=pane.heights[px+py*pane.w];
  if(height<.000002f){raw.c[j]=far;continue;}
  V glass=refract(ray,Z,1/1.333f);
  float a=px,b=py;
  for(int i=0;i<3;i++){
   float step=height/(-glass.z*pane.pixel);
   a=px+glass.x*step;b=py-glass.y*step;
   height=pane.get(a,b);
  }
  float dx=(pane.get(a+1,b)-pane.get(a-1,b))/(2*pane.pixel);
  float dy=(pane.get(a,b-1)-pane.get(a,b+1))/(2*pane.pixel);
  V N=unit(V(dx,dy,1));
  V d=refract(glass,N,1.333f);
  V reflectDir=reflect(glass,N);
  float ct=sat(-dot(glass,N));
  float e=1-1.333f*1.333f*(1-ct*ct);
  float shine=1;
  if(e>0){
   float co=sqrtf(e);
   shine=.5f*(sq((1.333f*ct-co)/(1.333f*ct+co))+sq((ct-1.333f*co)/(ct+1.333f*co)));
  }
  V reflection=V(.012f,.026f,.058f)+V(.018f,.066f,.144f)*max(.0f,reflectDir.y);
  float window=step(.19f,.04f,abs(reflectDir.x+.64f))*step(.64f,.27f,abs(reflectDir.y+.39f));
  reflection+=V(.95f,.785f,.461f)*(18.f*step(.987f,.997f,dot(reflectDir,unit(V(.43f,-.866f,.057f)))));
  reflection+=V(.56f,.767f,1)*(.95f*window);
  V col;
  if(control)col=far;
  else if(len2(d)<.1f)col=reflection*.142f+world.see(-reflectDir,true)*.272f;
  else{
   float edge=1-powf(abs(dot(d,N)),.44f);
   V through=world.see(d,true);
   V shift=(d-glass)*.009f;
   through.x=world.see(d-shift,true).x;through.z=world.see(d+shift,true).z;
   col=through*(1-.43f*edge)*V(.98f,1.f,1.06f);
  }
  col=mix(col,reflection,min(shine,.947f));
  float contact=step(.013f,0,height);
  col+=V(.047f,.066f,.08f)*contact*sat(.248f+dx+.31f*dy);
  raw.c[j]=lo(col,7.5f);
 }
 Img shot=raw.half();
 if(rack>.002f){
  Img veil=shot;
  int q=max(1,int(rack*W*.021f));
  if(q>4){veil=shot.half().half();q=max(1,q/4);}
  veil.blur(q);
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   V p=veil.get(float(x)*veil.w/W,float(y)*veil.h/H);
   shot(x,y)=mix(mix(shot(x,y),p,step(0,.22f,rack)),back(x,y),step(.03f,.838f,rack));
  }
 }
 shot.bloom(.275f,.514f,V(1,.811f,.707f));shot.print(f,1.01f,1.68f,.229f,V(1,1,2));
}
} // namespace
