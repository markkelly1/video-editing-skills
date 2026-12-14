#include "nib.hpp"
using Mark=Engraving::Mark;

struct Plate{
    Film& f; Engraving& g; float t;
    V L=norm({-.47f,.83f,-.32f});
    float reach=s(.12f,1.71f,t)-.73f*s(4.042f,4.36f,t)+.45f*s(4.58f,5.77f,t);
    float push=s(2.56f,3.19f,t)-s(3.44f,4.09f,t);
    float startle=bell((t-4.29f)*6.f);
    float breath=.5f+.5f*sinf(5.3f*t);
    float fruitAngle=-.265f*push+.095f*bell((t-4.16f)*7.f)-.037f*bell((t-4.54f)*7.f)+.012f*bell((t-4.93f)*8.f);
    V pearPivot{1.61f,.27f,.045f};
    V body{-1.38f+.19f*reach+.24f*push-.068f*startle,1.11f-.08f*reach+.032f*breath,0};
    float longAxis=.974f+.255f*reach+.046f*push;
    float height=.965f-.082f*reach+.023f*breath;
    float wake=s(.18f,1.73f,t);
    float sniff=.088f*wave(15.4f*t)*s(.92f,1.59f,t)*s(2.76f,2.47f,t)+.05f*wave(14.7f*t)*s(4.81f,5.39f,t);
    float tilt=-.665f+.665f*wake-.10f*s(2.19f,2.97f,t)+.21f*startle+sniff+.036f*sin(t*4.21f);
    V faceOrigin=body+V{.664f+.26f*reach,.028f+.17f*reach+.048f*push-.10f*(1-wake),-.074f};
    V FX=norm(V{cosf(tilt),sinf(tilt),-.098f-.127f*startle});
    V FZ=norm(cross(FX,Y)),FY=cross(FZ,FX);
    V head(float x,float y,float z)const{return faceOrigin+FX*x+FY*y+FZ*z;}
    float tone(V N,float low,float high)const{
        float light=s(-.46f,.87f,dot(N,L));
        return mix(high,low,light);
    }
    void pear(){
        float lift=0;
        auto point=[&](V p){return pearPivot+rot(p-pearPivot,Z,fruitAngle)+Y*lift;};
        auto outline=[](float u){
            float a=sin(pi*u);
            return .862f*sqrtf(max(0.f,a))*(1.34f-.841f*s(.23f,.855f,u))*(1-.115f*bell((u-.28f)*6)+.129f*bell((u-.88f)*11));
        };
        auto skin=[&](float u,float v){
            float r=outline(u)*(1+.016f*cosf(5*v+1.1f*u));
            float y=2.548f*u+.142f*bell(u*24)-.119f*bell((u-1)*30);
            return point({1.76f+.223f*u*u+.046f*sinf(tau*u)+r*cosf(v),y,.046f+r*.91f*sinf(v)});
        };
        // Solve support on the rocking heel, then advance the snout to the near side.
        for(int k=0;k<80;k++)for(int j=0;j<42;j++){
            float h=skin(.001f*k,tau*j/42.f).y-lift;
            if(!k&&!j) lift=-h;else lift=max(lift,-h);
        }
        float contact=s(2.18f,2.565f,t)*s(4.196f,4.036f,t);
        if(contact>0){
            V nose=head(1.003f,-.166f+.249f*sniff,0);
            float best=100.f,adjust=0.f;
            for(int i=0;i<=310;i++){
                float u=.22f+.001f*i;
                float angle=pi+asinf(clamp((.046f-nose.z)/(.91f*outline(u)),0.f,.97f));
                V d=skin(u,angle)-nose;
                float delta=sq(d.y)+sq(d.z);
                if(delta<best){best=delta;adjust=d.x-.121f;}
            }
            faceOrigin.x+=contact*clamp(adjust,-.08f,.12f);
        }
        g.patch(110,139,[&](float u,float v){
            float a=tau*v;
            V p=skin(u,a),U=skin(min(1.f,u+.0009f),a)-skin(max(0.f,u-.0009f),a);
            V N=norm(cross(U,skin(u,a+.003f)-skin(u,a-.003f)));
            float val=tone(N,.021f,.52f);
            val+=.04f*n2(p.x*21,p.y*23)+.12f*bell((u-.96f)*19)+.34f*s(.19f,0.f,u);
            val+=.19f*bell((u-.36f)*4.6f)*bell((a-3.49f)*3.f)*reach;
            val-=.103f*bell((u-.62f)*13)*bell((a-4.23f)*4.1f);
            return Mark{p,sat(val)};
        });
        auto stem=[&](float u){return point(cubic({1.962f,2.321f,.046f},{2.014f,2.58f,.088f},{2.22f,2.642f,.01f},{2.097f,2.933f,.004f},u));};
        g.branch(26,12,[&](float u){return std::pair{stem(u),.061f-.026f*u+.021f*bell((u-1)*28)};},
            [&](V,V N,float u,float){return tone(N,.26f,.93f)+.05f*cosf(u*34);});
        for(int sign:{-1,1}){
            auto blade=[&](float u,float v){
                float shake=.15f*push+.196f*startle*sinf(21*t);
                V local={-1.3f*u,.199f*sinf(u*pi)-.02f*u+shake*u*u,-.13f*u};
                float width=.403f*powf(max(0.f,sinf(pi*powf(u,.88f))),.81f);
                return stem(.67f)+rot(local+V{-.045f*v,.63f*sign*v*width-.12f*v*v*width,sign*.89f*v*width},Z,fruitAngle);
            };
            g.patch(91,20,[&](float u,float v){
                V p=blade(u,v);
                float veins=bell((fract(u*6.7f-v*.58f)-.5f)*8.f);
                float d=(sign==1?.285f:.43f)+.136f*v-.37f*veins-.49f*bell(v*18);
                return Mark{p,sat(d)};
            });
        }
    }
    void coat(){
        V A=X*longAxis,B=Y*height,C=Z*.91f;
        g.orb(body,A,B,C,45,[&](V p,V N,float x,float y,float z){
            float cap=s(-.25f,.1f,y-.19f*x);
            return tone(N,.053f,.298f)+cap*.205f+.082f*bell((x-.8f)*6);
        });
        // Each quill grows from its own patch. The pale interval near the tip
        // separates overlapping rows in silhouette and during the flinch.
        for(int i=0;i<2720;i++){
            unsigned h=12347u*i+895821u;
            float a=i*2.39996323f+.047f*rnd(h+4);
            float y=1.f-(i+.5f)*2.f/2720,rr=sqrtf(max(0.f,1-y*y));
            float x=rr*cosf(a),z=rr*sinf(a);
            if(y<-.35f+.32f*x+.06f*(rnd(h+6)-.5f))continue;
            if(x>.64f-.24f*z*z+.12f*y+.034f*rnd(h+7))continue;
            V N=norm(X*(x/longAxis)+Y*(y/height)+Z*(z/.91f));
            V root=body+A*x+B*y+C*z-N*.033f;
            float stand=bell((t-4.26f+.169f*x)*8.4f)+.63f*bell((t-.77f+.15f*x)*4);
            V direction=norm(N+V{-.82f+.12f*(rnd(h+8)-.5f)+.61f*stand,.11f+.19f*stand,.12f*(rnd(h+9)-.5f)});
            float length=(.225f+.255f*rnd(h+10))*(.86f+.19f*stand);
            float radius=.027f+.023f*rnd(h+11);
            V across=norm(cross(direction,Y)),across2=cross(across,direction);
            g.patch(8,5,[&](float u,float v){
                V O=across*cosf(tau*v)+across2*sinf(tau*v);
                V p=root+direction*(u*length)+O*(radius*(1-.999f*powf(u,1.66f)))+Y*(.049f*u*u);
                float val=tone(O,.088f,.508f)+.096f*(1.f-N.y)+.22f*s(.44f,.07f,u)-.30f*bell((u-.635f)*10)+.21f*s(.74f,.96f,u);
                return Mark{p,clamp(val,.016f,.979f)};
            });
        }
    }
    void feet(){
        for(int side:{-1,1})for(int front:{-1,1}){
            float d=front==1?.07f:0.f;
            V foot={-1.27f+front*.765f+d,.125f,side*.43f};
            V knee=body+V(front*.61f,-.42f,side*.488f);
            g.branch(13,12,[&](float u){
                return std::pair{mix(knee,foot,u)+X*(front*.125f*sinf(pi*u)),.148f+.074f*(1-u)};
            },[&](V,V N,float,float){return tone(N,.119f,.615f);});
            g.orb(foot+X*.084f,X*.249f,Y*.119f,Z*.127f,14,[&](V,V N,float,float,float){return tone(N,.088f,.63f);});
            for(int i=-2;i<=2;++i){
                V toe=foot+V{.31f-.027f*abs(i),-.067f,.057f*i};
                g.orb(toe,X*.109f,Y*.056f,Z*.035f,8,[&](V,V N,float,float,float){return tone(N,.078f,.61f);});
            }
        }
    }
    void face(){
        // The skull tapers into the muzzle. Its underside rises just behind the nose.
        auto snout=[&](float u,float a){
            float q=sin(pi*u);
            float depth=.71f*sqrtf(max(0.f,q))*(1-.733f*s(.415f,.941f,u));
            return head(-.657f+1.669f*u,depth*sinf(a)-.13f*u-.08f*sq(u),depth*.968f*cosf(a));
        };
        g.patch(87,88,[&](float u,float v){
            float a=tau*v;
            V p=snout(u,a);
            V N=norm(cross(snout(u,a+.002f)-snout(u,a-.002f),snout(min(1.f,u+.003f),a)-snout(max(0.f,u-.003f),a)));
            float mask=bell((u-.634f)*5.7f)*bell((sinf(a)-.146f)*2.26f);
            float shade=tone(N,.033f,.384f)+.182f*mask+.094f*s(.52f,.36f,u)+.16f*s(.86f,.97f,u);
            return Mark{p,shade};
        });
        for(int side:{-1,1}){
            auto bulge=[&](float q,float a){return snout(q,side<0?pi-a:a);};
            V eye=bulge(.624f,.206f);
            V E=norm(FX*.596f+FZ*side+FY*.201f),U=norm(cross(FY,E)),T=norm(cross(E,U));
            float blink=1-.89f*max({1-s(.25f,.73f,t),bell((t-2.26f)*17),bell((t-4.116f)*14),bell((t-4.51f)*16)});
            g.orb(eye-E*.015f,U*.131f,T*(.119f*blink),E*.092f,18,[&](V p,V N,float x,float y,float z){
                float highlight=bell((x-.307f)*4.1f)*bell((y-.42f)*4.1f);
                return 1.f-1.48f*highlight-.15f*bell((y+.52f)*9);
            });
            auto lid=[&](float u){return eye+U*(.148f*cosf(pi*u))+T*((.14f*blink-.017f)*sinf(pi*u))+E*(.036f+.022f*sinf(pi*u));};
            g.branch(21,9,[&](float u){return std::pair{lid(u),.024f};},[&](V,V,float,float){return .88f;});
            // Concave cupped pinna and a folded outer rim.
            V e=head(.012f,.37f,.457f*side);
            float wiggle=.183f*startle+.127f*bell((t-1.5f)*7)+.18f*bell((t-4.98f)*8);
            V R=norm(FY-FX*(.34f+wiggle)),F=norm(FX+FY*(.34f+wiggle));
            auto ear=[&](float u,float a){
                float z=.034f+.181f*u*u-.045f*quart(u);
                return e+F*(.207f*cosf(a)*u)+R*(.266f*sinf(a)*u)+FZ*(side*z);
            };
            g.patch(20,34,[&](float u,float v){return Mark{ear(u,tau*v),sat(.85f-.29f*u+.123f*cosf(tau*v))};});
            g.branch(38,9,[&](float u){return std::pair{ear(1,u*tau),.036f};},[&](V,V N,float,float){return tone(N,.078f,.42f);});
            g.branch(29,5,[&](float u){return std::pair{bulge(.714f+.249f*u,-.286f-.37f*sinf(pi*u)-.09f*u+.09f*push-.073f*startle)+FZ*(side*.003f),.011f};},
                [&](V,V,float,float){return 1.f;});
            for(int j=0;j<4;j++){
                V root=bulge(.851f+.01f*j,-.117f+.054f*j);
                g.branch(16,4,[&](float u){
                    V p=root+FX*(u*(-.166f+.045f*j))+FZ*(side*.365f*u)+FY*((j-1.5f)*.071f*u-.024f*u*u+sniff*u);
                    return std::pair{p,.0032f*(1-.63f*u)};
                },[&](V,V,float,float){return .66f;});
            }
        }
        V nose=head(1.003f,-.166f+.249f*sniff,0);
        g.orb(nose,FX*.137f,FY*.116f,FZ*.176f,21,[&](V p,V N,float x,float y,float z){
            return .976f-.91f*bell((x-.19f)*4)*bell((y-.766f)*5)-.17f*bell((x-.65f)*6)*bell(y*10);
        });
    }
    void shadows(){
        for(unsigned i=0;i<280000;i++){
            float x=-3.33f+6.65f*rnd(i*13247u+79),z=-1.22f+3.15f*rnd(i*13247u+81);
            float rear=bell((x-body.x-.082f)/(longAxis*1.02f))*bell((z-.13f)/.735f);
            float pear=bell((x-1.82f+fruitAngle*.39f)/.691f)*bell((z-.12f)/.491f);
            float cast=bell((x-2.12f)/.86f)*bell((z-.42f)/.515f);
            float feet=bell((abs(x+1.12f)-.765f)/.289f)*bell((abs(z)-.43f)/.152f);
            float amount=(.265f*rear+.66f*pear+.09f*cast+.34f*feet);
            amount*=s(3.22f,2.54f,abs(x))*s(1.17f,.76f,abs(z));
            if(rnd(i*13247u+83)>amount*1.48f)continue;
            g.dot({x,0,z},.83f,.113f,i*97333u,.77f);
        }
    }
    void draw(){
        float turn=s(0.f,6.f,t);
        f.aim({2.08f-2.76f*turn,3.043f-.39f*turn,-12.51f},{-.015f+.181f*turn,1.405f,.01f},2.969f+.154f*turn);
        pear();coat();feet();face();g.print();shadows();
    }
};
int main(int argc,char** argv){
    if(argc!=6)return 2;
    int W=atoi(argv[2]),H=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
    for(int frame=first;frame<first+n;frame++){
        Film f(W,H,3); Engraving g(f);
        Plate{f,g,frame/24.f}.draw();
        f.read();f.print(frame,0.f,0.f);
    }
}
