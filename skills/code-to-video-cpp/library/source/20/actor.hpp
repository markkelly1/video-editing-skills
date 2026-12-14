#pragma once
#include "stage.hpp"
// Unit 20. Derived from Unit 15 player.hpp by the Night Shift team.
// New orbital profile, jaw, expression and secondary volumes. Horizontal stations and orbital relief follow the
// method in Night Shift 08 /stage/maestro/{carving,regard}.h. The free rim of
// each lid follows the globe as in Second Programme 38 /table/heads.h.
// New head and expression controls use millimetre coordinates.
struct Actor{
    Stage& s;
    Frame skull;V root,gaze;
    V skin=rgb(0xedaf77),flush=rgb(0xd3654e),rouge=rgb(0xc22b2b),brow=rgb(0x392434),iris=rgb(0x328882),sclera=rgb(0xffefd4);
    float frown=0,blink=0,open=1,arch=0,aside=0,smile=0,laugh=0,pout=0,breath=0,age=1,wide=0,bridge=1,leanness=0,makeup=1;
    bool light=false, softJaw=false;
    float catchRose=0, squint=0, eyeSize=1, mass=0, draw=0, shock=0, shift=0;
    float highNote=0, seal=0;
    float chin()const{return 9*std::max(0.f,laugh);}
    float jaw(float y)const{return y-chin()*S(-47,-78,y);}
    V mandible(float x,float y,float z)const{
        V p(x,jaw(y),z);
        if(highNote<=0 || y>=-46)return p;
        // Extra excursion on a sustained open vowel rotates back about the jaw joint.
        V hinge(0,-23,-16);
        return hinge+pitch(p-hinge,.097f*highNote*S(-46,-75,y)*S(-34,42,z));
    }
    struct Mark{float y,w,front,back;};
    static constexpr Mark marks[]={
        {-93,.5,42,41},{-91,12,52,28},{-86,24,60,10},{-79,34,65,-8},
        {-70,44,64,-26},{-65,49,63,-35},{-54,56,66,-45},{-42,62,66,-56},
        {-32,66,64,-63},{-21,70,64,-70},{-11,72,64,-76},{4,72,63,-80},
        {19,73,66,-82},{36,74,67,-81},{56,71,64,-75},{71,64,58,-67},
        {83,55,49,-59},{94,39,35,-45},{102,21,17,-26},{105,.5,-5,-6}
    };
    V shape(float y)const{
        constexpr int count=sizeof(marks)/sizeof(Mark);
        int i=0;while(i<count-2&&y>marks[i+1].y)i++;
        auto knot=[](int i){auto a=marks[clamp(i,0,count-1)];return V(a.w,a.front,a.back);};
        V p=spline(knot(i-1),knot(i),knot(i+1),knot(i+2),lin(marks[i].y,marks[i+1].y,y));
        if(softJaw && y< -30){
            // Measure slopes in millimetres across the unequally spaced chin stations.
            float h=(marks[i+1].y-marks[i].y)/3.f;
            auto slope=[&](int k){
                int left=max(0,k-1),right=min(count-1,k+1);
                return (knot(right)-knot(left))/(marks[right].y-marks[left].y);
            };
            V smooth=cubic(knot(i),knot(i)+h*slope(i),knot(i+1)-h*slope(i+1),knot(i+1),
                           lin(marks[i].y,marks[i+1].y,y));
            p=mix(p,smooth,S(-30,-52,y));
        }
        p.x*=1+wide*.072f+wide*.18f*g(y,-65,32)+.045f*age*g(y,-43,21)-.08f*leanness*g(y,-34,34);
        p.y+=4*wide*g(y,-73,20);
        return p;
    }
    float relief(float x,float y)const{
        float a=abs(x),sg=x>0?1:-1;
        float d=a-29;
        float v=-8.2f*g(d,0,18)*g(y,6,12); // eye socket
        v+=(5+wide*2)*g(d,-2,23)*g(y,21+.14f*d+2*arch,9);
        v-=3*g(a,62,11)*g(y,14,17);
        v+=(7+smile*3+breath*3)*g(a,39,20)*g(y,-13+smile*4,16);
        v+=(breath*10+1+age-leanness*5)*g(a,42,19)*g(y,-35,23);
        v-=2.3f*g(a,27,12)*g(y,-59,15);
        float ridge=18.f*g(y,-17,24)+9.f*g(y,-25,7)+4*g(y,4,22);
        ridge*=S(-37,-25,y);
        float b=x-.6f*sn(y*.1f);
        v+=bridge*ridge*bell(b/(8.65f+1.2f*g(y,-24,9)+4.1f*g(y,15,19)+2*wide));
        v+=(8+wide*2+breath*1.2f)*g(a,11.7f+wide*2,6.4f)*g(y,-28,6.6f);
        v-=1.6f*g(a,14,4)*g(y,-32.5f,2.8f);
        v+=.9f*g(a,3,2.4f)*g(y,-40,6.7f);
        v+=(3+6*pout)*g(x,0,22)*g(y,-47,14);
        v-=(.62f+1.6f*age+.83f*smile)*g(a,17.7f-(y+31)*.40f+smile*2,2.7f)*g(y,-45,14);
        v-=1.3f*g(a,0,18)*g(y,-62-laugh*6,4);
        v+=(3+mass*4)*g(x,0,19)*g(y,-76,9);
        v-=2*mass*g(a,23,14)*g(y,-27,14);
        v+=1.5f*(1+smile)*g(a,28,20)*g(y,-20,16);
        v-=.88f*age*g(a,30,15)*g(y,-7-.14f*d,2.1f);
        v-=.8f*frown*g(a,5,3)*g(y,23,10);
        v+=.9f*sg*g(a,41,16)*g(y,-6,30);
        return v;
    }
    V front(float x,float y,float extra=0)const{
        V q=shape(y);float a=sqrt(pos(1-sq(x/q.x)));
        float z=mix(q.z,q.y,.5f+.5f*a)+relief(x,y)*S(0,.62f,a);
        return mandible(x,y,z+extra);
    }
    V tint(float x,float y)const{
        float a=abs(x);
        V c=mix(skin,flush,(.46f+.31f*makeup)*g(a,43,17)*g(y,-16,15));
        c=mix(c,flush,.6f*g(a,0,12)*g(y,-28,10));
        c=mix(c,skin*V(.74f,.49f,.65f),.7f*g(a,30,20)*g(y,7,11));
        c=mix(c,rgb(0xffdf95),.24f*g(a,0,38)*g(y,41,24));
        return c;
    }
    void head(){
        s.grid(light?94:196,light?64:softJaw?176:140,FACE,[&](float u,float v){
            if(softJaw&&!light){
                float row=roundf(v*176);
                v=(row<72?sq(row)/144.f:row-36)/140.f;
            }
            float a=(u-.5f)*tau;a-=.567f*sn(a);float y=mix(-93.f,105.f,v);
            V q=shape(y);float x=q.x*sn(a),ct=cs(a);
            float z=mix(q.z,q.y,.5f+.5f*ct)+(ct>0?relief(x,y)*S(0,.62f,ct):0);
            // Recess the skin beneath the opening as the jaw turns away from the teeth.
            if(highNote>0 && ct>.6f && y< -29 && y> -76 && abs(x)<span()){
                float u=.5f+.5f*x/span();
                float depth=lin(lipEdge(u,-1).y,lipEdge(u,1).y,y);
                z-=2.4f*highNote*sq(sn(pi*u)*sn(pi*depth));
            }
            // Surface coordinates sweep around the eye sockets then bow over the cheeks.
            float sv=y-5*g(abs(x),31,23)*g(y,14,13)+7*g(abs(x),28,23)*g(y,-12,14)-4*g(x,0,35)*g(y,-63,20);
            return Point(mandible(x,y,z),ct>0?tint(x,y):skin*.79f,a*70+2.1f*sn(y*.083f+sn(a)*5),sv);
        },true);
        V stroke=skin*V(.64f,.47f,.49f);
        for(float d:{-1.f,1.f}){
            s.grid(15,4,LASH,stroke*.46f,10,2,[&](float u,float v){
                float x=d*(6+wide*2+8*u),y=-32+1.65f*sn(pi*u)+(v-.5f)*2.2f*sn(pi*u);return front(x,y,1.1f);
            });
            if(age>.3f){
                for(int j=0;j<2;j++)s.tube(14,5,LASH,mix(skin,stroke,age*.65f),[&](float u){
                    float x=44+14*u,y=4-4*j-(5-4*j)*u+1.5f*u*u;return front(d*x,y,.32f);
                },[&](float u){return .54f*sn(pi*u);});
                s.tube(19,5,LASH,mix(skin,stroke,.67f*age),[&](float u){
                    float y=-30-28*u;return front(d*(17.7f+.41f*(30*-1-y)+smile*2),y,.6f);
                },[&](float u){return .66f*sn(pi*u);});
            }
            eye(d);ear(d);
        }
        mouth();
    }
    void ear(float d){
        V mid(70*d,-10,-8),side=unit(V(d*.7f,0,-1)),up=Y,n=unit(V(d,0,.7f));
        s.egg(mid,{14,24,10},skin*.89f,FACE,16,12);
        s.grid(30,13,FACE,[&](float u,float v){
            float a=tau*u,dx=cs(a)*v,dy=sn(a)*v;
            float z=10+6*g(v,.78f,.171f)-5*g(v,.15f,.36f)-11*S(.89f,1,v);
            return Point(mid+side*(dx*(13+dy*3)+dy*4)+up*dy*24+n*z,mix(flush*.79f,skin,S(.17f,.82f,v)),u*89,v*20);
        },true);
        s.tube(17,6,FACE,skin*.86f,[&](float u){
            float a=pi*(u-.42f);return mid+n*10+side*(cs(a)*5)+up*sn(a)*14;
        },[&](float u){return 2.3f*sn(pi*u);});
    }
    void eye(float d){
        float width=(14.1f+makeup*.85f)*eyeSize,mid=30.7f+wide*2.3f,cy=5.8f+.56f*d;
        float raised=arch+aside*d,amount=(1-blink)*open;
        V centre(d*mid,cy,43);
        V looking=unit(skull.inverse(gaze)-centre);
        float ax=clamp(looking.x*.955f-.02f*d,-.57f,.57f),ay=clamp(looking.y*.96f,-.48f,.48f);
        float xp=mid*d+ax*12.0f,yp=cy+ay*10.5f+.26f;
        auto bounds=[&](float u){
            float v=u*2-1,h=powf(pos(1-v*v),.67f);
            float edge=cy+(1.18f+makeup*.6f+frown*.92f)*v-(1-amount)*h*2.8f+ay*3;
            float a=edge+h*(5.65f+raised*1.42f+makeup*.57f-v*.13f)*amount;
            float b=edge-h*(4.52f+makeup*.67f-smile*1.66f-squint)*amount;
            return V(d*(mid+v*width),a,b);
        };
        auto cornea=[&](float x,float y){
            float a=(x*d-mid)/width,b=(y-cy)/16;
            float z=59.4f-6.1f*a+4.4f*(1-a*a)-5*b*b;
            V p=front(x,y,.84f);
            p.z=max(p.z,z)+1.1f*g(x,xp,6)*g(y,yp,6);
            return p;
        };
        if(amount>.018f){
            s.grid(light?30:56,light?13:23,EYE,[&](float u,float v){
                V a=bounds(u);float y=mix(a.z,a.y,v);V p=cornea(a.x,y);
                float dx=(p.x-xp)/(6.21f+.48f*makeup),dy=(y-yp)/(6.43f+.44f*makeup),r=sqrt(dx*dx+dy*dy);
                float shade=(.67f+.33f*S(1,.57f,v))*(1-.27f*sq(2*u-1));
                V c=sclera*shade;
                if(r<1.04f){
                    V bright=iris*(.95f-.56f*dy+.12f*sn(19*atan2f(dx,dy)));
                    c=mix(bright,rgb(0x0d090d),max(S(.88f,1,r),S(.53f,.43f,r)));
                }
                return Point(p,c,dx,dy);
            });
            for(int k=0;k<2;k++){
                float x=xp+(k?-2.6f:2.12f),y=yp+(k?-1.7f:1.96f);
                float u=.5f+.5f*(x*d-mid)/width;
                V a=bounds(u);
                float r=min(k?.5f:1.1f,min(a.y-y,y-a.z)-.45f);
                if(r>.15f)s.egg(cornea(x,y)+Z*.44f,{r,r*1.08f,r*.68f},k?rgb(0xffb857):rgb(0xfff5d3),GLINT,8,6);
            }
        }
        for(int j:{-1,1}){
            auto lid=[&](float u,float v){
                V a=bounds(u);float y=j>0?a.y:a.z;
                V p=cornea(a.x,y)+Z*.72f;
                float h=sqrt(pos(sn(pi*u)));
                V end=front(a.x+d*3.5f*(2*u-1),y+j*(1.4f+h*(j>0?10:8)),-.47f);
                return mix(p,end,v)+Z*(sn(pi*v)*(h*1.73f+.15f));
            };
            s.grid(32,8,FACE,[&](float u,float v){
                V stain=j<0?mix(flush,skin,.51f):mix(flush*.79f,rgb(0x543059),makeup*.89f);
                return Point(lid(u,v),mix(stain,skin,S(.21f,.95f,v)),u*41,v*14);
            });
            s.tube(30,7,LASH,j<0?mix(flush*.7f,brow,.34f):brow*.68f,[&](float u){return lid(u,.014f)+Z*.15f;},[&](float u){
                return (j<0?.38f:.7f+.38f*makeup)*(.4f+.7f*sn(pi*u));
            });
            if(j>0&&makeup>.3f){
                for(int i=0;i<7;i++){
                    float a=.72f+i*.04f;V p=lid(a,.025f);
                    s.tube(6,5,LASH,brow*.6f,[&](float u){return p+V(d*(4+i*.45f)*u,(4-blink*6)*u*u,4*u);},[&](float u){return .47f*(1-.95f*u);});
                }
            }
        }
        for(int k=0;k<11;k++)s.tube(27,5,LASH,brow*(.82f+.41f*noise(k)),[&](float u){
            float x=12.5f+39.8f*u+1.5f*noise(k,91);
            float y=19+2.3f*u+sn(pi*u)*5.4f-3*S(.7f,1,u)+raised*(6+3*sn(pi*u))-frown*6.35f*(1-u)+d*1.f
               +4.f*randpm(k,123)*pos(1-u)*(.53f+.21f*sn(u*pi))*(1+mass*.68f);
            return front(d*x,y,1.18f+noise(k,2)*.7f);
        },[&](float u){return .16f+(.47f+.24f*wide)*(1+.53f*mass)*powf(pos(sn(pi*sqrt(u))),.57f);});
    }
    float span()const{return 22+smile*5-pout*7+wide*2+shock*1.6f;}
    V lipEdge(float u,float j)const{
        float q=2*u-1,x=q*span(),h=pos(1-q*q);
        float centre=-48.f+smile*(7*sq(q)-.95f)+1.51f*smile*q-1.45f*q*q-frown*3*q*q-.83f*g(x,0,4)-1.9f*laugh;
        centre=mix(centre,-49.1f+.62f*q+sq(q)*smile*5.38f,catchRose);
        float aperture=.38f+(2.75f*pout+6.65f*laugh)*powf(h,.62f);
        aperture=mix(aperture,1.48f*powf(h,.38f)+.11f,catchRose);
        if(seal>0){
            // The vermilion turns over the wet stem while the corners remain free to smile.
            float purse=seal*S(17.f,6.f,abs(x));
            centre=mix(centre,-49.f+.042f*x+.001f*x*x,purse);
            aperture=mix(aperture,.066f,purse);
        }
        return V(x+shift*h,centre+j*aperture);
    }
    V lip(float u,float j,float v)const{
        V a=lipEdge(u,j);
        float h=pos(sn(pi*u)),bulge=sqrt(h);
        float d=(j>0?4.05f:5.4f)*bulge*(1+.07f*pout-.26f*draw);
        if(j>0)d*=1+.47f*g(abs(a.x),6,3);
        V p=front(a.x,a.y+j*v*d);
        p.z+=.40f+bulge*(2.15f+2.57f*pout+1.52f*sn(pi*v))*(1-.96f*v*v);
        if(seal>0)p.z+=seal*S(16.f,6.f,abs(a.x))*sq(1-v)*1.24f;
        return p;
    }
    void mouth(){
        s.grid(54,10,LASH,[&](float u,float v){
            V c=mix(rgb(0x290711),rgb(0x9a3540),S(.42f,.0f,v)*sn(pi*u));
            return Point(mix(lip(u,-1,0),lip(u,1,0),v)-Z*(.18f*sn(pi*u)),c,u*47,v*17);
        });
        if(laugh>.06f){
            s.grid(52,6,CREAM,[&](float u,float v){
                u=.09f+.82f*u;
                float teeth=.45f*S(.06f,.39f,laugh)*(1-.23f*pout);
                // Once the lips clear the incisors, further jaw travel opens the throat.
                if(highNote>0){
                    float opening=lip(.5f,1,0).y-lip(.5f,-1,0).y;
                    teeth=mix(teeth,min(teeth,10.8f/max(1.f,opening)),highNote);
                }
                float f=abs(frac(u*7)-.5f)*2;
                float gap=1-.23f*powf(f,9)*v;
                float a=1-v*teeth*(.96f-.12f*sq(f));
                V c=sclera*(.90f-.16f*sq(2*u-1))*gap;
                return Point(mix(lip(u,-1,0),lip(u,1,0),a)+Z*.19f,c,u*47,v*6);
            });
        }
        for(int j:{-1,1})s.grid(54,10,LIPS,[&](float u,float v){
            V c=(j<0?rouge*1.06f:rouge*.81f)*(.71f+.31f*S(0,.45f,v));
            c+=V(47,27,20)*g(u,.49f,.28f)*g(v,.51f,.16f)*(j<0?1.f:.3f);
            c=mix(c,skin,.53f*S(.66f,1,v));
            return Point(lip(u,j,v),c,u*span()*2,v*5);
        });
    }
    void neck(float scale=1){
        V h=skull(0,-33,-11),v=unit(h-root);
        s.grid(50,19,FACE,[&](float u,float t){
            float a=tau*u+mix(0.f,.37f*skull.z.x,t);V p=mix(root,h,t);
            float r=scale*(33+6*wide+13*sq(1-t)+3*t)-3*sn(pi*t);
            V x=unit(mix(X,skull.x,.6f*t)),z=unit(cross(x,v));
            p+=(x*sn(a)+z*(cs(a)*.89f))*r+Z*(1.8f*sn(2*a)*sn(pi*t));
            return Point(p,skin*(1-.34f*S(.23f,.83f,t)),u*195,t*94);
        },true);
    }
};
