namespace gallery {
const V gold=rgb(0xda9840),tile=rgb(0x264054),chalk=rgb(0xffdcad),verm=rgb(0xb93b33),door=rgb(0x37696b),blue=rgb(0x245777),dark=rgb(0x271924),lemon=rgb(0xffda66),rose=rgb(0xd99779);
float scale(float z){return control?1:.419f+.581f*sat((z+5)/9);}
float level(float z){return (4-z)*.113f;}
V base(float z){return {0,level(z),z};}
V point(float z,float x,float y){return base(z)+V{x,y,0}*scale(z);}
void arch(Stage& d,float z){
 float a=scale(z);
 for(int j:{-1,1}){
   float x=j*3.051f;
   d.box(WOOD,point(z,x,.336f),{.448f*a,.332f*a,.403f*a},rose);
   d.solid(CARVED,point(z,x,.561f),point(z,x,3.538f),.336f*a,chalk,.263f*a,18);
   for(int k=0;k<13;k++){
     float b=tau*k/13;
     V v{cosf(b),0,sinf(b)};
     d.bar(CARVED,point(z,x,.781f)+v*(.328f*a),point(z,x,3.118f)+v*(.27f*a),.033f*a,rose,6);
   }
   for(int i=0;i<7;i++){
     float y[]={.202f,.599f,.732f,3.114f,3.262f,3.331f,3.516f};
     float r[]={.438f,.426f,.367f,.331f,.335f,.428f,.481f};
     V q=point(z,x,y[i]);
     d.solid(i%2?MATTE:METAL,q-Y*(.053f*a),q+Y*(.071f*a),r[i]*a,i%2?rose:gold,-1,13);
   }
   d.box(CARVED,point(z,x,3.571f),{.536f*a,.119f*a,.487f*a},chalk);
 }
 auto curve=[&](float x,float r,float dz){return point(z,r*cosf(x),3.542f+r*sinf(x))+Z*(dz*a);};
 int n=17;
 for(int i=0;i<n;i++){
   float b=pi*(i+.008f)/n,e=pi*(i+.992f)/n;
   auto colour=i%2?rose:chalk;
   for(float offset:{-.317f,.317f})d.grid(MATTE,3,1,[&](float u,float v){
       V q=curve(mix(b,e,u),2.61f+.547f*v,offset);return Vertex{q,colour,q};});
   d.grid(MATTE,3,1,[&](float u,float v){
     V q=curve(mix(b,e,u),2.609f,.317f*(2*v-1));return Vertex{q,colour*.88f,q};});
   d.ell(METAL,curve((b+e)*.5f,2.88f,.319f),{.101f*a,.097f*a,.049f*a},gold,{},10);
 }
 for(float r:{2.631f,3.144f})d.tube(METAL,45,7,[&](float v){return curve(pi*v,r,.321f);},gold,.031f*a);
 for(int j:{-1,1}){
   V q=point(z,j*2.516f,2.386f);
   d.bar(METAL,point(z,j*3,2.1f),q,.048f*a,gold);
   d.solid(METAL,q-Y*.129f*a,q,.121f*a,gold,.184f*a,6);
   d.ell(BRIGHT,q+Y*.218f*a,{.166f*a,.287f*a,.166f*a},{388,231,116},{},12);
   d.solid(METAL,q+Y*.401f*a,q+Y*.617f*a,.221f*a,gold,.027f*a,8);
   for(int k=0;k<4;k++){
     V r=V{cosf(k*pi*.5f),0,sinf(k*pi*.5f)}*(.139f*a);
     d.bar(METAL,q+r,q+r+Y*(.467f*a),.017f*a,gold,5);
   }
 }
}
void hall(Stage& d){
 // The grid spacing follows the shortening bays. Keep the walking surface planar.
 for(int k=0;k<16;k++){
   float t=k/16.f,z0=mix(4.411f,-5.229f,t+.344f*t*(1-t));t=(k+1)/16.f;
   float z1=mix(4.411f,-5.229f,t+.344f*t*(1-t));
   for(int j=-5;j<5;j++)d.grid(SLATE,1,1,[&](float u,float v){
      float z=mix(z0,z1,v);
      V p=point(z,(u+j)*.661f,-.011f);return Vertex{p,(k+j)&1?chalk:tile,p};});
 }
 for(int k=0;k<8;k++){
   float u=k/7.f;
   float z=mix(4.f,-5.f,u+.298f*u*(1-u));
   arch(d,z);
 }
 for(int j:{-1,1})for(float x:{2.283f,2.378f}){
   d.grid(METAL,1,9,[&](float u,float v){
    V q=point(mix(-5.f,4.f,v),(x+u*.03f)*j,.002f);
    return Vertex{q,gold,q};});
 }
 d.grid(SLATE,84,35,[&](float u,float v){
   V q=point(4-9*v,3.273f*cosf(pi*u),3.559f+3.273f*sinf(pi*u));
   return Vertex{q,blue,q};});
 for(int k=0;k<15;k++){
   d.tube(METAL,20,7,[&](float u){
      float b=pi*(k+.5f)/15;
      return point(4-9*u,3.244f*cosf(b),3.561f+3.244f*sinf(b));},gold,.022f);
 }
 for(int j:{-1,1}){
   for(int k=0;k<35;k++){
     float z=4.01f-9.04f*k/34,x=j*3.16f,a=scale(z);
     V foot=point(z,x,.031f);
     d.box(WOOD,foot,{.126f*a,.068f*a,.143f*a},rose);
     d.loft(MATTE,10,10,[&](float u){
       float r=a*(.072f+.061f*pow4(sinf(u*pi))+.059f*pow8(1-u)+.063f*pow8(u));
       return Vertex{foot+Y*(a*.732f*u),chalk,gray(r)};},Z);
   }
   d.tube(WOOD,24,10,[&](float u){return point(4-u*9,3.16f*j,.781f);},rose,.111f,.048f);
   d.tube(METAL,24,9,[&](float u){return point(4-u*9,3.16f*j,.852f);},gold,.084f,.033f);
 }
 for(int j:{-1,1})for(int k=0;k<16;k++){
   V q{j*(6.446f+1.325f*rnd(k)),.251f,-7.39f+k*.85f};
   d.ell(CLOTH,q,{.732f,1.796f+.915f*rnd(k+34),.86f},mix(door,blue,rnd(k)),{},12,.169f);
   d.ell(CLOTH,q+Y*3.98f,{1.11f,.89f,1.316f},rgb(0xffcf94),{},11);
 }
}
void entry(Stage& d,float open){
 float r=scale(-5),w=2.392f*r,h=5.17f*r;
 V root=base(-5);
 for(int j:{-1,1}){
    V hinge=root+X*(j*w);
    M B=ry(j*(1.641f*open));
    auto P=[&](float x,float y,float z){return hinge+B*V{x*w*-j,y*h,z};};
    d.box(WOOD,hinge+X*(.529f*r*j)+Y*(h*.52f),{.524f*r,.531f*h,.131f*r},tile);
    d.box(CARVED,hinge+X*(.213f*r*j)+Y*(h*.5f)+Z*.148f*r,{.209f*r,.509f*h,.144f*r},rose);
    d.box(WOOD,P(.499f,.5f,0),{.5f*w,.499f*h,.078f*r},door,B);
    for(float x:{.092f,.921f})d.box(METAL,P(x,.499f,.101f*r),{.023f*w,.466f*h,.014f*r},gold,B);
    for(float y:{.046f,.362f,.941f})d.box(WOOD,P(.5f,y,.102f*r),{.409f*w,.018f*h,.021f*r},gold,B);
    for(float y:{.201f,.646f}){
      d.box(WOOD,P(.51f,y,.102f*r),{.297f*w,(y<.4f?.1f:.206f)*h,.021f*r},tile,B);
      d.box(METAL,P(.51f,y,.144f*r),{.143f*w,.137f*w,.028f*r},gold,B*rz(pi/4));
      d.ell(WOOD,P(.513f,y,.191f*r),gray(.094f*w),verm,B);
    }
    d.ring(METAL,P(.809f,.421f,.224f*r),B,.089f*w,.014f*w,gold);
    d.ell(METAL,P(.81f,.501f,.184f*r),gray(.043f*w),gold);
 }
 d.box(WOOD,root+Y*(h+.714f*r),{3.42f*r,.714f*r,.13f*r},tile);
 d.box(METAL,root+Y*h,{3.561f*r,.153f*r,.231f*r},gold);
 for(int k=0;k<15;k++)d.ell(METAL,root+V{.374f*(k-7),5.64f,.127f}*r,gray(.089f*r),gold,{},11);
 d.box(CLOTH,root+V{0,2,-4},{9,4,.021f},rgb(0x401d30));
 for(int k=0;k<6;k++){
    V q=root+V{0,.714f*k,-3.114f};
    d.box(WOOD,q,{6.13f,.053f,.339f},dark);
    d.box(METAL,q+Z*.349f,{6.1f,.023f,.029f},gold);
    for(int i=-26;i<27;i++){
      float x=i*.221f,h=.196f+.111f*rnd(k*72+i);
      V p=q+V{x,h+.051f,.171f};
      V c[]={verm,blue,door,rose,dark};
      d.box(WOOD,p,{.102f,h,.152f},c[(i+k*5+30)%5]);
      d.box(METAL,p+Y*(h-.111f),{.103f,.016f,.156f},gold);
    }
 }

}
void reader(Stage& d,float f){
 float lean=s(81,122,f),lift=bell((f-106)/9),blink=bell((f-132)/2.7f);
 V p=base(-5)+V{-.063f+.289f*lean,2.053f-.638f*lean+.124f*lift,-1.963f+.861f*lean};
 M H=ry(-.174f-.192f*lean)*rx(.072f+.245f*lean)*rz(.051f-.14f*lean);
 auto P=[&](float x,float y,float z){return p+H*V{x,y,z};};
 V skin=rgb(0xdc905d),moust=rgb(0x713422),bronze=rgb(0x592a21);
 V coat=base(-5)+V{.143f,-.42f,-1.641f+.289f*lean};
 d.ell(CLOTH,coat,{2.353f,1.372f,1.245f},blue,{},35);
 d.ell(WOOD,coat+V{0,.934f,.206f},{.623f,.842f,.558f},skin,H,32);
 for(int j:{-1,1}){
   d.lens(CLOTH,coat+V{.667f*j,1.284f,.341f},coat+V{.037f*j,.294f,1.171f},.381f,.178f,chalk,H.z,.446f,18);
   d.lens(CLOTH,coat+V{.038f*j,.721f,1.046f},coat+V{.651f*j,.836f,1.046f},.254f,.114f,verm,H.z,.432f,16,.611f);
 }
 d.ell(WOOD,coat+V{0,.766f,1.124f},gray(.158f),verm,H,21);
 d.globe(SKIN,51,33,[&](V q,float u,float v){
   V uv{q.x*1.417f*(1-.141f*q.y),q.y*1.443f,q.z*1.066f};return Vertex{p+H*uv,skin,uv};});
 for(int j:{-1,1}){
    for(int k=0;k<6;k++){
      float x=.611f+.114f*k;
      V a=P(j*x,1.047f-.072f*k,.411f-.048f*k),b=P(j*(x+.342f),.812f-.096f*k,.492f-.104f*k);
      d.lens(CLOTH,a,b,.278f,.197f,moust,H.z,.471f,12,-.53f);
    }
    V eye=P(j*.491f,.19f,.982f);
    M K=H*ry(.221f*j);
    float open=max(.023f,.791f+.209f*s(97,113,f)-.941f*blink);
    d.ell(MATTE,eye,{.314f,.326f*open,.211f*sqrtf(open)},chalk,K,32);
    V axis=norm(V{-.247f-j*.168f-.192f*s(110,120,f),-.118f-.253f*lean+.163f*s(131,141,f),1});
    M D=orient(axis);
    V iris=eye+axis*(.181f*sqrtf(open));
    if(open>.091f){
      d.ell(EYE,iris,{.154f,.182f*open,.064f},door,D,26);
      d.ell(EYE,iris+D.z*.049f,{.107f,.126f*open,.033f},dark,D,24);
      d.ell(BRIGHT,iris+D.z*.083f-D.x*.043f+D.y*.049f,gray(.026f),chalk,D,10);
    }
    d.tube(WOOD,21,8,[&](float v){return eye+K*V{.578f*(v-.5f),.043f+.307f*sinf(pi*v)*open,.169f-.09f*sq(2*v-1)};},moust,.029f,.014f);
    d.loft(CLOTH,20,13,[&](float u){
      V q=P(j*(.176f+.674f*u),.606f+.106f*sinf(pi*u)-.173f*(u-.5f)*lean,.938f-.233f*u);
      float w=.116f*powf(max(.001f,sinf(u*pi)),.611f);
      return Vertex{q,moust,{w,w*.771f,0}};});
    V g=P(.504f*j,.079f,1.396f);
    d.tube(BRIGHT,19,6,[&](float u){
      float b=pi*.416f+1.071f*u;return g+K*V{.407f*cosf(b),.405f*sinf(b),.029f};},{295,201,115},.009f,.003f);
    d.ring(WOOD,g,K,.441f,.047f,bronze,48);
    d.ring(METAL,g+K.z*.027f,K,.428f,.017f,gold,56);
    d.bar(WOOD,g+K.x*(.431f*j),P(1.322f*j,.379f,.311f),.033f,bronze);
    d.tube(METAL,15,6,[&](float u){float b=pi*.224f+.496f*u;return g+K*V{.391f*cosf(b),.391f*sinf(b),.047f};},chalk,.013f,.009f);
    d.ell(SKIN,P(.683f*j,-.317f,.879f),{.456f,.317f,.249f},rgb(0xe57f51),H*ry(j*.438f),22);
    d.loft(CLOTH,21,14,[&](float u){
      V q=bez(P(.049f*j,-.391f,1.009f),P(.283f*j,-.415f,1.431f),P(.561f*j,-.557f,1.151f),P(.83f*j,-.377f,.891f),u);
      float r=.178f*powf(max(.001f,sinf(u*pi)),.64f)*(1-.487f*u);
      return Vertex{q,moust,gray(r)};});
 }
 d.stroke(METAL,P(-.063f,.196f,1.429f),P(-.044f,.281f,1.474f),P(.044f,.281f,1.474f),P(.063f,.196f,1.429f),gold,.032f);
 d.ell(SKIN,P(0,-.12f,1.166f),{.246f,.284f,.317f},rgb(0xd86b49),H,29);
}
void porter(Stage& d,float f){
 float hand=s(78,102,f),peer=s(105,134,f);
 float time=clamp(f,0.f,91.f);
 auto travel=[&](float t){
   float u=sat(t/84);
   return V{-.438f+.116f*u,0,2.73f-6.19f*u};};
 V root=travel(time);
 float bob=.034f*abs(sinf(f*pi/6))*s(85,74,f);
 V p=root+Y*(level(root.z)+.529f+bob-.063f*peer);
 M B=ry(pi-.512f-.383f*hand)*rx(-.162f*peer);
 auto P=[&](float x,float y,float z){return p+B*V{x,y,z};};
 V skin=rgb(0xbf7346);
 for(int j:{-1,1}){
   float phase=time/12+(j>0?.5f:0),u=fmodf(phase,1);
   float t=time-u*12+2.81f,v=s(.454f,1,u);
   V foot=mix(travel(t),travel(t+12),v)-X*(.092f*j);
   foot.y=level(foot.z)+.057f+.099f*sinf(v*pi)*s(90,81,f);d.prints[j>0]=foot;
   V hip=P(j*.105f,.001f,0),knee=mix(hip,foot,.5f)+B.z*(.172f-.13f*s(.352f,.591f,len(hip-foot)));
   d.bar(CLOTH,hip,knee,.091f,tile,13,.074f);d.bar(CLOTH,knee,foot,.076f,tile,14,.054f);
   d.ell(CLOTH,knee,gray(.077f),tile,B,13);
   d.ell(WOOD,foot-Z*.043f,{.086f,.069f,.151f},dark,rx(.113f),15);
 }
 d.loft(CLOTH,18,22,[&](float u){
  return Vertex{P(0,-.076f+.663f*u,0),verm,{.216f+.041f*cosf(tau*u),.153f+.029f*sinf(u*14),0}};},B.z);
 for(float y:{.004f,.284f,.538f}){
  float u0=(y+.076f)/.663f;
  d.tube(METAL,35,6,[&](float u){return P((.217f+.041f*cosf(tau*u0))*cosf(u*tau),y,(.154f+.029f*sinf(u0*14))*sinf(u*tau));},gold,.013f);
 }
 V h=P(0,.732f,0);
 d.ell(WOOD,h,{.223f,.264f,.219f},skin,B,23);
 d.ell(CLOTH,h-B.z*.097f+B.y*.049f,{.221f,.218f,.161f},dark,B,27,.129f);
 for(int k=0;k<15;k++){
   float a=(k-7)*.283f;
   V q=h+B*V{.201f*sinf(a),.043f+.098f*abs(sinf(a)),-.174f*cosf(a)};
   d.ell(WOOD,q,{.055f,.09f+.043f*rnd(k),.064f},dark*1.51f,B*ry(-a)*rz(.31f*bipolar(k+1)),14,.097f);
 }
 d.ell(WOOD,h+B.z*.211f,{.063f,.054f,.069f},skin,B,16);
 d.solid(CLOTH,h+B.y*.191f,h+B.y*.362f,.239f,verm,.199f,25);
 d.solid(METAL,h+B.y*.232f,h+B.y*.253f,.231f,gold,.231f,25);
 d.ell(METAL,h+B.y*.362f,gray(.039f),gold,{},12);
 d.ring(METAL,h+B.y*.343f,B*rx(pi/2),.207f,.008f,gold,33,5);
 d.bar(WOOD,h+B*V{-.059f,-.078f,.204f},h+B*V{.059f,-.081f,.206f},.011f,dark);
 V parcel=P(0,.208f+.206f*hand,.442f);
 M Q=B*rx(-.099f*hand);
 d.box(WOOD,parcel,{.291f,.181f,.202f},rgb(0xe2ad56),Q);
 d.box(CLOTH,parcel,{.043f,.19f,.212f},verm,Q);
 d.box(CLOTH,parcel,{.302f,.19f,.028f},verm,Q);
 d.box(CLOTH,parcel,{.302f,.028f,.209f},verm,Q);
 for(int j:{-1,1})d.lens(CLOTH,parcel+Q.y*.214f,parcel+Q*V{.164f*j,.204f,.046f},.025f,.047f,verm,Q.y,.384f,7);
 for(int j:{-1,1}){
   d.ring(CLOTH,parcel+Q*V{.06f*j,.214f,0},Q*rz(.378f*j),.059f,.013f,verm,15);
   d.ell(WOOD,h+B*V{j*.212f,-.012f,.017f},{.046f,.071f,.044f},skin,B,13);
   d.ell(EYE,h+B*V{j*.086f,.041f,.202f},{.021f,.037f,.021f},dark,B,14);
   V shoulder=P(j*.212f,.461f,.012f),tip=parcel+Q*V{.28f*j,-.065f,.071f};
   V elbow=bez(shoulder,P(.461f*j,-.053f,.162f),tip,.491f);
   d.ell(METAL,shoulder,{.136f,.066f,.127f},gold,B,15);
   d.bar(CLOTH,shoulder,elbow,.08f,verm,13,.092f);
   d.ell(CLOTH,elbow,gray(.094f),verm,B,15);
   d.bar(CLOTH,elbow,tip,.093f,verm,13,.071f);
   d.ell(MATTE,tip,{.062f,.081f,.093f},chalk,B,15);
   for(int k=-1;k<=1;k++)d.ell(MATTE,tip+B*V{.035f*j,.024f*k,.047f},{.031f,.027f,.078f},chalk,B,12);
 }
}
void shoot(Stage& d){
 float f=d.frame,track=s(0,97,f),arc=s(65,141,f),opening=s(72,108,f);
 V eye{.063f+1.271f*arc,.913f+.679f*track+.412f*arc,7.367f-6.436f*track-2.351f*arc};
 V target{.094f-.376f*arc,1.453f+.631f*arc,-4.85f};
 d.view(eye,target,11.836f-4.273f*track-3.013f*arc,target,10);
 d.sun({-.941f,.489f,.241f},{0,2,-2},11.9f);
 d.ambient=.363f;d.fill=.171f;d.sky=rgb(0xaccbd7);d.ground=rgb(0xe59161);d.key={1.612f,1.216f,.863f};
 d.edge={.641f,.337f,.16f};d.keep=8.111f-6.65f*arc;d.bloom=.096f;d.vignette=.622f;d.exposure=1.046f;
 d.zenith=rgb(0x3b8089);d.horizon=rgb(0xffcc87);d.fogAmount=.319f;
 hall(d);entry(d,opening);reader(d,f);porter(d,f);
}
}
