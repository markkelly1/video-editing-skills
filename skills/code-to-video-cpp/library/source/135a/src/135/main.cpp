// An envelope and an unread message, cast in layers of coloured silicone.
#include "studio.hpp"
struct Mail : Studio {
    float frame,open,hop,land;Placement board;V button;float buttonR;
    Mail(int w,int h,float t):Studio(w,h),frame(t){
        open=ease(15,40,t)-ease(76,94,t);
        hop=quint(43,71,t);
        land=ease(74,102,t);
        float yaw=-.27f+.68f*ease(4,46,t)-.72f*ease(47,105,t)+.17f*ease(104,160,t);
        float tilt=.18f-.39f*ease(18,46,t)+.40f*ease(52,108,t);
        float roll=-.125f+.18f*ease(2,33,t)+.055f*bell((t-64)/20)-.2f*ease(69,99,t)+.065f*ease(107,148,t);
        float jump=-7*bell((t-13)/5)+10*bell((t-28)/9)-16*bell((t-50)/9)-21*bell((t-69)/18)-11*bell((t-101)/4)+4*bell((t-107)/6);
        board={rz(roll)*ry(yaw)*rx(tilt),{12-20*hop,-6+jump+4*sinf(t*.067f),0}};
        dx=-.40f;dy=.65f;
    }
    // Minkowski sums of convex outlines and a spherical edge roundover. The narrow
    // straight sections between arcs keep the envelope folds tactile under a raking light.
    void panel(Placement t,vector<V> poly,float corner,float r,V col,int id){
        V centre;for(auto p:poly)centre+=p;centre=centre/float(poly.size());
        vector<std::pair<V,V>> loop;
        for(int j=0;j<int(poly.size());++j){
            V b=poly[j],a=poly[(j+poly.size()-1)%poly.size()],c=poly[(j+1)%poly.size()];
            V m=norm(cross(b-a,Z)),n=norm(cross(c-b,Z));
            float u=atan2f(m.y,m.x),v=atan2f(n.y,n.x);if(v<u)v+=TAU;
            for(int k=0;k<=20;k++){
                float o=mix(u,v,k/20.f);loop.push_back({b,{cosf(o),sinf(o),0}});
            }
        }
        vector<Vertex> prev;
        for(int j=0;j<=20;j++){
            float phi=(j/20.f-.5f)*PI;
            vector<Vertex> row;
            for(auto [p,n]:loop){
                V N=Z*sinf(phi)+n*cosf(phi);
                row.push_back({t(p+n*(corner-r)+N*r),t.r*N,col});
            }
            for(int k=0;k<int(loop.size());k++){
                int l=(k+1)%loop.size();
                if(j){triangle(prev[k],prev[l],row[l],id);triangle(prev[k],row[l],row[k],id);}
                if(j==0||j==20)triangle(row[k],row[l],{t(centre+Z*(j?r:-r)),t.r.z*(j?1.f:-1.f),col},id);
            }
            row.swap(prev);
        }
    }
    void envelope(){
        float t=frame;
        slab(board.at({0,0,-30}),{185,185,33},76,31,rgb(0x366aff),1,35);
        Placement base=board.at({0,-10,0});
        slab(base.at({0,0,16}),{131,86,12},25,11,rgb(0xdddffb),2);
        slab(base.at({0,3,27}),{123,79,4},20,4,rgb(0xabbbe2),3);
        // Thick welt around the pocket. Slightly different whites distinguish the folds.
        for(float x:{-1.f,1.f}){
            slab(base.at({121*x,0,38}),{10,68,23},9,8,rgb(0xdee7ff),2);
            V a(-112*x,-65),b(5*x,0),c(-112*x,65);
            panel(base.at({0,0,53}),x>0?vector<V>{a,b,c}:vector<V>{a,c,b},17,10,rgb(0xe7ebff),2);
        }
        panel(base.at({0,0,62}),{{-109,-68},{109,-68},{0,1}},16,9,rgb(0xfbf9ff),2);
        float flap=2.91f*open+.135f*bell((t-42)/3.8f)-.048f*bell((t-49)/4)+.12f*bell((t-98)/2.6f);
        float z=76-55*ease(.92f,2.65f,flap);
        float fold=1-ease(.14f,1.2f,flap);
        if(fold>.01f)slab(base.at({0,75,26+20*fold}),{119,9,5+23*fold},8,5,rgb(0xf3f4ff),2);
        Placement lid=base.at({0,70,z},rx(-flap));
        panel(lid,{{-109,0},{0,-92},{109,0}},16,10,rgb(0xfffcf6),4);
    }
    void badge(){
        float t=frame;
        float punch=bell((t-102)/3.3f), rebound=bell((t-109)/4.2f);
        float east=ease(62,103,t);
        float x=151*east-21*bell((t-62)/11)+5*bell((t-101)/5)-3*rebound;
        float y=-41+206*hop-17*land-5*punch+4*rebound;
        float z=36+103*ease(57,74,t)-74*land-10*punch+12*rebound;
        float size=.43f+.65f*ease(49,74,t)+.083f*bell((t-76)/6)+.055f*punch-.016f*rebound;
        float swivel=-.50f*bell((t-57)/10)+.87f*bell((t-81)/10)-.19f*bell((t-97)/6)+.12f*rebound;
        float swing=.41f*bell((t-64)/14)-.23f*bell((t-83)/10)+.11f*rebound;
        button={x,y,z};buttonR=61*size;
        Placement b=board.at(button,ry(swivel)*rx(.14f*hop-.15f*land)*rz(swing));
        slab(b,V(61,61,24)*size,61*size,22*size,rgb(0xff304b),5,36);
        V a=b(V(-15,15,23)*size),u=b(V(3,27,23)*size),v=b(V(3,-27,23)*size);
        line(a,u,8*size,rgb(0xfffafe),6);
        line(u,v,8*size,rgb(0xfffafe),6);
    }
    V shade(int x,int y){
        int i=y*w+x;Hit g=hit[i];
        V p=pixel(x,y,g.z);
        if(!g.id){
            // High key paper sweep. A moving penumbra ties the hovering tile to the sweep.
            float a=.6f+.22f*p.x/510-.43f*p.y/288;
            V c=mix(rgb(0xfffdf4),rgb(0xf3dace),sat(a));
            V q=board.r.inv(V(p.x-17,p.y+45,0)-board.p);
            float u=max(0.f,fabsf(q.x)-100),v=max(0.f,fabsf(q.y)-93);
            float d=sqrtf(u*u+v*v);
            c=c*(V(1)-V(.162f,.152f,.083f)*(bell(d/122)+.4f*bell((d-36)/78)));
            return c;
        }
        V n=norm(g.n),q=board.r.inv(p-board.p);
        float ao=ambient(x,y,n,g.z,33), sh=shadowAt(p,.40f,2.1f);
        float key=dot(n,norm({-.54f,.7f,.68f})),top=n.y, grazing=1-sat(n.z);
        V c=g.c;
        if(g.id==1){
            c=mix(rgb(0x3f40f3),rgb(0x26b5fc),sat(.53f+.00238f*q.y-.00056f*q.x));
            c+=V(12,13,0)*bell((q.y-120)/72);
        }
        if(g.id==5)c+=V(4,9,2)*max(0.f,n.y);
        float a=dot(n,norm({-.34f,.46f,.84f})),b=dot(n,norm({.74f,.13f,.51f}));
        float light=.817f+.217f*key+.054f*top+.032f*n.z;
        c=c*V(light,light+.007f,light+.019f);
        c+=V(26,26,48)*sq(grazing)+V(8,7,20)*max(0.f,-n.y);
        c+=V(1,.92f,.91f)*(powf(sat(a),g.id==5?22:14)*(g.id==5?61:34)+powf(sat(b),17)*23);
        if(g.id==1)c+=V(30,39,39)*powf(sat(dot(n,norm({-.16f,.85f,.50f}))),12);
        c=c*(V(1)-V(.86f,.87f,.63f)*ao);
        c=c*(V(1)-V(.31f,.27f,.108f)*sh);
        if(g.id<5){
            V d=q-button;float h=max(0.f,-d.z);
            float reach=len(V(d.x-5,d.y+10))-buttonR;
            float proximity=ease(41,-14,reach)*ease(179,37,h)*ease(0,20,h);
            c=c*(V(1)-V(.13f,.23f,.13f)*proximity)+V(12,0,3)*proximity;
        }
        auto toe=[](float a){return a<230.f?a:230.f+25*(1-expf(-(a-230.f)/25));};
        return {toe(c.x),toe(c.y),toe(c.z)};
    }
    void expose(){
        envelope();badge();
        for(int y=0;y<h;y++)for(int x=0;x<w;x++)img[y*w+x]=shade(x,y);
    }
};
int main(int argc,char** argv){
    if(argc!=6)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),n=atoi(argv[5]);
    for(int i=f;i<f+n;i++){
        int aa=2;
        const bool active=i>=17&&i<=103;
        Mail m(w*aa,h*aa,i-(active?.12f:0.f));
        m.expose();
        if(active){
            Mail b(w*aa,h*aa,i+.12f);
            b.expose();
            for(size_t k=0;k<m.img.size();k++)m.img[k]=mix(m.img[k],b.img[k],.5f);
        }
        m.write(aa,1.35f);
    }
}
