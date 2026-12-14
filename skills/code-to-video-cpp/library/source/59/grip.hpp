#pragma once
// In namespace pit. Inward pressure and individual finger contacts share this mould.
// The fingers follow an arc-length table around its rolled front corners.
struct Grip {
 float t;bool hard;
 float clampForce(float d)const {
  if(hard)return 0;
  return d<0?(.16f+.84f*window(.65f,.796f,.883f,.981f,t)):(.22f+.67f*window(.704f,.855f,.933f,.995f,t));
 }
 float high(float d)const {return d<0?-13+5*sn(t*18):19+4*cs(t*15);}
 float digitY(float d,int j)const {return high(d)+27-18.75f*j-1.9f*sq(j-1.45f)+1.38f*sn(29*t+2*j+d);}
 V mould(V p)const {
   float d=p.x<0?-1:1,a=clampForce(d),x=abs(p.x),y=p.y,z=p.z;
   float h=high(d);
   float blend=S(-51,51,p.x),wide=mix(clampForce(-1),clampForce(1),blend),ch=mix(high(-1),high(1),blend);
   float force=wide*g(y,ch,61)*g(z,61,143);
   float into=force*(d<0?51:44)*powf(min(1.f,x/109.f),1.29f);
   float dent=0;
   if(z>49&&x<104){
    for(int j=0;j<4;j++){
     float f=digitY(d,j)+12*(1-x/100);
     dent+=g(y,f,11)*g(x,63,33)*S(49,102,z)*S(0,29,x)*S(104,94,x);
    }
   }
   return V(p.x-d*into,y+copysignf(19*wide*S(25,109,abs(y))*g(p.x,0,109),y),
     z+copysignf(21*wide*g(x,0,91)*S(17,106,abs(z))*g(y,ch,88),z)-a*7*dent);
 }
 V wrist(float d)const{return V(d*(133-29*clampForce(d)),high(d)-93,68);}
 void hand(Film&s,float d)const{
  V skinTone=mix(skin,chalk,.55f),flushed=rgb(0xe7b199),dust=mix(skin,chalk,.81f);
  float h=high(d),f=clampForce(d);
  V base=wrist(d);
  // Shape the heel of the palm and a flared knuckle row. Vary the section axes
  // along the line from wrist to metacarpals so the thumb emerges from a web.
  auto palm=[&](float u,float v){
    float a=u*tau;
    float closure=sqrtf(pos(1-sq(S(.886f,1,v))));
    float z=62+3*v+(22+14*sn(pi*v))*cs(a)*closure;
    float y=base.y+127*v-12*cs(a)*sn(pi*v);
    float pad=(25+6*sn(pi*v))*closure;
    V q=mould(V(109*d,y,z));
    q.x+=d*(12+pad*.62f*sn(a));
    q.z+=5+12*v;
    return mix(base+V(d*23*sn(a),0,25*cs(a)),q,S(-.29f,.249f,v));
  };
  s.grid(35,23,FACE,[&](float u,float v){return Point(palm(u,v),mix(flushed,skinTone,.31f+.63f*v),u*162,v*117);},true);
  // Folded thumb with separate thenar pad, carpometacarpal joint and distal pad.
  V thumbRoot=mould({d*109,h-32,55})+d*X*13;
  V thenar=mould({d*109,h-1,54})+d*X*14;
  s.egg(thenar,{16,40,21},skinTone,FACE,21,13);
  V thumbArch=mould({d*109,h+24,32})+d*X*16;
  V thumbMid=mould({d*109,h+52,45})+d*X*11;
  V thumbTip=mould({d*109,h+63,69})+d*X*10;
  s.thread([&](float u){return cubic(thumbRoot,thumbArch,thumbMid,thumbTip,u);},[&](float u){return 21-11*u;},skinTone,FACE,23,13);
  s.egg(thumbTip,{10,11,10},dust,FACE,15,9);
  s.egg(thumbTip+V(d*8,2,0),{3,6,8},chalk,CREAM,12,7);
  for(int j=0;j<4;j++){
    float y=digitY(d,j),radius=9.2f-.46f*j;
    float q0=10-j*2.f,span=(j==0?71:j==1?77:j==2?71:57);
    float yend=y+11-2*j+2.6f*sn(15*t+j+d);
    auto pad=[&](float q,float yShift=0.f){
      float a=clamp(q/19.f,0.f,pi*.5f);
      V p(90+19*cs(a)-pos(q-19*pi*.5f),y+yShift,91+19*sn(a)-pos(-q));
      p.y+= (yend-y)*S(q0,q0+span,q);
      p.x*=d;return mould(p);
    };
    auto norm=[&](float q){return unit(cross(pad(q,1)-pad(q,-1),pad(q+1)-pad(q-1)))*d;};
    auto line=[&](float q){return pad(q)+norm(q)*(radius*.873f);};
    // Invert deformed arc length independently for each finger.
    float path[45];path[0]=q0;
    for(int i=1;i<=44;i++){
      float q=path[i-1];float delta=len(line(q+.54f)-line(q-.54f));
      path[i]=min(115.f,q+span/44.f*1.08f/max(delta,.53f));
    }
    auto at=[&](float u){
      float k=clamp(u*44,.0f,43.9999f);return mix(path[int(k)],path[int(k)+1],frac(k));
    };
    auto pressure=[&](float u){return 1.86f*g(u,.392f,.146f)+1.51f*g(u,.716f,.117f)-1.24f*S(.796f,1,u);};
    auto centre=[&](float u){float a=at(u);return line(a)+norm(a)*pressure(u);};
    V mcp=centre(0);
    V start=mould({d*109,y-8,63})+d*X*17;
    s.thread([&](float u){return bez(start,mcp+V(d*4,-2,-9),mcp,u);},[&](float u){return mix(radius*1.53f,radius*1.04f,u);},skinTone,FACE,12,12);
    s.grid(14,34,FACE,[&](float v,float u){
      float a=v*tau;
      V mid=centre(u),along=unit(centre(u+.01f)-centre(u-.01f));
      V across=unit(cross(norm(at(u)),along)),outward=cross(along,across);
      float r=radius*(1-.17f*u+.09f*g(u,.42f,.081f)+.06f*g(u,.74f,.068f)-.34f*S(.938,1,u));
      V p=mid+across*(r*sn(a))+outward*(r*cs(a));
      float crease=.25f*g(u,.44f,.022f)+.22f*g(u,.739f,.024f);
      V c=mix(skinTone,dust,.73f*pos(cs(a))+.21f*u);
      return Point(p,c*(1-crease),v*53,u*span);
    },true);
    V tip=centre(1);s.egg(tip,{radius*.79f,radius*.81f,radius*.79f},dust,FACE,17,10);
    s.grid(14,8,CREAM,[&](float u,float v){
     float a=.852f+.147f*u;
     V centreline=centre(a),n=norm(at(a)),tangent=unit(centre(a+.031f)-centre(a-.031f));
     V b=unit(cross(n,tangent));
     float w=(2*v-1)*sqrt(pos(1-sq(2*u-1)));
     return Point(centreline+b*(w*radius*.58f)+n*(radius*(.914f-.186f*w*w)),mix(rgb(0xe9ac9b),chalk,.54f+.27f*u),u,v);
    });
  }
 }
};
