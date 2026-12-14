#pragma once
// A pair of knife edges passes through a whole blood orange. A local-space
// cellular field modulates absorption across each segment of the exposed wheel.
namespace Citrus {
enum Material { Skin=1,Flesh,Pith,Leaf,Bud,Knife,Edge,Drop,Wood,Seed };
struct Cell {V pigment; float height;};
struct Pulp {
    static constexpr int N=812;
    vector<Cell> t;
    static Cell build(float x,float y){
        float radius=sqrtf(x*x+y*y);
        if(radius>1.07f)return {V(1.f,.29f,.01f),0};
        float small=noise(x*173,y*157)-.5f;
        float warp=turbulence(x*7-11,y*8+4)-.5f;
        float skin=turbulence(x*39+2,y*45)-.5f;
        float r=radius+.015f*warp+.008f*skin;
        float axis=atan2f(y-.031f*(1-radius),x+.044f*(1-radius))+.081f*warp+.014f*skin+.008f*small;
        axis+=.057f*sinf(4*axis+.92f*radius)+.031f*cosf(2*axis)+.012f*sinf(9*axis)*radius;
        float division=(axis/tau+.5f)*11;
        float index=floorf(division+.5f);
        float id=int(index+11)%11;
        
        float a=id/11*tau-pi;
        float u=x*cosf(a)+y*sinf(a);
        float v=y*cosf(a)-x*sinf(a);
        float edge=(.5f-abs(division-index))*(tau/11)*r;
        float canal=.012f*abs(sinf(3*axis+.27f*sin(5*axis)))+.009f+.014f*skin;
        float star=.044f+.041f*sq(sinf(5*axis+.24f))+.028f*warp+.032f*skin;
        float line=.002f+.004f*sq(sinf(a*5))+.004f*smooth(.32f,.089f,r)+.006f*smooth(.71f,.935f,r);
        // Anisotropic cell metric follows fibres spreading from the pith.
        float X=(u+.22f*v+.014f*skin+.038f*warp)*11.1f+id*13.9f;
        float Y=(v-.32f*v*u+.005f*skin+.007f*warp+.015f*sinf(u*5.4f))*48.f;
        int xi=int(floorf(X)),yi=int(floorf(Y));
        float d0=10,d1=10,colour=0,along=0;
        for(int j=-1;j<=1;j++) for(int i=-1;i<=1;i++){
            unsigned code=unsigned(xi+i)*707047u+unsigned(yi+j)*819113u;
            float dx=xi+i+.095f+.81f*randn(code)-X,dy=yi+j+.096f+.808f*randn(code+1)-Y;
            float d=dx*dx+dy*dy;
            if(d<d0){d1=d0;d0=d;colour=randn(code+2);along=dy;}
            else d1=min(d,d1);
        }
        float lip=(sqrtf(d1)-sqrtf(d0));
        float border=expfast(-sq(lip/.152f));
        float redness=turbulence(x*2.6f-2,y*3.8f+3)+.271f*(colour-.5f)+.219f*warp+.131f*skin+.091f*sin(8*a)+.052f;
        float crimson=smooth(.38f,.695f,redness+.12f*smooth(.71f,.95f,r));
        V brilliant=V(1.24f,.126f,.0019f);
        V deep=V(.183f,.0015f,.0081f);
        V pigment=mix(brilliant,deep,crimson)*(.73f+.56f*colour+.26f*small+.31f*skin-.095f*along);
        pigment+=V(.62f,.096f,.009f)*(border*(.51f+.13f*small))*(1-.7f*crimson);
        float height=.27f-.137f*border+.114f*lip+.065f*small+.05f*skin;
        V membrane=V(1.072f,.583f,.195f)*(1+.823f*skin+.54f*small);
        float split=1-smooth(.08f,1.42f,edge/line);
        float margin=1-smooth(.003f,.042f,edge);
        pigment=mix(pigment,membrane,.11f*margin+.76f*split);
        height-=.17f*margin;
        float outer=.9f+.047f*warp+.012f*sin(a*5)+.016f*skin-.025f*margin;
        float white=max(1-smooth(star-.023f,star+.025f,r),smooth(outer-.015f,outer+.008f,r));
        pigment=mix(pigment,membrane,white);
        height+=white*(.21f*skin+.08f*small);
        float rind=smooth(.957f,.982f,r+.013f*skin);
        pigment=mix(pigment,V(1.15f,.182f,.003f)*(1+.32f*small+.18f*warp),rind);
        float fissure=abs(sin(2.615f*axis+.31f))*r;
        float crack=1-smooth(.003f,.011f,fissure+.015f*skin+.008f*small);
        pigment=mix(pigment,V(.597f,.181f,.028f),crack*white*(1-smooth(.028f,.109f,r)));
        float centre=1-smooth(.003f,.012f,sqrtf(sq(x+.041f)+sq(y-.032f))-canal);
        pigment=mix(pigment,V(.128f,.019f,.003f),centre);
        height-=.2f*centre;
        return {pigment,height};
    }
    Pulp():t(N*N){
        for(int j=0;j<N;j++)for(int i=0;i<N;i++){
            t[j*N+i]=build((i/(N-1.f)-.5f)*2.1f,(j/(N-1.f)-.5f)*2.1f);
        }
    }
    inline V sample(float x,float y,V &slope)const {
        float u=clamp((x/2.1f+.5f)*(N-1),1.f,N-2.001f);
        float v=clamp((y/2.1f+.5f)*(N-1),1.f,N-2.001f);
        int i=int(u),j=int(v);
        u-=i;v-=j;
        const Cell *a=&t[j*N+i];
        float a0=a[0].height,a1=a[1].height,b0=a[N].height,b1=a[N+1].height;
        slope={mix(a1-a0,b1-b0,v),mix(b0-a0,b1-a1,u),0};
        return mix(mix(a[0].pigment,a[1].pigment,u),mix(a[N].pigment,a[N+1].pigment,u),v);
    }
};
struct Take {
    const Pulp& pulp(){ static Pulp texture;return texture; }
    Set s,water;
    V sun;
    static constexpr float cut=.104f;
    float time,part,face,lit,az,roll,bladeY;
    struct Pose {V o;float pitch,yaw,tilt,spin;
        V rotate(V v) const{return rz(ry(rx(rz(v,spin),pitch),yaw),tilt);}
        V point(V v) const{return o+rotate(v);}
    };
    Pose pose[3];
    V fruit(V q)const{
        float n=noise(q*4.35f)-.5f,m=noise(q*15.2f)-.5f;
        float d=.021f*n+.007f*m+.014f*q.y*q.x+.004f*sinf(q.x*17.f+3*q.y);
        V p=q*(1+d);
        p.z*=.971f-.061f*expfast(-sq((abs(q.z)-1.f)*24.f));
        p.y*=.982f;
        return p;
    }
    float passage(int side)const{return bladeY-.379f*side;}
    V spring(V p,int piece)const{
        if(piece==1)return p;
        int side=piece-1;
        float dt=.392f*p.x+.92f*p.y-passage(side);
        float behind=smooth(.0f,.94f,dt);
        float relax=1.f-smooth(.435f,.664f,time);
        p.z+=side*.131f*behind*relax;
        p.y+=.044f*behind*relax;
        return p;
    }
    void shell(int piece){
        const Pose &o=pose[piece];
        float a=asinf(cut);
        float lo=piece==0?-pi*.5f:piece==1?-a:a;
        float hi=piece==0?-a:piece==1?a:pi*.5f;
        s.patch(262,piece==1?20:92,Skin,[&](float i,float j){
            float u=tau*i,v=mix(lo,hi,j);
            V q={cosf(u)*cosf(v),sinf(u)*cosf(v),sinf(v)};
            return Vertex(o.point(spring(fruit(q),piece)),q);
        },true);
        for(int side:{-1,1}){
            if((piece==0&&side==1)||(piece==2&&side==-1))continue;
            float z=side*cut,r=sqrtf(1-z*z);
            s.patch(312,62,Flesh,[&](float i,float j){
                float u=tau*i;
                V q={cosf(u)*r,sinf(u)*r,z};
                V p=mix(V(0,0,z),fruit(q),j);
                V n=o.rotate(V(0,0,1));
                return Vertex(o.point(spring(p,piece)),n,V(q.x*j,q.y*j,float(piece)));
            },true,false,true,false);
        }
    }
    void leaves(){
        const Pose &o=pose[2];
        auto stem=[](float u){return V(.047f*u,.061f*u,.88f+.214f*u);};
        s.patch(19,16,Wood,[&](float i,float j){
            float a=tau*i;
            V p=stem(j)+V(cosf(a),sinf(a),0)*(.041f-.011f*j);
            return Vertex(o.point(spring(p,2)),p);
        },true);
        for(int i=0;i<7;i++){
            float a=tau*i/7.f;
            s.patch(22,26,Bud,[&](float u,float v){
                float width=.055f*powf(max(0.f,sinf(v*pi)),.65f);
                float l=.185f*v;
                V p=rz({l,width*(2*u-1),.945f+.037f*sinf(2.94f*v)-.022f*sq(2*u-1)},a);
                return Vertex(o.point(spring(p,2)),p);
            });
        }
        for(int k=0;k<2;k++){
            V base=stem(.47f+.367f*k);
            s.patch(32,75,Leaf,[&](float i,float j){
                float v=2*i-1;
                float r=(k?.154f:.236f)*powf(max(0.f,sinf(pi*j)),.77f);
                r*=1+.032f*cosf(71*j);
                V axis=k?V(-.235f,-.29f,.988f):V(-.559f,.47f,.87f);
                V broad=k?V(-.72f,.784f,.011f):V(-.45f,-.873f,.31f);
                V p=base+axis*j+broad*(v*r)+V(.096f,.128f,.004f)*sinf(j*pi);
                p.x-=r*(.34f*abs(v)+.22f*sinf(4*j)*sq(v));
                p.z+=.064f*sinf(.34f+4*j)*j-.047f*j;
                return Vertex(o.point(spring(p,2)),{v,j,float(k)});
            });
        }
    }
    void blades(){
        if(time>.653f||time<.003f)return;
        Pose fixed=pose[1];
        fixed.yaw=az;fixed.spin=0;fixed.pitch=.07f;fixed.tilt=roll;
        for(int side:{-1,1}){
            auto blade=[&](float i,float j){
                // The cutting edge is straight through the heel. The belly rises
                // into a long pointed tip and the bevel catches a separate hard card.
                float tip=-1.785f-.893f*smooth(.113f,.426f,time);
                float length=mix(tip,4.747f,i);
                float belly=1-smooth(0.f,1.522f,length-tip);
                float profile=.536f*(belly+j*(1-belly));
                float travel=passage(side)+profile;
                float x=travel*.392f+length*.92f;
                float y=travel*.92f-length*.392f;
                float z=cut*side+.006f+.016f*smooth(0.f,.13f,j);
                return Vertex(fixed.point({x,y,z}),V(length,j,float(side)));
            };
            s.patch(139,17,Knife,blade);
            s.patch(139,4,Edge,[&](float i,float j){
                Vertex v=blade(i,.001f+j*.069f);
                v.p+=fixed.rotate({0,0,.0026f});
                return v;
            });
        }
    }
    void bead(V centre,float radius,V velocity,int nu=9){
        V axis=unit(velocity);
        V a=unit(cross(axis,V(.12f,.17f,1))),b=cross(axis,a);
        float stretch=min(1.71f,.8f+.23f*len(velocity));
        water.patch(nu,nu*2/3,Drop,[&](float i,float j){
            float th=tau*i,phi=j*pi;
            V radial=a*cosf(th)+b*sinf(th);
            V offset=(radial*sinf(phi)+axis*(cosf(phi)*stretch))*radius;
            V n=unit(radial*sinf(phi)+axis*(cosf(phi)/stretch));
            return Vertex(centre+offset,n,V(radius,0,0));
        },true,false,false,false);
    }
    void spray(){
        Dice d(88667);
        // Beads on the peel stay material-locked until their section is released.
        for(int i=0;i<257;i++){
            float a=d(0,tau),b=d(-1.48f,1.48f);
            float r=.003f+.029f*cube(d());
            V q={cosf(a)*cosf(b),sinf(a)*cosf(b),sinf(b)};
            int id=q.z< -cut?0:q.z>cut?2:1;
            V p=pose[id].point(spring(fruit(q)+q*(r*.13f),id));
            bead(p,r,pose[id].rotate(q),r>.02f?14:8);
        }
        for(int i=0;i<782;i++){
            float a=d(0,tau);
            V site={cosf(a),sinf(a),d()<.5f?-cut:cut};
            float birth=.272f-.107f*(.92f*site.y+.392f*site.x+copysignf(.379f,site.z))+d(.0f,.04f);
            float age=time-birth;
            V vel=V(site.x,site.y,.0f)*d(.34f,2.75f)+d.vec()*V(.85f,1.04f,2.41f)+V(.12f,.45f,.11f);
            float r=.0016f+.041f*cube(cube(d()));
            if(age<=0)continue;
            Pose initial=pose[1];
            initial.yaw=az;initial.tilt=roll;initial.pitch=.07f;initial.spin=0;
            initial.o=V(-.04f,.065f,.12f);
            V p=initial.point(site+vel*age)-V(0,2.46f*sq(age),0);
            bead(p,r*smooth(.0f,.023f,age),initial.rotate(vel),r>.019f?13:8);
        }
    }
    void peelSpray(){
        // Short pressurised jets of oil and juice leave the exposed segment walls.
        // The first beads leave faster. Capillary filaments between them thin away.
        Dice d(88353);
        for(int k=0;k<14;k++){
            float a=d(-.86f,.86f)+(k%2?pi:0);
            float start=d(.333f,.537f),age=time-start;
            V dir=unit(V(cosf(a),sinf(a),d(-.67f,.91f)));
            V base=V(.195f,.077f,0)+V(cosf(a)*.558f,sinf(a)*.86f,.279f);
            V lateral=unit(cross(dir,V(.16f,.25f,1)));
            float speed=d(1.28f,3.09f),z=d(-1.24f,1.46f),range=d(.067f,.21f);
            float radius=d(.014f,.049f);
            if(age<=0||age>.632f)continue;
            auto path=[&](float u){
                float dt=max(0.f,age-u*range);
                V p=base+(dir*speed+V(0,.381f,z))*dt;
                p.y-=3.14f*dt*dt;
                p+=lateral*(.19f*sinf(u*4.6f+k)*dt);
                return p;
            };
            float source=min(1.f,age/range);
            float e=smooth(0.f,.023f,age)*(1-smooth(.388f,.613f,age));
            for(int j=0;j<9;j++){
                float u=j==0?0:(j+.61f*(randn(k*67+j)-.5f))/9.f;
                if(u>source)break;
                float rr=radius*(j==0?1.07f:.21f+.415f*randn(j+k*13))*e;
                V nudge=V(randn(119*j+k)-.5f,randn(141*k+j)-.5f,randn(k+j)-.5f)*max(0.f,age-.133f)*.235f;
                bead(path(u)+nudge,rr,dir*2.09f,12);
            }
            if(age>.258f)continue;
            V axis=unit(cross(lateral,dir));
            water.patch(13,32,Drop,[&](float i,float j){
                float u=j*source;
                float r=radius*(.334f+.21f*cosf(u*9*tau))*(1-smooth(.069f,.253f,age))*e;
                V p=path(u)+(lateral*cosf(tau*i)+axis*sinf(tau*i))*r;
                return Vertex(p,{r,0,0});
            },true);
        }
    }
    V backdrop(V ray)const {
        float u=ray.x,v=ray.y+.045f;
        V top(.005f,.156f,.177f),lower(.041f,.635f,.67f);
        V c=mix(lower,top,smooth(-.14f,.16f,v));
        float arc=expfast(-sq((u-.205f)/.19f)-sq((v-.183f)/.23f));
        c+=V(1.25f,.9f,.48f)*arc;
        return c;
    }
    static V reflection(V r){
        float strip=expfast(-sq((r.x+.473f)/.43f)-sq((r.y-.41f)/.168f)-sq((r.z-.706f)/.49f));
        float back=expfast(-sq((r.x-.46f)/.346f)-sq((r.y-.576f)/.307f)-sq((r.z+.63f)/.295f));
        float rim=expfast(-sq((r.x-.78f)/.286f)-sq((r.y+.236f)/.196f)-sq((r.z-.28f)/.43f));
        return V(.98f,.96f,.846f)*strip+V(1.f,.78f,.41f)*back*2.8f+V(.459f,.676f,.699f)*rim;
    }
    V shade(const Hit& hit,V ray){
        if(!hit.m)return backdrop(ray);
        V d=-unit(ray),n=unit(hit.n),q=hit.q;
        if(dot(n,d)<0)n=-n;
        V p=s.camera.origin+ray*hit.z;
        float line=s.lit(p+n*.009f,2.2f,.015f);
        float thickness=abs(dot(n,sun)),light=dot(n,sun);
        float nv=sat(dot(d,n)),fres=sq(sq(1-nv));
        float inc=.22f+.76f*sat(dot(n,V(-.53f,.75f,.38f)))+.89f*sat(light)*line;
        V r=refl(-d,n);
        if(hit.m==Skin){
            V u=q*69.f;
            float a=noise(u),b=noise(q*19.f),c=noise(q*5.f),k=noise(q*139.f);
            float spots=smooth(.641f,.893f,a);
            V bump={a-.5f,k-.5f,noise(u*.815f)-.5f};
            n=unit(n+bump*(.305f+.374f*spots));
            r=refl(-d,n);
            V orange=mix(V(.943f,.133f,.0016f),V(1.15f,.228f,.003f),smooth(.17f,.92f,c+.16f*b-.08f*q.z));
            orange*=.896f+.18f*a+.127f*b-.387f*spots+.107f*k;
            float m=sat(dot(n,V(-.48f,.66f,.31f)));
            return orange*(.58f*inc+.4f*m+.02f)+reflection(r)*(.141f+.29f*fres)+V(1.78f,.705f,.101f)*fres*(.23f+.77f*line);
        }
        if(hit.m==Flesh){
            V slope;
            V fruit=pulp().sample(q.x,q.y,slope);
            int id=clamp(int(q.z+.5f),0,2);
            V rough=unit(n+pose[id].rotate(slope)*1.71f);
            float shine=.149f+.67f*sat(dot(rough,V(-.376f,.72f,.458f)));
            V gloss=reflection(refl(-d,rough));
            float sweep=1.234f-2.595f*smooth(.483f,.924f,time);
            float across=p.x+.34f*p.y-sweep;
            float lightBand=.094f+.923f*smooth(-.23f,.21f,across)+.561f*expfast(-sq((across-.132f)/.187f));
            float transmit=id==1?smooth(.072f,.53f,thickness)*lit*lightBand:0;
            if(control)transmit=0;
            float vein=noise(q.x*93,q.y*102);
            float sparkling=expfast(-sq((rough.x+.2f)/.065f)-sq((rough.y-.236f)/.087f));
            V c=fruit*(shine*.458f+.046f+1.02f*transmit)*(.913f+.158f*vein);
            c+=V(1.18f,.912f,.541f)*(sparkling*.635f);
            c.y*=.78f+.46f*transmit;
            c.x*=.83f+.33f*transmit;
            return c+gloss*(.285f+.126f*fres);
        }
        if(hit.m==Leaf||hit.m==Bud){
            float stem=expfast(-sq(q.x/.022f));
            float twig=q.y*14.f-abs(q.x)*.567f+.096f*sin(q.y*23.f)+.08f*noise(q.x*3.f,q.y*19.f)-.09f*sq(q.x);
            float veins=stem+.39f*expfast(-sq((fract(twig)-.5f)/.036f))+.13f*expfast(-sq((fract(3.11f*twig+abs(q.x)*3.f)-.5f)/.056f));
            float mottling=noise(q.x*36,q.y*149);
            V c=mix(V(.009f,.081f,.014f),V(.052f,.262f,.013f),sat(q.y*1.2f+.27f*mottling));
            c+=V(.171f,.236f,.025f)*veins;
            return c*(.65f*inc+.31f+.59f*abs(light))+reflection(r)*.145f;
        }
        if(hit.m==Wood)return V(.172f,.062f,.009f)*inc;
        float brushed=noise(q.x*3.2f,q.y*617.f)-.5f;
        float u=q.x-.647f*q.y+1.25f*time;
        float flash=smooth(-.061f,.157f,u+.281f)*(1-smooth(.17f,.856f,u));
        float card=.5f+.5f*sinf(q.y*2.19f-.89f);
        // Reflect the adjacent fruit on each blade. The blurred horizon of the
        // peel crosses the grain of the steel as each heel passes the cut.
        V toSkin=pose[q.z>0?2:1].o-p;
        float along=dot(toSkin,r);
        float tangent=len(toSkin-r*max(0.f,along));
        float rough=.084f+.132f*sat(along);
        float footprint=smooth(-.13f,.23f,along)*smooth(1.f+rough,.95f-rough,tangent);
        float rim=expfast(-sq((tangent-.966f)/rough));
        V rind=mix(V(.52f,.072f,.006f),V(1.14f,.278f,.019f),.28f+.72f*rim);
        V steel=mix(V(.073f,.112f,.164f),V(.582f,.706f,.754f),card);
        steel=mix(steel,rind,footprint*(.81f-.25f*card));
        steel+=V(.625f,.695f,.741f)*flash*(1.f-.62f*footprint);
        steel+=V(.93f,.884f,.76f)*smooth(.977f,.994f,q.y);
        if(hit.m==Edge||q.y<.081f)steel=V(.894f,1.087f,1.23f)*(1.5f+.67f*flash);
        if(q.y>.081f&&q.y<.112f)steel*=.48f;
        return steel*(1.f+.161f*brushed)*(.42f+.58f*line);
    }
    V optics(const Hit& h,V ray){
        int index=int(&h-s.g.data());
        const Hit &drop=water.g[index];
        if(drop.z>=h.z)return shade(h,ray);
        V n=unit(drop.n),d=-unit(ray);
        float facing=sat(dot(n,d));
        float magnitude=drop.q.x*s.W/s.camera.span;
        int px=index%s.W,py=index/s.W;
        int x=clamp(int(px-magnitude*1.64f*dot(n,s.camera.right)),0,s.W-1);
        int y=clamp(int(py+magnitude*1.64f*dot(n,s.camera.up)),0,s.H-1);
        V q=s.camera.ray((x+.5f)/s.W-.5f,(.5f*s.H-y-.5f)/s.W);
        V behind=shade(s.g[y*s.W+x],q);
        V r=refl(-d,n);
        float ring=sq(1-facing),hot=expfast(-sq((n.x-.23f)/.23f)-sq((n.y-.686f)/.167f));
        return behind*V(.98f,.858f,.637f)*(.63f+.35f*facing)+reflection(r)*1.81f+V(1,.932f,.639f)*(ring*sat(n.y+.28f)*.82f+hot*1.46f)+V(.037f,.021f,.003f);
    }
    void draw(int w,int h,float t){
        time=t;
        az=-.918f+.03f*smooth(-.01f,.372f,t);
        roll=-.324f+.071f*t;
        part=smooth(.367f,.897f,t);
        face=smooth(.393f,1.099f,t);
        lit=smooth(.362f,.663f,t);
        sun=unit({.45f,.526f,-.77f});
        V centre={-.038f-.154f*(1-smooth(.0f,.265f,t)),.055f-.198f*(1-smooth(.0f,.192f,t)),.087f};
        V normal=rz(ry({0,0,1},az),roll);
        for(int i=0;i<3;i++){
            float sign=float(i-1),dt=max(0.f,t-.32f);
            if(i==1){
                centre.y-=.27f*sq(dt);
                pose[i]={centre+V(.167f*face,.098f*face,1.11f*face),.07f+.37f*face,az+1.173f*face,roll+.135f*face,-1.17f*face};
            }else{
                V offset=normal*(sign*2.12f*part)+V(-.18f*sign*part,-2.46f*dt*dt,.49f*sign*part);
                pose[i]={centre+offset,.07f+.826f*part*sign,az+sign*.72f*part,roll+.25f*sign*part,-.82f*sign*part};
            }
        }
        float gap=.272f-time;
        bladeY=gap*9.48f+copysignf(sq(max(0.f,abs(gap)-.109f))*(gap>0?79.f:127.f),gap);
        s.setup(w*2,h*2,824);water.setup(s.W,s.H,0);
        s.camera.aim({0,.32f,8.46f},{0,.029f,.086f},4.41f-.464f*face,.076f-.149f*smooth(.24f,1.f,t),.028f);
        water.camera=s.camera;
        s.key.aim(sun*9,V(),6.54f,0,0,true);
        for(int i=0;i<3;i++)shell(i);
        leaves();blades();spray();peelSpray();
        Film film(w,h);film.exposure=.898f;film.bloom=.059f;film.vignette=.276f;
        film.limit=.0066f*w;
        if(t<.582f){
            film.shutter={-w*.0015f,w*(.0029f+.0091f*smooth(.096f,.246f,abs(gap))),0};
            film.onlyMotion={Knife,Edge,Knife};
        }
        photograph(s,film,[&](const Hit& h,V ray){return optics(h,ray);},-.708f-.341f*face,&water);
    }
};
}
