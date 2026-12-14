#pragma once
namespace bite {
const V ink=rgb(0x021e34),sea=rgb(0x087580),aqua=rgb(0x56beb1),page=rgb(0xfff0c9),soap=rgb(0xfff9de);
const V grey=rgb(0x468c89),pink=rgb(0xf08060),palate=rgb(0xa73434),brass=rgb(0xf2ad4d);
const V hole(68,0,12);
struct Tide {
    float f,out,slurp,yawn,level,lean;
    Tide(float f):f(f){
        out=S(5,101,f);
        slurp=window(6,22,64,97,f);
        yawn=window(73,100,111,135,f);
        level=56.7f-62.7f*out;
        lean=window(43,69,129,143,f);
    }
    float water(float x,float z)const{
        float r=len({x-hole.x,z-hole.z});
        float a=atan2f(z-hole.z,x-hole.x);
        float swirl=sn(.18f*r+.28f*f+2*a)+.46f*cs(.24f*r+.11f*f+3*a);
        float dent=g(r,0,22+8*slurp)*(23+slurp*16)*S(6,38,f);
        float wake=1.2f*sn(.23f*len({x+36,z})-.27f*f)*g(x,-42,59);
        float lift=swirl*(1.23f+1.84f*slurp)*g(r,39,41)*S(2,18,r);
        float residue=1.03f+.78f*grain(.043f*x,.067f*z,5)+.31f*grain(.098f*x,.131f*z,8)+.27f*sn(.18f*z+.71f*sn(x*.19f));
        float puddle=residue-.014f*len({x+61,1.34f*(z-13)})-.18f*S(86,143,f);
        return max(level+.022f*x+wake+lift-dent,puddle);
    }
    V cork()const{
        float up=S(5,31,f),fall=S(32,68,f);
        return V(68+38*up+12*fall,7+77*up-74*fall,-61*up-7*fall+12);
    }
};
void nozzle(Stage&s,const Tide&t){
    Local drain(s,pose(hole));
    spool(s,{0,-1,0},{0,1.8f,0},48,47,ink,IRIS,96);
    for(float r:{45.f,39.f,9.f,6.f}){
        hoop(s,Y*2.1f,X*r,Z*r,r>40?3.12f:1.81f,r>38?brass:page,METAL,106,10);
    }
    spool(s,{0,1.8f,0},{0,3,0},8,6,soap,METAL);
    box(s,Y*3.14f,{4,.48f,.77f},ink,IRIS);
    for(int j=0;j<11;j++){
        float a=tau*j/11;
        s.grid(12,29,METAL,[&](float u,float v){
            float k=.087f*sn(pi*v);
            float r=8+34*v,x=a+(u-.5f)*(.42f-.29f*sn(pi*v))+k;
            V p(r*sn(x),1.7f+1.96f*sn(pi*u),r*cs(x));
            return Point(p,mix(soap,brass,.27f),u*9,v*35);
        });
    }
}
void plug(Stage&s,const Tide&t){
    V p=t.cork();
    Frame cork=pose(p,0,.7f*t.slurp,.81f*window(8,35,40,67,t.f)+.38f*S(47,73,t.f));
    {
        Local root(s,cork);
        spool(s,Y*-6,Y*5,29,34,sea,CLOTH,62);
        spool(s,Y*5,Y*8,36,35,page,METAL,62);
        hoop(s,Y*7,X*35,Z*35,2.41f,brass,METAL,68,8);
        s.egg(Y*8,{11,5,11},brass,METAL,20,11);
        hoop(s,Y*16,X*7,Y*8,1.82f,soap,METAL,21,7);
    }
    V start=cork(0,23,0);
    V end(181,201,-126);
    auto link=[&](float v){
        float sag=19-13*t.slurp;
        return mix(start,end,v)+V(9*sn(v*pi+.081f*t.f),-sag,0)*sn(pi*v);
    };
    for(int j=0;j<21;j++){
        float u=j/21.f;
        V origin=mix(link(u),link(u+1/21.f),.5f);
        V along=link(u+1/21.f)-link(u);
        V axis=normal(along);
        hoop(s,origin,along*.68f,(j%2?axis:unit(cross(axis,along)))*3,1.11f,brass,METAL,16,6);
    }
}
void pool(Stage&s,const Tide&t){
    // The bottom turns into the back wall in one sweep. The ghost rings
    // mark earlier water levels on the old enamel.
    s.grid(79,72,WALL,[&](float u,float v){
        float x=-462+924*u;
        V p=knots<V>(v,{{x,0,310},{x,0,187},{x,0,82},{x,0,-17},{x,.3f,-73},{x,13,-107},{x,46,-124},{x,103,-143},{x,223,-174}});
        float band=g(p.y,56.7f+.76f*sn(.11f*x),2.49f)+.6f*g(p.y,64,1.1f);
        return Point(p,mix(page,aqua,.24f+.46f*band),x,640*v);
    });
    nozzle(s,t);plug(s,t);
    s.grid(272,214,GLASS,[&](float u,float v){
        float x=-272+544*u,z=-149+411*v,y=t.water(x,z);
        float r=len({x-hole.x,z-hole.z});
        float wave=.47f+.33f*sn(r*.18f+t.f*.27f)+.17f*cs(z*.11f+x*.07f);
        return Point({x,y,z},mix(sea,aqua,wave),x,z);
    });
    for(int i=0;i<93;i++){
        float d=26+noise(i,7)*58;
        float a=tau*noise(i,5)+(.012f+.021f*noise(i,4))*t.f;
        float r=d-.27f*pos(t.f-17);
        float x=hole.x+r*cs(a),z=hole.z+r*sn(a);
        float radius=(.54f+2.75f*noise(i,3))*S(17,35,t.f)*S(11,28,r);
        float level=t.water(x,z);
        if(level<=.05f||radius<.11f)continue;
        s.egg({x,level,z},{radius,1.21f*radius,radius},soap,GLINT,10,7);
    }
    for(int j=0;j<14;j++){
        float f=j*5.1f+4,t1=t.f-f;
        if(t1<0||t1>28||f>35)continue;
        float x=-18+14*sn(9*j)+.46f*t1,z=16+4*cs(3*j);
        float size=(.71f+2.5f*noise(j,7))*window(0,6,23,28,t1);
        float h=57+1.51f*t1;
        s.egg({x,h,z},{size,size,size},page,GLINT,13,9);
    }
}
void upper(Stage&s,float breath,float f){
    s.egg({1,9.44f,0},{26,16.1f,25.21f},grey,FACE,36,19,pose({},0,0,.11f));
    // Flared jowls end in the wide, almost square muzzle.
    lathe(s,{0,11,0},X*45,Y,Z,[](float v){
        return knots<V>(v,{{14,21,0},{13.4f,23.4f,0},{11.64f,22,0},{13,23,0},{14,24,0},{11.74f,23,0},{.6f,10,0}});
    },grey,FACE,36,30);
    s.egg({22.6f,-1.94f,0},{23.8f,5.83f,20.8f},palate,LIPS,32,19);
    s.egg({16,-3.76f,0},{16.64f,5.42f,16.13f},ink,LIPS,24,17);
    for(float d:{-1.f,1.f}){
        s.egg({31,9,d*13.96f},{16,14,12.2f},mix(grey,aqua,.4f),FACE,27,19);
        Frame nostril=pose({40,19.2f,d*13.61f},-.12f*d,0,-.66f);
        {
            Local nose(s,nostril);
            s.egg({},{6.5f,4.68f,5.92f},grey,FACE,20,14);
            s.egg({0,3.6f,0},{3.54f,1.63f,2.87f},ink,IRIS,16,11);
            hoop(s,{0,3.72f,0},X*3.5f,Z*3,.61f,page,CREAM,18,6);
        }
        for(int k=0;k<7;k++){
            V p(34+8*randpm(k,77),7+5*noise(k,51),25.44f*d);
            p.z=d*(13.96f+11.97f*sqrt(pos(1-sq((p.x-31)/16)-sq((p.y-9)/14))));
            s.egg(p,{.68f,.72f,.73f},ink,IRIS,9,5);
        }
        // A two-lobed ear folds backwards a little before the jaw lifts.
        Frame base=pose({-13,21,d*18},.26f*d,d*(.49f+.14f*sn(.4f*f)),.41f-.89f*breath);
        {
            Local roots(s,base);
            s.egg({0,4,0},{6.59f,9.91f,4.72f},grey,FACE,20,13);
            s.egg({2,5,1.1f*d},{5.06f,6.5f,3.7f},pink,WAX,17,11);
            s.egg({2.71f,5.81f,1.93f*d},{3.12f,4,3.23f},ink,IRIS,15,9);
        }
        float blink=1-.89f*window(23,27,28,30,f)-.92f*window(80,94,115,123,f)-.81f*window(135,137,138,141,f);
        {
            Local eye(s,pose({5,22.58f,d*17.92f},d>0?.74f:pi-.74f,0,-.11f));
            s.egg({0,-.79f,-2},{9.66f,9.51f,8.71f},grey,FACE,22,17);
            s.egg({0,.67f,5.6f},{6.65f,5.6f*blink,2.55f},page,EYE,23,12);
            s.egg({1.62f,-.14f,7.33f},{3.88f,4.6f*blink,2.17f},ink,IRIS,17,11);
            s.egg({2.62f,1.48f*blink,9.18f},{1.22f,1.22f*blink,.8f},soap,GLINT,11,6);
            wire(s,{-6.7f,.56f,6},{-4,7*blink,8},{4,7*blink,8},{6,.66f,6},.94f,ink,IRIS,15,6);
        }
        wire(s,{32,-1,d*17},{32,-6,19*d},{28,-12,21*d},{26,-14,21.5f*d},[](float t){return 2.91f*(1-.91f*t);},soap,CREAM,18,8);
        for(int k=0;k<2;k++)rounded(s,{41,-3.3f,(3.96f+k*6.29f)*d},{3.89f,4.77f,2.83f},soap,CREAM,.56f,16,9);
    }
}
void lower(Stage&s,float open){
    s.egg({16,-7,0},{27,10.5f,20.7f},grey,FACE,36,19);
    rounded(s,{26,-5,0},{19,8.78f,20},aqua,FACE,.62f,28,17);
    s.egg({22,1,0},{20.39f,4.87f,17.33f},palate,LIPS,23,14);
    s.egg({18,4.49f,0},{17.54f,5.2f,13.81f},pink,WAX,30,18,pose({},0,0,.17f*open));
    wire(s,{16,9,-.4f},{19,10,.34f},{25,9,.24f},{31,7,0},.43f,palate,LIPS,13,6);
    for(float d:{-1.f,1.f}){
        wire(s,{34,-1,16*d},{41,6,20*d},{42,13,18*d},{35,20,18*d},[](float t){return 4.37f*sqrt(pos(1-t));},soap,CREAM,25,11);
        rounded(s,{39,2.6f,5.69f*d},{3.19f,5.14f,3.19f},page,CREAM,.64f,20,12);
        s.egg({23,-3,18.7f*d},{9.68f,6.25f,3.23f},grey,FACE,16,12);
    }
}
void beast(Stage&s,const Tide&t){
    float breath=1.06f*sn(.15f*t.f);
    Local body(s,pose({-67,0,5},-.53f+.14f*S(68,101,t.f)));
    for(float r:{-1.f,1.f})for(float d:{-1.f,1.f}){
        V foot(r*22+d*4,2,d*14.66f);
        limb(s,foot,foot+V(-r*4,29,-d),13,grey,FACE,{{.69f,.75f},{.81f,.9f},{.71f,.74f},{.82f,.89f},{1.13f,.96f}});
        s.egg(foot+Y*3,{11.12f,6.43f,10.4f},grey,FACE,21,11);
        for(int j=-1;j<=1;j++)s.egg(foot+V(9,1.62f,j*5.1f),{3.13f,3.21f,3.04f},page,CREAM,13,9);
    }
    wire(s,{-39,37,-3},{-54,35,-1},{-46,23,8},{-54,24+4*sn(t.f*.17f),9},1.62f,grey,FACE,16,7);
    s.egg({-3,32,0},{43.2f,27.45f+.64f*breath,27.23f},grey,FACE,46,27);
    s.egg({14,30,0},{28.2f,25.65f+breath,26.43f},grey,FACE,34,21);
    float lift=10.46f*t.yawn;
    V jaw(28+3*t.lean+5.8f*t.yawn,37+breath+lift-3.7f*t.lean,0);
    s.egg(jaw+V(-13,-3,0),{19.7f,19.5f,22.36f},grey,FACE,28,22);
    float a=-.14f+1.07f*t.yawn+.11f*window(0,13,34,54,t.f)-.06f*t.lean;
    float b=-.16f-.44f*t.yawn;
    for(float d:{1.f,-1.f}){
        s.grid(24,17,LIPS,[&](float u,float v){
            float x=u*(20-7*sn(pi*v));
            float z=d*(2+u*14-3*sn(pi*v));
            V p=roll(V(x,-4+v*8,z),mix(b,a,v));
            return Point(jaw+p,mix(ink,palate,.21f+.49f*u),u*21,v*36);
        });
    }
    // The soft palate runs around the back of the mouth from the lifted
    // snout to the tongue. Its sides concertina between the two jawbones.
    s.grid(45,32,LIPS,[&](float u,float v){
        float side=2*u-1;
        float x=12.3f+5.4f*sq(side)+9*sq(2*v-1);
        V q=roll({x,6*(1-2*v),side*(18.74f-4.7f*sn(pi*v))},mix(b,a,v));
        V c=mix(ink,palate,S(.08f,.91f,max(abs(side),abs(v*2-1))));
        return Point(jaw+q,c,u*32,v*33);
    });
    { Local bottom(s,pose(jaw,0,0,b));lower(s,t.yawn); }
    { Local top(s,pose(jaw,0,0,a));upper(s,t.yawn,t.f); }
}
struct Ground {
    V colour;
    float noise,height,body;
    int zone;
};
// Deep and shallow bites gather different amounts of ink. Two sweeps from
// every acid boundary measure the width of the unbroken copper interior.
void etch(Stage&s,const Tide&t){
    s.raster<true>();s.raster<false>();
    int w=s.W,h=s.H;
    vector<Ground> plate(w*h);
    vector<float> depth(w*h,24);
    V light=unit({-.76f,1,.37f});
    for(int i=0;i<w*h;i++){
        Hit hit=s.hits[i];
        if(hit.t<0){plate[i]={page,0,0,0,0};continue;}
        Surface a=s.surface(hit);
        float nv=satdot(a.view,a.n),l=satdot(light,a.n);
        float cast=l>0?s.visibility(a.p+a.n*.31f,.61f):0;
        float u=a.u,v=a.v;
        float d=.83f*grain(u*.046f,v*.046f,1)+.38f*grain(u*.13f,v*.14f,4);
        float rough=.71f*grain(u*.57f,v*.83f,41)+.29f*grain(u*1.71f,v*1.67f,9);
        float relief=.86f-.39f*l*(.4f+.6f*cast)-.31f*nv+.16f*d+.083f*rough;
        V c=a.c;
        if(a.mat==GLASS){
            float r=len({u-hole.x,v-hole.z});
            float wave=sn(.24f*r+.36f*min(t.f,92.f)+.64f*d);
            relief=.43f+.26f*wave+.21f*d+.087f*rough-.51f*a.n.z+.18f*(1-cast);
            c=mix(page,c,.21f+.79f*S(.04f,5.27f,a.p.y));
        }
        if(a.mat==CREAM||a.mat==EYE)relief-=.37f;
        if(a.mat==WALL){
            float band=g(a.p.y,t.level,1.45f);
            relief=.167f+.106f*d+.058f*rough+.32f*(1-cast)+.39f*band;
            relief+=.23f*g(a.p.y,67.2f+1.14f*d,2.33f)+.11f*g(a.p.y,73+d,1.24f);
        }
        if(a.mat==METAL)relief+=.15f*sn(v*.66f+d);
        if(a.mat==WAX)relief-=.18f;
        if(a.mat==IRIS){plate[i]={ink,0,0,0,9};continue;}
        if(a.mat==GLINT){plate[i]={mix(ink,page,S(.11f,.38f,nv)),0,0,0,10};continue;}
        int zone=(relief>.31f)+(relief>.71f);
        int edge=int(a.mat)*4+zone+11;
        float rim=S(.26f,.061f,nv);
        float body=a.mat==WALL?.34f:a.mat==CREAM?.16f:a.mat==GLASS?.88f:a.mat==FACE?.57f:.84f;
        plate[i]={mix(page,c,body),rough,rim,float(zone),edge};
    }
    auto test=[&](int i,int j){
        float gap=abs(s.hits[i].depth-s.hits[j].depth);
        if(plate[i].zone!=plate[j].zone||gap>sq(s.hits[i].depth)*4)depth[i]=.15f;
        else depth[i]=min(depth[i],depth[j]+1);
    };
    for(int y=1;y<h;y++)for(int x=1;x<w;x++){
        int i=y*w+x;test(i,i-1);test(i,i-w);
    }
    for(int y=h-2;y>=0;y--)for(int x=w-2;x>=0;x--){
        int i=y*w+x;test(i,i+1);test(i,i+w);
    }
    s.color.assign(s.w*s.h,{});
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        int i=y*w+x;
        auto p=plate[i];
        V c=p.colour;
        if(p.zone>10){
            float z=p.body;
            float dist=depth[i]*1024/w;
            float edge=z?5.36f+2.46f*p.noise:1.91f;
            float pool=S(edge,0,dist);
            float density=z==2?.33f:z?.095f:0;
            float inked=density+pool*(z?.86f:.39f)+p.height*.67f;
            if(s.control)inked=z==2?.87f:z?.51f:.015f;
            c=mix(c,ink,sat(inked+.035f*p.noise));
        }
        s.color[(y/s.ss)*s.w+x/s.ss]+=c*(1.f/(s.ss*s.ss));
    }
    for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
        int i=y*s.w+x;
        float tooth=randpm(x,y)*4.78f+grain(x*.032f,y*.137f,23)*4.66f;
        s.color[i]+=white*tooth;
    }
}
void draw(Stage&s){
    Tide t(s.t*143);
    float turn=S(2,118,t.f);
    V aim(-16+12*turn,47-12*turn+2*t.yawn,10);
    V eye(-54+33*turn,153+18*turn,331-9*turn);
    s.cam=View(s.W,s.H,eye,aim,1.36f-.22f*turn+.124f*S(107,143,t.f));
    s.shadows(996,{-374,529,184},{},1.45f);
    pool(s,t);beast(s,t);etch(s,t);
}
}
