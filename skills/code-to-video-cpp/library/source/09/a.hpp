#pragma once
#include "atelier.hpp"
// Mouth-blown flash glass, copper cames and an aperture in the west window.
struct Rose{
    Pic& r;float t;
    V body;Basis attitude;
    float awake,release,air,bank,phase;
    vector<V> ground;
    // Negative depths mark the window, positive ones the transmitted
    // panes. Raised leading and the bronze body interrupt both paths.
    vector<float> transmitted;
    Rose(Pic& r,float t):r(r),t(t){
        awake=ease(.04,.36,t);release=ease(.33,.46,t);air=ease(.4,.96,t);bank=ease(.46,.76,t);
        phase=TAU*(.31f+3.6f*(t-.42f)+4.6f*sq(t-.42f));
        float a=TAU*air;
        body=V(4.2f*air+.66f*ease(.39,.71,t),.15f*release+.72f*sinf(a-.35f)*air+1.72f*air*air,
            .104f+.33f*ease(.322f,.416f,t)+1.49f*ease(.39f,.56f,t)+2.31f*ease(.49f,1,t)+.051f*sinf(phase-.7f)*release);
        auto ori=[&](V v){return rotY(rotZ(rotX(v,.013f*awake+.52f*ease(.405,.545,t)-.61f*bank+.14f*bank*sinf(phase-.8f)),-1.36f*bank+.68f*air*air-.08f*release+.12f*sinf(a)*air),.14f*ease(.413,.54,t)+.54f*bank-.94f*air*air);};
        attitude={ori(X),ori(Y),ori(Z)};
        float move=ease(0,1,t),tilt=ease(.3,.82,t);
        r.camera(V(-1.45f+2.7f*move+4.4f*air,-.52f+.9f*move-2.25f*tilt,9.25f+1.97f*ease(.355f,.585f,t)+2.35f*air-.65f*awake),
                 V(body.x*.91f-.37f*air,.02f+.91f*body.y+.5f*ease(.337,.433,t)+.17f*ease(.53,.65,t)-.20f*ease(.913,1,t),body.z),31.f-2.6f*awake+6.85f*ease(.317,.446,t)+4.6f*air-1.7f*ease(.92f,1,t),-.06f+.09f*move+.13f*sinf(a)*air);
    }
    static V glassTile(float x,float y){
        // Angular tracery is built in a quadrant of the window. The lead follows every cut.
        float rho=rad(x,y),a=atan2f(y,x)*12/PI,seg=floorf(a+.5f),ang=(a-seg)*(PI/12);
        float e=cosf(ang)*rho,v=fabsf(sinf(ang))*rho;
        float marbling=noise(x*6+7,y*6-3),n=noise(35*x+y*2,28*y+x*6),q=noise(x*16-y*2,y*15-1.2f*marbling);
        float band=noise(5*x-13*y+q,25*y+2.f*marbling);
        float rand=.4f+(.30f*marbling+.20f*q+.16f*band+.15f*n);
        float line=min(v,abs(sinf(PI/24-fabsf(ang)))*rho);
        V col=rgb(0x2365a1);
        auto ring=[&](float d,V c,float weight=1.f){line=min(line,fabsf(d)*weight);if(d<0)col=c;};
        if(rho<3.64f){
            bool alt=int(seg)%2==0;
            col=alt?rgb(0x168995):rgb(0x213c86);
            line=abs(sinf(PI/24-fabsf(ang)))*rho;
            float shape=rad((e-2.1f)*.28f,v)-.30f;
            ring(shape,alt?rgb(0x149fa9):rgb(0x1474a7));
            ring(shape+.065f,alt?rgb(0x3fcdbe):rgb(0x204391));
            ring(rad(e-2.81f,v)-.30f,alt?rgb(0xebb153):rgb(0x76bccc));
            ring(rad(e-2.81f,v)-.2f,alt?rgb(0xaf3029):rgb(0x097a83));
            ring(rad(e-2.81f,v)-.095f,alt?rgb(0xffb63b):rgb(0x68e1c9));
            float inner=1.52f+.21f*cosf(PI*a);
            ring(rho-inner,rgb(0x3ccebf));
            ring(rho-inner+.135f,rgb(0x1970a4));
            if(rho<1.25f){line=min(line,v);ring(rho-.74f,rgb(0xba6928));}
            if(rho>3.12f){line=min(line,v);
                if(rho>3.24f)col=rgb(0x0b497a);
                line=min(line,abs(rho-3.24f));
                if(rho>3.34f)col=rgb(0xe19f44);
                line=min(line,abs(rho-3.34f));
                if(rho>3.46f)col=rgb(0x1385a1);
                line=min(line,abs(rho-3.46f));
            }
        }else{
            float X=saw(x/.89f)*.89f,Y=saw(y/.89f)*.89f;
            float g=rad(X,Y);
            float d=(fabsf(X)+fabsf(Y))*.7071f;
            col=rgb(0x1b3473);line=abs(d-.3f);
            ring(g-.31f,rgb(0x2997b2));ring(g-.233f,rgb(0x126499));
            ring(g-.11f,rgb(0xc4803a));
            line=min(line,abs(max(abs(X),abs(Y))-.445f));
        }
        line=min(line,abs(rho-3.64f));
        float rib=line+.004f*marbling+.002f*q+.002f*n;
        float bevel=ease(.013,.018,rib);
        V lead=rgb(0x140e1d)+rgb(0x595373)*(.40f*ease(.001,.004,rib)*ease(.01,.006,rib))*(.72f+rand);
        col=col*(.71f+.55f*rand+.13f*band)*(.82f+.18f*ease(.014,.058,rib));
        col+=V(.08,.19,.20)*ease(.4,.85f,n+q*.46f)*(.6f+marbling);
        col+=V(.24,.34,.31)*ease(.012,.025,rib)*ease(.044,.025,rib)*sat(.38f+q);
        return mix(lead,col,bevel);
    }
    static constexpr int N=1320;
    static const vector<V>& tiles(){
        static vector<V> p=[](){
            vector<V> g(N*N);
            for(int j=0;j<N;j++)for(int i=0;i<N;i++)g[j*N+i]=glassTile(5.f*i/(N-1),5.f*j/(N-1));
            return g;
        }();return p;
    }
    V tile(const V* g,float x,float y){
        x=fabsf(saw(x*.10f))*(N-1)*2;y=fabsf(saw(y*.1f))*(N-1)*2;
        int i=min(N-2,int(x)),j=min(N-2,int(y));x-=i;y-=j;
        const V* a=g+j*N+i;
        return mix(mix(a[0],a[1],x),mix(a[N],a[N+1],x),y);
    }
    void painted(){
        const V* g=tiles().data();float track=-3.7f+6.6f*ease(-.08,.42,t);
        for(int j=0;j<r.h;j++){
            V ray=r.ray(0,j),step=r.rt/r.focal;
            for(int i=0;i<r.w;i++){
                V u=ray+step*float(i);
                float depth=-r.eye.z/u.z;
                V p=r.eye+u*depth;
                float w=sq(p.x-p.y*.53f-track);
                float lum=(.62f+.47f/(1+.43f*w))*(.92f-.38f*release);
                float zone=sat(.83f-.032f*max(0.f,p.x-2.f));
                V col=tile(g,p.x,p.y)*lum*zone;
                col+=V(.125f,.073f,.037f)*(.36f+1.f/(1+w))*(1.f-release*.58f);
                r.buf[j*r.w+i]={col,1.f/depth};
            }
        }
    }
    V metal(V p,V n,V pigment,float power=1){
        V v=unit(r.eye-p),l=unit(V(-.55f,.8f,.52f));
        V s=reflect(-v,n);float a=dot(s,l);
        float gloss=q16(sat(a)),shine=q16(sat(dot(s,unit(V(.52f,-.17f,.4f)))));
        float rim=q4(1-sat(dot(n,v)));
        float d=sat(dot(n,l));
        return pigment*(.38f+d*.76f+.32f*rim)+power*(V(.89,.54,.20)*(gloss*.6f+q8(gloss)*1.6f)+V(.45,.77,.87)*(.42f*shine+.15f*rim*sat(-n.y)));
    }
    V edge(float s,bool fore){
        static const array<V,14> a={V(.45,.64),V(.85,1.00),V(1.26,1.25),V(1.98,1.55),V(2.62,1.65),V(2.97,1.62),V(2.87,1.31),V(2.74,.89),V(2.58,.49),V(2.32,.15),V(1.94,-.08),V(1.58,-.22),V(1.09,-.31),V(.55,-.29)};
        static const array<V,14> b={V(1.64,.12),V(2.13,.04),V(2.26,-.25),V(2.16,-.62),V(1.92,-.94),V(1.56,-1.15),V(1.18,-1.29),V(.88,-1.45),V(.69,-1.88),V(.48,-1.97),V(.48,-1.62),V(.46,-1.27),V(.29,-.92),V(.25,-.49)};
        V p=fore?spline(a,s):spline(b,s);
        float scallop=ease(.27,.44,s)*sq(sinf(PI*13*s));
        return p*(1-.028f*scallop);
    }
    V local(float s,float u,bool fore){
        V p=mix(V(.08f,fore?.21f:.01f),edge(s,fore),u);
        return p;
    }
    V wing(V p,int side,bool fore,bool fixed=false){
        if(fixed)return {side*p.x,p.y,.003f+(fore?.043f:0.f)};
        float twitch=.55f*ease(.065,.194,t)*ease(.28,.205,t)*(side==1?1:.29f)+.26f*ease(.19,.277,t)*ease(.36,.29,t)*(side==-1?1:.03f);
        float effort=ease(.26f,.435f,t);
        float beat=phase-.22f*p.x-(fore?0:.47f)+.12f*side;
        float angle=twitch+effort*(.48f+.73f*sinf(beat))+.014f*awake*side;
        angle=max(angle,-sat((body.z-.35f)*.19f));
        float x=p.x-.08f;
        V q=V(.08f+cosf(angle)*x,p.y+(fore?.1f:-.09f)*sinf(phase-.35f*p.x)*release*p.x,(fore?.045f:-.015f)+x*sinf(angle));
        q.z+=.082f*awake*(p.y*sinf(2*p.x)+.38f*p.y*p.y)*effort;
        q.x*=side;
        return body+attitude*q;
    }
    V species(V p,float s,float u,bool fore){
        int k=clamp(int(s*13),0,12);
        float speckle=noise(20*p.x,21*p.y);
        float bleed=noise(5*p.x+12,7*p.y+2)+.32f*speckle;
        float curl=.022f*sinf(s*13*PI)+.015f*bleed;
        V c=mix(rgb(0xb51c32),rgb(0xef3f16),rnd(k+26));
        if(!fore)c=mix(rgb(0xaf1436),rgb(0xe85f17),rnd(k+3));
        float dist=rad((p.x-(fore?1.51f:1.17f))*.94f,(p.y-(fore?.64f:-.66f))*1.13f);
        if(u<.37f+curl)c=rgb(0xf99421);
        if(u<.29f+curl)c=rgb(0x7b1f2f);
        if(u>.655f+curl*.6f)c=rgb(0xfdad28);
        if(u>.732f+curl*.6f)c=rgb(0x892132);
        if(u>.78f+curl*.4f)c=rgb(0x2c1b32);
        if(u>.926f+curl*.4f)c=rgb(0x821b36);
        if(fore&&p.x>2.21f)c=mix(c,rgb(0x291637),.79f*ease(2.21,2.41,p.x));
        float slot=saw(s*13+.5f),bar=rad(slot/.29f,(u-.855f+curl*.5f)/.053f);
        if(bar<1)c=k%3==2?rgb(0x8ef3ca):rgb(0xffcf6e);
        if(fore&&s<.48f&&s>.29f&&bar<1.4f)c=rgb(0xfde9a8);
        float oc=dist+.006f*bleed;
        if(oc<(fore?.398f:.343f)){
            float e=oc*(fore?1.f:1.15f);
            c=rgb(0x32162d);if(e<.36)c=rgb(0xffc446);if(e<.29)c=rgb(0x371c26);
            if(e<.241)c=rgb(0x13c5c6);if(e<.176)c=rgb(0x165280);if(e<.129)c=rgb(0x140c25);
            if(rad(p.x-(fore?1.43f:1.09f),p.y-(fore?.71f:-.59f))<.06)c=rgb(0xf9ebce);
        }
        return c*(.94f+.19f*bleed+.12f*speckle);
    }
    V litGlass(V p,float s,float u,int side,bool fore,V wp){
        V n=unit(cross(wing(p+X*.002f,side,fore)-wp,wing(p+Y*.002f,side,fore)-wp));
        float div=saw(13*s+.5f);
        float warp=noise(7*p.x,6*p.y);
        n=unit(n+attitude*V(.07f*warp+.17f*div,.083f*noise(13*p.x,13*p.y)+.045f*div,0));
        V v=unit(r.eye-wp);if(dot(n,v)<0)n=-n;
        V refl=reflect(-v,n);
        V col=species(p,s,u,fore);
        if(r.control)return col;
        V hot=unit(V(-1.6f+4.1f*ease(-.18f,.43f,t),.9f,-3.5f)-wp*.2f);
        float a=fabsf(dot(n,hot));
        float spot=1.f/(1+.53f*sq(wp.x-.5f*wp.y-(-3.9f+7*ease(-.06f,.45,t))));
        float trans=.39f+.76f*a+.55f*spot+.06f*air;
        float fr=q4(1-sat(dot(n,v)));
        float flare=q16(sat(dot(refl,unit(V(-.42f,.38f,.94f)))));
        float second=q16(sat(dot(refl,unit(V(.72f,.27f,.8f)))));
        return col*(trans*(1-.54f*fr)) + V(1,.8,.44)*(.36f*flare+1.28f*q4(flare))+V(.52,.92,1)*(.18f*second+.57f*q4(second)+.32f*fr);
    }
    void foil(bool fixed){
        auto came=[&](V p,V n,float u,float a){return metal(p,n,rgb(0x241421),.65f);};
        for(int side:{-1,1})for(bool fore:{false,true}){
            auto plan=[&](float s,float u){return wing(local(s,u,fore),side,fore,fixed);};
            if(fixed){
                r.grid(104,1,[&](float s,float u)->Vert{V p=plan(s,u);return {p,p};},
                    [&](int i,V p,Pixel,float){
                        V q=p-r.eye;
                        float x=p.x+q.x*.59f,y=p.y+q.y*.59f;
                        float d=rad(x+1.08f,y-1.16f);
                        V sky=mix(rgb(0xffd895),rgb(0x63b7bf),ease(-.2,2.8,y));
                        float v=noise(x*.85f,3.7f)*.49f+.20f*noise(x*3.4f,2)+.075f*noise(x*14,2.7);
                        if(y<-.6f+v)sky=rgb(0xb69884);
                        if(y<-1.1f-.8f*v+.22f*sinf(3*x))sky=rgb(0x647885);
                        if(y<-1.63f+.64f*v)sky=rgb(0x324757);
                        return sky*(.72f+.49f*release)+V(1,.74,.48)*(1.15f/(1.f+4*d*d)+ease(.48f,.41f,d)*1.1f);
                    });
                r.wire(170,8,[&](float u){return plan(u,1);},.031f,came);
                r.wire(20,8,[&](float u){return plan(fore?0.f:1.f,u);},.031f,came);
            }else{
                r.grid(208,96,[&](float s,float u)->Vert{
                    V p=local(s,u,fore),wp=wing(p,side,fore);return{wp,litGlass(p,s,u,side,fore,wp)};
                },[&](int i,V c,Pixel prev,float d){
                    if(r.control)return c;
                    if(!transmitted.empty())transmitted[i]=d;
                    int row=i-i%r.w;
                    float x=clamp(float(i%r.w)+.00586f*r.w*(c.x-c.y),0.f,float(r.w-1));
                    int j=min(int(x),r.w-2);
                    V underneath=mix(ground[row+j],ground[row+j+1],x-j);
                    return c*(.81f+.24f*underneath)+underneath*.064f;
                });
                V eye=V(fore?1.51f:1.17f,fore?.64f:-.66f);
                auto guard=[&](float s,float u){
                    V p=local(s,u,fore)-eye;
                    return ease(.387f,.398f,rad(.94f*p.x,1.13f*p.y)*(fore?1.f:1.15f));
                };
                for(float u:{1.f,.93f,.784f,.682f,.325f})r.wire(156,7,[&](float s){return plan(s,u);},[&](float s){return (u==1.f?.025f:.011f)*guard(s,u);},came);
                for(int j=0;j<=13;j++){
                    float s=j/13.f;
                    r.wire(56,7,[&](float u){
                        float f=j==0||j==13?0.f:.013f*(s-.5f)*sinf(PI*u);
                        return plan(s+f,u);
                    },[&](float u){return (j==0||j==13?.017f:.0085f+.009f*sq(1-u))*guard(s,u);},came);
                }
                for(float rr:{.394f,.297f,.23f,.13f})r.wire(64,7,[&](float u){
                    float rad=rr*(fore?1.f:.87f);
                    return wing(eye+V(cosf(TAU*u)*rad/.94f,sinf(TAU*u)*rad/1.13f),side,fore);
                },.011f,came);
            }
        }
    }
    void anatomy(){
        auto pose=[&](V v){return body+attitude*v;};
        V bronze=rgb(0x58311b),ebony=rgb(0x251525),aur=rgb(0xd98c2d);
        auto brass=[&](V p,V n,float u,float v){return metal(p,n,bronze);};
        auto gild=[&](V p,V n,float u,float v){return metal(p,n,aur);};
        auto black=[&](V p,V n,float u,float v){return metal(p,n,ebony);};
        auto part=[&](V ctr,float x,float y,float z,int n,auto light){r.oval(pose(ctr),attitude.x*x,attitude.y*y,attitude.z*z,n,light);};
        // Segmented abdomen floats behind the thorax as the wings close.
        for(int i=0;i<8;i++){
            float y=-.08f-.12f*i,w=.109f+.021f*sinf(PI*i/7)-.045f*sq(i/7.f);
            float z=.063f-.2f*sq(y)*air*sinf(phase-.46f*i);
            part({0,y,z},w,.109f,w,18,black);
            part({0,y+.047f,z},w*1.026f,.04f,w*1.025f,18,gild);
        }
        part({0,.185f,.081f},.167,.329,.162,26,black);
        part({0,.185f,.172f},.126,.26,.102,26,brass);
        part({0,.23f,.258f},.067,.165,.054,18,gild);
        part({0,.523f,.083f},.138,.126,.123,24,black);
        for(int side:{-1,1}){
            part({side*.095f,.551f,.138f},.073,.074,.067,20,[&](V p,V n,float,float){return metal(p,n,rgb(0x17505d),2);});
            auto ant=[&](float s){
                float shake=.18f*awake*sinf(TAU*t*2.5f+side*.41f)+.25f*release*sinf(phase-.65f);
                return pose(bez(V(side*.034f,.57f,.11f),V(side*.09f,.96f,.15f+.21f*release),V(side*(.64f+.27f*shake),1.13f,.1f+shake),V(side*(.72f+shake),1.45f-.3f*shake,.08f+awake*(.25f+shake)),s));
            };
            r.wire(42,7,ant,[&](float s){return .019f-.011f*s;},gild);
            for(int j=1;j<25;j++){
                float s=.23f+.029f*j;
                V a=ant(s),d=unit(ant(s+.012f)-a);
                float w=.109f*powf(sinf(PI*(s-.22f)/.8f),.6f);
                V b=a+w*(unit(cross(attitude.z,d))*side+d*.32f);
                r.wire(3,5,[&](float f){return tubeArc(a,b-.28f*w*d,b+.54f*w*d,f);},[&](float u){return .008f-.005f*u;},brass);
            }
            for(int j=0;j<3;j++){
                V a(side*.087f,.35f-.146f*j,.02f);
                float flex=.5f+.5f*sinf(phase+j-.65f);
                V b=V(side*(.29f+.09f*j),.5f-.36f*j,-.026f-.24f*release);
                V c=V(side*(.38f+.15f*j-.28f*release),.68f-.63f*j+.18f*release*(flex-.5f),-.032f-release*(.45f+.16f*flex));
                r.wire(14,6,[&](float u){return pose(u<.5f?mix(a,b,u*2):mix(b,c,u*2-1));},[&](float u){return .022f-.014f*u;},brass);
            }
        }
    }
    void ironwork(){
        auto iron=[&](V p,V n,float,float){return metal(p,n,rgb(0x161423),.5f);};
        auto gold=[&](V p,V n,float,float){return metal(p,n,rgb(0x62371c),.6f);};
        for(int j=-1;j<=2;j++){
            float off=j*10;
            for(float rho:{3.65f,3.76f,3.85f,4.79f})r.wire(180,8,[&](float a){return V(off+rho*cosf(TAU*a),rho*sinf(TAU*a),.076f);},rho==3.76f?.071f:.034f,iron);
            for(int k=-2;k<=2;k++){
                float w=k==0?.25f:.088f;
                r.wire(20,14,[&](float u){return V(off+5+.19f*k,mix(-9,9,u),k==0?.21f:.1f);},w,iron);
                for(int m=-2;m<=2;m++)r.wire(22,8,[&](float f){return V(off+5+w*cosf(TAU*f)+.19f*k,m*2,.12f+w*sinf(TAU*f));},.033f,gold);
            }
        }
    }
    void splinters(){
        for(int i=0;i<104;i++){
            int side=i%2?1:-1;bool fore=i%4<2;
            float s=rnd(3*i+234);V from=wing(edge(s,fore),side,fore,true);
            float time=(t-(.326f+.073f*rnd(i+1024)))*6;
            if(time<0)continue;
            V p=from+time*V(side*(.22f+1.37f*rnd(i+832)),.92f+sn(i+29)*2.37f,.7f+2.2f*rnd(i+61))-Y*(time*time*2.8f);
            if(p.y<-6)continue;
            float size=.011f+.097f*sq(rnd(i+44));
            V a=rotZ(rotY(X,time*sn(i+222)*10),TAU*rnd(i+449)+time*sn(i+992)*5)*size;
            V b=rotZ(rotY(Y,time*sn(i+721)*10),TAU*rnd(i+449)+time*sn(i+992)*5)*size;
            V n=unit(cross(a,b));V l=unit(V(-.42f,.31f,.88f));
            float g=q16(dot(n,l));
            V base=(i%5==0?rgb(0xe39f3e):rgb(0x44a9aa))*(.43f+.82f*abs(dot(n,Z)))+V(1,.78,.44)*(3*g);
            r.tri({p+a,base},{p-.54f*a+b*.91f,base*.59f},{p-.84f*a-b*.3f,base*1.3f});
        }
    }
    void shoot(){
        painted();ironwork();foil(true);
        ground.resize(r.w*r.h);
        for(size_t i=0;i<ground.size();i++)ground[i]=r.buf[i].c;
        // Pull focus away from the window. Integrate scattering in thin dusty air
        // by walking from the bright aperture towards the projected sun direction.
        if(!r.control){
            soften(ground,r.w,r.h,r.w*.00275f*ease(.42f,.72f,t),2);
            if(release>0)transmitted.resize(ground.size());
            for(size_t i=0;i<ground.size();i++){
                r.buf[i].c=ground[i];
                if(release>0)transmitted[i]=-r.buf[i].d;
            }
        }
        foil(false);anatomy();splinters();
        if(!r.control&&release>0){
            int w=r.w/4,h=r.h/4;
            vector<V> shafts(w*h);
            V sun=r.project(V(-4.8f,6.35f,-9.7f));
            for(int j=0;j<h;j++)for(int i=0;i<w;i++){
                float x=i*4+1,y=j*4+1;
                V mist;
                for(int s=0;s<32;s++){
                    float u=.23f*(s+.5f)/32;
                    int a=int(mix(x,sun.x,u)),b=int(mix(y,sun.y,u));
                    if(a<0||a>=r.w||b<0||b>=r.h)break;
                    V q=ground[b*r.w+a];
                    mist+=q*(sat(q.x-.52f)*(1-u*2));
                }
                shafts[j*w+i]=mist*(release*(1.f-.29f*air)*.021f);
            }
            soften(shafts,w,h,.003f*w,2);
            for(int j=0;j<r.h;j++)for(int i=0;i<r.w;i++){
                float x=i*.25f,y=j*.25f;int u=min(w-1,int(x)),v=min(h-1,int(y)),a=min(u+1,w-1),b=min(v+1,h-1);
                V mist=mix(mix(shafts[v*w+u],shafts[v*w+a],x-u),mix(shafts[b*w+u],shafts[b*w+a],x-u),y-v);
                int k=j*r.w+i;
                float depth=r.buf[k].d, pane=transmitted[k];
                // The bright opening is still free to bloom over the lead
                // in the lens. Scattering behind the metal is occluded.
                float scatter=pane==-depth?1.f:pane==depth?.72f:.085f;
                r.buf[k].c+=mist*(scatter*(.70f+.22f*sat(1.f/depth-8.f)));
            }
        }
        r.print(.27f,.14f,.008f,.82f);
    }
};
