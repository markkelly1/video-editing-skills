#pragma once
#include "marsh.hpp"
// A travelling shadow in an understory. One optical depth per botanic layer,
// evaluated at each point as a product along the ray towards the sun.
struct Well:Stage {
 enum { DECK=1, ROOT, MOSS, STEM, CAP, FRILL, LEAF=10, SIP=-21, THREAD=-22, BEAD=-23, DRIP=-24, ROCK=-25 };
 struct Petal{
  V p,d,side;
  float len,width,tilt,roll,bowl;
  V c,k;
 };
 struct Filter{V t;float z;};
 static constexpr int N=592;
 std::array<vector<Filter>,4> trans;
 Frame dry;
 vector<float> zDry;
 float f,time,weight,drain;
 V focusSpot=V(.55f,.09f,.86f);
 Petal leaf[4];
 Well(int w,int h):Stage(w,h),dry(w,h){for(auto&l:trans)l.resize(N*N);}
 float load(float frame)const{
   float q=frame-90;
   return .43f*ss(-8,63,frame)+.57f*ss(49,88,frame)
      -.86f*ss(93,116,frame)+.139f*sin(.226f*q)*ss(100,112,frame)*expf(-max(0.f,q-24)*.049f);
 }
 Petal hero(float frame)const{
   float heavy=load(frame),a=.469f+.113f*heavy;
   V D(cos(a),0,sin(a));
   return {V(-1.74f+.165f*heavy,1.561f-.133f*heavy,-.171f),D,cross(D,Y),
      2.476f,1.109f,.048f-.318f*heavy,.059f+.036f*sin(frame*.072f),.388f-.087f*heavy,rgb(0x2a8253),V(.741f,.086f,1.23f)};
 }
 void leaves(){
   leaf[0]=hero(f);
   auto blade=[&](V p,float ang,float l,float width,float tilt,float roll,float bowl,V c,V k){
    V D(cos(ang),0,sin(ang));
    return Petal{p,D,cross(D,Y),l,width,tilt,roll,bowl,c,k};
   };
   float tilt=load(f-8),late=load(f-16),last=ss(50,88,f)-.64f*ss(112,145,f);
   leaf[1]=blade(V(-1.497f,.962f-.146f*tilt,-.806f),.71f-.142f*tilt,1.963f,.681f,-.046f-.113f*tilt,-.227f,.187f,rgb(0x74a740),V(.79f,.139f,.913f));
   leaf[2]=blade(V(2.44f,1.169f,-.618f),2.742f-.134f*late,2.254f,.758f,-.041f-.098f*late,.294f,.151f,rgb(0x167466),V(.429f,.186f,.812f));
   leaf[3]=blade(V(1.833f-.512f*last,.593f-.072f*last,.201f+.274f*last),2.112f+.977f*last,1.731f,.691f,-.031f-.022f*last,-.034f,.097f,rgb(0xd7882b),V(.04f,1.178f,1.749f));
 }
 static V point(const Petal &b,float u,float v){
   float w=powf(max(.00001f,sin(PI*u)),.666f)*(1.28f-.69f*u);
   float scallop=1+.035f*sin(36*u+3*v)+.017f*sin(87*u-v*.5f);
   float lobe=bell(.173f,u-.168f)*sq(v)*.219f;
   float z=b.width*w*scallop*v;
   float x=b.len*(u-lobe);
   float cup=sq(v)*w*(1.46f-.67f*u)+2.91f*sq(u-.399f)+.226f*bell(.103f,u-.01f);
   float rib=u-.234f*v*v-.113f*abs(v);
   float ripple=.034f*abs(v)*sin(u*33+4*v)+.014f*cos(47*rib)+.036f*ss(.51f,.083f,abs(v));
   float curl=b.bowl*cup+x*b.tilt+z*b.roll+ripple*b.width-.118f*ss(.79f,.999f,u);
   return b.p+b.d*x+b.side*z+Y*curl;
 }
 float skeleton(float u,float v)const{
   float a=abs(v);
   float rib=u-.234f*v*v-.113f*a;
   float branch=abs(frac(7.4799f*rib+.5f)-.5f);
   return max(bell(.013f+.014f*(1-u),a),bell(.027f+.031f*(1-a),branch)*ss(.96f,.4f,a));
 }
 bool cut(int i,float u,float v)const{
   if(i==0&&sq((u-.292f)/.022f)+sq((v+.545f)/.095f)<1)return true;
   if(i==2&&sq((u-.609f)/.049f)+sq((v-.531f)/.16f)<1)return true;
   if(i==3&&sq((u-.713f)/.031f)+sq((v+.544f)/.107f)<1)return true;
   if(abs(v)<.631f)return false;
   float s=u+.163f*(1-abs(v))+.008f*sin(32*v);
   int k=int(floorf(s*14));
   float gap=frac(s*14);
   return abs(v)>.712f+.19f*randf(i*931+k*803)&&gap<(i<2?.083f:.26f)&&randf(k+86*i)>.577f;
 }
 void blades(){
    for(int i=0;i<4;i++){
     auto b=leaf[i];
     int offset=faces.size();
     int nu=!i?162:119,nv=!i?102:74;
     grid(LEAF+i,nu,nv,[&](float u,float dv){
      float v=dv*2-1;
      V p=point(b,u,v);
      float a=abs(v);
      float mottling=fbm(u*7+9*i,v*3,5);
      float base=clip(.47f+.47f*mottling+.237f*a);
      float rib=skeleton(u,v);
      V col=mix(b.c*V(.54f,.85f,.813f),b.c*V(1.44f,1.225f,1.232f),base);
      float thickness=1+.27f*mottling+.58f*rib-.239f*a;
      return Vertex{p,col,{u,v,thickness}};
     });
     int write=offset;
     for(int j=offset;j<faces.size();j++){
       auto face=faces[j];V q=(verts[face.a].uv+verts[face.b].uv+verts[face.c].uv)/3;
       if(!cut(i,q.x,q.y))faces[write++]=face;
     }
     faces.resize(write);
     V root=point(b,.13f,0);
     V origin=V(i<2?-2.84f:2.87f,-.48f,i==0?.294f:-.728f);
     V knee=mix(root,origin,.43f)+Y*.39f;
     tube(STEM,21,12,[&](float s){return bez(origin,knee,root,s);},mix(b.c,rgb(0x86713c),.42f),.086f,.034f);
    }
 }
 V atlas(V p)const{V a=light.inv(p-V(0,1,0));return {N*.5f+N*a.x/6,N*.5f+N*a.y/6,a.z};}
 void absorb(){
   for(int i=0;i<4;i++)std::fill(trans[i].begin(),trans[i].end(),Filter{1,-100});
   for(auto face:faces){
     int i=face.m-LEAF;
     if(unsigned(i)>=4)continue;
     auto&A=verts[face.a];auto&B=verts[face.b];auto&C=verts[face.c];
     V a=atlas(A.p),b=atlas(B.p),c=atlas(C.p);
     int x0=max(0,int(ceilf(min({a.x,b.x,c.x})))),x1=min(N-1,int(floorf(max({a.x,b.x,c.x}))));
     int y0=max(0,int(ceilf(min({a.y,b.y,c.y})))),y1=min(N-1,int(floorf(max({a.y,b.y,c.y}))));
     if(x0>x1||y0>y1)continue;
     V e=b-a,g=c-a;
     float det=e.x*g.y-g.x*e.y;
     if(abs(det)<1e-6f)continue;
     float inv=1/det;
     auto density=[&](Vertex P){return P.uv.z*(1.26f-.396f*abs(dot(P.n,lamp)));};
     float da=density(A),db=density(B),dc=density(C);
     for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
       float u=((x-a.x)*g.y-(y-a.y)*g.x)*inv;
       float v=((y-a.y)*e.x-(x-a.x)*e.y)*inv;
       if(u<-.0001f||v<-.0001f||u+v>1.0001f)continue;
       float z=a.z+e.z*u+g.z*v;
       float tau=da+u*(db-da)+v*(dc-da);
       auto&q=trans[i][x+N*y];
       if(z>q.z)q={vecexp(leaf[i].k*(-tau)),z};
     }
   }
 }
 V transmission(V p,int which)const{
   V q=atlas(p);
   int x=int(q.x),y=int(q.y);
   if(x<4||x>N-5||y<4||y>N-5)return 1;
   V sum=0;
   for(int n=0;n<7;n++){
     V pt=q+taps[n]*2.38f;
     int k=int(pt.x+.5f)+N*int(pt.y+.5f);
     float z=1000;
     V gain=1;
     for(int i=0;i<4;i++)if(i!=which){
       auto &f=trans[i][k];
       if(f.z>q.z+.026f){
         if(control){if(f.z<z){gain=f.t;z=f.z;}}
         else gain*=f.t;
       }
     }
     sum+=gain;
   }
   return sum/7;
 }
 float stone(float x,float z)const{
   return .028f+.192f*ss(1.22f,2.56f,abs(x-.28f))+.027f*fbm(x*1.99f,z*1.89f,4)+.24f*ss(-.85f,-2.02f,z);
 }
 void ground(){
   grid(DECK,112,98,[&](float u,float v){
     float x=(u-.5f)*7,z=-3.62f+v*6.52f;
     V p(x,stone(x,z),z);
     return Vertex{p,rgb(0xddd0a5),p};
   });
   RNG g{4337};
   for(int i=0;i<279;i++){
     float x=g.span(-3.42f,3.14f),z=g.span(-2.98f,2.22f);
     if(sq((x-.62f)/1.78f)+sq((z-.79f)/1.19f)<.983f)continue;
     if(z>1.077f&&abs(x-.46f)<1.33f)continue;
     float r=g.span(.082f,.431f);
     V p(x,stone(x,z)-r*.166f,z);
     V c=mix(rgb(0x362330),rgb(0x71733b),g.r());
     ell(MOSS,p,r*V(1.29f,g.span(.347f,1.26f),1.f),c,ry(g.r()*TAU),9,.14f);
     if(i%5==1)continue;
     for(int j=0;j<8;j++){
      V leaf=p+V(g.s(),1.04f+.249f*g.r(),g.s())*r;
      V dir=V(.73f*g.s(),g.span(.51f,1.27f),.69f*g.s());
      V side=unit(cross(dir,X+Y))*r*.148f;
      V col=mix(rgb(0x094530),rgb(0xb0bb3a),g.r());
      grid(MOSS,2,4,[&](float u,float v){
        float a=u*2-1;
        V q=leaf+dir*v*r+side*(a*sin(v*PI))+Y*(r*(.137f*abs(a)-v*v*.381f));
        return Vertex{q,col*(.481f+v*.67f),q};
      });
     }
   }
   for(int i=0;i<37;i++){
     float x=g.span(-4.52f,4.3f),z=g.span(-5.34f,-2.58f);
     float r=g.span(.069f,.558f);
     V p=V(x,0,z),lean=V(.89f*g.s(),6,.91f*g.s());
     loft(ROOT,12,14,[&](float u){
       V root=p+lean*u+X*(.134f*cos(u*6+x));
       return Vertex{root,mix(rgb(0x18362b),rgb(0x6a3e25),g.r()),V(r*(1-u*.29f))};
     });
   }
   for(int i=0;i<153;i++){
      float a=TAU*g.r(),d=g.span(.92f,2.673f);
      float x=cos(a)*d*1.61f+.71f,z=sin(a)*d+.66f,r=g.span(.006f,.074f);
      V p(x,stone(x,z),z);
      ell(ROCK,p,V(r,.573f*r,r*.861f),mix(rgb(0x736048),rgb(0xf1ebcb),g.r()),ry(a),8,.091f);
   }
 }
 void caps(){
   RNG g{5243};
   for(int i=0;i<16;i++){
     float x=g.span(1.33f,2.124f),z=g.span(.54f,1.43f);
     if(i>9)x-=2.57f;
     float size=g.span(.123f,.41f);
     V base=V(x,stone(x,z),z),end=base+Y*size+X*(.31f*size*g.s());
     V cream=rgb(0xffe8bf);
     loft(FRILL,8,7,[&](float v){
       float r=size*(.097f+.056f*cos(v*TAU)-.04f*v);
       return Vertex{mix(base,end,v)+Z*(size*.133f*sin(PI*v)),cream,V(r)};
     });
     M T=rz(.273f*g.s())*rx(-.22f*g.r());
     float radius=size*g.span(.37f,.478f);
     grid(CAP,36,12,[&](float u,float v){
       float a=TAU*u;
       float s=sin(v*1.838f);
       V p=V(cos(a)*s,.68f-.68f*s*s+.056f*sin(5*a)*s+.017f*sin(14*a)*s,sin(a)*s);
       return Vertex{end+T*p*radius,mix(rgb(0xbd7438),cream,ss(0,1,v)),V(u,v,size)};
     },true);
   }
 }
 V shadeWorld(Hit hit,int x,int y,float z){
   auto [p,n,v,c,uv,m]=hit;
   V h=unit(lamp+v);
   float diffuse=clip(dot(n,lamp));
   float aoTerm=ao(x,y,n,1/samples[x+y*rw].w);
   V L=transmission(p,m-LEAF);
   V projected=p-lamp*(p.y/lamp.y)-focusSpot;
   float spot=expf(-sq(projected.x/.994f)-sq(projected.z/.742f));
   float mottling=fbm(projected.x*1.658f+3.14f,projected.z*1.572f,3);
   float opening=ss(-.313f,.732f,mottling+.539f*spot);
   float power=.168f+.721f*opening+2.04f*spot;
   float gloss=p64(clip(dot(n,h)));
   V lightBeam=L*V(1.16f,1.03f,.832f)*power;
   V sky=V(.217f,.279f,.343f)*(.86f+.34f*n.y);
   V col;
   if(m>=LEAF){
      float u=uv.x,a=abs(uv.y);
      float rib=skeleton(u,uv.y);
      float vein=u-.234f*a*a-.113f*a;
      float mid=abs(frac(7.4799f*vein+.5f)-.5f);
      float fibre=.5f+.5f*cos(414*vein+sin(51*a+u*8)*.762f);
      float nap=fbm(u*77,uv.y*29,4);
      float paleEdge=ss(.91f,1,a);
      c*=.931f+.114f*fibre+.094f*nap-.159f*mid;
      c=mix(c,m==13?rgb(0xffc546):rgb(0xbdd73d),.59f*rib+.281f*paleEdge);
      float transmission=.368f+.581f*abs(dot(n,lamp));
      float thin=.452f+.652f*ss(1.61f,.49f,uv.z);
      float edge=p4(1-clip(dot(n,v)));
      col=c*(sky*.76f+lightBeam*transmission*thin+V(.102f,.154f,.071f))*(.41f+.59f*aoTerm);
      col*=V(1.116f,.829f,.941f);
      col*=.813f+.349f*ss(.0f,.47f,dot(n,v));
      col+=V(.469f,.773f,.969f)*((.226f+.118f*nap)*edge+gloss*(.40f+.27f*nap))*L;
   }else{
      if(m==DECK||m==ROCK){
        float grit=fbm(p.x*21,p.z*21,4);
        c*=.86f+.176f*grit+.13f*noise(p.x*166,p.z*158);
        if(m==DECK){
          V q=p-V(.612f,0,.619f);
          float moss=ss(.92f,1.62f,sq(q.x/1.71f)+sq(q.z/1.25f)+.27f*grit);
          c=mix(c,rgb(0x343c20)*(.93f+.412f*grit),moss);
        }
      }
      if(m==CAP)c*=.906f+.091f*cos(uv.x*TAU*24);
      if(m==MOSS||m==ROOT)c=mix(c,rgb(0x557420),.8f*ss(-.31f,1.52f,fbm(p.x*8+p.z*2,p.y*15,3)+.62f*n.y))*(.97f+.491f*noise3(p*38));
      float vis=shade(p,n);
      V mist=m==CAP||m==FRILL?V(.163f,.14f,.037f):V(0);
      col=c*(sky+lightBeam*(.037f+diffuse*vis)+mist)*aoTerm;
      col+=V(.321f,.471f,.576f)*gloss*vis*(m==MOSS?.263f:.813f);
   }
   float haze=ss(6.5f,10.61f,z);
   return mix(col,V(.094f,.263f,.295f)+V(.551f,.417f,.221f)*ss(.38f,2.671f,p.y)*ss(-2.7f,1.93f,p.x),haze*.938f);
 }
 struct Flight{V p;float age;float total;};
 Flight jet(float born,float now,float x=.0f,float z=.0f)const{
    auto b=hero(born);
    V tip=point(b,1.f,0);
    V start=tip-b.d*.013f+Y*.004f;
    V velocity=b.d*(1.146f+.141f*sin(.51f*born))+V(x,-.331f,z);
    float age=(now-born)/24.f;
    float hit=(velocity.y+sqrtf(sq(velocity.y)+29*(start.y-.064f)))/14.5f;
    float a=min(age,hit);
    return {start+velocity*a-Y*(7.25f*a*a),age,hit};
 }
 void water(){
    const auto &b=leaf[0];
    if(f<110){
     float fill=1-drain;
     float action=ss(54,86,f);
     float centre=.361f+.257f*weight+.312f*drain;
     float radius=.328f+.113f*action-.336f*drain;
     float y0=point(b,centre,0).y;
     float height=.155f*sqrtf(fill);
     grid(SIP,109,36,[&](float s,float t){
       float a=TAU*s;
       float u=centre+radius*t*cos(a);
       float v=t*sin(a)*(.53f-.144f*weight)*sqrtf(fill)-.041f;
       u=min(1.f,u);
       V p=point(b,u,v);
       float rip=.003f*sin(18*t-7*time+sin(3*a)*t)*t+.004f*sin(19*u-9*time+8*v);
       float slope=2.476f*(u-centre)*(-.115f*weight+.13f*drain);
       float target=y0+height*sqrtf(max(0.f,1-.93f*t*t))+slope+rip;
       float envelope=height*1.25f*sqrtf(max(0.f,1-t*t));
       float lev=max(.04f*fill,target-p.y);
       float depth=smoothMin(lev,envelope,.03f*fill);
       p.y+=depth-.002f;
       return Vertex{p,1,V(t,u,depth)};
     },true);
    }
    RNG g{32147};
    for(int layer=0;layer<4;layer++){
     auto l=leaf[layer];
     int total=layer?31:101;
     for(int k=0;k<total;k++){
       float u=g.span(.061f,.895f),v=g.span(-.871f,.861f);
       float r=.004f+.030f*p4(g.r());
       if(k%13==0){
         float s=ss(11+float(k)*.41f,87+float(k)*.27f,f);
         u+=.213f*s;v*=1-.82f*s;
       }
       if(u>.99f||cut(layer,u,v))continue;
       V p=point(l,u,v),along=point(l,u+.001f,v)-p,across=point(l,u,v+.001f)-p;
       V n=unit(cross(across,along));
       ell(BEAD,p+n*(.298f*r),V(r,r*.921f,r*.753f),1,basis(n),r>.019f?11:7);
     }
    }
    // The tail is evaluated at each particle's own release time, so a
    // lifting blade cannot pull the falling jet upwards with it.
    constexpr float first=79,last=108;
    if(f>first&&f<last+19){
     float start=min(f,last),end=max(first,start-21.f);
     loft(THREAD,127,13,[&](float t){
       float born=mix(start,end,t);
       auto [p,age,total]=jet(born,f);
       float radius=.074f*ss(first-1,first+4,born)*ss(last+1,last-5,born);
       float r=radius*(.511f+.489f*expf(-7*age))*(1+.21f*sin(born*1.912f)+.087f*sin(born*6));
       r*=ss(total+.018f,total-.01f,age);
       return Vertex{p-Y*(max(0.f,age-total)*.27f),1,V(max(.00021f,r))};
     });
    }
    RNG stream{492};
    for(int i=0;i<183;i++){
      float born=stream.span(first-.56f,last+.24f);
      auto [p,age,total]=jet(born,f,.361f*stream.s(),.281f*stream.s());
      float r=stream.span(.005f,.022f);
      if(age>0&&age<total)ell(DRIP,p,V(r,r*(.9f+age*3),r),1,rz(.42f*age),8);
      float t=age-total;
      if(t>=0&&t<.78f){
        RNG s{unsigned(i+314)};
        for(int j=0;j<3;j++){
          float a=TAU*s.r(),speed=s.span(.42f,2.51f);
          float v=s.span(.54f,2.931f);
          V velocity(cos(a)*speed+.332f,v,sin(a)*speed);
          V q=p+velocity*t-Y*(7.25f*t*t);
          float r=s.span(.0037f,.024f);
          float dim=r*ss(.048f,.095f,q.y);
          if(dim>.0011f)ell(DRIP,q,V(dim,dim,dim*1.72f),1,basis(velocity-Y*(14.5f*t)),7);
        }
      }
    }
    if(f>85){
      V impact=jet(91,120).p;
      float radius=.841f*ss(85,121,f);
      grid(SIP,112,44,[&](float u,float t){
        float a=TAU*u;
        float r=radius*(1+.127f*sin(5*a)+.043f*sin(17*a))*t;
        V p=impact+V(cos(a)*r,0,sin(a)*r*.817f);
        float h=.017f*sin(r*40-f*.921f)*ss(.96f,.048f,r)*ss(128,108,f);
        p.y=.072f+.008f*noise(p.x*21,p.z*21)+h-.072f*p16(t);
        return Vertex{p,1,V(t,u,.081f)};
      },true);
    }
 }
 V wet(Hit hit,int x,int y,float z){
   auto [p,n,v,c,uv,m]=hit;
   int i=x/aa,j=y/aa;
   V base=dry(i,j);
   if(z>zDry[i+j*w]+.016f)return base;
   float incidence=clip(dot(n,v));
   V r=reflect(-v,n);
   V T=refract(-v,n,.75f);
   float fresnel=.032f+.968f*p4(1-incidence);
   float sky=ss(.22f,.39f,r.y+.17f*fbm(r.x*3+r.y*4,r.z*5,3));
   float ridge=ss(-.05f,.135f,noise3(r*4.7f)+.27f*noise3(r*11.f));
   V env=mix(V(.057f,.178f,.239f),V(.584f,.813f,.936f)*(.317f+ridge*1.18f),sky);
   env+=V(3.24f,2.58f,1.83f)*p16(clip(dot(r,lamp)));
   env+=V(.83f,1.116f,1.38f)*ss(.947f,.991f,dot(r,unit(V(.03f,.68f,-.84f))));
   V side=cam.axes.inv(T+v);
   float width=m==SIP?uv.z*.793f:.071f;
   V through=dry.sample(i+side.x*width*w*.35f,j-side.y*width*w*.35f);
   V col=through*V(.842f,.964f,.993f);
   if(m!=SIP){
      float bend=1-incidence;
      col=mix(col,V(.574f,.813f,.91f),.059f+.191f*bend);
      fresnel=.127f+.861f*fresnel;
      env+=V(3.14f,4.36f,5.32f)*bell(.18f,r.x+.69f+sin(3*r.y)*.157f);
      env+=V(1.88f,2.73f,2.89f)*bell(.088f,r.x-.657f+.118f*r.y);
   }else fresnel+=p.y>.441f?.178f:.057f;
   if(m==THREAD||m==DRIP){
      float caustic=bell(.118f,dot(n,cam.axes.x)-.426f);
      col=col*V(.84f,.919f,.991f)+V(.187f,.301f,.429f)*(.422f+.52f*caustic);
      col*=.637f+.922f*caustic+.48f*incidence;
   }
   col=mix(col,env,clip(fresnel));
   col+=V(1.68f,1.84f,2.1f)*(p64(clip(dot(r,unit(V(.63f,.72f,-.13f)))))+p64(clip(dot(r,lamp))));
   return col;
 }
  void humidity(Frame &img,const vector<float>&zWet){
   Frame glow(w/3,h/3);
   for(int j=0;j<glow.h;j++)for(int i=0;i<glow.w;i++){
     int x=3*i+1,y=3*j+1;
     float stop=min(7.11f,zWet[x+y*w]);
     float start=3.11f;
     V rd=ray(x,y),beam=0;
     if(stop<start)continue;
     const int count=18;
     float step=(stop-start)/count;
     V p=cam.eye+rd*(start+step*randf(i+j*glow.w));
     for(int s=0;s<count;s++,p+=rd*step){
       V d=p-lamp*(p.y/lamp.y)-focusSpot;
       float dist=sq(d.x/1.24f)+sq(d.z/.78f);
       if(dist>2.84f)continue;
       float t=ss(2.81f,.143f,dist);
       float w=noise(d.x*6,d.z*6)+.54f*noise(d.x*24,d.z*23);
       float k=t*ss(-.27f,.84f,w+.35f*t);
       V a=atlas(p);
       int u=int(a.x),v=int(a.y);
       if(unsigned(u)>=N||unsigned(v)>=N)continue;
       float z=1000;
       V gain=1;
       for(int n=0;n<4;n++){
         const auto &l=trans[n][u+N*v];
         if(l.z>a.z+.007f){
           if(control){if(l.z<z){gain=l.t;z=l.z;}}
           else gain*=l.t;
         }
       }
       beam+=gain*(k*(.061f+.294f*ss(1.78f,.91f,p.y)));
     }
     glow(i,j)=beam*step*V(1.184f,.967f,.631f);
   }
   glow.blur(1);
   for(int y=0;y<h;y++)for(int x=0;x<w;x++)img(x,y)+=glow.sample((x-1)/3.f,(y-1)/3.f);
 }
