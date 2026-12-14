struct Performance{
 float f,pose,angle,wince,scare,exclaim,chuckle,grin,latch,lid,leap,tilt,hat,open,blink,release,nod;
 Space cabinet,figure,head,hatSpace,jack;
 V shoulder,wrist,palm,elbow,knob,centre,look;
};
Performance action(float f){
 Performance p{};
 // Expose body and sets separately. Most poses are held for two frames.
 float t=p.pose=2*floorf(f*.5f);
 p.f=f;
 float wind=s(-8,49,t);
 float anticipate=p.wince=pulse(32,54,55,62,t);
 float jump=p.scare=pulse(58,66,69,106,t);
 float laughter=p.chuckle=pulse(89,108,127,143,t);
 float grin=p.grin=s(88,111,t);
 float chuck=laughter*(.5f+.5f*sinf(t*.731f));
 p.nod=.061f*chuck-.046f*grin;
 p.lid=s(53,61,f)*(1.963f+.149f*bell((f-61)/2.8f));
 p.latch=s(51,54,f);
 p.release=s(54,68,t);
 p.exclaim=pulse(58,64,74,96,f);
 p.open=.031f+.121f*p.exclaim+grin*(.074f+.047f*sinf(.927f*f));
 p.blink=bell((t-19.84f)/2.71f)+bell((t-53.73f)/3.221f)+.91f*bell((t-114.1f)/3.52f);
 p.cabinet={{.874f,.049f,.162f},ry(-.201f)};
 p.centre=p.cabinet(-.076f,.372f,.552f);
 p.angle=-1.372f+tau*1.926f*wind;
 p.knob=p.centre+p.cabinet.B*(wheel(p.angle)*.172f+Z*.151f);
 float age=max(0.f,f-57);
 float oscillation=expf(-.062f*age)*sinf(.382f*age);
 float rise=s(57,65,f);
 float y=p.leap=.239f+rise*(1.254f+.398f*expf(-.061f*max(0.f,f-65))*cosf((f-65)*.476f));
 float bow=pulse(99,114,117,139,t);
 p.tilt=.113f*sinf(13*age*.013f)*rise+.559f*oscillation;
 p.jack=p.cabinet.child({-.086f*rise+.17f*oscillation,y-.102f*bow,.04f+.074f*rise},ry(-.447f)*rz(p.tilt+.113f*bow)*rx(.351f*bow-.103f*rise));
 p.look=mix(p.knob,p.jack.p,s(39,58,t));
 p.figure={{-.881f+.036f*sinf(p.angle)*(1-p.release),.05f-.042f*chuck,-.196f},ry(.569f+.088f*wind)*rz(-.143f-.162f*anticipate+.143f*jump-.047f*grin)*rx(.093f-.143f*jump)};
 V neck=p.figure(0,1.073f,-.029f);
 float pitch=.263f+.073f*anticipate-.359f*jump-.221f*grin+p.nod;
 M H=ry(.738f+.178f*anticipate-.197f*jump+.117f*grin)*rx(pitch)*rz(-.083f+.167f*jump+.101f*grin);
 p.head={neck+H*V{0,.448f,.049f}+V{-.153f*jump,.081f*jump,0},H};
 p.hat=.265f*powf(max(0.f,sinf(pi*sat((f-62)/14))),1.19f)+.055f*bell((f-78)/1.679f);
 p.hatSpace=p.head.child({-.071f,.373f+p.hat,-.072f},rz(.133f-.931f*p.hat-.043f*chuck)*rx(-.087f));
 p.shoulder=p.figure(-.388f,.746f,0);
 V handRest=p.head(-.294f,-.655f,.411f)+Z*.053f;
 V handJump={-.631f,1.031f,.729f};
 p.palm=mix(p.knob+V{-.076f,-.011f,.079f},mix(handRest,handJump,jump),p.release);
 p.wrist=p.palm+V{-.157f,-.059f,-.023f};
 // Intersect the two bone spheres. Swing the elbow around their common
 // circle to clear the desktop, retaining both lengths through recovery.
 V a=p.shoulder,b=p.wrist,n=norm(b-a);
 V side=norm(cross(n,Y)),up=cross(side,n);
 float h=sqrtf(max(.0001f,sq(1.067f)-.25f*len2(b-a)));
 V mid=(a+b)*.5f;
 float k=clamp((mid.y-.171f)/(h*max(.02f,up.y)),.016f,.871f);
 p.elbow=mid+(side*sqrtf(1-k*k)-up*k)*h;
 return p;
}
void stageBox(Stage&d,const Performance&p){
 Space a=p.cabinet;
 auto block=[&](V pos,V half,V c,int m=WOOD){d.box(m,a(pos),half,c,a.B);};
 for(int i:{-1,1}){
    block({i*.491f,.389f,0},{.036f,.374f,.459f},brick);
    block({0,.393f,i*.435f},{.518f,.376f,.041f},brick);
    for(int j:{-1,1}){
       d.ell(GOLD,a(.448f*i,.014f,.407f*j),{.072f,.064f,.072f},brass,a.B,13);
       d.solid(GOLD,a(i*.501f,.071f,.452f*j),a(i*.501f,.764f,.452f*j),.043f,brass,-1,10);
       for(float y:{.168f,.653f})bead(d,GOLD,a(i*.494f,y,.488f*j),.026f,bright,9);
    }
 }
 block({0,.061f,0},{.557f,.051f,.496f},mahogany);
 block({0,.109f,0},{.563f,.019f,.504f},brass,GOLD);
 for(int j=0;j<4;j++)for(int i=0;i<5;i++){
    V q={-.368f+.186f*i,.196f+j*.142f,.478f};
    d.box(PAINT,a(q),{.061f,.061f,.005f},(i+j)%2?coal:claret,a.B*rz(pi*.25f));
    if((i+j)%2==0)bead(d,GOLD,a(q+Z*.007f),.014f,bright,8);
 }
 for(int i=0;i<2;i++){
    float y=.134f+.578f*i;
    for(int j:{-1,1}){
       block({.517f*j,y,0},{.024f,.023f,.466f},brass,GOLD);
       block({0,y,.464f*j},{.53f,.022f,.023f},brass,GOLD);
    }
 }
 Space top=a.child({0,.768f,-.466f},rx(-p.lid));
 d.box(WOOD,top(0,.043f,.471f),{.563f,.059f,.509f},brick,top.B);
 d.box(GOLD,top(0,.079f,.471f),{.571f,.017f,.518f},bright,top.B);
 d.box(CLOTH,top(0,-.017f,.47f),{.483f,.01f,.411f},ink,top.B);
 d.ring(GOLD,top(0,-.031f,.47f),top.B*rx(pi/2),.344f,.016f,brass,47,6);
 for(int i=0;i<12;i++){
    V q=cycle(i*pi/6)*.298f;
    bead(d,GOLD,top(q+V{0,-.035f,.47f}),.027f,bright,8);
 }
 Space catchPlate=a.child({0,.773f,.496f},rx(-p.latch*1.684f));
 d.box(GOLD,catchPlate(0,-.043f,0),{.102f,.058f,.023f},brass,catchPlate.B);
 d.ell(PAINT,catchPlate(0,-.056f,.021f),{.021f,.039f,.007f},ink,catchPlate.B,10);
 V pivot=p.centre;
 d.ring(GOLD,pivot-a.B.z*.061f,a.B,.126f,.022f,bright,26,6);
 d.solid(GOLD,pivot-a.B.z*.091f,pivot+a.B.z*.017f,.088f,brass,-1,17);
 V hub=p.knob-a.B.z*.151f;
 d.bar(GOLD,pivot,hub,.039f,bright,12,.028f);
 d.solid(GOLD,hub,p.knob,.024f,brass,-1,10);
 d.ell(WOOD,p.knob,{.061f,.061f,.096f},mahogany,a.B,14);
 bead(d,GOLD,p.knob+a.B.z*.089f,.026f,bright);
}
void topper(Stage&d,Space A,float k,V paint){
 auto section=[&](Sec b){return Sec{b.y*k,b.w*k,b.d*k,b.z*k,b.x*k};};
 turn(d,CLOTH,A,paint,{section({-.041f,.156f,.146f}),section({-.029f,.471f,.419f}),section({0,.519f,.469f}),section({.036f,.477f,.421f}),section({.039f,.249f,.216f})},39,16);
 turn(d,CLOTH,A,paint,{section({.028f,.342f,.324f}),section({.249f,.293f,.281f,-.011f}),section({.428f,.348f,.332f,-.024f,-.014f}),section({.493f,.368f,.344f,-.029f,-.019f}),section({.517f,.319f,.311f,-.031f,-.017f}),section({.519f,.001f,.001f,-.031f,-.017f})},38,22);
 turn(d,SILK,A,claret,{section({.052f,.343f,.323f}),section({.161f,.326f,.317f,-.011f})},37,4);
 d.ring(GOLD,A(-.131f*k,.106f*k,.303f*k),A.B*ry(-.448f),.069f*k,.012f*k,bright,19,6);
 bead(d,GOLD,A(-.134f*k,.106f*k,.301f*k),.032f*k,bright);
}
void toy(Stage&d,const Performance&p){
 Space a=p.jack;
 V base=p.cabinet(0,.273f,.004f),head=a(0,-.269f,-.029f);
 float amplitude=.113f;
 auto spring=[&](float t){
   float phi=16*pi*t;
   V path=bez(base,mix(base,head,.5f)+X*(p.tilt*.248f),head,t);
   return path+cycle(phi)*amplitude*(1-.57f*s(.91f,1,t));
 };
 if(p.f>56){
    d.tube(METAL,231,8,spring,rgb(0x97869a),.024f);
    d.solid(GOLD,a(0,-.294f,-.023f),a(0,-.249f,-.023f),.116f,brass,.146f,19);
    d.ring(GOLD,a(0,-.251f,-.023f),a.B*rx(.5f*pi),.139f,.012f,bright,24,6);
    d.solid(METAL,a(0,-.261f,-.026f),a(0,-.061f,-.061f),.061f,ash,.081f,14);
    for(int j:{-1,1}){
      d.solid(CHIN,a(.091f*j,-.211f,-.046f),a(.107f*j,-.079f,-.048f),.041f,skull,.031f,12);
    }
 }
 // The skull, sockets, hinged chin and hat all fit under the closed lid.
 turn(d,CHIN,a,skull,{{-.128f,.101f,.071f,.089f},{-.086f,.182f,.151f,.041f},{-.043f,.244f,.193f,.007f},{.066f,.251f,.213f},{.138f,.21f,.187f},{.221f,.128f,.119f},{.233f,.003f,.002f}},32,23);
 float chatter=0;
 if(p.f>=66)chatter=.036f+.027f*sinf(1.07f*p.f)+.029f*pulse(76,81,86,95,p.f);
 Space jaw=a.child({0,-.127f,-.041f},rx(.062f+2.76f*chatter));
 d.ell(CHIN,jaw(0,-.076f,.123f),{.146f,.044f,.131f},skull,jaw.B,23);
 for(int i=-2;i<=2;i++){
   d.ell(CHIN,a(.047f*i,-.123f,.161f-.012f*i*i),{.021f,.029f,.029f},bone,a.B,10);
   d.ell(CHIN,jaw(.049f*i,-.048f,.233f-.014f*i*i),{.022f,.029f,.03f},bone,jaw.B,12);
 }
 for(int j:{-1,1}){
    float x=j*.102f;
    d.ell(PAINT,a(x,.013f,.178f),{.081f,.082f,.031f},ink,a.B*ry(j*.463f),24);
    if(p.f>62)bead(d,BRIGHT,a(x-.008f,.026f,.213f),.017f,V{537,259,54});
    d.ell(PAINT,a(j*.016f,-.072f,.202f),{.015f,.024f,.011f},coal,a.B*rz(-j*.26f),12);
 }
 topper(d,a.child({.023f,.167f,-.017f},rz(-.19f)),.572f,coal);
}
