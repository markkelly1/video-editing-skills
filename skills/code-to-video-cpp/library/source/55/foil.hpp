#pragma once
namespace foil {
using namespace cast;
const V chalk=rgb(0xf0eedc),pearl=rgb(0xeaefeb),navy=rgb(0x111f2c),redTeam=rgb(0xd32728),
   blueTeam=rgb(0x2543ac),maskSteel=rgb(0x53676b),pine=rgb(0x145446),ash=rgb(0xa5673e),ebony=rgb(0x422621),gilt=rgb(0xb88445);
const V nearSun(358,322,196),distant(153,163,151);
struct Match{
   float t,first,second,answer,close,drive,rest;
   Match(float tm):t(tm){
      first=window(19,33,37,53,t);
      second=window(68,85,98,115,t);
      answer=window(95,109,118,134,t);
      close=window(33,66,88,118,t);
      drive=window(21,34,38,54,t)+window(71,89,97,116,t);
      rest=S(114,138,t);
   }
   View camera(int w,int h)const{
      float initial=S(-11,23,t),swing=S(93,126,t);
      float x=-.116f+.247f*first-.166f*close+.268f*second-.121f*answer+.143f*rest;
      V target(x,1.181f+.058f*initial+.258f*close-.152f*drive+.009f*answer-.064f*rest,0.f);
      V eye(.604f-.924f*initial-.367f*close+.918f*swing,.711f+.113f*initial+.236f*close-.102f*answer,6.286f-.879f*close-.421f*answer);
      return View(w,h,eye,target,1.293f+.032f*initial+.222f*close-.15f*answer);
   }
};
struct Guard{
   Match match;
   float d,t,lean,thrust,a;
   V trim,front,rear,shoulder,wrist,elbow,grip,sword;
   Frame body,helmet;
   Guard(Match m,float side):match(m),d(side),t(m.t){
      bool l=d>0;
      trim=l?redTeam:blueTeam;
      thrust=l?m.drive:m.answer;
      // Each step lands before its mate departs. Support feet remain attached
      // to their original floor coordinate throughout the weight transfer.
      float rearX=l?
          -1.977f+.246f*S(10,21,t)+.232f*S(53,63,t)-.197f*S(105,118,t):
           1.824f+.078f*S(10,20,t)+.179f*S(39,49,t)-.144f*S(119,127,t);
      float toeX=l?
         -1.188f+.246f*S(1,10,t)+.514f*m.first+.231f*S(60,70,t)+.528f*m.second-.214f*S(117,128,t):
          1.039f+.078f*S(1,9,t)+.179f*S(49,59,t)-.575f*m.answer-.144f*S(128,139,t);
      auto lift=[&](float a,float b){return .081f*sn(pi*lin(a,b,t));};
      float fh=l?lift(1,10)+lift(19,33)+lift(37,53)+lift(60,70)+lift(68,85)+lift(98,115)+lift(117,128):
            lift(1,9)+lift(49,59)+lift(95,109)+lift(118,134)+lift(128,139);
      float bh=l?lift(10,21)+lift(53,63)+lift(105,118):lift(10,20)+lift(39,49)+lift(119,127);
      front={toeX,.089f+fh,.022f*d}; rear={rearX,.089f+bh,.189f*d};
      float gap=abs(toeX-rearX),base=(toeX+rearX)*.5f;
      float height=min(.835f+.031f*sn(t*.26f+d),.087f+sqrt(max(.13f,sq(.886f)-sq(.5f*gap-.075f))));
      height-=.018f+.011f*sq(sn(t*.12f));
      float back=l?m.answer:m.drive;
      lean=.137f+.368f*thrust-.135f*back+.032f*sn(.31f*t+d);
      V up=unit(V(d*sn(lean),cs(lean),-.066f*d));
      V along=unit(cross(up,V(.378f*d,0,d)));
      body={{base,height,.093f*d},along,up,cross(along,up)};
      helmet=pose(body(0,.693f,.015f),d*pi*.5f-.157f,.112f*thrust-.077f*back+.038f*sn(.245f*t));
      shoulder=body(.188f,.462f,.003f);
      float extend=.356f+.212f*thrust+.042f*sn(.234f*t+d)*(1-thrust);
      float parry=window(17,30,37,45,t)+window(76,89,96,105,t);
      float h=mix(-.114f+.061f*sn(.332f*t+d),.102f,thrust);
      if(!l)h=mix(h,-.058f,parry)-.031f*g(t,98,3.8f);
      if(l)h+=.057f*g(t,99,3.96f);
      float touch=max(parry,S(121,137,t));
      float z=(.094f*sn(t*.298f+d)+.061f*d)*(1-touch);
      wrist=limit(shoulder,{shoulder.x+extend*d,shoulder.y+h,z},.59f);
      elbow=solve(shoulder,wrist,.313f,.286f,V(-d*.351f,-1,d*.62f));
      grip=wrist+unit(wrist-elbow)*.069f;
      // At a beat both edges must meet while the grip stays in the glove.
      float plane=.0094f*d+.123f*g(t,99,3.2f)+.091f*g(t,39,2.9f);
      float fixed=mix(grip.z,plane,touch);
      for(int j=0;j<5;j++){
         wrist.z+=.821f*(fixed-grip.z);
         wrist=limit(shoulder,wrist,.597f);
         elbow=solve(shoulder,wrist,.313f,.286f,V(-d*.351f,-1,d*.62f));
         grip=wrist+unit(wrist-elbow)*.069f;
      }
      float recover=S(107,123,t);
      // The blade stays rigid. Direction changes at the hand fast enough for
      // the top of the readout to see its return before the bell is read.
      float peak=l?1.315f:1.229f;
      if(l){
         float circle=.033f+.405f*cs((t-63.1f)*.694f);
         float guard=.193f+.326f*cs((t-6.1f)*.689f);
         a=mix(guard,circle,S(33,55,t));
         a=mix(a,.143f+.331f*cs(.568f*t),recover);
      }else{
         a=.619f+.129f*sn(.426f*t);
         a=mix(a,.076f+.367f*cs((t-107)*.707f),window(98,105,125,137,t));
      }
      auto ramp=[&](float start,float end){
         float v=lin(start,end,t);
         return v-.466f*sn(tau*v)/tau;
      };
      float drop=ramp(12,30)*S(46,37,t)+ramp(70,89)*S(106,96,t);
      a=mix(a,.404f,window(68,72,76,81,t));
      float finish=ramp(122,139);
      a=mix(a,.383f,window(120,125,129,135,t));
      if(drop>0||finish>0){
         float lobe=drop+finish;
         float value=mix(1.146f,peak,drop);
         float linear=acosf(mix(cs(.393f),cs(value),lobe));
         a=mix(a,linear,S(.0f,.29f,lobe));
      }
      a+=l?-.181f*(g(t,39,2.4f)+g(t,98,2.33f)):-.216f*(g(t,37.5f,2.69f)+g(t,96,2.47f));
      float cant=(.127f*sn(.254f*t+d))*(1-touch);
      sword=unit(V(d*sn(a),cs(a),cant));
   }
};
void mask(Stage&s,Guard f){
   Local l(s,f.helmet);
   // Padded bib rolls under the jaw. The face bows around the temples then
   // tucks sharply in to the chin. Wire pitch belongs to the face lattice.
   shape(s,pearl,CLOTH,{{-.274f,.114f,.091f,.039f},{-.246f,.181f,.137f,.026f},
      {-.17f,.161f,.148f,.026f},{-.122f,.144f,.139f,.018f},{-.031f,.129f,.124f,.008f}},27,.022f,12);
   s.ring({0,-.201f,.021f},X*.177f,Z*.151f,.014f,f.trim,CLOTH,24,6);
   s.egg({0,.014f,-.018f},{.118f,.161f,.128f},navy,RUBBER,21,13);
   s.grid(42,25,SCREEN,[&](float u,float v){
      float a=(u-.5f)*tau,b=(v-.5f)*pi;
      float y=sn(b),w=sqrt(max(.000001f,1-pow4(y)));
      float x=.143f*sn(a)*w*(1-.181f*S(-.361f,-1,y));
      float z=.034f+.183f*cs(a)*w*(1-.12f*sq(y))+.012f*pos(-y);
      return Point({x,.183f*y,z},maskSteel,u,v);
   },true);
   for(float d:{-1.f,1.f}){
      s.tube(23,7,RUBBER,navy,[&](float u){
         float a=pi*(u-.5f);
         return V(d*.148f*cs(a),.18f*sn(a),.012f+.031f*sn(2*a));
      },.017f);
      s.tube(23,7,STEEL,pearl,[&](float u){
         float a=pi*(u-.5f);
         return V(d*.145f*cs(a),.184f*sn(a),.033f+.026f*sn(2*a));
      },.006f);
      s.egg({d*.137f,.037f,-.024f},{.014f,.068f,.045f},f.trim,CLOTH,13,8);
      s.bead({d*.152f,.062f,-.018f},.01f,rgb(0x98a6b0),METAL,7);
      s.bead({d*.152f,.011f,-.018f},.01f,rgb(0x98a6b0),METAL,7);
   }
   s.tube(24,7,CLOTH,f.trim,[&](float u){
      return V(.149f*cs(pi*u),.046f,-.126f*sn(pi*u));
   },.021f);
   s.tube(19,6,STEEL,navy,[&](float u){return V(0,.197f*sn(pi*u),.196f*cs(pi*u)+.026f);},.01f);
}
void costume(Stage&s,Guard f,Look l){
   body(s,f.body,l);
   Local b(s,f.body);
   s.egg({0,-.02f,0},{.192f,.124f,.123f},pearl,CLOTH,24,13);
   shape(s,chalk,CLOTH,{{-.077f,.168f,.116f},{.006f,.18f,.131f},
       {.113f,.165f,.125f,.009f},{.257f,.173f,.128f,.014f},{.348f,.184f,.141f,.011f},
       {.432f,.201f,.123f,.007f},{.48f,.201f,.095f},{.511f,.154f,.089f},{.546f,.084f,.077f}},26,.021f,11);
   shape(s,pearl,CLOTH,{{.483f,.121f,.092f},{.502f,.123f,.091f},{.573f,.104f,.085f}},21,.034f);
   for(float k:{-1.f,1.f}){
       s.tube(14,6,CLOTH,f.trim,[&](float v){return V(-.11f+.222f*v,.147f+.312f*v,k*(.109f+.032f*sn(v*pi))+.012f);},.008f);
       s.tube(14,6,CLOTH,pearl,[&](float v){return V(-.093f+.211f*v,.149f+.302f*v,k*(.113f+.031f*sn(v*pi))+.012f);},.011f);
   }
   s.ring(Y*.041f,X*.178f,Z*.134f,.016f,f.trim,CLOTH,29,6);
   s.ring(Y*.067f,X*.176f,Z*.13f,.009f,chalk,CLOTH,29,5);
   // Raised crest, cord socket and a stitched maker's chevron on each jacket.
   for(float side:{-1.f,1.f}){
       s.egg({.089f,.337f,.011f+side*.125f},{.058f,.066f,.009f},f.trim,CLOTH,14,8,pose({},side*.309f));
       s.stick({.068f,.363f,.009f+side*.144f},{.102f,.309f,.009f+side*.135f},.009f,chalk,CLOTH,6);
       s.stick({.108f,.357f,.009f+side*.133f},{.077f,.319f,.009f+side*.143f},.007f,chalk,CLOTH,6);
   }
   s.box({-.148f,.076f,-.083f},{.067f,.048f,.048f},navy,RUBBER);
}
void weapon(Stage&s,Guard&f){
   V d=f.sword;
   Frame axis=segment(f.grip,f.grip+d,Z);
   Local h(s,axis);
   rod(s,-Y*.136f,Y*.111f,.021f,.019f,navy,RUBBER,12);
   rod(s,-Y*.142f,-Y*.102f,.025f,.024f,maskSteel,METAL,10);
   shape(s,rgb(0x98a6b0),METAL,{{.086f,.094f,.094f},{.076f,.102f,.102f},
        {.087f,.103f,.103f},{.112f,.089f,.089f},{.129f,.063f,.063f},
        {.141f,.016f,.016f},{.147f,.008f,.008f}},28);
   s.ring(Y*.082f,X*.105f,Z*.105f,.008f,f.trim,CLOTH,29,5);
   rod(s,Y*.145f,Y*1.135f,.0123f,.0086f,pearl,LINE,9);
   rod(s,Y*1.116f,Y*1.139f,.014f,.012f,navy,STEEL,9);
   s.bead(Y*1.139f,.0185f,f.trim,LIGHT,10);
}
void fencer(Stage&s,Guard f){
   Look l;l.loose=.823f;l.sleeve=1;l.mitt=true;l.boots=chalk*.94f;l.shirt=pearl;l.trousers=chalk;
   costume(s,f,l);mask(s,f);
   for(float k:{-1.f,1.f}){
      bool lead=k>0;
      V socket=f.body(k*.101f,.007f,0);
      V foot=lead?f.front:f.rear;
      V pole=lead?V(f.d,0,-.121f*f.d):V(-f.d*.33f,.08f,f.d);
      int first=s.verts.size();
      V knee=leg(s,l,socket,foot,pole);
      // The piping is dyed into the actual outer seam of the breeches.
      for(int i=first;i<first+21*10;i++){
         auto&v=s.verts[i];
         if(v.u<.025f||v.u>.975f)v.c=mix(pearl,f.trim,.841f);
      }
      float turn=lead?f.d*1.494f:f.d>0?-.132f:pi-.172f;
      Frame last=pose(foot,turn);
      shoe(s,last,pearl,navy);
      for(float side:{-1.f,1.f}){
          s.stick(last(side*.054f,.029f,-.041f),last(side*.065f,-.049f,.108f),.012f,f.trim,CLOTH,6);
          s.stick(last(side*.057f,.012f,.004f),last(side*.044f,-.052f,-.068f),.008f,f.trim,CLOTH,6);
      }
      for(int i=0;i<2;i++){
          float q=.106f+i*.105f;
          rod(s,mix(knee,foot,q),mix(knee,foot,q+.057f),.086f,.087f,i?f.trim:chalk,CLOTH,12);
      }

   }
   V wrist=arm(s,l,f.shoulder,f.wrist,V(-f.d*.351f,-1,f.d*.62f));
   V gl=unit(wrist-f.elbow);
   palm(s,wrist,gl,Z*f.d,1,l,.98f,.071f);
   rod(s,wrist-gl*.135f,wrist-gl*.026f,.083f,.055f,f.trim,CLOTH);
   rod(s,wrist-gl*.102f,wrist-gl*.081f,.076f,.076f,pearl,CLOTH);
   rod(s,mix(f.shoulder,f.elbow,.214f),mix(f.shoulder,f.elbow,.38f),.091f,.085f,f.trim,CLOTH,15);
   V sh=f.body(-.175f,.462f,0);
   float aa=.667f-.836f*f.thrust+.158f*sn(f.t*.195f+f.d);
   V aim=sh+V(-f.d*.386f,.07f+.295f*sn(aa*1.49f),.197f*f.d);
   aim=mix(aim,sh+V(-f.d*.565f,.109f*sn(.225f*f.t),.114f*f.d),f.thrust);
   V back=arm(s,l,sh,aim,V(-f.d,-.734f,-.083f*f.d));
   palm(s,back,unit(V(-f.d,1.06f-1.42f*f.thrust,.272f*f.d)),Z*f.d,-1,l,.363f,.519f);
   V plug=f.body(-.148f,.056f,-.098f);
   s.tube(19,5,RUBBER,navy,[&](float u){
      return cubic(plug,plug+V(-.32f*f.d,-.31f,0),V(-f.d*3.19f,.158f,.286f*f.d),V(-f.d*4.73f,.24f,.364f*f.d),u);
   },.006f);
   weapon(s,f);
}


void salle(Stage&s){
   s.grid(13,11,FLOOR,ash,1,1,[&](float u,float v){return V(19*(u-.5f),-.013f,4.5f-v*13.456f);});
   s.grid(14,4,ROAD,rgb(0xabae9e),1,1,[&](float u,float v){return V(16*(u-.5f),0,.86f-1.72f*v);});
   for(float d:{-1.f,1.f}){
      s.box({0,-.013f,.856f*d},{13.814f,.039f,.087f},gilt,STEEL);
      s.stick({0,-.003f,.778f*d},{6.,-.003f,.778f*d},.008f,navy,RUBBER);
   }
   s.box({0,2.739f,-5.168f},{27.12f,6.3f,.179f},pine*.447f,WALL);
   for(int i=-7;i<=7;i++){
      Local l(s,pose({i*1.722f,0,-4.974f}));
      s.box({0,1.611f,0},{1.621f,2.967f,.051f},pine*(.759f+.21f*noise(i)),WALL);
      for(float d:{-1.f,1.f}){
         s.box({.713f*d,1.521f,.062f},{.035f,2.593f,.039f},ash,WOOD);
         s.box({.687f*d,1.521f,.071f},{.016f,2.589f,.031f},gilt,STEEL);
         s.box({0,1.521f+d*1.322f,.062f},{1.461f,.036f,.049f},ash,WOOD);
      }
      s.box({.856f,1.791f,.093f},{.164f,3.663f,.142f},ebony,WOOD);
      s.stick({.855f,0,.189f},{.855f,3.762f,.189f},.024f,gilt,STEEL,8);
      s.box({0,.164f,.078f},{1.742f,.254f,.122f},ebony,WOOD);
      s.box({0,.307f,.157f},{1.742f,.064f,.083f},ash,WOOD);
      s.box({0,3.198f,.067f},{1.747f,.463f,.137f},ebony,WOOD);
      s.box({0,3.38f,.132f},{1.719f,.039f,.12f},gilt,STEEL);
      // Green glass clerestory and a sequence of divided arched lights.
      s.grid(31,4,SKY,[&](float u,float v){
         float x=.839f*(2*u-1);
         float y=mix(3.418f,4.589f+.833f*sn(u*pi),v);
         float cloud=.751f+.149f*sn(x*4+1.5f*y+i);
         return Point({x,y,-.032f},distant*cloud,x,y);
      });
      for(int k=-1;k<=1;k++){
         s.box({k*.392f,4.336f,.04f},{.047f,2.247f,.065f},ebony,METAL);
      }
      s.box({0,3.953f,.021f},{1.712f,.051f,.072f},ebony,METAL);
      s.tube(24,6,WOOD,ebony,[&](float u){return V(.839f*(2*u-1),4.589f+.833f*sn(u*pi),.054f);},.059f);
      if(abs(i)%3==2){
          Local lamp(s,pose({i<0?-1.722f:0,0,0}));
          s.stick({.861f,1.95f,.192f},{.861f,2.17f,.444f},.038f,gilt,METAL);
          s.egg({.861f,2.309f,.448f},{.124f,.182f,.124f},nearSun,LAMP,13,7);
          s.ring({.861f,2.181f,.448f},X*.106f,Z*.106f,.025f,gilt,METAL,15,6);
      }
   }
   for(float d:{-1.f,1.f}){
       for(int j=0;j<3;j++){
          Local l(s,pose({d*(3.14f+j*2.53f),0,-3.541f}));
          s.box({0,.432f,0},{1.693f,.104f,.417f},ash,WOOD);
          for(int i=-1;i<=1;i++)s.box({0,.702f+.179f*i,-.226f},{1.78f,.149f,.083f},ebony,WOOD);
          for(float k:{-1.f,1.f})for(float w:{-1.f,1.f}){
             s.stick({k*.711f,0,w*.179f},{k*.711f,w<0? .964f:.438f,w*.164f},.044f,gilt,STEEL,8);
          }
       }
   }
}
struct Readout{
    Stage&film;
    int w,h;
    float duration;
    vector<Hit> hits;
    Readout(Stage&s):film(s),w(s.W),h(s.H),duration(s.control?0.f:16.24f),hits(w*h){
       film.color.resize(s.w*s.h);film.z.resize(s.w*s.h);
    }
    void key(Stage&s,float t){
       Match m(t);
       s.verts.clear();s.tri.clear();s.t=t;
       s.cam=m.camera(w,h);
       fencer(s,Guard(m,1));fencer(s,Guard(m,-1));
       s.shadows(458,{-2.16f,6.813f,2.291f},{0,.59f,0},1.216f);
       s.raster<true>();salle(s);
       s.pro.resize(s.verts.size());
       for(int i=0;i<(int)s.pro.size();i++)s.pro[i]=s.cam.screen(s.verts[i].p);
    }
    // Two poses bound a short interval of the readout. Cull using their
    // combined bounds, then interpolate each vertex again at every scan line.
    void rows(const Stage&l,const Stage&r,int row0,int row1){
       if(l.tri.size()!=r.tri.size()||l.verts.size()!=r.verts.size())std::exit(78);
       float rate=1.f/(row1-row0);
       for(int j=0;j<(int)l.tri.size();j++){
          auto [a,b,c,m]=l.tri[j];
          V p=l.pro[a],q=l.pro[b],s=l.pro[c],u=r.pro[a],v=r.pro[b],w1=r.pro[c];
          float top=min(min(min(p.y,q.y),s.y),min(min(u.y,v.y),w1.y));
          float base=max(max(max(p.y,q.y),s.y),max(max(u.y,v.y),w1.y));
          if(top>row1||base<row0)continue;
          int y0=max(row0,int(top+.5f)),y1=min(row1,int(base+.5f));
          for(int y=y0;y<y1;y++){
             float k=(y-row0+.5f)*rate;
             V aa=mix(p,u,k),bb=mix(q,v,k),cc=mix(s,w1,k);
             float yy=y+.5f;if(yy<min(min(aa.y,bb.y),cc.y)||yy>max(max(aa.y,bb.y),cc.y))continue;
             V e=bb-aa,f=cc-aa;
             float det=e.x*f.y-e.y*f.x;
             if(abs(det)<1.e-8f)continue;
             int x0=max(0,int(min(min(aa.x,bb.x),cc.x)+.5f));
             int x1=min(w,int(max(max(aa.x,bb.x),cc.x)+.5f));
             float du=f.y/det,dv=-e.y/det;
             float b1=(x0+.5f-aa.x)*du-(yy-aa.y)*f.x/det;
             float b2=(x0+.5f-aa.x)*dv+(yy-aa.y)*e.x/det;
             int n=y*w+x0;
             for(int x=x0;x<x1;x++,n++,b1+=du,b2+=dv){
                if(b1<-.000031f||b2<-.000031f||b1+b2>1.000031f)continue;
                float z=aa.z+b1*e.z+b2*f.z;
                if(z>hits[n].depth)hits[n]={z,b1,b2,j};
             }
          }
       }
    }
    Surface surface(const Stage&l,const Stage&r,Hit h,float k,V eye){
       auto [a,b,c,m]=l.tri[h.t];
       float j=h.u*mix(l.pro[b].z,r.pro[b].z,k)/h.depth;
       float q=h.v*mix(l.pro[c].z,r.pro[c].z,k)/h.depth;
       float i=1-j-q;
       auto interp=[&](auto member){
          return mix(l.verts[a].*member,r.verts[a].*member,k)*i+
                 mix(l.verts[b].*member,r.verts[b].*member,k)*j+
                 mix(l.verts[c].*member,r.verts[c].*member,k)*q;
       };
       V p=interp(&Vertex::p),view=unit(eye-p),normal=unit(interp(&Vertex::n));
       if(dot(view,normal)<0)normal=-normal;
       return {p,normal,interp(&Vertex::c),view,interp(&Vertex::u),interp(&Vertex::v),m};
    }
    Lights lamp=[]{
       Lights l;l.key=unit(V(-.366f,.86f,.49f));
       l.direct={.962f,.864f,.664f};l.fill={.38f,.446f,.494f};
       l.rim={.614f,.711f,.566f};l.bounce={.132f,.097f,.069f};return l;
    }();
    V shade(const Stage&l,const Stage&r,const Surface&a,float k){
       V p=a.p,c=a.c,n=a.n;
       if(a.mat==LAMP||a.mat==SKY)return c;
       if(a.mat==LINE){
          float glint=pow4(pos(dot(n,unit(V(.174f,.831f,.651f)))));
          return V(281,312,279)+nearSun*(.5f*glint);
       }
       if(a.mat==LIGHT)return c*1.52f;
       if(a.mat==SCREEN){
          float h=pos(dot(n,unit(a.view+lamp.key)));
          // Mesh pitch is fixed to the face even while the steel is sheared.
          float u=a.u*83,v=a.v*43;
          float wire=max(sq(cs(pi*u)),sq(cs(pi*v)));
          float hot=pow16(h)*pow4(h);
          return V(7,11,15)+c*((.152f+.231f*wire)*(.244f+pos(dot(n,lamp.key))))+
             nearSun*(hot*(.116f+.351f*wire)+.143f*pow4(1-pos(dot(a.view,n))));
       }
       if(a.mat==FLOOR||a.mat==ROAD){
          float vis=mix(l.visibility(p,.009f),r.visibility(p,.009f),k);
          if(a.mat==ROAD){
             float x=abs(p.x),s=sn(p.z*291.f)*.037f;
             c=c*(.911f+s+value(p.x*41,p.z*41)*.116f);
             if(abs(x-1.99f)<.036f||x<.025f||abs(abs(p.z)-.736f)<.018f)c=pearl;
             if(x>1.984f&&x<2.188f)c=p.x>0?blueTeam:redTeam;
          }else{
             int row=int(floor(p.z*4.14f));
             float x=p.x*.571f+(row%2)*.5f,y=p.z*4.14f;
             c=c*(.878f+.349f*noise(int(floor(x)),row)+.29f*fbm(x*4,y*17));
             if(frac(x)<.006f||frac(y)<.033f)c*=.47f;
          }
          float sun=.791f+.233f*S(-.3f,.19f,sn(1.793f*p.x+.694f*p.z));
          return c*(.481f+.697f*vis)*sun+V(68,49,26)*pow8(pos(1-abs(.66f-p.z)));
       }
       if(p.z<-2){
          V bg=lamp.shade(a);
          if(a.mat==WALL){
             bg=c*(.419f+.391f*S(.12f,3.316f,p.y)+.133f*fbm(p.x*7,p.y*7));
             bg+=V(35,34,11)*S(.52f,1.19f,sn(p.x*1.796f+p.y*1.327f))*S(.85f,2.932f,p.y);
          }
          return bg*.528f+V(5,12,12);
       }
       V nudge=p+n*.008f;
       float vis=mix(l.visibility(nudge,.009f),r.visibility(nudge,.009f),k);
       V result=lamp.shade(a,.211f+.789f*vis);
       if(a.mat==CLOTH)result*=.98f+.05f*value(a.u*56,a.v*73);
       return result;
    }
    void finish(const Stage&l,const Stage&r,int y0,int y1){
        float rate=1.f/(y1-y0);
        for(int y=y0;y<y1;y+=2){
            float k=(y-y0+1)*rate;
            V eye=mix(l.cam.f.p,r.cam.f.p,k);
            for(int x=0;x<w;x+=2){
                int n=y*w+x,p=(y/2)*film.w+x/2;
                Hit a=hits[n],b=hits[n+1],c=hits[n+w],d=hits[n+w+1];
                film.z[p]=max(max(a.depth,b.depth),max(c.depth,d.depth));
                if(a.t==b.t&&a.t==c.t&&a.t==d.t){
                    Hit h={(a.depth+d.depth)*.5f,(a.u+d.u)*.5f,(a.v+d.v)*.5f,a.t};
                    film.color[p]=h.t<0?pine:shade(l,r,surface(l,r,h,k,eye),k);
                }else{
                    V v;int sub=0;
                    for(auto h:{a,b,c,d}){
                       float kt=k+(sub++<2?-.5f:.5f)*rate;
                       v+=h.t<0?pine:shade(l,r,surface(l,r,h,kt,eye),kt);
                    }
                    film.color[p]=v*.25f;
                }
            }
        }
    }
    void expose(){
       Stage left(film.w,film.h,2,film.t,'d'),right(film.w,film.h,2,film.t,'d');
       Stage *a=&left,*b=&right;
       int slices=film.control?1:min(57,film.h);
       key(*a,film.t-duration*.5f);
       for(int i=0;i<slices;i++){
          int y0=(film.h*i/slices)*2,y1=(film.h*(i+1)/slices)*2;
          key(*b,film.t+duration*(float(y1)/h-.5f));
          rows(*a,*b,y0,y1);finish(*a,*b,y0,y1);
          std::swap(a,b);
       }
    }
};
void shot(Stage&s){
   Readout(s).expose();
   contact(s,.281f,.009f);
   auto soft=s.blur(s.color,max(1,s.w/538),2);
   for(int i=0;i<s.w*s.h;i++){
      float z=1/max(.01f,s.z[i]);s.color[i]=mix(s.color[i],soft[i],S(7.4f,10.842f,z)*.869f);
   }
   print(s,.157f,.31f,3.61f,.051f);
}
}

