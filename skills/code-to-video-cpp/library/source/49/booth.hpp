namespace booth {
using optical::Tree;
Tree player;
const V red=rgb(0xd1343c),cream=rgb(0xffefd1),teal=rgb(0x0b636b),deep=rgb(0x192840),yellow=rgb(0xffbc3f),gold=rgb(0xd89649),skin=rgb(0xf3ae77),hair=rgb(0x923c23),ink=rgb(0x371925);
float theta;
const float L=3.53f,H=3.31f;
V panel(int j){return V{j*sinf(theta),0,cosf(theta)};}
V normal(int j){return V{-j*cosf(theta),0,sinf(theta)};}
V wall(V q){
 float u=atan2f(q.x,q.z)*6.36619772f,v=q.y;
 float a=abs(frac(u)-.5f),w=abs(frac(u*2)-.5f);
 V c=mix(deep,teal,.36f+.491f*cosf(tau*u));
 float stripe=s(.449f,.46f,a);
 float bead=s(.09f,.018f,abs(v-1.01f));
 float lamp=s(.053f,.016f,sq(a)+sq(v-2.281f));
 float tuck=sin(11*u+v*.21f)+.54f*sin(17*u);
 c=c*(.861f+.117f*tuck);
 c=mix(c,gold,.52f*stripe+.51f*bead);
 c+=gold*(.2f*s(.462f,.485f,w));
 c+=V{348,189,63}*lamp;
 return c;
}
V stage(Stage& d,V p){
 float radius=sqrtf(p.x*p.x+p.z*p.z);
 float phi=atan2f(p.x,p.z);
 float strip=abs(frac(phi*12/pi)-.5f);
 float bands=abs(frac(radius*3.4f)-.5f);
 float seam=s(.47f,.5f,strip);
 float vein=noise(V{radius*49.f,phi*12.f,0});
 V c=mix(rgb(0xbf723f),rgb(0x8e4226),.319f+.22f*cosf(phi*12)+.217f*vein);
 if(radius<.91f)c=mix(cream,gold,s(.71f,.85f,radius+.241f*cosf(phi*13)));
 if(radius>2.348f)c=mix(deep,teal,.46f+.273f*cosf(phi*24)+.215f*vein);
 float seam2=s(.031f,.011f,abs(radius-2.259f))+s(.076f,.027f,abs(radius-2.375f));
 c=mix(c,gold,seam2)*(.983f-.253f*seam-.143f*s(.48f,.498f,bands));
 float shadow=d.shade(p,Y);
 float oo=1;
 for(V foot:d.prints)oo*=1-.661f*expf(-sq((p.x-foot.x)/.137f)-sq((p.z-foot.z-.034f)/.247f))*s(.37f,.071f,foot.y);
 return c*(.56f+.411f*shadow)*oo;
}
V beyond(V p,V ray){
 float a=sq(ray.x)+sq(ray.z),b=dot(p,ray)-p.y*ray.y,c=sq(p.x)+sq(p.z)-sq(9.16f);
 float t=(sqrtf(max(.001f,b*b-a*c))-b)/(a+1e-12f);
 return wall(p+ray*t);
}
// Each segment terminates on the first of the other mirror, the dancer, the stage and the outer wall.
V path(Stage& d,V p,V dir){
 int j=p.x>0?1:-1;
 V trans{1,1,1},haze{};
 for(int bounce=0;bounce<12;bounce++){
    V n=normal(j);
    if(dot(n,dir)>0)return rgb(0x662a28);
    if(control&&bounce>=1)return haze+trans*rgb(0x34464e);
    dir=reflect(dir,n);
    trans=trans*V{.939f,.968f,.982f};haze+=V{2.3f,2.4f,2.8f};
    j=-j;
    V nextNormal=normal(j),line=panel(j);
    float den=dot(nextNormal,dir);
    float dist=den<-.000001f?-dot(nextNormal,p)/den:1e4f;
    V next=p+dir*dist;
    float along=dot(line,next);
    if(dist<.0001f||along<0||along>L||next.y<.039f||next.y>H)dist=1e4f;
    float floorT=dir.y<-.00001f?-p.y/dir.y:1e4f;
    float far=min(floorT,dist);
    auto hit=player.ray(p,dir,far);
    if(hit.i>=0)return haze+trans*player.bounce(d,p,dir,hit);
    if(floorT<dist&&floorT<20){
       V q=p+dir*floorT;
       if(q.x*q.x+q.z*q.z<sq(9.16f))return haze+trans*stage(d,q);
    }
    if(dist>100)return haze+trans*beyond(p,dir);
    float k=min(min(along,L-along),min(next.y-.039f,H-next.y));
    if(k<.017f)return haze+trans*gold*(.796f+.29f*sin(next.y*14));
    p=next;
 }
 return deep;
}
void room(Stage& d){
 d.grid(SLATE,16,16,[&](float u,float v){V q{(u-.5f)*14,0,(v-.5f)*14};return Vertex{q,cream,q};});
 d.grid(LETTER,92,8,[&](float u,float v){
   V p{9.16f*sinf(tau*u),6.91f*v,9.16f*cosf(tau*u)};
   return Vertex{p,teal,p};},true);
 d.bar(METAL,{0,.011f,0},{0,H+.038f,0},.013f,gold);
 for(int j:{-1,1}){
   V line=panel(j),N=normal(j);
   auto A=[&](float x,float y,float z=0.f){return line*x+Y*y+N*z;};
   d.grid(GLASS,7,7,[&](float u,float v){V q=A(u*L,.039f+(H-.039f)*v);return Vertex{q,teal,q,N};});
   for(float h:{.029f,H}){
     d.bar(METAL,A(0,h),A(L,h),.046f,gold,9);
     d.bar(WOOD,A(0,h,-.079f),A(L,h,-.079f),.084f,red,7);
   }
   d.bar(WOOD,A(L,0),A(L,H),.099f,red,12);
   d.bar(METAL,A(L-.082f,0,.059f),A(L-.082f,H,.059f),.027f,gold,9);
   for(int k=0;k<16;k++){
      float y=.173f+.193f*k;
      d.ell(METAL,A(L,y,.099f),gray(.048f),gold,{},11);
   }
   d.ell(METAL,A(L,H),gray(.154f),gold);
   d.bar(WOOD,A(L,0,-.068f),A(L,H,-.068f),.043f,deep);
 }
}
void clog(Stage& d,V p,M B,int j,float lift){
 d.globe(WOOD,27,16,[&](V q,float u,float v){
    float h=pow4(max(0.f,q.z));
    V a{q.x*(.121f+.024f*q.z),q.y*.107f+.079f*h,.243f*q.z+.038f};
    return Vertex{p+B*a,yellow,a};});
 d.ell(WOOD,p-B.y*.054f+B.z*.047f,{.126f,.042f,.223f},hair,B,21);
 d.ell(WOOD,p-B.y*.056f-B.z*.092f,{.098f,.051f,.097f},hair,B,16);
 d.tube(MATTE,16,6,[&](float u){
   return p+B*V{.113f*cosf(u*pi),.104f*sinf(u*pi),.119f};},red,.018f);
 d.ell(CLOTH,p+B*V{0,.072f,-.034f},{.104f,.062f,.139f},red,B,15);
}
void puppet(Stage& d,float f,float close,float release){
 float a=f*pi/9;
 float bend=bell((f-96)/3),step=sin(a);
 float breath=abs(step)*.062f;
 float pivot=.174f*sinf(a*.5f)+.411f*sinf(a*.25f)+.379f*release;
 float jump=.179f*bell((f-103)/4.2f);
 float sway=.057f*sin(a+.4f);
 auto floorPos=[&](float t){return V{.188f*sin(.079f*t)*(1-s(6,62,t)+s(99,133,t)),0,1.499f+.099f*cosf(t*.143f)*(1-s(8,55,t))};};
 float x=.052f*step+floorPos(f).x;
 float z=floorPos(f).z;
 V hip{x,.767f+breath-.111f*bend+jump,z};
 M A=ry(pivot)*rz(sway-.128f*bend);
 auto P=[&](float x,float y,float z){return hip+A*V{x,y,z};};
 for(int j:{-1,1}){
   float phase=a+(j<0?pi:0);
   float swing=powf(max(0.f,sinf(phase)),1.36f)*(1-s(123,137,f));
   float k=pulse(84,91,92,96,f)*(j>0);
   float latch=pulse(85,92,99,108,f)*(j>0);
   float phase01=frac(phase/tau);
   float t=f-phase01*18;
   V centre=mix(floorPos(t-4.5f),floorPos(t+13.5f),s(0,.5f,phase01));
   V foot=centre+V{j*.141f+j*.119f*swing,.105f+swing*.161f+jump,.104f*sinf(phase+.24f)*swing};
   foot=mix(foot,V{.338f,.105f+.173f*k+.157f*pulse(96,102,103,108,f),1.883f},latch);
   swing*=1-latch;
   d.prints[j>0]=foot;
   V knee=mix(P(.126f*j,0,0),foot,.541f)+A*V{.047f*j,0,.114f+.178f*swing};
   d.bar(CLOTH,P(.126f*j,0,0),knee,.081f,cream,12);
   d.bar(CLOTH,knee,foot,.087f,cream,13,.063f);
   for(int k=0;k<3;k++){
      float q=k*.19f;
      d.bar(CLOTH,mix(knee,foot,.19f+q),mix(knee,foot,.26f+q),.086f-.017f*q,teal,11);
   }
   M shoe=ry(.278f*j+pivot*.437f)*rx(-.521f*swing-.411f*k);
   clog(d,foot,shoe,j,swing);
 }
 // Ruffled skirt and apron share one rotating seam with staggered hems.
 auto skirt=[&](float u,float v){
    float angle=tau*u+.171f*sinf(a-.912f*v)*v,groove=cosf(15*angle);
    float radius=.171f+.281f*powf(v,.76f)+.031f*groove*v;
    return V{cosf(angle)*radius,.169f-.423f*v+.043f*sinf(7*angle)*v+.041f*step*cosf(angle)*v,sinf(angle)*radius};};
 d.grid(CLOTH,85,13,[&](float u,float v){
   V q=skirt(u,v);return Vertex{hip+A*q,red,q};},true);
 for(float v:{.721f,.782f,.938f,1.f})d.tube(CLOTH,87,6,[&](float u){return hip+A*skirt(u,v);},v<.77f?yellow:cream,.013f);
 d.grid(CLOTH,26,9,[&](float u,float v){
    V q=skirt(.119f+.26f*u,.87f*v);
    q.x*=1.057f;q.z*=1.066f;
    float stripe=.5f+.5f*cosf(7*tau*u);
    return Vertex{hip+A*q,mix(cream,teal,stripe*.381f),q};});
 d.globe(CLOTH,26,16,[&](V q,float u,float v){
    V t{q.x*(.19f+.039f*q.y),q.y*.31f+.358f,q.z*.131f};return Vertex{hip+A*t,deep,t};});
 for(int i=0;i<3;i++)d.ell(METAL,P(0,.243f+.092f*i,.131f),gray(.021f),gold,{},9);
 d.ell(CLOTH,P(0,.581f,0),{.199f,.089f,.173f},cream,A,22);
 for(int j:{-1,1}){
   V shoulder=P(.184f*j,.524f,.014f);
 
   V wrist=P(j*(.452f+.156f*(1-close)),.713f+.218f*cosf(a*.5f+j)+.142f*close,.203f+.104f*sin(a*.55f+j));
   V axis=norm(wrist-shoulder);
   float length=min(.57f,len(wrist-shoulder));
   wrist=shoulder+axis*length;
   V elbowDir=A*V{.644f*j,-1.f,-.384f};
   V elbow=mix(shoulder,wrist,.487f)+norm(elbowDir-axis*dot(axis,elbowDir))*sqrtf(max(.0003f,sq(.291f)-sq(length*.5f)));
   M hand=orient(A.z,Y+axis*.581f)*rz(-.445f*j+.123f*cosf(a));
   d.ell(CLOTH,shoulder,{.122f,.135f,.122f},cream,A,17,.047f);
   d.lens(CLOTH,shoulder,elbow,.115f,.112f,cream,A.z,.311f,13,-.263f);
   d.ell(CLOTH,elbow,gray(.074f),cream,A,13);
   d.bar(WOOD,elbow,wrist,.053f,skin,12,.039f);
   d.ell(WOOD,wrist,{.066f,.073f,.05f},skin,hand,14);
   d.ell(WOOD,wrist+hand*V{-j*.049f,.023f,.021f},{.031f,.052f,.034f},skin,hand*rz(j*.57f),10);
   for(int i=-1;i<=1;i++)d.ell(WOOD,wrist+hand*V{i*.033f,.074f,.02f},{.021f,.047f,.021f},skin,hand*rz(-.196f*i),8);
 }
 float gasp=pulse(105,115,130,141,f);
 M B=A*ry(-pivot*.591f-.181f*sinf(a*.25f)+.666f*gasp*sin(.228f*(f-112)))*rz(-.081f*step-.136f*gasp)*rx(.081f*cosf(a)+.281f*bend);
 V head=P(0,.822f-.031f*bend,.013f);
 auto Q=[&](float x,float y,float z){return head+B*V{x,y,z};};
 d.globe(WOOD,32,19,[&](V q,float u,float v){
    V t{.251f*q.x*(1+.074f*q.y),.283f*q.y,.237f*q.z};
    return Vertex{head+B*t,skin,t};});
 d.ell(CLOTH,Q(0,.061f,-.099f),{.272f,.261f,.179f},hair,B,23,.116f);
 for(int j:{-1,1}){
   d.lens(CLOTH,Q(.027f*j,.263f,.137f),Q(.237f*j,.036f,.087f),.121f,.094f,hair,B.z,.65f,13,-.247f);
   d.ell(WOOD,Q(j*.232f,-.038f,0),{.047f,.061f,.046f},skin,B,12);
   for(int k=0;k<6;k++){
     V q=Q(j*(.239f+.031f*sin(3.14f*k)+.012f*k),-.081f-k*.052f,-.078f-.053f*cosf(a-k*.38f));
     d.ell(CLOTH,q,{.062f-k*.004f,.059f,.056f},hair,B*rz(j*.42f),11);
     if(k==5)d.ell(CLOTH,q-Y*.043f,{.091f,.039f,.067f},yellow,B,11);
   }
   V eye=Q(.101f*j,.002f,.211f);
   float o=1-.91f*bell((f-96)/3.1f);
   d.ell(EYE,eye,{.037f,.047f*o,.029f},ink,B,18);
   d.ell(BRIGHT,eye+B*V{-.012f,.017f*o,.028f},gray(.01f),cream,B,8);
   d.ell(WOOD,Q(.144f*j,-.081f,.177f),{.061f,.037f,.018f},rgb(0xe97355),B*ry(j*.559f),13);
   d.tube(CLOTH,8,5,[&](float u){return Q(j*(.054f+.104f*u),.066f+.016f*sinf(pi*u)+.046f*gasp,.24f-.058f*u);},hair,.011f,.007f);
 }
 d.ell(WOOD,Q(0,-.042f,.234f),{.042f,.032f,.029f},skin,B,14);
 float smile=.075f-.063f*gasp;
 d.stroke(WOOD,Q(-smile,-.107f,.211f),Q(-smile*.5f,-.157f,.211f),Q(smile*.55f,-.157f,.211f),Q(smile,-.106f,.211f),ink,.01f);
 if(gasp>.01f)d.ell(MATTE,Q(0,-.121f,.218f),V{.034f,.046f,.011f}*gasp,ink,B,16);
 d.ell(CLOTH,Q(0,.213f,-.014f),{.317f,.089f,.269f},cream,B,26);
 d.ell(CLOTH,Q(0,.291f,-.019f),{.201f,.146f,.211f},teal,B,22);
 d.ring(CLOTH,Q(0,.281f,-.021f),B*rx(pi/2),.201f,.017f,yellow,28,7);
}
void perform(Stage& d){
 float f=d.frame,close=s(7,68,f),release=s(96,126,f);
 float k=close*(1-release),rebound=bell((f-128)/5);
 theta=.889f-.519f*close+1.584f*release+.117f*rebound;
 V aim{0,.953f,.883f+.66f*release};
 d.view(aim+V{.411f-.771f*close+.578f*release,1.224f+.692f*k-.686f*release,5.811f},aim,5.417f+.817f*k-1.021f*release,aim,8,.034f*sinf(f*.057f));
 d.sun({-.61f,1.153f,.689f},{0,1,1.31f},7.619f);
 d.ambient=.393f;d.fill=.156f;d.key={1.098f,.97f,.77f};d.edge={.731f,.321f,.19f};d.sky=rgb(0x95bae4);d.ground=rgb(0xe47e5a);d.keep=3.94f;d.vignette=.397f;d.bloom=.068f;
 puppet(d,f,k,release);
 V catchPoint{.338f,.046f-.068f*s(93,96,f),1.883f};
 d.ell(METAL,catchPoint,{.131f,.068f,.139f},gold,{},17);
 d.ring(METAL,{.338f,.018f,1.883f},rx(pi/2),.179f,.021f,gold,24);
 player.make(d,0,d.faces.size());
 room(d);
}
}
