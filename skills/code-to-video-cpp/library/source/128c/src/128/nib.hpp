#pragma once
#include "film.hpp"

// The only deposit on the page is a black dot. The depth pass never contributes tone.
struct Engraving{
    struct Mark {V p;float dark;};
    struct Face {Mark a,b,c;unsigned seed;};
    Film& f; vector<Face> surfaces; unsigned base=126197u;
    Engraving(Film& film):f(film){surfaces.reserve(290000);}
    void face(Mark a,Mark b,Mark c){
        f.tri(f.project(a.p),f.project(b.p),f.project(c.p));
        surfaces.push_back({a,b,c,base+=137123u});
    }
    template<class F>void patch(int nx,int ny,F g){
        vector<Mark> prev(ny+1);
        for(int i=0;i<=nx;i++){
            Mark last{},old{};
            for(int j=0;j<=ny;j++){
                Mark q=g(float(i)/nx,float(j)/ny);
                if(i&&j){face(old,last,q);face(old,q,prev[j]);}
                old=prev[j];prev[j]=q;last=q;
            }
        }
    }
    template<class G>void orb(V p,V A,V B,V C,int n,G value){
        patch(n,2*n,[&](float u,float v){
            float x=cosf(tau*v)*sinf(pi*u),y=cosf(pi*u),z=sinf(tau*v)*sinf(pi*u);
            V P=p+A*x+B*y+C*z;
            V N=norm(A*(x/len2(A))+B*(y/len2(B))+C*(z/len2(C)));
            return Mark{P,value(P,N,x,y,z)};
        });
    }
    template<class F,class G>void branch(int n,int m,F path,G value,V ref=Z){
        V Q,U,W;float r;
        patch(n,m,[&](float u,float v){
            if(v==0.f){
                auto s=path(u);Q=s.first;r=s.second;
                V T=norm(path(min(1.f,u+.001f)).first-path(max(0.f,u-.001f)).first);
                if(u==0&&abs(::dot(T,ref))>.97f)ref=X;
                U=norm(cross(T,ref));W=ref=cross(U,T);
            }
            V N=U*cosf(tau*v)+W*sinf(tau*v);
            V P=Q+N*r;
            return Mark{P,value(P,N,u,v)};
        });
    }
    void ink(Screen a,float r){
        int x0=max(0,int(floorf(a.x-r))),x1=min(f.W-1,int(a.x+r));
        int y0=max(0,int(floorf(a.y-r))),y1=min(f.H-1,int(a.y+r));
        for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
            float d2=sq(x+.5f-a.x)+sq(y+.5f-a.y);
            if(d2<sq(r))f.pix[y*f.W+x].c=V();
        }
    }
    void dot(V p,float d,float facing,unsigned key,float scale=1.f){
        if(d<.002f)return;
        Screen a=f.project(p);
        if(a.x<0||a.x>=f.W||a.y<0||a.y>=f.H)return;
        float q=f.pix[int(a.y)*f.W+int(a.x)].q;
        float depth=(q-a.q)/(a.q*a.q);
        float occlusion=s(.014f,.001f,depth);
        if(occlusion<.002f)return;
        // Lift the outer turning edge, then thin the supply of marks by projected area.
        float projected=max(.113f,facing);
        float rim=s(.47f,.04f,facing);
        d=sat(d+.19f*rim);
        float probability=projected*min(1.f,1.68f*d);
        float amount=s(probability+.035f,probability-.035f,rnd(key+31));
        float size=(.79f+.35f*rnd(key+34))*(.81f+.55f*sq(d)+.26f*quart(d));
        float r=scale*size*sqrtf(occlusion*amount)*f.H/576.f;
        if(r>.15f)ink(a,r);
    }
    void print(){
        for(auto& px:f.pix)px.c=white;
        for(const auto& tri:surfaces){
            V p=tri.a.p,ab=tri.b.p-p,ac=tri.c.p-p;
            V N=cross(ab,ac);
            float area=len(N)*.5f;
            if(area<.00000001f)continue;
            float facing=abs(::dot(norm(N),norm(f.cam.eye-p)));
            float n=area*9530.f;
            int count=int(n+rnd(tri.seed));
            float dx=rnd(tri.seed+247),dy=rnd(tri.seed+137);
            for(int k=0;k<count;k++){
                float u=fract(dx+k*.754877666f),v=fract(dy+k*.569840295f);
                if(u+v>1.f){u=1-u;v=1-v;}
                float dark=tri.a.dark*(1-u-v)+tri.b.dark*u+tri.c.dark*v;
                dot(p+ab*u+ac*v,dark,facing,tri.seed+k*12357u);
            }
        }
    }
};
