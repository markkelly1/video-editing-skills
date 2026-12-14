#pragma once
#include "tools.hpp"
#include "player.hpp"
namespace studyC {
struct Watch: Film{
 V ink=rgb(0x211934),wool=rgb(0x294673),gold=rgb(0xfeb445),hide=rgb(0xa35640),lamp[2],disc[2],normal[2],hue[2];
 float rise,rollover,tickle;
 Watch(Stage&s):Film(s){
   rise=S(5,57,t);rollover=S(66,108,t);tickle=S(104,117,t);
   for(int i=0;i<2;i++){
      int j=i?1:-1;
      float f=S(i?8:0,i?57:44,t);
      lamp[i]={-446,192,j*184.f};
      disc[i]=V(-198-61*f+6*sn(t*.21f)*tickle,106+51*f+4*sn(t*.157f+i),j*(83+63*(1-f)));
      normal[i]=unit(V(.07f+.93f*f,-.11f+.09f*f,j*(.97f-.93f*f)));
      hue[i]=i?V(1,.063f,.056f):V(.045f,.50f,1);
   }
 }
 // The same oriented disc occludes the floor and clips the hound's smoke.
 float shade(V p,int i){
   V d=p-lamp[i];
   float a=dot(d,normal[i]);
   if(a<=.01f)return 0;
   float f=dot(disc[i]-lamp[i],normal[i])/a;
   float w=len(lamp[i]+d*f-disc[i]);
   return S(108,94,w)*S(1,.91f,f);
 }
 void railway(){
   box({0,-39,-180},{3300,77,2050},rgb(0x413753),FLOOR);
   for(int i=-8;i<=7;i++){
      V p(i*199.f,-12,-486);
      box(p,{173,113,221},wool*.46f,ARCH);
      box(p+Y*67,{176,12,184},gold,METAL);
      pole(p,p+Y*725,15,9,ink,ARCH,10);
      for(int k=0;k<4;k++){
         float a=k*172;
         V v=p+Y*a;
         rod(v,v+V(199,172),5,wool*.7f,ARCH,7);
         rod(v+Y*172,v+X*199,5,wool*.7f,ARCH,7);
         rod(v,v+X*199,6,gold*.46f,ARCH,8);
         for(int j=0;j<4;j++)bead(v+X*j*50+Z*4,5+3*noise(i,j,k),V(280,118,38)*(.32f+.65f*noise(k,i,j)),WINDOW,7);
      }
   }
   for(int i=0;i<33;i++){
     V p(-1720+i*112,0,-854-93*randpm(i,63));
     float h=117+405*noise(i);
     box(p,{101,h*2,142},mix(ink,wool,noise(i,6))*.71f,WALL);
     for(int j=0;j<8;j++)for(int k=0;k<3;k++){
       if(29*j<h-10&&noise(i,j,k)<.61f)
         box(p+V(k*25-25,j*29,73),{13,19,6},V(200,125,71)*(.27f+.56f*noise(i,j,k+22)),WINDOW);
     }
   }
   for(float z:{-240.f,-183.f,216.f,269.f}){
     box({0,-3,z},{2760,8,7},rgb(0x734845),METAL);
     for(int i=-12;i<12;i++)rod({i*63.f,-1,z},{i*63.f,2,z},2.8f,gold,METAL,7);
   }
   for(int i=0;i<2;i++){
     V p=lamp[i],v=unit(V(144,114,0)-p);
     V a=unit(cross(v,Y)),b=cross(a,v);
     rod(p-v*51,p-v*51-Y*226,12,ink,ARCH);
     pole(p-v*118,p,40,58,wool*.44f,ARCH,24);
     for(int j=0;j<5;j++)ring(p-v*j*18,a,b,57-j*1.7f,4,gold,METAL,32,7);
     pole(p,p+v*4,49,49,hue[i]*290+white*121,WINDOW,32);
   }
 }
 void keeper(){
   float bow=.15f+.15f*rise+.12f*rollover+.06f*sn(.27f*t)*tickle;
   V waist={-340,129,0};
   Frame chest=pose(waist,.94f,bow);
   for(int d:{-1,1}){
     V hip=waist+Z*d*25;
     V knee=d>0?V(-288,34,42):V(-218,118,-41);
     V heel=d>0?V(-413,24,51):V(-213,23,-41);
     limb(hip,knee,34,27,wool,CLOTH);
     limb(knee,heel,25,13,wool*.72f,CLOTH);
     bead(knee,27,wool,CLOTH,18);
     Local l(s,pose(heel,0,0,d>0?.85f:0));
     egg({13,-9,2},{39,15,20},ink,STEEL,20,12);
     egg({0,2,1},{19,24,19},ink,STEEL);
     ring({1,13,0},X,Z,19,3,gold,METAL);
   }
   {Local l(s,chest);
      auto coat=[](float u){return basis(u,{{62,50},{54,51,3},{43,41,4},{48,46},{56,47,5},{54,34},{22,22}});};
      profile(-Y*26,Y*128,coat,wool,CLOTH,36,28);
      for(int k=0;k<2;k++)for(int i=0;i<4;i++){
        float y=28+i*19;bead({k?12.f:-12.f,y,coat((y+26)/154).y+3},5,gold,METAL);
      }
      ring({0,18},X,Z*.91f,48,7,ink,STEEL);
      pole(Y*104,Y*137,28,24,hide,FACE);
      ring(Y*121,X,Z,32,11,rgb(0xd03c27),CLOTH);
      for(int d:{-1,1})egg({d*48.f,99,1},{21,12,30},gold,METAL);
   }
   Frame skull=pose(chest(0,170,20),.73f,.19f+.09f*rise+.07f*rollover,.14f*rollover);
   {Local l(s,scaled(skull,.503f));
     Player a{s,{}, {},{140,-110,280}};
     a.light=true;a.age=.9f;a.makeup=0;a.wide=.95f;a.skin=rgb(0xe99259);a.rouge=rgb(0xbd4732);a.frown=.52f*(1-rise);a.smile=.96f*rise;a.arch=rise;a.laugh=.77f*rollover;a.blink=g(t,24,2)+g(t,103,2);
     a.head();
     for(int d:{-1,1}){
       cord({0,-37,79},{23.f*d,-28,78},{45.f*d,-63,62},{58.f*d,-41,45},10,1,ink,HAIR,18,9);
       egg({d*64.f,26,-7},{15,42,63},ink,HAIR);
     }
     pole({0,32,-4},{0,83,-12},82,102,wool,CLOTH,38);
     egg({0,70,-1},{102,42,105},wool,CLOTH,32,15);
     egg({0,42,72},{79,9,62},ink,STEEL,32,10);
     ring({0,46,-6},X,Z,88,6,gold,METAL);
     bead({0,67,101},16,gold,METAL,16);
   }
   for(int i=0;i<2;i++){
      int d=i?1:-1;
      V p=disc[i],n=normal[i],v=unit(cross(n,Y)),u=cross(v,n);
      V shoulder=chest(-d*42,90,0),hand=p-u*56-n*35;
      V elbow=ik(shoulder,hand,V(-.38f,-1,.5f*d),83,86);
      limb(shoulder,elbow,24,18,wool,CLOTH);
      limb(elbow,hand,20,14,wool,CLOTH);
      bead(elbow,18,wool,CLOTH);
      V delta=unit(elbow-hand);
      rod(hand+delta*14,hand+delta*26,18,rgb(0xc93d24),CLOTH);
      rod(hand+delta*24,hand+delta*29,19,gold,METAL);
      egg(hand,{16,21,14},hide,FACE);
      for(int j=0;j<4;j++)egg(hand+V(12,12-j*7,2),{8,4,8},rgb(0xefa872),FACE,10,6);
      rod(hand-u*69,hand+u*78,7,gold,METAL,9);
      rod(hand+u*56,p,7,ink,STEEL,9);
      // The two railway paddles soften the light in complementary colours.
      pole(p-n*5,p+n*5,101,101,hue[i]*184+white*14,CLOTH,44);
      for(float r:{97.f,86.f,34.f})for(int sg:{-1,1})ring(p+n*sg*6,u,v,r,3.5f,gold,METAL,45,6);
      for(int j=0;j<12;j++){
        V a=u*cs(j*tau/12)+v*sn(j*tau/12);
        rod(p+a*35,p+a*87,6,ink,STEEL,6);
      }
   }
 }
 V fur=rgb(0x462a5c),smoke=rgb(0x926b94),bone=rgb(0xffdabc);
 // Guide hair trajectories along each local coat, including the rolled silhouette.
 void pelt(V p,V r,V col,V dir,int nm=540){
   egg(p,r,col,HAIR,32,22);
   for(int i=0;i<nm;i++){
      float d=randpm(i,4),w=sqrt(pos(1-d*d));
      V n=xz(2.39996f*i)*w+Y*d;
      V a=p+n*r,u=unit(dir-n*dot(dir,n));
      float h=9+8*noise(i,7);
      V b=a+u*h+n*(4+6*noise(i,8));
      V axis=unit(cross(u,n))*1.74f;
      V c=col*(.73f+.45f*noise(i));
      quad(a-axis,a+axis,b+axis*.05f,b-axis*.05f,c,HAIR);
      for(int k=1;k<=4;k++){
        auto& v=s.verts[s.verts.size()-k];
        V N=s.F.dir(n);
        v.n=unit(N+v.n*(dot(v.n,N)>.0f?.27f:-.27f));
      }
   }
 }
 void hound(){
   float play=S(34,71,t),tilt=S(0,.97f,rollover);
   float a=-2.94f*tilt;
   V centre(156,132+13*sn(t*.13f)*(1-tilt)-53*tilt-14*sn(pi*tilt)+5*tickle*sn(t*.34f),-14*sn(pi*tilt));
   Frame dog=pose(centre,0,a,-.09f*play*(1-tilt));
   {Local l(s,dog);
      pelt(O,{142,66,64},fur,X,1100);
      pelt({-75,5,0},{76,82,75},smoke,X-Y,850);
      pelt({97,-4,0},{62,62,60},fur,X+Y,580);
      egg({-26,-47,0},{105,34,43},smoke*1.52f,HAIR,32,14);
      for(int d:{-1,1})for(int k:{0,1}){
        V hip((k?84:-80)+d*(k?9.f:-9.f),0,d*43);
        V mid=hip+V(k?-21:14,-58,d*4);
        V paw=V((k?112.f:-105.f)+d*(k?24.f:-24.f),16-centre.y+(k?8.f:-9.f),d*52.f);
        float z=t*.25f+d*2+k;
        V beg=mix(paw,hip+V((k?48.f:-55.f)+17*sn(z),-122+24*cs(z),d*27),S(66,97,t));
        mid=mix(mid,hip+V(k?-16.f:9.f,-53+8*sn(z),d*29),tilt);
        mid.y+=16*sn(pi*tilt);beg.y+=18*sn(pi*tilt);
        limb(hip,mid,25,17,fur,HAIR,.21f);
        limb(mid,beg,18,11,smoke,HAIR,.1f);
        bead(mid,18,fur,HAIR);
        pelt(beg,{27,17,21},bone,-X,125);
        for(int j=-1;j<=1;j++){
           egg(beg+V(-17,-3,11*j),{11,12,8},bone,HAIR,12,7);
           egg(beg+V(-15,-13,11*j),{7,5,6},ink,HAIR,10,6);
        }
        egg(beg+V(5,-13,0),{12,6,13},ink,HAIR,14,8);
      }
      V base(105,29,0);
      auto tail=[&](float u){
         return base+V(147*u,83*sn(u*2.63f)*(1-1.2f*tilt)+16*sn(t*.24f-u*4)*u,89*sn(t*.31f-u*2)*u);
      };
      s.tube(34,22,HAIR,fur,tail,[&](float u){return 13+19*sn(pi*u)-11*p4(u);});
      for(int j=0;j<286;j++){
         float h=noise(j),ang=j*2.399f;V n=V(0,cs(ang),sn(ang));
         V p=tail(h)+n*(13+19*sn(pi*h)-11*p4(h));
         V q=tail(h+.09f)+n*(18+19*sn(pi*h)-10*p4(h));
         quad(p-Y*2,p+Y*2,q+Z*.35f,q-Z*.35f,h>.68f?bone:smoke,HAIR);
      }
   }
   V neck=dog(-110,27);
   V head=mix(V(-1,177+10*sn(t*.13f),-3),V(-1,94,50),tilt)+V(-16*play,8*tickle*sn(t*.34f),0);
   limb(neck,head,56,52,smoke,HAIR,.13f);
   Frame face=pose(head,-.77f+.27f*tilt,-.15f-.53f*tilt,-.16f-1.03f*tilt+.09f*sn(.15f*t));
   {Local l(s,face);
     pelt({0,6,-11},{80,77,72},fur,Y,1170);
     egg({0,19,46},{22,54,23},bone,HAIR,22,14);
     for(int d:{-1,1}){
       float blink=1-.92f*(g(t,72,2)+g(t,121,3));
       V eye(d*33,17,53);
       egg(eye,{17,22*blink,16},ink,EYE,20,14);
       egg(eye+V(-2,0,8),{13,18*blink,11},V(335,219,89),GEM,22,13);
       egg(eye+V(-4,3,14),{9,15*blink,9},ink,EYE,18,10);
       bead(eye+V(0,8,22),4*blink,V(411,412,375),GLINT);
       cord({d*14.f,47,52},{d*23.f,60,41},{d*41.f,56,39},{d*49.f,42,46},5,3,smoke,HAIR);
       float flop=12*sn(.17f*t+d);
       V tip(d*(97+flop*.4f),-70+21*sn(.13f*t)+137*tilt,14+12*sn(.24f*t));
       V ear(d*61,41,-4);
       s.tube(22,21,HAIR,fur,[&](float u){
          return cubic(ear,ear+V(d*44,24,-12),tip+V(d*23,61-91*tilt,-21),tip,u);
       },[](float u){return 17+13*sn(pi*u)-16*powf(u,9);});
     }
     egg({0,-34,56},{47,30,39},ink,EYE);
     float lick=9*sn(.31f*t);
     egg({0,-54+lick,87},{19,31,9},rgb(0xff4560),GEM,24,13,pose({},-.12f,.28f));
     for(int d:{-1,1})pelt({d*20.f,-18,76},{31,23,33},bone,-Y,120);
     egg({0,-2,99},{27,19,18},ink,EYE,25,18);
     for(int d:{-1,1})egg({d*10.f,-1,113},{6,6,4},black,EYE);
     egg({-3,9,112},{13,4,4},rgb(0x8c98b7),GLINT);
   }
 }
 V station(Surface a,int x,int y){
   if(a.mat==WINDOW)return a.c;
   V p=a.p,n=a.n;
   V c=light(a,V(.26f,.32f,.39f),V(.47f,.41f,.54f),V(.17f,.24f,.37f),V(.5f,.51f,.86f),2.1f);
   if(p.z< -370)return c*.57f+V(7,3,14);
   if(a.mat==FLOOR){
      float u=p.x/104,v=p.z/86;
      u+=.5f*(int(floorf(v))&1);
      float wet=fb(u*6,v*37)+.42f*fb(u*18,v*183);
      c=V(87,81,113)*(.82f+.18f*wet-.26f*S(.441f,.49f,max(tile(u),tile(v))));
      for(int i=0;i<2;i++){
        float d=shade(p,i),ang=p.z+(i?1:-1)*(p.x-122)*.31f;
        c+=hue[i]*((147+22*wet)*bell(ang/274)*(1-.95f*d));
        c*=1-.37f*d;
      }
      c*=.47f+.54f*s.visibility(p,2.f);
      c*=1-.5f*bell((p.x+292)/136)*bell(p.z/89);
   }else{
      for(int i=0;i<2;i++){
        V to=unit(lamp[i]-p);
        float rim=p4(1-dot(a.view,n));
        c+=hue[i]*(pos(dot(to,n))*(.44f+.68f*rim)*158);
      }
      if(a.mat==FACE)c+=a.c*.43f;
   }
   return c*contact(x,y);
 }
 void print(){
   s.cam=View(s.W,s.H,{126+206*rollover,295+221*rollover,1230-183*rise},{-84+113*rise,148-22*rollover,0},1.13f);
   s.shadows(980,{422,1099,329},{-164,94,0},1.f);
   railway();keeper();
   expose([&](Surface a,int x,int y){return station(a,x,y);},[](V){return V(33,22,57);});
   soft(1470,1910,.0036f,.91f);
   if(!plain){
     auto base=std::move(s.hits);
     s.tri.clear();s.verts.clear();
     hound();s.raster<false>();
     vector<V> fog(s.w*s.h);vector<float> opacity(s.w*s.h);
     for(int y=0;y<s.H;y++)for(int x=0;x<s.W;x++){
       int i=y*s.W+x,j=(y/2)*s.w+x/2;
       Hit h=s.hits[i];if(h.t<0||h.depth<base[i].depth)continue;
       auto a=s.surface(h);V p=a.p,n=a.n;
       float f=shade(p,0)*shade(p,1)*S(15,52,t-p.x*.051f);
       if(f<.002f)continue;
       float n0=pos(dot(a.view,n)),edge=sq(1-n0),d=fbm(p.x*.021f+t*.026f,p.y*.024f-p.z*.016f-t*.039f);
       float alpha=(.88f+.085f*d-.13f*edge)*f;
       V c=a.c*(.43f+.46f*pos(n.y)+.13f*d);
       if(a.mat==GLINT||a.mat==GEM)c=a.c;
       if(a.mat==EYE)c=a.c*.4f;
       if(a.mat==HAIR){
         for(int k=0;k<2;k++){
           float light=pos(dot(n,unit(V(k?-1:1,.31f,.29f))));
           c+=hue[k]*((.47f*light+sq(light)*.87f+edge*1.41f)*152);
         }
         c+=V(39,19,38)*d+V(94,49,91)*edge;
       }
       fog[j]+=c*(alpha*.25f);opacity[j]+=alpha*.25f;
     }
     auto cloud=s.blur(fog,max(1,int(.01f*s.w)));
     for(int i=0;i<s.w*s.h;i++)s.color[i]=s.color[i]*(1-opacity[i])+fog[i]+cloud[i]*.16f;
   }
   finish(.26f,.022f,.29f,2.8f);
 }
};
inline void run(Stage&s){Watch(s).print();}
}
