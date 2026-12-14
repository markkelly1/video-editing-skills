#pragma once
namespace breakaway {
using namespace cast;
const V teal=rgb(0x106c73),navy=rgb(0x10233c),velour=rgb(0xb7242a),paper=rgb(0xfff0ca),gold=rgb(0xeeb03e);
constexpr float radius=1.276f,spoke=.442f;
const V origin(0,1.36f,0);
struct Rider{
 float t,z,roll,tilt,reach,duck,barY;
 V hub,pivot;
 Rider(float t):t(t){
    z= .055f*(t-58)-.226f*tanhf((t-47)*.2f);roll=-z/spoke;
    duck=g(t,55,8);tilt=.071f*sn(roll)+.063f*sn(.154f*t)*S(65,102,t);
    reach=.713f-.208f*S(56,93,t);
    barY=1.415f+.115f*S(65,109,t)+.028f*sn(.17f*t)*S(68,92,t);
    hub={0,spoke,z};pivot={.017f*sn(roll),1.075f-.083f*duck+.018f*cs(roll*2),z-.031f};
 }
 void draw(Stage&s)const{
    // Rim, moving drive, forks and steering stem stay in one wheel frame.
    s.ring(hub,Y*(spoke-.031f),Z*(spoke-.031f),.032f,ink,RUBBER,76,10);
    s.ring(hub,Y*(spoke-.065f),Z*(spoke-.065f),.019f,gold,METAL,68,7);
    s.ring(hub,Y*(spoke-.086f),Z*(spoke-.086f),.009f,velour,PAINT,64,6);
    rod(s,hub-X*.082f,hub+X*.082f,.052f,.052f,teal,STEEL,19);
    for(int j=0;j<24;j++){
        float a=tau*j/24-roll;
        s.stick(hub+X*(j%2?-.028f:.028f),hub+(Y*cs(a)+Z*sn(a))*(spoke-.074f),.0041f,ivory,METAL,5);
    }
    V bar(0,barY,z+reach);
    for(float d:{-1.f,1.f}){
       s.tube(21,7,METAL,gold,[&](float v){return mix(hub+X*(d*.058f),pivot-Y*.086f,v)+X*(.041f*d*sn(pi*v));},.021f);
       s.stick(bar+X*(.233f*d),bar+X*(.393f*d),.024f,ink,RUBBER);
       s.bead(bar+X*(.4f*d),.04f,gold,GEM,14);
       s.stick(hub+X*(.089f*d),hub+(X*.089f+Y*(.151f*cs(roll))-Z*(.151f*sn(roll)))*d,.017f,gold,METAL);
    }
    s.stick(bar-X*.245f,bar+X*.245f,.018f,gold,METAL);
    s.egg(pivot-Y*.095f,{.091f,.039f,.188f},ink,PAINT,17,9);
    s.tube(23,8,METAL,teal,[&](float u){return cubic(pivot-Y*.131f,hub+V(0,.598f,.413f),bar-Y*.38f,bar,u);},.018f);
    s.bead(bar,.032f,gold,METAL);
    Look m;m.skin=rgb(0xe69661);m.hair=rgb(0x421723);m.trousers=navy;m.boots=velour;m.shirt=teal*1.18f;
    m.beard=true;m.sleeve=.58f;m.loose=.51f;m.smile=1;m.raise=.83f;m.gaze=-.84f*S(103,138,t);
    m.blink=g(t,54,3)+g(t,91,2);m.mouth=.68f*S(59,79,t);
    float lean=.216f+.42f*duck-.189f*S(72,95,t);
    Frame f=pose(pivot,-.066f*sn(roll),lean,tilt);
    body(s,f,m);
    Frame h=f.child(pose({0,.712f,.034f},-.12f-.791f*S(80,130,t),-.81f*lean-.059f*sn(.16f*t),-.14f*tilt));
    h.x*=1.088f;h.y*=1.081f;head(s,h,m);
    {
       Local cap(s,h);
       shape(s,velour,PAINT,{{.037f,.108f,.126f},{.092f,.119f,.124f},{.147f,.086f,.093f},{.17f,.045f,.055f},{.179f,.001f,.001f}},29);
       s.ring({0,.058f,0},X*.117f,Z*.127f,.011f,gold,METAL,32);
       s.egg({0,.047f,.104f},{.104f,.011f,.082f},velour*.73f,PAINT,18,8);
       for(int i=-6;i<=6;i++){
          float a=.159f*i;
          s.bead({.121f*sn(a),.097f,.116f*cs(a)},.008f,gold,METAL,7);
       }
       s.egg({0,.122f,.117f},{.031f,.034f,.012f},gold,METAL);
       for(int i=-8;i<=8;i++){
           float a=i*.089f;
           s.tube(14,5,SILK,i%3?velour*1.34f:gold,[&](float u){
               return cubic(V(0,.164f,-.006f),V(.145f*a,.272f,.041f),
                            V(.14f*a,.368f,-.086f),V(.13f*a,.246f+.04f*cs(a*6+t*.217f),-.218f),u);
           },[&](float u){return .003f+.011f*sn(pi*u);});
       }
    }
    {
      Local coat(s,f);
      s.ring({0,.071f,.012f},X*.161f,Z*.124f,.029f,velour,CLOTH,27);
      for(float d:{-1.f,1.f}){
         s.egg({d*.172f,.485f,0},{.074f,.038f,.085f},gold,SILK,14,8);
         s.egg({d*.055f,.534f,.106f},{.053f,.028f,.036f},velour,SILK,12,7,pose({},d*.44f));
      }
      for(int i=0;i<6;i++)s.bead({0,.176f+.056f*i,.145f+.024f*sn(.57f*i)},.016f,gold,GEM,8);
    }
    for(float d:{-1.f,1.f}){
       V pedal=hub+(X*.144f+Y*(.151f*cs(roll))-Z*(.151f*sn(roll)))*d;
       s.box(pedal,{.133f,.03f,.107f},ink,RUBBER);
       V ankle=pedal+V(0,.102f,-.077f);
       V socket=pivot+V(.103f*d,0,0);
       V knee=leg(s,m,socket,ankle,{.42f*d,0,1});
       for(int i=0;i<4;i++){
           V c=mix(ankle,knee,.24f+.085f*i);
           V n=unit(knee-ankle);rod(s,c-n*.013f,c+n*.013f,.061f+i*.003f,.062f+i*.003f,i%2?gold:velour,CLOTH,16);
       }
       shoe(s,pose(ankle,.123f*d,.137f*sn(roll)*d),velour,ink);
       V grip=bar+X*(d*.321f);
       V sh=f(.183f*d,.46f,0);
       V wrist=arm(s,m,sh,grip-Z*.084f,V(d*.34f,-.36f,-.58f));
       V elbow=solve(sh,wrist,.313f,.286f,V(d*.34f,-.36f,-.58f));
       s.bead(elbow,.048f,m.skin,FACE,13);
       s.egg((wrist+grip)*.5f,{.053f,.074f,.041f},ivory,CLOTH,16,9,segment(wrist,grip,Y));
       for(int j=-2;j<2;j++){
          V o=grip+X*((j+.5f)*.021f);
          s.tube(11,6,CLOTH,ivory,[&](float u){float a=4.38f*u-1.13f;return o+Y*(.039f*cs(a))+Z*(.037f*sn(a));},.012f);
       }
       s.egg(grip-X*(.043f*d)-Y*.021f,{.024f,.029f,.032f},ivory,CLOTH,12,6);
    }
 }
};
struct Pulp {
   const Rider& r;
   static constexpr int N=16;
   float crack[N],progress,tip;
   bool loose;
   Pulp(const Rider& cyclist,bool bypass):r(cyclist),loose(bypass){
      tip=r.z+r.reach+.054f;
      // Each spring's original run is 17 cm. The break load is staggered
      // by fibre direction so the failure can travel away from the fists.
      for(int i=0;i<N;i++){
         float a=tau*(i+.5f)/N;
         float threshold=1.27f+.27f*noise(i,87);
         float run=.17f+.056f*abs(sn(a));
         float strain=sqrt(run*run+sq(pos(tip)))/run;
         crack[i]=(strain-threshold)*run/.047f;
      }
      progress=S(.148f,.641f,tip);
   }
   float rag(float a)const{
       return .295f+.023f*sn(a*7)+.028f*sn(a*19)+.012f*cs(a*31);
   }
   V stretched(V p)const{
       float x=abs(p.x),y=p.y+origin.y;
       float bend=g(x,.328f,.142f)*g(y,r.barY,.134f);
       float pole=g(max(0.f,x-.372f),0,.096f)*g(y,r.barY,.085f);
       float hump=max(1.11f*bend,pole);
       float distance=len(p);
       float broad=powf(pos(1-sq(distance/radius)),2.41f);
       float tyre=g(x,0,.085f)*g(y,spoke,.217f)*pos(r.z+.47f);
       float crown=g(x,0,.247f)*g(y,1.792f,.26f)*pos(r.z+.618f);
       float stem=g(x,0,.064f)*g(y,1.269f,.168f);
       float z=pos(tip)*(.717f*hump+.539f*broad+.427f*stem);
       return origin+p+Z*min(.517f,max(z,max(tyre,crown)));
   }
   V leaf(int i,float u,float v)const{
       auto edge=[&](int id){
          id%=N;
          return tau*(id+(.12f+.085f*sn(id*11+v*43)+.044f*sn(v*106+id*4))*sn(3+id*.91f))/N;
       };
       float a=mix(edge(i),edge(i+1)+(i==N-1?tau:0.f),u),w=mix(rag(a),radius,v);
       V flat=circle(a)*w;
       float broken=S(.12f+3.6f*v,10.8f+3.1f*v,crack[i]);
       float flutter=.146f*sn(.28f*r.t+7*i+v*5)*(.38f+.62f*g(r.t,69,19));
       float bend=broken*(.622f+.91f*noise(i,3)+.17f*cs(a*7)+flutter);
       float delta=radius-w;
       float phi=1.28f*(1-v)*bend;
       float tilt=bend+phi*.42f;
       float rot=.13f*sn(i*1.67f+.17f*r.t)*broken*(1-v);
       float rate=phi>.001f?sinf(phi*.5f)/(phi*.5f):1;
       float radial=radius-delta*cs(tilt)*rate;
       float centre=.5f*(edge(i)+edge(i+1)+(i==N-1?tau:0));
       float theta=mix(a,centre,broken*(1-v)*.81f)+rot;
       V newp=origin+circle(theta)*radial;
       newp.z=delta*sn(tilt)*rate+.09f*broken*(1-v)*sn(8*u+v*3+i);
       V old=stretched(flat);
       V p=mix(old,newp,sqrt(broken));
       p.y=max(.012f,p.y);
       if(v>.993f)p=origin+flat;
       return p;
   }
   V bib(float a,float v)const{
       V q=circle(a)*(rag(a)*v);
       V p=stretched(q);
       float follow=S(.163f,.91f,tip);
       float wave=.041f*cs(11*q.x+8*q.y+.41f*r.t);
       V cloth=r.pivot+V(q.x+.035f*sn(3*q.y+r.t*.157f),q.y*.843f+.23f,
                       .291f+.035f*sn(r.t*.093f)-q.y*.445f+wave*.73f);
       return mix(p,cloth,follow);
   }
   void paperSkin(Stage&s){
       if(loose){
         for(int j=-15;j<=15;j++){
            float x=j*.08f,h=sqrt(sq(radius)-sq(x));
            s.grid(6,32,GLASS,[&](float u,float v){
                float width=.078f;
                float offset=(u-.5f)*width;
                float lift=g(x,0,.636f)*S(-.013f,.51f,tip);
                float a=sn(.145f*r.t+j*1.24f)*.372f+lift*1.43f;
                float bend=a*sq(v);
                V p=origin+V(x+offset+sn(1.62f*r.t*.041f+j)*sq(v)*.107f,h-2*h*v*cs(bend),.029f+2*h*v*sn(bend));
                return Point(p,paper,(x+offset)/radius,(h-2*h*v)/radius);
            });
         }
         return;
       }
       for(int i=0;i<N;i++){
          auto angle=[&](float u){return tau*(i+u)/N;};
          s.grid(17,31,GLASS,[&](float u,float v){
             V p=leaf(i,u,v);
             float a=angle(u),w=mix(rag(a),radius,v);
             return Point(p,paper,cs(a)*w/radius,sn(a)*w/radius);
          });
          s.grid(17,12,GLASS,[&](float u,float v){
             float a=angle(u);
             // Match the central plug exactly to the serrated inner contour.
             auto edge=[&](int id){id%=N;return tau*(id+(.12f+.085f*sn(id*11)+.044f*sn(id*4))*sn(3+id*.91f))/N;};
             float theta=mix(edge(i),edge(i+1)+(i==N-1?tau:0.f),u);
             if(i==N-1)theta=mix(edge(i),edge(0)+tau,u);
             float w=rag(theta)*v;
             return Point(bib(theta,v),paper,cs(theta)*w/radius,sn(theta)*w/radius);
          });
          for(int n=0;n<19&&crack[i]>1;n++){
             float u=noise(i,n),v=noise(i,n+91);
             V p=leaf(i,n%2?0:u,n%2?v:0);
             V d(randpm(i,n+6),randpm(i,n+27),1);
             s.stick(p,p+d*(.022f*S(1,5,crack[i])),.0017f,paper,GLASS,4);
          }
       }
       // Loose fibres break off the strain front, each starting on the edge.
       for(int n=0;n<43;n++){
          float time=(r.t-50-noise(n,2)*13)/24;
          if(time<=0)continue;
          float a=tau*noise(n,1);V dir=circle(a);
          float vy=dir.y*(.61f+noise(n,3))+.24f;
          float rest=(vy+sqrt(sq(vy)+5.72f*(origin.y+.29f*dir.y-.011f)))/2.86f;
          time=min(time,rest);
          V p=origin+dir*(.29f+time*(.61f+noise(n,3)))+Z*(.18f+time*(1.23f+.46f*sn(n)));
          p.y=max(.011f,p.y-1.43f*sq(time)+.24f*time);
          Local paperbit(s,pose(p,time*(8+3*noise(n))*S(.011f,.081f,p.y),n+time*4*S(.011f,.081f,p.y),a));
          s.grid(4,4,GLASS,paper,1,1,[&](float u,float v){return V((u-.5f)*.063f*noise(n),.128f*(v-.5f),.015f*sn(tau*v+n));});
       }
   }
};

void stripedRing(Stage&s){
   s.grid(29,27,FLOOR,gold,1,1,[&](float u,float v){return V(23*u-11.5f,-.01f,24*v-12);});
   for(float r:{5.73f,5.82f,6.44f,6.49f}){
      s.ring({},X*r,Z*r,.032f,gold,METAL,144,6);
   }
   for(int i=0;i<56;i++){
      float a=tau*i/56;
      V p=wave(a)*10.05f;
      Frame pos=pose(p,-a-pi*.5f);
      Local wall(s,pos);
      V c=i%2?velour:navy;
      s.grid(19,9,SUEDE,c,1,1,[&](float u,float v){
          return V(1.21f*(u-.5f),6.34f*v,.074f*cs(6*pi*u+sn(4*v))+.44f*sq(v));});
      s.box({0,.287f,.277f},{1.155f,.573f,.177f},i%2?velour:teal,PAINT);
      s.box({0,.566f,.41f},{1.18f,.067f,.096f},gold,PAINT);
      for(int j=-1;j<=1;j++)s.bead({.278f*j,.58f,.437f},.043f,ivory*1.64f,LAMP,9);
      s.egg({0,.27f,.37f},{.104f,.147f,.024f},gold,METAL,11,6);
      s.stick({-.557f,.03f,.506f},{-.557f,6.63f,.592f},.039f,brass,METAL,7);
      s.bead({-.557f,2.846f,.596f},.091f,ivory*1.29f,LAMP,9);
      for(int j=0;j<3;j++){
          float y=3.45f+j*.034f;
          s.tube(12,5,METAL,gold,[&](float u){return V(1.14f*(u-.5f),y-.341f*sn(pi*u),.575f);},.017f);
      }
      s.grid(7,7,SILK,i%2?velour:paper,1,1,[&](float u,float v){
          return V(1.16f*(u-.5f)*(1-v),6.11f+2.79f*v,.42f+9.61f*v);
      });
   }
   for(float r:{radius+.014f,radius+.095f})s.ring(origin,X*r,Y*r,.033f,gold,METAL,153,7);
   s.ring(origin,X*(radius+.052f),Y*(radius+.052f),.053f,velour,PAINT,165,9);
   for(int i=0;i<64;i++){
      V p=origin+circle(i*tau/64)*(radius+.056f)+Z*.046f;
      s.bead(p,.027f,i%2?ivory*1.8f:gold,LAMP,8);
   }
   for(float d:{-1.f,1.f}){
      V p(1.365f*d,0,0);
      rod(s,p,p+Y*.314f,.221f,.119f,teal,PAINT);
      s.stick(p+Y*.187f,p+Y*1.417f,.057f,gold,METAL);
      s.bead(p+Y*1.396f,.116f,teal,PAINT);
      for(float e:{-1.f,1.f})s.stick(p+Y*.312f,p+Z*(.285f*e),.036f,velour,PAINT);
   }
}
void shot(Stage&s){
   Rider r(s.t);Pulp skin(r,s.control);float dolly=S(52,134,s.t);
   V focus(0,1.311f-.201f*dolly,pos(r.z)*S(49,88,s.t));
   V eye=focus+yaw(Z*(5.82f-1.46f*dolly),-1.064f*S(65,135,s.t))+Y*(.32f-.48f*dolly);
   s.cam=View(s.W,s.H,eye,focus,1.066f-.103f*dolly);
   Stage back(1,1,1,s.t,'z');
   r.draw(back);back.shadows(920,{.14f,1.51f,-5.79f},{0,1.38f,0},1.58f);
   back.raster<true>();
   stripedRing(s);
   r.draw(s);skin.paperSkin(s);
   s.shadows(1180,{-2.75f,4.96f,3.41f},{0,1.03f,pos(r.z)},.88f);
   Lights l;l.key=unit(V(-.44f,.74f,.48f));l.direct={1.081f,.89f,.702f};l.fill={.356f,.356f,.436f};l.rim={.69f,.44f,.17f};
   s.def=navy*.44f;
   s.develop([&](Surface a,int,int){
      V p=a.p;
      float d=len(V(p.x,0,p.z));
      float vis=s.visibility(p+a.n*.0034f,.0048f);
      V c=l.shade(a,vis);
      if(a.mat==GLASS){
         float radial=sqrt(sq(a.u)+sq(a.v));
         float angle=atan2f(a.u,a.v);
         float stripe=g(radial,.931f,.009f)+g(radial,.957f,.004f);
         float star=S(.015f,-.009f,radial-(.105f+.036f*cs(5*angle)));
         float ornament=S(-.056f,.062f,cs(32*angle))*g(radial,.873f,.022f);
         V dye=mix(paper,velour,sat(.881f*star+.87f*stripe+.46f*ornament));
         float trans=1;
         if(r.z<.09f){
            // The shadow's penumbra shrinks with distance to the moving contact.
            float blur=.014f+.23f*sat(-r.z-.41f);
            float sum=0;
            for(int i=0;i<12;i++){
               float a=i*2.39996f;
               sum+=back.visibility(p+circle(a)*(blur*sqrt((i+.5f)/12.f)),.012f);
            }
            trans=sum/12;
         }
         float texture=.973f+.075f*value(a.u*193,a.v*193)+.06f*fbm(a.u*24,a.v*26);
         float soft=.94f-.167f*radial;
         float shadow=1-.72f*(1-trans)*S(-3.61f,-.67f,r.z)*S(.07f,-.36f,r.z);
         c=dye*V(1,.973f,.968f)*((.41f+.52f*vis*pos(dot(a.n,l.key))+.22f*pos(a.n.z))*soft*texture);
         c=mix(c*V(.29f,.39f,.61f),c,shadow);
      }else if(a.mat==FLOOR){
         float track=g(p.x,0,1.76f)*g(p.z,r.z,1.942f);
         V tint=mix(V(132,66,39),V(229,163,86),.63f*sat(1-d*.12f)+.32f*track);
         c=tint*((.59f+.471f*vis)*(.86f+.25f*value(p.x*55,p.z*31)+.19f*fbm(p.x,p.z)));
         c*=1-.54f*g(p.x,.01f,.096f)*g(p.z,r.z,.232f);
      }else if(d>6.77f&&a.mat!=LAMP)c*=.434f+.264f*g(p.y,.61f,.846f);
      return c+V(5,3,6);
   });
   contact(s,.338f,.011f);
   auto soft=s.blur(s.color,s.w/284);
   for(int i=0;i<s.w*s.h;i++){
      float depth=1/max(s.z[i],.001f);
      s.color[i]=mix(s.color[i],soft[i],.81f*S(5.39f,10.11f,depth));
   }
   print(s,.19f,.281f,3.32f,.05f);
}
}

