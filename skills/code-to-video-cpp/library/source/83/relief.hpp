#pragma once
// Logarithmic terrain tiles and solar visibility. The row sweep follows the
// variable-spacing height field idea from Night Shift Style Auditions 12.
struct Relief {
 struct Point {float y,occl;V c;};
 struct View {V pos;float cx,cy,f;};
 int nx,nz;float nearz,farz,lateral;
 vector<float> steps,z;vector<Point> cells;
 V light;
 Relief(int w,int h,float zn,float zf,float extent,V sun):nx(w),nz(h),nearz(zn),farz(zf),lateral(extent),steps(h),z(h),cells(w*h),light(unit(sun)){
  for(int k=0;k<nz;k++){z[k]=zn*powf(zf/zn,float(k)/(nz-1));steps[k]=lateral*z[k]/nx;}
 }
 float index(float x,int k)const{return .5f*nx+x/steps[k];}
 Point get(float x,int k)const{
  float u=clip(index(x,k),0.f,nx-1.001f);
  int l=int(u);
  const auto* p=&cells[k*nx+l];
  return {mix(p->y,p[1].y,u-l),mix(p->occl,p[1].occl,u-l),mix(p->c,p[1].c,u-l)};
 }
 template<class F> void build(F terrain){
  for(int j=0;j<nz;j++)for(int i=0;i<nx;i++){
   float y=terrain((i-.5f*nx)*steps[j],z[j]);cells[j*nx+i]={y,y,0};
  }
  for(int j=nz-2;j>=0;j--){
   float dz=(z[j+1]-z[j])/light.z;
   for(int i=0;i<nx;i++){
    Point &p=cells[j*nx+i];float x=(i-.5f*nx)*steps[j];
    float u=clip(index(x+dz*light.x,j+1),0,nx-1.001f);
    const auto* q=&cells[(j+1)*nx+int(u)];
    p.occl=max(p.y,mix(q[0].occl,q[1].occl,frac(u))-dz*light.y);
   }
  }
 }
 V normal(int i,int j,int band)const{
  const auto* p=&cells[j*nx+i];
  float dx=(p[band].y-p[-band].y)/(2*band*steps[j]);
  float dz=(p[nx*band].y-p[-nx*band].y)/(z[j+band]-z[j-band])-dx*(i-.5f*nx)*lateral/nx;
  return unit(V(-dx,1,-dz));
 }
 template<class F>void shade(F shader){
  for(int j=3;j<nz-3;j++)for(int i=3;i<nx-3;i++){
   auto *p=&cells[j*nx+i];
   V n=normal(i,j,1),n2=normal(i,j,3);
   float curvature=(p[-2].y+p[2].y+p[nx].y+p[-nx].y-p[0].y*4)/steps[j];
   p->c=shader(V((i-.5f*nx)*steps[j],p->y,z[j]),n,n2,p->occl-p->y,curvature,steps[j]);
  }
 }
 // Vertical strips traverse near to far. A higher cell adds precisely
 // the pixels of the exposed slope, retaining first-hit depth.
 template<class F> void plot(int w,int h,const View& a,F span)const{
  for(int i=0;i<w;i++){
   float u=(i-a.cx)/a.f;
   int bottom=h-1;float y0=1.e6f;
   Point prev{};float d0=nearz;
   for(int j=3;j<nz-3&&bottom>=0;j++){
    float d=z[j]-a.pos.z;if(d<=0)continue;
    Point here=get(a.pos.x+d*u,j);float y=a.cy-a.f*(here.y-a.pos.y)/d;
    if(y<=bottom&&y<y0){
     float scale=1/(y0-y);
     while(bottom>=0&&bottom>=y){
      float f=clip((bottom-y)*scale);
      float depth=mix(d,d0,f);
      span(i,bottom,depth,mix(here.c,prev.c,f),mix(here.occl,prev.occl,f));
      bottom--;
     }
    }
    prev=here;d0=d;y0=y;
   }
  }
 }
};
