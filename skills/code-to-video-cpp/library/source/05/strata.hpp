// Fractured ironstone surrounds the roller. All pattern coordinates
// are local to the outcrop, including the fallen columns on the near side of the ridge.
V mineral(V p,float variant,float band=1){

 float d=noise(p.x*1.44f+variant,p.z*2.13f);
 float level=(p.y+sin(p.x*2+p.z*.65f)*.032f+d*.035f)*band;
 float r=noise(p.x*4+variant,p.z*6),c=noise(53*level,p.x*42);
 V color=mix(V(87,33,42),V(224,111,49),.52f+.16f*r+.09f*c);
 color=mix(color,V(246,178,93),s(.68f,.94f,r)*.87f);
 color+=V(38,39,17)*s(.83f,.97f,c);
 return color;
}
void vista(Raster& a,const Stride& m){
 for(int y=0;y<a.h;y++)for(int x=0;x<a.w;x++){
  V u=a.cam.ray((x+.5f)/a.w,(y+.5f)/a.w);
  float n=noise(u.x*11+31,u.y*28)+.53f*noise(u.x*21,u.y*57);
  float sky=s(-.18f,.28f,u.y+.027f*n);
  V c=mix(V(255,217,145),V(185,75,60),sky);
  c+=V(29,19,12)*s(.82f,1.11f,noise(u.x*3+15,u.y*47));
  a.at(x,y)=c;
 }
 for(int pass=0;pass<3;pass++){
  int count=45;
  for(int i=0;i<count;i++){
   Dice d(187121+528*i+pass*3111);
   float x=-18.f+.82f*i,z=-15.f+4.0f*pass+d.b()*1.31f;
   float height=(1.4f+2.4f*sq(d.u()))*(1.1f-.19f*pass);
   float radius=.57f+d.u()*1.86f;
   V origin(x,-2.3f,z);
   float turn=d.u()*tau;
   V lean=V(.23f*d.b(),0,.29f*d.b());
   float az=turn;
   for(int j=0;j<8;j++){
    float az1=az+tau/8;
    V n=V(cosf(az),0,sinf(az)),n2=V(cosf(az1),0,sinf(az1));
    V normal=norm(n+n2+Y*.32f);
    float shin=sat(dot(key,normal));
    float phase=d.u()*1.44f;
    V ridge=norm(n+n2);
    V formerA,formerB;
    for(int k=0;k<=27;k++){
     float u=k/27.f;
     auto point=[&](V norm){
      float width=1.14f-.68f*u+.098f*cosf(u*11+turn)+.048f*cosf(u*26);
      width*=1-.78f*s(.85f,1,u);
      return origin+Y*(height*u)+lean*height*u+norm*(radius*width);
     };
     V q=point(n),p=point(n2);
     float fog=.88f-.156f*pass;
     V c=mineral(q,turn,.44f)*(.58f+.72f*shin+.06f*phase);
     c=mix(c,V(250,179,110),fog);
     if(k)a.quad(formerA,formerB,p,q,c);
     formerA=q;formerB=p;
    }
    az=az1;
   }
  }
 }
}
void shard(Raster& a,V p,float rad,float h,float phase,V tint,float lean){
 V X1(cosf(phase),.17f*lean,sinf(phase)),Y1(lean,1,.18f*sinf(phase)),Z1=norm(cross(X1,Y1));
 int faces=6;
 V tip=p+Y1*h;
 V older;
 for(int j=0;j<faces;j++){
  auto ring=[&](int k){float angle=tau*k/faces;return (X1*cosf(angle)+Z1*sinf(angle))*rad;};
  V n=ring(j),n2=ring(j+1);
  V l=p+n,r=p+n2;
  float elev=.66f+.12f*cosf(phase);
  V tl=l+Y1*(h*elev),tr=r+Y1*(h*elev);
  V normal=norm(n+n2);
  float sky=dot(normal,key);
  float sparkle=powf(sat(dot(norm(key+norm(a.cam.eye-p)),normal)),24);
  V c=tint*(.54f+.61f*sat(sky))+V(114,85,46)*sparkle;
  V bevel=norm(normal+Y*(rad/(.34f*h)));
  V d=tint*(.72f+.77f*sat(dot(bevel,key)))+V(35,26,10);
  V cut=V(227,177,125)*.55f;
  a.quad(a.put(l,c),a.put(r,c*.74f),a.put(tr,c*.72f),a.put(tl,c*1.28f));
  a.tri(a.put(tl,d),a.put(tr,d*.78f),a.put(tip,d*1.17f));
  if(rad>.041f){
   a.quad(l,l+n*.018f,tl+n*.023f,tl,cut);
   a.tri(tl,tl+n*.023f,tip,cut);
  }
 }
}
void stonefield(Raster &a,const Stride& m,bool depth){
 // Jittered strata on either bank of the roller's path.
 for(int j=0;j<92;j++){
  Dice d(1933+j*373);
  float x=-5.9f+8.9f*d.u(),z=(j%3==0?-1:1)*(.83f+1.27f*d.u());
  if(z>0&&fabsf(x-m.torso.x)>3.35f)continue;
  float radius=.028f+.112f*d.u();
  float h=.12f+.47f*sq(d.u());
  if(z>0)h*=.40f;
  V tint=j%7==0?V(41,105,134):j%4==0?V(208,127,53):V(132,52,48);
  for(int i=0;i<5;i++){
   float a1=x+.118f*d.b(),b1=z+.157f*d.b(),frac=.45f+.66f*d.u();
   V root(a1,surface(a1,b1)-.018f,b1);
   shard(a,root,radius*frac,h*frac,tau*d.u(),tint*(.76f+.53f*d.u()),.48f*d.b());
  }
 }
 for(int j=0;j<3200;j++){
  Dice d(j*37+9172);
  float x=-5.1f+7.8f*d.u(),z=-2.1f+3.48f*d.u();
  if(fabsf(x-m.torso.x)>(z<0?4.2f:3.13f))continue;
  float radius=.005f+.037f*cube(d.u());
  radius*=.43f+.71f*s(.18f,.77f,fabsf(z));
  if(depth&&radius<.013f)continue;
  float h=radius*(.63f+.92f*d.u());
  V tint=knots<V>(d.u(),{{255,190,87},{114,51,36},{244,148,79},{93,45,41},{225,168,70}});
  V p(x,surface(x,z)-h*.24f,z);
  shard(a,p,radius,h,tau*d.u(),tint,.84f*d.b());
 }
}
void ground(Raster& a,const Stride& m){
 a.net(268,157,[&](float u,float v){
  float x=-7.9f+13.7f*u,z=-4.3f+6.4f*v;
  float h=surface(x,z);
  float grain=noise(4*x,z*8);
  V c=mineral({x,h+.31f*z+grain*.024f,z},.79f,.88f);
  c=mix(c,V(203,102,55),.55f);
  c+=V(49,36,11)*noise(x*54,z*67);
  return a.put({x,h,z},c);
 });
}
void fragments(Raster& a,const Stride& m){
 // Small chips fall from each contact, then follow the accelerated ball over the rim.
 for(int j=0;j<560;j++){
  Dice d(j*161+192);
  float birth=d.u(),time=(m.t-birth)*4.6f;
  if(time<0||time>.31f)continue;
  float x=ballx(birth),z=.088f*d.b();
  int side=j%2?1:-1;
  float speed=.72f+1.54f*s(.79f,1,birth)+.55f*bell(birth,.5f,.065f);
  if(j%3==1){
   x=torsoX(birth)-.336f;z=.29f*side;speed*=.61f;
  }
  float angle=d.u()*tau;
  x+=speed*time*(.66f*cosf(angle)-.55f);
  z+=speed*time*.77f*sinf(angle);
  float h=time*(.267f+speed*.78f*d.u()-6.1f*time);
  if(h<0)continue;
  float r=.002f+.0081f*d.u();
  shard(a,{x,surface(x,z)+h,z},r,r*2.1f,angle+time*13,V(242,157,69),.46f);
 }
}
