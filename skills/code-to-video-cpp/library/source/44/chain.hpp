#pragma once
#include "craft.hpp"
namespace quarry {
const V oxide=rgb(0xa13c1d),coral=rgb(0xdf6531),oak=rgb(0x74412b),cinder=rgb(0x32202b),gold=rgb(0xcb9145),ochre=rgb(0xca7246),chalk=rgb(0xf2c982),jade=rgb(0x579889),ivory=rgb(0xf4e3aa),bronze=rgb(0x85512c);
constexpr float major=.481f,minor=.347f,gauge=.104f;
constexpr float gap=(major-gauge)*2, bendR=1.234f;
constexpr V hub{-1.48f,3.324f,0};
constexpr float bed=hub.y+bendR,plumb=hub.x-bendR;
struct Carrier{
 float f,feed,impact,lag;
 V pivot{2.46f,.11f,-.7f},slide;
 M rock;
 static float descent(float t){
    // Free fall into the mouth, tension in the cutter, then a final heavy pull.
    return .379f*t+.621f*t*t+.181f*s(0,.319f,t)*(1-s(.39f,1.f,t));
 }
 Carrier(float frame):f(frame){
   float t=sat(f/111);
   feed=6.894f*descent(t);
   float u=max(0.f,f-111);
   impact=expf(-.11f*u)*sinf(.328f*u);
   lag=s(111,123,f);
   float pitch=.239f*impact+.018f*lag*(1-s(118,133,f));
   // Keep a wheel on its running rail during the violent sideways stop.
   rock=rz(pitch)*ry(.072f*impact);
   slide=V{-.773f*lag-.277f*impact,.083f+max(1.428f*sinf(pitch),-2.016f*sinf(pitch)),.038f*impact};
 }
 V pin(V p){return pivot+slide+rock*(p-pivot);}
 float side(float u){return sinf(u*2.147f+.48f*f);}
 V cable(float arc){
   if(arc>0){
     float wave=.093f*sin(.292f*f-arc*2.218f)+.121f*impact;
     float q=pulse(0,.96f,2.14f,2.65f,arc);
     return pin(V{hub.x+arc,bed+wave*q,.038f*q*side(arc)});
   }
   if(arc>-pi*.5f*bendR)return pin(hub+V{sinf(arc/bendR),cosf(arc/bendR),0}*bendR);
   float fall=-arc-bendR*pi*.5f;
   float sway=.132f*sin(.122f*f-.75f*fall)+.949f*impact+.337f*lag;
   float w=s(0,3.33f,fall);
   return pin(hub-X*bendR)-Y*fall+V{sway*w,0,.09f*side(fall)*w};
 }
 void link(Stage&d,V center,M B,int n){
   int sections=control?22:8,slices=control?47:28;
   float theta=(n%2)*pi*.5f;
   // Tool flats share a datum along the original bar. Transport that cut with each released link.
   auto make=[&](float u,float v){
     float a=u*tau,tauV=v*tau+(control?0:pi/8);
     V normal=norm(V{minor*cosf(a),major*sinf(a),0});
     V axis{major*cosf(a),minor*sinf(a),0};
     float r=gauge*(control?1.f:1.043f+.031f*sinf(a*7+theta));
     V q=axis+(normal*cosf(tauV)+Z*sinf(tauV))*r;
     if(!control)q.x=clamp(q.x,-major-gauge,major+gauge);
     V cut=rx(theta)*q+X*((n+.5f)*gap);
     return Vertex{center+B*q,jade*(control?1.f:.972f+.042f*cosf(8*a)),cut};
   };
   d.grid(control?GLAZE:SOAP,slices,sections,make,true,true,control?0.f:.886f);
 }
 V feedChain(Stage&d){
   float arc=9.29f-feed;
   V end=cable(arc),previous{};
   float limit=2*asinf((minor-2*gauge)/(major-gauge));
   for(int i=0;i<17;i++){
     float lo=arc-gap*1.16f,hi=arc;
     for(int j=0;j<16;j++){
       float q=(lo+hi)*.5f;
       if(len2(cable(q)-end)>gap*gap)lo=q;else hi=q;
     }
     arc=(lo+hi)*.5f;
     V axis=norm(cable(arc)-end);
     if(i&&dot(axis,previous)<cosf(limit)){
       V out=norm(axis-previous*dot(axis,previous));
       axis=previous*cosf(limit)+out*sinf(limit);
     }
     V next=end+axis*gap;
     V normal=norm(cross(Z,axis));
     float twist=.616f+.222f*sinf(.096f*f+arc*.381f)+.316f*impact;
     M R=M{axis,normal,cross(axis,normal)}*rx(twist+(i%2)*pi*.5f);
     link(d,(end+next)*.5f,R,i);
     previous=axis;end=next;
   }
   return end;
 }
 void bucket(Stage&d,V handle){
    if(handle.y< -4.61f)return;
    M H=ry(.336f+.146f*sinf(.137f*f))*rz(.067f*sinf(.17f*f));
    V c=handle-H.y*1.743f;
    auto local=[&](V q){return c+H*q;};
    turn(d,SOAP,c,H,jade,{{0,0},{0,.468f},{.053f,.508f},{.114f,.515f},{.154f,.484f},{.78f,.638f},{.82f,.637f},{.89f,.707f},{.956f,.71f},{.991f,.66f},{.991f,.55f},{.14f,.417f},{.148f,0}},26,.89f);
    for(int i=0;i<28;i++){
       M B=H*ry(i*tau/28);
       d.bar(SOAP,c+B*V{0,.18f,.485f},c+B*V{0,.787f,.637f},.022f,jade*.833f,5,.036f);
    }
    for(float y:{.153f,.816f})d.ring(GOLD,c+H.y*y,H*rx(pi/2),y<.3f?.509f:.667f,.026f,gold);
    d.grid(GLAZE,41,18,[&](float u,float v){
       float a=tau*u;V q{.553f*v*cosf(a),.78f+.021f*sinf(16*v-f*.61f)+.076f*v*sinf(.289f*f)*cosf(a),.553f*v*sinf(a)};
       return Vertex{local(q),rgb(0x2a7d7a),q};
    },true);
    for(float g:{-1.f,1.f}){
       d.ell(GOLD,local({g*.674f,.793f,0}),{.082f,.127f,.134f},gold,H,15);
       d.bar(METALDARK,local({g*.698f,.806f,0}),local({g*.698f,1.038f,0}),.044f,cinder,9);
    }
    d.tube(GOLD,36,9,[&](float u){return local({.698f*cosf(pi*u),1.035f+.644f*sinf(pi*u),0});},gold,.051f);
    d.ring(GOLD,handle+H.y*.008f,H*ry(pi*.5f),.165f,.048f,gold,22,8);
 }
 void rig(Stage&d){
    auto board=[&](V p,V r,V hue,M B={},int mat=WOOD){box(d,mat,pin(p),r,hue,rock*B);};
    auto brace=[&](V a,V b,float w,V hue){board((a+b)*.5f,{w,.855f*w,len(b-a)*.505f},hue,orient(a-b,Z));};
    // Twin outriggers and the hoist track share one heavy chassis.
    for(float side:{-1.f,1.f}){
      float z=side*.718f;
      board({2.794f,.264f,z},{2.281f,.169f,.144f},oak);
      for(float x:{1.061f,4.448f}){
        V p{x,.144f,z+side*.094f};
        turn(d,METALDARK,pin(p),rock*rx(pi/2),cinder,{{-.136f,0},{-.136f,.334f},{.116f,.334f},{.147f,.306f},{.147f,0}},19,.43f);
        d.ell(GOLD,pin(p+Z*(.176f*side)),gray(.111f),gold);
        for(int i=0;i<7;i++){
          M R=rz(tau*i/7-slide.x/.334f);
          d.ell(GOLD,pin(p+Z*.162f*side+R.y*.247f),gray(.029f),gold,{},7);
        }
      }
      brace({1.229f,.317f,z},{2.102f,4.247f,z},.155f,oxide);
      brace({4.247f,.317f,z},{2.624f,4.247f,z},.155f,oxide);
      if(side<0){
        brace({2.096f,.679f,z},hub+Z*z,.161f,oak);
        brace({4.747f,.382f,z},{5.942f,4.11f,z},.149f,oak);
      }
      board({2.595f,3.948f,z},{3.683f,.141f,.089f},oak);
      brace(hub+Z*z,{.991f,3.942f,z},.146f,oxide);
      brace(hub+Z*z,{1.566f,1.481f,z},.129f,oxide);
      brace({1.312f,.49f,z},{3.804f,2.211f,z},.069f,oak);
      for(float y:{.57f,1.487f,2.114f,3.452f}){
        V p{1.229f+(y-.317f)*.222f,y,z};
        board(p,{.184f,.067f,.171f},gold,rz(-.219f),GOLD);
        d.ell(GOLD,pin(p+Z*.172f*side),gray(.045f),gold,rock,9);
      }
    }
    for(float x:{1.018f,2.106f,3.571f,4.428f})board({x,.511f,0},{.179f,.078f,.852f},oak);
    V center=pin(hub);
    M W=rock*rz(feed/bendR);
    d.bar(METALDARK,pin(hub-Z*.94f),pin(hub+Z*.94f),.197f,cinder,16);
    for(float side:{-1.f,1.f}){
      V c=center+rock.z*(.289f*side);
      for(int i=0;i<8;i++){
        M B=W*rz(i*tau/8);
        box(d,WOOD,c+B.y*.525f,{.059f,.431f,.067f},oak,B);
        d.ell(GOLD,c+B.y*.893f+rock.z*.121f*side,gray(.048f),gold,B,8);
      }
      d.ring(WOOD,c,rock,.911f,.113f,oxide,46,12);
      d.ring(GOLD,c+rock.z*.091f*side,rock,.94f,.028f,gold);
      d.ring(GOLD,c,rock,.241f,.065f,gold);
    }
    // Two flared rims catch the narrower passing section and leave the middle free for the bore.
    for(float sign:{-1.f,1.f}){
      d.ring(WOOD,center+rock.z*.32f*sign,rock,.98f,.081f,oak,47,9);
      d.ring(GOLD,center+rock.z*.362f*sign,rock,1.014f,.042f,gold,47,9);
      d.ring(METALDARK,center+rock.z*.224f*sign,rock,.957f,.059f,cinder,47,8);
    }
    d.ell(GOLD,pin(hub+Z*.964f),{.27f,.27f,.084f},gold,rock);
    d.ring(METALDARK,pin(hub+Z*1.021f),rock,.172f,.019f,bronze);
    for(int i=0;i<6;i++){
      V cap=hub+Z*1.043f+rz(i*tau/6).y*.131f;
      d.ell(METALDARK,pin(cap),gray(.025f),cinder,rock,9);
    }
    // The last unbored boss catches against this double jaw.
    board({3.931f,4.021f,0},{2.818f,.086f,.747f},oak);
    for(float sign:{-1.f,1.f}){
      V p{1.273f,bed,.555f*sign};
      board(p,{.132f,.517f,.091f},oxide,{},METALDARK);
      board(p,{.155f,.063f,.102f},gold,{},GOLD);
      for(float dy:{-.385f,.381f})d.ell(GOLD,pin(p+V{0,dy,.098f*sign}),gray(.056f),gold,rock,10);
    }
    V stop{1.272f,bed+.515f,0};
    board(stop,{.136f,.069f,.634f},oxide,{},METALDARK);
    float right=hub.x+9.29f-feed;
    float start=min(1.434f,right+.07f);
    float finish=right+1.381f;
    V stockCenter{(start+finish)*.5f,bed,0};
    // A squared, veined blank. The wider collar at the end cannot pass the cutter.
    auto block=[&](V center,V half){
      for(M B:{M{},ry(pi/2),rx(pi/2)})for(float side:{-1.f,1.f})
        d.grid(SOAP,1,1,[&](float u,float v){
           V q=center+(B*V{2*u-1,2*v-1,side})*half;
           V c{right-q.x,q.y-bed,-q.z};
           return Vertex{pin(q),jade,c};
        });
    };
    block(stockCenter,{(finish-start)*.5f,.436f,.431f});
    V boss{finish-.625f,bed,0};
    block(boss,{.608f,.536f,.556f});
    for(float sign:{-1.f,1.f})d.ring(SOAP,pin(boss+Z*(.558f*sign)),rock,.283f,.037f,jade*.82f,24,7);
    // Cut faces and liberated flakes along the original register of the bar.
    for(int i=0;i<11;i++){
      float delta=right-i*gap-1.454f;
      if(delta>=0&&i!=0){
        for(float sign:{-1.f,1.f}){
          V p{right-i*gap,bed,.434f*sign};
          board(p,{.013f,.433f,.005f},jade*.438f,{},MATTE);
          d.ring(SOAP,pin(p+X*.37f),rock,.227f,.018f,jade*.662f,24,6);
        }
      }
      if(delta>0||i==0)continue;
      float startTravel=(hub.x+9.29f-i*gap-1.454f)/6.894f;
      if(startTravel<0)continue;
      float lo=0,hi=1;
      for(int b=0;b<16;b++){
         float next=.5f*(lo+hi);
         if(descent(next)<startTravel)lo=next;else hi=next;
      }
      float cutFrame=111.f*(lo+hi)*.5f;
      for(int j=0;j<21;j++){
        int k=i*153+j*41;
        float u=max(0.f,(f-cutFrame)/24.f);
        float sinA=sinf(j*2.4f),cosA=cosf(j*2.4f);
        float fall=min(1.037f,u);
        V p{1.341f-.816f*fall+.817f*fall*bipolar(k+4),bed+.083f+(.382f+u*1.611f)*sinA-5.911f*u*u,(.359f+1.795f*fall)*cosA};
        float ground=-.076f+.023f*bipolar(k+17);
        if(p.y<ground){
           float t=sqrtf((ground-p.y)/5.91f);p.y=ground+.139f*bell((t-.172f)/.078f)+.038f*bell((t-.353f)/.064f);
           p.x+=.127f*s(0,.63f,t);
        }
        V span{.046f+.118f*rnd(k),.054f+.1f*rnd(k+11),.071f};
        M B=rx(j+8.62f*fall)*ry(6.77f*fall);
        d.globe(SOAP,6,4,[&](V q,float a,float v){
          V point=span*q*(1.1f+.28f*noise(q*5+X*k*.015f));
          return Vertex{p+B*point,jade*(.79f+.41f*rnd(k+9)),point+Y*j};
        },.994f);
      }
    }
 }
};
}
namespace quarry {
void pit(Stage&d){
 V origin{plumb,0,0};
 // Work the rim and the shaft into one continuous excavation.
 d.grid(STONE,76,18,[&](float u,float v){
   V polar{cosf(tau*u),0,sinf(tau*u)};
   V q=origin+polar*(1.112f+17.f*v);
   float cut=noise(q*.74f);
   q.y=-.176f+.085f*cut;
   return Vertex{q,mix(rgb(0x914429),rgb(0xda8a4b),.55f+.44f*cut),q};},true);
 turn(d,STONE,origin,{},cinder,{{-9.f,1.124f},{-.016f,1.124f}},32);
 for(int i=0;i<16;i++){
   M B=ry(i*tau/16);V stone=mix(rgb(0xa25231),chalk,.773f*rnd(i+381));
   constexpr float offsets[][2]={{1.093f,-9},{1.093f,.065f},{1.14f,.152f},{1.462f,.152f},{1.511f,.064f},{1.511f,-.34f}};
   for(int j=0;j<5;j++){
     d.grid(STONE,3,1,[&](float u,float v){
        int k=j+int(v);float a=.383f*(u-.5f);
        V q=B*(ry(a).z*offsets[k][0]+Y*offsets[k][1]);
        return Vertex{origin+q,stone*(j==0?mix(.049f,.461f,v):1.f),q};});
   }
   for(float sign:{-1.f,1.f}){
      V start=origin+B*ry(sign*.192f).z*1.3f;
      box(d,STONE,start-Y*.08f,{.007f,.186f,.176f},stone*.32f,B*ry(.192f*sign));
   }
 }
 d.ell(GLAZE,origin-Y*6.398f,{1.316f,.01f,1.316f},rgb(0x0d181e),{},35);
 for(float z:{-.81f,.81f}){
   box(d,METALDARK,{2.79f,-.163f,z},{3.556f,.057f,.068f},cinder);
   for(int j=0;j<9;j++)box(d,WOOD,{j*.716f-.293f,-.194f,0},{.099f,.062f,1.235f},oak);
 }
 // The skyline is cut into terraces. Save the deep blues for the shaded faces.
 for(int layer=0;layer<4;layer++){
   for(int i=-8;i<=8;i++){
      int seed=i*55+layer*731;float x=i*3.42f+1.72f*(layer%2);
      float height=.49f+1.643f*layer+.883f*layer*bipolar(seed+82)+.731f*sinf(.58f*x+layer);
      float w=1.826f+.326f*rnd(seed);
      float z=-5.132f-layer*4.354f-.376f*bipolar(seed+65);
      V hue=mix(rgb(0xcd7139),rgb(0x313454),layer*.313f);
      V p{x,height*.5f-.584f,z};
      for(int k=0;k<3;k++){
        float h=.32f*(height+1.94f);
        V a{x+.22f*bipolar(seed+31*k),-1.536f+(.53f+k)*h,z-.512f*k};
        box(d,STONE,a,{w,h*.534f,1.956f},hue*(.65f+.389f*rnd(seed+72*k)),ry(bipolar(seed+k)*.241f));
        box(d,STONE,a+Y*(.446f*h),{w+.022f,.055f,2.069f},mix(chalk,hue,.31f*layer),ry(bipolar(seed+k)*.241f));
      }
      if(layer==0&&rnd(seed+27)>.41f)for(int j=0;j<4;j++)box(d,SOAP,p+V{.153f*j,.66f+j*.31f,.49f},{.474f,.154f,.352f},jade*.747f,ry(j*.154f));
      if(layer==1&&(i==1||i==-3)){
        V t{x,height+.295f,z};
        for(float sign:{-1.f,1.f}){
           d.bar(WOOD,t+X*sign*.84f,t+Y*3.239f,.088f,oak,7);
           d.bar(WOOD,t+Z*sign*.84f,t+Y*3.239f,.088f,oak,7);
        }
        d.bar(WOOD,t+Y*1.773f-X*1.903f,t+Y*3.603f+X*2.343f,.114f,oak);
        d.tube(WOOD,17,5,[&](float u){return t+Y*(3.61f-.491f*sinf(pi*u))+X*(2.342f*u);},oak,.021f);
        d.bar(WOOD,t+V{2.321f,3.517f,0},t+V{2.321f,1.029f,0},.032f,oak);
        box(d,WOOD,t+V{2.321f,.828f,0},{.21f,.331f,.29f},oak);
      }
   }
 }
 for(int i=0;i<229;i++){
   int k=i*141;
   V p{.51f+6.671f*bipolar(k+1),-.147f,3.51f*bipolar(k+41)};
   if(len(p-origin)<1.574f)continue;
   float size=.023f+.154f*sq(rnd(k+61));
   d.ell(i%4==0?SOAP:STONE,p,{size,.671f*size,size*1.17f},i%4==0?jade:ochre*(.65f+.61f*rnd(k+41)),ry(i*.78f),7,.46f);
 }
}
}
void veinQuarry(Stage&d){
 using namespace quarry;
 float f=d.frame,up=s(25,56,f),close=s(44,68,f),cutaway=s(82,109,f);
 Carrier crane(f);
 float beat=crane.impact;
 V look=mix(V{plumb,1.053f-.613f*s(0,31,f),.02f},V{-.92f,3.842f,.041f},s(31,57,f));
 look=mix(look,V{.092f+.699f*s(64,92,f),bed-.078f,.14f},close);
 look=mix(look,V{.527f-1.191f*crane.lag,2.471f+beat*.363f,0},cutaway);
 V eye=look+V{2.891f-5.11f*up+4.22f*cutaway,3.79f-2.261f*up-.132f*cutaway,6.64f+4.842f*cutaway};
 float width=4.938f+1.956f*up-2.842f*close+7.77f*cutaway;
 d.view(eye,look,width,look+Z*.103f,28,.062f*up-.091f*cutaway+.059f*beat);
 d.sun({-.894f,.941f,.49f},{-.25f,2.57f,0},12.471f);
 d.key={1.18f,.776f,.468f};d.edge={.931f,.71f,.412f};d.sky=rgb(0x74acbe);d.ground=rgb(0x844a32);
 d.ambient=.307f;d.fill=.153f;d.vignette=.476f;d.aoStrength=1.118f;d.exposure=1.037f;d.grain=2.41f;
 d.fogColour=rgb(0xd99265);d.fogStart=1.692f;d.fogEnd=19.83f;d.fogAmount=.712f;
 d.zenith=rgb(0x658fa1);d.horizon=rgb(0xffc366);
 pit(d);
 crane.rig(d);V handle=crane.feedChain(d);crane.bucket(d,handle);
}
