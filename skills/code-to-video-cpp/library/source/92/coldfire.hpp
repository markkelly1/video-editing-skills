#pragma once
namespace coldfire {
struct Line {
 // Centre of the bow wave, parametrised by arc length. Cross the field then bank through a half turn.
 static constexpr float R=1.63f,start=6.45f,finish=start+R*PI;
 V spine(float d)const{
  float a=clip((d-start)/R,0,PI);
  float x=2.21f+R*sin(a)+min(0.f,d-start)-max(0.f,d-finish);
  float z=R*cos(a)+.16f*sin(d*.77f)+.057f*x-.019f*sq(max(0.f,d-finish))*.25f;
  return V(x,-.182f+.056f*sin(d*2),z);
 }
 float bank(float d)const{return .98f*ss(4.86f,8.19f,d)*ss(13.52f,10.78f,d);}
 Axes frame(float d)const{
  V f=unit(spine(d+.07f)-spine(d-.07f));
  V side=unit(cross(f,Y));
  return Axes{f,cross(side,f),side}.turn(f,bank(d));
 }
 float distance(float t)const{return 19.3f*t+7.6f*ss(.571f,.938f,t);}
 float phase(float t)const{return 42*t+.83f*sin(t*13);}
 V body(float d,float u,float t)const{
  float q=d-u*2.93f;
  float sweep=.267f*pow(u,2.48f)*sin(phase(t)-5.64f*u);
  return spine(q)+frame(q).y*sweep;
 }
 float breadth(float u)const{
  float x=ss(.0f,.059f,u)*(.052f+.024f*sin(PI*u));
  return x+.217f*ss(.106f,.227f,u)*ss(.919f,.29f,u)*(1-.073f*cos(12*u))-.029f*ss(.68f,.97f,u);
 }
};
void dolphin(Stage &S,Line &line,float t){
 float d=line.distance(t);
 S.mesh(51,92,[&](float v,float u){
  float a=v*TAU,r=line.breadth(u);
  float b=r*(1.07f+.147f*ss(.62f,.984f,u));
  Axes F=line.frame(d-u*2.93f);
  V p=line.body(d,u,t)+F.y*(b*cos(a)+.052f*gauss((u-.2f)/.098f))+F.z*(r*sin(a));
  float lateral=ss(-.23f,-.63f,cos(a)+.24f*sin(u*9.21f));
  V c=mix(col(0x26394a),col(0x7695ab),lateral);
  float wave=gauss((u-.59f+.067f*sin(a*2))/.19f);
  return Point{p,c*(.75f+.52f*wave),V(u,cos(a),sin(a)),1};
 });
 for(int side:{-1,1}){
  Axes F=line.frame(d-.598f);V p=line.body(d,.206f,t);
  S.oval(p+F.z*(side*.251f)+F.y*.068f,V(.029f,.026f,.023f),V(.003f,.009f,.011f),2,F,12);
  S.pipe(18,6,[&](float u){
   float x=.007f+.176f*u;
   V r=line.body(d,x,t);
   Axes B=line.frame(d-x*2.93f);
   V point=r+B.z*(side*line.breadth(x))+B.y*(-.016f+.042f*sq(u));
   return Point{point,V(.003f,.008f,.016f),.009f*(1-.75f*u),2};
  });
 }
 // Paired swept pectorals, flukes and a hooked dorsal fin have foil sections.
 for(int id=0;id<5;++id){
   float u=id==4?.45f:id<2?.314f:.967f;
   float side=id%2?1:-1;
   V root=line.body(d,u,t);
   Axes F=line.frame(d-u*2.93f);
   if(id>=2&&id<4)F=F.turn(F.z,-.445f*cos(line.phase(t)-5.54f));
   S.mesh(23,26,[&](float v,float k){
    float h=sin(TAU*v),w=cos(TAU*v);
    float chord=pow(sat(1-k),.67f),n=(id==4?.286f:.203f);
    V p;
    if(id==4){
      p=root+F.x*(w*chord*n-.226f*k*k)+F.y*(.263f+.457f*k)+F.z*(h*chord*.067f);
    }else{
      bool tail=id>=2;
      float sweep=tail?-.144f-.293f*k*k:-.286f*k-.152f*k*k;
      p=root+F.x*(sweep+w*chord*n)+F.y*(h*chord*.062f-(tail?.008f:.141f)*k)+F.z*(side*((tail?0:.212f)+k*(tail?.548f:.498f)));
    }
    return Point{p,col(0x1b3449),V(k,h,w),2};
   });
 }
}
struct Foam {
 Stage &S;Frame light;
 Foam(Stage &S):S(S),light(S.w0,S.h0){}
 void dot(V p,float extent,V c){
  V q=S.eye.scan(p);
  float r=extent*S.eye.f/(q.z*S.ss);
  float x=q.x/S.ss,y=q.y/S.ss;
  if(x<-r||x>S.w0+r||y<-r||y>S.h0+r)return;
  int ix=clip(x,0,S.w0-1),iy=clip(y,0,S.h0-1);
  float depth=S.z[S.ss*(iy*S.w+ix)];
  if(depth<q.z-.023f)c*=.036f;
  float area=max(.25f,sq(r)),diam=max(1.16f,r);
  c*=min(1.f,area/sq(diam));
  float inv=1/sq(diam);
  int low=max(0,int(y-diam)),high=min(S.h0-1,int(y+diam));
  int left=max(0,int(x-diam)),right=min(S.w0-1,int(x+diam));
  for(int j=low;j<=high;++j)for(int i=left;i<=right;++i){
   float k=1-(sq(i+.5f-x)+sq(j+.5f-y))*inv;
   if(k>0)light(i,j)+=c*(k*k);
  }
 }
 void develop(const Line &line,float t){
  // Release packets at 1080 equal-time exposures over the shot. Each retains its own shear and age.
  for(int j=-58;j<=int(t*1080);++j){
   float birth=j/1080.f,dt=t-birth;
   if(control&&dt>.006f)continue;
   float d=line.distance(birth);
   RNG g{hash32(unsigned(j))};
   float beat=cos(line.phase(birth)-5.6f);
   for(int track=0;track<6;++track){
    float side=(track&1)?1:-1;
    float u=track<2?.993f:track<4?.342f:.163f;
    V src=line.body(d,u,birth);
    Axes F=line.frame(d-2.93f*u);
    float shear=track<2?.61f+.79f*abs(beat):track<4?.71f+.32f*line.bank(d):.76f;
    float power=max(.0f,shear-.38f)*(.93f+.77f*ss(.62f,.896f,birth));
    float lifetime=expf(-3.18f*dt)*ss(0,.0074f,dt+.003f);
    float plume=ss(.0f,.31f,dt),diff=sqrt(dt+.001f);
    float wave=noise(j*.018f,track*4);
    float width=track<2?.381f:track<4?.412f:.237f;
    V colour=mix(V(.034f,.71f,1.43f),V(.009f,.123f,1.36f),ss(.0f,.49f,dt));
    for(int i=0;i<46;++i){
     float layer=g.r(),q=g.s(),v=g.s(),k=g.s();
     if(i>=38){layer=(i-38+.14f)/8; q*=.22f; v*=.18f; k*=.28f;}
     float radius=(.046f+.204f*layer)*(1+.41f*wave)+diff*(.122f+.31f*layer);
     float roll=(layer*1.94f+.39f*wave+8.9f*dt/(.49f+layer)+.39f*q)*side;
     float bow=ss(.0f,.074f,dt);
     float outward=(width+bow*(track<2?.064f:track<4?.24f:.174f)+plume*(.29f+.229f*wave)+diff*.21f*k)*side;
     float y=-.083f+.042f*q+(track<2?.03f*beat:.0f);
     float lateral=outward+side*(radius*cos(roll)-.113f)*ss(.0f,.133f,dt);
     V pt=src+F.z*lateral+F.y*y;
     pt+=Y*(.28f*radius*sin(roll)-.06f);
     pt+=F.x*((.146f*q+.09f*v)*diff+.049f*k-.28f*plume);
     pt+=F.z*((.036f+.22f*diff)*v);
     float noiseValue=noise(pt.x*4+dt*2,pt.z*4+3*layer);
     pt+=V(.19f*noiseValue,0,.131f*noise(pt.z*4,pt.x*4+q))*diff;
     float bright=g.r();
     if(i>=38)bright=.866f;
     float attenuation=power*lifetime*expf(min(0.f,pt.y)*1.94f);
     float size=(.009f+.018f*bright*bright+.026f*diff)*(S.w0>=840?1:1.32f);
     V c=colour*(attenuation*(.064f+.268f*pow(bright,6.f))*(.91f+noiseValue*.68f));
     if(i<2){size*=.49f;c=V(.46f,1.22f,1.82f)*attenuation*g.span(.32f,1.92f);}
     dot(pt,size,c);
    }
   }
  }
 }
 void composite(float t){
  Frame haze=light.half().half();haze.blur(max(2,S.w0/89),3);
  Frame rough=light;rough.blur(2,1);
  for(int j=0;j<S.h;++j)for(int i=0;i<S.w;++i){
   int k=j*S.w+i;float x=i/float(S.ss),y=j/float(S.ss);
   float u=noise((x+49*t)*.039f,(y-t*48)*.139f);
   V hard=light.sample(x+u*1.88f,y+u*2.6f);
   V soft=rough.sample(x+u*1.34f,y+u*2.5f);
   V scatter=haze.sample(x*.25f,y*.25f);
   float damp=S.hit[k].tag?.07f:1.f;
   if(S.hit[k].tag){hard*=.06f;soft*=.03f;}
   S.image.px[k]+=scatter*(.61f*damp)+hard*(.77f+.33f*u)+soft*.21f;
  }
 }
};
void take(int w,int h,int frame){
 float t=frame/143.f;
 Line line;
 float drift=ss(-.08f,.684f,t);
 Stage S(w,h);
 S.aim(V(-2.17f+3.96f*drift,8.2f,3.12f-2.06f*t),V(-2.11f+2.78f*drift-.951f*ss(.64f,.93f,t),1e-3f,1.225f-1.51f*t),7.19f+4.53f*ss(.081f,.81f,t),V(.146f-.243f*t,0,-1));
 dolphin(S,line,t);
 S.resolve([&](int k,V p,V N,V E,Film a){
   float rim=pow(1-sat(dot(N,E)),1.8f),spec=pow(sat(dot(N,unit(V(-.31f,1,-.23f)))),13.f);
   float ripple=noise(p.x*16,p.z*32-t*7);
   return a.c*(.32f+.28f*sat(N.y))+V(.052f,.246f,.387f)*rim+V(.011f,.052f,.118f)*spec*(.69f+.21f*ripple);
 },[&](V d){
   V p=S.eye.p-d*(S.eye.p.y/d.y);
   float swell=fbm(p.x*.87f,p.z*2.6f-t*1.83f,3);
   float water=noise(p.x*6+t*.34f,p.z*12+1.64f*swell-t*3)+.35f*noise(p.z*32,p.x*19+t);
   float light=gauss((p.x+.58f*p.z+3.1f)/1.61f)*ss(.187f,.98f,water);
   return V(.00081f,.0034f,.009f)*(.98f+.45f*swell+.26f*water)+V(.004f,.012f,.022f)*light;
 });
 Foam cloud(S);cloud.develop(line,t);cloud.composite(t);
 // Refract only where the disturbed surface rises over the moving back.
 Frame glass=S.image;
 for(int j=0;j<S.h;++j)for(int i=0;i<S.w;++i){
  int k=j*S.w+i;
  if(!S.hit[k].tag)continue;
  V p=S.eye.unproject(i+.5f,j+.5f,S.z[k]);
  float x=p.x*8.4f+t*.47f,y=p.z*14.21f-3*t;
  float wave=noise(x,y)+.5f*noise(x*2.21f,y*1.91f);
  float n=noise(x*1.31f,y*1.3f);
  V c=glass.sample(i+wave*2.31f,j+n*2.88f);
  c*=.9f+.13f*wave;
  c+=V(.009f,.054f,.094f)*ss(.56f,1.12f,wave)*sat(1.f+p.y);
  S.image.px[k]=c;
 }
 S.print(0,0,0,.172f,.007f,.81f,1.24f).write();
}
}
