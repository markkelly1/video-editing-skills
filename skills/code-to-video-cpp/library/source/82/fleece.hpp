#pragma once
// Continuous directional pelage over a patterned and deformed animal surface.
namespace Pelage {
template<class Shape,class Paint>void skin(Stage&g,Shape shape,Paint paint,int count,int seed,float length,V comb,int nu=38,int mat=FUR){
   g.globe(mat,nu,nu/2,[&](V q,float u,float v){return Vertex{shape(q),paint(q),q};});
   for(int i=0;i<count;i++){
     int k=seed+i*17;
     float y=bipolar(k+1),r=sqrtf(max(0.f,1-y*y)),a=rnd(k+2)*tau;
     V q{r*sinf(a),y,r*cosf(a)};
     V p=shape(q);
     M b=orient(q);
     V n=norm(cross(shape(norm(q+.01f*b.x))-p,shape(norm(q+.01f*b.y))-p));
     if(dot(n,g.cam.eye-p)<-1.49f)continue;
     V flow=comb-n*dot(n,comb);
     V jitter=V{bipolar(k+3),bipolar(k+4),bipolar(k+5)};
     V edge=norm(n*.42f+flow+.21f*jitter);
     float l=length*(.73f+.54f*rnd(k+6));
     V c=paint(q)*(.82f+.33f*rnd(k+7));
     g.strand(mat,2,[&](float u){
        V strand=bez(p-n*.003f,p+n*(l*.43f)+edge*(l*.31f),p+edge*l,u);
        return Vertex{strand,c*(.74f+.41f*u),{u,q.y,q.z},norm(n+jitter*.18f)};
     },max(.0026f,min(.0071f,length*.071f)),.0004f);
   }
}
}
