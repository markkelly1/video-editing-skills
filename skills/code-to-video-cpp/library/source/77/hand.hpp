#pragma once
namespace Anatomy {
constexpr int SKIN=100,NAIL=101,JOINT=102,WEAVE=103,HEM=104;
struct Actor:Stage{
 Ink skin{0xc4754e,SKIN},crease{0x8d4235,JOINT},nail{0xe59a79,NAIL};
 struct Strip {int base;};
 vector<Strip> digits;
 bool glove=false;
 void dress(unsigned leather,unsigned seams){
  glove=true;skin=Ink(leather,WEAVE);crease=Ink(seams,HEM);nail=skin;
 }
 // A continuous skin tube through MCP, PIP, DIP and the distal phalanx.
 // Last joint is the bulb centre. Nail normal points away from the object.
 void finger(V root,V mid,V tip,V bulb,V dorsal,float size,float press=0,bool thumb=false){
   V a=unit(mid-root),b=unit(tip-mid),c=unit(bulb-tip),tangent=unit(cross(c,dorsal));
   V n=cross(tangent,c);
   auto spine=[&](float t){
    if(t<.36f)return bez(root,root+(mid-root)*.35f,mid-unit(a+b)*len(mid-root)*.233f,mid,t/.36f);
    if(t<.67f)return bez(mid,mid+unit(a+b)*len(mid-tip)*.28f,tip-unit(b+c)*len(mid-tip)*.26f,tip,(t-.36f)/.31f);
    if(t<.88f)return bez(tip,tip+unit(b+c)*len(bulb-tip)*.364f,bulb-(bulb-tip)*.324f,bulb,(t-.67f)/.21f);
    return bulb+c*(size*.811f*sinf((t-.88f)*pi/.24f));
   };
   auto fingerPoint=[&](float u,float v){
    float g=tau*u;
    V p=spine(v),t=unit(spine(min(.9999f,v+.002f))-spine(max(0.f,v-.002f)));
    V up=unit(cross(tangent,t)),z=cross(t,up);
    float crown=sat((v-.88f)/.12f),r=cosf(crown*pi/2);
    float radius=(1.016f-.215f*v+.046f*expf(-sq((v-.34f)/.06f))+.069f*expf(-sq((v-.648f)/.04f))+.041f*ease(.76f,.89f,v))*r;
    float pad=ease(.63f,.81f,v),volar=-cosf(g),pinch=ease(.18f,.94f,volar)*pad;
    float w=radius*size*(.942f+.061f*pad+.106f*press*pinch);
    float deep=radius*size*(.927f+.094f*pinch+.078f*ease(.87f,.89f,v));
    V k=up*(cosf(g)*deep)+z*(sinf(g)*w);
    if(v>.72f&&cosf(g)>.63f)k-=up*(size*.066f*ease(.74f,.894f,v)*r);
    p+=k;
    float low=dot(p-bulb,n),limit=(-.876f+.156f*press)*size;
    if(v>.66f&&low<limit)p+=n*((limit-low)*(.853f+.146f*press));
    return p;
   };
   digits.push_back({int(tris.size())});
   grid(24,49,fingerPoint,skin,true);
   for(float y:{.358f,.677f}){
     wire(13,5,[&](float u){return fingerPoint(.321f+u*.358f,y+.009f*sinf(u*pi));},size*(glove?.026f:.006f),crease);
     if(!glove)wire(15,5,[&](float u){return fingerPoint(-.12f+.24f*u,y+.016f*sinf(pi*u));},size*.0061f,Ink(mix(skin.color,crease.color,.31f),JOINT));
   }
   if(glove){
     for(float z:{.25f,.75f})wire(32,5,[&](float v){return fingerPoint(z,v*.968f);},size*.031f,crease);
     return;
   }
   auto plate=[&](float u,float v){
     float s=2*v-1,t=2*u-1;
     float w=(thumb?.119f:.112f)*t*powf(max(.001f,1-p8(s)),.239f);
     float g=mix(thumb?.752f:.737f,.948f,v);
     return fingerPoint(w,g)+n*(size*(.055f+.023f*(1-t*t)));
   };
   grid(26,26,plate,nail);
   wire(17,6,[&](float u){return plate(u,.057f);},size*.026f,Ink(mix(nail.color,skin.color,.66f),JOINT));
   wire(17,6,[&](float u){return plate(u,.856f);},size*.014f,Ink(mix(nail.color,V(1),.46f),NAIL));
 }
 // Basis at wrist, +X down the palm, +Y volar, +Z along the knuckle row.
 void palm(Basis q,float size,float squeeze=0){
   grid(40,32,[&](float u,float v){
    float a=u*tau,w=.341f+.12f*sinf(v*2.518f)-.058f*ease(.9f,1,v);
    float r=cosf(ease(.865f,1,v)*pi*.5f),y=sinf(a),z=cosf(a);
    float knuckle=ease(.63f,.954f,v)*(.021f*cosf(11*z));
    return q.at(size*(v*1.068f-.123f-.06f*z*z*v),size*(r*(y*(.191f+.027f*sinf(v*2*pi)+knuckle)+.053f*z*z)+squeeze*v*v*.075f),size*(w*z*r));
   },skin,true);
   bulb(q,{.364f*size,.089f*size,-.221f*size},{.347f*size,.129f*size,.201f*size},skin,22,13);
   for(int j:{-1,1})wire(28,5,[&](float u){
    float x=(.579f+.073f*j+.076f*sin(pi*u)),z=.633f*(u-.5f);
    return q.at(size*x,size*(.181f-.196f*z*z),size*z);
   },size*.005f,Ink(mix(skin.color,crease.color,.41f),JOINT));
 }
 // Unified tactile shader used only on the sculpted hands.
 V touch(Pixel a,const Raster& z,V ambient,V key,V rim)const{
  V n=a.n,r=reflect(a.ray,n),c=a.ink.color;
  int m=a.ink.mat;
  float direct=sat(.284f+.716f*a.nd)*(.396f+.604f*a.l);
  float v=1-a.nv;
  V light=ambient+key*(direct+.076f*n.y);
  float dotLight=sat(dot(r,z.light.z));
  float texture=1;
  if(m==SKIN||m==WEAVE)for(auto d:digits){
    int id=z.ids[a.i]-d.base;
    if(id>=0&&id<24*49*2){
     V uv=patchUV(z,*this,a,d.base,24,49);
     float arc=wrap(uv.x-.5f),ring=mag(arc,.951f*(uv.y-.851f));
     if(m==WEAVE){
      float u=sin(uv.x*tau*39+.861f*sinf(uv.y*tau*58));
      texture+=.081f*u+.091f*cosf(uv.y*tau*58)+.066f*noise(uv.x*247,uv.y*312);
     }else{
      texture+=.028f*noise(uv.x*154,uv.y*227);
      texture+=.019f*sinf(ring*490)*ease(.248f,.125f,ring);
      texture-=.061f*pulse(uv.y-.358f,.003f,.003f)+.047f*pulse(uv.y-.677f,.003f,.003f);
     }
     break;
    }
  }
  c*=light*texture;
  if(m==WEAVE||m==HEM)c+=V(.14f)*p4(dotLight)+rim*(.167f*p4(v));
  else {
    c+=V(.811f,.404f,.257f)*(.134f*p4(v)+.153f*sat(dot(a.ray,z.light.z)));
    c+=V(1,.824f,.62f)*(m==NAIL?.317f:.072f)*p16(dotLight);
    c+=rim*sq(v)*.111f;
  }
  if(m==NAIL)c+=V(.8,.83,.876)*pulse(r.x-.36f,.029f,.037f)*ease(.14f,.67f,r.y)*.51f;
  return c*max(.31f,1-1.35f*a.ao);
 }
};
}
