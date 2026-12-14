// Cape Lantern. A breaking wave is sampled from the air side of the barrel.
struct Barrel: Study{
 enum {REEF,TOWER,WINDOW,CREST,TROUGH};
 const V sun=unit(V(.294,.195,1));
 Frame world;
 float mapScale;
 Barrel(int w,int h):Study(w,h),world(w*2,h*2),mapScale(w*.734f){cape();}
 V clouds(V d)const{
  float a=d.y>0?d.y:-d.y*.44f;
  float cloud=ss(-.19,.76,fbm(3.7f*d.x,14*d.y+.17f*noise(7*d.x,2*d.z),5)+.22f*noise(d.x*13,d.y*54));
  V c=mix(V(2.03,1.32,.641),V(.043,.293,.697),ss(.007,.39,a));
  float k=up(dot(unit(d),sun));
  c=mix(c,V(1.88,1.757,1.43),cloud*.494f);
  c+=V(.441,.292,.15)*(.082f/(1.0022f-k)+84.f*ss(.99946,.99974,k));
  return c;
 }
 void cape(){
  int w=world.w,h=world.h;
  Mesh m;
  for(int k=0;k<2;k++){
   auto hill=[&](float x,float z){
    float d=fbm(x*7,z*11,4);
    float q=ss(-.52,-.27,x)*ss(.138,.026,x+d*.015f);
    float a=.142f*q+.034f*ss(-.38,-.12,x)*q;
    a+=.043f*q*noise(x*19,z*12)-.24f*sq(z*6);
    a+=.016f*fbm(x*46,z*43,5);
    if(k)a=.046f+.06f*fbm(3*x,z*2,4)+.067f*ss(.21,.5,x)-4.7f*sq(z);
    return a;
   };
   m.grid(REEF,731,82,[&](float u,float v){
    float x=1.92f*u-1,z=(v-.5f)*.43f,d=1.04f+k*.542f;
    float h=hill(x,z);
    return Vertex{V(x,h,z+d),V(.137,.106,.097)*(k?1.77f:1.f),V(x,h,z)};
   });
  }
  RNG rng{12};
  for(int i=0;i<130;i++){
   float x=rng.span(-.41,.089);
   float y=.083f*ss(.082,-.096,x)+rng.span(.002,.037f);
   V p(x,.009,rng.span(.881,.988));float r=rng.span(.009,.037);
   m.grid(REEF,8,8,[&](float u,float v){
    float w=r*(1.035f-.384f*v);
    V q=p+V(cos(TAU*u)*w-.025f*sq(v),y*1.38f*v-.039f,sin(TAU*u)*w);
    q.y+=.006f*noise(111*q.x,512*q.z);
    return Vertex{q,V(.088,.066,.050),q};
   },true);
  }
  V base(-.078,.159,.894);
  auto post=[&](float a,float b,float r,float r2,V c){
   m.tube(TOWER,2,26,[&](float u){return base+Y*mix(a,b,u);},c,r,r2,Z);
  };
  V white(1.33,1.32,1.121),red(1.17,.058,.015);
  post(-.023,.031,.021f,.0175f,white);post(.031,.061,.0175f,.0151f,red);
  post(.061,.101,.0151f,.0124f,white);post(.101,.107,.019f,.019f,V(.022));
  post(.107,.128,.012f,.012f,V(1.63,.78,.192));post(.128,.144,.019f,.0002f,red);
  post(.144,.157,.0017f,.0007f,V(.023));
  for(int i=0;i<12;i++){
   V p=base+.014f*V(cos(i*TAU/12),0,sin(i*TAU/12));
   m.strut(TOWER,p+Y*.102f,p+Y*.129f,.0014f,.0014f,V(.014));
  }
  for(int i=0;i<4;i++){
   m.oval(TOWER,base+V(.003f,.013f+.023f*i,-.017f+.00117f*i),{.003,.006,.0017},V(.034),{},8);
  }
  for(auto& q:m.v){
   if(q.p.z<1.31f){
    q.p.x=q.p.x*.85f-.044f;
    if(q.p.y>0)q.p.y*=.63f;
    if(q.p.x>-.105f&&q.p.y>0)q.p.y*=.148f+.852f*ss(.06f,-.105f,q.p.x);
   }
  }
  Lens lens(0,Z,w,h,mapScale);lens.cy=.68f*h;
  Buffer z(w,h);z.paint(m,lens);
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   V d=lens.ray(i,j);auto s=z.at(i,j);
   V c=clouds(unit(d));
   if(s.k>=0){
    auto b=z.get(m,s);int mat=m.t[s.k].mat;
    V n=b.n;if(dot(n,d)>0)n=-n;
    float sunward=up(dot(sun,n));
    float fill=up(dot(n,unit(V(.71,.84,-.39))));
    if(mat==REEF){
     c=b.c*(.138f+fill*.451f+sunward*1.37f)*(.91f+.381f*fbm(b.p.x*181,b.p.y*123,4));
     c+=V(.03,.041,.055)*ss(.03,0,d.y);
     if(b.p.z>1.24f)c=mix(c,V(.761,.479,.297),.61f);
     c=mix(c,V(1.06,1.249,1.168),ss(.0053f,.001f,d.y+.005f*noise(129*d.x,5)));
    }else c=b.c*(.28f+fill*1.46f+sunward);
   }
   if(d.y<.0014f){
    float s=fbm(59*d.x+17*d.y,631*d.y+.71f*noise(31*d.x,125*d.y),3);
    c=mix(V(.005,.049,.093),V(.133,.453,.485),ss(-.96,.84,s));
    c+=V(.79,.65,.21)*bell(d.x-.239,.16)*ss(.12,1,s);
   }
   world(i,j)=c;
  }
 }
 V view(V d)const{
  float iz=1/max(.238f,d.z);
  float x=.5f*world.w+mapScale*d.x*iz,y=.68f*world.h-mapScale*d.y*iz;
  if(x>=0&&x<world.w-1&&y>=0&&y<world.h-1&&d.z>.235f)return world.sample(x,y);
  return d.y<0?V(.018,.128,.177):mix(V(1.82,1.442,.913),V(.113,.476,.916),ss(0,.55,d.y));
 }
 struct Surf{
  V eye,target;
  float t;
  Surf(float t):t(t){
   eye={.05f-.082f*sin(4*t),.587f+.077f*sin(6.49f*t+.11f),-.835f+2.61f*t};
   target=eye+V(.068f+.069f*sin(3.75f*t),.107f+.039f*sin(t*5),1);
  }
  float impact(float z)const{return .99f-.1194f*z+.018f*noise(z*1.87f,147);}
  float falling(float z)const{return ss(-.689f,.02f,t-impact(z));}
  float angle(float z)const{return 2.296f+3.76f*falling(z)+.069f*noise(z*3.02f,9*t)+.019f*fbm(z*14,8*t,3);}
  V ring(float a,float z)const{
   float e=falling(z);
   float pull=ss(3.41f,5.8f,a);
   float r=1.372f+.103f*sin(z*2.146f-t*3)+.07f*noise(2*z,2*a-5*t);
   r*=1-.226f*pull;
   float h=1.392f+.083f*noise(z*3,a*.64f+t*2);
   V c(-.076f+.133f*sin(z*1.21f+.2f)-.34f*(1-e),0,z);
   float W=.037f*fbm(a*2-3*t,z*4.2f+t,4);
   float v=up(a);
   float x=-r*sin(v)+.094f*sin(v*.501f)+.285f*pull+.251f*(1-e)*sq(1-cos(v));
   float y=h*(1-cos(v))-.113f*sin(v)*sq(sin(v));
   if(a<0){x=-1.43f*a;y=.062f*sq(sin(a*1.73f));}
   float l=ss(2.61f,5.24f,z);
   if(a>0){
    y*=1-.272f*l;
    x-=l*.579f*ss(1.51f,4.17f,a);
   }
   x+=W*(-sin(v));
   y+=W*(-cos(v));
   if(v>4.45f)y-=.16f*ss(5.51,6.1,v);
   return c+V(x,y,0);
  }
 };
 void wall(Mesh& m,Surf s){
  // Lay down the trough and climb up to the overhanging face. Beyond
  // the impact line, the angle continues below the trough.
  int nz=233,na=235;
  m.grid(CREST,na,nz,[&](float u,float v){
   float z=mix(s.eye.z+.058f,5.447f,v);
   float top=s.angle(z),a=mix(-2.77f,top,u);
   V p=s.ring(a,z);
   float dist=top-a;
   return Vertex{p,V(top,s.impact(z),dist),V(a,z,dist)};
  });
  m.grid(CREST,21,nz,[&](float u,float v){
   float z=mix(s.eye.z+.058f,5.447f,v),a=s.angle(z);
   V p=s.ring(a,z),n=unit(s.ring(a+.011f,z)-s.ring(a-.011f,z));
   float radius=.021f+.007f*fbm(z*6.321f,s.t*2.3f,3);
   V outward(-n.y,n.x,0);
   p+=n*radius*sin(PI*u)+outward*radius*(1-cos(PI*u));
   return Vertex{p,V(a,s.impact(z),-u),V(a,z,-u)};
  });
 }
 V glass(Vertex b,V i,Surf s){
  V n=b.n;if(dot(i,n)>0)n=-n;
  float a=b.uv.x,z=b.p.z,t=s.t;
  float lip=ss(.34f,-.021f,b.uv.z),base=ss(.79f,-.24f,a);
  V tangent=unit(cross(Z,n));V side=unit(cross(n,tangent));
  // Pull threads of foam and scallop the two faces at different scales.
  float coord=a-t*2.21f+.174f*noise(a*3-t*6,z*2+t);
  float rough=fbm(z*9.7f-t*2.71f,coord*3.91f,4);
  float veins=fbm(z*26+rough,coord*5.91f-t,4);
  float purl=noise(z*51+1.16f*veins,coord*14.8f);
  float chop=fbm(a*16.5f-5.1f*t,z*24.72f,3);
  n=unit(n+tangent*(.047f*rough+.024f*chop+.012f*purl)+side*(.068f*veins+.023f*purl));
  if(dot(n,i)>0)n=-n;
  V r=reflect(i,n);
  float ca=up(-dot(n,i));
  float fres=.019f+.778f*p4(1-ca);
  V inner=refract(i,n,.7502f);
  float th=.232f+.912f*ss(3.59f,.62f,a)+.61f*base+.095f*rough+.401f*ss(4.12f,5.72f,a);
  th+=.167f*ss(.29f,.839f,s.t)*ss(2.18f,1.02f,z-s.eye.z);
  float len=th/max(.217f,-dot(inner,n));
  // Advance the entry ray to the outside of the water sheet.
  V q=b.p+inner*len;
  float over=ss(1.76f,3.14f,a)*ss(5.76f,4.31f,a);
  float bank=ss(-.03f,1.06f,a)*ss(2.53f,1.67f,a);
  float back=fbm(q.z*3.1f+2*t,q.x*1.47f+q.y*1.59f,3);
  V outer=unit(n+tangent*(.24f*bank+.18f*sin(a*2+z*1.43f)+.184f*back)+side*(.134f*back-.112f*rough)+Z*(.187f*over+.061f*bank));
  if(dot(outer,inner)>0)outer=-outer;
  V emerge=refract(inner,outer,1.333f);
  float transmit=ss(.577f,.745f,-dot(outer,inner));
  if(control){emerge=i;transmit=1;}
  V trans=view(emerge);
  V reflected=view(r);
  float cloud=ss(.782f,1.28f,chop+rough*.37f+.49f*purl);
  float glint=p32(up(dot(sun,r)))*ss(.381f,.758f,rough+purl*.33f+.36f);
  V path=vecexp(-V(6.08,1.285,1.10)*len);
  V water=mix(V(.001,.032,.071),V(.003,.247,.265),ss(.16f,3.12f,a+.22f*rough));
  water*=.76f+.38f*ss(-.7,.54,back)+.14f*veins;
  float ray=ss(-.91,.85,rough+veins*.3f);
  V body=water*(.68f+.61f*ray+.32f*over)+V(.019,.134,.152)*ss(.49,.96,veins)*over;
  V tint=(trans*path+body*(V(1)-path))*.941f;
  tint=mix(body*.756f,tint,transmit);
  V col=mix(tint,reflected*V(.63,.777,.778),fres);
  col+=V(1.87,1.874,1.436)*glint;
  float hit=t-b.c.y;
  float where=abs(b.p.x-.694f)+.164f*rough;
  float edge=ss(1.1f,.01f,where)*ss(.7f,0,b.p.y);
  float seam=ss(-.097,.047,hit)*edge;
  float froth=fbm(43*a+chop,41*z-7*t+.44f*veins,3);
  float lace=ss(.158,.004,abs(froth))*(.64f+.36f*abs(chop));
  float foam=cloud*ss(.39,.137,b.uv.z)*.78f+.648f*lip*ss(-.71,.63,chop)+.72f*seam;
  foam+=lace*ss(.97,.19,b.uv.z)*.526f+.49f*ss(-.57,.17,froth)*lip;
  foam+=.71f*lace*seam;
  foam+=ss(.64,1.17,veins+purl*.183f+rough*.271f)*(.461f*ss(.0,.31,hit)+base*.295f+.47f*lip);
  foam+=.15f*ss(.01f,-.3f,b.uv.z)+.51f*seam*ss(-.99f,.88f,purl+chop);
  V white=V(1.05,1.61,1.48)*(.397f+.326f*up(dot(n,sun))+.26f*chop+.43f*base+.198f*purl+.21f*froth);
  return mix(col,white,sat(foam));
 }
 void spray(Frame& film,Surf s,const Lens& l,const Buffer& z){
  RNG rng{2831};
  for(int i=0;i<77457;i++){
   rng.state=hash32(i+831);
   float w=rng.span(-.94,5.44);
   float t0=s.impact(w)+rng.span(-.038,.42);
   float t=(s.t-t0)*3.66f;
   if(t<0||t>1.24f)continue;
   V foot=s.ring(5.98f,w);foot.y=.02f;
   float initial=rng.r();
   foot.x+=rng.s()*.144f;
   V v(rng.span(-2.4,.91),rng.span(.22,1.72)+1.35f*p4(initial),rng.span(-1.03,.39));
   V p=foot+v*t-Y*(3.51f*t*t);
   if(p.y<0)continue;
   V q=l(p);
   if(q.z<=0||q.z>3.49f||q.x<0||q.y<0||q.x>=z.w||q.y>=z.h)continue;
   if(z.at(q.x,q.y).z>q.z)continue;
   float r=q.z*l.f*rng.span(.00082f,.0091f)*.5f;
   float a=rng.span(.24,.92);V c=mix(V(.31,.76,.73),V(3.54,3.46,2.83),sq(rng.r()));
   if(i%5==1)spot(film,q.x*.5f,q.y*.5f,5.17f*r,V(.628,1.173,1.082),.261f*a);
   spot(film,q.x*.5f,q.y*.5f,r,c,.77f*a);
   spot(film,q.x*.5f+.23f*r,q.y*.5f-.32f*r,r*.486f,V(1.53,1.689,1.43),a,true);
  }
 }
 void lipMist(Frame &film,Surf s,const Lens& l,const Buffer& z){
  for(int i=0;i<9584;i++){
   RNG rng{hash32(i+7838)};
   float w=rng.span(-1.35,5.44);
   float u=frac(s.t*3.93f+rng.r());
   float strike=s.impact(w);
   if(s.t>strike+.056f)continue;
   V wall=s.ring(s.angle(w),w);
   V along=unit(wall-s.ring(s.angle(w)-.02f,w));
   V p=wall+along*(.126f*u*rng.s())+rng.v()*(.111f*u*u)-Y*(.127f*sq(u));
   V q=l(p);
   if(q.z<=0||q.z>2.97f||q.x<0||q.y<0||q.x>=z.w||q.y>=z.h)continue;
   if(z.at(q.x,q.y).z>q.z)continue;
   float r=min(7.f,q.z*l.f*rng.span(.00085f,.0071f)*.5f);
   float a=ss(.0,.09,u)*ss(.94,.48,u)*ss(.056f,-.021f,s.t-strike);
   spot(film,q.x*.5f,q.y*.5f,r,V(1.98,2.29,2.13),a*.74f);
  }
 }
 void draw(int frame)override{
  Surf s(frame/143.f);int w=W*2,h=H*2;
  Lens l(s.eye,s.target,w,h,w*.576f);
  l.a=l.a*rz(-.031f-.035f*sin(s.t*5));
  Mesh m;wall(m,s);
  Buffer z(w,h);z.paint(m,l);
  Frame film(W,H);
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   V c;
   for(int k=0;k<2;k++){
    int x=i*2+k,y=j*2+k;auto a=z.at(x,y);V d=unit(l.ray(x,y));
    if(a.k<0)c+=view(d);
    else{
     auto b=z.get(m,a);
     c+=glass(b,d,s);
    }
   }
   film(i,j)=c*.5f;
  }
  spray(film,s,l,z);lipMist(film,s,l,z);
  print(film,.117,.737,.912,.013,21);
 }
};
