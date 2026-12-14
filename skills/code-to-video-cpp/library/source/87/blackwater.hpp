#pragma once
// Orthographic macro. The same stand of cypress is reflected in the tear layer,
// nictitating membrane and the creek. Positive z is towards the camera.
struct Blackwater : Study {
 Frame bank,iris,skin,lid;
 const float scale=300;
 float dive,t,veil,drift;
 M look;
 V sun=unit(V(-.68f,.53f,.39f)), key=unit(V(-.73f,.84f,.37f));
 Blackwater(int w,int h):Study(w,h),bank(1600,512),iris(960,960),skin(1512,912),lid(1512,912){
    stand();stroma();armor();
 }
 // Surface colour on a cylindrical panorama in azimuth and vertical cosine.
 void stand(){
  for(int j=0;j<bank.h;j++)for(int i=0;i<bank.w;i++){
    float x=i*TAU/bank.w-PI,y=(j-256)/256.f,d=sq((x+1.02f)*1.9f)+sq((y-.35f)*3.1f);
    float fog=fbm(x*7,y*24,4);
    V col=mix(rgb(0x7fb9c4),rgb(0xe1fcff),1-ss(0,.9f,y+.07f*fog));
    col=mix(col,rgb(0xffc875)*1.55f,expf(-d)*.92f);
    col*=1+.11f*fog;
    col=mix(rgb(0x143233),col,ss(.02f,.055f,y-.08f*fog-.12f*noise(11*x,2)-.10f));
    if(y<0)col=rgb(0x224943)*(.35f+.5f*ss(-.4f,.05f,y)+.1f*fog);
    bank(i,j)=col;
  }
  RNG g{71};
  auto line=[&](float x,float y,float X,float Y,float a,float b,V c){
    int n=max(1,int(hypotf(X-x,Y-y)*1.25f));
    for(int k=0;k<=n;k++){
      float u=k/float(n),xx=mix(x,X,u),yy=mix(y,Y,u),rr=mix(a,b,u);
      for(int j=max(0,int(yy-rr-1));j<=min(bank.h-1,int(yy+rr+1));j++)
       for(int i=int(xx-rr-1);i<=int(xx+rr+1);i++){
        V &p=bank((i+bank.w)%bank.w,j);p=mix(p,c,ss(rr+.7f,rr-.7f,sqrt(sq(i-xx)+sq(j-yy))));
       }
    }
  };
  for(int layer=0;layer<2;layer++)for(int k=0;k<(layer?24:44);k++){
    float x=(k+g.r())*bank.w/(layer?24.f:44.f),y=251.f,l=g.span(100,340),s=g.s()*10,sz=g.span(1,5)*(layer?2:1);
    V col=(layer?rgb(0x061617):rgb(0x274044))*g.span(.49f,1.23f);
    for(int j=0;j<10;j++){
      float a=x+s+g.s()*4,b=y+l*.1f;
      line(x,y,a,b,sz*(1.2f-j*.09f),sz*(1-j*.09f),col);
      if(j>=2){
       float dx=g.s()*45,dy=g.span(6,39);
       line(a,b,a+dx,b+dy,sz*.38f,.55f,col);
       for(int m=0;m<23;m++){
        float ax=a+dx*g.span(.55f,1.3f)+g.s()*17,ay=b+dy*g.span(.62f,1.2f)+g.s()*12;
        line(ax,ay,ax+g.s()*4,ay+g.s()*4,g.span(.3f,4),.3f,col*g.span(.8f,1.3f));
       }
      }
      x=a;y=b;
    }
  }
  bank.blur(1);
 }
 V sky(V d)const{
   float h=atan2f(d.x,d.z)/TAU+.5f;
   V c=bank.sample(frac(h+drift)*bank.w,(1+d.y)*256);
   float sp=max(0.f,dot(d,sun));
   return c+V(1,.94f,.76f)*(5*p256(sp)+13*p256(p8(sp)));
 }
 void stroma(){
  for(int j=0;j<iris.h;j++)for(int i=0;i<iris.w;i++){
    float x=(i-480)*.0019f,y=(j-480)*.0019f,r=sqrt(x*x+y*y),a=atan2f(y,x);
    float grain=fbm(x*111,y*111,3);
    float k=fbm(x*8+2,y*8,3);
    float u=sin(37*a+12*r)*.009f+noise(x*20,y*20)*.018f;
    float f=fbm(cos(a)*116+7*r+u*105,sin(a)*116+17*r,3);
    float streak=noise(cos(a)*56+r*4,sin(a)*56+u*25);
    float lace=ss(.16f,.72f,fbm(x*18,y*21,4)+.52f*f+.24f*streak);
    V col=mix(rgb(0xa36321),rgb(0xffde74),clip(.53f+.41f*k+.18f*streak+.14f*f+.12f*grain));
    col=mix(col,rgb(0x5d6123),ss(.43f,.71f,r+.08f*k)*.8f);
    col*=1+.24f*f+.18f*streak+.15f*grain-.54f*lace;
    col*=1-.29f*ss(.65f,.15f,r)*ss(.13f,.08f,abs(x));
    float edge=r+.012f*k+.006f*f+.003f*grain;
    col=mix(col,rgb(0x1c160a),ss(.57f,.645f,edge));
    col+=V(.31f,.24f,.12f)*bell(.014f,edge-.577f);
    iris(i,j)=col;
  }
 }
 // A non-circular opening varying around the orbit, in eye radii.
 float opening(float x,float y)const{
   y+=.055f*x;
   float a=atan2f(y,x),c=cos(a),s=sin(a);
   float rad=1/sqrt(sq(c/.815f)+sq(s/(y>0?.528f:.477f))+.58f*abs(s*c));
   return rad*(1+.033f*sin(a*3-.6f)+.021f*sin(a*7+.2f)+.006f*sin(a*21));
 }
 void armor(){
  Frame mat(skin.w,skin.h);
  for(int j=0;j<skin.h;j++)for(int i=0;i<skin.w;i++){
    float x=(i-skin.w/2)/scale,y=(j-skin.h/2)/scale;
    float r=sqrt(x*x+y*y),e=opening(x,y),d=r-e;
    if(d<-.022f){lid(i,j)=V(sqrt(.91f-r*r),d,0);continue;}
    float a=atan2f(y,x),q=fbm(x*4,y*4,4),p=fbm(x*29,y*29,3),grain=noise(x*144,y*141);
    float cr=d+.019f*p*ss(.04f,.36f,d);
    float vx=6.5f*x+q*.42f+p*.08f+.38f*sin(4*a),vy=7*y+.52f*noise(x*6,y*3)+p*.07f+1.65f*(d-x*.45f);
    Cell plate=cell(vx,vy),pore=cell(vx*3.1f,vy*3.2f);
    float texture=ss(.045f,.19f,d);
    float ring=bell(.20f,d-.135f);
    float seam=ss(.01f,.18f,plate.edge+p*.042f),nub=bell(.28f,plate.d);
    float dot=ss(.12f,.025f,pore.d)*ss(.47f,.86f,pore.id);
    float scratch=sin(cr*120+q*2.75f)*.5f+.5f;
    float depth=(.017f*seam+.009f*nub+.018f*plate.id+.0035f*ss(0,.25f,pore.edge)-.0045f*dot)*texture;
    float wrinkle=(.006f*scratch+.009f*sin(a*67+q+cr*18))*(1-texture*.8f)*ss(0,.095f,d);
    float z=sqrt(.91f-e*e)+.055f+.086f*bell(.061f,d-.055f)+.14f*ring-.059f*bell(.088f,d-.303f);
    z+=.125f*sin(a)*ss(.13f,.52f,d)+.095f*bell(.46f,d-.58f)-.28f*d-.10f*d*d;
    z+=.09f*q*texture+depth+wrinkle+(.0046f*p+.0013f*grain)*ss(.008f,.08f,d);
    float w=.22f+.40f*q+.12f*p+.15f*grain+.18f*nub+.17f*plate.id+.15f*sin(a);
    V color=mix(rgb(0x172821),rgb(0x879157),clip(w));
    color*=1-.33f*texture*(1-seam)-.73f*dot;
    color=mix(color,rgb(0x47391e)*(.64f+.35f*q+.23f*scratch),ss(.105f,.045f,d));
    color=mix(color,rgb(0x0c0d0c),ss(.05f,.012f,d));
    float bead=0;
    Cell beadpos=cell(x*6.2f+334,y*6.2f);
    if(beadpos.id>.84f && d>.17f){
      float edge=beadpos.d/(.08f+sq((beadpos.id-.84f)/.16f)*.18f);
      bead=ss(1,.91f,edge);z+=sqrt(max(0.f,1-edge*edge))*.014f*bead;
    }
    mat(i,j)=color;lid(i,j)={z,d,bead};
  }
  for(int j=0;j<skin.h;j++)for(int i=0;i<skin.w;i++){
    V q=lid(i,j);if(q.y<-.015f)continue;
    float x=(i-skin.w/2)/scale,y=(j-skin.h/2)/scale;
    float a=lid.at(i-1,j).x-lid.at(i+1,j).x,b=lid.at(i,j-1).x-lid.at(i,j+1).x;
    V n=unit(V(a,b,2.46f/scale)),refl=reflect(-Z,n);
    float aoshade=0,shad=0;
    for(int r:{4,12,24,44,70}){
      float h=(lid.at(i-r,j).x+lid.at(i+r,j).x+lid.at(i,j+r).x+lid.at(i,j-r).x)*.25f-q.x;
      aoshade+=clip(h*scale/r,0,.5f);
      shad=max(shad,(lid.at(i-r,j+r).x-q.x)*scale/r);
    }
    float illum=ss(1.55f,.36f,shad)*.91f+.09f;
    float nl=clip(dot(n,key));
    float skyglow=ss(-.4f,.94f,refl.y);
    V l=V(.32f,.42f,.41f)+V(1.38f,1.22f,.78f)*nl*illum;
    float spec=clip(dot(key,refl));
    V c=l*mat(i,j)+V(.26f,.46f,.54f)*skyglow*(.3f+.55f*p4(1-n.z));
    c+=V(1,.91f,.73f)*(p16(spec)*.52f+p128(spec)*1.6f)*illum;
    if(q.y<.05f||q.z>.01f) c+=sky(refl)*(.23f+.38f*p4(1-n.z))*(q.z+ss(.054f,.008f,q.y));
    c*=expf(-1.22f*aoshade)*(.66f+.47f*ss(-.55f,.74f,y));
    skin(i,j)=c;
  }
  Frame softSkin=skin;softSkin.blur(2,2);
  Frame far=softSkin;far.blur(5,2);
  for(int i=0;i<skin.w*skin.h;i++){
    float z=lid.px[i].x,d=lid.px[i].y;
    float coc=abs(.82f-z)+.21f*d;
    skin.px[i]=mix(mix(skin.px[i],softSkin.px[i],ss(.24f,.61f,coc)*.89f),far.px[i],ss(.55f,1.25f,coc));
  }
 }
 V eye(float x,float y,float gap)const{
   float z=sqrt(max(.001f,.91f-x*x-y*y));
   V p{x,y,z},n=unit(p);
   V ray=look.inv(refract(-Z,n,.749f)),surf=look.inv(p);
   V disk=surf+ray*((.505f-surf.z)/ray.z);
   disk+=ray*(.042f*norm2(disk));
   float u=disk.x,v=disk.y;
   V col=iris.sample(u/.0019f+480,v/.0019f+480);
   float pupil=abs(u+.021f*v)-(.104f+.024f*ss(.21f,.42f,t)-.036f*ss(.53f,.64f,t))*powf(clip(1-sq(v/.402f)),.64f);
   pupil=max(pupil,abs(v)-.403f);
   col*=1-.45f*ss(.042f,.0f,pupil+.015f*noise(u*120,v*95));
   col=mix(rgb(0x04060b),col,ss(-.003f,.006f,pupil));
   float shade=ss(.61f,.17f,y-.18f*x)*ss(0,.19f,gap);
   col*=V(1.10f,1,.84f)*(.27f+shade*.86f);
   float rim=x+.92f-veil*1.97f-.34f*y*y-.108f*y;
   float film=ss(.006f,-.006f,rim);
   if(!control&&rim<.023f){
     float stria=fbm((x-1.97f*veil+y*.35f)*29,y*5,4);
     V milk=mix(V(.38f,.52f,.54f),V(.91f,.97f,.83f),clip(.46f+.14f*stria+.29f*n.y-.19f*x));
     milk*=.68f+.35f*shade;
     col=mix(col,milk,film*clip(.82f+.06f*stria));
     col+=V(.56f,.58f,.51f)*bell(.011f,rim);
     V m=unit(n+V(-.13f*bell(.064f,rim),.04f*stria,.037f));
     col+=sky(reflect(-Z,m))*(film*.14f);
   }
   V ref=reflect(-Z,unit(n+V(.009f*sin(y*8+t*5),.027f*sin(t*4+x*2),0)));
   float f=.185f+.66f*p4(1-n.z);
   V scene=sky(ref);
   col+=scene*f*(.56f+.92f*ss(-.12f,.14f,ref.y));
   col*=.54f+.46f*ss(0,.044f,gap);
   col+=scene*bell(.011f,gap-.007f)*.38f;
   return col;
 }
 void draw(int fi)override{
  t=fi/143.f;
  drift=.012f*sin(t*6)+t*.021f;
  dive=ss(.595f,.989f,t);
  veil=ss(.315f,.393f,t)*ss(.524f,.431f,t)+ss(.657f,.741f,t);
  look=ry(.175f-.28f*ss(.168f,.202f,t)+.153f*ss(.491f,.518f,t)+.027f*sin(t*7))*rx(-.056f+.078f*ss(.172f,.24f,t));
  float width=4.27f-.52f*soft(t),px=width/W,x0=-width*.5f-.246f+.23f*soft(t),y0=.108f+.5f*H*px+.035f*cos(6*t);
  float wl=-.282f-.33f*ss(0,.274f,t)+.065f*sin(t*9)+1.18f*dive;
  Frame frame(W,H),direct(W,H);
  vector<float> surface(W);
  for(int i=0;i<W;i++){
    float x=x0+px*i;
    surface[i]=wl+.023f*sin(4*x-11*t)+.018f*sin(x*8+t*7)+.006f*fbm(x*9,t*5,3);
  }
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
    float x=x0+px*i,y=y0-px*j;
    float u=skin.w/2+x*scale,v=skin.h/2+y*scale;
    V geom=lid.sample(u,v);
    float rim=y-surface[i]-.074f*(geom.x-.64f);
    if(rim<-.16f)continue;
    V c=skin.sample(u,v);
    if(geom.y<px){
       V light=eye(x,y,-geom.y);
       c=mix(c,light,ss(px*.55f,-px*.55f,geom.y));
    }
    direct(i,j)=c;
  }
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
    float x=x0+px*i,y=y0-px*j;
    float z=lid.sample(skin.w/2+x*scale,skin.h/2+y*scale).x;
    float d=surface[i]+.074f*(z-.64f)-y;
    V c=direct(i,j);
    if(d>-.023f){
      float wave=.55f*noise(x*1.94f-d*2+t*3,d*15+t*5)+.28f*noise(x*4.3f+t*5,d*31-t*11);
      wave+=.31f*sin(d*34+x*3+t*13+noise(x*1.65f,d*3+t*3)*3);
      float ripple=wave*ss(0,.13f,d);
      float span=d*(1.83f+.51f*ripple)+ripple*.116f;
      float xx=i+(.012f*wave+ripple*d*.18f)/px,yy=j-span/px;
      V reflected=direct.sample(xx,yy);
      V env=sky(unit(V(x*.49f+.22f*wave,.23f+.62f*wave,1)));
      V w=reflected*V(.57f,.67f,.67f)*ss(1.27f,.13f,d)*ss(-15,7,yy)+V(.008f,.048f,.055f);
      w+=env*(.035f+ss(-.35f,.72f,ripple)*(.18f+.83f*ss(.11f,.74f,d)));
      w+=V(.44f,.79f,.79f)*p4(clip((ripple-.29f)*1.48f));
      float gleam=.13f+.8f*vnoise(x*5+t*6,.4f+wave);
      w+=V(.52f,.85f,.95f)*bell(.009f,d-.007f)*gleam;
      w*=.56f+.44f*ss(.006f,.052f,d);
      c=mix(c,w,ss(-.012f,.004f,d));
      c+=V(.63f,.80f,.83f)*bell(.0038f,d+.008f)*gleam;
    }
    frame(i,j)=c;
  }
  Frame softFrame=frame;softFrame.blur(max(1,W/330),2);
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   float d=surface[i]-y0+j*px;
   frame(i,j)=mix(frame(i,j),softFrame(i,j),(.46f*ss(.02f,.18f,d)+.51f*ss(.22f,.98f,d)));
  }
  finish(frame,.145f,.94f,.019f,.63f,1.07f);
  frame.write();
 }
};
