V light(Surface a,int x,int y){
   V n=a.n,v=a.view,p=a.p,dir=unit(s.light.f.p-p),r=reflect(v,n);
   float nv=sat(dot(n,v)),sun=p32(sat(dot(r,dir))),pane=g(r.x,-.38f,.14f)*g(r.y,.63f,.24f);
   if(a.mat==EYE)return iris(a);
   if(a.mat==TEAR||a.mat==FOAM){
     return V(.74f,.97f,1.14f)*(.055f+1.19f*sq(1-nv)+.27f*sat(-r.y)+pane*1.9f+sun*3.1f);
   }
   if(a.mat==THREAD)return V(.81f,.79f,.68f)*(.48f+.4f*sat(n.y+.4f)+.4f*pane);
   if(a.mat==FACE||a.mat==HAIR||a.mat==DOG||a.mat==FIBRE||a.mat==LASH||a.mat==NOSE){
     float u=a.u,v=a.v;
     if(a.mat==FACE){
       float dir=sn(u*.087f)*.64f-.1f*sn(v*.61f);
       u+=v*dir*.8f;
     }
     float hair=fnoise(u*4.66f,v*1.14f);
     if(a.mat==NOSE)hair=fnoise(u*5.84f,v*6.04f);
     a.c*=.99f+.16f*hair+.068f*fnoise(u*8.87f,v*3.26f);
     float shine=a.mat==NOSE?.17f:(a.mat==LASH?.021f:.015f+.024f*wet);
     V c=s.shade(a,x,y,.75f,.18f,shine);
     c+=V(.72f,.83f,.91f)*((sun+pane)*shine*2.1f+high(1-nv)*(.037f+.093f*wet));
     float back=sq(sat(.79f*n.x+.59f*n.y-.07f*n.z));
     c+=V(1.2f,.74f,.29f)*back*(.083f+.24f*sq(1-nv));
     return c;
   }
   return environmental(a,x,y);
}
float line(float u){
  float hit=window(53,66,69,87,f),lift=window(101,116,121,137,f);
  return horizon+.009f*sn(7.1f*u+f*.064f)+.007f*sn(14*u-.103f*f)
          +(.013f*sn(13.1f*u-.091f*f)+.023f*sn(u*7.13f+f*.096f))*swim
          -(.343f*g(u,.34f+.0037f*(f-116),.185f)+.015f)*lift
          -(.071f+.067f*sn(12.7f*u-.129f*f))*hit+.0039f*sn(38*u+.27f*f);
}
// Sunlight over the bend meets broken canopy. The warm extinction depends
// on camera distance, so the animal emerges into clear foreground air.
void atmosphere(){
  for(int y=0;y<s.h*horizon;y++)for(int x=0;x<s.w;x++){
    int j=y*s.w+x;
    float depth=1/max(.000001f,s.z[j]);
    V dir=s.cam.f.dir(unit({(x*s.ss-s.cam.w2)/s.cam.lens,(s.cam.h2-y*s.ss)/s.cam.lens,-1}));
    float q=dir.x-.63f*dir.y;
    float shaft=.26f*g(q,-.191f,.091f)+.12f*g(q,-.341f,.037f)+.047f*g(q,-.266f,.016f)+.27f*g(q,.04f,.201f);
    float veil=shaft*S(425,1170,depth);
    float r=sqrt(sq(dir.x-.108f)+sq(dir.y-.215f));
    V sun=V(1.22f,.81f,.31f)*(.56f*g(r,0,.12f)+2.25f*S(.031f,.024f,r));
    s.color[j]+=V(.94f,.61f,.22f)*veil+sun*S(691,1430,depth);
  }
}
// Split-level port, reflection and dancing bands of light adapted from
// SurfaceBreak::meniscus. A ray through the flat port bends at n=1.333.
void meniscus(){
   vector<V> negative(s.color);
   for(int x=0;x<s.w;x++){
    float u=(x+.5f)/s.w,edge=line(u),der=(line(u+.001f)-line(u-.001f))*500;
    for(int y=0;y<s.h;y++){
     float v=(y+.5f)/s.h,dy=v-edge;
     if(dy<-.024f)continue;
     float h=s.h,w=s.w,a=(u-.5f)*w*s.ss/s.cam.lens,b=(v-.5f)*h*s.ss/s.cam.lens;
     float k=s.control?1.f:1/sqrt(sq(1.333f)+(sq(1.333f)-1)*(sq(a)+sq(b)));
     float ripple=expf(-abs(dy)*25),r=(1.1f+der)*.006f*ripple;
     float sx=(.5f+(u-.5f)*k+r)*w;
     float sy=(horizon+(v-horizon)*k+.014f*ripple*sn(24*u+.073f*f))*h;
     V c=sample(negative,s.w,s.h,sx,sy);
     if(!waterNegative.empty())c=sample(waterNegative,s.w,s.h,sx,sy);
     float q=u*19+v*7+.96f*sn(v*23+u*16+.086f*f);
     float wv=cs(q+sn(q-.062f*f))+.54f*sn(v*33-u*17-.1f*f)+.31f*sn(u*57+v*34+.15f*f);
     float caustic=1+.61f*g(wv,.27f,.12f)+.43f*g(wv,-.49f,.19f)+.21f*sn(q*1.8f+.09f*f);
     const auto &subDepth=waterDepth.empty()?s.z:waterDepth;
     float dist=1/max(.00001f,subDepth[clamp(int(sy),0,s.h-1)*s.w+clamp(int(sx),0,s.w-1)]);
     float fog=.036f+.51f*S(49,560,dist);
     V deep=c*V(.45f,.98f,1.07f)*caustic+V(.001f,.027f,.057f)*(.54f+v);
     deep=mix(deep,V(.002f,.151f,.194f),fog);
     float beam=u+.48f*(v-horizon)+.019f*sn(4*u+.044f*f);
     float shafts=(.52f*g(beam,.623f,.103f)+.29f*g(beam,.794f,.037f)+.13f*g(beam,.533f,.024f)+.27f*g(beam,.375f,.066f));
     deep+=V(.082f,.174f,.128f)*shafts*S(115,480,dist)*(.79f+.21f*sn(24*u+11*v+.1f*f));
     deep*=1-.33f*S(.66f,1.07f,v);
     float lens=dy+.011f*sn(u*17-.091f*f);
     V air=sample(negative,s.w,s.h,(u-r*.76f)*w,(v+(.013f+.020f*swim)*g(dy,.012f,.023f))*h);
     V refl=sample(negative,s.w,s.h,(u+.018f*der)*w,(edge+abs(lens)*2.5f+.029f)*h);
     float seam=.014f+.007f*sn(u*21+.21f*f);
     deep=mix(deep,refl*V(.19f,.42f,.61f),.81f*g(dy,seam,.014f));
     V out=mix(air,deep,S(-.004f,.003f,dy));
     out+=V(.76f,.96f,1.19f)*(g(dy,.001f,.0032f)*(.31f+.65f*sq(sn(42*u+f*.11f)))+.18f*g(dy,-.009f,.006f));
     s.color[y*s.w+x]=out;
    }
   }
}
