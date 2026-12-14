#pragma once
// Both sleeves use the same moving skeleton for geometry and contact.
struct Arm {
 V shoulder,elbow,wrist,pole,dir;
 Arm(float t,float side,bool hard){
  Frame torso=bodyAt(t);
  float splay=S(.16,.407,t),grip=S(.471,.601,t);
  Frame token=pose(centre(t),0,.093f*sn(11*t),-.17f+.12f*sn(18*t));
  shoulder=torso({side*154,369,0});
  wrist=torso({side*(394+132*splay),151+193*splay-116*(side<0),348-97*splay});
  wrist=mix(wrist,token(Grip{t,hard}.wrist(side)),grip);
  dir=unit(mix(unit(wrist-shoulder),Y,grip));
  pole=V(side*1.56f,-1,.58f);
  elbow=bone(shoulder,wrist,pole,284,248);
 }
};
struct Contact {
 struct Segment {V a,b;float r;};
 Segment path[6];float t;
 int n=0;
 Contact(float time,bool hard):t(time){
  for(float side:{-1.f,1.f}){
   Arm arm(t,side,hard);
   path[n++]={arm.shoulder,arm.elbow,71};
   path[n++]={arm.elbow,arm.wrist,58};
   if(t<.598f)path[n++]={arm.wrist,arm.wrist+arm.dir*142,55};
  }
 }
 V extent(Frame f,V size,float pressure)const{
  // Allow for 6 mm of side swelling and up to 11 mm of vertical crush.
  return size+V(6,11,6)*pressure;
 }
 float support(Frame f,V r,V n)const{
  return abs(dot(n,f.x))*r.x+abs(dot(n,f.y))*r.y+abs(dot(n,f.z))*r.z;
 }
 static V nearest(V p,Segment s){
  V d=s.b-s.a;return s.a+d*sat(dot(p-s.a,d)/max(1.f,dot(d,d)));
 }
 // Use a fixed outward direction for each block as the arms rise. Constrain
 // the entire oriented support of the block to the far side of both tubes,
 // including the bend at the elbow. The radial direction stays continuous.
 void prelift(Frame &f,V size,float pressure,V rest)const{
   if(f.p.x< -1075||f.p.x>378||abs(f.p.z)>1088||t<.275f)return;
   V r=extent(f,size,pressure);
   V riseAxis=unit(V((rest.x+350)*.73f,0,rest.z-48));
   if(t>.641f){
     float progress=S(.653f,.778f,t);
     float push=0;
     for(int i=0;i<n;i++){
      auto rod=path[i];
      float radius=support(f,r,riseAxis)+rod.r+5;
      for(V p:{rod.a,rod.b}){
       // Anticipate the lift so the blocks peel back before the hands arrive.
       float base=dot(p-f.p,riseAxis)+radius;
       if(p.y< -108)base-=min(132.f,(-108-p.y)*.57f);
       push=max(push,base);
      }
     }
     if(t<.855f)push=max(push,dot(centre(t)-f.p,riseAxis)+support(f,r,riseAxis)+149*S(.855f,.792f,t));
     f.p+=riseAxis*(push*progress);
   }
 }
 void resolve(Frame &f,V r)const{
   if(f.p.x< -1037||f.p.x>486||abs(f.p.z)>993||t<.282f)return;
   // In free fall, displace the impacted blocks along the local capsule normal.
   // At the lift, resolve any remaining contact along the same outward direction.
   float halfY=support(f,r,Y);
   for(int step=0;step<5;step++){
    bool changed=false;
    for(int i=0;i<n;i++){
     auto q=path[i];
     if(max(q.a.y,q.b.y)+q.r<f.p.y-halfY||min(q.a.y,q.b.y)-q.r>f.p.y+halfY)continue;
     V close=nearest(f.p,q),delta=f.p-close;
     float l=len(delta);if(l>len(r)+q.r+6)continue;
     V hit=unit(delta);
     if(l<.01f)hit=X;
     float needed=q.r+support(f,r,hit)+3;
     float depth=needed-min(dot(f.p-q.a,hit),dot(f.p-q.b,hit));
     if(depth>0){f.p+=hit*depth;changed=true;}
    }
    if(!changed)break;
   }
 }
};
