// One leaf keeps its identity through pigment loss, abscission, flight,
// impact and a long ride in a slow eddy. The creek carries the whole tree.
namespace D {
enum Material{STONE=1,MOSS,BARK,WATER,RAIN,WOOD,SHORE,PINE,ROOT,LEAF=20};
float storm(float t){return ease(.302f,.437f,t)*ease(.761f,.568f,t);}
float channel(float z){return -.28f*sinf(.83f*z-.72f);}
float bank(float x,float z){
 float r=abs(x-channel(z));
 return -.17f+.594f*ease(1.354f,2.654f,r)+.227f*fractal(x*.87f,z*.86f,3)*ease(1.048f,2.734f,r)+.12f*max(0.f,r-2);
}
float water(float x,float z,float t){
 float phase=z-6.74f*t;
 return .014f*noise(4.86f*x+1.56f*t,2.981f*phase)+.0071f*noise(8.141f*x,10.71f*phase)+.0047f*noise(17*x+7*t,22*z-51.3f*t);
}
struct Boulder{
 V p,r;
 float surface(V q)const{
   float k=1-sq((p.x-q.x)/r.x)-sq((p.z-q.z)/r.z);
   return k>0?p.y+sqrtf(k)*r.y:-1;
 }
};
const Boulder rocks[]={
 {{-1.03f,-.137f,2.352f},{.54f,.467f,.651f}},{{.95f,-.131f,.21f},{.452f,.457f,.538f}},
 {{-.797f,-.118f,-.921f},{.311f,.354f,.454f}},{{1.25f,-.14f,2.61f},{.51f,.423f,.634f}},
 {{-.67f,-.11f,-3.74f},{.53f,.5f,.718f}},{{1.28f,-.16f,-1.9f},{.62f,.44f,.753f}},
 {{-.423f,-.047f,3.56f},{.74f,.474f,.441f}}
};
V gust(V p,float t){
 float l=ease(-1.81f,1.14f,p.x);
 float phi=t*18.121f+p.z*.761f+p.y*.973f;
 float g=.271f*sinf(phi)+.784f*storm(t)*sinf(2.22f*phi);
 return V(.093f*g,-.091f*g-.166f*storm(t),.064f*cosf(phi))*l;
}
struct Twig {V a,b,c,d;float r1,r2;int depth;};
V twigPoint(const Twig&t,float u){return bez(t.a,t.b,t.c,t.d,u);}
struct Pose{V node,tip,side,n;};
struct Leaf{
 V base;
 float angle,rise,tilt,r,start,shed,hue,fall,thud;
 V release,impact,drift;
 bool afloat=false;
 int group=-1,slot=0;
 float theta=0;
 std::array<V,144> path;
 Pose pose(float t)const{
   float m=sin(23.56f*t+1.277f*angle+base.x*2);
   V node=base+gust(base,t);
   V tip=unit(xz(angle+.1f*m)+Y*(rise+.183f*m+.431f*storm(t)*sinf(39*t+angle)));
   V side=rotate(unit(cross(tip,Y)),tip,tilt+.192f*m+.45f*storm(t)*cosf(t*38+angle));
   return {node,tip,side,cross(side,tip)};
 }
};
struct Autumn{
 vector<Twig> limbs;
 vector<Leaf> leaf;
 struct Eddy{V p;int count=0;std::array<V,144> path;};
 vector<Eddy> eddies;
 Autumn(){limbs.reserve(360);leaf.reserve(2200);grow();floatDown();}
 void grow(){
   Twig trunk={{-2.427,-.329,-.163},{-2.818,1.51,.16},{-2.032,2.084,.381},{-1.972,4.939,-.262},.443f,.133f,0};
   limbs.push_back(trunk);
   V ends[]={{1.574,3.139,.881},{2.77,3.694,-.64},{.083,3.31,-1.941},{1.838,4.74,-2.87},
      {2.369,4.749,.63},{.551,2.678,1.417},{-2.91,4.641,.914},{1.841,3.87,-1.162},{-.457,5.318,1.07},{-1.714,3.617,-2.113}};
   for(int i=0;i<10;i++){
     V p=twigPoint(trunk,.418f+i*.0561f);
     V e=ends[i];
     Twig major={p,p+V(.76f,1.12f,.211f*signedf(i,11)),e-V(1.161f,.282f,.472f*signedf(i,7)),e,.142f-.0071f*i,.019f,1};
     limbs.push_back(major);
     float entry=.022f+.249f*randf(i,29);
     for(int j=0;j<8;j++){
       int id=i*8+j;
       float u=.269f+.1033f*j;
       V root=twigPoint(major,u);
       float side=j%2?1:-1;
       V D(.465f+.307f*signedf(id,8),.241f+.49f*signedf(id,9),side*(.27f+.521f*randf(id,11)));
       V now=root+D;
       now.z=min(i==5?1.919f:1.268f,now.z);
       Twig sprig={root,root+D*.398f+Y*.147f,now-D*.39f+Y*.083f,now,.037f-.0016f*j,.008f,2};
       limbs.push_back(sprig);
       for(int k=0;k<4;k++){
         int n=id*4+k;
         V a=twigPoint(sprig,.27f+k*.24f);
         float dir=k*2.411f+id*1.313f;
         V dd=xz(dir)*(.213f+.336f*randf(n,7))+Y*(.123f+.36f*signedf(n,8));
         V end=a+dd;end.z=min(i==5?2.058f:1.51f,end.z);
         Twig branch={a,a+dd*.314f+Y*.11f,end-dd*.242f+Y*.057f,end,.012f,.0027f,3};
         limbs.push_back(branch);
         float season=entry+.067f*(1-u)+.022f*signedf(id,18)+.011f*signedf(n,14);
         float contact=.352f+.136f*randf(n,53)+.021f*randf(id,48);
         for(int m=0;m<(i==5?6:5);m++){
           int h=6*n+m;
           Leaf l{};
           l.base=twigPoint(branch,.19f+(i==5?.162f:.202f)*m);
           l.angle=dir+(m%2?1.f:-1.f)*(.49f+.74f*randf(h,77))+.214f*signedf(h,9);
           l.rise=-.296f+.517f*signedf(h,12);
           l.tilt=.957f*signedf(h,16);
           l.r=(i==5?.077f:.053f)+.054f*randf(h,21);
           l.start=i==5?.132f+.067f*signedf(n,21):season+.024f*signedf(h,22)-.043f;
           l.shed=contact+.073f*randf(h,23)+.094f*fourth(randf(h,3));
           l.hue=randf(h,71);l.theta=l.angle+4.733f*signedf(h,15);
           auto pose=l.pose(l.shed);
           l.release=pose.node+pose.tip*(.93f*l.r);
           l.drift={.377f+.73f*signedf(h,33),0,.132f+.608f*signedf(h,48)};
           l.impact=l.release*V(1,0,1)+l.drift;
           l.impact.y=bank(l.impact.x,l.impact.z);
           for(auto&b:rocks)l.impact.y=max(l.impact.y,b.surface(l.impact));
           l.afloat=l.impact.y<.0071f&&abs(l.impact.x-channel(l.impact.z))<1.72f;
           l.impact.y=max(.007f,l.impact.y);
           float travel=max(.153f,l.release.y-l.impact.y);
           l.fall=.052f+travel/(6.f*(2.341f+.792f*randf(h,46)));
           l.thud=l.shed+l.fall;
           leaf.push_back(l);
         }
       }
     }
   }
 }
 static V velocity(V p){
   float x=p.x-channel(p.z),z=p.z;
   float f=1.501f-.793f*sat(sq(x*.593f))+.167f*noise(2.68f*x,2.04f*z);
   V v(-.397f*sinf(.89f*z+.961f)-.157f*x,0,f);
   for(auto &b:rocks){
     V k=(p-b.p)*V(1,0,1);
     float span=b.r.x,sign=b.p.x>0?-1:1;
     float r2=len2(k)/sq(span);
     if(r2>13.5f)continue;
     float split=gauss((k.z+.457f)/.557f)*gauss(k.x/(span+.24f));
     v.x+=sign*.86f*split;
     V tail=k-Z*(span*1.36f);
     float wake=expf(-len2(tail)/sq(span*1.24f));
     v=v*(1-.67f*wake)+V(tail.z,0,-tail.x)*(sign*2.38f*wake);
   }
   return v;
 }
 static V move(V p,float dt){
   V next=p+dt*velocity(p);
   for(auto &b:rocks){
      V q=next-b.p;
      float r=rad(q.x/b.r.x,q.z/b.r.z);
      if(r<1.004f&&r>1e-6f){
       next.x=b.p.x+q.x*1.004f/r;next.z=b.p.z+q.z*1.004f/r;
      }
   }
   return next;
 }
 void floatDown(){
   // Advected seed points follow the lee of the boulders. Arrival order
   // gives a leaf its overlapping position in the raft and a thin water gap.
   for(int j=0;j<4;j++)for(int i=0;i<3;i++){
      V centre=(i-1)*X*.933f+Z*(-3.421f+j*1.474f+.347f*signedf(i,j))+X*.281f*sinf(j*1.262f);
      Eddy e{};e.p=centre;
      for(int k=0;k<144;k++){
        if(k>88)centre=move(centre,6.f/143);
        e.path[k]=centre;
      }
      eddies.push_back(e);
   }
   vector<int> order(leaf.size());
   for(int i=0;i<int(order.size());i++)order[i]=i;
   std::sort(order.begin(),order.end(),[&](int a,int b){return leaf[a].thud<leaf[b].thud;});
   for(int i:order){
     Leaf &l=leaf[i];
     if(l.thud>=1||!l.afloat)continue;
     int first=clamp(int(ceilf(l.thud*143)),0,143);
     float dmin=1.716f;
     for(int k=0;k<int(eddies.size());k++){
       float d=len2(eddies[k].path[first]-l.impact);
       if(d<dmin){dmin=d;l.group=k;}
     }
     if(l.group>=0)l.slot=eddies[l.group].count++;
     V p=l.impact;
     for(int j=first;j<144;j++){
        float dt=(j==first?j/143.f-l.thud:1.f/143)*6;
        if(!control&&l.group>=0){
           float u=j/143.f;
           float radius=.0348f*sqrtf(l.slot+.5f);
           float angle=l.slot*2.39996f+u*6*(l.group%2?1.31f:-.73f);
           V aim=eddies[l.group].path[j]+xz(angle)*radius*V(.92f,0,1.231f);
           float k=1-expf(-dt*(7.914f+1.242f*signedf(i,144)));
           float limit=1.381f*dt/max(.001f,len(aim-p));
           p=mix(p,aim,min(limit,k));
        }
        p=move(p,dt);
        p.y=.0037f+water(p.x,p.z,j/143.f)+(!control&&l.group>=0?.0026f*(l.slot%9):0);
        l.path[j]=p;
     }
   }
 }
 Pose location(const Leaf &l,int id,float t,int f,float &floating)const{
    bool attached=t<=l.shed;
    auto o=l.pose(min(t,l.shed));
    V hub=(o.node+.93f*l.r*o.tip);
    V v=o.tip,w=o.side;
    floating=0;
    if(!attached){
      float u=sat((t-l.shed)/l.fall);
      float drop=(u-.213f*(1-expf(-u/.213f)))/.788948f;
      hub=l.release+l.drift*u+Y*((l.impact.y-l.release.y)*drop);
      hub+=xz(id*2.134f+u*8.41f)*(.283f*sinf(pi*u));
      float turn=min(.674f,u);
      float spinTime=turn-1.923077f*sq(max(0.f,turn-.414f));
      float roll=tau*(.893f+.751f*randf(id,18))*spinTime*(id%2?1:-1);
      V axis=unit(xz(.19f*id)+Y*.534f);
      v=rotate(v,axis,roll);w=rotate(w,axis,roll);
      float after=max(0.f,t-l.thud);
      float spin=l.theta+after*(1.146f+3.94f*signedf(id,773));
      V flat=xz(spin),side=unit(cross(flat,Y));
      if(u>.674f&&u<1){
         // Lock the end pose before slerping onto the surface. Otherwise
         // a fresh choice of shortest arc can flip the blade between frames.
         V a=cross(w,v);
         V pivot=unit(cross(v,flat)+cross(w,side)+cross(a,Y));
         float phi=acosf(clamp(.5f*(dot(v,flat)+dot(w,side)+dot(a,Y)-1),-1.f,1.f));
         float rot=ease(.674f,1.f,u)*phi;
         v=rotate(v,pivot,rot);w=rotate(w,pivot,rot);
      }
      if(t>=l.thud){
         v=flat;w=side;
         hub=l.afloat?l.path[f]:l.impact;
         floating=l.afloat?1:0;
      }
    }
    return {hub,v,w,cross(w,v)};
 }
};
struct Rings {
 static constexpr int w=377,h=471;
 static constexpr float pitch=.013f;
 vector<V> waves;
 Rings():waves(w*h){}
 void dab(V p,float r,float life,float contact){
   float cx=w*.5f+p.x/pitch,cz=h*.5f+p.z/pitch;
   float scale=1/r;
   int size=int(r/pitch*1.33f)+1;
   for(int j=max(0,int(cz)-size);j<=min(h-1,int(cz)+size);j++)
     for(int i=max(0,int(cx)-size);i<=min(w-1,int(cx)+size);i++){
       float x=(i-cx)*pitch,z=(j-cz)*pitch;
       float d=rad(x,z)*scale;
       if(d>1.33f)continue;
       V &a=waves[i+j*w];
       a.y=max(a.y,contact*ease(1.33f,.61f,d));
       float s=life*(gauss((d-.81f)/.079f)-.63f*gauss((d-.683f)/.104f))*scale;
       a.x+=x*s;a.z+=z*s;
     }
 }
 V at(V p)const{
   float x=w*.5f+p.x/pitch,z=h*.5f+p.z/pitch;
   if(x<0||x>=w-1||z<0||z>=h-1)return O;
   int k=int(x)+int(z)*w;
   return mix(mix(waves[k],waves[k+1],x-int(x)),mix(waves[k+w],waves[k+w+1],x-int(x)),z-int(z));
 }
};
struct Ravine{
 Rings rings;
 Frame mirrored{1,1};
 const Autumn &year;
 float t,tilt,rain;
 int f;
 Camera cam;
 Sun sun;
 Scene s;
 struct Blade{V hub,tip,side;float size,phase,wet,hue;};
 vector<Blade> blades;
 Ravine(const Autumn&a,int frame,float time):year(a),t(time),tilt(ease(.414f,.791f,t)),rain(storm(t)),f(frame){
    s.tris.reserve(596000);
    blades.reserve(year.leaf.size());
    float pitch=.659f+.036f*sinf(5.34f*t)-1.171f*tilt-.086f*ease(.737f,1,t);
    V eye(-.167f+.224f*t,.839f-.137f*tilt,3.373f+.069f*t);
    V look=unit(V(.113f*cosf(4.38f*t)-.073f*tilt,sinf(pitch),-cosf(pitch)));
    cam.look(eye,eye+look*mix(3.33f,1.561f,tilt),64.8f+7.993f*tilt,.042f*sinf(6.289f*t)-.046f*tilt);
    sun={unit(V(.389f,.751f,-.764f)),{0,1.251f,.987f},7.938f,1810,.0017f};
 }
 bool visible(V p,float r)const{
    V q=cam.b.inv(p);
    if(q.z<-r)return false;
    float m=tanf(cam.fov*pi/360);
    return abs(q.x)<m*q.z+r*1.73f&&abs(q.y)<.5625f*m*q.z+r*1.76f;
 }
 void hills(){
    mesh(s,123,103,[&](float u,float v){
       float x=22*u-11,z=18*v-13;
       return V(x,bank(x,z),z);
    },[](float,float){return Ink(0x576844,SHORE);},false);
    auto stone=[&](V p,V r,int id,int res){
       auto patch=[&](float u,float v){
         float a=u*tau,b=pi*(v-.5f);
         V q=V(powSign(cosf(a)*cosf(b),.837f),powSign(sinf(b),.771f),powSign(sinf(a)*cosf(b),.812f));
         V h=q*(1+.073f*f3(q*2.743f+V(id,3,0),3));
         return p+r*V(h.x+.121f*h.y,h.y+.133f*h.x,h.z);
       };
       mesh(s,res,res*2/3,patch,[&](float,float){return Ink(mix(rgb(0x27353b),rgb(0x867871),randf(id,14)),STONE);});
       if(res>20){
         for(int j=0;j<(id==0?12480:2137);j++){
            V pt=patch(randf(j,9),.571f+.416f*randf(j,41));
            if(pt.y<.126f||!visible(pt,.068f))continue;
            V root=pt-Y*.008f;
            float g=sat(.487f+.657f*noise(pt.x*14,pt.z*15));
            V tip=root+V(.013f*signedf(j,11),.017f+.023f*randf(j,5)*g,.008f*signedf(j,18));
            V width=xz(randf(j,29)*tau)*(.0017f+.0037f*randf(j,30));
            s.stri(root-width,root+width,tip,Y,Y,unit(tip-root),Ink(mix(rgb(0x233618),rgb(0x9ba340),g*randf(j,26)),MOSS));
         }
       }
    };
    for(int i=0;i<7;i++)stone(rocks[i].p,rocks[i].r,i,32);
    for(int i=0;i<233;i++){
       float z=-11.17f+14.451f*randf(i,7),d=1.47f+4.824f*sq(randf(i,43));
       float x=(i%2?d:-d)+channel(z);
       float r=(.073f+.722f*sq(randf(i,12)))*(.437f+.647f*ease(1.35f,2.42f,d));
       V p(x,bank(x,z)-.1f,z);
       if(!visible(p,r*2.18f))continue;
       stone(p,{r,.74f*r,1.47f*r},i+20,13);
    }
    for(int i=0;i<149;i++){
       float x=signedf(i,71)*14.41f,z=-19.314f+18.462f*randf(i,58);
       if(z>-5&&abs(x)<3.81f)continue;
       float h=6.311f+9.119f*randf(i,31);
       V root(x,-.331f,z),top=root+V(1.341f*signedf(i,23),h,.841f*signedf(i,18));
       float r=.069f+.31f*sq(randf(i,3));
       s.tube(root,top,r,r*.217f,Ink(0x39343c,BARK),8);
       for(int b=0;b<11;b++){
         V centre=mix(root,top,.26f+b*.066f);
         float radius=(.681f+1.246f*randf(i,26))*(1-.057f*b);
         for(int j=0;j<9;j++){
            V wing=xz(j*2.39996f+b*.617f+i*.944f),tail=unit(cross(wing,Y));
            float span=radius*(.591f+.416f*randf(j,i+b));
            V a=centre+wing*span-Y*(.437f+.106f*randf(j,b));
            V w=tail*span*.317f;
            Ink ink(mix(rgb(0x123640),rgb(0x4f7954),randf(j,b+i)),PINE);
            s.tri(centre+Y*.516f,a-w,a,ink);
            s.tri(centre+Y*.516f,a,a+w,ink);
            s.tri(centre-Y*.159f,a,a-w,ink);
            s.tri(centre-Y*.159f,a+w,a,ink);
         }
      }
    }
    for(int k=0;k<3;k++){
       mesh(s,127,22,[&](float u,float v){
         float x=(u-.5f)*86,z=-19.61f-14.21f*k-(.535f+2.129f*v)*fractal(x*.174f,5+k);
         float h=5.711f+4.61f*k+4.673f*fractal(x*.103f,2+k,5)+.83f*fractal(x*.891f,5+k);
         return V(x,-1+h*v,z+v*.734f);
       },[](float,float){return Ink(0x365860,WOOD);},false);
    }
    mesh(s,159,176,[&](float u,float v){
      float x=(u-.5f)*5.85f,z=-9.687f+13.31f*v;
      return V(x,water(x,z,t),z);
    },[](float,float){return Ink(0x314b58,WATER);},false);
 }
 // The projecting foot follows the bank down to the creek. The underside
 // of every root is buried in that same height field, with a soft occlusion
 // skirt on the surrounding moss to keep even the narrow forks grounded.
 static constexpr int soilGrid=227;
 static constexpr float soilStep=.017f;
 vector<float> rootShade=vector<float>(soilGrid*soilGrid);
 float contact(V p)const{
   float x=(p.x+4.41f)/soilStep,z=(p.z+2.02f)/soilStep;
   if(x<0||z<0||x>=soilGrid-1||z>=soilGrid-1)return 0;
   int k=int(z)*soilGrid+int(x);
   return mix(mix(rootShade[k],rootShade[k+1],x-int(x)),mix(rootShade[k+soilGrid],rootShade[k+soilGrid+1],x-int(x)),z-int(z));
 }
 void rootprint(V p,float width,float density){
   float x=(p.x+4.41f)/soilStep,z=(p.z+2.02f)/soilStep;
   int cells=int(2.1f*width/soilStep)+1;
   for(int j=max(0,int(z)-cells);j<=min(soilGrid-1,int(z)+cells);j++)
   for(int i=max(0,int(x)-cells);i<=min(soilGrid-1,int(x)+cells);i++){
      float k=(sq(i-x)+sq(j-z))*sq(soilStep/width);
      float &a=rootShade[i+j*soilGrid];
      a=max(a,density*expf(-k));
   }
 }
 void buttress(const Twig&b){
   V bole=twigPoint(b,.177f);
   rootprint(bole,.941f,.927f);
   mesh(s,79,87,[&](float u,float v){
      V p=twigPoint(b,v);
      p.y-=.984f*ease(.166f,.0f,v);
      float cuff=ease(1.389f,.267f,p.y);
      float a=tau*u+.038f*sinf(p.y*3.813f+2*tau*u);
      float lobes=.076f*sinf(7*a+1.34f*p.y)+.063f*sinf(11*a-.72f*p.y);
      float r=mix(b.r1,b.r2,v)*(1+.062f*noise(v*18,6.2f))+.041f*noise(9*cosf(a)+6*sinf(a),2.46f*p.y);
      r+=cuff*(.262f+lobes);
      return p+gust(p,t)+xz(a)*r;
   },[](float,float){return Ink(0x32222a,ROOT);});
   // Long exposed roots split into smaller branches and descend at different
   // angles. Build each cross section in the local frame of the soil.
   auto spread=[&](int id,V a,V dir,float length,float r,float lift,float curl){
      V side=cross(dir,Y);
      float roll=randf(id,17)*tau;
      auto centre=[&](float u){
        float w=curl*sq(u)+.069f*length*sinf(6.41f*u+roll)*sinf(pi*u);
        return a+length*u*dir+side*w;
      };
      auto width=[&](float t){return r*(1-.725f*t-.24f*sq(t))*(1+.169f*noise(t*6+2,id));};
      auto root=[&](float u,float v){
         V p=centre(v);
         float w=width(v);
         V perp=unit(cross(centre(v+.01f)-centre(v-.01f),Y));
         float k=cosf(tau*u);
         p+=perp*(w*k);
         float soil=bank(p.x,p.z);
         float high=lift*sq(ease(.771f,0,v))+(1.28f+.31f*noise(v*9,id))*w;
         float bury=.119f+.083f*ease(.651f,1.f,v);
         p.y=soil+mix(-bury,high,.5f+.5f*sinf(tau*u))-.116f*ease(.72f,1,v);
         return p;
      };
      mesh(s,r>.1f?17:9,r>.1f?34:16,root,[](float,float){return Ink(0x3c2420,ROOT);});
      for(int j=0;j<=29;j++){
        float u=j/29.f;
        rootprint(centre(u),width(u)*1.56f+.063f,.847f*ease(1,.754f,u));
      }
      return centre(.508f);
   };
   for(int i=0;i<11;i++){
     float a=-1.051f+.573f*i+.081f*signedf(i,7);
     V d=xz(a);
     float length=.887f+.37f*randf(i,4);
     if(i==2||i==5)length+=.269f;
     float r=.118f+.103f*randf(i,18);
     V p=spread(i,bole+d*.184f,d,length,r,.579f+.388f*randf(i,21),.208f*signedf(i,5));
     for(int sign:{-1,1}){
       float phi=a+sign*(.244f+.188f*randf(i,sign));
       spread(i+19+sign*177,p,xz(phi),.539f+.348f*randf(i,32+sign),r*.483f,.052f,.092f*sign);
     }
   }
   for(int i=0;i<11657;i++){
      V p=V(-2.723f+1.43f*signedf(i,7),0,1.49f*signedf(i,11));
      p.y=bank(p.x,p.z);
      if(p.y<.006f||!visible(p,.097f))continue;
      float shade=contact(p);
      if(shade>.744f||shade<.067f)continue;
      float f=noise(p.x*8.72f,p.z*9.1f);
      V q=p+V(.021f*signedf(i,13),.032f+.058f*randf(i,28)+.036f*f,.037f*signedf(i,14));
      V w=xz(i*2.39996f)*.013f;
      V c=mix(rgb(0x243419),rgb(0xc4a84b),sat(randf(i,12)*.611f+.277f*f));
      s.stri(p-Y*.043f-w,p-Y*.043f+w,q,Y,Y,unit(q-p),Ink(c*(1-.91f*shade),MOSS));
   }
 }
 void maple(){
   for(auto &b:year.limbs){
     if(b.depth==0){buttress(b);continue;}
     int n=b.depth>2?4:b.depth==2?6:17;
     int m=b.depth>1?5:13;
     tube(s,n,m,[&](float u){
        V p=twigPoint(b,u);
        return p+gust(p,t);
     },[&](float u){
        float size=mix(b.r1,b.r2,u);
        return V(size*(1+.094f*noise(19*u,b.a.x*14)));
     },Ink(0x47303a,BARK));
   }
   static const V rims[]={
     {0,-.337,0},{.12,-.385,0},{.251,-.579,0},{.26,-.411,0},{.681,-.718,0},{.517,-.391,0},
     {.751,-.431,0},{.497,-.213,0},{.344,-.091,0},{.752,-.082,0},{.978,-.027,0},{.841,.064,0},
     {1.173,.472,0},{.789,.419,0},{.841,.61,0},{.562,.478,0},{.309,.373,0},{.39,.663,0},
     {.464,.941,0},{.272,.733,0},{.26,1.081,0},{.145,.93,0},{.108,1.162,0},{.05,1.134,0},{0,1.412,0}
   };
   for(int i=0;i<int(year.leaf.size());i++){
     auto &l=year.leaf[i];
     float wet;
     Pose pose=year.location(l,i,t,f,wet);
     V p=pose.node,v=pose.tip,w=pose.side,n=pose.n;
     if(!visible(p,l.r*1.72f)&&cam.b.inv(p).z<-.24f&&wet)continue;
     if(wet){
       rings.dab(p,l.r*1.047f,.011f,1.f);
       float life=(t-l.thud)*12.451f;
       if(life<1)rings.dab(l.impact+Z*(life*.392f),.073f+.317f*life,.139f*(1-life),0);
     }
     float phase=ease(l.start,l.start+.115f,t);
     int k=blades.size();
     blades.push_back({p,v,w,l.r,phase,wet,l.hue});
     Ink ink(V(1),LEAF+k);
     float turn=.096f+.203f*randf(i,58);
     float cup=.167f*signedf(i,73);
     auto leaf=[&](V q){
       float u=q.x,h=q.y;
       float warp=turn*abs(u)+cup*h*h+.097f*sinf(8.617f*u+2.13f*h)*abs(u);
       if(wet)warp=.014f*abs(u)+.031f*max(0.f,h-.43f)*sq(h)+.053f*sq(u)*(.621f+.438f*sinf(i+3*h));
       float flutter=.086f*sq(h)*sinf(38*t+4*h+i);
       V pt=p+l.r*(u*w+h*v+n*(warp+flutter*(1-wet*.917f)));
       if(wet)pt.y+=.953f*(water(pt.x,pt.z,t)-water(p.x,p.z,t));
       return pt;
     };
     V root=t<=l.shed?p-.93f*l.r*v:leaf(V(0,-.93f,0));
     s.tube(root,leaf(rims[0]),.017f*l.r,.013f*l.r,Ink(0x995125,BARK),3,false);
     float depth=cam.b.inv(p).z;
     int lod=(depth<4.13f&&visible(p,l.r*1.65f))?1:2;
     for(int sign:{-1,1}){
       V last=leaf(rims[0]);
       V mid=leaf(rims[0]*.562f);
       for(int j=lod;j<=24;j+=lod){
         V q=rims[j];q.x*=sign;
         V outer=leaf(q);
         if(lod==1){
            V a=leaf(.562f*q);
            s.tri(p,mid,a,ink);
            s.quad(mid,last,outer,a,ink);
            mid=a;
         }else s.tri(p,last,outer,ink);
         last=outer;
       }
     }
   }
 }
 void drizzle(){
   if(rain<.001f)return;
   for(int i=0;i<5800;i++){
     float u=fract(t*(6.341f+1.389f*randf(i,8))+randf(i,7));
     float x=signedf(i,17)*4.087f,z=3.62f-11.61f*randf(i,19);
     V a(x+u*.578f,(1-u)*6.721f,z-u*.861f);
     if(i%13==0)rings.dab(V(x+.578f,0,z-.861f),.022f+u*.146f,rain*.146f*(1-u),0);
     if(!visible(a,.234f))continue;
     float d=(.0014f+.0021f*randf(i,9))*rain;
     V v=V(.014f,-.164f,-.018f)*(.512f+.632f*randf(i,28));
     s.tube(a,a+v,d,.17f*d,Ink(0xc1ddde,RAIN),3,false);
   }
 }
 void reflectBank(int w,int h){
   if(tilt<.168f)return;
   Scene proxy;proxy.tris.reserve(135000);
   for(auto&g:s.tris){
     if(g.ink.mat>=LEAF||g.ink.mat==RAIN||g.ink.mat==WATER||g.ink.mat==MOSS)continue;
     if(min({g.p.y,g.q.y,g.r.y})<-.046f)continue;
     proxy.tris.push_back(g);
   }
   Camera reflected=cam;
   reflected.b.p.y*=-1;reflected.b.x.y*=-1;reflected.b.y.y*=-1;reflected.b.z.y*=-1;
   mirrored=Frame(w/2,h/2);
   Raster r(w/2,h/2);Sun overcast=sun;overcast.resolution=0;r.draw(proxy,reflected,overcast);
   for(int i=0;i<r.w*r.h;i++){
     V d=raydir(r,i%r.w,i/r.w);
     if(r.ids[i]<0){mirrored.pix[i]=sky(unit(d));continue;}
     auto &m=proxy.tris[r.ids[i]].ink;
     float h=sat(.38f+.6f*unit(r.normal[i]).y);
     float depth=1/r.z[i];
     V c=m.color*(.387f+.347f*h);
     mirrored.pix[i]=mix(c,V(.536,.681,.708),ease(2.17f,14.449f,depth)*.821f);
   }
   mirrored.blur(1);
 }
 V sky(V d)const{
   float glow=dot(unit(d),sun.dir);
   float rays=shine(glow);
   float mist=.136f*fractal(d.x*4.351f+.684f*t,d.y*7.921f,3);
   V base=mix(rgb(0xffeccd),rgb(0x599cc1),ease(.08f,.88f,d.y+mist));
   base=mix(base,rgb(0xa1b4be),rain*.684f);
   return base+V(.71f,.417f,.234f)*(rays+1.871f*shine(eighth(glow)))*(1-.791f*rain);
 }
 V surface(Pixel a,const Raster&r)const{
    a.ao*=ease(28,52,float(min({a.x,a.y,r.w-a.x-1,r.h-a.y-1})));
    V p=a.p,n=a.n;
    float sh=.163f+.837f*a.l;
    float sun=sat(a.nd)*sh,rm=1-a.nv;
    int m=a.ink.mat;
    float haze=ease(2.381f,21.1f,a.d)*.846f;
    V air=mix(rgb(0xffd5a9),rgb(0x69879a),rain*.688f);
    if(m==RAIN)return V(.657f,.791f,.811f)*(.783f+.287f*sh);
    if(m>=LEAF){
       const auto&b=blades[m-LEAF];
       V q=(p-b.hub)/b.size;
       float x=abs(dot(q,b.side)),y=dot(q,b.tip);
       float fibre=.778f*noise(x*37,y*41)+.494f*noise(143*x,121*y);
       float length=rad(x,y);
       float vein=min(x,abs(y-.414f*x)*.918f);
       if(y>.721f*x)vein=min(x,abs(y-2.118f*x)*.411f);
       if(y<0)vein=min(x,abs(y+1.06f*x)*.717f);
       float width=.014f*(1-ease(.18f,1.38f,length));
       float web=ease(width+.013f,width,vein);
       float minor=sin(42.1f*(length-.786f*vein)+.53f*fibre);
       float pattern=.126f*noise(9.13f*x,7.72f*y)+.074f*fibre+.099f*eighth(minor)-.219f*web-.112f*length;
       float g=sat(b.phase+(1-abs(2*b.phase-1))*(.248f*fibre+.379f*length-.232f));
       V green=mix(rgb(0x3f8724),rgb(0xb0c63a),b.hue);
       V red=mix(rgb(0xad0921),rgb(0xff5c08),.981f*sq(b.hue));
       V col=mix(green,rgb(0xffb70e),ease(.02f,.688f,g));
       col=mix(col,red,ease(.49f,.989f,g));
       col=mix(col,rgb(0xffcc63),.243f*web);
       float facing=abs(dot(n,this->sun.dir));
       float through=(.314f+.867f*sh)*facing;
       V shineColor=V(.39f,.32f,.314f)*fourth(shine(dot(n,unit(this->sun.dir-a.ray))));
       V key=V(1.095f,.953f,.707f)*(through+.178f*sun)*(1-.276f*rain)*(1-.342f*b.wet);
       V fill=V(.707f,.681f,.661f)*(.649f+.248f*abs(n.y));
       V c=col*(fill+key)*(1+pattern)+shineColor*(.163f+.421f*b.wet)*sh;
       if(b.wet){
          // Beads on waxy leaves remain attached to their individual blades.
          float kx=6.451f*x+2.18f*b.hue,ky=6.451f*y;
          int u=int(floorf(kx)),v=int(floorf(ky));
          float radius=randf(u+int(b.hue*49),v);
          if(radius>.921f){
             float rx=(fract(kx)-.5f)/.182f,ry=(fract(ky)-.5f)/.182f;
             float d=rx*rx+ry*ry;
             if(d<1)c=c*(.761f+.24f*(1-d))+V(1.02f,1.232f,1.36f)*gauss((rx+.34f)*2.92f)*gauss((ry-.37f)*3);
          }
       }
       c+=V(.23f,.093f,.041f)*through*fourth(rm);
       return mix(c*(1-.426f*a.ao),air,haze);
    }
    if(m==WATER){
       V ripple=rings.at(p);
       float high=noise(p.x*22.1f+1.33f*t,p.z*33.13f-26.4f*t)+.473f*noise(p.x*58,p.z*71-81.38f*t);
       float k=noise(7*p.x,15*p.z-11*t)+.412f*high;
       V w=unit(Y+.661f*n+V(k*.207f+ripple.x,0,.227f*k+ripple.z));
       V rd=reflect(a.ray,w);
       float u=.25f*a.x+mirrored.w*(.174f*w.x+.043f*high);
       float v=.25f*a.y+mirrored.w*(.281f*w.z-.044f*high);
       V banks=mirrored.bilerp(u,v);
       float flicker=fractal(rd.x*7.3f,rd.y*6.44f,3);
       float fresnel=.393f+.489f*sq(1-sat(-dot(w,a.ray)));
       V dye=mix(rgb(0x092936),rgb(0x2e6b6b),sat(.414f+.18f*k+.18f*flicker));
       V c=mix(dye,banks,fresnel);
       float path=gauss((rd.x-.096f)/.399f);
       float glitter=path*ease(.226f,.831f,k+.33f*flicker)*(.731f+.183f*high);
       c+=V(.721f,.891f,1.11f)*glitter*(.66f+.34f*sh);
       c+=V(.477f,.239f,.146f)*abs(ripple.z);
       c*=.676f+.391f*sh;
       c=mix(c,rgb(0x421d19),ripple.y*.583f);
       return c*(1-.614f*a.ao);
    }
    if(m==MOSS)return a.ink.color*(.818f+.473f*sun);
    if(m==PINE||m==WOOD){
       V c=a.ink.color*(.761f+.597f*sat(a.nd)+.116f*noise(p.x*17,p.y*34));
       return mix(c,air,haze);
    }
    if(m==ROOT||m==BARK){
       float bark=fractal(7.136f*p.x-21.833f*p.y+13.473f*p.z,9.371f*p.y-17*p.z,4)+.31f*noise(81*p.y,93*p.z);
       V c=mix(rgb(0x170f18),rgb(0x503137),sat(.627f+.41f*bark))*(.791f+.58f*sun);
       if(m==BARK||p.y>2.57f)return mix(c,air,haze);
       float y=p.y;
       float height=bank(p.x,p.z);
       float groove=fractal(25*p.x+19*p.z,y*3.54f+2*p.z,4);
       float fleck=noise(p.x*104,p.z*79+y*69);
       float moss=ease(.453f,.031f,y-height)*sat(.51f+groove*.537f+fleck*.256f);
       float shade=ease(.198f,.002f,y-height);
       V wood=mix(rgb(0x180f15),rgb(0x815040),sat(.341f+.31f*groove+.13f*fleck+.391f*n.y));
       wood=mix(wood,rgb(0x758638),.91f*moss);
       wood*=.67f+.36f*sat(n.y)+.31f*sun;
       float blend=ease(.776f,2.24f,y+.204f*groove);
       return mix(mix(wood*(1-.664f*shade)*(1-.373f*a.ao),c,blend),air,haze);
    }
    float moss=fractal(p.x*14+p.y*3,p.z*13+p.y*2,4)+.527f*noise(p.x*86,p.z*86+45*p.y);
    float grain=.137f*noise(83*p.x,65*p.y+73*p.z)+.086f*noise(201*p.x,196*p.y+183*p.z);
    float mossline=ease(.112f,.32f,p.y+.119f*moss)*ease(.121f,.743f,n.y);
    V rock=mix(a.ink.color,rgb(0x69813c),mossline);
    rock*=.772f+.148f*moss+grain;
    if(m==SHORE||m==STONE){
       float crease=contact(p)*ease(1.03f,.29f,p.y);
       rock*=1-.938f*crease;
    }
    return mix(rock*(.631f+.29f*n.y+.62f*sun)*(1-.423f*a.ao),air,haze);
 }
 Frame print(int w,int h){
   hills();maple();drizzle();reflectBank(w,h);
   Negative film(w,h,2);film.expose(s,cam,sun,*this,.111f);
   film.focus(cam.focus-.157f+tilt*.189f,7.64f-4.21f*tilt,.173f);
   film.f.halo(.263f,.679f,.018f);
   return film.print(.189f,.142f,.008f,.829f,.036f);
 }
};
Frame shoot(int w,int h,float t,int i){static Autumn a;Ravine shot(a,i,t);return shot.print(w,h);}
}
