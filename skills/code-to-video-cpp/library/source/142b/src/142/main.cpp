// A passing car restores the red paint to a pillar box for a moment.
#include "tabby.hpp"
struct Sweep {
 float t,cx;
 V lamp2;
 Sweep(float time):t(time){
  cx=-8.9f+3.12f*t;
  lamp2=V(-5.27f+1.91f*t,1.14f,4.57f);
 }
 float beam(V p)const{
  float x=p.x-cx-.74f*p.z;
  float y=p.y-.96f+.21f*p.z;
  float fall=ss(3.36f,1.06f,abs(x+.262f*y))*ss(3.17f,.91f,y)*ss(-1.47f,-.63f,y);
  return fall*(.66f+.259f*gauss((x+.87f)/.756f)+.31f*gauss((x-1.09f)/.78f));
 }
};
void scene(Stage& S,const Tabby& cat){
 wall(S);postbox(S);cat.model(S);
}
V shade(Stage&S,Stage&M,Sweep& L,int k,V p,V N,V E,Film a){
 if(a.tag==EMIT)return amber*11.21f;
 V c=a.c;
 V sun=unit(lamp-p),head=unit(L.lamp2-p);
 float street=(.145f+.881f*sat(dot(N,sun)))*ss(3.61f,2.19f,p.y)*(.117f+.883f*S.shade(p,.029f,3.18f));
 float fall=4.92f/(.29f+norm2(lamp-p));
 float beam=L.beam(p)*M.shade(p,.021f,2.18f);
 float direct=sat(dot(N,head));
 V R=reflect(-E,N);
 float AO=k<0?.89f:1-.69f*S.occlusion(k,N,.211f);
 float grain=noise3(p*73)+.39f*noise3(p*172);
 float roughness=18;
 if(a.tag==BRICK||a.tag==STONE){
  float n=fbm3(p*14,3);
  c*=.78f+.24f*n+.21f*grain;
  roughness=8;
 }
 if(a.tag==RED||a.tag==TRIM||a.tag==GILT){
  c*=.918f+.11f*noise3(p*16)+.036f*grain;
  roughness=134;
 }
 if(a.tag==IRON||a.tag==WOOD)roughness=57;
 if(a.tag==CAT||a.tag==PAWS||a.tag==EAR){
  c*=.871f+.24f*grain;
  roughness=14;
 }
 float spec=roughness>30?.32f:.028f;
 if(a.tag==ROAD||a.tag==STONE)spec=.174f;
 if(a.tag==EYE)spec=.619f;
 float sodium=a.tag==RED||a.tag==TRIM?.61f:dot(c,V(.57f,.391f,.039f));
 if(a.tag==IRON)sodium=.052f;
 V cold=V(.0012f,.0014f,.0032f);
 float facing=sat(.72f+.31f*N.y);
 V color=amber*((.118f*facing+street*fall*1.98f)*sodium);
 if(a.tag==CAT||a.tag==PAWS||a.tag==EAR){color+=amber*(.091f*sat(N.y+.61f)+.295f*sq(1-sat(dot(E,N)))*sat(dot(N,sun)+.39f));}
 color+=amber*spec*fall*pow(sat(dot(R,sun)),roughness);
 if(a.tag==IRON&&p.y>3.04f)color+=amber*(.042f+.086f*sat(N.y));
 if(control)color=c*(street*fall*1.917f+.119f*facing);
 V white=V(1.29f,1.56f,1.79f);
 color+=white*(c*(direct+.193f)+spec*pow(sat(dot(R,head)),roughness))*beam;
 if(a.tag==EYE)color+=V(.66f,1.07f,.32f)*beam*ss(.243f,.48f,lum(c))+.61f*V(pow(sat(dot(R,head)),31.f));
 if(a.tag==ROAD||a.tag==STONE){
  float wave=fbm3(p*V(9,21,31),3);
  float pool=ss(-.82f,.2f,fbm(p.x*3,p.z*2,3))*.71f+.191f;
  color+=amber*(.73f*pool*gauss((p.x+1.563f+.24f*wave)/.234f)*ss(.12f,1.83f,p.z));
  color+=white*(.496f*pool*gauss((p.x-L.cx*.671f+.173f*wave)/.52f)*ss(.21f,1.73f,p.z));
 }
 return cold+color*AO;
}
void frame(int f,int w,int h){
 float t=f/24.f;
 Sweep L(t);Tabby cat(t);
 Stage S(w,h,2),M(1,1,1);
 S.aim(V(-1.45f+.212f*t,1.516f,8.53f),V(.156f,1.58f,0),7.51f-.229f*ss(.1f,5.99f,t));
 S.light(V(-.71f,1,.41f),V(0,1.46f,0),7.48f,1536);
 S.key.aim(S.ls,S.ls,lamp,lamp+unit(V(.47f,-1,-.154f)),5.21f);
 M.aim(V(0,0,12),V(0,0,0),1.f);
 M.light(L.lamp2-V(.16f,1.32f,0),V(.0f,1.47f,0),7.42f,1480);
 M.key.aim(M.ls,M.ls,L.lamp2,V(.36f,1.29f,0),8.31f);
 scene(S,cat);scene(M,cat);curb(S);
 Stage R(w/2,h/2,1);
 R.eye=S.eye;R.eye.w=R.w;R.eye.h=R.h;R.eye.p.y*=-1;R.eye.n.y*=-1;R.eye.u.y*=-1;R.eye.v.y*=-1;
 R.eye.f*=.25f;R.eye.shiftY*=.25f;R.eye.shiftX*=.25f;
 scene(R,cat);
 R.resolve([&](int k,V p,V N,V E,Film a){return shade(S,M,L,-1,p,N,E,a);},[&](V d){return V(.005f);});
 R.image.blur(1);
 S.resolve([&](int k,V p,V N,V E,Film a){V c=shade(S,M,L,k,p,N,E,a);
  if(a.tag==ROAD||(a.tag==STONE&&N.y>.74f)){
    float g=fbm(p.x*21,p.z*31,3),u=fbm(p.x*3,p.z*5,3);
    float gain=(a.tag==ROAD?.67f:.166f)*(.61f+.39f*ss(-.55f,.151f,u));
    float x=float(k%S.w)*.25f,y=float(k/S.w)*.25f;
    V reflect=R.image.sample(x+1.7f*g,y+8*g-1.46f*u);
    c+=reflect*gain;
  }
  return c;},[&](V d){return V(.002f,.002f,.003f);});
 cat.fur(S,amber*.189f+V(.391f)*L.beam(cat.head));
 V bulb=S.eye.scan(lamp);
 for(int j=0;j<S.h;++j)for(int i=0;i<S.w;++i){
  float r=(sq(i-bulb.x)+sq(j-bulb.y))/sq(S.eye.f*.08f);
  S.image(i,j)+=amber*(.247f/(1+2.96f*r)+.184f*expf(-r*4));
 }
 RNG G{41292};
 for(int i=0;i<836;i++){
  float x=G.span(-5,5),z=G.span(-1.21f,2.74f);
  float y=5.61f*frac(G.r()-t*G.span(1.1f,1.7f));
  V a=V(x+.087f*t,y,z),b=a+V(-.007f,G.span(.052f,.126f),.0f);
  float light=1.21f/(.38f+norm2(a-lamp));
  V c=amber*light+V(1.25f,1.42f,1.53f)*L.beam(a);
  S.hair(a,b,.0021f,c,G.span(.023f,.088f),false,true);
 }
 S.print(8.61f,6.1f,3.2f,.108f,.013f,1.08f).write();
}
int main(int argc,char**argv){
 if(argc!=6)return 1;
 initNoise();
 int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),count=atoi(argv[5]);
 for(int i=0;i<count;++i)frame(f+i,w,h);
}
