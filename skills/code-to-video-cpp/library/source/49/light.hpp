namespace cabinet { V focusCrossing(Stage&,V,V,V); }
#pragma once
V Stage::background(float x,float y){
 return mix(zenith,horizon,s(.12,.78,y/rh));
}
V Stage::material(int m,V p,V n,V eye,V col,V uv,int x,int y,float z){
 if(m==BRIGHT||m==FOG)return col;
 if(id=='d'&&m==SLATE)return booth::stage(*this,p);
 if(id=='d'&&m==LETTER)return booth::wall(p);
 if(m==TOP||m==BOTTOM||m==GLASS)return mirror(m,p,n,-eye,z);
 if(dot(n,eye)<0)n=-n;
 float o=ao(x,y,n,z),sh=shade(p,n),nv=sat(dot(n,eye)),back=pow4(1-nv),gloss=.15f,spec=7;
 V d=reflect(-eye,n),extra{},hot{1,.93f,.77f};
 if(m==SKIN){
   float pore=noise(uv*104),blush=noise(uv*11);
   col=col*(1+.041f*pore+.028f*blush);spec=16;
   extra=col*(.083f*sq(1-nv)+.078f*sat(1-dot(n,lamp)));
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
 if(m==SLATE){
   float vein=noise(uv*5)+.24f*noise(uv*14);
   col=col*(1+.047f*vein+.056f*sin(uv.z*11+uv.x*14+vein*4)+.036f*noise(uv*71));
   spec=24;gloss=.42f;extra=sky*(.12f+.25f*sq(1-nv))*s(.1f,.67f,d.y);
 }
 if(m==SLATE&&id=='c'&&p.y<1.247f){
    for(auto q:prints){
       float t=sq((p.x-q.x)/.139f)+sq((p.z-q.z+.052f)/.246f);
       float open=sat((q.y-.113f*(4-q.z)-.054f)*9);
       col=col*(1-(.781f-.413f*open)*expf(-t));
    }
    float u=sq((p.x-prints[0].x-.14f)/.324f)+sq((p.z-prints[0].z)/.39f);
    col=col*(1-.24f*expf(-u));
 }
 if(m==CARVED){
   float ch=noise(uv*V{18,4.7f,7});
   float g=uv.x*162+uv.z*147+ch*8+.61f*noise(uv*66);
   float gouge=cosf(g)+.63f*sinf(g*1.3f);
   float nick=noise(uv*V{39,22,15});
   col=mix(col,rgb(0xcaa16b),.48f*s(.537f,.781f,nick+.161f*gouge));
   col=col*(1+.054f*gouge+.063f*ch+.071f*noise(uv*147));
   n=norm(n+V{.032f*gouge,.053f*nick,.016f*ch});spec=21;gloss=.181f;
 }
 if(m==VELVET){
   float fuzz=noise(uv*277),c=cosf(uv.z*442+uv.y*118);
   col=col*(1+.121f*fuzz+.051f*c);extra=V{.89f,.341f,.318f}*(41.f*sq(1-nv)+12*fuzz);spec=0;
 }
 if(m==CLOTH){
   col=col*(1+.034f*cosf(uv.z*230)+.055f*noise(uv*86));
   extra=col*sq(1-nv)*.17f;spec=2;
 }
 float nl=dot(n,lamp);
 float bounce=.5f+.5f*n.y;
 V skyfill=mix(ground,sky,bounce)*(ambient/146.f)+gray(fill*sat(.22f+.78f*nv));
 float glint=pow16(sat(dot(norm(eye+lamp),n)));
 float roll=glint*mix(1.f,pow8(glint),gloss);
 float rim=sq(sat(dot(n,norm(V{.77f,.64f,-.59f}))));
 V light=skyfill*sq(o)+key*(sh*sat((nl+.17f)/1.17f)*(.4f+.6f*o))+edge*((.15f+.85f*back)*rim*o);
 V res=col*sqrt3(light)+extra*o+hot*(spec*roll*sh*o)+edge*(49*back*o);
 if(id=='a'&&(m==VELVET||m==METAL||m==WOOD||m==GLAZE))res=cabinet::focusCrossing(*this,p,eye,res);
 return mix(res,fogColour,s(fogStart,fogEnd,z-focus)*fogAmount);
}
void Stage::finish(){}
