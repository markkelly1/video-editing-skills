#pragma once
#include "loom.hpp"
namespace quilt {
constexpr V cream=rgb(0xffefcc),red=rgb(0xd91b27),rose=rgb(0xf33c36),black=rgb(0x241721),nose=rgb(0x251722),
    ginger=rgb(0xbc5b2a),brown=rgb(0x602726),wall=rgb(0x265057),wood=rgb(0x994125),green=rgb(0x608c55);
constexpr float edge=2.447f,spacing=.101f;
struct Pattern{
    static constexpr int N=1201;
    static constexpr float unit=2*edge/(N-1);
    vector<float> field;
    // Fold to half an umbrella. Cut the scallops, spire and paired leaves through
    // all sixteen layers. A small hole opens inside each canopy.
    static bool cut(float x,float z){
        float rim=max(abs(x),abs(z));
        x=abs(x);z=abs(z);
        if(x>z)std::swap(x,z);
        if(x>.41421356f*z){float dz=(x+z)*.70710678f;x=(z-x)*.70710678f;z=dz;}
        float r=rad(x,z),a=atan2f(x,z);
        if(rim>edge-.083f)return true;
        if(r<.396f+.133f*cs(8*a))return r>.157f;
        
        float tip=1.952f;
        if(x<.058f&&z<tip+.109f)return true;
        if(sq((x-.148f+.571f*(z-.883f))/.112f)+sq((z-.883f)/.294f)<1&&z>.638f)return true;
        float low=1.362f+.107f*sqrt(pos(1-sq(2*saw(x/.338f+.5f))));
        if(z<low||x>.513f)return false;
        float high=1.366f+.608f*sqrt(pos(1-sq(x/.517f)));
        if(z>high)return false;
        float q=x-.173f+.066f*sq((z-1.531f)/.358f);
        if(sq(q/.037f)+sq((z-1.658f)/.161f)<1)return false;
        return true;
    }
    // Lower envelope of squared distance parabolas. Echoes have constant spacing
    // in the unstrained cotton even in the narrow gaps between adjacent handles.
    static void edt(float* f,int stride){
        int roots[N],k=0;float knots[N+1],q[N];roots[0]=0;
        knots[0]=-1e15f;knots[1]=1e15f;
        for(int i=0;i<N;i++)q[i]=f[stride*i];
        for(int i=1;i<N;i++){
            float h;
            for(;;){
                int j=roots[k];h=.5f*((q[i]-q[j])/(i-j)+i+j);
                if(k==0||h>knots[k])break;
                k--;
            }
            roots[++k]=i;knots[k]=h;knots[k+1]=1e15f;
        }
        k=0;for(int i=0;i<N;i++){
            while(knots[k+1]<i)k++;
            f[stride*i]=sq(float(i-roots[k]))+q[roots[k]];
        }
    }
    Pattern():field(N*N){
        vector<unsigned char>b(N*N);
        for(int j=0;j<N;j++)for(int i=0;i<N;i++)b[j*N+i]=cut(i*unit-edge,j*unit-edge);
        for(int j=0;j<N;j++)for(int i=0;i<N;i++){
            int k=j*N+i;
            bool seam=(i&&b[k]!=b[k-1])||(j&&b[k]!=b[k-N])||(i+1<N&&b[k]!=b[k+1])||(j+1<N&&b[k]!=b[k+N]);
            field[k]=seam?0:1e8f;
        }
        for(int i=0;i<N;i++)edt(field.data()+i*N,1);
        for(int i=0;i<N;i++)edt(field.data()+i,N);
        for(int k=0;k<N*N;k++)field[k]=(b[k]?-unit:unit)*(sqrt(field[k])+.36f);
    }
    float distance(float x,float z)const{
        float u=clamp((x+edge)/unit,0.f,N-1.001f),v=clamp((z+edge)/unit,0.f,N-1.001f);
        int i=int(u),j=int(v),k=i+j*N;u-=i;v-=j;
        return mix(mix(field[k],field[k+1],u),mix(field[k+N],field[k+N+1],u),v);
    }
};
const Pattern& pattern(){static const Pattern p;return p;}
struct Dream {
    Stage&s;float t,in,out,cover,shake,jump,breathe,lift; V centre,snout; Frame head;
    Dream(Stage&s):s(s),t(s.t){
        in=S(7,38,t);out=S(96,125,t);cover=in*(1-out);
        shake=window(57,69,93,107,t);
        jump=g(t,48,8)+.69f*g(t,72,5)+.59f*g(t,92,4);
        breathe=sn(.223f*t);
        lift=.111f*(1-cover)+.066f*breathe+.314f*jump+.128f*shake*sn(.61f*t);
        centre={-.104f+.223f*shake*sn(.488f*t)+.214f*out,.822f+lift+.274f*out,1.214f-.957f*cover};
        head=pose(centre,-.29f+.264f*in+.281f*shake*sn(t*.472f)+.298f*out,-1.262f*cover-.054f*out-.024f*breathe,.121f*sn(t*.128f)-.319f*out);
        snout=head(0,-.042f,.593f);
    }
    float offset()const{return -1.779f+2.089f*cover;}
    // Build a support envelope from every part of the actual puppy, including the
    // flapping ears. Expand by the batting thickness and limit the free slope.
    static constexpr int N=284;
    vector<float> support;
    void fit(int first){
        support.assign(N*N,.436f);
        for(int i=first;i<int(s.verts.size());i++){
            V p=s.verts[i].p;
            int a=int((p.x+3)*47+.5f),b=int((p.z+3)*47+.5f);
            if(a<2||b<2||a>=N-2||b>=N-2)continue;
            for(int j=-1;j<=1;j++)for(int k=-1;k<=1;k++){
                float &d=support[(b+j)*N+a+k];
                d=max(d,p.y+.146f);
            }
        }
        constexpr float angle=.0317f,diag=.0448f;
        for(int z=1;z<N-1;z++)for(int x=1;x<N-1;x++){
            float* p=&support[z*N+x];
            *p=max(*p,max(max(p[-1],p[-N])-angle,max(p[-N-1],p[-N+1])-diag));
        }
        for(int z=N-2;z>0;z--)for(int x=N-2;x>0;x--){
            float* p=&support[z*N+x];
            *p=max(*p,max(max(p[1],p[N])-angle,max(p[N+1],p[N-1])-diag));
        }
        vector<float>temp(support);
        for(int pass=0;pass<3;pass++){
            for(int y=4;y<N-4;y++)for(int x=4;x<N-4;x++){
                int i=y*N+x;float h=0;for(int k=-4;k<=4;k++)h+=support[i+k];
                temp[i]=h/9;
            }
            for(int y=4;y<N-4;y++)for(int x=4;x<N-4;x++){
                int i=y*N+x;float h=0;for(int k=-4;k<=4;k++)h+=temp[i+N*k];
                support[i]=h/9;
            }
        }
    }
    float touch(float x,float z)const{
        float u=clamp((x+3)*47,1.f,N-2.f),v=clamp((z+3)*47,1.f,N-2.f);
        int i=int(u),j=int(v),k=i+N*j;u-=i;v-=j;
        return mix(mix(support[k],support[k+1],u),mix(support[k+N],support[k+N+1],u),v);
    }
    float height(float x,float z,float q,float w)const{
        // Carry a rolling disturbance over the shoulders and the muzzle. The
        // front hem climbs up and over the brow before falling down the back.
        float r=rad(x-centre.x,z-centre.z);
        float radius=rad(q,w),a=atan2f(w,q);
        float stagger=.46f*sn(5*a+radius*1.87f);
        float clock=t-radius*9.21f+stagger;
        float crest=window(56,66,88,107,clock);
        float ripple=sn(clock*.48f)*(.216f+.072f*sn(a*3))*crest+.295f*g(clock,79,3.8f);
        float y=.573f+.038f*sn(q*5+w*3)+.032f*sn(q*2-w*4)+.169f*bell((z+.721f)/.81f)*bell((x+.16f)/.81f);
        y+=ripple+.127f*g(clock,51,6)*sn(5.53f*radius);
        float wave=g(w,edge,.349f)*g(t,24,7.3f)*(.47f+.24f*cs(2.51f*x));
        y+=wave;
        y+=.189f*g(t,108,8)*g(w,edge,.446f)*(1+.79f*sn(4*x));
        float envelope=.57f+(centre.y+.589f-.57f)*bell(r/.84f);
        float muzzle=.57f+(snout.y+.284f-.57f)*bell(rad(x-snout.x,z-snout.z)/.461f);
        float dome=max(max(envelope,muzzle),touch(x,z));
        float softness=.192f,rel=pos(softness-abs(y-dome));
        y=max(y,dome)+sq(rel)/(.768f);
        float fall=max({abs(x)-2.254f,-z-2.355f,z-2.353f,0.f});
        return y-1.28f*fall;
    }
    V cloth(float q,float w,float d)const{
        float x=q+.131f*shake*sn(t*.464f-rad(q,w)*2.114f)*bell(q/1.97f);
        float z=w+offset()+.121f*sn(2.71f*q+.267f*t)*g(w,edge,.277f)*(.37f+.71f*cover);
        z+=.102f*shake*sn(.492f*t-1.927f*rad(q,w));
        float y=height(x,z,q,w);
        if(!s.control){
            float arg=d/spacing+.021f*sn(43*q+27*w);
            float trench=abs(sn(pi*arg));
            y+=.032f*sqrt(trench)-.016f;
            y+=.014f*S(.007f,-.012f,d);
        }
        if(z<-2.383f)z=-2.383f-.18f*pos(-z-2.383f);
        return {x,y,z};
    }
    void cotton(){
        auto&map=pattern();
        s.grid(326,326,CLOTH,[&](float u,float v){
            float q=(u*2-1)*edge,w=(v*2-1)*edge;
            float d=map.distance(q,w);
            return Point(cloth(q,w,d),cream,q,w);
        });
        for(int i=0;i<4;i++){
            auto seam=[&](float t){
                float a=(2*t-1)*edge,b=(i&1)?-edge:edge;
                float x=i<2?a:b,z=i<2?b:a;
                return cloth(x,z,map.distance(x,z));
            };
            s.tube(246,8,SEAM,red,seam,.026f);
            s.tube(241,6,SEAM,rose,[&](float u){return seam(u)+Y*.019f;},.009f);
        }
    }
    void paw(V p){
        Local q(s,pose(p,0,-.017f));
        s.egg({0,.025f,-.119f},{.209f,.181f,.324f},ginger,HAIR,25,17);
        for(int j=-1;j<=1;j++){
            V v{.127f*j,.003f,.142f-.033f*j*j};
            s.egg(v,{.11f,.149f,.181f},cream,HAIR,15,9,pose({},.152f*j));

        }
    }
    void puppy(){
        float open=S(100,119,t)*(1-.976f*g(t,134,1.67f));
        for(float e:{-1.f,1.f}){
            V p{.353f*e,.504f,1.394f-.594f*cover+.124f*out*e};
            paw(p);
            V shoulder=V(centre.x+.224f*e,.675f,centre.z-.248f);
            s.tube(28,18,HAIR,ginger,[&](float u){return quadbez(p-Z*.069f,V(p.x,.594f,shoulder.z),shoulder,u);},
             [&](float u){return .173f+.056f*u+.046f*sn(pi*u);});
            s.egg(shoulder,{.244f,.281f,.338f},ginger,HAIR,24,16);
        }
        s.tube(29,27,HAIR,ginger,[&](float t){return mix(centre,V(0,.509f,centre.z-.499f),t);},[&](float u){return .354f+.085f*sn(pi*u);});
        s.egg(centre+V(-.011f,-.18f,-.312f),{.474f,.399f,.601f},ginger,HAIR,32,21);
        s.egg({centre.x,.688f,centre.z-.114f},{.279f,.297f,.301f},cream,HAIR,24,16);
        Local p(s,head);
        s.grid(56,35,FACE,[&](float u,float v){
            float a=tau*u,b=(v-.5f)*pi;
            float w=.578f*cs(b)*(1-.167f*sn(b));
            V q{sn(a)*w,.493f*sn(b),cs(a)*w*.84f};
            return Point(q,ginger,q.x,q.y);
        },true);
        for(float e:{-1.f,1.f}){
            V root{e*.391f,.213f,-.073f};
            float twitch=.113f*sn(t*.37f+e)+.222f*shake*sn(t*.515f)+.292f*g(t,128+4*e,4)-.529f*cover;
            {Local ear(s,pose(root,.341f*e,.122f,e*(.224f+twitch)));
                s.grid(27,32,HAIR,[&](float u,float v){
                    float a=tau*u,width=.242f*powf(pos(sn(v*pi)),.557f);
                    return Point({e*(.277f*sn(2.467f*v)+width*sn(a)),-.487f*v+.167f*sn(pi*v),.291f*v+.119f*sn(pi*v)*cs(a)},brown,u,v);
                },true);
            }
            V socket{.219f*e,.031f,.423f};
            {Local optic(s,pose(socket,.301f*e));
                float b=.006f+.117f*open;
                if(open>.01f)s.egg({},{.096f,b,.059f},nose,EYE,25,15);
                if(open>.14f){
                    s.egg({-.024f*e,.039f*open,.053f},{.019f,.021f*open,.009f},cream,GLINT,11,8);
                    s.egg({.019f,-.012f*open,.059f},{.009f,.009f*open,.005f},cream,GLINT,9,6);
                }
                s.tube(18,6,HAIR,brown,[&](float u){
                    return V((u-.5f)*.238f,.011f-.032f*sn(pi*u)+open*.17f,.033f+.018f*sn(pi*u));
                },[&](float u){return (.023f-.009f*open)*sn(pi*u);});
                s.egg({0,.169f+.052f*open,-.023f},{.103f,.035f,.039f},cream,HAIR,15,10,pose({},0,0,-.195f*e));
            }
        }
        s.egg({0,-.206f,.389f},{.276f,.151f,.256f},brown,HAIR,22,13);
        for(float e:{-1.f,1.f}){
            V c{.109f*e,-.134f,.462f};
            s.egg(c,{.184f,.159f,.191f},cream,HAIR,24,15);
            for(int i=0;i<4;i++)s.egg(c+V(.078f*e+.039f*sn(i*2.094f),.036f*cs(i*2.094f)-.021f,.153f),{.011f,.011f,.012f},brown,HAIR,7,5);
        }
        s.egg({0,-.046f,.616f},{.141f,.103f,.104f},nose,EYE,26,16);
        for(float e:{-1.f,1.f})s.egg({.071f*e,-.059f,.699f},{.032f,.034f,.017f},rgb(0x100c16),MATTE,13,8);
        float pant=.028f*sn(t*.617f);
        s.egg({0,-.263f-.022f*out,.581f},{.113f,.054f+(.114f+pant)*out,.064f},rgb(0xf2776a),HAIR,23,16);
        s.tube(8,5,HAIR,rgb(0x9e3b3d),[&](float u){return V(0,-.246f-(.045f+.068f*out)*u,.646f-.005f*u);},.005f);
        for(int i=0;i<5;i++){
            float k=i-2.f;
            s.tube(15,7,HAIR,i==3?cream:ginger,[&](float u){
                return V(.073f*k+.109f*u,.423f+.132f*sn(2.18f*u)-.039f*abs(k),.144f-.162f*u);
            },[&](float u){return .068f*(1-u);});
        }
    }
    void room(){
        s.box({0,-.379f,0},{2.501f,.336f,2.582f},wood,WOOD);
        s.box({0,.161f,0},{2.371f,.215f,2.473f},cream,LINEN);
        for(float e:{-1.f,1.f}){
            s.tube(53,8,SEAM,red,[&](float u){return V(e*2.372f,.303f,4.914f*(u-.5f));},.014f);
            for(float z:{-2.492f,2.492f}){
                V p{2.467f*e,-.844f,z};
                s.tube(31,14,WOOD,wood,[&](float u){return p+Y*(u*(z<0?2.246f:1.412f));},
                    [&](float u){return .092f+.028f*sn(19*u)+.047f*power8(pos(sn(23*u)));});
                s.egg(p+Y*(z<0?2.281f:1.453f),{.146f,.156f,.146f},wood,WOOD,16,12);
            }
        }
        for(int i=-6;i<=6;i++)s.stick({.357f*i,-.532f,-2.551f},{.357f*i,1.281f,-2.551f},.052f,wood,WOOD);
        s.stick({-2.497f,1.282f,-2.551f},{2.497f,1.282f,-2.551f},.084f,wood,WOOD);
        for(int k=-13;k<=13;k++)s.box({k*.671f,-.902f,0},{.332f,.055f,9},mix(wood,brown,noise(k,42)*.391f),WOOD);
        s.box({0,2,-5.14f},{11,4,.1f},wall,WALL);
        s.box({-5.061f,2,0},{.068f,4,7},wall,WALL);
        for(int k=-2;k<=2;k++){
            V q{k*1.077f,2.376f,-5.011f};
            s.box(q,{.492f,1.72f,.036f},cream,LAMP);
            s.box(q+Z*.041f,{.541f,.048f,.052f},wood,WOOD);
        }
        for(int j=0;j<12;j++){
            float a=2.4f*j;
            V center{3.763f+.512f*sn(a),1.628f+.377f*sn(a*3),-2.083f+.533f*cs(a)};
            s.stick({3.274f,-.747f,-2.182f},center,.027f,green,ARCH,7);
            s.grid(24,13,ARCH,[&](float u,float v){
                float x=.914f*u,y=.37f*sn(pi*u)*(2*v-1);
                return Point(center+yaw({x,.23f*sn(3.413f*u)-.061f*sq(v*2-1),y},a),green,u,v);
            });
        }
    }
};
void run(Stage&s){
    Dream k(s);float t=s.t;
    float drift=S(-12,44,t),up=S(31,67,t),down=S(73,107,t),finish=S(97,141,t);
    V focus={-.237f+.792f*drift-.554f*up-.138f*down+.109f*finish,.831f+.137f*drift-.154f*up+.183f*down+.091f*finish,1.437f-.722f*drift-.412f*up+.24f*down+.84f*finish};
    V eye=focus+V(-1.02f+3.01f*drift-1.944f*up-1.56f*down+2.441f*finish,1.697f-.363f*drift+8.211f*up-8.391f*down+.376f*finish,3.078f+.533f*drift-3.237f*up+2.846f*down+.182f*finish);
    s.cam=View(s.W,s.H,eye,focus,.986f-.144f*drift+.132f*up-.133f*down+.142f*finish,roll(unit(mix(Y,-Z,.929f*up*(1-down))),-.119f+.196f*up-.117f*finish));
    s.shadows(1380,{-4.311f,3.392f,-1.842f},V(0,.792f,.33f),.733f);
    k.room();int first=s.verts.size();k.puppy();k.fit(first);k.cotton();
    auto& map=pattern();
    s.develop([&](Surface p,int x,int y){
        auto [pt,n,c,v,u,w,m]=p;
        if(m==DUST||m==LAMP)return V(334,277,194);
        if(m==GLINT)return V(376,297,213);
        V l=unit(s.light.f.p-pt),h=unit(v+l);
        float shade=s.visibility(pt,.014f),a=pos(dot(l,n)),fibres=tex(u*173,w*181,6);
        float rim=power4(1-pos(dot(v,n)));
        if(m==CLOTH){
            float d=map.distance(u,w);
            c=mix(cream,red,S(.0019f,-.0019f,d));
            float rumple=tex(u*46,w*38);
            c*=1+.059f*fibres+.044f*rumple+.013f*sn(683*u+731*w);
            if(!s.control){
                float phase=saw(d/spacing+.021f*sn(43*u+27*w));
                float hole=band(phase,0,.176f);
                c*=1-.196f*hole;
                if(hole>.39f){
                    float x=map.distance(u+.003f,w)-d,z=map.distance(u,w+.003f)-d;
                    float t=abs(x)<abs(z)?u:w;
                    float thread=band(saw(t*27+.081f*rumple),.201f,.291f);
                    c=mix(c,d>0?rgb(0xb17651):rgb(0xffc898),thread*band(phase,.026f,.061f));
                }
            }
        }
        if(m==FACE){
            c=abs(u+.016f*sn(w*16))<.063f+.052f*pos(w-.214f)?cream:ginger;
            if(sq((u-.214f)/.216f)+sq((w-.091f)/.269f)<1)c=brown;
        }
        if(m==FACE||m==HAIR)c*=1+.066f*fibres+.037f*tex(u*74,w*61);
        if(m==WOOD)c*=.947f+.139f*tex(pt.x*24+pt.z*4,pt.y*53+pt.z*19);
        V out=c*(V(.559f,.529f,.541f)+V(.684f,.603f,.459f)*shade*a+V(.131f,.134f,.164f)*n.y);
        if(m==LINEN){
            for(float e:{-1.f,1.f}){
                float u=pt.x-.353f*e,w=pt.z-1.422f+.594f*k.cover-.124f*k.out*e;
                out*=1-.32f*bell(u/.283f)*bell(w/.319f);
            }
        }
        if(m==EYE)out+=V(169,161,143)*power16(power4(pos(dot(h,n))))+.152f*rim*cream;
        if(m==CLOTH||m==HAIR||m==FACE)out+=V(58,39,21)*rim*(.7f+.311f*fibres);
        if(m==ARCH)out+=V(31,27,9)*a;
        return out;
    });
    s.finish(len(eye-focus)-.213f*finish,8.611f,.061f,.141f,2.144f,.177f);
}
}
