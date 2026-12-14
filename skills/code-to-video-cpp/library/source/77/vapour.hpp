#pragma once
namespace D{
constexpr V centre={-.689f,.004f,.121f};
const Basis duct=Basis{{1.044f,0,-.568f}}.yaw(-.604f);
inline float height(float f){return .018f+1.523f*ease(53.f,98.f,f);}
inline float start(float f){return ease(77.f,96.f,f);}
inline Basis pot(float f){
 float approach=ease(-9.f,31.f,f),set=ease(10.f,46.f,f),stop=ease(34.f,44.f,f);
 V d=V(-.52f,.579f,.154f)*V(1-approach,1-set,1-approach);
 return Basis{centre+d}.yaw(.106f*(1-approach)).roll(.063f*(1-stop));
}
struct Steam {
 struct Drop {V p;float w,m;};
 vector<Drop> cloud;
 // Integrate each parcel from its own emission time. As suction grows it
 // catches the older curls first, leaving newly formed vapour above the soup.
 void advect(float frame){
  for(int i=0;i<11;i++){
   float phase=tau*randf(i+219),q=tau*randf(i+66),g=randf(i+37);
   float offsetX=(i%3-1)*.278f,offsetZ=(i/3-1.5f)*.173f;
   float buoyancy=.017f+.011f*randf(i+83);
   for(int j=0;j<273;j++){
    float age=j*.271f+g*.267f,emission=frame-age;
    Basis k=pot(emission);
    V p=k.at(offsetX+.097f*sinf(.094f*emission+phase),.614f,offsetZ+.084f*cosf(.112f*emission+q));
    V d0=(k.p-pot(emission-.5f).p)*2;
    float spread=.018f+.009f*g;
    bool alive=true;
    for(float t=0;t<age;t+=1.f){
     float f=emission+t,h=height(f);
     // Curl of a moving wave field plus buoyancy, with a finite inlet.
     float fan=start(f)*ease(.747f,.991f,p.y);
     V spiral={.0087f*sinf(10*p.y-.156f*f+q)+.0094f*cosf(7*p.z+.057f*f),
        .004f*sinf(11*p.z+.064f*f)+.0033f*sinf(13*p.x+.076f*f),
        .012f*cosf(8*p.x+.123f*f+phase)+.006f*sinf(9*p.y-.107f*f)};
     V target=duct.at(-.047f+.462f*sinf(phase)+.09f*sinf(q+.071f*f),
          h-.241f+.102f*cosf(q+.117f*f),.099f);
     V delta=target-p;
     float attraction=fan*(.065f+.123f/(1+sq(1.29f*len(delta))));
     V velocity=d0*expf(-.213f*t)+spiral*(1+.661f*fan)+Y*buoyancy*(1-.673f*fan)+unit(delta)*attraction;
     p+=velocity*min(1.f,age-t);
     if(duct.inv(p).z<.159f&&fan>.33f){alive=false;break;}
    }
    if(!alive)continue;
    float curve=phase+.067f*emission;
    float width=spread+.00228f*min(48.f,age)+.012f*sinf(curve+.171f*age);
    float density=(.069f+.047f*sinf(curve+.041f*emission))*(1-ease(34.f,74.f,age))*ease(.014f,.104f,duct.inv(p).z-.148f);
    density*=.414f*(1+.816f*start(frame))*ease(-.9f,6.f,age)*(.531f+.47f*g);
    float spin=.368f*age+.189f*emission+q+3*p.x;
    cloud.push_back({p,width*1.823f,density*.44f});
    for(int l=0;l<3;l++){
     float a=spin+l*tau/3;
     V spiral={cosf(a),sinf(a+curve)*.71f,sinf(a)};
     cloud.push_back({p+spiral*(width*(.65f+.28f*cosf(phase+.36f*emission))),width*(.531f+.126f*l),density*.947f});
    }
   }
  }
 }
 void illuminate(Frame& image,const Camera& cam,const Stage& s,float strength=1){
   int w=image.w,h=image.h;
   Raster depth(w,h);Sun sun;sun.resolution=0;depth.draw(s,cam,sun);
   vector<float> optical(w*h);
   float lens=cam.focal(w);
   for(auto b:cloud){
    V u=cam.screen(b.p,w,h);
    float size=lens*b.w/max(.18f,u.z);
    if(u.z<=.05f||u.x+size<0||u.x-size>w||u.y+size<0||u.y-size>h)continue;
    int x0=max(0,int(u.x-size)),x1=min(w-1,int(u.x+size));
    int y0=max(0,int(u.y-size)),y1=min(h-1,int(u.y+size));
    float guard=1/max(.05f,u.z-b.w*.233f),inv=1/max(.001f,size*size);
    for(int y=y0;y<=y1;y++){
     float f=1-sq(y+.5f-u.y)*inv;
     if(f<=0)continue;
     for(int x=x0,k=y*w+x;x<=x1;x++,k++){
       float v=f-sq(x+.5f-u.x)*inv;
       if(v>0&&depth.z[k]<guard)optical[k]+=sq(v)*b.m;
     }
    }
   }
   int span=max(2,w/107);
   for(int y=0,i=0;y<h;y++)for(int x=0;x<w;x++,i++){
    float amount=optical[i]*strength;
    if(amount<.0007f)continue;
    float high=optical[min(w-1,x+span)+max(0,y-span)*w],low=optical[max(0,x-span)+min(h-1,y+span)*w];
    float phase=sat(.741f+.34f*(low-high)-.084f*amount);
    V tint=mix(V(.564f,.676f,.784f),V(1.14f,1.074f,1.037f),phase);
    image.pix[i]=mix(image.pix[i],tint,1-expf(-amount));
   }
 }
};
}
