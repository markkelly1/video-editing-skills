#pragma once
namespace B {
enum {PLASTIC=1,LEATHER,METAL,TICKET,RUBBER,LOUVRE,ANODE,LIT=20,DASH,FAULT};
const Ink shell(0x283448,PLASTIC),vinyl(0x372c42,LEATHER),rim(0x8392a9,METAL),amber(0xff6028,LIT),glow(0x61ffd4,LIT),dark(0x0c1322,RUBBER),
  rubber(0x141527,RUBBER),alloy(0xabb6bd,METAL),vent(0x213048,LOUVRE);
constexpr V axis={-.766f,0,0};
constexpr float radius=.847f,slat=.132f,L=1.714f;
float wheel(float f){
 float k=max(0.f,f-88);
 if(f<88)return .183f*f;
 float extra=k<32?k-.5f*k*k/32:16;
 return 88*.183f+.183f*extra-.076f*ease(107.f,113.f,f)+.136f*ease(114.f,121.f,f);
}
float intensity(int vane,float f){
 float c=.0f;
 for(int j=0;j<6;j++){
   float a=wheel(f-j)*32.f/tau;
   float d=wrap((vane-floorf(a))/8.f)*8.f;
   if(fabsf(d)<1.53f)c+=.53f*expf(-.659f*j);
 }
 return .042f+min(.98f,c)*(.98f-.89f*ease(111.f,129.f,f));
}
struct Dashboard:Stage{
 void face(float f){
  Basis socket={axis,X,Z,-Y};
  turn(socket,{{.78f,.036f},{.815f,.052f},{.829f,.158f},{.854f,.181f},{.87f,.192f},{.909f,.206f},{.964f,.149f},{.986f,.024f}},shell,96);
  for(float r:{.861f,.936f})hoop(axis+Z*(r>.9f?.173f:.187f),X,Y,r,.012f,r>.9f?rim:dark,96,9);
  rod(axis+Z*.039f,axis+Z*.05f,.834f,Ink(0x031427,DASH),96);
  for(int k=0;k<48;k++){
    float a=tau*k/48;
    V v=xy(a),u=cross(v,Z);
    V p=axis+Z*.081f+v*.744f;
    float h=k%4?.017f:.044f;
    block(p,u*(k%4?.008f:.013f),v*h,Z*.007f,(k>=39&&k<=43)?amber:Ink(0x478286,DASH));
    if(!control){
      V p=axis+Z*.084f+v*.637f;
      float heat=ease(.21f,-.08f,float(k)/48-1.14f*(1-ease(88.f,123.f,f))+.172f*ease(112.f,127.f,f));
      block(p,u*.032f,v*.036f,Z*.008f,Ink(V(.137f,1.12f,.74f)*(.09f+1.06f*heat),ANODE));
    }
  }
  // Separate deposited phosphor islands with a blank border around each one.
  if(!control)for(int i=0;i<32;i++){
    float q=intensity(i,f);
    for(int j=0;j<3;j++){
      float a=tau*i/32;
      auto sector=[&](float u,float v){
        float r=.143f+j*.14f+.132f*v;
        float g=a+.41f*sq(r*1.97f)+.173f*(u-.5f);
        return axis+xy(g)*r+Z*(.088f+.006f*sinf(v*pi)*sinf(u*pi));
      };
      grid(4,5,sector,Ink(V(.19,1.31,.99)*q,ANODE));
    }
  }else{
    for(int i=0;i<4;i++){
      grid(20,18,[&](float u,float v){
       float r=.11f+.454f*v,g=i*pi*.5f+wheel(f)+.462f*sq(v)+.957f*(u-.5f)*sqrtf(sat(1.f-p4(v)));
       return axis+xy(g)*r+Z*.086f;
      },Ink(0x2bddad,ANODE));
    }
  }
  rod(axis+.078f*Z,axis+.101f*Z,.115f,Ink(0x13292c,DASH),32);
  hoop(axis+.109f*Z,X,Y,.093f,.008f,Ink(V(.13,1.23,.93)*(.23f+.83f*intensity(1,f)),ANODE),32,7);
  if(!control){
    // A separate warning segment remains after the rotor extinguishes.
    float alarm=ease(118.f,127.f,f);
    V warning=axis-Z*.01f+V(0,-.031f,.133f);
    Ink w(V(1.64f,.217f,.041f)*(.012f+alarm),LIT);
    V a=warning+Y*.094f,b=warning-X*.072f-Y*.018f,c=warning+X*.072f-Y*.018f;
    for(auto e:{std::pair<V,V>(a,b),std::pair<V,V>(b,c),std::pair<V,V>(c,a)})rod(e.first,e.second,.006f,w,6);
    rod(warning+Y*.017f,warning+Y*.056f,.007f,w,6);ball(warning,V(.007f),w);
    for(int j:{-1,1}){
      float y=.698f*j;
      rod(axis+V(-.34f,y,.112f),axis+V(.34f,y,.112f),.007f,alloy,6);
      for(int i:{-1,1})box(axis+V(.347f*i,y,.109f),{.044f,.031f,.018f},rim);
    }
    for(int j=-4;j<=4;j++){
     float y=j*.153f,x=sqrtf(.806f*.806f-y*y);
     wire(18,5,[&](float u){return axis+V(x*(2*u-1),y-.014f*sinf(u*pi),.126f);},.0022f,Ink(0x8a7250,DASH));
    }
  }
 }
 void cabin(float f){
   rounded({},V(.08f,0,-.513f),{5.91f,2.031f,1.034f},.151f,vinyl,5);
   rounded({},V(.03f,0,-.087f),{4.153f,1.932f,.249f},.11f,shell,5);
   rounded({},V(.931f,.086f,.059f),{1.235f,1.459f,.209f},.071f,rubber,3);
   for(int k=-4;k<=5;k++){
     float y=k*slat;
     Basis b=Basis{{.931f,y,.181f}}.pitch(-.263f);
     rounded(b,O,{1.146f,.046f,.12f},.016f,vent,2);
     box(b,{0,.011f,.061f},{1.135f,.009f,.006f},rim);
     for(int j=-3;j<=3;j++)box(b,{.14f*j,-.046f,-.037f},{.017f,.09f,.026f},dark);
   }
   for(int i=0;i<6;i++){
      Basis b={{.432f+i*.19f,-.759f,.091f}};
      rounded(b,O,{.169f,.141f,.105f},.032f,rubber,3);
      float power=i==5?ease(119.f,128.f,f):ease(.04f,-.08f,i/5.f-(1-ease(88.f,122.f,f)));
      box(b,{0,0,.055f},{.089f,.013f,.006f},{mix(V(.11,.14,.19),i==5?V(1.81,.21,.07):V(.29,1.3,.88),power),LIT});
   }
   for(int i:{-1,1}){
    V p=i<0?V(-2.126f,-.17f,.013f):V(1.849f,.27f,.013f);
    Basis b={p,X,Z,-Y};
    rod(p,p+Z*.213f,.233f,dark,48);
    rod(p+Z*.208f,p+Z*.257f,.217f,rim,48);
    rod(p+Z*.25f,p+Z*.276f,.201f,rubber,48);
    for(int j=0;j<58;j++){
      float g=tau*j/58;
      V u=xy(g);
      rod(p+u*.229f+Z*.054f,p+u*.229f+Z*.214f,.009f,shell,5);
      if(j>6&&j<52)rod(p+u*.259f+Z*.048f,p+u*(j%4?.282f:.304f)+Z*.048f,.006f,j%4?rim:amber,5);
    }
    box(p+V(0,.142f,.279f),{.021f,.084f,.009f},amber);
    (void)b;
   }
   for(int j=-2;j<=2;j++)for(int k=0;k<3;k++)rod({j*.112f-.224f,-1.014f-k*.164f,.017f},{j*.112f-.224f,-1.106f-k*.164f,.017f},.01f,amber,6);
   for(int i:{-1,1}){
     box({.061f,i*.989f,.066f},{4.186f,.047f,.063f},rim);
     box({0,i*1.121f,-.196f},{5.61f,.174f,.39f},vinyl);
   }
   rounded({},V(0,-1.49f,-.345f),{6.21f,.727f,1.025f},.14f,dark,3);
   for(int i=0;i<83;i++)rod({i*.062f-2.49f,-1.26f,.165f},{i*.062f-2.449f,-1.26f,.165f},.006f,creamThread());
   for(int k=-4;k<=4;k++){
     float z=-3.1f-fract(k*.109f-f*.0023f)*8;
     rod({k*1.62f,1.52f,z},{k*1.62f,4.67f,z},.09f,dark,7);
     ball({k*1.62f,1.84f,z},V(.126f),k%2?amber:glow,10,6);
   }
 }
 Ink creamThread(){return {0x887880,PLASTIC};}
 // Integrate an inextensible centre line around the padded lip before it is drawn onto each bar.
 int slipID;
 void slip(float f){
   float slip=ease(22.f,91.f,f),fall=1.931f*slip;
   auto point=[&](float u,float v){
     float s=v*L;
     float skew=(u-.5f)*(.23f-.158f*slip);
     float q=s-fall+skew;
     float a=ease(.117f,-.095f,q);
     float wave=sinf(f*.274f+q*7.71f+u*.93f);
     // The downwind corner catches first. The pressure front zips up the receipt.
     float arrival=71.f+20.2f*v+4.55f*u;
     float load=ease(arrival,arrival+7.f,f);
     float y=1.124f+min(0.f,q)+(.142f+.12f*wave)*ease(.0f,.54f,q)*(.361f+.61f*ease(5.f,46.f,f));
     float z=.354f-max(0.f,q)*.978f+a*(.236f+.177f*wave)*(.64f+.36f*sinf(u*pi));
     float tuck=.404f*ease(82.f,101.f,f);
     float last=1-ease(120.f,143.f,f);
     y+=ease(67.f,90.f,f)*(.038f+.031f*v)-.057f*ease(116.f,143.f,f);
     y-=tuck*(v-.52f);
     float fold=wrap((y-.015f)/slat),indent=ease(.197f,.499f,fabsf(fold));
     float pull=.060f*indent*(.73f+.27f*last);
     float knock=f-arrival-6.f;
     float ripple=.063f*max(0.f,sinf(knock*.88f))*expf(-.314f*max(0.f,knock))*ease(0.f,1.f,knock);
     float curl=ease(.17f,0.f,v)*(.028f+.089f*(1-last))+.13f*ease(.78f,1.f,u)*ease(.737f,1.f,v);
     z=mix(z,.248f-pull+ripple+curl,load);
     z+=.045f*ease(113.f,131.f,f)*ease(.26f,0.f,v)*(1+sinf(f*.371f+u*2));
     float x=1.28f-.372f*slip+1.182f*(u-.5f)+.066f*wave*(1-load)*sinf(v*pi)+.048f*v;
     return V(x,y,z);
   };
   slipID=tris.size();
   grid(32,236,point,{0xf5e9cd,TICKET});
 }
};
struct Phosphor{
 float f;Dashboard& shape;
 V sky(V ray){return mix(rgb(0x09061c),rgb(0x391444),sat(ray.y+.12f));}
 V ticket(V uv){
   float x=uv.x,y=uv.y;
   V c=V(.946,.864,.718),ink=rgb(0x312437);
   if(y>.93f||y<.065f)c=mix(c,rgb(0xd05225),.86f*pulse(fabsf(y-.5f)-.459f,.023f,.003f));
   if(y>.085f&&y<.21f&&fabsf(x-.5f)<.409f){
    float u=x*37.f;
    if(fract(u)<.26f+.64f*randf(int(u)))c=ink;
   }
   if(fabsf(y-.243f)<.003f&&fabsf(wrap(x*21))<.33f)c=ink;
   if(y>.306f&&y<.52f){
    float v=(y-.31f)*18;
    if(fract(v)<.313f&&((x>.106f&&x<.39f+.223f*randf(int(v)))||(x>.706f&&x<.89f)))c=ink;
   }
   float rad=mag((x-.51f)*.85f,y-.721f);
   if(rad<.146f)c=V(.052,.309,.416);
   if(rad>.129f&&rad<.134f)c=V(.853,.82,.70);
   if((fabsf(x-.451f)<.027f&&fabsf(y-.714f)<.089f)||(x>.46f&&x<.514f&&fabsf(fabsf(y-.758f)-.037f)<.014f)||
      (x>=.513f&&fabsf(mag((x-.514f)*.77f,y-.758f)-.036f)<.015f))c=V(.98,.941,.82);
   return c*(.978f+.042f*noise(x*187,y*307));
 }
 V surface(Pixel a,const Raster& z){
  V p=a.p,n=a.n,c=a.ink.color,r=reflect(a.ray,n);
  float occ=max(.28f,1-a.ao*1.44f),v=1-a.nv,l=a.l*sat(a.nd),hot=p32(sat(dot(r,z.light.z)));
  int m=a.ink.mat;
  V neon=V(.092,.794,.632)*(1-.86f*ease(98.f,128.f,f));
  if(m==TICKET){
    c=ticket(patchUV(z,shape,a,shape.slipID,32,236));
    c*=V(.383,.411,.499)+V(.83,.477,.228)*l+V(.27,.084,.316)*sat(n.y)+neon*.23f;
    c+=V(.27,.074,.036)*sat(-n.x);
    c*=.588f+.412f*ease(.181f,.248f,p.z);
    return c*occ;
  }
  if(m==LIT)return c;
  if(m==DASH||m==ANODE||((p.x-axis.x)*(p.x-axis.x)+p.y*p.y<.674f&&p.z<.141f)){
    V ctr=axis-Z*1.287f;
    V d=p-ctr;float g=dot(d,a.ray);
    float k=-g-sqrtf(max(0.f,g*g+2.759f-len2(d)));
    V h=d+k*a.ray,uv=h+ctr-axis;
    V cell=p+a.ray*((.153f-p.z)/a.ray.z)-axis;
    float rr=mag(uv.x,uv.y);
    if(m==ANODE)c*=1.243f;
    if(!control){
      float mesh=1.f-.268f*pulse(wrap((cell.x+.216f*cell.y)*46.f),.066f,.046f)
                       -.118f*pulse(wrap((cell.y-.213f*cell.x)*43.f),.049f,.057f);
      c*=mesh;
      V n=unit(h),r=reflect(a.ray,n);
      float a=r.y+.195f*r.x+.011f*sinf(f*.076f),b=r.x+.224f*r.y;
      V shine=V(.24,.47,.74)*pulse(a-.217f,.086f,.033f)+V(.73,.82,.89)*pulse(a-.318f,.008f,.009f);
      shine+=V(.98,.331,.081)*pulse(b-.76f+.33f*sinf(.023f*f),.018f,.029f)*ease(.26f,.58f,r.y);
      shine+=V(.39,.052,.42)*pulse(a+.64f,.21f,.097f)+V(.068,.128,.264)*ease(-.087f,.39f,r.y);
      c+=shine*(.311f+.41f*ease(.27f,.87f,rr));
      c+=neon*(.068f*ease(.69f,.04f,rr)+.13f*pulse(rr-.75f,.021f,.06f));
      c*=.97f+.032f*noise(uv.x*193,uv.y*188);
    }
    return c*occ;
  }
  float delta=max(.171f,mag(p.x-axis.x,p.y)-.724f);
  V fill=V(.281,.304,.637)+V(.678,.311,.33)*l+V(.29,.081,.32)*sat(n.y);
  c*=fill;
  float streak=r.y+.167f*r.x;
  V blue=V(.184,.341,.637)*pulse(streak-.38f,.083f,.039f);
  V copper=V(.77,.221,.097)*pulse(r.x+.63f,.088f,.041f);
  c+=neon*(.062f/delta)*sat(dot(n,unit(axis+Z*.46f-p)));
  c+=(blue+copper+V(.17,.132,.221)*p4(v)+V(.97,.531,.266)*hot)*(m==METAL?.94f:m==LOUVRE?.79f:.23f);
  if(m==LOUVRE)c+=neon*(.14f+.13f*n.y)+V(.14,.08,.19);
  if(m==LEATHER||m==RUBBER)c*=.914f+.167f*nr(p*156);
  if(m==METAL)c+=V(.28,.31,.34)*sat(r.y);
  return c*occ;
 }
};
Frame shot(int w,int h,float t){
 float f=t*143,open=ease(4.f,82.f,f),back=ease(102.f,143.f,f);
 Camera c;
 V p=mix(V(-1.78f,.496f,2.01f),V(.956f,1.36f,3.56f),open)+V(.25f,-.81f,-.042f)*back;
 c.look(p,mix(V(-.73f,.011f,.102f),V(.024f,.069f,.116f),open),51.5f+8.7f*open-.72f*back,-.076f+.134f*t);
 Dashboard d;d.spans=true;d.cabin(f);d.face(f);d.slip(f);
 Phosphor env{f,d};
 Sun key={unit({-.41f,.69f,.84f}),{0,0,0},4.6f,1230,.0005f,20};
 return finish(expose(d,c,key,w,h,env,2,.009f),.617f,.239f,.008f,.775f,.611f);
}
}
