#pragma once
namespace field {
enum {FIBRE=20,KNOT,MIRROR};
struct Drop {
 Stage&A;
 float f,k,R,H;
 vector<V> base;
 vector<Depth> before;
 Drop(Stage& a):A(a),f(a.frame),k(s(-11,133,f)),R(3.84f-2.47f*k),H(1.52f-.97f*k){}
 float rim(float a)const{
   return R+(sin(7*a+.37f)*.049f+sin(19*a-1.1f)*.021f+sin(4*a)*.046f)*(.5f+.5f*k);
 }
 float level(float a,float r)const{
   float x=sat(r/rim(a));return H*(1-x*x)*(.97f+.16f*x*x);
 }
 V side(float a)const{return {cosf(a),0,sinf(a)};}
 // The receding three-phase line catches a rod at its outer end, raises it and carries it in.
 void spicule(int i){
    uint32_t id=i*1303+271;
    float A0=tau*rnd(id),depth=rnd(311*id),length=.25f+sq(rnd(72*id))*1.01f;
    if(i%16==2)length+=.52f;
    float foot=.36f+sqrtf(depth)*3.25f;
    float q=R-foot;
    float catchUp=s(.19f,-.28f,q);
    float rise=s(.015f,-.51f,q);
    float phase=sin(7*A0+.93f)*.31f;
    float theta=A0+(.021f+.036f*rnd(id+1))*sin(4*k+A0*3)+.061f*rise*sin(13*A0);
    float rad=min(foot,rim(theta)-.027f)+.127f*catchUp*bipolar(id*11);
    float bite=min(1.f,level(theta,rad)*.76f);
    V root=side(theta)*rad+Y*(.019f+(1-catchUp)*bite*rnd(37*id));
    float tilt=rise*(.81f+phase*.77f+.33f*rnd(212*id))+.13f*catchUp;
    float swing=f*.036f+4.f*depth;
    float alpha=theta+pi+bipolar(id*5)*1.37f+.085f*sinf(swing);
    V flat=side(alpha);
    // Fan out on a moving bead. Higher short axes strike the annulus first.
    V standing=norm(Y*(.82f+.16f*rnd(19*id))+side(theta+phase)*(.22f+.18f*bipolar(683*id))+side(theta+pi/2)*.38f*bipolar(899*id));
    V axis=norm(mix(flat,standing,rise)+Y*(.04f*catchUp+.08f*bite));
    float width=.012f+.03f*sq(rnd(11*id));if(i%16==2)width*=1.45f;
    M O=orient(axis)*rz(3*depth+.66f*rise);
    float bend=.036f*bipolar(19*id);
    float len=length*(.86f+.23f*rise);
    int sides=5+i%3;
    float res=sat(.123f+.19f*catchUp+.645f*rise);
    auto point=[&](float v){return root+axis*(v*len)+O.x*(sq(v)*bend);};
    V shade={res,rnd(id*312),dot(axis,A.cam.axes.z)};
    // Diamond cleavages. Each long face has its own normal and a narrow edge bevel.
    for(int j=0;j<sides;j++){
       float a=tau*j/sides,b=tau*(j+1)/sides;
       V P=O*V{cosf(a),sinf(a),0},Q=O*V{cosf(b),sinf(b),0};
       A.grid(FIBRE,1,3,[&](float x,float y){
         int ix=roundf(y*3);
         float v=ix==0?0:ix==1?.076f:ix==2?.81f+.11f*rnd(id*53+(j+int(x))%sides):1.f;
         float radius=ix==0?.71f:ix==1?1.f:ix==2?.78f:.016f;
         V now=mix(P,Q,x);
         V n=norm(mix(P,Q,.38f+.24f*x)+axis*(ix==3?.39f:0.f));
         return Vertex{point(v)+now*(radius*width),shade,{x,v,tilt},n};
       });
    }
    if(i%2==0&&catchUp>.01f){
      A.ell(KNOT,root+axis*(width*.45f),V{1.55f,.93f,1.51f}*(width*catchUp),shade,{},11,.12f);
    }
 }
 float ringCone(V v,V n,float aperture)const{
    V r=reflect(-v,n);
    // Reverse the scattered ray into the annular condenser fixed on the microscope axis.
    float c=dot(-r,A.cam.axes.z);
    return bell((c-.54f)/aperture)+.46f*bell((c-.34f)/(.82f*aperture));
 }
 V scatter(Hit h)const{
    auto [m,p,n,v,c,q,z,x,y]=h;
    float lit=c.x, fringe=pow4(1-sat(dot(n,v)));
    float sideHighlight=ringCone(v,n,.14f);
    float end=s(.74f,1.f,q.y);
    float edge=s(.34f,.5f,abs(q.x-.5f));
    float angle=.5f+.5f*sin(c.z*13.f+4*q.y);
    float pickup=sideHighlight*(.52f+angle*.54f)+edge*.25f+end*.38f+fringe*.53f+.095f;
    V spectrum=mix(V{.23f,.67f,1.41f},V{1.14f,.71f,.28f},sq(c.y));
    V white=mix(spectrum,V{.94f,1.05f,1.13f},s(.14f,.88f,lit)*.71f);
    float energy=lit*(.82f+.21f*sat(abs(p.y)/.64f));
    V sh=white*((52+energy*410)*pickup+15*energy);
    if(m==KNOT)sh=(V{37,72,104}+V{.94f,.93f,1.f}*(279*fringe+286*sideHighlight))*lit;
    if(control)sh=V{17,26,43}+sh*.27f+V{93,98,116}*(.13f+.32f*fringe);
    if(m==MIRROR)sh=plate(x/2,y/2)+sh*(.35f*expf(p.y*5));
    return sh;
 }
 V plate(int x,int y)const{
    V d=A.cam.axes*V{(x+.5f-A.w*.5f)*A.ss/A.cam.focal,(A.h*.5f-y-.5f)*A.ss/A.cam.focal,-1};
    float dist=-A.cam.eye.y/min(-.001f,d.y);
    V p=A.cam.eye+d*dist;
    float a=atan2f(p.z,p.x),r=len(p);
    float n=noise2(8*p.x,8*p.z),w=noise2(1.1f*p.x,.81f*p.z);
    float tide=r-rim(a);
    V c=V{2.5f,4.4f,10.6f}+V{3.1f,11.9f,19.5f}*(.59f+.41f*w)*bell(tide*.57f);
    c+=V{8,4,27}*(.5f+.5f*sin(a*3+.28f))*bell((r-3.83f+.11f*w)*4);
    c+=V{9,14,31}*(.53f+.41f*n)*bell((r-3.89f+.046f*w)*21);
    if(control)c=V{202,214,229}*(.96f+.04f*w+.019f*n);
    // A reflected light skirt under the lifted whiskers.
    c+=V{26,48,73}*bell(tide*5)*(.16f+.84f*k)*(.62f+.36f*cosf(a*13+.29f));
    return c;
 }
 void shoot(){
    float t=f/143;
    V mid={0,.018f+.631f*k,.47f*(1-k)};
    V eye=mid+ry(.31f*t)*V{-.31f,5.7f-2.93f*k,8.87f-.76f*k};
    A.view(eye,mid,10.72f-4.37f*k,mid+Z*(1.22f-.52f*k),29-8*k,.035f-.075f*t);
    A.keep=1.26f-.41f*k;
    A.bloom=control?.021f:.41f;A.vignette=.36f;
    for(int j=0;j<632;j++)spicule(j);
    if(!control){
     int n=A.verts.size(),nf=A.faces.size();
     for(int j=0;j<n;j++){auto q=A.verts[j];q.p.y*=-1;q.n.y*=-1;A.verts.push_back(q);}
     for(int j=0;j<nf;j++){auto q=A.faces[j];if(min({A.verts[q.a].p.y,A.verts[q.b].p.y,A.verts[q.c].p.y})>.69f)continue;A.faces.push_back({q.a+n,q.b+n,q.c+n,MIRROR});}
    }
    A.expose([&](Hit h){return scatter(h);},[&](int x,int y){return plate(x,y);},false);
    base=A.image;before=A.depths;A.reset();
    // Image the transparent cap separately. Exposed tips pass in front of the refracting surface.
    A.grid(GLASS,384,76,[&](float u,float v){
      float a=tau*u,r=rim(a)*v;
      float drag=s(.73f,1,v)*(.026f+.046f*k)*(.74f+.24f*sin(17*a)+.28f*sin(33*a+31*v));
      float y=level(a,r)+drag*s(.992f,.95f,v);
      return Vertex{side(a)*r+Y*y,gray(1),V{u,v,drag}};
    },true);
    A.expose([&](Hit h){
      auto [m,p,n,v,c,q,z,x,y]=h;
      int i=x/2+y/2*A.w;
      if(before[i].z<z-.004f)return base[i];
      V ref=reflect(-v,n),bend=A.cam.axes.inv(n);
      float fo=pow4(1-sat(dot(v,n)));
      float grazing=ringCone(v,n,.067f);
      float r=q.y,a=tau*q.x;
      float dist=.029f*A.w*sat(p.y*1.35f);
      V scene=A.plate(base,x*.5f+dist*bend.x,y*.5f-dist*bend.y);
      float shell=bell((r-.989f)*140.f),wave=bell((r-.948f)*81);
      float ha=ringCone(v,n,.012f);
      V spectral=mix(V{.64f,.9f,1.23f},rainbow(.5f+a*.24f+r*1.7f),.55f);
      float whisker=pow4(sat(1-abs(ref.x+.31f*ref.y-.33f)*2.96f));
      V flare=spectral*((.56f+.68f*fo)*(grazing*103+ha*155+141*fo)+shell*(163+95*sin(a*3))+.63f*wave*104+whisker*46);
      return scene*(control?.91f:.94f)+flare*(control?.28f:1.f)+V{1.5f,2,4}*(.5f+.5f*r);
    },[&](int x,int y){return base[x+y*A.w];},false);
    for(int i=0;i<int(A.image.size());i++){
       auto& d=A.depths[i];auto& e=before[i];
       if(d.z>e.z)d=e;
       if(d.z>900)d.coc=.93f;
       auto a=A.samples[2*(i%A.w+(i/A.w)*A.rw)];
       if(a.i<0&&e.z<900&&e.z>A.cam.project(V{}).z+1.78f)d.coc=min(d.coc,5.f);
    }
    A.develop();A.write(1.24f);
 }
};
}
void shoot_b(Stage&A){field::Drop(A).shoot();}
