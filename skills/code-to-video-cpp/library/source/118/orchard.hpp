#pragma once
namespace equinox {
const V bronze=C(0xd4964e),edges=C(0xffce72),iron=C(0x1c273c),black=C(0x10162a),red=C(0xb02e28),garnet=C(0x721c2d),blue=C(0x125866),pine=C(0x0e3441);
float miles(float t){return 15.7f*t-6;}
void wheel(Salon& s,V axle,float r,float travel,float side,bool small){
 Local f(s,pose(axle,0,0,-travel/r));V z=Z*side;
 s.rod(-z*.11f,z*.02f,r*.92f,iron,STEEL,28);s.hoop(z*.04f,r*.895f,r*.1f,black,STEEL,Z,32);
 s.hoop(z*.095f,r*.84f,r*.038f,small?bronze:edges,BRASS,Z,32);
 s.rod(z*.027f,z*.07f,r*.79f,garnet,MATTE,24);
 for(int i=0;i<10;i++){
   Local q(s,pose({},0,0,tau*i/10));
   s.box(Y*(.46f*r)+z*.08f,{.09f*r,.69f*r,.045},small?bronze:red,METAL);
 }
 s.rod(z*.07f,z*.128f,.27f*r,bronze,BRASS,20);s.rod(z*.12f,z*.144f,.165f*r,black,STEEL,14);
}
void train(Salon& s,float x,float t){
 Local o(s,pose({x,0,0}));
 auto box=[&](V p,V r,V c,Material m=MATTE){s.box(p,r,c,m);};
 auto rod=[&](V p,V r,float a,V c,Material m=MATTE,int n=20){s.rod(p,r,a,c,m,n);};
 box({0,.715,0},{3.79,.2,1.29},iron,METAL);
 box({.08,.85,0},{3.91,.115,1.42},red);
 box({.08,.919,0},{3.96,.028,1.46},bronze,BRASS);
 box({1.98,.61,0},{.18,.21,1.57},garnet);
 for(int d:{-1,1}){
  for(int i=0;i<3;i++){
    float a=-1.23f+.83f*i;
    wheel(s,{a,.516f,d*.576f},.394f,x,d,false);
  }
  wheel(s,{1.346,.394f,d*.576f},.27f,x,d,true);
  V pin=roll(X*.214f,-x/.394f)+Y*.516f+Z*(d*.754f);
  s.beam(pin-X*1.23f,pin+X*.43f,.079,.045,C(0xcfad89),STEEL);
  s.beam(pin+X*.43f,{1.31,.57f,d*.815f},.073,.053,edges,BRASS);
  for(int i=0;i<3;i++)rod(pin+X*(-1.23f+.83f*i),pin+X*(-1.23f+.83f*i)+Z*(d*.071f),.072,bronze,BRASS,12);
  rod({1.13f,.587f,d*.82f},{1.66f,.587f,d*.82f},.13f,blue,METAL);
  for(float a:{1.17f,1.62f})s.hoop({a,.587f,d*.82f},.134f,.02f,bronze,BRASS,X);
  rod({2.05f,.637f,d*.49f},{2.225f,.637f,d*.49f},.087,iron,METAL);
  rod({2.215f,.637f,d*.49f},{2.255f,.637f,d*.49f},.135,black,STEEL);
 }
 // Cowcatcher, boiler, crown, chimney and the brass safety whistle.
 for(int i=-6;i<=6;i++)s.beam({2.05f,.56f,i*.115f},{2.53f-.044f*abs(i),.227f,i*.125f},.049,.055,red);
 for(float d:{-1.f,1.f})s.beam({2.54f,.222f,0},{2.26f,.222f,d*.79f},.09,.07,garnet,METAL,Y);
 rod({-.45f,1.36f,0},{1.73f,1.36f,0},.46,blue,METAL,44);
 rod({1.46f,1.36f,0},{1.815f,1.36f,0},.475,pine,METAL,44);
 for(float a:{-.42f,-.19f,.21f,.61f,1.02f,1.42f,1.82f})s.hoop({a,1.36,0},.467,.027,bronze,BRASS,X);
 rod({1.81,1.36,0},{1.877,1.36,0},.36,black,METAL,34);
 s.hoop({1.876,1.36,0},.329,.018,edges,BRASS,X);
 rod({1.86,1.36,0},{1.95,1.36,0},.142,red,METAL);
 s.lathe({1.163,1.744,0},{{.26,0},{.23,.101},{.153,.16},{.156,.431},{.293,.71},{.297,.79},{.27,.83},{.224,.81},{.128,.49}},iron,METAL);
 for(float h:{1.88f,2.17f,2.516f})s.hoop({1.163,h,0},h>2.5f?.294f:.16f,.025,edges,BRASS);
 s.lathe({.03,1.70,0},{{.31,0},{.244,.151},{.227,.357},{.184,.43},{.12,.466},{.002,.47}},bronze,BRASS);
 s.hoop({.03,1.985,0},.227,.023,red,METAL);
 rod({.565,1.72,0},{.565,2.13,0},.063,bronze,BRASS);
 rod({.565,2.08,0},{.565,2.2,0},.089,edges,BRASS);
 box({1.8,1.88,0},{.25,.36,.372},iron,METAL);
 rod({1.91,1.88,0},{1.979,1.88,0},.211,bronze,BRASS);
 rod({1.977,1.88,0},{1.99,1.88,0},.168,{406,313,159},LAMP);
 box({-1.142,1.243,0},{1.33,.61,1.425},red);
 box({-1.142,1.546,0},{1.39,.072,1.465},bronze,BRASS);
 for(float d:{-1.f,1.f}){
    box({-1.142,1.238,d*.722f},{1.123,.412,.038},garnet);
    box({-1.142,1.239,d*.745f},{1.016,.33,.019},red);
    s.ell({-1.142,1.239,d*.77f},{.239,.117,.022},bronze,BRASS);
    for(float a:{-1.79f,-1.17f,-.5f})box({a,1.972,d*.674f},{.096,.821,.105},garnet);
    box({-1.13,1.972,d*.636f},{1.183,.78,.045},C(0xf28d3c),EDIT1);
    for(float a:{-1.485f,-.833f}){box({a,1.972,d*.69f},{.028,.82,.041},bronze);box({a,2.145,d*.69f},{.609,.031,.041},garnet);}
    for(float a:{-1.485f,-.833f}){
       s.rope([&](float u){return V(a+.266f*cs(pi*u),2.09f+.242f*sn(pi*u),d*.711f);},.025,bronze,BRASS,13,6);
       for(float h:{-1.f,1.f})rod({a+h*.093f,2.15f,.702f*d},{a+h*.149f,2.3f,.707f*d},.014f,garnet,MATTE,6);
    }
    s.ell({-1.142,1.239,d*.789f},{.196,.091,.013},pine,METAL);
    for(int j=-2;j<=2;j++){
       float h=j*.072f;
       s.ell({-1.142f+h,1.239f,d*.801f},{.021f,.071f-.012f*abs(j),.009f},edges,BRASS,10,pose({},0,0,-j*.32f));
    }
    for(float a:{-1.77f,-.51f})box({a,1.972,0},{.082,.749,1.27},C(0xd07a39),EDIT1);
    box({-.515,1.963,.0},{.106,.84,.108},red);
    rod({-.38f,1.345f,d*.548f},{1.606f,1.345f,d*.548f},.023f,bronze,BRASS,8);
    for(int i=0;i<=5;i++)rod({i*.382f-.322f,1.345f,d*.432f},{i*.382f-.322f,1.345f,d*.561f},.026f,bronze,BRASS,8);
    for(int i=0;i<18;i++)s.ell({i*.21f-1.73f,.846f,d*.721f},{.022,.022,.012},bronze,BRASS,8);
 }
 for(int k=0;k<3;k++)s.grid(6,20,METAL,k==1?bronze:pine,1.65,1.72,[&](float u,float v){return V(-1.146f+1.71f*(u-.5f),2.445f-.41f*sq(v-.5f)+k*.047f,(v-.5f)*1.72f);});
 for(float z:{-.84f,.84f})box({-1.146f,2.383f,z},{1.76f,.094,.084},garnet);
 box({-2.19,.556,0},{.96,.13,.18},iron,METAL);
 // A pair of panels on the rear observation window.
 for(float z:{-.581f,0.f,.581f})box({-1.819f,1.956f,z},{.076f,.789f,.058f},garnet);
 box({-1.821f,2.101f,0},{.062f,.033f,1.327f},bronze,BRASS);
 for(float z:{-.282f,.282f})s.rope([&](float u){return V(-1.832f,2.116f+.218f*sn(pi*u),z+.256f*cs(pi*u));},.021f,bronze,BRASS,13,5);
 // Open wagon
 box({-3.61,.62,0},{2.47,.165,1.481},iron,METAL);
 for(float d:{-1.f,1.f}){
    for(float a:{-4.284f,-2.915f})wheel(s,{a,.407f,d*.571f},.28f,x,d,true);
    for(int j=0;j<4;j++){
       box({-3.61f,.761f+.128f*j,d*.709f},{2.46,.119,.07},j%2?garnet:red);
       box({-3.61f+1.187f*d,.761f+.128f*j,0},{.072,.119,1.369},red);
    }
    for(int j=0;j<5;j++){
       float a=-4.774f+j*.577f;
       box({a,.933f,d*.757f},{.094,.654,.055},pine,METAL);
       for(int k=0;k<3;k++)s.ell({a,.717f+.215f*k,d*.793f},{.027,.027,.014},edges,BRASS,8);
    }
    for(int j=0;j<4;j++){
       V p(-4.482f+j*.577f,.982f,d*.758f);
       for(int k=-2;k<=2;k++)s.ell(p+V(k*.057f,.051f-.011f*abs(k),0),{.038f,.107f-.014f*abs(k),.011f},bronze,BRASS,10,pose({},0,0,-k*.57f));
       s.rope([&](float u){return p+V(.075f*sq(u),-.163f*u,0);},.014f,bronze,BRASS,5,4);
    }
    box({-3.61f,1.232f,d*.719f},{2.526,.063,.123},bronze,BRASS);
    box({-3.61f+d*1.204f,1.234f,0},{.11,.061,1.476},bronze,BRASS);
    rod({-4.842f,.906f,d*.51f},{-4.933f,.906f,d*.51f},.125,black,METAL,12);
 }
 (void)t;
}
V hue(int seed,float age){
 float v=noise(seed,17);V a=mix(C(0x479543),C(0xeae735),v);
 V b=mix(C(0xf85318),C(0xffc321),v);
 return mix(a,mix(b,C(0xb72118),S(.5,.99,age)*(.28f+.72f*noise(seed,21))),S(-.35,.25,age+.41f*randpm(seed,19)));
}
void leaf(Salon& s,V p,float r,float a,float tilt,float twist,V c,int detail=0){
 Frame f=pose(p,a,tilt,twist).scale(r);
 // Each leaf has a deeply folded midrib and a pointed terminal lobe.
 int start=s.verts.size();V n=unit(f.z);
 auto vert=[&](float x,float y,float z,float k){s.verts.push_back({f(x,y,z),unit(n-unit(f.x)*x*.69f+unit(f.y)*y*.28f),c*k,x,y});};
 vert(0,0,.28,1.12);vert(0,-.97,0,.87);vert(-.64,-.29,.03,.96);
 if(detail){vert(-.51,.13,0,.83);vert(-.89,.32,0,.96);vert(-.41,.37,.02,1.14);vert(-.48,.72,.06,1.02);}
 vert(0,1.22,-.05,1.25);
 if(detail){vert(.49,.68,.04,1.05);vert(.39,.34,0,.89);vert(.87,.36,0,.94);vert(.52,.13,0,.94);}
 vert(.64,-.26,0,.98);int top=s.verts.size();
 for(int i=start+1;i<top;i++)s.tri.push_back({start,i,i+1==top?start+1:i+1,LEAF});
}
struct Grove{
 Salon& s;float x,t;int layer;
 float date(V p)const{return s.control?mix(-1.42f,1.88f,t):(x-p.x+.6f)/3.6f;}
 void twig(V p,V dir,float r,int depth,int seed){
    V tip=p+dir,mid=mix(p,tip,.46f)+V(.316f*randpm(seed,88),-.143f,.29f*randpm(seed,87))*len(dir);
    V bark=mix(C(0x25233a),C(0x635362),noise(seed,28));
    int n=(depth>2?7:4);
    s.tube(depth>2?5:3,n,BARK,bark,[&](float u){return mix(mix(p,mid,u),mix(mid,tip,u),u);},[&](float u){return r*(1-.385f*u);});
    if(depth>=2){
       V d=unit(dir);V off=unit(Y-d*d.y);
       float cap=S(.97f,.56f,d.y)*S(.04f,.629f,abs(date(tip)));
       if(cap>.04f)s.tube(3,5,SNOW,C(0xdde8f7),[&](float u){return mix(mix(p,mid,u),mix(mid,tip,u),u)+off*(r*(1-.38f*u));},[&](float u){return r*.67f*cap*(1-.53f*u);});
    }
    if(depth){
        int children=depth==4?5:depth==3?3:depth==2?3:2;
        for(int j=0;j<children;j++){
           int h=mix32(seed*13u+j*107u);float a=j*2.4f+seed%37+randpm(h,66)*.62f;
           V d=unit((depth==4?.19f:.52f)*unit(dir)+V(cs(a),.19f+1.25f*noise(h,1),sn(a))*(depth==4?.92f:.9f));
           if(depth==4&&j==4)d=unit(V(.135f*randpm(h),1,.16f*randpm(h,7)));
           V base=mix(p,tip,depth==4?.63f+.0925f*j:1.f);
           twig(base,d*len(dir)*(depth==4?.644f:.75f)*(.85f+.27f*noise(h,83)),r*(depth==4?.486f:.49f),depth-1,h);
        }
        return;
    }
    if(abs(date(tip))>1.87f)return;
    for(int j=0;j<(layer?16:25);j++){
        int h=mix32(seed*17u+j);V q=tip+V(randpm(h,1)*.44f,randpm(h,2)*.4f,randpm(h,3)*.42f);
        float age=date(q),a=age+.092f*randpm(h,4),size=S(-1.12f,-.71f,a)*S(1.51f,.92f,a);
        if(size<=.015f)continue;
        float drop=pos(a-.643f-.115f*randpm(h,5)),ang=t*5+noise(h)*tau;
        q+=V(.16f*sn(ang)+.19f*drop,-6.7f*drop*drop,.18f*cs(ang+.564f))*drop+X*(.056f*sn(ang));
        q.y=max(.101f,q.y);
        V c=hue(h,a);
        if(layer)c=mix(c,C(0x8b7691),.18f*layer);
        leaf(s,q,(.109f+.085f*noise(h,20))*size,noise(h,8)*tau+drop*7,.76f*randpm(h,7)+drop*11+.164f*sn(ang*2),noise(h,6)*tau,c,0);
    }
 }
 void plant(float xx,float zz,int seed){
    V start(xx,-.143,zz);
    float l=1.87f+1.186f*noise(seed);
    twig(start,{.41f*randpm(seed),l,.36f*randpm(seed,1)},.191f,layer>1?3:4,seed);
    s.ell(start+Y*.172f,{.693,.233,.612},C(0xe8e9fc),SNOW,12);
 }
};
void setting(Salon& s,float x,float t){
    // Crest lines overlap at four scales beyond the orchard.
    for(int j=0;j<4;j++)s.grid(292,24,WALL,[&](float u,float v){
        float a=u*148-68,z=-65+11*j+v*8;
        float height=(1-v)*((17.9f-4*j)+10.2f*ridge(a*.046f,j*14+.5f*v)+2*ridge(a*.3f,j+v));
        V c=mix(C(0x9e98bc),C(0xfbcbbd),S(5,19,height));
        return Point({a,height-2,z},c,a,height);
    });
    for(int i=-40;i<=40;i++){
        float x=i*.76f,z=-13.f-4*noise(i,127),h=2.6f+4.14f*noise(i,3);
        for(int k=0;k<5;k++){
            float y=.174f*k*h,r=.245f*h*(1-.149f*k);
            s.grid(8,2,WALL,[&](float u,float v){
                float b=r*(1-v);return Point({x+b*cs(tau*u),y+v*.344f*h+.125f*sn(tau*u*3),z+b*sn(tau*u)},mix(C(0x3e4362),C(0xa6b2cf),v),u,v);
            },true);
        }
    }
    Grove g{s,x,t,0};
    for(int j=0;j<3;j++){
        g.layer=j;
        for(int i=-6;i<=8;i++){
            float a=i*3.77f+(j%2)*1.773f+.247f*randpm(i,j);
            if(abs(a-x)>11.f+4*j)continue;
            g.plant(a,-1.757f-3.48f*j+.367f*randpm(i,10+j),1027+i*127+j*619);
        }
    }
    s.grid(161,80,SNOW,[&](float u,float v){
        float a=u*56-28,b=-25+31*v,k=S(.79f,2.51f,abs(b));float h=k*(.205f+.19f*n2(a*.69,b*.48)+.043f*n2(a*6,b*7))+.064f*::g(abs(b),1.23f,.38f)*(.83f+.59f*n2(a*1.81f,b*3.5f));
        return Point({a,h,b},mix(C(0xa1b6cd),C(0xe0e9ff),.64f+.29f*n2(a*.93,b*.94)),a,b);
    });
    for(int i=-42;i<49;i++){
        float a=.437f*i;
        if(abs(a-x)>11)continue;
        s.box({a,.032,0},{.245,.095,1.596},C(0x594650),BARK);
        for(float d:{-1.f,1.f}){
           s.box({a,.076,d*.583f},{.183,.03,.239},iron,STEEL);
           if(noise(i,int(d))>.42f)s.ell({a+.12f*randpm(i,8),.058f,d*.846f},{.193f+.13f*noise(i,11),.064f,.206f},C(0xbac9e3),SNOW,10);
           for(int k=0;k<5;k++){
              int key=i*51+k*21+int(d);V p(a+.21f*randpm(key),.036f,d*(1.092f+noise(key)*1.813f));p.y+=S(.79,2.51,abs(p.z))*(.179f+.28f*n2(p.x*.69,p.z*.48));
              if(noise(key,3)>.33f)continue;
              else for(int h=0;h<6;h++){
                 V q=p+V(.13f*randpm(key,h),.13f+.268f*noise(key,h),.136f*randpm(key,77+h));
                 s.tube(2,3,BARK,C(0xb58162),[&](float u){return mix(p,q,u)+X*(u*u*.079f);},[&](float u){return .012f*(1-.79f*u);});
              }
           }
        }
    }
    for(float d:{-1.f,1.f})s.box({0,.106f,d*.577f},{42,.054,.086},C(0x685c67),STEEL);
}
void carry(Salon& s,float x,float t){
    // The collector follows the vanishing canopy. Leaves cross the lip then share the coach's speed.
    for(int i=0;i<440;i++){
       float u=randpm(i,26),v=randpm(i,44),age=noise(i,432),land=.045f+age*.924f;
       float dt=s.control?(t-.61f)*1.85f:t-land;
       if(dt<-.268f)continue;
       float travel=S(0,.25f,-dt);
       V p(x-3.61f+1.071f*u,1.083f+.213f*noise(i,58)+(.187f+.23f*age)*(1-u*u)*(1-v*v)+.103f*age,.606f*v);
       float angle=noise(i,7)*tau;
       p.y+=min(0.f,dt)*(-13.8f)+dt*min(0.f,dt)*-16.f;
       p.x+=travel*(2.37f+.33f*sn(angle+t*31));
       p.z+=travel*(-1.885f+.34f*cs(angle+t*24));
       float size=(.087f+.051f*noise(i,29))*S(-.266f,-.205f,dt);
       if(s.control)size*=S(.39f,.62f,t);
       leaf(s,p,size,angle+travel*6,.87f*randpm(i,22)+travel*7,angle*.62f+travel*9,hue(i,.25f+.53f*randpm(i,12)),1);
    }
 // One late maple leaf touches down, still rocking on its stalk after the others have settled.
 float a=S(.764f,.965f,t),b=pos(t-.965f),tw=.33f+4.2f*(1-a)+.228f*sn(b*165)*expf(-b*42);
 if(t>.764f&&!s.control){
    V p(x-3.612f+(1-a)*(.88f+.912f*sn(a*8)),1.836f+2.32f*(1-a),.182f-.741f*(1-a));
    float r=.293f*S(.764,.815,t);
    Frame f=pose(p,.55f*cs(a*5),-.62f+3.85f*(1-a),tw).scale(r);
    leaf(s,p,r,.55f*cs(a*5),-.62f+3.85f*(1-a),tw,C(0xcc2718),1);
    Local q(s,f);
    s.rope([&](float u){return V(0,mix(-.966f,1.21f,u),.034f+.282f*(1-abs(2*u-1))-.062f*u);},.027f,C(0xffb74a),LEAF,6,4);
    s.stick({0,-.92f,0},{.021f,-1.46f,-.063f},.036f,C(0x6a2621),BARK,6);
 }
}
}
void orchard(Salon& s){
 using namespace equinox;
 float t=s.t,x=miles(t),close=S(.48f,1.06f,t);
 V target(x+1.204f-4.33f*S(.12f,1.f,t),2.406f-.94f*close,0);
 V eye=target+V(3.42f-4.76f*S(.03,.98,t),.32f+1.19f*close,9.14f-4.93f*close);
 s.cam=View(s.W,s.H,eye,target,.889f+.087f*close);
 s.lamp({x-1,1.3f,0},{.61f,1,-.42f},14,1670);
 s.key={.736,.561,.327};s.fill={.722,.746,.89};s.sky={.109,.102,.122};s.glance={.29,.178,.159};
 setting(s,x,t);train(s,x,t);carry(s,x,t);
 // A few loose flakes tumble independently of the travelling summer.
 for(int i=0;i<1100;i++){
    V p(-15.f+noise(i,2)*40.f+.36f*sn(t*8+i),frac(noise(i,18)-t*.41f)*6.8f,-10.f+13.33f*noise(i,93));
    if(abs(p.x-x)>12)continue;
    float r=(.007f+.017f*noise(i,99))*S(2.27,3.11,abs(p.x-x));if(r<.001f)continue;
    s.ell(p,{r,.91f*r,r},C(0xf3faff),GLINT,5);
 }
 s.expose([&](Surface a,Light l,float d){
    float back=sat(.5f-.5f*dot(s.sun,a.view)),fog=S(.45f,14.3f,d-len(eye-target));
    V color=s.shade(a,l);
    if(a.mat==EDIT1){
       color=mix(C(0xec4826),V(335,223,110),S(2.323f,1.72f,a.p.y))*(.62f+.36f*g(a.p.x-x,-1.13f,.53f)+.14f*n2(a.p.x-x,a.p.y*3));
    }
    if(a.mat==METAL||a.mat==BRASS){
        color+=V(109,139,192)*(.21f+.55f*l.sh)*S(.018f,.005f,abs(l.ref.y-.36f))*(.48f+.52f*n2(3*l.ref.x,1));
        color+=V(26,20,9)*S(.36f,.09f,abs(l.ref.y+.53f));
    }
    if(a.mat==LEAF){
       float rib=S(.15f,.02f,abs(a.u)),veins=S(.054f,.006f,triwave(a.v*3.f-abs(a.u)*1.59f));
       color=a.c*(.796f+.197f*l.sh+.22f*l.nd+.19f*back+.226f*rib+.062f*veins)*V(1.1f,.94f,.91f)+V(22,9,3)*l.sh;
    }
    if(a.mat==BARK)color*=.756f+.163f*n2(a.p.x*27+a.p.z*19,a.p.y*5);
    if(a.mat==SNOW){
        color=a.c*(V(.628,.665,.781)+V(.436,.339,.305)*(l.sh*pos(l.nd))+.09f*a.n.y)*l.ao;
        color+=V(38,26,3)*g(x-a.p.x,0,2.2f)*S(3,0,abs(a.p.z));
        color*=1-.29f*g(a.p.z,0,.79f)*S(4.3,3.5,abs(a.p.x-x+1.17f))+.038f*n2(a.p.x*73,a.p.z*61);
    }
    if(a.mat==WALL)color=a.c*(.77f+.29f*pos(l.nd));
    V mist=mix(C(0x95add5),C(0xffdabc),S(0.f,9.f,a.p.y));
    color=mix(color,mist,fog*.71f);
    return color;
 },[&](V r){return mix(C(0xffd3bd),C(0x7986af),S(.12f,.53f,r.y));});
 // Integrate a soft column of expanding steam in depth. The heat pulses with the driving wheel.
 vector<float> density(s.w*s.h);
 for(int i=0;i<24;i++){
    float u=frac(i/24.f+t*1.61f),a=6.1f*noise(i);
    V p(x+1.163f-1.95f*u+.172f*sn(u*9+a)*u,2.539f+1.56f*u+.15f*u*cs(u*7+a),.152f*u*sn(14*u+a));
    float r=.132f+.426f*u;
    V q=s.cam.screen(p);float R=r*s.cam.lens*q.z*.5f;int l=s.w,h=s.h;
    float k=.245f*S(1,.18f,u)*S(0,.154f,u)*(.75f+.31f*cs(6*(x/.394f-6.5f*u)));
    for(int y=max(0,int(q.y*.5f-R));y<min(h,int(q.y*.5f+R));y++)for(int i=max(0,int(q.x*.5f-R));i<min(l,int(q.x*.5f+R));i++){
        int j=y*l+i;
        float d=sq((i-q.x*.5f)/R)+sq((y-q.y*.5f)/R);
        if(d<1&&s.z[j]<q.z) density[j]+=sq(1-d)*k;
    }
 }
 for(int i=0;i<s.w*s.h;i++)if(density[i]>0)s.color[i]=mix(s.color[i],V(273,256,235),sat(density[i]));
 s.focus=len(target-eye);s.iris=3.51;s.grain=2.72;s.vignette=.148;s.glow=.236;s.threshold=196;s.finish();
}
