#pragma once
#include "vapour.hpp"
namespace kindling {
float shellcrack(V p){
 V q=V(floorf(p.x),floorf(p.y),floorf(p.z));V u=p-q;
 float a=10,b=10;
 for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++)for(int k=-1;k<=1;k++){
  V h(i,j,k),s=q+h;
  U id=U(int(s.x))*7393u+U(int(s.y))*27331u+U(int(s.z))*1999331u;
  float z=len2(u-h-V(.11f+.78f*rn(id),.11f+.78f*rn(id+3),.11f+.78f*rn(id+72)));
  if(z<a){b=a;a=z;}else if(z<b)b=z;
 }
 return sqrtf(b)-sqrtf(a);
}
V illuminate(Beat const& e,V p,V N,V view,int m,float shadow){
 V spec(0),albedo(.16f),emission;
 float rough=.8f;
 V local=e.axes.from(p-e.head);
 if(m==phosphor){
  float pores=n3(local*152);
  float mix1=n3(local*46),mix2=n3(local*15);
  float q=.69f*pores+.31f*mix1;
  float f=.59f*n3(local*27)+.41f*mix2;
  N=unit(N+V(.4f*(q-.5f),.32f*(pores-.5f),.33f*(mix1-.5f)));
  float eta=.265f+(local.z+.18f)*.202f+(local.x+.17f)*.147f+.078f*(f-.5f)+.032f*(pores-.5f);
  float age=e.t-eta;
  float flame=step(-.039f,.0f,age)*(1-step(.031f,.107f,age));
  float dark=step(-.019f,.063f,age),powder=step(.049f,.304f,age);
  float fracture=age>-.085f?shellcrack(local*14.2f+V(.24f*mix1)):1;
  float veins=step(.073f,.006f,fracture)*step(.21f,.643f,f+.071f*pores);
  float oxide=step(.433f,.638f,.43f*mix2+.302f*pores+.268f*mix1);
  float active=step(.004f,.063f,age)*step(.74f,.396f,age);
  float charcoal=powder*step(.36f,.621f,q+.31f*(mix2-.5f));
  albedo=mix(V(.498f,.021f,.008f)*(.49f+q)+V(.14f,.093f,.049f)*step(.69f,.87f,q),V(.033f,.028f,.024f)+V(.387f,.362f,.291f)*charcoal,dark);
  albedo*=1-.63f*veins*dark;
  float glow=(.45f+.57f*mix1)*active;
  emission=V(3.73f,.951f,.074f)*flame*(.26f+q)+V(2.138f,.236f,.013f)*glow*(.049f+veins*.85f+step(.613f,.847f,q)*.836f)*(1-.82f*oxide);
  emission+=V(1.56f,.101f,.003f)*(.92f*veins+.11f*step(.706f,.92f,pores))*step(.33f,.73f,e.t)*step(.826f,.249f,mix2)*(1-.78f*oxide)*(.86f+.14f*sinf(31*e.t+local.x*73));
  rough=.42f+.528f*(1-pores);
 }else if(m==birch){
  float x=local.x,y=local.y,z=local.z;
  float f=noise(x*3.4f,22*y+37*z);
  float grain=noise(x*4+f*.26f,y*97+z*77);
  float hairs=noise(x*13,y*316-z*387+.283f*f);
  float width=step(.318f,.744f,hairs);
  float line=grain*.53f+width*.33f+.14f*f;
  // The hot front follows faster and slower bundles of fibres,
  // each tied to the coordinates of the same long grain in the wood.
  float bundle=noise(.794f,18*y+24*z);
  float end=.263f+.405f*e.ash+.155f*(bundle-.5f)+.166f*(grain-.5f)
            +.042f*(hairs-.5f)+.065f*(f-.5f);
  float dark=step(end+.114f,end-.015f,x)*e.burn;
  albedo=mix(V(.92f,.685f,.356f)*(.55f+.557f*line),V(.019f,.013f,.009f)*(.35f+line),dark);
  float ember=step(.039f,.0f,abs(x-end))*sq(line)*e.ash;
  float streak=step(end+.043f,end-.025f,x)*step(end-.179f,end-.028f,x)*step(.59f,.93f,grain)*e.ash;
  emission=V(.532f,.047f,.004f)*(ember+.36f*streak);
  albedo+=V(.036f,.028f,.017f)*dark*sq(line);
  emission+=V(.366f,.086f,.012f)*e.heat*step(.773f,.212f,x)*(.34f+.66f*grain)*(1-dark);
  N=unit(N+e.axes.to(V(0,.12f*(hairs-.5f),.19f*(grain-.5f))));
 }else if(m==sand||m==grain){
  float a=noise(p.x*151,p.y*149),b=noise(p.x*283,p.y*319),c=noise(p.x*59,p.y*63);
  float q=.214f+.646f*a+.342f*b+.127f*c;
  albedo=V(.141f,.041f,.019f)*q;
  if(m==grain)albedo*=1.2f+q;
  N=unit(N+V(a-.5f,b-.5f,c*.32f));
  float s=step(-.905f,-.79f,p.x)*(1-step(e.head.x-.051f,e.head.x+.016f,p.x));
  float scrape=step(.105f,.018f,abs(p.y-(.074f-.092f*(p.x+.952f)))+.033f*(b-.5f))*s;
  albedo+=V(.192f,.014f,.006f)*(scrape*b);
  emission=V(5.421f,1.611f,.158f)*scrape*e.spark*step(.83f,.98f,b)*step(.8f,.063f,e.head.x-p.x);
  rough=.286f+.512f*b;
 }else if(m==cardboard)albedo=V(.664f,.466f,.295f)*(.74f+.49f*n3(p*186));
 else if(m==lacquer)albedo=V(.014f,.054f,.121f);
 else if(m==print)albedo=V(.81f,.35f,.056f);
 else if(m==stick)albedo=V(.252f,.158f,.062f);
 else if(m==cold)albedo=V(.224f,.009f,.003f);
 else if(m==soot||m==spent)albedo=V(.031f,.009f,.004f);
 else if(m==base)albedo=V(.020f,.016f,.014f)*(.32f+noise(p.x*6,p.y*48));
 else if(m>=sparks){
  int i=m-sparks;float age=(e.t-.203f-.144f*sq(rn(137713u*i+525)))*5.1f;
  return mix(V(18.f,6.63f,1.24f),V(2.34f,.19f,.003f),sat(age*1.58f))*step(1.f,.29f,age);
 }
 V front=unit(V(-.65f,-.48f,.546f)),rim=unit(V(.38f,.84f,.372f));
 float lux=sat(dot(N,front))*shadow;
 float edge=sat(dot(N,rim));
 float shine=powf(sat(dot(N,unit(front-view))),18.f+58.f*(1-rough));
 float backlit=powf(sat(dot(N,unit(rim-view))),23);
 V room=V(1,.838f,.644f)*(.057f+.783f*lux)+V(.22f,.445f,.813f)*(.153f+edge*.93f);
 spec+=V(.65f,.735f,.904f)*(shine+backlit)*(1-rough)*.68f;
 V source=e.head+V(-.149f,-.008f,.123f+.18f*e.heat);
 V offset=source-p;float d2=len2(offset)+.021f;
 float flash=step(.23f,.282f,e.t)*step(.394f,.288f,e.t);
 float F=(.344f*e.heat+.127f*flash+.032f*e.spark)*(sat(dot(N,unit(offset)))+.081f)/d2;
 V direct=V(1,.386f,.063f)*F;
 float dim=.996f-.656f*step(.247f,.573f,e.t)+.21f*e.out;
 if(m==cold||m==stick||m==spent)dim*=1-.81f*e.lift;
 if(m==sand||m==grain){
  float ao=step(.158f,.526f,len(p-e.head));
  room*=ao;direct*=.369f+.631f*ao;
 }
 return emission+albedo*(room*dim+direct)+spec*dim;
}
void frame(int W,int H,int f){
 float t=f/143.f;Beat e(t);Prop model;model.box();model.match(e);model.spray(e);Fire volume(e);
 V focus=e.head+V(.188f,.011f,.004f)+V(-.214f,0,.476f)*step(.209f,.461f,t)+V(.192f,0,-.184f)*step(.762f,1.f,t);
 float width=1.938f-.316f*e.down+1.841f*step(.184f,.475f,t)-1.157f*step(.714f,1.05f,t);
 float el=.237f-.16f*e.lift;
 V eye=focus+unit(V(.202f-.48f*t,-1,el))*4.43f;
 int w=W*2,h=H*2;
 Cam cam(w,h,eye,focus,width,.068f-.147f*t);
 Raster scene(cam);scene.draw(model);
 V key=unit(V(-.65f,-.48f,.546f));Raster occlusion(Cam(665,665,e.head+key*4.7f,e.head,2.981f,0,true));
 occlusion.draw<false>(model);
 Img raw(w,h);vector<float> depth(W*H);
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int j=y*w+x,m=scene.mat[j];V D=cam.ray(x+.5f,y+.5f);
  if((x&1)||(y&1)){
   int q=(x&~1)+(y&~1)*w;
   if(m==scene.mat[q]&&(m==0||m==base||m==stick||m==cold||m==cardboard||m==print||m==lacquer)){
    raw.c[j]=raw.c[q];continue;
   }
  }
  float z=scene.z[j];
  V color;
  if(m&&m!=base){
   V p=eye+D*z,N=scene.n[j];if(dot(N,D)>0)N=-N;
   float shadow=occlusion.light(p,.009f,1.72f);
   color=illuminate(e,p,N,unit(D),m,shadow);
  }else{
   color=V(.004f,.007f,.013f)+V(.009f,.021f,.041f)*sat(.66f+D.x*1.26f)*sat(.69f+D.z*1.37f);
   color+=V(.012f,.018f,.024f)*noise(D.x*8,D.z*4);
  }
  float focusDepth=dot(e.head-eye,cam.d)-.147f;
  if(!(x&1)&&!(y&1))depth[(y/2)*W+x/2]=min(8.f,max(.0f,abs(z-focusDepth)-.094f)*W*.0084f);
  raw.c[j]=color;
 }
 Img im=raw.half();im.iris(depth);
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  int j=y*W+x;V D=cam.ray(2*x+1,2*y+1);
  im.c[j]=volume.apply(eye,D,scene.z[2*y*w+2*x],im.c[j]);
 }
 im.bloom(.216f,.655f,V(1,.726f,.498f));im.print(f,1.031f,1.88f,.208f,V(2,1,2));
}
} // namespace
