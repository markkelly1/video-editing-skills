#pragma once
#include "geometry.hpp"

// Search the fully resolved depth surface for transitions. Stamp the pen around
// edge midpoints before reduction so an oblique section keeps the same weight.
struct Drawing {
    int w,h,aa;
    Target paper;
    vector<float> heavy,guide;
    Drawing(int W,int H,int samples,V center,V view,float span):w(W),h(H),aa(samples),
      paper(Lens(center,view,W*aa,H*aa,span)),heavy(w*h),guide(w*h){}
    void stamp(vector<float> &buf,float x,float y,float r,float pen=1){
       int l=max(0,int(x-r-1)),b=min(w-1,int(x+r+1));
       int u=max(0,int(y-r-1)),v=min(h-1,int(y+r+1));
       for(int j=u;j<=v;j++)for(int i=l;i<=b;i++){
           float a=sat(.5f+(r-sqrtf(sq(x-i-.5f)+sq(y-j-.5f)))*.97f);
           float &old=buf[j*w+i];old=max(old,a*pen);
       }
    }
    void trace(float outer,float overlap,float crease){
       const float s=paper.lens.scale;
       int W=paper.w,H=paper.h;
       // Patch isolated subpixel pinholes at a shared mesh edge only if all four
       // surrounding samples belong to a single flat face in front of the hole.
       for(int y=1;y<H-1;y++)for(int x=1,i=y*W+1;x<W-1;x++,i++){
          auto &z=paper.d;
          if(z[i]+.03f>=z[i-1]||z[i]+.03f>=z[i+1]||z[i]+.03f>=z[i-W]||z[i]+.03f>=z[i+W])continue;
          auto n=paper.norm[i-1];
          if(dot(n,paper.norm[i+1])>.9999f&&dot(n,paper.norm[i-W])>.9999f&&dot(n,paper.norm[i+W])>.9999f
             &&fabsf(z[i-1]+z[i+1]-z[i-W]-z[i+W])<1.e-4f){
             z[i]=(z[i-1]+z[i+1])*.5f;paper.norm[i]=n;paper.col[i]=paper.col[i-1];
          }
       }
       // Neighbour depth is tested against the tangent at both endpoints.
       // Thus the two sides of a cylinder do not acquire internal hatch marks.
       for(int y=0;y<H-1;y++)for(int x=0,i=y*W;x<W-1;x++,i++){
          float z=paper.d[i];
          if(z==emptyZ&&paper.d[i+1]==emptyZ&&paper.d[i+W]==emptyZ)continue;
          for(int axis:{0,1}){
             int j=i+(axis?W:1);
             float zz=paper.d[j];
             if(z==emptyZ&&zz==emptyZ)continue;
             V n=paper.norm[i],m=paper.norm[j];
             float pen=max(paper.col[i].pen,paper.col[j].pen),r=0;
             if(z==emptyZ||zz==emptyZ)r=outer;
             else if(paper.col[i].c!=paper.col[j].c)r=overlap;
             else {
                V q=(axis?paper.lens.down:paper.lens.right)+paper.lens.dir*((zz-z)*s);
                if(fabsf(zz-z)*s>4.8f&&(fabsf(dot(n,q))>1.8f||fabsf(dot(m,q))>1.8f))r=overlap;
                else if(dot(n,m)<.82f)r=crease;
             }
             if(r>0)stamp(heavy,(x+1.f-axis*.5f)/aa,(y+.5f+axis*.5f)/aa,r*(w/1024.f)*.5f*pen);
          }
       }
    }
};
