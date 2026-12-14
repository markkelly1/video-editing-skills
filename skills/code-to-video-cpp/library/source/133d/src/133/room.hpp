void candle(Stage&d,float f){
 V p=candlePoint;
 V base={p.x,.123f,p.z};
 d.solid(GOLD,base-Y*.123f,base-Y*.071f,.259f,brass,.151f,24);
 d.solid(GOLD,base-Y*.083f,base+Y*.599f,.066f,brass,.029f,16);
 for(float y:{.046f,.499f,.573f})d.ell(GOLD,base+Y*y,{.106f,.072f,.106f},bright,{},17);
 d.ell(GOLD,base+Y*.623f,{.195f,.041f,.195f},brass,{},23);
 d.solid(CHIN,base+Y*.656f,p-Y*.126f,.098f,wax,.102f,23);
 for(int i=0;i<12;i++){
    float l=.132f*rnd(i*877);
    d.ell(CHIN,p+cycle(i*2.399f)*.093f-Y*(.123f+l),{.023f,l+.004f,.026f},wax,{},12);
 }
 d.bar(INK,p-Y*.163f,p,.01f,ink,7);
 d.loft(BRIGHT,14,11,[&](float t){
   float r=.049f*powf(max(.001f,sinf(pi*t)),.63f)*(1.44f-t);
   V q=p+Y*(-.109f+.259f*t)+X*(.053f*sinf(.417f*f+t*5)*sq(t));
   return Vertex{q,V{596,298,71}*(1.26f-.312f*t),{r,r,0}};
 });
}
void room(Stage&d,float f){
 for(int i=0;i<4;i++){
    V q={0,-.161f,.39f*i+.457f};
    d.box(WOOD,q,{4.681f,.149f,.192f},mahogany*(.82f+.24f*rnd(i+11)));
 }
 d.box(WOOD,{2.121f,-.161f,-.171f},{2.113f,.149f,.433f},mahogany*.869f);
 d.box(WOOD,{-1.403f,-.162f,.237f},{1.441f,.148f,.024f},mahogany);
 d.box(PANE,{0,1.144f,-3.019f},{7.11f,3.127f,.112f},rgb(0x51253d));
 for(int i=-18;i<=18;i++){
    float x=i*.291f;
    d.box(PANE,{x,1.53f,-2.861f},{.027f,3.4f,.021f},rgb(0x9d5647));
    for(int j=-2;j<7;j++){
       V q={x+.142f,.632f*j,-2.872f};
       d.box(PANE,q,{.047f,.098f,.014f},rgb(0x90505a),rz(.751f));
    }
 }
 // A warped lattice at camera left and a softly focused shelf of bottles.
 M r=rz(-.108f);
 Space window={{-2.367f,1.889f,-2.69f},r};
 d.box(PANE,window(),{1.141f,1.941f,.061f},V{111,247,351},r);
 for(int i=-2;i<=2;i++){
    float t=i*.538f;
    d.box(PANE,window(t,0,.118f),{abs(i)==2?.104f:.034f,1.898f,.057f},coal,r);
 }
 for(float h:{-1.736f,-.628f,.044f,1.476f})d.box(PANE,window(0,h,.128f),{1.104f,.052f,.079f},coal,r);
 for(int j=0;j<3;j++){
    Space shelf={{1.697f,.133f+j*1.293f,-2.263f},rz(.059f-.061f*j)};
    d.box(PANE,shelf(),{2.14f,.094f,.39f},mahogany,shelf.B);
    for(int i=0;i<11;i++){
       float x=(i-5)*.369f;
       float w=.108f+.039f*rnd(j*119+i);
       float h=.32f+.501f*rnd(102*j+43*i);
       V c=mix(plaid,teal,rnd(i*89+j*666));
       Space bottle=shelf.child({x,.073f,.133f});
       turn(d,PANE,bottle,c,{{0,w,w},{.58f*h,w,w},{.73f*h,.047f,.047f},{h,.043f,.043f}},11,9);
       d.solid(PANE,bottle(0,h-.061f,0),bottle(0,h+.047f,0),.056f,brass,-1,10);
       d.ell(PANE,bottle(0,.34f*h,w),{.079f,.071f,.014f},i%3?brass:ivory,bottle.B,9);
    }
 }
 // Leather spines, tarnished corners and cut pages.
 for(int i=0;i<3;i++){
    Space book={{-2.393f+.063f*bipolar(11*i),.074f+i*.161f,.669f+.032f*i},ry(.21f*bipolar(i*13)+.04f*i)};
    V leather=i==0?claret:i==1?pine:mahogany;
    d.box(CLOTH,book(),{.376f,.058f,.282f},wax,book.B);
    for(int j:{-1,1})d.box(WOOD,book(0,j*.068f,0),{.401f,.017f,.302f},leather,book.B);
    d.ell(WOOD,book(0,0,.286f),{.404f,.082f,.054f},leather,book.B,18);
    for(int j:{-1,1})d.box(GOLD,book(.251f*j,0,.321f),{.014f,.064f,.008f},brass,book.B);
 }
 candle(d,f);
 for(int k=0;k<115;k++){
    int t=k*87;
    V q={3.84f*bipolar(t+1)+.109f*cosf(f*.026f+k),.485f+2.64f*rnd(t+11)+.157f*sinf(f*.018f+2.311f*k),-.651f-1.327f*rnd(t+19)};
    bead(d,SPECK,q,.004f+.009f*rnd(t+71),V{381,249,163}*(.65f+.272f*sinf(f*.096f+k)),7);
 }
}
