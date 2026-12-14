#pragma once
// A single vermilion route out to each extremity and back across the joints.
struct Vault{
 Canvas &p;float f;
 V ink=rgb(0xd72a16),rust=rgb(0x8f140d),fog=rgb(0xfff5dc),jade=rgb(0x167777),coal=rgb(0x132c37);
 Vault(Canvas &p,float t):p(p),f(t*143){}
 static float curve(float t,initializer_list<pair<float,float>> nodes){
  auto start=nodes.begin(),end=nodes.end();
  if(t<=start->first)return start->second;
  for(auto i=start;i+1<end;i++){
   auto b=i+1;if(t>b->first)continue;
   auto a=i==start?i:i-1,c=b+1==end?b:b+1;
   float dt=b->first-i->first,u=(t-i->first)/dt;
   float v=dt*(b->second-a->second)/(b->first-a->first),w=dt*(c->second-i->second)/(c->first-i->first);
   return mix(i->second,b->second,smooth(u))+u*(1-u)*((1-u)*v-u*w);
  }
  return (end-1)->second;
 }
 static V polar(float t){return {cosf(t),sinf(t),0};}
 struct Pole{
  float a,b;V tip;
  V operator()(float u)const{
   float h=b*u*.5f,r=4.63f*u*(fabsf(h)<1e-4f?1:sinf(h)/h);
   return tip+polar(PI*.5f+a-.5f*b+h)*r;
  }
 };
 static Pole pole(float t){
  float y=1.983f+.073f*cosf(.491f*t),a=curve(t,{{0,1.75},{13,1.49},{23,1.285},{28,1.077f},{43,.72f},{59,.408f},{73,.149f},{82,-.038f},{90,.007f},{107,.341f},{132,1.47f},{143,1.535f}});
  float b=2.10f*sq(sinf(PI*sat((t-28)/53)));
  V tip={0,.026f,.12f};
  if(t<28){
   float h=mix(y,.026f+4.63f*cosf(a),ease(17,28,t));
   tip.y=max(.026f,h-4.63f*cosf(a));
   tip.x=(t-28)*.207f+4.63f*(sinf(a)-sinf(1.077f));
  }
  return {a,b,tip};
 }
 struct Torso{V hip,shoulder,up,front,side;};
 static Torso body(float t){
  float angle=curve(t,{{0,-1.78f},{28,-1.7f},{42,-1.35f},{53,-.55f},{65,1.12f},{73,1.46f},{79,.82f},{84,.25f},{93,-.25f},{110,-.22f},{130,.31f},{143,.27f}});
  V up=-polar(angle),front={up.y,-up.x,0};
  float twist=PI*(ease(69,86,t)-ease(99,135,t));
  V side=around(Z,up,twist);front=around(front,up,twist);
  auto held=[](float t){
   float a=curve(t,{{0,-1.01f},{15,-1.13f},{28,-1.64f},{44,-1.28f},{55,-1.82f},{65,-2.28f},{72,-2.87f},{77,-3.92f},{82,-4.98f}});
   V h=pole(t)(1),o=h+(.60f-.064f*pulse(77,4,t))*polar(a);o.z=0;
   if(t<28){
    V runner={h.x+.162f+.056f*cosf(t*.45f),1.498f+.058f*cosf(.93f*t-.71f),0};
    o=mix(runner,o,ease(17,28,t));
   }
   return o;
  };
  V shoulder=held(t);
  if(t>82){
   float u=t-82;
   shoulder=held(82)+V(u*.079f,.034f*u-.00233f*u*u,0);
   if(t>133){
    shoulder.y=curve(t,{{133,held(82).y+.034f*51-.00233f*51*51},{135,.635f},{137,.616f},{140,.777f},{143,.791f}});
    shoulder.x-=.061f*sq(t-133)/12;
   }
  }
  return {shoulder-up*.549f,shoulder,up,front,side};
 }
 static V ankle(float t,float s,Torso B){
  V hip=B.hip+B.side*s*.103f;
  float last=s>0?28:21.2f;
  float n=floorf((t-last)/13.6f+.222f),a=n*13.6f+last;
  V at=body(a).hip,bt=body(a+13.6f).hip;
  float u=ease(a+3.12f,a+10.57f,t);
  V running={mix(at.x,bt.x,u),.084f+bell(u)*.456f,.104f*s};
  float angle=curve(t,{{14,-1.65f},{28,s>0?-1.91f:-.84f},{36,s>0?-2.25f:-.38f},{49,s>0?-.73f:.87f},{61,s>0?1.18f:1.43f},{72,1.32f},{76,.90f},{79,s>0?-.616f:.68f},{82,s>0?-.18f:.47f},{87,s>0?-.32f:-.27f},{98,-.7f},{107,-.54f},{130,.23f},{138,.91f},{143,.88f}});
  float dist=curve(t,{{21,.72f},{34,s>0?.931f:.68f},{55,.819f},{72,.951f},{82,.946f},{97,.732f},{105,.811f},{124,.924f},{143,.657f}});
  V airborne=hip+polar(angle+s*.149f*pulse(111,18,t))*dist+B.side*s*.041f;
  float r=s>0?ease(28,35,t):ease(24,31,t);
  V target=mix(running,airborne,r);
  V delta=target-hip;float d=len(delta);
  if(d>.951f&&t<32){
   float x=sqrtf(max(0.f,sq(.951f)-sq(delta.y)-sq(delta.z)));
   target.x=hip.x+copysignf(x,delta.x);
  }
  return target;
 }
 static V wrist(float t,float s,Torso B){
  if(s>0&&t<=82)return pole(t)(1);
  if(s<0&&t<=65)return pole(t)(.911f+.042f*ease(43,56,t));
  float rel=s>0?82:65,u=t-rel;
  float a=curve(t,{{65,-.16f},{77,-1.54f},{82,-1.98f},{90,-2.78f},{98,-3.51f},{104,-4.09f},{112,-4.75f},{126,-3.92f},{139,-3.35f},{143,-3.79f}});
  V launch=pole(rel)(s>0?1:.953f)-body(rel).shoulder;
  V free=B.side*.245f*s+.604f*polar(a+.16f*s);
  return B.shoulder+mix(launch,free,ease(0,12,u));
 }
 struct Touch{V x;float width;};
 vector<Touch> path;
 void visit(V a,float r=1){
  if(p.control)return;
  path.push_back({a,.0094f*r});
 }
 template<class Fn>void spiral(int n,Fn fn,float r=1){
  for(int i=0;i<=n;i++){float u=float(i)/n;visit(fn(u),r*(.53f+.75f*bell(u)));}
 }
 void ring(V o,V a,V b,float w,float first=0,float turns=1){
  if(p.control){p.stroke(26,[&](float t){return o+a*cosf(t*TAU)+b*sinf(t*TAU);},.0057f*w,ink);return;}
  spiral(int(30*turns),[&](float t){return o+a*cosf(first+t*TAU*turns)+b*sinf(first+t*TAU*turns);},w);
 }
 void bone(V a,V b,float r0,float r1,float bulge,bool out,float how,int extra=1){
  V u=unit(b-a),right=unit(cross(u,p.eye-(a+b)*.5f)),near=unit(cross(right,u));
  int count=48;
  if(p.control&&!out)return;
  for(int i=0;i<=count;i++){
   float t=float(i)/count;if(!out)t=1-t;
   float muscle=t+.114f*bell(t);
   float r=mix(r0,r1,t)+bulge*sq(bell(muscle))*(1.29f-.67f*t);
   if(!out)r+=.134f*bulge*sinf(8*t+2);
   V o=mix(a,b,t);
   if(p.control){
    if(i%8==0)ring(o,r*right,r*near*.95f,how);
    continue;
   }
   float phi=out?.043f:PI-.087f;
   phi+=.36f*sinf(PI*t*1.79f+.13f);
   if(out&&extra>0)phi+=TAU*ease(.0f,.36f,t);
   if(!out&&extra>1)phi-=TAU*ease(.45f,.99f,t);
   V x=o+r*(right*cosf(phi)+near*sinf(phi)*.93f);
   float taper=.26f+1.03f*sq(sinf(PI*(t+.12f)))+.26f*sq(cosf(3.8f*t));
   visit(x,how*taper*(out?1.f:.64f));
  }
 }
 void leg(float s,Torso B){
  V hip=B.hip+B.side*(s*.105f),a=ankle(f,s,B);
  V knee=solve(hip,a,.487f,.475f,B.front+.23f*s*B.side);
  V foot=unit(mix(X,unit(a-knee),.82f*ease(27,44,f))+.37f*B.front);
  if(f>90)foot=unit(mix(foot,X,ease(90,133,f)));
  V sole=unit(cross(foot,B.side));
  V toe=a+.178f*foot+.021f*sole;
  spiral(29,[&](float t){return bez(hip-B.up*.086f,hip+B.front*.143f,mix(hip,knee,.7f)+B.front*.096f,knee+B.front*.054f,t);},.76f);
  bone(hip,knee,.107f,.051f,.044f,true,1.27f,1);
  bone(knee,a,.052f,.032f,.047f,true,1.02f);
  bone(a,toe,.058f,.038f,.012f,true,1.45f,2);
  ring(toe,sole*.035f,B.side*.039f,.73f);
  spiral(20,[&](float t){return bez(toe,toe+sole*.047f,a+sole*.041f-foot*.061f,a-foot*.057f,t);},1.29f);
  bone(a,toe,.058f,.036f,.008f,false,1.05f);
  bone(knee,a,.052f,.031f,.026f,false,1.08f);
  bone(hip,knee,.104f,.062f,.056f,false,1.33f,2);
 }
 void arm(float s,Torso B){
  V sh=B.shoulder+B.side*(s*.179f),palm=wrist(f,s,B);
  V el=solve(sh,palm,.365f,.389f,s*B.side*.91f-B.front-.25f*B.up);
  V dir=unit(palm-el),u=unit(cross(dir,B.side)),v=cross(u,dir);
  V w=palm-dir*.073f;
  bone(sh,el,.088f,.038f,.025f,true,1.07f);
  bone(el,w,.044f,.027f,.017f,true,.89f);
  float open=ease(s>0?82:65,s>0?89:72,f);
  ring(palm,dir*.066f,u*.046f,.99f);
  for(int j=0;j<4;j++){
   V m=palm+.019f*dir+u*(j-1.5f)*.019f;
   V d=m+dir*(.058f+.032f*open-.007f*fabsf(j-1.5f))+u*(j-1.5f)*.018f*open+v*(.043f*(1-open));
   ring(mix(m,d,.5f),(d-m)*.55f,u*.0091f,.61f);
  }
  bone(el,w,.043f,.026f,.023f,false,.87f);
  bone(sh,el,.086f,.038f,.031f,false,1.14f);
 }
 void athlete(Torso B){
  V q=B.shoulder,b=B.hip,o=q+B.up*.178f+B.front*.041f;
  // Arm to rib to foot, recur round the distant side, then up into the face.
  arm(-1,B);
  bone(q,b,.157f,.115f,-.035f,true,1.32f,1);
  spiral(26,[&](float t){return bez(b+B.front*.095f,b+B.front*.07f+B.up*.25f,q+B.front*.208f,q+B.front*.101f,t);},1.02f);
  spiral(27,[&](float t){return bez(q+B.front*.101f,q-B.front*.192f,b-B.front*.081f+B.up*.268f,b-B.front*.12f,t);},.9f);
  for(int j=0;j<3;j++)ring(b+B.up*(.066f-.031f*j),B.front*(.11f+.005f*j),B.side*(.143f+.011f*j),.87f);
  spiral(24,[&](float t){return bez(b+B.side*.148f,q+B.front*.138f-B.up*.063f,q+B.side*.073f,q+B.front*.116f,t);},.61f);
  leg(-1,B);leg(1,B);
  bone(q,b,.171f,.123f,-.035f,false,1.29f,1);
  arm(1,B);
  V n=unit(cross(B.up,p.eye-o));
  ring(q+B.up*.043f,B.front*.093f,B.side*.151f,.92f);
  ring(o,n*.119f,B.up*.143f,1.29f);
  ring(o+B.up*.014f,B.front*.117f,B.up*.133f,.97f);
  visit(o+B.up*.063f+B.front*.084f);
  visit(o+B.up*.024f+B.front*.117f,.64f);
  visit(o-B.up*.016f+B.front*.149f,.85f);
  visit(o-B.up*.021f+B.front*.112f,.71f);
  visit(o-B.up*.084f+B.front*.098f,.99f);
  visit(o-B.up*.118f+B.front*.049f,1.35f);
  for(float s:{1.f,-1.f}){
   V e=o+B.front*.079f+B.side*(s*.075f)+B.up*.027f;
   ring(e,B.front*.021f,B.up*.009f,.69f);
   ring(o+B.side*s*.111f,B.front*.021f,B.up*.037f,.72f);
  }
  for(int i=0;i<5;i++){
   float y=.055f+.021f*i;ring(o+B.up*y-B.front*.025f,B.front*(.134f-.0042f*i*i),B.side*(.113f-.0028f*i*i),1.026f);
  }
  V root=o-B.front*.103f+B.up*.101f;
  V e=root-X*.25f-Y*(.139f+.088f*sinf(f*.314f));
  V m=root-X*.106f+B.up*.057f;
  for(int i=0;i<5;i++){
   V tip=e+V(.017f*sn(i+6),.029f*sn(i+10),.021f*sn(i+1));
   spiral(21,[&](float t){float u=i%2?1-t:t;return bez(root,m,mix(m,tip,.5f)+Y*.052f*sn(i+2),tip,u);},.84f);
  }
  if(p.control)return;
  for(int i=1;i<(int)path.size();i++){
   auto a=path[i-1],b=path[i];V x=p.project(a.x),y=p.project(b.x);
   V ca=mix(ink,rust,sat(.51f*dot(a.x-B.hip,p.forward)+.121f));
   float r=min(1.f,.033f/(len(a.x-b.x)+.00001f));
   p.segment(x,y,p.focal*x.z*a.width*mix(.46f,1.f,r),p.focal*y.z*b.width*mix(.46f,1.f,r),ca,ca);
  }
 }
 void stadium(){
  p.clear(fog);
  // Far bank of seating carried on an oval concrete ring.
  V pale=rgb(0xc9cfc2),mid=rgb(0x819892);
  auto seat=[](float theta,float row){
   return V((31+row*.53f)*sinf(theta),.28f+.26f*row,-(13+row*.36f)*cosf(theta));
  };
  p.grid(82,23,[&](float u,float v)->Vert{return {seat((u-.5f)*2.86f,23*v),mix(pale,fog,.4f+.34f*v)};});
  for(int j=0;j<=24;j++){
   p.stroke(83,[&](float t){return seat((t-.5f)*2.86f,j);},j%6?.011f:.032f,j%6?pale:mid,1,.0007f);
   for(int i=0;i<122;i++){
    U k=i+j*1922;
    if(rnd(k+31)<.29f||i%14<2)continue;
    V a=seat(-1.24f+i*.02f,j)+Z*.119f;a.x+=sn(k+74)*.211f;
    V dir=Y*(.29f+.085f*sn(k+5))+X*.11f*sn(k+4);
    V c=mix(mid,fog,.62f+.13f*sn(k+1));
    p.line(a-X*.052f,a+dir*.677f,.073f,c);
    p.line(a+X*.052f,a+dir*.52f,.061f,c);
    if(k%4==0)p.line(a+dir*.63f,a+dir*1.34f+X*.13f,.023f,c);
    p.line(a+dir*1.031f,a+dir*1.102f,.069f,c*.93f);
   }
  }
  for(int j=0;j<29;j++){
   float t=-1.264f+j*.089f;
   V a=seat(t,24),b=a+Y*2.73f;
   p.line(a,b,.024f,mid);
   for(int l=0;l<8;l++){
    float u=l/8.f;
    p.stroke(15,[&](float x){return b+V(x*.945f,.51f*u+.132f*sinf(5*x+.143f*f+j),.192f*sinf(7*x+.154f*f));},.051f,j%3?mid:jade);
   }
   p.line(seat(t,0),a,.021f,mid);
   V m=seat(t+.0445f,24),e=seat(t+.089f,24);
   p.arc(a,m+Y*1.38f,m+Y*1.38f,e,.043f,mid,.28f);
  }
  for(int j=-8;j<11;j++){
   float z=j*.86f;p.line({-30,0,z},{31,0,z},.012f,pale);
   for(int i=0;i<25;i++){
    float x=-14+i*1.48f;
    p.line({x,0,z+.051f},{x,0,z+.189f},.014f,pale);
   }
  }
 }
 void equipment(){
  Pole P=pole(f);
  p.stroke(73,[&](float u){return P(u);},.024f,coal);
  p.stroke(61,[&](float u){return P(u*.26f)+Z*.021f;},.009f,jade);
  for(int i=0;i<46;i++){
   float u=.813f+i*.004f;p.line(P(u),P(u+.0013f),.026f,i%4?fog:jade);
  }
  float barx=.908f,bary=4.992f;
  for(float s:{-1.f,1.f}){
   V o={barx+.082f,0,2.21f*s};
   p.line(o,o+Y*5.43f,.021f,jade);
   V a=o+Y*(bary-.043f);p.line(a,a-X*.165f,.025f,coal);
   for(int j=0;j<45;j++){V b=o+Y*(4+.031f*j);p.line(b,b+X*(j%5?.033f:.061f),.005f,coal);}
  }
  float t=max(0.f,f-79),shake=-.066f*sinf(t*1.224f)*expf(-.099f*t);
  auto bar=[&](float u){return V(barx,bary+bell(u)*shake,4.429f*(u-.5f));};
  p.stroke(44,bar,.021f,coal);
  for(int i=0;i<16;i++)p.line(bar(i/16.f),bar((i+.51f)/16),.022f,jade);
  for(int i=0;i<7;i++){
   float z=-2.46f+i*.72f;
   auto pad=[&](float u,float v){return V(.54f+6.06f*u,.658f+.025f*sinf(v*PI)-.194f*pulse(136,3.2f,f)*pulse(u,.17f,.72f),z+.72f*v);};
   p.grid(28,6,[&](float u,float v)->Vert{return {pad(u,v),mix(rgb(0x8bb7ae),rgb(0x629891),.77f*v)};});
   p.stroke(28,[&](float u){return pad(u,1);},.011f,coal);
   p.polygon({pad(0,0),pad(0,1),pad(0,1)-Y*.57f,pad(0,0)-Y*.57f},jade);
   if(i==6)for(int j=0;j<20;j++){
    V a=pad(j*.05f,1),b=pad((j+1)*.05f,1);
    p.polygon({a,b,b-Y*.52f,a-Y*.52f},jade);
   }
  }
 }
 void shoot(){
  Torso B=body(f);
  float follow=ease(21,57,f),high=ease(55,82,f),drop=ease(91,133,f);
  V aim=mix(B.hip,B.shoulder,.43f)+V(.96f-.39f*follow-.49f*high,.052f-.224f*follow+.196f*high,0);
  aim.y+=.39f*pulse(68,8,f);
  V eye=aim+V(-2.47f-1.53f*high+1.7f*drop,.81f-1.82f*follow+2.65f*high-.83f*drop,6.42f-1.03f*high);
  p.camera(eye,aim,29.2f+10.2f*follow-18.9f*high+4.9f*drop,-.044f+.109f*high-.076f*drop);
  stadium();equipment();athlete(B);
  p.paper(.012f,.009f);p.print(0,.019f,.004f);
 }
};
