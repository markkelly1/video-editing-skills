#pragma once
#include "film.hpp"
struct Ray{ V o,d; V at(float t)const{return o+d*t;} };
enum Surface {openSky,floorMat,chrome,brass,ruby,wire,cap,obelisk};
struct Contact{float t=1e4f;Surface kind=openSky;V N{},tint{};};
struct Sphere{ V p;float r;Surface kind; };
struct Segment{V a,u;float h,r;Surface kind;};
struct Face{V a,b,c,n,tint;};
inline V reflect(V d,V n){return d-n*(2*dot(n,d));}
inline V transmit(V d,V n,float eta){
    float ci=-dot(d,n),k=1-eta*eta*(1-ci*ci);
    if(k<0)return reflect(d,n);
    return norm(d*eta+n*(eta*ci-sqrtf(k)));
}
inline float dotAA(float a,float radius){
    auto anti=[](float p){return 1.f-abs(2.f*fract(.5f*p)-1.f);};
    if(radius>.83f)return 0;
    radius=max(radius,.00052f);
    return (anti(a+radius)-anti(a-radius))/(2.f*radius);
}
struct Trace {
    vector<Sphere> balls, hardware;
    vector<Segment> lines;
    vector<Face> faces;
    V key=norm({-.47f,.862f,-.392f});
    float footprint;
    void rod(V a,V b,float r,Surface m){
        lines.push_back({a,norm(b-a),len(b-a),r,m});
    }
    void triangle(V a,V b,V c,V colour){
        V n=norm(cross(b-a,c-a));faces.push_back({a,b-a,c-a,n,colour});
    }
    void pyramid(V center,float r,float height,float yaw,V colour){
        for(int j=0;j<4;j++){
            V a=center+rot((X+Z)*r,Y,yaw+j*pi*.5f),b=center+rot((X+Z)*r,Y,yaw+(j+1)*pi*.5f);
            triangle(a,b,center+Y*height,colour);
        }
    }
    void spheres(Ray ray,Contact& hit,const vector<Sphere>& objects)const{
        for(auto& b:objects){
            V q=ray.o-b.p;float y=dot(q,ray.d);
            float h=y*y-len2(q)+b.r*b.r;
            if(h<=0)continue;
            float t=-y-sqrtf(h);
            if(t>.00027f&&t<hit.t)hit={t,b.kind,(q+ray.d*t)/b.r,b.p};
        }
    }
    Contact nearest(Ray ray)const{
        Contact hit;
        if(ray.d.y<-.0000001f&&ray.o.y>0)hit={-ray.o.y/ray.d.y,floorMat,Y,{}};
        spheres(ray,hit,balls);
        if(ray.o.y>1.28f||ray.d.y>0){
            spheres(ray,hit,hardware);
            for(auto& line:lines){
                V q=ray.o-line.a;
                float m=dot(ray.d,line.u),n=dot(q,line.u);
                float a=1-m*m,b=dot(ray.d,q)-m*n,c=len2(q)-n*n-line.r*line.r;
                float h=b*b-a*c;
                if(h<0||a<.000001f)continue;
                float s=(-b-sqrtf(h))/a;
                if(s<.00035f||s>=hit.t)continue;
                float u=n+m*s;
                if(u>0&&u<line.h)hit={s,line.kind,norm(q+ray.d*s-line.u*u),{}};
            }
        }
        if(ray.d.z>0&&ray.o.z+ray.d.z*hit.t>7.2f)for(auto& facet:faces){
            V v=cross(ray.d,facet.c),q=ray.o-facet.a;
            float det=dot(facet.b,v);
            if(abs(det)<1.e-6f)continue;
            float u=dot(q,v)/det;
            if(u<0||u>1)continue;
            V m=cross(q,facet.b);float w=dot(ray.d,m)/det;
            if(w<0||u+w>1)continue;
            float t=dot(facet.c,m)/det;
            if(t>.001f&&t<hit.t)hit={t,obelisk,facet.n,facet.tint};
        }
        return hit;
    }
    V sky(V dir)const{
        float y=sat(dir.y);
        V sky=mix(V(.992f,.871f,.782f),V(.068f,.211f,.926f),s(0.f,.238f,y));
        sky=mix(sky,V(.036f,.044f,.311f),s(.21f,.903f,y));
        V sun=norm({.764f,.496f,1});
        float d=len(dir-sun);
        sky+=V(.964f,.509f,.328f)*(.45f*bell(d*6)+s(.104f,.101f,d));
        if(dir.z<0&&dir.y>.29f&&dir.y<.761f&&abs(dir.x)<.37f)sky+=white*1.03f;
        return sky;
    }
    V visibility(V p,V L)const{
        V v=white;
        for(auto& b:balls){
            V q=b.p-p;
            float d=dot(q,L);
            if(d<.0009f)continue;
            float r=len2(q)-d*d;
            if(r<sq(b.r)-.00056f){
                if(b.kind!=ruby)return V();
                v*=.81f;v=v*V(1.f,.059f,.133f);
            }
        }
        return v;
    }
    V trace(Ray ray,int depth,float width)const{
        Contact hit=nearest(ray);
        if(hit.kind==openSky)return sky(ray.d);
        V p=ray.at(hit.t),N=norm(hit.N);
        if(dot(N,ray.d)>0)N=-N;
        V bounce=reflect(ray.d,N),offset=p+N*.0012f;
        float fresnel=powf(sat(1+dot(ray.d,N)),5);
        float diffuse=sat(dot(N,key));
        float shine=powf(sat(dot(bounce,key)),119.f);
        float step=width+hit.t*footprint;
        if(hit.kind==floorMat){
            float w=clamp(step*1.18f,.0009f,2.f);
            float check=dotAA(p.x*.844f+.5f,w)*dotAA(p.z*.844f+.5f,w/max(.045f,abs(ray.d.y)));
            V surface=mix(V(.046f,.039f,.111f),V(.964f,.969f,.961f),.5f+.5f*check);
            V c=surface*(white*.224f+visibility(p,key)*.736f);
            auto& glass=balls[4];
            V caustic=glass.p-key*(glass.p.y/key.y);
            float d=len(p-caustic);
            c+=V(1.f,.037f,.121f)*(.522f*bell((d-.188f)*12)+.36f*bell(d*4));
            if(depth<1&&step<.327f){
                V reflection=trace({offset,bounce},depth+1,step);
                c=mix(c,reflection,.134f+.153f*fresnel);
            }
            return mix(c,V(.968f,.867f,.804f),s(17.f,94.f,hit.t));
        }
        if(hit.kind==obelisk){
            V c=hit.tint*(.313f+.688f*diffuse)+white*(.27f*shine);
            return mix(c,V(.973f,.76f,.802f),s(12.f,35.f,hit.t)*.48f);
        }
        if(hit.kind==wire)return V(.051f,.051f,.101f)+white*(.32f*diffuse+.8f*shine);
        V spec=visibility(offset,key)*(1.536f*shine);
        V reflected=depth<5?trace({offset,bounce},depth+1,step*1.253f):sky(bounce);
        if(hit.kind==ruby){
            constexpr float ior=1.52f;
            V in=transmit(ray.d,N,1.f/ior);
            V centre=hit.tint;
            float chord=-2.f*dot(p-centre,in);
            V end=p+in*chord;
            V exitN=norm(centre-end);
            V leave=transmit(in,exitN,ior);
            V c=depth<4?trace({end-exitN*.0017f,leave},depth+1,step*1.47f):sky(leave);
            V trans={expf(-.127f*chord),expf(-2.97f*chord),expf(-1.91f*chord)};
            return mix(c*trans+V(.137f,.008f,.019f)*diffuse,reflected,.098f+.889f*fresnel)+spec;
        }
        V metal=hit.kind==brass?V(1.13f,.676f,.217f):V(.942f,.964f,1.013f);
        return metal*(reflected*.952f+white*(.022f+.043f*diffuse))+spec;
    }
};
