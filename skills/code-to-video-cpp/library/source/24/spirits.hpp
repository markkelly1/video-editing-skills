#pragma once
namespace spirits {
const V absinthe=rgb(0x31fbea),cherry=rgb(0xfa1f66),sky=rgb(0x95eaff),indigo=rgb(0x1d0438),hot=rgb(0xfd9c4a),cream=rgb(0xffedd6);
constexpr float slope=.110f,lip=21,R=112,D=73;
const V strike(-17,0,6);
float sizeAt(float y){return R*sqrt(pos(1-sq((lip-y)/D)));}
float radius(float tx){
    float b=slope*tx/D, c=lip/D,a=1/sq(R)+sq(b);
    return (sqrt(a-sq(c/R))-b*c)/a;
}
V strips(V r){
    float l=S(.104f,.019f,abs(r.x+.63f))*S(-.52f,.42f,r.y);
    float k=S(.065f,.013f,abs(r.z+.72f))*S(-.25f,.16f,r.y);
    float h=S(.148f,.038f,abs(r.x-.54f))*S(-.41f,.58f,r.y);
    float m=S(.074f,.036f,abs(r.y-.14f))*S(.37f,.88f,-r.z);
    float top=S(.122f,.017f,abs(r.y-.91f));
    return sky*(1.56f*l+.69f*top)+cream*(1.83f*k+1.03f*m)+cherry*(h*1.88f+.53f*sq(pos(r.x)))+absinthe*.24f*pow4(pos(-r.x));
}
// A suspended lattice of lights in the club. Large points on a distant
// lantern cage keep the shape of the out-of-focus aperture when we crane up.
void room(Stage&b,V eye,V aim,float lens,float f){
    b.cam=View(b.W,b.H,eye,aim,lens);
    b.def={7,2,23};
    for(int j=0;j<19;j++){
        float a=(j-9)*.14f;
        V dir(sn(a),0,-cs(a));
        V root=dir*(490+160*noise(j,7))-Y*610;
        V tint=cs(a*3+.81f)<0?cherry:(j%2==0?hot:absinthe);
        b.stick(root-Y*1120,root+Y*830,15+32*noise(j,4),tint*.14f,WALL);
        for(float q:{-.095f,.095f})b.stick(root+X*(q*500)-Y*1080,root+X*(q*500)+Y*920,3.2f,tint*.32f,LAMP);
        for(int i=-7;i<8;i++){
            V p=root+Y*(i*101+63*sn(3*j))-dir*134;
            float r=(6+24*sq(noise(i,j)))*1.28f;
            V k=mix(tint,cream,.35f*noise(j,i))*noise(j,i,7)*(.74f+.27f*cs(.063f*f+j-i));
            b.egg(p,{r,r,r},k,LAMP,14,9);
        }
    }
    b.develop([](Surface a,int x,int y){return a.c*(a.mat==LAMP?1.f:.4f+.65f*satdot(a.n,-X));});
    b.color=b.blur(b.color,2,2);
}
// The fastest two fronts at every point determine both rejecta and the
// compressed wall. Work on a disc unrolled past its rim using the change in height.
struct Bath{
    float f,dt;
    Frame glass,cube;
    static constexpr int N=609;
    vector<V> deposit;
    Bath(float f,bool plain):f(f),dt(f-22),glass(pose({},0,0,atanf(slope))){
        float plunge=81-.42f*f-.095f*sq(f);
        float bob=dt<0?plunge:25.78f-19*S(0,6,dt)-18*sn(.297f*dt)*expf(-dt*.051f);
        float settle=pos(dt);
        V o=strike+V(22*S(19,0,f)+50*S(1,91,dt)-10*S(91,135,dt),bob,-26*S(0,84,dt));
        cube=pose(o,-.86f+1.7f*S(0,74,f)+.31f*S(69,143,f),.32f+.28f*sn(.097f*f)*expf(-settle*.014f),-.43f+.63f*sn(.055f*f+.12f)*expf(-settle*.011f)+.068f*sn(.173f*f));
        if(plain||dt<0)return;
        deposit.resize(N*N);
        struct Front {float a=100,b=100,id=0;};
        vector<Front> best(N*N);
        // Time of nucleation travels out from the struck point in a rough
        // circle, then continues up the meniscus. Larger cells suppress
        // small neighbours. Front speeds decay towards their final radius.
        for(int j=-8;j<=8;++j)for(int i=-8;i<=8;++i){
            float x=(i+randpm(i,j,2)*.47f)*20,z=(j+randpm(i,j,5)*.48f)*20;
            float d=len(V(x,z)-V(strike.x,strike.z));
            float age=dt-3-d*.50f-21*noise(i,j,6);
            if(age<=0)continue;
            float extent=11+12*noise(i,j,4);
            float r=extent*(1-expf(-age*.074f));
            float id=noise(j,i,6);
            float ax=1+.155f*randpm(i,j,8),az=1/ax;
            int a=304+int(2*x),b=304+int(2*z),w=int(2.5f*r+11);
            for(int y=max(0,b-w);y<=min(N-1,b+w);y++)
              for(int u=max(0,a-w);u<=min(N-1,a+w);u++){
                Front& h=best[y*N+u];
                float val=sqrt(sq((u-a)*ax)+sq((y-b)*az))*.5f-r;
                if(val<h.a){h.b=h.a;h.a=val;h.id=id;}
                else h.b=min(h.b,val);
            }
        }
        for(int j=0;j<N;j++)for(int i=0;i<N;i++){
            auto h=best[j*N+i];
            float at=max(h.a,.56f*(h.a-h.b));
            deposit[j*N+i]=V(1-S(-2.2f,-.24f,at),g(at,-.49f,.72f)*S(2,-.13f,h.a),h.id);
        }
    }
    V dye(float x,float z,float wet){
        float t=sn(.053f*x+.066f*z),u=grain(x*.045f,z*.045f,72);
        float d=len({x-strike.x,z-strike.z});
        float v=.49f+.19f*t+.17f*u+.13f*sn(.22f*z-.12f*x+u*3);
        V base=mix(rgb(0x18052c),rgb(0x9909d6),v);
        base+=cherry*(.071f+.24f*g(x,65,32));
        if(deposit.empty())return base;
        float whirl=.20f*sn(dt*.048f-.039f*d)*S(0,12,dt);
        float s=sn(whirl),c=cs(whirl);
        float a=x*c+z*s+2.2f*t+1.8f*u+.41f*grain(.34f*x,.31f*z);
        float b=z*c-x*s+2.1f*sn(x*.14f+u+z*.093f)+.44f*grain(.31f*x,.47f*z);
        V m=sample(deposit,N,N,2*a+304,2*b+304);
        float hue=sat((x+63)/136+.23f*(m.z-.47f)+.09f*sn(u*.5f+dt*.07f));
        V bright=mix(rgb(0x29f8eb),rgb(0x7d69f6),S(.05f,.57f,hue));
        bright=mix(bright,rgb(0xff777e),S(.49f,.99f,hue));
        bright+=cream*(.059f+sq(grain(x*.15f,z*.15f,52))*.21f+.09f*wet);
        float saturn=g(m.x,.65f,.12f)*sq(.6f+.4f*t);
        base*=1-.61f*S(.01f,.52f,m.y);
        bright*=.89f+.13f*t+.26f*u;
        return mix(base,bright,m.x*(.49f+.43f*m.z)) + mix(rgb(0x5729c1),rgb(0xe54c88),hue)*m.y*.73f+cream*saturn*.23f;
    }
    float iceDistance(V p)const{
        V q=cube.inverse(p);
        return len({pos(abs(q.x)-17),pos(abs(q.y)-17),pos(abs(q.z)-17)})-5;
    }
    float height(float x,float z,float moment=-1)const{
        float dt=moment<0?this->dt:moment;
        float d=len(V(x-strike.x,z-strike.z)),a=atan2f(x-strike.x,z-strike.z);
        float u=pos(dt),front=15+u*2.24f;
        float tongue=sn(7*a+.44f*sn(a*5)+.23f*u);
        float r=d-front+3.1f*sn(5*a+u*.083f)+1.7f*sn(8*a);
        float petal=(.5f+.5f*tongue)*(.69f+.31f*sn(3*a+.58f));
        float crown=g(r,0,6.7f+S(15,33,dt)*4)*(3.7f+9.3f*petal+2.6f*sn(4*a))*window(.4f,7,11,24,dt);
        float swell=(8.4f*g(r,0,13)+6.6f*sn(.28f*r+.66f)*g(r,-14,29))*window(-1,8,34,59,dt);
        float lap=sn(.263f*d-.47f*dt+.32f*sn(4*a))*(4+sn(6*a))*window(0,27,59,123,dt);
        float idle=(.54f-.32f*S(29,92,dt))*sn(.147f*x+.119f*z-.14f*f+.97f*sn(.082f*z))+.27f*cs(.23f*z-.086f*f+.72f*sn(.119f*x));
        return idle+(crown+swell+lap*S(3,29,d))*S(114,89,len({x,z}));
    }
};
// Each thin sheet has a separate travel time, direction of throw
// and pinch point. Its leading bead keeps the speed it had at detachment.
void ribbons(Stage&s,const Bath&b){
    if(b.dt<0||b.dt>56)return;
    for(int j=0;j<16;++j){
        float a=tau*(j+.27f*randpm(j,84))/16;
        V axis(sn(a),0,cs(a)),side(cs(a),0,-sn(a));
        float contact=1.9f+5.8f*noise(j,8)+.91f*cs(3*a);
        float age=b.dt-contact;
        if(age<0||age>39)continue;
        float pinch=1.72f+5.34f*noise(j,71);
        float radius=17+contact*2.24f-2.72f*sn(5*a+contact*.083f)-1.62f*sn(8*a);
        float speed=4.49f+4.02f*noise(j,13);
        V base=strike+axis*radius;
        base.y=b.height(base.x,base.z,contact)-2;
        V vel=axis*(3.32f+1.7f*noise(j,1))+side*(1.54f*randpm(j,10))+Y*speed;
        auto point=[&](float t){return base+vel*t-Y*(.322f*t*t);};
        auto slopeDown=[](V p){p.y-=p.x*slope;return p;};
        float pearl=1.02f+1.39f*noise(j,21);
        float shrink=S(pinch,pinch+2.67f+2.43f*noise(j,7),age);
        float t=age;
        V top=point(t);
        float size=pearl*S(0,2.7f,t);
        if(top.y>0&&size>.1f){
            V p=slopeDown(top);
            float neck=.7f*g(age,pinch,1.84f);
            s.egg(p,{size,size*(1.04f+neck),size},mix(cherry,sky,.46f),GLINT,17,11,alignY({},vel-Y*(.644f*age)));
        }
        for(int k=0;k<5;++k){
            float launch=pinch+1.4f*noise(k,j)-.94f;
            float dt=age-launch;
            if(dt<0)continue;
            V slip=side*randpm(j,k,18)*1.16f+Y*randpm(k,j,21)*.84f;
            V p=top-(vel-Y*.644f*launch)*(.29f*k)+slip*dt;
            if(p.y<-3)continue;
            float r=pearl*(.21f+.21f*noise(j,k,29))*S(0,1.52f,dt);
            s.egg(slopeDown(p),{r,1.41f*r,r},sky,GLINT,10,7,alignY({},vel+slip-Y*.644f*t));
        }
        if(shrink>.999f||age<.01f)continue;
        V root=strike+axis*(radius+age*2.06f);
        float wave=b.height(root.x,root.z);
        root.y=wave-4;
        // Let the base move under the flying lip. The radial section
        // curves outwards while its edges fall away under gravity.
        V head=mix(top,root,shrink);
        float width=(4.7f+4.3f*noise(j,16))*S(0,1.49f,t)*(1-shrink);
        float curl=randpm(j,5);
        s.grid(19,24,SILK,[&](float u,float v){
            float pinching=g(v,.84f,.19f)*S(pinch-3.1f,pinch+.17f,age);
            float arc=sn(u*tau),h=cs(u*tau);
            float span=width*(.08f+1.02f*sq(1-v));
            float wall=(.85f+2.3f*(1-v))*(1-.69f*pinching);
            V p=mix(root,head,v);
            p-=axis*((head.x-root.x)*axis.x+(head.z-root.z)*axis.z)*.31f*sn(pi*v);
            p+=side*(curl*2.51f*sn(pi*v)+arc*span);
            p+=axis*(wall*h+arc*arc*(1-v)*2);
            p.y-=sn(pi*v)*sq(arc)*width*.53f+.97f*S(.84f,1.f,v);
            return Point(slopeDown(p),{},p.x,p.z);
        },true);
    }
}
void liquid(Stage&s,const Bath&b){
    Local local(s,b.glass);
    s.grid(472,142,SILK,[&](float u,float v){
        float x=sn(tau*u),z=cs(tau*u),r=radius(x)*v;
        float edge=S(.94f,1.f,v);
        float h=b.height(r*x,r*z)*(1-edge)+1.39f*edge;
        V q{r*x,h-slope*r*x,r*z};
        float cap=b.iceDistance(b.glass(q));
        q.y+=1.7f*g(pos(cap),0,2.75f);
        return Point(q,{},r*x,r*z);
    },true);
    s.grid(472,25,SILK,[&](float u,float v){
        float a=tau*u,x=sn(a),z=cs(a),r=radius(x),y=-slope*r*x;
        float tide=.65f+.16f*sn(a*11+b.dt*.13f)+.12f*cs(a*15-.18f*b.dt);
        float rise=S(34,66,b.dt)*tide+window(27,38,39,58,b.dt)*.4f;
        float yy=min(lip-.5f,y+1.34f+v*(.45f+(lip-y-1.45f)*rise));
        float k=mix(r,sizeAt(yy),S(0,.15f,v))-.33f*v;
        float uv=r+yy-y-1.34f;
        return Point({x*k,yy,z*k},V(v,0),x*uv,z*uv);
    },true);
    ribbons(s,b);
    for(int j=0;j<198;j++){
        float a=tau*noise(j,32),launch=1.67f+11*sq(noise(j,7));
        float t=b.dt-launch;
        if(t<0||t>43)continue;
        V d(sn(a),0,cs(a));
        float r=14+launch*2.24f-3.1f*sn(a*5+launch*.083f)-1.7f*sn(a*8);
        V p=strike+d*r;
        float y=b.height(p.x,p.z,launch)-1.8f;
        V vel=d*(1.76f+2.68f*noise(j,26))+Y*(3.46f+5.04f*noise(j,2));
        V q=p+Y*y+vel*t-Y*(.24f*sq(t));
        q.y-=q.x*slope;
        float size=(.27f+1.05f*pow2(noise(j,14)))*S(0,3.8f,t);
        if(q.y< -slope*q.x&&len({q.x,q.z})<110)continue;
        s.egg(q,{size,size*1.36f,size},absinthe,GLINT,10,7,alignY({},vel-Y*(.48f*t)));
    }
}
// Melted corners are tangent to the six planar faces. Keep the small
// thermal grooves and scatter in the ice's own moving coordinate system.
void ice(Stage&s,const Bath&b){
    Local slab(s,b.cube);
    for(V a:{X,Y,Z})for(float sign:{1.f,-1.f}){
        V o=a*sign*22,h=a.z?X:Z,v=cross(a,h);
        s.grid(48,48,GEM,[&](float u,float t){
            V p=o+h*((u-.5f)*44)+v*((t-.5f)*44);
            V c(clamp(p.x,-17.f,17.f),clamp(p.y,-17.f,17.f),clamp(p.z,-17.f,17.f));
            V n=unit(p-c);
            p=c+n*(5+.097f*grain(p.x*.15f+p.z*.133f,p.y*.22f+p.z*.097f));
            return Point(p,{},p.x,p.z);
        });
    }
}
V face(V n,V v,V point,const Bath&b){
    V r=n*(2*dot(n,v))-v;
    float nv=dot(n,v);
    V p=b.cube.inverse(point);
    
    V ray=b.cube.inverse(point-v*.75f+n*(.75f*nv-sqrt(1-sq(.75f)*(1-sq(nv)))))-p;
    float t=1e3f;V far;
    for(V a:{X,Y,Z}){
        float dir=dot(ray,a);
        float d=(copysignf(21.95f,dir)-dot(p,a))/dir;
        if(d<t&&d>0){far=a*copysignf(1.f,dir);t=d;}
    }
    V exit=p+t*ray;
    float grit=grain(exit.x*.23f+exit.y*.17f,exit.z*.12f-exit.y*.15f);
    float edge=S(31,41,max({abs(exit.x)+abs(exit.y),abs(exit.x)+abs(exit.z),abs(exit.y)+abs(exit.z)})+2*grit);
    float bubble=grain(p.x*.37f+p.z*.217f,p.y*.44f+p.z*.11f);
    float frost=S(.28f,.72f,grit+sq(bubble)*.34f);
    V t1=unit(b.cube.dir(ray-2*far*dot(far,ray)));
    V refl=strips(t1);
    float split=g(p.x*.33f+.48f*p.z-p.y+1.66f*grit,5,.53f);
    V body=mix(rgb(0x28184c),sky,.21f+.45f*edge+.29f*frost+.34f*split);
    body+=refl*(.17f+.19f*edge)+sky*(.27f*sq(pos(n.y))+.14f*sq(bubble));
    body+=strips(r)*(.29f+.61f*sq(1-nv))+white*pow4(1-nv)*143;
    body*=.77f;
    return body/(1+pos(luma(body)-169)*.00263f)+sky*(.4f*S(.76f,.91f,bubble));
}
void shell(Stage&s,const Bath&b){
    Local local(s,b.glass);
    s.grid(432,59,GLASS,[&](float u,float v){
        float y=lip-(D+2)*sn(v*pi*.5f),a=tau*u;
        float ribs=pow4(.5f+.5f*cs(32*a+.31f*sn(pi*v)))*S(.07f,.61f,v);
        float r=(R+1.5f+1.65f*ribs)*cs(pi*.5f*v);
        return Point({r*sn(a),y,r*cs(a)},{ribs,v},a,v);
    },true);
    hoop(s,{0,lip,0},X*(R+.5f),Z*(R+.5f),1.49f,cream,METAL,334,16);
    hoop(s,{0,lip-3,0},X*(R+1.54f),Z*(R+1.54f),.38f,hot,METAL,334,8);
    lathe(s,{0,-126,0},Y*80,X,Z,[](float t){float d=6+21*pow8(t)+2.7f*g(t,.73f,.059f);return V(d,d);},absinthe,STEEL,51,52);
}
void draw(Stage&s){
    Bath b(s.t*143,s.control);
    float f=b.f,crane=S(9,135,f);
    V aim(0,11+8*g(f,31,22)-13*crane,0),eye(-53+133*s.t,92+159*crane,360-76*crane);
    float lens=1.214f+.102f*crane;
    Stage club(s.w/3,s.h/3,1,s.t,'d');
    room(club,eye,aim,lens,f);
    s.cam=View(s.W,s.H,eye,aim,lens);
    liquid(s,b);ice(s,b);
    Stage cut(s.w,s.h,s.ss,s.t,'d');
    cut.cam=s.cam;shell(cut,b);
    cut.raster<false>();s.raster<false>();
    s.color.assign(s.w*s.h,{});
    for(int y=0;y<s.H;y++)for(int x=0;x<s.W;x++){
        int j=y*s.W+x;
        Hit h=s.hits[j],cr=cut.hits[j];
        V c=sample(club,x*(float(club.w)/s.W),y*(float(club.h)/s.H));
        if(h.t>=0){
            Surface a=s.surface(h);
            V n=a.n,v=a.view;float nv=dot(n,v);
            V refl=strips(2*nv*n-v);
            if(a.mat==SILK){
                V body=b.dye(a.u,a.v,a.c.x);
                float under=g(a.p.x,b.cube.p.x+5,25)*g(a.p.z,b.cube.p.z-9,24);
                float light=.63f+.21f*n.y+.26f*pos(-n.x);
                c=body*(light*(1-.58f*under)) + refl*(.123f+.57f*sq(1-nv)-.058f*crane) + sky*(.18f*pow4(1-nv));
                float cap=b.iceDistance(a.p);
                c*=1-.50f*g(cap,1.6f,4.9f);
                c+=sky*(.67f*g(cap,.68f,.47f)+.18f*g(cap,1.9f,.83f))*(1-window(18,23,37,47,f));
                // Trace the first reflection against the moving ice slab.
                V origin=b.cube.inverse(a.p);
                V dir=b.cube.inverse(a.p+2*nv*n-v)-origin;
                float near=-1e4f,far=1e4f;
                for(V ax:{X,Y,Z}){
                    float d=dot(ax,dir);
                    float k=-dot(ax,origin)/d,t=21.5f/abs(d);
                    near=max(near,k-t);far=min(far,k+t);
                }
                if(far>near&&near>0){
                    V entry=origin+dir*near;
                    float edge=abs(entry.x)+abs(entry.y)+abs(entry.z);
                    float fade=S(56,13,near)*S(.61f,6,far-near);
                    c=mix(c,mix(indigo,sky,.19f+.27f*sn(edge*.43f)+.43f*sq(n.y)),.39f*fade);
                }
            }else if(a.mat==GEM)c=face(n,v,a.p,b);
            else c=mix(rgb(0xb423d2),sky,S(.91f,.1f,nv))*(.46f+.51f*pos(n.y))+refl*.74f+cream*pow4(1-nv);
        }
        if(cr.depth>h.depth){
            Surface a=cut.surface(cr);
            V n=a.n,v=a.view;float nv=dot(n,v);
            V r=2*nv*n-v;
            float edge=pow4(1-nv);
            V fres=strips(r)+white*(184*edge);
            if(a.mat==METAL)c=a.c*(.29f+.51f*pos(n.y))+fres*.58f;
            else if(a.mat==STEEL)c=c*.27f+fres*.77f+sky*(.17f+.63f*edge);
            else{
                
                float fill=S(3.7f,-2.43f,a.p.y);
                float rib=a.c.x;
                float line=window(.057f,.071f,.074f,.09f,a.v);
                V dark=mix(indigo,rgb(0x72118b),.36f+.25f*sn(a.u*11)+.33f*radius(n.x)/R);
                V base=mix(dark,absinthe,.31f*sq(pos(-n.x))+.21f*rib)+cherry*.49f*sq(pos(n.x));
                
                c=mix(c,base,fill*(.84f-.56f*edge));
                c=c*(.95f-.43f*edge)+fres*(.24f+.77f*edge+.26f*rib)+cherry*.17f*line;
            }
        }
        s.color[(y/s.ss)*s.w+x/s.ss]+=c*(1.f/(s.ss*s.ss));
    }
    auto shine=s.color;
    for(auto& c:shine)c*=S(109,238,luma(c));
    auto glow=s.blur(shine,s.w/86,2);
    for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
        int i=y*s.w+x;
        V c=s.color[i]+glow[i]*.14f;
        float edge=sq(x*2.f/s.w-1)+sq(y*2.f/s.h-1);
        s.color[i]=c*(1.02f-.142f*edge)+white*(2.4f*randpm(x,y));
    }
}
}
