// Capillary pinch-off. The free surface is an implicit envelope of round cross sections.
// Every section is circular in the y,z plane. A common pressure is solved from volume.
#include "studio.hpp"
float ring(float t,float k,float w,float b){return t<=k?0:sinf((t-k)*w)*expf(-(t-k)/b);}
float blend(float a,float b,float r){
  float h=sat(.5f+.5f*(b-a)/r);
  return mix(a,b,h)+r*h*(1-h);
}
struct Surface{
 float t,space,pressure,bridge,child,flow,offs,roll,form,wobble;
 Surface(float f):t(f){
   space=1.784f-1.611f*s(9,52,t)+1.644f*s(54,103,t);
   space+=.214f*pulse(57,79,83,101,t)+.096f*ring(t,101,.273f,13);
   form=pulse(25,41,60,83,t);
   wobble=.089f*ring(t,44,.36f,12)+.091f*ring(t,96,.381f,15);
   flow=1+.152f*pulse(10,25,32,46,t)-.171f*form+.107f*pulse(61,74,81,93,t)+wobble;
   bridge=-.386f+.537f*s(47,69,t)-.128f*s(71,96,t)-.332f*s(94,107,t);
   child=-.276f+.391f*s(60,84,t);
   offs=.035f*sinf(.064f*t)+.021f*ring(t,103,.38f,14);
   roll=.166f*(1-s(6,45,t))-.109f*pulse(54,81,96,121,t)+.021f*s(116,143,t);
   // Incompressible contents of two equal spheres. The pressure is radius squared.
   constexpr float target=(8.f/3.f)*.806f*.806f*.806f;
   float lo=.001f,hi=2;
   for(int n=0;n<25;n++){
      pressure=(lo+hi)*.5f;
      double sum=0;
      for(int k=0;k<2200;k++){
        float u=(k+.5f)*6.6f/2200.f-3.3f;
        sum+=max(0.f,area(u));
      }
      if(sum*(6.6/2200)<target)lo=pressure;
      else hi=pressure;
   }
 }
 float area(float x)const{
    float outer=flow;
    float l=pressure-sq((x-space)/outer),r=pressure-sq((x+space)/outer);
    float pair=blend(l,r,.257f+.423f*form);
    float seam=bridge-.012f*sq(x)-.059f*pow4(x/1.249f);
    seam-=.035f*pulse(82,94,101,113,t)*bell((x+.607f)/.379f);
    float bead=child-sq((x-offs)/(1.072f-.126f*s(95,107,t)+.136f*ring(t,102,.61f,14)));
    float central=blend(seam,bead,.147f-.087f*s(86,103,t));
    return blend(pair,central,.413f-.331f*s(76,104,t));
 }
 V axis(float x)const{
    float swing=(.128f*sinf(.115f*t)+.021f)*x*.355f;
    float bob=.069f*sinf(.093f*t);
    float rise=.451f*ring(t,99,.226f,17)*bell(x/.619f);
    return {x,bob+swing+rise,-.1f*sinf(x+.082f*t)};
 }
};
struct Section{
 float r2,dr;
 V c,d;
};
struct Glass{
 int w,h,ss=3;
 vector<V> image;
 Glass(int W,int H):w(W),h(H),image(w*h){}
 V shade(V n,V p,V key,float size){
   V L=norm(V{-.64f,.68f,.562f});
   float a=dot(L,n);
   float edge=1-sat(n.z);
   float low=s(.15f,-.88f,n.y);
   V body=mix(rgb(0xf11605),rgb(0xff8d1c),s(-.46f,1.02f,a));
   body+=V{26,43,7}*low;
   body+=V{27,28,6}*(edge*edge);
   body+=V{21,55,13}*s(.673f,.94f,dot(n,norm(V{.86f,-.21f,.248f})));
   V R=reflect(-Z,n);
   float qx=dot(R,key),qy=dot(R,norm(cross(key,L)));
   float fall=s(.43f,.73f,dot(R,L));
   float f=s(1.219f,.791f,sq(qx/.577f)+sq(qy/.243f));
   float gloss=fall*(.656f*f+.166f*pow4(sat(dot(R,L))));
   V rim=V{52,63,38}*sq(edge);
   return mix(body+rim,V{315,302,245},gloss);
 }
 void draw(int f){
    Surface surface(f);
    int samples=w*ss;
    float span=6.146f-.432f*surface.form;
    float du=span/samples;
    int extra=int(.5f/du)+4;
    vector<Section> table(samples+2*extra);
    for(int i=0;i<(int)table.size();i++){
      float x=((i-extra+.5f)-samples*.5f)*du;
      float h=.00065f;
      float deriv=(surface.area(x+h)-surface.area(x-h))/(2*h);
      V d=(surface.axis(x+h)-surface.axis(x-h))/(2*h);
      table[i]={surface.area(x),deriv,surface.axis(x),d};
    }
    float si=sinf(surface.roll),co=cosf(surface.roll);
    V sun=norm(V{-.64f,.68f,.562f});
    V key=norm(cross(sun,Z));
    fill(image.begin(),image.end(),V{});
    for(int y=0;y<h*ss;y++)for(int x=0;x<w*ss;x++){
       float X=(x+.5f-w*ss*.5f)*du;
       float Y=(h*ss*.5f-y-.5f)*du;
       float u=co*X+si*Y,v=co*Y-si*X;
       float ix=u/du+samples*.5f-.5f+extra;
       int j=floorf(ix);
       auto a=table[j],b=table[j+1];
       float k=ix-j;
       float r2=mix(a.r2,b.r2,k),dr=mix(a.dr,b.dr,k);
       V c=mix(a.c,b.c,k),delta=mix(a.d,b.d,k);
       float dy=v-c.y,z2=r2-dy*dy;
       V colour;
       if(z2>0){
         float z=sqrtf(z2);
         V n=norm(V{-.5f*dr-dy*delta.y-z*delta.z,dy,z});
         n=V{co*n.x-si*n.y,si*n.x+co*n.y,n.z};
         colour=shade(n,{X,Y,z+c.z},key,sqrtf(r2));
       }else{
         colour=mix(rgb(0xfcf9ee),rgb(0xf9ebd8),sat(.571f-.133f*Y+.043f*X));
         float sh=0;
         for(float p:{-surface.space,surface.space}){
           float wt=bell((X-p-.111f)/.684f)*bell((Y+1.159f)/.141f);
           sh+=(.464f*wt+.23f*bell((X-p-.216f)/.984f)*bell((Y+1.15f)/.249f))*(1-.517f*si*p);
         }
         sh+=.47f*s(82,100,f)*bell(u/.33f)*bell((Y+1.154f)/.115f);
         colour=colour-V{9,49,61}*sh;
       }
       image[(y/ss)*w+x/ss]+=colour*(1.f/(ss*ss));
    }
    vector<unsigned char> row(w*3);
    for(int y=0;y<h;y++){
       for(int x=0;x<w;x++){
         auto channel=[&](float v){return (unsigned char)clamp(v+.5f,.0f,255.f);};
         V v=image[y*w+x];
         row[x*3]=channel(v.x);row[x*3+1]=channel(v.y);row[x*3+2]=channel(v.z);
       }
       fwrite(row.data(),1,row.size(),stdout);
    }
 }
};
int main(int argc,char** argv){
 if(argc!=6)return 2;
 Glass g(atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++)g.draw(atoi(argv[4])+i);
 return 0;
}
