// 82b | Shared venation on two different organisms
namespace Doppel {
enum {BLADE=M01,CARAPACE,CHITIN,GRUB,PITH,DEW};
struct Net {float relief,vein,mesh,wall,cell;};
Net phloem(float u,float v){
  float y=abs(v),x=u+.012f*sinf(y*11+12*u)*y;
  float f=(x-.146f*y-.066f*sq(y)+.006f*sinf(13*u+6*y)+.034f*(v<0))*9.4f;
  float side=abs(f-roundf(f))*.314f;
  float g=18.7f*y+1.2f*sinf(f*3.12f)+.49f*cosf(f*7+5*y)+.22f*sinf(u*63+19*y);
  float j=abs(g-roundf(g))*.055f;
  float fine=(1-s(.0009f,.0047f,j))*s(0,.12f,y);
  float minor=(1-s(.0004f,.0044f,abs(frac(f*4.0f+.18f*sinf(g))-.5f)*.076f));
  float rib=1-s(.005f,.033f*(1.15f-.46f*u),y),branch=1-s(.001f,.016f-.008f*y,side);
  float vein=max(rib,branch), wall=max(minor,fine);
  float cell=abs(frac(g)-.5f)*abs(frac(f)-.5f)*4;
  return {.044f*rib+.019f*branch+.006f*wall,vein,wall,1-s(.016f,.037f,side),cell};
}
void coat(Stage&g,Skin& f){
 int m=f.m;float u=f.uv.x,v=f.uv.y;
 if(m==BLADE){
   auto net=phloem(u,v);
   const bool wing=f.uv.z>0;
   float stain=noise2(u*13+f.uv.z,v*5)+.36f*noise2(u*33,v*21)+.15f*noise2(u*153,v*87);
   float fine=noise2(u*433,v*181),vein=control?0:net.vein,mesh=control?0:net.mesh;
   float dry=s(.72f,1.18f,stain*.36f+abs(v)*.63f+.23f*u);
   float edge=s(.899f,.996f,abs(v))+.36f*s(.95f,1,u);
   float copper=s(.82f,.97f,stain*.67f+.69f*abs(v)+.086f*u);
   V c=mix(wing?rgb(0x308b30):rgb(0x16894a),wing?rgb(0xe5e942):rgb(0xcce747),sat(.34f+.29f*stain+.42f*abs(v)+u*.18f));
   c=mix(c,rgb(0xe6922c),dry);
   c=mix(c,rgb(0x71421c),sat(.87f*copper+.41f*edge));
   if(!control)c=c*(1-.19f*net.wall-.12f*net.cell+.06f*net.mesh);
   c=mix(c,rgb(0x406126),mesh*.41f);
   c=mix(c,rgb(0xfff097),.81f*vein);
   f.sh=g.shade(f.p,g.lamp);
   if(wing&&f.uv.z>1.5f)f.sh*=.73f+.27f*s(-.07f,.21f,-v);
   f.sh=.26f+.74f*f.sh;
   f.wrap=.28f;f.pass=1.14f-.29f*mesh-.23f*vein;f.sp=.054f;
   f.c=c*(.99f+.063f*fine);f.glow=rgb(0xfcec8b)*(.084f*vein+.035f*mesh)*f.sh;
   f.n=norm(f.n+V{fine*.035f,.022f*stain,.026f*fine});
 }
 if(m==PITH||m==CARAPACE){
    f.pass=.87f;f.wrap=.26f;f.sh=.15f+.85f*g.shade(f.p,g.lamp);
    float n=noise(f.uv*66);f.c=f.c*(1+.12f*n);f.sp=.1f;
    f.glow+=f.c*(.126f*sat(dot(f.n,norm(V{-.36f,.79f,1}))));
 }
 if(m==CHITIN||m==GRUB){
    float n=noise(f.uv*99);f.n=norm(f.n+V{.02f,.027f,.029f}*n);f.c=f.c*(1+.077f*n);
    f.sp=.27f;f.rough=.38f;f.wrap=.25f;
    f.glow+=V{1,.8f,.48f}*(51*pow8(sat(dot(f.n,norm(V{-.34f,.89f,1})))));
    if(m==GRUB)f.glow+=V{1,.56f,.18f}*(42*pow4(1-f.nv));
 }
 if(m==DEW){
    V d=reflect(-f.e,f.n);
    f.glow=V{1,.99f,.83f}*(268*s(.42f,.13f,len2(d-norm(V{-.27f,.7f,.45f})))+117*pow4(1-f.nv));
    f.c=f.c*(.74f+.33f*d.y);f.sp=.81f;f.rough=.17f;f.sh=1;f.pass=.73f;
 }
}
V woodSky(Stage&g,V d){
 float fog=.44f+.43f*noise2(6*d.x,6*d.y)+.24f*noise2(17*d.x,8*d.y);
 float r=len2(d-norm(V{.13f,.12f,-1}));
 return mix(rgb(0x063f38),rgb(0x96bd65),sat(fog))+V{1,.94f,.69f}*(259*expf(-r*45)+185*expf(-r*1450));
}
void forest(Stage&g,float t){
 for(int i=0;i<93;i++){
   V base{10*bipolar(i*23),-5,-2.6f-8*rnd(i*29+4)};
   V top=base+V{3*bipolar(i*14+3),13,1.3f*bipolar(i*41+5)};
   float r=.018f+.168f*sq(rnd(i*12+8));
   V c=mix(rgb(0x0a252d),rgb(0x276c54),rnd(i*18+2));
   if(i<41)g.bar(MATTE,base,top,r,c,7,r*.67f);
   for(int k=0;k<3;k++){
     int j=i*21+k;V p=mix(base,top,.21f+rnd(j+6)*.54f);
     V size{.26f+.68f*rnd(j+21),.59f+1.1f*rnd(j*2+9),.11f};
     if(abs(p.x)<2.7f&&abs(p.y)<2.6f)continue;
     M R=rz(bipolar(j+7)*1.28f+.04f*sinf(.04f*t+i))*ry(bipolar(j+15)*1.37f);
     g.ell(LEAF,p,size,c*(1.2f+1.f*rnd(j+15)),R,9);
   }
 }
 for(int k=0;k<5;k++){
   V base{k%2?-3.1f+.6f*k:3.3f+.26f*k,-3,-1.6f-.71f*k};
   V end=base+V{-1.24f+.7f*k,4.85f+.71f*sinf(k*1.05f),-.42f};
   V mid=(base+end)*.5f+V{-.22f,1.23f,0};
   g.tube(LEAF,16,7,[&](float u){return bez(base,mid,end,u);},rgb(0x4d9138),.04f,.011f);
   for(int i=0;i<10;i++){
     V p=bez(base,mid,end,.53f+i*.05f);
     int d=i%2?1:-1;float sz=.075f+.09f*rnd(i+31*k);
     V q=p+V{d*.169f,-.031f,.1f*bipolar(i+4)};
     g.bar(LEAF,p,q,.011f,rgb(0xabcb33),5);
     g.grid(LEAF,16,7,[&](float u,float v){
       float a=u*tau,w=sz*(.17f+v+.18f*sinf(6*v)+.12f*cosf(a*5));
       V x=q+V{cosf(a)*w+.09f*d*v,-sz*v*(1.94f+v*.26f*cosf(a*5)),w*sinf(a)};
       return Vertex{x,mix(rgb(0xeae87c),rgb(0xffeed8),s(0,.65f,v)),x};
     },true);
   }
 }
}
float twig(float x,int d){return -.71f+.054f*x+.047f*sinf(1.6f*x)+(d==1?1.11f*s(-.72f,.85f,x):0);}
V stalk(float x,int d){return{x,twig(x,d),-.19f+.046f*cosf(2*x)};}
void twigs(Stage&g){
 for(int d:{-1,1}){
   g.loft(BARK,83,12,[&](float u){
     float x=mix(d==-1?-6.f:-.78f,6.f,u);
     float r=(d==-1?.114f:.057f)*(1-.54f*u+.14f*noise2(x*6,1));
     return Vertex{stalk(x,d),mix(rgb(0x5f3418),rgb(0x98a03b),.33f+.26f*noise2(x*7,2)),gray(r)};
   });
   for(int i=0;i<9;i++){
     float x=-.6f+i*.68f+.18f*bipolar(i+5);V p=stalk(x,d);
     g.loft(BARK,9,7,[&](float u){
       return Vertex{p+V{.163f*u,d*.17f*u*u,-.04f*u},rgb(0x794226),gray(.063f*(1-u)+.001f)};
     });
   }
 }
}
float eat(float t){return .48f*s(6,16,t)+.52f*s(22,36,t);}
float bite(float u,float t){
 float cut=eat(t),x=(u-.763f)*3.24f;
 return sqrtf(max(0.f,sq(.338f*cut)-x*x))*(.986f+.06f*sinf(173*u));
}
float width(float u){return .885f*powf(max(.0001f,sinf(pi*u)),.83f)*(.94f+.19f*u);}
V trueLeaf(float u,float v,float t,bool detail=true){
 float w=width(u),y=w*v-bite(u,t)*s(.16f,1,v);
 y+=.014f*(sinf(104*u)+.66f*sinf(236*u))*v;
 float z=.18f+.12f*sinf(pi*u)-.235f*abs(y)+.06f*sinf(8*u+v*3)+.018f*cosf(57*u+6*v)*v;
 if(detail&&!control)z+=phloem(u,v).relief;
 return V{-3.7f+3.65f*u-.239f*y,-.72f+1.19f*u+y+.087f*sinf(pi*u),z};
}
void leaf(Stage&g,float t){
 g.grid(BLADE,222,122,[&](float u,float v){
   v=v*2-1;
   return Vertex{trueLeaf(u,v,t),{},{u,v,0}};
 });
 for(int i=0;i<25;i++){
   float u=.16f+.73f*rnd(i*7+3),v=.81f*bipolar(i*7+4);
   if(v>.1f&&u>.47f)continue;
   float r=.011f+.054f*sq(rnd(i*7+5));
   V p=trueLeaf(u,v,t);g.ell(DEW,p+Z*.002f,V{r,r*1.1f,r*.82f},rgb(0xa3c339),{},11);
 }
 for(int i=0;i<82;i++){
   float u=.03f+i/85.f;V p=trueLeaf(u,1,t);
   g.filament(PITH,p,p+V{-.01f,.021f,.015f},p+V{-.014f,.037f*rnd(i*9)+.013f,.03f},rgb(0xffedba),.0039f);
 }
}
void grub(Stage&g,float t){
 float dip=pulse(0,11,16,22,t)+pulse(21,30,35,44,t);
 float reach=s(34,59,t),startle=pulse(58,74,87,119,t);
 V goal={-.993f+.57f*reach-.34f*startle+.083f*dip,.999f-.306f*eat(t)-.094f*dip+.208f*reach+.31f*startle,.296f};
 auto line=[&](float u){
   float v=.195f+.51f*u;
   V p=trueLeaf(v,1,0,false)+V{0,.133f+.023f*cosf(t*.17f-u*14),.077f};
   p.y+=.092f*sq(sinf(pi*u*1.34f));
   p=mix(p,goal-X*.13f+V{-.91f, .31f-.43f*reach,.041f}*(1-u),s(.57f,1.01f,u));
   return p;
 };
 // Reparameterise the curved body by length, including both ends of the bite.
 array<V,201> knots;array<float,201> acc{};float total=0;
 for(int i=0;i<=200;i++){
    knots[i]=line(i/200.f);
    if(i)total+=len(knots[i]-knots[i-1]);
    acc[i]=total;
 }
 auto spine=[&](float u){
   float distance=total*sat(u);
   int i=clamp(int(lower_bound(acc.begin(),acc.end(),distance)-acc.begin()),1,200);
   return mix(knots[i-1],knots[i],(distance-acc[i-1])/max(.00001f,acc[i]-acc[i-1]));
 };
 auto tangent=[&](float u){return norm(spine(u+.023f)-spine(u-.023f));};
 V dark=rgb(0x211930),amber=rgb(0xff9e23),cream=rgb(0xffedbd),red=rgb(0xc51b1e);
 auto girth=[&](float u){
   float r=.142f+.047f*sinf(u*pi)+.006f*sinf(t*.23f+28*u);
   return r*(.84f+.146f*sinf(pi*(frac(12*u))))*s(0,.034f,u);
 };
 g.grid(GRUB,35,204,[&](float x,float u){
    V T=tangent(u),N=norm(cross(Z,T)),B=cross(T,N);
    float angle=x*tau;
    float z=frac(12*u+.043f*sinf(7*angle+u*12));
    V c=mix(dark,cream,pulse(.45f,.51f,.63f,.66f,z));
    c=mix(c,amber,pulse(.18f,.23f,.35f,.38f,z));
    c=mix(c,rgb(0xd26c26),s(-.13f,-.75f,cosf(angle))*.55f);
    return Vertex{spine(u)+(N*cosf(angle)+B*sinf(angle))*girth(u),c,{x,u,0}};
 },true);
 for(int j=0;j<12;j++){
   float u=(j+.5f)/12.f;V p=spine(u),T=tangent(u),N=norm(cross(Z,T)),B=cross(T,N);
   float r=girth(u);
   for(int d:{1,-1}){
     V pt=p+B*(d*r*.958f);
     g.ell(CHITIN,pt,gray(.041f),amber,{},11);g.ell(CHITIN,pt+B*(d*.028f),gray(.023f),dark,{},10);
     if(j<8&&j!=3){
       float v=clamp(.195f+(p.x+3.19f)/3.61f,.18f,.638f);
       V foot=trueLeaf(v,.939f,t)+V{.019f*sinf(t*.37f+j),.017f,d*.061f};
       V joint=(p+foot)*.5f+V{.04f,-.041f,.12f*d};
       g.tube(GRUB,7,7,[&](float x){return bez(p,joint,foot,x);},amber,.059f,.024f);
       g.ell(GRUB,foot,{.047f,.034f,.036f},red,{},10);
     }
     if(j==1||j==9)g.tube(CHITIN,12,7,[&](float x){return p+B*(.068f*d*(1+x))+N*(.108f+.228f*x)+T*(.131f*x*x);},dark,.021f,.004f);
   }
   for(int k=0;k<14;k++){
      float a=k/13.f*2.74f-1.37f;V n=B*sinf(a)+N*cosf(a);V root=p+n*r;
      g.filament(PITH,root,root+n*.047f,root+n*(.079f+.027f*rnd(j*14+k))-X*.044f,cream,.0032f);
   }
 }
 V c=goal;
 M rot=rz(-.55f-.46f*dip+.43f*reach+.38f*startle);
 auto P=[&](V q){return c+rot*q;};
 g.globe(CHITIN,36,26,[&](V q,float u,float v){
  V col=mix(red,rgb(0xf77026),s(-.6f,.3f,q.y));col=mix(col,dark,s(.13f,.22f,abs(q.z))*.31f);
  return Vertex{P(q*V{.205f,.228f,.213f}),col,q};
 });
 for(int d:{-1,1}){
   for(int i=0;i<5;i++){
     V v=norm(V{.78f+.18f*cosf(i*1.23f),.12f+.26f*sinf(i*1.23f),float(d)});
     g.ell(EYE,P(v*.204f),gray(i==0?.044f:.025f),rgb(0x1b0913),rot,14);
   }
   V n=P({.12f,.139f,d*.089f}),q=P({.21f,.323f,d*.15f}),pt=P({.36f+.052f*sinf(t*.13f),.248f+.09f*d,d*.182f});
   g.tube(CHITIN,12,6,[&](float x){return bez(n,q,pt,x);},dark,.015f,.006f);
   g.ell(CHITIN,pt,gray(.021f),amber,{},9);
   g.loft(CHITIN,11,7,[&](float x){
      V b={.157f,-.048f,d*.106f};
      return Vertex{P(b+V{.122f*sinf(pi*.82f*x),-.105f*x,-d*x*(.093f+.036f*dip)}),dark,gray(.062f*(1-x)+.005f)};
   });
 }
}
void insect(Stage&g,float t){
 float unfurl=s(46,79,t),up=s(52,82,t),walk=s(75,143,t);
 float step=walk*3.0f;
 V origin{1.14f+1.69f*walk,-.14f+.13f*up+.11f*walk,.127f+.29f*up+.037f*sinf(t*.31f)*up};
 M R=rz(-.135f+.266f*up+.046f*sinf(t*.19f)*up)*ry(.114f+.14f*up)*rx(.13f*sinf(t*.18f)*up-.462f*walk);
 auto P=[&](V p){return origin+R*p;};
 V green=rgb(0x7eac26),copper=rgb(0xb44b21),amber=rgb(0xffbd34),dark=rgb(0x312223),lime=rgb(0xd7df47);
 for(int k=0;k<10;k++){
   float x=-1.01f+.165f*k;
   float r=.195f+.37f*sinf((k+.6f)/10.3f*pi);
   g.globe(CARAPACE,23,14,[&](V q,float u,float v){
     V w=q*V{.211f,r,.107f};
     V hue=mix(mix(green,rgb(0x3d7335),s(.28f,.89f,q.x)),copper,s(.72f,.99f,abs(q.y)));
     return Vertex{P(V{x,0,-.02f}+w),hue,w};
   });
 }
 g.globe(CARAPACE,38,21,[&](V q,float u,float v){
   return Vertex{P(V{.657f,0,.024f}+q*V{.55f,.283f*(1-.29f*q.x),.142f}),mix(green,lime,s(.7f,1,abs(q.y))),q};
 });
 for(int d:{-1,1}){
   // Wing tips slide apart as the abdomen lifts.
   auto wing=[&](float u,float v,bool relief=true){
     float w=powf(max(.00001f,sinf(pi*u)),.77f)*(.98f-.39f*u);
     float y=w*(v-.09f)*(1+.025f*sinf(68*u)+.022f*sinf(162*u+5*v));
     y+=u*.078f+.174f*up*(1-u);
     float z=.15f+.09f*sinf(pi*u)+.047f*d-.196f*y+.038f*sinf(13*u+v*6);
     z+=.076f*v*unfurl*sinf(.17f*t+5*u);
     if(relief&&!control)z+=phloem(1-u,d*v).relief;
     return P({-1.39f+2.19f*u+.06f*sinf(pi*u)*v,d*y,z});
   };
   g.grid(BLADE,172,71,[&](float u,float v){return Vertex{wing(u,v),{},{1-u,d*v,d==1?1.f:2.f}};});
   for(int k=0;k<8;k++){
     float a=.071f+.1f*k;
     V p=wing(a,.99f);
     g.filament(PITH,p,p+R.y*(.023f*d),p+R.y*(.039f*d)-R.x*.019f,lime,.0044f);
   }
 }
 for(int d:{-1,1})for(int i=0;i<3;i++){
    float extend=s(44+6*i+(d>0?4:0),70+5*i+(d>0?4:0),t);
    int phase=((i+(d==1))%2);
    float span=step+.5f*phase,now=frac(span);
    float arc=s(0,.51f,now);
    float ahead=(floorf(span)+arc-.5f*phase)*.56333f;
    float pop=4*arc*(1-arc);
    V socket=P({.11f+i*.345f,.211f*d,-.041f});
    V support=stalk(.61f+1.183f*i+ahead,d)+V{0,0,d==1?.037f:.066f};
    V toe=mix(P({-.018f+i*.31f,.47f*d,-.084f}),support,extend)+V{.026f*pop,d*.079f*pop,.336f*pop};
    V knee=mix((socket+toe)*.5f,P({-.327f+float(i)*.759f,d*(1.02f+.117f*cosf(i*3.1f)-.19f*pop),.139f+.103f*pop}),extend);
    V ankle=mix(knee,toe,.85f)+V{(i-1)*.087f,.036f*d,.018f};
    for(int l=0;l<2;l++){
       V a=l?knee:socket,b=l?ankle:knee;
       M basis=orient(b-a,Z);
       g.grid(CARAPACE,12,27,[&](float u,float v){
         float angle=tau*u,flange=(l?.094f:.147f)*powf(max(.0001f,sinf(pi*v)),.74f)*(.77f+.19f*sinf(19*v)+.043f*sinf(82*v));
         float x=cosf(angle)*(.024f+flange),y=sinf(angle)*(.024f+.023f*sinf(pi*v));
         V p=mix(a,b,v)+basis*V{x,y,0};
         V c=mix(green,lime,s(.34f,.89f,abs(cosf(angle))));
         c=mix(c,rgb(0x415326),s(.087f,.011f,abs(cosf(angle)))*.92f+.44f*s(.17f,.011f,abs(sinf((v-.19f*abs(cosf(angle)))*27))));
         c=mix(c,copper,s(.87f,.998f,abs(cosf(angle)))*s(.45f,.99f,sinf(17*v)));
         return Vertex{p,c,{u,v,float(i)}};
       },true);
       g.bar(PITH,a,b,.024f,dark,7,.017f);
    }
    g.ell(CARAPACE,knee,gray(.059f),amber,{},11);
    g.bar(CARAPACE,ankle,toe,.024f,copper,7,.014f);
    for(int j:{-1,1}){
      V a=toe+V{.043f*j,-.018f*d,-.022f};
      g.tube(CHITIN,7,5,[&](float u){return bez(ankle,toe+V{j*.02f,-.016f*d,.051f},a,u);},dark,.014f,.003f);
    }
 }
 M head=R*rz(.16f*sinf(t*.129f)*unfurl+.19f*s(76,94,t))*ry(-.42f*up);
 auto H=[&](V p){return P({1.099f,0,-.031f+.097f*unfurl})+head*p;};
 g.globe(CARAPACE,36,23,[&](V q,float u,float v){
    V p=q*V{.211f,.196f*(1-.32f*q.x),.169f};
    return Vertex{H(p),mix(green,lime,s(.36f,.9f,q.z)),q};
 });
 for(int d:{-1,1}){
   V e=H({.022f,.165f*d,.081f});
   g.ell(CHITIN,e,gray(.106f),amber,head,16);
   g.ell(EYE,e+head.y*(.031f*d)+head.z*.021f,gray(.092f),rgb(0x54220f),head,18);
   g.ell(EYE,e+head.x*.038f+head.z*.087f+head.y*(d*.029f),gray(.042f),rgb(0x1a1022),head,14);
   auto antenna=[&](float u){
     float w=sinf(.138f*t+3.6f*u+d)*.13f;
     return H({.112f+.65f*u,.091f*d+d*sq(u)*(.11f+w+.24f*unfurl),.093f+.06f*sinf(5*u+.086f*t)});
   };
   g.tube(CHITIN,27,7,antenna,dark,.018f,.004f);
   for(int k=0;k<10;k++)g.ell(CHITIN,antenna(k/10.f),gray(.016f-.0006f*k),amber,{},8);
   g.ell(CHITIN,H({.147f,.062f*d,.043f}),{.091f,.057f,.059f},copper,head,14);
 }
}
}
void sceneB(Stage&g){
 using namespace Doppel;
 float t=g.frame,glide=s(75,143,t);
 g.view({-.71f+6.78f*glide,1.41f-.41f*glide,10},{-.26f+3.32f*glide,.068f+.042f*glide,0},7.1f-1.63f*glide,{0+3*glide,.08f,.20f},76,-.062f+.094f*glide);
 g.keep=1.19f;g.ambient=.31f;g.fill=.32f;g.hue=1.067f;
 g.sky=rgb(0x9fcfa8);g.ground=rgb(0x9f5d42);g.key={1,.99f,.73f};
 g.sun({.23f,.47f,-1},{.57f,0,0},8.55f);
 g.kicker=norm(V{-.35f,.87f,-.62f});g.edge={1.13f,.95f,.54f};
 g.fogColour=rgb(0x347256);g.fogStart=.91f;g.fogEnd=12;g.fogAmount=.45f;
 g.env=woodSky;g.paint=coat;g.exposure=1.08f;g.grain=2.f;g.vignette=.81f;
 forest(g,t);twigs(g);leaf(g,t);grub(g,t);insect(g,t);
}
