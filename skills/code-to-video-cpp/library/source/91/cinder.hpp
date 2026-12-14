#pragma once
#include "marsh.hpp"
// Pine cambium and shell are grown in two different helical coordinate
// systems. Each loosened scale keeps its shape and grain through release.
struct Cinder:Stage {
 enum{ GROVE=-1, INNER=1, OUTER, LIP, BOTTOM, STUB, DUST };
 struct Slab{
   int k;
   float base,len,a,angle,seed,tear,breaks,curl,turn;
   V velocity;
 };
 vector<Slab> slabs;
 static constexpr int columns=24;
 static constexpr float step=TAU/columns;
 float f,t;
 V sunlight=unit(V(.154f,.102f,-1));
 V honey=V(1.19f,.572f,.254f);
 V blue=V(.295f,.491f,.684f);
 vector<float> depth;
 Cinder(int x,int y):Stage(x,y){grow();}
 float gust(float y,float frame)const{
    float q=frame-21.84f*y;
    return ss(5,31,q)*ss(102,84,q);
 }
 float torsion(float y,float frame)const{
    float u=gust(y,frame);
    return .092f*sin(.91f*y-.071f*frame)+.349f*u*(.981f+.313f*sin(2.16f*y-.121f*frame))
       -.264f*ss(78,138,frame)+.116f*ss(122,139,frame);
 }
 V heart(float y,float frame)const{
    float bend=.128f*gust(y,frame)+.076f*sin(y*1.884f-.069f*frame);
    return V(-.141f+.174f*y+bend,y,.043f*cos(y*2.731f-.036f*frame));
 }
 static V radial(float a){return V(sin(a),0,cos(a));}
 float under(float a,float y)const{
    float n=fbm(a*2.17f,y*1.462f,3);
    float x=2*a+4.76f*y+.552f*sin(2*a+1.537f*y)+.138f*n+.182f*sin(2.479f*y-2*a);
    x+=.889f*expf(-sq((a+.452f)/.491f)-sq((y-.391f)/.298f))-.712f*expf(-sq((a-.714f)/.422f)-sq((y-1.571f)/.262f));
    return x;
 }
 float radius(float a,float y)const{
    return .772f-.016f*y+.031f*sin(4*a-.761f*y)+.016f*sin(7*a+.572f*y);
 }
 float fault(float a,float y)const{
    float offset=.059f*sin(y*1.481f+2*a)+.016f*sin(5.614f*y-a);
    return a-.144f*y+offset+.031f*fbm(a*4.13f,y*3.3f,4);
 }
 void grow(){
    for(int k=-columns/2;k<columns/2;k++){
      RNG g{unsigned(k+29)*8613u};
      float a=k*step;
      float y=-3.19f-.86f*g.r();
      while(y<4.31f){
        float l=g.span(.614f,1.716f);
        float center=y+.5f*l;
        float b=fault(a,center);
        float patch=clip(1.32f-abs(b-.21f)-.207f*sin(center*3));
        float luck=g.r();
        float scar=g.s();
        bool lifts=patch>.023f&&luck<(.691f+.258f*patch);
        if(abs(b-.249f)<.714f)lifts=true;
        float duration=g.span(9.1f,17.19f);
        float flex=g.span(.387f,.887f);
        float spin=g.span(-2.17f,2.17f);
        V velocity=V(g.span(1.369f,3.152f),g.span(-.18f,1.884f),g.span(.093f,.67f));
        float seed=g.r();
        float resistance=(1.267f+2.518f*abs(b-.381f)+4.073f*seed+.957f*center+.203f*scar)*(.831f+.191f*l);
        // Integrate the differential twist per unit length only while the
        // wind loads this strip. Old scars reduce its fracture threshold.
        float fatigue=0,unlock=1000;
        if(lifts)for(int j=0;j<143;j++){
          float theta=abs(torsion(y,j)-torsion(y+l,j));
          fatigue+=gust(center,j)*(.036f+.97f*theta/l);
          if(j>9+8*luck&&fatigue+.28f*theta>=resistance){unlock=j;break;}
        }
        slabs.push_back({k,y,l,a,b,seed,unlock,unlock+duration,flex,spin,velocity});
        y+=l;
      }
    }
 }
 void cambium(){
   grid(INNER,166,238,[&](float u,float v){
     float y=-2.812f+6.78f*v,a=(u-.5f)*TAU;
     float x=under(a,y);
     float g=.5f+.5f*cos(x);
     float ridge=.6f*sin(7*x+.611f*sin(a-y*3))+.37f*sin(17*x+3*a);
     float k=.035f*g+.014f*ridge+.015f*fbm(a*8+13*y,y*9,4)+.027f*sin(6*a+4*y);
     float r=radius(a,y)+(control?.019f:k);
     V p=heart(y,f)+radial(a+torsion(y,f))*r;
     return Vertex{p,V(g,ridge,k),V(a,y,x)};
   },true);
 }
 struct Flex{
   float frame,lift,age,a;
   V axis,pivot,center,drift;
   M spin;
 };
 M rotation(V n,float a)const{
    auto r=[&](V p){return p*cos(a)+cross(n,p)*sin(a)+n*(dot(n,p)*(1-cos(a)));};
    return {r(X),r(Y),r(Z)};
 }
 Flex bend(const Slab &s)const{
    float frame=min(f,s.breaks),lift=ss(s.tear,s.breaks,f),age=(f-frame)/24;
    float a=fault(s.a,s.base)+torsion(s.base,frame);
    V e=radial(a);
    V axis=cross(Y,e);
    V origin=heart(s.base,frame)+e*(radius(s.a,s.base)+.078f);
    V center=origin+Y*(s.len*.374f)+e*(s.len*.239f);
    V drift=(s.velocity+e*(1.719f+.577f*s.seed))*age+V(2.416f,-3.253f,-.791f)*age*age;
    M spin=rotation(axis,(1.93f+s.seed*1.886f)*age)*ry(s.turn*age)*rz((.619f+s.turn)*age);
    return {frame,lift,age,a,axis,origin,center,drift,spin};
 }
 Vertex scale(const Slab&s,const Flex&q,float u,float v,float face)const {
    float seed=s.seed;
    float a=s.a+(u-.5f)*step;
    float y=s.base+s.len*v;
    float k=sin(PI*u);
    float r=sin(PI*v);
    float grain=fbm(s.k+23*u,v*11+62*seed,3);
    float notch=abs(v-.5f)*2;
    float wave=.133f*sin(3*a+s.base*4.381f)*(.643f-u)+.037f*noise(9*u,seed*31+7*v);
    float cap=.004f+.029f*sq(2*u-1)+.021f*noise(u*11,37*seed+floorf(v+.5f));
    // Thin lips and ragged overlaps keep the fracture off an even grid.
    y+=wave*powf(notch,2.43f)+cap*(1-2*v)+.004f*grain;
    float half=.471f+.021f*grain-.064f*p8(notch)+.059f*noise(seed*28,v*3+u*.37f);
    float theta=fault(s.a+(u-.5f)*2*step*half,y);
    theta+=.0041f*sin((s.k+u)*23.7f-v*14)+.006f*grain;
    float ridge=powf(max(0.f,k),.41f)*powf(max(0.f,r),.218f);
    float fissure=abs(u-.218f-.198f*seed-.036f*sin(8*v+9*seed));
    float cut=.057f*bell(.052f,fissure)*ss(.13f,.37f,v)*ss(.92f,.71f,v);
    float bulge=.034f*grain+.043f*noise(u*8+seed,v*2+seed*61);
    float relief=.071f+ridge*(.086f+.091f*seed+bulge)-cut;
    float shell=control?.118f:mix(.061f,relief,face);
    V normal=radial(theta+torsion(y,q.frame));
    V p=heart(y,q.frame)+normal*(radius(theta,y)+shell);
    if(q.lift>.00001f){
      float a=q.lift*(s.curl*(.531f+.62f*v)+.141f*sq(u-.31f));
      p=q.pivot+rotation(q.axis,a)*(p-q.pivot)+normal*(.093f*q.lift*sq(v));
      if(q.age>0)p=q.center+q.spin*(p-q.center)+q.drift;
    }
    return Vertex{p,V(seed,ridge,grain),V(u,v,s.len)};
 }
 // In cylindrical material coordinates, gather the area of attached
 // scales above each point. Two footprint widths separate dark joints
 // from the wider loss of skylight along a thick plate.
 static constexpr int R=192;
 Frame voids=Frame(R,R);
 void gather(int base){
   if(control)return;
   for(int i=base;i<(int)verts.size();i++){
     V p=verts[i].p;
     V d=p-heart(p.y,f);
     float a=atan2f(d.x,d.z)-torsion(p.y,f);
     float r=sqrtf(sq(d.x)+sq(d.z))-radius(a,p.y);
     float s=ss(.388f,.051f,r);
     int x=int((a+PI)*(R/TAU)),y=int((p.y+2.43f)*(R/6.16f));
     if(x<=0||x>=R-2||y<=0||y>=R-2||s<=0)continue;
     voids(x,y)=vmax(voids(x,y),V(s,s,0));
   }
 }
 void occlude(){
   if(control)return;
   voids.blur(1,2);
   Frame broad=voids;
   broad.blur(3,2);
   for(int i=0;i<R*R;i++)voids.px[i].y=broad.px[i].y;
 }
 void flake(const Slab&s){
   auto q=bend(s);
   if(q.age>1.57f)return;
   float y=s.base+s.len*.5f;
   float limit=3.67f;
   if(q.age<=0&&(abs(y-.57f)>limit||abs(s.angle)>2.768f))return;
   int nx=14,ny=max(21,int(29*s.len));
   int base=verts.size();
   grid(OUTER,nx,ny,[&](float u,float v){return scale(s,q,u,v,1);});
   gather(base);
   if(control)return;
   grid(BOTTOM,nx,ny,[&](float u,float v){return scale(s,q,u,v,0);});
   for(float side:{0.f,1.f}){
      grid(LIP,1,ny,[&](float u,float v){Vertex a=scale(s,q,side,v,u);a.uv=V(u,v,s.seed);return a;});
      grid(LIP,nx,1,[&](float u,float v){Vertex a=scale(s,q,u,side,v);a.uv=V(v,u,s.seed);return a;});
   }
 }
 void sparks(const Slab&s){
   if(f<s.tear||f>s.breaks+37)return;
   RNG g{unsigned(181927*s.seed)+287};
   for(int i=0;i<16;i++){
     float born=mix(s.tear+2,s.breaks+1.3f,g.r());
     float a=(f-born)/24;
     float loc=g.span(.37f,.998f),edge=g.r()<.5f?0:1;
     float r=.002f+.026f*sq(g.r());
     float b=fault(s.a+(edge-.5f)*step,s.base+s.len*loc)+torsion(s.base+s.len*loc,born);
     float y=s.base+s.len*loc;
     V p=heart(y,born)+radial(b)*(.947f+.108f*ss(s.tear,s.breaks,born));
     V speed=radial(b)*g.span(1.3f,3.17f)+V(g.span(.3f,3.02f),g.span(-1,1.92f),g.span(-.57f,1.117f));
     p+=speed*a+V(1.86f,-2.43f,.011f)*sq(a)+V(.181f*sin(a*12),.237f*sin(a*7.27f+2*loc),0)*a;
     M twist=rx(a*g.span(3,23)+i*TAU*.713f)*ry(a*7+3*loc)*rz(i);
     V col=mix(rgb(0x32222c),rgb(0xc2a797),g.r());
     if(a<0||a>1.372f)continue;
     ell(DUST,p,V(r*.752f,r*2.17f,r*.338f),col,twist,6,.36f);
   }
 }
 void branch(V start,V d,float r,int level,unsigned seed,bool distant){
   RNG g{seed};
   V c=start+.5f*d+V(.063f*g.s(),-.073f,.094f*g.s());
   V end=start+d;
   auto pt=[&](float t){return bez(start,c,end,t);};
   int count=level<2?5:6;
   V col=rgb(0x301c25);
   if(distant||level<2){
     tube(distant?GROVE:STUB,count,6,pt,col,r,r*.424f);
   }else{
     loft(STUB,17,13,[&](float u){
       float width=r*(1-.598f*u+.139f*sin(7*u)+.064f*noise(41*u,seed%511));
       return Vertex{pt(u),col,V(width)};
     });
   }
   if(level==0)return;
   for(int i=0;i<(level>1?4:2);i++){
      float u=g.span(.31f,.97f);
      if(i==0)u=1;
      V e=d*g.span(.191f,.591f)+V(.091f*g.s(),g.span(-.13f,.18f),g.s()*.018f);
      if(i)e.y*=g.span(-1.81f,1.941f);
      branch(pt(u),e,r*(i?.271f:.546f),level-1,g.state,distant);
   }
 }
 void backdrop(){
    RNG g{718847};
    for(int j=0;j<47;j++){
      float z=g.span(-16.183f,-2.358f);
      float x=g.span(-.552f,.627f)*(5-z),r=g.span(.091f,.572f);
      float drift=g.s()*.182f;
      V root=V(x,-4,z);
      auto center=[&](float y){
        return root+V(drift*y+.147f*sin(.818f*y+x)+.003f*y*gust(y-4,f),y,.51f*sin(.77f*y+x));
      };
      loft(GROVE,16,9,[&](float t){
        return Vertex{center(t*11),rgb(0x2e2231),V(r*(1-.734f*t))};
      });
      for(int k=0;k<6;k++){
        float y=g.span(.31f,9.9f);
        V d=V(g.s()*1.72f,g.span(-.08f,.94f),g.s()*.531f);
        branch(center(y),d,r*.274f,1,g.state,true);
      }
    }
 }
 V sky(float x,float y)const{
    V d=unit(ray(x,y));
    float fog=fbm(d.x*6.7f-f*.0017f,d.y*13,4);
    float glow=clip(dot(sunlight,d));
    float fwd=p16(glow);
    float fade=ss(-.17f,.367f,d.y+.071f*fog);
    V col=mix(rgb(0x633f50),rgb(0xff9750),.38f+.566f*fwd);
    col=mix(col,rgb(0x59415b),fade*.754f);
    col+=V(1.161f,.449f,.237f)*p128(glow);
    col+=V(2.93f,2.66f,1.96f)*ss(.99921f,.9996f,glow);
    return col*(1+.146f*fog);
 }
 V shader(Hit hit,int x,int y,float z,V bg)const{
    auto [p,n,v,c,uv,m]=hit;
    if(m==GROVE){
      float far=ss(6.21f,18.75f,z);
      return mix(c*(.718f+.13f*n.y),bg,.124f+.739f*far);
    }
    float sh=control?1.f:shade(p,n);
    float aoTerm=control?1.f:ao(x,y,n,1/samples[x+rw*y].w);
    float warm=clip(dot(lamp,n));
    float edge=1-clip(dot(n,v));
    float metallic=p16(clip(dot(n,unit(v+lamp))));
    float cool=clip(dot(n,unit(V(-.67f,.813f,.34f))));
    V rim=honey*(sh*(.931f*warm+.415f*metallic+.497f*p4(edge)));
    V fill=V(.314f,.259f,.327f)+blue*(.283f+.864f*cool);
    V col;
    if(m==INNER){
      float a=uv.x,b=uv.y,phase=uv.z;
      float fibre=fbm(a*4.44f+b*2.741f,phase*8.711f,4);
      float crosscut=fbm(a*17+b*1.76f,b*31,3);
      float striae=phase*22+1.24f*fibre+1.1f*sin(3*a+9*b);
      float dark=ss(.123f,.807f,c.x+.113f*fibre-.062f*crosscut);
      V flesh=mix(rgb(0x5e2023),rgb(0xf17c2d),dark);
      flesh=mix(flesh,rgb(0xffdb89),.712f*ss(.779f,.988f,c.x+.123f*fibre));
      float line=ss(-.94f,-.089f,sin(striae));
      float etch=.739f+.243f*fibre+.341f*line+.131f*c.y+.08f*crosscut;
      float crack=ss(.011f,.034f,abs(frac(phase*.914f+.042f*fibre+.068f*sin(a*6+b*4))-.5f));
      float round=clip(dot(v,radial(a+torsion(b,f))));
      float knot=sqrtf(sq((a-.576f-.293f*sin(b*2.63f))/.226f)+sq((b-1.271f)/.131f));
      knot+=.053f*crosscut;
      float annuli=.5f+.5f*sin(27*knot+.16f*fibre);
      V knotWood=mix(rgb(0x321424),rgb(0xdd7041),(.548f+.39f*annuli)*ss(.13f,.81f,knot));
      flesh=mix(flesh,knotWood,ss(1.58f,.75f,knot));
      col=flesh*etch*(V(.644f,.491f,.338f)+.333f*fill+rim*.569f);
      col+=honey*(.023f+.173f*dark+.13f*line*dark+metallic*sh*.369f);
      col*=(.213f+.787f*aoTerm)*(.199f+.823f*round)*(.329f+.671f*crack);
      col+=honey*sh*.36f*edge;
      if(!control){
        V cover=voids.sample((a+PI)*(R/TAU)-.5f,(b+2.43f)*(R/6.16f)-.5f);
        col*=vecexp(-V(1.03f,1.171f,1.152f)*(2.573f*cover.x+2.694f*cover.y));
      }
    }else if(m==OUTER||m==BOTTOM){
      float u=uv.x,b=uv.y,seed=c.x;
      float grain=fbm(u*11+seed*38,b*uv.z*6.69f,4);
      float soot=fbm(u*35+seed*82,b*34*uv.z,4);
      float nicks=abs(frac(u*3.32f+seed+.061f*grain)-.5f);
      float polish=ss(.052f,.192f,nicks);
      float flake=ss(.462f,.98f,soot*.64f+.46f*grain+seed*.219f);
      V charred=mix(rgb(0x131224),rgb(0x5d4c4b),clip(.307f+c.y*.44f+.51f*grain));
      float ridge=min({u,1-u,b*2.81f,(1-b)*2.81f});
      auto patina=cell(u*3.67f+seed*92+.141f*grain,b*uv.z*6.61f+.114f*soot);
      float join=ss(.024f,.128f,patina.edge+.019f*grain);
      float ash=ss(.083f,.006f,ridge+.021f*soot)*ss(-.66f,.413f,grain+.244f*soot);
      charred=mix(charred,rgb(0xc8bdaf),flake*.678f);
      charred*=.363f+.679f*join;
      if(!control)charred=mix(charred,rgb(0xfff3df),ash*.865f);
      if(m==BOTTOM)charred=mix(rgb(0x422127),rgb(0xaa4a21),.52f+.411f*grain);
      float shine=p16(clip(dot(n,unit(v+unit(V(-.811f,.94f,.293f))))));
      col=charred*(fill+rim*2.42f)*(.58f+.442f*polish);
      col+=blue*powf(cool,4)*(.102f+.046f*grain)+honey*sh*(.74f*metallic+.092f*warm);
      col+=V(.236f,.308f,.367f)*shine*(.367f+.217f*soot);
      col*=aoTerm;
    }else if(m==LIP){
      float burn=ss(.389f,.86f,uv.x+.154f*c.z);
      col=mix(rgb(0x441622),rgb(0xead3b4),burn)*(fill+1.141f*rim);
      col+=honey*.469f*p4(1-uv.x);col*=aoTerm;
    }else if(m==DUST){
      col=c*(fill+rim*1.438f)+honey*(edge*.372f);
    }else{
      float phase=atan2f(uv.x,uv.y);
      float grit=fbm(phase*4.16f,uv.z*7.71f,3);
      float grain=ss(-.817f,.032f,sin(phase*13.78f+grit*3+uv.z*6));
      col=c*(fill+rim*1.36f)*(.747f+.482f*grit+.569f*grain)*aoTerm;
      col+=blue*(.061f*grain+.048f*grit)*cool*cool;
    }
    return col;
 }
 void draw(int frame)override{
    f=frame;t=f/143;
    V at=V(.449f,.084f+1.42f*t,0);
    V eye=V(.123f+1.106f*t,at.y-.281f,5.833f-.61f*t);
    view(eye,at,4.731f-.246f*ss(0,88,f)+.064f*ss(110,141,f),at+Z*.789f,26,-.088f+.162f*t);
    sun(V(.83f,.663f,-.67f),at,5.91f);
    softness=.013f;
    aoStrength=1.47f;
    Frame im(w,h);
    for(int j=0;j<h;j++)for(int i=0;i<w;i++)im(i,j)=sky(i,j);
    clear();backdrop();raster<false>();
    auto paint=[&](Hit h,int x,int y,float z,V bg){return shader(h,x,y,z,bg);};
    resolve(im,paint);
    im.blur(max(1,w/331),2);
    clear();cambium();
    V stub=heart(.614f,f)+radial(-1.74f+torsion(.614f,f))*.761f;
    branch(stub,V(-.664f,.419f,-.22f),.164f,3,3882,false);
    V arm=heart(2.113f,f)+radial(2.031f+torsion(2.113f,f))*.74f;
    branch(arm,V(.827f,.294f,-.38f),.138f,3,1724,false);
    std::fill(voids.px.begin(),voids.px.end(),V());
    for(const auto&s:slabs){flake(s);sparks(s);}
    occlude();
    raster<true>();raster<false>();
    resolve(im,paint,&depth);
    
    focusBlur(im,depth,.68f,.713f);
    finish(im,.138f,.726f,.023f,.693f,1.113f);im.write();
 }
};

