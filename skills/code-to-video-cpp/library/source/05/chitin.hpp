// A coloured interference maximum sweeps across chitin with the angle of incidence.
// Approximate RGB centres in nm. The two anatomical layers have distinct repeat distances.
V film(float spacing,float theta,float phase){
 float a=4*pi*1.54f*spacing*theta;
 auto band=[&](float wavelength){
  float x=.5f+.5f*cosf(a/wavelength+phase);
  return x*x*(1.56f-.56f*x);
 };
 return V(band(632),band(534),band(453));
}
