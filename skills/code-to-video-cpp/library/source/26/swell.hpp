#pragma once
namespace swell {
const V rag=rgb(0xffefce),print=rgb(0x1f111c),leaf=rgb(0xf1b249),walnut=rgb(0x511728),rose=rgb(0xf05a37),gilt=rgb(0xffdfa2);
const V damask=rgb(0xa72b25),azur=rgb(0x298395),plum=rgb(0x311534);
struct Beat{
    float f,in,blast,breath,fade;
    Beat(float f):f(f){
        in=.86f*window(-1,14,15,29,f)+.78f*window(26,44,46,58,f)+window(55,78,81,97,f)+0.15f*window(106,119,122,139,f);
        blast=.4f*window(18,27,31,39,f)+.69f*window(47,56,62,72,f)+window(82,92,125,143,f);
        breath=S(58,81,f);
        fade=window(115,126,129,139,f);
    }
};
// Tapered creases in the upper vermilion turn outward and down as the
// singer opens. The moving attachment ring encloses a recessed dark bowl.
void vowel(Stage&s,float open,float voice,float f){
    float w=9.8f-(.31f+voice*4.53f)*open;
    float h=.46f+open*(6.7f+2.75f*voice),mid=-6.2f-.67f*h;
    auto at=[&](float a,float add){
        float x=cs(a),y=sn(a);
        float arc=(1-open)*(.95f-2.4f*x*x);
        float lip=.51f*g(x,0,.24f)*pos(y);
        return V((w+add)*x,mid+(h+add)*y-arc-lip,16-1.44f*x*x+.65f*sn(3*a)*open);
    };
    s.grid(44,9,LIPS,[&](float u,float v){
        V p=at(tau*u,.78f);p=mix(V(0,mid,14),p,v);
        V c=mix(print,damask,open*S(.68f,.98f,v)*sq(pos(-sn(tau*u))));
        return Point(p,c,u*49,v*8);
    },true);
    s.grid(56,16,WAX,[&](float u,float v){
        float a=tau*u,b=tau*v;
        V p=at(a,1.21f+1.54f*cs(b));
        p.z+=.49f+1.98f*sn(b);
        V c=mix(damask,rose,.34f+.24f*sn(b));
        return Point(p,c,u*51,v*10);
    },true,true);
    if(open>.1f){
        float size=S(.1f,.47f,open);
        s.egg({0,mid-.65f*h,15.2f},{w*.69f,h*.23f*size,.77f},rose,WAX,20,9);
    }
    wire(s,{-5,mid-h-4,12},{-2,mid-h-5,14},{3,mid-h-5,14},{5,mid-h-3.6f,12},.49f,walnut,LINE,10,5);
}
void eye(Stage&s,const Beat&b,int k,float d,float wake,float voice){
    float f=b.f;
    float lift=2.6f*wake+.78f*sn(.123f*f+float(k));
    float lid=1-window(17+k*.42f,20+k*.41f,21+k*.42f,25+k*.34f,f)-window(73-k*.55f,77-k*.46f,82-k*.41f,85-k*.38f,f);
    float height=.47f+(2.73f+wake)*lid;
    V mid(d*7.24f,7.8f+lift*.47f,10.84f);
    Local bend(s,pose(mid,d*.18f,0,d*.18f*(voice-.5f)));
    s.egg({},{5.59f,height,3.47f},rag,EYE,27,13);
    float look=1.36f*sn(.67f*k+.041f*f)+.32f*S(61,91,f);
    V iris(look-d*.44f,mix(-.87f,.58f,wake)*lid,3.05f);
    s.egg(iris,{2.58f,height*.84f,.74f},print,IRIS,18,10);
    s.egg(iris+V(-.74f,.39f*lid,.69f),{.69f,.83f*lid,.24f},rag,GLINT,10,6);
    for(float t:{-1.f,1.f}){
        s.tube(19,7,LINE,t<0?walnut:print,[&](float j){
            float a=pi*j;
            return V(5.8f*cs(a),t*(height*.94f+.28f)*sn(a),1.49f+.51f*sn(a));
        },[&](float j){return .17f+(t==1?.93f:.48f)*sn(pi*j);});
    }
    V l(-5.75f*d,4.49f+lift+2.32f*voice,1.27f);
    V h(6.78f*d,5.88f+lift,0);
    wire(s,l,l+V(2*d,3,2),h+V(0,3,1),h,[](float t){return 1.94f*pos(sn(pi*t))+.19f;},walnut,HAIR,15,8);
}
void visage(Stage&s,const Beat&b,int k){
    float f=b.f,voice=noise(k,7);
    float wake=window(80,91,129,143,f);
    float half=window(15,26,30,41,f)*g(k,2,1.8f)+window(45,57,61,72,f)*g(k,5,1.61f);
    float open=.21f*half+wake*(.88f+.105f*sn(.37f*f+k)+.071f*sn(.19f*f))+b.fade*.043f;
    float bulge=window(68,81,84,91,f);
    float roll=(.039f+voice*.084f)*sn(f*.096f+k*.87f);
    Local head(s,pose({0,0,16+3.2f*half+5*wake},-.13f*sn(.63f*k+.071f*f),-.13f-.24f*wake+.064f*cs(.13f*f+k),roll));
    // Fluted halo. The comb of leaves reinforces the line of each pipe.
    for(int i=-2;i<=2;i++){
        float t=i*.43f;
        V p(sn(t),cs(t),0);
        s.egg(p*19+Z*2,{4.2f,8+4*voice+2*cs(i*pi),4.96f},i%2?leaf:azur,METAL,13,9,pose({},0,0,-t));
        s.egg(p*23+Z*5,{1.17f,2.4f,1.31f},gilt,METAL,9,6,pose({},0,0,-t));
    }
    s.egg({},{20.1f,23.89f,12.71f},gilt,FACE,41,25);
    s.egg({0,-15-open*4,5},{12.6f,9.3f,7.8f},gilt,FACE,25,13);
    for(float d:{-1.f,1.f}){
        V cheek(12.44f*d,-1.69f+1.05f*open,7.7f);
        s.egg(cheek,{7.44f+1.1f*bulge,8.21f,5.63f+2.12f*bulge},mix(gilt,rose,.34f),FACE,23,15);
        for(int j=0;j<3;j++)s.egg(cheek+V(d*(.49f+j),1.84f*sn(j*3.78f),5.31f+2*bulge),{.52f,.53f,.49f},damask,LINE,7,5);
        s.egg({19.57f*d,2.7f,2},{3.77f,6.5f,3.2f},leaf,METAL,15,8);
        eye(s,b,k,d,open,voice);
    }
    lathe(s,{0,-2.63f,10},Y*15,X,Z,[&](float t){
        return knots<V>(t,{{1,1,7},{4.49f,4.63f,6.33f+2*voice},{3.21f,3.78f,4.59f},{2.37f,2.49f,1.61f},{1.5f,1,0}});
    },gilt,FACE,22,21);
    for(float d:{-1.f,1.f}){
        s.egg({d*3.06f,-.18f,16.5f},{2.4f,2.06f,2.61f},leaf,FACE,15,9);
        s.egg({d*3.06f,-1.34f,17.97f},{.96f,.74f,.88f},walnut,LASH,11,6);
    }
    vowel(s,open,voice,f);
    if(k%3!=1)for(float d:{-1.f,1.f}){
        s.tube(34,9,HAIR,k%2?walnut:leaf,[&](float u){
            float lift=4*open+.73f*sn(f*.23f+k);
            return knots<V>(u,{{2*d,-3.1f,17.71f},{8*d,-4.7f+open*1.8f,17.46f},{15*d,-7+lift,14.84f},{18*d,-4+lift,14.73f},{16*d,-2.53f+lift,15.03f},{14*d,-4+lift,15.4f}});
        },[&](float t){return .13f+2.37f*powf(pos(sn(pi*powf(t,.61f))),.76f)*(1-.53f*t);});
    }
}
void pipes(Stage&s,const Beat&b){
    for(int j=-5;j<=5;j++){
        float x=j*48,peak=263-abs(j)*24;
        for(float side:{-1.f,1.f}){
            V root(x+side*9,-100,-59);
            spool(s,root,root+Y*peak,8.4f,8.7f,azur,METAL,19);
            for(float h:{-8.f,-4.f,1.f})hoop(s,root+Y*(peak+h),X*8.9f,Z*8.9f,1.28f,gilt,METAL,21,6);
        }
    }
    for(int i=0;i<8;i++){
        float x=(i-3.5f)*47.8f,step=abs(i-3.5f);
        float rise=window(78,91,130,143,b.f);
        float y=73-step*8.5f+(i%2)*5.4f+10*b.blast+2.4f*sn(.41f*b.f+i*2)*rise;
        float len=y+54+(3.5f-step)*6;
        Local pipe(s,pose({x,0,16-4*step}));
        lathe(s,{0,0,0},Y*len,X,Z,[](float t){
            float r=knots<float>(t,{12,16,18,18,18,18,18,18,18,18,19,21});
            return V(r,r);
        },rag,STEEL,58,19);
        for(float w:{0.f,1.f,2.f})for(float k:{0.f,1.f}){
            float z=w==0?18.f:w==1?y-27:len-5;
            float r=w==0?15.f:w==1?18.f:21.f;
            hoop(s,Y*(z+k*4.17f),X*r,Z*r,k?2.41f:1.19f,w==1?rose:leaf,METAL,39,8);
        }
        for(int k=-3;k<=3;++k){
            float a=k*.41f;
            V d(sn(a),0,cs(a));
            wire(s,d*18.78f+Y*(y+34),d*18.91f+Y*(y+35),d*19.7f+Y*(len-9),d*20.77f+Y*(len-8),.85f,leaf,METAL,8,6);
        }
        Local head(s,pose(Y*y,-.045f*(i-3.5f)));
        visage(s,b,i);
    }
}
void claviers(Stage&s,const Beat&b){
    box(s,{0,-7,0},{213,7,56},damask,CLOTH);
    for(float q:{-14.f,-3.f})s.stick({-219,q,56},{219,q,56},2.13f,leaf,METAL,12);
    for(int j=0;j<42;j++){
        float x=(j-20.5f)*9.4f;
        float playing=b.blast*sq(pos(cs(.27f*b.f+j*1.81f)));
        Local key(s,pose({x,-4,56},0,.021f+.158f*playing));
        box(s,{0,0,14},{4.41f,3.1f,17.1f},rag,CREAM);
        if(j%7!=2&&j%7!=6)box(s,{4.56f,4.91f,8},{2.53f,3.12f,10.3f},print,LASH);
    }
    box(s,{0,-18,27},{217,3.18f,64},walnut,CLOTH);
    box(s,{0,-22,24},{221,2,69},leaf,METAL);
}
void wind(Stage&s,const Beat&b){
    float h=23+60*b.in;
    for(float r:{-1.f,1.f}){
        float w=88;
        Local boxcentre(s,pose({r*99,-27,27}));
        V origin(0,-h,0);
        int folds=5;
        s.grid(84,folds*6,SILK,[&](float u,float v){
            float t=u*tau+pi,crease=.5f+.5f*cs(v*tau*folds);
            float width=12.2f-5.1f*b.in;
            float x=sp(sn(t),.245f)*(w-width*crease);
            float z=sp(cs(t),.25f)*(52-width*crease);
            V tint=mix(damask,rose,.77f-.71f*crease);
            return Point({x,-h*v,z},tint,u*465,v*106);
        },true);
        for(int j=0;j<folds;++j){
            float y=-h*(j+.5f)/folds;
            s.tube(67,6,LINE,gilt,[&](float t){
                return V((w-.5f)*sp(sn(t*tau),.245f),y,52*sp(cs(t*tau),.25f));
            },.81f,Y);
        }
        rounded(s,origin,{94,5,56},walnut,CLOTH,.18f,28,13);
        for(int i=0;i<10;++i)s.egg(origin+V(i*18-81.f,-.12f,55.71f),{1.72f,1.72f,1.55f},leaf,METAL,9,7);
        for(float q:{-1.f,1.f}){
            float reach=.5f*sqrt(115*115-h*h);
            V a(reach,0,56),b(-reach,-h,56);
            a.x*=q;b.x*=q;a.z+=q*1.39f;b.z=a.z;
            V diff=a-b;
            V m=(a+b)*.5f;
            Local brace(s,pose(m,0,0,atan2f(diff.y,diff.x)));
            box(s,{},{len(diff)*.5f,2.55f,1.54f},gilt,METAL);
            for(float j:{-1.f,0.f,1.f})s.egg({j*len(diff)*.5f,0,1.5f},{4.37f,4.37f,2.81f},azur,METAL,15,7);
            for(float j:{-1.f,0.f,1.f})s.egg({j*len(diff)*.5f,0,3.74f},{1.79f,1.79f,.98f},leaf,METAL,12,7);
        }
    }
}
void casework(Stage&s){
    quad(s,{0,0,-111},X*637,Y*513,plum,WALL,9,9);
    for(float r:{-1.f,1.f}){
        V bottom(r*213,-165,32);
        rounded(s,bottom+Y*141,{15,173,22},azur,CLOTH,.37f,19,11);
        for(int i=-1;i<=1;++i)s.stick(bottom+V(i*9,0,19),bottom+V(i*9,316,19),3.8f,i?leaf:gilt,METAL,11);
        for(int j=0;j<7;j++){
            V p=bottom+V(32*r,37+j*42,21);
            s.egg(p,{11,18,6},leaf,METAL,16,9,pose({},0,0,-r*.61f));
            s.egg(p+Z*6,{4,9,2},rose,METAL,11,6,pose({},0,0,-r*.61f));
        }
        // The pierced corner scrolls stop just outside the adjacent pipe.
        s.tube(58,10,METAL,leaf,[&](float t){
            float a=t*7.71f;float k=14.23f*(1-.79f*t);
            return V(r*(204+k*cs(a)),108+k*sn(a),53);
        },[&](float t){return 2.7f-.91f*t;});
        for(float k:{0.f,8.f,16.f}){
            V A(r*216,97+k,28),B(0,186+k,13);
            wire(s,A,A+V(-r*42,49,0),B+V(r*52,-28,0),B,k==8?6.33f:2.58f,k==8?damask:leaf,METAL,36,10);
        }
    }
    for(int i=0;i<5;i++){
        float y=-148+22*i;
        s.stick({-225,y,-21},{225,y,-21},10.7f,azur,METAL,13);
    }
}
// A spindle is cut deepest at mid-stroke. Compressing its exposed width
// towards the ends leaves a small gap of rag paper between adjacent cuts.
float spindle(float x,float y,float width,float period,float span,float aa,bool constant){
    float row=y/period,ax=tor(x/span+floorf(row+.5f)*.283f)*2;
    float swell=constant?.043f:width*sqrt(pos(1-ax*ax));
    return S(swell+aa,swell-aa,tor(row));
}
void draw(Stage&s){
    Beat b(s.t*143);
    float crane=S(6,104,b.f);
    V eye(-79+128*crane-64*S(104,143,b.f),-54+39*crane-17*S(88,143,b.f),389+123*crane),target(0,-4+69*crane,33);
    s.cam=View(s.W,s.H,eye,target,1.093f+.082f*S(112,143,b.f)-.033f*crane-.115f*(1-crane));
    s.shadows(1237,{-321,401,433},{0,32,17},1.177f);
    casework(s);pipes(s,b);wind(s,b);claviers(s,b);
    V light=unit({-.62f,.78f,.64f});
    s.develop([&](Surface a,int x,int y){
        bool pipe=a.mat==STEEL,dark=a.mat==IRIS||a.mat==LIPS||a.mat==LASH;
        float nv=satdot(a.n,a.view);
        float l=pos(dot(a.n,light));
        float cast=l>0?s.visibility(a.p+a.n*.27f,.63f):0;
        float shade=sat(.99f-.61f*l*(.18f+.82f*cast)-.23f*nv-.23f*luma(a.c)/228);
        float shine=pow16(satdot(a.n,unit(light+a.view)));
        shade=sat(shade-.28f*shine);
        V col=a.c;
        if(pipe)col=mix(azur,rag,.52f+.33f*nv);
        if(a.mat==SILK)shade=.23f+.36f*shade+.163f*cs(a.v*.2963f);
        if(a.mat==FACE)shade=.84f*shade;
        if(a.mat==EYE||a.mat==CREAM)shade=.36f*shade;
        if(a.mat==HAIR)shade*=.79f;
        if(a.mat==GLINT)return rag;
        float u=a.u,v=a.v;
        float spacing=pipe?2.35f:1.85f;
        float pitch=pipe?1.f:.69f;
        float n=grain(u*.25f,v*.21f);
        float x1=u+.34f*v,y1=v+.26f*sn(.16f*u+.097f*v)+.17f*n;
        if(pipe)y1+=2.86f*sn(.051f*u);
        if(a.mat==FACE)y1+=.64f*sn(.17f*u+.23f*v);
        if(a.mat==CLOTH||a.mat==WAX)y1+=u*.287f;
        float width=.024f+.638f*shade*(.54f+.46f*shade);
        float factor=.50f*len(s.cam.f.p-a.p)/(s.cam.lens*spacing*max(.27f,nv));
        float aa=clamp(factor,.086f,.43f);
        float first=spindle(x1,y1,width,spacing,24*pitch,aa,s.control);
        float second=s.control?0:spindle(y1+.37f*x1,x1-.41f*y1,.54f*S(.49f,.93f,shade),spacing*1.26f,22,aa,false)*S(.47f,.72f,shade);
        float strike=max(first,second);
        float outline=S(.33f,.05f,nv);
        float occlusion=contact(s,x,y,3);
        float hatch=sat(.92f*strike+.18f*sq(shade)+.53f*outline+.56f*occlusion);
        V page=mix(rag,col,a.mat==FACE?.48f:.76f);
        page=mix(page,rag,.26f*shine);
        if(dark)page=col;
        if(a.mat==LIPS||a.mat==IRIS)return page;
        if(a.mat==WALL)return mix(azur*.43f,print,.57f+.34f*strike);
        return mix(page,print,hatch);
    });
    for(int y=0;y<s.h;++y)for(int x=0;x<s.w;++x){
        int i=y*s.w+x;
        float rind=grain(x*.21f,y*.43f)+.37f*grain(x*.051f,y*.061f);
        s.color[i]+=white*(4.3f*rind+randpm(x,y)*4);
    }
}
}
