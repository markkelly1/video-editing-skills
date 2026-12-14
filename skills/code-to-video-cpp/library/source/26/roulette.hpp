#pragma once
#include "player.hpp"
namespace roulette {
const V sheet=rgb(0xfff1d4),navy=rgb(0x1b2f59),ink=rgb(0x0d162d),cobalt=rgb(0x246496),sky=rgb(0xc0d5df),haze=rgb(0xa8b5c5);
const V coral=rgb(0xe13827),gold=rgb(0xffb749),ebony=rgb(0x331729),sable=rgb(0x71322e),buff=rgb(0xffd688),skin=rgb(0xf6bb96);
constexpr int spokes=14;
constexpr float R=687,post=56,front=19;
struct Turn {
    float f,theta,hang,fly,stall,look,shock,settle;
    V hub;
    Turn(float f):f(f){
        float brake=clamp(f-51,0.f,12.f);
        float t=min(f,51.f)+brake-sq(brake)/24;
        theta=.79f-.01791f*t;
        stall=S(51,64,f);
        float dt=pos(f-56);
        hang=-.445f*sn(.123f*dt)*expf(-.013f*dt)*stall+.018f*sn(.12f*f);
        fly=S(5,79,f);
        shock=window(52,64,73,97,f);
        settle=S(103,143,f);
        look=S(67,99,f);
        hub=at(0);
    }
    V at(int i)const{float a=theta+tau*i/spokes;return V(sn(a),cs(a),0)*R;}
    Frame seat(int i)const{return pose(at(i),0,0,hang*(1-.09f*sn(i*7)));}
};
// Close-set brass knuckles on the rail are separate swept, bent fingers.
void hand(Stage&s,float f,V wrist,float d){
    V p=wrist+V(0,-1.5f,3.71f);
    s.egg(p,{5.29f,2.91f,4.98f},skin,FACE,16,9);
    for(int i=0;i<4;i++){
        float k=d*(i*2.27f-3.5f),curl=1-.4f*S(52,63,f);
        V base=p+V(k,1.1f,1);
        V tip=base+V(.39f*d,-6+.32f*i,4+curl);
        wire(s,base,base+V(.18f*d,1.13f,3),tip+V(0,3,1),tip,1.19f,skin,FACE,10,7);
        s.egg(tip,{1.19f,1.3f,1.02f},skin,FACE,8,5);
        s.egg(tip+V(0,.26f,.71f),{.84f,1.16f,.47f},coral,LIPS,9,6);
    }
    wire(s,p-X*(3.1f*d),p+V(-6*d,1,1),p+V(-7*d,1.5f,4),p+V(-6*d,0,6),1.6f,skin,FACE,9,6);
}
void hair(Stage&s,const Turn&t){
    // The windward curls have a rolled crest and each lock trails the brake.
    s.egg({0,24,-43},{92,106,77},ebony,HAIR,34,21);
    for(int j=-5;j<=5;++j){
        float a=j*.49f;
        V p(sn(a)*73,40+22*cs(a),cs(a)*56-11);
        V q=p+V((j-1)*3.4f,32,5);
        s.egg(q,{34,39,31},j%2?sable:ebony,HAIR,19,11,pose({},.11f*j,.1f,.27f*j));
    }
    for(float d:{-1.f,1.f}){
        for(int k=0;k<4;k++){
            V base(70*d,36,-42+29*k);
            s.tube(30,9,HAIR,k%2?ebony:sable,[&](float v){
                float drive=1-t.stall+t.shock;
                float flutter=9*sn(.22f*t.f-6*v+1.57f*k);
                float a=tau*v*1.31f+k;
                return base+V((17*d+drive*19)*v+8*sn(a)+v*flutter,-(63+17*k)*v-.18f*flutter,14*cs(a)-22*v);
            },[&](float v){return 13.3f*sqrt(pos(1-v))+.5f;});
        }
        // Pearl earrings swing about the ear, out of phase with the seat.
        V root(81*d,-21,13);
        V end=root+roll(-Y,(-.18f*sn(.19f*t.f)*t.stall-t.hang))*24;
        s.stick(root,end,2,gold,METAL,7);
        s.egg(end,{8.9f,10.83f,8.62f},buff,METAL,12,9);
    }
    // Beret with an inset band, pin and a narrow brim.
    Local hat(s,pose({-7,76,-5},-.28f,.04f,.19f));
    s.egg({0,29,-4},{104,54,105},coral,WAX,34,17);
    spool(s,{0,4,0},{0,15,0},91,98,sable,WAX,48);
    s.egg({-22,80,0},{11,13,11},ebony,HAIR,13,7);
    hoop(s,{0,13,0},X*98,Z*98,3.7f,gold,METAL,42,7);
    s.egg({77,34,64},{13,13,7},gold,METAL,15,9,pose({},.81f));
}
void scarf(Stage&s,const Turn&t,V root){
    for(int k=0;k<3;k++){
        V c=k==1?buff:coral;
        hoop(s,root+V(0,1-2.4f*k,0),X*(9+k),Z*(7.38f+k),2.48f,c,SILK,40,10);
    }
    V knot=root+V(8.73f,-6.09f,5);
    s.egg(knot,{5.48f,5.74f,5.09f},coral,SILK,23,12);
    float touch=S(51,71,t.f);
    float yaw=tau*S(62,115,t.f)-.31f*S(122,143,t.f);
    float pull=sn(.19f*t.f);
    float y=-66.4f+3.47f*sn(.115f*t.f)+8.43f*t.shock;
    V kiss(post,y,front+4.45f+13*(1-touch));
    float l=len(kiss-knot);
    float spiral=4.93f*yaw;
    auto helix=[&](float a){
        V p=kiss+V(4.45f*sn(a),-2.14f*a,4.45f*(cs(a)-1));
        return p;
    };
    auto centre=[&](float d){
        if(d<l){
            float u=d/l;
            V a=mix(knot,kiss,u);
            a.y+=sn(pi*u)*(-4+6.76f*sn(6.68f*u-.26f*t.f)+4.63f*t.shock);
            a.y-=3.23f*g(u,.16f,.13f)*S(.01f,.11f,u);
            a.z+=sn(pi*u)*(9+4.67f*sn(4*u-.17f*t.f));
            return a;
        }
        if(d<=l+spiral)return helix((d-l)/4.93f);
        float w=d-l-spiral;
        V p=helix(yaw);
        // Integrate the free length after the last point of contact.
        // Curvature travels down the scarf more slowly than the swing.
        for(int j=0;j<76;++j){
            float ds=clamp(w-j*1.f,0.f,1.f);
            if(ds<=0)break;
            float u=j+ds*.5f;
            float a=yaw+.29f*sn(.22f*u-.11f*t.f)*S(0,23,u);
            float sag=(.43f+.56f*t.stall)*S(0,24,u);
            float flutter=.349f*sn(.14f*u-.261f*t.f+.5f*pull);
            float alpha=-.157f+flutter-.747f*sag+.39f*window(78,88,94,103,t.f)*S(3,21,u);
            V d=V(cs(a)*cs(alpha),sn(alpha),-sn(a)*cs(alpha));
            p+=d*ds;
        }
        // Soft distance constraints let the tail brush the seat back and
        // carry it forward above the hand rail. Smooth the contact normals.
        auto reach=[](float d){return .5f*(d+sqrt(d*d+12));};
        float back=S(76,54,p.x)*S(-49,-72,p.y);
        p.z+=back*reach(-4-p.z);
        p.x+=reach(27-p.x)*S(56,18,p.z);
        p.y+=reach(-78-p.y)*S(38,7,abs(p.z-39))*S(68,53,p.x);
        return p;
    };
    const int n=142;
    V line[n+1],side[n+1],normal[n+1];
    float length=119;
    for(int i=0;i<=n;i++)line[i]=centre(length*i/n);
    for(int i=0;i<=n;i++){
        float d=length*i/n;
        V along=unit(line[min(n,i+1)]-line[max(i-1,0)]);
        float free=S(0,22,d-l-spiral)+S(l,l-17,d);
        V v=unit(Y-along*dot(Y,along));
        if(i&&d>l+spiral+2){
            V old=side[i-1];
            v=unit(old-along*dot(old,along));
            side[i]=rotate(v,along,.032f*cs(.098f*d-.165f*t.f));
        }else side[i]=rotate(v,along,.33f*free*sn(.094f*d-.165f*t.f));
        normal[i]=cross(along,side[i]);
    }
    s.grid(13,n,SILK,[&](float u,float v){
        int i=int(v*n+.5f);
        float d=length*v,w=2*u-1;
        float r=.53f*sn(6.71f*w+.082f*d)+.18f*sn(13*w+t.f*.12f);
        V p=line[i]+side[i]*(5.43f*w)+normal[i]*r;
        V c=mix(coral,sheet,S(.29f,.34f,tor(d/14.3f)));
        if(abs(w)>.89f)c=mix(c,gold,.73f);
        return Point(p,c,d,u*10.86f);
    });
    for(int j=-6;j<=6;++j){
        V p=line[n]+side[n]*(j*.85f);
        V tang=unit(line[n]-line[n-1]);
        wire(s,p,p+tang*2,p+tang*3.4f-Y,p+tang*(4+noise(j,3)*2)-Y*(.76f+sn(j+t.f*.33f)),.29f,j%2?coral:gold,SILK,5,4);
    }
}
void rider(Stage&s,const Turn&t){
    float f=t.f;
    float sway=-4.6f*sn(.16f*pos(f-55))*t.stall*expf(-pos(f-55)*.023f);
    V root(-12,-118,-6),neck(-9+sway,-73+1.2f*sn(.23f*f)-3.1f*t.shock,4+8*t.shock);
    V chest=mix(root,neck,.83f);
    limb(s,root,neck,19,cobalt,CLOTH,{{1.02f,.78f},{.91f,.68f},{.97f,.74f},{1.16f,.74f},{.3f,.31f}});
    for(float d:{-1.f,1.f}){
        V shoulder=chest+V(17.44f*d,-.3f,0),handPos(-9+23*d,-88,33);
        V elbow=hinge(shoulder,handPos,V(.66f*d,-1,-.16f),27,24.1f);
        s.egg(shoulder,{7.51f,8.32f,7.19f},cobalt,CLOTH,21,12);
        limb(s,shoulder,elbow,8.38f,cobalt,CLOTH,{{.9f,.9f},{.94f,.88f},{.79f,.84f},{.8f,.74f}});
        s.egg(elbow,{6.23f,7.05f,6.7f},navy,CLOTH,17,11);
        limb(s,elbow,handPos,6.93f,cobalt,CLOTH,{{1,1},{.92f,.94f},{.74f,.77f},{.65f,.65f}});
        spool(s,mix(elbow,handPos,.69f),mix(elbow,handPos,.91f),6.21f,5.64f,buff,CREAM,16);
        hand(s,f,handPos,d);
    }
    for(int j=0;j<4;j++)s.egg(chest+V(1.6f,-8*j,13),{1.54f,1.46f,1.41f},gold,METAL,12,8);
    V head=neck+V(sway*.84f,16.2f,3.88f+.91f*sn(f*.17f));
    float yaw=-.31f+.38f*S(22,59,f)+.54f*S(66,96,f)-.46f*S(109,139,f);
    float nod=.013f+.16f*t.shock+.11f*sn(.14f*f)+.13f*t.look-.24f*t.settle;
    Frame skull=scale(pose(head,yaw,nod,.128f*sn(.121f*f)-t.hang*.41f),.139f);
    Player actor{s};
    actor.skull=skull;actor.root=neck;
    actor.gaze=head+skull.dir({mix(-47.f,113.f,t.look)-102*t.settle,-44+47*t.settle,378})/sq(.139f);
    actor.skin=skin;actor.brow=ebony;actor.iris=navy;actor.rouge=coral;
    actor.age=0;actor.light=true;actor.wide=.61f;
    actor.smile=.71f-.79f*t.shock+.26f*t.settle;
    actor.blink=window(30,33,34,36,f)+window(54,57,58,61,f)+window(113,117,118,121,f);
    actor.arch=t.shock;actor.frown=-.11f;actor.aside=.33f*sn(.24f*f);actor.pout=.76f*t.shock;
    actor.laugh=.83f*t.settle+.17f*t.look+.41f*t.shock;
    actor.open=.96f+.26f*t.shock;
    s.egg(neck+Y*4,{5.43f,8.76f,5.64f},skin,FACE,23,15);
    {
        Local face(s,skull);
        actor.head();hair(s,t);
    }
    scarf(s,t,neck+Y*3.2f);
}
void cabin(Stage&s,const Turn&t,int j){
    Local root(s,t.seat(j));
    bool hero=j==0;
    V colour=j%2?coral:cobalt;
    spool(s,-Z*140,Z*6,6.47f,5.81f,navy,METAL,12);
    s.egg({0,0,4},{11,11,7},gold,METAL,14,10);
    for(float d:{-1.f,1.f}){
        V p(post*d,-36,front),bottom(post*d,-129,front);
        wire(s,{},X*39*d,p+Y*19,p,3.21f,navy,METAL,19,9);
        s.stick(p,bottom,2.82f,navy,METAL,12);
        s.stick({0,0,-54},{post*d,-118,-28},3.1f,colour,METAL,11);
        s.stick({post*d,-92,front},{post*d,-92,39},2.94f,navy,METAL,10);
        s.egg({post*d,-92,39},{4.21f,4.1f,3.88f},gold,METAL,15,10);
        for(float y:{-39.f,-43.f,-92.f,-97.f})spool(s,{post*d,y,front},{post*d,y+2,front},3.71f,3.71f,gold,METAL,10);
        s.stick({50*d,-116,-18},{post*d,-116,front},2.31f,navy,METAL,9);
        s.stick({post*d,-127,front},{50*d,-127,front},3.1f,navy,METAL,10);
    }
    for(float h:{-92.f,-109.f})s.stick({-post,h,39},{post,h,39},2.47f,h==-92?gold:navy,METAL,12);
    rounded(s,{0,-107,-23},{55,33,10},navy,CLOTH,.33f,25,14);
    rounded(s,{0,-129,-2},{55,7,25},coral,CLOTH,.39f,26,14);
    s.grid(hero?83:25,hero?18:8,MATTE,[&](float u,float v){
        float a=tau*u+pi,h=sn(pi*v);
        V p((59-16*v)*sp(sn(a),.55f),-108-39*v,(42+2*h-9*v)*sp(cs(a),.61f));
        return Point(p,mix(colour,navy,v*.44f),u*332,v*42);
    },true);
    for(float y:{-110.f,-139.f}){
        float v=(y+108)/-39;
        s.tube(64,7,METAL,gold,[&](float u){
            float a=tau*u+pi;
            return V((60-16*v)*sp(sn(a),.55f),y,(43+2*sn(pi*v)-9*v)*sp(cs(a),.61f));
        },1.96f,Y);
    }
    rounded(s,{0,-147,0},{44,3.5f,35},navy,METAL,.44f,21,7);
    if(hero){
        for(int j=-4;j<=4;j++){
            float x=11*j,v=15.f/39;
            float radius=59-16*v;
            float z=(42+2*sn(pi*v)-9*v)*powf(pos(1-powf(abs(x)/radius,2/.55f)),.305f);
            V p(x,-123,z+1.13f);
            s.egg(p,{2.83f,2.94f,2.91f},gold,METAL,13,8);
        }
        rider(s,t);
    }
}
bool inside(const View& frame,V p,float radius){
    V q=frame.f.inverse(p);
    float w=frame.w2/frame.lens,h=frame.h2/frame.lens;
    return q.z<radius&&abs(q.x)+q.z*w<radius*sqrt(1+w*w)&&abs(q.y)+q.z*h<radius*sqrt(1+h*h);
}
void wheel(Stage&s,const Turn&t){
    for(float z:{-98.f,-143.f}){
        for(float r:{R,R-63})hoop(s,Z*z,X*r,Y*r,7.2f,navy,METAL,211,10);
        for(int i=0;i<spokes;i++){
            V q=t.at(i)+Z*z,p=t.at(i+1)+Z*z;
            V d=unit(t.at(i)),perp=unit(cross(Z,d));
            for(float k:{-1.f,1.f}){
                s.stick(Z*z+perp*(44*k),q,4.73f,navy,METAL,8);
                s.stick(q,Z*z+t.at(i+k)*.32f,2.37f,cobalt,METAL,7);
            }
            for(int j=0;j<7;j++){
                float a=t.theta+tau*(i+j/7.f)/spokes;
                float b=a+tau/spokes/14,c=b+tau/spokes/14;
                V x=V(sn(a),cs(a),0)*R+Z*z;
                V y=V(sn(b),cs(b),0)*(R-63)+Z*z;
                V u=V(sn(c),cs(c),0)*R+Z*z;
                s.stick(x,y,2.61f,navy,METAL,7);s.stick(y,u,2.61f,navy,METAL,7);
                if(z>-110)s.egg(x+Z*7,{4.28f,4.28f,3.8f},gold,METAL,8,5);
            }
            s.egg(q+Z*6,{14,14,10},gold,METAL,16,9);
        }
        for(float d:{-1.f,1.f})s.stick({0,0,z-35},{d*311,-948,z-35},21,navy,METAL,11);
    }
    for(int j=0;j<spokes;j++){
        V centre=t.seat(j)(0,-67,-29);
        if(j&&!(inside(s.cam,centre,178)||inside(s.light,centre,178)))continue;
        if(abs(t.hub.x-t.at(j).x)<1210&&t.hub.y-t.at(j).y<1350)cabin(s,t,j);
    }
    spool(s,-Z*211,-Z*42,49,48,gold,METAL,36);
    hoop(s,-Z*40,X*43,Y*43,7.14f,navy,METAL,47,7);
}
// Low fairground with striped pavilions, conical roofs, trees and stalls.
void fair(Stage&s){
    quad(s,{0,-927,-880},X*6445,Z*4967,sheet,WALL,15,13);
    for(int i=-6;i<=6;i++)for(int j=0;j<10;j++){
        float x=321*i+112*randpm(i,j),z=-327-j*279+68*randpm(j,i);
        V p(x,-926,z);
        if(!inside(s.cam,p+Y*182,309))continue;
        float r=37+84*noise(i,j),h=78+133*noise(j,i);
        if((i+3*j)%3==0||j%3==0){
            V top=p+Y*(h+r*.94f);
            spool(s,p,p+Y*h,r,r,sky,ARCH,15);
            s.grid(28,6,ARCH,[&](float u,float v){
                float a=tau*u;
                V pos=p+Y*h+V(sn(a),0,cs(a))*r*1.18f;
                V q=mix(pos,top,v)-Y*sn(v*pi)*21;
                return Point(q,mix(sheet,coral,.82f*sq(cs(a*7))),u*674,v*119);
            },true);
            s.stick(top,top+Y*58,2.8f,navy,ARCH,5);
            s.grid(6,2,ARCH,coral,73,39,[&](float u,float v){return top+V(66*u,48-29*v*(1-u),21*sn(pi*u));});
        }else{
            V side=Y*(.69f*h);
            box(s,p+side*.5f,{r,side.y*.5f,r*.72f},sky,ARCH);
            for(float d:{-1.f,1.f})quad(s,p+side+V(0,23,d*.39f*r),X*r*1.14f,V(0,-23,d*.47f*r),d>0?navy:haze,ARCH);
        }
    }
    for(int i=-17;i<=17;i++){
        V p(i*93,-928,-2158+randpm(i,71)*432);
        if(!inside(s.cam,p+Y*340,412))continue;
        float h=196+319*noise(i,61);
        box(s,p+Y*h*.5f,{47,h*.5f,56},haze,ARCH);
        for(int j=0;j<4;++j){
            float w=52-6.7f*j;
            box(s,p+Y*(h+18*j),{w,9.17f,w},j%2?navy:haze,ARCH);
        }
        for(int j=-2;j<3;j++)
            box(s,p+V(17*j,h*.49f,57),{3.63f,h*.47f,1},navy,ARCH);
        if(i%3==0)spool(s,p+Y*(h+53),p+Y*(h+196),49,1,sky,ARCH,7);
    }
}
float rouletteTrack(float u,float v,float shade,float aa,bool fill){
    // The roller leaves staggered square pyramids on three tracks. A
    // diamond of radius r below half the pitch has area 2 r squared.
    float step=1.26f,across=v/step;
    float row=floorf(across+.5f),band=abs(across-4*floorf(across*.25f+.5f));
    float width=.64f+1.08f*shade;
    float mask=S(width+.19f+aa,width-.19f-aa,band);
    float r=.316f+.304f*shade;
    float x=tor(u/step+.5f*row),y=abs(row-across);
    float area=r<.5f?2*r*r:1-2*sq(1-r);
    float pit=S(r+aa,r-aa,x+y);
    return mask*(fill?area:mix(pit,area,S(.37f,.77f,aa)));
}
void draw(Stage&s){
    Turn t(s.t*143);
    float k=t.fly,go=S(87,143,t.f);
    V aim=t.hub+V(14+41*(1-k)+.348f*74*t.hang,-70-113*(1-k),4);
    V eye=t.hub+V(543*(1-k)-57*k+129*go,328*(1-k)-42*k+18*go,972*(1-k)+219*k+31*go);
    s.cam=View(s.W,s.H,eye,aim,1.046f+.074f*k);
    s.shadows(972,aim+V(-381,561,338),aim,1.56f);
    s.def=sheet;
    fair(s);wheel(s,t);
    V key=unit({-.71f,.88f,.61f});
    s.develop([&](Surface a,int x,int y){
        if(a.mat==WALL)return sheet;
        V n=a.n;
        float nv=satdot(n,a.view);
        float light=pos(dot(key,n));
        float cast=light>0?s.visibility(a.p+n*.19f,.39f):0;
        float shade=sat(.91f-.54f*light*(.24f+.76f*cast)-.24f*nv);
        if(a.mat==ARCH)return mix(sheet,a.c,.24f+.27f*shade);
        if(a.mat==EYE||a.mat==LIPS||a.mat==IRIS||a.mat==GLINT||a.mat==LASH)return a.c;
        float u=a.u,v=a.v;
        bool flesh=a.mat==FACE,cap=a.mat==WAX||a.mat==HAIR;
        if(flesh||cap){u*=.151f;v*=.151f;}
        if(flesh){u*=1.39f;v*=1.39f;}
        float zoom=len(a.p-eye)/s.cam.lens;
        float aa=clamp(.49f*zoom/max(.43f,nv),.069f,.99f);
        if(a.mat==MATTE||a.mat==CLOTH)v+=1.86f*sn(.053f*u+.14f*v);
        float mark=rouletteTrack(u,v,shade,aa,s.control);
        float rim=S(.32f,.12f,nv);
        float seam=contact(s,x,y,4);
        float dense=.24f*shade+.49f*rim+.32f*seam;
        V base=a.c;
        if(a.mat==METAL)base=mix(base,sheet,.24f*pow16(satdot(a.n,unit(a.view+key))));
        float opacity=flesh?.61f:a.mat==SILK?.91f:a.mat==METAL?.81f:.69f;
        V stock=mix(sheet,base,opacity);
        if(a.mat==SILK)mark*=.43f;
        if(flesh){mark*=.246f;dense*=.64f;}
        V col=mix(stock,ink,sat(dense+.87f*mark));
        float haze=S(261,1704,len(a.p-t.hub));
        return mix(col,sheet,.51f*haze);
    });
    for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
        int i=y*s.w+x;
        s.color[i]+=white*(grain(x*.057f,y*.16f)*3.2f+randpm(x,y)*3.07f);
    }
}
}
