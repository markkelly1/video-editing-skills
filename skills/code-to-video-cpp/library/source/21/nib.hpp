#pragma once
// A correction pen on dark coated stock. Skip the dry return stroke.
struct Nib{
 Canvas &p;float f,extension;
 V black=rgb(0x080911),graphite=rgb(0x171826),wax=rgb(0xfaf9e9),pearl=rgb(0xbac1c6);
 Nib(Canvas &p,float time):p(p),f(143*time){}
 template<class Fn>void dash(U k,Fn path,int segments,float r,float power=1,bool skip=false,V color=V(-1)){
  if(color.x<0)color=wax;
  if(skip&&!p.control)return;
  V a;float w=0;V c;
  for(int j=0;j<=segments;j++){
   float t=float(j)/segments;V pos=path(t);
   V q=p.project(pos);float pressure=mix(.51f,1.09f,rnd(k*113+j));
   if(!p.control)pressure*=min(1.f,.31f+bell(t)*1.57f);
   float width=r*p.focal*q.z*(p.control?1:pressure);
   V col=mix(black,color,p.control?1.f:power*(.91f+.12f*rnd(k*811+j)));
   if(j&&(p.control||rnd(k*6599+j)>.097f)&&a.z<7&&q.z<7)p.segment(a,q,w,width,c,col,1,.00087f);
   a=q;w=width;c=col;
  }
 }
 void seam(U k,V a,V b,float r=.006f,float power=1,bool skip=false){
  V n=normal(unit(b-a));
  dash(k,[&](float t){return mix(a,b,t)+n*r*.49f*sn(k+unsigned(t*29));},23,r,power,skip);
 }
 void loop(U k,V o,V a,V b,float r=.006f,float power=1,bool skip=false){
  dash(k,[&](float t){return o+(a*cosf(t*TAU)+b*sinf(t*TAU))*(1+.0023f*sn(k+unsigned(t*92)));},91,r,power,skip);
 }
 void box(U k,V o,V a,V b,V c,float r=.005f){
  for(float s:{-1.f,1.f}){
   for(auto m:{array<V,3>{a,b,c},array<V,3>{b,c,a},array<V,3>{c,a,b}}){
    V u=m[0],v=m[1],x=o+s*m[2];V col=black;
    p.polygon({x-u-v,x+u-v,x+u+v,x-u+v},col);
    seam(k,x+v-u,x+v+u,r,.95f,s<0);
    seam(k+9,x-v-u,x-v+u,r*.63f,.55f,s<0);
    k+=35;
   }
  }
 }
 // A separate camera photographs the sitter once for this frame.
 vector<V> portrait(int w,int h){
  Canvas q(w,h,1);
  q.camera({.07f,0,4.5f},{0,.018f,.03f},31);
  q.clear(graphite);
  float surprise=ease(96,112,f),crossed=ease(99,115,f),lick=ease(109,121,f),wink=pulse(129,7,f);
  Pose H=Pose{{-.03f-.033f*lick,.04f+.07f*surprise,0}}.turn(Y,-.26f+.27f*ease(86,111,f)+.05f*sinf(.114f*f)).turn(Z,-.171f+.329f*lick);
  V violet=rgb(0x9597a3),ivory=rgb(0xf8fbec);
  for(int m=0;m<27;m++){
   float t=.5f+.106f*m;
   q.stroke(96,[&](float x){return V(t*1.57f*cosf(x*TAU),t*1.04f*sinf(x*TAU),-1.12f);},.0041f,m%4?violet*.53f:ivory*.56f);
  }
  auto shade=[&](V o,V a,V b,V c,V dye){
   q.oval(o,a,b,c,43,[&](V x,V n,float u,float v){
    float lit=dot(n,unit(V(-.34f,.83f,.67f)));
    return dye*(.72f+.27f*ease(-.62f,.24f,lit))+.05f*V(q8(sat(dot(n,unit(V(-.18f,.39f,1))))));
   });
  };
  V root={0,-.983f,-.049f};
  shade(root,X*.97f,Y*.44f,Z*.42f,black);
  for(int i=0;i<36;i++){
   float t=i*TAU/36;
   V u=X*cosf(t)+Z*sinf(t),v=X*sinf(t)-Z*cosf(t);
   V a=root+Y*.327f+u*.457f;
   shade(a,u*.248f,Y*.127f,v*.058f,ivory);
   q.egg(a+u*.137f+Y*.024f,u*.086f,Y*.075f,v*.053f,black);
  }
  shade(H(0,-.51f,0),H.x*.173f,H.y*.248f,H.z*.196f,ivory);
  shade(H.o,H.x*.477f,H.y*.581f,H.z*.441f,ivory);
  for(float s:{-1.f,1.f}){
   shade(H(s*.419f,-.129f,.007f),H.x*.099f,H.y*.15f,H.z*.081f,ivory);
   V jewel=H(.488f*s,-.248f,.101f);
   q.line(H(.478f*s,-.189f,.083f),jewel+V(.037f*s*sinf(.3f*f),-.159f,0),.008f,ivory);
   shade(jewel+V(.037f*s*sinf(.3f*f),-.159f,0),H.x*.055f,H.y*.091f,H.z*.045f,ivory);
   V o=H(.175f*s,.044f,.407f);
   float h=(.081f+.053f*surprise)*(s<0?1-wink*.91f:1);
   q.egg(o,H.x*.131f,H.y*(h+.012f),H.z*.056f,black);
   q.egg(o+H.z*.015f,H.x*.112f,H.y*h,H.z*.053f,white);
   V iris=o+H.z*.069f+H.x*(.021f-.077f*s*crossed);
   q.egg(iris,H.x*.051f,H.y*min(.071f,h),H.z*.014f,black);
   q.egg(iris+H.z*.015f+H.x*.018f+H.y*.014f,H.x*.012f,H.y*.016f,H.z*.007f,white);
   float a=.181f+.061f*surprise+.065f*s*lick;
   q.arc(H(s*.051f,a-.016f,.45f),H(s*.147f,a+.095f,.416f),H(s*.24f,a+.085f,.37f),H(s*.341f,a-.047f,.292f),.021f,black,1);
   for(int i=0;i<5;i++){
    float t=i*.23f;
    q.arc(o+H.x*(s*.104f)+H.y*h*t,o+H.x*(s*.14f)+H.y*h*t,o+H.x*(s*.16f)+H.y*h*t,o+H.x*(s*(.163f+.022f*t))+H.y*(h*t+.025f),.006f,black);
   }
   for(int i=0;i<9;i++){
    V a=H(s*(.228f+.009f*i),-.163f,.363f-.005f*i);
    q.line(a,a+H.x*.029f+H.y*.068f,.0029f,graphite);
   }
  }
  q.arc(H(.0f,.03f,.459f),H(-.066f,-.142f,.488f),H(-.109f,-.157f,.488f),H(.027f,-.139f,.492f),.009f,black,.45f);
  q.egg(H(.271f,-.199f,.359f),H.x*.019f,H.y*.018f,H.z*.018f,black);
  float y=-.259f-.043f*lick;
  V mouth=H(0,y,.404f);
  q.egg(mouth,H.x*(.087f+.088f*lick),H.y*(.045f+.093f*lick),H.z*.041f,black);
  q.arc(mouth-.14f*H.x,mouth+.052f*H.y,mouth+.061f*H.y,mouth+.14f*H.x,.013f,black);
  if(lick>0){
   V tip=mouth+H.vec({.067f*lick,-.134f*lick,.091f*lick});
   shade(tip,H.x*(.091f*lick),H.y*(.146f*lick),H.z*(.063f*lick),violet);
   q.arc(tip+(.11f*H.y+.051f*H.z)*lick,tip+H.z*.074f*lick,tip+H.z*.063f*lick,tip+(-H.y*.047f+H.z*.061f)*lick,.005f*lick,black);
   q.arc(tip-H.x*.089f*lick,tip-(H.y*.19f+H.x*.089f)*lick,tip+(-H.y*.19f+H.x*.089f)*lick,tip+H.x*.089f*lick,.007f*lick,black);
  }
  // Powder rolls and pin curls, miniature crown and alternating pearl tips.
  for(int j=0;j<3;j++)for(int i=0;i<12-j*2;i++){
   float t=(i+.5f)/(12-2*j)*PI;
   Pose C=H.translate({(.58f-.088f*j)*cosf(t),.069f+.51f*sinf(t)+j*.114f,.106f*j-.049f}).turn(Z,t*.17f);
   float r=.137f+.021f*sn(i*35+j*234);
   q.egg(C.o,C.x*r,C.y*r*1.15f,C.z*r,black);
   q.trace(86,[&](float a){
    float t=TAU*2.91f*a;return C(r*a*cosf(t),r*a*1.13f*sinf(t),r*sqrtf(1.003f-a*a));
   },[&](float t){return .003f+.018f*t;},[&](float t){return ivory;});
  }
  Pose top=H.translate({-.081f,.819f,.08f}).turn(Z,.19f);
  for(int i=0;i<7;i++){
   float t=-.21f+.07f*i;V a=top(t,0,.02f),b=top(t*1.44f,.136f+.057f*(i%2),0);
   q.line(a,b,.014f,ivory);q.egg(b,X*.03f,Y*.031f,Z*.02f,white);
  }
  q.line(top(-.24f,0,.03f),top(.24f,0,.03f),.021f,ivory);
  vector<V> im(w*h);
  for(int i=0;i<w*h;i++)im[i]=q.buf[i].c;
  float focus=1-ease(60,92,f)+.21f*pulse(96,3,f);
  soften(im,w,h,focus*w*.023f,3);return im;
 }
 void plate(float z){
  int w=min(956,max(430,p.W)),h=w*2/3;
  auto image=portrait(w,h);
  V o=Z*z;
  p.grid(6,6,[&](float u,float v)->Vert{
   return {o+X*(1.048f*(2*u-1))+Y*(.699f*(2*v-1)),{1-u,v,0}};
  },[&](int i,V uv,Pixel before,float depth){
   float a=sat(uv.x)*(w-1.01f),b=sat(uv.y)*(h-1.01f);int x=a,y=b,k=y*w+x;
   V dye=mix(mix(image[k],image[k+1],a-x),mix(image[k+w],image[k+w+1],a-x),b-y);
   return dye*(1-.16f*(sq(uv.x-.5f)+sq(uv.y-.5f)))+V(.033f*sn(x+1971*y));
  });
 }
 void chamber(){
  float back=-extension;
  plate(back-.026f);
  for(float s:{-1.f,1.f}){
   box(42,{0,s*.819f,back},X*1.19f,Y*.112f,Z*.111f,.012f);
   box(43,{s*1.137f,0,back},X*.091f,Y*.811f,Z*.111f,.012f);
   seam(21,{s*1.027f,-.682f,back},{s*1.027f,.682f,back},.005f);
   seam(23,{-1.018f,s*.677f,back},{1.018f,s*.677f,back},.005f);
   box(31,{s*.769f,-1.029f,-1.63f},X*.091f,Y*.044f,Z*2.026f);
   for(int j=0;j<121;j++){
    float z=.34f-j*.033f;
    seam(j*142,{s*.72f,-.966f,z},{s*.84f,-.966f,z},.0039f,.84f,j%2);
   }
  }
  int n=32;float dx=extension/n,fold=sqrtf(sq(.14f)-dx*dx);
  // Interior and exterior of every four-sided ridge share the same vertices.
  auto corner=[&](int i,int j){
   float w=i%2?fold:0;
   return V((j==0||j==3?-1:1)*(1.04f+w),(j<2?1:-1)*(.708f+w),-dx*i);
  };
  for(int i=0;i<n;i++)for(int j=0;j<4;j++){
   V a=corner(i,j),b=corner(i,(j+1)%4),c=corner(i+1,(j+1)%4),d=corner(i+1,j);
   p.polygon({a,b,c,d},mix(black,graphite,i%2?.6f:.074f));
   seam(i*67+j,a,b,.0165f,1,i%2);
   // Only the far side of a fold carries the wide exterior brush.
   if(i%2){
    V n=unit(V(a.x+b.x,a.y+b.y,0));
    for(int m=0;m<3;m++){
     float t0=(m*.295f+.056f*sn(i*103+m));
     V u=mix(a,b,t0+.074f)+n*.0015f,v=mix(a,b,t0+.28f)+n*.0029f;
     seam(i*387+m,u,v,.0072f,.91f);
    }
   }
   seam(i*1081+j,mix(a,d,.099f),mix(b,c,.099f),.0055f,.7f,i%2);
   seam(i*16+j,d,a,.0067f,.74f,(i+j)%2);
   if(!p.control&&i%2==0){
    for(int u=0;u<13;u++){
     float t=.043f+.018f*u;
     seam(i*287+j+u,mix(a,b,t),mix(mix(a,b,t),mix(d,c,t+.018f),.79f*rnd(i*6971+j+u)),.0033f,.75f);
    }
   }
   for(int k=0;k<13;k++){
    float t=p.control?float(k)/13:.029f+.937f*rnd(i*77+j*13+k);
    seam(i*24+k,mix(a,b,t),mix(mix(a,b,t),mix(d,c,t+.014f),.52f),.0032f,.59f,i%2);
   }
  }
 }
 void iris(){
  // Square front standard cut around a circular opening into the bellows.
  for(int i=0;i<196;i++){
   auto pt=[&](int j,float r){float a=TAU*j/196;return V(cosf(a)*r,sinf(a)*r,.064f);};
   auto edge=[&](int j){V a=pt(j,1);float s=min(1.19f/(fabsf(a.x)+1e-6f),.904f/(fabsf(a.y)+1e-6f));return V(a.x*s,a.y*s,.064f);};
   p.polygon({edge(i),edge(i+1),pt(i+1,.516f),pt(i,.516f)},black);
   if(i%4==0)seam(i,pt(i,.748f),edge(i),.003f,.55f,i%3==0);
  }
  for(float s:{-1.f,1.f}){
   box(11,{0,.88f*s,.073f},X*1.19f,Y*.056f,Z*.102f,.012f);
   box(27,{1.105f*s,0,.078f},X*.09f,Y*.878f,Z*.107f,.012f);
   for(int i=0;i<48;i++){
    float y=-.83f+.035f*i;
    seam(i*181,{1.056f*s,y,.188f},{(1.096f+(i%5?0:.084f))*s,y,.188f},.004f,i%5?.67f:1.f);
   }
   for(float l:{-1.f,1.f}){
    V a={s*1.106f,l*.762f,.189f};
    p.disk(a,X*.053f,Y*.053f,black);
    loop(27,a,X*.052f,Y*.052f,.008f);
    seam(37,a-.025f*X-.025f*Y,a+.025f*X+.025f*Y,.007f);
   }
  }
  for(int i=0;i<38;i++){
   float z=.079f+i*.017f,r=.605f+.144f*pulse(2,3,i)+.061f*pulse(26,4,i)+.049f*pulse(36,3,i);
   if(i<37)p.grid(69,1,[&](float x,float t)->Vert{
    return {{r*cosf(TAU*x),r*sinf(TAU*x),z+.018f*t},black};
   });
   loop(i*917,Z*z,X*r,Y*r,(i%6?.0055f:.014f),i%6?.57f:1,(i%4==1||i%4==2));
  }
  for(int i=0;i<12;i++){
   float z=.707f-.054f*i,r=.644f-.012f*i;
   p.grid(91,1,[&](float x,float t)->Vert{
    return {{(r-.012f*t)*cosf(TAU*x),(r-.012f*t)*sinf(TAU*x),z-.054f*t},black};
   });
   loop(i+181,Z*z,X*r,Y*r,.0063f,i?.66f:1,i%2);
  }
  for(int i=0;i<178;i++){
   float a=i*TAU/178;V n={cosf(a),sinf(a),0};
   seam(i,n*.669f+Z*.486f,n*.664f+Z*.547f,.004f,1,i%3==0);
  }
  // Focus wheel, rotated by rack travel. A finger notch registers each turn.
  for(float s:{-1.f,1.f}){
   V o={1.19f*s,-.645f,.051f};
   V a=Y*.216f,b=Z*.216f;
   for(int j=0;j<11;j++){
    V v=o+s*X*(.024f*j+.04f);
    p.disk(v,a,b,black);loop(j+83,v,a,b,.006f,1,j%4);
   }
   V m=o+s*X*.283f;
   loop(12,m,a*.79f,b*.79f);loop(14,m,a*.33f,b*.33f,.012f);
   for(int j=0;j<53;j++){
    float t=j*TAU/53-extension/.216f;V e=a*sinf(t)+b*cosf(t);
    seam(j+785,o+e,m+e,.005f,.95f,j%4==1);
    if(j%9==0)seam(j,m+.29f*e,m+.76f*e,.013f);
   }
  }
 }
 void room(){
  for(int i=0;i<112;i++){
   U k=i*341;float x=-13+i*.188f;
   V o={x,3.7f,-5.6f+.29f*cosf(x*4)};
   dash(k,[&](float u){return o+V(.11f*sinf(4*u+x),-7*u,.075f*cosf(u*3));},42,.011f,.31f,i%3);
  }
  for(float s:{-1.f,1.f}){
   V a=unit(V(.86f*s,.34f,-.17f)),b=unit(V(1.3f*s,-3,.47f));
   box(797,{.72f*s,-2.2f,-.294f},a*.083f,b*1.47f,Z*.058f,.009f);
   V o={s*.495f,-1.177f,-.592f};loop(68,o,X*.131f,Y*.131f,.006f);
  }
 }
 void shoot(){
  extension=1.055f+2.44f*ease(7,89,f)-.095f*pulse(94,4,f);
  float in=ease(0,77,f),approach=ease(3,117,f);
  V eye={3.94f*(1-in),1.263f*(1-in),4.32f-3.54f*in-2.08f*ease(67,133,f)};
  V aim={0,-.057f*(1-in),-.53f-.92f*in};
  p.camera(eye,aim,31.5f+24.5f*approach-14.4f*ease(76,143,f),-.134f+.145f*ease(42,113,f));
  p.clear(black);
  if(eye.z>.803f)room();
  chamber();
  if(eye.z>.063f)iris();
  p.paper(.015f,.011f,.019f);p.print(.086f,.109f,.003f,.6f);
 }
};
