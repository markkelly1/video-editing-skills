#pragma once
// A second geometric query against a hidden object. Its mesh never goes into
// the visible scene. Each shot deposits or scatters its own matter in mist().
struct Phantom:Stage{
 using Stage::Stage;
 struct Contact{V p,n,q,colour,eye;float z;int material;};
 template<class Fn>void trace(Fn read,bool shadows=true){
   if(shadows)raster<true>();
   raster<false>();
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
     int b=rw*2*y+2*x;
     const Sample *a=&samples[b];
     if(a->i<0)a=&samples[b+rw+1];
     if(a->i<0||1/a->w>depths[y*w+x].z+.001f)continue;
     auto face=faces[a->i];auto &A=verts[face.a],&B=verts[face.b],&C=verts[face.c];
     auto interp=[&](V aa,V bb,V cc){return aa+(bb-aa)*a->u+(cc-aa)*a->v;};
     V p=interp(A.p,B.p,C.p),n=norm(interp(A.n,B.n,C.n)),eye=norm(cam.eye-p);
     if(dot(eye,n)<0)n=-n;
     Contact s{p,n,interp(A.uv,B.uv,C.uv),interp(A.col,B.col,C.col),eye,1/a->w,face.m};
     read(x,y,s);
   }
 }
 // Project a fine cylindrical filament. The overlap fraction fades at its radius.
 void filament(V a,V b,float rad,V col,float alpha=1,bool add=false,float overshoot=.022f){
    V u=project(a),v=project(b);
    if(u.z<=.02f||v.z<=.02f)return;
    float r=rad*cam.focal/(ss*.5f*(u.z+v.z));
    float d=1.f/(sq(u.x-v.x)+sq(u.y-v.y)+1e-8f);
    int lo=max(0,int(min(u.x,v.x)-r-1)),hi=min(w-1,int(max(u.x,v.x)+r+1));
    int bottom=max(0,int(min(u.y,v.y)-r-1)),top=min(h-1,int(max(u.y,v.y)+r+1));
    for(int y=bottom;y<=top;y++)for(int x=lo;x<=hi;x++){
       float k=sat(((x-u.x)*(v.x-u.x)+(y-u.y)*(v.y-u.y))*d);
       float q=sq(x-u.x-k*(v.x-u.x))+sq(y-u.y-k*(v.y-u.y));
       if(q>sq(r+.81f))continue;
       Depth& info=depths[y*w+x];float z=mix(u.z,v.z,k);
       if(z>info.z+overshoot)continue;
       float m=alpha*min(1.f,2*r)*s(max(.55f,r+.675f),r-.58f,sqrtf(q));
       if(add)info.light+=col*m;else info.light=mix(info.light,col,m);
    }
 }
 void spread(int radius,float strength,float cutoff){
   // Two box convolutions over excess light, in a single exposure.
   vector<V> a(w*h);
   for(int i=0;i<w*h;i++){
     auto c=image[i];a[i]=c*s(cutoff,cutoff+155.f,max({c.x,c.y,c.z}));
   }
   int k=max(1,int(radius*w/1024.f+.5f));float inv=1.f/(1+2*k);
   for(int z=0;z<2;z++){
    for(int y=0;y<h;y++){
      V sum{};
      for(int x=-k;x<w;x++){
         if(x+k<w)sum+=a[y*w+x+k];
         if(x-k>0)sum=sum-a[y*w+x-k-1];
         if(x>=0)work[y*w+x]=sum*inv;
      }
    }
    for(int x=0;x<w;x++){
      V sum{};
      for(int y=-k;y<h;y++){
         if(y+k<h)sum+=work[(y+k)*w+x];
         if(y-k>0)sum=sum-work[(y-k-1)*w+x];
         if(y>=0)a[y*w+x]=sum*inv;
      }
    }
   }
   for(int i=0;i<w*h;i++)image[i]+=a[i]*strength;
 }
};
