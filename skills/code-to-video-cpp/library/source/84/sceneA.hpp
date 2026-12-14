// 84a | A living span under a moving load.
namespace Chasm {
enum { CUTICLE=M01,EYELET,LEGS,REED,BACK,LICHEN,ROOT };
float timing;
void glaze(Stage&g,Skin&f){
 if(f.m==CUTICLE||f.m==EYELET||f.m==LEGS){
   V d=reflect(-f.e,f.n);
   float gleam=pow4(sat(dot(d,norm(V{-.28f,.74f,.39f}))));
   float stripe=s(.34f,.04f,abs(d.y-.39f))*s(.16f,.71f,d.x);
   float ridge=pow4(1-f.nv);
   f.glow=V{1,.72f,.37f}*(gleam*136+44*stripe+76*ridge);
   f.glow+=V{.51f,.76f,.83f}*(32*sq(sat(d.z)));
   f.c=f.c*(.94f+.084f*noise(f.uv*54));f.sp=.29f;f.rough=.22f;
   f.sh=.17f+.83f*f.sh;f.wrap=.23f;
   if(f.m==EYELET)f.glow+=V{1,.97f,.67f}*(167*s(.22f,.031f,len2(d-norm(V{-.36f,.42f,.86f}))));
 }
 if(f.m==REED){
   float u=f.uv.x,v=f.uv.y,shade=g.shade(f.p,g.lamp);
   float fibre=noise2(29*u,187*v),patch=noise2(u*7,v*5);
   float edge=abs(v),grain=noise2(247*u,92*v);
   float roll=s(.04f,.0f,abs(sinf(v*43+.73f*sinf(3*u))));
   float vein=s(.109f,.047f,abs(sinf(56*u+10*abs(v)+.12f*patch)))*s(1,.35f,abs(v));
   float seam=s(.041f,.009f,abs(v));
   V c=mix(rgb(0x538e14),rgb(0xe8f936),sat(.26f+.33f*patch+.38f*edge+.16f*fibre));
   c=mix(c,rgb(0xfca012),s(.74f,.99f,edge+.07f*patch));
   c=mix(c,rgb(0xffef95),sat(seam+.21f*vein+.23f*roll));
   f.c=c*(.95f+.079f*grain);
   f.sh=shade;
   f.pass=1.43f;f.wrap=.27f;
   f.ao*=.28f+.72f*shade;
   f.glow=V{.3f,.25f,.11f}*(31+16*seam+21*edge);
   f.sp=.036f;
 }
 if(f.m==LICHEN){
   f.pass=.69f;f.sp=.061f;
   f.glow=V{1,.72f,.29f}*(34*pow4(1-f.nv));
 }
 if(f.m==ROOT){
   float n=noise(f.p*V{3,14,11}),fiber=noise(f.p*V{15,71,53}),dust=noise(f.p*117);
   f.c=f.c*(1+.18f*n+.16f*fiber+.16f*dust);
   f.n=norm(f.n+V{.19f*n,.24f*fiber,.17f*dust});f.sp=.066f;
 }
}
V sunlit(Stage&g,V d){
 float cl=noise2(d.x*11,d.y*13)+.41f*noise2(d.x*27,d.y*22);
 float haze=s(-.42f,.037f,d.y+.11f*cl);
 float radius=len2(d-norm(V{-.064f,.087f,-1}));
 return mix(rgb(0x663034),rgb(0xefab48),haze)+V{1,.76f,.31f}*(159*expf(-radius*12)+386*expf(-radius*314));
}
constexpr int links=9;
constexpr float edge=2.46f;
struct Chain {
 float t,load,weight,rescue;
 array<V,links+1> p{};
 Chain(float time):t(time){
   load=-3.41f+6.94f*s(-18,157,t)+.57f*s(107,143,t);
   weight=pulse(-3.6f,-.66f,.68f,3.61f,load);
   rescue=s(65,90,t);
   array<float,links+1> mass{},drop{};
   // The discrete equilibrium of a string with pinned endpoints.
   for(int i=1;i<links;i++){
     float x=edge*(2.f*i/links-1);
     float carried=bell((x-load)/.94f);
     mass[i]=.006f+weight*(.112f*carried+.019f)*(1-.26f*rescue);
   }
   for(int k=0;k<96;k++)for(int i=1;i<links;i++)drop[i]=.5f*(drop[i-1]+drop[i+1]+mass[i]);
   for(int i=0;i<=links;i++){
     float u=i/float(links),arch=.204f*sinf(pi*u);
     float bend=control?0:drop[i]*1.15f+.036f*weight*sinf(.27f*t-2.13f*i)*sinf(pi*u);
     p[i]={edge*(2*u-1)+.066f*bend*(.5f-u),arch-bend,.025f*sinf(1.62f*i)};
   }
 }
 V deck(float x)const{
   float v=sat(.5f+x/(2*edge))*links;
   int i=clamp(int(v),0,links-1);
   V q=mix(p[i],p[i+1],v-i);q.x=x;
   return q;
 }
};
void colony(Stage&g,V center,M R,float size,int seed,float phase,int mode,const V* locks=nullptr){
 V maroon=rgb(0x7d210e),amber=rgb(0xed6c13),black=rgb(0x26121f),red=rgb(0xc13613);
 auto P=[&](V v){return center+R*(v*size);};
 float wave=timing*.22f+seed*2;
 float chew=sinf(wave)*.47f;
 M nod=rz(.079f*sinf(wave)+.19f*(mode==1));
 auto H=[&](V v){return P(V{.303f,.062f,.0f}+nod*v);};
 // Five plates share one pear-shaped gaster.
 g.globe(CUTICLE,19,16,[&](V q,float u,float v){
    float band=frac((q.x+1)*2.49f);
    float cut=s(.13f,.021f,band);
    V p=q*V{.237f,.154f,.154f};
    p.y*=1-.19f*q.x;p.z*=1-.18f*q.x;
    p=p*(1-.043f*cut);
    V c=mix(maroon,black,s(.36f,-.97f,q.x));
    c=mix(c,red,s(.74f,.97f,band)*.71f);
    return Vertex{P(V{-.327f,-.006f,0}+rz(-.099f+.14f*sinf(wave))*p),c,q};
 });
 g.ell(CUTICLE,P({-.107f,.037f,0}),gray(.063f*size),amber,R,11);
 g.globe(CUTICLE,18,12,[&](V q,float u,float v){
    V p=q*V{.171f,.109f,.097f};
    p.y+=.024f*sinf(5*q.x);
    return Vertex{P(p+V{.057f,.047f,0}),mix(red,amber,s(.36f,.71f,q.y)),q};
 });
 g.globe(CUTICLE,20,13,[&](V q,float u,float v){
    V p=q*V{.141f,.149f,.156f};
    p.y*=1-.143f*q.x;
    return Vertex{H(p),mix(red,maroon,s(.23f,-.89f,q.y)),q};
 });
 for(int d:{-1,1}){
    g.ell(EYELET,H({.044f,.056f,d*.132f}),V{.046f,.055f,.032f}*size,black,R*nod,11);
    V base=H({.063f,.109f,.061f*d});
    V feeler=H({.208f,.277f+.056f*sinf(wave+d),d*.143f});
    V tip=H({.389f,.209f+.095f*cosf(wave+.62f*d),d*.191f});
    g.bar(LEGS,base,feeler,.012f*size,red,6,.009f*size);
    g.tube(LEGS,6,5,[&](float u){return bez(feeler,feeler+R.x*.104f*size,tip,u);},black,.009f*size,.005f*size);
    g.ell(CUTICLE,tip,V{.027f,.014f,.013f}*size,black,R,8);
    g.loft(CUTICLE,6,6,[&](float u){
       V v{.087f+.16f*u,-.014f-.056f*sinf(pi*u)+.066f*u,d*(.074f+.034f*chew)*(1-u*u)};
       return Vertex{H(v),mix(black,red,1-u),gray(size*(.041f*(1-u)+.004f))};
    });
    for(int j=0;j<3;j++){
       float side=j-1,offset=d*.5f;
       float travel=frac(phase+.5f*(j+(d==1)));
       float sweep=s(.53f,1,travel);
       float lift=mode==0?0.f:4*sweep*(1-sweep);
       float stride=mode==0?0.f:(sweep+.26f-travel)*.56f;
       V a=P({.054f+.083f*side,.003f,.068f*d});
       V end=P({.392f*side+.051f+stride,-.23f+.101f*lift,d*(.213f+.071f*(j==1))});
       if(locks&&j!=1)end=locks[j==0?0:1]+R.z*(size*.078f*d)+R.y*(.022f*size);
       V knee=P({.268f*side+.081f+.61f*stride,.14f+.074f*lift+.027f*sinf(wave+offset+j),d*.261f});
       V ankle=mix(knee,end,.76f)+R.x*(.08f*side*size)-R.z*(d*.038f*size);
       g.bar(LEGS,a,knee,.028f*size,red,6,.018f*size);
       g.bar(LEGS,knee,ankle,.021f*size,amber,6,.013f*size);
       g.bar(LEGS,ankle,end,.014f*size,maroon,6,.009f*size);
       g.ell(CUTICLE,knee,gray(.025f*size),red,R,8);
       g.tube(CUTICLE,4,5,[&](float u){return end+(R.x*(.069f*u)-R.y*(.024f*sinf(pi*u)))*size;},black,.011f*size,.003f*size);
    }
 }
}

void gorge(Stage&g,float t){
 for(int i=0;i<77;i++){
   int k=i*23;
   V p{10*bipolar(k+1),-8,-3.71f-8*rnd(k+4)};
   V apex=p+V{5*bipolar(k+2),17,1.9f*bipolar(k+3)};
   V hue=mix(rgb(0x56213a),rgb(0xd2722f),rnd(k+6));
   if(abs(p.x)<3.41f&&abs(apex.x)<5.f)continue;
   g.bar(BACK,p,apex,.083f+.39f*rnd(k+5),hue,8,.049f);
   for(int j=0;j<4;j++){
     V a=mix(p,apex,.31f+.49f*rnd(k+7+j));
     V dx{1.77f*bipolar(k+15+j),1.02f+.83f*bipolar(k+21+j),.43f};
     g.grid(LEAF,4,8,[&](float u,float v){
        V pp=a+dx*v+cross(norm(dx),Z)*((u-.5f)*sinf(pi*v)*1.17f)+Z*(.247f*sinf(pi*u));
        return Vertex{pp,hue,pp};
     });
   }
 }
 for(int d:{-1,1}){
   V base{d*edge,-.24f,0};
   for(int i=0;i<12;i++){
     float z=.84f*bipolar(i+67);
     V a=base+V{d*.29f*rnd(i+41),-.21f-.36f*i,z};
     g.loft(ROOT,26,24,[&](float u){
       V p=a+V{4.12f*d*u,-.27f*sinf(u*4.7f+i),.23f*sinf(i*4+u*3)};
       float r=.48f+.239f*noise(p*3.11f);
       V c=mix(rgb(0x4f1931),rgb(0xb05224),sat(.57f+.43f*noise(p*7)));
       return Vertex{p,c,gray(max(.017f,r*(.45f+.55f*s(-.061f,.034f,u))))};
     },Y);
   }
   g.grid(ROOT,49,35,[&](float u,float v){
     float x=d*(edge-.11f+u*3.26f+.069f*sinf(24*v));
     V p{x,-.133f+.04f*noise2(x*3,v*9),v*2.66f-1.19f};
     return Vertex{p,mix(rgb(0x733024),rgb(0x271926),rnd(int(78*u)+31)),p};
   });
   for(int j=0;j<230;j++){
     int k=j*63;
     float x=edge-.029f+2.81f*rnd(k+1),z=2.19f*bipolar(k+2);
     float height=.067f+.41f*rnd(k+3)*min(1.f,abs(z)+.018f);
     V root{d*x,-.117f,z};
     V c=mix(rgb(0x647625),rgb(0xff9f19),rnd(k+7));
     for(int h=0;h<3;h++){
       V end=root+V{.14f*bipolar(k+4+h),height,.068f*bipolar(k+6+h)};
       g.tube(LICHEN,4,5,[&](float u){return bez(root,mix(root,end,.46f)-X*.076f,end,u);},c,.011f,.005f);
       if(h==0)g.ell(LICHEN,end,{.034f,.069f,.032f},c,rz(.54f),8);
     }
   }
   for(int j=0;j<8;j++){
     V p=base+V{.18f*bipolar(j*71),-.41f*j,.52f*bipolar(j*23)};
     for(int h=0;h<4;h++){
       float scale=.096f+.21f*rnd(73*j+5*h);
       V stem=p+V{-.23f*d,.41f*scale,.137f*h};
       p.x+=d*.77f;
       g.loft(ROOT,6,8,[&](float v){return Vertex{mix(p,stem,v)+Y*(.079f*sinf(pi*v)),rgb(0x773d28),gray(.267f-.204f*v)};});
       g.globe(LICHEN,28,14,[&](V q,float u,float v){
         V pos=stem+q*V{scale*1.186f,scale*.36f,scale*1.17f};
         pos.y+=.048f*sin(tau*u+2*v);
         return Vertex{pos,mix(rgb(0xffad42),rgb(0xe43e18),s(-.41f,-.03f,q.y)),q};
       });
     }
   }
 }
}
void bridge(Stage&g,Chain const&c){
 for(int j=0;j<links;j++){
   V a=c.p[j],b=c.p[j+1];
   V axis=norm(b-a),side=norm(cross(axis,Y));M R{axis,cross(side,axis),side};
   V locks[2]{a-.072f*axis,b+.072f*axis};
   colony(g,(a+b)*.5f,R,len(b-a)*1.046f,j,0,0,locks);
 }
 for(int i=0;i<3;i++){
    float f=s(31+7*i,64+7*i,c.t);
    float x=mix(-2.62f-.42f*i,.64f-.64f*i,f);
    float y=-.159f-.016f*sq(sinf(pi*f));
    V a=c.deck(x-.26f),b=c.deck(x+.26f);
    V axis=norm(b-a);M R{axis,norm(cross(axis,Z)),-Z};
    V locks[2]={a+.074f*R.y,b+.074f*R.y};
    colony(g,c.deck(x)+V{0,y,.086f},R,.521f,i+3,5*f,2,locks);
 }
}
void blade(Stage&g,Chain const&c){
 float t=c.t;
 float bank=s(96,135,t),left=s(0,45,t);
 float width=2.49f;
 auto leaf=[&](float u,float v){
   float x=c.load+(u-.5f)*width*2;
   float w=powf(max(.0003f,sinf(pi*u)),.67f);
   V center=c.deck(c.load);
   float delta=.88f*(c.deck(x).y-center.y);
   float tilt=(u-.5f)*(.27f+.25f*left-.89f*bank);
   float y=.991f+v*.737f*w+.016f*sinf(u*pi)+tilt+.053f*v*sinf(u*19+t*.14f);
   y+=.054f*sinf(u*pi*2+t*.103f);
   float z=.491f-.046f*v+.094f*sq(v)+.21f*sinf(2*pi*u);
   return V{x-.163f*v,center.y+delta+y,z};
 };
 for(int i=-2;i<=2;i++){
   float x=c.load+.612f*i;
   V p=c.deck(x)+V{0,.216f,.019f};
   V T=norm(c.deck(x+.03f)-c.deck(x-.03f));M R{T,norm(cross(Z,T)),Z};
   float scale=.568f;
   float phase=x/.318f+i*.36f;
   colony(g,p,R,scale,31+i,phase,1);
   V q=p+R*V{.214f,.059f,.044f};
   V target=leaf(.5f+(.61f*i+.164f)/(2*width),-.93f);
   g.tube(LICHEN,7,6,[&](float u){return bez(q,q+V{.081f,.117f,.076f},target,u);},rgb(0xbab31d),.013f,.036f);
 }
 
 g.grid(REED,179,67,[&](float u,float v){
   v=v*2-1;
   float scar=.022f*sinf(141*u)+.013f*sinf(291*u+.71f);
   for(float z:{.13f,.31f,.36f,.78f,.824f})scar+=.19f*bell((u-z)/.014f)*(v>0?1:.11f);
   V q=leaf(u,v*(1-scar));
   q.z+=.027f*sinf(51*u+9*abs(v))+.079f*s(.13f,0,abs(v));
   return Vertex{q,{},{u,v,0}};
 });
}
}
void sceneA(Stage&g){
 using namespace Chasm;
 float t=timing=g.frame,move=s(0,143,t),dip=pulse(14,57,82,128,t);
 Chain c(t);
 V focus{-.87f+1.78f*move,.534f-.259f*dip,.04f};
 g.view(focus+V{2.55f-4.53f*move,.61f-1.29f*dip,9.4f},focus,7.17f-1.11f*dip,{0,.02f,.21f},48,.043f-.069f*move);
 g.keep=.86f;g.ambient=.19f;g.fill=.19f;g.hue=1.12f;g.exposure=1.09f;
 g.sky=rgb(0xeea762);g.ground=rgb(0x734259);g.edge={.87f,.62f,.36f};
 g.fogColour=rgb(0xeb8741);g.fogAmount=.48f;g.fogStart=1.28f;g.fogEnd=8.f;
 g.sun({-.16f,-.889f,-1},{0,0,0},8.72f);g.softness=.004f;
 g.key={1.07f,.86f,.68f};g.env=sunlit;g.paint=glaze;g.vignette=.71f;
 gorge(g,t);g.castFrom=int(g.faces.size());bridge(g,c);blade(g,c);
}
