#pragma once
#include "film.hpp"

struct Handle{V p;float r;};
struct Rib{float x,lo,hi,width;};
struct Carve{
    Film& f;
    void bead(V p,V a,V b,V c,int n=12){
        f.ellipsoid(p,a,b,c,n,[](V,V normal){return normal;});
    }
    void pearl(V p,float r,int n=12){bead(p,X*r,Y*r,Z*r,n);}
    template<class F>void hose(int n,int m,F fun,V ref=Z){
        f.tube(n,m,fun,[](V,V normal,float,float){return normal;},ref);
    }
    template<class F>void scales(int n,int m,F path,V ref,float roughness){
        vector<V> centers(n+1),surface((n+1)*m);
        auto grid=[&](int i,int j)->V&{return surface[m*clamp(i,0,n)+(j+m)%m];};
        V U,B;
        for(int i=0;i<=n;i++){
            float k=i/float(n);
            auto [q,r]=path(k);
            centers[i]=q;
            V t=norm(path(min(1.f,k+.00035f)).first-path(max(0.f,k-.00035f)).first);
            if(i==0&&abs(dot(ref,t))>.936f)ref=Y;
            U=norm(cross(t,ref));ref=B=norm(cross(U,t));
            for(int j=0;j<m;j++){
                float theta=j*tau/m;
                V N=U*cosf(theta)+B*sinf(theta);
                float pattern=emboss(i*.2f,j*.2f,m/5);
                float extent=r+roughness*pattern*s(.014f,.062f,r);
                grid(i,j)=q+N*extent;
            }
        }
        f.mesh(n,m,[&](float u,float v){
            int i=int(u*n+.5f),j=int(v*m+.5f);
            V n=norm(cross(grid(i,j+1)-grid(i,j-1),grid(i+1,j)-grid(i-1,j)));
            return RayVertex{grid(i,j),n};
        });
    }
    void tendon(vector<Handle> points,int m=15,int rings=7,V ref=Z){
        auto strand=[&](float u){
            int N=points.size();float v=u*(N-1);
            int j=min(N-2,int(v));v-=j;
            Handle a=points[max(0,j-1)],b=points[j],c=points[j+1],d=points[min(j+2,N-1)];
            V q=hermite(b.p,c.p,(c.p-a.p)*.5f,(d.p-b.p)*.5f,v);
            float r=mix(b.r,c.r,s(0,1,v));
            return std::pair{q,r};
        };
        pearl(points.front().p,points.front().r,7);pearl(points.back().p,points.back().r,7);
        if(m<=26)hose(rings*(points.size()-1),m,strand,ref);
        else scales(2*rings*(points.size()-1),85,strand,ref,.00443f);
    }
    static float emboss(float x,float y,int repeat){
        int i=int(floorf(x));y+=(i&1)?.5f:0.f;
        int j=int(floorf(y));
        unsigned a=86057u*i+837617u*((j+repeat)%repeat);
        float u=fract(x)-.5f+.237f*(rnd(a+1)-.5f);
        float v=fract(y)-.5f+.224f*(rnd(a+2)-.5f);
        float d=(u*u+v*v)*(3.42f+.68f*rnd(a+5));
        return s(1.078f,-.39f,d)*(.651f+.566f*rnd(a));
    }
    template<class F>void hide(const vector<Rib>& ribs,int length,int around,float grain,F map){
        int columns=length*7,rows=around*7;
        vector<V> surface((columns+1)*rows);
        auto row=[&](int i,int j)->V&{return surface[clamp(i,0,columns)*rows+(j+rows)%rows];};
        for(int i=0;i<=columns;i++){
            float u=i/float(columns),v=u*(ribs.size()-1);
            int k=min(int(ribs.size())-2,int(v));v-=k;
            Rib a=ribs[max(0,k-1)],b=ribs[k],c=ribs[k+1],d=ribs[min(int(ribs.size())-1,k+2)];
            auto read=[&](float Rib::* field){
                float A=a.*field,B=b.*field,C=c.*field,D=d.*field;
                return B+.5f*v*((C-A)+v*((2*A-5*B+4*C-D)+v*(-A+3*B-3*C+D)));
            };
            float x=read(&Rib::x),bottom=read(&Rib::lo),top=read(&Rib::hi),width=read(&Rib::width);
            for(int j=0;j<rows;j++){
                float theta=tau*j/rows,lift=cosf(theta),side=sinf(theta);
                float h=emboss(u*length,j/7.f,around)*grain*s(.03f,.17f,width);
                float z=side*width*(1.f-.199f*lift+.072f*sq(lift));
                float y=mix(bottom,top,.5f+.5f*lift);
                row(i,j)=map(V{x,y+h*lift,z+h*side});
            }
        }
        for(int i:{0,columns}){
            V p=(row(i,0)+row(i,rows/2))*.5f;
            V n=norm(row(i,0)-row(i==0?1:i-1,0));
            for(int j=0;j<rows;j++)f.face({p,n},{row(i,j),n},{row(i,j+1),n});
        }
        f.mesh(columns,rows,[&](float u,float v){
            int i=int(u*columns+.5f),j=int(v*rows+.5f);
            V n=norm(cross(row(i,j+1)-row(i,j-1),row(i+1,j)-row(i-1,j)));
            return RayVertex{row(i,j),n};
        });
    }
};
