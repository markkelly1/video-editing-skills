// Each horizon band has its own parallax. Eaves are swept through four
// corners of a square plan with the outer ends of the beams turned up.
void shrine(Stage& d,V p,float scale,int count){
 V base=rgb(0x352049);
 auto P=[&](float x,float y,float z){return p+V{x,y,z}*scale;};
 float y=0;
 for(int i=0;i<count;i++,y+=.82f){
   float r=1.35f-.115f*i;
   d.box(DECOR,P(0,y+.41f,0),{r*.51f*scale,.49f*scale,r*.51f*scale},base);
   for(int j=-3;j<=3;j++)
     d.box(PANE,P(.147f*r*j,y+.395f,.513f*r),{.043f*r*scale,.192f*scale,.022f*scale},rnd(j+53*i)>.31f?V{397,174,60}:wine);
   for(int j=0;j<4;j++){
     M a=ry(j*pi/2);
     d.grid(SET,12,5,[&](float u,float v){
        float k=u*2-1,w=r*(1-.67f*v);
        V q=a*V{k*w,y+.644f+.39f*sq(v)+.212f*r*pow4(k)*(1-v),w};
        return Vertex{p+q*scale,base,q};});
     d.tube(DECOR,16,6,[&](float u){
         float k=u*2-1;
         return p+a*V{k*r,y+.627f+.212f*r*pow4(k),r}*scale;
     },indigo,.05f*scale);
   }
 }
 d.solid(SET,P(0,y,0),P(0,y+1.15f,0),.088f*scale,base,.007f*scale,9);
 for(int i=0;i<6;i++)d.solid(SET,P(0,y+.17f*i,0),P(0,y+.17f*i+.062f,0),scale*(.305f-.045f*i),base,.061f*scale,10);
}
void shore(Stage& d,float f){
 for(int j=0;j<3;j++){
   float z=-32.f+10.51f*j;
   d.grid(PANE,424,2,[&](float u,float v){
      float x=(u-.5f)*74,si=4*j+x*.18f;
      float height=(1.61f+.94f*noise2(si,3.f)+.37f*noise2(si*4,2)+.2f*noise2(si*11,2)+.131f*noise2(si*25,7))*(2.06f-j*.716f);
      return Vertex{{x,height*v,z},mix(rgb(0xe37a66),mix(rgb(0xb74e67),rgb(0x532951),.5f*j),v*.43f+j*.205f),{}};
   });
 }
 shrine(d,{-5.22f,.06f,-6.8f},.79f,4);
 shrine(d,{5.1f,.05f,-7.2f},.71f,5);
 for(int i=0;i<116;i++){
    float x=bipolar(i+41)*12,z=-8+1.9f*bipolar(661+i);
    float h=.07f+.49f*rnd(i+73)+.13f*sinf(x*1.54f);
    V c=mix(rgb(0x2f1b40),rgb(0x863453),rnd(i+192));
    d.grid(PANE,10,4,[&](float u,float v){
        float a=tau*u, b=v*pi*.5f, w=cosf(b)*(.88f+.17f*cosf(3*a));
        V q={x+.53f*w*cosf(a),sinf(b)*h,z+.214f*w*sinf(a)};
        return Vertex{q,c,q};
    },true);
    V q{x,h,z};
    if(i%2&&h>.16f){
       for(int k=0;k<5;k++){
          float rad=(.23f-.036f*k)*(.52f+.912f*rnd(5*i));
          d.solid(PANE,q+Y*(.119f*k-.19f),q+Y*(.126f*k+.087f),rad,c,.0025f,6);
       }
    }else if(h>.21f){
       for(int k=-1;k<2;k++)d.box(PANE,q+V{.138f*k,-.125f,.2f},{.019f,.031f,.019f},V{410,216,62});
    }
 }
 for(int i=0;i<730;i++){
    float x=bipolar(i*23+1)*8,z=4.05f-11.5f*rnd(i*24);
    float l=.028f+.32f*sq(rnd(27*i));
    float height=.0021f+.0075f*sq(rnd(37*i));
    float a=sin(f*.073f+12*x+z);
    V c=mix(rgb(0xae4467),V{360,169,71},sq(rnd(i+128)));
    d.ell(PANE,{x,.004f,z+.042f*a},{l*(1+.37f*a),height,.014f},c*(.6f+.38f*a),ry(.031f*a),6);
 }
}
void spray(Stage&d,V p,float age,float size,float dir,int seed){
 if(age<0||age>42)return;
 float f=age/24;
 for(int i=0;i<205;i++){
   int k=i*101+seed;
   float a=tau*rnd(k),speed=.64f+2.78f*rnd(k+2);
   float t=f-.206f*sq(rnd(k+4));
   if(t<0)continue;
   V v=cycle(a)*speed+Y*(1.39f+3.79f*sq(rnd(k+3)))+east*dir;
   auto path=[&](float u){return p+(v*u-Y*(5.66f*sq(u)))*size;};
   V q=path(t);
   if(q.y<=0)continue;
   float r=size*(.004f+.019f*sq(rnd(k+7)))*s(0,.061f,q.y);
   V c=mix(V{195,129,196},V{396,301,186},rnd(k+14));
   d.ell(SPECK,q,{r,r,r*(1.71f+1.6f*speed)},c,orient(v-Y*(11.32f*t)),8);
   if(i%5==0&&t<.425f){
      float k0=1-s(.12f,.425f,t);
      d.loft(PANE,9,7,[&](float u){
          float m=t*mix(.23f,1.f,u);
          float wd=k0*size*(.004f+.044f*powf(1-u,.58f))*(.82f+.22f*sin(u*15+i));
          return Vertex{path(m),mix(ice,c,u),{wd,.51f*wd,0}};
      },Z);
   }
 }
 for(int i=0;i<3;i++){
   float r=(tanhf(2*f)*1.79f-.19f*i)*size;
   if(r<.02f)continue;
   float a=s(.43f,.084f,f*.25f);
   d.tube(PANE,88,6,[&](float u){return p+cycle(tau*u)*(r+.022f*sinf(45*u+f*7))+Y*.01f;},
     mix(wine,V{343,194,161},a),.009f*a+.001f);
 }
}
void water(Stage&d,float f,V hip){
 V p=east*(-2.14f);
 V q=east*2.02f;
 spray(d,p+east*.36f-near*.17f,f-31,.72f,-1.3f,314);
 spray(d,q+east*.38f-near*.18f,f-88,.87f,1.4f,991);
 spray(d,q-east*.578f+near*.18f,f-94,.61f,-1.5f,1192);
 for(int i=0;i<78;i++){
   int k=i*7153;
   float x=bipolar(k+33)*8+f*.026f;
   V p={x,1.7f+1.5f*bipolar(k+42)+.34f*cosf(1.7f*x+80*i),-2.7f+4.15f*rnd(k+18)};
   if(len(p-hip)<.81f)continue;
   M A=rz(x*1.95f+3.1f*i)*ry(.069f*f+i)*rx(.117f*f);
   V c=i%3==0?V{394,184,66}:rgb(0xff9c8d);
   d.ell(PANE,p,{.008f+.011f*rnd(k+19),.046f,.008f},c,A,7);
 }
}
