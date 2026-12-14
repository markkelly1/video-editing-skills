// Open-air macro stage. View coordinates +X right, +Y up. Linear (gamma 2) light units.
#pragma once
#include "scene.hpp"
using std::pow;
const V X(1,0,0),Y(0,1,0),Z(0,0,1);
inline V col(unsigned c){V a=rgb(c);return a*a;}
inline V rot(V p,V n,float a){return p*cos(a)+cross(n,p)*sin(a)+n*(dot(n,p)*(1-cos(a)));}
inline V reflect(V dir,V n){return dir-n*(2*dot(dir,n));}
inline V ortho(V n){return unit(cross(n,abs(n.x)<.87f?X:Y));}
inline float len(float x,float y){return sqrt(x*x+y*y);}
inline float fractal(V p,int k=4){return fbm3(p,k)*.55f;}
inline float spow(float x,float k){return copysignf(pow(abs(x),k),x);}
inline V bez(V a,V b,V c,V d,float t){float u=1-t;return a*cube(u)+b*3*sq(u)*t+c*3*sq(t)*u+d*cube(t);}
struct Axes {
 V x=X,y=Y,z=Z;
 V operator()(V p) const{return x*p.x+y*p.y+z*p.z;}
 V local(V p)const{return V(dot(x,p),dot(y,p),dot(z,p));}
 Axes turn(V axis,float a)const{return {rot(x,axis,a),rot(y,axis,a),rot(z,axis,a)};}
};
struct Lens {
 int w=0,h=0;
 V p,n,u,v;
 float f=1,shiftX=0,shiftY=0;
 bool ortho=false;
 void aim(int W,int H,V eye,V at,float width,V up=Y,bool flat=false){
  w=W;h=H;p=eye;n=unit(at-eye);u=unit(cross(n,up));v=cross(u,n);ortho=flat;
  f=w*(flat?1:length(at-eye))/width;
  shiftX=w*.5f;shiftY=h*.5f;
 }
 V scan(V q)const{
  q=q-p;float z=dot(n,q),s=ortho?f:f/max(z,.0001f);
  return {shiftX+dot(q,u)*s,shiftY-dot(v,q)*s,z};
 }
 V ray(float i,float j)const {return n+u*((i-shiftX)/f)-v*((j-shiftY)/f);}
 V unproject(float i,float j,float d)const{return p+ray(i,j)*d;}
};
struct Point {V p,c=1,s=0; int tag=1;};
struct Node {Point a;V n,l,r;};
struct Film {V n,c,s; int tag=0;};
struct Stage {
 int w,h,ss,w0,h0,ls=0;
 Lens eye,key;V sun;
 vector<float> z,shadow;
 vector<Film> hit;
 Frame image;
 bool cast=true;
 Stage(int W,int H,int scale=2):w(W*scale),h(H*scale),ss(scale),w0(W),h0(H),z(w*h,9999),hit(w*h),image(w,h){}
 void aim(V from,V at,float width,V up=Y){eye.aim(w,h,from,at,width,up);}
 void light(V dir,V at,float width,int res=1280){
  sun=unit(dir);ls=res;
  key.aim(ls,ls,at+sun*width*2,at,width,abs(sun.y)>.96f?Z:Y,true);
  shadow.assign(ls*ls,9999);
 }
 template<class C> static inline void tri(V a,V b,V c,int W,int H,C put){
  if(a.z<.01f || b.z<.01f || c.z<.01f)return;
  const int x0=max(0,int(ceilf(min({a.x,b.x,c.x})-.5f))), x1=min(W-1,int(floorf(max({a.x,b.x,c.x})-.5f)));
  const int y0=max(0,int(ceilf(min({a.y,b.y,c.y})-.5f))), y1=min(H-1,int(floorf(max({a.y,b.y,c.y})-.5f)));
  if(x0>x1||y0>y1)return;
  b-=a;c-=a;
  const float D=b.x*c.y-c.x*b.y;
  if(abs(D)<1e-8f)return;
  float inv=1/D,ux=c.y*inv,uy=-c.x*inv,vx=-b.y*inv,vy=b.x*inv;
  for(int j=y0;j<=y1;++j){
   float u0=uy*(j+.5f-a.y),v0=vy*(j+.5f-a.y);
   for(int i=x0;i<=x1;++i){
    float u=u0+(i+.5f-a.x)*ux,v=v0+(i+.5f-a.x)*vx;
    if(u>=-1e-6f&&v>=-1e-6f&&u+v<=1.000001f) put(j*W+i,u,v);
   }
  }
 }
 Node vertex(Point p,V n=Y){return {p,n,ls?key.scan(p.p):V(),eye.scan(p.p)};}
 inline void draw(const Node &a,const Node &b,const Node &c){
  if(cast&&ls)tri(a.l,b.l,c.l,ls,ls,[&](int k,float u,float v){
   float d=a.l.z+u*(b.l.z-a.l.z)+v*(c.l.z-a.l.z);shadow[k]=min(shadow[k],d);
  });
  float ia=1/a.r.z,ib=1/b.r.z,ic=1/c.r.z;
  tri(a.r,b.r,c.r,w,h,[&](int k,float u,float v){
   float x=ia*(1-u-v),y=ib*u,t=ic*v,d=1/(x+y+t);
   if(d>=z[k])return;
   z[k]=d;hit[k]={(a.n*x+b.n*y+c.n*t)*d,(a.a.c*x+b.a.c*y+c.a.c*t)*d,(a.a.s*x+b.a.s*y+c.a.s*t)*d,a.a.tag};
  });
 }
 void triangle(Point a,Point b,Point c){
  V n=unit(cross(b.p-a.p,c.p-a.p));draw(vertex(a,n),vertex(b,n),vertex(c,n));
 }
 void face(Point a,Point b,Point c,Point d){triangle(a,b,c);triangle(a,c,d);}
 template<class Gen>void mesh(int U,int J,Gen g,bool facet=false){
  int stride=U+1;
  vector<Node> a((J+1)*stride);
  for(int j=0;j<=J;++j)for(int i=0;i<=U;++i){
   auto &q=a[j*stride+i];q=vertex(g(i/float(U),j/float(J)));
  }
  for(int j=0;j<=J;++j)for(int i=0;i<=U;++i){
   auto *q=&a[j*stride+i];
   if(!facet)q->n=unit(cross(q[i!=U].a.p-q[-(i!=0)].a.p,q[(j!=J)*stride].a.p-q[-(j!=0)*stride].a.p));
   if(i&&j){
    Node *A=q-stride-1,*B=q-stride,*D=q-1;
    if(facet){
     q->n=A->n=B->n=D->n=unit(cross(q->a.p-A->a.p,D->a.p-B->a.p));
    }
    draw(*A,*B,*q);draw(*A,*q,*D);
   }
  }
 }
 void oval(V pos,V radii,V c,int tag=1,Axes ax={},int n=16,V attrs=0){
  int m=max(4,n/2);vector<Node> row(n+1),last(n+1);
  V inv=V(1.f)/vmax(radii,V(1.e-7f));
  for(int j=0;j<=m;++j){
   float b=(float(j)/m-.5f)*PI;
   for(int i=0;i<=n;++i){
    float a=TAU*i/n;
    V p(cos(a)*cos(b),sin(b),sin(a)*cos(b));
    row[i]=vertex(Point{pos+ax(p*radii),c,attrs,tag},ax(unit(p*inv)));
    if(i&&j){draw(row[i-1],last[i-1],last[i]);draw(row[i-1],last[i],row[i]);}
   }
   row.swap(last);
  }
 }
 template<class G>void pipe(int K,int N,G gen){
  // gen(t, radius, colour, attributes) returns centre, with Point.s.x the cross section.
  vector<Point> p(K+1);vector<V> u(K+1),v(K+1);
  for(int i=0;i<=K;++i)p[i]=gen(float(i)/K);
  for(int i=0;i<=K;++i){
   V n=unit(p[min(i+1,K)].p-p[max(i-1,0)].p);
   u[i]=i?unit(cross(v[i-1],n)):ortho(n);v[i]=cross(n,u[i]);
  }
  mesh(N,K,[&](float t,float s){
   int i=int(K*s+.5f);
   Point a=p[i];a.p+=(u[i]*cos(TAU*t)+v[i]*sin(TAU*t))*a.s.x;
   return a;
  });
 }
 // Linear comparison over a four-corner footprint. Penumbra expands in light space.
 float shade(V p,float bias=.009f,float spread=1.2f)const{
  if(!ls)return 1;
  V q=key.scan(p);
  auto test=[&](float x,float y){
   x-=.5f;y-=.5f;
   if(x<0||x>=ls-1||y<0||y>=ls-1)return 1.f;
   int i=int(x),j=int(y);
   const float *b=&shadow[j*ls+i];float h=q.z-bias;float scale=1/max(.0001f,bias);
   return mix(mix(sat((b[0]-h)*scale+.5f),sat((b[1]-h)*scale+.5f),x-i),
              mix(sat((b[ls]-h)*scale+.5f),sat((b[ls+1]-h)*scale+.5f),x-i),y-j);
  };
  if(spread<.1f)return test(q.x,q.y);
  float r=.33f*spread;
  return (test(q.x-spread,q.y-r)+test(q.x+r,q.y-spread)+test(q.x+spread,q.y+r)+test(q.x-r,q.y+spread))*.25f;
 }
 float occlusion(int k,V N,float size=.3f)const{
  float d=z[k],sum=0;
  float sx=dot(N,eye.u),sy=-dot(N,eye.v),sz=dot(N,eye.n),s=d/eye.f;
  int x=k%w,y=k/w;
  for(int i=0;i<12;++i){
   float t=(i+.6f)/12, r=t*t*size/s+1;
   int dx=roundf(cos(i*2.39996f)*r),dy=roundf(sin(i*2.39996f)*r);
   if((unsigned)(x+dx)>=w||(unsigned)(y+dy)>=h)continue;
   float dz=z[k+dx+dy*w]-d;
   float a=sq(dx*s)+sq(dy*s)+dz*dz;
   sum+=sat(((sx*dx+sy*dy)*s+sz*dz-.0004f)/sqrt(a+1e-7f)-.08f)/(1+6*a/sq(size));
  }
  return sat(sum*.15f);
 }
 template<class Paint,class Sky>void resolve(Paint paint,Sky sky){
  for(int j=0;j<h;++j)for(int i=0;i<w;++i){
   int k=j*w+i;V dir=eye.ray(i+.5f,j+.5f);
   if(!hit[k].tag){image.px[k]=sky(unit(dir));continue;}
   V p=eye.p+dir*z[k],E=-unit(dir),N=unit(hit[k].n);
   if(dot(N,E)<0)N=-N;
   image.px[k]=paint(k,p,N,E,hit[k]);
  }
 }
 // Subpixel fibre coverage. Alpha accumulation retains fine rims through supersampling.
 void hair(V a,V b,float radius,V c,float alpha=1,bool write=false,bool glow=false){
  V u=eye.scan(a),v=eye.scan(b);
  if(u.z<.01f||v.z<.01f)return;
  float r=radius*eye.f/u.z;
  V d=v-u;
  bool rev=abs(d.x)<abs(d.y);
  if(rev){std::swap(u.x,u.y);std::swap(d.x,d.y);}
  if(d.x<0){u+=d;d=-d;}
  float slope=d.y/max(.0001f,d.x),mul=sqrt(1+slope*slope);
  int lo=max(0,int(floorf(u.x))),hi=min((rev?h:w)-1,int(floorf(u.x+d.x)));
  for(int x=lo;x<=hi;++x){
   float l=max(0.f,x-u.x),e=min(d.x,x+1-u.x),t=(l+e)*.5f/max(.0001f,d.x),y=u.y+d.y*t,depth=u.z+d.z*t;
   float ar=max(.5f,r*mul),al=alpha*min(1.f,2*r*mul)*(e-l);
   int first=max(0,int(ceilf(y-ar-1))),last=min((rev?w:h)-1,int(y+ar));
   for(int j=first;j<=last;++j){
    int k=rev?x*w+j:j*w+x;
    float cov=sat(ar+.5f-abs(j+.5f-y))*al;
    if(depth>z[k]+.002f||cov<=0)continue;
    if(glow)image.px[k]+=c*cov;
    else image.px[k]=mix(image.px[k],c,cov);
    if(write)z[k]=(cov>.36f||z[k]>1000)?depth:mix(z[k],depth,cov);
   }
  }
 }
 // Gather in the image plane after downsampling, with a separate foreground rejection term.
 Frame print(float focus=0,float aperture=0,float maxblur=14,float halation=.07f,float grain=.012f,float vignette=.25f,float gain=1){
  Frame f(w0,h0);vector<float> rad(w0*h0);
  for(int j=0;j<h0;++j)for(int i=0;i<w0;++i){
   int k=j*w0+i;V c=0;float d=0;int samples=0;
   for(int t=0;t<ss;++t)for(int x=0;x<ss;++x){
    int a=(j*ss+t)*w+i*ss+x; c+=image.px[a];if(z[a]<9998){d+=1/z[a];++samples;}
   }
   f.px[k]=c*(gain/sq(ss));
   // Lens tilted about its horizontal axis. Intersect each view ray
   // with the focal plane and compare its inverse range with the hit.
   V ray=eye.ray(i*ss+.5f*ss,j*ss+.5f*ss);
   V plane=unit(V(0,.126f,1.f));
   float range=dot(eye.p-V(0,1.76f,.624f),plane)/max(.001f,-dot(ray,plane));
   float coc=aperture*(range*d/max(1,samples)-1);
   coc=copysignf(max(0.f,abs(coc)-1.51f),coc);
   rad[k]=clip(coc,-maxblur,maxblur)*(w0/1024.f);
  }
  if(aperture>0){
   Frame b=f;
   const int S=72;float x[S],y[S],r[S];
   for(int i=0;i<S;++i){r[i]=sqrt((i+.5f)/S);x[i]=r[i]*cos(i*2.39996f);y[i]=r[i]*sin(i*2.39996f);}
   for(int j=0;j<h0;++j)for(int i=0;i<w0;++i){
    int k=j*w0+i;float coc=abs(rad[k]);if(coc<.46f)continue;
    V sum=f.px[k];float weight=1;
    for(int a=0;a<S;++a){
     float u=i+x[a]*coc,v=j+y[a]*coc;
     int ix=clip(u+.5f,0,w0-1),iy=clip(v+.5f,0,h0-1);
     float o=rad[iy*w0+ix];
     float wt=rad[k]>0?1.f:sat(1.5f-r[a]*coc-o);
     sum+=f.sample(u,v)*wt;weight+=wt;
    }
    b.px[k]=mix(f.px[k],sum/weight,ssmooth(coc));
   }
   f=std::move(b);
  }
  Frame bloom=f.half().half();bloom.blur(max(1,w0/234),3);
  auto response=[](float t){t=max(t,0.f);return sqrt(t<.69f?t:1-.31f/(1+(t-.69f)*3.2258f));};
  for(int j=0;j<h0;++j)for(int i=0;i<w0;++i){
   int k=j*w0+i;
   float r2=sq((i+.5f)/w0-.5f)+sq((j+.5f)/h0-.5f);
   V c=(f.px[k]+bloom.sample(i*.25f,j*.25f)*halation)*max(0.f,1-r2*vignette);
   f.px[k]=V(response(c.x),response(c.y),response(c.z))+V(grain*(randf(k*17+6119)-.5f));
  }return f;
 }
 static float ssmooth(float coc){return ::ss(.46f,1.18f,coc);}
};
