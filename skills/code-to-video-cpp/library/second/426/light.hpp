#pragma once
// Hold atmospheric colour in the shadows. Distant practicals light only nearby folds.
V Stage::background(float x,float y){
 return mix(zenith,horizon,s(-.14f,.85f,y/rh));
}
V Stage::material(int m,V p,V n,V eye,V col,V uv,int x,int y,float z){
 if(dot(n,eye)<0)n=-n;
 float nv=sat(dot(n,eye));
 float farFade=s(fogStart,fogEnd,z-focus)*fogAmount;
 if(m==BRIGHT||m==LAMP||m==HALO){
   float tooth=noise(uv*104)*.036f;
   return mix(col*((m==LAMP?.714f+.155f*nv:1)+tooth),fogColour,farFade*.61f);
 }
 if(m==CELESTIAL){
   float grain=noise(uv*65)*.08f+noise(uv*22)*.05f;
   float glint=bell((p.x-4.1f)*.83f)*bell((p.y-3.96f)*.81f);
   return (col*(1+grain)+V{39,35,21}*glint);
 }
 float o=ao(x,y,n,z),sh=shade(p,n),back=pow4(1-nv);
 V extra{},hot{1,.81f,.48f};
 float nl=dot(n,lamp);
 // The edge of the paper is undyed pulp. The tooth on the coloured stock follows the sheet.
 float fox=noise(uv*109)+noise(uv*44)*.47f;
 col=col*(1+.086f*fox-.085f*s(.57f,.81f,fox));
 V d=reflect(-eye,n);
 if(m==EDGE&&!control){
    extra+=col*(.218f+.078f*back);
 }
 if(m==METAL||m==FOIL){
   float k=1.8f*d.y+.32f*d.x;
   float path=.08f+.33f*s(-.45,.5,k)+.59f*bell((k+.55f)*12)+.71f*bell((k-.64f)*8);
   extra+=col*path*(.36f+.47f*o);
   col=col*.86f;
   extra+=hot*(129*sh*pow16(sat(dot(norm(eye+lamp),n))));
 }
 if(m==WOOD){
   float c=noise(V{uv.x*1.5f,uv.y*13,uv.z*12});
   float t=uv.y*119+uv.z*129+c*4;
   col=col*(1+.067f*c+.042f*cosf(t)+.03f*noise(uv*120));
 }
 float bounce=.5f+.5f*n.y;
 V skyfill=mix(ground,sky,bounce)*(ambient/146.f)+gray(fill*sat(.22f+.78f*nv));
 float rim=sq(sat(dot(n,norm(V{.73f,.64f,-.57f}))));
 V light=skyfill*sq(o)+key*(sh*sat((nl+.145f)/1.145f)*(.35f+.65f*o))+edge*((.12f+.88f*back)*rim*o);
 float endgrain=(.079f*sat(-nl)+.072f*back);
 V res=col*sqrt3(light)+extra*o+edge*(36*back*o)+col*(endgrain*o);
 V practical{};
 for(int j:tile[(36*y/rh)*64+64*x/rw]){
   const auto& a=glows[j]; V v=a.p-p; float t=len2(v)/sq(a.r);
   if(t>=1.f)continue;
   float facing=sat(.32f+.68f*dot(n,norm(v)));
   practical+=a.col*(facing*sq(1-t)/(1+8*t));
 }
 if(p.x>head.x&&p.x<head.x+3.8f&&abs(p.z)<1.4f){
   V u=p-head;
   float proj=u.x,lightRadius=.16f+.28f*proj;
   float v=(sq(u.z)+sq(u.y+proj*.388f))/sq(lightRadius);
   practical+=V{1,.48f,.13f}*(1.32f*s(3.8f,.45f,proj)*sat(1-v)*sat(dot(n,-norm(u))+.45f));
 }
 res+=practical*(.62f*col+gray(69.f))*(.32f+.68f*o);
 return mix(res,fogColour,farFade);
}
// Warm diffusion, two radii, computed on the luminance of the print.
void Stage::finish(){
 int dw=w/4,dh=h/4;
 vector<V> highlights(dw*dh),a(dw*dh),b(dw*dh);
 for(int y=0;y<dh;++y)for(int x=0;x<dw;++x){
  V sum{};
  for(int j=0;j<4;j++)for(int k=0;k<4;k++){
   V c=image[(y*4+j)*w+x*4+k];
   float value=.60f*c.x+.35f*c.y+.05f*c.z;
   sum+=c*s(202,305,value);
  }
  highlights[y*dw+x]=sum/16;
 }
 for(int radius:{2,6,13}){
  int n=max(1,int(roundf(w*radius/1024.f)));
  for(int y=0;y<dh;y++)for(int x=0;x<dw;x++){
   V c{};
   for(int i=-n;i<=n;i++)c+=highlights[y*dw+clamp(x+i,0,dw-1)]*float(n+1-abs(i));
   a[y*dw+x]=c/sq(n+1);
  }
  for(int y=0;y<dh;y++)for(int x=0;x<dw;x++){
   V c{};
   for(int j=-n;j<=n;j++)c+=a[clamp(y+j,0,dh-1)*dw+x]*float(n+1-abs(j));
   b[y*dw+x]+=c*(bloom/sq(n+1));
  }
 }
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   float u=(x-1.5f)*.25f,v=(y-1.5f)*.25f;int l=max(0,int(u)),r=min(dw-1,l+1),t=max(0,int(v)),e=min(dh-1,t+1);
   image[y*w+x]+=mix(mix(b[t*dw+l],b[t*dw+r],sat(u-l)),mix(b[e*dw+l],b[e*dw+r],sat(u-l)),sat(v-t));
 }
 // Integrate the locomotive lamp cone along the camera ray, clipped by the first solid.
 V rel=cam.eye-head;
 V axis=norm(V{1,-.388f,0});
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
    V ray=cam.axes*V{(2*x+1.f-rw*.5f)/cam.focal,(rh*.5f-2*y-1.f)/cam.focal,-1};
    V u=ray-axis*dot(ray,axis),v=rel-axis*dot(rel,axis);
    float t=-dot(u,v)/len2(u),span=dot(rel+ray*t,axis);
    if(span<-.09f||span>3.36f||t<.01f)continue;
    float r=.117f+.214f*max(0.f,span);
    float d2=len2(v+u*t)/sq(r);
    if(d2>4.f)continue;
    float cross=s(-1.f,1.f,(depths[y*w+x].z-t)/r);
    float beam=cross*s(3.36f,.01f,span)*expf(-d2*1.72f)*s(-.09f,.076f,span);
    image[y*w+x]+=V{103,62,19}*beam;
 }
 bloom=0;
}
