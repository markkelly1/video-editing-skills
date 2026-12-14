#pragma once
namespace bake {
// Return the distance to a crack and a random tone for the separated flour islands.
V chips(V p){
 int x=int(floorf(p.x)),y=int(floorf(p.y)),z=int(floorf(p.z));float a=4,b=4,tone=0;
 for(int k=z-1;k<=z+1;k++)for(int j=y-1;j<=y+1;j++)for(int i=x-1;i<=x+1;i++){
    uint32_t h=hash32(i*HX+j*HY+k*HZ);
    V q{i+.11f+.78f*rnd(h),j+.11f+.78f*rnd(h+1),k+.11f+.78f*rnd(h+2)};
    float r=len2(q-p);if(r<a){b=a;a=r;tone=rnd(h+3);}else if(r<b)b=r;
 }
 return{sqrtf(b)-sqrtf(a),tone,sqrtf(a)};
}
V crust(V q,V params,V p,V n,V eye,V lamp,float vis,float ao){
 float toast=params.x,white=params.y,cut=params.z;
 float fine=noise(q*102),speck=noise(q*42),bubbles=noise(q*17);
 float flour=0,crack=0,pore=0,dry=0;
 if(!control){
   V c=chips(q*4.2f+V{.084f*bubbles,.052f*speck,.069f*bubbles});
   float patches=noise(q*4)+.36f*noise(q*9)+.092f*speck;
   // Flour slides down the sides as the dough rises. Retain a dusting in
   // the shallow seams, and reserve the dark separation for the crown.
   float crown=s(-.12f,.57f,q.y+.095f*bubbles);
   float edge=s(.01f,.063f,c.x);
   flour=s(.093f,.51f,patches+white-.35f+.14f*fine+.091f*speck)*mix(.69f+.31f*edge,edge,crown);
   crack=s(.061f,.012f,c.x)*(.31f+.69f*s(.05f,.53f,patches+.25f))*toast*(.19f+.81f*crown);
   pore=s(.53f,.77f,speck+.13f*fine+.16f*bubbles);
   dry=(.5f+(c.y-.5f)*(.34f+.66f*crown))*toast;
   n=norm(n+V{.084f*speck+.141f*fine,.071f*bubbles+.081f*fine-.17f*crack,.072f*speck});
 }
 float top=sat(n.y*.76f+.38f);
 float done=sat(toast*(.81f+.25f*top)+.145f*bubbles+.114f*speck+.12f*dry);
 done*=1-.59f*cut;
 V bread=mix(rgb(0xffdfaa),rgb(0xd87423),done);
 bread=mix(bread,rgb(0x84260d),s(.71f,1.f,done)*.72f);
 V colour=mix(bread,rgb(0xffe7bb),flour*(.77f+.16f*fine)*(1-.90f*cut));
 colour=colour*((1-.33f*pore-.25f*crack+.066f*fine+.03f*speck)*(1-.31f*cut));
 float nd=sat(.2f+.8f*dot(n,lamp));
 float grazing=sq(1-sat(dot(n,eye)));
 float rim=sat(dot(n,norm(V{-.84f,.31f,-.52f})));
 V light=V{1.28f,.81f,.44f}*(vis*nd)+V{.37f,.26f,.19f}*sq(ao)+V{.66f,.22f,.05f}*(rim*rim);
 V heat=V{1,.41f,.105f}*(rim*rim*(76+98*grazing)+grazing*28);
 float oil=pow16(sat(dot(n,norm(lamp+eye))));
 return colour*sqrt3(light)*(.62f+.38f*ao)+heat+V{1,.81f,.46f}*(oil*64*(1-flour)*toast*vis);
}
}
