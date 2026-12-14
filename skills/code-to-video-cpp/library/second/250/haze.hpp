// Approximate a Gaussian integral through each lit column in the rain. Clip
// against the nearest actual surface, including the rolling umbrella.
inline float shaft(V eye,V ray,float end,V start,float horizontal,float vertical,float spread,float hot,float range){
 if(eye.z<start.z||end>start.z+range)return 0;
 float lo=pos(end-start.z),hi=min(eye.z-start.z,range);
 float ax=eye.x-start.x+ray.x*(start.z-eye.z),ay=eye.y-start.y+ray.y*(start.z-eye.z);
 float bx=ray.x-horizontal,by=ray.y+vertical;
 float bb=bx*bx+by*by+.0002f;
 float q=clamp(-(ax*bx+ay*by)/bb,lo,hi);
 float radius=123+q*spread;
 float dx=(ax+q*bx)/radius,dy=(ay+q*by)/radius;
 float r2=dx*dx+dy*dy;
 if(r2>4)return 0;
 float span=min(hi-lo,radius/sqrt(bb));
 float strength=(1+.00024f*q);
 return hot*expf(-1.22f*r2)*sat(span/391.f)*S(range,range*.57f,q)/strength;
}
inline void vapour(Film&s,Beats b) {
 const V eye=s.cam.f.p,spot=searchLight(b);
 float a=searchAngle(b);
 for(int j=0,i=0;j<s.h;j++)for(int k=0;k<s.w;k++,i++){
  V ray=s.ray((k+.5f)*s.ss,(j+.5f)*s.ss);
  float end=s.z[i]>0?eye.z+ray.z/s.z[i]:-19100;
  ray=ray/ray.z;
  float fog=shaft(eye,ray,end,spot,tanf(a),.19f/cs(a),.103f,126,9800);
  for(float d:{-1.f,1.f})fog+=shaft(eye,ray,end,b.car+V(d*667,698,121),.046f,.088f,.139f,54,6750);
  s.color[i]+=grey(fog);
 }
}
inline void spatters(Film&s,Beats b){
 // A few close, backlit drops cross the front focal plane. The dense rain inside
 // the street still comes from the reference's original world-space trajectories.
 float time=b.f/24;
 for(int i=0;i<1134;i++){
  float z=718+843*noise(i,73);
  float y=3520*frac(noise(i,72)-1.69f*time);
  float x=2456*randpm(i,71)+(y-1500)*.231f;
  V p(x,y,z);
  V a=s.cam.screen(p),c=s.cam.screen(p+V(21,99,2));
  float q=a.z;
  a=a/s.ss;c=c/s.ss;
  float count=len(a-c);
  if(count>115||a.x<0||a.x>s.w||a.y<0||a.y>s.h+count)continue;
  for(int j=0;j<count;j++){
    float v=j/count;V pos=mix(a,c,v);int x=int(pos.x),y=int(pos.y);
    if(x<0||y<0||x>=s.w-1||y>=s.h-1)continue;
    int k=y*s.w+x;
    if(s.z[k]>q)continue;
    float power=(.052f+.12f*noise(i,99))*sn(pi*v);
    s.color[k]=mix(s.color[k],grey(226),power*(1-frac(pos.x)));
    s.color[k+1]=mix(s.color[k+1],grey(226),power*frac(pos.x));
  }
 }
}
