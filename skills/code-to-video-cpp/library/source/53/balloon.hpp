#pragma once
namespace balloon {
using namespace cast;
const V saffron=rgb(0xffb333),cardinal=rgb(0xe43520),berry=rgb(0x921e42),aqua=rgb(0x198f9f),deep=rgb(0x173047),linen=rgb(0xffdfa2);
constexpr int count=24;
V tint(int i){
    static V colors[12]={cardinal,saffron,linen,saffron,cardinal,berry,aqua,linen,aqua,berry,cardinal,saffron};
    return colors[(i+24)%12];
}
struct Lift{
    float t,fire,start,open;
    Lift(float f):t(f){
        fire=window(15,27,80,101,t)*(.86f+.089f*sn(t*1.11f)+.056f*cs(t*.67f));
        start=S(32,89,t);open=S(31,132,t);
    }
    float tension(float v)const{
       return S(29+v*47,81+51*v,t);
    }
    V fabric(float gore,float v)const{
       float a=(gore+.5f)*tau/count;
       float along=sn(pi*v),tug=tension(v);
       float width=mix(2.68f,1.34f,v)+.87f*tug*(1-v)+along*(4.38f+1.88f*tug);
       float height=mix(1.18f,1.01f,v)+tug*(.98f*(1-v)+.36f*v)+along*(1.02f+6.56f*tug);
       float y=height+.046f+7.43f*v*v*v*tug;
       float u=frac(gore),flute=sn(pi*u);
       float loose=1-tug,warm=.045f*sn(.172f*t-16*v+a*4);
       float r=1+.032f*flute+.011f*sq(flute)*sn(22*v+3*a)+(.08f+.19f*along)*loose*sn(9*a+v*16+warm);
       // Accordion folds gather and overlap as seen from the mouth.
       float crease=sin(15*a+44*v+1.1f*sn(9*a+17*v)+.73f*sn(v*22-.24f*t));
       float bulge=1+.064f*sn(4*a+v*17-t*.091f)*loose+.028f*cs(v*43+9*a)*along;
       float z=-.655f-18.36f*v+.84f*loose*along*sn(v*39+2*a+.16f*t)+.174f*crease*loose*along;
       float x=width*sn(a)*r*bulge+(1-v)*warm;
       float top=cs(a)*height*(r*bulge)+y;
       float sway=.15f*sn(6*v-2*t*.071f)*tug*sn(a);
       float bob=sn(a*11-v*19-.11f*t)*.145f;
       top+=along*(loose*(.29f*crease+.51f*sn(a*5+v*17+t*.041f))+sway+bob);
       // Two local grip constraints spread into the fabric and surrender to pressure.
       float delay=16.f*S(-.50f,.50f,sn(a));
       float lock=g(v,0,.038f)*g(abs(sn(a)),.618f,.24f)*S(.05f,.48f,cs(a))*(1-S(33+delay,47+delay,t));
       x=mix(x,2.68f*sn(a),lock);
       top=mix(top,-.096f+1.18f*(1+cs(a))+.04f*sn(t*.14f+2*sn(a))-.079f*g(t,26+4*sn(a),7),lock);
       if(top<.01f)top=.01f+abs(top-.01f)*.17f;
       return {x,top,z};
    }
    void shell(Stage&s){
       for(int i=0;i<count;i++){
          V c=tint(i);
          s.grid(16,133,SILK,[&](float u,float v){
              int stripe=int(v*14);
              V pigment=(stripe==4||stripe==10||stripe==11)?mix(c,tint(i+2),.41f):c;
              return Point(fabric(i+u,v),pigment,u,v);
          });
          // Actual broad hems overlap the gores and carry a continuous load line.
          s.grid(3,105,SILK,[&](float u,float v){
              V p=fabric(i+(u-.5f)*.098f,v);
              p.z+=.019f;
              return Point(p,mix(c,tint(i-1),.5f),u,v);
          });
          s.tube(115,5,LINE,linen,[&](float v){return fabric(i,v)+Z*.045f;},.016f);
          s.tube(23,7,RIM,deep,[&](float u){return fabric(i+u,0);},.044f);
       }
       for(float v:{.074f,.184f,.39f,.554f,.734f,.86f,.967f})s.tube(210,5,RIM,berry,[&](float u){return fabric(count*u,v)+Z*.027f;},.019f);
       V vent(0,1.036f+7.79f*tension(1),-19.091f);
       for(int i=0;i<count;i++){
          s.grid(5,6,SILK,tint(i+1),1,1,[&](float u,float v){return mix(fabric(i+u,1),vent+Z*.169f,v);});
          s.tube(39,4,LINE,deep,[&](float u){return mix(fabric(i,.633f),vent+Z*3,u)-Y*(.47f*sn(pi*u));},.012f);
       }
       s.bead(vent+Z*3,.124f,berry,CLOTH,16);
    }
    void operatorAt(Stage&s,float d){
       Look m;m.female=d>0?1:0;m.bun=d>0;m.hat=d<0;m.loose=.76f;m.sleeve=1;
       m.skin=rgb(0xa8654b);m.shirt=d<0?rgb(0x294554):rgb(0x402b3a);m.boots=ink;m.trousers=rgb(0x172333);m.mitt=true;
       float release=S(d<0?37:53,d<0?77:96,t),flinch=g(t,26+4*d,7),duck=.079f*flinch+.047f*sn(.112f*t+d)*(1-start);
       V root(1.513f*d+.117f*d*release,.94f-duck,-.525f);
       Frame coat=pose(root,-d*2.36f,.07f+.22f*flinch,-d*.13f*release);
       body(s,coat,m);head(s,coat.child(pose({0,.698f,.008f},d*.34f,-.46f-.31f*start,.11f*d)),m,0);
       for(float e:{-1.f,1.f}){
          V ankle(1.513f*d+e*.221f,.097f,-.525f+e*.132f*d);
          leg(s,m,root+V(.094f*e,0,0),ankle,coat.z+X*(.33f*e));
          shoe(s,pose(ankle,-d*2.17f),ink);
          V shoulder=coat(.18f*e,.46f,0);
          float branch=d*(.606f-e*d*.077f)*count/tau-.5f;
          V grip=fabric(branch,0);
          // Once load shifts, the nearer hand of each crew member gives way first.
          float slip=S((d<0?37:53)-e*1.9f,(d<0?77:96)-e*2.8f,t);
          V initial=limit(shoulder,grip-Y*.083f,.593f)-shoulder;
          V target=shoulder+mix(initial,V(-d*.21f,-.489f,.19f*e),slip)+V(-d*.481f,0,.079f*e)*sn(pi*slip);
          V wrist=arm(s,m,shoulder,target,V(.24f*e,-.71f,.63f));
          palm(s,wrist,mix(Y,V(d*.11f,-.83f,0),slip)+V(-d*(.071f+.81f*sn(pi*slip)),0,0),Z,e,m,.29f,.42f);
       }
       for(float e:{-1.f,1.f}){
          s.tube(13,6,CLOTH,ochre(),[&](float u){
              return coat(.114f*e,.471f-.331f*u,-.083f-.028f*sn(pi*u));
          },.017f);
       }
    }
    static V ochre(){return V(151,81,37);}
    void burner(Stage&s){
       V mouth(.529f,.583f,.127f);
       V axis=unit(V(-.256f,.25f+.151f*open,-1));
       Frame f=segment(mouth,mouth+axis);
       for(float d:{-1.f,1.f}){
          V start=mouth+X*(d*.221f)-Y*.453f;
          s.stick(start,start+Y*.51f,.022f,ink,METAL);
          s.stick(start,start+X*(d*.29f)-Y*.212f,.027f,ink,METAL);
          s.tube(25,6,RUBBER,ink,[&](float u){return mouth+V(.17f*d+.06f*sn(pi*u),-.74f*u,.359f*u);},.026f);
       }
       Local rig(s,f);
       rod(s,-Y*.34f,Y*.04f,.122f,.15f,iron(),STEEL,24);
       for(int i=0;i<7;i++)s.ring(Y*(-.204f+.04f*i),X*.163f,Z*.163f,.019f,i%3?brass:deep,METAL,29,6);
       for(int i=0;i<9;i++)s.stick(wave(i*tau/9)*.165f-Y*.23f,wave(i*tau/9)*.165f+Y*.113f,.01f,deep,STEEL,6);
       s.ring(Y*.106f,X*.163f,Z*.163f,.022f,brass,METAL,31);
       rod(s,-Y*.362f,-Y*.343f,.098f,.129f,brass,METAL,26);
       s.ring(-Y*.369f,X*.087f,Z*.087f,.013f,ink,METAL,26);
       s.stick(-Y*.368f,-Y*.468f,.023f,brass,METAL);
       s.ring(-Y*.473f,X*.067f,Z*.067f,.013f,red,PAINT,29,7);
       for(int i=0;i<3;i++)s.stick(-Y*.467f,wave(i*tau/3)*.068f-Y*.469f,.009f,red,PAINT);
    }
    void plume(Stage&s){
       if(fire<.013f)return;
       V mouth(.529f,.583f,.127f);
       V axis=unit(V(-.256f,.25f+.151f*open,-1));
       Frame basis=segment(mouth,mouth+axis);V camera=basis.inverse(s.cam.f.p);
       const int steps=18;float length=.18f+fire*4.82f;
       for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
          V ray=s.cam.f.dir({(x-s.w*.5f)*2/s.cam.lens,-(y-s.h*.5f)*2/s.cam.lens,-1});
          float den=dot(ray,axis);if(den<.1f)continue;
          V r(dot(ray,basis.x)/den,1,dot(ray,basis.z)/den);
          V o=camera-r*camera.y;
          float a=clamp(-(o.x*r.x+o.z*r.z)/(sq(r.x)+sq(r.z)+.0001f),0.f,length);
          if(sq(o.x+r.x*a)+sq(o.z+r.z*a)>sq(.268f+.232f*a))continue;
          int idx=y*s.w+x;
          float limit=den/max(.001f,s.z[idx])+camera.y;
          float core=0,edge=0,blue=0;
          for(int i=0;i<steps;i++){
             float v=(i+.28f)/steps,h=.142f+(length-.142f)*v;
             if(h>limit)break;
             V p=o+r*h;
             float q=h*5.36f-t*.876f,w=.112f+.096f*h;
             float u=p.x+.19f*v*sn(q+.83f*cs(4*p.z)),z=p.z-.38f*v*v+.12f*v*cs(1.33f*q+3*p.x);
             float r2=(u*u+z*z)/sq(w);
             if(r2>3.5f)continue;
             float wave=fbm(5.36f*u+7.41f*z+1.13f*sn(q),4.57f*h+3.84f*u-.61f*t);
             float brush=r2+wave*(.59f+2.11f*v)+.34f*sn(13*u-9*z+1.11f*q)*v;
             float heat=S(1.07f,.39f,v+wave*.24f);
             float g=S(1.51f,.09f,brush)*heat;
             float base=S(.288f,.04f,v);
             core+=g*(1-base)*S(.93f,.235f,brush)*(1-v);
             edge+=g*(1-base);
             blue+=base*g;
          }
          V c=V(570,376,123)*core+V(192,66,8)*edge+V(29,86,331)*blue;
          s.color[idx]=s.color[idx]*(1-.36f*sat((core+edge+blue)*.6f))+c*(.47f*fire);
       }
    }
    static V iron(){return V(34,43,50);}
};
void shot(Stage&s){
    Lift cue(s.t);float open=cue.open;
    V eye(-.175f+.164f*open,.79f+.412f*open,1.52f-.734f*open);
    s.cam=View(s.W,s.H,eye,{.021f,1.34f+2.72f*open,-5.4f},.476f+.031f*open,Y+X*(.044f*sn(.036f*s.t)));
    cue.shell(s);cue.burner(s);
    for(float d:{-1.f,1.f})cue.operatorAt(s,d);
    s.grid(8,16,WALL,deep,1,1,[&](float u,float v){return V(20*u-10,-.023f,5.39f*v-4.64f);});
    s.def=V(37,24,33);
    if(!s.control)s.absorption.assign(s.W*s.H,{});
    s.shadows(1030,{.43f,.51f,.783f},{-.31f,1.34f,-2.54f},.337f);
    Lights l;l.key=unit(V(-.43f,.81f,.64f));l.direct={.51f,.32f,.237f};l.fill={.285f,.192f,.229f};
    s.develop([&](Surface a,int xx,int yy){
        V p=a.p;
        float flame=cue.fire;
        float vis=s.visibility(p+a.n*.002f,.013f);
        float attenuation=1/(1+.044f*sq(len(p-V(0,1.34f,-2.33f))));
        float scatter=pow4(1-abs(dot(a.n,a.view)));
        if(a.mat==SILK){
           V dye=a.c;
           float weave=.96f+.03f*sn(a.v*1031)+.018f*cs(a.u*219);
           float seam=S(.31f,.05f,abs(frac(a.v*27)-.5f))*S(.054f,.011f,abs(frac(a.v*27)-.5f));
           float grain=noise(int(a.u*56),int(a.v*401));
           if(s.control)return l.shade(a,1)*weave*(1-.21f*seam)+dye*(.128f*attenuation*flame);
           V q=s.absorption[yy*s.W+xx];
           V trans(expf(-.82f*q.x),expf(-1.07f*q.y),expf(-1.16f*q.z));
           float top=sat(.47f-.61f*a.n.y),taper=.59f+.41f*abs(dot(a.n,a.view));
           float cloud=.73f+.35f*sn(.67f*p.z+p.x*.34f)+.12f*sn(.9f*p.y+.33f*p.x);
           V soft=trans*V(281,236,206)*(taper*(.671f+.55f*top));
           V c=dye*(.181f+.193f*cloud)+soft;
           c+=V(296,160,47)*attenuation*flame*(dye/255.f+trans*.53f);
           c*=weave*(1-.16f*seam)*(.942f+.105f*grain);
           c*=.43f+.57f*vis;
           return c;
        }
        if(a.mat==LINE||a.mat==RIM)return a.c*(.25f+.35f*flame);
        if(a.mat==FLAME)return a.c;
        if(a.mat==WALL){
           V c=a.c*.54f+V(72,31,11)*((flame+.24f)*g(p.x,.38f,1.77f));
           for(float d:{-1.f,1.f})for(float e:{-1.f,1.f}){
              
              V q(1.513f*d+e*.221f-.058f*d,0,-.575f+.132f*e*d);
              c*=1-.69f*g(p.x,q.x,.172f)*g(p.z,q.z,.11f);
           }
           return c*(.56f+.44f*vis);
        }
        V r=unit(V(.224f,1.17f,-1.22f)-p);
        float direct=sat(dot(r,a.n));
        V color=l.shade(a,vis);
        float gear=a.mat==METAL||a.mat==STEEL;
        return color*(.43f+.31f*gear)+V(255,125,26)*(flame*direct*(.136f+.26f*gear))+V(243,115,39)*(scatter*(.23f+.53f*flame));
    });
    cue.plume(s);
    print(s,.19f,.27f,3.84f,.077f);
}
}

