#pragma once
namespace jump {
using namespace liquid;
enum {WATER=20,WALL,COPPER,CATCH,STREAM,CURTAIN,BUBBLE,SPRAY};
const V teal=rgb(0x15575f),iron=rgb(0x2b383e),bronze=rgb(0xcd7540);
struct Flow{
 Stage&A;
 static constexpr float W=3.33f,D=2.239f,lip=.303f;
 float f,t,live,tilt,angle,bias=0;
 M Q;
 Flow(Stage& a):A(a),f(a.frame),t(f/143),live(s(11,19,f)),tilt(s(70,112,f)),angle(.144f*tilt+.02f*pulse(88,104,107,121,f)),Q(rx(angle)*rz(-angle*.23f)){}
 V point(float x,float y,float z)const{return Q*V{x,y,z};}
 struct State{float h,front,foam,r,alpha,impact;};
 State flux(float x,float z,float frame,bool uniform=false)const{
    float activation=s(11,19,frame);
    float r=sqrtf(x*x+z*z),a=atan2f(z,x);
    float tip=s(70,112,frame);
    float drift=.144f*tip+.02f*pulse(88,104,107,121,frame);
    float anis=1+(.097f*tip)*sinf(a)-.051f*tip*cosf(2*a);
    float R=(.10f+2.097f*(1-expf(-max(0.f,frame-12)*.028f))+.16f*s(72,119,frame))*anis;
    R+=activation*(.026f*sinf(8*a+.084f*frame)+.018f*sinf(17*a-.21f*frame)+.008f*sinf(39*a+.31f*frame));
    R=min(R,D-.119f+1.4f*sq(cosf(a))+.031f*sinf(13*a+.13f*frame));
    float delta=r-R;
    float water=.092f+.084f*s(12,40,frame)+.069f*s(38,95,frame);
    float outside=max(.019f,water+drift*(z+.23f*x)-.111f*s(96,132,frame));
    float near=.028f+.0039f*sinf(r*28-.82f*frame+.55f*sinf(6*a))+.17f*bell(r*6.93f);
    float comb=bell(delta/.086f);
    float rise=uniform?s(-1.87f,1.81f,delta):s(-.067f,.056f,delta);
    float front=uniform?0.f:comb*(.51f+.32f*sin(23*a+.24f*frame)+.14f*sin(51*a-1.2f*frame));
    float foam=uniform?0.f:bell((delta-.095f)*6.7f)*(.41f+.18f*sin(38*a+.39f*frame));
    float surface=mix(outside,mix(near,outside,rise),activation)+front*activation*.084f;
    float wave=(.0058f*sinf(9*r-.46f*frame+.95f*sinf(7*a))+.0029f*cosf(8*x+10*z+.26f*frame)+.0031f*sinf(17*x-3.3f*z+9.12f*cosf(z*.78f+frame*.044f)))*rise;
    surface=mix(surface,outside,s(D-.08f,D,z));
    float impact=activation*bell((r-.225f)*12);
    surface+=wave+.023f*foam*activation*sinf(53*a+r*11-.23f*frame)+.039f*impact;
    return {surface,front*activation,foam*activation,r,a,impact};
 }

