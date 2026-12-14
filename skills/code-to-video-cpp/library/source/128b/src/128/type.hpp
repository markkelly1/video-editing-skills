#pragma once
#include "film.hpp"
#include <string_view>
// Hand-set skeletons on a 6 by 8 em. Make the joints of each glyph in local space.
struct Bar {float x,y,u,v;};
struct Font{
    using Word=std::string_view;
    vector<vector<Bar>> rows;
    Font(){
        for(Word word:{
            "1020506167582818070110 0751","123038 1858","01105061634508285868","00506163436467581807 2343","5058 500562",
            "600003536467581807","605010010718586764531304","0060612838","105061635313010110 1304071858676453","105061675818 6454040110",
            "080210506268 0464","0800506162430364665808","6150100107185867","08004062664808","60000868 0343","600008 0343",
            "6110501001071858676434","0008 6068 0363","1050 3038 1858","605057481807","0008 610568 3468","000868",
            "0800346068","08006860","08005061635303","08005061635303 3368","611050100103536467581807",
            "0060 3038","000718586760","0004386460","00072646586860","0068 6008","003460 3438","00600868",
            "0464 3137","0262 0666","500458","106418","5021212758","1020414718","6018","0353 1555 3038",
            "01102021021101 6707586747475867 0860","2060 41473818","000858 636503","00606808 031364","103138 326266",
            "103138 0464 4863","0161 404418 1454","103040414334 3638","2040 0064 042458","0161 0464 4038 2024",
            "003360 3638","2060 0161 3847 0304","032364 604528 3138","0151632607 3047","306068 0464 131411",
            "2008 6048 0161 0565","105062 304427 4578","0262 605318 144468","3107 0060 4167 1363"
        }){
            vector<Bar> g; float x=0,y=0; bool a=false;
            for(size_t i=0;i<word.size();) {
                if(word[i]==' '){++i;a=false;continue;}
                float u=float(word[i++]-'0')-3.f,v=4.f-float(word[i++]-'0');
                if(a&&(u!=x||v!=y))g.push_back({x,y,u,v});x=u;y=v;a=true;
            }
            rows.push_back(g);
        }
    }
    // Narrow six-sided prismatic strokes. Their sides show on flying characters.
    void cast(Film& f,V o,V A,V B,float em,V col,unsigned key,float bold=1.f){
        auto p=f.project(o); if(p.q<=0)return;
        float r=em*p.q*f.cam.fx;
        if(p.x< -r||p.y< -r||p.x>f.W+r||p.y>f.H+r)return;
        float d=em*.064f*bold;
        V N=norm(cross(B,A));
        if(dot(N,f.cam.eye-o)<0)N=-N;
        V D=N*(d*.84f);
        A*=em*.119f; B*=em*.119f;
        for(auto b:rows[key%rows.size()]){
            V a=o+A*b.x+B*b.y,c=o+A*b.u+B*b.v;
            V t=norm(c-a),off=cross(N,t)*d;
            a-=t*(d*.65f); c+=t*(d*.65f);
            Screen q[2][6];
            for(int i=0;i<6;i++){
                const float xx[]={1,.69f,-.69f,-1,-.69f,.69f};
                const float zz[]={.3f,1,1,.3f,-1,-1};
                const float lum[]={.7f,1.08f,1.08f,.7f,.32f,.32f};
                V O=off*xx[i]+D*zz[i], C=col*lum[i];
                q[0][i]=f.project(a+O,C);q[1][i]=f.project(c+O,C);
                if(i) f.quad(q[0][i-1],q[0][i],q[1][i],q[1][i-1]);
            }
            f.quad(q[0][5],q[0][0],q[1][0],q[1][5]);
            for(auto& edge:q)for(int i=2;i<6;i++)f.tri(edge[0],edge[i-1],edge[i]);
        }
    }
};
