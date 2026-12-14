#pragma once
#include "figure.hpp"
namespace monsoon{
using namespace art;
enum {Skin=1,Hair,Eye,Gold,Rubber,Sole,Trouser,Clasp,Trim,Dots,Twig,Rain,Cap,Shade,
    Indigo=21,Soga,Vine,Crown,Fan,Shawl,Parasol,Fringe,Leaf,Stairs=100,Puddle,Sky,Rail,Bank};
const V wax=rgb(0xffedbe),ink=rgb(0x161329),indigo=rgb(0x132a4a),sky=rgb(0x679293),brown=rgb(0xa44e25),soga=rgb(0xd07725),
    ochre=rgb(0xf4ba4e),tea=rgb(0x7a4228),skin=rgb(0xe6a15d);
// Resist follows the cloth chart through every fold. Red stores a first wax
// reserve, green a second application protecting the soga from the indigo dip.
struct Canting{
    static constexpr int n=768;
    vector<V> channels;
    Canting():channels(n*n){
        // Two stems fork into opposing fern curls and a four-petal reserve.
        auto stamp=[&](V p,float radius,V paint){
            float r=radius*n,x=p.x*n,y=p.y*n;
            for(int j=floor(y-r-1);j<=y+r+1;j++)for(int i=floor(x-r-1);i<=x+r+1;i++){
                float d=sqrt(sq(i-x)+sq(j-y));
                if(d>r+.5f)continue;
                auto& c=channels[(i+n*3)%n+((j+n*3)%n)*n];
                c=mix(c,paint,sat(r+.5f-d));
            }
        };
        auto trail=[&](auto line,float w,V colour,int count=204){
            for(int i=0;i<=count;i++)stamp(line(float(i)/count),w,colour);
        };
        V O(.5f,.5f);
        for(int k=0;k<4;k++){
            V d=dir(k*pi*.5f),e=dir((k+1)*pi*.5f);
            auto stem=[&](float u){
                float a=tau*(1.242f*u+.1f);
                float r=.194f-.18f*u;
                return O+d*(.314f+r*cs(a))+e*(.147f+r*sn(a));
            };
            trail(stem,.029f,X);
            trail(stem,.021f,Y);
            trail(stem,.011f,X);
            trail(stem,.0053f,Z);
            stamp(stem(1),.033f,X);stamp(stem(1),.019f,Y);
            for(int j=0;j<17;j++){
                float u=j*.041f;
                V side=unit(cross(Z,stem(u+.005f)-stem(u)));
                stamp(stem(u)+side*(.048f-.007f*u),.008f,X);
            }
            V a=unit(d+e),b=unit(d-e);
            for(int side:{-1,1}){
                auto stem2=[&](float u){
                    return O+a*(.065f+.338f*u)+b*(side*.051f*sn(pi*u));
                };
                trail(stem2,.012f,X);trail(stem2,.006f,Y);
            }
            for(int j=0;j<7;j++)stamp(O+a*(.099f+.042f*j),.011f,X);
            for(int j=0;j<11;j++){
                float a=tau*j/11;
                V center=O+d*.498f;
                V petal=dir(a),width=dir(a+pi*.5f);
                auto outline=[&](float u){
                    return center+petal*(.034f+.079f*sn(pi*u))+width*(.023f*sn(2*pi*u));
                };
                trail(outline,.007f,X,56);
                stamp(center+petal*.086f,.009f,Y);
            }
            stamp(O+d*.498f,.041f,X);stamp(O+d*.498f,.021f,Z);
            for(int i=0;i<4;i++)stamp(O+d*(.142f+.027f*i),.0081f,X);
        }
        for(int j=0;j<8;j++){
            V p=O+dir(j*pi/4)*.054f;stamp(p,.019f,X);stamp(p,.011f,Y);
        }
        stamp(O,.034f,X);stamp(O,.022f,Z);stamp(O,.009f,X);
        for(int i=0;i<n*n;i++){
            float x=i%n,y=i/n;
            float flaw=abs(n2(x*.05f,y*.05f)+.22f*n2(x*.19f,y*.2f));
            float bleed=S(.046f,.011f,flaw)*S(.262f,.613f,n2(x*.017f,y*.011f));
            channels[i]*=1-.85f*bleed;
        }
    }
    V read(float u,float v)const{
        float x=frac(u+.0035f*sn(73*v+3*sn(21*u)))*n,y=frac(v+.0041f*sn(63*u+4*cs(24*v)))*n;
        int i=int(x)%n,j=int(y)%n,ii=(i+1)%n,jj=(j+1)%n;
        return mix(mix(channels[i+j*n],channels[ii+j*n],frac(x)),mix(channels[i+jj*n],channels[ii+jj*n],frac(x)),frac(y));
    }
};
inline float top(int step){return .157f*step;}
inline float station(int step){return !step?0:step*.416f+(step>0?.286f:-.557f);}
inline V tile(int step,float z){return V(station(step),top(step),z);}
inline float timewarp(float f){return f-floorf(f);}
struct Walk{
    V l,r,hip;
    float swing,weight,flight;
};
inline V transit(V a,V b,float f,float lift){
    float u=S(.073f,.93f,f);
    V p=mix(a,b,u);float y=max(a.y,b.y)+lift;
    p.y=f<.5f?mix(a.y,y,S(.015f,.496f,f)):mix(y,b.y,S(.502f,.974f,f));
    return p;
}
inline Walk steps(float time,bool child,float z,int initial,bool crowd=false){
    int beat=int(floorf(time));float f=frac(time);
    float direction=child?-1.f:1.f;
    auto mark=[&](int i){
        int st=initial+int(direction)*i;
        float x=station(st);
        if(crowd){
            if(st==0)x=-.531f;
            else if(st==1){x=-.091f;st=0;}
            else if(st==2){x=.329f;st=0;}
            else if(st>=3){st-=2;x=station(st);}
        }else if(st==0)x=child?.141f:-.545f;
        return V(x,top(st),z+direction*(i%2?.121f:-.121f));
    };
    V a=mark(beat),b=transit(mark(beat-1),mark(beat+1),f,.089f);
    V hip=mix(mark(beat),mark(beat+1),S(0,1,f));
    hip.x=mix(mark(beat),mark(beat+1),f).x;
    hip.y+=.037f*sn(pi*f);
    return {beat%2?b:a,beat%2?a:b,hip,(beat%2?1.f:-1.f)*cs(pi*f),0,0};
}
struct Walker{
    Stage&s;
    bool child,leader;
    float scale,t,surprise,phase,flight,happy;
    Walk gait;
    Frame body,head;
    V dye;
    Walker(Stage&s,bool child,float offset,float z,float size,int step,bool first=false):s(s),child(child),leader(first),scale(size),t(s.t){
        surprise=first?window(.531f,.634f,.701f,.874f,t):0;
        happy=child?S(.406f,.674f,t):0;
        phase=offset+9.343f*t;
        flight=0;
        if(first)phase=min(2.93f,t*6.901f);
        if(child)phase=min(2.99f,t*8.53f);
        gait=steps(phase,child,z,step,!child&&!leader);
        if(child){
            float u=lin(.337f,.48f,t),arc=4*u*(1-u);
            flight=arc;
            Walk last=steps(.337f*8.53f,true,z,step);
            if(t>.337f){
                float x=.177f-.147f*S(.647f,.887f,t);
                V next={x,0,z+.089f*S(.677f,.847f,t)};
                V leading=V(.069f,0,z+.079f),trailing=V(.344f,0,z-.106f);
                gait.r=mix(last.r,leading,u)+Y*(.419f*arc);
                gait.l=mix(last.l,trailing,u)+Y*(.54f*arc);
                gait.l+=V(-.501f,0,.136f)*S(.702f,.862f,t)+Y*(.18f*sn(pi*lin(.701f,.866f,t)));
                gait.hip=mix(last.hip,next,u)+Y*(.361f*arc-.116f*g(t,.509f,.026f));
                gait.swing=mix(last.swing,sn(t*17.f)*.41f,S(0,.42f,u));
            }
        }
        if(first){
            float wait=S(.33f,.461f,t);
            gait.r=mix(gait.r,V(-.572f,0,z-.064f),wait);
            gait.l=mix(gait.l,V(-.955f,-.157f,z+.147f),wait);
            gait.hip=mix(gait.hip,V(-.659f,.004f,z+.034f),wait);
            gait.hip.x-=.149f*surprise;
        }
        float a=child?-1.191f+.165f*happy:1.284f;
        float bend=.086f+.052f*sn(phase*pi)-.382f*surprise+(.191f*g(t,.509f,.037f)-.136f*happy+.039f*sn(37*t)*happy)*child;
        V p=gait.hip+Y*(.771f*scale);
        body=pose(p,a,bend,.114f*gait.swing+.135f*flight);
        head=body.child(pose({0,(child?.648f:.68f)*scale,.041f*scale},(child?.142f:-.174f)+.316f*surprise,
            .098f+(child?-.326f*happy+.14f*S(.689f,.878f,t):.35f*surprise)-.099f*flight,.117f*sn(14*t)));
        dye=child?soga:indigo;
    }
    void boots(int k){
        V ankle=k<0?gait.l:gait.r;
        Frame boot=pose(ankle,child?-1.45f:1.397f);
        V hip=body(k*.084f*scale,0,0),wrist=boot(0,.077f*scale,0);
        V knee=ik(hip,wrist,body.z+k*.163f*body.x,.394f*scale,.418f*scale);
        V leather=child?ochre:tea;
        limb(s,hip,knee,body.x,.097f*scale,.072f*scale,.012f*scale,ink,Trouser);
        limb(s,knee,wrist,body.x,.069f*scale,.053f*scale,.014f*scale,indigo,Trouser);
        orb(s,knee,gray(.074f*scale),ink,Trouser);
        cylinder(s,wrist,mix(wrist,knee,.578f),.063f*scale,.084f*scale,leather,Rubber,18);
        cylinder(s,mix(wrist,knee,.542f),mix(wrist,knee,.61f),.09f*scale,.09f*scale,child?brown:ochre,Trim,18);
        orb(s,boot(V(0,.071f,.058f)*scale),V(.072f,.065f,.128f)*scale,leather,Rubber,20,boot);
        orb(s,boot(V(0,.027f,.058f)*scale),V(.074f,.027f,.149f)*scale,ink,Sole,20,boot);
    }
    void raincoat(){
        int cloth=child?Soga:leader?Indigo:Vine;
        auto hem=[&](float a,float v,float offset=0.f){
            float rear=pos(-cs(a)),wave=sn(7*a+14*t);
            float fall=v*(.972f-.313f*flight-.103f*surprise)+.063f*v*wave;
            float f=1+.059f*sn(a*13+4*v+phase*.32f)+.044f*sn(23*a+v*6);
            float r=knots(v,{.119f,.228f,.243f,.266f,.296f,.327f,.347f,.397f})*f+offset;
            float tail=(.146f+.383f*flight+.061f*cs(t*21))*v*v;
            float chest=pos(cs(a));
            float clearance=.238f*sq(S(.21f,.807f,v))*chest+.123f*flight*chest*v;
            return body(V(r*sn(a),.56f-fall+.086f*rear*v+.092f*chest*sq(v),r*.896f*cs(a)-tail*rear+clearance)*scale);
        };
        s.grid(78,31,cloth,[&](float u,float v){return Point(hem(tau*u,v),dye,u*4,v*2.17f);},true);
        for(int j:{0,1})s.grid(78,4,Trim,[&](float u,float v){return Point(hem(tau*u,.891f+.069f*j+.026f*v,.006f),j?ochre:wax,u*6,v);},true);
        for(int i=0;i<4;i++){
            V q=hem(0,.111f+.15f*i,.006f);
            orb(s,q,gray(.021f*scale),ochre,Gold,12);
        }
        for(int k:{-1,1}){
            V sh=body(V(.174f*k,.463f,.013f)*scale);
            float lift=child?flight:surprise;
            V wrist=body(scale*V(k*(.276f+.171f*lift),.031f+.558f*lift+.074f*gait.swing*k,.221f+.167f*gait.swing*k+.074f*lift));
            float grin=child&&k>0?S(.656f,.794f,t):0;
            wrist=mix(wrist,head(.067f,-.121f,.165f),grin);
            V elbow=ik(sh,wrist,body.x*k-body.y,.279f*scale,.26f*scale);
            limb(s,sh,elbow,body.z,.103f*scale,.078f*scale,.016f*scale,dye,Trouser);
            limb(s,elbow,wrist,body.x,.083f*scale,.056f*scale,.016f*scale,dye,Trouser);
            orb(s,elbow,gray(.084f*scale),dye,Trouser);
            cylinder(s,mix(elbow,wrist,.83f),wrist,.069f*scale,.065f*scale,wax,Trim,16);
            Frame handPose=axes(wrist,body.x,mix(unit(wrist-elbow)+body.y*lift*.73f,unit(head(-.05f,-.045f,.132f)-wrist),grin));
            handPose.x*=scale;handPose.y*=scale;handPose.z*=scale;
            hand(s,handPose,skin,Skin,.49f-.467f*lift,k,.156f+lift*.22f);
        }
    }
    void face(){
        float size=scale*(child?1.43f:1.121f);
        Frame headScale=head;headScale.x*=size;headScale.y*=size;headScale.z*=size*(child?.924f:1);if(child){headScale.y*=.911f;headScale.x*=1.067f;}
        Face f;f.skin=skin;f.hair=ink;f.blush=brown;f.grin=child?.634f+.243f*happy:.124f-.26f*surprise;
        f.open=child?.723f*happy:.91f*surprise;f.look=child?-.68f:.416f;
        f.wide=.91f-.72f*g(t,.6f,.024f)+.376f*surprise;f.up=child?.71f*happy:-.56f*surprise;
        f.lift=1.87f*surprise;f.sculpt(s,headScale,child||leader?42:22);
        Local local(s,headScale);
        auto hood=[&](float q,float v){
            float angle=(q-.5f)*tau;
            float theta=mix(-1.516f,.33f+.223f*cs(angle),v);
            float r=1+.041f*sn(9*angle+2*v)+.078f*sn(3*angle)*v;
            return V(.138f*sn(angle)*cs(theta)*r,.177f*cs(angle)*cs(theta)*r+.004f,.158f*sn(theta)-.013f+.036f*cs(angle)*v);
        };
        s.grid(48,26,child?Soga:Indigo,[&](float u,float v){return Point(hood(u,v),dye,u*3,v);},true);
        cord(s,[&](float u){return hood(u,1);},.011f,.012f,wax,Trim,48,6);
        for(int j=0;j<5;j++)orb(s,{-.046f+.023f*j,.081f,.063f+.006f*sn(4*j)},{.024f,.026f,.026f},ink,Hair,12);
        if(child){
            orb(s,{0,.185f,-.032f},gray(.049f),brown,Cap,16);
            for(int j=0;j<9;j++)orb(s,{.016f*(j-4),.057f+.009f*sn(4*j),.081f-.006f*abs(j-4)},{.013f,.024f,.019f},ink,Hair,10);
            for(int k:{-1,1})orb(s,{k*.061f,-.029f,.068f},{.017f,.013f,.006f},brown,Eye,10);
        }else if(leader){
            for(int k:{-1,1}){
                cord(s,[&](float u){return V((.002f+.061f*u)*k,-.052f-.026f*u+.007f*sn(4*u),.111f-.056f*sq(u));},.012f,.004f,ink,Hair,10);
                cord(s,[&](float u){return V(k*.036f+.032f*cs(tau*u),.001f+.024f*sn(tau*u),.108f-.012f*cs(tau*u)*k);},.0032f,.0032f,ink,Hair,21);
            }
            s.stick({-.01f,.001f,.123f},{.01f,.001f,.123f},.004f,ink,Hair,7);
        }
    }
    void run(){boots(-1);boots(1);raincoat();face();}
};
void bazaar(Stage&s){
    s.grid(12,6,Sky,[&](float u,float v){return Point({36*u-18,-12.f+25*v,-13},sky,u*6,v*4);});
    R r{773};
    for(int i=-10;i<=10;i++){
        V p={i*.711f,.09f*i,-5.17f};
        V c=mix(tea,indigo,r());
        box(s,p,{.356f,1.56f,.486f},c,Bank);
        for(int k:{-1,1})s.grid(7,8,Bank,[&](float u,float v){
            float f=2*u-1;return Point(p+V(f*.49f,2.16f-.56f*v+.14f*powf(f,4.f)*v,.58f*v*k),indigo,u,v);
        });
        for(int k:{-1,1}){
            V win=p+V(.164f*k,1.116f,.501f);
            box(s,win,{.089f,.198f,.013f},r()>.32f?ochre:tea,Bank);
            for(int j:{-1,0,1})box(s,win+V(0,j*.103f,.013f),{.091f,.009f,.008f},ink,Bank);
            box(s,win+Z*.014f,{.007f,.199f,.009f},ink,Bank);
            box(s,win-Y*.224f,{.122f,.033f,.034f},indigo,Bank);
        }
        box(s,p+V(0,1.381f,.518f),{.407f,.061f,.103f},indigo,Bank);
    }
    for(int i=-4;i<=5;i++){
        float y=top(i),x=station(i),width=.208f;
        if(i==0){x=-.1345f;width=.6295f;}
        box(s,{x,y-.556f,.11f},{width+.001f,.556f,2.29f},tea,Stairs);
        box(s,{x,y-.018f,.11f},{width+.002f,.018f,2.29f},ochre,Stairs);
        cylinder(s,{x,y,-1.662f},{x,y+.746f,-1.662f},.041f,.041f,tea,Rail,8);
        orb(s,{x,y+.758f,-1.662f},gray(.064f),ochre,Gold,10);
        if(i>-4)cylinder(s,{i==1?-.1345f:station(i-1),y+.567f,-1.662f},{x,y+.722f,-1.662f},.037f,.037f,tea,Rail,8);
    }
    for(int j=0;j<14;j++){
        float x=-4.68f+.78f*j,z=-2.43f-r(.19f,.41f);
        V p={x,-2.83f,z},tip={x+.226f*sn(j),r(1.83f,3.67f),z};
        cord(s,[&](float u){return mix(p,tip,u)+X*.146f*sn(pi*u);},.109f,.039f,indigo,Twig,9);
        for(int frond=0;frond<7;frond++){
            V aim=orient(tau*frond/7,.294f+.115f*cs(frond*13),.347f);
            s.grid(9,4,Leaf,[&](float u,float v){
                V d=unit(cross(aim,Y));
                return Point(tip+u*aim+d*((2*v-1)*sn(pi*u)*.092f)+Y*sn(pi*u)*.109f,indigo,u,v);
            });
        }
        for(int i=0;i<14;i++){
            float a=tau*(i+.02f)/14;
            V d=orient(a,r(-.51f,.22f),r(.679f,1.14f));
            V side=unit(cross(d,Y));
            s.grid(13,4,Leaf,[&](float u,float v){
                float w=sn(pi*u)*.139f;
                return Point(tip+d*u+side*((2*v-1)*w)+Y*((.271f+.029f*sn(i+9*s.t))*sn(pi*u)),indigo,u*2,v);
            });
        }
    }
    for(int i=0;i<484;i++){
        float x=r(-3.23f,4.39f),z=r(-2.69f,1.373f),f=frac(r()-3.05f*s.t);
        V a={x+1.011f*f,f*4-.44f,z};
        s.stick(a,a+V(-.024f,-.128f,.002f),.00207f,wax,Rain,4);
    }
    s.grid(15,9,Puddle,[&](float u,float v){return Point({- .7f+1.17f*u,.005f,-1.27f+2.451f*v},indigo,u,v);});
}
void crown(Stage&s){
    float t=s.t,age=(t-.478f)*5.96f;
    if(age<0||age>1.39f)return;
    float height=pos(4.74f*age-5.08f*age*age);
    float scale=S(0,.077f,age)*S(.982f,.528f,age);
    V base={-.052f,.008f,.319f};
    auto arc=[&](float a,float q){
        float spike=.274f+.117f*cs(7*a+.6f)+.068f*sn(15*a+1);
        float tower=.783f*pos(-sn(a))*pos(-sn(a))*(.591f+.414f*cs(7*a));
        float radius=.058f+.195f*age+(.208f+.029f*sn(a*21))*q*q*scale+.11f*age*pos(-sn(a));
        V p=base+orient(a,height*(spike+tower)*q,radius);
        p.x-=.129f*height*q;
        return p;
    };
    if(scale>0){
        // Puncture the thinning sheet in material coordinates. Each small
        // opening shares the profile of the jet, even as the crown falls.
        int first=int(s.tri.size());
        s.grid(204,33,Crown,[&](float u,float v){return Point(arc(u*tau,v),wax,u*7.4f,v*1.73f);},true);
        float rip=S(.076f,.379f,age);
        auto cuts=s.tri.begin()+first;
        s.tri.erase(remove_if(cuts,s.tri.end(),[&](Tri tr){
            Vertex p=s.verts[tr.a];
            float u=p.u*21.f/7.4f,v=p.v/1.73f;
            int j=int(u);
            float d=sq((frac(u)-.5f)*3.12f)+sq((v-.47f-.152f*randpm(j,11))*5.8f);
            return d<rip*(.212f+.765f*noise(j,42));
        }),s.tri.end());
        for(int i=0;i<52;i++){
            R r{2345+123*i};
            float a=4.7124f+r(-.962f,.911f);
            float f=age-r(.005f,.208f);
            if(f<=0)continue;
            V p=base+orient(a,r(3.57f,5.11f)*f-4.86f*f*f,.117f+r(.32f,1.07f)*f);
            if(p.y<.02f)continue;
            float w=r(.0058f,.0171f);
            orb(s,p,V(.8f,1.63f,1)*w,i%3?wax:sky,Rain,10,pose({},a,0,.56f+.47f*sn(24*t+i)));
        }
        cord(s,[&](float u){return arc(u*tau,1);},.009f*scale,.009f*scale,wax,Trim,184,5);
        for(int j=0;j<21;j++)cord(s,[&](float u){return arc(j*tau/21,u);},.011f*scale,.003f*scale,wax,Trim,12,5);
        for(int j=0;j<12;j++){
            float a=4.715f+randpm(j,3)*.536f;
            V d=unit(V(-.316f+.417f*randpm(j,8),.842f,.281f*randpm(j,11)));
            V start=arc(a,.62f);
            auto branch=[&](float u){return start+d*(.387f+.384f*noise(j,4))*height*u+Y*(.231f*sn(pi*u)*scale);};
            cord(s,branch,.017f*scale,.0034f*scale,wax,Trim,8);
            for(int q:{-1,1})cord(s,[&](float u){return branch(.647f+.237f*u)+V(q*.117f*u,.131f*sn(pi*u),.086f*u)*scale;},.008f*scale,.0027f*scale,ochre,Trim,6);
        }
    }
    for(int i=0;i<109;i++){
        R r{873+144*i};
        float f=age-r(0,.17f),a=r(0,tau),v=r(.676f,3.876f)+1.593f*pos(-sn(a));
        if(f<0)continue;
        V p=base+orient(a,v*f-4.881f*f*f,.091f+f*r(.53f,1.32f));
        p.x-=.161f*f;
        if(p.y<.022f)continue;
        float w=r(.006f,.019f);
        orb(s,p,{w,w*1.63f,w},i%3?wax:ochre,Rain,8,pose({},a,0,.36f*sn(23*t+i)));
    }
}
struct Dye{
    Stage&s;
    V key=unit(V(.67f,.831f,-.231f));
    const Canting& master;
    V both(Surface a){
        V c=a.c,n=a.n,p=a.p;
        int m=a.mat;
        float light=.49f+.51f*dot(n,key),vis=s.visibility(p,.012f);
        float u=a.u,v=a.v;
        float w=0,b=0;
        V pattern;
        if(m==Soga||m==Indigo||m==Vine||m==Crown||m==Leaf){
            pattern=master.read(u,v);
            float border=frac(u+v*.66f);
            w=pattern.x;
            b=pattern.y;
            if(m==Crown){
                float trail=abs(frac(3.2f*u+.736f*sn(2.4f*v+3.1f*u))-.5f);
                w=max(w,.89f*max(S(.24f,.091f,abs(border-.5f)),S(.099f,.038f,trail)));
                b=max(b,.616f*S(.112f,.036f,abs(trail-.27f)));
            }
            if(m==Leaf)w*=.51f;
            if(m==Vine)w*=.64f;
            if(m==Indigo||m==Soga||m==Vine){
                float z=abs(frac(v*1.24f+.53f*sn(u*pi)+.341f*u)-.5f);
                float pair=abs(z-.049f);
                float crest=S(.023f,.012f,pair);
                w=max(w,crest*.74f);
                b=max(b,S(.051f,.029f,z)*.84f);
            }
            if(s.control){w=0;b=0;}
            V base=m==Soga?rgb(0xd57c29):m==Crown?sky:m==Leaf?indigo:m==Vine?rgb(0x3c5966):rgb(0x103452);
            V next=m==Soga?tea:m==Crown?indigo:rgb(0xd17a32);
            c=mix(base,next,b);
            c=mix(c,wax,w);
        }else if(m==Rubber||m==Trouser||m==Trim||m==Cap){
            float a=u*45,b=v*45;
            float h=abs(frac(a+floorf(b)*.5f)-.5f);
            c=mix(c,wax,.61f*S(.21f,.11f,len(V(h,frac(b)-.5f)))*(!s.control));
        }else if(m==Stairs){
            float x=p.x*3.4f,y=p.z*3.4f;
            float h=sq(sn(x*4.16f))*sq(sn(y*4.16f));
            c=mix(brown,tea,.46f+.39f*sn(x+2.14f*y));
            if(!s.control)c=mix(c,ochre,.467f*S(.059f,.013f,abs(h-.28f)));
        }else if(m==Puddle){
            V q=p-V(-.063f,0,.281f);
            float f=len(q)*12.8f-s.t*15.63f;
            c=mix(indigo,sky,.44f+.22f*sn(v*11+3*u)+.081f*n2(p.x*5,p.z*36));
            if(s.t>.48f)c=mix(c,wax,S(.113f,.021f,abs(frac(f)-.5f))*S(.312f,.086f,abs(len(q)-2.376f*(s.t-.476f))));
        }else if(m==Sky)return mix(rgb(0xba9264),wax,S(.064f,3.19f,p.y))*(.967f+.056f*n2(p.x*4,p.y*4));
        else if(m==Rain)return c;
        float fibre=.038f*sn(204*u)*sn(196*v)+.049f*n2(51*u,48*v)+.027f*n2(136*u,139*v);
        V res=c*(.543f+.321f*light+.19f*vis+fibre);
        res+=V(14,10,20)*(1-light);
        if(m==Crown)res+=wax*(.146f*(!s.control));
        if(m==Skin)res+=V(29,12,6);
        if(m==Soga)res+=V(18,9,0);
        if(m==Skin||m==Indigo||m==Soga)res*=1.04f;
        if(m==Bank||m==Leaf||m==Twig)res=mix(res,rgb(0xaa8264),.287f);
        if(p.z<-.741f)res=mix(res,rgb(0x997c5e),.247f);
        if(m!=Puddle&&m!=Stairs&&m!=Bank&&m!=Leaf)res*=1-.23f*S(.189f,.015f,dot(n,a.view));
        return res;
    }
};
void run(Stage&s){
    float t=s.t;
    static Canting waxPot;
    float u=S(.063f,.492f,t);
    V focus=mix(V(.798f,1.086f,.117f),V(-.137f,.742f,.17f),u)+Y*(.161f*g(t,.39f,.091f))+X*(-.151f*S(.606f,.961f,t));
    V eye=focus+V(-.473f+.81f*t,.314f-.589f*sn(t*pi),4.161f-.643f*u);
    s.cam=View(s.W,s.H,eye,focus,.992f+.026f*u);
    Dye dye{s,unit(V(.641f,.819f,.312f)),waxPot};
    s.shadows(1146,dye.key*14,focus,2.926f);
    bazaar(s);crown(s);
    for(int j=0;j<3;j++)Walker(s,false,j==0?-.816f:.137f+.383f*j,-.934f-.121f*j,.932f,j*3-5).run();
    Walker(s,false,0,-.053f,1,-3,true).run();
    Walker(s,true,0,.267f,.751f,4).run();
    s.develop([&](Surface a,int,int){return dye.both(a);});
}
}
