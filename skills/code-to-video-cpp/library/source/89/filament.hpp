#pragma once
#include "base.hpp"
// The displacement solver is run once from a prestressed equilibrium. Each
// spoke and circumferential spring can carry a disturbance past its neighbours.
struct Filament:Study{
 static constexpr int S=28,N=19,count=S*N,weight=(N-3)*S;
 struct Web{std::array<V,count> nodes{};};
 std::array<Web,146> motion;
 Web unloaded;
 Frame field,art,light;
 float f,release=78.5f;
 V pin,aim,eye,star,shine;
 M lens;
 float focal,focus,roll,sunAngle;
 Filament(int w,int h):Study(w,h),field(w,h),art(w,h),light(w,h){net();}
 int index(int j,int i)const{return j*S+((i+S)%S);}
 V &node(Web &w,int j,int i){return w.nodes[index(j,i)];}
 void net(){
   for(int i=0;i<S;i++)for(int j=0;j<N;j++){
     float a=(i+(randf(i+710)-.5f)*.25f)*TAU/S;
     float r=(j+.36f+.104f*sin(6*a+j*.5f)+.096f*sin(j*17.5f))/(N-1);
     float d=1+.10f*cos(5*a+1)+.086f*sin(3*a+1.36f);
     V p=V(1.54f*sin(a)*d,-1.236f*cos(a)*(1+.091f*sin(5*a)),.271f*sin(2*a+.7f))*r;
     p+=V(.066f*sq(r),.039f*cos(a*3)*r,.173f*sq(r)+.098f*r*cos(a));
     unloaded.nodes[index(j,i)]=p;
   }
   Web a,b;
   for(int step=-1256;step<146*3+1;step++){
     float t=step/3.f;
     if(step%3==0&&step>=0&&step/3<146)
      for(int j=0;j<count;j++)motion[step/3].nodes[j]=unloaded.nodes[j]+a.nodes[j];
     float weightScale=(.74f+.26f*ss(15.f,75.f,t))*ss(release+.22f,release-.34f,t);
     for(int j=0;j<N;j++)for(int i=0;i<S;i++){
       int k=index(j,i);
       V d=a.nodes[k],vel=b.nodes[k];
       V force=(node(a,j,i-1)+node(a,j,i+1)-d*2)*(.13f+.075f*(1-j/float(N)));
       force+=(node(a,max(0,j-1),i)-d)*.234f;
       force+=((j==N-1?V{}:node(a,j+1,i))-d)*.228f;
       force-=d*(j==0?.046f:.0033f);
       force+=V(0,-.00017f,.000023f);
       if(k==weight)force+=V(.006f,-.126f,.071f)*weightScale;
       if(k==weight+1||k==weight+S-1)force+=V(0,-.036f,.019f)*weightScale;
       if(j==N-1 && i%4==1)force-=d*.39f;
       float mass=(k==weight?1+weightScale*1.74f:1.f);
       b.nodes[k]=(vel+force/mass)*(step<0?.884f:.989f);
     }
     for(int j=0;j<count;j++)a.nodes[j]+=b.nodes[j];
   }
 }
 V point(int j,int i,float time)const{
   int k=index(j,i);
   time=clip(time,0,144);
   int h=int(time);
   V p=mix(motion[h].nodes[k],motion[h+1].nodes[k],time-h);
   float a=.038f*sin(time*.086f+p.x*1.18f+p.y*2.88f)+.016f*cos(time*.115f+p.y*5);
   p.z+=a; p.x+=a*.37f;
   return p;
 }
 V project(V p)const{
   V d=lens.inv(p-eye);
   return V(.5f*W-focal*d.x/d.z,.5f*H+focal*d.y/d.z,-d.z);
 }
 V ray(float x,float y)const{
   return unit(lens*V((x-W*.5f)/focal,(H*.5f-y)/focal,-1));
 }
 void back(){
   // Far reed beds are intersected by the camera rays. The solar disc is
   // occluded by a canopy, turning into large overlapping defocus circles.
   for(int j=0;j<H;j++)for(int i=0;i<W;i++){
     V d=ray(i,j);
     float x=d.x+eye.x*.014f,y=d.y+eye.y*.019f;
     float first=fbm(x*8+4,y*5,3),second=fbm(x*28,y*18,4);
     float sun=expf(-sq((x+.145f)*4)-sq((y-.119f)*4.7f));
     V c=mix(rgb(0x05171e),rgb(0x105155),clip(.46f+.46f*first+.21f*second+.7f*y));
     c=mix(c,rgb(0x744736),.48f*ss(-.04f,.29f,y+first*.06f));
     c+=V(1,.519f,.155f)*sun*(.47f+.51f*clip(.28f+.71f*second));
     field(i,j)=c;
   }
   RNG g{13666};
   auto disk=[&](float x,float y,float r,V c,float opacity){
    for(int j=max(0,int(y-r-2));j<min(H,int(y+r+2));j++)
     for(int i=max(0,int(x-r-2));i<min(W,int(x+r+2));i++){
      float d=hypotf(x-i,y-j)/r;
      V tint=c*(.84f+.19f*ss(.61f,.92f,d));
      field(i,j)=mix(field(i,j),tint,opacity*ss(1.04f,.87f,d));
     }
   };
   for(int i=0;i<196;i++){
     V b=V(g.span(-8,8),g.span(-4,4),g.span(-19,-5));
     V p=project(b);
     float d=sq((b.x+2.4f)*.37f)+sq((b.y-2)*.39f);
     V c=mix(rgb(0x1c8687),rgb(0xfb8e33),ss(1,4,d)*.3f+.71f*ss(0,2,b.y));
     int r=W*g.span(.004f,.059f);
     disk(p.x,p.y,max(1,r),c*(g.span(.12f,.51f)+expf(-d)*1.34f),g.span(.076f,.31f));
   }
   field.blur(max(1,W/276),2);
 }
 // Analytic coverage of a projected silk segment, with a narrow bright core.
 void thread(V a,V b,float diameter,float radiance,V c,float exposure){
   float coc=abs(.5f*(a.z+b.z)-focus);
   float len=hypotf(a.x-b.x,a.y-b.y),r=diameter*focal/a.z;
   float w=sqrt(.298f+r*r+sq(max(0.f,coc-.148f)*W*.0038f));
   float alpha=r/w;
   int xmin=max(0,int(min(a.x,b.x)-2*w)),xmax=min(W-1,int(max(a.x,b.x)+2*w+1));
   int ymin=max(0,int(min(a.y,b.y)-2*w)),ymax=min(H-1,int(max(a.y,b.y)+2*w+1));
   if(xmin>xmax||ymin>ymax)return;
   float dx=b.x-a.x,dy=b.y-a.y,inv=1/max(.0001f,len*len);
   for(int y=ymin;y<=ymax;y++){
     float x0=0,x1=W-1;
     if(abs(dy)>2*w){
       float t=clip((y-a.y)/dy),xp=a.x+t*dx,xr=2.4f*w*(1+abs(dx/dy));
       x0=xp-xr;x1=xp+xr;
     }
     for(int x=max(xmin,int(x0));x<=min(xmax,int(x1));x++){
        float t=clip(((x-a.x)*dx+(y-a.y)*dy)*inv);
        float d=(sq((x-a.x)-dx*t)+sq((y-a.y)-dy*t))/sq(w);
        if(d<4)art(x,y)+=c*(alpha*expf(-1.42f*d)*radiance*exposure);
     }
   }
 }
 // A finite source spreads into a short line along a spindle or an ellipse
 // on a round control bead. Its flux stays bounded at subpixel diameters.
 void solar(V p,V tangent,float strength,float width,float aspect,V tint){
   float r=width*aspect;
   int bound=max(1,int(1.87f*r+1));
   float inv=1/width;
   for(int y=max(0,int(p.y)-bound);y<min(H,int(p.y)+bound+2);y++)
    for(int x=max(0,int(p.x)-bound);x<min(W,int(p.x)+bound+2);x++){
      float dx=x-p.x,dy=y-p.y,du=dx*tangent.x+dy*tangent.y,dv=dx*tangent.y-dy*tangent.x;
      float z=(sq(du/aspect)+sq(dv))*inv*inv;
      if(z<4)light(x,y)+=tint*(strength*expf(-1.53f*z));
    }
 }
 void collar(V pos,V tangent,float rad,float tail,float weight,float power,float phase){
    V p=project(pos);
    float R=rad*focal/p.z;
    if(p.x<-R*3||p.y<-R*3||p.x>W+R*3||p.y>H+R*3)return;
    V axis=lens.inv(tangent);
    axis=unit(V(axis.x,-axis.y,0));
    float blur=max(0.f,abs(focus-p.z)-.169f)*W*.0045f;
    float w=sqrt(sq(R)+.28f+sq(blur));
    float atten=clip(R*R/(w*w));
    float r=w*tail;
    int xmin=max(0,int(p.x-r-1)),xmax=min(W-1,int(p.x+r+1));
    int ymin=max(0,int(p.y-r-1)),ymax=min(H-1,int(p.y+r+1));
    V h=unit(lens.inv(unit(star+unit(eye-pos))));
    float streak=powf(abs(dot(tangent,shine)),6.f);
    for(int y=ymin;y<=ymax;y++)for(int x=xmin;x<=xmax;x++){
      float X=x-p.x,Y=y-p.y;
      float a=(X*axis.x+Y*axis.y)/tail,b=X*axis.y-Y*axis.x;
      float d=sqrt(a*a+b*b)/w;
      if(d>1.19f)continue;
      float mask=ss(1.13f,.84f,d)*atten*weight;
      float x0=(a*axis.x+b*axis.y)/w,y0=(a*axis.y-b*axis.x)/w;
      float nz=sqrt(clip(1-d*d));
      V c;
      if(!control){
        V sky=field.sample(p.x-x0*(23+R*2.23f),p.y-y0*(66+R*1.81f));
        V ridge=V(.16f,.56f,.61f)*(.48f+.49f*y0);
        c=sky*(.47f+.18f*y0)+ridge*(.49f+.51f*d)+V(.38f,.65f,.73f)*bell(.128f,d-.86f);
        c+=V(1,.85f,.49f)*(.15f*streak+.23f*power);
      }else c=V(.235f,.376f,.397f)*(.61f+.44f*nz);
      art(x,y)+=(c-field(x,y))*mask;
    }
    if(!control){
      float u=dot(V(h.x,-h.y,0),axis);
      V center=p+V(h.x,-h.y,0)*(R*.79f)+axis*(R*(tail-1)*u);
      float spread=sqrt(.373f+sq(.169f*R)+sq(blur));
      float energy=weight*clip(R*.83f)*(.097f+.17f*streak+power*(.381f+1.69f*streak));
      V tint=mix(V(.41f,.87f,1),V(1.36f,.832f,.357f),ss(.031f,.51f,power));
      solar(center,axis,energy*1.91f,spread,1.53f+.41f*streak,tint);
    }
 }
 void strand(V a,V b,int key,bool radial,float phase,float time,float exposure){
   float len=length(a-b);
   V mid=mix(a,b,.5f)+V(.0f,-(radial?.012f:.058f)*len,.016f*len*sin(key*15.1f));
   V p=project(a),q=project(b),m=project(mid);
   if(max({p.x,q.x,m.x})<-.12f*W||min({p.x,q.x,m.x})>W*1.12f||max({p.y,q.y,m.y})<-.14f*H||min({p.y,q.y,m.y})>H*1.14f)return;
   float sweep=.125f+.89f*bell(.54f,sin(phase-sunAngle)*1.52f);
   float silk=(radial?.00229f:.00152f)*(.63f+.37f*ss(.045f,.26f,length(a)));
   V color=mix(V(.346f,.741f,.92f),V(1,.74f,.41f),sweep);
   thread(p,m,silk,.48f+.529f*sweep,color,exposure);
   thread(m,q,silk,.48f+.529f*sweep,color,exposure);
   RNG g{unsigned(key*19139+47)};
   int n=radial?4:3+int(randf(key+4844)*11);
   for(int i=0;i<n;i++){
      float v=(i+g.r()*.81f+.09f)/n;
      V point=bez(a,mid*2-(a+b)*.5f,b,v);
      V axis=unit(mix(mid-a,b-mid,v));
      float r=.00187f+.0059f*sq(g.r())+.0164f*p16(g.r());
      if(radial)r*=.79f;
      float tail=g.span(1.093f,1.73f);
      point.y-=r*.57f;
      float k=atan2f(point.y,point.x);
      float theta=sin(k-sunAngle+.097f*dot(axis,Z)),hot=expf(-sq(theta/.189f))*ss(-.37f,.18f,cos(k-sunAngle));
      float halo=bell(.384f,theta)*.21f;
      float flux=(.108f+2.16f*hot+halo)*g.span(.51f,1.34f)*(.13f+.87f*ss(.016f,.227f,length(point)));
      collar(point,axis,r,tail,exposure*(.21f+.79f*ss(.033f,.209f,length(point))),flux,k);
   }
 }
 void pendulum(float time,float exposure){
    V knot=point(N-3,0,time);
    float down=ss(8,release,time),dt=max(0.f,time-release);
    float r=.118f+.031f*down;
    float stretch=1+.25f*ss(47,77,time)-.319f*sin(.49f*dt)*expf(-.113f*dt);
    if(dt>0)knot=point(N-3,0,78.f);
    V center=knot-V(.009f*sin(time*.21f),r*stretch+.121f*ss(48,78,time)+.00233f*dt*dt+.0049f*dt,.013f);
    if(dt<1.18f){
       V top=project(point(N-3,0,time));
       V attach=project(center+Y*(.76f*r*stretch));
       float width=focal*ss(1.18f,0,dt)/top.z;
       for(int y=max(0,int(top.y));y<min(H,int(attach.y));y++){
         float v=clip((y-top.y)/max(.01f,attach.y-top.y));
         float neck=.021f+.067f*v*v*v+.022f*p4(1-v)-.016f*ss(65,78,time);
         float r=neck*width,x0=mix(top.x,attach.x,v);
         for(int x=max(0,int(x0-r-1));x<min(W,int(x0+r+2));x++){
           float q=(x-x0)/max(.2f,r);
           V c=V(.18f,.43f,.48f)+V(.48f,.62f,.59f)*sq(q)+V(.79f,.9f,.72f)*bell(.234f,q+.42f);
           if(control)c=V(.33f,.47f,.48f);
           art(x,y)+=(c-field(x,y))*exposure*ss(r+.48f,r-.48f,abs(x-x0))*ss(1,.72f,v);
         }
       }
    }
    // Ray intersections with the evolving prolate pendant.
    V p=project(center);
    float radius=r*focal/p.z,h=stretch*radius;
    float phase=ss(65,78,time)*ss(6,0,dt);
    V sun=unit(V(-.71f,.39f,.58f));
    for(int j=max(0,int(p.y-h-2));j<min(H,int(p.y+h+2));j++)
     for(int i=max(0,int(p.x-radius-2));i<min(W,int(p.x+radius+2));i++){
      float y=(p.y-j)/h;
      float x=(i-p.x)/(radius*(1-.213f*phase*y));
      float d=x*x+y*y;
      float edge=ss(1+1.3f/radius,1-1.3f/radius,d);
      if(edge<=0)continue;
      float z=sqrt(clip(1-d));
      V n=unit(V(x,y/stretch+.126f*phase*x*x,z));
      V inside=unit(V(x*.83f,y*.79f,-z));
      V env=field.sample(p.x-radius*3.31f*inside.x,p.y+h*2.93f*inside.y);
      V c=env*.62f+V(.041f,.086f,.104f);
      float skyline=fbm(x*6,y*4,4),reeds=fbm(x*16+y*.65f,y*2,3);
      float horizon=ss(-.094f,.056f,y+.083f*x+.17f*x*x-.136f-.128f*skyline);
      c+=V(.083f,.213f,.225f)*horizon*(1+.26f*skyline);
      c+=V(1.16f,.613f,.174f)*ss(.17f,-.74f,y)*(.61f+.37f*reeds+.086f*skyline);
      c+=V(1,.95f,.74f)*expf(-sq((x-.177f)*6)-sq((y+.56f)*6));
      c+=V(.76f,.98f,1)*(.82f*p8(1-z)+.31f*bell(.052f,d-.83f));
      float glint=clip(dot(sun,reflect(-Z,n)));
      c+=V(1,.89f,.54f)*(2.45f*p64(glint)+.42f*p8(glint));
      if(control)c=V(.296f,.422f,.44f)*(.68f+.44f*clip(dot(n,sun)));
      art(i,j)+=(c-field(i,j))*edge*exposure;
     }
 }
 void draw(int fi)override{
   f=fi;
   float t=f/143;
   float dive=ss(7,68,f)*ss(118,79,f);
   aim=V(.12f-.193f*ss(0,1,t),-.557f-1.138f*dive+.213f*ss(100,141,f),.086f);
   eye=V(.961f-.93f*t,.071f+.26f*sin(t*5),6.4f-.378f*dive);
   lens=basis(eye-aim)*rz(-.158f+.212f*ss(0,1,t));
   focal=length(eye-aim)*W/(4.83f-2.43f*dive);
   focus=length(eye-aim)-.163f;
   star=unit(V(-.219f+.16f*t,.165f+.07f*t,-1));
   sunAngle=2.85f-TAU*(t*1.103f+.12f*sin(t*3.4f));
   shine=unit(V(sin(sunAngle),-cos(sunAngle),.139f));
   back();art=field;std::fill(light.px.begin(),light.px.end(),V{});
   int n=fi>76&&fi<88?11:(fi>75&&fi<108?5:2);
   for(int shutter=0;shutter<n;shutter++){
    float time=f+((shutter+.5f)/n-.5f)*.293f,exposure=1.f/n;
    for(int i=0;i<S;i++){
     float phase=TAU*i/S-PI*.5f;
     V outer=point(N-1,i,time);
     if(i%4==1)strand(outer,unloaded.nodes[index(N-1,i)]*2.41f,9017+i,true,phase,time,exposure);
     for(int j=0;j<N;j++){
       V p=point(j,i,time);
       if(j>0)strand(point(j-1,i,time),p,index(j,i)+4114,true,phase,time,exposure);
       V q=point(i==S-1?min(N-1,j+1):j,i+1,time);
       strand(p,q,index(j,i),false,phase,time,exposure);
     }
    }
    pendulum(time,exposure);
   }
   auto glow=light.half();
   glow.blur(max(1,W/518),2);
   Frame haze=glow.half();haze.blur(max(1,W/164),2);
   for(int j=0;j<H;j++)for(int i=0;i<W;i++){
     art(i,j)=vmax(V(0),art(i,j))+light(i,j)+glow.sample(i*.5f,j*.5f)*.88f+haze.sample(i*.25f,j*.25f)*.64f;
   }
   finish(art,.146f,.69f,.013f,.65f,1.045f);art.write();
 }
};
