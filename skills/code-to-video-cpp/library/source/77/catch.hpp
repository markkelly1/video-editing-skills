#pragma once
namespace A {
constexpr int RECEIVE=9;
// Blend real bone envelopes and the fatty pads into one deforming skin.
// Each surface net vertex is the mean of the trilinear edge crossings.
struct Envelope{
 static constexpr float spacing=.0172f;
 static constexpr V lo={-.409f,-.338f,-.898f};
 static constexpr int W=151,H=78,D=101,N=W*H*D;
 vector<float> distance=vector<float>(N,.41f);
 static int slot(int i,int j,int k){return i+W*j+W*H*k;}
 template<class F>void part(V a,V b,float blend,F local){
   int begin[3],end[3];
   V l=(a-lo)/spacing,h=(b-lo)/spacing;
   for(int k=0;k<3;k++){
    begin[k]=max(2,int(k==0?l.x:k==1?l.y:l.z));
    end[k]=min((k==0?W:k==1?H:D)-3,int(k==0?h.x:k==1?h.y:h.z)+1);
   }
   for(int z=begin[2];z<=end[2];z++)for(int y=begin[1];y<=end[1];y++)for(int x=begin[0];x<=end[0];x++){
    V p=lo+V(x,y,z)*spacing;
    float v=local(p);
    float& d=distance[slot(x,y,z)];
    float h=max(0.f,blend-fabsf(v-d));
    d=min(d,v)-.25f*h*h/blend;
   }
 }
 void pad(Basis b,V r,float blend=.07f){
   V ext{fabsf(r.x*b.x.x)+fabsf(r.y*b.y.x)+fabsf(r.z*b.z.x),fabsf(r.x*b.x.y)+fabsf(r.y*b.y.y)+fabsf(r.z*b.z.y),fabsf(r.x*b.x.z)+fabsf(r.y*b.y.z)+fabsf(r.z*b.z.z)};
   ext+=V(blend+.037f);
   V k=V(1/r.x,1/r.y,1/r.z);
   part(b.p-ext,b.p+ext,blend,[&](V p){
      V s=b.inv(p)*k;
      float q=len(s),m=len(s*k);
      return m<.001f?-.01f:q*(q-1)/m;
   });
 }
 void bone(V a,V b,float wide,float narrow,float blend,float pad=.004f){
   V low={min(a.x,b.x),min(a.y,b.y),min(a.z,b.z)},high={max(a.x,b.x),max(a.y,b.y),max(a.z,b.z)};
   float extra=max(wide,narrow)+blend+.043f;
   V ab=b-a;float t=1/len2(ab);
   part(low-extra,high+extra,blend,[&](V p){
    float u=sat(dot(p-a,ab)*t);
    float radius=mix(wide,narrow,u)+pad*sq(sinf(pi*u));
    return len(p-a-ab*u)-radius;
   });
 }
 void skin(Stage& s,Basis b,Ink ink){
   struct Corner { V point,normal; };
   vector<Corner> vert;
   vert.reserve(28500);
   vector<int> map(N,-1);
   constexpr int jump[]={1,W,W*H},d[]={0,1,W,1+W,W*H,W*H+1,W*H+W,W*H+W+1};
   for(int z=1;z<D-1;z++)for(int y=1;y<H-1;y++)for(int x=1;x<W-1;x++){
    int i=slot(x,y,z);
    int code=0;float list[8];
    for(int j=0;j<8;j++){
      float v=distance[i+d[j]];
      list[j]=v;code|=(v<0)<<j;
    }
    if(code==0||code==255)continue;
    V q=O,gradient=O;int count=0;
    for(int m=0;m<3;m++)for(int j=0;j<8;j++){
      int bit=1<<m;
      if(j&bit)continue;
      int k=j+bit;
      float u=list[j],v=list[k];
      if((u<0)==(v<0))continue;
      float f=u/(u-v);
      q+=V(j&1,(j>>1)&1,(j>>2)&1)+(m==0?X:m==1?Y:Z)*f;
      for(int h=0;h<2;h++){
       int n=i+d[h?k:j];
       V g={distance[n+1]-distance[n-1],distance[n+W]-distance[n-W],distance[n+W*H]-distance[n-W*H]};
       gradient+=g*(h?f:1-f);
      }
      count++;
    }
    q=lo+(V(x,y,z)+q/float(count))*spacing;
    map[i]=vert.size();
    vert.push_back({b.at(q),b.dir(unit(gradient))});
    for(int m=0;m<3;m++){
     if((distance[i]<0)==(distance[i+jump[m]]<0))continue;
     int a=jump[(m+1)%3],k=jump[(m+2)%3];
     int ei=map[i-a],fi=map[i-a-k],gi=map[i-k];
     if(min({ei,fi,gi})<0)continue;
     Corner o=vert.back(),e=vert[ei],f=vert[fi],g=vert[gi];
     s.squad(o.point,e.point,f.point,g.point,o.normal,e.normal,f.normal,g.normal,ink);
    }
   }
 }
};
struct Cup {
 Basis hand;
 struct Joint{V a,b,c,d,inward;float width;};
 array<Joint,5> fingers;
 void enamel(Stage& s,V a,V p,V underside,float radius,bool thumb){
   V x=unit(p-a),z=unit(cross(x,-underside)),y=cross(z,x);
   auto patch=[&](float u,float v){
    float t=2*u-1;
    float theta=t*(thumb?.802f:.714f)*powf(max(.001f,1-p4(2*v-1)),.23f);
    float length=radius*(thumb?1.94f:1.84f);
    float k=mix(-length,.422f*radius,v);
    float dome=radius*sqrtf(max(.01f,1-sq(max(0.f,k/radius))));
    float w=dome+radius*(.066f+.094f*(1-v)-.029f*t*t);
    return hand.at(p+x*k+(y*cosf(theta)+z*sinf(theta))*w);
   };
   s.grid(17,18,patch,Ink(0xd72c46,Anatomy::NAIL));
   s.wire(15,5,[&](float t){return patch(t,.879f);},radius*.016f,Ink(0xed6968,Anatomy::NAIL));
 }
 void sculpt(Stage& s,Basis h,float curl){
   hand=h;
   Envelope e;
   // The thenar pad sweeps diagonally into the opposed thumb. A thinner
   // hypothenar edge cups the other side and sets up the transverse arch.
   e.pad(Basis{{-.043f,-.003f,.011f}},{.329f,.177f,.312f},.091f);
   e.pad(Basis{{.418f,.013f,.007f}}.roll(.016f),{.563f,.151f,.411f},.11f);
   e.pad(Basis{{.326f,.043f,-.204f}}.yaw(.516f).roll(.121f),{.374f,.163f,.207f},.108f);
   e.pad(Basis{{.397f,.048f,.231f}}.yaw(-.207f),{.372f,.119f,.16f},.079f);
   e.pad(Basis{{.746f,.033f,-.024f}}.yaw(.129f),{.242f,.118f,.427f},.079f);
   for(int i=0;i<4;i++){
     float r=(float[]){.103f,.106f,.098f,.084f}[i];
     float base=(float[]){.821f,.862f,.813f,.719f}[i];
     float z=(float[]){-.298f,-.094f,.113f,.294f}[i];
     float spread=(float[]){-.176f,-.037f,.103f,.294f}[i];
     float u=sat(curl*(1.024f+.04f*i)-.032f*i);
     float start=(float[]){.079f,.062f,.052f,.108f}[i]+.119f*u;
     float flex=mix((float[]){.152f,.161f,.186f,.241f}[i],(float[]){1.449f,1.53f,1.427f,1.417f}[i],u);
     float fold=mix((float[]){.276f,.329f,.423f,.512f}[i],(float[]){2.596f,2.873f,2.766f,2.452f}[i],u);
     V outward=unit(V(1,0,spread*(1-(i==0?.731f:.234f)*u)));
     auto along=[&](float t){return outward*cosf(t)+Y*sinf(t);};
     V root={base,.049f+.021f*sq(i-1.5f),z};
     V mid=root+along(start)*(float[]){.423f,.455f,.427f,.397f}[i];
     V tip=mid+along(flex)*(float[]){.316f,.337f,.314f,.267f}[i];
     V end=tip+along(fold)*(float[]){.195f,.221f,.213f,.164f}[i];
     V inside=along(fold+pi*.5f);
     V knuckle=root-.124f*outward;
     e.bone(knuckle,root+.047f*outward,.118f,r,.079f,.013f);
     e.pad(Basis{root+V(-.061f,.041f,0)},{.179f,.096f,r*1.025f},.043f);
     e.bone(root,mid,r,.831f*r,.047f,.002f);
     e.bone(mid,tip,.856f*r,.724f*r,.027f,.005f);
     e.bone(tip,end,.734f*r,.668f*r,.019f,.004f);
     e.bone(tip+.041f*(end-tip)+inside*.019f,end+inside*.016f,.603f*r,.594f*r,.019f,.004f);
     fingers[i]={root,mid,tip,end,inside,r};
     enamel(s,tip,end,inside,.688f*r,false);
   }
   V root={.255f,.059f,-.229f},mid={.352f,.142f+.021f*curl,-.479f};
   V tip={.531f,.231f+.068f*curl,-.612f+.061f*curl},end={.778f+.028f*curl,.315f+.058f*curl,-.661f+.169f*curl};
   V inside=unit({-.137f,-.214f,1});
   e.bone(root,mid,.176f,.121f,.119f,.004f);
   e.bone(mid,tip,.119f,.101f,.051f,.014f);
   e.bone(tip,end,.098f,.087f,.038f,.008f);
   e.bone(tip+.029f*inside,end+.018f*inside,.087f,.081f,.041f,.004f);
   e.pad(Basis{{.426f,.072f,-.32f}}.yaw(.326f),{.216f,.113f,.171f},.082f);
   fingers[4]={root,mid,tip,end,inside,.119f};
   enamel(s,tip,end,inside,.092f,true);
   e.skin(s,h,Ink(0xcc7757,RECEIVE));
 }
 V colour(V p,V n){
   V k=hand.inv(p);float upper=sat(.271f+.73f*dot(hand.y,n));
   float z=k.z,x=k.x;
   auto line=[&](float a,float w){return expf(-sq(a/w));};
   float thenar=line(z+.008f+.44f*sq((x-.256f)/.572f),.009f)*ease(.099f,.272f,x)*ease(.727f,.526f,x);
   float fold=line(x-.684f+.232f*z+.473f*z*z,.007f)*ease(-.276f,-.112f,z)*ease(.362f,.121f,z);
   float life=line(x-.539f-.273f*z+.519f*z*z,.0052f)*ease(-.362f,-.186f,z)*ease(.231f,.062f,z);
   float flex=0,tip=0;
   for(auto j:fingers){
    if(len2(k-j.a)>.96f)continue;
    float inv=1/j.width;
    auto wrinkle=[&](V a,V b,V c){
     float d=dot(k-b,unit(c-a)),extent=len2(k-b)*inv*inv;
     d+=.007f*sinf(13*k.z+5*k.y);
     return line(d,.0049f)*ease(1.313f,.723f,extent)*(.781f+.172f*sinf(22.f*k.x-16.f*k.y));
    };
    flex+=wrinkle(j.a,j.b,j.c)+wrinkle(j.b,j.c,j.d);
    tip+=ease(1.884f,.339f,len2(k-j.d)*sq(inv));
   }
   V c=mix(rgb(0xc26d4c),rgb(0xd98869),upper)*(.994f+.018f*nr(k*79));
   c=mix(c,rgb(0xd3644e),sat(.633f*tip));
   return c*(1-.081f*upper*(thenar+fold+life)-.121f*flex);
 }
};
}
