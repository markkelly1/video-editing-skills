// From the nose of a stopping express to a typographic elevation in snow.
// Original outlines in metres. All counters are holes cut through deep portal faces.
#pragma once
#include "forms.hpp"
namespace Counter{
enum {ink,steel,flake,redcoat,glass,porcelain,glasslight,tar,faceplate,platform,mouth,clockface,rail};
const Ink black(0x111419,ink),black2(0x1b1e23,tar),metal(0x92999e,steel),white(0xf9fbfb,porcelain),rubi(0xf31a17,redcoat),wine(0x8e1816,redcoat),
   frosted(0xe7edf0,flake),wind(0x142127,glass),lamp(0xffefd0,glasslight),sign(0x0c1015,faceplate),deep(0x25282d,mouth),iron(0x4b5961,rail);
using Loop=vector<V>;
struct Contour:Loop{
   Contour(V a){push_back(a);}
   void corner(V p){push_back(p);}
   void curveTo(V a,V b,V c,int steps=13){
    V p=back();
    for(int i=1;i<=steps;i++)push_back(bez(p,a,b,c,float(i)/steps));
   }
};
Loop ellipse(float x,float y,float rx,float ry,int n=80){
 Loop out;for(int i=0;i<n;i++)out.push_back({x+rx*cs(i*tau/n),y+ry*sn(i*tau/n),0});return out;
}
vector<Loop> six(){
  Contour o({1.986f,4.794f,0});
  o.curveTo({1.839f,5.797f,0},{1.098f,6.345f,0},{.065f,6.345f,0});
  o.curveTo({-1.462f,6.345f,0},{-2.224f,5.103f,0},{-2.224f,2.875f,0},22);
  o.curveTo({-2.224f,1.059f,0},{-1.622f,-.048f,0},{-.004f,-.048f,0},20);
  o.curveTo({1.311f,-.048f,0},{2.176f,.824f,0},{2.176f,2.163f,0},19);
  o.curveTo({2.176f,3.369f,0},{1.408f,4.237f,0},{.229f,4.237f,0},18);
  o.curveTo({-.359f,4.237f,0},{-.799f,4.012f,0},{-1.093f,3.631f,0});
  o.curveTo({-1.041f,4.808f,0},{-.722f,5.38f,0},{.017f,5.38f,0});
  o.curveTo({.402f,5.38f,0},{.717f,5.202f,0},{.794f,4.794f,0});
  return {o,ellipse(.003f,2.114f,1.063f,1.149f)};
}
vector<Loop> eight(){
  Contour o({0,6.345f,0});
  o.curveTo({-1.165f,6.345f,0},{-2.002f,5.735f,0},{-2.002f,4.665f,0});
  o.curveTo({-2.002f,4.011f,0},{-1.717f,3.606f,0},{-1.210f,3.354f,0});
  o.curveTo({-1.835f,3.126f,0},{-2.202f,2.607f,0},{-2.202f,1.817f,0});
  o.curveTo({-2.202f,.645f,0},{-1.281f,-.048f,0},{0,-.048f,0},21);
  for(int i=(int)o.size()-2;i>0;i--)o.push_back(V(-o[i].x,o[i].y,0));
  return {o,ellipse(0,1.903f,1.023f,1.015f),ellipse(0,4.623f,.854f,.799f,64)};
}
struct Station:Atelier{
 float t,nose,stop,rock,pull,angle;
 V sunbeam;
 // Slice each non-convex shape at the exact vertex ordinates, then extrude the true boundary.
 void printType(Basis b,vector<Loop> paths,float depth,Ink c,Ink side){
    vector<float> levels;
    for(auto&loop:paths){
      int n=loop.size();
      for(int i=0;i<n;i++){
        V a=loop[i],d=loop[(i+1)%n];levels.push_back(a.y);
        V p=b.at(a),q=b.at(d),h=b.z*depth;
        V n0=unit(cross(p-b.at(loop[(i+n-1)%n]),b.z)),n1=unit(cross(q-p,b.z)),n2=unit(cross(b.at(loop[(i+2)%n])-q,b.z));
        V na=dot(n0,n1)>.72f?unit(n0+n1):n1,nb=dot(n1,n2)>.72f?unit(n1+n2):n1;
        squad(p,q,q-h,p-h,na,nb,nb,na,side);
      }
    }
    std::sort(levels.begin(),levels.end());levels.erase(std::unique(levels.begin(),levels.end()),levels.end());
    for(size_t j=1;j<levels.size();j++){
      float a=levels[j-1],d=levels[j];if(d-a<1.e-6f)continue;
      vector<std::pair<float,float>> cut;
      for(auto& loop:paths)for(int i=0;i<(int)loop.size();i++){
        V l=loop[i],r=loop[(i+1)%loop.size()];
        if(l.y>r.y)std::swap(l,r);
        if(l.y>a||r.y<d||l.y==r.y)continue;
        auto x=[&](float y){return mix(l.x,r.x,(y-l.y)/(r.y-l.y));};
        cut.emplace_back(x(a),x(d));
      }
      std::sort(cut.begin(),cut.end(),[](auto l,auto r){return l.first+l.second<r.first+r.second;});
      for(size_t k=1;k<cut.size();k+=2){
        auto [x,y]=cut[k-1];auto [u,v]=cut[k];
        quad(b.at(x,a),b.at(u,a),b.at(v,d),b.at(y,d),c);
        quad(b.at(x,a,-depth),b.at(u,a,-depth),b.at(v,d,-depth),b.at(y,d,-depth),side);
      }
    }
 }
 void mouthpiece(float x,float y,float rx,float ry,bool running){
   V p={x,y,-1.301f};
   for(int i=0;i<8;i++){
     V q=p-Z*i*1.207f;
     ring(q,X*rx,Y*ry,.995f,1.14f,0,tau,1.212f,deep,48);
     if(running){
      for(int s:{-1,1})box(q+V(s*.67f,.676f,.053f),{.113f,.061f,.573f},i%3==2?metal:lamp);
     }
   }
   oval(p-Z*8.866f,X*rx*1.057f,Y*ry*1.057f,Z*.041f,black,30,16);
 }
 void gate(int i){
   float x=-4.416f+4.979f*i;
   float y=i==0?2.114f:i==1?1.903f:4.183f;
   if(!control){
    Basis f=base({x,0,0});
    if(i==2)f=base({x,6.297f,0}).roll(pi);
    printType(f,i==1?eight():six(),1.31f,sign,black2);
    mouthpiece(x,y,i==1?1.023f:1.063f,i==1?1.015f:1.149f,i==0);
    if(i==1)mouthpiece(x,4.623f,.854f,.799f,false);
   }else{
    float bottom=y-1.111f;
    for(int s:{-1,1})box({x+s*1.21f,y-.556f,-.657f},{.337f,1.124f,1.31f},black2);
    ring({x,y,-.654f},X,Y,1.046f,1.374f,0,pi,1.309f,black2,44);
    if(i>0)box({x,bottom*.5f,-.567f},{2.771f,bottom,1.17f},metal);
    mouthpiece(x,y,1.058f,1.141f,i==0);
    box({x,y+1.702f,-.4f},{.77f,.941f,.103f},black);
    Basis f=base({x,y+1.323f,-.327f});
    if(i==2)f=base({x,y+2.076f,-.327f}).roll(pi);
    auto path=i==1?eight():six();for(auto& loop:path)for(auto &v:loop)v*=.119f;
    printType(f,path,.043f,white,white);
   }
 }
 void clock(float x,float y,float z,float r){
    V p={x,y,z};
    rod({x,.034f,z-.15f},p-Z*.15f,r*.067f,metal,16);
    disc(p,Z,r,.212f,black,72);
    disc(p+Z*.11f,Z,r*.937f,.012f,Ink(0xfcfcf9,clockface),72);
    for(int i=0;i<60;i++){
      float a=i*tau/60;V d=xy(a);
      float segment=i%5?.113f:.236f;
      beam(p+d*r*.859f+Z*.123f,p+d*r*(.859f-segment)+Z*.123f,r*(i%5?.023f:.061f),.009f,black,Z);
    }
    for(int i=0;i<3;i++){
      float a=i==0?2.677f:i==1?.438f:1.998f-t*tau/(24*60);
      V d=xy(a),w=p+Z*(.135f+i*.018f);
      beam(w-d*r*(i==2?.304f:.121f),w+d*r*(i==0?.518f:i==1?.749f:.713f),r*(i==2?.029f:.071f),.012f,i==2?rubi:black,Z);
      if(i==2)disc(w+d*r*.718f,Z,r*.077f,.021f,rubi,23);
    }
    disc(p+Z*.174f,Z,r*.05f,.017f,rubi,19);
 }
 void rails(float x,float y,float z){
   box({x,y-.233f,z*.5f-4.f},{1.186f,.241f,z+8},Ink(0xbebfc0,platform));
   for(float s:{-1,1}){
     box({x+s*.443f,y-.058f,z*.5f-4.f},{.074f,.117f,z+8},iron);
     box({x+s*.443f,y-.011f,z*.5f-4.f},{.111f,.024f,z+8},metal);
   }
   for(float d=-7.72f;d<z;d+=.396f)box({x,y-.088f,d},{1.362f,.077f,.127f},black2);
 }
 
