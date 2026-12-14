void palace(Stage&d,V p,float w,float h,int seed){
 V stone=mix(rgb(0x453270),rgb(0x426e99),rnd(seed));
 d.solid(PANE,p-Y*5,p,w,stone,-1,15);
 d.solid(PANE,p-Y*.19f,p,w*1.224f,stone,-1,15);
 d.solid(PANE,p,p+Y*h,w*1.36f,rgb(0x23346c),.011f,15);
 d.solid(PANE,p+Y*h,p+Y*(h+.39f),.019f,gold,.004f,7);
 bead(d,BRIGHT,p+Y*h,.048f,V{366,185,83});
 for(int j=0;j<3;j++){
   for(int i=-3;i<=3;i++){
      V q=p+cycle(.43f*i)*(w+.01f)-Y*(.461f+j*.58f);
      d.ell(BRIGHT,q,{.031f,.112f,.036f},rnd(seed+i*72+j*12)<.34f?V{109,118,175}:V{427,203,87},ry(i*.43f),9);
   }
 }
}
void garden(Stage&d,float f){
 for(int i=0;i<263;i++){
    float x=11*bipolar(i*677),y=6.1f*rnd(i*1311)-.42f,z=-10.11f-3.1f*rnd(i+893);
    bead(d,SPECK,{x,y,z},.006f+.036f*sq(rnd(i*844)),V{236,296,492}*(.641f+.271f*sinf(.091f*f+i)),7);
 }
 V base={3.083f,.719f,-7.477f};
 palace(d,base,.45f,1.78f,143);palace(d,base+V{.738f,-.302f,.351f},.335f,1.177f,731);
 palace(d,base+V{-.688f,-.257f,-.313f},.252f,1.151f,613);
 palace(d,base+V{-.328f,-.274f,.452f},.272f,1.06f,937);
 palace(d,base+V{.296f,.11f,-.672f},.279f,1.322f,171);
 for(int i=0;i<101;i++){
    float x=7.92f*bipolar(i*7721),z=-5.33f-2.11f*rnd(i+931);
    float h=.14f+.187f*sinf(x*3)+.16f*bipolar(i*661);
    d.ell(PANE,{x,-1.011f,z},{.53f,.71f+h,.391f},mix(rgb(0x102443),rgb(0x114457),rnd(i*44)),{},10);
    bead(d,BRIGHT,{x,-.261f+h,z+.328f},.029f+.043f*sq(rnd(i*56)),V{473,201,77},9);
 }
 for(int j:{-1,1}){
    V start{j*1.62f,-.68f,-.98f};
    for(int i=0;i<13;i++){
       V p=start+V{j*(.501f*bipolar(j*12+i*551)+.177f),1.212f*rnd(i*96+j)+.094f*j,.36f*bipolar(i*214)};
       V b=p+V{.22f*bipolar(998*i),-1.31f,.122f};
       auto stem=[&](float t){return bez(p,p+V{.218f*bipolar(i*112+19),-.136f,.021f},b,t);};
       d.tube(PANE,11,6,stem,rgb(0x225161),.0131f);
       for(int k=0;k<6;k++){
          M A=ry(2.399f*k+i*2.14f);
          d.ell(LEAF,stem(.051f+.073f*k)+A.z*.094f,{.067f,.024f,.149f},rgb(0x245778),A*rx(-.52f+.301f*bipolar(157*i+k)),9);
       }
       for(int k=0;k<11;k++){
          M A=rz(.376f*bipolar(i*412))*ry(k*2.399f+i*.741f)*rx(.49f+.049f*k);
          V q=p+A.z*(.012f+.007f*k);
          d.ell(LEAF,q,{.083f,.097f,.029f},mix(rose,lip,.59f*rnd(i*139)),A,9);
       }
    }
 }
 for(int i=0;i<88;i++){
   float x=bipolar(i*71)*2.84f;
   float z=-2.334f+3.761f*rnd(i*9821);
   float y=2.64f*rnd(i*496)-.263f;
   V p{x+.133f*sinf(i+f*.026f),y+.174f*sin(i+f*.041f),z};
   if(p.x>-1.29f&&p.x<.711f&&p.z>-.441f)continue;
   float r=.003f+.019f*sq(rnd(631*i));
   bead(d,SPECK,p,r,V{497,261,99}*(.742f+.259f*sinf(i+f*.082f)),9);
 }
}
