// Buried mycelium. The wood and the fungus are rasterised separately,
// preserving the optical distance through each fragment of the moving bark.
namespace C {
constexpr float R=1.344f;
enum Material{CORE=1,BARK,TEAR,STRAND,FUR,PAW,CLAW,EYE,EAR,MOSS};
V grain(float x,float a,float offset=0){
 float r=R+.017f*noise(x*1.46f,a*7)+.006f*noise(x*4,a*22)+offset;
 return {x,-1.431f+r*cosf(a),r*sinf(a)};
}
struct Split{
 float t,push,open,crush,peek;
 Split(float f):t(f),push(ease(.016f,.268f,t)),open(ease(.309f,.496f,t)),crush(ease(.23f,.366f,t)*ease(.796f,.492f,t)),peek(ease(.408f,.817f,t)){}
 float front(float x)const{return ease(.261f,.403f,t-.071f*abs(x-.42f)-.018f*noise(x*4,8));}
 float clear(float x)const{return front(x)*ease(2.31f,1.02f,abs(x));}
 V wood(float x,float f,float side,float depth=0)const{
   float h=clear(x),r=.198f+.034f*noise(1.4f*x,14*f+side)+.013f*noise(2*x,87*f);
   float edge=.289f+.036f*noise(x*4,.96f)+.012f*noise(17*x,1);
   float a=edge+side*(.006f+.422f*h+f*(1.57f-.401f*h));
   float twist=.039f*sin(17*f+x*2)+.015f*noise(4*x,27*f);
   float rip=expf(-f*5)*h;
   a+=twist*f+.034f*noise(x*8,f*4)*rip;
   r+=rip*(side>0?.027f:.146f)*(.68f+.48f*noise(x*3,f*4));
   r-=.082f*crush*gauss((x-.469f)*1.57f)*gauss(f*7);
   return grain(x,a,r-depth);
 }
 void shell(Scene&s){
    mesh(s,214,105,[&](float u,float f){return grain(8*u-4,-1.3f+f*3.33f);},[](float,float){return Ink(0x613722,CORE);},false);
    for(int k:{-1,1}){
      mesh(s,216,75,[&](float u,float f){return wood(8*u-4,f,k);},[](float,float){return Ink(0x895137,BARK);},false);
      mesh(s,236,9,[&](float u,float v){return wood(8*u-4,0,k,v*.303f);},[](float,float){return Ink(0xb07242,TEAR);},false);
      for(int i=0;i<890;i++){
        int j=i+1204*k;
        float x=signedf(j,11)*3.51f,q=.84f*sq(randf(j,12));
        V p=wood(x,q,k,-.001f);
        float l=.028f+.364f*sq(randf(j,41));
        V r=wood(x+l,q+.004f*signedf(j,39),k,.005f);
        V b=wood(x+.48f*l,q,k,-.009f-.033f*randf(j,44));
        V e=unit(wood(x,q+.02f,k)-p)*(.008f+.019f*randf(j,42));
        V c=mix(rgb(0x422012),rgb(0xa25831),randf(j,51));
        s.tri(p,b+e,r,Ink(c,BARK));s.tri(p,r,b-e,Ink(c*.76f,BARK));
      }
      for(int i=0;i<227;i++){
        float x=2.73f*signedf(i,k),a=.164f+.23f*randf(i,7);
        V p=wood(x,0,k,a*.48f),d=wood(x+.153f,0,k)-p;
        float u=clear(x);
        V q=p+X*(.216f*signedf(i,7))+Y*((.035f+.12f*randf(i,8))*u)+Z*(-k*(.03f+.191f*randf(i,6))*u);
        V edge=.011f*unit(cross(q-p,d));
        s.tri(p-edge,p+edge,q,Ink(0xfcc583,TEAR));
      }
    }
    // A short comb of sheared fibres springs up as the paw goes through.
    for(int i=0;i<116;i++){
      float x=.36f+1.91f*signedf(i,11),a=(t-.312f-.071f*abs(x-.42f)-.084f*randf(i,43))/.321f;
      if(a<0||a>1)continue;
      float side=signedf(i,41);
      V p=grain(x,.289f,.186f)+V(.42f*signedf(i,3)*a,a*(1.62f*randf(i,6)-1.92f*a),side*1.96f*a);
      Basis b=Basis{p}.yaw(13.8f*a+3*i).roll(6*a);
      float r=.011f+.027f*randf(i,9);
      s.block(p,b.x*(r*2),b.y*(r*.3f),b.z*(r*.61f),Ink(i%3?0x82472a:0xb97948,TEAR));
    }
 }
 void filament(Scene&s,V start,float length,float angle,int level,int seed){
   int n=8+int(length*14);float w=.0033f+.0025f*level;
   auto position=[&](float u){
    float x=start.x+u*cosf(angle)*length;
    float a=start.z+u*sinf(angle)*length*.689f;
    float b=noise(7*u,seed*.136f),c=noise(2*u,seed+.793f);
    a+=sinf(u*pi)*(.089f*c+.018f*b+.008f*sinf(u*37));
    return V(x,.012f+.011f*noise(x*6,a*18),a);
   };
   auto path=[&](float u){V q=position(u);return grain(q.x,q.z,q.y);};
   tube(s,n,6,path,[&](float u){return V(w*(1-.45f*u));},Ink(mix(rgb(0x17e47c),rgb(0xc0ffb3),randf(seed,56)),STRAND));
   for(int i=0;i<6;i++){
      float u=randf(i,seed+27);
      s.ball(path(u),w*(.72f+.73f*randf(seed,i)),Ink(0xdfffb2,STRAND),7,4);
   }
   if(level<=0)return;
   for(int j=0;j<4;j++){
     float u=.083f+.225f*j+.205f*randf(j,seed);
     float g=(j&1?-1:1)*(.32f+.574f*randf(seed,j+155));
     filament(s,position(u),length*(.183f+.362f*randf(seed,j+67)),angle+g,level-1,seed*5+j+1);
   }
 }
 void colony(Scene& s){
    for(int k:{-1,1})for(int i=0;i<3;i++)
      filament(s,{.112f,0,.248f+.113f*i},1.451f+.589f*randf(i,k),k>0?(.185f*i-.154f):pi+.168f*i-.139f,3,83+11*k+i);
    for(int i=0;i<126;i++){
      float x=2.046f*signedf(i,47),a=.321f+.15f*sinf(x*7)+.16f*signedf(i,59);
      V p=grain(x,a,.017f);float h=.009f+.045f*fourth(randf(i,31));
      V q=p+V(0,cosf(a),sinf(a))*h;
      s.tube(p,q,.0038,.0023,Ink(0xcfffc2,STRAND),5,false);
      s.ball(q,.003f+.007f*randf(i,82),Ink(0x58ffbf,STRAND),7,4);
    }
 }
 void glove(Scene&s){
    float fall=ease(.308f,.383f,t),rise=ease(.493f,.856f,t);
    float y=.846f-.576f*push-.242f*fall+.751f*rise;
    float x=.976f-.386f*push+.554f*rise;
    Basis b=frame({x,y,.241f+.116f*push-.273f*rise},unit(V(-.424f,-.216f+.137f*rise,1)));
    V h=b.at(-.089,.028,0),k=V(.967f,1.054f,-.723f);
    twig(s,k,k-Y*.082f-Z*.25f,V(.64,.87,-1.455),.315f,.43f,Ink(0x28252a,PAW),12,17);
    auto arm=[&](float u,float v){
       V q=arc(h,mix(h,k,.5f)+X*.181f,k,v);
       float r=.216f+.11f*v+.052f*sinf(pi*2*v);
       return frame(q,k-h,X).at(0,r*cosf(tau*u),r*sinf(tau*u));
    };
    mesh(s,40,29,arm,[](float,float){return Ink(0x23232b,PAW);});
    for(int i=0;i<14546;i++){
      float u=randf(i,5),v=randf(i,7);V p=arm(u,v),n=unit(p-mix(h,k,v)),edge=unit(cross(n,k-h))*.007f;
      V end=p+unit(n*.36f+unit(h-k))*(.056f+.036f*randf(i,3));
      s.stri(p-edge,p+edge,end,n,n,n,Ink(mix(rgb(0x130e15),rgb(0x61534b),fourth(randf(i,14))),FUR));
    }
    ell(s,b,O,{.314,.192f,.297},Ink(0x30262c,PAW),28);
    for(int i=0;i<15800;i++){
      float a=tau*randf(i,50),v=pi*randf(i,11);
      V n=V(cosf(a)*sinf(v),cosf(v),sinf(a)*sinf(v));
      V p=b.at(n*V(.314,.19,.297));
      V e=b.dir(unit(cross(n,X)))*.006f;
      V end=p+b.dir(unit(n*.67f+X))*(.042f+.067f*randf(i,15));
      n=b.dir(n);
      s.stri(p-e,p+e,end,n,n,n,Ink(mix(rgb(0x251d20),rgb(0x62584d),sq(randf(i,4))),FUR));
    }
    for(int j=-2;j<=2;j++){
       float v=.136f*j*(1+.154f*crush),l=.434f-.041f*sq(j*.87f);
       V p=b.at(.133f,-.041f,.094f*j),q=b.at(l,-.029f+.033f*sinf(t*13+j),v);
       float load=crush*ease(.257f,.336f,t);
       q.y=max(q.y,.106f-.282f*fall+.041f*load);
       V axis=unit(q-p);
       Basis toe=frame((p+q)*.5f,axis);
       ell(s,toe,O,{len(q-p)*.71f,.104f,.083f},Ink(0x382e31,PAW),19);
       V a=q+axis*.024f+Y*.032f;
       V tip=q+axis*(.194f-.014f*abs(j))-Y*(.094f+.064f*rise);
       twig(s,a,a+axis*.163f+Y*.017f,tip,.042f,.002f,Ink(0xdabf99,CLAW),13,11);
       for(int i=0;i<822;i++){
        float x=randf(i,j),a=tau*randf(i,j+8);
        V n=toe.y*cosf(a)+toe.z*sinf(a);
        V p=mix(toe.at(-.14,0,0),toe.at(.079,0,0),x)+n*(.09f+.012f*sinf(pi*x));
        V e=unit(cross(n,axis))*.006f;
        s.stri(p-e,p+e,p+axis*.078f+n*.023f,n,n,n,Ink(mix(rgb(0x1f1d21),rgb(0x544842),randf(i,j+7)),FUR));
       }
    }
 }
 void badger(Scene& s){
    float interest=ease(.401f,.822f,t),lift=ease(.81f,1.05f,t),flinch=gauss((t-.411f)*13);
    V p=V(-1.306f+.332f*interest,.767f-.143f*interest+.177f*lift+.166f*flinch,-1.034f+.731f*interest-.085f*flinch);
    Basis b=frame(p,V(.528f,-.336f-.088f*interest+.152f*lift,1));
    V neck=b.at(-.45f,0,0);
    tube(s,22,25,[&](float u){return arc(neck,neck-X*.088f-Z*.384f,V(-.71f,.863f,-1.57f),u);},[](float u){return V(.37f+.181f*u);},Ink(0x504744,FUR));
    auto shape=[&](float q){return spline({{-.73,.282,.303},{-.49,.48,.457},{-.19,.542,.492},{.103,.478,.423},{.341,.346,.342},{.627,.216,.231},{.809,.132,.154},{.876,.078,.089}},q);};
    auto skin=[&](float u,float v){
      V q=shape(v);return b.at(q.x,q.y*cosf(tau*u)-.082f*v,q.z*sinf(tau*u));
    };
    auto colour=[&](float u,float v){
      float a=cosf(tau*u),k=.56f-.108f*v;
      return mix(rgb(0xffebcb),rgb(0x170f16),ease(.324f,.282f,abs(a-k)));
    };
    s.oval(V(.24,.79,-1.57),X*1.81f,Y*.877f,Z*.826f,Ink(0x494147,FUR),41,25);
    for(int i=0;i<22103;i++){
      float a=tau*randf(i,91),v=pi*randf(i,18);
      V n(cosf(a)*sinf(v),cosf(v),sinf(a)*sinf(v));
      V p=V(.24,.79,-1.57)+n*V(1.81,.877,.826);
      V end=p+.116f*unit(n*.66f+X+.256f*Y);
      V e=unit(cross(n,X))*.016f;
      s.stri(p-e,p+e,end,n,n,n,Ink(mix(rgb(0x241f27),rgb(0x827575),randf(i,59)),FUR));
    }
    mesh(s,56,61,skin,[&](float u,float v){return Ink(colour(u,v),FUR);});
    for(int i=0;i<57127;i++){
      float u=randf(i,21),v=randf(i,34);V p=skin(u,v);
      V n=unit(b.dir({v-.414f,cosf(tau*u),sinf(tau*u)})),e=unit(cross(n,b.x))*.006f;
      V tip=p+unit(n*.51f-b.x)*(.041f+.079f*randf(i,35))*(1-.712f*v);
      s.stri(p-e,p+e,tip,n,n,n,Ink(colour(u+.014f*signedf(i,13),v)*(.61f+.491f*randf(i,3)),FUR));
    }
    ell(s,b,{.831f,-.062f,0},{.121f,.113f,.17f},Ink(0x15161b,EYE),27);
    for(int k:{-1,1}){
      Basis e=b.shift({.281f,.129f,k*.317f}).yaw(k*.61f).pitch(-k*.31f);
      float width=1-.964f*gauss((t-.42f)/.026f);
      ell(s,e,O,{.091f,.079f*width,.067f*width},Ink(0x0d1117,EYE),22);
      ell(s,e,{.036f,.031f,.061f*k*width},.016f*width,Ink(0x9adcdc,CLAW),11);
      ell(s,b,{.919f,-.028f,k*.079f},{.029f,.035f,.044f},Ink(0x080810,PAW),15);
      Basis ear=b.shift({-.341f,.315f,.317f*k}).yaw(.47f*k).roll(-.321f);
      ell(s,ear,O,{.071,.201,.162},Ink(0xdfd1bc,EAR),21);
      ell(s,ear,{.023,0,0},{.057,.17,.134},Ink(0x33222a,EAR),17);
      for(int j=0;j<15;j++){
        V q=b.at(.614f+.17f*randf(j,k),-.09f+.086f*signedf(j,31),k*.159f);
        V d=b.dir({.187f*randf(j,67),.108f*signedf(j,58),k*(.26f+.25f*randf(j,26))});
        twig(s,q,q+d*.68f+Y*.038f,q+d-Y*.049f,.005f,.001f,Ink(0xcabfa2,EAR),8,4);
      }
    }
 }
 void litter(Scene&s){
   for(int j=0;j<42;j++){
     V p=V(5*signedf(j,84),-2,-2.7f-3*randf(j,67));
     twig(s,p,p+Y*2.98f,p+Y*6+X*signedf(j,71),.25,.125,Ink(0x1d2528,MOSS),7,6);
   }
   for(int i=0;i<850;i++){
     float x=2.18f*signedf(i,37)+1.738f*(i%2?1:-1);
     if(abs(x)<1.41f)continue;
     V p=wood(x,.22f+.5f*randf(i,64),1);
     V q=p+V(.16f*signedf(i,9),.182f*randf(i,36),.111f);
     V h=unit(cross(q-p,Y))*.021f;
     s.tri(p,mix(p,q,.55f)+h,q,Ink(0x49713c,MOSS));s.tri(p,q,mix(p,q,.55f)-h,Ink(0x29593b,MOSS));
   }
 }
 V sky(V d)const{return mix(rgb(0x182638),rgb(0x4c7292),sat(.63f+d.y));}
 V shade(Pixel a,const Raster&r)const{
    V p=a.p,n=a.n,c=a.ink.color;
    float up=sat(.5f+n.y*.6f),s=sat(a.nd+.16f)*a.l,rim=sq(1-a.nv);
    float spec=shine(dot(n,unit(r.light.z-a.ray)));
    int m=a.ink.mat;
    V l=V(.128,.153,.211)+V(.194,.243,.36)*up+V(.63,.506,.274)*s;
    if(m==BARK||m==CORE||m==TEAR){
      float y=p.z+.531f*p.y;
      float b=fractal(p.x*1.171f,y*21,4);
      float g=fractal(p.x*5.839f,p.z*89+p.y*41+b*3,3);
      float crack=fract(y*9.67f+.184f*b+.19f*noise(p.x*2,y*7));
      c*=.961f+.242f*b+.27f*g;
      c*=.24f+.76f*ease(.0f,.13f,crack);
      c*=1+.275f*gauss((crack-.183f)*19);
      if(m==CORE)c*=.65f;
      if(m==TEAR)c*=1.34f;
    }
    V out=c*l*(1-.47f*a.ao);
    if(m==EYE)out+=V(.74f,.86f,.99f)*(.83f*spec+.28f*ease(.34f,.72f,reflect(a.ray,n).y));
    if(m==FUR||m==PAW||m==EAR)out+=V(.32,.524,.72)*(.31f*rim*up+.05f*spec);
    if(m==CLAW)out+=V(.31,.25,.157)*(.11f+spec);
    if(m==MOSS)return out*(p.z<-1?.42f:1);
    // Closest luminous segment of the twisting trunk lights the torn edges and face.
    V source=grain(p.x,.342f+.061f*sinf(4*p.x),.036f),v=source-p;
    float glow=(control?1:clear(p.x))+.053f;
    float power=glow*(.26f+.737f*sat(dot(unit(v),n)))/(.61f+5.41f*len2(v));
    out+=V(.119,.601,.351)*power*(.81f+.69f*lum(c));
    if(m==EYE)out+=V(.021f,.236f,.141f)*clear(p.x)*sat(-n.y+.1f);
    return out;
 }
 Frame print(int w,int h){
   Scene woodScene,glowScene;woodScene.tris.reserve(256000);glowScene.tris.reserve(159000);
   shell(woodScene);glove(woodScene);badger(woodScene);litter(woodScene);colony(glowScene);
   V target(-.037f-.106f*peek,.324f-.041f*open,.186f);
   Camera cam;cam.look(target+V(-.338f+.536f*t,2.527f+.68f*open,4.71f-.55f*t),target,50.1f-3.4f*t,-.026f+.069f*t);
   Sun lamp={unit(V(-.71,.73,-.51)),target,6.13f,1248,.005f};
   Raster bark(w*2,h*2),fungus(w*2,h*2);
   bark.draw(woodScene,cam,lamp);fungus.draw(glowScene,cam,Sun{{},O,10,0,0});
   Negative film(w,h,2);
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
     V sum;float depth=1e6f;
     for(int z=0;z<4;z++){
       int i=x*2+z%2,j=y*2+z/2,k=i+j*bark.w;V d=raydir(bark,i,j),ray=unit(d);
       if(bark.ids[k]<0){sum+=sky(ray);continue;}
       float l=1/bark.z[k];depth=min(depth,l);
       V p=cam.b.p+d*l,n=unit(bark.normal[k]);if(dot(n,d)>0)n=-n;
       Ink ink=woodScene.tris[bark.ids[k]].ink;
       V c=shade({p,n,ray,ink,l,-dot(n,ray),dot(n,lamp.dir),bark.shadow(p+n*.005f),bark.contact(k,l,.094f),k,i,j},bark);
       if(fungus.ids[k]>=0){
         float dist=(1/fungus.z[k]-l)*len(d);
         if(dist<0||ink.mat==BARK||ink.mat==CORE||ink.mat==TEAR){
           auto f=glowScene.tris[fungus.ids[k]].ink;
           V q=cam.b.p+d/fungus.z[k];
           float transmission=control?1:expf(-max(0.f,dist)*(10.27f+3.1f*noise(q.x*7,q.z*19)));
           float energy=.857f+.331f*noise(q.x*11,q.z*13);
           c+=f.color*transmission*energy;
         }
       }
       sum+=c;
     }
     film.f.at(x,y)=sum*.25f;film.depth[x+y*w]=depth;
   }
   film.focus(cam.focus+.057f,23,.042f);
   film.f.halo(.234f,.524f,.005f);
   return film.print(.317f,.126f,.005f,.448f,.021f);
 }
};
Frame shoot(int w,int h,float t,int){Split split(t);return split.print(w,h);}
}
