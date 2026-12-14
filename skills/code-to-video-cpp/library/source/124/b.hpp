// Morning delivery. The negative half of the set is the road's virtual image.
struct FilmB:Stage{
 using Stage::Stage;
 enum{ASHLAR=SPECIAL,BORE,CHALK,MOSS,TRUCK};
 float f,rise,beep,truckZ,truckX,spring,blink[2];
 V stone=rgb(0xb99979),shadowStone=rgb(0x726d72),sunrise=rgb(0xffb347),moss=rgb(0x526245),skyBlue=rgb(0x597481),asphalt=rgb(0x2c363e);
 V gold=rgb(0xf19335),cream=rgb(0xffe9bb),red=rgb(0xc63819),black=rgb(0x211e21),tyre=rgb(0x151923),hot={463,226,85};
 V solar;float X0=1.434f;
 V background(float x,float y)override{
   V d=ray(x,y);float a=abs(d.y),n=fb(4*d.x+.00086f*f,a*13);
   float q=len(d-solar);
   V c=mix(rgb(0xffd486),rgb(0x88adba),s(.02f,.36f,a+.02f*n));
   return c+V{1,.76f,.51f}*(67*n+205*bell(q/.153f)+412*s(.039f,.035f,q));
 }
 V atmosphere(V c,V p,float z,int m)override{
    bool mirror=p.y<0;
    float band=s(9,27,z);
    V col=mix(c,rgb(0x9996a7),band*.85f);
    if(m==BRIGHT)return col;
    float h=abs(p.y);
    float q=bell((p.x+2.38f)/2.12f);
    float sun=s(1.95f-.56f*rise,2.93f-.31f*rise,h);
    V tint=mix(V{.84f,.9f,1.03f},V{1.31f,1.04f,.71f},sat(.38f*rise+.51f*sun+.13f*q));
    if(m==BORE)tint=gray(1);
    float beam=pow4(sat(dot(norm(p-cam.eye),solar)));
    if(m==CHALK||m==MOSS||m==ASHLAR)col+=V{41,21,9}*(rise*beam*sq(beam)*s(.1f,2.21f,abs(p.y)));
    return col*tint+(mirror?V{.8f,.5f,.3f}:V{1,.58f,.32f})*(42*rise*q*sun);
 }
 V custom(int m,V p,V n,V e,V col,V q,int x,int y,float z)override{
    V real=p;real.y=abs(real.y);if(p.y<0)n.y*=-1;
    float A=ao(x,y,p.y<0?V{n.x,-n.y,n.z}:n,z),sh=shade(real,n);
    float grit=noise(q*111),rough=fb(q.x*5+q.z*4,q.y*5);
    float d=sat(dot(lamp,n)*.84f+.16f),rim=pow4(1-sat(abs(dot(e,n))));
    V c;
    if(m==BORE){
       float u=frac(q.x),v=frac(q.z);
       float joint=max(s(.035f,.005f,abs(u-.5f)),s(.027f,.003f,abs(v-.5f)));
       float damp=.14f*rough+.13f*grit;
       float width=blink[real.x<0?0:1],gap=1-width;
       c=col*(.19f+.12f*damp-.083f*joint);
       c+=V{1,.57f,.22f}*((48.f+14*rough)*bell(frac(q.z*.25f)-.5f,.0f,.21f));
       c+=V{31,32,37}*(sh*sat(n.y+.86f)*gap);
       c+=hot*(bell(real.x-X0,.0f,.94f)*bell((real.z-truckZ+1.08f)/1.87f)*.26f*gap);
    }else if(m==TRUCK){
       float gl=pow16(sat(dot(norm(lamp+e),n)));
       c=col*sqrt3(V{.46f,.4f,.41f}+key*(d*sh))*(.95f+.027f*grit+.041f*rough)*A;
       c+=V{1,.84f,.72f}*(117*gl*gl*sh+56*rim);
    }else{
       float stain=noise2(q.x*27+.5f*rough,q.y*4+q.z*2);
       float patches=s(.26f,.68f,rough*.85f+.34f*stain+.28f*grit+.19f*n.y);
       if(m==MOSS)patches=1;
       V base=mix(col,moss*(.96f+.32f*rough),patches*.75f);
       base=base*(.938f+.09f*grit+.093f*rough+.069f*stain);
       V light=V{.247f,.312f,.43f}+V{1.73f,1.13f,.62f}*(sh*d*(.42f+.58f*rise));
       c=base*sqrt3(light)*(.32f+.68f*A)+V{1,.82f,.63f}*(11*rim+.17f*sq(grit));
       if(m==ASHLAR)c+=hot*(.19f*bell(real.x-X0,.0f,.81f)*bell(real.y,.312f,.281f)*s(1.63f,.2f,abs(truckZ-.63f)));
    }
    return atmosphere(c,real,z,m);
 }
 void surrounds(){
   for(int d:{-1,1}){
     for(int i=0;i<72;i++){
       V p{d*(3.29f+3.71f*rnd(i+3)),0,-1.43f-6.5f*rnd(i*11)};
       float h=1.01f+3.46f*rnd(i*611+d);
       bar(MATTE,p,p+Y*h,.054f,black,6,.024f);
       for(int j=0;j<6;j++){
          float v=j*.086f;
          bar(MATTE,p+Y*((.21f+v)*h),p+Y*((.6f+v)*h),(.131f-.146f*v)*h,rgb(0x34454b),8,.001f);
       }
     }
     for(int i=0;i<52;i++){
       float x=d*(3.28f+3.1f*rnd(i*3+d)),z=-2.1f-2.08f*rnd(i+91);
       float y0=1.55f+.66f*rnd(i*58);
       V P{x,y0,z};M R=rz(.41f*bipolar(i*18))*ry(.23f*bipolar(i));
       V size{.41f+.39f*rnd(i+4),.6f+.67f*rnd(i*73),.451f};
       block(CHALK,P,size,stone*.76f,R,.19f);
     }
   }
   // Bed mortar follows both extrados, leaving the bores completely clear.
   for(int d:{-1,1}){
      grid(CHALK,136,9,[&](float u,float v){
         float x=4.7f*u;
         float low=2.39f*sqrtf(sat(1-sq((x-X0)/1.32f)));
         V p{d*x,mix(low,2.44f,v),-.39f+.027f*noise2(21*u,4*v)};
         return Vertex{p,shadowStone,p};
      });
      for(int j=0;j<12;j++){
        float a=pi*(.296f+.405f*j/11);
        V p{d*X0+cosf(a)*1.45f,sinf(a)*2.499f,.04f};
        ell(MOSS,p,{.231f,.153f,.185f},moss,{},11,.13f);
      }
   }
   // Weathered cut stone courses with empty archways below.
   for(int j=0;j<8;j++)for(int i=-9;i<10;i++){
     float x=i*.574f+(j%2)*.283f,y=.194f+j*.381f;
     float h=2.82f+.21f*cs(1.67f*x)+.28f*sn(2.91f*x)+.097f*bipolar(i+j*27)-.83f*bell(x/.68f);
     if(y>h)continue;
     float local=abs(abs(x)-X0);
     if(local<1.5f&&y-.19f<2.2f*sqrtf(sat(1-sq(max(0.f,local-.28f)/1.21f))))continue;
     V p{x,y,-.457f+.038f*bipolar(i*61+j)};
     block(CHALK,p,{.284f,.192f,.406f},mix(shadowStone,stone,rnd(i*31+j)),rz(.018f*bipolar(i*11+j)),.037f);
     if(y>h-.401f&&y>2.29f){
       for(int k=0;k<7;k++){
         V a=p+V{.244f*bipolar(k+i*31),.198f,.317f};
         ell(MOSS,a,{.142f,.082f,.147f},moss,{},8,.135f);
       }
     }
   }
   for(int d:{-1,1}){
     for(int i=0;i<43;i++){
       V P{d*(4.07f+4.63f*rnd(i*83)),.383f,-1.54f+1.2f*rnd(i+52)};
       ell(MOSS,P,{.6f,.76f+rnd(i*21),.68f},moss*.72f,{},12,.13f);
     }
     for(int j=0;j<4;j++){
       V p{d*(3.115f+j*.39f),0,.06f+.33f*j};
       prof(CHALK,p,{{0,.131f},{.076f,.12f},{.481f,.087f},{.52f,.072f},{.56f,0}},stone,{},12);
       ring(BRIGHT,p+Y*.36f,rx(pi/2),.091f,.016f,hot,14,6);
       if(j<3)spline(METALDARK,p+Y*.49f,p+V{d*.064f,.251f,.121f},p+V{d*.36f,.263f,.236f},p+V{d*.39f,.49f,.33f},black,.013f,.013f,8,5);
     }
     for(int i=0;i<51;i++){
       V p{d*(3.13f+rnd(i)*1.53f),0,-.43f+2.45f*rnd(i*6)};
       V q=V{bipolar(i)*.082f,.19f+.313f*rnd(i+34),.11f*bipolar(i+19)};
       bar(LEAF,p,p+q,.018f,moss,4,.003f);
       if(i%4==0)ell(MATTE,p+q,gray(.039f),sunrise,{},8,.1f);
     }
   }
 }
 void portal(int d){
   V c{X0*d,0,0};
   float close=blink[d>0];
   // Assemble the tunnel from an extruded elliptical barrel, an outer voussoir ring and a nested sliding lid.
   auto ringPos=[&](float u,float radius,float z){
     float a=pi*u;
     return c+V{cs(a)*radius,sn(a)*radius*1.82f,z};
   };
   grid(BORE,62,42,[&](float u,float v){
     float z=-v*14-.033f;
     return Vertex{ringPos(u,1.161f,z),rgb(0x625459),{u*19,0,z*1.81f}};
   });
   for(int i=0;i<19;i++){
     float z=-.47f-i*.714f;
     tube(CHALK,24,6,[&](float u){return ringPos(u,1.155f,z);},shadowStone*.53f,.039f);
     for(float u:{.198f,.802f}){
       V p=ringPos(u,1.086f,z);
       ell(BRIGHT,p,{.058f,.041f,.122f},hot,{},8);
     }
   }
   grid(CHALK,68,4,[&](float u,float v){
     V p=ringPos(u,1.141f,.296f-.48f*v);return Vertex{p,shadowStone*.83f,p};
   });
   grid(CHALK,68,4,[&](float u,float v){
     V p=ringPos(u,1.113f+.24f*v,.064f);return Vertex{p,shadowStone*.76f,p};
   });
   for(int i=0;i<18;i++){
      float u=(i+.5f)/18;
      V p=ringPos(u,1.277f,.067f);
      V tangent=norm(ringPos(u+.016f,1.277f,0)-ringPos(u-.016f,1.277f,0));
      float L=.505f*len(ringPos(u+.02778f,1.277f,0)-ringPos(u-.02778f,1.277f,0));
      M Q={tangent,cross(Z,tangent),Z};
      block(CHALK,p,{L,.158f,.248f},stone*(.86f+.22f*rnd(i+4*d)),Q,.028f);
   }
   for(float r:{1.126f,1.425f})tube(CHALK,72,7,[&](float u){return ringPos(u,r,.267f);},shadowStone,.044f);
   // The top and bottom edges meet in a bowed seam. Each block moves with its neighbours.
   auto lid=[&](float u,float v,int k){
      float x=2*u-1,g=sqrtf(max(.0001f,1-x*x)),height=2.156f*g;
      float seam=.837f*g+.073f*d*x*g;
      float low=s(.68f,1.f,close);
      float y=k>0?mix(height,mix(height,seam,close),v):mix(.0f,seam*low,v);
      return c+V{x*1.152f,y,-.039f+.229f*cs(pi*x*.5f)*v};
   };
   if(close>.001f)for(int k:{-1,1}){
     if(k<0&&close<=.68f)continue;
     int steps=k>0?5:3;
     for(int j=0;j<steps;j++){
       int num=11+j%2;
       for(int i=0;i<num;i++){
         auto P=[&](float u,float v){return lid((i+u)/num,(j+v)/steps,k);};
         V c=stone*(.89f+.2f*rnd(i+31*j+19*d));
         grid(ASHLAR,7,4,[&](float u,float v){
            V p=P(u,v);
            p.z+=.075f*s(0,.18f,u)*s(1,.82f,u)*s(0,.27f,v)*s(1,.73f,v);
            return Vertex{p,c,{.29f*u,.184f*v,1.f*i+j*.32f}};
         });
       }
     }
     tube(CHALK,89,9,[&](float u){return lid(u,1,k)+Z*.076f;},k>0?shadowStone:stone,.063f*min(1.f,5*(k>0?close:s(.68f,1,close))));
   }
   // Earthen brow with loose grasses lifted by the final snore.
   for(int i=0;i<9;i++){
     float u=(i+.5f)/9;
     V p=ringPos(.23f+.54f*u,1.464f,.131f)+V{0,.09f-.124f*close,.12f};
     M R=rz(.53f*cs(u*pi)+.23f*close*d);
     block(MOSS,p,{.171f,.134f,.181f},moss,R,.061f);
     for(int j=0;j<9;j++){
       V a=p+V{.13f*bipolar(i*28+j),.066f,.076f*bipolar(i*83+j)};
       float height=.118f+.164f*rnd(i*67+j);
       V q{.052f*sn(.063f*f+3*u)+.082f*bipolar(i+j),height,.101f};
       bar(LEAF,a,a+q,.017f,moss*1.23f,4,.0001f);
       if(j%6==0)ell(LEAF,a+q,{.036f,.044f,.036f},sunrise,{},8);
     }
   }
 }
 void milk(){
   float z=truckZ,x=truckX;
   V root{x,.179f+.029f*beep,z};M R=ry(.28f*s(.954f,2.33f,z))*rx(.081f*beep+.032f*spring);
   auto T=[&](V q){return root+R*q;};
   // Bed, wheel arches, cab with a separate visor and running boards.
   block(MATTE,T({0,.048f,0}),{.369f,.074f,.756f},tyre,R,.03f);
   block(TRUCK,T({0,.161f,.243f}),{.406f,.098f,.575f},red,R,.052f);
   block(TRUCK,T({0,.284f,-.464f}),{.39f,.213f,.327f},red,R,.083f);
   block(TRUCK,T({0,.338f,-.861f}),{.36f,.104f,.187f},red,R,.046f);
   block(TRUCK,T({0,.722f,-.441f}),{.413f,.054f,.391f},cream,R,.043f);
   block(TRUCK,T({0,.569f,-.473f}),{.363f,.171f,.29f},rgb(0x204554),R,.037f);
   block(STEEL,T({0,.017f,.847f}),{.429f,.048f,.036f},cream,R,.022f);
   for(int d:{-1,1}){
     for(int j:{-1,1})bar(TRUCK,T({d*.364f,.42f,-.47f+.274f*j}),T({d*.364f,.74f,-.47f+.274f*j}),.035f,cream,8);
     block(TRUCK,T({d*.374f,.162f,-.46f}),{.064f,.13f,.31f},red,R,.05f);
     bar(STEEL,T({d*.392f,.425f,-.56f}),T({d*.485f,.553f,-.597f}),.014f,cream);
     ell(STEEL,T({d*.492f,.56f,-.597f}),{.028f,.069f,.049f},cream,R,11);
     for(float j:{-.606f,.55f}){
        V hub=T({d*.38f,-.009f,j});hub.y=.16f;
        M W=R*ry(pi*.5f)*rz(-truckZ/.164f);
        ring(MATTE,hub,W,.108f,.055f,tyre,22,8);
        ell(TRUCK,hub,{.113f,.113f,.06f},cream,W,15);
        ell(STEEL,hub+X*(d*.056f),{.019f,.066f,.066f},cream,R,12);
        tube(TRUCK,16,7,[&](float u){return hub+R*V{0,.18f*sn(pi*u),.183f*cs(pi*u)};},red,.047f);
     }
     ell(BRIGHT,T({d*.267f,.289f,-1.058f}),gray(.057f),hot,R,10);
     ell(BRIGHT,T({d*.29f,.16f,.832f}),{.058f,.043f,.018f},V{635,35,9}*(.52f+.48f*s(30,44,f)*s(90,73,f)),R,12);
   }
   for(int i=-1;i<=1;i++)for(int j=0;j<3;j++){
      V p=T({.232f*i,.252f,.017f+.28f*j});
      M B=R*rz(beep*.07f*(i+j)*sn(.75f*f+j));
      prof(TRUCK,p,{{0,.083f},{.022f,.114f},{.232f,.111f},{.276f,.104f},{.328f,.064f},{.372f,.063f},{.376f,.084f},{.39f,.062f}},cream,B,14);
      ring(STEEL,p+B*Y*.344f,B*rx(pi/2),.081f,.014f,cream,16,6);
      for(int k:{-1,1})spline(STEEL,p+B*V{k*.059f,.288f,.08f},p+B*V{k*.096f,.272f,.153f},p+B*V{k*.109f,.201f,.156f},p+B*V{k*.072f,.186f,.093f},cream,.008f,.008f,6,4);
      ell(TRUCK,p+B*Y*.397f,{.087f,.024f,.087f},red,B,12);
   }
   for(int i=0;i<2;i++){
     float y=.287f+.135f*i;
     block(WOOD,T({0,y,.797f}),{.412f,.047f,.021f},rgb(0xe0984b),R);
     for(int d:{-1,1})block(WOOD,T({d*.398f,y,.299f}),{.027f,.048f,.521f},rgb(0xd99148),R);
   }
   for(int d:{-1,1})block(STEEL,T({d*.363f,.319f,.814f}),{.022f,.173f,.025f},cream,R);
   prof(GOLD,T({.29f,.82f,-.344f}),{{-.15f,.023f},{.045f,.027f},{.108f,.053f},{.152f,.098f}},gold,R*rx(-pi/2-.17f-.51f*beep),18);
   ell(BRIGHT,T({-.102f,.804f,-.36f}),{.075f,.085f,.075f},hot*(.29f+.65f*beep),R,12);
 }
 void direct()override{
   f=frame;rise=s(0,51,f);
   beep=bell(f,52,1.91f)+bell(f,59,2.45f)+bell(f,65,1.93f);
   spring=bell(f,38,6)*sn(.6f*f);
   blink[0]=control?0:sat(s(13,44,f)-.098f*beep);
   blink[1]=control?0:sat(s(19,43,f)-.166f*beep-.371f*pulse(66,82,117,135,f)-.073f*bell(f,137,2));
   truckZ=2.283f-1.00f*s(0,38,f)-7.34f*sq(sat((f-73)/69));
   truckX=X0+.062f+.639f*s(1.12f,2.29f,truckZ);
   V eye{3.695f-.644f*f/143,1.411f,6.31f+.28f*f/143},at{.061f,1.172f,0};
   view(eye,at,len(eye-at)*1.051f,{X0,.91f,.51f},2.52f);
   solar=norm(V{-.036f,1.719f+1.026f*rise,0}-eye);
   sun({-.82f,.61f+.42f*rise,.53f},{.48f,.91f,.021f},8.9f);
   ambient=.28f;fill=.12f;edge={.42f,.36f,.26f};key={1.29f,.88f,.54f};grain=1.9f;bloom=.124f;vignette=.32f;
   surrounds();for(int d:{-1,1})portal(d);milk();
   // The road is a dark mirror with geometry duplicated in the lower half-space.
   int n=verts.size(),m=faces.size();
   verts.reserve(n*2+64);faces.reserve(m*2+96);
   for(int i=0;i<n;i++){Vertex v=verts[i];v.p.y=-v.p.y;v.n.y=-v.n.y;verts.push_back(v);}
   for(int i=0;i<m;i++){Face v=faces[i];faces.push_back({v.a+n,v.b+n,v.c+n,v.m});}
 }
 void finish()override{
   auto c=[&](int x,int y){return image[clamp(y,0,h-1)*w+clamp(x,0,w-1)];};
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
      int i=y*w+x;V d=ray(x*2+1,y*2+1);work[i]=image[i];
      if(d.y>=-.001f)continue;
      float t=-cam.eye.y/d.y;V p=cam.eye+d*t;
      float z=cam.project(p).z;
      if(depths[i].z<z-.021f)continue;
      float grit=noise2(p.x*146,p.z*184),grain=fb(p.x*31,p.z*48,2),ripple=fb(p.x*5,p.z*33-.014f*f,3);
      float pool=s(-.27f,.18f,fb(p.x*2,p.z*4)+grain*.36f);
      float brightness=.354f+.18f*pool+.21f*pow4(1+d.y);
      V ref{};
      for(int j=-3;j<=3;j++){int dy=roundf((ripple*15+j*2.44f)*(1-.61f*pool)*w/1024.f);ref+=c(x+int(grain*j),y+dy);}
      float u=abs(abs(p.x)-X0),offset=abs(p.x-X0);
      float edge=max(s(.044f,.021f,abs(u-1.07f)),s(.043f,.019f,abs(p.x))*s(.31f,.22f,abs(frac(.81f*p.z)-.5f)));
      V col=mix(asphalt*(.72f+.104f*grit+.16f*grain+.109f*ripple),rgb(0xffde91),edge*.86f)*(.77f+.19f*rise);
      col=col+ref*(brightness/7);
      float lamp=bell((offset-.235f)/.34f)*pulse(-3.01f,-1.13f,-.82f,-.69f,p.z-truckZ)*(1-blink[1]);
      col+=hot*(.45f*lamp*(.57f+.43f*grain));
      float tail=bell((abs(p.x-truckX)-.289f)/.111f)*bell((p.z-truckZ-1.09f)/.65f);
      col+=V{161,16,4}*(tail*sat(.64f+.44f*ripple)*s(-.87f,0,truckZ));
      col=col*(1-.62f*bell((p.x-truckX)/.43f)*bell((p.z-truckZ)/.86f));
      col=col*mix(.22f+.31f*s(1.24f,.92f,u)*(1-blink[p.x>0]),.91f,s(-.39f,.145f,p.z));
      work[i]=col;
   }
   image.swap(work);
   // Forward scattering from the emerging sun, located with the world projection.
   V h0=project(cam.eye+solar*15);
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
      float r=sq((x-h0.x)/(.148f*w))+sq((y-h0.y)/(.148f*w));
      image[y*w+x]+=V{1,.69f,.37f}*(rise*(111*expf(-r*4.23f)+40*expf(-r*.47f)));
   }
 }
 void mist()override{
    for(int j=0;j<24;j++){
      float v=frac(f*.041f+j*.159f);
      V p{truckX-.239f-.146f*v+.082f*sn(v*7+j),.132f+.303f*v+.41f*beep*v,truckZ+.88f+.641f*v};
      splat(p,.087f+.197f*v,rgb(0xfaf0dd),(.11f+.187f*beep)*s(1,.14f,v));
    }
 }
};
