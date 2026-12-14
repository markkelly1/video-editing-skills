#pragma once
// Straight generators in two rulings. Angles are seen from above, positive from +X toward +Z.
namespace foundry {
enum {SKY=115,RIVER,FACADE,RIB,TUNGSTEN,CONCRETE,HULL};
constexpr float height=7.89f,floorH=.872f,R=3.159f,offset=1.1263f;
constexpr int ribs=100;
V dark=rgb(0x121827),cool=rgb(0x384459),bronze=rgb(0xc38a4f),amber=rgb(0xff992f),cherry=rgb(0xf1220a),steel=rgb(0x8594ae),turq=rgb(0x2fcfd5),hot=rgb(0xff2606);
inline V point(float theta,float h,float r=R){return xz(theta)*r+Y*(floorH+h*height);}
inline V rule(float theta,float h,float side){return mix(point(theta-side*offset,0),point(theta+side*offset,1),h);}
inline float rotary(float f){return .139f+.0346f*f;}
inline float band(float f){return .514f+.407f*sinf(f*.083f+.19f);}
inline float crossing(float a,float b){
    float d=b-a;d-=tau*roundf(d/tau);
    if(abs(d)>2*offset)return -1;
    return .5f+.5f*tanf(d*.5f)/tanf(offset);
}
V haze(V look,float y){
  float t=s(-.172f,.411f,y);
  float n=noise2(look.x*5.37f+.086f*look.z,y*34+2);
  float sheet=noise2(look.z*17,y*126+2);
  float ember=pow4(sat(.39f+.61f*dot(look,norm(v(.042f,.105f,-.9f)))));
  V horizon=mix(rgb(0x66476a),rgb(0xf78462),ember);
  V sky=mix(horizon,rgb(0x1c2954),t);
  return sky*(1+.091f*n+.038f*sheet)+rgb(0xc53f23)*(bell((y-.017f)*14)*(.23f+.47f*ember));
}
V atmosphere(Stage& d,int m,V p,V n,V eye,V col,V uv,int x,int y,float z){
   if(m==SKY)return haze(-eye,-eye.y);
   float far=s(6,42,len(p-d.cam.eye));
   V mist=mix(rgb(0x282950),rgb(0x854959),s(-.18f,.18f,-eye.y));
   if(m==FACADE){
     V face=col*(.881f+.51f*sat(n.y)+.287f*dot(n,v(.71f,0,-.35f)));
     if(abs(n.y)<.33f){
       float u=(abs(n.x)>.51f?p.z:p.x)*9.71f;
       float v=p.y*8.107f;
       float screen=sat((d.cam.focal/z-8.f)/22.f);
       float frame=s(.471f,.173f,abs(frac(u)-.5f))*s(.372f,.068f,abs(frac(v)-.572f));
       unsigned id=uint32_t(int(floorf(u)))*HX+uint32_t(int(floorf(v)))*HY+uint32_t(int(51*col.x));
       float floor=s(.23f,.55f,rnd(int(floorf(v))*173+int(col.x*41)));
       float size=frame*screen+.19f*(1-screen);
       float lit=s(.41f,.72f,rnd(id))*floor*size*(.59f+1.85f*rnd(id+7597));
       face+=mix(rgb(0xf1984a),rgb(0x5da1b8),rnd(id+43))*lit;
     }
     return mix(mix(face,mist,far*.669f),haze(-eye,-eye.y),.583f*s(29,42,len(p)));
   }
   if(m==RIVER){
     float light=noise2(.71f*p.x,31.3f*p.z+d.frame*.015f);
     float q=noise2(.83f*p.z+19.17f*p.x,d.frame*.014f+p.z*3.93f);
     V dir=norm(v(p.x,0,p.z));
     float radius=mag(v(p.x,0,p.z));
     float reflection=noise2(dir.x*18+light*.35f,dir.z*18+q*.32f);
     float gleam=s(.306f,.64f,reflection+.18f*(light+q))*s(12,4.35f,radius);
     V c=mix(rgb(0x0b1832),rgb(0x2d4066),sat(.46f+.37f*q+.41f*light));
     c+=rgb(0xea5b19)*gleam+rgb(0x395867)*pow4(sat(-eye.y-.024f))*.33f;
     float lamps=pow4(sat(noise2(dir.x*46+.43f*q,dir.z*39+.35f*light)+.37f*light));
     c+=v(183,103,43)*(lamps*.61f);
     V base=mix(c,mist,far*.51f);
     return mix(base,haze(-eye,-eye.y),s(25,46,radius));
   }
   if(m==RIB||m==TUNGSTEN){
     V radial=norm(v(p.x,0,p.z));
     V h=norm(v(.31f,.76f,-.55f));
     float high=sat(dot(n,h)),ll=sat(dot(n,norm(v(-.73f,.29f,.63f))));
     float nv=sat(dot(n,eye));
     float near=s(-.98f,.81f,dot(eye,radial));
     float heat=s(.991f,1.f,dot(xz(rotary(d.frame)+atanf(((p.y-floorH)/height*2-1)*tanf(offset))),radial));
     float band=pow8(sat(dot(n,norm(v(.52f,.57f,.36f)+eye))));
     float shine=pow16(sat(dot(n,norm(v(-.53f,.3f,-.38f)+eye))));
     float edge=1-nv;
     V lit=col*(.48f+.381f*ll+.527f*high)+rgb(0xffdf94)*(band*.71f+shine*.58f)+rgb(0x91c9fc)*(.42f*sq(edge));
     lit=lit*(.303f+.636f*near)+v(123,37,9)*(heat*.67f);
     if(m==TUNGSTEN){
       lit=rgb(0xff1102)*(.821f+.53f*nv+.21f*high)+v(161,51,7)*pow4(nv)+v(31,8,2)*(shine+band);
     }
     return mix(lit,mist,far*.51f);
   }
   return col;
}
void harbor(Rig g){
  // Open water, four separate riverside districts and distant high rises.
  auto& d=g.d;
  g.orb(SKY,O,gray(64),dark,38);
  d.grid(RIVER,44,44,[&](float u,float w){
    V q=v(95*u-47.5f,-.323f,95*w-47.5f);
    return Vertex{q,dark,q,Y};
  });
  for(int zone=0;zone<3;zone++){
   int n=zone==0?62:193;
   for(int i=0;i<n;i++){
     int seed=zone*847+i;
     float a=tau*(i+.314f*bipolar(seed))/n;
     if(zone==0&&(i%8>4||i%23==5))continue;
     float r=9.824f+zone*7.921f+3.71f*rnd(seed+31);
     float h=.53f+.709f*zone+(.71f+3.41f*zone)*pow4(rnd(seed+39));
     float sx=.394f+1.038f*rnd(seed+7),sz=.53f+.94f*rnd(seed+3);
     V p=xz(a)*r;
     V color=mix(rgb(0x15182a),rgb(0x343657),rnd(seed+17));
     g.box(FACADE,p+Y*(h*.5f-.25f),v(sx,h+.47f,sz),color);
     if(i%3==0){
       g.box(FACADE,p+Y*h,v(sx*.71f,.301f,sz*.714f),color);
       g.rod(NEON,p+Y*(h+.164f),p+Y*(h+.19f),.027f,tint(0xff4426,1.56f),6);
     }
     if(i%4==0){
       V top=p+Y*h;float Vh=.43f+.59f*rnd(i*53);
       g.rod(FACADE,top,top+Y*Vh,.027f,dark,6);
       g.orb(LIGHT,top+Y*Vh,gray(.049f),hot*1.961f,6);
     }
     if(zone==0){
      g.box(FACADE,p-Y*.176f,v(2.248f,.341f,3.47f),cool,0,ry(pi*.5f-a));
      for(int l=0;l<3;l++){
        V side=p-xz(a)*1.04f+v(-sin(a),0,cos(a))*(l-1)*.548f;
        g.box(FACADE,side+Y*.143f,v(.421f,.331f+.22f*rnd(l+i*9),.477f),color);
        g.orb(NEON,side+Y*.387f,gray(.032f),i%2?amber:turq,6);
      }
      g.box(LIGHT,p-xz(a)*1.661f+Y*.064f,v(1.57f,.043f,.051f),i%3?amber:turq,0,ry(pi*.5f-a));
     }
   }
  }
  // Layer a distant, softer skyline behind the nearest towers.
  for(int i=0;i<127;i++){
     float a=tau*i/127;
     float h=1.23f+5.47f*pow4(rnd(i*88+61));
     V c=xz(a)*(35.31f+4.26f*rnd(99*i+153));
     g.box(FACADE,c+Y*(h*.5f-.241f),v(2.264f,h+.42f,2.273f),rgb(0x514559));
     if(i%3==0)g.box(FACADE,c+Y*h,v(.59f,1.523f,.596f),rgb(0x514559));
  }
  // A low perimeter service road, paired lamps and tank farms.
  for(int i=0;i<76;i++){
     float a=i*tau/76,b=(i+1)*tau/76;
     auto t=[&](float angle,float rad,float y){return xz(angle)*rad+Y*y;};
     g.beam(GRAPHITE,t(a,6.992f,.021f),t(b,6.992f,.021f),.685f,.076f,cool,Y);
     g.rod(FACADE,t(a,6.99f,-.347f),t(a,6.99f,.068f),.043f,dark,8);
     if(i%2==0){
        g.rod(GRAPHITE,t(a,7.317f,.046f),t(a,7.317f,.353f),.015f,cool,6);
        g.orb(NEON,t(a,7.317f,.362f),v(.044f,.021f,.049f),tint(0xff8728,1.52f),7);
     }
     float th=a+.00131f*d.frame*(i%3==0?-1:1);
     V p=t(th,6.906f+i%2*.23f,.109f);
     g.box(FACADE,p,v(.131f,.071f,.068f),steel,0,ry(pi*.5f-th));
     g.box(NEON,p+v(-sinf(th),0,cosf(th))*.071f,v(.021f,.027f,.066f),i%3?tint(0xff3512,2.14f):tint(0xffde91,1.86f),0,ry(pi*.5f-th));
  }
  for(int k=0;k<7;k++){
    Rig r=g.at(O,ry(.233f+k*tau/7));
    r.box(FACADE,v(5.281f,-.14f),v(2.169f,.417f,1.896f),cool);
    for(int j:{-1,1}){
      V c=v(5.617f,.034f,j*.431f);
      r.cyl(PLATE,c,c+Y*.663f,.349f,cool,16);
      for(int n=1;n<4;n++)r.sweep(PLATE,c+Y*(.164f*n),X,Z,.348f,.014f,steel,15,4);
      r.rod(LIGHT,c+Y*.665f,c+Y*.69f,.291f,rgb(0xff955a),16);
      r.rod(PLATE,c+Y*.692f,c+Y*.717f,.319f,cool,16);
    }
    r.beam(PLATE,v(3.979f,.237f),v(4.961f,.237f),.323f,.107f,cool,Y);
    for(float y:{.19f,.33f})r.rod(NEON,v(3.907f,y,.38f),v(5.241f,y,.38f),.012f,amber);
  }
}
void works(Rig g,float f){
   float phase=rotary(f);
   g.cyl(PLATE,-Y*.36f,Y*.04f,4.219f,cool,132);
   g.cyl(FACADE,O,Y*.48f,3.708f,dark,132);
   g.cyl(FACADE,Y*.463f,Y*.566f,3.457f,cool,132);
   g.sweep(NEON,Y*.427f,X,Z,3.716f,.018f,amber,144,7);
   for(int i=0;i<88;i++){
     float t=tau*i/88;
     V p=xz(t)*3.723f;
     g.box(PLATE,p+Y*.249f,v(.137f,.517f,.044f),steel,0,ry(pi*.5f-t));
     g.box(NEON,p+Y*.263f,v(.033f,.188f,.049f),i%3?amber:turq,0,ry(pi*.5f-t));
   }
   for(int k=0;k<2;k++){
     float y=floorH+k*height;V c=Y*y;
     for(int j:{-1,1}){
       g.sweep(PLATE,c+Y*(j*.102f),X,Z,R,.086f,steel,160,8);
       g.sweep(RIB,c+Y*(j*.135f),X,Z,R+.089f,.019f,rgb(0xffb656),148,7);
     }
     g.sweep(GRAPHITE,c,X,Z,R,.109f,dark,144,6);
     g.sweep(NEON,c,X,Z,R+.108f,.013f,k?turq:amber,145,6);
     for(int i=0;i<100;i++){
       float a=tau*i/100,b=a+phase;
       V q=c+xz(b)*R;
       g.box(PLATE,q,v(.115f,.343f,.272f),i%5?cool:steel,0,ry(pi*.5f-b));
       if(!(i%4))g.orb(NEON,c+xz(b)*(R+.161f),gray(.031f),i%8?amber:turq,6);
       if(!(i%10)){
          V o=c+xz(a)*R;
          g.rod(PLATE,o,o+Y*.317f,.021f,steel,8);
          g.orb(NEON,o+Y*.329f,gray(.038f),hot*(1.541f+.73f*sinf(.253f*f)),8);
       }
     }
     V contact=point(phase+(k?offset:-offset),k);
     float a=phase+(k?offset:-offset);
     Rig car=g.at(contact,ry(pi*.5f-a));
     car.box(TUNGSTEN,O,v(.551f,.337f,.351f),cherry,.067f);
     for(int j:{-1,1}){
       car.box(NEON,v(j*.202f,0,.181f),v(.063f,.226f,.031f),tint(0xff9b45,2.56f));
       car.rod(GRAPHITE,v(j*.14f,-.153f,-.057f),v(j*.14f,-.153f,.095f),.091f,cool,10);
     }
   }
   for(int i=0;i<17;i++){
      float a=tau*i/17;
      g.rod(PLATE,point(a,.991f,2.722f),point(a,.998f,3.076f),.038f,cool,7);
      g.rod(PLATE,point(a,.024f,.801f),point(a,0,3.034f),.031f,cool,7);
      g.rod(HULL,point(a,.002f,.801f),point(a,.311f,.821f),.028f,rgb(0x192137),7);
   }
   g.cyl(FACADE,Y*.928f,Y*1.284f,.722f,steel,42);
   for(int i=0;i<3;i++){
      float h=height*.082f*(i+1);
      g.sweep(PLATE,Y*(floorH+h),X,Z,.811f,.033f,cool,48,6);
      g.sweep(NEON,Y*(floorH+h+.057f),X,Z,.799f,.013f,i%2?amber:turq,48,6);
   }
   // Turbine crown below the waist. The last move looks through the empty throat to this impeller.
   V hub=Y*(floorH+height*.303f);
   g.sweep(PLATE,hub,X,Z,.971f,.137f,cool,68,10);
   g.sweep(RIB,hub+Y*.038f,X,Z,1.187f,.051f,bronze,68,10);
   g.sweep(NEON,hub+Y*.061f,X,Z,1.25f,.015f,amber,68,5);
   for(int j=0;j<22;j++)g.rod(PLATE,hub+xz(tau*j/22)*.997f,hub+xz(tau*j/22)*1.211f,.02f,steel,7);
   g.sweep(NEON,hub+Y*.128f,X,Z,.971f,.017f,tint(0x57ecff,1.746f),68,6);
   g.rod(PLATE,hub,hub+Y*.221f,.19f,bronze,28);
   g.sweep(NEON,hub+Y*.225f,X,Z,.149f,.019f,tint(0xff9128,1.481f),24,6);
   for(int j=0;j<18;j++){
      float a=tau*j/18+f*.037f;
      g.d.grid(RIB,7,4,[&](float u,float t){
         V q=hub+xz(a+.289f*u+.287f*t)*(.187f+u*.724f)+Y*(.139f*t-.16f*u);
         return Vertex{q,rgb(0x3e8aa4),q};
      });
   }
   if(!control)for(int i=0;i<ribs;i++){
      float a=tau*i/ribs;
      V col=mix(rgb(0xd58432),rgb(0xffbc4f),rnd(i*117+41));
      V p=rule(a,0,-1),q=rule(a,1,-1);
      g.rod(RIB,p,q,i%5?.021f:.039f,col,8);
      if(i%4==0)for(float u:{.197f,.39f,.613f,.791f}){
         g.cyl(PLATE,mix(p,q,u-.004f),mix(p,q,u+.004f),.046f,bronze,8);
      }
   }
   g.rod(TUNGSTEN,rule(phase,0,1),rule(phase,1,1),.081f,cherry,18);
}
void sparks(Rig g,float f){
 if(control)return;
 float phi=rotary(f);
 for(int i=0;i<ribs;i++){
   float b=tau*i/ribs;
   float t=crossing(phi,b);
   if(t>0&&t<1){
      float a=bell((t-band(f))/.067f);
      float radius=.023f+.053f*a;
      V h=rule(b,t,-1);
      V radial=norm(v(h.x,0,h.z));
      V edge=h+radial*.079f;
      float alpha=pulse(0,.046f,.954f,1,t);
      g.orb(NEON,edge,gray(max(.0001f,radius*alpha)),mix(tint(0xff8f31,1.427f),tint(0xffddbc,2.324f),a),9);
      g.rod(NEON,rule(b,max(0.f,t-.013f),-1),rule(b,min(1.f,t+.013f),-1),.038f,mix(tint(0xf84906,1.253f),tint(0xffae4b,1.941f),a),8);
   }
   for(int j=0;j<24;j++){
      int tick=int(f*.5f)-j%6;
      int n=(j/6)*371+i*91+tick*127;
      float start=tick*2+2*rnd(n*712+i*7+181);
      float dt=f-start;
      if(dt<0||dt>8.821f)continue;
      float theta=rotary(start),q=crossing(theta,b);
      if(q<0||q>1)continue;
      float light=bell((q-band(start))/.123f);
      if(light<.19f&&rnd(n+72)>.037f)continue;
      V hit=rule(b,q,-1),a=norm(v(hit.x,0,hit.z));
      V velocity=a*(.027f+.081f*rnd(1397*n+41))+Y*(.046f+.084f*bipolar(n*23+109))+cross(a,Y)*(.032f+.091f*bipolar(n+81));
      V p=hit+velocity*dt-Y*(.0087f*sq(dt));
      V previous=p-(velocity-Y*(.0174f*dt))*.791f;
      float e=pulse(-.01f,.576f,4.17f,8.61f,dt);
      if(e<=0)continue;
      g.cyl(NEON,previous,p,.004f+.007f*e,mix(rgb(0xff5811),tint(0xffe6be,1.981f),e*light),5,.002f,false);
   }
 }
}
}
struct Flight{
  V eye,target;float width,roll;
  Flight(float f){
    float rise=s(0,98,f),wide=s(3,63,f),dive=s(84,143,f);
    float a=1.054f+.0189f*f+.632f*dive;
    eye=xz(a)*(7.68f+7.91f*wide-14.39f*dive)+Y*(2.11f+8.18f*rise+1.144f*dive);
    target=v(0,3.97f+.801f*rise-.691f*dive);
    width=9.46f+11.572f*wide-9.481f*dive;
    roll=.112f-.173f*rise+.222f*dive;
  }
};
void shutter(Stage& d){
  // Integrate the static architecture along its projected movement over a 135-degree shutter.
  Flight q(d.frame+.369f);
  Camera prev{q.eye,orient(q.eye-q.target)*rz(q.roll),len(q.eye-q.target)*d.w/q.width};
  for(int y=0;y<d.h;y++)for(int x=0;x<d.w;x++){
     int i=y*d.w+x;
     V c=d.image[i];
     float z=d.depths[i].z;
     float factor=z*2/d.cam.focal;
     V world=d.cam.eye+d.cam.axes*v(factor*(x+.5f-.5f*d.w),factor*(d.h*.5f-y-.5f),-z);
     V screen=prev.project(world);
     float dx=screen.x*prev.focal/screen.z+d.w*.5f-.5f-x;
     float dy=-screen.y*prev.focal/screen.z+d.h*.5f-.5f-y;
     float size=sqrtf(dx*dx+dy*dy);
     int n=clamp(int(size*.881f),0,8);
     if(c.x>196&&c.x>2.41f*c.y)n/=2;
     float wt=1;
     for(int j=1;j<=n;j++){
       float t=float(j)/(n*2+1);
       int ex=roundf(dx*t),ey=roundf(dy*t);
       for(int sign:{-1,1}){
          int idx=clamp(y+ey*sign,0,d.h-1)*d.w+clamp(x+ex*sign,0,d.w-1);
          if(abs(d.depths[idx].z-z)>.116f*z)continue;
          c+=d.image[idx];wt++;
       }
     }
     d.work[i]=c/wt;
  }
  d.image.swap(d.work);
}
void tower(Stage& d){
 using namespace foundry;
 float f=d.frame;
 Flight flight(f);V target=flight.target;
 d.view(flight.eye,target,flight.width,target+norm(v(flight.eye.x,0,flight.eye.z))*1.987f,5.191f,flight.roll);
 d.keep=1.156f;d.sun(v(-.62f,.873f,.527f),target,17);
 d.sky=rgb(0x91afd4);d.ground=rgb(0xb4662e);d.fogColour=rgb(0x29304b);
 d.key={.801f,.61f,.389f};d.ambient=.226f;d.fill=.148f;d.edge={.28f,.53f,.811f};
 d.grain=1.293f;d.fogStart=.641f;d.fogEnd=22;d.fogAmount=.76f;
 d.bloom=.121f;d.vignette=.642f;d.softness=.072f;d.exposure=1.036f;d.aoStrength=.87f;
 d.method=atmosphere;
 Rig g{d};harbor(g);works(g,f);sparks(g,f);
}
