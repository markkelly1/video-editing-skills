#pragma once
namespace night {
struct Chalet{
 float x,w,h;
 int row,floors;
 unsigned col;
};
const Chalet homes[]={
 {-7.87f,1.11f,.56f,2,2,0xe6a35a},{-6.34f,1.28f,.54f,2,2,0xab423a},{-4.74f,1.31f,.61f,2,2,0x508c9a},{-3.17f,1.28f,.55f,2,3,0xd5714c},{-1.42f,1.49f,.53f,2,2,0xeab47c},{.37f,1.42f,.59f,2,2,0x359998},{2.8f,1.18f,.57f,2,2,0xd78b5e},{4.43f,1.1f,.55f,2,2,0xf2c483},{6.23f,1.46f,.51f,2,3,0xb63c46},{7.84f,1.33f,.54f,2,2,0x18858a},
 {-7.61f,1.54f,.62f,1,3,0x31999b},{-5.58f,1.44f,.59f,1,2,0xd95443},{-3.74f,1.41f,.61f,1,3,0xfbc878},{-1.92f,1.37f,.58f,1,2,0x42969b},{-.031f,1.44f,.60f,1,3,0xd95844},{2.03f,1.124f,.615f,1,3,0xf5c387},{3.95f,1.55f,.56f,1,3,0x329293},{5.87f,1.52f,.593f,1,2,0xf1a154},{7.62f,1.37f,.54f,1,3,0xbe3e42},
 {-7.77f,1.51f,.57f,0,2,0xf6be75},{-5.84f,1.36f,.544f,0,1,0xb23343},{-4.04f,1.42f,.58f,0,2,0x277686},{-2.08f,1.51f,.555f,0,1,0xf69b4b},{-.44f,1.22f,.575f,0,2,0xffcc91},{1.14f,1.31f,.587f,0,1,0x2e9592},{3.4f,1.37f,.594f,0,2,0xce3d3d},{5.12f,1.28f,.56f,0,1,0xf7c179},{6.89f,1.43f,.593f,0,2,0x2f878d},{8.23f,.76f,.615f,0,1,0xb94a43},
};
void casement(Stage& d,F mid,int half,int n,float w,float h,V dye,V timber,int seed,bool base,bool side,float lit,float open,bool hero){
 int sign=half?1:-1;
 float bay=w/n;
 for(int i=0;i<n;i++){
    bool door=base&&!side&&i==n/2;
    float x=(i+.5f-n*.5f)*bay;
    F c=mid.shift(x,0);
    float a=min(.14f,bay*(door?.293f:.224f)), b=h*(door&&half==0?.97f:door?.71f:.542f);
    float panel=bay*.5f-a;
    for(int j:{-1,1}){
       patch(d,c.shift(j*(a+panel*.5f),h*.5f*sign),panel+.0005f,h,dye);
       patch(d,c.shift(j*(a+.012f),b*.5f*sign,.005f),.031f,b+.009f,timber);
       quad(d,EDGE,c.at(j*a,0),c.at(j*a,b*sign),c.at(j*a,b*sign,-.027f),c.at(j*a,0,-.027f),ivory);
       if(hero&&!door&&panel>.087f&&!side){
          float ww=panel*.62f;
          F shutter=c.shift(j*(a+.027f),0,.011f).turn(ry(-j*(.14f+.39f*open)));
          patch(d,shutter.shift(.5f*j*ww,b*sign*.5f),ww,b,timber*.96f);
          patch(d,shutter.shift(.5f*j*ww,b*sign*.71f,.004f),ww,.013f,ivory);
       }
    }
    patch(d,c.shift(0,(h+b)*sign*.5f),2*a+.002f,h-b,dye);
    patch(d,c.shift(0,(b+.01f)*sign,.009f),2*a+.062f,.028f,timber);
    float day=(rnd(i*774+seed)>.115f||door?1:.19f);
    V bulb=mix(amber,fire,.35f+.49f*rnd(i+seed*45))*(.86f+.09f*half);
    V hue=mix(rgb(0x26314b),bulb,lit*day);
    if(door&&!half)hue=timber;
    patch(d,c.shift(0,b*sign*.5f,-.013f),2*a+.01f,b+.012f,hue,door&&!half?PAPER:LAMP);
    patch(d,c.shift(0,b*sign*.5f,.002f),.013f,b+.004f,timber);
    if(!half&&hero){
       box(d,c.shift(0,-b-.016f,.031f),2*a+.078f,.027f,.08f,ivory);
       if(door)disk(d,c.shift(a*.53f,-.047f,.017f),.018f,shine,8,FOIL);
    }
    if(half){
      d.lampion(c.at(0,0,.082f),V{1.21f,.417f,.086f}*(day*lit),side?.32f:.422f);
      if(hero&&!side){
        line(d,c.shift(0,0,.008f),-a-.029f,b+.018f,0,b+.065f,.02f,timber);
        line(d,c.shift(0,0,.008f),a+.029f,b+.018f,0,b+.065f,.02f,timber);
      }
    }
 }
 if(!control){
   patch(d,mid.shift(0,sign*.009f,.007f),w,.0175f,timber);
   for(int k:{-1,1})patch(d,mid.shift(k*(w*.5f-.025f),h*.5f*sign,.011f),.048f,h,timber);
   if(!half)trim(d,mid.at(-w*.5f,0,.012f),mid.at(w*.5f,0,.012f),.0045f,ivory);
 }
}
float wall(Stage& d,F t,float w,float depth,float H,float theta,V dye,V timber,int seed,bool base,float lit,bool hero,bool tower=false){
 // Opposing pairs of cut sheets fold inwards and meet at the exact height of the next storey.
 float h=H*sinf(theta),g=.5f*H*cosf(theta);
 if(control){H=h;g=0;theta=.5f*pi;}
 for(int j=0;j<4;j++){
    F face=t.turn(ry(pi*.5f*j));
    bool side=j%2;
    float W=side?depth:w,D=side?w:depth;
    F peak=face.shift(0,h*.5f,D*.5f-g);
    for(int half:{0,1}){
      F flap=peak.turn(rx((half?1:-1)*(pi*.5f-theta)));
      int sign=half?1:-1;
      V stock=dye*(j==0?1.f:j==2?.69f:.82f);
      if(!tower&&(j!=2)&&(hero||!side)){
          int n=side?(depth<.95f?1:2):w<.85f?1:w<1.18f?2:3;
          casement(d,flap,half,n,W,H*.5f,stock,timber,seed+j*73,base,side,lit,sinf(theta),hero);
      }else{
         patch(d,flap.shift(0,sign*H*.25f),W,H*.5f,stock);
         if(side&&j!=2&&!tower){
           for(int k:{-1,1})patch(d,flap.shift(k*.19f,sign*.073f,.005f),.114f,.126f,mix(ink,filament,lit),LAMP);
         }
      }
      if(!control)for(int k:{-1,1})trim(d,flap.at(k*W*.5f,0,.004f),flap.at(k*W*.5f,sign*H*.5f,.004f),.0075f);
    }
 }
 return h;
}
void balcony(Stage& d,F t,float w,float open,V timber){
 float depth=.21f;
 F q=t.shift(0,0,depth*.5f);
 top(d,q,w,.033f,depth,timber,.008f);
 F b=t.shift(0,.005f,depth-.018f).turn(rx(-1.48f*(1-open)));
 box(d,b.shift(0,.151f),w,.035f,.043f,ivory);
 int n=int(w/.135f);
 for(int j=0;j<=n;j++){
    float x=(j/(float)n-.5f)*(w-.04f);
    patch(d,b.shift(x,.078f),.063f,.145f,timber);
    patch(d,b.shift(x,.071f,.004f).turn(rz(pi*.25f)),.043f,.043f,shine,FOIL);
 }
}
void roof(Stage& d,F t,float w,float D,float H,float open,int seed,V dye,V timber,bool hero,float lit){
 // Two stiff slates. As the gable cards hinge up the eaves draw in at fixed slope length.
 float a=.035f+open*1.52f;
 float y=H*sinf(a),l=sqrtf(sq(.5f*w)+sq(H)),run=phys(l,y);
 for(int side:{-1,1}){
   F g=t.turn(ry(side<0?pi:0)).shift(0,0,.5f*D).turn(rx(a-pi*.5f));
   tri(d,PAPER,g.at(-.5f*w,0),g.at(.5f*w,0),g.at(0,H),dye);
   if(side>0){
     for(int j:{-1,1}){
       line(d,g.shift(0,0,.011f),0,H,j*.5f*w,0,.046f,timber);
       line(d,g.shift(0,0,.013f),j*.2f*w,0,j*.2f*w,.56f*H,.028f,timber);
     }
     float r=min(.124f,.19f*H);
     F p=g.shift(0,H*.387f,.017f);
     disk(d,p,r+.026f,timber,16);
     disk(d,p.shift(0,0,.002f),r,mix(ink,fire,lit),16,LAMP);
     patch(d,p.shift(0,0,.004f),.015f,2*r,timber);
     patch(d,p.shift(0,0,.006f),2*r,.017f,timber);
     d.lampion(p.at(0,0,.074f),V{.78f,.27f,.057f}*lit,.424f);
     if(hero){
       star(d,g.shift(0,H*.708f,.014f),.069f,6,shine,.56f,.23f);
       for(int k:{-1,1})star(d,g.shift(k*.31f*w,H*.128f,.016f),.053f,4,shine);
     }
   }
   F sl=t.shift(0,y).turn(rz(-side*atan2f(y,run)));
   float L=l+.115f;
   F r=sl.shift(side*.5f*L,0);
   top(d,r,L,.052f,D+.261f,timber,.013f);
   top(d,r.shift(0,.045f,.005f),L-.028f,.047f,D+.22f,rgb(0xb8cfdb),.024f,snow);
   if(hero){
     for(int j=0;j<6;j++){
       float x=(j/5.f-.5f)*(L-.11f);
       V p=r.at(x,.005f,D*.5f+.136f);
       tri(d,PAPER,p-X*.038f,p+X*.038f,p-Y*.067f,ivory);
       patch(d,r.shift(x,.071f,0).turn(rx(-pi*.5f)),.017f,D+.227f,rgb(0xd7dfde));
     }
   }
 }
 if(hero){
   float h=.35f*open;
   F c=t.shift(-.21f*w,y*.61f,-.19f*D);
   if(h>.008f){
     top(d,c.shift(0,.5f*h),.155f,h,.18f,brick,.018f);
     top(d,c.shift(0,h),.21f,.055f,.22f,timber,.024f);
   }
 }
}
void clockface(Stage& d,F q,float slow,float lit){
 q=q.turn(rx(1.47f*(1-slow)));
 F t=q.shift(0,.402f,.043f);
 disc(d,t,.348f,.036f,burg,32,PAPER,ink);
 d.ring(FOIL,t.at(0,0,.037f),t.r,.31f,.023f,brass,40,6);
 disk(d,t.shift(0,0,.041f),.284f,mix(wheat,frost,lit),36,LAMP);
 for(int k=0;k<12;k++){
   F x=t.shift(0,0,.05f).turn(rz(k*pi/6));
   patch(d,x.shift(0,.232f),k%3==0?.026f:.017f,k%3==0?.059f:.041f,ink);
 }
 float a=1.04f*(1-rise(d.frame,94,21));
 for(int j=0;j<2;j++){
   F p=t.shift(0,0,.058f+j*.005f).turn(rz(j?.018f:a));
   float r=j?.145f:.203f;
   patch(d,p.shift(0,r*.41f),j?.037f:.021f,r*1.17f,ink);
 }
 disk(d,t.shift(0,0,.078f),.031f,brick,12);
 d.lampion(t.at(0,0,.142f),V{1,.496f,.18f}*lit,.7f);
}
void steeple(Stage& d,F t,float H,float open){
 float y=H*open,rad=.609f;
 for(int i=0;i<8;i++){
   auto pt=[&](int k,float u,float h){
      float a=(k+.5f)*tau/8;
      return t.at(cosf(a)*u*rad,h*y,sinf(a)*u*rad);};
   V a=pt(i,1,.0f),b=pt(i+1,1,.0f),c=pt(i,.59f,.162f),e=pt(i+1,.59f,.162f),p=pt(i,0,1);
   quad(d,PAPER,a,b,e,c,marine);
   tri(d,PAPER,c,e,p,i%2?marine:spruce);
   trim(d,a,b,.027f);
   trim(d,a,c,.012f,shine);
   trim(d,c,p,.014f,shine);
 }
 F fin=t.shift(0,y);
 float sparkle=bell((d.frame-117)/3.7f);
 d.bar(FOIL,fin.p,fin.at(0,.185f*open),.015f,shine,7);
 star(d,fin.shift(0,.251f*open).turn(ry(.285f)),.158f*open*(1+.44f*sparkle),6,fire*(1+sparkle*.31f),.45f,.41f,LAMP);
 d.lampion(fin.at(0,.18f),V{1,.45f,.087f}*open,.51f);
}
void town(Stage& d,float f){
 int k=-1;
 for(auto o:homes){
   ++k;
   int seed=k*67+237,row=o.row;bool hero=row<2,tower=(o.x==2.03f);
   float z=row==0?-1.353f+.069f*bipolar(seed):row==1?-2.94f:-4.275f;
   float x=o.x;
   float y=paperHeight(z)+.014f+(row==0?0:tier(f,row,roundf(x/1.94f)*1.94f));
   float D=row==0?.874f:row==1?1.01f:.884f;
   V dye=rgb(o.col);
   V timber=(k%3==0)?rgb(0x6f3230):k%3==1?deep:burg;
   float begin=21+(x+8.8f)*2.66f+6.5f*(2-row)+3*bipolar(seed+5)+(tower?6:0);
   F t={{x,y,z},ry(bipolar(seed+62)*(tower?.0f:.083f))};
   top(d,t.shift(0,-.014f),o.w+.049f,.037f,D+.065f,timber,.008f,ivory);
   for(int j=0;j<o.floors;j++){
     float start=begin+j*8.3f;
     float open=rise(f,start,21);
     float theta=.056f+1.457f*open;
     float lit=s(start+8,start+15,f);
     float h=wall(d,t,o.w,D,o.h,theta,dye*(1-.04f*j),timber,seed+j*17+(tower?1228:0),!j,lit,hero);
     if(hero&&!tower&&j==1)balcony(d,t.shift(0,.036f,D*.5f),o.w*.93f,open,timber);
     t=t.shift(0,h+.027f);
     top(d,t.shift(0,-.0135f),o.w+.064f,.034f,D+.061f,timber,.009f);
   }
   float moment=begin+o.floors*8.3f;
   float release=rise(f,moment,22),lit=s(moment+8,moment+17,f);
   if(!tower){
     float h=.46f*o.w*(.92f+.148f*rnd(seed+15));
     roof(d,t,o.w,D,h,release,seed,dye*.985f,timber,hero,lit);
   }else{
      top(d,t,o.w+.18f,.064f,D+.22f,burg,.023f);
      t=t.shift(0,.038f);
      float h=wall(d,t,.91f,.91f,.825f,.042f+1.525f*release,ivory,brick,912,false,lit,true,true);
      for(int j:{0,1,-1})clockface(d,t.turn(ry(j*pi*.5f)).shift(0,0,.459f),release,lit);
      t=t.shift(0,h+.017f);
      top(d,t,1.14f,.057f,1.14f,burg,.017f,shine);
      steeple(d,t.shift(0,.039f),.941f,rise(f,moment+11,22));
   }
 }
 for(int i=0;i<19;i++){
    float x=-7.72f+i*.875f,z=-3.58f+.08f*bipolar(i+961);
    float y=paperHeight(z)+tier(f,1,roundf(x/1.94f)*1.94f);
    fir(d,{{x,y,z}},1.51f+.66f*rnd(i+599),rise(f,26+2.5f*(x+8),24),i+833);
 }
 int j=0;
 for(float x:{-6.81f,-4.986f,-3.025f,-1.215f,.276f,2.12f,2.46f,4.221f,5.975f,7.71f}){
   float z=-1.091f-.72f*rnd(411+j);
   float H=1.16f+.59f*rnd(715+j);
   fir(d,{{x,paperHeight(z),z}},H,rise(f,36+2.61f*(x+8),25),j+12,j%2==0);
   j++;
 }
}
}
