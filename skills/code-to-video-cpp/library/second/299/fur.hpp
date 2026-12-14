// A single skull and muzzle profile. The lid rims, whisker follicles and roots of
// the cheek ruff are evaluated on that moving surface, including during the blink.
float width(float y){
  return sqrt(pos(1-sq((y+1)/20.9f)))*(21.75f+1.62f*g(y,-6,5.7f)-1.37f*g(y,5,4));
}
float sculpt(float x,float y,float ca){
  x=abs(x);float r=sqrt(pos(1-sq((y+1)/20.9f)));
  float z=r*(18.6f+.91f*g(y,12,5))*ca-2;
  z+=S(.05f,.55f,ca)*(g(x,0,5.54f)*(1.71f+9.44f*g(y,-7.7f,9.1f))
      -1.69f*g(x,8.55f,4.37f)*g(y,3.08f,2.77f)
      +1.93f*g(x,8.12f,5.33f)*g(y,6.8f,3.18f)
      +3.33f*g(x,11,6)*g(y,-4.73f,5.81f)+3.9f*g(y,-13,6)*g(x,0,13));
  return z;
}
V front(float x,float y,float add=0){
  return {x,y,sculpt(x,y,sqrt(pos(1-sq(x/max(.02f,width(y))))))+add};
}
V pelt(float X,float Y,float ca){
  float d=X<0?-1:1,a=abs(X);
  float grain=.35f*fnoise(2*X,.63f*Y)+.12f*fnoise(4.7f*X,3.1f*Y);
  float x=a+grain+.16f*sn(.67f*X+.79f*Y), y=Y+grain*.63f+.35f*sn(.75f*a+.45f*Y+1.5f*d);
  // Warm nose saddle, ivory below the sockets, crescent over each eye.
  V ground=mix(gold,mango,.27f+.42f*g(x,3,10)*g(y,5,9)+.16f*ca);
  float eyeY=y-.26f*(x-8.3f)-3.22f,mask=0;
  float white=max(S(-5.1f,-8.4f,y+.64f*(13-x)),S(12.1f,16.8f,x)*S(7,1,y));
  white=max(white,S(1.29f,.75f,sq((x-8.33f)/6)+sq((eyeY+1.8f)/4.3f)));
  white=max(white,S(1.23f,.67f,sq((x-9.4f)/5.36f)+sq((eyeY-3.1f)/2.2f)));
  white*=S(.05f,.62f,ca);
  ground=mix(ground,cream,white);
  auto band=[&](float center,float w,float left,float right,float power=.8f){
    float q=lin(left,right,x), taper=sqrt(pos(4*q*(1-q)));
    float r=w*taper*(1+.13f*sn(.66f*x+.46f*y));
    mask=max(mask,S(r+.2f,r-.16f,abs(y-center))*S(.03f,.24f,taper)*power);
  };
  // Asymmetrically branched crown, temple, jowl and cheek bands.
  band(17.24f-.126f*x+.52f*sn(.68f*x),1.13f,-3,11,1);
  band(14.68f-.229f*x+.33f*sn(.65f*x+d),.77f,-1.6f,11.3f,1);
  band(11.46f-.221f*x+.75f*sn(.72f*x+1.1f),.95f,.18f,9.25f,1);
  band(9.40f+.22f*(x-10)+.57f*sn(.66f*x),1.14f,6,18,1);
  band(5.37f+.46f*(x-11)-.038f*sq(x-14),1.18f,9.1f,20.2f,1);
  band(2.1f+.36f*(x-14)+.48f*sn(.72f*x),1.65f,11.06f,22,1);
  band(-.18f-.46f*(x-12)+.44f*sn(.65f*x+.23f*d),1.61f,11.4f,23.75f,1);
  band(2.06f-.29f*(x-12)-.05f*sq(x-12),.73f,10.23f,18.5f,1);
  band(-3.71f-.56f*(x-10)+.47f*sn(.77f*x),1.18f,9.8f,22.5f,1);
  band(-8.21f-.79f*(x-10),.89f,10.28f,20.1f,1);
  mask=max(mask,S(.77f,.29f,abs(x-.34f*sn(Y*1.06f)))*window(5.4f,13,17,20,y));
  // The black tear mark starts at the medial canthus, narrows and swings out.
  float tear=5.6f+.224f*(1-y)+.24f*sq(min(0.f,y+1.5f));
  mask=max(mask,S(1.25f,.51f,abs(x-tear))*window(-7,-4,1.8f,2.9f,y));
  mask=max(mask,S(1.46f,.92f,sq((x-8.63f)/4.56f)+sq((eyeY+.16f)/2.59f)));
  mask*=S(-.27f,.25f,ca);
  float theta=acosf(clamp(ca,-1.f,1.f));
  float side=theta*8+.44f*sn(.35f*y)+y*.112f;
  mask=max(mask,S(1.38f,.80f,ridges(side,5.9f))*S(.49f,.05f,ca));
  return mix(ground,umber,sat(mask))*(.99f+grain*.12f+.07f*sn(x*.5f+y*.12f));
}
void eye(float d){
  float alert=.14f*g(f,13,6)+.14f*g(f,40,9)+.062f*sn(f*.15f);
  float lift=max(.019f,1-closed-alert-(d<0?.68f:.18f)*window(122,125,126,130,f));
  auto rim=[&](float u,float k,float add){
   float t=2*u-1,r=sqrt(pos(1-sq(t)));
   float x=8.54f+3.94f*t,y=3.19f+1.17f*t+.13f*sq(t);
   y+=k*r*lift*(k<0?2.23f:2.03f)+.14f*(1-lift);
   return front(d*x,y,add);
  };
  if(lift>.025f)s.grid(48,23,EYE,[&](float u,float v){
    float x=u*2-1,k=2*v-1;V p=rim(u,k,.35f+1.36f*(1-sq(x))*(1-sq(k)*sq(lift)));
    return Point(p,rgb(0xffb333),(p.x-d*8.26f)+.42f*sn(f*.06f)*swim,p.y-3.34f+.27f*swim);
  });
  for(int j:{-1,1}){
    s.tube(39,9,LASH,umber,[&](float u){return rim(u,j,.55f);},
    [&](float u){return .29f+(j==1?.43f:.21f)*sn(pi*u);},Z);
  }
  V a=rim(.92f,1,.39f);
  s.arc(a,front(d*13,6,.12f),front(d*14.2f,7.4f,.16f),front(d*15.5f,7.3f,0),[](float u){return .38f*(1-u);},umber,LASH);
}
V iris(Surface a){
  float x=a.u,y=a.v,r=sqrt(sq(x)+sq(y)),theta=atan2f(y,x);
  float grain=.14f*sn(57*theta+.86f*sn(3*r))+.06f*cs(119*theta+7*r);
  V c=mix(V(1.27f,.53f,.063f),V(.65f,.75f,.21f),.24f+.20f*sn(theta*3));
  c*=.79f-.25f*y+grain;
  c=mix(c,V(.046f,.016f,.006f),S(2.13f,2.59f,r));
  c=mix(c,V(.003f,.005f,.007f),S(1.27f,1.12f,r));
  float glintX=-.77f-.63f*face.z.x;
  float catchlight=g(x,glintX,.39f)*g(y,.86f+.25f*face.z.y,.33f)+.48f*g(x,.53f,.15f)*g(y,.88f,.19f);
  return c+V(.39f,.73f,.79f)*(.3f*g(y,1.03f,.65f)*g(x,0,1.8f)+.15f*g(y,-1.65f,.27f))+V(2.9f,3.5f,3.78f)*catchlight;
}
void ear(float d){
  float flatten=window(11,22,60,81,f)*.62f+.24f*g(f,65,8);
  Local e(s,pose({d*16,13,-5},d*.39f,-.25f-flatten,-d*(.49f+.097f*sn(.24f*f)+.46f*flatten)));
  s.grid(49,24,HAIR,[&](float u,float v){
    float a=tau*u,b=(v-.5f)*pi,r=cs(b);
    float x=sn(a)*7.2f*r,y=sn(b)*9.6f+2.7f,z=cs(a)*3.54f*r;
    float q=sq(x/6.4f)+sq((y-4.1f)/7.31f);
    z-=3.72f*S(1.14f,.4f,q)*S(0,1,z);
    V c=mix(umber,rgb(0xbb6556),S(1,.74f,q)*S(-.11f,.19f,z));
    c=mix(c,cream,S(.59f,.3f,q)*S(-.25f,-1.86f,z));
    c=mix(c,gold,S(0,-4,y));
    return Point({x,y,z},c,x,y);
  },true);
  for(int i=0;i<39;i++){
    float x=randpm(i,51)*5.35f, height=3+6*noise(i,118);V a={x,-1.85f,3.05f};
    s.arc(a,a+V(-x*.31f,2,1),a+V(-x*.47f,4,.5f),{.53f*x,height,1.9f},[](float t){return .16f*(1-t);},mix(cream,umber,noise(i,11)*.6f),FIBRE,5,4);
  }
}
void muzzle(){
  s.egg({0,-17.08f,19.01f},{8.97f,5.19f,7.44f},cream,HAIR,45,22);
  s.egg({0,-15.36f,19.8f},{9.4f,2.69f,6.21f},umber,LASH,45,22);
  for(float d:{-1.f,1.f}){
    V q={5.21f*d,-10.97f,20.44f},r={7.55f,6.09f,7.76f};
    s.grid(61,36,HAIR,[&](float u,float v){
      float a=tau*u,b=(v-.5f)*pi;
      V p=q+V(sn(a)*cs(b),sn(b),cs(a)*cs(b))*r;
      V c=mix(cream,rgb(0xef9e55),.69f*S(-12,-5.38f,p.y)*S(12,4,abs(p.x)));
      return Point(p,c,48*u,21*v);
    },true);
    for(int j=0;j<4;j++)for(int i=0;i<6;i++){
      float x=3.13f+i*1.48f+.34f*j,y=-8.89f-1.43f*j-.12f*i-.09f*sq(i-3);
      float z=q.z+r.z*sqrt(pos(1-sq((x-5.21f)/r.x)-sq((y-q.y)/r.y)));
      V p={d*x,y,z};
      s.egg(p,{.42f,.245f,.27f},rgb(0x583729),LASH,8,5);
      if(i<1||((j+i)%3==0))continue;
      float l=15+13*noise(i,j),wetDrop=3*wet+1.28f*sn(.24f*f+j+i);
      V b=p+V(d*l*.48f,-1.48f*j+4.1f,4.84f),c=p+V(d*l*.83f,2-2.1f*j,5.03f),e=p+V(d*l,4-4.29f*j-wetDrop+3.1f*randpm(i,j,4),-2);
      s.arc(p,b,c,e,[&](float t){return .122f*(1-.71f*t);},cream,THREAD,19,5);
      if(wet>.5f&&i%3==0){float h=frac(.024f*f+noise(i,j,51));float rad=.16f*sn(pi*h); s.egg(cubic(p,b,c,e,h),{rad,1.8f*rad,rad},cream,TEAR,7,5);}
    }
  }
  // Tapered, rounded rhinarium with a fur-facing dark border and paired nares.
  s.grid(64,32,NOSE,[&](float u,float v){
    float a=(u-.5f)*tau,b=(v-.5f)*pi,h=sn(b),ca=cs(b);
    float x=sn(a)*(5.97f+2.63f*h)*ca,y=-7.66f+3.66f*h+.055f*sq(x),z=27.44f+cs(a)*ca*2.97f-.021f*sq(x)-.28f*g(x,0,.33f);
    V c=mix(rgb(0x5e222a),rgb(0xdf7868),S(-11,-5.7f,y));
    c=mix(c,umber,S(.32f,.05f,cs(a))*.97f+.13f*g(x,0,.33f));
    return Point({x,y,z},c,x,y);
  },true);
  for(float d:{-1.f,1.f}){
    s.egg({d*3.6f,-7.24f,29.47f},{1.92f,.82f,.46f},umber,LASH,25,11,pose({},d*.39f,0,d*.39f));
    s.arc({d*5.4f,-6.2f,27.7f},{d*5.87f,-6.6f,28.4f},{d*4.91f,-8.4f,29.2f},{d*1.9f,-8.35f,30.1f},.21f,umber,LASH);
    s.arc({0,-14.67f,26.19f},{d*3.22f,-16.97f,25.48f},{d*8.41f,-17.51f,23.57f},{d*11.84f,-13.67f,18.3f},.34f,umber,LASH);
  }
  s.arc({0,-9,29.12f},{0,-12.77f,27.09f},{0,-13.53f,26.3f},{0,-15.14f,26.61f},.31f,umber,LASH);
}
void portrait(){
  Local skull(s,face);
  s.grid(355,172,FACE,[&](float u,float v){
    float a=(u-.5f)*tau,y=20.89f*sn((v-.5f)*pi)-1,x=width(y)*sn(a),ca=cs(a);
    V p={x,y,sculpt(x,y,ca)};
    return Point(p,pelt(x,y,ca),a*22,y);
  },true);
  for(float d:{-1.f,1.f}){
    ear(d);eye(d);
    // Tapered clumps of cheek fur, then individual flyaways. Their roots stay
    // on the same sampled stripes through turns and head rolls.
    for(int i=0;i<820;i++){
      float a=.87f+1.26f*noise(i,3),y=-17+27*noise(i,5);
      float x=d*sn(a)*width(y),c=cs(a),r=noise(i,7);
      V p={x,y,sculpt(x,y,c)},col=pelt(x,y,c);
      float l=(.74f+2.14f*r+4.13f*g(y,-6,9))*(.36f+noise(i,32)*.78f)*mix(1.f,.64f,wet);
      V tip=p+V(d*l*(1-.33f*wet),-l*(.66f+.54f*wet)-.74f,l*(c-.6f));
      V side=unit(cross(tip-p,V(d,0,.6f)))*(.17f+.36f*r);
      s.grid(3,3,FIBRE,[&](float u,float v){
        float t=tau*u; V h=(side*sn(t)+.21f*V(d,0,1)*cs(t))*(1-v);
        return Point(mix(p,tip,v)+h+Y*(.48f*sn(v*pi)),col*(.94f+.17f*r));
      },true);
    }
    for(int k=0;k<8;k++){
      float x=11.66f+k*.42f,y=8.31f+.36f*k; V p=front(d*x,y);
      s.arc(p,p+V(d*1,4,2),p+V(d*6,6,3),p+V(d*(7+3*randpm(k)),4+3*randpm(k,2),-1),[](float t){return .096f*(1-.9f*t);},cream,THREAD,8,4);
    }
  }
  muzzle();
  if(wet)for(int i=0;i<164;i++){
    float x=18*randpm(i,11),y=17-30*frac(noise(i,16)+.0073f*f);
    if((abs(x)<11&&y<-3)||(abs(abs(x)-8)<4&&abs(y-3)<3)||abs(x)>width(y)*.92f)continue;
    float r=(.032f+.39f*high(noise(i,14)))*wet;
    s.egg(front(x,y,r*.12f),{r,r*1.5f,r},cream,TEAR,8,5);
  }
}
