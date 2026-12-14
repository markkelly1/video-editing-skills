#pragma once
namespace stereo {
enum {FOUND=37,MECHANISM,ENAMEL,COPPER,INLAY,COLLAR,STUD,RUST,BOLT,SHARD,VOID,CLAW,GRIP,CASE};
constexpr int W=484,H=326;
constexpr float D=7.03f,F=W*D/6.38f,level=.43f,shortArm=.51f,longArm=1.47f;
constexpr V handle{0,level,0};
const V jade=rgb(0x19babc),sea=rgb(0x076475),enamel=rgb(0xc2ffff),gold=rgb(0xe8ad45),trim=rgb(0xa36c39),ruby=rgb(0xad321b),cream=rgb(0xfff1be);
struct Lot{
 Stage&A;
 void cog(V center,float r,float thick,M R,V col,int teeth=13){
   auto polar=[&](float u,float radius){
      float a=tau*u;
      return R*V{cosf(a)*radius,sinf(a)*radius,0};
   };
   int sides=teeth*8;
   A.grid(RUST,sides,4,[&](float u,float v){
      float ring=frac(u*teeth+.1f);
      float rho=r*(.849f+.151f*pulse(.11f,.253f,.649f,.808f,ring));
      float radius=v>.05f&&v<.941f?rho:.621f*r;
      V q=polar(u,radius)+R.z*(v>.381f?thick:.0f);
      return Vertex{center+q,col,q};
   },true,false,.514f);
   A.ring(RUST,center+R.z*thick,R,r*.668f,r*.043f,col,teeth*3,6);
   A.disc(BOLT,center-R.z*.032f,R.z,r*.212f,thick+.075f,col,18);
   for(int i=0;i<6;i++){
      M Q=R*rz(i*pi/3);
      A.block(RUST,center+Q*V{r*.392f,0,thick*.527f},{r*.568f,r*.112f,thick*.736f},col,.017f,Q);
   }
   A.disc(BOLT,center+R.z*(thick+.041f),R.z,r*.121f,.028f,sea,6);
 }
 void heap(){
    // The shelf contains broken clockwork, coils, conduit and punched steel.
    const V metals[]={rgb(0x684054),rgb(0xb25b41),rgb(0x885d45),rgb(0x6c7487),rgb(0x443f62),rgb(0x985f57)};
    A.grid(RUST,88,43,[&](float u,float v){
       float x=8.7f*u-4.35f,z=5.22f*v-2.41f;
       float y=-1.181f+.091f*noise2(x*2,z*3)+.29f*sat(abs(x)-.572f);
       return Vertex{{x,y,z},metals[0],{u,v,0}};
    });
    for(int i=0;i<104;i++){
       float x=bipolar(87*i+63)*3.89f,z=1.954f-4.154f*rnd(i*315+83);
       float rad=.127f+.427f*sq(rnd(i*783+987));
       if(abs(x)<.84f&&z>-.824f)continue;
       if(abs(x)<2.59f&&z>.057f&&rad>.214f)continue;
       float open=s(1.19f,2.497f,abs(x));
       float y=-1.065f+.211f*bipolar(i*62)+open*(.164f+.443f*rnd(i*319));
       if(z>0&&abs(x)<1.5f)y-=.182f;
       V p{x,y,z};
       float a=bipolar(i*341+25);
       M R=ry(.353f*a)*rx(-.719f+a*.783f)*rz(3.72f*bipolar(i*723));
       V tone=metals[i%6];float w=.223f*rad+.058f;
       if(i%7==0)cog(p,rad,w,R,tone,10+i%8);
       else if(i%7==1){
         A.disc(RUST,p,R.z,rad*.632f,w,tone,6);
         A.disc(BOLT,p+R.z*w,R.z,rad*.273f,rad*.926f,metals[(i+3)%6],20);
         A.tube(RUST,86,5,[&](float t){
            return p+R*V{.292f*rad*cosf(t*tau*6),.292f*rad*sinf(t*tau*6),w+.896f*rad*t};
         },tone,.026f);
       }else if(i%7==2){
         A.tube(RUST,126,6,[&](float t){
           return p+R*V{.458f*rad*cosf(t*tau*7),.458f*rad*sinf(t*tau*7),rad*(1.81f*t-.89f)};
         },tone,.039f);
       }else if(i%7==3){
         for(int j=0;j<2;j++)A.ring(RUST,p+R.z*w*j,R,rad,.109f*rad+.021f,tone,24,7);
       }else if(i%7==4){
         A.disc(RUST,p,R.z,rad*.487f,rad*1.59f,tone,18);
         for(int j:{0,1})A.ring(BOLT,p+R.z*(j*rad*1.52f),R,rad*.526f,.051f,tone,20,7);
       }else{
         A.block(RUST,p,{1.329f*rad,rad,w},tone,.038f,R);
         for(int k:{-1,1})for(int j:{-1,1})
           A.disc(BOLT,p+R*V{k*.472f*rad,j*.284f*rad,w*.5f},R.z,rad*.073f,.018f,metals[(i+1)%6],8);
       }
    }
    cog({-1.959f,-.426f,-.119f},.723f,.16f,ry(-.378f)*rx(-.175f),rgb(0xbe7249),14);
    cog({1.428f,-.315f,.089f},.746f,.142f,ry(-.32f)*rx(-.152f),rgb(0xb16539),13);
    cog({.941f,-.838f,.694f},.414f,.124f,ry(-.176f)*rx(-.72f),rgb(0xd49447));
    A.disc(RUST,{0,-1.366f,0},Y,.819f,.321f,rgb(0x675354),39);
    for(float y:{-1.257f,-1.21f,-1.132f,-1.066f})A.ring(BOLT,{0,y,0},orient(Y),.818f,.024f,rgb(0x96815f),42,6);
    M axis=rx(-.36f)*ry(-.56f);
    A.tube(BOLT,132,10,[&](float t){return V{-1.327f,-.884f,.976f}+axis*V{.704f*(t-.5f),.223f*cosf(t*tau*4),.223f*sinf(t*tau*4)};},rgb(0xb17850),.052f);
    cog({-1.534f,-.899f,.345f},.375f,.085f,ry(-.38f)*rx(-.212f),rgb(0x836f7d),10);
    // A bent arm sticks up in the near field. Its knurled brass ferrule hides the
    // centre of the kettle grip from the right lens at the close eye spacing.
    V sleeve{.249f,level,2.31f};
    A.tube(RUST,54,12,[&](float t){
       if(t<.372f)return bez(sleeve,sleeve+V{.184f,.301f,-.037f},sleeve+V{.476f,.498f,-.18f},sleeve+V{.838f,.431f,-.218f},t/.372f);
       return bez(sleeve+V{.838f,.431f,-.218f},sleeve+V{1.472f,.231f,-.218f},sleeve+V{1.374f,-.929f,-.189f},V{1.571f,-1.22f,2.11f},(t-.372f)/.628f);
    },metals[2],.052f,.101f);
    A.disc(BOLT,sleeve-X*.141f,X,.088f,.301f,rgb(0x67504a),26);
    A.disc(STUD,sleeve-X*.087f,X,.102f,.171f,gold,22);
    for(int k:{-1,1})A.ring(BOLT,sleeve+k*X*.109f,orient(X),.092f,.016f,trim,24,6);
 }
 void pot(){
    // Lathed bellied vessel, fitted lid and shoulder lugs.
    V foot{0,-1.016f,0};
    auto shape=[](float t){
       float x=(t-.415f)*1.653f;
       return .322f+.331f*sqrtf(max(0.f,1-x*x))-.189f*pow4(1-t)-.047f*pow4(t);
    };
    A.grid(ENAMEL,106,51,[&](float u,float v){
       float a=tau*u,h=.836f*v;
       float r=shape(v)*(1+.017f*sq(sin(pi*v))*cosf(a*15));
       return Vertex{foot+V{r*cosf(a),h,r*sinf(a)},jade,{u,v,0}};
    },true);
    A.disc(COPPER,foot-Y*.037f,Y,.416f,.101f,trim,56,.029f);
    for(float t:{.091f,.148f,.814f,.878f}){
       A.ring(COPPER,foot+Y*(t*.836f),orient(Y),shape(t),.012f,gold,68);
    }
    A.disc(COPPER,{0,-.221f,0},Y,.416f,.064f,gold,52);
    A.ell(ENAMEL,{0,-.163f,0},{.401f, .139f,.401f},sea,{},48);
    A.disc(COPPER,{0,-.06f,0},Y,.107f,.062f,gold,29);
    A.ell(COPPER,{0,.032f,0},{.108f,.068f,.108f},gold,{},23);
    auto spout=[](float t){return bez({-.466f,-.668f,0},{-1.169f,-.61f,0},{-.862f,-.029f,0},{-1.391f,-.013f,0},t);};
    A.loft(ENAMEL,64,36,[&](float t){
       return Vertex{spout(t),jade,gray(.106f+.145f*sq(1-t)+.055f*s(.744f,1,t))};
    });
    M lip=orient(norm(spout(1)-spout(.978f)));
    A.disc(INLAY,spout(1)-lip.z*.023f,lip.z,.152f,.026f,rgb(0x0c2534),32);
    A.ring(COPPER,spout(1),lip,.149f,.022f,gold,39,8);
    for(int side:{-1,1}){
      V origin{side*.532f,-.27f,0};
      A.disc(COPPER,origin,Z,.105f,.095f,gold,22);
      A.ell(COPPER,origin+Z*.086f,gray(.056f),trim,{},12);
      A.tube(COPPER,64,14,[&](float t){
         return bez(origin,V{side*.617f,.373f,0},V{side*.496f,level,0},V{side*.09f,level,0},t);
      },gold,.049f,.038f);
    }
    A.disc(COLLAR,handle-X*.166f,X,.084f,.332f,trim,27);
    A.disc(STUD,handle-X*.094f,X,.103f,.188f,gold,27);
    for(int k:{-1,1})A.ring(COLLAR,handle+k*X*.149f,orient(X),.079f,.017f,gold,24,6);
 }
 V paint(Hit h,float abrasion=1){
    auto [m,p,n,v,c,q,d,x,y]=h;
    if(m==ENAMEL){
       float angle=atan2f(p.x,p.z);
       if(p.x>-.706f&&p.y<-.171f){
          float a=frac(.5f+angle*6/tau)-.5f,b=(p.y+.647f)*1.76f;
          float radius=sqrtf(a*a+b*b),phi=atan2f(a,b);
          float ornament=s(.209f,.166f,radius+.083f*cosf(phi*6));
          c=mix(c,cream,ornament);
          c=mix(c,ruby,s(.089f,.067f,radius));
          c=mix(c,sea,s(.194f,.223f,abs(p.y+.625f)));
          c=mix(c,cream,bell((abs(p.y+.611f)-.237f-.028f*sin(angle*18))/.014f));
       }
    }
    float oxide=noise(p*8.9f)+.61f*noise(p*18.4f);
    float hammer=noise(p*25.3f)+.531f*noise(p*12);
    if(m==RUST||m==BOLT)c=mix(c,rgb(0x403554),.8f*abrasion*s(-.16f,.814f,oxide));
    float light=.537f+.391f*sat(dot(n,V{-.414f,.71f,.554f}));
    return c*(light+.16f*hammer*abrasion)+gray(14)*hammer*abrasion;
 }
};

struct Ray {
 V colour,normal,p;
 float lum=0;
 int mat=0; bool vessel=false;V pigment;
};
struct Scan {
 vector<Ray> samples;
 Scan(Stage&A,float eye,int line,M pose={}){
    A.cam={pose*V{eye,level,D},pose,F};
    A.raster<false>();
    Lot source{A};
    samples.resize(W*H);
    for(int y=0;y<H;y++)for(int x=0;x<W;x++){
      int i=x+y*W;auto s=A.samples[i];
      if(s.i<0)continue;
      auto h=A.evaluate(s.i,s.u,s.v,x,y,1/s.w);
      V c=source.paint(h);
      samples[i]={c,h.n,h.p,dot(c,V{.299f,.587f,.114f}),h.m,s.i>=line,source.paint(h,.174f)};
    }
 }
};
struct Fit{
 int shift=0;
 float loss=1e9f,below=1e9f,above=1e9f,last=1e9f;
 float vertex()const{
    float f=.5f*(below-above)/max(.0001f,above+below-2*loss);
    return shift+clamp(f,-.49f,.49f);
 }
};
struct Search{
 const Scan&L;
 float baseline;
 vector<Fit> winner;
 vector<float> disparity;
 Search(const Scan& a,const Scan& b,float baseline):L(a),baseline(baseline){
    int nearest=int(ceilf(F*baseline/(D-2.78f)));
    int farthest=int(floorf(F*baseline/(D+2.13f)));
    winner.resize(W*H);
    vector<float> horizontal(W*H);
    // Separable rolling sums accumulate the photometric cost over a 7 by 5 rectified patch.
    for(int d=farthest;d<=nearest;d++){
       for(int y=0;y<H;y++){
          int offset=y*W;
          float errors[W]={};
          for(int x=d;x<W;x++){
             auto &p=a.samples[x+offset],&q=b.samples[x+offset-d];
             float lum=abs(p.lum-q.lum);
             errors[x]=min(127.f,lum+.16f*(abs(p.colour.x-q.colour.x)+abs(p.colour.z-q.colour.z)));
          }
          float sum=0;
          for(int x=d;x<W;x++){sum+=errors[x];if(x>=d+7)sum-=errors[x-7];if(x>=d+6)horizontal[x-3+offset]=sum;}
       }
       for(int x=d+3;x<W-3;x++){
          float sum=0;
          for(int y=0;y<H;y++){
             sum+=horizontal[x+y*W];
             if(y>=5)sum-=horizontal[x+(y-5)*W];
             if(y<4)continue;
             auto& best=winner[x+(y-2)*W];
             if(best.shift==d-1)best.above=sum;
             if(sum<best.loss){best.loss=sum;best.shift=d;best.below=best.last;best.above=1e9f;}
             best.last=sum;
          }
       }
    }
    // Keep depth edges sharp while suppressing isolated mismatches in mottled metal.
    disparity.resize(W*H);
    for(int y=3;y<H-3;y++)for(int x=3;x<W-3;x++){
      int i=x+y*W;
      if(!a.samples[i].mat||!winner[i].shift)continue;
      float d=winner[i].vertex(),sum=0,mass=0;
      for(int j=-2;j<=2;j++)for(int k=-2;k<=2;k++){
        int n=i+j*W+k;float q=winner[n].vertex();
        if(a.samples[n].mat!=a.samples[i].mat||abs(d-q)>1.71f)continue;
        float wt=1.f/(1+.13f*(k*k+j*j)+.16f*sq(d-q));
        sum+=wt*q;mass+=wt;
      }
      disparity[i]=sum/max(.01f,mass);
    }
 }
 V raise(int x,int y,float shift)const{
    float z=F*baseline/max(.1f,shift);
    return {(x-(W-1)*.5f)*z/F,level+((H-1)*.5f-y)*z/F,D-z};
 }
 V aim()const{
    // The central knurled ferrule defines the bearing. Its range comes only from matching.
    vector<float> votes;
    for(int y=H/2-2;y<=H/2+1;y++)for(int x=W/2-3;x<=W/2+2;x++){
      int i=x+y*W;
      if(disparity[i]>1&&L.samples[i].mat==STUD)votes.push_back(disparity[i]);
    }
    sort(votes.begin(),votes.end());
    if(votes.empty())return {0,level,-1};
    V target=raise(W/2,H/2,votes[votes.size()/2]);
    target.z-=.081f;return target;
 }
};

struct Triangle {
 V a,b,c,n,tint,normal;
 int medium;bool pottery;
};
struct Shell{
 vector<Triangle> tris;
 V grasp;
 void triangulate(const Search& search,bool pot,M pose={},int stride=3){
    auto& s=search.L.samples;
    
    vector<V> p(W*H);
    for(int y=0;y<H;y++)for(int x=0;x<W;x++){
       int i=y*W+x;
       if(search.disparity[i]>0)p[i]=search.raise(x,y,search.disparity[i]);
    }
    // The bearing estimate stays raw. For the display, fill local holes by fitting
    // a robust neighbourhood depth on the same material before creating faces.
    vector<V> clean=p;
    vector<float> ranges;
    if(pot)for(int i=0;i<W*H;i++)if(s[i].vessel&&p[i].y!=0)ranges.push_back(p[i].z);
    sort(ranges.begin(),ranges.end());
    float mid=pot?ranges[ranges.size()/2]:0;
    for(int y=4;y<H-4;y++)for(int x=4;x<W-4;x++){
       int i=x+y*W;if(!s[i].mat||s[i].vessel!=pot)continue;
       float depths[81];int count=0;
       int r=pot?4:1;
       for(int j=-r;j<=r;j++)for(int k=-r;k<=r;k++){
          int a=i+W*j+k;
          if(!s[a].mat||s[a].vessel!=pot||search.disparity[a]<=0)continue;
          if(abs(p[a].z-mid)>1.011f&&pot)continue;
          if(pot&&s[i].mat!=s[a].mat&&abs(j)+abs(k)>3)continue;
          depths[count++]=p[a].z;
       }
       if(count<3){clean[i]={};continue;}
       nth_element(depths,depths+count/2,depths+count);
       float z=depths[count/2];
       if(search.disparity[i]>0&&abs(z-p[i].z)<.161f)z=mix(z,p[i].z,pot?.341f:.483f);
       clean[i]=pose*search.raise(x,y,F*search.baseline/(D-z));
    }
    p=std::move(clean);
    int start=int(tris.size());
    vector<int> owner(W*H,-1),seed;
    auto root=[&](int i){
       int q=i;while(owner[q]>=0)q=owner[q];
       while(i!=q){int next=owner[i];owner[i]=q;i=next;}
       return q;
    };
    auto join=[&](int i,int j){
       i=root(i);j=root(j);if(i==j)return;
       if(owner[i]>owner[j])swap(i,j);
       owner[i]+=owner[j];owner[j]=i;
    };
    auto emit=[&](int i,int j,int k,bool fine=false){
       if(!pot&&(search.winner[i].loss+search.winner[j].loss+search.winner[k].loss)>3420.f)return;
       if(s[i].vessel!=pot||s[j].vessel!=pot||s[k].vessel!=pot)return;
       if(s[i].mat==0||s[j].mat==0||s[k].mat==0)return;
       V a=p[i],b=p[j],c=p[k];
       if(len2(a)<.0001f||len2(b)<.0001f||len2(c)<.0001f)return;
       if(pot){
          V center=(a+b+c)/3;
          float detail=max({-center.x-1.01f,center.y+.084f,
              (abs(center.x)>.44f&&center.y>-.361f&&center.x>-.663f)?.16f:-1.f});
          if(fine?detail<-.074f:detail>.021f)return;
       }
       float dz=max({len(a-b),len(b-c),len(c-a)});
       if(dz>(pot?.169f:.135f))return;
       V n=norm(cross(b-a,c-a));
       V trueN=norm(s[i].normal+s[j].normal+s[k].normal);
       if(dot(n,trueN)<0)n=-n;
       V colour=(s[i].pigment+s[j].pigment+s[k].pigment)/3;
       int medium=s[i].mat;
       join(i,j);join(i,k);seed.push_back(i);
       tris.push_back({a,b,c,n,colour,trueN,medium,pot});
    };
    for(int y=3;y<H-3-stride;y+=stride)for(int x=3;x<W-3-stride;x+=stride){
       int i=x+y*W,j=i+stride,k=i+W*stride,l=k+stride;
       if(abs(p[j].z-p[k].z)>abs(p[i].z-p[l].z)){emit(i,j,l);emit(i,l,k);}
       else {emit(i,j,k);emit(k,j,l);}
    }
    if(pot)for(int y=5;y<H-5;y++)for(int x=5;x<W-5;x++){
       int i=x+y*W,j=i+1,k=i+W,l=k+1;
       if(abs(p[j].z-p[k].z)>abs(p[i].z-p[l].z)){emit(i,j,l,true);emit(i,l,k,true);}
       else {emit(i,j,k,true);emit(k,j,l,true);}
    }
    int top=start;
    for(int i=0;i<(int)seed.size();i++)if(-owner[root(seed[i])] >= (pot?5:18))tris[top++]=tris[start+i];
    tris.resize(top);
 }
 Shell(float base){
   Stage A('d',W,H,1);Lot scene{A};scene.heap();
   int line=A.faces.size();
   {
      if(base<1)for(M pose:{M{},ry(-.431f)*rx(-.203f),ry(-.154f)*rx(-.49f)}){
         Scan left(A,0,line,pose),right(A,base,line,pose);
         Search heap(left,right,base);triangulate(heap,false,pose,2);
      }
   }
   scene.pot();
   Scan left(A,0,line),right(A,base,line);
   Search all(left,right,base);grasp=all.aim();
   // Side sweep fills the surface hidden behind foreground junk during the frontal sighting.
   for(M pose:{ry(-.318f)*rx(-.135f),ry(-.526f)*rx(-.228f)}){
     Scan l(A,0,line,pose),r(A,base,line,pose);
     Search side(l,r,base);
     triangulate(side,true,pose,3);
   }
 }
};
struct Rig{
 Stage&A;const Shell &nearby,&wide;float f,change,grip,haul,open,lift;
 V bearing,clamp; M turn;
 Rig(Stage&a,const Shell& n,const Shell&w):A(a),nearby(n),wide(w),f(a.frame){
    change=s(58,82,f);
    grip=pulse(32,41,52,62,f)+s(99,109,f);
    open=1-grip;
    haul=s(109,141,f)*(abs(w.grasp.z)<.065f);
    lift=1.246f*haul;
    float turnAngle=-.073f*s(111,135,f)+.112f*s(109,117,f)*sin((f-109)*.331f)*expf(-.051f*max(0.f,f-113));
    turn=rz(turnAngle)*ry(-.222f*haul);
    bearing=mix(nearby.grasp,wide.grasp,change);
    float travel=1-pulse(7,31,46,65,f)-s(80,98,f);
    clamp=bearing+Y*((.689f-.257f*change)*travel+lift)+X*(.091f*haul);
 }
 V raised(V p)const{return handle+turn*(p-handle)+Y*lift+X*(.091f*haul);}
 void shell(){
   const Shell& q=f<70?nearby:wide;
   auto assemble=[&](const Shell &scene,bool kettle){
   for(auto &tri:scene.tris){
      if(tri.pottery!=kettle)continue;
      bool pot=tri.pottery;
      V n=norm(mix(tri.n,tri.normal,pot?.39f:.617f));
      V day=tri.tint;
      if(pot)n=turn*n;
      V p[3]={tri.a,tri.b,tri.c};
      V center=(p[0]+p[1]+p[2])/3;
      int base=A.verts.size();
      for(int i=0;i<3;i++){
         V a=p[i]+(p[i]-center)*(pot?.148f:.022f);
         V uv{i==0?1.f:0.f,i==1?1.f:0.f,i==2?1.f:0.f};
         A.verts.push_back({pot?raised(a):a,day,uv,n});
      }
      A.faces.push_back({base,base+1,base+2,pot?100+tri.medium:FOUND});
   }};
   assemble(nearby,false);assemble(q,true);
 }
 void exact(){
    Lot lot{A};lot.heap();int from=A.verts.size();lot.pot();
    for(int i=from;i<A.verts.size();i++){
       auto& v=A.verts[i];
       v.uv=v.p;v.p=raised(v.p);v.n=turn*v.n;
    }
 }
 void claw(){
   V chrome=rgb(0x9ea8ba),gold=rgb(0xf9a926),steel=rgb(0x374150),rubber=rgb(0x241f30);
   V frame=clamp+Y*.802f;
   // Double-acting hoist with a suspended pair of opposing hooked jaws.
   A.disc(STEEL,frame,Y,.101f,3.323f,chrome);
   A.disc(CASE,frame+Y*.266f,Y,.147f,.318f,gold,33,.038f);
   for(int j=0;j<7;j++)A.ring(METAL,frame+Y*(.204f+.041f*j),orient(Y),.152f,.016f,steel,22,7);
   A.block(CASE,frame,{.871f,.297f,.359f},gold,.079f);
   A.block(CLAW,frame-Z*.166f,{.745f,.243f,.209f},steel,.042f);
   A.block(CLAW,frame+Z*.169f,{.744f,.169f,.049f},rubber,.032f);
   for(int j=-2;j<=2;j++)A.block(CASE,frame+V{.12f*j,0,.194f},{.059f,.151f,.023f},gold,.011f,rz(-.414f));
   A.disc(METAL,frame-Y*.427f,Y,.072f,.301f,chrome);
   A.disc(GOLD,frame-Y*.353f-Z*.071f,Z,.081f,.164f,gold,23);
   A.disc(METAL,frame-Y*.353f+Z*.09f,Z,.048f,.033f,chrome,8);
   A.disc(CLAW,frame-Y*.301f,Y,.104f,.193f,steel);
   for(int i:{-1,1}){
     V start=frame+V{.347f*i,-.09f,.091f*i};
     V knuckle=clamp+V{(.359f+.239f*open)*i,.357f,.211f*i};
     V heel=clamp+V{(.193f+.424f*open)*i,-.012f,(.178f+.081f*open)*i};
     V tip=clamp+turn*V{(.071f+.419f*open)*i,-.127f,(.024f+.197f*open)*i};
     auto axis=[&](V p,float r){
        A.disc(CLAW,p-Z*r*.89f,Z,r,1.78f*r,steel,26,.013f);
        A.disc(GOLD,p+Z*r*.878f,Z,r*.719f,.033f,gold,27);
        A.disc(METAL,p+Z*(r*.84f+.029f),Z,r*.386f,.018f,chrome,6);
     };
     axis(start,.093f);axis(knuckle,.091f);
     V shaft=norm(knuckle-start);
     A.block(CASE,(start+knuckle)*.5f,{.115f,.126f,len(start-knuckle)},gold,.021f,orient(shaft));
     V center=frame-Y*.353f;
     A.bar(METAL,center,knuckle,.036f,chrome,13);
     A.bar(CLAW,center,mix(center,knuckle,.573f),.057f,steel,15);
     A.loft(CLAW,32,11,[&](float t){
        V c=bez(knuckle,mix(knuckle,heel,.418f)+X*(.079f*i),heel,t);
        return Vertex{c,steel,V{.061f+.017f*sin(pi*t),.071f}};
     },Z);
     A.tube(METAL,18,7,[&](float t){return bez(knuckle,mix(knuckle,heel,.418f)+X*(.079f*i),heel,t)+Z*.064f;},chrome,.019f);
     A.loft(GRIP,23,12,[&](float t){
        V q=bez(heel,heel-Y*.108f,tip,t);
        return Vertex{q,gold,gray(.069f-.035f*t)};
     });
     A.ell(CLAW,tip,{.043f,.04f,.059f},rubber,{},13);
     A.tube(CLAW,28,8,[&](float u){
       return bez(start,frame+V{.591f*i,.291f,0},frame+V{.13f*i,.43f,0},frame+V{.176f*i,1.761f,0},u);
     },rubber,.025f);
   }
 }
 void yard(){
    // Out-of-focus ribs of the loading bay.
    for(int i=-11;i<=11;i++){
      float x=i*.783f;
      A.block(BRIGHT,{x,.768f,-5.763f},{.252f,10.54f,.153f},V{34,34,54},.032f);
      for(int j=0;j<2;j++){
         float y=1.79f+.314f*sinf(x*.719f);
         if(i%4==1)A.ell(BRIGHT,{x+.3f+j*.155f,y,-4.951f},gray(.069f),V{186,72,47});
      }
    }
 }
 V light(Hit h){
    auto [m,p,n,v,c,q,z,x,y]=h;
    if(m==BRIGHT)return c;
    if(m==CLAW||m==GRIP||m==CASE){
       h.m=m==CLAW?METAL:MATTE;
       V coat=A.surface(h,.095f);
       if(m!=CLAW)coat+=A.studioWindow(reflect(-v,n))*.044f;
       return coat;
    }
    if(m==FOUND||m>=100){
       bool pot=m>=100;
       V reflection=reflect(-v,n);
       V localPoint=handle+turn.inv(p-handle-Y*lift-X*(.091f*haul));
       float gloss=.517f+.483f*A.shade(p,n);
       float edge=pow4(1-sat(dot(n,v)));
       float b=sat(dot(n,A.lamp));
       float facet=s(pot?.111f:.094f,pot?.043f:.038f,min({q.x,q.y,q.z}));
       if(pot){
          V t=localPoint;
          bool belly=t.y>-.943f&&t.y<-.286f&&t.x>-.66f;
          bool neck=abs(t.x)<.521f&&t.y>-.29f&&t.y<-.12f;
          if(m==100+ENAMEL||belly||neck){
             Hit local=h;local.m=ENAMEL;local.p=t;local.c=(t.y>-.19f&&abs(t.x)<.41f)?sea:jade;
             c=Lot{A}.paint(local,.085f);
             if(neck)c=mix(c,V{232,153,35},s(.034f,.024f,abs(t.y+.188f)));
             if(belly){
                for(float u:{.091f,.147f,.814f,.878f}){
                   float gold=s(.023f,.01f,abs(t.y+1.016f-u*.836f));
                   c=mix(c,V{248,176,43},gold);
                }
             }
          }
       }
       V paint=c*(.527f+.843f*b);
       if(!pot)paint=paint*V{.793f,.786f,.984f}+V{8,7,16};
       V room=A.studioWindow(reflection,.106f)*(pot?16.f:10.f);
       V wire=pot?V{128,185,177}:V{65,43,67};
       return (paint+room+V{37,71,103}*edge)*gloss + wire*facet*(.266f+.294f*edge);
    }
    Lot lot{A};
    if(m==ENAMEL)h.p=q;
    V dye=lot.paint(h,.18f);V r=reflect(-v,n);
    float gleam=m==RUST||m==BOLT?18:35;
    return (dye*1.27f+A.studioWindow(r)*gleam)*(.512f+.488f*A.shade(p,n))*A.ao(x,y,n,z);
 }
 V bay(int x,int y){
    float u=x/float(A.w),v=y/float(A.h);
    return V{17,13,26}+V{19,22,41}*bell((u-.683f)*2.431f)*bell((v-.107f)*3.4f)+V{37,18,22}*bell((u-.193f)*4);
 }
 void render(){
    float arc=s(12,38,f)-s(50,68,f)+.75f*s(71,109,f)-.13f*haul;
    V center{-.144f-.248f*arc,.104f+.096f*arc+.872f*haul,-.162f};
    V eye=center+V{-.302f-.667f*s(16,56,f)-3.373f*arc,1.3f+.632f*arc-.928f*haul,7.47f-1.106f*arc};
    A.view(eye,center,5.674f+.196f*arc-.946f*haul,center,45,.061f-.082f*change);
    A.sun({-.61f,.84f,.63f},center,7.97f);A.lampTint={1,.844f,.663f};A.bounceTint={.32f,.569f,1};
    A.bloom=.091f;A.keep=1.876f;A.vignette=.443f;
    yard();if(control)exact();else shell();claw();
    auto plate=[&](){
       A.expose([&](Hit h){return light(h);},[&](int x,int y){return bay(x,y);});
       A.develop();
    };
    plate();
    if(!control){
       float split=.338f*s(18,0,f)+.41f*pulse(56,69,72,86,f);
       if(split>.006f){
         vector<V> left=A.image;
         A.cam.eye+=X*(split*mix(shortArm,longArm,change));plate();
         for(int i=0;i<A.w*A.h;i++){
           V a=left[i],b=A.image[i];float red=dot(a,V{.432f,.569f,.206f});
           float cyan=dot(b,V{.336f,.462f,.288f});
           A.image[i]=mix(a,V{red,cyan*.912f,cyan*1.194f},min(1.f,sqrtf(split)*1.36f));
         }
       }
    }
    A.write();
 }
};
}
void shoot_d(Stage&A){
   static const stereo::Shell small(stereo::shortArm),longer(stereo::longArm);
   stereo::Rig(A,small,longer).render();
}
