// Last Call  |  LX 27
// One continuous crane from the change notice to the gate threshold.
#include "furniture.hpp"
namespace Terminal {
struct SceneLX:Concourse{
 SceneLX(float time):Concourse(time){
  hall();furniture();people();
  float reveal=ease(-13,69,t);
  float level=ease(-6,68,t);
  float swing=.441f*(1-level);
  V aim=mix(V(.52f,2.218f,-2.09f),V(0,1.643f,.005f),reveal);
  float range=mix(16.11f,37.31f,reveal);
  float height=mix(.773f,.939f,reveal);
  float reunion=ease(74,131,t);
  aim=mix(aim,V(4.139f,1.513f,-2.835f),reunion);
  range=mix(range,26.68f,reunion);
  height=mix(height,.894f,reunion);
  V view=aim+V(cs(height)*sn(swing),sn(height),cs(height)*cs(swing))*range;
  cam.look(view,aim,43.10f-4.08f*reveal);
  if(std::getenv("POSE")){
   const Route r(0); V mark=r.pos(t/24.f).p+Y*.898f;
   cam.look(mark+V(1.769f,.585f,3.38f),mark,59.1f);
  }
  sun={unit(V(-1.115f,.937f,.995f)),{.39f,1.79f,.91f},26.5f,2688,.016f};aoSize=.11f;
 }
 Frame sheen=Frame(1,1);
 void reflection(int w,int h){
   Camera ref=cam;
   ref.b.p.y*=-1;ref.b.x.y*=-1;ref.b.y.y*=-1;ref.b.z.y*=-1;
   Scene cast;
   for(auto &g:tris)if(g.ink.mat!=baseTile&&g.p.y>.009f&&g.q.y>.009f&&g.r.y>.009f)cast.tris.push_back(g);
   Raster probe(w,h);
   Sun noLight=sun;noLight.resolution=0;
   probe.draw(cast,ref,noLight);
   sheen=Frame(w,h);
   for(int i=0;i<w*h;i++){
    if(probe.ids[i]<0){sheen.pix[i]=V(1);continue;}
    auto &g=cast.tris[probe.ids[i]];
    V n=g.smooth?unit(probe.normal[i]):probe.normal[i];
    float a=std::abs(dot(n,noLight.dir));
    sheen.pix[i]=g.ink.color*(.67f+.342f*a);
   }
   sheen.blur(max(1,w/460));sheen.blur(max(1,w/305));
 }
 V sky(V ray)const{return rgb(0xe1e7ee);}
 V surface(const Pixel&a,const Raster&r)const{
   V p=a.p,n=a.n,c=a.ink.color,v=-a.ray;
   int m=a.ink.mat;
   float rim=pow4(1-a.nv),l=pos(a.nd)*a.l,spec=pos(dot(n,unit(v+sun.dir)));
   if(m==blackType)return c*(.77f+.102f*n.y+.283f*l)+V(.022f*rim);
   if(m==lit)return c*1.32f;
   if(m==graphite)return c*(.796f+.351f*l+.264f*n.y)+V(.028f*rim);
   if(m==baseTile||m==whiteStone){
     float pen=.016f,light=0;
     if(a.nd>0){
       V q=p+n*.033f;
       light=r.shadow(q+r.light.x*pen)+r.shadow(q-r.light.x*pen)+r.shadow(q+r.light.y*pen)+r.shadow(q-r.light.y*pen);
       l=.32f*r.shadow(q)+.17f*light;
     }
     V col=c*(V(.565f,.614f,.666f)+V(.434f,.385f,.342f)*l);
     if(m==baseTile){
       float line=min(abs(fract(p.x*.5f)-.5f),abs(fract(p.z*.5f)-.5f));
       float cell=.004f*signedf(int(floorf(p.x*.5f)),int(floorf(p.z*.5f)));
       col*=1-cell-.059f*ease(.006f,.001f,line)-.109f*a.ao;
       float kick=pos(1.f-(p.z+4.02f)*.996f);
       col*=1-.121f*sat(kick);
       V gloss=sheen.bilerp((a.x+.5f)/4-.5f,(a.y+.5f)/4-.5f);
       col*=V(1.f)+(gloss-V(1.f))*(.085f+.189f*rim);
       // A clerestory grid modulates daylight along the edges of the floor.
       float roof=p.x+.567f*p.z;
       float border=ease(4.46f,10.949f,abs(roof));
       float slot=abs(fract(roof*.202f+.264f)-.50f);
       float bar=ease(.065f,.014f,slot);
       col*=V(1.f)-V(.196f,.164f,.142f)*border*(.153f+.82f*bar);

     }else{
       col*=1-.061f*ease(.005f,.002f,abs(fract(.448f*p.x)-.5f))-.09f*a.ao;
     }
     return col;
   }
   V reflected=reflect(a.ray,n);
   float band=gauss((reflected.y-.233f)*13.f)+.63f*gauss((reflected.y+.446f)*8.f);
   if(m==glass){
     V col=mix(c,rgb(0x8a9ba4),ease(.162f,.9f,reflected.y));
     col+=V(.155f*band+.11f*rim+.12f*ease(.73f,.79f,fract(p.x*.42f+.073f*p.y)));
     return col*(.737f+.284f*l);
   }
   if(m==cloth||m==hair||m==bronze){
    float sp=m==hair?.097f:.047f;
    return (c*(.669f+.163f*n.y+.42f*l)+V(.014f*rim+sp*pow16(spec)*a.l))*(1-.303f*a.ao);
   }
   V lit=c*(.701f+.122f*n.y+.422f*l)+V(.024f*rim+.317f*pow32(spec)*a.l);
   if(m==redPaint)lit=c*(.664f+.106f*n.y+.68f*l)+V(.057f,.039f,.038f)*band+V(.44f*pow64(spec)*a.l);
   if(m==aluminium)lit+=V(.259f*band+.045f*rim);
   return lit*(1-a.ao*.247f);
 }
 Frame print(int w,int h){
   reflection(w/2,h/2);
   Frame f=develop(*this,cam,sun,w,h,2,*this);

   return f;
 }
};
}
int main(int argc,char**argv){
 if(argc!=5)return 2;
 int w=atoi(argv[1]),h=atoi(argv[2]),frame=atoi(argv[3]),n=atoi(argv[4]);
 // One deterministic shutter per frame. In the fast vane turn the two
 // additional evaluations keep the edge a single moving silhouette.
 for(int i=0;i<n;i++){
   int k=frame+i;
   bool proof=std::getenv("INSTANT")||std::getenv("POSE");
   int samples=proof||k>=138?1:k>21&&k<34?5:3;
   Frame out(w,h);
   for(int j=0;j<samples;j++){
    float t=k+((j+.5f)/samples-.5f)*.392f;
    Frame s=Terminal::SceneLX(t).print(w,h);
    for(int x=0;x<w*h;x++)out.pix[x]+=s.pix[x]*s.pix[x];
   }
   for(auto &p:out.pix)p={sqrtf(p.x/samples),sqrtf(p.y/samples),sqrtf(p.z/samples)};
   out.halo(.217f,.977f,.006f);Atelier().grain(out,.0037f,.031f);
   out.output();
 }
}
