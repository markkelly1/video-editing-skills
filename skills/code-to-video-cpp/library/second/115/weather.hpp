// Atmospheric washes evaluated on the viewing ray, before the meniscus pass.
namespace wind {
float paper(V p){
 return noise(p*4.63f)+.54f*noise(p*10.72f)+.27f*noise(p*28.91f);
}
V pigment(V b,V uv,float rim){
 if(control)return b;
 float wash=paper(uv),drag=noise2((uv.x+.44f*uv.y)*19,uv.y*62+12*uv.z);
 b=mix(b,white,.265f*s(.12f,.87f,wash)+.101f*s(.31f,.67f,drag));
 return b*(.98f+.084f*wash-.127f*rim);
}
float cloud(float x,float y){
 float w=noise2(x,y)+.53f*noise2(2*x+71,2*y)+.242f*noise2(4.31f*x,4.45f*y)
       +.12f*noise2(9*x,8.89f*y)+.063f*noise2(17*x,19*y);
 return w;
}
V atmosphere(Stage&d,V p,V c){
 float f=d.frame;
 V ray=p-d.cam.eye;float dep=-ray.z;
 if(dep<8.f)return c;
 float open=s(36,129,f);
 V dir=ray/dep;
 float x=dir.x,y=dir.y,sun=sq(x-.046f)+sq(y-.265f);
 // High bank moves aside. Low vapor, moving faster, wraps the mountain.
 V a=d.cam.eye+dir*(d.cam.eye.z+11);
 float u=a.x-.044f*f-.19f*sinf(f*.07f),v=a.y;
 float n=cloud(u*.46f,v*.57f+9);
 float n2=cloud(.83f*u+11,.78f*v+4);
 float r=sqrtf(.37f*sq(a.x-5.9f)+sq(v-7.44f));
 float hole=r-9.84f*open-1.1f*n-.56f*n2+2.8f;
 float density=min(hole,min(v+1.54f+.37f*n-.92f*open+.76f*n2,11.1f-v-1.62f*n));
 float mask=s(-.84f,.18f,density);
 float edge=s(2.51f,-.26f,density+.36f*n2);
 float fill=s(-.78f,1.16f,n+.44f*n2+.12f*v-.14f);
 V col=mix(rgb(0x59789b),rgb(0xd7e2e4),fill);
 col=mix(col,mix(rgb(0xf9eed9),rgb(0xffe8bb),open),edge*(.34f+.6f*open));
 col=mix(col,rgb(0xfffae9),.63f*s(.98f,.01f,abs(density+.12f*n2))*open);
 if(!control){
   col+=gray(8.3f*paper(V{u*.33f,v*.33f,4.8f}));
   col=mix(col,rgb(0x58809b),.18f*s(.28f,.03f,abs(density-.24f)));
 }
 c=mix(c,col,mask*s(10.3f,14.4f,dep)*(.80f-.035f*open));
 // Broken, long brush strokes at several altitudes.
 float ux=a.x-.067f*f;
 float tissue=cloud(.31f*ux+4,v*2.4f+.1f*u);
 float drift=.51f*n+.23f*tissue;
 float low=s(-2.f,.4f,2.09f*open-v+drift+.74f);
 float wisp=s(.42f,1.13f,tissue+.19f*n2)*.61f;
 V cirrus=mix(rgb(0xe3e9e5),rgb(0xfff3d7),s(-.04f,.24f,y)*open);
 c=mix(c,cirrus,(low*.30f+wisp*(1-.42f*low))*s(8,16,dep));
 float raydir=(x-.046f)/max(.04f,.312f-y);
 float shaft=s(.25f,.83f,noise2(3.1f*raydir,4)+.36f*noise2(9.4f*raydir,7));
 c=mix(c,rgb(0xffedbe),s(.015f,.11f,.265f-y)*open*.26f*shaft*bell((x-.046f)*3.1f));
 c+=V{22,15,6}*(expf(-sun*25)*open);
 return c;
}
V sky(Stage&d,float x,float y){
 V v=d.ray(x,y);float u=v.x/-v.z,t=v.y/-v.z;
 float sun=sqrtf(sq(u-.046f)+sq(t-.265f));
 float scud=cloud(u*8-.019f*d.frame,14*t);
 V c=mix(rgb(0xffefd5),rgb(0x3187a8),s(.186f,.411f,t+.05f*scud));
 c=mix(c,rgb(0xfff1d5),s(.28f,.83f,scud)*.72f);
 c=mix(c,rgb(0xffdb83),expf(-sq(sun/.117f))*.82f);
 c=mix(c,rgb(0xfffdf0),s(.041f,.039f,sun));
 if(!control)c+=gray(6*paper(V{u*7,t*7,13}));
 return atmosphere(d,d.cam.eye+v*65,c);
}
V shade(Stage& d,int m,V p,V n,V eye,V c,V uv,int x,int y,float z){
 float f=d.frame,open=s(39,121,f);
 float ndl=dot(n,d.lamp);
 if(m==PEAK||m==VALLEY||m==PINE){
   int i=m==PINE?4:int(roundf(uv.z));
   float l=s(-.33f,.93f,ndl+.071f*noise2(p.x,p.y));
   float scritch=control?0.f:paper(p*V{.29f,.13f,.23f});
   V b=mix(c*V{.77f,.85f,.95f},c*V{1.14f,1.12f,1.01f},l);
   if(m==PEAK){
     float streak=noise2(p.x*4+p.y*.96f,p.y*.73f+2.8f*p.z);
     float snow=s(.45f,.72f,uv.x+.20f*streak+scritch*.24f+.23f*n.y)*s(-.5f,4.15f,p.y+.27f*streak);
     float light=s(-.19f,.91f,ndl+.13f*streak);
     float lit=s(.78f,9.f,p.y+.7f*uv.y)*open;
     b=mix(b,rgb(0xc79267),light*lit*.74f);
     V ice=mix(rgb(0x97b4cd),mix(rgb(0xfff9ea),rgb(0xffdaad),.66f*lit),light);
     b=mix(b,ice,snow);
     b=mix(b,rgb(0xc6d5d8),i?.034f:.48f);
   }
   if(m!=PINE)b=mix(b,rgb(0xebf1ec),s(.21f,.86f,scritch)*.22f);
   b+=gray(9.2f*scritch);
   b=mix(b,rgb(0xc4d6df),s(4.6f,17.6f,z)*.19f+.24f*s(2,-5,p.y));
   return atmosphere(d,p,b);
 }
 float sh=d.shade(p,n),k=s(-.8f,.92f,ndl)*(.46f+.54f*sh);
 float rim=pow4(1-sat(dot(n,eye)));
 V b=mix(c*V{.53f,.61f,.73f}+rgb(0x243650)*.39f,c*V{1.19f,1.08f,.95f},k);
 if(m==SAIL){
   if(uv.y<1){
    // A hand-reserved sunburst printed directly on the creasing silk.
    float x=uv.x,y=uv.y*(uv.y<0?1.57f:.87f);
    float r=sqrtf(sq(x)+sq(y)),a=atan2f(y,x);
    float petals=.207f+.121f*pow4(.5f+.5f*cosf(12*a))+.011f*sinf(21*a);
    float mark=s(petals+.015f,petals-.012f,r);
    mark=max(mark,s(.013f,.004f,abs(r-.144f)));
    V hue=mix(gold,pale,s(.152f,.132f,r));
    b=mix(c*V{.87f,.72f,.76f},c*V{1.13f,1.05f,1.17f}+V{0,9,3},k);
    b=mix(b,hue,mark);
   }
   uv=uv*.68f;
 }
 if(m==BARK){
   b=mix(b,rgb(0xdf9854),.36f*s(.43f,.92f,noise2(uv.z*8.8f,uv.x*52+uv.y*36))*k);
   uv=uv*1.54f;
 }
 if(m==BLADE||m==LEAVES||m==KNOT)b=mix(c,b,.54f);
 return pigment(b,uv,rim);
}
}
