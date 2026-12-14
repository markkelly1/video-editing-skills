// Promotion. Orthographic intersections of a solid cut for two viewing directions.
#include "studio.hpp"
struct Range {float a,b;};
struct Span{
 vector<Range> ranges;
 void add(float a,float b){if(b-a>.00001f)ranges.push_back({a,b});}
 void merge(){
   if(ranges.size()<2)return;
   sort(ranges.begin(),ranges.end(),[](Range a, Range b){return a.a<b.a;});
   int n=0;
   for(Range r:ranges)if(n&&ranges[n-1].b>=r.a)ranges[n-1].b=max(ranges[n-1].b,r.b);else ranges[n++]=r;
   ranges.resize(n);
 }
 void disk(float y,float u,float v,float r){
    float w=r*r-sq(y-v);if(w>0)add(u-sqrtf(w),u+sqrtf(w));
 }
 void profile(float y,initializer_list<Range> profile){
   auto a=*profile.begin();
   for(auto b:profile){
     if(max(a.b,b.b)>=y){
       if(min(a.b,b.b)>=y)add(a.a,b.a);
       else{
         float k=mix(a.a,b.a,sat((y-a.b)/(b.b-a.b)));
         if(a.b<y)add(k,b.a);else add(a.a,k);
       }
     }a=b;
   }
 }
 void taper(float y,float u,float v,float w,float x,float h0,float h1){
    // Clip one tapered prism against the two sloping walls at this y.
    float lo=0,hi=1;
    auto retain=[&](float a,float b){
      if(a<0&&b<0){hi=-1;return;}
      if(a<0)lo=max(lo,a/(a-b));
      if(b<0)hi=min(hi,a/(a-b));
    };
    retain(y-v+h0,y-w+h1);retain(v+h0-y,w+h1-y);
    if(lo<=hi)add(mix(u,x,lo),mix(u,x,hi));
 }
};
struct Slice{
 float y;
 Span pawn,queen,crown;
 Slice(float v,float fan):y(v){
   float d=abs(v);
   pawn.profile(d,{{0,.623f},{.022f,.668f},{.109f,.668f},{.148f,.622f},{.177f,.559f},{.218f,.563f},{.254f,.543f},{.308f,.519f},{.375f,.419f},{.438f,.331f},{.612f,.25f},{.841f,.192f},{.926f,.192f},{.963f,.341f},{.985f,.362f},{1.083f,.366f},{1.119f,.323f},{1.146f,.227f},{1.207f,.207f}});
   pawn.disk(v,1.526f,0,.486f);
   queen.profile(d,{{0,.635f},{.071f,.656f},{.179f,.656f},{.22f,.604f},{.261f,.571f},{.291f,.571f},{.333f,.612f},{.427f,.604f},{.508f,.591f},{.696f,.402f},{.879f,.326f},{1.455f,.218f},{1.695f,.213f},{1.821f,.268f},{1.854f,.411f},{1.931f,.431f},{2.001f,.396f},{2.034f,.352f},{2.093f,.355f},{2.132f,.477f},{2.243f,.477f},{2.29f,.411f},{2.517f,.46f}});
   // Five rounded finials, each joined to the flared neck by a solid tapered web.
   for(int k=-2;k<=2;k++){
      // Pivot in the transverse depth plane while opening the tines.
      // The root-to-cap lengths stay fixed and no tip reaches past its bead.
      float b=mix(.177f,.277f,fan)*k;
      float span=3.342f-.113f*abs(k)-2.327f;
      float apex=2.327f+sqrtf(sq(span)+sq(.129f*k)-sq(b-.148f*k));
      crown.taper(v,2.327f,.148f*k,b,apex,.106f,.029f);
      crown.disk(v,apex,b,.102f);
   }
   pawn.merge();queen.merge();crown.merge();
 }
};
struct Projection{
 int w,h;
 float frame;
 vector<V> rgbFrame;
 Projection(int width,int height):w(width),h(height),rgbFrame(w*h){}
 // At constant transverse y, each piece of the volume is a parallelogram in (x,z):
 // x in P(y), x + K*z in Q(y). Projecting it at a new sun slope amounts to
 // projecting all four corners. A contact ridge joins the foot to the receiver.
 void run(int f){
   frame=f;
   float glide=s(0,90,frame);
   float slope=.042f+.958f*s(18,112,frame);
   float angle=.697f-.347f*s(0,72,frame)+.016f*s(105,143,frame);
   float size=6.39f-1.49f*(1-glide)-.045f*s(114,143,frame);
   float c=cosf(angle),si=sinf(angle);
   float cx=-2.53f+1.533f*(1-glide),cy=.084f-.032f*glide;
   float K=3.69f;
   int ss=3,res=w*ss;
   fill(rgbFrame.begin(),rgbFrame.end(),V{});
   vector<Slice> slices;
   int count=ceilf(.75f*res/size);
   for(int n=-count;n<=count;n++)slices.emplace_back(float(n)*size/res,s(68,88,frame));
   for(int y=0;y<h*ss;y++)for(int x=0;x<res;x++){
      float u=((x+.5f)/res-.5f)*size,v=(.5f*h*ss-y-.5f)*size/res;
      float a=c*u+si*v-cx,b=c*v-si*u-cy;
      int j=roundf(b*res/size)+count;
      V col=rgb(0xccebea);
      if(j>=0&&j<(int)slices.size()){
        const auto& line=slices[j];
        bool cast=abs(b)<.393f&&a>.035f&&a<.349f+1.755f*slope,solid=false;
        float depth=0,edge=0,lit=0;
        for(auto p:line.pawn.ranges){
          if(a>=p.a&&a<=p.b){
            solid=true;
            float dx=min(a-p.a,p.b-a);
            if(dx>edge){
              edge=dx;
              lit=(a-.5f*(p.a+p.b))/(.5f*(p.b-p.a));
            }
            for(auto q:line.queen.ranges){
              depth=max(depth,(1.804f+q.b-a)/K);
            }
          }
          for(auto q:line.queen.ranges){
            // Clip the cell to the top of the receiver before casting.
            float foot=p.a,peak=min(p.b,1.804f+q.b-.01f);
            if(peak<foot)continue;
            float z0=max(.01f,1.804f+q.a-foot)/K,z1=(1.804f+q.b-peak)/K;
            float lo=foot+z0*K*slope,hi=peak+z1*K*slope;
            if(a>=lo&&a<=hi)cast=true;
          }
        }
        // All five shafts rise from the same narrow crossbar at the foot.
        // Casting a cap from every interval of the pawn would duplicate its tip.
        for(auto q:line.crown.ranges){
            float lo=mix(.042f,1.804f+q.a,slope),hi=mix(.083f,1.804f+q.b,slope);
            if(a>=lo&&a<=hi)cast=true;
        }
        if(cast)col=rgb(0x123461);
        if(solid){
          float bevel=1-s(.0f,.023f,edge);
          float shine=.918f+.055f*b+.061f*lit+.031f*depth;
          col=rgb(0xfc2d40)*shine+V{12,24,20}*s(.042f,.571f,b);
          col+=V{38,29,22}*(lit*bevel);
          float dx=(a-1.526f)/.486f,dy=b/.486f;
          if(dx*dx+dy*dy<1){
            float head=sqrtf(1-dx*dx-dy*dy);
            float gloss=s(.66f,.974f,dx*.09f+dy*.629f+head*.77f);
            col=col*(.892f+.12f*head)+V{14,26,21}*gloss;
          }
        }
      }
      rgbFrame[(y/ss)*w+(x/ss)]+=col*(1.f/(ss*ss));
   }
   vector<unsigned char> row(w*3);
   for(int y=0;y<h;y++){
     for(int x=0;x<w;x++){
       V xcol=rgbFrame[y*w+x];
       row[x*3]=(unsigned char)clamp(xcol.x,.0f,255.f);
       row[x*3+1]=(unsigned char)clamp(xcol.y,.0f,255.f);
       row[x*3+2]=(unsigned char)clamp(xcol.z,.0f,255.f);
     }
     fwrite(row.data(),1,row.size(),stdout);
   }
 }
};
int main(int argc,char** argv){
 if(argc!=6)return 2;
 Projection scene(atoi(argv[2]),atoi(argv[3]));
 for(int i=0;i<atoi(argv[5]);i++)scene.run(atoi(argv[4])+i);
 return 0;
}
