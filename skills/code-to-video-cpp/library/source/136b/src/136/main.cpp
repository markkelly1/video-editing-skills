// Counterfeit stone. First light a relief. Paint its light and shadow onto an actual turning panel.
#include "stage.hpp"
using namespace art;
enum {BODY=1, FEATHER, EYE, WELL, FRAME, VARNISH, GILT, WALNUT, SILK, WING, BUG};
constexpr float width=4.82f,height=2.766f;
struct Image{
    static constexpr int W=1488,H=856;
    vector<V> ground;
    void swan(Stage&s){
        s.egg({-.31f,-.31f,.28f},{.97f,.421f,.38f},{},BODY,64,48);
        auto spine=[](float u){
            if(u<.54f)return cubic(V(.13f,-.52f,.32f),V(1.27f,-.49f,.44f),V(.93f,.12f,.46f),V(.721f,.31f,.47f),u/.54f);
            return cubic(V(.721f,.31f,.47f),V(.405f,.77f,.47f),V(.88f,.942f,.49f),V(.989f,.723f,.512f),(u-.54f)/.46f);
        };
        s.tube(132,38,BODY,{},spine,[&](float u){
            return .098f+.166f*bell((u-.12f)/.30f)+.027f*bell((u-.913f)/.11f);
        });
        s.egg({1.039f,.689f,.543f},{.226f,.178f,.174f},{},BODY,40,24);
        s.egg({1.123f,.696f,.697f},{.045f,.043f,.021f},{},EYE,28,19);
        s.egg({1.113f,.713f,.715f},{.010f,.011f,.007f},{},BODY,24,14);
        s.egg({1.222f,.649f,.550f},{.072f,.077f,.101f},{},BODY,24,14);
        for(float jaw:{1.f,-1.f})s.grid(43,19,BODY,[&](float u,float v){
            float r=(1-.49f*v)*sqrt(pos(1-powf(v,8.f)));
            V p=cubic(V(1.15f,.606f,.57f),V(1.27f,.596f,.57f),V(1.39f,.399f,.59f),V(1.64f,.431f,.57f),v);
            p+=V(0,jaw*r*(.049f+.041f*sn(u*tau)),.118f*r*cs(u*tau));
            return Point(p,{},u,v);
        },true);
        auto feather=[&](V a,V b,float w,float bow,float ridge){
            s.grid(35,14,FEATHER,[&](float u,float v){
                V e=unit(b-a),d=unit(V(-e.y,e.x));
                float q=v*2-1;
                float crossSection=powf(pos(sn(u*pi)),.73f);
                V p=mix(a,b,u)+Y*(bow*sn(u*pi))+d*(q*w*crossSection);
                p.z+=w*crossSection*(.82f*sqrt(pos(1-q*q))+.052f*bell(q*17));
                return Point(p,{ridge,0,0},u,q);
            });
        };
        for(int k=0;k<8;k++){
            float a=k/7.f;
            feather({-.63f,-.38f+.23f*a,.34f+.15f*a},{-1.76f+.28f*a,-.078f+.409f*a,.289f},.128f,-.04f,.1f);
        }
        for(int k=0;k<13;k++){
            float f=k/12.f;
            feather({.26f,-.39f+.51f*f,.62f-.13f*f},{-1.36f+.78f*f,-.51f+1.38f*f,.47f+.14f*f},.145f-.061f*f,-.23f+.12f*f,1.f);
        }
        for(int row=0;row<3;row++)for(int i=0;i<10;i++){
            float v=i/9.f;
            V start={.396f-.14f*row,-.47f+.56f*v,.56f+.03f*row+.063f*sn(v*pi)};
            V end={-.02f-.241f*row-.16f*v,-.51f+.79f*v+.093f*row,.69f+.015f*row-.09f*v};
            feather(start,end,.076f,-.069f,.4f);
        }
        // Three low waves of carved stone at the breast.
        for(int i=0;i<3;i++)s.tube(88,13,BODY,{},[&](float u){
            float x=(u-.5f)*2.22f;
            return V(x,-.735f-.076f*i+.035f*sn(7*x+i),.4f+i*.038f);
        },[&](float u){return .052f*sqrt(pos(sn(u*pi)));});
    }
    void niche(Stage&s){
        s.grid(120,42,WELL,[&](float u,float v){
            return Point({1.984f*cs(u*tau)*v,1.096f*sn(u*tau)*v,-.36f+.37f*powf(v,5)}, {},u,v);
        },true);
        constexpr V lip[]={{.99f,-.012f},{1.f,.122f},{1.025f,.168f},{1.043f,.142f},{1.068f,.07f},{1.082f,.066f},{1.108f,.102f},{1.13f,.09f},{1.148f,-.015f},{2.05f,-.016f}};
        s.grid(240,9,FRAME,[&](float u,float v){
            V q=lip[int(v*9+.5f)];
            return Point({1.984f*q.x*cs(u*tau),1.096f*q.x*sn(u*tau),q.y},{},u,v);
        },true);
        for(int i=0;i<110;i++){
            float a=tau*i/110.f;
            s.egg({2.144f*cs(a),1.182f*sn(a),.088f},{.026f,.027f,.024f},{},FRAME,8,6);
        }
        s.grid(96,54,FRAME,[&](float u,float v){return Point({(u-.5f)*width*1.12f,(v-.5f)*height*1.12f,-.48f},{});});
        for(float x:{-1.f,1.f})for(float y:{-1.f,1.f}){
            V c={2.161f*x,1.151f*y,.018f};
            for(int i=0;i<9;i++){
                float a=tau*i/9;
                s.egg(c+.09f*dir(a),{.076f,.036f,.042f},{},FRAME,18,8,pose({},0,0,a));
            }
            s.egg(c+Z*.04f,{.061f,.061f,.05f},{},FRAME,18,10);
        }
    }
    Image(){
        Stage s(W,H,1,0,'a');niche(s);swan(s);
        s.cam=View(W,H,{0,0,15},{},15/width);
        s.shadows(1800,{-5.6f,8.36f,6.5f},{},1.96f);
        s.develop([&](Surface h,int,int){
            V key=unit(s.light.f.p-h.p),n=h.n;
            float f=dot(key,n),ambient=(.54f+.38f*n.y+.19f*n.z);
            V r=unit(cross(n,abs(n.y)>.8f?X:Y))*.012f,l=cross(n,r);
            float v=0;
            for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++)v+=s.visibility(h.p+r*i+l*j,.009f);
            v/=9.f;
            float Y=.11f+.26f*ambient+.62f*pos(f)*(.16f+.84f*v);
            if(h.mat==WELL)Y*=.36f+.26f*h.v;
            if(h.mat==FRAME)Y*=.87f;
            if(h.mat==EYE)Y*=.26f;
            if(h.mat==FEATHER)Y+=.020f*sn(188*h.u+8*abs(h.v))+.017f*bell(h.v*18);
            float brush=fb(31*h.p.x-57*h.p.y,69*h.p.y);
            Y+=.029f*brush+.019f*fb(4*h.p.x,3*h.p.y);
            float step=floorf(Y*6)/6;
            return mix(rgb(0x201a1b),rgb(0xf8edda),sat(.10f*step+.89f*Y));
        });
        ground=std::move(s.color);
    }
    V at(float u,float v)const{return sample(ground,W,H,u*(W-1),(1-v)*(H-1));}
};
struct Cabinet{
    Stage&s;Image&image;
    float t,tilt;Frame board;
    Cabinet(Stage&stage,Image&pigment):s(stage),image(pigment),t(s.t){
        tilt=-.076f+.141f*S(-.03f,.363f,t)+1.322f*S(.41f,.72f,t)-1.193f*S(.713f,1.04f,t);
        board=pose({0,0,0},tilt);
        s.cam=View(s.W,s.H,{.11f-.22f*t,-.01f,15.32f},{},2.59f-.245f*S(.284f,.65f,t)+.201f*S(.72f,1.15f,t));
        s.shadows(1350,{-5.4f,6.3f,9.9f},{0,0,0},1.94f);
    }
    void moth(){
        float arrive=S(.005f,.356f,t),away=S(.707f,1.088f,t);
        float fly=1-arrive+away;
        
        V on=board(1.655f,.427f,.127f);
        V start=cubic(V(-1.60f,-.83f,.88f),V(-1.09f,.95f,1.24f),V(1.05f,-.62f,1.33f),on,arrive);
        V root=mix(start,cubic(on,V(1.53f,1.33f,.26f),V(1.59f,.065f,.98f),V(-1.04f,.372f,1.39f),away),S(.66f,.71f,t));
        root.y+=.103f*sn(t*47)*fly;
        float yawAngle=tilt*(1-S(.703f,.812f,t));
        float rollAngle=mix(-1.33f,-.128f,arrive)+1.04f*away;
        s.F=pose(root,yawAngle,.14f+.14f*sn(21*t),rollAngle);
        s.egg({},{.024f,.13f,.024f},{},BUG,16,11);
        s.egg({0,.124f,0},{.041f,.044f,.037f},{},BUG,16,9);
        for(int sign:{-1,1}){
            arc(s,{0,.12f,0},{.044f*sign,.235f,.031f},{.093f*sign,.244f,.014f},.005f,{},BUG,12);
            float beat=.53f+.45f*sn(90*t+.18f*sign);
            float stroke=.302f+1.062f*beat*fly+.287f*sn(19*t+.06f*sign)*(1-fly);
            for(int l=0;l<2;l++)s.grid(26,16,WING,[&](float u,float v){
                float r=powf(pos(sn(v*pi)),.48f);
                float span=(l?.27f:.354f)*v;
                float y=l?-.13f*v+.105f*r*(2*u-1):.023f+.17f*v+.143f*r*(2*u-1);
                float bend=stroke+.13f*v+u*.083f;
                V a=V(sign*(span+.015f)*cs(bend),y,span*sn(bend)+.036f*sn(v*pi)*sn(u*pi));
                return Point(a,{float(l),0,0},u,v);
            });
            for(int i=0;i<3;i++)arc(s,{0,.072f-.058f*i,0},{.078f*sign,.071f-.066f*i,.023f},{.10f*sign,.048f-.058f*i,-.041f},.004f,{},BUG,8);
        }
    }
    void mount(){
        s.grid(112,56,SILK,[&](float u,float v){
            float x=11*u-5.5f,y=7*v-3.5f;
            return Point({x,y,-3.16f+.135f*sn(5*x+.31f*y)+.063f*sn(11*x-.29f*y)},{},x,y);
        });
        s.stick({0,-3,-.031f},{0,3,-.031f},.049f,{},GILT,20);
        for(float sign:{-1.f,1.f}){
            s.egg({0,sign*1.475f,0},{.108f,.074f,.101f},{},GILT,24,12);
            s.stick({0,sign*1.36f,0},{0,sign*1.473f,0},.079f,{},GILT,32);
        }
        s.F=board;
        box(s,{0,0,-.068f},{2.476f,1.452f,.108f},{},WALNUT);
        s.grid(120,62,VARNISH,[&](float u,float v){
            V p={(u-.5f)*width,(v-.5f)*height,.05f+.00082f*sn(u*49+v*2)};
            return Point(p,{},u,v);
        });
        for(float q:{-1.f,1.f}){
            for(float d:{0.f,.054f}){
                float r=d==0?.036f:.015f;
                s.stick({-2.465f,q*(1.394f+d),.046f},{2.465f,q*(1.394f+d),.046f},r,{},GILT,16);
                s.stick({q*(2.413f+d),-1.46f,.046f},{q*(2.413f+d),1.46f,.046f},r,{},GILT,16);
            }
        }
        moth();
    }
    V shade(Surface h){
        V n=h.n;float lit=pos(dot(n,unit(s.light.f.p-h.p))),vis=s.visibility(h.p,.018f);
        float spec=pos(dot(n,unit(h.view+unit(s.light.f.p-h.p))));
        float u=h.u,v=h.v;
        V c;
        if(h.mat==VARNISH){
            c=image.at(u,v);
            float sheen=bell((n.x-.10f+.44f*(u-.5f)+.08f*(v-.5f))/.098f);
            float tooth=n2(u*574,v*322);
            c*=.77f+.27f*lit;
            vis=mix(1.f,vis,S(.21f,.55f,lit));
            c+=V(27,24,19)*sheen+white*(tooth*4);
        }else if(h.mat==SILK)c=rgb(0x271827)+rgb(0x653122)*(.11f+.54f*lit);
        else if(h.mat==GILT)c=rgb(0x5e3617)+rgb(0x9e7830)*lit+white*(powf(spec,16)*84);
        else if(h.mat==WALNUT)c=rgb(0x392515)+rgb(0x44251c)*lit;
        else if(h.mat==BUG)c=rgb(0x32180d);
        else{
            float edge=S(.61f,.80f,v)+S(.3f,.03f,u)+S(.81f,.96f,u);
            float vein=bell(sn(u*pi*7+v*1.6f)*5);
            c=mix(rgb(0xea4909),rgb(0xffc224),S(.0f,.68f,v));
            c=mix(c,rgb(0x311809),sat(.44f*vein+edge));
            if(v>.7f)c+=V(182,127,58)*bell(sn(u*pi*6)*3.5f)*bell((v-.78f)*24);
            c*=.71f+.35f*lit;
        }
        return c*(.57f+.43f*vis);
    }
    void render(){
        mount();s.develop([&](Surface h,int,int){return shade(h);});
        for(int i=0;i<s.w*s.h;i++)s.color[i]+=white*randpm(i)*1.6f;
        s.emit();
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 64;
    int w=atoi(argv[2]),h=atoi(argv[3]),a=atoi(argv[4]),k=atoi(argv[5]);Image image;
    for(int f=a;f<a+k;f++){Stage s(w,h,2,f/143.f,'a');Cabinet(s,image).render();}
}
