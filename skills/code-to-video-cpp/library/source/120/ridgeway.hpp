#pragma once
namespace pass {
const V ice=C(0xcedded),frost=C(0xf4f7ff),iron=C(0x172336),rock=C(0x535163),spruce=C(0x182d3e),safety=C(0xe83113),chrome=C(0x8298a6),blade=C(0xf59a19),headlamp=V(596,481,281);
constexpr int count=488;
// An open (2,3) torus knot. Its long axis rises out of a ravine as the working end comes under tension.
struct Cord{
 float t;bool control;
 Frame node[count+1];
 float length[count+1]={};
 float lift,cinch,turn;
 Cord(float time,bool bypass):t(time),control(bypass){
   lift=S(.087f,.741f,t);cinch=S(.402f,.952f,t);
   turn=-1.393f*(1-lift)+.163f*sn(14.2f*t)*S(.44f,.714f,t);
   for(int i=0;i<=count;i++){
      float v=float(i)/count;
      node[i].p=point(v);
      // A compression travels just ahead of the blade, then disappears into the rising bend.
      float k=window(.01f,.087f,.317f,.531f,t);
      if(!control)node[i].p.y+=k*(.827f*g(v,.071f+.287f*t,.018f)-.334f*g(v,.098f+.287f*t,.024f));
   }
   V up=Y,prior=X;
   for(int i=0;i<=count;i++){
      V dx=unit(node[min(count,i+1)].p-node[max(0,i-1)].p);
      V a=cross(prior,dx);
      up=unit(up+cross(a,up)+cross(a,cross(a,up))/(1+dot(prior,dx)));
      V side=unit(cross(dx,up));up=unit(cross(side,dx));
      node[i].x=dx;node[i].y=up;node[i].z=side;prior=dx;
      // Distribute the residual twist about the transported tangent, with both tail roads level.
      float u=float(i)/count;
      float beta=control?0:.451f*S(.156f,.235f,u)+1.211f*S(.331f,.467f,u)+.624f*S(.521f,.671f,u)-1.351f*S(.76f,.943f,u);
      node[i].y=up*cs(beta)+side*sn(beta);
      node[i].z=side*cs(beta)-up*sn(beta);
      if(i)length[i]=length[i-1]+len(node[i].p-node[i-1].p);
   }
 }
 V trefoil(float q)const{
   float a=6.1f*(1.177f-.206f*cinch);
   float x=a*(sn(q)+2*sn(2*q)),y=6.32f*(cs(q)-2*cs(2*q)+1.994f)*(1-.08f*cinch),z=-6.01f*sn(3*q);
   return pitch({x,y,z},turn);
 }
 V point(float u)const{
    if(control)return X*(96*u-48);
    if(u<.20f||u>.80f){
       float d=u<.5f?-1.f:1.f;
       float f=u<.5f?u/.20f:(1-u)/.20f;
       V tip=trefoil(-d*2.503f),dir=unit(tip-trefoil(-d*2.489f));
       return cubic(V(48*d,0,0),V(29*d,0,0),tip+dir*6.35f,tip,f);
    }
    return trefoil(2.503f*(.5f-u)/.30f);
 }
 Frame road(float u)const{
    float q=sat(u)*count;int i=clamp(int(q),0,count-1);float k=q-i;
    Frame a=node[i],b=node[i+1];V x=unit(mix(a.x,b.x,k)),y=unit(mix(a.y,b.y,k));
    return {mix(a.p,b.p,k),x,y,cross(x,y)};
 }
 float station(float metres)const{
    int i=clamp(int(std::upper_bound(length,length+count+1,metres)-length)-1,0,count-1);
    return (i+lin(length[i],length[i+1],metres))/count;
 }
};
float glacier(float u,float r,float plough){
 float x=u*137.f,k=abs(r);
 float foot=.039f+.018f*n2(4*x,9*r);
 float ridgeHeight=(.264f+.277f*ridge(x*.32f,r)+.143f*ridge(x*1.296f,r*2.99f)+.46f*sq(r*.4f));
 float bank=foot+S(.814f,1.643f,k)*ridgeHeight+S(1.319f,2.45f,k)*(.37f*ridge(x*1.42f,r*3.02f)+.25f*n2(x*3.26f,r*5.51f));
 float wake=pos(.143f+.065f*n2(r*2.35f,x*.68f))*S(plough-.0006f,plough+.006f,u);
 wake+=.173f*g(u,plough+.0016f,.00237f)*(.846f+.18f*sn(r*8));
 return bank+wake*(1-S(.767f,1.231f,k))-.952f*S(2.026f,2.86f,k);
}
void fir(Salon& s,V p,int seed,float h){
 Local o(s,pose(p,7.15f*noise(seed),.084f*randpm(seed),.067f*randpm(seed,38)).scale(h));
 s.rod({0,-.13,0},{0,.804,0},.027,iron,MATTE,5);
 for(int j=0;j<6;j++){
    float y=.052f+.139f*j,r=.267f-.034f*j;
    s.grid(11,4,HAIR,[&](float u,float v){
       float a=tau*u,d=r*(1-v)*(.89f+.31f*sn(a*5+j));
       return Point({sn(a)*d,y+v*(1.17f-y)*.476f+.053f*cs(5*a+j)*(1-v),cs(a)*d},mix(spruce,frost,S(.049f,.399f,v+.218f*sn(10*a+j))),a,v);
    },true);
 }
}
void drifts(Salon& s,const Cord& c,float u){
 auto sample=[&](float a,float b,float h){return c.road(a)(0,h,b);};
 s.grid(count,40,SNOW,[&](float a,float v){
    float r=5.2f*(v-.5f),h=glacier(a,r,u);
    V col=mix(C(0x96b5cf),frost,.729f+.21f*ridge(a*121,r*3.8f));
    if(abs(r)<.75f){
       float clear=S(u+.021f,u+.007f,a)*S(1.1,.71,abs(r));
       col=mix(col,C(0x63768c),clear);
    }
    if(abs(r)>2.12f)col=mix(col,rock,S(2.1f,2.63f,abs(r)));
    return Point(sample(a,r,h),col,a*137,r);
 });
 // Strata under the shelves continue around the underside of each crossing.
 s.grid(count,28,EARTH,[&](float a,float v){
    float b=pi*v,r=2.599f*cs(b),side=r>0?2.6f:-2.6f;
    float n=ridge(a*99,v*42),teeth=sn(b);
    float h=mix(glacier(a,side,u),-1.051f-.561f*abs(n),teeth);
    float d=teeth*(.242f*n+.113f*sn(a*717+v*11));
    return Point(sample(a,r*(1+d),h),mix(rock,C(0x364461),.498f+.416f*n),a*177,v*7.1f);
 });
 // Reflectors and larches keep their local vertical all the way around the loop.
 for(int d:{-1,1}){
   for(int j=0;j<146;j++){
      int seed=j+198*d;float v=sat((j+.476f*randpm(seed,4)+.5f)/146);
      float r=d*(1.538f+.65f*noise(seed,6));
      if(v<.243f&&d>0)continue;
      float h=glacier(v,r,u)-.077f;
      if(noise(seed,43)>.171f){
         Local q(s,c.road(v));float scale=.47f+1.382f*noise(seed,13);
         fir(s,{0,h,r},seed,scale);
         if(v<.181f){
             for(int j=0;j<68;j++){
                float b=j*2.361f,alt=.093f+.806f*j/68,spread=.265f*(1-alt)*(.91f+.21f*noise(seed,j));
                V reach(spread*sn(b),-.117f*(1-alt),spread*cs(b));
                V root(0,h+scale*alt,r);
                s.tube(2,4,HAIR,j%3?spruce:ice,[&](float u){return root+scale*(reach*u-Y*(.066f*sn(pi*u)));},[&](float u){return scale*(1-.76f*u)*.041f;});
             }
         }
      }
   }
   for(int j=0;j<83;j++){
      float v=(j+.21f)/83,r=1.167f*d;
      Local q(s,c.road(v));
      float h=glacier(v,r,u)-.024f;
      s.rod({0,h,r},{0,h+.492f,r},.029,iron,METAL,6);
      s.rod({0,h+.379f,r},{0,h+.498f,r},.043,safety,METAL,6);
      s.rod({0,h+.46f,r},{0,h+.485f,r},.049,headlamp,LAMP,6);
   }
 }
}
void machine(Salon& s,Frame f,float t){
 Local o(s,f);
 V orange=C(0xe9511f),cab=C(0xc62413);
 s.box({-.098,.593f,0},{2.747,.277,1.341},iron,METAL);
 s.box({-.26,.879,0},{2.423,.503,1.372},orange);
 s.box({.438,1.352,0},{1.142,1.117,1.5},cab);
 s.box({.452,1.52,0},{1.16,.549,1.553},C(0x124459),GLASS);
 for(float d:{-1.f,1.f}){
    for(float q:{-1.f,1.f})s.box({.45f+.566f*q,1.55f,d*.751f},{.068,.622,.067},cab,METAL);
    s.box({.431f,1.217f,d*.781f},{1.124,.068,.042},ice);
    s.box({.101f,1.429f,d*.789f},{.05,.581,.051},iron,METAL);
    s.box({-.78f,1.237f,d*.668f},{1.21,.391,.08},orange,MATTE);
    for(int j=0;j<5;j++)s.box({-.245f-j*.244f,1.246f,d*.725f},{.038,.39,.03},cab);
    s.rod({.731f,1.552f,d*.751f},{.815f,1.483f,d*.967f},.026,chrome,STEEL,7);
    s.box({.822f,1.47f,d*.972f},{.053,.162,.078},iron,METAL);
    for(float a:{-1.103f,-.438f,.664f}){
       V p(a,.347f,d*.683f);
       s.rod(p-Z*.109f,p+Z*.109f,.348f,iron,RUBBER,22);
       s.rod(p+Z*(d*.101f),p+Z*(d*.131f),.202f,chrome,STEEL,18);
       s.rod(p+Z*(d*.121f),p+Z*(d*.161f),.147f,cab,METAL,14);
       for(int j=0;j<17;j++){
          Local tire(s,pose(p,0,0,j*tau/17-21*t/.362f));
          s.box({0,.337f,0},{.073,.038,.238},iron,RUBBER);
       }
    }
    s.rod({1.063f,.981f,.592f*d},{1.142f,.981f,.592f*d},.112f,headlamp,LAMP);
    s.beam({.961f,.406f,d*.476f},{1.527f,.311f,d*.661f},.084f,.09,chrome,METAL);
 }
 s.box({.449,1.906,0},{1.223,.121,1.632},safety,METAL);
 s.box({.414,1.984,0},{1.103,.071,1.511},frost,SNOW);
 s.ell({-.768,1.341,0},{.645,.211,.682},ice,SNOW,18);
 s.box({1.059,1.01,0},{.106,.426,.814},iron,METAL);
 for(int i=0;i<5;i++)s.box({1.12f,.842f+.077f*i,0},{.021,.027,.769},chrome,STEEL);
 for(float z:{-.446f,.446f}){
   s.rod({.441f,1.931f,z},{.441f,2.048f,z},.096,iron,METAL);
   s.ell({.441f,2.092f,z},{.103,.126,.1},V(357,144,15)*(1.03f+.43f*sn(t*87+z*8)),LAMP,16);
 }
 s.grid(52,13,EDIT1,[&](float u,float v){
    float z=(u-.5f)*2.186f,x=1.572f-.268f*abs(z)+.432f*sq(v-.61f);
    return Point({x,.04f+.797f*v,z},blade,u,v);
 });
 s.rope([](float u){float z=(u-.5f)*2.186f;return V(1.643f-.268f*abs(z),.835,z);},.041,chrome,STEEL,26,6);
 for(float d:{-1.f,1.f}){
    s.rod({1.36f,.73f,d*1.076f},{1.36f,1.142f,d*1.076f},.019,safety,METAL,6);
    s.ell({1.36f,1.147f,d*1.076f},{.032,.047,.032},headlamp,LAMP,8);
 }
 // The blade forces the bank up and outwards. After release individual clods follow ballistics.
 for(float d:{-1.f,1.f}){
    s.box({.537f,1.309f,d*.788f},{.311,.033,.026},chrome,METAL);
    s.box({.741f,1.297f,d*.81f},{.113,.049,.021},iron,METAL);
    s.box({.409f,1.075f,d*.766f},{.899,.103,.028},blade,METAL);
    s.box({-.714f,1.451f,d*.698f},{1.356,.044,.122},frost,SNOW);
    s.box({-.71f,.866f,d*.716f},{1.167,.025,.026},ice,METAL);
    s.box({-.71f,1.014f,d*.716f},{1.167,.025,.026},ice,METAL);
    for(int j=0;j<8;j++)s.beam({-.212f-.143f*j,1.02f,d*.731f},{-.301f-.143f*j,.865f,d*.731f},.048,.032,ice,METAL);
    s.rod({1.048f,1.287f,d*.31f},{1.061f,1.632f,d*.541f},.017f,iron,METAL,6);
    s.box({1.018f,1.327f,d*.391f},{.062,.035,.397},iron,METAL);
    s.ell({1.173f,.943f,d*.462f},{.059,.064,.057},blade,LAMP,10);
    s.rod({-.214f,1.109f,d*.548f},{-.214f,1.867f,d*.548f},.062,chrome,STEEL,12);
    s.rod({-.214f,1.862f,d*.548f},{-.275f,1.925f,d*.548f},.071,iron,METAL,12);
 }
 s.box({1.016,1.547,0},{.072,.561,.044},iron,METAL);
 s.box({1.085,1.721,0},{.115,.048,1.451},cab,METAL);
 for(int j=0;j<5;j++)s.ell({1.017f,1.937f,-.531f+j*.262f},{.045,.037,.046},V(446,184,41),LAMP,10);
 for(float z:{-.504f,.507f}){
   s.box({1.088f,.536f,z},{.184f,.131f,.252f},chrome,STEEL);
   s.rod({.557f,1.625f,z*1.562f},{.776f,1.604f,z*1.562f},.023,iron,METAL,8);
   s.rod({.583f,1.422f,z*1.562f},{.823f,1.471f,z*1.562f},.023,iron,METAL,8);
   s.ell({.832f,1.561f,z*1.874f},{.039,.145,.079},iron,METAL,14);
 }
 for(int i=0;i<1592;i++){
    float d=i%2?1:-1,k=frac(noise(i)+t*(5.41f+1.74f*noise(i,9))),size=.006f+.037f*P4(noise(i,21));
    V p(1.691f-.70f*k+.158f*randpm(i,3),.106f+(.293f+.427f*noise(i,7))*4*k*(1-k),d*(.67f+.196f*randpm(i,1)+1.38f*k));
    float r=size*window(0,.12,.76,1,k);
    s.ell(p,{r,r*.76f,r*1.35f},frost,EDIT6,5);
 }
}
float mountains(float x,float z){
 // Ridged strata and a slope snowline, informed by the local mountain study in unit 12.
 float T=-26;
 for(int i=-6;i<=6;i++){
    float xx=x-i*17.8f-6.4f*randpm(i);
    float zz=z+48.1f+13.43f*randpm(i,13);
    float h=8.12f+19*noise(i,41);
    T=max(T,h-.41f*sqrt(sq(xx)*1.34f+sq(zz)*.827f)-.676f*max(abs(xx+.32f*zz),abs(zz)));
 }
 float n=0,g=.071f,w=7.39f;
 for(int i=0;i<6;i++){n+=w*(.326f-abs(n2(x*g+.28f*z*g,g*z*.871f+41*i)));w*=.51f;g*=2.109f;}
 return T+n-24.71f*S(-33,-21,z)+.891f*ridge(x*.77f+z*.328f,z*.562f);
}
void alpine(Salon& s,float t){
 s.grid(499,123,EDIT3,[&](float u,float v){
    float x=182*u-93,z=-90+69*v;return Point({x,mountains(x,z),z},rock,x,z);
 });
 // A looser stone pinnacle is pulled upright in the eye of the hitch.
 float stand=s.control?0:S(.503f,.926f,t);
 s.grid(123,60,EDIT4,[&](float u,float v){
    float a=u*tau,y=-13.81f+v*(20.71f+3.641f*stand);
    float h=1-v,r=h*(11.14f+3.311f*ridge(sn(a)*3.37f,cs(a)*3.17f+v*2.7f)+1.21f*n2(58*u,14*v)+2.1f*cs(6*a+.8f*sn(v*8)))+.61f*sn(pi*v)*n2(17*u,v*23);
    float x=-5.24f*(1-stand)*v+sn(a)*r-1.814f*sn(pi*v)+.183f*sn(v*12);
    return Point({x,y,-14.39f+cs(a)*r},rock,a*8,y);
 },true);
 for(int j=0;j<2;j++){
    s.grid(188,35,EDIT5,[&](float u,float v){
       float x=-82+169*u,z=-28+66*v;
       float h=-12.912f+4.021f*ridge(x*.113f,z*.136f)+j*4.151f;
       return Point({x,h,z},C(0xadbed5),x,z);
    });
 }
}
}
void ridgeway(Salon& s){
 using namespace pass;
 float t=s.t,reveal=S(.064f,.594f,t),close=S(.762f,1.14f,t);
 Cord c(t,s.control),actual(t,false);
 float distance=14.27f+t*21.14f;
 Frame guide=actual.road(actual.station(distance));
 Frame rider=c.road(c.station(distance));
 V aim=mix(guide.p+V(.481,1.268,0),V(-.22f,12.196f,0),reveal);
 V eye=aim+mix(V(4.112f,1.39f,6.716f),V(15.24f-26.12f*S(.351,.979,t),6.12f,58.18f-3.26f*close),reveal);
 s.cam=View(s.W,s.H,eye,aim,.891f);
 s.lamp(mix(rider.p,V(0,11,0),reveal),{-.812f,.71f,-.31f},13.9f+37.61f*reveal,1680,104);
 s.key={1.093f,.724f,.379f};s.fill={.571,.628,.771};s.glance={.162,.128,.091};s.sky={.136,.157,.183};
 s.glow=.186f;s.threshold=204;s.vignette=.169f;s.grain=2.138f;s.focus=len(eye-aim);s.iris=1.124f;
 alpine(s,t);drifts(s,c,c.station(distance+1.7f));machine(s,rider,t);
 V sun=unit({-.513f,.177f,-1.f});
 s.expose([&](Surface a,Light l,float d){
    float haze=S(s.focus+1,s.focus+39,d),halation=P8(sat(dot(-a.view,sun)));
    if(a.mat==EDIT1)a.c=mix(blade,iron,S(.389f,.37f,abs(frac(a.u*8+a.v*.72f)-.5f))*S(.242,.192,a.v));
    V out=s.shade(a,l);
    if(a.mat==EDIT3||a.mat==EDIT4){
       float strata=ridge(a.u*2.074f,a.v*.56f)+.26f*n2(a.u*14+a.v*4,a.v*9.78f);
       float line=S(.311f,.596f,a.n.y+.31f*strata+.14f*S(4,14,a.p.y));
       V c=mix(C(0x414052),frost,line);
       out=c*(V(.324,.419,.589)+V(.199,.203,.224)*pos(a.n.y)+V(1.086,.642,.415)*pos(l.nd)*l.sh)*(.93f+.244f*strata);
       if(a.mat==EDIT4)haze*=.627f;
    }
    if(a.mat==SNOW){
       float r=abs(a.v);
       if(r<.866f){
          float track=S(.117f,.057f,abs(r-.573f))+.61f*S(.024f,.008f,abs(r-.759f));
          out*=1-.291f*track;
          out=mix(out,V(231,142,63),.946f*S(.048f,.016f,r)*S(.41f,.25f,triwave(a.u*.571f)));
       }
       out*=.942f+.084f*n2(a.u*48,a.v*44);
    }
    if(a.mat==HAIR)out+=V(41,53,65)*l.rim;
    if(a.mat==EARTH)out=mix(out,C(0x7384a3),S(.13,.772f,n2(a.u*4,a.v*2))*.632f);
    if(a.mat==EARTH)out*=.73f+.19f*n2(a.u*6.71f,a.v*16.4f)+.064f*sn(a.v*21+a.u*2);
    if(a.mat==EDIT5)out=mix(C(0x5c7aab),C(0xdac7c5),.66f+.424f*ridge(a.u*.161f,a.v*.33f));
    if(a.mat==GLASS){
       float glassline=dot(a.p-rider.p,rider.y)-1.505f;
       out+=V(83,102,131)*(S(-.214f,.182f,glassline)+.483f*g(glassline,.072f,.051f));
       out+=V(68,85,102)*(g(l.ref.y,.182f,.162f)+.321f*sat(.858f-4*abs(l.ref.y+.016f)));
    }
    if(a.mat==GLASS||a.mat==METAL)out+=V(161,105,51)*P4(pos(l.ref.x-.181f));
    if(a.mat==HAIR)out*=1.16f;
    if(a.mat==SNOW||a.mat==HAIR){
      out+=V(114,69,34)*(S(11.f,26.f,a.p.y)*S(-.42f,.36f,a.n.y)*(.27f+.73f*l.sh));
    }
    V air=mix(C(0xa7b9d7),V(295,218,162),halation);
    if(a.mat==EDIT4||a.mat==EDIT3)out=mix(out,C(0xe4c6bb),S(.9f,-11.31f,a.p.y)*.761f);
    return mix(out,air,haze*.589f)+V(45,21,11)*halation*haze;
 },[&](V r){
    float k=P16(sat(dot(sun,r)));
    V sky=mix(C(0xffceb2),C(0x6489bf),S(.036f,.465f,r.y));
    return sky+V(86,66,27)*k+V(387,317,214)*S(.9991f,.99951f,dot(sun,r));
 });
 s.finish();
}
