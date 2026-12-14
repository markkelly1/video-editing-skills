// Room for One More. Fibre placement developed from Night Shift 116c's flock.
namespace hearth{
V coal=rgb(0x1e1e32),ash=rgb(0x424157),soot=rgb(0x141827),flax=rgb(0xffe6bc),snow=rgb(0xfff4de),chestnut=rgb(0x974025),tan=rgb(0xce6f33),gold=rgb(0xf8b238),scarlet=rgb(0xe5302e),rose=rgb(0xec5969),bark=rgb(0x622819),pine=rgb(0x205451),fern=rgb(0x507834),grass=rgb(0x96bd38),day=rgb(0xffd679),sun=rgb(0xffaf45),dusk=rgb(0x36616a);
struct Story{
 Stage&d;
 float f,slide,lead,wake,lift,sniff,relax,scratch,breathe,wobble,lick,eyes,drop,ears;
 V door={-2.136f,0,-.88f};M R=ry(-.466f);
 V head;M Q;
 Story(Stage&d):d(d),f(d.frame){
   slide=s(1,76,f);
   lead=-.671f+3.809f*slide+.049f*ringdown(f-76);
   wake=s(53,66,f);lift=s(56,78,f);sniff=pulse(51,57,60,71,f);
   relax=s(92,119,f);scratch=pulse(91,98,128,142,f);
   wobble=scratch*sin(.772f*f);
   breathe=sin(.092f*f+.2f);
   lick=s(107,134,f);eyes=pulse(54,66,101,113,f)*(1-pulse(72,75,76,79,f));
   drop=s(125,143,f);
   ears=pulse(51,56,58,67,f)+ringdown(f-65,.124f,.71f)+.27f*wobble;
   head={.897f+.022f*breathe+.132f*lift+.181f*relax+.019f*wobble,.719f+.016f*breathe+.126f*sniff+.553f*lift-.105f*relax+.016f*wobble,-.192f-.019f*lift};
   Q=ry(-1.039f-.066f*wake+.174f*relax)*rx(.33f+.199f*sniff+.066f*wake-.589f*relax-.054f*wobble)*rz(-.083f+.142f*sniff+.091f*lift-.22f*relax+.036f*wobble);
 }
 V H(V p)const{return head+Q*p;}
 V chin()const{
   // Slide along the long axis, using the ellipsoid itself to follow the fibre tips.
   float z=.338f+.205f*wobble;
   float x=.704f-.088f*wobble;
   float y=-sqrtf(1-x*x-z*z);
   return H(V{0,-.449f-.119f*lick,.564f}+V{x*.248f,y*.131f,z*.322f}+V{.015f,-.021f,0});
 }
 float compression(float u)const{return 1+2.34f*s(.016f,-2.36f,u);}
 V pasture(float u,float h,float v)const{
   float m=compression(u);
   return door+R*V{u*m,h*m,v*m};
 }
 float ground(float u,float v)const{
   float t=lead-u;
   float edge=s(0,.354f,t)*s(1.071f,.719f,abs(v)+.076f*sin(7*t+v));
   return edge*(.153f+.094f*sq(sin(3.714f*t+v*4))+.051f*noise2(t*2.418f,v*3.675f)+.104f*bell((t-.671f)*5.4f)*bell((v-.39f)*7.26f));
 }
};
V pattern(V n){
 float blaze=.218f+.326f*sq(max(0.f,-n.y))+.051f*noise(n*7);
 float t=s(blaze-.064f,blaze+.023f,abs(n.x)+.042f*n.y);
 if(n.z<.066f)t=1;
 return mix(snow,mix(coal,ash,.4f+.267f*noise(n*4)),t);
}
void fur(Stage&d,V pos,M Q,V ext,V base,int count,int seed,float length,bool face=false){
 auto tint=[&](V n){return face?pattern(n):base;};
 d.globe(HIDE,face?62:36,face?46:24,[&](V q,float u,float v){
   V p=q*ext;
   return Vertex{pos+Q*(p*(1+.012f*noise(q*6))),tint(q),q};
 });
 V look=Q.inv(norm(d.cam.eye-pos));
 for(int i=0;i<count;i++){
   int key=i*773+seed;
   float a=tau*rnd(key+1),y=bipolar(key+2),r=sqrtf(max(0.f,1-y*y));
   V q={r*cos(a),y,r*sin(a)};
   V n=norm(V{q.x/ext.x,q.y/ext.y,q.z/ext.z});
   if(dot(n,look)<-.341f)continue;
   V start=pos+Q*(q*ext*.992f);
   V sweep=face?V{q.x*.914f,-.761f+.44f*q.y,-.287f}:V{.336f,-.72f,-.21f};
   float eyebrows=face?bell((abs(q.x)-.413f)*4.84f)*bell((q.y-.228f)*5.63f)*sat(q.z):0;
   float L=length*(.367f+.633f*rnd(key+4))*(1-.831f*eyebrows);
   V tangent=norm(cross(n,sweep));
   V vector=norm(sweep+n*.446f+tangent*(.177f*bipolar(key+7)+.25f*noise(q*6)));
   V lift=Q*n;
   V end=start+Q*vector*L+lift*(.021f*length);
   V mid=mix(start,end,.496f)+lift*(.242f*L);
   V w=Q*tangent*(length*(.014f+.031f*rnd(key+5)));
   V col=tint(q)*(.837f+.311f*rnd(key+9));
   // A bent taper with a central ridge catches a second line of light.
   int j=d.verts.size();
   d.verts.push_back({start-w,col*.886f,q,lift});
   d.verts.push_back({start+w,col*.886f,q,lift});
   d.verts.push_back({mid-w*.77f,col,q,lift});
   d.verts.push_back({mid+w*.77f,col,q,lift});
   d.verts.push_back({mid+lift*.029f*L,col*1.041f,q,norm(lift*.83f+Q*vector*.17f)});
   d.verts.push_back({end,col*1.221f,q,lift});
   for(auto t:array<array<int,3>,5>{{{0,1,4},{0,4,2},{4,1,3},{2,4,5},{4,3,5}}})d.faces.push_back({j+t[0],j+t[1],j+t[2],HAIR});
 }
}
void hound(Story&k){
 Stage&d=k.d;float f=k.f;
 auto H=[&](V p){return k.H(p);};
 auto E=[&](int m,V p,V r,V c,M R={},int steps=21){d.ell(m,H(p),r,c,k.Q*R,steps);};
 auto F=[&](V p,V r,V c,int count,int seed,float l,M R={}){fur(d,H(p),k.Q*R,r,c,count,seed,l);};
 // Body settles on two long wrists. The farther leg stays still while the near toes flex.
 V rib={2.146f,.641f+.019f*k.breathe,-.411f};
 fur(d,rib,ry(-.444f),{1.244f,.671f,.707f},coal,5251,11,.183f);
 V neck=mix(rib,k.head,.59f);
 M neckR=aimY(k.head-rib);
 fur(d,neck,neckR,{.602f,.814f,.581f},flax,6517,14,.105f);
 d.ring(CLOTH,neck+neckR.y*.147f,orient(neckR.y),.621f,.091f,scarlet,58,11);
 V medal=neck+V{-.053f,-.231f,.663f};
 d.ring(METAL,medal+Y*.131f,{},.059f,.018f,gold,17,6);
 M coin=ry(-.22f)*rz(.184f*sin(.15f*f)*k.lift);
 d.ell(GOLD,medal,{.109f,.132f,.031f},gold,coin);
 d.tube(GOLD,40,6,[&](float t){return medal+coin*V{.095f*cosf(t*tau),.116f*sinf(t*tau),.016f};},day,.006f);
 d.ell(WOOD,medal+coin*V{0,-.022f,.028f},{.047f,.036f,.006f},chestnut,coin,17);
 for(int i=0;i<4;i++){
   float a=(i-1.5f)*.65f;
   d.ell(WOOD,medal+coin*V{.068f*sinf(a),.074f*cosf(a)-.014f,.028f},{.014f,.019f,.006f},chestnut,coin*rz(-a),11);
 }
 for(float side:{-1.f,1.f}){
    V pleg={1.833f,.437f,.158f+.613f*side};
    V paw={.824f+.13f*side+.059f*k.lift,.151f+.026f*k.sniff,.134f+side*.944f};
    V ankle=paw+V{.221f,.057f,-.064f*side};
    M axis=aimY(pleg-ankle);
    fur(d,mix(pleg,ankle,.529f),axis,{.227f,len(pleg-ankle)*.644f,.233f},flax,1704,292+int(side),.121f);
    fur(d,paw,ry(-.252f),{.326f,.166f,.226f},snow,1302,937,.082f);
    for(int i=-1;i<=1;i++){
      V toe=paw+V{-.228f+.032f*abs(i),-.046f+.015f*k.wobble,.137f*i};
      fur(d,toe,{},V{.133f,.111f,.091f},flax,272,51+i,.036f);
      d.ell(HIDE,toe+V{-.119f,-.042f,0},{.036f,.038f,.027f},ash,rz(.326f),11);
    }
 }
 fur(d,k.head,k.Q,{.663f,.687f,.596f},coal,13203,83,.176f,true);
 for(float side:{-1.f,1.f}){
    // The dark ears lag the first sniff, then wag in shorter arcs through the scratch.
    V root={side*.537f,.357f,.036f};
    M ear=rz(-side*(.442f+.172f*k.ears+.194f*k.lift-.232f*k.relax))*ry(.226f*side);
    F(root+ear*V{.179f*side,-.333f,.023f},{.261f,.493f,.237f},coal,1887,351+int(side),.163f,ear);
    F(root+ear*V{.216f*side,-.348f,.184f},{.151f,.353f,.068f},chestnut,873,711,.084f,ear);
    // Folded root with a loose tip.
    F(root,{.222f,.241f,.256f},ash,931,517,.107f);
    V eye={.254f*side,.086f,.536f};
    float alert=pulse(47,55,62,79,f);
    F(eye+V{side*.036f,.193f+.047f*alert,-.05f},{.146f,.056f,.071f},tan,773,912,.051f,rz(-side*.212f));
    M R=ry(.372f*side);
    float open=k.eyes;
    E(EYE,eye,{.131f,.114f*open+.001f,.103f},soot,R,28);
    E(GLAZE,eye+R*V{-.014f*side,-.026f*open,.063f},{.092f,.096f*open+.001f,.064f},rgb(0x742f10),R,26);
    V pupil=eye+R*V{-.023f*side,-.012f*open,.083f};
    V ext={.074f,.089f*open+.001f,.057f};
    E(EYE,pupil,ext,soot,R,23);
    // Seat both window reflections on the pupil even as the far eye turns away.
    V gaze=norm((k.Q*R).inv(d.cam.eye-H(pupil)));
    V sideLight=norm(cross(Y,gaze));
    E(BRIGHT,pupil+R*(ext*norm(gaze+Y*.671f-sideLight*.278f)),gray(.015f*open+.0001f),white*1.29f,R,11);
    E(BRIGHT,pupil+R*(ext*norm(gaze+Y*1.092f+sideLight*.422f)),gray(.009f*open+.0001f),white,R,9);
    d.tube(INK,21,7,[&](float t){
      float x=2*t-1;
      V p={x*.143f,.131f*open*cosf(x*pi*.5f)+.031f*(1-x*x)*(1-open)-.017f,(.097f-.072f*open)*(1-x*x)+.006f};
      return H(eye+R*p);
    },soot,.017f,.011f);
 }
 // Mouth, lower jaw, white whisker beds, lifted nose and a small pink tongue.
 V jaw={0,-.449f-.119f*k.lick,.564f};
 F(jaw,{.248f,.131f,.322f},flax,1796,728,.049f);
 E(INK,{0,-.371f-.062f*k.lick,.606f},{.267f,.056f+.071f*k.lick,.307f},soot);
 if(k.lick>.061f){
   d.loft(HIDE,26,14,[&](float t){
     float v=t*k.lick*.79f;
     V q=bez({0,-.478f,.711f},{-.017f,-.411f,.93f},{-.041f,-.581f,1.057f},{-.008f,-.714f,1.051f},v);
     float w=.104f*sqrtf(max(.0001f,1-pow4(t)));
     return Vertex{H(q),rose,V{w,w*.361f,0}};
   },k.Q.y);
 }
 F({0,-.142f,.628f},{.256f,.236f,.288f},snow,2337,358,.063f);
 for(float side:{-1.f,1.f}){
   V cheek={.134f*side,-.218f,.711f};
   F(cheek,{.214f,.191f,.261f},flax,1904,29+int(side),.051f);
   for(int j=0;j<5;j++){
     V p=cheek+V{side*(.156f+.011f*(j%2)),.043f-.026f*j,.184f-.015f*(j%2)};
     E(HIDE,p,gray(.014f),ash);
     d.path(HAIR,H(p),H(p+V{.087f*side,0,.073f}),H(p+V{.191f*side,.039f-.016f*j,.043f}),H(p+V{side*(.273f+.021f*j),.057f-.042f*j,.016f}),.004f,.0006f,flax,13,4);
   }
   d.path(INK,H({0,-.379f,.902f}),H({.161f*side,-.403f,.878f}),H({.254f*side,-.407f,.848f}),H({.303f*side,-.291f,.736f}),.014f,.011f,soot);
 }
 d.globe(RUBBER,48,26,[&](V q,float u,float v){
   V p={q.x*.211f*(1+.293f*q.y),q.y*.143f,q.z*.139f};
   p.z-=.044f*sq(q.x);
   return Vertex{H(p+V{0,-.101f,.986f}),soot,p};
 });
 for(float side:{-1.f,1.f})E(INK,{side*.093f,-.117f,1.099f},{.054f,.031f,.021f},rgb(0x08070a),rz(side*.361f));
 d.path(INK,H({0,-.151f,1.119f}),H({0,-.244f,1.032f}),H({0,-.241f,.922f}),H({0,-.376f,.879f}),.006f,.011f,soot);
}
void hall(Story&k){
 Stage&d=k.d;
 // Quarter-sawn pine floor with the joints laid perpendicular to the incoming strip.
 d.grid(WOOD,57,67,[&](float u,float v){
    V p={13*u-5,-.012f,v*11-6};
    return Vertex{p,rgb(0xa66539),p};});
 for(int i=-14;i<=16;i++){
   V p={i*.631f,0,-3.671f};
   d.box(WALL,p+Y*2.873f,{.319f,3.241f,.131f},i%2?dusk:pine);
   d.box(WOOD,p+Y*.352f+Z*.144f,{.321f,.371f,.104f},bark);
   d.box(WOOD,p+Y*.702f+Z*.276f,{.322f,.042f,.118f},tan);
   for(int j=0;j<6;j++){
     V center=p+V{.024f,.927f+j*.561f,.137f};
     for(int l=0;l<3;l++)d.ell(CLOTH,center+rz(l*tau/3).y*.059f,{.028f,.071f,.007f},dusk*.642f,rz(l*tau/3),7);
   }
 }
 auto P=[&](V p){return k.door+k.R*p;};
 auto box=[&](int m,V p,V ext,V colour){d.box(m,P(p),ext,colour,k.R);};
 // A low gap lit from beyond. The same copper edging crosses the interior and outer jambs.
 box(WOOD,{0,3.14f,0},{.131f,2.229f,1.849f},pine);
 box(METAL,{.144f,.969f,0},{.019f,.072f,1.887f},tan);
 for(float side:{-1.f,1.f}){
   box(WALL,{0,2.685f,side*3.611f},{.282f,2.703f,1.781f},bark);
   box(WOOD,{.127f,2.761f,side*1.922f},{.248f,2.781f,.116f},tan);
   box(WOOD,{.173f,.196f,side*1.921f},{.316f,.205f,.179f},bark);
   box(WOOD,{.118f,2.192f,side*.869f},{.041f,.882f,.672f},dusk);
   for(int t:{-1,1}){
     box(WOOD,{.187f,2.174f,side*.869f+t*.686f},{.078f,.957f,.061f},pine*.91f);
     box(WOOD,{.188f,2.174f+t*.913f,side*.869f},{.087f,.059f,.697f},pine*.91f);
   }
   for(int j=0;j<7;j++){
    V p={.176f,.963f,side*(j+.5f)*.262f};
    d.ell(GOLD,P(p),gray(.023f),gold,{},9);
   }
   d.ell(GOLD,P({.269f,1.844f,side*1.634f}),{.121f,.117f,.111f},sun,k.R,21);
 }
 box(BRIGHT,{-5.41f,2.414f,0},{.36f,4.661f,9},day*1.341f);
 // Umbrella stand and two pairs of russet wellingtons.
 for(int i=0;i<2;i++){
   V p={-1.838f+.392f*i,0,-2.827f-.211f*i};
   M R=ry(1.213f+.12f*i);
   d.ell(RUBBER,p+Y*.174f+R.z*.183f,{.224f,.196f,.393f},chestnut,R);
   d.ell(RUBBER,p+Y*.057f+R.z*.193f,{.239f,.061f,.398f},soot,R);
   d.turn(RUBBER,p,R,29,23,[&](float t){
     float r=keys<float>({.213f,.208f,.164f,.193f,.234f,.219f},t);
     return Vertex{V{r,t*1.171f,0},t>.859f?bark:chestnut,{}};
   });
   d.ell(INK,p+Y*1.171f,{.211f,.003f,.217f},soot,{},13);
   d.ring(RUBBER,p+Y*1.173f,rx(pi*.5f),.223f,.028f,tan);
 }
 V pot={2.619f,0,-2.826f};
 d.bar(METAL,pot,pot+Y*.863f,.317f,pine,23,.362f);
 for(int j=0;j<4;j++){
   V a=pot+V{.086f*j-.12f,.381f,0};
   V b=pot+V{.278f*j-.391f,1.884f+.191f*sin(3.71f*j),0};
   d.bar(WOOD,a,b,.03f,tan);
   d.path(WOOD,b,b+Y*.304f,b+V{.304f,.261f,0},b+X*.271f,.041f,.036f,tan);
   d.bar(CLOTH,a,mix(a,b,.747f),.061f,j%2?scarlet:gold,18,.164f);
 }
}
struct Hill{
 Story&k;Stage&d;float lead,f;
 Hill(Story&k):k(k),d(k.d),lead(k.lead),f(k.f){}
 V P(float r,float t,float z)const{
   float u=lead-r;
   return k.pasture(u,k.ground(u,z)+t,z);
 }
 void hill(){
   d.grid(LEAF,104,69,[&](float u,float v){
     float r=u*6.31f;
     float z=(v-.5f)*2.281f*sqrtf(max(.001f,1-expf(-3.81f*r)));
     V q={r,0,z};
     V colour=mix(fern,grass,.541f+.513f*noise(q*3.41f));
     return Vertex{P(r,0,z),colour,q};
   });
   // Violet and white flowers run right down to the rolling edge. A few tall
   // seed heads at the front brush the hound before the shepherd arrives.
   for(int i=0;i<3891;i++){
     float r=4.921f*rnd(i*173),z=1.014f*bipolar(i*71+41);
     if(abs(z)>1.088f*sqrtf(max(.001f,1-expf(-3.81f*r))))continue;
     float t=k.compression(lead-r);
     V p=P(r,0,z);
     float h=t*(.022f+.041f*rnd(291*i));
     float tilt=.018f*sin(.153f*f+i);
     if(i%19==0){
       d.bar(LEAF,p,p+V{tilt,h*1.54f,0},.002f*t,fern,4);
       V q=p+V{tilt,h*1.54f,0};
       d.ell(CLOTH,q,gray((.006f+.008f*rnd(i*11))*t),i%5?day:snow,{},7);
     }else{
       V q=p+V{tilt,h,.005f};
       V w=k.R.z*(.011f*t);
       int j=d.verts.size();
       V c=mix(fern,grass,rnd(i*89));
       d.verts.push_back({p-w,c,p,Y});
       d.verts.push_back({p+w,c,p,Y});
       d.verts.push_back({q,c*1.27f,p,Y});
       d.faces.push_back({j,j+1,j+2,LEAF});
     }
   }
   for(int i=0;i<14;i++){
     float z=.017f*i-.086f,r=.117f+.151f*rnd(i+11);
     V p=P(r,0,z);
     float length=.211f+.121f*rnd(i*61),touch=s(58,72,f);
     V q=p+V{.096f-.236f*touch+.044f*sin(f*.113f+i),length-.162f*touch,.019f-.247f*touch};
     if(!control){
       V brushed=k.H({.023f*i-.134f,-.181f+.028f*sinf(6.56f*i),1.097f-.004f*abs(6-i)+.013f*bipolar(i*151)});
       q=mix(q,brushed,pulse(51,56,59,65,f));
     }
     d.path(LEAF,p,p+Y*.177f,q+V{-.064f,.026f,0},q,.004f,.002f,pine,8,5);
     d.ell(CLOTH,q,{.014f,.048f,.014f},gold,rz(.403f+.1f*sin(.14f*f+i)),8);
   }
 }
 void grove(){
   for(int j=0;j<3;j++){
     float r=1.521f+j*.517f,z=-.593f+.092f*sin(7.f*j);
     V p=P(r,0,z);float g=k.compression(lead-r);
     float height=(.317f+.129f*rnd(j*531))*g;
     d.bar(WOOD,p,p+Y*height,.022f*g,bark,9,.013f*g);
     for(int i=0;i<17;i++){
       float t=i*2.44f;
       V tip=p+V{.174f*sin(t)*g,height*1.02f+.101f*g*bipolar(17*i),.143f*cos(t)*g};
       if(i%3==0)d.bar(WOOD,p+Y*.17f*g,tip,.012f*g,bark,7,.005f*g);
       d.ell(LEAF,tip,V{.113f,.128f,.122f}*g,mix(pine,grass,.25f+.547f*rnd(173*i)),rz(t),9,.19f);
     }
   }
   for(int j=0;j<49;j++){
     float r=.871f+j*.062f,z=-.414f+.122f*sin(r*2);
     float g=k.compression(lead-r);V p=P(r,0,z);
     for(int h=0;h<3;h++){
       d.ell(WALL,p+k.R*V{.008f*(h%2),.03f*h,0}*g,V{.047f,.031f,.038f}*g,mix(ash,flax,rnd(j*81+h)*.71f),ry(j),7,.136f);
     }
   }
 }
 void sheep(float r,float z,int id){
   float halt=s(66+id*3,81+id*3,f);
   float march=min(f,float(75+id*3));
   float p0=r+.047f*sin(.207f*march+id);
   float g=k.compression(lead-p0);
   float gait=march*.337f+id*1.921f;
   V base=P(p0,.104f+.014f*abs(sin(gait))*(1-halt),z);
   M R=k.R*ry(.196f*sin(.11f*march+id)+halt*(.109f+.319f*z));
   auto A=[&](V p){return base+R*(p*g);};
   d.ell(HIDE,base,V{.131f,.078f,.079f}*g,flax,R,17);
   for(int i=0;i<34;i++){
     float a=2.413f*i,b=bipolar(319*i),t=sqrtf(1-b*b);
     V p={.097f*cos(a)*t,.063f*b,.061f*sin(a)*t};
     d.ell(HIDE,A(p),gray(.036f*g),mix(snow,flax,rnd(i)),R,7);
   }
   for(float x:{-.073f,.071f})for(float side:{-1.f,1.f}){
     V a={x,-.041f,side*.041f};
     float swing=sin(gait)*side*(x<0?-1:1)*(1-halt);
     V foot=a+V{.035f*swing,-.068f+.023f*max(0.f,swing),0};
     d.bar(CLOTH,A(a),A(foot),.012f*g,soot,6,.009f*g);
   }
   V h={.106f,.044f+.033f*halt+.028f*sin(.123f*f+id)*(1-.746f*halt),.011f};
   d.ell(HIDE,A(h),V{.061f,.052f,.049f}*g,coal,R*rz(-.617f),14);
   for(float s:{-1.f,1.f}){
     d.ell(HIDE,A(h+V{-.016f,.019f+.023f*pulse(70+id*3,77+id*3,79+id*3,85+id*3,f),s*.048f}),V{.029f,.014f,.034f}*g,coal,R,8);
     d.ell(MATTE,A(h+V{.032f,.008f,s*.039f}),gray(.008f*g),white,R,7);
   }
 }
};
void shepherd(Hill&h){
 Stage&d=h.d;Story&k=h.k;float f=k.f;
 float reach=s(71,94,f);
 float r=1.067f-.241f*s(49,86,f),z=.377f;
 float g=k.compression(h.lead-r);
 V root=h.P(r,0,z);
 M R=ry(.963f+.319f*s(56,95,f));
 auto P=[&](V q){return root+R*q*g;};
 float phase=f*.414f;
 float stride=pulse(39,51,76,89,f);
 V hip=P({0,.156f+.012f*reach+.014f*stride*abs(cosf(phase)),.007f});
 V heart=P({.012f,.309f+.011f*reach+.014f*stride*abs(cosf(phase))+.016f*k.wobble,.02f+.043f*reach});
 M B=aimY(heart-hip);
 V face=heart+(Y*.108f+R.z*.013f)*g;
 M Q=R*rx(-.27f*reach-.093f-.19f*k.relax)*ry(.023f*reach);
 auto head=[&](V p){return face+Q*p*g;};
 for(float side:{-1.f,1.f}){
    V delta=k.R.inv(R*V{.044f*side,0,(.039f*(1-stride)+.048f*stride*sin(phase))*side});
    V foot=h.P(r-delta.x,.018f+.044f*max(0.f,cosf(phase)*side)*stride,z+delta.z);
    V knee=ik(hip,foot,.089f*g,.081f*g,R.z+R.x*.216f*side);
    d.bar(CLOTH,hip,knee,.029f*g,coal,9,.024f*g);
    d.bar(WOOD,knee,foot,.026f*g,bark,9,.02f*g);
    d.ell(WOOD,foot,V{.027f,.021f,.047f}*g,bark,R,12);
 }
 d.turn(CLOTH,hip,B,24,21,[&](float t){
   V p={keys<float>({.117f,.101f,.088f,.093f,.091f,.067f,.034f},t)*g,(.219f*t-.028f)*g,0};
   return Vertex{p,t<.121f?chestnut:tan,{}};
 });
 for(int j=0;j<3;j++)d.ell(GOLD,hip+B*V{0,.064f+.041f*j,.091f}*g,gray(.011f*g),gold,{},9);
 d.ell(HIDE,face,V{.071f,.077f,.071f}*g,tan,Q,21);
 d.ell(HAIR,head({0,-.043f,.021f}),V{.084f,.083f,.079f}*g,flax,Q,18);
 for(int i=-3;i<=3;i++)d.ell(HAIR,head({i*.018f,-.081f+.009f*abs(i),.061f}),V{.023f,.056f,.029f}*g,snow,Q*rz(.087f*i),11);
 d.ell(HIDE,head({0,.008f,.091f}),V{.037f,.024f,.037f}*g,rgb(0xe57946),Q,14);
 for(float side:{-1.f,1.f}){
   d.ell(EYE,head({.032f*side,.031f,.061f}),gray(.012f*g),soot,Q,11);
   d.ell(BRIGHT,head({.037f*side,.036f,.071f}),gray(.004f*g),snow,Q,8);
   d.ell(HAIR,head({.037f*side,.045f,.052f}),V{.021f,.009f,.012f}*g,snow,Q,10);
 }
 d.ell(CLOTH,head({0,.061f,-.013f}),V{.092f,.064f,.094f}*g,scarlet,Q,21);
 d.ell(CLOTH,head({0,.062f,.061f}),V{.093f,.014f,.062f}*g,chestnut,Q,16);
 d.ell(CLOTH,head({-.013f,.126f,-.016f}),gray(.024f*g),flax,Q,11);
 d.ring(CLOTH,heart,orient(B.y),.091f*g,.026f*g,scarlet,28,7);
 d.grid(CLOTH,3,22,[&](float u,float v){
   V q={-.021f-.279f*v,.301f+.054f*u+.041f*sin(.227f*f-6*v)*v+.009f*stride*abs(cosf(phase))+.053f*sin(v*pi),.031f+.05f*v};
   return Vertex{root+q*g,v>.81f&&v<.91f?flax:scarlet,q};});
 // Keep one end of the crook on the jaw. Its entire handle and both mittens
 // move with the hook, so contact survives the sleeping dog's change of pitch.
 // He carries the crook over one shoulder, swings it towards camera, then
 // drops it under the nose before scratching. The butt clears the grass.
 V grip=P({-.052f-.042f*reach,.276f-.057f*arc(71,102,f)+.016f*reach,.16f+.025f*reach})+Y*(.048f*k.wobble);
 float sw=s(67,91,f);
 float phi=2.981f-3.465f*sw;
 V fwd={cosf(phi),0,sinf(phi)};
 V carry=grip+(fwd*(.713f+.161f*sw)+Y*(.266f-.259f*sw+.024f*stride*sinf(phase)-.094f*arc(79,94,f)))*g;
 V tip=mix(carry,k.chin(),s(86,94,f));
 float radius=.068f*g;
 V center=tip-Y*radius;
 V span=center-grip;
 V along=norm(span-Y*span.y);
 float a0=atan2f(span.y,dot(along,span))-acosf(-min(.97f,radius/len(span)));
 auto curl=[&](float a){return center+radius*(along*cosf(a)+Y*sinf(a));};
 V handle=curl(a0);
 V axis=norm(handle-grip);
 V foot=handle-axis*(1.152f*g);
 d.bar(WOOD,handle,foot,.014f*g,bark,11);
 d.bar(GOLD,handle-axis*.079f*g,handle,.018f*g,tan,11,.019f*g);
 d.ell(GOLD,foot,gray(.023f*g),gold);
 d.tube(GOLD,28,9,[&](float t){return curl(mix(a0,2.039f,t));},gold,.019f*g,.016f*g);
 d.ell(GOLD,curl(2.039f),gray(.021f*g),gold);
 for(int i=0;i<2;i++){
   V hand=grip+axis*((i?.071f:-.079f)*g);
   V shoulder=heart+R.x*((i?1:-1)*.073f*g);
   V elbow=ik(shoulder,hand,.109f*g,.114f*g,{-1,-1,i?.41f:-.52f});
   d.bar(CLOTH,shoulder,elbow,.041f*g,tan,11,.032f*g);
   d.ell(CLOTH,elbow,gray(.032f*g),tan);
   d.bar(CLOTH,elbow,hand,.033f*g,tan,9,.027f*g);
   d.ell(CLOTH,hand,gray(.029f*g),chestnut,{},11);
 }
}
}
V dSky(Stage&d,float x,float y){return hearth::day;}
V dShade(Stage&d,int m,V p,V n,V eye,V c,V uv,int x,int y,float z){
 float N=dot(d.lamp,n);
 float sh=N>-.231f?d.shade(p,n):0;
 float key=sh*sat(N);
 float gleam=pow16(sat(dot(n,norm(d.lamp+eye))))*sh;
 float rim=pow4(1-sat(dot(n,eye)));
 float oc=z<d.focus+1.58f&&m!=HAIR?d.ao(x,y,n,z):1;
 float vel=m==HAIR||m==HIDE||m==CLOTH;
 float outside=s(-1.212f,-2.613f,p.x);
 if(m==WOOD){
   float grain=noise(uv*V{9,13,1.331f});
   c=c*(1+.092f*grain+.057f*noise(uv*V{71,41,9}));
   if(abs(p.y+.012f)<.014f){
     float join=abs(wrap(p.x*1.916f)),joint=abs(wrap(p.z*.417f+.317f*int(floorf(p.x*1.916f+.5f))));
     c=c*(1-.417f*max(s(.012f,.002f,join),s(.008f,.001f,joint)));
     c+=V{104,75,42}*(.378f*pow4(sat(1-dot(n,eye)))+.218f*grain);
   }
 }
 if(m==HIDE)c=c*(1+.094f*noise(uv*V{111,23,97})+.067f*noise(uv*183));
 if(m==LEAF)c=c*(1+.114f*noise(uv*91)+.111f*noise(uv*24));
 if(m==CLOTH)c=c*(1+.159f*noise(uv*186));
 if(m==RUBBER)c=c*(1+.284f*noise(uv*132));
 float lamp=s(.713f,.023f,abs(p.y*.649f+.072f*p.x-.253f));
 V cool=V{.351f,.367f,.518f}+V{.167f,.183f,.244f}*(n.y*.5f+.5f);
 V beam=V{1.109f,.732f,.367f}*(.846f*key+.234f*lamp+.258f*outside);
 V lit=c*(cool+beam)*oc;
 lit+=V{177,133,79}*(.234f*rim*vel+.197f*gleam);
 if(m==EYE||m==GLAZE||m==RUBBER||m==GOLD)lit+=V{201,164,96}*(.773f*gleam+.189f*rim);
 if(m==INK)lit=c;
 return mix(lit,hearth::tan,s(1.88f,7,z-d.focus)*.252f);
}
void dScene(Stage&d){
 hearth::Story k(d);float f=d.frame;
 float slip=s(8,65,f),push=s(52,103,f),out=s(113,143,f);
 V target={-.586f+.732f*slip+.128f*push+.016f*out,1.047f+.076f*slip-.142f*push+.066f*out,.167f+.204f*slip};
 V eye=target+V{.429f-.147f*slip+.142f*push+.317f*out,.031f+.296f*slip-.378f*push+.334f*out,5.817f-.851f*slip-1.328f*push+1.151f*out};
 float width=6.694f-2.147f*slip-1.563f*push+1.712f*out;
 d.view(eye,target,width,{target.x,.761f,.311f},9.6f,.011f-.036f*slip+.073f*push-.066f*out);
 d.sun({-.936f,.728f,.416f},{0,.913f,0},max(width,3.641f));d.softness=.091f;d.keep=.381f;
 d.bloom=.154f;d.grain=1.147f;d.exposure=1.136f;d.vignette=.418f;
 hearth::hall(k);
 hearth::hound(k);
 if(control)k.lead=-1.361f;
 hearth::Hill h(k);
 h.hill();h.grove();
 for(int i=0;i<7;i++)h.sheep(1.367f+.352f*i,.131f+.558f*cos(3.46f*i),i);
 if(!control)hearth::shepherd(h);
}
void dFinish(Stage&d){}
