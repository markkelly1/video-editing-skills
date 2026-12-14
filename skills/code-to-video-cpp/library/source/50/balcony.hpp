namespace balcony{
 const V navy=rgb(0x172441),violet=rgb(0x272449),blue=rgb(0x2f6292),sea=rgb(0x278683),
   cream=rgb(0xfff3d5),white=rgb(0xfffcee),skin=rgb(0xffd3ae),rose=rgb(0xff8884),
   ochre=rgb(0xf5a852),red=rgb(0xf73943),green=rgb(0x588735),gold=rgb(0xffcb50),
   dark=rgb(0x231a35),hair=rgb(0x212746),elder=rgb(0x776778),wall=rgb(0xffdb9c);
 float floorAt(int k){return 2.734f*k;}
 V horizon(V d){
   float y=sat(.21f+d.y*1.621f);
   V c=mix(V{313,267,186},rgb(0x188ee0),s(-.182f,1.187f,y));
   V cloud=d*V{6,11,9};
   float p=noise(cloud)+.37f*noise(cloud*2.73f)+.17f*noise(cloud*7);
   float body=s(.11f,.178f,p+.394f*(1-y));
   c=mix(c,mix(rgb(0x9eceef),V{369,331,261},s(0,.321f,d.y+.231f*p)),body);
   return c+V{226,162,92}*pow8(sat(dot(d,norm(V{-.42f,.56f,-1}))));
 }
 V paint(Stage& d,int m,V p,V n,V eye,V col,V uv,float z){
   float cosine=dot(n,d.lamp),view=dot(n,eye);
   if(m==IRIS){
     // A curved, pointed eye surface carries an iris and the independently moving sky reflection.
     float x=uv.x,y=uv.y,r=sqrtf(x*x+y*y),a=atan2f(y,x);
     V sclera=mix(white,rgb(0x9286ad),.62f*s(.32f,.56f,y));
     V iris=mix(rgb(0x3f3b98),rgb(0x36cbe3),s(.349f,-.521f,y));
     iris=iris*(.959f+.089f*sinf(32*a)+.052f*cosf(a*18));
     if(col.x>150)iris=mix(rgb(0x48253a),rgb(0xc17748),s(.359f,-.572f,y));
     iris=mix(iris,navy,s(.742f,.921f,r));
     iris=mix(iris,dark,s(.562f,.437f,r));
     V c=mix(iris,sclera,s(.96f,1.018f,r));
     float glint=s(.253f,.198f,len(V{x+.321f,y-.476f,0}))+s(.131f,.076f,len(V{x-.447f,y-.157f,0}));
     float band=s(.101f,.047f,abs(y-.331f-x*.29f-uv.z));
     c=mix(c,rgb(0x73baff),.591f*band*s(1,.7f,r));
     c+=V{365,378,441}*glint;
     return c;
   }
   if(m<=DECOR){
      float dust=.057f*noise(p*V{18,24,17})+.047f*noise(p*6);
      float h=s(-.021f,.056f,cosine),level=.67f+.19f*n.y+.17f*h;
      V glaze=col*(level+dust);
      if(m==PANE){
        glaze=mix(glaze,rgb(0x9cd8ea),.492f+.317f*sin(p.y*3+p.x*.22f));
        glaze+=V{234,162,133}*pow8(sat(dot(eye,norm(V{-.29f,.494f,1}))));
      }
      if(m==SET||m==DECOR){
        float shadowed=d.shade(p,n);
        glaze=mix(glaze*.71f+V{3,14,41},glaze+V{14,9,3},s(.33f,.69f,shadowed));
      }
      return mix(glaze,rgb(0xaadcf3),.646f*s(.4f,16.f,z-d.focus));
   }
   float key=d.shade(p,n);
   float lit=s(.31f,.59f,key)*s(-.321f,-.246f,cosine);
   V shadow=col*V{.59f,.62f,.784f}+V{13,11,29};
   if(m==SKIN){
      shadow=col*V{.882f,.753f,.742f}+V{2,0,16};
      float hot=s(0,.24f,cosine);
      return mix(shadow,col,lit)+V{78,49,25}*s(.237f,.113f,view)*hot;
   }
   if(m==EYE)return col;
   V res=mix(shadow,col,lit);
   if(m==HAIR){
      float shine=s(.077f,.029f,abs(uv.y-.43f-.048f*cosf(uv.x*9)));
      float stripe=s(.671f,.836f,cosine);
      res+=V{71,73,111}*(.631f*shine*key+.297f*stripe);
      res+=V{171,105,69}*s(.194f,.106f,view)*s(-.11f,.23f,cosine);
   }
   if(m==METAL){
      float h=reflect(-eye,n).y;
      res+=V{156,153,124}*(.16f*s(-.3f,.4f,h)+.73f*s(.148f,.013f,abs(h-.319f)));
   }
   if(m==LEAF||m==PAINT){
      res+=V{34,21,2}*s(.268f,.092f,view);
   }
   return res;
 }
 void foliage(Stage& d,V p,float size,int seed){
   for(int i=0;i<15;i++){
      float a=2.399f*i,b=.1f+.76f*rnd(seed+i);
      V dir{cosf(a),b,sinf(a)};
      V q=p+dir*(size*(.312f+.523f*rnd(i*3+seed)));
      V c=mix(rgb(0x2b6270),rgb(0xa3bf4c),rnd(i*114+seed));
      d.ell(DECOR,q,{size*.216f,size*.267f,size*.287f},c,ry(a),8,.132f);
      if(i%5==2)d.ell(PANE,q+V{.083f,.023f,.041f},gray(size*.107f),rose,{},8);
   }
 }
 void linen(Stage& d,V a,V b,float time,int seed){
    auto arc=[&](float t){return mix(a,b,t)-Y*(.437f*sin(pi*t));};
    d.tube(DECOR,24,6,arc,navy,.013f);
    for(int i=0;i<7;i++){
       float at=.061f+.129f*i;
       V col=i%3==1?rgb(0x76cbd9):i%3==2?rgb(0xffca87):white;
       float L=.604f+.49f*rnd(i+31*seed);
       d.grid(DECOR,18,12,[&](float u,float v){
           float wave=sin(time*3.141f-.631f*i+v*1.831f);
           V q=arc(at+.083f*u);
           q+=V{.274f*wave*v,-L*v+.033f*sin(5*u+v*3.8f)*v,.118f*cosf(u*13+wave*.9f)*(.217f+v)+.281f*v*wave};
           V dye=i%3!=0&&v>.836f&&v<.93f?cream:col;
           return Vertex{q,dye,q};});
       for(float x:{at,at+.083f}){
         V q=arc(x);
         d.bar(DECOR,q-Y*.067f,q+Y*.097f,.019f,ochre,7);
       }
    }
 }
 void tower(Stage& d,V p,float w,float high,V c,int seed){
   d.box(DECOR,p+Y*(high*.5f),{w*.5f,high*.5f,1.16f},c);
   for(int j=0;j<int(high/1.61f);j++){
      for(int i=-1;i<2;i++){
        V q=p+V{.287f*i*w,.94f+j*1.61f,1.166f};
        d.box(PANE,q,{.099f*w,.449f,.043f},rnd(i+j*142+seed)<.35f?blue:navy);
        d.box(DECOR,q+Z*.061f,{.018f,.464f,.021f},cream);
        d.box(DECOR,q+V{0,-.473f,.061f},{.118f*w,.043f,.105f},cream);
      }
   }
   V q=p+Y*high;
   for(int j:{-1,1})d.box(DECOR,q+V{0,.147f,.611f*j},{w*.541f,.083f,.772f},seed%2?rgb(0xd1694b):blue,rx(.273f*j));
   d.box(DECOR,q+V{.316f*w,.328f,0},{.166f,.39f,.153f},c);
   V aerial=q+V{-.211f*w,0,.341f};
   d.bar(DECOR,aerial,aerial+Y*1.183f,.017f,violet,5);
   for(int k=0;k<4;k++)d.bar(DECOR,aerial+Y*(.94f+.118f*k)-X*.213f,aerial+Y*(.94f+.118f*k)+X*.213f,.013f,violet,5);
 }
 void street(Stage& d,float f){
   for(int i=-6;i<=6;i++)for(int j=-12;j<=3;j++){
     V q{i*.682f+(j%2)*.341f,-.058f,j*.57f};
     d.box(SET,q,{.339f,.059f,.283f},mix(rgb(0xcfa078),rgb(0xffdcaa),rnd(59*i+j)));
   }
   for(int j=-6;j<5;j++)for(int k:{-1,1}){
     d.box(SET,{k*1.881f,.043f,.716f*j},{.419f,.061f,.356f},rgb(0xe4c5a9));
     d.box(DECOR,{k*1.437f,.044f,.716f*j},{.037f,.086f,.356f},navy);
   }
   for(int j:{-1,1})for(int i=0;i<5;i++){
     V base{j*(1.694f+.084f*sinf(5*i)),.11f,-2.67f+i*.611f};
     d.solid(DECOR,base,base+Y*.34f,.128f,rgb(0xc24d37),.219f,14);
     d.ring(DECOR,base+Y*.337f,rx(pi*.5f),.218f,.028f,ochre,19,6);
     foliage(d,base+Y*.389f,.313f,i+j*93);
   }
   for(int i=-3;i<=3;i++)tower(d,{3.49f*i,0,-13.462f},3.2f,4.38f+1.35f*bipolar(i+49),i%2?wall:cream,i);
   for(int i=-2;i<=2;i++){
     tower(d,{i*3.39f,0,-8.87f},3.32f,3.71f+1.33f*bipolar(i+23),i%2?rgb(0xf29773):wall,i);
     foliage(d,{3.41f*i,2.719f,-6.424f},1.037f,i);
   }
   for(int j:{-1,1}){
      V base{j*3.627f,0,-3.301f};
      tower(d,base,2.43f,6.371f+j*.764f,rgb(0xffc384),j);
      foliage(d,base+V{-.811f*j,2.419f,.97f},1.19f,42+j);
   }
   V pole{-1.978f,0,-2.499f};
   d.solid(DECOR,pole,pole+Y*8.117f,.13f,rgb(0x604f53),.083f,10);
   for(int i=0;i<5;i++){
      V q=pole+V{0,6.797f+i*.287f,0};
      d.box(DECOR,q,{.549f,.038f,.063f},dark);
      for(int k:{-1,1}){
        V p=q+V{.449f*k,.066f,0};
        d.ell(DECOR,p,{.058f,.149f,.053f},cream,{},10);
        d.tube(DECOR,29,5,[&](float u){return p+V{u*12,1.471f*u-(.739f+.109f*i)*sin(pi*u),-u*(4.117f+.141f*i)};},navy,.009f);
      }
   }
   linen(d,{-4.261f,4.613f,-1.872f},{3.181f,5.936f,-3.076f},f/24,1);
   linen(d,{-3.641f,7.183f,-3.144f},{3.551f,8.118f,-3.571f},f/24,3);
   for(int k:{-1,1}){
     V p{k*2.739f,0,-1.941f};
     d.bar(SET,p,p+Y*2.411f,.083f,rgb(0x683a32),10,.048f);
     for(int t=0;t<5;t++)d.bar(SET,p+Y*1.41f,p+V{.729f*bipolar(17*t),2.381f,.391f*bipolar(13*t)},.039f,rgb(0x683a32),7,.017f);
   }
   V shell{2.382f,4.08f,0};
   d.box(SET,shell,{.218f,4.092f,3.441f},wall);
   for(int j=1;j<=2;j++){
      float h=floorAt(j);
      V p{1.467f,h,0};
      d.box(SET,p,{.842f,.084f,1.187f},cream);
      d.box(SET,p+Y*.102f,{.832f,.021f,1.176f},rgb(0xd37c53));
      d.box(PANE,p+X*.649f+Y*1.084f,{.047f,1.021f,.792f},navy);
      for(int i=-1;i<=1;i++)d.box(SET,p+V{.569f,1.088f,.786f*i},{.031f,1.071f,.041f},cream);
      for(int k=-7;k<=7;k++){
        V q=p+V{-.826f,0,.152f*k};
        d.bar(METAL,q,q+Y*1.187f,.019f,sea,7);
        if(k%3==0){
           d.ring(METAL,q+Y*.841f,ry(pi*.5f),.143f,.016f,sea,21,6);
        }
      }
      for(float y:{.119f,1.113f,1.193f}){
         d.bar(METAL,p+V{-.826f,y,-1.184f},p+V{-.826f,y,1.184f},.033f,sea,9);
         d.bar(METAL,p+V{-.826f,y,1.184f},p+V{.751f,y,1.184f},.033f,sea,9);
      }
      for(int k=-4;k<=4;k++){
         V a=p+V{.181f*k,.122f,1.168f};
         d.bar(METAL,a,a+Y*1.064f,.018f,sea,6);
      }
      V flowerbox=p+V{-.457f,.989f,1.189f};
      d.box(SET,flowerbox,{.417f,.106f,.116f},rgb(0xa94e39));
      for(int k=0;k<4;k++)foliage(d,flowerbox+V{.198f*k-.294f,.092f,0},.181f,21+k);
   }
 }
 struct Portrait{
   V p;M B;
   V shape(float y,float sine,float cosine)const{
      float r=sqrtf(max(.000001f,1-y*y));
      float jaw=.93f+.093f*y-.197f*powf(sat(-y),1.24f);
      return {.276f*r*sine*jaw,.336f*y,.239f*r*cosine+.097f*sq(sat(-y))-.019f*sq(sat(y))};
   }
   V front(float x,float y,float z=0)const{
      float v=y/.336f,r=shape(v,1,0).x,u=clamp(x/max(.001f,r),-.9999f,.9999f);
      return p+B*(shape(v,u,sqrtf(1-u*u))+Z*z);
   }
 };
 void lock(Stage& d,V a,V b,V c,V e,V axis,float width,V pigment){
   d.loft(HAIR,19,9,[&](float t){
       V p=bez(a,b,c,e,t);
       float h=powf(max(.0001f,sin(pi*t)),.684f)*(1.17f-.943f*t);
       return Vertex{p,pigment,{h*width,.042f*h,0}};
   },axis,.561f);
   // Set a common highlight break along each lock, independent of its length.
   int base=d.verts.size()-200-19*9*6;
   for(int i=0;i<19;i++){
      for(int k=0;k<6*9;k++){
        Vertex& v=d.verts[base+200+i*54+k];
        v.uv.y=(i+.5f)/19.f;
      }
   }
 }
 void face(Stage& d,V p,M B,float f,int role,float tilt,float shock,float blink,float smile,float glance,float air){
   bool older=role==2,floral=role==0;
   Portrait skull{p,B};
   V flesh=older?rgb(0xf9bc96):skin,mane=older?elder:floral?hair:rgb(0x653149);
   auto P=[&](float x,float y,float z){return p+B*V{x,y,z};};
   auto Q=[&](float x,float y,float z=.003f){return skull.front(x,y,z);};
   d.grid(SKIN,48,34,[&](float u,float v){
      V q=skull.shape(v*2-1,sinf(u*tau),cosf(u*tau));
      float blush=bell((abs(q.x)-.164f)/.09f)*bell((q.y+.064f)/.047f);
      return Vertex{p+B*q,mix(flesh,rose,blush*(.293f+.142f*shock)),q};},true);
   float open=max(.027f,1-blink);
   float flutter=bell((f-91)/6.91f);
   for(int j:{-1,1}){
     d.ell(SKIN,P(.253f*j,-.038f,.004f),{.039f,.069f,.034f},flesh,B*rz(-j*.286f),17);
     flourish(d,P(.242f*j,-.008f,.033f),P(.291f*j,.038f,.044f),P(.292f*j,-.081f,.027f),P(.256f*j,-.076f,.029f),rgb(0xbc655e),.0051f);
     if(!floral)d.ell(METAL,P(j*.262f,-.111f,.019f),gray(.017f),gold,B,12);
     float size=control?.699f:1.f;
     float halfX=.078f*size,halfY=(.049f+.009f*shock-.017f*older-.005f*flutter)*size;
     float centre=.103f*j,base=.009f+.01f*smile;
     float slant=(older?.018f:.009f)*(1-.46f*smile);
     auto eye=[&](float u,float v,float depth){
       float x=centre+j*halfX*u,arc=powf(max(.00001f,1-u*u),control?.713f:.833f);
       float y=base+slant*u+arc*halfY*(v*open-.46f*(1-open))+.005f*(1-u*u);
       return Q(x,y,depth+(.016f*arc*max(0.f,1-v*v))*open);
     };
     if(open>.051f){
       d.grid(control?EYE:IRIS,28,13,[&](float u,float v){
         float x=u*2-1,y=v*2-1;
         V coord{(x*j-.33f*glance+.056f*j)*1.913f,(y*open*(1-x*x)+slant*x/halfY-.221f*tilt)*1.224f,
         .353f*cosf((f-62)*.087f)+.041f*j};
         V natural=mix(white,older?rgb(0x6a462c):rgb(0x204b59),s(.74f,.603f,sq(coord.x)+sq(coord.y)));
         natural=mix(natural,dark,s(.54f,.22f,sq(coord.x)+sq(coord.y)));
         natural+=V{169,182,187}*s(.044f,.01f,sq(coord.x+.29f)+sq(coord.y-.271f));
         return Vertex{eye(x,y,.009f),control?natural:older?ochre:blue,coord};
       });
     }
     d.loft(INK,19,8,[&](float t){
        float u=t*2-1;
        V q=eye(u,1,.013f);
        float r=(control?.0029f:.0073f)*powf(max(.0001f,sinf(t*pi)),.411f)*(.631f+.681f*t);
        return Vertex{q,dark,{r,r*.556f,0}};
     },B.z);
     if(!control){
        V corner=eye(.821f,1,.013f);
        flourish(d,corner,corner+B*V{.015f*j,-.005f,.002f},corner+B*V{.037f*j,.009f,-.021f},corner+B*V{.046f*j,.026f,-.039f},dark,.0053f);
        flourish(d,eye(-.781f,-1,.011f),eye(-.373f,-1,.011f),eye(.477f,-1,.013f),eye(.928f,-1,.009f),rgb(0x813c46),.0031f);
        flourish(d,eye(-.87f,1,.011f)+B.y*.013f,eye(-.283f,1,.012f)+B.y*.016f,eye(.454f,1,.011f)+B.y*.012f,eye(.933f,1,.006f)+B.y*.008f,rgb(0xbc6662),.0021f);
     }
     float y=.093f+.017f*shock+.008f*smile,anger=older?.056f-.042f*smile:-.006f;
     flourish(d,Q(j*.029f,y-anger*.38f,.006f),Q(j*.079f,y+.039f,.011f),Q(j*.142f,y+.031f,.018f),Q(j*.211f,y+.022f+anger*.41f,.007f),mane,.009f);
     for(int k=0;k<3;k++){
        float x=j*(.13f+.02f*k),y=-.069f+.005f*k;
        flourish(d,Q(x,y,.003f),Q(x+.014f,y+.013f,.006f),Q(x+.014f,y+.019f,.007f),Q(x+.019f,y+.022f,.003f),rgb(0xe2766c),.002f+.001f*shock);
     }
     if(older){
        V e=Q(centre,-.043f,.047f);
        M E=B*ry(.267f*j)*rx(.197f);
        d.ring(METAL,e,E,.094f,.0047f,violet,30,7);
        d.bar(METAL,e+E.x*(j*.094f),P(j*.262f,-.009f,.007f),.0044f,violet,6);
     }
   }
   if(older)d.bar(METAL,Q(-.018f,-.049f,.068f),Q(.018f,-.049f,.068f),.0046f,violet,7);
   d.grid(SKIN,14,12,[&](float u,float v){
     float r=.068f*powf(sat(1-abs(v-.29f)*1.4f),1.8f);
     float x=.034f*(u*2-1),y=-.106f+.172f*v;
     float depth=r*powf(max(.001f,sinf(pi*u)),1.46f)*s(0,.22f,v);
     return Vertex{Q(x,y,depth),flesh,{x,y,depth}};
   });
   flourish(d,Q(-.016f,-.084f,.018f),Q(-.014f,-.092f,.041f),Q(.004f,-.093f,.06f),Q(.017f,-.089f,.023f),rgb(0x96494c),.0028f);
   float w=.044f+.028f*smile-.012f*shock,h=.012f*shock-.029f*smile;
   flourish(d,Q(-w,-.137f,.009f),Q(-.027f,-.141f+h,.018f),Q(.036f,-.141f+h,.017f),Q(w,-.139f,.009f),rgb(0x652e49),.0051f);
   if(shock>.073f&&!older)d.ell(INK,Q(.001f,-.146f,.01f),{.023f,.011f*shock,.003f},rgb(0x713549),B*rx(.24f),13);
   flourish(d,Q(-.016f,-.174f,.002f),Q(-.007f,-.181f,.003f),Q(.016f,-.18f,.003f),Q(.026f,-.17f,.003f),rgb(0xe39474),.0021f);
   d.ell(HAIR,P(0,.093f,-.096f),{.303f,.316f,.256f},mane,B,35);
   if(older||!floral)d.ell(HAIR,P(0,.238f,-.327f),{.174f,.18f,.159f},mane,B,24);
   if(control){
     d.ell(HAIR,P(0,.233f,.016f),{.292f,.171f,.235f},mane,B,27);
     for(int j:{-1,1})d.ell(HAIR,P(.242f*j,.124f,.02f),{.052f,.174f,.084f},mane,B*rz(j*.067f),19);
   }else{
     float wiggle=.014f*sin(.171f*f)+.092f*air;
     for(int k=0;k<12;k++){
       float t=(k-5.5f)/5.51f;
       float x=.286f*t;
       float rootX=.08f*t+.067f;
       float length=older?.127f:.219f+.079f*rnd(k*17);
       float drift=wiggle*(1-.413f*t)+.064f*sinf(3.681f*k);
       float z=.255f-.128f*t*t;
       V a=P(rootX,.328f,-.109f),b=P(x*.73f,.538f-.128f*t*t,.167f);
       V c=P(x+drift,.247f,z+.089f);
       V e=P(x-.053f+drift*.65f,.357f-length+.034f*sin(41*k),z+.006f+.012f*cosf(52*k));
       if(older)e=P(x+.052f*t,.181f-.067f*t*t,z);
       lock(d,a,b,c,e,B.z,.087f+.029f*rnd(121*k),mix(mane,floral?blue:violet,.191f*rnd(k)));
     }
     for(int j:{-1,1}){
       for(int k=0;k<9;k++){
         float t=k/8.f;
         V a=P(j*.026f,.337f,-.084f);
         V b=P(j*.271f,.476f,.132f-.412f*t);
         V c=P(j*(.31f+.043f*sin(17*k)),.13f,.179f-.508f*t);
         V e=P(j*(.248f+.034f*bipolar(k+19)+wiggle),-.112f+.091f*cosf(19.717f*k)-.108f*t,.127f-.446f*t);
         if(!floral)e=P(.245f*j,.053f-.031f*t,.057f-.223f*t);
         lock(d,a,b,c,e,B.x,.107f,mix(mane,floral?blue:navy,.117f*rnd(k+19)));
       }
     }
     if(floral)for(int i=0;i<3;i++){
       V a=P(.051f,.351f,-.137f);
       lock(d,a,P(.159f,.511f,-.076f),P(.129f-.146f*i,.45f,.117f),P(-.292f+wiggle*2,.357f+.038f*i,.06f),B.z,.038f,mane);
     }
   }
 }
 void poppy(Stage& d,V base,V end,V colour,float r,V head){
   V centre=mix(base,end,.53f)+V{-.021f,.017f,-.023f};
   d.tube(LEAF,11,6,[&](float u){return bez(base,centre,end,u);},green,.0061f,.0047f);
   M B=orient(head);
   V stem=bez(base,centre,end,.651f);
   lobe(d,LEAF,stem,stem+B*V{-.043f,.01f,0},stem+B*V{-.088f,.016f,.043f},stem+B*V{-.104f,.083f,.008f},green,.024f,.007f,B.z,.59f);
   for(int k=0;k<6;k++){
      M A=B*rz(k*pi/3);
      d.grid(PAINT,7,5,[&](float u,float v){
         float y=r*(.025f+.924f*v+.13f*sinf(pi*u)-.084f*bell((u-.5f)/.134f)*v);
         float x=(u-.5f)*r*(.316f+v*.54f+.366f*sinf(pi*v));
         float z=r*(.266f*v*v+.143f*cosf(7*u)+.163f*(k%2)-.126f*sinf(pi*v));
         V q{x,y,z};
         return Vertex{end+A*q,mix(colour,cream,.133f*v)*(1.031f-.171f*(k%2)),q};
      });
   }
   d.ell(LEAF,end+B.z*(.12f*r),{.274f*r,.274f*r,.193f*r},gold,B,13);
   for(int j=0;j<8;j++){
      V q=B*V{.206f*cosf(j*pi*.25f),.206f*sinf(j*pi*.25f),.241f};
      d.ell(INK,end+q*r,gray(.059f*r),dark,B,7);
   }
 }
 void hand(Stage& d,V p,M B,float curl){
   d.ell(SKIN,p,{.052f,.083f,.038f},skin,B,15);
   for(int i=0;i<4;i++){
     V from=p+B*V{(i-1.5f)*.023f,.053f,0};
     float l=.099f-.02f*sq(i*.68f-.79f);
     V to=from+B*V{.007f*(i-1),l*(1-.784f*curl),-.068f*curl};
     d.stroke(SKIN,from,from+B.y*(l*.774f),to+B*V{0,.05f*curl,.012f},to,skin,.0141f,.009f,9);
     d.ell(SKIN,to,gray(.009f),skin,B,8);
   }
   lobe(d,SKIN,p-B.y*.027f,p+B*V{-.071f,.005f,-.03f},p+B*V{-.067f,.052f,-.079f},p+B*V{-.018f,.088f,-.058f},skin,.021f,.018f,B.x,.339f);
 }
 void sleeve(Stage& d,V shoulder,V elbow,V wrist,V cloth,bool longSleeve){
   d.ell(CLOTH,shoulder,{.118f,.148f,.134f},cloth,{},17);
   V unit=norm(elbow-shoulder);
   d.bar(CLOTH,shoulder,elbow,.113f,cloth,17,.093f);
   d.ell(CLOTH,elbow,{.094f,.088f,.092f},cloth,{},15);
   d.bar(longSleeve?CLOTH:SKIN,elbow,wrist,longSleeve?.084f:.068f,longSleeve?cloth:skin,15,longSleeve?.067f:.039f);
   V cuff=longSleeve?mix(elbow,wrist,.929f):elbow-unit*.065f;
   d.ring(FOLD,cuff,orient(longSleeve?wrist-elbow:unit),longSleeve?.063f:.083f,.021f,cream,19);
 }
 void occupant(Stage& d,int role,float f){
   float h=floorAt(role);
   bool old=role==2;
   float saw=s(31,46,f),look=s(57,73,f),ease=s(123,142,f);
   V waist{1.201f,h+.964f,-.034f};
   M B=ry(-.947f)*rx(.276f+.077f*look);
   auto P=[&](float x,float y,float z){return waist+B*V{x,y,z};};
   V cloth=old?rgb(0x8260a4):rgb(0xffb940);
   d.globe(CLOTH,31,19,[&](V q,float u,float v){
      V a{q.x*(.28f+.049f*q.y),.445f*q.y,.217f*q.z};
      return Vertex{P(0,.361f,0)+B*a,cloth,a};});
   d.solid(CLOTH,waist-Y*.872f,waist+Y*.251f,.368f,cloth,.225f,25);
   d.bar(SKIN,P(0,.614f,0),P(0,.986f,.058f),.104f,skin,18);
   for(int k=0;k<=13;k++){
     float t=(k/13.f-.5f)*pi;
     d.ell(METAL,P(.211f*sinf(t),.721f-.162f*cosf(t),.211f*cosf(t)),gray(.021f),cream,B,11);
   }
   for(int j:{-1,1}){
     V shoulder=P(j*.251f,.548f,.024f);
     V elbow{.814f,h+1.331f,.267f*j};
     V end=old?V{.588f-.044f*ease,h+1.246f+.156f*ease,.107f*j}:j>0?V{.223f-.197f*saw,h+1.418f+.367f*saw,.029f}:V{.625f,h+1.242f,-.228f};
     sleeve(d,shoulder,elbow,end,cloth,true);
     hand(d,end,ry(-.219f)*rz(1.43f-.268f*ease),old?.74f:.15f);
   }
   V p=P(0,.984f,.133f);
   M H=ry(old?-.789f-.189f*look+.213f*ease:-.789f)*rx(old?.271f-.229f*look+.04f*ease:.42f-.862f*saw)*rz(old?.127f*ease:-.139f*saw);
   face(d,p,H,f,role,old?-.281f:.494f,0,old?bell((f-125)/2.8f):0,old?ease:.441f,-.744f,0);
 }
 void stilts(Stage& d,float h,float f,V hip){
   for(int j:{-1,1}){
      V foot{-.561f+j*.206f,h+.102f,.074f*j};
      V base{foot.x,0,foot.z};
      d.ell(MATTE,base+Y*.072f,{.107f,.087f,.104f},navy,{},17);
      for(int i=0;i<6;i++){
         V q=base+Y*(i*h/6);
         float r=.081f-.0091f*i;
         d.solid(METAL,q,q+Y*(h/6+.007f),r,i%2?cream:ochre,r,15);
         d.ring(METAL,q+Y*(h/6),rx(pi*.5f),r+.007f,.018f,sea,13);
      }
      d.box(WOOD,base+Y*h,{.171f,.034f,.242f},ochre,ry(.588f));
      V top=hip+X*(j*.141f),knee=knuckle(top,foot,.423f,.423f,{.29f*j,0,1});
      d.bar(CLOTH,top,knee,.127f,navy,15,.086f);
      d.ell(CLOTH,knee,{.091f,.091f,.092f},navy,{},13);
      d.bar(CLOTH,knee,foot,.091f,navy,15,.067f);
      M B=ry(.751f+.118f*j);
      d.ell(CLOTH,foot+B.z*.044f,{.089f,.076f,.173f},cream,B,18);
      d.ell(MATTE,foot+B*V{0,-.039f,.051f},{.094f,.034f,.179f},red,B,16);
      d.bar(METAL,foot-B.x*.091f+B.y*.036f,foot+B.x*.091f+B.y*.036f,.019f,sea,9);
   }
 }
 void florist(Stage& d,float h,float f){
   float rise=pulse(10,31,43,59,f),brake=bell((f-61)/5.09f);
   float freeze=pulse(53,66,92,109,f),dart=pulse(82,85,96,100,f),smile=s(119,139,f);
   float pluck=s(92,109,f),give=s(111,136,f);
   float inertia=sin((f-58)*.441f)*bell((f-59)/12.673f)+.641f*rise;
   V hip{-.568f,h+.933f-.126f*brake+.026f*give,0};
   M B=ry(.47f+.193f*pluck)*rx(.067f+.122f*brake)*rz(-.068f*give+.068f*rise);
   auto P=[&](float x,float y,float z){return hip+B*V{x,y,z};};
   stilts(d,h,f,hip);
   d.ell(CLOTH,P(0,.669f,0),{.318f,.077f,.241f},cream,B,20);
   d.ell(FOLD,P(0,.716f,.082f),{.193f,.061f,.176f},white,B,19);
   d.lens(FOLD,P(0,.771f,.198f),P(0,.438f,.317f),.056f,.027f,sea,B.z,.619f,16,.41f);
   d.grid(CLOTH,31,17,[&](float u,float v){
      float phi=u*tau,r=.244f+.079f*v+.017f*cosf(8*phi+3*v);
      V local{r*sinf(phi),.842f*v-.132f,r*.738f*cosf(phi)};
      return Vertex{hip+B*local,cream,local};},true);
   d.grid(CLOTH,25,17,[&](float u,float v){
      float a=(u-.5f)*(3.577f-2.517f*s(.316f,.871f,v));
      V local{(.402f-.089f*v)*sinf(a),.892f*v-.359f,(.414f-.132f*v)*cosf(a)+(.078f*rise+.162f*brake)*(1-v)};
      return Vertex{hip+B*local,sea,local};});
   d.bar(SKIN,P(0,.601f,0),P(0,.951f,.024f),.091f,skin,22);
   for(int j:{-1,1}){
      d.stroke(CLOTH,P(j*.143f,.431f,.261f),P(j*.181f,.849f,.241f),P(j*.154f,.867f,-.159f),P(j*.147f,.516f,-.249f),sea,.033f,.03f);
      d.ell(METAL,P(.141f*j,.474f,.264f),gray(.024f),gold,B,13);
      lobe(d,FOLD,P(.154f*j,.739f,-.126f),P(.201f*j,.854f,.206f),P(.156f*j,.681f,.333f),P(.079f*j,.532f,.316f),white,.077f,.023f,B.z);
   }
   float angle=.741f-.053f*freeze+.077f*give+.041f*rise;
   float pitch=.154f-.375f*rise+.136f*brake-.129f*freeze+.207f*pluck-.293f*give;
   V head=P(0,.991f,.069f);
   M H=ry(angle)*rx(pitch)*rz(.06f*freeze-.128f*smile);
   float blink=bell((f-19)/2.357f)+bell((f-60)/2.361f)+bell((f-101)/2.643f)+.152f*bell((f-85)/3.13f);
   face(d,head,H,f,0,.331f*rise-.911f*dart+.139f*give,freeze,blink,.221f*(1-freeze)+.681f*smile,.776f-.981f*dart-.248f*smile,inertia);
   V bunch=hip+V{-.049f,.259f+.061f*rise,.394f};
   V bud=bunch+V{-.039f,.158f,.148f};
   V handL=bunch+V{-.081f,.004f,.069f},handR=mix(V{-.179f,h+1.146f,.203f},bud,pluck);
   V offered{.148f,h+1.528f,.348f};
   handR=mix(handR,offered,give)+Y*(.081f*bell((f-119)/6));
   for(int j:{-1,1}){
     V handPt=j<0?handL:handR;
     V shoulder=P(.268f*j,.574f,0);
     V elbow=knuckle(shoulder,handPt,.361f,.396f,V{j*.61f,-1,.271f});
     if(j>0)elbow+=V{.103f,-.037f,.19f}*(pluck*(1-give));
     sleeve(d,shoulder,elbow,handPt,cream,false);
     M G=ry(.093f)*rz(.137f*j);
     if(j>0){
       hand(d,handPt+V{.021f,.011f,-.007f}*pluck,G,.877f);
       if(pluck>.01f){
         for(int i=0;i<3;i++){
           V q=handPt+V{.019f,.063f-.025f*i,.031f}*pluck;
           d.ell(FOLD,q,V{.053f,.015f,.019f}*pluck,skin,rz(.119f),12);
         }
         d.ell(SKIN,handPt+V{-.014f,.029f,.053f}*pluck,V{.03f,.054f,.017f}*pluck,skin,rz(.567f),14);
       }
     }else hand(d,handPt,G,.863f);
   }
   M cone=rz(.37f+.1f*rise);
   d.solid(CLOTH,bunch-cone.y*.198f,bunch+cone.y*.276f,.054f,ochre,.171f,21);
   d.ring(CLOTH,bunch+cone.y*.007f,cone*rx(pi*.5f),.114f,.014f,red,19);
   for(int i=0;i<8;i++){
     float a=2.399f*i,r=.064f*sqrtf(i);
     V q=bunch+cone*V{r*cosf(a),.451f-.22f*r+.043f*cosf(17*i),r*sinf(a)};
     poppy(d,bunch+cone.y*.173f,q,i%3?white:gold,.074f,norm(V{.461f*cosf(a),.621f,.821f}));
   }
   V hold=f<109?bud:handR;
   V flower=hold+V{.041f+.071f*give,.226f+.023f*give,.033f};
   poppy(d,hold-Y*(.14f+.08f*give)-Z*(.111f*(1-give)),flower,red,.126f,norm(V{.397f,.39f,1}));
 }
 void perform(Stage& d){
   float f=d.frame,rise=s(10,59,f),close=s(43,77,f),study=pulse(64,80,94,113,f),give=s(107,138,f);
   float height=.761f+(floorAt(2)-.761f)*rise+.281f*bell((f-55)/5.97f)-.061f*bell((f-64)/4.13f);
   float extend=pulse(12,29,45,63,f);
   V aim{-.281f+.397f*close-.479f*study+.023f*give,height+1.199f+.583f*close+.122f*study-.027f*give-.494f*(1-close)-.146f*extend,0};
   V eye=aim+V{-.793f+.488f*close+.426f*study,-.471f-.391f*sin(pi*rise)+.584f*close,4.89f-1.421f*close};
   d.view(eye,aim,6.779f-4.27f*close-.874f*study-.256f*give+.827f*extend,aim,8.61f,.036f*sinf(rise*pi));
   d.sun({-1.32f,1.61f,.663f},aim,6.379f);
   d.keep=.632f;d.bloom=.077f;d.grain=1.169f;d.vignette=.218f;d.softness=.014f;
   street(d,f);occupant(d,1,f);occupant(d,2,f);florist(d,height,f);
 }
}
