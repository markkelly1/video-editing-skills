// 86d | Rehydration moves from the flooded centre out to the smallest curled branch.
namespace Arroyo {
enum {SHALE=M01, SILT, STREAM, BUD, RACHIS, SCALE, AGATE, EMBER, DRIP, FROTH};
float t;
float gutter(float x,float z){return z-.41f*x-.23f*sin(1.39f*x);}
float dist(float x,float z){return sqrtf(.87f*x*x+z*z*1.37f);}
float terraces(float x,float z){
 float u=dist(x,z)+.119f*sin(x*2.14f-z*3.2f)+.061f*sin(x*4+z*4.64f);
 float rough=.12f*noise2(.88f*x,.88f*z)+.033f*noise2(x*4.03f,z*4.03f);
 float edge=.15f*s(1.17f,2.31f,u)+.19f*s(1.89f,2.47f,u)+.31f*s(2.51f,3.46f,u);
 float canyon=s(.4f,-2,x)*s(1.14f,.087f,abs(gutter(x,z)));
 float bed=mix(-.189f+edge+rough,-.09f-.057f*x+.03f*noise2(x*3,z*3),canyon);
 float shelf=bell((z-.19f)/.77f)*s(1.33f,1.86f,x);
 bed=mix(bed,.138f+.027f*sin(x*5+z*3)+.16f*s(2.64f,3.56f,x),shelf);
 bed+=.093f*bell(u/.47f);
 return bed;
}
float waterline(float f){return -.218f+.249f*s(13,52,f)+.012f*sinf(f*.099f)*s(32,85,f);}
float wash(float x,float z,float f){
 float path=abs(gutter(x,z));
 float a=s(-.71f,-1.81f,x)*s(1.07f,.29f,path);
 float h=waterline(f);
 float inlet=s(0,13,f-5.98f*(x+3.4f));
 h=mix(h,-.32f+inlet*(.343f-.049f*x),a);
 float r=dist(x+.72f,z+.12f);
 float cross=s(4,23,f-8.7f*r);
 h-=(1-a)*.35f*(1-cross);
 float gust=sin(14*x+5*z-.9f*f+2*noise2(1.8f*x-.075f*f,z*4));
 float ripple=.6f*sin(27*r-1.15f*f)+.32f*sin(41*x+17*z-.66f*f)+.25f*sin(73*z-11*x-.42f*f);
 h+=a*(.014f*gust+.011f*ripple)*s(.72f,.031f,path);
 h+=(1-a)*(.008f+.016f*pulse(19,26,34,52,f))*ripple;
 return h;
}
V colour(V p){
 float u=.87f*p.x+.54f*p.z+1.72f*p.y;
 float w=u+.139f*sin(2.27f*p.x-2.91f*p.z)+.197f*noise(p*.95f)+.031f*noise(p*5.51f);
 float bands=sin(13.3f*w+.83f*sin(4.1f*w)+.49f*sin(19.46f*w));
 float line=s(.66f,.99f,bands);
 float streaks=.033f*sin(115*w)+.028f*sin(73*w+sin(51*w));
 float oxide=noise(p*V{3.1f,5,2.8f});
 V c=mix(rgb(0x7c281d),rgb(0xe78351),sat(.48f+.38f*oxide+.14f*bands));
 return mix(c,rgb(0xf9c689),.23f*line)*(.95f+streaks);
}
V air(Stage&g,V d){
 float y=s(-.31f,.69f,d.y);
 return mix(rgb(0xffc186),rgb(0x2d83bd),y);
}
struct Reflection {
 static constexpr int W=480,H=270;
 vector<V> film;
 void expose(Stage&g){
   // Project the live foliage and the stone from a camera mirrored in the pool.
   auto old=g.cam;int w=g.rw,h=g.rh;
   auto keep=std::move(g.samples);g.samples.resize(W*H);
   g.cam.eye.y=2*waterline(t)-g.cam.eye.y;
   g.cam.axes.x.y*=-1;g.cam.axes.y.y*=-1;g.cam.axes.z.y*=-1;
   g.cam.focal*=float(W)/w;g.rw=W;g.rh=H;
   g.raster<false>();film.assign(W*H,{});
   for(int y=0;y<H;y++)for(int x=0;x<W;x++){
      int i=y*W+x;Sample a=g.samples[i];if(a.i<0)continue;
      Face f=g.faces[a.i];const auto &v=g.verts[f.a],&b=g.verts[f.b],&c=g.verts[f.c];
      V p=v.p*(1-a.u-a.v)+b.p*a.u+c.p*a.v;
      if(p.y<waterline(t))continue;
      V rgb=v.col*(1-a.u-a.v)+b.col*a.u+c.col*a.v;
      film[i]=rgb*(.56f+.31f*abs(dot(g.lamp,v.n)));
   }
   g.cam=old;g.rw=w;g.rh=h;g.samples=std::move(keep);
 }
 V at(Stage&g,V p,V N,V d)const{
    V q=g.cam.project(p);
    float x=q.x*g.cam.focal*(W/float(g.rw))/q.z+W*.5f+N.x*27;
    float y=H*.5f-q.y*g.cam.focal*(H/float(g.rh))/q.z+N.z*25;
    V sky=mix(rgb(0xe79758),rgb(0x68cce1),s(.06f,.45f,d.y));
    sky=mix(sky,rgb(0xdff6fa),.63f*s(.69f,.99f,sin(d.x*8+d.z*2)+.23f*sin(d.z*27)));
    auto pix=[&](int i,int j){
      if(i<0||i>=W||j<0||j>=H)return sky;
      V c=film[j*W+i];return c.y>0?c:sky;
    };
    int i=int(x),j=int(y);
    return mix(mix(pix(i,j),pix(i+1,j),frac(x)),mix(pix(i,j+1),pix(i+1,j+1),frac(x)),frac(y));
 }
} reflected;
void varnish(Stage&g,Skin&f){
 int m=f.m;V p=f.p,q=f.uv;
 if(m==SHALE){
    float grit=noise(p*56),sand=noise(p*119),rock=noise(p*18);
    V n=norm(f.n+V{.09f*grit+.065f*rock,.032f*sand,.084f*sand+.055f*rock});
    float wet=s(.181f,.009f,p.y-q.z);
    f.c=colour(p)*(1+.157f*grit+.124f*sand+.12f*rock)*(1-.29f*wet);
    float fissure=noise2(3.74f*p.x,3.13f*p.z)+.44f*noise2(13*p.x,13*p.z)+.047f*grit;
    float cracks=s(.12f,.011f,abs(fissure-.24f))*s(.15f,.83f,noise2(1.67f*p.x,2.53f*p.z));
    f.c=f.c*(1-.51f*cracks);
    f.n=n;f.sp=.05f+.18f*wet;f.rough=.41f;
    f.c=mix(f.c,rgb(0x643326),s(.67f,.93f,rock)*.57f);
 }
 if(m==SILT||m==EMBER){
    float rock=noise(q*28),fine=noise(q*147);
    f.n=norm(f.n+V{.086f*rock,.084f*fine,.094f*rock});
    f.c=f.c*(1+.146f*rock+.148f*fine);
    f.rough=.47f;f.sp=.12f;
 }
 if(m==AGATE){
    float band=q.x*.77f+q.y*1.3f-q.z*.32f+.15f*sin(3*q.z+2*q.y)+.041f*noise(q*6);
    float vein=s(.61f,.92f,sin(13.6f*band+2.01f));
    float fine=sin(96*band);
    V c=mix(rgb(0x163250),rgb(0x60a3b4),.44f+.33f*sin(5*band)+.14f*vein);
    c=mix(c,rgb(0xf8dfba),s(.156f,.013f,abs(band-.27f)));
    c=mix(c,rgb(0xe2f2e8),s(.048f,.012f,abs(band+.41f)));
    f.c=c*(.96f+.061f*fine+.079f*noise(q*23));
    f.rough=.28f;f.sp=.23f;
    V r=reflect(-f.e,f.n);
    f.glow=V{53,86,109}*(.52f*s(.73f,.92f,r.y)+.51f*pow4(1-f.nv));
 }
 if(m==STREAM){
    float a=noise2(13*p.x-.51f*t,p.z*21-.094f*t);
    float b=noise2(31*p.x-.38f*t,p.z*16+.135f*t);
    V n=norm(f.n+V{.059f*a,0,.086f*b});
    V r=reflect(-f.e,n);
    float spec=s(.983f,.998f,dot(r,g.lamp));
    float reflection=.236f+.59f*sq(1-sat(dot(n,f.e)))+.09f*spec;
    float depth=q.z;
    V floor=colour(V{p.x+n.x*.21f,p.y-depth,p.z+n.z*.19f});
    float net=sin(19*p.x+.51f*a-.39f*t)+sin(15*p.z-.29f*t+.47f*b);
    float glow=s(.35f,.93f,sin(net*2));
    V c=mix(floor*V{.71f,.79f,.72f},rgb(0x12585f),.91f*s(.012f,.267f,depth));
    f.c=c*(.66f+.112f*glow+.094f*a)*(1-reflection*.57f);
    f.glow=reflected.at(g,p,n,r)*reflection+V{189,172,144}*(f.sh*spec);
    f.glow+=V{89,113,105}*(.071f*glow*s(.05f,.24f,depth)+.24f*s(.027f,.003f,depth));
    f.n=n;f.sp=.20f;f.rough=.13f;
 }
 if(m==SCALE||m==RACHIS||m==BUD){
    float grain=noise2(7*q.x,q.y*21);
    float vein=s(.24f,.067f,abs(q.x));
    f.c=f.c*(.92f+.119f*grain+.16f*vein+.071f*sin(15*q.x+3*q.y));
    f.n=norm(f.n+V{.042f*grain,.022f*vein,.053f*grain});
    f.sp=.063f+.091f*q.z;f.pass=m==SCALE?.57f:.21f;f.wrap=.26f;
    f.rough=.43f;
    f.glow=V{15,9,1}*(vein*.66f+.31f*s(.77f,.94f,abs(q.x)));
 }
 if(m==DRIP||m==FROTH){
   V r=reflect(-f.e,f.n);
   float sky=s(.21f,.74f,r.y);
   float edge=pow4(1-f.nv);
   f.glow=V{96,151,184}*(sky*.67f+edge*.65f)+V{288,270,216}*s(.21f,.011f,len2(r-norm(V{-.36f,.7f,.38f})));
   f.glow+=V{176,185,179}*s(.84f,.98f,-r.y);
   f.sp=.81f;f.rough=.19f;
 }
}

struct Joint {V p,a,n,r;float water,bend;};
struct Frond {
 static constexpr int N=32;
 Joint bones[N+1];
 float extent,azimuth;
 bool finger;
 int layer,index;
 Frond(int b,int i,float time):finger(b==0&&i==0),layer(b),index(i){
    int count=b==0?14:b==1?10:7;
    int k=177*i+b*196;
    azimuth=tau*i/count+.081f+float(b)*.641f+(finger?0:.049f*bipolar(k));
    extent=finger?2.11f:(b==0?1.69f:b==1?1.21f:.822f)*(.88f+.199f*rnd(k+3));
    V heading{cosf(azimuth),0,sinf(azimuth)};
    V sideways{-sinf(azimuth),0,cosf(azimuth)};
    // Flux between adjacent cells plus uptake by the wetted inner layer.
    float arrive=finger?61.f:29+3.75f*heading.x+3.6f*b+7*rnd(43*i+66*b+7);
    int steps=max(0,int((time-arrive)*(finger?3:2.69f+.716f*rnd(k+1))));
    array<float,N+1> water{};
    for(int j=0;j<steps;j++){
       auto old=water;water[0]=s(0,15,j);
       for(int l=1;l<=N;l++)
         water[l]=old[l]+.37f*(old[l-1]+old[min(l+1,N)]-2*old[l])+.05f*old[l-1]*(1-old[l]);
    }
    auto curl=[&](float u){
       return .12f+1.56f*u+1.32f*u*u+2.78f*pow4(u)*u+(finger?0:.247f*bipolar(k+18)*u+.236f*b*(1-u));
    };
    auto open=[&](float u){
       return .13f+.58f*cosf(5*u)+.31f*pow4(u)*u+(finger?.031f+.81f*pow8(u):.154f+.193f*b+.037f*bipolar(k+2)+.043f*sq(min(0.f,heading.x)));
    };
    float lock=finger?s(110,117,time):1;
    auto differential=[&](int j){
       float strain=s(.16f,.77f,water[j]);
       if(finger&&j>=15)strain*=lock;
       return control?0.f:strain;
    };
    float angle=mix(curl(0),open(0),differential(0))+.019f*sin(.162f*time+2.31f*i+b)*s(39,17,time);
    V p=heading*(.205f-.043f*b)+Y*(finger?.012f:-.048f+.123f*b);
    for(int j=0;j<=N;j++){
       float u=j/float(N),v=(j-1)/float(N);
       float d=differential(j);
       if(j){
          float rotation=mix(curl(u)-curl(v),open(u)-open(v),d);
          if(finger&&!control){
             float dt=max(0.f,time-116);
             rotation+=.077f*s(.48f,.89f,u)*sinf(.44f*dt)*expf(-.112f*dt);
          }
          float mid=angle+.5f*rotation;
          float step=extent*(1+.075f*water[j])/N;
          float turn=finger?0:.14f*sin(u*4.7f+k)*u;
          p+=(heading*cosf(mid)+Y*sinf(mid)+sideways*turn)*step;
          angle+=rotation;
       }
       V tangent=heading*cosf(angle)+Y*sinf(angle);
       V normal=Y*cosf(angle)-heading*sinf(angle);
       float twirl=finger?.069f*sin(5*u):.22f*sin(5*u+1.21f*i+b)*u;
       V top=normal*cosf(twirl)+sideways*sinf(twirl);
       V right=sideways*cosf(twirl)-normal*sinf(twirl);
       bones[j]={p,tangent,top,right,water[j],d};
    }
 }
};
void scale(Stage&g,V p,V axis,V N,float width,float length,float water,float bend,int seed,bool fine){
   V side=norm(cross(axis,N));N=norm(cross(side,axis));
   float face=s(-.11f,.24f,dot(N,norm(g.cam.eye-p)));
   float value=rnd(seed+91);
   V tawny=mix(rgb(0x633122),rgb(0xda8950),value);
   V green=mix(rgb(0x005c48),rgb(0x77b526),value);
   float colour=water*(.18f+.82f*face)*(.16f+.84f*bend);
   V c=mix(tawny,green,colour);
   V hot=mix(rgb(0xefad5e),rgb(0xb6ee59),face*bend);
   float lift=.24f+.43f*(1-bend);
   g.grid(SCALE,fine?3:4,fine?4:6,[&](float u,float v){
      u=u*2-1;
      float w=width*powf(max(.00001f,sinf(v*pi)),.66f)*(.84f+.28f*v);
      V q=p+axis*(length*v)+side*(w*u);
      q+=N*((lift*v-.22f*v*v)*length+.31f*w*(1-abs(u))+.107f*w*abs(u)*sin(seed+4*v));
      V dye=mix(c,hot,.44f*s(.82f,.99f,v)+.14f*sq(u)+.043f);
      return Vertex{q,dye*(.72f+.38f*v),{u,v,water}};
   });
}
void sprig(Stage&g,const Frond&h,int j,int d,int id){
   Joint b=h.bones[j];
   float q=j/32.f;
   float wet=b.water,flex=b.bend;
   float angle=d*(.33f+.71f*flex+.087f*bipolar(id+7));
   V axis=b.a*cosf(angle)+b.r*sinf(angle);
   V side=b.r*cosf(angle)-b.a*sinf(angle);
   float ext=h.extent*.225f*(.351f+.65f*sinf(pi*q))*(.89f+.24f*rnd(id+8));
   int pieces=9;
   array<Joint,10> branch;
   V p=b.p+b.r*(d*.014f);
   float a=.066f;
   for(int k=0;k<=pieces;k++){
     float v=k/float(pieces);
     int cell=min(32,j+(k+2)/3);
     float h2=h.bones[cell].water;
     float d2=h.bones[cell].bend;
     if(k){
        float step=ext*(1+.08f*h2)/pieces;
        // Local differences in tissue expansion also uncurl each fork.
        float turn=mix(.104f+.21f*v,.066f*cosf(v*5)-.086f,d2);
        p+=(axis*cosf(a+.5f*turn)+b.n*sinf(a+.5f*turn))*step;
        a+=turn;
     }
     V T=axis*cosf(a)+b.n*sinf(a),N=b.n*cosf(a)-axis*sinf(a);
     branch[k]={p,T,N,side,h2,d2};
   }
   V ochre=mix(rgb(0xab6634),rgb(0xc3d03c),wet*flex);
   g.loft(RACHIS,pieces,5,[&](float u){
      float r=.017f*(1-.79f*u);
      int k=int(u*pieces+.5f);
      return Vertex{branch[k].p,ochre,gray(r)};
   },b.n);
   for(int k=1;k<=pieces;k++){
      Joint leaf=branch[k];
      for(int r:{-1,1}){
         if(k==pieces&&r==1)continue;
         float open=leaf.bend;
         float tilt=(.32f+.39f*open)*r*(k==pieces?0:1);
         float taper=1-.47f*k/pieces;
         float L=(.041f+.188f*ext)*taper;
         V A=leaf.a*cosf(tilt)+side*sinf(tilt);
         V root=leaf.p+leaf.n*.002f+leaf.a*(r*.0029f);
         scale(g,root,A,leaf.n,L*.267f,L,leaf.water,leaf.bend,id+31*k+3*r,true);
      }
   }
   if(wet>.21f&&id%4==0){
      float r=(.009f+.015f*rnd(id+11))*smooth(wet);
      g.ell(DRIP,branch[8].p+branch[8].n*.014f,gray(r),rgb(0x41773e),{},10);
   }
}
void pinna(Stage&g,const Frond&h){
 int k=h.layer*179+h.index*77;
 g.grid(RACHIS,13,32,[&](float u,float v){
    auto b=h.bones[int(v*32+.5f)];
    float w=cosf(u*tau),z=sinf(u*tau);
    float r=(h.finger?.052f:.037f)*(1-.71f*v)*(1+.17f*b.water)*(1+.048f*cos(u*41+10*v));
    V c=mix(rgb(0xac572c),rgb(0x268334),b.water*b.bend*.81f);
    c=c*(1+.17f*sinf(u*43+5*v)+.071f*sinf(11*u+43*v));
    c=mix(c,rgb(0xe8e86e),.48f*s(.06f,.93f,z));
    return Vertex{b.p+b.r*(r*w)+b.n*(r*z*.8f),c,{w,v,b.water}};
 },true);
 for(int j=2;j<=32;j++){
    auto b=h.bones[j];float taper=1-.49f*j/32;
    float L=(h.finger?.155f:.122f)*taper;
    for(int d:{-1,1}){
       float angle=d*(.33f+.31f*b.bend);
       V axis=b.a*cosf(angle)+b.r*sinf(angle);
       V p=b.p+b.n*(L*.18f)+b.a*(d*.006f);
       int id=k+13*j+6*d;
       scale(g,p,axis,b.n,.286f*L,L,b.water,b.bend,id,false);
       if(j%4==0&&j<31)sprig(g,h,j,d,id);
       if(j%2==0){
          V c=b.p+b.r*(.017f*d)-b.n*(L*.24f);
          scale(g,c,axis,-b.n,.339f*L,1.17f*L,b.water*.49f,b.bend,id+433,true);
       }
    }
    if(j%2==0){
       float tuft=L*(.67f+.32f*rnd(k+91*j));
       V root=b.p+b.n*.012f;
       g.filament(BUD,root,root+b.n*(.63f*tuft)+b.a*.03f,root+b.a*tuft+b.n*(.34f*tuft),rgb(0xffdd87),.003f,0,5);
    }
 }
}
void moss(Stage&g){
 // The clasping basal fibres stay in contact with the sandstone.
 for(int i=0;i<346;i++){
    V e{cosf(2.39996f*i),0,sinf(2.39996f*i)};
    V p=e*(.081f+.15f*rnd(17*i))+Y*.16f;
    V q=e*(.23f+.44f*rnd(19*i));
    q.y=terraces(q.x,q.z)-.016f;
    V side=cross(Y,e);
    g.tube(RACHIS,8,4,[&](float u){
      float phase=2.45f*i+9.17f*u;
      return bez(p,q+Y*(.058f+.065f*rnd(37*i))+side*(.16f*bipolar(71*i)),q,u)
                +(Y*cosf(phase)+side*sinf(phase))*(.024f*sinf(pi*u));
    },mix(rgb(0x422117),rgb(0x945136),rnd(11*i)),.019f,.002f);
    if(i%2==0)g.filament(BUD,q+Y*.073f,q+e*.13f+side*.032f,q+e*.134f-Y*.037f,rgb(0x955328),.006f,0,5);
 }
 for(int layer=0;layer<3;layer++)for(int i=0;i<(layer==0?14:layer==1?10:7);i++){
   Frond h{layer,i,t};
   pinna(g,h);
 }
 for(int i=0;i<153;i++){
    float a=2.39996f*i;
    V d{cosf(a),0,sinf(a)},n=Y;
    float r=.24f*sqrtf(rnd(46*i+7));
    float lift=control?0:s(54,89,t);
    V o=d*r+Y*.11f;
    V axis=norm(d*(.21f+.56f*lift)+Y*(1-r));
    scale(g,o,axis,n,.07f,.23f+.2f*rnd(131*i+7),s(30,75,t),lift,i,false);
 }
}

V stoneDirection(float a){return {cosf(a),0,sinf(a)};}
struct Pebble {
 V p,u;
 float spin=0;
 Pebble(float frame){
    V rad=stoneDirection(.081f);
    p=rad*2.281f;p.y=terraces(p.x,p.z)+.146f;
    if(control||frame<=116)return;
    Frond a{0,0,115},b{0,0,116};
    V contact=a.bones[32].p;
    V next=b.bones[32].p;
    float hit=s(.56f,.26f,len(p-next));
    u=V{.89f*(next.x-contact.x),.161f,.016f}*hit;
    float dt=1/12.f;
    int ticks=int((frame-116)*12);
    for(int k=0;k<ticks;k++){
       p+=u*dt;
       spin+=u.x*dt*5.1f;
       u.y-=.021f*dt;
       float h=terraces(p.x,p.z)+.146f+.012f*sinf(spin);
       if(p.y<h){
          p.y=h;
          u.y=max(0.f,-u.y*.38f);
          u.x*=.73f;u.z*=.74f;
       }
    }
 }
};
void jasper(Stage&g){
   Pebble a{t};
   M R=ry(.18f+.26f*a.spin)*rz(-.15f-a.spin)*rx(.2f*a.spin);
   g.globe(AGATE,37,24,[&](V q,float u,float v){
      V p=V{spow(q.x,.87f),spow(q.y,.81f),spow(q.z,.96f)};
      p=p*(1+.119f*noise(q*1.71f));
      p.x+=.096f*sq(q.y);
      return Vertex{a.p+R*(p*V{.197f,.146f,.163f}),rgb(0x265978),p};
   },.21f);
   if(control||t<116)return;
   for(int i=0;i<65;i++){
      bool landing=i>=41;
      float dt=t-(landing?130:116);
      if(dt<0||dt>13)continue;
      V p=landing?Pebble(130).p:stoneDirection(.081f)*2.281f;
      p.y=terraces(p.x,p.z)+.033f;
      V speed{.051f+.064f*bipolar(73*i),.048f+.051f*rnd(31*i+2),.077f*bipolar(31*i+9)};
      p+=speed*(dt*(landing?.73f:1.f))-Y*(.0091f*dt*dt);
      if(p.y<terraces(p.x,p.z))continue;
      V stone=mix(rgb(0x86351e),rgb(0xe9a961),rnd(i*61+31));
      V shape=V{1,.57f,.81f}*(.008f+.016f*sq(rnd(i+11)));
      g.ell(SILT,p,shape,stone,ry(.14f*dt+1.4f*i)*rz(.47f*dt+i),6,.41f);
   }
}
void alluvium(Stage&g){
 for(int i=0;i<680;i++){
   int k=53*i;
   V p{4.67f*bipolar(k+31)+.56f,0,3.67f*bipolar(k+9)};
   if(dist(p.x,p.z)<1.11f||hypotf(p.x-2.25f,p.z-.19f)<.52f)continue;
   if(p.x>1.42f&&abs(p.z-.29f)<.43f)continue;
   float q=dist(p.x,p.z);
   float l=(.024f+.243f*pow4(rnd(k+4)))*(.21f+.81f*s(1.55f,2.69f,q));
   p.y=terraces(p.x,p.z)+l*.124f;
   V col=mix(rgb(0x512325),rgb(0xe3894f),rnd(k+5));
   if(i%4==0)col=mix(rgb(0x311e27),rgb(0x6a7371),.73f*rnd(k+6));
   V extent{l*(.87f+.43f*rnd(k+2)),l*(.51f+.61f*rnd(k+7)),l*.74f};
   M R=ry(i*.674f)*rx(.53f*bipolar(k+1));
   g.globe(EMBER,10,6,[&](V q,float u,float v){
      V a{spow(q.x,.73f),spow(q.y,.77f),spow(q.z,.72f)};
      V b=a*(1+.33f*noise(q*2.56f+p));
      return Vertex{p+R*(b*extent),col,b*extent};
   },.64f);
 }
}
void gully(Stage&g){
 g.grid(SHALE,192,156,[&](float u,float v){
    float x=-5+u*13.89f,z=-7.43f+v*11.37f;
    float y=terraces(x,z);
    float ledge=.012f*noise2(x*8.8f,z*8.8f)+.42f*s(-2,-4,z)*(1+.59f*noise2(x*.68f,z*.67f));
    V p{x,y+ledge,z};
    return Vertex{p,rgb(0xad6541),{u,v,wash(x,z,t)}};
 });
 g.grid(STREAM,199,155,[&](float u,float v){
    float x=-4.2f+u*7.34f,z=-3.1f+5.63f*v;
    float h=wash(x,z,t),y=terraces(x,z);
    return Vertex{{x,h,z},rgb(0x2c7075),{u,v,h-y}};
 });
 for(int i=0;i<104;i++){
    int k=73*i;
    float v=frac(t*.021f+rnd(k+7));
    float x=-3.4f+v*3.15f;
    float z=.41f*x+.23f*sin(1.39f*x)+.36f*bipolar(k+4)+.06f*sin(v*14+k);
    float h=wash(x,z,t);
    float r=(.008f+.021f*sq(rnd(k+9)))*pulse(.02f,.18f,.61f,.93f,v)*s(terraces(x,z),terraces(x,z)+.03f,h);
    if(r<.002f)continue;
    g.ell(FROTH,{x,h,z},V{1.3f,.66f,1}*r,rgb(0x468485),ry(-.43f),9);
 }
 for(int j=0;j<78;j++){
   int k=47*j+2;
   float age=t-24-rnd(k+8)*8;
   if(age<0||age>24)continue;
   V p{-.99f,-.061f,-.41f};
   V v{.041f*bipolar(k+5)+.034f,.051f+.086f*rnd(k+7),.107f*bipolar(k+9)};
   p+=v*age-Y*(.0071f*age*age);
   if(p.y<wash(p.x,p.z,t))continue;
   g.ell(DRIP,p,V{.74f,1.36f,.78f}*(.01f+.023f*rnd(k+3)),rgb(0x4491a0),rz(.49f*bipolar(k+4)),9);
 }
}
}
void sceneD(Stage&g){
 using namespace Arroyo;
 t=g.frame;
 float up=s(15,86,t),drop=s(92,116,t),follow=s(114,135,t),pull=s(120,143,t);
 float entry=s(-4,26,t);
 V at{-.27f+.36f*up-.309f*(1-entry)+1.36f*drop+.89f*follow-.37f*pull,.46f-.33f*up+.28f*drop+.23f*sin(pi*follow),-.18f+.303f*up+.137f*drop};
 V eye=at+V{1.18f-1.37f*up-.61f*drop-.63f*(1-entry),2.41f+4.17f*up-4.43f*drop+.71f*follow,4.39f-2.96f*up+3.66f*drop};
 g.view(eye,at,4.01f+3.27f*up-3.91f*drop+1.77f*follow+.47f*pull+.49f*(1-entry),at,44,.106f-.161f*up+.099f*drop);
 g.sun({-.84f,1.31f,-.47f},at,7.79f);
 g.keep=.91f;g.softness=.038f;g.fill=.153f;g.ambient=.29f;
 g.key={1.18f,.96f,.67f};g.sky=rgb(0x8bbce6);g.ground=rgb(0xd97752);g.kicker=norm(V{.88f,.48f,.27f});
 g.edge={.48f,.34f,.22f};g.exposure=1.09f;g.grain=1.84f;g.hue=1.074f;g.vignette=.49f;
 g.env=air;g.paint=varnish;g.fogStart=2.91f;g.fogEnd=8.f;g.fogColour=rgb(0xe99367);g.fogAmount=.41f;
 moss(g);jasper(g);alluvium(g);
 reflected.expose(g);
 gully(g);
}
