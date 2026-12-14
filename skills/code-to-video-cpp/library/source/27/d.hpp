#pragma once
#include "figure.hpp"
#include "paint.hpp"
namespace azure{
using namespace art;
enum {Skin=1,Hair,Eye,Cap,Costume,Stripe,Glass,Rim,Drop,White,Wake,
      Column=100,Cornice,Interior,Deck,Wall,Bottom,Chair,Towel,Flower};
const V ultramarine=rgb(0x1438bc),aubergine=rgb(0x461667),wine=rgb(0xb32a55),red=rgb(0xff331b),violet=rgb(0x51209e),
        orange=rgb(0xff7613),yellow=rgb(0xffcf16),lime=rgb(0xb5e707),viridian=rgb(0x00905f),teal=rgb(0x00bfab),
        cobalt=rgb(0x15358e),skin=rgb(0xff8541),bone=rgb(0xffefc7),midnight=rgb(0x171745);
float glide(float t){
    constexpr float k[][3]={{0,2.47f,-5.42f},{.221f,1.191f,-5.07f},{.31f,.756f,-3.81f},{.439f,.432f,-.868f},{.544f,.394f,0},{.567f,.398f,.56f},{.668f,.889f,7.33f},{.758f,1.636f,8.26f},{1,3.37f,5.916f}};
    int i=0;while(i<7&&k[i+1][0]<t)i++;
    auto a=k[i],b=k[i+1];float x=(b[0]-a[0])*.3333333f;
    return cubic(a[1],a[1]+x*a[2],b[1]-x*b[2],b[1],lin(a[0],b[0],t));
}
struct Lap {
    float t,turn,curl,push,breath;
    Frame body,face;
    Lap(float t):t(t){
        turn=S(.247f,.574f,t);curl=window(.222f,.389f,.546f,.683f,t);
        push=S(.564f,.682f,t);
        breath=window(.132f,.228f,.397f,.535f,t);
        float phi=pi*turn,tilt=.067f+.473f*curl-.145f*push+.079f*S(.711f,.94f,t);
        V d(-cs(phi),0,sn(phi)),side(sn(phi),0,cs(phi));
        V hip={glide(t),-.105f-.27f*curl-.075f*push+.043f*sn(27*t),-.143f+.183f*turn-.164f*curl};
        body={hip,side,d*cs(tilt)+Y*sn(tilt),d*sn(tilt)-Y*cs(tilt)};
        V shoulder=body(0,.485f,.011f);
        V head=shoulder+body.dir({0,.19f,-.033f-.07f*breath});
        face=body.child(pose({0,.675f,-.025f-.083f*breath},-.324f*breath,-.193f-.825f*breath,.049f*sn(28*t)));
        face.p=head;
    }
    V handPlace(int k){
        float h=(k==1?.268f:.381f),release=k==1?.454f:.511f;
        V sh=body(.157f*k,.484f,0);
        float pressure=window(.182f,.228f,h,release,t);
        V full=body(.043f*k,1.056f,.006f+.023f*sn(27*t));
        V hold={.112f,.037f,-.127f+.179f*k};
        float sweep=sn(pi*lin(h,release,t));
        V wrist=mix(full,hold,pressure)+V(.086f,.084f,.162f)*sweep;
        wrist+=body.x*(k*.124f*sn(pi*push));
        wrist+=body.x*(k*.387f*S(.86f,1.11f,t));
        V d=wrist-sh;return sh+unit(d)*min(.581f,len(d));
    }
    Frame foot(int k)const{
        V a=body(.101f*k,0,0);
        float kick=sn(t*64+1.1f)*k;
        float tuck=S(.227f,.416f,t),flip=S(.418f,.531f,t);
        V reach=body(.093f*k,-.833f,.062f*kick);
        V transient=body(.129f*k,-.44f,-.14f);
        transient.y=-.324f+.073f*k;
        V hold={.066f,-.237f-.079f*k,.032f-.147f*k};
        V b=mix(mix(reach,transient,tuck),hold,flip);
        b=mix(b,reach,S(.66f,.731f,t));
        b.y+=.078f*kick*S(.693f,.772f,t);
        V f=unit(body.y+Y*.0001f);
        b=a+unit(b-a)*min(.854f,len(b-a));
        float flat=window(.361f,.526f,.647f,.753f,t);
        V dx=unit(mix(body.x,-Z,flat)),dy=unit(mix(body.y,X,flat));
        Frame ax=axes({},dx,dy);
        float flex=(1.339f+.112f*kick)*(1-flat);
        ax=ax.child(pose({},0,flex));
        ax.p=b-ax.y*.067f;
        return ax;
    }
};
struct Swimmer{
    Stage&s;Lap a;
    Swimmer(Stage&s):s(s),a(s.t){}
    void clothing(){
        auto contour=[&](float theta,float u,float gap=0.f){
            float r=knots(u,{.118f,.18f,.167f,.148f,.129f,.137f,.155f,.172f,.194f,.171f,.069f});
            float depth=knots(u,{.087f,.142f,.143f,.127f,.107f,.125f,.141f,.143f,.131f,.103f,.06f});
            return a.body((r+gap)*sn(theta),-.091f+.638f*u,(depth+gap)*cs(theta)-.017f*sn(tau*u));
        };
        s.grid(52,25,Costume,[&](float u,float v){return Point(contour(tau*u,v),lime,u,v);},true);
        for(int k:{-1,1})s.grid(5,19,Stripe,[&](float u,float v){
            float theta=k*(1.46f+.243f*u+.303f*sn(6*v));
            return Point(contour(theta,v,.006f),yellow,u,v);
        });
        for(int k:{-1,1})s.grid(6,28,Rim,[&](float u,float v){
            float theta=pi+k*(.91f-.423f*sn(5*v)+.117f*u);
            return Point(contour(theta,v,.006f),ultramarine,u,v);
        });
        V should=a.body(0,.49f,0);
        limb(s,should,a.face(0,-.079f,-.024f),a.body.x,.072f,.057f,.008f,skin,Skin);
        Face n;n.skin=skin;n.hair=midnight;n.blush=wine;n.grin=-.223f;n.open=.73f*a.breath;
        n.wide=.743f;n.sculpt(s,a.face);
        Local local(s,a.face);
        s.grid(42,22,Cap,[&](float u,float v){
            float theta=tau*u,lat=mix(-.588f+.787f*cs(theta),pi*.5f,v);
            return Point(V(.102f*sn(theta)*cs(lat),.153f*sn(lat),.137f*cs(theta)*cs(lat)-.005f),red,u,v);
        },true);
        cord(s,[&](float u){float q=tau*u;return V(.097f*sn(q),.004f-.039f*sq(.5f-.5f*cs(q)),.113f*cs(q));},.008f,.009f,midnight,Rim,36);
        for(int k:{-1,1}){
            orb(s,{k*.041f,0,.095f},{.046f,.032f,.026f},midnight,Rim,18,pose({},k*.242f));
            orb(s,{k*.043f,0,.108f},{.035f,.023f,.022f},teal,Glass,18,pose({},k*.242f));
            cord(s,[&](float u){
                float phi=-.913f+u*1.996f;
                return V(k*(.094f*cs(phi)+.006f),.158f*sn(phi),.017f-.04f*sn(phi));
            },.011f,.009f,bone,Stripe,14);
        }
        orb(s,{0,-.009f,-.141f},{.038f,.028f,.017f},yellow,Stripe,12);
    }
    void stroke(int k){
        V sh=a.body(k*.167f,.476f,.021f);
        V wrist=a.handPlace(k);
        float stretch=a.turn;
        V pole=a.body.x*k-a.body.z*.182f;
        V elbow=ik(sh,wrist,pole,.304f,.281f);
        limb(s,sh,elbow,a.body.z,.071f,.042f,.01f,skin,Skin,20);
        limb(s,elbow,wrist,a.body.z,.042f,.026f,.011f,skin,Skin,18);
        orb(s,sh,gray(.073f),skin,Skin);
        orb(s,elbow,gray(.043f),skin,Skin);
        V dir=unit(wrist-elbow);
        if(wrist.x<.198f)dir=unit(mix(dir,-X,S(.198f,.128f,wrist.x)));
        hand(s,axes(wrist,a.body.x,dir),skin,Skin,.181f,k,.119f);
        V hip=a.body(.094f*k,0,0);
        Frame foot=a.foot(k);
        V ankle=foot(0,.067f,0);
        V knee=ik(hip,ankle,a.body.z+.267f*a.body.x*k,.433f,.433f);
        orbital(hip,.102f);
        limb(s,hip,knee,a.body.x,.093f,.056f,.018f,skin,Skin,21);
        limb(s,knee,ankle,a.body.x,.057f,.033f,.024f,skin,Skin,18);
        orbital(knee,.061f);
        barefoot(s,foot,k,skin,Skin);
    }
    void orbital(V p,float r){orb(s,p,gray(r),skin,Skin);}
    void run(){clothing();stroke(-1);stroke(1);}
};
void lido(Stage&s){
    for(int i=-1;i<12;i++){
        float x=i*.751f,z=-1.013f;
        V facade=i%2?rgb(0xfc5224):red;
        box(s,{x,.363f,z},{.061f,.398f,.092f},facade,Column);
        box(s,{x,.67f,z},{.091f,.053f,.104f},orange,Cornice);
        box(s,{x,.06f,z},{.094f,.051f,.097f},yellow,Cornice);
        s.grid(23,4,Column,[&](float u,float v){
            float k=pi*u,r=.316f+v*.123f;
            return Point({x+.3755f+r*cs(k),.67f+r*sn(k),z+.091f+.011f*sn(pi*v)},facade,u,v);
        });
        s.grid(22,2,Cornice,[&](float u,float v){
            float k=pi*u,r=.318f;
            return Point({x+.3755f+r*cs(k),.67f+r*sn(k),z+(v-.5f)*.18f},wine,u,v);
        });
        box(s,{x+.375f,1.154f,z},{.376f,.08f,.13f},red,Column);
        box(s,{x+.375f,1.235f,z},{.376f,.021f,.181f},yellow,Cornice);
        box(s,{x+.375f,.696f,z-.73f},{.38f,.719f,.094f},i%2?viridian:violet,Interior);
        box(s,{x+.375f,.383f,z-.629f},{.204f,.337f,.025f},midnight,Interior);
        s.grid(10,3,Towel,[&](float u,float v){
            return Point({x+.375f+.342f*(u-.5f),.449f-v*.329f,z-.524f+.038f*sn(8*u+9*s.t)*v},i%2?teal:orange,u,v);
        });
    }
    box(s,{3.1f,.012f,-1.381f},{4.29f,.046f,.586f},rgb(0xffbd43),Deck);
    // Crop the long return in short strips. Its far end crosses the near
    // plane during the camera roll, while the centre is still in frame.
    s.grid(10,44,Deck,[](float u,float v){
        return Point({-2.015f+2.f*u,.019f,8.72f*v-4.36f},orange,2*u,8.72f*v);
    });
    s.grid(2,44,Wall,[](float u,float v){
        return Point({-.098f+.092f*u,.045f,8.72f*v-4.36f},bone,.092f*u,8.72f*v);
    });
    for(float x:{-.098f,-.006f})s.grid(9,44,Wall,[x](float u,float v){
        return Point({x,.045f-.832f*(1-u),8.72f*v-4.36f},bone,.832f*u,8.72f*v);
    });
    for(int i=-5;i<=11;i++){
        V p={-.178f,.039f,i*.321f};
        box(s,p,{.136f,.016f,.147f},i%3==0?red:bone,Deck);
    }
}
void spume(Stage&s){
    float t=s.t;
    for(int i=0;i<384;i++){
        R r{3834+61*i};
        bool kick=i<218;
        float time=kick?r(.598f,.712f):r(.187f,.322f),age=5.96f*(t-time);
        if(age<0||age>.592f)continue;
        float v=r(.21f,2.36f);
        V p={r(.029f,.208f),-.014f,r(-.312f,.317f)};
        p+=V(r(.038f,1.036f)*age,v*age-4.91f*sq(age),r(-.917f,.926f)*age);
        if(p.y<-.011f)continue;
        float w=r(.0034f,.0173f);
        orb(s,p,{w,w*1.69f,w},i%3?bone:teal,Drop,7,pose({},0,0,.22f-v+age*7));
    }
}
struct Lagoon{
    Stage&s;
    Lap lap;
    vector<V> mirror;
    vector<int> kind;
    // An unprinted strip of water around the turning figure. Measure it
    // from the posed geometry rather than guessing where the elbows went.
    vector<float> banks;
    int tw=0,th=0;
    float fold=0;
    void reserve(){
        if(s.control)return;
        fold=window(.146f,.253f,.664f,.795f,s.t);
        if(fold<=0)return;
        tw=(s.W+3)/4+2;th=(s.H+3)/4+2;
        banks.assign(tw*th,1000.f);
        for(int y=0;y<s.H;y+=2)for(int x=0;x<s.W;x+=2){
            int k=s.hits[y*s.W+x].t;
            if(k>=0&&s.tri[k].mat<=Rim)banks[(y/4+1)*tw+x/4+1]=0;
        }
        for(int side:{1,-1})for(int j=1;j<th-1;j++)for(int l=1;l<tw-1;l++){
            int i=side==1?j*tw+l:(th-1-j)*tw+(tw-1-l);
            int p=i-side*tw;
            banks[i]=min(banks[i],min(1+min(banks[i-side],banks[p]),1.4142f+min(banks[p-1],banks[p+1])));
        }
    }
    float margin(float x,float y,float px){
        if(fold<=0)return 0;
        float a=x*.25f+.625f,b=y*.25f+.625f;int i=int(b)*tw+int(a);
        float d=mix(mix(banks[i],banks[i+1],frac(a)),mix(banks[i+tw],banks[i+tw+1],frac(a)),frac(b))*4/px;
        return fold*S(123.f,21.f,d);
    }
    V sun=unit(V(-.83f,1,.46f));
    V pigment(Surface a){
        V p=a.p,n=a.n,v=a.view,c=a.c;
        int m=a.mat;
        float shade=dot(sun,n),edge=dot(v,n);
        float q=.54f+.46f*shade;
        if(s.control)return c*(.57f+q*.55f)+bone*(.047f*q);
        float tooth=.011f*sn(131*a.u+7*a.v)+.014f*sn(67*a.v+17*a.u)+.026f*n2(a.u*31,a.v*28);
        float u=a.u*4+.25f*sn(a.v*11)+tooth;
        float k=q+tooth+.045f*cs(a.v*23+u*7);
        V tint=c;
        switch(m){
            case Skin:
                tint=k<.252f?violet:k<.437f?wine:k<.694f?red:k<.872f?skin:rgb(0xffb428);
                if(edge<.18f+tooth)tint=midnight;
                break;
            case Costume:
                tint=k<.26f?ultramarine:k<.461f?viridian:k<.711f?rgb(0x88d300):lime;
                if(edge<.116f+tooth)tint=aubergine;
                break;
            case Cap:tint=k<.387f?wine:k<.827f?red:orange;break;
            case Column:tint=k<.284f?violet:k<.465f?wine:c;break;
            case Cornice:tint=k<.433f?aubergine:c;break;
            case Deck:tint=k<.329f?wine:c;break;
            case Interior:tint=k<.33f?violet:c;break;
            case Wall:tint=k<.481f?ultramarine:c;break;
            case Drop:return c;
            default:tint=k<.339f?mix(aubergine,c,.33f):c;break;
        }
        float dry=n2(a.u*4,a.v*23);
        if(abs(k-.449f)<.0121f&&dry>.07f&&(m==Skin||m==Cap||m==Costume))tint=bone;
        float strokes=n2(a.u*11,a.v*71);
        if(m==Deck||m==Wall){
            float a=floorf(6.5f*p.x+.12f*sn(5*p.z));
            float stripe=frac(3.71f*p.z+.31f*a+n2(9*p.x,8*p.z)*.08f);
            if(stripe<.061f)tint=mix(tint,wine,.54f);
            if(stripe>.81f)tint=mix(tint,orange,.23f);
            strokes=n2(p.x*8,p.z*81);
        }
        return tint*(.976f+.037f*dry+.047f*strokes);
    }
    V liquid(Surface a,float x,float y,V pigment){
        V p=a.p;
        float t=s.t,px=s.W/1024.f;
        V q=mix(s.cam.f.p,p,s.cam.f.p.y/(s.cam.f.p.y-p.y));
        float u=q.x,v=q.z;
        float hand=window(.152f,.237f,.343f,.517f,t),kick=window(.549f,.663f,.72f,.977f,t);
        float radius=sqrt(sq(u-.163f)+sq(v));
        float impact=hand*g(radius,(t-.191f)*4.82f,.329f)+kick*g(radius,(t-.611f)*5.99f,.276f);
        V shoulder=lap.body(0,.51f,0);
        float trail=abs(v-lap.body.p.z)-.232f-.134f*abs(u-shoulder.x);
        float curl=g(trail,0,.148f)*g(u,lap.body.p.x,.92f);
        float wake=impact+curl*.75f;
        float arch=sn(6.36f*u+2.7f*sn(5*v-8*t)+6*t);
        float wave=sn(14*v+1.2f*sn(9*u+6*t)+arch+.8f*cs(v*6-7*t)-3.3f*t);
        float chop=sn(radius*24-64*t)*impact+sn(27*trail-29*t+1.42f*arch)*curl;
        float brush=v*12.16f+.73f*sn(u*8.33f+2.18f*sn(5*v-t*6))+.43f*arch+.451f*chop;
        float fx=frac(brush),fy=floorf(brush);
        float thet=sn(10*u+fy*.43f+3.62f*t);
        float rake=cs(19*fx+u*9)+.51f*sn(13*u+81*fx);
        float width=.02f*rake+.031f*sn(13*u+fy)+.051f*n2(47*u,13*v);
        float off=(u<1.08f&&t<.517f)?1.f:.78f;
        float shift=(11*wave+4*arch+23*chop)*px*off;
        V reflected=sample(mirror,s.W,s.H,x+shift*.74f,y+shift);
        float flash=lum(reflected);
        bool archRed=reflected.x>reflected.y+53&&reflected.x>reflected.z+56;
        float shade=S(3.047f,3.25f,u-.421f*v);
        V bed=mix(cobalt,ultramarine,.5f+.36f*wave);
        if(s.control){
            V w=mix(bed,reflected,.453f+.12f*wave);
            if(a.mat==Bottom||a.mat==Wall)return w+V(44,62,57)*wake;
            return mix(pigment,w,.18f+.189f*sat(wake));
        }
        float quiet=margin(x,y,px);
        float band=wave+.27f*arch+.072f*sn(u*19+fy*2)+.025f*rake+.07f*n2(18*u,43*v);
        V tint=band<-.56f?cobalt:band<.23f?ultramarine:band<.963f?rgb(0x056fce):teal;
        if(archRed&&fx<.93f+.08f*thet+width)tint=reflected.y>87?orange:red;
        if(flash>196&&fx<.41f+width)tint=yellow;
        if(fx<.192f+width&&thet>.059f)tint=band<.16f?violet:teal;
        if(fx<.112f+width&&thet>.37f+width)tint=bone;
        if(archRed&&abs(fx-.573f)<.067f&&thet>.141f)tint=wine;
        tint=mix(tint,aubergine,shade*.529f);
        bool foam=(wake>.475f&&wave+chop>.275f&&fx>.57f+width)||(wake>.763f&&fx<.239f+width);
        if(foam)tint=wave<.09f?teal:bone;
        else if(wake>.467f&&wave<-.65f&&chop<-.392f)tint=midnight;
        if(quiet>0){
            V cold=band<-.49f?cobalt:band<.302f?ultramarine:band<.889f?rgb(0x0862af):rgb(0x007b9d);
            if(fx<.154f+width&&thet>.036f)cold=band<.17f?violet:teal;
            if(foam&&wave<.177f&&fx<.213f+width)cold=rgb(0x6ee1d8);
            if(archRed&&fx>.621f+width)cold=violet;
            tint=mix(tint,cold,quiet);
        }
        if(a.mat==Wall&&fold>0){
            // Let the submerged tile seams show through the reserve. A
            // short pressure shadow ties the soles to the vertical face.
            float end=window(.327f,.478f,.671f,.769f,t);
            float zJoint=abs(frac(3.1153f*p.z)-.5f);
            float yJoint=abs(frac(-p.y*4+.5f)-.5f);
            float seam=S(.021f,.006f,min(yJoint,zJoint));
            V glaze=mix(teal,rgb(0x174fc2),sat(-1.6f*p.y));
            glaze=mix(glaze,rgb(0x83e0c6),.73f*seam);
            float touch=0;
            for(int k:{-1,1})touch+=g(p.z,.032f-.147f*k,.058f)*g(p.y,-.297f-.079f*k,.143f);
            glaze=mix(glaze,midnight,sat(1.87f*touch)*window(.478f,.534f,.648f,.692f,t));
            tint=mix(tint,glaze,.813f*end);
        }
        if(a.mat!=Bottom&&a.mat!=Wall){
            float depth=sat(-p.y*3.236f);
            float wash=.065f+.134f*depth;
            if(archRed&&fx>.387f+width&&fx<.624f+width&&thet>.15f)wash=.642f;
            if(foam&&fx>.785f)wash=.779f;
            if(lap.t>.71f&&shade>.4f)wash+=.101f*shade;
            wash*=1-quiet*.849f;
            if(a.mat==Skin)pigment=mix(pigment,orange,quiet*.178f);
            tint=mix(pigment,tint,sat(wash));
        }
        return tint*(1+.031f*rake+.045f*n2(35*u,139*v+9*wave));
    }

