void aFinish(Stage&d){
 if(control)return;
 // Lift bare white through diluted glazes. Accumulate pigment inside
 // a ragged meniscus using two diffusion lengths and the untouched image.
 int w=d.w,h=d.h;
 auto sample=[&](int x,int y){return d.image[clamp(x,0,w-1)+w*clamp(y,0,h-1)];};
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int i=y*w+x;
   float r1=noise2(x*.281f,y*.284f),r2=noise2(x*.121f+49,y*.102f),pulp=bipolar(i*17+6);
   float tooth=.74f*r1+.39f*pulp+.31f*r2;
   float dx=r2*.83f+.51f*tooth,dy=.74f*r1-.37f*pulp;
   int u=x+int(floorf(dx)),v=y+int(floorf(dy));
   V fill=mix(mix(sample(u,v),sample(u+1,v),frac(dx)),mix(sample(u,v+1),sample(u+1,v+1),frac(dx)),frac(dy));
   V c=mix(d.image[i],fill,.69f);
   V start{},wet{};
   int b=2+int(3*abs(r2));
   for(int j:{-1,1}){
      start+=sample(x+j,y)+sample(x,y+j);
      wet+=sample(x+j*b,y+j)+sample(x+j,y-j*b);
   }
   start=start*.25f;wet=wet*.25f;
   float edge=dot(start-c,V{.26f,.49f,.25f}),bloom=dot(wet-c,V{.26f,.49f,.25f});
   float val=.27f*c.x+.46f*c.y+.27f*c.z;
   float bleed=s(.019f,.91f,-tooth);
   c=mix(c,start,.094f+.176f*bleed);
   c=mix(c,wet,.019f+.071f*bleed);
   c=c-V{.91f,.97f,.83f}*((.92f*max(0.f,edge)+.715f*max(0.f,bloom))*(1+.37f*tooth));
   float grain=7.21f*pulp+5.4f*r1+6.94f*r2;
   c+=gray(grain*(1-.46f*s(175,250,val)));
   c=mix(c,rgb(0xfffdf4),s(.68f,1.26f,tooth+.054f*r2)*(.19f+.53f*s(71,231,val)));
   d.work[i]=c;
 }
 d.work.swap(d.image);
}
