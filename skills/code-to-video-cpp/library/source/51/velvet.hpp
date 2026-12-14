#pragma once
namespace velvet {
using namespace cast;
const V patent=rgb(0x111327),heel=rgb(0x271827),welt=rgb(0xa75832),fleece=rgb(0x27202f),azure=rgb(0x4775af),wine=rgb(0x6e1732);
float softpow(float x,float p){return copysignf(powf(abs(x),p),x);}
struct Last{
    // Width, centre height and vertical radius on a graduated boot last.
    V section(float u)const{
       V ribs[]={{.001f,.007f,.003f},{.042f,.008f,.056f},{.065f,.011f,.078f},{.069f,.013f,.082f},
                 {.068f,.012f,.08f},{.067f,.001f,.071f},{.072f,-.023f,.058f},{.079f,-.036f,.045f},
                 {.086f,-.043f,.04f},{.087f,-.042f,.038f},{.083f,-.041f,.035f},{.058f,-.038f,.031f},{.003f,-.053f,.011f}};
       int i=clamp(int(u*12),0,11);return spline(ribs[max(i-1,0)],ribs[i],ribs[i+1],ribs[min(i+2,12)],u*12-i);
    }
    V operator()(float angle,float u)const{
       V q=section(u);
       return {softpow(sn(angle),.79f)*q.x,q.y+q.z*softpow(cs(angle),.77f),-.115f+.446f*u};
    }
    float scallop(float a)const{return .696f+.115f*pow4(cs(a))+.029f*cs(4*a);}
};
void oxford(Stage&s,Frame loc,float d){
    loc.x*=1.18f;loc.y*=1.18f;loc.z*=1.18f;
    Local l(s,loc);
    Last shoe;
    s.egg({0,-.055f,.318f},{.022f,.015f,.014f},patent,PAINT,20,8);
    s.grid(76,58,PAINT,[&](float a,float u){return Point(shoe(tau*a,u),patent,a,u);},true);
    // White kid panels over a continuous black last.
    auto skin=[&](float a,float u,float height){
       V p=shoe(a,u);return p+V(sn(a),cs(a),0)*height;
    };
    s.grid(106,24,SILK,ivory,1,1,[&](float u,float v){
       float a=tau*u;return skin(a,mix(.227f+.091f*cs(a),shoe.scallop(a),v),.002f);
    },true);
    for(int j=0;j<3;j++){
       auto seam=[&](float u){
         float a=tau*u;
         return skin(a,j?shoe.scallop(a)+.021f*(j-1):.229f+.09f*cs(a),.0021f);
       };
       s.tube(126,6,CLOTH,j==1?ivory:welt,seam,.00129f);
       for(int n=0;n<42;n++){
          V p=seam(n/42.f);
          if(p.y>-.061f)s.bead(p+Z*.0035f,.0021f,j==1?ink:ivory,CLOTH,6);
       }
    }
    // Rolled welts, sole and polished tap plates.
    s.grid(58,65,RUBBER,[&](float v,float u){
       float a=tau*v,w=shoe.section(u).x;
       float h=-.069f+.009f*cs(pi*u*1.44f)+.011f*S(.82f,1,u);
       V q((w*1.054f)*softpow(sn(a),.62f),h+.018f*softpow(cs(a),.43f),-.115f+.446f*u);
       return Point(q,heel,u,v);
    },true);
    for(float e:{-1.f,1.f}){
       s.tube(51,7,PAINT,welt,[&](float u){return V(e*shoe.section(u).x*1.031f,-.078f+.012f*cs(pi*u*1.44f)+.012f*S(.86f,1,u),-.115f+.446f*u);},.0037f);
    }
    for(int i=0;i<2;i++){
       float u=i?.77f:.203f;
       s.egg({0,i?-.089f:-.081f,.446f*u-.115f},{i?.088f:.068f,i?.019f:.033f,i?.105f:.078f},heel,RUBBER,36,9);
       s.egg({0,-.102f,.446f*u-.115f},{i?.073f:.059f,.008f,i?.09f:.064f},ivory,METAL,24,8);
       for(float e:{-1.f,1.f})s.bead({.035f*e,-.109f,.446f*u-.115f},.005f,ink,STEEL,8);
    }
    s.egg({0,-.073f,.113f},{.075f,.023f,.093f},heel,RUBBER,28,9);
    // Open maw and fitted spat, hiding the wrist socket.
    shape(s,ivory,SILK,{{.002f,.066f,.081f},{.061f,.069f,.084f},{.11f,.066f,.073f,-.007f},{.149f,.071f,.073f,-.008f}},34);
    s.ring({0,.149f,-.008f},X*.071f,Z*.073f,.005f,welt,PAINT);
    s.egg({0,.143f,-.008f},{.071f,.012f,.072f},ink*.21f,MATTE,23,7);
    for(int i=0;i<4;i++){
       V p(.069f*d,.046f+.028f*i,.009f);
       s.bead(p,.009f,brass,METAL,10);
       s.bead(p+X*(.005f*d),.005f,heel,GEM,8);
    }
    for(int i=0;i<5;i++){
       float u=.411f+i*.047f;
       for(float e:{-1.f,1.f}){
          V p=skin(.34f*e,u,.004f);
          s.bead(p,.007f,brass,METAL,10);
          s.tube(12,6,CLOTH,heel,[&](float t){
             float a=.34f*e*(1-2*t);
             return skin(a,u+.037f*t,.007f+.003f*sn(pi*t));
          },.0036f);
       }
    }
}

struct Beat{
  float t,reveal,beam,panic;
  Beat(float t):t(t),reveal(S(56,93,t)),beam(window(64,84,124,143,t)),panic(g(t,98,10)){}
  Frame foot(float d)const{
     float a=t*.348f+.35f+d*pi*.5f;
     float pick=pow4(sat(.49f+.51f*cs(a))),fly=g(t,d>0?54:47,4.3f)+.91f*g(t,d>0?107:116,5);
     float together=g(t,67,5),flair=g(t,133,5);
     float x=d*(.166f+.075f*pick+.103f*fly-.054f*together+.092f*flair)+.043f*sn(t*.145f);
     float y=.411f+.109f*pick+.178f*fly+.037f*sn(2*a)+.079f*flair;
     float z=.425f+.069f*sn(.67f*a)+.07f*pick;
     float turn=d*(.54f+.26f*sn(t*.186f)+.46f*fly-.25f*together)+.48f*sn(t*.091f);
     return pose({x,y,z},turn,.062f+.32f*sn(a)-.67f*fly+.37f*pick,.099f*sn(a)*d-.24f*d*fly);
  }
};
void puppeteer(Stage&s,Beat k,float d){
    float t=k.t,look=window(71,89,112,132,t),panic=k.panic;
    Frame shoe=k.foot(d);
    Look m;m.sleeve=1;m.mitt=true;m.loose=1.26f;m.skin=m.shirt=m.trousers=m.boots=fleece;
    V p(d*.47f,.423f+.022f*cs(t*.25f+d),-.176f);
    Frame coat=pose(p,-.35f*d,.40f-.21f*look,-.07f*d+.14f*sn(t*.26f+d));
    body(s,coat,m);
    for(float e:{-1.f,1.f}){
        V ankle(d*.47f+e*.139f,.091f,-.25f);
        leg(s,m,p+V(.092f*e,0,0),ankle,V(.17f*e,-.59f,1));
        cast::shoe(s,pose(ankle,2.81f*d),fleece,fleece,false);
    }
    V socket=shoe(0,.123f,-.051f);
    V sh=coat(-.19f*d,.467f,0);
    V wrist=arm(s,m,sh,socket,V(-.32f*d,-.16f,-1));
    s.egg(mix(wrist,socket,.61f),{.056f,.072f,.056f},fleece,CLOTH,18,9,segment(wrist,socket,shoe.z));
    V offArm=coat(.195f*d,.466f,0),target=p+V(.17f*d,-.14f,.36f);
    target+=V(.099f*d,.97f,.12f)*panic;
    V elbow=arm(s,m,offArm,target,V(.36f*d,-1,-.25f));
    palm(s,elbow,mix(-Y,V(.42f*d,1,.08f),panic),Z,d,m,.28f-.21f*panic);
    // Slit hoods with folded collars. The gaze catches the invading light.
    {
      Frame f=coat.child(pose({0,.676f,0},d*(-.38f-.47f*look+.71f*panic),.19f-.49f*look+.08f*sn(t*.35f),.19f*d));
      Local hood(s,f);
      shape(s,fleece,SUEDE,{{-.198f,.167f,.164f},{-.162f,.13f,.126f},{-.081f,.121f,.127f},{-.036f,.131f,.135f},
            {.034f,.139f,.131f},{.103f,.13f,.122f},{.153f,.095f,.094f},{.183f,.041f,.033f},{.19f,.001f,.001f}},37,.037f);
      for(int i=0;i<4;i++)s.ring({0,-.122f-i*.022f,.014f},X*(.121f+.012f*i),Z*(.122f+.008f*i),.014f,fleece,SUEDE,25,7);
      s.egg({0,-.017f,.115f},{.112f,.047f,.026f},V(123,74,46),FACE,30,13);
      float beat=1-.95f*g(t,75+4*d,1.8f)-.97f*g(t,123-3*d,1.5f);
      for(float e:{-1.f,1.f}){
         V eye(e*.043f,-.016f,.138f);
         s.egg(eye,{.032f,.018f*beat,.01f},ivory,EYE,18,8);
         V iris=eye+V(-d*(.012f-.016f*panic),.009f*look-.006f,.008f);
         s.egg(iris,{.014f,.016f*beat,.007f},ink,IRIS,15,7);
         if(beat>.34f)s.bead(iris+V(-.005f,.004f,.006f),.0034f,ivory,GLINT,7);
         s.tube(16,6,CLOTH,fleece,[&](float u){return eye+V(.071f*(u-.5f),.022f+.013f*sn(pi*u)+.016f*panic,.002f);},.01f);
      }
      for(float e:{-1.f,1.f}){
         s.tube(22,8,SUEDE,fleece,[&](float u){return V(.207f*(u-.5f),-.013f+.039f*sn(pi*u)*e,.12f+.02f*sn(pi*u));},.009f);
      }
    }
}
V lampPos(float a){return V(1.13f*cs(a),.047f,.556f-.226f*sn(a));}
void pit(Stage&s){
    for(int i=-16;i<=16;i++){
       float angle=i*pi/32;
       V p=lampPos(angle+pi*.5f);
       s.egg(p,{.021f,.021f,.021f},i%3?V(420,181,66):V(484,342,153),LAMP,11,6);
       s.egg(p-Y*.021f,{.032f,.016f,.032f},brass,METAL,12,5);
    }
    for(float d:{-1.f,1.f}){
       // The side walls of a dark cabaret and its receding brass ribs.
       s.grid(166,13,WALL,[&](float u,float v){
          float a=23*tau*u+.93f*cs(6*v);
          return Point({d*(1.10f+2*u+.29f*sn(pi*v*.73f)),2.46f*v,-.613f+.21f*u+.067f*cs(a)},wine*(.79f+.23f*cs(a)),u,v);
       });
       for(int j=0;j<6;j++){
          auto rail=[&](float u){return V(d*(1.18f+.05f*j+.42f*sn(pi*u*.87f)),u*1.97f,-.33f);};
          s.tube(34,6,METAL,j%2?brass:azure,rail,.009f);
          for(int i=0;i<23&&j==0;i++)s.bead(rail(i/23.f),.016f,V(431,209,94),LAMP,8);
       }
    }
    for(float q:{.64f,.668f,.91f,.93f,.97f})s.ring({0,.002f,.694f},X*q,Z*(q*.297f),.0023f,brass,METAL,148,6);
}
V lacquer(Surface a,Lights l,Beat k){
    V c=l.shade(a);
    if(a.mat==LAMP)return a.c;
    V r=reflect(-a.view,a.n);float v=dot(a.view,a.n);
    if(a.mat==PAINT||a.mat==METAL){
       float key=S(.087f,.015f,abs(r.y+.33f*r.x-.43f))*S(-.21f,.29f,r.z);
       float returnLight=g(r.x,.85f,.096f)*S(-.14f,.29f,r.y);
       c+=V(261,212,161)*key+V(99,162,230)*returnLight+V(51,69,106)*pow4(1-v);
       V base=lampPos(1.5f*pi)-a.p;
       float z=(base.z)/min(-.01f,r.z);
       V q=a.p+r*z;
       float strip=g(q.y,.068f,.086f)*S(1.49f,1.26f,abs(q.x));
       c+=V(300,175,77)*(strip*pow4(pos(cs(q.x*23.4f))));
    }
    if(a.mat==SILK)c+=ivory*(.051f*sn(a.u*1398)*sn(a.v*487));
    return c;
}
void shot(Stage&s){
    Beat k(s.t);
    float dolly=k.reveal*(1-.779f*S(124,143,s.t));
    s.cam=View(s.W,s.H,{0,.765f,2.35f+.973f*dolly},{0,.333f+.324f*dolly,.268f},1.231f-.205f*dolly);
    Lights l;l.key=unit(V(-.69f,.91f,1));l.direct={1.11f,.932f,.793f};l.fill={.264f,.321f,.43f};l.rim={.35f,.38f,.63f};
    // Photograph the two shoes from the floor's mirror point before the cloth pass.
    Stage mirror(s.w,s.h,1,s.t,'d');
    mirror.cam=s.cam;mirror.cam.lens/=2;mirror.cam.w2/=2;mirror.cam.h2/=2;
    auto& cam=mirror.cam.f;
    cam.p.y=-cam.p.y;cam.x.y=-cam.x.y;cam.y.y=-cam.y.y;cam.z.y=-cam.z.y;
    for(float d:{-1.f,1.f})oxford(mirror,k.foot(d),d);
    mirror.def={};
    mirror.develop([&](Surface a,int,int){return lacquer(a,l,k);});
    auto reflected=mirror.blur(mirror.color,s.w/193);
    for(float d:{-1.f,1.f})puppeteer(s,k,d);
    for(auto& f:s.tri)if(f.mat!=EYE&&f.mat!=IRIS&&f.mat!=GLINT&&f.mat!=FACE)f.mat=BLACK;
    for(float d:{-1.f,1.f})oxford(s,k.foot(d),d);
    pit(s);
    s.grid(8,7,FLOOR,heel,1,1,[&](float u,float v){return V(6*u-3,0,3.29f*v-1.393f);});
    s.def=V(6,5,13);
    float centre=-1.24f+2.57f*S(63,142,k.t),peak=k.beam;
    V source(-1.85f,2.06f,1.01f),focus(centre,.745f,0);
    s.shadows(848,source,focus,.87f);
    s.develop([&](Surface a,int xx,int yy){
        V p=a.p;
        float glance=1-dot(a.n,a.view),vis=s.visibility(p+a.n*.0031f,.0036f);
        float x=p.x-.44f*(.75f-p.y)+.35f*p.z;
        float pool=g(x,centre,.75f)*peak;
        int i=(yy/2)*s.w+xx/2;
        if(a.mat==BLACK||a.mat==FACE||a.mat==IRIS||a.mat==GLINT||a.mat==EYE){
           // Near-black velvet returns the raking spot only from the edges of the pile.
           V body=V(6,5,13);
           float rim=pow4(glance);
           float wash=s.control?.69f:.003f;
           float flash=pool*(.78f+.46f*vis)+.15f*k.panic;
           if(a.mat==FACE||a.mat==EYE||a.mat==IRIS||a.mat==GLINT){
             return body+l.shade(a)*(wash+.93f*flash);
           }
           V cool=V(75,91,137)*(.39f+.5f*pos(a.n.y));
           V glint=V(176,176,233)*(rim+pow4(pos(dot(a.n,unit(V(-1,1,.16f))))));
           return body+cool*wash+(cool*.59f+glint)*flash;
        }
        if(a.mat==FLOOR){
            float r=sq(p.x*.91f)+sq(p.z-.15f);
            V c=V(21,9,27)+V(68,48,53)*sat(1.03f-r)+V(28,46,73)*pool;
            for(float d:{-1.f,1.f}){
               V foot=k.foot(d).p;
               c*=1-.45f*g(p.x,foot.x,.113f)*g(p.z,foot.z,.246f);
            }
            float u=frac(p.x*9);
            return mix(V(6,5,13),c*(.87f+.073f*sn(p.x*157+value(p.x*54,p.z)*7)+.085f*S(.03f,.11f,u))+reflected[i]*.37f,S(.20f,.45f,p.z));
        }
        if(a.mat==WALL)return l.shade(a)*.33f;
        return lacquer(a,l,k);
    });
    for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
       int i=y*s.w+x;
       V r=s.cam.f.dir(V((x-.5f*s.w)*2/s.cam.lens,-(y-.5f*s.h)*2/s.cam.lens,-1));
       V p=cam.p; p.y=-p.y; p+=r*((p.z-.14f)/-r.z);
       float u=p.x-.44f*(.75f-p.y);
       s.color[i]+=V(26,32,46)*(peak*g(u,centre,.62f)*S(.01f,.77f,p.y));
    }
    print(s,.224f,.37f,2.59f,.064f);
}
}

