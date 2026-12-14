#pragma once
namespace winter {
const V midnight=C(0x101527),blue=C(0x2d4466),seal=C(0x8ca5be),ivory=C(0xfff5db),cream=C(0xc9e0f2),amber=C(0xffa53d),hot=V(471,321,159),pale=C(0xe1f1ff),pine=C(0x243247);
struct Jaw {
    int level;float t,open,sneeze,blink,kick,slide;
    float width=1.24f,length=2.147f;
    float up,down;
    Jaw(int scale,float time):level(scale),t(time){
        sneeze=.771f-scale*.057f;
        open=window(.122f+.155f*scale,.425f+.112f*scale,sneeze-.014f,sneeze+.107f-.016f*scale,t);
        kick=g(t,sneeze+.081f,.048f);
        slide=window(.04f,.59f,.745f,.945f,t);
        blink=sat(.027f+.912f*window(.067f+.153f*scale,.237f+.143f*scale,sneeze+.077f,sneeze+.188f,t)+.793f*g(t,.033f,.015f)+.871f*g(t,.951f,.019f));
        up=-.311f*open+.038f*kick;
        down=.896f*open-.036f*kick;
    }
    V root(float u)const{
        float q=pi*(u-.5f);
        return V(width*sn(q),.091f*sq(sn(2*q))-.036f*sq(cs(q)),length*cs(q));
    }
    V lip(float u,bool upper)const{
        V p=root(u);
        return pitch(p+(upper?.01f:-.01f)*Y,upper?up:down);
    }
};
// Punch only the silhouette of the actual animated lip rim. The teeth and flying snow still mask the nested valley by depth.
void portal(Salon& s,const Jaw& j){
    constexpr int n=118;std::array<V,2*n> pts;
    if(s.openings.empty())s.openings.resize(s.W*s.H);
    int k=s.gates.size();
    for(int i=0;i<n;i++){
        float u=i/float(n-1);
        pts[i]=s.cam.screen(s.F(j.lip(u,true)));
        pts[2*n-1-i]=s.cam.screen(s.F(j.lip(u,false)));
    }
    for(int y=0;y<s.H;y++){
        float line=y+.5f;
        int h=0;float q[2*n];
        for(int i=0;i<2*n;i++){
            V a=pts[i],b=pts[(i+1)%(2*n)];
            if((line<a.y)!=(line<b.y))q[h++]=a.x+(b.x-a.x)*(line-a.y)/(b.y-a.y);
        }
        std::sort(q,q+h);
        for(int a=1;a<h;a+=2){
            int lx=clamp(int(q[a-1]+.5f),0,s.W),rx=clamp(int(q[a]+.5f),0,s.W);
            unsigned char* l=s.openings.data()+y*s.W;
            for(int i=lx;i<rx;i++)if(l[i]==k)l[i]++;
        }
    }
    s.gates.push_back(s.tri.size());
}
struct Coat {
    Salon& s;const Jaw& j;
    // Broad guard hairs in tapered three-sided clumps, shadows at the root, lit along the spine.
    void wisp(V p,V n,V dir,float r,V base,float light,int seed){
        V e=unit(cross(dir,n));if(dot(e,e)<.1f)return;
        V to=unit(dir);
        float k=.673f+.42f*noise(seed,27);
        V color=base*k;
        V a=p-r*e,b=p+r*e,h=p+dir*.473f+r*n*.682f;
        V tip=p+dir+n*(.016f*randpm(seed,19));
        int count=s.verts.size();
        auto add=[&](V v,V nor,V c,float u,float f){s.verts.push_back({s.F(v),unit(s.F.dir(nor)),c,u,f});};
        add(a,n-e*.36f,color*.84f,0,light);
        add(b,n+e*.36f,color*.88f,0,light);
        add(h,n+to*.08f,color*1.162f,.47f,light);
        add(tip,n+to*.42f,mix(color*1.253f,cream,noise(seed,37)*.229f),1,light);
        for(auto t:{Tri{0,1,2,EDIT2},Tri{0,2,3,EDIT2},Tri{1,2,3,EDIT2}})s.tri.push_back({count+t.a,count+t.b,count+t.c,EDIT2});
    }
    template<class Func>void fur(Func sample,int count,int salt,float length,float spread,V flow,float ha=.53f){
       int f=j.level;
       for(int i=0;i<count/(1+f*2);i++){
          int seed=salt*80091+i;
          float u=noise(seed,19),v=noise(seed,28);
          Point p=sample(u,v);
          V dv=sample(u,v+.001f).p-sample(u,v-.001f).p;
          V du=sample(u+.001f,v).p-sample(u-.001f,v).p;
          V n=unit(cross(du,dv));if(n.z<0)n=-n;
          float d=length*(.523f+.894f*noise(seed,16))*(1.f+.123f*cs(2*p.p.x+8*p.p.y));
          float wind=.064f*sn(23*j.t+3*p.p.x+6*p.p.y)+.197f*j.kick;
          V path=flow+n*ha+X*(.267f*randpm(seed,7)+wind+spread*clamp(p.p.x,-1.f,1.f))+Y*(.129f*randpm(seed,9));
          wisp(p.p-n*(d*.078f),n,unit(path)*d,min(.063f,length*.168f)*(.47f+.952f*noise(seed,33))*(1+.31f*f),p.c,p.v,seed);
       }
    }
    void shoulders(){
      auto nape=[&](float u,float v){
         float a=(u-.5f)*pi,x=sn(a);
         V shape=profile({{2.484f,-3.248f,-.212f},{2.682f,-1.969f,-.424f},{2.132f,-1.082f,-.341f},{1.448f,-.312f,-.144f},{1.373f,.791f,-.121f},{.971f,1.454f,-.268f}},v);
         V p={x*shape.x,shape.y+.269f*sn(6*u+.461f)*v,shape.z-1.264f*x*x+.137f*cs(a*5.5f)};
         float bib=S(.716f,.164f,abs(x)+.052f*n2(11*x,35*v)+.216f*(.762f-v));
         return Point(p,mix(C(0x283b59),C(0x90a7bf),bib),u,0);
      };
      s.grid(48,33,EDIT1,nape);
      fur(nape,10300,87,.328f,1.234f,{0,-1,.011f},.321f);
      s.nape.push_back(s.tri.size());
    }
    void head(){
      Local lift(s,pose({},0,j.up));
      // Change the plan section from narrow snout to broad forehead and let the dark saddle run through the cheeks.
      auto dome=[&](float u,float v){
        float q=pi*(u-.5f),d=cs(q),x=sn(q);
        V line=profile({{1.24,0,2.147},{1.224,.223,2.151},{1.31,.459,1.923},{1.426,.724,1.579},{1.399,1.018,1.392},{1.304,1.266,1.261},{.971,1.506,.989},{.541,1.633,.637},{.001,1.712,.103}},v);
        float y=line.y+j.root(u).y*(1-S(0,.75,v));
        float z=d*line.z+(1-S(.24,.57,v))*.112f*(sq(sn(4*q))-.39f*g(q,0,.12f))*S(.01,.157,v);
        V p={x*line.x,y,z};
        float bridge=abs(x)+.083f*n2(x*13,v*33)-.12f;
        float bib=.286f+.06f*abs(x)+.113f*S(.183f,.56f,bridge)-.226f*S(.54f,.98f,abs(x));
        V tone=mix(C(0xd4dce3),C(0x546781),S(bib-.06f,bib+.048f,v));
        tone=mix(tone,C(0x243751),S(.36f,.47f,v)*S(.39f,.08f,abs(x)));
        tone=mix(tone,midnight,S(.334f,.038f,len(V((abs(x)-.47f)*.844f,(v-.447f)*1.27f))));
        return Point(p,tone*(.91f+.139f*n2(x*24,v*29)),u,j.open*S(.51,.02,v));
      };
      s.grid(82,43,EDIT1,dome);
      fur(dome,8600,23,.129f,1.024f,{0,-.64f,.03f},.24f);
      for(int d:{-1,1}){
        Local chamber(s,pose({d*1.046f,1.118f,.044f},d*.21f,.114f+.263f*j.blink,d*(.142f*j.kick-.22f-.031f*sn(j.t*8+d))));
        auto ear=[&](float u,float v){
            float a=2*u-1,w=.496f*(1-v*v)*(.893f+.142f*sn(pi*v));
            float ridge=S(.374f,.948f,abs(a));
            float edge=S(.432f,.837f,abs(a)+v*.241f);
            V p={a*w+d*.164f*v,v*(1.454f+.091f*j.open),(.287f+.301f*ridge-.21f*v)*(1-v*v)};
            V c=mix(C(0x562f41),inkColor(),edge);
            return Point(p,c,u,0);
        };
        s.grid(24,23,EDIT1,ear);fur(ear,1450,77+d,.142f,1.27f,{0,.76f,.152f},.212f);
      }
      for(int d:{-1,1}){
        // Ruffs natural to the jaw hinge, with the wind lifting the longer tips.
        auto cheek=[&](float u,float v){
           float a=pi*(u-.5f),y=1.393f*v-.528f;
           float wide=.387f+.147f*sn(pi*v);
           V p={d*(1.333f+sn(a)*wide),y,.224f+.638f*cs(a)+.206f*(1-v)};
           V c=mix(C(0x92abc6),C(0x2f415f),S(.387,.84,v+.172f*sn(6*u)))*(.74f+.31f*noise(int(97*u),int(131*v)));
           return Point(p,c,u,j.open*(1-u));
        };
        s.grid(27,27,EDIT1,cheek);fur(cheek,3500,41+d,.348f,.486f,{.358f*d,-.653f,.181f});
        eye(d);
        for(int i=0;i<6;i++){
           float a=.254f+.160f*i,y=.146f+.081f*(i%3);
           V p=dome(.5f+d*(.138f+.024f*(i%2)+.058f*(i/3)),y/2.048f).p;
           s.ell(p+Z*.012f,{.037f,.024f,.035f},C(0x535565),MATTE,8);
           if(!j.level)s.tube(13,4,HAIR,seal,[&](float u){return p+V(d*(.82f*u+.15f*u*u),(.219f-a*.421f)*u-.104f*u*u,.26f*u*u);},[&](float u){return .0043f*(1-u)+.0009f;});
        }
      }
      // Pebbled rhinarium with paired recessed lobes and a wet highlight.
      {
        Local snout(s,pose({0,.486f,2.013f},0,.021f+.123f*j.kick));
        s.grid(44,18,EDIT5,[&](float u,float v){
           float a=u*tau;
           V line=profile({{0,-.231,0},{.164,-.193,.177},{.366,-.053,.284},{.437,.109,.277},{.327,.209,.211},{0,.224,0}},v);
           return Point({line.x*sn(a),line.y+.033f*sn(a)*sn(a),line.z*cs(a)},C(0x141e31),u,v);
        },true);
        if(j.level==0&&j.t>.844f){
            for(int i=0;i<23;i++){
                float u=S(.844f+noise(i)*.041f,.929f+noise(i)*.034f,j.t);
                float x=.097f*randpm(i,81),y=.205f+.047f*cs(x*14),z=.218f+.013f*randpm(i,83);
                float k=.025f+.023f*noise(i,91);
                s.ell({x-.146f*(1-u),y+(1-u)*.328f,z},{k,k*.762f,k},pale,WAX,8);
            }
        }
        for(int d:{-1,1}){
           V p={d*.221f,.034f,.235f};
           s.ell(p,{.116f,.062f,.033f},C(0x070b16),MATTE,20,pose({},.31f*d,.016f,-.31f*d));
           s.rope([&](float u){float a=pi*u;return p+V(d*.112f*cs(a),.069f*sn(a)-d*.032f*cs(a),.015f-.031f*cs(a));},.018f,C(0x1e2837),EDIT5,18,6);
        }
      }
      s.rod({0,.307f,2.186f},{0,-.019f,2.158f},.024f,midnight,MATTE,10);
      teeth(true);
    }
    V inkColor(){return C(0x334963);}
    void eye(int d){
        Local iris(s,pose({.681f*d,.862f,1.335f},d*.423f,-.013f,d*(.051f+.082f*j.blink+.141f*j.kick)));
        auto surface=[&](float a,float h){
            float x=(a-.5f)*.65f,arc=sn(pi*a);
            float y=.146f*arc*(1-2*h)*(1-.959f*j.blink)-.047f*arc*j.blink;
            return V(x,y,.012f+arc*(.042f+.042f*sn(pi*h)));
        };
        s.grid(50,21,EDIT6,[&](float u,float v){
            V p=surface(u,v);
            float glance=S(.87f,.945f,j.t);
            float r=len(V(p.x+d*(.038f+.058f*glance),p.y+.039f*glance))*7.03f;
            V c=mix(C(0xf8a83c),C(0x673b1d),S(.659f,1.061f,r));
            c=mix(C(0x15131e),c,S(.421f,.58f,r));
            c+=V(437,488,599)*g(p.x,-(.038f+.058f*glance)*d-.041f,.018f)*g(p.y,.025f-.039f*glance,.021f);
            return Point(p,c,u,j.blink);
        });
        for(int side=0;side<2;side++){
           s.tube(26,7,HAIR,midnight,[&](float u){return surface(u,side)+Z*.009f;},[&](float u){return .006f+.016f*sn(pi*u);});
           s.grid(27,5,EDIT1,[&](float u,float v){
              V p=surface(u,side);
              return Point(p+V(0,(side?-1:1)*.172f*v*sn(pi*u),-.143f*v),mix(midnight,blue,v),u,0);
           });
        }
        auto brow=[&](float u,float v){
           V p=surface(u,0);
           return Point(p+V(0,.217f*v-.021f,.028f*sn(pi*v)-.146f*v*v),mix(C(0x233449),C(0x6f829a),S(.146f,.814f,v)),u,0);
        };
        s.grid(26,7,EDIT1,brow);fur(brow,341,38+d,.091f,.681f,{d*.79f,.33f,.01f},.271f);
    }
    void teeth(bool top){
        float d=top?1.f:-1.f;
        s.tube(79,11,LIPS,C(0x2c1724),[&](float u){return j.root(u)+Y*d*.03f;},[&](float u){return .07f+.019f*sq(sn(4*pi*u));});
        float out=S(.017f,.26f,j.open);
        if(out==0)return;
        for(int i=-7;i<=7;i++){
            int k=abs(i);
            float a=.5f+.061f*i+(top?0:.014f);
            float fang=top?(k==4):(k==3);
            float length=(fang?(top?.459f:.259f):.125f+.064f*noise(k,5)+.046f*(k>4))*out;
            float width=fang?.105f:.064f;
            V root=j.root(a)+V(0,d*.025f,-.093f-.071f*fang);
            s.sweep({root+Y*d*.08f,root,root+V(-root.x*.017f,-.482f*length,-.034f),root+V(-.04f*root.x,-length,-length*.295f)},
            {{width*.57f,width*.73f},{width,width},{width*.746f,width*.768f},{.006,.006}},ivory,EDIT4,14,4);
        }
    }
    void lower(){
        Local jaw(s,pose({},0,j.down));
        auto chin=[&](float u,float v){
            float a=pi*(u-.5f);
            V p=j.root(u)*V(1-.31f*v*v,1-v,.989f-.66f*v*v);
            p.y-=.569f*sn(v*pi*.651f)+1.74f*j.open*v*v*pos(cs(a));p.y-=.227f*sq(sn(a))*v;
            return Point(p,mix(seal,cream,S(.158,.638,cs(a))),u,-1.f-j.open*(1-v));
        };
        s.grid(54,22,EDIT1,chin);fur(chin,3400,51,.191f,.597f,{0,-1,.12f});
        teeth(false);
        if(s.control||j.level==2){
            s.grid(36,26,WAX,[&](float u,float v){
                float a=u*tau,x=sn(a),h=cs(a);
                V path=profile({{.289f,.074f,-.101f},{.713f,.093f,.203f},{.746f,.142f,.826f},{.611f,.155f,1.616f},{.401f,.161f,1.876f},{0,.149f,1.928f}},v);
                float trough=g(x,0,.097f)*pos(h);
                float motion=.161f*j.kick-.014f*sn(j.t*17);
                float y=path.y+.14f*h-.049f*trough+.093f*g(v,.33f,.194f)+motion*v*v;
                return Point({path.x*x,y,path.z},mix(C(0x692037),C(0xd85e6e),S(.012,.728,v)-.203f*trough),u,v);
            },true);
        }
    }
};
// Actual snow shelf follows the mandibular hinge at its near edge. The distant bank rises more slowly into the sunset.
void fir(Salon& s,V foot,float h,int seed){
    Local l(s,pose(foot,noise(seed)*tau,.02f,.061f*randpm(seed,16)).scale(h));
    s.stick({0,0,0},{0,.944f,0},.023f,pine,EDIT7,5);
    for(int i=0;i<8;i++)s.grid(15,3,EDIT7,[&](float u,float v){
        float a=tau*u,t=.09f+i*.104f;
        float wave=sn(a*7+i*1.713f);
        float r=(.239f-.0228f*i)*(1-v)*(.974f+.231f*wave+.173f*sn(a*3+i));
        float rise=(.241f+noise(seed,i,7)*.058f)*v;
        float tips=.038f*(1-v)*wave-.028f*cs(4*a+i);
        r*=.843f+.206f*noise(seed,i,9);
        V p={sn(a)*r,t+rise+tips*(1-v),cs(a)*r};
        return Point(p,mix(pine,seal,S(.107f,.39f,v+.16f*wave)),u,v);
    },true);
}
void valley(Salon& s,const Jaw& j,V offset){
    Local horizon(s,pose(offset));
    float dir=j.level==1?-1:1;
    s.grid(97,55,SKY,[&](float u,float v){
       float x=u*8-4,y=v*7-3.11f;
       float sky=y-.86f+.184f*ridge(x+.27f*j.t,3.11f*y);
       V c=mix(C(0xff5413),V(263,144,54),S(-.89f,.272f,sky));
       c=mix(c,C(0xb23d27),S(.226f,1.382f,sky));
       c=mix(c,C(0x432043),S(1.1f,2.36f,sky));
       c+=V(68,44,17)*g(x,-.49f*dir,.825f)*g(y,1.355f,.729f);
       return Point({x,y,-4.7f},c);
    });
    s.ell({-.472f*dir,1.431f,-4.377f},{.289f,.289f,.289f},V(578,477,263),LAMP,28);
    for(int d=0;d<3;d++)s.grid(126,21,SKY,[&](float u,float v){
        float x=u*8.f-4;
        float altitude=(.611f*abs(x)+.069f+.402f*ridge(2.4f*x+d,2.198f*d)-d*.107f);
        altitude+=.794f*g(x,(-2.482f+.56f*d)*dir,.486f)+.329f*g(x,2.486f*dir,.283f);
        float y=mix(-1.82f,altitude,v),rift=.148f*ridge(x*11-y*5,3*y);
        V c=mix(C(0xbe4c34),C(0x472844),d*.383f+.213f*(1-v)+rift);
        c=mix(c,C(0xffb65e),.765f*S(.89f,.986f,v+.665f*rift));
        return Point({x,y,-3.873f+d*.564f+.072f*sn(12*x+3*y)},c);
    });
    auto snow=[&](float x,float z){
        float side=abs(x);
        float y=-1.052f+.166f*sq(x)+.124f*ridge(x*2.7f,z*3.24f)+.227f*sn(x*4.1f+z)*S(.528,2.215,side);
        return y+S(.15f,1.047f,side)*(.288f*S(.992f,-1.686f,z));
    };
    s.grid(92,48,EDIT3,[&](float u,float v){
       float x=3.566f*(u-.5f);
       float lip=1.41f-.654f*x*x;
       float z=mix(-2.32f,lip,v);
       float y=mix(snow(x,z),-1.085f+.216f*x*x,S(.626f,1.f,v));
       return Point({x,y,z},mix(C(0x748bb5),C(0xffdfb1),v*.64f),x,z);
    });
    for(int d:{-1,1})for(int i=0;i<17;i++){
       int seed=d*51+i;float x=(.612f+.423f*noise(seed,13))*d;
       float z=.712f-1.634f*noise(seed,7),y=snow(x,z);
       fir(s,{x,y-.093f,z},.444f+.638f*noise(seed,8),seed);
    }
    // Catch the actual jaw at the near crest. The snowscape is deepest between the canines.
    s.grid(52,12,EDIT3,[&](float u,float v){
       V a=j.lip(u,false)-offset+V(0,.012f,-.055f);
       V b={a.x,snow(a.x,.107f),.107f};
       return Point(mix(a,b,v)+Y*(.048f*sn(pi*v)*sn(32*u)),mix(cream,seal,v),u*2,v);
    });
}
void flakes(Salon& s,const Jaw& j){
    for(int i=0;i<(j.level?133:622);i++){
       float a=noise(i,33),b=noise(i,65),z=5.82f*noise(i,18)-2.62f;
       float x=8*(frac(a+.42f*s.t)-.5f)+.194f*sn(31*b+s.t*13);
       float y=6*(frac(b-s.t*(.73f+.84f*noise(i,7)))-.5f)+.078f*cs(16*s.t+a*33);
       float r=.0037f+.0087f*sq(noise(i,5)),f=(z+2.62f)/5.82f;
       V col=mix(C(0x7e9bbb),pale,.24f+.76f*f);
       V p={x,y,z};
       s.ell(p,{r,.029f*(.33f+f),r},col,DUST,5,pose({},0,0,.652f+.214f*sn(a*38+s.t*6)));
    }
    float age=s.t-j.sneeze+.002f;
    if(age<=0)return;
    for(int i=0;i<283;i++){
       float u=age*7.82f-noise(i,71)*.536f;if(u<0)continue;
       float q=tau*noise(i,8),speed=.691f+noise(i,98);
       float r=(.098f+speed*u*1.316f)*sqrt(noise(i,17));
       V p={r*sn(q),-.286f+.786f*r*cs(q)-.291f*u*u,1.65f+u*(1.15f+1.717f*noise(i,88))};
       float scale=.023f*(.46f+.941f*noise(i,23))*window(0,.23f,1.12f,1.664f,u);
       if(scale<.002f)continue;
       s.ell(p,{scale,scale*(1+.691f*u),scale},mix(cream,ivory,noise(i)),GLINT,6,pose({},0,0,-q));
    }
}
void howl(Salon& s,int n){
    Jaw j(n,s.t);
    Local wave(s,pose({0,.037f*sn(12*s.t+n)+.082f*j.open-.19f*j.kick,.263f*j.kick},.046f*sn(s.t*6+n)+.011f*j.kick,.062f*j.kick,.051f*sn(8*s.t+1.7f*n)));
    Coat c{s,j};
    c.shoulders();c.head();c.lower();
    flakes(s,j);
    if(j.open<.003f)return;
    portal(s,j);
    if(n>=2||s.control){
        s.ell({0,-.33f,-.628f},{2.94f,2.86f,.412f},C(0x300e1f),MATTE,28);
        s.ell({0,.914f,.186f},{.241f,.629f,.182f},C(0x662135),WAX,14);
        return;
    }
    V centre={0,-.286f+.132f*j.lip(.5f,false).y,-.268f};
    valley(s,j,centre);
    Local miniature(s,pose(centre).scale(.424f));
    howl(s,n+1);
}
}
void yawn(Salon& s){
    using namespace winter;
    float t=s.t,enter=window(.095f,.636f,.677f,.967f,t);
    V eye={mix(-.741f,.103f,enter),mix(.61f,-.278f,enter),mix(8.43f,5.91f,enter)};
    V aim={0,mix(.74f,-.337f,enter),mix(1.421f,.452f,enter)};
    s.cam=View(s.W,s.H,eye,aim,mix(.98f,.962f,enter));
    s.sun=unit({-.864f,.711f,.448f});s.fill={.421f,.491f,.624f};s.sky={.183f,.226f,.248f};
    s.key={.513f,.676f,.862f};s.glance={.249f,.389f,.596f};s.occlusion=.682f;s.occlusionSize=.014f;
    s.focus=len(eye-aim);s.iris=2.37f;s.vignette=.28f;s.glow=.214f;s.threshold=152.f;s.grain=2.22f;
    for(int d:{-1,1})for(int i=0;i<21;i++){
        int seed=i+54*d;
        fir(s,{d*(1.86f+noise(seed)*6),-4.236f,-7.79f*noise(seed,6)-2.48f},3.76f+5.663f*noise(seed,7),seed);
    }
    howl(s,0);
    s.expose([&](Surface a,Light l,float depth){
        if(a.mat==DUST||a.mat==EDIT6)return a.c;
        if(a.mat==SKY||a.mat==LAMP||a.mat==GLINT)return a.c;
        V screen=s.cam.screen(a.p);
        float edge=min(min(screen.x,s.W-screen.x),min(screen.y,s.H-screen.y));
        l.ao=mix(1.f,l.ao,S(s.W*.014f,s.W*.033f,edge));
        V c=s.shade(a,l);
        if(a.mat==EDIT1||a.mat==EDIT2){
            float shine=.883f+.18f*a.u;
            bool jaw=a.v<-.5f;
            if(jaw)shine*=.721f-.18f*pos(a.n.y);
            float warmth=jaw?(-a.v-1)*.167f:a.v;
            float interior=jaw?0.f:S(1.092f,.428f,a.p.z)*g(a.p.x,0,.692f)*g(a.p.y,0,1.031f);
            V light=V(164,85,29)*warmth*(.27f+.84f*pos(-a.n.y)+l.rim);
            if(s.control)light*=.16f;
            c=c*shine+light;
            if(!s.control)c+=V(166,69,14)*(interior*(.131f+.792f*pos(a.n.y)+1.392f*l.rim));
            if(!jaw)c+=V(106,167,214)*(.829f*P4(1-l.nv)*pos(a.n.y+a.n.x*.39f)+.121f*P8(l.spec));
        }else if(a.mat==EDIT3){
            c+=V(147,61,15)*(pos(l.ref.y)+.194f);
        }else if(a.mat==EDIT4){
            c+=s.control?V(38,21,17):V(122,64,22)*(.451f+pos(a.n.y)+l.rim);
        }else if(a.mat==EDIT5){
            float bump=n2(a.u*143,a.v*51);
            c+=(V(41,47,61)*(.312f+bump*.283f)+V(29,39,55)*bump)*sat(.3f+a.n.y)+V(87,124,156)*P8(l.spec);
        }
        if(a.mat==EDIT7&&depth>7)c=mix(c*.41f,C(0x4d6691),S(8.6f,16.7f,depth));
        c+=V(13,16,23)*S(8.7f,11.4f,depth);
        return c;
    },[&](V ray){return mix(C(0x829ac2),C(0x192641),S(-.29f,.235f,ray.y));});
    s.finish();
}
