#pragma once
#include "atelier.hpp"
// Bone china, applied floral sprigs and burnished leaf. The bonnet follows the crown of the swan.
struct Service{
    Pic& r;float t;
    V ivory=rgb(0xfff6e5),butter=rgb(0xffe1bd),rose=rgb(0xe97582),pink=rgb(0xfca8ac),red=rgb(0xc34a5a),lake=rgb(0x863447),mint=rgb(0x4fb6b4),pale=rgb(0xb2dace),leaf=rgb(0x388782),night=rgb(0x16323d),gold=rgb(0xf6b141),beak=rgb(0xf3842e);
    V sun=unit(V(-.72,.81,.36)),bowl=V(-.935,0,0),stand=V(1.94,0,.21);
    V face,fwd,up,side,cap,lump,goal;
    float lift,reach,dip,snatch,show,tip,lean,open;
    Basis brim;
    Service(Pic& pic,float f):r(pic),t(f){
        lift=ease(.207,.434,t);
        reach=ease(.421,.712,t);
        dip=ease(.556,.715,t);
        snatch=ease(.724,.923,t);show=ease(.847,.998,t);
        float sweep=ease(.033,.954,t);
        float wiggle=.182f*ease(.025,.091,t)*ease(.146,.091,t)+.118f*ease(.123,.174,t)*ease(.218,.174,t);
        tip=.036f+.045f*lift-.899f*ease(.497,.715,t)+.762f*snatch+.059f*show;
        float yaw=.032f+.184f*lift+.51f*show;
        fwd=rotY(rotZ(X,tip),-yaw);up=rotY(rotZ(Y,tip),-yaw);side=rotY(Z,-yaw);
        open=.009f+.214f*ease(.472,.635,t)-.084f*ease(.654,.719,t);
        goal=stand+V(.036f,1.309f,.198f);
        V home=bowl+V(.039f,1.22f+wiggle,0);
        V raised=bowl+V(.571f,2.779f+.055f*sinf(25*t),.14f);
        V target=goal-fwd*.766f;
        V poise=mix(home,raised,lift);
        face=mix(poise,V(target.x,target.y+(1-dip)*1.04f,target.z),reach);
        face=mix(face,V(-.035f-.09f*show,2.729f-.11f*show,.21f+.14f*show),snatch);
        face.y+=.067f*sinf(34*(t-.91f))*show;
        lean=-.67f*wiggle+.143f*lift-.345f*reach+.371f*snatch+.119f*show*sinf(30*t);
        float rocking=-.04f*lift+.057f*reach-.146f*snatch;
        brim={rotZ(X,lean),rotX(rotZ(Y,lean),rocking),rotX(Z,rocking)};
        cap=face+brim.y*.268f;
        lump=t<.714f?goal:face+fwd*.766f;
        float reveal=ease(.176,.424,t);
        V camera=V(2.32f-3.13f*sweep,3.56f-.56f*lift+.56f*dip+.07f*show,9.09f+.54f*lift-.37f*reach);
        V aim=V(-.152f+.19f*lift+.44f*reach-.53f*snatch,1.221f+.58f*reveal-.244f*dip+.206f*snatch,.042f);
        r.camera(camera,aim,21.46f+5.69f*reveal-2.63f*dip+2.06f*snatch,.031f-.053f*sweep);
    }
    V kiln(V p,V n,V col,float metal=0,float ao=1){
        V v=unit(r.eye-p);if(dot(n,v)<0)n=-n;
        if(p.y<.218f){
            float d=rad(p.x-bowl.x-.173f,p.z-bowl.z+.07f);
            ao*=1-.46f*ease(1.53f,.68f,d);
        }
        if(p.y>.75f&&p.y<.85f&&p.x>1.1f)ao*=1-.33f*ease(.774f,.381f,rad(p.x-stand.x,p.z-stand.z));
        float nl=dot(sun,n);
        float porcelain=.523f+.349f*sat(.47f+nl*.65f)+.085f*sat(n.y+.36f);
        V wrap=mix(V(.91,.92,1.014),V(1.07,1,.92),sat(.47f+.63f*nl));
        float thin=q4(1-sat(dot(n,v)));
        V diffuse=col*wrap*(porcelain*ao)+V(.053,.026,.017)*sat(-n.y);
        if(r.control)return diffuse;
        V l=reflect(-v,n);
        float u=l.x/(abs(l.z)+.21f),w=l.y/(abs(l.z)+.21f);
        float window=ease(-.12,.041,w)*ease(1.23f,.98f,w)*ease(.98f,.86f,abs(u+.18f))*ease(.029,.068,abs(saw(u*2.52f+.29f)))*ease(.011,.053,abs(w-.48f));
        float soft=q16(sat(dot(l,unit(V(.58f,.8f,.12f)))));
        float sheen=q16(sat(dot(l,sun)));
        float strip=ease(.14f,.03f,abs(l.y-.16f+.067f*l.x))*ease(.23f,.6f,l.x);
        V env=mix(V(.22,.135,.11),V(.86,.73,.57),ease(-.11f,.25f,l.y));
        env+=V(.61,.76,.86)*q4(1-sat(abs(l.y+.41f)*3))*sat(-l.x);
        env+=V(.83,.762,.63)*(1.7f*window+2.12f*soft+strip+3.21f*sheen+4.11f*q4(sheen));
        float surf=.058f+.116f*thin;
        V skim=diffuse*(1-.29f*surf)+env*(surf*ao)+V(1.0,.897,.706)*(.62f*q4(sheen)+.099f*thin);
        V gilt=col*(env*1.04f+V(.116f*sat(nl)))*ao+V(.37,.33,.226)*(thin+.52f*window+soft);
        return mix(skim,gilt,metal);
    }
    auto glaze(V color,float metal=0,float ao=1){
        return [=,this](V p,V n,float,float){return kiln(p,n,color,metal,ao);};
    }
    template<class Shape,class Colour>
    void ware(int nu,int nv,Shape shape,Colour colour){
        vector<V> points((nu+1)*(nv+1));
        auto get=[&](int x,int y)->V&{return points[y*(nu+1)+x];};
        for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++)get(i,j)=shape(float(i)/nu,float(j)/nv);
        r.grid(nu,nv,[&](float u,float v)->Vert{
            int i=int(u*nu+.5f),j=int(v*nv+.5f);
            V p=get(i,j),a=get(min(i+1,nu),j)-get(max(0,i-1),j),b=get(i,min(j+1,nv))-get(i,max(j-1,0));
            V n=unit(cross(a,b));return {p,colour(p,n,u,v)};
        });
    }
    template<size_t N>
    void thrown(V center,Basis b,const array<V,N>& path,V color,int slices,int rings,float wave=0,float metal=0,float ao=1){
        ware(slices,rings,[&](float u,float v){
            V rv=spline(path,v);
            float a=TAU*u;
            float rho=rv.x*(1+wave*cosf(16*a)*sinf(PI*v));
            return center+b*V(rho*cosf(a),rv.y,rho*sinf(a));
        },[&](V p,V n,float u,float v){return kiln(p,n,color,metal,ao*(.935f+.068f*sat(v*3)));});
    }
    void ring(V c,Basis b,float radius,float y,float rail,V col,float metal=1,float ripple=0){
        r.wire(radius>.6f?126:68,10,[&](float s){
            float a=TAU*s;return c+b*V(radius*cosf(a),y+ripple*sinf(16*a),radius*sinf(a));
        },rail,glaze(col,metal));
    }
    void rosebud(V center,Basis b,float size,U seed){
        if(r.control)return;
        for(int i=0;i<10;i++){
            float k=i/9.f,spin=2.4f*i+.4f*rnd(seed);
            float w=.89f-.36f*k;
            V c=mix(red,rgb(0xfe8e9b),k);
            ware(14,8,[&](float u,float v){
                float a=spin+w*(2*u-1);
                float rho=.079f+.32f*k+.31f*v+.241f*k*v+.161f*sinf(PI*v);
                float h=.083f+v*(1.01f-.43f*k-.176f*sq(2*u-1))+.10f*sinf(TAU*u)*v;
                return center+size*(b*V(rho*cosf(a),h,rho*sinf(a)));
            },[&](V p,V n,float u,float v){return kiln(p,n,mix(c,ivory,.52f*q4(v)),0,.74f+.26f*v);});
        }
        r.oval(center+.82f*size*b.y,.14f*size*b.x,.14f*size*b.y,.14f*size*b.z,10,glaze(gold,1));
    }
    void frond(V p,V q,V axis,float width,V tone){
        V x=q-p,n=unit(axis),z=unit(cross(n,x));
        auto surface=[&](float u,float v){return mix(p,q,u)+width*sinf(PI*u)*(z*(2*v-1)+n*(.44f+.28f*abs(2*v-1)))+.035f*n*sinf(PI*u);};
        ware(14,6,surface,glaze(tone));
        r.wire(13,5,[&](float x){return surface(x,.5f)+n*.005f;},.0067f,glaze(gold,1));
    }
    void plate(V center,float size,V col){
        array<V,7> outline={V(.03,.035),V(.49,.032),V(.84,.071),V(1,.147),V(.941,.178),V(.618,.117),V(.001,.107)};
        for(auto& p:outline)p=p*V(size,1,1);
        thrown(center,{},outline,col,126,32,.015f);
        ring(center,{},size*.977f,.165f,.017f,gold);
        ring(center,{},size*.74f,.145f,.008f,gold);
    }
    void vessel(){
        plate(bowl,1.67f,ivory);
        thrown(bowl,{},array<V,5>{V(.36,.114),V(.743,.113),V(.796,.16),V(.65,.235),V(.62,.31)},mint,132,30,.016f);
        ring(bowl,{},.79f,.153f,.022f,gold);
        ring(bowl,{},.664f,.227f,.016f,gold);
        array<V,10> curve={V(.56,.232),V(.834,.315),V(1.117,.528),V(1.217,.836),V(1.178,1.071),V(1.015,1.283),V(.886,1.412),V(.915,1.487),V(.849,1.456),V(.678,.87)};
        thrown(bowl,{},curve,mint,198,80,.013f);
        ring(bowl,{},.917f,1.477f,.036f,gold);
        auto at=[&](float a,float y,float lift=.005f){
            float lo=0,hi=7.f/9.f;
            for(int i=0;i<11;i++) {float x=.5f*(lo+hi); if(spline(curve,x).y<y)lo=x;else hi=x;}
            float v=.5f*(lo+hi);
            float rho=spline(curve,v).x*(1+.013f*cosf(16*a)*sinf(PI*v))+lift;
            return bowl+V(rho*cosf(a),y,rho*sinf(a));
        };
        for(int i=0;i<3;i++)r.wire(172,8,[&](float u){
            return at(TAU*u,i==0?1.393f:i==1?1.209f+.018f*sinf(16*TAU*u):.397f);
        },i==2?.02f:.014f,glaze(gold,1));
        for(int i=0;i<40;i++){
            float a=TAU*i/40;
            V p=at(a,.462f,.005f);
            r.oval(p,X*.042f,Y*.046f,Z*.042f,10,glaze(ivory));
        }
        // A festoon of flowers is physically applied to the belly.
        for(int i=0;i<10;i++){
            float a=TAU*(i+.5f)/10;
            V n(cosf(a),0,sinf(a)),tangent(-sinf(a),0,cosf(a));
            r.wire(23,7,[&](float u){return at(a+u*.6283f,1.18f-.24f*sinf(PI*u));},.018f,glaze(gold,1));
            rosebud(at(a,1.115f,.021f),{tangent,n,Y},.135f,i+93);
            for(int j=0;j<6;j++){
                float f=.6283f*(j+.5f)/6.f;
                V pearl=at(a+f,1.137f-.24f*sinf(PI*f/.6283f),.019f);
                r.oval(pearl,X*.021f,Y*.021f,Z*.021f,8,glaze(ivory));
            }
            for(int s:{-1,1}){
                frond(at(a+s*.062f,1.115f),at(a+s*.21f,.998f),n,.056f,pale);
                frond(at(a+s*.018f,.921f),at(a+s*.136f,.642f),n,.077f,ivory);
                frond(at(a+s*.16f,.873f),at(a+s*.276f,.565f),n,.059f,pale);
            }
            V p=at(a,.791f,.021f);
            r.oval(p,Y*.19f,n*.058f,tangent*.054f,18,glaze(gold,1));
            r.oval(at(a,.957f,.029f),Y*.064f,n*.049f,tangent*.064f,14,glaze(ivory));
        }
        // Curl a pair of hollow gilded handles and their foliate terminals.
        for(int s:{-1,1}){
            auto scroll=[&](float u){
                V q=spline(array<V,8>{V(1.016,.48),V(1.33,.67),V(1.587,.889),V(1.694,1.214),V(1.524,1.37),V(1.226,1.28),V(1.221,1.089),V(1.411,1.143)},u);
                return bowl+V(s*q.x,q.y,.099f);
            };
            r.wire(66,16,scroll,[&](float u){return .072f+.029f*sinf(PI*u)-.039f*q4(u);},glaze(ivory,.1f));
            for(float side:{-.69f,.69f}){
                r.wire(66,7,[&](float u){V d=unit(scroll(u+.001f)-scroll(u-.001f));return scroll(u)+.075f*Z+cross(d,Z)*(.053f*side);},.017f,glaze(gold,1));
            }
            rosebud(scroll(.53f)+Z*.047f,{X,Z,Y},.115f,26+s);
            r.oval(scroll(1),X*.06f,Y*.06f,Z*.06f,14,glaze(gold,1));
        }
    }
    void bonnet(){
        array<V,7> profile={V(.843f,-.04f),V(.956f,-.002f),V(.912f,.086f),V(.75f,.143f),V(.54f,.344f),V(.33f,.44f),V(.002f,.469f)};
        thrown(cap,brim,profile,ivory,162,55,.013f);
        ring(cap,brim,.962f,.019f,.028f,gold);
        ring(cap,brim,.848f,.107f,.016f,gold);
        ring(cap,brim,.735f,.17f,.015f,mint,.14f);
        ring(cap,brim,.358f,.443f,.021f,gold);
        for(int i=0;i<18;i++){
            float a=TAU*i/18;
            V k=brim*V(sinf(a),0,cosf(a));
            auto stripe=[&](float f){
                float y=.159f+.289f*f;
                float radius=.737f-.316f*f-.095f*sq(f);
                return cap+brim.y*y+k*radius;
            };
            r.wire(14,6,stripe,.012f,glaze(gold,1));
            V p=cap+brim.y*.147f+k*.756f;
            r.oval(p,X*.033f,Y*.039f,Z*.033f,10,glaze(mint));
        }
        for(int i=0;i<5;i++){
            float a=TAU*i/5;
            V direction=brim*V(sinf(a),0,cosf(a));
            frond(cap+.46f*brim.y,cap+.537f*brim.y+.365f*direction,brim.y,.119f,leaf);
        }
        rosebud(cap+.437f*brim.y,brim,.284f,10);
        for(int s:{-1,1})rosebud(cap+.462f*brim.y+.191f*s*brim.x,brim,.146f,10+s);
    }
    void swan(){
        V start=bowl+V(-.155f,.934f,0);
        auto neck=[&](float u){
            V a=start+V(-.536f,1.17f+.99f*lift+.19f*reach,.043f);
            V b=face+V(-.77f,.124f+.51f*reach-.48f*snatch,-.05f);
            V end=face-.103f*fwd-.036f*up;
            return bez(start,mix(start,a,lift),mix(start,b,lift),end,u);
        };
        auto width=[&](float u){return .143f+.308f*sq(1-u)+.064f*q4(u);};
        r.wire(84,38,neck,width,[&](V p,V n,float u,float v){
            float shade=ease(1.15f,1.87f,p.y);
            return kiln(p,n,mix(cream(),ivory,.693f),0,.666f+.335f*shade);
        });
        // A spherical joint under the crown lets the long upper neck
        // swing out of a shorter fluted socket. Keep both lips registered
        // to the moving bend, with a dark recess beneath the gilding.
        float h=.373f;
        V pivot=neck(h),lower=unit(pivot-neck(h-.063f)),upper=unit(neck(h+.063f)-pivot);
        V axis=unit(cross(lower,Z));
        Basis cup={axis,lower,cross(axis,lower)};
        float radius=width(h);
        r.oval(pivot,X*(radius+.031f),Y*(radius+.031f),Z*(radius+.031f),44,glaze(ivory));
        thrown(pivot,cup,array<V,7>{V(radius+.039f,-.15f),V(radius+.059f,-.126f),V(radius+.065f,-.087f),V(radius+.062f,-.04f),V(radius+.061f,-.009f),V(radius+.042f,.006f),V(radius+.018f,.005f)},mint,96,24,.027f);
        ring(pivot,cup,radius+.051f,-.126f,.011f,gold);
        ring(pivot,cup,radius+.062f,-.017f,.018f,gold);
        ring(pivot,cup,radius+.034f,.003f,.008f,night,0);
        for(int i=0;i<16;i++){
            float a=TAU*i/16;
            V n=cup.x*cosf(a)+cup.z*sinf(a);
            r.oval(pivot+n*(radius+.067f)-lower*.074f,cross(n,lower)*.017f,lower*.032f,n*.013f,10,glaze(gold,1));
        }
        V lateral=unit(cross(upper,Z));
        ring(pivot,{lateral,upper,cross(lateral,upper)},radius+.014f,.102f,.011f,gold);
        V along=fwd,high=up,z=side;
        auto p=[&](float x,float y,float d){return face+x*along+y*high+d*z;};
        r.oval(face,.405f*along,.327f*high,.315f*z,56,[&](V q,V n,float u,float v){
            float shade=.777f+.185f*sat(.8f-dot(n,Y));
            return kiln(q,n,ivory,0,shade);
        });
        float blink=1-.94f*(ease(.438,.456,t)*ease(.487,.465,t)+ease(.698,.721,t)*ease(.775,.731,t));
        for(int s:{-1,1}){
            V root=p(.151f,.009f,s*.267f),n=unit(.33f*along+s*z),tan=unit(along-.33f*s*z);
            r.oval(root,.176f*tan,.087f*high,.039f*n,24,glaze(night));
            r.oval(root-.066f*tan+.014f*high+.024f*n,.107f*tan,blink*.106f*high,.042f*n,24,glaze(gold,1));
            r.oval(root-.066f*tan+.014f*high+.035f*n,.087f*tan,blink*.082f*high,.044f*n,24,glaze(night,.06f));
            if(blink>.39f){
                V dot=root-.092f*tan+.043f*high+.074f*n;
                r.oval(dot,.018f*tan,.018f*high,.014f*n,12,glaze(ivory));
            }
            for(int i=0;i<4;i++){
                V a=root-tan*(.108f+.012f*i)+high*(.085f*blink-.014f*i);
                V b=a-tan*(.046f+i*.008f)+high*.056f;
                r.wire(8,5,[&](float f){return tubeArc(a,a-.039f*tan,b,f);},[&](float f){return .0086f-.0069f*f;},glaze(night));
            }
            V cheek=p(-.093f,-.087f,.281f*s);
            r.oval(cheek,.078f*tan,.031f*high,.019f*n,20,glaze(pink,.15f,.84f));
        }
        r.oval(p(.326f,.055f,0),along*.109f,high*.112f,z*.171f,25,glaze(night));
        for(int s:{-1,1}){
            ware(48,26,[&](float u,float v){
                float a=TAU*v;
                float rad=ease(1.015f,.932f,u);
                float half=(s>0?.077f:.054f)*(1-.56f*u)*rad;
                float y=s*((s>0?.071f:.054f)*(1-.56f*u)+open*ease(0,.847f,u)-.017f*ease(.887f,1,u));
                float w=(.145f-.039f*u+.018f*sinf(PI*u))*rad;
                return p(.246f+.557f*u,y+half*cosf(a),w*sinf(a));
            },[&](V q,V n,float u,float v){
                V color=u<.116f?night:u>.795f?gold:beak;
                return kiln(q,n,color,u>.795f?.81f:.13f);
            });
        }
    }
    V cream(){return rgb(0xf6d1aa);}
    void sugar(V c,float side,float spin,float tilt,V tint,U seed){
        Basis b={rotY(rotZ(X,tilt),spin),rotY(rotZ(Y,tilt),spin),rotY(Z,spin)};
        auto facet=[&](V n,V a,V d,U faceID){
            ware(8,8,[&](float u,float v){
                V raw=n+(2*u-1)*a+(2*v-1)*d;
                V bounds=V(clamp(raw.x,-.854f,.854f),clamp(raw.y,-.854f,.854f),clamp(raw.z,-.854f,.854f));
                return c+.5f*side*(b*(bounds+.146f*unit(raw-bounds)));
            },[&](V p,V normal,float u,float v){
                U i=seed+175*faceID+int(u*8)+8*int(v*8);
                return kiln(p,normal,tint,.018f,.93f)*(.952f+.093f*sn(i));
            });
        };
        for(int s:{-1,1}){facet(s*X,Y,Z,1+s);facet(s*Y,X,Z,4+s);facet(s*Z,Y,X,7+s);}
    }
    void bonbons(){
        V p=stand;
        thrown(p,{},array<V,9>{V(.09,.012),V(.556,.02),V(.611,.069),V(.402,.14),V(.164,.25),V(.132,.514),V(.224,.646),V(.63,.683),V(.751,.718)},ivory,106,56,.056f);
        ring(p,{},.594f,.089f,.017f,gold);
        ring(p,{},.207f,.274f,.014f,gold);
        ring(p,{},.136f,.477f,.036f,gold);
        plate(p+.648f*Y,.849f,pink);
        for(int i=0;i<8;i++){
            V loc=p+V(.486f*cosf(i*PI/4),.87f,.486f*sinf(i*PI/4));
            sugar(loc,.223f,1.14f*i,.035f*sn(i+991),i%4==1?butter:ivory,i+163);
        }
        for(int x:{-1,1})for(int z:{-1,1})sugar(p+V(.112f*x,.871f,.112f*z),.226f,.011f,.015f,ivory,654+x+2*z);
        for(int i=0;i<3;i++){
            V loc=p+V(.16f*cosf(i*TAU/3),1.092f,.16f*sinf(i*TAU/3));
            sugar(loc,.241f,.137f*i,.14f*sn(i+91),ivory,i+498);
        }
        sugar(lump,.206f,-.216f-.51f*show,t<.714f?.04f:tip+.858f,red,928);
    }
    void parlour(){
        // Three sets of mouldings and glazed doors surround the tea table.
        r.clear(rgb(0xe1cbaf));
        auto pane=[&](V p,V a,V b,V c,float shade){
            r.quad({p,c*shade},{p+a,c*shade},{p+a+b,c},{p+b,c});
        };
        pane({-21,-2,-8},42*X,15*Y,rgb(0xc1d8c7),.6f);
        for(int i=-4;i<=4;i++){
            float x=i*3.42f+.76f;
            V c(x,-.26,-7.67f);
            pane(c-X*1.28f,X*2.56f,7.8f*Y,ivory*1.26f,.648f);
            for(int j=0;j<4;j++)pane(c+Y*(j*1.59f)-X*1.28f+Z*.016f,X*2.56f,.071f*Y,rgb(0xb9947e),.88f);
            for(int s:{-1,1})pane(c+X*(s*.443f)+Z*.016f,X*.075f,Y*7.88f,rgb(0xb9947e),.88f);
            V col=c+1.677f*X+.49f*Z;
            thrown(col,{},array<V,7>{V(.426f,-.052f),V(.44f,.48f),V(.327f,.591f),V(.27f,.714f),V(.22f,5.17f),V(.345f,5.37f),V(.479f,5.66f)},butter,36,36,.083f);
            for(float h:{.497f,.73f,5.17f,5.32f})ring(col,{},.347f,h,.036f,gold);
        }
        for(int i:{-1,1}){
            V c=V(i*5.17f,0,-6.2f);
            ware(66,24,[&](float u,float v){
                return c+V(i*(u*2.56f-1.38f*sq(v-.31f)*6),v*8,.39f*cosf(TAU*7*u)+.4f*v);
            },glaze(rose,.04f,.7f));
            V vase=V(i*4.18f,0,-3.57f);
            thrown(vase,{},array<V,6>{V(.424,0),V(.587,.154),V(.706,.895),V(.562,1.205),V(.30,1.61),V(.467,1.794)},mint,56,36,.033f);
            ring(vase,{},.468f,1.785f,.026f,gold);
            for(int j=0;j<19;j++){
                V bud=vase+V(.91f*sn(277+j),2.26f+.94f*rnd(118+j),.273f*sn(j+3));
                V dir=unit(bud-vase-Y*1.46f),a=unit(cross(dir,Z));
                r.wire(8,5,[&](float f){return mix(vase+1.42f*Y,bud,f);},.023f,glaze(leaf));
                rosebud(bud,{a,dir,cross(a,dir)},.327f,j+3);
            }
        }
        marble();
        vector<V> image(r.buf.size());
        for(size_t k=0;k<image.size();k++)image[k]=r.buf[k].c;
        soften(image,r.w,r.h,.0077f*r.w);
        for(int j=0;j<r.h;j++)for(int i=0;i<r.w;i++){
            int k=j*r.w+i;
            float z=r.eye.z+r.ray(i,j).z/max(.0001f,r.buf[k].d);
            r.buf[k].c=mix(image[k],r.buf[k].c,ease(-3,-1.33f,z));
        }
    }
    void marble(){
        auto occlude=[](V p,V o,float size){
            float d=rad(p.x-o.x,p.z-o.z)/size;
            return .48f/(1.f+q8(d*.949f))+.22f/(1.f+sq(d*.85f));
        };
        for(int j=0;j<r.h;j++){
            V dir=r.ray(0,j),step=r.rt/r.focal;
            for(int i=0;i<r.w;i++){
                int k=j*r.w+i;
                V v=dir+float(i)*step;
                if(v.y>=-.002f)continue;
                float depth=-r.eye.y/v.y;
                V p=r.eye+v*depth;
                if(p.z<-5.41f||r.buf[k].d>1.f/depth)continue;
                float shade=1-occlude(p,bowl,1.61f)-occlude(p,stand,.558f);
                float neckShadow=occlude(p,face-sun*(face.y/sun.y),.927f);
                float a=rad(p.x-bowl.x-1.5f,p.z+.5f),b=rad(p.x-stand.x-.98f,p.z+.34f);
                shade*=1-.176f*ease(1.82f,.54f,a)-.19f*ease(1.03f,.17f,b)-.14f*neckShadow;
                float g=noise(p.x*2,p.z*2);
                float line=abs(noise(p.x*3.1f+g,p.z*.74f-g*.33f));
                V tone=mix(rgb(0xf2c6bd),rgb(0xfdf1e1),.51f+.25f*g+.14f*noise(p.x,p.z));
                tone*=1-.038f*ease(.062f,.019f,line);
                float reflection=ease(-4.7f,.16f,p.z)*(.019f+.078f*cosf(1.59f*p.x));
                r.buf[k]={tone*shade+V(reflection),1/depth};
            }
        }
    }
    void shoot(){
        parlour();
        // Mirror the tea table in the polished stone. Use the reflected eye for the lower view.
        vector<Pixel> backdrop;backdrop.swap(r.buf);r.buf.resize(backdrop.size());
        int oldW=r.w,oldH=r.h; auto oldEye=r.eye,oldUp=r.up,oldRt=r.rt,oldForward=r.forward;
        if(!r.control){
            r.w/=2;r.h/=2;r.focal*=.5f;r.hoff*=.5f;r.voff*=.5f;
            r.eye.y*=-1;r.up.y*=-1;r.rt.y*=-1;r.forward.y*=-1;
            vessel();bonbons();swan();bonnet();
            vector<V> ref(r.w*r.h);
            for(size_t k=0;k<ref.size();k++)ref[k]=r.buf[k].d>0?r.buf[k].c:V(.864,.812,.783);
            soften(ref,r.w,r.h,.0039f*r.w);
            r.w=oldW;r.h=oldH;r.focal*=2;r.hoff*=2;r.voff*=2;
            r.eye=oldEye;r.up=oldUp;r.rt=oldRt;r.forward=oldForward;
            for(int j=0;j<r.h;j++)for(int i=0;i<r.w;i++){
                int k=j*r.w+i;
                float z=r.eye.z+r.ray(i,j).z/max(.0001f,backdrop[k].d);
                if(z<-2.37f)continue;
                V reflection=ref[(j/2)*(r.w/2)+i/2];
                backdrop[k].c=mix(backdrop[k].c,reflection,.224f*ease(-2.34f,-.48f,z));
            }
        }
        r.buf.swap(backdrop);vessel();bonbons();swan();bonnet();
        for(auto& px:r.buf){
            auto shoulder=[](float a){return a<.743f?a:.743f+.311f*(1-1.f/(1+(a-.743f)*3.21f));};
            px.c=V(shoulder(px.c.x),shoulder(px.c.y),shoulder(px.c.z));
        }
        r.print(.093f,.087f,.006f,.914f);
    }
};
