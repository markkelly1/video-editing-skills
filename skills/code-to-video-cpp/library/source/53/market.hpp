#pragma once
namespace market {
using namespace cast;
const V blue=rgb(0x156685),jet=rgb(0x14354d),turquoise=rgb(0x39b9af),saffron=rgb(0xf9b52d),wood=rgb(0x91552f),melon=rgb(0xe26346),olive=rgb(0x51793a),straw=rgb(0xe9bc6b);
constexpr float A=-3.05f,B=.186f,C=-2.13f,D=.517f;
constexpr V catchpoint(1.03f,1.202f,.143f);
struct Canvas{
   float t,lift,slack,release,roll,press;
   Canvas(float f):t(f){
      lift=S(14,46,f);
      slack=window(36,76,94,133,f);
      release=S(68,107,f);roll=window(19,66,103,138,f);
      press=window(18,49,58,96,f);
   }
   float height(float x,float z)const{
      float pocket=g(x,-1.304f+.738f*roll,1.023f)*g(z,-.672f+.562f*roll,.786f);
      float poke=g(x,-1.289f,.412f)*g(z,-.242f,.397f);
      float edge=g(x,B,.554f)*g(z,.084f,.506f);
      float wrinkles=sn(x*14.7f+z*1.9f)*.014f*cs(3.16f*z)+.011f*cs(z*16+2*x)*sn(x*3.4f);
      return 2.627f-.349f*pocket*(1-.672f*release)-.379f*slack*edge+.363f*press*poke+wrinkles-.068f*slack*(x-A)/(B-A);
   }
};
struct Record {
   float level=0,volume=0,rate=0,z=0,exit=0,spread=0,flux=0;
};
struct History{
  Record frames[144];
  History(bool bypass){
     constexpr int nx=58,nz=46;
     constexpr float dx=(B-A)/nx,dz=(D-C)/nz,area=dx*dz;
     float volume=.166f;
     for(int t=0;t<=143;t++){
        Canvas cloth(bypass?0:t);Record &r=frames[t];
        float h[nx*nz],minH=10;
        for(int j=0;j<nz;j++)for(int i=0;i<nx;i++){
           float y=cloth.height(A+(i+.5f)*dx,C+(j+.5f)*dz);
           h[j*nx+i]=y;minH=min(minH,y);
        }
        float lo=minH,hi=2.92f;
        for(int i=0;i<16;i++){
            float level=(hi+lo)*.5f,q=0;
            for(float y:h)q+=pos(level-y);
            if(q*area<volume)lo=level;else hi=level;
        }
        r.level=(hi+lo)*.5f;r.volume=volume;
        float q=0,mean=0,std=0,throat=0;
        // Integrate the wet lip and debit exactly this frame's outflow from the next basin.
        for(int j=0;j<nz;j++){
            float z=C+(j+.5f)*dz,y=cloth.height(B,z),head=pos(r.level-y);
            float rate=1.77f*sqrt(head)*head*dz;
            mean+=z*rate;std+=z*z*rate;q+=rate;throat+=y*rate;
        }
        r.flux=min(q,volume*24);
        if(q>1e-6f){r.z=mean/q;r.spread=sqrt(pos(std/q-r.z*r.z));r.exit=throat/q;}
        else {r.z=.13f;r.spread=.01f;r.exit=cloth.height(B,.13f);}
        r.rate=S(0,.072f,r.flux);volume=max(0.f,volume-r.flux/24);
     }
  }
  Record get(float t)const{
     int i=clamp((int)t,0,142);float u=sat(t-i);auto a=frames[i],b=frames[i+1];
     return {mix(a.level,b.level,u),mix(a.volume,b.volume,u),mix(a.rate,b.rate,u),mix(a.z,b.z,u),mix(a.exit,b.exit,u),mix(a.spread,b.spread,u),mix(a.flux,b.flux,u)};
  }
};
struct Spill{
   float t,impact,arrive,dent,wet;
   Canvas cloth;
   const History &past;
   Record now;
   static const History& history(bool test){
      static History normal(false),control(true);
      return test?control:normal;
   }
   Spill(Stage&s):t(s.t),cloth(s.control?0:t),past(history(s.control)),now(past.get(t)){
      impact=past.get(t-10.4f).rate;arrive=past.get(t-13).rate;
      wet=1-past.get(t-11).volume/.166f;
      dent=impact*.066f+wet*.022f;
   }
   void canopy(Stage&s){
      for(int i=0;i<14;i++){
         V c=i%2?ivory:blue;
         auto top=[&](float u,float v){
             float x=mix(A,B,(u+i)/14),z=mix(C,D,v);
             return V(x,cloth.height(x,z),z);
         };
         s.grid(12,82,CLOTH,c,1,1,top);
         s.tube(36,5,CLOTH,i%2?turquoise:ivory,[&](float v){return top(0,v);},.004f);
         auto hem=[&](float u,float v){return top(u,1)+V(.017f*v*cs(t*.161f+i),-v*(.136f+.074f*sn(pi*u)),.057f*v+.016f*sn(6*u)*v);};
         s.grid(12,6,CLOTH,c,1,1,hem);
         s.tube(15,5,CLOTH,saffron,[&](float u){return hem(u,1);},.006f);
         V tassel=hem(.51f,1);
         s.bead(tassel,.019f,saffron,CLOTH,7);
         for(int j=0;j<4;j++)s.stick(tassel,tassel-Y*.057f+wave(j*pi*.5f)*.013f,.005f,saffron,CLOTH,5);
      }
      for(float x:{A+.06f,B-.066f})for(float z:{C+.086f,D-.097f}){
         V a(x,0,z);float y=cloth.height(x,z);
         rod(s,a,a+Y*(y+.015f),.034f,.03f,wood,WOOD,10);
         s.bead(a+Y*(y+.048f),.056f,brass,METAL,12);
      }
   }
   void water(Stage&s){
      if(now.volume>.00003f){
        s.grid(97,72,WATER,[&](float u,float v){
          float x=mix(A,B,u),z=mix(C,D,v);
          float d=sqrt(sq(x+1.289f)+sq(z+.242f));
          float shift=sin(22*d-.46f*t)*.013f*cloth.press;
          float ripple=.003f*sn(x*15.3f+z*6+t*.24f)+.003f*cs(z*16-x*3.21f+t*.18f);
          float y=now.level+(shift+ripple)*S(.0001f,.042f,now.volume);
          y-=.16f*S(B-.106f,B,x)*S(.026f,.38f,abs(z-now.z))*cloth.slack;
          return Point({x,y,z},turquoise,u,v);
        });
      }
      for(int j=0;j<3;j++){
         float delay=past.get(t-5).rate;
         if(now.rate+delay+impact<.003f)continue;
         // Backtrack each point to its own ejection time and velocity.
         s.grid(21,36,GLASS,[&](float u,float v){
            float age=.478f*v;
            auto r=past.get(t-age*24);
            float local=(u-.5f)*2;
            float width=(.066f+1.78f*r.spread)*sqrt(r.rate)*(1-.29f*v);
            float a=t*.53f-9.5f*v+4*j,q=7*u+a;
            float x=B+(.09f+.036f*sn(17*u+a))*v+age*(1.71f+.047f*j+.079f*cs(a+3*u));
            float y=r.level-.026f*j-.267f*age-4.905f*sq(age);
            float z=r.z+width*local+.039f*v*cs(q)+.08f*age;
            y+=.029f*sn(8*u+v*11+t*.43f)*sn(pi*v);
            if(r.rate<.001f)z=r.z;
            V p(x,y,z);
            return Point(p,blue*(.95f+.053f*sn(q)),u,r.rate);
         });
      }
      if(wet>.004f){
         // The small crown cannot contain the whole surge. A thin slick expands under the stands.
         s.grid(67,9,WATER,[&](float u,float v){
            float a=tau*u,r=.624f*v*S(.081f,.894f,wet);
            V q=V(1.172f,.673f,.239f)+wave(a)*(r*(1+.096f*sn(6*a)+.19f*sn(3*a)));
            q.y+=.003f*sn(v*14-.21f*t)*arrive;
            return Point(q,blue,u,v);
         },true);
         s.grid(41,9,WATER,[&](float u,float v){
            float a=u*tau,r=.135f*v;
            V p=catchpoint+wave(a)*r-Y*(.149f*(1-S(.016f,.23f,wet)));
            p.y+=impact*(.031f*sn(23*v-.88f*t)+.017f*sn(9*a+.46f*t));
            return Point(p,blue,u,v);
         },true);
      }
      if(impact>.004f){
        // A turned-up crown peels away where the falling sheet strikes the brim.
        s.grid(92,9,WATER,[&](float u,float v){
           float a=u*tau;
           V p=catchpoint+wave(a)*((.079f+.242f*v)*impact);
           p.y+=impact*(.127f*sn(pi*v)+.113f*sn(11*a+t*.38f)*v-.047f*v+.036f*cs(17*a));
           return Point(p,blue,u,v);
        },true);
      }
      for(int i=0;i<163;i++){
         float a=noise(i)*tau,phase=frac(t*.048f+noise(i,6)),age=.743f*phase;
         auto r=past.get(t-10.6f-age*24);
         if(r.rate<.015f)continue;
         V velocity=wave(a)*(1.07f*noise(i,5)+.81f)+V(.53f,.11f+3.073f*noise(i,3),.27f);
         V p=catchpoint+velocity*age-Y*(4.905f*sq(age));
         if(p.y<.81f&&p.x>.57f&&p.z<.989f)continue;
         float rad=(.004f+.016f*noise(i,12))*r.rate*sn(phase*pi);
         s.egg(p,{rad,rad*1.84f,rad},ivory,WATER,7,4,segment(p,p+velocity-Y*(9.81f*age)));
      }
   }
   void hats(Stage&s){
      for(int i=0;i<9;i++){
         int col=i%3,row=i/3;
         V p(.971f+.81f*col,1.029f-.069f*row,-.691f+.774f*row);
         if(i==3)p=catchpoint;
         float wetness=i==3?1:i==6?.49f:i==4?.33f:0;
         float press=dent*wetness;
         float angle=.061f*sn(t*.39f+i)*impact*wetness;
         bool upright=i==2||i==5||i==7||i==1;
         if(upright)p.y=max(.785f,p.y-.205f);
         Local base(s,pose(p,i*.639f,angle+(upright?pi:0),-angle+wet*wetness*.11f));
         V felt=i%3==0?straw:i%3==1?melon:ivory;
         V band=i%2?velour():blue;
         shape(s,felt,CLOTH,{{-.229f,.0005f,.0005f},{-.217f,.102f,.124f},{-.181f,.138f,.157f},{-.076f,.144f,.169f},{0,.149f,.178f}},32,.023f);
         for(int j=0;j<3;j++)s.ring({0,-.032f-.016f*j,0},X*.151f,Z*.173f,.009f,band,CLOTH,28,6);
         auto brim=[&](float u,float v){
           float a=tau*u;
           V q=V(sn(a)*(.142f+.218f*v),.048f*v*v+.018f*sn(3*a+i)*v,cs(a)*(.169f+.192f*v));
           q.y+=.022f*cs(a*2+i)*v-press*(.84f+.94f*sn(2*a+t*.25f))*v;
           return q;
         };
         s.grid(48,9,CLOTH,felt,1,1,brim,true);
         for(float q:{.261f,.931f,.991f})s.tube(43,5,CLOTH,band,[&](float u){return brim(u,q)+Y*.004f;},.006f);
         for(int j=0;j<8;j++){
            float a=tau*j/8;
            s.egg(brim(.113f,.642f)+X*(.031f*cs(a))+Z*(.034f*sn(a))+Y*.019f,{.019f,.017f,.031f},i%2?turquoise:saffron,SILK,7,4,pose({},-a));
         }
      }
   }
   static V velour(){return rgb(0xb53640);}
};

void people(Stage&s,Spill& spill){
   float t=spill.t;
   {
       Look m;m.skin=rgb(0xb36037);m.shirt=rgb(0xf1a03a);m.trousers=jet;m.bib=true;m.beard=true;
       float shove=window(3,28,67,101,t),turn=S(49,77,t),slump=S(95,128,t);
       V root(-1.521f+.143f*shove,.923f-.12f*g(t,13,7)-.056f*slump,1.106f);
       Frame f=pose(root,2.31f-.37f*turn,-.041f-.061f*shove+.032f*slump,.053f*sn(.12f*t));
       body(s,f,m);
       head(s,f.child(pose({0,.71f,.021f},-.454f*turn,-.447f+.691f*slump)),m);
       V p(-1.289f,spill.cloth.height(-1.289f,-.242f)-.049f-.43f*(1-shove),-.242f+.436f*(1-shove));
       for(float dx:{-.191f,.191f})p.y=min(p.y,spill.cloth.height(p.x+dx,p.z)-.097f);
       p.y-=.022f;
       V base=p+unit(V(.109f,-1.29f,1.16f))*1.955f;
       s.stick(base,p,.023f,wood,WOOD);
       s.box(p,{.377f,.061f,.126f},melon,PAINT);
       for(int i=-13;i<=13;i++){
          V a=p+V(i*.014f,.024f,0);
          s.stick(a,a+V(.003f*randpm(5,i),.034f,.022f),.007f,straw,CLOTH,5);
       }
       for(float d:{-1.f,1.f}){
          V foot(-1.506f+.232f*d,.089f,1.14f+.096f*d);
          leg(s,m,root+V(.085f*d,0,0),foot,V(.69f+.21f*d,-.23f,-.61f));
          shoe(s,pose(foot,1.93f+.24f*d),m.boots);
          float handle=(1.492f-(base.y))/(p.y-base.y);
          V grip=mix(base,p,handle+.103f*d);
          float sorry=d<0?S(88,122,t):0;
          V sh=f(.181f*d,.476f,0);
          V grab=grip+V(-.045f,-.017f,.062f);
          V wrist=arm(s,m,sh,mix(grab,sh+V(.454f,.11f,.252f),sorry),V(.37f,-.84f,.14f*d));
          palm(s,wrist,mix(grip-wrist,V(.54f,.29f,.11f),sorry),Y,d,m,.97f-.82f*sorry);
          V middle=mix(grip,wrist+V(.049f,.021f,.012f),sorry);
          s.egg(middle,{.048f-.016f*sorry,.055f-.017f*sorry,.044f-.017f*sorry},m.skin,FACE,14,8,segment(base,p));
       }
   }
   {
       float wet=spill.wet,leap=spill.impact;
       Look m;m.female=1;m.bun=true;m.trousers=melon;m.shirt=rgb(0xb84748);m.hair=rgb(0x35212b);
       m.skin=rgb(0xc87d4f);m.loose=.29f;m.mouth=.31f*wet+leap*.68f;m.raise=leap;m.blink=g(t,76,2)*leap;
       V root(1.633f+.206f*wet,.96f-.066f*leap,-1.179f-.051f*leap);
       Frame f=pose(root,-.38f-.22f*wet,.13f-.37f*leap,.08f*leap);
       body(s,f,m);
       Frame skull=f.child(pose({0,.698f,.021f},-.288f+.21f*S(101,131,t),.092f+.21f*wet-.12f*leap));
       head(s,skull,m);
       {
          Local hat(s,skull);
          s.egg({0,.114f,-.026f},{.147f,.096f,.156f},melon,CLOTH,18,9);
          for(int i=0;i<4;i++)s.ring({0,.068f+.021f*i,-.029f},X*.141f,Z*.142f,.016f,i==1?saffron:melon,CLOTH,26,6);
          s.bead({-.102f,.096f,.103f},.044f,ivory,SILK,12);
       }
       for(float d:{-1.f,1.f}){
          V foot(1.684f+.175f*d,.089f,-1.134f);
          leg(s,m,root+X*(.098f*d),foot,V(d*.41f,0,1));shoe(s,pose(foot,-.27f),m.boots);
          V sh=f(.185f*d,.458f,0);
          float wipe=d>0?wet*window(100,118,126,143,t):0;
          V target=mix(sh+V(d*.194f-.154f,-.301f+.592f*leap,.383f-.29f*leap),skull(.165f,-.102f,.118f),wipe);
          V wrist=arm(s,m,sh,target,V(.43f*d,-1,0));
          palm(s,wrist,V(-.237f*d,.13f+.7f*leap+.53f*wipe,.41f-.38f*wipe),Z,d,m,.18f,.693f);
       }
   }
}
void produce(Stage&s){
    for(int k=0;k<2;k++){
       V center(k?1.788f:-1.463f,k?.61f:.736f,k?.06f:-.661f);
       s.box(center,{2.537f,.112f,2.41f},wood,WOOD);
       for(float d:{-1.f,1.f})for(float e:{-1.f,1.f}){
           V p=center+V(d*1.116f,0,e*.949f);
           s.box(p-Y*(center.y*.5f),{.109f,center.y,.128f},wood*.89f,WOOD);
           s.box(p-Y*.177f-X*(d*1.11f),{2.37f,.28f,.071f},e<0?blue:turquoise,PAINT);
       }
    }
    for(int i=0;i<9;i++){
       V p(.971f+.81f*(i%3),1.029f-.069f*(i/3),-.691f+.774f*(i/3));
       if(i==3)p=catchpoint;
       rod(s,{p.x,.657f,p.z},p-Y*.212f,.159f,.111f,wood,WOOD,17);
       s.ring(p-Y*.223f,X*.128f,Z*.129f,.014f,brass,METAL,24);
    }
    for(int i=0;i<8;i++){
        V p(-2.39f+.619f*(i%4),.802f,-.188f-.721f*(i/4));
        s.box(p,{.586f,.08f,.675f},wood,WOOD);
        for(float d:{-1.f,1.f}){
           s.box(p+V(.286f*d,.089f,0),{.031f,.167f,.678f},wood*1.28f,WOOD);
           s.box(p+V(0,.089f,.332f*d),{.552f,.167f,.039f},wood*1.31f,WOOD);
        }
        for(int j=0;j<22;j++){
            V q=p+V((j%4-1.53f)*.131f,.134f+.111f*(j/16),(j/4%4-1.41f)*.139f);
            if(j>=16)q+=V(.027f,.01f,.113f);
            V fruit=i%3==0?melon:i%3==1?saffron:rgb(0xff812a);
            s.bead(q,.072f,fruit*(.889f+.222f*noise(j,i)),PAINT,9);
            if(j%2==0)s.egg(q+V(.021f,.067f,0),{.046f,.009f,.019f},olive*.84f,CLOTH,8,4,pose({},j,.5f,.138f));
        }
    }
}
void square(Stage&s){
   for(int i=-7;i<=7;i++){
      V p(2.591f*i,0,-5.106f-.33f*noise(i));
      V paint=i%3==0?melon:i%3==1?rgb(0xd3bd8a):rgb(0x9eaf91);
      s.box(p+V(0,3.5f,-.677f),{2.543f,7,1.355f},paint,BRICK);
      for(int j=0;j<2;j++){
          V q=p+Y*(1.21f+2.96f*j);
          s.box(q,{1.193f,2.087f,.186f},jet,MATTE);
          s.box(q+Z*.107f,{.044f,2.097f,.114f},ivory,WOOD);
          for(float d:{-1.f,1.f}){
             s.box(q+V(d*.887f,0,.078f),{.518f,2.116f,.109f},turquoise*.76f,WOOD);
             for(int n=-7;n<=7;n++)s.box(q+V(d*.89f,.126f*n,.141f),{.491f,.074f,.059f},turquoise*.96f,WOOD,pose({},.04f,.18f));
          }
          s.box(q-Y*1.07f,{2.253f,.147f,.492f},ivory,BRICK);
          for(int n=0;n<5;n++)s.box(q+Y*(.371f*n-.58f)+Z*.134f,{1.21f,.047f,.044f},ivory,WOOD);
      }
      for(int j=0;j<7;j++){
          V q=p+V((j-3)*.352f,2.28f,.741f);
          s.box(q,{.352f,.041f,1.744f},j%2?ivory:melon,CLOTH,pose({},0,.226f));
          s.egg(q+V(0,-.268f,.851f),{.181f,.135f,.025f},j%2?ivory:melon,CLOTH,11,6);
      }
    }
    s.grid(12,16,ROAD,straw,1,1,[&](float u,float v){return V(u*24-12,0,v*13-8);});
    for(int j=-8;j<8;j++){
       float x=j*1.09f;V p(x,0,-3.19f-.251f*sn(j));
       V tint=j%3==0?melon:olive;
       rod(s,p,p+Y*.788f,.221f,.357f,wood,WOOD,14);
       for(int q=0;q<9;q++){
           V r=p+wave(tau*q/9)*.187f+Y*.758f;
           s.egg(r,{.092f,.223f,.103f},tint*(.69f+.45f*noise(q,j)),CLOTH,8,4,pose({},q,randpm(q,j)*.74f));
       }
    }
}
V sky(V p,V ray){
   float h=ray.y+.18f*sn(ray.x*6)+.044f*cs(ray.z*27);
   V c=mix(V(179,221,229),V(33,144,207),S(.04f,.69f,h));
   if(h<.49f+.14f*sn(17*ray.x)){
       float x=(ray.x*3.4f+.06f*p.x)/(abs(ray.z)+.76f);
       float window= S(.21f,.13f,abs(frac(x*8)-.5f))*S(.21f,.16f,abs(frac(h*5)-.5f));
       c=mix(mix(straw,melon,.45f+.37f*sn(x*9)),jet,window);
   }
   float cloud=S(.03f,.202f,fbm(3.87f*ray.x,7.67f*ray.z));
   return mix(c,V(304,341,364),.84f*cloud)+V(267,197,107)*pow16(pos(dot(ray,unit(V(-.26f,.716f,-.619f)))));
}
void shot(Stage&s){
   Spill spill(s);float t=s.t;
   float follow=S(18,103,t);
   V eye=mix(V(-.132f,5.364f,6.29f),V(2.419f,3.727f,5.611f),follow);
   s.cam=View(s.W,s.H,eye,mix(V(-.55f,1.526f,-.117f),V(.39f,1.417f,.073f),follow),1.018f+.092f*follow);
   s.shadows(1292,{-4,8.39f,2.44f},{0,1.56f,-.53f},.85f);
   Lights l;l.key=unit(V(-4,8,3));l.direct={1,.87f,.653f};l.fill={.379f,.421f,.509f};l.rim={.28f,.442f,.564f};
   square(s);produce(s);spill.canopy(s);spill.hats(s);people(s,spill);
   s.def=V(208,215,193);
   s.develop([&](Surface a,int,int){
       V p=a.p;
       float vis=s.visibility(p+a.n*.007f,.009f);
       if(a.mat==WOOD)a.c*=.83f+.21f*value((p.x+p.z)*4,p.y*63);
       if(a.mat==CLOTH){
           float weave=.052f*sn(a.u*196)*cs(a.v*169);
           a.c*=.963f+weave+.046f*value(a.u*127,a.v*38);
       }
       V c=l.shade(a,vis);
       if(a.mat==ROAD){
          float u=p.x*2+.5f*(int(floor(p.z*3))&1),v=p.z*3;
          V stone=V(117,94,87)+V(54,47,41)*value(u,v);
          float grout=S(.025f,.066f,min(frac(u),frac(v)));
          float puddle=S(-.22f,.073f,fbm(p.x,p.z));
          V ray=reflect(-a.view,unit(Y+V(.016f*sn(u*14),0,.027f*cs(9*v))));
          c=stone*((.61f+.39f*grout)*(.58f+.5f*vis));
          c=mix(c,sky(p,ray)*.76f,.26f*puddle);
       }
       if(a.mat==FACE||a.mat==CLOTH)c+=a.c*(.17f*(1-vis));
       if(a.mat==PAINT&&p.x<0)c+=a.c*(.218f*(1-vis));
       return mix(c,V(147,170,168),.45f*S(-2,-5.22f,p.z));
   });
   contact(s,.32f,.011f);
   auto background=s.blur(s.color,s.w/319);
   for(int i=0;i<s.w*s.h;i++)s.color[i]=mix(s.color[i],background[i],.83f*S(8.9f,12.1f,1/max(.001f,s.z[i])));
   Stage liquid(s.w,s.h,2,s.t,'w');liquid.cam=s.cam;liquid.def={};
   spill.water(liquid);
   liquid.develop([&](Surface a,int x,int y){
        int i=(y/2)*s.w+x/2;
        float z=liquid.hits[y*s.W+x].depth;
        if(z<s.z[i])return V{};
        if(a.c.x<65&&a.c.y>170&&a.p.y<spill.cloth.height(a.p.x,a.p.z))return V{};
        V p=a.p;
        V n=a.n;
        V refracted=sample(s.color,s.w,s.h,x*.5f+10*n.x,y*.5f+13*n.z);
        V ray=reflect(-a.view,n);
        V skyColor=sky(p,ray);
        float rim=1-pos(dot(n,a.view));
        float froth=pow4(rim)+.511f*pow8(pos(dot(ray,unit(V(.364f,.89f,-.31f)))));
        V c=mix(refracted*V(.59f,.821f,.864f)+V(2,34,51),skyColor,.344f+.26f*sq(rim));
        if(p.x>B-.067f)c=mix(c,V(122,196,213),.412f);
        if(a.mat==GLASS)c=mix(s.color[i],c,S(.009f,.13f,a.v));
        if(p.y<.739f)c=mix(s.color[i]*.71f,c,.39f);
        c+=V(134,181,218)*froth;
        return c-s.color[i];
   });
   for(int i=0;i<s.w*s.h;i++)s.color[i]+=liquid.color[i];
   print(s,.143f,.272f,3.15f,.057f);
}
}

