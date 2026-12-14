#pragma once
namespace A{
enum {COAT=1,RUBBER,DISC,CASE,GLASS,FABRIC,SKIN,ROAD,IRON,BRICK,PAPER,LIT=20};
const Ink coal(0x18232d,CASE),brass(0xd79638,IRON),rim(0x96aaa9,IRON),black(0x0b151e,RUBBER),cream(0xf6d8a2,COAT),red(0xe72e19,COAT),blue(0x0e8091,COAT),
   jean(0x243b5a,FABRIC),jade(0x12a1a0,FABRIC),scarf(0xf33215,FABRIC),flesh(0xca7741,SKIN),choc(0x361d1e,FABRIC),sun(0xffca02,DISC),night(0x131d25,DISC),warm(0xffcb67,LIT);
constexpr int W=43,H=19;
constexpr float pitch=.117f,cx=(W-1)*.5f,cy=(H-1)*.5f,level=2.046f;
inline bool arrow(int x,int y){
 int d=abs(y-9),u=x-2;
 return (u>=d&&u<=d+5&&d<=8)||(x>=7&&x<=40&&d<=2);
}
inline V bend(V a,V b,float l,float q,V g){
 V d=unit(b-a);float r=max(.0001f,len(b-a)),x=(l*l-q*q+r*r)/(2*r);
 return a+x*d+unit(g-d*dot(d,g))*sqrtf(max(0.f,l*l-x*x));
}
struct Depot:Stage{
 void sign(float f){
   float dt=max(0.f,f-85),vib=sinf(dt*1.18f)*expf(-.154f*dt);
   Basis b=Basis{{-.005f*vib,level+.007f*vib,-.018f*vib}}.roll(-.004f*vib);
   rounded(b,{0,0,-.171f},{5.29f,2.48f,.271f},.068f,coal);
   for(int j:{-1,1}){
     box(b,{0,j*1.173f,-.01f},{5.181f,.093f,.148f},rim);
     box(b,{j*2.57f,0,-.01f},{.104f,2.3f,.148f},rim);
     box(b,{0,j*1.178f,.065f},{5.11f,.028f,.011f},black);
     for(int i=0;i<14;i++)rod(b.at(-2.52f+i*.391f,j*1.17f,.059f),b.at(-2.52f+i*.391f,j*1.17f,.081f),.022f,brass,6);
     for(int i=0;i<8;i++)rod(b.at(j*2.565f,-1.08f+i*.313f,.059f),b.at(j*2.565f,-1.08f+i*.313f,.081f),.022f,coal,6);
     box(b,{j*2.318f,-1.53f,-.16f},{.144f,1.067f,.187f},coal);
     box(b,{j*2.318f,-1.995f,-.16f},{.34f,.093f,.413f},black);
     for(int k=0;k<4;k++)box(b,{j*2.318f,-1.39f-k*.129f,-.059f},{.152f,.051f,.022f},brass);
   }
   for(int j=0;j<H;j++)for(int i=0;i<W;i++){
     bool left=arrow(i,j),right=arrow(W-1-i,j),stuck=(i<16&&abs(j-9)>2)||(i<8);
     float start=30.f+(W-1-i)*.58f+2.68f*randf(i/3,j/3)+1.46f*randf(i,j)+.12f*j;
     float turn=stuck?86.f+.39f*i+.146f*abs(j-9)+1.34f*randf(i,j):start;
     float delay=5.f+2.64f*randf(i+81,j);
     V c=b.at((i-cx)*pitch,(cy-j)*pitch,.005f);
     if(control){
       box(c,{pitch*.921f,pitch*.921f,.013f},f<turn?(left?sun:night):(right?sun:night));
       continue;
     }
     // A common degauss pass goes dark before the second pulse writes a glyph.
     float angle=left?0:pi;
     auto snap=[&](float onset){
       float v=(f-onset)/delay;
       return ease(0.f,1.f,v)+.048f*sinf(max(0.f,v-1)*10)*expf(-3.49f*max(0.f,v-1));
     };
     if(left)angle+=pi*snap(turn);
     if(right)angle+=pi*snap(turn+(left?6.9f:0));
     if(!left&&!right)angle+=.318f*sinf(pi*ease(-1.f,3.f,(f-turn)*.56f));
     V pin=unit(b.x+b.y),perp=unit(cross(b.z,pin)),d=rotate(perp,pin,angle),n=rotate(b.z,pin,angle);
     rod(c-.073f*pin,c+.073f*pin,.0031f,{0x755c41,CASE},5,false);
     V offset=c+perp*.0035f-d*.0035f;
     V e=offset+n*.003f,k=offset-n*.003f;
     int sides=18;
     for(int a=0;a<sides;a++){
       float u=tau*a/sides,v=tau*(a+1)/sides;
       V x=(pin*cosf(u)+d*sinf(u))*.0541f,y=(pin*cosf(v)+d*sinf(v))*.0541f;
       tri(e,e+x,e+y,sun);tri(k,k+x,k+y,night);quad(e+x,e+y,k+y,k+x,black);
     }
   }
 }
 void street(){
   // A lit arcade turns back at the end of the street, visible over the cyclist's shoulder.
   box({-11.84f,3.83f,-1.6f},{.39f,8.63f,16.31f},{0x753c2f,BRICK});
   for(int j=-5;j<=4;j++){
     float z=j*1.65f;
     for(float y:{1.46f,4.36f}){
       box({-11.59f,y,z},{.38f,2.32f,1.43f},coal);
       for(int l:{-1,1})box({-11.39f,y,z+l*.301f},{.071f,2.031f,.526f},{(j+l)%2?0x214553u:0xf9b65bu,GLASS});
       box({-11.351f,y+.467f,z},{.15f,.051f,1.45f},coal);
     }
     box({-11.17f,2.993f,z},{1.19f,.18f,1.70f},blue);
     rod({-10.64f,0,z},{-10.64f,2.94f,z},.067f,coal,9);
     ball({-10.67f,2.765f,z+.47f},V(.117f),warm);
   }
   box({-9.41f,.415f,-.71f},{.49f,.83f,5.34f},coal);
   for(int i=0;i<34;i++){
     V p={-9.43f,.807f,-3.15f+.148f*i};
     oval(p+Y*.166f,X*.231f,Y*(.243f+.31f*randf(i)),Z*.221f,{i%2?0x145443u:0x206350u,FABRIC},9,5);
   }
   for(float x:{-8.06f,-6.43f}){
     rod({x,0,-1.03f},{x,3.75f,-1.03f},.073f,blue);
     box({x,1.07f,-1.03f},{.19f,.526f,.19f},coal);
   }
   box({0,-.078f,1.2f},{48,.156f,5.64f},{0x62626a,ROAD});
   box({0,-.25f,7},{52,.153f,6.19f},{0x535066,ROAD});
   for(int j=-13;j<=13;j++)box({j*.845f,-.088f,3.97f},{.83f,.22f,.25f},coal);
   box({0,4.63f,-4.74f},{33,9.46f,.4f},{0x754137,BRICK});
   for(int j=-6;j<=6;j++){
     float x=j*1.88f;
     box({x,1.831f,-4.42f},{1.47f,2.8f,.31f},coal);
     for(int k=-1;k<=1;k++){
       box({x+k*.441f,1.893f,-4.249f},{.39f,2.493f,.021f},Ink((k+j)%3?0x214553:0xffbe72,GLASS));
     }
     box({x,2.64f,-4.21f},{1.49f,.08f,.031f},coal);
     for(float y:{.432f,3.21f})box({x,y,-4.23f},{1.66f,.135f,.497f},cream);
     for(int g:{-1,1}){
        rod({x+.82f*g,.212f,-4.09f},{x+.82f*g,7.3f,-4.09f},.061f,black);
        box({x+.82f*g,.19f,-4.09f},{.23f,.37f,.24f},coal);
     }
   }
   for(float x:{-5.81f,-3.38f,.14f,3.49f,5.94f}){
     box({x,1.973f,-1.14f},{.146f,4.1f,.168f},blue);
     box({x,.31f,-1.14f},{.26f,.61f,.268f},coal);
     beam({x,2.709f,-1.14f},{x,3.73f,.142f},.075f,.102f,rim);
     box({x,3.73f,-.51f},{.081f,.106f,3.09f},rim);
     rod({x,3.73f,.327f},{x,3.27f,.327f},.014f,coal);
     turn({{x,3.26f,.327f}},{{0,0},{.044f,0},{.076f,-.061f},{.205f,-.142f},{.206f,-.162f},{.021f,-.156f}},blue,18);
     ball({x,3.108f,.327f},V(.087f),warm,16,8);
   }
   box({0,3.841f,-.43f},{25,.086f,3.297f},blue);
   for(int j=-24;j<25;j++)box({j*.41f,3.783f,-.38f},{.027f,.051f,3.24f},cream);
   for(float y:{.27f,.75f})rod({-11.f,y,-1.053f},{11.f,y,-1.053f},.035f,rim);
   for(int i:{-1,1})wire(30,6,[&](float t){return bez({i*2.33f,.86f,-.22f},{i*2.33f,.081f,-.23f},{i*.73f,.063f,-.24f},{i*.09f,.95f,-.35f},t);},.032f,black);
 }
 void bicycle(Basis b,float travel,float f,float press){
   float rotation=-travel/.345f;
   float pedal=rotation*.463f+.832f;
   for(int s:{-1,1}){
    V c=b.at(s*.562f,.347f,0);
    hoop(c,b.x,b.y,.322f,.025f,black,52,9);
    hoop(c,b.x,b.y,.295f,.012f,rim,48,7);
    hoop(c+b.z*.019f,b.x,b.y,.316f,.004f,cream,48,5);
    for(int j=0;j<28;j++){
      float v=j*tau/28+rotation;
      rod(c+b.z*((j%2?1:-1)*.047f),c+b.dir(xy(v))*.299f,.0021f,rim,4,false);
      if(j%7==0)bulb(b,b.inv(c+b.dir(xy(v))*.219f),{.018f,.012f,.006f},warm,7,4);
    }
    rod(c-.079f*b.z,c+.079f*b.z,.037f,coal,12);
    for(int k:{-1,1})rod(c+b.z*k*.053f,c+b.z*k*.094f,.021f,brass,6);
    hoop(c,b.x,b.y,.372f,.018f,red,30,7,s==1?.49f:.16f,s==1?2.63f:3.07f);
   }
   V cr=b.at(-.033f,.352f,0),seat=b.at(-.183f,.854f-.042f*press,0),bar=b.at(.37f,.866f,0);
   V reach=b.at(.516f,1.003f,0);
   rod(cr,seat,.027f,red);rod(cr,b.at(.404f,.693f,0),.032f,red);
   rod(bar,b.at(-.133f,.723f,0),.028f,red);
   rod(bar,b.at(.434f,.614f,0),.037f,cream);
   rod(bar,reach,.022f,coal);
   rod(reach-.245f*b.z,reach+.245f*b.z,.016f,rim);
   for(int j:{-1,1}){
     V wheel=b.at(-.562f,.347f,j*.044f);
     rod(cr,wheel,.014f,red);rod(seat-Y*.104f,wheel,.015f,red);
     rod(b.at(.562f,.347f,j*.05f),b.at(.421f,.697f,0),.022f,red);
     rod(reach+b.z*j*.163f,reach+b.z*j*.26f,.023f,black);
     V end=cr+b.dir(xy(pedal+(j>0?0:pi)))*.166f;
     rod(cr+b.z*j*.072f,end+b.z*j*.089f,.016f,rim);
     box(b,b.inv(end)+V(0,0,j*.143f),{.115f,.035f,.11f},black);
     rod(wheel,b.at(-.66f,.772f,j*.104f),.013f,rim);
   }
   hoop(cr+b.z*.061f,b.x,b.y,.102f,.019f,coal,32,7);
   for(int i:{-1,1})rod(cr+b.z*.062f+Y*i*.099f,b.at(-.562f,.347f+i*.047f,.062f),.009f,black);
   bulb(b,b.inv(seat),{.127f,.044f,.087f},choc,18,9);
   rod(bar+.01f*X,bar+b.x*.091f,.061f,coal,16);rod(bar+b.x*.088f,bar+b.x*.103f,.056f,warm,16);
   rounded(b,{-.66f,.769f,0},{.491f,.056f,.298f},.017f,choc,2);
   rounded(b,{-.66f,.976f,0},{.438f,.36f,.346f},.036f,Ink(0xe8a84a,PAPER),3);
   box(b,{-.66f,.994f,0},{.474f,.064f,.357f},red);
   for(int j:{-1,1})box(b,{-.66f+j*.131f,.98f,0},{.024f,.382f,.369f},choc);
   box(b,{-.662f,1.075f,.176f},{.164f,.07f,.01f},cream);
   courier(b,seat,reach,cr,pedal,f,press);
 }
 void sleeve(V a,V q,V b,V axis,float r0,float r1,float r2,Ink k){
   grid(16,16,[&](float u,float v){
     V d=unit(mix(unit(q-a),unit(b-q),ease(.4f,.6f,v)));
     V x=unit(cross(axis,d)),z=cross(d,x);
     float r=v<.5f?mix(r0,r1,2*v):mix(r1,r2,2*v-1);
     V p=v<.5f?mix(a,q,2*v):mix(q,b,2*v-1);
     return p+(x*cosf(u*tau)+z*sinf(u*tau))*r*(1+.059f*sinf(v*29));
   },k,true);
 }
 Ink inkGlove(){return {0x874023,FABRIC};}
 void courier(Basis b,V seat,V bar,V crank,float pedal,float frame,float press){
   float look=ease(21.f,38.f,frame)*(1-ease(97.f,112.f,frame)),tap=ease(68.f,81.f,frame)*(1-ease(88.f,105.f,frame));
   float run=1-ease(5.f,29.f,frame)+ease(107.f,125.f,frame);
   V hip=seat+Y*(.081f+.062f*run);
   Basis body=Basis{hip}.roll(-.348f-.38f*run-.206f*press+.137f*look-.144f*tap).yaw(.45f*tap);
   grid(31,18,[&](float u,float v){
     float a=u*tau,r=.117f+.062f*sinf(v*2.81f)-.081f*ease(.827f,1,v);
     return body.at(r*cosf(a),-.065f+.575f*v,r*1.12f*sinf(a));
   },jade,true);
   bulb(body,{0,.019f,0},{.144f,.119f,.159f},jean);
   for(int i:{-1,1}){
    V h=body.at(0,.46f,i*.166f),p=bar+b.z*(i*.209f);
    float k=i<0?tap:0;
    V hit={-2.566f,1.55f+.071f*(1-ease(79.f,86.f,frame)),.112f+.168f*(1-ease(81.f,85.f,frame))};
    p=mix(p,hit,k);
    V q=bend(h,p,.334f,.342f,-Y+b.z*(i*.65f));
    sleeve(h,q,mix(q,p,.87f),body.z,.088f,.069f,.047f,jade);
    ball(h,V(.088f),jade);
    rod(mix(q,p,.63f),mix(q,p,.734f),.063f,cream,10);
    Basis glove=Basis{p}.yaw(.49f*k).roll(.34f*k);
    bulb(glove,O,{.054f,.056f,.061f},choc,18,12);
    for(int g=0;g<4;g++){
      float o=(g-1.5f)*.023f;
      bulb(glove,{.042f,.006f,o},{.023f,.042f,.015f},Ink(0x663528,FABRIC),10,8);
      bulb(glove,{.063f,-.009f,o},{.013f,.024f,.014f},choc,8,6);
    }
    bulb(glove,{.008f,.046f,.024f},{.047f,.021f,.023f},Ink(0x723d2b,FABRIC));
    rod(mix(q,p,.812f),p,.041f,choc);
    rod(mix(q,p,.813f),mix(q,p,.877f),.048f,inkGlove());
    V pe=crank+b.dir(xy(pedal+(i>0?0:pi)))*.166f+b.z*(i*.144f);
    float planted=i==-1?ease(20.f,34.f,frame)*(1-ease(99.f,105.f,frame)):0;
    pe=mix(pe,seat+.038f*X-.194f*Z-Y*(seat.y-.003f),planted);
    V ankle=pe-.059f*b.x+Y*.09f;
    V h0=hip+b.z*(i*.091f),j=bend(h0,ankle,.415f,.403f,b.x);
    sleeve(h0,j,ankle,b.z,.093f,.063f,.041f,jean);
    rod(mix(j,ankle,.766f),ankle,.048f,cream);rod(mix(j,ankle,.829f),mix(j,ankle,.887f),.052f,red);
    bulb(b,b.inv(pe)+V(-.017,.069f,0),{.128f,.06f,.062f},choc,16,9);
    rounded(b,b.inv(pe)+V(-.017,.03f,0),{.232f,.031f,.116f},.015f,cream,2);
   }
   V neck=body.at(0,.477f,0);
   rod(neck,neck+.154f*Y,.071f,flesh);
   bulb(body,body.inv(neck),{.136f,.068f,.167f},scarf,20,9);
   grid(24,6,[&](float u,float v){return neck-X*(.096f+.46f*u)+Y*(.012f-.23f*u*(1-run)+.047f*u*sinf(8*u-frame*.31f))+
     (Y+.43f*Z)*(.083f*(v-.5f))+Z*(.013f*sinf(pi*v));},scarf);
   Basis head=Basis{neck+Y*.183f+X*.035f}.yaw(.72f*look).roll(-.1f+.37f*look-.091f*press);
   bulb(head,O,{.138f,.173f,.136f},flesh,24,16);
   bulb(head,{-.074f,.014f,0},{.103f,.152f,.148f},choc,18,11);
   bulb(head,{.131f,-.026f,0},{.052f,.03f,.038f},flesh);
   wire(12,6,[&](float v){
    float q=2*v-1; return head.at(.124f-.028f*q*q,-.084f+.018f*sq(q)+.015f*look,q*.067f);
   },.007f,choc);
   for(int j:{-1,1}){
     grid(12,7,[&](float u,float v){
       float g=tau*u;
       return head.at(.146f-.039f*v+.019f*(1-v)*cosf(g),-.053f+.019f*sinf(v*pi)+.023f*(1-v)*sinf(g),j*(.003f+.094f*v));
     },choc,true);
     bulb(head,{.105f,.038f,j*.093f},{.024f,.015f,.05f},choc);
     bulb(head,{.144f,.028f,.131f*j},{.005f,.006f,.008f},cream,8,5);
     bulb(head,{.009f,-.044f,j*.136f},{.031f,.041f,.02f},flesh);
     rod(head.at(-.03f,.021f,.14f*j),head.at(.126f,.021f,.111f*j),.012f,black);
     bulb(head,{.114f,.013f,.082f*j},{.039f,.052f,.068f},black);
     bulb(head,{.129f,.012f,.089f*j},{.035f,.043f,.067f},{0x315463,GLASS});
     rod(head.at(-.031f,.08f,.148f*j),head.at(.019f,-.116f,.087f*j),.011f,black);
   }
   bulb(head,{-.011f,.099f,0},{.183f,.133f,.182f},red,32,16);
   hoop(head.at(-.012f,.061f,0),head.x,head.z,.178f,.012f,cream,32,6);
   bulb(head,{.123f,.071f,0},{.108f,.012f,.145f},red,18,8);
   for(int j:{-1,1})for(int k=0;k<3;k++)bulb(head,{-.11f+.061f*k,.154f,j*.156f},{.024f,.012f,.009f},black,10,5);
 }
};
struct Stop{
 float x,f;
 V sky(V){return rgb(0x223947);}
 V surface(Pixel a,const Raster& z){
  V p=a.p,n=a.n,c=a.ink.color,r=reflect(a.ray,n);int m=a.ink.mat;
  float key=sat(a.nd)*a.l,v=1-a.nv,hot=p32(sat(dot(r,z.light.z)));
  V light=V(.31,.43,.51)+V(.14,.178,.21)*n.y+V(1.21,.94,.61)*key;
  V back=V(.122,.37,.45)*sat(-n.z-.14f)+V(.68,.24,.07)*sat(n.x+.22f)*.6f;
  if(m==DISC){
   float w=sat(.72f*n.z+.18f*n.y);
   c=c*(V(.42,.41,.36)+V(.78,.88,.77)*w+V(.39,.26,.13)*key);
   c+=V(.16,.238,.26)*sat(n.y)+V(.55,.37,.17)*hot;
   c*=1-.06f*noise(p.x*232,p.y*232);
  }else if(m==LIT)c*=1.46f;
  else if(m==ROAD){
    float nx=noise(p.x*5.4f,p.z*11),grain=noise(p.x*117,p.z*92);
    float seam=min(fabsf(wrap(p.x/1.21f+.5f*floorf(p.z/.671f))),fabsf(wrap(p.z/.671f+.5f)));
    V d=p-V(x,0,.604f);
    float ao=1-.52f*expf(-sq(d.x/.83f)-sq(d.z/.242f));
    c*=V(.41,.531,.621)*ao*(.89f+.055f*nx+.067f*grain-.25f*pulse(seam,.006f,.004f));
    c+=V(.367,.207,.014)*ease(2.47f,.42f,fabsf(p.x))*expf(-sq((p.z-1.01f)*.693f))*(.734f+.259f*nx)*ao;
    c+=V(.31,.195,.078)*key;
  }else if(m==GLASS){
   c=c*(.82f+.27f*noise(p.x*6,p.y*5))+V(.31,.51,.53)*pulse(r.x+.36f,.089f,.06f);
  }else{
   if(m==FABRIC)c*=.96f+.054f*nr((p-X*x)*108);
   if(m==BRICK)c*=.939f+.144f*noise(p.x*1.1f,p.y*6.61f);
   c=c*(light+back);
   if(m==COAT||m==PAPER||m==FABRIC||m==SKIN)c+=a.ink.color*V(.463,.262,.154);
   if(m==COAT||m==IRON||m==CASE)c+=gloss(r)*(m==IRON?.382f:.142f)+V(.94,.65,.31)*hot;
   c+=V(.61,.29,.116)*p4(v)*(p.z>0?.59f:.143f);
  }
  c*=max(.19f,1-1.23f*a.ao);
  return mix(c,V(.072,.178,.216),ease(6.f,19.f,a.d)*.55f);
 }
};
Frame shot(int w,int h,float t){
 float f=t*143,brake=1-ease(0.f,31.f,f),go=max(0.f,(f-105)/38.f);
 float x=-2.99f-2.96f*sq(max(0.f,(30-f)/30.f))+5.67f*sq(go);
 float lean=.281f*brake-.117f*ease(23.f,31.f,f)*(1-ease(31.f,46.f,f));
 float press=ease(14.f,27.f,f)*(1-ease(26.f,38.f,f))+.661f*ease(74.f,84.f,f)*(1-ease(85.f,96.f,f));
 Basis b=Basis{{x,0,.639f}}.yaw(lean);
 Depot s;s.sign(f);s.street();s.bicycle(b,x+2.99f,f,press);
 float close=ease(63.f,81.f,f)*(1-ease(92.f,119.f,f));
 float follow=ease(108.f,147.f,f);
 Camera c;
 V eye={1.03f-1.24f*close+1.f*follow,1.14f+.52f*close,5.88f-4.32f*close};
 V mark={-.831f-1.432f*close+1.014f*follow,1.59f+.013f*close,.07f};
 c.look(eye,mark,69.f+3.01f*close,-.022f*close);
 Sun light={unit({-.46,.69,.77}),{-1,1,0},8.5f,1392,.003f,20};
 Stop dusk{x,f};
 return finish(expose(s,c,light,w,h,dusk,2,.011f),.169f,.171f,.009f,.83f,.78f);
}
}
