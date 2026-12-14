#pragma once
// A thin plane-strain cell, seen through the front retaining glass.
// Constraint impulses are measured before frictional projection. The same state drives the light paths.
namespace grain {
constexpr int Max=230;
constexpr float lip=.63f, half=3.51f, base=-2.143f, incline=.567f, reach=.302f;
float gap(float f){
 return .008f+.258f*s(3,16,f)+1.019f*s(58,69,f)+.045f*spring(f-69,.095f,.64f);
}
float bump(float f){return .093f*spring(f-58,.098f,.94f);}
float squeeze(float f){return 4.29f-.187f*s(12,52,f)-1.52f*s(66,124,f);}
struct Stone{
 V p{},old{},velocity{},axis{};
 float a=0,spin=0,R=.193f,ellipse=0,mass=1,ratio=.75f,weight=0;
 // Support of a slightly eccentric grain with angular roughness.
 float reach(V n)const{
   float x=dot(n,axis),q=2*sq(x)-1;
   return R*(1+ellipse*q+.013f*(2*q*q-1));
 }
};
struct Beam{
 int i,j;
 float pressure;
};
struct Snap{vector<Stone> stones;vector<Beam> loads;};
struct Cell {
 vector<Stone> stones;
 vector<Snap> history;
 int head[32*26]{},list[Max]{};
 float transmitted[Max][Max]{},hour[Max][Max]{};
 struct Pair{int i,j;};
 vector<Pair> neighbors;
 Cell(){
   for(int row=0;row<11;row++){
     float y=lip+.234f+row*.381f;
     for(int col=-8;col<=8;col++){
       int seed=row*37+col*993+6;
       float x=(col+.5f*(row%2))*.409f+.011f*bipolar(seed);
       if(abs(x)>half-.204f||y<lip+.207f+incline*max(0.f,abs(x)-reach))continue;
       float r=.161f+.051f*rnd(seed+703);
       Stone a;
       a.p=v(x,y+.019f*bipolar(seed+41),bipolar(seed-463)*.018f);
       a.R=r;a.a=pi*rnd(seed+42);
       a.mass=sq(.183f/r);a.ellipse=.025f+.091f*rnd(seed+32);a.ratio=.91f+.16f*rnd(seed+483);
       stones.push_back(a);
     }
   }
   neighbors.reserve(Max*7);
   for(int t=0;t<50;t++)step(-1);
 }
 void find(){
   neighbors.clear();fill_n(head,32*26,-1);
   for(int i=0;i<int(stones.size());i++){
     V p=stones[i].p;int x=int((p.x+8)*1.88f),y=int((p.y+4)*1.88f);
     int j=clamp(x,1,30)+32*clamp(y,1,24);
     for(int r:{-32,0,32})for(int q=-1;q<=1;q++){
       for(int k=head[j+r+q];k>=0;k=list[k]){
        V d=p-stones[k].p;d.z=0;
        if(len2(d)<.272f)neighbors.push_back({i,k});
       }
     }
     list[i]=head[j];head[j]=i;
   }
 }
 void step(float f){
   constexpr float dt=.25f;
   float open=gap(f),x0=bump(f),limit=squeeze(f);
   for(auto&a:stones){
     a.velocity.y-=.01216f*dt;
     a.old=a.p;a.p+=a.velocity*dt;
     a.a+=a.spin*dt;a.axis=xy(a.a);
   }
   find();
   for(int iter=0;iter<8;iter++){
    for(auto [i,j]:neighbors){
     Stone &a=stones[i],&b=stones[j];
     V d=a.p-b.p;d.z=0;float l2=len2(d);
     if(l2>sq((a.R+b.R)*1.144f))continue;
     float l=sqrtf(max(l2,1.e-10f));
     V N=d/l,T=v(-N.y,N.x);
     float h=a.reach(N)+b.reach(N)-l;
     if(h<=0)continue;
     float massInv=1.f/(a.mass+b.mass);
     float stress=.91f*h*massInv;
     float slip=dot((a.p-a.old)-(b.p-b.old),T)-(a.spin*a.R+b.spin*b.R)*dt;
     float fr=.32f*clamp(slip*massInv,-stress*.82f,stress*.82f);
     V delta=N*stress-T*fr;
     a.p+=delta*a.mass;b.p+=delta*(-b.mass);
     a.spin+=fr*a.mass*.94f/(dt*a.R);b.spin+=fr*b.mass*.94f/(dt*b.R);
     hour[i][j]+=stress;
    }
    for(auto&a:stones){
     float x=a.p.x-x0,y=a.p.y,h=abs(x),sign=copysignf(1,x);
     auto plane=[&](float dist,V N,float grip){
       float overlap=a.reach(N)-dist;
       if(overlap<0)return;
       V T=v(-N.y,N.x);
       float tang=dot(a.p-a.old,T)-a.spin*a.R*dt;
       float drag=.26f*clamp(tang,-grip*overlap,grip*overlap);
       a.p+=N*overlap-T*drag;
       a.spin+=drag/(a.R*dt);
     };
     if(y>lip-.35f){
       plane(half-h,-X*sign,.62f);
       if(y>lip)plane(limit-y,-Y,.39f);
       // Hopper floor has two tapered lips and a rounded moving gate.
       
       if(h>open){
         float top=lip+incline*max(0.f,h-reach);
         V n=norm(v(h>reach?-incline*sign:0,1));
         plane((y-top)*n.y,n,.49f);
       }else{
         float yy=lip+incline*max(0.f,open-reach);
         V u=v(x-sign*open,y-yy);
         V n=norm(u);
         if(u.y<0&&y>lip-.27f)plane(open-h,-X*sign,.32f);
         else if(u.y>=0)plane(len(u),n,.67f);
       }
     }
     // A flared open collecting jar on a broad tray
     if(y<-.41f&&y>base-.36f){
       float xx=abs(a.p.x),side=copysignf(1,a.p.x);
       float off=xx-1.021f;
       if(y>-.73f){
         V delta=v(side*off,y+.73f);
         plane(len(delta)-.044f,norm(delta),.4f);
       }else {
         float taper=s(-.74f,-1.13f,y);
         float wall=1.021f+.226f*taper;
         float slope=-.83f*pulse(-1.14f,-1.04f,-.82f,-.72f,y);
         if(xx<wall)plane(wall-xx-.046f,norm(v(-side,slope)),.53f);
         else plane(xx-wall-.046f,norm(v(side,-slope)),.53f);
       }
     }
     if(y<-.49f){
       plane(y-(abs(a.p.x)<1.25f?base:base-.12f),Y,.68f);
       plane(5.32f-abs(a.p.x),-X*copysignf(1,a.p.x),.68f);
     }
    }
   }
   for(auto&a:stones){
     V d=(a.p-a.old)/dt;
     a.velocity=d*.991f;
     if(len2(d)>.047f)a.velocity=norm(d)*.217f;
     a.spin*=.958f;
   }
 }
 void one(int n){
   memset(hour,0,sizeof hour);
   for(int i=0;i<4;i++)step(n-.75f+.25f*i);
   Snap picture;picture.stones=stones;
   for(int i=0;i<int(stones.size());i++)for(int j=0;j<i;j++){
     float& weight=transmitted[i][j];
     weight=mix(weight,hour[i][j],.273f);
     if(weight<.0011f||stones[i].p.y<lip-.15f||stones[j].p.y<lip-.15f)continue;
     if(len(stones[i].p-stones[j].p)>(stones[i].R+stones[j].R)*1.168f)continue;
     picture.stones[i].weight+=weight;picture.stones[j].weight+=weight;
     picture.loads.push_back({i,j,weight});
   }
   history.push_back(std::move(picture));
 }
 const Snap& at(int f){
   while(int(history.size())<=f)one(history.size());
   return history[f];
 }
};
}
