#pragma once
V Stage::background(float x,float y){
 return mix(zenith,horizon,s(.12,.78,y/rh));
}
V Stage::material(int m,V p,V n,V eye,V col,V uv,int x,int y,float z){
 if(m==BRIGHT||m==FOG)return col;
 if(dot(n,eye)<0)n=-n;
 float o=ao(x,y,n,z),sh=shade(p,n),nv=sat(dot(n,eye)),back=pow4(1-nv),gloss=.15f,spec=7;
 V d=reflect(-eye,n),extra{},hot{1,.93f,.77f};
 if((m==PAPER||m==EDGE)&&!control){
    float fox=noise(uv*111)+noise(uv*48)*.37f;
    col=col*(1+.071f*fox-.056f*s(.58f,.81f,fox));
    spec=0;extra=col*(.135f*sat(-dot(lamp,n))+.11f*back);
    if(m==EDGE)extra+=col*.143f;
 }
 if(m==GRAIN){
   float amt=col.x;
   float sky=sat(dot(n,lamp));
   if(control){
     float resin=pow8(sat(dot(d,lamp)));
     V c=mix(rgb(0xfcd399),rgb(0x733715),sat(amt));
     return c*(.624f+.396f*sky*sh)+gray(151*resin*sh+73*back);
   }
   float filter=clamp(cam.focal*.5f/(z*132)*(.491f+.622f*nv),.43f,1.f);
   float sand=noise(uv*64),dust=noise(uv*113)*filter,tuft=noise(uv*24);
   float dark=amt+.246f*sand+.188f*dust+.177f*tuft;
   float t=s(.063f,.837f,dark);
   float sparkle=s(.391f,.78f,dust+.47f*sand);
   V amber=mix(rgb(0xffdf9a),rgb(0xb76224),sat(.43f*amt+.473f*sand));
   V umber=rgb(0x22131a)*(.641f+1.26f*sky*sh)+rgb(0xa15620)*(sparkle*sh+.36f*sat(tuft));
   V c=mix(amber,umber,t)*(.71f+.291f*o)*(.731f+.289f*sh)+V{32,16,6}*back;
   return mix(c,fogColour,s(fogStart,fogEnd,z-focus)*fogAmount);
 }
 if(m==RUBBER){
    spec=24;gloss=.229f;
    extra=gray(14*back+13*sat(d.y));
 }
 if(m==EYE){
   float g=s(.065,.018,len2(d-norm(V{-.46,.66,1})));
   float a=s(.025,.005,len2(d-norm(V{.76,.17,1})));
   extra=hot*(g*278+a*180)+sky*(.16f*sat(d.y)+.2f*back);spec=55;gloss=.96;
 }
 if(m==METAL){
   float k=1.8f*d.y+.32f*d.x;
   float path=.12f+.54f*s(-.45,.5,k)+.53f*bell((k+.55f)*12)+.68f*bell((k-.64f)*8);
   extra=col*path*(.45f+.36f*o);spec=121;gloss=.84;col=col*.59f;
 }
 if(m==WOOD){
   float c=noise(V{uv.x*1.5f,uv.y*13,uv.z*12});
   float t=uv.y*119+uv.z*129+c*4;
   col=col*(1+.067f*c+.042f*cosf(t)+.03f*noise(uv*120));
   gloss=.65;spec=15;
 }
 if(m==GLAZE){gloss=.86;spec=74;extra=sky*sat(d.y-.28f)*.145f;}
 if(m==CLOTH){
   col=col*(1+.034f*cosf(uv.z*230)+.055f*noise(uv*86));
   extra=col*sq(1-nv)*.17f;spec=2;
 }
 if((m==FELT||m==COAT||m==FLUFF)&&!control){
   float n1=noise(uv*76),n2=noise(uv*146),n3=noise(uv*12);
   n=norm(n+V{.126f*n2,.146f*n1,.081f*n3});
   col=col*(1+.138f*n1+.106f*n2+.098f*n3-.145f*s(.39,.82,n2));
   extra=col*(.106f*sq(1-nv))+edge*(41*sq(1-nv));spec=0;
 }
 float nl=dot(n,lamp);
 float bounce=.5f+.5f*n.y;
 V skyfill=mix(ground,sky,bounce)*(ambient/146.f)+gray(fill*sat(.22f+.78f*nv));
 float glint=pow16(sat(dot(norm(eye+lamp),n)));
 float roll=glint*mix(1.f,pow8(glint),gloss);
 float rim=sq(sat(dot(n,norm(V{.77f,.64f,-.59f}))));
 V light=skyfill*sq(o)+key*(sh*sat((nl+.17f)/1.17f)*(.4f+.6f*o))+edge*((.15f+.85f*back)*rim*o);
 V res=col*sqrt3(light)+extra*o+hot*(spec*roll*sh*o)+edge*(49*back*o);
 return mix(res,fogColour,s(fogStart,fogEnd,z-focus)*fogAmount);
}
void Stage::finish(){
 if(id!='c')return;
 int step=max(1,int(w/682.f+.5f));
 for(int i=0;i<int(image.size());i++){
   V a=image[i];float lum=.25f*a.x+.6f*a.y+.15f*a.z;
   auto& b=depths[i];float line=0;
   if(b.coc<1.31f&&i>w*step&&i<w*(h-step)-step)for(int k:{-step,step,-step*w,step*w}){
     line=max(line,s(.057f,.263f,depths[i+k].z-b.z));}
   float silver=mix(lum,19.f,line*.87f);
   image[i]=V{1.009f,.987f,.934f}*(silver*1.067f-6.74f);
 }
}
