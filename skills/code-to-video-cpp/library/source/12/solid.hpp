#pragma once
// Camera and triangle rasteriser used by the three physical sets.
// Positive Y is up. The optical axis in a level camera points along Z.
struct Camera {
    V origin,right,up,axis;
    float f,ox,oy;
    Camera(V position,V aim,int w,int h,float focal,float roll=0):
        origin(position),f(w*focal),ox(.5f*w),oy(.5f*h){
        axis=unit(aim-origin);
        V r=unit(cross(V(0,1,0),axis)),u=cross(axis,r);
        right=r*cos(roll)+u*sin(roll);up=cross(axis,right);
    }
    V project(V p)const{
        p-=origin;float z=dot(p,axis);
        return {ox+dot(p,right)*(f/z),oy-dot(p,up)*(f/z),z};
    }
    V ray(float x,float y)const{return axis+right*((x-ox)/f)+up*((oy-y)/f);}
};
struct Vertex {V p,c;};
struct Solid:Frame {
    Camera cam;
    vector<float> z;
    vector<int>* touched=nullptr;
    V sun=unit(V(-.54f,.63f,-.19f));
    V key=.74f,fill=.19f;
    Solid(int w,int h,Camera cam):Frame(w,h),cam(cam),z(w*h,1e7f){}
    Vertex vertex(V p,V c)const {return {cam.project(p),c};}
    void triangle(Vertex a, Vertex b, Vertex c){
        if(min(min(a.p.z,b.p.z),c.p.z)<.025f)return;
        int x0=max(0,int(ceilf(min(a.p.x,min(b.p.x,c.p.x))))),x1=min(w-1,int(floorf(max(a.p.x,max(b.p.x,c.p.x)))));
        int y0=max(0,int(ceilf(min(a.p.y,min(b.p.y,c.p.y))))),y1=min(h-1,int(floorf(max(a.p.y,max(b.p.y,c.p.y)))));
        if(x0>x1||y0>y1)return;
        V r=b.p-a.p,s=c.p-a.p;
        float d=r.x*s.y-s.x*r.y;
        if(abs(d)<1e-6f)return;
        float hi=1.f/d,du=s.y*hi,dv=-r.y*hi;
        V A=a.c/a.p.z,B=b.c/b.p.z,C=c.c/c.p.z;
        float za=1.f/a.p.z,zb=1.f/b.p.z,zc=1.f/c.p.z;
        for(int y=y0;y<=y1;y++){
            float u=((x0-a.p.x)*s.y-(y-a.p.y)*s.x)*hi;
            float v=((y-a.p.y)*r.x-(x0-a.p.x)*r.y)*hi;
            for(int x=x0;x<=x1;++x,u+=du,v+=dv){
                float l=1-u-v;
                if(u<-.00001f||v<-.00001f||l<-.00001f) continue;
                int i=x+y*w;
                float iz=l*za+u*zb+v*zc;
                if(iz*z[i]>1){ if(touched&&z[i]>1e6f)touched->push_back(i); z[i]=1/iz;px[i]=(A*l+B*u+C*v)*z[i]; }
            }
        }
    }
    void quad(Vertex a,Vertex b,Vertex c,Vertex d){
        triangle(a,b,c);triangle(c,d,a);
    }
    V surface(V p,V n,V albedo)const{
        float k=max(0.f,dot(n,sun));
        return albedo*(fill*(.72f+n.y*.28f)+key*k);
    }
    void face(V a,V b,V c,V d,V albedo){
        V n=unit(cross(b-a,d-a));
        if(dot(a-cam.origin,n)>0)n=-n;
        V col=surface((a+b+c+d)*.25f,n,albedo);
        quad(vertex(a,col),vertex(b,col),vertex(c,col),vertex(d,col));
    }
    void block(V center,V x,V y,V z0,V col){
        V a=center-x-y-z0,b=a+x*2,c=b+y*2,d=a+y*2,e=a+z0*2,f=e+x*2,g=f+y*2,h=e+y*2;
        face(a,b,c,d,col);face(e,f,g,h,col);
        face(a,b,f,e,col);face(d,c,g,h,col);
        face(a,d,h,e,col);face(b,c,g,f,col);
    }
    void stick(V a,V b,float ra,float rb,V col,int sides=6){
        V d=unit(b-a),u=unit(cross(d,abs(d.y)>.8f?V(1,0,0):V(0,1,0))),v=cross(d,u);
        Vertex p,q,s=vertex(a,surface(a,-d,col)),t=vertex(b,surface(b,d,col));
        for(int i=0;i<=sides;++i){
            float k=i*TAU/sides;
            V n=u*cos(k)+v*sin(k);
            V light=surface((a+b)*.5f,n,col);
            Vertex r=vertex(a+n*ra,light),z0=vertex(b+n*rb,light);
            if(i){quad(p,q,z0,r);triangle(p,r,s);triangle(q,z0,t);}
            p=r;q=z0;
        }
    }
    void wire(V a,V b,float radius,V col){
        V d=unit(cross(b-a,(b+a)*.5f-cam.origin))*radius;
        quad(vertex(a-d,col),vertex(a+d,col),vertex(b+d,col),vertex(b-d,col));
    }
};
