#pragma once
namespace flash{
const V plum=rgb(0x2d1226),red=rgb(0xe12830),blue=rgb(0x056681),night=rgb(0x160e2c),sun=rgb(0xffad24),mint=rgb(0x1dfff0);
void glove(Studio&s,V arm,V wrist,V end,V skin,float scale,float sign,bool grip){
 Frame h=lookY(wrist,end,grip?Y:Z);
 Local hand(s,h);float r=scale;
 s.egg({0,3*r,0},{3.8f*r,5*r,1.78f*r},skin,FACE,12,8);
 for(int i=0;i<4;i++){
  float j=i-1.5f, x=r*j*1.63f,e=r*(12.6f-.88f*j*j);
  V a(x,5*r,0),b(x*1.13f,8.5f*r,.32f*r),q(x*(grip?1.2f:1.6f),e,grip?-2*r:1.38f*r);
  s.sweep(a,b,b+Y*r,q,[&](float u){return r*(.97f-.38f*u*u);},skin,FACE,6,6);
  s.egg(q,{.62f*r,.76f*r,.62f*r},skin,FACE,6,4);
 }
 s.sweep({2*r*sign,1*r,0},{5*r*sign,3*r,0},{5*r*sign,4*r,r},{5.2f*r*sign,7.6f*r,r},1.06f*r,skin,FACE,7,6);
}
void head(Studio&s,Frame f,bool top,float t,float blink,V skin){
 Local h(s,f);V hair=top?rgb(0x8d3319):plum;
 s.profile({},-12,14,{{0,1,1,0,5},{.07f,4,5,0,4},{.32f,10,9.8f,0,1},{.62f,11,11},{.9f,8,8},{1,.2f,.2f}},skin,FACE,24,18);
 s.egg({0,5,-2},{11.5f,11.8f,11.9f},hair,HAIR);
 for(int i=0;i<11;i++){
  float a=(i-5)*.31f;
  s.egg({sn(a)*9.8f,9+2*sn(a*4),cs(a)*8},{3.5f,4.4f,3},hair*(1+.06f*sn(i)),HAIR,12,7);
 }
 s.egg({0,15,-6},{8,7,8},hair,HAIR,16,10);
 s.ring({0,11,-4},Y,7,1.6f,brass,GOLD);
 for(int i:{-1,1}){
  s.egg({i*10.1f,-1,0},{2,3.1f,2.6f},skin,FACE,10,6);
  s.egg({i*10.5f,-4,1},{1.8f,2,1.8f},cream,GEM,8,6);
  s.egg({i*4.55f,.23f,9.5f},{3.1f,2.52f*blink+.08f,1.51f},chalk,EYE,12,8);
  s.egg({i*4.5f+(top?-1.f:1.f),.4f,10.48f},{1.63f,2.1f*blink+.08f,.96f},night,IRIS,10,6);
  s.egg({i*4.2f+(top?-.6f:1.5f),.2f+.64f*blink,11.37f},{.5f,.52f*blink,.34f},chalk,GLINT,6,4);
  float by=3.87f+.75f*sn(t*.16f+i);
  s.sweep({1.8f*i,by,10.3f},{5*i*1.f,by+1.6f,10.1f},{7*i*1.f,by+1,9.2f},{8.8f*i,by,7.3f},.67f,hair,LASH,7,6);
  s.egg({6.4f*i,-3.42f,8.17f},{2.4f,1.64f,.85f},mix(skin,red,.37f),FACE,10,6);
 }
 s.egg({0,-2,10.15f},{1.86f,2.13f,2.6f},skin,FACE,16,9);
 s.sweep({-3.2f,-5.34f,9.65f},{-1.2f,-7,10.4f},{2,-7,10.4f},{3.4f,-4.93f,9.65f},.78f,red,LIPS,9,7);
 // feathered headdress, arched away from the supporting wrist
 for(int k=0;k<3;k++){
  float u=k-1;
  V a(-6,13,-4),b(-9+u*6,23,-6),c(-16+u*6,26+u*3,-6+u*4),d(-21+u*9,23+u*3,-5+3*sn(.12f*t+k));
  s.sweep(a,b,c,d,[](float u){return .32f+1.83f*sn(pi*u);},k==1?sun:top?mint:red,SILK,11,7);
 }
}
void poseBody(Studio&s,float t,bool top,V grip){
 float dip=cue(t,{{0,.78},{19,.03f},{38,0},{52,0},{59,.56f},{65,0},{86,.2f},{100,1},{124,.7f},{143,.5f}});
 float air=S(61,95,t),push=S(56,65,t),land=S(90,97,t),bow=S(83,110,t),rise=S(102,124,t);
 float theta=pi*(1-S(55,96,t));
 float scale=top?.90f:1;
 V skin=top?rgb(0xffb484):rgb(0xc9704e),costume=top?blue:red,trim=top?cream:sun;
 Frame f;
 if(top){
  f=pose({},.042f*sn(.136f*t),.02f,theta-.14f*land+.19f*rise);
  V ready=grip-f.dir({17*scale,106*scale,0});
  float flight=lin(62,95,t);
  V lift=ready;
  if(t>=62){
   float off=flight;
   V start;
   start=V(-4,196.6f-9.52f*(1-S(59,65,62)),0)-pose({},.042f*sn(.136f*62),.02f,pi*(1-S(55,96,62))).dir({17*scale,106*scale,0});
   lift=mix(start,V(182,76,-4),off)+Y*(4*off*(1-off)*69);
  }
  if(t>95)lift={182,76-15*sn(pi*S(95,106,t))+8*S(96,117,t),-4};
  f.p=lift;
 }else{
  f=pose({-28-7*bow,90-17*dip-32*bow,0},.1f,.12f*bow,.04f+.26f*bow);
 }
 auto at=[&](float x,float y,float z=0){return f(x*scale,y*scale,z*scale);};
 // Leotards taper through pelvis, waist, ribcage, yoke. Side boning follows the profile.
 vector<Knot> shape={{0,5,6},{.1f,top?15.f:19.f,13},{.22f,top?14.f:18.f,12.6f},{.42f,top?10.f:13.f,10.8f},{.7f,top?15.f:20.f,14,0,2},{.84f,top?18.f:22.f,12},{.94f,17,9},{1,6,6}};
 for(auto& q:shape){q.x*=scale;q.z*=scale;q.dz*=scale;}
 s.profile(f,-10*scale,49*scale,shape,costume,SATIN,32,28);
 for(int k=0;k<6;k++){
  float a=k*tau/6+pi*.5f;
  s.tube(23,6,BRAID,trim,[&](float v){
   float u=.14f+.78f*v;Knot q=curve(shape,u);
   return f((q.x+.18f)*cs(a),scale*(-10+u*59),(q.z+.18f)*sn(a)+q.dz);
  },.62f);
 }
 for(int k=0;k<2;k++){
  float u=.375f+k*.048f;Knot q=curve(shape,u);
  s.tube(32,7,GOLD,trim,[&](float v){return f((q.x+.5f)*cs(v*tau),(-10+u*59)*scale,(q.z+.5f)*sn(v*tau));},1.3f);
 }
 s.egg(at(0,13,11.7f),f.dir({0,0,0})+V(4.7f,4.8f,2),trim,GOLD,14,8,f);
 s.cylinder(at(0,43),at(0,57),6.8f*scale,5.3f*scale,skin,FACE);
 float peek=S(107,132,t);
 Frame hf=f.child(pose({0,60*scale,1},(top?-.42f:.48f)*(1+peek),-.18f*peek-.32f*(1-bow)-.1f*sn(.08f*t),top?.05f:-.22f*bow));
 hf.x*=scale;hf.y*=scale;hf.z*=scale;
 head(s,hf,top,t,1-.96f*(g(t,top?18:26,1.6f)+g(t,49,2.f)+g(t,top?97:87,2.f)),skin);
 for(int k:{-1,1}){
  V sh=at(k*17,40),wr,el,end;
  bool support=k==1;
  if(support){
   float release=S(62,79,t);
   V on=grip+Y*(top?1.19f:-1.19f)+X*(top?4.f:-4.f);
   if(top){
    V open=at(61.f,13+65*rise,8);
    wr=mix(on,open,release);end=wr+mix(-X,unit(wr-sh),release)*11;
   }else{
    V open=sh+unit(V(1,-.22f+.94f*rise,0))*61;
    wr=mix(on,open,S(64,95,t));end=wr+mix(X,unit(wr-sh),S(64,95,t))*12;
   }
  }else{
   float show=S(8,36,t);
   float a=top?-.29f-.25f*show+.84f*rise:.1f+.48f*show-.91f*S(57,94,t)+.78f*rise;
   V target=sh+f.dir({-cs(a),sn(a),.05f})*(scale*(61-6*dip));
   wr=mix(at(-21,-3,9),target,S(-6,29,t));
   end=wr+unit(wr-sh)*10;
  }
  V diff=wr-sh;
  if(len(diff)>65.7f*scale)wr=sh+unit(diff)*(65.7f*scale);
  el=bend(sh,wr,34*scale,32*scale,f.dir({k*.88f,-.48f,-1}));
  float r=top?5.f:7.31f;
  s.egg(sh,{r*1.12f,r*1.14f,r*1.08f},costume,SATIN,14,10);
  s.limb(sh,el,r,skin,FACE);
  s.egg(el,{r*.71f,r*.74f,r*.71f},skin,FACE,12,7);
  s.limb(el,wr,r*.89f,skin,FACE,true);
  s.cylinder(mix(el,wr,.73f),mix(el,wr,.98f),r*.68f,r*.54f,trim,GOLD,16);
  glove(s,el,wr,end,skin,scale,k,support&&t<66);
  // Two independent pointed feet give way to a fixed stance on the mat.
  V hp=at(k*9,0),ank,knee;float upper=46*scale,lower=45*scale;
  V toe;
  if(top){
   float sep=cue(t,{{0,.23f},{14,.41f},{41,1.13f},{54,1.15f},{65,.86f},{80,1.16f},{91,.41f},{99,.22f}});
   float a=k*sep+.21f*(1-land)+.11f*sn(t*.12f)*(1-S(25,44,t));
   V leg=f.dir({sn(a),-cs(a),.02f*k});
   V prev=hp+leg*(upper+lower-.63f);
   float set=k>0?S(87,94,t):S(90,99,t);
   V planted(182+k*25.f,6.4f,-4+3.f*k);
   ank=mix(prev,planted,set);
   V d=ank-hp;
   if(len(d)>upper+lower)ank=hp+unit(d)*(upper+lower-.03f);
   toe=ank+mix(leg,unit(V(k*.66f,-.34f,.72f)),set)*17;
  }else{
   ank={-26+39.f*k,7,k*5.f};
   toe=ank+V(k*10.f,-4,13);
  }
  knee=bend(hp,ank,upper,lower,V(k*.55f,0,1));
  float thigh=top?8.2f:11.38f;
  V tight=top?rgb(0x149ca5):rgb(0x37213c);
  s.limb(hp,knee,thigh,tight,SATIN);
  s.egg(hp,{thigh,thigh,thigh},tight,SATIN,14,9);
  s.egg(knee,{thigh*.68f,thigh*.72f,thigh*.72f},tight,SATIN,14,9);
  s.limb(knee,ank,thigh*.77f,tight,SATIN,true);
  for(int j=0;j<3;j++){
   float q=.48f+.18f*j;
   s.cylinder(mix(knee,ank,q),mix(knee,ank,q+.066f),thigh*(.94f-.64f*q),thigh*(.91f-.64f*q),trim,BRAID,14);
  }
  Frame foot=lookY(ank,toe,top?f.z:Y);
  s.egg(ank,{4.8f,5.1f,5.1f},costume,LACQUER,12,8);
  s.profile(foot,-3,len(toe-ank)+2,{{0,.1f,.1f},{.14f,5.2f,4.4f},{.51f,4.2f,3.8f},{.83f,4.61f,3.3f},{1,.06f,.08f}},costume,LACQUER,16,13);
 }
}
void duo(Studio&s,float f){
 float d=cue(f,{{0,.78},{19,.03f},{38,0},{52,0},{59,.56f},{65,0},{86,.2f},{100,1}});
 V latch(-4,196.6f-17*d,0);
 poseBody(s,f,false,latch);poseBody(s,f,true,latch);
}
void pier(Studio&s,float t){
 // The side return is bent towards the lens, the same projected light strikes both walls.
 for(int k=-1;k<=1;k++){
  float a=-k*.52f;
  Frame panel=pose({k*320.f,209,-104},a);
  if(k)panel.p+=panel.x*(k*124.f);
  Local wall(s,panel);
  float width=k?248:640;
  s.box({0,0,-5},{width,443,10},sea,PANEL);
  for(int sign:{-1,1}){
   float x=sign*(width*.5f-1);
   s.cylinder({x,-220,0},{x,218,0},3,3,brass,GOLD);
   s.box({0,sign*214.f,2},{width,11,7},plum,WOOD);
   for(int j=0;j<(k?9:23);j++){
    float u=(j+.5f)/(k?9:23),xx=(u-.5f)*width;
    s.egg({xx,sign*214.f,6},{3,3,4},(j%3==int(t/6)%3)?sun*2:cream*1.11f,BULB,8,6);
   }
  }
 }
 s.box({0,-17,0},{1600,10,700},plum,WOOD);
 s.box({0,-6,0},{590,12,178},rgb(0x143855),WEAVE);
 for(int k:{-1,1}){
  s.box({k*281.f,.1f,0},{5,.2f,178},red,MATTE);
  s.box({0,.1f,k*82.f},{561,.2f,2},cream,MATTE);
  // deep velvet and globe lights frame the silhouettes
  float x=k*356.f;
  s.grid(70,14,VELVET,red,310,500,[&](float u,float v){
   float a=u*8*pi,f=sn(v*pi);
   return V(x+k*(u*188.f-40*(1-f)),v*512-32,-8+17*sn(a)+7*cs(a*2)+59*f);
  });
  s.cylinder({x,-21,82},{x,501,82},12,11,plum,WOOD);
  for(int j=0;j<=13;j++){
   float y=35*j+6;
   s.ring({x,y,94},Z,10,3,brass,GOLD,16,6);
   s.egg({x,y,95},{8,8,8},cream*(.76f+.88f*(.5f+.5f*sn(t*.24f+j))),BULB,12,8);
  }
  for(int i=0;i<3;i++)
   s.sweep({x,249+8.f*i,85},{x+k*44,180+7.f*i,91},{x+k*96,179+8.f*i,83},{x+k*153,262+8.f*i,56},3.4f,brass,GOLD);
  for(int j=-2;j<=2;j++){
   float xx=x+k*28.f+j*24;
   s.egg({xx,55,152},{12,12,14},rgb(0xffdc74)*1.32f,BULB,12,8);
   s.cylinder({xx,0,152},{xx,52,152},7,10,brass,GOLD);
  }
 }
}
void shoot(Studio&s){
 float t=s.frame,hit=g(t,46.5f,1.08f),after=S(44,48,t)*expf(-pos(t-47)*.0034f);
 // A fixed exposure stores the inverse of the two bodies' projected silhouettes.
 const V source(1068,90,841);
 Studio neg(32,18,1,46,'a');
 if(t>=44&&!s.control){
  neg.shadows(2096,source,{-32,203,-68},1.05f);
  duo(neg,46);neg.raster<true>();
 }
 duo(s,t);pier(s,t);
 V eye(-101+171*s.t,162+30*sn(s.t*pi),890-25*sn(s.t*pi));
 s.eye(eye,{mix(0.f,6.f,s.t),180-7*sn(s.t*pi),-14},1.05f+.084f*(1-S(3,53,t)));
 V key(-320,552,394);
 s.shadows(1200,key,{0,140,0},.83f);
 s.develop([&](Surface q,int x,int y){
  V p=q.p,n=q.n,v=q.view;
  V l=unit(key-p);float nd=dot(n,l);
  float vis=s.visibility(p,1.44f);
  float diffuse=pos(nd*.86f+.14f)*vis;
  float edge=pow4(1-dot(v,n));
  V C=q.c*(V(.35f,.31f,.49f)+V(.93f,.8f,.62f)*diffuse)+V(70,115,131)*edge;
  float gloss=dot(unit(v+l),n);
  float z=dot(unit(v+unit(source-p)),n);
  float ao=1-.54f*s.ao(x,y,6);
  if(q.mat==PANEL){
   float xx=q.u,yy=q.v;
   float tile=min(teeth(xx/32),teeth(yy/32));
   float variation=value(xx*.031f,yy*.031f)*.046f+.023f*randpm(int(xx/32),int(yy/32));
   float open=neg.LS?neg.visibility(p,1):1;
   float power=after*(s.control?0:open);
   float fa=expf(-1.65f*(sq((p.x+40)/380)+sq((p.y-204)/305)));
   float grain=value(xx*.6f,yy*.6f)*.026f;
   V dark=mix(rgb(0x164659),rgb(0x05212d),s.control?0:after);
   V charge=V(39,198,146)+V(132,86,30)*fa;
   C=mix(dark+V(16,51,53)*fa*(1-after*(s.control?0:1)),charge,power*(.72f+.28f*fa));
   C*=1+variation+grain-.19f*S(.022f,.006f,tile)+.10f*g(tile,.023f,.01f);
   float r=len(p-V(-74,205,-104));
   C+=V(7,13,14)*(s.control?1:(1-after))*(.5f+.5f*cs(atan2f(p.y-205,p.x+74)*26+.007f*r));
   C+=chalk*(hit*(.37f+.95f*open));
  }else if(q.mat==BULB||q.mat==GLINT){
   C=q.c*(.7f+.7f*dot(v,n))+sun*spec(gloss,28);
  }else{
   if(q.mat==GOLD||q.mat==GEM||q.mat==LACQUER||q.mat==BRAID){
    V r=refl(-v,n);
    C+=q.c*(.64f*spec(gloss,25)+.52f*g(r.y,.28f,.17f)+.47f*spec(z,40))+chalk*spec(gloss,84)*1.64f;
   }else if(q.mat==SATIN){
    float dotline=teeth(q.u*.28f+.5f*floorf(q.v*.21f));
    C+=cream*(.37f*spec(gloss,24)+.58f*spec(z,62)+.65f*feather(sq(dotline)+sq(teeth(q.v*.21f))-.033f,.024f)*pos(nd));
   }else if(q.mat==WEAVE){
    float xx=p.x,zz=p.z;
    C+=q.c*(.04f*sn(xx*6)+.04f*sn(zz*4));
    float r=len(V(xx/297,zz/88,0));
    C=mix(C,brass*.78f,.69f*g(r,.87f,.012f));
    C*=1-.62f*g(zz,0,26)*max(g(xx,-18,71),g(xx,182,54)*S(82,96,t));
   }else if(q.mat==VELVET){
    C*=.68f+.17f*sn(q.u*.52f);
    C+=red*.23f*pow4(1-abs(nd));
   }else if(q.mat==FACE)C+=peach*(.22f*spec(gloss,17)+.17f*edge);
   else C+=cream*spec(gloss,30)*.095f;
   C*=ao;
   C+=V(56,204,128)*(s.control?0:after)*(.53f*edge+.19f*pos(-n.z));
   C+=hit*(V(131,154,146)*(.33f+pos(dot(n,unit(source-p))))+C*.43f);
  }
  return C;
 });
 s.finish(.36f,.24f,2.6f,898,10);
}
}
