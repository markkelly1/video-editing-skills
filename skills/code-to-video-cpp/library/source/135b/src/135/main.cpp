// Three choices under acid-etched glass. The tray is evaluated in its own rolling
// coordinate system. Only the back of the plate scatters the fruit image.
#include "studio.hpp"
struct Selector : Studio {
    float frame,focus,lock,roll,tilt;
    M R;
    Selector(int w,int h,float f):Studio(w,h),frame(f){
        focus=-257+257*quint(10,41,f)+257*quint(53,82,f)-257*quint(93,126,f);
        focus+=8*bell((f-40)/3)-3*bell((f-46)/3)+7*bell((f-81)/3)-8*bell((f-125)/3)+2*bell((f-131)/3);
        lock=1-ease(2,13,f)+ease(35,43,f)-ease(45,55,f)+ease(76,84,f)-ease(85,95,f)+ease(119,129,f);
        roll=.063f*cosf(.031f*f+.37f); tilt=.96f+.029f*sinf(.037f*f);
        R=rz(roll);
    }
    V plate(V p)const{return R*V(p.x,p.y*tilt,p.z);}
    // Laminae start at a narrow petiole, roll at the midrib and taper to a point.
    void leaf(Placement t,V A,V B,float width,float twist){
        V axis=norm(B-A),side=norm(cross(Z,axis));
        auto geo=[&](float u,float v){
            float a=2*v-1,b=max(0.f,sinf(PI*u)),r=width*powf(b,.81f);
            return t(mix(A,B,u)+side*(r*(a+.17f*b))+Z*(b*6+r*(twist*a*(2*u-1)-.37f*fabsf(a))));
        };
        skin(36,14,2,geo,[](float u,float v,V){
            return mix(rgb(0x1a8249),rgb(0xa9de36),.6f*u+.36f*v+.04f*sinf(10*PI*u-6*fabsf(v-.5f)));
        });
        pipe(28,8,2,[&](float q){return geo(q*.86f,.5f)+Z*.25f;},[](float q){return .75f*(1-q)+.1f;},rgb(0x9fca47));
    }
    void stalk(Placement t,V a,V b,V c,V d,float r,V pigment){
        pipe(54,14,2,[&](float u){return t(bez(a,b,c,d,u));},[&](float u){return r*(1+.22f*sinf(2*PI*u)+.34f*powf(u,9));},pigment);
        oval({{},t(d)},V(r*1.1f),pigment,2,20,10);
    }
    void fruit(int slot){
        float x=slot*257.f, on=bell((x-focus)/94.f);
        float yaw=.18f*sinf(.058f*frame+slot*1.78f)+.22f*tanhf((focus-x)*.016f);
        Placement t{R*rx(.29f)*ry(yaw)*rz(.12f*sinf(frame*.049f+slot)+.1f*slot),plate({x,4*on-2+3*sinf(frame*.091f+slot),0})};
        if(slot==-1){
            auto body=[&](float u,float v){
                float a=TAU*u,b=(v-.5f)*PI;
                float y=sinf(b),r=67*cosf(b)*(1-.027f*cosf(11*a)*powf(fabsf(y),3));
                return t({r*cosf(a),59*y-12*bell(r/12)*y-13,r*sinf(a)});
            };
            skin(112,77,3,body,[](float u,float v,V){return mix(rgb(0xfa5c0a),rgb(0xffb516),sat(.13f+v*.84f+.04f*sinf(11*TAU*u)));});
            stalk(t,{0,33,0},{-1,43,1},{4,54,2},{7,64,2},3.6f,rgb(0x69832d));
            leaf(t,{3,50,1},{-55,79,17},16,.54f);
            leaf(t,{3,49,1},{36,78,-5},9,-.35f);
        } else if(slot==0){
            for(int j:{-1,1}){
                V center(j*35,j==1?-27:-17,j==1?14:-20);
                auto body=[&](float u,float v){
                    float a=u*TAU,b=(v-.5f)*PI,y=sinf(b),r=40*cosf(b)*(1+.115f*y);
                    V p(r*cosf(a),40*y-10*bell(r/14)*y,r*sinf(a));
                    return t(center+rz(.19f*j)*p);
                };
                skin(80,52,4,body,[&](float u,float v,V p){return mix(rgb(j<0?0xab0032:0xc4062d),rgb(0xff242c),sat(.25f+v*.75f+p.z*.005f));});
                V a=center+rz(.19f*j)*V(0,28,0);
                stalk(t,a,a+V(2*j,29,0),{15.f*j+6,62,0},{8,72,0},2.65f,rgb(0x76832a));
            }
            leaf(t,{8,67,3},{-56,54,17},17,-.67f);
            leaf(t,{7,69,3},{50,79,-6},10,.33f);
            stalk(t,{8,70,0},{10,71,1},{13,74,0},{14,78,0},3.3f,rgb(0x755220));
        } else {
            auto body=[&](float u,float v){
                float a=u*TAU,b=(v-.5f)*PI,y=sinf(b);
                float r=(50-18*y-6*sinf(PI*y))*cosf(b);
                return t({r*cosf(a)+8*y*y,70*y-7*bell(r/10)*y-9,r*sinf(a)});
            };
            skin(96,70,5,body,[](float u,float v,V p){return mix(rgb(0x88b91b),rgb(0xffe344),sat(.07f+.17f*cosf(TAU*u)+v));});
            stalk(t,{8,49,1},{8,60,1},{15,70,2},{28,82,5},3.8f,rgb(0x754429));
            leaf(t,{13,65,4},{-45,77,10},14,.4f);
        }
    }
    V wash(V p)const{
        float x=p.x/510,y=p.y/280;
        V a=mix(rgb(0xc4edfb),rgb(0x777deb),sat(.56f+.40f*x-.25f*y));
        a=mix(a,rgb(0xffd2b1),bell((x+1.1f)/.84f)*bell((y+.86f)/.7f));
        a=mix(a,rgb(0xd6c0ff),bell((x-.83f)/.63f)*bell((y-.67f)/.69f));
        float q=x+.19f*sinf(frame*.028f);
        // A broad reflected fold runs continuously under both glass and subject.
        float b=y-.53f*sinf(q*2.15f-1.f)-.73f*q;
        a+=V(16,22,32)*(bell((b-.07f)/.19f)-.54f*bell((b+.1f)/.19f));
        return a;
    }
    static float sd(V p,float w=414,float h=147,float r=144){
        float u=fabsf(p.x)-w+r,v=fabsf(p.y)-h+r;
        return sqrtf(sq(max(u,0.f))+sq(max(v,0.f)))+min(max(u,v),0.f)-r;
    }
    V local(V p)const{V q=R.inv(p);q.y/=tilt;return q;}
    void expose(){
        for(int i=-1;i<=1;i++)fruit(i);
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            int i=y*w+x; Hit s=hit[i];V p=pixel(x,y,s.z), q=local(p);
            V c=wash(p);
            if(s.id==0){
                float sh=ease(84,-48,sd(q-V(9,-31)))*.23f+ease(21,-20,sd(q-V(3,-14)))*.12f;
                c=c*(V(1)-V(1.11f,.95f,.40f)*sh);
                if(sd(q)<30)for(int j:{-1,0,1}){
                    float u=q.x-257*j-10,v=q.y+36;
                    c=c*(V(1)-V(.35f,.37f,.28f)*(bell(u/74)*bell(v/61)));
                    c=c*(V(1)-V(.29f,.34f,.27f)*(bell((u+7)/48)*bell((v+40)/12)));
                }
            }else{
                V n=norm(s.n);if(n.z<0)n=-n;
                float f=dot(n,norm({-.51f,.77f,.45f}));
                float oc=ambient(x,y,n,s.z,22);
                c=s.c*(.70f+.28f*f+.16f*n.y+.108f*n.z)+V(40,15,10)*max(0.f,-n.y);
                c+=V(26,17,39)*sq(1-n.z)+V(7,9,20)*max(0.f,n.x);
                if(s.id==3||s.id==5){
                    float g=hash(int((p.x+700)*1.08f),int((p.y+290)*1.08f));
                    c+=V((g-.5f)*3.2f-12*ease(.92f,1,g));
                }
                c=c*(1-.84f*oc);
                float a=dot(n,norm({-.35f,.48f,.79f})),b=dot(n,norm({-.48f,.4f,.79f}));
                float soft=powf(sat(a),17),hard=powf(sat(a),143)+.6f*powf(sat(b),370);
                c+=V(1,.94f,.92f)*(soft*(s.id==2?19:48)+hard*(s.id==4?206:46));
                c+=V(64,42,42)*powf(sat(dot(n,norm({.76f,.23f,.55f}))),40);
            }
            img[i]=c;
        }
    }
    // A spring detent snaps into the edge of the glass after the final selection.
    void confirm(){
        float f=ease(122,133,frame)+.095f*bell((frame-133)/2.65f)-.03f*bell((frame-138)/1.7f);
        if(f<.02f)return;
        V p=plate({focus+89,-83,170});
        Placement t{R*ry(-.32f*(1-f))*rz((f-1)*.43f),p};
        slab(t,V(29,29,8)*f,29*f,7*f,rgb(0x3441d9),7,22);
        V a=t(V(-11,0,8)*f),b=t(V(-3,-7,8)*f),c=t(V(12,8,8)*f);
        line(a,b,3.3f*f,V(255),8);line(b,c,3.3f*f,V(255),8);
        for(int y=max(0,int(h*.5f-(p.y+62)*scale));y<min(h,int(h*.5f-(p.y-62)*scale));y++)
        for(int x=max(0,int(w*.5f+(p.x-62)*scale));x<min(w,int(w*.5f+(p.x+62)*scale));x++){
            int i=y*w+x;Hit s=hit[i];V q=(pixel(x,y,p.z)-p)/f;
            if(s.id==7){
                V n=norm(s.n);
                float k=sat(dot(n,norm({-.4f,.55f,.72f})));
                V a=s.c*(.9f+.17f*k)+V(14,32,65)*sat(.62f+.029f*q.y);
                a+=V(95,85,65)*(powf(k,10)+.27f*sq(1-n.z));
                img[i]=a;
            }else if(s.id==8)img[i]=V(253,255,255)*(.9f+.11f*sat(dot(norm(s.n),norm({-.5f,.7f,.65f}))));
            else img[i]=img[i]*(V(1)-V(.37f,.42f,.19f)*ease(45,22,len(q-V(2,-7))));
        }
    }
    void compose(){
        vector<V> surface=img;
        vector<V> frost=blur(img,8.4f);
        float radius=120+2.4f*lock+1.5f*bell((frame-128)/3);
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            int i=y*w+x;V p=pixel(x,y),q=local(p),d=q-X*focus;
            float edge=-sd(q),rad=sqrtf(sq(d.x)+sq(d.y)),rim=radius-rad;
            float lx=d.x/max(rad,.01f),ly=d.y/max(rad,.01f);
            float rd=sqrtf(sq(d.x-4)+sq(d.y+9))-radius;
            auto glint=[](float t){return .06f+.83f*powf(fabsf(t),3);};
            if(edge<-8)continue;
            float bevel=sat(1-edge/10);
            V n=norm(V(sd(q+X)-sd(q-X),sd(q+Y)-sd(q-Y),0));
            float shine=glint(-.63f*n.x+.775f*n.y);
            float streak=.5f+.5f*sinf((q.x+q.y*.91f-3*frame)*.012f);
            V c=img[i];
            V scattered=fetch(frost,x-n.x*bevel*bevel*scale*26,y+n.y*bevel*bevel*scale*26);
            scattered=mix(scattered,V(240,250,255),.24f+.064f*streak+.055f*q.y/140);
            scattered+=V(3,5,15)*bell((q.y-110)/53);
            float clearSide=.19f+.26f*shine+.35f*bell((edge+5)/1.26f);
            V side=mix(c*V(.74,.76,.91),V(255),clearSide);
            c=mix(c,side,ease(-8,-7,edge));
            c=mix(c,scattered,ease(-.45f,.35f,edge));
            c=mix(c,V(255),(.31f+.59f*shine)*bell((edge-.9f)/1.4f)+.13f*bell((edge-4)/3));
            c+=V(2.5f*(hash(x,y)-.5f));
            float sh=(.21f*ease(21,-5,rd)+.19f*ease(6,-6,rd))*(1-ease(0,11,rim));
            c=c*(V(1)-V(1.04f,.94f,.42f)*sh);
            if(rim>-4){
                // A shallow convex window. The clear view bows into a strong curved lip.
                float r=rad/radius, bend=1.f-.145f*lock-.013f*r*r;
                bend-=.051f*ease(8,1,rim);
                V sample=plate(X*focus+d*bend);float sx=w*.5f+sample.x*scale-.5f,sy=h*.5f-sample.y*scale-.5f;
                V lens=fetch(surface,sx,sy);
                float t=-.625f*lx+.7806f*ly, k=glint(t);
                float ref=bell((d.y-.62f*d.x-100-32*sinf(frame*.055f))/28);
                float ld=.018f+.109f*ref+.071f*powf(sat(r),4);
                lens=mix(lens,V(251,254,255),ld);
                lens=lens*V(.996f,1.01f,1.04f);
                lens+=V(6,8,18)*powf(sat(r),5);
                V edgeColor=mix(fetch(frost,sx,sy)*V(.80,.84,1.f),V(255),.15f+.61f*k);
                c=mix(c,edgeColor,ease(-3,-1.5f,rim));
                c=mix(c,lens,ease(4.4f,6.4f,rim));
                c=mix(c,V(255),(.37f+.52f*k)*bell((rim-.06f)/1.4f)+(.26f+.56f*sat(-t))*bell((rim-6.5f)/1.1f));
                c+=V(42,39,27)*bell((rim-3)/2.8f)*powf(sat(t),6);
                c+=V(38,33,24)*bell((rim-8)/1.85f)*powf(sat(t-.02f),12);
            }
            img[i]=c;
        }
    }
};
int main(int argc,char** argv){
    if(argc!=6)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),n=atoi(argv[5]);
    for(int i=f;i<f+n;i++){
        int aa=2;Selector scene(w*aa,h*aa,i);
        scene.expose();scene.compose();scene.confirm();
        if((i>13&&i<38)||(i>56&&i<79)||(i>96&&i<123)){
            // A short shutter keeps the fast part of the glide continuous.
            for(float delta : {-.16f,.16f}){
                Selector pass(w*aa,h*aa,i+delta);
                pass.expose();pass.compose();pass.confirm();
                for(size_t k=0;k<pass.img.size();k++)scene.img[k]+=pass.img[k];
            }
            for(auto &c:scene.img)c=c/3;
        }
        scene.write(aa,1.1f);
    }
}
