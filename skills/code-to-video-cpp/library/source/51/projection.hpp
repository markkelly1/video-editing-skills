#pragma once
namespace projection {
using namespace cast;
const V teal=rgb(0x116878),night=rgb(0x112532),cream=rgb(0xfce3ae),chrome=rgb(0x98a6ad),marigold=rgb(0xffae14),hot(490,101,52),blue(52,320,442);
float steer(float t){return .91f*sn(.134f*t+.52f)+.28f*sn(.242f*t-1.74f);}
struct Gate {
 int w,h; vector<V> negative,projected;
 float hotness=0;
 Gate(int width,float t,bool control):w(max(384,width*3/4)),h(w*9/16){
    // The camera films the vehicle's wake. Its passage continues in the bypass.
    float time=control?t:min(62.f,t),travel=.54f*(145.f-time);
    Stage p(w,h,1,time,'p');
    float swing=steer(time);
    p.cam=View(w,h,{0,1.72f,.5f},{-.92f*swing,1.98f,-6},.659f,unit(Y+X*(swing*.084f)));
    p.def=V(10,24,48);
    auto street=[](float d){return sinf(.086f*d+.5f)*3.47f;};
    for(int k=-2;k<33;k++){
       float z=travel-k*4.8f;
       if(z>8||z<-72)continue;
       float x=street(k*4.8f)-street(travel);
       V tint=k%2==0?blue:hot;
       p.box({x,-.074f,z},{24,.118f,5.04f},night,ROAD);
       for(float d:{-1.f,1.f}){
          p.box({x+d*.095f,0,z},{.067f,.018f,2.17f},cream*.86f,LAMP);
          V q(x+d*5.03f,0,z);
          p.box(q+X*(d*1.11f),{2.86f,.35f,4.82f},teal*.44f,BRICK);
          float high=8+19*noise(k,int(d*7));
          V base=q+X*(d*3.19f);
          p.box(base+Y*(.5f*high),{3.11f,high,4.77f},V(27,30,48),BRICK);
          for(int j=0;j<4;j++){
             p.box(base+V(-d*1.61f,6.f+1.78f*j,0),{.11f,.87f,3.67f},j%3==0?tint*.6f:cream*.79f,LAMP);
             p.box(base+V(0,7.f+1.87f*j,-2.44f),{2.01f,.83f,.086f},tint*.54f,LAMP);
          }
          p.box(base+Y*3.71f-X*(d*1.15f),{2.9f,.57f,4.83f},teal*.63f,BRICK);
          for(int n=0;n<3;n++)p.box(base+Y*(3.53f+.186f*n)-X*(d*1.22f),{2.96f,.096f,4.94f},tint,LAMP);
          p.box(base+V(-1.63f*d,1.82f,0),{.11f,2.44f,4.09f},tint*.44f,LAMP);
          for(int n=-2;n<=2;n++)p.box(base+V(-1.7f*d,1.82f,.868f*n),{.15f,2.83f,.096f},night,MATTE);
          // Fluted blade signs, opposing bulb chains and a swan neck lantern.
          if(k%3==0){
            V sign=q+V(.43f*d,6.96f,.42f);
            p.box(sign,{1.02f,4.91f,.27f},night*.97f,BRICK);
            for(float e:{-1.f,1.f})p.box(sign+V(.478f*e,0,.162f),{.071f,4.8f,.036f},tint,LAMP);
            for(int n=0;n<6;n++)p.ring(sign+V(0,-1.83f+.705f*n,.19f),X*.28f,Y*.237f,.046f,cream*1.56f,LAMP,13,4);
          }
          p.stick(q,q+Y*4.77f,.047f,night,STEEL,6);
          p.tube(12,5,STEEL,night,[&](float u){return q+V(-d*(1-cs(pi*.67f*u)),4.62f+.72f*sn(pi*.72f*u),0);},.053f);
          p.egg(q+V(-1.47f*d,5.14f,0),{.358f,.131f,.15f},cream*2.01f,LAMP,10,5);
          p.box(q+V(-1.82f*d,.011f,0),{.181f,.02f,3.19f},tint*.46f,LAMP);
       }
    }
    p.develop([&](Surface a,int,int){
       V c=a.c;
       if(a.mat==ROAD)c+=V(7,38,45)*(.7f+value(a.p.x*6,a.p.z*2));
       return mix(c,V(59,58,94),.87f*S(-3,-66,a.p.z));
    });
    auto scatter=p.blur(p.color,w/61),focus=p.blur(p.color,1,1);
    negative.resize(w*h);
    for(int i=0;i<w*h;i++)negative[i]=(mix(p.color[i],focus[i],.38f)+scatter[i]*.44f)*.95f;
    hotness=control?0:S(72,124,t);
    if(hotness>0)burn(t);
    projected=p.blur(negative,max(1,w/327),1);
 }
 void burn(float t){
    // Each blister expands through one fixed emulsion. The red reduction
    // front precedes the opaque curl, followed by open projector light.
    float growth=powf(hotness,1.44f);
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
       float u=float(x)/w,v=float(y)/h;
       int i=y*w+x;
       float dx=u-.326f,dy=(v-.421f)*.62f;
       float n=fbm(17*u,12*v),ash=value(u*153,v*91);
       float d=sqrt(sq(dx)+sq(dy))-.735f*growth;
       d=min(d,sqrt(sq(dx-.31f)+sq(dy+.08f))-.51f*pos(hotness-.24f));
       d=min(d,sqrt(sq(dx+.168f)+sq(dy-.166f))-.44f*pos(hotness-.38f));
       d+=.119f*n+.019f*ash;
       V c=negative[i];float burn=S(.109f,.021f,d)*S(71,80,t);
       float opacity=S(.033f,.004f,d)*S(71,77,t);
       V blister=mix(V(31,5,4),V(230,29,5),S(-.018f,.015f,d)+.17f*ash);
       c=mix(c,c*V(1.03f,.34f,.16f)+V(128,23,6),burn);
       c=mix(c,blister,opacity);
       float holes=0;
       if(d<.073f&&d>-.01f){
          int a=int(u*77),b=int(v*44);
          float cell=sqrt(sq(frac(u*77)-.5f)+sq(frac(v*44)-.5f));
          holes=S(.04f,0,d)*S(.37f*noise(a,b),.04f,cell);
       }
       V lamp=V(346,289,218)*(1-.16f*sq(.53f-u)-.09f*sq(.5f-v)+.034f*ash);
       c+=V(370,119,7)*g(d,-.006f,.008f);
       negative[i]=mix(c,lamp,max(S(.001f,-.016f,d),holes));
    }
 }
 V read(float u,float v)const{return sample(projected,w,h,u*w,v*h);}
};
const V wheelCentre(.343f,1.032f,.504f);
Frame wheel(float angle){return pose(wheelCentre,0,.34f,angle);}
void pilot(Stage&s,float t){
    float angle=steer(t),look=S(64,90,t),strain=S(73,127,t);
    Look m;m.hat=true;m.beard=true;m.raise=.35f+.63f*look-.41f*g(t,126,5);
    m.blink=g(t,23,1.5f)+g(t,65,2.4f)+g(t,97,2.1f)+.41f*g(t,114,8);
    m.smile=-.83f;m.mouth=.09f+1.09f*S(83,104,t)-.86f*S(112,129,t);
    m.gaze=.75f*sn(.128f*t)-.61f*look;m.shirt=rgb(0x96a897);m.skin=rgb(0xbd7050);
    m.trousers=rgb(0x283947);m.hair=rgb(0x311d23);m.loose=1.29f;
    Frame trunk=pose({.336f,.699f,-.05f},.113f*angle,.028f+.12f*sq(angle),-.086f*angle);
    body(s,trunk,m);
    Frame face=trunk.child(pose({0,.698f,.048f},-.108f+.123f*angle-.32f*window(69,78,92,112,t),-.05f-.113f*look+.07f*cs(t*.2f),.135f*angle));
    face.x*=1.174f;face.y*=1.113f;face.z*=1.146f;
    head(s,face,m);
    {
        Local coat(s,trunk);
        // Folded tie and two cut leather suspenders.
        s.egg({0,.495f,.121f},{.028f,.031f,.021f},red,CLOTH,15,8);
        s.tube(16,8,CLOTH,red,[&](float u){return V(.022f*sn(5*u),.48f-.31f*u,.128f+.04f*sn(pi*u));},[&](float u){return .014f+.025f*u;});
        for(float d:{-1.f,1.f}){
          s.grid(3,22,CLOTH,m.trousers,1,1,[&](float u,float v){
              return V((.114f+.039f*(u-.5f))*d,.107f+.428f*sn(v*pi),.147f*cs(v*pi)+.014f);});
          s.egg({d*.051f,.494f,.104f},{.031f,.057f,.012f},cream,CLOTH,13,7,pose({},-.38f*d,0,.63f*d));
          s.box({.109f*d,.364f,.139f},{.046f,.032f,.012f},chrome,METAL);
        }
    }
    Frame f=wheel(angle);
    for(float d:{-1.f,1.f}){
       float a=d>0?.37f:pi-.37f;
       V p=f(circle(a)*.210f);
       V hand=unit(f.y*d),normal=f.z;
       V wrist=p-hand*.082f-normal*.026f;
       V b=arm(s,m,trunk(.197f*d,.47f,0),wrist,V(.64f*d,-1,-.51f));
       // Rounded fingers drape over the rim on the viewer's side.
       s.egg(mix(b,p,.66f)-normal*.015f,{.054f,.072f,.036f},m.skin,FACE,18,9,segment(b,p,normal));
       V radial=f.dir(circle(a)),tangent=f.dir(circle(a+pi*.5f));
       for(int i=0;i<4;i++){
          V c=p+tangent*((i-1.5f)*.022f);
          s.tube(10,8,FACE,m.skin,[&](float v){
            float q=v*pi*1.15f-.36f;
            return c+radial*(.033f*cs(q))+normal*(.032f*sn(q));
          },[&](float v){return .012f*(1-.52f*pow16(v));});
       }
       s.egg(p-radial*.047f-f.y*.018f+f.z*.008f,{.021f,.039f,.019f},m.skin,FACE,12,8,f);
    }
    {
       Local cabin(s,f);
       s.ring({},X*.210f,Y*.210f,.024f,rgb(0x512626),PAINT,84,10);
       s.ring(Z*.008f,X*.182f,Y*.182f,.005f,chrome,METAL,83,7);
       for(int i=0;i<3;i++){
          float a=i*tau/3+.48f;
          V a0=circle(a);
          s.box(a0*.119f,{.156f,.035f,.021f},chrome,METAL,pose({},0,0,a));
          s.stick(a0*.05f+Z*.014f,a0*.182f+Z*.014f,.005f,night,MATTE);
       }
       rod(s,-Z*.024f,Z*.063f,.076f,.068f,chrome,METAL,32);
       rod(s,Z*.062f,Z*.077f,.054f,.051f,red,PAINT,28);
       s.ring(Z*.078f,X*.032f,Y*.032f,.005f,marigold,GEM,22);
       rod(s,Z*.062f,Z*.393f,.034f,.049f,night,STEEL,13);
    }
}
void cab(Stage&s){
    // Pair the windshield rails to an arched roof. Everything inside is stationary.
    s.box({0,.711f,.706f},{1.87f,.24f,.44f},teal*.56f,PAINT);
    s.box({0,.896f,.87f},{2.21f,.148f,.171f},marigold,PAINT);
    s.box({0,.865f,1.566f},{2.67f,.087f,1.49f},marigold*.96f,PAINT);
    s.box({0,.961f,.893f},{2.19f,.027f,.098f},chrome,STEEL);
    for(int i=-20;i<=20;i++)s.box({.052f*i,.927f,.977f},{.049f,.033f,.009f},i%2?night:cream,CLOTH);
    for(int k=0;k<2;k++){
       V p(-.682f+.779f*k,.982f,.966f);
       s.stick(p,p+V(.39f,.034f,.02f),.009f,chrome,STEEL);
       s.stick(p+V(.155f,.013f,.021f),p+V(.619f,.045f,.018f),.011f,night,RUBBER);
    }
    for(float d:{-1.f,1.f}){
       s.box({d*.941f,.866f,.04f},{.093f,.326f,1.76f},teal*.41f,PAINT);
       s.box({d*.735f,1.269f,-.65f},{.079f,.79f,.087f},teal*.49f,PAINT);
       s.box({d*.842f,1.285f,.772f},{.094f,.81f,.094f},marigold,PAINT,pose({},0,-.335f,.13f*d));
       s.stick({d*.824f,.943f,.942f},{d*.721f,1.681f,.699f},.019f,chrome,STEEL);
       s.stick({d*.927f,1.02f,.887f},{d*.924f,1.02f,-.67f},.018f,chrome,STEEL);
       s.box({d*.811f,1.64f,.04f},{.088f,.079f,1.25f},teal*.57f,PAINT);
    }
    s.box({0,1.675f,-.12f},{1.638f,.044f,1.294f},night,CLOTH);
    s.grid(44,9,PAINT,marigold,2,1,[&](float u,float v){
        float a=2*u-1;return V(a*.898f,1.668f-.042f*pow4(a)+.093f*sn(v*pi),.607f+.116f*v);
    });
    s.tube(46,9,METAL,chrome,[&](float u){float a=u*2-1;return V(.89f*a,1.666f-.031f*pow4(a),.727f);},.014f);
    for(int i=-9;i<=9;i++){
        s.egg({.089f*i,.866f,-.341f},{.055f,.182f,.073f},rgb(0x11717b),PAINT,14,9);
    }
    s.box({0,1.007f,-.366f},{1.67f,.082f,.091f},teal,PAINT);
    s.stick({-.841f,1.041f,-.313f},{.841f,1.041f,-.313f},.008f,cream,CLOTH);
    s.box({0,.882f,-.63f},{1.84f,.312f,.089f},night,CLOTH);
    // Chrome radio grille, meter, lamp and hood ventilation.
    V box(-.45f,1.046f,.47f);
    s.box(box,{.352f,.186f,.123f},night,PAINT);
    s.box(box+Z*.063f,{.313f,.129f,.009f},chrome,METAL);
    s.box(box+Z*.071f,{.295f,.102f,.006f},ink,MATTE);
    for(int i=0;i<11;i++)s.box(box+V(-.126f+i*.024f,0,.076f),{.006f,.087f,.003f},chrome,STEEL);
    for(float d:{-1.f,1.f})s.bead(box+V(.139f*d,0,.107f),.026f,marigold,METAL);
    for(int n=-13;n<=13;n++)s.box({n*.027f,.912f,1.106f},{.011f,.009f,.169f},night*.81f,RUBBER);
    s.stick({-.115f,1.65f,.58f},{-.115f,1.574f,.538f},.009f,chrome,STEEL);
    s.egg({-.115f,1.567f,.538f},{.129f,.044f,.029f},night,PAINT,26,11);
    s.box({-.115f,1.563f,.559f},{.095f,.014f,.017f},chrome,METAL);
    // Dice sway on short cords while the stationary body stays level.
    V pin(-.118f,1.56f,.567f);
    for(float d:{-1.f,1.f}){
       float a=.179f*sn(s.t*.18f+.47f*d);
       V p=pin+V(.033f*d+.14f*sn(a),-.152f*cs(a)+.021f*d,.013f*d);
       s.stick(pin,p,.0018f,chrome,METAL);
       Local dice(s,pose(p,d*.46f+.24f*sn(.095f*s.t),.18f*d,a+d*.18f));
       s.box({},{.055f,.055f,.055f},red*.87f,PAINT);
       for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
          if((i*i+j*j)%2==0)s.bead({i*.014f,j*.014f,.027f},.0037f,ivory,PAINT,7);
          if(i==j)s.bead({-d*.027f,i*.014f,j*.014f},.0037f,ivory,PAINT,7);
       }
    }
    s.grid(52,9,SCREEN,cream,1,1,[&](float u,float v){
          return V(7*u-3.5f,v*3.8f-.73f,-2.14f+.61f*sq(2*u-1)+.18f*sq(2*v-1));
    });
}
void shot(Stage&s){
    float t=s.t;
    Gate g(s.w,t,s.control);
    s.cam=View(s.W,s.H,{-.081f,1.25f,2.87f},{-.031f,1.255f,0},1.083f);
    s.shadows(934,{1.22f,1.81f,1.66f},{.238f,1.285f,.036f},1.02f);
    pilot(s,t);cab(s);
    Lights L;L.key=unit(V(-.31f,.68f,.87f));L.direct={.93f,.681f,.48f};L.fill={.22f,.294f,.38f};L.rim={.72f,.45f,.22f};
    vector<V> field(s.w);
    for(int i=0;i<s.w;i++){
        float u=(i+.5f)/s.w;
        for(int j=0;j<12;j++)field[i]+=g.read(u+.053f*sn(tau*j/12),.44f+.179f*cs(tau*j/12))/12;
    }
    s.def=night;
    s.develop([&](Surface a,int x,int y){
       V p=a.p;float u=float(x)/s.W;
       if(a.mat==SCREEN){
           V tex=g.read(.5f+p.x*.223f,.48f-(p.y-1.256f)*.391f);
           float weave=.017f*cs(p.x*411)*sn(p.y*544);
           return tex*(.976f+weave-.11f*sq(p.x*.47f));
       }
       V r=reflect(-a.view,a.n);
       float vis=s.visibility(p+a.n*.0017f,.0019f);
       float interior=S(1.12f,.49f,p.z);
       float light=1-.38f*interior;
       if(a.mat==CLOTH&&p.y>1&&a.c.x==150){
           a.c*=.82f+.13f*sn(a.u*84)+.12f*sn(a.v*54);
       }
       V c=L.shade(a,.45f+.55f*vis,light);
       V screen=g.read(.49f+.41f*r.x,.41f+.38f*r.y);
       float reflected=a.mat==METAL||a.mat==STEEL?.57f:a.mat==PAINT?.34f:0;
       c+=screen*(reflected*(.36f+.64f*pos(-r.z)));
       V back=field[x/s.ss],rim=back*(.51f*sq(1-dot(a.view,a.n))*interior);
       c+=a.c*back*(.00086f*interior)+rim;
       if(a.mat==FACE||a.mat==EYE||a.mat==IRIS||a.mat==LIPS)c+=a.c*(.23f+.17f*sat(a.n.x))+V(0,26,43)*pos(-a.n.x);
       if(a.mat==CLOTH&&a.c.x<61)c+=V(3,24,41)*pos(-a.n.x);
       if(a.mat==PAINT&&p.z>.85f)c=c*V(.86f,.813f,.68f);
       return c+V(3,1,5);
    });
    contact(s,.33f,.011f);
    print(s,.17f,.37f,4.16f,.068f);
}
}

