// Articulated catch. The origin of the spine is also the grasp between the mandibles.
 void backbone(const Hunt& m,V* p,V* tangent,V* right,V& near){
  float t=m.t;
  V target=V(.741f,-.051f,.027f)+V(.73f*(.487f-t),.028f*bell(t,.32f,.088f),.095f*sinf(16*t+1.6f));
  float fixed=s(.474f,.493f,t);
  V hold=mix(target,m.grip,fixed);

  float struggle=(.74f+.32f*cosf(37*t)+.39f*bell(t,.628f,.084f))*s(.46f,.54f,t);
  float rhythm=t*72+3*s(.54f,.75f,t);
  float yaw=-.82f+.23f*sinf(rhythm+.4f);
  V goal=norm(m.top+m.front*(-.07f+.33f*cosf(rhythm-.38f))+m.side*yaw);
  float spin=s(.47f,.543f,t);
  float angle=mix(pi,atan2f(goal.y,goal.x),spin);
  V axis=norm(V(cosf(angle),sinf(angle),goal.z*spin/sqrtf(max(.04f,1.f-goal.z*goal.z))));
  near=norm(cross(axis,norm(cross(Z,axis))));V edge=cross(axis,near);

  for(int j=0;j<=80;j++){
   float d=(j-21)/59.f;
   float bend=(1-fixed)*sinf(d*6+72*t)*.31f*d+fixed*d*struggle*sinf(rhythm-d*3.6f)*1.15f;
   tangent[j]=axis*cosf(bend)+edge*sinf(bend);
   right[j]=edge*cosf(bend)-axis*sinf(bend);
  }
  p[21]=hold;
  for(int j=22;j<=80;j++)p[j]=p[j-1]-(tangent[j]+tangent[j-1])*.00142f;
  for(int j=20;j>=0;j--)p[j]=p[j+1]+(tangent[j]+tangent[j+1])*.00142f;
 }
 void catchFish(){
  if(reverse&&t<.496f)return;
  V p[81],tangent[81],right[81],near;
  backbone(m,p,tangent,right,near);
  float rhythm=t*72+3*s(.54f,.75f,t);
  r.net(80,48,[&](float u,float v){
   int j=int(u*80+.5f);
   float a=tau*v;
   float h=knots<float>(u,{.003f,.019f,.029f,.034f,.034f,.03f,.023f,.016f,.011f,.009f,.005f});
   V n=norm(right[j]*cosf(a)+near*sinf(a)+tangent[j]*(.69f*s(.196f,0,u)-.14f));
   V w=p[j]+right[j]*(h*cosf(a))+near*(h*.67f*sinf(a));
   float scales=cosf(u*161+cosf(a*17)+1.8f*cosf(a*24));
   float tone=silvered(w,n,tangent[j],scales)*(.94f-.34f*cosf(a));
   float bar=s(.77f,1,cosf(48*u+1.8f*cosf(a)));
   // A pale flank rolls into the strip as the egret sights it.
   float gleam=bell(t,.267f,.168f)*s(.465f,.369f,t)*s(.0f,.64f,sinf(a));
   tone*=(1-.35f*bar)+.12f*scales+.48f*gleam;
   return r.put(w,silver(tone)+V(-8,0,6));
  });
  for(int k:{-1,1}){
   V eye=p[10]+near*(k*.0151f)+right[10]*.003f;
   r.oval(eye,tangent[10]*.0082f,right[10]*.0082f,near*.003f,V(238),13,16);
   r.oval(eye+near*(k*.0021f),tangent[10]*.0062f,right[10]*.0062f,near*.0031f,V(3),12,16);
   r.oval(eye+near*(k*.0051f)+Y*.002f,X*.0017f,Y*.0017f,Z*.0017f,V(253),6,8);
  }
  // A forked caudal fin, dorsal crest, paired pectoral fins.
  for(int k:{-1,1}){
   r.net(23,15,[&](float q,float z){
    V base=p[71];
    float height=(.006f+.031f*q)*z;
    V w=base-tangent[75]*(q*(.053f+.022f*z*z))+right[75]*(k*height)+near*(q*.013f*sinf(rhythm+q));
    V n=norm(near+right[75]*(.24f*cosf(z*43)));
    return r.put(w,light(w,n,tangent[75],.83f,cosf(z*31)));
   });
   r.net(18,8,[&](float q,float z){
    V w=p[31]-tangent[31]*(q*.052f)+right[31]*(z*q*.017f)+near*(k*(.017f+q*.014f));
    return r.put(w,silver(101+42*cosf(22*z)));
   });
  }
  r.net(42,10,[&](float q,float z){
   int j=int(26+q*36);
   V w=p[j]+right[j]*(.023f-.011f*q+.033f*z*sinf(q*pi))-tangent[j]*(z*.021f);
   return r.put(w,silver(119+52*cosf(72*q)));
  });
 }
 void spray(){
  for(int pass=0;pass<2;pass++){
   float begin=pass?.535f:.4685f;
   float age=(t-begin)*4.8f;
   if(age<0||age>1.28f)continue;
   V hit=pass?V(.729f,0,.093f):V(.745f,0,.012f);
   float crown=s(0,.044f,age)*s(.228f,.078f,age);
   if(crown>0){
    r.net(174,11,[&](float u,float v){
     float x=tau*u;
     V dir(cosf(x),0,sinf(x));
     float h=crown*(.061f+.037f*cosf(7*x+.2f)+.031f*sinf(13*x+1.f)+.022f*cosf(23*x+1.74f));
     // The bill cuts a notch through the front rim. Preserve the high backlight.
     h*=1-(pass?.39f:.76f)*s(.13f,.84f,dir.z)*s(.96f,.57f,fabsf(dir.x+.21f));
     float radius=.01f+age*.58f+.047f*v*v+.008f*cosf(9*x)*v;
     V w=hit+dir*radius+Y*(v*(h+.018f)-.01f);
     V n=norm(dir-Y*(v+.22f)+cross(dir,Y)*(.5f*cosf(x*13)));
     float tone=silvered(w,n,dir)*(.33f+.65f*s(.73f,.96f,v));
     return r.put(w,silver(tone));
    });
   }
   for(int j=0;j<152;j++){
    Dice d(12773+j*31+pass*1144);
    float birth=.148f*sq(d.u()),a=age-birth;
    if(a<0)continue;
    float az=tau*d.u();
    float speed=(.21f+.86f*d.u())*(pass?.68f:1.f);
    V dir(cosf(az),0,sinf(az));
    float rise=.47f+(pass?2.44f:1.88f)*d.u();
    V w=hit+dir*(.018f+birth*.43f+speed*a)+Y*(a*(rise-4.86f*a)+.017f);
    if(w.y<=0)continue;
    V vel=norm(dir*speed+Y*(rise-9.72f*a));
    V U=norm(cross(vel,Z)),B=cross(U,vel);
    float radius=.0014f+.0067f*cube(d.u());
    float longAxis=radius*(1.14f+s(.17f,.022f,a)*1.54f);
    r.pod(w,vel*longAxis,U*radius,B*radius,6,8,[&](V q,V n,V p){
     float sparkle=s(.11f,.68f,abs(n.y))+.43f*sq(abs(n.x));
     return silver(46+sparkle*214);
    });
   }
  }
  // Water sheds from the free, whipping end of the captive fish.
  for(int j=0;j<23;j++){
   float birth=.601f+.0101f*j,age=(t-birth)*5;
   if(age<0||age>.6f)continue;
   Hunt past(birth);
   V p[81],tangent[81],right[81],near;backbone(past,p,tangent,right,near);
   V drop=p[71]-tangent[75]*.05f;
   drop+=V(.24f*sr(269+j)*age,-4.9f*age*age,.18f*sr(25+j)*age);
   if(drop.y<0)continue;
   float size=.0018f+.0034f*ur(j*3);
   r.oval(drop,X*size,Y*(size*1.67f),Z*size,V(212),6,8);
  }
 }
 void reeds(){
  for(int j=0;j<185;j++){
   Dice d(j*32+2023);
   int group=j%6;
   float x0=array<float,6>{-1.49f,1.418f,2.6f,-2.79f,.28f,1.08f}[group];
   float z0=array<float,6>{-1.86f,-1.40f,-4.86f,-4.1f,-7.2f,-5.3f}[group];
   V root(x0+.267f*d.g(),-.014f,z0+.26f*d.g());
   float reach=.31f+1.57f*d.u();
   float bend=.13f+.29f*d.b()+.054f*sinf(4*t+d.b());
   float width=.005f+.013f*sq(d.u());
   float tint=(group<2?.75f:.28f)*(.24f+.76f*sq(d.u()));
   float turn=d.b()*pi,twist=d.b()*2.4f;
   float wave=d.b();
   r.net(26,3,[&](float u,float v){
    float a=turn+twist*u;
    V center=root+Y*(reach*u)+X*(bend*sq(u)+.05f*wave*sinf(u*5))+Z*(wave*u*.14f);
    V dir=V(cosf(a),0,sinf(a));
    V p=center+dir*((v*2-1)*width*(.75f+.45f*sinf(pi*u))*(1-s(.46f,1,u)));
    V n=norm(cross(dir,Y)+dir*(.5f-v));
    float tone=(24+128*sq(sat(dot(n,V(.65f,.08f,.77f))))+28*s(.85f,1,v))*tint;
    return r.put(p,silver(tone));
   });
   if(j%4==0){
    V top=root+Y*reach+X*(bend+.05f*wave*sinf(5))+Z*(wave*.14f);
    V f=norm(Y+X*(2*bend/reach)+Z*(wave*.14f/reach)),b=norm(cross(f,Z));
    r.pod(top,f*.119f,b*.016f,Z*.016f,11,10,[&](V v,V n,V cell){return silver((38+66*sq(sat(dot(n,V(.81f,.6f,.16f))))+14*noise(cell.x*54,cell.z*5))*tint);});
   }
  }
 }
