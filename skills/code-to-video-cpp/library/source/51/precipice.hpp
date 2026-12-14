#pragma once
namespace precipice {
using namespace cast;
const V sun=rgb(0xffd194), rust=rgb(0xb85836), chalk=rgb(0xf1c687), slate=rgb(0x314052), sky=rgb(0x75bac3), teal=rgb(0x17767c);
const V node(0,2.82f,6.72f);
const float shrink=.34f,gap=1.03f;
void runner(Stage&s,float t){
    // A compressed takeoff, a long suspended stride and two ankle recoveries.
    const float u=lin(25,59,t),arc=4*u*(1-u),recover=S(66,96,t),rock=sin((t-60)*.176f)*S(61,67,t)*S(126,73,t);
    float x=t<25?-1.399f-.216f*(1-S(-4,26,t)):t<59?mix(-1.399f,1.248f,u):1.248f+.31f*S(59,69,t)-.14f*S(70,82,t)+.17f*S(89,115,t)+.09f*rock;
    float crouch=.285f*g(t,16,6),lower=.33f*g(t,63,6);
    V root(x,.915f-crouch-lower+arc*.63f-.034f*rock,0);
    Look m;m.female=1;m.loose=.44f;m.sleeve=1;m.hair=rgb(0x42222a);m.shirt=rgb(0xec4025);
    m.trousers=rgb(0x233150);m.boots=rgb(0x371f27);m.skin=rgb(0xd8875c);m.raise=.24f+.66f*g(t,78,7);
    m.blink=g(t,61,1.8f)+g(t,105,1.4f);m.mouth=.37f+.5f*g(t,69,9)-.35f*S(114,129,t);m.smile=S(113,134,t);
    float a=1.25f-.84f*S(60,87,t)+.18f*rock-.44f*S(111,132,t);
    float lean=.26f+.46f*g(t,14,10)+.38f*g(t,64,9)-.31f*S(70,90,t)+.26f*rock;
    Frame pelvis=pose(root,a),coat=pelvis.child(pose({},-.25f*sn(pi*u),lean,.41f*rock));
    body(s,coat,m);
    Frame skull=coat.child(pose({0,.713f,.025f},-.22f-.64f*window(67,83,103,124,t)-.27f*recover,
                                      -.51f*lean+.13f+.35f*window(66,80,101,112,t),-.18f*rock));
    head(s,skull,m);
    {
        Local l(s,skull);
        // A short bob lifted by the jump and two flying locks.
        for(int j=-7;j<=7;j++){
           float a=j*.286f;
           V p(.092f*sn(a),.063f,-.099f*cs(a));
           V q(.12f*sn(a),-.103f+.052f*arc,-.135f*cs(a)-.066f*arc);
           s.tube(11,6,HAIR,m.hair*(.92f+.23f*noise(j)),[&](float v){
              return mix(p,q,v)+V(.021f*sn(a),.011f*cs(4*v-t*.31f),-.034f*cs(a))*sn(pi*v);
           },[&](float v){return .022f*(1-.43f*v);});
        }
        s.ring({0,.074f,-.011f},X*.101f,Z*.118f,.015f,sun,CLOTH,27);
        for(float d:{-1.f,1.f}){
           V p(.045f*d,.084f,.098f);
           s.egg(p,{.038f,.03f,.012f},slate,GLASS,14,7,pose({},d*.28f));
           s.ring(p,X*.036f-Z*(.01f*d),Y*.03f,.006f,chalk,METAL,24,5);
        }
    }
    {
        Local jacket(s,coat);
        s.ring({0,.057f,.007f},X*.159f,Z*.122f,.026f,m.boots,CLOTH);
        s.box({0,.057f,.146f},{.075f,.041f,.013f},brass,METAL);
        s.tube(20,5,METAL,chalk,[&](float u){return V(0,.091f+.388f*u,.131f+.045f*g(u,.69f,.28f)-.022f*pow8(u));},.004f);
        s.ring({0,.545f,.009f},X*.087f,Z*.071f,.037f,sun*1.18f,SILK);
    }
    // The free silk reacts after the body. Rounded selvedges take a separate glint.
    for(int i=0;i<2;i++){
      auto scarf=[&](float u,float v){
           float q=t*.207f-u*6+i*1.7f;
           float f=.24f+.58f*window(8,32,62,104,t);
           return coat(0,.559f,-.059f)+V(-f*u,.077f*sn(q)*u-u*u*(.544f-.6f*arc-.11f*i)+.099f*u+.034f*cs(14*v)*u,
                   (i-.5f)*.16f*u+.05f*u*sn(q*1.3f))+V(.012f*cs(5*u),.086f,.048f)*(v-.5f);
      };
      s.grid(29,5,SILK,i?sun:rgb(0xfba91d),1,1,scarf);
      s.tube(34,5,SILK,ivory,[&](float u){return scarf(u,.03f);},.006f);
    }
    for(float d:{-1.f,1.f}){
       V socket=pelvis(.095f*d,0,0);
       float airborne=d>0?lin(17,74,t):lin(25,59,t);
       float f=sq(sn(airborne*pi)),r=d<0?1.f:-1.f;
       float place=d<0?1.355f:1.694f;
       V take(d<0?-1.326f:-1.83f,.09f,-.12f*d);
       V land(place,.09f,-.12f*d);
       V foot=mix(take,land,airborne);
       foot.x+=f*(r*.54f+.09f);
       if(d>0)foot.y+=.172f*g(t,62,5);
       foot.y+=f*(d<0?.96f:1.18f);
       if(t>74&&d>0){
           float lift=window(74,85,89,113,t);
           foot+=V(.23f*lift,.49f*lift,.076f*lift);
       }
       if(t>76&&d<0){
           float step=window(91,98,101,110,t);
           foot+=V(-.076f*step,.11f*step,.143f*S(91,110,t));
       }
       foot=limit(socket,foot,.8975f);
       leg(s,m,socket,foot,pelvis.dir({d*.17f,.09f,1}));
       auto sole=pose(foot,1.34f-.5f*recover+d*.15f,f*(d<0?-.13f:1.1f));
       shoe(s,sole,m.boots,sun*.72f);
       rod(s,foot,foot+unit(socket-foot)*.109f,.052f,.055f,m.boots,PAINT);
       V sh=coat(.178f*d,.469f,0);
       V swing=unit(V(.84f*d,-.53f+.29f*sn(pi*u),-.32f*d));
       V pre=unit(V(-.27f,-.68f,-.36f*d));swing=mix(pre,swing,S(11,29,t));
       V wobble=unit(coat.x*(d*.91f)+Y*(.24f+.76f*sn(t*.24f+d))+Z*(.41f*cs(.12f*t+d)));
       swing=mix(swing,wobble,S(49,72,t));
       swing=mix(swing,V(.28f*d,-.84f,.1f),S(95,124,t));
       V wrist=arm(s,m,sh,sh+unit(swing)*(.439f+.128f*S(43,75,t)),unit(V(-.79f,-.49f,-.15f*d)));
       palm(s,wrist,swing+Y*(.47f*sn(t*.173f)*S(51,77,t)),Z,d,m,.44f-.31f*recover,.84f);
    }
}
void facade(Stage&s,float width,float h,V tint,int rows,int cols,bool detailed){
    // The parapet is local Y zero. Return mouldings catch the shallow key.
    s.box({0,-.5f*h,detailed?-.043f:-.38f},{width,h,detailed?.071f:.72f},tint,BRICK);
    float cw=width/cols,rh=h/rows;
    for(int j=0;j<rows;j++){
       float y=-(j+.56f)*rh;
       for(int i=0;i<cols;i++){
          V p((i+.5f)*cw-width*.5f,y,0);float w=cw*.51f,hh=rh*.55f;
          V pane=noise(i,j)<.13f?sun*1.1f:slate*(.74f+.56f*noise(j,i));
          s.box(p,{w,hh,.042f},pane,GLASS);
          if(detailed){
             s.box(p+Y*(.52f*hh),{w*1.19f,.066f,.127f},chalk,BRICK);
             s.box(p+Z*.028f,{.023f,hh,.039f},tint*.8f,BRICK);
             s.box(p+Z*.029f,{w,.032f,.038f},chalk*.85f,BRICK);
             s.box(p-Y*(.52f*hh),{w*1.14f,.057f,.159f},chalk*.85f,BRICK);
             if(i==1&&j<4){
               V q=p-Y*(hh*.5f)+Z*.19f;
               s.box(q,{w*1.57f,.042f,.31f},slate,STEEL);
               s.stick(q+V(-.32f,.23f,.139f),q+V(.32f,.23f,.139f),.018f,slate,STEEL);
               for(int k=-3;k<=3;k++)s.stick(q+V(k*.098f,0,.14f),q+V(k*.098f,.25f,.14f),.012f,ink,STEEL,5);
             }
          }
       }
       if(detailed)s.box({0,-rh*j-.188f,.011f},{width,.056f,.085f},tint*1.34f,BRICK);
    }
    for(int i=0;i<3;i++)s.box({0,-.032f-i*.059f,.02f*(2-i)},{width,.048f,.121f-.026f*i},i==1?rust:chalk,BRICK);
}
void miniature(Stage&s){
    V base=node*(1-shrink);Local model(s,{base,X*shrink,Y*shrink,Z*shrink});
    for(float d:{-1.f,1.f}){
       float centre=d*(gap+1.92f);
       {Local l(s,pose({centre,-.08f,.731f}));facade(s,3.84f,3.12f,d<0?rust:rgb(0xac5140),3,5,true);}
       // Return wall is only as thick as the model.
       {Local l(s,pose({d*gap,-.08f,-.92f},-d*pi*.5f));facade(s,3.13f,3.12f,rust,3,4,true);}
       for(int j=0;j<3;j++)s.stick({d*(1.14f+j*1.66f),-.14f,.625f},{d*(1.14f+j*1.66f),-3.12f,-.75f},.077f,sun,WOOD,6);
    }
    // A painted road climbs the back of the model street.
    s.box({0,-1.77f,-1.09f},{2.10f,.12f,3.96f},slate*.67f,ROAD,pose({},0,.29f));
    // Road and timber apron.
    s.box({0,-3.26f,-1.27f},{9.8f,.15f,4.52f},slate,ROAD);
    s.box({0,-3.43f,-1.27f},{9.8f,.22f,4.58f},rust,WOOD);
    for(int i=-4;i<4;i++)s.box({0,-1.698f-.135f*i,i*.45f-1.09f},{.018f,.01f,.221f},chalk,PAINT,pose({},0,.29f));
    for(int i=0;i<6;i++){
        V p((i%2?.4f:-.39f),-2.122f+i*.186f,.54f-i*.62f);
        s.box(p,{.206f,.124f,.344f},i%3?sun:teal,PAINT);
        s.box(p+Y*.082f,{.174f,.08f,.196f},slate,GLASS);
        s.box(p+Y*.127f,{.182f,.019f,.163f},i%3?sun:teal,PAINT);
        for(float d:{-1.f,1.f}){
           s.bead(p+V(.061f*d,.007f,.175f),.018f,i%2?V(445,348,139):V(226,45,16),LAMP,7);
           for(float e:{-1.f,1.f})s.bead(p+V(.099f*d,-.053f,.104f*e),.041f,ink,RUBBER,7);
        }
    }
    for(float d:{-1.f,1.f}){
       V p(4.31f*d,-3.46f,-1.29f);
       for(float e:{-1.f,1.f}){
         s.box(p+V(0,-2.90f,e*1.50f),{.282f,5.98f,.25f},chalk,WOOD,pose({},0,-e*.26f));
         s.stick(p-X*2.33f*d,p+V(0,-2.24f,1.12f),.096f,rust,WOOD,7);
       }
       s.box(p+V(0,-1.28f,0),{.24f,.24f,2.66f},chalk,WOOD);
       s.box(p+V(0,-.23f,0),{.27f,.24f,3.75f},chalk,WOOD);
    }
    s.box({0,-5.23f,-.14f},{8.74f,.18f,.21f},rust,WOOD);
    s.stick({-4.31f,-3.61f,-.58f},{4.31f,-6.41f,.15f},.088f,chalk,WOOD,6);
    s.stick({4.31f,-3.61f,-.57f},{-4.31f,-6.41f,.15f},.088f,chalk,WOOD,6);
    for(int i=-1;i<=1;i++)s.tube(34,5,STEEL,ink,[&](float u){return V(2*gap*(u-.5f),-1.23f-i*.32f-.271f*sn(pi*u),.24f+i*.44f);},.011f);
}
void set(Stage&s){
    for(float d:{-1.f,1.f}){
       V roof(d*(gap+1.92f),-.041f,-.89f);
       s.box(roof,{3.84f,.082f,3.20f},chalk,SOIL);
       for(int i=0;i<14;i++)
          s.box(roof+V(0,.04f,-1.44f+i*.228f),{3.83f,.018f,.224f},slate*(1.19f+.18f*noise(i)),ROAD);
       for(int i=0;i<8;i++)s.box(roof+V(-1.68f+i*.48f,.033f,1.56f),{.469f,.094f,.16f},chalk,BRICK);
       for(int i=0;i<6;i++)s.box(roof+V(-1.85f*d,.025f,-1.36f+i*.477f),{.142f,.089f,.46f},chalk,BRICK);
       for(float side:{-1.f,1.f}){
         s.box(roof+V(side*1.4f,-.79f,.93f),{.12f,1.54f,.117f},sun*.79f,WOOD);
         s.box(roof+V(side*1.4f,-.79f,-.89f),{.12f,1.54f,.117f},sun*.79f,WOOD);
         s.stick(roof+X*(side*1.45f)+Z*.91f,roof-X*(side*1.45f)+V(0,-1.44f,.91f),.048f,slate,STEEL);
       }
       for(int i=0;i<3;i++){
          V p(d*(2.64f+.68f*i),0,-1.56f);
          rod(s,p,p+Y*(.45f+.23f*i),.143f,.148f,teal,STEEL);
          s.ring(p+Y*(.45f+.23f*i),X*.153f,Z*.155f,.033f,rust,METAL,19);
          s.egg(p+Y*(.47f+.23f*i),{.133f,.024f,.133f},ink,MATTE,12,5);
       }
       for(int j=0;j<2;j++)s.stick({3.19f*d,0,-.65f-j*.23f},{3.19f*d,.61f,-.65f-j*.23f},.026f,slate,METAL);
    }
    s.grid(8,8,FLOOR,V(80,65,61),1,1,[&](float u,float v){return V(31*u-15.5f,-1.585f,13*v-7);});
    for(int i=-16;i<=16;i++)s.box({i*.608f,-1.57f,-.5f},{.59f,.021f,13},slate*(.83f+.28f*noise(i)),FLOOR);
    for(int j=0;j<2;j++)for(int i=-10;i<=10;i++){
       float x=i*1.25f+(j?.62f:0),z=-10.6f+j*5.5f-noise(i,j)*.9f;
       float h=1.48f+noise(i,j*8+9)*1.75f-(j?.81f:0);
       V tint=mix(rust,slate,noise(10,i));
       Local l(s,pose({x,h-1.62f,z}));facade(s,1.22f,h,tint,6,4,false);
       if(i%2==0)s.box({.18f,.19f,-.23f},{.44f,.41f,.28f},tint,BRICK);
       if(i%3==0)s.stick({-.29f,0,-.11f},{-.29f,.68f,-.11f},.012f,slate,STEEL,5);
    }
    // Sunset projected on a distant cyc. A fresnel on a boom clears the sightline.
    for(int i=0;i<2;i++){
       V base(i?5.5f:-6.9f,-1.56f,.11f);
       V p=base+Y*3.32f,dir=unit(V(-base.x,-1.59f,.18f));
       for(int n=0;n<3;n++)s.stick(base+wave(n*tau/3)*.63f,base+Y*.92f,.043f,slate,STEEL);
       s.stick(base+Y*.42f,p,.052f,slate,STEEL);
       rod(s,p-dir*.37f,p+dir*.16f,.24f,.33f,slate,PAINT);
       rod(s,p+dir*.17f,p+dir*.21f,.28f,.28f,sun*1.81f,LAMP);
       for(float d:{-1.f,1.f}){
          s.box(p+Y*(.331f*d)+dir*.30f,{.37f,.02f,.41f},ink,STEEL,pose({},0,0,d*.19f));
          s.box(p+Z*(.331f*d)+dir*.30f,{.37f,.41f,.02f},ink,STEEL,pose({},d*.19f));
       }
    }
    // Water tower, riveted bands and opposing braces.
    for(float d:{-1.f,1.f}){
       V p(4.16f*d,1.05f+(d>0?.52f:0),-4.63f);
       for(float e:{-1.f,1.f}){
          s.stick(p+V(e*.29f,-1,0),p+V(e*.29f,0,0),.037f,slate,STEEL);
          s.stick(p+V(e*.29f,-.77f,0),p+V(-e*.29f,0,0),.02f,slate,STEEL);
       }
       rod(s,p,p+Y*.87f,.44f,.449f,rust,WOOD,27);
       for(int i=0;i<4;i++)s.ring(p+Y*(.045f+.24f*i),X*.447f,Z*.447f,.018f,slate,STEEL,29,6);
       rod(s,p+Y*.869f,p+Y*1.17f,.506f,.031f,teal,STEEL,29);
    }
    for(int n=0;n<2;n++){
       V p(-4.4f+n*12.4f,-1.56f,-3.24f);
       for(float d:{-1.f,1.f})
          s.stick(p+X*(.15f*d),p+V(.15f*d,7,0),.034f,chalk,STEEL);
       for(int i=0;i<12;i++){
          float d=i%2?1.f:-1.f;
          s.stick(p+V(.15f*d,i*.54f,0),p+V(-.15f*d,(i+1)*.54f,0),.025f,slate,STEEL);
       }
    }
}
void shot(Stage&s){
    float t=s.t,expose=S(77,135,t);
    V eye=node+V(3.27f*expose,-.58f*expose,2.61f*expose);
    s.cam=View(s.W,s.H,eye,mix(V(0,.712f+.13f*g(t,42,18),0),V(.51f,.322f,.84f),expose),.961f-.22f*expose);
    s.shadows(1312,{-2,6,5.5f},{0,.34f,.27f},.88f);
    s.grid(2,2,SKY,sky,1,1,[&](float u,float v){return V(92*u-46,40*v-22,-22);});
    set(s);runner(s,t);if(!s.control)miniature(s);
    Lights l;l.key=unit(V(-2,6,5.5f));l.direct={.95f,.70f,.54f};l.fill={.415f,.476f,.576f};l.rim={.64f,.73f,.65f};
    s.def=sky;
    s.develop([&](Surface a,int,int){
       V p=a.p;float z=p.z;
       if(a.mat==SKY){
          float c=fbm(p.x*.31f,p.y*1.13f);
          V color=mix(V(255,212,157),sky,S(-1.4f,6,p.y+c*2));
          return color+ivory*(.37f*S(.07f,.31f,c));
       }
       if(a.mat==BRICK){
          float x=p.x+p.z,y=p.y;
          float k=z>3?.34f:1;
          float row=y/(.062f*k),col=x/(.135f*k)+.5f*(int(floorf(row))&1);
          float mortar=1-S(.022f,.11f,min(frac(row),frac(col)*1.6f));
          a.c*=.95f+.14f*randpm(floorf(col),floorf(row))+.178f*mortar;
       }
       if(a.mat==WOOD)a.c*=.93f+.19f*value(p.x*16,p.y*86);
       if(a.mat==GLASS){
          a.c+=V(82,107,116)*S(.13f,.77f,abs(a.n.x))*.38f;
       }
       float vis=s.visibility(p+a.n*.006f,.007f);
       V c=l.shade(a,vis);
       if(a.mat==FACE || a.mat==SILK)c+=a.c*(.266f*sat(.43f+.57f*a.n.x));
       if(z<-2.5f&&a.mat!=FLOOR){
          float haze=.246f+.522f*S(-3,-12,z);
          c=mix(c,V(192,185,163)+V(79,26,-16)*g(p.x,-3,3),haze);
          c*=.67f+.33f*S(-1.2f,.92f,p.y);
       }
       if(a.mat==FLOOR)c*=.67f;
       if(z>3.8f&&a.mat==BRICK)c*=.83f+.13f*S(.68f,1.82f,p.y);
       if(a.mat==ROAD&&z<1)c*=.73f+.27f*S(.6f,2.7f,abs(p.x))+.27f*g(p.x,-.1f,1.f);
       if(z>3.4f&&a.mat==ROAD)c*=1.16f;
       return c+V(4,3,8);
    });
    contact(s,.43f,.01f);
    print(s,.104f,.31f,4,.033f);
}
}

