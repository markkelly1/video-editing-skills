// Four coupled finger chains curl onto distinct chords of a rubber disc.
// All foam blocks, welts, cuff, grip and puck are modelled in the hand frame.
struct FilmC final: Stage{
 using Stage::Stage;
 enum { PAD=100,PIPING,NYLON,FLEX,HEM,SKATE,KNURL,PUCK,STAMP,SPRAY,ICE,SEAM,LEATHER,BOOT };
 V navy=rgb(0x131b33),ocean=rgb(0x0f444f),wine=rgb(0xbd1a36),red=rgb(0xf03532),chalk=rgb(0xfff6db),acid=rgb(0xbdf635),slate=rgb(0x525e6a);
 V anchor,posHand,puck,hand;
 M R,discR;
 float grab,lift,strike,kick,spin,tilt,slip;
 static constexpr float r=.49f,H=.157f;
 V g(V p)const{return hand+R*p;}
 M along(V d)const{V x=norm(d),y=norm(cross(Z,x));return{x,y,cross(x,y)};}
 // Rolled leather with a crowned face, trapezoid side walls and separate welt.
 void pad(V p,V q,float wide0,float wide1,float height,V color,int index,bool piping=true,float inset=.016f,float bias=0){
    V delta=q-p;
    M A=along(delta)*rx(bias);
    auto fit=[&](float t,float a,float addition=0.f){
      float l=clamp(t,0.f,1.f),x=mix(inset,len(delta)-inset,l);
      float e=1-sq(s(0.f,.117f,min(l,1-l))-1);
      float top=spow(sinf(a),.454f);
      float h=height*top*(.913f+.11f*sinf(l*pi));
      float w=mix(wide0,wide1,l)*spow(cosf(a),.411f)*(1-.088f*top);
      float bevel=.756f+.244f*sqrtf(max(0.f,e));
      return p+A*V{x,h*bevel+height*.88f+addition,w*bevel};
    };
    grid(PAD,32,30,[&](float u,float v){
      float x=v*1.19f-.095f,a=tau*u;
      V f=fit(x,a);
      if(x<=0||x>=1){
        float e=saturateCap(x);V c=fit(x,.0f)-A.z*(mix(wide0,wide1,sat(x))*.756f);
        f=mix(c,f,e)+A.x*((x<0?-1.f:1.f)*.009f*(1-e));
      }
      return Vertex{g(f),color,{x,a,float(index)}};
    },true);
    if(!piping)return;
    for(float j:{1,-1}){
      float a=j>0?.687f:pi-.687f;
      tube(HEM,19,6,[&](float v){return g(fit(.034f+.932f*v,a,.0007f));},color.y>150?rgb(0xb8ada3):slate,.0041f);
      tube(PIPING,18,7,[&](float v){return g(fit(.032f+.936f*v,j>0?-.331f:pi+.331f,-.001f));},navy,.0082f);
    }
 }
 float saturateCap(float u)const{return s(-.095f,.0f,u)*s(1.095f,1,u);}
 void core(const array<V,4>& P,float width,float h,float scale,V c,int mat){
   auto curveLocal=[&](float v){return cat(P,sat(v));};
   grid(mat,23,58,[&](float u,float v){
     float s=v*1.16f-.052f,a=u*tau,close=sqrtf(max(.0002f,1-sq(pos(s-1)/.108f)-sq(pos(-s)/.052f)));
     M B=along(curveLocal(s+.062f)-curveLocal(min(s-.062f,.981f)));
     V p=curveLocal(s);
     if(s>1)p=P[3]+norm(P[3]-P[2])*((s-1)*.827f);
     if(s<0)p=P[0]+norm(P[1]-P[0])*(s*.79f);
     float fold=::s(.08f,.8f,s)*(1-.05f*cosf(39*pi*s));
     float detail=mat==FLEX?1-.068f*fold:1;
     V o{0,(h*spow(sinf(a),.734f)*close)*detail+scale,width*(1-.14f*s)*spow(cosf(a),.714f)*close};
     return Vertex{g(p+B*o),c,{s,a,0}};
   },true);
 }
 void digit(array<V,4>P,int code,float wide,float grip,bool thumb=false){
    if(control){core(P,wide,.18f,.069f,chalk*.896f,LEATHER);return;}
    core(P,wide*.973f,.107f,.0f,navy,FLEX);
    if(code==0||thumb){
      // Follow the knitted gusset with one welt. On flexion it folds
      // underneath the lip of the dorsal foam, then rolls back out.
      auto edge=[&](float v){
        float channel=.106f*s(.257f+.389f*(1-v),.691f+.275f*(1-v),grip);
        V tangent=cat(P,sat(v+.05f))-cat(P,sat(v-.05f));
        M A=along(tangent);
        float a=-.19f-.314f*tilt+.067f*sinf(v*3.18f);
        float z=(wide*(1.008f-.132f*v)-channel)*spow(cosf(a),.714f);
        float y=(.109f-.6f*channel)*spow(sinf(a),.734f);
        return g(cat(P,v)+A*V{0,y,z});
      };
      tube(SEAM,62,9,edge,acid,.0141f,.013f);
      for(float u:{0.f,1.f})ell(SEAM,edge(u),gray(.014f),acid,{},9);
    }
    for(int j=0;j<3;j++){
      float w=wide*(1-.071f*j);
      V a=P[j],b=P[j+1];
      pad(a+Y*.017f,b+Y*.017f,w,w*(j==2?.763f:.93f),j==0?.12f:(j==1?.107f:.093f),thumb&&j==0?red:chalk,3*code+j,true,.014f-.006f*grip,thumb?-.24f:0.f);
      if(j<2){
        M B=along(norm(P[j+2]-b)+norm(b-a));
        for(int fold=-1;fold<=1;fold++){
         tube(HEM,19,6,[&](float u){
          float a=u*pi;
          V q={fold*.009f,.104f*spow(sinf(a),.76f),.978f*w*spow(cosf(a),.73f)};
          return g(b+B*q);
         },fold==0?ocean:navy,.0057f);
        }
      }
    }
 }
 void fingers(){
   for(int i=0;i<4;i++){
     float z=.405f-.27f*i,span=sqrtf(sq(r+.012f)-sq(z));
     float local=s(.377f+.014f*i,.528f+.017f*i,t);
     float release=s(.704f+.019f*i,.874f+.009f*i,t);
     float curl=local-.206f*release;
     float grip=local-.752f*release;
     float l1=i==3?.318f:i==0?.355f:.387f;
     float l2=i==3?.238f:.266f,l3=i==3?.194f:.217f;
     float a1=mix(-.023f-.014f*i,-.127f,curl);
     float a2=mix(-.081f-.021f*i,-.541f,curl);
     float a3=mix(-.167f-.043f*i,-1.813f,curl);
     auto direction=[&](float a){return V{cosf(a),sinf(a),.092f*(1.5f-i)*(1-local)};};
     V first={span-.072f-l1*cosf(-.127f),.303f-l1*sinf(-.127f),z};
     V second=first+direction(a1)*l1;
     V third=second+direction(a2)*l2;
     V last=third+direction(a3)*l3;
     array<V,4>P={first,second,third,last};
     digit(P,i,i==3?.121f:.133f,grip);
   }
   float thumb=s(.395f,.547f,t);
   array<V,4>P={V{-.798f,.275f,.286f},V{-.623f,.212f,.474f},V{-.424f,.142f,.561f},V{-.202f,.027f,.558f}};
   P[2]+=V{0,.096f,.109f}*(1-thumb);
   P[3]+=V{-.037f,.178f,.201f}*(1-thumb);
   digit(P,4,.153f,thumb-.724f*s(.695f,.877f,t),true);
 }
 V mitten(float x,float a)const{
   float f=s(-1.122f,-.418f,x);
   float h=.172f+.034f*gauss(x,-.84f,.24f);
   float w=.353f+.196f*f-.059f*s(-.434f,-.067f,x);
   float y=.403f-.061f*f+.056f*sq(s(-.787f,-1.341f,x));
   return {x,y+h*spow(sinf(a),.679f),w*spow(cosf(a),.728f)};
 }
 void palm(){
   grid(NYLON,42,44,[&](float u,float v){float x=mix(-1.52f,-.044f,v),a=tau*u;V q=mitten(x,a);return Vertex{g(q),navy,{v,a,0}};},true);
   for(int j=0;j<4;j++){
     float z=.397f-.265f*j;
     float x=-.054f-.112f*sq((j-1.5f)/1.5f);
     V top={x,.388f-.038f*abs(z),z},middle={-.529f,.441f-.068f*abs(z),z*.944f};
     pad(middle,top,.126f,.129f,.129f,j==3?ocean:chalk,16+j,true,.011f,-z*.66f);
     pad({-1.007f,.487f-.093f*abs(z),z*.808f},middle,.107f,.125f,.126f,j==0?red:navy,20+j,true,.012f,-z*.781f);
   }
   for(int j:{-1,1}){
     tube(PIPING,46,8,[&](float u){float x=mix(-1.255f,-.169f,u);return g(mitten(x,j>0?.147f:pi-.147f));},wine,.019f);
     tube(HEM,46,7,[&](float u){float x=mix(-1.252f,-.172f,u);return g(mitten(x,j>0?.338f:pi-.338f));},chalk,.007f);
   }
 }
 void cuff(){
   grid(BOOT,74,80,[&](float u,float v){
     float a=u*tau,x=-3.951f+2.741f*v;
     float w=.404f+.131f*(1-v)+.014f*cosf(x*37+a*3)+.021f*cosf(a*5-x*21);
     float y=.489f+.181f*(-x-1.251f);
     V q={x,y+w*sinf(a),w*cosf(a)*.979f};
     return Vertex{g(q),navy,{x,a,0}};
   },true);
   auto wall=[](float u,float a){
     float x=-1.611f+.675f*u+.079f*cosf(a+.63f);
     float h=.384f-.047f*u;
     float w=.556f-.097f*u;
     return V{x,.461f+h*spow(sinf(a),.74f),w*spow(cosf(a),.73f)};
   };
   grid(NYLON,88,16,[&](float u,float v){float a=u*tau;return Vertex{g(wall(v,a)),red,{v,a,1}};},true);
   for(float end:{0.f,1.f}){
     tube(HEM,65,9,[&](float v){return g(wall(end,tau*v));},navy,.041f);
     tube(PIPING,65,8,[&](float v){return g(wall(.039f+.922f*end,tau*v));},chalk,.015f);
   }
   for(int j=0;j<10;j++){
     float a=(j+.255f)*tau/10;
     V p=wall(.115f,a),q=wall(.882f,a);
     V out={0,sinf(a),cosf(a)};
     pad(p-out*.016f,q-out*.011f,.142f,.119f,.069f,(j==0||j==8)?red:(j==1||j==9)?navy:chalk,24+j,true,.014f,pi*.5f-a);
   }
   for(int j=-1;j<=1;j++){
    V p=wall(.534f+.074f*j,-.154f);
    V lift={0,.017f,.109f};
    disc(METAL,g(p+lift),R.z,.026f,.007f,chalk,.004f,17);
    disc(HEM,g(p+lift+Z*.009f),R.z,.015f,.008f,navy,.004f,15);
   }
 }
 void rubber(){
   disc(PUCK,puck,discR.y,r,H,rgb(0x171524),.031f,88);
   for(float j:{-1,1}){
    ring(STAMP,puck+discR.y*(j*H),discR*rx(.5f*pi),.391f,.007f,slate,85,6);
    ring(STAMP,puck+discR.y*(j*H),discR*rx(.5f*pi),.327f,.012f,rgb(0x526573),85,7);
    for(int i=0;i<23;i++){
      float a=i*tau/23;
      M B=discR*ry(a);
      V q=puck+B*V{0,j*(H+.001f),.356f};
      block(STAMP,q,{.005f,.004f,i%4?.009f:.018f},i%4?slate:chalk,.002f,B,1);
    }
    for(int k=0;k<2;k++)for(int dir:{-1,1}){
     V a={-.131f+.112f*k,j*(H+.003f),.148f*dir};
     V b={.055f+.112f*k,j*(H+.003f),0};
     bar(STAMP,puck+discR*a,puck+discR*b,.019f,k?acid:slate,8);
    }
   }
   grid(KNURL,142,8,[&](float u,float v){
    float a=tau*u,y=(v-.5f)*.214f;
    V q={.491f*cosf(a),y,.491f*sinf(a)};
    return Vertex{puck+discR*q,navy,{a,y,0}};
   },true);
   for(int j:{-1,1})ring(STAMP,puck+discR.y*(.118f*j),discR*rx(.5f*pi),.488f,.007f,slate,89,7);
 }
 void frost(){
   for(int i=0;i<167;i++){
     float start=i<135?.421f:.625f,u=(t-start-.058f*rnd(i*3+128))/.273f;
     if(u<0||u>1.01f)continue;
     float a=rnd(i*53+1032)*tau,dist=.412f+.332f*rnd(i+998)+u*(.312f+1.11f*rnd(i+3127));
     V p={dist*cosf(a)-.39f*u,.006f+.464f*sq(rnd(i*3+19))*4*u*(1-u),dist*sinf(a)};
     float rad=.004f+.012f*sq(rnd(i+73));
     ell(SPRAY,p,{rad*1.36f,rad*.628f,rad},gray(214)+V{0,14,31},rz(13*u+a),6);
   }
 }
 void reflection(){
   int n=verts.size(),k=faces.size();
   verts.reserve(2*n);faces.reserve(2*k);
   for(int i=0;i<n;i++){
     Vertex v=verts[i];
     v.p.y=-v.p.y;v.n.y=-v.n.y;verts.push_back(v);
   }
   for(int i=0;i<k;i++){auto f=faces[i];f.a+=n;f.b+=n;f.c+=n;f.m+=200;faces.push_back(f);}
 }
 void setup()override{
   grab=s(.407f,.544f,t);
   strike=gauss(t,.474f,.066f);
   lift=s(.61f,.89f,t);
   kick=s(.439f,.621f,t);
   tilt=s(.67f,.936f,t);
   float follow=s(.725f,1.072f,t);
   anchor={-.332f*kick+.451f*follow,H+.009f+.961f*lift-.131f*follow,.121f*kick};
   R=ry(.061f-.236f*grab+.256f*tilt)*rz(.289f*tilt)*rx(-.893f*tilt);
   float dx=-1.468f*(1-s(0,.432f,t));
   float dy=.162f*(1-grab)+.141f*gauss(t,.296f,.109f);
   hand=anchor+V{dx,dy,.101f*(1-grab)};
   spin=t<.444f?23.41f*t:23.41f*(.444f+.027f*(1-expf(-pos(t-.444f)*37.037f)));
   float dist=2.066f*pos(1-t/.459f);
   puck=anchor+V{dist,0,.062f*dist};
   discR=R*ry(spin);
   float detail=pulse(.112f,.502f,.602f,.868f,t);
   V aim=anchor+V{-.208f+.215f*(1-grab)-.198f*tilt,.239f+.057f*detail-.126f*tilt,.167f};
   V eye=aim+V{2.649f-2.43f*s(.037f,.805f,t),1.316f+1.427f*detail-.633f*tilt,4.713f};
   view(eye,aim,5.753f-2.287f*s(.037f,.447f,t)-.744f*detail+.183f*tilt,anchor+V{0,.217f,.183f},22,.118f-.223f*detail+.071f*tilt);
   sun({-.227f,1,.631f},anchor,5.502f);
   grain=2.166f;key={.853f,.944f,1.04f};edge={.571f,.785f,1.298f};sky=rgb(0xc2ccfc);ground=rgb(0x98def4);
   ambient=.257f;fill=.124f;keep=.719f;softness=.062f;vignette=.394f;bloom=.047f;
   cuff();palm();fingers();rubber();frost();reflection();
 }
 V ice(V d,V reflectance,float weight){
   float f=-cam.eye.y/min(-.01f,d.y);
   V p=cam.eye+d*f;
   float q=p.x-.443f*p.z+.92f;
   float streak=.142f*noise2(p.x*5,p.z*.16f)+.061f*noise2(p.x*13,p.z*1.774f)+.031f*noise2(p.x*92,p.z*60);
   float scratch=0;
   for(int i=0;i<5;i++){
     float a=i*1.553f+.18f;
     float x=p.x*cosf(a)+p.z*sinf(a),y=p.z*cosf(a)-p.x*sinf(a);
     float v=x*(1.781f+1.446f*i)+.193f*sq(y+.553f*i);
     scratch+=s(.031f,.006f,cyc(v))*s(.37f,.89f,frac(x*.416f+.13f*y+1.793f*i));
   }
   V base=mix(rgb(0x789cc5),rgb(0xd7effb),sat(.645f+streak+.142f*sinf(q*3.38f)));
   base=mix(base,rgb(0xa52c54),s(.201f,.174f,abs(q)));
   base+=V{26,27,35}*scratch;
   float far=s(5.6f,17.f,f),k=shade(p,Y);
   V c=base*(.568f+.432f*k);
   c=mix(c,reflectance,.369f*weight);
   float distToPuck=sqrtf(sq(p.x-puck.x)+sq(p.z-puck.z));
   c=c*(1-.42f*s(.572f,.443f,distToPuck)*s(.543f,.162f,puck.y));
   V back=mix(rgb(0x272e53),rgb(0x506898),.5f+.389f*sinf(p.x));
   back+=V{121,173,179}*(s(1.96f,2.156f,f)*s(19.f,13.f,f));
   return mix(c,back,far);
 }
 void composite()override{
   vector<float> radius(w*h,-1);
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
     int i=y*w+x;
     auto a=samples[y*2*rw+2*x];
     if(a.i>=0&&faces[a.i].m<200)continue;
     float d=a.i<0?.829f:max(.016f,-(cam.eye+ray(2*x,2*y)/a.w).y);
     radius[i]=(.61f+12.6f*sat(d*1.31f))*w/1024.f;
   }
   for(int pass=0;pass<2;pass++){
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
      int i=y*w+x;
      V c=image[i];float mass=1;
      if(radius[i]>.7f)for(int k=-7;k<=7;k++)if(k){
        int delta=roundf(k*radius[i]*(pass?.209f:.123f));
        int j=pass?clamp(y+delta,0,h-1)*w+x:y*w+clamp(x+delta,0,w-1);
        if(radius[j]<0)continue;
        float a=1-.018f*k*k;
        c+=image[j]*a;mass+=a;
      }
      work[i]=c/mass;
    }
    swap(image,work);
   }
   // Reapply skate cuts at the material surface, after scattering below it.
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
     int i=y*w+x;
     if(radius[i]<0)continue;
     V d=ray(2*x,2*y);
     float f=-cam.eye.y/min(-.01f,d.y);
     if(f>9.72f)continue;
     V p=cam.eye+d*f;
     float r=noise2(p.x*68,p.z*83),g=noise2(p.x*20,p.z*7);
     float cut=0;
     for(int j=0;j<3;j++){
       float u=p.x+j*.73f,v=p.z-.351f*j;
       float phi=.497f+.722f*j;
       float l=1.83f*(u*cosf(phi)+v*sinf(phi))+.671f*sq(v+.231f*j);
       float density=cyc(l*1.17f);
       cut+=s(.017f,.002f,density)*s(.21f,.95f,frac(u*.846f+.249f*v+j*.611f));
     }
     image[i]+=V{.909f,1.07f,1.04f}*((5*r+5.63f*g+19*cut)*s(9.72f,4.68f,f));
   }
 }
 V background(float x,float y)override{return ice(norm(ray(x,y)),{},0);}
 V material(int m,V p,V n,V e,V c,V uv,int x,int y,float z)override{
   if(dot(n,e)<0)n=-n;
   if(m>=200){
    if(m==200+KNURL&&(cyc(uv.x/tau)<.038f||cyc(uv.x/tau-.31f)<.019f))c=mix(c,acid,.82f);
    V r=c*(.573f+.327f*sat(dot(n,lamp)));
    V P=p;P.y=-P.y;
    return ice(-e,r,(.38f+.61f*s(1.558f,.018f,P.y)));
   }
   if(m==SEAM)return V{185,263,26}*(.574f+.229f*shade(p,n)+.244f*sat(dot(n,e))+.066f*cosf(uv.z*299));
   if(m==KNURL){
     float a=uv.x*54/tau,b=uv.y*13;
     float k=s(.118f,.034f,min(cyc(a+b),cyc(a-b)));
     c=mix(rgb(0x242035),rgb(0x0d0e18),k);
     float shutter=.007f*s(.494f,.449f,t)+.0007f;
     float band=s(.038f+shutter,.038f-shutter,cyc(uv.x/tau))+s(.019f+shutter,.019f-shutter,cyc(uv.x/tau-.31f));
     c=mix(c,acid,(.863f-.37f*k)*band);
     n=norm(n+Y*(.093f*cosf(2*pi*(a+b))));
   }
   if(m==PAD||m==LEATHER||m==PUCK||m==NYLON||m==FLEX||m==BOOT){
     float g=noise2(uv.x*73,uv.y*39),a=noise2(uv.x*13,uv.y*7);
     if(m==PAD){
       float seam=s(.059f,.034f,cyc(uv.x*6.8f))*s(.033f,.013f,min(abs(uv.y-.872f),abs(uv.y-pi+.872f)));
       float shoulder=s(.873f,.943f,sinf(uv.y));
       float indent=s(.042f,.019f,abs(cyc(uv.x)-.135f))*s(.12f,.44f,sinf(uv.y));
       c=c*(.803f+.081f*shoulder+.049f*g+.033f*a-.285f*seam-.083f*indent);
       if(c.y>116)c=c*V{1.f,.989f,.978f};
       n=norm(n+R*V{.045f*g,.059f*a,.04f*g});
     }
     if(m==FLEX||m==BOOT||m==NYLON){
       float grain=.079f*sinf(uv.y*123)*cosf(uv.x*173);
       c=c*(1+grain+.098f*g);
       if(m==BOOT){
         float u=uv.x+.067f*sinf(2*uv.y);
         c=mix(c,wine,s(.139f,.121f,abs(u+1.99f)));
         c=mix(c,chalk,s(.061f,.05f,abs(u+2.242f)));
       }
     }
     if(m==PUCK)c=c*(.974f+.11f*g+.132f*a);
   }
   if(m==HEM)c=c*(.94f+.238f*cosf(uv.z*408));
   if(m==SPRAY)return c*(1.03f+.249f*sat(dot(n,lamp)));
   return Stage::material(m==METAL?METAL:m==PIPING?GLAZE:MATTE,p,n,e,c,uv,x,y,z);
 }
};
