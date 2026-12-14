#include "linework.hpp"

// Assembly plate. One unit is the height of the long bottom drawer.
constexpr float depth=2.48f, width=5.36f, halfLid=2.639f;
const Ink casework{1,1},linkage{2,1},metal{3,.89f},key{4,.81f},fine{5,.744f};
struct Cabinet:Model {
    // A bent strip with two true semicircular ends. Extrusion axis is local Z.
    void flatbar(V a,V b,float radius,float gauge,Ink paint){
        V direction=unit(b-a),n=cross(Z,direction);
        V c=(a+b)*.5f;
        int slices=36;
        auto step=[&](int i){
            int j=i%(slices+2);bool right=j<=slices/2;
            float phi=(right?j:j-1)*2*PI/slices-PI/2;
            V normal=direction*cosf(phi)+n*sinf(phi);
            return Vertex{(right?b:a)+normal*radius,normal};
        };
        for(int i=0;i<slices+2;i++){
            auto u=step(i),v=step(i+1);V h=Z*(gauge*.5f);
            quad(vertex(u.p-h,u.n),vertex(v.p-h,v.n),vertex(v.p+h,v.n),vertex(u.p+h,u.n),paint);
            for(int s:{-1,1}){
                V h0=h*float(s),normal=Z*float(s);
                triangles.push_back({vertex(c+h0,normal),vertex(u.p+h0,normal),vertex(v.p+h0,normal),paint});
            }
        }
    }
    // One continuous rounded rectangle for each rim. The inside is fully modelled.
    void pan(float center,float y,float w,float d,float h,float trim,Ink ink){
        constexpr int n=12,N=(n+1)*4;
        auto pt=[&](int i,float inset,float level){
            int j=i%(n+1),q=i/(n+1)%4;
            float u=(q+j/float(n))*PI*.5f,r=.123f-inset;
            V a={cosf(u),0,sinf(u)};
            V p={center+(q==0||q==3?1:-1)*(w*.5f-.123f),y+level,(q<2?1:-1)*(d*.5f-.123f)};
            return Vertex{p+a*r,a};
        };
        for(int i=0;i<N;i++){
            auto a=pt(i,0,0),b=pt(i+1,0,0),c=pt(i+1,0,h),e=pt(i,0,h);
            auto A=pt(i,trim,trim),B=pt(i+1,trim,trim),C=pt(i+1,trim,h),E=pt(i,trim,h);
            quad(vertex(a.p,a.n),vertex(b.p,b.n),vertex(c.p,c.n),vertex(e.p,e.n),ink);
            quad(vertex(A.p,-A.n),vertex(B.p,-B.n),vertex(C.p,-C.n),vertex(E.p,-E.n),ink);
            quad(vertex(c.p,Y),vertex(e.p,Y),vertex(E.p,Y),vertex(C.p,Y),ink);
            V mid={center,y,0};
            triangles.push_back({vertex(a.p,-Y),vertex(b.p,-Y),vertex(mid,-Y),ink});
            triangles.push_back({vertex(A.p,Y),vertex(B.p,Y),vertex(mid+Y*trim,Y),ink});
        }
    }
    void pivot(V c,V dir){
        cyl(c+dir*.043f,c+dir*.079f,.083f,metal,44);
        cyl(c+dir*.079f,c+dir*.086f,.028f,key,24);
    }
    void spool(V p,float r,float h){
        float margin=.062f;
        turn(p,Y,fine,{{0,0},{0,r},{margin,r},{margin,r-.045f},{h-margin,r-.045f},{h-margin,r},{h,r},{h,.068f},{h-.124f,.068f}},60);
        cyl(p+Y*(h-.133f),p+Y*(h-.12f),.069f,key,32);
        for(int j=0;j<4;j++){
            float y=h*(.24f+.141f*j);
            cyl(p+Y*y,p+Y*(y+.012f),r-.037f,Ink(7,.49f),56);
        }
    }
    void half(int side,float theta,float cover){
        // The two pins in each drawer have the same separation as the ground pins.
        // Equal rigid bars therefore translate the tray without tipping it.
        float dx=1.334f*(cosf(theta)-cosf(2.552f));
        float dy=1.334f*(sinf(theta)-sinf(2.552f));
        float x=(width*.5f-halfLid*.5f+dx)*side;
        float base=1.064f+dy,h=.674f;
        pan(x,base,halfLid,depth,h,.069f,casework);
        // Pair of inside partitions.
        box({x+.329f*side,base+.337f,0},{.057f,.53f,depth-.142f},fine);
        for(int j:{-1,1}){
            V n=Z*float(j);
            for(float pin:{1.391f,2.298f}){
                V a={pin*side,.648f,j*(depth*.5f+.085f)};
                V b=a+V{side*1.334f*cosf(theta),1.334f*sinf(theta),0};
                cyl(a-n*.085f,a-n*.047f,.116f,metal,32);
                cyl(b-n*.085f,b-n*.047f,.116f,metal,32);
                flatbar(a,b,.157f,.098f,linkage);
                pivot(a,n);pivot(b,n);
            }
        }
        // Piano hinge with separate barrels at each end of the rear lip.
        float hingeY=base+h+.078f;
        for(int j:{-1,1}){
            V c={x+.842f*j,hingeY,-depth*.5f};
            cyl(c-X*.215f,c+X*.215f,.069f,metal,24);
            cyl(c-X*.076f,c+X*.076f,.075f,fine,24);
        }
        Frame old=f; f=tilt({x,hingeY,-depth*.5f},-cover);
        box({0,0,depth*.5f},{halfLid,.114f,depth},casework,.047f,5);
        // Turned pull has a short neck and a flat thumb pad.
        V p={0,.054f,depth*.786f};
        turn(p,Y,metal,{{0,0},{0,.119f},{.044f,.119f},{.044f,.074f},{.115f,.074f},{.115f,.164f},{.178f,.164f},{.178f,0}},48);
        f=old;
    }
    void assemble(float t){
        pan(0,0,width,depth,1.03f,.087f,casework);
        // Three small reels are only visible once the drawers separate.
        spool({-.897f,.086f,.208f},.382f,.896f);
        spool({0,.086f,.208f},.379f,.706f);
        spool({.897f,.086f,.208f},.382f,.896f);
        for(int j:{-1,1})
            half(j,2.552f-(2*2.552f-PI)*ease(t,10,91),1.876f*ease(t,76+j*3,132+j*3));
    }
};

void plate(int w,int h,float t,unsigned char* dst){
    Cabinet item;item.assemble(t);
    float move=ease(t,7,95),open=ease(t,72,137);
    float yaw=.432f-.16f*t/143,elev=.423f+.148f*move-.109f*open;
    V eye={sinf(yaw)*cosf(elev),sinf(elev),cosf(yaw)*cosf(elev)};
    V center={0,.92f+.302f*sinf(PI*move)+1.398f*ease(t,78,116),-.14f*open};
    const int aa=w<=640?6:4;
    Drawing art(w,h,aa,center,eye,8.72f+4.44f*move+.31f*open);
    art.paper.draw(item);
    art.trace(2.98f,1.96f,1.52f);
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        V c={};
        for(int j=y*aa;j<(y+1)*aa;j++)for(int i=x*aa;i<(x+1)*aa;i++){
            int m=art.paper.col[j*art.paper.w+i].c;
            c=c+(m==2?V{250,48,32}:m==4?V{15,16,17}:V{255,255,255});
        }
        int k=y*w+x;
        writePixel(dst+3*k,mix(c/float(aa*aa),V{9,10,11},art.heavy[k]));
    }
}
int main(int argc,char** argv){return movie(argc,argv,plate);}
