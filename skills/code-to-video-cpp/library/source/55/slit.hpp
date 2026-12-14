#pragma once
namespace slit {
using namespace cast;
const V track=rgb(0xb84d3b),line=rgb(0xfff5c8),blue=rgb(0x008bba),yellow=rgb(0xffb719),dusk=rgb(0x242036);
constexpr float speed=.080f;
struct Athlete{
    float d,t,phase,strain,lean,lane;
    V root;
    Frame chest;
    Look m;
    Athlete(float t,float d):d(d),t(t){
        lane=d*1.202f;
        phase=frac((t-68)/39+(d>0?.23f:.74f));
        strain=window(43,66,81,96,t);
        lean=.231f+strain*(d>0?.236f:.527f)+.043f*sn(phase*tau*2);
        root={speed*(t-74)-.304f+(d>0?.011f:-.015f),.924f-.054f*cs((phase-.106f)*2*tau)-.052f*strain,lane};
        chest=pose(root,1.479f+.193f*sn(phase*tau),lean,.062f*cs(phase*tau));
        m.skin=d>0?rgb(0xbc6841):rgb(0x89402c);m.shirt=d>0?yellow:blue;
        m.trousers=d>0?dusk:rgb(0x113c71);m.boots=d>0?rgb(0xf5e87c):rgb(0xff684f);
        m.hair=rgb(0x2d171e);m.loose=.113f;m.female=d<0?1:0;m.sleeve=0;
        m.mouth=.3f+.49f*strain;m.raise=-.493f;m.blink=.11f+.13f*strain;
    }
    void kit(Stage&s)const{
       Local l(s,chest);
       shape(s,m.skin,FACE,{{.471f,.105f,.08f},{.564f,.069f,.067f},{.659f,.063f,.056f},{.701f,.061f,.061f}},16);
       // The front folds are part of the timing mesh.
       s.grid(42,22,CLOTH,[&](float u,float v){
           float a=tau*u,y=mix(-.049f,.545f,v);
           float w=.134f+.031f*g(v,.139f,.19f)+.065f*g(v,.79f,.20f)-.047f*S(.869f,1,v);
           float h=.105f+.042f*g(v,.728f,.201f)-.044f*S(.871f,1,v);
           float fold=.008f*cs(8*a+7*v)+.014f*sn(43*v+.63f*sn(3*a)+.17f*t)*sq(cs(a));
           // A trapped fold bows out at the sternum below the neck opening.
           if(d<0)fold+=.023f*g(v,.774f,.066f)*sq(pos(cs(a)))-.014f*S(.832f,.928f,v)*pos(cs(a));
           float side=S(.53f,.72f,v)*S(1,.81f,v);
           float seam=g(cs(a),0,.171f);
           V c=mix(m.shirt,line,seam*.95f);
           if(v>.58f&&v<.76f)c=mix(c,ink,.31f);
           return Point({sn(a)*(w+fold),y,cs(a)*(h+fold)+.025f*side},c,u,v);
       },true);
       s.ring({0,.524f,0},X*.092f,Z*.077f,.016f,line,CLOTH,25,6);
       shape(s,m.trousers,CLOTH,{{-.144f,.133f,.112f},{-.035f,.194f,.155f},{.062f,.18f,.151f},{.093f,.161f,.144f}},25);
       s.ring({0,.074f,0},X*.176f,Z*.153f,.012f,line,CLOTH,23);
    }
    void draw(Stage&s)const{
       kit(s);
       auto skull=chest.child(pose({0,.696f,.031f},-.133f,-.73f*lean+.051f,.037f));
       if(d<0){
          skull.p+=V(-.014f,.042f,0)*strain;
          skull=skull.child(pose({},0,-.181f*strain));
       }
       head(s,skull,m,0);
       {
          Local l(s,skull);
          if(d>0){
             s.egg({-.004f,.092f,-.023f},{.116f,.086f,.127f},m.hair,HAIR,21,8);
             for(int i=0;i<30;i++){
                float a=i*tau/30;
                s.bead({.104f*sn(a),.099f+.013f*sn(7*a),.117f*cs(a)-.022f},.022f,m.hair*(.74f+.38f*noise(i)),HAIR,7);
             }
          }else{
             s.egg({0,.086f,-.071f},{.101f,.096f,.106f},m.hair,HAIR,20,9);
             for(int i=-5;i<=5;i++){
                float a=.56f*i;
                s.tube(14,6,HAIR,m.hair*(.793f+.32f*noise(i)),[&](float v){
                   return V(.047f*cs(2*a-v*4),.116f+.016f*sn(a)+.12f*sn(v*pi)-.096f*v+.102f*sn(v*5-.34f*t)*v,-.122f-.42f*v);
                },[&](float u){return .016f*(1-.73f*pow4(u));});
             }
             s.bead({0,.134f,-.132f},.052f,yellow,CLOTH);
          }
          s.ring({0,.074f,-.009f},X*.108f,Z*.126f,.016f,d>0?yellow:line,CLOTH,23);
       }
       for(float e:{-1.f,1.f}){
          float q=frac(phase+(e<0?.5f:0)),p=sat((q-.21f)/.79f);
          float stride=q<.21f?.326f-q*speed*39:
                 cue(p,{{0,-.329f},{.2f,-.631f},{.393f,-.602f},{.652f,-.047f},{.831f,.452f},{1,.326f}});
          float rise=cue(p,{{0,0},{.29f,.621f},{.571f,.459f},{.839f,.207f},{1,0}});
          V ankle=root+V(stride,-root.y+.089f+rise,-.115f*e);
          V hip=root+V(.026f*cs(q*tau),0,-.098f*e);
          ankle=limit(hip,ankle,.899f);
          Look legs=m;legs.trousers=m.skin;
          V knee=leg(s,legs,hip,ankle,V(1,.29f,-.1f*e));
          {
             Local shorts(s,segment(hip,knee));
             shape(s,m.trousers,CLOTH,{{-.085f,.113f,.134f},{.038f,.124f,.132f},{.109f,.124f,.126f},{.181f,.114f,.118f},{.219f,.106f,.114f}},17,.036f);
             s.ring(Y*.204f,X*.105f,Z*.109f,.007f,line,CLOTH,19);
          }
          V shin=unit(knee-ankle);
          rod(s,ankle,ankle+shin*.112f,.045f,.049f,line,CLOTH);
          rod(s,ankle+shin*.077f,ankle+shin*.085f,.051f,.051f,m.shirt,CLOTH);
          float kick=cue(p,{{0,0},{.181f,1.19f},{.35f,1.49f},{.754f,-.22f},{1,0}});
          shoe(s,pose(ankle,1.57f,kick),m.boots,dusk);
          float reach=d>0&&e<0?strain:0;
          V sh=chest(e*(.183f+.019f*reach),.452f-.069f*reach,-.031f*reach);
          float swing=cs((q-.021f)*tau);
          float arc=.918f*cs((q-.016f)*tau);
          V upper=unit(V(-sn(arc),-cs(arc),-.28f*e)),lower=unit(V(cs(arc),-sn(arc),-.058f*e));
          V hand=unit(upper*.313f+lower*.286f);
          float back=d<0||e>0?strain:0;
          hand=unit(mix(mix(hand,V(-.96f,.16f*e,-.21f*e),back),V(.858f,-.408f,.207f),reach));
          V wrist=arm(s,m,sh,sh+hand*(.424f+.148f*reach+.133f*back),mix(upper,V(-.48f,-.93f,-.32f*e),max(reach,back)));
          V palmDir=unit(mix(lower,hand+Y*.39f*reach,max(reach,back)));
          palm(s,wrist,palmDir,V(0,-.76f,.21f*e),e,m,.65f*(1-reach),.58f);
          s.bead(mix(wrist,sh,.077f),.034f,m.shirt,CLOTH,9);
       }
    }
};
Lights light(){
    Lights l;l.key=unit(V(.54f,.936f,.368f));l.direct={1.07f,.911f,.754f};
    l.fill={.363f,.401f,.487f};l.rim={.74f,.52f,.28f};return l;
}
V illuminate(Surface a,Lights& l,float vis){
    V c=l.shade(a,vis);
    if(a.mat==FACE)c+=a.c*(.144f+.09f*pos(a.n.y));
    if(a.mat==CLOTH)c*=.963f+.062f*sn(a.u*193)*cs(a.v*138);
    return c;
}
View gate(int w,int h){return View(w,h,{0,8.14f,9.53f},{0,.872f,0},1.88f);}
struct Scan{
    // A permanent optical slit at X = 0. Store exposed columns once, even when
    // starting playback in the middle. No instantaneous image is resampled here.
    int w,h,rawW;float speedPx,zero;
    vector<V> image;
    float first[2]={101,101},lowY[2]={},highY[2]={};
    vector<unsigned char> subject;
    Scan(int w,int h):w(w),h(h),rawW(2*w),speedPx(.0198f*w),zero(float(w)),image(rawW*h){
       int ss=2,W=rawW*ss,H=h*ss;
       vector<V> colour(W*H);vector<float> z(W*H);
       Lights l=light();View cam=gate(w*ss,H);
       for(int y=0;y<H;y++){
          V ray=cam.f.dir({0,(H*.5f-y-.5f)/cam.lens,-1});
          V p=cam.f.p-ray*(cam.f.p.y/ray.y);
          float edge=abs(sn(p.z*pi/2.401f));
          V c=mix(V(104,138,151),V(209,222,211),.51f+.29f*sn(32*p.z)+.12f*sn(13*p.z));
          c=mix(c,V(42,55,76),S(.068f,.015f,edge));
          c*=.971f+.099f*randpm(y/2);
          for(int x=0;x<W;x++)colour[y*W+x]=c;
       }
       Stage a(1,1,1,0,'a'),b(1,1,1,0,'a');
       for(float d:{-1.f,1.f}){
          Stage*current=&a,*next=&b;
          auto poseAt=[&](Stage*p,float t){p->tri.clear();p->verts.clear();Athlete(t,d).draw(*p);};
          float start=55,step=.5f;
          poseAt(current,start);
          for(float time=start;time<94;time+=step){
             poseAt(next,time+step);
             if(current->verts.size()!=next->verts.size())std::exit(34);
             int left=int(ceilf((zero+(74-time-step)*speedPx)*ss-.5f));
             int right=int(ceilf((zero+(74-time)*speedPx)*ss-.5f));
             for(int n=0;n<int(current->tri.size());n++){
                auto tri=current->tri[n];
                int indices[]={tri.a,tri.b,tri.c};
                float low=1e6f,high=-1e6f;
                for(auto i:indices){
                   float x=current->verts[i].p.x,xx=next->verts[i].p.x;
                   low=min(low,min(x,xx));high=max(high,max(x,xx));
                }
                if(low>0||high<0)continue;
                for(int col=left;col<right;col++){
                   float moment=74-(float(col+.5f)/ss-zero)/speedPx;
                   float u=sat((moment-time)/step);
                   V p[3],nrm[3],cv[3];float uu[3],vv[3];
                   for(int j=0;j<3;j++){
                      Vertex v=current->verts[indices[j]],w=next->verts[indices[j]];
                      p[j]=mix(v.p,w.p,u);nrm[j]=mix(v.n,w.n,u);cv[j]=v.c;uu[j]=v.u;vv[j]=v.v;
                   }
                   int count=0;V A[2],N[2],C[2];float U[2],Vt[2];
                   for(int i=0;i<3;i++){
                      int j=(i+1)%3;
                      if((p[i].x<0)==(p[j].x<0))continue;
                      float v=p[i].x/(p[i].x-p[j].x);
                      A[count]=mix(p[i],p[j],v);N[count]=mix(nrm[i],nrm[j],v);C[count]=mix(cv[i],cv[j],v);
                      U[count]=mix(uu[i],uu[j],v);Vt[count]=mix(vv[i],vv[j],v);
                      count++;
                   }
                   if(count<2)continue;
                   V e=cam.screen(A[0]),f=cam.screen(A[1]);
                   if(n<42*22*2+96&&tri.mat==CLOTH){
                      int id=d>0;
                      if(moment<first[id]){first[id]=moment;lowY[id]=h;highY[id]=0;}
                      if(moment==first[id]){
                         lowY[id]=min(lowY[id],min(e.y,f.y)/ss);
                         highY[id]=max(highY[id],max(e.y,f.y)/ss);
                      }
                   }
                   if(abs(e.y-f.y)<1e-7f)continue;
                   int top=max(0,int(ceilf(min(e.y,f.y)-.5f))),bottom=min(H,int(ceilf(max(e.y,f.y)-.5f)));
                   for(int y=top;y<bottom;y++){
                      float v=(y+.5f-e.y)/(f.y-e.y),depth=mix(e.z,f.z,v);
                      int index=y*W+col;
                      if(depth<=z[index])continue;
                      z[index]=depth;
                      V point=mix(A[0],A[1],v),normal=unit(mix(N[0],N[1],v)),eye=unit(cam.f.p-point);
                      if(dot(eye,normal)<0)normal=-normal;
                      colour[index]=illuminate({point,normal,mix(C[0],C[1],v),eye,mix(U[0],U[1],v),mix(Vt[0],Vt[1],v),tri.mat},l,.96f);
                   }
                }
             }
             std::swap(current,next);
          }
       }
       subject.resize(rawW*h);
       for(int y=0;y<h;y++)for(int x=0;x<rawW;x++){
          int k=y*2*W+x*2;
          V c=(colour[k]+colour[k+1]+colour[k+W]+colour[k+W+1])*.25f;
          image[y*rawW+x]=c;
          subject[y*rawW+x]=max(max(z[k],z[k+1]),max(z[k+W],z[k+W+1]))>0;
       }
    }
};

// The inspection bench has two sliding enamel points. Their noses touch
// the recorded vest sections exactly. Only the earlier slide carries the cup.
namespace bench {
const V iron=rgb(0x132336),nickel=rgb(0xb2b4ab),bronze=rgb(0x91532b),
        gilt=rgb(0xf49723),straw=rgb(0xffcf4a);
void prize(Stage&s,float yawAngle,V paint){
    Local swivel(s,pose({237,14,20},yawAngle,-.021f,-.013f));
    // A spun cup, hollow lip, cast feet and a six-sided stem.
    shape(s,iron,PAINT,{{0,40,22},{3,42,23},{10,39,21},{14,32,19},{18,31,17}},20);
    shape(s,gilt,METAL,{{13,33,20},{17,34,20},{20,28,18},{22,17,16},{25,13,13},
       {29,10,10},{33,8,8},{41,7,7},{47,17,17}},26);
    s.ring(Y*29,X*12,Z*12,2.5f,bronze,METAL,27,6);
    shape(s,gilt,METAL,{{42,4,4},{45,15,15},{48,21,21},{54,27,27},
       {66,34,34},{78,39,39},{96,43,43},{102,44,44},
       {105,46,46},{106,43,43},{101,41,41},{74,35,35},{53,24,24},{46,1,1}},46,.007f,17);
    s.ring(Y*104,X*45,Z*45,2.93f,straw,METAL,42,8);
    s.ring(Y*95,X*43,Z*43,1.4f,bronze,METAL,42,6);
    s.ring(Y*51,X*24,Z*24,1.94f,straw,METAL,36,6);
    for(float d:{-1.f,1.f}){
       V a(40*d,94,0),b(89*d,109,0),c(65*d,58,0),end(25*d,55,0);
       s.tube(32,11,METAL,straw,[&](float v){return cubic(a,b,c,end,v);},4.6f);
       s.bead(a,6.2f,gilt,METAL,13);
       s.bead(end,5.4f,straw,METAL,13);
    }
    s.egg({0,74.2f,37.1f},{16,16,4.6f},bronze,METAL,25,13,pose({},-.13f,-.271f));
    s.egg({0,74.4f,38.8f},{13,13,4.6f},paint,PAINT,24,12,pose({},-.13f,-.271f));
    s.grid(10,2,METAL,straw,1,1,[&](float u,float v){
        float r=int(u*10+.5f)%2==0?10.6f:4.87f;
        V p=circle(pi*.5f+tau*u)*r*v;
        return V(p.x,74.4f+p.y,46.f+.31f*p.y-1.7f*v);
    });
}
void arm(Stage&s,float x,float y,int id,bool first,float t){
    Local l(s,pose({x,y,0}));
    V team=id?V(303,178,3):V(2,155,238);
    // Polished jaws taper to a point on the emulsion. The underside of
    // the beam casts a narrow shadow over the strip.
    {
       Local beam(s,segment({},X*521,Z));
       shape(s,iron,PAINT,{{0,.001f,.001f},{19,12,5,6},{28,12,7,8},
            {39,9.7f,8,9},{114,10,8,9},{217,16,11,13},{401,17,11,13},{522,16,12,14}},20);
       shape(s,team,SILK,{{2,.01f,.01f,2},{20,8.7f,4.1f,8},{27,8.8f,5,12},
         {42,6.3f,4.88f,15},{113,6.6f,5,15},{217,11.8f,6,23},{402,12,6,23},{522,12,6,23}},21);
       for(float q:{142.f,150.f,321.f,334.f}){
          float width=q<200?14:19,depth=q<200?15:19;
          shape(s,nickel,METAL,{{q,width,depth,depth},{q+4,width,depth,depth}},20);
       }
    }
    // Flat contact jaws and divisions at half the width of one film frame.
    s.box({3.55f,0,4},{7.1f,30.f,8},iron,PAINT);
    s.box({3.55f,0,8.6f},{3.8f,26.f,2},nickel,METAL);
    for(int j=0;j<5;j++){
       float h=j%2==0?8.1f:4.8f;
       s.box({41.f+j*17.68f,-5.6f+h*.5f,20.34f},{2.37f,h,1.68f},iron,PAINT);
    }
    for(float q:{173.f,297.f}){
       rod(s,{q,0,24},{q,0,31},5.5f,5.f,iron,METAL,13);
       rod(s,{q,0,31},{q,0,32},3.62f,3.62f,nickel,METAL,13);
       s.stick({q-2,-2,32},{q+2,2,32},.8f,iron,STEEL,6);
    }
    if(first)prize(s,.011f+.817f*(1-S(104,119,t))-.043f*g(t,122,3),team);
}
void read(Stage&s,float t,const float*needle,const float*height,int winner){
    if(t<91)return;
    float scale=1024.f/s.w,h=s.h*scale;
    Stage rig(s.w,s.h,2,t,'a');
    rig.cam=View(rig.W,rig.H,{512,h*.5f,3821},{512,h*.5f,0},3821.f/1024);
    rig.shadows(907,{299,862,1066},{811,328,9},1.176f);
    rig.grid(1,1,FLOOR,iron,1,1,[&](float u,float v){return V(1088*u-32,h*v+32*(2*v-1),-.3f);});
    for(int id=0;id<2;id++){
       float slide=id==winner?S(96,112,t):S(90,106,t);
       arm(rig,mix(1067.f,needle[id]*scale,slide),h-height[id]*scale,id,id==winner,t);
    }
    Lights l;l.key=unit(V(-.559f,.912f,1));l.direct={1.133f,1.031f,.871f};
    l.fill={.383f,.431f,.527f};l.rim={.336f,.361f,.42f};
    rig.develop([&](Surface a,int x,int y){
        float vis=rig.visibility(a.p+a.n*.55f,1.57f);
        if(a.mat==FLOOR)return s.color[y/2*s.w+x/2]*(.52f+.48f*vis);
        if(a.mat==SILK){
            float glint=pow16(pos(dot(a.n,unit(V(.139f,.648f,1)))));
            return a.c*((.911f+.218f*a.n.y)*(.673f+.327f*vis))+V(71,82,111)*glint;
        }
        if(a.mat==METAL&&a.c.x>a.c.z*1.5f){
            V r=reflect(-a.view,a.n);
            float panel=.433f+.269f*sn(r.x*4+.66f)+.259f*r.y+.084f*sn(r.x*9.f);
            float white=pow16(pos(dot(r,unit(V(-.698f,.349f,.817f)))))+pow16(pos(dot(r,unit(V(.602f,.189f,.923f)))));
            return a.c*(.362f+panel)+V(263,239,112)*(white+.241f*pos(a.n.y))+V(33,16,1);
        }
        return l.shade(a,vis);
    });
    s.color.swap(rig.color);
}
}

void shot(Stage&s){
    float f=s.t,time=f<76?f:76+18*(1-expf(-(f-76)/18));
    float settle=S(20,54,f),trackX=speed*(time-74)-.304f;
    float follow=f<75||!s.control?0:speed*(time-75);
    V focus( mix(trackX+.34f,0.f,settle)+follow,.904f-.032f*settle,0);
    V eye=focus+mix(V(3.15f,3.71f,8.41f),V(0,7.268f,9.53f),settle);
    s.cam=View(s.W,s.H,eye,focus,mix(1.39f,1.88f,settle));
    if(!s.control)s.cam.w2-=s.W*.0198f*pos(time-75);
    s.shadows(997,focus+V(4,7,2.3f),focus,1.32f);
    for(float d:{-1.f,1.f})Athlete(time,d).draw(s);
    s.grid(12,12,ROAD,track,1,1,[&](float u,float v){return V(38*u-21,-.006f,18*v-11);});
    for(int i=-3;i<=3;i++){
       s.box({-2,0,2.401f*i},{28,.004f,.054f},line,MATTE);
       for(int n=-6;n<=6;n++)s.box({float(n),0,2.401f*i-.064f},{.012f,.007f,.17f},line,MATTE);
    }
    s.box({0,0,0},{.062f,.004f,14},line,MATTE);
    for(int i=-9;i<=9;i++){
       s.box({2.7f*i,.57f,-6.92f},{2.684f,1.14f,.149f},i%2?blue:dusk,PAINT);
       s.box({2.7f*i,1.17f,-6.92f},{2.69f,.06f,.201f},line,MATTE);
       for(int n=0;n<4;n++){
          s.box({2.7f*i,1.141f+.308f*n,-7.36f-.41f*n},{2.699f,.299f,.467f},n%2?V(31,73,93):V(20,49,76),MATTE);
          s.stick({2.7f*i,1.17f,-6.89f},{2.7f*i,1.84f,-6.89f},.027f,line,METAL,6);
       }
       s.box({2.7f*i,1.834f,-6.89f},{2.706f,.045f,.056f},line,METAL);
       for(int n=0;n<6;n++)s.box({2.7f*i+.292f*n-.716f,.512f,-6.827f},{.103f,.511f,.024f},yellow,PAINT,pose({},0,0,-.49f));
    }
    Lights l=light();s.def=blue;
    s.develop([&](Surface a,int,int){
       float vis=s.visibility(a.p+a.n*.003f,.006f);
       if(a.mat==ROAD){
          V p=a.p;
          float shade=.951f+.14f*value(p.x*54,p.z*53)+.041f*sn(p.z*53);
          a.c*=shade*(.925f+.074f*cs(1.32f*p.z));
       }
       return illuminate(a,l,vis);
    });
    contact(s,.34f,.01f);
    if(!s.control&&f>=47){
       static Scan plate(s.w,s.h);
       float line=plate.zero;
       float live=s.w*(.5f+.515f*(1-S(47,59,f)))-pos(time-75)*plate.speedPx;
       float inspect=S(88,116,f);
       float xScale=1+.744f*inspect,yScale=1+.112f*inspect;
       float mid=plate.zero-(time-74)*plate.speedPx+(.5f*s.w-live);
       float needle[2],height[2];
       for(int i=0;i<2;i++){
          needle[i]=.5f*s.w+((74-plate.first[i])*plate.speedPx+line-mid)*xScale;
          height[i]=(.5f*(plate.lowY[i]+plate.highY[i])-s.h*.5f+3*inspect)*yScale+s.h*.5f;
       }
       for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
          float sx=mid+(x-s.w*.5f)/xScale,sy=(y-s.h*.5f)/yScale+s.h*.5f-3*inspect;
          if(x<live*(1-inspect)-1.6f)continue;
          V c=sample(plate.image,plate.rawW,s.h,sx,sy);
          // Register each edge at its actual height. The ruler belongs behind
          // the live silhouettes and never cuts the competitors' faces.
          float scale=s.w/1024.f;
          float inkOn=S(104,112,f);
          bool body=plate.subject[clamp(int(sy),0,s.h-1)*plate.rawW+clamp(int(sx),0,plate.rawW-1)];
          float distance=abs(x-needle[0])/scale;
          float span=inkOn*(1-body)*window(height[0]-4*scale,height[0],height[1],height[1]+4*scale,y);
          c=mix(c,V(286,274,244),.871f*span*S(3.31f,2.29f,distance));
          c=mix(c,V(194,23,34),span*S(2.23f,.943f,distance));
          float ticks=S(.06f,.034f,abs(frac((sx-line)/plate.speedPx+.5f)-.5f));
          float edge=S(.036f,.022f,abs(.5f-float(y)/s.h));
          c=mix(c,V(58,57,68),ticks*edge*.71f*(1-body)*(1-S(89,101,f)));
          s.color[y*s.w+x]=mix(s.color[y*s.w+x],c,S(live*(1-inspect)-1.55f,live*(1-inspect)+1.71f,x));
       }
       bench::read(s,f,needle,height,plate.first[0]<plate.first[1]?0:1);
    }
    print(s,.115f,.181f,4.76f,.057f);
}
}

