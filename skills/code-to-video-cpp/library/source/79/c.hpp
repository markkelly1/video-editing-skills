#pragma once
namespace c{
using namespace actors;
constexpr V soot=rgb(0x13111c),chalk=rgb(0xfffcf1),saffron=rgb(0xff5321),board=rgb(0xf2eee3);
struct Shape{
    float z,release,squeeze;
    float throat(float y)const{return 1075-719*g(y,562,335);}
    V warp(V p)const{
        float zz=p.z+z;
        float f=g(zz,40,324)*g(p.y,562,364);
        float wave=release*sn((zz-130)*.0051f);
        p.x*=1-.694f*f+.106f*wave;
        p.y+=f*(p.y-560)*.175f+49*release*cs(.0051f*zz)*g(p.x,0,761);
        p.z=zz+f*53*sn(p.y*.01f)+.037f*p.x;
        return p;
    }
    void cushion(Stage&s,V o,V r,float e,int idx,float tilt=0)const{
        auto base=[&](float a,float b){
            V q=r*V(spow(sn(a),e)*spow(cs(b),e),spow(sn(b),e),spow(cs(a),e)*spow(cs(b),e));
            if(idx==1){
                for(int j=-1;j<=1;j++)for(float k:{-109.f,113.f}){
                    float x=q.x-j*326,d=q.y-k;
                    q.z-=(37+4*cs(x*.076f)*cs(d*.14f))*g(x,0,72)*g(d,0,76)*S(0,54,q.z);
                }
                q.z+=26*sq(sn(a))*g(q.y,0,r.y);
            }
            if(idx==2)q.y+=21*cs(q.x*.005f)-33*g(q.x,0,163)*S(-10,58,q.y);
            if(idx==3)q.y+=69*sq(q.z/r.z);
            q.y+=4*sn(q.x*.018f)*sn(q.z*.021f);
            return o+pitch(q,tilt);
        };
        int nx=idx==1?192:128,ny=idx==1?82:60;
        s.grid(nx,ny,CLOTH,[&](float u,float v){
            // Redistribute the superellipsoid near the very flat faces.
            auto phase=[&](float u){float k=floorf(u),x=frac(u);return (k+(x<.5f?.5f*powf(2*x,1.93f):1-.5f*powf(2-2*x,1.93f)))*pi*.5f;};
            float a=phase(4*u),b=phase(2*v)-pi*.5f;
            V q=base(a,b),p=q-o;
            float uv=q.x+(idx==3?120.f:54.f)*sn(p.y/r.y*2.14f)+p.z*.21f;
            uv+=34*sn(q.x*.006f+p.y*.011f)*cs(.009f*p.z);
            return Point(warp(q),{float(idx),0,0},uv/128.f,0);
        },true);
        for(float h:{-.93f,.93f})s.tube(118,7,LINE,soot,[&](float u){return warp(base(u*tau,h));},7,Y);
        if(idx==1)for(int j=-1;j<=1;j++)for(float k:{-109.f,113.f}){
            V p=warp(o+pitch({j*326.f,k,r.z-29},tilt));
            s.egg(p,{17,17,13},soot,LINE,14,8);
            s.egg(p+Z*9,{8,8,4},chalk,LINE,10,5);
        }
    }
    void sofa(Stage&s)const{
        for(float a:{-1.f,1.f})for(float d:{-1.f,1.f}){
            V leg=warp({a*679,0,d*226});
            rod(s,leg,warp({a*651,201,d*216}),29,soot,MATTE,10,58);
            band(s,leg+Y*28,X*33,Z*33,7,chalk,LINE);
        }
        cushion(s,{0,228,0},{784,109,338},.37f,0);
        cushion(s,{0,427,58},{687,142,349},.51f,2);
        cushion(s,{0,735,-231},{843,348,146},.486f,1,-.115f);
        for(float d:{-1.f,1.f})cushion(s,{d*747,522,16},{145,226,349},.57f,3);
    }
    void wall(Stage&s)const{
        plane(s,{0,1640,-3240},X*5900,Y*2530,soot,WALL);
        // Nested reveals through the old corridor.
        for(int i=0;i<16;i++){
            float r=1101-17*i,h=1890-41*i,z=-184-129*i;
            for(int d:{-1,1})s.grid(54,1,LAMP,i%2?soot:chalk,1,1,[&](float u,float v){
                float a=pi*.5f*sat((u-.42f)/.58f);
                float b=v*164;
                return V(d*(r+b)*cs(a),(h-r)*sat(u/.42f)+(r+b)*sn(a),z);
            });
        }
        for(int sign:{-1,1}){
            auto panel=[&](float x,float y,float z){
                float bulge=124*sn((y-214)*.0029f)*g(x,1350.f*sign,842);
                float h=(x+bulge)/98.f;
                return Point({x,y,z},board,h,0);
            };
            s.grid(64,74,ARCH,[&](float u,float v){
                float y=v*3150,x=sign*(throat(y)+u*5400);
                return panel(x,y,0);
            });
            s.grid(8,87,MATTE,soot,100,3160,[&](float u,float v){
                float y=v*3160;return V(sign*throat(y),y,-152*u);});
            for(int q=0;q<3;q++)s.tube(90,6,LINE,q==1?chalk:soot,[&](float u){
                return V(sign*(throat(u*3120)+q*17),u*3120,4);},10,Z);
            // A second warped screen of freestanding ribs. Its lower pitch creates a slow beat.
            for(int j=6;j<50;j++){
                s.grid(1,72,DUST,[&](float u,float v){
                    float y=v*3170;
                    float x=(j+(u-.5f)*.38f)*91;
                    float f=g(x,1360,920)*g(y,860,912);
                    float bend=104*sn((y-214)*.0029f)*g(x,1350,842);
                    x-=bend+81*f;
                    float gap=x-throat(y)-34;
                    return Point({sign*max(throat(y)+34,x),y,229+32*f+19*(u-.5f)},soot,gap,u);
                });
            }
        }
    }
};
float step(float t,int j,int side){float start=76+13*j+3*side;return S(start,start+17,t);}
void mover(Stage&s,const Shape&form,int d,float t){
    t-=2.15f*d;
    float heave=window(10,35,41,56,t)*.68f+window(49,70,77,90,t),escape=S(77,105,t);
    float recover=sin(13*escape)*.5f*escape*(1-escape)*4;
    V front=unit(V(-d*.694f,0,-.72f)),right=cross(Y,front);
    V centre={1162.f*d,0,827.f};
    auto sole=[&](int i){
        int j=(i+d)/2==0?0:1;
        float u=step(t,j,d),v=step(t-31,j,d);
        return centre+right*(i*101)+front*((j?144:-144)-u*527-v*312)+Y*(69+93*(sn(pi*u)+sn(pi*v)));
    };
    V root=(sole(-1)+sole(1))*.5f;
    root.y=704+22*d-62*heave+42*escape-43*recover;
    root+=front*(54-121*heave-48*recover-37*escape);
    V shoulder=root+front*(115-147*heave-123*recover-58*escape)+Y*(365+18*heave-34*recover);
    Frame torso=along(shoulder-root,front);torso.p=root;
    V anchor=form.warp({d*636.f,243,358});
    V handle=root+front*(453-41*heave-54*escape)+Y*(-43+93*heave-102*recover);
    // A taut pair of working straps meet the same hand positions as the bar.
    for(float i:{-1.f,1.f}){
        V p=anchor+X*(d*24*i),a=handle+right*(i*157);
        s.tube(12,8,LINE,soot,[&](float v){return mix(p,a,v)-Y*((17-14*heave)*sn(pi*v));},13);
        s.tube(12,6,LINE,saffron,[&](float v){return mix(p,a,v)-Y*((17-14*heave)*sn(pi*v))+Z*11;},7);
        rod(s,p,p+Z*30,23,saffron,METAL,10);
    }
    rod(s,handle-right*184,handle+right*184,19,soot,LINE);
    {
        Local body(s,torso);
        rounded(s,{0,24,0},{187,128,129},.77f,saffron*.73f,MATTE);
        for(float i:{-1.f,1.f}){ Local patch(s,pose({i*73,-5,-119},-i*.31f,0,.06f*i));rounded(s,{0,0,0},{48,43,16},.48f,saffron*.51f,MATTE,14,8);box(s,{0,29,-12},{53,9,6},soot,MATTE); }
        s.grid(32,23,MATTE,saffron,900,421,[&](float u,float v){
            float a=tau*u,b=cue(v,{{0,148},{.16f,125},{.48f,152},{.79f,185},{.92f,151},{1,47}});
            b+=4*sn(a*5+v*3)+8*g(v,.26f,.22f)*sn(51*v+3*sn(a));
            return V(sn(a)*b,22+v*418,b*.7f*cs(a));},true);
        band(s,Y*74,X*183,Z*125,24,soot,MATTE);
        band(s,Y*406,X*103,Z*86,23,soot,MATTE);
        for(float v:{317,348})band(s,Y*v,X*184,Z*129,10,soot,MATTE);
        rod(s,Y*411,Y*505,62,gray(215),FACE);
    }
    for(int i:{-1,1}){
        V hip=root+right*(94*i)-Y*24;
        V heel=sole(i),knee=hinge(hip,heel,front+right*(.49f*i),409,399);
        sleeve(s,hip,knee,heel,92,saffron*.73f,MATTE,front);
        {
            Local boot(s,Frame{heel,right,Y,front});
            rounded(s,{0,-7,53},{71,66,132},.61f,soot,MATTE,26,14);
            rounded(s,{0,-57,51},{76,15,142},.48f,chalk,MATTE,24,12);
            for(int k=0;k<3;k++)rod(s,{-41,42-k*5.f,91+21.f*k},{41,42-k*5.f,91+21.f*k},5,board,MATTE,6);
        }
        V arm=shoulder+right*(142*i),palm=handle+right*(106*i),wrist=palm+Y*39-front*39;
        V elbow=hinge(arm,wrist,right*(i*.76f)-Y*.93f-front*.93f,281,265);
        sleeve(s,arm,elbow,wrist,77,saffron,MATTE,front);
        Local glove(s,Frame{palm,right,Y,front});
        s.egg({0,19,-26},{49,47,51},chalk,FACE,14,8);
        for(int k=0;k<4;k++){
            float x=k*18.f-26;
            digit(s,{{x,37,-27},{x,31,10},{x,11,28},{x,-23,23},{x,-27,-4}},11,chalk);
        }
        digit(s,{{-i*23.f,41,-38},{-i*45.f,16,-26},{-i*33.f,-16,-19}},15,chalk);
    }
    V headPos=torso({0,547,32});
    Frame skull=pose(headPos,atan2f(front.x,front.z)+d*(.36f+.16f*escape),.33f+.19f*heave-.34f*escape,.1f*d);
    Local head(s,scaled(skull,1.25f));Player m{s,{},(V){}};
    m.gaze=skull.inverse(anchor);m.makeup=0;m.skin=gray(242);m.flush=gray(192);m.rouge=gray(46);
    m.iris=soot;m.age=d>0?.84f:.14f;m.wide=d>0?.72f:0;m.light=true;m.laugh=.48f*heave;m.frown=heave;m.arch=escape;m.head();
    s.egg({0,16,-44},{77,94,51},soot,HAIR);
    if(d>0){s.egg({0,-11,-69},{67,77,56},soot,HAIR);s.egg({0,-31,-107},{35,35,30},soot,HAIR);band(s,{0,-11,-88},X*38,Y*39,5,saffron,HAIR);}
    s.egg({0,66,-1},{82,61,89},saffron,MATTE);
    band(s,Y*49,X*82,Z*87,9,soot,MATTE);
    s.egg({0,43,76},{87,9,68},soot,MATTE);
    s.egg({0,123,-5},{14,9,13},soot,MATTE,10,6);
}
float stripe(float u,float footprint){
    float d=abs(frac(u)-.5f);
    return mix(S(.25f+footprint,.25f-footprint,d),.5f,S(.14f,.37f,footprint));
}
void run(Stage&s){
    float t=s.t,h=S(52,131,t);
    Shape f{-292+214*S(0,38,t)-84*S(37,53,t)+282*S(51,73,t)+867*S(70,100,t)+198*S(107,143,t),
        window(69,84,86,116,t),0};
    s.cam=View(s.W,s.H,{-553+1338*h,1128+238*h,4640+1355*h},{0,715+63*h,119+532*h},1.025f+.034f*h);
    s.shadows(1430,{-1720,3270,3130},{0,740,450},.92f);
    s.def=soot;f.wall(s);f.sofa(s);
    for(int d:{-1,1})mover(s,f,d,t);
    plane(s,{0,-1,0},X*6320,Z*3520,gray(72),WAX);
    s.develop([&](Surface q,int x,int y){
        if(q.mat==WALL)return soot;
        if(q.mat==LAMP)return s.control?gray(51):q.c*.75f;
        if(q.mat==DUST)return s.control?board*.93f:soot;
        if(q.mat==ARCH){
            if(s.control)return board*.93f;
            return mix(board,soot,stripe(q.u,.39f*len(s.cam.f.p-q.p)/(98*s.cam.lens)));
        }
        float vis=s.visibility(q.p,3.7f),light=pos(dot(q.n,unit(s.light.f.p-q.p)));
        float shade=(.64f+.39f*light)*(.69f+.31f*vis);
        if(q.mat==WAX){
            float ao=.56f*g(q.p.z,f.z,472)*g(q.p.x,0,799)+.42f*g(q.p.z,724+689*h,433)*g(abs(q.p.x),1380,345);
            float reflection=stripe((q.p.x+108*sn((q.p.z-117)*.0032f))/109,.108f);
            float gloss=g(abs(q.p.x),1790,672)*g(q.p.z,0,648)*(s.control?0:1);
            return mix(gray(41),gray(138+71*gloss*(reflection-.5f)),vis)*(1-ao)*(.78f+.23f*sat(q.p.z/1911));
        }
        if(q.mat==CLOTH){
            float r=dot(q.n,q.view),width=.46f*len(s.cam.f.p-q.p)/(128*s.cam.lens*max(.112f,r));
            float k=s.control?.26f+.12f*q.c.x:stripe(q.u,width);
            V c=mix(chalk,soot,k);
            return mix(c*shade,soot,.67f*crease(s,x,y,.009f,3));
        }
        V c=q.c*(q.mat==LINE?1:shade);
        return mix(c,soot,.88f*crease(s,x,y,.012f,3));
    });
    grain(s,3.2f,.031f);
}
}
