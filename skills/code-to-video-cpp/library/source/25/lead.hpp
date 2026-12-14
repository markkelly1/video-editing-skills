#pragma once
// The light catches the grain along each burnished stroke.
struct Lead{
 Paint &p;float f,height,swing,brake,look;
 Pose cage;
 V paper=rgb(0xe8e3d4),coal=rgb(0x181922),tin=rgb(0x9ea0a2),graph=rgb(0x555662);
 V source=unit(V(-.357f,.182f,.943f));
 Lead(Paint &p,float time):p(p),f(time*143){}
 V lead(float u){return mix(coal,paper,u);}
 float lobe(V x,V n,V stroke,float pressure){
  if(p.control)return 0;
  V h=unit(unit(p.eye-x)+source),b=cross(n,stroke);
  float ht=dot(h,stroke),hb=dot(h,b);
  return pressure*gauss((5.2f+2.1f*pressure)*ht)*gauss(1.96f*(hb-.085f))*ease(.23f,.69f,dot(n,h));
 }
 // The material direction is also the coordinate system for the pencil tooth.
 void flat(V o,V a,V b,float tone,float angle,float power,U id,int divisions=1){
  V u=unit(a),v=unit(b),n=cross(u,v);if(dot(p.eye-o,n)<0)n=-n;
  V t=u*cosf(angle)+v*sinf(angle),r=unit(cross(n,t));float phase=rnd(id)*63;
  float base=tone*(.76f+.22f*dot(n,source));
  p.grid(divisions,divisions,[&](float x,float y)->Vert{
   V d=(2*x-1)*a+(2*y-1)*b;
   return {o+d,{dot(d,t)+phase,dot(d,r),lobe(o+d,n,t,power)}};
  },[&](int,V m,Pixel,float){
   float x=m.x,y=m.y;
   float pressure=.67f+.24f*noise(x*.75f,y*6+phase)+.19f*noise(x*3,y*28)+.137f*noise(x*12,y*97);
   float s=base+.128f*(pressure-.67f)+m.z*(.91f*pressure+.043f);
   return lead(s);
  });
 }
 void block(V o,V a,V b,V c,float g,float shine=0){
  U i=0;
  for(auto v:{array<V,3>{a,b,c},array<V,3>{b,c,a},array<V,3>{c,a,b}}){
   V x=v[0],y=v[1],z=v[2];float s=dot(p.eye-o,z)>0?1:-1;
   flat(o+z*s,x,y,g,.18f+.411f*i,shine,16+i);
   i++;
  }
 }
 void rod(V a,V b,float r,float g,bool polished=true){
  float x=dot(p.forward,a-p.eye),y=dot(p.forward,b-p.eye);
  if(max(x,y)<1.02f)return;
  if(x<1.02f)a=mix(a,b,(1.02f-x)/(y-x));
  if(y<1.02f)b=mix(b,a,(1.02f-y)/(x-y));
  V A=p.project(a),B=p.project(b);
  int steps=min(74,1+int(min(fabsf(A.x-B.x),fabsf(A.y-B.y))*.036f));
  auto stroke=[&](V a,V b,float rb,V color,float bias){
   for(int i=0;i<steps;i++)p.line(mix(a,b,float(i)/steps),mix(a,b,float(i+1)/steps),rb,color,1,bias);
  };
  stroke(a,b,r,lead(g),0);
  if(polished){
   V right=unit(cross(b-a,p.eye-(a+b)*.5f));
   stroke(a+right*r*.65f,b+right*r*.65f,r*.23f,lead(.85f),.00031f);
  }
 }
 void coat(V o,V a,V b,V c,float tone,U id=0,float polish=.61f){
  p.oval(o,a,b,c,22,[&](V x,V n,float u,float v){
   V t=unit(cross(n,unit(b)));float g=tone*(.79f+.34f*dot(n,source));
   return lead(g+.061f*noise(u*7+id,v*29)+lobe(x,n,t,polish));
  });
 }
 void seam(V a,V b,float r1,float r2,float bulk,float g){
  V axis=unit(b-a);
  p.wire(13,13,[&](float t){return mix(a,b,t);},[&](float u){return mix(r1,r2,u)+bulk*bell(u);},[&](V x,V n,float u,float v){
   return lead(g*(.79f+.29f*dot(n,source))+.072f*noise(v*6,u*11)+lobe(x,n,unit(cross(axis,n)),.26f));
  });
 }
 void facade(){
  // Limestone frame with dense graphite panes. A diagonal grain traverses each bay.
  int j0=int(height/2.81f);
  for(int j=max(0,j0-10);j<j0+5;j++)for(int i=0;i<12;i++){
   U k=j*367+i;V o={-1.094f+i*1.307f,j*2.81f+1.36f,0};
   if(dot(p.forward,o-p.eye)<0)continue;
   flat(o,X*.657f,Y*1.41f,.44f,.172f,1.05f,k,5);
   V q=o+Z*.007f+Y*.16f;
   float g=.08f+.087f*rnd(k+1);
   flat(q,X*.574f,Y*1.018f,g,.104f+.06f*sn(k),1.33f,k+717,5);
   for(float s:{-1.f,1.f}){
    V a=q+X*.562f*s+Z*.02f;
    rod(a-Y*1.04f,a+Y*1.04f,.017f,.13f);
    for(int b=0;b<2;b++){
     V m=q+Y*(.981f*s)+Z*(.046f+.027f*b)-Y*.059f*b;
     rod(m-X*.59f,m+X*.59f,.021f,.11f);
    }
   }
   rod(q-Y,q+Y,.013f,.27f);
   rod(q-X*.56f+Y*.53f,q+X*.56f+Y*.53f,.013f,.19f);
   if(rnd(k+8)>.55f)for(int z=0;z<9;z++){
    float h=.94f-.093f*z;
    V v=q+Y*h+Z*.014f;
    flat(v,X*.554f,Y*.027f,.38f,.05f,.82f,k+38*z);
   }
   for(int l=0;l<5;l++){
    V a=o+V(-.511f+.126f*l,-1.197f,.015f);
    rod(a,a+X*.023f+Y*.168f,.007f,.17f,false);
   }
   if(i==0){
    flat(o-X*.671f-Z*4,Z*4.05f,Y*1.417f,.145f,.18f,.37f,k);
    for(int l=0;l<5;l++){
     V a=o-X*.717f-Z*(.88f+l*1.51f);
     flat(a,Z*.516f,Y*.846f,.074f,.19f,.2f,k+68*l);
     rod(a-Y*.792f,a+Y*.792f,.017f,.53f,false);
     rod(a-Y*.86f-Z*.58f,a-Y*.86f+Z*.58f,.031f,.68f,false);
    }
   }
  }
  for(int j=max(0,j0-10);j<j0+5;j++){
   V a={-1.785f,j*2.81f+.221f,.071f};
   rod(a,a+X*15.79f,.061f,.37f);
   rod(a,a-Z*8,.076f,.22f);
  }
  for(int i=0;i<13;i++){
   float x=-1.756f+i*1.307f;
   rod({x,0,.079f},{x,63,.079f},.052f,.284f);
   rod({x+.062f,0,.079f},{x+.062f,63,.079f},.013f,.078f,false);
  }
 }
 void city(){
  p.clear(lead(.799f));
  for(int i=0;i<17;i++){
   U k=73*i;float x=-6.36f-(i%4)*5.67f,z=-3.22f-(i/4)*6.4f;
   float h=18.91f+26*rnd(k+3);
   V a={x,h*.5f,z};
   block(a,X*2.119f,Y*h*.5f,Z*2.418f,.43f+.24f*rnd(k+1));
   block(a+Y*(.5f*h+.86f),X*.984f,Y*.86f,Z*1.277f,.47f);
   rod(a+Y*h*.5f,a+Y*(h*.5f+3),.027f,.34f,false);
   for(int j=0;j<h/2.1f-1;j++)for(int l=0;l<4;l++){
    V b={x-1.609f+1.064f*l,1.09f+j*2.1f,z+2.44f};
    float tone=.18f+.31f*rnd(k+j*731+l);
    flat(b,X*.401f,Y*.741f,tone,.107f,.22f,k);
    rod(b-Y*.662f,b+Y*.662f,.027f,.62f,false);
    flat({x+2.139f,b.y,z-1.809f+l*1.221f},Z*.451f,Y*.789f,tone*.689f,.159f,.18f,k);
   }
  }
  p.plane({-8,-.02f,-6},X*18,Z*16,lead(.447f));
  for(int i=0;i<18;i++){
   float z=-19+i*1.51f;
   rod({-3.04f,.02f,z},{-3.04f,.02f,z+.7f},.034f,.871f,false);
  }
 }
 void deck(){
  auto A=cage;
  block(A.o,A.x*1.48f,A.y*.088f,A.z*.496f,.154f,.74f);
  for(int i=0;i<19;i++){
   float x=-1.358f+i*.149f;
   flat(A(x,.092f,0),A.x*.069f,A.z*.479f,.43f,.81f,.71f,i);
   rod(A(x,.015f,.508f),A(x+.136f,.015f,.508f),.019f,.47f,false);
  }
  for(float s:{-1.f,1.f}){
   rod(A(-1.47f,-.1f,.481f*s),A(1.47f,-.1f,.481f*s),.023f,.56f);
   for(float v:{-1.f,1.f}){
    V a=A(1.377f*s,.054f,.423f*v),b=a+A.y*.921f;
    rod(a,b,.031f,.106f);rod(b,b-A.x*(s*2.754f),.022f,.16f);
    V anchor={1.36f*s,56,.93f+.407f*v};
    rod(b,anchor,.014f,.028f);
    rod(b+X*.043f,anchor+X*.043f,.0072f,.041f,false);
    for(int i=0;i<4;i++)rod(b+(anchor-b)*(.006f*i),b+(anchor-b)*(.006f*i+.001f),.021f,.12f,false);
   }
   V o=A(s*1.379f,.596f,.0f);
   rod(o-A.z*.449f,o+A.z*.449f,.019f,.23f);
   rod(o-A.z*.43f+A.y*.313f,o+A.z*.43f+A.y*.313f,.024f,.13f);
   block(o,A.x*.106f,A.y*.244f,A.z*.152f,.252f,.68f);
   p.disk(o+A.z*.156f,A.x*.103f,A.y*.105f,coal);
   p.rim(o+A.z*.159f,A.x*.092f,A.y*.092f,.023f,tin);
   for(int j=0;j<6;j++){
    V q=o+A.z*.171f;
    rod(q,q+.092f*(A.x*cosf(j*PI/3)+A.y*sinf(j*PI/3)),.0071f,.58f,false);
   }
   for(int j=0;j<3;j++){
    V b=A(s*(.4f+.39f*j),.113f,.476f);
    rod(b,b-A.x*.191f*s+A.y*.112f,.027f,.64f,false);
   }
  }
  // Hanging bucket responds later than the floor.
  V hook=A(.847f,.977f,.43f);
  Pose B=Pose{hook}.turn(X,-.119f-.65f*pulse(91,19,f)+.49f*pulse(121,13,f)).turn(Z,-.063f+.232f*sinf(.141f*f));
  V lip=B(0,-.297f,0),base=B(0,-.591f,0);
  seam(lip,base,.171f,.111f,.006f,.37f);p.disk(lip,B.x*.171f,B.z*.171f,coal);
  p.rim(lip,B.x*.174f,B.z*.174f,.016f,paper);
  p.rim(base,B.x*.111f,B.z*.111f,.016f,coal);
  for(float s:{-1.f,1.f})rod(hook,lip+B.x*.164f*s,.009f,.17f);
  p.rim(B(0,-.467f,0),B.x*.139f,B.z*.139f,.013f,graph);
  for(int j=0;j<31;j++){
   float t=(f-84-8*rnd(j+47))/24;
   if(t<=0||t>.512f)continue;
   V a=lip+B.z*.169f+B.x*sn(j*173)*.112f;
   V x=a+t*V(.371f*sn(8*j),.83f*rnd(j*184),.67f)-Y*(4.74f*t*t);
   if(x.y<height+.15f)continue;
   rod(x,x+Y*.032f,.007f,.91f,false);
  }
  rod(A(-.64f,.105f,-.342f),A(-.839f,.499f,-.389f),.024f,.71f);
 }
 void washer(){
  Pose A=cage;
  V hip=A(-.176f-.146f*brake,.966f-.129f*brake-.049f*look,-.04f);
  V neck=hip+A.y*.567f+A.x*(-.173f+.227f*look)+A.z*(-.114f+.294f*swing);
  V axis=unit(neck-hip),side=unit(cross(axis,A.z)),front=unit(cross(side,axis));
  for(float s:{-1.f,1.f}){
   V foot=A(-.188f+s*.293f,.188f,-.022f+.103f*s);
   V root=hip+side*s*.117f;
   V knee=solve(foot,root,.431f,.431f,A.x*s-A.z*.321f);
   seam(foot,knee,.066f,.081f,.023f,.192f);
   seam(knee,root,.089f,.108f,.018f,.236f);
   coat(knee,A.x*.096f,A.y*.11f,A.z*.097f,.288f,66);
   V toe=foot-A.x*.095f+A.z*.044f;
   coat(toe,A.x*.173f,A.y*.089f,A.z*.123f,.098f,41,.28f);
   block(toe-A.y*.058f,A.x*.166f,A.y*.026f,A.z*.107f,.064f);
   seam(foot,mix(foot,knee,.29f),.091f,.103f,.007f,.102f);
   for(int j=0;j<4;j++){
    V a=mix(foot,knee,.144f+.031f*j)+A.z*.086f;
    rod(a-A.x*.054f,a+A.x*.062f,.007f,.45f,false);
   }
   rod(foot-A.x*.151f-A.y*.077f,foot+A.x*.059f-A.y*.078f,.016f,.52f);
   rod(mix(knee,foot,.45f),mix(knee,foot,.51f),.093f,.841f);
   V g=knee+A.z*.092f;
   block(g,A.x*.071f,A.y*.081f,A.z*.021f,.191f,.073f);
   for(int i=0;i<4;i++){
    V u=g+A.y*(i*.031f-.045f)+A.z*.022f;
    rod(u-A.x*.052f,u+A.x*.051f,.006f,.33f);
   }
  }
  coat(hip,side*.204f,axis*.164f,front*.147f,.17f);
  seam(hip,neck,.179f,.172f,.051f,.339f);
  V sh=neck-axis*.103f;
  seam(neck-axis*.094f,neck+axis*.149f,.112f,.091f,-.013f,.57f);
  coat(sh,side*.248f,axis*.155f,front*.163f,.33f,7);
  p.rim(hip+axis*.075f,side*.207f,front*.199f,.038f,coal);
  for(float s:{-1.f,1.f}){
   p.arc(sh+side*.149f*s+axis*.085f+front*.144f,sh+front*.277f+side*.084f*s,hip+front*.246f+side*.139f*s,hip+front*.161f+side*.117f*s,.029f,paper,.13f);
   p.arc(sh-side*.149f*s+axis*.047f-front*.124f,sh-front*.259f-side*.111f*s,hip-front*.241f+side*.06f*s,hip-front*.171f+side*.159f*s,.023f,coal,.03f);
  }
  V buckle=hip+front*.226f+axis*.108f;
  block(buckle,side*.079f,axis*.047f,front*.025f,.788f);
  for(int i=0;i<4;i++){
   V a=buckle+axis*(.079f+.063f*i)-front*.013f;
   coat(a,side*.013f,axis*.013f,front*.014f,.83f,6,.111f);
  }
  rod(buckle+front*.021f-side*.046f,buckle+front*.021f+side*.046f,.005f,.079f,false);
  p.rim(neck-axis*.011f,side*.146f,front*.148f,.031f,paper);
  Pose H=Pose{neck+axis*.203f,side,axis,front}.turn(Y,-1.194f+.661f*look+.647f*swing).turn(X,-.163f-.199f*look-.204f*swing);
  coat(H.o,H.x*.139f,H.y*.184f,H.z*.143f,.72f,113,.172f);
  coat(H(0,-.046f,.156f),H.x*.048f,H.y*.052f,H.z*.053f,.77f);
  coat(H(0,.047f,-.073f),H.x*.157f,H.y*.137f,H.z*.133f,.089f);
  coat(H(0,.136f,-.023f),H.x*.163f,H.y*.134f,H.z*.188f,.37f);
  coat(H(0,.117f,.039f),H.x*.176f,H.y*.031f,H.z*.191f,.14f);
  p.rim(H(0,.138f,-.021f),H.x*.167f,H.z*.189f,.013f,paper);
  for(int j=0;j<6;j++){
   float x=-.117f+j*.046f;
   p.arc(H(x,.103f,.132f),H(x,.241f,.118f),H(x,.274f,.013f),H(x,.251f,-.052f),.0065f,coal);
  }
  for(float s:{-1.f,1.f}){
   V eye=H(s*.058f,.002f,.139f);
   p.egg(eye,H.x*.048f,H.y*.037f,H.z*.023f,paper);
   p.egg(eye-H.x*.013f-H.y*.008f+H.z*.019f,H.x*.019f,H.y*.021f,H.z*.01f,coal);
   rod(eye-H.x*.043f*s+H.y*.043f,eye+H.x*.046f*s+H.y*.073f,.012f,.03f,false);
   p.rim(eye+H.z*.017f,H.x*.055f,H.y*.049f,.0061f,coal);
   p.arc(eye-H.x*.005f+H.y*.022f+H.z*.023f,eye+H.x*.018f+H.z*.04f,eye+H.x*.042f+H.y*.017f+H.z*.021f,eye+H.x*.026f+H.z*.012f,.0047f,paper);
   rod(eye+H.x*.051f*s, H(.132f*s,.006f,-.014f),.005f,.092f);
   coat(H(s*.136f,-.034f,-.018f),H.x*.038f,H.y*.052f,H.z*.031f,.64f);
  }
  p.arc(H(-.061f,-.104f,.11f),H(0,-.074f,.158f),H(.037f,-.117f,.132f),H(.069f,-.108f,.1f),.01f,coal);
  for(float s:{-1.f,1.f}){
   p.arc(H(0,-.077f,.167f),H(.066f*s,-.068f,.168f),H(.096f*s,-.133f,.137f),H(.114f*s,-.106f,.109f),.019f,coal);
  }
  V a0=A(-.75f+.138f*sinf(.139f*f),1.437f+.179f*cosf(.139f*f),-.364f);
  V a=mix(a0,A(-.713f-.128f*brake,1.276f-.187f*brake,.22f),look);
  V b=A(.281f+.106f*brake,.972f,.413f);
  for(float s:{-1.f,1.f}){
   V u=sh+side*s*.176f,hand=s<0?a:b;
   V elbow=solve(u,hand,.341f,.364f,A.x*s-Y*.58f+A.z*.23f);
   seam(u,elbow,.086f,.064f,.028f,.26f);
   seam(elbow,hand,.078f,.046f,.024f,.467f);
   V dir=unit(hand-elbow),nx=unit(cross(dir,Y)),ny=cross(dir,nx);
   for(int j=0;j<4;j++)p.rim(mix(elbow,hand,.14f+.035f*j),nx*.087f,ny*.087f,.0041f,j%2?graph:tin);
   coat(elbow,A.x*.081f,A.y*.084f,A.z*.094f,.31f);
   rod(mix(hand,elbow,.16f),mix(hand,elbow,.24f),.069f,.91f);
   coat(hand,A.x*.072f,A.y*.069f,A.z*.061f,.479f,27,.09f);
   seam(mix(hand,elbow,.13f),hand,.055f,.057f,.001f,.185f);
   for(int j=0;j<4;j++){
    V q=hand+X*(j*.023f-.043f);
    p.arc(q+Z*.051f-Y*.023f,q+Z*.129f+Y*.061f,q+Y*.112f-Z*.021f,q-Z*.048f,.014f,lead(.77f));
   }
  }
  V head=a+A.y*.28f-A.z*(.198f-.045f*look)+A.x*(.043f-.269f*look);
  V edge=unit(A.x+A.y*(.254f*sinf(.14f*f)+look*.694f));
  rod(a,head,.016f,.67f);rod(head-edge*.22f,head+edge*.22f,.029f,.146f);
  rod(head-edge*.21f+Y*.03f,head+edge*.219f+Y*.03f,.008f,.93f,false);
 }
 void shoot(){
  height=42.5f-.149f*f+2.68f*ease(72,115,f);
  swing=ease(47,104,f)-.661f*ease(106,149,f);
  brake=pulse(78,12,f);look=ease(33,57,f);
  cage=Pose{{-.032f+.318f*swing,height,.719f+1.804f*swing}}.turn(X,.15f*sinf(.093f*f)*swing).turn(Z,-.058f*brake+.03f*sinf(f*.09f));
  float orbit=ease(5,143,f);
  V aim=cage(-.081f,1.014f,0);
  V eye=aim+V(-4.19f+7.941f*orbit,1.306f+2.342f*swing,4.16f+.63f*orbit);
  p.camera(eye,aim,29.48f+.39f*swing,-.046f-.101f*swing+.098f*orbit);
  city();facade();deck();washer();
  p.varnish(.026f);p.print(.139f,.117f,.008f,.68f);
 }
};
