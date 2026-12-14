#pragma once
namespace harp {
struct Mirror{
 Frame buf,alpha;
 Camera cam;
 Mirror(int w,int h,Camera c,Press& a):buf(w,h),alpha(w,h),cam(c){
   Press inv;
   for(auto t:a.tris){
     if(max({t.p.y,t.q.y,t.r.y})<=0)continue;
     t.p.y*=-1;t.q.y*=-1;t.r.y*=-1;t.n.y*=-1;t.l.y*=-1;t.k.y*=-1;
     inv.tris.push_back(t);
   }
   Raster r(w,h);Sun sun;sun.resolution=0;
   r.draw(inv,c,sun);
   for(int i=0;i<w*h;i++){
     int id=r.ids[i];if(id<0)continue;
     const auto& m=inv.tris[id].ink;
     float illum=.55f+.48f*abs(unit(r.normal[i]).x);
     alpha.pix[i]=V(1);
     buf.pix[i]=m.color*illum*(m.mat==FIRE?2.f:1.f)+V(.008f);
   }
   buf.blur(1);alpha.blur(1);
 }
 V sample(V q,V base){
   V a=cam.screen(q,buf.w,buf.h);
   V tint=buf.bilerp(a.x-.5f,a.y-.5f);
   float cover=alpha.bilerp(a.x-.5f,a.y-.5f).x;
   return base*(1-.235f*cover)+tint*.235f;
 }
};
void take(Tank& bath,int f,int w,int h){
   Action a(bath,f);
   float across=ease(24,98,f),up=ease(98,135,f),follow=ease(93,137,f);
   float orbit=ease(5,125,f);
   V aim(-.056f+2.31f*across+.18f*up,.85f-.47f*across+2.51f*follow,.14f-.12f*up);
   float span=9.47f-5.18f*across-1.21f*up;
   Lens l(w,h,w>768?3:2);Press s;
   l.view(aim+V(.85f-2.10f*orbit,8.81f-3.91f*across-3.41f*up,8.36f-2.53f*across-.83f*up),aim,span,-.06f+.082f*across+.046f*up);
   l.light({-.69f,1,-.37f},V(.4f,.1f,0),9.45f,1700,.007f);
   harpframe(s,a);rock(s,a);note(s,a);
   Mirror m(w*3/4,h*3/4,l.cam,s);
   tankbody(s);
   auto pebble=[&](V p,V n,V ref,float lit){
      V q=a.pebble.inv(p)*5;
      float crease=.18f+q.y+.46f*q.x+.125f*noise3(q*4.8f)+.06f*cosf(q.z*9.f);
      V body=mix(rgb(0x592649),rgb(0xd85736),sat(.47f+.41f*q.y+.11f*q.x+.18f*noise3(q*3)));
      body=mix(body,rgb(0xffdd99),.87f*ease(.161f,.101f,abs(crease))+.84f*bell((crease+.246f)*32));
      body+=.038f*noise3(q*32)+.025f*noise3(q*62);
      return body*(.46f+.62f*sat(dot(l.sun.dir,n))*lit+.15f*n.y)+V(.37,.53,.48)*bell((ref.x+.62f)*9)*ease(-.5f,.87f,ref.y)+V(1,.99,.78)*pow16(pow4(sat(dot(ref,l.sun.dir))))*lit;
   };
   auto shader=[&](Sample o){
     V n=o.n,p=o.p,r=o.ref,c=o.base;
     float rim=pow4(1-o.nv),light=.445f+.54f*sat(o.nl+.09f)*o.sh+.137f*sat(n.y);
     float occ=1-.39f*o.ao;
     float sun=pow16(pow4(sat(dot(r,l.sun.dir))))*o.sh;
     float strip=bell((r.x+.63f)/.115f)*ease(-.43f,.81f,r.y);
     float bar=bell((r.y-.41f)*16)*ease(0,.48f,r.x);
     V spec=V(1,.93,.71)*(sun+.41f*bar)+V(.67,.91,1.06)*(.54f*strip+.32f*rim);
     float d=len2(p-a.knot),dist=len2(p-a.peg);
     float flare=a.gain*.044f/(.035f+d)+a.kick*.1f/(.068f+dist)+a.early*.044f/(.04f+d);
     V shine=V(1.32f,.64f,.085f)*flare;
     if(o.m==WATER){
       float y=bath.level.read(p.x,p.z);p+=o.eye*(y/o.eye.y);
       float dx=bath.gx.read(p.x,p.z),dz=bath.gz.read(p.x,p.z);
       V foot=p-X*heel;foot.y=0;
       float rx=len(foot),meniscus=bell((rx-.149f)*24);
       V N=unit(V(-dx-meniscus*foot.x,1,-dz-meniscus*foot.z));
       V refl=reflect(-o.eye,N);
       float u=p.x-(o.eye.x+dx)*.128f,v=p.z-(o.eye.z+dz)*.128f;
       float caust=control?1:bath.light.read(u,v);
       float edge=sq(p.x/A)+sq(p.z/B);
       float tiles=fbm(u*3.2f,v*3.2f,3);
       V water=mix(rgb(0x093645),rgb(0x008b8e),.23f+.64f*ease(1.08f,.21f,edge));
       water+=V(.026f,.045f,.045f)*min(1.3f,caust);
       water+=V(.021f,.047f,.053f)*tiles+V(.022,.029,.017)*noise(u*11,v*11);
       // Scalloped tesserae on the submerged ceramic, quiet away from the rim.
       float phi=atan2f(v/B,u/A),rad=sqrtf(sq(u/A)+sq(v/B));
       float leaf=abs(sinf(24*phi));
       float carving=.64f*bell((rad-.90f)*118)+.38f*bell((rad-.926f)*193)+.69f*bell((rad-.78f-.109f*leaf)*89);
       water+=V(.31,.21,.021)*carving*ease(.5,1,rad);
       float sh=0;
       for(auto k:{-1.f,1.f})for(auto t:{-1.f,1.f}){
          sh+=l.r.shadow(o.p+V(k*.019f,.014f,t*.011f));
          sh+=l.r.shadow(o.p+V(k*.011f,.014f,t*.019f));
       }
       float shadow=1-.35f*(1-sh*.125f)-.44f*bell(rx/.33f)-.31f*bell((p.x-post)/.33f)*bell((p.z+.16f)/.28f);
       float dark=bell((u-a.drop.x-.14f)/.312f)*bell((v-a.drop.z-.05f)/.25f)*ease(.87f,0,a.drop.y);
       water*=shadow*(1-.62f*dark);
       water+=V(1.25f,.513f,.131f)*(1-expf(-max(0.f,caust-.977f)*.725f))*(.53f+.47f*shadow);
       water+=V(.34f,.2f,.037f)*ease(.795f,1.f,edge);
       // Refraction through this same slope reveals the stone beneath the wave.
       if(p.x<-1.34f&&a.drop.y<.17f){
         V e=-o.eye*.75f+N*(.75f*dot(o.eye,N)-sqrtf(.4375f+.5625f*sq(dot(o.eye,N))));
         V scale(1/.247f,1/.169f,1/.191f);
         V q=a.pebble.inv(p)*scale,t=V(dot(e,a.pebble.x),dot(e,a.pebble.y),dot(e,a.pebble.z))*scale;
         float l=dot(q,t),k=dot(t,t),det=l*l-k*(dot(q,q)-1);
         if(det>0){
           float z=(-l-sqrtf(det))/k;
           if(z>0){
             V norm=unit(a.pebble.dir((q+t*z)*scale));
             V stone=pebble(p+e*z,norm,reflect(e,norm),1);
             water=mix(stone*V(.78,.93,.96)+V(.094,.069,.013)*min(caust,2.5f),water,sat(.13f+z*.48f));
           }
         }
       }
       water=m.sample(p+V(-dx,0,-dz)*.96f,water);
       water+=V(1,.997,.85)*(.38f*meniscus+.61f*pow16(pow8(sat(dot(refl,l.sun.dir)))));
       water+=V(.49,.915,1)*(.136f*bell((refl.x+.33f)*18)*ease(.36f,.69f,refl.y)+.019f*noise(u*9,v*9));
       water+=shine*.71f;
       return water;
     }
     if(o.m==BACK)return c*(.76f+.099f*noise(p.x*4,p.y*.41f));
     if(o.m==MOTES)return c*(.42f+.23f*o.nv);
     if(o.m==TABLE){
       float x=p.x,z=p.z;
       float d=sqrtf(sq(x/A)+sq(z/B)),theta=atan2f(z/B,x/A);
       float r=fract(d*9-.23f),angle=fract(theta*90/tau+.23f);
       float rosette=abs(sinf(theta*45));
       float ornament=bell((r-.5f-.32f*rosette)*19)+bell((r-.5f+.32f*rosette)*19);
       float band=bell((r-.055f)*26)+.48f*bell((r-.143f)*34);
       return (c+V(.016,.025,.034)*noise(x*5,z*5)+V(.063,.131,.131)*ornament+V(.144,.136,.057)*band+V(.09,.16,.19)*bell((angle-.5f)*15)*bell((r-.50f)*8))*(.69f*light+.18f);
     }
     if(o.m==BRASS||o.m==RAYS){
       float finish=.18f+.41f*sat(r.y+.34f)+.39f*light+.57f*bell((r.y+.24f)*10)+.042f*noise(p.x*127,p.y*156);
       return (c*finish+spec*.99f+shine*(o.m==RAYS?.21f:.53f))*occ;
     }
     if(o.m==DARK){
       float grain=.057f*noise(p.x*41+p.y*3,p.y*4.3f);
       return (c*(light+grain)+spec*.46f+V(.016,.05,.075)*sat(-n.y)+shine*.27f)*occ;
     }
     if(o.m==STONE)return pebble(p,n,r,o.sh);
     if(o.m==ENAMEL)return (c*(light+.13f*noise3(p*72))+spec*.69f+shine*.41f)*occ;
     if(o.m==SPRAY)return c*.69f+spec+.144f;
     if(o.m==CROWN)return V(.121,.56,.605)*(.64f+light*.5f)+spec*.71f+V(.28,.46,.41)*pow4(1-o.nv)+V(.55,.58,.51)*bell((r.y-.18f)*5);
     if(o.m==STRING)return c*(.51f+.32f*light+.30f*o.nv+.077f*r.y+.023f*sinf(230.f*p.y))+spec*.41f+shine*.67f;
     if(o.m==SOLO){
       float flash=a.gain*bell((p.y-a.knot.y)*7.4f);
       float run=a.gain*window(-.61f,-.17f,0,.18f,p.y-a.knot.y);
       float braid=cosf(p.y*358.f+3*atan2f(n.z,n.x));
       float glint=bell((r.x+.515f)*6)+.72f*bell((r.x-.71f)*7);
       return c*(.43f+.36f*light+.26f*n.x+.079f*braid+.61f*glint)+spec*.49f+V(2.52f,1.33f,.782f)*flash+V(.88,.46,.12)*run+shine*.28f;
     }
     if(o.m==SUN)return c*(light+.16f*rim)+spec*.74f+V(1,.68,.21)*(a.arrival*.82f+1.64f*a.kick);
     if(o.m==FIRE)return c*(.81f+.54f*o.nv)+shine*.22f+V(1,.78,.39)*sun;
     return c*light*occ+spec*.43f+shine*.39f;
   };
   l.shoot(s,shader,[](V v){return V(.03,.07,.12);});
   // Pull focus off the reflective rim only after the wave reaches the harp.
   float pull=window(97,111,123,138,f);
   if(pull>0)for(int i=0;i<w*h;i++){
     float far=ease(.83f,2.4f,l.depth[i]-l.cam.focus);
     l.f.pix[i]*=1.f-.42f*pull*far;
   }
   l.lensblur(l.cam.focus,15.5f+.69f*across+3.1f*up+11.5f*pull,.91f-.41f*across,13);
   // Light scattered in the air is integrated along the viewing ray.
   // Stop at opaque foreground. Taper scattering two stops away from the loop.
   if(a.gain+a.kick>0)for(int j=0;j<h;j++)for(int i=0;i<w;i++){
     V ray=l.ray(i,j);
     auto scatter=[&](V p,float radius){
        V q=p-l.cam.b.p;
        float t=dot(ray,q)/dot(ray,ray);
        float soft=ease(-radius,.04f,l.depth[j*w+i]-t);
        float d=len2(ray*t-q)/sq(radius);
        return soft*(.62f*expf(-d*2.4f)+.38f*expf(-d*.48f));
     };
     l.f.at(i,j)+=V(1,.478,.052)*(a.gain*.82f*scatter(a.knot,.268f)+a.kick*.49f*scatter(a.peg+Z*.121f,.41f));
   }
   l.f.halo(.155f,.74f,.009f);
   l.f.halo(.044f,.99f,.026f);
   l.print(.62f,.0078f,.82f,1.088f);
}
}
