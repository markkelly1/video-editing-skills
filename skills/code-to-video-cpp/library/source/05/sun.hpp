#pragma once
// Common perspective shadow pass for the two ground-based studies.
struct Sun{
 V center,light;Raster depth;float bias;
 Sun(V c,V key,float width,int size=1536):center(c),light(norm(key)),
  depth(size,size*9/16,Cam(c+light*width*3.75f,c,3.75f)),bias(width*.00115f){}
 float test(V w)const{
  V p=depth.screen(w);
  int u=(int)p.x,v=(int)p.y;
  if(u<2||u>=depth.w-3||v<2||v>=depth.h-3)return 0;
  float a=p.x-u,b=p.y-v;
  float k=p.z-bias,T=0;
  for(int j=-1;j<=2;j++){
   float q=j==-1?1-b:j==2?b:1.f;
   const float* z=&depth.z[(v+j)*depth.w+u];
   T+=q*((z[-1]<k)*(1-a)+(z[0]<k)+(z[1]<k)+a*(z[2]<k));
  }
  return T/9.f;
 }
};
