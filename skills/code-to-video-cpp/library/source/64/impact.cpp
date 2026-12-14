#include "studio.hpp"
namespace accident {
using namespace studio;
constexpr V steel=rgb(0x435066),rubber=rgb(0x121320),yellow=rgb(0xffac16),hi=rgb(0xe5fcff);
constexpr float strike=47;
constexpr V core(-31,3),island(18,4);
struct Shot{
    Stage& s;
    float t,dt,shock,travel,watch,follow,open,zoom;
    V aim,eye;
    float focal,fieldWidth;
    Shot(Stage& s):s(s),t(s.t),dt(t-strike){
        travel=S(0,44,t);
        watch=S(32,49,t);
        shock=S(-1,1,dt)*expf(-pos(dt)*.106f);
        follow=S(72,139,t);
        open=S(56,83,t);
        zoom=travel*.28f+.72f*follow;
        aim={-7+14*zoom+5*shock*sn(dt*1.97f),2+3*travel+5*shock*cs(dt*1.34f),0};
        eye={23-14*travel-13*follow+7*shock*cs(dt*1.86f),-9+12*zoom+9*shock*sn(dt*1.14f),240-54*zoom};
        focal=1.41f+.81f*zoom;fieldWidth=196.f-85.f*zoom;
        s.cam=View(s.W,s.H,eye,aim,focal,Y+X*(.048f-.131f*zoom+.067f*shock*sn(dt*2.44f)));
    }
    void reflection(Stage& a){
        float flinch=window(47,54,56,101,t);
        float glance=S(21,28,t)-.51f*S(84,89,t)-.33f*S(116,119,t);
        Frame head=pose({-13+4*flinch,0-6*flinch-1.5f*sn(t*.07f),-69-13*flinch},-.023f-.049f*flinch,-.008f+.074f*flinch,.021f+.044f*flinch);
        Player p{a};p.skull=head;p.wide=.07f;p.bridge=.91f;p.leanness=.24f;
        p.skin=rgb(0xe8a676);p.brow=rgb(0x35211a);p.flush=rgb(0xb34e39);p.iris=rgb(0x549c92);
        p.sclera=rgb(0xffffe6);p.rouge=rgb(0x9c483c);p.wrinkle=.83f;
        p.gaze={43-209*glance,79-75*glance-124*g(t,100,8),443};
        p.age=.71f;p.arch=.47f*watch-.43f*flinch-.35f*S(99,139,t);p.makeup=.074f;
        p.frown=.23f+.27f*glance;p.open=.78f+.48f*watch+.13f*open-.33f*S(103,131,t);
        p.blink=window(45,48,62,76,t)+window(125,128,129,134,t);
        {
            Local f(a,head);p.head();
            // Individual shorter hairs break up the large sculpted eyebrow.
            for(float side:{-1.f,1.f})for(int i=0;i<170;i++){
                float u=.03f+noise(i,4)*.91f,r=randpm(i,8);
                float d=1+1.8f*noise(i,5);
                a.tube(5,4,HAIR,p.brow*(.38f+1.35f*noise(i,39)),[&](float q){
                    float v=u+.101f*q;
                    float x=12+44*v,y=23+2.6f*v+sn(pi*v)*6.8f-3*S(.7f,1,v)+p.arch*(7+4*sn(pi*v))-p.frown*8*(1-v)+side;
                    return p.front(side*x,y+2*r+2*(q-.6f),4.76f+d*sn(pi*q));
                },[&](float q){return .103f-.075f*q;});
            }
            a.grid(119,30,PAINT,yellow,519,148,[&](float u,float v){
                float h=tau*u;return V(sn(h)*97*cs(.5f*pi*v),46+sn(.5f*pi*v)*74,cs(h)*98*cs(.5f*pi*v));
            },true);
            a.egg({0,43,26},{108,5,112},yellow,PAINT,91,19);
            a.egg({0,39,34},{103,3,100},rubber,LEATHER,73,16);
            for(float d:{-1.f,1.f}){
                a.egg({86*d,-4,-13},{24,46,41},rubber,LEATHER,18,19);
                a.egg({98*d,-4,-12},{26,43,38},yellow,PAINT,19,19);
            }
        }
        a.cam=View(a.W,a.H,{0,4,352},{0,4,0},352.f/fieldWidth);
        a.shadows(1241,{-89,41,219},{0,4,0},1.75f);
        Lighting l{a};
        l.key={1.49f,.67f,.29f}; l.sky={.11f,.21f,.42f}; l.bounce={.21f,.093f,.054f};l.rim={.28f,.62f,.91f};
        l.bias=.59f;l.soft=1.56f;
        a.develop([&](Surface b,int x,int y){
            if(b.mat==EYE){
                float u=b.u,v=b.v,r=sqrt(u*u+v*v);
                float phi=atan2f(v,u);
                float iris=field(u*77/(r+.08f),v*67/(r+.08f))*.44f+.69f*field(u*21/(r+.08f),v*19/(r+.08f));
                V light=mix(rgb(0x7f5825),rgb(0x49c0bc),S(.36f,.84f,r))*(.92f+.42f*iris+.34f*v);
                float pupil=.39f+.12f*S(55,99,t);
                V base=mix(rgb(0x0b121e),light,S(pupil-.02f,pupil+.014f,r)*S(1,.82f,r));
                b.c=mix(base,p.sclera*(.66f+.25f*S(.77f,-.34f,v)-.17f*S(1,2,abs(u))),S(.985f,1.036f,r));
                V c=l.shade(b,x,y);
                float g=S(.004f,.001f,sq(u-.23f)+sq(v-.37f));
                float bar=window(-.61f,-.54f,-.18f,-.15f,u)*window(.06f,.09f,.28f,.31f,v)*(.71f+.29f*sn(52*u));
                return c+V(218,232,255)*(g+.358f*bar);
            }
            if(b.mat==FACE){
                V q=head.inverse(b.p);
                float k=field(q.x*3.3f,q.y*3.1f),freckle=fBm(q.x*1.04f,q.y*1.15f);
                b.c*=1+.046f*k-.24f*S(.67f,1.32f,freckle);
                b.n=unit(b.n+V(k,field(q.x*2.8f,q.y*2.9f),0)*.047f);
            }
            return l.shade(b,x,y,{.043f,.031f,.043f},(1-.64f*g(t,47,4)*g(b.p.x,-21,39))*(.56f+.44f*S(32,3,b.p.y)));
        });
        float blur=window(0,22,61,88,t);
        if(blur>.01f){
            auto b=a.blur(a.color,max(1,int(a.w*.0058f)),2);
            for(int i=0;i<a.w*a.h;i++)a.color[i]=mix(a.color[i],b[i],blur);
        }
    }
    void clinker(Stage& a,Frame f,V size,int seed,int n){
        Local l(a,f);
        a.grid(n*2,n,BRICK,[&](float u,float v){
            float h=tau*u,j=pi*(v-.5f);
            V p(sn(h)*cs(j),sn(j),cs(h)*cs(j));
            float rock=fBm((p.x+.7f*p.z)*3.4f+seed,(p.y+.4f*p.z)*3.2f);
            V q=V(signedpow(p.x,.63f),signedpow(p.y,.51f),signedpow(p.z,.62f))*(1+rock*.139f);
            V tint=mix(rgb(0x9b431f),rgb(0xf7c186),S(-.6f,.65f,rock));
            if(q.y>.59f+rock*.12f)tint=rgb(0xd8d9c7);
            return Point(q*size,tint,u*123,v*63);
        },true);
    }
    void yard(Stage& a){
        a.def={246,173,101};
        a.cam=View(a.W,a.H,{4,-13,246},{0,0,0},246.f/218.f);
        a.shadows(968,{-289,613,154},{-91,12,-191},.87f);
        for(int i=0;i<10;i++){
            float x=-1440+i*319;
            float top=-170+noise(i,12)*2400;
            box(a,{x,top-1100,-2200},{142,1100,219},rgb(0x4c5358),STONE);
            for(int k=0;k<10;k++){
                box(a,{x,top-91-147*k,-1976},{116,51,5},steel*.41f,IRON);
                for(int j=-1;j<=1;j++)
                    box(a,{x+72*j,top-91-147*k,-1967},{3,52,7},steel,IRON);
            }
        }
        for(int j=-1;j<3;++j){
            float y=j*157+41;
            box(a,{-313,y,-958},{411,14,97},rgb(0xada697),STONE);
            for(int i=0;i<14;i++)box(a,{-43.f-i*39,y+33,-883},{2,46,5},steel,IRON);
            for(int i=0;i<3;i++)box(a,{-98-i*199.f,y+69,-944},{16,76,31},rgb(0x8b867b),STONE);
        }
        V toe(-112+35*travel,49-43*travel,-487);
        V pivot(-298,326,-387);
        rail(a,pivot,toe,33,27,yellow,PAINT);rail(a,pivot+X*23,toe+X*23,5,31,rubber);
        cylinder(a,pivot+X*71,mix(pivot,toe,.74f)+X*54,14,rubber,IRON);
        cylinder(a,mix(pivot,toe,.74f)+X*54,toe+X*29,7,silver,STEEL);
        cylinder(a,toe-Z*34,toe+Z*34,32,yellow,PAINT);
        cylinder(a,toe+Z*32,toe+Z*38,14,steel,STEEL);
        {
            Local l(a,pose(toe,-.23f,.16f,-.17f-.8f*travel));
            a.grid(37,9,IRON,steel,182,117,[](float u,float v){return V(-77*cs(u*2.1f),-81*sn(u*2.1f),(v-.5f)*99);});
            for(int j=-2;j<=2;j++)rail(a,{39,-69,21.f*j},{62,-46,21.f*j},6,7,silver,IRON);
        }
        for(int i=0;i<100;i++){
            float drop=t+15-noise(i,9)*56;
            if(drop<0)continue;
            V p=V(-88+39*randpm(i,542)+randpm(i,1)*drop*3,193-5*drop-drop*drop*.59f,-391+randpm(i,73)*129);
            if(p.y>-380)clinker(a,pose(p,i*14+drop*.12f,drop*.16f,i),V(4,5,3)*(.18f+noise(i,648)),i,4);
        }
        // The leading corner reaches the glass as the chunk pivots. On
        // rebound its angular momentum changes sign and grit keeps falling.
        float pre=pos(-dt),post=pos(dt);
        V centre=core+V(-2.04f*pre+post*1.32f,3.77f*pre+post*2.2f-.187f*sq(post),-23-13.7f*pre-4.1f*post);
        if(dt<43){
            Frame rock=pose(centre,.48f-dt*.126f,.4f+dt*.093f,.46f+dt*.036f-.14f*post);
            clinker(a,rock,{25,16,14},11,41);
        }
        if(dt>=0)for(int i=0;i<203;i++){
            float q=pos(dt-noise(i,13)*7),w=noise(i,71),h=noise(i,78)*tau;
            V p=core+V(cs(h),sn(h),0)*(w*(11+q*4.1f))+V(0,-q*q*.122f,-8-q*.97f);
            if(p.y>-171)clinker(a,pose(p,i+q*.14f,.16f*q,i*4),V(1.94f,1.13f,1.4f)*sq(noise(i,98)),i,3);
        }
        // Weathered yellow window pillar with its rubber lip and two wipers.
        for(float d:{-1.f,1.f}){
            Local l(a,pose({92*d,0,-8},0,0,-d*.103f));
            box(a,{},{15,190,9},yellow,PAINT);
            for(int j=0;j<3;j++)box(a,{(-18.f+j*3)*d,0,0},{2,191,7+j*2.f},rubber,LEATHER);
            for(int i=-2;i<=2;i++)cylinder(a,{2*d,i*37.f,7},{2*d,i*37.f,11},4,steel,STEEL,6);
        }
        rail(a,{-131,-28,-6},{69,-52,-6},3.8f,3,rubber,LEATHER);
        rail(a,{-121,-29,-6},{65,-51,-6},1.1f,4,steel,STEEL);
        Lighting l{a};l.key={1.53f,1.05f,.57f};l.sky={.3f,.42f,.69f};l.bounce={.098f,.127f,.21f};l.rim={.95f,.37f,.098f};
        l.bias=2.2f;l.fogColor={247,151,91};l.dist=376;l.fog=2402;
        a.develop([&](Surface b,int x,int y){
            if(b.mat==BRICK){
                float u=b.u*1.45f,v=b.v*1.69f,w=fBm(u,v);
                b.c*=.89f+.19f*w+.149f*field(u*4,v*4);
                b.n=unit(b.n+V(field(u*2,v*2),field(v,u),field(u,v))*.33f);
            }
            return l.shade(b,x,y);
        });
        focus(a,246+382*(1-watch),8+12*open,98);
    }
    float hold(V p){
        V a=p-island;
        return S(15.1f,23.2f,len(V(a.x*.84f,a.y*1.09f))+1.31f*field(p.x*.158f,p.y*.155f));
    }
    void skin(Stage& glass,int layer){
        V hit=core+V(layer*1.3f,layer*1.9f);
        glass.def={};glass.cam=s.cam;
        panel(glass,V(0,0,-18),X*211,Y*133,{},GLASS);
        if(dt<layer*.57f){glass.color.assign(s.w*s.h,{});return;}
        int count=layer?37:54;
        auto corner=[&](int i,int j){
            if(!j)return hit;
            i=(i+count)%count;
            float jitter=randpm(i+78*layer,4)*.337f+randpm(i,j+layer*121)*.147f;
            float angle=(i+jitter)*tau/count+layer*.22f;
            float q=(j+.41f*randpm(i,j,layer*88+9)+.13f*sn(2*angle-j))*1.f;
            float radius=(.43f*q*q+1.41f*q)*(layer?1.14f:.95f);
            return hit+V(cs(angle),sn(angle))*radius;
        };
        auto lifted=[&](V p){
            float d=len(p-hit);
            return (4.82f*shock+.91f)*g(d,0,24)+(2.41f*shock)*sn(d*.22f-dt*.91f)*expf(-d*.028f);
        };
        for(int i=0;i<count;i++)for(int j=0;j<19;j++){
            V pts[]={corner(i,j),corner(i+1,j),corner(i+1,j+1),corner(i,j+1)};
            V o=(pts[0]+pts[1]+pts[2]+pts[3])*.25f;
            if(abs(o.x)>151||abs(o.y)>108)continue;
            int k=(j*count+i)+layer*793;
            float dist=len(o-hit);
            float h=hold(o),front=.12f*dist*(1+.19f*randpm(i,22,layer))+layer*1.2f;
            float after=dt-front;
            float spread=S(-.91f,1.37f,after);
            float rate=spread*h;
            if(hold(o)<.009f||spread<=.001f)continue;
            V slope=unit(V(randpm(k,4),randpm(k,18)))*(.04f+.277f*noise(k,2));
            slope+=unit(o-hit)*.054f;
            slope*=float(!glass.control)*rate*(.69f+.74f*g(after,1.8f,1.44f)+.43f*expf(-pos(after)*.046f)*sn(after*.83f))*(1-.43f*S(32,93,dist));
            float lift=lifted(o);
            auto place=[&](V p){
                return p+Z*(lift+.39f*dot(slope,p-o));
            };
            for(int a=0;a<4;a++){
                V prev=pts[a],to=pts[(a+1)%4];
                if(len(to-prev)<.01f)continue;
                int seg=clamp(int(len(to-prev)/1.04f),2,23);
                V n=unit(cross(Z,to-prev));
                for(int m=0;m<seg;m++){
                    auto jag=[&](int m){
                        float q=float(m)/seg;
                        V p=mix(prev,to,q);
                        float r=field(p.x*1.18f,p.y*1.18f);
                        return p+V(r,field(p.y*1.3f,p.x*1.3f))*(.49f*sn(q*pi)*min(1.f,len(to-prev)*.58f));
                    };
                    V p=jag(m),q=jag(m+1);
                    V mid=(p+q)*.5f;
                    float weight=hold(mid)*spread;
                    float branch=(a==1||a==3)?1.f:mix(.22f,1.f,noise(j,i,layer));
                    float shade=(.21f+.89f*sq(dot(n,V(.5f,.86f))))*(.83f+.61f*noise(k,m+41*a));
                    float size=.047f+.069f*noise(i,m,j)+.11f*g(dist,0,22);
                    float crack=size*branch*weight;
                    V p1=mix(p,o,crack/max(.21f,len(o-p))),q1=mix(q,o,crack/max(.21f,len(o-q)));
                    int start=glass.verts.size();
                    auto vertex=[&](V p,float seam,float z){
                        V c(slope.x,slope.y,seam);
                        glass.verts.push_back({place(p)+Z*z,Z,c,p.x,p.y});
                    };
                    vertex(o,0,0);vertex(p1,0,0);vertex(q1,0,0);
                    vertex(p,weight*shade*branch,crack*1.17f);
                    vertex(q,weight*shade*branch,crack*1.17f);
                    vertex(p,weight*shade*.61f,-1.64f);vertex(q,weight*shade*.61f,-1.64f);
                    auto face=[&](int a,int b,int c){glass.tri.push_back({start+a,start+b,start+c,GLASS});};
                    face(0,1,2);face(1,2,3);face(3,2,4);face(3,4,5);face(5,4,6);
                    if(noise(k,134*m+5)<.22f*branch*weight){
                        V tip=mix(mid,o,.14f+.62f*noise(k,m));
                        V c(slope.x,slope.y,.62f*shade*weight);
                        glass.stick(place(mid)+Z*.02f,place(tip)+Z*.02f,.048f+.042f*noise(m,k),c,GLASS,4);
                    }
                }
            }
        }
        glass.develop([&](Surface a,int,int){return a.c;});
    }
    void compose(){
        int w=s.w,h=s.h;
        Stage driver(w,h,2,t,'a'),yardView(w,h,1,t,'a');
        reflection(driver);yard(yardView);
        Stage inner(w,h,2,t,'a'),outer(w,h,2,t,'a');
        skin(inner,0);skin(outer,1);
        s.color.resize(w*h);s.z.assign(w*h,.005f);
        V o=s.cam.f.p;
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            int i=y*w+x;
            V ray=s.cam.f.dir({(x+.5f-w*.5f)/(w*focal),(h*.5f-y-.5f)/(w*focal),-1});
            V p=o-ray*(o.z/ray.z);
            V a=inner.color[i],b=outer.color[i];
            float dist=len(p-core);
            V du=V(a.x,a.y)*62+V(b.x,b.y)*15;
            V dc=V(a.x,a.y)*11-V(b.x,b.y)*23;
            float dust=field(.28f*p.x,p.y*.28f);
            V q=p+dc;
            V wall=read(yardView,.5f+q.x/218,.5f-q.y/(218*h/w));
            q=p+du;
            V face=read(driver,.5f+q.x/fieldWidth,.5f-(q.y-4)/(fieldWidth*h/w));
            float shade=.11f+.84f*S(-28,8,p.x)+.46f*S(44,81,t);
            shade=sat(.81f*shade);
            float dob=.12f*(1-S(29,45,t))+.103f*(1-shade);
            float tilt=(a.x-a.y)*.92f+(b.x+b.y)*.34f;
            V under=wall*(1-shade+.16f)*V(.67f,.84f,1.02f)+face*(shade+dob)*V(1.04f,1.03f,1.03f);
            under*=.91f+.015f*dust;
            float sky=S(.04f,.18f,tilt)*.75f;
            under=mix(under,hi*(.76f+.23f*sn(tilt*46)),sky);
            under*=1-.35f*S(-.045f,-.22f,tilt);
            float flash=(S(.068f,.183f,abs(tilt))*.18f+.096f*pos(a.x+a.y))*shock;
            float cut=1.73f*a.z+1.22f*b.z;
            float centre=S(-1,2,dt)*g(dist,0,6+.85f*dust);
            float chips=.45f*S(.78f,1.11f,field(p.x*3,p.y*3)+.39f*dust)*g(dist,0,23)*S(-.1f,4,dt);
            float scratch=.18f*S(.975f,.998f,field(p.x*.93f-p.y*.34f,p.y*.029f));
            V c=mix(under,hi,sat(cut+centre+chips+scratch))+hi*(flash+.24f*cut+.43f*centre);
            c+=V(24,33,44)*(.21f+.29f*g(p.x,17,73)+.12f*dust);
            s.color[i]=c;
        }
        printFilm(s,2.27f,.13f+.18f*shock,.89f,1.08f,2.7f);
    }
};
}
void impact(Stage& s){accident::Shot a(s);a.compose();}
