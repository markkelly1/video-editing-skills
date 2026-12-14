 if(m==PILE||m==FIBRE){
  // Clipped loops. Bias of the pile redirects a long silvery reflection.
  float b=uv.z;
  float nap=noise2(uv.x*132+uv.y*74,uv.y*60)+.36f*noise2(uv.x*239,uv.y*296);
  float flow=noise2(uv.x*1.6f,uv.y*1.7f);
  V lean=norm(n+V{.33f+flow*.13f-b*1.08f,.03f,-.21f+nap*.094f+b*.45f});
  float hot=pow8(1-sq(dot(lean,H))),grazing=sq(1-abs(dot(lean,eye)));
  float value=(.12f+.85f*hot+.44f*grazing)*(.55f+.5f*shadow);
  col=col*(.9f+.14f*flow+.16f*nap);
  flash+=mix(rgb(0x388ed0),rgb(0xd6ffff),min(1.f,b*.91f))*(value*(.42f+b*.61f)+rim*.24f+.18f*b);
  spec=.02f;wrap=.25f;
 }
 if(m==SPANGLE){
  float r=len(uv*V{1,1,0});
  float side=control?0:uv.z;
  float pin=s(.14f,.073f,sqrtf(sq(abs(uv.x)-.245f)+sq(uv.y)));
  float thread=pulse(-.29f,-.21f,.21f,.29f,uv.x)*bell(uv.y/.049f);
  float beam=bell(refl.y,.42f+.36f*refl.x,.123f)+.38f*bell(refl.y,-.51f,.082f);
  float strip=bell(abs(refl.x),.62f,.068f),spot=pow8(sat(dot(refl,norm(V{-.39f,.42f,.93f}))));
  float rimlight=s(.79f,.94f,r);
  V luminous=mix(rgb(0x945632),rgb(0xb3f5ff),sat(.57f+.6f*refl.x));
  flash+=(luminous*(.38f*beam+.19f*strip+.24f*spot)+rgb(0xffebb3)*(.28f*rimlight+thread*.32f))*(.38f+.62f*shadow)*(1-.85f*pin);
  col=mix(col,rgb(0xffedc6),side)*(1-.94f*pin);
  trans=.1f;spec=.2f;gloss=.92f;
 }
 if(m==QUILT){
   float u=uv.x,v=uv.y;
   float tex=noise2(u*140,v*140),warp=sn(256*u+4*sn(80*v)),weft=cs(v*291-.53f*warp);
   float dent=uv.z*(control?0.f:1.f);
   col=col*((1+.093f*tex+.057f*warp+.042f*weft)*(1-.52f*dent));
   flash+=mix(col,rgb(0xffddab),.49f)*(rim*.35f*(1-dent));
   spec=.079f;wrap=.23f;trans=.18f;
 }
 if(m==NYLON){
   float ribs=sn(318*uv.z);
   spec=.31f;gloss=.53f;trans=.23f;
   col=col*(.88f+.08f*ribs+.19f*noise(uv*136));
   flash+=V{86,29,24}*(pow4(1-abs(dot(n,H)))*.22f+rim*.34f);
 }
 if(m==STAIN){
   float a=uv.x,y=uv.y,l=frac(y*1.71f-.487f*sn(a)+.031f*cs(4*a));
   col=l<.33f?rgb(0x087a94):l<.42f?rgb(0x191830):l<.71f?rgb(0xffda7c):l<.84f?rgb(0xfff3dc):rgb(0xea7736);
   col=col*(1+.073f*sn(217*a)+.082f*noise2(a*93,y*171));
   float bands=bell(refl.x,.41f,.178f)+bell(refl.x,-.32f,.129f);
   flash+=col*(bands*.241f+.17f*rim);
   spec=.116f;gloss=.77f;
 }
