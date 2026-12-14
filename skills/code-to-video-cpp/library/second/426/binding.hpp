#pragma once
namespace night {
// The gutter is the cut between two sewn signatures. Pages dip together under the track.
float paperHeight(float z){
 float a=abs(z);
 return .111f*(1-expf(-3.3f*a))+.026f*sinf(.77f*a)-.022f*s(3.8f,5.9f,a)+(z>0?.167f*s(.53f,1.66f,a)-.19f*s(1.84f,5.74f,a):0.f);
}
void binding(Stage& d,float f){
 d.grid(WOOD,56,48,[&](float u,float v){V p{(u-.5f)*70,-.781f,(v-.5f)*60};return Vertex{p,rgb(0x13182b),p};});
 top(d,{{0,-.671f,0}},2*W+.59f,.174f,12.52f,brick,.017f,velvet);
 for(int k:{-1,1}){
   float z=k*3.02f;
   top(d,{{0,-.599f,z}},2*W+.359f,.063f,6.211f,velvet,.011f,brass);
   for(int j=0;j<19;j++){
     float t=j/19.f,h=-.57f+.562f*t;
     float rad=W+.037f*bipolar(j+115)+.068f*(1-t);
     float edge=5.99f+.031f*bipolar(j+431)+.045f*(1-t);
     V col=mix(rgb(0xbd6b36),ivory,.58f+.36f*bipolar(j*9+865))*(j%4==0?.76f:1.f);
     d.grid(PAPER,48,7,[&](float u,float v){
        float z=k*(.045f+(edge-.045f)*u);
        V p={(2*v-1)*rad,h+paperHeight(z)*(.34f+.66f*t),z};
        return Vertex{p,col,p};
     },false,false,.8f);
     for(int side:{-1,1})d.grid(PAPER,48,1,[&](float u,float v){
       float z=k*(.045f+(edge-.045f)*u);
       V p={side*(rad+.007f*v),h+paperHeight(z)*(.34f+.66f*t)+.032f*v,z};
       return Vertex{p,col*(.69f+.28f*v),p};
     });
     box(d,{{0,h+paperHeight(k*edge)*(.34f+.66f*t),k*edge}},rad*2,.032f,.024f,col);
   }
   d.grid(PAPER,60,38,[&](float u,float v){
     float z=k*(u*5.94f+.025f);
     V p={(2*v-1)*W,paperHeight(z),z};
     return Vertex{p,k==1?rgb(0xffefd0):rgb(0xe5ecf3),p};
   });
 }
 // Silk bookmark, stitched into the spine beneath the sleepers and spilling on to the table.
 for(int e:{-1,1}){
   d.grid(PAPER,28,3,[&](float u,float v){
    float x=(W-.5f+u*2.16f-.19f*(1-abs(2*v-1))*s(.78f,1,u))*e, h=-.054f-.701f*s(.24f,.51f,u);
    V p={x,h+.022f*sinf(16*u)*s(.48f,1,u),.54f*(v-.5f)+.273f*sinf(6*u)*s(.3f,.8f,u)};
    return Vertex{p,velvet,p};});
 }
 int first=d.verts.size();
 // Dark foiled rules, small quatrefoils and ruled stars on the blank facing leaf.
 auto flat=[](float x,float z){return F{{x,.01f,z},rx(-pi*.5f)};};
 for(float z:{.565f,.603f,.832f,5.57f,5.72f}) for(int j=0;j<24;j++)patch(d,flat((j-11.5f)*(2*W-.34f)/24,z),(2*W-.34f)/24+.0002f,z==.603f?.046f:.019f,z==.603f?burg:brass,FOIL);
 for(int k:{-1,1})for(float e:{.158f,.232f})d.grid(FOIL,2,30,[&](float u,float v){
   float z=.57f+5.15f*v;
   V p={k*(W-e-.012f*u),.011f,z};
   return Vertex{p,brass,p};
 });
 for(int j=-30;j<=30;j++)star(d,flat(j*.28f,.735f),j%2?.059f:.083f,4,j%2?brick:brass,.43f,.01f,FOIL);
 for(int j=-5;j<=5;j++){
    F t=flat(1.51f*j,1.32f+.03f*sinf(j*3));
    for(int k=0;k<8;k++){
      F a=t.turn(rz(pi*k*.25f));
      line(d,a,0,.09f,0,.23f,.013f,brass,FOIL);
      line(d,a,0,.17f,.056f,.214f,.012f,brass,FOIL);
      line(d,a,0,.17f,-.056f,.214f,.012f,brass,FOIL);
    }
    star(d,t,.083f,8,brick,.57f,.05f);
 }
 for(int i=first;i<(int)d.verts.size();i++)d.verts[i].p.y+=paperHeight(d.verts[i].p.z);
 // Fine engraved, diverging contour lines on the paper.
 for(int j=0;j<19;j++){
   float seed=j*.228f+1.82f;
   d.grid(PAPER,162,1,[&](float u,float v){
     float x=(2*u-1)*(W-.29f);
     float z=seed+.19f*sinf(x*1.4f+.72f*seed)+.071f*sinf(x*3.12f-.86f*seed)+.009f*v;
     z=min(5.49f,z);
     V p={x,paperHeight(z)+.006f,z};
     return Vertex{p,mix(rgb(0xf7ddaf),rgb(0x92aaaf),.41f+.14f*cosf(j*1.2f)),p};
   });
 }
 // Pair of gilt guards at the fore-edge.
 for(int k:{-1,1}){
    V a{k*(W-.027f),paperHeight(5.92f)+.024f,5.92f},b=a-X*k*.61f;
    V c{k*(W-.027f),paperHeight(5.31f)+.024f,5.31f};
    tri(d,FOIL,a,b,c,brass);
    tri(d,PAPER,mix(a,b,.069f)+Y*.005f-Z*.037f,mix(a,b,.76f)+Y*.008f-Z*.039f,mix(a,c,.814f)-X*k*.048f+Y*.008f,brick);
    star(d,{a+Y*.016f-X*k*.161f-Z*.145f,rx(-pi*.5f)},.091f,4,shine,.41f,.17f);
 }
 // The railway lives in the long binding channel.
 top(d,{{0,.026f,0}},2*W+.12f,.093f,.528f,noir,.012f,copper);
 for(int i=-41;i<=41;i++){
   float x=.213f*i;
   V dye=i%2?cedar:rgb(0x734141);
   top(d,{{x,.097f,0}},.139f,.054f,.816f,dye,.008f,rgb(0xeebd92));
   for(int k:{-1,1})d.solid(FOIL,{x,.125f,k*.332f},{x,.144f,k*.332f},.016f,brass,.017f,6);
 }
 for(int k:{-1,1}){
   top(d,{{0,.156f,k*.272f}},2*W+.1f,.067f,.068f,copper,.021f,shine);
 }
}
struct Leaf{
 float f;
 float angle,inflect;
 Leaf(float f):f(f){
   angle=.042f+1.569f*rise(f,1,53);
   inflect=sin(pi*s(0,51,f));
 }
 // Integrate the circular bend from the hinge. A longitudinal twist leads at one corner.
 F place(float x,float h,float out=.0f)const{
    float lag=inflect*(.113f-.147f*x/W);
    float t=angle-lag;
    float k=lag*.44f;
    float z=h*cosf(t)-.5f*h*h*k*sinf(t);
    float y=h*sinf(t)+.5f*h*h*k*cosf(t);
    if(abs(k)>.0001f){
      z=(sinf(t+k*h)-sinf(t))/k;
      y=(cosf(t)-cosf(t+k*h))/k;
    }
    M r=rx(pi*.5f-t-k*h);
    return F{{x,paperHeight(hinge)+.373f+y,hinge+z},r}.shift(0,0,out);
 }
};
void leaf(Stage& d,float f){
 Leaf B(f);const float H=5.35f;
 top(d,{{0.f,.271f,hinge+.09f}},2*W,.379f,.212f,skyink,.015f,shine);
 for(int side:{-1,1}){
   d.grid(side<0?PAPER:CELESTIAL,46,26,[&](float u,float v){
     float x=(2*u-1)*W;F q=B.place(x,H*v,side*.023f);
     V dye=side<0?mix(skyink,rgb(0x20556d),.15f+.55f*v):mix(rgb(0xa76a80),rgb(0x14306a),s(.03f,.81f,v));
     return Vertex{q.p,dye,{x,v*H,0}};
   });
   for(float hh:{.125f,.169f,H-.27f,H-.13f,H-.096f}){
     d.grid(FOIL,90,1,[&](float u,float v){
       float x=(2*u-1)*(W-.097f);
       V p=B.place(x,hh+v*(hh==H-.13f?.024f:.011f),side*.033f).p;
       return Vertex{p,side<0?brass:ivory,{x,v,0}};
     });
   }
   for(int j:{-1,1}){
     d.grid(FOIL,30,1,[&](float u,float v){
       V p=B.place(j*(W-.1f+v*.014f),u*H,side*.032f).p;
       return Vertex{p,brass,p};
     });
   }
 }
 d.grid(EDGE,72,1,[&](float u,float v){
   V p=B.place((2*u-1)*W,H,(2*v-1)*.028f).p;return Vertex{p,ivory,p};
 });
 for(int k:{-1,1})d.grid(EDGE,48,1,[&](float u,float v){
   V p=B.place(k*W,H*u,(2*v-1)*.029f).p;return Vertex{p,ivory,p};
 });
 // Gilt embossing on the outside of the folded leaf.
 for(int j=-2;j<=2;j++){
    float x=j*3.4f;int offset=d.verts.size();F q={{x,2.61f,-.039f},ry(pi)};
    for(int k=0;k<16;k++){
      F a=q.turn(rz(pi*k/8));
      float r=k%2?1.02f:1.35f;
      line(d,a,0,.32f,0,r,.018f,brass,FOIL);
      for(int j:{-1,1}){
        line(d,a,0,.73f,j*.125f,.84f,.021f,shine,FOIL);
        line(d,a,0,1.03f,j*.18f,1.16f,.016f,brass,FOIL);
      }
      star(d,a.shift(0,r,.004f),.081f,4,shine,.42f,.04f);
    }
    star(d,q,.56f,8,brass,.46f,.082f);
    disk(d,q.shift(0,0,.061f),.235f,marine,24);
    star(d,q.shift(0,0,.071f),.195f,6,ivory,.55f,.23f);
    for(float r:{1.43f,1.46f,1.54f})d.ring(FOIL,q.p,q.r,r,.008f,brass,64,4);
    for(int n=offset;n<(int)d.verts.size();n++){auto& v=d.verts[n]; F frame=B.place(v.p.x,v.p.y,v.p.z); v.p=frame.p;v.n=frame.r*v.n;}
 }
 for(int i=0;i<182;i++){
   int k=12655+i*736;
   float x=bipolar(k+1)*(W-.22f), h=.42f+rnd(k+2)*4.55f;
   star(d,B.place(x,h,-.046f),.017f+.082f*sq(rnd(k+3)),4,brass,.3f,.33f);
 }
 // Punched stars and cold vellum moon. They are on the inside of the sky leaf.
 float lit=s(13,54,f);
 for(int i=0;i<382;i++){
   int k=551+i*67;
   float x=bipolar(k+1)*(W-.27f), h=1.8f+rnd(k+2)*3.13f;
   float r=.013f+.058f*pow4(rnd(k+3));
   V hue=mix(rgb(0x92876a),mix(frost,filament,rnd(k+4)),lit*(.83f+.17f*sinf(i*7.94f+f*.138f)));
   star(d,B.place(x,h,.034f),r,4,hue,.37f,.28f,BRIGHT);
 }
 F lune=B.place(4.1f,4.01f,.054f);
 for(int k=0;k<36;k++){
   F a=lune.turn(rz(k*tau/36));
   line(d,a,0,.66f,0,.73f+.113f*(k%2),.014f,shine,FOIL);
 }
 d.ring(FOIL,lune.p,lune.r,.605f,.018f,shine,46,5);
 disk(d,lune,.54f,mix(wheat,frost,lit),52,LAMP);
 d.lampion(lune.at(0,0,.14f),V{.65f,.47f,.22f},1.55f);
}
}
