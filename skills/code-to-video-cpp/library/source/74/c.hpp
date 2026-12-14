// Foil inlay on convex thumbnail shells. The pad rolls the carrier onto
// a second nail. A separate optical pass sees through the peeling acetate.
struct FilmC final:Stage{
 using Stage::Stage;
 enum { SKIN=100,FOLD,NAIL,INLAY,FOIL,ACETATE,LIP };
 V skin=rgb(0xc07c64),blue=rgb(0x111635),gold=rgb(0xe5b756),pearl=rgb(0xfdeec3);
 float press,slide,match,peel,split,flex,contactX,mark;
 V rightPos,leftPos;
 M rightRot,leftRot;
 void move(int start,V p,M r){
  for(int i=start;i<int(verts.size());i++){auto&v=verts[i];v.p=p+r*v.p;v.n=r*v.n;}
 }
 float plate(float x,float y)const{
  float u=x/.53f,v=y/.674f;
  return .493f-.117f*sq(u)-.075f*pow4(u)-.048f*v*v-.034f*pow4(v)+.011f*v;
 }
 V shell(float u,float v,float z=0)const{
   float x=.519f*u*(1-.069f*sq(v)-.073f*pow4(v));
   float y=.004f+v*(.648f-.124f*pow4(u));
   return {x,y,plate(x,y)+z-.017f*(pow16(u)+pow16(v))};
 }
 float applied(float x)const{return s(.564f,-.541f,x);}
 void manicure(int side){
   // Distal phalanx and soft pad. A gathered rim around the nail meets
   // the proximal fold, stopping just before the overhanging free edge.
   grid(SKIN,94,116,[&](float u,float v){
     float a=tau*u,y=.837f-v*3.281f;
     float crown=sqrtf(pos(1-sq(sat((y-.268f)/.575f))));
     float xradius=(.629f-.052f*gauss(y,-.72f,.367f)+.021f*gauss(y,-1.074f,.167f)+.071f*s(-1.1f,-2.4f,y))*crown;
     float x=xradius*spow(sinf(a),.869f);
     float depth=cosf(a)>0?.399f:.521f;
     float knuckle=gauss(y,-1.107f,.246f);
     float z=crown*spow(cosf(a),.916f)*(depth+.073f*knuckle+.057f*s(-1.47f,-2.1f,y));
     float folds=.0f;
     for(float f:{-1.05f,-1.163f,-1.231f})folds+=gauss(y+.038f*sq(x/.56f)+.026f*sinf(x*10),f,.018f);
     if(z>0){
      z-=folds*.013f;
      float edge=gauss(abs(x),.509f,.086f)*gauss(y,0,.504f);
      z+=.024f*edge;
      z+=.013f*gauss(y,-.671f,.113f)*gauss(x,0,.396f);
      z-=.022f*gauss(y,-.784f,.046f);
     }
     x+=side*.105f*s(-.863f,-2.21f,y);
     if(x*side<-.528f)x+=side*.059f*match*s(-.495f,-.617f,x*side);
     V c=mix(skin,rgb(0xe4907a),.246f*gauss(y,.273f,.442f));
     return Vertex{{x,y,z},c*(1-.091f*folds),{a,y,z}};
   },true);
   grid(NAIL,104,97,[&](float u,float v){
      float a=2*u-1,b=2*v-1;V p=shell(a,b);
      return Vertex{p,blue,{a,b,float(side)}};
   });
   for(float j:{-1,1}){
     for(int e=0;e<=1;e++){
       auto edge=[&](float u){return e?shell((u-.5f)*2,j):shell(j,2*u-1);};
       grid(LIP,90,7,[&](float u,float v){V p=edge(u);p.z-=v*(.043f+.09f*s(.244f,.68f,p.y));return Vertex{p,mix(blue,rgb(0x60382f),v*.41f),p};});
       if(e&&j>0)continue;
       tube(FOLD,85,9,[&](float u){
         V p=edge(u);
         return p+(e?Y:X)*(j*.004f)-Z*.037f;
       },rgb(0xc78069),.041f,.029f,e?Y:X);
       tube(FOIL,87,7,[&](float u){
          V p=e?shell((u-.5f)*1.924f,j*.954f):shell(j*.946f,1.932f*u-.961f);
          return p+Z*.003f;
       },gold,.004f);
     }
   }
   if(!control){
    wing(side,1);wing(side,-1);
    // Two half-abdomens meet at the inner margins.
    float x=-side*.554f;
    if(side<0||mark<x+.017f){
     tube(FOIL,22,7,[&](float q){return V{x,-.176f+.296f*q,.357f+.004f*sinf(q*pi)};},blue,.012f);
     for(float h:{-.086f,.076f}){
       tube(FOIL,12,6,[&](float u){return bez(V{x,h,.34f},V{-.498f*side,h,.281f},V{-.459f*side,.548f*h,.364f},u);},gold,.011f);
     }
     for(int k=0;k<7;k++){
       float y=-.164f+.045f*k;
       ell(FOIL,{x,y,(.384f+.024f*sinf(k*pi/6))},{.018f+.003f*k,.030f,.026f},gold,{},14);
     }
     {
       tube(FOIL,20,6,[&](float u){
         float a=x+side*(.028f+.135f*u*u),b=.101f+.219f*u;
         return V{a,b,max(.357f,plate(a,b)+.021f)};},gold,.005f,.003f);
       V p={x+side*.161f,.32f,plate(x+side*.161f,.32f)+.023f};
       ell(FOIL,p,{.012f,.014f,.012f},pearl);
     }
    }
   }
 }
 V specimen(float u,float v,int which)const{
   // u runs from the clavus at the body to the scalloped outer margin.
   V root{-.543f,which>.0f?.016f:-.026f};
   array<V,8> upper={V{-.373f,.209f},V{-.18f,.417f},V{.088f,.554f},V{.292f,.519f},V{.403f,.36f},V{.414f,.232f},V{.364f,.067f},V{.215f,-.074f}};
   array<V,8> lower={V{.179f,.02f},V{.276f,-.111f},V{.21f,-.253f},V{.117f,-.355f},V{-.013f,-.389f},V{-.146f,-.557f},V{-.253f,-.389f},V{-.353f,-.207f}};
   V rim=cat(which>0?upper:lower,v);
   float sc=1-.024f*sq(sinf(8*pi*v));
   V p=mix(root,rim,u*sc);p.y+=which*.022f*sinf(pi*u)*(1-.59f*v);
   return p;
 }
 void wing(int side,int upper){
   grid(INLAY,77,126,[&](float u,float v){
      V q=specimen(u,v,upper);float x=side*q.x,y=q.y;
      float a=plate(x,y)+.011f+.018f*sinf(pi*u)*sinf(pi*v)+.004f*cosf(16*pi*v)*u;
      float height=x*side+.543f;
      float theta=flex*(upper>0?.671f:.454f);
      float anchor=.355f;
      a=mix(.355f,a,s(0,.103f,height));
      V p={side*(-.543f+height*cosf(theta)-(a-anchor)*sinf(theta)),y,anchor+(a-anchor)*cosf(theta)+height*sinf(theta)};
      // Hold each still unattached cell just inside the nail until pressure
      // reaches its column. Deliberately suppress it in the unpressed area.
      if(side>0)p.z-=.21f*s(-.021f,.021f,mark-x);
      return Vertex{p,gold,{u,v,float(upper)}};
   });
 }
 V colour(float u,float v,float j,V p,V n,V e)const{
   V r=reflect(-e,n);
   float angle=dot(n,e),shade=sat(.62f+.24f*r.x+.11f*r.y+.21f*sinf(9*v+2*j));
   V sky=mix(rgb(0x4021aa),rgb(0x00a7e0),s(.012f,.721f,shade));
   V surf=mix(sky,rgb(0x41ffdd),s(.69f,1.041f,shade));
   float k=cyc(v*8),f=s(.26f,.061f,k);
   float wing=s(.133f,.426f,u)*s(.819f,.648f,u);
   float fringe=s(.718f,.77f,u);
   float rib=s(.043f,.016f,k)*s(.14f,.43f,u);
   float plates=.921f+.069f*cosf(53*u+123.5f*v)+.104f*noise2(u*147,v*63);
   float iridescence=s(.062f,.039f,cyc(v*8+u*.138f));
   V c=mix(blue,surf,(.413f+.597f*wing)*(1-.91f*fringe))*(plates+.081f*iridescence);
   c=mix(c,blue,s(.084f,.044f,k)*(.943f-.73f*fringe));
   float eye=sqrtf(sq((u-.61f)/.168f)+sq((v-(j>0?.371f:.42f))/.092f));
   c=mix(c,gold,s(1.044f,.933f,eye));
   c=mix(c,V{28,17,51},s(.842f,.73f,eye));
   c=mix(c,rgb(0x179dff),s(.564f,.373f,eye));
   float dotm=s(1,.576f,sq((u-.843f-.026f*cosf(16*pi*v))/.044f)+sq((k-.473f)/.22f));
   float border=max({rib*.781f,s(.021f,.009f,abs(u-.954f)),s(.016f,.003f,min(v,1-v))});
   c=mix(c,gold,border);
   c=mix(c,pearl,dotm);
   float thin=(.54f+.45f*sinf(292*u+v*153))*.47f+f*.43f;
   return c*(.726f+.23f*angle+.113f*thin)+V{133,189,217}*(.32f*pow8(sat(1-.37f*abs(r.x-.42f)))+.15f*dotm);
 }
 void setup()override{
  press=s(.067f,.174f,t)*s(.476f,.341f,t);
  slide=s(.137f,.402f,t);
  match=s(.363f,.641f,t);
  peel=s(.366f,.707f,t);
  split=s(.832f,1.032f,t);
  flex=gauss(t,.916f,.043f);
  float tipX=.417f-.983f*slide-1.047f*(1-s(.003f,.139f,t));
  float rightX=.423f+.153f*match+.194f*split;
  rightPos={rightX,.012f*press-.041f*split,-.034f*press};
  rightRot=ry(.048f*press-.174f*split)*rz(-.059f*split);
  mark=.619f-1.321f*s(.141f,.392f,t);
  int k=verts.size();manicure(1);move(k,rightPos,rightRot);
  float activeYaw=-1.179f+.286f*slide;
  leftRot=rz(mix(activeYaw,.054f*split,match))*rx(-.537f*(1-match)+.05f*split)*ry(.084f*(1-match)+.20f*split);
  V settle={-.576f-.209f*split,-.041f*split,.041f*split};
  V pad={0,.651f,-.301f};
  V place=V{rightX+tipX,.039f-.254f*(1-slide),0}-leftRot*pad;
  leftPos=mix(place,settle,match);
  int start=verts.size();manicure(-1);
  // Solve exact normal separation for the rolling pad in the contact pass.
  float front=-10;
  for(int i=start;i<int(verts.size());i+=2){
   V p=leftPos+leftRot*verts[i].p-rightPos;
   if(abs(p.x)<.543f&&abs(p.y)<.649f)front=max(front,plate(p.x,p.y)-p.z);
  }
  if(front<-4)front=leftPos.z;
  float height=max(0.f,front+.017f-leftPos.z);
  leftPos.z+=height*(1-s(.49f,.631f,t))+.544f*(1-s(.004f,.149f,t))+.372f*gauss(t,.465f,.066f);
  move(start,leftPos,leftRot);
  V target={.169f*(1-match),.026f,.412f+.327f*(1-match)};
  V eye=target+V{1.126f*(1-match)-.571f*split,.693f-.569f*match,5.97f};
  view(eye,target,4.356f-.947f*match+.39f*split,target,12.3f,.092f*(1-match)-.07f*split);
  sun({-.87f,1.063f,1.37f},{0,0,.397f},4.368f);
  keep=.437f;ambient=.246f;fill=.16f;grain=1.492f;exposure=1.106f;vignette=.36f;bloom=.038f;softness=.087f;
 }
 V background(float x,float y)override{
  float u=x/rw,v=y/rh;
  V c=mix(rgb(0x232244),rgb(0x19747b),gauss(u-.141f*v,.357f,.624f))*(1-.33f*v);
  for(int k=0;k<5;k++)c+=V{29,34,57}*s(.069f,.012f,sq(u-rnd(3*k+8))+.35f*sq(v-rnd(22*k)));
  return c;
 }
 V material(int m,V p,V n,V e,V c,V uv,int x,int y,float z)override{
   if(dot(n,e)<0)n=-n;
   V r=reflect(-e,n);
   float rim=pow4(1-sat(dot(e,n))),a=ao(x,y,n,z),sh=shade(p,n);
   if(m==SKIN||m==FOLD){
      float pore=noise2(uv.x*104,uv.y*181),h=noise2(uv.x*53,uv.y*91);
      float drag=sinf(177*uv.y+16*sin(uv.x*1.33f)+4*h)*(.12f+.77f*s(.082f,-.176f,uv.z));
      n=norm(n+V{.039f*pore,.036f*h+.016f*drag,.022f*pore});
      c=c*(1+.042f*pore+.033f*h+.029f*drag);
      float diffuse=sat(.263f+.727f*dot(n,lamp));
      float shine=pow16(sat(dot(n,norm(lamp+e))));
      return c*(V{1,.92f,.873f}*((.426f+.704f*diffuse)*(.632f+.368f*sh)*(.414f+.586f*a)))+
           V{49,31,27}*(shine*sh*(.85f+.236f*h)+rim)+V{116,29,15}*(.379f*sat(-dot(n,lamp))+.16f*rim);
   }
   if(m==INLAY)c=colour(uv.x,uv.y,uv.z,p,n,e);
   if(m==NAIL||m==LIP){
      if(m==NAIL&&control&&(uv.z<0||uv.x*.502f>mark)){
        float line=cyc(uv.x*1.48f+uv.y*1.271f);
        c=mix(blue,rgb(0x05c1cb),s(.226f,.17f,line));
        c=mix(c,gold,s(.034f,.009f,abs(line-.256f)));
      }
      c=c+V{4,11,28}*(1-rim)+V{14,29,61}*gauss(r.x,.151f,.37f);
   }
   if(m==FOIL)c=gold*(.394f+.631f*sat(r.y+.27f));
   float box=s(.124f,.075f,abs(r.x+.634f+.277f*r.y))*s(.218f,.66f,r.z);
   float strip=s(.079f,.024f,abs(r.x-.724f))*s(-.04f,.3f,r.z);
   float gloss=s(.067f,.018f,abs(r.y-.269f))*gauss(r.x,-.22f,.175f);
   float strength=m==INLAY?.49f:1.f;
   return c*((.611f+.39f*sh)*(.57f+.43f*a))+V{141,184,212}*((.77f*box+.49f*strip+.40f*gloss+.28f*rim)*strength*a);
 }
 V sheet(float u,float v)const{
   float edge=-1.f+2.f*peel;
   float arc=.52f*pos(edge-u);
   float angle=min(arc/.152f,2.84f);
   float tail=pos(arc-.152f*2.84f);
   V p=shell(max(u,edge),v,.034f);
   if(arc>0){
    p.x-=.152f*sinf(angle)+tail*cosf(angle);
    p.z+=.152f*(1-cosf(angle))+tail*sinf(angle);
    p.y+=.031f*tail*sinf(pi*v);
   }
   p.x+=1.881f*s(.699f,.813f,t);
   p.z+=.664f*s(.699f,.809f,t);
   return rightPos+rightRot*p;
 }
 void composite()override{
  if(t>.856f)return;
  verts.clear();faces.clear();
  grid(ACETATE,154,46,[&](float u,float v){return Vertex{sheet(2*u-1,2*v-1),pearl,{u,v}};});
  raster<false>();
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
    int i=y*w+x;Sample hit=samples[y*2*rw+x*2];
    if(hit.i<0||1/hit.w>depths[i].z+.006f)continue;
    Face f=faces[hit.i];auto&A=verts[f.a];auto&B=verts[f.b];auto&C=verts[f.c];
    auto wmix=[&](V a,V b,V c){return a*(1-hit.u-hit.v)+b*hit.u+c*hit.v;};
    V uv=wmix(A.uv,B.uv,C.uv),p=wmix(A.p,B.p,C.p),n=norm(wmix(A.n,B.n,C.n));
    V e=norm(cam.eye-p);V r=reflect(-e,n);
    float rim=pow4(1-abs(dot(e,n))),stripe=s(.156f,.079f,cyc(uv.x*9+uv.y*2.5f));
    float edge=s(.013f,.003f,min({uv.x,uv.y,1-uv.x,1-uv.y}));
    float shine=gauss(r.x,-.59f,.172f)+gauss(r.x,.534f,.096f)+gauss(r.y,.364f,.082f);
    int sx=clamp(int(x+n.x*w*.011f),0,w-1),sy=clamp(int(y+n.y*w*.005f),0,h-1);
    V underneath=depths[sy*w+sx].light;
    image[i]=mix(image[i],underneath,.548f);
    float stripePart=stripe*(1-.589f*slide);
    V inset=mix(rgb(0xb5bdd1),V{73,203,236},stripePart);
    image[i]=mix(image[i],inset,sat(.109f+.321f*stripePart+.266f*rim+.46f*edge))+
     V{132,174,207}*(.41f*shine+.519f*rim+.347f*edge);
  }
 }
};
