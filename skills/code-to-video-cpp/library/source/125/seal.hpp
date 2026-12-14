 // A live conductor specified in anatomical coordinates. Charge can run over
 // a surface, hug its contour, catch the whiskers, or jump through open air.
 enum {BODY=80,HEAD,MASK,EYELID,NOSETIP,PADDLE};
 struct Stroke{V a,b;float r;V light;float depth;};
 struct Point{V p,c;float r;};
 vector<Stroke> sparks;
 vector<Point> nodes;
 vector<Vertex> conductor;
 vector<Face> triangles;
 vector<V> whiskers;
 M skull;V head;
 float charge,awake,blink;
 V turquoise={57,239,294};
 V violet={178,95,316},ice={89,198,334};
 void ink(V a,V b,float r,V c,float weight,float through=.016f){
    sparks.push_back({a,b,r,c*weight,through});
 }
 template<class F>void stroke(F shape,int count,float r,V c,float power,float through=.016f){
    V p=shape(0.f);
    for(int i=1;i<=count;i++){
      float u=i/float(count);V q=shape(u);
      ink(p,q,r,c,power,through);p=q;
    }
 }
 // The stroke wanders on three spatial scales. Its end contacts are fixed.
 void branch(V a,V b,int seed,V c,float power,bool reflect=true){
    M L=orient(b-a);
    float d=len(b-a);
    auto arcpath=[&](float u){
       float t=seed+.132f*f;
       V n={fb(4.61f*u,t,4),fb(6.3f*u,t+8.19f,4),0};
       n+=V{noise2(57*u,t*1.519f),noise2(54*u,t*1.31f+13),0}*.167f;
       return mix(a,b,u)+L*n*((.013f+.101f*d)*sn(u*pi));
    };
    int count=35+int(18*d);
    stroke(arcpath,count,.0083f,c,power*.734f,.033f);
    stroke(arcpath,count,.021f,c,power*.149f,.033f);
    if(reflect)for(int i=0;i<4;i++)bounce(arcpath(i*.25f),arcpath((i+1)*.25f),c*(power*1.71f));
    for(int j=0;j<7;j++){
       int key=seed+11*j;
       float v=.046f+.889f*frac(rnd(key)+f*.00129f);
       V q=arcpath(v);
       V end=q+L*V{.331f*bipolar(key*37),.171f*bipolar(key*13),.236f*rnd(key*17)}*min(1.39f,.174f+d);
       V p=q;
       for(int k=1;k<=17;k++){
          float u=k/17.f;
          V w=mix(q,end,u)+L*V{noise2(u*11,seed+f*.21f),noise2(u*9,seed+3+f*.21f),0}*(.054f*u);
          ink(p,w,.0056f*(1-.536f*u),c,.509f*power*(1-u));p=w;
          if(k==8)ink(w,w+L*V{.076f*bipolar(key),.049f,.041f},.0041f,c,.411f*power);
       }
    }
    nodes.push_back({a,c*(power*.673f),.127f});
    nodes.push_back({b,c*(power*.735f),.095f});
 }
 V headPath(float t){
    float launch=s(6,57,t),ride=s(39,89,t);
    V flight={-4.177f+3.077f*launch+1.171f*ride,.976f+1.27f*launch-.166f*ride,.577f+.471f*launch+.128f*sn(t*.091f)};
    V plunge=hub+washer*Z*((103-t)*.141f)+Y*(.232f*cs(.101f*(t-91)));
    return mix(flight,plunge,s(79,104,t));
 }
 V spine(float t,float u){
    float v=s(80,110,t-4*u);
    float phase=t*.104f;
    float y=(-.152f-.391f*sn(u*pi*.916f)+.243f*sn(5.41f*u-phase)*u)*(1-.68f*v)+.493f*u*pulse(79,97,104,118,t);
    V trailing={-1.923f*u,y,.194f*sn(4.13f*u-phase)*u};
    V straight=washer*Z*(1.923f*u)+V{0,y-.108f*sn(4*u-phase),0};
    return headPath(t)+mix(trailing,straight,v);
 }
 M axis(float t,float u){
    M m=orient(spine(t,u+.0021f)-spine(t,u-.0021f),Y);
    return m*rz(.104f*sn(.131f*t-2*u)+.074f*sn(.21f*t+u));
 }
 V body(float u,float a){
    V r=sampleSpline({{.296f,.342f,0},{.462f,.513f,0},{.503f,.532f,0},{.462f,.478f,0},{.411f,.397f,0},{.29f,.261f,0},{.156f,.14f,0},{.112f,.096f,0}},u);
    V q{cs(a)*r.x*.93f,sn(a)*r.y*.891f,0};
    q=q*(1+.012f*sn(7*a+u*17)+.008f*sn(19*u+f*.137f));
    return spine(f,u)+axis(f,u)*q;
 }
 V flipper(bool hind,int side,float u,float a){
   float d=side;
   float v=hind?.971f:.266f;
   M m=axis(f,v);
   V root=spine(f,v);
   V b{},e{},h{};
   float turn=s(76,110,f-7*v);
   float spread=1-.397f*turn;
   if(hind){
      V up=norm(m.y*(.798f+.141f*sn(.112f*f))+m.x*.561f);
      V flap=up*(d*spread);
      root+=flap*.028f;
      b=m.z*.226f+flap*.081f;
      h=m.z*(.413f+.049f*d)+flap*(.218f+.078f*sn(.151f*f+d));
      e=m.z*(.614f+.039f*d)+flap*(.426f+.073f*sn(.151f*f+d));
   }else{
      root+=m.x*(.313f*d)+m.y*.031f;
      float wave=sn(.168f*f+d);
      float slope=side>0?-.881f-.151f*wave:.098f+.392f*wave;
      b=m.z*.013f+m.x*(d*.228f*spread)+m.y*(slope*.174f*spread);
      h=m.z*(.221f+.227f*wave)+m.x*(d*.413f*spread)+m.y*(slope*.523f*spread);
      e=m.z*(.517f+.282f*wave)+m.x*(d*.423f*spread)+m.y*(slope*.79f*spread);
   }
   V center=bez(root,root+b,root+h,root+e,u);
   V tangent=norm(bez(b,h-b,e-h,u));
   V flat=norm(cross(tangent,m.x+.293f*m.y*d));
   V deep=norm(cross(flat,tangent));
   float width=(hind?.161f:.163f)*(.561f+.511f*sn((.664f*u)*pi))*sqrtf(sat(1-sq(sat((u-.81f)/.19f))));
   float scallop=.019f*cs(13*cs(a))*s(.621f,.876f,u)*s(1,.969f,u);
   return center+flat*(width*cs(a))+deep*((.017f+.271f*width)*sn(a))+tangent*scallop;
 }
 V H(V p){return head+skull*p*1.102f;}
 void faceGeometry(){
    V tilt=norm(V{.486f-.47f*pulse(39,52,69,82,f)+.054f*cs(.141f*f),-.014f+.086f*sn(.131f*f),.881f+.061f*sn(.123f*f)});
    V dir=norm(mix(tilt,-(washer*Z)-Y*.166f,s(77,98,f)));
    skull=orient(dir)*rz(.171f*sn(.108f*f)-.09f);
    ell(HEAD,head,{.515f,.473f,.533f},{},skull,72);
    for(int h:{-1,1}){
       float d=h;
       V pad=H({.126f*d,-.076f,.418f});
       ell(MASK,pad,{.19f,.156f,.128f},{},skull*rz(d*.134f),41);
       M out=skull*ry(.47f*d);
       V eye=H({.214f*d,.086f,.412f});
       float height=.104f-.097f*blink;
       ell(EYELID,eye,{.087f,height,.051f},{},out,31);
       stroke([&](float s){
          float a=s*tau;return eye+out*V{.091f*cs(a),height*sn(a),.018f};
       },39,.0091f,core,.933f*awake,.042f);
       if(blink<.98f){
          V q=eye+out*V{-.019f,height*.31f,.051f};
          nodes.push_back({q,core*(2.29f*awake*(1-blink)),.039f});
          nodes.push_back({eye+out*V{.028f,-height*.057f,.053f},ice*(1.52f*awake*(1-blink)),.019f});
       }
       // Split lips and a lifted corner above a loose lower jaw.
       stroke([&](float u){
         return H(bez({0,-.131f,.529f},{.076f*d,-.213f,.509f},{.193f*d,-.221f,.496f},{.263f*d,-.127f,.487f},u));
       },24,.011f,core,.91f*awake,.049f);
       stroke([&](float u){
         return H(bez({0,-.29f,.407f},{.113f*d,-.291f,.418f},{.213f*d,-.214f,.446f},{.229f*d,-.168f,.457f},u));
       },19,.008f,ice,.81f*awake,.04f);
       stroke([&](float u){
         return H(bez({.116f*d,.23f,.416f},{.195f*d,.289f,.379f},{.291f*d,.21f,.32f},u));
       },19,.0061f,ice,.62f*awake,.047f);
       for(int j=0;j<7;j++){
          float v=j/6.f;
          V p=H({d*(.111f+.071f*rnd(13*j+h)),-.057f-.086f*v,.532f-.031f*v});
          V end=H({d*(.723f+.169f*sn(2.34f*j)),.019f-.427f*v+.039f*sn(.14f*f+21*v),.461f+.218f*cs(j*31)});
          V a=p+skull*V{d*.214f,.049f-.079f*v,.124f};
          V b=end+skull*V{-d*.227f,.071f+.041f*sn(.113f*f+8*v),.029f};
          float glow=.723f+.241f*cs(v*11-f*.137f);
          stroke([&](float u){
             return bez(p,a,b,end,u)+skull*Y*(.007f*sn(31*u+f*.22f+j)*u*(1-u));
          },31,.0042f+.0021f*rnd(3*j+h),core,awake*.711f*glow,.036f);
          whiskers.push_back(end);
          nodes.push_back({end,ice*(awake*glow*.917f),.031f});
          nodes.push_back({p,ice*(awake*.63f),.024f});
       }
    }
    ell(NOSETIP,H({0,.018f,.545f}),{.091f,.061f,.061f},{},skull,42);
    stroke([&](float u){
       float a=u*tau;return H({.101f*cs(a)*(.846f+.289f*sn(a)),.018f+.067f*sn(a)-.019f*pow8(sat(sn(a))),.565f});
    },41,.008f,core,.841f*awake,.038f);
    stroke([&](float u){return H({0,-.047f-u*.091f,.569f-.039f*u});},12,.009f,ice,.74f*awake,.043f);
    nodes.push_back({H({-.023f,.048f,.598f}),core*(1.49f*awake),.041f});
 }
 void skin(){
    // The discharge walks down the wet coat along continually drifting paths.
    grid(BODY,88,89,[&](float u,float v){
       float a=tau*u;
       return Vertex{body(v,a),{},{cs(a),sn(a),v*4}};
    },true);
    for(int i=0;i<13;i++){
      float seed=i*13;
      auto path=[&](float u){
         float a=i*tau/13+.23f*sn(f*.071f+3.71f*u+i)+.291f*fb(11*u+.029f*f,seed+.056f*f);
         return body(u,a);
      };
      V p=path(0);
      for(int j=1;j<=86;j++){
         float u=j/86.f;V q=path(u);
         float bright=.231f+.619f*pow4(sat(.52f+.47f*sn(f*.151f-u*9.7f+seed)));
         ink(p,q,.0067f,i%3?mix(turquoise,violet,.961f*u):violet,charge*bright,.027f);
         p=q;
      }
    }
    for(int k=0;k<2;k++)for(int h:{-1,1}){
       grid(PADDLE,37,32,[&](float u,float v){
         float a=tau*u;return Vertex{flipper(k,h,v,a),{},{cs(a),sn(a),v*1.863f}};
       },true);
       for(int i=0;i<6;i++){
          stroke([&](float u){
             float a=tau*i/6+.184f*sn(7*u+f*.071f+i)+.09f*noise2(u*19,f*.091f);
             return flipper(k,h,u,a);
          },33,.0061f,ice,.42f*charge,.023f);
       }
    }
    faceGeometry();
 }
 // Extract the tangencies by interpolating eye-space normal crossings.
 void outline(){
    for(const auto& tri:triangles){
       const Vertex *a=&conductor[tri.a],*b=&conductor[tri.b],*c=&conductor[tri.c];
       if(tri.m==EYELID||tri.m==NOSETIP)continue;
       auto side=[&](const Vertex* p){return dot(p->n,cam.eye-p->p);};
       float x=side(a),y=side(b),z=side(c);
       if((x>0)==(y>0)&&(x>0)==(z>0))continue;
       if((x>0)==(y>0)){swap(a,c);swap(x,z);}
       else if((x>0)==(z>0)){swap(a,b);swap(x,y);}
       V p=mix(a->p,b->p,x/(x-y)),q=mix(a->p,c->p,x/(x-z));
       float s=tri.m==MASK?.317f*awake:tri.m==HEAD?awake:charge;
       float glow=.861f+.361f*noise(p*3.16f-X*(f*.063f));
       ink(p,q,.0091f,core,s*glow,.013f);
    }
 }
 V nearest(V a,int contact){
    float shortest=1e7f;V p{};
    auto test=[&](V q){
      float r=len2(a-q);
      if(r<shortest){shortest=r;p=q;}
    };
    if(contact==0)for(V q:whiskers)test(q);
    else if(contact==1)for(int j=0;j<54;j++)test(flipper(false,1,j/53.f,3.61f));
    else for(int j=0;j<int(conductor.size());j+=3)test(conductor[j].p);
    return p;
 }
 void ignite(){
    sparks.clear();nodes.clear();whiskers.clear();conductor.clear();triangles.clear();
    if(live<=0)return;
    head=headPath(f);
    charge=live*s(27,42,f)*s(128,115,f);
    awake=live*s(21,33,f)*s(119,104,f);
    blink=pulse(61,64,64,68,f);
    if(!control){
       skin();
       swap(verts,conductor);swap(faces,triangles);
       outline();
       for(int i=0;i<7;i++)bounce(spine(f,i/7.f),spine(f,(i+1)/7.f),ice*(charge*.591f));
       bounce(H({-.381f,.08f,.214f}),H({.413f,.02f,.312f}),core*(.723f*charge));
    }
    // Opposite points of the rim form the bypass circuit.
    float amplitude=live*s(133,122,f);
    for(int j=0;j<3;j++){
       float a=(j==0?pi-.112f:j==1?pi+1.13f:1.641f)+.251f*sn(.093f*f+3*j);
       V p=rim(a),q=control?rim(a+pi+.311f*cs(.079f*f+j)):nearest(p,f<98?j:2);
       float scale=j==0?1.16f:j==1?.931f:.789f;
       float phase=sn(.197f*f+j*1.491f);
       branch(p,q,13+j*31,j==1?violet:ice,amplitude*scale*(.831f+.157f*phase));
    }
    if(!control)splash();
    for(int j=0;j<64;j++){
       float a=tau*j/64;
       float bright=.081f+.571f*pow4(sat(.5f+.5f*sn(3*a-.133f*f)));
       ink(rim(a),rim(a+tau/64),.013f,ice,live*bright,.021f);
    }
 }
 // Charge skims the wet drum when the tail passes through the bore.
 void splash(){
   float wave=pulse(101,116,123,138,f);
   if(wave<.001f)return;
   for(int j=0;j<17;j++){
      int seed=j*173;
      float u=tau*j/17+.018f*f;
      float start=102+12*rnd(seed+4);
      float f0=sat((f-start)/23);
      float weight=wave*sn(pi*f0);
      V p=rim(u);
      V q=W(iris(u+.627f*sn(3*u+1.43f))*1.06f-Z*(.093f+1.46f*f0));
      branch(p,q,seed+131,j%3==1?violet:turquoise,weight*.526f,false);
   }
   for(int i=0;i<276;i++){
      int k=211*i;
      float birth=102+21*rnd(k+143),t=(f-birth)*.036f;
      if(t<0||t>1.42f)continue;
      float a=tau*rnd(k+11);
      V inward=iris(a);
      V q=inward*1.026f-Z*.061f;
      V v=-inward*(.113f+.621f*rnd(k+71))+iris(a+pi*.5f)*(.641f+.481f*rnd(k*14))+Z*(.217f+1.19f*rnd(k+9));
      auto at=[&](float t){return W(q+v*t-Y*(1.138f*t*t));};
      float w=s(0,.11f,t)*s(1.23f,.387f,t)*wave;
      ink(at(t),at(t-.046f),.0057f,ice,w*.92f);
      nodes.push_back({at(t),core*w,.013f+.016f*rnd(k+17)});
   }
 }
 // Filament junctions share energy rather than doubling it where short links meet.
 void strokeLight(const Stroke& line){
   V u=project(line.a),v=project(line.b);
   if(u.z<=.02f||v.z<=.02f)return;
   float r=line.r*cam.focal/(ss*.5f*(u.z+v.z));
   float d=1.f/(sq(u.x-v.x)+sq(u.y-v.y)+1e-8f);
   int x0=max(0,int(min(u.x,v.x)-r-1)),x1=min(w-1,int(max(u.x,v.x)+r+1));
   int y0=max(0,int(min(u.y,v.y)-r-1)),y1=min(h-1,int(max(u.y,v.y)+r+1));
   for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
      float k=sat(((x-u.x)*(v.x-u.x)+(y-u.y)*(v.y-u.y))*d);
      float q=sq(x-u.x-k*(v.x-u.x))+sq(y-u.y-k*(v.y-u.y));
      if(q>sq(r+.81f))continue;
      int j=y*w+x;
      Depth& info=depths[j];float z=mix(u.z,v.z,k);
      if(z>info.z+line.depth)continue;
      float m=min(1.f,2*r)*s(max(.55f,r+.675f),r-.58f,sqrtf(q));
      V v0=line.light*m;
      auto add=[](float a,float b){return max(a,b)+.212f*min(a,b);};
      V& c=image[j];c={add(c.x,v0.x),add(c.y,v0.y),add(c.z,v0.z)};
      if(c.z>17)info.coc=min(info.coc,aperture*max(0.f,abs(z-focus)-keep)/z);
   }
 }
 void discharge(){
    if(live<=0)return;
    if(!control){
      swap(verts,conductor);swap(faces,triangles);
      trace([&](int x,int y,const Contact& hit){
        int j=x+y*w;
        V q=hit.q,n=hit.n;
        float face=hit.material==HEAD||hit.material==MASK;
        float voltage=face?awake:charge;
        if(hit.material!=EYELID&&hit.material!=NOSETIP){
          float edge=1-sat(dot(n,hit.eye));
          V v=q*V{2.8f,3.6f,3.44f}+Z*(f*.056f);
          float ridge=noise(v)+.281f*noise(v*2.83f)+.094f*noise(v*6.37f);
          float flash=bell(ridge/.071f)*(.19f+.74f*s(-.141f,.67f,noise(v*.64f+Y*1.4f)));
          float strays=bell(noise(v*2.3f)/.107f)*.17f;
          float field=(face?.31f:1)*(flash+strays);
          float fraction=sat((head.x-hit.p.x)*.45f);
          V chroma=mix(turquoise,violet,fraction);
          V emission=chroma*(.857f*pow4(edge)+1.17f*field)+ice*(.573f*sq(edge)+.19f*flash);
          float phase=frac((f-29)/38.f);
          float ripple=bell((hit.p.x-head.x+2.14f*phase)/.28f)*pulse(0,.109f,.9f,1,phase);
          emission+=chroma*(.537f*ripple*field);
          depths[j].light+=emission*voltage;
        }
        depths[j].z=min(depths[j].z,hit.z);depths[j].coc=min(depths[j].coc,.391f);
      },false);
    }
    fill_n(image.data(),w*h,V{});
    for(const auto& s:sparks)strokeLight(s);
    for(int j=0;j<w*h;j++)depths[j].light+=image[j];
    for(const auto& n:nodes)splat(n.p,n.r,n.c,1,true,.017f);
 }
