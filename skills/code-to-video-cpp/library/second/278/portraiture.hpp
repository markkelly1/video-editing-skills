#pragma once
// Strands with attached root and tapered tip, constructed in the local skull.
template<typename Path,typename Radius>
static void filament(Lens& s,int n,Material mat,V col,Path path,Radius radius){
 int first=s.verts.size(),end=s.tri.size();
 s.verts.resize(first+2*(n+1));
 V last=s.F(path(0)),a=last,b;
 for(int i=0;i<=n;++i){
   float u=float(i)/n;
   b=i<n?s.F(path((i+1.f)/n)):a;
   V t=unit(b-last),right=unit(cross(t,s.cam.f.p-a))*radius(u);
   int j=first+2*i;
   for(int k=0;k<2;++k)s.verts[j+k]={a+right*(2.f*k-1),t,col,u,float(k)};
   if(i){s.tri.push_back({j-2,j-1,j,mat});s.tri.push_back({j,j-1,j+1,mat});}
   last=a;a=b;
 }
}
inline void Sister::lashes(float d){
 auto& A=look[d>0];
 for(int upper=0;upper<=1;++upper){
   auto line=[&](float u) {
     float x=d*(ex+A.w*(u*2-1));auto e=edges(x);
     return front(x,upper?e.top+.25f:e.bot-.24f,.16f);
   };
   if(upper)s.tube(62,6,LASH,hair*.54f,[&](float u){return line(u);},
     [&](float u){return .043f+(.29f+.28f*u)*powf(pos(sn(pi*u)),.62f);});
   // Lid rims meet the exposed globe. The lower rim catches a
   // line of light which dies as the eyes squeeze shut.
   s.grid(68,6,upper?ROUGE:TEAR,[&](float u,float v){
     float x=d*(ex+A.w*(2*u-1));auto e=edges(x);
     float h=sqrt(pos(sn(pi*u)));
     float y=upper?e.top+(.65f*v-.1f)*h:e.bot-(.91f*v-.12f)*h*A.aperture;
     V p=front(x,y,.088f+.23f*sn(v*pi)*h);
     V c=upper?hair*.41f:mix(rgb(0xbb7160),skin*.7f,v);
     return Point(p,c,u,v);
   });
   int count=upper?93:44;
   for(int k=0;k<count;k++){
     float u=.098f+.897f*(k+.54f*randpm(k,27))/count;
     V p=line(u);
     float h=(upper?7.14f:3.27f)*(.38f+.57f*sn(pi*u*.89f))*(1+.28f*randpm(k,113));
     float lateral=d*(.66f*(u-.38f)+.11f*randpm(k,75));
     float tilt=upper?(-.76f+.84f*A.aperture):-.53f;
     filament(s,6,LASH,hair*(upper?.57f:.84f),[&](float t){
       return p+V(lateral*t*h,(tilt*t+(upper?.58f:-.19f)*t*t)*h,.86f*t*h);
     },[&](float t){return (upper?.124f:.068f)*(1.15f-t);});
   }
 }
}
inline void Sister::brow(float d){
 auto& A=look[d>0];
 for(int j=0;j<290;++j){
    float u=noise(j,62,1),m=randpm(j,18),q=noise(j,89);
    auto arc=[&](float u,float v) {
      float x=13.56f+40.f*u;
      float y=19.1f+1.13f*(1-age)+A.br*(1.37f-.84f*u)+5.17f*sn(2.83f*u)-4.1f*S(.6f,1,u);
      y+=v*(.23f+2.84f*S(-.08f,.14f,u)*(1-.8f*S(.44f,.96f,u)))+.37f*sn(7*u+.74f);
      return front(d*x,y,.14f);
    };
    float dur=(.067f+.103f*q)*(.42f+.65f*S(0,.23f,u));
    float b=m-.3f,c=.33f*m+.035f+.91f*S(.48f,.1f,u);
    V a=arc(u*.898f,b),e=arc(u*.898f+dur,c);
    V p=arc(u*.898f+.48f*dur,m*.85f+.21f+.25f*q)+Z*.6f;
    V col=hair*(.43f+.84f*noise(j,98))+(age&&noise(j,18)<.022f?V(60,56,47):V());
    filament(s,5,THREAD,col,[&](float t){return mix(mix(a,p,t),mix(p,e,t),t);},
      [&](float t){return (.075f+.062f*q)*(1-.84f*t*t);});
 }
}
inline void Sister::ear(float d){
 V p(68.7f*d,-10,-3),normal=unit(V(d,0,.66f)),side=unit(V(.66f*d,0,-1));
 s.egg(p,{10,25,11},skin*.82f,SKIN2,25,17);
 s.grid(52,23,SKIN2,[&](float u,float v){
   float a=tau*u,x=cs(a)*v,y=sn(a)*v;
   float z=8+4.22f*g(v,.78f,.152f)-3*g(v,.28f,.27f)-8*S(.9f,1,v);
   return Point(p+side*(x*(13+2*y)+5*y)+Y*y*27+normal*z,mix(flush*.7f,skin,S(.15f,.88f,v)),a*12,v*19);
 },true);
 s.tube(24,7,SKIN2,skin*.89f,[&](float u){
   float a=pi*(u-.46f);return p+normal*9+side*(cs(a)*6+sn(a)*2)+Y*sn(a)*15;
 },[&](float u){return 2.46f*sn(pi*u);});
 s.egg(p+normal*9-side*3-Y*3,{3.3f,5,3},skin*.9f,SKIN2,14,8);
 if(!younger&&d<0)return;
 V stud=p+normal*10.54f-side*1.94f-Y*19.46f;
 s.egg(stud,{3.f,3.f,3.f},rgb(0xe1b765),METAL);
 s.egg(stud+Z*.84f,{2.1f,2.1f,2.1f},rgb(0xffedcb),PEARL);
 V drop=unit(V(skull.x.y,skull.y.y,skull.z.y));
 V end=stud-drop*(younger?11.1f:8.6f)+V(d*.4f*sn(f*.27f),0,.46f*sn(f*.35f));
 s.stick(stud,end,.49f,rgb(0xcb883c),METAL);
 s.egg(end,{3.2f,4.2f,3.2f},rgb(0xf9d6aa),PEARL);
}
inline void Sister::body(){
 // From trapezius over the collar, muscle follows the mastoid behind each ear.
 V base=V(younger?-105.f:105.f,-158+breath*1.67f,-19),end=skull(0,-23,-16);
 s.grid(128,37,SKIN2,[&](float u,float t){
   float a=(u-.5f)*tau;
   V x=unit(mix(X,skull.x,.86f*t)),z=unit(cross(x,end-base));
   float r=38.6f+16*sq(1-t)+2*t-4.66f*sn(pi*t);
   float scm=3.8f*g(abs(a),.43f+1.37f*t,.26f);
   V q=mix(base,end,t)+(x*sn(a)+z*cs(a)*.97f)*(r+scm+1.1f*g(abs(a),0,.35f))+z*10*S(.8f,0,t);
   return Point(q,skin*(1-.55f*S(.203f,.61f,t)),a*39,t*129);
 },true);
 V col=younger?rgb(0x712126):rgb(0x143c3f);
 V center=mix(base,end,.27f)+V(younger?-4.f:4.f,35,-4);float d=younger?-1.f:1.f;
 s.grid(153,52,CLOTH,[&](float u,float v){
   float a=tau*(u-.5f),l=sn(a)*d;
   float r=37+141*v;
   float y=-108+breath*(2.27f-.65f*v)+10.7f*sn(pi*v)-15*v-81*sq(v)+7.4f*l-18*cs(a)+5.6f*sn(a*7+3*v)*v;
   y+=13*g(abs(l),.62f,.52f)*sn(2.44f*v);
   float x=center.x+sn(a)*r,z=center.z+cs(a)*(44+60*sqrt(v))-43*l*v;
   return Point(V(x,y,z),col*(.83f+.088f*sn(a*13+3*v)+.042f*sn(a*36+v*7)),a*120,135*v);
 },true);
 s.grid(168,26,SILK,[&](float u,float v){
    float a=tau*(u-.5f),w=sn(a)*d;
    float r=47+10*sq(v)+.37f*sn(a*59+v*4)+4*sn(pi*v);
    V p=mix(base,end,.26f);
    V q=p+V(sn(a)*r,23-42*v-7*cs(a)+4*w+2*sn(a*3+v),cs(a)*r+5);
    float trim=g(v,.09f,.043f)+.31f*g(v,.163f,.026f);
    return Point(q,mix(col*(1+.09f*sn(10*v)+.1f*sn(a*42)),rgb(0xc39966),.53f*trim),56*a,36*v);
 },true);
}
// The hairline is shared with the skull stations. Clumps are woven surfaces,
// with finer flyaways attached to the same paths. Both sides have an off-centre
// part, with shorter hairs over the temple and an independent history of motion.
inline void Sister::locks(){
 auto line=[&](float a){
   float b=abs(a);
   return 60.4f-4.5f*(1-age)+2.5f*sn(3.6f*a+.6f)-7.1f*S(.27f,.9f,b)-19.f*S(.68f,1.09f,b)
             -34.3f*S(.95f,1.47f,b)-34*S(1.27f,2.5f,b)+1.06f*sn(13.5f*a)+.52f*sn(25*a);
 };
 auto scalp=[&](float a,float y,float lift){
    V q=profile(y);
    float c=cs(a),flat=.5f+.5f*c+(c>0?.11f*(1-c)*c:0);
    V n=unit(V(sn(a),.19f+.84f*S(41,105,y),c));
    return V(q.x*sn(a),y,mix(q.z,q.y,flat))+n*lift;
 };
 s.grid(207,58,HAIR,[&](float u,float v){
    float a=tau*(u-.5f),y=mix(line(a)+1.2f,109.f,v);
    return Point(scalp(a,y,-1.4f+S(0,.18f,v)*(9+3*sn(a*5+v*2))+.8f*sn(a*36-4*v)),hair*.63f,a*71,y);
 },true);
 if(!younger)s.egg({15,-17,-73},{61,44,54},hair,HAIR,56,38);
 float parting=younger?.36f:-.24f;
 auto fibreColour=[&](int j,float sheen){
    float ash=noise(j,278);
    V c=hair*(.53f+.93f*noise(j,454));
    if(ash>.976f)c=mix(c,rgb(0xdbac7e),age*.49f);
    return c*sheen;
 };
 for(float d:{-1.f,1.f}){
   // Swept roots, drawn in groups a few millimetres wide with their own lift.
   const int groups=35;
   for(int row=2;row>=0;row--)for(int group=0;group<groups;group++){
     int seed=group+331+int(d)*109+int(age)*678+row*356;
     float p=(group+.5f)/groups;
     float a0=mix(parting,d*1.36f,p);
     float width=(1.36f-parting*d)/groups;
     float fringe=(younger&&d<0?1:0)*g(p,.214f,.162f);
     float crest=(younger?16.4f:12.3f)*(1-.81f*p)+2.1f*randpm(seed,9);
     float end=1.72f+.36f*noise(seed,81);
     float sway=randpm(seed,191);
     auto path=[&](float u,float t,float loose){
       float a=a0+width*d*u;
       float y0=mix(line(a)+.58f+1.34f*sway,104.f,.43f*row);
       float phase=sn(pi*t);
       float yaw=mix(a,d*end,t*(1.14f-.14f*t));
       float h=mix(y0,-6+12.5f*sway,t*t)+crest*(1-.27f*row)*sn(t*4.94f)+2.5f*phase+(6.9f+8*row)*phase*u;
       float depth=mix(-1.9f+5.5f*row,5.97f+3*row+.67f*sn(u*6.3f)+1.13f*sn(seed+t*6)+loose+.82f*sway,S(0,.086f,t));
       h+=fringe*(6.8f*sn(6.9f*t+.68f)-2.6f)*S(0,.087f,t);
       depth+=fringe*6.3f*phase;
       return scalp(yaw,min(108.f,h),depth);
     };
     s.grid(8,39,HAIR,[&](float u,float v){
       return Point(path(u*1.63f-.82f,v,-.6f),hair*(.65f+.1f*sn(7*u+seed)),u*6,v*145);
     });
     for(int k=0;k<(row?11:27);k++){
       int j=seed*599+k;float u=randpm(j,67)*.71f;
       float radius=.057f+.12f*noise(j,65);
       float fly=noise(j,19)>.95f?6.5f*noise(j,11):0.f;
       float r=1.82f*randpm(j,91);
       filament(s,33,FIBRE,fibreColour(j,.97f),[&](float t){
          float u1=u+.096f*sn(t*13+j);
          return path(u1,t,1.27f+r+.71f*sn(t*11+j)+fly*sn(t*3))+
             V(.85f*sn(j*3+t*9),r*.78f+.57f*sn(j+11*t),.64f*sn(j*2+t*9));
       },[&](float t){return radius*(.32f+.68f*S(0,.12f,t))*(1-.47f*t*t);});
     }
   }
   // Long S-shaped waved locks over the younger sister's ear and collar.
   if(younger){
     if(d<0){
       // A fold coming out of the part blurs the line between hair and skin.
       for(int j=0;j<288;++j){
          float u=noise(j,66),row=randpm(j,9);
          float r=.057f+.106f*noise(j,43);
          float under=high(noise(j,17))*7.8f;
          V a(15+11*u+row,62+11*u,56+4*u);
          V b(-19+9*u,80+16*u-under,82+6.3f*row);
          V c(-40-10*u,41+26*u-under,70+5.9f*row);
          V t(-70-6*u+2*row,11+12*u,18+5*row);
          filament(s,35,FIBRE,fibreColour(676+j,1.1f),[&](float k){
            V p=cubic(a,b,c,t,k);
            return p+V(.76f*sn(k*9+j),2.12f*row+1.64f*sn(k*9+j)+1.7f*sn(k*3.4f+4.1f*u),1.49f*sn(j*.26f+k*7));
          },[&](float k){return r*(1-.83f*sq(k));});
       }
     }
     int num=10;
     for(int lock=0;lock<num;lock++){
       int seed=lock+121+int(d)*23;
       float m=lock/float(num-1),amp=4.12f+3.1f*noise(seed,549);
       float phase=1.12f*randpm(seed,87)+5.21f*m;
       float length=228+28*noise(seed,351),wave=12.73f+4.58f*noise(seed,431);
       auto path=[&](float u,float t,float offset){
         t=t*1.31f-.31f;float beta=phase+t*wave+1.3f*t*t;
         float end=S(.53f,1,t);
         float swing=(sn(.131f*f+3*t+phase)*.83f-g(f,90,8)*2.77f)*end;
         float x=64.5f+18.f*sn(pi*m)+7.f*t-2*t*t+amp*sn(beta)+swing;
         float y=47.f-13*m-t*length+2.7f*cs(beta)*u;
         float z=31-64*m+amp*cs(beta)+31.6f*(1-m)*end+swing*.69f;
         x+=S(.23f,.7f,t)*(2.2f-8.8f*end)+5.9f*sn(beta*.71f)*t;
         float a=.53f+beta*.29f+1.2f*sn(t*7+phase);
         float w=(1-.59f*S(.84f,1,t));
         float root=S(.073f,-.43f,t);
         x-=root*63;
         z+=root*25;
         y-=root*3.5f;
         return V(d*(x+(u*9*cs(a)-offset*sn(a))*w),y,z+(u*9*sn(a)+offset*cs(a))*w);
       };
       s.grid(23,64,HAIR,[&](float u,float t){
          float a=tau*u;
          return Point(path(sn(a),t,7.5f*cs(a)),hair*(.78f+.116f*sn(33*u)),u*53,t*length);
       },true);
       for(int k=0;k<109;k++){
          int j=seed*199+k;
          float a=tau*noise(j,1),rad=.065f+.147f*noise(j,23);
          float r=1.09f+.143f*randpm(j,38)+.26f*high(noise(j,192));
          filament(s,57,FIBRE,fibreColour(j,1),[&](float t){
             float q=a+.16f*sn(t*12+j)+.12f*sn(t*21+j*.76f);
             return path(r*sn(q),t,r*7.9f*cs(q))+V(.95f*sn(j*5+t*6),randpm(j,42)*2,1.1f*sn(j+9*t));
          },[&](float t){return rad*(1-.67f*t*t);});
       }
     }
   }
   // Flyaway sideburns and the loose strand which catches the edge of the beam.
   for(int group=0;group<6;group++){
     int seed=group+3456+int(d)*369;
     float a=(.51f+.125f*group)*d;
     float y0=line(a)-.46f;
     float length=(30+33*noise(seed,49))*(younger?1.68f:1.17f);
     V start=scalp(a,y0,-1.2f),b=scalp(a+.23f*d,y0+5.1f,11.9f);
     V c=V((58.4f+group*2.1f)*d,y0-length*.4f,52+3.2f*randpm(seed,22));
     V tip=V((63+4.6f*randpm(seed,7)+1.5f*sn(.16f*f+seed))*d,y0-length,45+11*randpm(seed,31));
     for(int k=0;k<(group%2?5:3);k++){
       int j=seed*27+k;
       float phase=randpm(j,8),r=.076f+.044f*noise(j,36);
       filament(s,26,FIBRE,fibreColour(j,1.06f),[&](float t){
          return cubic(start,b,c,tip,t)+V(d*sn(13*t+.6f*phase+group)*3.2f+phase*(2.6f+t*2),2*phase,.6f*sn(j+t*6)+phase*1.9f);
       },[&](float u){return r*(1-.89f*sq(u));});
     }
   }
 }
}
