#pragma once
namespace C{
using namespace Anatomy;
constexpr float gridX=.775f,gridZ=.754f;
enum Mat {SILICON=1,MINT,INSERT,CORD,GROUND,ABS,CHROME,HOLES,BOTTOM,INDICATOR};
const Ink white(0xeef1f6,SILICON),mint(0x15c971,MINT),grey(0x253853,INSERT),frost(0xfffdd8,INSERT),gasket(0x435475,BOTTOM),bottom(0xb5c4d2,ABS),ceramic(0xe5ecf3,ABS);
inline V centre(int i){return V(float(i%3-1)*gridX,0,float(i/3-1)*gridZ);}
struct Rubber:Actor{
 float f=0,pressure=0,snap=0,left=0,right=0,jump=0,settle=0;
 V contactA,contactB;
 void kinetics(float frame){
   f=frame;
   float unload=ease(108.f,129.f,f);
   pressure=(.473f*ease(31.f,49.f,f)+.527f*ease(52.f,73.f,f))*(1-unload);
   snap=ease(60.f,67.f,f)*(1-ease(116.f,124.f,f));
   left=ease(63.f,72.f,f)*(1-ease(112.f,124.f,f));
   right=ease(66.f,74.f,f)*(1-ease(79.f,88.f,f));
   jump=control?0:ease(74.f,81.f,f)*(1-ease(81.f,92.f,f));
   settle=f>92?.093f*sinf((f-92.f)*.514f)*expf(-.103f*(f-92.f)):0;
   contactA=V(-.066f+.113f*pressure,0,-.031f+.107f*pressure);
   contactB=V(gridX+.021f+.049f*jump,0,.057f-.054f*right);
 }
 float elevation(int i)const{
   if(i==4)return control?.179f-.104f*pressure-.06f*snap:.179f-.127f*pressure-.141f*snap;
   if(!control&&i==3)return .172f-.102f*pressure-.145f*left;
   if(!control&&i==5)return .172f-.062f*pressure-.092f*right+.531f*jump+settle;
   return .172f;
 }
 // The top and flank of every key share one height field. At a snap the
 // shoulder folds inward while the ridge above the adjoining web swells.
 float height(V p)const{
   int x=std::clamp(int(floorf(p.x/gridX+1.5f)),0,2),z=std::clamp(int(floorf(p.z/gridZ+1.5f)),0,3),i=x+3*z;
   if(control)return elevation(i);
   V d=p-centre(i);
   float a=sqrtf(sqrtf(p4(d.x)+p4(d.z)));
   float key=elevation(i),inversion=i==4?snap:i==3?left:i==5?right:0;
   float lift=i==5?jump:0;
   float shape=(1-ease(.121f-.021f*lift,.363f-.034f*inversion,a));
   float collar=.317f-.033f*inversion+.009f*lift;
   float g=key*shape-.031f*shape*sq(a/.264f);
   g+=(.087f*inversion-.019f-.038f*lift)*expf(-sq((a-collar)/.041f));
   // Full-width sympathetic strain propagates along the silicone sheet.
   g-=.046f*pressure*expf(-sq(p.z/.418f)-p4((p.x-.07f)/1.069f));
   if(i==4)g-=.039f*pressure*expf(-len2(p-contactA)/.023f);
   if(i==5)g-=.052f*jump*expf(-len2(p-contactB)/.029f);
   float edge=max(fabsf(p.x)/1.359f,p.z>0?p.z/2.064f:-p.z/2.298f);
   return g-.034f*sq(ease(.927f,1.f,edge));
 }
 V label(V c,V p){
   p=c+V(.212f*p.x,0,.249f*p.y);p.y=height(p)+.0022f;
   return p;
 }
 void number(int i){
   V c=centre(i);Ink fill=i==4?frost:grey;
   int digit=i+1;float width=.0148f;
   auto point=[&](V p){return label(c,p);};
   auto stroke=[&](V a,V b,V d,V e){
    wire(24,7,[&](float u){return point(bez(a,b,d,e,u));},width,fill,Y);
    for(V k:{a,e})ball(point(k),V(width),fill,10,8);
   };
   auto line=[&](V a,V b){stroke(a,mix(a,b,.33f),mix(a,b,.66f),b);};
   auto oval=[&](float x,float y,float r,float s){
    wire(36,7,[&](float t){return point(V(x+r*cosf(t*tau),y+s*sinf(t*tau)));},width,fill,Y);
   };
   switch(digit){
    case 1:
     line({-.236f,-.267f},{.052f,-.471f});line({.052f,-.471f},{.052f,.47f});
     line({-.239f,.47f},{.326f,.47f});break;
    case 2:
     stroke({-.333f,-.227f},{-.303f,-.688f},{.361f,-.551f},{.323f,-.188f});
     stroke({.323f,-.188f},{.309f,.042f},{-.233f,.248f},{-.344f,.47f});
     line({-.344f,.47f},{.335f,.47f});break;
    case 3:
     stroke({-.291f,-.313f},{.063f,-.718f},{.688f,-.154f},{-.019f,-.041f});
     stroke({-.019f,-.041f},{.692f,-.038f},{.195f,.801f},{-.327f,.342f});break;
    case 4:
     line({.196f,.472f},{.196f,-.472f});line({.196f,-.472f},{-.403f,.178f});
     line({-.403f,.178f},{.396f,.178f});break;
    case 5:
     line({.303f,-.464f},{-.28f,-.464f});line({-.28f,-.464f},{-.308f,-.033f});
     stroke({-.308f,-.033f},{-.072f,-.178f},{.34f,-.104f},{.34f,.161f});
     stroke({.34f,.161f},{.342f,.501f},{-.064f,.579f},{-.337f,.346f});break;
    case 6:
     oval(.0f,.177f,.334f,.288f);
     stroke({-.334f,.177f},{-.39f,-.285f},{.011f,-.556f},{.236f,-.447f});break;
    case 7:
     line({-.333f,-.46f},{.337f,-.46f});line({.337f,-.46f},{-.179f,.477f});break;
    case 8:
     oval(0,-.241f,.284f,.221f);oval(0,.223f,.332f,.243f);break;
    case 9:
     oval(.0f,-.185f,.328f,.275f);
     stroke({.328f,-.185f},{.38f,.248f},{.013f,.573f},{-.268f,.419f});break;
    case 10:for(int j=0;j<3;j++){
     V k=xy(pi*j/3+.51f)*.406f;line(-k,k);
    }break;
    case 11:oval(0,0,.322f,.463f);break;
    case 12:for(int j:{-1,1}){
     line({-.383f,j*.152f},{.383f,j*.152f});
     line({.092f+j*.176f,-.422f},{-.092f+j*.176f,.422f});
    }break;
   }
 }
 void handset(){
   box({0,-.619f,0},{16,.13f,16},{0x355186,GROUND});
   rounded({},V(0,-.432f,-.117f),{2.732f,.246f,4.398f},.116f,bottom,5);
   rounded({},V(0,-.291f,-.117f),{2.757f,.074f,4.415f},.036f,gasket,4);
   // Round the four corners in plan, then roll the perimeter into the side wall.
   auto perimeter=[](float x,float z){
     float u=max(0.f,fabsf(z+.117f)-(2.181f-.157f));
     float w=1.359f-.157f+sqrtf(max(0.f,sq(.157f)-sq(u)));
     return V(w*x,0,z);
   };
   for(int j:{-1,1}){
    grid(182,13,[&](float u,float v){
     V p=perimeter(j,-2.298f+4.362f*u);
     V d=unit(V(j*max(0.f,fabsf(p.x)-1.202f),0,(u<.51f?-1:1)*max(0.f,fabsf(p.z+.117f)-2.024f)));
     return p+d*(.035f*sinf(pi*v))+Y*(mix(-.034f,-.277f,v));
    },ceramic);
    grid(96,13,[&](float u,float v){
     V p=perimeter(u*2-1,j*2.181f-.117f);
     return p+Z*(j*.035f*sinf(pi*v))+Y*mix(-.034f,-.277f,v);
    },ceramic);
   }
   if(control){
     rounded({},V(0,-.159f,-.117f),{2.746f,.248f,4.403f},.114f,ceramic);
     for(int i=0;i<12;i++){
      V p=centre(i);float y=elevation(i);
      rounded({},p-Y*.04f,{.671f,.031f,.671f},.015f,gasket,2);
      rounded({},p+Y*(y-.164f),{.618f,.328f,.618f},.028f,i==4?mint:white);
     }
   }else{
     grid(228,324,[&](float u,float v){
       V p=perimeter(2*u-1,-2.298f+4.362f*v);
       p.y=height(p);return p;
     },white);
   }
   for(int i=0;i<12;i++)number(i);
   for(int j=-3;j<=3;j++)for(int k=-9;k<=9;k++){
    if(sq(j/3.41f)+p4(k/9.69f)>1)continue;
    V p={k*.091f+(j%2)*.042f,control?-.031f:.001f,-1.673f+j*.087f};
    rod(p-Y*.028f,p,.022f,{0x374960,HOLES},9);
   }
   for(int j=-2;j<=2;j++){
    V p={j*.069f,control?-.031f:.002f,1.911f};
    rod(p-Y*.036f,p,.009f,grey,8);
   }
   V jac={-1.817f,-.371f,-1.916f};
   wire(49,9,[&](float u){return bez({-.29f,-.322f,-2.22f},{.09f,-.308f,-3.604f},{-1.918f,-.379f,-2.998f},jac,u);},.048f,{0xd3ddea,CORD});
   wire(584,9,[&](float u){
    V k=bez(jac,{-1.834f,-.372f,.187f},{-1.622f,-.37f,1.76f},{-2.96f,-.381f,.88f},u);
    return k+xy(tau*u*25)*(.127f*ease(0,.043f,u));
   },.036f,{0xe4f1f8,CORD});
 }
 void touchKeys(){
   float descend=ease(3.f,32.f,f),release=ease(128.f,147.f,f),withdraw=ease(81.f,93.f,f);
   V p=contactA,q=contactB;
   float y=height(p),n=height(q);
   p.y=y+.218f*(.872f-.141f*pressure)+.822f*(1-descend)+.461f*release;
   p.x-=.297f*(1-descend)+.196f*release;p.z-=.241f*(1-descend)+.193f*release;
   V mid=p+V(-.321f,.586f,-.784f),tip=p+V(-.115f,.186f,-.357f);
   skin={0x995336,SKIN};crease={0x6e371d,JOINT};nail={0x6c277c,NAIL};
   finger(p+V(-.754f,.734f,-1.754f),mid,tip,p,Y,.218f,pressure);
   V v=unit(mid-tip),g=unit(cross(v,Y)),tangent=cross(v,g);
   V band=mix(mid,tip,.39f);
   for(int j:{-1,1})hoop(band+v*(j*.025f),g,tangent,.204f,.022f,Ink(0xf9c776,CHROME),41,9);
   float track=ease(13.f,49.f,f),exit=ease(120.f,138.f,f);
   float recoil=control?0:withdraw*(1-.64f*ease(96.f,113.f,f));
   q.y=n+.197f*(.88f-.132f*jump)+.549f*(1-track);
   if(f>81&&!control){
    // The pad leaves at speed and hangs above the now quiet key.
    float d=f-81.f;
    float free=.622f+.061f*d-.00224f*d*d;
    q.y=max(q.y,mix(free,.484f,ease(99.f,112.f,f)));
   }
   q.y+=.64f*exit;
   q.x+=.316f*(1-track)+.136f*recoil+.683f*exit;
   q.z-=.286f*(1-track)+.176f*recoil+.187f*exit;
   V t2=q+V(.237f,.183f+.183f*recoil,-.227f);
   V m2=q+V(.537f,.476f+.219f*recoil,-.517f);
   finger(q+V(1.385f,.739f,-1.226f),m2,t2,q,Y,.197f,jump);
 }
};
struct Cool{
 Rubber& s;
 V sky(V){return rgb(0x30426f);}
 V surface(Pixel a,const Raster& z){
   int m=a.ink.mat;V c=a.ink.color,n=a.n,p=a.p,r=reflect(a.ray,n);
   float v=1-a.nv,ao=1-1.14f*a.ao,l=sat(a.nd*.723f+.277f)*(.253f+.747f*a.l);
   V key=V(1.071f,.942f,.738f),fill=V(.277f,.334f,.526f);
   if(m>=SKIN){
    if(m==NAIL){
     V spot=V(.418,.35,.389)*pulse(r.x-.473f,.046f,.077f)*ease(.05f,.661f,r.y);
     return (c*(fill+key*(l*.863f))+.227f*gloss(r)+spot)*ao;
    }
    return s.touch(a,z,fill,key,V(.872,.796,.944));
   }
   if(m==GROUND){
    float k=ease(.016f,.308f,max(fabsf(p.x)-1.332f,fabsf(p.z+.113f)-2.198f));
    return c*(fill+.689f*l*key)*(.636f+.341f*k+.056f*nr(p*77))*ao;
   }
   if(m==CHROME)return (gloss(r)+V(.395f,.315f,.186f))*c*(.352f+.648f*a.l);
   if(m==SILICON||m==MINT){
     float perimeter=sqrtf(sqrtf(p4(p.x)+p4(p.z)));
     if(!control){
      float tint=ease(.324f,.317f,perimeter);
      c=mix(c,mint.color,tint);
     }
     V scatter=V(.216,.253,.371)*sat(.67f+.33f*n.y);
     V light=fill*.751f+scatter*.857f+key*(.611f*l)+V(.012f);
     float spec=sat(dot(r,unit(V(-.54f,1,-.832f))));
     c*=light*(.996f+.017f*nr(p*216));
     c+=V(.726,.78,.887)*(.116f*p16(spec)+.328f*p4(v));
     c+=V(.08f,.101f,.167f)*p4(sat(r.x));
     return c*ao;
   }
   c*=fill+V(.079f)+key*(.66f*l);
   if(m==ABS||m==CORD)c+=V(.14f)*p8(sat(dot(z.light.z,r)))+.182f*p4(v)*gloss(r);
   return c*ao;
 }
};
Frame shot(int w,int h,float t){
 float f=143*t;
 Rubber s;s.spans=true;s.kinetics(f);s.handset();s.touchKeys();
 float push=ease(0.f,56.f,f),rise=ease(52.f,87.f,f),back=ease(89.f,143.f,f),arc=ease(0.f,135.f,f);
 V aim={.014f+.163f*push+.207f*rise-.301f*back,.038f+.039f*push+.227f*rise-.178f*back,.164f-.124f*push+.049f*back};
 Camera cam;
 cam.look(aim+V(-1.381f+1.637f*push+1.017f*arc+.618f*rise*(1-back),4.266f-2.536f*push-.499f*rise+1.668f*back,2.428f+.092f*push-.262f*rise+.467f*back),aim,55.71f-12.33f*push-2.59f*rise+5.716f*back,-.108f+.161f*rise);
 Sun sun={unit(V(-.64f,1,.41f)),O,5.83f,1572,.0007f};
 Cool style{s};
 return finish(expose(s,cam,sun,w,h,style,2,.037f),.137f,.123f,.005f);
}
}
