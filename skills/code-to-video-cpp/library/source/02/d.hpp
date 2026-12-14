#pragma once
// A narrow torch sweeps a tart. Integrating its heat in the same coordinates
// as the blue flame leaves a permanent trace on every exposed ridge of foam.
namespace Fire {
enum Material {Frost=1,Crust,Lemon,Plate,Burner,Nozzle,Bore,Crumb};
struct Jet {
    V origin,dir,across;
    float flare;
    Jet(float t=0){
        float x=-2.115f+4.69f*t-.134f*sinf(2*pi*t+.28f);
        // Briefly linger on the tall central kiss, then hurry off it.
        // The same continuous hand path drives the nozzle, flame and oven.
        float dwell=bell((t-.527f)/.106f);
        x-=4.67f*(t-.527f)*dwell;
        float a=.737f+.081f*sinf(9.61f*t)+.029f*dwell;
        float z=.385f+.067f*cosf(t*6.6f)+.054f*dwell;
        float lift=.704f*smooth(.78f,1.025f,t);
        V target={x,.653f+lift,z};
        dir={sinf(a),-cosf(a),0};
        across={cosf(a),sinf(a),0};
        origin=target-dir*(.944f+.043f*sinf(t*11.f));
        flare=1-smooth(.84f,.971f,t);
    }
    float centre(float y)const{return origin.x+(y-origin.y)*dir.x/dir.y;}
};
struct Oven {
    // The grid tracks integrated exposure. The foam shader applies local
    // incidence, ridge shelter and moisture thresholds afterwards.
    static constexpr int X=120,Y=31,Z=46;
    static constexpr float sx=5.28f/(X-1),sy=1.42f/(Y-1),sz=2.26f/(Z-1);
    vector<float> grid;
    int step=-1;
    Oven():grid(X*Y*Z){}
    void preheat(float t){
        int last=int(t*143+.5f);
        while(step<last){
            ++step;
            Jet j(step/143.f);
            for(int k=0;k<Z;k++){
                float z=k*sz-1.08f;
                float spread=expfast(-sq((z-j.origin.z)/.523f));
                if(spread<.003f)continue;
                for(int v=0;v<Y;v++){
                    float y=v*sy-.16f;
                    float x0=j.centre(y);
                    float power=j.flare*.059f*spread*smooth(-.025f,.387f,y)*(1-smooth(1.27f,1.986f,(y-j.origin.y)/j.dir.y));
                    for(int u=0;u<X;u++){
                        float x=u*sx-2.64f;
                        grid[(k*Y+v)*X+u]+=power*expfast(-sq((x-x0)/.312f));
                    }
                }
            }
        }
    }
    float sample(V p)const {
        float x=(p.x+2.64f)/sx,y=(p.y+.16f)/sy,z=(p.z+1.08f)/sz;
        if(x<0||x>=X-1||y<0||y>=Y-1||z<0||z>=Z-1)return 0;
        int i=int(x),j=int(y),k=int(z);
        x-=i;y-=j;z-=k;
        const float *g=&grid[(k*Y+j)*X+i];
        auto plane=[&](int q){return mix(mix(g[q],g[q+1],x),mix(g[q+X],g[q+X+1],x),y);};
        return mix(plane(0),plane(X*Y),z);
    }
};
struct Take {
    Set s;
    Jet jet;
    float time;
    V key;
    vector<V> tips,feet;
    vector<V> gas;
    int gw,gh;
    static constexpr float centreZ=-.852f,R=2.572f;
    void tart(){
        // The uneven upper edge and ribbed wall share the same mould.
        auto edge=[](float a){
            float groove=.041f*powf(.5f+.5f*cosf(a*68.f),.72f);
            return R+groove+.021f*(noise(6*cosf(a),6*sinf(a))-.5f);
        };
        s.patch(1108,39,Crust,[&](float i,float j){
            float a=i*tau;
            float r=edge(a)-.098f*sq(1-j)-.028f*smooth(.901f,1.f,j);
            float rough=noise(427*i,j*14.f)-.5f;
            float h=-.517f+.474f*j+.034f*rough+.021f*noise(i*123,j*11);
            r+=.024f*rough;
            return Vertex({cosf(a)*r,h,centreZ+sinf(a)*r});
        },true);
        s.patch(1108,18,Crust,[&](float i,float j){
            float a=tau*i;
            float r=mix(edge(a)-.028f,R-.161f,j);
            float h=-.043f+.034f*(noise(427*i,14.f)-.5f)+.021f*noise(i*123,11)+.035f*sinf(pi*j)-.009f*j;
            return Vertex({cosf(a)*r,h,centreZ+sinf(a)*r});
        },true);
        s.patch(512,93,Lemon,[&](float i,float j){
            float a=tau*i;
            float r=(R-.072f)*j;
            V p={cosf(a)*r,-.009f+.021f*expfast(-sq((j-.942f)*22)),sinf(a)*r+centreZ};
            p.y+=.011f*(noise(p.x*16,p.z*16)-.5f)-.113f*smooth(.969f,1.f,j);
            return Vertex(p);
        },true);
        s.patch(480,36,Plate,[&](float i,float j){
            float a=tau*i,r=3.22f*j;
            float h=-.52f+.084f*smooth(.784f,.948f,j)-.063f*smooth(.976f,1.f,j);
            return Vertex({cosf(a)*r,h,centreZ+sinf(a)*r});
        },true);
        Dice rng(1421);
        for(int k=0;k<730;k++){
            float a=rng(.47f,2.68f),z=rng();
            float size=.003f+.017f*cube(rng());
            float r=edge(a)-.09f*sq(1-z);
            V p={r*cosf(a),-.513f+.459f*z,centreZ+r*sinf(a)};
            if(k%5==0) p={r*cosf(a),-.012f,centreZ+r*sinf(a)-rng(.005f,.12f)};
            s.patch(6,4,Crumb,[&](float i,float j){
                float u=tau*i,v=pi*j;
                V n={cosf(u)*sinf(v),cosf(v),sinf(u)*sinf(v)};
                return Vertex(p+n*(size*(.69f+noise(n*3.1f)*.6f)));
            },true,true,false);
        }
    }
    void kiss(V base,float radius,float height,float bend,int id,const Oven& oven,bool main){
        Dice d(id*5317+3821);
        float start=d(0,tau),twist=d(.938f,1.75f),peak=d(.19f,.32f);
        int lobes=main?(id%2==0?7:8):6;
        float wave=d(0,tau);
        // A piping bag can twist back at release. Keep the foot seated
        // while giving successive peaks their own height and silhouette.
        float curlBack=d(-.63f,.66f);
        float scale=d(.83f,1.16f);
        if(!main)twist*=id%3==0?-.74f:1.f;
        auto foam=[&](float i,float v){
            float u=i*tau;
            float b=1-v;
            float h=v;
            float smoothCorner=sin(pi*v);
            float crest=.5f+.5f*cosf(float(lobes)*u);
            float fold=powf(crest,.638f)-.527f;
            float s1=1.f+.036f*sinf(3*u+wave)+.024f*sinf(5*u-v*4.77f);
            float grow=.934f+.105f*smooth(0.f,.123f,v)-.181f*smooth(.26f,.51f,v);
            float profile=grow*(1-smooth(.238f,1.064f,v))+.051f*sqrtf(sat(b));
            profile*=1-.197f*expfast(-sq(v/.059f));
            profile*=sqrtf(smooth(0.f,.039f,b));
            float width=radius*profile*(1.f+.285f*fold)*s1;
            float phi=u+start+twist*(.44f*sq(v)+.56f*v)+.022f*sinf(5*v+2*u+wave);
            float lean=powf(v,4.25f)*radius*peak*2.04f*scale;
            float release=bend+curlBack*smooth(.63f,1.f,v);
            float crook=radius*.143f*sinf(4.51f*v);
            float x=cosf(phi)*width+cosf(release)*lean+cosf(bend+1.91f)*crook;
            float z=sinf(phi)*width+sinf(release)*lean+sinf(bend+1.91f)*crook;
            float y=height*h-.047f+height*.033f*smoothCorner*sinf(2*u+wave);
            y-=height*.095f*powf(v,9.f);
            V p=base+V(x,y,z);
            float dose=oven.sample(p);
            // A brief pressure dip travels ahead of irreversible shrinkage.
            float distance=jet.centre(p.y)-p.x;
            float gust=jet.flare*expfast(-sq(distance/.246f)-sq((p.z-jet.origin.z)/.403f));
            float curl=smooth(.51f,1.f,v)*height;
            float set=control?0.f:smooth(.175f,.884f,dose);
            p.x+=curl*(.073f*gust+.031f*set);
            p.y-=curl*(.047f*gust+.074f*set);
            p.z+=.009f*curl*set*sinf(4*phi+wave)*smooth(1.f,.93f,v);
            return Vertex(p,{v,crest,dose});
        };
        s.patch(main?146:78,main?76:49,Frost,foam,true);
        if(main)tips.push_back(foam(.5f,1).p);
        feet.push_back({base.x,radius,base.z});
    }
    void pipe(const Oven &oven){
        Dice d(5127);
        int id=0;
        for(int j=0;j<5;j++){
            float z=.353f-.726f*j;
            for(int k=-3;k<=3;k++){
                float x=.799f*k+(j%2?.36f:0.f);
                float dist=sqrtf(x*x+sq(z-centreZ));
                if(dist>2.197f)continue;
                float r=d(.421f,.483f);
                float angle=d(-pi,pi);
                float height=d(.732f,1.049f);
                if(j==0){
                    angle=std::array<float,7>{2.6f,2.94f,.984f,.49f,2.18f,-.28f,.58f}[k+3];
                    height=std::array<float,7>{.85f,.82f,.907f,1.087f,.979f,.918f,.822f}[k+3];
                    r=abs(k)>=2?.411f:.451f;
                    if(abs(k)>=2)x*=.974f;
                }
                kiss({x+d(-.057f,.037f),.012f,z+d(-.051f,.048f)},r,height,angle,++id,oven,j==0);
            }
        }
        for(int i=0;i<7;i++){
            float a=.994f+i*.192f+.018f*sinf(3.818f*i);
            V p={2.128f*cosf(a),-.004f,2.128f*sinf(a)+centreZ};
            float bend=std::array<float,7>{.38f,2.69f,1.43f,-.58f,3.12f,.22f,2.39f}[i];
            kiss(p,.224f+.021f*sinf(i*9.f),d(.321f,.455f),bend,++id,oven,false);
        }
    }
    void burner(){
        auto ring=[&](float i,float y,float r){
            float a=tau*i;
            return jet.origin-jet.dir*y+(jet.across*cosf(a)+V(0,0,sinf(a)))*r;
        };
        // Dark steel, a rolled brass lip and a recessed orifice.
        s.patch(84,282,Burner,[&](float i,float j){
            float y=1.74f*j;
            float r=.116f+.004f*smooth(.019f,.027f,y)+.017f*smooth(.36f,.39f,y);
            r+=.0037f*sq(sinf(86.f*y))*smooth(.08f,.12f,y)*smooth(.32f,.28f,y);
            return Vertex(ring(i,y,r),{i,y,0});
        },true);
        s.patch(76,8,Nozzle,[&](float i,float j){
            float r=mix(.083f,.118f,j);
            return Vertex(ring(i,-.005f*sinf(pi*j),r),{i,j,0});
        },true);
        s.patch(76,10,Bore,[&](float i,float j){return Vertex(ring(i,.041f*j,.083f*(1-j)),{i,j,0});},true);
    }
    static V reflections(V r){
        float key=expfast(-sq((r.x-.581f)/.29f)-sq((r.y-.627f)/.238f)-sq((r.z+.49f)/.395f));
        float sw=expfast(-sq((r.x+.381f)/.401f)-sq((r.y-.36f)/.106f)-sq((r.z-.86f)/.41f));
        float fill=expfast(-sq((r.x+.78f)/.24f)-sq((r.y-.176f)/.382f)-sq((r.z+.57f)/.326f));
        return V(1.15f,.706f,.376f)*key+V(.913f,.895f,.864f)*sw+V(.462f,.67f,1.16f)*fill;
    }
    V shade(const Hit &hit,V ray)const{
        if(hit.m==0){
            float u=ray.x,v=ray.y;
            V c=V(.008f,.006f,.007f)+V(.012f,.036f,.061f)*expfast(-sq((u+.24f)/.212f)-sq((v+.062f)/.193f));
            c+=V(.226f,.084f,.025f)*expfast(-sq((u-.234f)/.195f)-sq((v+.104f)/.116f));
            return c;
        }
        V p=s.camera.origin+ray*hit.z,v=-unit(ray),n=unit(hit.n),q=hit.q;
        if(dot(n,v)<0)n=-n;
        V r=refl(-v,n);
        float nv=sat(dot(n,v));
        float vis=s.lit(p+n*.008f,2.53f,.015f);
        float a=sat(dot(n,key)),f=sat(dot(n,V(-.758f,.387f,.421f)));
        float direct=.19f+.29f*f+1.35f*a*vis;
        V light=V(.083f,.062f,.052f)+V(.169f,.213f,.287f)*f+V(1.f,.819f,.666f)*a*vis;
        float edge=powf(1-nv,3.3f);
        int index=int(&hit-s.g.data());
        float occ=s.surround(index%s.W,index/s.W,hit.z,n,.274f);
        if(hit.m==Frost){
            float x=p.x+.43f*p.y,z=p.z-.77f*p.y;
            float grain=noise(x*234.f,z*227.f)-.5f,fine=noise(x*85.f,z*71.f)-.5f;
            float flecks=noise(x*23.f,z*19.f)-.5f;
            float pits=smooth(.367f,.479f,fine)*smooth(.026f,.37f,grain);
            float local=.81f+.35f*sat(dot(n,-jet.dir));
            float heat=q.z*local*(.343f+.977f*sat(q.x*1.54f))*(.545f+.688f*q.y);
            heat*=1+.246f*grain+.332f*fine+.36f*flecks;
            if(control)heat=0;
            V c=V(1.f,.904f,.765f);
            c=mix(c,V(.922f,.446f,.111f),smooth(.145f,.481f,heat));
            c=mix(c,V(.443f,.097f,.021f),smooth(.384f,.809f,heat));
            c=mix(c,V(.109f,.021f,.005f),smooth(.748f,1.37f,heat));
            float plume=jet.centre(p.y);
            float now=jet.flare*expfast(-sq((p.x-plume)/.487f)-sq((p.z-jet.origin.z)/.514f))*smooth(.046f,.711f,p.y);
            V blue=V(.023f,.259f,1.257f)*now*(.23f+.8f*sat(dot(n,-jet.dir)));
            V red=V(1.196f,.241f,.017f)*now*smooth(.164f,.577f,heat);
            V silk=reflections(r)*(.073f+.33f*edge+.06f*smooth(.146f,.768f,heat));
            V bounce=V(.207f,.126f,.075f)*sat(n.y*.58f+.42f);
            float rillet=.72f+.286f*q.y;
            V diffuse=(light+bounce+blue)*c*rillet+red;
            diffuse*=1.f+.105f*grain+.095f*fine-.35f*pits;
            return (diffuse+silk)*(.345f+.655f*occ)+V(1,.618f,.387f)*(edge*.081f*vis);
        }
        if(hit.m==Lemon){
            float distance=1.e5f;
            for(V centre:feet)
                distance=min(distance,sqrtf(sq(centre.x-p.x)+sq(centre.z-p.z))-.98f*centre.y);
            float contact=.117f+.883f*smooth(-.061f,.148f,distance);
            V c=V(1.128f,.423f,.024f);
            return (c*(.37f+direct*.69f)+reflections(r)*.474f)*contact*(.36f+.64f*occ);
        }
        if(hit.m==Crust||hit.m==Crumb){
            float g=noise(p*75),f=noise(p*21);
            V crust=mix(V(.239f,.041f,.006f),V(.957f,.416f,.067f),sat(.86f*f+.564f*g-.186f));
            return crust*(direct+.194f)*(.45f+.55f*occ)+reflections(r)*.14f;
        }
        if(hit.m==Plate)return V(.017f,.025f,.031f)*direct+reflections(r)*.241f;
        if(hit.m==Bore)return V(.022f,.217f,.557f);
        float w=.5f+.5f*cosf(q.x*tau*3.f-.47f);
        float strip=expfast(-sq((w-.806f)/.127f));
        float blue=smooth(.116f,.0f,q.y);
        V steel=hit.m==Nozzle?V(.975f,.446f,.116f):V(.252f,.216f,.183f);
        return steel*(.106f+.43f*w+strip)+reflections(r)*.69f+V(.067f,.42f,1.223f)*blue;
    }
    V volume(V ray,float depth) const {
        V eye=s.camera.origin;
        float centre=(jet.origin.z-eye.z)/ray.z;
        V at=eye+ray*centre;
        float h=dot(at-jet.origin,jet.dir);
        float lateral=dot(at-jet.origin,jet.across);
        V sum;
        if(h>-.19f&&h<2.134f&&abs(lateral)<.586f&&depth>centre-.49f&&jet.flare>.004f){
            float end=min(centre+.504f,depth);
            for(float z=centre-.49f;z<end;z+=.025f){
                V p=eye+ray*z-jet.origin;
                float a=dot(p,jet.dir),r=dot(p,jet.across);
                if(a<0||a>2.015f)continue;
                float wind=noise(V(r*8+3,p.z*7,a*3-time*29))-.5f;
                float curl=noise(V(r*16+4,p.z*15,a*7-time*61))-.5f;
                float ripple=(wind+.63f*curl)*a;
                float r2=sqrtf(sq(r+.165f*ripple)+sq(p.z-.056f*wind*a));
                float edge=.076f+.084f*a+.066f*ripple;
                float outer=expfast(-sq((r2-edge)/(.016f+.039f*a)))*(1-smooth(.586f,1.74f,a+.56f*wind+.19f*curl));
                float innerRadius=.061f*(1-a/.559f);
                float inner=expfast(-sq((r2-innerRadius)/(.011f+.005f*a)))*(1-smooth(.435f,.642f,a));
                float fall=smooth(.004f,.195f,a);
                float halo=expfast(-sq(r2/(.188f+.061f*a)))*(1-smooth(.398f,1.93f,a))*fall;
                outer*=.164f+.836f*fall;
                float streak=expfast(-sq((r2-edge*.68f)/.016f))*(1-smooth(.26f,1.43f,a+.48f*wind))*(.51f+.92f*curl);
                V glow=V(.026f,.22f,1.4f)*outer+V(.259f,2.62f,4.71f)*inner+V(.026f,.049f,.25f)*halo+V(.067f,.179f,.58f)*streak;
                sum+=glow*(.091f*jet.flare*(.945f+.732f*wind+.471f*curl)*smooth(.582f,.484f,abs(lateral))*smooth(-.012f,.055f,a));
            }
        }
        for(size_t i=0;i<tips.size();i++){
            V tip=tips[i];
            float dx=jet.centre(tip.y)-tip.x;
            float intensity=smooth(-.208f,.091f,dx)*(1-smooth(.103f,.824f,dx))*jet.flare;
            float smoke=smooth(.088f,.595f,dx)*(1-smooth(1.62f,3.41f,dx));
            if(smoke>.001f){
                float plane=(tip.z-eye.z)/ray.z;
                V offset=eye+ray*plane-tip;
                if(offset.y>-.037f&&offset.y<1.47f&&abs(offset.x)<.737f&&depth>plane-.24f){
                    float far=min(plane+.243f,depth);
                    for(float z=plane-.216f;z<far;z+=.038f){
                        V p=eye+ray*z-tip;
                        float rise=max(p.y,0.f);
                        float adv=rise-6.36f*time;
                        float curl=noise(V(4.23f*p.x+23*i,3.78f*adv,4.21f*p.z))-.5f;
                        float eddy=noise(V(10.71f*p.x+6*i,9.81f*adv,9.83f*p.z))-.5f;
                        float radius=.031f+.116f*rise;
                        float w=p.x-rise*(.16f+.39f*curl+.095f*eddy)-.071f*sinf(10*adv+2*i)*sat(rise*2.4f);
                        float v=p.z-rise*(.23f*eddy+.12f*curl);
                        float g=expfast(-(w*w+v*v)/sq(radius))*(.74f+.71f*eddy+.276f*curl);
                        float opacity=g*smoke*smooth(.0f,.074f,rise)*(1-smooth(.423f,1.13f,rise));
                        sum+=V(.149f,.161f,.169f)*(.118f*opacity);
                    }
                }
            }
            if(intensity<.005f)continue;
            // The prolonged central exposure releases a taller tongue of
            // burning sugar above the blue cone before the jet moves on.
            float linger=bell((time-.545f)*15.f)*bell((tip.x-.23f)*3.75f);
            float hit=(tip.z-eye.z)/ray.z;
            V sample=eye+ray*hit;
            if(sample.y<tip.y-.27f||sample.y>tip.y+.8f||abs(sample.x-tip.x)>.49f||hit-.281f>depth)continue;
            float end=min(hit+.209f,depth);
            for(float z=hit-.224f;z<end;z+=.031f){
                V p=eye+ray*z-tip;
                float t=(p.y+.106f)/(.251f+(.274f+.144f*linger)*intensity);
                if(t<0||t>1.17f)continue;
                float twist=noise(V(p.x*7.36f+21*i,p.y*6.44f-time*21,p.z*9.f))-.5f;
                float ripple=noise(V(p.x*14.f+2*i,p.y*14.f-time*39,p.z*13.f))-.5f;
                float r=sqrtf(sq(p.x-(.29f*twist+.239f)*t)+sq(p.z+.147f*twist*t));
                float width=(.092f+.051f*twist+.025f*ripple)*sat(1.115f-t+.32f*twist);
                float dew=expfast(-sq(r/(width+.001f)))*smooth(.0f,.211f,t)*smooth(1.16f,.39f,t+.18f*ripple);
                sum+=V(2.62f,.486f,.018f)*(dew*(.237f+.10f*linger)*intensity*(1.f+twist));
            }
        }
        return sum;
    }
    void bakeGas(int w,int h){
        gw=max(2,w*2/3);gh=max(2,h*2/3);
        gas.resize(gw*gh);
        for(int y=0;y<gh;y++)for(int x=0;x<gw;x++){
            float u=(x+.5f)/gw,v=(y+.5f)/gh;
            V ray=s.camera.ray(u-.5f,(.5f-v)*gh/gw);
            float d=s.g[int(v*s.H)*s.W+int(u*s.W)].z;
            gas[y*gw+x]=volume(ray,d);
        }
    }
    V expose(int k)const{
        float u=clamp(((k%s.W)+.5f)*gw/s.W-.5f,0.f,gw-1.001f);
        float v=clamp(((k/s.W)+.5f)*gh/s.H-.5f,0.f,gh-1.001f);
        int x=int(u),y=int(v);u-=x;v-=y;
        const V *c=&gas[x+y*gw];
        V light=mix(mix(c[0],c[1],u),mix(c[gw],c[gw+1],u),v);
        return light;
    }
    void draw(int w,int h,float t){
        time=t;jet=Jet(t);
        static Oven oven;
        oven.preheat(t);
        key=unit({.66f,.673f,-.491f});
        s.setup(w*2,h*2,872);
        float sweep=smooth(-.089f,1.117f,t);
        V eye={-1.306f+2.766f*sweep,1.19f+.516f*sweep,5.712f};
        V target={-.935f+1.956f*sweep,.598f-.187f*sweep,.392f};
        s.camera.aim(eye,target,3.371f+.896f*sweep,-.037f+.046f*t,.024f);
        s.key.aim(key*8.f,V(),6.f,.0f,0,true);
        tart();pipe(oven);burner();bakeGas(w,h);
        Film film(w,h);
        film.vignette=.317f;film.exposure=.815f;film.bloom=.161f;film.limit=.0059f*w;film.pupil=65;
        film.atmosphere.resize(w*h);
        for(int y=0;y<h;y++)for(int x=0;x<w;x++)film.atmosphere[y*w+x]=expose((y*2)*s.W+x*2);
        photograph(s,film,[&](const Hit& h,V ray){return shade(h,ray);});
    }
};
}
