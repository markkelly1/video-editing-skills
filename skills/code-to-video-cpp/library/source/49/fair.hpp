namespace fair {
using cabinet::silver;
const V cream=rgb(0xffedc2),red=rgb(0xbc3942),royal=rgb(0x114858),umber=rgb(0x572f2c),ink=rgb(0x261826),teeth=rgb(0xffefcd),gold=rgb(0xebaa33);
// Depth and pigment share the same carved features. Every point is measured in
// projected coordinates on its own face of the louvre.
struct Cut{float h;V c;};
Cut carve(float x,float y,int side){
 bool shock=side>0;
 float u=abs(x);
 float h=.024f;
 V c=mix(rgb(0x2b756b),royal,s(.0f,2.5f,u));
 auto stain=[&](float t,V b,float a){c=mix(c,b,t);h+=a*t;};
 auto oval=[&](float a,float b,float rx,float ry){return sq((x-a)/rx)+sq((y-b)/ry);};
 auto mark=[](float t){return s(1.09f,.89f,t);};
 auto hair=[&](float a,float b,float l){
   float radius=sq((u-a)/l)+sq((y-b)/l);
   float halo=s(1.11f,.79f,radius);
   float line=s(.47f,.1f,abs(sinf(radius*7+atan2f(y-b,u-a))));
   stain(halo,mix(ink,rgb(0x85362b),.42f+.39f*line),.079f-.041f*sat(radius)+.024f*line);
 };
 float head=oval(0,.03f,1.651f,1.894f);
 float frame=abs(head-1.51f);
 if(frame<.161f)stain(s(.113f,.072f,frame),gold,.051f);
 if(head>1.7f&&u>1.74f){
  float star=abs(frac(y*.748f)-.5f)+abs(frac((u-.31f)*.929f)-.5f);
  stain(s(.216f,.147f,star),gold,.071f);
  stain(s(.072f,.021f,star),red,-.021f);
 }
 for(int i=0;i<6;i++)hair(1.312f+.328f*cosf(.911f*(i-2.7f)),1.221f-.457f*i,.398f);
 float ear=sq((u-1.563f)/.362f)+sq((y+.119f)/.471f);
 stain(mark(ear),rgb(0xe97e51),.07f);stain(mark(ear*1.86f),red,-.044f);
 float face=mark(head);
 float light=sat(1-head);
 stain(face,mix(rgb(0xd36341),rgb(0xffc177),sqrtf(light)),.091f*light+.015f);
 // Faceted broad chin and cheeks.
 float chin=oval(0,-1.363f,.912f,.533f);
 stain(mark(chin),rgb(0xe48754),.037f*(1-sat(chin)));
 float cheek=sq((u-1.029f)/.557f)+sq((y+.322f)/.501f);
 stain(mark(cheek)*.94f,rgb(0xf06048),.126f*(1-sat(cheek)));
 for(int i=-1;i<=1;i++)stain(mark(sq((u-1.106f-i*.108f)/.041f)+sq((y+.289f-.041f*(i==0))/.048f)),umber,.012f);
 float dx=u-.669f;
 float ey=shock?.312f:.233f,px=dx/.494f;
 float socket=sq(px)+sq((y-ey)/.537f);
 stain(mark(socket),rgb(0xc05733),-.064f*(1-sat(socket)));
 if(shock){
   float iris=sq(dx/.403f)+sq((y-.351f)/.498f);
   stain(mark(iris*1.045f),ink,.07f);
   stain(mark(iris*1.31f),cream,.094f*(1-sat(iris)));
   float q=oval(copysignf(.628f,x)+.086f,.214f,.152f,.221f);
   stain(mark(q),royal,.027f);
   stain(mark(q*1.61f),ink,.023f);
   stain(mark(oval(copysignf(.628f,x)+.048f,.296f,.044f,.062f)),cream,.016f);
   if(u>1.172f&&u<1.473f){
     float tear=sq((u-1.307f)/.071f)+sq((y-.289f)/.192f);
     stain(mark(tear),rgb(0x57c6cf),.081f);
   }
 }else{
   float line=.186f-.157f*px*px;
   stain(mark(sq(px)+sq((y-line)/.097f)),ink,.062f);
   stain(mark(sq(px)+sq((y-line-.138f)/.05f)),rgb(0xffdc97),.047f);
   stain(mark(sq(dx/.47f)+sq((y+.012f+.11f*px*px)/.042f)),umber,-.016f);
 }
 float brow=(shock?1.016f-.326f*dx:.664f)-.201f*px*px;
 stain(mark(sq(dx/.548f)+sq((y-brow)/.121f)),umber,.111f);
 for(int k=0;k<3;k++){
   float crease=(shock?1.102f:.907f)+.136f*k-.055f*x*x;
   stain(mark(sq(x/.626f)+sq((y-crease)/.033f)),rgb(0xb65c3d),-.021f);
 }
 // Hollow mouth and individually bevelled enamel.
 float width=shock?.684f:1.091f;
 float mid=shock?-1.046f-.198f*x*x:-1.162f+.348f*x*x;
 float ht=shock?.463f:.55f;
 float mouth=sq(x/width)+sq((y-mid)/ht);
 stain(mark(mouth*.817f),red,.086f);
 stain(mark(mouth),ink,-.197f);
 if(mouth<1.16f){
   float tongue=oval(0,mid-.449f,width*.632f,.271f);
   stain(mark(tongue)*mark(mouth),rgb(0xd64c45),.091f);
   float spacing=shock?.227f:.281f;
   float arc=mid+ht*sqrtf(max(.01f,1-sq(x/width)));
   float tooth=pow4((frac(x/spacing)-.5f)*2.13f)+pow4((y-arc+.117f)/.189f);
   float bulge=sat(1-tooth);
   stain(mark(tooth)*mark(mouth),x<-.263f&&x>-.543f?gold:teeth,.122f+.063f*bulge);
   if(shock)stain(mark(pow4((frac(x/spacing)-.5f)*2.149f)+pow4((y-(2*mid-arc+.066f))/.121f))*mark(mouth),teeth,.157f);
 }
 // Twisted moustache and proud bridge.
 float moust=-.346f+.108f*u-.151f*sinf(u*pi*.857f)+.217f*pow4(u*.81f);
 float mw=(.161f-.084f*u)*s(1.373f,1.144f,u);
 float m=s(mw+.026f,mw-.016f,abs(y-moust))*s(1.326f,1.274f,u);
 float curl=.5f+.5f*cosf(59*(y-moust)+6*x);
 stain(m,mix(ink,umber,curl),.136f+.036f*curl);
 float bridge=oval(0,.171f,.204f,.643f);
 stain(mark(bridge),rgb(0xf19d52),.105f*(1-sat(bridge)));
 float nose=oval(0,-.124f,.421f,.364f);
 stain(mark(nose),mix(rgb(0xec4a39),rgb(0xff9761),s(1,0,nose)),.122f+.194f*sqrtf(sat(1-nose)));
 stain(mark(oval(.087f,.012f,.169f,.061f)),rgb(0xffcd8f),.024f);
 stain(mark(sq((u-.212f)/.094f)+sq((y+.294f)/.055f)),umber,-.056f);
 // A crown of turned curls below a gilt rim.
 for(int i=0;i<5;i++)hair(.027f+.354f*i,1.65f-.126f*i+.142f*sin(.941f*i),.296f);
 if(y>1.664f&&u<1.483f){
   float band=1.714f+.186f*sinf(pi*(u+.317f)*1.62f);
   float crown=s(1.393f,1.346f,u)*s(band-.019f,band+.021f,y);
   stain(crown,gold,.139f);
   stain(crown*mark(sq((u-.597f)/.161f)+sq((y-1.919f)/.148f)),red,.063f);
 }
 return {h,c};
}
void palings(Stage& d){
 const float pitch=.419f;
 for(int k=-10;k<=10;k++){
   float x=k*pitch,upper=4.661f+.039f*bipolar(k+8);
   for(int j:{-1,1}){

     constexpr int nu=12,nv=138;
     auto base=[&](float u,float v){
       return V{x+u*j*pitch*.498f,.213f+v*(upper-.213f)-.122f*u,.251f*(1-u)+.011f};
     };
     array<V,(nu+1)*(nv+1)> relief,work;
     for(int iy=0;iy<=nv;iy++)for(int ix=0;ix<=nu;ix++){
       V q=base(float(ix)/nu,float(iy)/nv);
       float proj=.673f*q.x,off=.74f*(q.z-.131f);
       float l=carve(proj+off,q.y-2.341f,-1).h,r=carve(proj-off,q.y-2.341f,1).h;
       relief[iy*(nu+1)+ix]=V{(r-l)/1.534f,0,(r+l-.137f)/1.282f}*.463f;
     }
     // Round off splinters but keep different silhouettes at the peak and valley.
     for(int axis:{1,nu+1,1,nu+1,1}){
       for(int iy=0;iy<=nv;iy++)for(int ix=0;ix<=nu;ix++){
         int index=iy*(nu+1)+ix;
         bool end=axis==1?(ix==0||ix==nu):(iy==0||iy==nv);
         work[index]=end?relief[index]:(relief[index-axis]+relief[index]*2+relief[index+axis])*.25f;
       }
       relief.swap(work);
     }
     auto panel=[&](float u,float v){
       V uv=base(u,v);
       int ix=int(u*nu+.5f),iy=int(v*nv+.5f);
       V p=uv+relief[iy*(nu+1)+ix];
       float sx=.673f*p.x-.74f*j*(p.z-.131f);
       Cut q=carve(sx,p.y-2.341f,j);
       float l=s(.003f,.094f,u)*s(.997f,.911f,u);
       V colour=mix(rgb(0xb37b42),q.c,.863f+.137f*l);
       return Vertex{control?uv:p,colour,uv};};
     d.grid(CARVED,nu,nv,panel,false,false,.22f);
     d.grid(WOOD,nu,1,[&](float u,float v){
       auto q=panel(u,1);return Vertex{mix(q.p,q.uv-Z*.032f,v),gold*.66f,q.uv};});
   }
   d.box(WOOD,{x,2.333f,-.244f},{pitch*.481f,2.219f,.147f},umber);
   d.ell(METAL,{x,.292f,.289f},gray(.039f),gold,{},9);
   d.ell(METAL,{x,4.409f,.358f},gray(.032f),gold,{},9);
 }
}
void barber(Stage& d,float f){
 float lean=s(114,139,f);
 auto walk=[&](float a){
    float u=s(57,97,a),v=s(85,124,a);
    return V{5.107f-2.27f*v,.535f,-1.516f+2.512f*u};};
 V center=walk(f)+Y*(.026f*abs(sinf((f-57)*pi/5))*pulse(56,63,118,124,f));
 M B=ry(-.061f-.94f*s(76,95,f)+1.442f*lean)*rz(.12f*lean);
 V skin=rgb(0xca7041),shirt=rgb(0xddecdf),hair=rgb(0x4e3330),blue=rgb(0x196173);
 auto P=[&](float x,float y,float z){return center+B*V{x,y,z};};
 for(int j:{-1,1}){
   float phase=(f-57)/10+(j>0?.5f:0);
   float swing=s(.45f,1.f,frac(phase)),time=f-10*frac(phase)+2.25f;
   auto plant=[&](float t0){return walk(t0)+ry(-.051f-1.113f*s(76,95,t0)+1.631f*s(110,122,t0))*X*(j*.095f);};
   V foot=mix(plant(time),plant(time+10),swing);
   foot.y=.067f+.081f*pulse(56,63,119,124,f)*sinf(swing*pi);
   V hip=P(j*.091f,.056f,0),knee=mix(foot,hip,.5f)+B*V{0,-.052f,.086f};
   d.lens(CLOTH,hip,knee,.094f,.078f,blue,B.z,.371f);
   d.bar(CLOTH,knee,foot,.062f,blue,10);
   M footR=ry(-.051f-1.113f*s(76,95,f)+1.631f*s(110,122,f));d.ell(WOOD,foot+footR.z*.031f,{.088f,.069f,.139f},ink,footR,16);
 }
 d.globe(CLOTH,25,16,[&](V q,float u,float v){V a{q.x*(.254f-.069f*q.y),q.y*.431f,q.z*.179f};
  return Vertex{P(0,.171f,0)+B*a,shirt,a};});
 for(int i=0;i<4;i++)d.ell(MATTE,P(.052f,.13f+.093f*i,.178f),gray(.019f),gold,{},11);
 V head=P(.021f,.671f,.047f);
 M H=B*rx(-.141f-.083f*lean);
 d.ell(WOOD,head,{.208f,.236f,.211f},skin,H,24);
 d.ell(CLOTH,head+H.y*.163f-H.z*.071f,{.229f,.143f,.211f},hair,H,18,.083f);
 d.ell(WOOD,head-H.y*.092f+H.z*.152f,{.138f,.114f,.078f},skin,H,18);
 d.stroke(MATTE,head+H*V{-.087f,-.102f,.215f},head+H*V{-.056f,-.158f,.241f},head+H*V{.059f,-.158f,.24f},head+H*V{.09f,-.104f,.213f},ink,.009f);
 for(int e:{-1,1}){
  d.lens(WOOD,head+H*V{e*.011f,-.047f,.235f},head+H*V{e*.128f,-.083f,.221f},.029f,.047f,hair,H.z,.56f,9);
  d.lens(CLOTH,P(e*.053f,.483f,.151f),P(e*.123f,.261f,.141f),.082f,.034f,blue,B.z,.74f,8);
 }
 d.ell(WOOD,head+H.z*.216f,{.064f,.056f,.092f},skin,H);
 d.ring(MATTE,head+H.y*.167f,H*rx(pi/2),.212f,.021f,ink,22);
 d.ell(METAL,head+H.y*.211f+H.z*.161f,{.081f,.081f,.029f},silver,H,18);
 d.ell(MATTE,head+H.y*.211f+H.z*.192f,{.019f,.019f,.006f},ink,H,10);
 V grip=P(-.546f,.342f+.133f*lean,.319f);
 for(int j:{-1,1}){
   V eye=head+H*V{.086f*j,.047f,.186f};
   d.ell(EYE,eye,{.028f,.035f,.029f},ink,H,14);
   d.ring(WOOD,eye+H.z*.046f,H,.071f,.007f,gold,20,6);
   d.ell(WOOD,head+H.x*(.195f*j),{.049f,.061f,.044f},skin,H,11);
   V shoulder=P(j*.143f,.431f,.018f),hand=j<0?grip:P(.301f,.079f,.212f);
   d.loft(CLOTH,13,12,[&](float v){
     return Vertex{bez(shoulder,P(.379f*j,.06f,.117f),hand,v),shirt,gray(.092f-.026f*v)};});
   d.ell(WOOD,hand,{.079f,.088f,.068f},skin,B,13);
 }
 M T=rz(.671f-.131f*lean)*ry(.74f);
 for(int j:{-1,1}){
   auto L=[&](float x,float y,float z=0){return grip+T*V{x,y,z};};
   d.stroke(METAL,L(j*.096f,-.231f),L(-j*.041f,.138f),L(0,.106f),L(0,.331f),silver,.028f,.026f);
   d.stroke(METAL,L(0,.309f),L(j*.152f,.397f),L(j*.163f,.561f),L(j*(.084f-.068f*lean),.613f),silver,.043f,.017f);
   d.ell(METAL,L(0,.325f),gray(.053f),gold,T,13);
 }
}
void display(Stage& d){
 float f=d.frame,k=s(18,111,f),mid=sin(k*pi);
 V aim{.351f*k,2.311f-.132f*k,.066f};
 float yaw=-.841f+1.681f*k;
 d.view(aim+ry(yaw)*V{0,.451f,31.816f},aim,9.684f+.414f*mid-.434f*s(111,141,f),aim,19,.012f*mid);
 d.sun({-.166f,1.18f,.672f},{0,2,0},10.73f);
 d.zenith=rgb(0x346c7b);d.horizon=rgb(0xffdda1);d.edge={.36f,.172f,.043f};
 d.ambient=.361f;d.fill=.234f;d.key={1.264f,1.023f,.876f};d.fogColour=rgb(0xe9ae78);d.fogStart=2.3f;d.fogAmount=.761f;d.keep=3.631f;d.vignette=.441f;
 d.box(WOOD,{0,-.142f,0},{16,.142f,16},rgb(0x985536));
 for(int i=-16;i<=16;i++)d.box(WOOD,{0,.005f,.327f*i},{11,.013f,.157f},rgb(0xc27843)*(.761f+.121f*bipolar(i+94)));
 for(int i=0;i<20;i++){
   V p{1.311f*i-13,.019f,-4.63f};
   d.bar(WOOD,p,p+Y*5.491f,.291f,umber,9,.211f);
   for(int j=0;j<6;j++)d.ell(CLOTH,p+V{bipolar(i*9+j),2.941f+2.488f*rnd(i*13+j),.611f*bipolar(i+j*34)},{1.296f,1.414f,1.041f},mix(royal,rgb(0x597a45),rnd(i+j)),{},11,.211f);
 }
 for(int j:{-1,1}){
   V p{4.616f*j,0,-.161f};
   d.box(WOOD,p+Y*2.364f,{.142f,2.367f,.197f},red);
   for(float y:{.113f,4.632f,4.791f})d.box(WOOD,p+Y*y,{.219f,.071f,.261f},gold);
   d.ell(METAL,p+Y*5.013f,gray(.226f),gold,{},16);
   for(int i=0;i<6;i++){
     V q{j*(5.69f+i*.462f),.026f,-.621f};
     d.box(WOOD,q+Y*1.138f,{.212f,1.148f,.151f},i%2?umber:royal);
     d.solid(WOOD,q+Y*2.275f,q+Y*2.642f,.236f,red,.007f,4);
   }
   for(int i=0;i<7;i++){
     V q=p+X*(.47f*i*j);
     d.bar(WOOD,q+Y*4.41f,q+X*(j*.47f)+Y*4.41f,.022f,umber);
     d.ell(BRIGHT,q+Y*4.282f,gray(.099f),{338,171,52},{},11);
   }
 }
 palings(d);barber(d,f);
}
}
