// 03d. All boxes are made around a hollow C-flute section. The gatehouse
// merlons belong to the animal and to the castle at different times.
#pragma once
namespace Parcel {
constexpr int KRAFT=41,TEMPERA=42,SCORE=43,TAPE=44,CORE=45,PIN=46,OVAL=47,FLAG=48,SKY=49;
const Mat brown(0xba7951,KRAFT),kraft(0xdca36a,KRAFT),pulp(0xf3c483,KRAFT),fluting(0xdb9954,CORE),shade(0x4b261e,CORE);
const Mat cedar(0xa25e37,KRAFT),gold(0xfdb940,TEMPERA),ochre(0xd57827,TEMPERA),rust(0xc93f20,TEMPERA);
const Mat leaf(0x74a83f,TEMPERA),moss(0x95bb45,TEMPERA),green(0x3b804a,TEMPERA),dark(0x1a5436,TEMPERA);
const Mat tongue(0xed4e52,TEMPERA),cheek(0xe87837,TEMPERA),black(0x130e23,GLASS),iris(0xfff5cc,OVAL);
const Mat pin(0xb4501f,BRASS),button(0xdda145,BRASS),bone(0xffe7ad,KRAFT),cord(0xf9c587,SCORE);
void flute(Workshop&A,V a,V b,V nz,F thick,V interior){
 if(control){
    A.face(a-nz*thick,b-nz*thick,b+nz*thick,a+nz*thick,kraft);return;
 }
 // Liners, recessed backing and folded core have separate visibility.
 V x=unit(b-a),d=unit(interior-x*dot(interior,x))*(thick*1.16f);
 F rr=thick*.764f;
 for(int sign:{-1,1})A.face(a+nz*(sign*thick),b+nz*(sign*thick),b+nz*(sign*rr),a+nz*(sign*rr),pulp);
 A.face(a-nz*rr+d,b-nz*rr+d,b+nz*rr+d,a+nz*rr+d,shade);
 int count=max(1,int(roundf(len(b-a)/(thick*2.37f))));
 V prev=a-nz*rr,tan=x*.006f;
 for(int j=1;j<=count*4;j++){
    F f=F(j)/(count*4);
    V q=mix(a,b,f)-nz*((j%2==0?j%4==0?1:-1:0)*rr);
    V n=unit(cross(q-prev,d));
    A.face(prev,q,q+d,prev+d,fluting);
    V off=n*(thick*.106f);
    A.face(prev-off,q-off,q+off,prev+off,pulp);
    prev=q;
 }
}
void panel(Workshop&A,V a,V b,V c,V d,V out,F t,Mat front,Mat back,int mask=15){
 V n=unit(out),ctr=(a+b+c+d)*.25f,off=n*t;
 F x=len(b-a),y=len(d-a);
 A.face(a+off,b+off,c+off,d+off,front);
 A.face(a-off,b-off,c-off,d-off,back);
 V corners[]={a,b,c,d,a};
 for(int i=0;i<4;i++){
    V u=corners[i],v=corners[i+1];
    if(mask&(1<<i))flute(A,u,v,n,t,ctr-u);
    else A.face(u+off,v+off,v-off,u-off,cedar);
 }
}
void board(Workshop&A,V c,V x,V y,F t,Mat front,Mat back=kraft,int mask=15){
 panel(A,c-x-y,c+x-y,c+x+y,c-x+y,cross(x,y),t,front,back,mask);
}
void brad(Workshop&A,V c,V n,F radius,Mat color=button){
 n=unit(n);V x=perp(n),y=cross(n,x);
 A.rod(c,c+n*(.34f*radius),radius,radius*.93f,color,9);
 A.ell(c+n*(.32f*radius),x*(radius*.92f),y*(radius*.92f),n*(radius*.25f),color,10,5);
 A.block(c+n*(.58f*radius),x*(radius*.52f),y*(radius*.09f),n*(radius*.028f),cedar);
}
struct Ring{
 F y,z,w,d;
};
template<int N=12> array<V,N> contour(Basis b,Ring r){
 array<V,N> q{};
 for(int i=0;i<N;i++){
   F angle=tau*(i+.5f)/N;
   q[i]=b.p(sinf(angle)*r.w,r.y,r.z+cosf(angle)*r.d);
 }
 return q;
}
template<int N=12> void shape(Workshop&A,Basis b,Ring bottom,Ring top,Mat wall,Mat cap,Mat base,bool corr=false){
 auto a=contour<N>(b,bottom),c=contour<N>(b,top);
 V p=b.p(0,bottom.y,bottom.z),q=b.p(0,top.y,top.z);
 for(int i=0;i<N;i++){
    int j=(i+1)%N;
    A.face(a[i],a[j],c[j],c[i],wall);
    A.triangle(a[i],a[j],p,base);A.triangle(c[i],c[j],q,cap);
    if(corr)flute(A,c[i],c[j],b.y,.053f,q-c[i]);
 }
}
void garland(Workshop&A,int sign,F t){
 V root(sign*3.65f,4.03f,-.27f);F wave=t*14+sign*.71f;
 A.rod(root,root+Y*1.55f,.041f,.032f,cedar,11);
 A.ball(root+Y*1.56f,.088f,button,12);
 auto p=[&](F u,F v){
    return root+V(sign*(.034f+1.10f*u),1.49f-.57f*v-.079f*sinf(4*u+wave)*u+.084f*abs(v-.5f)*u,.14f*sinf(5.2f*u-wave));
 };
 A.grid(15,4,[&](F u,F v){return Pt{p(u,v),unit(cross(p(u+.001f,v)-p(u,v),p(u,v+.001f)-p(u,v))),u,v};},Mat(0xba3517,FLAG));
 for(int i=0;i<12;i++)for(F v:{.086f,.88f})A.rod(p(i/12.f,v),p((i+1)/12.f,v),.012f,.012f,cord,5);

}
void turret(Workshop&A,int sign){
 Basis b={V(3.68f*sign,0,-.42f)};
 A.block(b.p(0,1.78f,0),X*1.16f,Y*1.78f,Z*1.08f,kraft);
 for(int i=0;i<6;i++){
    F y=.31f+i*.553f;
    for(int j=-1;j<3;j++){
       F start=max(-1.13f,-1.15f+j*.912f+(i%2)*.44f);
       F end=min(1.13f,-1.16f+(j+1)*.912f+(i%2)*.44f);
       if(end-start<.1f)continue;
       Mat tint=Mat(mix(rgb(0xbd7e4b),rgb(0xf8bd74),.65f*randf(j+i*10+1342*sign)),KRAFT);
       V p=b.p((start+end)*.5f,y,1.081f);
       A.block(p,X*((end-start)*.487f),Y*.265f,Z*.018f,tint);
    }
 }
 for(int side:{-1,1})for(int k=0;k<2;k++){
   F x=side*.492f, y=1.57f+k*.95f;
   V p=b.p(x,y,1.131f);
   A.block(p,X*.092f,Y*.284f,Z*.009f,Mat(0x3c201a,VELVET));
   A.block(p+Y*.069f,X*.231f,Y*.049f,Z*.013f,Mat(0x3c201a,VELVET));
   board(A,p-Y*.337f+Z*.048f,X*.301f,Z*.141f,.051f,kraft,brown,5);
 }
 for(int side:{-1,1}){
   V p=b.p(1.108f*side,1.66f,1.107f);
   A.block(p,X*.051f,Y*1.65f,Z*.032f,cedar);
   for(int i=0;i<5;i++)brad(A,p+Y*(.70f*i-1.39f)+Z*.053f,Z,.042f);
 }
 for(int k=0;k<3;k++){
   F r=1.22f+.08f*k;
   board(A,b.p(0,3.33f+.131f*k,0),X*r,Z*(r-.052f),.061f,k?kraft:brown,brown,15);
 }
 for(int i=0;i<4;i++){
   V x=ry(X,i*pi*.5f),z=ry(Z,i*pi*.5f);
   V corner=b.c+z*1.226f+Y*3.78f;
   board(A,corner,x*1.29f,Y*.178f,.066f,kraft,brown,4);
   for(int j=-1;j<=1;j++){
     V p=corner+x*(j*.952f)+Y*.367f;
     board(A,p,x*.315f,Y*.211f,.078f,kraft,brown,14);
     brad(A,p+z*.079f,z,.059f,pin);
   }
 }
 garland(A,sign,A.t);
}
F shove(F t){return s(.22f,.486f,t);}
F launch(F t){return s(.21f,.47f,t);}
F opening(F t,int side){
 F u=t+.009f*side,wave=.228f*peak((u-.112f)/.04f)+.052f*peak((u-.038f)/.017f);
 return .022f+wave+1.70f*s(.20f,.464f,u)+.306f*peak((u-.459f)/.071f)-.124f*peak((u-.561f)/.064f)+.077f*peak((u-.681f)/.058f);
}
void halfGate(Workshop&A,int sign){
 F k=opening(A.t,sign);
 V x=V(cosf(k),0,-sign*sinf(k)),z=cross(x,Y);
 Basis b={V(sign*2.50f,0,.316f),x,Y,z};
 F width=2.475f;
 auto boardPiece=[&](F lo,F hi,F y,F h,Mat tint,int mask){
   V p=b.p(-sign*(lo+hi)*.5f,y);
   board(A,p,x*((hi-lo)*.5f),Y*h,.081f,tint,brown,mask);
 };
 boardPiece(0,width,1.01f,.537f,kraft,15);
 boardPiece(0,width,2.658f,.338f,kraft,15);
 boardPiece(0,1.27f,1.936f,.389f,kraft,10);
 boardPiece(2.319f,width,1.936f,.389f,kraft,10);
 for(int i=1;i<=3;i++){
    F a=1.257f+.266f*i;
    boardPiece(a-.044f,a+.044f,1.94f,.401f,brown,0);
 }
 // Overlapping tape and a torn paper seal across the two leaves.
 for(int side:{-1,1}){
   for(int j=0;j<3;j++){
      F h=.69f+1.024f*j;
      if(j==1)h=1.416f;
      V p=b.p(-sign*width*.5f,h,side*.094f);
      board(A,p,x*(width*.5f-.031f),Y*.113f,.031f,j==1?cedar:brown,kraft,4);
      for(int k:{-1,1})brad(A,p+x*(1.076f*k)+z*(side*.031f),z*side,.064f,pin);
   }
   V p=b.p(-sign*.63f,1.86f,side*.086f);
   A.block(p,x*.072f,Y*1.041f,z*.009f,Mat(0xe4b072,TAPE));
   V root=b.p(-sign*.55f,1.975f,side*.152f);
   for(int i=0;i<6;i++){
      V q=root+around(x,Y,i*tau/6)*.267f;
      A.triangle(root,q,root+around(x,Y,(i+1)*tau/6)*.267f,rust);
   }
   brad(A,root,z*side,.096f);
   V brass=b.p(-sign*2.044f,1.012f,side*.157f);
   brad(A,brass,z*side,.116f);
   F sway=.49f*peak((A.t-.45f)/.102f)*sign;
   A.wire([&](F f){return brass+z*(side*.06f)+around(x,Y*cosf(sway)+z*sinf(sway),f*tau)*.147f-Y*.132f;},22,.029f,button,6);
 }
 // The gummed seal stretches across the moving joint, then peels back.
 F released=s(.267f,.335f,A.t);
 F spring=expf(-4.f*max(0.f,A.t-.328f))*sinf(51.f*(A.t-.328f));
 auto seal=[&](F u,F v){
    F free=s(.24f,.82f,u);
    F wave=.327f*free*(.77f+.36f*spring);
    F ragged=.047f*sinf(7*pi*v)*u*u*u;
    V attached=b.p(-sign*(1.947f+.534f*u),1.356f+.273f*(v-.5f),.184f);
    V taut=attached-X*(attached.x*powf(u,4));
    V torn=attached+x*(sign*(wave*.337f+ragged))+z*wave-Y*(free*.142f);
    return mix(taut,torn,released);
 };
 A.grid(11,18,[&](F u,F v){
    V p=seal(u,v),n=unit(cross(seal(u+.001f,v)-seal(u,v),seal(u,v+.001f)-seal(u,v)));
    return Pt{p,n,u,v};
 },Mat(0xf5c878,TAPE));
 for(int j=0;j<13;j++){
    F v=j/13.f,r=(j+1)/13.f;
    V a=seal(1,v),d=seal(1,r);
    A.face(a,d,d+z*.019f,a+z*.019f,bone);
 }
 for(int j=0;j<3;j++){
   V p=b.p(-sign*(.38f+.802f*j),3.177f);
   board(A,p,x*.259f,Y*.19f,.082f,kraft,brown,14);
 }
 for(int j=0;j<3;j++){
   F h=.61f+1.014f*j;
   V p=b.p(0,h);
   A.rod(p-Y*.146f,p+Y*.15f,.116f,.116f,pin,9);
   A.rod(p-Y*.038f,p+Y*.035f,.128f,.128f,button,9);
 }
}
void castle(Workshop&A){
 for(int side:{-1,1}){
   turret(A,side);
   halfGate(A,side);
   // A second row of split boxes recedes into the room.
   for(int i=0;i<5;i++){
      F h=2.84f-.162f*i;
      V p=V(side*(5.60f+1.41f*i),h*.5f,-1.31f-.27f*i);
      A.block(p,X*.683f,Y*(h*.5f),Z*1.22f,brown);
      for(int j:{-1,1})board(A,p+Y*(h*.5f+.156f)+X*(.37f*j)+Z*1.13f,X*.217f,Y*.231f,.078f,kraft,brown,14);
   }
 }
 A.block(V(0,.198f,-.66f),X*2.66f,Y*.20f,Z*1.37f,brown);
 board(A,V(0,.427f,-.62f),X*2.61f,-Z*1.45f,.067f,kraft,brown,15);
 for(int i=-6;i<=6;i++)brad(A,V(i*.374f,.176f,.718f),Z,.058f,button);
 A.block(V(0,1.42f,-4.41f),X*3.55f,Y*1.57f,Z*.137f,Mat(0x543423,KRAFT));
 board(A,V(0,3.032f,-4.42f),X*3.64f,-Z*.412f,.064f,cedar,brown,4);
 for(int j=-4;j<=4;j++){
    V offset=V(j*.81f,3.21f,-4.43f);
    board(A,offset,X*.206f,Y*.156f,.058f,brown,cedar,14);
 }
 for(int j=0;j<11;j++){
   F a=j*pi/10;
   V d=around(X,-Z,a);
   V lat=cross(Y,d);
   V q=V(0,.513f,-.765f)+d*1.036f;
   V w=V(0,.67f+.174f*randf(100+j),-.765f)+d*.874f;
   panel(A,q-lat*.207f,q+lat*.207f,w+lat*.122f,w-lat*.108f,d,.034f,kraft,brown,14);
 }
}
constexpr F toss=.422f,landing=.662f,kick=.698f,second=.798f,tap=.817f,rest=.864f;
Basis head(F t){
 F thrust=shove(t),settle=s(.52f,.94f,t);
 F anticip=peak((t-.15f)/.057f);
 // Hold the cap on the head as the board compresses. Only a recovering
 // head can throw the cap back up. The two impacts get shorter in turn.
 F land=s(landing-.005f,landing+.016f,t)*s(landing+.051f,landing+.016f,t)
       +.37f*s(second-.004f,second+.009f,t)*s(second+.032f,second+.009f,t);
 F rise=1.587f+1.043f*thrust-.18f*anticip-.28f*land+.053f*sinf(t*18)*settle;
 F turn=.083f*sinf(15*t)-.241f*peak((t-.561f)/.097f)+.217f*s(.804f,.946f,t)-.138f*s(.92f,1.f,t);
 F nod=.1f*anticip-.18f*peak((t-.451f)/.097f)+.167f*land+.02f-.128f*s(.77f,.989f,t);
 F roll=.112f*sin(t*20)*peak((t-.44f)/.21f)+.134f*s(.767f,.956f,t);
 V x=ry(rz(X,roll),turn),y=ry(rz(Y,roll),turn),z=ry(Z,turn);
 return {V(.04f*sinf(17*t)-.151f*s(.84f,.993f,t),rise,-1.871f+2.01f*thrust-.177f*settle+.346f*peak((t-.111f)/.032f)),x,y*cosf(nod)+z*sinf(nod),z*cosf(nod)-y*sinf(nod)};
}
Basis crownPose(F t){
 Basis b=head(t);
 b.c=b.p(0,.872f,-.157f);
 // Between contacts the cap has its own ballistic arc and angular momentum.
 for(auto hop:{V(toss,landing,1.205f),V(kick,second,.274f),V(tap,rest,.052f)}){
    if(t<hop.x||t>=hop.y)continue;
    F f=(t-hop.x)/(hop.y-hop.x),height=4*f*(1-f)*hop.z;
    Basis a=head(hop.x),d=head(hop.y);
    b.c=mix(a.p(0,.872f,-.157f),d.p(0,.872f,-.157f),f)+Y*height;
    V y=unit(mix(a.y,d.y,f));V x=unit(mix(a.x,d.x,f));
    x=turn(x,y,height*.62f);
    V z=unit(cross(x,y));x=cross(y,z);
    F angle=height*.19f*cosf(f*4.5f);
    b.x=turn(x,z,angle);b.y=turn(y,z,angle);b.z=z;
 }
 return b;
}
void coronet(Workshop&A){
 Basis b=crownPose(A.t);
 int n=12;
 for(int i=0;i<n;i++){
    F h=pi/n,f=tau*i/n;
    V front=around(b.z,b.x,f),side=around(b.x,-b.z,f);
    F r=1.107f;
    V p=b.c+front*r;
    F width=tan(h)*r+.013f;
    board(A,p+b.y*.20f,side*width,b.y*.202f,.063f,gold,ochre,5);
    if(i%2==0){
      V q=p+b.y*.596f+front*.032f;
      panel(A,p-side*width+b.y*.399f,p+side*width+b.y*.399f,q+side*(width*1.04f)+b.y*.196f,q-side*(width*1.04f)+b.y*.196f,front,.064f,gold,ochre,14);
      V face=q+front*.067f;
      A.face(face-side*.173f,face+b.y*.155f,face+side*.173f,face-b.y*.155f,rust);
      brad(A,face+front*.009f,front,.071f,button);
    }
    V c=p+b.y*.146f+front*.076f;
    A.face(c-side*width-b.y*.063f,c+side*width-b.y*.063f,c+side*width+b.y*.063f,c-side*width+b.y*.063f,rust);
    brad(A,c+front*.013f,front,.051f);
 }
}
void ears(Workshop&A,Basis head,int sign){
 F angle=.142f*sinf(A.t*27)*peak((A.t-.516f)/.22f);
 V x=head.x*sign,y=head.y*cosf(angle)+head.x*(sign*sinf(angle));
 V z=head.z;
 V p=head.p(sign*1.05f,.287f,-.17f);
 // Corrugated cheek fins, with the paper backing visible between battens.
 for(int i=0;i<4;i++){
    F s0=i/4.f,s1=(i+1)/4.f;
    auto edge=[&](F t){
       return p+x*(.692f+.309f*sinf(t*pi))+
              y*(.376f-1.273f*t)-z*(.32f-.307f*t);
    };
    V q=p-y*.26f+z*.19f;
    V f=edge(s0),g=edge(s1),m=mix(f,g,.50f)-x*.184f;
    A.triangle(q,f,m,i==0?moss:green);
    A.triangle(q,g,m,leaf);
    A.rod(q,f,.046f,.012f,kraft,6);
    flute(A,f,m,z,.046f,q-f);flute(A,m,g,z,.046f,q-g);
    if(i==3)A.rod(q,g,.046f,.012f,kraft,6);
 }
 V root=head.p(1.005f*sign,.56f,-.392f);
 V u=root+x*.312f+y*.174f-z*.14f,m=u+x*.283f+y*.301f-z*.31f,tip=m+x*.056f+y*.426f-z*.38f;
 A.rod(root,u,.213f,.236f,brown,8);
 A.rod(u,m,.25f,.163f,bone,8);
 A.rod(m,tip,.165f,.009f,bone,8);
 for(int i=0;i<3;i++){
    F t=i*.324f;
    V k=mix(u,m,t),axis=unit(m-u);
    A.rod(k,k+axis*.036f,.255f-.087f*t,.255f-.087f*t,kraft,8);
 }
}
void optic(Workshop&A,Basis b,int sign){
 F t=A.t;
 F blink=max({peak((t-.16f)/.024f),peak((t-landing-.008f)/.020f),peak((t-second-.004f)/.017f)});
 F look=s(toss+.008f,toss+.077f,t)-s(second-.013f,rest+.026f,t),wide=s(.235f,.441f,t);
 V p=b.p(.574f*sign,.43f,.672f);
 V z=unit(b.z+b.x*(sign*.141f)),x=cross(b.y,z),y=b.y;
 A.rod(p-z*.275f,p+z*.092f,.55f,.516f,dark,12);
 A.rod(p,p+z*.12f,.484f,.465f,kraft,14);
 A.ell(p+z*.088f,x*.416f,y*.432f,z*.278f,iris,30,20);
 // Aim both buttons at the same spinning stud in the front of the crown.
 V target=crownPose(t).p(0,.146f,1.183f)-p;
 V aimCap=unit(target);
 F dx=mix(-sign*.063f,.215f*dot(x,aimCap),look)+.067f*sinf(19*t)*peak((t-.07f)/.065f)+.079f*s(.849f,.986f,t);
 F dy=mix(-.034f,.233f*dot(y,aimCap),look);
 F dz=.276f*sqrtf(max(.1f,1-sq(dx/.417f)-sq(dy/.432f)));
 V pupil=p+x*dx+y*dy+z*(dz+.075f-.042f*blink);
 V aim=unit(z+x*(1.88f*dx)+y*(1.74f*dy));
 V h=unit(cross(y,aim)),v=cross(aim,h);
 A.ell(pupil,h*.226f,v*.245f,aim*.088f,black,28,17);
 A.ell(pupil+aim*.076f-h*.086f+v*.092f,h*.057f,v*.067f,aim*.027f,Mat(0xfffcf1,LAMP,1.13f),12,8);
 A.ball(pupil+aim*.086f+h*.068f,.023f,bone,9);
 // Two independently rolled carton lids slide over the safety-button eyes.
 for(int dir:{-1,1}){
   F half=(dir==1?.69f+.41f*wide+.109f*look:1.16f-.24f*s(.838f,.956f,t))*(1-blink)-.033f;
   F offset=.153f*(1-wide)+.081f*s(.84f,.98f,t);
   auto point=[&](F u,F f){
      F sweep=(u-.5f)*pi;
      F boundary=half+offset*sign*dir*sinf(sweep);
      F theta=dir*mix(boundary,pi*.50f,f);
      V normal=x*sinf(sweep)+(y*sinf(theta)+z*cosf(theta))*cosf(sweep);
      V a=p+z*.093f+x*(.456f*sinf(sweep))+cosf(sweep)*(y*(.461f*sinf(theta))+z*(.456f*cosf(theta)));
      return Pt{a,normal,u,f};
   };
   A.grid(25,8,point,dir==1?leaf:green);
   A.wire([&](F u){return point(u,0).p;},22,.025f,dir==1?dark:moss,5);
 }
 V brow=p+y*(.439f-.105f*blink)+z*.133f;
 V direction=unit(x+y*(sign*(-.37f+.57f*wide-.227f*look)));
 V nv=cross(z,direction);
 board(A,brow,direction*.439f,nv*.074f,.047f,moss,brown,15);
}
void snout(Workshop&A,Basis b){
 F t=A.t;
 shape<10>(A,b,{-.251f,.93f,1.06f,.933f},{.029f,.95f,1.025f,.935f},leaf,moss,dark,true);
 shape<10>(A,b,{.029f,.945f,1.027f,.925f},{.144f,.934f,.855f,.824f},leaf,moss,leaf);
 auto upper=contour<10>(b,{-.218f,.93f,1.067f,.941f});
 V ctr=b.p(0,-.222f,.93f);
 for(int i=0;i<10;i++)flute(A,upper[i],upper[(i+1)%10],b.y,.066f,ctr-upper[i]);
 for(int sign:{-1,1}){
    V n=unit(b.y*.65f+b.z*.84f+b.x*(sign*.147f));
    V x=unit(cross(b.y,n)),y=cross(n,x),p=b.p(.489f*sign,.143f,1.574f);
    A.ell(p,x*.257f,y*.205f,n*.073f,green,15,8);
    A.ell(p+n*.06f,x*.159f,y*.131f,n*.047f,Mat(0x241b1c),15,7);
    A.wire([&](F u){return p+around(x*.215f,y*.161f,u*tau)+n*.061f;},22,.041f,moss,6);
    for(int j=0;j<3;j++){
      V q=b.p(sign*(.811f-.116f*j),-.055f+.036f*(j%2),1.563f+.082f*j);
      A.ball(q,.048f,dark,9);
    }
 }
 F jaw=.151f+.532f*peak((t-.531f)/.106f)+.142f*s(.74f,.877f,t)+.035f*sinf(14*t)*s(.856f,1,t);
 V hinge=b.p(0,-.236f,.268f),x=b.x,y=b.y*cosf(jaw)+b.z*sinf(jaw),z=b.z*cosf(jaw)-b.y*sinf(jaw);
 Basis q={hinge,x,y,z};
 V throat=q.p(0,-.011f,.582f);
 A.ell(throat,x*1.011f,y*.115f,z*.816f,Mat(0x421525),16,8);
 shape<10>(A,q,{-.328f,.728f,.856f,.78f},{-.077f,.728f,1.031f,.887f},moss,Mat(0x661727),kraft,true);
 shape<10>(A,q,{-.426f,.679f,.766f,.71f},{-.333f,.728f,.855f,.78f},pulp,bone,kraft);
 for(int side:{-1,1}){
   for(int i=0;i<3;i++){
     F u=i*.42f+.48f;
     V a=b.p(side*(1.019f-.061f*i),-.257f,u);
     A.rod(a,a-b.y*(.209f+.084f*i)+b.x*(side*.044f),.112f+.017f*i,.012f,bone,4);
   }
   for(int i=0;i<3;i++){
     F dx=.817f-.204f*i;
     V a=q.p(side*dx,-.077f,1.21f+.134f*i);
     A.rod(a,a+y*(.139f+.039f*i),.118f,.015f,bone,4);
   }
 }
 // A strip of strawberry packing paper rides on the lower jaw.
 F unfurl=s(.398f,.547f,t)-s(.594f,.735f,t);
 V root=q.p(0,.121f,.414f);
 auto path=[&](F u){
   F amount=1.117f+1.38f*unfurl;
   return root+z*(amount*u)+y*(.031f*sinf(u*pi*1.71f)-.4f*sq(u)*unfurl+.278f*unfurl*sin(u*pi*2.27f+t*23)*u*u)+x*(.416f*unfurl*sq(u)*sinf(t*27));
 };
 A.strip([&](F u){return path(u*.774f)-x*.277f;},22,x*.554f,.048f,tongue,Mat(0xff9577,TEMPERA));
 A.wire([&](F u){return path(u*.774f)+y*.025f;},21,.013f,Mat(0xb01e38),6,.34f);
 for(int side:{-1,1}){
   for(int i=0;i<8;i++){
      F a=i/8.f,c=(i+1)/8.f;
      auto edge=[&](F f,F w){return path(.774f+.226f*f)+x*(side*(.278f*f+.083f*f*f+(.281f-.25f*f)*w))+y*(side*.087f*f*f);};
      panel(A,edge(a,0),edge(a,1),edge(c,1),edge(c,0),y,.019f,tongue,tongue,0);
   }
 }
}
void paws(Workshop&A,int side){
 F u=s(.279f,.511f,A.t-.033f*side);
 V p=V(side*(1.41f+.133f*sinf(min(A.t,.511f+.033f*side)*7)),.761f+.27f*sinf(pi*u),-1.34f+2.014f*u);
 V back=V(1.25f*side,1.17f,-1.87f);
 A.rod(back,p,.393f,.29f,green,8);
 for(int i=0;i<4;i++){
    F h=i*.193f+.082f;
    A.rod(mix(back,p,h),mix(back,p,h+.16f),.417f-.108f*h,.399f-.105f*h,i%2?leaf:green,8);
    A.rod(mix(back,p,h+.16f),mix(back,p,h+.184f),.408f-.104f*h,.412f-.104f*h,cedar,8);
 }
 A.ell(p,X*.482f,Y*.248f,Z*.442f,leaf,13,7);
 for(int i=-1;i<=1;i++){
   V root=p+X*(i*.257f)+Z*.173f;
   V bend=root+Z*(.237f-.046f*abs(i));
   A.rod(root,bend,.153f,.148f,moss,8);
   V tip=bend+V(.021f*side,-.244f,.053f);
   A.rod(bend,tip,.164f,.133f,leaf,7);A.rod(tip,tip-Y*.219f-Z*.047f,.116f,.013f,bone,6);
 }
}
void hatch(Workshop&A){
 F t=A.t;
 Basis b=head(t);
 V neck=b.p(0,-.41f,-.216f),base=V(0,.216f,-1.06f);
 for(int i=0;i<9;i++){
   F h=i/9.f;
   V a=mix(base,neck,h),d=mix(base,neck,h+.127f);
   A.rod(a,d,1.09f-.33f*h,1.108f-.32f*h,i%2?leaf:green,12);
 }
 shape<12>(A,b,{-.57f,-.071f,.99f,.82f},{.54f,-.056f,1.33f,.956f},green,leaf,dark);
 shape<12>(A,b,{.54f,-.056f,1.33f,.956f},{.946f,-.092f,.942f,.826f},leaf,moss,green);
 for(int i:{-1,1}){
   ears(A,b,i);optic(A,b,i);
   V c=b.p(i*1.035f,-.096f,.398f);
   A.ell(c,b.x*.269f,b.y*.27f,b.z*.247f,moss,10,6);
   A.ell(c+b.z*.199f,b.x*.162f,b.y*.132f,b.z*.065f,cheek,12,6);
   paws(A,i);
 }
 snout(A,b);
 coronet(A);
}
void stage(Workshop&A){
 A.face({-18,-.037f,-13},{18,-.037f,-13},{18,-.037f,9},{-18,-.037f,9},Mat(0xb9784c,KRAFT));
 for(int i=-10;i<10;i++){
   V p={i*1.211f,-.045f,0};
   A.block(p,X*.009f,Y*.012f,Z*8,shade);
 }
 A.face({-24,-4,-9},{24,-4,-9},{24,16,-9},{-24,16,-9},Mat(0x81cacf,SKY));
 for(int i=-16;i<=16;i++){
    V p={i*1.59f,0,-7.34f+1.14f*rnd(i*66)};
    F h=3.51f+1.91f*randf(i*43);
    A.rod(p,p+Y*h,2.07f,.081f,Mat(i%2?0x447273:0x378189,KRAFT),7);
 }
 A.shadows=0;
 for(int i=-3;i<=3;i++){
   V p=V(4.7f*i+1.5f,5.76f+1.63f*randf(123+i),-7.72f);
   for(int j=0;j<4;j++){
     V q=p+X*(j*.76f)+Y*(.42f*sinf(j*pi*.31f));
     F r=.45f+.26f*sinf(j*pi*.29f);
     A.ell(q,X*(r*1.26f),Y*r,Z*r,Mat(0xffedc6,KRAFT),9,6);
   }
 }
 A.shadows=1;
}
void breakage(Workshop&A){
 for(int i=0;i<36;i++){
   F dt=(A.t-.286f-.065f*randf(144+i))*6;
   if(dt<0)continue;
   int side=i%2?1:-1;
   F y=1.f+2.017f*randf(i*52+37);
   V p=V(.024f*side,y,.622f);
   V v=V(side*(.351f+randf(140+i)*4.5f),1.81f+randf(836+i)*5.43f,2.37f+randf(i+63)*2.63f);
   F t1=(v.y+sqrtf(v.y*v.y+2*15.f*y))/15.f;
   F bounce=max(0.f,dt-t1),progress=min(dt,t1)+min(.43f,bounce)*.37f;
   V traj=p+v*progress-Y*(7.5f*sq(min(dt,t1)));
   traj.y=dt<t1?traj.y:.038f+max(.0f,1.78f*bounce-7.51f*sq(bounce));
   F angle=progress*(6+4*rnd(i+1));
   F tilt=mix(.16f+sin(angle)*1.7f,0.f,s(.0f,.236f,bounce));
   V x=ry(X,angle),z=ry(Z,angle),u=Y*sinf(tilt)+z*cosf(tilt);
   F scale=.032f+.063f*randf(i*91);
   A.block(traj,x*scale,u*(scale*.53f),cross(x,u)*.016f,i%7?kraft:rust);
 }
}
}
void parcel(Workshop&A){
 using namespace Parcel;
 F t=A.t,step=s(.145f,.521f,t),zoom=s(.614f,.979f,t);
 V p(1.84f-2.24f*step-1.45f*zoom,3.18f+.64f*step-.66f*zoom,15.97f-.58f*zoom);
 V target(.02f,2.46f+.341f*step-.15f*zoom,.37f+.46f*step+.19f*zoom);
 A.camera(p,target,12.42f-.69f*step-2.59f*zoom,.023f*sinf(33*t)*peak((t-.432f)/.138f));
 A.lamp({0,2.72f,0},{-.49f,.94f,.58f},16);
 A.aperture=.0127f;A.rough=.067f;A.fogColor=rgb(0x669ca1);A.fog=.034f;
 A.key={.856f,.783f,.616f};A.ambient={.524f,.491f,.478f};A.rim={.212f,.173f,.164f};
 A.aoAmount=.57f;A.aoSize=.218f;A.bloom=.079f;A.vignette=.322f;
 A.custom=[](V p,V n,V v,V c,const Pix&m){
   if(m.id==KRAFT||m.id==TEMPERA||m.id==TAPE){
     F tooth=paper(m.u*.13f,m.v*.075f),grain=paper(m.v*.6f,m.u*.047f);
     F ridges=.5f+.5f*sinf(36.2f*m.u+.09f*tooth);
     F amp=m.id==TEMPERA?.69f:1.f;
     c*=1+amp*(.052f*tooth+.047f*grain-.051f*sq(ridges));
     if(m.id==TEMPERA&&tooth>.884f)c=mix(c,rgb(0xcf9b65),.19f);
   }
   if(m.id==CORE)c*=.89f;
   if(m.id==TAPE && (m.v<.105f||m.v>.892f||sq(m.u-1)+sq(.56f*(m.v-.5f))<.042f))c=c*V(.88f,.32f,.31f);
   if(m.id==FLAG && sq((m.u-.52f)*1.1f)+sq((m.v-.5f)*.57f)<.026f)c=c*V(1.37f,3.47f,2.21f);
   if(m.id==SKY)c=mix(c,mix(V(.70f,.90f,.81f),V(.26f,.63f,.79f),s(2.f,8.f,p.y)),.77f);
   if(m.id==OVAL)c+=V(.097f,.084f,.051f);
   return c;
 };
 stage(A);castle(A);hatch(A);breakage(A);
}
