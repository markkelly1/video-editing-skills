#pragma once
namespace sanctuary {
enum Mat {Stone,Eye,Detail,Side,Root,Rootlet,Portal,Leaf,ShadowLeaf,Flower,Tree,Brick,Chips,Far,Temple,Sunlit,Step};
const V sandstone(202,148,84), jade(62,134,92),saffron(244,124,37), shade(9,32,48);
F wave(F f){return 1-4*abs(fract(f)-.5f);}
F crack(F y){return .066f*wave(y*1.42f+.1f)+.03f*wave(y*3.088f)-.013f*wave(y*9.725f)+.019f*nois(17*y,33);}
struct Face{
 F z,black,lichen;
};
// A worn high relief. Height, occluded incisions and lichen are functions
// of the same original stone coordinates on either side of the fracture.
Face carving(F x,F y){
 F a=abs(x),b=y-.091f,edges=.31f;
 F y0=1-S(-1.326f,-.1f,y);
 F outline=sq(a/(1.355f-.136f*y0))+sq(b/1.71f);
 F z=.038f+.72f*powf(max(.001f,1-outline),.439f);
 F dark=0;
 F ang=atan2f(b,x);
 z+=.077f*pulse(outline,1.155f,.049f)+.067f*pulse(outline,1.284f,.064f);
 z+=.034f*(1+cosf(42*ang))*pulse(outline,1.209f,.07f);
 F e=a-.545f,v=y-.214f;
 F q=e/.394f;
 F eyeline=.205f-.083f*(1-sq(q))+.035f*q;
 F lens=S(1.14f,.72f,abs(q));
 F brow=.519f+.135f*(1-sq(q*.83f))-.025f*q;
 z-=.154f*pulse(e,0,.486f)*pulse(v,0,.314f);
 z+=.115f*lens*pulse(y,eyeline+.076f,.115f);
 z+=.078f*lens*pulse(y,eyeline-.056f,.068f);
 z-=.046f*lens*pulse(y,eyeline,.022f);
 z+=.139f*S(1.42f,.88f,abs(q))*pulse(y,brow,.112f);
 z-=.053f*S(1.37f,.88f,abs(q))*pulse(y,brow+.117f,.04f);
 dark+=.77f*lens*pulse(y,eyeline,.021f)+.26f*lens*pulse(y,brow+.105f,.04f);
 z+=.138f*pulse(a,.668f,.327f)*pulse(y,-.119f,.31f);
 // Rounded bridge, nostril wings, philtrum.
 F N=.136f+.055f*S(.395f,-.241f,y);
 z+=.41f*pulse(a,0,N)*S(.715f,.044f,y)*S(-.48f,-.292f,y);
 z+=.116f*pulse(a,0,.186f)*pulse(y,-.23f,.129f);
 z+=.184f*pulse(a,.204f,.095f)*pulse(y,-.283f,.118f);
 z-=.086f*pulse(a,.167f,.058f)*pulse(y,-.344f,.036f);
 dark+=.57f*pulse(a,.162f,.062f)*pulse(y,-.344f,.037f);
 z-=.047f*pulse(a,0,.043f)*pulse(y,-.473f,.106f);
 z+=.088f*pulse(a,0,.582f)*pulse(y,-.65f,.29f);
 F xlip=a/.54f,lip=-.709f+.115f*sq(xlip)+.042f*pulse(a,.153f,.123f),mask=S(1.041f,.55f,xlip);
 z+=.144f*mask*pulse(y,lip+.062f,.075f);
 z+=.125f*mask*pulse(y,lip-.077f,.094f);
 z-=.057f*S(1.09f,.79f,xlip)*pulse(y,lip,.023f);
 dark+=.64f*S(1.06f,.816f,xlip)*pulse(y,lip,.023f);
 z+=.109f*pulse(a,0,.464f)*pulse(y,-1.153f,.217f);
 F band=y-1.027f+.126f*a*a;
 F high=S(.917f,1.16f,y+.128f*a*a);
 z+=.1f*pulse(band,0,.05f)+.147f*pulse(band,.111f,.052f);
 z+=.062f*(1+cosf(31*x))*pulse(band,.208f,.107f);
 z+=.08f*pulse(band,.31f,.042f);
 z+=.078f*high*sq(cosf(10*x+2.13f*y))*pulse(band,.57f,.196f);
 F medallion=sq(a/.196f)+sq((y-.861f)/.254f);
 z+=.077f*pulse(medallion,1,.246f)+.127f*pulse(medallion,0,.447f);
 z+=.083f*pulse(a,1.7f,.094f)+.095f*pulse(a,1.862f,.044f);
 z+=.097f*pulse(y,-1.76f,.046f)+.119f*pulse(y,-1.91f,.048f);
 F soot=.47f*nois(x*3,y*2.85f)+.29f*nois(x*8,y*7)+.15f*nois(x*22,y*25)+.09f*nois(x*59,y*62);
 F erosion=nois(x*28,y*25);
 z+=.022f*soot+.0054f*erosion+.0028f*nois(x*63,y*56);
 dark+=.035f*erosion;
 F lichen=S(.21f,.56f,soot+.29f*S(.81f,1.2f,outline));
 return {z,dark,lichen};
}
struct Shot{
 F t,pressure,part,breakage,fall,travel,wind;
 Shot(F t):t(t){
  pressure=S(.167f,.521f,t);
  part=release(t,.378f,.787f,.031f);
  breakage=S(.392f,.58f,t);
  fall=S(.488f,.918f,t);travel=S(.61f,1.147f,t);wind=.052f+.114f*pulse(t,.647f,.191f);
 }
 V motion(V p,F s)const{
  F q=part;
  // The wounded side tips and tears free first.
  F kick=pulse(t,.462f,.084f)*S(.305f,.447f,t);
  q+=s<0?.052f*kick:-.031f*kick;
  F drop=release(t,s<0?.442f:.526f,s<0?.802f:.893f,.051f);
  F j=.024f*pulse(t,.451f,.042f)*sinf(159*t);
  V pivot=V(s*1.246f,-1.71f,-.28f);
  V w=turn(p-pivot,Z,-s*(.027f*pressure+.197f*q+.166f*drop+j));
  w=turn(w,Y,s*(.184f*q+.221f*drop));
  return pivot+w+V(s*(.016f+.048f*pressure+1.26f*q+.583f*drop),-.36f*q-.466f*drop,-.142f*q+.487f*drop);
 }
 // A spall carries the actual carved left eyebrow. Cut each triangle by
 // the same vein, keep the face grain, and expose the two matching edges.
 void looseBrow(Mesh& m,int first)const{
  if(t<=.303f)return;
  const int last=m.tris.size();
  const F pry=S(.303f,.431f,t),dt=4.83f*max(t-.424f,0.f);
  const V o=motion(V(),-1),out=motion(Z,-1)-o,up=motion(Y,-1)-o;
  const V hinge=motion(V(-.202f,.57f,.639f),-1);
  const V centre=motion(V(-.652f,.615f,.556f),-1);
  V free=hinge+turn(centre-hinge,up,.88f*pry)+out*(.076f*pry);
  free+=V(-1.46f*dt,-.151f*pry-.927f*dt-5.74f*sq(dt),1.75f*dt);
  auto spin=[&](V p){
   return turn(turn(turn(p,up,.88f*pry+1.52f*dt),Z,.073f*pry+3.32f*dt),X,1.43f*dt);
  };
  auto lift=[&](Vertex a){
   a.p=free+spin(a.p-centre);a.n=spin(a.n);return a;
  };
  auto under=[&](Vertex a){
   F g=nois(a.u*16,a.v*17);
   a.p-=out*(.306f+.043f*g+.063f*nois(a.u*7,a.v*11));
   a.c=V(123,81,44)*(.96f+.21f*g);
   a.n=unit(a.n+V(.26f*g,.18f*nois(a.u*23,a.v*14),.09f));
   return a;
  };
  auto line=[](Vertex a){
   F x=a.u,y=a.v-.591f+.318f*sq(a.u+.513f);
   return sq((x+.656f)/.491f)+sq(y/.326f)-1+
    .107f*wave(x*6.12f+y*4.27f)+.095f*nois(x*16,y*13)+.065f*nois(x*38,y*29);
  };
  auto append=[&](const Vertex* v,int n,int mat){
   if(n<3)return;
   int j=m.verts.size();
   for(int i=0;i<n;i++)m.verts.push_back(v[i]);
   for(int i=2;i<n;i++)m.tris.push_back({j,j+i-1,j+i,mat});
  };
  for(int k=first;k<last;k++){
   Tri tri=m.tris[k];
   Vertex a=m.verts[tri.a];
   if(a.u>-.03f||a.u< -1.37f||a.v<-.037f||a.v>1.05f)continue;
   Vertex v[]={a,m.verts[tri.b],m.verts[tri.c]};
   F d[]={line(v[0]),line(v[1]),line(v[2])};
   if(min({d[0],d[1],d[2]})>=0)continue;
   Vertex slab[4],flake[4],seam[2],bed[4];int ns=0,nf=0,ne=0;
   for(int i=0;i<3;i++){
    int j=(i+1)%3;
    if(d[i]<0)flake[nf++]=v[i];else slab[ns++]=v[i];
    if((d[i]<0)==(d[j]<0))continue;
    F w=d[i]/(d[i]-d[j]);
    Vertex edge{mix(v[i].p,v[j].p,w),mix(v[i].c,v[j].c,w),
                unit(mix(v[i].n,v[j].n,w)),mix(v[i].u,v[j].u,w),mix(v[i].v,v[j].v,w)};
    slab[ns++]=flake[nf++]=seam[ne++]=edge;
   }
   append(slab,ns,Stone);
   for(int i=0;i<nf;i++)bed[i]=under(flake[i]);
   append(bed,nf,Stone);
   if(dt<.97f){
    for(int i=0;i<nf;i++){flake[i]=lift(flake[i]);bed[i]=lift(bed[i]);}
    append(flake,nf,Stone);append(bed,nf,Stone);
   }
   if(ne==2){
    // Subdivide the thickness. Both newly exposed planes share
    // the same fault and the grain follows it into the stone.
    auto facet=[&](Vertex a,F depth){
     V b=under(a).p;
     F g=nois(a.u*18+depth*6,a.v*16-depth*4);
     F j=nois(a.u*9+depth*3,a.v*12+depth*7);
     V slip=V(.029f*g,.038f*j,.016f*j)*sin(pi*depth);
     a.p=mix(a.p,b,depth)+slip;
     a.u+=depth*.179f;a.v+=depth*.26f;
     a.c=V(183,127,76)*(.81f+.18f*g+.17f*j);
     return a;
    };
    Vertex prev[2]={facet(seam[0],0),facet(seam[1],0)};
    for(int layer=1;layer<=8;layer++){
     F v=layer/8.f;
     Vertex wall[]={prev[0],prev[1],facet(seam[1],v),facet(seam[0],v)};
     prev[0]=wall[3];prev[1]=wall[2];
     V n=unit(cross(wall[1].p-wall[0].p,wall[3].p-wall[0].p));
     for(auto& w:wall)w.n=n;
     append(wall,4,Side);
     if(dt<.97f){for(auto& w:wall)w=lift(w);append(wall,4,Side);}
    }
   }
   // Replace the unsplit triangle, including when only the bed remains.
   m.tris[k]=m.tris.back();m.tris.pop_back();
  }
 }
 void panel(Mesh &m,F s)const{
  auto point=[&](F u,F v){
   F y=-2.27f+5.333f*v,x=mix(crack(y),s*2.267f,u);
   Face f=carving(x,y);
   V c=mix(sandstone,V(64,138,73),f.lichen);
   return Pt{motion(V(x,y,f.z),s),c*(1-f.black),x,y};
  };
  int first=m.tris.size();
  m.surface(179,368,Stone,point);
  if(s<0)looseBrow(m,first);
  // Continue the cut into the solid body of the wall.
  for(int border=0;border<4;border++)m.surface(border<2?368:179,7,Side,[&](F u,F v){
   Pt p=border<2?point(F(border),u):point(u,F(border-2));
   F x=p.s,y=p.r,z=carving(x,y).z;
   V q=V(x+v*(.124f*nois(4.6f*y,5*v)+.043f*nois(14*y,7*v)),y,mix(z,-.739f,v));
   return Pt{motion(q,s),V(125,82,53),x+v,y};
  });
  // Ear spirals and hanging annular earrings are cut free of the backing.
  for(int k=0;k<3;k++){
   F rad=.17f-.029f*k;
   m.pipe(54,11,Detail,[&](F u){
    F a=twopi*u;
    V p(s*(1.329f+rad*cosf(a)),.062f+(.43f-.075f*k)*sinf(a),.303f-.049f*k+.051f*cosf(a));
    return Pt{motion(p,s),sandstone,.049f-.004f*k};
   });
  }
  for(int k=0;k<2;k++)m.pipe(53,10,Detail,[&](F u){
   F a=twopi*u;
   V p(s*(1.364f+(.148f+.092f*k)*cosf(a)),-.611f+(.247f+.117f*k)*sinf(a),.238f);
   return Pt{motion(p,s),V(222,156,72),.043f-.012f*k};
  });
  for(int k=0;k<19;k++){
   F a=twopi*k/19;
   V p(s*(1.364f+.189f*cosf(a)),-.611f+.3f*sinf(a),.245f);
   m.egg(motion(p,s),Z*.052f,.043f,V(223,161,68),Detail,5,7);
  }
 }
 void roots(Mesh &m,F s)const{
  F side=s<0?0:.064f;
  for(int i=0;i<5;i++){
   F e=release(t,-.137f+side+.029f*i,.444f+side+.03f*i,.041f);
   F grow=.213f+.731f*e+.111f*breakage;
   F phase=i*1.83f+s;
   auto trace=[&](F u){
    F v=u*grow;
    F y=2.873f-3.67f*v;
    F start=1-S(.044f,.44f,v);
    F k=sin(11*v+phase)*.087f;
    F bend=.026f+.093f*i+.162f*k;
    F x=s*(.36f*start+.053f+start*start*.77f+bend*S(.054f,.667f,v)*(.32f+v)+.151f*sinf(v*9+phase)*start);
    x+=(.041f*sinf(y*8.847f)+.023f*sinf(y*5.84f))*S(.047f,.47f,v);
    if(i>0)x+=s*(.46f+.066f*i)*S(.433f,.95f,v)*(.66f+.37f*sinf(v*11+phase));
    F r=(.129f+.106f*pressure)*(.73f-.129f*i)*(.44f+.67f*(1-u))*sqrtf(max(.001f,1-u*u*u));
    F z=0;
    for(int j=-5;j<=5;j++)z+=carving(x,y+j*.038f).z*((6-abs(j))/36.f);
    z+=.057f+r*.481f;
    if(y>1.37f)z+=.22f*S(1.37f,2.41f,y);
    if(s<0){
     // Rootlets lift with the rim until it breaks, then spring back.
     F give=S(.303f,.431f,t)*S(.535f,.43f,t);
     z+=give*S(-.119f,-.755f,x)*S(1.31f,.83f,y)*S(-.26f,.33f,y)*.622f;
    }
    V p=motion(V(x,y,z),s);
    return Pt{p,mix(V(156,59,28),V(240,121,34),.31f+.52f*u+.092f*i),r};
   };
   m.pipe(116,14,i==0?Root:Rootlet,trace);
  }
 }
 void box(Mesh &m,V o,V r,V color,int tag,F taper=1)const{
  m.surface(1,4,tag,[&](F u,F v){
   V c=V(cosf((v+.125f)*twopi)*1.414213f,0,sinf((v+.125f)*twopi)*1.414213f);
   V p=o+c*r*mix(1.f,taper,u)+Y*(2*u-1)*r.y;
   return Pt{p,color,u,v};
  },true);
  m.surface(1,1,tag,[&](F u,F v){return Pt{o+V((2*u-1)*taper,1,(2*v-1)*taper)*r,color,u,v};});
  m.surface(1,1,tag,[&](F u,F v){return Pt{o+V((2*u-1),-1,(2*v-1))*r,color,u,v};});
 }
 void spire(Mesh &m,V o,F scale,V c)const{
  auto block=[&](F y,F w,F h,F d,F taper=1,F l=1){
   box(m,o+Y*(y*scale),V(w,h,d)*scale,c*l,Temple,taper);
  };
  block(.35f,.97f,.4f,.69f,.89f);block(.754f,1,.07f,.76f);
  block(1.353f,.665f,.6f,.5f,.96f);
  for(int i=-2;i<=2;i++){
   box(m,o+V(i*.29f,1.351f,.536f)*scale,V(.054f,.526f,.095f)*scale,c*.73f,Temple);
  }
  block(1.937f,.851f,.083f,.67f);block(2.05f,.728f,.071f,.573f);
  for(int i=0;i<6;i++){
   F w=.642f-.079f*i,y=2.12f+.225f*i;
   block(y+.107f,w,.114f,w*.84f,.807f);
   block(y+.017f,w*1.091f,.037f,w*.92f,.964f,1.28f);
   for(F s:{-1.f,1.f}){
    box(m,o+V(s*w, y+.096f, .41f*w)*scale,V(.045f,.101f,.044f)*scale,c,Temple,.15f);
   }
  }
  block(3.666f,.174f,.298f,.174f,.24f);
  block(4.052f,.074f,.192f,.074f,.045f);
  m.egg(o+Y*(3.882f*scale),Y*.096f*scale,.121f*scale,c,Temple,5,9);
  // Recessed inner door and a pair of corbelled arches carved in the outer wall.
  for(int i=0;i<3;i++){
   F y=.426f+i*.111f;
   box(m,o+V(0,y,.764f)*scale,V(.68f-.067f*i,.056f,.476f-.122f*i)*scale,V(81,48,46),Portal);
  }
  for(int k=0;k<6;k++){
   F d=.765f+.081f*k;
   box(m,o+V(0,d,.685f)*scale,V(.446f-.016f*k,.042f,.095f)*scale,V(82,43,47),Portal);
  }
  for(F s:{-1.f,1.f}){
   for(int i=0;i<2;i++){
    F x=s*(.268f+.124f*i);
    box(m,o+V(x,1.194f,.753f)*scale,V(.051f,.382f,.067f)*scale,V(169,84,46),Portal);
    for(int j=0;j<4;j++)box(m,o+V(x,1.444f+.063f*j,.751f)*scale,V(.071f+.014f*abs(j-2),.031f,.082f)*scale,V(184,93,51),Portal);
   }
   for(int i=0;i<5;i++){
    F x=s*(.449f-.083f*i),y=1.682f+.065f*i;
    box(m,o+V(x,y,.71f)*scale,V(.107f,.052f,.13f)*scale,V(189,89,39),Portal);
   }
  }
  box(m,o+V(0,1.163f,.792f)*scale,V(.212f,.379f,.031f)*scale,V(12,23,32),Portal);
  // Only the central passage opens towards the sun.
  if(abs(o.x)<.37f){
   F e=S(.681f,.953f,t);
   box(m,o+V(0,1.179f,.824f)*scale,V(.158f,.329f,.016f)*scale,V(255,131,24),Portal);
   box(m,o+V(0,1.122f,.856f)*scale,V(.119f,.292f,.014f)*scale,V(255,207,83),Portal);
   for(F s:{-1.f,1.f}){
    box(m,o+V(s*(.083f+.147f*e),1.18f,.91f)*scale,V(.087f,.337f,.014f)*scale,V(34,32,29),Portal);
   }
  }
  for(int i=0;i<6;i++){
   F y=2.138f+.225f*i,w=.644f-.081f*i;
   for(int j=-1;j<=1;j++){
    box(m,o+V(w*.627f*j,y+.102f,.806f*w)*scale,V(.046f,.114f,.052f)*scale,V(131,68,47),Portal,.69f);
   }
  }
  for(F s:{-1.f,1.f})for(int k=0;k<3;k++){
   F h=1.21f+.129f*k;
   F x=s*(.767f+.067f*k);
   box(m,o+V(x,h,.545f)*scale,V(.052f,.095f,.079f)*scale,V(122,58,39),Portal,.21f);
  }
 }
 void palm(Mesh&m,V pos,F H,F phase,V c,int tag)const{
  V a=xy(phase),b=V(-a.y,a.x,0);
  auto q=[&](F u){return pos+H*(Y*u+.213f*X*sinf(u*1.88f+phase)*u+.037f*Z*sinf(phase*6+u)*u);};
  m.pipe(14,6,tag,[&](F u){return Pt{q(u),c,.024f*H*(1-.624f*u)};});
  V top=q(1);
  for(int i=0;i<11;i++){
   F ang=i*2.4f+phase;
   V d=xz(ang),e=cross(d,Y);
   F L=H*(.37f+.084f*sinf(i+phase));
   F tilt=.43f+.304f*sinf(ang*5);
   auto leaf=[&](F u){return top+L*(d*(u*.76f)+Y*(tilt*u-.76f*u*u)+e*(.054f*u*sin(phase+t*5)));};
   m.surface(15,2,tag,[&](F u,F v){
    F l=2*v-1;
    return Pt{leaf(u)+(e*.091f*l-Y*.044f*abs(l))*L*sinf(pi*u),c,u,v};
   });
   for(F s:{-1.f,1.f})for(int j=0;j<10;j++){
    F u=.065f+j*.082f;
    V p=leaf(u);
    m.surface(3,1,tag,[&](F v,F w){
     V q=p+L*(e*(s*.158f*sinf(u*pi)*v)+d*(.104f*v+.039f*w*(1-v))+Y*(-.239f*v*v*sinf(pi*u)));
     return Pt{q,c,v,w};
    });
   }
  }
 }
 void landscape(Mesh&m)const{
  RNG r{821762};
  for(int layer=0;layer<4;layer++){
   F z=-42+layer*7;
   V c=mix(V(196,90,81),V(74,63,80),layer*.29f);
   m.surface(208,3,Far,[&](F u,F v){
    F x=(u-.5f)*62;
    F h=1.93f-.63f*layer+1.64f*nois(.153f*x+9*layer,3)+.55f*nois(.448f*x+4.1f*layer,8)+.228f*nois(x*3+layer,7);
    h+=abs(x)*.17f-pulse(x,0,7)*1.27f;
    return Pt{V(x,mix(-5.f,h,v),z+.58f*sinf(.77f*x+3*v)),c,u,v};
   });
  }
  for(int k=-5;k<=5;k++){
   F x=k*1.94f;
   F h=k==0?1.232f:abs(k)%2==0?.894f:.614f;
   V loc=V(x,-2.06f,-17.8f+1.25f*cosf(k*2.3f));
   spire(m,loc,h*(1+.049f*r.b()),V(38,54,70));
  }
  box(m,V(0,-1.913f,-16.7f),V(9.75f,.27f,1.05f),V(23,55,60),Temple);
  for(int j=0;j<3;j++){
   F depth=-16+j*4;
   F gap=2.7f+.278f*j;
   for(int s:{-1,1}){
    for(int k=0;k<19;k++){
     F x=s*(gap+float(k)*.52f+.67f*r.b()),z=depth+1.73f*r.b();
     F h=clamp(.357f+.19f*abs(x)+.76f*r.b(),.392f,3.3f);
     V p(x,-2.67f,z);
     V c=mix(V(38,67,71),V(82,107,83),r());
     if(k%4==0)palm(m,p,h*r.span(1.047f,1.954f),twopi*r(),c*.68f,Tree);
     for(int a=0;a<6;a++){
      V o=p+V(r.b()*.435f,r()*h,.71f*r.b());
      F H=r.span(.31f,.617f),W=r.span(.355f,.671f);
      V col=c*r.span(.726f,1.2f);
      m.surface(6,11,Tree,[&](F u,F v){
       F a=(u-.5f)*(pi-.009f),b=v*twopi;
       V dir=xz(b)*cosf(a)+Y*sinf(a);
       V q=o+dir*V(W,H,W)*(.94f+.088f*nois((o+dir)*3.47f)+.117f*nois(dir*9));
       return Pt{q,col,u,v};
      },true);
     }
    }
   }
  }
  // A narrow sunlit causeway catches the slit of light.
  for(int i=0;i<31;i++){
   F z=-14.91f+.46f*i;
   F h=-2.215f-.013f*i;
   box(m,V(0,h,z),V(1.49f,.116f,.224f),V(196,109,69),Step);
   for(int s:{-1,1}){
    if(i%3==0){
     V p(1.486f*s,h+.142f,z);
     box(m,p,V(.105f,.307f,.124f),V(119,76,53),Step,.79f);
     box(m,p+Y*.33f,V(.119f,.032f,.123f),V(156,79,47),Step);
     box(m,p+Y*.398f,V(.083f,.052f,.097f),V(155,76,42),Step,.627f);
     box(m,p+Y*.477f,V(.058f,.072f,.058f),V(155,76,42),Step,.108f);
    }
    if(i%2==0)box(m,V(1.509f*s,h+.115f,z),V(.078f,.07f,.476f),V(103,79,48),Step);
   }
  }
  m.surface(66,41,Sunlit,[&](F u,F v){
   F x=(u-.5f)*36,z=-2-v*32;
   return Pt{V(x,-2.86f+.023f*sinf(z*12+x*2+7*t),z),V(125,63,36),u,v};
  });
 }
 void blade(Mesh&m,V origin,V axis,F width,F phase,V color,int type=Leaf,bool cleft=false)const{
  F L=len(axis);
  V d=unit(axis),h=unit(cross(Z,d)+Z*(.71f*sinf(phase))),v=cross(d,h);
  F wave=sin(phase*3.17f);
  F sigh=sin(phase*1.17f+t*5.77f);
  int M=cleft?46:(L>.42f?17:7),N=L>.42f?6:4;
  m.surface(M,N,type,[&](F u,F x){
   F s=x*2-1;
   F span=powf(max(.0001f,sinf(u*pi)),.706f);
   F split=cleft?.685f*pow8(cosf(u*25.1f+phase+copysignf(.604f,s)))*S(.113f,.361f,u):.07f*sinf(24*u);
   F radius=width*span*(1-split*abs(s));
   V center=origin+axis*u+Y*(.161f*L*sinf(pi*u)-.18f*L*u*u);
   center+=h*L*(wind*sigh*u*u+.07f*wave*sinf(4*u));
   V b=turn(h,d,.563f*wave*u);
   V q=center+b*(s*radius)+v*(radius*(.16f*s*s+.156f*wave*s+.074f*abs(s)*sinf(31*u)));
   V cl=color*(.816f+.282f*u+.166f*wave*s);
   return Pt{q,cl,u,s};
  });
 }
 void frond(Mesh&m,V p,V a,F theta,V c,int type=Leaf)const{
  F l=len(a);
  auto trunk=[&](F u){
   return p+a*u+Y*(.31f*l*sin(u*pi*.927f))+X*(.094f*l*u*u*sinf(theta+4.6f*t));
  };
  m.pipe(21,5,type,[&](F u){return Pt{trunk(u),c,.012f*l*(1-.832f*u)};});
  V f=unit(cross(Z,a));
  for(int s:{-1,1})for(int j=0;j<14;j++){
   F u=.107f+j*.058f+.016f*s;
   V bend=trunk(min(1.f,u+.024f))-trunk(u);
   F r=.35f+.65f*sinf(pi*u);
   V axis=unit(bend)*.116f*l+f*(s*r*l*.18f)+Z*(.088f*s*l*sinf(theta+3*u));
   blade(m,trunk(u),axis,.031f*l*r,theta+u,c*(s<0?.84f:1.08f),type);
  }
 }
 void spray(Mesh&m,V p,F l,F phase)const{
  for(int j=0;j<8;j++){
   F a=phase+j*2.4f;
   V q=p+Y*(l*.113f*j)+X*(.093f*l*sinf(j*.535f));
   V axis=V(.341f*cosf(a),.215f+.017f*j,.35f*sinf(a))*l;
   blade(m,q,axis,l*.13f,a,V(246,44+11*j,25),Flower);
   m.egg(q+axis*.68f,Y*(.074f*l),.035f*l,V(254,168,47),Flower,4,5);
  }
 }
 void jungle(Mesh&m)const{
  RNG r{385762};
  const V green(32,146,82),blue(21,91,89);
  for(F s:{-1.f,1.f}){
   // A pair of buttressed fig trees border the sealed passage.
   for(int j=0;j<4;j++){
    F x=s*(2.547f+j*.425f),z=-.797f+.569f*j;
    auto trunk=[&](F u){
     return V(x+s*(.255f*sinf(7*u+j*3)+.154f*sinf(j*3+u*3)),-2.791f+5.976f*u,z+.286f*sinf(6*u+j));
    };
    m.pipe(32,10,Rootlet,[&](F u){return Pt{trunk(u),V(65,67,37),.247f+.332f*pow4(1-u)};});
    for(int k=0;k<9;k++){
     F u=r.span(.048f,.943f),angle=r()*twopi;
     V o=trunk(u);
     V a=V(s*r.b(),r.span(.181f,.942f),r.span(.32f,.821f));
     V c=mix(green,blue,r())*r.span(.427f,1.05f);
     blade(m,o,a,r.span(.119f,.286f),angle,c,Leaf,k%3==1);
    }
   }
   for(int k=0;k<23;k++){
    V o(s*r.span(1.95f,4.13f),r.span(-2.58f,-1.66f),r.span(.281f,2.016f));
    F angle=r.span(.59f,2.83f);
    F len=r.span(.71f,1.61f);
    V a=V(s*cosf(angle),sinf(angle),.47f*r.b())*len;
    V c=mix(green,blue,r())*r.span(.513f,1.45f);
    if(k%5==0)frond(m,o,a,r.span(2,8),c);
    else blade(m,o,a,.334f*len,r.span(2,8),c,Leaf,k%3!=0);
    if(k%8==0)spray(m,o,r.span(.433f,.792f),r()*twopi);
   }
   // Trailing branches keep a moving silhouette against the opening.
   for(int j=0;j<14;j++){
    F x=s*(.868f+j*.238f),phase=r()*9;
    F y=2.716f,z=r.span(.901f,1.662f);
    F height=r.span(.544f,1.47f)+.78f*S(1.53f,3.23f,abs(x));
    auto line=[&](F u){
     V o=V(x,y-height*u,z);
     o+=V(.081f*sinf(7*u+phase)+.127f*u*u*sinf(phase+t*6),0,.173f*sinf(4*u+phase));
     o+=X*(s*.151f*breakage*u*u);
     return o;
    };
    V c=mix(green,blue,r())*r.span(.457f,.87f);
    m.pipe(22,5,Rootlet,[&](F u){return Pt{line(u),V(65,68,32),.018f*(1-.665f*u)};});
    for(int k=0;k<12;k++){
     F u=.14f+.072f*k;
     F a=k*2.4f+phase;
     V d=V(.191f*cosf(a),r.span(-.181f,-.092f),.129f*sinf(a))*r.span(.72f,1.45f);
     blade(m,line(u),d,.063f,a,c*r.span(.72f,1.16f));
    }
   }
   for(int i=0;i<12;i++){
    V p(s*r.span(.87f,3.26f),r.span(2.06f,2.54f),r.span(1.24f,2.43f));
    V a=V(s*r.b(),r.span(-.552f,-.231f),r.b()*.29f);
    blade(m,p,a,.231f,r.span(2,8),V(24,75,63),Leaf,i%2==0);
   }
   for(int i=0;i<11;i++){
    F k=i*.154f+.58f;
    V o=V(s*k,-2.35f,.47f+r()*1.12f);
    V a=V(r.b()*.41f,r.span(.151f,.748f),r.b()*.13f);
    blade(m,o,a,.126f,r.span(2,8),V(28,94,64));
   }
   // Silhouetted palms make the causeway legible once the slabs turn out.
   for(int j=0;j<4;j++){
    F x=s*(3.12f+.36f*j),z=-9.71f+1.818f*j;
    palm(m,V(x,-2.43f,z),r.span(3.14f,4.991f),r.span(-1.18f,1.79f),V(33,81,67),Tree);
   }
   for(int j=0;j<10;j++){
    V o(s*r.span(1.92f,3.19f),-2.437f,-1.76f-.42f*j);
    for(int k=0;k<6;k++){
     V d=V(r.b(),r.span(.173f,1.34f),r.b()*.58f);
     blade(m,o,d,.217f,r.span(.2f,9.41f),mix(green,blue,r())*.689f,Leaf,k%4==0);
    }
    if(j%4==1)frond(m,o,V(-s*.83f,1.04f,.1f),r()*7,V(103,142,65));
   }
  }
 }
 void rubble(Mesh&m)const{
  // A few small flakes escape the brow before the centre opens.
  RNG dust{5632};
  for(int i=0;i<64;i++){
   F a=twopi*dust(),x=-.656f+.49f*cosf(a);
   F y=.59f-.318f*sq(x+.513f)+.323f*sinf(a);
   F begin=dust.span(.322f,.445f);
   F dt=(t-begin)*5.01f;
   V vel(dust.span(-1.31f,.13f),dust.span(-.69f,.78f),dust.span(.75f,2.54f));
   F R=.009f+.047f*pow4(dust());
   V axis=dust.dir();
   if(dt<=0||dt>1)continue;
   V p=Shot(begin).motion(V(x,y,carving(x,y).z),-1)+vel*dt-Y*(4.72f*sq(dt));
   V b=turn(Y,axis,13*dt);
   R*=S(0,.056f,dt);
   m.egg(p,b*R*1.47f,axis*.8f*R,unit(cross(b,axis))*.714f*R,sandstone*.78f,Chips,3,4);
  }
  RNG r{3231};
  for(int i=0;i<206;i++){
   int s=(i%2)?-1:1;
   F y=r.span(-1.81f,2.27f);
   F begin=.368f+r.span(0,.25f)+.08f*S(1.63f,-1.46f,y);
   F dt=(t-begin)*4.31f;
   V vel=V(s*r.span(-.826f,.927f),r.span(.183f,1.62f),r.span(.25f,2.17f));
   F R=.013f+.106f*pow4(r());
   V axis=r.dir();F spin=r.span(4,13);
   if(dt<=0||dt>1.628f)continue;
   Shot start(begin);
   F x=crack(y);
   V p=start.motion(V(x,y,carving(x,y).z),s)+vel*dt-Y*(3.747f*sq(dt));
   if(p.y<-3.2f)continue;
   V a=turn(X,axis,spin*dt),b=turn(Y,axis,spin*dt);
   R*=S(0,.064f,dt);
   m.egg(p,a*R,b*(.764f*R),cross(a,b)*R*1.427f,sandstone*(.636f+.11f*s),Chips,3,5);
  }
 }
 void parts(Mesh&m)const{for(F s:{-1.f,1.f}){panel(m,s);roots(m,s);}}
};
V ink(V p,V n,V c,F shade,F occ,F rim,int type,F u,F v,F t){
 F grain=.52f*nois(11*u,14*v)+.33f*nois(33*u,34*v)+.15f*nois(83*u,85*v);
 F drag=nois(49*u+6*v,8*v+2*u);
 F brush=.093f*grain+.046f*drag;
 F a=sat(shade+brush);
 if(control)return c*(.213f+1.018f*shade)*(1-.44f*occ)+rim*V(65,47,18);
 F light=.185f+.21f*S(.142f,.21f,a)+.273f*S(.338f,.403f,a)+.216f*S(.562f,.61f,a)+.21f*S(.79f,.856f,a);
 V shadow=V(11,33,50);
 V tint=mix(V(.53f,.78f,1.18f),V(1.28f,1.087f,.782f),S(.008f,.952f,a));
 V painted=c*tint*(light+.104f*grain+.046f*drag)*(1-.41f*occ);
 painted+=shadow*(1-sat(a+.28f*occ));
 painted+=V(89,57,18)*(rim*(.81f+.26f*grain));
 return painted;
}
Image shoot(int w,int h,int frame){
 int aa=2,Wd=w*aa,H=h*aa;
 F t=frame/143.f;
 Shot shot(t);F part=shot.part;
 F lead=1-S(-.076f,.426f,t);
 V aim(-.085f+.21f*part-.085f*lead,.093f+.042f*part+.213f*lead,-.17f-5.96f*shot.travel);
 V eye(-.116f+.121f*part-.136f*lead,-.057f+.019f*part-.081f*lead,1);
 Camera cam(Wd,H,aim,eye,4.642f+.698f*part-.119f*shot.travel+.384f*lead,9.72f);
 Mesh m(218000);shot.parts(m);shot.landscape(m);shot.jungle(m);shot.rubble(m);
 Film pic(cam);pic.draw(m);
 V L=unit(V(-.628,.709,.64));
 int sw=max(768,int(1.42f*w));
 Film shadow(Camera(sw,sw,V(),L,8.8f));shadow.draw(m);
 Image img(Wd,H);
 for(int y=0;y<H;y++)for(int x=0;x<Wd;x++){
  int p=y*Wd+x;
  if(pic.idx[p]<0){
   V ray=unit(cam.right*((x-.5f*Wd)/cam.pp)+cam.up*((.5f*H-y)/cam.pp)-cam.v*cam.dist);
   F a=ray.x,b=ray.y;
   F f=sqrtf(sq(a+.039f)+sq(b-.181f+.052f*t));
   V c=mix(V(242,73,40),V(255,181,57),S(-.025f,.154f,b));
   c=mix(c,V(232,112,82),S(.13f,.288f,b));
   c=mix(c,V(56,112,123),S(.198f,.345f,b));
   F cloud=nois(a*10+.07f*t,b*56)+.52f*nois(a*22+.134f*t,b*105);
   c+=V(38,37,23)*(S(.041f,.19f,b)*S(.19f,.46f,cloud));
   c=mix(c,V(408,304,146),.61f*expf(-sq(f*7.48f))+.924f*S(.101f,.099f,f));
  img.rgb[p]=c;continue;
  }
  auto& tri=m.tris[pic.idx[p]];auto q=pic.frag(m,tri,x,y);
  V n=q.n;
  V toEye=unit(aim+cam.v*cam.dist-q.p);
  if(dot(toEye,n)<0)n=-n;
  F u=q.u,v=q.v;
  F sh=shadow.shadow(q.p,.049f,.021f);
  if(tri.mat==Stone)sh=.147f+.853f*sh;
  F ao=pic.ao(x,y,.34f,9);
  F rim=pow4(1-sat(dot(n,toEye)));
  F light=sat(.123f+.48f*sat(n.y*.67f+.43f)+.558f*dot(n,L))*(.263f+.737f*sh)*(1-.413f*ao);
  V c=q.c;
  if(tri.mat==Root||tri.mat==Rootlet){
   c*=.854f+.164f*pow4(sinf(18*v+4*sinf(12*u)))+.046f*nois(24*u,51*v);
   u*=3.6f;
  }
  if(tri.mat==Leaf||tri.mat==Flower){
   F mid=pulse(v,0,.061f);
   F vein=pow8(cosf(35*(u-.165f*abs(v))+.437f*sinf(13*v)));
   c=c*(.843f+.11f*vein+.11f*nois(17*u,8*v))+V(61,52,17)*(.736f*mid+.21f*vein);
   light+=.185f*sat(-dot(n,L))+.094f;
   if(tri.mat==Flower)light+=.394f;
  }
  if(tri.mat==Root||(tri.mat==Rootlet&&c.x>100))light+=.126f;
  if(tri.mat==Side){
   n=unit(n+.62f*V(-copysignf(1.f,q.p.x),0,0));
   light=mix(.31f,light,.51f);
   c*=.963f+.159f*nois(u*5,v*4);
  }
  c=ink(q.p,n,c,light,ao,rim,tri.mat,u,v,t);
  F z=q.p.z;
  if(tri.mat==Portal){
   c=q.c*(.442f+.148f*sat(n.y)+.156f*sat(n.x))+
      V(18,18,26)*S(-6.f,-22.f,z);
   if(q.c.x>242)c=q.c*(.638f+.53f*pulse(q.p.x,0,1.45f))+V(44,22,9);
  }
  if(tri.mat==Far)c=q.c+V(21,19,9)*pulse(q.p.x,0,7);
  if(tri.mat==Tree||tri.mat==Temple){
   F sunset=pulse(q.p.x,0,6.2f);
   F mist=S(-5,-27,z);
   c=mix(q.c*(.457f+.344f*sat(dot(n,L)))+V(1,11,20),V(187,82,56),.722f*mist);
   c+=V(42,19,4)*(sunset*mist+.231f*rim);
   if(tri.mat==Temple)c=c*.731f+V(16,8,5)*sat(n.y);
   else{
    F clouds=.7f*nois(q.p*3.22f)+.36f*nois(q.p*12.4f);
    c*=.806f+.316f*S(-.24f,.071f,clouds)+.18f*S(.24f,.311f,clouds);
    c+=V(36,19,5)*rim*sunset;
   }
  }
  if(tri.mat==Step||tri.mat==Sunlit){
   F ray=pulse(q.p.x,0,1.17f-.04f*z);
   F wdash=nois(q.p.x*1.23f,z*8+1.8f*t);
   c=mix(V(24,42,55),V(253,128,42),ray*(.77f+.311f*wdash)*S(-.72f,-15,z))*(.734f+.476f*sat(n.y));
   if(tri.mat==Step){
    F flash=S(.22f,.88f,n.y);
    c+=V(61,34,11)*(.25f+.58f*flash)*ray+V(36,18,6)*sat(n.x*n.x);
    c*=.978f+.196f*nois(q.p.x*7,z*4);
    F shaft=S(.691f,.967f,t)*pulse(q.p.x,0,.36f+.37f*sat((z+14.7f)*.073f));
    c+=V(183,122,36)*(shaft*flash*(.431f+.237f*wdash+.24f*S(-4,-14,z)));
    c+=V(42,22,6)*(.151f+.57f*flash)*sat(-q.p.z/14.f);
   }
   if(tri.mat==Sunlit)c+=V(88,41,5)*(S(.23,.619,wdash)*ray);
  }
  if(z<-7){
   auto flaming=cam.project(V(0,-.56f,-15.27f));
   F factor=S(.743f,.963f,t)*pulse(x,flaming.x,H*.061f)*pulse(y,flaming.y,H*.073f);
   c+=V(116,53,13)*factor;
  }
  img.rgb[p]=c;
 }
 Image out=img.down(aa);
 finish(out,.119f,.31f,2.78f,frame);
 return out;
}
}