void draw(int i)override{
   f=i;time=f/24.f;
   weight=load(f);drain=ss(79,110,f);
   view(V(.924f-1.191f*f/143.f,3.914f-.242f*weight,5.11f),V(.051f,.954f-.257f*ss(58,96,f)+.201f*ss(108,143,f),.376f+.176f*ss(65,109,f)),5.392f-.631f*ss(4,109,f)+.34f*ss(109,143,f),V(.022f,1.092f,.471f),24,.014f);
   sun(V(-1.079f,1,-.56f),V(0,1,0),6.62f);
   clear();leaves();ground();caps();raster<true>();blades();absorb();raster<false>();
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
      V d=ray(x,y);
      dry(x,y)=mix(rgb(0x174847),rgb(0xdacd7b),ss(-.44f,.13f,d.y)*ss(-.81f,.34f,d.x));
   }
   resolve(dry,[&](Hit h,int x,int y,float z,V bg){return shadeWorld(h,x,y,z);},&zDry);
   Frame out=dry;
   clear(); water(); raster<false>();
   vector<float> zWet;
   resolve(out,[&](Hit h,int x,int y,float z,V bg){return wet(h,x,y,z);},&zWet);
   for(int k=0;k<w*h;k++)zWet[k]=min(zDry[k],zWet[k]);
   focusBlur(out,zWet,.711f,.782f);
   humidity(out,zWet);
   finish(out,.118f,.855f,.023f,.714f,.961f);
   out.write();
 }
};

