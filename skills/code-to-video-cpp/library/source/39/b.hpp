namespace B{
const V wood=rgb(0x341e27),gold=rgb(0xd9a052),ebony=rgb(0x221723),red=rgb(0xc6371b),cream=rgb(0xf7dda7),jade=rgb(0x165865),silver=rgb(0xdcdece);
float cut(){return control?0.f:.963f;}
void carving(Prop p,V pos,V size,V c,M r={},int n=10){
 p.d.globe(BLACKWOOD,n,n-1,[&](V q,float a,float b){V x=q*size;x.z+=.125f*size.z*q.y;return Vertex{p(pos+r*x),c,x};},cut());
}
void slat(Prop p,V a,V b,float r0,float r1,V c){
 p.shape(BLACKWOOD,a,b,[&](float t){
   float r=mix(r0,r1,t)*(.861f+.139f*sn(pi*t));
   return Vertex{{},c,{r*1.086f,r,0}};
 },Z,5,7,cut());
}
struct Fight{
 Stage &d;float f,lock,hoist,thrust,brace,pace;
 Fight(Stage&d):d(d),f(d.frame){
  lock=s(14,36,f);pace=s(53,79,f);
  hoist=s(77,109,f)-.133f*s(109,124,f)+.096f*s(124,143,f);
  thrust=pulse(2,18,21,32,f);
  brace=bell(f,55,12)+bell(f,77,6)*.91f;
 }
 V crossing(){
  return {-.054f+.13f*sn(f*.22f)*(1-hoist)+.26f*hoist,1.253f+.105f*lock+.105f*sn(f*.15f)*lock+.649f*hoist-.175f*brace,.13f};
 }
 // The same point on both hooks owns the bind. Travel along each blade is independent.
 V blade(float k){
   bool low=k<0;
   float angle=low?.421f+.154f*brace+.354f*hoist:.417f-.236f*hoist;
   float theta=mix(1.021f+.225f*thrust,angle,lock);
   V a{-k*cs(theta),sn(theta),.0f};
   V cross=crossing()+V{k*.349f*(1-lock),(.237f+.117f*k)*(1-lock),k*.0165f+.244f};
   V b=norm(V{-a.y,a.x,0});
   float length=.939f;
   float u0=.686f+.069f*sn(f*.12f+k)+.069f*hoist;
   auto curve=[&](float u){
     float du=u-u0;
     float bend=k*(.041f*sq(2*u-1)-.198f*sq(s(.832f,1.f,u)));
     float at=k*(.041f*sq(2*u0-1)-.198f*sq(s(.832f,1.f,u0)));
     return cross+a*(du*length)+b*(bend-at);
   };
   d.grid(METAL,57,10,[&](float u,float v){
     V dir=norm(curve(u+.001f)-curve(u-.001f)),w=norm(V{-dir.y,dir.x,0});
     float r=(.046f+.016f*sn(pi*u))*(1-.891f*s(.88f,1,u));
     V p=curve(u)+w*r*cs(v*tau)+Z*(.017f*sn(v*tau));
     return Vertex{p,(cs(v*tau)*k>.535f?cream:silver),{u,v,0}};
   },false,true,.77f);
   V root=curve(0);
   Prop handle{d,root,orient(a)};
   handle.rod(METAL,{0,0,-.342f},{},.029f,gold);
   handle.ring(METAL,{},M{},.118f,.018f,gold);
   handle.egg(METAL,{0,0,0},{.097f,.097f,.026f},gold);
   handle.egg(METAL,{0,0,-.342f},{.046f,.046f,.051f},gold);
   for(int j=0;j<11;j++)handle.ring(THREAD,{0,0,-.03f*j},M{},.033f,.009f,j%2?red:ink(),12,5);
   V grip=root-.125f*a;
   for(int j=0;j<4;j++){
    V t=grip+a*((j-1.5f)*.037f);
    handle.d.ell(BLACKWOOD,t+Z*.043f,{.057f,.052f,.021f},wood,orient(a),10);
   }
   d.ell(BLACKWOOD,grip-Z*.033f,{.103f,.085f,.082f},ebony,orient(a),12);
   return grip;
 }
 V ink(){return ebony;}
 void mask(Prop h,float k){
    bool small=k<0;
    V tint=small?red:jade;
    carving(h,{0,0,-.019f},{.218f,.248f,.226f},wood,{},11);
    // Beaks, inlaid eye, cockscomb and trailing cheek blades.
    h.d.grid(BLACKWOOD,9,7,[&](float u,float t){
      float a=tau*u,r=(1-t*.977f);
      V q{.136f*cs(a)*r,.096f*sn(a)*r-.131f*t*t-.041f,.147f+t*(small?.291f:.446f)};
      return Vertex{h(q),sn(a)<-.09f?wood:gold,q};
    },true,false,cut());
    for(float s:{-1.f,1.f}){
      Prop e=h.sub({s*.154f,.031f,.123f},ry(s*.912f));
      carving(e,{0,0,0},{.092f,.109f,.036f},tint);
      e.egg(METAL,{0,0,.026f},{.06f,.051f,.022f},gold);
      e.egg(EYE,{-.011f*s,0,.046f},{.036f,.037f,.021f},ebony);
      slat(e,{-s*.091f,.039f,.057f},{s*.16f,.194f,-.013f},.037f,.006f,cream);
      for(int j=0;j<3;j++)
        slat(e,{s*.116f,.024f*j,-.069f},{s*(.193f+j*.023f),.14f*j-.141f,-.256f},.047f,.003f,j==1?gold:tint);
    }
    for(int i=0;i<4;i++){
      float a=i*.067f;
      carving(h,{0,.212f-.011f*i,.083f-a},{.054f,.107f+.025f*i,.102f},tint,rx(-.4f-.14f*i),9);
    }
    h.ring(METAL,{0,.164f,0},rx(pi/2),.197f,.022f,gold,22,6);
 }
 void robe(Prop p,float k,float height){
   V tint=k<0?red:jade;
   int panel=14;
   p.d.grid(BLACKWOOD,panel,16,[&](float u,float v){
     float a=tau*u,w=cue(v,{{0,.423f},{.156f,.387f},{.617f,.194f},{.917f,.297f},{1,.231f}});
     w*=1+.069f*cs(7*a+.76f*v);
     V q{sn(a)*w,height*(v-1),cs(a)*w*.761f-.048f*v+.093f*(1-v)*sn(3*a+.089f*f)};
     V col=v<.084f||v>.87f?tint:abs(sn(a))>.92f?wood*1.41f:wood;
     if(abs(v-.629f)<.051f)col=gold;
     return Vertex{p(q),col,q};
   },true,false,cut());
   // Curving gilt lapels follow the tapered trunk.
   for(float s:{-1.f,1.f}){
     p.pipe(METAL,[&](float u){return V{s*(.221f-.238f*sn(pi*u)),height*(u-1),.249f-.099f*u+.066f*sn(u*8)};},.011f,gold,28,6);
     p.pipe(BLACKWOOD,[&](float u){return V{s*(.191f-.25f*sn(pi*u)),height*(u-1),.218f-.085f*u+.061f*sn(u*8)};},.036f,tint,28,7);
   }
   for(int j=0;j<4;j++)p.egg(METAL,{.03f,-height*(.14f+.055f*j),.166f},{.028f,.026f,.028f},gold,{},10);
 }
 void performer(float k){
    bool small=k<0;
    V tint=small?red:jade;
    float stride=.214f*pace*(small?1:0);
    float launch=small?0:.432f*hoist;
    float flutter=sn(f*.31f)*hoist;
    float rootX=k*(1.279f-.133f*lock-.076f*thrust)+stride+(small?0:.097f*hoist);
    V pos{rootX,(small?1.116f:1.503f)+launch-.142f*brace+.058f*sn(.126f*f)+.061f*hoist,small?.042f:-.123f};
    float tilt=k*(.077f+.096f*brace+.11f*thrust)-.091f*hoist;
    Prop p{d,pos,rz(tilt)*ry(-k*1.083f)};
    robe(p,k,small?.872f:1.186f);
    // The master rod disappears below the lip of the stage.
    d.bar(METAL,pos-Y*.182f,V{rootX+.24f*k,-1.4f,-.27f},.028f,wood);
    slat(p,{0,-.23f,0},{0,.197f,.019f},.139f,.109f,wood);
    Prop h=p.sub({0,.243f,.059f},ry(-k*(.21f-.137f*sn(.14f*f)))*rx(small?-.15f-.23f*hoist:.085f+.095f*hoist+.109f*flutter));
    mask(h,k);
    V grip=blade(k);
    for(float s:{-1.f,1.f}){
      float step=(small?pulse(53,67,67,78,f)*.136f:0.f)+pulse(12,23,23,35,f)*.084f;
      bool lead=s==k;
      float dx=lead?-.19f*k:.193f*k;
      float place=k*1.279f+dx+(lead?(-k*.163f*lock+stride*1.217f):0.f);
      if(!small)place+=hoist*(.09f+.082f*flutter*k);
      V foot{place,.083f+launch+(lead?step:0.f)+.116f*hoist*(small?0:(lead?.68f*flutter:1.f)),pos.z+s*.126f};
      V hip=p.at(.17f*s,small?-.573f:-.891f,0);
      V knee=lk(hip,foot,.322f,.36f,p.R.z);
      Prop w{d};
      slat(w,hip,knee,.116f,.088f,ebony);slat(w,knee,foot,.092f,.051f,tint);
      Prop boot{d,foot,ry(-1.23f*k)*rx((small?.126f*step:.492f*hoist*(1+.36f*flutter*s)))};
      carving(boot,{0,.018f,.05f},{.103f,.089f,.193f},wood);
      slat(boot,{0,.01f,.19f},{0,.083f,.247f},.052f,.019f,gold);
      boot.egg(METAL,{0,.004f,.046f},{.109f,.019f,.19f},gold,{},12);
      V shoulder=p.at(.245f*s,-.108f,0);
      V wrist=lead?grip:p.at(.371f*s,-.36f+.128f*hoist+.18f*sn(.152f*f),-.35f-.286f*lock);
      if(!lead){
        carving(w,wrist,{.079f,.073f,.103f},ebony);
        for(int j=0;j<3;j++)slat(w,wrist+Z*(j*.036f),wrist+p.R.z*(-.138f-.023f*j)+Z*(j*.036f),.021f,.012f,wood);
      }
      V hint=-Y+k*X*.33f+Z*(lead?.543f:-.382f);
      V elbow=lk(shoulder,wrist,.419f,.443f,hint);
      slat(w,shoulder,elbow,.137f,.09f,wood);
      slat(w,mix(shoulder,elbow,.65f),mix(shoulder,elbow,.771f),.139f,.107f,tint);
      slat(w,elbow,wrist,.112f,.063f,tint);slat(w,mix(elbow,wrist,.67f),mix(elbow,wrist,.768f),.092f,.081f,gold);
      d.ell(METAL,elbow,{.094f,.092f,.091f},gold,{},14);
      d.ring(METAL,elbow+Z*.073f,M{},.046f,.014f,wood,16,6);
      d.ell(BLACKWOOD,elbow+Z*.086f,{.023f,.022f,.012f},ebony,{},11);
      V base{wrist.x+k*(.838f+.137f*sn(f*.068f+s)), -1.017f, lead?.872f:-.382f};
      d.bar(METAL,wrist,base,.015f,lead?gold:wood);
      d.ring(METAL,wrist,orient(base-wrist),.061f,.015f,gold,12,6);
    }
 }
};
void boards(Stage&d){
 for(int i=-6;i<=6;i++){
   Prop p{d,{i*.668f,-.077f,0},{}};
   d.grid(WOOD,7,24,[&](float u,float v){
      V q{(u-.5f)*.659f,.076f+sn(pi*u)*.006f,-2.6f+v*5.f};
      return Vertex{p(q),mix(rgb(0xb96934),rgb(0x904325),rnd(i+7)),V{q.x,q.z,.2f*q.x}};
   });
   d.bar(MATTE,p.at(.331f,.073f,-2.6f),p.at(.331f,.073f,2.41f),.008f,wood,6);
   for(float z:{-.832f,.941f})p.egg(METAL,{.227f,.071f,z},{.023f,.014f,.023f},wood,{},9);
 }
 // A hand-cut sun in a lacquered proscenium. The silhouettes behind it are carved reeds.
 tile(d,MATTE,{-10,-3,-4.64f},{10,-3,-4.64f},{10,7,-4.64f},{-10,7,-4.64f},rgb(0xe7b873));
 d.ell(LAMP,{.159f,1.621f,-4.28f},{1.959f,1.959f,.223f},rgb(0xe34d26),{},96);
 for(float k:{-1.f,1.f}){
   for(int j=0;j<6;j++){
     float x=k*(1.69f+j*.427f),z=-3.36f+.071f*j;
     V a{x,-.3f,z},b{x+k*.799f*bipolar(j+3),4.4f,z};
     V col=j%2?rgb(0x703527):rgb(0x433129);
     d.bar(BLACKWOOD,a,b,.071f,col);
     for(int l=0;l<6;l++){
       V c=mix(a,b,.156f*l+.09f);
       d.ell(METAL,c,{.084f,.023f,.083f},gold,{},12);
       for(int m=0;m<4;m++){
         V e=c+V{k*(-.608f+.17f*m),.13f*sn(m*4.f+l),.34f*cs(j+m)};
         d.loft(BLACKWOOD,7,4,[&](float u){return Vertex{mix(c,e,u)+Y*sn(u*pi)*.099f,col,{.041f*sn(pi*u),.012f,0}};},Z,.73f);
       }
     }
   }
 }
}
void shoot(Stage&d){
 float f=d.frame,lift=s(70,111,f),lock=s(0,38,f);
 V target{.06f+.165f*lift,1.186f+.228f*lift,0};
 d.view(target+V{-.714f+1.561f*s(10,142,f),-.39f+.458f*lift,6.814f},target,4.922f-.465f*lock+.895f*lift,target,14,-.036f+.047f*lock);
 d.keep=.814f;d.sun({-.815f,.994f,.734f},target,6.528f);
 d.edge={1.659f,.793f,.29f};d.key={1.08f,.89f,.709f};d.sky=rgb(0x7ed2dc);d.ground=rgb(0xf69868);d.fill=.142f;d.ambient=.32f;
 d.fogColour=rgb(0xf7562c);d.fogAmount=.212f;d.fogStart=1.2f;d.fogEnd=5;d.bloom=.067f;
 boards(d);Fight b(d);b.performer(-1);b.performer(1);
}
}
