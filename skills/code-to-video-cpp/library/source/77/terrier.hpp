#pragma once
namespace Terrier {
enum {HAIR=1,COAT,SKIN,NOSE,IRIS,GUM,TOOTH,EDGE};
constexpr float radius=.192f;
const Ink cream(0xffe2ae,COAT),ginger(0xcd6022,COAT),brown(0x522821,COAT),
          velvet(0x2a1619,SKIN),lip(0x23141c,SKIN),black(0x231a21,NOSE);
struct Portrait:Stage {
 // Roots and comb direction stay on each ellipsoid even through a head tilt.
 void coat(Basis b,V dim,Ink ink,int hairs,int seed,bool blaze=false){
   int m=blaze?72:40,n=blaze?41:23;
   auto marks=[&](V q){
    V c=ink.color;
    if(blaze){
     float n=noise(7*q.x,6*q.y)*.042f;
     float w=.169f+.3f*ease(.16f,-.516f,q.y)+n;
     if(q.x<-.24f+n&&q.y<.39f-q.x*.251f+n&&q.y>-.419f+n)c=rgb(0x642b19);
     if(fabsf(q.x)<w||q.y<-.676f+n)c=cream.color;
    }
    return c;
   };
   auto p=[&](float u,float v){return xz(u*tau)*cosf(v)+Y*sinf(v);};
   auto nn=[&](V q){return unit(b.dir({q.x/dim.x,q.y/dim.y,q.z/dim.z}));};
   for(int i=0;i<m;i++)for(int j=0;j<n;j++){
    V q=p(float(i)/m,pi*(float(j)/n-.5f)),r=p((i+1.f)/m,pi*(float(j)/n-.5f)),
      h=p((i+1.f)/m,pi*((j+1.f)/n-.5f)),g=p(float(i)/m,pi*((j+1.f)/n-.5f));
    squad(b.at(q*dim),b.at(r*dim),b.at(h*dim),b.at(g*dim),nn(q),nn(r),nn(h),nn(g),Ink(marks(.25f*(q+r+h+g)),COAT));
   }
   for(int j=0;j<hairs;j++){
    int k=j*11+seed;
    float v=randf(k),u=randf(k+1);
    V q=p(u*.61f-.055f,asinf(v*2-1)),c=marks(q);
    V root=b.at(q*dim),normal=nn(q),down=b.dir({q.x*.57f+signedf(k+3)*.31f,-.66f+q.y*.42f,.15f+.21f*signedf(k+4)});
    V strand=unit(down-normal*dot(normal,down)),across=unit(cross(normal,strand));
    float d=(.029f+.089f*randf(k+2))*(blaze?1:.675f),w=(blaze?.0043f:.0048f)*(.5f+randf(k+8));
    V toe=root+strand*d+normal*(.019f+.01f*signedf(k+6));
    root+=normal*.003f;
    stri(root-across*w,root+across*w,toe,normal,normal,normal+.3f*strand,Ink(c*(1+.246f*signedf(k+7)),HAIR));
   }
 }
 void eye(Basis h,int j,float blink){
   Basis b=h.shift({j*.339f,.139f,.581f});
   bulb(b,{0,0,-.027f},{.234f,.211f,.191f},velvet,38,29);
   bulb(b,O,V(radius),Ink(0xfcdfa1,IRIS),52,38);
   for(int s:{-1,1}){
    auto lid=[&](float u,float v){
      float a=pi*(u-.5f),t=s*mix((s==1?1.05f:1.117f)*(1-blink),1.916f,v);
      return b.at(V(sinf(a),cosf(a)*sinf(t),cosf(a)*cosf(t))*(radius+.004f+v*.029f+.003f*blink));
    };
    grid(36,10,lid,Ink(mix(rgb(s==1?0x401e16:0x301819),rgb(0x8c391b),blink),SKIN));
    wire(38,8,[&](float u){return lid(u,.003f);},.011f,lip,Z);
    wire(38,6,[&](float u){return lid(u,.026f);},.003f,Ink(0x743c27,NOSE),Z);
   }
   coat(b.shift({j*.016f,.219f,-.044f}).roll(.147f*j),{.238f,.074f,.069f},j==1?cream:ginger,525,241+j);
 }
 void pose(Basis h,float f){
   coat(h,{.81f,.792f,.672f},ginger,23600,4900,true);
   float blink=ease(125.f,128.f,f)*(1-ease(128.f,133.f,f));
   for(int j:{-1,1}){
    Basis ear=h.shift({.789f*j,.166f,-.115f}).roll(j*(.244f+.094f*sinf(.134f*f)));
    coat(ear,{.319f,.618f,.268f},j>0?brown:ginger,2100,j+183);
    eye(h,j,blink);
   }
   coat(h.shift({0,-.782f,-.157f}),{.548f,.572f,.512f},cream,1480,764);
   coat(h.shift({0,-1.29f,-.19f}),{.85f,.544f,.612f},ginger,3500,1894);
   Basis b=h.shift({0,-.817f,-.081f});
   turn(b,{{.54f,-.109f},{.58f,-.087f},{.589f,.074f},{.558f,.095f}},Ink(0xe92d18,GUM),49);
   for(int j:{-1,1})hoop(b.at(0,.062f*j),X,Z,.591f,.008f,Ink(0xffaf26,GUM),48);
   hoop(b.at(0,-.083f,.606f),X,Y,.071f,.021f,Ink(0xffcd65,GUM));
   bulb(b,{0,-.16f,.642f},{.118f,.134f,.018f},Ink(0xf8b324,GUM));
   bulb(h,{0,-.389f,.573f},{.388f,.296f,.201f},lip,29,23);
   Basis tongue=h.shift({0,-.563f-.031f*sinf(f*.397f),.734f}).pitch(.17f);
   bulb(tongue,O,{.161f,.236f,.066f},{0xdb6866,GUM},30,15);
   wire(24,5,[&](float u){return tongue.at(0,-.215f*cosf(u*1.82f),.066f*sinf(u*1.82f));},.006f,{0xb3424f,GUM});
   for(int j:{-1,1}){
    coat(h.shift({.165f*j,-.236f,.685f}).roll(.157f*j),{.273f,.228f,.218f},cream,1250,j+628);
    for(int i=0;i<5;i++){
     V p=h.at((.17f+i*.023f)*j,-.207f-.033f*i,.896f-.006f*i);
     ball(p,V(.012f),{0x783a23,SKIN},9,7);
     V e=h.at(j*(.48f+i*.044f),-.16f-.069f*i,.99f);
     tube(p,e,.003f,.0005f,{0xb87647,HAIR},4);
    }
   }
   // Tapered, wet, pebbled nose leather with separate nares.
   grid(44,32,[&](float u,float v){
    float a=tau*u,g=pi*(v-.5f),x=.235f*cosf(g)*cosf(a),y=.137f*sinf(g);
    return h.at(x*(1+2.16f*y),y-.139f,.897f+.135f*cosf(g)*sinf(a));
   },black,true);
   for(int j:{-1,1}){
    Basis q=h.shift({.11f*j,-.131f,1.017f}).roll(.317f*j);
    bulb(q,O,{.057f,.037f,.012f},{0x0c090e,SKIN});
   }
   wire(11,6,[&](float u){return h.at(0,-.25f-u*.13f,.919f-.061f*u);},.009f,lip);
 }
 V gaze;
 V sky(V r){return mix(rgb(0x175d6b),rgb(0x91cebf),sat(r.y+1.f));}
 V surface(Pixel a,const Raster& z){
   V p=a.p,n=a.n,c=a.ink.color,r=reflect(a.ray,n);
   float l=sat(.29f+.711f*a.nd)*(.76f+.24f*a.l),v=1-a.nv,occ=1-a.ao;
   if(a.ink.mat==IRIS){
    float x=n.x-gaze.x,y=n.y-gaze.y,k=mag(x,y),theta=atan2f(y,x);
    float lines=noise(61*theta,9*k)+.5f*noise(117*theta,17*k);
    c=mix(rgb(0x361713),rgb(0xe39837),sat(.472f-.83f*y+.18f*lines+.114f*sinf(theta*57)));
    c=mix(c,rgb(0x100d12),ease(.624f,.694f,k));
    c=mix(c,rgb(0xf7bc7e),ease(.762f,.858f,k)*.47f);
    float hole=ease(.43f,.454f,k);
    c=mix(rgb(0x080815),c,hole);
    c*=.776f+.239f*a.l-.157f*ease(.26f,.931f,n.y);
    // The studio windows on the curved cornea move independently of the pupil.
    c+=V(.121,.222,.311)*ease(.19f,.92f,r.y)+V(.56f,.41f,.286f)*p8(v);
    float box=pulse(r.x+.443f,.212f,.044f)*pulse(r.y-.37f,.223f,.029f)*ease(.1f,.433f,r.z);
    float bars=1-.64f*pulse(r.x+.472f,.017f,.014f)-.426f*pulse(r.y-.38f,.018f,.013f);
    c+=V(.933,1.12,1.18)*box*bars;
    c+=V(1.6f,1.28f,.914f)*normPow(dot(r,unit({.28f,.31f,1})),206);
    c+=V(.29,.352,.42)*pulse(r.y+.704f,.017f,.013f)*sat(.39f+r.x);
    return c;
   }
   if(a.ink.mat==SKIN||a.ink.mat==NOSE){
     c*=V(.624,.53,.48)+V(l*.451f);
     c*=1+.11f*nr(p*142);
     if(a.ink.mat==NOSE)c=c*(1+.144f*nr(p*237))+.224f*gloss(r)+V(.371f*normPow(dot(z.light.z,r),12));
   }else{
     c*=V(.556f,.474f,.457f)+V(.72,.661,.532)*l;
     c+=V(.96f,.667f,.323f)*(.31f*p4(v)+.126f*sat(n.y));
     c*=.98f+.061f*nr(p*127);
   }
   return c*occ;
 }
};
Frame see(int w,float f){
 Portrait p;p.spans=true;
 float approach=ease(102.f,123.f,f),tilt=.239f*ease(89.f,106.f,f)-.343f*ease(106.f,129.f,f);
 Basis h=Basis{}.roll(tilt).yaw(-.166f*approach);
 p.pose(h,f);
 p.gaze={-.133f+.237f*ease(97.f,102.f,f)-.32f*ease(115.f,118.f,f)+.158f*ease(134.f,138.f,f),-.177f+.306f*ease(103.f,112.f,f),1};
 V aim=mix(V(.024f,.004f,.331f),h.at(.306f,.146f,.648f),approach);
 Camera cam;cam.look(aim+V(0,0,3.82f),aim,33.7f-25.84f*approach);
 Sun sun={unit({-.6f,.8f,1}),O,2.94f,740,.0009f};
 return expose(p,cam,sun,w,w,p,2,.017f);
}
}
