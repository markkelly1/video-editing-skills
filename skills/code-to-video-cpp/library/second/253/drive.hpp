// Chainline at +46 mm. One sprocket pitch advances one link, and the top
// and bottom runs are the exact external tangents of the pitch circles.
static constexpr float pitch=12.7f,RR=15*pitch/tau,RF=54*pitch/tau;
V R0=rear+Z*46.f,F0=bb+Z*46.f;
struct Path{
 float phi=atan2f(bb.y-rear.y,bb.x-rear.x);
 float alpha=acosf((RR-RF)/len(bb-rear));
 float U=phi+alpha,L=phi-alpha;
 float line=sqrtf(len2(bb-rear)-sq(RF-RR));
 float big=2*alpha*RF,small=(tau-2*alpha)*RR;
 V eval(float x,V a,V b)const{
   float tot=2*line+big+small;
   x=frac(x/tot)*tot;
   if(x<line)return mix(a+RR*radial(U),b+RF*radial(U),x/line);
   x-=line;
   if(x<big)return b+RF*radial(U-x/RF);
   x-=big;
   if(x<line)return mix(b+RF*radial(L),a+RR*radial(L),x/line);
   return a+RR*radial(L-(x-line)/RR);
 }
}route;
void chain(){
 float progress=cycle*RR;
 int count=98;
 // Paired plates are slightly waisted. Both outer and inner links seat on
 // bushed rollers, and each outer rivet is individually embossed.
 for(int i=0;i<count;i++){
   V a=route.eval(i*pitch+progress,R0,F0);
   V b=route.eval((i+1)*pitch+progress,R0,F0);
   V t=norm(b-a),k=cross(Z,t);
   bool inner=i%2;
   float space=inner?2.48f:3.56f;
   V tint=inner?bronze*.80f:amber;
   bar(IRON,a-Z*4.14f,a+Z*4.14f,3.495f,gun,8);
   for(int j:{1,-1}){
     V z=Z*j;
     V p=a+z*space,q=b+z*space;
     V N=tint*((j>0)?1.f:.63f);
     grid(LINK,8,8,[&](float u,float v){
       float y=cosf(tau*u),h=spow(sinf(tau*u),.48f);
       float x=2*v-1;
       float r=.14f+3.98f*sqrtf(pos(1-sq(max(0.f,(abs(x)-.53f)/.47f))))-1.3f*bell(x*3);
       return Vertex{(p+q)*.5f+t*(x*10.7f)+k*r*spow(y,.48f)+z*(h*.52f),N,{u,v}};
     },true);
     V rivet=a+z*4.14f;
     grid(IRON,8,1,[&](float u,float v){return Vertex{rivet+radial(u*tau)*(1.66f*v),ti*.83f,{u,v},z};},true);
   }
 }
}
void sprocket(V p,float r,int teeth,float angle){
 bool big=teeth>20;
 const V col=big?V{.33f,.343f,.367f}:alloy*.72f;
 int n=teeth*8;
 grid(IRON,n,9,[&](float u,float v){
   float theta=u*tau+angle;
   float tooth=s(.129f,.418f,cyc(u*teeth));
   float h=r-3.74f+7.96f*tooth;
   V section[]={{r-(big?16.f:11.f),-2},{h-3,-2},{h-.76f,-1.9f},{h,-1.f},{h,1.f},{h-.92f,1.8f},{h-3,2},{r-(big?16.f:11.f),2},{r-(big?16.6f:11.6f),1.f},{r-(big?16.6f:11.6f),-2.f}};
   auto q=section[int(v*9+.5f)];V e=radial(theta);
   return Vertex{p+e*q.x+Z*q.y,col*mix(1.f,2.22f,s(r-7,r,q.x)),{u,v}};
 },true);
 if(big){
    turn(IRON,p,Z,alloy*.28f,{{88,-3},{99,-2.8f},{100,-2},{100,2},{99,3.1f},{98,3.44f},{81.6f,3.44f},{79,3.32f},{78,2.4f},{78,-2.7f},{88,-3}},104);
    ring(TURN,p+Z*3.42f,{},96.4f,.67f,ti,144,7);
    ring(TURN,p+Z*3.42f,{},80.1f,.98f,ti*.63f,140,7);
    ring(IRON,p+Z*3.44f,{},92.66f,1.34f,gun,120);
    for(int i=0;i<5;i++){
      float a=crank+i*tau/5;
      V e=radial(a),f=cross(Z,e);
      // Asymmetric spider, swept cut-outs and captive countersunk M8 bolts.
      grid(IRON,22,30,[&](float u,float v){
        float x=cosf(u*tau),h=sinf(u*tau);
        float r=10+v*78;
        float w=24.8f-15.1f*s(.09f,.73f,v)+6*pow4(v);
        float t=sinf(v*pi)*7.7f+w*spow(x,.65f);
        return Vertex{p+e*r+f*t+Z*(spow(h,.56f)*(6.2f-3.35f*v)+2.3f*(1-v)),alloy*.51f,{u,v}};
      },true);
      V b=p+e*74.f+f*4.4f;
      drum(IRON,b,Z,8.81f,-2.3f,4.1f,gun,1.2f,20);
      ring(TURN,b+Z*4.18f,{},6.82f,.71f,ti,20);
      screw(b+Z*4.4f,Z,5.9f,ti,a);
      for(int j=-3;j<=3;j++){
        V q=p+radial(a+.066f*j+.56f)*86.39f+Z*3.59f;
        grid(VOID,9,1,[&](float u,float v){return Vertex{q+radial(u*tau)*3.1f*v,W,{u,v},Z};},true);
      }
    }
 }else{
   drum(IRON,p,Z,21.f,-2.6f,2.8f,ti*.75f,.71f,32);
   ring(ANOD,p+Z*2.8f,{},17.f,1.4f,bronze,28);
 }
}
void drive(){
 // All drivetrain motion is derived from the same wheel displacement.
 if(span<447)return;
 sprocket(F0,RF,54,route.U-(cycle*RR-route.line)/RF);
 sprocket(R0,RR,15,route.U-cycle);
 chain();
 for(int j:{1,-1}){
   V z=Z*j;
   drum(IRON,bb,z,25.f,35,54,gun,2.55f,40);
   drum(TURN,bb,z,22.f,51.2f,55,ti,.8f,36);
   V p=bb+z*64.f,e=radial(crank)*j,f=cross(z,e);
   V toe=p+e*165;
   // forged arm, bevelled web and stepped spindle
   grid(IRON,24,37,[&](float u,float v){
     float q=spow(cosf(u*tau),.70f),h=spow(sinf(u*tau),.70f);
     float r=21.f-9.1f*s(.05f,.7f,v)+2.61f*pow4(v);
     V c=p+e*(165*v)+z*(v*9-2);
     return Vertex{c+f*(q*r)+z*(h*(10.f-v*1.4f)),alloy*.387f,{v,u}};
   },true);
   drum(IRON,p,z,20.7f,-10.3f,7.96f,gun,3.f,32);
   ring(TURN,p+z*8.f,orient(z),12.f,1.29f,ti,28);
   drum(ANOD,p,z,9.46f,7,8.49f,scarlet,.28f);
   screw(p+z*8.08f,z,6.5f,ti,crank);
   drum(IRON,toe,z,14.f,-1.2f,13.8f,gun,2.43f,24);
   drum(TURN,toe,z,7.41f,13.05f,64.4f,ti,.74f,18);
   // Clip-in pedals. A free axle keeps each spring jaw horizontal.
   V k=toe+z*55.f;
   block(IRON,k,{27,7.12f,28},gun,5,rz(.065f*j),2);
   block(IRON,k-X*25+Y*2,{12,8.7f,24},alloy*.36f,4.2f,rz(.15f),2);
   drum(TURN,k-X*31+Y*4,z,4.16f,-22,22,ti,.7f,14);
   for(int h:{-1,1}){
     V pivot=k+z*(20.f*h);
     bar(IRON,pivot+X*11,pivot+X*30+Y*10,3.47f,gun,9);
     bar(IRON,pivot-X*30,pivot-X*39+Y*11,3.78f,gun,9);
   }
   drum(IRON,k+X*29+Y*10,z,4.82f,-21.8f,21.8f,gun,.91f,14);
   drum(IRON,k-X*38+Y*10,z,4.43f,-21.3f,21.3f,gun,1.31f,14);
 }
}
