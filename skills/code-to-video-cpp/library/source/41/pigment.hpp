 if(m==GROG||m==WET){
   // Brushed slip. A broad workshop window and two narrow lamps share the same reflected direction.
   float wet=m==WET;
   float grain=noise(uv*114),pore=noise(uv*263),marble=noise(uv*14);
   float fleck=s(.53f,.81f,pore*.81f+.32f*grain);
   float rough=wet?.027f:.091f;
   n=norm(n+V{grain,pore,marble}*rough);
   refl=reflect(-eye,n);
   float value=dot(n,eye);
   float satin=sn(uv.y*437+uv.x*2.31f+marble);
   col=col*(1+.044f*marble+.046f*grain+.031f*pore-.21f*fleck+.012f*satin);
   float pane=bell(refl.x,-.566f,.169f)*pulse(-.15f,.07f,.732f,.911f,refl.y);
   float divider=.24f+.76f*s(.016f,.034f,abs(refl.y-.373f));
   float spot=pow16(pow4(sat(dot(refl,norm(V{.42f,.63f,.48f})))));
   float upper=bell(refl.y,.786f,.073f);
   float strip=bell(refl.x,.297f,.054f)*pulse(-.37f,-.15f,.536f,.746f,refl.y);
   float fresnel=.104f+.82f*pow4(1-value);
   V white=rgb(0xffedcd),cool=rgb(0x9cbbe0);
   V glint=white*(spot*.83f+strip*.456f+pane*divider*.628f)+cool*(upper*.272f+fresnel*.684f);
   flash+=glint*((.45f+.56f*shadow)*(wet?.53f:.163f));
   gloss=wet?.93f:.18f;spec=wet?.146f:.062f;wrap=.162f;
 }
 if(m==CAST){
   float texture=noise(uv*94)+.52f*noise(uv*223);
   float water=noise(uv*28)+.125f*texture;
   col=col*(1+.044f*texture);
   flash+=col*(.164f*rim);
   spec=.091f+.098f*s(-.01f,.69f,water);gloss=.64f;trans=.181f;wrap=.341f;
 }
 if(m==STAIN){
   float scratches=sn(87*uv.y+4*sn(uv.x*3)+.31f*noise(uv*86));
   float rock=noise2(uv.x*16,uv.y*16),dust=noise2(uv.x*221,uv.y*237);
   float silt=noise2(uv.x*87,uv.y*66);
   n=norm(n+V{dust,rock,silt}*.073f);
   col=col*(1+.153f*dust+.121f*rock+.096f*silt+.043f*scratches);
   flash+=V{.973f,.656f,.333f}*(28.f*rim+17.f*pow8(sat(dot(n,H))));
   spec=.062f;gloss=.27f;
 }
 if(m==ADOBE){
   float kaolin=noise2(uv.x*121,uv.y*144);
   float ash=noise2(uv.x*46,uv.y*41),dross=noise2(uv.x*14,uv.y*12);
   float cut=sn(uv.y*149+2.17f*ash+dross*4);
   float care=s(.36f,.73f,ash+.381f*kaolin);
   n=norm(n+V{kaolin,dross,ash}*.068f);
   col=col*(1+.061f*ash+.046f*dross+.083f*kaolin+.023f*cut-.17f*care);
   float wet=uv.z;
   float strip=bell(refl.y,.47f,.123f)+.57f*bell(refl.z,.83f,.187f);
   flash+=rgb(0xffba80)*((.047f+.234f*wet)*strip*(.33f+.67f*shadow));
   spec=.052f+.207f*wet;gloss=.59f;
 }
 if(m==MOSAIC){
   float r=sqrtf(sq(p.x)+sq(p.z)),a=atan2f(p.z,p.x);
   float stone=noise2(p.x*37,p.z*35),dirt=noise2(p.x*4,p.z*4);
   float q=r+.006f*stone;
   V clay=rgb(0xa75e37),ochre=rgb(0xcc8549),shell=rgb(0xdba872),jade=rgb(0x196567),iron=rgb(0x36202b);
   float radial=abs(frac(a*54/tau)-.5f);
   col=mix(clay,ochre,s(2.75f,3.41f,q));
   float trim=abs(q-3.572f);
   if(trim<.405f)col=trim>.361f||(trim<.31f&&trim>.266f)?iron:trim>.266f?shell:jade;
   float mark=abs(frac(a*36/tau)-.5f);
   if(mark+trim*1.59f<.453f)col=mark+trim*1.59f<.28f?iron:shell;
   if(abs(q-4.021f)<.017f||abs(q-3.107f)<.014f)col=iron;
   float joint=s(.478f,.5f,radial);
   float sand=noise2(p.x*173,p.z*194);
   col=col*(.97f+.083f*stone+.102f*dirt+.114f*sand-.259f*joint);
   n=norm(n+V{stone,sand,dirt}*.062f);
 }
 if(m==AQUA){
   // Drag each stripe backwards to its point of origin on the unswept bed.
   float source=control?p.x:uv.x,lateral=control?p.z:uv.y;
   float pull=control?0:uv.z;
   float vein=noise2(source*8,lateral*11);
   float ear=sn(1.907f*(source+3.318f));
   float rake=(lateral+.139f*ear)*tau/.362f;
   float v=.5f+.5f*cs(rake);
   float indent=.467f*pow4(v)+.32f*v;
   float u=source-.428f*pull*indent+.019f*sn(8.1f*lateral)+.011f*vein;
   float phase=u*2.047f;
   float t=frac(phase);
   float variation=noise2(source*52,lateral*57);
   V deep=rgb(0x082c55),tide=rgb(0x006073),skyBlue=rgb(0x1bacc1),ivory=rgb(0xffefc5),amber=rgb(0xf2bf5d);
   col=mix(tide,deep,sat(.523f+.415f*sn(phase*3.44f)+.239f*vein));
   float light=s(.073f,.107f,t)*s(.384f,.337f,t);
   float milk=s(.315f,.356f,t)*s(.532f,.505f,t);
   col=mix(col,skyBlue,light);
   col=mix(col,ivory,milk);
   col=mix(col,amber,bell(t,.624f,.022f));
   col=mix(col,skyBlue,bell(t,.814f,.032f)*.716f);
   float grain=noise2(source*181,lateral*176);
   col=col*(1+.058f*grain+.051f*variation+.061f*vein);
   n=norm(n+V{grain,variation,vein}*.016f);
   refl=reflect(-eye,n);
   float loom=bell(refl.y,.497f,.091f)+.417f*bell(refl.y,-.225f,.076f);
   float pane=pulse(-.871f,-.731f,-.431f,-.385f,refl.x)*pulse(.014f,.087f,.862f,.936f,refl.y);
   float strip=bell(refl.x,.674f,.069f)*s(-.15f,.27f,refl.y);
   float sun=pow16(pow4(sat(dot(refl,norm(V{-.407f,.513f,.562f})))));
   V reflected=rgb(0xd1ebff)*(.187f*loom+.26f*pane+.217f*strip)+rgb(0xffefd1)*(sun*.618f+.194f*rim);
   flash+=reflected*(.472f+.528f*shadow);
   spec=.246f;gloss=.83f;trans=.073f;wrap=.215f;
 }
