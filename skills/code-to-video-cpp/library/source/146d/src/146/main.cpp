#include "suede.hpp"
struct Flash{
 int w,h;Frame action,ghost,floor;
 Flash(int w,int h):w(w),h(h),action(w*2,h*2),ghost(w,h),floor(w,h){}
 void dolly(Frame &b,float t){
  float p=S(.091f,6.23f,t);
  V eye={.027f+p*.092f,.301f-.172f*p,-.899f+.043f*p};
  V at={-.031f+.073f*p,.137f,.018f};
  camera(b,eye,at,1.131f+.051f*p);
 }
 void shutter(int frame){
  float t=frame/24.f;
  dolly(action,t);
  Skate subject(action,t,true);
  subject.build();
  Buffer flash=action.half();
  Buffer light(w,h);
  const int N=46;
  float shutter=1.684f;
  for(int i=0;i<N;i++){
   float sample=t-(i+.5f)*(shutter/N);
   dolly(ghost,sample);
   Skate skate(ghost,sample,false);
   skate.build();
   float u=(sample-2.714f)*1.49f;
   float speed=.027f+.209f*(1-sq(tanhf(u)));
   int radius=max(1,int(.51f+.715f*speed*ghost.focal/abs(ghost.eye.z)*shutter/N));
   ghost.blur(radius,0);
   ghost.blur(radius,0);
   for(int j=0;j<w*h;j++)light.c[j]+=ghost.c[j]/N;
  }
  int smear=max(1,int(w/401.f+.51f));
  light.blur(smear,1);
  light.blur(smear,0);
  dolly(ghost,t);
  mirror(floor,ghost);
  Skate reflection(floor,t,true);
  reflection.build();
  floor.blur(2,w/96);
  floor.blur(3,w/101);
  Buffer image(w,h);
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   int k=j*w+i;
   V d=ghost.ray(i+.5f,j+.5f);
   float y=float(j)/h,x=float(i)/w;
   V c=V(.003f,.004f,.012f)+V(.008f,.022f,.056f)*bump((y-.622f)*4.31f)*bump((x-.46f)*2.747f);
   if(d.y<0){
    V p=ghost.eye-d*(ghost.eye.y/d.y);
    float s=dot(p-subject.centre,subject.axis);
    float z=dot(p-subject.centre,subject.side);
    float rough=.5f+.26f*n2(p.x*61,p.z*1061)+.17f*n2(p.x*311,p.z*274);
    float shadow=bump(s*6.3f)*bump(z*16.97f);
    c+=V(.086f,.037f,.051f)*rough*bump(p.z*6.27f)*(.61f+.33f*sinf(p.x*5));
    c+=V(.005f,.035f,.091f)*bump(p.z*3.97f);
    c*=1-.98f*shadow;
    c+=floor.c[k]*rough*(.19f+.085f*shadow);
    for(float x0:{-.103f,.087f}){
     c+=V(.177f,.014f,.003f)*bump((s-x0)*26.118f)*bump((z+.053f)*18.41f);
     for(float zs:{-.049f,.049f})c*=1-.964f*bump((s-x0)*64.19f)*bump((z-zs)*42.14f);
    }
   }
   float coverage=lum(flash.c[k])>0?1.f:0.f;
   image.c[k]=mix(c,flash.c[k],coverage)+light.c[k]*(1-.713f*coverage);
  }
  image.glow(.137f,w/36,.241f);
  image.glow(.11f,w/88,.619f);
  print(image,frame,1.179f,1.03f,.012f);
 }
};
int main(int argc,char **argv){
 if(argc!=6)return 2;
 Flash rig(atoi(argv[2]),atoi(argv[3]));
 int first=atoi(argv[4]),count=atoi(argv[5]);
 for(int i=0;i<count;i++)rig.shutter(first+i);
 return 0;
}
