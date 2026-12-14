#pragma once
// In namespace pit. Relax a whole trajectory at once, then enforce the moving
// capsule constraints. This keeps the bed in contact without a one-frame impulse
// when a fast shoulder or elbow reaches the centre of a block.
struct Passage{
 static constexpr int count=Pit::Nx*Pit::Nz;
 using Poses=std::array<V,count*2>;
 vector<Poses> shifts;
 static int slot(int id){return id>=913?id-913+count:id;}
 struct Element{
  Frame f;
  V r,goal;
 };
 Passage(bool hard):shifts(144){
  vector<Contact> limbs;
  vector<std::array<Element,count*2>> bodies(144);
  Film probe(1,1,2,0,'c');probe.control=hard;
  Pit base(probe);int step=0;
  vector<int> nearby;
  for(auto b:base.balls)if(abs(b.rest.x+326)<1150&&abs(b.rest.z)<1030){
   nearby.push_back(b.id);nearby.push_back(b.id+count);
  }
  for(int i=0;i<144;i++){
    float t=i/143.f;
    limbs.emplace_back(t,hard);Contact &contact=limbs.back();
    while(step<int((t-.263f)*315)){step++;base.advance(.263f+step/315.f);}
    for(int k:nearby){
      auto b=base.balls[k%count];float q=b.pressure;
      Frame f=pose(b.p,b.spin.y,b.spin.x,b.spin.z);
      V size=V(103+9*q,105-52*q,101+11*q)*(.96f+.07f*noise(b.id,7)),rest=b.rest;
      if(k>=count){rest+=V(96,-202,81);f=pose(rest,b.id*.74f,b.spin.x,b.spin.z);size={109,101,111};q=.1f;}
      V r=contact.extent(f,size,q);
      Frame want=f;contact.prelift(want,size,q,rest);
      // The front edge rebounds first and closes briefly over the submerged arms.
      if(k>=225&&k<=227){
        float rebound=window(.493f,.582f,.671f,.781f,t);
        want.p+=V(k==226?-9:7,209,-90)*rebound;
      }
      if(k==201)want.p+=V(31,94,22)*window(.479,.562,.67,.783,t);
      bodies[i][k]={f,r,want.p-f.p};
      // Carry the previous contact direction into the next pose before relaxation.
      if(i){
       V delta=mix(shifts[i-1][k],want.p-f.p,.188f);
       Frame next=f;next.p+=delta;
       contact.resolve(next,r);shifts[i][k]=next.p-f.p;
      }
    }
  }
  for(int k:nearby){
    if(abs(base.balls[k%count].rest.x+311)>853||abs(base.balls[k%count].rest.z)>886)continue;
    V temp[144];for(int i=0;i<144;i++)temp[i]=shifts[i][k];
    for(int sweep=0;sweep<61;sweep++)for(int h=41;h<144;h++){
      int i=(sweep&1)?184-h:h;
      auto &o=bodies[i][k];Frame test=o.f;
      V average=(temp[i-1]+temp[min(143,i+1)])*.5f;
      V hope=mix(average,o.goal,i<105?.031f:.106f);
      test.p+=hope;
      limbs[i].resolve(test,o.r);
      temp[i]=test.p-o.f.p;
    }
    for(int i=0;i<144;i++)shifts[i][k]=temp[i];
  }
 }
 V offset(int frame,int id)const{return shifts[frame][slot(id)];}
};
inline const Passage& motion(bool control){static Passage one(control);return one;}
