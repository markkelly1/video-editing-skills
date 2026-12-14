#pragma once
#include "marsh.hpp"
struct Grove:Stage{
 enum { SOIL=1,BARK,LEAF,REED,FROND,COAT,PALE,HORN,NOSE,EYE,SOCKET,HOOF,HAIR,EAR,SPROUT };
 V cyan=rgb(0x61b7b3),gold=rgb(0xffba66);
 float f,t,brush,alarm,glance,travel,bob,rest,blink,pulse;
 V chest,head;
 M neck;
 vector<float> depth;
 struct Aperture {float x,y,h,r;};
 std::array<Aperture,80*80> gaps;
 Grove(int w,int h):Stage(w,h){
   RNG r{17496};
   for(int j=0;j<80;j++)for(int i=0;i<80;i++){
     float x=i-40+.5f+r.s()*.397f,y=j-40+.5f+r.s()*.397f;
     gaps[i+j*80]={x*.341f,y*.341f,5.75f+r.s()*.714f,.0146f+r.r()*.014f};
   }
 }
 // A pinhole aperture in the crown images the unobscured part of the sun.
 // Project receiver and aperture in an orthonormal light basis before division.
 float eclipse(V p,float &soft)const{
   V q=light.inv(p);
   float thrust=expf(-sq((q.x-.223f)*.481f)-sq((q.y-.51f)*.611f));
   q.x-=.038f*sin(4*t+q.y*2)+.516f*brush*thrust;
   q.y+=.054f*sin(6*t+.71f*q.x)+.489f*brush*thrust;
   int u=int(floorf(q.x/.341f)),v=int(floorf(q.y/.341f));
   float value=0;
   soft=0;
   if(abs(u)>37||abs(v)>37)return 0;
   for(int j=v-1;j<=v+1;j++)for(int i=u-1;i<=u+1;i++){
     Aperture g=gaps[i+40+(j+40)*80];
     if(randf(i*3917u+j*1931u)<.31f)continue;
     float x=q.x-g.x,y=q.y-g.y,r=(g.h-q.z)*.0219f;
     float d=x*x+y*y;
     if(d>sq(r+.054f))continue;
     if(control){
       // The same radiant flux is concentrated in the pinhole.
       value+=ss(sq(g.r+.006f),sq(g.r-.006f),d)*sq(r/g.r)*.48f;
       continue;
     }
     float outer=ss(r+g.r,r-g.r,sqrt(d));
     float inner=ss(.844f*r-g.r,.844f*r+g.r,sqrt(sq(x-.397f*r)+sq(y-.277f*r)));
     value+=outer*inner*(.44f+.72f*sq(g.r/.028f));
     soft+=outer*.15f;
   }
   return min(5.f,value);
 }
 void blade(int mat,V root,V tip,V bent,V size,V c){
   V side=unit(cross(tip-root,unit(bent+Z*.167f)));
   grid(mat,2,5,[&](float u,float v){
     float a=sin(PI*v),b=2*u-1;
     V p=mix(root,tip,v)+bent*a+side*(b*size.x*a)+Y*(size.y*(1-abs(b))*a);
     return Vertex{p,c*(.76f+.29f*v+.158f*abs(b)),V(u,v,0)};
   });
 }
 void forest(){
   clear();RNG g{39391};
   for(int j=0;j<138;j++){
     float x=g.span(-9,9),z=g.span(-13.4f,-1.41f),r=g.span(.042f,.451f);
     float tilt=g.s()*.87f;
     V c=mix(rgb(0x071625),rgb(0x246364),g.r());
     auto trunk=[&](float u){return V(x+.128f*sin(u*6+x)+tilt*u,7*u-.117f,z+u*.446f);};
     loft(-BARK,9,8,[&](float u){return Vertex{trunk(u),c,V(r*(1+.51f*p8(1-u)-.42f*u))};});
     for(int k=0;k<6;k++){
       V root=trunk(g.span(.091f,.562f));
       V d=V(g.s()*1.59f,g.span(.25f,.877f),g.s()*.83f);
       V tip=root+d;
       tube(-BARK,4,4,[&](float u){return bez(root,root+d*.744f-Y*.191f,tip,u);},c,.079f*r+.021f,.0021f);
       for(int i=0;i<13;i++){
         V b=tip+g.v()*.37f;
         float rad=g.span(.059f,.218f);
         ell(-LEAF,b,V(rad,rad*.35f,rad),mix(rgb(0x0f352e),rgb(0x66ab55),g.r()),ry(i),5,.38f);
       }
     }
   }
   raster<false>();
 }
 void path(){
   grid(SOIL,112,81,[&](float u,float v){
      float x=(u-.5f)*12,z=3-v*10;
      V p(x,.086f*ss(.59f,1.76f,abs(z))+.013f*fbm(x*4,z*5,3)-.014f,z);
      return Vertex{p,rgb(0x58443a),p};
   });
   RNG g{831341};
   for(int k=0;k<1548;k++){
     float x=g.span(-5.12f,5.16f),z=g.span(-2.43f,2.16f);
     if(abs(z)<.47f&&k%3!=0)continue;
     V point(x,.082f*ss(.59f,1.76f,abs(z))+.004f,z);
     float a=g.span(0.f,TAU);
     V d(cos(a),0,sin(a));
     V c=mix(rgb(0x7d4624),rgb(0xd79642),g.r());
     if(k%3==0&&abs(z)>.79f){
       float h=g.span(.086f,.499f);
       if(z>0&&abs(x)<2.67f)h*=.472f;
       for(int i=0;i<7;i++){
         float u=g.s()*.169f;
         V end=point+V(u,h*g.span(.47f,1.2f),g.s()*.216f);
         blade(FROND,point,end,Y*.061f+X*.038f,V(.025f,.006f,0),mix(rgb(0x286031),rgb(0x879939),g.r()));
       }
     }else{
       V end=point+d*g.span(.066f,.254f);
       blade(LEAF,point,end,Y*.012f,V(g.span(.013f,.056f),.009f,0),c);
     }
   }
   for(int k=0;k<965;k++){
     float x=g.span(-4.83f,4.74f),z=g.span(-1.36f,1.74f),s=g.span(.004f,.038f);
     ell(SOIL,V(x,0,z),V(s,s*.64f,s*.737f),rgb(0x8c6b4c),ry(z),6,.16f);
   }
 }
 void sapling(){
   RNG g{5396};
   auto stem=[&](float u){
    return V(2.27f+.094f*sin(5*u)-.294f*u+.608f*brush*u*u,3.56f*u-.021f,-.228f+.167f*u);
   };
   tube(BARK,18,9,stem,rgb(0x573d26),.039f,.013f);
   for(int k=0;k<11;k++){
     V root=stem(.173f+.068f*k);
     V end=root+V((k%2?1:-1)*g.span(.37f,.96f),g.span(.11f,.42f),g.s()*.37f);
     if(k==4)end=V(1.197f+.271f*brush,1.731f+.148f*brush,.363f+.21f*brush);
     V joint=mix(root,end,.6f)+V(.067f*brush,.11f,0);
     auto path=[&](float v){return bez(root,joint,end,v);};
     tube(BARK,11,5,path,rgb(0x79562a),.012f,.003f);
     for(int j=0;j<12;j++){
        V base=path(g.span(.27f,1.f));
        V tip=base+V(g.s()*.17f,g.span(-.22f,.16f),g.s()*.23f)+V(.053f*brush,.017f*brush,0);
        blade(SPROUT,base,tip,V(-.015f,.059f,.006f),V(g.span(.025f,.065f),.012f,0),mix(rgb(0x53ac3f),rgb(0xf3bc42),g.r()));
     }
   }
 }
 V local(V p)const{return chest+p;}
 V skull(V p)const{return head+neck*p;}
 void tuft(V start,V end,V c,float w,float v){
   loft(HAIR,4,3,[&](float u){
     return Vertex{mix(start,end,u)+Y*(v*sin(PI*u)),c,V(w*(1-u))};
   });
 }
 void coat(){
   // A loft through pelvis, barrel, withers and brisket, tapering into the neck.
   auto flesh=[&](float u,float v){
      float x=-.986f+1.864f*v,a=TAU*u;
      float f=powf(clip(4*v*(1-v)),.328f);
      float ry=.348f+.061f*bell(.19f,v-.211f)+.037f*bell(.115f,v-.814f);
      float rz=.334f+.048f*bell(.164f,v-.185f)-.033f*bell(.2f,v-.79f);
      float y=cos(a)*ry*f+.081f*sq(v-.696f)+.063f*bell(.14f,v-.881f);
      V q(x,y,sin(a)*rz*f);
      return q;
   };
   grid(COAT,64,60,[&](float u,float v){
      V p=flesh(u,v);
      V c=mix(rgb(0x65301b),rgb(0xe48135),ss(.399f,-.07f,p.y));
      c=mix(c,rgb(0xe1be8d),ss(-.254f,-.364f,p.y));
      return Vertex{local(p),c,p};
   },true);
   V hip=local(V(-.879f,.101f,0));
   V tip=hip+V(-.282f,.196f+.076f*sin(9*t)+.244f*alarm,.088f*alarm);
   loft(PALE,14,12,[&](float u){
      V p=bez(hip,hip-X*.147f,tip,u);
      float r=.093f*powf(clip(4*u*(1-u)),.64f);
      return Vertex{p,mix(rgb(0x743b21),rgb(0xfbe0b0),u),V(r,r*.79f,0)};
   });
   V left=local(V(.406f,.011f,0)),target=skull(V(-.137f,-.102f,0));
   auto throat=[&](float u){return bez(left,left+V(.329f,.047f,0),target-V(.11f,.24f,0),target,u);};
   loft(COAT,44,40,[&](float u){
     float r=.326f-.166f*u+.036f*cos(8.7f*u)-.033f*bell(.18f,u-.747f);
     r*=.57f+.43f*ss(0,.168f,u);
     return Vertex{throat(u),mix(rgb(0xc96a2b),rgb(0xb45223),u),V(r,r*.826f,0)};
   },Z);
   RNG g{7717};
   for(int i=0;i<2112;i++){
      float u=g.span(.014f,.49f),v=g.span(.046f,.929f);
      V p=flesh(u,v);
      if(u>.079f&&u<.447f)continue;
      V end=p+V(-.037f,-.021f,.003f)*g.span(.69f,.99f);
      V c=mix(rgb(0x6e3723),rgb(0xec8932),ss(.36f,-.08f,p.y));
      c=mix(c,rgb(0xd9b586),ss(-.225f,-.37f,p.y));
      bar(HAIR,local(p),local(end),g.span(.002f,.006f),c*g.span(.76f,1.11f),3,.0001f);
   }
 }
 static V joint(V a,V b,float l1,float l2,float sign){
   V along=unit(b-a);
   float d=length(b-a),k=(d*d+l1*l1-l2*l2)/(2*d);
   V normal=unit(V(-along.y,along.x,0));
   return a+along*k+normal*(sign*sqrt(max(.00001f,l1*l1-k*k)));
 }
 void hooves(float side,bool front){
   // The planted half of the gait uses a world-space foot position. Solve the
   // folding knee or hock between that endpoint and the travelling shoulder.
   float stride=1.12f,stance=.643f;
   float phase=front?(side>0?.586f:.086f):(side>0?.0f:.5f);
   float q=frac(travel/stride+phase);
   float swing=ss(stance,1,q);
   float h=sin(PI*clip((q-stance)/(1-stance)));
   float toeX=(front?.664f:-.652f)+stride*(stance*.5f-q+swing);
   V hoof(chest.x+toeX,.063f+h*.192f,.197f*side);
   V fetlock=hoof+V(-.066f,.113f+.041f*h,0);
   V socket=local(V(front?.569f:-.598f,.041f,side*.19f));
   float near=side<0?.735f:1;
   V fur=rgb(0xbc622a)*near,dark=rgb(0x452624)*near;
   V upper=socket+V(front?-.103f:.186f,front?-.329f:-.357f,.022f*side);
   upper.x+=.133f*(hoof.x-socket.x);
   V knee=joint(upper,fetlock,front?.383f:.429f,front?.368f:.421f,front?1:-1);
   auto bone=[&](V p,V q,float a,float b,float m,V color,V shade){
      loft(COAT,17,16,[&](float u){
        float r=mix(a,b,u)+m*sin(u*PI);
        V d=mix(p,q,u);
        return Vertex{d,mix(color,shade,u),V(r,r*.848f,0)};
      });
   };
   globe(COAT,36,26,[&](V q,float u,float v){
     float w=front?.222f:.304f;
     V pos=V(q.x*w,q.y*.328f,q.z*(front?.147f:.16f));
     pos.x+=q.y*(front?.056f:-.061f);
     float top=ss(-.38f,.21f,q.y);
     V n=unit(mix(q,V(q.x*.24f,.21f+.28f*q.y,side*.911f),top*.77f));
     return Vertex{mix(socket,upper,.431f)+pos,mix(fur,rgb(0xcf742e)*near,top),pos,n};
   });
   bone(upper,knee,front?.103f:.127f,.051f,.011f,fur,fur*.81f);
   ell(COAT,knee,V(.059f,.071f,.052f),fur*.8f,{},17);
   bone(knee,fetlock,.048f,.037f,-.012f,fur*.81f,dark);
   ell(COAT,fetlock,V(.05f,.061f,.049f),dark,{},13);
   bone(fetlock,hoof,.041f,.049f,0,dark,dark);
   for(float k:{-1.f,1.f}){
     globe(HOOF,14,10,[&](V q,float u,float v){
      V p=q*V(.091f,.064f,.031f);
      p.x-=.044f*q.y;p.y=max(-.061f,p.y);
      return Vertex{hoof+V(.034f,0,.021f*k)+rz(-h*.566f)*p,rgb(0x201925),q};
     });
   }
 }
 void headwork(){
    auto p=[&](V q){return skull(q);};
    V cinnamon=rgb(0xb75826);
    globe(COAT,59,34,[&](V q,float u,float v){
      V d=q*V(.312f,.226f,.21f);
      d.y-=.066f*q.x;
      float blaze=ss(.58f,.98f,q.y)*ss(.161f,.031f,abs(abs(q.z)-.41f));
      V c=mix(cinnamon,rgb(0x3e231a),blaze);
      c=mix(c,rgb(0x502919),ss(.14f,.0f,abs(q.x-.31f+.44f*q.y))*ss(-.137f,.371f,q.y));
      c=mix(c,rgb(0xf2c99e),ss(-.506f,-.82f,q.y));
      return Vertex{p(d),c,d};
    });
    grid(COAT,38,32,[&](float u,float v){
      float a=TAU*u,r=.181f-.089f*v;
      V d(.069f+v*.438f,-.05f-.078f*v+.004f*sin(v*8)+r*cos(a)*.912f,r*sin(a));
      V c=mix(rgb(0xead5b3),rgb(0xbb6633),ss(-.28f,.196f,cos(a)));
      return Vertex{p(d),c,d};
    },true);
    ell(NOSE,p(V(.509f,-.109f,0)),V(.084f,.074f,.093f),rgb(0x20171b),neck,30);
    for(float side:{-1.f,1.f}){
      V eye=p(V(.075f,.032f,.191f*side));
      M r=neck*ry(side>0?.286f:PI-.286f);
      ell(SOCKET,eye,V(.102f,.064f,.029f),rgb(0x422018),r*rz(-.148f),26);
      ell(PALE,eye+r*V(.017f,.064f,0),V(.081f,.016f,.016f),rgb(0xeeb883),r*rz(-.178f),18);
      V cornea=eye+r*Z*.029f;
      ell(EYE,cornea,V(.068f,.055f*(1-.945f*blink),.046f),rgb(0x181320),r,32);
      ell(NOSE,p(V(.554f,-.098f,.073f*side)),V(.032f,.019f,.013f),rgb(0x0a0c11),r,16);
      auto line=[&](float u){return p(V(.209f+.301f*u,-.126f-.055f*u,side*(.133f-.044f*u)));};
      tube(NOSE,15,6,line,rgb(0x261924),.008f,.005f);
      loft(HORN,9,7,[&](float u){
        return Vertex{line(.341f)+neck*V(.021f*u,-.078f*u,.004f*side),rgb(0xffdb9a),V(.016f*(1-u))};
      });
      V base=p(V(-.194f,.127f,.096f*side));
      float tilt=.866f+.274f*alarm+.209f*sin(10*t+side);
      V up=neck*unit(V(-cos(tilt),sin(tilt),side*.541f));
      M ear=basis(up,neck*V(.717f,.24f,side*.84f));
      grid(EAR,32,24,[&](float u,float v){
        float a=u*TAU,r=.108f*powf(clip(sin(PI*v)),.691f);
        float inside=ss(.176f,.876f,sin(a))*ss(.162f,.48f,v);
        V q=V(r*cos(a),r*.51f*sin(a)-.67f*r*inside,v*.406f);
        V c=mix(rgb(0x9e4a24),rgb(0xe9ac7e),inside);
        c=mix(c,rgb(0x3e211e),ss(.77f,.981f,v));
        return Vertex{base+ear*q,c,q};
      },true);
      V crown=V(-.067f,.151f,.087f*side);
      auto pedicle=[&](float u){return p(bez(crown,crown+V(-.052f,.24f,.05f*side),crown+V(-.157f,.334f,.079f*side),u));};
      loft(HORN,24,10,[&](float u){return Vertex{pedicle(u),mix(rgb(0x48251d),rgb(0xb17b47),u),V(.047f-.024f*u)};});
      tube(HORN,13,8,[&](float u){return bez(pedicle(1),pedicle(1)+neck*V(-.082f,.03f,0),pedicle(1)+neck*V(-.121f,.165f,.033f*side),u);},rgb(0xdbaa6a),.026f,.001f);
      tube(HORN,8,7,[&](float u){return mix(pedicle(.92f),pedicle(.92f)+neck*V(.043f,.103f,.027f*side),u);},rgb(0xd1a36c),.024f,.002f);
    }
 }
 V surface(Hit h,int x,int y,float z,V bg){
    auto[p,n,v,c,q,m]=h;
    if(m<0){
      float haze=ss(.47f,12.41f,z-focus);
      float k=fbm(p.x*2.81f,p.y*.41f+p.z,3);
      return mix(c*(.48f+.23f*k+.31f*n.y),rgb(0x43807b),haze*.82f);
    }
    float sh=shade(p,n);
    float contact=ao(x,y,n,1.f/samples[x+rw*y].w);
    float feather=0,sun=eclipse(p,feather);
    float lit=clip(dot(n,lamp)+.138f);
    if(m==FROND||m==SPROUT)lit*=.591f;
    float edge=clip(1-dot(n,v));
    V warm=V(1,.742f,.354f);
    float texture=noise3(q*92);
    float cool=clip(dot(n,unit(V(-.37f,.84f,-.614f))));
    if(m==COAT||m==PALE||m==EAR){
      float fur=noise3(V(q.x*36,q.y*134,q.z*42));
      c*=1+.134f*fur+.04f*texture;
    }
    if(m==SOIL){
      float gravel=fbm(p.x*31,p.z*31,3);
      c*=.83f+.22f*gravel+.194f*texture;
    }
    if(m==EYE){
      V d=reflect(-v,n);
      float r=hypotf(q.x/.067f,q.y/.055f);
      c=mix(rgb(0x170f19),rgb(0xa0521b),ss(.38f,.64f,r)*ss(.85f,.63f,r));
      return c+V(.81f,.99f,1)*(.19f*clip(d.y)+1.88f*p16(clip(dot(d,unit(V(.41f,.719f,.61f)))))+1.25f*p64(clip(dot(d,unit(V(-.461f,.43f,.79f))))));
    }
    V ambient=V(.19f,.276f,.373f)+V(.35f,.275f,.157f)*clip(n.z)+V(.13f,.3f,.234f)*clip(n.y);
    V col=c*(ambient+warm*.364f*lit*sh);
    col+=cyan*(.247f*cool+.48f*p4(edge)*cool);
    if(m==NOSE)col+=moonshine(n,v)*.43f;
    if(m==SPROUT)col+=c*.326f;
    if(m==HAIR)col+=c*.139f;
    if(m==SOIL||m==FROND)col*=.881f;
    col*=contact;
    col+=(c*.76f+warm)*V(1,.891f,.563f)*((sun*1.562f+feather*.23f)*sh*lit);
    return mix(col,rgb(0x215454),ss(.947f,5,z-focus)*.673f);
 }
 V moonshine(V n,V v){return V(.72f,.83f,.81f)*p32(clip(dot(n,unit(v+lamp))));}
 void draw(int fi)override{
   f=fi;t=f/143.f;
   travel=1.73f*ss(-.14f,.431f,t)+1.37f*ss(.558f,1.073f,t);
   glance=ss(.23f,.457f,t)*ss(.76f,.585f,t);
   alarm=ss(.384f,.487f,t)*ss(.827f,.596f,t);
   float dt=max(0.f,t-.576f);
   brush=.816f*ss(.361f,.577f,t)*cos(31*dt)*expf(-9.6f*dt);
   blink=ss(.429f,.456f,t)*ss(.509f,.47f,t);
   bob=.028f*cos(TAU*travel*2/1.12f);
   chest=V(-1.918f+travel,1.143f+bob,0);
   head=local(V(1.018f+.041f*sin(travel*5),.564f+.187f*alarm+.028f*sin(19*t),.019f+.138f*glance));
   neck=ry(-.137f-.581f*glance-.142f*ss(.821f,.98f,t))*rz(-.118f+.201f*glance-.209f*ss(.77f,.96f,t));
   V at=V(.213f+chest.x*.717f,1.187f+.086f*alarm,0);
   view(V(at.x+1.076f-.89f*t,2.47f+.171f*cos(t*4.98f),7.57f),at,5.206f-.083f*alarm,V(chest.x,.91f,.124f));
   sun(V(.268f,1,.877f),at,6.27f);
   forest();
   Frame im(W,H,rgb(0x286967));
   resolve(im,[&](Hit a,int x,int y,float z,V b){return surface(a,x,y,z,b);});
   im.blur(max(1,W/289),2);
   clear();path();sapling();coat();
   for(float s:{-1.f,1.f})for(bool front:{false,true})hooves(s,front);
   headwork();
   raster<true>();raster<false>();
   resolve(im,[&](Hit a,int x,int y,float z,V b){return surface(a,x,y,z,b);},&depth);
   focusBlur(im,depth,.53f,.791f);
   for(int j=0;j<H;j++)for(int i=0;i<W;i++){
      V d=ray(i,j);
      float shaft=ss(.241f,.96f,fbm((d.x-.367f*d.y)*32+t*.21f,d.y*2.58f,3));
      im(i,j)+=V(.311f,.47f,.41f)*shaft*(.108f+.317f*ss(.84f,4,depth[i+j*W]-focus));
   }
   finish(im,.116f,.761f,.017f,.63f,1.079f);im.write();
 }
};
