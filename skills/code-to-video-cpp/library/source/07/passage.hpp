// A maritime relief. All dimensions use one harbour coordinate system,
// with the bow travelling along +Z and each bridge leaf rotating about Z.
namespace passage {
enum Material{Sky,Chalk,Blue,Gold,Pale,Smoke,Sea,Foam,Glass,Black,Clay,Cloud,Wire};
struct Time{
    float t,angle,nose;
    Time(float t):t(t),angle(rad(73.5f)*s(.015f,.747f,t)),nose(-13.2f+t*22.63f){}
};
void medallion(Scene& sc,V pos,float radius){
    sc.cyl(pos,pos+Z*.11f,radius,Blue,36);
    sc.cyl(pos+Z*.107f,pos+Z*.166f,radius*.89f,Gold,36);
    sc.cyl(pos+Z*.17f,pos+Z*.212f,radius*.736f,Chalk,36);
    for(int i=0;i<16;i++){
        float a=i*tau/16;
        V n=X*cosf(a)+Y*sinf(a);
        sc.beam(pos+Z*.22f+n*(radius*.34f),pos+Z*.22f+n*(radius*.808f),radius*.072f,.084,Gold);
    }
    sc.cyl(pos+Z*.21f,pos+Z*.29f,radius*.377f,Blue,16,true);
    sc.cyl(pos+Z*.28f,pos+Z*.396f,radius*.241f,Gold,8,true);
}
void bridge(Scene& sc,Time q){
    for(int side:{-1,1}){
        float a=side*10.17f;
        V foot(a,0,0),pivot(a,3.65,0);
        sc.stone(foot+V(side*1.49f,.475,0),{4.55,3.69,5.63},.337,Chalk);
        for(int j=0;j<4;j++)sc.stone(foot+V(side*1.49f,1.82f+.29f*j,0),{4.95f-j*.164f,.246f,5.99f-j*.193f},.032,j==1?Gold:Chalk);
        sc.stone(foot+V(side*1.69f,3.1,0),{4.34,1.21,5.21},.159,Blue);
        sc.stone(foot+V(side*5.941f,2,0),{8.23,3.11,4.51},.111,Chalk);
        sc.stone(foot+V(side*5.941f,3.74,0),{8.23,.386,4.72},.056,Gold);
        for(int j=0;j<8;j++){
            V slit=foot+V(side*(2.73f+j*1.04f),1.397,2.29);
            sc.box(slit,{.78,3.7,.15},Blue);
            sc.cyl(slit+Y*1.66f,slit+Y*1.66f+Z*.15f,.39,Blue,16);
        }
        for(int h:{-1,1}){
            V p=foot+V(side*1.757f,0,2.18f*h);
            sc.stone(p+Y*6.475f,{2.015,9.56,1.03},.163,Chalk);
            sc.stone(p+Y*9.82f,{1.666,4.01,.951},.144,Pale);
            for(int j=-3;j<=3;j++){
                float u=j*.227f,m=10.566f-.88f*fabsf(u);
                sc.stone(p+V(u,(m+2.901f)*.5f,.54f*h),{.191f,m-2.901f,.338f-.174f*fabsf(u)},.045f,abs(j)==2?Gold:Chalk);
            }
            for(int j=0;j<4;j++)sc.stone(p+Y*(10.62f+j*.219f),{2.34f-j*.105f,.176,1.62f-j*.096f},.039f,j==1?Blue:Chalk);
            sc.stone(p+Y*11.715f,{1.163,1.35,1.215},.105,Gold);
            sc.stone(p+Y*11.813f,{1.271,.729,1.31},.105,Blue);
            for(int j=-1;j<=1;j++)sc.box(p+V(j*.37f,11.826f,h*.67f),{.056,.82,.079},Chalk);
            sc.tube(p+Y*12.409f,p+Y*13.982f,.842f,.109f,Chalk,4,true);
            sc.cyl(p+Y*13.9f,p+Y*14.86f,.044,Gold,10);
            for(float y:{5.47f,8.97f})sc.stone(p+Y*y,{2.22,.14,1.73},.014,Chalk);
            V sheave(a+side*.79f,10.94,2.085f*h);
            sc.cyl(sheave-Z*.48f,sheave+Z*.44f,.618f,Blue,28,true);
            if(h==1)medallion(sc,sheave+Z*.442f,.579);
            V upright(-side*cosf(q.angle),sinf(q.angle),0),normal(side*sinf(q.angle),cosf(q.angle),0);
            auto loc=[&](float x,float y,float z){return pivot+upright*x+normal*y+Z*z*h;};
            sc.cyl(loc(8.89f,.31f,1.451f),loc(8.89f,.31f,1.928f),.175f,Blue,16);
            sc.cyl(loc(8.89f,.31f,1.922f),loc(8.89f,.31f,2.019f),.112f,Gold,12);
            for(float z:{-.11f,.11f}){
                auto pin=loc(8.89f,.33f,1.731f+z);
                auto top=sheave+V(-side*.576f,.177f,z*h);
                sc.cyl(pin,top,.046f,Wire,12);
                V cable=top+X*(side*1.128f);
                float takeup=11.67f-len(pin-top);
                sc.cyl(cable,cable-Y*(1.87f+.694f*takeup),.034f,Blue,8);
                sc.stone(cable-Y*(2.53f+.694f*takeup),{.4f,1.36f,.187f},.044,Gold);
            }
            // Tapered truss sides, fascia and balustrade rotate as one span.
            auto depth=[](float x){return 1.52f-.071f*x;};
            for(int j=0;j<8;j++){
                float u=j*1.265f,v=u+1.265f,mid=(u+v)/2;
                sc.beam(loc(u,-depth(u),1.626f),loc(v,-depth(v),1.626f),.193,.286,Chalk);
                sc.beam(loc(u,-depth(u),1.764f),loc(v,-depth(v),1.764f),.067,.073,Gold);
                sc.beam(loc(u,.075,1.62f),loc(u,-depth(u),1.62f),.112,.259,Chalk);
                sc.beam(loc(u,-depth(u),1.61f),loc(mid,.03,1.61f),.159,.166,Pale);
                sc.beam(loc(mid,.03,1.61f),loc(v,-depth(v),1.61f),.157,.166,Pale);
                sc.beam(loc(u,-depth(u),-1.627f),loc(u,-depth(u),1.627f),.201,.193,Blue,Y);
                sc.cyl(loc(u,-depth(u),1.747f),loc(u,-depth(u),1.866f),.134f,Gold,8,true);
                for(int k=0;k<4;k++){
                    float x=u+.315f*k;
                    sc.beam(loc(x,.22f,1.579f),loc(x,.754f,1.579f),k==0?.095f:.041f,.075f,Chalk);
                }
            }
            sc.beam(loc(0,.779f,1.579f),loc(10.11,.779f,1.579f),.084,.077,Gold);
            sc.beam(loc(0,.149f,1.603f),loc(10.136,.149f,1.603f),.236,.321,Chalk);
            sc.beam(loc(0,.111f,1.774f),loc(10.136,.111f,1.774f),.071,.07,Blue);
            sc.beam(loc(10.083f,.157,1.61f),loc(10.083f,-depth(10.08f),1.61f),.231,.318,Gold);
            if(h==1){
                sc.block(loc(5.04f,.084f,0),upright*10.133f,normal*.293f,Z*3.27f,Blue);
                for(int i=0;i<12;i++)sc.block(loc(i*.855f+.222f,-.172f,0),upright*.142f,normal*.182f,Z*3.32f,Chalk);
                for(int j:{-1,1})sc.block(loc(5.06f,-.166f,j*.738f),upright*10.037f,normal*.199f,Z*.119f,Gold);
            }
        }
        sc.cyl(pivot-Z*2.804f,pivot+Z*2.769f,.735,Chalk,24,true);
        medallion(sc,pivot+Z*2.771f,.768);
    }
}
void buildings(Scene& sc){
    Random r{753541};
    for(int i=0;i<60;i++){
        float x=(i%2?1:-1)*r.range(7,46);
        float z=-r.range(7,40),w=r.range(1.7,4.6),d=r.range(2.2,4.6);
        float h=r.range(2.2,12.1)*(.728f+.39f*s(8,24,fabsf(x)));
        V p(x,-.422,z);
        sc.box(p+Y*(h*.5f),{w,h,d},Chalk);
        sc.box(p+Y*h,{w*1.01f,.387,d*1.02f},Pale);
        if(i%3){
            sc.box(p+Y*(h+.317f),{w*.725f,1.09f,d*.754f},Chalk);
            sc.box(p+Y*(h+.905f),{w*.46f,.541f,d*.481f},Pale);
        }else sc.tube(p+Y*(h+.1f),p+Y*(h+2.53f),w*.607f,.045f,Blue,4,true);
        for(int k=-2;k<=2;k++)sc.box(p+V(w*k*.174f,h*.555f,d*.5f),{w*.076f,h*.65f,.098f},Blue);
    }
    for(float side:{-1.f,1.f}){
        sc.box({side*15.041f,.481,-16},{11.42,1.78,32},Pale);
        for(int j=0;j<17;j++){
            sc.box({side*9.197f,.69,-j*1.85f},{.836,1.777,.38},Chalk);
            V pier(side*9.17f,1.127f,-j*1.85f);
            sc.stone(pier+Y*.377f,{.923f,.113f,.523f},.04f,Gold);
            sc.stone(pier+Y*.47f,{.961f,.099f,.559f},.04f,Chalk);
            for(int h=0;h<10;h++){
                auto ring=[&](int i,float r){float a=i*pi/10;return pier+V(-side*.067f,r*sinf(a)-.337f,r*cosf(a)-.924f);};
                sc.quad(ring(h,.683f),ring(h+1,.683f),ring(h+1,.836f),ring(h,.836f),Chalk);
                sc.tri(ring(0,0),ring(h,.683f),ring(h+1,.683f),Blue);
            }
            sc.box(pier+V(-side*.067f,-.802f,-.924f),{.05f,.937f,1.37f},Blue);
            sc.box(pier+V(-side*.132f,.573f,-.924f),{.57f,.088f,1.913f},Chalk);
            sc.cyl({side*8.927f,-1,-j*1.85f},{side*8.927f,1.99,-j*1.85f},.122,Blue,8,true);
        }
    }
}
V bow(Time q,float side,float u,float v){
    float y=-1.31f+v*(6.268f-.67f*s(0,7,u)+.087f*sin(u*.762f));
    float flare=.665f+.335f*v;
    float w=(.062f+3.63f*(1-expf(-.219f*u)))*flare;
    return {side*w,y,q.nose-u+.753f*(v-1)-.52f*sq(1-v)};
}
void liner(Scene& sc,Time q){
    auto p=[&](float x,float y,float z){return V(x,y,q.nose+z);};
    for(int side:{-1,1}){
        float heights[]={0,.221,.249,.793,.821,.934,.969,1};
        int mats[]={Black,Gold,Blue,Gold,Blue,Chalk,Gold};
        for(int i=0;i<35;i++){
            float a=i*.751f,b=a+.751f;
            for(int j=0;j<7;j++){
                sc.quad(bow(q,side,a,heights[j]),bow(q,side,a,heights[j+1]),
                    bow(q,side,b,heights[j+1]),bow(q,side,b,heights[j]),mats[j]);
            }
            V u=bow(q,side,a,1),v=bow(q,side,b,1);
            sc.quad(u,v,v-X*v.x,u-X*u.x,Chalk);
            sc.cyl(u,v,.074,Chalk,8,true);
            if(i>1){
                V n=unit(cross(Y,u-v))*side;
                for(float j:{.552f,.717f,.879f}){
                    V r=bow(q,side,a,j);
                    sc.cyl(r-n*.041f,r+n*.036f,.111f,j>.85?Gold:Pale,12,true);
                    sc.cyl(r+n*.033f,r+n*.046f,.077f,Black,12,true);
                }
            }
            if(i<12){
                sc.cyl(u,u+Y*.37f,.021,Chalk,7);
                sc.cyl(u+Y*.372f,v+Y*.372f,.023,Chalk,7);
            }
        }
        for(int i=0;i<5;i++){
            float v=.637f-i*.0325f;
            V a=bow(q,side,.042f,v),b=bow(q,side,1.1f,v+.074f);
            sc.beam(a+X*(side*.074f),b+X*(side*.094f),.089f,.077f,Gold,Y);
        }
    }
    sc.beam(p(0,-1,-1.2),p(0,4.99,.021),.179,.163,Gold,X);
    sc.beam(p(0,3.96,-.14),p(0,5.321,.072),.145,.221,Chalk,X);
    for(int j=0;j<4;j++){
        float w=6.05f-j*.523f,front=-5.415f-j*1.009f,y=4.14f+j*1.078f;
        sc.stone(p(0,y+.431f,front-7.53f),{w,1.052,15.06},.131,Chalk);
        sc.stone(p(0,y+.988f,front-7.52f),{w+.32f,.173,15.365},.078,Gold);
        sc.stone(p(0,y+.534f,front-7.49f),{w+.044f,.453,15.118},.1f,j==3?Glass:Blue);
        for(int i=-6;i<=6;i++)sc.box(p(w*i/13,y+.53f,front+.096f),{.076,.724,.095},Chalk);
        for(int side:{-1,1})for(int i=0;i<20;i++)sc.box(p(side*(w*.5f+.045f),y+.553f,front-i*.744f-.242f),{.079,.686,.075},Chalk);
    }
    for(int i=0;i<3;i++){
        float z=-10.69f-i*4.87f,y=11.176f-i*.281f;
        V a=p(0,8.23,z),b=p(0,y,z-.44);
        sc.cyl(a,b,.927f,Gold,20,true);
        sc.cyl(mix(a,b,.23f),mix(a,b,.29f),.94f,Chalk,20,true);
        sc.cyl(mix(a,b,.719f),mix(a,b,.929f),.978f,Blue,20,true);
        sc.cyl(b-Y*.231f,b,.991f,Chalk,20,true);
        for(int side:{-1,1})sc.cyl(a+X*(side*.998f),b+X*(side*.998f)+Y*.176f,.079f,Chalk,10);
    }
    V root=p(0,4.22,-3.622f),top=p(0,10.79,-3.622f);
    sc.tube(root,top,.132,.061,Gold,10,true);
    sc.cyl(top-X*1.74f-Y*1.213f,top+X*1.74f-Y*1.213f,.063,Chalk,10);
    sc.cyl(top-Y*.561f,top-Y*.422f,.189,Chalk,8,true);
    for(int side:{-1,1}){
        sc.cyl(top-Y*1.18f,p(side*2.41f,4.77,-5.27),.021,Gold,7);
        sc.cyl(top-Y*.31f,p(side*1.65f,8.05,-8.41),.034,Chalk,7);
    }
    // Small fishtail pennant in the wind from the advancing ship.
    for(int i=0;i<16;i++){
        auto flag=[&](float a,float v){
            float x=a*(1.62f-.537f*(1-fabsf(v*2-1))*s(.53,1,a));
            float wind=tau*(a*1.55f-q.t*4.5f);
            return top+V(-x,-.14f-.589f*v+.143f*a*sinf(wind),-.758f*a+.16f*sinf(wind)*a);
        };
        float a=i/16.f,b=(i+1)/16.f;
        sc.quad(flag(a,0),flag(a,1),flag(b,1),flag(b,0),Gold);
    }
}
void smoke(Scene& sc,Time q){
    // Long flutes divide and recombine as exhaust curls away from the stacks.
    for(int i=0;i<3;i++)for(int j=-2;j<=2;j++){
        auto flute=[&](float u,float k){
            float phase=u*1.78f-q.t*2.27f+i*1.384f;
            float fan=1-sq(cosf(u*pi*.5f));
            float x=u*(20.77f+2.64f*i)+sinf(phase*6.313f)*u*.65f;
            float h=u*6.46f+2.239f*(1-expf(-u*11.7f))+(.381f+fan*.167f)*sinf(phase*6.72f)*s(.03f,.24f,u);
            V p(x,11.119f-i*.281f+h,q.nose-11.17f-i*4.87f-5.65f*u);
            float taper=s(1,.447f,u);
            return p+V((j+k)*.272f,(j+k)*(.19f+u*.276f)*taper,.404f-.091f*j*j-k*k*.32f);
        };
        for(int l=0;l<64;l++){
            float a=l/64.f,b=(l+1)/64.f;
            for(float k:{-1.f,1.f})sc.quad(flute(a,0),flute(a,k*.49f),flute(b,k*.49f),flute(b,0),k>0?Smoke:Cloud);
        }
    }
}
void gulls(Scene& sc,Time q){
    for(int i=0;i<7;i++){
        float phase=q.t*13.7f+i*2.86f;
        V p(-13.15f+q.t*27.44f+1.17f*i,7.39f+1.207f*sinf(i*1.62f+q.t*4)+i*.526f,-4.3f+q.t*8-i*1.234f);
        V head=unit(V(1,-.04f,.549f)),wing=cross(head,Y);
        for(int side:{-1,1}){
            V root=p-head*.061f;
            V elbow=root+wing*(side*.414f)+Y*(.143f+.128f*sinf(phase));
            V tip=root+wing*(side*.857f)+Y*(.087f+.337f*sinf(phase-.85f))-head*.202f;
            V crest=elbow+head*.091f;
            sc.tri(root+head*.124f,elbow-head*.17f,root-head*.131f,Chalk);
            sc.tri(root+head*.124f,elbow-head*.17f,crest,Chalk);
            sc.tri(crest,elbow-head*.17f,tip,Chalk);
            sc.tri(crest-Y*.052f,elbow-head*.173f,tip,Pale);
        }
        sc.tube(p-head*.212f,p+head*.067f,.021,.066,Chalk,7,true);
        sc.tube(p+head*.063f,p+head*.219f,.066,.014,Chalk,7,true);
    }
}
struct Wave{
    float y,crest,foam;
};
Wave wave(float x,float z,Time q){
    float a=x*.684f+z*1.737f-7.21f*q.t;
    float b=x*1.626f-z*2.483f-13.395f*q.t;
    float c=sinf(a+.838f*cosf(b*.432f));
    float u=q.nose-z;
    float r=fabsf(x)-(.228f+.508f*u+.938f*s(0,3,u));
    float envelope=s(1.2f,-.24f,z-q.nose)*s(18,3,u);
    float swell=pulse(r,0,1.06f)*envelope;
    float y=.136f*c+.071f*sinf(b)+.033f*cosf(2.87f*a+.58f*b)+swell*(.679f+.183f*sinf(1.46f*u-15.7f*q.t));
    return {y,c,swell};
}
void water(Scene& sc,Time q){
    constexpr int nx=184,nz=193;
    V old[nx+1],now[nx+1];
    for(int j=0;j<=nz;j++){
        float z=-26.f+j*44.17f/nz;
        for(int i=0;i<=nx;i++){
            float x=-25.6f+i*51.2f/nx;
            Wave w=wave(x,z,q);
            now[i]={x,w.y,z};
            if(j&&i){
                int m=Sea;
                sc.quad(old[i-1],old[i],now[i],now[i-1],m);
            }
        }
        copy_n(now,nx+1,old);
    }
    // Curling flutes wrap the two outgoing bow waves. The white breaking
    // crests remain joined to the water by a wall of progressively darker facets.
    for(int side:{-1,1})for(int k=0;k<6;k++){
        auto rib=[&](float u,float v){
            float weight=s(-.1f,1.42f,u)*s(11.5f,2.53f,u);
            float radius=(.121f+.037f*sinf(1.87f*u+.876f*k-13.09f*q.t))*weight;
            float x=side*((.42f+.238f*k+radius*sinf(v))*s(-.16f,1.432f,u)+u*(.454f+k*.015f));
            float z=q.nose-u+.094f+radius*cosf(v);
            auto w=wave(x,z,q);
            float base=.302f+(.675f-.088f*k+.218f*sinf(2.27f*u-13.5f*q.t+.478f*k))*weight;
            float y=w.y+base*weight+radius*cosf(v);
            return V(x,y,z);
        };
        for(int i=0;i<60;i++){
            float u=i*.193f-.08f;
            for(int j=-3;j<3;j++){
                float a=j*.81f,b=a+.81f;
                sc.quad(rib(u,a),rib(u,b),rib(u+.193f,b),rib(u+.193f,a),j<0?Foam:Chalk);
            }
            for(float j:{-1.f,1.f}){
                V a=rib(u,j*2.43f),b=rib(u+.193f,j*2.43f);
                sc.quad(a,b,b-Y*1.623f,a-Y*1.623f,j>0?Pale:Sea);
            }
        }
    }
    // Droplets are chisel-shaped flying wedges, launched in the local frame
    // and then left behind by the advancing bow.
    for(int side:{-1,1})for(int i=0;i<115;i++){
        Random r{unsigned(i*269+side+1029)};
        float t=fract(r.f()+q.t*(2.61f+r.f()));
        float u=.936f+r.f()*1.87f+t*3.61f;
        float x=side*(.778f+.458f*u+t*r.range(.72f,2.83f));
        float z=q.nose-u;
        float y=.58f+r.f()*.531f+r.range(2,4.89f)*t-5.171f*t*t;
        if(y<=.05f)continue;
        V p(x,y,z),v=unit(V(side*3.9f,4.15f-10.34f*t,-3.61f));
        float size=(.061f+r.f()*.173f)*s(0,.18f,t);
        V a=unit(cross(v,Z))*size*.193f,b=unit(cross(v,a))*size*.251f;
        sc.tri(p-a,p+a,p+v*size,Chalk);
        sc.tri(p-a,p-b,p+v*size,Foam);
        sc.tri(p+a,p-b,p+v*size,Pale);
    }
}
V azure(V dir){
    V sun=unit(V(-.238f,.405f,-1));
    float u=dot(dir,unit(cross(sun,Y))),v=dot(dir,cross(unit(cross(sun,Y)),sun));
    float r=sqrtf(u*u+v*v),a=atan2f(v,u);
    float grid=fract(a*32.f/pi);
    V blue=mix(V(.421,.659,.758),V(.032,.144,.344),s(-.091f,.572f,dir.y));
    if(control)return blue;
    blue*=.964f+.064f*grid+.032f*s(.85f,1,grid);
    if(r<.121f)blue=V(.991,.776,.342)*(.98f+.05f*r/.121f);
    else if(r<.129f||(r>.145f&&r<.148f))blue=V(.989,.859,.613);
    else if(r<.204f&&grid<.083f)blue=V(.979,.826,.503);
    return blue;
}
V carve(const Screen& film,const Screen& shadow,int x,int y,V sun,Time q){
    int idx=y*film.w+x;
    auto pix=film.px[idx];
    V ray=unit(film.cam.ray(x+.5f,y+.5f));
    if(!pix.mat)return azure(ray);
    V p=film.at(x,y),n=unit(pix.n);if(dot(n,ray)>0)n=-n;
    float d=1/pix.z;
    float ao=1-film.occ(x,y,.419f,pix.z)*.85f;
    float sh=shadow.shade(p+n*.059f,.086f);
    float direct=dot(n,sun);
    float soft=clampf(.34f+.15f*n.y+.13f*n.z+.44f*sh*max(direct,0.f));
    V mid(.836,.805,.698),light(.992,.945,.806),dark(.241,.397,.529);
    switch(pix.mat){
        case Blue:mid=V(.104,.269,.401);light=V(.168,.414,.581);dark=V(.031,.072,.156);break;
        case Black:mid=V(.086,.134,.212);light=V(.154,.246,.341);dark=V(.01,.037,.094);break;
        case Sea:mid=V(.063,.281,.458);light=V(.289,.58,.682);dark=V(.015,.094,.222);break;
        case Pale:mid=V(.554,.683,.703);light=V(.853,.882,.812);dark=V(.161,.325,.458);break;
        case Foam:mid=V(.757,.814,.784);light=V(.994,.947,.819);dark=V(.387,.62,.722);break;
        case Wire:case Gold:mid=V(.849,.479,.141);light=V(.999,.801,.302);dark=V(.384,.232,.149);break;
        case Smoke:mid=V(.781,.817,.736);light=V(.899,.89,.783);dark=V(.58,.653,.62);break;
        case Cloud:mid=V(.45,.619,.661);light=V(.549,.713,.731);dark=V(.36,.509,.594);break;
        case Glass:mid=V(.174,.326,.447);light=V(.586,.761,.774);dark=V(.093,.153,.254);break;
    }
    if(control)return mid*(.37f+.84f*soft);
    float lit=clampf(direct*1.42f+.205f)*sh;
    float fill=clampf(.316f+.214f*n.y+.194f*n.z+.122f*n.x);
    float tone=clampf(lit*.762f+fill*.566f)*ao;
    float cut=(.47f*s(.17f,.209f,tone)+.289f*s(.59f,.629f,tone)+.241f*tone);
    V c=mix(mix(dark,mid,clampf(cut*1.78f)),light,clampf((cut-.533f)*2.14f));
    if(pix.mat==Sea){
        Wave g=wave(p.x,p.z,q);
        float glint=s(.932f,.985f,g.crest)*s(.091f,.142f,p.y);
        V ref=mix(V(.013,.106,.29),V(.238,.567,.693),s(-.154f,.213f,p.y));
        float wake=s(.356f,.688f,g.foam);
        c=mix(c,ref,.466f);
        c=mix(c,V(.781,.864,.798),glint*.882f);
        c=mix(c,V(.824,.862,.778),wake*.594f);
        float flow=p.z*2.918f-q.t*8.86f+.773f*sinf(1.05f*p.x+q.t*4.614f);
        float grooves=s(.101f,.079f,fracdist(flow*.327f));
        c*=.817f+.18f*s(.6f,2,g.crest+1.f)+.144f*grooves;
    }
    if(pix.mat==Gold)c+=V(.178,.174,.095)*pulse(dot(refl(ray,n),sun),.68f,.19f);
    // Narrow bevels catch the light on the upper-left. Occluded grooves
    // receive an ultramarine incision, as on a shallow limestone frieze.
    if(x>3&&x<film.w-4&&y>3&&y<film.h-4){
        float radius=s(.052f,.26f,pix.z)*.022f+.017f;
        int stride=min(3,max(1,film.w/871));
        int offset=stride*(1+film.w);
        float dd=max(.0001f,pix.z*pix.z);
        float dl=(pix.z-film.px[idx-offset].z)/dd,dr=(pix.z-film.px[idx+offset].z)/dd;
        float scale=clampf(1.5f-pix.z*.37f);
        c=mix(c,light,s(radius,.126f,dl)*.61f*scale);
        c=mix(c,dark,s(radius,.21f,dr)*.517f*scale);
        c*=1-.27f*s(.024f,.364f,-dl)*s(2.4f,.6f,-dl);
    }
    if(pix.mat==Wire){
        // Keep a crisp blue underside to the gilded cable even where
        // the cut bevel would otherwise turn gold against gold.
        float crest=dot(n,unit(Y-ray*ray.y));
        float upper=s(-.26f,.008f,crest);
        c=mix(V(.039f,.103f,.216f),mix(c,light,.67f),upper);
    }
    float t=s(17,67,d);
    if(pix.mat!=Sea&&pix.mat!=Foam)c=mix(c,V(.43,.654,.729),t*.82f);
    V k=p;
    if(fabsf(p.x)<4.21f&&p.z<q.nose+.3f&&p.y>1)k.z-=q.nose;
    if(fabsf(p.x)<10.16f&&p.y>2.04f&&fabsf(p.z)<1.92f&&p.y>4.f+q.angle) {
        float side=copysignf(1.f,p.x);
        k=rot(p-V(side*10.17f,3.65f,0),Z,side*q.angle);
    }
    float tooth=noise(k*V(16.31f,9.8f,13.137f))+.56f*noise(k*2.65f);
    c*=1+tooth*.044f;
    return c;
}
void render(Image& target,float t){
    int k=2,w=target.w*k,h=target.h*k;
    Time q(t);
    Scene sc;
    buildings(sc);bridge(sc,q);liner(sc,q);smoke(sc,q);gulls(sc,q);water(sc,q);
    V eye(2.31f-6.38f*t,1.67f-.511f*t,22.06f-2.417f*t);
    V aim(-.081f,5.312f+.183f*t,1.91f*t);
    Screen film(w,h,Camera(w,h,eye,aim,43.17f+4.37f*t));
    film.raster(sc);
    V sun=unit(V(-.84f,.83f,.339f));
    V orig(0,3.6f,-.38f);
    int size=target.w+target.w/2; Screen shadow(size,size,Camera(size,size,orig+sun*51,orig,39.88f,0,true),true);
    shadow.raster<true>(sc);
    for(int y=0;y<h;y++)for(int x=0;x<w;x++)film.col[y*w+x]=carve(film,shadow,x,y,sun,q);
    target.down(film.col,k);
    if(!control)for(int i=0;i<int(target.c.size());i++){
        float x=(i%target.w)/(float)target.w,y=(i/target.w)/(float)target.h;
        float grit=.0206f*rr(i+5482729u)+.009f*rr(i+uint32_t(t*143+.5f)*8631837u);
        target.c[i]=target.c[i]*(1-.21f*sq(x-.5f)-.11f*sq(y-.5f))+V(grit);
    }
}
}
