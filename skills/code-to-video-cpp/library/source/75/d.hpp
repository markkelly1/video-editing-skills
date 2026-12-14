#pragma once
namespace D {
enum {COAT=1,ALLOY,TREAD,TUBE,PLANE,GLAZE,PROP,SHEET,BULB=20,SKIN,RIDGE,SEA};
const Ink enamel(0xf33115,PLANE),ivory(0xfff0c2,PLANE),carb(0x1b2633,COAT),strut(0xadc5c9,ALLOY),gray(0x616775,ALLOY),
 oxide(0xb6ced4,COAT),jack(0xffb210,COAT),yellow(0xffc927,TUBE),azure(0x2291ce,TUBE),ruby(0xeb3526,TUBE),belt(0x1e2934,TREAD),
 beacon(0xff5119,BULB),green(0x9cffdf,BULB),strip(0xfff2dc,BULB),pane(0x769195,GLAZE),panel(0xbdd7dc,SKIN),iron(0x738291,SHEET);
const V sun=unit({-.31f,.193f,-1.f});
constexpr float H=8.1f,B=8.6f;
struct Port:Stage{
 void rivet(V p,V axis,float r,Ink coat,int n=8){rod(p-axis*.011f,p+axis*.012f,r,coat,n);}
 void joint(V c,float depth,float r){
  rod(c-X*(depth+.086f),c+X*(depth+.086f),r*.61f,gray,18);
  for(int s:{-1,1}){
   V a=c+X*(s*depth);
   rod(a-X*.07f,a+X*.07f,r,jack,24);
   rod(a+X*(s*.065f),a+X*(s*.10f),r*.78f,carb,24);
   rod(a+X*(s*.097f),a+X*(s*.13f),r*.53f,strut,18);
   rod(a+X*(s*.115f),a+X*(s*.147f),r*.29f,belt,6);
   for(int j=0;j<6;j++){
     V p=a+X*(s*.113f)+rotate(Y,X,j*pi/3)*r*.65f;
     rivet(p,X,r*.064f,strut,6);
   }
  }
 }
 void actuator(V a,V b,float r){
   V u=unit(b-a);
   rod(a,b,r*.59f,strut,24);rod(a+u*.25f,a+u*3.29f,r,jack,24);
   for(float t:{.29f,.46f,2.81f,3.16f,3.3f})rod(a+t*u,a+(t+.085f)*u,r*1.10f,t<.47f||t>3.2f?carb:gray,18);
   rod(a+u*3.39f,mix(a+u*3.4f,b,.50f),r*.786f,strut,20);
   rod(mix(a+u*3.4f,b,.50f),mix(a+u*3.4f,b,.50f)+.12f*u,r*.842f,carb,20);
   rod(b-.32f*u,b,r*.89f,carb,14);
 }
 void lattice(V p,V end,V rise,int n,float r){
    for(int i=0;i<2;i++)rod(p+i*rise,end+i*rise,r,oxide,10);
    for(int j=0;j<n;j++)rod(mix(p,end,float(j)/n)+rise*(j&1),mix(p,end,float(j+1)/n)+rise*((j+1)&1),r*.661f,strut,8);
 }
 void wall(float angle,float sec){
   Basis gate=Basis{{0,H,0}}.pitch(angle);
   if(control){
     box(gate,{0,-H*.5f,.165f},{B*2,H,.88f},iron);
     for(int i=0;i<8;i++)box(gate,{0,-.51f-i, .60f},{B*2,.96f,.072f},iron);
   }else{
     for(int j=0;j<9;j++){
       float x=B*(2*j/9.f-1);
       box(gate,{x+B/9,-H*.5f,-.18f},{2*B/9-.018f,H-.034f,.061f},panel);
       box(gate,{x,-H*.5f,-.107f},{.054f,H,.19f},oxide);
       for(int k=0;k<5;k++)box(gate,{x+(k+.5f)*B*2.f/45,-H*.5f,-.116f},{.021f,H,.04f},steelWeb());
     }
     for(float d:{.39f,3.04f,5.78f,7.8f}){
       lattice(gate.at(-B,-d,0),gate.at(B,-d,0),gate.z*.61f,22,.084f);
       for(int i:{-1,1})rod(gate.at(-B,-d+i*.16f,.57f),gate.at(B,-d+i*.16f,.57f),.054f,i==1?azure:ruby,14);
       for(int j=-8;j<=8;j+=2)box(gate,{j*1.0f,-d,.594f},{.077f,.45f,.19f},gray);
     }
     for(float x:{-8.31f,-6.47f,-3.69f,0.f,3.69f,6.47f,8.31f}){
       lattice(gate.at(x,0,.035f),gate.at(x,-H,.035f),gate.z*.67f,12,.074f);
       rod(gate.at(x-.169f,0,.077f),gate.at(x-.169f,-H,.077f),.034f,azure);
       joint(gate.at(x,0,.04f),.391f,.352f);
       rod(gate.at(x-.46f,-H+.253f,.711f),gate.at(x+.46f,-H+.253f,.711f),.061f,strip);
     }
     box(gate,{0,-H+.094f,.211f},{B*2,.188f,.58f},carb);
     for(int i=-8;i<=8;i++)box(gate,{float(i),-H+.087f,.506f},{.48f,.102f,.022f},jack);
   }
   for(int s:{-1,1}){
     V base={6.47f*s,2.33f,4.88f},upper=gate.at(6.47f*s,-3.04f,.711f);
     if(control){
        box({s*7.97f,4.1f,9.9f},{2.31f,8.2f,20.8f},iron);
        for(int j=0;j<8;j++)box({s*6.84f,4.1f,j*2.44f+1.13f},{.17f,8.21f,2.39f},iron);
        continue;
     }
     V d=unit(upper-base),aux=cross(X,d);
     for(int t:{-1,1}){
       V off=X*(t*.248f);
       actuator(base+off,upper+off,.187f);
       V attach=base+off+d*.57f+aux*.137f;
       V u=attach+aux*.17f;
       rod(attach,u,.073f,gray);
       wire(28,9,[&](float f){return bez(u,u+.5f*aux-.68f*d,base+Z*.73f-Y*.73f+off,base+off-Y*.79f,f);},.057f,t>0?ruby:azure,X);
       V anchor=gate.at(6.47f*s+t*.59f,-3.04f,.75f);
       wire(32,8,[&](float f){return bez(anchor,anchor+gate.z*.34f-gate.y*.96f,upper+off-d*1.43f-Y*.73f,upper+off-d*.38f-aux*.09f,f);},.053f,t>0?ruby:azure,X);
     }
     joint(base,.55f,.31f);joint(upper,.55f,.363f);
     for(int j:{-1,1})rod(base+X*j*.42f,base+X*j*.42f-Y*1.76f+Z*.81f,.133f,gray);
     rod(base,base-X*.67f*s,.244f,iron);
     for(int j=0;j<5;j++){
        float z=j*5.13f;
        lattice({s*(B-.39f),.36f,z},{s*(B-.39f),H+1.32f,z},X*s*.91f,12,.122f);
        lattice({s*(B-.52f),H+.16f,z},{0,H+1.61f,z},Y*1.04f,11,.106f);
        box({s*(B+.63f),4.25f,z+2.51f},{.17f,9.1f,5.11f},iron);
        for(int i=0;i<4;i++){
          V p={s*(B-.52f),2.45f+1.41f*i,z+.11f};
          rod(p,p+Z*5.04f,.043f,strip,8);
        }
        box({s*7.63f,.311f,z+2.45f},{3.47f,.54f,5.163f},belt);
        for(float k:{.23f,2.46f,4.67f}){
          V p={s*6.05f,.41f,z+k};
          rod(p,p+Y*1.231f,.034f,jack,7);
        }
        for(float y:{1.13f,1.64f})rod({s*6.05f,y,z+.15f},{s*6.05f,y,z+5.26f},.029f,jack,7);
        V anchor={s*6.41f,1.82f,z+.69f};
        rod(anchor-Y*1.41f,anchor,.042f,carb,8);
        rod(anchor-Y*.139f,anchor-Y*.034f,.098f,gray,12);
        ball(anchor,V(.091f),Ink(V(1.f,.21f,.053f)*(.7f+.3f*sinf(sec*8+.31f)),BULB));
     }
     for(int j=0;j<3;j++){
       V p={s*(B-.71f),6.04f+.42f*j,0};
       rod(p,p+Z*23,.187f,j==1?azure:j==2?ruby:yellow,18);
       for(float g=.48f;g<23.f;g+=1.4f)rod(p+Z*g,p+Z*(g+.082f),.212f,gray,14);
     }
   }
   if(control)box({0,H+.5f,9.6f},{20,1,21},iron);
   else{
     for(int i=-4;i<=4;i++){
       float h=H+2.69f-.43f*abs(i);
       box({2.f*i,h,10.5f},{2.07f,.097f,21.31f},iron);
       rod({i*2.f,h-.132f,0},{i*2.f,h-.132f,21},.09f,oxide);
       if(i%2)rod({i*2.f,h-.23f,0},{i*2.f,h-.23f,21},.048f,strip);
     }
   }
 }
 Ink steelWeb(){return {0x577580,COAT};}
 void craft(Basis b,float f){
   // Floats, windshield, fin and wing fillets are lofted on their own local axes.
   auto body=[&](float u,float v){
    float a=u*tau,z=-1.84f+4.72f*v;
    float r=.556f-.486f*ease(.27f,1.11f,v)-.107f*ease(.17f,0.f,v);
    float h=.261f*ease(.44f,.99f,v);
    return b.at(cosf(a)*r,h+sinf(a)*r*.97f,z);
   };
   grid(48,31,body,enamel,true);
   for(float g:{.173f,.294f,.447f,.674f,.838f}){
     wire(42,5,[&](float f){return body(f,g);},.006f,Ink(0x772419,COAT));
     for(int j=0;j<26;j++)ball(body(float(j)/26,g+.008f),V(.009f),gray,5,4);
   }
   for(float g:{.025f,.292f,.485f,.722f})wire(28,5,[&](float f){return body(g,f);},.004f,Ink(0x842c20,COAT));

   for(int j:{-1,1}){
    grid(38,3,[&](float u,float v){
      float a=j==1?.016f+v*.039f:.484f-v*.039f;
      return body(a,u)+b.x*j*.009f;
    },ivory);
    Basis k=b.shift({j*.86f,-1.28f,0});
    grid(24,28,[&](float u,float v){
       float a=tau*u,r=.216f*powf(max(.00001f,sinf(v*pi)),.348f);
       return k.at(r*cosf(a),r*sinf(a)*1.06f+.24f*p4(1-v)+.063f*p4(v),mix(-2.56f,1.57f,v));
    },ivory,true);
    for(float side:{-.155f,.155f}){
      wire(30,5,[&](float v){
        return k.at(side*1.29f*powf(max(.00001f,sinf(v*pi)),.348f),.067f+.24f*p4(1-v)+.063f*p4(v),mix(-2.56f,1.57f,v));
      },.019f,enamel);
    }
    for(float z:{.58f,-1.09f,-.52f}){
      box(k,{0,.223f,z},{.23f,.031f,.23f},carb);
      for(int i=-1;i<=1;i++)rod(k.at(-.105f,.247f,z+i*.045f),k.at(.105f,.247f,z+i*.045f),.009f,strut,6);
    }
    for(int s:{-1,1}){
     rod(k.at(0,.156f,s*.77f-.38f),b.at(j*.28f,-.255f,s*.83f-.37f),.047f,carb,10);
     rod(k.at(0,.151f,s*.77f-.38f),b.at(-j*.85f,-1.109f,s*.77f-.38f),.046f,gray,9);
     rod(b.at(j*.391f,-.19f,-.48f),b.at(j*3.63f,.93f,.49f*s-.27f),.052f,ivory,11);
    }
    // A cambered aerofoil with rolled tips.
    auto wing=[&](float a,float u){
       float c=cosf(a),s=sinf(a),tip=sqrtf(max(1e-6f,1-p8(p8(u))));
       float t=(1-.18f*u)*tip;
       return b.at(j*5.18f*u,.814f+.139f*u+(.102f*s+.042f*(1-c*c))*t,-.377f+.17f*u+.803f*c*t);
    };
    auto patch=[&](float l,float r,Ink k){grid(34,22,[&](float u,float v){return wing(u*tau,mix(l,r,v));},k,true);};
    patch(0,.724f,enamel);patch(.724f,.753f,ivory);patch(.753f,.807f,enamel);patch(.807f,.868f,ivory);patch(.868f,1,enamel);
    bulb(b,{j*5.161f,.945f,-.211f},{.072f,.067f,.128f},j>0?green:beacon,14,9);
    rod(b.at(j*.53f,.819f,-.8f),b.at(j*.53f,.819f,.19f),.057f,gray);
    for(float k:{.762f,-.762f})wire(20,6,[&](float u){return wing(k,.38f+.59f*u);},.009f,carb);
    for(float a:{.18f,.52f,.94f})wire(19,5,[&](float u){return wing(u*tau,a);},.006f,iron);
    grid(26,18,[&](float u,float v){
      float a=u*tau,t=powf(sat(1-p4(v)),.53f);
      return b.at(1.65f*j*v,.292f+.062f*sinf(a)*t,2.351f+.204f*v+.52f*cosf(a)*t);
    },enamel,true);
   }
   grid(32,20,[&](float u,float v){
     float a=tau*u;
     return b.at(.072f*sinf(a)*(1-v*.64f),.25f+v*1.16f,2.37f+v*.395f+.52f*cosf(a)*sqrtf(max(.00001f,1-cube(v))));
   },enamel,true);
   for(int j:{-1,1})for(float v:{.71f,.873f}){
      beam(b.at(.056f*j,.25f+v*1.16f,2.11f+.37f*v),b.at(.056f*j,.25f+v*1.16f,2.936f),.087f,.061f,ivory);
   }
   for(int j:{-1,1}){
     wire(11,5,[&](float u){return b.at(j*.068f,.343f+.992f*u,2.62f+u*.19f);},.007f,carb);
     for(int k=1;k<6;k++)ball(b.at(j*.066f,.31f+k*.151f,2.61f+k*.03f),V(.011f),gray,6,5);
   }
   bulb(b,{0,1.421f,2.754f},{.056f,.056f,.056f},beacon,10,7);
   auto glass=[&](float a,float v){
    float d=.456f*(1-.071f*v),l=.816f-.29f*v;
    return b.at(d*sinf(a),.175f+.669f*v,l*cosf(a)-.44f);
   };
   grid(34,9,[&](float u,float v){return glass(u*tau,v);},pane,true);
   for(int j=0;j<8;j++)rod(glass((.5f+j)*pi/4,0),glass((.5f+j)*pi/4,1),.029f,enamel,8);
   wire(40,7,[&](float u){return glass(tau*u,.41f);},.024f,ivory);
   wire(40,6,[&](float u){return glass(tau*u,.86f);},.021f,carb);
   V nose=b.at(0,0,-1.786f);
   rod(nose,nose-.311f*b.z,.504f,enamel,44);
   rod(nose-.274f*b.z,nose-.344f*b.z,.511f,ivory,44);
   rod(nose-.328f*b.z,nose-.379f*b.z,.398f,carb,36);
   for(int j=0;j<10;j++){
     V u=b.dir(xy(tau*j/10));
     rod(nose+u*.173f-b.z*.351f,nose+u*.336f-b.z*.351f,.056f,gray,8);
   }
   bulb(b,{0,0,-2.243f},{.187f,.187f,.216f},strut);
   Basis spin=b.shift({0,0,-2.202f}).roll(f*.557f);
   for(int j=0;j<3;j++){
     Basis blade=spin.roll(tau*j/3);
     grid(16,14,[&](float u,float v){
       float a=tau*u,r=sqrtf(sat(1-p4(v)))*(.051f+.062f*sinf(v*pi));
       return blade.at(.063f*v+r*cosf(a),.16f+v*.978f,r*.35f*sinf(a));
     },Ink(0x34404b,PROP),true);
     bulb(blade,{.061f,1.082f,0},{.037f,.049f,.026f},jack,8,5);
   }
 }
};
void ranges(Port& s){
 for(int i=0;i<3;i++){
   float z=-51.f-i*18;
   s.grid(251,27,[&](float u,float v){
     float x=mix(-142.f,111.f,u),k=ease(2.f,31.f,fabsf(x-z*.38f));
     float h=1.1f+3.2f*i+(12.1f-1.f*i)*k*(.78f+.34f*noise(x*.121f,i)+.131f*noise(x*.42f,4)+.066f*noise(x*.98f,7));
     return V(x,v*h-.43f,z+(1-v)*(13.f+7.f*noise(x*.11f,i))+1.7f*noise(x*.29f,v*8)+.64f*noise(x*.91f,v*21));
   },Ink(0x334961,RIDGE));
 }
}
struct Channel{
 float t,lift,f;Basis plane;
 Frame *bounce=nullptr;
 V sky(V r){
  V c=clouds(r,sun,t*.16f);
  float a=sat(dot(r,sun));
  c=mix(c,V(1.52f,1,.48f),.59f*p16(a));
  c+=V(1.43f,1.33f,1.04f)*ease(.99924f,.99968f,a);
  return c;
 }
 V surface(Pixel a,const Raster& z){
  V p=a.p,n=a.n,r=reflect(a.ray,n),c=a.ink.color;
  float angle=1.499f*lift;
  float gap=H*(1-cosf(angle))-(p.y+max(0.f,p.z+H*sinf(angle))*.193f);
  float edge=ease(-.31f,.21f,gap);
  float l=a.l*sat(a.nd),cavity=max(.18f,1-1.37f*a.ao);
  float v=1-a.nv,k=sat(dot(a.ray,sun));
  int m=a.ink.mat;
  float outside=ease(5.f,-5.f,p.z);
  if(m==RIDGE){
    float g=nr(p*.9f)+.66f*nr(p*3.9f)+.5f*nr(p*13.f);
    c=mix(c,ivory.color,ease(9.6f,11.4f,p.y+n.y*4+2.79f*g));
    c*=.76f+.33f*dot(n,unit(V(-.66f,.85f,.26f)))+.149f*g;
    return mix(c,V(.97,.79,.65),sat(.08f+.006f*a.d))+.23f*V(1,.53,.23)*p16(k);
  }
  if(m==SEA){
    float dx=noise(p.x*1.3f,p.z*3.6f+t*4),dy=noise(p.x*3.f+t*4,p.z*6.3f-t*8);
    V u=plane.inv(p);float depth=ease(1.6f,29.f,a.d);
    float wake=0;
    for(int j:{-1,1}){
      float x=fabsf(u.x-j*.86f);
      wake+=ease(-2.17f,.28f,u.z)*pulse(x-.17f*max(0.f,u.z+1.11f),.173f+.026f*u.z,.11f)*ease(9.1f,1.f,u.z);
    }
    float wave=(dx*.81f+dy*.36f)*(1-.71f*depth);
    V refl=fromMap(*bounce,z,a,wave*2.f,(6.4f+15.f*wake)*wave);
    c=mix(V(.034,.158,.202),V(.116,.59,.69),outside)*(.93f+.16f*dx);
    c=mix(c,refl,.52f+.27f*p4(v));
    float foam=noise(u.x*12,u.z*11+7*t);
    c+=V(.96,.94,.83)*sat((.468f+.53f*dy+.27f*dx+.34f*foam)*wake);
    c*=.67f+.33f*edge;
    float gleam=p32(sat(dot(r,sun)));
    c+=V(1.01,.66,.26)*gleam*ease(.1f,.69f,dy+.62f*dx)*edge;
    return c;
  }
  if(m==BULB)c=c*1.7f;
  else if(m==SKIN){
   float w=nr(p*4);
   c=mix(rgb(0x56687c),rgb(0xffd89b),.41f+.43f*lift+.126f*w);
   c*=.77f+.28f*ease(6.f,0.f,fabsf(p.x+1.58f));
   c+=V(.91f,.52f,.13f)*p32(k);
  }else{
   V fill=V(.176,.26,.371)*(.97f+.418f*n.y)+V(.18,.309,.31)*sat(-n.y);
   V sunlit=V(1.32,.95,.53)*l;
   fill+=V(.13,.154,.163)*outside;
   float glint=p32(sat(dot(r,sun)))*a.l;
   if(m==ALLOY||m==TUBE||m==GLAZE||m==PLANE||m==PROP){
     V env=gloss(r)+V(1.09f,.93f,.63f)*pulse(r.y-.26f,.068f,.038f)
          +V(.26,.41,.46)*pulse(r.y+.48f,.133f,.086f);
     if(m==GLAZE){
       c=mix(rgb(0x07202e),env,.16f+.512f*p4(v))+V(.91,.65,.31)*glint;
     }else if(m==PLANE){
       c=c*(V(.53,.42,.46)+V(1.16,.92,.55)*edge*sat(a.nd)+fill*.46f+.241f*n.y)+env*.115f+V(1.13,.76,.34)*(glint+.51f*p4(v));
       c+=V(.23f,.14f,.049f)*edge*sat(n.y);
     }else{
       c=c*(fill+sunlit+env*(m==ALLOY?.654f:.348f)+.116f);
       c+=V(1.21,.78,.49)*glint+V(.25,.31,.318)*p4(v);
     }
   }else{
     c=c*(fill+sunlit+V(.14,.13,.16)*ease(.14f,.91f,n.x));
     if(m==SHEET){
       float y=p.y+p.z*.08f;
       c*=.96f+.049f*noise(p.x*16,y*16)+.041f*pulse(wrap(p.x*3+y*2),.099f,.04f);
     }
   }
   if(m==COAT||m==TUBE)c+=a.ink.color*V(.29f,.23f,.18f);
   if(m!=SHEET)c+=V(.046f,.091f,.113f)*sat(.58f+.48f*sinf(p.z*2+f*.12f));
  }
  float fog=1-expf(-.013f*a.d);
  c*=cavity;
  return mix(c,V(.12f,.28f,.36f),fog)+V(1.18f,.69f,.27f)*(p32(k)*lift*(.059f+fog));
 }
};
Frame shot(int w,int h,float t){
 float f=t*143.f,raise=ease(10.f,105.f,f),angle=1.499f*raise+.018f*sinf(max(0.f,f-105)*.48f)*expf(-max(0.f,f-105)*.17f);
 float z=10.61f-24.03f*t-.91f*t*t;
 Basis plane=Basis{{-.41f+.31f*sinf(t*4),1.361f+.047f*sinf(t*16),z}}.yaw(-.03f-.076f*ease(.64f,1.f,t)).pitch(.021f*sinf(t*17)).roll(.013f*cosf(t*11.7f));
 Port s;s.craft(plane,f);s.wall(angle,f/24);ranges(s);
 float in=ease(.019f,.66f,t),out=ease(.54f,1.02f,t);
 V eye={3.93f+1.25f*in-2.84f*out,3.85f-1.74f*in+.39f*out,z+9.54f-2.81f*in+1.86f*out};
 V aim={-.038f+2.09f*in-2.25f*out,3.21f+.242f*in-1.71f*out,z-.83f};
 Camera c;c.look(eye,aim,75.3f+7.f*in-14.f*out,.037f*sinf(pi*t*2));
 Channel env{t,raise,f,plane};
 Sun sunlit={sun,{0,2,z},19,1640,.009f,20};
 Sun low={sun,{0,2,z},19,0,.009f,20};
 Frame refl=expose(s,mirror(c,Y,0),low,w/2,h/2,env,1);
 env.bounce=&refl;
 s.quad({-102,-.0025,55},{102,-.0025,55},{102,-.0025,-108},{-102,-.0025,-108},{0x186985,SEA});
 return finish(expose(s,c,sunlit,w,h,env,2,.003f),.27f,.168f,.009f,.817f,.76f);
}
}
