#pragma once
// Keep two true intersections with a closed surface. Screen clipping is
// against its own small projected rectangle, before any opaque depth test.
// Positive, separate, watertight shells get their own entry and exit.
namespace solid{
struct Sample{
 float enter=0,leave=1e4f;
 V front,back;
};
template<class Item>struct Patch{
 int x0,y0,w,h;
 vector<Item> data;
 Patch():x0(0),y0(0),w(0),h(0){}
 void init(int x,int y,int endx,int endy){
   x0=x;y0=y;w=max(0,endx-x);h=max(0,endy-y);
   data.resize(w*h);
 }
 Item* at(int x,int y){
   x-=x0;y-=y0;
   return unsigned(x)<unsigned(w)&&unsigned(y)<unsigned(h)?&data[x+w*y]:nullptr;
 }
 const Item* at(int x,int y)const{
   x-=x0;y-=y0;
   return unsigned(x)<unsigned(w)&&unsigned(y)<unsigned(h)?&data[x+w*y]:nullptr;
 }
};
struct Shell:Patch<Sample>{
 void raster(V a,V b,V c,V na,V nb,V nc){
   int x1=max(x0,int(ceilf(min({a.x,b.x,c.x})))),x2=min(x0+w-1,int(floorf(max({a.x,b.x,c.x}))));
   int y1=max(y0,int(ceilf(min({a.y,b.y,c.y})))),y2=min(y0+h-1,int(floorf(max({a.y,b.y,c.y}))));
   if(x1>x2||y1>y2)return;
   V p=b-a,q=c-a;
   float area=p.x*q.y-q.x*p.y;
   if(abs(area)<1e-9f)return;
   float ux=q.y/area,uy=-q.x/area,vx=-p.y/area,vy=p.x/area;
   V n=na*a.z,l=nb*b.z-n,k=nc*c.z-n;
   for(int y=y1;y<=y2;y++){
      auto* row=at(x1,y);
      float u=ux*(x1-a.x)+uy*(y-a.y),v=vx*(x1-a.x)+vy*(y-a.y);
      for(int x=x1;x<=x2;x++,u+=ux,v+=vx,row++){
       if(min(min(u,v),1-u-v)<-1e-5f)continue;
       float d=a.z+p.z*u+q.z*v;
       if(d>row->enter){row->enter=d;row->front=n+l*u+k*v;}
       if(d<row->leave){row->leave=d;row->back=n+l*u+k*v;}
      }
   }
 }
 Shell(const Shape&s,const Camera&cam,int width,int height){
   V base{.5f*(width-1),.5f*(height-1)};
   float focal=cam.focal(width);
   auto project=[&](V p){
     V q=cam.b.inv(p);float d=1/max(.01f,q.z);
     return base+V(q.x*focal*d,-q.y*focal*d,d);
   };
   int x0=width,x1=0,y0=height,y1=0;
   for(auto& t:s.tris)for(V p:{t.p,t.q,t.r}){
     V q=project(p);x0=min(x0,int(q.x)-1);x1=max(x1,int(q.x)+2);y0=min(y0,int(q.y)-1);y1=max(y1,int(q.y)+2);
   }
   init(max(0,x0),max(0,y0),min(width,x1),min(height,y1));
   if(!w||!h)return;
   for(auto& t:s.tris){
      raster(project(t.p),project(t.q),project(t.r),t.n,t.smooth?t.l:t.n,t.smooth?t.k:t.n);
   }
   for(auto& hit:data){
    if(hit.enter>hit.leave){
      hit.enter=1.f/hit.enter;hit.leave=1.f/hit.leave;
      hit.front=unit(hit.front);hit.back=unit(hit.back);
    }else hit.leave=hit.enter=0;
   }
 }
};
struct Cuts{
 struct Span{float a,b;};
 Span p[4];int size=0;V front{},back{};
 void carve(const Sample&s){
  if(!(s.leave>s.enter))return;
  float a=s.enter,b=s.leave;
  if(!size||a<p[0].a)front=s.front;
  if(!size||b>p[size-1].b)back=s.back;
  int i=0;while(i<size&&p[i].b<a)++i;
  int j=i;while(j<size&&p[j].a<=b){a=min(a,p[j].a);b=max(b,p[j].b);++j;}
  if(j==i){
    if(size==4){if(i==4){p[3].b=b;return;}size--;}
    for(int k=size;k>i;k--)p[k]=p[k-1];
    size++;
  }else{
    for(int k=j;k<size;k++)p[k-j+i+1]=p[k];
    size+=1-(j-i);
  }
  p[i]={a,b};
 }
 float between(float front,float back)const{
   float d=0;
   for(int i=0;i<size;i++)d+=max(0.f,min(p[i].b,back)-max(p[i].a,front));
   return d;
 }
};
struct Negative:Patch<Cuts>{
 Camera cam;int width,height;
 Negative(const Camera&c,int w,int h,V middle,V half):cam(c),width(w),height(h){
   int l=w,t=h,r=0,b=0;
   for(int x:{-1,1})for(int y:{-1,1})for(int z:{-1,1}){
     V q=c.screen(middle+half*V(x,y,z),w,h);
     l=min(l,int(q.x)-2);t=min(t,int(q.y)-2);r=max(r,int(q.x)+3);b=max(b,int(q.y)+3);
   }
   if(!control)init(max(0,l),max(0,t),min(r,w),min(b,h));
 }
 void remove(Shape&s){
   if(!control){
    Shell pass(s,cam,width,height);
    int x0=max(this->x0,pass.x0),y0=max(this->y0,pass.y0);
    int endx=min(this->x0+w,pass.x0+pass.w),endy=min(this->y0+h,pass.y0+pass.h);
    for(int y=y0;y<endy;y++)for(int x=x0;x<endx;x++)at(x,y)->carve(*pass.at(x,y));
   }
   s.tris.clear();
 }
};
V absorption(V k,float width){return {expf(-k.x*width),expf(-k.y*width),expf(-k.z*width)};}
}
