#include "atelier.hpp"
#include "die.hpp"
#include "diffusion.hpp"

unsigned hash(unsigned x){x^=x>>16;x*=0x7feb352d;x^=x>>15;x*=0x846ca68b;x^=x>>16;return x;}
float grain(float x,float y){
    unsigned i=int(floorf(x)),j=int(floorf(y));
    auto f=[](unsigned u,unsigned v){return float(hash(u+243177u*v)&65535)/65535.f-.5f;};
    float a=smooth(x-floorf(x),0,1),b=smooth(y-floorf(y),0,1);
    return (1-b)*((1-a)*f(i,j)+a*f(i+1,j))+b*((1-a)*f(i,j+1)+a*f(i+1,j+1));
}
struct Press:Model {
    void head(const Die& die,float t){
        float u=ease(t,-3,32),v=smooth(t,12,47);
        f.p={-3.58f*v,3.35f*v,.002f+1.365f*u};
        box({0,0,.186f},{2.738f,2.214f,.194f},bronze,.061f,7);
        box({0,0,.298f},{2.566f,2.05f,.039f},iron,.017f,4);
        box({0,0,.345f},{2.539f,2.024f,.083f},bronze,.031f,5);
        for(float s:{-1.f,1.f})for(float r:{-1.f,1.f}){
            V p={1.061f*s,.817f*r,.384f};
            turn(p,Z,iron,{{0,0},{0,.072f},{.009f,.072f},{.022f,.061f},{.022f,.036f}},32);
            cyl(p+Z*.016f,p+Z*.021f,.037f,ebony,6);
        }
        turn({0,0,.385f},Z,bronze,{{0,0},{0,.565f},{.033f,.565f},{.056f,.532f},{.056f,.413f},
                 {.079f,.398f},{.151f,.398f},{.166f,.373f},{.166f,0}},80);
        turn({0,0,.536f},Z,iron,{{0,0},{0,.275f},{.142f,.275f},{.174f,.228f},{1.243f,.228f},{1.243f,0}},70);
        turn({0,0,.772f},Z,ebony,{{0,0},{0,.269f},{.036f,.326f},{.151f,.337f},{.514f,.295f},{.88f,.221f},{1.41f,.217f},{1.66f,.35f},{1.922f,.281f},{1.996f,0}},72);
        // The sole of the die is the part that touches the foil.
        Swallow swallow;
        for(auto e:swallow.edges){
            V n=unit(cross(e.b-e.a,Z));
            quad(vertex(e.a,n),vertex(e.b,n),vertex(e.b+Z*.12f,n),vertex(e.a+Z*.12f,n),bronze);
        }
        die.shape(*this,bronze,0,[&](int i,int j){return vertex(Die::sample(i,j),-Z);});
        f={};
    }
    void peel(const Die& die,float t){
        // Feed a constant length of film around a cylindrical bend. Keep
        // the detached end tangent to the curl, then carry it off the card.
        float feed=smooth(t,29,99);
        float pull=smooth(t,82,112);
        float front=-1.475f+3.151f*feed;
        float radius=.179f+.037f*sinf(feed*PI);
        float bend=2.338f+.239f*feed;
        vector<Vertex> row(Die::N+1);
        for(int i=0;i<=Die::N;i++){
            float x=Die::sample(i,0).x;
            float length=max(0.f,front-x);
            float a=min(bend,length/radius);
            float run=length-a*radius;
            float u=x+length-radius*sinf(a)-run*cosf(a);
            float z=radius*(1-cosf(a))+run*sinf(a);
            row[i]=vertex({u+2.951f*pull,0,.004f+z+pull*.682f},{sinf(a),0,cosf(a)});
        }
        die.shape(*this,0,carrier,[&](int i,int j){
            Vertex a=row[i];a.p.y=Die::sample(i,j).y;return a;
        });
    }
    Press(const Die& die,float t){
        if(t<112)triangles.reserve(531000);
        if(t<47)head(die,t);
        if(t<112)peel(die,t);
    }
};
V metal(V p,V n,V view,float t,int type){
    V r=n*(2*dot(n,view))-view;
    float sweep=-1.51f+3.061f*smooth(t,83,149);
    float x=p.x+.46f*p.y+.078f*sinf(4*p.y)+r.x*1.663f+r.y*.539f;
    float broad=expf(-sq((x-sweep)*1.77f));
    float strip=expf(-sq((x-sweep+.117f)*6.39f));
    float dim=expf(-sq((x-sweep-.57f)*3.194f));
    float left=expf(-sq((x-sweep+1.238f)*2.034f));
    float grazing=powf(sat(1-dot(n,view)),1.94f);
    float w=.624f+.307f*broad-.247f*dim+.105f*left+.091f*sinf(3.48f*x+1.2f);
    if(type==leaf){
        V c=mix(V{107,58,9},V{255,204,74},sat(w*1.171f));
        c=c+V{27,62,131}*(strip+.519f*broad+.389f*left)+V{60,55,35}*grazing;
        c=c+V{45,39,41}*(n.x*(-.78f)+n.y*.66f);
        return c;
    }
    if(type==carrier){
        V c=mix(V{113,60,23},V{253,211,142},sat(w+.081f));
        float box=expf(-sq((r.x-.218f)*5.15f))+expf(-sq((r.x+.841f)*4.19f));
        return c+V{43,66,98}*(.365f*strip+.766f*box+.627f*grazing);
    }
    float studio=.36f+.415f*smooth(r.y,-.745f,.482f)+.119f*sinf((p.x+r.x)*3.72f);
    float window=powf(sat(1-sq(r.x-.46f)*9.6f),2.f)*.84f
          +.697f*expf(-sq((r.x+.526f+.047f*p.x)*9.72f))+.13f*grazing;
    if(type==iron)return V{184,181,171}*studio+V{145,145,139}*window;
    if(type==ebony)return V{56,48,39}*studio+V{52,54,55}*(window+.5f*grazing);
    return V{247,179,76}*studio+V{108,114,103}*window+V{28,10,7}*strip;
}
V desk(V p){
    V q=p-V{.047f,-.061f,0};
    float x=fabsf(q.x)-2.179f,y=fabsf(q.y)-1.379f;
    float d=sqrtf(sq(max(0.f,x))+sq(max(0.f,y)));
    float contact=.39f*expf(-d*29)+.126f*expf(-d*6.49f);
    return V{227,216,194}*(1-contact+.015f*p.y-.016f*p.x);
}
void impression(int w,int h,float t,unsigned char* dst){
    static const Die die;
    static const Model card=die.impression();
    Press press(die,t);
    int aa=w>800?2:3,W=w*aa,H=h*aa;
    float u=t/143;
    Lens eye({0,0,0},{.376f-.526f*u,-.719f+.461f*u,1},W,H,6.871f-.798f*smooth(t,47,156));
    Target film(eye);film.draw(card);film.draw(press);
    V lamp=unit({-.689f,.868f,1.44f});
    int r=w>800?1152:832;
    Target sun(Lens({0,0,0},lamp,r,r,7.2f),true);sun.draw<true>(press);
    Bank shadows(sun);
    BedShadow bed(sun,!press.triangles.empty());
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        V total={};
        for(int j=y*aa;j<(y+1)*aa;j++)for(int i=x*aa;i<(x+1)*aa;i++){
            int idx=j*W+i;
            float depth=film.d[idx];
            V p=eye.at(i+.5f,j+.5f,depth==emptyZ?0.f:depth),n=film.norm[idx];
            int k=film.col[idx].c;
            if(depth==emptyZ){p=p-eye.dir*((p.z+.127f)/eye.dir.z);n=Z;k=0;}
            if(dot(n,eye.dir)<0)n=-n;
            V c;
            if(k==0)c=desk(p);
            else if(k==stock){
                float lighting=.641f+.475f*dot(n,lamp)-.036f*p.x+.048f*p.y;
                float grainA=grain(p.x*192,p.y*251),grainB=grain(p.x*74,p.y*93);
                float fibre=10*grainA+6*grainB+2*grain(p.x*17,p.y*21);
                c=V{14,62,51}*lighting+ONE*fibre;
                c=c+V{81,96,96}*(.094f*powf(sat(dot(n,unit(lamp+eye.dir))),16));
            }else{
                c=metal(p,n,eye.dir,t,k);
                if(k==leaf||k==carrier)c=c+ONE*(16*grain(p.x*173,p.y*231)+8*grain(p.x*61,p.y*49));
                else c=c+ONE*(6*grain(p.x*287,p.y*40));
            }
            if(!press.triangles.empty()){
                float a=k<=leaf||(k==carrier&&p.z<.005f)?bed.at(p):shadows.occluded(p,n,.015f,.055f);
                c=c*(1-a*(k==stock?.545f:.463f));
            }
            total=total+c;
        }
        writePixel(dst+3*(y*w+x),total/float(aa*aa));
    }
}
int main(int argc,char**argv){return movie(argc,argv,impression);}
