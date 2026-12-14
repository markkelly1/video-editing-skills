#pragma once
namespace night {
// A valley hinge, then nine pairs of scores. Endpoints stay on the hinge and the
// reverse of the peak. Every segment keeps length L, including the two glued ends.
void pullTab(Stage& d,V a,V b,float L,int n,V dye){
 V direction=b-a;V normal=norm(cross(direction,X));
 float depth=phys(L,len(direction)/n);
 V width=norm(cross(normal,direction))*.068f;
 auto p=[&](int i){return mix(a,b,i/float(n))+normal*(i%2?depth:0);};
 for(int i=0;i<n;i++){
   V u=p(i),v=p(i+1);
   quad(d,PAPER,u-width,u+width,v+width,v-width,dye);
   for(int side:{-1,1})trim(d,u+width*side,v+width*side,.006f);
 }
}
void mountain(Stage& d,float x,float z,float w,float H,float f,int seed){
 const float begin=(x+9)*.61f+7;
 float a=.011f+(1.38f+.115f*rnd(seed+96))*rise(f,begin,37);
 V base{x,paperHeight(z)+.238f,z};
 float up=sinf(a),out=cosf(a);
 V tip=base+V{w*.165f*bipolar(seed+12),H*up,H*out};
 V last{},lastSnow{};
 Leaf gate(f);
 V tipBack=mix(base+V{0,0,.60f},tip,.672f);
 // Glued just behind the folded snowcap, on the centre ridge.
 V fixedAnchor=gate.place(tipBack.x-.17f,.617f*H+z-hinge+.026f,.028f).p;
 if(!control)pullTab(d,fixedAnchor,tipBack,.183f,18,rgb(0x527da5));
 int n=10;
 V blue=mix(rgb(0x294e80),rgb(0x226681),rnd(seed+123));
 for(int i=0;i<=n;i++){
    float u=float(i)/n,t=1-abs(u*2-1);
    float b=.54f*t+((i%2)?.06f:.34f);
    V foot=base+V{w*(u-.5f),0,b};
    float fraction=.67f+.067f*bipolar(seed*27+i)+.094f*(i%2);
    V cap=mix(foot,tip,fraction);
    if(i){
      V colour=blue*(.83f+.26f*bipolar(seed*13+i));
      V white=mix(rgb(0xc0daf1),snow,.52f+.45f*bipolar(seed*7+i));
      quad(d,PAPER,last,foot,cap,lastSnow,colour);
      tri(d,PAPER,lastSnow,cap,tip,white);
      trim(d,lastSnow,cap,.008f,ivory);
      if(i<n){
        trim(d,cap,tip,.005f,ivory);
        if(i%2)trim(d,cap,foot,.007f,rgb(0x8fb4ca));
      }
      if(i==1)trim(d,last,tip,.013f);
      if(i==n)trim(d,foot,tip,.013f);
      if(i%2==0){
        V p=mix(foot,tip,.51f),q=mix(last,tip,.58f);
        V dy=Y*(.004f*out)+Z*(.004f*up);
        tri(d,PAPER,cap+dy,p+dy,mix(p,q,.35f)+dy,rgb(0x6d9fc6));
      }
    }
    last=foot;lastSnow=cap;
 }
}
void fir(Stage& d,F t,float H,float release,int seed,bool lights=false){
 if(release<.004f)return;
 float v=release*H;
 V c=mix(rgb(0x115363),rgb(0x158474),rnd(seed));
 d.solid(PAPER,t.p,t.at(0,.73f*v),H*.05f,cedar,H*.032f,6);
 int n=10;
 for(int j=0;j<3;j++){
    float start=.12f+.22f*j,height=.48f-.02f*j,radius=H*(.302f-.051f*j);
    float rot=j*.311f+seed;
    auto pt=[&](int i){
       float u=rot+i*tau/n,r=radius*((i%2)?.52f:1);
       return t.at(cosf(u)*r,v*(start+.041f*(i%2)),sinf(u)*r);};
    V peak=t.at(0,(start+height)*v);
    for(int i=0;i<n;i++){
      V a=pt(i),b=pt(i+1);
      V left=mix(a,peak,i%2?.52f:.24f),right=mix(b,peak,i%2?.24f:.52f);
      V tint=c*(1.01f+.15f*bipolar(seed+17*i+71*j));
      quad(d,PAPER,a,b,right,left,tint);
      tri(d,PAPER,left,right,peak,j==2?ivory:mix(rgb(0x70bcc2),snow,.66f));
      if(i%2==0)trim(d,a,peak,.0042f*H);
      trim(d,a,b,.0042f*H,ivory);
      if(lights&&i%2==0){
         V bulb=a+Y*.046f*v;
         d.ell(LAMP,bulb,gray(H*.017f),filament,{},6);
         d.lampion(bulb,{.32f,.14f,.032f},.15f);
      }
    }
 }
}
float tier(float f,int row,float x){
 if(row==0)return 0;
 float r=rise(f,25+(row==2?0:6)+(x+8)*1.f,23);
 return row==1?.022f+r*.438f:.043f+r*.83f;
}
void valley(Stage& d,float f){
 int k=0;
 top(d,{{0,.224f,-5.31f}},17.5f,.225f,1.13f,skyink,.022f,ivory);
 for(auto p:array<array<float,4>,8>{{
   {-7.03f,-5.62f,3.44f,3.75f},{-5.94f,-5.43f,3.42f,2.72f},
   {-4.33f,-5.76f,4.86f,4.54f},{-2.52f,-5.48f,3.36f,3.16f},
   {-.98f,-5.78f,4.62f,4.33f},{1.53f,-5.51f,4.2f,3.69f},
   {5.7f,-5.62f,4.02f,4.32f},{7.49f,-5.54f,2.55f,3.6f}
 }}){
   mountain(d,p[0],p[1],p[2],p[3],f,831+k*16);++k;
 }
 // Behind the platform, the streets are supported by visible fixed-pitch concertinas.
 for(int row:{1,2}){
  float z=row==1?-2.94f:-4.275f;
  for(int j=-4;j<=4;j++){
   float x=1.94f*j,h=tier(f,row,x);
   F b={{x,paperHeight(z),z}};
   V dye=row==1?spruce:skyink;
   float rad=row==1?.69f:.66f;
   int count=row==1?4:8;
   for(int side:{-1,1}){
     V p=b.at(0,0,side*(rad-.082f));
     farm::accordion(d,p,p+Y*h,X*1.939f,.14f,count,dye);
     p=b.at(.89f*side,0,0);
     farm::accordion(d,p,p+Y*h,Z*rad*2,.14f,count,dye*.8f);
   }
   top(d,b.shift(0,h-.019f),1.94f,.044f,rad*2,snow,.018f);
   if(row==1){
     for(int k=-2;k<=2;k++){
       F p=b.shift(k*.38f,h*.65f,rad+.01f);
       star(d,p.turn(rx(-.08f)),min(.093f,h*.2f),4,shine,.42f,.2f);
     }
   }
  }
 }
}
}
