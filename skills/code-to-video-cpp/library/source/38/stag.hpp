#pragma once
namespace casting {
constexpr V bronze=rgb(0xbd6536),gold=rgb(0xf2b64e),patina=rgb(0x417169),chalk=rgb(0xf3dcc7),soot=rgb(0x20131b),dark=rgb(0x44262a);
struct Stag {
    Stage& s;float t,f;
    Stag(Stage& s):s(s),t(s.t),f(t/143){}
    Frame head(float t){
        float rest=window(13,51,51,70,t),jerk=window(52,70,71,96,t);
        float a=pos(t-69),swing=sn(.27f*a)*expf(-.048f*a);
        float yaw=-.44f+.29f*S(0,48,t)+.52f*S(52,79,t)-.46f*S(93,143,t)+.084f*swing;
        float tilt=.084f+.305f*rest-.30f*jerk+.13f*swing+.053f*sn(t*.068f);
        V centre(-36+54*f+.0f*t,5-19*rest+10*jerk+4*sn(.092f*t),41+16*rest);
        centre.x=-35+54*(t/143)+12*swing;
        return pose(centre,yaw,tilt,-.085f*cs(.061f*t)-.067f*jerk);
    }
    // Freeze a fragment's pose and inherited velocity at its own fracture cue.
    Frame released(V pivot,float cue,float d,float fly,float spin,int code){
        float a=pos(t-cue);
        if(a<=0)return head(t);
        Frame ref=head(cue);
        V speed=(ref(pivot)-head(cue-1)(pivot))*.47f;
        float rotation=(d*spin)*S(0,17,a)+.005f*a*randpm(code,712);
        Frame turn=pose({},rotation,.24f*sn(a*.097f+code)*S(0,19,a),d*.014f*a);
        Frame out=ref.child(turn);
        V lift(d*fly*(.9f+.18f*randpm(code,11)),4.1f+1.9f*randpm(code,87),(fly>6?7:2)+2*noise(code,42));
        out.p=ref(pivot)+a*(lift+speed)+V(0,-.199f*a*a,0)-out.dir(pivot);
        return out;
    }
    V muzzle(float a,float h,bool imprint=true){
        float cheek=g(h,7,37),chin=g(h,-73,28),brow=g(h,41,32);
        float w=26+26*cheek+13*brow+4*chin-6*g(h,-36,19);
        float front=34+22*cheek+20*chin;
        float snout=89*S(20,-80,h)+16*g(h,-75,25);
        if(h>37){float e=sqrtf(pos(1-sq((h-37)/37)));w*=e;front*=e;}
        if(h< -74){float e=sqrtf(pos(1-sq((-h-74)/29)));w*=e;front*=e;}
        float x=w*sn(a),upper=pos(cs(a));
        float socket=-12*g(abs(a),.881f,.31f)*g(h,10,13);
        float relief=socket+7*g(abs(a),.73f,.43f)*g(h,25+5*abs(a),7)+5*g(a,0,.21f)*g(h,-9,47);
        relief+=3*cs(14*a+sn(h*.062f))*S(.3f,.73f,upper)*window(-30,12,52,66,h);
        relief+=4*g(h,-81,6)*upper;
        float z=snout+front*cs(a);
        return V(x,h,z)+(imprint?course(a)*relief:V());
    }
    V pattern(float a,float h){
        float r=abs(a),v=1-S(.07f,.22f,abs(r-.35f-.046f*sn(h*.15f)));
        V c=mix(bronze,patina,.6f*g(r,.91f,.4f)*g(h,11,24)+.33f*v);
        float rim=g(h,-82,4);
        return c*(.96f+.24f*rim);
    }
    void headCast(){
        Local o(s,head(t));
        s.grid(126,98,METAL,[&](float u,float v){
            float a=(u-.5f)*tau,h=-103+v*177;
            return Point(muzzle(a,h),pattern(a,h),a*51,h);
        },true);
        for(float d:{-1.f,1.f}){
            auto eye=pose(muzzle(d*.864f,9)+course(.87f*d)*5,.82f*d,0,.18f*d);
            {
                Local e(s,eye);
                s.egg({0,0,0},{15,9,7.7f},soot,EYE,28,14);
                s.egg({-2*d,0,6},{7,6,3.6f},gold,GEM,20,13);
                s.egg({-2*d,0,8.7f},{5.5f,3.9f,1.4f},soot,EYE,14,9);
                s.egg({-2*d-2,2,10},{1.9f,1.9f,1.9f},white*255,GLINT,10,7);
                for(float j:{-1.f,1.f}){
                    s.tube(25,9,METAL,j>0?gold:bronze,[&](float u){
                        float a=pi*u;
                        return V(17*cs(a),j*(8+sn(a))*sn(a),5*sn(a));
                    },[&](float u){return 2.9f*sn(pi*u)+.45f;});
                }
            }
            s.tube(32,8,METAL,gold,[&](float u){
                float h=27-88*u;return muzzle(d*(.49f-.22f*u+.106f*sn(9*u)),h)+Z*.8f;
            },[](float u){return .52f+1.3f*sn(u*pi);});
            for(int j=0;j<7;j++){
                float a=.94f+.14f*j;
                s.tube(20,7,METAL,j%2?gold:patina,[&](float u){
                    float h=-5-47*u;
                    return muzzle(d*(a-.47f*sn(u*pi*.74f)),h)+course(d*a)*.74f;
                },[&](float u){return .23f+1.44f*sn(u*pi);});
            }
            float flick=sn(.28f*pos(t-85))*window(85,90,90,112,t);
            Local ear(s,pose({d*44,25,-17},.77f*d,.11f,d*(-1.11f+.22f*flick)));
            s.grid(26,31,METAL,[&](float a,float b){
                float x=2*a-1,w=19*powf(pos(sn(pi*b)),.65f);
                V p(w*x,81*b,7*cs(b*pi)+w*(x*x-.65f));
                return Point(p,mix(patina,gold,S(.37f,.97f,abs(x))),x*19,b*81);
            });
            for(int i=0;i<2;i++)s.tube(31,8,METAL,gold,[&](float u){
                float w=19*powf(pos(sn(pi*u)),.65f);
                return V((i?1:-1)*w,81*u,7*cs(pi*u)+.35f*w);
            },[](float u){return 1.18f+2.1f*sn(pi*u);});
        }
        s.egg({0,-72,145},{29,15,16},dark,METAL,31,16);
        for(int i:{-1,1})s.egg({i*14.f,-70,158},{6,4,3},soot,EYE,18,13,pose({},.3f*i,0,.4f*i));
        s.tube(39,8,METAL,soot,[&](float u){return muzzle((u-.5f)*2.2f,-88+1.4f*cs(tau*u))+Z*.9f;},1.45f);
        s.egg({0,-91,126},{22,8,13},bronze,METAL,24,12);
        // Fluted sun mark on the casting and its opposing grooves in the jacket.
        for(int i=0;i<12;i++){
            float angle=i*tau/12;
            s.tube(12,7,METAL,gold,[&](float u){
                float r=7+17*u;
                return muzzle(r*cs(angle)*.019f,34+r*sn(angle))+Z;
            },[](float u){return .23f+1.6f*sn(pi*u);});
        }
        s.egg(muzzle(0,34)+Z,{7,8,4},gold,METAL,18,12);
    }
    void headJacket(float d,int j){
        float t0=51+7*j+(d<0?1:4),age=pos(t-t0);
        if(age>72)return;
        V centre=muzzle(d*.91f,j?-49:31);
        Local o(s,released(centre,t0,d,7.12f,2.14f,j*7+13));
        auto point=[&](float u,float v,float outside){
            float a=d*(.024f+u*1.61f+.014f*sn(v*36)+.029f*sn(12*v));
            float seam=-12+11*sn(u*5.5f)+3*sn(23*u);
            float h=j?mix(-96.f,seam-1.4f,v):mix(seam+1,65.f,v);
            float bump=tex(u*13,v*17)+.44f*tex(u*43,v*39);
            bool hollow=outside<.001f&&s.control;
            V ray=unit(course(a)+Y*(.48f*S(41,70,h)-.55f*S(-76,-96,h)));
            float r=sqrtf(sq(a*51)+sq(h-34)),angle=atan2f(h-34,a*51);
            float flute=g(r,17,11)*p4(cs(6*angle));
            float lines=g(abs(a),.49f-.22f*lin(27,-61,h)+.106f*sn(9*lin(27,-61,h)),.056f);
            float vein=0;
            for(int i=0;i<7;i++){
                float w=.94f+.14f*i-.47f*sn(pi*.74f*lin(-5,-52,h));
                vein+=g(abs(a),w,.051f)*window(-57,-52,-5,0,h);
            }
            float cavity=hollow?0:(flute*5.86f+lines*4.3f+4.9f*g(r,0,6)+vein*3.2f);
            float thick=mix(2.6f+cavity,13+1.81f*bump,outside);
            V p=muzzle(a,h,!hollow)+ray*thick;
            float darken=1-(1-outside)*(hollow?.06f:.13f+.78f*sat(cavity*.37f)+.09f*g(h,8,14));
            return Point(p,chalk*(darken*(.96f+.041f*bump)),a*51,h);
        };
        for(int side=0;side<2;side++){
            int first=s.tri.size();
            s.grid(56,55,side?CLAY:PAPER,[&](float u,float v){return point(u,v,side);});
            int current=first;
            for(int y=0;y<55;y++)for(int x=0;x<56;x++){
                Point q=point((x+.5f)/56,(y+.5f)/55,side);
                if(!j&&sq((abs(q.u)-45)/20)+sq((q.v-9)/14)<1)continue;
                s.tri[current++]=s.tri[first+(y*56+x)*2];
                s.tri[current++]=s.tri[first+(y*56+x)*2+1];
            }
            s.tri.resize(current);
        }
        for(int i=0;i<4;i++)s.grid(54,2,CLAY,[&](float u,float v){
            return i<2?point(i,u,v):point(u,i-2,v);
        });
    }
    void branch(float d,int id,V root,V a,V b,V tip,float r0){
        auto arc=[&](float u){return cubic(root,a,b,tip,u);};
        struct Param{V c,x,z;float r,ring;};
        constexpr int m=46;
        Param frame[m+1];V normal=Z;
        for(int i=0;i<=m;i++){
            float v=float(i)/m;V p=arc(v),tangent=unit(arc(v+.001f)-arc(v-.001f));
            V x=unit(cross(tangent,normal));
            normal=unit(cross(x,tangent));
            float r=r0*powf(1-v,.61f)+.31f;
            frame[i]={p,x,normal,r,1+1.42f*g(v,.127f,.023f)+.6f*g(v,.165f,.01f)};
        }
        auto layer=[&](float a,float v,float k,int outer){
            auto q=frame[clamp(int(v*m+.5f),0,m)];
            float flute=cs(a*9+sn(v*5)+v*5),ridge=S(.0f,.6f,flute);
            bool smooth=s.control&&outer==0;
            float wear=tex(a*7,v*34);
            V dir=q.x*sn(a)+q.z*cs(a);
            float radius=q.r*(1+(smooth?0:outer==1?.02f*ridge:.32f*ridge+.11f*(q.ring-1)))+(outer<0?0:outer?8.4f+1.4f*wear:1.04f);
            V c=outer<0?mix(bronze,gold,ridge*.66f):outer?chalk:chalk*(smooth?.96f:.98f-.77f*ridge);
            return Point(q.c+dir*radius,c,a*r0,v*len(tip-root));
        };
        {
            Local l(s,head(t));
            s.grid(36,m,METAL,[&](float u,float v){return layer(u*tau,v,0,-1);},true);
            s.egg(root,{r0,r0*.86f,r0},bronze,METAL,13,9);
        }
        for(int half=0;half<2;half++){
            float t0=57+id*2.4f+(d<0?0:4)+half*2,a=pos(t-t0);
            if(a>82)continue;
            float twist=half==0?2.84f:.17f;
            Local l(s,released(arc(.36f),t0,d,3.05f+id*.39f,twist,id*8+half));
            auto theta=[&](float u,float v){return (u+half)*pi-pi*.5f+.061f*sn(v*41)+.034f*sn(v*25);};
            for(int i=0;i<2;i++)s.grid(19,m,i?CLAY:PAPER,[&](float u,float v){return layer(theta(u,v),v,0,i);});
            for(int k=0;k<2;k++){
                s.grid(2,m,CLAY,[&](float u,float v){
                    float a=theta(k,v);
                    auto p=layer(a,v,0,0),q=layer(a,v,0,1);
                    return Point(mix(p.p,q.p,u),chalk,a*6,v*100);
                });
                s.grid(19,1,CLAY,[&](float u,float v){
                    auto p=layer(theta(u,k),k,0,0),q=layer(theta(u,k),k,0,1);
                    return Point(mix(p.p,q.p,v),chalk,u*50,v*5);
                });
            }
        }
    }
    void crown(){
        for(float d:{-1.f,1.f}){
            headJacket(d,0);headJacket(d,1);
            V a(32*d,48,-3),b(77*d,148,-83),c(191*d,82,-91),z(227*d,191,24);
            branch(d,0,a,b,c,z,16);
            branch(d,1,cubic(a,b,c,z,.23f),{60*d,129,-32},{49*d,174,19},{15*d,192,29},10);
            branch(d,2,cubic(a,b,c,z,.47f),{130*d,145,-65},{101*d,185,-43},{131*d,224,3},11);
            branch(d,3,cubic(a,b,c,z,.63f),{186*d,167,-110},{166*d,191,-36},{188*d,233,-22},9);
            branch(d,4,cubic(a,b,c,z,.81f),{214*d,150,-18},{254*d,160,2},{276*d,181,11},8);
            branch(d,5,cubic(cubic(a,b,c,z,.47f),V(130*d,145,-65),V(101*d,185,-43),V(131*d,224,3),.495f),{87*d,163,-21},{82*d,201,-24},{91*d,221,-20},6);
        }
    }
};
}
