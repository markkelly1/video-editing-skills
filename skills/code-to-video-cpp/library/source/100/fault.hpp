#pragma once
// A field model in two moving coordinate systems. Both side walls are
// sampled at the same height as the corresponding rim of the relief.
namespace fault {
enum Material { BED_L=2, BED_R, CUT_L, CUT_R, CAP_L, CAP_R, DESK, BRASS, WALNUT, CACTUS, CLEAR, SPRAY, DISH, GUIDE };
constexpr float W=2.69f,D=1.94f,H=.221f,vent=.544f,unfold=.982f;
const Ink gold(0xd89a49,BRASS),honey(0xf1c478,BRASS),iron(0x734127,BRASS);
float faultX(float y){return .164f*(1.572f-y);}
float fold(float x,float z){
 return -.152f*z+.197f*sinf(2.15f*z-1.094f)+.073f*sinf(x*1.68f+z*2.3f)+.059f*cosf(z*3.7f-x*1.27f);
}
float head(float z){return 1.247f+fold(0,z);}
float channel(float x,float z){
 float ravine=.385f*sinf(2.02f*x-.452f)+.311f*x+.122f*cosf(4.2f*x+2.68f);
 return abs(z-ravine+.068f*noise(x*4,z*4));
}
// Flat sandstone lintels, their talus slopes and the crenellated ravine.
float relief(float x,float z){
 float dist=channel(x,z);
 float grain=fbm(5*x,5*z,3);
 float d=dist+.057f*grain;
 float steppe=.17f*ease(.085f,.436f,d)+.235f*ease(.373f,.452f,d)+.151f*ease(.57f,.69f,d);
 float y=1.399f+steppe+.047f*grain+.055f*noise(x*2.1f,z*1.88f)-.064f*z;
 float knot=0;
 auto mesa=[&](float a,float b,float w,float l,float h,float u){
    float t=pow4((x-a)/w)+pow4((z-b)/l);
    float r=sqrtf(sqrtf(t))+.145f*grain;
    float wall=.339f*ease(1.93f,.89f,r)+.524f*ease(1.f,.791f,r)+.137f*ease(.735f,.61f,r);
    float cap=wall*h+u*ease(.61f,.38f,r);
    knot=max(knot,cap);
 };
 mesa(-1.73f,-1.253f,.657f,.455f,.911f,.124f);
 mesa(-1.133f,-1.502f,.215f,.217f,.959f,.266f);
 mesa(-.57f,-1.465f,.162f,.151f,.885f,.035f);
 mesa(-1.638f,.577f,.507f,.324f,.509f,.161f);
 mesa(-2.245f,.855f,.175f,.122f,.703f,.119f);
 mesa(.145f,1.52f,.655f,.367f,.618f,.117f);
 mesa(.88f,-.768f,.236f,.218f,.94f,.237f);
 mesa(1.584f,-.61f,.419f,.307f,1.124f,.186f);
 mesa(1.284f,-.297f,.174f,.213f,1.193f,.357f);
 mesa(2.293f,1.347f,.376f,.402f,.581f,.161f);
 return y+knot;
}
V shape(float x,float z,float y){
 return {x+(1-abs(x)/W)*faultX(y),y,z};
}
V top(float x,float z){return shape(x,z,relief(x,z));}
void cactus(Press&s,V p,float height,float turn,int id){
 Basis b=Basis{p}.yaw(turn);
 auto point=[&](float x,float y){return b.at(x*height,y*height);};
 Ink green(0x246258,CACTUS),side(0x3a8660,CACTUS);
 s.tube(point(0,-.147f),point(0,.92f),height*.061f,height*.076f,green,9);
 s.oval(point(0,.918f),b.x*(.076f*height),Y*(.084f*height),b.z*(.076f*height),side,8,4);
 for(int k:{-1,1}){
   float y=k==1?.44f:.243f,u=randf(id+k),v=y+.202f+u*.197f;
   float radius=.053f*height;
   s.cord(point(0,y),point(k*.22f,y+.01f),point(k*.234f,y+.053f),point(k*.226f,v),radius,radius*.784f,green,8,6,b.z);
   s.oval(point(k*.226f,v),b.x*(radius*.79f),Y*radius,b.z*(radius*.79f),side,7,4);
   if(u>.539f)s.tube(point(k*.226f,v),point(k*.226f,v+.052f),radius*.65f,radius*.82f,Ink(0xe73d24),7);
 }
 for(int k:{-1,1})s.rod(point(k*.043f,0)+b.z*(height*.052f),point(k*.049f,.91f)+b.z*(height*.058f),height*.009f,side,4);
}
struct Leaf{
 int side;
 Basis b;
 Leaf(int i,float slip,float open):side(i){
   float z=i?-.834f:.167f;
   b=Basis{{0,0,-D+z*slip}}.yaw((i?1:-1)*unfold*open).shift({0,0,D});
 }
 V page(float u,float v)const{return b.at(top((side?1:-1)*W*u,(2*v-1)*D));}
 void sculpt(Press&s)const{
   float dir=side?1:-1;
   int nx=104,nz=143;
   float ext=W*dir;
   Ink cut(0xffdda3,CUT_L+side),slab(0xf04026,BED_L+side),rock(0xf39659,CAP_L+side);
   s.patch(nx,nz,rock,[&](float u,float v){return page(u,v);});
   for(int i=0;i<4;i++){
      auto shapeSide=[&](float u,float v){
         float x=ext*(i<2?float(i):u),z=D*(i>=2?(i==2?-1.f:1.f):2*u-1);
         V upper=top(x,z),lower=shape(x,z,H);
         return b.at(mix(lower,upper,v));
      };
      s.patch(i<2?nz:nx,5,i?slab:cut,shapeSide);
   }
   // Walnut rail and brass index screws, each fixed to its own half.
   float start=faultX(H)+.009f*dir,span=abs(ext-start),mid=.5f*(ext+start);
   s.cushion(b.shift({mid,.111f,0}),V(span,.22f,2*D),.025f,Ink(0x5f2820,WALNUT),3);
   s.box(b,{mid,.184f,0},{span+.009f,.022f,2*D+.018f},honey);
   s.box(b,{mid,.041f,0},{span+.009f,.043f,2*D+.016f},iron);
   for(int j=0;j<2;j++){
     for(int k=0;k<3;k++){
       float a=mix(start,ext,k==0?.047f:k==1?.5f:.953f),z=D*(k==0?-.924f:k==1?0:.924f);
       V p=j?b.at(start,.111f,z):b.at(a,.111f,D),n=j?b.x*-dir:b.z;
       s.tube(p-n*.011f,p+n*.023f,.041f,.032f,gold,14);
       s.rod(p+n*.025f-Y*.024f,p+n*.025f+Y*.024f,.0055f,iron,4);
     }
   }
   for(int k=0;k<29;k++){
      float x=dir*(.17f+randf(k+side*1313,1)*(W-.338f)),z=(D-.173f)*signedf(k+side*23,46);
      V t=top(x,z);
      if(t.y>2.18f||channel(x,z)<.132f)continue;
      if(abs(relief(x+.062f,z)-t.y)>.072f)continue;
      cactus(s,b.at(t),.153f+.202f*randf(201+k*49),.83f*signedf(k,942),k+side*23);
   }
   // Clusters of sharp blue agaves mark the bottom of the ravine.
   for(int j=0;j<98;j++){
     float x=dir*(.097f+(W-.163f)*randf(j+side*197,7)),z=(D-.123f)*signedf(j+side*119,116);
     V t=top(x,z);
     if(t.y>2.28f||channel(x,z)>.841f)continue;
     V a=b.at(t)-Y*.018f;
     float sz=.045f+.104f*randf(j,431);
     for(int k=0;k<9;k++){
       float angle=k*2.4f,rx=.185f+.571f*randf(k,j);
       V r=b.dir(xz(angle)),l=cross(Y,r),d=a+sz*(r*rx+Y*(1.156f-rx));
       s.tri(a-l*sz*.115f,a+l*sz*.115f,d,Ink((k%2)?0x8a9045:0x32584b,CACTUS));
     }
   }
 }
 V lip(float z=vent)const{
   float y=head(z);return b.at(faultX(y),y,z);
 }
 V current(float t)const{
   return lip()+b.dir({-1.19f*t,.243f*t-(head(vent)+.214f)*t*t,-.083f*t})-Y*(.025f*pow8(t));
 }
};
void spring(Press&s,const Leaf &leaf,float f,V basin){
 float reach=step(86,103,f),caught=ease(102,121,f);
 Ink cobalt(0x0c91a9,CLEAR),foam(0xdfffeb,SPRAY);
 if(reach>0){
   // Each ring is a constant flight time. Pressure at the mouth
   // reaches the impact point seventeen frames later.
   auto line=[&](float p,float v){
     float t=p*reach,age=f-86-17*t;
     float ripple=.025f*t*sinf(age*.357f);
     float profile=(.17f+.83f*ease(0,9,age))*(1+.103f*cosf(age*1.32f+v*4));
     return leaf.current(t)+leaf.b.dir({.025f*ease(.171f,0.f,t)+.072f*profile*sinf(v)*ease(.0f,.55f,t),
           .076f*cosf(v)*profile*(1-.78f*ease(.01f,.63f,t)),
           ripple+(.147f-.049f*t)*profile*sinf(v+.846f)});
   };
   s.patch(18,62,cobalt,[&](float u,float v){return line(v,tau*u);},true);
   for(int i=0;i<13;i++){
     float t=fract((f-86)/17+randf(i+43,8)),a=mix(.433f,4.01f,randf(i,51));
     float len=.047f+.135f*randf(i,381);
     if(t-len>=reach)continue;
     s.sweep(7,5,i%3?foam:Ink(0x39bfd5,CLEAR),[&](float k){
       float p=clamp(t-len*k,.0f,reach);
       return line(p/reach,a)+leaf.b.dir({-p*.01f,.008f,0});
     },[&](float k){return V(.0084f*sinf(k*pi));},leaf.b.z);
   }
 }
 // The receiver is recessed flush with the map. It can slide under
 // the plinth while the buried aquifer remains closed.
 float wet=control?0.f:caught;
 s.rod(basin-Y*.011f,basin+Y*.007f,.618f,iron,84);
 s.rod(basin+Y*.004f,basin+Y*.011f,.564f,Ink(0x354746,DISH),80);
 s.tor(basin+Y*.014f,X,Z,.584f,.012f,honey,90);
 if(wet>0){
   float radius=.532f*sqrtf(wet);
   s.patch(76,18,Ink(0x179fa9,CLEAR),[&](float u,float v){
      float r=v*radius;
      float d=(f-103)*.423f-27*r;
      return basin+xz(u*tau)*r+Y*(.028f+(.009f*cosf(d)+.005f*cosf(1.728f*d+sin(u*tau*4)))*ease(.53f,.14f,r));
   },true);
   // The plunging jet opens a low circular crown in the dish.
   s.patch(56,7,foam,[&](float u,float v){
     float t=u*tau,wave=.6f+.287f*cosf(10*t+(f+9)*.54f)+.112f*sinf(17*t-(f+9)*.72f);
     float r=(.068f+v*.096f)*ease(0,.074f,wet);
     float y=.017f+.11f*sinf(pi*v)*wave*ease(.0f,.156f,wet);
     return basin+xz(t)*r+Y*y;
   },true);
   for(int i=0;i<43;i++){
      float duration=6+randf(i,107)*9,delay=randf(i,97)*duration;
      if(f<103+delay)continue;
      float t=fract((f-103-delay)/duration),a=2.4f*i;
      float g=sinf(t*pi),h=mix(.068f,.329f,randf(i,56));
      V q=basin+Y*(.021f+h*t*(1-t)*4)+xz(a)*(.059f+t*(.146f+.317f*randf(i,77)));
      float r=(.008f+.022f*randf(i,2))*g;
      s.oval(q,X*r,Y*(r*1.53f),Z*r,i%3?foam:cobalt,7,5);
   }
 }
}
void drafting(Press&s){
 s.patch(29,27,Ink(0x154047,DESK),[&](float u,float v){
   return V(32*u-16,0,7-15*v);
 });
 s.patch(9,18,Ink(0x154047,DESK),[&](float u,float v){
   float t=1.56f*v;
   return V(32*u-16,5*(1-cosf(t)),-8-5*sinf(t));
 });
 for(int side=0;side<2;side++){
   int dir=side?1:-1;
   Basis pin{{0,.004f,-D+(side?-.834f:.167f)}};
   s.ring(pin.p,Z,X*dir,2*D-.023f,2*D+.021f,-.024f,unfold+.244f,.008f,iron,78);
   s.arc(pin.p+Y*.002f,Z,X*dir,2*D+.093f,2*D+.104f,-.024f,unfold+.244f,honey,78);
   for(int i=0;i<62;i++){
     float angle=i*.02f;
     V r=Z*cosf(angle)+X*(dir*sinf(angle));
     s.rod(pin.p+r*(2*D+.105f),pin.p+r*(2*D+(i%5?.151f:.218f)),i%5?.0048f:.007f,honey,5,false);
   }
   for(float r:{.858f,1.573f,2.714f}){
     s.arc(pin.p,Z,X*dir,r,r+.009f,.0f,1.31f,Ink(0xb69558,GUIDE),49);
   }
 }
 // Two pencils with split lacquer, cedar cones and graphite points.
 for(int i=0;i<2;i++){
   Basis b=Basis{{-5.017f-.313f*i,.091f,-.273f-i*.043f}}.yaw(pi+.493f-.066f*i);
   s.tube(b.at(0,0,-2.637f),b.at(0,0,1.629f),.09f,.09f,Ink(i?0xb54127:0xe9a245),6,true,false);
   s.tube(b.at(0,0,-2.641f),b.at(0,0,-2.875f),.091f,.023f,Ink(0xe0b880),6,true,false);
   s.tube(b.at(0,0,-2.875f),b.at(0,0,-2.985f),.023f,.003f,Ink(0x31303c),6,true,false);
   for(int j=0;j<3;j++)s.rod(b.at(0,0,1.352f+.036f*j),b.at(0,0,1.375f+.036f*j),.095f,gold,10);
 }
 // A compass rose in a knurled brass case.
 V a={4.529f,.025f,1.343f};
 s.rod(a-Y*.023f,a+Y*.106f,.812f,iron,76);
 s.rod(a+Y*.021f,a+Y*.065f,.826f,honey,76);
 s.rod(a+Y*.106f,a+Y*.112f,.738f,Ink(0xf7deb2),76);
 s.tor(a+Y*.123f,X,Z,.766f,.039f,honey,76);
 for(int k=0;k<72;k++){
   float angle=tau*k/72;V r=xz(angle);
   s.rod(a+Y*.114f+r*.702f,a+Y*.114f+r*(k%3?.655f:.607f),k%3?.005f:.011f,iron,5,false);
 }
 for(int k=0;k<8;k++){
   float angle=tau*k/8+.322f;V r=xz(angle),d=cross(r,Y),p=a+Y*.118f;
   s.tri(p-.073f*d,p+.073f*d,p+r*(k%2?.357f:.543f),Ink(0x254445));
 }
 V axis=xz(-1.208f),crossAxis=cross(axis,Y);
 for(int j:{-1,1})for(int k:{-1,1}){
   V p=a+Y*.144f;
   s.tri(p+axis*(k*.635f),p+crossAxis*(.082f*j),p+Y*.048f,Ink(k<0?0x274050:0xc0341c)*(j==1?1.f:.71f));
 }
 s.rod(a+Y*.123f,a+Y*.201f,.063f,gold,18);
 s.tor(a+X*.981f+Y*.054f,X,Z,.181f,.024f,gold,28);
}
V sediment(float h,float z,float x){
 // Mudstone, marl and iron oxide. Interbeds follow the same fold as
 // the principal strata and stress widens toward the lower boundary.
 constexpr float level[]={.41f,.463f,.626f,.738f,.782f,.917f,1.07f,1.137f,1.342f,1.435f,1.728f,1.842f,2.112f,2.158f,2.337f,2.620f,2.752f,3.098f,4.55f};
 constexpr unsigned colour[]={0x52253d,0xe78857,0x8a3334,0xc64432,0x67223a,0xcc4d30,0xf29a4a,0xffcf77,0xc37550,0xffe393,0xbd402a,0xf3955a,0xe25732,0xfcd68d,0x962f29,0xef772c,0xfcaf51,0xba3624,0xf88b48};
 int k=0;while(k<18&&h>level[k])k++;
 float next=level[k],last=k?level[k-1]:.05f;
 float g=(h-last)/(next-last);
 float lines=h*30+noise(z*2+.3f*x,h*9)*.32f;
 float t=.926f+.089f*g-.083f*bell((fract(lines)-.5f)*5.5f)+.072f*noise(z*2-x,h*76);
 float edge=ease(.024f,.002f,h-last),shine=ease(next-.044f,next,h);
 return rgb(colour[k])*(t-.35f*edge)+V(.163,.129,.079)*shine;
}
void take(int frame,int w,int h){
 float f=frame,slip=ease(3,41,f),open=control?0.f:ease(40,87,f),approach=ease(99,143,frame);
 Leaf L(0,slip,open),R(1,slip,open),end(1,1,1);
 V basin=end.current(1);basin.y=0;
 Press scene;
 drafting(scene);
 L.sculpt(scene);R.sculpt(scene);spring(scene,R,f,basin);
 Lens l(w,h);
 float arc=ease(0,106,frame),wide=ease(38,80,f);
 V centre=mix(V(-.152f+.256f*arc,1.171f+.114f*wide,-.183f-.696f*wide),V(1.71f,.973f,-1.088f),approach);
 V station={-3.32f+4.632f*arc-1.96f*approach,5.36f-2.426f*arc-.983f*approach,11.38f-3.06f*approach};
 l.view(centre+station,centre,9.922f+.481f*bell((f-61)/15.f)-.124f*wide-3.876f*approach,.024f*(1-arc));
 l.light({-.433f,.955f,.573f},{0,.7f,-1.f},13.1f,1736,.009f);
 auto paint=[&](Sample a){
    V p=a.p,n=a.n,r=a.ref,c=a.base;
    float sh=a.sh*sat(a.nl*1.19f),oc=1-.684f*a.ao;
    V ambient=V(.431,.348,.403)+V(.118,.179,.186)*sat(n.y);
    V sun=V(.682,.59,.419)*sh;
    if(a.m>=BED_L&&a.m<=CAP_R){
       const Leaf& wing=(a.m%2)?R:L;
       V q=wing.b.inv(p);float x=(q.x-faultX(q.y))/(1-(wing.side?1:-1)*faultX(q.y)/W),z=q.z;
       float grain=noise(29*x+34*z,49*q.y-28*z)+.62f*noise(114*z-107*x,96*q.y+46*x);
       float depth=q.y-fold(x,z)+.0045f*grain;
       c=sediment(depth,z,x);
       if(a.m>=CAP_L){
         float dust=ease(.39f,.96f,n.y);
         V sand=mix(rgb(0xec823d),rgb(0xffc779),sat(.379f+.741f*noise(x*4,z*4)+.294f*grain));
         c=mix(c,sand,dust*.893f);
         float bed=ease(.126f,.025f,channel(x,z));
         c=mix(c,rgb(0xbf835a),bed);
         return c*(ambient+.031f+sun)*oc+grain*.034f;
       }
       if(a.m==CUT_L||a.m==CUT_R){
         float rise=wing.side?ease(54,86+12*(z-vent),f):.53f;
         float depthHere=(q.y-head(z));
         float width=(.098f+.073f*bell((z+.856f)/.453f)+.032f*sinf(z*4.1f-1.1f))*window(-1.923f,-1.553f,vent+.019f,vent+.446f,z);
         float inside=width-abs(depthHere+.017f*sinf(8.6f*z));
         float water=ease(-.0f,.014f,inside)*ease(-1.905f,-1.748f,z);
         float pore=noise(z*46,q.y*41);
         float t=(q.y-head(z))/.132f+.022f*pore;
         float streak=sin(18*z-4.25f*t+1.42f*sinf(10*z+t*7)-(f+9)*.49f);
         V fluid=mix(rgb(0x064961),rgb(0x23f6ef),sat(.478f+.417f*t+.148f*streak+.102f*pore));
         fluid+=V(.676,.724,.419)*bell((inside-.018f)*76)*ease(-.02f,.047f,depthHere);
         fluid+=V(.37,.83,.81)*(pow8(sat(streak))*.32f+.054f*pore);
         V chalk=V(1.22,.85,.477)*bell((inside+.019f)*46)*ease(.0f,.015f,width);
         float amount=water*ease(.0f,.82f,rise);
         return mix((c*(ambient+sun+.174f)+chalk+grain*.033f)*oc,fluid*(.646f+.337f*rise),amount);
       }
       return c*(ambient+sun+.089f)*oc+grain*.028f;
    }
    if(a.m==DESK){
       float lines=min(abs(p.x*.8f-roundf(p.x*.8f)),abs(p.z*.8f-roundf(p.z*.8f)));
       float g=fbm(p.x*.246f,p.z*.301f,3);
       float contours=ease(.053f,.012f,abs(fract(8*g+.5f)-.5f));
       float grain=noise(p.x*61,p.z*69);
       c+=V(.043,.047,.038)*g+V(.079,.083,.055)*contours+V(.092,.093,.071)*ease(.009f,.002f,lines)+grain*.026f;
       V backdrop=V(.054f,.201f,.232f)+V(.024f,.061f,.053f)*g;
       return mix(c*(ambient+sun)*oc,backdrop,ease(-4.14f,-8.02f,p.z));
    }
    float glint=pow16(sat(dot(r,l.sun.dir)));
    if(a.m==BRASS){
       float env=.687f+.307f*sat(r.y)+.263f*sh+.219f*bell((r.y-.42f)*8);
       return (c*env+V(.862,.699,.441)*(glint+.19f*pow8(1-a.nv)))*oc;
    }
    if(a.m==CLEAR){
       float ramp=.5f+.5f*sinf(14*r.y+8*r.x+1.5f*sinf(10*p.y-(f+9)*.57f));
       float spec=pow8(ramp)*.352f+pow4(1-a.nv);
       V liquid=mix(rgb(0x005478),rgb(0x3aece4),.319f+.376f*ramp+.241f*sat(.3f+r.y));
       return liquid+V(.811,.884,.741)*(glint+.141f*sh+spec);
    }
    if(a.m==SPRAY)return c*(.861f+.339f*sh);
    return c*(ambient+.077f+sun)*oc;
 };
 l.shoot(scene,paint,[](V){return V(.055,.161,.172);});
 l.lensblur(l.cam.focus,21.7f,1.286f,9.46f);
 l.f.halo(.081,.837,.012f);
 l.print(.687,.009f,.862,1.072f);
}
}
