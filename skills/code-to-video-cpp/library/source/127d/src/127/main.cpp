#include "studio.hpp"

// A pink lacquer bird, water and set. Every surface uses the same colour ramp.
enum Surface {Plume=1,Contour,Wing,Neck,Crown,Beak,Tip,Leg,Pupil,Iris,Highlight,Drop,Plinth};
V rose(float t){
    t=clamp1(t);
    if(t<.47f)return mix(V(.217f,.002f,.084f),V(.93f,.122f,.428f),t/.47f);
    if(t<.73f)return mix(V(.93f,.122f,.428f),V(1,.531f,.733f),(t-.47f)/.26f);
    return mix(V(1,.531f,.733f),V(1,.971f,.98f),(t-.73f)/.27f);
}
struct Pose {
    float f,bend,drink,tilt,roll,blink;
    V hip,head,root;
    static constexpr int joints=144;
    array<V,joints+1> spine;
    Pose(float f):f(f) {
        bend=ramp(11,60,f)-ramp(81,122,f);
        drink=ramp(52,62,f)-ramp(80,90,f);
        float reach=4*bend*(1-bend);
        float swallow=.095f*gauss((f-122)/7);
        roll=-.076f-.174f*bend+.036f*sinf(f*.055f);
        hip=V(-.59f-.043f*bend,1.578f-.053f*bend+.016f*sinf(.085f*f),0);
        root=body({.457f,-.018f,0});
        V rest(.46f,3.156f+.029f*sinf(f*.079f)+swallow,0);
        V low(1.31f,.627f-.131f*drink+.017f*sinf(f*.39f)*drink,0);
        // Blend the tangent and length of each small vertebra. Interpolating
        // Cartesian control points directly would shorten the neck mid-gesture.
        auto raised=[&](float t){return bez(root,root+V(1.63f,.317f),rest+V(-1.49f,-.233f),rest,t);};
        auto dipped=[&](float t){return bez(root,root+V(1.018f,.39f),low+V(-.075f,1.31f),low,t);};
        spine[0]=root;
        for(int i=1;i<=joints;i++){
            float a=float(i-1)/joints,b=float(i)/joints;
            V p=raised(b)-raised(a),q=dipped(b)-dipped(a);
            float angle=(1-bend)*atan2f(p.y,p.x)+bend*atan2f(q.y,q.x);
            spine[i]=spine[i-1]+V(cosf(angle),sinf(angle))*((1-bend)*len(p)+bend*len(q));
        }
        head=spine[joints];
        tilt=-.071f-.626f*bend+.17f*reach+.027f*sinf(f*.175f)+swallow*3;
        blink=1-.98f*(gauss((f-12)/1.65f)+gauss((f-72)/2.3f)+gauss((f-129)/1.6f));
    }
    V body(V a)const{return hip+rz(a,roll);}
    V skull(V p)const{return head+rz(p,tilt);}
    V tip()const{return skull({.486f,-.337f,0});}
    V neck(float v)const{
        float k=clamp1(v)*joints;int i=min(joints-1,int(k));return mix(spine[i],spine[i+1],k-i);
    }
};
struct Flamingo {
    Stage& s;Pose pose;
    void shape(V c,V radii,float angle,int mat){
        s.patch(64,32,mat,[&](float u,float v){
            float phi=(v-.5f)*(pi-.001f);
            return c+rz(radii*(ring(turn*u)*cosf(phi)+V(0,sinf(phi),0)),angle);
        });
    }
    void bar(V a,V b,float r1,float r2,int mat){
        V axis=unit(b-a),perp=unit(cross(axis,V(0,0,1))),lat=unit(cross(axis,perp));
        s.patch(24,6,mat,[&](float u,float v){
            return mix(a,b,v)+(perp*cosf(turn*u)+lat*sinf(turn*u))*((1-v)*r1+r2*v);
        });
    }
    void legs(){
        V p=pose.hip;
        V a=pose.body({-.067f,-.25f,.09f}),foot(-.56f,-.04f,.09f);
        V hock(-.628f-.115f*pose.bend,.662f,.09f);
        bar(foot,hock,.029f,.023f,Leg);bar(hock,a,.024f,.045f,Leg);
        s.ball(hock,{.037f,.057f,.035f},Leg);
        // The other hock folds backwards. The long shank comes back under the breast.
        float flex=pose.bend;
        V knee=pose.body({-.112f,-.265f,-.125f});
        float a1=3.84f+.32f*flex+.046f*sinf(.063f*pose.f);
        V hinge=knee+V(.604f*cosf(a1),.604f*sinf(a1),0);
        float a2=.114f+.284f*flex+.091f*sinf(.075f*pose.f);
        V toe=hinge+V(.717f*cosf(a2),.717f*sinf(a2),0);
        bar(knee,hinge,.045f,.027f,Leg);bar(hinge,toe,.029f,.024f,Leg);
        s.ball(hinge,{.038f,.044f,.039f},Leg);s.ball(toe,.037f,Leg);
        for(int i=-1;i<=1;i++){
            V d=toe+V(.168f-.039f*abs(i),.101f+.079f*flex,.074f*i);
            bar(toe,d,.022f,.012f,Leg);s.ball(d,.012f,Leg,18,10);
        }
    }
    void feathers(){
        V c=pose.hip;float a=pose.roll;
        shape(c,V(.82f,.424f,.453f),a,Plume);
        for(float side:{-1.f,1.f}){
            shape(pose.body({-.18f,.06f,side*.283f}),V(.66f,.295f,.22f),a+.132f,Contour);
            for(int j=0;j<5;j++){
                float v=j/4.f;
                float stretch=1+.014f*sinf(pose.f*.09f-j*.35f)+.036f*gauss((pose.f-99-j*2)/11);
                float x=-.37f-.128f*v;
                V ctr=pose.body(V(x,.255f-.407f*v,side*(.286f+.157f*sinf(v*pi))));
                float angle=a+.039f+.216f*v-.134f*gauss((pose.f-106-j*2)/7);
                float l=(.536f+.112f*v)*stretch;
                s.patch(52,44,Wing,[&](float u,float t){
                    float e=cosf((t-.5f)*(pi-.001f));
                    float w=(.61f+.312f*t)*e;
                    float X=sinf((t-.5f)*(pi-.001f))*l;
                    float y=w*.125f*cosf(turn*u)-.055f*sq(1-t);
                    float z=w*.119f*sinf(turn*u)-side*(.132f*sq(1-t)+.007f*sq(t));
                    return ctr+rz(V(X,y,z),angle);
                });
            }
            shape(pose.body({-.075f,.064f,side*.437f}),V(.447f,.254f,.14f),a+.143f,Contour);
        }
    }
    void neck(){
        s.patch(64,144,Neck,[&](float u,float v){
            V p=pose.neck(v),d=unit(pose.neck(v+.001f)-pose.neck(v-.001f));
            float r=.088f+.175f*gauss(v/.188f)+.009f*gauss((v-1)/.112f)+.011f*gauss((v-.64f)/.19f);
            V b=V(-d.y,d.x,0);
            return p+(b*cosf(turn*u)+V(0,0,sinf(turn*u)))*r;
        });
    }
    void face(){
        V p=pose.head;float a=pose.tilt;
        shape(p,{.245f,.209f,.193f},a,Crown);
        for(float side:{-1.f,1.f}){
            V eye=pose.skull({.076f,.047f,.174f*side});
            shape(eye,V(.055f,.054f*pose.blink,.018f),a,Iris);
            if(pose.blink>.13f){
                shape(eye+V(.006f,0,.013f*side),V(.034f,.035f*pose.blink,.014f),a,Pupil);
                s.ball(eye+V(-.004f,.011f*pose.blink,.026f*side),V(.009f,.009f*pose.blink,.006f),Highlight,18,12);
            }
        }
        Profile bill={{.149f,-.053f,.109f},{.229f,-.044f,.114f},{.344f,-.061f,.093f},{.434f,-.138f,.077f},
                      {.472f,-.232f,.058f},{.49f,-.311f,.037f},{.486f,-.337f,.001f}};
        for(int assembly=0;assembly<2;assembly++){
            s.patch(52,56,assembly?Tip:Beak,[&](float u,float v){
                float k=assembly?.434f+.566f*v:.435f*v;
                V x=bill(k),d=bill(k+.001f)-bill(k-.001f);
                V normal=unit(V(-d.y,d.x,0));
                return pose.skull(V(x.x,x.y,0)+x.z*(normal*cosf(turn*u)+V(0,0,sinf(turn*u))));
            });
        }
    }
    void drip(){
        float f=pose.f;
        if(f>86&&f<103){
            V a=Pose(94).tip();
            V p=pose.tip();
            float t=clamp1((f-94)/9.f);
            float size=.042f*ramp(86,94,f);
            V centre=f<94?p:a-V(0,(a.y+.026f)*t*t,0);
            s.ball(centre-V(0,.028f,0),V(size,size*1.31f,size),Drop);
        }
    }
    void model(){legs();feathers();neck();face();drip();}
};
struct Studio {
    Pose pose;
    const Stage &key,&mirror;
    V tip,drop;
    float shade(V p,bool soften=false) const {
        Vertex b=key.project(p,V());
        if(b.x<8||b.y<8||b.x>key.w-9||b.y>key.h-9)return 0;
        float s=0,wt=0;
        int x0=roundf(b.x),y0=roundf(b.y);
        if(soften){
            for(int j=-5;j<=5;j+=2)for(int i=-5;i<=5;i+=2){
                float sx=x0+i-b.x,sy=y0+j-b.y;
                float w=clamp1(1-(sx*sx+sy*sy)/41);
                float d=key.buf[(y0+j)*key.w+x0+i].inv;
                s+=w*(d>b.inv+.02f*sq(b.inv)); wt+=w;
            }
            return s/wt;
        }
        for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){
            float h=key.buf[(y0+j)*key.w+x0+i].inv;
            float w=(1.55f-fabsf(x0+i-b.x))*(1.55f-fabsf(y0+j-b.y));
            wt+=w;s+=w*(h>b.inv+.028f*sq(b.inv));
        }
        return s/wt;
    }
    V colour(int mat,V p,V n,V e)const{
        if(mat!=Plinth&&p.y<0){
            V q=p-e*(p.y/e.y);
            return water(q,shade(q));
        }
        float unlit=shade(p,mat==Plinth);
        float incidence=dot(n,unit(key.cam.eye-p));
        float keylight=clamp1(.25f+.75f*incidence)*(1-.89f*unlit);
        float rim=sq(1-clamp1(dot(e,n)));
        float t=.288f+.314f*keylight+.14f*(n.y*.5f+.5f)+.071f*rim;
        if(mat==Neck||mat==Plume||mat==Contour||mat==Wing){
            V local=rz(p-pose.hip,-pose.roll);
            float depth=gauss((fabsf(local.z)-.385f)/.148f);
            t-=.061f*depth*gauss((local.y+.087f)/.32f)*gauss((local.x+.18f)/.881f);
            if(mat==Neck){
                V smoothN=unit(V(local.x/.81f,local.y/.435f,local.z/.46f));
                float tone=.292f+.314f*clamp1(.25f+.75f*dot(rz(smoothN,pose.roll),unit(key.cam.eye-p)))+.14f*(smoothN.y*.5f+.5f);
                t+=(tone-t)*.74f*ramp(.846f,.536f,local.x);
            }
        }
        if(mat==Wing)t-=.045f;
        if(mat==Contour)t+=.016f;
        if(mat==Leg)t-=.147f;
        if(mat==Iris)t=.865f;
        if(mat==Pupil)t=.02f;
        if(mat==Tip)t=.08f+.151f*keylight;
        if(mat==Beak)t=.617f+.186f*keylight;
        if(mat==Highlight)return rose(1);
        if(mat==Plinth)t+=.048f;
        V refl=n*(2*dot(e,n))-e;
        float glint=gauss((refl.x+.63f)/.24f)*gauss((refl.y-.428f)/.463f)*ramp(.1f,.53f,refl.z);
        if(mat==Drop)t=.31f+.64f*rim+.84f*glint+.55f*clamp1(-n.y);
        else t+=(mat==Tip||mat==Beak?.47f:.177f)*glint;
        return rose(t);
    }
    float wave(float distance,float time,float speed)const{
        float x=time-distance/speed;
        if(x<0||x>46)return 0;
        return sinf(x*1.063f)*(ramp(0,4,x)-ramp(5,46,x))*expf(-1.5f*distance);
    }
    V water(V p,float shadow)const{
        float f=pose.f;
        V a=p-tip,b=p-drop;
        float dist=len(a),last=len(b);
        float wobble=wave(dist,f-55,.044f)+.62f*wave(dist,f-84,.041f);
        float ring=wave(last,f-103,.045f);
        V tilt=a*(wobble*.173f/(.07f+dist))+b*(ring*.206f/(.06f+last));
        V centre=p+V(tilt.x,0,tilt.z)*.825f;
        Vertex proj=mirror.project(centre,V());
        int x=floorf(proj.x),y=floorf(proj.y);
        float ink=0;
        if(x>=1&&x+1<mirror.w&&y>=1&&y+1<mirror.h){
            auto hit=[&](int i,int j){return mirror.buf[j*mirror.w+i].inv!=0?1.f:0.f;};
            float u=proj.x-x,v=proj.y-y;
            ink=(1-v)*((1-u)*hit(x,y)+u*hit(x+1,y))+v*((1-u)*hit(x,y+1)+u*hit(x+1,y+1));
        }
        float h=.811f+.029f*p.z-.124f*shadow-.129f*ink;
        float q=tilt.z+tilt.x*.23f;
        h+=1.323f*q+.102f*gauss((q-.08f)/.031f);
        float d=sqrtf(sq(p.x+.56f)+sq(p.z-.09f));
        h+=.12f*gauss((d-.112f)/.027f)-.096f*gauss(d/.083f);
        return rose(h);
    }
    V background(V eye,V dir)const{
        if(dir.y>=-.0001f)return rose(.721f+.063f*ramp(-.35f,.36f,dir.x+.46f*dir.y));
        V p=eye-dir*(eye.y/dir.y);
        float r=dot(p,p);
        if(r<sq(2.503f))return water(p,shade(p,true));
        V floor=eye-dir*((eye.y+.238f)/dir.y);
        float z=floor.z;
        float corner=ramp(-4,-.8f,z);
        float t=.721f+.119f*corner-.155f*shade(floor,true);
        float dist=sqrtf(sq(floor.x)+sq(floor.z));
        t-=.102f*gauss((dist-2.5f)/.12f);
        t-=.128f*ramp(2.69f,2.5f,sqrtf(sq(floor.x-.14f)+sq(floor.z+.109f)));
        t+=.029f*clamp1(floor.x*.39f+.3f)*corner;
        float shift=dir.x+.46f*dir.y;
        t+=.063f*ramp(-.35f,.36f,shift)*(1-corner);
        return rose(t);
    }
};
void print(int w,int h,float f){
    Pose pose(f);
    float yaw=.215f-.296f*f/143;
    float focus=powf(pose.bend,1.62f);V centre(-.114f+.154f*pose.bend,1.191f-.545f*focus,0);
    V eye=centre+ry(V(0,2.14f+.68f*pose.bend,12),yaw);
    float width=9.f-1.71f*focus;
    V mirrorAxis(1,-1,1);
    Camera camera(eye,centre,width);
    Camera reflected(eye*mirrorAxis,centre*mirrorAxis,width);
    Camera source(V(-8,15.5f,7.3f),V(0,1,0),6.1f);
    Stage key(1440,1440,source),mirror(w*2,h*2,reflected),main(2*w,2*h,camera);
    Flamingo{key,pose}.model();
    Flamingo{mirror,pose}.model();
    Flamingo{main,pose}.model();
    Profile section={{2.474f,.001f},{2.484f,.029f},{2.512f,.047f},{2.544f,.033f},
                     {2.555f,-.03f},{2.555f,-.194f},{2.519f,-.24f},{2.455f,-.24f}};
    main.patch(312,40,Plinth,[&](float u,float v){V a=section(v);return ring(turn*u)*a.x+V(0,a.y,0);});
    V tip=Pose(66).tip(),drop=Pose(94).tip();tip.y=drop.y=0;
    Studio setup{pose,key,mirror,tip,drop};
    main.develop(2,[&](int m,V p,V n,V e){return setup.colour(m,p,n,e);},
        [&](V a,V d){return setup.background(a,d);});
}
int main(int argc,char** argv){
    if(argc!=6)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),count=atoi(argv[5]);
    for(int i=0;i<count;i++)print(w,h,float(first+i));
}
