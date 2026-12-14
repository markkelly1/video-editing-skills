#pragma once
#include "atelier.hpp"
// The village is baked shortbread. Piping is built out of fluted frosting
// and the suspension rope, sheaves and rails are ropes of black liquorice.
struct Sugar{
    Pic& r;float t,x,front,rise,run,hit,stop,drop,shake,swing,ride;
    V biscuit=rgb(0xc4773d),edge=rgb(0x7f381e),toast=rgb(0xa95426),ginger=rgb(0xd98c43),dough=rgb(0xe59d55),cake=rgb(0x85351d);
    V iced=rgb(0xfff1d7),milk=rgb(0xffe3ae),blue=rgb(0x4d5e81),mint=rgb(0x207369),moss=rgb(0x224e4a),peel=rgb(0xffb23c),jam=rgb(0xcc1825),cherry=rgb(0xe62d2d),berry=rgb(0x7b162b),licorice=rgb(0x231528),truffle=rgb(0x381d27);
    V lamp=V(2.32f,1.11f,.307f);
    V key=unit(V(-.7f,.71f,.54f)),half,eye,car;
    Basis cab;
    Sugar(Pic& pic,float q):r(pic),t(q){
        run=ease(.034,.706,t);rise=ease(.12,.45,t);hit=ease(.636,.796,t);
        stop=ease(.799,.963,t);drop=ease(.756,.979,t);
        x=13.445f*t;
        if(t>.81f){
            float d=(t-.81f)/.19f;x=13.445f*(.81f+.19f*(d-.5f*d*d));
        }
        ride=ropeY(x);
        front=x-6.39f+5.36f*run+.39f*hit-1.14f*drop;
        shake=(.025f+.16f*hit-.061f*stop)*sinf(TAU*(t-.71f)*3.76f);
        swing=(-.063f*sinf(11*t)+.043f*sinf(t*28)+shake-.116f*stop+.094f*ease(.91,1,t))*(1-.87f*ease(.906f,1,t));
        V tip=V(x,ride-.074f,0);
        cab={rotZ(X,swing),rotZ(Y,swing),Z};
        car=tip-cab.y*1.49f;
        float widen=ease(.145,.619,t);
        float c= x-.48f-1.04f*widen+1.09f*stop;
        eye=V(c+1.91f-3.52f*run+.78f*stop,car.y+.54f+.61f*widen+.48f*stop,7.87f+.47f*widen-.65f*stop);
        r.camera(eye,V(c,car.y+.149f+.12f*hit,0),30.81f+6.43f*widen-4.72f*stop,-.057f+.09f*run+.021f*shake);
        half=unit(key+unit(eye-car));
    }
    float ropeY(float u){
        float wriggle=.128f*sinf(u*2.29f-44*t)*ease(.631,.71,t)*ease(.944,.75,t);
        return 2.38f-.129f*u+.00781f*sq(u-6.22f)+wriggle*ease(5.19,7.12,u)*ease(12.61,10.1,u);
    }
    V bake(V p,V n,V tone,float glaze=0,float occlusion=1){
        V v=unit(eye-p);if(dot(n,v)<0)n=-n;
        float nl=dot(n,key),lit=sat(.39f+.66f*nl),sky=sat(.29f+.72f*n.y);
        V light=V(.415,.452,.623)+V(.62,.444,.258)*lit+V(.081,.108,.147)*sky;
        float spec=q16(sat(dot(n,half)));
        float rim=q4(1-sat(dot(n,v)));
        float warmth=ease(-.5f,.86f,dot(n,unit(V(-.86f,.27f,-.32f))));
        V color=tone*light*occlusion+V(1,.658,.274)*(rim*.19f+.16f*warmth*.76f);
        color+=V(1,.888,.698)*((.033f+.22f*glaze)*spec+glaze*.6f*q4(spec));
        float fog=sat((-p.z-1.f)*.059f);
        return mix(color,rgb(0x9988aa)*(.84f+.18f*sat(p.y)),fog);
    }
    auto glaze(V c,float gloss=.1f,float a=1){return [=,this](V p,V n,float,float){return bake(p,n,c,gloss,a);};}
    template<class Shape,class Shade>
    void skin(int nu,int nv,Shape shape,Shade shade){
        vector<V> points((nu+1)*(nv+1));
        auto pos=[&](int i,int j)->V&{return points[clamp(j,0,nv)*(nu+1)+clamp(i,0,nu)];};
        for(int j=0;j<=nv;j++)for(int i=0;i<=nu;i++)pos(i,j)=shape(float(i)/nu,float(j)/nv);
        r.grid(nu,nv,[&](float u,float v)->Vert{
            int i=int(u*nu+.5f),j=int(v*nv+.5f);
            V p=pos(i,j),a=pos(i+1,j)-pos(i-1,j),b=pos(i,j+1)-pos(i,j-1);
            return {p,shade(p,unit(cross(a,b)),u,v)};
        });
    }
    void block(V ctr,V size,V tone,Basis frame={},float gloss=.03f,float bevel=.042f,int parts=7){
        V radius=size*.5f;
        float lip=min({radius.x*.74f,radius.y*.74f,radius.z*.74f,bevel});
        V widths=radius-V(lip);
        for(auto n:{X,Y,Z,-X,-Y,-Z}){
            V t=frame*n;if(dot(eye-ctr,t)<-lip)continue;
            V a=normal(n),b=cross(a,n);
            auto surface=[&](float u,float v){
                float x=-cosf(PI*u),y=-cosf(PI*v);
                V q=radius*(n+x*a+y*b);
                V v0={clamp(q.x,-widths.x,widths.x),clamp(q.y,-widths.y,widths.y),clamp(q.z,-widths.z,widths.z)};
                return ctr+frame*(v0+unit(q-v0)*lip);
            };
            skin(parts,parts,surface,[&](V p,V n,float u,float v){
                return bake(p,n,tone,gloss,.873f+.13f*sat(4*min({u,v,1-u,1-v})));
            });
        }
    }
    void line(V a,V b,float w,V dye,int sides=8){
        r.wire(1,sides,[&](float f){return mix(a,b,f);},w,glaze(dye,.2f));
    }
    void gum(V p,float radius,V col,int n=10){
        r.oval(p,radius*X,radius*Y,radius*Z,n,glaze(col,.74f));
    }
    void frosting(V start,V end,float width,V dye,int n=26,float lumps=.18f){
        V axis=unit(end-start),b=normal(axis),c=cross(axis,b);
        if(r.control){line(start,end,width,dye);return;}
        skin(n,12,[&](float u,float v){
            float a=TAU*v;
            float rad=width*(1+lumps*sinf(12*PI*u+.8f*sin(3*a))+.076f*sinf(5*a+3*u));
            return mix(start,end,u)+rad*(cosf(a)*b+sinf(a)*c);
        },glaze(dye,.16f));
    }
    void cane(V start,V end,float rad,int n=7){
        r.wire(n*18,28,[&](float f){return mix(start,end,f);},rad,[&](V p,V norm,float u,float a){
            float stripe=cosf(a*2.0f+TAU*n*u);
            return bake(p,norm,mix(iced,jam,ease(-.25f,.12f,stripe)),.48f);
        });
    }
    void scenery(){
        V sun=V(1.35f,3.96f,-14.4f);
        for(int j=0;j<r.h;j++){
            V v=r.ray(0,j),step=r.rt/r.focal;
            for(int i=0;i<r.w;i++){
                V ray=v+step*i;V p=eye+ray*((sun.z-eye.z)/ray.z);
                float d=rad(p.x-sun.x,p.y-sun.y);
                float a=ease(-1.03f,7.71f,p.y);
                V sky=mix(rgb(0xf69e77),rgb(0x34255f),a)+V(1,.58,.19)*(.95f/(1+.62f*d*d));
                sky+=V(1,.86,.53)*ease(1.31f,1.27f,d);
                r.buf[j*r.w+i]={sky,0};
            }
        }
    }
    void peak(V root,float rad,float tall,U seed,bool near=false){
        int n=near?94:52;
        auto surface=[&](float u,float v){
            float a=u*TAU;
            float curl=.037f*sinf(12*a+1.2f*v+seed)+.061f*cosf(7*a-.86f*v)+.061f*sinf(19*v+a*6);
            float rho=rad*powf(max(.0001f,1-v),.714f)*(1+curl);
            float x=root.x+rho*cosf(a)+v*rad*.28f*sn(seed+613);
            float y=root.y+tall*v;
            return V(x,y,root.z+rho*sinf(a));
        };
        skin(n,32,surface,[&](V p,V norm,float u,float v){
            float n=noise(p.y*8,p.x*7);
            V tint=mix(biscuit,cake,.32f+.19f*n+.224f*cosf(12*TAU*u+v*3));
            if(v>.51f+.041f*sinf(9*TAU*u+1.5f)+.11f*noise(u*28,seed))tint=mix(iced,blue,.21f+.1f*n);
            return bake(p,norm,tint);
        });
        if(!r.control)for(int i=0;i<2;i++){
            auto band=[&](float u){float f=.5f*u;
                float v=.602f-.125f*i+.047f*sinf(9*TAU*f+1.5f)+.057f*sinf(17*TAU*f+seed);
                return surface(f,v);};
            r.wire(86,7,band,[&](float u){return rad*(.014f+.029f*sq(sinf(27*u)));},glaze(iced));
        }
    }
    void pine(V center,float tall,U seed,bool close=false){
        float a=sn(seed);
        line(center,center+Y*(tall*.83f),.052f*tall,truffle);
        for(int i=0;i<4;i++){
            float level=.161f+.193f*i,base=tall*(.263f-.038f*i);
            V root=center+Y*tall*level+X*(a*level*.057f*tall);
            skin(close?32:17,close?14:7,[&](float u,float v){
                float angle=u*TAU;
                float w=1+.113f*sinf(7*angle+2*v+seed);
                float rho=base*w*powf(max(.001f,1-v),1.23f);
                float y=.359f*v+.034f*cosf(7*angle+2*v+seed)*(1-v);
                return root+V(rho*cosf(angle)+.04f*a*v*tall,tall*y,rho*sinf(angle));
            },[&](V p,V norm,float u,float v){
                V shade=v>.32f+.108f*cosf(u*TAU*7+seed)?iced:mix(moss,mint,i*.23f);
                return bake(p,norm,shade,.11f);
            });
        }
        if(close)for(int j=0;j<9;j++){
            float a=j*2.4f,h=.25f+.54f*rnd(j+seed);
            V p=center+tall*(h*Y+V(cosf(a),0,sinf(a))*(.27f-.21f*h));
            gum(p,tall*.022f,j%3==0?peel:jam);
        }
    }
    void cottage(V c,float sz,U h,bool platform=false){
        bool near=sz>1.17f;
        auto pt=[&](float a,float b,float d){return c+sz*V(a,b,d);};
        V stain=h%2==0?toast:edge;
        block(pt(0,.514f,0),V(1.68,1.068,1.11)*sz,stain,{},.014f,.049f*sz,near?10:5);
        for(int s:{-1,1}){
            V p=pt(0,1.69f,0),q=pt(s*1.058f,.893f,0);
            V d=unit(q-p),n=unit(cross(d,Z))*float(-s);
            Basis b={d,n,Z};
            block((p+q)*.5f,V(1.39f,.114f,1.456f)*sz,cake,b,.033f,.061f*sz);
            block((p+q)*.5f+n*(.091f*sz),V(1.433f,.121f,1.482f)*sz,iced,b,.084f,.11f*sz);
            frosting(p+Z*(.752f*sz),q+Z*(.752f*sz),.044f*sz,iced);
            V a=pt(s*.844f,.026f,.562f),top=pt(s*.844f,1.03f,.562f);
            if(near)cane(a,top,sz*.043f,4);else line(a,top,.031f*sz,milk);
            for(int k=0;k<7;k++)gum(mix(p,q,(k+.45f)/7)+(.773f*sz)*Z,.037f*sz,k%3==0?jam:k%3==1?peel:mint,8);
        }
        for(int s:{-1,1}){
            V a=pt(-.872f,1.004f,.569f*s),b=pt(.872f,1.004f,.569f*s),d=pt(0,1.662f,.569f*s);
            V col=bake(a,Z,stain);
            r.tri({a,col},{b,col},{d,col*.66f});
        }
        for(int j=0;j<3;j++){
            V o=pt((j-1)*.537f,.483f,.559f);
            V a=X*.155f*sz,b=Y*.223f*sz;
            V light=lamp*(.793f+.21f*rnd(h+j));
            r.quad({o-a-b,light},{o+a-b,light},{o+a+b,light*.71f},{o-a+b,light*.71f});
            for(int s:{-1,0,1}){
                line(o+s*a-b,o+s*a+b,.019f*sz,s==0?truffle:milk);
                line(o-a+s*b,o+a+s*b,.018f*sz,s==0?truffle:milk);
            }
        }
        V o=pt(0,1.21f,.582f);
        r.oval(o,.135f*sz*X,.135f*sz*Y,.03f*sz*Z,18,[&](V,V,float,float){return lamp;});
        r.wire(23,7,[&](float u){return o+.136f*sz*V(cosf(TAU*u),sinf(TAU*u),.044f);},.021f*sz,glaze(iced));
        line(o-X*.134f*sz,o+X*.134f*sz,.019f*sz,truffle);
        line(o-Y*.134f*sz,o+Y*.134f*sz,.019f*sz,truffle);
        if(!platform&&h%3!=0){
            block(pt(.516f,1.37f,-.236f),V(.218f,.64f,.185f)*sz,toast);
            frosting(pt(.358f,1.67f,-.236f),pt(.656f,1.67f,-.236f),.058f*sz,iced,15);
        }
        if(platform){
            for(int i=0;i<8;i++)cane(pt(-.848f,.043f,-.44f+i*.126f),pt(-.848f,.969f,-.44f+i*.126f),.026f*sz,4);
        }
    }
    void country(){
        scenery();
        for(int i=-3;i<8;i++)peak(V(i*3.5f,-3.86f,-10.34f),3.823f,6.637f+2.439f*rnd(i+20),i+16);
        for(int i=-2;i<6;i++)peak(V(i*4.8f+1.9f,-5.87f,-6.24f),3.114f,6.332f+1.619f*rnd(i+44),i+31);
        auto crust=[&](float x,float z){
            float v=(z+4.75f)/4.71f;
            return -1.33f-.108f*x+.25f*sinf(x*.761f)-1.67f*sq(v-.18f);
        };
        skin(134,18,[&](float u,float v){float x=-12+39*u,z=-4.75f+4.71f*v;return V(x,crust(x,z),z);},[&](V p,V n,float u,float v){
            float d=rad(saw((p.x-.62f)/3.49f)*3.49f,p.z+3.36f);
            return bake(p,n,iced,.06f,.99f-.41f*ease(1.97f,.79f,d));
        });
        for(int i=-7;i<14;i++){
            float x=i*1.72f+.26f*sn(i+12),z=-2.31f+.322f*sn(i+75);
            pine(V(x,crust(x,z)-.18f,z),1.085f+1.374f*rnd(i+23),i+99);
        }
        for(int i=-3;i<8;i++){
            float x=i*3.49f+.62f,z=-3.46f+.136f*sn(i+149);
            cottage(V(x,crust(x,z)-.262f,z),.928f+.572f*rnd(i+16),i+72);
        }
        vector<V> image(r.buf.size());
        for(size_t i=0;i<image.size();i++)image[i]=r.buf[i].c;
        soften(image,r.w,r.h,r.w*.00109f);
        for(size_t i=0;i<image.size();i++)r.buf[i].c=image[i];
    }
    V local(float x,float y,float z){return car+cab*V(x,y,z);}
    void passenger(){
        float panic=ease(.217,.379,t),hide=ease(.562,.688,t)*ease(.953,.844,t);
        V center=local(.008f+.133f*panic-.113f*stop,.304f+.073f*panic-.396f*hide,.299f);
        float tilt=.086f*sinf(19*t)+.26f*panic-.33f*stop;
        V x=cab*rotZ(X,tilt),y=cab*rotZ(Y,tilt),z=Z;
        auto pt=[&](float a,float b,float d){return center+x*a+y*b+z*d;};
        V shade=mix(dough,ginger,.44f);
        // Crouch behind the rail with the torso tucked inside the floor.
        float tuck=.178f*hide;
        r.oval(pt(0,-.529f+tuck,-.117f),x*.392f,y*(.462f-tuck),z*.261f,32,glaze(biscuit));
        r.oval(center,x*.381f,y*.357f,z*.167f,46,[&](V p,V n,float u,float v){
            float crumb=noise(u*18,v*16);
            return bake(p,n,mix(edge,shade,ease(.012f,.43f,abs(dot(n,z)))),.022f)*(.978f+.092f*crumb);
        });
        r.wire(49,6,[&](float f){return pt(.344f*cosf(TAU*f),.318f*sinf(TAU*f),.084f);},.013f,glaze(milk));
        for(int s:{-1,1}){
            float squint=1-.97f*ease(.51,.67,t)*ease(.94,.873,t);
            V eye=pt(.126f*s,.071f,.157f);
            r.oval(eye,.043f*x,.069f*y*squint,.023f*z,16,glaze(licorice,.84f));
            if(squint>.47f)gum(eye+x*.013f+y*.021f+z*.022f,.011f,iced);
            r.oval(pt(.191f*s,-.032f,.142f),x*.053f,y*.032f,z*.016f,12,glaze(cherry,.33f));
            r.wire(12,6,[&](float u){return pt(.126f*s+u*.111f-.056f,.203f-.052f*s*(u-.5f)*panic+.026f*sinf(PI*u),.132f);},.012f,glaze(iced));
            float waving=ease(.887f,.964f,t);
            V wrist=local(s*(.605f+.052f*sinf(t*19)-.097f*waving*sinf(66*t)),
                          .123f-.211f*hide+.221f*sinf(t*23+2*s)*panic+.129f*waving,.377f);
            V arm=pt(.203f*s,-.477f+tuck,-.043f);
            V mid=mix(arm,wrist,.49f)+cab.x*(s*.199f);
            r.wire(25,16,[&](float u){return tubeArc(arm,mid,wrist,u);},[&](float u){return .111f+.041f*sinf(PI*u);},glaze(biscuit));
            gum(wrist,.114f,berry,17);gum(wrist+X*(-s*.096f)+Z*.041f,.051f,berry,11);
            V a=tubeArc(arm,mid,wrist,.76f),d=unit(wrist-a),v=unit(cross(d,Z));
            r.wire(19,6,[&](float u){return a+.143f*(cosf(TAU*u)*v+sinf(TAU*u)*cross(d,v));},.022f,glaze(iced));
            r.oval(pt(.099f*s,-.383f,.119f),x*.122f,y*.071f,z*.051f,16,glaze(mint,.61f));
        }
        gum(pt(0,-.384f,.144f),.063f,cherry);
        float shock=ease(.245f,.37f,t)*ease(.967,.865,t);
        r.wire(25,8,[&](float u){
            return pt((u-.5f)*.249f,-.08f-.071f*sinf(PI*u)+.127f*shock*sinf(PI*u),.165f);
        },.017f,glaze(iced));
        if(shock>.1f)r.oval(pt(0,-.123f,.158f),x*(.061f*shock),y*(.081f*shock),z*.021f,14,glaze(truffle));
    }
    void gondola(){
        for(int s:{-1,1}){
            r.wire(142,9,[&](float v){
                float x=-13+v*26.523f;return V(x,ropeY(x),.116f*s);
            },.024f,glaze(licorice,.64f));
            V hitch=V(x+.221f*s,ropeY(x+.221f*s)-.021f,0);
            line(hitch+Z*.184f,hitch-Z*.184f,.097f,truffle,18);
            for(int i:{-1,1}){
                V c=hitch+Z*(i*.171f);
                r.oval(c,.119f*X,.119f*Y,.028f*Z,19,glaze(licorice,.48f));
                r.oval(c+.017f*Z,.082f*X,.082f*Y,.027f*Z,18,glaze(milk,.7f));
                line(c+.045f*Z-.066f*rotZ(X,-x*6),c+.045f*Z+.066f*rotZ(X,-x*6),.015f,toast);
            }
            V joint=local(s*.342f,.824f,0);
            cane(hitch,joint,.047f,4);
        }
        line(V(x-.312f,ropeY(x-.312f)-.085f,.053f),V(x+.312f,ropeY(x+.312f)-.085f,.053f),.041f,licorice);
        block(local(0,-.417f,0),V(2.012f,.646f,1.139f),jam,cab,.761f,.194f,16);
        block(local(0,-.733f,0),V(1.79f,.123f,1.003f),berry,cab,.541f,.054f,10);
        block(local(0,-.117f,0),V(2.015f,.114f,1.128f),peel,cab,.537f,.064f,10);
        block(local(0,.759f,0),V(2.252f,.223f,1.31f),jam,cab,.51f,.088f,12);
        block(local(0,.891f,0),V(2.201f,.123f,1.34f),iced,cab,.18f,.052f,9);
        for(int s:{-1,1}){
            for(int q:{-1,1}){
                V a=local(.943f*s,-.119f,q*.488f),b=local(s*1.031f,.756f,q*.55f);
                cane(a,b,.063f,4);
            }
            frosting(local(-1.069f,.864f,.661f*s),local(1.061f,.864f,.661f*s),.064f,iced,46,.296f);
            frosting(local(-.847f,-.612f,.547f*s),local(.847f,-.612f,.547f*s),.023f,milk);
            for(int j=-3;j<=3;j++){
                V p=local(j*.24f,-.369f,.567f*s);
                r.wire(21,6,[&](float u){
                    return p+cab*V(.11f*cosf(TAU*u)*(.72f-.23f*cosf(TAU*u*6)),.127f*sinf(TAU*u)*(.72f-.23f*cosf(TAU*u*6)),0);
                },.018f,glaze(iced));
                gum(p+Z*.024f,.038f,j%2==0?peel:mint);
            }
            for(int j=0;j<10;j++){
                float u=(j+.5f)/10;
                V p=local(-1.058f+2.116f*u,.837f,.573f*s);
                r.oval(p,cab.x*.109f,cab.y*(.064f+.099f*rnd(j+83)),Z*.118f,14,glaze(iced));
            }
            V glow=local(s*.991f,-.404f,.207f);
            r.oval(glow,cab.x*.081f,cab.y*.121f,Z*.129f,16,[&](V,V,float,float){return lamp;});
        }
        for(int k=-1;k<=1;k+=2){
            float offset=k*.478f;
            r.grid(1,1,[&](float a,float b)->Vert{
                return {local(offset+(a-.5f)*.956f,-.091f+.78f*b,-.52f),V(a,b,0)};
            },[&](int,V f,Pixel prev,float){
                float shine=.19f*ease(.06f,.01f,abs(f.x-.31f*f.y-.125f));
                return prev.c*.29f+rgb(0x613947)*.69f+V(shine);
            });
        }
        passenger();
    }
    void towers(){
        for(float u:{-1.892f,5.19f,12.61f}){
            V post(u,ropeY(u)+.045f,-.736f);
            for(int s:{-1,1}){
                cane(post+X*(s*.064f),V(u+s*.569f,-4.99f,-.736f),.087f,15);
                for(int i=1;i<7;i++){
                    V a=post+X*(s*.066f*i)-Y*(i*.75f),b=post-X*(s*.066f*(i+1))-Y*((i+1)*.75f);
                    line(a,b,.042f,biscuit);
                }
            }
            block(post+Z*.397f,V(.793f,.173f,1.125f),toast,{},.23f,.044f,7);
            frosting(post-X*.41f+Y*.115f,post+X*.41f+Y*.115f,.063f,iced);
            gum(post+.242f*Y,.115f,jam);
        }
    }
    void station(){
        V ground(14.64f,-1.56f,-.401f);
        block(ground+V(0,-1.77f,-.178f),V(7.01f,3.56f,3.12f),cake,{},.01f,.11f,12);
        block(ground+V(0,.023f,-.139f),V(7.132f,.179f,3.18f),iced,{},.01f,.089f,12);
        cottage(ground+V(.491f,.104f,-.204f),1.598f,14,true);
        V anchor(13.523f,ropeY(13.523f),.113f);
        cane(anchor-Y*2.461f,anchor,.081f,8);
        r.oval(anchor,X*.241f,Y*.241f,.055f*Z,28,glaze(licorice,.51f));
        r.oval(anchor+.041f*Z,X*.184f,Y*.184f,.061f*Z,25,glaze(iced,.51f));
        for(int j=0;j<6;j++){
            r.wire(12,7,[&](float u){
                float a=TAU*j/6+.827f*u;
                return anchor+.095f*Z+.166f*u*V(cosf(a),sinf(a),0);
            },[&](float u){return .009f+.024f*u;},glaze(jam,.68f));
        }
        gum(anchor+Z*.117f,.051f,peel);
        for(int j=0;j<5;j++){
            V a=ground+V(-3.54f,-.325f-j*.258f,1.379f);
            frosting(a,a+4.62f*X,.061f,j%2?berry:milk);
        }
        pine(ground+V(-2.62f,.08f,-1.29f),2.48f,29,true);
        for(int j=0;j<9;j++){
            V p=ground+V(-3.56f+.447f*j,-.023f,1.421f);
            r.oval(p,X*.237f,Y*(.178f+.16f*rnd(j+51)),Z*.229f,17,glaze(iced));
        }
    }
    void avalanche(){
        // Folding front: each advancing stratum rolls down the cliff as it travels.
        if(t<=.002f)return;
        float y0=car.y+2.739f*(1-rise)-.394f-3.48f*drop;
        auto fold=[&](float u,float v){
            float h=8.863f*v-4.083f;
            float swell=.176f*sin(5*h-11*t+u)+.124f*sin(10*h-23*t+3*u)+.113f*sin(8*u+21*t);
            float nose=.368f*swell-.242f*sq(h-.34f)+.22f*sinf(h*4+6*t);
            float a=PI*u;
            float roll=1-cosf(a*.782f);
            float xx=front+nose-5.65f*roll;
            float z=-.76f+1.73f*sinf(a)+.57f*swell+.224f*noise(13*u,12*v+6*t)+.14f*noise(23*u,29*v+14*t);
            float yy=y0+h+.42f*sinf(a*2+h+12*t)*sinf(PI*v)+.27f*sinf(16*u+14*t);
            return V(xx,yy,z);
        };
        skin(88,112,fold,[&](V p,V n,float u,float v){
            float a=.973f+.039f*sinf(v*52-u*7-16*t)+.027f*noise(p.x*16,p.y*12);
            return bake(p,n,mix(iced,blue,.11f*(1-sat(n.y))),.09f,a);
        });
        if(!r.control){
            // A rosette, a pulled peak and a half-fold can all come out
            // of the same six-point nozzle. Tilt the cut ends with the roll.
            for(int i=0;i<58;i++){
                float layer=.75f*(i%5)/5;
                float h=fpart(rnd(i+102)-t*(.39f+.49f*rnd(42+i)));
                float rad=(.289f+.491f*rnd(i+722))*(.64f+.36f*sinf(h*PI))*ease(.001f,.099f,h)*ease(.999f,.906f,h);
                if(rad<.005f)continue;
                V point=fold(.102f+layer*.93f,h)+V(.124f-.05f*layer,.082f,.215f);
                float phase=i*.39f+t*(3.1f+4.6f*rnd(i));
                float turns=rnd(4117+i)>.66f?1.23f:.22f+.68f*rnd(334+i);
                float push=.34f+.69f*rnd(240+i), squash=.55f+.44f*rnd(725+i);
                float roll=.97f*sinf(phase*1.22f+2*i), tilt=.69f*cosf(phase*.94f-i);
                auto path=[&](float u){
                    float arg=TAU*turns*u-phase;
                    V local((1-u)*cosf(arg),squash*(1-u)*sinf(arg),u*push-.27f-.34f*ease(.24f,0,u));
                    return point+rad*rotX(rotY(local,tilt),roll);
                };
                // Parallel transport the section so it will not flip as
                // a drooping tip rolls edge-on to the lens.
                constexpr int cuts=35;
                array<V,cuts+1> across,up;
                V axis=rotX(rotY(X,tilt),roll);
                for(int j=0;j<=cuts;j++){
                    float u=float(j)/cuts;
                    V tangent=unit(path(u+.005f)-path(u-.005f));
                    if(!j)axis=rotX(rotY(Z,tilt),roll);
                    up[j]=unit(cross(tangent,axis));
                    across[j]=axis=cross(up[j],tangent);
                }
                skin(cuts,30,[&](float u,float v){
                    int j=int(u*cuts+.5f);
                    float a=TAU*v;
                    float w=rad*(.505f+.16f*u)*ease(1.f,.69f+.12f*turns,u)*ease(0,.23f,u)*(1+.193f*sin(6*a+u*5));
                    return path(u)+w*(across[j]*cosf(a)+up[j]*sinf(a));
                },[&](V p,V n,float u,float v){
                    float shade=.98f-.12f*ease(.6f,.01f,u)-.09f*ease(.3f,-.8f,n.y);
                    return bake(p,n,mix(iced,milk,.09f*sin(4*PI*v+2*u)),.12f,shade);
                });
            }
            // The middle trestle parts the leading fold. Fragments peel
            // up over its crossbar, then a second spray shears off the car.
            for(int burst=0;burst<2;burst++)for(int i=0;i<19;i++){
                U k=21721+71*i+543*burst;
                float start=burst?93+13*rnd(k):74+5*rnd(k);
                float f=t*143-start;
                if(f<=0||f>=34)continue;
                float scale=(.058f+.19f*sq(rnd(k+5)))*ease(0,3,f)*ease(34,25,f);
                V p;
                if(!burst){
                    p=V(5.09f,.91f+.68f*sn(k+1),-.62f)
                     +V(.135f+.020f*sn(k+4),.076f+.082f*sn(k+2),.087f+.043f*sn(k+6))*f;
                }else{
                    p=V(13.445f*start/143-1.11f,.077f+.41f*sn(k+1),.39f)
                     +V(.059f+.021f*sn(k+4),.055f+.071f*sn(k+2),.069f+.034f*sn(k+6))*f;
                }
                p.y-=.0062f*f*f;
                float spin=TAU*rnd(k+8)+f*(.15f+.14f*rnd(k+7));
                skin(24,10,[&](float u,float v){
                    float a=TAU*u;
                    float w=scale*(1+.16f*cosf(6*a+v*3))*sinf(PI*powf(v,.67f));
                    V shape(w*cosf(a)+.72f*scale*v*v,(2.42f*v-1)*scale,w*sinf(a));
                    return p+rotZ(rotY(rotX(shape,spin*.76f),spin*.34f),spin);
                },glaze(iced,.13f));
            }
        }
        for(int i=0;i<273;i++){
            float life=fpart(2.77f*t+rnd(811+i));
            float h0=sn(i+81)*1.56f;
            float x0=front-.29f-.18f*h0*h0-.51f*rnd(i+51);
            float dx=(.39f+1.33f*rnd(i+76))*life;
            float dy=life*(.16f+3.17f*rnd(i+34))-life*life*3.57f;
            V p(x0+dx,y0+h0+dy,.066f+sn(i+74)*.79f+life*.38f);
            float rad=(.014f+.066f*sq(rnd(i+57)))*sinf(PI*life);
            if(i%7==0){
                V d=rotZ(X,life*(8+4*sn(i+622))+i);
                line(p-d*rad,p+d*rad,.49f*rad,i%2?cherry:peel,7);
            }else{
                r.oval(p,X*rad*1.32f,Y*rad,Z*rad,7,glaze(iced));
            }
        }
    }
    void finish(){
        for(int j=0;j<r.h;j++)for(int i=0;i<r.w;i++){
            int k=j*r.w+i;
            Pixel& pix=r.buf[k];
            if(pix.d<=0)continue;
            V p=eye+r.ray(i,j)/pix.d;
            float co=1;
            if(i>=6&&i<r.w-6&&j>=6&&j<r.h-6){
                for(int a:{5,-5,5*r.w,-5*r.w}){
                    float delta=(r.buf[k+a].d-pix.d);
                    co-=.098f*ease(.00015f,.00164f,delta)*ease(.022f,.006f,delta);
                }
            }
            if(p.y< -1.435f&&p.x>11.06f&&p.z<1.23f&&p.z>-1.89f){
                float h=rad((p.x-car.x-.142f)*.74f,p.z);
                co*=1-.41f*ease(1.21f,.46f,h);
            }
            float n=r.control?0:noise(45*p.x+.5f*p.z,44*p.y-3*p.z);
            pix.c*=co*(1+.075f*n);
        }
        r.print(.19f,.141f,.007f,.87f);
    }
    void shoot(){
        country();towers();station();avalanche();gondola();finish();
    }
};
