#include "studio.hpp"
enum Finish {Yellow=1,Red,Azure,Gum,Handle,Strip,Wood,Steel,Black,Hide,Laces,Dark,White,Yolk,Fry,Coil,Plastic,Stitch};
constexpr float span=2.42f;
// X is measured on a continuous strip of three sound stages. Both sides
// of each splice evaluate the same instant of the flight.
struct Beat {
    float f,bat,spring,pan,sizzle,impulse;
    V ball;
    Beat(float f):f(f){
        bat=1.196f-.126f*gauss((f-17)/4)+.132f*gauss((f-21)/4)
              -.237f*gauss((f-39)/4)+.24f*gauss((f-45)/4);
        spring=1.957f-.556f*gauss((f-68)/4.7f)+.336f*gauss((f-75)/4.13f)+.056f*sinf((f-76)*.629f)*gauss((f-87)/16);
        pan=1.117f-.169f*gauss((f-102)/4.3f)+.354f*ramp(112,134,f);
        sizzle=ramp(100,116,f);
        impulse=gauss((f-17)/1.88f)+gauss((f-40)/2.1f)+.811f*gauss((f-68)/2.75f);
        auto arc=[&](float lo,float hi,V a,V b,float height){
            float u=clamp1((f-lo)/(hi-lo));
            return mix(a,b,u)+V(0,4*height*u*(1-u));
        };
        if(f<17)ball=arc(0,17,{-span-.42f,3.13f},{-span-.27f,1.559f},.43f);
        else if(f<40)ball=arc(17,40,{-span-.27f,1.559f},{-span+.034f,1.409f},1.28f);
        else if(f<64)ball=arc(40,64,{-span+.034f,1.409f},{-.067f,1.895f},1.415f);
        else if(f<73)ball=V(-.067f+.111f*ramp(64,73,f),spring+.222f-.074f*gauss((f-68)/2.65f),0);
        else if(f<100)ball=arc(73,100,{.044f,2.239f},{span,1.111f},1.363f);
        else ball=V(span,pan+.201f,0);
    }
};
struct Prop{
    Stage &s;Beat q;int stage;
    V origin;float tilt=0,bank=0,twist=0;
    V at(V p)const{return origin+rz(rx(ry(p,twist),tilt),bank);}
    void lathe(Profile section,int mat,float oval=1){
        s.patch(104,section.x.size()*5,mat,[&](float u,float v){
            V a=section(v);
            return at(ring(turn*u)*V(a.x,0,a.x*oval)+V(0,a.y));
        });
    }
    void cable(Profile path,float radius,int mat){
        s.patch(16,6*path.x.size(),mat,[&](float u,float v){
            V d=unit(path(v+.0001f)-path(v-.0001f));V a=unit(cross(d,fabsf(d.z)<.87f?V(0,0,1):V(1,0,0))),b=cross(a,d);
            return at(path(v)+radius*(a*cosf(turn*u)+b*sinf(turn*u)));
        });
    }
    void rolled(float rad,float y,float h,int m,float oval=1){
        s.patch(14,128,m,[&](float u,float v){
            return at(V(0,y+h*sinf(turn*u))+ring(turn*v)*V(rad+h*cosf(turn*u),0,oval*(rad+h*cosf(turn*u))));
        });
    }
    void stem(Profile path,int mat,float wide=1){
        s.patch(44,path.x.size()*5,mat,[&](float u,float v){
            V p=path(v);
            return at(V(wide*p.x*cosf(turn*u),p.z+p.x*.66f*sinf(turn*u),p.y));
        });
    }
    void paddle(){
        origin=V(-.015f,q.bat,0);
        tilt=.585f+.125f*sinf(q.f*.069f)+.254f*gauss((q.f-48)/5);
        bank=-.13f-.172f*gauss((q.f-43)/5)+.131f*gauss((q.f-39)/4)+.036f*sinf(.112f*q.f);
        twist=-.303f;
        lathe({{.001f,-.078f},{.712f,-.078f},{.762f,-.064f},{.767f,.047f},{.754f,.062f},{.001f,.062f}},Wood,1.057f);
        lathe({{.001f,.057f},{.744f,.057f},{.765f,.069f},{.762f,.099f},{.742f,.111f},{.001f,.111f}},Red,1.057f);
        rolled(.768f,-.022f,.009f,Black,1.057f);
        stem({{.142f,.632f},{.149f,.738f},{.103f,.931f},{.124f,1.493f},{.141f,1.631f},{.123f,1.668f},{.003f,1.671f}},Handle,1.36f);
        stem({{.154f,.722f},{.146f,.754f},{.132f,.797f}},Gum,1.42f);
        stem({{.142f,1.599f},{.145f,1.638f},{.129f,1.657f}},Strip,1.36f);
        cable({{.001f,.077f,.685f},{0,.089f,.813f},{0,.069f,.965f},{0,.092f,1.613f}},.018f,Strip);
    }
    void spring(){
        origin=V(0,-.073f,0);
        lathe({{.005f,0},{.525f,0},{.553f,.027f},{.555f,.117f},{.536f,.151f},{.366f,.169f},{.303f,.224f},{.001f,.229f}},Dark);
        rolled(.554f,.089f,.016f,Steel);
        float height=q.spring-1.061f;
        s.patch(22,260,Coil,[&](float u,float v){
            float a=turn*(4.03f*v+.022f);
            float y=.149f+(height-.147f)*v;
            return V(0,y+.026f*sinf(turn*u))+ring(a)*(.239f+.027f*cosf(turn*u));
        });
        // Glove locked to the last coil. Its soft crown shortens under load.
        origin=V(0,height,0);twist=-.34f+.159f*sinf(q.f*.063f);
        bank=-.068f-.154f*gauss((q.f-76)/3.76f)+.042f*sinf(q.f*.115f);tilt=.065f;
        lathe({{.001f,-.047f},{.37f,-.047f},{.411f,-.017f},{.405f,.308f},{.361f,.386f},{.004f,.388f}},Azure,.884f);
        rolled(.404f,.025f,.015f,White,.884f);rolled(.403f,.279f,.021f,White,.884f);
        for(int j=0;j<3;j++){
            float y=.071f+j*.073f;
            for(float side:{-1.f,1.f}){
                s.ball(at({side*.105f,y,.35f}),.032f,Dark,22,12);
                if(j<2)cable({{side*.106f,y,.354f},{0,y+.035f,.388f},{-side*.106f,y+.073f,.354f}},.013f,Laces);
            }
        }
        float punch=gauss((q.f-67)/3.83f);
        lathe({{.002f,.269f},{.354f,.282f},{.441f,.344f},{.461f,.441f},{.499f,.591f},
             {.531f,.716f},{.493f,.866f},{.362f,.988f},{.166f,1.061f-.032f*punch},{.001f,1.076f-.034f*punch}},Hide,.878f);
        lathe({{.002f,.314f},{.381f,.314f},{.431f,.327f},{.435f,.357f},{.427f,.364f}},Stitch,.872f);
        V hand=at({.326f,.57f,.264f});
        s.patch(36,32,Hide,[&](float u,float v){
            float phi=(v-.5f)*(pi-.001f);
            V p=V(.198f,.276f,.167f)*(ring(turn*u)*cosf(phi)+V(0,sinf(phi),0));
            return hand+rz(ry(rz(p,-.48f),twist),bank);
        });
        cable({{-.462f,.771f,.026f},{-.296f,.729f,.382f},{.018f,.692f,.465f},{.232f,.635f,.403f}},.014f,Stitch);
    }
    void breakfast(){
        origin=V(0,q.pan,0);
        twist=.436f;
        tilt=.465f+.055f*sinf(q.f*.065f)+.676f*ramp(100,133,q.f);
        bank=.085f*sinf(q.f*.069f)+.049f*gauss((q.f-106)/5);
        lathe({{.001f,-.116f},{.697f,-.116f},{.828f,-.05f},{.918f,.158f},{.904f,.193f},{.868f,.176f},{.796f,.044f},{.691f,.008f},{.002f,.014f}},Black);
        rolled(.907f,.184f,.021f,Steel);
        stem({{.147f,.805f,.094f},{.136f,.958f,.128f},{.122f,1.182f,.201f},{.152f,1.532f,.251f},{.14f,1.677f,.26f},{.005f,1.688f,.26f}},Handle,1.17f);
        stem({{.143f,.852f,.101f},{.142f,.984f,.137f},{.132f,1.059f,.162f}},Steel,1.183f);
        stem({{.144f,1.613f,.254f},{.145f,1.627f,.256f},{.144f,1.643f,.258f}},Steel,1.182f);
        for(float side:{-1.f,1.f})s.ball(at({side*.075f,.16f,.836f}),.042f,Steel,20,14);
        if(q.f>=100){
            float k=q.sizzle;
            float r=.156f+k*.529f+.036f*gauss((q.f-114)/4);
            s.patch(156,48,Fry,[&](float u,float v){
                float a=u*turn,d=v*r*(1+.087f*sinf(4*a)+.04f*cosf(5*a)+.021f*sinf(9*a+.081f*q.f));
                return at(ring(a)*d+V(0,.043f+.021f*(1-v)+.024f*gauss((v-.936f)/.062f)));
            });
            float s0=.247f+.045f*gauss((q.f-104)/2.88f);
            float y0=.181f-.103f*ramp(100,106,q.f);
            s.patch(92,34,Yolk,[&](float u,float v){
                float a=(v-.5f)*(pi-.001f);
                return at(ring(turn*u)*(s0*cosf(a))+V(0,y0+.181f*sinf(a)));
            });
            for(int i=0;i<11;i++){
                float a=turn*(i*.618f-.002f);
                float b=.014f+.007f*sinf(6.1f*i);
                if(k>.69f)s.ball(at(ring(a)*(.484f+.112f*sinf(3.17f*i))+V(0,.054f)),b*ramp(.69f,.97f,k),Fry,16,10);
            }
        }
    }
    void build(){
        if(stage==0)paddle();if(stage==1)spring();if(stage==2)breakfast();
        if(q.f<100){
            V c=q.ball-V((stage-1)*span,0,0);
            s.ball(c,V(.244f+.034f*q.impulse,.244f-.059f*q.impulse,.244f),Yellow,72,38);
        }
    }
};

