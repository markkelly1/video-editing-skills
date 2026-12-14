#pragma once
// All times in frames. Building flexure is a modal translation. Cable force linearised about the centre.
// Integrate the absorber in the inertial frame. Render cable rise from its measured displacement.
namespace highrise{
constexpr float cable=2.604f,mass=.217f,span=4.78f;
struct State{
 float x=0,b=0,dx=0,db=0;
 float wave=0,rate=0,ripple=0,rise=0;
 float arm[2]{},speed[2]{};
 void next(float t,float dt,bool lock){
   float gust=1.225f*(.012f*bell((t-8)/6)-.0068f*bell((t-24)/7));
   float force=gust-sq(.13f)*x-.0042f*dx;
   float coupling=sq(.115f)*(b-x)+.053f*(db-dx);
   float acc=lock?force/(1+mass):force+mass*coupling;
   rate+=dt*(-sq(.194f)*wave-.043f*rate+.386f*acc);wave+=dt*rate;
   rise+=dt*(-sq(.287f)*ripple-.036f*rise-.174f*acc);ripple+=dt*rise;
   for(int j:{0,1}){
     float w=j?.194f:.116f;
     speed[j]+=dt*(-sq(w)*arm[j]-.056f*speed[j]-.412f*acc);arm[j]+=dt*speed[j];
   }
   dx+=dt*acc;x+=dt*dx;
   if(lock){b=x;db=dx;}else{db-=dt*coupling;b+=dt*db;}
 }
 State(float f,bool lock=control){
   for(int j=0;j<48*int(f);j++)next(j/48.f,1/48.f,lock);
 }
 float gap()const{return b-x;}
 float riseOfBlock()const{return cable-sqrtf(sq(cable)-sq(gap()));}
 float pool(float x,float z,float f)const{
   float end=sin(.5f*pi*x);
   float crest=wave*end+ripple*sinf(1.5f*pi*x);
   float cross=.044f*abs(rate)*sin(4.37f*z+.73f*f);
   float standing=.019f*abs(wave)*sin(21.1f*x+4.71f*z+.286f*f);
   float chop=.012f*noise2(14*x+.225f*f,7*z-.14f*f);
   return crest+cross+standing+chop;
 }
};
}
