// One repoussé bird and a fruiting branch. X and Y follow the drum sheet.
#include "iron.hpp"
constexpr V up{0,0,1};
struct Metal:Atelier{
 float peck,wind,lift,recover;
 Metal(Studio& s,float frame):Atelier{s,frame}{
  wind=bell(f,28,14);
  peck=ease(33,57,f)-ease(60,84,f);
  recover=bell(f,84,9);
  lift=.26f+.076f*sinf(.049f*f-.71f)+.743f*bell(f,75,22);
 }
 void punch(V p,float r,float height=.009f){
  oval(p,{r,r,height},polish,0,10);
 }
 void ring(V p,float rad,float tube,V col,int count=42){
  sweep([&](float t){return p+V{rad*cosf(2*pi*t),rad*sinf(2*pi*t),0};},[&](float t){return V{tube,tube*.82f};},[&](float,float){return col;},count,9);
 }
 void boss(V p,float rad,float h,int n=9){
  oval(p,{rad,rad,h},iron,0,30);
  ring(p+up*h*.59f,rad*.816f,rad*.047f,polish,44);
  ring(p+up*h*.806f,rad*.59f,rad*.022f,polish,40);
  for(int i=0;i<n;i++){
   float a=2*pi*i/n;
   V q=p+zrot({rad*.435f,0,h*.892f},a);
   oval(q,{rad*.144f,rad*.069f,rad*.055f},wear,a,9);
   punch(p+zrot({rad*.692f,0,h*.722f},a),rad*.038f,rad*.044f);
  }
  punch(p+up*h,rad*.184f,rad*.112f);
  ring(p+up*h*.988f,rad*.225f,rad*.029f,polish,22);
 }
 // Two rows of angled openings. Their inner and outer lips share a folded spine.
 void blade(V a,V b,V c,V d,float width,int count,float tilt=0,float camber=.263f,bool scallop=true){
  auto axis=[&](float u){return bez(a,b,c,d,u);};
  auto shape=[&](float t,float v){
   float u=t+fabsf(v)*sinf(pi*t)*.087f;
   V p=axis(u),tangent=unit(axis(u+.0009f)-axis(u-.0009f));
   V side=unit(cross(up,tangent)),normal=cross(tangent,side);
   float roll=tilt+.126f*sinf(pi*u);
   V w=side*cosf(roll)+normal*sinf(roll);V n=normal*cosf(roll)-side*sinf(roll);
   float lobe=scallop?1-.112f*powf(.5f+.5f*cosf(t*2*pi*count),4):1;
   float r=width*powf(max(.001f,sinf(pi*u)),.73f)*lobe;
   float cap=r*camber*(1-v*v)+.007f*bell(v,0,.153f);
   return p+w*(v*r)+n*cap;
  };
  auto normal=[&](float t,float v){
   V e=shape(t+.0008f,v)-shape(t-.0008f,v);
   V j=shape(t,v+.0013f)-shape(t,v-.0013f);
   return unit(cross(e,j));
  };
  auto chisel=[&](V u,V v){
   V q=unit(cross(v-u,up))*.951f+up*.083f;
   s.quad(u,v,v-up*.011f,u-up*.011f,q);
  };
  for(int j=0;j<count;j++)for(float side:{-1.f,1.f}){
   auto point=[&](float l,float f,int row){
    float t=(j+l)/count;
    float hole=powf(max(.0f,sinf(pi*l)),.63f);
    float gap=(j==0||j+1==count?.176f:.278f)*hole;
    float v=side*(row==0?f*(.48f-gap):lerp1(.48f+gap,1.f,f));
    V p=shape(t,v),n=normal(t,v);
    float edge=f==1.f||f==0.f?.41f:0.f;
    return Point{p,n*(1.06f+edge)};
   };
   constexpr int N=9;
   for(int row=0;row<2;row++){
    grid(4,N,[&](float x,float y){return point(y,x,row);});
    for(int i=0;i<N;i++){
     float u=i/float(N),v=(i+1.f)/N;
     float k=row?0.f:1.f;
     chisel(point(u,k,row).p,point(v,k,row).p);
     if(row)chisel(point(u,1.f,row).p,point(v,1.f,row).p);
    }
   }
  }
  sweep([&](float t){return shape(t,0)+up*.002f;},
        [&](float t){float r=.0022f+width*.061f*sinf(pi*t);return V{r,r*.83f};},[](float,float){return wear;},27,7);
  for(int i=1;i<count;i++)punch(shape(i/float(count),0)+up*.01f,min(width*.069f,.012f),.005f);
 }
 void stem(V a,V b,V c,V d,float start,float end){
  curve(a,b,c,d,start,end,iron,39,.49f,12);
  curve(a+up*(start*.48f),b+up*(start*.47f),c+up*(end*.46f),d+up*(end*.46f),start*.16f,end*.18f,wear,36);
 }
 void scroll(V p,float a,float rad,float winding){
  auto at=[&](float u){
   float r=rad*(1.f-.872f*u);
   return p+zrot({r,0,.019f*sinf(pi*u)},a+winding*2*pi*1.28f*u);
  };
  sweep(at,[&](float u){float w=.021f-.011f*u;return V{w,w*.52f};},[](float,float){return iron;},55,8);
  punch(at(1),.025f,.019f);
 }
 V bough(float t){
  return bez({-1.89f,-.066f,.033f},{-1.301f,-.969f,.162f},{.852f,-.487f,.147f},{1.746f,-.023f,.046f},t);
 }
 void garden(V fruit){
  sweep([&](float t){return bough(t);},[](float t){float r=.022f+.042f*sinf(pi*t);return V{r,r*.58f};},[](float,float){return iron;},105,16);
  for(int i=1;i<42;i++){
   float u=i/42.f;
   punch(bough(u)+up*(.015f+.024f*sinf(pi*u)),.0105f,.006f);
  }
  V pivot=bough(.63f);
  stem(pivot,{.687f,-.338f,.14f},{.629f,-.153f,.251f},fruit,.039f,.031f);
  V left=bough(.17f),right=bough(.797f);
  stem(left,{-1.719f,-.465f,.114f},{-1.568f,-.097f,.065f},{-1.692f,.036f,.086f},.043f,.013f);
  boss({-1.694f,.039f,.095f},.074f,.037f,6);
  blade(left,{-1.528f,-.473f,.179f},{-1.932f,-.36f,.148f},{-2.01f,.168f,.113f},.173f,7,-.076f);
  blade(bough(.107f),{-1.822f,-.457f,.048f},{-2.052f,-.5f,.096f},{-2.154f,-.731f,.143f},.153f,6,.172f);
  blade(left,{-1.438f,-.515f,.158f},{-1.32f,-.819f,.131f},{-1.65f,-.991f,.162f},.174f,7,-.183f);
  blade(bough(.32f),{-.927f,-.615f,.162f},{-.983f,-.94f,.19f},{-.646f,-1.082f,.088f},.159f,7);
  blade(bough(.48f),{-.206f,-.735f,.106f},{.053f,-1.034f,.147f},{.386f,-1.028f,.133f},.181f,8,.085f);
  blade(bough(.645f),{.45f,-.544f,.13f},{.856f,-.575f,.187f},{1.014f,-.936f,.142f},.153f,7,.148f);
  blade(right,{1.157f,-.353f,.107f},{1.678f,-.765f,.098f},{1.735f,-.954f,.149f},.166f,7,-.25f);
  blade(bough(.952f),{1.765f,-.178f,.078f},{2.058f,-.316f,.084f},{2.124f,-.588f,.165f},.144f,6,.256f);
  stem(right,{1.385f,-.113f,.082f},{1.099f,.348f,.072f},{1.578f,.868f,.088f},.046f,.015f);
  boss({1.581f,.869f,.091f},.069f,.039f,7);
  blade(bough(1),{1.901f,.046f,.112f},{2.086f,.179f,.147f},{2.133f,.503f,.098f},.15f,7,.22f);
  blade({1.298f,.104f,.134f},{1.418f,.162f,.165f},{1.632f,.312f,.122f},{1.984f,.197f,.069f},.136f,7,-.117f);
  blade({1.316f,.392f,.096f},{1.401f,.559f,.155f},{1.895f,.492f,.142f},{1.981f,.891f,.1f},.159f,7,.143f);
  blade({1.442f,.638f,.101f},{1.465f,.76f,.078f},{1.348f,.932f,.165f},{1.154f,1.067f,.112f},.127f,5,-.174f);
  blade({1.287f,.19f,.147f},{1.021f,.305f,.14f},{1.172f,.691f,.184f},{.817f,.871f,.131f},.128f,6,-.098f);
  scroll({1.479f,-.085f,.126f},-2.31f,.14f,1);
  scroll({-.514f,-.78f,.085f},1.84f,.211f,-1);
  scroll({-1.247f,-.704f,.163f},1.98f,.182f,-1);
  scroll({.226f,-.213f,.114f},-1.49f,.212f,-1);
  scroll({.977f,-.661f,.122f},1.7f,.247f,-1);
  stem(bough(.759f),{1.138f,-.393f,.115f},{1.031f,-.406f,.111f},{.945f,-.419f,.121f},.022f,.021f);
  oval(fruit,{.224f,.235f,.148f},wear,.329f,42);
  ring(fruit+up*.082f,.193f,.009f,polish,42);
  for(int j=0;j<6;j++)for(int i=0;i<5;i++){
   float x=(i-2.f+.41f*(j&1))*.067f,y=(j-2.5f)*.064f;
   float d=sqrtf(x*x+y*y);
   if(d>.182f)continue;
   float z=.147f*sqrtf(1-sq(d/.228f));
   V p=fruit+V{x,y,z};
   oval(p,{.027f,.027f,.008f},wear,0,9);
   punch(p+up*.007f,.012f);
  }
  for(int i=0;i<3;i++){
   V d=zrot({.201f,0,0},.521f+.364f*i);
   lance(fruit+d*.86f,fruit+d*1.15f,fruit+d*1.31f,fruit+d*1.66f,.044f,wear,12);
  }
 }
 void bird(){
  float beat=.116f*wind-.416f*peck+.067f*recover+.019f*sinf(f*.092f);
  V body{-.375f+.049f*peck,.113f-.033f*peck+.018f*wind,.273f};
  auto bodyAt=[&](V p){return body+zrot(p,beat*.32f);};
  V hinge=bodyAt({.197f,.068f,0});
  auto headAt=[&](V p){return hinge+zrot(p,beat);};
  V head=headAt({.267f,.427f,.009f});
  V beak=headAt({.761f,.359f,-.007f});
  // The fruit yields as the metal bill touches the dome.
  V clear{.836f,.133f,.223f},normalise{1/.224f,1/.235f,1/.148f},bend{1,-.8f,0};
  V q=(beak-clear)*normalise,d=bend*normalise;
  float B=dot(q,d),A=dot(d,d),C=dot(q,q)-1.025f;
  float yield=(B+sqrtf(max(0.f,B*B-A*C)))/A;
  float rebound=f>60?.091f*cosf((f-60)*.151f)*expf(-(f-60)*.036f):0.f;
  V fruit=clear+bend*max(yield,rebound);
  garden(fruit);
  for(int i=0;i<4;i++){
   V base=bodyAt({-.256f,-.041f+.043f*i,-.028f});
   float a=.049f+.179f*i+.089f*peck-.056f*wind;
   float len=i==0?1.13f:(i==1?1.295f:(i==2?1.256f:1.102f));
   auto t=[&](float x,float y,float z){return base+zrot({-x*len,y,z},-a);};
   blade(base,t(.48f,-.111f,.03f),t(.673f,.071f-.015f*i,.026f),t(1,.022f,.011f),.122f-.004f*i,8,.098f*(i-2),.224f,false);
  }
  for(int i=0;i<2;i++){
   V foot=bough(.396f+.121f*i)+up*.035f;
   V rump=bodyAt({-.126f+.274f*i,-.132f,.006f});
   V knee=lerp3(rump,foot,.526f)+V{-.071f,.019f,.019f};
   stem(rump,lerp3(rump,knee,.91f),knee,foot,.031f,.018f);
   for(int j=-1;j<=1;j++){
    V tip=foot+V{j*.063f,-.037f,.039f};
    curve(foot,tip+V{.01f,.076f,.062f},tip+up*.025f,tip+V{.003f,-.04f,-.063f},.018f,.006f,wear,12);
   }
  }
  // Puffed breast, neck, eye surround and a fan of individually stamped feathers.
  oval(body,{.519f,.326f,.134f},iron,.218f+beat*.32f,38);
  curve(bodyAt({.024f,.021f,-.061f}),hinge+V{.016f,.005f,-.028f},head-V{.082f,.125f,.029f},head,.297f,.158f,iron,24,.56f,22);
  for(int i=0;i<=17;i++){
   float t=3.56f+2.582f*i/17;
   V p=bodyAt(zrot({.467f*cosf(t),.294f*sinf(t),.063f},.218f));
   punch(p,.013f,.0115f);
  }
  for(int j=0;j<3;j++)for(int i=0;i<5;i++){
   float a=.152f*i-.15f*j;
   V q=bodyAt({.212f+.056f*i-.021f*j,-.106f+.051f*j+.029f*i,.127f-.013f*i});
   oval(q,{.022f,.038f,.014f},wear,-.42f+a*.18f,9);
  }
  for(int i=-1;i<=1;i++){
   auto crest=[&](float k){return headAt({.238f-.205f*k+i*.112f*k,.566f+.233f*k-.057f*sq(i)*k,0});};
   curve(crest(0),crest(.41f)+V{.036f,0,.023f},crest(.68f),crest(1),.036f,.009f,iron,14);
   punch(crest(1),.034f,.021f);
  }
  V chin=headAt({.391f,.38f,.01f});
 
  curve(chin,headAt({.511f,.472f,.005f}),headAt({.632f,.462f,0}),beak,.083f,.004f,iron,19,.571f,13);
  curve(chin,headAt({.528f,.313f,.004f}),headAt({.565f,.332f,.006f}),beak-V{.034f,.015f,.006f},.053f,.003f,wear,15,.43f);
  oval(head,{.236f,.221f,.114f},iron,beat,33);
  V eye=headAt({.297f,.464f,.121f});
  ring(eye,.084f,.016f,polish);ring(eye+up*.006f,.061f,.009f,wear);
  oval(eye+up*.009f,{.044f,.044f,.031f},black,0,22);
  punch(eye+V{.012f,.011f,.038f},.012f,.011f);
  for(int k=0;k<13;k++){
   float a=.11f+k*.226f;
   punch(headAt({.286f+.131f*cosf(a),.454f+.119f*sinf(a),.105f}),.007f,.006f);
  }
  for(int i=0;i<4;i++){
   V a=headAt({.167f+.045f*i,.341f-.018f*i,.101f});
   V b=headAt({.056f+.056f*i,.235f-.016f*i,.116f});
   lance(a,lerp3(a,b,.29f),lerp3(a,b,.65f),b,.017f,wear,11);
  }
  V shoulder=bodyAt({.061f,.052f,.131f});
  for(int i=0;i<5;i++){
   float a=.045f+.139f*i+lift*(.37f+.096f*i);
   float extent=.674f+.087f*i;
   auto at=[&](float x,float y,float z){return shoulder+zrot({-x*extent,y+.016f*i,z+.033f*i},-a);};
   V a0=at(0,0,.011f),a1=at(.39f,-.111f,.04f),a2=at(.73f,.068f,.061f),a3=at(1,0,.033f);
   lance(a0,a1,a2,a3,.103f,wear,23,.38f);
   curve(a0+up*.031f,a1+up*.056f,a2+up*.055f,a3,.008f,.002f,polish,21);
   for(int j=0;j<6;j++){
    float u=.263f+.107f*j;
    V p=bez(a0,a1,a2,a3,u)+up*(.042f*sqrtf(sinf(pi*u)));
    V v=zrot({-.022f,.043f,.001f},-a);
    oval(p+v,{.033f,.013f,.013f},polish,-a-.58f,10);
    oval(p-v,{.03f,.012f,.01f},polish,-a+.6f,10);
   }
  }
  boss(shoulder+up*.154f,.178f,.068f,13);
 }
};
void render(int w,int h,int f){
 float travel=ease(-17,172,f);
 float yaw=-.313f+.574f*travel;
 Studio studio(w*2,h*2,yaw,.081f-.124f*travel,4.96f-.206f*travel);
 studio.key={-.356f+.086f*travel,.475f-.134f*travel,1};
 studio.time=f;Metal craft(studio,f);craft.bird();studio.expose(2);
}
int main(int argc,char**argv){
 if(argc!=6)return 2;
 int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
 for(int f=first;f<first+n;f++)render(w,h,f);
 return fflush(stdout)!=0;
}