    void drybrush(vector<V>&canvas){
        swap(s.color,canvas);
        scatter(s,[&](int i,int m,V A,V e,V f,float area,float px){
            if(m==Bottom||m==Drop||m==Glass||m==Eye)return;
            float r=m==Cap||m==Stripe?.69f:m>=100?1.4f:1.f;
            float count=area/(67.f*r*r);
            seeds(s,i,A,e,f,count,[&](int id,float k,V p,Hit h){
                int j=int(p.x)+int(p.y)*s.W;
                V base=s.color[j];
                if(kind[j]!=m)return;
                V tint=mix(base,chroma(base,1.41f),.82f);
                if(noise(id,31)>.81f)tint=mix(base,(m==Costume?teal:m==Deck?red:wine),.329f);
                if(noise(id,29)>.926f)tint=mix(base,yellow,.486f);
                V d=f;
                if(m==Deck||m==Wall||m==Stripe)d=e;
                float angle=atan2f(d.y,d.x)+.26f*randpm(id,17);
                Mark b={p,tint,angle,px*r*(11+7*randpm(id,8)),px*r*(2.97f+1.64f*randpm(id,3)),k*.42f,randpm(id,7)*.571f,15.f,id,m};
                filbert(s,b);
            });
        });
        swap(s.color,canvas);
    }
    void expose(){
        View lens=s.cam;
        s.cam.f.p.y*=-1;s.cam.f.x.y*=-1;s.cam.f.y.y*=-1;s.cam.f.z.y*=-1;
        s.raster<false>();mirror.assign(s.W*s.H,teal);
        for(int i=0;i<int(mirror.size());i++)if(s.hits[i].t>=0)mirror[i]=pigment(s.surface(s.hits[i]));
        s.cam=lens;
        Swimmer(s).run();spume(s);
        s.shadows(1048,lens.f.p*.1f+sun*15,lap.body.p,3.7f);s.raster<true>();
        s.grid(22,16,Bottom,[](float u,float v){return Point({8*u-.038f,-.743f,-3.19f+6.82f*v},ultramarine,u,v);});
        // A staggered lower course backs the hairline joins between tiles.
        s.grid(17,13,Bottom,[](float u,float v){return Point({8.2f*u-.138f,-.763f,-3.29f+7.02f*v},ultramarine,u,v);});
        s.raster<false>();
        reserve();
        kind.resize(s.W*s.H);
        vector<V> clr(s.W*s.H);
        for(int y=0;y<s.H;y++)for(int x=0;x<s.W;x++){
            int i=x+y*s.W;Hit h=s.hits[i];if(h.t<0){clr[i]=teal;continue;}
            Surface a=s.surface(h);kind[i]=a.mat==Wall&&a.p.y<-.004f?Bottom:a.mat;
            V c=a.mat==Bottom?ultramarine:pigment(a);
            if(a.p.y<-.004f&&(a.mat<100||a.mat==Bottom||a.mat==Wall))
                c=a.mat==Wall?mix(c,liquid(a,x,y,c),.911f):liquid(a,x,y,c);
            if(a.mat==Bottom&&s.visibility(a.p,.022f)<.57f)c=mix(c,aubergine,.39f);
            clr[i]=c;
        }

        if(!s.control)drybrush(clr);
        s.color.assign(s.w*s.h,{});
        for(int y=0;y<s.H;y++)for(int x=0;x<s.W;x++){
            int i=x+y*s.W;V c=clr[i];
            if(!s.control&&x>9&&y>9&&x<s.W-9&&y<s.H-9&&kind[i]!=Drop){
                float a=n2(.035f*x,.069f*y)+.29f*n2(.14f*x,.141f*y);
                if(kind[i]==Skin)a+=2.35f*fold;
                int r=clamp(int((1.71f+a)*s.W/1024.f),1,8);
                bool end=kind[i]!=kind[i-r]||kind[i]!=kind[i-r*s.W];
                bool start=kind[i]!=kind[i+r]||kind[i]!=kind[i+r*s.W];
                if((end||start)&&kind[i]!=Bottom){
                    c=end&&a>.066f?bone:midnight;
                }
            }
            s.color[x/s.ss+(y/s.ss)*s.w]+=c*(1.f/(s.ss*s.ss));
        }
    }
};
void run(Stage&s){
    float t=s.t;Lap lap(t);
    float zoom=window(.113f,.376f,.606f,.82f,t);
    V focus={max(.786f,lap.body.p.x+.294f*(lap.turn-.5f)),0,-.05f+.329f*window(.224f,.379f,.455f,.568f,t)};
    V eye=focus+V(.266f-.547f*sn(6.89f*t),1.84f+.608f*zoom,2.728f-.728f*zoom);
    V up=unit(V(.182f+.064f*sn(6*t),1,.07f));
    s.cam=View(s.W,s.H,eye,focus,1.025f+.043f*zoom,up);
    lido(s);
    Lagoon pool{s,lap};pool.expose();
}
}
