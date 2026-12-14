// Metres, frames at 24 fps, world y up. Drive all poses from the same
// analytic constant-arc rod. The grip centres serve as constraints for
// the clavicles, elbows and hands until their individual release times.
struct Vault {
 float f=0;
 float B=0,theta=0,turn=0,psi=0,release=0,freeLeft=0;
 static constexpr float top=4.79f,bottom=4.221f,L=4.909f;
 static constexpr float barX=1.122f,barY=5.568f;
 static constexpr float thigh=.454f,shin=.465f,upper=.347f,fore=.364f;
 static constexpr float torso=.558f;
 V shoePos[2],footDir[2],footUp[2],hip[2],knee[2],ankle[2],toe[2],heel[2];
 V clav[2],elbow[2],palm[2],grip[2],tip,S,H,head;
 V D,F,T;
 M body,cranium,foot[2];
 float k(initializer_list<pair<float,float>> seq)const{
   auto *a=seq.begin(),*end=seq.end();
   if(f<=a->first)return a->second;
   for(auto b=a+1;b!=end;a++,b++)if(f<=b->first){
     float d=b->first-a->first,u=(f-a->first)/d;
     float mid=(b->second-a->second)/d;
     auto tangent=[&](float one,float two){return one*two<=0?0.f:2.f*one*two/(one+two);};
     float s0=a==seq.begin()?mid:tangent(mid,(a->second-(a-1)->second)/(a->first-(a-1)->first));
     float s1=b==end-1?mid:tangent(mid,((b+1)->second-b->second)/((b+1)->first-b->first));
     return mix(a->second,b->second,smooth(u))+d*u*(1-u)*(s0*(1-u)-s1*u);
   }
   return (end-1)->second;
 }
 V pole(float len)const{
   float h=B*.5f*len/top,a=theta-B*.5f+h;
   float m=abs(h)<.0001f?len:len*sinf(h)/h;
   return tip+V{cosf(a)*m,sinf(a)*m,0};
 }
 V tanPole(float len)const{float a=theta+B*(len/top-.5f);return {cosf(a),sinf(a),0};}
 void stick(){
    tip={-1.298f*pos(1-f/22.f),.026f+.341f*pos(1-f/22.f),0};
    B=k({{0,0},{22,0},{28,.296f},{41,1.214f},{55,2.082f},{68,2.419f},{74,2.367f},{85,1.819f},{94,1.059f},{100,.422f},{106,0},{112,-.052f},{125,.029f},{143,-.033f}});
    theta=k({{0,2.844f},{8,2.792f},{15,2.758f},{22,2.679f},{30,2.561f},{43,2.361f},{55,2.161f},{68,2.003f},{81,1.854f},{94,1.712f},{99,1.657f},{106,1.573f},{116,1.632f},{132,1.903f},{143,2.213f}});

    theta-=.019f*s(14,5,f);
    grip[0]=pole(top);grip[1]=pole(bottom);
 }
 void trunk(){
    V q=grip[0];q.y-=.084f*s(14,5,f);
    q.x+=k({{0,.064f},{8,.063f},{22,.119f},{31,.122f},{42,.16f},{57,.318f},{69,.297f},{81,.176f},{91,.014f},{101,-.129f},{106,-.134f}});
    q.y+=k({{0,-.328f},{8,-.315f},{15,-.349f},{22,-.594f},{33,-.626f},{42,-.627f},{57,-.549f},{66,-.439f},{78,-.232f},{85,-.075f},{92,.161f},{99,.434f},{106,.632f}});
    q.y-=.084f*gauss(f,14,5.63f)+.012f*gauss(f,23,2.74f);
    q.z=k({{0,.316f},{7,.303f},{22,.071f},{47,.044f},{61,.082f},{74,.193f},{92,.247f},{106,.171f},{130,.116f},{143,.098f}});
    q.x+=.249f*gauss(f,82.28f,7.78f);
    q.z+=.044f*gauss(f,80.1f,5.62f);
    if(f>106){
       float dt=f-106;
       q.x=-.14456f+dt*.0691f;
       q.y=5.448f+.0621f*dt-.002018f*dt*dt;
    }
    S=q;
    psi=k({{0,-1.759f},{10,-1.681f},{22,-1.624f},{34,-1.609f},{43,-1.433f},{55,-1.028f},{64,-.603f},{74,.117f},{82,.752f},{90,1.227f},{98,1.497f},{102,1.471f},{106,1.311f},{113,.874f},{121,.339f},{130,-.144f},{143,-1.08f}});
    turn=pi*s(69,103,f);
    D={cosf(psi),sinf(psi),0};
    body=M{cross(-D,Z),-D,Z}*ry(turn);F=body.x;T=body.z;
    H=S+D*torso+Z*(.127f*pulse(51,62,73,85,f));
    float lean=k({{0,.194f},{21,.056f},{37,.208f},{55,.293f},{73,.491f},{92,.34f},{105,.157f},{118,.16f},{130,.492f},{143,.333f}});
    cranium=body*rz(-lean)*ry(.087f-.152f*s(42,67,f));
    head=S+body.y*.082f+cranium.y*.119f+F*.023f;
 }
 V joint(V a,V b,float l0,float l1,V toward)const{
    V axis=norm(b-a);float d=clamp(len(b-a),abs(l0-l1)+.001f,l0+l1-.0001f);
    float x=.5f*(d+(l0*l0-l1*l1)/d);
    V n=norm(toward-axis*dot(toward,axis));
    return a+axis*x+n*sqrtf(pos(l0*l0-x*x));
 }
 void arms(){
   release=s(106,122,f);freeLeft=s(84,103,f);
   for(int j=0;j<2;j++){
     int dir=j?-1:1;
     clav[j]=S+T*(.179f*dir);
     V target=grip[j];
     if(j){
       V freeDir=norm(V{k({{84,.51f},{90,.449f},{104,-.798f},{110,-.949f},{126,-.751f},{138,-.456f},{143,-.286f}}),k({{84,-.31f},{99,-.32f},{109,.057f},{119,.371f},{128,.265f},{135,-.118f},{143,-.636f}}),.47f});
       target=mix(target,clav[j]+freeDir*.593f,freeLeft);
     }else{
       V freeDir=norm(V{k({{106,.219f},{113,-.474f},{124,-.714f},{134,-.32f},{143,.119f}}),k({{106,-.912f},{114,-.441f},{123,.31f},{132,.185f},{143,-.29f}}),-.762f});
       if(f>106)target=mix(clav[j]+V{.134f,-.632f,.008f},clav[j]+freeDir*.643f,release);
     }
     palm[j]=target;
     V bend=-F*.797f+T*(.526f*dir)+D*.324f;
     if(!j)bend=mix(bend,V{-.894f,.629f,.473f},pulse(54,68,95,106,f));
     if(!j)bend+=Z*(.261f*gauss(f,23,6)+.148f*gauss(f,56,7));
     if(j)bend+=Z*(.187f*gauss(f,3,6));
     // Swing the elbow about the grip axis to keep the crook clear of
     // the tip throughout the long pull and subsequent half turn.
     V axis=norm(target-clav[j]);
     float phi=(j?-.26f*s(12,2,f)-.848f*gauss(f,80.76f,5.3f):.592f*s(15,3,f)-.689f*gauss(f,87.4f,4.64f));
     bend=bend*cosf(phi)+cross(axis,bend)*sinf(phi)+axis*(dot(axis,bend)*(1-cosf(phi)));
     elbow[j]=joint(clav[j],target,upper,fore,bend);
   }
 }
 void legs(){
   for(int j=0;j<2;j++){
     int dir=j?-1:1;
     hip[j]=H+T*(.102f*dir);
     float a,b,toeAng;
     if(!j){
        a=k({{0,.836f},{8,.043f},{14,.511f},{22,1.11f},{33,1.421f},{45,1.517f},{58,1.372f},{68,1.169f},{79,.986f},{89,.644f},{96,.23f},{100,.364f},{106,1.483f},{112,1.745f},{120,1.119f},{131,.693f},{143,.549f}});
        b=k({{0,.921f},{8,.35f},{14,1.146f},{22,1.639f},{32,1.79f},{42,1.643f},{55,1.35f},{68,.749f},{77,.481f},{88,.171f},{97,.105f},{108,.164f},{116,.224f},{131,.38f},{143,.862f}});
        toeAng=k({{0,.067f},{8,.539f},{16,1.06f},{29,.281f},{46,.243f},{62,.825f},{81,1.193f},{100,1.046f},{115,.956f},{126,.658f},{143,.499f}});
     }else{
        a=k({{0,-.271f},{7,.712f},{13,.772f},{18,.313f},{22,.193f},{29,-.461f},{38,-.643f},{49,-.309f},{60,.29f},{72,.696f},{81,.728f},{92,.381f},{100,.23f},{107,1.511f},{113,1.608f},{119,1.042f},{130,.693f},{143,.273f}});
        b=k({{0,1.342f},{6,1.521f},{11,1.117f},{15,.785f},{19,.56f},{23,.161f},{33,.412f},{40,.301f},{49,.17f},{69,.128f},{82,.095f},{101,.091f},{112,.147f},{120,.201f},{132,.64f},{143,1.312f}});
        toeAng=k({{0,1.058f},{8,.621f},{15,.273f},{19,.236f},{22,.351f},{29,.896f},{42,1.138f},{56,.907f},{87,1.115f},{110,.973f},{129,.884f},{143,.31f}});
     }
     auto legDir=[&](float angle){return D*cosf(angle)+F*sinf(angle);};
     knee[j]=hip[j]+legDir(a)*thigh;
     ankle[j]=knee[j]+legDir(a-b)*shin;
     float on=j?pulse(10,17,22,26,f):s(13,6,f);
     if(on>.0001f){
       float px=j?-4.25f:-5.532f;
       float angle=j?-.081f-.744f*s(18,24,f):-.131f-.671f*s(3,9,f);
       float py=.073f*cosf(angle)-.174f*sinf(angle);
       V ground={px-.174f*cosf(angle)-.073f*sinf(angle),py,hip[j].z};
       ankle[j]=mix(ankle[j],ground,on);
       if(len(ankle[j]-hip[j])>.9185f)ankle[j]=hip[j]+norm(ankle[j]-hip[j])*.9185f;
       knee[j]=joint(hip[j],ankle[j],thigh,shin,F);
       toeAng=mix(toeAng,atan2f(dot(ankle[j]-knee[j],F),dot(ankle[j]-knee[j],D))-angle+psi+pi*.5f,on);
     }
     V forward=norm(cross(T,norm(ankle[j]-knee[j])));
     V downward=norm(ankle[j]-knee[j]);
     V toeF=forward*cosf(toeAng)+downward*sinf(toeAng);
     foot[j]=M{toeF,cross(T,toeF),T};
     toe[j]=ankle[j]+foot[j]*V{.174f,-.073f,0};
     heel[j]=ankle[j]+foot[j]*V{-.071f,-.071f,0};
     float correction=pos(-min(heel[j].y,toe[j].y));
     if(correction>.00001f){
       ankle[j].y+=correction;knee[j]=joint(hip[j],ankle[j],thigh,shin,F);
       toe[j].y+=correction;heel[j].y+=correction;
     }
   }
 }
 void pose(float frame){
   f=frame;stick();trunk();arms();legs();
 }
};
