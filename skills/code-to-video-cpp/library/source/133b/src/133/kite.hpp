void helm(Stage&d,Space C,float f){
 float raise=s(17,33,f)+.095f*bell((f-33)/3.7f);
 float glance=key(f,{{0,-.212f},{19,-.161f},{45,.292f},{69,.181f},{115,-.186f},{143,-.297f}});
 Space a=C.child({0,1.122f+.083f*raise,.148f},ry(glance)*rx(.414f-.478f*raise-.139f*ascend));
 plate(d,a,{.441f,.397f,.367f},alabaster,.159f,PAINT,.036f);
 plate(d,a.child({0,-.082f,.277f}),{.453f,.259f,.192f},rubber,.073f,PAINT,.079f);
 plate(d,a.child({0,.241f,.091f}),{.474f,.20f,.344f},teal,.116f,PAINT,-.057f);
 plate(d,a.child({0,.32f,.215f},rx(-.132f)),{.114f,.156f,.301f},coral,.034f,GOLD,-.199f);
 plate(d,a.child({0,.299f,.548f}),{.064f,.043f,.014f},powerOn>0?visor:petrol,.011f,BRIGHT);
 // The optical slot is a curved solid with an illuminated moving bar inside.
 for(int j:{-1,1}){
   Space brow=a.child({.207f*j,.114f,.447f},rz(j*.169f)*ry(j*.177f));
   plate(d,brow,{.275f,.083f,.109f},alabaster,.043f);
   Space lens=a.child({.194f*j,.003f,.467f},rz(j*.122f)*ry(j*.123f));
   plate(d,lens,{.198f,.058f,.044f},mix(petrol,visor,powerOn),.026f,EYE);
   plate(d,lens.child({-.012f*j,-.007f,.049f}),{.14f,.017f,.006f},mix(petrol,spark,powerOn),.004f,BRIGHT);
   Space ear=a.child({.458f*j,.012f,-.043f},ry(j*1.571f));
   drum(d,ear,.247f,.091f,rubber);
   drum(d,ear.child({0,0,.052f}),.209f,.082f,coral,GOLD,12);
   drum(d,ear.child({0,0,.113f}),.136f,.031f,steel,METAL,10);
   drum(d,ear.child({0,0,.151f}),.084f,.017f,charcoal,PAINT,10);
   for(int k=-1;k<2;k++)
      d.box(PAINT,ear(0,.037f*k,.171f),{.052f,.008f,.012f},hazard,ear.B);
   Space cheek=a.child({j*.322f,-.194f,.368f},rz(j*-.203f)*ry(j*.392f));
   plate(d,cheek,{.101f,.197f,.169f},alabaster,.065f,PAINT,.039f);
   plate(d,cheek.child({0,-.042f,.173f}),{.056f,.093f,.013f},teal,.01f);
   d.box(PAINT,cheek(0,-.047f,.196f),{.043f,.013f,.007f},navy,cheek.B);
   Space aerial=a.child({.531f*j,.26f,-.119f},rz(-j*.29f)*rx(-.34f));
   plate(d,aerial,{.051f,.22f,.073f},hazard,.022f,GOLD,-.42f);
   if(j==-1){
      d.solid(METAL,aerial(0,.179f,0),aerial(0,.621f,0),.019f,silver,.009f,8);
      bead(d,BRIGHT,aerial(0,.621f,0),.023f,orange,8);
   }
 }
 plate(d,a.child({0,-.209f,.478f},rx(.174f)),{.205f,.125f,.09f},silver,.048f,PAINT,.105f);
 vent(d,a.child({0,-.179f,.544f},rx(.24f)),.174f,.098f,4,rubber,steel);
 plate(d,a.child({0,-.347f,.443f},rx(-.141f)),{.139f,.087f,.141f},coral,.042f,GOLD,-.081f);
 float scan=powerOn*bell((f-15)/4.7f);
 if(scan>.01f){
   float x=mix(-.378f,.39f,s(8,21,f));
   V q=a(x,.031f,.598f);
   d.ell(BRIGHT,q,{.101f*scan,.065f*scan,.068f},spark*3,a.B,14);
   d.ell(BRIGHT,q,{.283f*scan,.018f*scan,.018f},spark*2,a.B,14);
 }
}
void fuselage(Stage&d,Space C,float f){
 plate(d,C.child({0,.144f,-.185f}),{1.047f,.591f,.446f},charcoal,.169f,PAINT,.071f);
 plate(d,C.child({0,.011f,.067f}),{.897f,.537f,.47f},petrol,.171f,PAINT,.201f);
 drum(d,C.child({0,.822f,.011f},rx(-pi/2)),.36f,.211f,steel,METAL);
 for(int j:{-1,1}){
    Space shoulder=C.child({j*.695f,.329f,.279f},rz(.129f*j)*ry(.31f*j));
    plate(d,shoulder,{.462f,.387f,.317f},teal,.103f,PAINT,.139f);
    plate(d,shoulder.child({0,.29f,.049f}),{.467f,.127f,.314f},silver,.086f);
    Space inlet=shoulder.child({j*.082f,-.042f,.313f});
    vent(d,inlet,.27f,.188f,5,orange,steel);
    bolts(d,inlet.child({0,0,.041f}),.247f,.151f,.018f);
    plate(d,shoulder.child({.005f,.205f,.36f}),{.284f,.043f,.032f},charcoal,.017f);
    for(int i=0;i<6;i++){
       V c=i<(int)((1-s(0,47,f))*6)?petrol:i<2?orange:hazard;
       d.box(BRIGHT,shoulder((i-2.5f)*.077f,.209f,.396f),{.029f,.019f,.005f},c,shoulder.B);
    }
    Space collar=C.child({j*.647f,.681f,-.126f},rz(j*.146f)*rx(.17f));
    plate(d,collar,{.16f,.184f,.397f},coral,.084f,GOLD);
 }
 Space core=C.child({0,.19f,.542f},rx(-.126f));
 drum(d,core,.412f,.112f,navy,PAINT,8);
 drum(d,core.child({0,0,.104f}),.349f,.082f,coral,GOLD,10);
 drum(d,core.child({0,0,.185f}),.288f,.037f,rubber,PAINT,28);
 d.ring(METAL,core(0,0,.214f),core.B,.284f,.023f,steel,32,6);
 for(int k=0;k<12;k++){
   float r=tau*k/12+f*(.025f+.007f*spread);
   Space v=core.child(wheel(r)*.204f+Z*.239f,rz(r+.236f));
   plate(d,v,{.054f,.031f,.019f},k%3?steel:hazard,.013f);
 }
 drum(d,core.child({0,0,.22f}),.14f,.05f,petrol,PAINT);
 drum(d,core.child({0,0,.266f}),.117f,.011f,mix(teal,spark,s(22,44,f)),BRIGHT);
 bead(d,BRIGHT,core(0,0,.267f),.078f,mix(steel,gray(469),s(31,47,f)));
 for(int k=0;k<3;k++){
    Space body=C.child({0,-.432f-.169f*k,.007f-.061f*k});
    plate(d,body,{.704f-.061f*k,.114f,.424f},k==2?charcoal:navy,.051f,PAINT,.028f);
    plate(d,body.child({0,.041f,.433f}),{.354f-.051f*k,.054f,.024f},k==0?hazard:steel,.014f);
 }
 plate(d,C.child({0,-1.044f,-.17f}),{.832f,.259f,.431f},silver,.109f,PAINT,.062f);
 plate(d,C.child({0,-1.139f,.258f}),{.27f,.247f,.132f},coral,.065f,GOLD,.166f);
 for(int j:{-1,1}){
    Space a=C.child({j*.604f,-1.25f,.249f},rz(j*.13f)*ry(j*.24f));
    plate(d,a,{.262f,.387f,.106f},teal,.064f,PAINT,-.149f);
    vent(d,a.child({0,-.143f,.093f}),.183f,.111f,3,navy,silver);
 }
}
void fists(Stage&d,Space a,float close,int j){
 plate(d,a.child({0,-.117f,0}),{.23f,.215f,.151f},charcoal,.056f,METAL);
 for(int k=0;k<4;k++){
   Space finger=a.child({(k-1.5f)*.112f,-.304f,.031f});
   for(int n=0;n<3;n++){
      float t=s(.11f*k,.42f+.11f*k,close);
      finger=finger.child({},rx((n==0?.62f:1.21f)*t+.147f));
      float l=(n==0?.139f:.101f)*(1-.061f*sq(k-1.5f));
      plate(d,finger.child({0,-l*.5f,0}),{.052f,l*.52f,.057f},n==0?steel:charcoal,.029f);
      finger=finger.child({0,-l,0});
   }
 }
 Space thumb=a.child({-.212f*j,-.127f,-.098f},rz(-.417f*j)*rx(.491f));
 plate(d,thumb.child({0,-.093f,0}),{.066f,.127f,.083f},steel,.039f);
 plate(d,thumb.child({.057f*j,-.232f,-.015f},rz(1.041f*j)),{.069f,.122f,.061f},charcoal,.039f);
}
void arms(Stage&d,Space C,int j,float f){
 float open=s(31+3*j,57+3*j,f);
 float fire=pulse(82,96,99,119,f);
 float close=s(29+2*j,46+2*j,f);
 float out=.049f+.286f*open+.117f*fire-.15f*ascend;
 Space shoulder=C.child({j*1.276f,.291f,-.091f},rz(j*out)*rx(-.519f+.541f*open-.26f*ascend));
 drum(d,shoulder.child({0,0,0},ry(j*pi*.5f)),.316f,.437f,steel,METAL);
 Space bell=shoulder.child({j*.177f,.113f,0});
 plate(d,bell,{.477f,.44f,.48f},alabaster,.126f,PAINT,-.048f);
 plate(d,bell.child({j*.083f,.243f,.009f}),{.526f,.174f,.511f},coral,.104f,GOLD,.036f);
 plate(d,bell.child({j*.381f,-.091f,.003f}),{.122f,.319f,.492f},teal,.052f);
 Space mark=bell.child({j*.015f,.007f,.494f},rz(j*.123f));
 plate(d,mark,{.227f,.067f,.014f},petrol,.011f);
 for(int i=-1;i<2;i++)plate(d,mark.child({i*.129f,0,.021f},rz(-.411f)),{.033f,.047f,.011f},hazard,.007f,GOLD);
 bolts(d,bell.child({0,.261f,.521f}),.287f,.064f,.013f);
 plate(d,bell.child({j*.038f,.273f,.52f}),{.208f,.041f,.012f},navy,.009f);
 for(int i=0;i<4;i++)d.box(PAINT,bell(j*(.18f-.048f*i),.271f,.542f),{.013f,.023f,.011f},alabaster,bell.B*rz(.392f*j));
 vent(d,bell.child({j*.059f,-.186f,.472f}),.246f,.071f,2,navy,steel);
 plate(d,shoulder.child({0,-.54f,0}),{.208f,.367f,.213f},navy,.041f);
 for(int n:{-1,1})strut(d,shoulder(n*.126f,-.26f,.226f),shoulder(n*.15f,-.827f,.207f),.052f);
 Space elbow=shoulder.child({0,-.883f,0});
 drum(d,elbow.child({},ry(j*1.571f)),.205f,.267f,steel,METAL);
 drum(d,elbow.child({j*.266f,0,0},ry(j*1.571f)),.157f,.037f,coral,GOLD,9);
 Space forearm=elbow.child({},ry(-j*(.614f-.264f*open))*rx(-.779f+.427f*open-.81f*fire+(.197f-.291f*j)*ascend));
 plate(d,forearm.child({0,-.487f,0}),{.303f,.383f,.312f},alabaster,.09f,PAINT,.113f);
 plate(d,forearm.child({0,-.309f,-.021f}),{.334f,.183f,.337f},teal,.091f);
 plate(d,forearm.child({0,-.811f,0}),{.294f,.081f,.317f},coral,.052f,GOLD);
 vent(d,forearm.child({0,-.523f,.314f}),.141f,.143f,3,navy,steel);
 fists(d,forearm.child({0,-.84f,0},ry(j*.683f)),close,j);
}
void leg(Stage&d,Space c,int j,float f){
 float bend=s(76,91,f)-s(94,112,f);
 Space thigh=c.child({j*.539f,-1.183f,-.159f},rz(j*(.147f+.097f*ascend))*rx(-.184f-.276f*bend-(.491f+.371f*j)*ascend));
 plate(d,thigh.child({0,-.541f,0}),{.327f,.439f,.371f},charcoal,.11f,PAINT,.087f);
 plate(d,thigh.child({0,-.517f,.142f}),{.337f,.351f,.26f},silver,.083f);
 Space knee=thigh.child({0,-1.028f,0},rx(.248f+.589f*bend+(.791f+.491f*j)*ascend));
 drum(d,knee.child({},ry(pi/2)),.301f,.327f,steel,METAL,10);
 plate(d,knee.child({0,-.107f,.274f}),{.273f,.336f,.191f},teal,.094f,PAINT,.16f);
 plate(d,knee.child({0,-.713f,-.022f}),{.363f,.511f,.404f},alabaster,.109f,PAINT,.126f);
 plate(d,knee.child({0,-.541f,-.047f}),{.38f,.11f,.426f},teal,.068f);
 vent(d,knee.child({0,-.816f,.403f}),.21f,.133f,3,navy,steel);
 Space boot=knee.child({0,-1.289f,.019f},rx(-.061f-.291f*bend+.39f*ascend));
 plate(d,boot.child({0,-.046f,.175f}),{.399f,.223f,.588f},coral,.118f,GOLD,-.023f);
 plate(d,boot.child({0,-.26f,.19f}),{.407f,.081f,.609f},navy,.056f);
}
void jet(Stage&d,Space a,float f,float amount,int j){
 for(int k=0;k<2;k++){
   float l=amount*(k?2.99f:4.17f)*(.97f+.046f*cosf(f*.868f+j+k));
   float r=(k?.214f:.223f)*amount;
   if(l<.001f)continue;
   d.grid(BRIGHT,20,18,[&](float u,float v){
      float t=v;
      float w=r*(1-v)*(.72f+.36f*cosf(v*17+f*.48f))+.051f*amount*(1-v);
      V q={w*cosf(tau*u),-l*v,w*sinf(tau*u)};
      V c=mix(k?V{511,688,866}:V{179,442,614},k?spark:V{23,133,249},v);
      return Vertex{a(q),c,q};
   },true);
 }
 for(int i=0;i<46;i++){
   float t=frac(rnd(i+832)+f*(.023f+.034f*rnd(11*i)));
   float r=(.22f+.351f*t)*amount;
   V q=cycle(i*2.399f)*r-Y*(t*t*3.51f*amount);
   d.ell(SPECK,a(q),{.008f,.048f*amount+.002f,.008f},i%3?spark:V{355,193,121},a.B,6);
 }
}
void airfoil(Stage&d,Space c,int j,float f){
 float k=s(39+3*j,69+3*j,f);
 float lock=bell((f-71-3*j)/3);
 float secondary=s(53+3*j,81+3*j,f);
 Space pivot=c.child({j*.905f,.169f,-.773f});
 Space a=pivot.child({},rz(-j*(.314f+.843f*k+.029f*lock))*rx(-.248f));
 drum(d,pivot,.27f,.191f,steel,METAL);
 plate(d,a.child({0,.797f,0}),{.186f,.828f,.197f},charcoal,.037f);
 Space outer=a.child({0,.789f+.456f*k,0});
 plate(d,outer.child({0,.768f,.023f}),{.539f,.973f,.14f},teal,.117f,PAINT,-.361f,j*.117f);
 plate(d,outer.child({-.26f*j,.797f,.131f}),{.261f,.942f,.082f},alabaster,.069f,PAINT,-.478f,.23f*j);
 plate(d,outer.child({0,1.654f,.024f}),{.352f,.183f,.173f},coral,.084f,GOLD,-.174f);
 for(int i=0;i<4;i++)d.box(PAINT,outer(j*(.336f-.02f*i),.176f+.191f*i,.156f),{.087f,.022f,.015f},navy,outer.B*rz(-.27f*j));
 for(int t=0;t<3;t++){
    Space panel=outer.child({-.171f*j,.279f+.411f*t,.214f},rz(-.196f*j));
    d.box(PAINT,panel(),{.063f,.014f,.009f},navy,panel.B);
    d.box(PAINT,panel(0,.063f,0),{.063f,.019f,.009f},orange,panel.B);
 }
 Space turbine=outer.child({j*.557f,.639f,.036f},rz(j*(.169f+1.168f*secondary)));
 plate(d,turbine,{.24f,.893f,.201f},charcoal,.079f,PAINT,-.117f);
 plate(d,turbine.child({0,.473f,0}),{.254f,.504f,.227f},coral,.11f,GOLD,-.142f);
 vent(d,turbine.child({0,.473f,.218f}),.173f,.24f,5,rubber,silver);
 drum(d,turbine.child({0,-.89f,0},rx(1.571f)),.237f,.14f,steel,METAL,10);
 drum(d,turbine.child({0,-1.009f,0},rx(1.571f)),.269f,.075f,navy,PAINT,10);
 if(boost>0)jet(d,turbine.child({0,-1.057f,0}),f,boost,j);
 Space thruster=c.child({j*1.226f,-.523f,-.74f},rz(j*(-.086f-.141f*spread)));
 plate(d,thruster,{.388f,.86f,.344f},petrol,.129f);
 drum(d,thruster.child({0,-.879f,0},rx(1.571f)),.351f,.269f,steel,METAL,10);
 drum(d,thruster.child({0,-1.101f,0},rx(1.571f)),.377f,.113f,charcoal,PAINT,10);
 if(boost>0)jet(d,thruster.child({0,-1.155f,0}),f,boost*.763f,j);
 Space fin=pivot.child({},rz(-j*(.231f+.411f*secondary))*rx(-.32f));
 plate(d,fin.child({0,1.322f,-.199f}),{.213f,1.034f,.163f},teal,.074f,PAINT,-.384f,.056f*j);
 plate(d,fin.child({0,2.239f,-.195f}),{.154f,.18f,.17f},hazard,.046f,GOLD,-.312f);
 strut(d,c(j*.613f,.221f,-.799f),a(0,.909f,.22f),.093f);
}
void robot(Stage&d,float f){
 float brace=pulse(77,90,92,112,f);
 Space C={{0,-.307f*brace,.066f*brace},ry(-.112f+.242f*s(15,56,f)-.138f*ascend)*rx(.117f-.073f*spread+.249f*brace+.154f*ascend)*rz(.029f*spread-.083f*ascend)};
 helm(d,C,f);fuselage(d,C,f);
 for(int j:{-1,1}){
    arms(d,C,j,f);leg(d,C,j,f);airfoil(d,C,j,f);
 }
}
