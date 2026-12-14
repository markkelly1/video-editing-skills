#pragma once
// A. A cutaway on rails. Compression is prescribed at a platen and propagated through a connected foil core.
namespace crushfilm {
V ink=rgb(0x07172a),teal=rgb(0x14637a),blue=rgb(0x074058),milk=tint(0xfff0ce,.92f),orange=rgb(0xff5e12),lemon=rgb(0xffc22f),steel=rgb(0xbfc4c2),navy=rgb(0x102a3b);
void range(Rig g){
 // Service trench and two precision tracks
 g.box(GRAPHITE,v(-9,-.81f,-1),v(44,.3f,13),rgb(0x475464));
 for(float z:{-.69f,.69f}){
   g.box(STEEL,v(-9,-.065f,z),v(42,.13f,.275f),steel,.023f);
   g.box(PAINT,v(-9,-.278f,z),v(42,.32f,.19f),blue,.02f);
   g.box(PLATE,v(-9,-.441f,z),v(42,.061f,.31f),steel);
 }
 for(int i=-28;i<=3;i++){
   float x=i*.82f;
   g.box(PAINT,v(x,-.575f,.09f),v(.27f,.21f,2.42f),navy,.018f);
   for(float z:{-.43f,.996f})g.bolt(v(x,-.47f,z),.053f,steel,Y);
 }
 // Workshop with a glazed clerestory, hot lamps in cast pendants, tool cages and service hoses
 g.box(WALL,v(-9,2.9f,-8.8f),v(52,12,.3f),rgb(0x2b4d69));
 g.box(PAINT,v(-8,.67f,-3.8f),v(44,.94f,.46f),rgb(0x263c52));
 for(int row=0;row<2;row++){
  for(int i=-12;i<5;i++){
   float x=2.64f*i+(row?.32f:0);
   g.box(LIGHT,v(x,3.3f+1.81f*row,-8.6f),v(2.48f,1.67f,.075f),tint(0xa4d7ea,1.1f+.34f*rnd(i*5+row)));
   for(int j=-2;j<=2;j++)g.box(WALL,v(x+.451f*j,3.3f+1.81f*row,-8.5f),v(.031f,1.68f,.075f),rgb(0x607d85));
   g.box(WALL,v(x,3.59f+1.81f*row,-8.5f),v(2.51f,.064f,.075f),rgb(0x405e6d));
  }
 }
 for(int i=-10;i<4;i++){
   float x=i*3.17f;
   g.box(WALL,v(x,2.8f,-6.7f),v(.34f,9,.21f),navy);
   g.beam(WALL,v(x,1.9f,-6.5f),v(x+2.82f,6,-6.5f),.11f,.12f,rgb(0x294254));
   for(int j=0;j<2;j++)g.box(WALL,v(x+.15f,2.7f,-6.3f),v(.055f,8,.095f),teal*(j+1.f));
   g.box(WALL,v(x,1.1f,-4.7f),v(2.76f,1.97f,.55f),rgb(0x103048));
   g.box(LIGHT,v(x,1.82f,-4.36f),v(2.4f,.082f,.08f),tint(0xf8a749,.79f));
   for(int j=0;j<6;j++){
     float u=x-.99f+.382f*j;
     g.box(WALL,v(u,1.33f,-4.34f),v(.332f,.67f,.05f),rgb(j%5==2?0xb34924:0x284559));
     g.rod(LIGHT,v(u,1.57f,-4.29f),v(u,1.57f,-4.2f),.036f,tint(j%4==2?0xff3116:0x69f6e8,1.4f),8);
   }
   for(float z:{-5.f,-3.1f}){
     V o=v(x+.62f,z<-4?3.61f:4.48f,z);
     g.rod(WALL,o,o+Y*2,.023f,navy);
     g.cyl(WALL,o,o-Y*.28f,.085f,navy,12,.39f);
     g.cyl(LIGHT,o-Y*.28f,o-Y*.323f,.34f,tint(0xffb55c,1.77f),20);
     g.orb(LIGHT,o-Y*.308f,v(.23f,.08f,.23f),tint(0xffdf9e,1.6f),12);
   }
   g.hose(RUBBER,24,7,[&](float u){return v(x+3.17f*u,2.3f-.35f*sinf(pi*u),-3.89f);},.034f,ink);
 }
 for(float y:{2.18f,2.32f,5.5f})g.box(WALL,v(-9,y,-6.61f),v(46,.1f,.41f),navy);
 // Calibrated barrier
 g.box(PAINT,v(.75f,2.07f,0),v(1.08f,5.2f,2.66f),blue,.06f);
 g.box(PLATE,v(.105f,1.88f,0),v(.21f,3.94f,2.43f),steel,.03f);
 for(int i=-1;i<13;i++){
    float y=.384f*i;
    V C=v(.63f,y,1.342f);
    g.quad(PAINT,C+v(-.28f,-.18f),C+v(.28f,.09f),C+v(.28f,.29f),C+v(-.28f,.02f),lemon);
    g.bolt(v(.213f,y,1.334f),.046f,steel);
 }
 for(float x:{.08f,1.11f})g.box(PLATE,v(x,1.81f,1.197f),v(.083f,4.02f,.038f),steel,.007f);
 for(float z:{1.77f,-1.77f}){
    g.box(PAINT,v(-10,-.478f,z),v(35,.42f,.6f),navy);
    g.box(PAINT,v(-10,-.25f,z),v(35,.068f,.61f),teal);
    for(int j=-75;j<8;j++){
       float jx=j*.479f;
       g.box(MATTE,v(jx,-.201f,z),v(j%5==0?.056f:.022f,.022f,j%5==0?.53f:.18f),j%5==0?lemon:milk);
    }
 }
}
void cab(Rig g,float f,float u){
 // A pressed-steel passenger cradle. Window stays run at the back of the cup.
 g.box(PAINT,v(-1.576f,.41f,0),v(3.19f,.49f,2.04f),teal,.089f);
 g.box(PAINT,v(-1.61f,.57f,0),v(3.195f,.091f,2.075f),milk,.025f);
 g.box(PLATE,v(-1.57f,.679f,0),v(3.06f,.089f,1.95f),steel,.024f);
 for(float x:{-2.68f,-.49f})for(float z:{-.69f,.69f}){
   Rig q=g.at(v(x,.191f,z));
   q.box(RUBBER,v(0,-.093f),v(.59f,.205f,.36f),ink,.026f);
   q.cyl(STEEL,Z*.14f,Z*.399f,.168f,steel,24,-1,true,.02f);
   q.cyl(PAINT,Z*.393f,Z*.41f,.112f,blue,24);
   q.bolt(Z*.41f,.063f);
 }
 for(int i=0;i<6;i++)g.bolt(v(-2.97f+.528f*i,.389f,1.015f),.055f);
 g.box(CHECKER,v(-1.592f,.4f,1.028f),v(1.004f,.318f,.014f),milk);
 for(float x:{-3.085f,-.071f}){
    g.box(PAINT,v(x,1.685f,0),v(.179f,2.682f,2.06f),blue,.038f);
    g.box(PAINT,v(x,1.771f,1.047f),v(.084f,2.449f,.025f),teal,.007f);
    for(int j=0;j<5;j++)g.bolt(v(x,.697f+j*.56f,1.072f),.048f);
 }
 g.box(PAINT,v(-1.574f,3.011f,0),v(3.205f,.171f,2.181f),teal,.054f);
 g.box(PAINT,v(-1.57f,3.117f,0),v(2.99f,.113f,2.067f),blue,.047f);
 g.box(GRAPHITE,v(-1.55f,1.73f,-.93f),v(2.99f,2.48f,.13f),ink,.025f);
 for(int i=-4;i<=4;i++){
   g.box(PAINT,v(-1.55f+.347f*i,1.82f,-.845f),v(.085f,1.99f,.072f),navy,.027f);
 }
 for(float z:{-.628f,.721f})g.box(NEON,v(-1.561f,2.914f,z),v(2.494f,.052f,.067f),tint(0xffc582,1.4f),.018f);
 g.box(CHECKER,v(-1.567f,3.021f,1.103f),v(2.706f,.15f,.02f),milk);
 // Beacon spins down from red to green
 V c=mix(rgb(0xff2e08),rgb(0x26f7a1),s(93,99,f));
 g.cyl(GRAPHITE,v(-2.69f,3.15f),v(-2.69f,3.28f),.23f,ink,36,.172f);
 g.lathe(NEON,v(-2.69f,3.26f),{{.17f,0},{.17f,.166f},{.126f,.223f},{.082f,.242f},{0,.248f}},c*(1.08f+.45f*sq(cosf(f*.22f))));
 g.sweep(STEEL,v(-2.69f,3.27f),X,Z,.18f,.021f,steel);
 for(int i=0;i<6;i++){
   float z=-.75f+i*.302f;
   g.hose(RUBBER,22,7,[&](float t){return bez(v(-3.09f,2.57f,z),v(-3.79f,2.19f,z),v(-3.69f+u*.083f,.76f,z),v(-3.12f,.45f,z),t);},.039f,i%3?ink:orange);
 }
}
void cargo(Rig g,float f){
 // Thrown porcelain on a sprung coaster, one rocking contact and bounded coffee surface.
 float tip=-.156f*s(50,68,f)*s(92,79,f)+.054f*spring(f-87,.056f,.37f);
 float ripple=.148f*spring(f-52,.021f,.23f)+.09f*spring(f-84,.043f,.39f);
 V base=v(-1.341f,.725f,.302f);
 g.lathe(STEEL,base,{{.08f,0},{.93f,0},{1.01f,.048f},{.943f,.11f},{.745f,.057f},{0,.058f}},steel);
 g.lathe(PORCELAIN,base,{{.09f,.049f},{.692f,.051f},{.79f,.123f},{.913f,.159f},{.88f,.183f},{.719f,.117f},{.62f,.102f},{0,.104f}},milk);
 Rig b=g.at(base+Y*(.105f+.397f*sinf(abs(tip))),rz(tip));
 b.lathe(PORCELAIN,O,{{.04f,0},{.411f,0},{.433f,.028f},{.419f,.107f},{.498f,.129f},{.603f,.263f},{.694f,.583f},{.725f,1.08f},{.74f,1.185f},{.721f,1.214f},{.684f,1.223f},{.654f,1.198f},{.621f,.92f},{.577f,.285f},{.061f,.18f}},tint(0xfff0c9,.87f),80);
 b.lathe(PAINT,O,{{.692f,.56f},{.712f,.79f},{.722f,.96f}},rgb(0xea3214),80);
 // Wrap a miniature crash-test fiducial around the mug.
 for(int i=0;i<4;i++)b.d.grid(PAINT,16,4,[&](float u,float w){
   float a=(i+u)*pi*.5f; V q=xy(a)*(.162f*w);float y=.765f+q.y;
   float theta=q.x/.716f+.012f;
   float dist=(y<.79f?mix(.692f,.712f,(y-.56f)/.23f):mix(.712f,.722f,(y-.79f)/.17f))+.005f;
   V pt=Y*y+v(sinf(theta),0,cosf(theta))*dist;
   return Vertex{b(pt),i%2?ink:lemon,q,b.r*v(sinf(theta),0,cosf(theta))};
 });
 b.sweep(PAINT,Y*1.084f,X,Z,.726f,.018f,rgb(0xde2913),72);
 b.sweep(BRASS,Y*1.207f,X,Z,.71f,.02f,lemon,72);
 b.sweep(PAINT,Y*.48f,X,Z,.677f,.021f,rgb(0xf43b0d),72);
 b.hose(PORCELAIN,46,15,[&](float u){return bez(v(-.67f,1.003f),v(-1.34f,1.247f),v(-1.385f,.46f),v(-.536f,.32f),u);},.085f,milk);
 b.d.grid(WATER,60,14,[&](float u,float w){
    V q=xz(u*tau)*(.633f*w);
    q.y=1.099f+q.x*(ripple-tip)+.026f*pow16(w)+.033f*s(52,79,f)*s(133,91,f)*sinf(w*14-f*.5f);
    q.y=min(q.y,1.19f);
    float sw=sin(u*tau*3+6*w+f*.034f);
    V c=mix(rgb(0x431806),rgb(0xe6954c),s(.76f,.97f,w+.044f*sw));
    return Vertex{b(q),c,q};
 },true);
 for(int i=0;i<7;i++){
   float t=(f-59-2.4f*i)/(35.f-1.9f*i);
   if(t<=0||t>=1)continue;
   float h=t*(1-t)*4;
   V c={.34f-.38f*t+.164f*bipolar(i*7),.87f+(.92f-.064f*i)*h,.135f*bipolar(i*9)};
   float r=(i==0?.095f:.054f*rnd(i+135)+.013f);
   b.orb(WATER,c,v(r,r*(1.06f+1.21f*(1-h)),r),rgb(0x86360b),14);
 }
}
void honey(Rig g,float u,float f){
 constexpr float W=4.318f;
 constexpr int count=12;
 float q[count+1]{},shr[count]{},step=W/count;
 // Partial crushing of three neighbouring half-pitches at a time, with a matched total ram stroke.
 float a=0,b=1;
 auto stroke=[&](int i,float t){return s(0,1,(t*1.24f-(count-1-i)*1.f/(count-1))/.24f);};
 for(int j=0;j<18;j++){float m=.5f*(a+b),sum=0;for(int i=0;i<count;i++)sum+=stroke(i,m);if(sum/count<u)a=m;else b=m;}
 for(int i=0;i<count;i++){
   shr[i]=stroke(i,(a+b)*.5f);
   q[i+1]=q[i]+step*(1-.786f*shr[i]);
 }
 float L=q[count];
 if(control){
    g.box(PAINT,v(.5f*L,1.595f),v(L,2.28f,1.84f),rgb(0xb55426),.022f);
 }else{
    g.box(GRAPHITE,v(.5f*L,1.595f,-.971f),v(L,1.92f,.081f),rgb(0x502227));
    constexpr float R=.413f;
    auto foil=[&](V p,V q,int i,int j,float k){
       V side=norm(cross(q-p,Z));
       V base=mix(rgb(0xd46214),rgb(0xf48f25),.3f+.32f*sin(i*1.7f+j+.31f)+.31f*k);
       V N=norm(cross(q-p,Z))*.0225f;
       V a=p+Z*.892f,b=q+Z*.892f,c=q-Z*.93f,e=p-Z*.93f;
       g.quad(COPPER,a+N,b+N,c+N,e+N,base);
       g.quad(COPPER,a-N,b-N,c-N,e-N,base);
       g.quad(COPPER,b-N,b+N,c+N,c-N,base);
       g.quad(COPPER,a-N,a+N,e+N,e-N,base);
       g.beam(EDGE,p+Z*.903f,q+Z*.903f,.045f,.027f,mix(tint(0xffaf47,.87f),milk,.12f+.57f*k),Z,.009f);
       g.beam(BRASS,p+side*.023f+Z*.877f,q+side*.023f+Z*.877f,.008f,.041f,lemon);
    };
    auto pt=[&](int i,int j){
       float y=.471f+j*R*1.5f;
       float phase=(i&&i<count)?(.5f*(shr[i]+shr[i-1])):0;
       float a=.019f*phase*sinf(j*2.7f+i*.8f);
       float b=.041f*phase*cosf(i*2.8f+j*1.67f);
       return v(q[i]+a,y+b,0);
    };
    for(int j=0;j<4;j++)for(int i=0;i<=count;i++){
       if((i+j)%2==0){
         V P=pt(i,j);
         foil(P,P+Y*R,i,j,.12f);
         g.rod(BRASS,P+Z*.925f,P+Y*R+Z*.925f,.013f,lemon);
       }
    }
    for(int j=0;j<3;j++)for(int i=0;i<count;i++){
       bool right=(i+j)%2==0;
       V a=pt(i,j+(!right))+Y*(right?R:0);
       V b=pt(i+1,j+right)+Y*(right?0:R);
       V x=(b-a)*.5f,dir=norm(cross(x,Z));
       float pulse=4*shr[i]*(1-shr[i]);
       float sag=.5f*sqrtf(max(0.f,sq(step)+sq(.5f*R)-len2(b-a)));
       V h=(a+b)*.5f+dir*((right?-1:1)*sag*(.21f+.48f*pulse))+Z*(.057f*shr[i]*sinf(i*12+j*18.2f));
       h.x=clamp(h.x,a.x+.006f,b.x-.006f);
       foil(a,h,i,j,pulse);foil(h,b,i,j,pulse);
       if(shr[i]>.01f)g.rod(EDGE,h+Z*.93f,h-Z*.878f,.019f,milk,7);
    }
    for(int i=0;i<count;i++){
       for(int j:{0,3}){
         V a=pt(i,j),b=pt(i+1,j);if(j==3){a+=Y*R;b+=Y*R;}
         if((i+j)%2==1)a+=Y*(j?-R*.5f:.5f*R);else b+=Y*(j?-R*.5f:.5f*R);
         foil(a,b,i,j,shr[i]);
       }
    }
    for(int i=0;i<=count;i++){
       for(int j=0;j<4;j++){
         if((i+j)%2)continue;
         auto n=pt(i,j);
         for(V edge:{n,n+Y*R})g.rod(EDGE,edge+Z*.899f,edge+Z*.933f,.026f,lemon,9);
       }
    }
 }
 g.box(PLATE,v(.009f,1.676f,0),v(.04f,2.521f,1.983f),steel,.012f);
 g.box(PLATE,v(L+.071f,1.69f),v(.145f,2.763f,2.04f),steel,.021f);
 g.box(PAINT,v(L+.071f,1.69f,1.025f),v(.117f,2.65f,.019f),orange);
 for(int k=0;k<6;k++)g.bolt(v(L+.071f,.498f+k*.466f,1.045f),.037f);
}
}
void crush(Stage& d){
 using namespace crushfilm;
 float f=d.frame;
 float u=inc(50,95,f);u=1-(1-u)*(1-u);
 float rebound=.041f*spring(f-95,.093f,.55f);
 float nose=min(0.f,.15085f*(f-50))-abs(rebound);
 float length=4.318f*(1-.786f*u);
 float base=nose-length-.144f;
 float orbit=s(0,143,f),push=s(51,143,f);
 V focus=v(base+mix(.88f,-.92f,push),1.61f+.125f*push,.08f);
 V eye=focus+v(mix(3.82f,-2.94f,orbit),mix(2.472f,3.06f,push),mix(14.f,11.49f,push));
 focus+=v(.006f*spring(f-50,.042f,.56f),.059f*spring(f-50,.12f,.8f),0);
 d.view(eye,focus,mix(10.42f,5.825f,push),v(base+mix(2.f,-1.62f,push),1.59f,.69f),34+43*push,-.023f+.046f*orbit+.006f*spring(f-50,.14f,1));
 d.slider=1-s(45,92,f);d.pivot=v(base,0,0);
 d.keep=.78f;d.sun(v(-.69f,1,.88f),focus,12);
 d.sky=rgb(0xb7ddff);d.ground=rgb(0xb46944);d.fogColour=rgb(0x6488a3);
 d.key={1.08f,.97f,.81f};d.ambient=.49f;d.fill=.22f;d.edge={.61f,.83f,1.08f};
 d.grain=1.56f;d.fogStart=1.2f;d.fogEnd=13.5f;d.fogAmount=.38f;
 d.bloom=.077f;d.vignette=.56f;d.softness=.042f;d.exposure=.912f;d.aoStrength=1.1f;
 Rig world{d};
 range(world);
 Rig sled=world.at(X*base);
 cab(sled,f,u);
 cargo(sled,f);
 honey(sled,u,f);
}
