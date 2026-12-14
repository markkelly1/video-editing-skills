// 84b | A signalling pair and a chorus. Voxel irradiance, root occlusion and glints in a brook.
namespace Pharos {
enum {RIDGE=M01,BANK,STREAM,FERN,COVER,LANTERN,WING,FACE,SPOT};
struct Glow {
 V rgb{},axis{};
 Glow operator+(Glow b)const{return {rgb+b.rgb,axis+b.axis};}
 Glow operator-(Glow b)const{return {rgb-b.rgb,axis-b.axis};}
 Glow operator*(float a)const{return {rgb*a,axis*a};}
};
constexpr int NX=77,NY=46,NZ=73;
constexpr float pitch=.212f;
V zero{-8,-.42f,-8.1f};
struct Voxel {
 Glow energy;
 float opacity;
};
vector<Voxel> voxels(NX*NY*NZ);
struct Fly {V p,axis;float s,flash,phase;};
vector<Fly> cloud;
int address(int x,int y,int z){return x+NX*(y+NY*z);}
V index(V p){return (p-zero)/pitch;}
void obstacle(V p,float r){
 V o=index(p);
 int w=int(r/pitch+1);
 for(int z=max(0,int(o.z)-w);z<=min(NZ-1,int(o.z)+w);z++)
 for(int y=max(0,int(o.y)-w);y<=min(NY-1,int(o.y)+w);y++)
 for(int x=max(0,int(o.x)-w);x<=min(NX-1,int(o.x)+w);x++){
    float d2=sq(x-o.x)+sq(y-o.y)+sq(z-o.z);
    if(d2<sq(r/pitch))voxels[address(x,y,z)].opacity=.77f;
 }
}
void radiance(V p,V tint,float power,float radius){
 if(power<.005f||control)return;
 V q=index(p);int w=int(radius/pitch+1);
 float r2=sq(radius/pitch);
 for(int z=max(0,int(q.z)-w);z<=min(NZ-1,int(q.z)+w);z++)
 for(int y=max(0,int(q.y)-w);y<=min(NY-1,int(q.y)+w);y++)
 for(int x=max(0,int(q.x)-w);x<=min(NX-1,int(q.x)+w);x++){
   V d=q-V{float(x),float(y),float(z)};
   float l=len2(d);
   if(l>r2)continue;
   float energy=power*sq(1-l/r2)/(1+.099f*l);
   for(float t:{.23f,.51f,.76f}){
     int ix=clamp(int(.5f+x+t*d.x),0,NX-1),iy=clamp(int(.5f+y+t*d.y),0,NY-1),iz=clamp(int(.5f+z+t*d.z),0,NZ-1);
     energy*=1-voxels[address(ix,iy,iz)].opacity;
   }
   auto &f=voxels[address(x,y,z)].energy;
   f.rgb+=tint*energy;f.axis+=d*(energy/sqrtf(l+.51f));
 }
}
Glow sample(V p){
 V q=index(p);
 int x=int(q.x),y=int(q.y),z=int(q.z);
 if(q.x<0||q.y<0||q.z<0||x>=NX-1||y>=NY-1||z>=NZ-1)return {};
 int i=address(x,y,z);
 auto row=[&](int a){return mix(voxels[a].energy,voxels[a+1].energy,q.x-x);};
 auto layer=[&](int a){return mix(row(a),row(a+NX),q.y-y);};
 return mix(layer(i),layer(i+NX*NY),q.z-z);
}
V sky(Stage&g,V d){
 float m=noise2(11*d.x,28*d.y)*.4f+noise2(6*d.x,6*d.y);
 return mix(rgb(0x0a1020),rgb(0x233f69),s(-.08f,.62f,d.y+.13f*m))*(1+.128f*m);
}
void light(Stage&g,Skin&f){
 int m=f.m;
 V p=f.p;
 if(m==LANTERN){
    float flash=f.uv.z;
    float c=s(.047f,.31f,abs(sinf(f.uv.x*11)));
    f.glow=V{.83f,1,.16f}*((12+flash*471)*(.26f+.74f*c))+
           V{1,.97f,.63f}*(flash*124*f.nv*c);
    f.c=rgb(0x45401a);f.sp=.01f;return;
 }
 if(m==STREAM){
    float wave=noise2(6.9f*p.x,27*p.z+.125f*g.frame),fine=noise2(17*p.x+1.6f,64*p.z+.16f*g.frame);
    V normal=norm(f.n+V{.027f*wave,0,.032f*wave+.014f*fine});
    V d=reflect(-f.e,normal);V flash{};
    f.n=normal;
    for(int i=0;i<2;i++){
       auto &a=cloud[i];V L=norm(a.p-p);
       float r=sq(L.x-d.x)+sq(L.y-d.y)*.24f+sq(L.z-d.z);
       flash+=V{1,.96f,.17f}*(a.flash*312*expf(-r*116));
    }
    Glow u=sample(p+d*1.8f),v=sample(p+d*3.3f),w=sample(p+d*5.f);
    float ripple=.67f+.24f*wave+.13f*fine;
    f.glow=flash+(u.rgb*.23f+v.rgb*.26f+w.rgb*.27f)*ripple+sky(g,d)*(.58f+.35f*ripple)+V{.29f,.56f,1}*(42*pow8(sat(d.y)));
    f.sp=.071f;return;
 }
 if(m==RIDGE||m==BANK){
   V q=p*V{8.3f,1.53f,8.3f};
   if(m==BANK)q=p*7;
   float a=noise(q),b=noise(q*3.8f+gray(a)),c=noise(p*63);
   f.n=norm(f.n+V{.27f*b,.12f*c,.24f*a});
   f.c=f.c*(.83f+.39f*a+.32f*b+.19f*c);
   f.sp=.017f;
 }
 if(m==COVER||m==FACE||m==WING){
   V d=reflect(-f.e,f.n);
   float spot=pow8(sat(dot(d,norm(V{-.48f,.83f,.74f}))));
   float s2=s(.068f,.008f,len2(d-norm(V{.69f,.72f,.36f})));
   f.glow=V{.59f,.86f,1}*(171*spot+173*s2+46*pow4(1-f.nv))+f.c*.21f;
   f.sp=.163f;
   if(m==WING)f.glow+=V{.58f,.94f,.76f}*(42*s(.3f,.01f,abs(cosf(13.7f*f.uv.x+4.5f*f.uv.y))));
 }
 if(m==FERN){
    f.pass=.56f;f.sp=.029f;
    float vein=s(.26f,.05f,abs(f.uv.x-.5f));
    f.c=f.c*(.86f+.23f*vein+.16f*noise2(f.uv.x*67,f.uv.y*34));
 }
 Glow e=sample(p);
 float fall=.251f+.749f*sat(dot(norm(e.axis),f.n));
 V c=f.c;
 f.glow+=e.rgb*(gray(.17f)+c*.006f)*((.34f+.66f*f.ao)*fall);
}
V baseTree(int i){
 if(i==0)return {-1.29f,0,-3.31f};
 if(i==1)return {3.87f,0,-2.08f};
 if(i==2)return {-4.25f,0,-.27f};
 if(i==3)return {4.27f,0,1.13f};
 return {10*bipolar(i*17),0,-5.44f-6.84f*rnd(i*29)};
}
float barkSize(int i){return i==0?1.07f:(i<4?.71f:.28f+.47f*rnd(i*11));}
V ridge(int i,int j,float u){
 V base=baseTree(i);
 float angle=tau*j/13.f+.61f*i;
 V side{cosf(angle),0,sinf(angle)};
 float r=barkSize(i);
 float spread=1.84f+1.43f*rnd(i*49+j+3);
 float wave=.16f*sinf(8*u+j);
 return base+r*(Y*(5.4f*sq(u)-.12f)+side*(.81f+spread*sq(1-u)-.41f*s(.66f,1,u))+.16f*X*sinf(5*u)+cross(Y,side)*wave);
}
void forest(Stage&g,float t){
 for(int i=0;i<29;i++){
   float r=barkSize(i);V b=baseTree(i);
   g.grid(RIDGE,i<4?57:13,i<4?48:13,[&](float u,float v){
      float h=v*12.52f,a=tau*u;
      float w=(.74f+.45f*expf(-h*.98f)+.063f*sinf(17*a+.53f*h)+.083f*cosf(7*a-.39f*h))*r;
      V p=b+V{w*cosf(a)+.13f*sinf(h*1.23f)+h*.018f,h,w*sinf(a)};
      return Vertex{p,mix(rgb(0x34272b),rgb(0x875544),.63f+.33f*sinf(a*11+.3f*h)),p};
   },true);
   if(i>4)continue;
   for(int m=0;m<21;m++)obstacle(b+Y*(.42f*m),.66f*r);
   for(int j=0;j<13;j++){
      g.loft(RIDGE,34,11,[&](float u){
        V p=ridge(i,j,u);
        float w=r*(.112f+.217f*sinf(pi*u)+.037f*cosf(12*u+j))*(1-.85f*s(.81f,1,u));
        V c=mix(rgb(0x5c3742),rgb(0x28635e),s(-.3f,.4f,noise(p*3)+.12f)*s(.91f,.46f,u));
        return Vertex{p,c,V{w*.67f,w*1.61f,0}};
      });
      for(int k=2;k<12;k++)obstacle(ridge(i,j,k/12.f),r*.214f);
      if(j%2==0){
        V v=b+Y*(r*(2.85f+.53f*cosf(j*1.24f)));
        V d=norm(V{cosf(j*1.62f),.86f,sinf(j*1.62f)});
        g.loft(RIDGE,21,14,[&](float u){V p=bez(v,v+Y*1.74f,v+d*5+Y*(1.1f+sinf(j*2)),u);float radius=r*(.57f*(1-u)+.062f)*(1+.078f*noise(p*4));return Vertex{p,rgb(0x4c3847),gray(radius)};});
      }
   }
 }
}
void fern(Stage&g,V root,V mid,V tip,int count,int seed){
  V green=rgb(0x22845b);
  auto path=[&](float u){return bez(root,mid,tip,u);};
  g.tube(FERN,15,6,path,rgb(0x788533),.021f,.004f);
  for(int i=1;i<=count;i++)for(int d:{-1,1}){
    float u=(i-.21f)/count;
    V a=path(u),T=norm(path(u+.003f)-path(u-.003f));
    V side=norm(cross(T,norm(V{.14f,.49f,1})));
    float l=(.089f+.46f*sq(sinf(pi*u)))*(.73f+.56f*rnd(i*11+seed));
    V b=a+l*(side*float(d)+T*.69f);
    g.grid(FERN,3,6,[&](float x,float v){
       float y=(x-.5f)*l*.28f*sinf(pi*v);
       V p=mix(a,b,v)+T*y+Y*(l*.28f*sinf(pi*v))+.74f*Z*abs(y);
       return Vertex{p,green*(.66f+.51f*v),{x,v,0}};
    });
  }
}
void river(Stage&g,float t){
 g.grid(STREAM,73,112,[&](float u,float v){
   float x=18*u-9,z=14*v-7;
   V p{x,.023f*noise2(x*6,z*7+t*.052f),z};
   return Vertex{p,rgb(0x123355),p};
 });
 for(int d:{-1,1})g.grid(BANK,76,92,[&](float u,float v){
   float z=12*v-6;
   float lip=1.66f+.42f*cosf(.67f*z);
   float x=.41f*sinf(z*1.39f)+.16f*z+d*(lip+8.1f*u-.37f+.38f*noise2(v*20,u*19));
   V p{x,-.21f+s(0,.29f,u)*(.49f+.51f*noise2(9*u,16*v))+.14f*noise2(x*4,z*5),z};
   return Vertex{p,rgb(0x376352),p};
 });
 for(int j=0;j<194;j++){
   int d=j%2==0?1:-1;
   float z=10*rnd(j*53)-5;
   V p{.41f*sinf(z*1.39f)+.16f*z+d*(1.66f+.42f*cosf(.67f*z)+.47f*bipolar(55*j)),.023f,z};
   float r=.061f+.341f*sq(rnd(j*77+1));
   g.ell(BANK,p,V{1.33f,.72f,1}*r,rgb(0x446474),ry(j),10,.24f);
   if(j<29&&abs(p.x)>1.55f)fern(g,p,p+Y*(r+.78f),p+V{d*.41f,.67f+.77f*rnd(j*23),.09f},10,j);
 }
}

void firefly(Stage&g,Fly a,int i,float t){
 bool hero=i<2;
 float amp=a.flash,size=a.s;
 M R=orient(a.axis,Y)*rz(.16f*sinf(t*.12f+a.phase));
 V o=a.p+R.z*(.34f*size);
 auto P=[&](V v){return o+R*(v*size);};
 V shell=rgb(0xb8491b),black=rgb(0x252448),honey=rgb(0xf9a43f);
 float open=i==0?s(49,69,t):1.f;
 int n=hero?32:7;
 g.globe(LANTERN,n,n/2+1,[&](V q,float u,float v){
    V p=q*V{.177f*(1+.21f*q.z),.142f,.34f};
    return Vertex{a.p+R*(p*size),{},{q.z,u,amp}};
 });
 if(!hero){
    g.ell(MATTE,P({0,.017f,.116f}),V{.192f,.155f,.25f}*size,black,R,6);
    g.ell(MATTE,P({0,.039f,.37f}),V{.183f,.144f,.12f}*size,shell,R,6);
    return;
 }
 g.globe(COVER,25,18,[&](V q,float u,float v){
    V p=q*V{.196f,.173f,.254f};
    return Vertex{P(p+Z*.123f),black,q};
 });
 g.globe(COVER,31,20,[&](V q,float u,float v){
   V c=mix(shell,honey,s(-.41f,.94f,q.z));
   c=mix(c,black,s(.32f,.1f,abs(q.x))*s(.82f,.14f,q.z));
   return Vertex{P(q*V{.211f,.181f,.185f}+V{0,.058f,.237f}),c*1.41f,q};
 });
 g.ell(FACE,P({0,.018f,.393f}),V{.16f,.136f,.153f}*size,black,R,24);
 for(int d:{-1,1}){
   g.ell(FACE,P({d*.128f,.047f,.416f}),V{.081f,.098f,.088f}*size,rgb(0x1a111a),R,21);
   auto ant=[&](float u){return P({d*(.078f+.27f*u),.12f+.13f*sinf(pi*u)+.107f*u*sinf(t*.27f+d),.42f+.41f*u});};
   g.tube(FACE,12,6,ant,black,.018f*size,.006f*size);
   for(int k=1;k<8;k++)g.ell(COVER,ant(k/7.f),gray(.016f*size),honey,R,8);
   for(int j=0;j<3;j++){
      V root=P({.106f*d,-.051f,.21f-.13f*j});
      V b=P({d*.308f,.037f+.043f*sinf(t*.19f+j),.341f-.29f*j});
      V c=P({d*.206f,-.223f-.14f*open,.48f-.34f*j+.068f*open*sinf(t*.26f+j)});
      g.bar(COVER,root,b,.019f*size,shell,7,.012f*size);
      V knee=mix(b,c,.38f)+R*V{.067f*d,-.029f,.119f*(j-1)}*size;
      g.bar(COVER,b,knee,.017f*size,honey,7,.011f*size);
      g.ell(COVER,knee,gray(.019f*size),shell,R,9);
      g.bar(COVER,knee,c,.012f*size,honey,7,.007f*size);
      g.filament(COVER,c,c-R.y*.072f*size,c+(R.z*.11f-R.y*.029f)*size,black,.009f*size);
   }
   for(int w=0;w<2;w++){
     float ampAngle=w?(.62f+.74f*sinf(t*1.27f+1.8f*i))*open:.57f*open;
     M tilt=rx(ampAngle)*ry(-d*(w?1.32f:.91f)*open);
     float span=w?.936f:.84f;
     g.grid(w?WING:COVER,hero?17:3,hero?25:4,[&](float u,float v){
       float x=(u-.5f)*powf(sinf(pi*min(v,.9999f)),.65f);
       V p{d*(x*(w?.32f:.221f)+.057f*v),sinf(pi*v)*(.072f-.163f*x*x),-span*v};
       V c=mix(w?rgb(0x50839e):rgb(0x352853),w?rgb(0xaab8aa):honey,s(.36f,.49f,abs(u-.5f)));
       return Vertex{P(V{.093f*d,.143f,.181f}+tilt*p),c,{u,v,0}};
     });
   }
 }
}
void chorus(Stage&g,float t){
 cloud.clear();
 // The same two points operate the beetles, their light deposits and the reflections.
 V rest{-1.82f,1.34f,4.04f};
 float flight=s(48,122,t);
 V p=rest+V{1.32f*flight,.74f*flight+.31f*flight*cosf(t*.129f)-.3f*pulse(60,79,87,106,t),-2.41f*flight};
 float a=.063f+.79f*pulse(3,12,18,27,t)+.88f*pulse(40,48,56,69,t)+.87f*pulse(81,94,112,134,t)+.47f*s(132,143,t);
 cloud.push_back({p,norm(V{.93f,.47f,-.13f+.44f*flight}),1.06f,a,0});
 V p2{1.58f+.32f*sinf(t*.063f)-.79f*s(74,133,t),2.26f+.38f*sinf(t*.095f)+.46f*s(92,143,t),2.57f-.58f*cosf(t*.074f)};
 float b=.067f+.93f*pulse(19,30,34,43,t)+.72f*pulse(52,63,68,79,t)+.77f*pulse(87,99,115,136,t)+.49f*s(133,143,t);
 cloud.push_back({p2,norm(V{-.87f,.28f+.31f*sinf(t*.11f),.42f}),.81f,b,2});
 fern(g,{-2.57f,0,4.27f},{-2.71f,1.86f,4.36f},rest+V{.21f,-.25f,0},19,878);
 vector<float> phase;
 for(int i=0;i<334;i++){
   int k=i*107;
   float ang=tau*rnd(k+1),height=.34f+5.61f*sq(rnd(k+2));
   V location;
   if(i<147){
      int tree=i%4;
      float r=barkSize(tree)*(.93f+.83f*rnd(k+3)+.8f*expf(-.73f*height));
      location=baseTree(tree)+V{cosf(ang)*r,height,sinf(ang)*r};
   }else location={6.94f*bipolar(k+2),.36f+4.26f*rnd(k+3),-5.91f+7.13f*rnd(k+4)};
   location+=V{.34f*cosf(t*.053f+ang),.19f*sinf(t*.084f+4*ang),.32f*sinf(t*.071f+ang)};
   float size=.081f+.206f*sq(rnd(k+6));
   cloud.push_back({location,norm(V{cosf(3*ang),.34f,sinf(3*ang)}),size,0,ang});
   phase.push_back(62+2.59f*len(location-p2)+4.34f*bipolar(k+9));
 }
 for(int iteration=0;iteration<2;iteration++){
   auto next=phase;
   for(int i=0;i<int(phase.size());i++){
      float sum=phase[i],mass=1;
      for(int j=0;j<int(phase.size());j++)if(i!=j){
        float r=len2(cloud[i+2].p-cloud[j+2].p);
        if(r>2.56f)continue;
        float w=sq(1-r/2.56f);
        sum+=phase[j]*w;mass+=w;
      }
      next[i]=mix(phase[i],sum/mass,.66f);
   }
   phase.swap(next);
 }
 for(int i=0;i<int(phase.size());i++){
    float time=t-phase[i];
    float s0=pulse(-6,7,23,37,time)+.59f*pulse(34,48,55,79,time);
    cloud[i+2].flash=(.7f+.3f*rnd(451*i+8))*s0;
 }
 for(int i=0;i<int(cloud.size());i++){
   Fly q=cloud[i];firefly(g,q,i,t);
   V tint=mix(V{.91f,.68f,.13f},V{.17f,1,.63f},rnd(i*43+12));
   float power=(i<2?341.f:236.f)*q.flash;
   radiance(q.p,tint,power,i<2?3.56f:2.04f);
 }
}
void scatter(Stage&g){
 // Forward-scattered light from the visible beetles. Smooth the aperture across near occluders.
 for(int i=0;i<int(cloud.size());i++){
   Fly a=cloud[i];
   if(a.flash<.001f)continue;
   V q=g.cam.project(a.p);
   if(q.z<.1f)continue;
   float k=g.cam.focal/(q.z*g.ss),cx=.5f*(g.w-1)+q.x*k,cy=.5f*(g.h-1)-q.y*k;
   float r=max(.0013f*g.w,a.s*k*.19f);
   float rad=i<2?r*4.68f:r*6.9f,visibility=0;
   for(auto offset:g.taps){
      int x=clamp(int(cx+r*offset.x),0,g.w-1),y=clamp(int(cy+r*offset.y),0,g.h-1);
      float z=g.depths[y*g.w+x].z;
      visibility+=s(q.z-a.s*.52f-.07f,q.z-a.s*.18f,z)/16;
   }
   if(visibility<.02f)continue;
   V hue=mix(V{1,.81f,.11f},V{.32f,1,.33f},rnd(31*i+7))*a.flash*visibility;
   for(int y=max(0,int(cy-rad));y<min(g.h,int(cy+rad));y++)
   for(int x=max(0,int(cx-rad));x<min(g.w,int(cx+rad));x++){
      float d=(sq(x-cx)+sq(y-cy))/sq(rad);
      float e=(i<2?37:128)*expf(-d*15)+25*expf(-d*4);
      g.image[y*g.w+x]+=hue*e;
   }
 }
 // Separable glows across three pupil scales. Preserve sharp lit segments at the centre.
 int w=g.w/2,h=g.h/2;
 vector<V> source(w*h),tmp(w*h);
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
    V sum{};
    for(int j:{0,1})for(int i:{0,1}){
       V c=g.image[(2*y+j)*g.w+2*x+i];
       sum+=c*s(92,231,c.y);
    }
    source[y*w+x]=sum*.25f;
 }
 for(int level=0;level<3;level++){
   int r=max(1,int((level==0?7:level==1?19:53)*g.w/1024.f));
   for(int step=0;step<2;step++){
      for(int y=0;y<h;y++){
        V sum{};
        for(int x=-r;x<=r;x++)sum+=source[y*w+clamp(x,0,w-1)];
        for(int x=0;x<w;x++){
          tmp[y*w+x]=sum/(2*r+1);
          sum+=source[y*w+min(w-1,x+r+1)]-source[y*w+max(0,x-r)];
        }
      }
      for(int x=0;x<w;x++){
        V sum{};
        for(int y=-r;y<=r;y++)sum+=tmp[clamp(y,0,h-1)*w+x];
        for(int y=0;y<h;y++){
           source[y*w+x]=sum/(2*r+1);
           sum+=tmp[min(h-1,y+r+1)*w+x]-tmp[max(0,y-r)*w+x];
        }
      }
   }
   for(int y=0;y<g.h;y++)for(int x=0;x<g.w;x++){
      V haze=source[min(h-1,y/2)*w+min(w-1,x/2)];
      g.image[y*g.w+x]+=haze*(level==0?.34f:level==1?.46f:.62f);
   }
 }
}
}
void sceneB(Stage&g){
 using namespace Pharos;
 fill(voxels.begin(),voxels.end(),Voxel{});
 float t=g.frame,m=s(14,116,t);
 V at={-.52f+.56f*m,1.87f+.118f*m,2.73f-3.36f*m};
 g.view({.81f-1.1f*m,2.19f+1.31f*m,10.51f+.74f*m},at,6.61f+4.48f*m,{-1,1.81f,3.61f-2.63f*m},21,.032f-.053f*m);
 g.keep=1.51f+1.31f*m;g.fogStart=1.81f;g.fogEnd=14;g.fogColour=rgb(0x14233c);g.fogAmount=.62f;
 g.env=Pharos::sky;g.paint=Pharos::light;
 g.sun({-.63f,.98f,-.37f},{0,1,0},14.21f);g.key={.037f,.061f,.124f};
 g.sky=rgb(0x4c7bbc);g.ground=rgb(0x191127);g.ambient=.071f;g.fill=.008f;
 g.edge={.052f,.097f,.153f};g.globalSh=0;g.bloom=0;g.vignette=.64f;g.grain=1.1f;
 forest(g,t);river(g,t);chorus(g,t);
}
