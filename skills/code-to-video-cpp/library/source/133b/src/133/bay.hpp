void scaffolds(Stage&d,float f){
 float lift=27.f*sq(sat((f-91)/52.f));
 float retract=s(16,47,f);
 for(int j:{-1,1}){
   Space A={{j*(2.721f+retract*3.403f),-lift,-1.544f},ry(.17f*j)};
   for(int i=-1;i<2;i+=2){
      d.box(PANE,A(i*.483f,-2,0),{.124f,6.17f,.416f},steel,A.B);
      d.box(PANE,A(i*.483f,-2,.38f),{.137f,6.23f,.064f},charcoal,A.B);
   }
   for(int row=-6;row<=4;row++){
      V p=A(-.517f,row,0),q=A(.517f,row+1,0);
      d.bar(PANE,p,q,.069f,steel,8);
      d.bar(PANE,q-X,q-Y,.073f,silver,8);
      d.box(PANE,A(0,row,.36f),{.738f,.083f,.471f},navy,A.B);
      for(int i=0;i<8;i++)d.box(PANE,A(i*.179f-.631f,row,.844f),{.049f,.074f,.021f},hazard,A.B*rz(.356f));
      d.box(PANE,A(0,row+.049f,.671f),{.73f,.05f,.123f},silver,A.B);
      d.box(PANE,A(0,row+.116f,.624f),{.379f,.041f,.052f},V{317,218,87},A.B);
   }
   for(int k=0;k<6;k++){
      Space h={{j*(3.2f+.75f*k),-lift,-6.417f-k*1.13f}};
      float height=3.1f+rnd(k+51)*5;
      d.box(PANE,h(0,-2,0),{.347f,height,.714f},steel);
      V top=h(0,height-2,0);
      d.solid(PANE,top,top+Y*.63f,.045f,navy,.021f,7);
      bead(d,PANE,top+Y*.63f,.065f,V{476,115,47},8);
      d.box(PANE,h(-.174f,-2,.731f),{.081f,height,.069f},charcoal);
      for(int i=-1;i<int(height)-2;i++)d.box(PANE,h(0,i,.7f),{.351f,.068f,.071f},i%3?navy:hazard);
   }
   for(int i=0;i<4;i++){
      float t=i-3-lift;
      d.box(PANE,{j*4.4f,t,-9},{3.574f,.067f,.2f},charcoal);
      d.bar(PANE,{j*2.f,t,-9},{j*3.f,t+1,-9},.061f,steel);
   }
   for(int i=0;i<3;i++){
      d.tube(PANE,22,6,[&](float t){return A(j*5*t,2.7f+.164f*i-1.56f*sinf(pi*t)+.65f*t,-7*t);},navy,.03f);
   }
 }
 // Long, fast flecks stay in the launch volume, behind the body.
 if(f>85)for(int i=0;i<161;i++){
   float x=6.8f*bipolar(651*i),z=-1.34f-7.5f*rnd(341+i);
   float y=8.f*bipolar(i*3)-lift*.66f;
   if(y<-8)continue;
   d.ell(SPECK,{x,y,z},{.012f,.011f+.28f*ascend,.009f},i%3?V{366,333,247}:spark,{},7);
 }
}
