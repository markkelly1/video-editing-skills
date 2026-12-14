// Sectioned anatomical study. The local X axis points to the nose and Y through the crown.
struct Athlete {
 Set &s;
 Ink skin,lip,hair,shoe,shirt,shorts,stripe,eye;
 bool cast;float time;
 int density;
 Athlete(Set&S,bool plaster,float f):s(S),cast(plaster),time(f){
   density=cast?9:15;
   auto tint=[&](unsigned paint,float l){return plaster?Ink(rgb(0xfaecd5)*l,21):Ink(paint,22);};
   skin=tint(0xbd6039,.99f);lip=tint(0x893229,.85f);hair=tint(0x261322,.84f);shoe=tint(0xffb225,.9f);
   shirt=tint(0xff3626,1);shorts=tint(0x1c2444,.92f);stripe=tint(0xffec9a,1.09f);eye=tint(0x261421,.67f);
 }
 struct Ring {float y,x,z,shift=0;};
 void volume(Basis b,std::initializer_list<Ring> rows,Ink ink,int m=0){
   if(!m)m=density;
   struct Vert{V p,n;};
   vector<Vert> prev(m+1);int index=0;
   for(Ring q:rows){
    auto before=rows.begin()[max(0,index-1)],after=rows.begin()[min(int(rows.size()-1),index+1)];
    V l,k,n,u;
    for(int j=0;j<=m;j++){
     float a=j*tau/m,ca=cosf(a),sa=sinf(a);
     V v=b.at(q.shift+q.x*ca,q.y,q.z*sa);
     V axis=b.dir({(after.shift-before.shift)+(after.x-before.x)*ca,after.y-before.y,(after.z-before.z)*sa});
     V tangent=b.dir({-q.x*sa,0,q.z*ca}),N=unit(cross(axis,tangent));
     if(index&&j)s.squad(l,prev[j].p,v,k,n,prev[j].n,N,u,ink);
     l=prev[j].p;n=prev[j].n;prev[j]={v,N};k=v;u=N;
    }index++;
   }
 }
 static V knee(V o,V foot,V bend,float a,float b){
   V x=foot-o;float d=clamp(len(x),abs(a-b)+.001f,a+b-.001f);x=unit(x);
   V y=unit(bend-x*dot(x,bend));float t=(a*a-b*b+d*d)/(2*d);
   return o+x*t+y*sqrtf(max(0.f,a*a-t*t));
 }
 static V reach(V a,V b,float d){return a+unit(b-a)*min(d,len(b-a));}
 static Basis bone(V a,V b,V side){
   V y=unit(b-a),x=unit(cross(y,side));return {a,x,y,cross(x,y)};
 }
 void head(Basis h,float wind){
   volume(h,{{-.111,.037,.038,.038},{-.103,.065,.06,.027},{-.052,.086,.075,.016},{.018,.098,.084},{.069,.086,.076,-.006},{.099,.046,.051},{.111,.006,.008}},skin);
   volume(h,{{-.049,.073,.074,-.036},{.013,.103,.09,-.014},{.059,.107,.089,-.005},{.098,.074,.077,-.011},{.122,.021,.029,-.015}},hair);
   s.ell(h.shift({.102,-.028,0}),{.028,.017,.016},skin,8,5);
   for(float a:{-1.f,1.f}){
     s.ell(h.shift({-.011f,-.023f,.079f*a}),{.018,.024,.012},skin,8,5);
     s.ell(h.shift({.072,.001,.042f*a}),{.03,.014,.015},eye,8,5);
     s.rod(h.at(.064,.026,.058f*a),h.at(.1,.02,.018f*a),.006,hair,5);
     if(!cast){
      s.ell(h.shift({.089,.001,.051f*a}),{.006,.005,.005},stripe,6,4);
      s.ell(h.shift({.002,-.042,.087f*a}),{.006,.006,.006},shoe,8,4);
     }
   }
   s.ell(h.shift({.099,-.065,.0}),{.013,.007,.033},lip,8,4);
   s.ell(h.shift({-.099,.085,0}),{.061,.05,.052},hair,10,7);
   s.rod(h.at(-.127,.09),h.at(-.151,.094),.041,shoe,10);
   V end=h.at(-.188f-.229f*wind,.015f-.095f*(1-wind)+.044f*sinf(time*.34f),.021f*sinf(time*.17f));
   s.wire(10,8,[&](float t){return bez(h.at(-.144,.091),h.at(-.192,.136),end+Y*.061f,end,t);},[](float t){return .004f+.038f*(1-t*t);},hair);
 }
 void torso(Basis h,float tilt,float wind,int detail=0){
   volume(h,{{-.105,.05,.091},{-.07,.12,.142,-.012},{.018,.143,.157,-.006},{.112,.123,.15,.004},{.123,.119,.142}},shorts);
   volume(h,{{.107,.118,.141},{.132,.114,.134},{.202,.1,.115,.014},{.25,.108,.121,.013},{.28,.12,.124,.007}},skin);
   volume(h,{{.245,.112,.128,.008},{.291,.124,.143,.011},{.358,.142,.158,.012},{.405,.136,.17,.006},{.455,.109,.179},{.481,.095,.171,-.004},{.515,.072,.114},{.527,.058,.059}},shirt);
   for(float a:{-1.f,1.f}){
     s.spline(h.at(.052,.274,.12f*a),h.at(-.036,.36,.165f*a),h.at(.052,.43,.17f*a),h.at(.01,.498,.119f*a),.012,stripe,9,5);
     s.spline(h.at(.076,.274,.108f*a),h.at(-.012,.36,.17f*a),h.at(.076,.43,.167f*a),h.at(.039,.498,.116f*a),.006,stripe,9,5);
   }
   volume(h,{{.237,.112,.128,.009},{.251,.116,.13,.01},{.268,.119,.132,.01}},stripe);
   volume(h,{{.098,.136,.157},{.112,.13,.152},{.123,.121,.145}},stripe);
   Basis neck=h.shift({.014,.494,0}).roll(tilt);
   volume(neck,{{-.026,.068,.072},{.043,.059,.058},{.121,.062,.047,.018},{.147,.063,.061,.019}},skin);
   head(neck.shift({.027,.187,0}),wind);
 }
 void arm(V shoulder,V palm,V bend,V side,V handle,bool closed){
   palm=reach(shoulder,palm,.601f);V e=knee(shoulder,palm,bend,.298,.309);
   auto a=bone(shoulder,e,side),b=bone(e,palm,side);
   volume(a,{{-.055,.024,.024},{-.04,.064,.064},{.018,.077,.071},{.082,.061,.057},{.155,.055,.053,-.006},{.225,.046,.045},{.281,.041,.037},{.324,.023,.024}},skin);
   volume(b,{{-.026,.027,.026},{.009,.043,.041},{.073,.05,.048,.004},{.135,.038,.04},{.212,.026,.032},{.268,.027,.031},{.306,.033,.03}},skin);
   volume(b,{{.204,.031,.033},{.24,.029,.033}},stripe);
   Basis hand=lookAt(palm,handle,abs(dot(handle,b.y))>.94f?b.x:b.y);
   if(!closed)hand=b.shift({0,.308,0});
   s.ell(hand,closed?V(.047,.046,.051):V(.028,.063,.046),skin,9,6);
   if(!cast){
    for(int j=0;j<4;j++){
     float f=(j-1.5f)*.021;
     V q=hand.at(.023,.02,f),p=closed?hand.at(-.012,.04,f):hand.at(.012,.109-.009*abs(j-1),f);
     s.rod(q,p,.011f,skin,6);
     if(closed)s.rod(p,hand.at(-.035,.004,f),.011,skin,6);
    }
    s.rod(hand.at(-.021,-.026,.045),hand.at(-.04,.032,.026),.016,skin,7);
   }
 }
 void leg(V hip,V ankle,V bend,V side,Basis foot){
   ankle=reach(hip,ankle,.888f);V k=knee(hip,ankle,bend,.45f,.445f);
   auto a=bone(hip,k,side),b=bone(k,ankle,side);
   volume(a,{{-.076,.038,.063},{-.038,.093,.088},{.047,.109,.093},{.115,.104,.091,-.006},{.17,.097,.087,-.008},{.235,.09,.077,-.009},{.317,.075,.067,-.008},{.386,.061,.059},{.435,.063,.055,-.004},{.485,.037,.047}},skin);
   volume(a,{{-.068,.098,.089},{.029,.128,.104},{.113,.113,.101,-.006},{.164,.106,.094,-.008},{.188,.103,.091,-.009}},shorts);
   volume(a,{{.173,.106,.096,-.007},{.188,.105,.093,-.009}},stripe);
   volume(b,{{-.03,.049,.05},{.027,.06,.056},{.078,.064,.057,.011},{.14,.071,.058,.019},{.218,.061,.05,.017},{.288,.042,.04,.01},{.374,.03,.034},{.45,.034,.035},{.47,.019,.025}},skin);
   volume(b,{{.352,.036,.039},{.371,.034,.038},{.43,.039,.041},{.469,.029,.033}},stripe);
   foot.p=ankle;
   volume(foot,{{-.093,.103,.041,.045},{-.087,.135,.055,.059},{-.069,.144,.058,.064},{-.05,.13,.054,.057},{-.019,.085,.048,.024},{.015,.055,.047,-.009},{.019,.044,.036,-.011}},shoe);
   volume(foot,{{-.095,.126,.046,.061},{-.093,.137,.052,.06},{-.079,.141,.058,.06}},eye);
   if(!cast)for(float a:{-1.f,1.f})
     s.spline(foot.at(-.052,-.023,a*.04),foot.at(.005,-.079,a*.055),foot.at(.055,-.043,a*.059),foot.at(.125,-.051,a*.047),.009,stripe,7,5);
 }
};
