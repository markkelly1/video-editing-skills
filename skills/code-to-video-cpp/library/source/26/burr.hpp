#pragma once
namespace burr {
const V rag=rgb(0xffedc5),dark=rgb(0x281216),warm=rgb(0xb25125),amber=rgb(0xf99529),light=rgb(0xffd57b),wheat=rgb(0xe78e38),russet=rgb(0x964219);
const V flood=rgb(0xffcb54),charcoal=rgb(0x37201d);
float distance(float f){float t=pos(f-44);return 6.61f*(t<=10?.05f*t*t:t-5);}
float edge(float f){return -279+493*S(34,72,f)-181*S(72,90,f);}
float arc(float t){float a=sat(t/43);return 4*a*(1-a);}
struct Run{
    float f,x,t,y,reach,push,rise,panic;
    V haunch,chest,head;
    Run(float f):f(f),x(distance(f)){
        t=f-49;
        y=75*arc(t)+51*arc(t-53);
        panic=window(10,21,33,42,f);
        push=window(36,45,48,54,f)+window(90,96,100,107,f);
        rise=window(43,55,68,80,f)+window(98,111,117,131,f);
        reach=arc(t)+.84f*arc(t-53);
        float crouch=6*push-.38f*sn(.62f*f)*(1-S(12,23,f));
        float lean=(23*rise-13*reach);
        haunch=V(x-33-11*reach,41+y-crouch-.24f*lean,0);
        chest=V(x+20+9*reach,45+y-crouch+lean+4*panic,0);
        head=chest+V(24+5*reach,20+12*panic-5*reach-3*push,1);
    }
    V ankle(float d,bool front)const{
        // When a paw bears weight, x is locked in world space. Only
        // unweighted legs cycle forwards. The farther side follows slightly.
        float t=f-49-(d<0?1.59f:0);
        int cycle=t>=50;
        float u=t-53*cycle;
        float h=max(0.f,y);
        float xx,yy;
        if(front){
            xx=cue(u,{{-7,35},{2,44},{11,26},{18,49},{26,78},{34,89},{41,72}});
            yy=cue(u,{{-7,0},{3,22},{15,27},{26,23},{32,19},{41,0}});
            yy+=5+h*window(-7,2,30,41,u);
            if(t>=41&&t<=50){xx=72-(t-41)*6.61f;yy=5;}
            if(cycle&&u<0){float z=S(-3,2,u);xx=mix(12.51f,xx,z);yy=mix(5.f,yy,z);}
            if(u>41&&cycle){xx=72-(u-41)*6.61f;yy=5;}
            if(d<0){float lead=window(4,12,26,34,u);yy-=8*lead;xx-=7*lead;}
            return {x+xx+5*d,yy,14*d};
        }
        xx=cue(u,{{-5,-50},{1,-62},{8,-96},{17,-107},{24,-78},{32,-50},{41,-12},{45,-8}});
        yy=cue(u,{{-2,8},{2,15},{12,14},{22,22},{35,10},{45,8}})+h*window(2,9,35,43,u);
        if(t>=45&&t<=53){
            xx=-8-(t-45)*6.61f;
            yy=8;
        }
        return {x+xx+5*d,yy,16*d};
    }
};
// Fur socks are lofted in the growth direction. A white patch at the
// wrist stays attached as the elbow reaches through its full range.
void feet(Stage&s,const Run&r,float d,bool fore){
    V start=(fore?r.chest:r.haunch)+Z*(d*13.43f);
    V ankle=r.ankle(d,fore);
    V elbow=hinge(start,ankle,V(fore?-1.f:1.f,-.41f,0),fore?32:37,fore?34:35);
    auto tendon=[&](V a,V b,float thick,V c){
        limb(s,a,b,thick,c,FACE,{{.69f,.68f},{1,1},{.81f,.83f},{.68f,.77f},{.56f,.52f}});
    };
    if(fore){
        limb(s,start+Y*6,elbow,11,russet,FACE,{{.69f,.7f},{1,1.07f},{.81f,.91f},{.69f,.77f},{.57f,.59f}});
        s.egg(start+Y*3,{9.6f,11.1f,8.84f},russet,FACE,21,16,alignY({},start-elbow));
    }
    else{
        V m=mix(start,elbow,.41f);
        V radii(22.3f,18+.36f*len(start-elbow),13.14f);
        Frame axis=alignY(m,start-elbow);
        s.egg(m,radii,warm,FACE,31,22,axis);
        for(int i=0;i<71;i++){
            float a=tau*noise(i,23);
            float v=.03f+.28f*noise(i,61);
            V q=axis(radii*V(cs(a)*cs(v),sn(a)*cs(v),sn(v)));
            V t=axis.dir(V(cs(a)*.83f,-1.75f+sn(a),.13f))*noise(i,19);
            wire(s,q,q+t*.67f,q+t,q+t*1.7f,[](float k){return .56f*(1-k);},russet,LINE,3,3);
        }
    }
    s.egg(elbow,{7.74f,8.2f,6.47f},warm,FACE,19,13);
    tendon(elbow,ankle,fore?6.7f:8.78f,d<0?russet:warm);
    s.egg(ankle,{5.28f,5.29f,5.12f},warm,FACE,17,9);
    float cycle=r.f-49-(d<0?1.59f:0);
    float u=cycle>50?cycle-53:cycle;
    float tuck=window(-9,5,13,22,u);
    float extension=window(1,10,20,35,u);
    float angle=fore?-.14f-2.38f*tuck-.64f*window(29,34,36,41,u):-.11f-2.78f*extension;
    V v=roll(X,angle);
    float l=fore?14:29;
    V toe=ankle+v*l;
    toe.y=max(4.07f,toe.y);
    limb(s,ankle,toe,fore?4.59f:5.45f,fore?rag:light,CREAM,{{.87f,.89f},{.78f,.71f},{.81f,.9f},{.92f,.91f}});
    for(int k=-1;k<=1;k++){
        V p=toe+V(0,0,2.42f*k)+v*(k==0?1.8f:1.f);
        s.egg(p,{5.59f,3.86f,2.16f},rag,CREAM,13,8,pose({},0,0,angle));
    }
}
void ears(Stage&s,const Run&r,float d){
    float twitch=sn(r.f*.44f+d)*window(1,15,30,42,r.f);
    float flight=window(34,46,86,97,r.f)+window(96,105,133,141,r.f);
    float base=.73f-.46f*r.panic+.66f*flight+.11f*twitch+.23f*d-.14f*window(55,66,76,81,r.f);
    float flex=.36f*sn(r.f*.137f+d)+.13f*flight;
    V origin(-7,13,7*d);
    auto along=[&](float t){
        return origin+roll(Y,base+flex*t*.44f)*(t*(68+3*d))+Z*(d*t*6.9f);
    };
    s.grid(32,49,HAIR,[&](float u,float v){
        float a=tau*u+pi;
        float w=9.63f*powf(pos(sn(pi*powf(v,.98f))),.66f)+2.31f*(1-v);
        float h=3.62f*sn(v*pi)+1.84f*(1-v);
        V side=roll(X,base+flex*v);
        float trough=S(-.17f,.83f,cs(a))*sq(cs(a));
        V p=along(v)+side*(w*sn(a))+Z*h*(cs(a)-.89f*trough);
        float centre=S(.42f,.68f,cs(a))*window(.02f,.25f,.79f,.95f,v);
        V col=mix(mix(light,warm,.64f),rgb(0xe38563),centre);
        col=mix(col,charcoal,S(.75f,.98f,v+.06f*sn(6*a)));
        return Point(p,col,u*34,v*65);
    },true);
    wire(s,along(0),along(.25f)+Z*1.4f,along(.66f)+Z*2,along(.95f),[](float v){return .7f*sn(pi*v);},russet,LINE);
}
void expression(Stage&s,const Run&r){
    float f=r.f;
    Local head(s,pose(r.head,-.07f-.28f*r.panic,.017f*sn(.38f*f),-.18f+.27f*r.panic+.24f*r.rise-.12f*r.push));
    for(float d:{-1.f,1.f})ears(s,r,d);
    s.egg({-2,0,0},{23.2f,22.1f,18.64f},warm,FACE,39,28,pose({},0,0,-.3f));
    s.egg({11.78f,-2.26f,0},{19.1f,13.38f,13.93f},warm,FACE,31,21,pose({},0,0,-.24f));
    s.egg({14.47f,-11,0},{14.1f,7.47f,10.34f},rag,CREAM,28,18);
    for(float d:{-1.f,1.f}){
        s.egg({5,-4,8*d},{15.7f,14.3f,10.3f},wheat,FACE,23,16,pose({},0,0,-.36f));
        s.egg({19.2f,-7,5.4f*d},{11.71f,7.61f,8.66f},light,CREAM,23,16,pose({},0,0,-.23f));
        for(int j=0;j<7;j++){
            float i=j-3;
            V p(21+4*noise(j,5),-8+1.39f*i,13.1f*d);
            V end=p+V(21-2*i,4*i,22*d);
            wire(s,p,p+V(8,i,11*d),end+V(-8,3,2*d),end,[&](float t){return .36f*(1-t)+.041f;},dark,LINE,10,4);
        }
        float slit=1-.93f*window(30,32,33,35,f)-.85f*window(93,95,96,98,f);
        Local eye(s,pose({7.61f,5,15.49f*d},d>0?.49f:pi-.49f,0,-.08f));
        s.egg({0,1,-.27f},{10.3f,9.18f,2.11f},light,CREAM,22,14);
        s.egg({0,0,.2f},{7.72f,7.51f*slit,3.71f},dark,IRIS,24,17);
        s.egg({.63f,0,1.52f},{6.21f,6.32f*slit,2.82f},amber,GEM,23,14);
        s.egg({1-.97f*r.panic,1.17f*slit,2.4f},{5.33f,5.37f*slit,2.46f},dark,IRIS,20,15);
        s.egg({3.08f,3.03f*slit,4.48f},{1.71f,1.57f*slit,.61f},rag,GLINT,14,8);
        s.egg({-.75f,-1.08f*slit,4.48f},{.67f,.59f*slit,.64f},rag,GLINT,12,7);
        wire(s,{-10,-1,1},{-5,10*slit,3},{3,11*slit,3},{9,1,1},[](float v){return 1.19f*sn(pi*v)+.08f;},dark,LINE,18,7);
    }
    V nose(29.4f,-5+.45f*sn(.93f*f),0);
    s.egg(nose,{3.57f,3.09f,5.91f},charcoal,IRIS,21,12);
    for(float d:{-1.f,1.f})wire(s,nose,nose+V(1,-8,4*d),{26,-14,10*d},{18,-14,9*d},.42f,dark,LINE);
}
void rabbit(Stage&s,const Run&r){
    for(bool fore:{true,false})feet(s,r,-1,fore);
    V span=r.chest-r.haunch;
    V high=unit(cross(Z,span));
    float curve=6*(1-r.reach);
    auto coat=[&](float u,float v){
        float a=tau*u+pi;
        V p=r.haunch-X*26+v*(span+X*43)+high*(curve*sn(v*pi));
        float height=knots<float>(v,{.3f,23,31,34,33,29,25,24,20,.3f});
        float side=knots<float>(v,{.3f,17,22,23,22,20,18,18,16,.3f});
        float ripple=.56f*sn(v*26+2.77f*a)*sn(pi*v);
        return p+Z*(cs(a)*(side+ripple))+high*(sn(a)*height);
    };
    s.grid(52,57,FACE,[&](float u,float v){
        float belly=S(.35f,.81f,sn(u*tau));
        return Point(coat(u,v),mix(warm,rag,belly),u*159,v*108);
    },true);
    for(int i=0;i<488;i++){
        float u=.68f+.15f*noise(i,3),v=.08f+.8f*noise(i,71);
        V p=coat(u,v)-high*.36f;
        V d=(-X+high*(.23f+noise(i,21)*.62f))*(1.49f+4*noise(i,8));
        wire(s,p,p+d*.44f,p+d*.73f,p+d,[](float u){return .55f*(1-u);},noise(i,86)<.7f?russet:light,LINE,3,3);
    }
    V tail=r.haunch+V(-29,5+4*sn(.34f*r.f),0);
    s.egg(tail,{15.3f,11.4f,11.89f},rag,CREAM,25,17,pose({},0,0,-.54f+.46f*r.reach));
    s.egg(tail+Y*3.7f,{14.87f,7,10.1f},warm,FACE,25,15,pose({},0,0,-.54f+.46f*r.reach));
    limb(s,r.chest-Y*5,r.head,19,warm,FACE,{{.9f,.9f},{1.2f,1.1f},{.94f,.93f},{.71f,.79f}});
    for(bool fore:{false,true})feet(s,r,1,fore);
    expression(s,r);
}
void scythe(Stage&s,float f){
    V tip(edge(f),26+6*sn(.077f*f),48+7*sn(.16f*f)+198*S(72,92,f));
    auto centre=[&](float t){
        return cubic(tip,tip+V(-39,-17,25),tip+V(-119,-10,47),tip+V(-184,21,48),t);
    };
    s.grid(64,22,STEEL,[&](float u,float v){
        float w=21*powf(u,.66f);
        V p=centre(u)+V(-4*v,v*w,w*v*.44f-3*sn(v*pi));
        V c=mix(rgb(0x988d7d),rag,S(.39f,.65f,v));
        c=mix(c,rag,S(.17f,.08f,v));
        return Point(p,c,u*207,v*23);
    });
    for(float d:{0.f,1.f}){
        s.tube(49,6,LINE,d?dark:rag,[&](float t){return centre(t)+V(-4*d,d*21*powf(t,.66f),9*d*powf(t,.66f));},d?1.35f:.69f);
    }
    V heel=centre(1);
    V axis=unit(V(-.57f,1,-.39f));
    wire(s,heel,heel+axis*85,heel+axis*180+X*21,heel+axis*283,6,rgb(0x76411f),CLOTH,18,12);
    for(int j=0;j<3;j++)spool(s,heel+axis*(16*j),heel+axis*(16*j+12),8,8,light,METAL,13);
    for(int j=0;j<3;j++)s.egg(centre(.81f+.07f*j)+V(-1,9,6),{2.32f,2.32f,2.32f},dark,IRIS,11,7);
}
void field(Stage&s,const Run&r){
    quad(s,{0,-2,0},X*1700,Z*1480,rgb(0xe7a447),WALL,42,27);
    // Low, receding strips of furrowed earth carry perspective lines.
    for(int j=0;j<10;j++){
        float z=10-40*j;
        s.grid(80,10,CLOTH,[&](float u,float v){
            float x=-460+u*1580;
            float y=pos(sn(pi*v))*(2.3f+1.5f*sn(.083f*x+j));
            return Point({x,y,z-v*36},j%2?light:wheat,u*1580,v*25);
        });
    }
    for(int band=0;band<3;band++)for(int i=0;i<425;i++){
        float x=-265+i*2.48f+3*noise(i,band);
        float side=band==0?1.f:-1.f;
        float z=side*(band==2?161+126*noise(i,7):36+42*noise(i,3+band));
        float height=(23+85*noise(i,10+band))*(band==0?.74f:1.29f);
        float opening=window(-122,-79,102,148,x);
        float mid=window(98,166,719,791,x);
        if(!band)height*=1-.74f*opening-.58f*mid;
        if(band==1)height*=1-.66f*mid-.56f*opening;
        if(band==2)height*=.72f;
        if(abs(x-r.x)>403)continue;
        float bend=.24f*sn(.073f*r.f+.04f*x)+randpm(i,61)*.25f;
        float collapse=band?0:S(-5,68,edge(min(r.f,72.f))-x);
        float sign=randpm(i,62);
        auto pos=[&](float t){
            float angle=bend*t+collapse*(1.25f+.11f*sign);
            return V(x+height*t*sn(angle),height*t*cs(angle),z+.19f*height*t*sign);
        };
        float thick=(band==2?1.23f:.72f)+noise(i,78);
        V col=band==0?mix(charcoal,wheat,noise(i,90)):mix(russet,light,noise(i,91));
        s.grid(3,9,CLOTH,[&](float u,float v){
            float x=thick*(1-v*v)*2*(u-.5f);
            return Point(pos(v)+V(x,0,thick*sn(pi*u)*.61f),col,u*3,v*height);
        });
        if(i%4||height<31)continue;
        V path=unit(pos(1)-pos(.93f));
        V end=pos(1);
        for(int k=0;k<6;k++){
            float dir=k%2?1.f:-1.f;
            V p=end+path*(k*2.16f)+X*dir*1.7f;
            if(!band&&x> -126&&x<176&&height>37){
                float a=34,b=72;
                for(int k=0;k<10;k++)if(edge(.5f*(a+b))>x)b=.5f*(a+b);else a=.5f*(a+b);
                float t=r.f-(b+1);
                if(t>0){
                    float bend0=.24f*sn(.073f*(b+1)+.04f*x)+randpm(i,61)*.25f;
                    float speed=1.74f+noise(i,k)*1.74f;
                    V init(x+height*sn(bend0),height*cs(bend0),z+.19f*height*sign);
                    path=roll(unit(V(sn(bend0),cs(bend0),.19f*sign)),-t*.17f);
                    p=init+V(3.2f+dir*.67f,speed,.7f*sign)*t-Y*(.24f*t*t)+path*(2.16f*k)+X*dir*1.7f;
                    if(p.y<0)continue;
                }
            }
            V direction=unit(path+X*dir*.35f);
            s.egg(p,{1.44f,4.1f,1.32f},col,CLOTH,6,4,alignY({},direction));
            if(!band)s.stick(p,p+direction*13,.24f,col,LINE,4);
        }
    }
}
float scratch(float along,float across,float pressure,float aa,bool clean){
    float lane=across*.66f;
    int k=floorf(lane);
    float stretch=8+4*noise(k,3);
    float u=frac(along/stretch+noise(k,7));
    float turn=.44f*sq(u)-.23f;
    float delta=frac(lane)-.49f-turn;
    float tip=window(.01f,.22f,.81f,.99f,u);
    float cut=S(.074f+aa,.054f-aa,abs(delta))*tip;
    if(clean)return cut;
    float scratch=grain(along*1.13f,across*1.81f);
    float burr=(.84f+.56f*scratch)*(.23f+.69f*pressure)*tip;
    float caught=S(-.15f-aa,.06f+aa,delta)*S(burr+.16f+aa,burr*.73f-aa,delta);
    return sat(cut+caught*(.24f+.89f*pressure)+.26f*pressure);
}
void draw(Stage&s){
    Run r(143*s.t);
    float pull=S(26,68,r.f),close=S(94,143,r.f);
    V target(r.x+10,71+r.y*.38f-13*pull+10*r.panic,0);
    V eye(r.x+68-88*pull+43*close,71+32*pull,312+66*pull-22*close);
    s.cam=View(s.W,s.H,eye,target,1.13f-.173f*pull+.09f*close-.097f*r.panic);
    s.shadows(880,target+V(-218,418,-98),target-Y*33,1.15f);
    V sun=V(264,154,-862);
    s.egg(sun,{165,165,165},flood,LAMP,77,37);
    s.def=rag;
    field(s,r);scythe(s,r.f);rabbit(s,r);
    V key=unit(V(-.41f,.85f,-.26f));
    s.develop([&](Surface a,int x,int y){
        float nv=satdot(a.n,a.view);
        if(a.mat==LAMP)return flood;
        if(a.mat==IRIS||a.mat==GLINT||a.mat==LINE)return a.c;
        float l=dot(a.n,key),cast=s.visibility(a.p+a.n*.31f,.57f);
        float dx=pos(l)*cast;
        float pu=a.u,pv=a.v;
        bool fur=a.mat==FACE||a.mat==HAIR||a.mat==CREAM;
        if(a.mat==STEEL){
            float k=pow16(pos(dot(a.n,unit(a.view+key))));
            float glint=g(a.u-2*a.v,195-(r.f-56)*9,13);
            V v=a.c*(.53f+.28f*nv)+rag*(k+.53f*glint+.24f*g(a.v,5,2.4f));
            return v;
        }
        if(a.mat==GEM)return mix(russet,amber,S(.79f,0,nv));
        if(a.mat==WALL){
            return mix(warm,rag,.49f+.4f*cast+.081f*grain(a.u*.57f,a.v*.17f));
        }
        float aa=clamp(len(a.p-eye)/s.cam.lens*.41f/max(.34f,nv),.065f, .31f);
        float n=grain(pu*.11f,pv*.13f)+grain(pu*.19f,pv*.31f)*.36f;
        float pressure=sat(.87f-.41f*dx-.27f*nv-.41f*luma(a.c)/241+.14f*n+.14f*(1-cast));
        float along=pv+.43f*sn(.34f*pu+.21f*pv);
        float across=pu+.73f*n+.048f*pv;
        float stroke=scratch(along,across,pressure,aa,s.control);
        float mark=sat(stroke+.43f*S(.48f,.14f,nv)+.24f*contact(s,x,y,4));
        V body=mix(rag,a.c,fur?.74f:.85f);
        V c=mix(body,dark,mark);
        if(a.mat==CREAM)c=mix(c,rag,.37f);
        if(a.mat==FACE||a.mat==HAIR)c=mix(c,dark,.18f*S(.93f,.18f,nv));
        if(a.mat==CLOTH){
            float haze=S(-27,-338,a.p.z);
            c=mix(c,rag,haze*.81f);
        }
        return c;
    });
    auto blur=s.blur(s.color,s.w/291,1);
    for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
        int i=y*s.w+x;
        float dist=s.z[i]?1/s.z[i]:1074;
        float fog=S(93,184,abs(dist-eye.z));
        float rough=grain(x*.12f,y*.42f)*3.31f+randpm(x,y)*4.4f;
        s.color[i]=mix(s.color[i],blur[i],.035f+.71f*fog)+white*rough;
    }
}
}
