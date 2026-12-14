#pragma once
#include "loom.hpp"
namespace girih {
constexpr V gilt=rgb(0xf2bc57),copper=rgb(0xc77231),turq=rgb(0x10afb0),deep=rgb(0x0b4050),slate=rgb(0x123644),coral=rgb(0xdd452c),ivory=rgb(0xffebaf),ink=rgb(0x261720);
constexpr float da=tau/10,edge=3.84f,roofY=3.89f;
V radial(float l,float a){return {l*cs(a),0,l*sn(a)};}
float det(V a,V b){return a.x*b.z-a.z*b.x;}
struct Strip{
    V a,b,c;float w;
    vector<float> cuts;
};
struct Shade{
    Stage&s;float t;
    vector<Strip> bars;
    Shade(Stage&s):s(s),t(s.t){}
    void line(V a,V b,float w,V c){bars.push_back({a,b,c,w,{}});}
    void pattern(){
        // Adjacent regular decagons share the edge whose normal is 108 degrees.
        const float x=2.694f,R=x*tanf(da/2);
        auto knot=[&](int i){return X*x+radial(R,(i+.5f)*da);};
        for(int i=0;i<10;i++){
            line(knot(i),knot(i+1),.033f,copper);
            int n=bars.size();
            V a=knot(i),b=knot(i+3);
            line(a,b,.046f,turq);
            for(int k=0;k<10;k++){
                V c=knot(k),d=knot(k+3);
                float f=det(b-a,d-c);
                if(abs(f)<.0001f)continue;
                float q=det(c-a,d-c)/f,r=det(c-a,b-a)/f;
                if(q>.005f&&q<.995f&&r>.005f&&r<.995f)bars[n].cuts.push_back(q);
            }
            std::sort(bars[n].cuts.begin(),bars[n].cuts.end());
        }
        // A second tenfold band surrounds the clear star. Both tips end on sector boundaries.
        for(float e:{-1.f,1.f}){
            auto p=[&](float x,float z){return V(x,0,e*z);};
            V knee=radial(.913f,e*da*.5f),tip=p(1.552f,0),q=p(1.36f,.371f);
            line(knee,tip,.072f,gilt);
            line(knee,p(1.367f,.419f),.043f,turq);
            line(p(1.367f,.419f),p(1.851f,.13f),.043f,turq);
            line(p(1.367f,.419f),radial(1.436f,e*da*.5f),.043f,turq);
            line(tip,radial(1.961f,e*da*.5f),.054f,gilt);bars.back().cuts={.4f};
            line(radial(1.961f,e*da*.5f),p(2.188f,.444f),.04f,copper);
            line(p(1.86f,.268f),p(2.188f,.444f),.04f,copper);
            line(p(2.188f,.444f),p(2.181f,.706f),.033f,gilt);
            line(p(2.181f,.706f),p(2.399f,.883f*.872f),.024f,gilt);
            line(tip,p(1.861f,.268f),.034f,copper);
            line(p(2.701f,.876f),p(3.102f,.998f),.049f,turq);
            line(p(2.962f,.832f),p(3.312f,.491f),.047f,turq);
            line(p(3.312f,.491f),p(3.841f,.8f),.047f,turq);
            line(p(3.841f,.8f),p(3.65f,1.184f),.041f,copper);
            line(p(3.65f,1.184f),p(3.102f,.998f),.046f,copper);
            line(p(3.103f,.996f),p(3.527f,.269f),.047f,gilt);bars.back().cuts={.468f};
            line(p(3.527f,.269f),p(3.84f,.516f),.051f,gilt);
            line(p(3.527f,.269f),p(3.84f,0),.039f,copper);
        }
        line(X*edge-radial(edge*tanf(da*.5f),pi*.5f),X*edge+radial(edge*tanf(da*.5f),pi*.5f),.069f,gilt);
    }
    float density(){
        static float coverage=0;
        if(coverage>0)return coverage;
        int total=0,hit=0;
        for(int i=0;i<276;i++)for(int j=0;j<172;j++){
            float x=mix(.885f,edge,(i+.5f)/276),z=mix(-1.251f,1.251f,(j+.5f)/172);
            if(abs(z)>x*tanf(da*.5f))continue;
            total++;V p{x,0,z};
            for(auto& q:bars){
                V a=q.b-q.a;
                float u=dot(p-q.a,a)/dot(a,a);
                if(u<0||u>1)continue;
                V d=p-(q.a+u*a);
                if(dot(d,d)<sq(q.w)){hit++;break;}
            }
        }
        coverage=float(hit)/total;return coverage;
    }
    void strip(const Strip& bar){
        auto& [a,b,c,w,cuts]=bar;
        V d=unit(b-a),z=cross(d,Y);
        float H=.032f;
        auto lift=[&](float u){
            float h=0;int i=0;
            for(float v:cuts){h+=(i++%2?-.047f:.047f)*g(u,v,.069f);}
            return h;
        };
        int n=cuts.empty()?1:22;
        // Gilt lips and blue-green recess on a closed rectangular strap.
        auto profile=[&](float u,float v,float h){return mix(a,b,u)+z*(v*w)+Y*(h+lift(u));};
        for(float e:{-1.f,1.f}){
            s.grid(n,1,METAL,[&](float u,float v){return Point(profile(u,e,(v*2-1)*H),copper*.769f,u*len(b-a),v);});
            s.grid(n,4,STEEL,[&](float u,float v){return Point(profile(u,v*2-1,(H+.0057f*sn(pi*v))*e),c,u*len(b-a),v);});
        }
        for(float u:{0.f,1.f})s.quad(profile(u,-1,H),profile(u,1,H),profile(u,1,-H),profile(u,-1,-H),copper,METAL);
        if(!cuts.empty()||w>.055f)for(float u:{0.f,1.f})
            s.stick(profile(u,-.86f,.032f),profile(u,.86f,.032f),.008f,gilt,METAL,5);
    }
    void build(){
        pattern();
        if(s.control){
            float f=density();bars.clear();
            int n=5;
            for(int j=0;j<n;j++){
                float k=((j+.5f)/n-.5f)*da;
                float w=f*da*2.32f/(2*n);
                line(radial(.879f,k),radial(edge/cs(k),k),w,j%2?turq:gilt);
            }
            line({edge,0,-1.248f},{edge,0,1.248f},.069f,gilt);
        }
        for(int i=0;i<10;i++){
            float tilt=(1-S(-1+2.91f*i,35+2.97f*i,t))*(.511f+.27f*noise(i))+.026f*g(t,37+2.98f*i,2.1f);
            Local anchor(s,pose({0,roofY,0},-(i+.5f)*da));
            Local hinge(s,pose(X*edge,0,0,-tilt));
            Local seat(s,pose(-X*edge));
            for(auto& b:bars)strip(b);
            if(!s.control){
                for(V q:{X*1.552f,radial(.913f,da*.5f),V(3.526f,0,.269f),V(3.526f,0,-.269f)}){
                    s.egg(q+Y*.042f,{.073f,.023f,.073f},gilt,METAL,10,5);
                    s.egg(q+Y*.066f,{.033f,.026f,.033f},deep,METAL,9,5);
                }
            }
            s.stick({edge,0,-1.25f},{edge,0,1.25f},.062f,copper,METAL);
            for(float e:{-1.f,1.f}){
                V p={edge,0,1.104f*e};
                s.stick(p-.073f*Z,p+.073f*Z,.097f,gilt,METAL,10);
            }
        }
        for(int j=0;j<10;j++){
            V p=radial(4.056f,da*j);
            s.stick(p,p+Y*roofY,.078f,copper,METAL,12);
            for(float h:{.132f,3.469f,3.73f,3.98f})s.stick(p+Y*h,p+Y*(h+.063f),.122f,gilt,METAL,12);
        }
    }
};
void court(Stage&s){
    s.box({0,-.177f,0},{12,.178f,13},turq,WALL);
    for(int k=0;k<16;k++){
        Local frame(s,pose({},k*tau/16));
        V shade=rgb(0x18726e),leaf=rgb(0x235938);
        V post{0,0,-6.713f};
        s.box(post+1.74f*Y,{.23f,1.74f,.194f},ivory,ARCH);
        for(float h:{.09f,2.94f,3.37f})s.box(post+h*Y,{.31f,.107f,.276f},copper,ARCH);
        s.box(post+Y*5.13f+X*1.32f,{1.389f,.422f,.271f},shade,ARCH);
        s.box(post+Y*2.7f+X*1.32f-Z*.56f,{1.382f,2.91f,.075f},rgb(0x184d55),ARCH);
        for(int i=0;i<8;i++){
            V p=post+X*(.292f+.287f*i)-Z*.426f+Y*.687f;
            s.box(p,{.109f,.68f,.064f},i%2?turq:deep,ARCH);
            s.box(p+Y*.619f,{.109f,.024f,.071f},gilt,ARCH);
        }
        for(float r:{1.166f,1.285f}){
            s.tube(26,8,ARCH,r<1.2f?ivory:gilt,[&](float u){
                return post+X*1.32f+Y*3.24f+V(r*cs(pi*u),1.36f*sn(pi*u),.2f);
            },.081f);
        }
        if(k%2)continue;
        V pot={1.09f,0,-5.16f};
        s.egg(pot+Y*.239f,{.514f,.371f,.514f},coral,ARCH,24,16);
        s.stick(pot+Y*.461f,pot+Y*.548f,.462f,gilt,METAL,20);
        for(int n=0;n<22;n++){
            V p=pot+Y*.266f;
            s.tube(8,5,ARCH,n%2?leaf:shade,[&](float u){return p+Y*(1.134f*u-.689f*u*u)+radial(u*.757f,n*2.399f);},[&](float u){return .153f*sn(pi*u);});
        }
        s.stick(pot,pot+Y*1.82f,.093f,ink,ARCH,9);
        for(int j=0;j<7;j++){
            V center=pot+Y*(1.68f+.973f*noise(j,k))-X*.37f+radial(.574f,tau*.15f*j);
            s.stick(pot+Y*1.108f,center,.043f,ink,ARCH,7);
            for(int h=0;h<9;h++){
                V a=center+radial(noise(j,h,k)*.61f,tau*h/9)+Y*.419f*randpm(h,j,678);
                s.egg(a,{.339f,.149f,.269f},mix(leaf,rgb(0x78a542),noise(j,h)),ARCH,7,4,pose({},h*.7f,0,.58f*randpm(h,k)));
            }
            s.egg(center+Z*.31f,{.14f,.154f,.145f},rgb(0xf99519),MATTE,12,6);
        }
    }
}
struct Pup{
    Stage&s;float t,wake,lift,breath;
    V cocoa=rgb(0x9d421d),brown=rgb(0xc75e26),coat=rgb(0xf1dba7),nose=rgb(0x2c1d24);
    Pup(Stage&s):s(s),t(s.t),wake(S(93,108,s.t)),lift(S(102,125,s.t)),breath(sn(.134f*s.t)){}
    void paw(float side){
        Local local(s,pose({side*.536f,.141f,-.245f},side*.16f));
        s.egg({0,.029f,-.38f},{.194f,.18f,.43f},brown,MATTE,24,14);
        s.egg({0,.006f,.134f},{.205f,.142f,.296f},coat,MATTE,27,15);
        for(int k=-1;k<=1;k++){
            V p{.119f*k,-.027f,.294f-.029f*k*k};
            s.egg(p,{.083f,.104f,.142f},coat,MATTE,20,12);
            s.egg(p+V(0,-.042f,.102f),{.038f,.033f,.051f},rgb(0xc18c5d),MATTE,13,7);
        }
    }
    void ear(float side){
        auto path=[&](float u,float v){
            float a=u*tau,h=sn(pi*v);
            float twitch=(.041f*sn(.743f*t)+.122f)*g(t,111+side*6,5);
            V p{side*(.486f+.251f*sn(v*1.73f)+.068f*sn(4*v)),.175f-v*.569f-.194f*lift*v+twitch*sq(v),-.21f+.381f*v};
            float r=powf(pos(h),.53f);
            return p+V(.194f*cs(a)*r,.074f*sn(a)*r,.238f*sn(a)*r);
        };
        s.grid(33,26,HAIR,[&](float u,float v){
            V p=path(u,v);return Point(p,mix(cocoa,rgb(0x662821),S(.15f,1,v)),u,v);},true);
        for(int i=0;i<175;i++){
            float u=noise(i,int(side),5),v=.091f+.71f*noise(i,11);
            s.tube(5,3,MATTE,mix(cocoa,brown,noise(i,1)*.32f),[&](float w){
                V q=path(u+.039f*sn(pi*w),v+.166f*w);
                return q+V(.014f*cs(u*tau),.005f,.014f*sn(u*tau))*(.46f+sn(pi*w));
            },[&](float w){return .005f*(1-w)+.0008f;},Z);
        }
    }
    void eye(float side){
        float o=side>0?wake*(1-.22f*g(t,125,6)):S(124,142,t)*.55f;
        Local socket(s,pose({.291f*side,.075f,.444f},side*.467f,-.083f,side*.091f));
        s.tube(14,8,MATTE,cocoa,[&](float u){return V(.259f*(u-.5f),.099f+.035f*sn(pi*u)+.047f*o,.016f-.035f*sq(2*u-1));},[&](float u){return .026f*sn(pi*u);},Y);
        s.grid(28,14,EYE,[&](float u,float v){
            float h=powf(pos(sn(pi*u)),.683f),k=2*u-1;
            float y=-.038f*h+h*o*(.187f*v-.049f);
            return Point(V(k*.132f,y,.037f-.051f*sq(k)-.506f*y*y),ink,k,y);
        });
        if(o>.28f)s.egg({.037f+.019f*lift,.042f*o,.047f},{.022f,.021f*o,.01f},ivory,GLINT,12,7);
        s.tube(22,8,MATTE,nose,[&](float u){
            float k=u*2-1,h=powf(pos(sn(pi*u)),.683f);
            float y=h*(-.038f+o*.138f);
            return V(k*.132f,y,.045f-.051f*sq(k)-.506f*y*y);
        },[&](float u){return .008f+.01f*sn(pi*u);},Y);
    }
    void draw(){
        V back={-.161f,.432f+.015f*breath,-1.02f};
        s.egg(back,{.744f,.442f+.016f*breath,.726f},brown,MATTE,41,22);
        s.egg(back+V(-.31f,-.136f,.03f),{.513f,.314f,.599f},cocoa,MATTE,27,16);
        s.tube(24,17,MATTE,cocoa,[&](float u){
            return cubic(back+V(-.43f,0,-.23f),V(-1.51f,.17f,-1.46f),V(-1.433f,.18f,-.339f),V(-.943f,.169f+.17f*wake,-.248f+.083f*wake*sn(.476f*t)),u);
        },[&](float u){return .114f+.041f*sn(pi*u)-.111f*power4(u);});
        for(float e:{-1.f,1.f})paw(e);
        V location{-.047f*lift,.469f+.008f*breath+.226f*lift,-.428f-.061f*lift};
        Local face(s,pose(location,-.038f+.043f*wake-.175f*lift,.193f-.263f*lift,-.096f*lift));
        s.tube(42,12,MATTE,turq,[&](float u){return V(.542f*cs(tau*u),.438f*sn(tau*u),-.319f);},.071f);
        s.grid(51,39,HAIR,[&](float u,float v){
            float a=tau*u,b=pi*(v-.5f);float h=cs(b);
            V p{.583f*sn(a)*h,.472f*sn(b),.529f*cs(a)*h};
            float blaze=abs(p.x)-.015f*sn(17*p.y);
            float white=S(.105f+.105f*pos(-p.y),.073f,blaze)*S(.051f,.309f,p.z);
            V c=mix(brown,cocoa,.24f*cs(a)+.33f);
            c=mix(c,coat,white);
            return Point(p,c,u,v);
        },true);
        for(float side:{-1.f,1.f}){
            ear(side);eye(side);
            V p{side*.167f,-.153f,.411f};
            s.egg(p,{.253f,.183f,.235f},coat,MATTE,32,20);
            for(int k=-1;k<=1;k++){
                V a=p+V(.107f*side,-.046f+.041f*k,.206f);
                s.egg(a,{.012f,.012f,.008f},cocoa,MATTE,8,5);
                s.tube(9,3,MATTE,ivory,[&](float u){
                    return a+V(.251f*u*side,-.058f*sq(u)+.036f*k*u,.065f*u);
                },[&](float u){return .0033f*(1-u);},Y);
            }
            s.tube(12,6,MATTE,nose,[&](float u){
                return quadbez(V(0,-.191f,.619f),V(.061f*side,-.294f,.601f),V(.172f*side,-.26f,.588f),u);
            },[&](float u){return .009f*(1-u*.55f);});
        }
        s.egg({0,-.236f,.411f},{.274f,.142f,.153f},coat,MATTE,33,19);
        float sniff=.018f*sn(1.152f*t)*g(t,133,7.f);
        Local bridge(s,pose({0,-.074f+sniff,.627f}));
        s.grid(42,24,FACE,[&](float u,float v){
            float a=tau*u,b=pi*(v-.5f);float h=sn(b);
            V p{.169f*sn(a)*cs(b)*(1+.22f*h),.111f*h,.104f*cs(a)*cs(b)};
            return Point(p,nose,u,v);
        },true);
        for(float side:{-1.f,1.f})s.egg({.093f*side,-.009f,.081f},{.051f,.026f,.02f},rgb(0x0e0e15),MATTE,18,10,pose({},side*.35f,0,.34f*side));
    }
};

void run(Stage&s){
    float t=s.t,crest=S(-12,52,t),dive=S(40,88,t),duck=S(77,124,t),peek=S(109,143,t);
    V eye{mix(-2.41f,.094f,crest)+.73f*duck-.967f*peek,12.48f-.627f*crest-8.69f*dive-1.873f*duck,4.25f-4.007f*crest+2.31f*duck};
    V target{0,3.523f-3.118f*S(41,88,t)+.114f*peek,-.163f-.217f*duck};
    s.cam=View(s.W,s.H,eye,target,.84f+.099f*crest-.116f*dive+.235f*duck,mix(-Z,Y,.2f+.77f*duck));
    s.shadows(1536,{.186f,22.61f,.207f},{0,1,0},2.32f);
    court(s);Shade canopy(s);canopy.build();Pup(s).draw();
    s.develop([&](Surface p,int x,int y){
        auto [pt,n,c,v,u,w,m]=p;
        if(m==DUST)return rgb(0xd9e8c9);
        V L=unit(s.light.f.p-pt),H=unit(L+v),R=refl(-v,n);
        float o=(m==MATTE||m==WALL)?s.soft(pt,.028f,1.14f):s.visibility(pt,.025f),k=pos(dot(n,L)),d=o*k;
        if(m==GLINT)return V(330,286,191);
        if(m==EYE){
            float r=rad(u-.126f,w*7.6f);
            return mix(V(14,11,18),rgb(0x995124),S(.31f,.56f,r)*S(.849f,.665f,r))+V(28,28,31)*S(.026f,.077f,w);
        }
        if(m==FACE)return c*(.72f+.43f*k)+V(84,77,68)*power16(pos(dot(n,unit(V(-.37f,.45f,.78f)))))+white*tex(u*144,w*88)*5;
        if(m==HAIR)c+=white*(7.f*tex(u*279,w*43)+5.f*tex(u*489,w*66));
        if(m==MATTE||m==HAIR){
            float front=pos(dot(n,unit(V(.33f,.72f,.78f))));
            return c*(V(.536f,.462f,.436f)+V(.264f,.27f,.23f)*front+V(.536f,.488f,.357f)*o*k)+V(51,27,12)*power4(1-pos(dot(n,v)))*k;
        }
        if(m==WALL){
            float r=rad(pt.x,pt.z),a=atan2f(pt.z,pt.x)/tau;
            V col=ivory;
            if(r>1.96f)col=deep;
            if(r>2.22f&&r<3.f)col=turq;
            if(r>3.11f)col=rgb(0xd29356);
            if(r>1.956f&&(abs(saw(r*3.61f))<.028f||abs(saw(30*a))<.021f))col=slate;
            if(r>2.22f&&r<3.f){
                float u=saw(30*a),v=(r-2.61f)*1.28f;
                float j=rad(u,v),k=atan2f(v,u);
                if(j<.31f+.063f*cs(k*8))col=gilt;
                if(j<.235f+.061f*cs(k*8))col=deep;
                if(j<.111f)col=coral;
            }
            col+=white*(tex(pt.x*17,pt.z*17)*6+tex(pt.x*88,pt.z*78)*4);
            c=col;
        }
        if(m==STEEL||m==METAL){
            float polish=pos(dot(n,H)),f=power8(1-pos(dot(n,v)));
            V base=c;
            if(m==STEEL){
                float border=abs(w-.5f);
                if(border>.294f)base=gilt;
                if(border>.221f&&border<.259f)base=copper*.67f;
            }
            float window=band(saw(R.x*2.18f+.78f*R.z+.263f),.029f,.112f);
            float ripple=tex(pt.x*41,pt.z*113);
            float shine=.317f+.421f*k+.064f*R.y+.31f*window+.043f*ripple;
            return base*shine+V(78,60,24)*sq(power16(polish))*o+V(119,81,37)*f+V(62,54,27)*power8(window);
        }
        return c*(V(.232f,.264f,.327f)+V(.792f,.722f,.624f)*d);
    });
    s.finish(len(eye-target),6.1f,.087f,.173f,2.3f,.121f);
}
}
