#pragma once
// Long studio windows, two hanging strip lights and a dark cyc return.
V strip(V v,V sky,V ground,float blur=.04f){
 float u=v.x+.26f*v.z, y=v.y;
 float l=s(-.07f,.49f,y);
 V ambient=mix(ground*.48f,sky*.37f,l);
 float win=s(.22f-blur,.22f+blur,y)*s(.88f+blur,.81f-blur,y)*s(.79f,.68f,abs(u+.31f));
 win*=.67f+.33f*s(.025f,.13f+blur,abs(frac(u*3.7f)-.5f));
 float bar=s(.045f+blur,.018f,abs(y+.39f+.06f*u))*s(-.38f,.41f,v.z);
 float top=s(.19f+blur,.067f,abs(u-.58f))*s(.19f,.41f,y)*s(.87f,.79f,y);
 float low=s(.075f+.45f*blur,.013f,abs(u+.73f))*s(.73f,.62f,abs(y))*s(-.45f,.03f,v.z);
 return ambient+V{161,182,212}*win+V{227,168,113}*bar+V{320,285,240}*top+V{178,209,237}*low+V{61,64,67}*pow4(sat(y));
}
V Stage::background(float x,float y){
 float u=x/rw,v=y/rh;
 return mix(zenith,horizon,s(-.1f,.85f,v))*(.96f+.045f*noise2(5*u,4*v));
}
V Stage::material(int m,V p,V n,V eye,V col,V uv,int x,int y,float z){
 if(dot(n,eye)<0)n=-n;
 if(m==NEON||m==GLINT)return col;
 float far=s(fogStart,fogEnd,z-focus)*fogAmount;
 if(m==LIGHT)return mix(col,fogColour,far);
 float aoF=ao(x,y,n,z);
 float nv=sat(dot(n,eye)),graz=pow4(1-nv);
 V R=reflect(-eye,n);
 if(m==JAM&&later&&id=='c'&&col.z>140){
   float Xp=x*.5f-.25f,Yp=y*.5f-.25f;
   int idx=clamp(int(Yp),0,h-1)*w+clamp(int(Xp),0,w-1);
   float travel=clamp(underZ[idx]-z,.02f,1.864f);
   V deflect=cam.axes.inv(n-eye*nv);
   float k=cam.focal/(z+.51f)*.054f;
   float U=Xp-k*deflect.x, Vp=Yp+k*deflect.y;
   V transmitted=sample(U,Vp);
   int u=clamp(int(U),0,w-2),vv=clamp(int(Vp),0,h-2);
   int j=u+vv*w;
   float d=mix(mix(underZ[j],underZ[j+1],frac(U)),mix(underZ[j+w],underZ[j+w+1],frac(U)),frac(Vp));
   travel=clamp(d-z,.02f,1.864f);
   float f=.08f+.75f*graz;
   V env=strip(R,sky,ground,.061f);
   float sun=pow16(pow8(sat(dot(n,norm(lamp+eye)))));
   float path=s(0,2.38f,travel);
   V hue=mix(v(1,.831f,.895f),v(.98f,.199f,.354f),path);
   V light=transmitted*hue+v(45,13,24)*(.51f+.62f*path)+v(32,17,21)*sat(dot(n,lamp));
   light=light*(.91f+.165f*nv);
   light=mix(v(116,12,39),light,.43f+.57f*s(.258f,.476f,p.y));
   light+=env*(f+.076f)+v(361,318,321)*sun;
   return light;
 }
 if(m==CRYSTAL){
   return mix(rgb(0xb33264),rgb(0xffe6e4),.42f+.49f*sat(n.y))+strip(R,sky,ground)*.47f+v(255,207,221)*pow8(sat(dot(n,lamp)));
 }
 if(m==TISSUE){
   float a=frac(.74f*p.x+.31f*p.z),b=frac(.74f*p.z-.31f*p.x);
   float grid=s(.49f,.52f,a)+s(.49f,.52f,b);
   float warp=cosf(p.x*339),weft=sinf(p.z*365);
   col=mix(rgb(0xfff0da),rgb(0x388a99),grid*.41f)*(1+.041f*warp+.057f*weft+.051f*noise2(p.x*65,p.z*84));
 }
 if(m==ECHO){
   float core=pow4(nv);
   float brightness=s(98,389,col.x);
   float shine=pow16(sat(dot(n,norm(v(-.31f,.51f,.83f)))));
   return col*(.38f+.73f*nv+.27f*sat(n.y))+
     v(64,185,83)*core*brightness+v(149,122,69)*shine*brightness;
 }
 if(m==GLASS){
   float theta=sat((1-nv)*(1-nv));
   V pane=sample(x*.5f-.25f,y*.5f-.25f);
   V env=strip(R,sky,ground);
   return pane*mix(gray(1),col*(1/255.f),.47f)+env*(.16f+.62f*theta);
 }
 if(m==WALL){
   float f=noise2(p.x*1.1f,p.y*1.2f+p.z*.83f);
   return mix(col*(.93f+.075f*f+.28f*s(-1,6,p.y)),fogColour,far);
 }
 if(m==GRAPHITE||m==PAINT||m==RUBBER||m==MATTE){
   float micro=noise2((uv.x+uv.y)*58,uv.z*73-uv.y*83);
   float brush=noise2(uv.x*18-uv.z*8,uv.y*11+uv.z*4);
   float k=m==MATTE?.055f:m==RUBBER?.087f:m==GRAPHITE?.042f:.025f;
   col=col*(1+k*(micro+.83f*brush));
   n=norm(n+v(.029f*brush,.024f*micro,.018f*(brush+micro)));
 }
 if(m==SLATE){
   float shade=noise(uv*8),rough=noise(uv*38),pit=noise(uv*17);
   float vein=s(.13f,.018f,abs(sinf(uv.y*3+uv.z*2+uv.x+.92f*noise(uv*3))));
   col=col*(.962f+.095f*shade+.068f*rough+.065f*pit+.128f*vein-.115f*s(.59f,.78f,rough-.43f*pit));
   n=norm(n+v(.079f*pit,.078f*rough,.058f*shade));
 }
 if(m==DECAL||m==ETCH){
    V q=uv;
    float run=q.y*2.74f+q.z*1.58f;
    float base=noise2(1.079f*q.x,3.23f*run);
    float knots=.36f*bell((q.x-1.63f)*4)*bell((q.y-.158f)*17)+.28f*bell((q.x-4.816f)*4.761f)*bell((q.y+.162f)*19);
    float band=run+.027f*base+.188f*knots+.022f*sinf(2.46f*q.x+run*3);
    if(m==ETCH)band=mag(v(q.z-.02f,q.y+.71f))+.041f*base;
    float ring=sin(49*band+3*noise2(q.x*.31f,band*2.1f));
    float tear=noise2(q.x*13,band*51);
    float streak=noise2(q.x*.683f,band*27);
    float pore=noise2(q.x*39,band*73);
    float fissure=s(.42f,.85f,tear+.301f*streak);
    col=col*(1.06f+.085f*base+.128f*streak+.086f*tear-.16f*s(.28f,.93f,ring)-.24f*fissure+.058f*pore-1.08f*knots);
    n=norm(n+v(.023f*tear,.126f*streak+.081f*ring+.023f*pore,.078f*fissure));
 }
 if(m==PRESSED){
    float q=noise2(uv.z*64,(uv.x+uv.y)*172);
    col=col*(1+.189f*q);
    n=norm(n+v(.091f*q,.1f*q,.054f*q));
 }
 if(m==WOOD||m==FIBRE||m==CUT){
   float r=uv.z*1.6f+uv.y*7.f+noise2(uv.x*1.1f+5,uv.z*4+uv.y*6)*.14f+.052f*sinf(4*uv.x);
   float grain=noise2(uv.x*2.7f,r*22);
   float stripe=noise2(uv.x*.46f,r*5.2f);
   float pores=noise2(uv.x*17,r*73);
   float shade=.98f+.12f*grain+.16f*stripe+.065f*pores-.15f*s(.4f,.82f,grain+pores*.53f);
   col=col*shade;
   n=norm(n+v(.032f*pores,.081f*grain,.062f*stripe));
 }
 if(m==CHECKER){
   int parity=int(floorf(uv.x/.169f)+floorf(uv.y/.169f)+floorf(uv.z/.169f));
   if(parity&1)col=rgb(0x111830);
 }
 float sh=shade(p,n);
 float ndl=dot(n,lamp),direct=sh*sat((ndl+.16f)*.862f);
 float scatter=m==MATTE?.14f:m==PORCELAIN?.16f:m==CUT?.11f:0;
 V soft=mix(ground,sky,.5f+.5f*n.y)*(ambient/160.f)+gray(fill*(.39f+.61f*nv));
 float rim=pow4(sat(dot(n,norm(v(.74f,.53f,-.64f)))))+.46f*sq(1-nv);
 V field=(soft*sq(aoF)+key*((direct+scatter*sh*sat(-ndl))*(.27f+.73f*aoF))+edge*(rim*aoF));
 V lit=col*sqrt3(field);
 float gl=pow16(sat(dot(n,norm(lamp+eye))));
 V warm={1,.94f,.89f};
 if(m==STEEL||m==BRASS||m==COPPER||m==MICA||m==PLATE){
    float fine=noise2(uv.x*11+uv.z*6,uv.y*154+uv.z*97),grain=noise2((uv.x+uv.z)*21,uv.y*63);
    V q=norm(R+v(.004f*grain,.003f*fine,.003f*grain));
    V env=strip(q,sky,ground,m==PLATE?.24f:m==STEEL?.048f:.026f);
    float k=m==STEEL?.85f:m==PLATE?.53f:1.04f;
    V refl=mix(col,gray(255),m==STEEL?.47f:.12f);
    float facing=.46f+.54f*sh;
    lit=lit*(m==PLATE?.61f:.37f)+env*refl*(k/255.f*(.74f+.26f*facing)*aoF);
    lit=lit*(1+.048f*grain+.026f*fine)+warm*(aoF*(17*graz+235*gl*gl*sh));
 }else if(m==GLAZE||m==PAINT||m==PORCELAIN||m==WATER||m==ACRYLIC||m==JAM){
    float wt=m==PAINT?.107f:m==PORCELAIN?.18f:m==JAM?.12f:.32f;
    V env=strip(R,sky,ground,m==GLAZE?.04f:.072f);
    lit+=env*((wt+graz*.61f)*aoF*(.64f+.36f*sh))+warm*((146*pow4(gl)+29*gl)*sh*aoF);
 }else if(m==EDGE){
    lit+=strip(R,sky,ground)*(.41f*aoF)+warm*(121*sh*gl+23*graz);
 }else{
    lit+=warm*(aoF*((m==MATTE?15.f:31.f)*sh*gl+11*graz));
 }
 if(m==FIBRE)lit=col*(.71f+.32f*direct+.201f*abs(n.y))+lit*.194f;
 if(m==CUT)lit=col*(.83f+.191f*direct)+lit*.273f;
 if(id=='c'&&m==PORCELAIN&&p.y<.67f){
   V d=abs3(p-v(.032f,0,-.044f))-v(2.095f,0,.902f);
   float dist=len(v(max(0.f,d.x),max(0.f,d.z)));
   float near=s(.42f,.005f,dist);
   float under=s(.05f,-.17f,max(d.x,d.z));
   lit=lit*v(.90f,.93f,.968f);
   lit=mix(lit,lit*v(.79f,.34f,.49f),near*(.78f+.12f*under));
   lit+=v(44,7,12)*bell((dist-.21f)*21.f);
 }
 return mix(lit,fogColour,far);
}
