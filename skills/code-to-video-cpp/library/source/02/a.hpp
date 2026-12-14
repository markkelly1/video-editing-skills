#pragma once
// A fractured praline. Local x is measured into each moulding from the snap.
// The jagged break is shared by both halves. Caramel spans their actual moving faces.
namespace Break {
enum Material { Cocoa=1,Split,Honey,Rock,Salt,Foil,Nut,Toffee };
struct Take {
    Set s, web;
    float time,gap,open,tilt,reach,twist;
    V light,view;
    V piece(int side,V local)const {
        float turn=open*(side<0?.51f:.41f),cant=open*(side<0?.10f:.22f);
        local=rx(local,side*twist);
        V p=rz(ry(local,turn),-cant);
        p.x=side*(p.x+gap);
        p.y+=tilt*side + open*.06f;
        p.z+=side*.13f*open;
        return p;
    }
    float tear(float y,float z) const {
        return smooth(.148f,.23f,time)*(.134f*(noise(5*z+14,6*y)-.5f)+.065f*(noise(18*z+2,20*y)-.5f)+.043f*(noise(48*z,53*y)-.5f)+.012f*sinf(100*z-80*y));
    }
    static V outline(float t,float inside){
        // Rounded rectangle with a broad flat face and chamfered shoulder.
        float w=mix(1.f,.82f,inside),h=mix(.535f,.365f,inside),r=mix(.112f,.078f,inside);
        float a=(t-.5f)*tau;
        float y=sinf(a),z=cosf(a);
        float b=min((w-r)/max(.000001f,fabsf(z)),(h-r)/max(.000001f,fabsf(y)));
        V p={0,b*y,b*z};
        float k=.045f;
        float dy=max(0.f,fabsf(p.y)-(h-r-k)),dz=max(0.f,fabsf(p.z)-(w-r-k));
        V n=unit({0,copysignf(dy,y),copysignf(dz,z)});
        return p+n*r;
    }
    static float groove(float x,float z){
        float t=abs(fract(x/1.83f+.5f)-.5f)*1.83f;
        float d=min(t-.03f,.918f-abs(z));
        float bevel=.16f*smooth(-.02f,.18f,d);
        float line=.015f*bell((d-.238f)/.02f);
        return bevel-line+.012f*bell((d-.286f)/.024f);
    }
    V shell(int side,float x,V q)const {
        float seam=tear(q.y,q.z);
        q.x=x+side*seam*smooth(.28f,0.f,x);
        q.y+=groove(max(0.f,q.x*.84f+.16f*x),q.z)*smooth(.308f,.532f,q.y);
        q.z*=1-.052f*smooth(.152f,.0f,abs(fract(x/1.83f+.5f)-.5f)*1.83f);
        return q;
    }
    void halves(){
        for(int side:{-1,1}){
            s.patch(212,198,Cocoa,[&](float i,float j){
                V q=shell(side,j*4.4f,outline(i,0));
                return Vertex(piece(side,q),q);
            },true);
            s.patch(318,16,Split,[&](float i,float j){
                V q=outline(i,j);
                q.x=side*tear(q.y,q.z);
                q.y+=groove(max(0.f,q.x*.84f),q.z)*smooth(.308f,.532f,q.y)*(1-j);
                q.z*=1-.052f*(1-j);
                q.x-=.018f*sinf(j*pi)*(noise(131*i,17*j)-.5f);
                return Vertex(piece(side,q),q);
            },true,true);
            s.patch(224,38,Toffee,[&](float i,float j){
                V q=outline(i,1)*j;
                q.x=side*tear(q.y,q.z)*sq(j)-(.085f+.046f*noise(7*q.y,5*q.z))*(1-sq(j));
                return Vertex(piece(side,q),q);
            },true);
            Dice dice(442+side);
            for(int i=0;i<42;i++){
                float y=dice(-.313f,.29f),z=dice(-.78f,.8f),a=dice(.039f,.162f);
                if(abs(y)<.245f&&dice()<.7f) continue;
                V off={side*tear(y,z)*.55f-.043f,y,z};
                float k=dice(.5f,1.5f);
                s.patch(14,8,Nut,[&](float i,float j){
                    float th=tau*i,b=pi*j,st=sinf(b);
                    V n={cosf(th)*st,sinf(th)*st,cosf(b)};
                    V q=off+V(.55f,.50f,.8f*k)*n*(a*(.8f+.34f*noise(n*3)));
                    return Vertex(piece(side,q),q);
                },true,true);
            }
            // Hand-laid skin of gold leaf. Islands share a torn contour and crease field.
            for(int k=0;k<31;k++){
                float u=dice(.21f,3.4f),v=dice(-.81f,.81f);
                float size=.018f+.115f*sq(dice()),angle=dice(-pi,pi);
                for(int j=0;j<6;j++){
                    float angle0=dice(0,pi);
                    float x=u+dice(-.76f,.76f)*size,z=v+dice(-.65f,.65f)*size;
                    float sc=dice(.05f,.77f)*size;
                    s.patch(6,3,Foil,[&](float i,float f){
                        float a=i*tau;
                        V off=ry(V(sc*cosf(a)*.69f,0,sc*sinf(a))*((.35f+noise(a+12.f*k,k+3.f*j))*f),angle+angle0);
                        V q=shell(side,x+off.x,{0,.535f,z+off.z});
                        q.y+=.003f+.009f*noise(q.x*79,q.z*94);
                        return Vertex(piece(side,q),q);
                    },true,true);
                }
            }
            for(int i=0;i<76;i++){
                float x=dice(.14f,3.3f),z=dice(-.87f,.87f);
                V q=shell(side,x,{0,.535f,z});
                float size=.007f+.039f*cube(dice());
                crumb(piece(side,q),V(size,size*.73f,size*1.18f),dice.vec()*4.f,Salt,i+119);
            }
        }
    }
    V anchor(int side,float y,float z)const{
        V q={side*tear(y,z)*.14f+.035f,y,z};
        return piece(side,q);
    }
    void strands(){
        Dice dice(195);
        // Radius decreases as the end faces separate. A short thinning neck gives way,
        // then each end draws back, accelerates down and beads up from surface tension.
        for(int i=0;i<24;i++){
            float y=dice(-.226f,.225f),z=dice(-.708f,.708f);
            float dy=dice(-.11f,.11f),dz=dice(-.1f,.1f);
            float width=dice(.062f,.146f),fail=dice(.38f,.95f),locus=dice(.25f,.74f);
            float sag=dice(.13f,.34f),bend=dice(-.14f,.14f),wave=dice(0,tau);
            if(i<5){
                y=std::array<float,5>{.173f,-.15f,.095f,.18f,-.042f}[i];
                z=std::array<float,5>{.51f,.69f,-.5f,.04f,.37f}[i];
                fail=std::array<float,5>{1.05f,.79f,1.1f,.92f,.999f}[i];
                sag=std::array<float,5>{.11f,.36f,.15f,.25f,.24f}[i];
                width=std::array<float,5>{.23f,.20f,.184f,.165f,.122f}[i];
            }
            if(i<5){
                fail=std::array<float,5>{.821f,.653f,.754f,.915f,.727f}[i];
                sag=std::array<float,5>{.095f,.51f,.12f,.224f,.38f}[i];
            }else fail=.355f+.518f*randn(i*983);
            float pull=smooth(.36f,.739f,time);
            dy+=pull*(i<5?std::array<float,5>{.115f,-.189f,-.313f,.173f,-.24f}[i]:.26f*(randn(i*667)-.5f));
            dz+=.33f*pull*(randn(i*577)-.5f);
            V left=anchor(-1,y-dy*.5f,z-dz*.5f),right=anchor(1,y+dy*.5f,z+dz*.5f);
            float slope=smooth(0.f,i<5?.142f:.1f,time-fail);
            float wilt=smooth(0.f,.18f,time-fail)*(1.f-.81f*smooth(.2f,.39f,time-fail));
            float neck=smooth(fail-.12f,fail,time);
            // A short isolated plug is shed as a liquid neck fails.
            if(time>fail && time<fail+.47f && (i<5||i%4==0)){
                float age=time-fail;
                float mid=4*locus*(1-locus);
                V centre=mix(left,right,locus);
                centre.y-=sag*reach*mid+.33f*age+5.7f*age*age;
                centre.z+=mid*bend*open+.415f*age;
                centre.x+=age*(randn(738*i)-.5f)*1.92f;
                float scale=(i<5?.249f:.205f)*width*smooth(0.f,.029f,age);
                s.patch(18,12,Honey,[&](float a,float j){
                    float t=a*tau,b=j*pi;
                    V n={sinf(b)*cosf(t),cosf(b),sinf(b)*sinf(t)};
                    return Vertex(centre+n*V(1.f,1.086f+age*1.67f,1.f)*scale,n,n);
                },true,false,true,false);
            }
            for(int k=0;k<2;k++){
                float stop=mix(locus,k?.946f:.054f,slope);
                s.patch(i<5?36:16,i<5?82:32,Honey,[&](float a,float j){
                    float u=mix(float(k),stop,j);
                    float mid=4*u*(1-u);
                    float material=mix(float(k),locus,j);
                    float f=sin(pi*j*.5f);
                    float r=width*(.54f+1.05f*expf(-7.2f*mid)+.09f*sinf(13.f*material+wave));
                    r*=1.f/sqrtf(1+3.1f*reach);
                    r*=1-neck*bell((1-j)*2.8f);
                    float strength=i<5?std::array<float,5>{.164f,.32f,.214f,.323f,.075f}[i]:.082f;
                    r*=1-(1-strength)*pull*smooth(.0f,.52f,mid);
                    r*=1.f-.58f*smooth(.05f,.222f,time-fail);
                    r+=.15f*width*neck*mid*bell((.87f-j)*11);
                    r+=width*.35f*slope*sqrtf(sat(1-sq((j-.85f)/.15f)));
                    r+=width*.095f*powf(slope,.6f)*sinf(pi*j);
                    V p=mix(left,right,u);
                    p.y+=mid*(-sag*reach+.025f*sinf(10.f*u+wave+time*9)*open);
                    p.z+=mid*(bend+.026f*sinf(11.f*u+wave))*open;
                    p.y-=wilt*(.068f+1.64f*width)*sq(f);
                    p.z+=slope*.023f*sinf(material*9.f);
                    float th=a*tau+wave+.33f*sinf(6.f*u);
                    p.y+=r*cosf(th)*(i<5?1.23f:1);
                    p.z+=r*sinf(th)*(i<5?.9f:1);
                    return Vertex(p,{material,cosf(th),float(i)});
                },true);
            }
        }
    }
    void crumb(V pos,V size,V angle,int m,int id){
        s.patch(6,4,m,[&](float i,float j){
            float a=tau*i,b=pi*j,si=sinf(b);
            V q={cosf(a)*si,sinf(a)*si,cosf(b)};
            q*=.71f+.53f*noise(q*2.5f+V(id*3.f));
            V p=pos+rz(ry(rx(q*size,angle.x),angle.y),angle.z);
            return Vertex(p,q);
        },true,true);
    }
    void membrane(){
        // Surface tension gathers liquid at free boundaries. Holes open at different
        // rates in material coordinates, with the upper and lower lips stretching along the tear.
        web.setup(s.W,s.H,0);
        web.camera=s.camera;
        float pull=smooth(.355f,1.f,time);
        float visible=smooth(.28f,.492f,time);
        // Follow the actual lip of the last tear in material space.
        // Its lowest surviving band shortens and pools around its cut end.
        float collect=smooth(.881f,.946f,time);
        auto sheet=[&](float u,float v){
            float mid=4*u*(1-u),h=1-.38f*pull*mid;
            float a=u+.018f*sinf(15*v+5*u)*v*.54f+.022f*sinf(9*u+3*v)*mid;
            float b=v+.043f*sinf(17*u-3*v)*mid;
            float edge=min(b,1-b);
            auto puncture=[&](float x,float y,float du,float dv,float at,float by){
                float scale=smooth(at,by,time);
                if(scale<.001f)return;
                float d=sqrtf(sq((a-x)/du)+sq((b-y)/dv));
                float q=dv*(d-scale);
                float blend=smooth(.0f,.3f,scale)*.081f;
                edge=min(edge,q)-.25f*sq(max(0.f,blend-abs(edge-q)))/(blend+.0001f);
            };
            puncture(.417f,.587f,.193f,.319f,.416f,.858f);
            puncture(.778f,.422f,.149f,.226f,.533f,.88f);
            puncture(.164f,.337f,.092f,.132f,.648f,.91f);
            puncture(.628f,.227f,.084f,.114f,.485f,.77f);
            puncture(.869f,.804f,.058f,.099f,.701f,.934f);
            puncture(.578f,.782f,.067f,.121f,.618f,.91f);
            puncture(.258f,.792f,.059f,.063f,.62f,.795f);
            puncture(.494f,.51f,.184f,.674f,.782f,.969f);
            float lip=expfast(-sq((edge-.033f)/.069f));
            float lift=sqrtf(sat(edge/.039f));
            float thickness=.027f+.022f*(1-mid)+.039f*lip*lift;
            float y=(v-.5f)*.623f*h;
            V l=anchor(-1,y-.027f,.67f-.21f*v);
            V r=anchor(1,y+.01f,.625f-.185f*v);
            V p=mix(l,r,u);
            p.y+=mid*(-.237f*reach+.047f*sinf(8*u+2*v+3*open)+.03f*sinf(10*u-1.44f*v)*open);
            p.y-=mid*.175f*pull*bell((u-.28f)/.108f)*sq(1-v);
            p.z+=mid*(.056f*sinf(4.2f*u+3*v)+.12f*sinf(7*u+v));
            p.z+=thickness*visible;
            float recoil=smooth(.912f,1.023f,time);
            float release=recoil*smooth(0.f,.82f,mid);
            V rest=u>.5f?r:l;
            p=mix(p,rest,release*.73f);
            p.y-=release*.32f;
            p.z+=release*.072f;
            float absorb=.31f+.62f*lip+.42f*sq(1-mid)+.155f*(1-pull)+.092f*sinf(17*v+5*u);
            return Vertex(p,{edge,absorb*visible,lip});
        };
        // Find the moving free boundary and gather the neck against it.
        // Reusing the sheet map keeps the bead attached under twist and recoil.
        float lo=.27f,hi=.55f;
        float row=mix(.104f,.141f,smooth(.894f,.957f,time));
        if(collect>0){
            for(int j=0;j<14;j++){
                float mid=.5f*(lo+hi);
                if(sheet(mid,row).q.x>0)lo=mid;else hi=mid;
            }
        }
        float tip=lo-.007f-.018f*collect;
        V centre=sheet(tip,row).p;
        centre.z-=.039f;
        centre.y-=(.022f+.026f*smooth(.94f,1.f,time))*collect;
        web.patch(314,120,1,[&](float u,float v){
            Vertex a=sheet(u,v);
            float weight=smooth(.889f,.917f,time)*smooth(.44f,.315f,v)*smooth(tip-.13f,tip+.007f,u)*smooth(.562f,.518f,u);
            a.p=mix(a.p,centre,.854f*weight);
            return a;
        });
        if(collect>.0001f){
            float r=.092f*sqrtf(collect);
            V tangent=unit(sheet(tip+.018f,row).p-sheet(tip-.018f,row).p);
            V across=unit(cross(tangent,V(0,0,1)));
            V depth=cross(tangent,across);
            s.patch(42,38,Honey,[&](float u,float v){
                float along=cosf(pi*v),profile=sinf(pi*v)*(1.f+.196f*along);
                V p=centre+tangent*(r*along*(1.38f-.34f*collect))
                     +across*(r*profile*cosf(tau*u))
                     +depth*(r*.83f*profile*sinf(tau*u));
                return Vertex(p,{along,u,v});
            },true);
        }
    }
    V blend(const Hit &hit,V ray) const {
        V below=shade(hit,ray);
        if(web.g.empty())return below;
        const Hit &skin=web.g[&hit-s.g.data()];
        if(skin.z>=hit.z || skin.q.x<=0)return below;
        V d=-unit(ray),n=unit(skin.n);
        if(dot(n,d)<0)n=-n;
        V r=refl(-d,n);
        float direct=sat(dot(light,n)+.33f),grazing=sq(1-dot(n,d));
        float opacity=sat(skin.q.y*(1+grazing*.56f));
        V c=V(.67f,.13f,.017f)*(.53f+direct)+V(.197f,.045f,.002f)*(1-skin.q.z);
        float streak=expfast(-sq((r.x+.142f)/.285f)-sq((r.y-.284f)/.126f)-sq((r.z-.89f)/.55f));
        c+=V(1,.804f,.52f)*(streak*.427f+.43f*grazing)+reflections(r,.034f)*(1.14f+.79f*skin.q.z);
        if(control)c=V(.55f,.12f,.016f);
        return mix(below,c,opacity);
    }

