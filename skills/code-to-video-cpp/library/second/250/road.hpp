// A black and white patrol saloon, built from longitudinal moulds. +Z is its nose.
inline void police(Film&s,V p,float size){
 Local shift(s,pose(p));
 s.box({0,0,-39},{1165,278,159},grey(17),STEEL);
 s.box({0,0,42},{1121,228,8},grey(208),LAMP);
 auto bar=[&](int col,float x0,float y0,float x1,float y1){
    float x=-2.5f*176+col*176;
    s.box({x+(x0+x1)*.5f,(y0+y1)*.5f,54},{abs(x1-x0)+34,abs(y1-y0)+34,11},grey(2),GLASS);
 };
 for(int i=0;i<6;i++){
  if(i!=3)bar(i,-49,-74,-49,74);
  if(i!=2&&i!=3)bar(i,-49,74,49,74);
  if(i!=0&&i!=3)bar(i,-49,-74,49,-74);
  if(i==0||i==5)bar(i,-49,3,49,3);
  if(i==1)bar(i,49,-74,49,74);
  if(i==0)bar(i,49,3,49,74);
  if(i==3)bar(i,0,-74,0,74);
 }
}
inline float searchAngle(Beats b){
 return -.36f+.86f*S(8,69,b.f)-.91f*S(70,117,b.f);
}
inline V searchLight(Beats b){return b.car+V(763,1315,-1008);}
inline void patrol(Film&s,Beats b){
 Local at(s,pose(b.car));
 V lacquer=grey(31),enamel=grey(208),metal=grey(187);
 auto shell=[&](float x,std::initializer_list<V> knots,V c,float h){
   auto knot=[&](int j){return knots.begin()[clamp(j,0,int(knots.size())-1)];};
   s.grid(42,knots.size()*4,WAX,[&](float u,float v){
      float a=tau*u,j=v*(knots.size()-1);int i=floorf(j);
      V k=spline(knot(i-1),knot(i),knot(i+1),knot(i+2),frac(j));
      return Point({x+k.x*spow(cs(a),.58f),h+(k.y-h)*spow(sn(a),.74f),k.z},c,u*3300,v*3400);
   },true);
 };
 s.box({0,434,-2150},{1395,284,3942},grey(17),MATTE);
 shell(0,{{13,471,-4470},{623,787,-4368},{826,926,-3977},{831,956,-3424},{826,950,-1778},{781,933,-1412},{474,875,-854},{387,748,-312},{141,635,-222}},enamel,581);
 shell(0,{{91,812,-1684},{726,991,-1318},{682,1023,-988},{519,1017,-426},{361,974,-20},{323,952,72},{66,784,105}},lacquer,710);
 s.box({0,687,67},{594,488,32},ink,STEEL);
 for(int i=-14;i<=14;i++){
    float x=19.5f*i;float hi=951-abs(x)*.16f;
    s.pipe({x,402,116-abs(x)*.073f},{x,hi,116-abs(x)*.073f},5,7,metal,STEEL,7);
 }
 for(float d:{-1.f,1.f}){
   shell(d*663,{{11,531,-2270},{217,676,-1782},{268,771,-1220},{277,889,-690},{266,907,-216},{217,873,-29},{172,804,71},{121,675,104},{21,512,119}},lacquer,548);
   shell(d*712,{{31,577,-4433},{171,749,-4267},{239,902,-3755},{213,823,-3201},{19,606,-2564}},lacquer,537);
   for(float z:{-654.f,-3577.f}){
     V hub(d*776,341,z);
     s.pipe(hub-X*d*99,hub+X*d*133,350,350,grey(11),MATTE,35);
     s.egg(hub+X*d*126,{34,351,351},grey(18),MATTE,20,22);
     s.egg(hub+X*d*144,{43,237,237},grey(146),STEEL,20,22);
     s.egg(hub+X*d*186,{33,153,153},grey(78),WAX,20,22);
   }
   // Hood strips, bumper guards, skirt and searchlight.
   s.stick({d*301,900,72},{d*315,412,88},21,metal,STEEL);
   s.stick({d*302,893,77},{0,960,121},16,metal,STEEL);
   s.stick({d*405,296,206},{d*405,528,213},29,metal,STEEL);
   s.stick({d*820,729,-1361},{d*820,732,-3420},15,metal,STEEL);
   s.stick({d*862,369,-1052},{d*862,371,-3515},33,metal,STEEL);
   V lamp(d*667,698,69);
   s.egg(lamp,{178,177,80},metal,STEEL);
   s.egg(lamp+Z*44,{143,143,66},ink,MATTE);
   s.egg(lamp+Z*71,{127,127,75},grey(812),LAMP);
   s.egg({d*842,461,110},{63,42,47},grey(278),LAMP,14,9);
   s.egg({d*667,915,-344},{27,20,68},grey(193),STEEL,10,6);
 }
 s.thread([&](float u){return V((u-.5f)*1774,378,196-sq(2*u-1)*137);},54,metal,STEEL,30,10);
 s.thread([&](float u){return V(0,950+81*sn(u*pi*.68f),105-u*1489);},12,metal,STEEL,23,6);
 s.egg({0,986,14},{38,31,80},nickel,METAL,12,8);
 s.box({0,366,254},{405,127,18},grey(26),MATTE);
 // Split windscreen, rear glass, wipers and two silhouettes inside.
 s.box({0,1168,-2606},{1431,568,23},grey(84),GLASS);
 for(float d:{-1.f,1.f}){
   V u(d*742,913,-1366),v(d*621,1439,-1726);
   s.pipe(u,v,52,49,lacquer,WAX,11);
   s.pipe(u+Z*31,v+Z*31,25,25,metal,STEEL,8);
   s.pipe({d*744,908,-2588},{d*621,1439,-2528},64,61,lacquer,WAX,11);
   s.pipe({d*744,908,-3256},{d*621,1419,-3021},88,82,lacquer,WAX,11);
   s.stick({0,961,-1317},u+Y*48,31,metal,STEEL);
   s.stick({0,1464,-1697},v,29,metal,STEEL);
   V g(d*339,981,-1318);
   V w=g+V(239*cs(.157f*b.f),130+136*abs(sn(.157f*b.f)),-145);
   s.stick(g,w,9,grey(34),STEEL);
   s.stick(w+V(137,68,-49),w-V(137,68,-49),14,ink,STEEL);
   s.egg({d*325,1080,-1902},{207,156,125},ink,CLOTH);
   s.egg({d*325,1258,-1895},{87,112,95},grey(83),MATTE);
   Local hat(s,pose({d*325,1240,-1892},-.08f,.09f));
   cap(s,ink,nickel);
 }
 s.stick({0,925,-1295},{0,1422,-1661},25,metal,STEEL);
 shell(0,{{21,1330,-3412},{628,1409,-3164},{710,1553,-2751},{716,1557,-1902},{685,1514,-1649},{162,1439,-1586}},lacquer,1423);
 police(s,{0,1715,-1839},1);
 s.lathe({0,1860,-1820},{{111,0},{97,24},{84,72},{54,104},{1,111}},grey(107+640*b.pulse),LAMP,28);
 s.egg({0,1901,-1820},{61,65,58},grey(182+854*b.pulse),LAMP);
 s.pipe({747,954,-1365},{768,1310,-1171},28,25,metal,STEEL);
 V point(763,1315,-1008);
 V direction=yaw({0,-.173f,1},searchAngle(b));
 s.egg(point-direction*124,{141,141,131},metal,STEEL,16,9);
 s.pipe(point-direction*128,point,151,151,nickel,STEEL,22);
 s.egg(point,{129,129,34},grey(578),LAMP,22,12,pose({},searchAngle(b),.19f));
}
inline float searchHit(Beats b,V p){
 V d=yaw(p-searchLight(b),-searchAngle(b));
 if(d.z<39)return 0;
 float q=d.x/(121+.117f*d.z);
 float r=(d.y+.19f*d.z)/(103+.086f*d.z);
 return S(1.33f,.54f,q*q+r*r);
}
inline float pavement(Film&s,Surface a,Beats b) {
 V p=a.p;
 float water=.52f*fBm2(p.x*.009f,p.z*.061f)+.36f*fBm2(p.x*.026f,p.z*.149f)+.47f*fBm2(p.x*.002f,p.z*.0027f);
 float d=luma(a.c);
 float value=d*(.29f+.16f*water);
 bool road=p.x<-1526;
 if(!road){
  float phase=frac((p.x+(.38f*p.y)-p.z*(-.22f+.82f*s.t)+1240*s.t-801)/351);
  float bars=S(.168f,.203f,phase)*S(.94f,.893f,phase);
  value+=d*(.38f+.27f*pos(a.n.y))*(s.control?.67f:s.pcf(p,11,1)*bars);
 }
 // View-dependent, water-broken reflections of lamps on the road.
 auto trace=[&](V lamp,float power,float breadth){
   V toEye=s.cam.f.p-p,toLamp=lamp-p;
   float dist=pos(-toLamp.z);
   if(!dist)return 0.f;
   float ray=lamp.x+(s.cam.f.p.x-lamp.x)*dist/(toEye.z+dist);
   float spec=bell((ray-p.x+water*97)/(breadth+dist*.027f));
   float range=pos(lamp.y-p.y)*toEye.z/max(1.f,toEye.y);
   float bright=spec*bell((range-dist)/(1627.f+range*.93f));
   return power*bright*sat(.51f+water*.89f);
 };
 for(float a:{-1.f,1.f}){
    V p0=b.car+V(a*667,698,186);
    V q=p-p0;
    float cut=S(-100,-502,q.y)*window(0,474,5208,8640,q.z);
    float spill=bell((q.x-.044f*q.z)/(270+.188f*q.z))*cut;
    value+=spill*(63+water*52)*(road?1:.47f);
    value+=trace(p0,345,54)*(road?1:.21f);
 }
 for(int i=0;i<3;i++)value+=trace({-1358,2640,-6762-4194.f*i},106,83)*(road?1:.23f);
 value+=trace(b.car+V(0,1860,-1820),240*b.pulse,91);
 value+=searchHit(b,p)*(156+water*32);
 value+=pos(water+.28f)*19+pos(a.n.y)*4;
 return mix(value,125.f,.65f*S(-7401,-18120,p.z));
}
