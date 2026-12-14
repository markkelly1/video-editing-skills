// Needle ridges, outcrops and fruit tree all share the same camera and sun.
namespace wind {
float ridge(int i,float x){
 float k=i*7.71f;
 float rough=.59f*noise2(x*.54f,k+3.7f)+.21f*noise2(x*1.51f,k+5)+.12f*noise2(x*3.34f,k+6.25f)
           +.075f*noise2(x*8.5f,k+.4f);
 float w=x+.13f*rough;
 auto peak=[&](float c,float l,float r,float h){return h-max((w-c)*r,(c-w)*l);};
 if(i==0) return 5.9f+2*abs(sinf(x*.57f))+.63f*sinf(x*1.7f)+1.61f*rough;
 if(i==1) return max({peak(-10,1.23f,.66f,7.9f),peak(-3.55f,1.6f,.72f,8.46f),peak(-.73f,1.17f,1.69f,10.63f),peak(.51f,.71f,1.78f,8.41f),peak(3.92f,1.2f,.81f,5.77f),peak(14.7f,.83f,1.43f,6.8f),peak(19.67f,.75f,.42f,8.9f),3.08f+1.26f*sinf(.61f*x)})+rough;
 if(i==2) return 1.15f+max(-1.f,abs(x-5.2f)*.37f-1.04f)+1.08f*sinf(w*1.15f-.51f)+.92f*rough;
 if(i==3) return -2.14f+max(-1.f,abs(x-4.32f)*.43f-.8f)+.55f*sinf(.94f*w+1.4f)+rough*.47f;
 return -3.69f+.38f*max(0.f,abs(x-2.f)-1.5f)+.67f*cosf(w*.94f)+.35f*rough;
}
void mountains(Stage&d){
 for(int i=0;i<=4;i++){
    float z0[]={-39,-22,-15,-10,-5.3f},r[]={35,23,20,17,14};
    float depth[]={10,8,5,5,3.1f};
    int nu=i==1?412:222;
    d.grid(i<2?PEAK:VALLEY,nu,i==1?44:18,[&](float u,float v){
      float x0=(u*2-1)*r[i]+3.f,base=ridge(i,x0);
      float fall=v*(i<=1?19:11);
      float snow=noise2(x0*2.4f+i,v*6+12);
      float side=noise2(x0*1.32f+v*.87f,2.67f+v*3+i);
      float fold=.62f*noise2(x0*.45f,16.2f+v*2)+side*.59f+.244f*snow+.123f*noise2(x0*4,v*9);
      float drift=(i==1?.26f*sinf(.52f*x0+.53f):.16f)*fall+.241f*fold+.15f*noise2(v*7,x0+i*36);
      float low=s(0,.17f,v);
      V p={x0+(i==1?.076f:.04f)*fall+drift*low,base-fall+low*(.42f*side+.137f*snow),
           z0[i]+depth[i]*v+(1.35f+low*.25f)*fold+.51f*sinf(x0*1.6f+i)};
      float cream=clamp(.77f-3.22f*v+.43f*snow+.62f*side,0.f,1.f);
      V c=i==0?rgb(0x95b4c4):i==1?rgb(0x36597c):i==2?rgb(0x285771):i==3?rgb(0x23546b):rgb(0x173951);
      return Vertex{p,c,{cream,fold,float(i)}};
    });
    if(i<2)continue;
    for(int j=0;j<197;j++){
      int seed=457*i+451*j;
      float x=(rnd(seed+3)*2-1)*r[i]+3.f;
      float k=.28f+.73f*rnd(seed+8);
      float h=(i<=3?.72f:1.04f)*k*(.79f+.5f*sinf(13*x));
      V p={x,ridge(i,x)-.26f,z0[i]+.1f};
      V c=i==3?rgb(0x245167):rgb(0x1a4255);
      d.grid(PINE,7,7,[&](float u,float v){
        float rad=(1-v)*(.167f+.15f*noise2(u*19+seed,v*9));
        V q={cosf(u*tau)*rad+.116f*v*v,v,sinf(u*tau)*rad};
        return Vertex{p+q*h,c,q};
      },true);
    }
 }
}
float sod(float x,float z){
 return -.657f-.189f*(x+2.62f)-.083f*sq(x+2.45f)-.14f*z*z+.165f*noise2(x*1.6f,z*2)+.04f*noise2(x*7,z*6);
}
void ledge(Stage&d){
 if(d.frame>103)return;
 float f=d.frame;
 d.grid(STONE,101,78,[&](float u,float v){
   float x=-5+8*u,z=5*v-2.5f;
   V p{x,sod(x,z)-.03f,z};
   return Vertex{p,mix(rgb(0x284251),rgb(0x88733e),.61f+.43f*noise2(3*x,z)),p};
 });
 for(int i=0;i<138;i++){
    uint32_t seed=61*i+6;
    float x=-5+7*rnd(seed),z=3.8f*bipolar(seed+2)*.6f;
    V p={x,sod(x,z)-.055f,z};
    float size=.044f+.337f*sq(rnd(seed+3));
    d.globe(STONE,10,7,[&](V q,float u,float v){
      V a=q*V{1.35f,.77f,1.f}*size*(1+.34f*noise(q*2.31f));
      return Vertex{p+rz(.15f-.49f*rnd(seed+1))*a,mix(rgb(0x24324a),rgb(0x85735e),.52f+.38f*q.y+.11f*q.z),a};
    });
 }
 for(int i=0;i<680;i++){
   uint32_t seed=23*i+1023;
   float x=-4.2f+6.6f*rnd(seed),z=2.37f*bipolar(seed+3);
   V p{x,sod(x,z)-.07f,z};
   float gust=.27f*sin(.14f*f-x*1.8f)+.19f*windload(f);
   float h=(.24f+.39f*rnd(seed+5))*(1+.39f*noise2(x,z));
   float bend=.27f+.68f*rnd(seed+7)+gust;
   V top=p+V{h*bend,h*(.8f-.27f*bend),.14f*bipolar(seed+9)};
   V c=mix(rgb(0x587552),rgb(0xf9b640),rnd(seed+6));
   d.tube(BLADE,4,4,[&](float t){return bez(p,p+Y*h*.71f,top,t);},c,.014f,.001f);
   if(i%5==0){
     M m=aimY(top-(p+Y*h*.61f));
     d.ell(BLADE,top,{.022f,.091f,.021f},i%2?gold:pale,m,7);
   }
 }
}
void leaf(Stage& d,V p,M m,V c,float scale,int seed){
 d.grid(LEAVES,4,9,[&](float u,float v){
   float a=2*u-1,g=sinf(v*pi);
   V q={a*.059f*g*(1.19f-.36f*v),.207f*v,.054f*g-.032f*abs(a)*g+.034f*v*v*sinf(seed)};
   return Vertex{p+m*q*scale,c*(.91f+.18f*u),q};
 });
}
void rowan(Stage&d){
 if(d.frame>103)return;
 float f=d.frame,k=windload(f);V root{-3.23f,-1.23f,.09f},p=fork(f);
 V dark=rgb(0x422835),amber=rgb(0x996444);
 auto limb=[&](V a,V b,V c,V e,float r,float tip,int seed){
   d.loft(BARK,24,10,[&](float u){
     float taper=mix(r,tip,u)*(1+.073f*sinf(37*u+seed)+.021f*cosf(56*u-seed));
     V q=bez(a,b,c,e,u)+V{.154f,.143f,.13f}*(r*sinf(pi*u)*noise2(u*7,seed));
     return Vertex{q,mix(dark,amber,.35f+.29f*noise2(seed,u*25)),gray(taper)};
   });
 };
 V joint{-2.83f+.105f*k,.122f,.19f},ramp{-1.984f+.194f*k,.198f+.01f*k,.12f};
 limb(root,root+V{.1f,.91f,.29f},joint+V{-.5f,-.31f,.19f},joint,.219f,.124f,1);
 limb(joint,joint+V{.21f,.11f,.0f},ramp+V{-.24f,-.10f,0},ramp,.126f,.068f,2);
 limb(ramp,ramp+V{.15f,.07f,0},p-V{.21f,.12f,.06f},p,.069f,.041f,3);
 d.tube(BARK,22,9,[&](float u){return prong(f,u);},dark,.042f,.009f);
 limb(p,p+V{-.14f,.18f,-.05f},p+V{-.1f,.36f,.02f},p+V{-.012f,.48f+.1f*k,-.02f},.04f,.008f,46);
 for(int row=0; row<12;row++){
    int seed=row*273+1;bool high=row<7;
    V h=high?joint:mix(root,joint,.22f+.048f*(row-7));
    V e=high?h+V{.34f+1.13f*rnd(seed+3)+.26f*k, .72f+.98f*rnd(seed+4)-.20f*k,.67f*bipolar(seed+8)}:
        h+V{.58f+1.02f*rnd(seed+3)+.26f*k,.03f+.09f*(row-7)-.2f*k,.67f*bipolar(seed+8)};
    if(row==0)e=h+V{-.279f+.14f*k,1.628f,-.14f};
    if(row>=7)h=bez(root,root+V{.1f,.91f,.29f},joint+V{-.5f,-.31f,.19f},joint,.22f+.048f*(row-7));
    V b=h+V{-.24f,.42f,-.081f},c=e+V{-.59f,-.128f,.0f};
    limb(h,b,c,e,high?.077f:.052f,.006f,seed+4);
    for(int j=0;j<6;j++){
      seed+=17;
      V a=bez(h,b,c,e,.4f+j*.12f);
      V q=a+V{.16f+.32f*rnd(seed+2)+.04f*k,.35f*bipolar(seed+4),.21f*bipolar(seed+7)};
      d.tube(BARK,6,5,[&](float u){return bez(a,(a+q)*.5f+Y*.084f,q,u);},dark,.019f,.001f);
      for(int i=0;i<8;i++){
        float t=.28f+.09f*i;
        V n=bez(a,(a+q)*.5f+Y*.084f,q,t);
        int idx=seed+i*47;
        float billow=.17f*sinf(f*.34f+i+.4f*n.x)+.42f*k;
        M m=rz(-1.15f-.75f*bipolar(idx)-billow)*ry(1.33f*bipolar(idx+3)+.43f*sinf(f*.22f+i));
        V col=mix(rgb(0x9a4524),rgb(0xfebd3e),rnd(idx+2));if(i%5==0)col=rgb(0xcd4622);
        leaf(d,n,m,col,.58f+.86f*rnd(idx+1),idx);
      }
    }
 }
 // A few surviving berries follow the recoil of the bough.
 V sprig=p+V{-.012f,.48f+.10f*k,-.02f};
 for(int i=0;i<6;i++){
   M r=rz(-.89f+.80f*sinf(3.9f*i)+.18f*cosf(.29f*f+i)-k*.52f)*rx(.24f*i);
   leaf(d,sprig,r,i%2?rgb(0xe9772a):gold,1.04f,i*91);
   if(i<4)d.ell(KNOT,sprig+r.y*.066f+Z*.07f,gray(.035f),rose,{},9);
 }
}
void petals(Stage&d){
 float f=d.frame;
 for(int i=0;i<40;i++){
   uint32_t seed=77+1079*i;
   float when=28.f+34.f*rnd(seed+1);
   float t=(f-when)/24.f;
   if(t<0)continue;
   float drift=3.7f+3.23f*rnd(seed+2);
   V p={-3.58f+.56f*rnd(seed+3),-.12f+1.51f*rnd(seed+4),-1.9f+3.92f*rnd(seed+5)};
   p+=V{drift*t,.85f*t+.56f*sinf(t*3.6f+i)+1.03f*t*bipolar(seed+6),-1.4f*t+.64f*sinf(t*6+i)};
   leaf(d,p,rz(f*.152f+i)*ry(f*.26f+i)*rx(i+.08f*f),
      i%3?gold:rgb(0xf6933e),(.18f+.54f*rnd(seed+7))*s(0,.11f,t),seed);
 }
}
}
