#pragma once
#include "craft.hpp"
namespace market {
const V saffron=rgb(0xf6ac2a),rust=rgb(0xb03c35),ginger=rgb(0xbd724c),gold=rgb(0xecbd55),lime=rgb(0x829738),pine=rgb(0x11675f),ink=rgb(0x183446),cherry=rgb(0xd72e32),ivory=rgb(0xffedc3),mint=rgb(0x65b8ab),silver=rgb(0xc2c0b4),night=rgb(0x171426),pink=rgb(0xe3ac98),leather=rgb(0xa15429);
const V palette[]={rgb(0x581d38),ivory,rgb(0x236b63),rgb(0xb25047),rgb(0x163549),rgb(0xffefdf),rgb(0xef9068),rgb(0x81aea4),rgb(0x69311f),rgb(0xfcce78)};
constexpr float H=1.187f,W=1.237f,D=.489f,hinge=-2.407f,A=2.84f,B=2.166f,track=1.675f,wheel=.223f,tray=.363f,front=1.954f,panel=.888f,radius=.232f,half=.283f;
struct Edge{
 V p;M R;float length;
 V point(float t){return p+R.x*t;}
 V end(){return point(length);}
};
struct Fault{
 float f,t1,t2,travel;
 Edge floor,run,cart,door,hatch;
 Fault(float time):f(time){
   float strike=bell((f-27)/2.12f);
   t1=.253f*s(23,42,f)+.052f*strike+.036f*bell((f-44)/2.59f)-.028f*bell((f-49)/2.74f);
   t1+=.029f*pulse(53,68,90,117,f)*sinf((f-53)*.323f)-.056f*s(105,132,f);
   t2=.367f*s(34,54,f)+.069f*bell((f-53)/3.49f)+.054f*pulse(60,75,96,119,f)*sin(.302f*f);
   t2-=.083f*s(111,133,f);
   floor={{hinge,H,0},rz(-t1),A};run={floor.end(),rz(-t2),B};
   float roll=ease(.48f,45.2f,f,.257f);
   travel=2.91f*roll;
   V rear{-5.518f+travel,H+wheel,0};
   float angle=0;
   for(int i=0;i<4;i++){
     float x=rear.x+track*cosf(angle);
     float height=H+wheel-(x>hinge?tanf(t1)*(x-hinge)-wheel*(1/cosf(t1)-1):0);
     angle=asinf((height-rear.y)/track);
   }
   M C=rz(angle);
   cart={rear+C.y*tray,C,front};
   float above=dot(cart.end()-floor.p,floor.R.y);
   float lowered=-t1-asinf(sat(above/panel));
   float swing=angle+pi*.5f;
   door={cart.end(),rz(mix(swing,lowered,s(30,46,f))),panel};
   hatch={{4.08f,-1.62f,0},rz(pi/2),2.853f};
 }
};
struct Tin {
 V p{},v{};
 float angle=0,omega=0;
 int id=0;
 void contact(Edge old,Edge now,float dt){
   V offset=p-now.p;
   float u=clamp(dot(offset,now.R.x),0.f,now.length);
   V nearest=now.point(u);
   float dist=len(p-nearest);
   if(dist>radius||dist<.00005f)return;
   V n=(p-nearest)/dist;
   V tangent{n.y,-n.x,0};
   p+=n*(radius-dist+.000001f);
   V velocity=(nearest-old.point(u))/dt;
   float normal=dot(v-velocity,n);
   if(normal>=0)return;
   float push=-normal*(normal<-.039f?1.36f:1.006f);
   float friction=clamp(-.406f*(dot(v-velocity,tangent)+radius*omega),-.561f*push,.561f*push);
   v+=n*push+tangent*friction;
   omega+=friction/(.683f*radius);
 }
};
array<Tin,12> tumble(float frame){
 constexpr int sub=6;constexpr float dt=1.f/sub;
 array<Tin,12> balls;
 for(int k=0;k<=max(0,int((frame-42)*sub));k++){
   float t=min(frame,42.f+k*dt);
   Fault bed(t),before(t-dt);
   for(int i=0;i<12;i++){
     int lane=i/4,column=i%4;
     int launch=46+lane*4;
     Tin& a=balls[i];
     if(t<=launch){
       a.id=i;
       V q{.192f+.494f*column,radius+.002f,(lane-1)*.627f};
       a.p=bed.cart.p+bed.cart.R*q;
       a.v=(a.p-(before.cart.p+before.cart.R*q))/dt+bed.cart.R.x*(.021f-.006f*lane);
       a.angle=.26f+.806f*column+.635f*lane;
       continue;
     }
     a.v.y-=.0152f*dt;
     a.p+=a.v*dt;
     a.angle+=a.omega*dt;
     V laneZ=Z*a.p.z;
     auto touch=[&](Edge a0,Edge a1){a0.p+=laneZ;a1.p+=laneZ;a.contact(a0,a1,dt);};
     touch(before.cart,bed.cart);touch(before.door,bed.door);
     touch(before.floor,bed.floor);touch(before.run,bed.run);
     touch(before.hatch,bed.hatch);
     Edge landing{{1.654f,-1.639f,a.p.z},{},2.47f};
     a.contact(landing,landing,dt);
     Edge guard{{1.656f,-1.655f,a.p.z},rz(pi/2),.711f};
     a.contact(guard,guard,dt);
     if(column)for(int q=4*lane;q<i;q++){
       Tin& b=balls[q];
       V offset=a.p-b.p;float length=len(offset);
       if(length>2*radius||length<.001f)continue;
       V n=offset/length;float c=.501f*(2*radius-length);
       a.p+=n*c;b.p+=-n*c;
       float vn=min(0.f,dot(a.v-b.v,n));
       a.v+=n*(-.716f*vn);b.v+=n*(.716f*vn);
     }
   }
 }
 return balls;
}
struct Flake {
 V center,rad,colour;
 V direction[11];
 float cut[11];
 int seed;
 // Each grain is a little convex solid with paired long cuts and five additional fractures.
 Flake(V p,float size,int n):center(p),seed(n){
    M R=ry(6.283f*rnd(n+5))*rz(6.283f*rnd(n+7))*rx(6.283f*rnd(n+11));
    colour=palette[hash32(n+8)%10];
    for(int i=0;i<11;i++){
      int key=n+47*i;
      if(i<6){
        direction[i]=R*(i<2?X:i<4?Y:Z)*(i%2?1.f:-1.f);
        cut[i]=size*(.62f+.29f*rnd(key+2))*(i<2?1.18f:i<4?.936f:.913f);
      }else{
        direction[i]=norm(V{bipolar(key+3),bipolar(key+4),bipolar(key+8)});
        cut[i]=size*(.736f+.244f*rnd(key+11));
      }
    }
 }
 // Intersect the casting plane with all eleven half spaces. Adjacent faces expose
 // matching sections of exactly the same solid when the block turns over.
 void section(Stage&d,Edge slab,V corner,V axis1,V axis2,V normal,float offset){
   V polygon[2][28];
   int count=4;
   polygon[0][0]=corner;polygon[0][1]=corner+axis1;polygon[0][2]=corner+axis1+axis2;polygon[0][3]=corner+axis2;
   for(int j=0;j<11;j++){
     V* in=polygon[j%2],*out=polygon[(j+1)%2];
     int m=0;
     V a=in[count-1];
     float left=dot(a-center,direction[j])-cut[j];
     for(int i=0;i<count;i++){
       V b=in[i];float right=dot(b-center,direction[j])-cut[j];
       if((left<0)!=(right<0))out[m++]=mix(a,b,left/(left-right));
       if(right<0)out[m++]=b;
       left=right;a=b;
     }
     count=m;
     if(count<3)return;
   }
   int base=d.verts.size();
   for(int i=0;i<count;i++){
     V p=polygon[1][i],q=p+normal*offset;
     d.verts.push_back({slab.p+slab.R*q,colour,p+X*(seed%907*.254f),slab.R*normal});
   }
   for(int i=2;i<count;i++)d.faces.push_back({base,base+i-1,base+i,CHIP});
 }
};
void stone(Stage&d,Edge slab,int seed,bool strip=true){
 V origin{0,-D,-W},depth=Z*(2*W),across=X*slab.length,high=Y*D;
 auto cement=[&](V p,V u,V v,V c){
    d.grid(LIME,4,2,[&](float a,float b){V q=p+u*a+v*b;return Vertex{slab.p+slab.R*q,c,q};});
 };
 cement(origin+high,across,depth,pink);
 cement(origin+depth,across,high,pink*.937f);
 cement(origin,across,high,pink*.921f);
 cement(origin,high,depth,pink*.973f);
 cement(origin+across,high,depth,pink*.973f);
 cement(origin,across,depth,pink*.717f);
 for(int layer=0;layer<3;layer++){
   float scale=layer==0?.319f:layer==1?.164f:.084f;
   int nx=int(ceilf(slab.length/scale)),ny=int(ceilf(D/scale)),nz=int(ceilf(2*W/scale));
   for(int j=-ny;j<=0;j++)for(int i=0;i<=nx;i++)for(int k=0;k<=nz;k++){
     if(j< -1&&k<nz-1&&k>1&&i>1&&i<nx-1)continue;
     int n=seed+layer*1042077+i*127331+j*103783+k*47351;
     if(layer>0&&rnd(n+2)>.53f)continue;
     V center{(i+.364f*bipolar(n+14))*slab.length/nx,(j+.361f*bipolar(n+1))*D/ny,-W+(k+.39f*bipolar(n+19))*2*W/nz};
     float reach=scale*(.199f+.277f*rnd(n+23));
     Flake chip(center,reach,n);
     float eps=.0018f-.00047f*layer+.0004f*rnd(n+41);
     if(abs(center.y)<reach*1.53f)chip.section(d,slab,origin+high,across,depth,Y,eps);
     if(!control){
       if(abs(center.z-W)<reach*1.53f)chip.section(d,slab,origin+depth,across,high,Z,eps);
       if(abs(center.x)<reach*1.53f)chip.section(d,slab,origin,high,depth,-X,eps);
       if(abs(center.x-slab.length)<reach*1.53f)chip.section(d,slab,origin+across,high,depth,X,eps);
     }
   }
 }
 for(float z:{-W,W}){
    box(d,GOLD,slab.p+slab.R*V{.5f*slab.length,-.017f,z},{.5f*slab.length,.026f,.019f},gold,slab.R);
    box(d,GOLD,slab.p+slab.R*V{.5f*slab.length,-D+.048f,z},{.5f*slab.length,.011f,.013f},gold,slab.R);
 }
 if(strip){
   box(d,GOLD,slab.p+slab.R*V{.013f,-.031f,0},{.026f,.044f,W+.013f},gold,slab.R);
   box(d,GOLD,slab.p+slab.R*V{.014f,-.249f,W+.007f},{.023f,.24f,.016f},gold,slab.R);
   for(int i=-3;i<=3;i++)d.ell(GOLD,slab.p+slab.R*V{.019f,.013f,.382f*i},gray(.019f),gold,slab.R,8);
 }
}
}
namespace market{
void label(Stage&d,const Tin& tin){
   V p=tin.p;
   float drop=s(2.226f,2.987f,p.x);
   float toss=pulse(-1.369f,-.948f,-.617f,-.29f,p.y);
   M swing=ry(bipolar(871*tin.id+9)*drop*.091f)*rx(.117f*bipolar(tin.id+17)*toss);
   M C=swing*rz(tin.angle)*rx(pi/2);
   V hues[]={cherry,pine,rgb(0x2667a0),saffron};
   int motif=(tin.id+tin.id/4)%4;
   d.grid(CAN,38,1,[&](float u,float v){
     float a=tau*u;
     V q{.222f*cosf(a),half*(2*v-1),.222f*sinf(a)};
     return Vertex{p+C*q,hues[motif],{u,2*v-1,float(motif)}};
   },true);
   for(float sign:{-1.f,1.f}){
     M R=swing*rz(tin.angle)*ry(sign>0?0.f:pi);
     V end=p+swing.z*(half*sign);
     turn(d,TIN,end,R*rx(pi/2),silver,{{-.019f,.205f},{-.014f,.228f},{.002f,.232f},{.011f,.226f},{.011f,.211f},{-.006f,.203f},{-.004f,.19f},{-.004f,0}},31);
     for(float r:{.177f,.153f})d.ring(TIN,end+R.z*.001f,R,r,.006f,silver,31,5);
     if(sign>0){
       d.ring(METALDARK,end+R*V{0,-.058f,.018f},R,.053f,.013f,rgb(0x93876a),20,7);
       box(d,METALDARK,end+R*V{0,.039f,.013f},{.039f,.052f,.009f},rgb(0xb4a585),R);
       d.ell(GOLD,end+R*V{0,.035f,.025f},{.022f,.022f,.01f},gold,R,11);
     }
   }
}
void trolley(Stage&d,Fault&bed){
 auto C=bed.cart.R;
 V o=bed.cart.p;
 auto deck=[&](float x,float y,float z){return o+C*V{x,y,z};};
 auto beam=[&](float x,float y,float z,V half,V hue,int mat=METALDARK){box(d,mat,deck(x,y,z),half,hue,C);};
 beam(.877f,-.068f,0,{1.082f,.069f,.96f},cherry,PLASTIC);
 beam(.881f,-.019f,0,{1.078f,.016f,.988f},silver,STEEL);
 beam(-.168f,.237f,0,{.043f,.283f,.943f},cherry,PLASTIC);
 beam(-.119f,.456f,0,{.026f,.043f,.948f},gold,GOLD);
 for(int i=0;i<4;i++){
   V p=deck(.076f+.48f*i,-.092f,0);
   d.bar(METALDARK,p-Z*.953f,p+Z*.953f,.031f,ink);
 }
 for(float sign:{-1.f,1.f}){
    float z=.933f*sign;
    for(float x:{0.f,track}){
       V hub=deck(x,-tray,z*.908f);
       M R=rz(-bed.travel/wheel);
       d.ring(MATTE,hub,R,.177f,.046f,night,33,10);
       d.ring(STEEL,hub+Z*sign*.019f,R,.146f,.024f,silver,28,7);
       for(int j=0;j<7;j++){
         M B=R*rz(j*tau/7);
         d.bar(GOLD,hub,hub+B.y*.143f,.016f,gold,7);
       }
       d.ell(PLASTIC,hub,{.079f,.079f,.084f},cherry,R,19);
       d.ell(GOLD,hub+Z*.115f*sign,gray(.044f),gold,{},13);
       for(float s:{-1.f,1.f}){
         V end=hub+Z*(.085f*s);
         d.bar(STEEL,end,deck(x-.068f,-.121f,z*.908f+.085f*s),.039f,silver);
         d.ell(STEEL,end,gray(.049f),silver);
       }
    }
    for(int j=0;j<12;j++){
      V p=deck(-.17f+j*.186f,0,z);
      d.bar(STEEL,p,p+C.y*.496f,.013f,silver,6);
    }
    for(float y:{.043f,.235f,.49f}){
      d.bar(y>.44f?PLASTIC:STEEL,deck(-.165f,y,z),deck(1.918f,y,z),y>.44f?.031f:.016f,y>.44f?cherry:silver,9);
    }
    d.tube(PLASTIC,18,10,[&](float u){
       V p=bez(V{-.151f,-.086f,z},V{-.419f,.988f,z},V{-.512f,1.128f,z},V{-.739f,1.153f,z},u);
       return o+C*p;
    },cherry,.043f);
    d.bar(STEEL,bed.door.p+Z*z,bed.door.end()+Z*z,.029f,silver);
    d.ell(GOLD,bed.door.p+Z*z,gray(.078f),gold,{},14);
 }
 d.bar(HIDE,deck(-.739f,1.153f,-.938f),deck(-.739f,1.153f,.938f),.069f,leather,14);
 for(int i=-8;i<=8;i++)d.ring(MATTE,deck(-.739f,1.153f,i*.1f),C,.07f,.009f,ivory,16,5);
 // The sprung gate becomes the first runway as its brass rail touches the concrete.
 V middle=bed.door.point(panel*.5f);
 box(d,PLASTIC,middle-bed.door.R.y*.026f,{.444f,.026f,.903f},cherry,bed.door.R);
 for(int i=-5;i<=5;i++)d.bar(GOLD,bed.door.p+Z*.166f*i,bed.door.end()+Z*.166f*i,.011f,gold,6);
 d.bar(GOLD,bed.door.end()-Z*.933f,bed.door.end()+Z*.933f,.021f,gold,8);
}
void groceries(Stage&d){
 V deep=rgb(0x092c33),cantaloupe=rgb(0xfd8431);
 box(d,WOOD,{0,1.32f,-4.096f},{16,4,.052f},pine);
 box(d,WOOD,{0,H-.13f,-2.688f},{15,.131f,1.457f},leather);
 box(d,WOOD,{0,H-.051f,-1.197f},{12,.054f,.062f},pine);
 box(d,GOLD,{0,H-.011f,-1.123f},{12,.011f,.014f},gold);
 for(int i=-5;i<=5;i++){
   float x=i*2.058f;
   box(d,WOOD,{x,2.964f,-3.812f},{.956f,1.412f,.085f},deep);
   box(d,WOOD,{x-.997f,2.932f,-3.667f},{.071f,1.863f,.122f},mint);
   for(int j=0;j<4;j++){
     V p{x,1.662f+j*.65f,-3.614f};
     box(d,WOOD,p,{.939f,.046f,.237f},ginger);
     for(int k=0;k<7;k++){
       int key=i*11+j*7+k;
       V c=p+V{.259f*(k-3),.059f,.052f};
       V col=palette[hash32(key)%10];
       if(j%2==0){
          turn(d,GLAZE,c,{},col,{{0,.092f},{.256f,.093f},{.328f,.045f},{.47f,.042f}},9);
          d.ell(GOLD,c+Y*.47f,{.049f,.039f,.049f},gold,{},7);
       }else{
          box(d,LINEN,c+Y*.164f,{.112f,.162f+.117f*rnd(key+73),.099f},col);
          box(d,MATTE,c+V{0,.164f,.107f},{.081f,.067f,.01f},ivory);
       }
     }
   }
 }
 for(int i=-23;i<=23;i++){
   float x=.514f*i;
   V fabric=i%2?ivory:cherry;
   box(d,CLOTH,{x,4.21f,-2.879f},{.258f,.036f,1.342f},fabric,rx(.351f));
   box(d,CLOTH,{x,3.612f,-1.618f},{.258f,.155f,.026f},fabric);
   d.ell(CLOTH,{x,3.476f,-1.618f},{.258f,.222f,.033f},fabric,{},18);
 }
 for(int i=-5;i<=6;i++){
   float x=i*1.276f;
   V base{x,H+.23f,-2.318f},fruit=i%3==0?cantaloupe:i%3==1?lime:rgb(0xc92b33);
   for(float g:{-1.f,1.f})box(d,WOOD,base+X*(.597f*g),{.043f,.325f,.594f},leather);
   for(int j=0;j<3;j++)box(d,WOOD,base+V{0,.128f*j-.191f,.568f},{.606f,.054f,.034f},ginger);
   for(int z=0;z<4;z++)for(int k=0;k<4;k++){
      int key=i*16+4*z+k;
      V c=base+V{(k-1.51f)*.261f+.027f*bipolar(key),.105f+.107f*z+.064f*rnd(key+1),(1.49f-z)*.253f};
      d.ell(GRASS,c,{.147f,.136f,.146f},fruit*(.946f+.117f*rnd(key+2)),ry(key),11,.098f);
      d.ell(GRASS,c+Y*.131f,{.101f,.024f,.056f},pine,rz(.36f)*ry(key),7);
   }
   for(float g:{-1.f,1.f})d.ell(GOLD,base+V{.51f*g,.061f,.612f},gray(.022f),gold,{},7);
 }
}
void cellar(Stage&d){
 V plaster=rgb(0x602f39),brown=rgb(0x833327),brick=rgb(0xaf543a);
 d.grid(STONE,49,30,[&](float u,float v){
    V q{u*28-14,-1.674f,v*15-5};
    return Vertex{q,plaster*.73f,q};
 });
 for(int i=-11;i<12;i++){
   float x=i*.311f+.031f;
   box(d,WOOD,{x,-1.71f,.593f},{.149f,.051f,1.866f},leather*(.62f+.114f*bipolar(i)));
 }
 box(d,STONE,{0,-.377f,-1.431f},{14,1.53f,.14f},brown*.51f);
 for(int j=0;j<8;j++)for(int i=-10;i<=10;i++){
   V c{.742f*i+(j%2?.361f:0),-1.493f+j*.361f,-1.273f};
   box(d,STONE,c,{.362f,.164f,.087f},brick*(.61f+.222f*rnd(j*77+i)));
 }
 box(d,WOOD,{-5.353f,-.531f,0},{2.945f,1.213f,W-.041f},pine*.471f);
 box(d,WOOD,{6.864f,-.531f,0},{2.794f,1.213f,W-.041f},pine*.48f);
 for(int i=-10;i<=11;i++)if(i<=-5||i>=8){
   V c{i*.579f,-.48f,W};
   box(d,WOOD,c,{.042f,1.15f,.044f},pine);
 }
 box(d,WOOD,{1.609f,-1.286f,0},{.052f,.382f,1.219f},ginger);
 box(d,WOOD,{3.137f,-1.481f,1.056f},{1.431f,.182f,.066f},ink);
 box(d,GOLD,{3.124f,-1.304f,1.056f},{1.43f,.033f,.066f},gold);
 for(int i=0;i<11;i++){
   V p{1.804f+i*.225f,-1.642f,.019f};
   box(d,WOOD,p,{.11f,.024f,.968f},leather*(.66f+.241f*rnd(i*5)));
 }
 for(int i=0;i<12;i++){
    V p{3.167f,-1.423f+i*.088f,-1.067f};
    box(d,WOOD,p,{.995f,.041f,.086f},leather);
 }
 // Recessed cellar lights and an iron-edged hatch propped up against the wall.
 for(float x:{.142f,3.73f}){
   V c{x,x>2?.142f:-.729f,-.992f};
   d.ell(LAMP,c,{.143f,.221f,.124f},rgb(0xffb14d)*1.7f,{},20);
   for(float g:{-1.f,1.f})turn(d,METALDARK,c+Y*(g*.197f),{},ink,{{-.046f,.17f},{.03f,.141f},{.078f,.016f}},14);
   for(int j=0;j<6;j++){
     V a=c+ry(j*tau/6).z*.153f;
     d.bar(METALDARK,a-Y*.213f,a+Y*.213f,.012f,ink,5);
   }
 }
 // The vertical hatch carries a pair of iron straps and a turned latch.
 box(d,WOOD,{4.04f,-.26f,0},{.031f,1.451f,1.17f},pine);
 for(int i=0;i<9;i++){
   V a{4.008f,-.334f,(i-4)*.243f};
   box(d,WOOD,a,{.013f,1.272f,.117f},pine*(.942f+.126f*bipolar(i)));
 }
 for(float z:{-.908f,.908f}){
   box(d,WOOD,{3.96f,-.42f,z},{.024f,1.219f,.111f},pine*.62f);
   for(int i=0;i<5;i++)d.ell(GOLD,{3.926f,-1.33f+i*.509f,z},{.024f,.039f,.039f},gold,{},10);
 }
 box(d,WOOD,{3.968f,-.21f,0},{.026f,1.261f,.11f},pine*.66f,rx(.724f));
 d.ring(GOLD,{3.876f,.791f,.017f},ry(pi/2),.139f,.029f,gold,29,8);
 d.bar(GOLD,{3.884f,.903f,0},{4.013f,.903f,0},.044f,gold);
 for(float z:{-.995f,.995f}){
   d.bar(GOLD,{3.993f,.701f,z},{3.993f,1.171f,z},.061f,gold);
   d.ell(GOLD,{3.993f,.681f,z},gray(.072f),gold);
 }
 for(float g:{-1.f,1.f}){
   V c{4.f,.397f,.774f*g};
   box(d,METALDARK,c,{.022f,.535f,.055f},ink);
   d.ell(GOLD,c+X*-.041f,{.031f,.061f,.061f},gold);
 }
}
}
void streetRun(Stage&d){
 using namespace market;
 float f=d.frame,t=f/143.f;
 Fault bed(f);
 float start=bed.cart.p.x+track;
 float wide=s(9,46,f),chase=s(59,99,f),drop=s(93,143,f);
 float bump=.037f*bell((f-28)/2)+.04f*bell((f-52)/2.33f);
 V aim=mix(V{start-.443f,1.598f-bump,.486f},V{-.751f,1.208f-bump,.122f},wide);
 aim=mix(aim,V{1.027f,.411f,.101f},chase);
 aim=mix(aim,V{3.041f,-.898f,.096f},drop);
 V eye=aim+V{-2.063f+4.765f*wide-5.872f*chase+1.144f*drop,2.617f-1.111f*wide+.989f*chase+5.082f*drop,6.521f+2.2f*wide-1.55f*chase-2.893f*drop};
 float width=3.869f+4.028f*wide-1.608f*chase-2.071f*drop;
 d.view(eye,aim,width,aim+Z*(.221f+.113f*wide),28,.047f*sinf(t*tau)+.114f*drop);
 d.sun({-.396f,1,.624f},{0,.356f,0},11.94f);
 d.key={.962f,.884f,.704f};d.edge={.468f,.527f,.521f};d.sky=rgb(0x97bfcd);d.ground=rgb(0x884b49);
 d.ambient=.294f;d.fill=.114f;d.vignette=.439f;d.keep=.615f;d.aoStrength=1.094f;d.exposure=.978f;d.grain=2.032f;
 d.fogColour=rgb(0xf3cf97);d.fogStart=1.681f;d.fogEnd=12.89f;d.fogAmount=.514f;d.bloom=.039f;
 d.zenith=rgb(0x45898a);d.horizon=rgb(0xfbdeaa);
 groceries(d);cellar(d);
 stone(d,{{hinge-4.811f,H,0},{},4.81f},861,false);
 stone(d,bed.floor,22);
 stone(d,bed.run,233);
 stone(d,{{4.083f,H,0},{},3.123f},77);
 V split=bed.floor.p;
 // A loose brass dividing bead springs free at the first fracture.
 float release=s(24,33,f),fall=s(33,48,f);
 V pivot=split+V{-.021f,-.025f,W+.022f};
 M splitAxis=rz(.68f*release-.331f*fall)*rx(-.741f*release);
 V low=pivot-splitAxis.y*.537f;
 d.bar(GOLD,pivot,low,.029f,gold,9);
 d.ell(GOLD,low,gray(.036f),gold,{},12);
 d.tube(GOLD,27,8,[&](float u){
    return pivot+V{-.02f*u,.101f*release*sinf(pi*u)-.693f*fall*u,-.424f*u+.723f*fall*u};
 },gold,.021f);
 for(int k=0;k<23;k++){
   float t=sat((f-26-9*rnd(k*7))/19.f);
   if(t<=0)continue;
   V q=split+V{.39f*t*bipolar(17*k+3),.017f+.43f*t-3.104f*t*t,W+.061f+.441f*t};
   q.y=max(-1.581f,q.y);
   d.ell(CHIP,q,{.043f,.054f,.021f},palette[k%10],rx(t*8.361f)*rz(k),7,.384f);
 }
 trolley(d,bed);
 for(auto& tin:tumble(f))label(d,tin);
}
