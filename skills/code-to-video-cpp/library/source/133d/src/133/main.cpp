#include "atelier.hpp"
// The tiny stage is built around a table at y=0. All fabric marks belong
// to the fabric and all sockets and eye surfaces move with their head.
const V skin=rgb(0xb3b1a0),rose=rgb(0xc48670),blush=rgb(0xa2635f),ash=rgb(0x69535d),scar=rgb(0x593338),
        skull=rgb(0xf2dfb6),bone=rgb(0xf6edd0),ivory=rgb(0xffefc3),coal=rgb(0x251c2d),ink=rgb(0x1b1120),
        claret=rgb(0xad2637),brick=rgb(0x98212b),teal=rgb(0x2e5253),plaid=rgb(0x534152),tweed=rgb(0x3e3746),pine=rgb(0x31565b),
        brass=rgb(0xc48a38),bright=rgb(0xf6ba68),mahogany=rgb(0x864437),wax=rgb(0xe4b571);
float flame;
const V blueLight=norm(V{-.693f,.614f,-.50f});
V candlePoint={2.006f,1.391f,.183f};
float power(float a,float b){return powf(sat(a),b);}
V Stage::background(float x,float y){return rgb(0x142637);}
V Stage::material(int m,V p,V n,V eye,V c,V uv,int x,int y,float z){
 if(m==BRIGHT||m==SPECK||m==INK)return c;
 if(dot(n,eye)<0)n=-n;
 float h=dot(n,lamp),cold=dot(n,blueLight),view=dot(n,eye);
 float rim=power(1-view,2.75f);
 V a=candlePoint-p;
 float dist=len(a);a=norm(a);
 float k=dot(a,n),candle=flame/(1+sq(dist)*.64f);
 if(m==PANE||m==DECOR||m==SET){
    float mott=.79f+.073f*noise(p*6)+.072f*noise(p*52);
    V col=c*(mott*(.38f+.189f*h+.133f*n.y));
    col+=V{159,69,17}*(candle*(.47f+.53f*k))+V{16,39,59}*sat(cold);
    return col;
 }
 float occ=ao(x,y,n,z),sh=shade(p,n);
 float spec=dot(n,norm(lamp+eye));
 float gl=dot(n,norm(a+eye));
 float glBlue=dot(n,norm(blueLight+eye));
 float key=s(-.25f,.92f,h)*(.179f+.821f*sh);
 float edge=power(sat(cold),1.5f);
 V light=V{.236f,.202f,.261f}*(.879f+.217f*n.y)+V{.943f,.67f,.368f}*key+V{.322f,.636f,.876f}*edge;
 light+=V{1,.451f,.15f}*(candle*(.141f+.919f*sat(k)));
 V rimBlue=V{79,177,218}*((rim+.191f)*edge);
 V amber=V{255,189,91};
 float grain=noise(uv*142.f);
 if(m==IRIS){
   float r=len(V{uv.x,uv.y,0}),ang=atan2f(uv.y,uv.x);
   V iris=mix(rgb(0x563d22),rgb(0xb9804f),s(.821f,-.711f,uv.y));
   iris=iris*(.981f+.08f*sinf(ang*20)+.12f*cosf(r*31+ang*35));
   iris=mix(iris,coal,s(.767f,.934f,r));
   iris=mix(iris,ink,s(.729f,.594f,r));
   V q=mix(iris,c,s(.917f,1.042f,r))*(light*.761f+gray(.36f));
   V gloss=amber*(.693f*power(spec,24)+power(gl,42)*candle);
   gloss+=V{238,331,436}*power(glBlue,128);
   gloss+=V{637,524,319}*power(spec,426);
   return (q+gloss)*(.23f+.77f*occ);
 }
 if(m==GOLD||m==METAL){
   V tint=m==GOLD?V{1,.709f,.32f}:V{.713f,.823f,1};
   float r=reflect(-eye,n).y;
   V metal=c*(light*.696f+gray(.042f+.256f*s(-.01f,.15f,r)));
   metal+=tint*(336*power(spec,42)+368*power(spec,166)+211*candle*power(gl,34)+163*bell((r-.611f)*11));
   metal+=V{147,214,235}*(power(glBlue,13)+.42f*rim);
   return metal*occ*(.961f+.081f*grain);
 }
 if(m==SKIN||m==CHIN){
    V bounce=V{.274f,.186f,.209f}+V{.894f,.676f,.567f}*(s(-.52f,.95f,h)*(.356f+.644f*sh));
    bounce+=V{.391f,.732f,.924f}*edge+V{1,.483f,.231f}*(candle*(.176f+.721f*s(-.29f,.827f,k)));
    V resin=c*bounce*(.961f+.061f*grain+.041f*noise(uv*61.f));
    resin+=V{39,9,4}*(bell((h+.042f)*2.29f));
    resin+=amber*((m==CHIN?.43f:.118f)*power(spec,37)*sh+.098f*candle*power(gl,39));
    return (resin+rimBlue*.485f)*(.218f+.782f*occ);
 }
 if(m==WOOD){
    float ring=noise(uv*V{4,5,17});
    float v=.86f+.054f*grain+.109f*ring+.061f*sinf(uv.z*151+5.1f*ring);
    return (c*light*v+amber*(.128f*power(spec,29)*sh+.25f*candle*power(gl,23)))*occ;
 }
 if(m==CLOTH||m==SILK||m==HAIR){
    float row=uv.x*177+uv.z*133;
    float n1=sinf(row+.62f*sinf(uv.y*118));
    float thread=grain*.164f+.052f*n1+.061f*sinf(uv.y*227+n1);
    V q=c*light*(.906f+thread)+rimBlue*.52f;
    q+=V{104,91,111}*(rim*(.141f+.43f*sat(h))*(1.08f+thread));
    if(m!=CLOTH)q+=V{136,110,73}*(.56f*power(spec,17)*sh+.42f*power(glBlue,21));
    return q*occ;
 }
 return (c*light*(.93f+.061f*grain)+rimBlue*.39f+amber*(power(spec,33)*sh*.117f))*occ;
}
#include "clock.hpp"
#include "maker.hpp"
#include "room.hpp"
void Stage::run(int fi){
 frame=fi;verts.clear();faces.clear();
 float f=fi;
 auto p=action(fi);
 float turn=s(0,143,f);
 float aim=::key(f,{{0,1.109f},{41,1.146f},{68,1.295f},{99,1.138f},{143,1.114f}});
 V target={-.008f+.043f*turn,aim,.189f};
 V camera=target+ry(-.013f+.177f*turn)*V{0,.518f-.337f*turn,6.356f};
 float width=::key(f,{{0,5.13f},{48,5.038f},{68,5.521f},{117,5.234f},{143,5.042f}});
 view(camera,target,width,{.055f,1.161f,.274f},16.f,-.038f+.062f*turn);
 sun({.727f,.969f,1.166f},{0,1.174f,.142f},5.126f);
 softness=.173f;keep=.648f;aoStrength=.851f;
 grain=2.954f;vignette=.66f;exposure=1.098f;bloom=0;
 flame=1.05f+.074f*sinf(.694f*f)+.039f*sinf(.191f*f);
 room(*this,f);
 stageBox(*this,p);toy(*this,p);
 suit(*this,p);portrait(*this,p);winder(*this,p);
 raster<true>();raster<false>();resolve();
 V lampProject=cam.project(candlePoint);
 float xx=.5f*w+.5f*cam.focal*lampProject.x/lampProject.z;
 float yy=.5f*h-.5f*cam.focal*lampProject.y/lampProject.z;
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
    float r=(sq(x-xx)+sq(y-yy))/sq(.061f*w);
    image[y*w+x]+=V{124,49,8}*(flame*(.32f*expf(-.496f*r)+.68f*expf(-3.63f*r)));
 }
 glow(*this,214,.074f,.012f);
 glow(*this,247,.143f,.039f);
 print();
}
int main(int argc,char**argv){
 if(argc!=6)return 2;
 Stage d('b',atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++)d.run(atoi(argv[4])+i);
}
