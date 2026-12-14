// Vault, camera and exposure. Coordinate change from the 72a unit swaps
// longitudinal Z for X. Place the arch centres 420 mm above the plinth.
float distanceAt(float fr)const{
 float q=sat((fr-41)/80.f);
 return 49.f*(fr-80*q*q*q*(1-.5f*q)-pos(fr-121.f));
}
void setup()override{
 float fr=frame;
 float track=s(0,143,fr),open=ramp(4,94,fr);
 float sweep=s(15,94,fr),lock=s(82,157,fr);
 span=(142.f+57.f*s(-25,56,fr))*expf(2.339f*open)+16.f*lock;
 float reveal=s(196,2049,span);
 float ang=1.15f-.5f*s(-16,68,fr)-1.094f*s(32,103,fr)+.861f*s(94,151,fr);
 float pitch=.142f+.157f*s(0,52,fr)-.234f*s(42,95,fr)+.063f*s(105,157,fr);
 float lenCam=154+span*(1.88f+.257f*sweep);
 float bias=746.f*746.f*sinf(ang)*cosf(ang)/lenCam;
 V target{front.x*(1-reveal)+bias*reveal+11.f*(1-reveal),334.f+129.f*reveal,33.f*(1-reveal)};
 V eye=target+ry(ang)*V{0,lenCam*sinf(pitch),lenCam*cosf(pitch)};
 float roll=.094f*(1-s(16.f,75.f,fr))-.094f*gauss(fr,49,22);
 hero=mix(front+Z*45.f,target,sweep);
 view(eye,target,span,hero,0,roll);
 wide=span>730.f;
 int idx=step;
 float da=(frac(idx*.618033989f+.25f)-.5f),db=(frac(idx*.41421356f+.381f)-.5f);
 V lateral=(cam.axes.x*da+cam.axes.y*db)*(span/w);
 if(subs>1)cam.eye+=lateral;
 float radius=w/1024.f*(1-s(420,1024,span))*24.f;
 aperture=radius;keep=8;
 sun({-.68f,1.78f,1.28f},span>660.f?V{0,488}:front,span>660.f?2100.f:635.f);
 softness=.276f;
 bloom=.102f;grain=1.54f;vignette=.46f;exposure=1.f;aoStrength=.74f;
 frontTravel=distanceAt(fr);speed=distanceAt(fr+.5f)-distanceAt(fr-.5f);
 lightTravel=frontTravel+19.5f*fr+413.f*s(66,134,fr);
 cycle=frontTravel/R;
 crank=-1.658f-(cycle-distanceAt(122)/R)*15.f/54.f;
 wheel(true,-.665f-cycle);
 if(span>480)wheel(false,.89f-cycle);
 bicycle();
}
// Exact cylinder hit, neighbouring-normal footprint and time footprint.
// One principal strip and two pencil strips. Controlled falloff into barn doors.
V vault(V p,V r,float blur)const{
 float y=p.y-420.f;
 float A=max(.0002f,sq(r.z)+sq(r.y)),b=p.z*r.z+y*r.y,c=sq(p.z)+y*y-sq(1520.f);
 float d=(-b+sqrtf(pos(b*b-A*c)))/A;
 V q=p+r*d;
 float u=(q.x+.13f*q.y+lightTravel)*.000752f;
 float strip=cyc(u);
 float cov=s(-114.f,94.f,q.y);
 float mask=s(21400,3900,d);
 float f=clamp(blur*(1+.000205f*d)+.00035f*(speed+16)*shutter/subs,.008f,.223f);
 float aa=control?1.f:s(.154f,.381f,blur*(1+.000205f*d));
 float neon=mix(s(.091f+f,.091f-f,strip),.182f,aa);
 float housing=mix(s(.148f+f,.148f-f,strip),.296f,aa);
 float pencil=mix(s(.017f+.67f*f,.017f-.67f*f,abs(strip-.185f)),.068f,aa);
 float haze=mix(gauss(strip,0,.172f),.305f,aa);
 float high=s(100,1740,q.y);
 V env=mix(V{38,41,46},V{17,21,26},housing)*(.56f+.42f*high);
 V src=V{378,402,438}*(neon*(.75f+.35f*high))+V{183,194,217}*pencil+V{30,34,40}*haze;
 // Upper left silk, narrow bronze reflector at the camera-right end, a black flag at equator
 float key=gauss(r.y-.46f*r.x,.893f,.34f)*s(.74f,-.19f,r.z);
 float edge=gauss(r.z-.25f*r.x,-.72f,.28f)*s(-.42f,-.085f,r.y);
 float bounce=gauss(r.x,.78f,.28f)*gauss(r.z,.552f,.354f);
 V lamp=V{102,114,139}*key+V{153,176,207}*edge+V{104,82,61}*bounce;
 V ret=mix(V{51,60,73},env+src,mask);
 V floor=V{11,13,16}+V{36,41,52}*gauss(r.y,-.28f,.23f)+V{60,56,49}*gauss(r.y,-.85f,.13f);
 return mix(floor,ret,cov)+lamp+V{138,144,159}*gauss(r.y,-.068f,.038f);
}
V background(float x,float y)override{
 V e=cam.eye,r=norm(ray(x,y));
 // Curved studio sweep with the light slung just to camera left.
 V target=e+r*(focus+2394.f);
 float centre=-120.f-1150.f*s(34,92,frame)+1280.f*s(93,157,frame);
 float a=(target.x-centre)*.00062f;
 float b=(target.y-303.f+.19f*target.x)*.00137f;
 float bounce=expf(-.80f*(a*a+b*b));
 float sky=gauss(target.x,640.f,1120.f)*gauss(target.y,495,1300);
 float silk=gauss(target.x-.65f*target.y,650.f,2280)*gauss(target.y,-91,664.f);
 V wall=V{6,8,11}+V{102,116,135}*bounce+V{36,42,53}*sky+V{38,42,52}*silk;
 if(r.y<-.0001f){
   float k=-e.y/r.y;
   V p=e+r*k;
   float falloff=s(focus+2100.f,focus+760.f,k);
   if(falloff<.001f)return wall;
   float f=s(1.2f,-1.6f,p.z*.001f);
   float dust=noise2((p.x+frontTravel)*.31f,p.z*1.13f);
   float streak=gauss(p.z-.09f*p.x,-353.f,397.f);
   float pool=gauss(p.z,320,1470)*gauss(p.x,-50,1430);
   float shadow=.23f*gauss(p.z,40,296)*gauss(p.x,0,660);
   float wheel=abs(p.x)-front.x;
   float contact=(1-.76f*gauss(wheel,21,92)*gauss(p.z,-12,48))*(1-.99f*gauss(wheel,0,85)*gauss(p.z,0,23))*(1-.77f*gauss(wheel,0,181)*gauss(p.z,0,75));
   float shine=s(.89f,.0f,abs((p.x+62.f)*.00082f));
   V floor=(V{6,8,11}+V{59,66,78}*((.36f*pool+.38f*f+.86f*streak)*(1+.046f*dust))
       +V{59,70,86}*(.62f*gauss(p.z,92,194)*shine))*contact*(1.f-shadow);
   return mix(wall,floor,falloff);
 }
 return wall;
}
float footprint(int m,V n,int x,int y)const{
 int i=y*rw+x;
 auto bend=[&](int k){
   auto a=samples[k];if(a.i<0||faces[a.i].m!=m)return .033f;
   Face tr=faces[a.i];
   V b=norm(verts[tr.a].n*(1-a.u-a.v)+verts[tr.b].n*a.u+verts[tr.c].n*a.v);
   return sqrtf(pos(1-abs(dot(n,b))));
 };
 return bend(i+(x<rw-1?1:-1))+bend(i+(y<rh-1?1:-1)*rw);
}
V material(int m,V p,V n,V e,V c,V uv,int x,int y,float z)override{
 if(m==VOID)return V{3,4,5};
 if(dot(n,e)<0)n=-n;
 V d=reflect(-e,n);
 float rim=pow4(1-sat(dot(e,n)));
 float lum=shade(p,n);
 float occ=ao(x,y,n,z);
 float h=.38f+.62f*sat(n.y*.78f+.35f);
 float light=occ*(.48f+.52f*lum);
 // A narrow caustic from the warm side of the fork is visible on the
 // spinning bearing. Approximate the two major occluders with a turned
 // boss and an elliptical blade, in object space rather than screen space.
 if(span<1250 && m==TURN && p.z>0 && p.z<49.f && len2(p-front)<3400){
    float dz=56.f-p.z;
    float k=dz/max(.0001f,d.z);
    V refl=p+d*k-front;
    float rc=sqrtf(sq(refl.x)+sq(refl.y));
    float soft=s(67.f,14.f,k)*s(1250,622,span);
    float stop=s(20,15.f,rc);
    float flag=s(14.f,7.f,abs(refl.x+.42f*refl.y))*s(6,14,refl.y);
    float gloss=.58f*max(stop,flag);
    light*=1-soft*gloss;
 }
 float curv=footprint(m,n,x,y);
 float rough=.025f;
 if(m==TITAN||m==FORGE)rough=.036f;
 if(m==CARBON||m==LINK||m==IRON||m==ANOD)rough=.055f;
 if(m==RIM||m==SPOKE)rough=.022f;
 V E=vault(p,d,rough+1.03f*curv);
 if(m==TYRE){
   float u=uv.x;
   float groove=.4f*gauss(u,325,.6f)+.5f*gauss(u,322,.4f);
   float side=s(313,314,u)*s(323,321,u);
   float a=cyc(uv.z*119+uv.y*.07f);
   return (mix(V{19,20,22},V{163,110,63},side)*(h+.43f*rim)*(1-groove-.11f*a+.11f*noise(p*1.71f))+E*(.047f+.156f*rim))*light;
 }
 if(m==TAPE||m==SADDLE||m==CARBON){
   float seam=(m==TAPE?s(.034f,.099f,cyc((uv.z-atan2f(uv.y,uv.x)*2.6f)/15.f)):1.f);
   float mask=m==SADDLE?mix(.39f,1.f,s(-.04f,.14f,uv.x)):1;
   if(m==SADDLE){
     float clip=s(.05f,-.12f,uv.x)*s(-.36f,-.23f,uv.x)*s(.63f,.27f,uv.y);
     return mix((V{13,15,18}*(.73f+.22f*noise(p*2.83f))+E*(.181f+.269f*rim))*light*mask,(E*.26f+W*107)*scarlet,clip);
   }
   return (V{20,23,26}*(.71f*h+.15f+.112f*noise(p*3.14f))+E*(.157f+.304f*rim)+W*(18*rim))*light*(.37f+.63f*seam)*mask;
 }
 if(m==SPOKE||m==RIM){
   float u=m==SPOKE?uv.x*21:uv.x,v=m==SPOKE?uv.y*214:uv.y*uv.x;
   float a=noise2((u+v)*.46f,(u-v)*.37f);
   float high=(m==SPOKE?.45f:.31f);
   float mark=0;
   if(m==RIM){
     float arc=cyc(uv.y/tau*2.f+.044f+.00061f*u);
     mark=(s(.009f,.006f,arc)+s(.0022f,.0011f,abs(arc-.0145f)))*s(263,270,u)*s(301,296,u);
   }
   float bevel=m==SPOKE?s(.95f,.991f,uv.x):s(309,312,uv.x);
   V colour=(V{14,16,21}*(.39f+h+.32f*a)+E*((high+.41f*rim+.162f*bevel)*(1+.087f*a)));
   if(mark>0)colour=mix(colour,(E*.49f+gray(112*h))*scarlet,mark);
   return colour*light;
 }
 float texture=.038f*noise(p*.74f);
 if(m==TURN||m==ANOD||m==FORGE){
   float radial=abs(n.z)>.74f?uv.x:uv.y;
   texture+=.146f*noise2(radial*7.5f,uv.z*2.8f)*s(720,152,span);
 }
 if(m==TITAN)texture+=.082f*noise2(uv.x*42.f,uv.y*229.f)*s(1480,185,span);
 V metallic=E*c;
 V diffuse=V{43,43,41}*(.25f+.75f*h)*c;
 V out=metallic*(.937f-.15f*(m==TITAN))+diffuse;
 if(m==IRON)out=out+E*(.19f*rim);
 if(m==TITAN){
    float joint=gauss(len(p-st),24.f,4.f)+gauss(len(p-bb),42,9)+gauss(len(p-(head+ha*32.f)),39,8);
    out=out*mix(W,V{.78f,.70f,.65f},joint*.71f);
 }
 if(m==ANOD)out=(E+W*(73.f*h))*c+E*(.101f+.227f*rim);
 if(m==LINK)out=out*.87f+W*19.f;
 return out*((1+texture)*light);
}
#include "floor.hpp"
void shoot(int index){
 const char *q=getenv("EXPOSURES");
 subs=q?max(1,atoi(q)):(index<31?13:index<72?17:index<91?11:7);
 shutter=.42f;
 vector<V> integral(w*h);
 for(step=0;step<subs;++step){
   float u=(step+.5f)/subs-.5f;
   frame=index+u*shutter;
   t=frame/143.f;
   verts.clear();faces.clear();setup();raster<true>();raster<false>();resolve();silvered();
   for(int i=0;i<w*h;i++)integral[i]+=image[i]*image[i];
 }
 frame=index;
 for(int i=0;i<w*h;i++)image[i]=sqrt3(integral[i]/subs);
 print();
}
