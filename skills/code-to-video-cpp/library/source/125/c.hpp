// The leaping body never paints a pixel. Sweep an articulated animal volume
// through a bank of stems, storing depth on both sides and the way out of it.
struct FilmC:Phantom{
 using Phantom::Phantom;
 enum {TWIG=SPECIAL,SPROUT,FESCUE,HAW,PISTIL,HILL};
 V twilight=rgb(0x133f38),grass=rgb(0x799935),honey=rgb(0xeebd54),cool=rgb(0x307d60);
 V scarlet=rgb(0xf03c2c),peach=rgb(0xffac83),milk=rgb(0xfff3c0),woods=rgb(0x825233);
 V belly,muzzle,solar;M face;
 float f,leap,track,pan,roll,hold;
 float travel(float t){return .067f*(t-78)+.027f*min(0.f,t-47)+.049f*max(0.f,t-108);}
 float bound(float t){return max(0.f,1-sq((t-78)/34.f));}
 V chest(float t){
    float phase=(t+3)*tau/23;
    return V{travel(t),.851f+.143f*cs(phase)*(1-s(0,.5f,bound(t)))+1.376f*bound(t),.063f*sn(.117f*t)};
 }
 void hare(float t){
    float leap=bound(t),stretch=s(.06f,.87f,leap),phase=(t+3)*tau/23;
    float pitch=-.43f*clamp((t-78)/33.f,-1.f,1.f)*pulse(35,45,108,119,t)+.114f*sn(phase)*(1-stretch);
    M R=rz(pitch)*ry(.047f+.053f*cs(t*.092f));
    V c=chest(t);
    auto P=[&](V p){return c+R*p;};
    auto shape=[&](V p,V r,float a=0){ell(0,P(p),r,{},R*rz(a),28);};
    shape({-.075f,.074f,0},{.884f-.191f*(1-stretch),.41f+.064f*(1-stretch),.376f},-.068f);
    shape({-.481f,.061f,0},{.473f,.472f,.411f});
    shape({.481f,.072f,0},{.41f,.376f,.339f},.24f);
    shape({.712f,.343f,0},{.423f,.283f,.249f},.71f);
    shape({-.968f,.218f,.031f},{.227f,.169f,.185f},.43f);
    V head=P({.965f,.565f,0});
    M B=R*rz(-.127f-.26f*pitch+.043f*sn(.31f*t));
    auto H=[&](V p){return head+B*p;};
    ell(0,head,{.416f,.325f,.315f},{},B,32);
    ell(0,H({.236f,-.05f,0}),{.298f,.216f,.265f},{},B*rz(-.26f),23);
    ell(0,H({.464f,-.103f,0}),{.119f,.11f,.143f},{},B,19);
    ell(0,H({.225f,-.203f,0}),{.217f,.089f,.172f},{},B,19);
    if(t==f){muzzle=head;face=B;}
    for(int side:{-1,1}){
       float h=side;
       float a=.669f+.359f*h+.102f*sn(.177f*t+.77f*h)+.099f*stretch;
       V r=H({-.13f-h*.066f,.165f,h*.103f});
       V up=B*V{-sn(a),cs(a),h*.056f};
       V back=B*V{-cs(a),-sn(a),0};
       loft(0,32,20,[&](float v){
         float u=sin(pi*(.117f+.883f*v));
         float width=.041f*(1-v)+.116f*sqrtf(sat(u))+.029f*u;
         V q=r+up*((1.174f-.019f*h)*v)+back*(-.066f*sn(v*pi)+.037f*sn(t*.23f+h)*sq(v));
         return Vertex{q,{},V{width,.083f+.044f*u,0}};
       },B*Z);
       // Hock, heel and toe extend in sequence. Front feet reach on descent.
       float z=h*.19f;
       V hip{-.472f,.006f,z};
       float reach=sn(phase+.374f*h);
       V knee=mix(V{-.187f+.197f*reach,-.25f,z},V{-.673f+.095f*h,-.26f,z},stretch);
       V heel=mix(V{-.613f+.392f*reach,-.614f+.126f*cs(phase),z},V{-1.322f-.103f*h,-.264f+.151f*h,z},stretch);
       V toe=mix(V{-.182f+.549f*reach,-.759f+.163f*max(0.f,cs(phase)),z},V{-1.983f-.092f*h,-.558f+.193f*h,z},stretch);
       shape(mix(hip,knee,.37f),{.34f,.386f,.234f},-.081f*h);
       auto limb=[&](V a,V b,float r,float r1){
         bar(0,P(a),P(b),r,{},16,r1);
         ell(0,P(b),gray(r1),{},R,17);
       };
       limb(hip,knee,.337f,.177f);limb(knee,heel,.148f,.071f);
       limb(heel,toe,.07f,.052f);
       V q=mix(heel,toe,.729f);shape(q,{.213f,.084f,.098f},atan2f(toe.y-heel.y,toe.x-heel.x));
       float v=sn(phase+1.73f+.156f*h);
       V shoulder{.487f,.086f,h*.171f};
       V elbow=mix(V{.281f-.16f*v,-.303f,h*.181f},V{.66f+.069f*h,-.263f,h*.161f},stretch);
       V wrist=mix(V{.516f-.291f*v,-.687f+.133f*max(0.f,v),h*.178f},V{1.132f+.132f*h,-.429f+.167f*h,h*.18f},stretch);
       V paw=mix(wrist+V{.197f,-.064f,0},wrist+V{.371f,.041f*h-.169f,0},stretch);
       limb(shoulder,elbow,.195f,.108f);limb(elbow,wrist,.114f,.073f);limb(wrist,paw,.086f,.065f);
       shape(mix(wrist,paw,.72f),{.157f,.079f,.067f},atan2f(paw.y-wrist.y,paw.x-wrist.x));
    }
 }
 static constexpr int G=362;
 static constexpr float spacing=5.6f/G;
 struct Cell{short u=-1,v=-1;float r=1e6f,front=0,back=0;bool in=false;V kick{};};
 struct Pass{vector<Cell> grid;V root;};
 array<Pass,5> recent;
 void field(Pass& field,float t){
   verts.clear();faces.clear();
   hare(t);
   V c=field.root=chest(t);
   field.grid.resize(G*G);auto& grid=field.grid;
   int old=sz;sz=G;
   sun(Z,c,5.6f);raster<true>();
   for(int i=0;i<G*G;i++){
      auto& r=grid[i];r=Cell{};r.front=shadow[i];r.in=r.front> -10;
   }
   light={X,Y,-Z};raster<true>();
   for(int i=0;i<G*G;i++)grid[i].back=-shadow[i];
   sz=old;
   // Find each stem's nearest escape direction in the plane of the hedge.
   auto resolve=[&](int x,int y,int u,int v){
       auto& a=grid[y*G+x];auto& b=grid[v*G+u];
       if(a.in!=b.in){
          float r=sq(float(x-u))+sq(float(y-v));
          if(r<a.r){a.u=u;a.v=v;a.r=r;}
       }else if(b.u>=0){
          float r=sq(float(x-b.u))+sq(float(y-b.v));
          if(r<a.r){a.u=b.u;a.v=b.v;a.r=r;}
       }
   };
   for(int k:{1,-1}){
     for(int j=1;j<G-1;j++)for(int i=1;i<G-1;i++){
        int x=k==1?i:G-1-i,y=k==1?j:G-1-j;
        resolve(x,y,x-k,y);
        for(int u=-1;u<=1;u++)resolve(x,y,x+u,y-k);
     }
   }
   for(int y=1;y<G-1;y++)for(int x=1;x<G-1;x++){
      auto& q=grid[x+y*G];
      if(q.u<0)continue;
      float d=spacing*sqrtf(q.r);
      V dir=norm(V{float(q.u-x),float(q.v-y),0})*(q.in?1.f:-1.f);
      if(q.in)q.kick=dir*(d+.036f)+Z;
      else if(d<.252f){
         auto& b=grid[q.u+q.v*G];q.front=b.front;q.back=b.back;
         float e=s(.204f,0,d);
         q.kick=dir*(.036f*e)+Z*e;
      }
   }
 }
 V kick(const Pass& g,V p){
   V q=p-g.root;float x=q.x/spacing+.5f*G,y=q.y/spacing+.5f*G;
   if(min({x,y,G-1-x,G-1-y})<1)return {};
   int i=int(x)+G*int(y);float a=frac(x),b=frac(y);
   auto sample=[&](int k){
      const auto& r=g.grid[k];
      float depth=max(r.back-q.z,q.z-r.front);
      return r.kick*s(.84f,.257f,depth);
   };
   return mix(mix(sample(i),sample(i+1),a),mix(sample(i+G),sample(i+G+1),a),b);
 }
 struct Stem{V p;float charge;};
 Stem bend(V p,float strength,float seed){
    if(control||abs(p.x-belly.x)>4.22f||p.z>1.83f||p.z<-1.51f)return {p,0};
    V a=kick(recent[0],p),b=kick(recent[1],p),c=kick(recent[2],p),d=kick(recent[3],p),e=kick(recent[4],p);
    float free=1-a.z;
    V v=a+(b*.719f+c*.32f-d*.291f+e*.125f)*free;
    float heat=sat(a.z+.59f*b.z+.19f*c.z+.096f*d.z);
    float z=(p.z>0?1:-1)*(.176f+.139f*seed)*v.z;
    return {p+V{v.x,v.y,z}*strength,heat*strength};
 }
 // Curved, ridged leaves have a darker midrib. Each tuft shares the strain of a twig.
 void leaf(V base,V dir,V side,float r,V col,int mat,float strain,float curl){
    int n=verts.size();
    V nor=norm(cross(side,dir));if(nor.z<0)nor=-nor;
    V mid=base+dir*.456f,tip=base+dir+nor*(curl*r);
    V m=mid+nor*(r*.37f);
    auto add=[&](V p,float u,float v,V n){
       verts.push_back({p,col,{u,v,strain},norm(n)});
    };
    if(mat==SPROUT){
       // A folded lamina with a rolled edge and six secondary veins.
       add(base,0,0,nor);
       for(int j=0;j<3;j++){
         float t=.218f+.249f*j,d=sin(t*pi);
         V p=base+dir*t+nor*(r*(.314f*d+curl*t*t));
         V b=side*(r*powf(d,.833f));
         V n0=nor-norm(dir)*(.23f*(1-1.99f*t)+.27f*curl*t);
         add(p-b-nor*(.329f*d*r),-d,t,n0-side*.453f);
         add(p,0,t,n0);add(p+b-nor*(.329f*d*r),d,t,n0+side*.453f);
       }
       add(tip,0,1,nor-norm(dir)*(.414f*curl));
       faces.push_back({n,n+1,n+2,mat});faces.push_back({n,n+2,n+3,mat});
       for(int j:{1,4})for(int x=0;x<2;x++){
         int a=n+j+x;
         faces.push_back({a,a+1,a+3,mat});faces.push_back({a+3,a+1,a+4,mat});
       }
       faces.push_back({n+7,n+8,n+10,mat});faces.push_back({n+8,n+9,n+10,mat});
       return;
    }
    add(base,0,0,nor);add(mid+side*r,1,.45f,nor+side*.45f);add(m,0,.45f,nor);
    add(mid-side*r,-1,.45f,nor-side*.45f);add(tip,0,1,nor-dir*.97f);
    faces.push_back({n,n+1,n+2,mat});faces.push_back({n,n+2,n+3,mat});
    faces.push_back({n+1,n+4,n+2,mat});faces.push_back({n+2,n+4,n+3,mat});
 }
 void wood(V a,V b,float r,V col,float heat){
    V q=b-a;if(len2(q)>.101f)return;
    int n=verts.size();
    V side=norm(cross(q,cam.eye-b));
    V face=norm(cross(side,q));
    for(int i=0;i<2;i++)for(int h:{-1,1}){
      verts.push_back({(i?b:a)+side*(r*h),col,{float(h),float(i),heat},norm(face+side*(.83f*h))});
    }
    faces.push_back({n,n+1,n+2,TWIG});faces.push_back({n+1,n+3,n+2,TWIG});
 }
 void rose(V o,float r,int id,float strain){
    M B=ry(.76f*bipolar(id))*rx(-.37f+.57f*bipolar(id*21))*rz(id*5.462f);
    V c=mix(scarlet,rgb(0xff8077),rnd(id*171)*.54f);
    for(int k=0;k<7;k++){
      V p=B*iris(k*tau/7),q=B*iris(k*tau/7+.5f*pi);
      V a=o-B*Z*(r*.16f);
      V b=o+p*(r*.66f)+B*Z*(r*(.32f+.29f*sn(4*k+id)));
      int n=verts.size();
      for(int j=0;j<6;j++){
        float t=j*tau/6;
        V v=b+q*(.45f*r*cs(t))+p*(.38f*r*sn(t));
        verts.push_back({v,c,{cs(t),.71f+.29f*sn(t),strain},norm(B*Z-p*.59f+q*(.41f*cs(t)))});
      }
      verts.push_back({a,c*.637f,{0,0,strain},B*Z});
      for(int j=0;j<6;j++)faces.push_back({n+j,n+(j+1)%6,n+6,HAW});
    }
    ell(PISTIL,o+B*Z*(r*.28f),{r*.27f,r*.276f,r*.15f},honey,B,7);
 }
 void bank(){
    const int N=504;
    for(int j=0;j<N;j++){
      int id=4313*j+112;
      float x=-3.184f+6.397f*(j+.99f*rnd(id))/N,z=.36f*bipolar(id*12)+.129f*sn(x*3.07f);
      if(abs(x-pan)>4.17f)continue;
      float offset=.416f*bipolar(id*36);
      int side=j%2?1:-1;
      int count=22+int(8*rnd(id+78));
      float base=side==1?-.18f:4.84f;
      float reach=side==1?2.714f+.98f*rnd(id+82):2.286f+1.31f*rnd(id+981);
      V col=mix(twilight,cool,rnd(id*23));
      V a={x,base,z};float phase=tau*rnd(id*9);
      for(int k=0;k<count;k++){
        float u=(k+1.f)/count,y=base+side*(u*reach);
        float wind=.049f*sn(.13f*f+.84f*x+2*u);
        V p{x+offset*u+.102f*sn(8*u+phase)+u*wind,y,z+.153f*sn(12*u+phase)+.041f*cs(.12f*f+u)};
        float heightWeight=s(.01f,.72f,y)*s(4.89f,4.23f,y);
        auto b=bend(p,heightWeight,rnd(id));
        wood(a,b.p,.012f-.006f*u,woods,b.charge);
        a=b.p;
        for(int h:{-1,1}){
          int ix=id+57*k+h*31;
          V d=norm(V{h*(.421f+.72f*rnd(ix)),side*(.23f+.957f*bipolar(ix+14)),.84f*bipolar(ix+17)});
          float scale=.112f+.098f*rnd(ix+771);
          V wing=norm(cross(d,V{.637f*bipolar(ix*77),.581f*bipolar(ix*23),.93f}));
          V c=mix(col,grass,.46f*rnd(ix+71))*(.716f+.53f*rnd(ix*27));
          float u=.21f+.17f*rnd(ix*19);
          leaf(a,d*scale,wing,scale*u,c,SPROUT,b.charge,.413f*bipolar(ix*3));
          if(rnd(ix*39)<.021f&&a.z>-.038f){
             V center=a+d*(.129f*scale)+Z*.067f;
             rose(center,.058f+.072f*rnd(ix*7),ix,b.charge);
          }
        }
      }
    }
 }
 void fieldGrass(){
   for(int i=0;i<4390;i++){
     int id=i*29+13;float x=-10.f+20.f*rnd(id),z=1.86f*bipolar(id*7);
     if(abs(x-pan)>4.36f)continue;
     float bank=s(3.68f,2.81f,abs(x));
     float height=(2.908f+.827f*rnd(id*3)+.119f*sn(x*4))*(1-.73f*bank);
     height*=.41f+.63f*s(1.53f,.51f,abs(z));
     float phase=.097f*f+x*.952f+z*1.19f;
     V origin{x,-.217f,z};
     float r=.009f+.021f*rnd(id+89);
     V col=mix(twilight,grass,rnd(id+72));
     V a=origin;
     for(int k=0;k<8;k++){
       float t=(k+1)/8.f;
       V p=origin+V{sq(t)*(.307f*sn(phase)+.191f*bipolar(id+1)),height*t,sq(t)*(.153f*cs(phase)+.36f*bipolar(id+91))};
       auto b=bend(p,s(.01f,.61f,t),rnd(id));
       wood(a,b.p,r*(1-.713f*t),col,b.charge);a=b.p;
       int q=id+141*k,h=k%2?1:-1;
       V d=norm(V{h*(.571f+.321f*rnd(q)),.67f+1.372f*rnd(q*31),.223f*bipolar(q)});
       V side=norm(cross(d,V{.719f*bipolar(q+1),.43f*sn(id+3*t),.94f}));
       V c=mix(col,honey,.71f*t);
       if(k<7)leaf(a,d*(.123f+.18f*rnd(q)),side,.014f+.028f*rnd(q*7),c,FESCUE,b.charge,.467f);
       else if(rnd(q*3)<.05f)rose(a,.053f+.063f*rnd(q*19),q,b.charge);
       else{
         V head=norm(V{.373f*sn(phase)+.219f*bipolar(q*7),1,.226f*cs(phase)});
         V right=norm(cross(head,Z));
         for(int j=0;j<7;j++){
           float dir=j%2?1:-1;
           V v=head*.062f+right*(dir*.021f*(1-.117f*j));
           leaf(a+head*(j*.014f),v,right,.012f,mix(honey,milk,.36f*rnd(q+11*j)),FESCUE,b.charge,.38f);
         }
       }
     }
   }
 }
 V background(float x,float y)override{
    V d=ray(x,y);
    V c=mix(rgb(0xfea153),rgb(0x844977),s(-.054f,.218f,d.y));
    float g=fb(d.x*6,d.y*18,3),r=len(d-solar);
    return mix(c,rgb(0xffdb96),.37f*s(-.04f,.63f,g))+V{1,.849f,.637f}*(99*bell(r/.114f)+258*s(.031f,.029f,r));
 }
 V custom(int m,V p,V n,V e,V c,V q,int x,int y,float z)override{
    if(m==HILL)return atmosphere(c,p,z,m);
    float t=sat(q.z);
    float sh=shade(p,n);
    float glimmer=pow8(1-sat(dot(n,e)));
    float v=sat(.44f+dot(n,lamp)*.55f);
    float thru=sat(.46f-.68f*dot(n,lamp));
    if(m==HAW||m==PISTIL){
      c=c*(.77f+.17f*sn(7*q.x+q.y)+.081f*noise(p*48));
      return c*(.87f+sh*.472f)+V{1,.478f,.238f}*(31*sh+53*t+17*glimmer);
    }
    if(m!=TWIG){
      float vein=bell(q.x/.071f);
      float ribs=pow8(sat(.5f+.5f*sn((q.y-.237f*abs(q.x))*41.29f)));
      c=c*(.973f+.214f*vein+.157f*ribs-.147f*sq(q.x));
    }
    float high=s(.07f,1.17f,p.y);
    float tint=s(-.56f,.78f,p.z);
    V bounce=V{.371f,.586f,.741f}*(.46f+.46f*tint+.19f*high);
    float mint=pow8(sat(dot(norm(V{-.417f,.736f,.542f}),n)));
    V a=c*(bounce+V{1.26f,.814f,.21f}*(sh*(.521f*v+.716f*thru)));
    if(m==SPROUT)a+=V{.53f,.964f,.91f}*(57*mint*(.39f+.93f*tint));
    a+=V{1,.683f,.241f}*((m==FESCUE?39:31)*sh*thru+59*t*t*(.4f+.61f*thru)+23*glimmer);
    return atmosphere(a,p,z,m);
 }
 // Fold leaf tips and remaining twigs back along the contact envelope.
 V slide(V p){
   const Pass& g=recent[0];
   V q=p-g.root;
   int x=int(q.x/spacing+.5f*G+.5f),y=int(q.y/spacing+.5f*G+.5f);
   if(min({x,y,G-1-x,G-1-y})<1)return {};
   const Cell& cell=g.grid[x+G*y];
   float r=max(cell.back-q.z,q.z-cell.front);
   if(!cell.in||r>1.37f)return {};
   return V{cell.kick.x,cell.kick.y,0};
 }
 void sweep(size_t base,size_t start){
    if(control)return;
    for(int i=base;i<int(verts.size());i++){
       auto& v=verts[i];
       V move=slide(v.p);
       if(len2(move)>0){v.p+=move;v.uv.z=1;}
    }
    for(int j=start;j<int(faces.size());j++){
       Face& b=faces[j];auto a=verts[b.a],c=verts[b.b],d=verts[b.c];
       if(max({a.uv.z,c.uv.z,d.uv.z})<.046f&&b.m!=TWIG)continue;
       V mid=(a.p+c.p+d.p)/3.f;
       V disp=slide(mid);
       for(V p:{(a.p+c.p)*.5f,(a.p+d.p)*.5f,(d.p+c.p)*.5f}){
          V z=slide(p);
          if(len2(z)>len2(disp))disp=z;
       }
       if(len2(disp)<.0001f&&max({len2(a.p-c.p),len2(c.p-d.p),len2(a.p-d.p)})<.146f)continue;
       V seat=mid+disp;
       auto bent=[&](Vertex v){
          V t=v.p-seat;
          v.p=seat+t*(.029f/max(.029f,len(t)));
          v.p+=slide(v.p);v.uv.z=1;
          return v;
       };
       b.a=verts.size();b.b=b.a+1;b.c=b.a+2;
       verts.push_back(bent(a));verts.push_back(bent(c));verts.push_back(bent(d));
    }
 }
 void country(){
    for(int j=0;j<4;j++){
      grid(HILL,171,4,[&](float u,float v){
        float x=52*u-26,z=-5.97f-j*5.41f;
        float h=.04f+.375f*j+.58f*sn(x*.47f+j*1.67f)+.53f*fb(.311f*x,1.321f*j);
        V p{x,mix(-8.f,h,v),z};
        return Vertex{p,mix(rgb(0x634646),rgb(0xf07a54),.17f*j+.23f*v),p};
      });
    }
    for(int j=0;j<53;j++){
       float x=18.24f*bipolar(j+89),base=.04f+.58f*sn(x*.47f)+.53f*fb(.311f*x,0);
       float h=.21f+1.017f*rnd(j+453);
       V p{x,base-.092f,-6};
       bar(TWIG,p,p+Y*h,.023f,woods,6);
       ell(HILL,p+Y*(h*.67f),{h*.137f,h*.52f,h*.113f},rgb(0xad6952),rz(.106f*bipolar(22*j)),11,.206f);
    }
    grid(HILL,110,21,[&](float u,float v){
       V p{34*u-17,-.129f,-7.1f+11.1f*v};
       return Vertex{p,mix(woods,twilight,v),p};
    });
 }
 // Petals released at the leading edge catch the air and tumble into the wake.
 void wake(){
    if(control)return;
    for(int i=0;i<122;i++){
       int id=603*i+521;
       float release=31+85*rnd(id+71);
       float life=(f-release)*.029f;
       if(life<0||life>1.73f)continue;
       float side=bipolar(id+11);
       V head=chest(release);
       float height=.64f+.33f*bipolar(id*12)+.15f*sn(id);
       V stem=head+V{.627f+.63f*side,height,.51f+.164f*bipolar(id*13)};
       float tum=life*10+id;
       V v={.351f+1.12f*rnd(id*8),.68f+1.97f*rnd(id*5),.18f+.813f*rnd(id+831)};
       V p=stem+v*life+V{.139f*sn(tum),-2.411f*life*life,.137f*cs(tum*.71f)};
       if(p.y<.16f)continue;
       float r=(.023f+.044f*rnd(id*17))*s(0,.073f,life);
       M B=ry(tum*.41f)*rz(tum*.92f)*rx(tum*.36f);
       V c=mix(scarlet,peach,rnd(id+42)*.83f);
       grid(HAW,5,4,[&](float u,float t){
          float x=2*u-1,y=2*t-1;
          V q{x*(.21f+.79f*sqrtf(sat(1-y*y))),y*1.12f,.38f*x*x-.27f*y*y+.062f*cs(8*x)};
          return Vertex{p+B*q*r,c,{x,t,.71f}};
       });
    }
 }
 void direct()override{
    f=frame;leap=bound(f);belly=chest(f);
    track=s(22,68,f);hold=s(97,143,f);
    float ahead=.563f*(1-track)+.092f;
    float brake=sat((f-96)/47);
    pan=belly.x+ahead-4.26f*sq(brake)*(1.717f-.717f*brake);
    V target{pan,1.819f+.754f*leap-.222f*hold,0};
    V eye{pan+.866f*(1-track)-.43f*hold,1.221f+1.163f*leap,10.81f+3.281f*track};
    float span=4.107f+1.724f*track-.493f*hold;
    view(eye,target,span,belly,18.143f+15.31f*track,.032f*sn(f*.046f));
    if(!control){
       int delay[5]={0,3,7,12,19};
       for(int i=0;i<5;i++)field(recent[i],f-delay[i]);
    }
    verts.clear();faces.clear();
    solar=norm(V{-.016f,.024f,-1});
    sun({-.283f,.37f,-1},target,8.189f);
    ambient=.3f;fill=.174f;edge={.811f,.511f,.23f};key={1.27f,.946f,.611f};
    fogStart=len(eye-target)+1.23f;fogEnd= fogStart+12.117f;fogAmount=.71f;fogColour=rgb(0xfbbc6d);
    bloom=.068f;grain=1.81f;vignette=.541f;
    country();size_t start=faces.size(),base=verts.size();bank();fieldGrass();sweep(base,start);wake();
 }
 void finish()override{spread(8,.137f,172);spread(24,.114f,219);}
};
