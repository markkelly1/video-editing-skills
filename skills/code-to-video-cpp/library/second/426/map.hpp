#pragma once
namespace night {
void chart(Stage& d){
 // A small-scale relief print on the facing leaf. Re-bend it to the gutter after engraving.
 int start=d.verts.size();
 const V bk=rgb(0x457d83),water=rgb(0x4597b6),land=rgb(0x829f94);
 auto flat=[](float x,float z,float y=.012f){return F{{x,y,z},rx(-pi*.5f)};};
 auto river=[](float x){return 3.68f+.399f*sinf(1.05f*x)+.2f*cosf(2.3f*x)+.101f*cosf(3.61f*x);};
 for(int k=-2;k<=2;k++){
   d.grid(PAPER,186,1,[&](float u,float v){
       float x=(u-.5f)*16.91f,w=.068f+.023f*sinf(1.1f*x)+.061f*bell((x+1)*2.1f);
       float z=river(x)+(k+(v-.5f)*(abs(k)==2?.14f:1))*w;
       V p={x,.009f,z};return Vertex{p,k==0?water:k==1?rgb(0x76b5bc):bk,p};
   });
 }
 for(int j=-12;j<=12;j++){
    float x=.66f*j+.067f*bipolar(37+j);
    float z=4.98f+.081f*bipolar(441+j);
    F b=flat(x,z).turn(ry(.029f*bipolar(j)));
    float h=.49f+.33f*rnd(j+177),w=.52f+.16f*rnd(566+j);
    F t=b.shift(0,0,.008f*rnd(471+j));
    V p=t.at(.12f*w,h,.004f),a=t.at(-w,0),c=t.at(w,0);
    tri(d,PAPER,a,c,p,j%2?land:rgb(0x93b6b2));
    tri(d,PAPER,a,t.at(-w*.05f,0,.004f),p,bk);
    V m=t.at(0,.01f,.016f);
    for(int k=0;k<6;k++){
       float u=k/6.f;
       V v=mix(a,p,u)+Y*.009f;
       blade(d,v,mix(v,m,.38f),X+Z,.019f,rgb(0xcadaca));
    }
    V aa=mix(a,p,.68f)+Y*.009f,cc=mix(c,p,.68f)+Y*.009f;
    tri(d,PAPER,aa,cc,p+Y*.008f,snow);
 }
 for(int j=0;j<135;j++){
   int k=5711+61*j;
   float x=bipolar(k)*8.07f,z=2.16f+.69f*rnd(k+44);
   if(abs(river(x)-z)<.47f||abs(x+5.81f)<1.07f)continue;
   float h=.119f+.19f*rnd(k+8);
   F p=flat(x,z,.018f);
   tri(d,PAPER,p.at(-h*.343f,0),p.at(h*.343f,0),p.at(0,h),rnd(k+1)<.51f?land:bk);
   patch(d,p.shift(0,-.017f),.021f,.127f,bk);
 }
 // Dashed lake line and punched red itinerary.
 auto route=[](float x){return 2.89f+.205f*sinf(1.04f*x+.21f)+.27f*cosf(x*2.32f)+.267f*bell((x-4)*2);};
 for(int j=-57;j<=57;j++){
   float x=j*.144f;
   if(abs(x+5.81f)<1.21f)continue;
   float z=route(x);
   F p=flat(x,z,.029f);
   line(d,p,-.045f,z-route(x-.045f),.054f,z-route(x+.054f),.033f,brick);
   if(j%12==2||j%12==-2){
      disk(d,p.shift(0,0,.004f),.114f,brick,16);
      disk(d,p.shift(0,0,.007f),.059f,ivory,14);
   }
 }
 F q=flat(-5.81f,2.99f,.054f).turn(rz(.272f));
 disk(d,q,1.113f,ivory,64);
 for(float r:{.861f,.931f,1.079f,1.113f})d.ring(FOIL,q.at(0,0,.007f),q.r,r,r==1.079f?.022f:.009f,brass,64,4);
 for(int k=0;k<32;k++){
    F a=q.shift(0,0,.009f).turn(rz(pi*k/16));
    line(d,a,0,.946f,0,1.012f,.014f,bk);
    if(k%2==0){
      float h=k%8==0?1.03f:k%4==0?.758f:.512f;
      V p=a.at(0,h),o=a.at(0,0,.017f);
      tri(d,PAPER,o,p,a.at(-.131f,.229f),k%4?bk:brick);
      tri(d,FOIL,o,p,a.at(.131f,.229f),brass);
    }
 }
 disk(d,q.shift(0,0,.041f),.155f,ink,24);
 star(d,q.shift(0,0,.044f),.114f,6,shine,.36f,.16f);
 for(int i=start;i<(int)d.verts.size();i++)d.verts[i].p.y+=paperHeight(d.verts[i].p.z);
}
}