 // The control and principal share the exact integral of piecewise-linear height over the tray.
 float volumeScale=1;
 void basin(){
    A.block(COPPER,point(0,-.095f,0),{2*W+.137f,.194f,2*D+.143f},bronze,.045f,Q);
    for(int side:{-1,1}){
      A.block(METAL,point(side*(W+.067f),.214f,0),{.147f,.77f,D*2+.202f},iron,.049f,Q);
      A.block(METAL,point(side*(W+.054f),.597f,0),{.145f,.051f,D*2+.161f},bronze,.02f,Q);
      A.disc(STEEL,point(side*(W+.08f),-.07f,0),Q*X*side,.26f,.43f,iron,44);
      A.disc(GOLD,point(side*(W+.456f),-.07f,0),Q*X*side,.147f,.128f,bronze,44);
      A.block(METAL,{side*(W+.371f),-.97f,0},{.19f,1.86f,.35f},iron,.059f);
      A.block(METAL,point(side*2.583f,.211f,D+.042f),{1.579f,.772f,.129f},iron,.044f,Q);
      A.block(METAL,point(side*2.583f,.602f,D+.042f),{1.579f,.044f,.137f},bronze,.016f,Q);
      for(int j=0;j<3;j++){
         V base=point(side*(2.065f+.55f*j),.21f,D+.103f);
         A.disc(GOLD,base,Q*Z,.061f,.043f,bronze,18);
         A.disc(METAL,base+Q*Z*.04f,Q*Z,.039f,.018f,iron,6);
      }
    }
    A.block(METAL,point(0,.197f,-D-.041f),{W*2,.78f,.104f},iron,.052f,Q);
    A.block(GOLD,point(0,.6f,-D-.041f),{W*2,.063f,.118f},bronze,.028f,Q);
    A.block(METAL,point(0,.058f,D+.049f),{3.67f,.48f,.143f},iron,.046f,Q);
    A.block(GOLD,point(0,lip-.022f,D+.054f),{3.65f,.043f,.157f},bronze,.021f,Q);
    // Inlaid drainage circles under the sheet refract and split at the jump.
    for(float r:{.415f,.83f,1.245f,1.66f,2.075f})A.ring(METAL,point(0,.001f,0),Q*orient(Y),r,.009f,iron,160,5);
    A.grid(CATCH,144,114,[&](float u,float v){
       float x=42*u-21,z=42*v-21;
       float d=abs(z-2.89f);
       float rough=noise2(x*1.2f+.01f*f,z*1.7f);
       float h=.014f*rough+.061f*s(93,116,f)*s(3.14f,1.45f,abs(x))*bell(d*.82f)*sin(15*d-.5f*f+1.59f*rough);
       return Vertex{{x,-1.63f+h,z},teal,V{x,z,rough}};
    });
    // A bent copper pipe has its own machined outlet and narrow aperture.
    A.tube(METAL,52,36,[&](float u){return bez(V{0,2.096f,0},V{0,3.084f,0},V{0,3.078f,-.6f},V{0,3.078f,-5.4f},u);},bronze,.208f);
    A.disc(METAL,{0,1.987f,0},Y,.233f,.463f,iron,54,.041f);
    for(int j=0;j<4;j++)A.ring(GOLD,{0,2.044f+.071f*j,0},orient(Y),.231f,.017f,bronze,56);
    A.disc(GOLD,{0,1.934f,0},Y,.177f,.097f,bronze,50);
 }
 V plate(Hit h){
    auto [m,p,n,v,c,q,z,x,y]=h;
    if(m==COPPER){
      float brush=noise2(3.5f*q.x,116*q.z),scratches=noise2(26*q.x,27*q.z),patina=noise2(2.7f*q.x,2.7f*q.z);
      float shadow=A.shade(p,n);
      V col=mix(V{135,82,38},V{235,163,94},.5f+.31f*patina+.13f*scratches+.072f*brush);
      return col*(.51f+.42f*shadow+.021f*sinf(q.z*166)+.032f*brush);
    }
    if(m==CATCH){
      float ripple=noise2(p.x*5.8f,p.z*8.8f-.044f*f);
      V r=reflect(-v,norm(n+V{ripple*.052f,0,q.z*.061f}));
      float spill=s(96,109,f)*s(2.31f,1.62f,abs(q.x))*bell((p.z-3.3f)*3);
      return V{2,13,22}+V{13,46,57}*(.8f+.45f*ripple+.37f*q.z)+softbox(r)*.146f+
        V{137,218,230}*(spill*(.67f+.51f*ripple+.27f*noise2(q.x*27,q.y*31-.4f*f)));
    }
    V base=A.surface(h,.114f);
    return base*(.84f+.11f*noise(q*43));
 }
 void topSurface(){
    constexpr int nx=282,nz=184;
    vector<State> buffer;
    buffer.reserve((nx+1)*(nz+1));
    double sharp=0,soft=0;
    for(int j=0;j<=nz;j++)for(int i=0;i<=nx;i++){
       float x=W*(i*2.f/nx-1),z=D*(j*2.f/nz-1);
       auto primary=flux(x,z,f),val=control?flux(x,z,f,true):primary;
       buffer.push_back(val);
       int weight=(i>0&&j>0?1:0)+(i<nx&&j<nz?1:0)+(i<nx&&j>0?2:0)+(i>0&&j<nz?2:0);
       sharp+=primary.h*weight;soft+=val.h*weight;
    }
    volumeScale=float(sharp/soft);
    A.grid(WATER,nx,nz,[&](float u,float v){
      int i=roundf(nx*u),j=roundf(nz*v);auto sample=buffer[j*(nx+1)+i];
      float x=W*(u*2-1),z=D*(v*2-1),y=sample.h*volumeScale;
      return Vertex{point(x,y,z),V{sample.front,sample.foam,sample.impact},V{x,y,z}};
    });
    if(!control)for(int j=0;j<457;j++){
       float a=tau*(j+.27f*rnd(j))/457;
       float pos=frac(f/19.f+rnd(j*183));
       float r=.10f+2.097f*(1-expf(-max(0.f,f-12)*.028f))+.16f*s(72,119,f);
       r=r*(1+(.097f*tilt)*sinf(a)-.051f*tilt*cosf(2*a))+.037f+.17f*pos;
       float x=r*cosf(a),z=r*sinf(a);
       if(abs(x)>W-.02f||abs(z)>D-.02f)continue;
       auto val=flux(x,z,f);float size=live*(.007f+.024f*sq(rnd(79*j)))*s(0,.13f,pos)*s(1,.6f,pos);
       if(size>.003f)A.ell(BUBBLE,point(x,val.h,z),V{1.22f,.79f,.95f}*size,gray(val.foam),Q,7);
    }
 }
 void column(){
    float low=mix(1.72f,-.03f,s(-3,13,f));
    A.grid(STREAM,52,89,[&](float u,float v){
      float a=tau*u, y=mix(low,1.954f,v);
      float thread=.0081f*sinf(9*a-4*y+.17f*f)+.005f*cosf(6*a+3*y+.1f*f);
      float radius=.107f+.038f*v+thread+.003f*sinf(21*y+1.8f*f+5*a)+.142f*live*bell((y+.011f)*9);
      radius*=mix(s(0,.041f,v),1.f,live);
      return Vertex{{radius*cosf(a),y,radius*sinf(a)},gray(1),V{u,v,y}};
    },true);
    for(int j=0;j<86;j++){
      float u=frac(f*(.047f+.035f*rnd(j))+rnd(j*133)),a=tau*rnd(87*j);
      float r=.15f+u*(.27f+.42f*rnd(52*j)),h=.161f+u*(.98f+1.28f*rnd(71*j))-2.67f*u*u;
      float sz=(.008f+.031f*pow4(rnd(313*j)))*live;
      if(h>.024f&&sz>.001f)A.ell(SPRAY,{r*cosf(a),h,r*sinf(a)},V{1,1.42f,1}*sz,gray(1),rz(.13f),8);
    }
 }
 float crest(float x,float frame)const{
   State d=flux(x,D,frame,control);return max(0.f,d.h*volumeScale-lip);
 }
 void overflow(){
    if(f<63)return;
    // Ballistic paths start at a retarded lip sample. Separate strips end where head goes dry.
    constexpr int nx=201,nv=56;
    array<float,nx+1> span;
    for(int i=0;i<=nx;i++){
       float x=(i/float(nx)-.5f)*3.548f;
       float l=67,r=f;
       if(crest(x,f)>.002f){
         for(int k=0;k<11;k++){
           float mid=(l+r)*.5f;
           if(crest(x,mid)>.002f)r=mid;else l=mid;
         }
       }
       span[i]=min(16.2f,max(0.f,f-r));
    }
    auto sheet=[&](float u,float v){
       float x=(u-.5f)*3.548f;
       float time=v*span[int(roundf(u*nx))],frame=f-time;
       float thickness=crest(x,frame);
       float tilt=.144f*s(70,112,frame)+.02f*pulse(88,104,107,121,frame);
       V p=rx(tilt)*rz(-tilt*.23f)*V{x,lip+thickness,D};
       float h=sqrtf(max(.01f,thickness));
       float ripple=noise2(16*x,1.42f*time-1.23f*f);
       float corrugation=.029f*sin(19*x+.071f*frame+1.13f*sin(5*x))+.029f*sin(8*x+.07f*frame)+.014f*ripple;
       p.z+=(.042f+.093f*h)*time+v*corrugation+.045f*s(0,1,v)*sin(5*x+.13f*frame);
       p.x+=v*(.034f*sin(4*x+.037f*frame)+.008f*sin(13*x))+time*.002f;
       p.y-=.0094f*time*time+.094f*sq(v)*sin(6*x+.23f*frame)+.027f*ripple*v;
       return Vertex{p,V{thickness,v,0},V{x,time,corrugation}};
    };
    A.grid(CURTAIN,nx,nv,sheet);
    for(int edge:{-1,1}){
      int k=edge<0?0:nx;
      if(span[k]>.13f)A.loft(CURTAIN,44,11,[&](float v){
        auto sample=sheet(float(k)/nx,v);
        return Vertex{sample.p,sample.col,gray(.013f+.022f*sinf(pi*v))};
      });
    }
    for(int j=0;j<259;j++){
      float x=3.61f*bipolar(j*73)*.5f,head=crest(x,f-14);
      if(head<.015f)continue;
      float a=tau*rnd(j*17),u=frac(f*.092f+rnd(j*319)),spread=.058f+.354f*u;
      float r=.012f+.029f*sq(rnd(j*33));
      V p{x+spread*cosf(a),-1.62f+4*u*(1-u)*(.094f+.29f*rnd(j*37)),3.29f+.28f*bipolar(j*71)+spread*sinf(a)};
      A.ell(SPRAY,p,V{1,1.21f,1}*r,gray(1),{},7);
    }
 }
 V render(Hit h,Plate& env){
    auto [m,p,n,v,c,q,z,x,y]=h;
    V r=reflect(-v,n),rd=refract(-v,n,1.f/1.333f);
    float fresnel=schlick(abs(dot(n,v)),.0204f);
    float glint=pow16(sat(dot(r,norm(V{-.43f,.63f,-.557f}))));
    V sky=softbox(r)*V{.79f,.93f,1.04f}+V{6,26,37}+V{239,239,202}*glint;
    if(m==WATER){
      V down=Q.inv(rd);
      float dist=min(2.71f,q.y/max(.071f,-down.y));
      V floor=A.project(p+rd*dist);
      V plate=env.at(floor.x,floor.y);
      float halo=c.x*1.5f+c.y*.77f;
      float shift=noise2(q.x*29+f*.04f,q.z*31);
      float edge=s(.09f,.26f,q.y);
      V transmission=plate*density(V{4.67f,1.28f,.38f}*dist)+V{.7f,56,83}*edge;
      float spec=sat(.14f+.83f*fresnel+.055f*edge);
      V result=mix(transmission,sky,spec)+V{39,99,123}*(.34f*c.z+.42f*halo);
      result+=V{205,210,189}*(max(0.f,halo)*(.24f+.27f*shift)+.26f*c.z);
      return result;
    }
    if(m==BUBBLE||m==SPRAY)return V{126,193,208}*(.48f+fresnel)+sky*.59f+V{80,128,126}*glint;
    V screen=A.cam.axes.inv(rd+v);
    V refracted=env.at(x*.5f+screen.x*A.w*.17f,y*.5f-screen.y*A.w*.17f);
    float w=m==STREAM?.34f:.25f;
    V fluid=mix(refracted*V{.58f,.77f,.9f}+V{4,21,29},sky,sat(w+fresnel));
    if(m==CURTAIN){
       float distortion=noise2(q.x*17.f,(q.y-f)*.65f);
       float sparkle=bell(6.6f*sin(6.27f*q.x+.51f*sinf(q.y*.77f-f*.61f)));
       fluid+=V{49,68,78}*(c.y*(.47f+.73f*distortion));
       fluid+=V{52,73,79}*(sparkle+.39f*sq(c.y)+.81f*s(.017f,0,c.x));
    }
    return fluid+V{7,15,18};
 }
 void shoot(){
    float k=s(53,106,f);
    V center{0,.036f-1.051f*k,.02f+1.25f*k};
    V eye=center+V{2.83f+.27f*k,8.7f-4.15f*k,6.79f+.19f*k};
    A.view(eye,center,9.722f+.44f*k,point(0,.2f,1.409f*k),23,-.057f+.061f*k);
    A.sun({-.62f,.88f,-.41f},center,11);
    A.lampTint={1,.75f,.43f};A.bounceTint={.32f,.77f,.94f};
    A.bloom=.118f;A.vignette=.65f;A.keep=1.86f;
    basin();
    A.expose([&](Hit h){return plate(h);},[&](int x,int y){return V{9,17,27};});
    Plate env(A);topSurface();column();overflow();
    env.overlay([&](Hit h){return render(h,env);});
    A.develop();A.write();
 }
};
}
void shoot_b(Stage& A){jump::Flow(A).shoot();}
