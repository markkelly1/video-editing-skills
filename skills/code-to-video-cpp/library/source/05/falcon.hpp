// Peregrine in its banking frame. The two wing bones and hand bend at different times.
// The rectrices fan into their own plane below the coverts during the pull-out.
struct Peregrine{
 Raster &a;
 float t;
 V p,f,up,side,b,l,toward;
 V light=norm(V(-.68f,.24f,-1));
 V ivory={247,222,181},slate={48,59,76},ink={19,22,32};
 Peregrine(Raster& film,float time):a(film),t(time){
  p=hunting(t);
  f=norm(hunting(t+.001f)-hunting(t-.001f)+V(-.008f,.0016f,0));
  side=norm(cross(f,Y)); up=cross(side,f);
  float bank=keys<float>(t,{{0,-.8},{.29,-.25},{.46,.56},{.63,-.78},{.70,-.84},{.79,-.54},{1,.27}});
  l=side*cosf(bank)+up*sinf(bank);b=up*cosf(bank)-side*sinf(bank);
  toward=norm(-p);
 }
 V shade(V base,V n,float exposure=1.f){
  float m=dot(n,light),s=sat(dot(n,Y)*.5f+.55f);
  float bounce=.07f+.33f*sat(dot(n,V(-.75,-.42,.18)));
  float edge=sq(1-sat(dot(n,toward)))*sat(m+.32f);
  V c=base*(V(.68,.79,.98)*(.2f+.31f*s)+V(1,.68,.36)*bounce+V(1,.77,.46)*(.95f*sat(m)+edge*.42f));
  return (c+V(130,79,42)*(edge*2.08f)+V(7,11,19))*exposure;
 }
 void body(){
  a.net(132,94,[&](float u,float v){
   float x=-.226f+.437f*u,alpha=tau*v;
   float r=knots<float>(u,{.008,.027,.038,.049,.064,.073,.077,.075,.065,.053,.03});
   float h=knots<float>(u,{.002,.012,.013,.009,.002,-.001,-.003,-.003,.000,.009,.012});
   float yy=cosf(alpha),zz=sinf(alpha);
   float flake=noise(49*u+yy,zz*12+(yy*9));
   V n=norm(b*yy+l*zz+f*((u-.5f)*1.03f-.065f+flake*.09f));
   V pos=p+f*x+b*(h+1.13f*yy*r)+l*(zz*r);
   float white=s(.16f,-.17f,yy+.08f*flake);
   float mark=s(.31f,.64f,sinf(67*u+4*yy+sq(zz)*8+flake*.88f));
   float barring=.81f*mark*s(.84f,.59f,u)*s(.02f,.16f,u);
   V c=mix(slate,mix(ivory,ink,barring),white)*(1+.075f*flake);
   return a.put(pos,shade(c,n));
  });
  // Tucked legs and toes ride just below the rear contour.
  for(int k:{-1,1}){
   V foot=p-f*.125f+l*(k*.027f)-b*.034f;
   V leg=norm(f-b*.45f);
   a.pod(foot+leg*.027f,leg*.069f,b*.019f,l*.024f,32,20,[&](V,V n,V d){
    return shade(mix(V(187,174,152),ink,.71f*s(-.05f,.69f,sinf(d.x*11+d.z*1.7f))),n,.81f);
   });
   for(int j=0;j<3;j++)a.sweep(18,8,[&](float u){
    V tip=foot-f*(.014f+.055f*sinf(u*2.14f))+b*(.003f+.021f*u*u)+l*(.007f*(j-1));
    return ring(tip,.004f*(1-.88f*cube(u)));
   },l,[&](V,V n,float u,float){return shade(mix(V(207,136,52),ink,s(.51f,.69f,u)),n);});
  }
  // Head stabilises before the chest. The dark cheek patch stops short of the throat.
  float turn=.11f*sinf(14*t)-.035f;
  V hf=norm(f+side*turn-up*.105f);
  V hz=norm(cross(hf,norm(b*.36f+up*.64f))),hy=cross(hz,hf);
  V h=p+f*.186f+b*.014f+hy*.008f;
  a.pod(h,hf*.078f,hy*.068f,hz*.066f,88,108,[&](V w,V n,V d){
   float speck=noise(d.x*18,d.z*26+d.y*12);
   float mask=s(.06f,-.045f,d.y+.026f+.69f*bell(d.x,.38f,.22f)+.21f*s(-.38f,-.91f,d.x)+.055f*speck);
   V c=mix(ink+V(18,23,31)*s(.13f,.88f,d.y),ivory,mask);
   return shade(c*(1+.04f*speck),n,1.11f);
  });
  for(int k:{-1,1}){
   V n=norm(hz*(float)k+hf*.61f+hy*.14f),axis=norm(cross(hy,n));
   V mid=h+hf*.039f+hz*(k*.053f)+hy*.008f;
   a.pod(mid,axis*.019f,hy*.016f,n*.007f,24,30,[&](V,V nn,V){return shade(V(239,167,67),nn,1.31f);});
   V eye=mid+n*.0048f;
   a.pod(eye,axis*.0143f,hy*.0125f,n*.0062f,26,38,[&](V,V nn,V d){
    float k=sat(dot(nn,norm(toward+norm(V(-.7f,.65f,0)))));
    return V(4,5,10)+V(14,11,6)*s(.55f,.16f,d.z)+V(174,192,208)*powf(k,55);
   });
   a.oval(eye+n*.005f+hy*.0047f+axis*.003f,X*.0014f,Y*.0014f,Z*.0014f,V(255,243,216),8,9);
   // A projecting brow shadows the eye.
   V brow=mid+hy*.0101f+n*.0060f;
   a.pod(brow,norm(hf-hz*(k*.58f)-hy*.25f)*.027f,hy*.0047f,n*.0065f,20,18,[&](V,V nn,V){return shade(V(35,43,55),nn);});
  }
  a.pod(h+hf*.068f-hy*.007f,hf*.023f,hy*.018f,hz*.025f,24,32,[&](V,V n,V){return shade(V(242,166,46),n,1.49f);});
  a.sweep(30,24,[&](float u){
   V tip=h+hf*(.067f+.043f*(1-sq(1-u)))-hy*(.004f+.027f*cube(u));
   return ring(tip,.015f*(1-.97f*u*u),.019f*(1-.95f*u));
  },hy,[&](V,V n,float u,float){return shade(mix(V(204,150,73),V(17,23,34),s(.01f,.49f,u)),n,1.33f);});
  a.pod(h+hf*.075f-hy*.017f,hf*.025f,hy*.008f,hz*.012f,24,18,[&](V,V n,V){return shade(ink,n);});
 }
 void tail(){
  float spread=.209f+.093f*s(.4f,.69f,t);
  V root=p-f*.107f-b*.003f;
  for(int j=0;j<13;j++){
   float lobe=(j-6)/6.f;
   V axis=norm(-f+l*(lobe*spread)-b*(.16f+.05f*lobe*lobe));
   V right=norm(cross(axis,b));
   V top=norm(cross(right,axis));
   a.net(40,5,[&](float u,float v){
    float side=v*2-1;
    float width=.016f*(.69f+.42f*s(0,.47f,u))*sqrtf(s(1,.93f,u));
    V q=root+axis*(u*(.245f-.025f*sq(lobe)))+right*(side*width)+top*(.001f*side-.003f*lobe*lobe);
    V n=dot(top,toward)>0?top:-top;
    float stripe=.93f*s(.15f,.63f,sinf(32*u+1.8f*side));
    V c=mix(V(129,136,145),ink,stripe*.68f+.2f);
    c=mix(c,ink,s(.78f,.80f,u)*s(.99f,.96f,u));
    return a.put(q,shade(c,n,.91f));
   });
  }
 }
 void wing(int k){
  auto beat=[&](float time){return keys<float>(time,{{0,-.40f},{.14f,.05f},{.31f,.01f},{.41f,.44f},{.51f,-.31f},{.59f,.47f},{.65f,-.24f},{.725f,.045f},{.79f,.31f},{.91f,-.24f},{1,.09f}});};
  float root=beat(t)+k*.045f;
  float wrist=beat(t-.023f)*1.10f+.02f;
  float tips=beat(t-.042f)*1.3f-.125f;
  // During the pull-out the distal vane lags the wrist. The leading edge
  // of the hand stays loaded as the outer primaries catch up behind it.
  float load=bell(t,.756f,.034f);
  float flex=tips+load*((beat(t-.068f)-beat(t-.042f))*1.55f-.082f+.016f*k);
  V dir=l*k;
  auto point=[&](float span,float chord,float h){
   float u=sat(span),v=chord;
   float front=knots<float>(u,{.135,.139,.139,.136,.144,.163,.147,.105,.045,-.028,-.115});
   float back=knots<float>(u,{-.139,-.126,-.107,-.085,-.071,-.061,-.065,-.08,-.092,-.112,-.121});
   float x=mix(front,back,v);
   float curl=.020f*4*v*(1-v)*(1-.78f*u)+.014f*(1-u)-.004f;
   float A=min(u,.39f),B=std::clamp(u-.39f,0.f,.29f),C=max(0.f,u-.68f);
   float D=max(0.f,C-.131f);
   C-=D;
   float rise=A*sinf(root)+B*sinf(wrist)+C*sinf(tips)+D*sinf(flex);
   float run=A*cosf(root)+B*cosf(wrist)+C*cosf(tips)+D*cosf(flex);
   return p+dir*(.608f*run)+b*(curl+.608f*rise+h)+f*x;
  };
  auto normal=[&](float span,float chord){
   V dx=point(span+.0007f,chord,0)-point(span-.0007f,chord,0);
   V dy=point(span,chord+.0007f,0)-point(span,chord-.0007f,0);
   V n=norm(cross(dx,dy));return dot(n,b)<0?-n:n;
  };
  for(int face:{-1,1}){
   // The thick leading edge and muscle end before the feather tips.
   a.net(100,34,[&](float u,float v){
    float span=u*.984f;
    float chord=v*mix(.76f,.51f,s(.47f,1,span));
    float thick=.020f*sqrtf(max(0.f,4*v*(1-v)))*(1-s(.0f,1,span));
    V q=point(span,chord,face*thick);
    V n=norm(normal(span,chord)*(float)face+f*(.18f*(1-v)/(v+.11f)-.17f*v));
    float dark=s(.43f,.86f,span)*.91f+.2f;
    // Each broken bar belongs to the same local covert throughout the bank.
    float fleck=noise(span*26+8*k,v*9);
    float freckle=s(.33f+.17f*fleck,.83f,sinf(span*139+3.3f*v+.85f*fleck)*
       sinf(v*34+.83f*noise(span*31,v*6-12*k)));
    V c=face<0?mix(ivory,ink,sat(dark*.64f+.57f*freckle)):slate;
    return a.put(q,shade(c,n));
   });
  }
  // Long barred flight feathers, then a shorter overlapping tier of coverts.
  for(int row=0;row<2;row++){
   int n=row?42:31;
   for(int j=0;j<n;j++){
    float span=(j+.5f)/n;
    bool primary=span>.58f;
    float len0=1+.022f*sr(j+161*k)+.015f*primary;
    float rootSpan=mix(span*.95f+.01f,span*.42f+.281f,s(.46f,1,span));
    float tip=mix(len0,.61f+.078f*(1-span),float(row));
    float start=row?.04f:.32f;
    a.net(33,6,[&](float u,float v){
     float c=v*2-1;
     float width=.79f*(1-.22f*sq(1-u))*sqrtf(s(1.f,.914f,u))/n;
     float branch=mix(rootSpan,span,u)+c*width;
     float chord=mix(start,tip,u);
     V axis=normal(branch,chord);
     float featherLift=.0013f*(1-c*c)+.0014f*c+.002f*(1-branch);
     if(row)featherLift+=.0045f*(1-branch);
     else featherLift+=.007f*load*s(.63f,.96f,span)*u*u*sr(j+39*k);
     float face=dot(toward,axis)>0?1.f:-1.f;
     if(row)face=-1;
     V w=point(branch,chord,0)+axis*(face*featherLift);
     V nn=norm(axis*face+dir*(.13f*c));
     float marks=s(.02f,.71f,sinf(26*chord+span*7-1.46f*fabsf(c)+sr(j)*.4f));
     float barring=marks*(.76f-.51f*sq(span))+.7f*s(.68f,1.0f,span);
     float shaft=bell(c/.19f);
     V dark=mix(V(93,102,125),V(27,34,46),.39f*marks+.55f*span);
     V pale=mix(V(209,195,174),V(25,35,52),sat(.15f+barring+.13f*s(.84f,1,u)));
     V col=mix(dark,pale,s(.12f,-.12f,dot(toward,axis)));
     col=col*(.94f+.11f*shaft+.11f*sr(23*j+888))*(.86f+.14f*s(0,.21f,v));
     if(row)col*=.91f;
     return a.put(w,shade(col,nn));
    });
   }
  }
 }
 void draw(){tail();wing(1);wing(-1);body();}
};
void hawk(Raster& a,float t){
 if(t>.883f)return;
 Peregrine(a,t).draw();
}
