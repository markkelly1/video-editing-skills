#pragma once
namespace d{
using namespace kitchen;
constexpr int floors=6;
constexpr float rx=56,rz=37,step=21.8f,base=6.f,thick=7.4f;
constexpr V caramel=rgb(0xe78a28),custard=rgb(0xffdf9b),cacao=rgb(0x5b2616),milk=rgb(0xfff6e8),bronze=rgb(0xc99448);
struct Slice{
    float t,pressure;
    float x[floors],y[floors],slip[floors];
    Slice(float f):t(f),pressure(window(18,42,48,72,t)){
        x[0]=-32;y[0]=base;slip[0]=0;
        for(int i=1;i<floors;i++){
            float when=42+(floors-1-i)*11;
            float a=S(when,when+16,t),jolt=g(t,when+16,4.8f);
            slip[i]=14.9f*a+2.71f*jolt+pressure*1.12f;
            x[i]=x[i-1]+slip[i];
            y[i]=y[i-1]+step-.95f*pressure-.85f*jolt-.31f*a;
        }
    }
    float crumb(int j,float u,float v)const{
        return .43f*sn(.061f*u+v*.11f+j)*sn(u*.16f+v*.08f)+.31f*ns(u*.21f,v*.26f,j)+.2f*ns(u*.61f,v*.81f,j);
    }
    float roof()const{return y[floors-1]+thick+1.5f;}
};
void puff(Stage&s,const Slice&c,int i){
    Local tray(s,pose({c.x[i],c.y[i],0}));
    float light=noise(i,17);
    V toast=mix(rgb(0xc56919),rgb(0xed9b37),light);
    if(s.control){
        rounded(s,{0,thick*.5f,0},{rx,thick*.5f,rz},.22f,toast,ARCH,40,18);
        return;
    }
    box(s,{0,thick*.5f,0},{rx-2.2f,thick*.44f,rz-2.2f},rgb(0x944117),MATTE);
    for(int j=0;j<2;j++)s.grid(55,31,GEM,[&](float u,float v){
        float x=rx*(2*u-1),z=rz*(2*v-1);
        float h=c.crumb(i,x,z);
        return Point({x,j*thick+h,z},toast,x+i*77,z);});
    for(int side=0;side<4;side++){
        float l=side%2?rz:rx,d=side%2?rx:rz;
        V tangent=yaw(X,.5f*pi*side),facing=yaw(Z,.5f*pi*side);
        int count=side%2?60:90;
        for(int j=0;j<9;j++){
            // Thin curls with a folded-over return at the outer edge.
            s.grid(count,4,HAIR,[&](float u,float v){
                float x=l*(2*u-1),seed=31*i+j*3+side*57;
                float r=ns(.43f*x,seed),wave=ns(.14f*x,seed+8),f=ns(x*1.2f,seed+63);
                float curl=1.15f*wave+.67f*r+.45f*f;
                float h=j*(thick/8)+.6f*c.crumb(i,x,d)+.48f*wave+.21f*f;
                h+=(v-.5f)*1.02f+sn(pi*v)*(.23f+.46f*wave);
                float z=d-2.8f+sn(pi*v)*(3.1f+curl);
                V tint=mix(rgb(0x9a3a09),rgb(0xffbe52),.47f+.27f*r+.19f*wave+.12f*f);
                tint*=.77f+.38f*v+.21f*sn(pi*v);
                return Point(tangent*x+facing*z+Y*h,tint,x+seed*7,6*v+j*13);});
        }
        for(int j=0;j<39;j++){
            float x=randpm(i*4+side,j)*l,h=noise(i,j,side)*thick;
            V p=tangent*x+facing*(d+noise(j,18)*1.4f)+Y*h;
            Frame f=pose({},pi*.5f*side,.31f*randpm(j,81),.38f*randpm(j,45));
            V r={.39f+2.29f*noise(j,i),.12f+.43f*noise(j,8),.67f+.57f*noise(j,13)};
            s.egg(p,r,mix(caramel,rgb(0xffce6f),noise(j,35)),HAIR,7,4,f);
        }
    }
}
void cream(Stage&s,const Slice&c,int i){
    float z0=c.y[i]+thick-.4f,h=c.y[i+1]-z0+.45f,delta=c.slip[i+1];
    float squeeze=step-thick-h;
    // A core of custard and rows of piped shells sharing moving contact points.
    for(int r=0;r<3;r++)for(int j=0;j<6;j++){
        float x0=c.x[i]+(j-2.5f)*17.64f+1.26f*randpm(j,i,r),z=(r-1)*23.64f+1.37f*randpm(j,r,i);
        float turn=j*.39f+i*.86f+r*.22f,seed=i*7+r*3+j;
        s.grid(26,12,CREAM,[&](float u,float v){
            float a=u*tau+.57f*v+turn;
            float w=.74f+.27f*powf(pos(sn(v*pi)),.64f)+.076f*sn(v*2*pi);
            w+=.074f*sn(8*a+3*v)+.031f*sn(5*a-v*2)+.038f*randpm(seed,19);
            float off=delta*(.11f+.78f*smooth(v))+1.12f*sn(v*pi+turn);
            float x=x0+off+(10.78f+squeeze*.56f)*w*sn(a);
            float zz=z+(13.2f+squeeze*.86f)*w*cs(a);
            float yy=z0+v*h+.29f*sn(a*2+turn+v*3);
            float rim=S(.01f,.29f,v)*S(.998f,.73f,v);
            V col=mix(rgb(0xf8be68),rgb(0xffecbc),.26f+.7f*rim+.08f*sn(turn+a));
            return Point({x,yy,zz},col,u*68+seed*17,v*21);},true);
    }
}
void glaze(Stage&s,const Slice& c){
    Local cap(s,pose({c.x[floors-1],c.roof(),0}));
    s.grid(98,61,SILK,[&](float u,float v){
        float x=(2*u-1)*rx,z=(2*v-1)*rz;
        float edge=.62f*(p16(abs(2*u-1))+p16(abs(2*v-1)));
        float h=.16f*sn(x*.21f+z*.12f)+.19f*ns(x*.14f,z*.12f)-edge;
        return Point({x,h,z},cacao,x,z);});
    for(int k=0;k<4;k++){
        float l=k%2?rz:rx,d=k%2?rx:rz;
        V tangent=yaw(X,.5f*pi*k),front=yaw(Z,.5f*pi*k);
        s.grid(74,7,WAX,[&](float u,float v){
            float x=l*(2*u-1),z=d+.7f*sn(pi*v);
            float length=1.94f+.62f*ns(x*.16f,k)+
                (k==0?6.8f*g(x,14,2.3f)+3.2f*g(x,-33,4.3f)+5.3f*g(x,39,3.6f):1.44f);
            return Point(tangent*x+front*z-Y*(length*v+.41f),cacao,x,v);});
    }
}
void fork(Stage&s,const Slice& c){
    float t=c.t,fall=S(80,125,t),dip=window(11,34,103,124,t);
    float x=c.x[floors-1]-38-26*(1-S(0,37,t)),y=c.roof()+18*(1-S(4,30,t))-4.8f*dip-.23f*fall;
    float theta=2.46f-.32f*S(14,51,t)-2.098f*fall+.057f*g(t,128,2.6f);
    float turn=.22f+.21f*sn(.051f*t)-.16f*fall;
    Local instrument(s,pose({x,y,8},turn,0,theta).child(pose({},0,(1-fall)*1.22f)));
    for(int j=0;j<4;j++){
        float z=(j-1.5f)*7.4f;
        s.grid(14,21,GLASS,milk,12,34,[&](float v,float u){
            float r=(.41f+1.86f*powf(u,.77f))*sqrt(sat(23*u));
            float a=v*tau;
            return V(34*u,1.21f*sn(pi*u)+r*.81f*sn(a),z*(1-.08f*u)+r*cs(a));},true);
    }
    sweep(s,47,21,GLASS,milk,[&](float u){return V(30+72*u,1.46f+2.2f*sn(u*3.6f)-1.4f*cs(u*5.8f),0);},
        [&](float u){
            float w=cue(u,{{0,.89f},{.074f,3},{.2f,2.8f},{.34f,3.2f},{.65f,3.8f},{.88f,4.3f},{1,.01f}});
            float z=cue(u,{{0,10.6f},{.1f,11.6f},{.34f,4.3f},{.56f,5.3f},{.89f,9},{1,.01f}});
            return V(w,z);},Z);
    for(int j=0;j<2;j++)band(s,{58+2.6f*j,4.1f,0},Y*3.3f,Z*4.9f,.52f,bronze,METAL,22,5);
}
void flakes(Stage&s,const Slice& c){
    if(s.control)return;
    for(int j=0;j<135;j++){
        int i=1+(j%5);
        float onset=52+(floors-1-i)*11+noise(j,3)*7;
        float u=pos(c.t-onset);if(!u)continue;
        float h=c.y[i]+1.2f+noise(j,54)*4.2f;
        float time=sqrt((h-base)/.26f);
        float x=-32-rx+13+6*noise(j,4)-(1.19f+.66f*noise(j,5))*min(u,time);
        float z=(j%3?1:-1)*(rz-6*noise(j,9)+u/(1+.041f*u)*(1+noise(j,47)));
        float y=h-.26f*sq(u);
        if(u>time){
            float b=pos(u-time);
            y=base+.31f+abs(sn(b*.46f))*expf(-b*.16f)*8;
        }
        float r=.32f+1.72f*noise(j,49),angle=randpm(j,33)*min(u,time)*.54f*S(17,0,u-time);
        s.egg({x,y,z},{r,.31f,r*.71f},mix(caramel,rgb(0xffdd8a),noise(j,53)),HAIR,8,4,pose({},j,angle,.55f*angle));
    }
}
void run(Stage&s){
    Slice c(s.t);
    float pull=S(9,133,s.t);
    V target={-33+37*pull,74-7*pull,0};
    V eye=target+V(86-215*pull,121-34*pull+111*S(99,143,s.t),348-21*pull);
    s.cam=View(s.W,s.H,eye,target,1.117f-.023f*pull,{-.05f+.054f*pull,1,0});
    s.def=rgb(0x31160e);
    Set k{s};k.lamp(197,{-257,294,193},{0,73,0},1.61f,1440);
    k.ambient=.72f;k.sky={.66f,.59f,.56f};k.bounce={.51f,.29f,.19f};k.power=.84f;k.kicker={1,.63f,.37f};
    plane(s,{0,0,0},X*1220,Z*1051,rgb(0x372019),WALL,10,12);
    plane(s,{0,178,-456},X*1040,Y*342,rgb(0x371710),WALL);
    rod(s,{0,1,0},{0,6,0},159,rgb(0x492620),STEEL,119);
    band(s,Y*6,X*149,Z*149,1.35f,bronze,METAL,129,6);
    for(int i=0;i<floors;i++){puff(s,c,i);if(i+1<floors)cream(s,c,i);}
    glaze(s,c);fork(s,c);flakes(s,c);
    if(!s.control)for(int i=0;i<130;i++){
        float x=randpm(i,4)*128,z=randpm(i,8)*72;
        if(x>-92&&x<27&&abs(z)<41)continue;
        float r=.29f+1.26f*noise(i,47);
        s.egg({x,6.31f,z},{r,.48f,r*.66f},caramel,HAIR,6,4,pose({},i,.43f*randpm(i,49)));
    }
    k.finish([&](Surface q,float vis,float ao,int x,int y){
        V p=q.p,r=reflect(-q.view,q.n),tint=q.c;
        float u=q.u,v=q.v;
        if(q.mat==WALL||q.mat==STEEL){
            if(p.z<-200||q.mat==WALL){
                return mix(rgb(0x180e10),rgb(0x5c2617),g(p.x,-129,279)*g(p.y,117,150));
            }
            float spot=g(p.x,-46,67)*g(p.z,0,51),n=marble(p.x*.16f,p.z*.24f);
            return k.shade(q,tint*(.91f+.17f*n),vis,ao*(1-.69f*spot),.15f,.038f);
        }
        if(q.mat==METAL)return tint*(.87f+.41f*sn(7*r.x+11*r.z))+gray(66*pos(r.y));
        if(q.mat==HAIR||q.mat==GEM){
            float n=ns(u*1.73f,v*2.42f),b=ns(u*.23f,v*.83f,1);
            tint*=.93f+.23f*n+.19f*b-.19f*S(.53f,.88f,n+.39f*b);
            q.n=unit(q.n+V(n,b,-n)*.21f);
            return k.shade(q,tint,vis,ao,.21f,.047f,.49f);
        }
        if(q.mat==CREAM){
            float n=ns(u*2.24f,v*2.15f);
            tint*=1+.025f*n-.38f*S(.76f,.93f,n);
            return k.shade(q,tint*.962f,vis,ao,.19f,.136f,.69f);
        }
        if(q.mat==SILK||q.mat==WAX){
            if(q.mat==SILK){
                float f=.092f*v+.46f*sn(.26f*u+.13f*sn(.18f*v));
                float a=abs(frac(f)-.5f);
                tint=mix(cacao,rgb(0xffefce),S(.105f,.063f,a));
            }
            return k.shade(q,tint,vis,ao,.39f,.61f,.19f)+gray(47*g(r.y,.22f,.086f)*g(r.x,.45f,.57f));
        }
        return k.shade(q,tint,vis,ao,q.mat==GLASS?.48f:.11f,q.mat==GLASS?.44f:.08f,.21f);
    });
    k.lens(len(eye-target)-17,43,51,.056f,.052f);
}
}
