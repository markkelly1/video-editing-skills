#pragma once
namespace meridian {
const V gold=C(0xe3a057),gilt=C(0xffdd8c),coal=C(0x161728),cream=C(0xfff0d3),red=C(0xdd3020),steel=C(0x210f1d);
// Integrate a cubic velocity gate. Both position and pose use travelled distance.
float ramp(float time,float centre,float width){
 float u=lin(centre-width*.5f,centre+width*.5f,time);
 return width*(u*u*u-.5f*sq(sq(u)))+pos(time-centre-width*.5f);
}
float clockAt(float t){return t-.475f-.954f*(ramp(t,.15f,.10f)-ramp(t,.80f,.10f)-.325f);}
Frame track(float a,float r){return pose({r*sn(a),0,r*cs(a)-3.54f},a);}
struct Hound{
 Salon& s;bool white;float travel,time,jump,flight,extension,phase;V fur,shadow,trim,collar;
 V root,hips,withers,head;
 void foot(V start,float side,bool rear){
    float u=frac(phase-(rear?.48f:0.f)-.042f*side+.5f)-.5f;
    float a=lin(.092f,.908f,u<-.092f?1+u:u),rise=sq(sn(pi*a));
    float dx=abs(u)<=.092f?-u*2.22f:mix(-.20424f,.20424f,smooth(a))-.215f*sn(tau*a);
    float y=.049f+.198f*rise+.101f*sn(pi*a)*sn(pi*a);
    float stretch=extension*(side>0?.94f:1.04f);
    V toe(start.x+dx+(rear?.024f:.085f),y,start.z+.016f*side);
    V reach=rear?V(-.74f*stretch,-.239f-.161f*(1-extension),.053f*side)
                :V(.648f*stretch,-.365f-.101f*(1-extension)+.061f*side,.042f*side);
    toe=mix(toe,start+reach,flight);
    float ang=mix(-.97f*rise+.13f*sn(a*tau),rear?-1.506f:-.484f,flight);
    V pawX=roll(X,ang),pawY=roll(Y,ang);
    V wrist=mix(toe-.063f*pawX+.088f*pawY,toe+V(-.104f,.071f,0),flight);
    if(rear)wrist=mix(toe+V(-.091f-.063f*rise,.169f-.033f*rise,.0f),toe+V(.19f,.092f,0),flight);
    V middle=hinge(start,wrist,rear?.321f:.282f,rear?.32f:.354f,rear?X+Z*(side*.137f):-X+Z*(side*.187f));
    V out=side*Z;
    V c=side>0?fur:shadow;
    if(rear){
        s.sweep({start+Y*.116f,start,mix(start,middle,.51f)+X*.014f,middle,mix(middle,wrist,.48f),wrist,wrist+.28f*(toe-wrist)},
            {{.035,.031},{.142,.094},{.137,.072},{.078,.052},{.066,.045},{.042,.033},{.021,.021}},c,HAIR,16,4);
        s.sweep({start+.008f*X+out*.061f,mix(start,middle,.34f)+out*.055f,middle+out*.026f},
            {{.031,.021},{.094,.038},{.012,.009}},c,HAIR,12,4);
    }else{
        s.sweep({start+V(-.092,.14,0),start,mix(start,middle,.66f),middle,mix(middle,wrist,.32f),mix(middle,wrist,.78f),wrist,wrist+.22f*(toe-wrist)},
            {{.028,.022},{.114,.079},{.077,.053},{.059,.046},{.054,.04},{.027,.025},{.031,.031},{.025,.025}},c,HAIR,16,4);
    }
    s.sweep({wrist+unit(middle-wrist)*.03f,wrist,mix(toe,wrist,.48f),toe, toe+pawX*.039f},
           {{.02,.019},{.034,.029},{.023,.021},{.03,.034},{.024,.021}},c,HAIR,12,3);
    s.ell(toe,{.072,.039,.041},c,HAIR,14,pose({},0,0,ang));
    for(int i=-1;i<=1;i++){
        V tip=toe+.043f*pawX-.011f*pawY+Z*(i*.021f);
        s.ell(tip,{.036,.023,.014},white?cream:c,HAIR,10,pose({},0,0,ang));
        s.ell(tip+.031f*pawX-.007f*pawY,{.015,.008,.006},coal,MATTE,8,pose({},0,0,ang));
    }
 }
 void earsAndFace(){
    Local h(s,pose(head,-.054f+.122f*sn(time*6),0,-.066f+.052f*cs(tau*phase)+.17f*flight*(.5f-extension)));
    V c=fur;
    s.sweep({{-.115,0},{-.069,.005},{.008,0},{.088,-.015},{.143,-.031},{.241,-.044},{.3,-.053},{.313,-.052}},
      {{.063,.077},{.122,.109},{.127,.117},{.09,.085},{.056,.063},{.051,.05},{.045,.041},{.012,.019}},c,HAIR,28,5,Y);
    s.ell({.301,-.042,0},{.048,.043,.049},coal,EYE,20);
    float open=.062f+.02f*sn(phase*tau+.38f);
    s.sweep({{-.009,-.059},{.107,-.089},{.237,-.089f-open*.44f},{.281,-.085f-open*.39f}},
       {{.034,.076},{.045,.065},{.024,.042},{.012,.019}},white?C(0xeac7a1):shadow,HAIR,16,3);
    s.sweep({{.053,-.068},{.154,-.082},{.243,-.085f-open*.19f},{.28,-.08f-open*.23f}},
       {{.016,.074},{.016,.063},{.019,.046},{.005,.034}},steel,LIPS,12,3);
    s.sweep({{.184,-.096,.031},{.217,-.103,.055},{.183,-.13,.078},{.113,-.139f-open*.45f,.082},{.088,-.14f-open*.44f,.079}},
       {{.019,.011},{.014,.022},{.016,.028},{.01,.024},{.002,.013}},C(0xb44c48),LIPS,12,3);
    for(float d:{-1.f,1.f}){
       s.ell({.324,-.036,d*.031f},{.012,.011,.01},steel,MATTE,10);
       V eye(.061,.018,d*.094f);
       s.ell(eye,{.041,.026,.013},steel,EYE,16,pose({},.43f*d,0,-.19f));
       s.ell(eye+V(.011,0,d*.009f),{.018,.018,.011},gold,GEM,16);
       s.ell(eye+V(.016,0,d*.016f),{.011,.013,.007},coal,EYE,14);
       s.ell(eye+V(.017,.007,d*.021f),{.004,.004,.003},V(319,302,233),GLINT,9);
       s.sweep({eye+V(-.048,.024,-.01f*d),eye+V(-.007,.034,.0f),eye+V(.047,.009,-.016f*d)},
          {{.004,.006},{.011,.011},{.004,.004}},c,HAIR,9,4);
       float flap=.051f*sn(phase*tau+1.62f*d)+.057f*flight;
       s.sweep({{-.044,.081,.048f*d},{-.102,.135,.062f*d},{-.184,.138f+flap,.085f*d},{-.232,.122f+flap,.091f*d},{-.265,.091f+flap,.088f*d}},
          {{.053,.042},{.055,.047},{.039,.031},{.026,.02},{.003,.004}},white?C(0xa56138):C(0x302536),HAIR,18,3);
       s.sweep({{-.071,.095,.084f*d},{-.126,.136,.099f*d},{-.2,.13f+flap,.112f*d},{-.248,.105f+flap,.104f*d}},
          {{.012,.009},{.032,.018},{.017,.01},{.003,.004}},shadow,HAIR,12,4);
    }
 }
 void race(){
    float curve=cs(phase*tau),lick=sn(phase*tau);
    float y=.667f-.044f*cs(phase*tau*2)*(1-flight)+jump;
    float flex=(1-flight)*curve, tilt=(1-flight)*lick*.095f+flight*(-.21f*travel);
    root={0,y,0};hips=root+roll({-.376f+.048f*flex,.005f},tilt);withers=root+roll({.36f-.046f*flex,.02f},tilt);
    head=withers+roll({.397f+.037f*flight,.236f-.106f*flight+.039f*flex,0},tilt*.61f);
    for(float side:{-1.f,1.f}){
      foot(hips+side*Z*.099f+X*(.035f*sn(phase*tau)*side),side,true);
      foot(withers+side*Z*.129f+X*(.024f*cs(phase*tau)*side),side,false);
    }
    V b=hips,c=root,d=withers;
    s.sweep({b-X*.104f,b,mix(b,c,.52f)+Y*(.056f+.054f*flex),c+Y*(.041f+.046f*flex),
          mix(c,d,.53f)-Y*.032f,d-Y*.051f,d+X*.094f,d+X*.149f},
       {{.073,.047},{.155,.124},{.125,.111},{.146,.128},{.207,.154},{.228,.158},{.162,.134},{.08,.08}},fur,HAIR,26,4);
    s.sweep({d-X*.093f,d+Y*.031f,mix(d,head,.43f)+Y*.031f,mix(d,head,.79f)+Y*.01f,head},
       {{.13,.144},{.176,.139},{.138,.116},{.105,.089},{.069,.069}},fur,HAIR,26,4);
    V neck=unit(head-d),clasp=mix(d,head,.564f)+Y*.029f;
    {
       Local q(s,normalFrame(clasp,neck));
       s.lathe({},{{.098,-.059},{.151,-.057},{.15,-.047},{.13,.054},{.124,.063},{.106,.062}},collar,SILK,32);
       for(float v:{-1.f,1.f})s.hoop({0,v*.052f},.14f-.009f*v,.009f,gilt,BRASS,Y,28,6);
       for(int i=0;i<14;i++)s.ell({.143f*sn(i*tau/14),0,.143f*cs(i*tau/14)},{.014,.021,.014},gold,BRASS,9);
    }
    V scarf=clasp+V(-.049,.109,.049);
    for(int i=0;i<2;i++){
       s.grid(54,6,SILK,[&](float u,float v){
          float w=sn(11*u+time*62+i*3.31f),len=(1.39f+i*.306f),h=(.089f-.009f*i)*(.95f-.45f*u*u);
          V a=scarf-X*(len*u)+Y*((.289f-.146f*i)*u+.102f*w*u+.056f*sn(17*u+37*time)*u)
                  +Z*(.157f*u*cs(time*54+9*u+1.2f*i));
          a+=roll(pitch(Y,(.988f*w*u+.15f*i)),.36f*cs(11*u+time*62))*(h*(v-.5f));
          return Point(a,v<.1f||v>.9f?gilt:collar,u,v);
       });
    }
    s.sweep({b-Y*.012f,b-X*.114f+Y*.069f,b-X*.294f+Y*(.057f+.021f*curve),
        b-X*.477f+Y*(.021f+.093f*cs(phase*tau+.7f)+.057f*flight)+Z*.059f,b-X*.622f+Y*(-.015f+.169f*cs(phase*tau+1.5f)+.159f*flight)+Z*.121f,
        b-X*.779f+Y*(.081f+.183f*cs(phase*tau+2.3f)+.269f*flight)+Z*.166f},
       {{.039,.044},{.043,.042},{.031,.031},{.023,.023},{.017,.015},{.006,.006}},fur,HAIR,14,4);
    earsAndFace();
 }
};
void dog(Salon& s,bool hero,float t,float time){
    const float r=hero?3.54f:2.862f;
    float a=hero?7.78f*time:(t-.122f)*tau/.566f;
    float distance=a*r,cycle=distance/2.22f;
    float jump=hero?.858f*pos(1-sq(distance/1.458f)):0,fly=hero?S(1.604f,.641f,abs(distance)):0;
    float extension=hero?(.69f+.31f*g(distance,.02f,.746f)):0;
    Local f(s,track(a,r));
    Hound animal{s,hero,distance,time,jump,fly,extension,cycle+.272f,
        hero?C(0xf6dcb2):C(0x423249),hero?C(0xb16c48):C(0x291e32),gold,hero?C(0x077e86):C(0xf1291a),{},{},{},{}};
    animal.race();
    // Individual sand grains leave the last fixed footfall. Dust travels on the lane clock.
    for(int j=0;j<136;j++){
       float lag=frac((cycle+.272f)*2+noise(j,71));
       V anchor(-lag*1.27f-.234f,.024f,randpm(j,91)*.204f);
       float h=lag*(1-lag)*noise(j,7)*.88f;
       V p=anchor+V(-.195f*randpm(j,82)*lag,h,.114f*lag*randpm(j,84));
       if(hero&&abs(distance-lag*1.27f)<1.16f)continue;
       float r=(.003f+.009f*noise(j,55))*window(0,.133f,.84f,1,lag);
       s.ell(p,{r,.69f*r,.7f*r},j%6==0?V(296,181,81):C(0xee9347),DUST,5);
    }
}
void forum(Salon& s,float t){
    for(int i=0;i<68;i++){
       float a=tau*i/68;float h=4.9f;
       Local q(s,track(a,11.43f));
       s.box({0,.426,0},{1.086,.852,.773},C(0x833629),WALL);
       s.box({0,.919,0},{1.11,.161,.91},C(0xd88449),WALL);
       s.box({0,1.115,0},{.616,.23,.614},C(0x602d2b),WALL);
       s.box({0,h-.16f,0},{.786,.232,.716},gold,WALL);
       s.box({0,h+.26f,0},{1.104,.596,.922},C(0x612835),WALL);
       for(float y:{h,h+.48f,h+.64f})s.box({0,y,0},{1.097,.074,.991},gold,BRASS);
       s.grid(32,7,WALL,[&](float u,float v){
          float b=tau*u,r=.266f-.052f*v+.014f*cs(16*b);
          return Point({r*sn(b),1.17f+3.49f*v,r*cs(b)},C(0xcd7542),u,v);
       },true);
       for(float y:{1.239f,1.37f,4.51f,4.601f,4.689f})s.hoop({0,y,0},y<2?.263f:.227f,.051f,gold,BRASS,Y,18,5);
       if(i%4==0){
         s.grid(8,32,CLOTH,[&](float v,float u){
            float wave=sn(t*14+u*7+i);
            V p={(v-.5f)*.746f+.23f*u*wave,h-3.161f*u+.448f*abs(2*v-1)*P8(u),-.514f-.139f*wave*u-.087f*sn(8*v+u*4)};
            return Point(p,v<.07f||v>.93f||abs(u-.87f)<.022f?gold:i%8?C(0xd93322):C(0x155365),u,v);
         });
       }
    }
    for(float r:{1.777f,4.366f}){
       s.hoop({0,.053f,-3.54f},r,.045f,gold,BRASS,Y,140,6);
       for(int j=0;j<66;j++){
          Local f(s,track(tau*j/66,r));s.box({0,.067,0},{.059,.133,.059},C(0x854124),WALL);
       }
    }
    s.grid(62,61,SAND,[&](float u,float v){float x=(u-.5f)*26,z=(v-.5f)*26-3.54f;return Point({x,-.008f+.02f*n2(5*x,5*z),z},C(0xc47b45),x,z);});
    for(int i=0;i<235;i++){
       float a=tau*noise(i),r=1.98f+2.31f*noise(i,29);
       Local f(s,track(a,r));s.ell({0,.001,0},{.009f+.014f*noise(i,28),.009,.012},C(0xa3542e),SAND,6);
    }
}
}
void exposeStadium(Salon& s){
 using namespace meridian;
 float t=s.t,age=clockAt(t),angle=7.78f*age;
 float other=s.control?.122f+(7.78f*3.54f*age-.824f)*.566f/(2.862f*tau):t;
 Frame f=track(angle,3.54f);
 float held=window(.07,.216,.733,.931,t),orbit=.579f-.982f*S(.067,.92,t);
 V aim=f(.123f,.742f+.367f*held,0),eye=aim+f.dir(yaw({0,.21f+.18f*sn(3.7f*t),3.522f+.569f*held},orbit));
 s.cam=View(s.W,s.H,eye,aim,.913f);s.lamp({0,.753f,-1.45f},{-.61f,.52f,-.82f},12,1536,33);
 s.key={1.03,.73,.44};s.fill={.616,.548,.573};s.sky={.096,.12,.144};s.glance={.496,.248,.122};
 s.grain=2.67;s.vignette=.206;s.glow=.255;s.threshold=181;s.focus=len(aim-eye);s.iris=3.56;
 forum(s,other);dog(s,true,t,age);dog(s,false,other,other);
 V sunrise=unit({-.396,.128,-.97});
 s.expose([&](Surface a,Light l,float d){
    float mist=S(1.86f,16,d),fall=S(1,12,d);
    V c=s.shade(a,l);float halation=P8(sat(dot(-a.view,sunrise)));
    if(a.mat==HAIR){
        float polish=P4(sat(1-abs(l.ref.y-.53f)*1.392f));
        c+=V(73,52,27)*(polish*(.3f+.7f*l.sh))+V(181,101,39)*(l.rim*(.16f+.83f*sat(1-l.nd))*(.52f+.48f*halation));
        c*=.973f+.039f*n2(a.u*129,a.v*116);
        c+=V(132,97,44)*l.rim*S(.51f,-.22f,l.nd);
        if(a.c.x>180)c=mix(c,V(255,228,166),.124f+.164f*P8(l.spec));
    }else if(a.mat==SAND){
        float r=len(V(a.u,a.v+3.54f));
        float ring=1-S(.009f,.018f,abs(r-3.168f));
        c=mix(c,gilt,.631f*ring)*(.93f+.149f*n2(a.u*88,a.v*77)+.158f*n2(5*r,a.v*2));
        c+=V(109,52,19)*(halation*fall*l.sh);
        for(float h:{0.f,1.f}){
            V q=(h>0?f:track((other-.122f)*tau/.566f,2.862f)).inverse(a.p);
            c*=1-(h>0?.47f-.243f*held:.53f)*g(q.x,.12f,.731f)*g(q.z,0,.32f);
        }
    }
    if(a.mat==SAND)c*=.794f+.167f*S(.46f,.18f,abs(a.view.y));
    V air=mix(C(0x81343b),V(348,161,57),halation);
    if(a.mat==WALL||(a.mat==BRASS&&d>8))c*=.641f;
    c=mix(c,air,mist*.56f)+V(42,19,6)*(halation*(.12f+.88f*fall));
    return c;
 },[&](V r){float glow=P8(pos(dot(r,sunrise)));return mix(C(0xc95433),V(393,234,102),glow)+V(273,176,97)*S(.995f,.998f,dot(r,sunrise));});
 s.finish();
}


// Open the shutter briefly as the tracking head banks in and out of the turn.
void stadium(Salon& s){
 float t=s.t;
 float advance=pos(1-window(.085f,.181f,.766f,.846f,t));
 if(advance<.01f){exposeStadium(s);return;}
 float half=advance*.064f/143;
 s.t=t-half;exposeStadium(s);
 auto first=std::move(s.color);
 s.verts.clear();s.tri.clear();s.t=t;exposeStadium(s);
 for(int i=0;i<s.w*s.h;i++)first[i]=.287f*first[i]+.426f*s.color[i];
 s.verts.clear();s.tri.clear();s.t=t+half;exposeStadium(s);
 for(int i=0;i<s.w*s.h;i++)s.color[i]=first[i]+.287f*s.color[i];
}
