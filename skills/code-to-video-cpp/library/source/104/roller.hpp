#pragma once
// Rolling between parallel tangents. The wheel centre and moving plate integrate different support distances.
namespace reuleaux {
constexpr float W=1.325f, radius=.577350269f*W,fillet=.089f*W;
constexpr int ICE=129,CITRUS=130,FIZZ=131,CRYSTAL=132,DRINK=133,BRASSLIP=134,JUICE=135,MARBLE=136,LEAF=137;
V umber=rgb(0x29171b),walnut=rgb(0x79311a),plum=rgb(0x45121d),brass=rgb(0xe0a957),cream=rgb(0xf9dd93),jade=rgb(0x06725d),onyx=rgb(0x09171b),red=rgb(0xc92921),lemon=rgb(0xffb61b);
V apex(int i){return xy(pi*.5f+i*tau/3)*radius;}
V tangent(V normal,bool bypass){
   V p=apex(0);
   for(int i=0;i<3;i++){
      V x=apex(i);
      if(!bypass&&dot(normal,x)<-.5f*W)return x+W*normal;
      if(dot(normal,x)>dot(normal,p))p=x;
   }
   return bypass?p*(1-2*fillet/W)+fillet*normal:p;
}
struct Rolling{
 float angle,x,deck,y,h;
 V topPoint,foot;
 static float phase(float f){return 2.581f-.03619f*f;}
 static V contact(float a,V axis,bool bypass){M R=rz(a);return R*tangent(R.inv(axis),bypass);}
 Rolling(float f,bool bypass=control,float shift=0){
   angle=phase(f)+shift;
   foot=contact(angle,-Y,bypass);topPoint=contact(angle,Y,bypass);
   y=-foot.y;h=y+topPoint.y;
   double a0=phase(71.5f)+shift,step=(a0-angle)/2048.;
   double u=0,v=0;
   for(int i=0;i<2048;i++){
      float a=a0-step*(i+.5);
      u+=step*(-contact(a,-Y,bypass).y);
      v+=step*(contact(a,Y,bypass).y-contact(a,-Y,bypass).y);
   }
   x=float(u);deck=float(v);
 }
};
V paint(Stage& d,int m,V p,V n,V eye,V col,V uv,int x,int y,float z){
  V R=reflect(-eye,n);
  float nv=sat(dot(n,eye)),f=pow4(1-nv);
  V key=strip(R,d.sky,d.ground,.026f);
  if(m==ICE){
     float g=pow4(sat(.5f+.5f*R.y));
     V q=mix(rgb(0x458678),rgb(0xc1e396),sat(.391f+.333f*R.y+.211f*noise2(uv.x*31,uv.y*52)));
     return q+key*.318f+v(81,104,119)*(g+.43f*f);
  }
  if(m==CRYSTAL){
     V slope=d.cam.axes.inv(n-eye*nv);
     float lens=d.w*.009f;
     V pane=d.sample(x*.5f-.25f-slope.x*lens,y*.5f-.25f+slope.y*lens);
     float ray=.6f*s(.051f,.013f,abs(R.x+.761f))*s(.69f,.41f,abs(R.y))+.49f*s(.041f,.013f,abs(R.x-.38f));
     float top=s(.197f,1.472f,uv.y);
     float col=s(.107f,.14f,uv.y)*s(1.47f,1.412f,uv.y);
     V glaze=mix(rgb(0x116646),rgb(0xa4d154),top);
     V body=mix(pane,mix(pane*v(.61f,1.021f,.81f),glaze,.341f),col);
     float wet=pow8(sat(1-abs(uv.y-1.44f)*6));
     return body+v(58,83,49)*wet+key*(.109f+.614f*f)+rgb(0xfffae3)*(ray*.632f+.531f*pow8(1-nv));
  }
  if(m==FIZZ){
     return mix(rgb(0x5e933a),rgb(0xe6ffb1),sat(.391f+.43f*n.y))+key*(.45f+.87f*f);
  }
  if(m==DRINK||m==JUICE){
     float k=sat(uv.y/1.45f);
     V q=mix(rgb(0x04361f),rgb(0x76b958),k);
     float scatter=.39f*sat(dot(n,d.lamp))+.134f*noise2(uv.x*5,uv.y*3);
     if(m==JUICE){
       V r=d.cam.axes.inv(n-eye*nv);
       V pane=d.sample(.5f*x-.25f-r.x*d.w*.018f,.5f*y-.25f+r.y*d.w*.018f);
       q=mix(pane*v(.55f,.97f,.371f),q,.406f);
     }
     return q*(.93f+scatter)+key*(.09f+.34f*f)+rgb(0xfff07c)*(.14f*sq(k));
  }
  if(m==CITRUS){
     float r=mag(v(uv.x,uv.y));
     float t=atan2f(uv.y,uv.x)/tau*10;
     float grain=noise2(uv.x*71,uv.y*73);
     float pulp=noise2(t*11,r*31);
     float line=s(.101f,.018f,abs(frac(t)-.5f))*s(.02f,.11f,r);
     V base=mix(rgb(0xff9714),rgb(0xffe845),.46f+.33f*pulp+.12f*grain);
     base=mix(base,rgb(0xfff7b7),max(line,s(.333f,.351f,r)));
     base=mix(base,rgb(0xf2920d),s(.374f,.381f,r));
     base=mix(rgb(0xfff2be),base,s(.034f,.054f,r));
     return base*(.971f+.13f*grain+.189f*sat(n.y))+key*.081f;
  }
  if(m==LEAF){
     float t=uv.x,r=uv.y;
     return mix(rgb(0x226326),rgb(0x96ce4c),.3f+.184f*cosf((t-.161f*abs(r))*pi*12)+.39f*s(.14f,.03f,abs(r)))*(.86f+.32f*n.y);
  }
  if(m==MARBLE){
     float k=noise2(p.x*.75f,p.z*1.33f),fine=noise2(p.x*2.71f,p.z*5.3f);
     float line=bell((k+fine*.167f+.041f*noise2(p.x*16,p.z*29)-.07f)*17);
     V q=mix(rgb(0x061c23),rgb(0x225749),sat(.416f+.581f*k+.191f*fine));
     return q+v(103,111,78)*line+key*.068f;
  }
  return col;
}
void bar(Rig g){
 g.box(WALL,v(0,2.1f,-6.66f),v(37,13,.4f),rgb(0x0d2124));
 for(int j=-9;j<=9;j++){
   float x=1.237f*j;
   g.box(WALL,v(x,2.291f,-5.786f),v(1.216f,6.171f,.3f),rgb(j%3==0?0x29152a:0x0a2c2d));
   g.rod(BRASS,v(x-.578f,-1,-5.471f),v(x-.578f,6,-5.471f),.043f,brass,8);
   for(int k=0;k<3;k++){
     float b=.571f+k*1.731f;
     g.box(WALL,v(x,b,-4.73f),v(1.243f,.198f,.94f),walnut);
     g.box(LIGHT,v(x,b+.063f,-4.223f),v(1.207f,.027f,.046f),rgb(0xd08136));
     for(int i=0;i<4;i++){
       float y=.75f+.41f*rnd(i+j*11+k*331);
       V o=v(x-.414f+i*.262f,b+.1f,-4.732f+.23f*bipolar(i*783+k*31+j));
       V c=mix(rgb(0x1a5434),rgb(0x90221e),rnd(i*29+j*71+k*101));
       g.lathe(WALL,o,{{.081f,0},{.111f,.04f},{.111f,.57f*y},{.074f,.68f*y},{.039f,.731f*y},{.038f,.96f*y}},c,8);
       g.rod(WALL,o+Y*(.942f*y),o+Y*y,.044f,brass,8);
       g.rod(WALL,o+Y*(.143f*y),o+Y*(.377f*y),.114f,rnd(k*371+j*771+i)>.68f?cream:walnut,8);
     }
   }
 }
 for(int j=-5;j<=5;j++){
   float x=2.632f*j;
   V o=v(x,3.331f+.167f*sin(j),-3.47f);
   g.rod(WALL,o,o+Y*4,.022f,umber);
   g.lathe(BRASS,o,{{.062f,.242f},{.131f,.137f},{.171f,0},{.394f,-.166f},{.451f,-.246f}},brass,26);
   g.orb(NEON,o-Y*.322f,gray(.271f),tint(0xffac54,1.363f),17);
   for(int i=0;i<3;i++)g.sweep(BRASS,o-Y*(.294f+i*.091f),X,Z,.34f-.019f*i,.022f,brass,24,6);
 }
 g.box(MARBLE,v(0,-.519f,-1.44f),v(32,.49f,6.533f),jade);
 // Slim stationary running surface with countersunk fixings and alternating dark and light veneers.
 g.box(WOOD,v(0,-.166f),v(14.33f,.248f,1.996f),walnut,.034f);
 g.box(PLATE,v(0,-.041f),v(14.389f,.082f,1.983f),brass,.014f);
 g.box(PAINT,v(0,-.161f,1),v(14.332f,.044f,.024f),cream);
 for(int i=-17;i<=17;i++){
   float x=.433f*i;
   g.cyl(PLATE,v(x,-.163f,1.03f),v(x,-.163f,1.047f),.062f,brass,14);
   g.box(MATTE,v(x,-.163f,1.052f),v(.068f,.014f,.007f),umber,0,rz(.342f*i));
 }
}
vector<V> circle(){
  vector<V> path;
  constexpr int n=47;
  for(int k=0;k<3;k++)for(int j=0;j<=n;j++){
    float a=pi*.5f+tau*k/3;
    float u=float(j)/n;
    if(control)path.push_back(apex(k)*(1-2*fillet/W)+fillet*xy(a+(u-.5f)*tau/3));
    else path.push_back(apex((k+2)%3)+W*xy(a+pi/3+(u-.5f)*pi/3));
  }
  return path;
}
void wheel(Rig r,int index,float phase){
   V color=index==1?red:index==0?jade:rgb(0xec8815);
   vector<V> curve=circle();
   int n=curve.size();
   // Start each circular arc exactly at the previous arc's vertex.
   auto swept=[&](float radius,float a,float z,float b,int mat,V c){
     r.d.grid(mat,n,1,[&](float u,float t){
       int i=int(u*n+.5f)%n;
       V q=curve[i]*mix(radius,a,t)+Z*mix(z,b,t);
       return Vertex{r(q),c,q};
     },true);
   };
   swept(1,1,-.718f,.718f,WOOD,walnut);
   for(int j=-3;j<=3;j++){
     if(abs(j)==3)swept(1.001f,1.001f,j*.22f-.021f,j*.22f+.023f,PLATE,brass);
     else swept(1.001f,1.001f,j*.22f-.003f,j*.22f+.003f,MATTE,umber);
   }
   for(int side:{-1,1}){
     Rig g=r.at(Z*(side*.718f));
     float depth=side*.718f;
     swept(1,.967f,depth,depth+.027f*side,BRASS,brass);
     swept(.967f,.874f,depth+.027f*side,depth+.028f*side,PAINT,onyx);
     swept(.874f,.856f,depth+.028f*side,depth+.029f*side,MATTE,cream);
     swept(.856f,.001f,depth+.031f*side,depth+.031f*side,PAINT,color);
     // Repeating chamfered triangular badge follows the material axle.
     for(int k=0;k<3;k++){
       V a=apex(k)*.671f+Z*(.047f*side),b=apex(k+1)*.671f+Z*(.047f*side);
       g.beam(MATTE,a,b,.028f,.016f,cream,Z,.006f);
       g.cyl(BRASS,apex(k)*.699f+Z*(.038f*side),apex(k)*.699f+Z*(.072f*side),.069f,brass,18);
       g.rod(GRAPHITE,apex(k)*.699f+Z*(.072f*side),apex(k)*.699f+Z*(.079f*side),.032f,onyx,6);
       for(int i=0;i<6;i++){
         V c=mix(apex(k)*.68f,apex(k+1)*.68f,.168f+i*.132f);
         g.rod(MATTE,c+Z*(.041f*side),c+Z*(.062f*side),.009f,cream,6);
       }
     }
     g.cyl(GRAPHITE,Z*(.041f*side),Z*(.067f*side),.204f,onyx,38);
     g.sweep(BRASS,Z*(.068f*side),X,Y,.202f,.019f,brass,36);
     g.cyl(BRASS,Z*(.067f*side),Z*(.132f*side),.14f,brass,32,-1,true,.018f);
     g.cyl(GRAPHITE,Z*(.131f*side),Z*(.156f*side),.081f,onyx,6);
     g.cyl(NEON,Z*(.153f*side),Z*(.164f*side),.039f,tint(0xffeca1,1.24f),20);
     g.rod(PLATE,Z*side*.169f,apex(0)*.194f+Z*side*.169f,.012f,cream,8);
   }
}
void platter(Rig g){
 g.box(WOOD,v(0,.117f),v(7.51f,.229f,1.776f),walnut,.047f);
 g.box(PLATE,v(0,.028f),v(7.512f,.056f,1.812f),brass,.018f);
 g.box(PAINT,v(0,.218f),v(7.528f,.083f,1.836f),jade,.021f);
 for(float z:{-.887f,.887f}){
   g.rod(BRASS,v(-3.721f,.227f,z),v(3.721f,.227f,z),.034f,brass);
   g.rod(BRASS,v(-3.721f,.103f,z),v(3.721f,.103f,z),.013f,brass);
 }
 for(int k:{-1,1}){
   V a=v(k*3.52f,.246f,-.537f),b=v(k*3.52f,.246f,.537f);
   for(V x:{a,b})g.rod(BRASS,x,x+Y*.199f,.032f,brass);
   g.cyl(BRASS,a+Y*.194f,b+Y*.194f,.043f,brass,20);
   g.rod(WOOD,a+Y*.194f+Z*.122f,b+Y*.194f-Z*.122f,.064f,umber,17);
 }
 for(int i=0;i<2;i++)g.cyl(PLATE,Y*(.257f+i*.029f),Y*(.286f+i*.029f),.769f-.041f*i,i?onyx:brass,68);
}
void garnish(Rig b,float f){
 // A mint sprig, cut lemon, striped straw and three floating pieces of ice.
 Rig slice=b.at(v(-.57f,1.529f,.032f),ry(.324f)*rz(.25f));
 slice.cyl(CITRUS,-Z*.052f,Z*.052f,.394f,lemon,67,-1,true,.01f);
 slice.sweep(EDGE,Z*.04f,X,Y,.388f,.018f,lemon);
 for(int i=0;i<3;i++){
    Rig k=b.at(v(.225f,1.363f,.079f),ry(.867f+i*1.53f)*rz(.672f+.521f*i));
    k.d.grid(LEAF,35,8,[&](float u,float w){
      float y=.086f*sinf(pi*u)+.021f*abs(2*w-1);
      V p=v(.621f*u,y,.174f*(2*w-1)*sin(pi*u)*(1+.053f*sin(34*pi*u)));
      return Vertex{k(p),jade,v(u,w*2-1)};
    });
    k.hose(MATTE,16,6,[&](float u){return v(.61f*u,.094f*sinf(pi*u));},.009f,cream);
 }
 V lo=v(.121f,1.064f,.292f),hi=v(.874f,2.024f,.303f);
 b.cyl(PAINT,lo,hi,.037f,cream,14);
 for(int i=0;i<10;i++){
    float u=.1f*i;
    b.cyl(PAINT,mix(lo,hi,u),mix(lo,hi,u+.046f),.038f,red,14);
 }
 b.cyl(GRAPHITE,hi,hi+norm(hi-lo)*.003f,.026f,onyx,12);
 for(int i=0;i<4;i++){
    V c=xz(i*1.571f+.542f)*.291f+Y*(1.385f+.011f*sin(.184f*f+i));
    b.box(ICE,c,v(.309f,.255f,.268f),cream,.047f,ry(i+.437f)*rz(.24f+.11f*i+.037f*sinf(f*.097f)));
 }
}
void mixdrink(Rig b,float f){
 b.lathe(PLATE,O,{{.452f,0},{.482f,.038f},{.464f,.091f},{.422f,.109f},{0,.109f}},rgb(0x829f97),66);
 b.sweep(STEEL,Y*.129f,X,Z,.457f,.031f,cream,67);
 b.sweep(PLATE,Y*1.497f,X,Z,.607f,.016f,cream,77);
 b.sweep(NEON,Y*1.516f,X,Z,.608f,.006f,tint(0xffdc99,1.21f),77);
 b.d.grid(DRINK,42,6,[&](float u,float t){
   float y=.086f+t*1.354f;
   V p=xz(-pi*u)*(.406f+.09f*y)+Y*y;
   return Vertex{b(p),jade,p};
 });
 b.d.grid(DRINK,66,4,[&](float u,float t){
   V p=xz(tau*u)*(.573f*t)+Y*(1.42f+.028f*pow4(t));
   return Vertex{b(p),jade,p};
 },true);
 for(int i=0;i<14;i++){
   float u=.272f+.28f*(i/3);
   V c=xz(2.034f*i+f*.0027f)*(.222f+.046f*rnd(74*i+18))+Y*(u+.017f*sin(.13f*f+i));
   b.box(ICE,c,v(.312f,.276f,.264f),cream,.036f,ry(i+.421f)*rz(.18f+.141f*i+.027f*sinf(f*.097f)));
 }
 b.hose(MATTE,24,9,[&](float u){return mix(v(-.132f,.129f,-.166f),v(.323f,1.46f,.273f),u);},.032f,cream);

 garnish(b,f);
 for(int i=0;i<151;i++){
   float u=frac(rnd(i*911+4)+f*(.0067f+.0019f*rnd(i*49+7)));
   float a=pi*rnd(i*33+71)+.015f*sinf(.101f*f+i);
   float y=.206f+u*1.203f;
   float r=.0041f+.0234f*sq(rnd(171*i+29));
   V p=xz(a)*(.421f+.105f*y)+Y*y;
   b.orb(FIZZ,p,gray(r*max(.001f,pulse(0,.19f,.81f,1,u))),cream,7);
 }
 pane(b.d);
 b.d.grid(CRYSTAL,80,9,[&](float u,float t){
   float y=.046f+t*1.456f;
   V p=xz(pi*u)*(.445f+.111f*y)+Y*y;
   return Vertex{b(p),cream,p};
 });
}
}
void roller(Stage& d){
 using namespace reuleaux;
 float f=d.frame;
 Rolling a(f),tracker(f,false);
 float u=f/143.f;
 V target=v(.69f*tracker.deck+.31f*tracker.x,1.777f,.01f);
 V eye=target+v(2.811f-5.621f*u,1.662f+.194f*s(0,143,f),12.311f);
 d.view(eye,target,8.436f-.451f*sin(pi*u),v(tracker.deck,1.769f,.611f),51,0);
 d.keep=.731f;d.sun(v(-.612f,.876f,.771f),target,10);
 d.sky=rgb(0xb4e0da);d.ground=rgb(0xef9955);d.fogColour=rgb(0x28221f);
 d.key={1.11f,.827f,.638f};d.ambient=.313f;d.fill=.138f;d.edge={.55f,.767f,.653f};
 d.grain=1.673f;d.fogStart=.721f;d.fogEnd=11;d.fogAmount=.44f;
 d.bloom=.084f;d.vignette=.497f;d.softness=.077f;d.exposure=.967f;d.aoStrength=1.12f;
 d.method=paint;
 Rig g{d};
 bar(g);
 // A sixty-degree lead swaps upper and lower support functions. Both shapes
 // retain the same total span, so every axle drives the tray at the same speed.
 Rolling middle(f,control,pi/3);
 for(int j=0;j<3;j++){
   const auto& roller=j==1?middle:a;
   wheel(g.at(v(roller.x+(j-1)*1.694f,roller.y),rz(roller.angle)),j,roller.angle);
 }
 Rig base=g.at(v(a.deck,a.h));
 platter(base);mixdrink(base.at(Y*.318f),f);
}
