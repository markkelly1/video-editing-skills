// The binder's bench. Distances in table units, positive y is up.
// The projected drawing, its occluders and every reflection use the same triangles.
#pragma once
#include <cstdio>
#include <cmath>
#include <cstdlib>
#include <algorithm>
#include <array>
#include <vector>
#include <functional>
#include <cstdint>
#include <cstring>
using namespace std;
using uint=unsigned int;
constexpr float pi=3.141592653589793f, tau=2*pi;
using F=float;
struct V{
 F x=0,y=0,z=0;
 constexpr V(){}
 constexpr V(F x,F y,F z):x(x),y(y),z(z){}
 const V operator+(V b) const{return {x+b.x,y+b.y,z+b.z};}
 const V operator-(V b) const{return {x-b.x,y-b.y,z-b.z};}
 const V operator-() const{return {-x,-y,-z};}
 const V operator*(V b) const{return {x*b.x,y*b.y,z*b.z};}
 const V operator*(F b) const{return {x*b,y*b,z*b};}
 const V operator/(F b) const{return *this*(1/b);}
 V& operator+=(V b){return *this=*this+b;}
 V& operator*=(F b){return *this=*this*b;}
};
const V X(1,0,0),Y(0,1,0),Z(0,0,1),O{},W(1,1,1);
inline V operator*(F f,V v){return v*f;}
inline F dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline F len(V a){return sqrtf(dot(a,a));}
inline V unit(V a){return a*(1/sqrtf(1e-19f+dot(a,a)));}
inline F sq(F x){return x*x;}
inline F sat(F a){return max(0.f,min(a,1.f));}
inline F peak(F a){return expf(-a*a);}
inline F smooth(F t){t=sat(t);return t*t*(3-2*t);}
inline F s(F a,F b,F t){return smooth((t-a)/(b-a));}
template<typename T> T mix(T a,T b,F t){return a+(b-a)*t;}
inline V rgb(uint a){return V((a>>16)&255,(a>>8)&255,a&255)/255;}
inline uint hashI(uint n){n^=n>>16;n*=0x7feb352d;n^=n>>15;n*=0x846ca68b;n^=n>>16;return n;}
inline F randf(uint n){return float(hashI(n)>>8)/16777216.f;}
inline F rnd(uint n){return randf(n)*2-1;}
inline V turn(V a,V axis,F f){F c=cosf(f);return a*c+cross(axis,a)*sinf(f)+axis*(dot(axis,a)*(1-c));}
inline V rx(V a,F f){return turn(a,X,f);}
inline V ry(V a,F f){return turn(a,Y,f);}
inline V rz(V a,F f){return turn(a,Z,f);}
inline V perp(V a){return unit(cross(a,abs(a.y)>.87?X:Y));}
inline V around(V a,V b,F t){return a*cosf(t)+b*sinf(t);}
inline V bezi(V a,V b,V c,V d,F t){F u=1-t;return a*(u*u*u)+b*(3*u*u*t)+c*(3*u*t*t)+d*(t*t*t);}
struct Basis{
 V c,x=X,y=Y,z=Z;
 V p(F u=0,F v=0,F w=0)const{return c+x*u+y*v+z*w;}
 V vec(V a)const{return x*a.x+y*a.y+z*a.z;}
 V operator()(V a)const{return c+vec(a);}
 Basis sub(V offset,F scale=1)const{return {(*this)(offset),x*scale,y*scale,z*scale};}
};
enum Stock{RAG,FOIL,EDGE,GLASS,LAMP,VELVET,SILK,UNLIT,INK,BRASS};
struct Mat{
 V c;
 int id;
 F light;
 Mat(V c=W,int id=0,F light=0):c(c),id(id),light(light){}
 Mat(uint c,int id=0,F light=0):Mat(rgb(c),id,light){}
 Mat scale(F x)const{return {c*x,id,light};}
};
struct Pt{V p,n;F u,v;};
struct Pix{F z=1e4; V n; V c; F u,v,light; int id;};
struct Proj{F x,y,d;};
struct Eye{
 V pos,front,right,up;
 F f,cx,cy;
 void set(V p,V tar,F width,F w,F h,F roll=0){
   pos=p;front=unit(tar-p);right=turn(unit(cross(front,Y)),front,roll);up=cross(right,front);
   cx=w*.5f;cy=h*.5f;f=w/width*len(p-tar);
 }
 Proj project(V a)const{V b=a-pos;F d=dot(b,front),q=f/d;return {cx+dot(b,right)*q,cy-dot(b,up)*q,d};}
};
static bool control=false;
static F felt[512*512];
inline void stock(){
 for(int j=0;j<512;j++)for(int i=0;i<512;i++){
   uint h=i+512*j;
   F a=rnd(h),b=0,c=0;
   for(int k=0;k<8;k++){b+=rnd((i+k)%512+512*j);c+=rnd(i+512*((j+k)%512));}
   felt[h]=a*.6f+b*.17f+c*.09f;
 }
}
inline F paper(F x,F y){
 x*=158;y*=158;int i=floorf(x),j=floorf(y);F u=x-i,v=y-j;
 int l=i&511,r=(i+1)&511,a=(j&511)*512,b=((j+1)&511)*512;
 return mix(mix(felt[a+l],felt[a+r],u),mix(felt[b+l],felt[b+r],u),v);
}
struct Workshop{
 F t;
 int width,height,w,h,m,sh;
 Eye eye;
 vector<Pix> pixels;
 vector<F> depths;
 V sun=unit({-.68,.86,.61}),sr,su,origin,ambient={.46,.47,.54},key={.86,.75,.53},rim={.15,.23,.24},fogColor={.54,.37,.28};
 F sw=15,sc,focus,aoAmount=.48f,aoSize=.19f,lightSize=.13f,aperture=.007f,bloom=.09f,expose=1,fog=0,rough=.048f, vignette=.23f;
 int shadows=1;
 int mirrorMaterial=-1;
 long ntri=0;
 Workshop(int width,int height,F t):t(t),width(width),height(height){
   m=2;w=width*m;h=height*m;sh=width>=640?1600:1024;
   pixels.resize(w*h);depths.resize(sh*sh,1e5f);
 }
 void camera(V p,V tar,F width,F roll=0){eye.set(p,tar,width,w,h,roll);focus=len(p-tar);}
 void lamp(V center,V dir,F width){
   origin=center;sun=unit(dir);sr=unit(cross(Y,sun));su=cross(sun,sr);sw=width;sc=sh/sw;
 }
 Proj shadow(V v)const{v=v-origin;return {sh*.5f+dot(v,sr)*sc,sh*.5f+dot(v,su)*sc,-dot(v,sun)};}
 template<bool depth> inline void scan(Proj a,Proj b,Proj c,const Pt& p,const Pt& q,const Pt& r,Mat tint){
   int x0=max(0,(int)ceilf(min({a.x,b.x,c.x})-.5f)),y0=max(0,(int)ceilf(min({a.y,b.y,c.y})-.5f));
   int x1=min((depth?sh:w)-1,(int)floorf(max({a.x,b.x,c.x})-.5f)),y1=min((depth?sh:h)-1,(int)floorf(max({a.y,b.y,c.y})-.5f));
   if(x0>x1||y0>y1)return;
   F dx=b.x-a.x,dy=b.y-a.y,ex=c.x-a.x,ey=c.y-a.y;
   F det=dx*ey-ex*dy;
   if(abs(det)<1e-6f)return;
   F inv=1/det,mx=ey*inv,my=-ex*inv,nx=-dy*inv,ny=dx*inv;
   F da=depth?a.d:1/a.d,db=depth?b.d:1/b.d,dc=depth?c.d:1/c.d;
   for(int j=y0;j<=y1;j++){
     F uu=(x0+.5f-a.x)*mx+(j+.5f-a.y)*my,vv=(x0+.5f-a.x)*nx+(j+.5f-a.y)*ny;
     int l=j*(depth?sh:w);
     for(int i=x0;i<=x1;i++,uu+=mx,vv+=nx){
       F aa=1-uu-vv;
       if(min({aa,uu,vv})<-.000015f)continue;
       F dd=aa*da+uu*db+vv*dc;
       if constexpr(depth){
         F &v=depths[l+i];v=min(v,dd);
       }else{
         Pix &v=pixels[l+i];F z=1/dd;
         if(z>=v.z)continue;
         F u=uu*db*z,beta=vv*dc*z,a=1-u-beta;
         v={z,p.n*a+q.n*u+r.n*beta,tint.c,p.u*a+q.u*u+r.u*beta,p.v*a+q.v*u+r.v*beta,tint.light,tint.id};
       }
     }
   }
 }
 void tri(Pt a,Pt b,Pt c,Mat tint){
   ntri++;
   if(shadows && tint.id!=UNLIT)scan<true>(shadow(a.p),shadow(b.p),shadow(c.p),a,b,c,tint);
   Proj i=eye.project(a.p),j=eye.project(b.p),k=eye.project(c.p);
   if(min({i.d,j.d,k.d})>.02f)scan<false>(i,j,k,a,b,c,tint);
 }
 void quad(Pt a,Pt b,Pt c,Pt d,Mat tint){tri(a,b,c,tint);tri(a,c,d,tint);}
 void triangle(V a,V b,V c,Mat tint){
   V x=unit(b-a),n=unit(cross(x,c-a)),y=cross(n,x);
   tri({a,n,0,0},{b,n,len(b-a),0},{c,n,dot(c-a,x),dot(c-a,y)},tint);
 }
 void face(V a,V b,V c,V d,Mat tint,F u0=0,F v0=0){
   V u=unit(b-a),n=unit(cross(u,d-a)),v=cross(n,u);
   quad({a,n,u0,v0},{b,n,u0+len(b-a),v0},{c,n,u0+dot(c-a,u),v0+dot(c-a,v)},{d,n,u0+dot(d-a,u),v0+dot(d-a,v)},tint);
 }
 void block(V p,V x,V y,V z,Mat tint){
   for(int i:{-1,1}){V a=p+x*i,b=p+y*i,c=p+z*i;
     face(a-y-z,a+y-z,a+y+z,a-y+z,tint);
     face(b-x-z,b+x-z,b+x+z,b-x+z,tint);
     face(c-y-x,c+y-x,c+y+x,c-y+x,tint);
   }
 }
 template<class FN> void grid(int nx,int ny,FN fn,Mat tint){
   vector<Pt> row(nx+1),nxt(nx+1);
   for(int j=0;j<=ny;j++){
     for(int i=0;i<=nx;i++){
       nxt[i]=fn(i*(1.f/nx),j*(1.f/ny));
       if(i&&j)quad(row[i-1],row[i],nxt[i],nxt[i-1],tint);
     }
     swap(row,nxt);
   }
 }
 void ell(V c,V x,V y,V z,Mat tint,int n=24,int l=14){
   V a=x/dot(x,x),b=y/dot(y,y),d=z/dot(z,z);
   grid(n,l,[&](F u,F v){
     F f=tau*u,t=pi*(v-.5f),r=cosf(t),k=sinf(t);
     return Pt{c+around(x,z,f)*r+y*k,unit(around(a,d,f)*r+b*k),u*len(x)*tau,v*len(y)*pi};
   },tint);
 }
 void ball(V p,F a,Mat tint,int n=12){ell(p,X*a,Y*a,Z*a,tint,n,n/2+1);}
 void rod(V a,V b,F ra,F rb,Mat tint,int n=10,bool caps=true){
   V k=unit(b-a),x=perp(k),y=cross(k,x),last=x,na=k*((ra-rb)/max(.00001f,len(b-a)));F l=len(b-a);
   for(int i=1;i<=n;i++){
     V now=around(x,y,tau*i/n),c=a+last*ra,d=b+last*rb,e=a+now*ra,f=b+now*rb;
     F u=tau*ra*(i-1)/n,v=tau*ra*i/n;
     quad({c,last+na,u,0},{d,last+na,u,l},{f,now+na,v,l},{e,now+na,v,0},tint);
     if(caps){triangle(a,c,e,tint);triangle(b,d,f,tint);}
     last=now;
   }
 }
 template<class FN> void wire(FN fn,int n,F r,Mat tint,int l=7,F end=1){
   V a=fn(0),b=fn(1.f/n),k=unit(b-a),axis=perp(k);
   vector<Pt> row(l+1),nxt(l+1);F len0=0;
   for(int i=0;i<=n;i++){
     F t=F(i)/n;V c=i==n?a:fn(F(i+1)/n);
     V tangent=unit(c-a);if(i==n)tangent=unit(b-a);
     if(i==0)tangent=k;
     axis=unit(axis-tangent*dot(axis,tangent));V side=cross(tangent,axis);
     V p=i==0?a:b;
     for(int j=0;j<=l;j++){
       V d=around(axis,side,tau*j/l);
       nxt[j]={p+d*(r*mix(1.f,end,t)),d,len0,tau*r*j/l};
       if(i&&j)quad(row[j-1],row[j],nxt[j],nxt[j-1],tint);
     }
     swap(row,nxt);
     if(i) a=b;
     b=c;len0+=len(b-a);
   }
 }
 template<class FN> void strip(FN fn,int n,V reach,F thick,Mat ink,Mat edge){
   // Four surfaces form the dyed faces and exposed cut edges of a bent strip.
   V prev=fn(0),here=prev,next=fn(1.f/n),offset=unit(cross(next-here,reach))*(thick*.5f);
   F f=0;
   for(int i=1;i<=n;i++){
     V beyond=i<n?fn(F(i+1)/n):next+(next-here),out=unit(cross(beyond-here,reach))*(thick*.5f);
     V a=here-offset,b=here+offset,c=next+out,d=next-out;
     face(a,b,c,d,edge,0,f);face(a+reach,b+reach,c+reach,d+reach,edge,0,f);
     face(b,c,c+reach,b+reach,ink,f);face(d,a,a+reach,d+reach,ink,-f-len(next-here));
     if(i==1)face(a,b,b+reach,a+reach,edge);
     if(i==n)face(d,c,c+reach,d+reach,edge);
     f+=len(next-here);here=next;next=beyond;offset=out;
   }
 }
 F visibility(V a,F cosine) const{
   Proj p=shadow(a);
   int x=int(p.x),y=int(p.y);
   if(x<10||x>=sh-10||y<10||y>=sh-10)return 1;
   const F *base=&depths[y*sh+x];
   F depth=p.d-min(.036f,(1.25f+.8f*sqrtf(1-cosine*cosine)/(cosine+.03f))/sc);
   F fall=max(.0f,depth-base[0]),slope=min(3.f,1/(.12f+cosine));
   F rad=min(8.f,1.25f+fall*lightSize*sc);
   const F kx[]={-.6f,.14f,.43f,-.13f,-.85f,.79f,.32f,-.4f,.66f,-.1f,.1f};
   const F ky[]={.27f,.91f,-.42f,-.65f,-.38f,.4f,.32f,.77f,-.7f,.09f,-.26f};
   F seen=0,bias=rad*.48f*slope/sc;
   for(int i=0;i<11;i++){
     F ref=base[(int(p.y+ky[i]*rad)-y)*sh+int(p.x+kx[i]*rad)-x];
     seen+=sat((ref-depth+bias)*sc+.5f);
   }
   return seen/11;
 }
 F occlusion(int i,int j,F depth,V n)const{
   F occ=0,scale=depth/eye.f,rad=aoSize/scale;
   const F xx[]={.152f,-.083f,-.20f,.323f,-.079f,-.431f,.53f,.047f,-.77f,.74f,-.127f,-.58f};
   const F yy[]={.018f,.196f,-.179f,-.027f,.393f,-.223f,-.215f,.655f,-.32f,-.434f,-.935f,.675f};
   F nx=dot(n,eye.right),ny=-dot(n,eye.up),nz=dot(n,eye.front);
   for(int k=0;k<12;k++){
     int dx=roundf(xx[k]*rad),dy=roundf(yy[k]*rad);
     if(unsigned(i+dx)>=w||unsigned(j+dy)>=h)continue;
     F dz=pixels[(j+dy)*w+i+dx].z-depth,x=dx*scale,y=dy*scale;
     F rr=x*x+y*y+dz*dz+.000001f;
     F cosTheta=(x*nx+y*ny+dz*nz-.0015f)/sqrtf(rr);
     occ+=sat(cosTheta-.03f)*sat(1-rr/(4*sq(aoSize)));
   }
   return max(.22f,1-aoAmount*occ*.23f);
 }
 function<V(int,int,V)> background;
 function<V(V,V,V,V,const Pix&)> custom;
 inline V sample(int i,int j,F& z){
   const Pix& p=pixels[i+j*w];
   V ray=eye.front+eye.right*((i+.5f-eye.cx)/eye.f)-eye.up*((j+.5f-eye.cy)/eye.f);
   z=p.id==mirrorMaterial?focus*1.095f:p.z;
   if(p.z>9000)return background?background(i,j,ray):fogColor;
   V view=-unit(ray),a=eye.pos+ray*p.z,n=unit(p.n);
   if(dot(n,view)<0)n=-n;
   F cosl=clamp(dot(n,sun),-.9999f,.9999f);
   F sh=cosl<0?0:visibility(a,cosl);
   F ao=occlusion(i,j,p.z,n);
   F grain=paper(p.u,p.v)+.44f*paper(p.u*.32,p.v*.32);
   F k=1+rough*grain;
   V cloth=p.c*k;
   V dir=ambient*(.89f+.17f*n.y+.08f*n.x)+key*((.22f+.78f*max(.0f,cosl))*(.12f+.88f*sh));
   F grazing=sq(1-abs(dot(n,view))),reflect=dot(n,unit(view+sun));
   V light=cloth*dir;
   F spec=powf(max(0.f,reflect),21);
   if(p.id==FOIL||p.id==BRASS||p.id==GLASS){
     V r=n*(dot(n,view)*2)-view;
     F window=smooth((.24f-abs(r.x+.46f*r.z+.23f))/ .21f)*s(-.43,.18,r.y);
     F high=peak((r.y-.27f-.25f*r.z)*6)+.5f*peak((r.y+.38f)*24)+.17f;
     if(p.id==GLASS)light+=W*(window*.51f+high*.06f+spec*spec*.58f);
     else light=light*.69f+(cloth+W*.2f)*(.44f*high+window*.67f+sh*spec*.82f);
   }else if(p.id==LAMP||p.id==UNLIT){
     light=mix(light,cloth*max(1.f,p.light),sat(p.light));ao=mix(ao,1.f,sat(p.light));
   }else{
     light+=key*((p.id==EDGE?.095f:.045f)*sh*spec);
     if(p.id==SILK)light+=cloth*(.16f*max(0.f,-cosl));
   }
   light+=rim*((p.id==VELVET?.5f:1.f)*grazing*sat(.5f+n.y*.65f+n.x*.65f));
   light*=ao;
   if(custom)light=custom(a,n,view,light,p);
   return mix(light,fogColor,sat((p.z-focus)*fog));
 }
 void blur(vector<V>& a,int r)const{
   if(r<1)return;
   vector<V> b(a.size());
   for(int y=0;y<height;y++){
     V u(0,0,0);int k=y*width;
     for(int x=-r;x<=r;x++)u+=a[k+max(0,x)];
     for(int x=0;x<width;x++){
       b[k+x]=u/(2*r+1);u+=a[k+min(width-1,x+1+r)]-a[k+max(0,x-r)];
     }
   }
   for(int x=0;x<width;x++){
     V u(0,0,0);
     for(int y=-r;y<=r;y++)u+=b[width*max(0,y)+x];
     for(int y=0;y<height;y++){
       a[x+y*width]=u/(2*r+1);u+=b[width*min(height-1,y+r+1)+x]-b[width*max(0,y-r)+x];
     }
   }
 }
 void print(){
   int N=width*height;
   vector<V> frame(N),glow(N);
   vector<F> coc(N);
   for(int y=0;y<height;y++)for(int x=0;x<width;x++){
     V sum;
     F f=0;
     for(int dy=0;dy<m;dy++)for(int dx=0;dx<m;dx++){
       F z;
       V col=sample(x*m+dx,y*m+dy,z);
       sum+=col*col;
       f+=abs(1-focus/z);
     }
     int i=x+y*width;
     V c=sum/sq(m);frame[i]={sqrtf(c.x),sqrtf(c.y),sqrtf(c.z)};
     coc[i]=f/sq(m)*aperture*width;
     F lum=max({c.x,c.y,c.z});
     glow[i]=frame[i]*sat((lum-.48f)*1.8f);
   }
   vector<V> soft(frame);
   for(int r:{1,2,4,8}){
     blur(soft,r);
     for(int i=0;i<N;i++)frame[i]=mix(frame[i],soft[i],sat((coc[i]-.45f*r)/(r*.85f)));
   }
   blur(glow,max(1,width/80));blur(glow,max(1,width/52));
   vector<unsigned char> raw(N*3);
   for(int y=0;y<height;y++)for(int x=0;x<width;x++){
     int i=x+y*width;
     F l2=sq((x+.5f)/width-.5f)+sq((y+.5f)/height-.5f);
     V c=(frame[i]+glow[i]*bloom)*(expose*(1-vignette*l2));
     F g=rnd(i+uint(t*10000)*277777)*.0042f;
     auto out=[&](F h){if(h>.85f)h=.85f+.15f*(1-1/(1+(h-.85f)*7.8f));return (unsigned char)(sat(h+g)*255+.5f);};
     raw[3*i]=out(c.x);raw[3*i+1]=out(c.y);raw[3*i+2]=out(c.z);
   }
   if(getenv("STUDY_STATS"))fprintf(stderr,"%ld triangles\n",ntri);
   fwrite(raw.data(),1,raw.size(),stdout);
 }
};
