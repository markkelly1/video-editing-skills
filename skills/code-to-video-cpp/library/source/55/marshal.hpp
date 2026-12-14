#pragma once
namespace marshal {
using namespace cast;
const V basalt=rgb(0x102031),storm=rgb(0x213a52),hull=rgb(0xc5e0ed),petrol=rgb(0x126171),stripe=rgb(0xec913a),steel=rgb(0x8597ae),carbon=rgb(0x0a1321),tape=rgb(0xe9ffc2),kit=rgb(0xed5622);
const V sodium(590,311,121),arc(363,614,813),signalRed(818,53,17);
struct Parking{
   float t,rollIn,dip,shake,distance;
   Frame plane;
   Parking(float frame):t(frame){
       float u=lin(-24,122,t);
       rollIn=1-smooth(u);
       dip=.28f*g(t,117,5.23f)-.031f*g(t,127,5.2f)+.062f*S(109,121,t);
       shake=(1-S(96,121,t))*.013f*sn(t*.37f);
       distance=5.48f+31.7f*rollIn;
       // Compress the forward strut about the main gear.
       plane=pose({5.148f*sq(rollIn),3.39f-dip+shake,-distance},-.296f*rollIn,dip/15.f,.011f*sn(.067f*t)*rollIn);
   }
};
// A double curvature radome. Index nose panels by meridian and circumference,
// so all the seams and the six pieces of cockpit glass share the same curves.
V bow(float angle,float v,float delta=0){
   float r=sn(v)*(2.216f+delta);
   return {r*sn(angle),r*cs(angle)-.429f*cs(v),-5.53f+(5.53f+delta)*cs(v)};
}
void cockpit(Stage&s){
   s.grid(118,52,CREAM,[&](float u,float v){
      float a=(u-.5f)*tau,l=v*pi*.5f;
      return Point(bow(a,l),hull,a,l);
   },true);
   for(float v:{.409f,1.568f}){
      s.tube(112,5,STEEL,steel*.686f,[&](float u){return bow(u*tau,v,.001f);},.0095f);
   }
   for(float d:{-1.f,1.f}){
      auto wind=[&](float x,float y,float lift){
          float a=.021f+1.055f*x;
          float l=.033f*S(0,.31f,x)-.025f*S(.37f,.86f,x);
          float v=.529f+sq(x)*.648f+l+mix(.0f,.313f-.081f*sq(x),y);
          return bow(a*d,v,lift);
      };
      float div[]={.0f,.382f,.732f,1.f};
      for(int i=0;i<3;i++){
         for(int k=0;k<3;k++){
            float inset=k*.012f;
            s.grid(16,9,k==0?RUBBER:k==1?METAL:GLASS,[&](float u,float v){
               float x=mix(div[i]+inset,div[i+1]-inset,u),y=mix(2.42f*inset,1-2.42f*inset,v);
               V c=k==0?carbon:k==1?steel:mix(rgb(0x0b1e2e),rgb(0x4b9ab1),pow4(y))*(1-.35f*x);
               return Point(wind(x,y,.017f+.011f*k),c,u,v);
            });
         }
      }
      // Park the wiper arms across the lower corners.
      V a=wind(.34f,-.048f,.057f),b=wind(.151f,.23f,.068f);
      s.stick(a,b,.017f,carbon,STEEL);
      s.tube(18,5,RUBBER,carbon,[&](float u){return wind(.035f+.257f*u,.29f-.134f*u,.062f);},.013f);
      s.bead(a,.031f,carbon,METAL);
      for(int i=0;i<4;i++){
         V p=bow(d*(1.16f+.118f*i),.79f,.027f);
         rod(s,p,p+V(0,-.011f,.184f),.026f,.009f,steel,METAL,9);
      }
      // Upper windows just behind the flight deck.
      for(int i=0;i<36;i++){
         V p(d*2.11f,.61f,-7.53f-i*.792f);
         s.egg(p,{.087f,.224f,.162f},basalt,GLASS,13,8);
         s.egg(p+X*(.014f*d),{.093f,.164f,.125f},noise(i)>.6f?sodium*.372f:storm,GLASS,11,7);
      }
   }
   s.grid(87,30,CREAM,[&](float u,float v){
      float a=(u-.5f)*tau,r=2.216f*(1-.953f*S(.685f,1,v));
      return Point(V(sn(a)*r,cs(a)*r+S(.691f,.98f,v),-5.53f-v*37),hull,a,pi*.5f+v*6);
   },true);
   s.grid(16,16,PAINT,petrol,1,1,[&](float u,float v){
      return V(.122f*sn(pi*u)*(1-.218f*v),2.191f+6.118f*v,-32.31f-v*6.181f-u*mix(9.f,2.893f,v));
   });
}
void wing(Stage&s,float d){
   for(float k:{-1.f,1.f}){
      s.grid(21,16,PAINT,hull,1,1,[&](float u,float v){
         float h=sn(v*pi)*(.389f-.272f*u);
         return V(d*mix(1.4f,18.6f,u),-.844f+2.06f*u+k*h,-9.196f-9.784f*u-v*(7.650f-u*5.756f));
      });
   }
   auto swept=[&](float x){return V(d*mix(1.4f,18.6f,x),-.844f+2.06f*x,-9.196f-9.784f*x);};
   rod(s,swept(0),swept(1),.126f,.035f,steel,METAL,15);
   V tip=swept(1);
   s.grid(9,11,PAINT,petrol,1,1,[&](float u,float v){
       return tip+V(d*.758f*v,1.82f*sq(v),-u*mix(1.97f,.561f,v)-1.836f*v);
   });
   s.bead(tip,.115f,d<0?V(41,796,534):signalRed,LAMP,12);
   s.bead(swept(.097f)+Z*.126f,.132f,arc*1.26f,LAMP,12);
   s.bead(swept(.131f)+Z*.106f,.118f,sodium*1.026f,LAMP,12);
   for(float q:{.26f,.377f,.693f,.82f}){
       V a=swept(q);
       rod(s,a+V(0,0,-1.86f),a+V(0,-.153f,-8.49f+q*4.9f),.136f,.063f,steel,STEEL,10);
   }
}
void engine(Stage&s,float d,float t){
    Local e(s,pose({6.362f*d,-1.561f,-8.791f},d*.017f));
    
    // Rolled nacelle lip transitioning to its own dark inner wall.
    {
       Local n(s,segment({},-Z,Y));
       shape(s,petrol,PAINT,{{0,1.313f,1.313f},{.066f,1.353f,1.353f},{.393f,1.393f,1.393f},
         {1.22f,1.402f,1.402f},{2.89f,1.272f,1.261f},{4.12f,.932f,.927f},
         {4.96f,.773f,.732f}},63);
       shape(s,steel,METAL,{{.324f,1.412f,1.407f},{.071f,1.378f,1.385f},{-.039f,1.325f,1.325f},
         {-.064f,1.282f,1.282f},{-.035f,1.213f,1.213f},{.034f,1.172f,1.172f},{.221f,1.133f,1.136f}},79);
       shape(s,carbon,RUBBER,{{.204f,1.153f,1.153f},{.769f,1.111f,1.111f},{1.039f,1.103f,1.103f},
         {1.11f,.0f,.0f}},64);
    }
    s.ring(Z*-.42f,X*1.409f,Y*1.407f,.036f,stripe,PAINT,58,6);
    s.box({0,1.268f,-2.756f},{.469f,.677f,3.028f},hull,STEEL);
    for(int i=0;i<28;i++){
       s.grid(9,4,STEEL,[&](float u,float v){
           float a=tau*(i+v*1.013f)/28+.409f*sq(u)-.274f*u+.063f*t;
           return Point(circle(a)*(.189f+.944f*u)+Z*(-.736f-.215f*v+.077f*u),steel*(.209f+.271f*pow8(1-v)),u,v);
       });
    }
    s.egg(-Z*.723f,{.265f,.265f,.449f},basalt,PAINT,26,13);
    s.tube(26,6,PAINT,hull,[&](float u){
        return circle(5.912f*u+t*.063f)*(.261f*u)+Z*(-.723f+.448f*sqrt(1-u*u));
    },.019f);
}
void bogie(Stage&s,Parking b,float x,float z,float radius,float col){
   V hub=b.plane(x,0,z);
   hub.y=radius;
   V top=b.plane(x,-1.1f,z-.23f);
   rod(s,top,hub,col,col*.73f,steel,METAL,14);
   rod(s,mix(top,hub,.33f),mix(top,hub,.74f),col*1.37f,col*1.13f,storm,STEEL);
   for(float d:{-1.f,1.f}){
       V p=hub+X*(d*.285f);
       V brace=top+V(d*.38f,-.33f,-.026f);
       rod(s,brace,mix(hub,top,.419f),.046f,.046f,steel,METAL,10);
       {
          Local l(s,segment(p,p+X,Y));
          shape(s,carbon,RUBBER,{{-.158f,.061f,.061f},{-.154f,.754f*radius,.754f*radius},
            {-.131f,.886f*radius,.886f*radius},{-.09f,radius,radius},{.09f,radius,radius},
            {.131f,.886f*radius,.886f*radius},{.154f,.754f*radius,.754f*radius},{.158f,.058f,.058f}},26);
          for(int i=-1;i<=1;i++)s.ring(Y*(i*.06f),X*(radius-.014f),Z*(radius-.014f),.016f,rgb(0x364050),RUBBER,25,5);
       }
       rod(s,p-X*.163f,p+X*.163f,radius*.46f,radius*.46f,steel,STEEL,15);
       if(x==0)s.bead(hub+V(.183f*d,.561f,.191f),.071f,arc,LAMP,10);
   }
}
void jet(Stage&s,Parking b){
   {
     Local l(s,b.plane);
     cockpit(s);
     for(float d:{-1.f,1.f}){wing(s,d);engine(s,d,b.t);}
     s.bead({0,-2.226f,-12.901f},.103f,signalRed*(.34f+2.63f*pow16(pos(sn(.255f*b.t)))),LAMP);
   }
   bogie(s,b,0,-3.69f,.362f,.115f);
   for(float d:{-1.f,1.f})bogie(s,b,3.893f*d,-13.791f,.492f,.19f);
}

struct Baton{
   V joint,forearm,wrist,grip,axis,foot,tip,colour;
};
struct Signal{
   float t,lean,up,settle;
   Frame torso;
   Signal(float frame):t(frame){
      up=S(74,100,t);
      settle=S(122,144,t);
      lean=.061f*sn(.123f*t)*(.92f-.75f*up);
      torso=pose({lean,.907f+.021f*cs(.173f*t)-.042f*settle,.004f},
                 pi+.151f*sn(.053f*t)*(1-up),-.031f+.064f*cs(.118f*t),lean*1.14f);
   }
   Baton baton(float d)const{
      // A lead of three frames in the early signals vanishes on the final X.
      float u=t+(1-up)*d*1.614f;
      float a=cue(u,{{-39,.84f},{-6,-1.02f},{16,.92f},{36,-.62f},{57,1.23f},
                      {77,-.69f},{101,1.419f},{121,1.444f},{146,1.435f}});
      float e=cue(u,{{-39,1.42f},{-3,-1.2f},{19,1.46f},{39,-.82f},{62,1.622f},
                      {79,-.747f},{104,2.349f},{123,2.387f},{146,2.56f}});
      V sh=torso(-.178f*d,.464f,0);
      V w=sh+unit(V(d*cs(a),sn(a),-.215f-.134f*sn(.146f*t)+d*.226f*up))*(.568f-.038f*sn(a*2+.57f));
      V pole(d*.86f,-.71f,.73f);
      w=limit(sh,w,.597f);
      V elbow=solve(sh,w,.313f,.286f,pole);
      V hand=unit(w-elbow),axis=unit(V(d*cs(e),sn(e),-.117f+.107f*cs(.159f*u)));
      V grip=w+.069f*hand;
      V c=d<0?V(522,111,19):V(551,58,17);
      return {sh,elbow,w,grip,axis,grip+.113f*axis,grip+.744f*axis,c};
   }
};
void marshalModel(Stage&s,Signal act){
    Look m;m.skin=rgb(0x9a6441);m.shirt=storm;m.trousers=storm*.87f;m.boots=carbon;
    m.hair=carbon;m.sleeve=1;m.mitt=true;m.loose=1.23f;m.hat=true;
    body(s,act.torso,m);
    {
       Local l(s,act.torso);
       shape(s,kit,CLOTH,{{-.071f,.177f,.132f},{-.036f,.189f,.153f},{.137f,.188f,.154f},
          {.231f,.198f,.149f,.014f},{.359f,.196f,.146f,.021f},{.446f,.202f,.122f,.009f},
          {.496f,.187f,.091f},{.531f,.141f,.083f},{.552f,.081f,.076f}},28,.033f);
       for(int i=0;i<2;i++){
          float h=.002f+i*.136f;
          shape(s,tape,GEM,{{h,.193f,.161f},{h+.058f,.193f,.161f}},33,.019f);
          s.ring(Y*(h+.046f),X*.196f,Z*.163f,.007f,hull,PAINT,25,5);
       }
       static const V path[]={V(.098f,.181f,-.138f),V(.113f,.286f,-.121f),V(.115f,.39f,-.114f),V(.123f,.476f,-.089f),
                            V(.119f,.526f,-.065f),V(.121f,.542f,.003f),V(.128f,.51f,.082f)};
       for(float d:{-1.f,1.f}){
          s.grid(6,6,GEM,tape,1,1,[&](float u,float v){
              V p=path[int(6*v+.5f)];p.x+=.052f*(u-.5f);p.z+=.02f*(u-.5f);p.x*=d;return p;
          });
          s.tube(16,7,CLOTH,tape,[&](float u){return V(d*(.023f+.095f*u),.216f+.065f*u,-.144f+.026f*u);},.018f);
       }
       s.ring(Y*.545f,X*.117f,Z*.117f,.032f,carbon,RUBBER,28);
       s.box({.141f,.133f,-.146f},{.083f,.159f,.046f},carbon,RUBBER);
       s.stick({.166f,.186f,-.148f},{.18f,.324f,-.177f},.008f,carbon,RUBBER);
       s.bead({.121f,.19f,-.174f},.006f,signalRed,LAMP);
    }
    Frame skull=act.torso.child(pose({0,.701f,.008f},.264f*cs(.06f*act.t)*(1-act.up),-.047f-.10f*act.up+.187f*act.settle));
    head(s,skull,m,0);
    {
       Local l(s,skull);
       s.tube(32,6,STEEL,carbon,[&](float v){return V(.149f*cs(v*pi),.183f*sn(v*pi)-.013f,-.034f);},.016f);
       for(float d:{-1.f,1.f}){
          s.egg({.123f*d,-.009f,-.012f},{.038f,.078f,.062f},carbon,RUBBER,18,8);
          s.egg({.145f*d,-.009f,-.012f},{.036f,.068f,.056f},stripe,PAINT,17,9);
       }
    }
    for(float d:{-1.f,1.f}){
       V hip=act.torso(-d*.091f,0,0),foot(d*.292f,.089f,-d*.123f);
       V k=leg(s,m,hip,foot,V(d*.51f,0,-1));
       shoe(s,pose(foot,pi-d*.264f),carbon);
       for(float v:{.58f,.714f}){
          V p=mix(k,foot,v);
          rod(s,p,p+unit(foot-k)*.041f,.093f,.092f,tape,GEM);
       }
       Baton b=act.baton(d);
       V w=arm(s,m,b.joint,b.wrist,V(d*.86f,-.71f,.73f));
       V v=unit(b.forearm-w);
       rod(s,w+v*.08f,w+v*.133f,.064f,.075f,kit,PAINT);
       rod(s,w+v*.139f,w+v*.171f,.078f,.079f,tape,GEM);
       rod(s,b.grip-b.axis*.14f,b.foot,.026f,.035f,carbon,RUBBER);
       palm(s,w,-v,unit(cross(v,b.axis)+Z*.24f),-d,m,.96f,.072f);
       rod(s,b.foot-b.axis*.021f,b.foot,.042f,.038f,steel,METAL,13);
       rod(s,b.foot,b.tip,.031f,.024f,b.colour,LAMP,17);
       s.bead(b.tip,.026f,b.colour,LAMP,10);
       for(float q:{.021f,.141f,.78f,.909f,.97f}){
          V p=mix(b.foot,b.tip,q);
          rod(s,p,p+b.axis*.012f,.033f,.033f,ivory*1.41f,LIGHT,11);
       }
    }
}
void apron(Stage&s,float t){
   // Receding blue edge lights, warm runway thresholds and the arrival building.
   for(float d:{-1.f,1.f}){
      for(int i=0;i<20;i++){
         V p(d*6.089f,.076f,2.412f-4.426f*i);
         s.stick(p-Y*.084f,p,.063f,carbon,RUBBER);
         s.bead(p,.057f,V(38,316,713),LAMP,8);
         p.x=d*9.681f;
         s.bead(p,.063f,sodium*.726f,LAMP,8);
      }
      for(int i=0;i<9;i++){
         V p(d*(18.022f+noise(i)*8.413f),0,-22.531f-i*8.491f);
         rod(s,p,p+Y*7.764f,.127f,.063f,steel,STEEL,8);
         for(int j=-1;j<=1;j++)s.bead(p+V(.264f*j,7.773f,0),.114f,i%2?arc:sodium,LAMP,9);
      }
   }
   for(int i=-13;i<=13;i++){
       float height=4.251f+5.496f*noise(i);
       V p(7.132f*i,height*.5f,-60.61f+7.654f*noise(i,1));
       s.box(p,{7.33f,height,8.258f},basalt,WALL);
       for(int j=0;j<7;j++)for(int q=0;q<2;q++){
          V c=noise(i,j,q)>.61f?sodium*.69f:arc*.47f;
          V pane=p+V(.934f*(j-3),q*1.061f-.88f,4.269f);
          s.box(pane,{.812f,.549f,.173f},c*(.127f+.315f*noise(q,i,j)),LAMP);
          s.box(pane+Z*.098f,{.067f,.592f,.051f},steel,STEEL);
       }
       s.bead(p+V(0,.5f*height+.091f,4.294f),.129f,signalRed*.57f,LAMP);
       s.box(p+V(0,.5f*height,4.15f),{7.38f,.171f,1.051f},storm,STEEL);
       s.stick(p+V(-3.f,-height*.5f,4.36f),p+V(-2.f,height*.5f,4.36f),.083f,steel,STEEL,7);
   }
   {
      Local l(s,pose({-24.431f,0,-42.837f}));
      rod(s,{},Y*10.04f,1.39f,.99f,storm,STEEL);
      shape(s,steel,STEEL,{{9.158f,1.107f,1.107f},{10.06f,2.61f,2.61f},{10.363f,2.522f,2.522f}},12);
      shape(s,arc*.23f,LAMP,{{10.323f,2.39f,2.39f},{11.719f,2.681f,2.681f}},12);
      shape(s,basalt,METAL,{{11.674f,2.82f,2.82f},{12.068f,2.82f,2.82f},{12.276f,.201f,.201f}},12);
      for(int i=0;i<12;i++)s.stick(wave(tau*i/12)*2.42f+Y*10.144f,wave(tau*i/12)*2.722f+Y*11.888f,.08f,steel,STEEL);
      s.stick(Y*11.639f,Y*14.46f,.086f,steel,METAL);
      s.bead(Y*14.46f,.13f,signalRed*(.37f+.64f*pow8(pos(sn(t*.209f)))),LAMP);
   }
   for(int i=1;i<17;i++){
      V p(0,.012f,-2.821f*i);
      s.bead(p,.048f,V(136,601,391),LAMP,8);
   }
}


// Deposit one projected cylindrical lamp at a time. At each sample the
// longitudinal coordinate carries the pattern of five ferrules. Reciprocal
// depth keeps the lamp behind whatever the shorter foreground exposure saw.
struct Shutter{
   Stage&s;
   View view;
   vector<V> energy;
   bool mirror;
   Shutter(Stage&scene,bool reflection):s(scene),view(s.cam),energy(s.w*s.h),mirror(reflection){
       view.lens/=s.ss;view.w2/=s.ss;view.h2/=s.ss;
   }
   void capsule(Baton b,float power){
       if(mirror){b.foot.y*=-1;b.tip.y*=-1;}
       V p=view.screen(b.foot),q=view.screen(b.tip);
       float r=view.lens*max(p.z,q.z)*.034f+1;
       if(max(p.y,q.y)<-r||min(p.y,q.y)>s.h+r)return;
       bool steep=abs(q.y-p.y)>abs(q.x-p.x);
       if(steep){std::swap(p.x,p.y);std::swap(q.x,q.y);}
       if(abs(q.x-p.x)<1.e-4f)return;
       V d=q-p;
       float inv=1/max(.001f,d.x*d.x+d.y*d.y);
       int w=steep?s.h:s.w,h=steep?s.w:s.h;
       for(int x=max(0,int(min(p.x,q.x)-r));x<min(w,int(max(p.x,q.x)+r)+1);x++){
          float dx=x+.5f-p.x;
          float ymid=p.y+d.y*sat(dx/d.x);
          for(int y=max(0,int(ymid-1.48f*r));y<min(h,int(ymid+1.48f*r)+1);y++){
             float dy=y+.5f-p.y,u=sat((dx*d.x+dy*d.y)*inv);
             int i=steep?x*s.w+y:y*s.w+x;
             float z=p.z+u*d.z;
             if(s.z[i]>z+sq(z)*.041f)continue;
             float v=q.z*u/z;
             float radius=view.lens*z*mix(.031f,.024f,v);
             float dist=sqrt(sq(dx-u*d.x)+sq(dy-u*d.y));
             float coverage=sat(radius+.56f-dist);
             if(coverage<=0)continue;
             float glass=1.17f-.59f*sq(dist/max(1.f,radius));
             float bright=1.87f*g(v,.972f,.028f)+.531f*g(v,.878f,.021f)+.8f*g(v,.795f,.014f)+1.156f*g(v,.035f,.031f);
             V tint=b.colour*V(1,.469f,.34f)*(glass+.47f*sq(sn(v*22)))+V(427,153,22)*bright;
             energy[i]+=tint*(coverage*power);
          }
       }
   }
   void integrate(float t){
      if(s.control)return;
      int n=max(184,int(.553f*s.w));
      float width=26.f;
      for(int i=0;i<n;i++){
         float v=(i+.5f)/n;
         Signal f(t-v*width);
         float gate=(1-v*.79f)*S(1,.828f,v)*width/n*.652f;
         capsule(f.baton(-1),gate);
         capsule(f.baton(1),gate);
      }
      for(int i=0;i<s.w*s.h;i++){
         V e=energy[i];
         float rolloff=1/(1+e.x/849.f);
         energy[i]=e*V(rolloff,rolloff*.86f+.14f,rolloff);
      }
      auto glow=s.blur(energy,s.w/84,2);
      for(int i=0;i<s.w*s.h;i++)s.color[i]+=energy[i]+glow[i]*.586f;
   }
};
void shot(Stage&s){
   float t=s.t;
   Signal action(t);Parking b(t);
   float push=S(-12,142,t);
   V eye(.637f-.612f*push,1.643f+.088f*push,7.394f-.279f*push);
   V focus(-.011f*push,1.356f+.169f*push,0);
   float focal=.947f+.082f*push;
   s.cam=View(s.W,s.H,eye,focus,focal);
   s.def=rgb(0x13283a);
   marshalModel(s,action);jet(s,b);apron(s,t);
   Stage mirror(s.w,s.h,1,t,'c');
   mirror.cam=View(s.w,s.h,eye,focus,focal);mirror.def=s.def;
   mirror.verts=s.verts;mirror.tri=s.tri;
   for(auto&v:mirror.verts){v.p.y*=-1;v.n.y*=-1;}
   Lights l;l.key=unit(V(-.534f,.82f,.351f));
   l.direct={.471f,.79f,.891f};l.fill={.161f,.241f,.314f};l.bounce={.073f,.049f,.036f};
   l.rim={.29f,.63f,.791f};
   Baton left=action.baton(-1),right=action.baton(1);
   auto shade=[&](Surface a,bool refl){
      if(refl){a.p.y*=-1;a.n.y*=-1;a.view.y*=-1;}
      float fog=S(-3,-69,a.p.z)*.743f;
      if(a.mat==LAMP||a.mat==LIGHT||a.mat==GLINT)return a.c*(1-.399f*fog);
      V jp=b.plane.inverse(a.p);
      if(a.mat==CREAM){
         float x=jp.y-.095f*sn(jp.z*.56f)+.13f*jp.z/(1+abs(jp.z)*.18f);
         a.c=mix(petrol,hull,S(-1.044f,-1.016f,x));
         a.c=a.c*mix(V(.60f,.76f,.933f),white,S(-.51f,1.43f,jp.y));
         if(x>-.994f&&x<-.882f)a.c=stripe;
         if(x>.618f&&x<.696f&&jp.z<-4.19f)a.c=petrol;
         float seam=abs(frac(a.u*6.373f)-.5f);
         a.c*=1-.083f*S(.011f,.0f,seam);
         float rivets=abs(frac(a.v*4.76f)-.5f);
         a.c*=1-.117f*S(.013f,.0f,rivets);
      }
      if(a.mat==GEM)return a.c*V(.992f,1.068f,.872f);
      V col=l.shade(a,1.f);
      if(a.mat==GLASS)col*=.381f;
      if(a.mat==CREAM||a.mat==PAINT||a.mat==STEEL||a.mat==GLASS){
         V r=reflect(-a.view,a.n);
         float wet=pow32(pos(dot(r,unit(V(-.771f,.973f,.269f)))));
         float strip=pow32(pos(dot(r,unit(V(.517f,.511f,.658f)))));
         float edge=pow4(1-pos(dot(a.n,a.view)));
         col+=arc*(.186f*wet+.081f*edge)+sodium*(.193f*strip);
         if(a.mat==GLASS)col+=V(23,47,68)*pow16(pos(1-abs(.552f-a.v)))+sodium*(.183f*pow8(pos(1-abs(a.u-.891f))));
      }
      for(auto&lamp:{left,right}){
         V p=a.p-mix(lamp.foot,lamp.tip,.323f);
         float dsq=dot(p,p);
         if(dsq<2.81f){
            float lit=.29f+.71f*pos(dot(a.n,unit(-p)));
            col+=V(246,64,17)*(.073f*lit/(.119f+dsq));
         }
      }
      if(a.p.z>-.813f&&a.p.y>.67f&&a.mat==CLOTH){
          col+=a.c*.203f;
          col+=arc*.297f*pow4(1-pos(dot(a.view,a.n)));
      }
      if(a.p.z<-.85f&&a.p.y<1.08f)col*=.494f;
      return mix(col,V(17,46,63),fog);
   };
   mirror.develop([&](Surface a,int,int){return shade(a,true);});
   Shutter(mirror,true).integrate(t);
   auto sheen=mirror.blur(mirror.color,max(1,s.w/541));
   // Gasket and rounded aluminium jamb of the dispatch window, close to the lens.
   for(float x:{-.386f,1.008f}){
      float d=x<0?-1.f:1.f;
      s.box({x+d*.143f,1.692f,6.341f},{.283f,2.362f,.058f},basalt,STEEL);
      s.stick({x,0,6.315f},{x,3.38f,6.315f},.009f,carbon,RUBBER);
      s.stick({x+d*.009f,0,6.387f},{x+d*.009f,3.38f,6.387f},.017f,storm,STEEL,13);
      for(float h:{1.477f,1.751f})s.bead({x+d*.011f,h,6.397f},.008f,steel,METAL);
   }
   s.grid(30,60,FLOOR,storm,1,1,[&](float u,float v){return V((u-.5f)*145,-.003f,7.22f-113.49f*v);});
   s.develop([&](Surface a,int x,int y){
      if(a.mat!=FLOOR)return shade(a,false);
      V p=a.p;
      float coarse=fbm(p.x*.961f,p.z*.581f);
      float ripple=value(p.x*12.f,p.z*23.6f),dp=value(p.x*29.1f,p.z*46.5f);
      float damp=S(-.266f,.263f,coarse+.274f*ripple);
      float rough=s.w*(.003f+.0072f*(1-damp));
      V reflection=sample(sheen,s.w,s.h,float(x/s.ss)+rough*(ripple+.42f*dp),float(y/s.ss)+rough*(dp+ripple+coarse)*2.67f);
      float fresnel=1-abs(a.view.y);
      float f=.167f+.251f*damp+.296f*pow4(fresnel);
      V c=storm*(.613f+.275f*coarse+.087f*dp);
      if(abs(p.x)<.083f||abs(abs(p.x)-.179f)<.026f)c=stripe*.791f;
      if(abs(p.z+8.21f)<.132f&&abs(p.x)<4.89f)c=hull*.615f;
      if(abs(abs(p.x)-4.258f)<.053f)c=stripe*.667f;
      if(abs(frac(p.x*.207f+.427f)-.5f)<.0024f||abs(frac(p.z*.209f)-.5f)<.0024f)c*=.336f;
      V lit=mix(c,reflection,f);
      float centre=g(p.x,0,.52f)*g(p.z,0,.18f);
      for(float d:{-1.f,1.f})centre+=g(p.x,d*.311f,.095f)*g(p.z,-.117f*d-.067f,.255f);
      V q=b.plane.inverse(p);
      float jetshade=g(q.x,0,3.916f)*g(q.z,-4.38f,11.f);
      float feet=g(q.x,0,.564f)*g(q.z,-3.69f,.417f);
      lit*=1-.754f*sat(centre+.624f*jetshade+feet);
      for(auto&lamp:{left,right}){
          // Local specular pool survives even when the glass sleeve leaves the floor crop.
          float px=eye.x+(lamp.tip.x-eye.x)*(eye.z-p.z)/(eye.z-lamp.tip.z);
          lit+=V(133,25,4)*(g(p.x,px,.167f+.188f*damp)*(.121f+damp*.179f)*g(p.z,.356f,2.66f));
      }
      return lit;
   });
   contact(s,.287f,.012f);
   Shutter(s,false).integrate(t);
   auto soft=s.blur(s.color,max(1,s.w/418),2);
   auto close=s.blur(s.color,max(1,s.w/173),2);
   for(int i=0;i<s.w*s.h;i++){
      float distance=1/max(.00001f,s.z[i]);
      if(s.z[i]<.0001f){
         float y=float(i/s.w)/s.h;
         s.color[i]=mix(V(7,15,34),V(34,66,79),S(-.0f,.513f,y));
      }else if(distance<1.34f)s.color[i]=mix(s.color[i]*.75f,close[i]*.84f,.938f);
      else s.color[i]=mix(s.color[i],soft[i],S(21,49,distance)*.791f);
   }
   print(s,.431f,.431f,3.44f,.094f);
}
}

