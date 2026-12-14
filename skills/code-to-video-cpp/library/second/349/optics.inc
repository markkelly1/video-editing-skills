constexpr V palladium(213,218,225), gunmetal(82,84,87), satin(29,28,29), bronze(238,168,84), brass(239,192,125);
constexpr int polygon=9;
constexpr float curvature=3.28f, pivot=1.164f;
inline V polar(float a,float r,float z){return {r*cs(a),r*sn(a),z};}
inline float border(float radius,float x){return radius-curvature+sqrt(sq(curvature)-sq(x));}
struct Iris {
    Stage& s;
    float time,drive,theta,radius;
    Iris(Stage &scene):s(scene),time(s.t){
        // Stop down slowly, load against the detent for six frames, then
        // ride the sprung collar home. Recoil and the leaf angle share one cam.
        float k=pos(time-105.f);
        drive=.819f*S(-4.f,90.f,time)+.181f*S(96.f,105.f,time)+.026f*sn(.48f*k)*expf(-.119f*k);
        theta=-.791f*drive;
        radius=.787f*expf(-1.733f*drive);
    }
    void turn(Material m,V c,std::initializer_list<V> profile,int n=360){
        std::vector<V> arc(profile);
        int seg=int(arc.size())-1;
        s.grid(n,seg,m,[&](float u,float v){
            const V q=arc[int(seg*v+.5f)];
            return Point(polar(tau*u,q.x,q.y),c,u,v);
        },true);
    }
    void rounded(float r,float z,float w,Material m,V c,int seg=12){
        s.grid(480,seg,m,[=](float u,float v){
            return Point(polar(tau*u,r+w*cs(v*tau),z+w*sn(v*tau)),c,u,v);
        },true,true);
    }
    void grip(float r,float za,float zb,int count,float depth,float offset){
        s.grid(count*8,7,STEEL, [&](float u,float v){
            float b=cs(tau*count*u),a=tau*u+offset;
            float taper=S(0,.19f,v)*S(1,.81f,v);
            float rr=r+depth*(taper*.56f*(b+1)-.79f*(1-taper));
            return Point(polar(a,rr,mix(za,zb,v)),gunmetal*.76f,u,v);
        },true);
    }
    // Shallow filled lettering. Its baseline and each numeral sit on the rotating metal.
    void glyph(char ch,V origin,float height){
        // Strokes use a 5 by 9 drafting grid, origin at the bottom centre.
        auto strip=[&](std::initializer_list<V> pts){
            V a;int i=0;
            for(V p:pts){
                V b=origin+(p-X*2)*(height*.125f);
                if(i++)s.stick(a,b,height*.054f,shell,PAPER,6);
                s.egg(b,V(.056f,.056f,.031f)*height,shell,PAPER,6,4);
                a=b;
            }
        };
        switch(ch){
            case '1':strip({{.5f,6.5f},{2.4f,8},{2.4f,0}});break;
            case '2':strip({{0,6.5f},{.4f,7.47f},{1.45f,8},{2.54f,8},{3.59f,7.45f},{4,6.36f},{4,5.28f},{3.51f,4.4f},{0,0},{4.14f,0}});break;
            case '4':strip({{3.06f,0},{3.06f,8},{-.34f,2.53f},{4.37f,2.53f}});break;
            case '5':strip({{3.89f,8},{.36f,8},{0,4.29f},{1.01f,4.97f},{2.74f,4.97f},{3.69f,4.28f},{4,3.26f},{4,1.64f},{3.47f,.6f},{2.61f,0},{1.4f,0},{.36f,.56f},{0,1.62f}});break;
            case '6':strip({{3.94f,6.62f},{3.54f,7.5f},{2.54f,8},{1.43f,8},{.38f,7.35f},{0,5.78f},{0,1.76f},{.54f,.55f},{1.43f,0},{2.68f,0},{3.57f,.55f},{4,1.88f},{4,2.98f},{3.55f,4.16f},{2.56f,4.76f},{1.36f,4.76f},{.34f,4.02f},{0,2.96f}});break;
            case '8':strip({{1.39f,3.94f},{.43f,4.65f},{.08f,5.66f},{.08f,6.49f},{.58f,7.46f},{1.47f,8},{2.53f,8},{3.42f,7.46f},{3.92f,6.49f},{3.92f,5.66f},{3.57f,4.65f},{2.61f,3.94f},{1.39f,3.94f},{.43f,3.24f},{0,2.16f},{0,1.57f},{.47f,.59f},{1.33f,0},{2.67f,0},{3.53f,.59f},{4,1.57f},{4,2.16f},{3.57f,3.24f},{2.61f,3.94f}});break;
            case '.':s.egg(origin+Y*(height*.062f),V(.081f,.081f,.034f)*height,shell,PAPER,10,5);break;
        }
    }
    void numbers(){
        const char* stops[]{"1.4","2","2.8","4","5.6","8","11","16"};
        for(int i=0;i<8;i++){
            float ang=pi+.1582f*i+theta;
            Local ring(s,pose(polar(ang,1.626f,.335f),0,0,ang-pi*.5f));
            float h=.071f;
            const char* str=stops[i];float sz=0;
            auto advance=[](char c){return c=='.'?.319f:.783f;};
            for(auto p=str;*p;p++)sz+=advance(*p);
            float x=-.5f*sz;
            for(auto p=str;*p;p++){
                float w=advance(*p);
                glyph(*p,X*((x+w*.5f)*h),h);x+=w;
            }
            s.stick(Y*.086f,Y*.119f,.0036f,brass,PAPER,7);
        }
        for(int i=0;i<3*7;i++){
            if(i%3==0)continue;
            float a=pi+.1582f*i/3+theta;
            s.stick(polar(a,1.731f,.335f),polar(a,1.746f,.335f),.0023f,palladium,PAPER,6);
        }
    }
    void diaphragm(){
        // Rigid curved blade pivots. The inner boundary is a circular arc of
        // radius B. Its centre lies at (0, r-B). Solve the intersection of
        // that circle with the stationary pin circle to find the leaf angle.
        float py=(2*curvature*radius-sq(radius)-sq(pivot))/(2*(curvature-radius));
        float swing=-asinf(py/pivot);
        for(int i=0;i<polygon;i++){
            float angle=i*tau/polygon+swing+.15f;
            Local leaf(s,pose({},0,0,angle));
            auto surface=[&](float u,float v,float z){
                float x=mix(-1.156f,1.245f,u),y=border(radius,x)+v;
                // The slight rake lets every feather lap on the next in sequence.
                float h=-.034f*x-.008f*y+.005f*sq(v)-.008f*sq(x);
                return Point({x,y,h+z},{x,y,float(i)},u,v);
            };
            s.grid(173,14,RIB,[&](float u,float v){
                // Trim the concealed heel below the barrel. A rectangular
                // plate here would protrude behind the knurl on the wide stop.
                float x=mix(-1.156f,1.245f,u);
                float h=sqrt(sq(1.395f)-sq(x))-border(radius,x);
                return surface(u,mix(.0095f,h,v),0);
            });
            s.grid(173,6,SEAM,[&](float u,float v){
                return surface(u,.0095f*sq(v),-.0045f*sq(1-v));
            });
            s.grid(173,1,SHADE,[&](float u,float v){
                return surface(u,0,-.0045f-.0075f*v);
            });
        }
    }
    void inlay(){
        for(int side=0;side<2;side++){
            float mid=pi*(side+1)+.405f+theta;
            s.grid(564,68,FOLD,[&](float a,float u){
                float v=.5f+(a-.5f)*pi*.94f;
                float phi=mid-(a-.5f)*pi;
                float h=.357f+.024f*(1-sq(2*u-1));
                h+=.0031f*carve(u,v,side).ridge;
                return Point(polar(phi,mix(1.174f,1.569f,u),h),{2.f*side-1.f,0,0},u,v);
            });
        }
    }
    void glass(){
        // A coated convex rear element behind the opening and a clear crown above.
        s.grid(288,44,EYE,[](float u,float v){
            float r=v*1.09f;
            return Point(polar(u*tau,r,-.316f-1.32f+sqrt(sq(1.32f)-r*r)),{},u,v);
        },true);
        s.grid(272,32,GAUZE,[](float u,float v){
            float r=v*1.009f;
            return Point(polar(u*tau,r,.233f-4.23f+sqrt(sq(4.23f)-sq(r))),{},u,v);
        },true);
    }
    void mount(){
        glass();
        diaphragm();
        turn(FACE,satin,{{.956f,-1.1f},{.956f,.098f}});
        turn(STEEL,gunmetal,{{.958f,.076f},{.957f,.109f},{.965f,.121f},{.981f,.122f},{.989f,.138f}});
        rounded(.983f,.128f,.009f,METAL,brass);
        turn(FACE,satin,{{.986f,.102f},{.992f,.139f},{1.099f,.251f}});
        for(int i=0;i<7;i++)
            rounded(.994f+.0156f*i,.146f+.0154f*i,.01115f,STEEL,i==5?gunmetal*.56f:gunmetal*.351f,10);
        turn(STEEL,gunmetal,{{1.093f,.235f},{1.095f,.277f},{1.109f,.283f},{1.128f,.283f}});
        rounded(1.111f,.276f,.012f,METAL,palladium);
        turn(FACE,satin,{{1.119f,.236f},{1.128f,.302f},{1.163f,.34f},{1.17f,.356f}});
        rounded(1.167f,.344f,.017f,METAL,brass);
        inlay();
        turn(STEEL,gunmetal,{{1.55f,.321f},{1.569f,.357f},{1.582f,.351f},{1.591f,.334f},{1.602f,.322f}});
        rounded(1.571f,.348f,.012f,METAL,brass);
        rounded(1.594f,.309f,.008f,STEEL,satin);
        turn(FACE,satin,{{1.592f,.302f},{1.604f,.332f},{1.629f,.334f},{1.74f,.334f},{1.765f,.328f},{1.776f,.315f}});
        numbers();
        rounded(1.774f,.31f,.012f,METAL,palladium);
        turn(FACE,gunmetal,{{1.773f,.29f},{1.797f,.303f},{1.823f,.302f},{1.837f,.295f},{1.839f,.233f}});
        s.egg({-1.809f,0,.302f},{.019f,.019f,.009f},cinnabar,PAPER,20,10);
        grip(1.834f,.263f,-.092f,152,.021f,theta);
        turn(FACE,satin,{{1.835f,.275f},{1.835f,-.097f},{1.795f,-.143f}});
        turn(METAL,palladium,{{1.815f,-.097f},{1.838f,-.111f},{1.838f,-.167f},{1.819f,-.179f},{1.766f,-.182f}});
        turn(FACE,satin,{{1.793f,-.147f},{1.764f,-.223f},{1.763f,-.927f}});
        for(int i=0;i<6;i++)rounded(1.765f,-.223f-.034f*i,.011f,STEEL,gunmetal*.78f,7);
        grip(1.794f,-.452f,-.938f,105,.029f,0);
        turn(STEEL,satin,{{1.761f,-.432f},{1.795f,-.446f},{1.795f,-.936f},{1.758f,-.96f}});
        rounded(1.764f,-.956f,.013f,METAL,brass);
        turn(STEEL,satin,{{1.751f,-.925f},{1.727f,-1.001f},{1.681f,-1.083f},{1.623f,-1.331f},{1.613f,-1.661f}});
        turn(METAL,palladium,{{1.622f,-1.319f},{1.696f,-1.335f},{1.703f,-1.361f},{1.703f,-1.468f},{1.668f,-1.491f}});
        turn(FACE,satin,{{1.61f,-1.47f},{1.764f,-1.493f},{1.796f,-1.56f},{1.8f,-1.71f}});
    }
    void camera(){
        // The pebbled camera shoulder and shutter plunger appear only in the rake.
        s.box({-.41f,.0f,-2.318f},{3.067f,1.805f,.667f},satin,CLOTH);
        for(int side:{-1,1}){
            float x=side*2.354f;
            s.egg({x,.686f,-1.64f},{.088f,.088f,.025f},gunmetal,STEEL);
            s.beam({x-.061f,.674f,-1.615f},{x+.061f,.699f,-1.615f},.009f,.003f,satin,MATTE);
        }
        Local release(s,pose({-2.324f,-.23f,-1.653f}));
        turn(STEEL,gunmetal,{{.21f,0},{.224f,.156f},{.173f,.197f},{.14f,.211f},{0,.211f}},64);
        rounded(.193f,.18f,.011f,METAL,palladium);
        s.egg({0,0,.21f},{.142f,.142f,.059f},satin,STEEL,36,15);
    }
};
