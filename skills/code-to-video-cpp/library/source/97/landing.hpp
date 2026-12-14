// Flight of Stairs. Coordinates in metres. The turn is a ruled shell in plan until the second lift.
struct Landing:Lab{
 enum {plain,panel,oake,onyx,gold,glass,mahogany,black,gilt,keys,linen,cord,marble,stone,post,cast,trace,scar};
 Ink brass=Ink(0xf9b85a,gold),g=Ink(0xffc96b,gilt),wood=Ink(0xb33821,mahogany),blackwood=Ink(0x34191d,black),pale=Ink(0xfff1cd,keys);
 float t,hit,lift,reach,tilt;
 Basis p;
 Landing(int w,int h,float T):Lab(w,h),t(T){
   hit=ease(-.074f,.286f,t);lift=ease(.397f,.842f,t);reach=ease(.61f,1.12f,t);tilt=ease(.38f,.72f,t)-.61f*ease(.84f,1.12f,t);
   p=first(hit); p.p.x-=.305f*hit;
   float back=ease(.284f,.483f,t);
   p.p+=V(-.374f*back+2.09f*reach,1.45f*lift+.22f*reach,-.76f*reach-.21f*lift);
   p=p.yaw(-.31f*back+.44f*reach).roll(.71f*tilt);
   piano(); stairs();
   if(!control)envelope();
   float move=ease(-.13f,1.08f,t);
   V aim={-.605f+.525f*hit+.42f*reach,1.035f+1.59f*lift,-.22f*reach};
   cam.look(aim+V(-1.95f+2.6f*move,1.2f+1.26f*move,4.28f-.15f*move),aim,53+11*move,-.028f+.062f*move);
   sun={unit(V(-.72f,1,.49f)),{0,1,0},8.3f,1410,.0025f};
   stock={cam.focus,.91f,17,.25f,.23f,.014f,1.04f,.85f,.73f};
   foot=V(.41,.285,.31);bounce=V(.48,.53,.61);sunlight=V(.79,.645,.4);rim=V(.98,.76,.53);width=.108f;
   shoot(*this);
 }
 Basis first(float s)const{return Basis{V(-1.48f+1.57f*s,1.04f,.15f-.17f*s)}.yaw(-.61f+.77f*s);}
 void piano(){
   auto &s=live;
   auto box=[&](float x,float y,float z,float w,float h,float d,Ink i){s.box(p,{x,y,z},{w,h,d},i);};
   auto rim=[&](float x,float y,float z,float w,float h,float r,Ink i){
    for(float a:{-1.f,1.f}){
     box(x,y+a*h*.5f,z,w,r,r,i);box(x+a*w*.5f,y,z,r,h,r,i);}
   };
   s.trim(p.shift({0,0,-.14}),{2.16,1.49,.52},.024,wood);
   for(float a:{-1.f,1.f}){
     box(0,.758f*a,-.122,2.27,.075,.616,wood);
     box(0,.717f*a,-.122,2.225,.019,.6,g);
     box(0,.691f*a,-.12,2.19,.032,.557,blackwood);
     box(a*1.057,0,-.012,.082,1.45,.624,wood);
     box(a*1.057,.29,.268,.06,.79,.08,blackwood);
     box(a*1.057,.29,.312,.036,.79,.01,g);
     s.trim(p.shift({a*1.04f,-.026,.34}),{.118,.17,.334},.023,wood);
     Basis b=p.shift({a*1.018f,-.74,.368});
     s.turned(b,{{0,.102},{.085,.103},{.093,.079},{.115,.079},{.14,.063},{.153,.065},{.184,.045},{.46,.074},{.51,.065},{.545,.095},{.60,.085},{.645,.13}},wood,24);
     for(float k:{.092f,.14f,.19f,.49f,.53f,.566f})s.torus(b.at(0,k),b.x,b.z,k<.18?.075:k<.3?.048:.082,.009f,g,18,6);
     s.rod(b.at(0,-.023),b.at(0,.019),.105,blackwood);
     for(float z:{.375f,-.34f}){
      V wheel=p.at(a*1.02,-.813,z);
      s.rod(wheel-.042f*p.x,wheel+.042f*p.x,.06,blackwood,15);
      s.rod(wheel-.045f*p.x,wheel+.045f*p.x,.033,g,15);
     }
   }
   box(0,-.096,.30,2.212,.105,.451,wood);
   box(0,-.055,.30,2.217,.013,.453,g);box(0,-.14,.30,2.192,.024,.414,blackwood);
   box(0,.11,.163,1.997,.176,.093,wood);
   box(0,.194,.173,2.004,.029,.134,blackwood);
   box(0,.215,.169,2.004,.014,.131,g);
   for(int k=0;k<52;k++){
    float x=(k-25.5f)*.03725f;
    box(x,-.022,.334,.0357,.057,.332,pale*(.92f+.12f*randf(k)));
    int j=(k+5)%7;
    if(j!=2&&j!=6&&k<51)box(x+.018625,.018,.284,.023,.049,.195,Ink(0x151824,black));
   }
   for(int j=-1;j<=1;j++){
    box(.117*j,-.664,.286,.055,.042,.303,g);
    s.ell(p.shift({.117f*j,-.657,.433}),{.045,.025,.085},g);
   }
   for(int j=-1;j<=1;j++){
    float x=j*.624f;
    box(x,.46,.12,.594,.39,.02,blackwood);
    box(x,.46,.132,.573,.367,.02,wood*(j?1.03f:.85f));
    rim(x,.46,.149,.565,.353,.013,g);rim(x,.46,.148,.52,.306,.006,g);
    rim(x,-.428,.134,.57,.391,.02,blackwood);rim(x,-.428,.146,.555,.366,.008,g);
    Basis b=p.shift({x,.46,.153});
    s.torus(b.p,b.x*1.39,b.y,.11,.0075,g,36,5);
    for(float a:{-1.f,1.f}){
     V v=b.x*a,u=b.y,o=b.p;
     s.spline(o-u*.079f,o+v*.073f+u*.041f,o+v*.119f-u*.03f,o+v*.029f+u*.077f,.009,g);
     s.spline(o+v*.15f,o+v*.26f+u*.11f,o+v*.24f+u*.13f,o+v*.19f+u*.095f,.006,g,12);
     s.spline(o+v*.15f,o+v*.26f-u*.11f,o+v*.24f-u*.13f,o+v*.19f-u*.095f,.006,g,12);
     s.ell(b.shift({a*.205f,0,0}),{.025,.012,.012},g,9,5);
    }
    for(int k=-2;k<=2;k++)s.rod(b.at(.016*k,-.065f+.015f*abs(k)),b.at(.016*k,.052),.003,g,5);
    s.rod(b.at(-.058,.052),b.at(.058,.052),.008,g);
   }
   // Double woven cradle. Belt ends and wire rope share the rocking spreader beam.
   Basis beam=p.shift({0,1.44,-.048}).roll(-.49f*tilt);
   s.trim(beam,{1.98,.079,.123},.025,blackwood);
   for(float a:{-1.f,1.f}){
    float x=.681f*a;V o=beam.at(.885*a,0,0);
    s.rod(beam.at(.868*a),beam.at(.906*a),.074,g,16);
    s.rod(o,beam.at(a*.882,6,-.14),.014,Ink(0xd5b58b,cord));
    for(float k:{-1.f,1.f}){
     V path[]={o,p.at(x,.79,k*.302-.123),p.at(x,.216,k*.428+.008),p.at(x,.056,k*.484+.037),p.at(x,-.139,k*.487+.055),p.at(x,-.8,k*.346-.103),p.at(x,-.8,-.1)};
     for(int j=0;j<6;j++){
       V u=path[j],v=path[j+1],d=p.x*.053f;
       s.quad(u-d,v-d,v+d,u+d,Ink(0x16434b,linen));
       for(float a:{-.79f,.79f})s.rod(u+d*a,v+d*a,.0054,Ink(0xe2c182,linen),5,false);
     }
    }
   }
 }
 void stairs(){
   Set&s=live; Ink rail(0x352730,onyx),green(0x14535a,panel),cream(0xe7ba8a,stone),white(0xffdaa1,marble);
   // Checkered landing, inlaid step noses and curved stair rods
   for(int i=-9;i<=9;i++)for(int k=-7;k<=8;k++)
     s.box({i*.548f,-.05f,k*.548f},{.545,.099,.545},Ink((i+k)%2?0x36545a:0xdfbd90,marble));
   for(int i=0;i<16;i++){
     float x=.966f+.29f*i,y=.18f*i;
     s.box({x,y-.02f,-.56},{.303,.27,2.241},cream);
     s.box({x-.02f,y+.114f,-.56},{.323,.026,2.29},white);
     s.box({x-.149f,y+.077f,-.56},{.035,.036,2.312},brass);
     s.box({x-.021f,y+.132f,-.68},{.33,.013,1.064},Ink(0x761a29,linen));
     s.box({x-.188f,y+.04f,-.68},{.009,.184,1.064},Ink(0x761a29,linen));
     for(float side:{-.47f,.47f})s.box({x-.024f,y+.139f,-.68f+side},{.34,.006,.023},brass);
   }
   for(int j=1;j<=14;j++){
     V u={1.09f+.29f*j,.18f*j+.123f,.362f};
     s.turned({u},{{0,.064},{.07,.064},{.095,.045},{.16,.05},{.185,.025},{.25,.028},{.34,.045},{.54,.021},{.72,.026},{.775,.056},{.828,.045},{.86,.023},{1.18,.025}},rail,12);
     for(float y:{.16f,.33f,.779f})s.rod(u+Y*(y-.012f),u+Y*(y+.012f),.052f,brass,12);
     s.torus(u+V(.145,.598,0),X,Y,.118f,.012,rail,20,5);
   }
   s.rod({1.09,1.302,.362},{5.15,3.822,.362},.071,rail,18);
   s.rod({1.09,1.213,.362},{5.15,3.733,.362},.012,brass);
   Basis b={V(1.17,0,.17)};
   s.box(b,{0,.763,0},{.459,1.51,.49},Ink(0xffd2a3,post));
   for(float a:{.086f,.173f,1.256f,1.361f,1.397f,1.49f}){
    s.box(b,{0,a,0},{.508,.054,.552},a==1.397f?brass:white);
   }
   s.box(b,{0,.7,.249},{.35,.927,.01},green);
   for(float a:{-1.f,1.f})s.box(b,{a*.14f,.7,.256},{.015,.875,.01},brass);
   for(int i=0;i<4;i++)s.torus(b.at(0,.416f+.19f*i,.265f),X,Y,.09,.01,brass,18,6);
   s.turned(b,{{1.51,.22},{1.54,.192},{1.63,.085},{1.69,.105},{1.74,.09}},brass);
   s.ball(b.at(0,1.793),V(.126),brass,24,14);
   // Back arcade and fan lights
   s.box({0,2,-3.4},{14,11,.21},green);
   for(int a=-3;a<=3;a++){
     float x=a*2.35f+.22f;
     s.box({x,1.986,-3.21},{1.54,1.953,.148},Ink(0xffc067,glass));
     s.arc({x,2.95,-3.136},X,Y,0,.774,0,pi,Ink(0xffcb81,glass),36);
     for(int i=0;i<4;i++)s.ring({x,2.95,-3.129f+i*.025f},X,Y,.77f+i*.061f,.832f+i*.061f,0,pi,.067,i%2?brass:cream,48);
     for(int i=1;i<8;i++){
       V o={x,2.95,-3.102};
       s.rod(o,o+.77f*xy(i*pi/8),.014,rail);
     }
     for(int i=-2;i<=2;i++){
       s.box({x+.383f*i,1.975,-3.102},{.039,2,.06},i%2?rail:cream);
       s.box({x,1.975f+i*.48f,-3.1},{1.56,.032,.068},rail);
     }
     for(int side:{-1,1}){
       Basis a={V(x+.906f*side,0,-3.045f)};
       s.turned(a,{{0,.174},{.21,.174},{.244,.121},{.36,.102},{2.78,.101},{2.827,.117},{2.90,.163},{2.96,.171}},cream);
       for(float y:{.284f,2.771f,2.91f,2.97f})s.rod(a.at(0,y),a.at(0,y+.031),y>2.84?.17:.125,brass,14);
     }
     s.box({x,.89,-3.01},{1.76,.086,.32},white);
     for(float y:{.16f,.743f,4.13f,4.22f})s.box({x,y,-3.17},{2.35,.041,.16},brass);
   }
   for(int a=-10;a<=10;a++){
    V u={.396f*a,.03f,-2.146};
    s.rod(u,u+Y*.86f,.022,rail);
    s.torus(u+V(.198,.443,0),X,Y,.172,.015,brass,18,7);
   }
   s.rod({-4,.91,-2.146},{4,.91,-2.146},.064,rail,16);
 }
 // Each horizontal band has its own sampled convex envelope. Additional
 // profiles index the original approach at exact instants.
 void envelope(){
   int N=36;
   auto band=[&](float h0,float h1,float near,float far,float w){
    vector<V> hull,pts;
    for(int i=0;i<=N;i++)for(float u:{-w,w})for(float v:{near,far})pts.push_back(first(hit*i/N).at(u,h0,v));
    std::sort(pts.begin(),pts.end(),[](V a,V b){return a.x<b.x||(a.x==b.x&&a.z<b.z);});
    auto push=[&](V a,int begin){while(hull.size()>=begin+2&&cross(hull.back()-hull[hull.size()-2],a-hull.back()).y<1e-7f)hull.pop_back();hull.push_back(a);};
    for(V p:pts)push(p,0);int lo=int(hull.size())-1;
    for(int i=int(pts.size())-2;i>=0;i--)push(pts[i],lo);
    V z=Y*(h1-h0);
    for(int j=1;j<hull.size();j++){
     V a=hull[j-1],b=hull[j];
     ghost.quad(a,b,b+z,a+z,Ink(0x17dbef,cast));
     ghost.tri(hull[0]+z,a+z,b+z,Ink(0x5ae7ef,cast));
     ghost.tri(hull[0],a,b,Ink(0x1aace1,cast));
     for(V u:{O,z})ghost.rod(a+u,b+u,.006,Ink(0xc7ffff,trace),6);
    }
   };
   band(-.798,-.145,-.426,.202,1.129);
   band(-.145,.064,-.426,.521,1.129);
   band(.064,.798,-.426,.202,1.129);
   for(int k=0;k<=12;k++){
     if(k>12*hit)break;Basis b=first(k/12.f);
     for(float side:{-1.f,1.f}){
       float x=side*1.13f;
       Ink i=Ink(0x87f5ff,trace)*(k==12?1.31f:.66f);
       auto line=[&](V a,V c){ghost.rod(b.at(a),b.at(c),.0048f,i,6);};
       line({x,.8,.204},{x,.8,-.432});
       line({x,.8,.204},{x,.063,.204});line({x,-.145,.204},{x,-.8,.204});
       line({x,.063,.524},{x,-.145,.524});
       line({x,-.8,.204},{x,-.8,-.432});
     }
   }
   // Contact film lies on the two exposed faces of the pier.
   if(hit>.79f){
    Basis b=first(hit);
    for(int i=0;i<48;i++){
     float h=-.795f+i*.033f,z=h>-.15&&h<.065?.52f:.203f;
     float x=.934f,Z0=-.073f,Z1=clamp((z-(x-b.p.x)*b.z.x)/b.z.z+b.p.z,Z0,.41f);
     if(b.at(1.128,h,Z0).x>x&&Z1>Z0)
        ghost.box({x,1.04f+h,(Z0+Z1)*.5f},{.015,.033,Z1-Z0},Ink(0xff340e,scar));
    }
   }
 }
 V sky(V ray)const{return rgb(0x8b6b52);}
 V surface(const Pixel&a,const Raster&r)const{
   int m=a.ink.mat;
   V u=a.p,c=a.ink.color;
   if(m==glass){
     float l=noise(u.x*2,u.y*2)*.24f+.06f*noise(u.x*43,u.y*43);
     return c*(1.04f+.31f*ease(1.f,3.18f,u.y)+l)*(.87f+.18f*wave(1.8f*u.x+3.1f));
   }
   if(m==gold||m==gilt)return metal(a,c);
   if(m==marble||m==stone||m==post){
     float i=u.x+u.z+.16f*u.y,j=u.y+u.z*.51f-u.x*.23f;
     float k=fb(3*i,4*j),l=fb(11*i+2*k,13*j);
     c*=.92f+.137f*k+.07f*l-.13f*bell(29*(k+.12f*l-.23f))+.038f*noise(i*146,j*136);
     c*=.8f+.22f*wave(2.1f*(u.x-u.z*.96f)-2.3f*u.y);
     V result=paint(a,c,.17f);
     if(m==post&&!control&&hit>.8f){
       V q=first(hit).inv(u);
       float depth=1.131f-q.x;
       if(q.z<(abs(q.y)<.15?.525f:.21f)&&q.y>-.8f)result=mix(result,rgb(0xff3216)*1.7f,ease(-.006f,.01f,depth));
     }
     return result;
   }
   if(m==mahogany||m==black||m==keys||m==linen||m==cord){
     V q=p.inv(u);
     float w=q.y+.51f*q.z+.04f*noise(q.x*4,q.y*6)+.008f*noise(q.x*8,q.y*28);
     if(m==mahogany){
       float v=.066f*noise(q.x*7,w*107)+.057f*sinf(186*w)+.091f*fb(q.x*3,w*14);
       c*=1+v;
     }
     if(m==linen)c*=.9f+.097f*sinf(q.x*530)+.08f*sinf((q.y+q.z)*460);
     V R=reflect(a.ray,a.n);
     float area=sat(.5f-.74f*R.x)*bell((R.y-.16f)*4.2f)+bell((R.x+.57f)*9)*.25f;
     return paint(a,c,m==keys?.14f:.32f)+ivory*((m==linen?.015f:.162f)*area+.095f*sq(1-a.nv))*(1-a.ao*.66f);
   }
   return paint(a,c*(.92f+.073f*noise((u.x+u.z)*31,u.y*31)),.16f)*(.67f+.22f*wave(u.x*2-u.y));
 }
 V layer(V val,const Pixel&a,float behind,int m)const{
   float fade=ease(-.04f,.19f,hit),mask=m>=mahogany&&m<=cord?.18f:1;
   V q=a.p;
   if(q.x>.858f&&q.z>-.123f&&q.y<1.58f&&hit>.82f){float wt=ease(.858f,.951f,q.x)*ease(.82f,.97f,hit);val=mix(val,V(1.72,.155,.033)*(.78f+.27f*wave(q.x*93+q.y*68)),.97f*wt);if(wt>.22f)return val;}
   if(a.ink.mat==scar)return mix(val,V(1.86,.18,.035)*(.67f+.46f*wave(q.y*96+q.z*87)),.95f);
   float edge=cube(1-a.nv);
   if(a.ink.mat==trace)return mix(val,a.ink.color*1.51f,mask*fade*.94f);
   float grid=bell(saw((q.y+q.z*.21f)*19)*17);
   float fresnel=bell(saw((q.x+q.z*.32f)*4)*37);
   float opacity=(.27f+.41f*edge+.14f*grid+.12f*fresnel)*mask*fade;
   return mix(val,a.ink.color*(.75f+.27f*a.n.y+.82f*edge+.23f*grid+.14f*fresnel),opacity)+cold*(mask*edge*.17f*fade);
 }
};
