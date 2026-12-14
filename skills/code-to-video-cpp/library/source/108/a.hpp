#pragma once
// Local tangential coordinates on a revolving LP. One revolution takes 76 frames.
namespace stylus {
constexpr float pitch=1.61f,speed=.122f,period=76*speed+6.72f,step=.014f,radius=7.91f;
enum { VINYL=20,DIAMOND,PROFILE,SCALE,DUST,SCUFF,LABEL};
float displacement(float f){return (f-42)*speed+6.72f*s(56,102,f);}
float periodic(float x){return x-period*floorf(x/period+.5f);}
float nick(float x){float t=periodic(x);return bell((t-.35f)*4.f);}
float lane(float a,float i){
  return pitch*i+.051f*sinf(a*2.96f+i*2)+.023f*sinf(a*6.616f+i*4)+.016f*sinf(a*10.33f)+.08f*nick(a);
}
float track(float a,float i){
   return -.354f+.101f*sinf(a*3.69f+.4f*i)+.062f*sinf(a*8.11f+i)+.019f*sinf(a*14.75f+2*i)
    +.15f*nick(a)+.26f*bell(periodic(a)*9)*s(1.9f,.2f,abs(i-.5f));
}
V bed(float a,float i,float v){
   float f=abs(v)*2,lip=s(.74f,.98f,f);
   float z=lane(a,i)+pitch*v+lip*(lane(a,i+copysignf(.5f,v))-lane(a,i)-copysignf(.5f*pitch,v));
   float m=sat(sqrtf(f*f+.012f)-.109f);
   float y=mix(track(a,i),.131f+.021f*sinf(a*2.21f+i+v),min(1.f,m*1.12f));
   float scratch=nick(a)*s(1.45f,.16f,abs(i+v-.48f));
   y+=scratch*(.085f*sinf(a*45+8*v)-.28f*lip);
   return {a,y,z};
}
float turn(float f){return s(43,61,f)+.045f*s(61,63,f)*expf(-max(0.f,f-63)*.17f)*sinf((f-63)*.83f);}
V pickup(float f){
  float a=displacement(f),i=turn(f),z=lane(a,i);
  float u=sat((f-40)/23.f),lift=4*u*(1-u);
  float bounce=s(62,64,f)*expf(-max(0.f,f-63)*.19f)*sq(sinf((f-63)*.59f));
  float y=track(a,i)+1.75f*lift+.35f*bounce+.26f*bell((f-117)*.4f);
  return {a,y,z};
}
void grain(Stage& A,float at,int id,V loc,float rad,float kick){
   float F=A.frame;float u=sat((F-kick)/16);float drift=(1-expf(-u*2.5f));
   float xo=(.34f+rnd(31*id)*.77f)*drift;
   float zo=bipolar(3171*id)*drift*.85f;
   V p{at+loc.x+xo,loc.y+4*u*(1-u)*(.19f+.42f*rnd(id*7)),loc.z+zo};
   float v=(p.z-lane(p.x,0))/pitch;float line=roundf(v);p.y=mix(p.y,bed(p.x,line,v-line).y+rad*.67f,s(.69f,1,u));
   p.x-=displacement(F);
   V color=mix(rgb(0x77391c),rgb(0xf5bb66),rnd(id*71));
   A.globe(DUST,8,5,[&](V q,float b,float c){V r=q*rad*(.88f+.23f*noise(q*1.8f+gray(id)));return Vertex{p+rx(3*u)*(r*V{1.16f,.81f,1}),color,r};},.67f);
}
void lint(Stage& A,float at,int layer){
   float F=A.frame;int base=layer+5;
   float X0=at-displacement(F);
   if(X0<-10||X0>10)return;
   float push=s(38,52,F);float post=F-38;
   float comb=push*(1+.16f*sinf(max(0.f,post-14)*.35f)*expf(-max(0.f,post-14)*.13f));
   float z=lane(at,0);
   for(int j=0;j<64;j++){
     unsigned id=j+127;
     float a=tau*rnd(id*9),d=.13f+.19f*rnd(18*id),size=.031f+.079f*rnd(321*id);
     grain(A,at,id,V{d*cosf(a),-.15f+.27f*rnd(id)+.54f*sq(1-d/.36f),z+d*sinf(a)},size,38+6*rnd(id));
   }
   // The snarled staple bends and rolls aside as a bundle. Free ends lag the denser core.
   for(int i=1;i<=67;i++){
     float ph=tau*rnd(i*18),sy=.44f+.97f*rnd(i*1351),tw=1.5f+2*rnd(i*531);
     V C=mix(rgb(0x9e512a),rgb(0xffdc8c),rnd(i*8915));
     float w=.005f+.009f*rnd(i);
     float t=F-37-rnd(i)*4,vel=max(0.f,t-10);
     float fall=s(0,12,t)+.17f*sinf(vel*.55f)*expf(-vel*.18f);
     A.loft(DUST,36,5,[&](float u){
       float k=ph+u*tw*tau,hd=.077f+.12f*sinf(k*.57f)+.112f*rnd(i*97);
       float lash=.67f*u*fall;
       V q{hd*cosf(k)+.11f*sinf(ph),sy*u+.108f*sinf(1.7f*k),hd*sinf(k)+.106f*cosf(ph)};
       q=rz(-1.45f*fall*u)*q;
       q.y=max(-.03f,q.y)+.17f*fall;
       q.z+=.12f*fall*sinf(i)*u;
       return Vertex{{X0+.25f*comb+q.x,q.y-.14f,z+q.z},C*(.76f+.34f*u),gray(w*(.4f+.6f*sin(pi*u)))};
     });
   }
}
void stylus(Stage&A,V tip,float t){
   float impulse=pulse(37,46,55,66,t);
   M Q=rz(.105f+.122f*impulse)*rx(-.154f-.113f*impulse);
   auto point=[&](float y){return tip+Q*Y*y;};
   V brass=rgb(0xe7ab52),steel=rgb(0xadc3c7),bronze=rgb(0x643715);
   // Four staggered facets per hour around the prismatic shank.
   int sides=12;
   vector<V> sections{{.025f,.007f,.5f},{.088f,.091f,0},{.54f,1.09f,.5f},{.555f,1.157f,.5f},{.48f,1.29f,0},{.365f,1.47f,0}};
   for(int j=0;j+1<sections.size();j++){
     A.grid(DIAMOND,sides,1,[&](float u,float v){
       V sec=sections[j+int(v)];float a=tau*(u+sec.z/sides)+.087f;
       V q{sec.x*cosf(a),sec.y,sec.x*sinf(a)};
       return Vertex{tip+Q*q,rgb(0xc6edff),q};
     },true,false,1);
   }
   A.ell(DIAMOND,point(.04f),gray(.046f),steel,Q);
   V axis=Q*Y;
   auto collar=[&](int m,float y,float r,float h,V c,float bevel=.015f){A.disc(m,point(y+.21f),axis,r,h,c,72,bevel);};
   collar(METAL,1.084f,.45f,.29f,bronze);
   collar(GOLD,1.164f,.521f,.49f,brass,.042f);
   for(int j=0;j<4;j++)A.ring(GOLD,point(1.43f+j*.057f),orient(axis),.517f,.012f,j%2?bronze:brass,72);
   for(int j=0;j<48;j++){
     float a=tau*j/48;
     V q=Q*V{cosf(a),0,sinf(a)};
     A.bar(METAL,point(1.64f)+q*.519f,point(1.8f)+q*.519f,.018f,brass,8);
   }
   collar(STEEL,1.639f,.41f,.54f,rgb(0x8a999f));
   collar(METAL,1.73f,.438f,.081f,rgb(0x252022));
   collar(GOLD,1.92f,.446f,.095f,brass);
   // Sloping cantilever and a compression spring around its suspension.
   V arm=norm(V{-.168f,.38f+impulse*.18f,-.968f});
   V pivot=point(2.32f);
   A.disc(METAL,pivot-arm*.58f,arm,.51f,10.7f,steel,64,.077f);
   A.disc(GOLD,pivot-arm*.62f,arm,.39f,.092f,brass,64);
   A.disc(METAL,pivot-arm*.631f,arm,.282f,.031f,bronze,64);
   M B=orient(arm);
   A.tube(GOLD,470,12,[&](float u){
      float a=tau*u*9.5f;
      return pivot+arm*(.47f+u*(2.4f-.55f*impulse))+B*V{.59f*cosf(a),.59f*sinf(a),0};
   },rgb(0xe3a256),.08f);
}
// Lift the local arc coordinates onto the rotating annulus.
V curve(V p){
   float r=radius+p.z,a=p.x/radius;
   return {sinf(a)*r,p.y,cosf(a)*r-radius};
}
void scan(Stage&A,float F,float a0){
   if(control)return;
   // Separate the reconstructed height profile from the untouched channel by an air gap.
   // The scale stands over already-read samples. Its last reading eases away from the contact.
   int count=725;
   vector<V> pos;
   for(int j=0;j<=count;j++)pos.push_back(pickup(F-5.f-j*.125f)-X*a0);
   auto plane=[&](V p,float v){
     float gain=1.f;
     p.z+=v*.529f*gain;
     p.y+=gain*(.86f+.12f*abs(v));
     return p;
   };
   for(int q=0;q<4;q++){
     A.grid(q<=1?PROFILE:SCALE,count,2,[&](float u,float v){
       int j=int(u*count+.5f);V a=pos[j];
       V p=plane(a,q<2?v-.5f:q==2?-.5f:.5f);
       float slope=q<=1?q:v;
       p.y-=.055f*slope*s(0,.42f,-p.x);
       return Vertex{p,rgb(0xf6993b),V{v,p.y,p.x+a0}};
     });
   }
   for(float side:{-.5f,0.f,.5f}){
      A.tube(BRIGHT,count,6,[&](float u){return plane(pos[int(u*count+.5f)],side);},
        side==0?V{362,236,104}:V{238,176,69},side==0?.014f:.009f);
   }
   // Sample comb, one vertical for every two frames, follows both lateral and vertical motion.
   for(int i=int(F)-5;i>int(F)-70;i--){
      if(i%2)continue;
      V p=pickup(i)-X*a0;V b=plane(p,0);
      V foot=p; float turnNow=turn(i),line=roundf(turnNow);
      foot.y=bed(displacement(i),line,turnNow-line).y;
      float k=s(.23f,.52f,-p.x)*s(7.81f,6.8f,-p.x);
      if(k<.001f)continue;
      A.bar(BRIGHT,foot,b,.0115f*k,V{295,163,63},6);
      A.ell(BRIGHT,foot+Y*.027f,gray(.032f*k),V{292,177,79},{},7);
      A.bar(BRIGHT,plane(p,-.5f),plane(p,.5f),.013f*k,V{395,202,49},6);
      A.ell(BRIGHT,b+Y*.015f,gray(.026f*k),V{345,253,122},{},7);
   }
}
void label(Stage& A,float a0){
   V origin=Z*(-radius);
   A.disc(LABEL,origin-Y*.41f,Y,4.032f,.62f,rgb(0x9f2730),132,.043f);
   for(float r:{3.22f,3.38f,3.85f,3.91f,1.21f}){
     A.ring(GOLD,origin+Y*.215f,orient(Y),r,.012f,rgb(0xe7ad53),144,6);
   }
   A.disc(METAL,origin+Y*.15f,Y,.83f,.241f,rgb(0x473224),76);
   A.disc(STEEL,origin+Y*.26f,Y,.31f,.61f,rgb(0x9fa39a),64);
}
void record(Stage&A){
   float f=A.frame,a0=displacement(f);
   V tip=pickup(f)-X*a0;
   float t=f/143,move=s(35,68,f);
   float wide=pulse(64,68,77,108,f);
   V center{.42f-.37f*move,.66f+.17f*wide,.94f*move+.36f*tip.z-.74f*wide};
   V eye=center+V{3.91f-.87f*t-2.14f*wide,5.24f+2.6f*wide,5.86f-.77f*wide};
   A.view(eye,center,6.75f-.56f*s(0,37,f)+4.71f*wide,tip+Y*.65f,34-10*wide,-.082f-.039f*t);
   A.keep=1.41f+1.04f*wide;
   bool jump=f>=39.5f&&f<69.5f;
   if(jump){
      center=V{0,1.13f,.762f};
      eye=center+V{7.84f,1.38f,.84f};
      A.view(eye,center,6.24f,tip+Y*.4f,51,.021f);
      A.keep=.42f;
   }
   A.sun({-.43f,.77f,.38f},center,10.8f);
   A.bounceTint={.26f,.73f,1};A.lampTint={1,.75f,.48f};
   A.vignette=.57f;A.bloom=.13f;
   int start=int(floorf((a0-15)/.038f)),finish=int(ceilf((a0+15)/.038f));
   for(int line=-2;line<=5;line++){
     int W=abs(line)<=2?25:12;
     A.grid(VINYL,finish-start,W,[&](float u,float v){
       float a=.038f*roundf(mix(float(start),float(finish),u));V p=bed(a,line,v-.5f);
       p.x-=a0;return Vertex{p,rgb(0x102439),{a,v,line+v}};
     });
   }
   // Small, stable chips, short filings and scraps lodged on the ridges.
   for(int j=4;j<1250;j++){
     float a=rnd(j*1273)*39-8; if(abs(a-a0)>9)continue;
     int line=int(rnd(j*1223)*8)-4;
     V p=bed(a,line,.48f*bipolar(j*23))-X*a0;
     float radius=.004f+.034f*pow4(rnd(j*33));
     A.ell(DUST,p,V{1,.93f,.76f}*radius,mix(rgb(0x37454d),rgb(0xd5c2a4),rnd(j*22)),{},7,.33f);
   }
   for(int k=0;k<3;k++){
     lint(A,period*k,k);
     for(int j=0;j<14;j++){
       float u=.21f+.25f*rnd(j*971);
       A.tube(SCUFF,23,5,[&](float t){
         float a=period*k+u+.054f*t;
         V p=bed(a,0,.28f+.22f*t);p.y+=.01f;return p-X*a0;
       },rgb(0x8e754d),.009f,.003f);
     }
   }
   // The end-on impact insert shows the specimen without the registered depth readout.
   if(!jump)scan(A,f,a0);
   for(auto& v:A.verts){
     float angle=v.p.x/radius;
     v.n=ry(angle)*v.n;v.p=curve(v.p);
   }
   label(A,a0);
   stylus(A,tip,f);
   A.expose([&](Hit h){
     auto [m,p,n,v,c,q,z,x,y]=h;
     float nv=sat(dot(n,v)),fres=pow4(1-nv);
     V ans;
     if(m==VINYL){
       float l=q.z;
       float grooves=noise2(q.x*1.5f,l*245)+.41f*noise2(q.x*11,l*393);
       n=norm(n+V{.015f*grooves,.052f*grooves,.052f*grooves});
       V r=reflect(-v,n);
       float shine=pow8(sat(1-.92f*abs(r.x+.45f*r.z-.10f)));
       float stripe=pow4(sat(1-2*abs(r.x-.36f*r.z-.49f)));
       float shade=A.shade(p,n);
       float ao=A.ao(x,y,n,z);
       float rim=s(.36f,.5f,abs(q.y-.5f));
       V prismatic=mix(V{.15f,.63f,1.1f},rainbow(.47f+.37f*r.x+.15f*r.z),.39f);
       V cold=prismatic*((119+36*sinf(p.x*.77f))*shine+45*rim+27*pow4(abs(n.z))+4.f*grooves);
       V gold=V{1,.7f,.35f}*(stripe*101+16*rim*sat(dot(n,A.lamp)));
       V pickupGlow=V{1,.36f,.09f}*(88*bell(len(p-tip)/.63f));
       ans=(c*(.39f+.51f*abs(n.z))+cold+gold+pickupGlow+gray(53*fres))*(ao*(.41f+.59f*shade)*(.95f+.17f*grooves));
     }else if(m==DIAMOND){
       V r=reflect(-v,n),b=reflect(r,norm(V{-.7f*q.x,.2f,-.7f*q.z}));
       float fract=.46f+.33f*sinf(14.f*n.x+31.f*n.y+17.f*n.z);
       V flame=V{1,.52f,.15f}*(222*bell((q.y-.15f)*3));
       ans=V{19,64,101}+A.studioWindow(r,.015f)*139+
         (A.studioWindow(b,.023f)+V{.32f,.61f,.84f})*(159*fract)+flame+gray(105*fres);
     }else if(m==DUST){
       float occ=A.ao(x,y,n,z),light=A.shade(p,n);
       ans=c*(.49f+.59f*sat(dot(n,A.lamp))*light+.62f*fres)*(.52f+.48f*occ)+V{31,10,2};
     }else if(m==PROFILE||m==SCALE){
       float rulings=s(.35f,.49f,abs(frac(q.z*6.47f)-.5f));
       float lines=s(.38f,.5f,abs(frac(q.y*12)-.5f));
       float ridges=m==PROFILE?.29f:.36f;
       ans=(c*(.41f+.23f*rulings+.16f*lines+.78f*sat(dot(n,A.lamp)))+V{61,7,2})*ridges+gray(28*fres);
     }else if(m==LABEL){
       float fibre=noise2(q.x*80,q.y*80)+.64f*noise2(q.x*9,q.y*9);
       ans=c*(.86f+.083f*fibre+.04f*sinf(71*len(q)));
     }else ans=A.surface(h,.078f);
     return mix(ans,V{33,55,73},s(jump?.28f:1.4f,jump?3.1f:8.f,z-A.focus)*(jump?.92f:.68f));
   },[&](int x,int y){return mix(rgb(0x0e1c2d),rgb(0x7397aa),sat(2.f*y/A.h));});
   A.develop();
}
}
void shoot_a(Stage&A){
 float f=A.frame,b=pulse(54,68,92,106,f)*.083f;
 if(b>.00001f){
   A.frame=f-b;stylus::record(A);vector<V> early=A.image;
   A.reset();A.frame=f+b;stylus::record(A);
   for(int i=0;i<int(early.size());i++)A.image[i]=mix(early[i],A.image[i],.5f);
   A.frame=f;
 }else stylus::record(A);
 A.write();
}
