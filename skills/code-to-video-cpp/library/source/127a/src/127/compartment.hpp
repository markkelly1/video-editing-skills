#pragma once
#include "lens.hpp"

struct Cabin{
 Frame &b;float f;
 V lamp={-.264f,1.375f,-.58f};
 V oak={.181f,.061f,.023f},velvet={.067f,.138f,.112f},gilt={.734f,.389f,.114f},hide={.278f,.081f,.023f};
 V light(V p,V n,V pigment,float gloss=0){
  V d=p-lamp,a=norm(-d),v=norm(b.eye-p);
  float r2=dot(d,d),diff=max(0.f,dot(a,n)),atten=.426f/(.078f+r2);
  float bounce=0;
  auto footprint=[&](float x,float z,float w,float h){
   return S(w+.043f,w-.014f,abs(p.x-x))*S(h+.04f,h-.011f,abs(p.z-z));
  };
  if(p.y<.902f){
   float occ=footprint(.474f,-.653f,.502f,.278f)+footprint(-.644f,-.466f,.186f,.172f);
   float feet=bump(hypotf(p.x+.264f,p.z+.58f)/.178f);
   bounce=sat(occ+1.22f*feet);
  }
  if(p.y>1.041f&&p.y<1.075f)bounce=sat(bounce+.96f*footprint(.612f,-.61f,.338f,.211f));
  if(p.z<-.953f){
   float shade=bump((p.y-1.359f)/.37f)*bump((p.x+.25f)/.47f);
   atten*=.36f+.57f*shade;
   bounce+=.64f*bump((p.y-1.183f)/.28f)*bump((p.x-.516f)/.35f);
  }
  V fill=V(.069f,.082f,.094f)+cream*(.108f+.083f*n.y);
  float half=max(0.f,dot(n,norm(a+v))),g=powf(half,64);
  V spec=gloss*(cream*atten*g+V(.023f,.028f,.036f)*(.11f+f5(1-fabsf(dot(n,v)))));
  V c=pigment*(fill+V(1,.587,.261)*((.139f+.981f*diff)*atten))+spec;
  return c*(1-.72f*sat(bounce))*2.47f;
 }
 void box(V p,V e,V c,float gloss=0){
  for(int side:{-1,1}){
   for(int i=0;i<3;i++){
    V n=i==0?X:i==1?Y:Z;
    n*=side;
    V ctr=p+n*(e[i]*.5f);
    if(dot(n,b.eye-ctr)<0)continue;
    V u=i==0?Z*e.z:X*e.x,v=i==1?Z*e.z:Y*e.y;
    int N=max(1,int(len(u)*19)),M=max(1,int(len(v)*19));
    b.mesh(N,M,[&](float x,float y){
     V q=ctr+u*(x-.5f)+v*(y-.5f);
     return b.pt(q,light(q,n,c,gloss));
    });
   }
  }
 }
 void rod(V a,V z,float radius,V pigment,float gloss=.13f,int n=13){
  b.tube(a,z,radius,radius,[&](V p,V n,float s){return light(p,n,pigment,gloss);},n);
 }
 void ball(V p,V e,V c,float gloss=.02f,int n=22){
  b.ball(p,X*e.x,Y*e.y,Z*e.z,[&](V q,V n){return light(q,n,c,gloss);},n,n*2/3);
 }
 void rim(V p,float radius,float r,V c,int N=42){
  V last;
  for(int i=0;i<=N;i++){
   V u=p+V(cosf(i*TAU/N),0,sinf(i*TAU/N))*radius;
   if(i)rod(u,last,r,c,.83f,6);
   last=u;
  }
 }
 void lighting(){
  V base={lamp.x,.886f,lamp.z};
  ball(base,{.15,.033,.15},gilt,.91f,36);
  rim(base+Y*.007f,.146f,.006f,gilt);
  ball(base+Y*.044f,{.087,.03,.087},gilt,.83f);
  rod(base,base+Y*.566f,.018f,gilt*.64f,.93f,32);
  for(int q:{-1,1})rod(base+V(q*.013f,.136f,.012f),base+V(q*.013f,.414f,.012f),.0017f,cream,.58f,12);
  for(int i=0;i<4;i++){
   V p=base+Y*(.104f+.047f*i);
   ball(p,{.039,.015,.039},gilt,.73f);
   rim(p+Y*.012f,.029f,.0038f,gilt);
  }
  ball(base+Y*.201f,{.033,.073,.033},gilt,.65f,33);
  // Pleated silk shade, lit from within. Taper and hem are separate surfaces.
  b.mesh(168,24,[&](float s,float t){
   float theta=s*TAU;
   float fold=cosf(42*theta);
   float radius=mix(.188f,.112f,t)+.0049f*fold;
   V p=lamp+V(cosf(theta)*radius,t*.262f-.074f,sinf(theta)*radius);
   float hot=.487f+.69f*bump((t-.349f)*2.06f);
   V value=V(1,.581f,.202f)*((3.37f+1.09f*sinf(theta*42.f)+.58f*fold)*hot);
   value+=V(.56f,.398f,.193f)*bump((t-.439f)*2.82f);
   return b.pt(p,value);
  });
  rim(lamp-Y*.073f,.191f,.0061f,gilt,94);
  rim(lamp+Y*.188f,.114f,.0046f,gilt);
  ball(lamp+Y*.211f,{.019,.03,.019},gilt,.54f);
  // Beaded pull chain and cord.
  for(int i=0;i<24;i++)ball(lamp+V(.108f+.00067f*i*sinf(f*.21f),-.087f-.0071f*i,.071f),V(.0034f),gilt,.41f,8);
  ball(lamp+V(.108f+.0161f*sinf(f*.21f),-.263f,.071f),{.011,.026,.011},gilt,.49f);
 }
 void room(){
  box({.12,1.33,-1.854},{3.6,2.87,.17},oak);
  for(int j=0;j<12;j++){
   float x=(j-6)*.312f;
   box({x,1.38,-1.767},{.029f,2.74f,.038f},oak*.72f);
   box({x+.051f,1.33,-1.731},{.009f,2.63f,.008f},gilt,.18f);
  }
  for(float y:{1.69f,1.741f,2.073f})rod({-1.21f,y,-1.538f},{1.75f,y,-1.538f},.013f,gilt,.52f);
  for(int j=0;j<3;j++){
   V p={-.95f+.699f*j,1.93f,-1.545f};
   box(p,{.653f,.299f,.318f},j==1?oak:hide);
   for(int k:{-1,1})box(p+X*(k*.196f),{.031f,.308f,.335f},gilt*.61f);
  }
  // Upholstered banquette with a piped edge and pulled buttons.
  box({.38f,.697f,-.964f},{2.497f,.273f,1.356f},velvet);
  for(int k=0;k<14;k++){
   V p={-1.24f+.222f*k,1.211f,-1.182f};
   ball(p,{.155f,.61f,.137f},velvet*(.93f+.109f*cosf(k*7.83f)),.04f,29);
   rod(p+V(.109,.45,.092),p+V(.109,-.272,.092),.0051f,velvet*1.24f);
   for(int j=0;j<3;j++)ball(p+V(0,.281f-j*.179f,.118f),{.017,.018,.014},velvet*.31f,.21f,10);
  }
  box({.27f,1.752f,-1.138f},{3.63f,.21f,.178f},oak*.83f);
  rod({-1.19f,1.681f,-1.021f},{1.88f,1.681f,-1.021f},.0156f,gilt,.51f);
  box({.25f,.837f,-.659f},{2.33f,.082f,.902f},oak,.167f);
  rod({-1.093f,.847f,-.218f},{1.406f,.847f,-.218f},.011f,gilt,.54f);
  // A saddle-stitched overnight case.
  V p={.471f,.968f,-.665f};
  box(p,{1.007f,.187f,.537f},hide);
  for(int side:{-1,1}){
   V q=p+V(side*.327f,0,.0f);
   box(q,{.041f,.197f,.552f},oak,.107f);
   box(q+Z*.286f,{.06f,.055f,.014f},gilt,.481f);
   box(q+Z*.299f,{.038f,.019f,.007f},oak);
   for(int j:{-1,1})ball(p+V(.484f*side,.068f*j,.269f),{.026,.024,.013},gilt,.307f);
  }
  for(int i=0;i<89;i++){
   float x=.011f*(i-43.9f);
   for(int j:{-1,1})b.line(p+V(x,j*.081f,.27f),p+V(x+.006f,j*.081f,.27f),.001f,cream*.72f);
  }
  box(p+V(0,.023,.273f),{1.003f,.008f,.011f},oak,.063f);
  V q=p+Z*.277f;
  for(int j:{-1,1}){
   ball(q+X*(j*.107f),V(.017f),gilt,.531f);
   rod(q+X*(j*.107f),q+V(j*.083f,-.064f,.063f),.009f,oak);
  }
  rod(q+V(-.083f,-.064f,.063f),q+V(.083f,-.064f,.063f),.012f,oak,.21f);
  for(int i=0;i<4;i++){
   V u={-.643f+i*.016f,.903f+i*.047f,-.499f+i*.039f};
   box(u,{.39f,.048f,.291f},i%2==0?V(.046,.08,.131):hide*.67f);
   box(u,{.373f,.033f,.297f},V(.768f,.639f,.413f));
   box(u+X*.193f,{.013f,.043f,.291f},oak);
  }
  lighting();
 }
 V stripe(int part,V x,V n){
  if(part==4)return {1,.808,.572};
  float p=x.x*27.f+x.z*5.1f+x.y*3.17f;
  if(part==0)p=x.x*22.6f+x.y*5.2f+4*sinf(x.z*2);
  if(part==1)p=x.x*13.9f-x.z*4.2f+3.75f*abs(x.x);
  float pattern=sinf(p+1.69f*sinf(x.y*3.65f)+.721f*sinf(x.z*5.37f)+.46f*cosf(x.x*16+x.z*8.16f));
  float strength=part==1?.66f*S(.18f,.64f,x.y):.78f*S(-.53f,.39f,x.y);
  V gold=V(.812f,.293f,.047f);
  V coat=mix(gold,V(.197f,.039f,.006f),strength*S(.22f,.97f,pattern));
  float pale=part==1?S(.16f,-.53f,x.y):S(-.31f,-.992f,x.y);
  return mix(coat,V(.971f,.678f,.447f),pale);
 }
 // A short coat of individually directed hairs grows on each curved patch.
 void fur(V p,V e,int part,int count,float roll=0){
  V A=X.rz(roll),B=Y.rz(roll),C=Z;
  b.ball(p,A*e.x,B*e.y,C*e.z,[&](V q,V n){
   V w=q-p; V x={dot(w,A)/e.x,dot(w,B)/e.y,dot(w,C)/e.z};
   return light(q,n,stripe(part,x,n)*.69f);
  },51,37);
  RNG random{uint32_t(94217+831*part)};
  for(int k=0;k<count;k++){
   float y=random(-.977f,.99f),theta=TAU*random(),cs=sqrtf(1-y*y);
   V x={cs*cosf(theta),y,cs*sinf(theta)};
   V n=norm(A*(x.x/e.x)+B*(x.y/e.y)+C*(x.z/e.z));
   V q=p+A*(x.x*e.x)+B*(x.y*e.y)+C*(x.z*e.z);
   if(dot(n,norm(b.eye-q))<-.33f)continue;
   V tangent=part==1?norm(V(x.x,-.704f,.15f)):V(.641f,-.64f,.0f);
   tangent=norm(tangent-n*dot(tangent,n)+V(random(-.27,.27),random(-.24,.24),random(-.16,.16)));
   float size=part==1?.009f:.013f;
   float a=random(.47f,1.41f);
   V tip=q+(n*.546f+tangent*.819f)*size*a;
   V col=light(q,n,stripe(part,x,n)*random(.621f,1.153f));
   b.line(q,tip,random(.00061f,.00191f),col);
  }
 }
 void tabby(){
  float breath=.0026f*sinf(f*.071f);
  V cat={.549f,1.203f,-.675f};
  V head=cat+V(-.233f,-.001f+breath*.46f,.184f);
  fur(cat+Y*breath,{.291f,.171f+breath,.207f},0,77000);
  fur(cat+V(.143f,-.025f,.103f),{.205f,.142f,.162f},2,28361);
  // Striped tail curls around the paws.
  V last;
  for(int k=0;k<=47;k++){
   float u=k/47.f;
   V q=cat+V(.313f-.431f*powf(u,1.27f),-.093f-.008f*sinf(PI*u),.061f+.259f*sinf(u*1.91f));
   float rad=.046f+.017f*sinf(PI*u)-.021f*u*u;
   V color=mix(V(.847,.299,.058),V(.21,.04,.011),S(-.01,.76,cosf(u*42)));
   if(k)rod(last,q,rad,color,.018f);
   ball(q,V(rad),color,.0061f,12);
   last=q;
  }
  for(int j:{-1,1}){
   V paw=head+V(-.028f+.061f*j,-.106f,.053f);
   fur(paw,{.079f,.036f,.059f},4,5017,.05f*j);
  }
  fur(head,{.134f,.117f,.114f},1,38511,-.062f);
  for(int side:{-1,1}){
   float twitch=(side==1?.063f:.008f)*bump((f-76.f)/3.9f)*side;
   V ear=head+V(.092f*side,.057f,.033f);
   V peak=ear+V(.037f*side+twitch,.127f-.029f*(side<0)-abs(twitch)*.64f,.006f);
   b.mesh(32,29,[&](float u,float v){
    float z=TAU*u;
    V q=mix(ear,peak,v)+V(.059f*cosf(z),0,.044f*sinf(z))*powf(1-v,.696f);
    V n=norm(V(cosf(z),.53f,sinf(z)));
    V c=sinf(z)>.57f?V(.403f,.068f,.036f):V(.863f,.384f,.091f);
    return b.pt(q,light(q,n,c));
   });
   RNG edge{uint32_t(710+side)};
   for(int i=0;i<352;i++){
    float u=edge(0.f,1.f),theta=edge(.15f,2.99f);
    V q=mix(ear,peak,u)+V(.059f*cosf(theta),0,.044f*sinf(theta))*powf(1-u,.696f);
    V z=q+V(edge(-.006,.006),edge(.001f,.011f),edge(.001f,.004f));
    b.line(q,z,.00072f,light(q,norm(q-ear),V(.701f,.227f,.048f)));
   }
   V eye=head+V(.061f*side-.0082f,.002f,.1047f);
   V l;
   for(int i=0;i<=16;i++){
    float t=i/16.f;
    V q=eye+V((t-.5f)*.063f,-.0074f*sinf(t*PI)+side*.014f*(t-.5f),.0153f-.021f*side*(t-.5f));
    if(i)b.line(l,q,.0037f,V(.0021f));
    l=q;
   }
   V muzzle=head+V(.028f*side-.002f,-.031f,.113f);
   ball(muzzle,{.043,.029,.023},V(.94,.691f,.419f),.003f);
   for(int j=0;j<8;j++){
    V last=muzzle+V(.011f*side,-.012f+.002f*j,.019f);
    for(int i=1;i<9;i++){
     float u=i*.125f;
     V q=muzzle+V((.011f+u*.11f)*side,-.008f-.024f*u*u+(j-3.5f)*(.0029f+.0067f*u),.019f+.026f*u);
     b.line(last,q,.00051f,V(.917,.634,.326)*2.73f);
     last=q;
    }
   }
  }
  ball(head+V(-.0024f,-.019f,.137f),{.017f,.011f,.0082f},V(.158f,.041f,.027f),.02f);
  b.line(head+V(-.002f,-.025f,.138f),head+V(.002f,-.039f,.134f),.0015f,V(.023f,.008f,.003f));
 }
 void run(){
  fill(b.c.begin(),b.c.end(),V(.008,.011,.013));
  fill(b.depth.begin(),b.depth.end(),1e6f);
  room();tabby();
 }
};
