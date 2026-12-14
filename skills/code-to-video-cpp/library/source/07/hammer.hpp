// Forge in two heats. The drawn iron, the flying scale and the spill on
// the dies share one press stroke. Distances in metres, clock in frames.
namespace hammer {
enum Surface {Air,Iron,Oil,Oxide,Milled,Brass,Bolt,Beam,Pane,Hot,Anvil,Jack,Tong};
struct Stroke {
    float frame,feed,h,oldload,newload,flash,shock,rise;
    static constexpr float first=36,second=99,advance=1.67f,stock=.96f,pressed=.57f;
    Stroke(float f):frame(f){
        feed=-.61f*(1-s(-10,22,f))+advance*s(53,84,f);
        oldload=s(first,first+3,f);newload=s(second,second+3,f);
        float k=f<71?first:second;
        float t=f-k;
        float fall=clampf(1+t/20.f);
        float kick=max(0.f,t-3.f);
        rise=s(3,31,t);
        h=(stock-pressed)*(1-s(0,3,t))+pressed+1.57f*(1-fall*fall)+1.96f*rise;
        h+=.122f*sinf(kick*.97f)*expf(-kick*.215f);
        h=max(h,pressed);
        flash=pulse(t,3.2f,4.2f)*(k==first?.94f:1.21f);
        shock=t>1?sinf((t-1)*1.4f)*expf(-(t-1)*.26f):0;
    }
    float load(float u)const{
        return max(oldload*s(1.045f,.838f,fabsf(u)),newload*s(1.045f,.838f,fabsf(u+advance)));
    }
    float height(float u)const{return stock-(stock-pressed)*load(u);}
    float half(float u)const{return .534f*powf(stock/height(u),.88f);}
};
void billet(Scene& scene,const Stroke& q){
    constexpr int nx=130,ns=48;
    constexpr float a=-4.95,b=1.62;
    array<V,ns> old{},now{};
    for(int i=0;i<=nx;i++){
        float u=mix(a,b,i/float(nx)),end=s(b-.135f,b,u)+s(a+.135f,a,u);
        float h=q.height(u),w=q.half(u);
        for(int j=0;j<ns;j++){
            float ang=tau*j/ns;
            auto bevel=[](float v){return copysignf(powf(fabsf(v),.235f),v);};
            float yy=bevel(sinf(ang)),zz=bevel(cosf(ang));
            V p(u,(yy+1)*.5f,zz);
            float grit=.009f*noise(p*11)+.007f*noise(p*4);
            V k(u+q.feed+.019f*noise(p*3),h*.5f+yy*(h*.5f-end*.075f+grit),zz*(w-end*.093f+grit));
            now[j]=k;
        }
        for(int j=0;j<ns;j++){
            int l=(j+1)%ns;
            if(i)scene.quad(old[j],now[j],now[l],old[l],Hot);
            if(i==0||i==nx)scene.tri(V(u+q.feed,h*.5,0),now[j],now[l],Hot);
        }
        old=now;
    }
}
void nut(Scene& sc,V p,float r,int m=Bolt,V n=Z){
    sc.cyl(p-n*.008f,p+n*(r*.2),r*1.34f,Oil,12);
    sc.cyl(p+n*(r*.19),p+n*r,r,m,6,true);
    sc.cyl(p+n*(r*.98),p+n*r*1.26f,r*.57f,Iron,10);
}
void structure(Scene& sc,const Stroke& q){
    // Massive lower bolster and the dark tapered foot, with pressed steel lips.
    sc.stone({0,-1.56,0},{3.67,1.9,3.07},.115,Iron);
    sc.stone({0,-.724,0},{3.78,.24,3.19},.05,Oxide);
    sc.stone({0,-.474,0},{2.94,.384,2.63},.055,Oil);
    sc.stone({0,-.301,0},{2.52,.102,2.32},.015,Milled);
    sc.stone({0,-.14,0},{2.28,.28,2.07},.047,Anvil);
    for(int side:{-1,1}){
        for(float x:{.63f,.99f,1.35f})nut(sc,{x*side,-.731,1.596},.057);
        sc.stone({side*1.29f,-.191,.025},{.226,.173,2.363},.025,Iron);
        sc.stone({side*1.34f,-.903,1.665},{.173,.62,.226},.02,Oil);
        nut(sc,{side*1.34f,-.903,1.77},.069,Milled);
        for(float z:{-.91f,-.34f,.34f,.91f})nut(sc,{1.841,-1.05,z},.063,Bolt,X);
    }
    float d=q.h;
    sc.stone({0,d+.158f,0},{1.65,.316,2},.044,Anvil);
    sc.stone({0,d+.352f,0},{1.946,.144,2.15},.027,Oxide);
    sc.stone({0,d+.48f,0},{2.11,.186,2.39},.041,Oil);
    sc.stone({0,d+1.16f,0},{2.57,1.221,2.54},.147,Iron);
    sc.stone({0,d+1.81f,0},{2.805,.235,2.697},.04,Milled);
    sc.stone({0,d+1.953f,0},{2.615,.075,2.61},.015,Oil);
    sc.stone({0,d+2.34f,0},{2.31,.771,2.246},.105,Iron);
    sc.cyl({0,d+2.713f,0},{0,d+2.92f,0},1.091,Oil,36);
    sc.cyl({0,d+2.881f,0},{0,9,0},.81,Jack,36);
    for(int i=-4;i<=4;i++){
        for(float y:{.721f,1.541f})nut(sc,{i*.249f,d+y,1.27},.051);
        nut(sc,{1.285,d+.802f,i*.247f},.047,Bolt,X);
    }
    for(int j:{-1,1}){
        sc.stone({j*.816f,d+1.148f,1.323},{.113,.579,.154},.015,Oil);
        for(float y:{.962f,1.317f})nut(sc,{j*.816f,d+y,1.399},.043,Brass);
        sc.stone({j*1.183f,d+.507f,-.045},{.177,.227,2.124},.031,Oil);
        nut(sc,{j*1.183f,d+.507f,1.017},.062,Milled);
        // Twin travelling guides slide on long exposed columns.
        float x=j*1.84f;
        sc.stone({j*1.54f,d+1.356f,-1.346},{.84,.72,1.22},.052,Iron);
        sc.cyl({x,d+.94f,-1.603},{x,d+1.75f,-1.603},.39,Oil,24);
        sc.cyl({x,d+1.74f,-1.603},{x,d+1.84f,-1.603},.413,Milled,24);
        sc.cyl({x,d+.881f,-1.603},{x,d+.964f,-1.603},.418,Brass,24);
        sc.cyl({x,-2.2,-1.603},{x,8.5,-1.603},.251,Jack,28);
        sc.cyl({x,-2.4,-1.603},{x,-.126,-1.603},.438,Iron,24);
    }
    // Clamp engaging the trailing end of the billet.
    float x=q.feed-3.53f;
    for(int j:{-1,1}){
        V jaw(x-.526f,.47,j*.682f);
        sc.stone(jaw,{1.23,.83,.322},.076,Tong);
        sc.beam({x-.89f,.47,j*.692f},{x-2.22f,.47,j*.396f},.44,.39,Iron);
        for(float u:{-.92f,-.563f,-.21f})nut(sc,{x+u,.467,.847f*j},.088,Iron,Z*j);
    }
    sc.cyl({x-5,.47,0},{x-1.78f,.47,0},.47,Oil,24);
}
void factory(Scene& sc){
    // A receding nave of roof trusses, transoms and distant tall windows.
    sc.box({0,-3.05,0},{96,.21,96},Beam);
    sc.box({0,6,-16.5},{92,21,.35},Beam);
    for(int i=-6;i<=5;i++){
        V w(i*4.22f,3.651f,-16.187f);
        sc.box(w,{3.85,7.5,.115},Pane);
        for(int j=-3;j<=3;j++)sc.box(w+X*(j*.493f)+Z*.083f,{.053,7.62,.06},Beam);
        for(int j=-5;j<=5;j++)sc.box(w+Y*(j*.667f)+Z*.103f,{3.85,j==0?.18f:.061f,.092},Beam);
    }
    for(int i=-4;i<=3;i++){
        float a=6.52f*i+1;
        sc.box({a,4,-10.5},{.49,17,.53},Beam);
        for(float k:{-1.f,1.f}){
            sc.box({a+k*.242f,4,-10.5},{.113,17,.81},Beam);
            sc.beam({a,2.3,-10.5},{a+2.771f*k,5.5,-10.5},.195,.34,Beam);
        }
        for(int j=0;j<4;j++){
            V l(a+1.63f*j,4.377,-10.5);
            sc.beam(l,l+V(.81,1.19,0),.081,.16,Beam);
            sc.beam(l+V(1.63,0,0),l+V(.81,1.19,0),.081,.16,Beam);
        }
    }
    for(float y:{4.32f,5.51f,1.02f,.77f})sc.box({0,y,-10.5},{66,.15,.4},Beam);
    for(int j=0;j<4;j++){
        float x=-3.81f-j*.276f;
        sc.cyl({x,-3,-5},{x,8,-5},.099f,Oil,12);
        for(float y:{.23f,2.45f,2.56f,4.1f})sc.cyl({x,y,-5},{x,y+.084f,-5},.14f,Oxide,12);
    }
    for(int i:{-1,1}){
        float x=i*2.54f;
        sc.box({x,3,-2.64},{.38,14,.71},Iron);
        for(float k:{-.4f,.4f})sc.box({x,3,-2.64f+k},{.73,14,.125},Oil);
        for(int j=-8;j<15;j++){
            nut(sc,{x+.251f,j*.33f,-2.171f},.048);
            nut(sc,{x-.251f,j*.33f,-2.171f},.048);
        }
        sc.beam({x*1.93f,-2.51f,-2.64},{x,4.91,-2.64},.385,.571,Oxide);
    }
    for(int j=-3;j<3;j++){
        float a=5.9f*j+.64f;
        V p(a,-2.9,-8.3f);
        sc.cyl(p,p+Y*3.3f,.82f,Beam,24);
        for(int i=0;i<4;i++)sc.cyl(p+Y*(.2f+i*.99f),p+Y*(.27f+i*.99f),.869f,Oil,24);
        sc.tube(p+Y*3.27f,p+Y*3.67f,.818f,.415f,Iron,24);
        sc.cyl(p+Y*3.66f,p+Y*4.15f,.279f,Beam,20);
        for(int k:{-1,1})sc.cyl(p+V(.28f*k,.02f,1),p+V(.28f*k,5.34f,1),.031f,Oil,8);
        for(int i=0;i<20;i++)sc.cyl(p+V(-.29f,.26f*i,1),p+V(.29f,.26f*i,1),.021f,Oil,8);
    }
    for(int i=0;i<4;i++){
        float x=i<2?-5.32f+.25f*i:5.44f-.25f*i;
        float z=i<2?-1.35f:-4.75f;
        for(int j=0;j<39;j++){
            V c(x,-2.1f+j*.182f,z);
            sc.hoop(c,j%2?unit(V(.87,0,.5)):unit(V(.5,0,-.87)),.068,.021,Oil,12,5,1.75f);
        }
    }
}
V blackbody(float t){
    float f=max(0.f,t);
    return V(3.81f*sq(f),1.84f*sq(max(0.f,f-.27f)),1.14f*sq(max(0.f,f-.64f)));
}
V shade(const Screen& film,int x,int y,const Stroke& q){
    auto pix=film.px[y*film.w+x];
    if(!pix.mat)return {.152,.235,.273};
    V p=film.at(x,y),eye=unit(film.cam.eye-p),n=unit(pix.n);
    if(dot(n,eye)<0)n=-n;
    V k=p;
    if(pix.mat==Hot){
        float u=p.x-q.feed;
        k=V(u,p.y/q.height(u),p.z/q.half(u));
        // Invert the axial forging jitter before following a scale flake
        // through a shoulder. Small x errors turn into long streaks there.
        for(int j=0;j<2;j++){
            u=p.x-q.feed-.019f*noise(k*3);
            k=V(u,p.y/q.height(u),p.z/q.half(u));
        }
        float strain=s(.04f,.49f,fabsf(q.load(u+.046f)-q.load(u-.046f)));
        float ox=noise.fb(k*V(2.21f,9.8f,7.3f));
        float flakes=noise(k*V(10,41,24)),fine=noise(k*V(34,81,59));
        float edges=s(.93,1.f,fabsf(k.z))+.8f*s(.38f,.5f,fabsf(k.y-.5f));
        float crust=s(.214f,.453f,ox+flakes*.29f+fine*.132f+edges*.095f-.127f*q.load(u));
        if(strain>.001f){
            // Retain some axial fibres, but split the cooler scale where
            // it is stretched over the new die shoulder.
            V face(u,p.y,p.z);
            float tear=noise.fb(face*V(6.4f,17.9f,21.f));
            float broken=noise(face*V(35.f,42.6f,33.f));
            float split=s(.078f,.441f,.28f*flakes+.51f*ox+.53f*tear+.19f*broken);
            crust=mix(crust,split,.82f*strain);
        }
        float heat=1.099f+.183f*ox+.078f*flakes+.037f*fine-.243f*edges;
        heat-=s(.32f,.006f,k.y)*.197f;
        heat+=s(.82f,.98f,k.y)*.099f;
        heat+=q.load(u)*.082f+q.flash*.331f*gauss(p.x*.77f);
        heat-=s(.84f,1.66f,u)*.14f+s(-1.91f,-3.7f,u)*.544f;
        if(u>1.558f)heat+=.22f*s(1.558f,1.607f,u);
        heat*=1-.877f*crust;
        return blackbody(heat)+V(.03f,.007f,.004f);
    }
    if(pix.mat==Pane){
        float v=noise.fb(p*.763f)+.3f*noise(p*7.7f);
        return V(.338f,.676f,.863f)*(.218f+v*.31f+clampf(p.y*.119f));
    }
    float depth=1/pix.z;
    if(p.y>q.h-.002&&fabsf(p.x)<2.277&&fabsf(p.z)<1.8&&pix.mat!=Jack)k.y-=q.h;
    if(pix.mat==Tong||(p.x<-3.5f&&p.y<1&&p.y>-.34))k.x-=q.feed;
    float res=clampf(film.cam.lens/(depth*68));
    float scar=noise.fb(k*V(3.12f,1.48f,2.7f)),rough=noise(k*17.28f),fine=noise(k*74.68f);
    float streak=noise(k*V(36.54f,1.46f,28.15f)),grain=rough*.53f+fine*.25f+streak*.22f;
    float freq=.066f;
    if(pix.mat==Jack||pix.mat==Bolt)freq=.011f;
    n=unit(n+V(grain,rough*.4f+fine*.35f,scar+streak*.45f)*(res*freq));
    V R=refl(-eye,n);
    float ao=1-film.occ(x,y,.162f,pix.z)*.88f;
    float sky=clampf(.423f+.62f*n.y-.29f*n.x-.224f*n.z);
    float fresnel=sq(sq(1-clampf(dot(eye,n))));
    float window=gauss((R.y-.27f)*3.8f)*(s(.25,-.92,R.z)+.56f*s(.6f,.96f,R.x)+.28f*s(-.54f,-.993f,R.x));
    float slash=gauss((R.x+.82f)*7.5f)*s(-.12,.533,R.y);
    float spec=window+slash+sq(clampf(.42f+.66f*R.y))*.31f;
    float metal=.54f;
    V material(.12f,.151f,.162f);
    switch(pix.mat){
        case Oil:material=V(.055,.064,.071);metal=.54;break;
        case Oxide:material=V(.244,.103,.046);metal=.32;break;
        case Beam:material=V(.077,.085,.104);metal=.12;break;
        case Brass:material=V(.546,.307,.072);metal=1.11;break;
        case Jack:material=V(.226,.258,.263);metal=2.41;spec*=.55f+.45f*s(-.68f,.367f,cosf(R.x*24.f+2*streak*.034f));break;
        case Bolt:material=V(.151,.162,.165);metal=1.15;break;
        case Milled:material=V(.215,.197,.166);metal=1.04;break;
        case Anvil:material=V(.18,.17,.153);metal=1.27;break;
    }
    float stain=s(.23f,.58f,scar+grain*.37f+streak*.086f);
    material=mix(material,V(.23,.094,.041),stain*.77f);
    float wear=clampf(.763f+scar*.31f+grain*.205f+fine*.06f,.25f,1.3f);
    material*=wear;
    V light=material*V(.49f,.792f,.938f)*(.07f+.657f*sky);
    light+=V(.446f,.775f,.989f)*(.355f*metal*spec+.17f*fresnel)*sq(wear);
    // Integrate a short line of area emitters inside the deforming stock.
    float rad=0;
    if(!control&&depth<14){
        float a=clampf(p.x,q.feed-3.7f,q.feed+1.51f);
        float w=.712f+q.flash*.35f;
        for(int i=-2;i<=2;i++){
            float u=clampf(a+i*.573f,q.feed-3.65f,q.feed+1.55f);
            float h=q.height(u-q.feed)*.52f;
            V d=V(u,h,clampf(p.z,-.479f,.479f))-p;
            float inv=1/(.21f+len2(d));
            float cosL=clampf(dot(n,d)*sqrtf(inv)+.059f);
            float glossy=clampf(dot(R,d)/sqrtf(.036f+len2(d)));
            rad+=inv*(cosL*.65f+sq(sq(glossy))*.447f*metal)*w*(.32f+.68f*s(-3.9f,-2.2f,u-q.feed));
        }
        if(p.y>q.h+.02&&fabsf(p.x)<1.36&&p.z<1.36)rad*=.42f+.58f*s(1.65f,.3f,p.y-q.h);
    }
    if(!control){
        float under=s(1.74f,.03f,p.y-q.h)*s(q.h-.08f,q.h+.09f,p.y)*s(2.32f,.6f,q.h);
        if(fabsf(p.x)<1.42f&&fabsf(p.z)<1.58f)rad+=under*(.205f+q.flash*.45f)*(.55f+.44f*grain);
        if(p.y<.001f&&fabsf(p.x)<2.35f&&fabsf(p.z)<1.8f)rad+=s(-.933f,-.12f,p.y)*.113f;
    }
    light+=V(1.49f,.216f+.106f*q.flash,.018f)*rad*(material*2.99f+V(.076f))*wear;
    light*=ao;
    float fog=s(7,25,depth)*.589f;
    float streakFog=.74f+.265f*noise(p*V(.54f,.48f,.14f));
    float shaft=s(8,19,depth)*(.14f+.84f*s(-.45f,.73f,sinf(.83f*p.x-.51f*p.y)));
    light+=V(.119,.211,.253)*shaft*streakFog;
    return mix(light,V(.052,.119,.157)*streakFog,fog);
}
// Scale is carried off the edges of the die. Drag slows light flakes before
// dense ones. A short, perspective-correct shutter trace records their flight.
void spray(Screen& film,const Stroke& q,int hit){
    Random r{unsigned(78941+hit*37)};
    float time=(q.frame-hit)/24;
    if(time<0||time>2.7f)return;
    float px=film.cam.lens;
    for(int i=0;i<1610;i++){
        float t=time-(.006f+r.f()*.103f+r.f()*r.f()*.15f);
        bool front=r.f()<.65f;
        int side=r.side();
        float sign=r.side();
        V start(front?r.u()*.83f:side*.83f,.53f+r.u()*.068f,front?sign*.742f:r.u()*.62f);
        float v=r.range(1.6,13.8),dir=r.u()*.92f;
        float elev=r.u()*1.12f+.052f;
        if(hit==99){
            // The second bite overlaps the stripped, flattened shoulder
            // on the right. The thick new stock ejects most scale left.
            if(front)start.x-=.21f*s(.81f,-.45f,start.x)*s(-.85f,-.23f,start.x);
            if(start.x>.584f&&i%4!=0) t=-1.f;
            dir-=.52f;
            elev=.72f*elev+.292f;
            v*=1.08f;
        }
        V vel=unit(V(front?dir+start.x:side,elev,front?sign:dir))*v;
        float speed=r.range(.86,2.39);
        float hot=r.range(.61,1.63);
        float wide=.0016f+.0099f*powf(r.f(),5);
        if(hit==99&&i%13==0){wide*=1.68f;speed*=.68f;hot*=.86f;}
        if(t<0||t>1.95f)continue;
        auto pos=[&](float dt){return start+vel*((1-expf(-dt*speed))/speed)-Y*(4.91f*dt*dt);};
        V a=pos(t),b=pos(max(0.f,t-.024f));
        if(a.y<-2.9f||film.cam.view(a).z<.51f)continue;
        V p=film.cam.screen(a),p2=film.cam.screen(b);
        float radius=clampf(px*p.z*wide,.48f,6.f);
        V d=p2-p;
        float inv=1.f/(sq(d.x)+sq(d.y)+1e-6f);
        float defocus=clampf((6.9f-1.f/p.z)*.257f)*film.w*.00261f;
        float expose=radius/(radius+defocus);
        radius+=defocus*.67f;
        V c=blackbody(hot*expf(-t*1.54f))*2.31f+V(.014,.008,.004);
        for(int y=max(0,int(min(p.y,p2.y)-radius-1));y<=min(film.h-1,int(max(p.y,p2.y)+radius+1));y++)
        for(int x=max(0,int(min(p.x,p2.x)-radius-1));x<=min(film.w-1,int(max(p.x,p2.x)+radius+1));x++){
            float u=clampf(((x+.5f-p.x)*d.x+(y+.5f-p.y)*d.y)*inv);
            V o=p+d*u;
            if(o.z<film.px[y*film.w+x].z)continue;
            float edge=(1.29f-.8f*u)*radius-sqrtf(sq(o.x-x-.5f)+sq(o.y-y-.5f));
            float f=s(-.63f-defocus*.293f,.51f+defocus*.731f,edge);
            auto &cell=film.col[y*film.w+x];
            cell=mix(cell,c,f*(1-.736f*u)*expose);
            if(f>.18f)film.px[y*film.w+x].z=o.z;
        }
    }
}
void render(Image& target,float t){
    float f=t*143;
    Stroke q(f);
    int k=2,w=target.w*k,h=target.h*k;
    V aim(-.26f+.735f*t,.99f-.155f*t-.058f*q.shock,0);
    Camera camera(w,h,V(4.83f-3.38f*t,2.07f-1.21f*t,5.89f+.32f*t),aim,34.4f+2.65f*t,rad(-1.95f+1.2f*t+q.shock*.74f));
    Scene scene;
    structure(scene,q);billet(scene,q);factory(scene);
    Screen film(w,h,camera);
    film.raster(scene);
    for(int y=0;y<h;y++)for(int x=0;x<w;x++)film.col[y*w+x]=shade(film,x,y,q);
    spray(film,q,36);spray(film,q,99);
    target.down(film.col,k);
    Image soft=target;
    soft.blur(max(1,target.w/426),2);
    for(int y=0;y<target.h;y++)for(int x=0;x<target.w;x++){
        float d0=1/film.px[y*k*w+x*k].z,d1=1/film.px[y*k*w+x*k+1].z;
        float d2=1/film.px[(y*k+1)*w+x*k].z,d3=1/film.px[(y*k+1)*w+x*k+1].z;
        float d=min(min(d0,d1),min(d2,d3));
        target(x,y)=mix(target(x,y),soft(x,y),s(8.f,17.7f,d)*.848f);
    }
    // Backlit plumes of oxide and steam. Fixed world slices are advected
    // from the edge of the hammer by the same stroke as the ejecta.
    if(!control)for(float hit:{36.f,99.f}){
        float age=(f-hit)/24;
        if(age<=0||age>2.36f)continue;
        float spread=1-expf(-age*2.37f);
        float strength=s(0,.23f,age)*s(2.19f,.34f,age);
        for(int y=0;y<target.h;y++)for(int x=0;x<target.w;x++){
            V eye=camera.eye,ray=camera.ray((x+.5f)*k,(y+.5f)*k);
            float d=1/film.px[y*k*w+x*k].z;
            float density=0;
            for(int j=0;j<8;j++){
                float z=.24f+j*.263f;
                float depth=(z-eye.z)/ray.z;
                if(depth>d)continue;
                V p=eye+ray*depth;
                float dx=fabsf(p.x)-(.711f+spread*1.717f);
                float dy=p.y-(.53f+age*.732f);
                float dz=p.z-.773f-.468f*spread;
                float d2=sq(dx*.68f)+sq(dy)+sq(dz*.92f);
                if(d2>.106f+spread*2.13f)continue;
                V k(dx+.34f*hit,dy,dz);
                float n=noise.fb(k*2.57f+V(.36f*age,.72f*age,0));
                density+=s(.07f,.65f,n+.186f-d2/(.19f+spread*2.95f))*.142f;
            }
            float a=density*strength;
            V steam=mix(V(.384,.453,.483),V(1.01f,.32,.063f),s(0,.74f,float(y)/target.h)*s(1.14f,.26f,age));
            target(x,y)=mix(target(x,y),steam,min(.68f,a));
        }
    }
    Image glow(target.w/2,target.h/2);
    for(int y=0;y<glow.h;y++)for(int x=0;x<glow.w;x++){
        V g(0);
        for(int j=0;j<2;j++)for(int i=0;i<2;i++){
            V c=target(2*x+i,2*y+j);
            g+=maxv(c-V(.37f),0.f)*.25f;
        }
        glow(x,y)=g;
    }
    glow.blur(max(1,target.w/240),2);
    Image haze=glow;
    haze.blur(max(2,target.w/53),3);
    Image base=target;
    for(int y=0;y<target.h;y++)for(int x=0;x<target.w;x++){
        float u=(x+.5)/target.w,v=(y+.5)/target.h;
        V g=glow.get(x*.5f,y*.5f),hazeLight=haze.get(x*.5f,y*.5f);
        V c=base(x,y);
        if(!control){
            float factor=s(.9f,.49f,v)*clampf(hazeLight.x*.7f)*target.w*.00271f;
            if(factor>.015f){
                float fx=noise(V(u*24,v*17+t*14,t*7));
                float fy=noise(V(u*47,v*32+t*29,7+t*10));
                c=base.get(x+(fx+fy*.41f)*factor,y+fy*factor*.527f);
            }
            c+=g*V(.144,.094,.067)+hazeLight*V(.121,.077,.082);
        }
        c*=1.308f*(1-.337f*sq((u-.5f)*1.84f)-.268f*sq((v-.5f)*1.81f));
        c=V(1.f-expf(-c.x),1.f-expf(-c.y),1.f-expf(-c.z));
        c=sqrtv(maxv(c,0.f));
        float grain=rr(y*target.w+x+unsigned(f+.5f)*1255769u);
        c=V(.011,.012,.017)+c*(.98f+.018f*grain)+V(grain*.008f);
        target(x,y)=c;
    }
}
}
