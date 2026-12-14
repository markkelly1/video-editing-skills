#pragma once
#include "loom.hpp"
namespace grass {
constexpr V straw=rgb(0xe3a23f),oat=rgb(0xf8d574),gold=rgb(0xf3b539),honey=rgb(0xb1631e),palm=rgb(0xffecc0),
    black=rgb(0x191020),berry=rgb(0xd63228),peach=rgb(0xf18768),lagoon=rgb(0x0d999b),blue=rgb(0x2061ab),wood=rgb(0x924128),sea=rgb(0x0c434e);
struct Winder {
    Stage&s;
    // P maps (turn around the axis, progression through the whole coil).
    // One continuous winding plus a spaced vertical palm binding. The latter
    // ducks into the gap at every turn and tightens as neighbouring turns part.
    template<class P,class Out> void wind(int turns,int slices,float r,int ties,V colour,P pt,Out outward,bool lining=true){
        // Flatten the bundle against its neighbours. Estimate the pitch in the
        // tangent plane so neighbouring turns still touch over a changing flare.
        int n=turns*slices;
        struct Row{V p,out,cross,c;float width,length;};
        vector<Row> row(n+1);
        for(int i=0;i<=n;i++){
            float u=i/float(n),a=tau*turns*u;
            V p=pt(a,u),out=unit(outward(a,u)),axis=unit(pt(a+.009f,u)-pt(a-.009f,u));
            V normal=unit(out-axis*dot(out,axis)),side=unit(cross(normal,axis));
            float l=i?row[i-1].length+len(p-row[i-1].p):0;
            float lo=max(0.f,u-.002f),hi=min(1.f,u+.002f);
            float step=abs(dot(side,pt(a,hi)-pt(a,lo)))/((hi-lo)*turns);
            float w=clamp(.589f*step,.621f*r,1.685f*r);
            V tint=colour*(1+.093f*sn(u*37.73f+1.453f*turns)+.077f*sn(u*73.263f));
            row[i]={p,normal,side,tint,w,l};
        }
        if(lining)s.grid(slices,turns,RIB,[&](float a,float u){
            return Point(pt(a*tau,u)-outward(a*tau,u)*(.54f*r),honey,u,a);
        },true);
        s.grid(8,n,CLOTH,[&](float v,float u){
            auto &q=row[int(u*n+.5f)];
            V p=q.p+q.out*(cs(tau*v)*r*.673f)+q.cross*(sn(tau*v)*q.width);
            return Point(p,q.c,q.length,tau*v*r);
        },true);
        if(s.control)return;
        for(int i=0;i<ties;i++){
            s.tube(5*turns,5,SEAM,palm,[&](float u){
                float phase=tau*(turns*u-float(i)/ties);
                float a=tau*i/ties+.032f*sn(phase*.5f);
                float taut=.606f+.228f*cs(phase);
                return pt(a,u)+outward(a,u)*(taut*r);
            },max(.0051f,r*.236f));
        }
    }
    void gourd(V p,V size,int turns,int ties,V col,float shape=0,Frame f={}){
        Local object(s,{p,f.x,f.y,f.z});
        auto profile=[&](float a,float u){
            float b=pi*(u-.5f),y=sn(b),r=cs(b)*(1-shape*y);
            return size*V(sn(a)*r,y,cs(a)*r);
        };
        float rad=.796f*pi*(size.x+size.y)/(3.07f*turns);
        auto normal=[&](float a,float u){return unit(profile(a,u));};
        wind(turns,turns>13?36:25,rad,ties,col,profile,normal);
    }
    void shell(V p,float rad,int turns,V col,Frame f={}){
        Local object(s,{p,f.x,f.y,f.z});
        wind(turns,27,.531f*rad/turns,9,col,[&](float a,float u){
            return V(rad*u*cs(a),rad*u*sn(a),.329f*rad*u*u);
        },[&](float a,float u){return unit(Z-V(cs(a),sn(a),0)*(.481f*u));});
    }
};
struct Act {
    float t,breath,puff,unfold,retract,buck,land,recover,beat;
    V player,mouth,root,muzzle,lip,axis;
    Frame skull;
    static constexpr int count=6;
    float tube[count+1];
    Act(float t):t(t){
        breath=window(1,29,37,54,t);
        puff=window(25,41,66,90,t)+.446f*g(t,8,3.61f)+.391f*g(t,19,3.83f);
        unfold=S(35,76,t);retract=S(82,99,t);buck=S(94,118,t);
        land=S(113,126,t);recover=S(126,139,t);
        beat=.051f*sn(.473f*t);
        float bounce=sn(.517f*pos(t-123))*expf(-.127f*pos(t-123));
        player={-2.247f-.192f*puff+.097f*retract,1.588f+.09f*breath-.099f*puff-.17f*land+.082f*recover+beat*(1-land),0};
        skull=pose(player,1.121f-.082f*puff-.794f*buck,.081f*breath-.133f*buck,.068f*sn(t*.108f)-.137f*land);
        mouth=skull(0,-.104f,.484f)+V(.43f,-.238f,-.162f)*buck;
        root=mouth+V(.631f,.379f-.211f*buck,.01f);
        tube[0]=0;
        for(int k=0;k<count;k++){
            float spread=S(34+4.08f*k,56+4.08f*k,t)*(1-S(80+1.57f*k,95+1.57f*k,t));
            tube[k+1]=tube[k]+.027f+.529f*spread;
        }
        float span=.706f+.152f*unfold-.066f*retract+.092f*land;
        float theta=buck*1.5f*pi+.026f*sn(t*.248f)*(1-land)+.121f*bounce;
        axis=roll(X,theta);
        V base=root+X*(tube[count]+.343f);
        V plain=base+X*span;
        V returnPoint={player.x+.064f+.038f*bounce,2.382f-1.012f*land+.523f*recover+.089f*bounce,.098f};
        lip=mix(plain,returnPoint,buck)+V(.189f*sn(pi*buck),.954f*sn(pi*buck),.312f*sn(pi*buck));
        muzzle=lip-axis*span;
    }
};
struct Band:Winder{
    float t;Act a;
    Band(Stage&s):Winder{s},t(s.t),a(s.t){}
    void ear(float e,float scale,float flop){
        V p{e*.386f*scale,(.29f-.061f*flop)*scale,-.114f*scale};
        Local k(s,pose(p,e*(.226f-.764f*flop),.146f+flop*.634f,-e*(.168f+.41f*flop)));
        shell({},.239f*scale,8,gold);
        s.egg(Z*.015f*scale,V(.166f,.167f,.038f)*scale,peach,LINEN,22,16);
        s.tube(34,7,CLOTH,straw,[&](float u){return V(.241f*sn(tau*u),.236f*cs(tau*u),.078f)*scale;},.027f*scale);
    }
    void face(Frame f,float sc,float open,float blow,float flop,float look){
        Local k(s,f);
        for(float e:{-1.f,1.f})ear(e,sc,flop);
        // The muzzle is the lower end of a pear-shaped coil, with puffed cheeks.
        wind(19,33,.033f*sc,14,straw,[&](float angle,float u){
            float b=pi*(u-.5f),h=sn(b),r=cs(b);
            float x=.391f*sn(angle)*r*(1+.046f*h);
            float z=.335f*cs(angle)*r+.089f*(1-h)*(.82f-.611f*h);
            return V(x,.388f*h,z)*sc;
        },[&](float angle,float u){float b=pi*(u-.5f);return V(sn(angle)*cs(b),sn(b),cs(angle)*cs(b));});
        for(float e:{-1.f,1.f}){
            V c{e*(.136f+.084f*blow),-.106f,.331f};
            gourd(c*sc,V(.142f+.089f*blow,.116f+.112f*blow,.121f+.083f*blow)*sc,8,5,oat);
            V socket{.157f*e,.105f,.378f};
            Frame eye=pose(socket*sc,e*.331f,-.116f);
            {Local h(s,eye);
                float b=.006f+.095f*open;
                s.egg({},{.078f*sc,b*sc,.055f*sc},black,EYE,18,12);
                if(open>.2f){
                    s.egg(V(-.019f+.02f*look,.031f*open,.052f)*sc,V(.022f,.022f*open,.009f)*sc,palm,GLINT,9,7);
                    s.egg(V(.027f,-.016f*open,.049f)*sc,V(.009f,.009f*open,.006f)*sc,palm,GLINT,8,5);
                }
                s.tube(15,6,MATTE,black,[&](float u){
                    return V((u-.5f)*.191f,.097f*open+.041f*sn(pi*u)+.021f*blow*e*(.5f-u),.023f)*sc;
                },[&](float u){return .013f*sc*sn(pi*u);});
            }
            for(int j=-1;j<=1;j++)s.tube(13,4,LINE,palm,[&](float u){
                V p{e*(.117f+.387f*u+.088f*blow),-.089f+(.16f*j+.043f*sn(t*.281f+e))*u,.433f-.076f*sq(u)+.057f*blow};
                return p*sc;
            },[&](float u){return .0061f*sc*(1-.57f*u);});
        }
        s.egg(Z*.463f*sc,V(.091f,.067f,.073f)*sc,black,EYE,19,14);
        s.egg(V(0,-.137f,.438f)*sc,V(.072f+.029f*blow,.025f+.035f*blow,.046f)*sc,berry,LINEN,13,9);
    }
    void tail(V base,float sc,float e){
        s.tube(52,8,CLOTH,straw,[&](float u){
            float a=5.86f*u+.311f*sn(t*.221f);
            return base+V(e*(.847f*u-.171f*sn(a)),.082f+.414f*sq(u)*(.39f+.611f*cs(a)),.226f*sn(a))*sc;
        },[&](float u){return (.033f-.024f*u)*sc;});
    }
    void shoe(V p,float sc,float angle){
        gourd(p,V(.123f,.093f,.231f)*sc,7,4,honey,0,pose({},angle));
        s.egg(p-Y*.067f*sc,V(.129f,.029f,.232f)*sc,black,MATTE,17,8,pose({},angle));
    }
    void arm(V shoulder,V wrist,float sc,V cuff,float side){
        V elbow=mix(shoulder,wrist,.451f)+V(.157f*side,-.229f,.119f)*sc;
        auto p=[&](float u){return quadbez(shoulder,elbow,wrist,u);};
        s.tube(18,12,CLOTH,straw,p,[&](float u){return (.073f+.033f*u)*sc;});
        s.tube(7,12,LINEN,cuff,[&](float u){return p(.65f+.182f*u);},.115f*sc);
        gourd(wrist,V(.118f,.104f,.106f)*sc,6,3,oat);
    }
    void player(){
        V p=a.player;
        V body={p.x-.103f,.816f-.056f*a.land,-.067f};
        tail(body+V(0,-.672f,-.168f),1,-1);
        for(float e:{-1.f,1.f}){
            V sole={body.x+.192f*e,.107f,.127f*e};
            shoe(sole,1.167f,.65f*e+.47f);
            s.tube(6,12,CLOTH,honey,[&](float u){return mix(sole,body+V(.096f*e,-.291f,0),u);},.091f);
        }
        gourd(body,{.382f+.044f*a.breath,.562f-.056f*a.land,.367f},21,11,straw,.16f);
        {Local suit(s,pose(body,.997f));
            s.tube(35,10,LINEN,berry,[&](float u){return V(.331f*sn(tau*u),.242f,.322f*cs(tau*u));},.053f,Y);
            for(float e:{-1.f,1.f})s.egg({.112f*e,.222f,.331f},{.142f,.089f,.052f},berry,LINEN,16,9,pose({},0,0,.269f*e));
            s.egg({0,.225f,.372f},{.055f,.059f,.067f},black,MATTE);
            for(int k=0;k<3;k++)s.egg({0,.018f-.114f*k,.381f},{.032f,.032f,.028f},black,EYE,10,6);
        }
        float open=1-.947f*max({g(t,22,2.1f),g(t,42,4),g(t,71,4.3f),g(t,124,5.1f)});
        face(a.skull,1,open,a.puff,a.land,.7f);
        for(float e:{-1.f,1.f}){
            V grip=a.mouth+V(e*.158f+.369f,-.221f,.192f*e);
            arm(body+V(.137f,.192f,.241f*e),grip,1,berry,e);
        }
    }
    void pipe(){
        auto m=a.mouth;
        V p=m+V(.422f,.016f,.019f),q=m+V(.631f,-.279f,-.017f),r=m+V(.201f,-.311f,.025f);
        s.tube(17,14,CLOTH,gold,[&](float u){return mix(m,p,u);},[&](float u){return .047f+.069f*power8(1-u);},Y);
        auto path=[&](float u){
            if(u<.257f)return cubic(p,p+X*.304f,q+X*.167f,q,u/.257f);
            if(u<.539f)return cubic(q,q-X*.106f,r+X*.167f,r,(u-.257f)/.282f);
            return cubic(r,r-X*.276f,r+Y*.699f-X*.221f,a.root,(u-.539f)/.461f);
        };
        s.tube(77,14,CLOTH,gold,path,.061f);
        for(int i=1;i<42;i++){
            float u=i/42.f;
            s.stick(path(u-.0026f),path(u+.0026f),.063f,i%3?straw:palm,i%3?CLOTH:SEAM,10);
        }
        for(int j=0;j<3;j++){
            V v=m+V(.304f+.096f*j,-.319f,.093f);
            s.stick(v,v+Y*.416f,.028f,honey,CLOTH,9);
            s.egg(v+Y*(.418f+.022f*sn(t*.547f+j)),{.043f,.019f,.051f},berry,LINEN,10,6);
        }
        V x=a.root+X*(a.tube[Act::count]+.536f);
        for(int k=0;k<=Act::count;k++){
            float rad=.068f+.024f*k;
            V start=a.root+X*a.tube[k];
            auto p=[&](float b,float u){return start+V(.617f*u,rad*cs(b),rad*sn(b));};
            wind(11,18,.0275f,5,k%2?straw:gold,p,[&](float b,float u){return V(0,cs(b),sn(b));});
            for(float edge:{0.f,1.f})s.tube(21,6,SEAM,k%2?palm:honey,[&](float u){return p(tau*u,edge);},.033f,X);
        }
        float flex=S(.149f,.641f,a.buck);
        if(a.buck>0){
            float emergence=S(0,.123f,a.buck);
            V h1=x+V(.579f,.91f,-.193f)*flex;
            V h2=a.muzzle-a.axis*(.034f+.438f*flex);
            auto path=[&](float u){return cubic(x,h1,h2,a.muzzle,u);};
            auto thickness=[&](float u){return (.142f+.044f*u)*emergence;};
            s.tube(47,16,CLOTH,gold,path,thickness);
            if(!s.control)for(int i=0;i<21;i++){
                float u=(i+.5f)/21;
                Frame ring=along(path(u),path(u+.003f));
                s.tube(20,5,SEAM,i%4?palm:honey,[&](float w){return ring(0,thickness(u)*sn(tau*w),thickness(u)*cs(tau*w));},.0078f*emergence,ring.x);
            }
        }
        // Each binding on the flare spans the same turns as its neighbour.
        V up=unit(cross(Z,a.axis));
        float turn=.188f*sn(.116f*t)+.477f*a.buck;
        auto rad=[&](float u){
            float r=.224f+(.296f+.082f*a.unfold)*sq(u)*u;
            return mix(r,.194f+.566f*(1-sq(1-u)),a.land);
        };
        auto shell=[&](float b,float u){b+=turn;return mix(a.muzzle,a.lip,u)+(up*cs(b)+Z*sn(b))*rad(u);};
        wind(22,42,.0265f,16,straw,shell,[&](float b,float u){return up*cs(b+turn)+Z*sn(b+turn);});
        for(float edge:{0.f,1.f})s.tube(62,10,CLOTH,edge?oat:honey,[&](float u){return shell(tau*u,edge);},.037f,a.axis);
        s.grid(52,5,RIB,[&](float u,float v){
            return Point(a.muzzle+(up*cs(tau*u)+Z*sn(tau*u))*v*.224f,honey*.31f,u,v);
        },true);
    }
    static float position(int k){return .482f+1.173f*k;}
    static float impact(int k){
        float low=37,high=80;
        for(int i=0;i<17;i++){float mid=(low+high)*.5f; if(Act(mid).lip.x<position(k)-.289f)low=mid;else high=mid;}
        return high;
    }
    void hat(V p,float theta,float age,int k,V dye){
        float velocity=.195f-.009f*k;
        float land=(velocity+sqrt(sq(velocity)+.0272f*(p.y-.047f)))/.0136f;
        float f=min(pos(age),land),bounce=pos(age-land);
        float h=f*velocity-.0068f*sq(f)+.113f*abs(sn(.647f*bounce))*expf(-.237f*bounce);
        float dx=.421f*(1-expf(-.314f*f))+.021f*f*(k==0?-.33f:k==1?1.19f:.711f);
        float flat=1-S(land-2.98f,land+2.23f,age);
        float pitch=.032f-f*.113f,roll=theta+f*.163f;
        pitch=mix(-tau,pitch,flat);roll=mix(tau,roll,flat);
        float ground=.036f+.382f*sqrt(pos(1-sq(cs(pitch)*cs(roll))));
        V origin=p+V(dx,h,k==1?-.061f*f:.073f*f);
        origin.y=max(ground,origin.y);
        Local brim(s,pose(origin,.142f+f*.201f,pitch,roll));
        s.egg({},{.383f,.042f,.333f},dye,LINEN,30,12);
        s.grid(33,13,LINEN,[&](float u,float v){
            float b=tau*u,r=.244f-.037f*v+.019f*power8(v);
            return Point({r*sn(b),.31f*v,r*cs(b)},dye,u,v);
        },true);
        s.egg({0,.304f},{.222f,.023f,.222f},dye,LINEN,23,8);
        s.tube(34,6,SEAM,palm,[&](float u){return V(.241f*sn(tau*u),.112f,.241f*cs(tau*u));},.033f,Y);
        s.tube(39,6,CLOTH,straw,[&](float u){return V(.379f*sn(tau*u),0,.334f*cs(tau*u));},.013f,Y);
        s.egg({0,.127f,.249f},{.066f,.072f,.025f},gold,CLOTH,14,8);
    }
    void drummer(int k){
        float age=t-impact(k);
        float flinch=window(-1,4,14,27,age);
        float hop=g(age,12,4),beat=sn(t*.411f+2.19f*k),fluster=sn(pos(age)*.479f)*expf(-.054f*pos(age));
        V dyes[]={lagoon,berry,blue};V dye=dyes[k];
        V base{position(k),.044f+.131f*hop,-.109f+.047f*k};
        V p=base+V(.129f*fluster,.947f+.034f*beat-.287f*flinch,.014f);
        float tilt=.079f*beat-.319f*fluster;
        Frame f=pose(p,-.352f-.418f*S(0,13,age),-.127f+.273f*flinch,tilt);
        for(float e:{-1.f,1.f})shoe(base+V(.159f*e,.044f,.065f),.837f,.296f*e);
        tail(base+V(0,.149f,-.153f),.629f,1);
        gourd(base+V(0,.462f-.087f*flinch),{.284f,.364f-.078f*flinch,.237f},13,8,straw,.142f);
        float blink=1-.951f*max(g(age,4,3.6f),g(t,19+6*k,2.9f));
        face(f,.738f,blink,.011f,flinch,-.77f);
        V hatbase=V(position(k),.044f,-.109f+.047f*k)+V(0,1.313f+.034f*sn(min(t,impact(k))*.411f+2.19f*k),.011f);
        hat(hatbase,.079f*sn(min(t,impact(k))*.411f+2.19f*k),age,k,dye);
        V drum=base+V(0,.414f,.329f);
        s.grid(28,7,LINEN,[&](float u,float v){
            float b=tau*u;return Point(drum+V(.273f*sn(b),.251f*(v-.5f),.251f*cs(b)),dye,u,v);
        },true);
        s.egg(drum+Y*.132f,{.267f,.023f,.244f},palm,LINEN,23,8);
        for(float y:{-.118f,.132f})s.tube(26,6,CLOTH,gold,[&](float u){return drum+V(.279f*sn(tau*u),y,.259f*cs(tau*u));},.021f,Y);
        for(int i=0;i<10;i++){
            float b=tau*i/10;
            V q=drum+V(.283f*sn(b),-.121f,.267f*cs(b));
            s.stick(q,drum+V(.283f*sn(b+.398f),.128f,.267f*cs(b+.398f)),.009f,palm,SEAM,5);
        }
        for(float e:{-1.f,1.f}){
            float step=.127f*(1+e*beat);
            V wrist=base+V(e*(.316f+.111f*flinch),.617f+.057f*beat*e+.062f*fluster,.264f);
            V point=drum+V(e*(.095f+.281f*flinch),.155f+step+.167f*flinch,.106f);
            arm(base+V(e*.179f,.538f,.022f),wrist,.792f,dye,e);
            s.stick(wrist,point,.019f,honey,CLOTH,6);
            s.egg(point,{.036f,.038f,.036f},palm,MATTE,9,6);
        }
    }
    void theatre(){
        for(int j=-14;j<11;j++){
            V c=mix(rgb(0x60301f),rgb(0x8a3c26),noise(j));
            s.box({0,-.106f,j*.481f},{12,.104f,.237f},c,WOOD);
        }
        s.grid(209,22,WALL,[&](float u,float v){
            float x=u*22-11,y=v*11;
            return Point({x,y,-3.621f+.163f*sn(x*8+.171f*y)+.134f*cs(x*5)},sea,x,y);
        });
        for(int i=-13;i<=13;i++){
            float x=.574f*i;
            V q{x,3.312f+.617f*sq(sn(.681f*x)),-2.911f};
            s.stick(q,q+Y*3,.008f,palm,MATTE,5);
            s.egg(q,{.061f,.078f,.061f},gold,LAMP,10,6);
            s.egg({x,.206f,-2.784f},{.051f,.051f,.051f},gold,LAMP,10,6);
        }
        for(float e:{-1.f,1.f}){
            for(int j=0;j<5;j++){
                float x=e*(4.333f+.151f*j);
                s.tube(42,9,ARCH,mix(berry,rgb(0x46121e),j*.2f),[&](float u){return V(x+.673f*e*cs(2*pi*u),u*7,-1.186f+.191f*j);},.236f,Y);
            }
        }
    }
};
void run(Stage&s){
    Band b(s);float t=s.t;
    float pull=S(5,44,t),track=S(39,80,t),snap=S(82,114,t),down=S(110,139,t);
    V focus={-1.747f+1.694f*pull+.329f*track-2.04f*snap-.209f*down,1.271f-.018f*pull+.389f*track+.283f*snap-.147f*down+.156f*g(t,109,8)+.109f*g(t,56,9),.193f};
    V eye=focus+V(1.812f-.413f*pull-2.242f*track+2.122f*snap+.237f*down,.278f+.627f*pull-.588f*track-.474f*snap+.396f*down,3.736f+2.833f*pull+.376f*track-2.341f*snap+.096f*down+1.394f*g(t,109,9));
    s.cam=View(s.W,s.H,eye,focus,.984f-.14f*pull+.071f*snap+.088f*down,roll(Y,.091f*sn(t*.068f)));
    V lamp=focus+V(-3.446f,4.336f,3.113f);
    s.shadows(1312,lamp,focus,.79f);
    b.theatre();b.player();b.pipe();
    for(int k=0;k<3;k++)b.drummer(k);
    s.develop([&](Surface p,int x,int y){
        auto [pt,n,c,v,u,w,m]=p;
        if(m==DUST)return rgb(0x0c2531);
        if(m==LAMP)return V(419,267,133);
        if(m==GLINT)return V(388,339,239);
        V l=unit(lamp-pt),h=unit(v+l),r=refl(-v,n);
        float shade=s.visibility(pt,.016f),tone=pos(dot(n,l)),rim=power4(1-pos(dot(v,n)));
        if(m==WALL)return c*(.777f+.51f*sn(8*u+.171f*w)+.19f*cs(5*u));
        if(m==WOOD){
            c*=.77f+.166f*tex(pt.x*1.6f,pt.z*27)+.083f*tex(pt.x*29,pt.z*193);
            float pool=bell(pt.z/2.31f)*S(4.92f,3.1f,abs(pt.x));
            return c*(.55f+pool*.588f*shade)+V(23,22,17)*pool*power4(pos(r.z));
        }
        if(m==CLOTH||m==SEAM||m==RIB){
            float glint=power16(pos(dot(h,n))),strip=band(r.x+.492f-.113f*r.y,.064f,.239f)*S(-.41f,.46f,r.z);
            if(s.control){
                return gold*(.493f+.384f*tone*shade+.46f*pos(n.y))+V(183,127,51)*(strip+.54f*glint+.33f*rim);
            }
            if(m==RIB)return c*(.317f+.621f*tone*shade);
            float axial=tex(u*3,w*17);
            float strands=w*(m==SEAM?161.f:98.f)+.128f*axial;
            float h0=saw(strands),k=noise(int(floorf(strands+.5f)),18);
            float hilite=power4(pos(1-13*sq(h0-.123f)));
            float shade0=.63f+.413f*sqrt(pos(1-4*sq(h0)))+.301f*(k-.426f);
            c*=shade0+.073f*axial+.041f*tex(u*37,w*78);
            V out=c*(V(.527f,.439f,.363f)+V(.549f,.582f,.536f)*tone*shade+V(.121f,.161f,.193f)*n.y);
            float glimmer=(.222f*hilite+.386f*glint+.477f*strip)*(.183f+1.571f*hilite);
            if(m==SEAM){glimmer*=.154f;out=mix(out,c,.403f);}
            return out+V(177,143,74)*(glimmer*(.31f+.69f*shade)+.247f*rim);
        }
        if(m==LINEN)c*=.98f+.076f*tex(117*u,231*w);
        V out=c*(V(.594f,.561f,.583f)+V(.671f,.574f,.412f)*shade*tone+V(.124f,.149f,.196f)*n.y);
        if(m==EYE)out+=V(118,97,72)*(.497f*rim+power16(power4(pos(dot(n,h)))));
        if(m==LINE)out=out*.497f+c*.51f;
        return out;
    });
    s.finish(len(eye-focus),7.716f,.137f,.196f,1.98f,.153f);
}
}
