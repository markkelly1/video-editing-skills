#pragma once
enum InkID {red=1,weld,thread,eyelet};
constexpr float stringLength=.771f;
struct Skin {
    static constexpr int W=247,H=303;
    static constexpr float pitch=1.f/124,radius=.30f;
    struct Pair {Vertex a,b;float d;};
    vector<Pair> panel;
    bool bowl;
    float air,slack,clock,sway;
    Frame pose;
    V eye;
    static float softMin(float a,float b,float k){
        float h=sat(.5f+.5f*(b-a)/k);
        return b+(a-b)*h-k*h*(1-h);
    }
    float channel(float x,float y)const{
        if(!bowl){
            float dx=fabsf(x)-.595f;
            if(y>=.901f)return sqrtf(dx*dx+sq(max(0.f,y-1.927f)));
            return fabsf(sqrtf(x*x+sq(y-.901f))-.595f);
        }
        float stem=sqrtf(sq(x+.588f)+sq(y-clamp(y,.308f,1.927f)));
        float a=x-.051f,b=y-1.374f;
        float loop=a>=0?fabsf(sqrtf(a*a+b*b)-.553f):
                   sqrtf(sq(min(0.f,x+.588f))+sq(fabsf(b)-.553f));
        return softMin(stem,loop,.127f);
    }
    Pair point(float x,float y)const{
        float r=channel(x,y),border=radius+.022f-r;
        // A narrow welded skirt never inflates. The shorter ripples gather
        // primarily where the perimeter turns back on itself.
        float bend=bowl?1-smooth(x,-.06f,.279f):1-smooth(y,.46f,.91f);
        float edge=expf(-31*max(border,0.f));
        float s=sinf(131*y+7.9f*sinf(13*x))+sinf(163*x+15.1f*sinf(7.73f*y));
        float rib=.0029f*edge*s*(.511f+.879f*bend);
        float gather=slack*(.014f*sinf(26*y+4*sinf(6*x))+.011f*cosf(21*x-12*y+.41f*sway));
        float crease=slack*(.069f*sinf(7.61f*y+2.3f*x+.22f*sway)+.046f*cosf(9.3f*x-5.1f*y));
        float thickness=.0045f+air*sqrtf(max(0.f,radius*radius-r*r))+
              .0046f*expf(-sq((border-.009f)*183));
        float px=x*(1-.048f*slack)+.013f*slack*sinf(19.43f*y+1.712f*x)+.014f*slack*sinf(11.7f*x);
        float py=y*(1-.095f*slack)+.017f*slack*cosf(21.12f*x+6.6f*y);
        float pz=crease+gather+rib;
        V mid=pose({px,py,pz});
        return {{mid+pose.z*thickness,{}},{mid-pose.z*thickness,{}},border};
    }
    Skin(bool p,float t):panel(W*H),bowl(p),clock(t){
        float u=smooth(t,p?-7:3,p?52:69);
        sway=.105f*t+(p?1.611f:0);
        air=.081f+.919f*u+.026f*sinf(t*.387f)*sq(sinf(PI*u));
        slack=1-u;
        float flying=smooth(t,64,113);
        float lean=(p?-.085f:.123f)*flying+(.043f+.022f*flying)*sinf(sway*.811f);
        float twist=(p?-.088f:.126f)+.121f*sinf(sway*.511f);
        V seat={p?1.113f:-1.113f,0,p?.045f:-.049f};
        seat.x+=.092f*sin(.073f*t)*flying;
        pose=roll(seat,lean)*yaw({},twist)*tilt({},-.949f*slack+.037f*sinf(sway*.77f));
        float bottom=10;
        for(int y=0;y<H;y++)for(int x=0;x<W;x++){
            Pair &q=panel[x+y*W];q=point((x-W/2)*pitch,(y-13)*pitch);
            if(q.d>=0)bottom=min(bottom,min(q.a.p.y,q.b.p.y));
        }
        float anchorY=p?.704f:.586f;
        float lo=.674f,hi=.971f;
        for(int i=0;i<16;i++){
            float x=(lo+hi)*.5f;
            if(channel(p?-x:x,anchorY)<radius+.021f)lo=x;else hi=x;
        }
        Pair rim=point(p?-lo:lo,anchorY);
        eye=(rim.a.p+rim.b.p)*.5f+X*(p?-.041f:.041f);
        shift(-bottom+.001f);
    }
    void shift(float y){
        eye.y+=y;
        for(auto &q:panel){q.a.p.y+=y;q.b.p.y+=y;}
    }
    static Pair cut(const Pair &a,const Pair &b){
        float t=a.d/(a.d-b.d);
        auto blend=[&](Vertex i,Vertex j){return Vertex{mix(i.p,j.p,t),unit(mix(i.n,j.n,t))};};
        return {blend(a.a,b.a),blend(a.b,b.b),0};
    }
    static void triangle(Model& m,Pair a,Pair b,Pair c){
        int n=(a.d>=0)+(b.d>=0)+(c.d>=0);
        if(n==0)return;
        if(n==3){
            int mat=(a.d+b.d+c.d)<.0675f?weld:red;
            m.triangles.push_back({a.a,b.a,c.a,mat});
            m.triangles.push_back({c.b,b.b,a.b,mat});return;
        }
        if((a.d>=0)==(b.d>=0)){auto k=a;a=c;c=b;b=k;}
        else if((a.d>=0)==(c.d>=0)){auto k=a;a=b;b=c;c=k;}
        Pair ab=cut(a,b),ac=cut(a,c);
        if(n==1){
            m.triangles.push_back({a.a,ab.a,ac.a,weld});
            m.triangles.push_back({ac.b,ab.b,a.b,weld});
        }else{
            m.quad(ab.a,b.a,c.a,ac.a,weld);
            m.quad(ac.b,c.b,b.b,ab.b,weld);
        }
        V normal=unit(cross(ac.a.p-ab.a.p,ab.b.p-ab.a.p));
        ab.a.n=ab.b.n=ac.a.n=ac.b.n=normal;
        m.quad(ab.a,ac.a,ac.b,ab.b,weld);
    }
    void attach(Model& m){
        for(int y=1;y<H-1;y++)for(int x=1;x<W-1;x++){
            Pair *q=&panel[y*W+x];
            if(q->d<-.017f)continue;
            q->a.n=unit(cross(q[1].a.p-q[-1].a.p,q[W].a.p-q[-W].a.p));
            q->b.n=unit(cross(q[W].b.p-q[-W].b.p,q[1].b.p-q[-1].b.p));
        }
        for(int y=1;y<H-2;y++)for(int x=1;x<W-2;x++){
            Pair *q=&panel[y*W+x];
            triangle(m,q[0],q[1],q[W]);
            triangle(m,q[1],q[W+1],q[W]);
        }
        float s=bowl?-1.f:1.f;
        m.orb(eye-X*(.054f*s),{.123f,.075f,.019f},weld,28);
        m.torus(eye+Z*.017f,Z,.028f,.009f,eyelet,24,8);
    }
};
struct Balloons:Model {
    float gap,altitude;
    Balloons(float t){
        triangles.reserve(382000);
        Skin u(false,t),p(true,t);
        float lift=smooth(t,57,112);
        p.shift(lift*(.979f+.078f*sinf(t*.119f+.42f)));
        V delta=p.eye-u.eye;
        float reach=sqrtf(max(0.f,sq(stringLength)-sq(delta.x)-sq(delta.z)));
        altitude=max(0.f,delta.y-reach);
        u.shift(altitude);
        gap=len(p.eye-u.eye);
        u.attach(*this);p.attach(*this);
        tether(u.eye+Z*.026f,p.eye+Z*.026f);
    }
    void tether(V a,V b){
        // Preserve actual thread length as tension lifts the second bag.
        auto curve=[&](float u,float sag){return mix(a,b,u)-Y*(4*u*(1-u)*sag);};
        float lo=0,hi=.421f;
        for(int i=0;i<16;i++){
            float s=(lo+hi)*.5f,total=0;V last=a;
            for(int j=1;j<=32;j++){
                V q=curve(j/32.f,s);total+=len(q-last);last=q;
            }
            if(total>stringLength)hi=s;else lo=s;
        }
        V last=a;
        for(int i=1;i<=32;i++){
            V q=curve(i/32.f,lo);cyl(last,q,.0104f,thread,12);
            orb(q,{.0104f,.0104f,.0104f},thread,8);last=q;
        }
    }
};
