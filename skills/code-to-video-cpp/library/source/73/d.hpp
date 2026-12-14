#pragma once
namespace D{
enum {BRASS=1,PLUM,CARPET,MIRROR,STEEL,CLOTH,CERAMIC,FLOWER,WINDOW,BLUE,MARBLE,GLOW=20};
const Ink ebony(0x160e18,PLUM),wine(0x6b1226,PLUM),gold(0xedac4b,BRASS),bronze(0x895739,BRASS),silver(0xd0c7b8,STEEL),
 brass(0xb26926,BRASS),cloth(0xe8dcca,CLOTH),cream(0xf4e4cd,CERAMIC),pine(0x195948,FLOWER),light(0xffd18f,GLOW),glass(0x234d68,BLUE),
 rose(0xe81627,FLOWER),sage(0x729867,FLOWER),ruby(0xec3118,GLOW);
constexpr V focus={-.82f,1.893f,1.507f};
constexpr float pitch=.069f,thick=.035f;
constexpr int nx=294,ny=338;
struct Incision{
 vector<V> table;
 Incision():table(nx*ny,V(1)){}
 void score(V a,V b){
   constexpr float scale=252;
   V e=b-a;float d=1/max(len2(e),.0000001f);
   int i0=max(0,int(nx/2+scale*(min(a.x,b.x)-.071f))),i1=min(nx-1,int(nx/2+scale*(max(a.x,b.x)+.075f)));
   int j0=max(0,int(ny/2+scale*(min(a.y,b.y)-.071f))),j1=min(ny-1,int(ny/2+scale*(max(a.y,b.y)+.075f)));
   for(int j=j0;j<=j1;j++)for(int i=i0;i<=i1;i++){
      V p=V(i-nx/2,j-ny/2)/scale-a;
      V u=p-e*sat(dot(p,e)*d);float m=len(u);
      V& k=table[j*nx+i];
      if(m<k.x)k={m,u.x/max(.00001f,m),u.y/max(.00001f,m)};
   }
 }
 void arc(V p,float x,float y,float a=0,float b=tau){
   V z=p+V(x*cosf(a),y*sinf(a));
   for(int j=1;j<=72;j++){float h=mix(a,b,float(j)/72);V q=p+V(x*cosf(h),y*sinf(h));score(z,q);z=q;}
 }
 void path(V a,V b,V c,V d){
   V l=a;
   for(int i=1;i<=40;i++){V p=bez(a,b,c,d,i/40.f);score(l,p);l=p;}
 }
 void glyph(int n){
   if(n==5){
    score({.239,.388},{-.191,.388});score({-.191,.388},{-.232,.025});
    path({-.232,.025},{-.04,.17},{.221,.1},{.231,-.109});
    path({.231,-.109},{.254,-.39},{-.052,-.5},{-.236,-.311});
   }else if(n==7){
    score({-.25,.396},{.25,.396});path({.25,.396},{.071,.084},{-.134,-.187},{-.134,-.399});
    score({-.153,-.042},{.108,-.042});
   }else if(n==8){
    arc({0,.208},.201f,.199f);arc({0,-.211},.239f,.22f);
   }else if(n==9||n==6){
    float s=n==9?1:-1;
    arc(V(-.018,.161f)*s,.239f,.244f);
    path(s*V(.221,.176),s*V(.247,-.059),s*V(.168,-.406),s*V(-.131,-.406));
   }else{
    score({-.36,.256},{-.227,.391});score({-.227,.391},{-.227,-.389});score({-.341,-.389},{-.122,-.389});
    arc({.161,0},.189f,.409f);
   }
 }
 V value(V p) const{
   float x=nx*.5f+p.x*252,y=ny*.5f+p.y*252;
   int i=int(x),j=int(y);
   if(i<0||j<0||i>=nx-1||j>=ny-1)return V(1);
   auto k=table.data()+i+j*nx;
   return mix(mix(k[0],k[1],x-i),mix(k[nx],k[nx+1],x-i),y-j);
 }
};
struct NumberRack{
 Incision plates[6];
 NumberRack(){for(int i=0;i<6;i++)plates[i].glyph(i+5);}
};
float boundary(V p){
 float x=fabsf(p.x)-.441f,y=fabsf(p.y)-.499f;
 return min(0.f,max(x,y))+mag(max(0.f,x),max(0.f,y))-.082f;
}
struct Lift:Stage{
 void floor(){
   box({0,-.109f,1.58f},{18,.21f,8},{0x211920,MARBLE});
   for(float x:{-1.87f,-1.745f,1.745f,1.87f})box({x,-.004f,2.5f},{.019f,.012f,5.6f},gold);
   for(int j=0;j<9;j++)box({0,.002f,.023f*j-.147f},{3.79f,.007f,.008f},j%2?gold:ebony);
 }
 void room(float gap,float f){
   float open=gap*1.924f;
   for(int s:{-1,1}){
     Basis leaf={{(.962f+open)*s,0,-.036f+.049f*gap}};
     box(leaf,{0,1.744f,0},{1.921f,3.49f,.082f},{0x9e6840,MIRROR});
     for(float x:{-.948f,-.921f,.941f,.861f,.822f})
       box(leaf,{s*x,1.74f,.047f},{.011f,3.49f,.018f},x<0?bronze:gold);
     for(float y:{.19f,.242f,3.29f}){
       box(leaf,{0,y,.051f},{1.91f,.017f,.019f},gold);
     }
     box({2.928f*s,1.759f,.066f},{1.95f,4.81f,.523f},wine);
     for(int j=0;j<17;j++){
       float x=2.21f+j*.081f;
       rod({s*x,0,.326f},{s*x,4.1f,.326f},.026f,j%5?ebony:gold,8);
     }
     for(int j=0;j<4;j++){
       box({s*(1.964f+j*.067f),1.729f,.111f+.059f*j},{.073f,3.6f,.184f},j%2?gold:ebony);
       if(j==2)box({s*2.047f,1.731f,.376f},{.031f,3.46f,.031f},light);
     }
     box({s*3.972f,1.94f,1.33f},{.321f,4.06f,7.48f},wine);
     for(int j:{-1,1})rod({s*3.112f,1.42f,.51f+j*.014f},{s*3.112f,2.406f,.51f+j*.014f},.071f,light,16);
     rod({s*3.112f,1.334f,.51f},{s*3.112f,1.516f,.51f},.092f,gold,16);
     rod({s*3.112f,2.354f,.51f},{s*3.112f,2.491f,.51f},.092f,gold,16);
   }
   box({0,3.92f,.093f},{8.331f,.962f,.48f},ebony);
   for(int i=0;i<4;i++)box({0,3.456f+i*.09f,.351f},{4.22f+i*.171f,.034f,.076f},i%2?bronze:gold);
   box({0,2.02f,-3.53f},{6,4,.141f},wine);
   box({0,-.063f,-1.72f},{5,.123f,3.23f},{0x921423,CARPET});
   for(int j=-9;j<=9;j++){
     float x=j*.273f;
     box({x,1.91f,-3.44f},{.023f,4,.051f},bronze);
     for(int g=0;g<5;g++){
       V p={x,1.86f,-3.41f};
       wire(16,5,[&](float u){return p+Y*((g+.5f)*.318f+u*.314f)+X*(.103f*sinf(u*pi));},.012f,gold);
     }
   }
   box({0,3.27f,-1.89f},{5.17f,.15f,3.83f},light);
   for(int i:{-1,1}){
    box({i*2.294f,1.64f,-1.72f},{.061f,3.29f,3.49f},wine);
    rod({i*2.178f,1.09f,-.196f},{i*2.178f,1.09f,-3.44f},.041f,gold,12);
   }
   for(float y:{.918f,1.21f,2.014f,2.48f}){
    V p={0,y,-3.26f};
    rod(p-2.46f*X,p+2.46f*X,.027f,gold,10);
   }
   box({0,1.461f,-3.32f},{4.46f,.641f,.041f},ebony);
   (void)f;
 }
 void pedestal(){
   Basis seat={focus};
   rod(seat.at(0,-1.89f,0),seat.at(0,-.59f,0),.114f,bronze,24);
   rod(seat.at(0,-1.86f,0),seat.at(0,-.62f,0),.117f,ebony,24);
   for(int j=0;j<11;j++)rod(seat.at(0,-1.84f+j*.065f,0),seat.at(0,-1.823f+j*.065f,0),.124f,gold,24);
   turn(seat,{{.056,-1.76},{.223,-1.802},{.352,-1.838},{.377,-1.883},{.194,-1.89}},gold,40);
   rounded(seat,{0,-.611f,0},{1.177f,.213f,.614f},.056f,ebony,4);
   for(float y:{-.674f,-.632f,-.582f})rounded(seat,{0,y,0},{1.182f,.019f,.62f},.008f,gold,2);
   for(int s:{-1,1}){
     box(seat,{s*.565f,-.473f,0},{.052f,.32f,.509f},brass);
     for(int j=-2;j<=2;j++)rod(seat.at(s*.585f,-.431f,j*.094f),seat.at(s*.608f,-.431f,j*.094f),.016f,silver,6);
   }
 }
 void cart(float f){
   Basis b=Basis{{-.378f,.0f,-1.182f+.304f*ease(113.f,143.f,f)}}.yaw(-.21f);
   for(int i:{-1,1})for(int j:{-1,1}){
    V p=b.at(i*.571f,.113f,j*.304f);
    hoop(p,b.z,b.y,.084f,.029f,ebony,21,8);
    rod(p-.036f*b.x,p+.036f*b.x,.067f,gold,16);
    rod(p,p+.148f*Y,.029f,gold);
   }
   for(int i:{-1,1}){
     for(int j:{-1,1})rod(b.at(i*.58f,.189f,j*.302f),b.at(i*.58f,.865f,j*.302f),.022f,gold,11);
     rounded(b,{0,.509f+.288f*i,0},{1.37f,.065f,.793f},.031f,bronze,2);
     rounded(b,{0,.527f+.288f*i,0},{1.33f,.051f,.744f},.023f,wine,2);
   }
   grid(62,17,[&](float u,float v){
    float a=u*tau,c=cosf(a),s=sinf(a);
    float k=1+.029f*sinf(a*19)*v+.037f*v;
    return b.at(.677f*k*copysignf(powf(fabsf(c),.32f),c),.857f-.288f*v+.026f*v*cosf(a*7),.399f*k*copysignf(powf(fabsf(s),.32f),s));
   },cloth,true);
   rounded(b,{0,.846f,0},{1.35f,.05f,.761f},.021f,cloth,3);
   for(int i=0;i<8;i++){
    rod(b.at(-.17f,.263f+i*.031f,0),b.at(-.17f,.295f+i*.031f,0),.244f,cream,24);
    hoop(b.at(-.17f,.29f+i*.031f,0),b.x,b.z,.243f,.006f,gold,27,5);
   }
   for(int j:{-1,1}){
    wire(20,9,[&](float u){return bez(b.at(j*.61f,.77f,-.266f),b.at(j*.76f,1.32f,-.266f),b.at(j*.76f,1.28f,.266f),b.at(j*.61f,.77f,.266f),u);},.026f,gold);
   }
   Basis d=b.shift({.211f,.882f,.014f});
   rod(d.p,d.at(0,.031f,0),.331f,silver,38);
   turn(d,{{.317f,.033f},{.311f,.097f},{.301f,.152f},{.272f,.203f},{.214f,.267f},{.117f,.293f},{.047f,.309f},{0,.31f}},silver,56);
   for(float y:{.046f,.07f})hoop(d.at(0,y,0),d.x,d.z,.314f,.009f,gold,43,6);
   bulb(d,{0,.341f,0},{.053f,.041f,.053f},gold,14,8);
   Basis vase=b.shift({-.343f,.879f,.007f});
   turn(vase,{{.052f,0},{.086f,.02f},{.071f,.134f},{.032f,.264f},{.046f,.358f},{.029f,.355f}},glass,22);
   for(int i=0;i<7;i++){
      V p=vase.at(.16f*cosf(2.24f*i),.583f+randf(i)*.20f,.14f*sinf(2.24f*i));
      if(!i)p=vase.at(0,.808f,0);
      rod(vase.at(0,.32f,0),p,.009f,pine,6);
      for(int j=0;j<9;j++){
        V u=xz(j*2.399f);
        V k=cross(u,Y);
        V v=unit(Y+u*(j*.09f+.071f));
        Ink bloom=i%3?Ink(0xdb0b1e,FLOWER):cream;
        oval(p+u*(.013f+.006f*j),unit(cross(k,v))*.021f,v*(.083f+.014f*randf(i,j)),k*.048f,bloom*(.772f+.361f*randf(i,j)),10,7);
      }
      oval(p-.126f*Y-X*.024f,X*.061f,Y*.10f,Z*.027f,sage,9,5);
   }
 }
};
struct Lantern{
 float f,gap;Frame *polish=nullptr;
 const NumberRack &lamp;
 float energy[6]{};
 Lantern(float t,float opening,const NumberRack &rack):f(t),gap(opening),lamp(rack){
   const float marks[]={-20,11,23,35,48,64,82,153};
   const int take[]={0,1,2,3,4,5,4};
   for(int i=0;i<7;i++)energy[take[i]]+=ease(marks[i]-.46f,marks[i]+1.53f,f)*(1-ease(marks[i+1]-.36f,marks[i+1]+1.63f,f));
 }
 V sky(V r){return mix(V(.081,.037,.071),V(.218,.066,.042),sat(r.y));}
 // March the small V-cut in each solid sheet. The front and rear ray intersections bound the polished return.
 V acrylic(V c,V eye,V ray,float bound,bool mirrored){
   if(fabsf(ray.z)<.004f)return c;
   float t=(focus.z-eye.z)/ray.z;
   if(t<0||t>bound+.21f)return c;
   V p=eye+ray*t-focus;
   if(mirrored&&p.y<-.492f){
    float m=fabsf(p.x);
    float stem=.133f+.011f*cosf(93.f*p.y);
    if(p.y<-.709f&&m<stem)c=mix(c,V(.068,.047,.076)+V(.846,.463,.127)*pulse(p.x+.052f,.023f,.019f),.74f);
    if(p.y>-.734f&&m<.564f)c=mix(c,V(.109,.055,.036)+V(.75,.539,.144)*pulse(wrap(p.y*21.f),.213f,.128f),.63f);
   }
   if(fabsf(p.x)>1.2f||fabsf(p.y)>1.08f)return c;
   if(!mirrored&&boundary(p)<-.012f&&t<bound)c=c*V(.41f,.47f,.54f);

   V slope=ray/ray.z;
   if(control){
     if(boundary(p)<0){
       float ink=0;
       for(int i=0;i<6;i++)if(energy[i]>.05f)ink+=energy[i]*pulse(lamp.plates[i].value(p).x,.035f,.005f);
       c=mix(V(.168,.126,.156),V(1,.742,.31),ink);
     }
     return c;
   }
   int side=ray.z<0?1:-1;
   V edgeSun(1.13,.46,.127),edgeIce(.131,.451,.73);
   float intensity=mirrored?.81f:1.f;
   for(int j=0;j<6;j++){
     int i=side>0?j:5-j;
     float u=(i-2.5f)*pitch;
     V g=p+slope*(u-(i-2.5f)*thick*.23f);
     V front=g+slope*(side*thick*.5f),back=g-slope*(side*thick*.5f);
     float df=boundary(front),db=boundary(back);
     if(min(df,db)>.012f||t+u/ray.z>bound)continue;
     float lum=energy[i];
     if(df>0||db>0){
       float facing=std::clamp((min(df,db)+thick)/thick,.0f,1.f);
       c=c*.36f+mix(edgeIce,edgeSun,lum)*(.43f+.329f*facing+lum*.79f);
     }
     if(df>.001f)continue;
     c=c*V(.923,.957,.971)+V(.004,.014,.027);
     V line=lamp.plates[i].value(front);
     float depth=.77f*max(0.f,.036f-line.x);
     V q=front-slope*(side*depth*.68f);
     V facet=lamp.plates[i].value(q);
     float w=pulse(facet.x,.034f,.0041f),spec=sat(facet.y*.54f-facet.z*.67f);
     float lineEdge=pulse(df+.004f,.003f,.002f)+.72f*pulse(db+.002f,.0025f,.0014f);
     float aura=pulse(line.x,.045f,.024f);
     c+=lineEdge*mix(edgeIce,edgeSun,lum)*(.48f+lum*.62f);
     c+=V(.079,.146,.194)*w*(.24f+.52f*spec);
     c+=V(1.88f,.816f,.196f)*(lum*intensity*w*(.78f+.57f*spec));
     c+=V(1.25,.79,.33)*lum*(.43f*pulse(facet.x,.005f,.004f)+.14f*aura);
     c+=V(1.7,.56,.17)*lum*ease(-.23f,-.54f,g.y)*.24f;
     c+=V(.28,.48,.71)*pulse(g.x+.234f*g.y+.95f*ray.x,.051f,.019f)*.17f;
     if(g.y<-.49f)c+=edgeSun*lum*(.65f+.32f*cosf(g.x*58));
   }
   return c;
 }
 V surface(Pixel a,const Raster& z){
   V n=a.n,r=reflect(a.ray,n),p=a.p,eye=z.cam.b.p,c=a.ink.color;
   int m=a.ink.mat;float l=sat(a.nd)*a.l,v=1-a.nv;
   float occ=max(.23f,1.0f-a.ao*1.51f);
   if(m==GLOW)c*=1.51f;
   else if(m==MIRROR){
     float x=p.x+(p.x>0?-1:1)*gap*1.924f;
     float stripe=r.x-.061f*p.y;
     c=V(.135,.084,.142)+V(.23,.087,.028)*(.5f+.5f*sinf(5.8f*x));
     c+=V(.73,.294,.063)*pulse(stripe+.85f,.08f,.077f);
     c+=V(.316,.251,.12)*pulse(x-1.512f,.196f,.105f);
     c+=V(.183,.324,.47)*pulse(stripe+.23f,.042f,.084f);
     c+=V(.37,.18,.04)*pulse(p.y-3.09f,.09f,.113f);
     c*=.89f+.1f*noise(x*1.2f,p.y*504);
     V k=acrylic(c,p+Z*.004f,r,35,true);
     float smear=.011f+.004f*noise(p.y*46,p.x*74);
     V m=(acrylic(c,p+Z*.004f,r+X*smear,35,true)+acrylic(c,p+Z*.004f,r-X*smear,35,true))*.5f;
     c=mix(c,mix(k,m,.51f),.681f+.204f*noise(p.x,p.y*237));
   }else if(m==BRASS||m==STEEL){
     V e=gloss(r);
     e+=V(.81,.517,.173)*pulse(r.x+.33f,.096f,.056f);
     e+=V(.713,.24,.094)*pulse(r.y-.28f,.071f,.031f);
     c=c*(e+.276f+V(.746,.502,.331)*l);
     c+=V(.78,.514,.123)*p4(v);
     c+=V(1.44,.96,.56)*p16(sat(dot(r,z.light.z)));
   }else if(m==MARBLE){
    c+=V(.121,.062,.051)*noise(p.x*3,p.z*2);
    if(polish)c=mix(c,fromMap(*polish,z,a),.53f);
   }else{
    c*=V(.641,.391,.341)+V(.941,.616,.371)*l+.21f*n.y;
    if(m==CLOTH||m==CERAMIC||m==FLOWER)c+=a.ink.color*V(.371,.31,.24);
    if(m==PLUM)c+=V(.083,.026,.052)*pulse(r.y-.08f,.24f,.16f);
    if(m==CARPET)c*=.84f+.093f*nr(p*98);
    if(m==BLUE)c+=V(.051,.27,.33)*p4(v);
   }
   c*=occ;
   return acrylic(c,eye,a.ray,len(p-eye),false);
 }
};
Frame shot(int w,int h,float t){
 float f=t*143,away=ease(19.f,104.f,f),slide=.101f*ease(94.f,111.f,f)+.899f*ease(105.f,134.f,f);
 Lift s;s.spans=true;s.room(slide,f);s.pedestal();s.cart(f);
 Camera c;V eye=mix(V(.78f,2.17f,3.737f),V(2.87f,1.58f,5.46f),away);
 V aim=mix(focus-Y*.064f,V(-.07f,1.65f,.02f),away)-Y*(slide*.252f);
 c.look(eye,aim,51.f-6.52f*away+.72f*slide,.016f*(1-away));
 static const NumberRack rack;
 Lantern film(f,slide,rack);
 Sun key={unit({-.46f,.926f,.301f}),{0,1,0},6.9f,1228,.003f,20};
 Frame floor=expose(s,mirror(c,Y,0),{key.dir,{},8,0},w/2,h/2,film,1);
 film.polish=&floor;s.floor();
 return finish(expose(s,c,key,w,h,film,2,.004f),.344f,.203f,.009f,.793f,.71f);
}
}
