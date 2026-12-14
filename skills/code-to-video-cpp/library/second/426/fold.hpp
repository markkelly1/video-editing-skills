namespace farm {
const V cream=rgb(0xffe7a7),core=rgb(0xffefe0),pink=rgb(0xfb8180),rose=rgb(0xc03d4d),eye=rgb(0x372339),navy=rgb(0x24485d),tan=rgb(0xdf9037),peony=rgb(0xf95363);
float wave(float x){return 4*abs(frac(x)-.5f)-1;}
// Each longitudinal gore is a separate panel. Slight overlap at one lip exposes the white cut stock.
void gore(Stage& d,V center,M R,V size,V colour,int n=14,float skew=.0f){
 auto point=[&](float u,float v,float lift){
   float a=u*tau+skew*v,b=(v-.5f)*pi;
   V q{cosf(b)*sinf(a),sinf(b),cosf(b)*cosf(a)};
   return Vertex{center+R*((q*size)*(1+lift)),colour,q*size};};
 if(control){
   d.grid(PAPER,36,20,[&](float u,float v){return point(u,v,0);},true);
   return;
 }
 for(int k=0;k<n;k++){
   V c=colour*(1+.041f*bipolar(k+476));
   auto panel=[&](float u,float v){
     float l=(.04f*(1-u)+.019f*sinf(pi*u))*cosf((v-.5f)*pi);
     auto a=point((k+u*1.056f+.389f*sinf(pi*v))/n,.0001f+.9998f*v,l);a.col=c;return a;};
   d.grid(PAPER,2,10,panel,false,false,.67f);
   d.grid(EDGE,1,10,[&](float u,float v){
      auto a=panel(.027f*u,v);a.col=core;
      a.p+=norm(a.p-center)*(.0011f+.002f*u);return a;});
 }
}
void flap(Stage& d,V a,V b,V c,V e,V middle,V col,float crease=.015f){
 auto patch=[&](float u,float v){
   V base=mix(mix(a,b,u),mix(c,e,u),v);
   V delta=middle-(a+b+c+e)*.25f;
   float h=control?.52f*sinf(pi*u)*sinf(pi*v):(1-abs(2*u-1))*sinf(pi*v);
   return Vertex{base+delta*h,col,{u,v,0}};};
 d.grid(PAPER,control?10:2,control?10:4,patch,false,false,control?0:.88f);
 if(!control&&crease>0){
    for(float u:{0.f,1.f})d.tube(EDGE,5,4,[&](float v){return patch(u,v).p;},core,crease);
    d.bar(EDGE,c,e,crease,core,5);
 }
}
// Solve the displacement of every ridge from constant diagonal length in the unfolded sheet.
void accordion(Stage& d,V a,V b,V width,float span,int count,V dye){
 V along=b-a,fold=norm(cross(along,width));
 if(fold.y<0)fold=-fold;
 float h=.5f*sqrtf(max(.001f,sq(span)-len2(along)/sq(count)));
 auto patch=[&](float u,float v){
   float ridges=control?.17f*cosf(u*pi*2):wave(u*.5f*count);
   V q=mix(a,b,u)+width*(v-.5f)+fold*(h*ridges);
   return Vertex{q,dye,{span*count*u,v,0}};};
 d.grid(PAPER,count,2,patch,false,false,control?0:1);
 if(!control)for(float v:{0.f,1.f})d.tube(EDGE,count,4,[&](float u){return patch(u,v).p;},core,.008f);
}
}
