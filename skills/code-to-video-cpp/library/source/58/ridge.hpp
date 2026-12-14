#pragma once
#include "portrait.hpp"
namespace ridge {
struct Mantle{
 Lens& s;Actor A;float f,wind,turn,pull,flick,step,reach,seat;
 V pelvis,head,body,rgt,lft,belay,ledge;
 V skin=rgb(0xba704a),jacket=rgb(0xf5a321),rebel=rgb(0xfd381a),hem=rgb(0x142c40);
 Mantle(Lens& s):s(s),A{s},f(s.f){
  wind=window(12,25,31,45,f);turn=window(29,49,63,87,f);pull=S(53,68,f);flick=S(63,81,f);
  step=S(122,141,f);reach=S(87,111,f);seat=S(116,127,f);
  head={-134+27*turn+41*step,119+9*sn(f*.06f)+37*turn-23*step,-21-57*turn-19*flick+51*step};
  body=head+V(8+32*step,30-16*step,-200+38*step-13*g(f,117,4));pelvis=body+V(151,82,-418);
  A.skull=pose(head,.092f+1.07f*turn+.11f*S(80,110,f)+.23f*window(90,103,114,128,f),.49f-.51f*turn+.07f*step+.13f*window(90,103,114,128,f),.11f-.29f*turn+.05f*sn(.061f*f));
  A.gaze=mix(V(-55,-86,418),V(2410,109,-162),window(22,34,58,72,f));
  A.gaze=mix(A.gaze,V(98,-124,371),window(90,101,112,123,f));
  A.female=.91f;A.hair=rgb(0x301817);A.iris=rgb(0x548a6d);A.skin=skin;A.flush=rgb(0xb54834);A.lips=rgb(0x9f3424);
  A.blink=window(17,21,23,30,f)+window(70,73,75,81,f)+window(116,119,120,124,f);A.alarm=.14f+.23f*step;A.brow=1.7f*cs(.083f*f);
  A.smile=.82f*window(69,86,102,130,f)+.22f*seat;A.pout=.83f*wind;
  A.open=.14f+.46f*A.smile+.16f*step;A.cheeks=.46f*wind;
  rgt={241-115*reach,-89-16*reach+8*seat,-43+84*reach+62*sn(pi*reach)-7*seat};
  lft={-179,-88,20};
  ledge=s.control?V(1720,1070,-3460):V(6330,8341,-11538);
  belay=ledge+V(-71,86,835);
 }
 float crest(float x){return -164+3.2f*sn(.052f*x)+.068f*(x-121);}
 float ledgeLip(float x,float y){
  float v=y-crest(x);
  return window(17,51,164,203,x)*window(-24,-10,4,36,v)*(26.5f+3.1f*sn(.123f*x)+1.35f*fnoise(x*.16f,y*.12f));
 }
 float top(float x,float y){
  return ledgeLip(x,y)-64*S(175,215,x)+2.25f*fbm(x*.033f,y*.032f)+2.78f*sn(.037f*x+.011f*y)+.17f*min(0.f,y+166);
 }
 void granite(){
  s.grid(282,97,STONE,[&](float u,float v){
    float x=1050*(u-.5f),y=-353+248*v+sn(.04f*x)*3+4*sn(.015f*x);
    float seam=ledgeLip(x,y);
    V granite=mix(rgb(0xaa8e75),rgb(0xc3b39c),S(2,23,seam));
    granite*=1-.44f*g(seam,8,6.4f)*S(-4,-11,y-crest(x));
    return Point({x,y,top(x,y)},granite,x,y);
  });
  s.grid(181,28,STONE,[&](float u,float v){
    float x=1050*(u-.5f),y=-105+sn(.04f*x)*3+4*sn(.015f*x);
    return Point({x,y-98*v+23*sn(.031f*x)*v,top(x,y)-640*v},rgb(0x625653),x,640*v);
  });
  for(int i=0;i<352;i++){
    float x=randpm(i,562)*337,y=-114-136*noise(i,272),r=.55f+3.4f*high(noise(i,68));
    s.egg({x,y,top(x,y)},V(r*1.5f,r,r*.71f),mix(rgb(0x7b6353),rgb(0xd8c0a0),noise(i,81)),STONE,6,4,pose({},randpm(i,148),randpm(i,78)));
  }
 }
 float river(float y)const{return 1560+3260*sn(y*.00036f)+1490*sn(y*.00062f+.47f)+514*sn(y*.00097f);}
 float hill(float x,float y)const{
  float p=x*.000167f,q=y*.000137f;
  float d=abs(x-river(y));
  float A=fbm(p,q)+.71f*fbm(1.7f*p-q,p+1.7f*q);
  float bank=d+1810*A*S(1273,5500,d);
  float ridge=abs(fbm(p*1.7f,q*2.2f))+.47f*abs(fbm(p*4.6f,q*4.5f));
  float height=3830*S(473,5400,bank)+9730*S(5640,15840,bank)+4900*S(1520,12600,bank)*ridge;
  return -28340+min(17340.f,height)+112*A;
 }
 void precipice(){
  // Valley floor and layered arêtes share the channel station, with level water
  // revealed where the eroded height field falls below the flood surface.
  s.grid(314,219,SLATE,[&](float u,float v){
    float y=v*50000-7950;float x=(u-.5f)*60100+river(y)*g(u,.5f,.148f),z=hill(x,y);
    float q=fbm(x*.00051f,y*.00046f);
    V c=mix(rgb(0x1d5755),rgb(0x465443),S(-27400,-22800,z));
    c=mix(c,rgb(0x9c8063),S(-24340,-14810,z+q*1750));
    return Point({x,y,z},c,x*.0076f,y*.0076f);
  });
  s.grid(22,26,POOL,rgb(0x75e1db),967,831,[&](float u,float v){return V((u-.5f)*66500,v*43600-8920,-27740);});
  for(int j=0;j<198;j++){
    float x=randpm(j,132)*14000,y=noise(j,53)*26000-5400,z=hill(x,y);
    if(z<-27740||z>-15710)continue;
    float r=69+112*noise(j,416);
    V root(x,y,z-74);
    s.tube(2,4,SLATE,rgb(0x214436),[&](float u){return root+Z*r*(u*2.6f);},[&](float u){return r*(1-u);});
  }
 }
 void outcrop(V p,V r,int seed,int n){
   s.grid(n,n/2,SLATE,[&](float u,float v){
    float a=tau*u,b=pi*(v-.5f);
    float q=sn(a),d=cs(a),jitter=fnoise(q*5+seed*3,d*5+2*v);
    float k=powf(pos(cs(b)),.29f)*(1+.21f*jitter+.078f*sn(13*a+seed));
    V t={q*k,d*k,sn(b)+.07f*sn(8*a)*k+.11f*jitter};
    V c=mix(rgb(0x71645a),rgb(0xb6986c),.65f+.35f*jitter);
    return Point(p+t*r,c,a*120+31*seed,v*140);
   },true);
 }
 void limb(V a,V b,V c,float r,float r2,V colour,Material material,int n=22){
   V u=unit(b-a),v=unit(c-b);
   V side=unit(cross(u,v));if(len(side)<.1f)side=unit(cross(u,Z));
   s.grid(n,25,material,[&](float t,float q){
     V p=q<.5f?spline(2*a-b,a,b,c,q*2):spline(a,b,c,2*c-b,q*2-1);
     V dir=unit(mix(u,v,S(.35f,.65f,q))),axis=unit(cross(side,dir));
     float radius=mix(r,r2,q)*(.97f+.096f*sn(pi*q*2)+.18f*g(q,.69f,.13f)+.041f*g(q,.5f,.034f));
     float rads=tau*t;
     return Point(p+(side*cs(rads)+axis*sn(rads)*.9f)*radius,colour,rads*r,q*len(c-a));
   },true);
 }
 void partner(){
   s.grid(73,26,SLATE,[&](float u,float v){
    float x=-1440+12940*u, y=3330*(v-.5f), r=fbm(x*.0018f,y*.0021f);
    float z=144*r-5600*S(0,-1440,x)-3890*S(880,1730,abs(y))+1620*S(802,5910,x);
    return Point(ledge+V(x,y,z),rgb(0x92816e),x*.048f,y*.043f);
   });
   outcrop(ledge+V(1740,664,-749),{943,1162,1610},912,38);
   V foot=ledge+Z*178,hip=foot+V(0,27,734),chest=hip+V(125*pull,23,417),hat=chest+Z*284;
   for(float d:{-1.f,1.f}){
    V ankle=foot+V(260*d,102*d,0),knee=hip+V(d*293,-231,-357);
    limb(hip+X*(113*d),knee,ankle,113,72,hem,CLOTH,10);
    s.egg(ankle+V(0,-80,-43),{94,179,69},hem,SKIN,9,6);
    V hand=belay+V(158*d,-226-64*d,169+d*pull*124);
    limb(chest+X*d*159,hip+V(369*d,-127,247),hand,90,65,rebel,CLOTH,10);
    s.egg(hand,{77,66,99},rgb(0xf4be71),HAND,8,6);
   }
   s.egg(hip+V(0,0,221),{221,166,377},rebel,CLOTH,19,11);
   s.egg(hat,{137,151,131},rgb(0xffc338),SILK,15,9);
   s.egg(hat-Y*90-Z*65,{102,94,96},skin,SKIN,11,7);
   s.egg(hat-Y*55+Z*54,{143,178,69},rgb(0xfdfac7),TAPE,15,8);
   for(int j=0;j<5;j++)s.tube(24,6,THREAD,rgb(0xc43f1b),[&](float u){
    return foot+V(-370+205*sn(u*tau),33+201*cs(u*tau),j*17+36*sn(12*u));
   },17.f);
   // Rope carries a travelling kink from the belayer to the climber.
   V start=pelvis+V(93,2,69),end=belay+V(-176,-91,193*pull);
   s.tube(138,11,THREAD,rebel,[&](float t){
    float amp=sn(pi*t),k=g(t,1.31f-(f-51)*.047f,.176f);
    V q=mix(start,end,t);
    q+=V(897-554*pull+931*k,460-295*pull-481*k,-227)*amp;
    q.x+=53*sn(18*t-.113f*f)*amp*(1-pull);
    return q;
   },[&](float t){return 11.4f+14*t;});
 }
 void hair(){
   Local place(s,A.skull);
   // Under shell, liner, vent panels and stitched chin straps.
   s.egg({0,40,-35},{74,86,76},A.hair,HAIR,36,22);
   s.grid(71,21,SILK,[&](float u,float v){
     float a=tau*u,b=v*pi*.5f;
     float h=13+23*cs(a)+2*sn(a*4);
     V p=V(84*sn(a)*cs(b),h+(125-h)*sn(b),-8+97*cs(a)*cs(b));
     return Point(p,v<.064f?hem:rgb(0x38a79c),a,b);
   },true);
   for(float d:{-1.f,1.f}){
    s.arc({72*d,36,20},{72*d,-15,28},{57*d,-84,28},{4*d,-89,29},3.87f,hem,HAIR,22,8);
    s.egg({d*69,-19,25},{6,9,4},rgb(0xe1ac4b),METAL,9,6);
    for(int j=0;j<54;j++){
     float a=.36f+noise(j,7,d)*.83f;
     V p={d*(22+41*a),42+12*a,69-19*a};
     V q={d*(33+34*a),22-31*a,73-25*a};
     float toss=(d>0?wind:wind*.25f);
     q+=V(19*toss,25*toss+sn(f*.15f+j)*1.1f,6*toss);
     s.arc(p,p+V(16*d,-2,5),q+V(8*d,14,8),q,[=](float t){return (1.03f-t)*(.7f+3*noise(j,34));},mix(A.hair,rgb(0x88421b),.43f*noise(j,32)),HAIR,10,5);
    }
    
   }
   for(int k=0;k<13;k++){
    float j=randpm(k,1)*4;
    V p={20+j,46,84};
    V q={13+j+9*sn(.1f*f)+53*wind,1+j+27*wind,81-j};
    s.arc(p,p+V(-19,5,14),q+V(9+22*wind,14,13),q,[](float t){return 1.26f*(1-t);},A.hair,HAIR,16,5);
   }
 }
 // Four independent catches. Fix the distal landing to the seam; solve
 // the two inner links backwards as the wrist loads and the elbow lifts.
 void catchFinger(int j,V mcp){
   constexpr float times[]={109,112,116,121},bends[]={.67f,.81f,.71f,.54f};
   float catchFrame=times[j];
   float hook=S(catchFrame-10,catchFrame,f);
   float weight=S(catchFrame,catchFrame+5,f);
   float arriving=S(88,99,f);
   float u=(j-1.5f),x=126+u*21.4f;
   float y=crest(x)-15+4*(j==3);
   float r=10.1f-.95f*(j==3);
   constexpr float rest[]={5.52f,6.44f,4.74f,0.f};
   V landing={x,y,top(x,y)+3.85f+rest[j]};
   V target=landing+V(3.8f*u,-5+2*j,46-3.f*j)*(1-hook);
   V q=unit(V(.031f*u,-1,-(.27f+hook*bends[j]+.16f*weight+.62f*(1-arriving))));
   // If the wrist is still travelling the fingertip follows the hand first.
   V follow=mcp+unit(V(u*.113f,-1,.14f+.24f*sn(.31f*f+j)))*(69-7*(j==3));
   V oldTarget=mcp+V(1.1f*u,-62+7*(j==3),-25);
   V tip=mix(mix(oldTarget,follow,arriving),target,S(99,catchFrame-1,f));
   float link1=31+2*(j==1)-4*(j==3),link2=23+2*(j==1)-3*(j==3);
   V dip=tip-q*(20-2*(j==3));
   V dir=unit(dip-mcp),pole=unit(Z-dir*dot(dir,Z));
   float D=clamp(len(dip-mcp),.1f,link1+link2-.01f);
   float t=(sq(link1)+sq(D)-sq(link2))/(2*D);
   V pip=mcp+dir*t+pole*sqrt(pos(sq(link1)-sq(t)));
   
   auto curve=[&](float u){
    if(u<.28f)return spline(tip*2-dip,tip,dip,pip,u/.28f);
    if(u<.61f)return spline(tip,dip,pip,mcp,(u-.28f)/.33f);
    return spline(dip,pip,mcp,mcp*2-pip,(u-.61f)/.39f);
   };
   float gap=1e5f;
   auto surface=[&](float t,float a,float extra){
    V p=curve(t),d=unit(curve(t+.006f)-curve(t-.006f));
    V side=unit(X-dot(d,X)*d),back=unit(cross(side,d));
    float radius=r*(1+.12f*g(t,.29f,.052f)+.15f*g(t,.6f,.078f)-.12f*g(t,.46f,.08f));
    float cap=sqrt(pos(1-sq(pos(1-t/.151f))));
    float load=weight*g(t,.11f,.23f);
    V w=p+side*(sn(a)*radius*cap*(1+.12f*load))+back*(cs(a)*radius*cap*(1-.17f*load)+extra);
    // The pad yields along the granite normal while the nail stays convex.
    float z=top(w.x,w.y);if(t<.25f)gap=min(gap,w.z-z);
    w.z=max(w.z,z+.065f);
    return w;
   };
   s.grid(27,43,j==1||j==3?SHIELD:HAND,[&](float v,float t){
    V p=surface(t,v*tau,0);
    V c=mix(skin,rgb(0xd69369),.51f);
    c=mix(c,rgb(0xffdaad),weight*g(t,.145f,.188f)*.57f);
    c*=1-.11f*g(t,.29f,.032f)-.13f*g(t,.602f,.035f);
    return Point(p,c,v*r*tau,t*82);
   },true);
   s.grid(14,10,NAIL,[&](float u,float v){
    float k=u*2-1,t=.063f+.032f*k*k+v*(.164f-.061f*k*k);
    V c=mix(rgb(0xffe8cc),rgb(0xe59a79),S(.13f,.27f,v)*(1-.67f*weight));
    return Point(surface(t,.62f*k,.39f+.51f*sn(pi*v)*sn(pi*u)),c,u,v);
   });
   if(getenv("GRIP_TRACE"))fprintf(stderr,"%d %d %.2f %.2f %.2f %.2f %.3f %.2f %.2f %.2f %.2f\n",s.f,j,tip.x,tip.y,tip.z,weight,len(tip-landing),len(pip-mcp),len(dip-pip),len(tip-dip),gap);
 }
 void grip(V w,float d,V e){
   float motion=d>0?reach:0;
   float tension=d>0?sn(pi*motion):0;
   V hand=w+V(0,-20,8);
   V U=unit(e-w);
   auto centre=[&](float t){return cubic(w+U*26,w+U*6+Z*8,w+V(0,-24,12),w+V(0,-47,12),t);};
   s.grid(38,26,HAND,[&](float u,float t){
    float a=tau*u,r=28+16*S(.15f,.93f,t);
    V d=unit(centre(t+.01f)-centre(t-.01f));
    V side=unit(X-d*dot(X,d)),top=unit(cross(d,side));
    V p=centre(t)+side*(r*sn(a))+top*((24-11*t+1.7f*t*sn(12*a))*cs(a));
    return Point(p,skin,a*r,(1-t)*116);
   },true);
   V tip0=hand+V(-46*d,-19,-28);if(d>0)tip0+=V(-11,-4,-3)*seat;
   ringFinger(s,tip0,tip0+V(-6*d,7,23),hand+V(-28*d,-3,4),w,unit(V(-d,.11f,.64f)),12,skin,.21f);
   for(int j=0;j<4;j++){
    float ofs=(j-1.5f)*21*d;
    V knuckle=hand+V(ofs,-15,5);
    float len=27+3*j-9*(j==3);
    V mid=knuckle+V((j-1.4f)*d*1.7f,-len,6.5f+tension*8);
    V dip=mid+V(1,-20-7*tension,-9+13*tension);
    V last=dip+V(-1,-17,-9+14*tension);
    float floor=top(last.x,last.y)+6;
    last.z=mix(floor,last.z,tension);dip.z=max(dip.z,top(dip.x,dip.y)+9);
    V colour=mix(skin,rgb(0xe7b590),.23f);
    s.egg(knuckle,{11.4f,17,11.2f},colour,HAND,11,8);
    if(d>0){catchFinger(j,knuckle);continue;}
    ringFinger(s,last,dip,mid,knuckle,Z,10.6f-.4f*(j==3),colour,.46f,(j==1||j==3)?SHIELD:HAND);
    V normal=unit(cross(X,dip-last));
    s.grid(11,9,NAIL,[&](float u,float v){
     float k=u*2-1,t=.19f+.12f*k*k+(.55f-.2f*k*k)*v;
     V p=mix(last,dip,t)+X*(k*5.87f)+normal*(11.64f-1.78f*k*k-.6f*sq(v-.56f));
     return Point(p,mix(rgb(0xffeee4),rgb(0xe4a283),S(.13f,.21f,v)),u,v);
    });
   }
 }
 void arm(float d){
   V shoulder=body+V(147*d,17,8),w=d<0?lft:rgt;
   if(d>0)shoulder+=V(25*step,-35*seat,48*step-21*g(f,117,5));
   V delta=w-shoulder,axis=unit(delta),out=V(1.4f*d,-.38f,-.6f);
   float L=len(delta),t=(L*L+260*260-233*233)/(2*L);
   V e=shoulder+axis*t+unit(out-axis*dot(out,axis))*sqrt(pos(260*260-t*t));
   limb(shoulder,e,w,51,31,skin,SKIN);
   s.egg(shoulder,{74,69,74},jacket,CLOTH,18,14);
   s.tube(12,24,CLOTH,jacket,[&](float u){return mix(shoulder,e,u*.42f);},[](float u){return 64-7*u+3*sn(u*16);});
   for(int j=0;j<3;j++){
    s.tube(8,18,TAPE,j==1?rgb(0x449997):hem,[&](float u){return spline(shoulder,e,w,2*w-e,1-(.06f+.021f*j+.024f*u));},31.7f);
   }
   grip(w,d,e);
 }
 void action(){
  s.grid(43,26,CLOTH,[&](float u,float v){
    float a=tau*u;V mid=mix(body,pelvis,v);
    float w=140+58*g(v,.18f,.31f)-17*v+3*sn(v*31+5*sn(a));
    V p=mid+V(w*sn(a),(.6f*w+21)*cs(a),0);
    float strap=S(17,12,abs(p.x-mid.x-110))*S(.13f,.72f,v);
    return Point(p,mix(jacket,hem,strap),a*115,v*415);
  },true);
  s.egg(body+V(0,0,-6),{167,108,58},jacket,CLOTH,28,12);
  s.egg(pelvis,{159,124,172},hem,CLOTH,22,13);
  s.egg(pelvis+Z*112,{158,134,39},rgb(0x232931),TAPE,21,9);
  for(float d:{-1.f,1.f}){
   V knee=pelvis+V(d*271,-186,-354),ankle=knee+V(-48*d,-107,-421);
   limb(pelvis+X*73*d,knee,ankle,99,63,hem,CLOTH,12);
   arm(d);
  }
  A.neck(body);A.head();hair();
  for(int j=0;j<99;j++){
   float t=lin(113+noise(j,41)*12,147,f);
   if(t<=0||t>=1)continue;
   V p={rgt.x+(32+39*t)*randpm(j,16),-97+99*t*noise(j,54),26+66*sn(pi*t)-212*t*t};
   float r=(.24f+1.14f*noise(j,43))*sn(t*pi);
   s.egg(p,{r,r*.78f,r*.89f},rgb(0xf9eedd),DUST,6,4);
  }
 }
 V develop(Surface a,int x,int y){
  V p=a.p,n=a.n,v=a.view,dir=unit(s.light.f.p-p);
  float depth=-p.z;
  if(a.mat==SLATE||a.mat==POOL){
   float t=fbm(.11f*a.u,.11f*a.v),detail=speck(a.p*.05f),q=speck(a.p*.009f);
   V c=albedo(a.c);
   float light=sat(dot(n,unit(V(-.62f,.32f,.71f)))+.18f);
   c=c*(.89f+.31f*t+.27f*q+.18f*detail)*(V(.31f,.44f,.63f)+s.key*(light*.81f));
   if(a.mat==POOL)c=V(.19f,.73f,.69f)*(.92f+.1f*t);
   if(a.mat==SLATE&&depth<15300)c*=1-.68f*g(p.x,ledge.x+149,460)*g(p.y,ledge.y+199,520);
   return mix(c,V(.061f,.152f,.269f),.67f*S(2610,30000,depth));
  }
  if(a.mat==EYE)return eyeLight(a,A.iris,s.key,dir,s.sky,s.visible(p,n,dot(n,dir)),1.2f);
  if(a.mat==STONE){
    float x=a.u,y=a.v;
    float seam=y-crest(x);
    a.c*=1-.47f*S(-13,-20,seam)*S(-38,-23,seam)*window(27,52,164,198,x);
    float q=fbm(x*.067f,y*.068f),t=fbm(x*1.01f,y*.96f),z=fnoise(x*.43f+17,y*.54f);
    a.n=unit(n+V(q*.16f,t*.29f,z*.29f));
    a.c*=.91f+.24f*t+.17f*q+.19f*z;
    float mark=S(.69f,.074f,abs(q-.1f))*g(y,-165,39)*max(g(x,-185,61),g(x,141,48));
    a.c=mix(a.c,rgb(0xf2e7d5),.59f*mark);
   }
   if(a.mat==THREAD){
    a.c*=.94f+.12f*sn(a.u*.46f+a.v*1.4f);
    return albedo(a.c)*1.7f+V(.06f,.021f,.012f)*sat(n.z);
   }
   if(a.mat==FACE){
    a.c=mix(a.c,rgb(0x743628),.43f*S(.44f,.73f,fnoise(a.u*.62f,a.v*.67f))*g(a.v,-13,12));
   }
   if(a.mat==HAND||a.mat==SHIELD){
    float chalk=S(.05f,1.23f,fbm(a.u*.33f,a.v*.31f)+.5f)*S(71,0,a.v);
    a.c=mix(a.c,rgb(0xffedcc),.54f*chalk);
    if(a.mat==SHIELD){
     float q=a.v+.9f*sn(a.u*.11f);
     float tape=window(20,20.8f,39,39.9f,q);
     a.c=mix(a.c,rgb(0xe6e7da)*(.94f+.06f*sn(q*3.6f)+.068f*fnoise(a.u,2*q)),tape);
    }
   }
   if(a.mat==SILK&&a.v<1.58f){
    float vent=S(1,.82f,sq((frac(a.u*2.9f)-.5f)/.18f)+sq((a.v-.58f)/.23f));
    a.c=mix(a.c,rgb(0x1e3035),vent);
   }
   if(a.mat==TAPE||a.mat==CLOTH)a.c*=1+.094f*fnoise(a.u*1.27f,a.v*1.37f);
   if(a.mat==NAIL)a.c=mix(a.c,rgb(0xaa5543),.19f);
   V c=s.shade(a,x,y,.71f,a.mat==SKIN?.23f:.11f,a.mat==SILK?.27f:.052f);
   if(depth>1200)c=mix(c,V(.16f,.3f,.5f),S(1200,28000,depth)*.39f);
   return c;
 }
 void run(){
  V eye={-7+34*s.t+47*S(90,118,f),-151+13*sn(.04f*f)-128*S(90,119,f),363+25*turn+3*step-33*S(90,121,f)};
  s.camera(eye,V(-12+19*turn+19*S(91,116,f),20+19*turn-54*S(96,119,f)+35*step,-123),16.83f,roll(Y,-.074f+.044f*sn(f*.034f)));
  s.aperture=.94f;s.keep=120;s.maxdisc=2;s.focus=414;
  s.shadows(1308,{-1150,-900,1640},{8,14,-86},1.81f);
  s.sky={.24f,.33f,.52f};s.bounce={.23f,.17f,.17f};s.key={1.64f,1.31f,1.05f};
  s.rim=V(.38f,.52f,.87f);s.rimDir=unit(V(.7f,.46f,-.69f));s.contrast=1.083f;s.bias=2.54f;s.grain=1.13f;s.falloff=.86f;
  precipice();partner();granite();action();
  s.shoot([&](Surface a,int x,int y){return develop(a,x,y);},[&](int,int){return V(.23f,.44f,.66f);});
  s.focusPull();s.print();
 }
};
}
inline void ridgeShot(Lens& s){ridge::Mantle(s).run();}