 void wall(){
   box({0,-.313f,0},{56,.611f,44},frosted);
   vector<Loop> paths={{{-21.f,-.19f,0},{21.f,-.19f,0},{21.f,15,0},{-21.f,15,0}},
     ellipse(-4.416f,2.114f,1.091f,1.164f),
     ellipse(.563f,1.903f,1.094f,1.158f),ellipse(.563f,4.623f,.866f,.815f),
     ellipse(5.542f,4.183f,1.092f,1.162f)};
   if(control)paths.erase(paths.begin()+3);
   printType(base({0,0,-1.261f}),paths,.081f,frosted,frosted);
   for(int i=0;i<3;i++)gate(i);
   rails(-4.416f,1.403f,12.753f);
   rails(.563f,1.234f,2.403f);
   rails(5.542f,3.478f,.412f);
   for(int i=1;i<=2;i++){
     float x=-4.416f+i*4.979f,y=i==1?1.234f:3.478f,z=i==1?2.391f:.388f;
     if(i==1)box({x,(y-.338f)*.5f,z*.5f},{1.211f,y-.338f,z},white);
     for(int s:{-1,1}){
       box({x+s*.428f,y+.132f,z-.161f},{.133f,.277f,.125f},black);
       disc({x+s*.428f,y+.262f,z-.072f},Z,.087f,.071f,black);
     }
     box({x,y+.366f,z-.167f},{1.066f,.109f,.124f},rubi);
   }
   // A 0.12 m stop line runs into the left margin of the platform.
   for(int i=0;i<2;i++){
     float x=i?-2.486f:-6.419f,width=i?2.219f:2.297f;
     box({x,.718f,6.69f},{width,1.436f,13.395f},white);
     box({x,1.452f,6.69f},{width,.041f,13.394f},frosted);
     box({x+(i?-1:1)*(width*.5f-.179f),1.479f,6.69f},{.063f,.011f,13.394f},black);
     box({x,1.487f,7.682f},{width,.018f,.127f},rubi);
     box({x,1.266f,13.396f},{width,.128f,.018f},black);
   }
   clock(-7.67f,5.521f,.179f,.647f);
   // Low terraces follow the same module as the track mouths.
   for(int i=0;i<5;i++){
     float y=.941f-.189f*i;
     box({.563f,.5f*y,2.671f+i*.361f},{1.481f,y,.381f},frosted);
     box({.563f,y-.033f,2.863f+i*.361f},{1.481f,.014f,.011f},metal);
   }
 }
 void express(){
   // The roof, black visor and painted nose share one loft. Pitch the shell on the bogie.
   Basis bogie=base({-4.416f,1.406f,nose});
   Basis f=bogie.shift({0,.241f,-1.587f}).pitch(rock).shift({0,-.241f,1.587f});
   struct Row{float y,r,z;Ink c;};
   vector<Row> profile={
    {.119f,.526f,-.147f,black2},{.243f,.666f,-.113f,black2},{.298f,.681f,-.117f,white},
    {.34f,.703f,-.081f,rubi},{.517f,.731f,0,rubi},{.717f,.725f,-.029f,rubi},
    {.741f,.721f,-.045f,black},{.798f,.719f,-.089f,wind},{1.227f,.661f,-.321f,wind},
    {1.276f,.648f,-.354f,black},{1.348f,.585f,-.394f,rubi},{1.429f,.526f,-.433f,rubi},
    {1.487f,.349f,-.476f,rubi},{1.51f,.016f,-.53f,rubi}};
   auto pt=[&](int j,float a,float extra=0.f){
      auto g=profile[j];float snx=sn(a),cz=cs(a);
      return f.at((g.r+extra)*snx,g.y,g.z+(.549f+g.z)*(cz-1)+extra*cz);
   };
   for(int j=0;j+1<int(profile.size());j++){
     auto g=profile[j],h=profile[j+1];float k=(h.z-g.z)/(h.y-g.y),slope=(h.r-g.r)/(h.y-g.y);
     auto snorm=[&](float a){return unit(f.dir({sn(a),-k*sq(cs(a))-slope*sq(sn(a)),cs(a)}));};
     for(int i=-24;i<24;i++){
       float a=i*pi/48,b=(i+1)*pi/48;V n=snorm(a),m=snorm(b);
       squad(pt(j,a),pt(j,b),pt(j+1,b),pt(j+1,a),n,m,m,n,h.c);
     }
     for(int s:{-1,1}){
       V a=pt(j,s*pi*.5f),b=pt(j+1,s*pi*.5f),c=a-f.z*4.513f,d=b-f.z*4.513f;
       quad(a,b,d,c,h.c);
     }
   }
   box(f,{0,1.494f,-2.804f},{.049f,.026f,4.52f},rubi);
   box(f,{0,.252f,-2.614f},{1.261f,.196f,4.661f},black2);
   box(f,{0,.70f,-5.066f},{1.104f,1.171f,.269f},black);
   for(int i=0;i<10;i++)for(int s:{-1,1}){
     float z=-.736f-i*.451f;
     float half=i==2||i==8?.087f:.017f;
     V bot=f.at(s*.724f,.794f,z),top=f.at(s*.664f,1.231f,z);
     quad(bot-f.z*half,bot+f.z*half,top+f.z*half,top-f.z*half,(i==2||i==8)?rubi:black);
     box(f,{.734f*s,.513f,z},{.014f,.051f,.452f},white);
     if(i==2||i==8)for(int k:{-1,1}){
       rod(f.at(.733f*s,.412f,z+.125f*k),f.at(.728f*s,.712f,z+.125f*k),.007f,black,6);
       disc(f.at(.737f*s,.592f,z+.081f*k),f.x,.017f,.018f,black,10);
     }
   }
   for(float a:{-.944f,.944f,0.f}){
     V p=pt(7,a,.009f),q=pt(8,a,.009f);
     rod(p,q,a==0?.016f:.031f,black,9);
   }
   for(int s:{-1,1}){
     V l=pt(4,.664f*s,.021f);
     Basis lobe=f;lobe.p=l;lobe=lobe.yaw(s*.476f);
     globe(lobe,O,{.134f,.071f,.039f},black);
     for(int j:{-1,1})disc(lobe.at(.047f*j,0,.041f),lobe.z,j==s?.038f:.029f,.021f,lamp,18);
     rod(f.at(s*.267f,.783f,-.083f),f.at(s*.312f,1.041f,-.227f),.008f,metal,7);
     rod(f.at(s*.129f,1.034f,-.201f),f.at(s*.408f,1.041f,-.267f),.013f,black,7);
     for(float k:{-.883f,-1.391f,-4.261f,-4.738f}){
        V p=bogie.at(s*.43f,.148f,k);
        disc(p,X,.151f,.111f,black,27);
        disc(p+X*.063f*s,X,.072f,.032f,metal,18);
     }
     for(float k:{-1.079f,-4.48f})box(bogie,{s*.49f,.179f,k},{.129f,.135f,.913f},iron);
   }
   for(int k=0;k<5;k++){
     float y=.522f-.016f*k;
     bow(f.at(-.222f,y,-.008f),f.at(-.113f,y,.017f),f.at(.113f,y,.017f),f.at(.222f,y,-.008f),.0057f,.0057f,black2,10,6);
   }
   for(int i=0;i<16;i++)box(f,{0,1.505f,-2.52f-.077f*i},{.61f,.039f,.042f},wine);
   for(int s:{-1,1}){
     box(f,{s*.229f,1.496f,-.701f},{.036f,.058f,.349f},wine);
     box(f,{s*.661f,.267f,-2.679f},{.033f,.057f,4.206f},black);
     for(int i=0;i<7;i++){
       float a=s*(.527f+.046f*i);
       V p=pt(4,a,.002f);
       rod(p+Y*.088f,p+Y*.094f,.008f,rubi,6);
     }
   }
   rounded(f.shift({0,.336f,-.068f}),{.371f,.151f,.12f},.035f,black,2);
   box(f,{0,.329f,.004f},{.21f,.069f,.051f},metal);
   disc(f.at(0,1.317f,-.371f),f.z,.071f,.066f,black,26);disc(f.at(0,1.317f,-.349f),f.z,.057f,.057f,metal,26);
   disc(f.at(0,1.317f,-.331f),f.z,.044f,.041f,lamp,24);
   // Overhead collector folded to the loading gauge.
   for(int s:{-1,1}){
     V a=f.at(s*.144f,1.475f,-1.422f),b=f.at(s*.144f,1.589f,-2.159f),c=f.at(s*.144f,1.662f,-1.61f);
     rod(a,b,.022f,iron,9);rod(b,c,.017f,iron,9);
   }
   box(f,{0,1.661f,-1.612f},{.695f,.043f,.086f},black2);
   Basis coach=bogie.shift({0,0,-7.566f});
   rounded(coach.shift({0,.826f,0}),{1.416f,1.232f,4.673f},.192f,rubi,4);
   for(int s:{-1,1}){
    box(coach,{s*.712f,.513f,0},{.017f,.09f,4.216f},white);
    for(int k=0;k<8;k++)box(coach,{s*.712f,1.021f,-1.84f+.524f*k},{.032f,.426f,.471f},wind);
   }
 }
 Station(float frame):t(frame){
   pull=ease(9,124,t);stop=step(4,101,t);
   nose=7.682f-10.352f*sq(1-stop);
   float r=pos(t-96.f);
   rock=.084f*gauss((t-96.f)/4.78f)-.038f*sn(r*.446f)*expf(-.194f*r);
   wall();express();
   float q=ease(0,109,t),easein=ease(0,63,t);
   V aim=mix(V(-4.43f,2.425f,-.321f),V(-.177f,2.851f,1.109f),pull);
   aim.z+=1.31f*pulse(t,4,42,49,99);
   float distance=6.122f+22.08f*pull;
   angle=.775f*(1-q);
   V view=aim+V(distance*sn(angle),1.253f+3.391f*easein+.714f*pull,distance*cs(angle));
   cam.look(view,aim,47.28f-9.818f*pull);
   sun={unit(V(-.56f,.939f,.664f)),{-.963f,2,2.14f},19.87f,2048,.017f};aoSize=.109f;
 }
 V sky(V ray)const{return mix(rgb(0xf7f8f8),rgb(0xdde9ec),ease(-.07f,.36f,ray.y));}
 V surface(const Pixel&a,const Raster&r)const{
   V p=a.p,n=a.n,c=a.ink.color,v=-a.ray;
   int m=a.ink.mat;
   float edge=pow4(1-a.nv),l=pos(a.nd)*a.l,spec=pos(dot(n,unit(v+sun.dir)));
   if(m==faceplate)return c*(.887f+.13f*n.y+.24f*l)+V(.032f*edge);
   if(m==ink)return c*(.91f+.18f*l+.082f*n.y);
   if(m==mouth)return c*(.231f+.62f*ease(-6.f,-1.25f,p.z));
   if(m==clockface)return V(1.f);
   if(m==glasslight)return V(2.05f,1.971f,1.71f);
   if(m==flake||m==porcelain||m==platform){
     float pen=.042f,light=0;
     if(a.nd>0){
       V q=p+n*.086f;
       light=r.shadow(q+r.light.x*pen)+r.shadow(q-r.light.x*pen)+r.shadow(q+r.light.y*pen)+r.shadow(q-r.light.y*pen);
       l=pos(a.nd)*(.32f*r.shadow(q)+.17f*light);
     }
     V col=c*(V(.789f,.809f,.822f)+.043f*n.y+V(.281f,.259f,.236f)*l);
     if(m==flake)col+=V(.038f+.01f*noise(p.x*37,p.z*32));
     if(m==platform)col*=.79f;
     return col;
   }
   V reflected=reflect(a.ray,n);
   float band=gauss((reflected.y-.233f)*16.f)+.63f*gauss((reflected.y+.446f)*8.f);
   float clarity=ease(-4.7f,-.161f,p.z);
   if(m==glass){
     V col=mix(c,rgb(0x6f919f),ease(.162f,.9f,reflected.y));
     col+=V(.245f*band+.17f*edge);
     return col*(.361f+.639f*clarity);
   }
   V lit=c*(.684f+.173f*n.y+.362f*l)+V(.084f*edge+.491f*pow32(spec)*a.l);
   if(m==redcoat)lit+=V(.144f,.116f,.096f)*band;
   if(m==steel||m==rail)lit+=V(.336f*band);
   if(m==tar)lit=lit*.923f+V(.039f*pos(n.y)+.021f*edge);
   return lit*(.303f+.697f*clarity)*(1-a.ao*.311f);
 }
 Frame print(int w,int h){
   Frame f=develop(*this,cam,sun,w,h,2,*this);
   f.halo(.29f,.98f,.006f);grain(f,.004f,.032f);
   return f;
 }
};
}
