#include "wax.hpp"
constexpr V up{0,0,1};
struct Encaustic:Work{
 Paint& art;
 float pos;
 Encaustic(Studio& s,Paint& p,float f):Work{s,f},art(p){
  pos=-3.951f+.0845f*f;
 }
 void sole(){
  if(pos>2.94f)return;
  V handle{pos,-.016f,.098f};
  auto at=[&](float x,float y,float z){return handle+zrot({x,y,z},.173f);};
  auto footprint=[&](float u,float v,float h){
   float a=2*pi*u,x=cosf(a),y=sinf(a);
   float e=.44f;
   return at(copysignf(.267f*powf(fabsf(x),e),x)*v,copysignf(.764f*powf(fabsf(y),e),y)*v,h);
  };
  for(int i=0;i<3;i++){
   float a=i==0?-.051f:(i==1?-.034f:.032f),b=i==0?-.034f:(i==1?.032f:.063f);
   float x=i==0?1.011f:(i==1?.99f:.985f),y=i==0?1.f:(i==1?.99f:.923f);
   grid(121,3,[&](float u,float v){
    V p=footprint(u,lerp1(x,y,v),lerp1(a,b,v));
    V t=footprint(u+.001f,x,a)-footprint(u-.001f,x,a);
    V n=unit(cross(t,footprint(u,y,b)-footprint(u,x,a)));
    return Point{p,paint(p,n,i?brass:steel)};
   });
  }
  grid(131,47,[&](float u,float v){
   V p=footprint(u,.923f*v,.063f);
   float mark=noise(59*p.y,271*(p.x-pos));
   V c=lerp3({99,54,32},{227,160,82},.423f+.31f*mark+.174f*cosf(p.y*9.f));
   return Point{p,c};
  });
  for(float y:{-.599f,-.274f,.284f,.604f}){
   V p=at(-.037f,y,.064f);
   oval(p,{.055f,.055f,.023f},ebony,0,14);
   oval(p+up*.019f,{.047f,.047f,.031f},steel,0,16);
   rod(p+V{-.032f,-.016f,.045f},p+V{.032f,.016f,.045f},.006f,ebony);
  }
  V base=at(-.05f,0,.099f);
  oval(base,{.157f,.221f,.095f},brass,.171f,21);
  V elbow=at(.13f,.08f,.507f),d=unit({.709f,.581f,.449f});
  curve(base,base+up*.293f,elbow-d*.146f,elbow,.069f,.076f,steel,31,.945f,19);
  rod(elbow,elbow+d*.241f,.11f,brass);
  sweep([&](float t){return elbow+d*(.214f+t*2.45f);},
        [&](float t){float w=.109f+.079f*ease(0,.13f,t)+.046f*sinf(t*9);return V{w,w};},
        [&](float t,float u){
         float g=noise(t*14,89*u)+.56f*noise(t*5,18*u);
         return lerp3({69,26,13},{176,69,37},g*.657f);
        },89,50);
 }
 void painting(){
  constexpr int W=Paint::W,H=Paint::H;
  vector<float> z(W*H),phase(W*H);
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   int k=j*W+i;
   float x=art.x(i),y=art.y(j);
   float dx=pos-x-.176f*y,lag=dx/.0845f;
   float heat=ease(-3.f,3.f,lag)*ease(96,50,lag);
   float width=ease(.874f,.57f,fabsf(y+.019f));
   heat*=width;
   float front=bell(dx,-.221f,.065f)*width;
   float melted=ease(-.23f,.347f,dx)*width;
   float deposit=bell(fabsf(y+.021f),.737f,.044f)*melted;
   float skin=art.wax[k]+art.bead[k];
   phase[k]=heat;
   float base=art.under[k].z*.61f+(art.body[k].z-art.under[k].z)*.433f;
   z[k]=base*(1.f-.35f*melted)+skin*(1.f-.64f*melted)+.025f*front+.016f*deposit;
   float shoe=ease(.326f,.244f,fabsf(dx))*ease(.778f,.72f,fabsf(y+.021f));
   z[k]=lerp1(z[k],.041f,shoe);
  }
  V key=unit({-.57f,.67f,.57f}),Hf=unit(key+s.Z);
  grid(W-1,H-1,[&](float u,float v){
   int i=int(u*(W-1)+.5f),j=int(v*(H-1)+.5f),k=i+j*W;
   float x=art.x(i),y=art.y(j),h=phase[k];
   float a=(z[max(0,k-1)]-z[min(W*H-1,k+1)])*81.f;
   float b=(z[max(0,k-W)]-z[min(W*H-1,k+W)])*81.f;
   V n=unit({a,b,1});
   float cold=clamp(art.wax[k]*18.f+.144f);
   V frost=lerp3(art.soft[k],art.under[k].pigment,.694f);
   frost=lerp3(frost,{244,230,198},.141f+.231f*cold);
   V color=lerp3(frost,art.body[k].pigment,.102f+.896f*h);
   float glint=max(0.f,dot(n,Hf));
   float sheen=(.3f+.6f*h)*powf(glint,27.f)+.73f*powf(glint,92.f);
   float light=.76f+.338f*max(.03f,dot(n,key));
   V c=color*light+V{131,121,95}*sheen;
   return Point{{x,y,z[k]},c};
  });
 }
 void fuse(){painting();sole();}
};
void render(int w,int h,int f){
 static Paint painting;
 float pan=ease(-6,153,f);
 Studio s(w*2,h*2,-.22f+.401f*pan,.31f-.211f*pan,4.64f-.334f*pan);
 Encaustic panel{s,painting,float(f)};panel.fuse();
 vector<V> sum(w*h);s.expose(2,sum);
 vector<unsigned char> rgb(w*h*3);
 for(int k=0;k<w*h;k++){
  V c=sum[k];float paper=(hash(k)-.5f)*6.f;
  auto cv=[&](float a){return (unsigned char)std::clamp(a+paper+.5f,0.f,255.f);};
  rgb[3*k]=cv(c.x);rgb[3*k+1]=cv(c.y);rgb[3*k+2]=cv(c.z);
 }
 fwrite(rgb.data(),1,rgb.size(),stdout);
}
int main(int argc,char**argv){
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
 for(int f=first;f<first+n;f++)render(w,h,f);
 return fflush(stdout)!=0;
}
