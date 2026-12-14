#pragma once
namespace lathe {
// Reflection of the workshop's roof glazing, long tungsten soft boxes and floor.
// Local coordinates drive defects and are carried along with the pressed metal.
V metal(int m,V p,V n,V eye,V col,V uv,float aoF,float shadow,V lamp){
 float oxide=noise(uv*12);
 float tooth=noise(uv*108),scrape=noise2(uv.x*27+uv.z*24,uv.y*142+uv.z*18);
 float tarnish=1.f;
 if(!control){
   n=norm(n+V{tooth*.012f,oxide*.026f+scrape*.017f,.012f*scrape});
   tarnish=.93f+.089f*oxide+.043f*scrape+.033f*tooth;
   if(m==METAL||m==METALDARK){
    float verdigris=s(.37f,.97f,oxide+.26f*tooth+.22f*noise(uv*5));
    col=mix(col,rgb(0x3b8570),verdigris*.71f);
   }
 }
 V r=reflect(-eye,n);
 float nv=sat(dot(eye,n)),grazing=pow4(1-nv);
 float lampSpec=sat(dot(n,norm(eye+lamp)));
 float nl=sat(dot(n,lamp)*.88f+.12f)*shadow;
 float compact=m==GOLD?.2f:m==STEEL?.37f:m==METALDARK?.49f:.69f;
 V reflectance=mix(col,gray(243),.49f*grazing);
 float rough=.011f+.064f*compact;
 auto panel=[&](V dir,float dx,float dy,float soften){
  M b=orient(dir);V v=b.inv(r);if(v.z<.08f)return 0.f;
  float x=abs(v.x/v.z),y=abs(v.y/v.z);
  return s(dx+soften,dx-soften,x)*s(dy+soften,dy-soften,y);
 };
 float north=panel({-.86f,.61f,.19f},.39f,.9f,rough*2.3f);
 float south=panel({1,.33f,-.41f},.32f,1.42f,rough*2.6f);
 float lampPanel=panel({.43f,.64f,1},.39f,.26f,rough*2.3f);
 float strip=panel({-.19f,.16f,1},.93f,.026f,rough);
 float floor=s(.035f,-.8f,r.y);
 float window=panel({-.16f,1,-.3f},2.6f,.21f,rough*2.f);
 V reflection=V{.41f,.62f,1.08f}*(north*1.32f+window*.86f)
              +V{1.6f,1.06f,.57f}*(south*1.47f+lampPanel*.86f+strip*.42f)
              +V{.29f,.147f,.08f}*floor;
 if(control)reflection=gray(.26f);
 V base=col*V{1.03f,.95f,.81f}*((.19f+.55f*sqrtf(nl)+.077f*(n.y+1))*aoF);
 V glow=V{1,.854f,.67f}*(335*pow16(pow4(lampSpec))*shadow);
 return (base+reflectance*reflection*powf(aoF,1.54f))*tarnish+glow;
}
V walnut(V p,V c){
 float a=p.x+.43f*p.z,b=p.z-.14f*p.x;
 float wind=noise2(a*.61f,b*1.71f)+.5f*noise2(a*.4f,b*.83f);
 float rings=sinf(84*b+18*wind+3*sinf(13*b)+noise2(a*3,b*78));
 float r=pow4(sat(rings));
 float grain=noise2(a*2.7f,b*97.f);
 float boards=abs(frac(b*.81f)-.5f);
 return c*(.933f+.12f*wind-.16f*r+.12f*grain+.16f*noise2(a*.31f,b*17))*(.44f+.56f*s(.0f,.009f,boards));
}
}
