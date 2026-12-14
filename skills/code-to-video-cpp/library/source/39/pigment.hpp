 if(m==CAST){
   // Chalk dust packed into the irregularities of replacement castings.
   float powder=noise(uv*118),speck=noise(uv*283),smear=noise(uv*21);
   float c=.96f+.069f*smear+.107f*powder+.096f*speck;
   col=col*c;
   n=norm(n+V{.087f*powder,.057f*speck,.048f*smear});
   spec=.042f;gloss=.16f;wrap=.33f;
   flash+=V{1,.74f,.62f}*((9+11*powder)*rim+8*s(.62f,.97f,powder+speck*.61f));
 }
 if(m==FIBRE){
   float w=noise2(uv.x*173+uv.z*104,uv.y*48),b=noise(uv*211);
   col=col*(1+.159f*w+.119f*b);
   spec=.018f;trans=.26f;
   flash+=V{1,.86f,.64f}*(rim*(35+29*b));
 }
 if(m==BLACKWOOD){
   float a=uv.x+.34f*uv.z+.026f*noise(uv*11);
   float rings=sn(71*a+noise(uv*17)*1.82f);
   float grain=noise2(a*173,uv.y*27);
   float scrape=control?0:s(.646f,.892f,rings*grain);
   col=col*(1+.126f*rings+.211f*grain)+rgb(0x8d522b)*(scrape*.27f);
   flash+=mix(rgb(0xff6925),rgb(0x95dcff),sat(.55f+refl.x))*(.15f*bell(refl.y,.33f,.23f)+.24f*rim);
   spec=.149f;gloss=.53f;trans=.019f;
 }
 if(m==QUILT){
   float u=uv.x,v=uv.y;
   float nap=noise2(u*176,v*101)+.36f*noise2(u*321,v*433);
   float weave=sn(250*u)*cs(307*v);
   col=col*((1+.089f*nap+.043f*weave)*(1-.37f*uv.z));
   trans=.16f;spec=.028f;
   flash+=mix(col,rgb(0xfff2c8),.46f)*(rim*(.39f+.086f*nap));
 }
 if(m==STAIN){
  float glow=bell(p.x,.59f,1.61f)*bell(p.y,1.143f,1.973f);
  V c=mix(rgb(0x1e2547),rgb(0xb25f58),glow*.733f);
  return c*(.719f+.277f*shadow+.013f*noise2(p.x*226,p.y*82));
 }
