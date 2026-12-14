// Cutoff in a meandering channel. Advect the banks by smoothed curvature,
// then retain the passage times of the inner toes as raised sand ridges.
namespace C {
struct Course {
 static constexpr int N=385;
 static constexpr float width=.498f;
 using Bank=std::array<V,N>;
 struct Reach {int l,r;float gap;V meet;};
 vector<Bank> beds;
 Reach reach;
 Bank start(){
    Bank result;
    for(int i=0;i<N;i++){
      result[i]=spline({{-13,0,-.139},{-9.17,0,-.553},{-7.446,0,.146},{-5.44,0,1.972},{-3.66,0,2.112},{-2.19,0,1.743},{-1.568,0,.728},
        {-2.194,0,-.244},{-2.828,0,-1.539},{-2.557,0,-2.862},{-1.421,0,-3.541},{.224,0,-3.39},{1.729,0,-3.012},{2.496,0,-2.316},{2.643,0,-1.318},{1.8,0,-.258},{1.55,0,.69},
        {2.641,0,1.683},{4.836,0,2.068},{6.49,0,1.387},{8.112,0,-.382},{9.179,0,-.88},{12.62,0,.781}},float(i)/(N-1));
    }
    return result;
 }
 static V get(const Bank&b,int i){return b[clamp(i,0,N-1)];}
 static Reach find(const Bank&b){
   Reach k={0,0,1e4f,O};
   for(int i=73;i<=139;i++)for(int j=256;j<=300;j++){
     float d=len(b[i]-b[j]);if(d<k.gap)k={i,j,d,.5f*(b[i]+b[j])};
   }
   return k;
 }
 void advance(Bank &b,float speed){
   Bank v{},vel{},dst;
   for(int i=0;i<N;i++){
     V left=get(b,i-16),right=get(b,i+16);
     V tangent=unit(right-left);
     V n=V(tangent.z,0,-tangent.x);
     float k=dot(n,b[i]-(left+right)*.5f)/max(.23f,len(right-left));
     float focus=gauss((b[i].z-.708f)/1.441f)*gauss(b[i].x/3.08f);
     float drag=.768f+.743f*focus+.119f*noise(b[i].x,b[i].z);
     v[i]=n*(step(-.223f,.223f,k)*2-1)*drag;
   }
   for(int i=0;i<N;i++){
      V k;
      for(int j=-10;j<=10;j++)k+=get(v,i+j)*(11-abs(j));
      vel[i]=k/121;
   }
   for(int i=0;i<N;i++){
     dst[i]=b[i]+speed*vel[i]+.183f*(get(b,i-2)+get(b,i+2)-2*b[i]);
   }
   b=dst;
 }
 Course(){
   Bank now=start();
   beds.push_back(now);
   while(beds.size()<50){
     advance(now,.0521f);
     beds.push_back(now);
     reach=find(now);
     if(reach.gap<2*width)break;
   }
 }
 Bank at(float f)const{
   float h=sat(f)*(beds.size()-1);int j=min(int(beds.size())-2,int(h));
   Bank b;
   for(int i=0;i<N;i++)b[i]=mix(beds[j][i],beds[j+1][i],h-j);
   return b;
 }
};
struct Survey {
 static constexpr int W=657,H=489;
 static constexpr float step=.032f;
 static constexpr int count=W*H;
 static V at(int x,int z){return V((x-W/2)*step,0,(z-H/2)*step);}
 static int ix(float x){return clamp(int(x/step+W/2+.5f),0,W-1);}
 static int iz(float z){return clamp(int(z/step+H/2+.5f),0,H-1);}
 static int index(V p){return ix(p.x)+iz(p.z)*W;}
 struct Trace {
   float gap=2,across=0,along=0;
   V dir;
 };
 vector<Trace> v;
 Survey():v(count){}
 void path(V a,V b,float length,float end){
   int x0=ix(min(a.x,b.x)-1.03f),x1=ix(max(a.x,b.x)+1.03f);
   int z0=iz(min(a.z,b.z)-1.03f),z1=iz(max(a.z,b.z)+1.03f);
   V d=b-a;
   float span=len(d);
   if(span<.00001f)return;
   V t=d/span,n={t.z,0,-t.x};
   for(int z=z0;z<=z1;z++)for(int x=x0;x<=x1;x++){
      V r=at(x,z)-a;
      float f=sat(dot(r,t)/span);
      float ds=len2(r-d*f);if(ds>1.04f)continue;
      Trace &c=v[x+z*W];if(ds>=sq(c.gap))continue;
      c={sqrtf(ds),dot(r,n),mix(length,end,f),t};
   }
 }
 template<class F>float route(int l,int r,F fn,float d=0){
   for(int i=l;i<r;i++){
     V a=fn(i),b=fn(i+1);float k=d+len(b-a);
     path(a,b,d,k);d=k;
   }
   return d;
 }
};
struct Archive{
 Course course;
 struct Layer{float sand=0,ridge=0;};
 struct Mark{Layer old[7];float noise=0,loam=0;};
 vector<Mark> marks;
 Archive():marks(Survey::count){
   for(int k=0;k<Survey::count;k++){
     V p=Survey::at(k%Survey::W,k/Survey::W);
     marks[k].noise=fractal(6.1f*p.x,6.1f*p.z,4);
     marks[k].loam=fractal(.893f*p.x,.816f*p.z,4);
   }
   for(int era=-12;era<=18;era+=3){
     Survey survey;
     Course::Bank b=era>=0?course.beds[era]:course.beds.front();
     if(era<0)for(int i=0;i<course.N;i++)b[i]+=float(era)/7*(course.beds[7][i]-b[i]);
     survey.route(0,course.N-1,[&](int i){return b[i];});
     for(int i=0;i<Survey::count;i++){
       auto &v=survey.v[i];
       auto &m=marks[i];
       float d=v.gap-course.width+.032f*m.noise-.053f*m.loam;
       int j=max(0,era/3);
       if(j)m.old[j]=m.old[j-1];
       // A point bank emerges inside each eroding loop. The next pass
       // buries part of that ridge, giving alternating swales and crests.
       m.old[j].sand=max(m.old[j].sand,ease(.095f,-.162f,d));
       m.old[j].ridge=max(m.old[j].ridge,gauss((d+.035f)/.061f));
     }
   }
 }
};
struct Plain {
 enum Mat {MUD=1,FOAM,CROWN,TRUNK};
 Archive &history;
 float t,after,disconnect,travel;
 Camera cam;Scene s;
 Sun sun;
 struct Site{float d=0,bar=0,ridge=0,pool=0,height=0,station=0,across=0;};
 vector<Site> sites;
 Plain(Archive&a,float time):history(a),t(time),sites(Survey::count){
   travel=sat((t+.003f)/.589f);
   after=ease(.578f,.846f,t);
   disconnect=ease(.623f,.96f,t);
   float arc=.335f-.612f*t;
   V aim(.091f-.139f*t,.0f,-.39f-.177f*after);
   float rise=15.94f-1.139f*sinf(pi*t)+.893f*t;
   V eye=aim+V(sinf(arc)*3.64f,rise,3.273f+.894f*t);
   cam.look(eye,aim,55.39f,arc*.617f);
   sun={unit(V(-.953f,.924f-.315f*t,-.412f+.451f*t)),O,22.417f,1964,.0032f};
   s.tris.reserve(551000);
 }
 static Site blend(const Site&a,const Site&b,float f){
   return {mix(a.d,b.d,f),mix(a.bar,b.bar,f),mix(a.ridge,b.ridge,f),mix(a.pool,b.pool,f),mix(a.height,b.height,f),mix(a.station,b.station,f),mix(a.across,b.across,f)};
 }
 Site sample(V p)const{
    float x=clamp(p.x/Survey::step+Survey::W/2,0.f,float(Survey::W-2));
    float z=clamp(p.z/Survey::step+Survey::H/2,0.f,float(Survey::H-2));
    int k=int(x)+int(z)*Survey::W;
    return blend(blend(sites[k],sites[k+1],x-int(x)),blend(sites[k+Survey::W],sites[k+1+Survey::W],x-int(x)),z-int(z));
 }
 void evolve(){
   const Course &c=history.course;
   auto b=c.at(travel);
   int l=c.reach.l,r=c.reach.r;
   float cut=after;
   auto previous=[&](int i){return b[i];};
   auto fresh=[&](int i){
      int a=l-18,d=r+20;
      if(i<a||i>d)return b[i];
      float f=i<=l?.463f*(i-a)/(l-a):.574f+.426f*(i-r)/(d-r);
      V far=bez(b[a],b[a]+V(1.573,0,-.354),b[d]-V(1.396f,0,.477f),b[d],f);
      return mix(b[i],far,cut);
   };
   Survey main,loop;
   float station=main.route(0,l,fresh);
   float k0=loop.route(l,r,previous,station);
   float k1=station+len(fresh(r)-fresh(l));
   float wrap=k0;
   main.route(r,c.N-1,fresh,wrap);
   if(cut>0){
     float spread=ease(.579f,.668f,t);
     V centre=(fresh(l)+fresh(r))*.5f;
     main.path(fresh(l),mix(fresh(l),centre,spread),station,station+.5f*spread*(k1-station));
     main.path(mix(fresh(r),centre,spread),fresh(r),wrap-.5f*spread*(k1-station),wrap);
   }
   for(int k=0;k<Survey::count;k++){
     V p=Survey::at(k%Survey::W,k/Survey::W);
     const auto&m=main.v[k],&o=loop.v[k];auto &im=history.marks[k];
     float plug=ease(-.431f,.71f,p.z+.841f*disconnect-.88f)*ease(2.378f,1.006f,abs(p.x));
     float active=m.gap-c.width-.088f*im.loam;
     float still=o.gap-c.width-.088f*im.loam+cut*.021f+disconnect*(.129f+.823f*plug);
     float diff=min(still,active)+.053f*im.noise;
     float off=ease(.136f,-.098f,still-active);
     const auto&near=still<active?o:m;
     float aggradation=0,ridge=0;
     if(!control){
       float layer=travel*6;
       int j=min(5,int(layer));float g=curve(layer-j);
       float deposit=mix(im.old[j].sand,im.old[j+1].sand,g);
       // The short-lived throat also bears a plug left by the bypass.
       float throat=ease(1.009f,.291f,abs(p.x-c.reach.meet.x))*ease(.988f,.517f,abs(p.z-.711f));
       deposit=max(deposit,throat*ease(.648f,.751f,t));
       float slip=mix(im.old[j].ridge,im.old[j+1].ridge,g);
       aggradation=deposit*ease(-.021f,.047f,diff);
       ridge=slip*aggradation*ease(-.018f,.058f,diff);
     }
     float terrain=(.048f+.014f*im.loam+.006f*im.noise+.048f*ridge+.034f*(1-aggradation))*ease(-.036f,.183f,diff)-.083f*ease(.019f,-.127f,diff);
     float dark=off*ease(.626f,.968f,t+.043f*im.loam-.051f*plug);
     sites[k]={diff,aggradation,ridge,dark,terrain,near.along,near.across};
   }
   mesh(s,(Survey::W-1)/2,(Survey::H-1)/2,[&](float u,float v){
       int x=int(u*(Survey::W-1)+.5f),z=int(v*(Survey::H-1)+.5f);
       V p=Survey::at(x,z);
       return p+Y*sites[x+z*Survey::W].height;
   },[](float,float){return Ink(0x907559,MUD);},false);
   s.quad({-14,0,-11},{14,0,-11},{14,0,11},{-14,0,11},Ink(0x92c6c9,FOAM));
 }
 void forest(){
   for(int i=0;i<21421;i++){
     V p(signedf(i,37)*10.32f,0,signedf(i,14)*7.72f);
     auto q=sample(p);
     float h=q.height,x=p.x,z=p.z;
     float grow=ease(.018f,.162f,q.d);
     const auto&a=history.marks[Survey::index(p)];
     float margin=1-q.bar*(.934f-.207f*a.loam-.183f*q.ridge);
     float k=sat(grow*margin);
     if(k<.055f)continue;
     float size=k*(.047f+.142f*sq(randf(i,3)))*(1+.213f*a.loam);
     float span=k*(.061f+.212f*sq(randf(i,6))+.051f*a.loam);
     float variant=randf(i,53);
     V color=mix(rgb(0x0c3540),rgb(0x528447),sat(.132f+.776f*variant+.31f*noise(.66f*x,.623f*z)));
     float dry=gauss((a.loam-.376f)/.273f)*sq(randf(i,37));
     color=mix(color,rgb(0xb5a448),dry*.68f);
     float breeze=.073f*sinf(x*4.14f+z*2.47f+t*22);
     V centre=p+Y*(h+.664f*span)+X*size*breeze;
     int n=size>.122f?6:5;
     V v[7],norm[7];
     for(int j=0;j<n;j++){
       float a=tau*(j+.21f*signedf(i,13+j))/n;
       norm[j]=xz(a);
       v[j]=centre+norm[j]*size*(.696f+.49f*randf(i,j+20))+Y*(.148f*span*signedf(i,j+42));
     }
     int count=size>.089f?2:1;
     for(int j=0;j<n;j++){
       int l=(j+1)%n;
       V pnt=centre+Y*.711f*span;
       V u=centre+.76f*(v[j]-centre)+Y*(.5f*span);
       V w=centre+.76f*(v[l]-centre)+Y*(.5f*span);
       V base=centre-span*.846f*Y;
       Ink col(color*(.867f+.166f*randf(i,45+j)),CROWN);
       V m=unit(norm[j]+Y),o=unit(norm[l]+Y);
       if(count==2){
          s.stri(pnt,u,w,Y,m,o,col);
          s.squad(u,v[j],v[l],w,m,norm[j],norm[l],o,col);
       }else s.stri(pnt,v[j],v[l],Y,norm[j],norm[l],col);
       s.stri(base,v[j],v[l],-Y,norm[j],norm[l],col);
     }
   }
 }
 V sky(V)const{return rgb(0x678891);}
 V surface(Pixel a,const Raster&)const{
   V p=a.p;
   float x=p.x,z=p.z;
   float cloud=noise(x*.341f-.88f*t,z*.233f-1.23f*t)+.54f*noise(.832f*x-2.51f*t,.917f*z-1.98f*t);
   float sunlit=ease(-.969f,-.101f,cloud);
   float sh=a.l*(.382f+.648f*sunlit);
   float light=sh*sat(a.nd);
   float soil=noise(41.893f*x,49.671f*z)+.556f*noise(86.7f*x,111.32f*z);
   if(a.ink.mat==CROWN){
      float detail=.276f*soil+.154f*noise(23.81f*x,20.2f*z);
      V c=a.ink.color*(1+detail);
      V lit=V(.379f,.56f,.679f)*(.772f+.317f*a.n.y)+V(1.16f,.993f,.574f)*(light+.093f*sh);
      V bloom=V(.287f,.274f,.141f)*ease(.42f,.92f,soil)*light;
      return (lit*c+bloom)*(1-.475f*a.ao);
   }
   auto q=sample(p);
   float rough=.064f*soil+.089f*noise(6.8f*x,7.9f*z);
   if(a.ink.mat==MUD){
       float band=q.ridge+.33f*rough;
       float sands=sat(q.bar*.86f+.097f+band*.219f)+rough;
       V loam=mix(rgb(0x214230),rgb(0xc39455),sat(sands));
       loam=mix(loam,rgb(0xffd997),sat(band*.773f+.139f*soil));
       float seep=ease(.142f,.012f,q.d);
       loam=mix(loam,rgb(0xa46844),sat(seep));
       return loam*(V(.529f,.594f,.676f)+V(1.043f,.796f,.498f)*light)*(1-.416f*a.ao);
   }
   float s=q.station-10.75f*t,v=q.across;
   float bend=fractal(3.17f*x+.73f*t,3.12f*z,3);
   float whirl=fractal(x*11.53f-1.19f*t,z*10.88f,3);
   float silt=noise(1.16f*s,13.56f*v+.93f*bend)+.743f*noise(3.582f*s,v*41+2.29f*bend+.74f*whirl);
   float crossing=gauss((x+.015f)/1.71f)*gauss((z-.803f)/.996f)*ease(.438f,.811f,t);
   silt=mix(silt,noise(1.32f*x-5.36f*t,11.142f*z+1.94f*bend)+.67f*whirl,crossing);
   float riffle=noise(x*31.46f+t*2,z*58-t*3.14f);
   float shade=.683f+.396f*sh;
   float lip=ease(-.146f,.024f,q.d);
   V stream=mix(rgb(0x50a2a5),rgb(0xf6f1d9),sat(.489f+.244f*silt+.126f*bend+.079f*whirl+.294f*lip+.16f*rough));
   V backwater=mix(rgb(0x052638),rgb(0x35817d),sat(.226f+.181f*bend+.45f*lip+.143f*riffle));
   V col=mix(stream,backwater,q.pool);
   float glitter=gauss((x+.43f*z-1.37f+2.66f*t)/1.14f)*ease(.48f,.95f,riffle);
   return col*(shade+.027f*soil)+V(.873f,.717f,.56f)*glitter*sh;
 }
 Frame print(int w,int h){
   evolve();forest();
   Negative film(w,h,2);film.expose(s,cam,sun,*this,.127f);
   film.focus(cam.focus,5.12f,.096f);
   return film.print(.147f,.168f,.006f,.776f,.016f);
 }
};
Frame shoot(int w,int h,float t,int){static Archive history;Plain delta(history,t);return delta.print(w,h);}
}
