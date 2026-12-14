// Pressure relief in an invented geological section.
#pragma once
namespace seam{
constexpr int U=363,H=167;
constexpr float cell=.035f,baseY=-3.63f;
constexpr float source=-3.7f,destination=3.35f;
enum {FACE,ALP,FIR,HUT,ORE,DIRT,LAVA,VEIL};
float altitude(float x,float z){
  float cut=1-ease(-.5f,-1.4f,z);
  // A snow bowl between two shoulders of darker rock.
  float m=.72f+max(0.f,1.94f-abs(x-.23f)*.66f-abs(z+1.36f)*.925f);
  m+=max(0.f,.95f-abs(x+2.16f)*.87f-abs(z+1.7f)*.68f);
  m+=max(0.f,.66f-abs(x-2.5f)*.96f-abs(z+1.26f)*.634f);
  m+=.17f*fbm(x*1.11f,z*1.29f)+.043f*fbm(4*x,3*z);
  float cliff=1.096f+.066f*noise(x*7,z*6)-1.315f*ease(3.47f,3.73f,x);
  float flat=.534f+.135f*floorf(4*max(0.f,abs(x-source)-.28f));
  m=mix(m,flat,cut*bell((x-source)*.88f));
  m=mix(m,cliff,ease(2.36f,3.17f,x)*(.7f+.3f*cut));
  return m;
}
float bed(float x){return -.982f+.24f*sinf(x*1.12f)+.115f*sinf(x*1.92f+.8f);}
struct Pulse {
 vector<float> q=vector<float>(U*H),o=q,c=q;
 int sky[U];int last=-1;float reached=0;int arrival=250;
 static float worldX(int i){return (i-(U-1)*.5f)*cell;}
 Pulse(){
  for(int i=0;i<U;i++){
    float x=worldX(i);sky[i]=clamp(int((altitude(x,0)-baseY)/cell),2,H-2);
    for(int j=1;j<sky[i];j++){
      float y=baseY+cell*j;
      c[i+U*j]=mix(.404f,.132f,ease(-.18f,.18f,y-bed(x)));
    }
  }
 }
 float get(float x,float y){
  int i=clamp(int(x/cell+U*.5f),0,U-1),j=clamp(int((y-baseY)/cell),0,H-1);
  return q[i+j*U];
 }
 void advance(int f){
  while(last<f){
    last++;
    for(int m=0;m<7;m++){
     float t=last+m/7.f;
     for(int j=1;j<H-1;j++)for(int i=1;i<U-1;i++){
       int a=i+j*U;
       float lap=q[a-U]+q[a+U]+q[a+1]+q[a-1]-4*q[a];
       o[a]=q[a]+.997f*(q[a]-o[a])+lap*c[a];
     }
     if(t>7&&t<28){
       float u=(t-12)*.482f;
       float impulse=(1-2*u*u)*expf(-u*u);
       for(int j=102;j<125;j++)for(int i=64;i<87;i++){
         float r=expf(-(sq(worldX(i)-source)+sq(baseY+cell*j-.32f))/.018f);
         o[i+j*U]+=.052f*impulse*c[i+j*U]*r;
       }
     }
     o.swap(q);
    }
    float peak=0;
    for(float y=.74f;y<1.02f;y+=.035f)for(float x=3.21f;x<3.56f;x+=.035f)peak=max(peak,abs(get(x,y)));
    reached=max(reached,peak);
    if(reached>.009f && arrival==250)arrival=last+3;
  }
 }
 void section(Press&s){
   vector<V> verts(q.size());
   for(int i=0;i<U;i++){
    float x=worldX(i),ymax=altitude(x,0);
    for(int j=0;j<=sky[i];j++){
      float y=j==sky[i]?ymax:baseY+cell*j;
      float z=control?0.f:.505f*tanhf(q[i+j*U]*6.83f);
      verts[i+j*U]={x,y,z};
    }
   }
   for(int i=1;i<U;i++){
    int n=min(sky[i],sky[i-1]);
    auto shade=[&](int j){float a=control?0:.5f*(q[i+j*U]+q[i-1+j*U]);return Ink(V(a,0,0),FACE);};
    for(int j=0;j<n;j++){
      int a=i+j*U;
      s.quad(verts[a-1],verts[a],verts[a+U],verts[a+U-1],shade(j));
    }
    for(int j=n;j<sky[i];j++)s.tri(verts[i-1+n*U],verts[i+j*U],verts[i+j*U+U],shade(n));
    for(int j=n;j<sky[i-1];j++)s.tri(verts[i+n*U],verts[i-1+j*U],verts[i-1+j*U+U],shade(n));
   }
 }
};
void landscape(Press&s,int f,Pulse& field){
  auto mount=[&](float u,float v){
    float x=(u-.5f)*(U-1)*cell,z=-v*5.4f;
    float y=altitude(x,z);
    y-=.31f*ease(9,22,f)*expf(-(sq(x-source)+sq(z))/.113f)*ease(0.f,-.17f,z);
    return V(x,y,z);
  };
  s.patch(U-1,96,Ink(0x38485d,ALP),mount,false,false,true);
  field.section(s);
  s.box({0,-2.14f,-8.16f},V(26,3.83f,12.74f),Ink(0x524155,ALP));
  s.patch(U-1,1,Ink(0x3a334b,ALP),[&](float u,float v){V p=mount(u,1);return V(p.x,mix(p.y,-3.5f,v),p.z);});
  for(int side:{0,1}){
   auto extend=[&](float u,float v){float x=(side-.5f)*((U-1)*cell+u*5.f),z=-v*5.4f;return V(x,altitude(x,z),z);};
   s.patch(41,96,Ink(0x3a334b,ALP),extend,false,false,true);
   s.patch(41,48,Ink(V(0),FACE),[&](float u,float v){V p=extend(u,0);return V(p.x,mix(p.y,baseY,v),0);});
  }
  for(int j=0;j<3;j++){
    s.patch(186,25,Ink(0x566778,ALP),[&](float u,float v){
      float x=23*(u-.5f),z=-5.4f-v*4.f-j*4.5f;
      float y=-.21f+(1.94f+j*.392f)*sinf(v*pi)+.52f*fbm(x*.91f,z*.91f,5,.58f);
      return V(x,y,z);
    },false,false,true);
  }
  for(int i=0;i<686;i++){
    float x=12*signedf(i+13)*.5f,z=-5*randf(i+962),y=altitude(x,z);
    if(y>1.53f||(x>3.04f&&x<3.86f)||abs(x-source)<.63f)continue;
    if(abs(altitude(x+.052f,z)-altitude(x-.052f,z))>.084f||abs(altitude(x,z+.06f)-altitude(x,z-.06f))>.109f)continue;
    V p={x,y-.046f,z};float r=.089f+.143f*sq(randf(i+12));
    for(int j=0;j<3;j++){
     V a=p+Y*(r*.299f*j);s.tube(a,a+Y*(r*.635f),r*(.305f-.057f*j),0,Ink(0x1d373b,FIR),6,false,false);
    }
  }
  // A line of small powder huts and quarry gantry at the blast site.
  for(int i=0;i<4;i++){
    V p={source-.856f-.301f*i,0,-.472f};p.y=altitude(p.x,p.z);
    s.box(p+Y*.038f,V(.211,.164,.153),Ink(0x904128,HUT));
    for(int k:{-1,1})s.box(Basis{p+V(.05*k,.153,0)}.roll(-.56f*k),O,V(.144,.019,.196),Ink(0x1a2428,HUT));
  }
  V p={source-.29f,.61f,-.281f};
  for(int k:{-1,1})s.rod(p+X*(k*.133f)-Y*.11f,p+X*(k*.042f)+Y*.71f,.021,Ink(0x303035,HUT));
  for(int i=0;i<6;i++)s.box(p+Y*(i*.124f),V(.28f-.028f*i,.015,.018),Ink(0xe94120,HUT));
}
void rubble(Press&s,int f,int first,V origin,bool quarry){
 int count=quarry?84:143;
 for(int i=0;i<count;i++){
   float z=randf(i+443),x=randf(i+152);
   float launch=first+randf(i+875)*6.7f;
   float u=max(0.f,(f-launch)/24);
   V p=origin+V((x-.5f)*(quarry?.43f:.39f),0,-.09f-z*(quarry?.31f:.65f));
   p.y=altitude(p.x,p.z);
   float r=(quarry?.061f:.181f)*(.1f+.87f*pow4(randf(i+113)));
   p.y+=r*.37f;
   if(quarry&&f<=launch)continue;
   float lift=(quarry?1.7f:1.96f)+1.98f*randf(i+634);
   V d={quarry?signedf(i+16)*1.76f:.796f+randf(i+656)*1.76f,lift-3.95f*u,(quarry?.91f:1.26f)*signedf(i+663)};
   V start=p;p+=d*u;
   if(!quarry&&u>.4f){
     for(float hit=.4f;hit<=u;hit+=1.f/48){
       V q=start+V(d.x,lift-3.95f*hit,d.z)*hit;
       if(q.z>-.018f||q.y>altitude(q.x,q.z)+r*.43f)continue;
       float dt=u-hit,skid=.118f*(1-expf(-dt*6.38f));
       p=q+V(d.x,0,d.z)*skid;
       p.y=altitude(p.x,p.z)+r*.43f+.174f*abs(sinf(dt*13))*expf(-dt*3.96f);
       u=hit+skid;break;
     }
   }
   if(p.y<-3.53f)continue;
   Basis b=Basis{p}.roll(signedf(i)*.41f+signedf(i+6)*u*5.3f).pitch(signedf(i+662)*(.45f+5*u));
   Ink material=Ink(i%3==0?0x965c43:0x4b4954,ORE);
   s.patch(7,5,material,[&](float t,float v){
     V q=xz(t*tau)*sinf(v*pi)+Y*cosf(v*pi);
     q*=V(signpow(q.x,.66f)/max(.01f,abs(q.x))*copysignf(1,q.x),1,1);
     return b.at(q*V(.93f,.81f+.77f*randf(i+3),.81f)*r*(1+.25f*noise(q.y*3,q.z*3+i)));
   },true,false,true);
 }
}
// Integrate billowing material over depth-tested camera rays.
void plume(Lens& l,int f,int start,V origin,bool isFire){
 float t=(f-start)/24.f;
 if(t<0||t>2.74f)return;
 const int N=26;
 for(int j=0;j<N;j++){
   float age=t-.372f*randf(j+984);if(age<0)continue;
   float a=age*age/(age+.04f);
   float speed=isFire?1.0f:.61f;
   float rad=(.017f+.425f*sqrtf(age))*(.46f+.74f*randf(j+64));
   V center=origin+V((isFire?0.f:.68f)+signedf(j+766)*.87f,.275f+1.38f*randf(j+23),signedf(j+9)*.61f)*sqrtf(a)*speed+Y*.28f*a;
   V sc=l.cam.screen(center,l.w,l.h);float span=rad*l.cam.focal(l.w)/sc.z;
   for(int y=max(0,int(sc.y-span));y<min(l.h,int(sc.y+span)+1);y++)for(int x=max(0,int(sc.x-span));x<min(l.w,int(sc.x+span)+1);x++){
     float u=(x-sc.x)/span,v=(y-sc.y)/span;
     float h=1-u*u-v*v;
     if(h<=0)continue;
     float d=l.depth[y*l.w+x];
     float far=sc.z-rad*sqrtf(h);if(d<far)continue;
     float cloud=fbm(3*u+8*j-age,3*v+age*2.7f,4);
     float dist=clamp((d-far)/rad,0.f,1.f);
     float density=ease(.01f,.73f,h+.292f*cloud)*ease(0,.24f,h)*dist;
     V c=mix(rgb(0x61494d),rgb(0xffdeaf),sat(.46f+.34f*cloud-.23f*v-.13f*u));
     if(isFire)c=mix(c,V(1.68,.75,.27),ease(.46f,.05f,age));
     l.f.at(x,y)=mix(l.f.at(x,y),c,density*ease(2.74f,.08f,age)*.43f);
   }
 }
}
void take(int f,int w,int h){
 static Pulse wave;wave.advance(f);
 Press s;Lens l(w,h);
 landscape(s,f,wave);int onset=wave.arrival;
 V origin={source,.601f,0},ledge={destination,1.16f,-.132f};
 rubble(s,f,11,origin,true);rubble(s,f,onset,ledge,false);
 float track=ease(11,101,f),push=ease(69,132,f);
 V at={-.481f+1.39f*track+3.01f*push,.29f-.257f*track+.86f*push,.01f};
 l.view(at+V(-1.79f+3.31f*track+2.61f*push,1.16f+.31f*track+1.83f*push,15.9f-6.71f*push),at,11.59f-.94f*track-4.96f*push);
 l.light({-.81,.51,-.37},{0,0,0},14,1610);
 auto sky=[&](V v){
   float haze=fbm(5*v.x-f*.001f,v.y*24,3);
   float k=sat(v.y*3.2f+.53f+.16f*haze);
   V dusk=mix(rgb(0xffc179),rgb(0x5d4e78),k);
   return dusk+V(1,.64,.23)*bell((v.x+.2f)*6)*bell((v.y-.076f)*8);
 };
 auto shade=[&](Sample a){
   V p=a.p,n=a.n;
   float ign=bell((f-13)/3.25f)*expf(-len2(p-origin)*1.52f)+.52f*bell((f-101)/4.3f)*expf(-len2(p-ledge)*1.84f);
   float occ=1-.58f*a.ao;
   V key=V(1.3,.89,.49)*sat(a.nl)*a.sh;
   V fill=V(.36,.47,.684)*(.63f+.34f*n.y);
   V c=a.base;
   if(a.m==FACE){
     float h=p.y-bed(p.x)+.036f*noise(3*p.x,5*p.y);
     float stratum=h*(13+.72f*noise(p.x*.94f,p.y*.68f))+.33f*sinf(h*5);
     float line=ease(.13f,0.f,abs(fract(stratum)-.5f)),layer=randf(int(floorf(stratum)));
     c=mix(rgb(0x231d3a),rgb(0x393958),ease(-.01f,.021f,h));
     c+=V(.13,.109,.094)*(.17f*noise(24*p.x,49*p.y)+.34f*line+.48f*layer+.23f*noise(p.x*7,p.y*39));
     c+=V(.21,.112,.031)*bell(h*24);
     c*=.67f+.68f*sat(n.y*.78f-n.x*.52f)+.32f*sat(n.z);
     float amp=a.base.x;
     float g=sat(1-expf(-abs(amp)*26.4f));
     V ink=amp>0?V(1.84f,.706f,.11f):V(.081f,.892f,1.46f);
     c+=(ink*1.36f+V(.53f)*sq(g))*g*(.24f+1.13f*sat(-n.x+.28f*n.y)+.4f*abs(n.y)+.19f*sat(n.z));
   }else{
     if(a.m==ALP){
       float weather=fbm(p.x*4+1.1f*p.y,p.z*5+p.y*1.1f,4,.56f);
       float fiss=fbm(19*p.x+5*p.y,5*p.z+3*p.y,3,.53f);
       float snow=ease(1.33f,1.82f,p.y+.44f*weather+.31f*n.y+.16f*fiss);
       c=mix(rgb(0x584757),rgb(0xb38056),sat(.38f+.29f*weather+.24f*fiss));
       c=mix(c,rgb(0xfff1dc),snow);
       c*=.94f+.117f*fiss;
     }
     c*=key+fill+.176f*sat(dot(n,unit(V(.4,.48,.66))));
     c=mix(c,rgb(0xf5ae75),.74f*ease(1.4f,15.f,-p.z));
   }
   return c*occ+V(1.6,.62,.104)*ign;
 };
 l.shoot(s,shade,sky,.22f);
 plume(l,f,10,origin,true);plume(l,f,onset,ledge,false);
 l.lensblur(l.cam.focus,12,.95f,7);
 l.f.halo(.15,.68,.015f);
 l.print(.53,.012,.83,1.08);
}
}
