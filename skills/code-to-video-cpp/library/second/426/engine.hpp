#pragma once
namespace night {
void wheel(Stage& d,F B,float radius,float distance,bool engine){
 F p=B.turn(rz(-distance/radius));
 d.solid(PAPER,p.at(0,0,-.043f),p.at(0,0,.037f),radius,ink,radius,24);
 disk(d,p.shift(0,0,.039f),radius*.93f,ivory,24);
 disk(d,p.shift(0,0,.042f),radius*.853f,engine?velvet:marine,24);
 disk(d,p.shift(0,0,.044f),radius*.694f,burg*.63f,24);
 for(int i=0;i<6;i++){
   F q=p.shift(0,0,.046f).turn(rz(tau*i/6));
   patch(d,q.shift(0,radius*.452f),radius*.136f,radius*.671f,engine?velvet:marine);
 }
 disc(d,p.shift(0,0,.062f),radius*.311f,.034f,brass,14,FOIL,copper);
 if(engine){
   F crank=p.shift(0,.102f,.092f);
   patch(d,p.shift(0,.057f,.082f),.055f,.142f,brass,FOIL);
   disc(d,crank,.048f,.041f,brass,12,FOIL,ivory);
 }
}
// Slips of dyed stock laminated on a ribbed former.
void barrel(Stage& d,F t,float L,float rad,int n,V c){
 for(int i=0;i<n;i++){
   auto point=[&](float v,float u){
      float a=tau*(i+v*1.031f)/n;
      float r=rad+.006f*(1-v);
      V p=t.at((u-.5f)*L,sinf(a)*r,cosf(a)*r);
      return Vertex{p,c*(1+.055f*bipolar(712+i)),{u*L,v*rad*tau/n,0}};
   };
   d.grid(PAPER,1,2,point,false,false,.92f);
   if(i%3==0)trim(d,point(0,.02f).p,point(0,.98f).p,.0035f,c*1.71f);
 }
 for(int j:{-1,1})d.solid(PAPER,t.at(.5f*L*j,0),t.at((.5f*L+.017f)*j,0),rad,c,rad,24);
}
void canopy(Stage& d,F t,float L,float W,V c,int n){
 float a=.087f;
 auto point=[&](float u,float v){
   float r=(2*v-1);
   return t.at((u-.5f)*L,a*(1-r*r),W*.5f*r);
 };
 for(int j=0;j<n;j++){
    float l=j/(float)n,r=(j+1)/(float)n+.002f;
    d.grid(PAPER,1,8,[&](float u,float v){
       V p=point(mix(l,r,u),v)+Y*(.009f*(1-u));
       return Vertex{p,c*(.97f+.086f*rnd(71+j)),{u*L/n,v*W,0}};},false,false,.74f);
    d.tube(EDGE,9,5,[&](float v){return point(l,v)+Y*.011f;},ivory,.005f);
 }
 for(int side:{-1,1}){
    d.bar(FOIL,point(0,side<0?0:1),point(1,side<0?0:1),.021f,shine,6);
    d.tube(EDGE,9,6,[&](float v){return point(side<0?0:1,v);},ivory,.012f);
 }
}
void glass(Stage& d,F t,float w,float h,V c){
 for(int side:{-1,1}){
    patch(d,t.shift(0,side*(h+.037f)*.5f),w+.078f,.043f,shine,FOIL);
    patch(d,t.shift(side*(w+.036f)*.5f,0),.042f,h+.037f,shine,FOIL);
 }
 patch(d,t,w,h,c,LAMP);
 patch(d,t.shift(0,.076f,.007f),w,.016f,cedar);
 patch(d,t.shift(0,0,.009f),.019f,h,cedar);
 d.lampion(t.at(0,0,.091f),V{1.06f,.41f,.07f},.419f);
}
void plume(Stage& d,F t,float f){
 // A cut-paper strip unfurls with each exhaust beat. Convex outer face, warm core underneath.
 for(int i=0;i<5;i++){
   float u=frac(f/55.f+i*.2f),g=s(0,.09f,u)*s(1,.63f,u);
   if(g<.01f)continue;
   float r=(.074f+.162f*u)*g;
   V center=t.at(-2.2f*u,.089f+.73f*sqrtf(u)+.052f*sinf(12*u+i*2.6f),.095f*sinf(i*5.78f+7*u));
   M turn=ry(.31f+.54f*cosf(i*2+u*3))*rz(.47f+u*1.72f);
   auto point=[&](float a,float v){
      float ang=1.3f+8.76f*a;
      float radius=r*(.21f+.82f*a);
      V p=center+turn*V{radius*cosf(ang),radius*sinf(ang),r*(v-.5f)*(1.04f+.17f*a)};
      return Vertex{p,mix(rgb(0xb1ccdc),ivory,a),{a,v,0}};
   };
   d.grid(PAPER,24,1,point,false,false,.71f);
   for(float v:{0.f,1.f})d.tube(EDGE,24,4,[&](float a){return point(a,v).p;},snow,.0091f*g);
 }
}
void engine(Stage& d,float train,float f){
 float distance=train+4.11f;
 F t={{train,0,0}};
 float R=.232f,axle=.1895f+R;
 top(d,t.shift(0,.532f),2.13f,.171f,.56f,ink,.019f,copper);
 top(d,t.shift(.015f,.644f),2.223f,.117f,.825f,velvet,.023f,shine);
 patch(d,t.shift(.014f,.706f).turn(rx(-pi*.5f)),2.2f,.814f,velvet);
 for(int j:{-1,1}){
   for(int i=0;i<4;i++){
     float x=(i-1.5f)*.493f;
     F p=t.shift(x,axle,j*.293f).turn(ry(j<0?pi:0));
     wheel(d,p,R,distance*j,true);
   }
   F q=t.shift(0,axle,.423f*j).turn(ry(j<0?pi:0));
   float a=distance*j/R;
   V crank=V{.102f*sinf(a),.102f*cosf(a),0};
   F link={q.p+q.r*crank,q.r};
   box(d,link,1.54f,.043f,.021f,shine,FOIL);
   for(int k=0;k<4;k++)disk(d,link.shift((k-1.5f)*.493f,0,.017f),.033f,copper,12,FOIL);
   V m=link.at(j*.2465f,0,.025f),p=q.at(j*.81f,.063f,.025f);
   d.bar(FOIL,m,p,.026f,ivory,6);
   d.solid(PAPER,t.at(.725f,.489f,.403f*j),t.at(.983f,.489f,.403f*j),.082f,brick,.083f,10);
 }
 F cab=t.shift(-.722f,.974f);
 top(d,cab,.684f,.63f,.829f,velvet,.021f,brass);
 canopy(d,cab.shift(-.021f,.333f),.865f,.99f,ink,4);
 for(int j:{-1,1}){
   F window=cab.shift(0,.047f,.42f*j).turn(ry(j<0?pi:0));
   glass(d,window,.42f,.305f,filament);
   for(int k:{-1,1})patch(d,window.shift(.294f*k,-.037f),.041f,.58f,brass,FOIL);
   star(d,window.shift(0,-.253f,.019f),.074f,6,shine,.53f,.2f);
   F front=cab.shift(.349f,.131f,j*.305f).turn(ry(pi*.5f));
   glass(d,front,.125f,.193f,fire);
 }
 F b=t.shift(.289f,.925f);
 barrel(d,b,1.347f,.279f,16,rgb(0x24394a));
 for(float x:{-.598f,-.29f,.012f,.311f,.581f})
   d.solid(FOIL,b.at(x-.016f,0),b.at(x+.016f,0),.292f,brass,.292f,22);
 for(int j:{-1,1}){
   d.bar(FOIL,t.at(-.347f,.927f,j*.331f),t.at(.919f,.927f,j*.331f),.017f,shine,7);
   for(int i=0;i<4;i++)d.bar(FOIL,t.at(-.29f+.389f*i,.902f,j*.265f),t.at(-.29f+.389f*i,.927f,j*.331f),.013f,brass,6);
   F shield=t.shift(.124f,.957f,j*.303f).turn(ry(j<0?pi:0));
   disc(d,shield,.142f,.094f,brass,16,FOIL,velvet);
   star(d,shield.shift(0,0,.063f),.106f,5,shine,.46f,.18f);
 }
 F door=b.shift(.712f,0).turn(ry(pi*.5f));
 disc(d,door,.303f,.09f,brass,22,FOIL,ink);
 d.ring(FOIL,door.at(0,0,.059f),door.r,.25f,.014f,shine,28,6);
 for(int k=0;k<12;k++){
    F q=door.shift(0,0,.064f).turn(rz(tau*k/12));
    disk(d,q.shift(0,.207f),.013f,brass,8,FOIL);
 }
 star(d,door.shift(0,0,.077f),.155f,6,shine,.51f,.16f);
 F head=door.shift(0,.315f,.067f);
 disc(d,head,.128f,.156f,velvet,16,PAPER,ink);
 d.ring(FOIL,head.at(0,0,.084f),head.r,.114f,.019f,shine,20,6);
 disk(d,head.shift(0,0,.093f),.097f,V{725,526,232},18,LAMP);
 d.head=head.at(0,0,.106f);
 d.lampion(d.head,V{1.72f,.928f,.28f},.965f);
 // Flared riveted chimney, wrapped in three bands and lined in gold.
 F flue=t.shift(.612f,1.142f);
 d.solid(PAPER,flue.p,flue.at(0,.212f),.122f,velvet,.119f,13);
 d.solid(PAPER,flue.at(0,.211f),flue.at(0,.396f),.116f,ink,.206f,13);
 for(float y:{.082f,.201f,.384f})d.solid(FOIL,flue.at(0,y-.014f),flue.at(0,y+.014f),y>.35f?.212f:.131f,brass,-1,13);
 disk(d,flue.shift(0,.4f).turn(rx(-pi*.5f)),.163f,noir,13);
 plume(d,flue.shift(0,.401f),f);
 farm::gore(d,t.at(.061f,1.22f),{},V{.176f,.145f,.176f},brass,10);
 d.solid(FOIL,t.at(.061f,1.341f),t.at(.061f,1.375f),.069f,brass,.08f,12);
 F whistle=t.shift(-.248f,1.178f);
 d.bar(FOIL,whistle.p,whistle.at(0,.226f),.039f,brass,9);
 d.solid(FOIL,whistle.at(0,.207f),whistle.at(0,.247f),.055f,shine,.041f,9);
 for(int j:{-1,1}){
   F p=t.shift(1.1f,.654f,j*.325f).turn(ry(pi*.5f));
   disc(d,p,.068f,.132f,brass,11,FOIL,ink);
   disk(d,p.shift(0,0,.071f),.045f,fire,11,LAMP);
   V tip=t.at(1.43f,.248f,0);
   V corner=t.at(1.241f,.248f,j*.42f);
   V top0=t.at(1.148f,.575f,0),top1=t.at(1.072f,.575f,.364f*j);
   quad(d,PAPER,tip,corner,top1,top0,brick);
   trim(d,tip,corner,.017f,shine);
   for(int k=0;k<6;k++){
      float u=k/5.f;
      d.bar(FOIL,mix(tip,corner,u)+X*.007f,mix(top0,top1,u)+X*.007f,.012f,shine,5);
   }
 }
 for(int k=0;k<2;k++){
   F car=t.shift(-2.128f-k*1.976f,0);
   top(d,car.shift(0,.495f),1.851f,.156f,.67f,ink,.019f,copper);
   top(d,car.shift(0,.845f),1.748f,.634f,.723f,k?brick:spruce,.031f,brass);
   top(d,car.shift(0,.639f),1.768f,.129f,.749f,k?velvet:marine,.017f,shine);
   box(d,car.shift(.996f,.484f),.29f,.071f,.23f,ink);
   canopy(d,car.shift(0,1.173f),1.92f,.928f,deep,6);
   for(int side:{-1,1}){
      for(int j=0;j<4;j++){
        float x=(j-1.5f)*.398f;
        F q=car.shift(x,.922f,side*.364f).turn(ry(side<0?pi:0));
        glass(d,q,.273f,.284f,mix(amber,fire,.17f+.58f*rnd(42+j+79*k)));
        star(d,q.shift(0,-.295f,.023f),.055f,4,shine,.48f,.28f);
      }
      for(int i:{-1,1})wheel(d,car.shift(.585f*i,.384f,.295f*side).turn(ry(side<0?pi:0)),.194f,distance*side,false);
   }
 }
}
}
