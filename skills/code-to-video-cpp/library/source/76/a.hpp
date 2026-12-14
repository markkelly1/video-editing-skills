// A load-bearing diamond midsole, solved in shot coordinates on each footfall.
struct FilmA final: Stage{
 using Stage::Stage;
 enum { KNIT=100,SEAM,SOCK,SKIN,CELL,WEB,COAT,TREAD,LACE,CHALK,ROCK,SLAB,WALL,GRAVEL };
 V ink=rgb(0x242445),deep=rgb(0x111630),lime=rgb(0xd8ff20),purple=rgb(0x463671),orange=rgb(0xff4c1d),ice=rgb(0xf0ebd3),coral=rgb(0xff4c51);
 float force,arc,curl,posX,posY,angle,camera,heel,launch,land,press;
 M R;
 static constexpr int COLS=30,ROWS=4;
 V node[COLS+1][ROWS+1]{};
 float deck(float x)const{return x<=0.f?0.f:x>=3.071f?.576f:-1.38f;}
 float shoulder(float x)const{return .402f+.051f*gauss(x,-.886f,.562f)+.145f*gauss(x,.734f,.681f);}
 float width(float x)const{
   return shoulder(x)*sqrtf(max(.023f,1-pow4(sat((-x-1.002f)/.575f))-pow4(sat((x-.922f)/.735f))));
 }
 float curveFoot(float x)const{return .273f*sq(s(-1.132f,-1.665f,x))+.265f*sq(s(.78f,1.798f,x))+.049f*gauss(x,-.062f,.431f);}
 float sole(float x)const{return .385f+.106f*gauss(x,-1.112f,.552f)-.107f*s(-.14f,1.621f,x);}
 V step(float x,float y,float z=0)const{
   float bend=curl*sq(pos(x-.319f));
   return V{posX-1.13f,posY,0}+R*V{x+1.13f,y+bend,z};
 }
 float station(int i)const{return mix(-1.56f,1.642f,i/float(COLS));}
 V neutral(int i,int j)const{
  float x=station(i),v=j/float(ROWS);
  return step(x,curveFoot(x)+.046f+sole(x)*v);
 }
 void solve(){
  V rest[COLS+1][ROWS+1];
  for(int i=0;i<=COLS;i++)for(int j=0;j<=ROWS;j++){
    rest[i][j]=neutral(i,j);
    V q=rest[i][j];
    float depth=pos(deck(q.x)+.045f-neutral(i,0).y);
    q.y+=depth*(1-j/float(ROWS));node[i][j]=q;
  }
  // Pin the top to the last and project the mobile nodes to a unilateral
  // ground constraint every sweep. Adjacent rows can shear at each footfall.
  for(int k=0;k<14;k++){
    for(int ix=0;ix<COLS;ix++)for(int j=0;j<ROWS;j++){
      int i=k%2?COLS-1-ix:ix;
      int a=i+((i+j)&1),b=2*i+1-a;
      V d=node[b][j+1]-node[a][j];
      float m=len(d);
      V correction=d*((m-len(rest[b][j+1]-rest[a][j]))*.416f/max(.001f,m));
      node[a][j]+=correction;
      if(j+1<ROWS)node[b][j+1]=node[b][j+1]-correction;
    }
    for(int i=0;i<=COLS;i++)for(int j=0;j<ROWS;j++){
      V& q=node[i][j];
      float amount=pos(deck(rest[i][j].x)+.046f-rest[i][0].y);
      V goal=rest[i][j]+Y*(amount*(1-j/float(ROWS)));
      q=mix(q,goal,.222f);
      q.x=mix(q.x,goal.x,j?.17f:.793f);
      q.y=max(q.y,deck(q.x)+.046f+j*.024f);
      q.y=min(q.y,node[i][ROWS].y-.013f*(ROWS-j));
    }
  }
 }
 V atIndex(float x,int j)const{
   float index=clamp((x+1.56f)*COLS/3.202f,0.f,float(COLS));
   int i=min(COLS-1,int(index));return mix(node[i][j],node[i+1][j],index-i);
 }
 void lattice(){
  for(int j:{0,ROWS}){
    grid(j==ROWS?COAT:TREAD,132,24,[&](float u,float v){
      float a=tau*v,x=mix(-1.553f,1.635f,u),wide=width(x);
      V p=atIndex(x,j)+Z*((wide+.022f)*spow(cosf(a),.48f))+R*Y*((j?.054f:.047f)*spow(sinf(a),.5f));
      p.y=max(deck(p.x)+.001f,p.y);
      return Vertex{p,j?lime:deep,{x,v,float(j)}};
    },false,true);
  }
  for(int k=0;k<COLS;k++){
    float a=station(k),b=station(k+1);
    V p=atIndex((a+b)*.5f,0)-R*Y*.029f;
    p.y=max(deck(p.x)+.025f,p.y);
    block(TREAD,p,{.047f,.024f,width(.5f*(a+b))*.983f},k%5==0?orange:ink,.011f,R,1);
  }
  // The returns are moulded around the ends of both banks of cells.
  for(int i:{0,COLS}){
   float x=station(i),dir=i==0?-1.f:1.f;
   for(int k=0;k<ROWS;k++){
    grid(CELL,18,8,[&](float u,float v){
      V c=mix(node[i][k],node[i][k+1],v);
      float a=u*tau;
      return Vertex{c+R*V{dir*(.031f*spow(cosf(a),.61f)+.021f*sinf(pi*(k+v)/ROWS)),0,width(x)*spow(sinf(a),.42f)},lime,{x,v,0}};
    },true);
   }
   for(int j:{0,ROWS})ell(j?COAT:TREAD,node[i][j],{.039f,.045f,width(x)+.018f},j?lime:deep,R,20);
  }
  if(control){
    grid(CELL,121,38,[&](float u,float v){
      float x=mix(-1.548f,1.631f,u),a=v*tau;
      V p=mix(atIndex(x,0),atIndex(x,ROWS),.5f+.5f*spow(sinf(a),.41f))+Z*(width(x)*spow(cosf(a),.34f));
      return Vertex{p,lime,{x,v,1}};
    },false,true);
    return;
  }
  for(int i=0;i<COLS;i++)for(int j=0;j<ROWS;j++){
   int k=i+((i+j)&1),m=2*i+1-k;
   V a=node[k][j],b=node[m][j+1];
   float x0=station(k),x1=station(m);
   float rest=len(neutral(m,j+1)-neutral(k,j));
   float load=sat(1-len(b-a)/rest);
   for(float side:{-1,1}){
    float w0=width(x0),w1=width(x1);
    V tangent=norm(b-a),perp=norm(cross(Z,tangent));
    grid(WEB,12,8,[&](float u,float v){
     float q=v*1.089f-.0445f;float w=mix(w0,w1,v);
     float z=.109f*spow(cosf(u*tau),.264f);
     float depth=.019f*(1+.37f*pow4(2*v-1)+.176f*load);
     V p=mix(a,b,q)+Z*(side*(w-.107f+z))+perp*(spow(sinf(u*tau),.311f)*depth+load*.049f*sinf(v*pi)*((i+j)%2?1:-1));
     float fade=s(-.098f,.101f,z);
     V c=mix(rgb(0x91ac0b),lime,fade);
     return Vertex{p,c,{mix(x0,x1,v),z,load}};
    },true);
   }
   if(j>0)bar(CELL,a-Z*(width(x0)-.064f),a+Z*(width(x0)-.064f),.022f,lime*.688f,7);
  }
 }
 V shoe(float x,float y,float z)const{return step(x,curveFoot(x)+sole(x)+.071f+y,z);}
 float upperHeight(float x)const{
   return .227f+.48f*s(.572f,-.621f,x)+.224f*gauss(x,-.439f,.426f)-.151f*s(1.063f,1.607f,x);
 }
 V upper(float x,float a)const{
   float profile=upperHeight(x)*spow(cosf(a),.679f);
   float z=width(x)*.985f*spow(sinf(a),.79f);
   return shoe(x,profile*(1-.046f*force),z);
 }
 void sneaker(){
   grid(KNIT,127,87,[&](float u,float v){
    float x=mix(-1.491f,1.546f,u),a=(v-.5f)*3.224f;
    V c=mix(ink,purple,s(-1.22f,.27f,x));
    return Vertex{upper(x,a),c,{x,a,0}};
   });
   // Toe and heel counters, stitched suede and bonded reflectors.
   for(float j:{1,-1}){
    grid(SKIN,33,22,[&](float u,float v){
     float x=mix(-1.516f,-.789f-.372f*u-.152f*sinf(pi*u),v);
     V p=upper(x,j*mix(1.58f,.311f,u))+R*V{-.018f,.008f,.016f*j};
     return Vertex{p,purple,{x,u,0}};
    });
    for(int k=0;k<3;k++)tube(SEAM,58,7,[&](float u){float x=mix(-1.451f,1.485f,u);return upper(x,j*(1.499f-.078f*k))+R*V{0,.009f,.019f*j};},k==0?ice:deep,.009f);
    for(int k=0;k<3;k++){
      grid(COAT,30,5,[&](float u,float v){
       float x=-.781f+.142f*k+u*(.293f+.108f*k)+.029f*v;
       float a=1.37f-u*(.783f-.086f*k);
       return Vertex{upper(x,j*a)+R*V{0,.014f,.031f*j},k==2?orange:ice,{x,u,0}};
      });
    }
    grid(SKIN,47,12,[&](float u,float v){
      float x=mix(-.623f,.622f,u),a=.389f+.224f*v+.051f*sinf(4*u);
      return Vertex{upper(x,j*a)+R*V{0,.021f-.032f*s(.931f,1,u),j*.012f},deep,{x,v,0}};
    });
    for(int k=0;k<6;k++){
      float x=-.526f+.214f*k;
      V p=upper(x,j*.518f)+R*V{0,.025f,j*.023f};
      V n=norm(V{.241f,.894f,j*.431f});
      disc(SEAM,p,R*n,.063f,.013f,k==0?orange:ink,.007f,17);
      ring(METAL,p+R*n*.017f,orient(R*n),.041f,.009f,ice,20,6);
      if(k<5||j>0)tube(LACE,25,8,[&](float u){
        float y=x+(k==5?0.f:.214f*u);
        return upper(y,j*.518f*(1-2*u))+R*V{0,.031f+(.05f+.018f*j)*sinf(pi*u),.021f*j*(1-2*u)};
      },k<2?orange:ice,.021f);
    }
    tube(COAT,45,7,[&](float u){float x=mix(.644f,1.351f,u);return upper(x,j*(.86f+.394f*u))+R*V{0,.01f,j*.018f};},orange,.014f,.009f);
   }
   grid(SKIN,28,42,[&](float u,float v){
     float a=mix(-1.543f,1.543f,v);
     float x=mix(1.357f-.288f*sq(sinf(a)),1.616f,u);
     V q=upper(x,a)+R*V{.003f,.01f,.012f*sinf(a)};
     return Vertex{q,ink,{x,a,0}};
   });
   tube(SEAM,58,6,[&](float v){
      float a=mix(-1.49f,1.49f,v);
      float x=1.38f-.288f*sq(sinf(a));
      return upper(x,a)+R*V{0,.013f,.015f*sinf(a)};
   },purple,.005f);
   for(float j:{-1,1})for(int k=0;k<9;k++){
     float a=j*(.637f+.091f*k);
     float x=-1.243f+.208f*sq(k/8.f);
     V q=upper(x,a)+R*V{-.015f,.011f,.021f*j};
     disc(SEAM,q,R*norm(V{-.18f,cosf(a),sinf(a)}),.012f,.004f,deep,.002f,12);
   }
   for(float j:{-1,1})ell(SKIN,upper(j<0?-1.457f:1.49f,0)+R*V{0,j<0?-.361f:-.052f,0},j<0?V{.106f,.347f,.287f}:V{.152f,.076f,.276f},j<0?purple:ink,R,34);
   // Elastic collar fitted around a ribbed sock and calf.
   V ankle=shoe(-.959f,.686f,0);
   M tibia=rz(.171f-.361f*force-.349f*launch+.412f*land+.18f*gauss(t,.101f,.111f))*R;
   grid(SOCK,112,76,[&](float u,float v){
     float a=u*tau,d=v*2.364f-.146f;
     float rad=.314f+.054f*gauss(d,.174f,.187f)+.121f*s(.629f,1.718f,d);
     float rib=.004f*cosf(a*47);
     V p=ankle+tibia*V{(rad+.053f+rib)*cosf(a)-.058f*s(.34f,1.49f,d),d,(rad+rib)*sinf(a)};
     return Vertex{p,deep,{a,d,0}};
   },true);
   tube(SEAM,68,12,[&](float u){float a=u*tau;return ankle+R*V{.438f*cosf(a),.058f+.127f*cosf(a),.365f*sinf(a)};},purple,.066f);
   tube(LACE,51,10,[&](float u){return ankle+R*bez(V{-.412f,-.088f,0},V{-.763f,.225f,.052f},V{-.524f,.421f,-.041f},V{-.369f,.022f,-.103f},u);},orange,.041f);
 }
 void track(){
  block(ROCK,{-3.5f,-.703f,0},{3.5f,.703f,2.9f},rgb(0x38353e),.032f,{},4);
  block(ROCK,{6.571f,-.427f,0},{3.5f,1.003f,2.9f},rgb(0x474149),.032f,{},4);
  block(SLAB,{1.473f,-1.53f,0},{7.f,.15f,4.6f},rgb(0x161729),.023f);
  block(WALL,{4.06f,-.289f,-5.36f},{11.45f,5.29f,.256f},rgb(0x612f30),.016f);
  for(int i=-4;i<12;i++){
    V center={i*1.423f,-.289f,-4.91f};
    block(WALL,center,{.705f,5.31f,.41f},i%3?rgb(0xb75c51):rgb(0x82485c),.045f);
    for(float j:{-1,1})bar(SLAB,center+V{j*.549f,-1.1f,.41f},center+V{j*.549f,3.5f,.41f},.039f,deep,8);
    for(float j:{-1,1})block(BRIGHT,center+V{.017f,1.731f+.089f*j,.414f},{.692f,.031f,.023f},V{381,183,83},.01f);
  }
  for(float j:{1,-1}){
    V p=j<0?V{-.141f,-.002f,0}:V{3.209f,.574f,0};
    block(CHALK,p,{.067f,.006f,2.861f},orange,.004f);
    for(int i=-12;i<=12;i++)block(CHALK,p+V{j*.099f,.0f,.221f*i},{i%4?.024f:.051f,.006f,.011f},ice,.004f);
  }
  for(int i=0;i<154;i++){
   float t0=i<119?.254f:.835f;
   float u=(t-t0-.036f*rnd(i+19))/.246f;
   float x=i<119?-.135f:3.216f,y=deck(x);
   if(u<0||u>1.18f)continue;
   float r=.006f+.021f*sq(rnd(i+353));
   V p={x-.391f*bipolar(i+17)+u*.691f*bipolar(i+731),y+.742f*(.12f+.76f*rnd(i+113))*pos(4*u*(1-u))-.372f*pos(u-.78f),bipolar(i+37)*.68f};
   if(p.y<deck(p.x))continue;
   ell(GRAVEL,p,{r*1.26f,r,r*.66f},mix(rgb(0x443839),ice,rnd(i)*.66f),rx(19*u+i),6,.183f);
  }
 }
 void setup()override{
   launch=s(.519f,.839f,t);land=s(.826f,.957f,t);
   heel=s(.233f,.327f,t)*s(.593f,.481f,t);
   force=heel+.789f*gauss(t,.872f,.044f);
   float fly=sat((t-.51f)/.343f);
   posX=.889f-1.187f*sq(sat((.254f-t)/.254f))+3.758f*launch+.31f*s(.971f,1.079f,t);
   posY=.813f*pos(.254f-t)/.254f-.313f*heel+1.308f*4*fly*(1-fly)+.576f*launch-.19f*gauss(t,.877f,.034f)+.371f*s(.952f,1.075f,t);
   angle=.163f+.073f*gauss(t,.135f,.085f)-.156f*heel-.347f*gauss(t,.699f,.093f)-.143f*land;
   curl=.082f*gauss(t,.56f,.069f)+.031f*heel;
   R=rz(angle);
   solve();
   float zoom=s(.127f,.342f,t)*s(.629f,.472f,t);
   V target={posX-.781f*zoom,.672f+.737f*posY-.512f*zoom,.073f};
   V eye=target+V{-1.171f+1.956f*s(.119f,.773f,t),.722f-.581f*zoom-.843f*gauss(t,.688f,.115f),5.487f-.694f*zoom};
   view(eye,target,4.51f-2.041f*zoom+.587f*gauss(t,.69f,.126f),target,27.5f,-.049f+.11f*gauss(t,.364f,.149f));
   sun({-.784f,1,.723f},{posX,.521f+posY,0},5.262f);
   grain=2.05f;vignette=.432f;keep=.583f;bloom=.042f;ambient=.242f;fill=.197f;
   key={1.01f,.961f,.85f};edge={.82f,.739f,.935f};sky=rgb(0xabc8fa);ground=rgb(0xb57666);
   fogColour=rgb(0xc66a63);fogStart=1.587f;fogEnd=7.391f;fogAmount=.332f;softness=.047f;
   track();lattice();sneaker();
 }
 V material(int m,V p,V n,V e,V c,V uv,int x,int y,float z)override{
   if(dot(n,e)<0)n=-n;
   float rim=pow4(1-sat(dot(n,e)));
   if(m==CELL||m==WEB){
    float a=ao(x,y,n,z),l=shade(p,n);
    float rough=noise2(uv.x*216,uv.y*319);
    float k=sat(dot(n,lamp)*.7f+.32f);
    float inner=m==WEB?s(.03f,.103f,uv.y):.469f;
    V out=c*((.447f+.524f*k+.188f*inner+.047f*rough)*(.477f+.523f*a)*(.72f+.28f*l));
    return out+V{57,71,6}*(.587f*inner+.429f*rim);
   }
   if(m==KNIT||m==SOCK){
     float u=uv.x*49,v=uv.y*32;
     float stitch=s(.16f,.036f,cyc(u+.26f*sinf(5*v)))+.44f*cosf(v*tau);
     if(m==SOCK){
      stitch=cosf(uv.x*47)+.37f*cosf(uv.y*194);
      float band=s(.031f,.023f,abs(uv.y-.486f))+.81f*s(.049f,.033f,abs(uv.y-.634f));
      c=mix(c,lime,band);
     }
     float grain=noise2(uv.x*173,uv.y*113);c=c*(1+.191f*stitch+.143f*grain);
     n=norm(n+V{.054f*grain,.091f*stitch,.017f*grain});
   }
   if(m==COAT)c=c*(1+.025f*noise2(uv.x*132,uv.y*51));
   if(m==ROCK||m==WALL||m==SLAB){
     float grit=noise(p*153),d=noise(p*45),h=noise(p*4);
     c=c*(.884f+.181f*grit+.198f*d+.12f*h);
     n=norm(n+V{.127f*d,.099f*grit,.096f*h});
     if(m==WALL)return c*(.681f+.211f*sinf(p.x*4.33f+p.y*3.31f)+.237f*s(.2f,.7f,p.y));
   }
   if(m==LACE||m==SEAM)c=c*(1+.166f*sin(uv.z*301)+.076f*noise(uv*241));
   if(m==TREAD)c=c*(1+.086f*noise(p*196));
   return Stage::material(m==BRIGHT?BRIGHT:(m==METAL?METAL:MATTE),p,n,e,c,uv,x,y,z);
 }
};
