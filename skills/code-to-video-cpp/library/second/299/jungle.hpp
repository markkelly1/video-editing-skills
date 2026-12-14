// The river bends behind a single sandstone shelf. Keep a bright clearing on
// the inside of the bend. Use an independent canopy palette by distance.
void rock(V center,V size,V col,float seed,Material mat=STONE,int sides=15){
  s.grid(sides,9,mat,[&](float u,float v){
    float a=tau*u,b=(v-.5f)*pi,h=sn(b),r=sqrt(pos(1-sq(sq(h))));
    float off=1+.13f*sn(3*a+seed)+.063f*sn(5*a+b+seed*3)+.07f*cs(7*a-b);
    V p=V(sn(a)*r*off,h*(.94f+.08f*sn(a*3.0f+seed)*r),cs(a)*r*off)*size+center;
    return Point(p,col,u*size.x*6,v*size.y*3);
  },true);
}
void ledge(){
  Local land(s,bank);
  s.grid(131,58,STONE,[&](float u,float v){
    float a=u*tau,rad=1+.016f*sn(7*a)+.016f*cs(11*a);
    float height=-129+155*min(1.f,v/.81f);
    float r=v>.81f?(1-v)/.19f:(.94f+.055f*sn(v*33+.57f*cs(a*8))+.037f*sn(v*46));
    r*=rad;
    float x=sn(a)*r*71,z=cs(a)*r*134-104;
    height+=.81f*sn(x*.34f+z*.04f)*cs(z*.26f)+1.24f*sn(z*.09f+x*.19f)*S(21,64,abs(x));
    return Point({x,height-26,z},rgb(0x9a6442),x,z);
  },true);
  for(int j=0;j<106;j++){
    float a=tau*noise(j,135),r=1+noise(j,82)*.56f;
    V p={sn(a)*r*77,-12-119*noise(j,4),cs(a)*r*136-104};
    float scale=8+26*noise(j,6);
    rock(p,{scale,.54f*scale,scale},mix(rgb(0x736342),rgb(0x535951),noise(j,7)),j);
  }
  for(int j=0;j<280;j++){
    float a=tau*noise(j,3),r=.78f+.24f*noise(j,7);
    V p={sn(a)*r*71,-1,cs(a)*r*134-104};
    float size=1+7*noise(j,61);
    if(abs(p.x)<25&&p.z>-104&&p.z<15)continue;
    rock(p,{size,size*.38f,size},mix(rgb(0x728130),rgb(0xb09546),noise(j,21)),j,STONE,8);
    float lift=size*(.34f+1.63f*noise(j,57));
    if(j%3==2)s.arc(p,p+Y*lift,p+Y*(1.2f*lift)+X*2,p+Y*(lift*1.3f)+X*6,[](float t){return .35f*(1-t);},rgb(0xa19838),CLOTH,5,3);
  }
  // Mangrove roots curl out from below the lip, with a wet dark band.
  for(int i=0;i<22;i++){
    float x=-35-39*noise(i,83),z=-155+161*noise(i,2);
    V a={x,1,z},b=a+V(-34,2,8),c=b+V(-8,-41,15),d=c+V(14,-33,-13);
    s.arc(a,b,c,d,[&](float t){return (.21f+3.31f*noise(i,93))*(1-.69f*t);},rgb(0x59361e),WOOD,16,6);
  }
}
void leaf(V start,V axis,V side,float wide,float droop,V col,int n=8,Material mat=CLOTH){
  V h=unit(cross(axis,side));
  s.grid(4,n,mat,[&](float u,float t){
    float a=u*2-1,r=sn(pi*t);
    float x=a*wide*r*(.93f+.15f*sn(t*10)+.08f*sn(34*t));
    V p=start+axis*t-Y*(t*t*droop)+side*x+h*(sq(a)*.27f*r*wide);
    V c=col*(.84f+.19f*t+.21f*S(.44f,.03f,abs(a)));
    return Point(p,c,a,t);
  });
}
void fan(V origin,V point,float width,int seed,int count=15){
  V axis=point-origin,side=unit(cross(axis,Z)*.48f+V(.23f,0,1)*len(axis));
  auto line=[&](float t){return origin+axis*t+Y*(len(axis)*.28f*sn(t*pi))+X*(5*sn(f*.049f+seed)*sq(t));};
  s.tube(13,6,WOOD,rgb(0x8d7940),line,[&](float t){return (1.4f-t)*width*.036f;});
  for(int i=1;i<=count;i++)for(float d:{-1.f,1.f}){
    float t=(i+.18f*d)/count,span=width*sqrt(pos(sn(pi*t)))*(.83f+.25f*noise(i,seed));
    V dir=side*d*span+axis*(.23f+.06f*noise(i,24));
    V normal=unit(cross(dir,Z));
    V col=mix(rgb(0x205441),rgb(0x90b23d),noise(i,seed,36)*.8f);
    leaf(line(t),dir,normal,span*.087f+1.1f,span*.51f,col,7);
  }
}
void tree(V foot,float r,float height,int id){
  float d=foot.x<0?-1:1;
  V trunk=foot+V(d*height*.084f, height,0);
  V a=foot,b=foot+Y*height*.47f+X*(r*randpm(id)*1.42f),c=trunk+V(-d*height*.121f,-height*.33f,29);
  auto branch=[&](float t){return cubic(a,b,c,trunk,t);};
  s.tube(16,10,WOOD,rgb(0x4f4437),branch,[&](float t){return r*(.9f+.68f*g(t,.02f,.11f)-.41f*t);});
  for(int k=0;k<4;k++){
    V start=branch(.31f+.16f*k),tip=start+V(height*.36f*randpm(id,k),height*.39f,height*.31f*randpm(id,k,23));
    V end=mix(start,tip,.61f)+Y*(height*.039f),v=start+Y*(.13f*height)+X*(height*.091f*randpm(k,id));
    s.arc(start,v,end,tip,[&](float t){return r*(.52f-.46f*t);},rgb(0x514638),WOOD,10,6);
    for(int i=0;i<12;i++){
      V p=tip+V(randpm(i,k),randpm(i,id)*.5f,randpm(k,i,13))*(height*.16f);
      float rad=height*(.067f+.081f*noise(i,id,17));
      V col=mix(rgb(0x15432f),rgb(0xa8b94b),noise(i,k,id));
      rock(p,V(rad,rad*.53f,rad),col,i,CURTAIN,8);
      if((i&1)==0&&height>240)for(int m=0;m<9;m++){
        float a=tau*m/9+.65f*noise(i,k);
        V edge=V(sn(a),.56f*cs(a),.51f*randpm(m,k,i));
        V pos=p+edge*rad;
        V dir={randpm(i,k,m)*.49f*rad,(.06f+.26f*noise(i,m))*rad,randpm(k,m,i)*.29f*rad};
        leaf(pos-edge*(.17f*rad),dir,unit(cross(dir,Z)),rad*.091f,rad*(.19f+.33f*noise(k,m)),col,4);
      }
    }
  }
}
void copse(){
  for(int j=0;j<24;j++){
    float x=-2050+168*j+noise(j)*164,z=-1540-460*noise(j,16);
    float h=95+noise(j,25)*213;
    rock({x,0,z},{400,h,356},rgb(0x2c603d),j,CURTAIN);
    tree({x,0,z},11+19*noise(j),h+200+166*noise(j,5),j+40);
  }
  for(float d:{-1.f,1.f})for(int j=0;j<8;j++){
    float x=d*(206+147*noise(j,3)+26*j)+56,z=-556-118*j;
    if(d<0&&j<2){x-=319;z-=79;}
    float h=16+noise(j)*48;
    rock({x,-13,z},{193,h,222},rgb(0x455136),j);
    tree({x,0,z},12+16*noise(j),231+250*noise(j,23),j+61);
    for(int i=0;i<18;i++){
      V p=V(x,11,z)+V(randpm(i,j)*141,57*noise(i,j),randpm(i,j,1)*102);
      V q=p+V(randpm(j,i)*64,19+noise(i,43)*57,randpm(i,j,1)*38);
      V col=mix(rgb(0x295344),rgb(0x8fbc38),noise(i,11));
      leaf(p,q-p,unit(cross(q-p,Z)),4+9*noise(i),noise(i,12)*20,col);
    }
  }
  tree({-468,-6,-622},34,438,126);
  tree({-511,0,-720},27,367,121);
  for(int i=0;i<32;i++){
    float x=-456+randpm(i,42)*43,z=-716-101*noise(i,9);
    V root={x,16,z};
    V axis={randpm(i,676)*79,69+74*noise(i,43),randpm(i,78)*66};
    leaf(root,axis,unit(cross(axis,Z)),8+12*noise(i),49*noise(i,3),mix(rgb(0x286647),rgb(0x92b736),noise(i,66)));
  }
  for(int i=0;i<8;i++){
    V root=V(-460,38,-788)+V(51*randpm(i),33*noise(i,16),81*randpm(i,31));
    fan(root,root+V(93*randpm(i,541),63*noise(i,84),32),32,i,12);
  }
  // A leaning trunk and fine drooping lianas frame the clearing from the right.
  s.arc({338,-19,-518},{278,107,-478},{371,263,-492},{53,278,-415},[](float t){return 36-26*t;},rgb(0x483928),WOOD,29,13);
  for(int j=0;j<29;j++){
    float x=102+221*noise(j,1),z=-462+87*randpm(j,2),h=33+127*noise(j,5);
    V origin={x,263+61*noise(j,6),z};
    auto vine=[&](float t){return origin+V(7*sn(6*t+j+.029f*f*t),-h*t,12*sn(12*t+j));};
    s.tube(17,5,WOOD,rgb(0x665a38),vine,[&](float t){return 1.68f*(1-.91f*t);});
    for(int k=1;k<11;k++){
       float d=(k%2)*2-1;
       V p=vine(.087f*k);
       leaf(p,{d*(12+13*noise(k,j)),4,14},Y,4.85f,14,mix(rgb(0x286442),rgb(0x9eb044),noise(k,j,83)),5);
    }
  }
  fan({305,201,-459},{89,184,-478},48,113,26);
  fan({271,242,-497},{134,118,-469},61,133,26);
  fan({279,133,-474},{145,77,-460},40,56,19);
  fan({346,93,-490},{192,47,-429},29,53,18);
  fan({-372,179,-416},{-212,201,-457},37,49,23);
  fan({-411,193,-421},{-327,102,-441},29,38,21);
}
void bed(){
  for(int i=0;i<120;i++){
    float z=-337-713*noise(i,15),x=randpm(i,3)*570,h=22+38*noise(i,33);
    rock({x,-86-h*.91f,z},{1.51f*h,h,h},mix(rgb(0x285251),rgb(0x8c9570),noise(i,64)),i,POOL,12);
  }
  for(float d:{-1.f,1.f})for(int i=0;i<79;i++){
    float z=-170-137*noise(i,3);
    float x=-z*d*(.403f+.19f*noise(i,6))-(d<0?9:0);
    V start={x,.383f*z,z};
    float len=-z*(.08f+.121f*noise(i,131));
    V dir={randpm(i,36)*len*.52f,len-.159f*z,randpm(i,72)*len*.43f};
    V col=mix(rgb(0x164443),rgb(0x9cba4d),noise(i,23)*.81f);
    s.grid(3,14,POOL,[&](float u,float v){
      float a=2*u-1,w=1.3f+noise(i)*3;
      V p=start+dir*v;
      p.x+=.137f*len*v*sn(v*7+i-.053f*f)+w*a*sn(pi*v);p.z+=w*cs(v*pi)*a;
      return Point(p,col*(.9f+.12f*a),a,v);
    });
  }
}
void minnows(){
  for(int i=0;i<11;i++){
    float t=f+randpm(i,33)*6,flight=S(37,61,t);
    float z=-226-103*noise(i,3),x=randpm(i,11)*67-81+1.51f*t+flight*(228+167*noise(i,31));
    if(x>173)continue;
    float y=z*(.065f+.078f*noise(i,6))+sn(i+t*.092f)*2.1f-14*flight;
    float size=1.22f+.65f*noise(i);
    Local group(s,scales(pose({x,y,z},-.17f+.24f*sn(i),0,.068f*sn(i+.18f*t)-.41f*sn(flight*pi)),V(size,size,size)));
    float w=.4f*t+5.21f*i+flight*12;
    V col=mix(rgb(0xffb135),rgb(0xe9ffd1),noise(i,83));
    s.grid(17,18,METAL,[&](float a,float b){
      float u=(b-.5f)*pi;
      V p={4.13f*sn(u),1.41f*sn(a*tau)*cs(u),.84f*cs(a*tau)*cs(u)+.66f*sn(4*b-w)*sq(1-b)};
      V c=mix(col,rgb(0x243c3c),.81f*S(.06f,.36f,p.y)*S(.68f,.11f,p.y)+.49f*S(.48f,1.34f,p.y));
      return Point(p,c,a,b);
    },true);
    s.grid(4,6,SILK,[&](float u,float v){
      float a=2*u-1;
      return Point({-3.44f-v*(1.27f+1.43f*sq(a)),a*(.42f+v*1.18f),(.64f+v*1.06f)*sn(-w-v)},rgb(0xeb8028),a,v);
    });
    s.egg({2.5f,.34f,.65f},{.32f,.32f,.21f},umber,LASH,6,5);
  }
}
void jungle(){
  ledge();copse();bed();minnows();
  // The back-lit edge of the canopy sheds a few lazy particles.
  for(int k=0;k<256;k++){
    float z=-294-488*noise(k,17);
    V p={randpm(k,20)*486+9*sn(.052f*f+k),191-202*frac(noise(k,14)+.0021f*f),z+13*sn(.061f*f+k)};
    if(p.y<=0)continue;
    float r=(.08f+.71f*high(noise(k,18)))*S(0,31,p.y)*S(191,168,p.y);
    s.egg(p,{r,r*.57f,r*.43f},mango,DUST,5,3,pose({},k,.062f*f,.088f*f+k));
  }
}
V dawn(int x,int y){
 V dir=s.cam.f.dir(unit(V((x*s.ss-s.cam.w2)/s.cam.lens,(s.cam.h2-y*s.ss)/s.cam.lens,-1)));
 float beam=g(dir.x,.119f,.23f)*g(dir.y,.21f,.29f);
 return mix(V(.34f,.71f,.68f),V(2.18f,1.31f,.48f),beam)+V(4,3,1.6f)*g(dir.x,.108f,.042f)*g(dir.y,.215f,.042f);
}
V environmental(Surface a,int x,int y){
 V p=a.p,n=a.n;
 float d=len(p),angle=dot(n,unit(s.light.f.p-p));
 if(a.mat==DUST)return V(2.4f,1.12f,.21f)*(.59f+.41f*sn(.24f*f+p.z));
 float sun=.65f+.48f*sn(.063f*p.z+.031f*p.x-.02f*f)*sn(p.x*.091f+p.y*.081f);
 if(a.mat==STONE||a.mat==WOOD||a.mat==POOL){
   float rough=fbm(p.x*.16f+p.z*.063f,p.y*.43f+p.z*.08f);
   if(a.mat==WOOD)rough=fbm((p.x+p.z*.77f)*.36f,p.y*.027f);
   if(a.mat==STONE){
     float moss=S(.28f,.84f,n.y+rough*.19f)*S(10,28,p.y);
     a.c=mix(a.c,rgb(0x768537),moss*.66f);
   }
   a.c*=.83f+.24f*rough;
 }
 V c=s.shade(a,x,y,.72f,.11f,a.mat==METAL?.39f:.031f);
 if(a.mat==METAL||a.mat==SILK)return c+albedo(a.c)*.16f;
 if(a.mat==POOL)return c*(.39f+sun*.29f);
 if(a.mat==CLOTH)c+=albedo(a.c)*V(.42f,.64f,.11f)*(.16f+sun)*sat(-angle);
 if(a.mat==CURTAIN){
   c*=.87f+.32f*fbm(p.x*.11f,p.y*.11f);
 }
 if(p.y<0)return c*.71f;
 float h=S(360,2050,d),ray=g(p.x/d,.106f,.27f)*g(p.y/d,.18f,.36f);
 V haze=mix(V(.066f,.231f,.227f),V(1.31f,.72f,.26f),ray*.84f);
 float fog=.24f*h+.64f*h*h+.17f*S(583,990,d)*g(p.y,0,68);
 c=mix(c*(.48f+.24f*sun),haze,fog);
 return c+V(.6f,.32f,.11f)*ray*S(439,1250,d)*.32f;
}
