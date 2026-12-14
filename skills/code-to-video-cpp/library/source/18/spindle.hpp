#pragma once
// A single optically thin specimen. Each ray stores integrated path delay and
// the optical densities of two stains. Pinhole defocus is applied to each
// inclusion before interference, not to the final colour.
namespace spindle {
struct Slide{
 int w,h;
 F t,pix,cs,sn,dx,dy,d,r,soft,tug,uncoil,go,split;
 Image opt,body;
 Slide(int w,int h,F t):w(w),h(h),t(t),opt(w,h),body(w,h){
  pix=h/(2.423f+.275f*S(.219f,-.021f,t)+.507f*S(.25f,.85f,t));
  F a=.391f-.23f*t+.041f*sinf(t*7);
  cs=cosf(a);sn=sinf(a);dx=.085f*sinf(4*t+.66f);dy=.049f*cosf(4*t);
  tug=S(.137f,.565f,t);uncoil=S(.558f,.904f,t);
  go=release(t,.679f,.989f,.071f);
  d=.052f+.56f*S(-.045f,.675f,t)+.25f*S(.315f,.799f,t)+.473f*go;
  soft=.088f-.079f*S(.47f,.78f,t);
  r=.837f+.153f*(1-S(0,.667f,t));
  split=S(.716f,.78f,t);
 }
 V screen(V q)const{
  return {(q.x*cs-q.y*sn+dx)*pix+.5f*w-.5f,(-q.x*sn-q.y*cs-dy)*pix+.5f*h-.5f,q.z};
 }
 V point(F x,F y)const{
  x=(x+.5f-w*.5f)/pix-dx;y=-(y+.5f-h*.5f)/pix-dy;
  return {x*cs+y*sn,y*cs-x*sn,0};
 }
 F radius2(F x)const{
  F s=sqrtf(sq(2*d*x)+sq(soft));
  F base=r*r-d*d-x*x+s;
  F ripple=.028f*pulse(t,.789f,.084f)*sinf(12*abs(x)-27*t);
  F ridge=.035f*pulse(abs(x),.16f,.11f)*pulse(t,.625f,.17f);
  return base*(1+ripple+ridge);
 }
 F bend(F x)const{return .038f*sinf(x*(2.45f-.92f*t)+t*5.1f)+.078f*x*go;}
 F radius(F x)const{return sqrtf(max(0.f,radius2(x)));}
 void bead(V q,F rad,V ink,F blur=0){
  V sc=screen(q);
  F coc=blur+.012f*abs(q.z-.047f)*abs(q.z-.047f);
  F R2=sq(rad*pix)+sq(coc*pix)+.49f,R=sqrtf(R2);
  F inv=1/R2;
  ink*=sq(rad*pix)*inv;
  int i0=max(0,int(ceilf(sc.x-R))),i1=min(w-1,int(floorf(sc.x+R)));
  int j0=max(0,int(ceilf(sc.y-R))),j1=min(h-1,int(floorf(sc.y+R)));
  for(int j=j0;j<=j1;j++){
   F row=1-sq(j-sc.y)*inv;
   for(int i=i0;i<=i1;i++){
    F chord=row-sq(i-sc.x)*inv;
    if(chord>0)opt.at(i,j)+=ink*(sqrtf(chord)*min(1.f,chord*4));
   }
  }
 }
 template<class Fn>void fibre(int n,Fn f,F rad,V ink,F blur=0){
  V p=f(0.f);
  for(int i=1;i<=n;i++){
   V q=f(F(i)/n);
   F length=len(q-p);int steps=max(1,int(ceilf(length*1.41f/rad)));
   F ds=length/steps;
   for(int j=0;j<steps;j++)bead(mix(p,q,(j+.5f)/steps),rad,ink*(ds/(rad*1.57f)),blur);
   p=q;
  }
 }
 void flesh(){
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   V q=point(x,y);F u=q.x;
   if(abs(u)>d+r+.07f)continue;
   F v=q.y-bend(u);
   F area=radius2(u);if(area<-.04f)continue;
   F deform=.009f*nois(u*7+2*t,v*7)+.0038f*nois(u*34-2*t,v*34)+.0018f*nois(u*76,v*76+t*2)+.017f*sin(6*u+3*v+7*t)*sin(5*v-5*t);
   F chord=area-sq(v)-deform*S(0,.25f,area);
   if(chord<=0)continue;
   F z=sqrtf(chord);
   F wall=z-sqrtf(max(0.f,chord-.042f));
   F cortex=z-sqrtf(max(0.f,chord-.136f));
   F grit=.007f*nois(59*u+3*t,42*v+t)+.004f*nois(130*u+t,131*v);
   F beat=.12f*pulse(u,0,.062f)*pulse(t,.629f,.144f)*S(0,.25f,z);
   opt.at(x,y)=V(z*.865f+wall*.91f+beat+grit,0,cortex*.36f+wall*.71f);
   body.at(x,y)=V(z,wall,cortex);
  }
 }
 void neighbours(){
  RNG r{89735};
  for(int i=0;i<12;i++){
   int k=i/2;F s=i%2==0?-1:1;
   V p=V(-3.48f+1.47f*k+r.b()*.13f,s*(1.935f+.17f*r.b()),1.46f+r()*.67f);
   if(i==0||i==1)p=V(i==0?-3.03f:3.13f,i==0?.38f:-.55f,1.43f);
   F rot=.16f-.2f*t;
   p=turn(p,Z,-rot)+V(.082f*sinf(2.3f*t+k),s*.014f*cosf(3*t+k),0);
   F R=.68f+r()*.22f;
   bead(p,R,V(.24f,.024f,.071f),.08f);
   for(int j=0;j<380;j++){
    V d=r.dir();
    F sz=.004f+.02f*r();
    bead(p+d*R*.99f,sz,V(.129f,.018f,.031f),.012f);
    if(j%2)bead(p+d*(.85f*r()*R),sz,V(.097f,.026f,.012f),.021f);
   }
  }
  for(int i=0;i<5200;i++){
   F z=r.span(-1.5,1.5),phase=r()*6;
   V p=V(r.span(-4,4)+.071f*t,r.span(-2.6,2.6)+.04f*sinf(phase+2*t),z);
   F sz=.005f+.019f*pow8(r());
   bead(p,sz,V(.068f,.009f,.021f)*r(),.002f);
  }
 }
 void contents(){
  // Sample equal volumes of each deformed half. Parcel indices survive the pinch.
  array<F,385> cdf{};
  for(int i=1;i<=384;i++)cdf[i]=cdf[i-1]+max(0.f,radius2((i-.5f)*(d+r)/384));
  RNG rand{88881};
  for(int i=0;i<12100;i++){
   F s=i%2?1:-1;
   F p=rand()*cdf.back();
   int j=clamp(int(lower_bound(cdf.begin(),cdf.end(),p)-cdf.begin()),1,384);
   F x=s*(d+r)/384*(j-1+(p-cdf[j-1])/max(.00001f,cdf[j]-cdf[j-1]));
   F a=rand()*twopi+s*(.73f*t+.33f*t*cosf(x*2.4f)+.29f*split);
   F R=radius(x);
   F f=rand();
   F rr=R*(i<3800?.978f:sqrtf(f)*.957f);
   V q=V(x,bend(x)+rr*cosf(a),rr*sinf(a));
   F size=.0038f+.014f*pow4(rand()),u=rand();
   V col=mix(V(.029f,0,.014f),V(.076f,.021f,.054f),u);
   if(i%37==1){
    size*=2.05f;col=V(.078f,.064f,.111f);
    if(i%5==1)col=V(.107f,.17f,.018f);
   }
   if(i%89==2){
    size=rand()*.048f+.023f;
    col=V(-.087f,-.008f,.037f);
   }
   bead(q,size,col);
  }
 }
 void bridge(){
  if(t<.657f||t>.926f)return;
  F stretch=S(.719f,.806f,t),heal=S(.797f,.873f,t);
  F rad=.056f-.03f*stretch;
  // As the tether narrows, concentrate the stain in its midbody. It
  // rides the two recoiling tips after the last link gives way.
  F knot=stretch*(1-heal);
  F half=max(.032f,d-r+.028f);
  F weight=S(.657f,.702f,t)*S(.922f,.856f,t);
  for(F s:{-1.f,1.f}){
   auto cord=[&](F u){
    F x=s*half*mix(1.f,heal,u);
    F bendY=bend(x)+.036f*sinf(u*pi*.5f)*stretch*(1-heal)+s*.023f*sinf(pi*u)*stretch*(1-heal);
    return V(x,bendY,0);
   };
   fibre(27,cord,rad,V(.221f+.067f*knot,.048f,.37f+.114f*knot)*weight);
   for(int i=0;i<6;i++){
    F a=i*twopi/6;
    fibre(19,[&](F u){
     F phi=a+u*2.4f;
     return cord(u)+V(0,cosf(phi),sinf(phi))*(rad*.75f);
    },.005f,V(.031f,.009f,.128f)*weight);
   }
   bead(cord(1),rad*(1.18f+.26f*knot),V(.17f+.12f*knot,.13f+.078f*knot,.295f+.157f*knot)*weight);
  }
 }
 void spindles(){
  RNG g{67292};
  F bind=S(-.15,.239,t),fade=1-S(.455f,.748f,t);
  for(int sign:{-1,1}){
   F s=sign; g.seed=64283+974*sign;
   F pole=(.646f+.395f*S(.041f,.48f,t)+.31f*S(.41f,.79f,t)+.44f*go);
   V A=V(s*pole,bend(s*pole),-.016f+.081f*s);
   F x=.031f+.33f*tug+.423f*uncoil+.54f*go+.052f*pulse(t,.39f,.065f);
   V center=V(s*x,bend(s*x),.02f);
   F roll=s*(.55f*t+.62f*uncoil+.32f*go);
   if(fade>0){
    for(int i=0;i<62;i++){
     V v=g.dir();
     F l=g.span(.089f,.217f);
     fibre(4,[&](F u){return A+v*(l*u)+V(0,.008f*sin(u*5+2*t),0);},.0035f,V(.055f,0,.19f)*fade);
    }
    bead(A,.048f,V(.176f,0,.96f)*fade);
   }
   for(int i=0;i<12;i++){
    F a=i*2.4f+roll,rho=sqrtf((i+.34f)/12)*.525f;
    V k=V(0,cosf(a),sinf(a)),perp=cross(X,k);
    V P=center+k*(rho*(1-.46f*uncoil))+X*(s*(.054f+.07f*tug)*sinf(i*3.54f)*(.18f+.82f*tug));
    F bendA=i*1.84f+.73f*sin(5*t+i)+1.1f*uncoil;
    V tangent=perp*cosf(bendA)+k*sinf(bendA);
    if(fade>0)for(int j=0;j<5;j++){
     F y=g.b(),z=g.b(),b=.105f+g.b()*.047f;
     V arc=k*b+perp*(.071f*y)+Z*(.029f*z);
     F reach=min(1.f,bind*1.05f+.23f*g());
     fibre(32,[&](F u){
      u*=reach;
      V q=mix(A,P,u)+arc*sinf(pi*u);
      q+=k*(.004f*sinf(10*u+5*t+i)*sinf(pi*u));
      return q;
     },.0045f,V(.022f,0,.212f)*fade);
    }
    auto arm=[&](F u){
     F v=2*u-1,r=abs(v);
     F pull=.126f*pulse(t,.41f,.178f);
     V q=P+tangent*(v*(.147f-.054f*uncoil));
     q+=X*(s*(r*r*(.068f-.054f*tug)-pull*r+.037f*sin(5*v+i)*r));
     q+=perp*(.028f*sinf(5*v+i)*v);
     q+=k*(.029f*cosf(3*v+i+3*t)*v);
     return q;
    };
    F radius=.025f+.006f*sin(3*i);
    F collapse=1-.77f*S(.738f,.961f,t);
    fibre(24,arm,radius,V(.063f,.83f,.014f)*collapse);
    for(int j=0;j<23;j++){
     F u=F(j)/22;
     V off=V(.005f*sinf(58*u),.006f*cosf(55*u),.004f*sinf(61*u));
     bead(arm(u)+off,radius*.89f,V(.038f,.147f,.015f)*collapse);
    }
   }
   F a=S(.599,.901,t);
   if(a>0){
    F R=.344f+.044f*a;
    g.seed=253452+sign*1782;
    bead(center,R,V(.311f,.47f,.16f)*a);
    bead(center,R*.917f,V(-.073f,-.114f,-.056f)*a);
    for(int j=0;j<2300;j++){
     V v=turn(g.dir(),X,roll);
     F sz=g.span(.006f,.023f);
     V pos=center+v*(R*g.span(.24f,.92f));
     bead(pos,sz,V(.049f,.081f,.018f)*a);
    }
    for(int j=0;j<3;j++){
     V pos=center+turn(g.dir(),X,roll)*(.13f+g()*.056f);
     bead(pos,.042f+g()*.021f,V(.126f,.74f,.083f)*a);
    }
    for(int i=0;i<880;i++){
     V v=g.dir();
     bead(center+v*(R-.013f*g()),.019f,V(.031f,.043f,.055f)*a);
    }
   }
  }
  if(t<.792f){
   F rad=max(.04f,radius(0));
   for(int i=0;i<5;i++){
    F phase=i*twopi/5;
    F pin=pulse(t,.645f,.103f)*S(.773f,.716f,t);
    fibre(144,[&](F u){
     F a=u*twopi+3*t;return V((i-2)*.015f+.004f*sinf(a*3),bend(0)+rad*.99f*cosf(a),rad*.99f*sinf(a));
    },.006f,V(.017f,.084f,.034f)*pin);
   }
  }
 }
 Image image(int aa){
  neighbours();flesh();contents();spindles();bridge();
  Image out(w,h);F d=clamp(pix*.0046f,1.f,3.2f);
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   V o=opt.at(x,y);
   F u=x/F(w)-.5f,v=y/F(h)-.5f;
   F glow=1-.42f*(u*u+v*v);
   F base=nois(u*6+2,v*5+6)+.44f*nois(u*29,v*20)+.25f*nois(x*.29f,y*.28f);
   V c=V(243,235,205)*glow+V(5,4,7)*base;
   V b=body.at(x,y);
   c+=V(-38,3,29)*b.x+V(-53,-56,-32)*b.z;
   V stain=V(.107f,1.15f,.91f)*max(0.f,o.y)+V(1.04f,.49f,.27f)*max(0.f,o.z);
   c=c*V(expf(-stain.x),expf(-stain.y),expf(-stain.z));
   if(!control){
    F phase=opt.sample(x+d,y-d).x-opt.sample(x-d,y+d).x;
    F relief=tanhf(6.42f*phase);
    c+=V(68,64,69)*relief+V(-23,-17,-12)*sq(relief);
    c+=V(39,-14,-47)*sinf(phase*15)*min(1.f,2*abs(relief));
    c+=V(-49,-37,-2)*pow4(relief);
   }
   out.at(x,y)=c;
  }
  Image img=out.down(aa);
  for(int i=0;i<img.w*img.h;i++){
   img.rgb[i]=filmic(img.rgb[i],229.f,255.f)+W*(rnd(i+993366)*1.39f+rnd(i+int(4326779*t))*1.03f);
  }
  return img;
 }
};
Image shoot(int w,int h,int frame){
 int aa=2;
 Slide m(w*aa,h*aa,frame/143.f);
 return m.image(aa);
}
}
