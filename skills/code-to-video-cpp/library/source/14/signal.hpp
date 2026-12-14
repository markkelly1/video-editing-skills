#pragma once
#include "stallion.hpp"
namespace cathode{
struct World {
 Canvas& s; Gallop q;
 void thread(V p,V v,float w,V a,V b){
  V k=norm(cross(v-p,s.F))*w;
  s.quad(s.proj(p+k,a),s.proj(p-k,a),s.proj(v-k,b),s.proj(v+k,b));
 }
 void sky(){
  V halo=norm(V(-.042f,.095f,-1));
  s.background([&](float x,float y){
   V ray=norm(s.ray(x*s.W,y*s.H));
   float h=ray.y,r=len(ray-halo);
   float glimmer=noise(2*ray.x+2,9*h+.92f);
   float clouds=fbm(3*ray.x-.27f*q.f/143.f,15*h,4);
   V c=mix(V(78,31,75),V(8,11,35),ease(-.123f,.23f,h));
   c+=V(69,18,24)*pulse(h,-.118f,.078f)*(.52f+.6f*glimmer);
   c+=V(10,16,29)*clouds+V(23,38,63)*sat(1.35f*clouds-.568f);
   c+=V(83,16,41)*(.017f/(.018f+r*r));
   if(r<.182f){
    float slit=.29f+.71f*ease(.026f,.39f,frac((h+.026f*ray.x)*90));
    V arc=V(258,67,43)+V(70,70,27)*sat(h*3.9f);
    c=mix(c,arc,slit*ease(.182f,.179f,r));
    float cut=len(ray-norm(halo+V(.019f,.041f,0)));
    c=mix(mix(V(15,18,42),V(31,29,58),.42f+.5f*clouds),c,ease(.152f,.155f,cut));
   }
   return c;
  });
  for(int j=0;j<9;j++){
   float dist=5.f*powf(1.42f,j);
   float u=-.74f+.061f*j;
   V air=mix(V(6,16,39),V(88,33,66),j/8.f);
   V last{},lastBase{};bool prev=false;
   for(int x=0;x<=640;x++){
    float world=-dist*3.14f-23 +x*(6.28f*dist+46)/640;
    float a=(world+35.41f)/dist;
    float rough=fbm(a*3.2f+j*41,4+j,5);
    float height=-.48f+dist*(u*.183f+(rough-.49f)*.435f);
    V p(world-q.pace,height,-dist);
    V base=p-Y*(6+dist*.62f);
    float rose=pulse(world/dist,.043f,.29f);
    V top=air+V(10,34,46)*sat(rough)+V(63,18,7)*rose*(.18f+.106f*j);
    if(prev){
     s.quad(s.proj(last,top),s.proj(lastBase,air*.21f),s.proj(base,air*.21f),s.proj(p,top));
     thread(last+Z*.026f,p+Z*.026f,dist*.00079f,V(54,107,155)*(.44f+.29f*rough),V(35,83,145));
     for(int m=1;m<=6;m++){
      V bias=Z*.063f-Y*(dist*(m*m*.00137f));
      V tone=top*.91f+V(16,28,48)*(1-m/7.f);
      thread(last+bias,p+bias,dist*.00042f,tone,tone);
     }
    }
    last=p;lastBase=base;prev=true;
   }
  }
 }
 float effect(float f,float x,float sign)const{
  if(sign<0||f<87)return 0;
  static const float landing=[](){
   Gallop g(87.f);return g.pace+g.hoof(true,-1.f).x;
  }();
  float delta=x-landing;
  float u=(f-87)*.478f;
  return ease(87,90,f)*ease(130,105,f)*pulse(fabsf(delta),u,1.53f);
 }
 void bridge(){
  // Separate lines of the track lose lock above the break. Their free ends
  // hang into the gap and light from below reaches the horse only in flight.
  V impacts[4];int index=0;
  for(float side:{-1.f,1.f})for(bool front:{true,false}){
   V p=q.hoof(front,side);impacts[index++]=V(p.x,p.y,.22f*side);
  }
  for(int sign:{-1,1}){
   float k=sign;
   for(int j=0;j<65;j++){
    float z=(j-32)*.031f;
    bool rail=j==0||j==64||j==1||j==63;
    float value=random01(j+1228u*sign);
    float x0=1.89f+.28f*value;
    float xd=x0*k-q.pace;
    V edge(xd,-.015f,z);
    V base=rail?V(128,198,219):mix(V(9,16,38),V(32,62,79),value);
    for(int i=0;i<180;i++){
     float x=.195f*i;
     V a=edge+X*(k*x),b=a+X*(k*.1953f);
     if(fabsf(a.x)>8.5f)continue;
     float heat=max(pulse(x,0,.678f),.84f*effect(q.f,x+x0,k));
     V c=mix(base,V(255,57,29),heat);
     float shine=.31f+1.09f*noise(j*3.f+x,.46f*q.f+i*.38f);
     float glow=pulse(a.x,.11f,1.17f);
     c+=V(13,45,83)*(shine*glow);
     for(V hoof:impacts){
      float d=pulse(.5f*(a.x+b.x),hoof.x,.226f)*pulse(z,hoof.z,.152f);
      c+=V(287,71,28)*d*ease(.128f,.012f,hoof.y);
     }
     V w=Z*(rail?.016f:.0135f);
     s.flat(a-w,a+w,b+w,b-w,c);
     if(rail&&j==64){
      for(int l=1;l<8;l++){
       V v0=-Y*(l*.034f);
       V color=mix(V(22,35,69),V(185,38,49),heat)*(.73f+random01(i*7+l));
       if(l==6)color=V(227,61,56)*(.42f+heat);
       s.flat(a+v0,b+v0,b+v0+Y*.021f,a+v0+Y*.021f,color);
      }
     }
    }
    V p=edge;
    float bend=1.f+.5f*value;
    for(int i=1;i<=22;i++){
     float u=i/22.f;
     V tail=V(-k*u*(.44f+.49f*value)+.11f*u*sinf(u*7.05f-q.f*.24f+j*.32f),-u*u*(2.4f+value),.092f*u*cosf(7.6f*u+j*.39f));
     V b=edge+tail;
     V color=mix(V(252,72,51),V(87,18,91),u);
     color*=.46f+.68f*value;
     thread(p,b,.008f*bend,color,color*.87f);p=b;
    }
   }
   for(int j=0;j<290;j++){
    float x=2.18f+.112f*j;
    V p(k*x-q.pace,-.005f,-.869f);
    V stripe=V(28,71,88)*(.45f+.49f*random01(j));
    if(j%12==0)stripe=V(73,124,141);
    float wake=effect(q.f,x,k);
    stripe+=V(216,91,39)*wake;
    s.flat(p,p+X*.028f,p+X*.028f+Z*1.73f,p+Z*1.73f,stripe);
   }
  }
 }
};
void render(Canvas& s,float t){
 float f=t*143;
 Gallop q(f);
 float turn=.67f-.88f*ease(4,68,f)+.91f*ease(86,143,f);
 V target(-.021f,1.081f+.424f*q.air+.282f*pulse(f,64,7)-.095f*pulse(f,89,3),0);
 V direction=norm(V(turn,.089f-.109f*q.air+.072f*sinf(tau*t),1));
 s.look(target+direction*(5.78f+2.05f*q.air+.71f*pulse(f,65,6)),target,31,.03f*sinf(t*9.6f)-.044f*pulse(f,63,10)+.017f*cosf(f)*pulse(f,88,3));
 World scene{s,q};scene.sky();scene.bridge();
 auto backdrop=s.c;
 vector<V> total(s.w*s.h);
 vector<V> glow(s.w*s.h);
 int exposures=3;
 for(int e=0;e<exposures;e++){
  if(e)s.c=backdrop;
  std::fill(s.d.begin(),s.d.end(),0.f);
  float offset=.039f*(e-(exposures-1)/2);
  float exposure=exposures==1?1.f:(e==1?.60f:.20f);
  Gallop q(f+offset);
  Horse model{s,q};model.draw();
 for(int y=0;y<s.H;y++){
  V persistence(0);
  for(int x=s.W-1;x>=0;x--){
   int i=s.W*y+x;
   V c=s.c[i];
   if(c.x<0&&s.d[i]>0){c=-c;}
   else if(s.d[i]>0&&!s.control){
    V p=s.eye+s.ray(x+.5f,y+.5f)/s.d[i];
    float phase=(p.y+.224f*p.z+(.013f-.74f*q.pitch)*p.x-.964f*q.alt)*26;
    float phi=frac(phase);
    float line=ease(.345f,.078f,fabsf(phi-.48f));
    float grain=.8f+.2f*random01(unsigned(17000+int(floorf(phase))));
    float spec=sat((c.y-118.f)/102.f);
    V side=mix(V(15,49,109),V(38,154,207),spec);
    V energy=mix(side,c,.68f)+V(20,43,46)*spec;
    V dark=V(4,11,36)+c*.097f;
    float traces=ease(.96f,.82f,phi)*ease(.67f,.82f,phi);
    
    V tint=mix(V(52,14,67),V(215,48,91),p.z+.4f);
    c=mix(dark,mix(energy*1.75f,tint,.078f),sat(line*grain));
    c+=tint*(.28f*traces);
    c+=backdrop[i]*(.105f*(1-line));
    if(p.y<.1f)c+=V(114,49,33)*(.8f-line*.33f);
    float struck=max(pulse(q.f,65,6),pulse(q.f,91,6));
    float level=random01(112+int(floorf(phase)));
    persistence=mix(V(23,74,113),V(188,43,76),level)*line*(.24f+.7f*struck)*level;
   }else if(!s.control&&persistence.z>.08f){
    c+=persistence;
    persistence*=.994f-.024f/s.ss;
   }
   int j=(y/s.ss)*s.w+x/s.ss;
   total[j]+=c*exposure;
   glow[j]+=c*exposure*ease(85,220,max({c.x,c.y,c.z}));
  }
 }
 }
 for(int j=0;j<s.w*s.h;j++){total[j]*=1.f/(s.ss*s.ss);glow[j]*=1.f/(s.ss*s.ss);}
 auto spread=boxBlur(glow,s.w,s.h,max(1,s.w/298),2);
 auto halo=boxBlur(spread,s.w,s.h,max(3,s.w/64),2);
 for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
  int i=s.w*y+x;
  V c=total[i]+spread[i]*.266f+halo[i]*.231f;
  total[i]=c;
 }
 s.write(total,2.23f,.183f);
}
}
