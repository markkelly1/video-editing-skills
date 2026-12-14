// Salt dragster. The camera translates with the chassis. World positions
// are reconstructed for the salt, the course markers, the sky and reflections.
namespace velocity {
enum Mat{Air,Hull,Fender,Chrome,Ruby,Carbon,Tyre,Rim,Glass,Jet,White,Silk,Vermilion,Line,Vent,Fin,Bridle};
struct Time {
    float t,release,pull,fill,flare,brake,distance,speed,heave,pitch;
    Time(float t):t(t) {
        release=s(.354f,.402f,t);
        pull=s(.364f,.566f,t);
        fill=s(.508f,.664f,t);
        flare=pulse(t,.67f,.038f);
        brake=s(.608f,.843f,t);
        float r=clampf((t-.608f)/.235f);
        distance=6*(76*t-49*(.235f*r*r*r*(1-.5f*r)+max(0.f,t-.843f)));
        speed=76-49*brake;
        heave=.011f*sinf(62*t)+.007f*sinf(91*t)+.012f*flare*sinf(t*204.f);
        pitch=.0031f*sinf(44*t)-.012f*flare-.006f*brake;
    }
    V suspension(V p)const{return p+Y*(heave+p.x*pitch);}
};
template <typename F,typename M>
void skin(Scene& sc,int a,int b,const F& pt,const M& material){
    vector<Point> prev(b+1),row(b+1);
    for(int i=0;i<=a;i++){
        float t=i/(float)a;
        for(int j=0;j<=b;j++){
            float u=j/(float)b;
            V tang=pt(min(1.f,t+.00064f),u)-pt(max(0.f,t-.00064f),u);
            V bit=pt(t,u+.00038f)-pt(t,u-.00038f);
            row[j]={pt(t,u),unit(cross(tang,bit))};
            if(i&&j)sc.quad(prev[j-1],row[j-1],row[j],prev[j],material((i-.5f)/a,(j-.5f)/b));
        }swap(prev,row);
    }
}
float round(float u,float r){return copysignf(powf(fabsf(u),r),u);}
V shape(float x,float a){
    float section=sqrtf(max(.00001f,1-sq((x-.195f)/4.275f)));
    float crown=1.129f-.581f*s(.909f,4.481f,x)-.379f*s(-2.08f,-4.09f,x);
    float base=.161f+.388f*s(3.69f,4.47f,x)+.471f*s(-2.96f,-4.08f,x);
    float half=1.038f*powf(section,.71f)*(.897f-.19f*s(-1.65f,1.84f,x)+.339f*s(3.09f,4.47f,x));
    float q=round(sinf(a),.69f);
    return {x,mix(base,crown,(1+q)*.5f),half*round(cosf(a),.757f)};
}
void wheel(Scene& sc,float x,float z,float R,float B){
    float side=copysignf(1.f,z);
    auto tire=[&](float u,float v){
        float d=tau*u,angle=tau*v;
        float r=R-B*.72f+.72f*B*round(sinf(angle),.675f);
        return V(x+cosf(d)*r,max(.003f,R-.013f+sinf(d)*r),z+B*round(cosf(angle),.671f));
    };
    skin(sc,64,24,tire,[](float,float){return Tyre;});
    V center(x,R-.013f,z);
    sc.cyl(center-Z*B,center+Z*B,R-.628f*B,Carbon,56);
    float r=R-.994f*B;
    center+=Z*(side*B);
    sc.hoop(center,Z,r,.022,Chrome,64,8);
    sc.hoop(center+Z*(side*.006f),Z,r*.808f,.014,Ruby,64,6);
    sc.tube(center,center+Z*(side*.041f),r,r*.794f,Chrome,56);
    sc.tube(center+Z*(side*.041f),center+Z*(side*.064f),r*.8f,r*.477f,Rim,56);
    sc.tube(center+Z*(side*.064f),center+Z*(side*.082f),r*.512f,r*.319f,Carbon,48);
    sc.cyl(center+Z*(side*.074f),center+Z*(side*.094f),r*.281f,Ruby,36);
    sc.cyl(center+Z*(side*.092f),center+Z*(side*.113f),r*.116f,Chrome,12,true);
}
void body(Scene& sc,Time q){
    auto shell=[&](float u,float v){return q.suspension(shape(-4.078f+u*8.546f,v*tau));};
    skin(sc,112,80,shell,[](float,float){return Hull;});
    for(int side:{-1,1}){
        for(int j:{0,1}){
            float x=j?2.84f:-2.42f,z=side*(j?.737f:.963f),R=j?.462f:.567f,B=j?.131f:.181f;
            wheel(sc,x,z,R,B);
            V center=q.suspension({x,R,z});
            // Black wheel wells sit inside the tyre shoulder and keep
            // the reflected road from showing through the top of an arch.
            for(int l=0;l<38;l++){
                auto liner=[&](float u){return center+V(cosf(u)*(R+.071f),sinf(u)*(R+.071f),side*.014f);};
                float a=pi*l/38,b=pi*(l+1)/38;
                sc.tri(center,liner(a),liner(b),Carbon);
                sc.quad(liner(a),liner(b),liner(b)+Z*(side*B),liner(a)+Z*(side*B),Carbon);
            }
            // Spats fair the leading shoulder of each wheel into the body.
            // The lower lip follows an actual wheel opening. The outer
            // skin is lofted between this lip and the aerodynamic crown.
            auto at=[&](float dx,float v,float arch){
                float L=j?(dx>0?1.546f:1.898f):(dx>0?1.86f:1.52f);
                float g=sqrtf(max(.0005f,1-sq(dx/L)));
                float outer=(fabsf(z)+B+.128f)*(.339f+.661f*powf(g,.822f));
                float inner=(fabsf(z)-.48f)*g;
                float base=(j?.557f:.612f)-.329f*powf(g,1.46f);
                float crest=(j?.558f:.629f)+(j?.603f:.746f)*g;
                float floor=max(base,arch);
                float zn=clampf(v);
                float zz=mix(inner,outer,s(0,.878f,zn));
                float yy=mix(.927f*crest,crest,s(0,.263f,zn));
                yy=mix(yy,floor,powf(s(.332f,1,zn),1.73f));
                zz-=.027f*powf(s(.879f,1,zn),2.31f);
                return q.suspension({x+dx,yy,side*zz});
            };
            float arcR=R+.073f;
            auto section=[&](float u){
                float d=0,h=0;
                if(u<.245f)d=mix(j?-1.898f:-1.52f,-arcR,u/.245f);
                else if(u<.284f){d=-arcR;h=mix(.225f,R,(u-.245f)/.039f);}
                else if(u<.716f){
                    float a=pi*(u-.284f)/.432f;
                    d=-arcR*cosf(a);h=R+arcR*sinf(a);
                }else if(u<.755f){d=arcR;h=mix(R,.225f,(u-.716f)/.039f);}
                else d=mix(arcR,j?1.546f:1.86f,(u-.755f)/.245f);
                return V(d,h,0);
            };
            auto fender=[&](float u,float v){
                V a=section(u);
                return at(a.x,v,a.y);
            };
            skin(sc,130,32,fender,[](float,float){return Fender;});
            for(int l=0;l<130;l++){
                float u=l/130.f,v=(l+1)/130.f;
                V a=fender(u,1),b=fender(v,1);
                V off=Z*(-side*.151f)+Y*.024f;
                sc.quad(a,b,b+off,a+off,Carbon);
                sc.cyl(a,b,u>.238f&&u<.76f?.018f:.009f,Chrome,8);
                V q=fender(u,0),r=fender(v,0);
                sc.quad(q,r,b+off,a+off,Ruby);
                if(u<.238f||u>.754f)sc.quad(a+off,b+off,r-Y*.06f,q-Y*.06f,Carbon);
            }
        }
        // The flank intake has an open annular throat, recessed fan,
        // radiused mouth and fine polished vanes.
        V c=q.suspension({-.26,.727f,side*1.086f});
        auto jet=[&](float u,float v){
            float a=v*tau;
            float ar=.335f*(.47f+.53f*sqrtf(clampf(1-u*u)));
            return c+V(-1.932f*u-.088f*sinf(a),ar*sinf(a),ar*cosf(a)-side*.19f*u);
        };
        skin(sc,32,36,jet,[](float,float){return Ruby;});
        sc.cyl(c+X*.074f,c+X*.084f,.307,Jet,42);
        sc.hoop(c+X*.066f,X,.311f,.044f,Chrome,48,10);
        for(int i=0;i<26;i++){
            V d=Z*cosf(tau*i/26)+Y*sinf(tau*i/26);
            sc.cyl(c+X*.091f+d*.088f,c+X*.091f+d*.282f,.007f,Carbon,5);
        }
        sc.tube(c+X*.093f,c+X*.225f,.106f,.012f,Chrome,24);
        // Keel, brushed running board and hot red alignment stripe.
        for(int i=0;i<58;i++){
            auto p=[&](int i,float k){
                float u=i/58.f;
                return q.suspension(V(-3.89f+u*8.18f,.28f+.291f*sq(2*u-1)+k,side*(.095f+.961f*sqrtf(clampf(sinf(pi*u))))));
            };
            sc.quad(p(i,0),p(i+1,0),p(i+1,.144),p(i,.144),Carbon);
            sc.cyl(p(i,.139f),p(i+1,.139f),.023,Ruby,6);
            sc.cyl(p(i,.021f),p(i+1,.021f),.017,Chrome,6);
        }
        // A pair of swept stabilisers. The profiles narrow towards the tips.
        auto blade=[&](float u,float v){
            float a=v*tau,lead=-.91f-2.021f*powf(u,.737f),tail=-3.734f-.148f*u;
            float w=.085f*(1-.704f*u);
            float x=mix(tail,lead,.5f+.5f*cosf(a));
            float z=side*(.431f+.347f*u)+w*sinf(a);
            return q.suspension({x,.889f+1.481f*u,z});
        };
        skin(sc,36,26,blade,[](float u,float){return u>.902f?White:u>.806f?Ruby:Fin;});
        for(int i=0;i<24;i++)sc.cyl(blade(i/24.f,0),blade((i+1)/24.f,0),.018,Chrome,7);
        for(int i=0;i<8;i++){
            float x=-1.74f+i*.112f;
            V a=q.suspension({x,1.056f,side*.496f}),b=a+V(.081,.033,.093f*side);
            sc.beam(a,b,.04,.031,Vent);
        }
        for(int i=0;i<7;i++){
            V a=q.suspension({-3.49f+i*.091f,.98f,.331f*side});
            sc.cyl(a,a+V(-.145,.06,.081f*side),.04f,Carbon,10);
            sc.hoop(a+V(-.145,.06,.081f*side),V(-.145,.06,.081f*side),.038f,.006f,Chrome,10,6);
        }
    }
    // Cockpit teardrop merges with a long dorsal spine.
    auto canopy=[&](float t,float v){
        float x=-1.69f+t*3.89f,a=v*tau;
        float h=sqrtf(max(.0001f,1-sq((t-.5f)*2)));
        float width=.492f*h*(.64f+.441f*s(0,.644f,t));
        float y=.969f+.1f*h+.618f*h*(.41f+.628f*s(.094f,.639f,t))*sinf(a);
        return q.suspension({x,y,width*cosf(a)});
    };
    skin(sc,96,64,canopy,[](float t,float){
        if(t>.367f&&t<.924f)return Glass;
        if(t>.351f&&t<.947f)return Chrome;
        return Ruby;
    });
    for(float t:{.37f,.748f,.917f})for(int i=0;i<36;i++)
        sc.cyl(canopy(t,i/72.f),canopy(t,(i+1)/72.f),.019f,Chrome,7);
    for(int i=0;i<80;i++){
        auto p=[&](int j){return canopy(.35f+j*.579f/80,.25f);};
        sc.cyl(p(i),p(i+1),.018,Ruby,7);
    }
    V port=q.suspension({-3.851,.718f,0});
    sc.tube(port+X*.22f,port-X*.241f,.39f,.204f,Carbon,32);
    sc.hoop(port-X*.242f,X,.201f,.031f,Chrome,32,8);
    sc.cyl(port-X*.258f,port-X*.265f,.191f,Jet,36);
}
void parachute(Scene& sc,Time q){
    if(q.release<.001f)return;
    float t=q.t,fill=q.fill;
    V anchor=q.suspension({-4.116f,.718f,0});
    V origin=anchor-X*(.138f*q.release);
    sc.cyl(anchor,origin,.029f,Carbon,10);
    sc.cyl(origin+X*.016f,origin-X*.023f,.046f,Chrome,10);
    float breath=fill*(1+.073f*q.flare+.016f*sinf(t*73));
    float radius=.097f*q.release+2.162f*breath;
    // Recover the axial length from the nominal bridle and skirt radius.
    float reach=sqrtf(max(.001f,sq(4.671f*q.pull)-sq(radius)));
    // Lift by pitching the taut bridle as the sail swells. Translating
    // the skirt alone lengthened the upper cords and dragged the hem.
    float climb=.077f+.231f*q.pull+.027f*sinf(t*36);
    climb+=(.171f+.025f*sinf(37*t)+.036f*q.flare)*fill;
    V axis=unit(V(-1,climb,.054f*sinf(31*t)));
    V ring=origin+axis*reach;
    V up=unit(cross(axis,Z)),across=unit(cross(up,axis));
    constexpr int gores=18;
    auto panel=[&](float u,float v){
        float a=v*tau,k=fract(v*gores);
        float alpha=u*1.436f;
        float vent=cosf(alpha);
        float pleat=sinf(pi*k);
        float rad=radius*vent*(1+pleat*.061f-.038f*(1-u))*(1+.016f*sinf(a*7+t*72)+.038f*sinf(a*3+t*28));
        V n=up*cosf(a)+across*sinf(a);
        float length=mix(1.92f*q.release,1.616f+q.flare*.294f,fill);
        float depth=length*sinf(alpha)+.118f*pleat*fill;
        float flutter=(1-fill)*u*q.release;
        V p=ring+axis*depth+n*rad;
        p+=Y*(flutter*.198f*sinf(29*t+u*15)+q.fill*.018f*cosf(17*a+42*t)*vent);
        return p;
    };
    skin(sc,32,gores*10,panel,[](float u,float v){
        int g=(int)floorf(v*gores);
        if(u<.042f||u>.924f)return Vermilion;
        return g%3==1?Silk:Vermilion;
    });
    for(int i=0;i<gores;i++){
        float v=i/(float)gores;
        V end=panel(0,v);
        auto cable=[&](float u){return mix(origin,end,u)-Y*(sinf(pi*u)*(.022f+.14f*(1-fill))*q.pull);};
        // Six heavier load lines stand out as the sail fills. Give the
        // intermediate ones a smaller radius than the load lines.
        float bore=(i%3==0?.0168f:.009f)*(.62f+.38f*q.pull);
        for(int j=0;j<8;j++)sc.cyl(cable(j/8.f),cable((j+1)/8.f),bore,Bridle,8);
        for(int j=0;j<15;j++)sc.cyl(panel(j/15.f,v),panel((j+1)/15.f,v),.008f,Line,6);
    }
}
}
namespace velocity {
const V sun=unit(V(-.964f,.192f,-1.f));
float range(float a,float y,float z){
    V k(a*6.01f,y,z);
    float peaks=fabsf(noise(k))+.53f*fabsf(noise(k*2.61f))+.264f*fabsf(noise(k*6.78f))+.139f*fabsf(noise(k*14.83f))+.071f*fabsf(noise(k*37.41f));
    return peaks;
}
V vault(V d,float dist){
    float h=d.y;
    float ax=atan2f(d.x,-d.z);
    float z=clampf(dot(d,sun));
    V c=mix(V(1.66,.502,.229),V(.112,.058,.24),s(-.031f,.23f,h));
    c=mix(c,V(.008,.031,.144),s(.118f,.34f,h));
    float g=pulse(z,1,.202f);
    c+=V(.714,.281,.126)*g*(1-s(0,.277f,h));
    if(h>.079f){
        float y=h+.018f*noise({ax*1.75f,h*8,dist*.00039f});
        float cloud=noise.fb({ax*1.268f,y*55,dist*.00029f});
        float cap=s(.039f,.28f,h);
        c=mix(c,V(.713,.17,.146),.497f*cap*s(.1f,.407f,cloud));
        c+=V(.116,.058,.093)*s(-.177f,.3f,noise({ax*4.56f,y*129,5.01f}))*cap*g;
    }
    c+=V(2.41,.882,.336)*s(.981f,1.f,z)*s(.336f,.105f,h);
    c+=V(19,12,7)*s(.9995f,.99982f,z);
    if(h<.189f){
        float a=atan2f(d.x,-d.z);
        float ridges=range(a+dist*.000247f,7.623f,1.539f);
        float h1=.024f+.061f*ridges;
        float h2=.004f+.054f*range(a+dist*.000635f,9.21f,12.664f);
        float h3=.001f+.026f*range(a+dist*.00159f,37.541f,9.811f);
        c=mix(c,V(.271,.081,.232)+V(.347,.132,.047)*g,s(h1+.005f,h1,h));
        c=mix(c,V(.072,.059,.189)+V(.146,.042,.041)*g,s(h2+.003f,h2,h));
        c=mix(c,V(.016,.027,.086)+V(.131,.042,.018)*g,s(h3+.002f,h3,h));
    }
    return c;
}
V reflection(V r,V p,float d){
    float h=r.y;
    V c=mix(V(1.64,.682,.376),V(.059,.061,.18),s(.107f,.624f,h));
    float ripple=noise({r.x*4.1f,r.y*19.2f,d*.00367f});
    c+=V(.911,.58,.617)*pulse(r.y,.59f+.062f*ripple,.019f);
    c+=V(.227,.311,.59)*pulse(r.y,.49f+.085f*ripple,.093f);
    float edge=.094f+.051f*noise({r.x*9.29f+d*.00135f,r.z*9.471f,1.34f})+.021f*noise({r.x*21.4f+d*.0163f,r.z*26.04f,4.6f});
    c=mix(c,V(.031,.032,.084),s(edge+.015f,edge-.016f,h));
    c=mix(c,V(.694,.332,.418)*(.672f+.191f*sinf(23*h+r.x*3)),s(.016f,-.092f,h));
    c+=V(.96,.685,.611)*pulse(h,-.213f,.026f);
    c+=V(1.02,.334,.114)*pulse(h,.373f,.029f);
    c+=V(.695,.239,.086)*pulse(h,.912f,.036f);
    c+=V(.383,.111,.051)*pulse(h,-.174f,.047f);
    float v=dot(r,sun);
    c+=V(5.4,3.271,1.606)*s(.938f,1,v)+V(13,10,9)*s(.992f,1,v);
    // The timed uprights and their reflections share a surveyed course.
    if(r.z<-.025f){
        float t=(p.z+9.27f)/(-r.z);
        float pick=p.x+d+t*r.x;
        c+=V(.886,.55,.39)*pulse(fracdist(pick/23.711f),0,.012f)*s(4,1.8f,p.y+t*r.y);
    }
    return c;
}
float metallicStripe(float q,float center,float w){return s(w+.008f,w-.008f,fabsf(q-center));}
V finish(const Screen& film,int x,int y,Time q,bool mirrored){
    auto a=film.px[y*film.w+x];
    V p=film.at(x,y),v=unit(film.cam.eye-p),n=unit(a.n);
    if(dot(n,v)<0)n=-n;
    V r=refl(-v,n);
    float facing=clampf(dot(n,v)),up=clampf(.48f+.51f*n.y),dir=max(dot(n,sun),0.f);
    float fres=powf(1-facing,3);
    V sky=reflection(r,p,q.distance);
    float near=s(0,.49f,p.y);
    float ao=clampf(.194f+.912f*near)*(mirrored?1.f:1-.784f*film.occ(x,y,.076f,a.z));
    float h=p.y-q.heave-p.x*q.pitch;
    V silver=sky*V(.839,.882,1.08)*(.757f+fres*.182f)+V(.044,.045,.062)*up;
    V crimson=V(.517,.004,.012)*(.103f+.581f*up+dir*.576f)+sky*V(.784,.047,.025)*(.626f+.576f*fres);
    crimson+=V(.213,.11,.12)*pulse(r.y,.314f,.058f);
    V carbon=V(.018,.019,.026)*(.311f+up)+sky*.061f;
    V paint=silver;
    switch(a.mat){
        case Hull:{
            paint=mix(silver,crimson,metallicStripe(p.z,0,.151f+.091f*s(2,4.91f,p.x)));
            if(p.x>3.766f)paint=mix(paint,crimson,s(3.766f,3.783f,p.x));
            if(p.x>3.62f&&p.x<3.73f)paint=carbon;
            if(p.x>4.289f&&p.x<4.342f)paint=silver;
            if(p.x<-.62f&&h<.49f)paint=carbon;
            if(p.x>-2.74f&&p.x<3.16f&&fracdist((p.x+.315f)/.649f)<.004f)paint*=.476f;
            break;
        }
        case Fin:{
            paint=crimson;
            float d=h-.488f*p.x;
            if((d>3.37f&&d<3.49f)||(d>3.551f&&d<3.572f))paint=silver;
            break;
        }
        case Fender:{
            paint=crimson;
            float z=fabsf(p.z);
            if(z<.53f)paint=silver;
            float stripe=.678f+.091f*p.x;
            if(fabsf(h-stripe)<.018f||fabsf(h-stripe+.086f)<.007f)paint=V(.819,.672,.557)*(.573f+.531f*up)+sky*.33f;
            break;
        }
        case Chrome:paint=silver*1.174f;break;
        case White:paint=V(.929,.787,.68)*(.637f+.378f*up)+sky*.167f;break;
        case Ruby:paint=crimson;break;
        case Jet:paint=V(.002,.002,.009);break;
        case Vent:paint=V(.008,.012,.019)+sky*.034f;break;
        case Carbon:paint=carbon;break;
        case Tyre:case Rim:{
            float cx=p.x<0?-2.42f:2.84f,R=p.x<0?.567f:.462f;
            float y=p.y-R+.013f,rho=sqrtf(sq(p.x-cx)+sq(y))/R;
            float a=atan2f(y,p.x-cx)+q.distance/R;
            float f=.195f+.196f*sinf(5*a)*s(69,24,q.speed)+.334f*sinf(rho*79);
            paint=V(.009,.009,.014)+V(.023,.021,.027)*(.62f+f)*up+sky*(.027f+.08f*fres);
            if(rho>.703f&&rho<.732f)paint+=V(.147,.106,.092);
            if((rho>.846f&&rho<.854f)||(rho>.928f&&rho<.936f))paint+=V(.05,.047,.056);
            if(rho>.953f)paint*=.726f+.111f*sinf(rho*118);
            break;
        }
        case Glass:{
            V glass=sky*V(.197,.277,.627);
            paint=V(.012,.029,.06)+glass*(.54f+.9f*fres);
            paint+=V(.235,.065,.052)*pulse(r.y,.256f,.057f);
            break;
        }
        case Bridle:{
            // Dark braided stock reads against salt spray. A narrow
            // sunset glint separates its upper edge from the mountains.
            float edge=s(.27f,.83f,n.y+.2f*dir);
            float shade=s(.82f,1.68f,p.y);
            V hemp=V(.062f,.017f,.019f)*(.61f+.52f*up);
            paint=hemp+V(1.11f,.69f,.42f)*edge*(.17f+1.43f*shade);
            paint+=V(.29f,.187f,.119f)*shade;
            break;
        }
        case Line:paint=V(.56,.368,.262)*(.783f+dir*.456f)+sky*.112f;break;
        case Silk:case Vermilion:{
            float back=clampf(dot(-n,sun));
            float glow=.478f+.413f*up+.248f*fres+.93f*back;
            float wrinkle=noise(p*V(12.47f,3.1f,3.5f));
            float weave=noise(p*V(77.49f,29.98f,21.5f));
            V rib=a.mat==Silk?V(1.18,.874,.662):V(1.17,.031,.019);
            paint=rib*(glow*(1+.078f*wrinkle+.051f*weave))+V(.122,.045,.048)*fres;
            ao=.82f+.18f*ao;
            break;
        }
    }
    if(a.mat==Chrome||a.mat==Ruby||a.mat==Fender||a.mat==Fin||a.mat==Glass){
        paint+=V(.937,.503,.33)*pulse(dot(r,sun),.992f,.026f);
        paint+=V(.467,.311,.194)*powf(1-facing,4.f)*clampf(.39f+.88f*n.y);
        paint+=V(.346,.207,.221)*pulse(r.y,.562f,.009f)*s(.1f,.39f,n.y);
        paint+=V(1.11,.32,.162)*pulse(r.y,.29f,.019f)*pulse(r.z,.66f,.311f);
    }
    if(a.mat==Rim){
        float x=p.x<0?-2.42f:2.84f,R=p.x<0?.567f:.462f;
        float wind=atan2f(p.y-R+.013f,p.x-x)+q.distance/R;
        paint=V(.009,.014,.032)+sky*.181f+V(.123,.097,.088)*sq(sinf(wind*5))*(1-.713f*s(42,68,q.speed));
    }
    return paint*ao;
}
float elliptical(V p,float x,float z,float rx,float rz){return s(1,.093f,sq((p.x-x)/rx)+sq((p.z-z)/rz));}
V course(V eye,V ray,Time q,const Image& reflected,int x,int y){
    float limit=ray.y<0?-eye.y/ray.y:1e6f;
    V p=eye+ray*limit;
    V c;
    if(limit>603){
        c=vault(ray,q.distance);
    }else{
        float path=p.x+q.distance;
        float cutoff=s(33.f,11.f,limit);
        float a=noise({path*.126f,p.z*4.27f,.62f})*cutoff;
        float b=noise({path*.271f,p.z*13.44f,7.04f})*cutoff;
        
        float scratches=noise({path*(control?1.68f:.392f),p.z*56.166f,3.61f})*cutoff;
        float base=s(.18f,.61f,noise({path*.0073f,p.z*.619f,1.341f}));
        float shimmer=clampf((a+b*.44f)*.719f+.48f);
        float rough=clampf(.207f+base*.393f+shimmer*.146f);
        float spec=powf(clampf(1+ray.y),3);
        V reflectedSky=vault(V(ray.x,-ray.y,ray.z),q.distance);
        V brine=V(.681,.312,.274)*(.651f+a*.16f+b*.171f+scratches*.211f);
        brine=mix(brine,V(.227,.239,.464),s(.01f,.48f,-ray.y)*.661f);
        c=mix(brine,reflectedSky,.177f+spec*.627f);
        if(p.z<-1.92f&&p.z>-2.09f)c=mix(c,V(.117,.069,.146),.663f);
        if(p.z>3.06f&&p.z<3.177f)c=mix(c,V(.831,.404,.281),.491f);
        float oc=elliptical(p,0,0,6.25f,1.98f)*.797f;
        for(int side:{-1,1}){
            oc=max(oc,elliptical(p,-2.42f,side*.963f,1.12f,.53f)*.965f);
            oc=max(oc,elliptical(p,2.84f,side*.737f,1.05f,.473f)*.965f);
        }
        c*=1-oc;
        if(!control){
            float shift=(a*.7f+b*1.4f+scratches*.776f)*rough*(reflected.h*.019f);
            V copy=reflected.get(x*.5f+shift*.27f,y*.5f+shift*.79f);
            float fad=s(23.22f,4.1f,len2(V(p.x*.21f,0,p.z*.57f)));
            float weight=(.786f+.193f*spec)*(1-rough*.51f)*fad;
            if(copy.x>-.02f)c=mix(c,maxv(copy,0),weight);
            // Wet salt is sheared into long glinting bands through the
            // shutter. The two dark tracks stay at the contact widths.
            float grit=noise({path*.088f,p.z*23.73f,.29f})*cutoff;
            float stretch=noise({path*.132f,p.z*57.333f,1.27f})*cutoff;
            float bright=s(.58f,.833f,grit+stretch*.439f);
            float streaks=s(.25f,5.86f,p.z)*s(9.17f,3.9f,p.z);
            c+=V(.457,.373,.371)*(bright+.172f*stretch)*(1-.8f*oc)*(.419f+streaks);
            c*=1-.34f*s(.145f,.064f,fabsf(fabsf(p.z)-.972f))*s(-2.08f,-2.63f,p.x);
            c*=1-.27f*s(.126f,.032f,fabsf(fabsf(p.z)-.741f))*s(2.91f,2.36f,p.x);
            if(p.z>2.13f&&p.z<2.197f)c=mix(c,V(1.01f,.879f,.783f),.36f);
            if(p.z>2.517f&&p.z<2.561f)c=mix(c,V(1.02f,.921f,.801f),.45f);
        }
        c=mix(c,V(1.624,.851,.621),s(37,287,limit)*.59f);
    }
    if(ray.z<-.043f){
        // Evaluate the marker width swept through this exposure analytically.
        float dt=(-9.27f-eye.z)/ray.z;
        float h=eye.y+dt*ray.y;
        if(h>-.02f&&h<2.61f&&dt<limit){
            float px=eye.x+ray.x*dt+q.distance;
            float blur=control?.019f:q.speed*.00538f;
            float width=h>1.68f?.375f:.089f;
            float d=fracdist(px/23.711f)*23.711f;
            float cover=clampf((min(blur,width+d)-max(-blur,d-width))/(2*blur));
            V marker=h>1.68f?V(.726,.017,.011):h<.9f?V(.061,.046,.079):V(1.18,.838,.628);
            c=mix(c,marker,cover);
        }
    }
    return c;
}
void spray(Screen &film,Time q){
    // Ejection from each tyre runs in world time. A tilted sheet is broken
    // up by individual brine streaks before losing height to gravity.
    Random random{188212};
    float scale=film.h/1152.f;
    for(int axle=0;axle<2;axle++)for(float side:{-1.f,1.f}){
        float cx=axle?2.84f:-2.42f,cz=side*(axle?.737f:.963f);
        for(int j=0;j<(axle?1550:3140);j++){
            float age=fract(q.t*random.range(18.53f,24.35f)+random.f())*.298f;
            float aft=q.speed*random.range(.473f,1.11f);
            float v=(axle?4.1f:8.65f)*(.38f+.62f*q.speed/76.f)*powf(random.f(),1.93f)+.2f;
            float fan=side*random.range(-.5f,6.9f);
            float offset=random.u()*.121f;
            float radius=random.range(.72f,3.34f)*scale;
            float glow=random.f();
            float over=random.f();
            auto path=[&](float t){
                float spread=(1-expf(-t*5.12f))*.19531f;
                return V(cx-.104f-t*aft,.022f+spread*v-4.89f*t*t,cz+offset+spread*fan);
            };
            V a=path(age),b=path(max(0.f,age-random.range(.0051f,.0141f)));
            if(a.y<0||a.x<-15.6f)continue;
            float fade=s(.297f,.023f,age)*(.4f+.6f*s(23,76,q.speed));
            float intensity=(.155f+1.91f*sq(glow))*fade;
            V color=V(1.41,.841,.686)*(1+1.86f*sq(glow));
            if(over<.21f)color=V(.216,.168,.281);
            V p=film.cam.screen(a),d=film.cam.screen(b)-p;
            float width=max(.52f,radius*(.803f+age*7.27f));
            float k=intensity*(axle?.151f:.245f);
            if(d.x<.01f)continue;
            int l=max(0,int(p.x-width-1)),r=min(film.w-1,int(p.x+d.x+width+1));
            for(int x=l;x<=r;x++){
                float t=clampf((x+.5f-p.x)/d.x);
                V v=p+d*t;
                float r=width*(.573f+.71f*t);
                float A=k*(.49f+.53f*t);
                for(int y=max(0,int(v.y-r-1));y<=min(film.h-1,int(v.y+r+1));y++){
                    int i=y*film.w+x;
                    if(film.px[i].z>v.z)continue;
                    float amount=clampf(1-fabsf(y+.5f-v.y)/(r+.4f));
                    film.col[i]=mix(film.col[i],color,A*amount*amount);
                }
            }
        }
    }
}
void render(Image& target,float t){
    Time q(t);
    int k=2,w=target.w*k,h=target.h*k;
    float dolly=s(-.09f,.674f,t),pan=s(.298f,.573f,t);
    V eye(5.717f-3.84f*s(0,.391f,t)+4.219f*s(.39f,.995f,t),.554f+1.223f*pulse(t,.513f,.231f)+.397f*dolly,6.35f+6.25f*dolly+.493f*pulse(t,.499f,.169f)-1.167f*s(.661f,1,t));
    V look(1.079f-.691f*s(-.03f,.318f,t)-2.141f*pan+.315f*s(.691f,.997f,t)-.073f*pulse(t,.561f,.119f),1.02f+.513f*pan,0);
    Camera c(w,h,eye,look,35.64f+1.22f*pan,rad(-2.41f+2.02f*dolly));
    Scene sc;
    body(sc,q);parachute(sc,q);
    Camera reverse=c;reverse.cx*=.5f;reverse.cy*=.5f;reverse.lens*=.5f;
    reverse.eye.y*=-1;reverse.u.y*=-1;reverse.f.y*=-1;reverse.r.y*=-1;
    Image reflected(target.w,target.h);
    if(!control){
        Screen mirror(target.w,target.h,reverse);
        mirror.raster(sc);
        for(int y=0;y<target.h;y++)for(int x=0;x<target.w;x++)
            reflected(x,y)=mirror.px[y*target.w+x].mat?finish(mirror,x,y,q,true):V(-2);
    }
    Screen film(w,h,c);film.raster(sc);
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        int i=y*w+x;
        V d=unit(c.ray(x+.5f,y+.5f));
        V col=!film.px[i].mat?course(c.eye,d,q,reflected,x,y):finish(film,x,y,q,false);
        film.col[i]=col;
    }
    if(!control)spray(film,q);
    target.down(film.col,k);
    Image flare=target;
    for(auto& pixel:flare.c)pixel=maxv(pixel-V(1.33),0.f);
    flare.blur(max(1,target.w/151),2);
    for(int y=0;y<target.h;y++)for(int x=0;x<target.w;x++){
        V c=target(x,y)+flare(x,y)*.277f;
        float u=(x+.5f)/target.w-.5f,v=(y+.5f)/target.h-.5f;
        c*=1.213f*(1-.87f*u*u-.841f*v*v);
        c=V(1-expf(-c.x),1-expf(-c.y),1-expf(-c.z));
        float grain=rr(y*target.w+x+unsigned(t*143+.5f)*2885531u)*.009f;
        target(x,y)=sqrtv(maxv(0,c))+V(grain);
    }
}
}
