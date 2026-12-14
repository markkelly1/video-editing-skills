#pragma once
// Contour tessellation and extrusion adapted from the extracted Counter::Station.
// Positions are in metres. Y is height, +Z faces the camera.
#include "forms.hpp"
namespace Terminal{
enum {paint,matt,glass,aluminium,lit,whiteStone,baseTile,blackType,graphite,redPaint,cloth,hair,bronze};
const Ink ink(0x0c1117,blackType),edge(0x262d32,graphite),wall(0xe9eeef,whiteStone),snow(0xf8fafa,paint),alu(0x909da3,aluminium),brushed(0xcad2d6,aluminium),dark(0x262c32,matt),steel(0x445361,aluminium),window(0x2e414a,glass),lamp(0xf6ffff,lit),ember(0xff1516,redPaint),ruby(0xe61413,redPaint),redEdge(0xa30d12,redPaint);
using Loop=vector<V>;
struct Contour:Loop{
   Contour(V a){push_back(a);}
   void corner(V p){push_back(p);}
   void curveTo(V a,V b,V c,int steps=13){
    V p=back();
    for(int i=1;i<=steps;i++)push_back(bez(p,a,b,c,float(i)/steps));
   }
};
Loop ellipse(float x,float y,float rx,float ry,int n=80){
 Loop out;for(int i=0;i<n;i++)out.push_back({x+rx*cs(i*tau/n),y+ry*sn(i*tau/n),0});return out;
}
struct SignWriter:Atelier {
 // Slice each non-convex shape at the exact vertex ordinates, then extrude the true boundary.
 void printType(Basis b,vector<Loop> paths,float depth,Ink c,Ink side){
    vector<float> levels;
    for(auto&loop:paths){
      int n=loop.size();
      for(int i=0;i<n;i++){
        V a=loop[i],d=loop[(i+1)%n];levels.push_back(a.y);
        V p=b.at(a),q=b.at(d),h=b.z*depth;
        V n0=unit(cross(p-b.at(loop[(i+n-1)%n]),b.z)),n1=unit(cross(q-p,b.z)),n2=unit(cross(b.at(loop[(i+2)%n])-q,b.z));
        V na=dot(n0,n1)>.72f?unit(n0+n1):n1,nb=dot(n1,n2)>.72f?unit(n1+n2):n1;
        squad(p,q,q-h,p-h,na,nb,nb,na,side);
      }
    }
    std::sort(levels.begin(),levels.end());levels.erase(std::unique(levels.begin(),levels.end()),levels.end());
    for(size_t j=1;j<levels.size();j++){
      float a=levels[j-1],d=levels[j];if(d-a<1.e-6f)continue;
      vector<std::pair<float,float>> cut;
      for(auto& loop:paths)for(int i=0;i<(int)loop.size();i++){
        V l=loop[i],r=loop[(i+1)%loop.size()];
        if(l.y>r.y)std::swap(l,r);
        if(l.y>a||r.y<d||l.y==r.y)continue;
        auto x=[&](float y){return mix(l.x,r.x,(y-l.y)/(r.y-l.y));};
        cut.emplace_back(x(a),x(d));
      }
      std::sort(cut.begin(),cut.end(),[](auto l,auto r){return l.first+l.second<r.first+r.second;});
      for(size_t k=1;k<cut.size();k+=2){
        auto [x,y]=cut[k-1];auto [u,v]=cut[k];
        quad(b.at(x,a),b.at(u,a),b.at(v,d),b.at(y,d),c);
        quad(b.at(x,a,-depth),b.at(u,a,-depth),b.at(v,d,-depth),b.at(y,d,-depth),side);
      }
    }
 }

};
}
