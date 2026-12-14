#include "atelier.hpp"

constexpr float axle=.143f,base=.326f,height=2.958f,top=base+height,middle=base+height*.5f;
constexpr int navy=0x233d60,jade=0x91d4be,coral=0xef704e;
const Ink trim(0x252525,.166f),rubber(0x14161b,.044f),zip(0x363537,.073f),rail(0xabaeab,.76f);
struct Motion {
    Frame place;
    float extend,rollAngle,heading;
    Motion(float t,int side){
        bool left=side<0;
        float pull=side?ease(t,left?7:20,left?66:79):0;
        float bring=side?ease(t,left?45:57,left?93:102):1;
        float start=side?(left?-1.83f:-3.52f):0;
        V center={side*2.766f*pull,0,start*(1-bring)-.153f*bring*abs(side)};
        float face=side?side*(.317f*smooth(t,left?33:49,left?94:108)):
                 .007f-.625f*ease(t,-1,37)+.647f*ease(t,36,87);
        place=yaw(center,face);
        heading=side?-side*.395f*PI*smooth(t,left?35:48,left?76:91)-face:0;
        rollAngle=-side*(fabsf(center.x)+center.z-start)/axle;
        float click=side<0?71:side==0?86:101;
        float u=ease(t,click,click+24);
        extend=u+.035f*sinf(PI*rise(t,click+16,click+29));
    }
};
struct Luggage:Model {
    Ink lacquer;
    void castor(int a,int b,const Motion& m){
        V p={a*.841f,axle,b*.423f};
        Frame root=f;f=f*Frame{p};
        box({0,.183f,0},{.348f,.117f,.306f},trim,.048f,4);
        cyl({0,.115f,0},{0,.197f,0},.114f,rubber,22);
        f=f*yaw({},m.heading);
        box({0,.061f,0},{.112f,.203f,.078f},trim,.022f,3);
        f=f*roll({},m.rollAngle);
        for(int s:{-1,1}){
            V out=Z*float(s);
            turn({},out,rubber,{{.036f,0},{.036f,.127f},{.048f,.143f},{.107f,.143f},{.119f,.129f},{.119f,0}},24);
            cyl(out*.115f,out*.125f,.091f,trim,28);
            cyl(out*.124f,out*.127f,.047f,lacquer,24);
            cyl(out*.127f,out*.13f,.026f,rail,20);
            for(int i=0;i<6;i++){
                V d=X*(.073f*cosf(i*PI/3))+Y*(.073f*sinf(i*PI/3));
                cyl(d+out*.124f,d+out*.127f,.008f,rubber,8);
            }
        }
        f=root;
    }
    void handles(float rise){
        // Two telescopic stages slide inside a shallow colour-matched socket.
        float y=top+.079f+rise*.995f;
        box({0,top,-.365f},{1.097f,.067f,.247f},trim,.032f,4);
        for(float s:{-1.f,1.f}){
            V p={s*.403f,top,-.365f};
            box(p+Y*(.254f*rise),{.104f,.071f+.508f*rise,.11f},rail,.022f,3);
            box(p+Y*(.034f+.508f*rise),{.112f,.048f,.115f},trim,.012f);
            box(p+Y*(.039f+.763f*rise),{.083f,.079f+.481f*rise,.087f},rail,.024f,3);
        }
        box({0,y,-.365f},{.986f,.142f,.214f},trim,.061f,6);
        box({0,y+.064f,-.365f},{.31f,.032f,.116f},lacquer,.015f,4);
        for(int s:{-1,1}){
           box({s*.361f,top,.018f},{.175f,.062f,.147f},trim,.021f,3);
           box({s*.346f,top+.035f,.018f},{.129f,.102f,.124f},lacquer,.036f,3);
        }
        box({0,top+.054f,.018f},{.791f,.067f,.146f},lacquer,.032f,4);
    }
    void ribbedFace(int side){
        Frame root=f;f=f*Frame{Y*middle}*yaw({},side==1?0.f:PI);
        box({0,0,.354f},{2.136f,height,.597f},lacquer,.212f,9);
        // Vertical flutes have a domed crown and softly rounded ends.
        const float pitch=.232f;
        for(int j=-3;j<=3;j++){
           float x0=j*pitch;
           auto point=[&](float u,float y){
              float end=max(0.f,fabsf(y)-1.065f+.009f*j*j);
              float q=sq(u/.101f)+sq(end/.149f);
              float bulge=.046f*sq(sat(1-q));
              return V{x0+u,y,.65222f+bulge};
           };
           surface(23,32,lacquer,[&](int i,int k){
              float x=.104f*(2.f*i/23-1);
              float y=(k<=16?-1:1)*((k<=16?16-k:k-16)/16.f);
              y=1.238f*(y<0?-1:1)*(1-sq(1-fabsf(y)));
              V u=point(x+.0007f,y)-point(x-.0007f,y);
              V v=point(x,y+.0007f)-point(x,y-.0007f);
              return vertex(point(x,y),unit(cross(u,v)));
           });
        }
        f=root;
    }
    // The zip follows the radius of the mould. Its cross-section is
    // much smaller than the bend radius at the four corners.
    void band(float width,float offset,Ink material){
        const int N=18;
        auto at=[&](int i,int side){
            int k=i/(N+1);
            float a=.5f*PI*(k+(i%(N+1))/float(N));
            V n={cosf(a),sinf(a),0};
            V center={(k==1||k==2)?-.846f:.846f,middle+(k<2?1.257f:-1.257f),side*width*.5f};
            return vertex(center+n*(.222f+offset),n);
        };
        for(int i=0;i<4*(N+1);i++){
            int j=(i+1)%(4*(N+1));
            quad(at(i,-1),at(j,-1),at(j,1),at(i,1),material);
            for(int s:{-1,1}){
                auto a=at(i,s),b=at(j,s),c=b,d=a;
                c.p=c.p-c.n*.087f;d.p=d.p-d.n*.087f;
                a.n=b.n=c.n=d.n=f.z*float(s);
                quad(a,b,c,d,material);
            }
        }
    }
    void body(const Motion& m,int colour){
        f=m.place;lacquer={colour,.279f};
        box(Y*middle,{2.091f,height-.046f,.771f},lacquer,.213f,8);
        band(.485f,-.005f,lacquer);
        band(.187f,.001f,trim);
        band(.076f,.007f,zip);
        band(.019f,.010f,rubber);
        ribbedFace(-1);ribbedFace(1);
        for(int a:{-1,1})for(int b:{-1,1})castor(a,b,m);
        handles(m.extend);
        for(float s:{-1.f,1.f}){
            box({s*1.076f,middle+.416f,0},{.058f,.523f,.212f},trim,.029f,4);
            box({s*1.105f,middle+.456f,0},{.039f,.203f,.129f},lacquer,.018f,4);
            for(int i=0;i<3;i++)box({s*1.106f,middle+.235f+.041f*i,0},{.028f,.029f,.096f},rubber,.009f);
            for(int a:{-1,1}){
                float z=a*.045f;
                cyl({s*1.092f,middle+.173f,z},{s*1.142f,middle+.131f,z},.02f,rail,10);
                box({s*1.128f,middle+.043f,z},{.029f,.195f,.059f},trim,.012f,3);
            }
        }
    }
};
float edge(float x,float y,float rx,float ry){
    float a=fabsf(x)-rx,b=fabsf(y)-ry;
    return min(0.f,max(a,b))+sqrtf(sq(max(a,0.f))+sq(max(b,0.f)));
}
V sweep(V p,const array<Motion,3>& m){
    V base=V{246,243,236}+ONE*(clamp(p.z*.562f,-12.f,5.f)-.218f*p.x);
    if(p.z>4||p.z<-10)return base;
    float shade=1;
    for(auto &q:m){
        V d=p-q.place.p;
        float x=dot(q.place.x,d),z=dot(q.place.z,d);
        float tread=sq((fabsf(x)-.841f)/.203f)+sq((fabsf(z)-.423f)/.158f);
        float core=edge(x,z,.823f,.498f);
        float footprint=edge(x-.184f,z+.132f,1.f,.468f);
        float wash=edge(x-.816f,z+.672f,1.073f,.623f);
        shade*=1-.68f*expf(-tread)-.394f*(1-smooth(core,-.224f,.615f))
             -.19f*(1-smooth(footprint,-.381f,1.074f))-.098f*(1-smooth(wash,-1.25f,2.115f));
    }
    return mix(V{57,48,42},base,max(0.f,shade));
}
void showroom(int w,int h,float t,unsigned char* dst){
    array<Motion,3> m={Motion(t,-1),Motion(t,0),Motion(t,1)};
    Luggage studio;
    studio.body(m[0],jade);studio.body(m[1],navy);studio.body(m[2],coral);
    int aa=w<800?3:2,W=w*aa,H=h*aa;
    float pull=smooth(t,9,80),lift=ease(t,53,101);
    Lens eye({0,1.69f+.461f*lift,0},{.002f,.003f+.13f*pull+.025f*(t/143),1},W,H,7.31f+2.696f*pull+.278f*t/143);
    Target film(eye);film.draw(studio);
    V lamp=unit({-.774f,1.377f,1.111f});
    int r=w>800?1944:1280;
    Target sun(Lens({0,2,-.45f},lamp,r,r,11.1f),true);sun.draw<true>(studio);Bank diffuse(sun);
    V view=eye.dir,half=unit(view+lamp);
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        V result={};
        for(int j=aa*y;j<aa*(y+1);j++)for(int i=aa*x;i<aa*(x+1);i++){
            int k=j*W+i;
            if(film.d[k]==emptyZ){
                V p=eye.at(i+.5f,j+.5f,0);
                result=result+sweep(p-view*(p.y/view.y),m);continue;
            }
            V p=eye.at(i+.5f,j+.5f,film.d[k]),n=film.norm[k];Ink material=film.col[k];
            if(dot(n,view)<0)n=-n;
            float key=sat(dot(n,lamp));
            float shadow=key<.068f?0:diffuse.occluded(p,n,.071f,0);
            float level=.599f+.074f*n.y-.031f*n.x+.552f*key*(1-.672f*shadow)+.031f*(p.y-1.7f);
            float shine=powf(sat(dot(n,half)),25)*.462f+powf(sat(dot(n,half)),87)*.315f;
            float rim=powf(1-sat(dot(view,n)),2.72f);
            float strip=expf(-sq((n.x-.635f)*8.2f)-sq((n.y-.112f)*1.7f));
            float sheen=(shine+.344f*rim+.424f*strip)*(.166f+.834f*(1-shadow));
            if(material.c==rail.c)level+=.115f*cosf(n.x*16+.491f);
            V c=rgb(material.c)*level+V{245,244,237}*(sheen*material.gloss);
            c=c*(1-.261f*expf(-max(0.f,p.y-.213f)*6.4f));
            result=result+c;
        }
        writePixel(dst+3*(y*w+x),result/float(aa*aa));
    }
}
int main(int argc,char**argv){return movie(argc,argv,showroom);}
