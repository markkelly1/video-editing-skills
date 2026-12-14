#pragma once
#include "marsh.hpp"
struct Night: Stage{
 enum {GROUND,STONE,LEAF,ANIMAL,EAR,EYE,NOSE,WHISKER,COAT,SPIKE,GRASS,WOOD,SKIN,CLAW,DUST};
 float t,flare,warn,pounce,retreat,spook,approach,pulse;
 V body,head,jaw;
 M face,snout;
 Frame skyline;
 vector<float> depth;
 Night(int w,int h):Stage(w,h),skyline(w,h){}
 V moon=V(.69f,.89f,1.0f);
 V honey=V(1,.57f,.27f);
 V lightDir=unit(V(-.54f,1,-.71f));
 void land(){
   grid(GROUND,112,83,[&](float u,float v){
      V p((u-.5f)*13,.0f,4-v*15);
      p.y=.138f*ss(1.3f,3,abs(p.z))+.013f*noise(p.x*8,p.z*8)+.024f*noise(p.x*1.9f,p.z*2);
      return Vertex{p,rgb(0x63535d),p};
   });
   RNG g{19343};
   for(int i=0;i<1650;i++){
     float z=g.span(-4.6f,3.2f),x=g.span(-4.09f,4.09f);
     float r=g.span(.006f,.028f)+p8(g.r())*.097f;
     if(abs(z)<.79f)r*=.53f;
     if(r<.011f)continue;
     V p(x,.1f*ss(1.3f,3,abs(z)),z);
     V color=mix(rgb(0x554551),rgb(0xb27c55),g.r());
     ell(STONE,p,V(r,r*g.span(.39f,.86f),r*g.span(.66f,1.23f)),color,ry(z*3),6,.28f);
   }
   for(int i=0;i<301;i++){
     float z=g.span(-4.2f,-1.28f),x=g.span(-5.8f,5.8f);
     if(i<71){z=g.span(.93f,2.47f);if(abs(x)<2.84f)z+=1.91f;}
     float h=g.span(.19f,.79f)*ss(.8f,2.18f,abs(z));
     float r=g.span(.01f,.044f);
     for(int k=0;k<9;k++){
       float a=g.s()*.39f,b=g.s()*.19f,s=g.span(.41f,1.4f);
       V tint=mix(rgb(0x513d34),rgb(0xf7cc7e),g.r());
       auto stalk=[&](float u){return V(x+u*u*a+.081f*u+.044f*u*u*sin(11*t+4*x+3*z),u*h*s-u*u*.096f,z+u*b);};
       grid(GRASS,1,6,[&](float u,float v){
         return Vertex{stalk(v)+V((u-.5f)*(1-v)*r,.0f,0),tint*(.46f+.68f*v),V(u,v,0)};
       });
       if(k==1&&i%3==0)ell(GRASS,stalk(1),V(.017f,.084f,.019f),rgb(0xdcb576),rz(-a-.08f),6);
     }
   }
 }
 // A dry valley with high umbrella thorns in several pools of blue mist.
 void savanna(){
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
    V d=ray(i,j);
    float haze=fbm(d.x*6,d.y*46,4);
    float angle=sq(d.x+.225f)+sq(d.y-.126f);
    V c=mix(rgb(0x101934),rgb(0x557fa6),ss(.139f,-.061f,d.y));
    c+=moon*(.059f*haze+.39f*expf(-648*angle));
    float r=sqrt(angle)/.033f;
    c=mix(c,V(.89f,1.08f,1.29f)*(.92f+.058f*haze+.052f*fbm(d.x*156,d.y*156,3)),ss(1.02f,.98f,r));
    for(int k=0;k<3;k++){
      float ridge=-.027f-.028f*k+.037f*fbm(6*d.x+k*.9f,k*8.19f,4);
      c=mix(c,mix(rgb(0x324766),rgb(0x14223f),k*.43f),ss(ridge+.002f,ridge-.002f,d.y));
    }
    skyline(i,j)=c;
  }
  RNG g{2617};
  clear();
  for(int i=0;i<26;i++){
    float z=g.span(-17,-5),x=g.span(-9,9),height=g.span(1.18f,2.72f),bend=g.s()*.84f;
    if(i==0){x=3.87f;z=-4.1f;height=3.17f;}
    if(i==1){x=-4.74f;z=-3.71f;height=3.51f;}
    if(x<0 && x>-6.2f)height*=.53f;
    V base{x,-.11f,z},knee{x+bend,.52f*height,z},top(x+bend*.86f,height,z);
    V c=mix(rgb(0x070f26),rgb(0x344b64),ss(-4.2f,-17,z));
    tube(-WOOD,8,6,[&](float u){return bez(base,knee,top,u);},c,.128f,.033f);
    for(int k=0;k<7;k++){
     V a=bez(base,knee,top,g.span(.43f,.95f));
     V tip=top+V(g.s()*height*.48f,g.s()*height*.061f,g.s()*.74f);
     tube(-WOOD,4,5,[&](float u){return bez(a,V(tip.x*1.04f,a.y+.08f,tip.z),tip,u);},c,.041f,.012f);
     for(int j=0;j<12;j++){
       V p=tip+V(g.s()*.53f,g.s()*.136f,g.s()*.24f);
       float r=g.span(.029f,.239f);
       ell(-WOOD,p,V(r,r*.51f,r),c,ry(tip.x),5,.41f);
     }
    }
  }
  raster<false>();resolve(skyline,[&](Hit h,int x,int y,float z,V b){return h.c;});
  skyline.blur(max(1,w/493),2);
 }
 V porcupine(V p)const{return body+p;}
 V crown(V q)const{
   return porcupine(V(q.x*.947f,.663f*q.y+.109f*q.x,.582f*q.z));
 }
 void feet(V hip,V ankle,V color,float r,bool cat=false){
    V elbow=mix(hip,ankle,.43f)+V(.127f,.067f,0);
    loft(ANIMAL,23,11,[&](float v){
      V p=bez(hip,elbow+X*.148f,ankle+V(-.066f,.116f,0),ankle,v);
      float w=r*(.59f+.63f*bell(.378f,v-.149f)+.14f*bell(.163f,v-.79f));
      return Vertex{p,mix(color,color*.63f,v),V(w,w*.86f,0)};
    });
    globe(ANIMAL,16,10,[&](V q,float u,float v){
      V p=q*V(1.21f,.67f,.863f)*r;
      return Vertex{ankle+p-X*(r*.45f),color*.67f,q};
    });
    for(int k=-1;k<=1;k++){
      V p=ankle+V(-1.33f,-.212f,.525f*k)*r;
      ell(ANIMAL,p,V(.633f,.48f,.38f)*r,color*.69f,ry(k*.246f),12);
      if(!cat)loft(CLAW,6,6,[&](float a){
        return Vertex{p+V(-.26f-.701f*a,.072f-.265f*a*a,0)*r,rgb(0xc9ae86),V((1-a)*.174f*r)};
      });
    }
 }
 void quills(){
   RNG g{18310};
   // Along the spine every station owns an arc of follicles. Neighbours share
   // the band phase across arclength, and rise in sequence with slight overshoot.
   for(int row=0;row<31;row++){
    for(int j=0;j<29;j++){
      unsigned id=1009*row+j;
      float u=(row+.5f+.36f*g.s())/31.f;
      float v=(j+.49f+.37f*g.s())/29.f;
      float a=(v-.5f)*3.57f;
      float k=mix(-.59f,.981f,u);
      V q(k,sqrt(1-k*k)*cos(a),sqrt(1-k*k)*sin(a));
      V root=crown(q*.904f);
      float d=t-.467f-.104f*(1-u)-.026f*abs(sin(a));
      float spring=sin(114*d)*expf(-14*max(0.f,d-.06f))*ss(.052f,.087f,d);
      float op=ss(-.021f,.077f,d)+spring*.17f;
      op*=1-.144f*ss(.79f,.99f,t);
      float pitch=.212f-.445f*u+.249f*warn+.085f*g.s();
      pitch+=op*(1.652f-.978f*u)+.019f*sin(14*t+u*21);
      float spread=a*(.26f+.528f*op);
      V along=V(cos(pitch),sin(pitch)*cos(spread),sin(pitch)*sin(spread));
      along=unit(along+V(.0f,-.112f*abs(sin(a)),.278f*sin(a)+.075f*g.s()));
      float reach=(1.19f+.378f*sin(u*PI)+.207f*g.s())*(1-.182f*sq(sin(a)));
      float thick=(.015f+.012f*g.r())*(1-.37f*ss(.74f,1,u));
      V bow=V(0,-.087f,.028f*sin(a));
      V tint=mix(rgb(0xebe8dc),rgb(0xdab481),g.r()*.54f);
      float phase=control?randf(id+9172u):.026f*g.s();
      float fullPitch=1.864f-1.423f*u;
      V restDir=unit(V(cos(fullPitch),sin(fullPitch)*cos(a*.788f)-.112f*abs(sin(a)),sin(fullPitch)*sin(a*.788f)+.278f*sin(a)));
      M axis=basis(along);
      // A rolled taper ending in a short, inturned hollow tip.
      grid(SPIKE,5,8,[&](float x,float b){
        float h=min(1.f,b*8/7);
        float r=(1-.953f*sq(h))*thick;
        if(b>.97f){h=.996f;r*=.47f;}
        V rad=axis.x*cos(TAU*x)+axis.y*sin(TAU*x);
        V p=root+along*(h*reach)+bow*(h*h)+rad*r;
        V mark=root-body+restDir*(h*reach)+bow*h*h;
        float radius=length(mark*V(1,1,.22f));
        float stripe=radius*1.54f+.154f*abs(cos(a*2.32f))+.008f*phase;
        return Vertex{p,tint,V(h,phase+stripe,u),b>.97f?-rad:rad};
      },true);
    }
   }
 }
 void animal(){
   V coat=rgb(0x554146);
   globe(ANIMAL,62,36,[&](V q,float u,float v){
      V p=crown(q*(1+.014f*noise3(q*12)));
      return Vertex{p,mix(rgb(0x261d26),rgb(0x655454),ss(-.56f,.43f,q.y)),q};
   });
   for(float s:{-1.f,1.f}){
     feet(body+V(-.57f,-.126f,.296f*s),V(-1.714f+s*.069f,.108f,.281f*s),coat,.132f);
     float stomp=ss(.455f,.501f,t)*ss(.556f,.51f,t);
     feet(body+V(.474f,-.138f,.254f*s),V(-.421f+.118f*s,.123f+stomp*.119f,.336f*s),coat,.153f);
   }
   auto p=[&](V q){return head+face*q;};
   // The nose narrows away from a broad jaw. Keep the white crescent behind the ear.
   globe(ANIMAL,64,36,[&](V q,float u,float v){
     V local=V(.588f*q.x,.445f*q.y*(1+.31f*q.x)+.126f*q.x,.438f*q.z*(1+.17f*q.x));
     V c=mix(rgb(0x4d3441),rgb(0x97715c),ss(-.82f,.91f,q.y));
     c=mix(c,rgb(0xc3c8b1),bell(.136f,q.x-.62f+.123f*q.y));
     return Vertex{p(local),c,q};
   });
   ell(NOSE,p(V(-.585f,-.091f,0)),V(.118f,.109f,.169f),rgb(0x161320),face,24);
   for(float s:{-1.f,1.f}){
     V eye=p(V(-.231f,.076f,s*.361f));
     M gaze=face*ry(s>0?-.43f:PI+.43f);
     ell(SKIN,eye,V(.098f,.087f,.066f),rgb(0xa37357),gaze,22);
     ell(EYE,eye+gaze*Z*.036f,V(.074f,.071f,.061f),rgb(0x130f1b),gaze,22);
     V ear=p(V(.064f,.193f,.439f*s));
     M R=face*ry(s>0?-.232f:PI+.232f)*rz(-.29f+.38f*warn+.317f*ss(.792f,.829f,t)*ss(.886f,.849f,t));
     globe(EAR,25,16,[&](V q,float u,float v){
       V d=q*V(.143f,.157f,.071f);d.z-=.079f*ss(.34f,.97f,q.z);
       return Vertex{ear+R*d,mix(rgb(0xb69371),rgb(0x4b242d),ss(.36f,.91f,q.z)),q};
     });
     tube(NOSE,19,6,[&](float u){return p(bez(V(-.59f,-.191f,.121f*s),V(-.478f,-.244f,.272f*s),V(-.306f,-.182f,.36f*s),u));},rgb(0x160e18),.011f,.004f);
   }
   RNG g{159};
   for(int i=0;i<37;i++){
    V root=p(V(-.487f+g.s()*.054f,-.121f+.076f*g.s(),.221f));
    V tip=root+V(-.403f+.199f*g.s(),-.055f+.17f*g.s(),.354f+.173f*g.s());
    tube(WHISKER,7,3,[&](float u){return bez(root,mix(root,tip,.5f)+Y*.092f,tip,u);},rgb(0xb0b8c7),.0032f,.0004f);
   }
   for(int i=0;i<1752;i++){
    V q=unit(V(g.s(),g.s(),g.s()));if(q.z<-.35f)continue;
    V local=V(.589f*q.x,.445f*q.y*(1+.31f*q.x)+.126f*q.x,.438f*q.z*(1+.17f*q.x));
    V root=p(local);
    float crest=ss(.46f,.921f,q.y)*ss(-.5f,.22f,q.x);
    V tip=p(local+V(.091f,.025f,.0f)+q*.041f+V(.53f,.31f+.469f*flare,.093f*g.s())*crest*g.span(.63f,1.1f));
    V c=mix(rgb(0x523d42),rgb(0xae8a6d),g.r());
    c=mix(c,rgb(0xead8b8),bell(.125f,q.x-.62f+.123f*q.y));
    bar(COAT,root,tip,.0089f,c,3,.0001f);
   }
   for(int i=0;i<2958;i++){
     V q=unit(V(g.s(),g.s(),g.s()));if(q.z<0)continue;
     V root=crown(q),tip=root+q*.04f+V(.18f,.037f-.11f*abs(q.z),.011f)*g.span(.46f,1.21f);
     V c=mix(rgb(0x322635),rgb(0x795747),g.r());
     c=mix(c,rgb(0xe5d6b6),bell(.146f,q.x+.735f+.13f*q.y));
     bar(COAT,root,tip,.012f,c,3,.0006f);
   }
   quills();
 }
 // Profile of a wary jackal. Bend through the shoulder before the muzzle pitches.
 void jackal(){
   auto p=[&](V q){return jaw+snout*q;};
   V tawny=rgb(0xd87936),bib=rgb(0xffdca3),sable=rgb(0x3c2227);
   V shoulder=V(jaw.x+1.17f,1.24f+.124f*spook,-.33f);
   globe(ANIMAL,42,23,[&](V q,float u,float v){
     V d=V(1.31f*q.x,.711f*q.y,.592f*q.z);
     return Vertex{shoulder+X*.38f+d,mix(tawny,sable,ss(-.16f,.526f,q.y)),q};
   });
   for(float s:{-1.f,1.f}){
     V hip=shoulder+V(.094f*s,-.039f,.283f*s);
     float gait=ss(.102f+.056f*s,.326f+.056f*s,t);
     float launch=ss(.556f+.024f*s,.798f+.024f*s,t);
     V ankle(3.64f-.976f*gait+3.19f*launch-.166f*s,.121f+.191f*sin(gait*PI)+.34f*sin(launch*PI),hip.z);
     feet(hip,ankle,tawny,.168f,true);
   }
   loft(ANIMAL,31,29,[&](float u){
     V a=bez(shoulder,shoulder+V(-.31f,.603f,0),p(V(.398f,.06f,0)),p(V(.072f,0,0)),u);
     float r=.568f-.231f*u+.024f*cos(13*u);
     return Vertex{a,mix(bib,tawny,u),V(r,r*.91f,0)};
   });
   globe(ANIMAL,64,39,[&](V q,float u,float v){
     V d=q*V(.492f,.453f,.413f);
     V c=mix(bib,tawny,ss(-.63f,-.061f,q.y+.31f*q.x));
     c=mix(c,sable,ss(.47f,.81f,q.y)*.43f);
     return Vertex{p(d),c,q};
   });
   // Tapered rostrum, pale cheeks and a loose lower lip.
   for(float half:{-1.f,1.f})grid(ANIMAL,36,24,[&](float u,float v){
     float a=TAU*u;
     float r=(.284f-.151f*v)*sqrt(clip((1-v)*7.6f));
     float gap=(.003f+.047f*spook+.002f*approach)*v;
     V d(-.174f-(half<0?.695f:.782f)*v,.081f*half+half*gap-.129f-.064f*v+sin(a)*r*(half>0?.807f:.579f),cos(a)*r);
     V c=mix(tawny,bib,ss(.14f,-.253f,half>0?sin(a)-v*.24f:-1.f));
     return Vertex{p(d),c,d};
   },true);
   ell(SKIN,p(V(-.619f,-.221f-.026f*spook,0)),V(.204f,.048f+.033f*spook,.118f),sable,snout,22);
   ell(NOSE,p(V(-.896f,-.089f,.0f)),V(.137f,.117f,.156f),rgb(0x17121b),snout,26);
   for(float s:{-1.f,1.f}){
     V eye=V(-.264f,.095f,.294f*s);
     M gaze=snout*ry(s>0?-.712f:PI+.712f)*rz(.103f);
     ell(SKIN,p(eye),V(.171f,.097f,.057f),sable,gaze,22);
     ell(EYE,p(eye)+gaze*Z*.036f,V(.099f,.068f+.017f*spook,.069f),rgb(0xc87622),gaze,24);
     ell(SKIN,p(V(-.256f,.214f,.284f*s)),V(.148f,.034f,.039f),bib,gaze*rz(.27f-spook*.369f),19);
     M ear=snout*rz(-.117f-.777f*spook-.139f*s)*ry(-.29f);
     V anchor=p(V(.094f+.16f*s,.273f,.232f*s));
     grid(EAR,38,23,[&](float u,float v){
       float a=TAU*u,r=powf(clip(1-v),.764f)*(.179f+.128f*sin(v*PI));
       V d=V(r*cos(a),.686f*v,r*sin(a)*.56f)+V(.061f*v,.0f,.166f*v*s);
       float inset=ss(.22f,.97f,sin(a))*ss(.04f,.29f,v)*ss(.91f,.63f,v);
       d.z-=.111f*inset;
       V c=mix(tawny,rgb(0x391e28),ss(.619f,.83f,v));
       c=mix(c,rgb(0x91423a),inset);
       return Vertex{anchor+ear*d,c,V(u,v,0)};
     },true);
     tube(NOSE,12,7,[&](float u){return p(bez(V(-.836f,-.198f,s*.078f),V(-.58f,-.15f,s*.231f),V(-.19f,-.139f,s*.361f),u));},sable,.019f,.009f);
   }
   RNG g{1381};
   for(int k=0;k<1538;k++){
     V q=unit(V(g.s(),g.s(),g.s()));
     if(q.x<-.41f&&q.y>.0f)continue;
     V root=q*V(.491f,.455f,.41f);
     V tip=root+q*g.span(.018f,.041f)+V(.067f,-.012f,0)*(1-q.y);
     V c=mix(bib,tawny,ss(-.63f,-.061f,q.y+.31f*q.x));
     bar(COAT,p(root),p(tip),.0067f,c*g.span(.68f,1.21f),3,.0006f);
   }
   for(int j=0;j<17;j++){
     V base=p(V(-.73f+g.s()*.112f,-.104f+.059f*g.s(),.142f));
     V tip=base+V(-.216f+g.s()*.11f,g.s()*.103f,.29f+g.s()*.12f);
     tube(WHISKER,8,3,[&](float u){return bez(base,mix(base,tip,.51f)+Y*.042f,tip,u);},bib,.0036f,.0006f);
   }
 }
 V material(Hit h,int x,int y,float z,V bg){
   auto[p,n,v,c,q,m]=h;
   float sh=shade(p,n),amb=ao(x,y,n,1.f/samples[x+y*rw].w);
   float edge=clip(1-dot(v,n));
   float rim=clip(dot(n,lightDir));
   float key=clip(dot(n,lamp));
   float warm=clip(dot(n,unit(V(.366f,.32f,.864f))));
   if(m==SPIKE){
     float band=ss(-.096f,.092f,sin(TAU*(q.y+.119f)));
     float e=ss(.891f,.987f,q.x);
     band=mix(band,1.f,e);
     V pale=c*(moon*(.817f+.512f*rim)+honey*(.21f+.227f*key*sh));
     V dark=V(.024f,.027f,.057f)+V(.094f,.117f,.178f)*(.51f*key+.27f*rim);
     return (mix(dark,pale,band)+moon*p4(edge)*.12f)*amb*(.81f+.19f*sh);
   }
   if(m==EYE){
     V d=reflect(-v,n);
     V e=mix(c,rgb(0x100c17),ss(.071f,.048f,length(V(q.x,q.y,0))));
     return e+V(.92f,.96f,1)*(1.91f*p16(clip(dot(d,unit(V(-.62f,.65f,.72f)))))+.32f*clip(d.y));
   }
   if(m==GROUND){
     float grain=noise(q.x*147,q.z*179),f=fbm(q.x*3,q.z*4,3);
     c*=1+.31f*f+.22f*grain+.18f*noise(q.x*81,q.z*63);
     c*=.61f+.45f*ss(.15f,.97f,hypotf(q.x+1,q.z));
     n=unit(n+V(grain*.23f,.0f,f*.109f));
   }
   if(m==ANIMAL||m==SKIN||m==EAR){
     float f=noise3(q*65)+.36f*noise3(q*137);
     c*=1+.135f*f;
     n=unit(n+V(.066f*f,.114f*f,0));
   }
   V out=c*(V(.26f,.23f,.36f)+honey*(.43f*warm)+moon*(.89f*key*sh));
   out+=moon*sq(rim)*(.24f+.57f*edge);
   out+=honey*sq(clip(dot(n,unit(V(.86f,.37f,-.398f)))))*(.063f+.21f*edge);
   if(m==NOSE)out+=moon*(.46f*p16(clip(dot(n,unit(lamp+v)))));
   if(m==COAT||m==WHISKER)out+=c*.26f;
   if(m==GRASS)out+=honey*ss(.16f,.97f,q.y)*.28f;
   if(m==GROUND||m==STONE)out*=.44f+.32f*sh;
   return mix(out*amb,rgb(0x212f4d),ss(1.08f,5.7f,z-focus)*.69f);
 }
 void draw(int fi)override{
   t=fi/143.f;
   flare=ss(.49f,.626f,t);
   warn=ss(.271f,.462f,t)*ss(.628f,.523f,t);
   approach=ss(0,.474f,t);
   spook=ss(.512f,.604f,t)*ss(.863f,.673f,t);
   retreat=ss(.572f,.844f,t);
   float jolt=sin((t-.532f)*95)*expf(-17*max(0.f,t-.53f))*ss(.489f,.55f,t);
   body=V(-1.04f+.052f*warn,.73f+.14f*flare+.06f*jolt,.062f);
   head=body+V(-.901f,-.161f+.12f*warn-.056f*flare+.037f*sin(t*24)+.131f*ss(.777f,.903f,t),.057f);
   face=ry(.159f+.248f*warn+.071f*flare+.362f*ss(.787f,.921f,t))*rz(.182f-.321f*warn+.013f*flare-.293f*ss(.752f,.918f,t));
   jaw=V(3.21f-1.381f*approach+2.81f*retreat+.162f*spook,2.066f-.668f*approach+.593f*spook,-.09f);
   snout=ry(.173f+.019f*approach)*rz(.086f+.289f*approach-.68f*spook-.115f*retreat);
   view(V(-.14f+.39f*t,1.036f,9.67f),V(-.061f-.31f*retreat,1.383f+.11f*flare,0),6.24f-.22f*approach+.54f*flare,V(-.39f,.86f,.23f));
   sun(V(-.71f,1,.39f),V(-.19f,.96f,0),7.96f);
   savanna();clear();land();animal();if(jaw.x<4.82f)jackal();
   raster<true>();raster<false>();
   Frame im=skyline;
   resolve(im,[&](Hit h,int x,int y,float z,V b){return material(h,x,y,z,b);},&depth);
   focusBlur(im,depth,.74f,.84f);
   finish(im,.129f,.71f,.017f,.69f,1.08f);
   im.write();
 }
};
