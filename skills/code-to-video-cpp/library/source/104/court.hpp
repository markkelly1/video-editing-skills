#pragma once
// Four congruent tiled roofs. Only the complementary footprints reveal the sunken cistern.
namespace myrtle {
constexpr float a=2.381f,b=3.939f,S=a+b,R=S*.5f;
constexpr int WATERCOURT=147,LIMESTONE=148,BASIN=149,ROOF=150,LEAVES=151;
V stone=rgb(0xe9c287),milk=rgb(0xffe0a4),blue=rgb(0x0e506a),indigo=rgb(0x123458),amber=rgb(0xef731e),rust=rgb(0xb84622),navy=rgb(0x101e38),bronze=rgb(0xc9812d),green=rgb(0x1b5950);
V shader(Stage& d,int m,V p,V n,V eye,V col,V uv,int x,int y,float z){
   float sh=d.shade(p,n);
   float nd=sat(dot(d.lamp,n));
   float ao=d.ao(x,y,n,z);
   float far=s(d.fogStart,d.fogEnd,z-d.focus)*d.fogAmount;
   float space=s(-1.1f,.28f,p.y);
   float l=sh*nd;
   if(m==WATERCOURT||m==BASIN){
      float t=d.frame*.025f;
      float w=noise2(p.x*5.82f+.29f*t,p.z*5.17f-.46f*t);
      float b=noise2(p.x*6.26f-.18f*t,p.z*8.113f+.21f*t);
      float wave=s(.248f,.031f,abs(w+.193f*b));
      float glint=pow16(sat(.43f*noise2(p.x*17-t,p.z*39)+.761f*b+.421f*w));
      if(m==BASIN){
        float v=(1+.14f*b+.19f*w);
        return mix(rgb(0x06182c),rgb(0x0c4561),l*.66f+.108f)*v+rgb(0x347a85)*(wave*.151f+glint*.186f);
      }
      V cyc=mix(rgb(0x008d92),rgb(0x86dcc4),sat(.37f+.26f*b+.29f*w));
      return cyc*(.54f+.463f*l)+v(75,99,68)*(wave*.587f+glint);
   }
   float bump=noise2(uv.x*41+uv.y*29,uv.z*47-uv.y*24);
   float crumb=noise2(uv.x*9.1f-uv.y*6.8f,uv.z*9.7f+uv.y*12.1f);
   col=col*(.98f+.061f*bump+.074f*crumb);
   if(m==LEAVES){
      return col*(.63f+.32f*sh+.4f*nd+.1f*crumb)+v(8,9,2);
   }
   if(m==ROOF){
      float wide=.89f+.114f*noise2(uv.x*11,uv.z*21);
      col=col*wide;
   }
   V light=mix(v(.354f,.47f,.597f),v(1.256f,1.073f,.872f),s(0,1,l));
   V c=col*light*(.681f+.34f*ao);
   if(!control&&p.y<.111f&&abs(p.x)<R+.044f&&abs(p.z)<R+.044f){
      c=mix(rgb(0x091c31),c,.216f+.606f*space);
   }
   return mix(c,d.fogColour,far);
}
void cypress(Rig r,int seed,float height){
 r.cyl(WOOD,O,Y*(.59f*height),.077f,bronze,9,.048f);
 for(int j=0;j<8;j++){
   float u=j/8.f,h=(.121f+.159f*rnd(seed*174+j*91+17))*height;
   float w=(.296f+.058f*bipolar(seed*231+j*61+13))*(1-.596f*u);
   V p=v(.031f*bipolar(seed+j),(.24f+.642f*u)*height,.03f*bipolar(seed-j));
   r.orb(LEAVES,p,v(w,h,w),mix(rgb(0x03332b),rgb(0x61862d),u*.46f+.131f*rnd(113*seed+j)),12,.23f);
   for(int k=0;k<8;k++){
      V c=p+xz(k*.785398f)*(.771f*w);
      V radius=v(w*.401f,h*.418f,w*.458f);
      V tint=mix(rgb(0x0b4534),rgb(0x83a23d),rnd(seed*321+k*49+j*74)*.477f);
      r.orb(LEAVES,c,radius,tint,7,.164f);
   }
 }
}
void capital(Rig q,float h){
 q.lathe(LIMESTONE,O,{{.226f,.018f},{.221f,.131f},{.162f,.173f},{.141f,.233f},{.123f,h-.26f},{.182f,h-.188f},{.197f,h-.135f},{.209f,h-.109f}},stone,12);
 q.box(LIMESTONE,Y*(h-.053f),v(.477f,.132f,.478f),milk,.024f);
 q.sweep(PAINT,Y*(h-.189f),X,Z,.173f,.021f,blue,12,5);
 q.box(WOOD,Y*.012f,v(.518f,.161f,.491f),stone,.033f);
}
void grounds(Rig g){
 // Dark pool at the bottom of the square. The control replaces it with pavement at grade.
 g.box(control?LIMESTONE:BASIN,v(0,control?-.071f:-1.603f),v(S+.26f,.131f,S+.26f),milk);
 for(int i=0;i<4;i++){
   Rig h=g.at(O,ry(i*pi*.5f));
   h.box(LIMESTONE,v(0,-.784f,-R-.149f),v(S+.592f,1.615f,.298f),stone,.028f);
   h.box(LIMESTONE,v(0,.122f,-R-.126f),v(S+.211f,.211f,.248f),milk,.029f);
   h.box(MATTE,v(0,.006f,-R-.031f),v(S,.096f,.051f),blue);
   h.box(MATTE,v(0,.011f,-R-.264f),v(S+.58f,.041f,.079f),blue);
   h.box(PAINT,v(0,-.131f,-R-.786f),v(S+2.261f,.261f,.981f),stone);
   for(int j=0;j<27;j++){
      float u=(j+.5f)/27;
      V p=v((2*u-1)*(R+.112f),.21f,-R-.13f);
      h.box(LIMESTONE,p,v((S+.224f)/27-.006f,.061f,.241f),stone*(.871f+.181f*rnd(i*71+j*17+3)),.008f);
      if(j%3==1)h.box(MATTE,p+Y*.033f,v(.109f,.013f,.109f),blue,0,ry(pi*.25f));
   }
   for(int j=0;j<15;j++){
      float x=(j-7)*(2*R/15);
      h.box(LIMESTONE,v(x,.01f,-R-.608f),v(2*R/15-.009f,.074f,.538f),stone*(.926f+.128f*rnd(i*8+j*33)),.008f);
      if(!control){
        h.box(LIMESTONE,v(x,-.71f,-R+.044f),v(.119f,1.39f,.101f),rgb(0x8e786a),.013f);
        h.box(MATTE,v(x,-.472f,-R+.122f),v(.167f,.113f,.078f),navy);
      }
   }
   if(!control)h.box(MATTE,v(0,-.459f,-R+.042f),v(S,.068f,.082f),rgb(0x234458));
 }
 // Courtyard terraces, clipped trees and long reflecting pools.
 for(int side:{-1,1}){
   g.box(LIMESTONE,v(0,-.72f,side*8.68f),v(21,.921f,6.48f),stone);
   for(int i=-6;i<=6;i++){
      g.box(LIMESTONE,v(i*.698f,-.211f,side*6.47f),v(.686f,.149f,1.27f),stone*(.829f+.21f*rnd(529*i+11)),.019f);
      g.box(MATTE,v(i*.698f,-.127f,side*6.424f),v(.348f,.027f,.349f),blue,0,ry(pi*.25f));
   }
 }
 for(int sign:{-1,1}){
   Rig r=g.at(O,ry(sign<0?pi:0));
   r.box(LIMESTONE,v(6.326f,-.178f),v(5.8f,.242f,16.38f),stone);
   r.box(WATERCOURT,v(4.621f,.011f),v(1.33f,.107f,5.996f),blue);
   for(float x:{3.901f,5.341f}){
     r.box(LIMESTONE,v(x,.062f),v(.141f,.131f,6.217f),milk,.024f);
     r.box(MATTE,v(x,.144f),v(.057f,.048f,6.217f),blue);
   }
   for(float z:{-3.04f,3.04f})r.box(LIMESTONE,v(4.621f,.101f,z),v(1.54f,.147f,.149f),milk,.031f);
   for(int j=-2;j<=2;j++){
      V center=v(4.628f,.07f,j*1.324f);
      r.lathe(LIMESTONE,center,{{.19f,0},{.186f,.149f},{.15f,.168f},{.161f,.291f},{.271f,.348f},{.293f,.38f},{.232f,.402f}},stone,18);
      r.cyl(WATERCOURT,center+Y*.368f,center+Y*.391f,.232f,blue,18);
      r.cyl(BRASS,center+Y*.381f,center+Y*.467f,.061f,bronze,10);
      // Fountain drops follow a family of parabolic arcs.
      for(int k=0;k<6;k++){
         float angle=(k+.117f*j)*tau/6;
         auto drop=[&](float u){return center+xz(angle)*(.51f*u)+Y*(.449f+.991f*u-1.396f*u*u);};
         r.hose(GLAZE,11,4,[&](float t){return drop(t*.574f);},.012f,rgb(0xb8f6ed),Z,.008f);
         for(int l=0;l<5;l++){
           float t=.531f+.469f*frac(g.d.frame*.076f+.214f*l+.211f*k);
           r.orb(PAINT,drop(t),v(.016f,.022f,.016f),rgb(0xc6f2e3),5);
         }
      }
   }
   for(int j=-8;j<=8;j++){
       float z=j*.669f;
       for(int k=0;k<4;k++){
         V p=v(5.741f+k*.632f,-.027f,z);
         r.box(LIMESTONE,p,v(.617f,.061f,.656f),stone*(.86f+.147f*rnd(j*912+k)),.015f);
       }
   }
   for(int k=-3;k<=3;k++){
      Rig q=r.at(v(5.936f,.022f,1.351f*k));
      q.lathe(LIMESTONE,O,{{.232f,0},{.311f,.407f},{.37f,.428f},{.368f,.512f},{.299f,.532f},{.28f,.423f}},rust,15);
      q.sweep(MATTE,Y*.331f,X,Z,.301f,.029f,blue,16);
      cypress(q.at(Y*.391f),k*731+sign,1.527f+.479f*rnd(k*71+sign));
   }
   for(int j=-5;j<=5;j++){
      float z=j*1.553f;
      Rig col=r.at(v(6.84f,0,z));
      capital(col,1.519f);
      for(int k=0;k<17;k++){
        float a=k*pi/17,b=(k+1)*pi/17;
        V p=v(0,1.507f,.775f);
        auto at=[&](float x){return p+v(0,.573f*sinf(x),.77f*cosf(x));};
        col.beam(LIMESTONE,at(a),at(b),.161f,.412f,k%2?stone:milk,X);
      }
   }
   r.box(LIMESTONE,v(7.21f,2.192f),v(1.143f,.201f,18),stone,.029f);
   r.box(ROOF,v(7.194f,2.335f),v(1.311f,.127f,18),rust,.029f);
   for(int i=-9;i<=9;i++){
      Rig h=r.at(v(i*.64f,.059f,3.791f));
      h.box(LIMESTONE,O,v(.627f,.123f,.721f),stone,.014f);
      h.box(MATTE,Y*.062f,v(.249f,.009f,.249f),blue,0,ry(pi*.25f));
      h.box(LIMESTONE,Y*.073f,v(.166f,.017f,.166f),milk,0,ry(pi*.25f));
   }
   r.box(LIMESTONE,v(0,-.448f,5.1f),v(25,.545f,2.411f),stone,.039f);
   for(int i=0;i<6;i++)r.box(LIMESTONE,v(0,-.062f-.067f*i,4.068f+.147f*i),v(12,.169f,.15f),milk,.011f);
 }
}
void roof(Rig g,float f,int index){
   // Positive x and z are the two legs of every roof.
   V A=O,B=X*a,C=Z*b;
   float height=control?.026f:1.429f;
   V head=Y*.211f;
   g.tri(LIMESTONE,A+head,B+head,C+head,stone);
   g.tri(MATTE,A-Y*height,B-Y*height,C-Y*height,navy);
   V roof=mix(rgb(0xc64a22),rgb(0xe36626),index*.233f);
   for(auto [x,y]:{pair{A,B},pair{B,C},pair{C,A}}){
      V along=norm(y-x);
      V inward=norm(cross(along,Y));
      g.quad(LIMESTONE,x-Y*height,y-Y*height,y+head,x+head,rgb(0xc89b69));
      if(!control){
       for(float h:{-.136f,-.523f,-1.129f})
          g.beam(MATTE,x+Y*h,y+Y*h,.041f,.051f,h==-.523f?bronze:blue,Y,.006f);
       int count=int(len(x-y)/.38f);
       for(int k=0;k<count;k++){
          V c=mix(x,y,(k+.5f)/count);
          V p=c-Y*.797f;
          g.beam(MATTE,p-along*.131f,p+along*.131f,.803f,.021f,navy,inward);
          g.rod(MATTE,p+Y*.391f-inward*.014f,p+Y*.391f+inward*.014f,.131f,navy,12);
          g.box(LIMESTONE,c-Y*.24f,v(.112f,.111f,.081f),milk);
       }
      }
      g.beam(MATTE,x+Y*.097f,y+Y*.097f,.066f,.077f,blue,Y,.009f);
      g.beam(LIMESTONE,x+Y*.233f,y+Y*.233f,.082f,.152f,milk,Y,.018f);
   }
   // Raise the two short eaves into a hip. All tile rows are trimmed by the actual hypotenuse.
   auto tile=[&](float x,float z){
      float e=1-x/a-z/b;
      return v(x,.283f+.31f*min({x/a,z/b,e}),z);
   };
   int rows=16,cols=16;
   for(int j=0;j<rows;j++)for(int i=0;i<cols-j;i++){
       int seed=j*827+i+index*791;
       V hue=roof*(.873f+.281f*rnd(seed));
       constexpr float pad=.112f;
       float sx=(a-3*pad)/cols,sz=(b-3*pad)/rows;
       g.d.grid(ROOF,5,2,[&](float u,float t){
          float U=i+u,VV=j+t;
          float x=pad+sx*U,z=pad+sz*min(float(rows)-U,VV);
          V q=tile(x,z)+Y*(.039f*sin(pi*u)+.013f*t);
          return Vertex{g(q),hue*(.884f+.129f*sinf(pi*u)),q};
       });
   }
   V e=v(.061f,.288f,.061f),d=v(a-.123f,.288f,.069f),c=v(.061f,.288f,b-.122f);
   for(auto [x,y]:{pair{e,d},pair{d,c},pair{c,e}}){
      g.cyl(PAINT,x,y,.044f,blue,9);
      g.rod(MATTE,x+Y*.029f,y+Y*.029f,.017f,stone);
   }
   V apex=v(.311f,.344f,.311f);
   g.box(MATTE,apex,v(.342f,.058f,.341f),blue,.018f,ry(pi*.25f));
   g.box(LIMESTONE,apex+Y*.062f,v(.249f,.103f,.249f),milk,.015f,ry(pi*.25f));
   g.orb(BRASS,apex+Y*.133f,v(.119f,.14f,.119f),bronze,16);
}
}
void court(Stage& d){
 using namespace myrtle;
 float f=d.frame;
 float move=s(39,98,f),lift=s(12,41,f)*s(125,97,f);
 float sky=s(24,73,f),settle=s(96,143,f);
 float yaw=-.18f+.253f*move-.065f*settle;
 V target=v(-.13f+.216f*move,.174f+.49f*lift,0);
 float pitch=.41f+.178f*sky-.419f*settle;
 V eye=target+Y*(13.07f*cosf(pitch))+v(sin(yaw),0,cos(yaw))*(13.07f*sinf(pitch));
 float width=13.912f+1.232f*s(3,48,f)-1.947f*s(71,142,f);
 d.view(eye,target,width,v(.22f,.211f+lift*.581f,.041f),12.43f,-.019f+.072f*move-.056f*settle);
 d.keep=1.298f;d.sun(v(-.842f,1,.396f),target,16.1f);
 d.sky=rgb(0xb8dcff);d.ground=rgb(0xf7ac6d);d.fogColour=rgb(0xffd291);
 d.key={1.257f,1.033f,.797f};d.ambient=.372f;d.fill=.146f;d.edge={.192f,.54f,.784f};
 d.grain=1.41f;d.fogStart=2.21f;d.fogEnd=11;d.fogAmount=.183f;
 d.bloom=.081f;d.vignette=.516f;d.softness=.043f;d.exposure=.974f;d.aoStrength=1.143f;
 d.method=shader;
 Rig r{d};
 grounds(r);
 V points[]={v(-R,0,-R),v(R,0,-R+b*s(41,89,f)),v(R-b*move,2.105f*lift,R-a*move),v(-R+a*s(46,94,f),0,R)};
 for(int i=0;i<4;i++)roof(r.at(points[i],ry(-i*pi*.5f)),f,i);
}
