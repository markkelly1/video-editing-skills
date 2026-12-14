#pragma once
// Extended from Unit 15 player.hpp, including its credit to Night Shift 08 and 38.
#include "stage.hpp"
// A new family of sculpts. Horizontal stations and orbital relief follow the
// method in Night Shift 08 /stage/maestro/{carving,regard}.h. The free rim of
// each lid follows the globe as in Second Programme 38 /table/heads.h.
// Our stations, masks, lid and iris surfaces and articulated lip forms are new.
struct Player{
    Stage& s;
    Frame skull;V root,gaze;
    V skin=rgb(0xedaf77),flush=rgb(0xd3654e),rouge=rgb(0xc22b2b),brow=rgb(0x392434),iris=rgb(0x328882),sclera=rgb(0xffefd4);
    float frown=0,blink=0,open=1,arch=0,aside=0,smile=0,laugh=0,pout=0,breath=0,age=1,wide=0,bridge=1,leanness=0,makeup=1;
    bool light=false; float wink=0,wrinkle=0;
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
        p.x*=1+wide*.072f+wide*.18f*g(y,-65,32)+.045f*age*g(y,-43,21)-.08f*leanness*g(y,-34,34);
        p.y+=4*wide*g(y,-73,20);
        return p;
    }
    float relief(float x,float y)const{
        float a=abs(x),sg=x>0?1:-1;
        float d=a-29;
        float v=-10.4f*g(d,0,18)*g(y,6,12); // eye socket
        v+=(5+wide*2)*g(d,-2,23)*g(y,21+.14f*d+2*arch,9);
        v-=3*g(a,62,10)*g(y,14,17);
        v+=(7+smile*3+breath*3)*g(a,39,20)*g(y,-13+smile*4,16);
        v+=(breath*10+1+age-leanness*5)*g(a,42,19)*g(y,-35,23);
        v-=2.3f*g(a,27,12)*g(y,-59,15);
        float ridge=cue(y,{{-41,0},{-36,2},{-33,10},{-29,24},{-24,29},{-14,24},{4,15},{22,5},{34,0}});
        float b=x-.6f*sn(y*.1f);
        v+=bridge*ridge*bell(b/(7.6f+2*g(y,-25,9)+2.6f*g(y,19,16)+2*wide));
        v+=(8+wide*2)*g(a,11.7f+wide*2,6.4f)*g(y,-28,6.6f);
        v-=1.6f*g(a,14,4)*g(y,-32.5f,2.8f);
        v+=.9f*g(a,3,2.4f)*g(y,-40,6.7f);
        v+=(3+6*pout)*g(x,0,22)*g(y,-47,14);
        v-=(1.4f+1.4f*age+smile)*g(a,17.7f-(y+31)*.40f+smile*2,2.7f)*g(y,-45,14);
        v-=1.3f*g(a,0,18)*g(y,-62-laugh*6,4);
        v+=.9f*sg*g(a,41,16)*g(y,-6,30);
        v-=wrinkle*(.92f*g(y,39+3*sn(x*.042f),1.85f)+.63f*g(y,45+3*sn(x*.05f),2.1f))*g(x,0,49);
        v-=wrinkle*1.65f*g(y,-5+sq(d*.09f),2.8f)*g(d,3,14);
        return v;
    }
    V front(float x,float y,float extra=0)const{
        V q=shape(y);float a=sqrt(pos(1-sq(x/q.x)));
        float z=mix(q.z,q.y,.5f+.5f*a)+relief(x,y)*S(0,.62f,a);
        return {x,y-laugh*6*S(-43,-80,y),z+extra};
    }
    V tint(float x,float y)const{
        float a=abs(x);
        V c=mix(skin,flush,(.46f+.31f*makeup)*g(a,43,17)*g(y,-16,15));
        c=mix(c,flush,.6f*g(a,0,12)*g(y,-28,10));
        c=mix(c,skin*V(.69f,.45f,.51f),.7f*g(a,30,20)*g(y,7,11));
        c=mix(c,skin*V(1.1f,1.08f,1.04f),.35f*g(a,0,38)*g(y,41,24));
        return c;
    }
    void head(){
        s.grid(light?84:145,light?64:105,FACE,[&](float u,float v){
            float a=(u-.5f)*tau;a-=.567f*sn(a);float y=mix(-93.f,105.f,v);
            V q=shape(y);float x=q.x*sn(a),ct=cs(a);
            float z=mix(q.z,q.y,.5f+.5f*ct)+(ct>0?relief(x,y)*S(0,.62f,ct):0);
            // Mosaic rows sweep around the eye sockets then bow over the cheeks.
            float sv=y-5*g(abs(x),31,23)*g(y,14,13)+7*g(abs(x),28,23)*g(y,-12,14)-4*g(x,0,35)*g(y,-63,20);
            return Point({x,y-laugh*6*S(-43,-80,y),z},ct>0?tint(x,y):skin*.79f,a*70+2.1f*sn(y*.083f+sn(a)*5),sv);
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
        float width=17.4f+makeup*1.6f,mid=30.1f+wide*2.3f,cy=5.8f+.56f*d;
        float raised=arch+aside*d,amount=(1-blink)*open*(1-max(0.f,wink*d));
        V centre(d*mid,cy,43);
        V looking=unit(skull.inverse(gaze)-centre);
        float ax=clamp(looking.x*.955f-.02f*d,-.57f,.57f),ay=clamp(looking.y*.96f,-.48f,.48f);
        float xp=mid*d+ax*17,yp=cy+ay*13+1;
        auto bounds=[&](float u){
            float v=u*2-1,h=powf(pos(1-v*v),.67f);
            float edge=cy+(1.4f+makeup*1.2f+frown*2)*v-(1-amount)*h*2.8f+ay*3;
            float a=edge+h*(7.2f+raised*1.9f+makeup*1.8f+v*1.5f)*amount;
            float b=edge-h*(5.9f+makeup*1.1f-smile*2.25f)*amount;
            return V(d*(mid+v*width),a,b);
        };
        auto cornea=[&](float x,float y){
            float a=(x*d-mid)/width,b=(y-cy)/16;
            float z=63-8*a+3.2f*(1-a*a)-4*b*b;
            V p=front(x,y,.84f);
            p.z=max(p.z,z)+1.1f*g(x,xp,6)*g(y,yp,6);
            return p;
        };
        if(amount>.018f){
            s.grid(light?30:94,light?13:37,EYE,[&](float u,float v){
                V a=bounds(u);float y=mix(a.z,a.y,v);V p=cornea(a.x,y);
                float dx=(p.x-xp)/(7.6f+.89f*makeup),dy=(y-yp)/(8.2f+.9f*makeup),r=sqrt(dx*dx+dy*dy);
                float shade=(.67f+.33f*S(1,.57f,v))*(1-.27f*sq(2*u-1));
                V c=sclera*shade;
                if(r<1.04f){
                    V bright=iris*(.89f-.50f*dy+.14f*sn(19*atan2f(dx,dy)));
                    c=mix(bright,rgb(0x160f24),max(S(.88f,1,r),S(.62f,.48f,r)));
                }
                return Point(p,c,dx,dy);
            });
            for(int k=0;k<2;k++){
                float x=xp+(k?3.3f:-2.8f),y=yp+(k?-1.f:2.3f);
                float u=.5f+.5f*(x*d-mid)/width;
                V a=bounds(u);
                float r=min(k?.84f:1.71f,min(a.y-y,y-a.z)-.45f);
                if(r>.15f)s.egg(cornea(x,y)+Z*.44f,{r,r*1.08f,r*.68f},k?rgb(0xffb857):rgb(0xfff5d3),GLINT,20,13);
            }
        }
        for(int j:{-1,1}){
            auto lid=[&](float u,float v){
                V a=bounds(u);float y=j>0?a.y:a.z;
                V p=cornea(a.x,y)+Z*.72f;
                float h=sqrt(pos(sn(pi*u)));
                V end=front(a.x+d*3.5f*(2*u-1),y+j*(1.4f+h*(j>0?12:10)),-1.2f);
                return mix(p,end,v)+Z*(sn(pi*v)*(h*3.0f+.4f));
            };
            s.grid(58,12,FACE,[&](float u,float v){
                V stain=j<0?flush:mix(flush*.79f,rgb(0x543059),makeup*.89f);
                return Point(lid(u,v),mix(stain,skin,S(.21f,.95f,v)),u*41,v*14);
            });
            s.tube(67,9,LASH,j<0?mix(flush*.7f,brow,.34f):brow*.68f,[&](float u){return lid(u,.014f)+Z*.15f;},[&](float u){
                return (j<0?.62f:1.07f+.76f*makeup)*(.4f+.7f*sn(pi*u));
            });
            if(s.look=='a'&&j>0){
                for(int i=0;i<51;i++){
                    float v=.09f+.89f*(i+noise(i,8)*.72f)/51;
                    V p=lid(v,.025f);
                    float r=1+.27f*randpm(i,89);
                    s.tube(7,4,LASH,brow*.55f,[&](float q){
                        return p+V(d*(v-.27f)*5*q*r,(2.31f-4.7f*blink)*q*q*r-.48f*sn(pi*q),4.13f*q*r);
                    },[&](float q){return .23f*(1-.96f*q);});
                }
            }
            if(j>0&&makeup>.3f){
                for(int i=0;i<7;i++){
                    float a=.72f+i*.043f;V p=lid(a,.025f);
                    s.tube(6,5,LASH,brow*.6f,[&](float u){return p+V(d*(4+i*.45f)*u,(4-blink*6)*u*u,4*u);},[&](float u){return .82f*(1-.95f*u);});
                }
            }
        }
        s.tube(31,9,LASH,brow,[&](float u){
            float x=12+44*u;
            float y=23+2.6f*u+sn(pi*u)*6.8f-3*S(.7f,1,u)+raised*(7+4*sn(pi*u))-frown*8*(1-u)+d*1.f;
            return front(d*x,y,2.36f);
        },[&](float u){return .15f+(2.6f+1.6f*wide)*powf(pos(sn(pi*sqrt(u))),.67f);});
    }
    void mouth(){
        float span=21+smile*5-pout*11+wide*3;
        auto edge=[&](float u,float j){
            float q=2*u-1,x=q*span,h=pos(1-q*q);
            float centre=-48.2f+smile*(8*sq(q)-.9f)+1.35f*smile*q-1.3f*q*q-frown*4*q*q;
            float aperture=.6f+(3.75f*pout+6.5f*laugh)*powf(h,.43f);
            return V(x,centre+j*aperture-.9f*g(x,0,4)-laugh*2);
        };
        auto depth=[&](float u,float j,float v){
            V a=edge(u,j);
            float h=pos(sn(pi*u)),bulge=sqrt(h);
            float d=(j>0?4.8f:5.6f)*bulge*(1+.27f*pout);
            if(j>0)d*=1+.24f*g(abs(a.x),6,3);
            V p=front(a.x,a.y+j*v*d);
            return p+Z*(.55f+bulge*(2.3f+3.2f*pout+1.6f*sn(pi*v))*(1-.91f*v*v));
        };
        s.grid(32,6,LASH,rgb(0x320f20),36,6,[&](float u,float v){
            return mix(depth(u,-1,0),depth(u,1,0),v)-Z*(.18f*sn(pi*u));
        });
        if(laugh>.11f&&smile>.15f){
            s.grid(24,4,CREAM,sclera*.9f,35,4,[&](float u,float v){
                u=.12f+.76f*u;
                return mix(depth(u,-1,0),depth(u,1,0),1-.35f*v*smile)+Z*.14f;
            });
        }
        for(int j:{-1,1})s.grid(40,9,LIPS,[&](float u,float v){
            V c=(j<0?rouge*1.08f:rouge*.81f)*(.68f+.32f*S(0,.51f,v));
            c+=V(63,34,23)*g(u,.43f,.21f)*g(v,.53f,.16f)*(j<0?1.f:.3f);
            return Point(depth(u,j,v),c,u*span*2,v*5);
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
