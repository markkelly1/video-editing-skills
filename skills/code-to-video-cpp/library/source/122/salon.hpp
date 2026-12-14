#pragma once
#include "stage.hpp"
// Shared studio for House in a House, based on my own work in units 118 and 120. Set-specific light and materials live with the shots.
inline V C(unsigned col){return rgb(col);}
inline float P4(float x){x*=x;return x*x;}
inline float P8(float x){return sq(P4(x));}
inline float P16(float x){return sq(P8(x));}
inline float P32(float x){return sq(P16(x));}
inline float P64(float x){return sq(P32(x));}
inline float triwave(float x){return abs(frac(x+.5f)-.5f);}
inline V refl(V p,V n){return p-n*(2*dot(p,n));}
inline float n2(float x,float y){
 int i=int(floorf(x)),j=int(floorf(y));x=smooth(x-i);y=smooth(y-j);
 return mix(mix(randpm(i,j),randpm(i+1,j),x),mix(randpm(i,j+1),randpm(i+1,j+1),x),y);
}
inline float ridge(float x,float y){return .54f*n2(x,y)+.28f*n2(x*2.3f,y*2.3f)+.13f*n2(x*5.7f,y*5.7f)+.05f*n2(x*14,y*14);}
inline V profile(std::initializer_list<V> pts,float u){
 int n=int(pts.size()),i=clamp(int((n-1)*u),0,n-2);const V* p=pts.begin(); 
 return spline(p[max(0,i-1)],p[i],p[i+1],p[min(n-1,i+2)],u*(n-1)-i);
}
inline Frame normalFrame(V p,V d,V guide=Z){
 d=unit(d);if(abs(dot(d,guide))>.98f)guide=Y;
 V x=unit(cross(d,guide));return {p,x,d,cross(x,d)};
}
inline V hinge(V a,V b,float l,float m,V pole){
 V e=unit(b-a);float d=len(b-a);float x=(l*l-m*m+d*d)/max(.0001f,2*d);
 return a+unit(pole-e*dot(e,pole))*sqrt(pos(l*l-x*x))+e*x;
}
struct Light {
    float sh,nd,nv,spec,rim,ao;
    V ref;
};
struct Salon:Stage{
 using Stage::Stage;
 V sun=unit({-.6,.9,.3}),key={1.05f,.96f,.8f},fill={.53,.57,.68},sky={.1,.13,.17},glance={.1,.07,.04};
 float contrast=1,spread=1,bias=.01f,occlusion=.48f,occlusionSize=.01f;
 float focus=0,iris=0,grain=1.55f,glow=.16f,threshold=205,vignette=.18f,exposure=1;
 V ray(int x,int y)const{return unit(cam.f.x*((x+.5f-cam.w2)/cam.lens)+cam.f.y*((cam.h2-y-.5f)/cam.lens)-cam.f.z);}
 void lamp(V centre,V dir,float width,int n=1536,float distance=0){
    sun=unit(dir); if(!distance)distance=width*4;
    shadows(n,centre+distance*sun,centre,distance/width);bias=width/n;
 }
 void box(V p,V size,V c,Material mat=MATTE,int subdivisions=1){
    V a=.5f*X*size.x,b=.5f*Y*size.y,d=.5f*Z*size.z;
    auto face=[&](V q,V x,V y){
      grid(subdivisions,subdivisions,mat,c,len(x)*2,len(y)*2,[&](float u,float v){return p+q+(2*u-1)*x+(2*v-1)*y;});
    };
    for(float k:{-1.f,1.f}){face(k*a,b,d);face(k*b,d,a);face(k*d,a,b);}
 }
 void beam(V a,V b,float w,float d,V c,Material m=MATTE,V normal=Z){
    Local f(*this,normalFrame((a+b)*.5f,b-a,normal));box({},{w,len(b-a),d},c,m);
 }
 void rod(V a,V b,float r,V c,Material m=MATTE,int n=12){
    Local f(*this,normalFrame(a,b-a));
    float l=len(b-a);
    grid(n,3,m,c,tau*r,l,[&](float u,float v){float k=v<.1f||v>.9f?.0001f:r;return V(k*sn(u*tau),v<.5f?0:l,k*cs(u*tau));},true);
 }
 void ell(V p,V r,V c,Material m=MATTE,int n=20,Frame ax={}){egg(p,r,c,m,n,max(5,n/2),ax);}
 void hoop(V p,float r,float a,V c,Material m=MATTE,V axis=Y,int n=36,int b=8){
    Local f(*this,normalFrame(p,axis));
    grid(n,b,m,c,tau*r,tau*a,[&](float u,float v){float h=r+a*cs(tau*v);return V(h*sn(tau*u),a*sn(tau*v),h*cs(tau*u));},true);
 }
 void lathe(V p,std::initializer_list<V> pts,V c,Material m=MATTE,int a=36,int steps=3,V dir=Y){
    Local f(*this,normalFrame(p,dir));
    grid(a,(int(pts.size())-1)*steps,m,[&](float u,float v){
        V r=profile(pts,v);return Point({sn(u*tau)*r.x,r.y,cs(u*tau)*r.x},c,u,v);},true);
 }
 void sweep(std::initializer_list<V> pts,std::initializer_list<V> radii,V c,Material m=MATTE,int sides=12,int mul=3,V guide=Z){
    int n=(int(pts.size())-1)*mul;
    V x,z;
    grid(sides,n,m,[&](float u,float v){
        if(u==0){
            V d=unit(profile(pts,min(v+.001f,1.f))-profile(pts,max(v-.001f,0.f)));
            if(abs(dot(d,guide))>.99f)guide=abs(d.x)<.8f?X:Y;
            x=unit(cross(d,guide));guide=z=cross(x,d);
        }
        V r=profile(radii,v);
        return Point(profile(pts,v)+x*(sn(tau*u)*r.x+r.z)+z*(cs(tau*u)*r.y),c,u,v);
    },true);
 }
 template<class Path> void rope(Path f,float r,V c,Material m=MATTE,int n=20,int b=7){tube(n,b,m,c,f,r);}
 float shadowAmount(V p,float n)const{
    if(!LS)return 1;
    V a=light.screen(p);float x=a.x-.5f,y=a.y-.5f;
    if(x<1||y<1||x>=LS-2||y>=LS-2)return 1;
    int i=int(x)+int(y)*LS;x=frac(x);y=frac(y);
    float k=1.f/(sq(a.z)*bias*spread),offs=1.46f+1.86f*(1-abs(n));
    auto get=[&](int i){return sat((a.z-shadow[i])*k+offs);};
    auto pair=[&](int i){return mix(get(i),get(i+1),x);};
    auto row=[&](int i){return pair(i-1)*.22f+pair(i)*.56f+pair(i+1)*.22f;};
    float visibility=mix(row(i),row(i+LS),y)*.6f+mix(pair(i-LS),pair(i),y)*.2f+mix(pair(i+LS),pair(i+2*LS),y)*.2f;
    return mix(1.f,visibility,S(1,.08f*LS,min(min(a.x,a.y),LS-max(a.x,a.y))));
 }
 float cavity(int x,int y,float depth)const{
    if(occlusion<=0)return 1;
    int r=max(2,int(occlusionSize*W));
    if(x<r||y<r||x>=W-r||y>=H-r)return 1;
    const Hit *p=&hits[y*W+x];
    auto pair=[&](int i,float k){
        float u=(p[i].depth-depth)*k,v=(p[-i].depth-depth)*k;
        auto side=[](float a){return clamp(a*1.9f,-.47f,1.f)*sat(1.05f-.25f*abs(a));};
        return pos(side(u)+side(v)-.05f);
    };
    int h=max(1,r/3),q=max(1,2*r/3);
    float k=cam.lens/(r*depth);
    return 1-sat(occlusion*(.28f*(pair(h,3*k)+pair(W*h,3*k))+.13f*(pair(r,k)+pair(W*r,k)+pair(q*(W+1),k)+pair(q*(W-1),k))));
 }
 Light lightAt(const Surface& a,int x,int y,float d)const{
    float nd=dot(a.n,sun),nv=sat(dot(a.n,a.view));
    float sh=shadowAmount(a.p,nd);
    return {sh,nd,nv,sat(dot(unit(sun+a.view),a.n)),P4(1-nv),cavity(x,y,d),refl(-a.view,a.n)};
 }
 V shade(const Surface& a,Light l)const{
    const V& c=a.c;Material m=a.mat;
    if(m==LAMP||m==GLINT||m==FLAME||m==SKY)return c;
    V out=c*(fill+sky*a.n.y+key*(contrast*pos(l.nd)*l.sh)+glance*(l.rim*(.4f+.6f*l.sh)));
    if(m==METAL||m==BRASS||m==STEEL||m==COPPER||m==GLASS||m==EYE||m==GEM){
        V r=l.ref;
        float glass=m==GLASS||m==EYE;
        float env=(.6f+.28f*r.y+.34f*S(-.16,.12,r.y)+.72f*g(r.y,-.24,.11)-.26f*g(r.y,.08,.13));
        float card=S(.052f,.029f,abs(r.y-.43f+.14f*r.x))*S(.74,.46,abs(r.x+.1f));
        out=mix(out,c*env,glass?.28f:.55f)+(key*P64(l.spec)*(glass?215:270)+V(108,144,178)*card)*(.23f+.77f*l.sh)+V(90,117,132)*(l.rim*(.32f+.65f*pos(r.y)));
    }else if(m==CHINA||m==WAX||m==SILK){
        out+=key*((m==CHINA?93.f:42.f)*P32(l.spec)*l.sh+23*l.rim);
    }else if(m==CLOTH||m==HAIR||m==FACE)out+=key*((8*P8(l.spec)+16*l.rim)*(.35f+.65f*l.sh));
    else out+=key*((m==RUBBER?15.f:6.f)*P16(l.spec)*l.sh);
    return out*l.ao;
 }
 template<class Shader,class Background>void expose(Shader fn,Background bg){
    if(LS)raster<true>(); raster<false>();
    color.resize(w*h);z.resize(w*h);
    for(int y=0,i=0;y<h;y++)for(int x=0;x<w;x++,i++){
        int x0=x*2,y0=y*2;const Hit* p=hits.data()+y0*W+x0;
        auto eval=[&](Hit d,int ix,int iy){if(d.t<0)return bg(ray(ix,iy));Surface a=surface(d);return fn(a,lightAt(a,ix,iy,d.depth),1.f/d.depth);};
        if(p[0].t==p[1].t&&p[0].t==p[W].t&&p[0].t==p[W+1].t){
            Hit h={(p[0].depth+p[W+1].depth)*.5f,(p[0].u+p[W+1].u)*.5f,(p[0].v+p[W+1].v)*.5f,p[0].t};
            color[i]=eval(h,x0,y0);z[i]=h.depth;
        }else{
            color[i]=(eval(p[0],x0,y0)+eval(p[1],x0+1,y0)+eval(p[W],x0,y0+1)+eval(p[W+1],x0+1,y0+1))*.25f;
            z[i]=max(max(p[0].depth,p[1].depth),max(p[W].depth,p[W+1].depth));
        }
    }
 }
 void finish(){
    if(focus>0&&iris>0){
        auto small=blur(color,max(1,w/850),1),large=blur(small,max(2,w/330));
        for(int i=0;i<w*h;i++){
            float coc=abs(focus*z[i]-1)*iris;
            color[i]=mix(mix(color[i],small[i],sat(coc)),large[i],S(.9f,3.4f,coc));
        }
    }
    if(glow>0){
        vector<V> bloom(w*h);
        for(int i=0;i<w*h;i++)bloom[i]=color[i]*(sat((luma(color[i])-threshold)/72)*glow);
        auto near=blur(bloom,max(1,w/210)),far=blur(near,max(3,w/51));
        for(int i=0;i<w*h;i++)color[i]+=near[i]*.58f+far[i]*.81f;
    }
    for(int y=0,i=0;y<h;y++)for(int x=0;x<w;x++,i++){
        float vign=1-vignette*(sq((x-w*.5f)*2/w)+sq((y-h*.5f)*1.68f/h));
        float dust=grain*randpm(i,71);V a=color[i]*(exposure*vign);
        auto shoulder=[](float x){return x<=233?x:233+25*(1-1/(1+(x-233)/25));};
        color[i]=V(shoulder(a.x),shoulder(a.y),shoulder(a.z))+dust;
    }
 }
};
