// Per-frame world-space triangle tree. Only the direct subject enters the reflection tree.
namespace optical {
V lo(V a,V b){return {min(a.x,b.x),min(a.y,b.y),min(a.z,b.z)};}
V hi(V a,V b){return {max(a.x,b.x),max(a.y,b.y),max(a.z,b.z)};}
float comp(V p,int k){return k==0?p.x:k==1?p.y:p.z;}
struct Arc{V a,e,f,c;int i;};
struct Node{V l=gray(1e8),h=gray(-1e8);int start=0,count=0,left=-1,right=-1;};
struct Hit{int i=-1;float t=1e8,u=0,v=0;};
struct Tree{
 vector<Arc> tris;vector<Node> nodes;
 int split(int i,int n){
   Node node;
   for(int j=i;j<i+n;j++){
    auto &t=tris[j];node.l=lo(node.l,lo(t.a,lo(t.a+t.e,t.a+t.f)));node.h=hi(node.h,hi(t.a,hi(t.a+t.e,t.a+t.f)));
   }
   node.l=node.l-gray(.00002f);node.h=node.h+gray(.00002f);
   int k=nodes.size();nodes.push_back(node);
   if(n<=6){nodes[k].start=i;nodes[k].count=n;return k;}
   V r=node.h-node.l;int a=r.x>=r.y&&r.x>=r.z?0:r.y>=r.z?1:2;
   nth_element(tris.begin()+i,tris.begin()+i+n/2,tris.begin()+i+n,[&](const Arc&A,const Arc&B){return comp(A.c,a)<comp(B.c,a);});
   int l=split(i,n/2),h=split(i+n/2,n-n/2);
   nodes[k].left=l;nodes[k].right=h;
   return k;
 }
 void make(Stage& d,int begin,int end){
   tris.clear();nodes.clear();tris.reserve(end-begin);nodes.reserve(end-begin);
   for(int i=begin;i<end;i++){
      auto f=d.faces[i];
      V a=d.verts[f.a].p,b=d.verts[f.b].p,c=d.verts[f.c].p;
      tris.push_back({a,b-a,c-a,(a+b+c)/3,i});
   }
   split(0,tris.size());
 }
 Hit ray(V p,V r,float far)const{
   V inv{1/(r.x+1e-20f),1/(r.y+1e-20f),1/(r.z+1e-20f)};
   Hit hit;hit.t=far;
   int q[64]={0};int num=1;
   while(num){
      auto& n=nodes[q[--num]];
      V a=(n.l-p)*inv,b=(n.h-p)*inv,l=lo(a,b),h=hi(a,b);
      if(max(max(l.x,l.y),max(l.z,.0001f))>min(min(h.x,h.y),min(h.z,hit.t)))continue;
      if(n.count){
       for(int j=0;j<n.count;j++){
         auto& m=tris[n.start+j];
         V e=cross(r,m.f),v=p-m.a;
         float det=dot(m.e,e);
         if(abs(det)<1e-11f)continue;
         float u=dot(v,e)/det;if(u<0||u>1)continue;
         V c=cross(v,m.e);
         float t=dot(m.f,c)/det;if(t<.00011f||t>=hit.t)continue;
         float w=dot(r,c)/det;if(w<0||w+u>1)continue;
         hit={m.i,t,u,w};
       }
      }else{q[num++]=n.left;q[num++]=n.right;}
   }
   return hit;
 }
 V bounce(Stage& d,V p,V r,Hit hit)const{
   auto f=d.faces[hit.i];
   auto &A=d.verts[f.a],&B=d.verts[f.b],&C=d.verts[f.c];
   auto interp=[&](V a,V b,V c){return a*(1-hit.u-hit.v)+b*hit.u+c*hit.v;};
   V n=norm(interp(A.n,B.n,C.n)),col=interp(A.col,B.col,C.col),uv=interp(A.uv,B.uv,C.uv);
   V x=p+r*hit.t;
   if(dot(n,r)>0)n=-n;
   float sh=d.shade(x,n),nl=dot(n,d.lamp),nv=sat(-dot(n,r));
   if(f.m==BRIGHT)return col;
   if(f.m==WOOD||f.m==CARVED){
      float g=noise(uv*V{5,157,151});
      col=col*(1+.076f*g+.047f*cosf(uv.z*243+uv.y*39+4*g));
   }
   float gloss=f.m==EYE||f.m==METAL?1:.12f;
   float glint=pow16(sat(dot(n,norm(d.lamp-r))));
   V light=mix(d.ground,d.sky,n.y*.5f+.5f)*(d.ambient/151)+gray(.16f*nv)+d.key*(.831f*sh*sat(nl+.137f));
   return col*sqrt3(light)+V{1,.864f,.693f}*(glint*gloss*149+25*pow4(1-nv));
 }
};
}
