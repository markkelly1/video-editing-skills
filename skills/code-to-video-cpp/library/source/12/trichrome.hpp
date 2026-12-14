// Three successive colour records. The optical centre is registered, but
// the field, rotor, water and cloud evolve independently between exposures.
struct Trichrome final : Study {
    static constexpr V hub=V(4.1f,12.1f,28);
    V axis,side,up=V(0,1,0);
    float t,flash,leader,arc,rotation;
    Trichrome(int w,int h):Study(w,h){}
    float spin(float t)const{return TAU*(1.11f*t+1.08f*t*t-.58f*sq(max(t-.574f,0.f)))+.45f;}
    V rotorAxis(float time) const{
        float gust=ss(.29f,.62f,time)-.61f*ss(.65f,.94f,time);
        float yaw=.395f+.251f*gust+.086f*sin(16.5f*time);
        return V(sin(yaw),0,-cos(yaw));
    }
    void vane(Solid& r,int i){
        float breakTime=.583f;
        bool split=i==6&&t>breakTime;
        float phase=spin(split?breakTime:t)+i*TAU/18;
        V axis=rotorAxis(split?breakTime:t), side=cross(axis,up);
        float flight=split?(t-breakTime)*6:0;
        V radial=side*cos(phase)+up*sin(phase),tan=up*cos(phase)-side*sin(phase);
        V center=hub+radial*2.84f;
        V bladeZ=axis;
        if(split){
            float tilt=flight*7.19f;
            float move=min(1.56f,flight);
            // Once torn loose the thin steel sheds speed in the air.
            // Integrate linear drag and gravity, keeping the exit point
            // fixed while the broad side advances against the dark sky.
            constexpr float drag=.91f, passage=1.48f, terminal=9.81f/drag;
            float travel=passage*(-expm1f(-drag*move))/(-expm1f(-drag*passage));
            center+=V(-1.76f*travel,(terminal-.92f-4.905f*passage)*travel-terminal*move,-11.9f*travel);
            center.y=max(center.y,.44f);
            tilt=7.19f*move;
            if(flight>move){
                float after=flight-move;
                center+=V(-1.21f*after,max(0.f,2.72f*after-4.905f*after*after),-1.67f*after);
                tilt+=2.8f*after;
            }
            V radial0=radial;
            radial=radial*cos(tilt)+axis*sin(tilt);
            V about=axis*cos(tilt)-radial0*sin(tilt);
            bladeZ=about*cos(tilt*1.42f)-tan*sin(tilt*1.42f);
            tan=cross(radial,bladeZ);
        }
        auto v=[&](float q,float k){
            float a=q*1.74f-.87f;
            float g=.485f-q*.27f;
            float w=(.28f+q*.279f)*k;
            return center+radial*a+tan*(w*cos(g))+bladeZ*(w*sin(g)-.068f*k*k+.03f*q);
        };
        for(int a=0;a<5;a++)for(int b=0;b<4;b++){
            float q=a*.2f,k=b*.5f-1;
            float patina=(split?.95f:.69f)+.37f*noise(i*17+a*.46f,b*.33f);
            V enamel=a==4?V(1.99f,.124f,.012f):V(1.62f,1.83f,1.78f);
            if(split)enamel*=1.92f;
            r.face(v(q,k),v(q+.2f,k),v(q+.2f,k+.5f),v(q,k+.5f),enamel*patina);
        }
        for(float q:{.07f,.88f})r.stick(v(q,-1),v(q,1),.034,.034,split?2.06f:.132f);
        for(float k:{-1.f,1.f})r.stick(v(0,k),v(1,k),.021,.021,split?2.42f:.162f);
        if(split){
            for(float k:{-.46f,.55f}){
                r.stick(v(0,k),v(1,k),.016,.012,1.9f);
                for(float q:{.07f,.88f}){
                    r.stick(v(q,k)-bladeZ*.046f,v(q,k)+bladeZ*.046f,.046f,.036f,2.96f,9);
                }
            }
        }
        if(!split){
            r.stick(hub+axis*.075f,v(.1f,-.8f),.046,.03,.216f);
            r.stick(hub+axis*.18f,v(.86f,-.93f),.03,.02,.154f);
        }
    }
    void windmill(Solid& r){
        V top=hub-axis*.84f;
        auto corner=[&](int i,float h){
            float width=1.585f-.102f*h;int k=i&3;
            return V(hub.x+(k==0||k==3?-width:width),h,hub.z+1+(k<2?-width:width));
        };
        for(int i=0;i<4;++i){
            r.stick(corner(i,-.13f),corner(i,11.83f),.105,.064,.43f,4);
            for(int j=0;j<6;j++){
                float h=.15f+j*1.94f;
                V a=corner(i,h),b=corner(i+1,h),c=corner(i+1,h+1.94f),d=corner(i,h+1.94f);
                r.stick(a,c,.036,.036,.46f,4);
                r.stick(b,d,.036,.036,.46f,4);
                r.stick(a,b,.055,.055,.39f,4);
            }
        }
        V rod0=hub+V(.14f,.185f,1);
        r.stick(rod0,rod0-up*12,.086,.086,.44f);
        r.stick(rod0-up*7,rod0+V(.13f,.34f*sin(rotation),-.52f),.045,.071,.74f);
        r.block(hub+V(0,-.37f,1),V(.86f,0,0),V(0,.084f,0),V(0,0,.86f),.36f);
        for(int j=0;j<34;j++){
            V a=corner(0,.28f+j*.338f);
            r.stick(a,a+V(.42f,0,0),.025,.025,.29f);
        }
        r.stick(corner(0,.28f)+V(.42f,0,0),corner(0,11.57f)+V(.42f,0,0),.036,.036,.32f);
        r.stick(top-up*1.3f,top+up*.34f,.291,.253,.55f,12);
        r.stick(top-axis*.57f,hub+axis*.41f,.28,.18,.48f,12);
        r.stick(hub-axis*.1f,hub+axis*.24f,.42,.33,.63f,16);
        r.stick(hub+axis*.24f,hub+axis*.32f,.32,.24,.27f,14);
        V tail=top-axis*5.53f+up*.13f;
        for(int i:{-1,1})r.stick(top+up*(.25f*i),tail+up*(.73f*i),.062,.046,.44f);
        for(int i=0;i<9;i++){
            V a=tail+axis*(.253f*i);
            float h=1.14f-.059f*i;
            r.face(a+up*h,a-up*h,a+axis*.253f-up*(h-.059f),a+axis*.253f+up*(h-.059f),V(1.52f,.21f,.06f)*(.84f+.08f*(i%2)));
        }
        for(float rad:{1.84f,3.37f})for(int i=0;i<72;++i){
            auto circ=[&](float a){return hub+(side*cos(a)+up*sin(a))*rad-axis*.143f;};
            r.stick(circ(i*TAU/72),circ((i+1)*TAU/72),.038,.038,.34f,5);
        }

    }
    float ground(float x,float z){return .44f*noise(x*.07f,z*.05f)-.058f*noise(x*.21f,z*.2f);}
    void prairie(Solid& r){
        RNG gen{15309};
        for(int j=0;j<24;j++){
            float z=j*2+2;
            for(int i=-20;i<21;++i){
                float x=i*2;
                auto sand=[&](float x,float z){return r.vertex(V(x,ground(x,z),z),V(.063f+.035f*noise(.143f*x,z*.13f)));};
                r.quad(sand(x,z),sand(x+2,z),sand(x+2,z+2),sand(x,z+2));
            }
        }
        for(int i=0;i<24800;++i){
            RNG gen{hash32(unsigned(i)+24516)};
            float z=gen.span(3.4f,49),x=gen.span(-24,22);
            V a(x,ground(x,z)-.06f,z);
            V q=r.cam.project(a);
            if(q.z<.75f||q.x<-120||q.x>r.w+120||q.y>r.h+2*r.cam.f/q.z)continue;
            float height=gen.span(.31f,1.05f)*(.85f+.33f*noise(.62f*x,.46f*z));
            float wave=fbm((x-23*t)*.24f,(z+6*t)*.23f,3);
            float lean=clip(.47f+.41f*wave+ss(.11f,.57f,t)*.28f+gen.s()*.158f,.06f,1.27f);
            V wind(height*lean*.91f,height*(1.08f-.44f*lean),gen.span(-.35f,.19f));
            V b=a+wind*V(.25f,.59f,.35f),c=a+wind;
            V u=V(gen.span(.014f,.048f),0,.008f);
            V albedo=V(1.31f,.71f,.133f)*gen.span(.085f,.61f)*(.91f+.38f*noise(x*.45f,z*.23f));
            r.quad(r.vertex(a-u,.029f),r.vertex(a+u,.037f),r.vertex(b+u*.63f,.7f*albedo),r.vertex(b-u*.63f,.89f*albedo));
            r.triangle(r.vertex(b+u*.66f,.9f*albedo),r.vertex(c,albedo),r.vertex(b-u*.63f,.7f*albedo));
            if((i%5)==1)r.stick(c,c+unit(c-b)*.16f,.026,.013,.53f,4);
        }
        auto post=[&](int i){return V(-6+2.2f*i,.02f,10.35f+2.37f*i);};
        for(int i=0;i<19;++i){
            V p=post(i);
            V offset(gen.s()*.12f,gen.span(1.25f,1.53f),gen.s()*.055f);
            r.stick(p-up*.45f,p+offset,.081,.061,.15f,5);
            r.stick(p+offset,p+offset+V(-.08f,.087f,0),.062,.008,.21f,5);
            for(int k=0;k<3;k++){
                auto pos=[&](float t){return mix(post(i),post(i+1),t)+up*(.58f+.31f*k-.08f*t*(1-t));};
                for(int j=0;j<6;j++){
                    V a=pos(j/6.f),b=pos((j+1)/6.f);
                    r.wire(a,b,.011f,.033f);
                    V h(.014f,.039f,.004f);
                    r.wire((a+b)*.5f-h,(a+b)*.5f+h,.011f,.032f);
                }
            }
        }
        V p(-20,1.97f,68),dx(7,0,0),dy(0,2.62f,0),dz(0,0,4);
        r.block(p,dx,dy,dz,V(1.42f,.122f,.032f));
        for(float dir:{-1.f,1.f}){
            V roof=p+dy,edge=dx*dir;
            r.face(roof+up*2.63f-dz,roof+edge-dz,roof+edge+dz,roof+up*2.63f+dz,V(.63f,.8f,.97f));
            r.face(roof+up*2.63f-dz,roof+edge-dz,roof-dz,roof-dz,V(.74f,.061f,.014f));
        }
        V front=p-dz-V(0,0,.11f);
        r.block(front,V(1.76f,0,0),V(0,2.17f,0),V(0,0,.057f),V(.476f,.048f,.019f));
        for(int k=-15;k<=15;k++){
            V q=front+V(k*.444f,0,.098f);
            if(abs(k)>4)r.stick(q-up*2.4f,q+up*2.55f,.034,.034,V(1.16f,.13f,.032f),4);
        }
        auto batten=[&](V a,V b){r.stick(front+a-V(0,0,.13f),front+b-V(0,0,.13f),.091,.091,.98f,4);};
        batten(V(-7.3f,2.56f,0),V(7.3f,2.56f,0));
        batten(V(-7.3f,2.66f,0),V(0,5.32f,0));
        batten(V(7.3f,2.66f,0),V(0,5.32f,0));
        for(float side:{-1.f,1.f}){
            batten(V(1.8f*side,-2.1f,0),V(1.8f*side,2.18f,0));
            batten(V(1.8f*side,-2.1f,0),V(-1.8f*side,2.18f,0));
            V q=front+V(4.6f*side,.75f,0);
            r.block(q,V(.97f,0,0),V(0,.72f,0),V(0,0,.09f),V(4.21f,1.91f,.265f));
            batten(q-front-up*.75f,q-front+up*.75f);
            batten(q-front-V(.97f,0,0),q-front+V(.97f,0,0));
        }
        r.block(front+up*3.61f,V(.695f,0,0),V(0,.47f,0),V(0,0,.19f),V(4.32f,1.38f,.18f));
        V vent=p+up*5;
        r.block(vent+up*.71f,V(.63f,0,0),V(0,.81f,0),V(0,0,.63f),.31f);
        r.stick(vent+up*1.51f,vent+up*2.16f,1.34f,.16f,.61f,4);
        p+=V(-10,-2,2);
        r.stick(p,p+up*8.13f,2.34,2.34,.44f,16);
        r.stick(p+up*8.13f,p+up*9.9f,2.51f,.24f,.37f,16);
        for(int i=0;i<6;++i)r.stick(p+up*(1.2f*i+.8f),p+up*(1.2f*i+.88f),2.38,2.38,.26f,16);
        for(int tree=0;tree<17;++tree){
            float x=tree<9?-37-tree*2.76f:-12+tree*2.96f;
            V root(x,-.36f,gen.span(60,89));
            float h=gen.span(2.8f,7.3f);
            float sag=.24f+.11f*sin(t*14+tree*2)+.16f*ss(.43f,.69f,t);
            V crown=root+V(sag*h,h,0);
            r.stick(root,crown,.26f,.09f,.22f);
            for(int k=0;k<36;++k){
                V b=crown+gen.v()*V(2.29f,2.28f,1.56f)*gen.span(.47f,1.31f);
                r.stick(mix(root,crown,gen.span(.37f,.83f)),b,.079f,.028f,.25f,4);
                for(int w=0;w<7;w++){
                    V branch=b+gen.v()*V(.46f,.79f,.54f)+V(sag,.36f,0);
                    r.wire(b,branch,.03f,.03f);
                    for(int leaf=0;leaf<4;leaf++){
                        V twig=branch+gen.v()*V(.44f,.46f,.31f);
                        V tip=twig+V(sag*gen.span(.46f,1.88f),gen.span(-.22f,.4f),.12f);
                        V bough=V(.045f,gen.span(.066f,.22f),.022f);
                        V l=V(.53f,.73f,.25f)*gen.span(.032f,.205f);
                        r.triangle(r.vertex(twig-bough,l),r.vertex(twig+bough,l),r.vertex(tip,.69f*l));
                    }
                }
            }
        }
        for(int j=0;j<5;j++){
            float z=72+14*j;int n=120;
            auto ridge=[&](int i){
                float x=i*2.f-124;
                float y=1.5f+j*1.33f+1.47f*fbm(x*.036f,14.3f*j,5);
                return V(x,y,z);
            };
            for(int i=0;i<n;++i){
                V a=ridge(i),b=ridge(i+1);
                V c=V(.66f,.8f,.99f)*(.104f+j*.054f);
                r.quad(r.vertex(a,c),r.vertex(b,c),r.vertex(b-up*22,c),r.vertex(a-up*22,c));
            }
        }
    }
    struct Scar{V a,b;float start,end,diam;};
    vector<Scar> scars;
    void fracture(V a,V b,float from,float until,float power,int splits,int level,RNG& g){
        if(!splits){scars.push_back({a,b,from,until,power});return;}
        float ratio=g.span(.39f,.61f);
        V mid=mix(a,b,ratio)+g.v()*(.213f*length(b-a));
        float time=mix(from,until,ratio);
        fracture(a,mid,from,time,power,splits-1,level,g);
        fracture(mid,b,time,until,power,splits-1,level,g);
        if(level<3&&splits>=3&&g.r()<(level==0?.56f:.32f)){
            float d=g.span(.25f,.77f)*length(b-a);
            V dir=unit(unit(b-a)+g.v()*1.43f);
            if(dir.y>.4f)dir.y*=-.8f;
            fracture(mid,mid+dir*d,time,time+d*.021f,power*.42f,splits-1,level+1,g);
        }
    }
    void charge(Frame& layer,V a,V b,float radius,float power){
        V d=b-a;
        float inv=1/max(.0001f,d.x*d.x+d.y*d.y);
        int x0=max(0,int(floorf(min(a.x,b.x)-radius-1))),x1=min(W-1,int(ceilf(max(a.x,b.x)+radius+1)));
        int y0=max(0,int(floorf(min(a.y,b.y)-radius-1))),y1=min(H-1,int(ceilf(max(a.y,b.y)+radius+1)));
        for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
            float s=sat(((x-a.x)*d.x+(y-a.y)*d.y)*inv);
            float dist=sqrt(sq(x-a.x-d.x*s)+sq(y-a.y-d.y*s));
            float q=sat(radius+.58f-dist);
            if(q>0)layer(x,y).x=max(layer(x,y).x,power*q);
        }
    }
    Frame fork(const Camera& cam){
        Frame streak(W,H);
        if(scars.empty()){
            RNG g{63};
            fracture(V(-51,73,92),V(-13,19,48),0,.53f,.82f,8,0,g);
            fracture(V(-13,19,48),hub,.53f,1,.81f,8,0,g);
        }
        if(leader<=0||arc<.0001f)return streak;
        for(auto& k:scars){
            if(k.start>=leader)continue;
            auto plasma=[&](V p){
                float depth=ss(0,16,length(p-hub));
                float u=31.17f*t;
                return p+V(.94f*noise(.105f*p.x+.097f*p.y,u),.87f*noise(p.z*.128f,u+47.f),.39f*noise(p.x*.21f,u-7))*depth;
            };
            V a=cam.project(plasma(k.a)),b=cam.project(plasma(mix(k.a,k.b,sat((leader-k.start)/(k.end-k.start)))));
            if(min(a.z,b.z)<=0)continue;
            charge(streak,a,b,k.diam*W/730*(.73f+.72f*arc),k.diam*arc*19);
        }
        if(t>.486f&&t<.647f){
            float power=gauss((t-.532f)/.021f)+gauss((t-.594f)/.016f)*.73f;
            V last=hub;
            for(int n=1;n<=68;++n){
                float q=n/68.f;
                V p=V(hub.x-.38f-1.23f*q,hub.y*(1-q),hub.z+.62f-1.27f*q);
                p+=V(noise(n*1.6f,t*74)*.116f,.03f,noise(n,t*51)*.094f);
                charge(streak,cam.project(last),cam.project(p),.61f*W/704.f,power*13);
                last=p;
            }
            RNG g{714};
            for(int n=0;n<29;++n){
                float d=(t-.491f)*6;
                V v=g.v()*V(4,6,5);
                V a=hub+v*d-up*(4.9f*d*d);
                V b=a+(v-up*(9.81f*d))*.031f;
                charge(streak,cam.project(a),cam.project(b),.56f*W/704.f,13.f*ss(.84f,.05f,d));
            }
        }
        return streak;
    }
    V cloud(V d){
        float intensity=.91f;
        float beam=ss(.035f,.33f,d.y);
        V depth=0;
        float trans=1;
        float start=54;
        for(int i=0;i<19;i++){
            float z=start*1.163f,step=z-start;
            V p=d*((z+start)*.5f);
            start=z;
            float u=p.x-176*t;
            float lid=104+.133f*p.x-.11f*p.z+fbm(.011f*u,p.z*.008f,3)*44;
            if(p.y<lid-71)continue;
            float f=fbm3(V(.018f*u,p.y*.027f,p.z*.015f+1.17f*t),5,.546f);
            float density=ss(-.6f,.9f,(p.y-lid)*.017f+f*.77f);
            float loss=1-expf(-density*step*.03f);
            float light=.044f+.28f*ss(.9f,.01f,density)+.091f*ss(0,-1,f);
            float bolt=flash*.63f*gauss((p.x+97)/175)*gauss((p.z-163)/182);
            float drift=ss(.37f,-.06f,d.y)+.33f*f;
            V key=mix(V(.21f,.516f,.947f),V(1.08f,.61f,.24f),sat(drift));
            depth+=trans*loss*(key*light+V(.19f,.35f,.84f)*bolt*1.06f);
            trans*=1-loss;
            if(trans<.012f)break;
        }
        V storm=1.52f*depth+trans*V(1.12f,.63f,.24f)*(1.1f-.155f*beam);
        float rain=fbm(d.x*27.f-d.y*12.f-t*1.67f,8.3f+d.y*1.85f,4);
        storm*=1+.118f*rain;
        float horizon=ss(.176f,.027f,d.y+.025f*rain+.016f*noise(7*d.x,t*4));
        return mix(storm,V(1.8f,.799f,.29f)*(.81f+.19f*rain),horizon);
    }
    Frame expose(float time,float scan,int band) {
        t=time;rotation=spin(t);
        auto bandpass=[&](V c){return band==0?c.x:band==1?c.y:c.z;};
        auto spark=[&](float k,float spread){return gauss((t-k)/spread);};
        leader=1.37f*ss(.319f,.591f,t);
        flash=.37f*spark(.112f,.035f)+.81f*spark(.506f,.041f)+.66f*spark(.59f,.027f)+.24f*spark(.655f,.04f);
        arc=.26f*ss(.31f,.49f,t)*ss(.709f,.592f,t)+.87f*spark(.506f,.034f)+.58f*spark(.59f,.017f);
        axis=rotorAxis(t);side=cross(axis,up);
        float gust=ss(.29f,.62f,scan)-.61f*ss(.65f,.94f,scan);
        V eye(-5+scan*9.1f,1.54f+.17f*scan,6.7f*scan);
        V aim=eye+V(-.116f,.264f+.044f*scan+.017f*gust,1);
        float roll=.023f*sin(4*scan)-.064f*gust;
        Camera cam(eye,aim,W,H,.695f,roll),high(eye,aim,W*2,H*2,.695f,roll);
        Solid plate(W*2,H*2,high);
        plate.sun=unit(V(-.61f,.77f,-.21f));
        plate.fill=V(.146f,.161f,.212f);plate.key=V(.91f,.718f,.33f);
        prairie(plate);
        windmill(plate);
        Frame sky(W/2,H/2),energy=fork(cam),emulsion(W,H);
        for(int y=0;y<sky.h;++y)for(int x=0;x<sky.w;++x)
            sky(x,y)=V(bandpass(cloud(cam.ray(x*2+.5f,y*2+.5f))));
        // Drift is in metres, so the closest rain travels fastest.
        RNG rain{876103};
        for(int i=0;i<2460;++i){
            float speed=rain.span(17,27);
            V drop(-26+frac(rain.r()+speed*t*.153f)*52,
                   -2+frac(rain.r()-speed*t*.236f)*36,eye.z+rain.span(2,38));
            V streak=drop+V(1.12f,-1,.011f)*(speed*.011f);
            V a=cam.project(drop),b=cam.project(streak);
            float width=clip(.72f/a.z,.061f,.51f);
            float density=rain.r();
            if(a.z>2&&b.z>2)
                charge(energy,a,b,width,(.069f+.19f*flash)*(.65f+.56f*density));
        }
        Frame blur=energy.half();blur.blur(max(1,W/550),2);
        Frame wool=blur.half();wool.blur(max(2,W/182),3);
        for(int y=0;y<H;++y)for(int x=0;x<W;++x){
            float distant=sky.sample((x-.5f)*.5f,(y-.5f)*.5f).x;
            float value=0;
            for(int k=0;k<4;++k){
                int index=x*2+(k&1)+plate.w*(2*y+k/2);
                float z=plate.z[index];
                if(z>500){value+=distant;continue;}
                V p=cam.ray(x,y)*z+eye;
                float arcLight=flash*bandpass(V(9.9f,11.8f,17.5f))/(1+.44f*norm2(p-hub));
                float grime=1.f;
                if(z>40&&z<91)grime+=.24f*noise(p.x*8.41f,p.y*1.54f);
                float wet=bandpass(plate.px[index])*grime*(.76f+.74f*flash+arcLight);
                value+=mix(wet,bandpass(V(.45f,.322f,.24f))+.23f*flash,.46f*ss(21,182,z));
            }
            value*=.25f;
            value+=energy(x,y).x*1.19f+bandpass(V(.074f,.256f,.834f))*blur.sample(x*.5f,y*.5f).x
                     +bandpass(V(.11f,.28f,.97f))*wool.sample(x*.25f,y*.25f).x;
            float d2=sq((x-W*.5f)/W)+sq((y-H*.5f)/W);
            emulsion(x,y)=value*(1-.59f*d2);
        }
        // The loose vane can travel a third of the frame in two beats. Resolve
        // its shutter separately so the surrounding sky stays crisp.
        Solid rotor(W*2,H*2,high);
        rotor.fill=plate.fill;rotor.key=plate.key;rotor.sun=plate.sun;
        vector<int> occupied;rotor.touched=&occupied;
        float mid=t;
        bool loose=mid>.651f&&mid<.865f;
        for(int pass=0;pass<=int(loose);++pass){
          float speed=ss(102,116,scan*143);
          int taps=pass?int(20+40*speed):6;
          for(int j=0;j<taps;++j){
            t=mid+((pass?mix(.338f,.231f,speed):.338f)/143.f)*((j+.5f)/taps-.5f);
            for(int i=0;i<18;i++)if(!loose||int(i==6)==pass)vane(rotor,i);
            for(int index:occupied){
                int x=(index%(2*W))/2,y=index/(4*W);
                if(rotor.z[index]<plate.z[index]){
                    auto latent=[&](float z,float albedo){
                        if(z>500)return sky.sample((x-.5f)*.5f,(y-.5f)*.5f).x;
                        V p=cam.ray(x,y)*z+eye;
                        float arcLight=flash*bandpass(V(9.9f,11.8f,17.5f))/(1+.44f*norm2(p-hub));
                        return mix(albedo*(.76f+.74f*flash+arcLight),bandpass(V(.45f,.322f,.24f))+.23f*flash,.46f*ss(21,182,z));
                    };
                    float delta=latent(rotor.z[index],bandpass(rotor.px[index]))-latent(plate.z[index],bandpass(plate.px[index]));
                    float d2=sq((x-W*.5f)/W)+sq((y-H*.5f)/W);
                    emulsion(x,y)+=V(delta*(1-.59f*d2)*.25f/taps);
                }
                rotor.z[index]=1e7f;
            }
            occupied.clear();
          }
        }
        t=mid;
        return emulsion;
    }
    void draw(int frame)override{
        float scan=frame/143.f;
        // Close the interval as the vane approaches the glass. Its outer
        // edge can cover more than a tenth of the image in one frame.
        float approach=ss(94,115,float(frame))*ss(138,120,float(frame));
        // Register all three records across the fracture at 83.37 and
        // through the first tumble. Open them again against clear sky.
        float fracture=ss(78,83,float(frame))*ss(102,93,float(frame));
        float separation=control?0:mix(1.24f,0.f,approach)*(1-fracture)/143;
        Frame ruby=expose(scan-separation,scan,0),green=expose(scan,scan,1),blue=expose(scan+separation,scan,2);
        Frame print(W,H);
        auto response=[](float e){return 1-expf(-2.017f*powf(max(.0001f,e),.943f));};
        for(int y=0;y<H;++y)for(int x=0;x<W;++x){
            float r=response(ruby(x,y).x),g=response(green(x,y).x),b=response(blue(x,y).x);
            V c=V(.021f,.029f,.061f)+V(.943f,.037f,.018f)*r+V(.052f,.869f,.039f)*g+V(.012f,.088f,.856f)*b;
            print(x,y)=c;
        }
        print.write(.029f,frame);
    }
};
