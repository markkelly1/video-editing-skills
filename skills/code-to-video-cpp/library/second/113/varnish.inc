 V surface(const Pixel&a,const Raster&r)const{
   V P=a.p,n=a.n,c=a.ink.color,v=-a.ray;
   int m=a.ink.mat;
   float shadow=a.l;V l=sun.dir;
   float diff=pos(a.nd)*shadow,up=.5f+.5f*n.y;
   float edge=pow4(1.f-a.nv);
   V h=unit(l+v);
   float gloss=pos(dot(n,h)),rim=pos(dot(n,V(.74f,.55f,-.38f)));
   if(m==wall||m==marley){
     // A small penumbra at the throw of the theatrical profile.
     float width=m==wall?.004f:.0024f;
     float d0=2.f/r.smul;
     float pass=r.shadow(P+n*d0+r.light.x*width)+r.shadow(P+n*d0-r.light.x*width)+r.shadow(P+n*d0+r.light.y*width)+r.shadow(P+n*d0-r.light.y*width);
     diff=pos(a.nd)*(.28f*shadow+.18f*pass);
     // Tungsten profile projecting a precise field stop across the painted cyclorama and boards.
     float u=P.x-1.643f,w=(m==wall?P.y-1.021f:-.822f-(P.z+1.9f)*.586f);
     float d=sq(u)+sq(w),pool=ease(4.13f,3.972f,d);
     if(m==marley)pool=ease(4.7f,1.72f,sq(P.x)+sq(P.z+.29f))*.86f;
     float light=.143f+.780f*pool+.143f*ease(5.f,.15f,d);
     float stain=.014f*noise(P.x*34.f,(P.y+P.z)*31.f)+.007f*noise(P.x*9.f,(P.y+P.z)*7.f);
     if(m==marley){
      stain+=noise(P.x*8.f,P.z*125.f)*.026f-.057f*ease(.020f,0.f,fabsf(fract(P.z*5.79f)-.5f));
      stain-=.221f*gauss((P.x+.858f)*11)*gauss(P.z*2.3f);
     }
     V base=V(.25f,.273f,.312f)*(.561f+.439f*pool);
     V lit=base+c*(diff*(m==wall?.896f:2.06f)*light+stain);
     if(m==marley)lit+=V(.23f,.192f,.167f)*edge;
     return lit*(1.f-.313f*a.ao);
   }
   V lit=c*(V(.227f,.258f,.328f)+V(.202f,.209f,.217f)*up+V(.779f,.709f,.598f)*diff);
   lit+=c*V(.267f,.232f,.172f)*pos(-n.y);
   float shine=m==gilt?.76f:m==enamel?.63f:m==steel?.98f:m==flock?.137f:m==silk?.156f:.28f;
   float key=pow32(gloss)*(.31f+.93f*pow64(gloss))*shadow;
   V reflected=reflect(a.ray,n);
   float strip=gauss((reflected.x-.682f)*9.f)*ease(-.5f,.4f,reflected.y)*ease(.24f,.72f,reflected.z);
   V spec=m==gilt?V(1.f,.852f,.493f):V(1.f,.958f,.872f);
   lit+=spec*(key+strip*.628f+edge*.231f)*shine;
   if(m==flock||m==satin)lit+=V(.268f,.285f,.321f)*(pow4(rim)*.98f+pow8(1.f-a.nv)*.423f);
   if(m==flock||m==satin)lit+=V(.093f,.047f,.032f)*pow4(pos(dot(n,V(-.65f,.38f,-.653f))));
   if(m==silk)lit+=V(.193f,.042f,.018f)*(.67f+.33f*edge);
   if(m==steel||m==gilt)lit+=spec*(.491f*gauss((reflected.y-.3f)*11.f)+.29f*gauss((reflected.y+.47f)*7.f));
   if(m==alloy){
     float f=.5f+.5f*reflected.y;
     float gold=.42f+.64f*ease(.04f,.56f,f)+.34f*gauss((f-.19f)*16);
     V spec=V(1.f,.762f,.356f);
     lit=lit*gold+spec*(.61f*gauss((f-.69f)*19.f)+.38f*gauss((f-.137f)*31.f)+.37f*pow4(pos(n.z))*.38f);
     lit+=V(.6f,.52f,.44f)*(.072f+gauss((reflected.x+.35f)*13.f)*.29f);
   }
   if(m==hide)lit+=V(.216f,.192f,.148f)*(.52f+.48f*shadow)+V(.039f,.026f,.015f)*noise(P.x*93.f,P.z*71.f);
   if(m==podium)lit+=V(.016f,.039f,.125f)*(1.f+noise(P.x*84.f,P.y*81.f)*.185f);
   return lit*(1.f-a.ao*.39f);
 }
