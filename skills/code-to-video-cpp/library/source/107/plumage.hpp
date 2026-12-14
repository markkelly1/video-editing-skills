// Independent sewn skins, glass eyes, articulated lids and split bills.
// Local coordinates survive every turn of the puppet's armature.
Axis headFrame(float yaw,float pitch,float tilt){
 auto turn=[&](V v){return ry(rx(rz(v,tilt),-pitch),yaw);};
 return {turn(X),turn(Y),turn(Z)};
}
template<class P>void quill(P& g,int m,V root,V mid,V tip,V across,V outward,float width,float bend=1.f){
 V d=norm(tip-root);
 across=norm(across-d*dot(across,d));
 V front=cross(d,across);
 if(dot(front,outward)<0)front=-front;
 g.patch(m,8,13,[&](float u,float v){
  float s=u*2-1;
  float w=sqrtf(max(0.f,sinf(pi*v)))*(.681f+.56f*v);
  float rachis=1-fabsf(s);
  V p=mix(mix(root,mid,v),mix(mid,tip,v),v);
  float notch=1-.075f*sq(s)*q4(sinf(28*v));
  return p+width*w*(across*(s*notch)+front*(.237f*bend*rachis+.071f*sat(1-4*abs(s))));
 });
}
template<class P>void eye(P& g,V socket,Axis a,float r,float blink,int k,bool canary,float surprise){
 // Blink by rotating both lids over the cornea. The iris remains round.
 V dims={.783f*r,r,.492f*r};
 auto patchPoint=[&](float u,float b,float swell){
  float alpha=pi*(u-.5f),c=cosf(alpha);
  V v(sinf(alpha),c*sinf(b),c*cosf(b));
  return socket+a*(dims*v*swell);
 };
 int glass=canary?(k>0?honeyR:honeyL):(k>0?crystalR:crystalL);
 g.grid(glass,35,27,[&](float u,float v){
  float x=pi*(u-.5f),b=pi*(v-.5f);
  V n(sinf(x),cosf(x)*sinf(b),cosf(x)*cosf(b));
  return Pt{socket+a*(dims*n),norm(a*V(n.x/dims.x,n.y/dims.y,n.z/dims.z)),n.x,n.y};
 });
 for(int side:{-1,1}){
  auto seam=[&](float u){
   float raise=-.084f+.21f*sq(2*u-1);
   return mix(side>0?1.275f+.181f*surprise:-1.282f,raise,blink);
  };
  g.patch(canary?amber:white,31,9,[&](float u,float v){
   return patchPoint(u,mix(seam(u),side*.559f*pi,v),1.083f);
  });
  g.tube(side>0?eyeliner:canary?amber:eyeliner,[&](float u){
   return patchPoint(u,seam(u),1.105f);
  },r*(side>0?.057f:.029f),32,7);
 }
}
template<class P>void billPair(P&g,V hinge,Axis a,float width,float length,float gape){
 // The commissure curves up around the cheeks. The lower half hinges at the back.
 auto profile=[&](float u,float v,int side,float collar){
  float x=sinf(tau*u),y=cosf(tau*u);
  float w=width*sqrtf(max(0.f,1-v*v))*(.926f+.24f*sinf(pi*v));
  float smile=.176f*sq(x)*width*(1-v)-.086f*width*v*v;
  float b=side>0?.302f:.231f;
  float height=side*width*b*sqrtf(max(0.f,1-v*v))*(1+.79f*y);
  V local={w*x,smile+height,length*v};
  if(side<0)local=rx(local,gape);
  local.y+=side*.019f*width;
  return hinge+a*local*collar;
 };
 for(int s:{-1,1}){
  g.patch(s<0?beakTip:bill,42,20,[&](float u,float v){return profile(u,v,s,1);},true);
  for(int k:{-1,1})if(s>0){
   V nostril=profile(k*.089f,.479f,s,1.024f);
   g.ell(beakTip,nostril,{width*.074f,width*.022f,width*.123f},14,8,a);
  }
 }
 // Membrane between the bill halves and a small rosy tongue.
 g.patch(mouth,28,14,[&](float u,float v){
  float w=.888f*sqrtf(max(0.f,1-v*v));
  V p(width*w*cosf(tau*u),width*w*.101f*sinf(tau*u),v*length*.914f);
  p.y-=.114f*width*v*v;
  if(p.y<0)p=rx(p,gape*.852f);
  return hinge+a*p;
 },true);
 if(gape>.055f){
  Axis b={a.x,a*rx(Y,gape),a*rx(Z,gape)};
  V p=hinge+b*V(0,-width*.022f,length*.687f);
  g.ell(tongue,p,{.472f*width,.097f*width,.248f*length},20,9,b);
 }
}
V facePoint(float longitude,float latitude){
 float y=sinf(latitude),c=cosf(latitude),x=sinf(longitude)*c,z=cosf(longitude)*c;
 float cheeks=bell((y+.232f)*3.66f);
 float jaw=sm(.34f,-1.f,y);
 x*=1+.065f*cheeks-.119f*jaw;
 z*=1+.085f*cheeks*sm(.125f,.853f,z)-.044f*jaw;
 float socket=bell((fabsf(x)-.363f)*5.61f)*bell((y-.036f)*5.12f)*sat(z);
 return {x,y,z-.039f*socket};
}
template<class P>void cheekAndCrown(P&g,V origin,Axis a,V radii,bool canary){
 auto point=[&](float longitude,float latitude,float scale=1.f){
  return origin+a*(radii*facePoint(longitude,latitude)*scale);
 };
 g.patch(canary?canaryFace:penguinFace,100,55,[&](float u,float v){
  return point(tau*(u-.5f),pi*(v-.5f));
 },true);
 for(int k:{-1,1}){
  // Overlap tapered vanes at the edge of the cheek and around the nape.
  for(int i=0;i<19;i++){
   float row=(i+.5f)/19,latitude=mix(.311f,-.833f,row);
   float w=canary?.708f:.74f;
   float lambda=w+.153f*bell((row-.554f)*4.61f)+.032f*rng(693+i*k);
   if(canary)lambda-=.071f;
   auto tip=point(k*(lambda+.177f),latitude-.082f+.029f*rng(21*i),1.007f);
   auto root=point(k*(lambda-.16f),latitude+.081f,.991f);
   auto mid=point(k*(lambda+.014f),latitude+.012f,1.036f);
   quill(g,canary?(i<6?sunVane:saffronVane):ivoryVane,root,mid,tip,a.y,norm(mid-origin),radii.y*.041f);
  }
  for(int i=0;i<8;i++){
   float ang=1.142f+.241f*i;
   quill(g,canary?sunVane:blackVane,
      point(k*ang,.095f,.985f),point(k*(ang+.043f),-.217f,1.098f),
      point(k*(ang+.13f),-.467f,1.008f),a*V(cosf(ang),0,-k*sinf(ang)),
      a*V(k*sinf(ang),0,cosf(ang)),radii.x*.137f,.681f);
  }
 }
}
V glassColour(const Show&q,Hit h){
 bool canary=h.m==honeyL||h.m==honeyR;
 int k=h.m==crystalR||h.m==honeyR?1:-1;
 float x=h.u,y=h.v;
 float dx=canary?-.13f*q.phrase+.092f*sinf(q.f*.23f):-.29f*q.lookLeft+.091f*q.cheer;
 float dy=canary?.143f*q.phrase:.298f*q.glanceUp+.141f*q.cheer;
 float u=x-dx+k*.021f,v=y-dy;
 float r=rad(u,v*.91f),a=atan2f(v,u);
 float spokes=.13f*sinf(37*a+r*21)+.087f*sinf(71*a+r*7.11f);
 V rim=canary?V(.351f,.134f,.016f):V(.069f,.203f,.297f);
 V iris=V(.031f,.018f,.021f)+rim*(.7f+spokes)*(.36f+.99f*sm(.651f,-.61f,v));
 iris=mix(iris,V(.011f,.005f,.013f),sm(.692f,.81f,r));
 V c=mix(V(.009f,.004f,.009f),iris,sm(.483f,.548f,r));
 c=mix(c,V(.92f,.867f,.714f),sm(.839f,.871f,r));
 c*=.427f+.655f*sm(1.f,.492f,y);
 c+=V(.084f,.122f,.179f)*sm(.592f,.927f,y);
 c+=V(1.61f,1.8f,2.09f)*sm(.186f,.096f,rad(u+.203f,v-.289f));
 c+=V(1.29f,.862f,.41f)*sm(.115f,.041f,rad(u-.29f,v+.193f));
 return c*(.866f+.134f*h.ao);
}
V finishPuppet(const Show&q,Hit h,V key){
 if(h.m==crystalL||h.m==crystalR||h.m==honeyL||h.m==honeyR)return glassColour(q,h);
 float u=h.u,v=h.v;
 float rim=q4(h.fres),direct=h.sh*sat(dot(h.n,key));
 float front=sat(abs(h.n.z)+.21f*h.n.y);
 float spin=(u-.5f)*tau,pitch=(v-.5f)*pi;
 V c;
 if(h.m==penguinFace||h.m==canaryFace||h.m==tuxedo||h.m==belly){
  bool chick=h.m==canaryFace||h.m==belly;
  V p=facePoint(spin,pitch);
  float x=fabsf(p.x),y=p.y;
  float barb=noise(257*u+28*v,57*v)+.441f*noise(513*u-36*v,91*v);
  float down=noise(81*u+v*13,23*v);
  float amount;
  if(h.m==penguinFace||h.m==canaryFace){
   // Down follows the contour of the two cheek lobes and dissolves at the temples.
   float lobe=rad((x-.365f+.09f*y)/.442f,(y+.163f)/.733f);
   float bridge=rad(x/.667f,(y+.576f)/.457f);
   float d=min(lobe,bridge)-.034f*barb-.027f*down;
   amount=sm(1.084f,.953f,d)*sm(.191f,.477f,p.z);
   if(!chick){
    c=mix(V(.015f,.031f,.068f)+V(.011f,.029f,.043f)*sat(y+.27f),V(.974f,.917f,.806f),amount);
    c+=V(.177f,.072f,.038f)*q.cheer*bell((x-.554f)*5.21f)*bell((y+.242f)*7.4f)*sat(p.z);
   }else{
    c=mix(V(1.19f,.509f,.026f),V(1.32f,.944f,.348f),amount);
    float orange=bell((x-.551f)*6.23f)*bell((y+.244f)*7.2f)*sat(p.z);
    c=mix(c,V(1.29f,.235f,.021f),orange);
   }
  }else{
   amount=sm(.925f,.812f,rad(p.x/.893f,(y+.111f)/.977f)-.033f*barb-.016f*down)*sm(.123f,.537f,p.z);
   c=chick?mix(V(1.04f,.537f,.017f),V(1.17f,.947f,.529f),amount):
           mix(V(.011f,.026f,.063f),V(1.08f,1.012f,.862f),amount);
  }
  c*=1+.049f*barb+.028f*down;
 }else if(h.m>=blackVane&&h.m<=bronzeVane){
  V tinctures[]={V(.02f,.043f,.092f),V(.058f,.104f,.161f),V(.933f,.877f,.771f),
                 V(1.28f,.418f,.021f),V(1.201f,.823f,.094f),V(.983f,.173f,.009f)};
  c=tinctures[h.m-blackVane];
  float w=abs(u-.5f),rib=sm(.066f,.011f,w);
  float vane=.064f*sinf(122*v-19*w)+.049f*noise(13*u,77*v);
  c*=.773f+.241f*v+.213f*rib+vane;
  c+=V(.052f,.041f,.018f)*rib;
 }else if(h.m==eyeliner)return V(.013f,.004f,.009f)*h.ao;
 else if(h.m==tongue)return finish(h,key,V(.594f,.081f,.105f),.021f,.43f);
 else if(h.m==mouth)return V(.041f,.003f,.012f)*h.ao;
 else if(h.m==footSkin||h.m==beakTip)return finish(h,key,h.m==footSkin?V(.95f,.349f,.024f):V(.891f,.184f,.012f),.025f,.416f);
 else if(h.m==buckle)return brightMetal(h,key,V(.936f,.494f,.081f),.768f);
 else c=V(.483f,.019f,.029f);
 V fill=V(.241f,.209f,.254f)+V(.242f,.259f,.287f)*front;
 V lit=V(1.109f,.976f,.849f)*direct*.713f;
 return (c*(fill+lit)+V(.193f,.183f,.169f)*rim+V(.019f,.027f,.044f)*sat(h.n.y))*h.ao;
}
