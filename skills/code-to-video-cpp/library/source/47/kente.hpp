#pragma once
#include "loom.hpp"
namespace kente {
constexpr V gold=rgb(0xffad13),sun=rgb(0xffdc40),blk=rgb(0x191227),indigo=rgb(0x253daa),leaf=rgb(0x009349),red=rgb(0xe02b22),cream=rgb(0xfdf1c5),teal=rgb(0x087c83),soil=rgb(0xbb5630);
struct Cloth{
    V c;float relief,sheen;
};
Cloth pick(float u,float v,bool control){
    int i=int(floorf(u));
    float x=frac(u),y=v+((i&1)?.471f:.036f);
    int row=int(floorf(y));y=frac(y);
    int tag=(i+row*3+94)%5;
    V c=gold,contrast=blk;
    // Narrow striped warps stay visible between the blocks of supplementary weft.
    if(tag==0||tag==3){
        c=(i%3)?gold:leaf;
        if(abs(x-.5f)<.282f)c=blk;
        if(abs(x-.5f)<.212f)c=(i&1)?red:indigo;
        if(abs(x-.5f)<.112f)c=(i&1)?leaf:gold;
        if(abs(x-.5f)<.046f)c=blk;
        if(abs(y-.5f)<.029f)c=sun;
    }else{
        int a=int(floorf(x*8)),b=int(floorf(y*10));
        int rung=int(abs(a-3.5f)),tier=int(abs(b-4.5f));
        if(tag==1){
            c=red;
            if(rung+tier<5)c=gold;
            if(rung+tier<3)c=blk;
            if(rung+tier<1)c=cream;
        }else if(tag==2){
            c=blk;
            if((b+(a/2))%4<2)c=leaf;
            if(abs(b-(2+rung))<1)c=gold;
            if(abs(b-(3+rung))<1)c=red;
        }else{
            c=gold;
            if((a+2*b)%7<4)c=indigo;
            if(tier==0)c=red;
        }
        if(y<.083f||y>.922f)c=(i%2)?gold:blk;
    }
    if(x<.037f||x>.963f)c=blk;
    if(control)return {c,0,0};
    float vertical=tag==0||tag==3?1.f:0.f;
    float floats=vertical?x*33.f:y*27.f,bind=vertical?y*31.f:x*33.f;
    float b=saw(floats),basket=saw(bind+.5f*floorf(floats));
    float h=1-power4(2*b);
    float relief=(.52f*h+.48f*sqrt(pos(1-sq(basket*2))));
    float lustre=power8(pos(1-7.93f*sq(b-.127f)))*S(.5f,.231f,abs(basket));
    return {c,relief,lustre};
}
struct Rescue{
    Stage&s;float t,drag,load,free,recoil,inhale,sneeze,settle;
    V truck,head,hitch,mount;Frame skull,chassis;float release,tension,snap;
    static float rut(float x){
        auto pit=[](float d,float right){
            return -.324f*window(-.609f,-.419f,right,right+.173f,d)
                +.153f*g(d,-.642f,.086f)+.078f*g(d,right+.161f,.15f);
        };
        return pit(x-1.863f,.422f)*S(2.428f,2.27f,x)+pit(x-3.514f,1.254f);
    }
    static float axle(float x){
        float h=-1;
        for(int k=-24;k<=24;k++){
            float d=k*.01755f;
            h=max(h,rut(x+d)+sqrt(pos(sq(.423f)-d*d)));
        }
        return h;
    }
    static V expel(float t){
        float firing=g(t,119,3.66f),inhale=g(t,108,8),settle=S(119,143,t);
        V a{-1.687f+.175f*firing,1.906f+.127f*inhale-.201f*firing,.073f+.037f*sn(t*.12f)};
        return a+V(.853f+1.486f*firing+.208f*settle,1.197f-.946f*firing-.748f*settle,1.21f+.481f*firing);
    }
    Rescue(Stage&s):s(s),t(s.t){
        load=S(8,56,t);drag=S(47,87,t);free=S(88,101,t);recoil=S(89,106,t);
        inhale=g(t,108,8);sneeze=g(t,119,3.66f);settle=S(119,143,t);
        float x0=1.191f-1.091f*drag;
        float front=axle(x0+.672f)+.073f*g(t,71,2.77f);
        float rear=axle(x0+2.409f)+.059f*g(t,74,2.91f);
        float angle=atan2f(rear-front,1.737f);
        truck={x0+.672f*(1-cs(angle))+.241f*sn(angle),front-.241f*cs(angle)-.672f*sn(angle),-.019f};
        chassis=pose(truck,0,0,angle);
        release=S(80,91,t);
        snap=sn(pos(t-86)*.631f)*expf(-.107f*pos(t-86));
        tension=load*(1-S(75,90,t));
        mount={-.474f-.156f*tension+.098f*snap,.616f+.082f*tension+.122f*snap,.666f};
        hitch=chassis(mount);
        head={-1.436f-.472f*load+.221f*drag+.175f*sneeze,1.877f-.147f*load+.176f*drag+.127f*inhale-.201f*sneeze,.073f+.037f*sn(t*.12f)};
        skull=pose(head,.764f-.389f*free-.197f*settle,.249f*load-.361f*drag-.147f*inhale+.367f*sneeze,.082f*sn(.151f*t));
    }
    float stretch(float u,float v)const{
        if(s.control)return 0;
        int i=int(floorf(u));
        float offset=.113f*(.66f*randpm(i,6)+.17f*randpm(i+1,6)+.17f*randpm(i-1,6));
        float travel=t-v*23-3*sn(i*2.41f);
        return offset*sn(v*pi)*(1.46f*window(4,31,58,81,travel)+sn(.22f*(travel-55))*window(57,78,113,142,travel));
    }
    float crimp(float u,float v)const{
        if(s.control)return 1;
        return 1-.076f*band(saw(u),.015f,.154f)+.017f*sq(sn(v*5*pi))+.012f*sn(u*13);
    }
    void form(V p,V r,float strips,float blocks,int seg){
        s.grid(seg,seg/2,CLOTH,[&](float u,float v){
            float a=tau*u,b=(v-.5f)*3.1414f;
            float i=u*strips,j=v*blocks;
            V q=V(cs(b)*sn(a),sn(b),cs(b)*cs(a));
            return Point(p+r*q*crimp(i,j),gold,i,j+stretch(i,v)*3);
        },true);
    }
    void leg(V upper,V foot,int k){
        V knee=mix(upper,foot,.47f)+V(-.103f+.16f*sn(.12f*t+k),.041f,0);
        s.grid(44,32,CLOTH,[&](float u,float v){
            float a=tau*u;
            V p=quadbez(foot,knee,upper,v);
            float r=(.257f+.053f*cs(7*v)+.054f*v)*crimp(6*u,4*v);
            return Point(p+V(sn(a)*r,0,cs(a)*r),gold,6*u,4*v+k);
        },true);
        for(int j=-1;j<2;j++){
            V p=foot+V(.176f+.082f*j,.042f,.186f-.089f*j);
            s.egg(p,{.087f,.122f,.076f},cream,MATTE,13,9,pose({},.581f));
        }
    }
    void ear(float sign){
        float flap=.26f+.317f*sn(.147f*t+sign*.54f)+.772f*inhale-.516f*sneeze;
        Local anchor(s,pose({.482f*sign,.162f,-.112f},sign*flap,0,sign*.049f*sn(.125f*t)));
        auto at=[&](float u,float v){
            float h=2*v-1,w=.409f+.432f*powf(pos(1-h*h),.517f);
            float wing=1+.137f*sn(5*pi*v)*v;
            float x=sign*(.018f+w*u*wing);
            float y=1.656f*(v-.5f)+.312f*sn(pi*u)-.126f*u;
            float z=-.236f*sn(pi*u)+.067f*sn(19*v)*u+.059f*sn(.173f*t+7*v)*u;
            if(!s.control)z+=.016f*sn(pi*4*u)+.016f*sq(sn(14*pi*v));
            return V(x,y,z);
        };
        s.grid(48,57,CLOTH,[&](float u,float v){return Point(at(u,v),leaf,u*4,v*5+stretch(u*4,v)*3);});
        for(int i=0;i<4;i++){
            s.tube(32,6,LINE,i%2?red:gold,[&](float t){return i<2?at(i,t):at(t,i-2);},.022f);
        }
        if(!s.control)for(int i=1;i<4;i++)s.tube(33,5,SEAM,sun,[&](float v){return at(i*.25f,v)+Z*.004f;},.006f);
    }
    static V bez(V a,V b,V c,V d,float u){return cubic(a,b,c,d,u);}
    void trunk(){
        V a=skull(0,-.12f,.522f),b=hitch+V(-.038f,-.096f,-.184f);
        float tight=load*(1-.568f*drag);
        float span=max(.427f,b.x-a.x);
        V c1=a+V(.135f*span,-1.347f+.986f*tight,.134f);
        V c2=b+V(-.294f*span,-.231f+.661f*tight,-.22f);
        // Pull the nose clear of the brass eye, then roll slack back along the strips.
        V end=expel(t);
        V d1=a+V(-.199f,-1.876f+.476f*recoil+.416f*sneeze,.364f);
        V d2=head+V(2.469f,-.259f+.967f*recoil-.716f*sneeze,1.088f+.662f*sneeze);
        auto path=[&](float v){
            // Pass through the tow eye and curl back over its top rail. At
            // release pay the curved end back through the eye before recoil.
            float w=v*(1-.282f*release);
            V q=w<=.718f?cubic(a,c1,c2,b,w/.718f):
                cubic(b,hitch+V(.192f,-.09f,.162f),hitch+V(.234f,.578f,.381f),
                    hitch+V(-.221f,.513f+.055f*tension,.153f),(w-.718f)/.282f);
            V r=cubic(a,d1,d2,end,v)+Y*(.219f*sn(12*v-.18f*t)*sn(pi*v)*recoil);
            return mix(q,r,free);
        };
        constexpr int N=113;
        V mid[N+1],A[N+1],B[N+1];float lenAt[N+1]{};
        V ref=Z;
        for(int j=0;j<=N;j++){
            float v=float(j)/N;
            mid[j]=path(v);
            V dir=unit(path(min(1.f,v+.001f))-path(max(0.f,v-.001f)));
            A[j]=unit(cross(ref,dir));B[j]=unit(cross(dir,A[j]));ref=B[j];
            if(j)lenAt[j]=lenAt[j-1]+len(mid[j]-mid[j-1]);
        }
        auto at=[&](float u,int j,float k){
            float v=j/(float)N,f=lenAt[j]/lenAt[N],roll=.27f*sn(3.16f*v)*sn(.088f*t);
            float r=(.318f-.196f*f+.034f*power8(f)-.041f*S(.67f,.939f,f)*(1-free))*(1-.09f*tight+.16f*inhale*g(v,.824f,.152f));
            float pull=stretch(7*u,f);
            float compression=.054f*sn(12*pi*(f+pull*.19f))*(1-tight);
            r*=k*crimp(7*u,12*f)*(1+(s.control?0:compression));
            float theta=tau*u+roll;
            return mid[j]+r*(A[j]*cs(theta)+B[j]*sn(theta));
        };
        // Split the warp into actual lengths. Duplicate selvedge vertices so
        // no supplementary pick is interpolated diagonally into the next strip.
        for(int strip=0;strip<7;strip++)s.grid(16,N,CLOTH,[&](float x,float v){
            int j=int(v*N+.5f);
            float q=lenAt[j]/lenAt[N],u=(strip+x)/7;
            float shift=stretch(strip+.5f,q);
            return Point(at(u,j,1),gold,strip+x,12*(q+shift*.637f));
        });
        if(!s.control)for(int k=0;k<7;k++){
            for(float e:{-.012f,.012f})s.tube(N,6,SEAM,e<0?blk:k%2?cream:gold,[&](float v){
                return at((k+e+.019f*sn(v*42*pi))/7.f,int(v*N+.5f),1.054f);
            },.0096f);
        }
        V tip=mid[N];
        s.egg(tip,V(.137f,.136f,.144f)*(.823f+.177f*free),indigo,LINEN,20,12);
        V d=unit(tip-mid[N-1]);
        for(float e:{-1.f,1.f})s.egg(tip+d*.106f+B[N]*.058f*e,{.048f,.051f,.052f},blk,EYE,14,9);
        // Snagged selvedge ends wriggle under tension and travel on the nose
        // until the sneeze, tying the cloud of loose yarn to the tow itself.
        for(int i=0;i<21;i++){
            float a=tau*i/21;
            V p=tip+(A[N]*sn(a)+B[N]*cs(a))*.106f;
            float q=1-S(117+4*noise(i,12),122+3*noise(i,12),t);
            if(q<=.001f)continue;
            float spread=.115f+.133f*noise(i,3)+.056f*inhale;
            V colours[]={red,cream,gold,indigo,leaf};
            s.tube(10,5,LINE,colours[i%5],[&](float u){
                float turn=.242f*t+i+7*u;
                return p+q*u*(spread*d+V(.052f*sn(turn),-.128f*u+.068f*cs(turn),.044f*cs(turn*1.3f)));
            },.0096f*q);
        }
        // The loose ends detach at the moving nostrils. Keep their colours
        // and bends large enough to survive a wide view of the burst.
        for(int k=0;k<79;k++){
            float sec=t-(117.8f+4.2f*noise(k,10));
            if(sec<=0)continue;
            V base=expel(t-sec);
            V speed{.052f+.097f*noise(k,6),.024f+.093f*randpm(k,1),.065f*randpm(k,5)};
            V q=base+speed*sec-Y*(.00431f*sec*sec);
            q.y=max(.141f,q.y);
            float fade=S(0,3,sec)*S(23+8*noise(k,1),17+4*noise(k,1),sec);
            if(fade<.01f)continue;
            float angle=tau*noise(k,7)+sec*.19f*randpm(k,4);
            V palette[]={sun,cream,gold,red,leaf,indigo,cream};
            s.tube(12,6,LINE,palette[k%7],[&](float u){
                V v{(u-.5f)*(.194f+.194f*noise(k)),.046f*sn(u*8+sec*.351f+k),.031f*cs(u*5+sec*.23f+k)};
                return q+roll(v,angle)*fade;
            },[&](float u){return (.011f+.013f*noise(k,32))*sqrt(fade)*(.558f+.442f*sn(pi*u));});
        }
    }
    void animal(){
        V rump=head+V(-.989f,-.459f,-.43f);
        form(rump,{1.373f,.915f,.884f},15,9,93);
        for(int k=0;k<4;k++){
            float e=k&1?1:-1,z=k<2?1:-1;
            V upper=rump+V(.621f*e,-.171f,.483f*z);
            V foot=V(-2.455f+.684f*e-.124f*load,.061f,-.391f+z*.529f);
            leg(upper,foot,k);
        }
        {
            Local l(s,skull);
            for(float e:{-1.f,1.f})ear(e);
            form({},{.727f,.797f,.721f},12,7,84);
            for(float e:{-1.f,1.f}){
                float blink=1-.945f*max({g(t,39,1.97f),g(t,72,3),g(t,108,3),g(t,119,3.4f)});
                V q{.397f*e,.098f,.563f};
                Frame eye=pose(q,.481f*e,-.053f);
                {Local socket(s,eye);
                    s.egg({},{.176f,.207f*blink,.101f},blk,MATTE,22,13);
                    s.egg(Z*.051f,{.153f,.178f*blink,.093f},cream,MATTE,24,14);
                    float px=.021f+.037f*sn(t*.105f)-.025f*e;
                    float py=-.033f+.096f*inhale+.046f*settle;
                    s.egg({px,py*blink,.121f},{.103f,.134f*blink,.059f},blk,EYE,20,12);
                    if(blink>.25f)s.egg({px+.027f,(py+.044f)*blink,.174f},{.029f,.029f*blink,.016f},cream,GLINT,10,7);
                    s.tube(13,6,MATTE,blk,[&](float u){return V((u-.5f)*.294f,.186f+.061f*sn(pi*u)-.061f*inhale,.065f);},[&](float u){return .026f*sn(pi*u);});
                }
                V tusk{e*.312f,-.324f,.474f};
                s.tube(18,12,MATTE,cream,[&](float u){
                    return tusk+V(e*.174f*u,.227f*sq(u)-.134f*sn(pi*u),.567f*u);
                },[&](float u){return .101f*powf(1-u,.67f);},Y);
            }
        }
        trunk();
    }
    // Stuffed panels with radiused edges, piped borders and individual
    // stitches following the seams in object space.
    void padded(V p,V r,float bevel,V c,Material m=LINEN){
        auto panel=[&](V x,V y,V z){
            for(float side:{-1.f,1.f})s.grid(14,8,m,[&](float u,float v){
                auto lerp=[](float u){return .46f*(2*u-1)+.54f*sn(pi*(u-.5f));};
                V q=x*lerp(u)+y*lerp(v)+z*side;
                V b{clamp(q.x,-r.x+bevel,r.x-bevel),clamp(q.y,-r.y+bevel,r.y-bevel),clamp(q.z,-r.z+bevel,r.z-bevel)};
                V n=unit(q-b);
                q=b+n*(bevel+.011f*sn(pi*u)*sn(pi*v));
                return Point(p+q,c,u*2*len(x),v*2*len(y));
            });
        };
        panel(X*r.x,Y*r.y,Z*r.z);panel(X*r.x,Z*r.z,Y*r.y);panel(Z*r.z,Y*r.y,X*r.x);
    }
    void chain(V p,V q,float r,V col,float period=.081f,V raised=Z){
        int n=max(2,int(len(q-p)/period));
        for(int i=0;i<n;i++){
            float j=(i+.137f)/n,k=(i+.708f)/n;
            V a=mix(p,q,j),b=mix(p,q,k);
            s.tube(3,5,LINE,col,[&](float u){return mix(a,b,u)+raised*(r*sn(pi*u));},r);
        }
    }
    void patch(V p,float x,float y,float r,V col,V piping){
        auto at=[&](float u){
            float a=tau*u;
            auto round=[](float v){return copysignf(powf(abs(v),.352f),v);};
            return p+V(x*round(cs(a)),y*round(sn(a)));
        };
        s.grid(58,6,LINEN,[&](float u,float v){
            V q=mix(p,at(u),v)+Z*(.018f*(1-v*v));
            return Point(q,col,q.x,q.y);
        },true);
        s.tube(57,6,SEAM,piping,at,r);
    }
    void button(V p,float r,V rim,V centre){
        s.egg(p,{r,r,.024f},rim,LINEN,19,9);
        s.egg(p+Z*.016f,{r*.719f,r*.719f,.016f},centre,LINEN,16,8);
        for(float e:{-1.f,1.f})s.stick(p+V(-.313f*r,e*.313f*r,.031f),p+V(.313f*r,-e*.313f*r,.031f),.009f,palm(),LINE,5);
    }
    static constexpr V palm(){return rgb(0xfce5aa);}
    void wheel(V p,float a,float sign){
        Local l(s,pose(p,0,0,a));
        s.tube(32,8,MATTE,blk,[&](float u){return V(.303f*cs(tau*u),.303f*sn(tau*u));},.113f);
        s.egg({0,0,.021f*sign},{.291f,.291f,.102f},cream,METAL,24,15);
        s.egg({0,0,.097f*sign},{.169f,.169f,.051f},teal,METAL,19,11);
        for(int k=0;k<8;k++){
            float angle=tau*k/8;
            s.egg({.113f*cs(angle),.113f*sn(angle),.144f*sign},{.023f,.023f,.017f},gold,METAL,8,5);
        }
        if(sign>0){
            button({0,0,.148f},.093f,indigo,gold);
            for(int i=0;i<25;i++){
                float a=tau*i/25;
                V p{.337f*cs(a),.337f*sn(a),.108f};
                V d{-.019f*sn(a),.019f*cs(a)};
                s.stick(p-d,p+d,.008f,palm(),LINE,5);
            }
        }
        for(int j=0;j<18;j++){
            float theta=tau*j/18;
            Local tread(s,pose({.406f*cs(theta),.406f*sn(theta)},0,0,theta));
            s.box({},{.017f,.027f,.09f},rgb(0x332a2b),MATTE);
        }
    }
    void lorry(){
        Local l(s,chassis);
        padded({1.514f,.412f,0},{1.397f,.129f,.568f},.093f,blk);
        padded({.69f,.765f,0},{.647f,.293f,.563f},.114f,teal);
        padded({.761f,1.467f,0},{.636f,.096f,.627f},.076f,red);
        padded({.729f,1.206f,0},{.536f,.272f,.537f},.096f,rgb(0x205068));
        patch({.743f,1.223f,.548f},.466f,.169f,.018f,rgb(0x1e364f),palm());
        for(float x:{.472f,.581f})s.beam({x,1.112f,.572f},{x+.124f,1.35f,.572f},.019f,.008f,rgb(0x698699),LINEN);
        chain({.205f,1.467f,.632f},{1.322f,1.467f,.632f},.012f,cream);
        chain({.178f,.98f,.568f},{1.226f,.98f,.568f},.012f,cream);
        for(float x:{.184f,1.24f})chain({x,.558f,.558f},{x,.975f,.558f},.01f,palm());
        s.grid(23,6,CLOTH,[&](float u,float v){
            return Point({.133f+u*1.104f,.673f+.19f*v,.583f+.012f*sn(pi*v)},gold,u*6,v*.91f);
        });
        for(float h:{.673f,.864f})s.stick({.124f,h,.59f},{1.249f,h,.59f},.012f,gold,LINE,6);
        button({1.057f,.917f,.586f},.057f,blk,gold);
        for(float e:{-1.f,1.f}){
            s.beam({.116f,.913f,e*.511f},{.255f,1.48f,e*.511f},.038f,.041f,cream,METAL);
            padded({1.234f,1.203f,e*.531f},{.061f,.215f,.042f},.035f,cream);
            s.tube(15,7,LINEN,gold,[&](float u){return V(.116f-.114f*sn(pi*u),1.217f-.106f*u,e*(.364f+.322f*u));},.017f);
            s.egg({.109f,1.126f,e*.683f},{.071f,.094f,.047f},teal,LINEN,15,9);
            s.egg({.033f,.718f,.427f*e},{.048f,.094f,.092f},cream,GLINT,13,8);
            wheel({.672f,.241f,.582f*e},drag*2.78f+.67f*sn(t*.571f)*(1-drag),e);
            wheel({2.409f,.238f,.582f*e},drag*2.78f+.85f*sn(t*.635f)*(1-drag),e);
        }
        s.box({.231f,1.225f,0},{.036f,.211f,.517f},rgb(0x38646a),GLASS);
        for(int i=-4;i<=4;i++)s.box({.022f,.787f,.067f*i},{.022f,.129f,.019f},blk,MATTE);
        padded({0,.499f,0},{.081f,.084f,.696f},.059f,cream);
        s.box({2.134f,.594f,0},{.824f,.112f,.601f},teal,METAL);
        for(int j=0;j<3;j++)for(float e:{-1.f,1.f}){
            float height=.767f+.154f*j;
            padded({2.163f,height,.561f*e},{.811f,.071f,.058f},.038f,j==1?gold:red);
            if(e>0)chain({1.403f,height,.627f},{2.91f,height,.627f},.0097f,j==1?blk:cream);
        }
        for(float x:{1.491f,2.807f}){
            padded({x,.898f,.644f},{.069f,.282f,.039f},.032f,teal);
            for(float y:{.779f,1.037f})button({x,y,.697f},.049f,indigo,gold);
        }
        for(int j=0;j<24;j++){
            V p{1.509f+.242f*(j%6),1.079f+.083f*noise(j)+.257f*g(t,72+4*noise(j,7),5),-.407f+.26f*(j/6)};
            s.egg(p,{.158f,.193f,.166f},j%2?gold:leaf,LINEN,15,9);
            for(int i=-1;i<=1;i++)s.egg(p+V(.033f*i,.212f,0),{.044f,.112f,.024f},leaf,MATTE,8,5,pose({},0,0,-i*.541f));
        }
        for(int k=0;k<52;k++){
            float age=lin(52+18*noise(k,1),70+21*noise(k,1),t);
            if(age<=0||age>=1)continue;
            V q{(k&1?.961f:2.698f)+.23f+.72f*noise(k,2)+age*.77f,.344f*sn(pi*age)*noise(k,6),.631f+age*randpm(k,4)*.302f};
            V sz{.018f,.017f,.025f};
            s.egg(q,sz*(sn(age*pi)*(1+noise(k,0))),mix(soil,blk,.39f*noise(k,5)),MATTE,6,4,pose({},3*age,5*age));
        }
        V knot=mount+V(.291f+.09f*tension,-.064f);
        s.stick({.052f,.526f,.618f},knot,.073f,blk,LINEN,10);
        s.stick({.052f,.536f,.621f},knot+Z*.049f,.049f,red,LINE,10);
        button({0,.535f,.683f},.089f,blk,gold);
        auto ring=[&](float u){
            float a=tau*u;
            return mount+V((.312f+.085f*tension)*cs(a),(.333f-.031f*tension)*sn(a)-.058f*cs(a),-.031f*cs(a));
        };
        s.tube(57,11,LINEN,blk,ring,.068f);
        for(float e:{-1.f,1.f})s.tube(164,7,LINE,e>0?sun:gold,[&](float u){
            float a=tau*u,b=a*16;
            return ring(u)+(V(cs(a),sn(a))*sn(b)+Z*cs(b))*(.046f*e);
        },.039f);
    }
    void tree(V p,float h,float span,int seed,bool tall){
        float lean=randpm(seed,9)*.401f;
        auto trunk=[&](float u){
            return p+V((lean*u+.134f*sn(u*3.961f))*span,h*u*.879f,.071f*sn(6*u));
        };
        V bark=rgb(0x672f24),umber=rgb(0xca733d);
        s.tube(27,11,ARCH,bark,trunk,[&](float u){
            return (.096f+.139f*sq(1-u)+(tall?.174f:0)*sn(pi*u))*span;
        });
        for(float e:{-1.f,1.f}){
            s.tube(21,5,ARCH,umber,[&](float u){
                float r=(.096f+.139f*sq(1-u)+(tall?.174f:0)*sn(pi*u))*span;
                return trunk(u)+V(r*.633f*e,0,r*.769f);
            },.013f);
        }
        int count=tall?5:4;
        for(int i=0;i<count;i++){
            float u=i/float(count-1),k=(2*u-1);
            float w=span*(tall?.724f:1.214f);
            V top=trunk(.834f)+V(k*w,h*((tall?.221f:.062f)+.161f*noise(i,seed)-.092f*sq(k)),randpm(i,seed)*.227f+.065f*(i%2));
            V crotch=trunk(.487f+.024f*i);
            s.tube(17,9,ARCH,bark,[&](float q){return quadbez(crotch,mix(crotch,top,.546f)+V(.146f*k,-.129f),top,q);},[&](float q){return .075f-.029f*q;});
            V col=mix(tall?rgb(0x608244):rgb(0x376b39),rgb(0x95a840),noise(seed,i,59));
            float a=(.433f+.346f*noise(seed,i,8))*span,b=.244f+.171f*noise(seed,i,49);
            auto at=[&](float angle,float lat){
                float r=cs(lat)*(.925f+.093f*sn(5*angle+seed+i)+.035f*sn(11*angle-i));
                return top+V(a*r*cs(angle),b*r*sn(angle)+.066f*cs(angle)*k,.286f*sn(lat));
            };
            s.grid(42,16,ARCH,[&](float u,float v){
                return Point(at(tau*u,pi*(v-.5f)),col,u*3,v);
            },true);
            s.tube(48,6,ARCH,rgb(0x213e22),[&](float u){return at(tau*u,0);},.037f);
            for(int j=0;j<17;j++){
                V a0=at(tau*(j+.082f)/17,.51f);
                V a1=at(tau*(j+.643f)/17,.51f);
                s.stick(a0+Z*.013f,a1+Z*.013f,.017f,rgb(0xe1c164),ARCH,5);
            }
        }
    }
    static float lane(float x,float z){return (z+.094f*sn(1.184f*x)+.054f*cs(2.48f*x)+.456f)*.873f;}
    void bush(){
        auto ground=[&](float x,float z){
            float r=abs(abs(z+.019f)-.582f),h=rut(x);
            float bed=h*band(r,.159f,.314f);
            float bank=.091f*S(.006f,.15f,abs(h))*g(r,.324f,.097f)*(1+.471f*tex(11*x,z*9));
            float stamp=.031f*band(saw(6.68f*x-.486f*r),.067f,.277f)*S(-.11f,-.34f,bed);
            return bed+bank+stamp+.012f*tex(x*4,z*3)-.023f*band(saw(lane(x,z)),.008f,.036f);
        };
        s.grid(369,114,WALL,[&](float u,float v){
            float x=u<.21f?-11+11.62f*u/.21f:u<.864f?.62f+(u-.21f)*7.96f:5.826f+(u-.864f)*34;
            float z=v<.237f?-8+6.793f*v/.237f:v<.839f?-1.207f+(v-.237f)*4.021f:1.2136f+(v-.839f)*17.34f;
            float y=ground(x,z);
            return Point({x,y,z},soil,x,z);
        });
        // Dark compacted tracks, raised edges and broken clods mark the lip.
        for(int i=0;i<147;i++){
            float x=.954f+4.074f*noise(i,52),z=(.827f+.19f*noise(i,65))*(i%4?1:-1);
            float r=.034f+.043f*noise(i,2);
            V p{x,ground(x,z)-.005f,z};
            s.egg(p,{r*1.32f,r*.87f,r},mix(soil,rgb(0x572717),noise(i,22)*.77f),MATTE,8,5,pose({},i*2.1f));
        }
        for(float e:{-1.f,1.f})for(float sign:{-1.f,1.f}){
            auto at=[&](float u){
                float x=1.042f+4.03f*u,z=(.582f+.227f*e)*sign-.019f;
                return V(x,ground(x,z)+.011f,z);
            };
            s.tube(161,6,LINEN,e>0?rgb(0x743926):rgb(0x5a2620),at,.017f,Y);
            for(int i=0;i<40;i++){
                V a=at((i+.13f)/40)+.014f*Y,b=at((i+.681f)/40)+.014f*Y;
                s.stick(a,b,.014f,rgb(0xf5b866),LINE,5);
            }
        }
        // Three overlapping quilted hills. A high contrast foreground and
        // softer, irregularly spaced trees give the tow rope a clean silhouette.
        for(int i=0;i<3;i++){
            V col=i==0?rgb(0xc98744):i==1?rgb(0xd2954d):rgb(0xe8b568);
            auto at=[&](float u,float v){
                float x=37*u-18.5f,h=(.891f+.296f*i+.345f*sn(x*.477f+i*5)+.238f*cs(x*.963f-i*2.282f));
                return V(x,-.21f+v*(h+.21f),-6.411f-i*.476f+.318f*sn(v*pi));
            };
            s.grid(113,11,ARCH,[&](float u,float v){return Point(at(u,v),col,13*u,v);});
            s.tube(112,6,ARCH,col*.714f,[&](float u){return at(u,1);},.036f);
        }
        tree({-9.37f,0,-4.587f},2.349f,.932f,16,true);
        tree({-5.63f,0,-4.981f},2.293f,1.097f,22,false);
        tree({-3.052f,0,-4.142f},1.294f,.692f,17,true);
        tree({-.841f,0,-5.412f},2.078f,1.035f,8,false);
        tree({2.281f,0,-4.44f},1.259f,.618f,31,false);
        tree({4.77f,0,-4.311f},2.001f,.934f,74,true);
        tree({7.942f,0,-5.467f},1.691f,1.073f,76,false);
        for(int j=0;j<68;j++){
            V p{8*randpm(j,73),.019f,-1.676f-1.738f*noise(j,44)};
            for(int i=-2;i<=2;i++){
                float h=.127f+.167f*noise(j,i);
                s.tube(7,6,ARCH,i%2?rgb(0x798d3d):rgb(0xd2a43a),[&](float u){
                    return p+V(.068f*i*u,h*u-.043f*sq(u)*abs(i),.065f*sn(i+u)*u);
                },[&](float u){return .021f+.019f*sn(u*pi)-.016f*u;});
            }
        }
    }
};
void run(Stage&s){
    Rescue a(s);float t=s.t;
    float widen=S(7,50,t),close=S(70,111,t),end=S(114,143,t),blast=window(101,118,133,149,t),wheels=window(34,55,72,89,t);
    V focus{-.226f+.388f*widen-1.369f*close+1.018f*blast-.092f*wheels,.862f+.337f*widen+.583f*close-.204f*end+.198f*g(t,109,8)-.137f*wheels,.491f-.241f*widen+.356f*close};
    V eye=focus+V(1.172f-1.937f*widen+2.276f*close,.273f+1.231f*widen-.976f*close+.714f*wheels,3.929f+3.897f*widen-2.135f*close+.516f*end+.714f*blast);
    s.cam=View(s.W,s.H,eye,focus,.921f-.078f*widen+.127f*close,roll(Y,.032f*sn(t*.057f)));
    s.shadows(1344,focus+V(-4,7.77f,4.1f),focus,1.171f);
    a.bush();a.lorry();a.animal();
    s.develop([&](Surface p,int x,int y){
        auto [pt,n,c,v,u,w,m]=p;
        if(m==DUST){
            V c=mix(rgb(0xffd08e),rgb(0x48b1c1),S(-.131f,.28f,-v.y));
            return c*(1+.039f*tex(v.x*341,v.y*381,8)+.017f*sn(v.y*981)*cs(631*v.x));
        }
        if(m==GLINT)return V(335,276,197);
        V L=unit(s.light.f.p-pt),h=unit(v+L);
        float k=pos(dot(n,L)),o=s.visibility(pt,.014f),shine=power16(pos(dot(n,h)));
        if(m==CLOTH){
            auto q=pick(u,w,s.control);
            c=q.c;
            if(!s.control){
                float crease=band(saw(u),.008f,.107f);
                c*=.664f+.455f*q.relief-.31f*crease;
                c+=V(30,18,6)*(power4(pos(sn(frac(u)*pi)))*power4(pos(sn(w*11.67f))));
                c+=V(67,49,26)*(q.sheen*(.44f+shine));
                c+=V(8,5,3)*tex(u*74,w*62);
            }
        }
        if(m==WALL){
            float r=abs(abs(w+.019f)-.582f);
            float track=S(.991f,1.149f,u)*band(r,.164f,.361f);
            float stamp=band(saw(u*6.68f-.486f*r),.067f,.277f);
            c=mix(c,rgb(0x542521),track*(.512f+.372f*stamp));
            float lane=Rescue::lane(u,w);
            float seam=band(saw(lane),.006f,.027f);
            float stitch=band(saw(lane-.033f),.003f,.011f)*band(saw(u*6.749f),.212f,.31f);
            float thread=saw(lane*18.391f),weft=saw(u*21.17f+.27f*floorf(lane*18.391f));
            float twill=1-.188f*power4(2*thread)-.109f*power4(2*weft);
            c*=twill*(1-.204f*seam+.057f*sn(lane*pi));
            float binding=abs(saw(u*14.37f+.43f*floorf(w*17.6f)));
            float braid=band(binding,.073f,.241f)*band(saw(w*17.6f),.17f,.324f);
            c+=V(51,32,22)*(track*braid);
            if(u<-.766f){
                float x=abs(u+2.392f+.124f*a.load)-.684f;
                float z=abs(w+.348f)-.529f;
                c*=1-.427f*bell(x/.356f)*bell(z/.308f);
            }
            c=mix(c,rgb(0xf3b268),stitch*.826f);
            c+=V(18,13,9)*(tex(u*3,w*3)+.988f*tex(u*129,w*111));
            c+=V(38,22,12)*S(.028f,.141f,pt.y);
        }
        if(m==LINEN||m==ARCH){
            float basket=saw(u*43+.48f*floorf(w*52));
            c*=1+.087f*tex(u*86,w*139)-.12f*power4(2*basket)-.076f*power4(2*saw(w*52));
        }
        V out=c*(V(.496f,.462f,.501f)+V(.578f,.556f,.421f)*o*k+V(.116f,.168f,.204f)*n.y);
        if(m==METAL||m==GLASS)out+=V(109,81,46)*(shine*o+.223f*pos(n.y));
        if(m==ARCH)out=mix(out,rgb(0xffc47e),.228f);
        if(m==EYE)return blk*.68f;
        if(m==LINE)out=mix(out,c,.517f);
        return out;
    });
    s.finish(len(eye-focus),5.943f,.107f,.166f,2.16f,.136f);
}
}
