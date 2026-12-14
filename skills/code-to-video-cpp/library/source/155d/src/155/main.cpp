#include "stage.hpp"
// Tuck-end citrus soap carton. The same material coordinates meet across
// the three hinges at the printed corner. Everything on the carton is ink.
using namespace art;
enum M{LINER=2,SIDE,LID,TOP,BOTTOM,BEVEL,BAR,STAMP,EAR,TUCK,BASE};
const V cream=rgb(0xffefcf),teal=rgb(0x00584d),ink=rgb(0x013f3a),orange=rgb(0xff701a);
constexpr float A=1.35f,B=.84f,D=.84f,T=.013f;
float length2(float x,float y){return sqrtf(x*x+y*y);}
float rect(float x,float y,float a,float b){return max(abs(x)-a,abs(y)-b);}
float type(float x,float y){
    // Lettering cut to this one width and cap height.
    float d=3;
    x+=.735f;
    d=min(d,rect(x,abs(y)-.215f,.202f,.049f));
    d=min(d,max(abs(.762f*x-.585f*y)-.055f,rect(x,y,.202f,.222f)));
    x-=.502f;
    d=min(d,rect(x+.146f,y,.057f,.263f));
    d=min(d,rect(x-.016f,abs(y)-.215f,.176f,.049f));
    d=min(d,rect(x-.005f,y,.147f,.048f));
    x-=.48f;
    for(int k:{-1,1}){
        float a=x*k,b=y*k;
        float R=length2(.83f*a,b-.106f);
        if(b>=.106f+.303f*a||a<.0f)d=min(d,abs(R-.106f)-.054f);
        d=min(d,length2(a-.120f,b-.145f)-.052f);
    }
    x-=.465f;
    d=min(d,rect(x,0+y,.058f,.26f));
    d=min(d,rect(x,abs(y-.214f),.204f,.05f));
    return d;
}
V fruit(V c,float x,float y,float r){
    x/=r;y/=r;
    float d=length2(x,y);
    if(d>1.007f)return c;
    V pulp=orange;
    float a=atan2f(y,x)+.17f;
    float rot=frac(a*10.f/tau+.5f)-.5f;
    float e=abs(rot)*tau/10;
    float margin=d*sn(pi/10-e);
    float line=.027f+.034f*bell((d-.843f)*23)+.029f*bell((d-.135f)*18);
    float segment=S(line-.004f,line+.004f,margin)*window(.122f,.132f,.839f,.852f,d);
    float v=cosf(floorf(a*10/tau+.5f)*2.89f);
    pulp=mix(rgb(0xffe391),mix(rgb(0xfe7914),rgb(0xff9a12),v*.48f+.51f),segment);
    pulp=mix(pulp,rgb(0xf55817),S(.886f,.898f,d));
    pulp=mix(pulp,rgb(0xff831a),S(.916f,.926f,d));
    return mix(c,pulp,S(1.003f,.994f,d));
}
V petal(V c,float x,float y,float angle,float size,V tint){
    float u=(x*cs(angle)+y*sn(angle))/size;
    float v=(-x*sn(angle)+y*cs(angle))/size;
    float edge=.285f*(1-sq(2*u-1));
    if(abs(v)>edge)return c;
    return mix(tint,tint*.73f,S(.01f,-.01f,v-.057f*sn(pi*u)));
}
V sprig(V c,float x,float y){
    c=petal(c,x,y,2.64f,.50f,rgb(0x8cc653));
    c=petal(c,x,y,3.51f,.36f,rgb(0x56bf78));
    float a=atan2f(y,x),r=length2(x,y);
    if(r<.105f+.021f*cs(5*a))c=r<.029f?orange:cream;
    return c;
}
V artwork(float x,float y){
    V c=teal;
    c=fruit(c,x-1.136f,y+.145f,.73f);
    c=fruit(c,x+1.35f,y-.782f,.432f);
    c=petal(c,x-.95f,y-.53f,2.87f,.672f,rgb(0x65b862));
    c=petal(c,x-.937f,y-.539f,.59f,.379f,rgb(0xcce668));
    c=sprig(c,x+.761f,y+.605f);
    c=sprig(c,x-1.64f,y-.44f);
    if(x> -1.23f&&x<.344f&&abs(y)<.345f){
        float d=type((x+.432f)*1.284f,(y-.027f)*1.25f);
        c=mix(c,cream,S(.006f,-.006f,d));
    }
    if(abs(x+.425f)<.71f&&abs(y+.312f)<.01f)c=rgb(0xeca83d);
    if(abs(y+1.221f)<.22f){
        float u=frac((x+.16f)/.43f);
        float d=length2((u-.5f)*.43f,y+1.221f);
        if(d<.094f)c=d<.061f?teal:rgb(0xffac37);
        c=petal(c,(u-.5f)*.43f-.049f,y+1.16f,-.53f,.176f,rgb(0x8ecf6b));
    }
    return c;
}
struct Pack{
    Stage&s;float f,turn,zoom,fold,tilt;
    V key;
    Pack(Stage &s,float f):s(s),f(f){
        turn=S(-11,145,f);
        zoom=S(42,116,f);
        fold=S(46,99,f);
        tilt=S(-8,55,f);
        V centre(0,.903f*(1-S(29,100,f))-.031f,.25f+.61f*S(15,65,f)-.42f*S(69,97,f));
        V eye=centre+V(-2.18f+9.98f*turn,-11.f+5.47f*turn,10.76f+2.1f*turn);
        // As the spine rises the lid passes through a taller silhouette.
        // Widen before the lift, then follow the tip into the closing shot.
        float zoomFactor=.91f-.19f*S(8,33,f)+.35f*S(35,64,f)-.168f*S(72,111,f);
        float width=(8.61f-.60f*S(0,35,f)-3.02f*zoom)/zoomFactor;
        s.cam=View(s.W,s.H,eye,centre,len(eye-centre)/width);
        s.cam.h2+=s.H*(-.06f+.069f*S(12,34,f)-.112f*S(43,68,f)+.129f*S(69,96,f));
        key=V(-3.2f,4.3f,10.5f);
        s.shadows(1152,key,{0,0,0},1.44f);
    }
    Frame bend(Frame base,float length,float a){
        return base.child(pose({0,length,0},0,a,0));
    }
    void card(Frame F,float x,float height,int m,int k=1,float taper=0){
        Local hinge(s,F);
        auto edge=[&](float b){return x-taper*(.26f*b+.74f*S(.76f,1.f,b));};
        auto coord=[&](float u,float v,float side){
            float px=(2*u-1)*edge(v),py=height*v;
            float w=0,z=0;
            if(m==LID){w=px;z=B-py;}
            if(m==TOP){w=px;z=B+(height-py);}
            if(m==SIDE){w=k*(A+height-py);z=-k*px;}
            if(m==BOTTOM){w=-px;z=-B-height+py;}
            return Point(V(px,py,T*side),V(px,py,k),w,z);
        };
        int res=taper?18:7;
        for(int i:{-1,1})s.grid(5,res,i==1?LINER:m,[&](float u,float v){return coord(u,v,i);});
        for(int i:{0,1})for(int a:{0,1}){
            s.grid(res,1,BEVEL,[&](float u,float v){
                return coord(a?u:i,a?i:u,v*2-1);
            });
        }
    }
    void carton(){
        Frame net={{0,-B,.033f},X,Y,Z};
        card(net,A,2*B,BASE);
        for(int k:{-1,1}){
            float side=S(k<0?0:7,k<0?35:45,f);
            float dust=S(k<0?31:38,k<0?56:63,f);
            Frame F={V(k*A,0,.033f),Y*(-k),X*k,Z};
            Frame wall=bend(F,0,pi*.5f*side);
            card(wall,B-.024f,D-.036f,SIDE,k);
            Frame flap=bend(wall,D-.036f,pi*.5f*dust);
            card(flap,B-.081f,.402f,EAR,k,.112f);
        }
        float rear=S(14,56,f),front=S(29,62,f);
        Frame foot=bend(Frame{{0,-B,.033f},-X,-Y,Z},0,front*pi*.5f);
        card(foot,A-.016f,D-.022f,BOTTOM);
        Frame spine=bend(Frame{{0,B,.033f},X,Y,Z},0,rear*pi*.5f);
        card(spine,A-.009f,D,TOP);
        float cap=S(43,102,f)-.024f*g(f,104,2.82f);
        float tuck=1.064f*S(57,87,f)-.064f*S(88,106,f);
        Frame lid=bend(spine,D,cap*pi*.5f);
        card(lid,A-.008f,2*B-.033f,LID);
        Frame tongue=bend(lid,2*B-.033f,tuck*pi*.5f);
        card(tongue,A-.091f,.266f,TUCK,1,.088f);
    }
    void soap(){
        Local bar(s,pose({0,0,.399f}));
        // A moulded bar with a rolled edge and a smooth face.
        float width=1.256f,height=.729f,depth=.352f,k=.323f,b=.143f;
        auto around=[&](float u,float d,float z){
            float q=frac(u)*4;int i=min(int(q),3);
            float a=(i+S(.012f,.959f,q-i))*.5f*pi;
            return V((i==0||i==3?1:-1)*(width-k),(i<2?1:-1)*(height-k),z)+dir(a)*(k-d);
        };
        s.grid(152,27,BAR,[&](float u,float v){
            float j=roundf(v*27);
            float a=(j<14?(j/13.f-1.f):(j-14)/13.f)*pi*.5f;
            V p=around(u,b-b*cs(a),(j<14?-1:1)*(depth-b)+b*sn(a));
            return Point(p,{},p.x,p.y);
        },true);
        for(int side:{-1,1})s.grid(152,1,BAR,[&](float u,float v){
            V p=mix(V(0,0,side*depth),around(u,b,side*depth),v);
            return Point(p,{},p.x,p.y);
        },true);
        for(float r:{.403f,.364f}){
            s.tube(112,8,STAMP,{},[&](float u){return dir(u*tau)*r+Z*depth;},.012f);
        }
        for(int i=0;i<10;i++){
            float t=.21f+i*tau/10;
            s.stick(dir(t)*.058f+Z*depth,dir(t)*.36f+Z*depth,.015f,{},STAMP);
        }
    }
    V expose(Surface h,int x,int y){
        V p=h.p,n=h.n,v=h.view;
        if(h.mat==1){
            float q=(float(x)/s.W-.54f)-.68f*(float(y)/s.H-.34f);
            return mix(rgb(0xf5cba2),rgb(0xffe4b9),S(-.73f,.74f,q));
        }
        float u=h.u,t=h.v;
        V c=cream;
        if(h.mat==BAR||h.mat==STAMP){
            c=mix(rgb(0xeb9419),rgb(0xffc45b),S(-.055f,.24f,p.z));
            if(h.mat==STAMP)c=rgb(0xee9b23);
            else c+=white*(2.9f*fb(42*u,42*t));
        }else if(h.mat==LINER){
            c=cream;
            float Cx=pos(abs(p.x)-.92f),Cy=pos(abs(p.y)-.393f);
            float occl=S(.590f,.283f,length2(Cx,Cy))*S(.84f,.13f,p.z);
            c=c-V(105,126,121)*occl;
            float xx=h.c.x,yy=h.c.y;
            int i=floorf(yy/.39f);
            float a=frac(xx/.51f+.5f*(i%2))-.50f,b=frac(yy/.39f)-.50f;
            float d=length2(a,b*.76f);
            if(d<.179f)c=mix(c,rgb(0xff9528),.6f);
            if(sq((a+b-.318f)*13)+sq((a-b-.089f)*6)<1)c=rgb(0x82b875);
        }else if(h.mat==BEVEL)c=rgb(0xccac7e);
        else if(h.mat==EAR)c=rgb(0xe95c14);
        else if(h.mat==TUCK)c=ink;
        else c=artwork(u,t);
        float l=dot(n,unit(key-p)),f=dot(n,v);
        float incidence=pos(l),shadow=s.visibility(p,.023f);
        float reflect=powf(pos(dot(n,unit(v+unit(key-p)))),16);
        c=c*(.731f+.316f*incidence+.029f*pos(n.z));
        c=c*(1-.225f*(1-shadow)*S(.08f,.51f,l));
        if(h.mat==BAR||h.mat==STAMP)c+=V(25,21,18)*reflect+white*(8*sq(1-f))-V(48,57,39)*S(.24f,.04f,p.z);
        else c+=white*(1.68f*n2(h.c.x*147,h.c.y*148)+.85f*fb(36*h.c.x,31*h.c.y)+.78f*randpm(x,y)+3*reflect);
        return c;
    }
    void print(){
        carton();soap();

        s.develop([&](Surface h,int x,int y){return expose(h,x,y);});
        vector<V> mask(s.w*s.h);
        for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
            V d=s.cam.f.x*(2*x+1-s.cam.w2)+s.cam.f.y*(s.cam.h2-2*y-1)-s.cam.f.z*s.cam.lens;
            V p=s.cam.f.p-d*(s.cam.f.p.z/d.z);
            float cast=1-s.visibility(p,.004f);
            mask[y*s.w+x]=V(cast,s.z[y*s.w+x]?1.f:0.f,0);
        }
        float sc=s.w/1024.f;
        auto near=s.blur(mask,max(1,int(4*sc)),2),far=s.blur(mask,max(2,int(17*sc)),3);
        for(int i=0;i<s.w*s.h;i++){
            if(!s.z[i]){
                s.color[i]-=V(65,71,58)*(.182f*near[i].x+.611f*far[i].x);
                s.color[i]-=V(108,115,118)*near[i].y;
            }
            s.color[i]+=white*(.82f*randpm(i,96));
        }
        s.emit();
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 64;
    int w=atoi(argv[2]),h=atoi(argv[3]),a=atoi(argv[4]),k=atoi(argv[5]);
    for(int f=a;f<a+k;f++){Stage s(w,h,2,f/143.f,'a');Pack(s,f).print();}
}
