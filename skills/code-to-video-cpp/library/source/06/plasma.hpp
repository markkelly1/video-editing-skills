#pragma once
namespace plasma {
const V core(0,-15,0);
constexpr float R=15;
inline float level(float x,float z){return sqrtf(max(.0f,R*R-x*x-z*z))-R;}
inline float exposure(float t){return bell((t-.546f)/.049f);}
inline V cold(float k){
    float q=log1pf(k*1.2f);
    V ink=mix(V(.003f,.001,.013),V(.142,.009,.175),step(0,.59f,q));
    ink=mix(ink,V(.78,.045,.197),step(.25f,1.27f,q));
    ink=mix(ink,V(1,.28,.12),step(1.05f,1.95f,q));
    ink=mix(ink,V(1,.86,.38),step(1.7f,3.1f,q));
    ink=mix(ink,V(1,.991,.881),step(2.7f,4.1f,q));
    return ink;
}
struct Star {
    int w,h;
    float t;
    Camera cam;
    Image im;
    static float rise(float t){return step(.536f,.754f,t)*step(.99f,.758f,t);}
    Star(int w,int h,float t):w(w),h(h),t(t),cam(w,h,{-1.8f+3.3f*t,1.36f+.37f*t,-6.43f-1.1f*step(.0f,.71f,t)+.78f*step(.67f,1.f,t)},
             {-.26f+.57f*t,.73f+.98f*t+.42f*step(.29f,.66f,t)-1.49f*step(.68f,1.f,t)+.315f*rise(t),0},37.f+1.8f*t+4.15f*rise(t),-.137f+.285f*t),im(w,h){}
    void star(){
        V cd=core-cam.eye;
        float d2=len2(cd);
        for(int y=0;y<h;++y)for(int x=0;x<w;++x){
            V ray=cam.ray(x+.5f,y+.5f);
            float along=dot(ray,cd),det=R*R-d2+sq(along);
            int i=y*w+x;
            float horizon=expf(-fabsf(det)*.29f);
            float temp=.075f+.22f*expf(-.035f*fabsf(det))+.19f*horizon;
            temp*=1.04f+.36f*fBm(ray*10+V(2,5+t*.7f,1),4);
            if(det>0&&along>0){
                float r=along-sqrtf(det);
                V p=cam.eye+ray*r,n=(p-core)/R;
                float slope=-dot(n,ray);
                float X=p.x,Z=p.z;
                float dL=len((p-V(-2.34f,-.18f,.37f))*V(1,0,1));
                float dR=len((p-V(2.34f,-.18f,-.37f))*V(1,0,1));
                float spot=min(dL,dR);
                float warp=fBm(X*1.7f+t,Z*1.58f,3);
                float ang=atan2f((dL<dR?Z-.37f:Z+.37f),(dL<dR?X+2.34f:X-2.34f));
                float strands=fBm(ang*39,spot*5.f+t*1.5f,3);
                float stretch=step(.86f,.34f,spot);
                float sx=X*13+2*warp+t*.51f,sy=Z*13+fBm(Z*2,X*3,3)*.71f;
                float a=10,b=10;
                int j=floorf(sx),k=floorf(sy);
                for(int ix=j-1;ix<=j+1;ix++)for(int iy=k-1;iy<=k+1;iy++){
                    u32 e=(u32(ix)*6917u+u32(iy)*15697u);
                    float fx=ix+.5f+.39f*sinf(6.28f*rand01(e)+t*1.68f);
                    float fy=iy+.5f+.39f*cosf(6.28f*rand01(e+29381u)+t*1.54f);
                    float D=sq(sx-fx)+sq(sy-fy);
                    b=min(max(a,D),b);a=min(a,D);
                }
                float edge=step(.0f,.46f,sqrtf(b)-sqrtf(a));
                float fine=fBm(X*28+t*2,Z*26,3);
                float granules=.12f+.23f*edge+.57f*warp+.99f*fine;
                float network=n2(X*2+.06f*t,Z*2.6f);
                float penumbra=step(.27f,.48f,spot+strands*.23f+fine*.09f);
                float front=sqrtf(sq(X)+sq(Z))+.26f*warp-(t-.64f)*11.f;
                float wave=(bell(front/.29f)+.48f*bell((front+.51f)/.16f))*
                          step(.61f,.69f,t)*step(1.06f,.85f,t);
                float emit=.1f+sat(granules)*(.77f+network*1.86f);
                emit=mix(emit,.64f+strands*1.64f,stretch)*(.15f+.85f*penumbra);
                emit*=1.01f+.36f*slope+7.21f*wave;
                temp+=max(.014f,emit)+.54f*exposure(t)*expf(-.2f*(X*X+Z*Z));
                im.z[i]=r*dot(ray,cam.forward);
            }
            im.c[i]=V(temp,.78f*temp,0);
        }
    }
    // Accumulate emission rather than treating loops as opaque pipes.
    // Red tracks total light. Green and blue retain signed radial motion.
    void thread(V a,V b,float sigma,float flux,float speed){
        if(a.z<=0||b.z<=0||max(a.x,b.x)<-6||min(a.x,b.x)>w+6||max(a.y,b.y)<-6||min(a.y,b.y)>h+6)return;
        float span=sqrtf(sq(a.x-b.x)+sq(a.y-b.y));
        if(span>h*.26f||flux<=0)return;
        float k=max(.69f,sigma);
        int n=max(1,int(ceilf(span/(.93f*k))));
        float amp=(span/n)*flux*sigma/(k*k);
        V spectrum(1,sat(speed),sat(-speed));
        for(int j=0;j<n;j++){
            V p=mix(a,b,(j+.5f)/n);
            im.flare(p,k,spectrum*amp,0,2.1f);
        }
    }
    void brush(){
        Rand rand{296};
        for(int i=0;i<84100;i++){
            float x=rand.range(-7,7),z=rand.range(-6,8);
            float a=rand.f(),b=rand.f(),c=rand.f(),d=rand.f();
            float y=level(x,z);
            V base(x,y,z),normal=unit(base-core);
            float height=(.025f+.18f*sq(a))*(.58f+.42f*sin(t*18+b*2*pi));
            V tip=base+normal*height+V(.061f*(n2(x*2,z*2)-.5f)+.019f*c,height*.03f,.04f*(d-.5f));
            thread(cam.project(base),cam.project(tip),.0059f*cam.focal/len(cam.eye-base),.085f+.65f*c*c,.44f*d);
        }
    }
    void secondary(){
        Rand r{312756};
        for(int i=0;i<500;i++){
            float phase=r.f(),a=r.f(),b=r.f(),d=r.f(),j=r.f(),cohort=i/28;
            float x0=-5.55f+11.f*rand01(cohort+5792),z0=1.4f+2.72f*rand01(cohort+3942);
            float scale=.58f+.67f*rand01(cohort+482);
            if(i<90){x0=i<45?-3.4f:3.55f;z0=.54f;scale=.82f;}
            V prev;
            for(int j1=0;j1<=45;j1++){
                float u=j1/45.f,sn=sinf(pi*u),cs=cosf(pi*u);
                float X=x0+scale*(cs*(.69f+d*.35f)+.09f*a+.08f*sn*cosf(8*u+t*5+j));
                float Z=z0+.34f*cs+.16f*sin(4*u+4*t+phase*2);
                float Y=level(X,Z)+sn*scale*(.52f+.41f*b+.19f*cosf(t*7+cohort))-.02f;
                V cur=cam.project({X,Y,Z});
                float burn=.31f*sq(phase)*(.42f+1.34f*sq(sinf(u*7+phase*5-8*t)));
                if(j1)thread(prev,cur,.005f*cam.focal/cur.z,burn,cs);
                prev=cur;
            }
        }
    }
    // Opposed buried line poles plus a rising current and its opposite
    // image. A level of the flux function changes topology at the saddle.
    // Trace both components, including loops that no longer touch the star.
    void rope(){
        constexpr int NX=223,NY=177,layers=17;
        struct Vertex {V p;float psi,heat,v;};
        constexpr float xmin=-3.76f,dx=7.52f/NX,dy=5.7f/NY;
        for(int layer=0;layer<layers;layer++){
            Rand r{u32(layer)*1171+37};
            float z0=(layer+.5f)*1.13f/layers-.565f;
            const float k=r.f(),p0=tau*r.f();
            float time=t+.044f*z0+.008f*(k-.5f);
            float h=1.02f+3.85f*powf(max(0.f,time),1.45f)+.053f*cosf(z0*12+t*4);
            float a=2.54f+.085f*sinf(z0*5+t*4);
            float d=.82f;
            float current=.274f+.18f*step(-.06f,.37f,time)+.063f*sinf(t*pi)+.022f*(k-.5f);
            struct Level {float q,amp,sig;};
            constexpr int m=37;
            Level levels[m];
            for(int i=0;i<m;i++){
                float u=r.f(),g=r.f(),f=r.f();
                float l=i<8?1.47f+i*.087f+.035f*u:i<34?2.166f+(i-8+u)*.010f:2.47f+.075f*(i-34+u);
                float heat=bell((l-2.305f)*8.4f);
                float amp=(.019f+.19f*heat+.063f*bell((l-1.89f)*15))*(.25f+1.78f*sq(g));
                if(i>=34)amp*=2.5f;
                levels[i]={l,amp,.0028f+.006f*sq(f)};
            }
            auto node=[&](int X,int Y){
                float x=xmin+X*dx,y=Y*dy;
                float fx=x-.047f*z0;
                float val=atan2f(y+d,x-a)-atan2f(y+d,x+a)+current*.5f*
                    logf((sq(fx)+sq(y+h)+.034f)/(sq(fx)+sq(y-h)+.034f));
                float s=step(.0f,.39f,y);
                float b=n2(x*1.78f+t*.94f+z0,y*1.85f-t*2.7f);
                float rough=fBm(x*6+z0*5+t*3,y*6-t*7-z0*3,3);
                float flow=1.7f*x+3*y-5*t;
                float phase=5*z0+flow+1.21f*sinf(x*2.9f+y*2.7f+t*9);
                float px=1.47f*x+s*(.12f*y*sinf(.8f*y-2*t)+.145f*cosf(phase)+.178f*rough+.26f*(b-.5f));
                float pz=z0*(.67f+.44f*s)+s*(.36f*sinf(phase)+.24f*rough+.23f*sinf(x*2+t*3))-.19f*x;
                float py=y+level(px,pz)+s*(.13f*cosf(phase+1.2f)+.23f*rough+.25f*(b-.5f));
                V p=cam.project(V(px,py,pz));
                float speed=cosf(phase)*1.46f+.3f*cosf(x*2+t*3);
                float burst=bell((t-.546f)*13.f);
                float heat=.36f+2.1f*sq(n2(x*4+z0*9+t*3,y*3-t*4+z0))+.76f*sq(sinf(flow*3+p0));
                // As the knot closes, the front few sheets dominate over
                // the ones behind. Preserve a brief peak on those threads.
                float contact=burst*bell(x*2.7f)*bell((y-1.12f)*2.65f);
                heat*=.83f+1.3f*bell(y*4)+contact*(layer<3?15.f:2.3f);
                heat*=1+1.36f*step(.15f,.96f,y);
                heat*=1+1.71f*step(.61f,.78f,t)*step(.91f,.62f,t)*step(1.26f,1.96f,y);
                heat*=1+.35f*cosf(z0*24+1.3f*x+.6f*y-t*4);
                if(control)speed=0;
                return Vertex{p,val,heat,speed};
            };
            // Linear interpolation on the two triangles guarantees shared
            // contour ends even at a cell straddling the separatrix.
            auto triangle=[&](Vertex a,Vertex b,Vertex c){
                if(a.psi>b.psi)swap(a,b);
                if(b.psi>c.psi)swap(b,c);
                if(a.psi>b.psi)swap(a,b);
                if(c.psi<levels[0].q||a.psi>=levels[m-1].q)return;
                int l=0,u=m;
                while(l<u){int mid=(l+u)/2; if(levels[mid].q<=a.psi)l=mid+1;else u=mid;}
                for(int j=l;j<m&&levels[j].q<=c.psi;++j){
                    auto v=levels[j];float f=(v.q-a.psi)/(c.psi-a.psi);
                    V p=mix(a.p,c.p,f),q=v.q<=b.psi?mix(a.p,b.p,(v.q-a.psi)/(b.psi-a.psi)):
                                         mix(b.p,c.p,(v.q-b.psi)/(c.psi-b.psi));
                    float heat=mix(a.heat,c.heat,f);
                    thread(p,q,v.sig*cam.focal/p.z,v.amp*heat,mix(a.v,c.v,f));
                }
            };
            Vertex row[NX+1],next[NX+1];
            for(int x=0;x<=NX;x++)row[x]=node(x,0);
            for(int y=1;y<=NY;++y){
                for(int x=0;x<=NX;x++)next[x]=node(x,y);
                for(int x=0;x<NX;x++){
                    triangle(row[x],next[x],next[x+1]);triangle(row[x],row[x+1],next[x+1]);
                }
                swap(row,next);
            }
        }
    }
    // Two opposed jets spring from the point of contact. The ascending
    // jet is carried out with the loop. The downward one hits the surface
    // just as the expanding disturbance begins to cross the cell pattern.
    void recoil(){
        Rand r{2543};
        for(int i=0;i<3500;i++){
            float a=r.f()*tau,k=r.f(),f=r.f(),b=r.f(),d=r.f(),speed=r.f(),u=r.f();
            float direction=k<.53f?-1.f:1.f;
            float dt=t-(.501f+b*.09f);
            if(dt<0||dt>.37f)continue;
            float v=direction*(2.64f+4.43f*speed);
            float x=.124f*cosf(a),y=1.03f+.18f*f,z=.29f*sinf(a);
            auto fpos=[&](float q){
                V p(x,y+q*v,z);
                p.x+=q*(cosf(a)*(1.51f+4*d)-.48f)+.073f*sinf(q*19+8*f);
                p.y+=q*q*(direction<0?-9.f:1.25f);
                p.z+=q*sinf(a)*3.66f+.082f*sinf(q*11+9*f);
                return p;
            };
            V head=fpos(dt),tail=fpos(max(0.f,dt-(.005f+.027f*u)));
            float envelope=step(0,.033f,dt)*step(.28f,.086f,dt);
            float amp=.83f*(.6f+.7f*k)*envelope*(.18f+2.7f*sq(u));
            thread(cam.project(head),cam.project(tail),(.003f+.007f*d)*cam.focal/8,amp,sinf(a));
        }
        float f=bell((t-.565f)*17.f);
        for(int j=0;j<800;j++){
            V p=r.dir()*V(.43f,.32f,.6f)*r.f()+V(0,1.077f,0);
            float gain=r.f();
            im.flare(cam.project(p),.018f*h,V(1,.71,.13)*(.086f*gain*f));
        }
    }
    void show(int frame){
        star();brush();secondary();rope();recoil();
        im.bloom(.38f,.31f,.009f);
        im.bloom(.55f,.165f,.063f);
        print(im,w,h,[=,this](V p,int x,int y){
            float v=control?0:(p.y-p.z)/max(.03f,p.x);
            float fade=.91f-.34f*(sq((x-w*.5f)/w)+sq((y-h*.5f)/h));
            // The white knot is optically thick. Compress just its hot core
            // before tinting, keeping the signed velocity ratio undisturbed.
            float tail=max(0.f,p.x-7.f);
            float flux=p.x-bell((t-.568f)*13.f)*(tail-16.f*log1pf(tail/16.f));
            V c=cold(max(0.f,flux*fade));
            float chroma=step(.03f,.66f,flux)*step(20.f,1.f,flux);
            c=mix(c,V(c.x*.32f+c.z*.13f,c.y*.83f+c.x*.15f,c.z*1.66f+.33f*c.x),sat(v)*chroma);
            c+=V(.075f,.143f,-.168f)*sat(-v)*chroma;
            float grain=(rand01(frame*108587u+x+y*w)-.5f)*.031f;
            return c+xyz(grain);
        });
    }
};
void run(int w,int h,int frame){Star s(w,h,frame/143.f);s.show(frame);}
} // plasma
