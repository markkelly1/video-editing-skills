// A fist around a vertical shaft. The palm lives against one side of the shaft,
// fingers wind in the horizontal plane and the thumb crosses over the last two pads.
inline V shaftHand(Film&s,Frame r){
 Local place(s,r);
 V glove=grey(74);
 V p(-51,-21,-4);
 s.egg({-29,-2,-5},{22,45,34},glove,CLOTH,20,14);
 s.egg(p,{28,33,24},glove,CLOTH);
 for(int i=0;i<4;i++){
   float y=26.4f-i*17.7f;
   float r=20.5f-.97f*i;
   auto point=[&](float t){
      float a=t*3.5f-.58f;
      return V(-14+31*sn(a),y-2*sn(2*a),-r*cs(a));
   };
   s.thread(point,[&](float u){return 10.9f-3.2f*u;},glove,CLOTH,24,10);
   s.egg(point(1),{8.5f,8,8},glove,CLOTH,11,8);
   s.stick({-22,y-3,-18},{-6,y-1,-20},7,glove,CLOTH,10);
 }
 s.thread([&](float u){return cubic<V>({-46,-16,11},{-32,28,41},{8,31,36},{17,12,15},u);},[&](float u){return 14-6*u;},glove,CLOTH,21,9);
 s.egg({17,12,15},{8,9,9},glove,CLOTH,11,8);
 return r(p);
}
// The far hand clamps the *outside* of the 56 mm lid. The four fingers turn
// around its edge and the thumb bears against the opposite leather surface.
inline V lidHand(Film&s,Beats b,V skin){
 float release=S(102,109,b.f),retreat=S(104,114,b.f);
 Frame fit=b.lid;
 fit.p=mix(b.lid(280,0,127),V(496,1260,-210),retreat);
 fit.x=unit(mix(fit.x,X,retreat));
 fit.z=unit(mix(fit.z,Y,retreat));
 fit.y=unit(cross(fit.z,fit.x));fit.z=cross(fit.x,fit.y);
 Local lock(s,fit);
 V wrist(80+36*window(101,104,107,112,b.f),59,2);
 auto heel=[&](float u){return bez(wrist,V(27,46,0),V(22,13,0),u);};
 s.thread(heel,21,skin,FACE,16,12);
 s.egg({24,27,0},{22,31,39},skin,FACE,22,16);
 for(int i=0;i<4;i++){
  float z=(i-1.5f)*17.2f;
  float length=1-.17f*(i==0)-.08f*(i==3);
  V a(22,17,z),q(13,-10-10*release,z);
  V r(-13,-11-29*release,z+1),tip(-38*length,-9-51*release,z+3);
  s.thread([&](float u){return u<.35f?mix(a,q,u/.35f):u<.67f?mix(q,r,(u-.35f)/.32f):mix(r,tip,(u-.67f)/.33f);},[&](float u){return 10.6f-2.8f*u;},skin,FACE,15,10);
  s.egg(tip,{8.7,8,8},skin,FACE,11,7);
  s.egg(tip-Y*7,{6,1.5f,5},grey(217),FACE,11,7);
 }
 V tip(-33,65+release*11,4);
 s.thread([&](float u){return cubic<V>({52,46,18},{19,86,39},{-11,72,25},tip,u);},[&](float u){return 14-5*u;},skin,FACE,21,10);
 s.egg(tip,{9,9,9},skin,FACE,11,8);
 return fit(wrist);
}
