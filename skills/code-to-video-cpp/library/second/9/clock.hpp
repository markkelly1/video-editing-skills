#pragma once
#include "atelier.hpp"
// MATINS. Interior viewed through the domed crystal, +Z towards the observer.
// The backlight comes through the dial. Its image also returns from the crystal
// onto the brass train, with the advancing shutter edges and raised parts in silhouette.
struct Clock{
    Pic& r;
    float t,s,press,open,light,gap,flight,arc,beat,sweep,throwing,contact,track,tilt;
    V crest,facing,side,nose,chest;
    Basis axes;
    vector<V> ground;
    vector<float> transmitted;
    const V brass=rgb(0xc38338),sun=rgb(0xf3c366),cold=rgb(0x31525d),bronze=rgb(0x803f27),iron=rgb(0x221a28),black=rgb(0x101322);
    static constexpr float R=2.22f;
    Clock(Pic& r,float t):r(r),t(t),s(143*t/24){
        press=ease(.261,.316,t)*ease(.399,.345,t);
        contact=ease(.14,.256,t)*ease(.395,.337,t);
        open=ease(.329,.464,t);light=ease(.327,.403,t);gap=.008f+2.23f*open;
        throwing=ease(.337,.527,t);flight=ease(.46,.785,t);arc=ease(.474,.98,t);
        sweep=ease(.348,.962,t);track=ease(.04,.946,t);
        // A nearly vertical sweep returning from the curved inner glass.
        r.bend={-1.08f+2.15f*sweep,-.73f-.20f*sinf(PI*sweep)+.37f*ease(.39f,1,sweep),0};
        beat=TAU*(2.64f*s+.05f*sinf(4*s)+.1f-1.19f*ease(.19,.365,t)+.57f*ease(.365,.53,t)-.72f*ease(.618,.97,t)-.238f*ease(.836,1,t));
        float windup=ease(.08,.146,t)*ease(.231,.152,t),launch=ease(.33,.452,t),swoop=sinf(PI*arc);
        float home=1-ease(.007,.242,t);
        float lean=.58f+.1f*home-.11f*windup+.08f*press+.24f*launch+.27f*swoop-.47f*flight;
        float angle=.035f+.11f*home-.046f*contact-.18f*throwing+.46f*flight+.1f*sinf(2*PI*arc);
        V beak(1,0,0);
        facing=rotY(X,lean);side=rotY(Z,lean);
        beak=facing*cosf(angle)+Y*sinf(angle);
        float bounce=(1-contact)*(.035f*sinf(beat-.6f)+.056f*sinf(5.12f*s));
        nose=V(-1.03f*home-.235f*windup-1.27f*launch+1.85f*flight+.46f*swoop-.18f*sinf(TAU*arc),
               .45f*home-.12f*windup+.31f*launch+.31f*swoop+.24f*flight+.172f*ease(.805f,.962f,t)+bounce,
               .837f-.13f*press+.70f*home+.09f*windup+1.09f*launch+1.79f*flight+.45f*swoop);
        crest=nose-beak*1.109f;
        tilt=.75f+.10f*sinf(4.9f*s)+.20f*press-.2f*throwing+.27f*flight+.066f*cosf(beat-.38f);
        V up=-facing*sinf(tilt)+Y*cosf(tilt);
        float roll=-.32f*sinf(TAU*arc-.15f)-.07f*cosf(beat);
        axes={facing*cosf(tilt)+Y*sinf(tilt),up*cosf(roll)+side*sinf(roll),side*cosf(roll)-up*sinf(roll)};
        chest=crest-axes.x*.464f+axes.y*.009f;
        float push=ease(.024,.23,t),pull=ease(.278,.582,t);
        V eye(.72f+.32f*push+1.54f*track-.78f*flight,.62f-.24f*push-.62f*throwing+.48f*arc,9.52f-.69f*push+3.2f*pull-.68f*arc);
        V aim(-1.16f+.52f*push-.07f*pull+.30f*arc,.011f-.08f*push-.27f*pull+.338f*swoop+.071f*arc,.86f+.8f*pull+.7f*flight);
        float fov=25.6f-.90f*push+9.55f*pull+.34f*arc+2.03f*swoop;
        if(getenv("OBLIQUE"))eye+=V(-3.4f,1.2f,.41f);
        if(getenv("HOLD")){eye=V(1.9f,.26f,11.4f);aim=V(-.62f,-.42f,1.42f);fov=31.7f;}
        r.camera(eye,aim,fov+.92f*(1-push)+.48f*ease(.272,.42,t)*ease(.55,.46,t),.018f-.046f*track+.048f*swoop);
    }
    // Adapted flash glass. A rosette of twelve plume-shaped lancets. Each cut has
    // a dark came, pool of colour, rippled hot lip and variations in fused metal salts.
    static V glassTile(float x,float y){
        float rho=rad(x,y),a=atan2f(y,x)*6.f/PI;
        int k=int(floorf(a+.5f));float d=a-k,b=d*PI/6;
        float u=cosf(b)*rho,v=fabsf(sinf(b))*rho;
        float marbling=noise(x*8+7,y*8-3),n=noise(58*x+y*2,51*y+x*6),q=noise(x*25-y*2,y*23-1.2f*marbling);
        float band=noise(7*x-17*y+q,38*y+2.f*marbling);
        float salt=.30f*marbling+.20f*q+.16f*band+.15f*n;
        bool alt=(k%2==0);
        float line=abs(sinf(PI/12-fabsf(b)))*rho;
        V c=alt?rgb(0x1457ae):rgb(0x1ea199);
        auto cut=[&](float z,U col,float weight=1){
            if(z<0)c=rgb(col);line=min(line,fabsf(z)*weight);
        };
        if(rho<1.93f){
            float leaf=.276f*sqrtf(sat(1-sq((u-1.39f)/.505f)));
            float shape=v-leaf;
            if(u>.885f&&u<1.895f){
                cut(shape,0xf5b34c);
                cut(shape+.054f,alt?0xbd223e:0x0d6b92);
                cut(shape+.125f,alt?0xff7620:0x19bbcb);
            }
            float gem=rad(u-1.558f,v);
            cut(gem-.202f,0x59203a);cut(gem-.164f,0xfab03f);cut(gem-.112f,alt?0x0aa8b3:0xff4834);
            cut(gem-.065f,alt?0x9af6d9:0xffe777);
            float bloom=.99f+.253f*cosf(d*TAU);
            cut(rho-bloom,0xf27217,.92f);
            cut(rho-bloom+.071f,0xab223e,.85f);
            cut(rho-bloom+.168f,0xffc562,.70f);
            if(rho<1.07f)line=min(line,v);
            cut(rho-.739f,0xff871b);cut(rho-.65f,0xffedac);
            cut(rho-.377f,0x189eac);cut(rho-.298f,0xe68126);
        }else{
            c=rgb(0x142d5f);line=min(line,v);
            cut(rho-2.16f,0xf2b544);cut(rho-2.08f,0x275795);
            cut(rho-2.024f,0x45d7cd);
        }
        line=min(line,abs(rho-1.93f));
        float rib=line+.002f*marbling+.001f*q+.001f*n;
        V lead=rgb(0x190e20)+rgb(0x5a4456)*(.45f*ease(.001,.003,rib)*ease(.009,.004,rib))*(.92f+salt);
        c=c*(.92f+.46f*salt+.12f*band)*(.76f+.24f*ease(.012,.034,rib));
        c+=V(.08,.19,.20)*ease(.4,.85f,n+q*.46f)*(.6f+marbling);
        c+=V(.24,.34,.31)*ease(.010,.018,rib)*ease(.033,.018,rib)*sat(.38f+q);
        return mix(lead,c,ease(.009,.012,rib));
    }
    static constexpr int N=1320;
    struct Windows {
        vector<V> sharp,soft;
        Windows():sharp(N*N){
            for(int j=0;j<N;j++)for(int i=0;i<N;i++)sharp[j*N+i]=glassTile(2.28f*i/(N-1),2.28f*j/(N-1));
            soft=sharp;soften(soft,N,N,12.f,3);
        }
    };
    V tile(float x,float y,bool diffused=false){
        static const Windows panes;
        const V* g=(diffused?panes.soft:panes.sharp).data();
        x=min(float(N-2),fabsf(x)*(N-1)/2.28f);y=min(float(N-2),fabsf(y)*(N-1)/2.28f);
        int i=int(x),j=int(y);x-=i;y-=j;
        const V* a=g+j*N+i;
        return mix(mix(a[0],a[1],x),mix(a[N],a[N+1],x),y);
    }
    V metal(V p,V n,V pigment,float power=1){
        V v=unit(r.eye-p),l=unit(V(-.51f,.81f,.46f));
        V s=reflect(-v,n);
        V w=unit(V(.18f,.56f,-.32f)-p);
        float gloss=q16(sat(dot(s,l))),shine=q16(sat(dot(s,unit(V(.49f,-.23f,.49f)))));
        float rim=q4(1-sat(dot(n,v))),d=sat(dot(n,l));
        float wick=.92f*q16(sat(dot(s,w)))+.27f*sat(dot(n,w));
        float pole=q16(sat(dot(s,unit(V(-r.bend.x,.86f,.94f)))));
        return pigment*(.22f+d*.75f+.30f*rim+.14f*light)+power*
            (V(.86,.55,.27)*(gloss*.5f+q8(gloss)*1.55f)+V(.38,.68,.86)*(.42f*shine+.1f*rim*sat(-n.y))+
             V(1,.65,.30)*light*(wick+.4f*pole+.87f*q4(pole)));
    }
    auto finish(V c,float power=1,float gain=1){
        return [=,this](V p,V n,float,float){return gain*metal(p,n,c,power);};
    }
    static V polar(float a){return {cosf(a),sinf(a)};}
    template<class Path>
    void rail(Path path,float width,V c,float power=1,int segments=14,int sides=8,float gain=1){
        r.wire(segments,sides,path,width,finish(c,power,gain));
    }
    void bar(V a,V b,float w,V c,float p=1,float gain=1){rail([&](float u){return mix(a,b,u);},w,c,p,6,10,gain);}
    void ring(V center,float rho,float width,V pigment,float power=1,int n=96,float gain=1){
        rail([&](float u){return center+polar(u*TAU)*rho;},width,pigment,power,n,10,gain);
    }
    void stud(V p,float w,V c,float power=1,float gain=1){
        r.oval(p,X*w,Y*w,Z*w*.73f,16,finish(c,power,gain));
    }
    void turn(V center,float ra,float za,float rb,float zb,V c,float power=1,int n=120,float gain=1){
        r.grid(n,3,[&](float u,float v)->Vert{
            V d=polar(u*TAU),p=center+d*mix(ra,rb,v)+Z*mix(za,zb,v),normal=unit(d*(za-zb)+Z*(rb-ra));
            return {p,gain*metal(p,normal,c,power)};
        });
    }
    void painted(){
        for(int j=0;j<r.h;j++){
            V ray=r.ray(0,j),step=r.rt/r.focal;
            for(int i=0;i<r.w;i++){
                V u=ray+step*float(i);float depth=-r.eye.z/u.z;
                V p=r.eye+u*depth;
                // The doors travel inside a well. A solid faceplate at z=.435
                // hides their outer edges as they pass behind the chapter ring.
                V plate=p+u*(.435f/u.z);
                bool face=rad(plate.x,plate.y)>2.201f;
                if(face){p=plate;depth+=.435f/u.z;}
                V col;
                if(!face){
                    float w=sq(p.x-.35f*p.y-(-.62f+1.84f*sweep));
                    float hot=sq(p.x-.36f*r.bend.x)+sq(p.y-.40f);
                    float lum=.79f+.47f/(1+.34f*w)+.88f/(1+3.1f*hot);
                    col=tile(p.x,p.y)*(r.control?.86f:lum);
                    if(!r.control)col+=V(1,.79,.21)*(.76f/(1+7.74f*hot)+.036f);
                }else{
                    float q=saw(p.x*.85f),a=atan2f(p.y,p.x),d=saw(a*36.f/PI);
                    col=mix(black,cold,.19f+.07f*noise(13.f*p.x,13.f*p.y))*(.42f+.27f*light);
                    col+=rgb(0x3e2925)*((.16f+.14f*light)*(.6f+.47f*cosf(TAU*d))+.025f*cosf(q*TAU));
                }
                r.buf[j*r.w+i]={col,1.f/depth};
            }
        }
    }
    void shutters(){
        if(open>.9995f)return;
        // Two solid sliding doors, each running behind the chapter ring.
        float z=.315f;float hush=.57f+.19f*light;
        for(int side:{-1,1}){
            V c(side*gap,0,z);
            r.grid(1,1,[&](float u,float v)->Vert{
                V p=c+V(side*2.42f*u,5.08f*(v-.5f),0);return {p,p-c};
            },[&](int i,V p,Pixel behind,float){
                float d=rad(p.x,p.y),a=atan2f(p.y,fabsf(p.x));
                float h=saw(a*6/PI),l=abs(h);
                float grain=.6f*noise(p.x*54,p.y*2.8f)+.25f*noise(p.x*163,p.y*24)+.15f*noise(140*p.x,130*p.y);
                float tooth=saw(d*27-2*grain);
                float shadow=ease(.16,.55,d)*ease(2.41f,2.f,d);
                float rim=ease(.04,.18f,fabsf(p.x));
                float inset=rad((d-1.22f)*.29f,l)-.239f;
                V enamel=mix(rgb(0x101424),rgb(0x174957),sat(.32f+.27f*sinf(3*d+7*a)+.31f*grain-.38f*h));
                if(inset<0)enamel=mix(enamel,rgb(0x453145),.57f);
                V col=enamel*((.45f+.38f*shadow+.10f*tooth)*(.54f+.46f*rim))+.023f*grain*white;
                if(inset<-.145f&&d>1.36f)col+=.45f*behind.c*ease(1.36f,1.47f,d)*ease(-.145f,-.174f,inset);
                if(abs(inset)<.016f)col+=brass*(.11f+.17f*shadow);
                return col*(.71f+.23f*light);
            });
            for(float delta:{.012f,.058f,.16f}){
                bar(c+V(side*delta,-2.32,.004),c+V(side*delta,2.32,.004),
                    delta==.058f?.036f:.013f,delta==.058f?bronze:brass,.53f,hush);
            }
            for(int i=-7;i<=7;i++){
                stud(c+V(side*.06f,i*.28f,.038f),.024f,brass,.68f,hush);
            }
            auto point=[&](float a,float d){return c+V(side*cosf(a)*d,sinf(a)*d,.008f);};
            for(float d:{.47f,.535f,1.935f,2.010f,2.094f}){
                rail([&](float u){return point((u-.5f)*2*acosf(.143f/d),d);},
                     d==.535f?.035f:.014f,d==.535f?bronze:brass,.66f,96,8,hush);
            }
            for(int k=-2;k<=2;k++){
                float a=k*PI/6;
                for(int w:{-1,1})rail([&](float u){
                    float d=mix(.52f,1.92f,u);
                    return point(a+w*(.207f*powf(max(0.f,sinf(u*PI)),.73f)+.008f),d);
                },.017f,brass,.56f,32,8,hush*.72f);
                V p=point(a,1.075f);
                ring(p,.112f,.024f,bronze,.9f,24,hush);
                stud(p,.095f,rgb(0x13869a),1.02f,hush);
                for(float d:{.638f,1.962f})stud(point(a,d)+Z*.007f,.037f,sun,.86f,hush);
            }
        }
    }
    void numerals(){
        const char* digits[]={"XII","I","II","III","IV","V","VI","VII","VIII","IX","X","XI"};
        for(int i=0;i<60;i++){
            float a=PI/2-i*TAU/60;
            V o=polar(a);
            bar(o*2.254f+Z*.54f,o*(i%5?2.33f:2.39f)+Z*.54f,i%5?.011f:.021f,i%5?brass:sun,.66f);
            if(!(i%5)){
                stud(o*2.931f+Z*.571f,.052f,sun,.8f);
                const char* w=digits[i/5];
                float size=0;
                for(int j=0;w[j];j++)size+=w[j]=='I'?.129f:.223f;
                float xx=-size*.5f;
                V rt=V(o.y,-o.x);
                for(int j=0;w[j];j++){
                    char m=w[j];float ww=m=='I'?.129f:.223f;
                    V c=o*2.625f+rt*(xx+ww*.5f)+Z*.529f;
                    auto slash=[&](float x,float y,float w){
                        V p=c+rt*x+o*.145f,q=c+rt*y-o*.145f;
                        bar(p,q,w,sun,.72f);
                        for(auto v:{p,q})bar(v-.039f*rt,v+.039f*rt,.011f,sun,.72f);
                    };
                    if(m=='I')slash(0,0,.026f);
                    else{slash(-.081f,m=='V'?-.007f:.081f,.026f);slash(.081f,m=='V'?.005f:-.081f,.014f);}
                    xx+=ww;
                }
            }
        }
    }
    void bezel(){
        turn({},2.16f,0,2.16f,.458f,bronze,.69f,194);
        turn({},2.16f,.458f,2.255f,.518f,brass,.84f,194);
        turn({},2.255f,.518f,2.865f,.518f,black,.24f,194);
        turn({},2.865f,.518f,2.96f,.557f,bronze,.72f,194);
        turn({},2.96f,.557f,3.22f,.086f,iron,.7f,194);
        for(float d:{2.16f,2.215f,2.407f,2.448f,2.82f,2.855f,2.976f,3.096f}){
            ring(Z*(d<2.19f?.479f:d>3?.387f:.522f),d,d==2.976f?.065f:.022f,d==2.976f?brass:bronze,.83f,205);
        }
        for(float d:{3.41f,3.575f,4.47f,4.58f,5.47f,5.67f}){
            ring(Z*.469f,d,.046f,bronze,.47f,205,.57f);
        }
        for(int i=0;i<36;i++){
            V u=polar(i*TAU/36);
            bar(u*3.147f+Z*.459f,u*5.66f+Z*.459f,.049f,iron,.44f);
            stud(u*3.462f+Z*.508f,.044f,brass,.70f);
        }
        numerals();
    }
    float tracks(V q){
        if(q.x*q.x+q.y*q.y<.048f)return .11f;
        float tick=0;
        if(t>.36f){float time=3.72f*(s-2.16f);tick=floorf(time)+ease(0,.42,fpart(time));}
        float tr=1;
        for(int j=0;j<2;j++){
            float a=PI/2+((j==0)?.943f-.125f*sweep:-.27f-tick*TAU/60);
            V axis=polar(a),right=V(-axis.y,axis.x);
            float w=j?.102f:.139f,L=j?1.975f:1.285f;
            float x=dot(q,axis)/L,y=abs(dot(q,right));
            if(x>.04f&&x<1){
                float f=sat((x-.51f)/.49f);
                float taper=x<.54f?.48f:1.15f*sinf(PI*f);
                tr*=.24f+.76f*ease(w*taper-.02f,w*taper+.046f,y);
            }
        }
        return tr;
    }
    void hands(){
        // A pair of blued steel cathedral hands behind the doors.
        float tick=0;
        if(t>.36f){float q=3.72f*(s-2.16f);tick=floorf(q)+ease(0,.42,fpart(q));}
        for(int j=0;j<2;j++){
            float a=PI/2+((j==0)?.943f-.125f*sweep:-.27f-tick*TAU/60);
            V axis=polar(a),right=V(-axis.y,axis.x);
            float w=j?.102f:.139f,L=j?1.975f:1.285f;
            V pin=Z*(j?.188f:.074f);
            auto hand=[&](float x,float y){return pin+axis*(x*L)+right*(y*w);};
            bar(hand(-.17f,0),hand(.60f,0),w*.48f,black,.29f);
            bar(hand(.055f,0)+Z*(w*.5f),hand(.58f,0)+Z*(w*.5f),w*.111f,brass,.55f);
            for(float sign:{-1.f,1.f}){
                rail([&](float f){return hand(.51f+.49f*f,sign*(1.046f+.32f*cosf(TAU*f))*sinf(PI*f));},
                    .031f,black,.43f,28,8);
            }
            V point=hand(.666f,0);
            stud(point,.68f*w,black,.68f);
            stud(point+Z*(w*.41f),.423f*w,sun,.8f);
            stud(hand(1,0),.045f,black,.42f);
        }
    }
    void key(){
        bar(Z*.15f,Z*.66f,.096f,black,.4f);
        for(float d:{.186f,.213f,.304f}){
            ring(Z*.48f,d,d==.213f?.046f:.026f,d==.213f?black:brass,.9f,64);
        }
        for(int i=0;i<12;i++){
            V a=polar(i*TAU/12+.424f*open+.05f*press),b=cross(Z,a);
            V p=a*.254f+Z*.493f;
            r.oval(p,a*.079f,b*.048f,Z*.047f,18,finish(i%2?brass:sun,.89f));
        }
        for(int j=0;j<4;j++)ring(Z*(.51f+j*(.047f-.026f*press)),.13f,.024f,bronze,.88f,32);
        V pin=Z*(.692f-.13f*press);
        ring(pin,.148f,.026f,sun,1.08f,60);
        r.oval(pin,X*.141f,Y*.141f,Z*.145f,38,[&](V p,V n,float,float){
            float hit=contact/(1+429.f*dot(p-nose,p-nose));
            return (metal(p,n,rgb(0x8c1639),.89f)+V(1,.48,.08)*(.29f+1.23f*press+.47f*light)*(.5f+.77f*sat(dot(n,Z))))*(1-.81f*hit);
        });
        ring(Z*.541f,.298f,.011f,sun,.9f,70,.84f+1.21f*press);
    }
    // Clock wheels share a module. Tooth phase is conjugated across each line of centres.
    void wheel(V c,float R,int teeth,float angle,V body,V trim,float lit=1,bool ornate=true){
        float m=2*R/teeth;
        int N=teeth;
        float h=.83f*m,inner=R-3.14f*m;
        if(!ornate)inner=.66f*R;
        if(inner<R*.51f)inner=R*.51f;
        float cut=.151f*m;
        float back=-h,front=h;
        auto edge=[&](float u,float inset){
            float f=fpart(u*teeth);
            // broad root, rising flank, small chamfer and long tip.
            float t=abs(f-.5f);
            float add=.94f-1.96f*sat((t-.153f)/.192f);
            if(t>.293f)add-=.13f*sat((t-.293f)/.11f);
            if(t<.18f)add-=.07f*sat((t-.11f)/.07f);
            return polar(angle+u*TAU)*(R+m*add-inset);
        };
        auto strip=[&](int j,V pigment,float shine){
            r.grid(N*20,2,[&](float u,float v)->Vert{
                V a=edge(u,0),d=unit(a),q=edge(u+.0002f,0)-edge(u-.0002f,0),n=unit(V(q.y,-q.x));
                V p;
                if(j==0)p=c+a+Z*mix(back,front-cut,v);
                else if(j==1){p=c+a-d*(v*cut)+Z*(front-cut*(1-v));n=unit(n+Z);}
                else{p=c+mix(a-d*cut,d*inner,v)+Z*front;n=Z;}
                float salt=.96f+.041f*sinf(89.f*u);
                return {p,metal(p,n,pigment,shine)*(lit*salt)};
            },[&](int i,V col,Pixel,float depth){
                if(j!=2||!ornate)return col;
                V p=r.eye+r.ray(i%r.w,i/r.w)/depth;
                V a=p-c;
                float u=rad(a.x,a.y),f=(R-u)/m;
                float theta=atan2f(a.y,a.x)-angle;
                float age=.12f*noise(cosf(theta)*u*42,sinf(theta)*u*42);
                float guilloche=.024f*sinf(534.f*f*m+1.7f*age);
                float facet=q8(cosf(1.34f*atan2f(a.y,a.x)-.84f+1.75f*sweep));
                float mark=1;
                if(f>1.82f&&f<2.75f){
                    float v=theta*teeth*.5f;
                    float d=rad(saw(v/PI)*3.4f,(f-2.257f)*2.35f);
                    float seal=ease(.89f,.72f,d);
                    mark=1-.51f*seal+.37f*ease(.52f,.34f,d);
                }
                return col*((.91f+.087f*cosf(9.5f*u)+age+guilloche+.26f*facet)*mark)+
                    V(.31f,.45f,.52f)*facet*.17f;
            });
        };
        strip(0,body,.6f);strip(1,trim,.92f);strip(2,body,.49f);
        turn(c,inner,back,inner,front,bronze,.49f,N*8,lit);
        ring(c+Z*front,inner+.116f*m,cut,trim,.8f,N*9,lit);
        if(ornate){
            ring(c+Z*front,R-1.43f*m,.059f*m,trim,.78f,N*9,lit);
            ring(c+Z*front,R-1.69f*m,.047f*m,iron,.42f,N*9,lit);
        }
        int arms=teeth>28?8:6;
        for(int i=0;i<arms;i++){
            V u=polar(angle+TAU*i/arms),v=cross(Z,u);
            auto point=[&](float f,float b,float a){
                return c+u*mix(.163f*R,inner+.019f,f)+v*(b*R*(.059f+.036f*sq(1-2*f)))+Z*a;
            };
            r.grid(12,3,[&](float f,float b)->Vert{
                V p=point(f,2*b-1,front*.74f);
                return {p,metal(p,Z,body,.52f)*lit};
            });
            for(int sign:{-1,1}){
                r.grid(12,2,[&](float f,float b)->Vert{
                    V p=point(f,sign,mix(back,front*.74f,b));return {p,metal(p,v*sign,body*.73f,.55f)*lit};
                });
                rail([&](float f){return point(f,sign,front*.74f);},.011f*R,trim,.74f,9,7,lit);
            }
            if(ornate){
                bar(point(.24f,0,front*.74f),point(.82f,0,front*.74f),.018f*R,iron,.4f,lit);
                V tap=c+u*(inner+.56f*m)+Z*front;
                stud(tap,.187f*m,trim,.78f,lit);
            }
        }
        turn(c,.242f*R,back,.242f*R,h*1.32f,body,.72f,60,lit);
        turn(c,0,h*1.32f,.242f*R,h*1.32f,body,.6f,60,lit);
        ring(c+Z*(h*1.32f),.224f*R,.017f*R,trim,.89f,56,lit);
        ring(c+Z*(h*1.36f),.16f*R,.025f*R,iron,.45f,56,lit);
        stud(c+Z*(h*1.37f),.135f*R,trim,.95f,lit);
        V u=polar(angle+.4f);
        bar(c+Z*(h*1.37f+.095f*R)-u*.087f*R,c+Z*(h*1.37f+.095f*R)+u*.087f*R,.016f*R,iron,.25f,lit);
    }
    void chainwork(){
        for(int j=0;j<3;j++){
            V pos=V(-6.34f+.325f*j,3.71f,1.76f+.20f*j);
            for(int k=-9;k<58;k++){
                V pin=pos-Y*(k*.142f+.064f*(2*j-1)*s);
                V rt=rotY(X,(k%2?1.42f:.04f)+.15f*sinf(.73f*k));
                rail([&](float a){return pin+Y*(.104f*cosf(TAU*a))+rt*(.049f*sinf(TAU*a));},
                      .018f,j==0?brass:bronze,.68f,14,7,.76f);
            }
        }
    }
    void gears(){
        chainwork();
        float move=.175f*s+.43f*open+1.74f*sweep;
        float alpha=.44f+move;
        auto next=[&](float previous,int a,int b,float theta){
            return theta+PI+(.5f*TAU-(previous-theta)*a)/b;
        };
        V a(-2.925f,-2.897f,2.28f);float theta=.119f;
        V b=a+polar(theta)*2.575f;
        V c=b+polar(.218f)*2.9355f;
        V d=c+polar(1.30f)*3.1415f;
        float beta=next(alpha,32,18,theta),gamma=next(beta,18,39,.218f),delta=next(gamma,39,22,1.30f);
        wheel(a,1.648f,32,alpha,brass,sun);
        wheel(b,.927f,18,beta,bronze,sun);
        wheel(c,2.0085f,39,gamma,brass,sun);
        wheel(d,1.133f,22,delta,bronze,brass,.81f);
        V e(-5.255f,1.31f,1.08f),f(-4.22f,-.742f,1.08f);
        for(auto p:{e,f}){
            bar(p-Z*.59f,p,.088f,bronze,.82f);
            ring(p-Z*.44f,.26f,.052f,bronze,.51f);
        }
        bar(e-Z*.36f,f-Z*.36f,.112f,bronze,.44f,.55f);
        wheel(e,1.62f,36,-.38f*move,bronze,brass,.39f);
        wheel(f,.675f,15,next(-.38f*move,36,15,atan2f(f.y-e.y,f.x-e.x)),brass,sun,.58f,false);
        wheel(V(-1.411f,-2.76f,1.22f),1.26f,28,.99f*move,bronze,brass,.67f);
        wheel(V(.641f,-2.73f,1.22f),.7875f,18,-1.54f*move,brass,sun,.66f,false);
        wheel(V(2.515f,-2.92f,1.22f),1.096f,24,1.17f*move,bronze,brass,.47f);
        for(V p:{a,b,c,d})bar(p-Z*1.41f,p,.121f,iron,.61f);
    }
    V pose(V q){return chest+axes*q;}
    void torso(){
        V teal=rgb(0x149e9a),blue=rgb(0x126079),ruby=rgb(0xbe2441);
        auto gold=finish(sun,1.12f,1.18f),ebony=finish(black,.72f),gilt=finish(brass,.9f,1.05f);
        auto part=[&](V p,float x,float y,float z,auto shade){
            r.oval(pose(p),axes.x*x,axes.y*y,axes.z*z,44,shade);
        };
        auto bevel=[&](V p,V n,V c,float gloss){
            float uh=dot(n,axes.y);
            float rim=q4(1-sat(dot(n,unit(r.eye-p))));
            return metal(p,n,c,gloss)+V(.84f,.54f,.15f)*light*rim*.74f+c*(.31f+.09f*uh);
        };
        // Feathered, tapered carapace and enamel saddle.
        part({-.067f,0,0},.57f,.294f,.281f,[&](V p,V n,float,float){return bevel(p,n,blue,.88f);});
        part({.035f,-.112f,0},.395f,.224f,.248f,[&](V p,V n,float,float){
            float x=dot(p-chest,axes.x);
            V c=x>.035f?rgb(0xf1ac4e):rgb(0xdd7746);
            return bevel(p,n,c,.69f);
        });
        for(int j=0;j<5;j++){
            float x=-.54f+j*.087f,rad=sqrtf(max(0.f,1-sq((x+.067f)/.57f)));
            rail([&](float f){float a=TAU*f;return pose({x+.027f*cosf(a),rad*.300f*cosf(a),rad*.286f*sinf(a)});},
                 .012f,j%2?brass:sun,.86f,44,8,1.2f);
        }
        // White throat crescents and the deep ruby gorget.
        part({.239f,-.121f,0},.226f,.191f,.231f,
             [&](V p,V n,float,float){return bevel(p,n,rgb(0xffd577),.61f);});
        part({.345f,-.152f,0},.232f,.174f,.222f,[&](V p,V n,float,float){
            return bevel(p,n,ruby,.73f);
        });
        r.oval(crest,facing*.276f,Y*.262f,side*.256f,54,[&](V p,V n,float,float){
            V e=p-crest;float h=dot(e,Y),f=dot(e,facing);
            V c=mix(blue,teal,ease(-.164,.097,h));
            if(h<-.086f&&f>.003f)c=ruby;
            if(h>.189f)c=rgb(0x20c4ad);
            float stripe=h-.21f*f;
            if(h>.07f&&f<.031f)c*=.84f+.16f*cosf(113*stripe);
            if(h<-.102f&&f>.001f)c*=.93f+.07f*cosf(151*stripe);
            return bevel(p,n,c,.83f);
        });
        for(int i=0;i<7;i++){
            float h=(i-3)*.16f;
            V b=facing*cosf(h)+side*sinf(h);
            r.wire(23,7,[&](float s){
                float a=.87f+1.91f*s;
                return crest+b*(.279f*cosf(a))+Y*(.265f*sinf(a));
            },[&](float s){return .0039f+.0028f*sinf(PI*s);},i==0||i==6?gold:gilt);
        }
        for(int k:{-1,1}){
            V l=side*k;
            V eye=crest+facing*.068f+Y*.078f+l*.222f;
            r.oval(eye,facing*.101f,Y*.095f,l*.05f,30,ebony);
            rail([&](float u){
                return eye+l*.026f+facing*(.086f*cosf(TAU*u))+Y*(.082f*sinf(TAU*u));
            },.012f,sun,1.1f,48,9,1.22f);
            r.oval(eye+l*.042f,facing*.066f,Y*.069f,l*.04f,30,finish(rgb(0x110b1b),.65f));
            r.oval(eye+l*.078f+facing*.018f+Y*.022f,X*.014f,Y*.014f,Z*.014f,14,[&](V,V,float,float){return V(2.4f,2.3f,1.89f);});
            r.wire(24,8,[&](float u){
                float h=-.047f+.058f*u,f=.092f-.324f*u;
                float q=.257f*sqrtf(max(0.f,1-sq(f/.276f)-sq(h/.262f)));
                return crest+l*q+Y*h+facing*f;
            },[&](float f){return .021f*sqrtf(1-f);},finish(rgb(0xffdea0),.61f,1.12f));
            // Escapement mounted on either side of the breast.
            V a=pose({-.051f,-.036f,k*.277f});
            V u=axes.x,v=axes.y;
            r.oval(a,u*.206f,v*.206f,l*.04f,36,ebony);
            for(float d:{.092f,.153f,.197f})rail([&](float x){
                return a+l*.036f+(u*cosf(TAU*x)+v*sinf(TAU*x))*d;
            },d==.153f?.018f:.010f,d==.092f?brass:sun,.92f,44,8,1.16f);
            for(int j=0;j<12;j++){
                float theta=TAU*j/12+beat/4;
                V p=u*cosf(theta)+v*sinf(theta);
                bar(a+l*.038f+p*(j%2?.154f:.035f),a+l*.038f+p*.181f,.011f,brass,.86f,1.32f);
            }
            r.oval(a+l*.061f,u*.057f,v*.057f,l*.026f,24,gold);
            r.oval(a+l*.079f,u*.034f,v*.034f,l*.016f,20,finish(ruby,.93f,1.41f));
        }
        auto bill=[&](float u){
            return mix(crest,nose,u)+Y*((.048f*u-.043f)*(1-u));
        };
        r.wire(42,13,bill,[&](float u){
            return .012f+.052f*sq(1-u);
        },finish(rgb(0x1b1829),.85f));
        r.wire(42,8,[&](float u){return bill(u)+Y*(.009f+.049f*sq(1-u));},
            [&](float u){return .004f+.015f*(1-u);},gold);
        for(int i=0;i<2;i++){
            float u=.253f+i*.037f;
            V p=bill(u);
            rail([&](float f){return p+(.049f-i*.006f)*(Y*cosf(TAU*f)+side*sinf(TAU*f));},.012f,brass,.94f,26);
        }
        r.oval(nose,X*.014f,Y*.014f,Z*.014f,14,gold);
        // Folded peg feet below the brass keel, tucked back for flight.
        for(int k:{-1,1}){
            V a=pose({-.133f,-.24f,k*.09f}),b=pose({-.233f,-.298f,k*.097f}),c=pose({-.157f,-.339f,k*.089f});
            bar(a,b,.019f,bronze);bar(b,c,.016f,brass);stud(b,.029f,sun);
            for(int i=0;i<3;i++){
                r.wire(12,5,[&](float u){return c+axes.x*(.075f*u)+side*(.029f*u*(i-1))-axes.y*(.037f*sinf(2.4f*u));},
                  [&](float u){return .011f*(1-.82f*u);},gilt);
            }
        }
    }
    void tail(){
        for(int j=-2;j<=2;j++){
            V root=pose({-.461f,.036f,j*.036f});
            float f=j/2.f,lag=.19f+.057f*sinf(5*s)+.32f*press+.056f*flight;
            float angle=tilt-lag+.29f*f;
            V lenAxis=-facing*cosf(angle)-Y*sinf(angle);
            V normal=facing*sinf(angle)-Y*cosf(angle);
            float length=.575f+.236f*f*f+.045f*abs(f);
            auto edge=[&](float u,float v){
                float w=(.041f+.057f*u)*powf(max(0.f,sinf(PI*u)),.48f);
                return root+lenAxis*(u*length)+normal*(v*w-.11f*u*u)+side*(f*.102f*u+.031f*(1-v*v));
            };
            r.grid(48,10,[&](float u,float v)->Vert{
                float l=v*2-1;
                V p=edge(u,l),n=unit(cross(edge(u,l+.001f)-p,edge(u+.001f,l)-p));if(dot(n,r.eye-p)<0)n=-n;
                V hue=u>.845f?rgb(0xe8b73f):u>.764f?rgb(0x9d1537):j%2?rgb(0x12788c):rgb(0x154568);
                return {p,metal(p,n,hue,.74f)+hue*.36f};
            });
            for(float u:{-1.f,0.f,1.f})rail([&](float f){return edge(f,u);},u==0?.005f:.008f,u==0?brass:iron,.65f,29,6);
        }
    }
    // The cam pins carry both the raised foil and the glass surfaces. The wing
    // feathers articulate very slightly later than the root drive, with a small twist.
    V wing(float s,float u,int k,float phase){
        float late=phase-.363f*u-.22f*s+k*.183f;
        float pitch=.612f+.669f*sinf(late)+k*(.174f+.14f*sinf(TAU*arc))+.16f*press+.073f*flight;
        float split=.628f+.34f*cosf(late)+.094f*(k<0)-.14f*press;
        V longAxis=(-facing*cosf(pitch)+Y*sinf(pitch))*cosf(split)+side*(k*sinf(split));
        V shortAxis=(-facing*sinf(pitch)-Y*cosf(pitch));
        V back=unit(cross(longAxis,shortAxis));
        float scallop=sq(sinf(s*PI*9.f));
        float length=(1.61f-.938f*powf(max(0.f,s),1.23f)-.095f*powf(max(0.f,s),9.f))*(.939f+.061f*scallop);
        float width=.639f*s+.047f*sinf(PI*s);
        float bend=.072f*sinf(PI*u)+.123f*s*u*(1-u)+.04f*scallop;
        return pose({.091f,.186f,k*.184f})+(longAxis*length+shortAxis*width)*u+
            back*(k*u*bend)+shortAxis*(.115f*sinf(PI*u)*(2*s-.81f));
    }
    V species(float s,float u,int k){
        int id=clamp(int(s*9),0,8);
        float wave=noise(12*s+4*k,19*u)+.46f*noise(33*u-s,45*s);
        float curl=.007f*wave+.044f*sq(sinf(PI*s*9));
        float f=u+curl,slot=saw(9*s+.5f);
        V c=mix(rgb(0x049cb2),rgb(0x71e7c1),rnd(id+33));
        if(f<.335f)c=rgb(0xb82830);
        else if(f<.417f)c=rgb(0xffab17);
        else if(f<.51f)c=rgb(0x152b59);
        else if(f>.734f)c=rgb(0x254d8e);
        if(f>.764f)c=rgb(0x35253f);
        if(f>.94f)c=rgb(0xaf253d);
        if(f>.99f)c=rgb(0xffb432);
        float mark=rad((f-.867f)/.077f,slot/.305f);
        if(mark<1)c=id%3==1?rgb(0xff6a28):rgb(0xffdc63);
        if(mark<.48f)c=rgb(0xfff6b2);
        return c*(.92f+.19f*wave+.21f*noise(14*s+u,45*u));
    }
    V litGlass(float s,float u,int k,V p,float phase){
        V tint=species(s,u,k);
        if(r.control)return tint;
        V n=unit(cross(wing(s+.002f,u,k,phase)-p,wing(s,u+.002f,k,phase)-p));
        float div=saw(9*s+.5f);
        n=unit(n+axes*V(.07f*noise(17*s,9*u)+.16f*div,.081f*noise(14*u,21*s),.037f*div));
        V v=unit(r.eye-p);if(dot(n,v)<0)n=-n;
        V refl=reflect(-v,n);
        V hot=unit(V(0,.72f,.1f)-p);
        float a=fabsf(dot(n,hot));
        float trans=.54f+.34f*a+light*(.29f+.48f*a);
        float fr=q4(1-sat(dot(n,v)));
        float flare=q16(sat(dot(refl,unit(V(-.42f,.38f,.94f)))));
        float second=q16(sat(dot(refl,unit(V(.72f,.27f,.8f)))));
        return tint*(trans*(1-.46f*fr))+
            V(1,.8,.44)*(.36f*flare+1.21f*q4(flare))+
            V(.52,.92,1)*(.18f*second+.52f*q4(second)+.25f*fr);
    }
    void foil(int k,float phase){
        auto plan=[&](float s,float u){return wing(s,u,k,phase);};
        r.grid(144,96,[&](float s,float u)->Vert{
            V p=plan(s,u);return {p,litGlass(s,u,k,p,phase)};
        },[&](int i,V c,Pixel prev,float d){
            if(r.control)return c;
            transmitted[i]=d;
            int row=i-i%r.w;
            float x=clamp(float(i%r.w)+.00586f*r.w*(c.x-c.y),0.f,float(r.w-1));
            int j=min(int(x),r.w-2);
            V underneath=mix(ground[row+j],ground[row+j+1],x-j);
            return c*(.819f+.26f*underneath)+underneath*.081f;
        });
        for(float u:{.338f,.489f,.746f,.912f,1.f}){
            rail([&](float s){return plan(s,u);},u==1?.014f:.0068f,iron,.42f,136,7);
        }
        for(int j=0;j<=9;j++){
            float s=j/9.f;
            r.wire(32,8,[&](float u){return plan(s,u);},[&](float u){
                return j==0?.022f-.008f*u:j==9?.012f:.0058f+.008f*sq(1-u);
            },finish(j==0?bronze:iron,.61f));
        }
        V w=pose({.091f,.186f,k*.184f});
        stud(w,.092f,brass,.96f);
        stud(w+side*(k*.059f),.051f,sun,.97f);
    }
    #include "air.inc"
    #include "exposure.inc"
    void shoot(){
        painted();hands();shutters();bezel();key();
        ground.resize(r.buf.size());transmitted.resize(r.buf.size());
        for(size_t i=0;i<ground.size();i++)ground[i]=r.buf[i].c;
        if(!r.control)soften(ground,r.w,r.h,r.w*.00275f*ease(.42f,.72f,t)*(.84f-.22f*ease(.78,.96,t)),2);
        for(size_t i=0;i<ground.size();i++){r.buf[i].c=ground[i];transmitted[i]=-r.buf[i].d;}
        r.M=1216;
        if(light>0&&!r.control){r.shadows.assign(r.M*r.M,0);r.casting=true;}
        gears();
        r.casting=false;
        for(int y=0,k=0;y<r.h;y++)for(int x=0;x<r.w;x++,k++){
            Pixel& pix=r.buf[k];
            if(transmitted[k]==-pix.d)continue;
            V p=r.eye+r.ray(x,y)/pix.d;
            pix.c*=.43f+.35f*light;
            if(!r.control&&light>0){
                V q=r.pane(p);
                float lum=ease(R,R-.11f,rad(q.x,q.y))*ease(gap+.047f,gap-.045f,fabsf(q.x));
                if(lum>0){
                    V c=tile(q.x,q.y,true)*tracks(q);
                    float l=r.shadow(p);
                    pix.c+=c*(.31f+1.03f*pix.c)*(lum*light*(.08f+1.29f*l));
                }
            }
            ground[k]=pix.c;
        }
        exposure();
        dust();shafts();
        // Warm transmitted light, cool unlit metal in the clock case.
        for(Pixel& px:r.buf){
            float y=dot(px.c,V(.29f,.57f,.14f));
            float cool=1-ease(.035f,.46f,y);
            px.c=px.c*mix(white,V(.83f,.96f,1.18f),cool)+V(.004f,.011f,.023f)*cool;
        }
        r.print(.25f,.164f,.009f,.80f);
    }
};
