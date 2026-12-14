namespace cabinet {
constexpr float F=1.684f,R=F*1.41421356f,hole=.952f;
const V hinge{0,F*.5f,-R};
M lid;
optical::Tree quills;
const V gold=rgb(0xd6a455),silver=rgb(0xaeb8c9),black=rgb(0x27162a),indigo=rgb(0x152d47),velvet=rgb(0x982343);
V lift(V p){return hinge+lid*(p-hinge);}
V sky(V r){
 float glow=pow8(sat(dot(r,norm(V{-.62f,.44f,.82f}))));
 V s=mix(rgb(0x30233c),rgb(0x8baeb6),sat(r.y*.67f+.5f));
 float strip=pulse(-.45f,-.411f,-.242f,-.217f,r.x)*::s(.08,.22,r.y);
 float blind=pulse(-.58f,-.56f,-.498f,-.468f,r.x)*::s(.08,.22,r.y);
 return s+V{1,.761f,.493f}*(glow*231+141*strip+138*blind);
}
// Solve x^2+z^2=4fy in mirror coordinates and reject the absent annulus or hole.
float intersect(V p,V r,int side,V& n){
 if(side==TOP){
   p=hinge+lid.inv(p-hinge);r=lid.inv(r);
   p.y=F-p.y;r.y=-r.y;
 }
 float a=sq(r.x)+sq(r.z),b=dot(p,r)-p.y*r.y-2*F*r.y,c=sq(p.x)+sq(p.z)-4*F*p.y;
 float det=sq(b)-a*c;
 if(det<0)return 1e6;
 float s0=sqrtf(max(0.f,det));
 float t=1e6;
 // Near the focus the reflected ray is almost vertical. Keep the small root stable.
 float q0=-b-copysignf(s0,b);
 for(float v:{q0/(a+1e-18f),c/(q0+1e-18f)}){
   if(v<.0009f||v>=t)continue;
   V q=p+r*v;
   float rad=sq(q.x)+sq(q.z);
   if(rad>R*R||(side==TOP&&rad<sq(hole)))continue;
   t=v;n=norm(V{-q.x,2*F,-q.z});
   if(side==TOP)n=lid*V{n.x,-n.y,n.z};
 }
 return t;
}
V trace(Stage& d,int m,V p,V n,V r,V* imageDepth=nullptr){
 V u=hinge+lid.inv(p-hinge);
 V inner=m==TOP?lid*norm(V{-u.x,-2*F,-u.z}):norm(V{-p.x,2*F,-p.z});
 if(dot(inner,r)>0){
    float rad=m==TOP?sqrtf(sq(u.x)+sq(u.z)):sqrtf(sq(p.x)+sq(p.z));
    V refl=reflect(r,inner);
    float lathe=cosf(rad*209)*.043f+.02f*cosf(rad*442)+.032f*noise(p*87);
    float inlay=pulse(hole+.032f,hole+.043f,hole+.074f,hole+.082f,rad);
    float stripe=.28f*bell((refl.y-.17f+.237f*refl.x)*8)+.31f*bell((refl.y-.44f+.233f*refl.x)*52);
    V c=sky(refl)*(.73f+lathe)+silver*(.193f+.162f*sat(inner.y)+stripe) + V{1,.817f,.563f}*(124*inlay);
    return c;
 }
 float attenuation=1;
 float dull=s(84,104,d.frame);
 V base=sky(reflect(r,inner))*.674f+silver*.188f;
 float polish=1-.37f*dull;
 for(int k=0;k<5;k++){
   if(control&&m==TOP)return rgb(0x363343)*(.65f+.413f*sat(inner.y));
   r=reflect(r,inner);
   V n1{},n2{};
   float b=intersect(p,r,BOTTOM,n1),a=intersect(p,r,TOP,n2),dist=min(a,b);
   auto hit=quills.ray(p,r,dist);
   if(hit.i>=0){
      V q=p+r*hit.t;
      // Paraxial conjugate for the finite-aperture focus cue. Preserve the actual
      // aberrated/doubly reflected colour and use the conjugate only for overlap.
      if(imageDepth&&k==1&&q.y>.081f)*imageDepth={-q.x,F+q.y,-q.z};
      V c=quills.bounce(d,p,r,hit)*(1.071f*attenuation);
      if(q.y<.081f)c=c*(1-.71f*bell((q.x-.05f)*3.41f)*bell((q.z+.083f)*5.38f));
      float rough=dull*(.81f+.147f*(1-sat(-dot(r,Y))));
      return mix(c,base,rough);
   }
   attenuation*=.928f;
   if(dist>1e5)return mix(base,sky(r)*(.721f*attenuation),polish);
   p+=r*dist;
   m=b<a?BOTTOM:TOP;inner=b<a?n1:n2;
 }
 return rgb(0x21182d);
}
V focusCrossing(Stage& d,V p,V eye,V velvetLit){
 if(control||d.frame>67||p.y<1.24f||p.y>2.61f||abs(p.x)>.63f)return velvetLit;
 V n{},focus{0,-100,0};
 float t=intersect(p,-eye,BOTTOM,n);
 if(t>1e4f)return velvetLit;
 V c=trace(d,BOTTOM,p-eye*t,n,-eye,&focus);
 if(focus.y<0)return velvetLit;
 float depth=dot(eye,focus-p);
 return mix(velvetLit,c,s(-.017f,.029f,depth))+V{44,29,15}*bell(depth/.023f);
}
void animal(Stage& d,float f){
  float phase=f*pi/8,open=s(82,121,f);
  float bounce=abs(sinf(phase));
  M B=ry(.486f+.152f*sin(f*.127f)-1.098f*open)*rz(.048f*sinf(phase));
  V p{.071f*sinf(f*.113f),.208f+.027f*bounce,.035f*cosf(f*.104f)};
  auto P=[&](float x,float y,float z){return p+B*V{x,y,z};};
  d.grid(MATTE,72,8,[&](float u,float v){
    V q{.691f*cosf(tau*u)*v,.076f,.691f*sinf(tau*u)*v};
    return Vertex{q,indigo,q,Y};},true);
  d.bar(WOOD,Y*.002f,Y*.076f,.691f,black,68);
  d.ring(METAL,Y*.077f,rx(pi/2),.689f,.007f,gold,64,6);
  d.ring(METAL,Y*.077f,rx(pi/2),.629f,.003f,gold,64,6);
  for(int k=0;k<34;k++){
     V v{cosf(k*tau/34+.081f*f),0,sinf(k*tau/34+.081f*f)};
     d.bar(METAL,v*.639f+Y*.078f,v*.675f+Y*.078f,.0027f,gold,4);
  }
  for(int k=0;k<9;k++){
    float a=k*tau/9+.081f*f;
    V n{cosf(a),0,sinf(a)},edge{-sinf(a),0,cosf(a)};
    V cen=n*.548f+Y*.077f;
    for(int j:{-1,1}){
      V from=cen+edge*.022f*j;
      V tip=cen+n*.032f+edge*.073f*j;
      d.stroke(WOOD,from,tip-n*.033f,tip+n*.044f,tip,gold*.639f,.0051f,.0023f,7);
    }
    d.box(METAL,cen,{.014f,.002f,.014f},gold,ry(.785f-a));
  }
  int bottom=d.verts.size();
  V wood=rgb(0xc37a39),honey=rgb(0xffcf81),umber=rgb(0x622e21),jet=rgb(0x1f1321);
  d.ell(WOOD,p,{.264f,.157f,.158f},wood,B,24);
  d.ell(WOOD,P(-.041f,.053f,0),{.244f,.162f,.177f},umber,B,18);
  // Cut alternating ridges with the grain. A bright fillet runs along each quill.
  for(int j=-7;j<8;j++)for(int i=0;i<15;i++){
    float y=j*.167f,a=.041f*(j&1)+.143f*i-.389f;
    V q{-.249f*sinf(a)*cosf(y),.161f*cosf(a)*cosf(y),.173f*sinf(y)};
    V n=norm(q+Y*.074f);
    V tip=q+n*(.061f+.046f*rnd(i+j*73)) + V{-.063f,.026f,.014f*bipolar(i+j)};
    V col=mix(wood,umber,rnd(i+214*j));
    d.solid(WOOD,p+B*(q-n*.045f),p+B*tip,.031f,col,.002f,5);
    if(i%2==0)d.bar(WOOD,p+B*(tip-n*.017f),p+B*tip,.0041f,honey,4,.001f);
  }
  V h=P(.169f,-.019f,.004f);
  M H=B*ry(.067f-.238f*open+.133f*sinf(f*.11f))*rz(.044f*cosf(phase)+.093f*open);
  auto L=[&](float x,float y,float z){return h+H*V{x,y,z};};
  d.globe(WOOD,25,16,[&](V q,float u,float v){
    V uv{q.x*.156f,.14f*q.y*(1-.36f*q.x),.133f*q.z*(1-.24f*q.x)};
    return Vertex{h+H*uv,honey,uv};});
  d.lens(WOOD,L(.028f,-.047f,0),L(.221f,-.053f,0),.071f,.086f,honey,H.z,.579f,14,-.92f);
  d.ell(EYE,L(.211f,-.04f,0),{.041f,.04f,.047f},jet,H,17);
  for(int j:{-1,1}){
    V ear=L(-.038f,.099f,j*.117f);
    d.ell(WOOD,ear,{.061f,.071f,.047f},wood,H,16);
    d.ell(WOOD,ear+H.z*(j*.027f),{.04f,.045f,.026f},umber,H,13);
    for(int k=-1;k<=1;k++)d.stroke(WOOD,L(.136f,-.028f*k-.053f,j*.066f),L(.179f,-.019f*k-.046f,j*.119f),L(.186f,-.034f*k-.056f,j*.16f),L(.196f,-.035f*k-.061f,j*.18f),umber,.0031f,.00051f,7);
    V eye=L(.062f,.028f,j*.106f);
    d.ell(EYE,eye,{.033f,.039f,.033f},jet,H,18);
    d.ell(BRIGHT,eye+H*V{.008f,.014f,j*.029f},gray(.009f),{303,241,173},H,9);
    for(int k:{-1,1}){
      float t=phase+(k==j?pi:0);
      V toe=P(k*.15f+.082f*sin(t),0,j*.091f);
      toe.y=.064f+.053f*max(0.f,cosf(t));
      d.bar(WOOD,P(k*.151f,-.047f,j*.074f),toe,.028f,wood,8);
      d.ell(WOOD,toe,{.058f,.028f,.037f},honey,B,14);
    }
  }
  d.ell(WOOD,P(-.276f,-.051f,0),{.04f,.048f,.062f},wood,B,13);
  for(int k=bottom;k<int(d.verts.size());k++)d.verts[k].p=d.verts[k].p*.779f+V{.013f,.047f,-.141f};
}
void apparatus(Stage& d,float f){
  for(int m:{BOTTOM,TOP}){
   d.grid(m,160,52,[&](float u,float v){
    float r=mix(m==TOP?hole:.000001f,R,v);
    V p{cosf(u*tau)*r,r*r/(4*F),sinf(u*tau)*r};
    if(m==TOP){p.y=F-p.y;p=lift(p);}
    return Vertex{p,silver,p};},true);
   M O=m==TOP?lid:M{};
   V ring=m==TOP?lift(Y*(F*.5f)):Y*(F*.5f);
   d.ring(METAL,ring+O.y*(m==TOP?.021f:-.022f),O*rx(pi/2),R,.022f,gold,138);
  }
  V top=lift(Y*(F-hole*hole/(4*F)));
  d.ring(METAL,top,lid*rx(pi/2),hole,.013f,gold,114);
  for(float r:{hole+.141f,hole+.233f,hole+.759f,R-.116f}){
    d.ring(METAL,lift(Y*(F-r*r/(4*F)+.006f)),lid*rx(pi/2),r,.006f,gold,114,6);
  }
  for(int i=0;i<96;i++){
    float a=tau*i/96,r=hole+.221f;
    auto at=[&](float r){return lift(V{cosf(a)*r,F-r*r/(4*F)+.011f,sinf(a)*r});};
    d.bar(METAL,at(r-(i%4?.036f:.071f)),at(r),.0041f,gold,4);
  }
  for(int j:{-1,1}){
    d.solid(METAL,hinge+X*(j*.421f),hinge+X*(j*.941f),.091f,gold);
    V a=lift(V{j*1.646f,F-.414f,.273f});
    d.ring(METAL,a,lid*rz(-.508f*j),.173f,.031f,gold,30);
    d.ell(METAL,a,{.136f,.069f,.126f},gold,lid*rz(-.508f*j));
  }
  d.solid(WOOD,{0,-.431f,0},{0,-.021f,0},1.772f,rgb(0x5a2a24),1.57f,76);
  for(int i=0;i<4;i++)d.ring(METAL,Y*(-.067f-.096f*i),rx(pi/2),1.62f+.044f*i,.018f,gold,72);
  d.box(VELVET,{0,-.482f,0},{10,.053f,9},indigo,{},4,4);
  for(int i=0;i<10;i++){
    float a=tau*i/10;
    V p{cosf(a)*4,-.401f,sinf(a)*3.961f};
    if(p.z>1.8f)continue;
    d.solid(METAL,p,p+Y*.361f,.311f,gold,.155f,10);
    d.bar(METAL,p,p+Y*3.131f,.086f,gold);
    d.ell(BRIGHT,p+Y*3.22f,gray(.194f),{377,226,111});
  }
}
void curl(Stage& d,V a,V b,V c,V e,float radius){
 d.loft(VELVET,19,12,[&](float u){
   float m=radius*(1-.217f*u+.063f*bell((u-.516f)*11))*sqrtf(max(.0001f,1-sq(sat((u-.897f)/.103f))));
   return Vertex{bez(a,b,c,e,u),velvet,{m,m*.971f,0}};},Z);
 d.ell(VELVET,bez(a,b,c,e,.916f),gray(radius*.781f),velvet,{},13);
}
void cuff(Stage& d,V p,V out){
 M B=orient(out);
 d.loft(VELVET,11,23,[&](float u){
    float r=.166f+.119f*u;
    return Vertex{p+out*u,rgb(0x64152f),{r,r*1.081f,0}};},B.y);
 for(int k=0;k<2;k++){
    d.ring(METAL,p+B.z*(.061f+.043f*k),B,.183f,.014f,gold,23);
 }
}
void magician(Stage& d,float f){
 // A thrust along the wand axis. Near and far portions trade depth against
 // the conjugate surface while the whole ivory ferrule clears the animal.
 float in=s(7,36,f),out=s(49,66,f);
 float reach=in*(1-out),ease=pulse(2,18,54,63,f),behind=pulse(9,18,25,36,f);
 V dir=norm(V{1,-.162f-.213f*ease+.129f*behind,-.351f-.241f*ease-.048f*behind});
 V side=norm(cross(dir,Y)),up=cross(side,dir);
 V pt=V{-.446f,2.202f,.427f}+dir*(1.293f*(1-reach))+V{1.83f,.096f,.119f}*out+Y*(.237f*(1-ease))-V{0,.131f,.168f}*behind;
 auto P=[&](float x,float y=0.f,float z=0.f){return pt+dir*x+up*y+side*z;};
 V ivory{326,282,196};
 d.solid(METAL,P(.151f),P(1.863f),.019f,gold,.033f,22);
 d.solid(GLAZE,P(.012f),P(.261f),.037f,ivory,.033f,21);
 d.ell(GLAZE,P(.012f),gray(.037f),ivory,{},17);
 d.solid(WOOD,P(.222f),P(.311f),.034f,black,.031f,18);
 for(float x:{.191f,.221f,.292f,.317f,.781f,.802f,1.127f,1.193f,1.247f,1.693f,1.817f}){
   float r=x<.331f?.035f:x<1.11f?.026f:.043f;
   d.ring(METAL,P(x),orient(dir),r,.006f,gold,21,6);
 }
 d.solid(WOOD,P(1.137f),P(1.827f),.042f,indigo,.047f,22);
 d.ell(METAL,P(1.852f),gray(.072f),gold,{},17);
 M B{dir,up,side};
 V pl=P(1.451f,.133f,-.042f);
 d.ell(VELVET,pl,{.238f,.104f,.177f},velvet,B,25);
 V wrist=P(1.741f,.196f,-.047f);
 d.ell(VELVET,(pl+wrist)*.5f,{.228f,.121f,.165f},velvet,B*rz(.238f),21);
 cuff(d,wrist,{1.861f,.79f,-.139f});
 for(int k=0;k<4;k++){
    float x=1.282f+k*.103f;
    curl(d,P(x,.16f,.015f),P(x-.023f,.164f,.216f),P(x-.027f,-.094f,.168f),P(x,-.087f,.021f),.063f-.003f*k);
 }
 curl(d,P(1.584f,.129f,-.028f),P(1.513f,.219f,.206f),P(1.304f,.118f,.211f),P(1.236f,.072f,.127f),.084f);
}
void velvetHand(Stage& d,float f,int j){
 float enter=s(62,78,f),grasp=pulse(68,78,111,124,f),depart=s(111,129,f);
 V ring=lift(V{j*1.646f,F-.414f,.273f});
 M C=lid*rz(-.508f*j);
 V base=ring+V{j*1.987f,.376f,.211f}*(1-enter)+V{j*1.67f,.658f,.249f}*depart;
 auto P=[&](float x,float y,float z){return base+C*V{j*x,y,z};};
 V wrist=P(.461f,.382f,-.041f);
 d.ell(VELVET,P(.22f,.281f,-.034f),{.284f,.137f,.189f},velvet,C*rz(.342f*j),23);
 d.ell(VELVET,P(.361f,.329f,-.034f),{.196f,.142f,.171f},velvet,C*rz(.479f*j),18);
 cuff(d,wrist,norm(V{j*1.861f,.693f,-.137f})*2.13f);
 for(int k=0;k<4;k++){
   float x=-.067f+k*.098f;
   float h=.184f-.033f*k;
   V a=P(x+.072f,.282f,-.032f);
   V b=P(x-.016f,.276f,-.183f);
   V c=P(x-.054f,.091f-.037f*k,-.133f);
   V e=P(x-.023f-.115f*(1-grasp),h-.082f,-.091f+.155f*grasp);
   curl(d,a,b,c,e,.061f-.002f*k);
 }
 curl(d,P(.281f,.253f,.029f),P(.182f,.294f,.185f),P(.023f,.229f,.143f),P(-.058f,.211f+.057f*(1-grasp),.079f),.084f);
}
void exhibit(Stage& d){
 float f=d.frame,open=.109f*s(79,97,f)+.891f*s(94,119,f),wide=.112f*s(2,19,f)-.094f*s(21,35,f)+.982f*s(52,87,f),in=s(111,143,f);
 lid=rx(-1.793f*open);
 V aim{0,F+.204f-.887f*wide-.741f*in,.014f};
 V eye=aim+V{-.473f+.971f*wide,3.693f+.941f*wide-1.31f*in,4.924f+.746f*wide-1.642f*in};
 d.view(eye,aim,2.079f+3.835f*wide-4.388f*in,aim,16);
 d.sun({-.39f,.72f,.84f},{0,1,0},6.122f);
 d.edge={.58f,.33f,.132f};d.sky=rgb(0x9fc1df);d.ground=rgb(0xcc6546);d.ambient=.36f;d.fill=.176f;d.keep=2.571f-.971f*open;d.key={1.16f,1.036f,.91f};
 d.zenith=rgb(0x231d36);d.horizon=rgb(0x62405a);d.vignette=.49f;d.grain=1.9f;d.bloom=.11f;
 animal(d,f);quills.make(d,0,d.faces.size());
 apparatus(d,f);
 if(f<67)magician(d,f);
 if(f>60)for(int j:{-1,1})velvetHand(d,f,j);
}
}
