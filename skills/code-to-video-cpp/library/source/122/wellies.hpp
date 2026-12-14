#pragma once
namespace monsoon {
constexpr float radius=2.784f,ratio=.613f,drop=2.747f;
const V ink=C(0x122337),duck=C(0xffc210),gold=C(0xf5990e),orange=C(0xf36714),poppy=C(0xe92b19),flannel=C(0x962520),porcelain=C(0xfff8d4),linen=C(0xc7d6ce),brass=C(0xd69433),water=C(0x10899e),turquoise=C(0x0f8092),celadon=C(0x61b5ac),clay=C(0xad533a),blue=C(0x194369);
inline Frame basin(int n){
    Frame f;
    while(n--)f=f.child(pose({0,-drop,0},2.702f).scale(ratio));
    return f;
}
inline V radial(float a){return V(sn(a),0,cs(a));}
struct Foot {
    int n;
    float t,stamp,recoil,sink,lift,leave,flatten,compress;
    Frame boot;
    V splash;
    Foot(int depth,float time):n(depth),t(time){
       stamp=.206f+.166f*n;recoil=.777f-.084f*n;
       float now=t-stamp;
       sink=sq(sat(1+(now-.012f)/.169f));flatten=S(stamp-.064f,stamp+.011f,t);
       compress=g(t,stamp+.019f,.039f);
       float q=lin(recoil,recoil+.28f,t);
       lift=q*(2-q);
       leave=S(recoil+.069f,recoil+.32f,t);
       float y=(.478f+.568f*g(now,-.116f,.064f))*(1-sink)-.106f-.079f*compress+1.196f*lift;
       float x=-2.063f-(.544f-.169f*g(now,-.102f,.084f))*(1-sink)-.289f*leave;
       float a=(-.194f+.218f*g(now,-.134f,.064f))*(1-flatten)+.056f*compress+.414f*lift;
       boot=pose({x,y,.192f+.069f*(1-sink)-.226f*leave},.149f+.187f*leave,.114f*lift,a);
       splash={-1.637f,0,.123f};
    }
};
void rubber(Salon& s,const Foot& f,bool steady){
    float squash=steady?0:f.compress;
    auto loop=[&](float a,float y,float left,float tip,float width){
        float x=(tip+left)*.5f+(tip-left)*.5f*cs(a);
        float z=width*sn(a)*(.93f+.253f*sq(cs(a))+.083f*cs(a));
        x-=.051f*S(.557f,1.574f,y);
        y+=.098f*S(.76f,1.307f,x)*S(.488f,.172f,y);
        y-=.066f*squash*y;
        return V(x,y,z);
    };
    auto band=[&](float y,float h,float x,float r,float w,V c,Material m){
        s.grid(48,3,m,[&](float a,float b){
           float e=.004f*sn(pi*b);
           return Point(loop(a*tau,y+h*b,x-e,r+e,w+e),c,a,b);
        },true);
    };
    s.grid(56,54,EDIT4,[&](float u,float v){
       V q=profile({{-.442f,1.308f,.426f},{-.451f,1.298f,.434f},{-.439f,1.256f,.428f},{-.412f,1.078f,.403f},{-.377f,.776f,.383f},{-.349f,.438f,.358f},{-.366f,.337f,.363f},{-.397f,.379f,.408f},{-.431f,.416f,.443f},{-.448f,.443f,.463f}},v);
       float y=profile({{.131f,0},{.189f,0},{.271f,0},{.369f,0},{.448f,0},{.601f,0},{.722f,0},{.976f,0},{1.249f,0},{1.43f,0}},v).x;
       V p=loop(u*tau,y,q.x,q.y,q.z);
       float crease=.018f*sn(42*y+sn(3*u*tau))*g(y,.682f,.142f)*(1+squash);
       p+=radial(pi*.5f-u*tau)*crease;
       return Point(p,duck,u,y);
    },true);
    band(.017f,.107f,-.467f,1.332f,.448f,ink,RUBBER);
    band(.116f,.049f,-.478f,1.341f,.452f,orange,WAX);
    band(.165f,.037f,-.463f,1.323f,.448f,porcelain,WAX);
    band(1.244f,.038f,-.443f,.424f,.457f,poppy,WAX);
    band(1.357f,.096f,-.462f,.456f,.477f,gold,EDIT4);
    for(float y:{1.374f,1.451f})s.rope([&](float u){return loop(u*tau,y,-.462f,.456f,.477f);},.016f,duck,EDIT4,42);
    for(int i=0;i<12;i++){
        float x=-.4f+.14f*i,w=.387f*sqrt(pos(1-sq((x-.432f)/.91f)));
        V p(x,.022f+.073f*S(.736f,1.329f,x),0);
        for(int d:{-1,1})s.beam(p-X*.036f,p+V(.031f,0,w*d),.094f,.071f,ink,RUBBER,Y);
    }
    s.grid(56,6,RUBBER,[&](float u,float v){
        V p=loop(u*tau,.031f,-.467f,1.332f,.448f);
        return Point(mix(V(.433f,.028f,0),p,v),ink);
    },true);
    s.grid(42,3,MATTE,[&](float a,float b){
        V q=loop(a*tau,1.439f,-.46f,.456f,.477f);
        return Point(mix(V(-.036f,1.25f,0),q,b),ink);
    },true);
    // Red loop and the little embossed sun on the outer wall of the boot.
    s.rope([&](float u){float a=u*pi;return V(-.41f-.117f*sn(a),1.385f+.285f*sn(a)-.072f*cs(a)-.091f*squash,.084f*cs(a));},.034f,orange,CLOTH,18,8);
    for(int d:{-1,1}){
        V p={-.026f,1.038f-.065f*squash,.376f*d};
        s.rod(p-Z*.019f*d,p+Z*.015f*d,.118f,orange,WAX,24);
        s.ell(p+Z*.017f*d,{.073f,.073f,.021f},porcelain,WAX,16);
        for(int i=0;i<8;i++){
           V q=roll(Y,i*tau/8);
           s.rod(p+q*.127f,p+q*.169f,.013f,poppy,WAX,6);
        }
    }
}
void clothes(Salon& s,const Foot& f){
    Frame anchor=pose({-3.473f,.006f,-.347f},-1.496f);
    V hip={-3.579f-.231f*f.leave,2.917f+.24f*(1-f.sink)+.204f*f.lift-.172f*f.compress,-.216f};
    for(int i=0;i<2;i++){
        Frame a=i?anchor:f.boot;
        {Local b(s,a);rubber(s,f,i);}
        V knee=a(-.058f,1.263f,0);
        V high=hip+V(.034f,0,i?-.423f:.261f);
        V mid=mix(knee,high,.46f)+V(.258f+.163f*f.compress,.098f,0);
        s.grid(36,39,EDIT6,[&](float u,float v){
            V d=cubic(knee,knee+a.y*.472f,mid,high,v);
            V right=unit(cross(mix(a.y,Y,v),Z));
            float r=.308f+.082f*v+.012f*sn(v*42+u*tau);
            V c=mix(ink,porcelain,S(.451f,.478f,cs(v*46)));
            return Point(d+r*(right*sn(u*tau)+Z*cs(u*tau)),c,u,v);
        },true);
    }
    {Local hem(s,pose(hip,0,-.051f,.087f*(1-f.sink)-f.lift*.085f));
     s.grid(48,24,EDIT4,[&](float u,float v){
         float a=tau*u,r=.931f-.428f*v+.042f*sn(9*a+v*2);
         float y=-.468f+1.179f*v-.111f*cs(a*4)*sq(1-v);
         return Point({r*sn(a),y,r*cs(a)},v<.08f?orange:duck,u,y);
     },true);
    }
    V grip=hip+V(-.466f,-.141f,.416f);
    s.rod(grip,grip+Y*1.371f,.036f,ink,METAL,10);
    s.ell(grip,{.171f,.196f,.143f},poppy,CLOTH,16);
    s.ell(grip+V(.086f,.06f,.087f),{.124f,.102f,.077f},poppy,CLOTH,12);
    s.sweep({hip+V(.065f,.455f,.38f),hip+V(-.029f,.007f,.759f),grip-X*.089f},{{.231,.219},{.181,.211},{.202,.184}},duck,EDIT4,16,4);
    // Scalloped canopy, with every panel held to a bent rib.
    Local umbrella(s,pose(grip+Y*1.342f,.231f*sn(5*f.t)+.143f*f.leave,.048f,.131f+.071f*sn(8*f.t)));
    float r=1.478f;
    for(int i=0;i<10;i++){
        auto canopy=[&](float u,float v){
            float a=tau*(i+u)/10;
            float y=.094f-.661f*v*v-.062f*v;
            float scallop=.142f*sn(pi*u)*v*v;
            return radial(a)*(v*r-scallop)+Y*(y+.078f*sn(pi*u)*sn(pi*v)-.036f*scallop);
        };
        s.grid(9,9,SILK,[&](float u,float v){return Point(canopy(u,v),mix(poppy,flannel,.051f+.391f*u*v),u,v);});
        s.rope([&](float v){return canopy(0,v);},.017f,flannel,CLOTH,14,6);
        s.rope([&](float u){return canopy(u,1);},.024f,porcelain,CLOTH,12,6);
        s.ell(canopy(0,1),{.044f,.046f,.044f},brass,BRASS,10);
    }
    s.lathe({0,.09f,0},{{.09f,0},{.086f,.079f},{.042f,.164f},{0,.176f}},brass,BRASS,12,3);
}
void piazza(Salon& s,int n,bool floor){
   s.grid(112,4,EDIT1,[&](float u,float v){
       float a=tau*u,r=mix(floor?0.f:radius,5.873f,v);
       V p=radial(a)*r;
       return Point(p,porcelain,p.x,p.z);
   },true);
   for(int j=0;j<3;j++)s.hoop({0,.032f,0},radius+j*.093f,.047f,j==1?brass:porcelain,j==1?BRASS:WAX,Y,112,6);
   if(!floor){
      s.grid(124,6,EDIT2,[&](float u,float v){
          float a=tau*u,r=radius+.896f*v;
          return Point(radial(a)*r-Y*(drop*v+.013f),water,u*36,v*9);
      },true);
      for(int i=0;i<5;i++)s.hoop({0,-.142f-.452f*i,0},radius+.033f+.157f*i,.057f,i%2?turquoise:porcelain,WAX,Y,104,6);
   }
   constexpr int bays=18;
   float r=n?3.934f:4.672f;
   float span=2*r*tanf(pi/bays);
   for(int i=0;i<bays;i++){
      float angle=tau*i/bays;
      Local bay(s,pose(radial(angle)*r,angle));
      s.box({0,.972f,.624f},{span*1.295f,1.952f,.174f},i%3?clay:turquoise,WALL);
      s.box({0,.722f,.524f},{span*.691f,1.411f,.102f},C(0x18374a),WALL);
      s.box({0,.692f,.447f},{span*.619f,1.281f,.094f},blue,ARCH);
      for(int d:{-1,1}){
          s.box({d*.154f*span,.347f,.386f},{.29f*span,.549f,.032f},ink,ARCH);
          s.box({d*.154f*span,.347f,.366f},{.239f*span,.476f,.022f},turquoise,ARCH);
          s.ell({.067f*d,.617f,.337f},{.038f,.038f,.026f},brass,BRASS,7);
          s.box({d*.151f*span,.994f,.393f},{.245f*span,.527f,.039f},C(0xffbe6d),LAMP);
          s.box({d*.151f*span,.994f,.354f},{.029f,.527f,.036f},blue,ARCH);
          s.box({d*.151f*span,.994f,.348f},{.245f*span,.038f,.033f},blue,ARCH);
      }
      for(int d:{-1,1})s.box({d*.195f*span,.963f,.433f},{.146f,.276f,.041f},C(0xffba54),LAMP);
      s.lathe({-.5f*span,0,0},{{.176f,0},{.174f,.126f},{.128f,.166f},{.105f,.252f},{.092f,.824f},{.097f,.976f},{.143f,1.031f},{.158f,1.134f}},porcelain,ARCH,11,2);
      for(float h:{.155f,.892f,1.129f})s.hoop({-.5f*span,h,0},h==.892f?.104f:.147f,.019f,turquoise,ARCH,Y,12,5);
      auto arch=[&](float u,float v){
          float a=pi*u;
          return V(.5f*span*cs(a),mix(1.083f+.528f*sn(a),1.814f,v),-.029f);
      };
      s.grid(21,2,ARCH,[&](float u,float v){return Point(arch(u,v),porcelain,u,v);});
      s.rope([&](float u){return arch(u,0);},.071f,C(0xf8d69f),ARCH,18,7);
      s.rope([&](float u){return arch(u,0)+Y*.094f-Z*.023f;},.028f,turquoise,ARCH,18,6);
      s.box({0,1.821f,.254f},{span*1.218f,.122f,1.01f},porcelain,ARCH);
      s.box({0,1.927f,.288f},{span*1.193f,.131f,1.084f},C(0xb4502c),EDIT3);
      for(int j=0;j<9;j++){
          float x=span*(j/9.f-.452f);
          s.rod({x,1.985f,-.221f},{x,2.004f,.764f},.064f,clay,EDIT3,6);
      }
      if(i%3==0){
          s.lathe({0,1.926f,.26f},{{.434f,0},{.436f,.282f},{.464f,.322f},{.361f,.381f},{.356f,.446f}},porcelain,ARCH,18,2);
          s.lathe({0,2.372f,.26f},{{.413f,0},{.408f,.107f},{.335f,.274f},{.169f,.429f},{.045f,.533f},{0,.614f}},turquoise,EDIT3,18,3);
          for(int k=0;k<8;k++)s.rope([&](float u){float a=pi*u*.5f;return V(0,2.373f+.532f*sn(a),.26f)+radial(k*tau/8)*(.414f*cs(a));},.018f,brass,BRASS,12,5);
          s.rod({0,2.874f,.26f},{0,3.24f,.26f},.024f,brass,BRASS,8);
          s.ell({0,3.082f,.26f},{.083f,.102f,.083f},gold,BRASS,12);
      }
   }
}
struct Liquid {
    Stage layer;Salon& s;Foot f;bool returns;
    Liquid(Salon& camera,Foot motion):layer(camera.w,camera.h,2,motion.t,'c'),s(camera),f(motion),returns(!camera.control){
        layer.cam=s.cam;
        layer.F=basin(f.n);
    }
    float pressure(float d,float age,float force)const{
       float k=d-9.15f*age;
       return force*window(0,.018f,.266f,.451f,age)*(.11f*g(k,0,.163f)-.057f*g(k,-.202f,.159f)+.041f*g(k,-.454f,.11f));
    }
    float surface(float x,float z)const{
       float t=f.t,dx=x-f.splash.x,dz=z-f.splash.z;
       float d=sqrt(.553f*sq(dx)+1.726f*sq(dz));
       float tiny=.0026f*sn(17*x+13*t+.8f*sn(z*42+6*t))+.0031f*sn(8*z+13*x-16*t);
       tiny+=.0018f*sn(27*z-8*x+21*t)*cs(11*x+6*t);
       float h=pressure(d-.412f,t-f.stamp,1)+tiny;
       float r=sqrt(x*x+z*z);
       if(returns){
            h+=pressure(r,t-f.recoil+.176f,.829f);
            h+=pressure(d-.466f,t-f.recoil,1.192f);
            h+=g(d,0,.673f)*.396f*g(t,f.recoil+.047f,.042f);
       }
       return h*S(radius,radius-.25f,r);
    }
    void crown(float age,float speed,int salt){
       float w=age/.256f;
       if(w<=0||w>=1.38f)return;
       float k=window(.0f,.224f,.591f,.86f,w);
       auto strip=[&](float u,float v){
          float a=tau*u,flute=cs(17*a+.612f*sn(11*a)+salt);
          float h=.195f+.373f*sq(sn(3*a+3.341f*salt))+.133f*flute+.302f*sq(cs(5*a));
          h*=.829f+.278f*sn(13*a+sn(5*a));
          float r=.179f+.57f*w+.346f*sq(v)*w+.057f*flute*v+.054f*sn(v*pi*1.48f+5*a)*v;
          float x=(.724f+r)*cs(a),z=(.298f+.738f*r)*sn(a);
          float rise=pos(h)*v*k*speed*(.897f+.192f*sn(pi*v*.752f));
          float y=rise*(.96f+.081f*sn(24*a+v*3))+surface(x+f.splash.x,z+f.splash.z)-.037f*(1-v)-.054f;
          return f.splash+V(x,y,z);
       };
       if(k>.012f)layer.grid(f.n==0?242:176,14,EDIT5,[&](float u,float v){
           V p=strip(u,v);
           return Point(p,turquoise,u,v);
       },true);
       if(k>.023f){
            layer.tube(f.n==0?242:176,7,LAMP,porcelain,[&](float u){return strip(u,1);},
                [&](float u){return (.017f+.019f*sq(cs(34*pi*u+salt)))*k;});
            for(int i=0;i<31;i++){
                float u=noise(i,salt),b=.019f+.041f*noise(i,3);
                V p=strip(u,1);
                V q=p+V(.038f*cs(u*tau),.17f*noise(i,4)*k,.067f*sn(tau*u));
                layer.egg(q,{b,b*1.432f,b},paleBlue(),GLASS,8,6);
            }
       }
       for(int i=0;i<222/(f.n+1);i++){
          int seed=i+salt*876;
          float a=noise(seed,51)*tau;
          float h=.414f+.839f*noise(seed,53),d=.451f+.688f*noise(seed,61);
          float u=(w-.102f*noise(seed,73))/h;
          if(u<0||u>1)continue;
          float x=(.811f+d*u)*cs(a),z=(.343f+d*u*.864f)*sn(a);
          float y=3.49f*h*u*(1-u)*speed;
          V p=f.splash+V(x,y,z);
          float r=(.012f+.046f*sq(noise(seed,13)))*window(.0f,.18f,.882f,1.f,u);
          if(r<.002f)continue;
          V velocity={cs(a)*d,3.37f*h*(1-2*u)*speed,sn(a)*d};
          layer.egg(p,{r,r*(1+.29f*len(velocity)),r},paleBlue(),GLASS,10,7,normalFrame({},velocity));
       }
    }
    void rain(){
       for(int i=0;i<58/(f.n+1);i++){
           float q=frac(f.t*6.42f+noise(i,0)),r=(.016f+.135f*S(.536f,1,q)),angle=i*2.399f;
           V p=radial(angle)*sqrt(noise(i,1))*radius;
           float h=surface(p.x,p.z);
           if(q<.536f){
              float y=(.536f-q)*6.749f;
              layer.stick(p+V(.061f*y,y,0),p+V(.061f*y+.006f,y+.127f,0),.006f,porcelain,DUST,4);
           }else{
              layer.tube(16,4,GLINT,linen,[&](float u){
                  V b=p+radial(tau*u)*r;
                  return b+Y*(.004f+h*.41f+.59f*surface(b.x,b.z));
              },.011f*(1.06f-q));
           }
       }
    }
    void mesh(){
       int n=f.n?96:164;
       // A chord across the round mirror gives a better normal near its centre than a fan.
       layer.grid(n,n,WALL,[&](float u,float v){
            float x=radius*(u*2-1),z=sqrt(pos(radius*radius-x*x))*(v*2-1);
            return Point({x,surface(x,z),z},water,x,z);
       });
       crown(f.t-f.stamp,1.014f+.195f*f.n,33);
       if(returns){
          crown(f.t-f.recoil,1.456f,52);
          float w=(f.t-f.recoil)/.207f;
          float y=1.168f*window(-.063f,.592f,.614f,1.097f,w);
          if(y>.006f){
             layer.grid(91,21,EDIT5,[&](float u,float v){
                 float a=u*tau,d=.724f-.332f*sn(v*pi)+.094f*sn(7*a+3.91f*v+.229f*sn(9*a));
                 float r=d*(1-.35f*v);
                 V p=f.splash+V(r*cs(a),y*v*(.952f+.149f*sn(4*a+.12f*v))-.023f,.607f*r*sn(a));
                 return Point(p,turquoise,u,v);
             },true);
             layer.egg(f.splash+Y*(y*.816f),{.441f,y*.195f,.244f},celadon,GLASS,24,12);
          }
       }
       rain();
       layer.raster<false>();
    }
    void refract(){
       mesh();
       vector<V> last=s.color;
       int w=s.w,h=s.h;
       auto sample=[&](float x,float y){
           x=clamp(x,0.f,w-1.03f);y=clamp(y,0.f,h-1.03f);
           int j=int(x)+w*int(y);
           return mix(mix(last[j],last[j+1],frac(x)),mix(last[j+w],last[j+w+1],frac(x)),frac(y));
       };
       V sky=C(0xcde9f0);
       float scale=len(layer.F.x);
       for(int y=0,i=0;y<h;y++)for(int x=0;x<w;x++,i++){
          int ix=(2*y)*layer.W+2*x;
          Hit a=layer.hits[ix],b=layer.hits[ix+1],c=layer.hits[ix+layer.W],d=layer.hits[ix+layer.W+1];
          if(max(max(a.depth,b.depth),max(c.depth,d.depth))<=s.z[i])continue;
          auto glass=[&](Hit t){
              if(t.t<0||t.depth<s.z[i])return last[i];
              Surface v=layer.surface(t);
              V dir=v.n;
              float fresnel=P4(1-sat(dot(v.n,v.view)));
              bool splash=v.mat==GLASS||v.mat==EDIT5||v.mat==LAMP;
              float travel=clamp((1/max(.0001f,s.z[i])-1/t.depth)/scale,.014f,2.387f);
              float k=s.cam.lens*t.depth*scale*(splash?.061f:.033f*travel);
              float a=k*dot(dir,s.cam.f.x),b=-k*dot(dir,s.cam.f.y);
              float fall=1.f/sqrt(1+(a*a+b*b)/sq(w*(splash?.018f:.009f)));
              a*=fall;b*=fall;
              int x0=clamp(int(x+a),0,w-1),y0=clamp(int(y+b),0,h-1);
              float neighbour=1/max(.0001f,s.z[y0*w+x0])-1/t.depth;
              bool edge=!splash&&(neighbour<0||abs(neighbour/scale-travel)>1.561f);
              V through=edge?last[i]:sample(x+a,y+b);
              V ref=refl(-v.view,dir);
              V reflected=mix(V(31,114,135),sky,S(.042f,.86f,ref.y));
              through*=mix(white,V(.664f,.949f,.967f),sat(travel*.181f));
              V col=mix(through,water,.031f+.021f*travel);
              float card=P16(sat(dot(ref,s.sun)));
              V shine=V(21,46,68)*card+V(262,222,157)*P8(card);
              if(splash){
                  float foam=v.mat==LAMP?1.f:v.mat==GLASS?.818f:S(.59f,.994f,v.v);
                  col=mix(col,mix(C(0x067588),C(0x99ecfb),sat(dir.y*.5f+.5f)),.458f);
                  col=mix(col,reflected,.09f+.662f*fresnel);
                  col+=V(129,161,175)*(.43f*foam+.47f*fresnel)+V(128,143,154)*P8(sat(dot(dir,unit(s.sun+v.view))));
                  col+=V(167,193,184)*S(.094f,.021f,abs(ref.y-.41f));
                  col+=V(163,169,153)*P32(sat(.67f*ref.z+.757f*ref.y));
                  if(v.mat==LAMP)col=mix(col,paleBlue(),.242f+.277f*fresnel);
                  if(f.n>0)col+=V(16,41,47)*foam;
              }else if(v.mat==GLINT||v.mat==DUST)return mix(last[i],paleBlue(),.62f);
              else{
                  col=mix(col,reflected,.039f+.37f*fresnel);
                  col+=V(221,215,146)*P16(pos(dir.x+.342f*dir.z));
                  col+=V(18,58,71)*(1-sat(dir.y));
              }
              return col+shine;
          };
          if(a.t==b.t&&a.t==c.t&&a.t==d.t)s.color[i]=glass(a);
          else s.color[i]=(glass(a)+glass(b)+glass(c)+glass(d))*.25f;
       }
    }
    V paleBlue()const{return C(0xd8f8ff);}
};
void make(Salon& s,int n){
    Frame frame=basin(n);Local l(s,frame);
    Foot f(n,s.t);
    piazza(s,n,false);
    clothes(s,f);
    if(n==2||s.control){
        s.grid(36,25,EDIT2,[&](float u,float v){return Point({6.226f*(u-.5f),-.206f,6.226f*(v-.5f)},turquoise,u*18,v*18);});
    }
}
}
void wellies(Salon& s){
    using namespace monsoon;
    float t=s.t,down=window(.139f,.477f,.634f,.892f,t),back=S(.734f,.986f,t);
    float swing=sn(9*t-4.296f)*down;
    V aim=mix(V(-1.169f,.649f,.194f),V(.069f,-1.14f,.039f),down)-X*(.432f*back);
    V eye=mix(V(1.41f,3.583f,5.117f),V(-.419f,2.818f,1.19f),down)+V(.764f*back,.694f*back,-.432f*back);
    eye+=V(-.167f,-.167f,.309f)*swing;
    V up=mix(Y,V(.291f+.214f*swing,0,-.959f),down);
    s.cam=View(s.W,s.H,eye,aim,.884f+.143f*down,up);
    s.lamp({0,-.71f,0},{.834f,1.134f,-.691f},10.416f,1664);
    s.key={.747f,.623f,.448f};s.fill={.553f,.632f,.728f};s.sky={.124f,.148f,.201f};
    s.glance={.211f,.24f,.268f};s.occlusionSize=.012f;s.occlusion=.556f;
    s.iris=1.298f;s.focus=len(eye-aim);s.glow=.132f;s.threshold=182;s.grain=1.307f;s.vignette=.196f;
    int levels=s.control?1:3;
    for(int i=0;i<levels;i++)make(s,i);
    s.expose([&](Surface a,Light l,float depth){
        if(a.mat==EDIT1){
           float r=sqrt(sq(a.u)+sq(a.v)),theta=atan2f(a.v,a.u);
           float x=theta*72.f/tau,y=r*4;
           float edge=min(triwave(x),triwave(y));
           int tile=int(floorf(x))+int(floorf(y));
           float motifs=S(.305f,.286f,triwave(x)+triwave(y));
           V c=mix(turquoise,porcelain,float(tile&1));
           c=mix(c,tile&1?gold:clay,motifs);
           a.c=mix(blue,c,S(.006f,.042f,edge));
        }
        if(a.mat==EDIT2){
           float rim=S(.011f,.067f,min(triwave(a.u),triwave(a.v)));
           a.c=mix(blue,mix(turquoise,C(0x43b5ab),noise(int(a.u),int(a.v))),rim);
           if(a.p.y<-4.473f||(s.control&&abs(a.p.y+.206f)<.012f)){
              float r=len(V(a.u-9,a.v-9)),theta=atan2f(a.u-9,a.v-9);
              float edge=r-.662f*sq(cs(9*theta));
              a.c=mix(blue,mix(C(0x04435d),turquoise,S(2.f,9.f,r)),rim);
              a.c=mix(a.c,brass,.658f*(1-S(.021f,.141f,abs(edge-5.612f))));
           }
        }
        if(a.mat==EDIT6){
            float v=cs(a.v*46);
            a.c=mix(ink,porcelain,S(.39f,.494f,v))*(.936f+.064f*cs(a.u*tau*45));
        }
        V c=s.shade(a,l);
        if(a.mat==EDIT1||a.mat==EDIT2||a.mat==EDIT3){
            c+=V(82,127,133)*(.183f+.492f*P4(pos(l.ref.y)));
            c*=1+.049f*n2(a.u*22,a.v*15);
        }
        if(a.mat==ARCH)c*=.976f+.073f*n2(a.u*12,a.v*24);
        if(a.mat==EDIT4){
            if(a.p.y<-.254f)c+=V(79,38,2);
            V r=l.ref;
            c*=V(1.121f,.961f,.773f);
            c+=V(119,134,146)*(.672f*l.rim+S(.101f,.016f,abs(r.x-.153f*r.y-.517f))*.639f);
            c+=V(62,79,91)*S(.136f,.029f,abs(r.y-.356f-.165f*r.x));
            c+=V(196,171,93)*P64(l.spec);
        }
        if(a.p.y<-.3f){
            float w=sin(19*a.p.x+2.881f*sn(11*a.p.z+7*t)+4*t)*sn(23*a.p.z+4*sn(13*a.p.x-9*t));
            c+=V(29,47,38)*S(.703f,.988f,w)*(.536f+.464f*max(0.f,a.n.y));
        }
        return c+V(6,12,18)*S(6,15,depth);
    },[&](V ray){return mix(C(0x8ed7e4),C(0xffecb1),S(.26f,-.142f,ray.y));});
    for(int i=levels-1;i>=0;i--)Liquid(s,Foot(i,t)).refract();
    s.finish();
}