void reel(int w,int h,float t){
    Beat q(t);
    vector<V> out(w*h);
    for(int j=0;j<3;++j){
        Stage s(w,h*3,Camera({0,3.35f,28},{0,1.65f,0},span));
        Prop prop{s,q,j};
        prop.build();
        const V bgTint[3]={{.36f,.88f,.826f},{1.035f,.554f,.503f},{.73f,.641f,.956f}};
        V bg=bgTint[j],c=q.ball-V((j-1)*span,0,0);
        auto back=[&](V eye,V ray){
            V p=eye+ray*(-eye.z/ray.z);
            float wide=j==1?.617f:.85f;
            float shadow=gauss(p.x/wide)*gauss((p.y+.108f)/(j==1?.071f:.093f));
            if(j==1)shadow*=1.22f;
            return bg*(.943f+.039f*(p.y-1.35f)-.031f*p.x-.248f*shadow)
                            +V(.029f*gauss((p.y-2.232f)/1.285f));
        };
        auto shade=[&](int m,V p,V n,V e){
            V key=unit({-.61f,1,.81f});
            float k=clamp1(dot(n,key)),l=clamp1(dot(n,unit({.72f,.57f,-1.2f})));
            float f=fres(clamp1(dot(n,e)));
            V r=n*(2*dot(n,e))-e;
            V a=V(.964f,.989f,.998f);
            float gloss=.16f,exp=38;
            switch(m){
                case Yellow:a={1.2f,.786f,.014f};gloss=.23f;exp=11;break;
                case Yolk:a={1.24f,.734f,.018f};gloss=1.12f;exp=104;break;
                case Red:{
                    V u=ry(rx(rz(p-prop.origin,-prop.bank),-prop.tilt),-prop.twist);
                    float grain=.021f*cosf(u.x*173)*sinf(u.z*164);
                    a=V(.933f,.104f,.133f)*(1+grain+.043f*u.z);gloss=.101f;exp=9;break;
                }
                case Handle:a={.051f,.091f,.157f};gloss=.231f;exp=18;break;
                case Gum:case Wood:a={1.018f,.771f,.476f};break;
                case Black:a={.094f,.129f,.207f};gloss=.184f;exp=6;break;
                case Azure:a={.055f,.224f,.718f};gloss=.18f;break;
                case Dark:a={.057f,.098f,.251f};break;
                case Hide:a={.034f,.314f,.997f};gloss=.399f;exp=27;break;
                case Stitch:a={.125f,.437f,1.183f};gloss=.143f;break;
                case Fry:{
                    V u=ry(rx(rz(p-prop.origin,-prop.bank),-prop.tilt),-prop.twist);
                    float brown=(.285f+.091f*cosf(64*u.x)*sinf(34*u.z))*ramp(.055f,.043f,u.y)*ramp(.401f,.627f,len(u));
                    a=mix(V(1.019f,.969f,.893f),V(.958f,.682f,.419f),brown);
                    gloss=.124f;break;
                }
                case Steel:case Coil:{
                    V c=V(.16f)+(.13f+.07f*r.y)*bg+V(.208f*l+.43f*gauss((r.y-.66f)/.18f)
                                     +.69f*gauss((r.x+.59f)/.197f)+.78f*gauss((r.y+.373f)/.176f)+.71f*f);
                    return c;
                }
            }
            float highlight=powf(clamp1(dot(r,key)),exp);
            float rim=powf(clamp1(dot(r,unit({.992f,.408f,-.671f}))),18);
            V color=a*(.759f+.258f*k+.102f*n.y+.189f*l)+bg*(.049f*(1-k)+.34f*f)
                   +V(.024f+.056f*k+highlight+.55f*rim)*gloss;
            if(m==Black||m==Fry||m==Red||m==Hide){
                V d=c-p;
                if(m==Fry)d=prop.at(V(0,.154f))-p;
                float shadow=gauss((d.x+.048f)/.295f)*gauss((d.z-.123f)/.253f)*gauss((d.y-.183f)/.59f);
                if(m==Fry){
                    shadow=.49f*gauss(len(d)/.311f);
                    color+=V(.115f,.054f,.003f)*shadow;
                }
                if(m==Hide){
                    shadow=1.41f*gauss(len(d)/.401f);
                    V thumb=prop.at({.326f,.57f,.264f});
                    shadow+=.64f*ramp(.198f,.271f,len(p-thumb))*gauss(len(p-thumb)/.341f);
                }
                color=color*(1-.35f*shadow);
            }
            return color;
        };
        for(int y=0;y<h*3;++y)for(int x=0;x<w;++x){
            int gx=j*w+x;
            V a=s.sample(x,y,shade,back);
            if(abs(gx-w)<4||abs(gx-2*w)<4)a=V(1,.955f,.833f);
            out[(y/3)*w+gx/3]+=a;
        }
    }
    vector<unsigned char> rgb(w*h*3);
    auto write=[](float a){return (unsigned char)(.5f+255*clamp1(a/9));};
    for(int i=0;i<w*h;i++){
        V a=out[i];rgb[3*i]=write(a.x);rgb[3*i+1]=write(a.y);rgb[3*i+2]=write(a.z);
    }
    fwrite(rgb.data(),1,rgb.size(),stdout);
}
int main(int argc,char**argv){
    if(argc!=6)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),start=atoi(argv[4]),count=atoi(argv[5]);
    for(int i=0;i<count;i++)reel(w,h,start+i);
}
