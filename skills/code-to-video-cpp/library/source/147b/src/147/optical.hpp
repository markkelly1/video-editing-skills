#pragma once
// Orthographic product studio. Distances are in nominal 1024 x 576 film units.
// The camera points down -Z. Colours are floating display values in the range 0..255.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
using std::vector;
using std::min;
using std::max;
constexpr float PI=3.14159265358979f, TAU=2*PI;
inline float sat(float x){return std::clamp(x,0.f,1.f);}
inline float sq(float a){return a*a;}
inline float cub(float a){return a*a*a;}
inline float bell(float x){return expf(-x*x);}
inline float smooth(float x){x=sat(x);return x*x*(3.f-2.f*x);}
inline float ease(float a,float b,float t){return smooth((t-a)/(b-a));}
inline float quint(float a,float b,float t){float x=sat((t-a)/(b-a));return x*x*x*(x*(x*6-15)+10);}
inline float hash(int x,int y){uint32_t k=uint32_t(x)*0x85157af5u+uint32_t(y)*0xa503d719u;k^=k>>16;k*=0x7feb352du;k^=k>>15;k*=0x846ca68bu;k^=k>>16;return k*(1.f/4294967296.f);}
struct V{
    float x,y,z;
    constexpr V(float a=0):x(a),y(a),z(a){}
    constexpr V(float x,float y,float z=0):x(x),y(y),z(z){}
    V operator+(V a)const{return {x+a.x,y+a.y,z+a.z};}
    V operator-(V a)const{return {x-a.x,y-a.y,z-a.z};}
    V operator-()const{return {-x,-y,-z};}
    V operator*(V a)const{return {x*a.x,y*a.y,z*a.z};}
    V operator*(float a)const{return {x*a,y*a,z*a};}
    V operator/(float a)const{return *this*(1.f/a);}
    V& operator+=(V a){return *this=*this+a;}
};
inline V operator*(float a,V v){return v*a;}
inline V rgb(int c){return V((c>>16)&255,(c>>8)&255,c&255);}
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float len(V a){return sqrtf(dot(a,a));}
inline V norm(V a){return a*(1.f/sqrtf(max(1e-16f,dot(a,a))));}
template<class T> T mix(T a,T b,float x){return a+(b-a)*x;}
const V X(1,0,0),Y(0,1,0),Z(0,0,1);
struct M{
    V x=X,y=Y,z=Z;
    V operator*(V p)const{return x*p.x+y*p.y+z*p.z;}
    M operator*(M p)const{return {*this*p.x,*this*p.y,*this*p.z};}
    V inv(V p)const{return {dot(x,p),dot(y,p),dot(z,p)};}
};
inline M rx(float a){float c=cosf(a),s=sinf(a);return {X,{0,c,s},{0,-s,c}};}
inline M ry(float a){float c=cosf(a),s=sinf(a);return {{c,0,-s},Y,{s,0,c}};}
inline M rz(float a){float c=cosf(a),s=sinf(a);return {{c,s,0},{-s,c,0},Z};}
inline V bez(V a,V b,V c,V d,float x){return a*cub(1-x)+b*(3*x*sq(1-x))+c*(3*x*x*(1-x))+d*cub(x);}
struct Placement {
    M r;V p;
    V operator()(V v)const{return p+r*v;}
    Placement at(V v,M m={})const{return {r*m,p+r*v};}
};
