#pragma once
namespace song{
const V coral=rgb(0xed4335),red=rgb(0xbe2634),oxy=rgb(0x7e1631),indigo=rgb(0x142642),
 blue=rgb(0x225573),blue2=rgb(0x378f9a),ivory=rgb(0xfbe6c4),blush=rgb(0xed855d),
 yellow=rgb(0xf9a826),ginger=rgb(0xd16a22),wire=rgb(0x923f23);
struct Act{
 float f,call,wind,release,pluck,watch,kick,flight,wingbeat,land,recover,down,sleep,blink;
 float yaw,tilt,pitch,lift,tuck,flap;
 V sole,b,h;
 M body,head,feet;
 Act(float frame):f(frame){
    call=pulse(3,8,11,15,f)+pulse(16,20,23,27,f);
    wind=pulse(23,31,32,37,f);
    release=bell((f-39)/3.6f);
    pluck=bell((f-50)/4.1f);
    watch=pulse(35,47,57,68,f);
    kick=bell((f-57)/3.9f);
    flight=pulse(55,65,82,94,f);
    wingbeat=flight*sinf((f-59)*tau/12);
    land=bell((f-88)/3.4f);
    recover=bell((f-96)/4.2f);
    down=s(98,142,f);sleep=s(118,138,f);
    blink=max({bell((f-14)/1.62f),bell((f-36)/2.04f),bell((f-56)/1.55f),
       bell((f-88)/2.24f),bell((f-110)/2.3f),.76f*pulse(112,117,118,125,f),s(121,135,f)});
    float leap=s(57,74,f),fall=s(62,87,f);
    Swing sw(f);
    float air=s(58,67,f),swing=s(77,84,f);
    V home{cx+.236f,sill,-.798f};
    // Aim the flight at the future contact position. Once the toes close they follow the rail.
    Swing landing(max(f,84.f));
    V target=landing.perch+landing.R.y*.066f;
    V path=home+V{1.127f*leap-.441f*s(72,85,f),.359f*air-3.01f*fall+.138f*bell((f-80)/3.5f)+.055f*wingbeat,1.018f*s(59,73,f)};
    sole=mix(path,target,swing);
    feet=rz((.105f*wingbeat+.134f*flight)*(1-swing)+sw.angle*swing);
    float turn=s(72,84,f);
    float balance=sw.angle*turn;
    yaw=1.08f-.17f*call-.105f*wind-.08f*watch-.48f*flight-.349f*turn+.089f*recover-.15f*sleep;
    tilt=balance*.48f+.064f*call+.14f*release-.071f*watch-.076f*pluck+.082f*flight+.139f*land-.051f*recover;
    pitch=-.065f*call-.066f*wind-.137f*release+.203f*watch+.113f*pluck+.096f*kick-.179f*flight+.169f*land+.109f*down;
    lift=.743f+.079f*call-.081f*wind+.046f*release-.121f*kick+.093f*flight-.185f*land+.074f*recover-.146f*down;
    tuck=-.11f*land-.046f*down+.01f*wingbeat;
    flap=.084f*call+.134f*watch+.31f*kick+1.01f*flight+.784f*wingbeat+.147f*recover;
    body=rz(tilt)*ry(yaw)*rx(pitch);
    b=sole+rz(balance*.65f)*V{.037f*watch+.147f*pluck,lift,0};
    h=b+body*V{0,.57f+.118f*call+.054f*watch-.111f*land-.199f*down+.027f*wingbeat,.211f+.062f*watch+.042f*down};
    head=rz(.59f*tilt+.074f*sinf(f*.17f)*(1-sleep)+.199f*release-.14f*watch-.192f*land+.207f*recover-.154f*down)
        *ry(.948f-.172f*call-.203f*wind+.35f*watch-.52f*flight+.157f*recover-.316f*turn+.244f*down)
        *rx(-.188f*call+.29f*wind-.186f*release+.493f*watch*s(44,53,f)+.27f*pluck*s(43,52,f)+.091f*wingbeat+.158f*flight+.291f*bell((f-75)/6.1f)+.259f*land-.083f*recover+.437f*down);
 }
};
void bill(Stage& d,const Act& a){
 M H=a.head;
 float open=.012f+.36f*a.call+.267f*a.release+.064f*a.watch+.197f*a.flight+.102f*a.recover;
 if(open>.026f){
   // Recessed throat and a sliver of carved tongue at the hinge.
   d.ell(MATTE,a.h+H*V{0,-.079f-open*.045f,.524f},{.129f,.154f*open,.043f},rgb(0x5a1721),H,24);
   d.ell(WOOD,a.h+H*V{0,-.087f-open*.083f,.57f},{.068f,.046f*open,.076f},blush,H*rx(open*.74f),19);
 }
 for(int j:{-1,1}){
   V base=a.h+H*V{0,-.075f+.004f*j,.396f};
   M B=H*rx(-j*open*(j<0?.81f:.39f));
   float l=j>0?.502f:.421f;
   d.grid(WOOD,40,25,[&](float u,float v){
     float t=tau*u,w=powf(max(.00001f,1-v),.72f)*(.153f+.061f*sqrtf(v)),y=sinf(t);
     V p{w*cosf(t),j*w*(y<0?.018f:.704f)*y-.063f*sq(v*l/.502f),v*l};
     return Vertex{base+B*p,(j>0?yellow:ginger)*(y<0?.611f:1.f),p};
   },true);
   if(j>0)for(int k:{-1,1})d.ell(WOOD,base+B*V{.086f*k,.073f,.146f},{.019f,.011f,.038f},bronze,B*rz(-k*.41f),12);
 }
}
void face(Stage& d,const Act& a){
 M H=a.head;V h=a.h;
 auto P=[&](float x,float y,float z){return h+H*V{x,y,z};};
 d.globe(FELT,78,44,[&](V q,float u,float v){
   V p{q.x*(.52f-.023f*q.y),.492f*q.y,.518f*q.z};
   float e=noise(p*8),mask=q.z+.439f*abs(q.x)-.57f*sq(q.y+.21f)+.023f*e;
   V c=mix(red,coral,.64f+.33f*q.y);
   c=mix(c,ivory,s(.477f,.526f,mask)*s(.586f,.491f,q.y));
   return Vertex{h+H*(p*(1+.022f*e)),c,p};});
 for(int j:{-1,1}){
    M D=H*ry(j*.744f)*rx(-.077f);
    V o=P(j*.349f,.052f,.378f);
    float open=1-a.blink;
    // The velvet eye is set into a small pressed socket. A stitched line closes over it.
    d.ell(COAT,o,{.173f,.172f,.044f},cream,D,29,.038f);
    if(open>.008f){
      V e=o+D.z*.034f;
      d.ell(WOOD,e,{.111f,.116f*open,.031f*sqrtf(open)},bronze,D,26);
      d.ell(EYE,e+D.z*.021f,{.1f,.105f*open,.043f*sqrtf(open)},rgb(0x0e0c1a),D,28);
      d.ell(BRIGHT,e+D*V{-.032f,.042f*open,.021f+.039f*sqrtf(open)},V{.019f,.021f*open,.011f},{316,272,196},D,12);
    }
    d.tube(COAT,15,9,[&](float u){float x=2*u-1;
      return o+D*V{.12f*x,.109f*sinf(u*pi)*open-.038f*sinf(u*pi)*a.blink,.067f-.027f*x*x};
    },indigo,.014f);
    d.loft(FELT,14,8,[&](float u){
       float t=2*u-1,raise=.032f*a.watch+.045f*a.release-.046f*a.sleep;
       return Vertex{o+D*V{.131f*t,.192f+.022f*sinf(pi*u)+raise+.026f*j*t*a.watch,-.021f-.023f*t*t-raise*.4f},oxy,gray(.022f*sqrtf(max(.002f,sinf(pi*u))))};});
    V cheek=P(j*.395f,-.137f,.302f);
    M C=H*ry(j*.916f)*rx(.263f);
    d.ell(FELT,cheek,{.133f,.083f,.041f},blush,C,24,.077f);
    for(int k=-1;k<=1;k++){
      V t=cheek+C*V{k*.057f,.007f,.033f};
      d.bar(COAT,t-C*V{.006f,.013f,0},t+C*V{.003f,.021f,.005f},.008f,cream,7);
    }
 }
 bill(d,a);
 // Crested curls stay combed backwards, then yield to the swing.
 float late=.068f*sinf(.28f*a.f)+.218f*a.land-.136f*a.recover+.142f*a.sleep;
 for(int k=-1;k<=1;k++){
   V root=P(.123f*k,.339f,-.077f);
   M C=H*rz(-.219f*k)*rx(late-.124f*k);
   float n=1-.154f*abs(k);
   d.loft(FLUFF,21,12,[&](float u){
     V p=bez(V{},V{0,.305f,-.071f},V{.024f,.393f,-.301f},V{0,.316f,-.55f},u)*n;
     float r=.086f*(1+.31f*sinf(u*pi))*sqrtf(max(.0001f,1-u));
     return Vertex{root+C*p,k?red:coral,V{r,r*.72f,0}};},C.x);
   if(k==0){
    d.tube(FLUFF,24,7,[&](float u){
     return root+C*bez(V{0,.34f,-.267f},V{.036f,.494f,-.49f},V{0,.299f,-.614f},V{0,.287f,-.516f},u);
    },coral,.017f,.004f,C.x);
   }
 }
}
void pinion(Stage& d,V root,M R,V tip,float width,float depth,V colour,float trim){
 d.loft(FELT,28,14,[&](float u){
   V p=tip*u+V{0,.039f*sinf(pi*u),0};
   float r=powf(max(.0001f,sinf(u*pi)),.52f)*(1+.25f*u);
   V c=mix(colour,ivory,trim*s(.714f,.749f,u)*s(.839f,.796f,u));
   return Vertex{root+R*p,c,{width*r,depth*r,0}};
 },R.y);
}
void wings(Stage& d,const Act& a){
 M B=a.body;
 V tail=a.b+B*V{0,-.125f,-.392f};
 M T=B*rx(.279f-.134f*a.watch+.176f*a.flight+.128f*a.wingbeat+.179f*a.land-.079f*a.sleep);
 for(int i=-2;i<=2;i++){
   M L=T*ry(i*(.165f+.099f*a.flight));
   V end{0,-.043f*abs(i),-1.201f+.096f*abs(i)};
   pinion(d,tail+L.y*(.03f*(2-abs(i))),L,end,.128f,.074f,i&1?blue:indigo,1);
 }
 for(int j:{-1,1}){
   V start=a.b+B*V{j*.419f,.139f,.072f};
   M Q=B*rz(j*(a.flap+.065f))*rx(.119f-.101f*a.flight);
   for(int i=0;i<5;i++){
     V root=start+Q*V{.067f*j,.061f-.065f*i,-.066f};
     float factor=1-.046f*i;
     V tip{j*(.179f+.02f*i),-.409f-.011f*i-.53f*a.flight,-.858f*factor+.109f*i+.13f*i*a.flight};
     d.loft(FELT,24,13,[&](float u){
        V p=tip*u+V{j*.092f*sinf(pi*u),.042f*sinf(pi*u),0};
        float r=powf(max(.0001f,sinf(u*pi)),.47f);
        V c=mix(i%2?blue:indigo,i%2?aqua:cream,s(.691f,.732f,u)*s(.836f,.798f,u));
        return Vertex{root+Q*p,c,{.122f*r,.066f*r,0}};
     },Q.x);
   }
   d.ell(FELT,start+Q*V{.045f*j,-.171f,-.075f},{.144f,.312f,.39f},blue,Q*rx(-.26f),34,.034f);
   for(int k=0;k<3;k++){
      V o=start+Q*V{.14f*j,-.232f-.051f*k,.064f-.13f*k};
      d.ell(COAT,o,{.043f,.116f,.082f},blue2,Q*rx(.644f),19,.035f);
   }
 }
}
void feet(Stage& d,const Act& a){
 float grip=s(79,84,a.f),leap=pulse(56,62,72,84,a.f);
 M G=a.feet;
 for(int j:{-1,1}){
   float stag=j*(.104f*leap+.109f*(1-grip));
   V p=a.sole+G*V{j*.189f,.034f+.046f*leap*(1+j),stag};
   V upper=a.b+a.body*V{j*.227f,-.301f,-.021f};
   V knee=mix(upper,p,.684f)+G*V{-.037f-.076f*leap,.039f,-.08f-.079f*a.down};
   d.lens(FELT,upper+Y*.071f,knee+Y*.029f,.115f,.117f,red,G.z,.47f,14,-.43f);
   d.bar(WOOD,upper,knee,.051f,ginger,12,.034f);
   d.ell(WOOD,knee,gray(.041f),ginger,{},12);
   d.bar(WOOD,knee,p,.036f,ginger,12,.029f);
   M D=G*ry(.921f*(1-grip)-.29f*j*grip+.129f*a.flight)*rx(.463f*leap);
   d.ell(WOOD,p,{.086f,.042f,.079f},yellow,D,18);
   for(int k=-1;k<=1;k++){
      V x=p+D*V{.043f*k,.001f,.024f};
      V y=p+D*V{.083f*k,.023f,.119f-.014f*abs(k)};
      V z=p+D*V{.092f*k,-.024f-.124f*grip,.156f-.017f*abs(k)-.089f*grip};
      d.tube(WOOD,12,8,[&](float u){return bez(x,y,z,u);},yellow,.028f,.016f);
      d.ell(WOOD,z,gray(.016f),ginger,D,10);
   }
   d.stroke(WOOD,p,p-D.z*.074f,p-D.z*.097f,p-D.z*.077f-D.y*(.013f+.103f*grip),yellow,.028f,.015f);
 }
}
void puppet(Stage& d,const Act& a){
 d.squish=.532f*a.land+.247f*a.down;
 feet(d,a);
 M B=a.body;
 d.globe(FELT,82,49,[&](V q,float u,float v){
   float w=1-.159f*q.y;
   V p{q.x*.544f*w,q.y*(.589f+a.tuck),q.z*.618f*w};
   float n=noise(p*7),band=q.z+.254f*abs(q.x)-.502f*q.y+.032f*n;
   V c=mix(oxy,coral,.639f+.243f*q.y);
   float breast=s(.632f,.706f,band);
   float feather=s(.84f,.95f,cosf(22*q.y+.34f*cosf(14*q.x)));
   V bib=mix(ivory,indigo,.786f*feather*s(.38f,.172f,q.y)*s(-.83f,-.621f,q.y));
   c=mix(c,bib,breast);
   return Vertex{a.b+B*(p*(1+.023f*n)),c,p};
 });
 wings(d,a);
 face(d,a);
}
}
