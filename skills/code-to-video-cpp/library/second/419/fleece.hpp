// Project compact clumps and individual bent filaments from persistent barycentric roots.
// Interior knots absorb light. Long flyaways pick up the warm backlight.
void Stage::fibres(){
 float f=cam.focal*.5f;
 auto line=[&](V a,V b,V c,float opacity){
   V delta=b-a;
   float l=max(abs(delta.x),abs(delta.y));
   if(l>96)return;
   int count=int(l)+1;
   for(int j=0;j<count;j++){
     V q=a+delta*((j+.5f)/count);
     int x=int(q.x),y=int(q.y);
     if(x<1||x>=w-1||y<1||y>=h-1)continue;
     auto put=[&](int i,float k){
       auto&d=depths[i];
       if(d.z+.016f<q.z)return;
       d.light=mix(d.light,c,k*opacity);
       if(d.z>q.z+.16f){d.z=q.z;d.coc=min(d.coc,max(.15f,(abs(q.z-focus)-keep)*aperture/q.z));}
     };
     int i=y*w+x;
     float u=q.x-x,v=q.y-y;
     put(i,(1-u)*(1-v));put(i+1,u*(1-v));put(i+w,(1-u)*v);put(i+w+1,u*v);
   }
 };
 float density=clamp(w/1024.f,.55f,1.f);
 uint32_t k=0;
 for(auto &tri:faces){
   if(tri.m!=COAT&&tri.m!=FELT&&tri.m!=FLUFF)continue;
   k+=24679;
   auto &A=verts[tri.a],&B=verts[tri.b],&C=verts[tri.c];
   V e=B.p-A.p,g=C.p-A.p;
   float area=.5f*len(cross(e,g));
   float length=tri.m==COAT?.022f:tri.m==FLUFF?.058f:.039f;
   int num=min(150,int(area*4020*density+rnd(k)));
   for(int j=0;j<num;j++){
     uint32_t i=k+j*131;
     float u=rnd(i+12),v=rnd(i+13);if(u+v>1){u=1-u;v=1-v;}
     V p=A.p+e*u+g*v;
     V a=cam.project(p);if(a.z<.2f)continue;
     float scale=f/a.z;
     a.x=.5f*(w-1)+a.x*scale;a.y=.5f*(h-1)-a.y*scale;
     if(a.x<0||a.x>w-1||a.y<0||a.y>h-1)continue;
     auto &ref=depths[int(roundf(a.y))*w+int(roundf(a.x))];
     if(ref.z+.134f<a.z)continue;
     V n=norm(A.n*(1-u-v)+B.n*u+C.n*v);
     float nv=dot(n,cam.axes.z);
     if(nv<-.3f)n=-n;
     V bend=norm(V{bipolar(i+1),bipolar(i+2),bipolar(i+3)});
     V t=norm(cross(n,bend)),orth=cross(t,n);
     float fluff=pow4(rnd(i+9)),q=length*scale*(.48f+rnd(i+4)+fluff*.86f);
     float comp=tri.m==FLUFF?1-.65f*squish:1;
     V dir=cam.axes.inv(t+n*((.042f+.54f*fluff)*comp));
     V bias=cam.axes.inv(orth*bipolar(i+6)+n*.28f);
     V b=a+(dir*.45f+bias*.29f)*V{1,-1,-1/scale}*q;
     V c=a+dir*V{1,-1,-1/scale}*q;
     float rim=pow4(1-abs(nv));
     V base=A.col*(1-u-v)+B.col*u+C.col*v;
     V wool=mix(ref.light,base*(.65f+.55f*sat(dot(n,lamp))),ref.z-a.z>.2f?.95f:.28f);
     wool=wool*(1+.31f*bipolar(i+7))+V{1,.76f,.4f}*(rim*fluff*102+10*bipolar(i+18));
     line(a,b,wool,.59f);line(b,c,wool,.39f);
   }
 }
}