    void powder(){
        Dice d(9763);
        for(int j=0;j<345;j++){
            float t=time-d(.18f,.3f);
            float y=d(-.46f,.58f),z=d(-.92f,.91f);
            V o={tear(y,z),y,z};
            float vel=d(.65f,1.32f);
            V v=d.vec()*V(2.8f,2.2f,3.4f);
            v.y+=(y>0?.77f:-.37f);
            float scale=.002f+.066f*cube(d());
            V shape=V(scale)*V(d(.6f,1.32f),d(.38f,1.f),d(.62f,1.8f));
            V a=d.vec()*pi;
            int m=d()<.13f?Salt:d()<.25f?Nut:Rock;
            if(t>0){
                V p=o+v*(t*vel)-V(0,4.9f*sq(t),0);
                crumb(p,shape,a*(1+4*t),m,j);
            }
        }
    }
    V reflections(V r,float rough)const {
        float h=.13f+rough;
        float keyLight=expfast(-sq((r.x+.58f)/.75f)-sq((r.y-.71f)/h)-sq((r.z+.53f)/.61f));
        float strip=expfast(-sq((r.x-.62f)/.46f)-sq((r.y-.19f+r.x*.25f)/(.051f+rough*.9f))-sq((r.z+.78f)/.5f));
        float led=expfast(-sq((r.x-.48f)/(.038f+rough*.54f))-sq((r.z-.76f)/.25f)-sq((r.y-.45f)/.68f));
        float lid=expfast(-sq((r.x+.65f)/.31f)-sq((r.y-.31f)/.52f)-sq((r.z-.72f)/(.12f+rough)));
        return V(1.f,.82f,.64f)*keyLight+V(1,.63f,.33f)*strip*1.6f+V(.88f,.92f,1.f)*led*.50f+V(1,.62f,.33f)*lid*.11f;
    }
    V shade(const Hit &hit,V ray)const{
        if(hit.m==0){
            float u=ray.x,v=ray.y+.4f;
            return V(.013f,.0045f,.004f)+V(.121f,.047f,.023f)*bell((u+.228f)*4.4f)*bell((v-.13f)*6.1f)+V(.052f,.011f,.005f)*bell((u-.24f)*6)*bell((v+.1f)*9);
        }
        V p=s.camera.origin+ray*hit.z, d=-unit(ray), n=unit(hit.n),q=hit.q;
        if(dot(d,n)<0)n=-n;
        bool smoothFill=hit.m==Honey||hit.m==Toffee;
        float g=0,f=0,base=1;
        if(hit.m==Cocoa||hit.m==Split||hit.m==Nut||hit.m==Rock){
            float x=q.x+q.y*.85f,y=q.z+q.y*1.69f;
            g=noise(x*171,y*162)-.5f;
            f=noise(x*67,y*78)-.5f;
            float m=noise(x*16,y*15)-.5f;
            base=1+g*.24f+.19f*f+.135f*m;
            n=unit(n+V(g,f,m)*(hit.m==Cocoa?.039f:.43f));
        }else if(smoothFill) {
            float r=noise(q.x*33,q.y*8+q.z*2)-.5f;
            n=unit(n+V(r*.026f,r*.02f,-r*.024f));
        }
        V r=refl(-d,n);
        float nv=sat(dot(d,n)),nl=dot(n,light);
        float fres=powf(1-nv,4);
        float vis=s.lit(p+n*.009f,2.34f,.011f);
        int index=int(&hit-s.g.data());
        float occ=s.surround(index%s.W,index/s.W,hit.z,n,hit.m==Cocoa?.079f:.187f);
        float brightness=(.14f+.34f*sat(n.y*.67f+.33f)+.21f*sat(n.z))+(1.8f*sat(nl*.8f+.2f))*vis;
        float cavity=1-.49f*bell((abs(p.x)-gap)*3.4f)*bell((p.y+.043f)*2)*bell((p.z+.1f)*1.4f);
        if(hit.m==Cocoa || hit.m==Split || hit.m==Rock || hit.m==Nut){
            V body=hit.m==Nut?V(.58f,.264f,.076f):hit.m==Cocoa?V(.071f,.019f,.0095f):V(.139f,.043f,.019f);
            float a=hit.m==Cocoa?.125f:.319f;
            V refl=reflections(r,a)*(.157f+1.32f*fres)*(hit.m==Cocoa?1:.38f);
            float fleck=hit.m==Cocoa?smooth(.404f,.49f,f)*smooth(.17f,.4f,g):0;
            V bounce=V(.07f,.014f,.003f)*(1-cavity);
            float longCard=expfast(-sq((r.x-.07f)/.48f)-sq((r.y-.26f)/.157f)-sq((r.z-.92f)/.41f));
            return (body*(base*brightness*cavity)+refl*(.44f+.56f*vis)+bounce+V(.036f,.018f,.009f)*fleck+V(.21f,.131f,.092f)*(longCard*(hit.m==Cocoa?1:.28f)))*(.14f+.86f*occ);
        }
        if(hit.m==Salt||hit.m==Foil){
            bool gold=hit.m==Foil;
            V albedo=gold?V(1.f,.52f,.07f):V(.82f,.67f,.48f);
            V shine=reflections(r,gold?.15f:.12f);
            return albedo*((gold?.36f:.42f)*brightness+3.7f*shine.x+.21f*fres)*(.15f+.85f*occ);
        }
        // The warm internal lobe is driven by back-light and thickness. Wet surfaces reflect cards.
        V shade=V(.381f,.069f,.009f)*(.66f*brightness+.08f);
        V honey=V(1.22f,.323f,.039f);
        float litEdge=.021f+.49f*sat(.57f-nl)*(.18f+.82f*vis)+.24f*sat(n.y);
        V sheen=reflections(r,.027f)*(1.76f+2.56f*fres);
        float wet=expfast(-sq((r.y-.23f)/.126f)-sq((r.z-.91f)/.42f)-sq((r.x+.025f)/.27f));
        if(control)return V(.55f,.12f,.016f)*brightness;
        return ((shade+honey*litEdge)*(cavity*.87f)+sheen*(.38f+.62f*vis)+V(1,.62f,.27f)*(fres*.32f+.35f*wet))*(.11f+.89f*occ);
    }
    void draw(int w,int h,float t){
        // Retain the timing of the long pull, with an earlier crack.
        t+=.043f*(1.f-smooth(.18f,.39f,t));
        time=t;
        float pulse=smooth(.14f,.28f,t);
        reach=.184f*pulse+.816f*smooth(.215f,1.14f,t);
        gap=-.001f+reach*1.42f;
        open=reach+.15f*pulse*(1-smooth(.32f,.87f,t));
        tilt=(.122f*open+.066f*bell((t-.22f)*31));
        twist=.059f*sinf(t*8)*pulse+.105f*open;
        light=unit({-.44f,.87f,-.35f});
        int ss=2;
        s.setup(w*ss,h*ss,896);
        V target={0,.048f,.17f};
        V eye={.73f-1.48f*t,5.3f-.72f*t-.86f*smooth(0.f,.46f,t),9.1f};
        s.camera.aim(eye,target,4.75f+.64f*reach-.19f*pulse,-.114f-.078f*t-.068f*smooth(0.f,.27f,t),.037f);
        s.key.aim(light*10,V(),8.25f,0,0,true);
        halves();
        if(t>.157f)strands();
        powder();
        if(t>.28f) membrane();
        Film film(w,h);
        film.vignette=.47f;film.bloom=.065f;film.exposure=.99f;
        photograph(s,film,[&](const Hit& h,V ray){return blend(h,ray);},-.46f+.29f*open,web.g.empty()?nullptr:&web);
    }
};
}
