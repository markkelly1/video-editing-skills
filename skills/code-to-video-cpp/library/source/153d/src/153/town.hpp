#pragma once
#include "lens.hpp"
enum Mat{PLASTER=1,PINE,PAVE,ASPHALT,GLASS,RED,ENAMEL,CANVAS,COPPER,IRON,BULB,SEA,STONE,RAIL,CHROME,PERSON,COFFEE,TIRES};
V bleached=col(0xffedd2),milk=col(0xfffbec),coal=col(0x1d2426),iron=col(0x334346),brass=col(0xbb8d45),red=col(0xd72416),cream=col(0xffeba9),tile=col(0xbf5731),navy=col(0x1a4160),pine=col(0x649034),aqua=col(0x0faaa8),saffron=col(0xffb329),limestone=col(0xe5ce9d),white=col(0xfff9e5),azure=col(0x25778a),lake=col(0x137e87);
V colors[]={red,saffron,azure,cream,navy,col(0x168f73),col(0xfff5dc),col(0xcc4364),col(0x3d7078)};
float peak(float x,float m,float w){return gauss((x-m)/w);}
struct Kit{
 Stage&S;
 V center;
 Axes R;
 V world(V q)const{return center+R(q);}
 void rect(V p,V x,V y,V c,int mat=PLASTER){
  auto pt=[&](V e){return Point{world(p+e),c,p+e,mat};};
  S.face(pt(x+y),pt(x-y),pt(-x-y),pt(y-x));
 }
 void box(V p,V w,V c,int mat=PLASTER){
  rect(p+X*w.x,Y*w.y,Z*w.z,c,mat);
  rect(p-X*w.x,Y*w.y,Z*w.z,c,mat);
  rect(p+Y*w.y,X*w.x,Z*w.z,c,mat);
  rect(p-Y*w.y,X*w.x,Z*w.z,c,mat);
  rect(p+Z*w.z,X*w.x,Y*w.y,c,mat);
  rect(p-Z*w.z,X*w.x,Y*w.y,c,mat);
 }
 void rod(V a,V b,float width,V c,int mat=IRON,int sides=6){
  S.pipe(1,sides,[&](float t){return Point{world(mix(a,b,t)),c,width,mat};});
 }
 void ball(V p,V w,V c,int mat=ENAMEL,int n=10){S.oval(world(p),w,c,mat,R,n);}
 void hoop(V p,V u,V v,float r,V c,int mat=ENAMEL){
  S.pipe(23,6,[&](float t){return Point{world(p+u*sin(TAU*t)+v*cos(TAU*t)),c,r,mat};});
 }
 void wheel(V p,float r){
  ball(p,V(r,r,r*.54f),coal,TIRES,15);
  ball(p,V(r*.58f,r*.58f,r*.58f),iron,CHROME,13);
 }
 void figure(float t,int i,float stride=1.f,float wave=0.f){
  float a=sin(t*7.9f+i*2.9f)*stride;
  V cloth=colors[(i+7)%9],pants=(i%2)?navy:iron,skin=(i%3)?col(0xcd8555):col(0x95592f);
  float bob=.036f*a*a;
  V hip(0,.744f+bob,0),shoulder(.054f,1.291f+bob,0);
  for(float s:{-1.f,1.f}){
   V root=hip+Z*(.122f*s);
   V knee=V(.148f*a*s+.075f,.399f+.054f*s*a,.144f*s);
   V foot=V(.291f*a*s,.132f+.066f*s*a,.146f*s);
   rod(root,knee,.109f,pants,PERSON);rod(knee,foot,.081f,pants,PERSON);
   ball(foot+V(.067f,-.031f,0),V(.14f,.076f,.089f),coal,PERSON,8);
   V upper=shoulder+Z*(.211f*s);
   V elbow=upper+V(-.202f*s*a-.071f,-.276f,.066f*s);
   V hand=elbow+V(.119f-.093f*a*s,-.244f,.007f*s);
   if(s>0.f){
    elbow+=V(.21f,.419f,.071f)*wave;
    hand+=V(.31f,.916f,.27f*sin(t*14.4f))*wave;
   }
   rod(upper,elbow,.087f,cloth,PERSON);rod(elbow,hand,.057f,skin,PERSON);
  }
  ball(mix(hip,shoulder,.49f),V(.197f,.373f,.254f),cloth,PERSON);
  V head=shoulder+V(.037f,.241f,0);
  ball(head,V(.157f,.18f,.145f),skin,PERSON);
  ball(head+V(-.043f,.104f,0),V(.176f,.123f,.17f),i%4?coal:cream,PERSON);
  if(i%3==0)ball(head+Y*.14f,V(.239f,.043f,.218f),saffron,PERSON);
 }
};
struct Quay:Kit{
 void facade(int id,float h,float breadth){
  RNG r{unsigned(id+483)};
  V walls[]={col(0xe5aa5d),col(0xf2dcae),col(0xe0805d),col(0xb6d1ac),col(0xffdd84)};
  V wall=walls[(id+10)%5],trim=colors[(id+11)%8],glaze=navy*.718f;
  float w=breadth;
  box(Y*(h*.5f),V(w,h*.5f,2.91f),wall);
  for(float y=.229f;y<h;y+=2.91f)box(V(0,y,2.969f),V(w,.103f,.131f),bleached);
  box(V(0,h,0),V(w+.027f,.146f,3.129f),bleached);
  for(float s:{-1.f,1.f}){
   V roof=V(0,h+.847f,s*1.59f);
   rect(roof,X*(w+.04f),V(0,-.831f,1.639f*s),tile,STONE);
   for(int z=0;z<7;++z){
    V p=V(0,h+1.688f-z*.258f,s*z*.483f);
    rod(p-X*w,p+X*w,.054f,tile*.819f,STONE);
   }
  }
  box(V(-w*.7f,h+1.567f,0),V(.26f,.746f,.276f),wall);
  box(V(-w*.7f,h+2.311f,0),V(.311f,.107f,.317f),tile);
  for(int i=0;i<3;++i){
   float x=(i-1)*w*.621f;
   box(V(x,1.297f,2.928f),V(w*.222f,1.226f,.027f),glaze,GLASS);
   box(V(x,.36f,2.976f),V(w*.233f,.112f,.316f),tile);
   for(float j=3.202f;j<h-1.23f;j+=2.91f){
    box(V(x,j+.838f,2.931f),V(w*.169f,.873f,.044f),bleached);
    box(V(x,j+.837f,2.979f),V(w*.136f,.738f,.031f),glaze,GLASS);
    rect(V(x,j+.837f,3.021f),X*.026f,Y*.74f,bleached);
    for(float s:{-1.f,1.f})box(V(x+s*w*.221f,j+.835f,2.976f),V(.136f,.794f,.057f),navy);
    if((id+i)%2){
     box(V(x,j,3.271f),V(.741f,.093f,.361f),bleached);
     rod(V(x-.748f,j+.641f,3.611f),V(x+.748f,j+.641f,3.611f),.037f,iron);
     for(int k=-3;k<=3;k++)rod(V(x+k*.229f,j+.641f,3.611f),V(x+k*.229f,j+.06f,3.611f),.021f,iron);
     ball(V(x,j+.29f,3.364f),V(.481f,.257f,.294f),pine,PINE);
    }
   }
  }
  for(int i=0;i<18;i++){
   V c=i%2?trim:white;
   V q=V((i-8.5f)*w/9,2.633f,3.607f);
   rect(q,X*w/18,V(0,-.283f,.641f),c,CANVAS);
   rect(q+V(0,-.397f,.641f),X*w/18,Y*.114f,c,CANVAS);
  }
 }
 void parasol(float width,V c){
  rod(V(0),Y*2.42f,.038f,iron);
  ball(Y*.752f,V(.588f,.073f,.591f),bleached);
  for(int i=0;i<12;++i){
   float a=i*TAU/12;
   auto q=[](float a){return V(cos(a),0,sin(a));};
   V p=Y*2.518f;
   V col=i%2?cream:c;
   Point tip{world(p),col,p,CANVAS};
   Point e1{world(p+q(a)*width-Y*.436f),col,p,CANVAS};
   Point e2{world(p+q(a+TAU/12)*width-Y*.436f),col,p,CANVAS};
   S.triangle(tip,e1,e2);
  }
  ball(Y*2.517f,V(.087f),white);
  for(int i=0;i<3;i++){
   float a=TAU*i/3;
   V p=V(.88f*cos(a),.553f,.88f*sin(a));
   box(p,V(.217f,.058f,.216f),c);
   rod(p,p-Y*.556f,.042f,iron);
  }
 }
 void tree(int i){
  RNG R{unsigned(731+i)};
  rod(V(0),Y*2.64f,.151f,twine(),STONE);
  V p=Y*2.67f;
  for(int j=0;j<14;j++){
   V b=R.v();
   V c=mix(col(0x266c4a),col(0x92bb3d),sat(.44f+b.y*.54f+R.s()*.27f));
   ball(p+b*V(.693f,.937f,.637f),V(R.span(.581f,.918f)),c,PINE,10);
  }
 }
 V twine()const{return col(0x72563c);}
 void street(){
  S.cast=false;
  box(V(0,-.261f,-4.f),V(45,.261f,8.99f),limestone,PAVE);
  rect(V(0,.031f,-4.27f),X*42,Z*2.36f,col(0x636363),ASPHALT);
  rect(V(0,.037f,.016f),X*42,Z*1.891f,col(0xcdb78a),PAVE);
  for(float d:{-1.f,1.f}){
   box(V(0,.085f,.713f*d),V(36,.039f,.061f),iron,RAIL);
   rect(V(0,.052f,-4.27f+2.161f*d),X*39,Z*.055f,white);
  }
  for(int i=-19;i<20;i++){
   float x=i*2.619f;
   rect(V(x,.054f,-4.271f),X*.656f,Z*.057f,white);
   box(V(i*1.61f,.153f,4.797f),V(.796f,.156f,.237f),bleached,STONE);
  }
  for(float offset:{-10.f,9.f}){
   for(int i=-4;i<5;++i)rect(V(offset,.065f,-4.27f+i*.506f),X*.933f,Z*.128f,white);
  }
  S.cast=true;
  box(V(0,-.679f,4.81f),V(41,.677f,.152f),col(0x856644),STONE);
  for(int i=-10;i<=10;i++){
   float x=i*3.61f;
   ball(V(x,.311f,4.793f),V(.153f,.228f,.157f),iron);
   box(V(x,.278f,4.79f),V(.22f,.03f,.21f),iron);
   if(i%3==0){
    rod(V(x,0,2.181f),V(x,5.532f,2.181f),.064f,iron);
    rod(V(x,5.439f,2.181f),V(x,5.276f,-.383f),.051f,iron);
    rod(V(x,4.342f,2.181f),V(x,5.286f,.63f),.033f,iron);
    rod(V(x,4.25f,2.181f),V(x,4.25f,3.58f),.049f,iron);
    ball(V(x,4.145f,3.58f),V(.174f,.178f,.194f),milk);
    ball(V(x,4.279f,3.58f),V(.251f,.132f,.279f),iron);
   }
  }
  rod(V(-38,5.298f,0),V(38,5.298f,0),.019f,iron);
 }
};
