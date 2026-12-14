// Periodic warp and weft bound to a recoiling throat.
// UVs record the material station down each woven cord, prior to the stroke.
struct FilmB final: Stage{
 using Stage::Stage;
 enum { WARP=100,FRAME,GROMMET,STRING,TAPE,TIE,CORK,VANE,SHAFT,PANEL,COURT,TRIBUNE };
 V black=rgb(0x110e25),pink=rgb(0xff165d),bone=rgb(0xfff5e5),teal=rgb(0x10737d),yellow=rgb(0xffdf24);
 M sweep,att;
 V origin,head,pivot,hit;
 float down,press,flip,travel,wind,tension;
 constexpr static float step=.123f,rx0=1.351f,ry0=1.59f;
 float fdepth(float a,float b)const{
   float r=sqrtf(sq((a-hit.x)/rx0)+sq((b-hit.y)/ry0));
   float R=sqrtf(sq(a/rx0)+sq(b/ry0));
   float f=pos(1-(sqrtf(.004f+r*r)-.06324f)/1.018f);
   float vib=.052f*sinf(112*(t-.583f)-12*r)*gauss(t,.656f,.087f)*s(.59f,.622f,t);
   float depth=(-down*(f*f*.671f+.329f*f)+vib)*s(1.02f,.883f,R);
   float d2=sq(a-hit.x)+sq(b-hit.y);
   if(down>0&&d2<.0234f)depth=min(depth,-down+(.153f-sqrtf(.023409f-d2))*(1-.127f*press));
   return depth;
 }
 V point(float x,float y,float offset=0)const{
   float z=fdepth(x,y);
   V n=norm(V{fdepth(x-.002f,y)-fdepth(x+.002f,y),fdepth(x,y-.002f)-fdepth(x,y+.002f),.004f});
   return origin+sweep*(V{x,y,z}+n*offset);
 }
 void cords(){
   for(int axis=0;axis<2;axis++)for(int k=-12;k<=12;k++){
     float off=k*step,R=axis?rx0:ry0;
     if(abs(off)>.987f*R)continue;
     float half=(axis?ry0:rx0)*sqrtf(1-sq(off/R));
     // Passive rest length, including the crimp of the weave.
     int n=max(24,int(half*2/step*7+.5f));
     vector<V>line(n+1);vector<float>arc(n+1);
     V prev{};
     for(int i=0;i<=n;i++){
       float r=mix(-half,half,i/float(n));
       float wave=(axis?-1:1)*((k&1)?-1:1)*.0127f*cosf(r*pi/step);
       V q={axis?off:r,axis?r:off,wave};
       if(i)arc[i]=arc[i-1]+len(q-prev);
       prev=q;
       line[i]=point(q.x,q.y,wave);
     }
     grid(WARP,7,n,[&](float u,float v){
       int i=roundf(v*n);
       V tangent=norm(line[min(n,i+1)]-line[max(0,i-1)]);
       M frame=orient(tangent,sweep.z);
       float L=(arc[i]/arc[n]-.5f)*2*half;
       V uv={axis?off:L,axis?L:off,float(k+axis*39)};
       V q=frame*V{cosf(tau*u),sinf(tau*u),0};
       return Vertex{line[i]+q*.01272f,black,uv,q};
     },true);
     for(int i:{0,n}){
       V q=line[i],n=norm(q-origin);
       disc(GROMMET,q-n*.031f,n,.034f,.022f,black,.006f,10);
       disc(METAL,q-n*.049f,n,.024f,.004f,abs(k)%3?teal:pink,.002f,10);
     }
   }
 }
 void racket(){
   auto rim=[&](float a,float b,float z){
     return origin+sweep*V{(rx0+b)*cosf(a),(ry0+b)*sinf(a),z};
   };
   grid(FRAME,174,22,[&](float u,float v){
     float a=tau*u;
     float d=.049f+.069f*spow(cosf(tau*v),.65f);
     float z=.089f*spow(sinf(tau*v),.69f);
     return Vertex{rim(a,d,z),black,{a,d,z}};
   },true,true);
   for(int j:{1,-1}){
     for(int k:{1,2})tube(TAPE,179,7,[&](float u){return rim(u*tau,k==1?.022f:.076f,j*.086f);},k==1?pink:bone,k==1?.008f:.004f);
     for(int k=0;k<21;k++){
       float a=tau*(.007f+.02313f*k);
       for(float dir:{-1,1})tube(STRING,6,6,[&](float v){
         return rim(a+(dir<0?pi:0)+.01f*v,.017f+.072f*v,j*.093f);
       },k%6==0?yellow:teal,.009f,.006f);
     }
   }
   V p=rim(1.5f*pi,.043f,0);
   bar(FRAME,p,p-sweep.y*2.831f,.063f,black,22,.038f);
   for(int i=0;i<7;i++)disc(TAPE,p-sweep.y*(.131f+i*.041f),sweep.y,.074f,.009f,i==0?yellow:pink);
   cords();
 }
 // Asymmetrical vane cross sections with concave inner edges, notched tips
 // and a successive lag proportional to distance from the cork.
 V plume(int k,float u,float v)const{
    float flex=.117f*press+.087f*sinf(16*t+2*v)*gauss(t,.722f,.131f);
    float angle=k*tau/16+.121f*v+.061f*sq(v);
    float radius=.104f+.264f*v+.021f*v*v+flex*sq(v);
    float grow=s(.248f,.463f,v);
    float trim=s(.843f,1.067f,v);
    float width=(.007f+.083f*grow)*(1-.64f*trim)*(1+u*.181f);
    float split=0;
    for(int j=0;j<3;j++)split=max(split,gauss(v,.54f+.139f*j+.051f*rnd(k*67+j),.0083f)*.39f);
    float h=u*width*(1-split*pow4(u));
    float a=angle+h/max(radius,.04f);
    float z=.136f+.847f*v-.049f*pow4(u)*s(.824f,1,v)-.093f*press*sq(v);
    float r=radius+.028f*u*grow-.013f*sq(u)*grow;
    V q={r*cosf(a),r*sinf(a),z};
    float lag=-.464f*sq(v)*gauss(t,.721f,.082f);
    return head+att*ry(lag)*rz(wind)*q;
 }
 void shuttle(){
   grid(CORK,59,32,[&](float u,float v){
    float a=v*pi*.5f;
    float radius=.153f*max(.001f,sinf(a))*(1+.032f*press);
    float z=-.153f*cosf(a)*(1-.127f*press);
    V q={radius*cosf(tau*u),radius*sinf(tau*u),z};
    return Vertex{head+att*rz(wind)*q,bone,q};
   },true);
   disc(CORK,head+att.z*.069f,att.z,.1533f,.071f,bone,.006f);
   disc(TAPE,head+att.z*.096f,att.z,.155f,.037f,rgb(0xf6373b),.006f);
   disc(TAPE,head+att.z*.152f,att.z,.146f,.016f,black,.007f);
   for(float z:{.065f,.133f})ring(TIE,head+att.z*z,att,.156f,.005f,yellow);
   for(int k=0;k<16;k++){
      V c=mix(rgb(0xf6ebcd),rgb(0xf9fafa),rnd(877+k));
      grid(VANE,8,74,[&](float u,float v){
       float q=u*2-1,vv=.239f+v*.761f;
       return Vertex{plume(k,q,vv),c,{q,vv,float(k)}};
      });
      tube(SHAFT,38,7,[&](float v){return plume(k,0,v*.994f);},bone,.01f,.0022f);
      for(float g:{.212f,.319f}){
       tube(TIE,7,7,[&](float u){
        V a=plume(k,0,g),b=plume(k+1,0,g);
        return mix(a,b,u)+att.z*(.004f*sinf(2*pi*u));
       },g<.3f?yellow:bone,.006f);
       ell(TIE,plume(k,0,g),{.012f,.013f,.017f},g<.3f?yellow:bone,att,9);
      }
   }
 }
 void gym(){
  V floor=rgb(0x0b5b6b);
  block(COURT,{0,-3.68f,0},{11.f,.083f,14.f},floor);
  for(float k:{-3,0,3})block(PANEL,{k,-3.588f,0},{.046f,.011f,12.f},bone);
  for(int i=0;i<45;i++){
    float a=-pi+tau*i/45.f;V dir=ry(a)*Z;
    M m=ry(a);
    V p=dir*8.5f;

    block(PANEL,p,{.616f,6.4f,.101f},i%4==0?rgb(0x11677e):rgb(0x09677e),.024f,m);
    for(int j=0;j<4;j++){
      V q=p + Y*(2.142f+.386f*j+.58f*sinf(a*2)) - dir*.168f;
      block(TRIBUNE,q,{.564f,.161f,.131f},black,.028f,m);
      if((i+j)%3)block(BRIGHT,q-dir*.145f,{.411f,.037f,.021f},j%2?V{251,193,67}:V{196,246,203},.012f,m);
    }
    for(int j=0;j<2;j++)block(PANEL,p-dir*.116f-Y*(2.88f+.186f*j),{.603f,.051f,.021f},j?pink:yellow,.01f,m);
  }
 }
 void setup()override{
   press=s(.291f,.437f,t)*s(.613f,.487f,t);
   float recoil=s(.488f,.68f,t);
   down=.578f*press-.077f*gauss(t,.621f,.026f);
   flip=s(.604f,.821f,t);
   travel=pos(t-.595f);
   tension=s(.115f,.526f,t);
   wind=5.124f*t-8.94f*travel;
   sweep=rz(.519f-.804f*s(.084f,.801f,t))*rx(-.179f+.239f*recoil)*ry(-.117f+.246f*press);
   origin={-.158f+.462f*recoil,.187f-.321f*press,.562f*recoil};
   hit={.017f,-.014f,0};
   float d=1.621f*pos(.291f-t)/.291f+7.268f*travel;
   V normal=sweep.z;
   pivot=point(hit.x,hit.y);
   head=pivot+normal*(d+.168f-.019f*press)+sweep*V{d*.12f,-d*.068f,0}+X*(1.319f*travel);
   float theta=.26f-.144f*press+pi*flip+.176f*gauss(t,.82f,.068f)-.114f*gauss(t,.944f,.053f);
   att=sweep*ry(theta)*rx(.078f+.061f*sinf(12*t));
   float close=pulse(.108f,.444f,.621f,.816f,t);
   float yaw=.477f+.522f*s(.075f,.533f,t)+.027f*s(.641f,.98f,t);
   V aim=mix(origin,head,.463f+.551f*s(.516f,.894f,t));
   aim+=Z*(.082f+.143f*close-.108f*flip);
   aim=aim-X*(.918f*sq(s(.831f,1.053f,t)));
   V eye=aim+ry(-yaw)*V{0,.642f-.874f*close+1.269f*s(.796f,1.051f,t),5.37f};
   float span=4.473f-1.852f*close-1.184f*s(.56f,.821f,t)+.633f*sq(s(.835f,1.063f,t));
   view(eye,aim,span,pivot+Z*.12f+(head-pivot)*s(.531f,.699f,t),26.6f,.119f-.32f*s(.219f,.742f,t)+.467f*s(.712f,1.104f,t));
   sun(V{-.61f,1,.443f},mix(origin,head,s(.544f,.836f,t)),4.414f);
   key={1.04f,.84f,.621f};edge={.864f,1.15f,1.257f};
   sky=rgb(0xc3f4ea);ground=rgb(0x30678b);fogColour=rgb(0x226477);
   grain=1.97f;ambient=.269f;fill=.186f;vignette=.406f;keep=.748f;softness=.036f;bloom=.042f;
   gym();racket();shuttle();
 }
 V background(float x,float y)override{return mix(rgb(0x138c8b),rgb(0x063955),s(0,rh,y));}
 V material(int m,V p,V n,V e,V c,V uv,int x,int y,float z)override{
   if(dot(n,e)<0)n=-n;
   float rim=pow4(1-sat(dot(n,e)));
   if(m==WARP){
     float r=sqrtf(sq(uv.x)+sq(uv.y));
     float a=atan2f(uv.y,uv.x);
     float band=s(.186f,.168f,r)+pulse(.336f,.352f,.506f,.523f,r)+pulse(.724f,.74f,.909f,.932f,r)+pulse(1.093f,1.112f,1.153f,1.168f,r);
     float sector=s(.044f,.06f,cyc(a*4/tau+.074f));
     float mask=band*mix(1.f,sector,s(.942f,1.068f,r));
     if(control)mask=int(roundf(uv.z)+71)%4==0;
     float fiber=sinf((uv.x+uv.y)*379+dot(n,X)*11);
     float k=sat(dot(n,lamp)*.531f+.61f);
     float l=shade(p,n);
     V paint=mix(rgb(0x130b21),V{349,21,116},mask);
     return paint*((.658f+.341f*k+.042f*fiber)*(.67f+.33f*l)*(.673f+.327f*ao(x,y,n,z)))+V{44,41,59}*(rim*.614f+pow16(sat(dot(n,norm(lamp+e))))*.74f);
   }
   if(m==VANE){
     float u=uv.x,v=uv.y,a=uv.z;
     float comb=cosf(293*v-6.7f*abs(u)+a);
     float ribs=pow4(.5f+.5f*comb);
     float spine=s(.109f,.027f,abs(u));
     float split=cyc(v*17-.36f*abs(u)+a*.411f);
     float gleam=s(.029f,.008f,split)*s(.612f,.849f,abs(u));
     c=c*(1-.067f*ribs-.19f*gleam+.049f*spine);
     n=norm(n+att.x*(.057f*comb)+att.z*(.059f*spine));
     float warm=sat(dot(lamp,n)*.713f+.327f),l=shade(p,n);
     return c*(V{.501f,.579f,.61f}+key*((.178f+.262f*warm)*l)+edge*(.268f*rim))+V{19,14,7}*(ribs*.524f);
   }
   if(m==CORK){
     float q=noise(uv*194),g=noise(uv*71);c=c*(.914f+.099f*q+.096f*g);
     n=norm(n+V{.121f*q,.095f*g,.129f*q});
   }
   if(m==FRAME)c=c*(1+.181f*cosf(uv.x*253+uv.z*198)*sinf(uv.x*181-uv.z*174));
   if(m==PANEL||m==TRIBUNE||m==COURT){
     float glow=pos(.543f+.433f*sinf(p.y*1.3f+p.x*.733f-p.z*.618f))+.126f*noise(p*1.296f);
     return c*(.571f+.454f*glow)+V{6,16,41}*(.34f+.788f*glow);
   }
   if(m==SHAFT||m==TIE)c=c*(1+.097f*noise(uv*166));
   return Stage::material(m==BRIGHT?BRIGHT:(m==METAL?METAL:m==FRAME||m==TAPE?GLAZE:MATTE),p,n,e,c,uv,x,y,z);
 }
};
