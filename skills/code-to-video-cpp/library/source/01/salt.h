// 01d. Mechanical pilgrimage across a dry lake.
// The cyclical coordinate is measured in full strides. During stance the world
// velocity of a foot vanishes exactly. Both of its hinge locations then follow by IK.
#pragma once
#include "studio.h"
namespace Salt {
enum Material {stone,ore,clay,silk,shale,pan,dust,basalt};
const Ink white(0xfdf3d9,stone),sand(0xd3b999,stone),umber(0x906951,ore),rust(0xb06543,clay),
 scarlet(0xdc321e,silk),iron(0x5b5045,ore),coal(0x29292b,ore),slate(0x9d9789,shale),
 salt(0xffebcf,pan),dark(0x242229,basalt);
const V ivory=rgb(0xfff2d1),shadow=rgb(0x423443),sunset=rgb(0xe4472b);
constexpr float cycle=2.73f,speed=3.43f,stride=cycle*speed,stance=.622f;
struct Leg {
 V hip,knee,ankle;
 Basis pad;
 float age,swing;
};
struct Mist {
 V p;
 float age,k;
 int seed;
};
struct Engine:Scene {
 float t,sec;
 Camera cam;
 vector<Mist> puffs;
 std::array<V,6> impressions;
 vector<Basis> attachment;
 Basis root,base;
 float factor;
 bool near;
 float pitch,phase;
 V sunRay=unit(V(.028f,.179f,-1.f));
 V world(V point)const{return root.at(point*factor);}
 void bind(size_t start,Basis pose){
   Basis frame={world(pose.p),root.dir(pose.x),root.dir(pose.y),root.dir(pose.z)};
   attachment.push_back(frame);
   for(;start<tris.size();start++)tris[start].ink.mat+=100*attachment.size();
 }
 void machinery(float offset){
   phase=(sec-5.075f)/cycle+offset;
   float load=fract(phase+.06f)*2.f;
   pitch=.011f*sinf(load*tau-.36f);
   float height=11.41f-.161f*cosf(load*tau)-.059f*cosf(2*tau*load);
   base=Basis{{0,height,0}}.roll(pitch).pitch(.018f*sinf(phase*tau));
 }
 Leg solve(int k,int sign)const{
   float phase0=phase+(abs(k)+(sign<0?1:0))*.5f+.054f*k;
   float u=fract(phase0),g=step(stance,1.f,u);
   float swing=sq(sinf(g*pi));
   float travel=g*g*g*(g*(6.f*g-15.f)+10.f);
   float dx=stride*(.5f*stance-u+travel);
   V p={k*10.36f+dx,2.43f*swing,sign*(8.84f+1.08f*swing)};
   Basis pad=Basis{p}.roll(swing*.25f*cosf(g*pi));
   V ankle=pad.at(0,1.17f,0),hip=base.at(k*10.36f,-.53f,sign*5.58f);
   // The asymmetric folded beam gives a distinct, fixed-length knee silhouette.
   float a=6.14f,b=7.23f,d=len(ankle-hip);
   float h=(a*a-b*b+d*d)/(2*d);
   V axis=unit(ankle-hip),guide=unit(V(-.82f,.15f,.61f*sign));
   V bend=unit(guide-axis*dot(guide,axis));
   V knee=hip+axis*h+bend*sqrtf(max(0.f,a*a-h*h));
   return {hip,knee,ankle,pad,u*cycle,swing};
 }
 void joint(V p,float r,int side,V axis,float roll){
    size_t first=tris.size();
    V u=unit(cross(Y,axis)),v=unit(cross(axis,u));
    int n=near?22:10;
    rod(p-axis*r*.91f,p+axis*r*.91f,r*1.02f,iron,n);
    for(int m:{-1,1}){
      V c=p+axis*(r*m*.92f);
      rod(c-axis*(.04f*r),c+axis*(.04f*r),r*.89f,coal,n);
      if(!near)continue;
      ring(c+axis*(.06f*r*m),u,v,r*.61f,r*.92f,0,tau,.107f,sand,n);
      if(m!=side){
         rod(c+axis*(m*.082f*r),c+axis*(m*.15f*r),r*.37f,umber,8);
         continue;
      }
      ring(c+axis*(.104f*r*m),u,v,r*.53f,r*.592f,0,tau,.089f,rust,n);
      rod(c,c+axis*(m*.21f*r),r*.49f,umber,18);
      rod(c+axis*(m*.2f*r),c+axis*(m*.29f*r),r*.32f,rust,8);
      for(int i=0;i<10;i++){
        float f=i*tau/10+roll;V l=(u*cosf(f)+v*sinf(f));
        V e=c+l*(r*.759f);
        rod(e+axis*(m*.11f),e+axis*(m*.213f),r*.054f,iron,5);
      }
    }
    bind(first,Basis{p,u,v,axis}.roll(roll));
 }
 void strut(V a,V b,V axis,float ra,float rb,int side){
   auto first=tris.size();
   V v=unit(b-a),u=unit(cross(v,axis)),z=unit(cross(u,v));
   Basis frame={a,u,v,z};float d=len(a-b);
   float width=.49f*(ra+rb);
   // Side cheeks of the stamped beam taper across the joint.
   for(int k:{-1,1}){
      V p=a+z*(k*width*.48f),q=b+z*(k*width*.48f);
      V x=p+u*ra*.74f,y=p-u*ra*.74f,l=q+u*rb*.73f,h=q-u*rb*.73f;
      quad(x,y,h,l,sand);
      beam(x,l,.21f,.24f,iron,z);beam(y,h,.21f,.24f,iron,z);
      if(!near)continue;
      V rise=z*(k*.055f);
      for(int i=0;i<4;i++){
        float f=.17f+i*.188f;
        V m=mix(p,q,f)+rise,n=mix(p,q,f+.17f)+rise;
        float w=mix(ra,rb,f)*.43f;
        tri(m+u*w,m-u*w,n+u*(w*.81f),umber);
        tri(n-u*w,n+u*w,m-u*(w*.81f),umber);
        beam(m-u*w,n+u*w,.092f,.132f,iron,z);
      }
      if(k==side){
        V l=mix(p,q,.26f)+z*(k*.25f),h=mix(p,q,.75f)+z*(k*.25f);
        rod(l,h,.112f,coal,8);
        rod(l,l+v*(.18f*d),.163f,rust,10);
      }
   }
   quad(a+u*ra*.74f+z*width*.48f,b+u*rb*.73f+z*width*.48f,b+u*rb*.73f-z*width*.48f,a+u*ra*.74f-z*width*.48f,slate);
   quad(a-u*ra*.74f+z*width*.48f,b-u*rb*.73f+z*width*.48f,b-u*rb*.73f-z*width*.48f,a-u*ra*.74f-z*width*.48f,slate);
   if(near){
     for(int j:{-1,1}){
       V edge=u*j;
       V p=a+edge*ra*.75f,q=b+edge*rb*.74f;
       for(int k=0;k<9;k++){
          float t=(k+.81f)*.103f;
          V m=mix(p,q,t);
          block(m,edge*.06f,v*.041f,z*width*.49f,k%2?umber:iron);
          rod(m+edge*.06f,m+edge*.112f,.079f,k%3?slate:rust,6);
       }
     }
   }
   if(near)for(int i=0;i<=5;i++){
     float f=.163f+.138f*i;
     block(mix(a,b,f),u*(mix(ra,rb,f)*.77f),v*.051f,z*width*.57f,i==2?rust:iron);
   }
   bind(first,frame);
 }
 void piston(V a,V b,float r){
    auto first=tris.size();
    V v=unit(b-a),u=orthogonal(v),w=unit(cross(v,u));
    float d=len(b-a);
    rod(a,b,r*.61f,slate,near?12:6);
    rod(a,a+v*(d*.59f),r,iron,near?12:6);
    if(near)for(float t:{.1f,.215f,.51f,.588f,.93f}){
      V p=a+v*(t*d);
      rod(p,p+v*(r*.44f),r*(t>.75f?.87f:1.14f),t==.51f?rust:sand,10);
    }
    bind(first,{a,u,w,v});
 }
 void foot(const Leg& l,int side,int index){
   size_t first=tris.size();Basis b=l.pad;
   box(b,{0,.51f,0},{3.56f,.72f,2.16f},iron);
   box(b,{0,.25f,0},{3.98f,.39f,2.28f},coal);
   box(b,{0,.71f,0},{3.88f,.28f,2.38f},sand);
   box(b,{0,1.01f,0},{2.61f,.48f,1.86f},slate);
   for(float z:{-.78f,0.f,.78f}){
     for(int k:{-1,1}){
       V a=b.at(k*1.16f,.86f,z),c=b.at(k*2.19f,.19f,z);
       beam(a,c,.677f,.31f,sand,b.y);
       box(b,{k*1.91f,.116f,z},{.94f,.232f,.724f},iron);
       if(near)box(b,{k*1.78f,.33f,z},{.73f,.143f,.61f},umber);
     }
   }
   if(near){
     for(int i=-4;i<=4;i++){
       box(b,{i*.416f,.126f,0},{.36f,.252f,2.34f},coal);
       V q=b.at(i*.416f,.487f,side*1.174f);
       rod(q-b.z*(side*.176f),q+b.z*(side*.049f),.141f,rust,6);
       rod(q+b.z*(side*.053f),q+b.z*(side*.087f),.077f,sand,7);
       box(b,{i*.416f,.251f,side*1.181f},{.31f,.089f,.19f},umber);
     }
     for(int k:{-1,1}){
       V c=b.at(k*1.136f,.791f,side*1.189f);
       ring(c,b.x,b.y,.238f,.34f,0,pi,.096f,iron,14);
       rod(c,c+b.z*(.173f*side),.188f,umber,9);
       rod(c+b.z*(.174f*side),c+b.z*(.214f*side),.109f,iron,8);
       V a=b.at(k*1.46f,.84f,0);
       for(int n=-2;n<=2;n++)beam(a+b.z*(n*.43f),b.at(k*2.26f,.25f,n*.43f),.187f,.121f,iron);
     }
     for(int j=0;j<3;j++){
       box(b,{0,.627f+j*.079f,side*1.211f},{3.112f,.039f,.092f},j==1?umber:iron);
     }
   }
   bind(first,b);
   if(near)impressions[index+1+(side<0?3:0)]=world({index*10.36f+stride*(.5f*stance-l.age/cycle),0,side*8.84f});
   if(l.age<1.51f){
     V point=world(V((index*10.36f+stride*(.5f*stance-l.age/cycle)),0,side*8.84f));
     puffs.push_back({point,l.age,factor,index*663+side*507+int(floorf(phase))*1109});
     if(near&&l.age<1.21f){
       float age=l.age;
       for(int j=0;j<119;j++){
         int seed=side*151+index*53+j*173;
         V v=xz(tau*randf(seed));
         float range=1.13f+4.22f*randf(seed+1);
         float h=max(0.f,(1.71f+3.89f*randf(seed+2))*age-4.92f*age*age);
         if(h<.02f&&age>.24f)continue;
         float r=.014f+.062f*randf(seed+19);
         V p=root.inv(point)/factor+V(1.98f,0,1.08f)*v+v*(range*age)+Y*(h+r);
         V u=unit(rotate(X,Z,seed*.75f+age*21.f));
         V v1=cross(u,Z);
         V a=p+u*r,d=p-u*r*.76f,h1=p+v1*r*.63f,h2=p-v1*r*.55f;
         for(int k:{-1,1}){
           V p0=p+Z*(r*k*.488f);
           tri(p0,a,h1,white);tri(p0,h1,d,slate);tri(p0,d,h2,sand);tri(p0,h2,a,white);
         }
       }
     }
   }
 }
 void rig(){
    for(int k=-1;k<=1;k++)for(int s:{-1,1}){
      Leg l=solve(k,s);
      V axis=unit(cross(l.knee-l.hip,l.ankle-l.knee));
      if(axis.z<0)axis=-axis;
      joint(l.hip,1.45f,s,axis,phase);
      joint(l.knee,1.18f,s,axis,phase*2.7f);
      joint(l.ankle,.87f,s,axis,phase);
      strut(l.hip,l.knee,axis,1.24f,1.14f,s);
      strut(l.knee,l.ankle,axis,1.04f,.78f,s);
      for(float u:{-.66f,.66f}){
        V p=mix(l.hip,l.knee,.34f)+axis*u,q=mix(l.ankle,l.knee,.43f)+axis*u;
        piston(p,q,.283f);
      }
      if(near){
        V a=base.at(k*10.36f-2.11f,.21f,s*5.15f);
        piston(a,mix(l.hip,l.knee,.745f),.316f);
      }
      foot(l,s,k);
    }
 }
 void banner(Basis b,float h,float length,int k){
   rod(b.p,b.at(0,h,0),.054f,coal,7);
   auto cloth=[&](float u,float v){
      float a=u*7.46f-sec*4.77f+k*2.34f;
      float z=.12f*length*u*(sinf(a)+.38f*sinf(a*1.89f+v*.92f));
      float y=h-.21f-.198f*length*v*(1-.63f*u)-.51f*u+.229f*u*sinf(a*.71f);
      return b.at(-length*u*(.974f+.026f*cosf(a)),y,z);
   };
   for(int j=0;j<18;j++)for(int i=0;i<2;i++){
      float u=j/18.f,v=i*.5f;
      quad(cloth(u,v),cloth(u+1/18.f,v),cloth(u+1/18.f,v+.5f),cloth(u,v+.5f),scarlet);
   }
 }
 void turret(Basis b,float r,float h,int seed,bool dome){
    int n=near?14:8;
    tube(b.p,b.at(0,h,0),r,r*.85f,sand,n,true,false);
    for(float u:{.14f,.78f,.91f,.992f}){
      float w=(u>.72f?1.02f:1.07f)*r;
      rod(b.at(0,h*u,0),b.at(0,h*u+.197f,0),w,u==.91f?iron:white,n);
    }
    for(int j=0;j<n;j++){
       float a=tau*(j+.5f)/n;
       Basis f=b.yaw(a);
       box(f,{0,h*.64f,r*.865f},{.177f*r,h*.21f,.099f},coal);
       if(near)box(f,{0,h*.64f,r*.917f},{.051f*r,h*.23f,.088f},umber);
    }
    if(dome)oval(b.at(0,h+.124f,0),b.x*(r*.937f),b.y*(r*.931f),b.z*(r*.937f),seed%2?sand:iron,n,9);
    else tube(b.at(0,h+.139f,0),b.at(0,h+r*1.41f,0),r*.97f,.131f,iron,n,true,false);
    if(seed%2)banner(b.shift({0,h+r*.79f,0}),2.54f+r*.47f,r*2.29f+1.11f,seed);
    else rod(b.at(0,h+r*.6f,0),b.at(0,h+r*1.49f+.72f,0),.081f,iron,6);
 }
 void facade(Basis b,float w,float h,float d,int seed){
   box(b,{0,h*.5f,0},{w,h,d},seed%3?white:sand);
   box(b,{0,h,0},{w+.21f,.221f,d+.24f},sand);
   box(b,{0,h-.38f,0},{w+.14f,.166f,d+.19f},slate);
   for(float j:{-1.f,0.f,1.f}){
      for(int side:{-1,1}){
        box(b,{j*w*.229f,h-.864f,side*d*.51f},{.135f*w,.61f,.167f},coal);
        if(near){
          box(b,{j*w*.229f,h-.894f,side*(d*.51f+.097f)},{.033f*w,.741f,.077f},sand);
          box(b,{j*w*.229f,h-1.24f,side*(d*.51f+.109f)},{.214f*w,.094f,.291f},umber);
        }
      }
   }
   if(near){
     for(float k:{-.41f,.41f})box(b,{k*w,h*.5f,d*.483f},{.18f,h,.232f},slate);
     if(h>3.05f){
       float hh=h-1.57f;
       for(int j=-1;j<=1;j++){
         float x=w*.22f*j;
         box(b,{x,hh*.51f,d*.503f},{.114f*w,.52f*hh,.108f},slate);
         box(b,{x,hh*.54f,d*.507f},{.068f*w,.49f*hh,.123f},iron);
         box(b,{x,hh*.26f,d*.522f},{.17f*w,.088f,.154f},sand);
       }
       if(seed%3==0)box(b,{0,hh*.64f,d*.541f},{.274f*w,hh*.72f,.109f},rust);
     }
     for(int j=-1;j<=1;j++)box(b,{j*w*.325f,h+.211f,0},{.179f*w,.521f,d},sand);
   }
 }
 void follower(){
   for(int j=-3;j<=3;j++){
     float h=2.21f+3.63f*randf(57,j);
     Basis b=base.shift({4.1f*j,1.86f,0});
     facade(b,3.89f,h,8.6f,71+j);
     if(j%2)turret(b.shift({0,h-.31f,1.15f}),1.51f,3.41f+2.09f*randf(77,j),j+4,false);
     if(factor>.46f&&abs(j)<2){
       facade(b.shift({0,h,0}),3.75f,3.12f,4.19f,981);
     }
   }
   if(factor>.46f){
     Basis p=base.shift({.63f,11.01f,.57f});
     facade(p,4.36f,4.34f,4.08f,1341);
     V c=p.at(0,9.51f,0);
     box(p,{0,-3.71f,0},{3.48f,8.22f,3.59f},slate);
     box(p,{0,.23f,0},{4.97f,.68f,4.91f},iron);
     box(p,{0,.71f,0},{4.64f,.28f,4.71f},white);
     for(float k:{-1,1}){
       beam(p.at(k*5.63f,-6.41f,0),p.at(k*1.9f,.06f,0),.64f,.72f,iron,p.z);
       box(p,{k*1.42f,-2.83f,1.92f},{.311f,6.37f,.41f},iron);
       box(p,{k*.73f,-2.39f,1.93f},{.51f,3.48f,.21f},coal);
       box(p,{k*1.65f,2.36f,2.02f},{.276f,3.53f,.39f},sand);
     }
     ring(c,p.x,p.y,5.29f,5.71f,0,tau,.73f,iron,36);
     ring(c,p.x,p.y,4.55f,4.78f,0,tau,.54f,sand,36);
     ring(c,p.x,p.y,2.09f,2.54f,0,tau,.58f,iron,28);
     for(int j=0;j<9;j++){
        float a=j*tau/9+sec*.46f;
        V u=p.x*cosf(a)+p.y*sinf(a),v=cross(p.z,u);
        beam(c,c+u*5.42f,.211f,.189f,iron,p.z);
        tri(c+u*2.49f,c+u*5.26f,c+u*4.76f+v*1.54f,scarlet);
     }
     rod(c-p.z*.73f,c+p.z*.73f,.89f,iron,12);
     for(int k:{-1,1}){
       V a=p.at(1.54f*k,3.21f,0);
       beam(a,c+p.x*(k*4.22f)-p.y*3.51f,.63f,.61f,slate);
       banner(p.shift({1.83f*k,3.75f,0}),2.76f,3.71f,k+69);
     }
   }else for(int k=-1;k<=1;k++){
      V p=base.at(k*7.3f,4.14f,-1.25f);
      float h=k?15.11f:18.47f;
      rod(p,p+base.y*h,.29f,iron,7);
      for(int j=0;j<10;j++){
        float u=j*.1f;
        V a=p+base.y*(1-u)*h,b=a-base.y*h*.1f;
        V q=base.dir(V(-5.f,2.f,.74f*sinf(sec*3.16f)));
        quad(a,b,b+q*(u+.1f),a+q*u,j==8?white:scarlet);
      }
   }
 }
 void city(){
   auto first=tris.size();
   box(base,{0,.37f,0},{28.91f,1.67f,10.93f},coal);
   box(base,{0,1.31f,0},{30.27f,.44f,11.95f},sand);
   box(base,{0,1.57f,0},{30.62f,.21f,12.72f},iron);
   box(base,{0,1.79f,0},{31.06f,.29f,12.41f},white);
   for(int side:{-1,1}){
     for(int j=-7;j<=7;j++){
       float x=2.02f*j;
       box(base,{x,.39f,side*5.65f},{1.92f,1.1f,.48f},umber);
       if(near)for(int k=-2;k<=2;k++){
         box(base,{x+.327f*k,.42f,side*5.94f},{.16f,.88f,.16f},coal);
       }
     }
     for(int k=-1;k<=1;k++){
       V p=base.at(k*10.36f,-.49f,side*5.51f);
       ring(p,base.x,base.y,1.61f,2.22f,0,pi,.83f,sand,16);
       ring(p+base.z*(side*.46f),base.x,base.y,1.78f,1.91f,0,pi,.136f,rust,16);
     }
     for(int k:{-1,1}){
       V p=base.at(k*5.18f,-5.07f,side*5.26f);
       ring(p,base.x,base.y,4.29f,4.86f,.41f,pi-.41f,.64f,slate,18);
       if(near){
         ring(p+base.z*(side*.299f),base.x,base.y,4.31f,4.41f,.41f,pi-.41f,.134f,sand,21);
         for(int i=0;i<=16;i++){
           float a=.413f+(pi-.826f)*i/16;
           V u=base.x*cosf(a)+base.y*sinf(a),v=cross(base.z,u);
           block(p+u*4.574f,u*.29f,v*.045f,base.z*.391f,iron);
         }
       }
       for(int s:{-1,1}){
         V a=p+base.x*(s*4.19f)+base.y*1.84f;
         V b=p+base.x*(s*4.64f)+base.y*4.51f;
         beam(a,b,.71f,.87f,slate,base.z);
         beam(a,p+base.x*(s*3.55f)+base.y*4.57f,.484f,.551f,iron,base.z);
         rod(a-base.z*.54f,a+base.z*.54f,.51f,iron,14);
         rod(a-base.z*.59f,a+base.z*.59f,.31f,umber,10);
         rod(a-base.z*.619f,a+base.z*.619f,.19f,sand,8);
       }
       for(int j=-3;j<=3;j++){
         V a=p+base.x*j;
         beam(a+base.y*sqrtf(4.79f*4.79f-j*j),a+base.y*5.61f,.185f,.17f,iron);
       }
     }
   }
   if(near){
      for(int j=-10;j<=10;j++){
        float x=j*1.364f;
        box(base,{x,-.49f,0},{.369f,.49f,10.83f},iron);
        for(float z:{-4.15f,-3.31f,-1.42f,1.42f,3.31f,4.15f}){
          box(base,{x,-.75f,z},{.64f,.23f,.65f},umber);
          rod(base.at(x,-.85f,z),base.at(x,-.99f,z),.189f,sand,6);
        }
      }
      for(float z:{-3.16f,0.f,3.16f}){
        rod(base.at(-14.21f,-1.07f,z),base.at(14.21f,-1.07f,z),.261f,coal,10);
        for(int j=-8;j<=8;j++){
          float x=j*1.61f;
          rod(base.at(x-.07f,-1.07f,z),base.at(x+.07f,-1.07f,z),.356f,umber,9);
        }
      }
   }
   if(!near){
      follower();
      bind(first,base);
      return;
   }
   for(int j=-4;j<=4;j++){
     int k=j*79+117;
     for(int s:{-1,1}){
       Basis b=base.shift({j*3.39f,1.91f,s*3.91f});
       float h=2.34f+2.61f*randf(k,s);
       facade(b,3.22f,h,3.47f,k+s);
       if(j%3)facade(b.shift({.16f,h,0}),2.48f,1.42f+randf(k+7,s)*1.85f,2.875f,k+3);
       if(j%3==0)turret(b.shift({0,h-.84f,0}),1.38f,2.46f+1.52f*randf(k),k+j+s,j!=0);
     }
   }
   for(int j=-2;j<=2;j++){
     Basis b=base.shift({j*5.42f,1.63f,0});
     float h=j?5.73f+randf(j*29)*1.66f:9.45f;
     facade(b,5.36f,h,5.21f,j*34+321);
     turret(b.shift({0,h-.4f,0}),j?1.92f:2.43f,j?3.91f:4.52f,j+15,j%2==0);
   }
   for(int k:{-1,1}){
     Basis b=base.shift({k*14.26f,1.91f,0});
     turret(b,1.56f,k==1?9.12f:7.47f,k+4,true);
     if(k==1){
       beam(b.at(0,2.4f),b.at(5.7f,3.23f),.28f,.31f,iron);
       rod(b.at(0,7.9f),b.at(5.7f,3.23f),.048f,coal,6);
       banner(b.shift({5.6f,3.23f,0}),1.18f,3.3f,71);
     }
   }
   for(int k:{-1,1}){
      V a=base.at(0,17.31f,0),b=base.at(k*14.26f,k==1?11.81f:10.27f,0);
      auto chain=[&](float f){return mix(a,b,f)-base.y*(1.85f*sinf(pi*f));};
      for(int j=0;j<24;j++){
         V p=chain(j/24.f),q=chain((j+1)/24.f);
         rod(p,q,.023f,coal,4,false);
         tri(p,mix(p,q,.81f),(p+q)*.5f+base.dir({-.34f,-.7f,.26f*sinf(sec*5+j*.68f)}),j%3?scarlet:white);
      }
   }
   bind(first,base);
 }
 void walker(float scale,float x,float z,float offset,float turn=0){
   root=Basis{{x,0,z}}.yaw(turn);
   factor=scale;near=scale>.8f;
   size_t first=tris.size();
   machinery(offset);rig();city();
   for(size_t i=first;i<tris.size();i++){
     Face &f=tris[i];
     if(f.ink.mat==dust)continue;
     f.p=world(f.p);f.q=world(f.q);f.r=world(f.r);
     f.n=root.dir(f.n);f.l=root.dir(f.l);f.k=root.dir(f.k);
   }
 }
 void lake(){
   for(int z=-9;z<=4;z++)for(int i=-8;i<=8;i++){
     V p={i*20.f,0,z*20.f};
     quad(p,p+X*20,p+X*20+Z*20,p+Z*20,salt);
   }
   // Eroded shore and distant stacked ridges.
   for(int j=0;j<5;j++){
     V a,b;
     for(int i=-116;i<=116;i++){
       float x=i*2.4f;
       float z=-63.f-20.f*j+8.3f*noise(x*.021f,j*76.f);
       float h=(.59f+1.82f*j)*(noise(x*.021f,j*76.f)*1.66f+.87f+noise(x*.081f,j*3.11f)*.59f);
       h=max(1.3f,h)+2.11f*randf(i,j);
       V p={x,h,z},q={x-.91f,0,z+5.72f};
       if(i>-116)quad(a,p,q,b,slate*(.68f+.055f*j));
       a=p;b=q;
     }
   }
   for(int i=0;i<218;i++){
     float x=signedf(99,i)*59.f,z=signedf(19,i)*49.f;
     if(fabsf(z)<12.f||(x>6.f&&x<19.f&&z>8.f&&z<25.f))continue;
     V p={x,.01f,z};
     float d=randf(i,431);
     for(int j=0;j<4;j++){
       float h=(.15f+.63f*sq(d))*(.32f+randf(j,i));
       V a=p+xz(j*1.841f)*(.47f*d);
       V t=a+Y*h+X*(signedf(j,i)*.31f);
       tube(a-Y*.12f,t,.24f*d,.049f,white,5,true,false);
     }
   }
 }
 void build(float u){
   t=u;sec=t*6.f;
   float x=speed*(sec-3);
   walker(1,x,0,0);
   walker(.526f,13.42f+(sec-5.84f)*speed*.526f,-51.f,.278f);
   walker(.364f,-16.f+(sec-5.84f)*speed*.364f,-47.f,.719f);
   lake();
   float slide=ease(-.18f,.957f,t),crane=ease(.202f,.86f,t),rush=ease(.034f,1.038f,t);
   V eye={x+mix(-24.17f,4.87f,slide),mix(3.78f,1.24f,crane),mix(65.3f,12.8f,rush)};
   V aim={x+mix(.36f,5.17f,slide),mix(14.81f,2.51f,crane),0};
   float impact=sec-5.075f;
   float shake=impact>0?expf(-7.4f*impact)*sinf(42*impact):0;
   eye.y+=shake*.149f;
   cam.look(eye,aim,57.2f+11.91f*rush,-.022f+.051f*crane+shake*.007f);
 }
 V plume(V ray,V c,float depth)const{
   if(control||ray.y>.49f)return c;
   float opacity=0;
   for(const auto& v:puffs){
     const float age=v.age;
     if(v.k<.81f)continue;
     V a=v.p+V(-1.08f*age,.33f+age*.32f,0);
     V u=a-cam.b.p;
     float dist=dot(u,ray);
     if(dist<-1.f||dist>depth+4.8f)continue;
     float w=2.25f+age*3.68f,h=.58f+age*1.86f;
     V q=ray*dist-u;
     float rr=sq(q.x/w)+sq(q.y/h)+sq(q.z/(w*.71f));
     if(rr>1.79f)continue;
     float swell=noise(q.x*1.173f+age*.782f+v.seed,q.y*1.51f+q.z*.146f-age*.42f);
     swell+=.46f*noise(q.x*3.13f+q.z*.311f+age*2,q.y*3.38f-age*1.11f);
     float t=1.f-ease(.21f,1.41f,rr+.47f*swell);
     t*=ease(0,.106f,age)*ease(1.41f,.286f,age)*ease(-w,0,depth-dist);
     opacity+=t*.94f;
   }
   return mix(c,V(.867f,.728f,.586f),sat(opacity));
 }
 V sky(V ray)const{
   float r=len(ray-sunRay);
   V field=mix(V(.996f,.909f,.761f),V(.696f,.663f,.609f),ease(.051f,.687f,ray.y));
   float striae=noise(ray.x*8.f-.41f*sec,ray.y*136.f);
   float vein=noise(ray.x*1.466f-.112f*sec,ray.y*39.f);
   float disk=ease(.139f,.136f,r+.0011f*striae);
   V c=mix(field,sunset+V(.051f,.069f,.014f)*(.5f+.5f*vein),disk);
   float wind=ease(.27f,.83f,vein+.254f*striae)*ease(.44f,.057f,ray.y);
   c=mix(c,ivory,wind*.47f);
   if(!control)c*=1.f+.023f*vein+.016f*striae;
   return plume(ray,c,600.f);
 }
 float fissure(float x,float z,float d)const{
   if(d>51)return 0;
   float X=x*.692f,Z=z*.692f;
   int ix=floorf(X),iz=floorf(Z);
   float a=10,b=10;
   for(int j=-1;j<=1;j++)for(int k=-1;k<=1;k++){
     int u=ix+j,v=iz+k;
     float f=sq(X-u-.5f-.37f*signedf(u,v))+sq(Z-v-.5f-.37f*signedf(u+49,v));
     if(f<a){b=a;a=f;}else b=min(b,f);
   }
   float width=.013f+.0017f*d;
   return ((1-ease(width*.19f,width,b-a))*.35f-.171f*ease(width,width*1.62f,b-a)*ease(width*3.63f,width*1.73f,b-a))*ease(48,12,d);
 }
 V surface(const Pixel&a,const Raster&r)const{
   V p=a.p,n=a.n;
   int m=a.ink.mat%100,tag=a.ink.mat/100;
   V local=tag?attachment[tag-1].inv(p):p;
   float key=a.l*sat(a.nd);
   float grazing=1-a.nv;
   V c;
   if(m==pan){
     float u=p.x+noise(p.x*.381f,p.z*.744f)*.098f;
     float v=p.z+noise(p.x*.53f,p.z*.628f)*.104f;
     float cracks=control?0.f:fissure(u,v,a.d);
     float track=0;
     if(fabsf(fabsf(p.z)-8.84f)<1.52f){
        for(int k=p.z>0?0:3;k<(p.z>0?3:6);k++){
           V q=p-impressions[k];
           if(q.x>2.5f||q.x<-35.f)continue;
           float m=(fract(q.x/stride+.5f)-.5f)*stride;
           float h=max(fabsf(m)*.52f,fabsf(q.z));
           float line=.12f+.099f*cosf(m*15.06f);
           track=max(track,ease(1.28f,.92f,h)*line);
        }
     }
     float tone=.56f+.39f*a.l-.071f*noise(u*.267f,v*.419f)-.026f*noise(u*1.43f,v*2.67f);
     c=mix(V(.176f,.146f,.166f),V(.991f,.897f,.742f),sat((tone-.19f)*1.22f));
     c*=1.f-cracks-.34f*a.ao-track;
   }else if(m==silk){
     c=scarlet.color*(.76f+.34f*sat(.61f+n.y*.39f)+.07f*sinf(local.x*4.6f+local.z*7.7f));
   }else{
     float value=lum(a.ink.color),fill=.49f+.3f*n.y-.22f*n.x;
     float surface=control?0.f:(.39f*local.x+.71f*local.z);
     float q=local.y+.113f*local.x-.147f*local.z;
     float grain=0,cut=0;
     if(!control){
       float vein=noise(surface*.873f,q*1.116f);
       float grainX=surface*5.31f+vein*.59f;
       float grainY=q*11.47f+vein*3.77f;
       float track=noise(grainX,grainY);
       float fine=noise(grainX*3.1f,grainY*3.31f)*ease(51,9,a.d);
       grain=.072f*track+.066f*vein+.081f*fine;
       float line=fract(q*2.66f+.451f*vein+.087f*track);
       cut=(1.f-ease(.019f,.101f,line))*.12f;
     }
     float tone=value*(.311f+.739f*fill+key*.68f+.31f*sq(grazing));
     tone+=grain*(.49f+.53f*value)-cut;
     tone*=1-.61f*a.ao;
     if(!control){
       // Narrow ribs on the high side catch skylight. The adjoining lip stays dark.
       float bands=fract(5.8f*tone);
       tone+=.064f*(ease(.27f,.83f,bands)-bands);
       float scale=a.d/r.focal;
       int step=std::clamp(int(1.12f*r.w/1024),1,4);
       if(min({a.x,a.y,r.w-1-a.x,r.h-1-a.y})>step){
          auto rim=[&](int offset){
             float inv=r.z[a.i+offset];
             return sat((1-a.d*inv)/(max(.00001f,inv*scale*step))*.134f-.369f);
          };
          tone+=.23f*rim(-step*r.w-step)-.21f*rim(step*r.w+step);
       }
     }
     c=mix(V(.072f,.067f,.106f),ivory,sat((tone-.077f)*1.27f));
     if(m==clay)c=mix(c,c*V(1.f,.54f,.41f),.72f);
     if(m==ore)c+=V(.079f,.06f,.036f)*sq(sq(grazing));
   }
   float fog=.236f*ease(13,86,a.d)+.74f*ease(69,198,a.d);
   c=mix(c,V(.989f,.871f,.726f),fog);
   return plume(a.ray,c,a.d/dot(a.ray,cam.b.z));
 }
};
inline Frame render(int w,int h,float t,int frame){
 Engine e;e.build(t);
 Sun sun{e.sunRay,{speed*(e.sec-3),8.1f,0},72,1600,.009f};
 Frame f=develop(e,e.cam,sun,w,h,2,e);
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
    auto &c=f.at(i,j);
    float vignette=sq((i-w*.5f)/w)+.65f*sq((j-h*.5f)/h);
    c*=1.f-.27f*vignette;
    float tooth=.024f*signedf(i,j)+.007f*signedf(i+frame*89,j);
    c=(c-.5f)*1.038f+.5f+tooth;
 }
 return f;
}
}
