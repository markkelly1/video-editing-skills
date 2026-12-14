#include "atelier.hpp"
const V ink=rgb(0x160f2f), indigo=rgb(0x292245), purple=rgb(0x48426a),wine=rgb(0xb41240), vermilion=rgb(0xff2442),flame=rgb(0xff7251),
        bone=rgb(0xfff1cc),chalk=rgb(0xfffaf3), gold=rgb(0xffb336), hair=rgb(0x262041),ice=rgb(0x59edff);
const V east=norm(V{1,0,.32f}),near=norm(cross(east,Y));
V sky(V r,float t){
 float y=r.y;
 V c=mix(rgb(0xffbd73),rgb(0xf04c67),s(-.035f,.145f,y));
 c=mix(c,rgb(0x4d3578),s(.11f,.33f,y));
 c=mix(c,rgb(0x25214f),s(.28f,.48f,y));
 float h=y+.009f*noise2(r.x*10+t*.067f,y*23)+.0028f*noise2(r.x*39+t*.25f,y*59);
 float p=noise2(r.x*5+t*.09f,h*41)+.48f*noise2(r.x*23+t*.18f,h*96)+.237f*noise2(r.x*48,h*213);
 float m=s(.19f,.32f,p)*s(-.01f,.148f,y);
 c=mix(c,mix(rgb(0xf87572),rgb(0x442562),s(.112f,.23f,y)),m*.61f);
 c+=V{57,33,12}*.98f*bell((p-.21f)*16)*s(-.01f,.16f,y);
 float l=len(r-norm(V{-.131f,.114f,-1}));float a=s(.105f,.104f,l);
 c+=V{134,66,15}*bell(l*6);
 c=mix(c,mix(V{423,320,204},V{327,220,132},s(.062f,-.004f,y)),a);
 if(p>.72f)c=mix(c,rgb(0xef6e68),s(.72f,.84f,p)*s(.22f,.075f,y)*.85f);
 return c;
}
V feet[2];
V Stage::background(float x,float y){
 V r=norm(cam.axes*V{x-rw*.5f,rh*.5f-y,-cam.focal});
 if(r.y>-.0001f)return ::sky(r,frame/24);
 float t=frame/24;
 V p=cam.eye-r*(cam.eye.y/r.y);
 float z=cam.eye.z-p.z;
 float f=min(1.f,10.f/max(1.f,z));
 float wave=noise2(p.x*2.5f,p.z*29+t*3)*.33f+noise2(p.x*.7f-t*.2f,p.z*6+t*1.2f);
 float k=s(-.3f,.32f,wave);
 V c=mix(rgb(0x261b41),rgb(0xb74362),s(1.6f,15.f,z));
 c+=V{93,44,44}*(k*.44f+.53f*s(.57f,.68f,wave));
 float x0=abs(r.x+.131f+wave*.048f);
 c=mix(c,mix(rgb(0xff773e),V{397,263,119},k),.75f*s(.107f,.076f,x0)*s(-.033f,.33f,wave));
 for(V foot:feet){
    V q=p-foot;
    float k=bell(dot(q,east)*3.94f)*bell(dot(q,near)*7.1f)*s(.47f,.132f,foot.y);
    c=mix(c,ink,k*.91f);
 }
 return c;
}
V Stage::material(int m,V p,V n,V eye,V c,V uv,int x,int y,float z){
 if(m==HATCH) {
   V surface=p-eye*(p.y/eye.y);
   float t=frame/24;
   float wave=noise2(surface.x*1.75f,surface.z*23+t*2)*.42f+noise2(surface.x*.74f,surface.z*9+t*1.28f);
   return mix(background(x,y),c*V{.58f,.41f,.63f}+V{22,7,17},s(-.544f,.1f,wave)*.74f+.21f);
 }
 if(m==BRIGHT||m==SPECK||m==INK||m==PANE)return c;
 if(dot(n,eye)<0)n=-n;
 float l=dot(n,lamp),e=dot(n,eye);
 if(m==SET||m==DECOR)return c*(.95f+.16f*n.y+.046f*noise(p*2))+V{60,20,36}*s(.41f,.44f,l);
 float sh=shade(p,n);
 float direct=s(-.16f,-.116f,l)*s(.28f,.54f,sh);
 float high=s(.49f,.523f,l)*s(.28f,.54f,sh);
 V low=c*V{.55f,.43f,.68f}+V{8,4,21};
 if(m==SKIN)low=c*V{.851f,.61f,.69f};
 if(m==HAIR)low=rgb(0x18142f);
 if(m==SILK)low=c*V{.7f,.22f,.37f}+V{16,0,29};
 V res=mix(low,c,direct*.91f+high*.09f);
 float rim=s(.244f,.167f,e)*s(.03f,.34f,l)*sh;
 if(m==METAL||m==GOLD){
    float k=reflect(-eye,n).y;
    res+=V{104,81,56}*(.49f*s(.32f,.35f,k)+.95f*s(.092f,.047f,abs(k-.19f)));
 }
 if(m==HAIR)res+=V{104,58,104}*(.54f*s(.48f,.52f,n.y)+.42f*s(.11f,.021f,abs(n.y-.29f)));
 if(m==SILK)res+=V{71,28,7}*high;
 if(m==PAINT)res=mix(c*V{.83f,.66f,.786f},c,sh*s(-.39f,-.28f,l));
 return res+V{254,180,87}*(rim*.82f)+V{81,91,151}*(s(.147f,.072f,e)*s(-.23f,-.61f,n.y)*.75f);
}
#include "water.hpp"
#include "fox.hpp"
void Stage::run(int fi){
 frame=fi;verts.clear();faces.clear();
 Flight p=pose(frame);
 V target=p.aim;
 float leap=p.air,cut=p.swing;
 float f=fi;
 V eye=target+V{.75f-.0102f*f,-.32f-leap*.39f,5.31f+.24f*cosf(f*.043f)};
 view(eye,target,p.width,p.hip,3.35f,.035f-.109f*leap+.17f*pulse(66,77,81,103,f));
 sun({.45f,.88f,-.36f},p.hip,5.4f);softness=.016f;keep=.6f;
 grain=1.72f;vignette=.48f;exposure=1.046f;bloom=0;
 shore(*this,f);
 size_t vs=verts.size(),fs=faces.size();
 perform(*this,p);
 int delta=verts.size()-vs,df=faces.size()-fs;
 for(int j=0;j<2;j++)feet[j]=p.ankle[j]+east*.074f;
 if(p.air<.62f){
   for(int i=0;i<delta;i++){
      auto v=verts[vs+i];
      v.p.y=-abs(v.p.y);v.n.y=-v.n.y;
      v.p.x+=min(.065f,.098f*abs(v.p.y))*sinf(v.p.y*46+.16f*f);
      verts.push_back(v);
   }
   for(int i=0;i<df;i++){
     auto a=faces[fs+i];
     faces.push_back({a.a+delta,a.b+delta,a.c+delta,HATCH});
   }
 }
 water(*this,f,p.hip);
 raster<true>();raster<false>();resolve();
 glow(*this,218,.102f,.019f);
 print();
}
int main(int argc,char**argv){
 if(argc!=6)return 2;
 Stage d('c',atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++)d.run(atoi(argv[4])+i);
}
