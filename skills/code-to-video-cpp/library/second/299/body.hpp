// Varying cross section rib cage and a cervical continuation to the occiput.
// Angular coordinates are angle from spine and distance to withers. Pigment
// sticks to both throughout extension of the back, recovery and roll.
V flank(float a,float l){
 float y=abs(a),d=a<0?-1:1,q=l+2.3f*sn(4.4f*a+.053f*l)+.71f*sn(12*a+.09f*l)+1.76f*a+3.71f*sn(.071f*l+.62f*y);
 float w=2.7f+.68f*sn(q*.57f+d)+.71f*sn(6*y-.072f*q);
 float taper=S(2.41f+.42f*sn(.275f*q+d),1.06f,y);
 float mask=S(w*taper+.72f,w*taper-.13f,ridges(q,15.6f))*S(.03f,.31f,taper);
 float branch=ridges(q-4.71f*y+2*sn(.27f*l),30.8f);
 mask=max(mask,S(2.31f,.72f,branch)*window(.21f,.64f,1.46f,2.22f,y));
 V coat=mix(gold,mango,.36f+.14f*sn(.17f*l+.7f*y));coat=mix(coat,cream,S(1.92f,2.48f,y));
 return mix(coat,umber,mask);
}
void torso(){
 V z=unit(shoulder-hip),x=axes.x,y=unit(cross(z,x));
 // One continuous loft extends from croup to occiput. The ring normals travel
 // with the curved spine, and taper to a smaller chest ahead of the shoulder.
 V occiput=head-face.z*3;
 V fore=unit(occiput-shoulder);
 float arch=3.65f+5.33f*g(f,15,7);
 auto spine=[&](float l){
    if(l<0)return hip+z*l;
    if(l<94){
      V lower=hip+z*31+y*(arch*1.45f);
      V upper=shoulder-unit(z+.43f*fore)*33+y*(arch*.68f);
      return cubic(hip,lower,upper,shoulder,l/94);
    }
    return cubic(shoulder,shoulder+unit(z+.43f*fore)*12,mix(shoulder,occiput,.71f),occiput,(l-94)/44);
 };
 s.grid(116,242,DOG,[&](float u,float v){
   float a=(u-.5f)*tau,l=170*v-32;
   float cap=sqrt(pos(1-sq(min(l,0.f)/32)));
   float w=cap*path(l,{{0,26},{12,25},{36,21.7f},{60,24.3f},{84,26},{96,25.3f},{118,20.6f},{138,16.6f}});
   float h=cap*path(l,{{0,31.5f},{18,29},{45,29.8f},{70,35.4f},{89,36.1f},{102,32},{121,24.2f},{138,16.1f}});
   V center=spine(l),tangent=unit(spine(l+.05f)-spine(l-.05f));
   V up=unit(cross(tangent,x)),across=unit(cross(up,tangent)); 
   float rise=g(l,65,31);
   V p=center+across*(sn(a)*w)+up*(cs(a)*h-4.9f*rise);
   V coat=flank(a,l);
   coat=mix(coat,cream,S(1.44f,2.61f,abs(a))*S(95,132,l));
   return Point(p,coat,a*26,l);
 },true);
 // Deflect the tail away from the two hind paws at release. Its weight lags
 // behind the pitch of the spine until the rump hits the river.
 V base=hip-z*22+y*12;
 auto arc=[&](float t){
   V dir=unit(mix(axes.z,z,.32f));
   float curl=path(f,{{0,-33},{12,-28},{20,-17},{29,10},{36,23},{47,8},{53,22},{63,48},{72,-19}});
   V a=base,b=a-dir*39+Y*9,c=a-dir*83+Y*(-55+55*S(14,37,f)) - axes.x*16;
   V d=a-dir*(88+38*air)+Y*curl-axes.x*(26+22*sn(.116f*f));
   return cubic(a,b,c,d,t)+axes.x*(t*12*sn(t*7-.171f*f))+Y*(12*t*sn(7*t-.123f*f));
 };
 s.grid(15,126,DOG,[&](float u,float v){
   V p=arc(v),w=unit(arc(v+.002f)-arc(v-.002f)),ax=unit(cross(Y,w)),ay=cross(w,ax);
   float r=(5.9f-2.66f*v)*sqrt(S(1,.968f,v));
   V col=mix(gold,umber,max(S(2.98f,2.26f,ridges(112*v+.53f*sn(11*u+12*v),13)),S(.93f,.95f,v)));
   return Point(p+ax*(r*cs(u*tau))+ay*(r*sn(u*tau)),col,u*27,v*112);
 },true);
}
V bend(V a,V b,V pole,float r1,float r2){
 V z=unit(b-a),q=unit(pole-z*dot(pole,z));
 float l=max(.1f,len(a-b)),h=(l*l+r1*r1-r2*r2)/(2*l);
 return a+z*h+q*sqrt(pos(r1*r1-h*h));
}
V limbColor(float d,float v,float a,bool rear){
 float t=v*82,q=t+.79f*sn(a*3+d*.91f+t*.2f)+.69f*sn(a*2+t*.28f)+3*sn(.67f*a+.26f*t);
 float limit=.95f*S(82,59,t)+.74f*S(0,28,t);
 float mask=S(2.69f,.94f,ridges(q+1.83f*d,14.72f))*S(.51f,.16f,cs(a+1.4f))*sat(limit);
 mask=max(mask,S(2.13f,.81f,ridges(t+.8f*sn(a*3+d)+3.1f*a,27))*S(71,32,t));
 V col=mix(mango,gold,.53f+.32f*cs(a));
 col=mix(col,cream,max(S(73,82,t),S(.51f,.99f,cs(a-1.48f))));
 return mix(col,umber,mask);
}
void muscle(V A,V B,V C,V D,float d,bool rear){
 // Three smooth sweeps through the elbow or the knee and hock. Use the
 // bisectors for tangent continuity, keeping a pronounced extensor side.
 auto curve=[&](float t){
   float k=rear?.42f:.46f,j=rear?.74f:.88f;
   if(t<k)return cubic(A,mix(A,B,.43f),B-(C-A)*.103f,B,t/k);
   if(t<j)return cubic(B,B+(C-A)*.103f,C-(D-B)*.084f,C,(t-k)/(j-k));
   return cubic(C,C+(D-B)*.084f,mix(C,D,.61f),D,(t-j)/(1-j));
 };
 s.grid(45,86,DOG,[&](float u,float v){
   V p=curve(v),z=unit(curve(v+.001f)-curve(v-.001f)),x=unit(cross(z,cross(axes.x,z))),y=cross(z,x);
   float a=(u-.5f)*tau;
   float r=rear?path(v,{{0,14},{.14f,17},{.32f,14},{.48f,10},{.61f,8},{.71f,6.16f},{.91f,5.34f},{1,5.88f}})
               :path(v,{{0,11},{.15f,13.51f},{.3f,12.19f},{.45f,9},{.59f,9.55f},{.78f,7.39f},{.88f,6.38f},{1,6.09f}});
   float w=r*(1+.34f*g(v,.23f,.27f));
   return Point(p+x*(d*r*cs(a))+y*(w*sn(a)),limbColor(d,v,a,rear),a*9,v*82);
 },true);
}
void paw(V p,float d,bool rear,float pitch,float twist,float spread){
 float r=rear?.89f:1;
 Local layer(s,pose(p,atan2f(axes.z.x,axes.z.z)+d*(.09f+.13f*spread),pitch,d*twist));
 s.grid(31,19,DOG,[&](float u,float v){
   float a=tau*u,b=(v-.5f)*pi;
   V pt=V(8.28f*sn(a)*cs(b),6.4f*sn(b),9.31f*cs(a)*cs(b))*r;
   return Point(pt,mix(cream,mango,S(-2,5,pt.y)*S(5,-1,pt.z)),51*u,21*v);
 },true);
 s.egg({0,-5.7f*r,-.92f},{5.82f*r,1.56f*r,4.5f*r},rgb(0x653a39),LASH,19,9);
 for(int i=0;i<4;i++){
   float x=(i-1.5f)*(4.07f+.84f*spread),q=abs(i-1.5f),z=10.1f-1.62f*q;
   V t=V(x,-2.2f,z)*r;
   Frame ax=pose({},.052f*x,.08f*spread);
   s.egg(t,V(2.94f,4.11f,4.68f)*r,mix(cream,rgb(0xe4b579),.24f*q),HAIR,17,9,ax);
   s.egg(t+V(0,-3.44f,1.29f)*r,V(2.12f,1.14f,2.21f)*r,rgb(0x663a3c),LASH,11,7,ax);
 }
}
void legs(){
 for(int j=0;j<2;j++){
   float d=2*j-1,phase=cycle+pi*j,ft=f+1.5f*d,t=frac(phase/tau+.03f);
   V pin=bank(d*16.22f,7.23f,4.1f*d);
   V upper=axes(d*15.1f,2,4);
   float fly=S(12,26,ft),paddle=S(53,68,f);
   V point=axes(d*(16.22f+3.19f*air),path(ft,{{0,-67},{13,-66},{17,-48},{22,-39},{26,-37},{33,-40},{42,-49},{49,-56},{57,-64},{66,-53}}),
                  path(ft,{{0,2},{13,7},{18,14},{23,34},{27,59},{33,71},{42,60},{48,44},{55,10},{64,-11}}));
   point=mix(pin,point,fly);
   float y=path(t,{{0,-8},{.15f,-11},{.37f,-52},{.51f,-62},{.7f,-31},{.86f,-13},{1,-8}});
   float z=path(t,{{0,64},{.11f,65},{.34f,31},{.53f,-17},{.68f,-11},{.81f,21},{1,64}});
   V stroke=axes(d*(17+6*sn(t*tau-.35f)),y,z);
   point=mix(point,stroke,paddle);
   float turn=path(ft,{{0,0},{16,0},{23,.89f},{31,.10f},{42,.35f},{51,1.08f},{60,1.39f}});
   turn=mix(turn,path(t,{{0,.02f},{.15f,.14f},{.4f,1.21f},{.58f,1.98f},{.74f,1.41f},{.92f,.21f},{1,.02f}}),paddle);
   V wrist=point+axes.z*(-7*cs(turn))+Y*(7*sn(turn)+3.78f);
   V elbow=bend(upper,wrist,axes.dir({d*.12f,-.62f,-1}),36.4f,36.3f);
   muscle(upper+Y*7,elbow,wrist,point,d,false);
   paw(point,d,false,turn,.14f*air+paddle*(.21f+.26f*sn(t*tau)),air+paddle*window(.02f,.12f,.48f,.61f,t));
   hands[j]=point;
   float hind=S(22,33,f+1.45f*d);
   V hp=bank(d*16.68f,6.4f,-91.06f+d*5.03f),ha=hip+axes.x*(d*13.87f);
   float ky=path(ft,{{0,-66},{21,-62},{27,-52},{34,-20},{46,-21},{59,-43}}),kz=path(ft,{{0,11},{21,-30},{28,-60},{36,-76},{49,-56},{63,-16}});
   hp=mix(hp,ha+axes.dir({d*3,ky,kz}),hind);
   hp=mix(hp,ha+axes.dir({d*2.9f,-38+16*sn(phase-1),-32+23*cs(phase)}),swim);
   float tilt=hind*(2.61f+.34f*sn(.28f*ft));
   V hock=hp+axes.dir({0,17.4f,-13.6f+7.09f*hind});
   V knee=bend(ha,hock,axes.dir({d*.11f,-.7f,1}),39,37);
   muscle(ha+Y*8,knee,hock,hp,d,true);
   paw(hp,d,true,tilt,.22f*hind,.3f*hind);
   heel[j]=hp;
 }
}
