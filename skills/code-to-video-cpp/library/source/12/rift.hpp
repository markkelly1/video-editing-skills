// The detector sees a scalar thermal signal, with coal-black crust insulating
// the hotter material under every lifted plate. Distances and gravity use SI.
struct Rift final : Study {
    static constexpr int nx=884,ns=174;
    struct Crust {V p;float basal,edge,warmth,vein;};
    struct Jet {V p,v; float t,r,heat,impact;};
    struct Plate {V center;float size,q,theta,skew,kind;int n;};
    struct Shore {float x,y,z,age,open,rise,width,spray;};
    vector<Crust> field;
    vector<Jet> jets;
    vector<Plate> plates;
    Shore shore[nx];
    float clock=0;
    static float fissure(float x){
        return 2.31f*fbm(x*.109f,27.14f,6,.56f)+.38f*noise(x*2.37f,8.55f)+.15f*x;
    }
    static float front(float x){
        return (x+35.7f)/15.71f+.082f*fbm(x*.223f,63,3)-.32f*ss(-18,-35,x);
    }
    static float force(float x){
        return .34f+.52f*gauss((x+26)/3)+.72f*gauss((x+6)/5.8f)
                +1.32f*gauss((x-13.8f)/3.35f)+.21f*gauss((x-27)/6);
    }
    static float floor(float x,float z){
        float h=fbm(.071f*x,.073f*z,6,.568f);
        float d=fbm(.18f*x-.16f*z,.12f*z,6,.516f);
        float slag=fbm(.91f*x,.71f*z,4,.495f);
        float scarp=.9f*abs(h)+.69f*d+.24f*slag;
        scarp+=.96f*fbm(.041f*x,.032f*z,5)+.15f*sin(.37f*z+.11f*x);
        scarp+=ss(13,53,z)*(4.3f+4.7f*fbm(x*.031f,z*.033f,6,.59f));
        scarp+=ss(44,105,z)*(2.9f+7.1f*fbm(x*.029f,z*.018f,6));
        return scarp;
    }
    static float cracks(float x,float z){
        float q=.3f*fbm(x*.61f,z*.5f,3);
        float u=x*.68f+q,v=.68f*z-q*.57f;
        int i=floorf(u),j=floorf(v);
        float a=100,b=100;
        for(int r=j-1;r<=j+1;r++)for(int c=i-1;c<=i+1;c++){
            float d=sq(c+.5f+ni(c,r)*.43f-u)+sq(r+.5f+ni(r+13,c)*.43f-v);
            if(d<a){b=a;a=d;}else b=min(b,d);
        }
        return sqrt(b)-sqrt(a);
    }
    Rift(int w,int h):Study(w,h),field(nx*ns*2){
        for(int i=0;i<nx;++i){
            float u=(i-nx/2.f)*.157f;
            float x=u+std::copysign(.173f*sq(max(0.f,abs(u)-49.f)),u);
            float z0=fissure(x);
            shore[i]={x,floor(x,z0),z0,0,0,0,0,0};
            for(int k=0;k<2;++k)for(int j=0;j<ns;++j){
                float d=(j*.087f+.0000169f*j*j*j);
                float z=.15f*x+(z0-.15f*x)*expf(-.192f*d)+(k?-1:1)*d;
                float c=cracks(x,z);
                float block=noise(x*.84f,z*.76f);
                float b=ss(.135f,.018f,c);
                float ht=floor(x,z)+.21f*(block-b)*ss(.01f,1.42f,d);
                float w=fbm(x*.127f,z*.147f,4);
                float axis=x+.34f*z+.86f*fbm(x*.33f,z*.34f,5);
                float vein=ss(.19f,.011f,abs(fbm(axis*.197f,z*.053f,4)))*ss(15,3,d);
                vein*=ss(-.35f,.88f,noise(x*.087f,z*.11f)+.34f);
                field[i+nx*(j+k*ns)]={V(x,ht,z),.128f+.057f*w+.027f*block,.7f*b+.3f*block,.28f+.41f*w,vein};
            }
        }
        RNG g{1844};
        for(int i=0;i<2900;++i){
            float x=g.span(-62,49),side=g.r()<.5f?-1:1;
            float drift=sq(g.r())*11.4f;
            float offset=(.29f+drift)*side;
            float z=fissure(x)+offset;
            float size=.117f+.82f*sq(g.r());
            plates.push_back({V(x,floor(x,z)-.04f,z),size,offset,g.r()*TAU,g.s(),g.r(),4+int(g.r()*4)});
        }
        // Long chilled rafts along the first bank stay grounded as
        // the smaller shards buckle and go airborne around them.
        auto slab=[&](float x,float offset,float size,float pitch,float turn,int sides){
            float z=fissure(x)+offset;
            plates.push_back({V(x,floor(x,z)-.19f,z),size,offset,turn,pitch,.4f,sides});
        };
        slab(-31.4f,4.58f,3.23f,-.78f,1.63f,7);
        slab(-28.2f,4.57f,1.72f,-.35f,2.4f,6);
        slab(-27.3f,-3.68f,2.31f,.68f,.41f,6);
        slab(-24.5f,-3.92f,1.57f,.23f,1.1f,5);
        slab(-18.3f,2.14f,1.93f,-.52f,2.24f,5);
        slab(-13.7f,-4.21f,1.74f,.76f,.8f,6);
        for(int i=0;i<30900;++i){
            float x=g.span(-47,36);
            if(i>23200)x=g.span(9.6f,18.1f);
            float a=front(x);
            float dt=g.r();
            float born=a+.055f+3.71f*dt*dt;
            float heavy=force(x);
            if(i>23200)born=3.51f+g.span(-.17f,.92f);
            float burst=gauss((born-a-.38f)*1.61f)+1.19f*gauss((born-4.03f)*3.1f)*gauss((x-13.5f)/3);
            float radius=genSize(g);
            float e=clip((.28f+.61f*burst)*heavy,.14f,1.72f);
            float speed=g.span(1.2f,6.7f)+7.68f*e;
            float vz=g.s()*(1.53f+g.r()*4.5f);
            float z=fissure(x)+g.s()*.24f;
            V origin=V(x,floor(x,z)-.46f,z);
            V velocity=V(g.s()*4.12f+1.2f,speed,vz);
            float lo=.35f*speed/9.81f,hi=2.6f*speed/9.81f+1;
            for(int k=0;k<10;k++){
                float tm=(lo+hi)*.5f;
                V p=origin+velocity*tm;
                if(p.y-4.905f*tm*tm<floor(p.x,p.z))hi=tm;else lo=tm;
            }
            jets.push_back({origin,velocity,born,radius,g.span(.74f,1.24f),hi});
        }
    }
    static float genSize(RNG& g){return .011f+.081f*cube(g.r());}
    void update(){
        for(auto& s:shore){
            float x=s.x,age=clock-front(x),force0=force(x);
            float wake=ss(-.092f,.42f,age);
            s.age=age;
            s.open=wake;
            s.rise=gauss((age-.24f)*3.6f);
            s.width=wake*clip(.89f+.84f*force0+.61f*fbm(x*.36f,41,4)+.25f*ss(0,1.9f,age),.46f,3.17f);
            s.spray=ss(.021f,.43f,age)*(.76f+.64f*force0)*(.62f+.48f*gauss((age-.69f)*1.6f));
        }
    }
    void terrain(Solid& set){
        vector<Vertex> prev(nx),cur(nx),other(nx);
        for(int k=0;k<2;++k){
            float side=k?-1:1;
            for(int j=ns-1;j>=0;--j){
                for(int i=0;i<nx;++i){
                    const auto& s=shore[i];const auto& a=field[(k*ns+j)*nx+i];
                    float d=abs(a.p.z-s.z);
                    float ripple=ss(11,-.4f,d),lip=ss(3.75f,-.5f,d);
                    float push=s.width*ripple;
                    V p=a.p;
                    p.z+=push*side;
                    p.y+=lip*(s.rise*1.17f+s.open*(.26f+.51f*a.edge))+.17f*ripple*s.rise;
                    float tone=a.basal+lip*s.open*.295f*(.7f+.42f*a.edge)+.092f*a.edge*(.19f+lip*s.rise);
                    if(!control){
                        tone+=s.open*ss(12.1f,.08f,d)*(.25f*max(a.warmth,0.f)+.49f*ss(.35f,.79f,a.edge));
                        tone+=.21f*ss(.73f,0,d)*s.open+.11f*ripple*s.rise;
                        float veins=ss(-.86f,.13f,s.age-d*.061f)*ss(4.9f,.65f,s.age);
                        tone+=.44f*veins*a.vein;
                    }
                    cur[i]=set.vertex(p,tone);
                    if(i>0&&j+1<ns)set.quad(prev[i-1],prev[i],cur[i],cur[i-1]);
                }
                prev.swap(cur);
            }
            // The torn wall is a separate surface, meeting the hotter free
            // surface at a ragged lip. Plunge it below the lava as it opens.
            for(int level=1;level<=5;level++){
                float q=level*.2f;
                for(int i=0;i<nx;++i){
                    const auto& s=shore[i];
                    V p=V(s.x,s.y-q*1.27f,s.z+side*s.width*(.94f-q*.12f));
                    float tone=control?.25f:s.open*(.58f+.27f*q+.087f*noise(s.x*2.71f,q*7));
                    cur[i]=set.vertex(p,tone);
                    if(i>0)set.quad(prev[i-1],prev[i],cur[i],cur[i-1]);
                }
                prev.swap(cur);
            }
        }
        for(int j=0;j<=25;++j){
            float u=j*.08f-1;
            for(int i=0;i<nx;i++){
                const auto &s=shore[i];float x=s.x;
                float turbulence=fbm(x*1.12f-clock*.79f,u*2.48f+clock*1.9f,4,.58f);
                float rise=ss(.08f,.64f,s.age);
                float peak=gauss((x-13.64f)/1.92f)*gauss((clock-4.18f)/.57f);
                float flare=gauss((x+5.1f)/2.1f)*gauss((clock-2.74f)/.51f);
                float boil=ss(1,.37f,abs(u));
                float y=s.y-.68f+rise*(.45f+boil*(.39f+.83f*peak+.65f*flare)+.41f*turbulence);
                float warmth=ss(.14f,.61f,turbulence+abs(u)*.18f)*ss(.23f,2.9f,s.age);
                float temperature=s.open*(.972f-.47f*warmth-.11f*abs(u)+.05f*turbulence);
                cur[i]=set.vertex(V(x,y,s.z+u*s.width*1.044f),control?.27f:temperature);
                if(i>0&&j>0)set.quad(prev[i-1],prev[i],cur[i],cur[i-1]);
            }
            prev.swap(cur);
        }
    }
    void clinkers(Solid& set){
        for(auto& rock:plates){
            float x=rock.center.x;
            float age=clock-front(x);
            float op=ss(-.056f,.57f,age);
            float d=abs(rock.q),sign=rock.q>0?1:-1;
            float upthrust=ss(4.12f,-.66f,d);
            float burst=gauss((age-.35f)*3.69f)*upthrust;
            V c=rock.center;
            float width=op*clip(.89f+.84f*force(x)+.61f*fbm(x*.36f,41,4)+.25f*ss(0,1.9f,age),.46f,3.17f);
            c.z+=width*ss(11,-.4f,d)*sign;
            c.y+=burst*1.39f+op*.29f*upthrust;
            float flight=age-.11f;
            float sy=rock.size;
            if(upthrust>.61f&&rock.kind>.74f&&flight>0){
                float v=rock.kind*7.89f;
                flight=min(v/4.905f,flight);
                c.y+=max(0.f,flight*(v-4.905f*flight));
                c.x+=rock.skew*flight*1.79f;
                c.z+=sign*flight*3.031f;
                burst+=flight*3.069f;
            }
            float rise=.23f*rock.skew+burst*.96f;
            V u=V(1,0,0),v=V(0,sin(rise),cos(rise)),w=V(0,cos(rise),-sin(rise));
            float hot=upthrust*op;
            if(sy>1.f){
                // Expose the glowing underside at the seam and let
                // the colder plate roll once above the finer debris.
                float hinge=gauss((age-.23f)*3.17f);
                c.y+=.44f+.31f*hinge;
                float tilt=rise+sign*.23f*hinge;
                v=V(0,sin(tilt),cos(tilt)); w=V(0,cos(tilt),-sin(tilt));
                hot=max(hot,ss(6,1,d)*op*.85f);
            }
            Vertex a,b,top=set.vertex(c+w*(sy*.49f),.116f+.086f*hot+.059f*rock.kind);
            for(int i=0;i<=rock.n;i++){
                float angle=TAU*i/rock.n+rock.theta;
                float rad=sy*(.84f+.28f*sin(3*angle));
                V offset=u*(cos(angle)*rad)+v*(sin(angle)*rad*.79f);
                Vertex m=set.vertex(c+offset+w*(rad*.27f),.13f+.16f*hot+.032f*sin(angle));
                Vertex n=set.vertex(c+offset*.77f-w*(sy*.66f),control?.105f:.069f+hot*(.43f+.23f*cos(angle)));
                if(sy>1.f&&!control)n.c+=V(.46f*hot*ss(-.18f,-.81f,sign*sin(angle)));
                if(i){set.triangle(top,m,a);set.quad(a,m,n,b);}
                a=m;b=n;
            }
        }
    }
    void spatters(Solid& set){
        for(const auto& jet:jets){
            float sec=clock-jet.t;if(sec<0||sec>jet.impact+1.11f)continue;
            float rest=max(0.f,sec-jet.impact);
            sec=min(sec,jet.impact);
            V p=jet.p+jet.v*sec-V(0,4.905f*sec*sec,0);
            float cooling=sec*(.088f+.085f/(.26f+jet.r*13));
            if(rest>0){p.y+=.04f;cooling+=.35f*rest;}
            V a=set.cam.project(p);
            if(a.z<.53f||a.x<0||a.y<0||a.x>=W||a.y>=H)continue;
            V velocity=jet.v-V(0,9.81f*sec,0);
            V b=rest>0?a:set.cam.project(p-velocity*.0221f);
            float r=clip(jet.r*set.cam.f/a.z*(rest>0?1.53f:1.f),.44f,15.f);
            float dx=b.x-a.x,dy=b.y-a.y,inv=1/(dx*dx+dy*dy+1e-5f);
            float temp=max(.195f,jet.heat-cooling);
            float norm=1/max(.31f,r*r);
            int l=max(0,int(min(a.x,b.x)-r-1)),h=min(W-1,int(max(a.x,b.x)+r+1));
            int j=max(0,int(min(a.y,b.y)-r-1)),k=min(H-1,int(max(a.y,b.y)+r+1));
            for(int y=j;y<=k;y++)for(int x=l;x<=h;x++){
                float q=sat(((x-a.x)*dx+(y-a.y)*dy)*inv);
                float d2=(sq(x-a.x-dx*q)+sq(y-a.y-dy*q))*norm;
                if(d2>1.2f)continue;
                int i=x+W*y;
                float z=mix(a.z,b.z,q)-jet.r*sqrt(max(0.f,1-d2));
                if(z>set.z[i])continue;
                float m=ss(1.2f,.46f,d2);
                if(m>.64f)set.z[i]=z;
                set.px[i]=mix(set.px[i],V(control?.21f:temp-.143f*d2-.076f*q),m);
            }
        }
    }
    V spectrum(float t)const{
        static const V stops[]={rgb(0x02050c),rgb(0x0c1b27),rgb(0x2a2a4b),rgb(0x621e66),rgb(0x992256),rgb(0xd52a3f),rgb(0xff5a22),rgb(0xff9722),rgb(0xffd34a),rgb(0xfff398),rgb(0xfffef0)};
        float u=clip((t-.021f*(1-ss(.18f,.68f,t)))*10,0,9.999f);
        int j=u;
        return mix(stops[j],stops[j+1],u-j);
    }
    V plume(V eye,V ray,float dist){
        if(control)return V(0,1,0);
        float loss=1,shine=0,curl=0;
        for(int i=0;i<36;++i){
            float a=.16f+i*1.24f;
            if(a>=dist)break;
            V p=eye+ray*(a+.61f);
            if(p.y<.1f||p.y>28||abs(p.z-.15f*p.x)>16)continue;
            float age=clock-front(p.x);
            if(age<.1f||p.y>age*14.1f)continue;
            float x=p.x-.18f*p.y;
            float z0=fissure(x)+.21f*p.y;
            float radius=2.4f+p.y*.411f;
            if(abs(p.z-z0)>radius*1.5f)continue;
            V q=V(.238f*x,.285f*(p.y-9.21f*clock),.237f*(p.z-1.62f*clock));
            float mass=fbm3(q,5,.565f);
            float torn=fbm3(q*.58f+V(1.32f,2.1f,17),3);
            float dz=abs(p.z-z0+mass*2.34f);
            float column=ss(1.13f*radius,.11f,dz)*ss(age*10.86f+3,age*8.7f,p.y);
            float updraft=ss(.018f,.83f,age)*ss(25,6,p.y);
            float gas=.419f*ss(-.43f,.69f,mass+.211f*torn)*updraft*column;
            float heat=.249f+.56f*ss(14,0,p.y)*ss(4,0,dz)+.082f*mass;
            float hit=gas*clip(dist-a);
            shine+=loss*heat*hit;
            curl+=loss*hit*torn;
            loss*=1-hit;
        }
        return {shine,loss,curl};
    }
    void draw(int frame)override{
        float t=frame/143.f;
        clock=6*t;
        float lift=ss(.02f,1,t);
        V eye(-38+47*t,36-25.7f*ss(.01f,.82f,t)+7*ss(.75f,1.05f,t),-19-4*sin(PI*t)-7*ss(.72f,1.06f,t));
        V aim(-29+46*t-6*ss(.75f,1,t),1+4*lift,0);
        Camera lens(eye,aim,W,H,.689f,-.117f+.19f*lift);
        Solid set(W,H,lens);update();terrain(set);clinkers(set);spatters(set);
        Frame vapor(W/3+1,H/3+1),signal(W,H);
        for(int y=0;y<vapor.h;++y)for(int x=0;x<vapor.w;++x){
            int i=min(H-1,y*3)*W+min(W-1,x*3);
            vapor(x,y)=plume(eye,lens.ray(x*3,y*3),min(65.f,set.z[i]));
        }
        V sun=unit(V(-.32f,.46f,.81f));
        for(int y=0;y<H;++y)for(int x=0;x<W;++x){
            int i=y*W+x;V d=lens.ray(x,y);float z=set.z[i];
            V gas=vapor.sample(x/3.f,y/3.f);
            float u=0;
            if(z<290){
                V p=eye+d*z;
                float a=set.z[min(i+1,W*H-1)]-z,b=set.z[min(i+W,W*H-1)]-z;
                float dx=z/lens.f;
                V normal=unit(cross(lens.right*dx+d*a,d*b-lens.up*dx));
                float lighting=dot(sun,normal);
                float geo=set.px[i].x;
                float escarp=fbm((p.x+p.y*.33f)*3.56f,(p.z-p.x*.36f)*3.95f,4,.63f);
                float hot=ss(.27f,.88f,geo);
                u=geo+.082f*lighting*(1-hot)+.039f*escarp;
                u+=.036f*ss(0,.57f,normal.y);
                u=mix(u,.193f,ss(36,139,z)*.64f);
            } else {
                u=.112f-.194f*d.y+.025f*fbm(d.x*8.6f-t*.47f,d.y*12,4);
            }
            signal(x,y)=V(gas.x+gas.y*u,gas.z,0);
        }
        Frame halo=signal.half();
        for(auto& p:halo.px)p=V(max(0.f,p.x-.67f));
        halo.blur(max(1,W/370),2);
        Frame wide=halo.half();
        wide.blur(max(2,W/142),3);
        Frame print(W,H);
        for(int y=0;y<H;++y)for(int x=0;x<W;++x){
            V s=signal(x,y);
            float bend=s.y*.007f*W;
            float u=x+bend,v=y+bend*.53f;
            float h=signal.sample(u,v).x*.49f;
            float spread0=.69f;
            h+=.1275f*(signal.sample(u-spread0,v-spread0).x+signal.sample(u+spread0,v-spread0).x
                      +signal.sample(u-spread0,v+spread0).x+signal.sample(u+spread0,v+spread0).x);
            float spread=.31f*halo.sample(x*.5f,y*.5f).x+.5f*wide.sample(x*.25f,y*.25f).x;
            // Roll the detector response off before the white stop.
            // Fresh clasts can still outshine the pool below the jet.
            float heat=h+.49f*spread;
            float toe=max(0.f,heat-.775f);
            heat=heat-toe+.262f*(1-expf(-toe/.262f));
            V c=control?V(h*2):spectrum(heat);
            if(!control)c+=V(1,.24f,.048f)*(spread*(1-.64f*ss(.48f,.93f,h)));
            print(x,y)=c;
        }
        print.write(.021f,frame);
    }
};
