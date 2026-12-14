#include "atelier.hpp"
const V skin=rgb(0xf3ad81),honey=rgb(0xe99163),blush=rgb(0xed6b67),lip=rgb(0xbc4b50),umber=rgb(0x451a26),hair=rgb(0x63263a),dark=rgb(0x2e152c),gold=rgb(0xfac05d),ivory=rgb(0xffeed5),gown=rgb(0x7775ca),blue=rgb(0x3a2d7d),rose=rgb(0xd25386),pond=rgb(0x39d1d3);
V moon=norm(V{-.51f,.77f,-.65f});
V beacon;
float lampStrength;
float power(float a,float k){return powf(sat(a),k);}
V Stage::background(float x,float y){
 V r=norm(cam.axes*V{x-rw*.5f,rh*.5f-y,-cam.focal});
 V sky=mix(rgb(0x435e9c),rgb(0x051238),s(-.157f,.195f,r.y));
 float l=noise(r*V{6,28,7})+.41f*noise(r*V{17,61,17});
 return sky+V{11,15,37}*l;
}
V Stage::material(int m,V p,V n,V v,V c,V uv,int x,int y,float z){
 if(m==BRIGHT||m==SPECK||m==INK)return c;
 if(dot(n,v)<0)n=-n;
 float e=dot(n,v),h=dot(n,lamp),cold=dot(n,moon);
 if(m==PANE||m==SET||m==DECOR){
    float f=.64f+.26f*h+.24f*cold+.036f*noise(p*5);
    return mix(c*f,rgb(0x53639f),.32f*s(0,12,z-focus));
 }
 V to=beacon-p;
 float dist=len(to);
 V a=to/max(.00001f,dist);
 float g=dot(a,n),shine=lampStrength/(1+6.7f*dist*dist);
 float sh=shade(p,n);
 float aoAmount=ao(x,y,n,z);
 float ref=dot(norm(a+v),n);
 float gloss=dot(norm(lamp+v),n);
 float rim=power(1-e,2.62f);
 V light={1,.72f,.416f};
 V cool={.41f,.611f,1};
 if(m==IRIS){
    float rr=len(V{uv.x,uv.y,0}),r=atan2f(uv.y,uv.x);
    V iris=mix(rgb(0x27747b),rgb(0x90e7c7),s(.133f,-.817f,uv.y));
    iris=iris*(.94f+.044f*sinf(42*r)+.067f*cosf(23*r+rr*7));
    iris=mix(iris,dark,s(.82f,.987f,rr));
    iris=mix(iris,rgb(0x170e23),s(.673f,.617f,rr));
    V eye=mix(iris,ivory,s(.953f,1.031f,rr));
    eye=eye*(.541f+.48f*s(.13f,.74f,uv.z))*(.81f+.173f*h);
    eye+=V{343,297,197}*power(gloss,325);
    eye+=V{381,287,149}*(shine*power(ref,302));
    eye+=V{183,231,283}*power(dot(norm(moon+v),n),192);
    eye+=V{331,376,556}*s(.219f,.128f,len(V{uv.x+.291f,uv.y-.359f,0}));
    eye+=V{183,153,141}*s(.143f,.081f,len(V{uv.x-.429f,uv.y-.137f,0}));
    return eye;
 }
 float wrap=s(-.51f,.93f,h);
 float key=(.22f+.78f*sh)*wrap;
 float secondary=(.73f+.27f*n.y);
 V ambient=V{.232f,.193f,.327f}*secondary;
 V lit=ambient+V{.776f,.668f,.518f}*key+cool*(.83f*sat(cold)+.187f*rim)+light*(shine*(.06f+sat(g))*1.76f);
 V glowBlue=V{67,122,215}*(power(sat(cold),2)*(.41f+rim)+.15f*rim);
 if(m==SKIN||m==CHIN){
    float scatter=s(-.664f,.88f,h)*(.48f+.52f*sh);
    V bounce=V{.334f,.234f,.342f}+V{.659f,.637f,.552f}*scatter+cool*(.541f*sat(cold));
    bounce+=V{1,.691f,.42f}*(shine*(.15f+s(-.64f,.91f,g))*1.267f);
    V flesh=c*bounce;
    flesh+=V{48,7,2}*(.79f*bell((h+.081f)*1.96f)+shine*bell((g+.13f)*2.2f));
    flesh+=V{59,42,33}*(power(gloss,36)*sh+shine*power(ref,34));
    if(m==CHIN)flesh+=V{178,103,81}*(power(gloss,164)*sh+shine*power(ref,146));
    return (flesh+glowBlue*.73f)*(.391f+.609f*aoAmount);
 }
 if(m==HAIR){
    float line=noise(uv*V{116,7,96});
    V res=c*lit*(.914f+.19f*line);
    res+=V{158,84,69}*(power(gloss,18)*sh+shine*power(ref,17))*(.76f+.52f*line);
    res+=V{145,111,181}*power(dot(norm(moon+v),n),31);
    return (res+glowBlue*.751f)*(.19f+.81f*aoAmount);
 }
 if(m==GOLD||m==METAL){
    float r=reflect(-v,n).y;
    V tint=m==GOLD?V{1,.736f,.411f}:V{.54f,.852f,1};
    V res=c*(lit*.72f+gray(.053f+s(.092f,.12f,r)*.296f));
    res+=tint*(154*power(gloss,19)+366*power(gloss,144)+131*bell((r-.58f)*14)+shine*375*power(ref,25));
    res+=V{96,157,219}*(bell((r+.31f)*13)+rim*.5f);
    return res*aoAmount;
 }
 float weave=.96f+.029f*noise(uv*118);
 V res=c*lit*weave+glowBlue;
 if(m==SILK){
    res+=V{128,139,237}*(.76f*rim+.357f*power(gloss,16)*sh);
    res+=V{101,57,32}*shine*power(ref,26);
 }
 if(m==LEAF)res+=V{61,18,47}*rim;
 return res*aoAmount;
}
#include "dancer.hpp"
#include "garden.hpp"
void Stage::run(int fi){
 frame=fi;verts.clear();faces.clear();
 float f=fi,arrival=s(0,75,f),depart=s(94,143,f);
 V target={-.043f+.092f*arrival+.136f*depart,.726f+.151f*arrival+.038f*depart,.157f};
 float h=.029f-.054f*arrival;
 V camera=target+ry(.16f-.169f*arrival+.061f*depart)*V{0,.13f-.223f*arrival,5.16f};
 view(camera,target,3.784f-.56f*arrival+.415f*depart,{-.131f,1.032f,.256f},13.7f,h);
 sun({.821f,.751f,.861f},{-.387f,.936f,.14f},2.731f);
 softness=.217f;keep=.447f;aoStrength=.664f;
 grain=1.23f;vignette=.573f;exposure=1.058f;bloom=0;
 Story scene=pose(f);
 beacon=scene.bfly;lampStrength=.72f+.087f*sinf(f*.307f);
 garden(*this,f);dancer(*this,scene);butterfly(*this,scene);
 raster<true>();raster<false>();resolve();
 // Forward scattering from the luminous wings, limited by actual scene depth.
 V q=cam.project(beacon);
 float bx=.5f*w+.5f*cam.focal*q.x/q.z,by=.5f*this->h+.5f*cam.focal*(-q.y)/q.z;
 for(int y=0;y<this->h;y++)for(int x=0;x<w;x++){
   int i=y*w+x;
   float r=(sq(x-bx)+sq(y-by))/sq(w*.054f);
   image[i]+=V{71,37,6}*((.14f*expf(-r*.174f)+.86f*expf(-r))*s(q.z-.263f,q.z+.033f,depths[i].z));
 }
 glow(*this,179,.083f,.011f);
 glow(*this,231,.169f,.041f);
 print();
}
int main(int argc,char**argv){
 if(argc!=6)return 2;
 Stage d('b',atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++)d.run(atoi(argv[4])+i);
}
