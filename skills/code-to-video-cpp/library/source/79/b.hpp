#pragma once
namespace b{
constexpr V key=rgb(0x15102b),ivory=rgb(0xfffae5),blue=rgb(0x2140cf),gold=rgb(0xffdc0d),aqua=rgb(0x00d3d9),red=rgb(0xff274c),lilac=rgb(0xeb74eb);
constexpr V paint[]={red,gold,aqua,blue},spot[]={gold,red,blue,red},acc[]={blue,blue,red,gold};
constexpr float L=100.f,D=57.f,R=26.f,H=85.f,space=218;
float soft(float d,float tolerance=.43f){return S(tolerance,-tolerance,d);}
float fillet(float x,float z,float a,float b,float r){
    x=abs(x)-(a-r);z=abs(z)-(b-r);return rad(pos(x),pos(z))+min(max(x,z),0.f)-r;
}
V perimeter(float u,float delta=0){
    // Four quadrants with straight flats and rounded ends.
    float q=frac(u)*4;int k=int(q);float w=(k%2==0?frac(q):1-frac(q)),a=S(.47f,.79f,w)*pi*.5f;
    float x=(L-R)*lin(0,.47f,w)+(R+delta)*sn(a),z=(D-R)*(1-lin(.79f,1,w))+(R+delta)*cs(a);
    return V(k<2?x:-x,0,(k==0||k==3)?z:-z);
}
float hull(float x){
    float u=sat((x+38)/99);
    return (6+16.5f*powf(pos(sn(pi*powf(u,1.38f))),.62f))*sqrt(sat((61-x)*.22f));
}
float centre(float x){return 1.9f*cs((x-15)*.057f);}
float fin(float x){return 14*pos(sn(pi*lin(-17,16,x)));}
V emblem(float x,float y,int id){
    float u=x,v=y-centre(u);
    V fill=spot[id];
    float wall=max(max(abs(v)-hull(u),-38-u),u-61);
    float tail=max(max(abs(v)-6-(-u-37)*.65f,u+34),-u-57-abs(v)*.55f);
    float spine=max(max(v-hull(u)-fin(u),hull(u)-v-4),abs(u+.5f)-16.5f);
    float d=min({wall,tail,spine});
    float wing=rad((x-11+.78f*y)/13,(y+8)/5.4f);
    float eye=rad(x-40,y-5);
    float gill=abs(rad(x-57,y)-32);
    if(d>2.6f)return paint[id];
    V c=(v>9?acc[id]:(v<-8?ivory:fill));
    if(tail<1||spine<1)c=fill;
    float line=abs(v+1.4f+1.6f*sn(.37f*x));
    if(x<-38&&abs(v)>.16f*(-x-37)+2)c=acc[id];
    if(x>-29&&x<21&&line<1.07f)c=key;
    if(wing<1.18f)c=wing>1?key:acc[id];
    if(eye<9.2f)c=eye>7.6f?key:(eye>4.8f?ivory:key);
    if(rad(x-38,y-3)<1.57f)c=ivory;
    if(x>17&&gill<1.1f)c=key;
    if(x>49&&abs(v+4-.24f*(x-50))<1.3f)c=key;
    if(x<-7&&x>-37&&v>2&&v<hull(x)-3){
        float r=rad(frac((x+2)/6)-.5f,frac(v/6)-.5f);
        c=mix(c,key,S(.235f,.15f,r));
    }
    return mix(mix(paint[id],key,soft(d-1.84f)),c,soft(d+.55f-.53f*sn(x*.04f)-.52f*cs(v*.08f)));
}
// A developed sheet rolled without stretching. Each x station follows a circular bend.
struct Peel{
    float dir,amount;
    float edge(float z)const{return L-R+sqrt(pos(sq(R-1.9f)-sq(pos(abs(z)-(D-R)))));}
    Frame at(float x,float z)const{
        float d=dir*x,left=-L+3,cut=L-amount*188,theta=max(0.f,d-cut)/34;
        float p=min(d,cut)+34*sn(theta),h=34*(1-cs(theta));
        return pose(V(p*dir,H+1+h,z),0,0,theta*dir);
    }
};
void can(Stage&s,int id,float dir,float lever,float peel,bool live){
    V plate=paint[id];
    s.grid(76,live?38:9,CLOTH,[&](float u,float v){
        V p=perimeter(u,live?.73f*cs(v*12*tau):0)+Y*(H*v);return Point(p,{float(id),0,0},p.x,p.y);
    },true);
    for(float h:{1.f,H}){
        for(int j=0;j<2;j++)s.tube(92,8,METAL,j?ivory:key,[&](float u){return perimeter(u,j?.7f:.1f)+Y*(h+(j?1.6f:0));},j?2.f:3.1f,Y);
    }
    if(live){
        s.grid(72,9,WAX,[&](float u,float v){
            V p=perimeter(u)*v;
            return Point(p+Y*(H-6+sn(p.z*.37f+p.x*.085f+s.t*.35f)*1.3f*v),aqua,u,v);
        },true);
    }
    Peel bend{dir,peel};
    s.grid(live?54:14,24,SILK,[&](float u,float v){
        float z=(D-1.55f)*(2*v-1),x=bend.edge(z)*(2*u-1);
        Frame a=bend.at(x,z);return Point(a.p,{float(id),peel,0},x,z);});
    if(live){
        for(float z:{D-2,-D+2})s.tube(50,6,METAL,key,[&](float u){return bend.at((2*u-1)*bend.edge(z),z).p;},1.5f,Z);
    }
    Frame pivot=bend.at(48*dir,0);
    Local tab(s,pivot.child(pose({0,3,0},dir>0?0.f:pi,0,lever*1.37f)));
    band(s,{17,0,0},X*17,Z*13,4.2f,ivory,METAL,30);
    band(s,{17,.98f,0},X*16,Z*12.5f,2.f,key,METAL,25);
    rounded(s,{0,0,0},{10,1.5f,11},.52f,ivory,METAL,12,6);
    rod(s,{0,-.6f,0},{0,3.4f,0},4.4f,key,METAL,14);
    disk(s,{0,3.5f,0},X*2.8f,Z*2.8f,ivory,METAL,12);
}
void liveFish(Stage&s,float t){
    float q=(t-47)/52,reach=sat((q-.08f)/.84f),k=smooth(reach);
    float x=space*(k-.5f),h=35+178*4*q*(1-q);
    float angle=atan2f(712*(1-2*q),max(13.f,space*6*reach*(1-reach)/.84f));
    if(h<-55)return;
    float kick=sn(17*q),arc=S(.0f,.15f,abs(q-.5f));
    Local flight(s,pose({x,h,5+11*sn(pi*reach)},.06f*cs(8*q),.37f*sn(q*tau),angle));
    auto posn=[&](float x,float y,float z){
        float f=sat((28-x)/99);
        return V(x,centre(x)+y+(-20*f*f*(.43f+.57f*sn(14*q))+4*sq(x*.017f))*arc,z+19*sq(f)*kick*arc);
    };
    s.grid(52,36,STEEL,[&](float u,float v){
        float x=-38+99*u,r=hull(x),a=tau*v;
        return Point(posn(x,r*sn(a),r*.64f*cs(a)),ivory,x,r*sn(a));
    },false,true);
    for(float d:{-1.f,1.f}){
        s.grid(17,10,HAIR,[&](float u,float v){
            float y=d*(u*(6+21*v)+v*2),x=-36-21*v-11*u*v;
            return Point(posn(x,y,4*sn(22*q)*u*u),u>.41f?aqua:blue,u,v);});
        for(int i=0;i<4;i++){
            float u=.13f+i*.25f;
            s.tube(12,5,LINE,key,[&](float v){
                return posn(-36-21*v-11*u*v,d*(u*(6+21*v)+v*2),4*sn(22*q)*u*u);
            },i==3?1.1f:.58f);
        }
        s.grid(24,7,HAIR,[&](float u,float v){
            float x=-17+33*u,vp=hull(x)-3+(fin(x)+3)*v;
            return Point(posn(x,vp,d*1.8f*(1-v)),v>.5f?gold:blue,u,v);});
        s.tube(20,7,LINE,key,[&](float u){float x=-17+33*u;return posn(x,hull(x)+fin(x),0);},1.18f);
        auto side=[&](float x,float y){return posn(x,y,d*(.64f*sqrt(pos(sq(hull(x))-y*y))+.49f));};
        V eye=side(40,4);
        s.egg(eye,{9.2f,9.4f,4.5f},key,LINE);
        s.egg(eye+Z*(1.4f*d),{7.9f,7.9f,4.2f},ivory,LINE);
        s.egg(eye+V(1,0,4*d),{5.4f,5.4f,3},key,LINE);
        s.egg(eye+V(-1,2,7*d),{1.8f,1.8f,.7f},ivory,LINE,10,6);
        s.tube(22,6,LINE,key,[&](float u){
            float y=(2*u-1)*17;return side(25+7*sq(y/17),y);},1.12f);
        s.tube(14,6,LINE,key,[&](float u){return side(49+11*u,-4+3*u+1.2f*sn(pi*u));},1.01f);
        s.grid(14,8,HAIR,[&](float u,float v){
            V p=side(18-25*u,-4+v*7-10*u);
            p.z+=d*(2+u*8);
            return Point(p+Y*((v-.5f)*8*sn(pi*u)),v>.6f?aqua:blue,u,v);});
    }
}
void splash(Stage&s,float x,float t,float scale){
    for(int j=0;j<17;j++){
        float q=(t-5*noise(j,6))/(14+12*noise(j,8));if(q<0||q>=1)continue;
        float a=j*2.4f,r=(18+q*64)*scale,h=4*q*(1-q)*(22+53*noise(j,21))*scale,sz=(2+3*noise(j,5))*sqrt(sn(pi*q));
        V p(x+r*cs(a),H-5+h,r*.56f*sn(a));
        s.egg(p,{sz,sz*(1+2*abs(1-2*q)),sz},j%3?aqua:ivory,GLINT,12,8,pose({},0,0,-.6f*cs(a)*(1-2*q)));
    }
}
void run(Stage&s){
    float t=s.t,reveal=S(1,61,t),out=S(101,151,t);
    float advance=238*(1-reveal)-248*out;
    s.cam=View(s.W,s.H,{-110+194*S(1,141,t),254+38*cs(t*.052f),652-76*g(t,73,33)},{1,104+35*g(t,72,23),0},1.09f+g(t,72,36)*.041f,{-.067f+.124f*S(1,140,t),1,0});
    s.shadows(1250,{-529,781,483},{0,85,0},.91f);s.def=key;
    for(int k=-1;k<5;k++){
        float z=-k*134,y=97*k;
        box(s,{0,y-54,z},{1490,53.9f,66},key,WALL);
        for(int j=-5;j<=4;j++){
            float x=(j+.5f)*space+advance+k*27;
            if(abs(x)>650)continue;
            int id=(j+1+2*k+16)%4;
            bool live=k==0&&(j==-1||j==0);
            float f=t-(j==0?9:0),shut=j==0?109:106;
            float lever=live?(S(17,39,f)-S(shut-2,shut+8,t)):0;
            float peel=live?(S(30,55,f)-S(shut-13,shut,t)+.047f*g(t,shut+2,1.6f)):0;
            Local tin(s,pose({x,y,z}));
            can(s,id,j==-1?1:-1,lever,peel,live);
        }
    }
    {
        Local belt(s,pose({advance,0,0}));
        if(t>39&&t<107)liveFish(s,t);
        splash(s,-space*.5f,t-48,1);splash(s,space*.5f,t-88,1.17f);
    }
    s.develop([&](Surface q,int x,int y){
        V n=q.n,v=q.view;
        float d=dot(n,unit(s.light.f.p-q.p)),vis=s.visibility(q.p,.98f);
        float rim=crease(s,x,y,.006f,max(1,int(s.W*.00145f)));
        if(q.mat==WALL)return key;
        if(q.mat==LINE)return q.c;
        V c=q.c;
        if(q.mat==CLOTH||q.mat==SILK){
            int id=clamp(int(q.c.x+.5f),0,3);
            if(s.control){
                float ripple=q.mat==CLOTH?cs(q.v*1.5f):cs(fillet(q.u,q.v,L,D,R)*.41f);
                V r=reflect(-v,n);
                c=rgb(0xb8bac3)*(.62f+.14f*ripple+.36f*pos(d)+.16f*sn(r.x*12+r.y*16)+.11f*ns(q.u*.1f,q.v*4));
                c*=.71f+.29f*vis;
            }else if(q.mat==SILK){
                float z=fillet(q.u,q.v,L,D,R);
                c=z<-9?paint[id]:z<-5?ivory:key;
                if(z<-12){
                    float u=(q.u+14)*.011f;
                    c=emblem(q.u*.96f+9,-q.v,id);
                    if(abs(q.u)>66&&abs(q.v)<25&&frac((q.u+q.v*.46f)*.116f)<.39f)c=acc[id];
                }
                if(vis<.3f)c=mix(c,acc[id],.4f);
                if(d<.03f)c=mix(c,key,.22f);
            }else{
                float a=q.u,b=q.v-H*.5f;
                c=paint[id];
                if(abs(b)>35)c=abs(b)>39?spot[id]:key;
                else if(q.p.z+134.f*int(roundf(q.p.y/97-.42f))>49){
                    c=emblem(a,b,id);
                    if(abs(a)>72)c=frac((a-b*.31f)/8)<.32f?acc[id]:paint[id];
                }else c=abs(b)>26?key:spot[id];
                if(abs(a)>L-24&&abs(b)<34&&frac(b/7)<.34f)c=mix(c,key,.4f);
                if(d<.2f)c=mix(c,key,.18f);
                c=mix(c,key,.19f*S(.54f,.05f,vis)*S(20,32,abs(b)));
            }
        }else if(q.mat==METAL){
            V r=reflect(-v,n);
            c=s.control?gray(141+71*sn(14*r.y+6*r.x)+27*d):q.c.x<90?key:(sn(9*r.x+13*r.y)>.04f?ivory:rgb(0x71c1f2));
        }else if(q.mat==STEEL){
            V r=reflect(-v,n);
            float f=sn(13*r.y-6*r.x);
            c=q.v>10?blue:(q.v>4?aqua:ivory);
            if(q.v<-10)c=rgb(0x8fb8f2);
            if(f>.69f)c=mix(c,ivory,.91f);
            if(q.u<21&&q.u>-32&&abs(q.v+1+sn(.37f*q.u)*1.6f)<1.17f)c=key;
            if(q.v>2&&q.u<24&&q.u>-29&&rad(frac(q.u/6)-.5f,frac(q.v/6)-.5f)<.18f)c=key;
        }else if(q.mat==WAX)c=d>.67f?aqua:blue;
        return mix(c,key,rim*.96f);
    });
    // A double trapping edge around the free silhouette keeps it legible against the repeated inks.
    if(t>43&&t<106){
        vector<float> dist(s.w*s.h,99),z(s.w*s.h,0);
        for(int y=0;y<s.H;y++)for(int x=0;x<s.W;x++){
            auto h=s.hits[y*s.W+x];int k=x/s.ss+(y/s.ss)*s.w;
            if(h.t<0)continue;
            auto m=s.tri[h.t].mat;
            if(m==LINE||m==STEEL||m==HAIR){dist[k]=0;z[k]=h.depth;}
        }
        for(int sign:{1,-1})for(int j=1;j<s.h-1;j++){
            int y=sign>0?j:s.h-1-j;
            for(int i=1;i<s.w-1;i++){
                int x=sign>0?i:s.w-1-i,k=x+y*s.w;
                for(int d:{-sign,-sign*s.w,-sign*s.w-sign,-sign*s.w+sign}){
                    float a=dist[k+d]+(abs(d)==1||abs(d)==s.w?1.f:1.41f);
                    if(a<dist[k]){dist[k]=a;z[k]=z[k+d];}
                }
            }
        }
        for(int i=0;i<s.w*s.h;i++)if(dist[i]&&s.z[i]<z[i]*1.05f){
            float d=dist[i]*1024/s.w;
            s.color[i]=mix(s.color[i],mix(key,ivory,S(2,3,d)),S(5.6f,4.2f,d));
        }
    }
    grain(s,3.4f,.012f);
}
}
