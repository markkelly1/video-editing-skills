#pragma once
namespace cane {
constexpr V cream=rgb(0xffe3b4),coal=rgb(0x241321),kohl=rgb(0x190f20),honey=rgb(0xffa11a),vermilion=rgb(0xed4317),coral=rgb(0xe96556),mint=rgb(0x85f0cb),mustard=rgb(0xfbb94f),rose=rgb(0xe37978),steel=rgb(0xb4dce7),blue=rgb(0x114956);
struct Bundle {
    static constexpr int N=598;
    vector<V> tones,normal;
    // A cane may have its own eye, wedge, lens or ring nested in the next.
    // Every return is a solid whose axis follows the stock through depth.
    V design(float x,float y){
        float d=abs(x),r=std::hypot(d,y);
        V amber=mix(vermilion,honey,.74f*S(132,22,d)+.19f*sn(.046f*y));
        V c=mix(V(18,61,73),V(25,131,123),.46f+.38f*cs(r*.12f));
        auto bead=[&](float a,float b,float w,float h){return sq((d-a)/w)+sq((y-b)/h);};
        float side=bead(96,99,41,46);
        if(side<1)c=side>.76f?coal:side>.48f?cream:side>.3f?vermilion:coal;
        float face=p4(d/137)+p4((y-4)/121);
        if(face<1.04f)c=coal;
        if(face<.97f){
            float theta=atan2f(y,d);
            c=amber;
            if(y<14+.49f*(d-91)+5*sn(d*.21f))c=mix(cream,honey,.19f*sn(7*theta));
            // Fold black wedges inward from the forehead and outward from both cheeks.
            for(int i=0;i<3;i++){
                float top=127-i*19,low=49+i*13,p=(top-y)/(top-low);
                float a=16+32*i-9*p+5*sn(y*.083f+i);
                if(y>=low&&abs(d-a)<(1-S(0,1,p))*(11+3*i)+1)c=kohl;
            }
            float delta=y-(42+19*sq(d/104));
            if(d<96&&y>48&&y<108&&abs(delta-26+14*sn(d*.033f))<11*S(47,13,d))c=kohl;
            if(d<11*S(42,107,y)&&y>45)c=coal;
            for(int i=0;i<5;i++){
                float q=124-i*39.f,u=(d-61)/(132-61);
                float line=q-31*sn(1.66f*u)-18+6*sn(u*6.4f+i*.61f);
                if(d>68&&abs(y-line)<S(70,136,d)*(15.8f-1.4f*i))c=coal;
            }
            if(d>50&&abs(y-(-104+.29f*(d-65)+8*sn(d*.09f)))<10)c=coal;
            if(d<37&&abs(y-49-17*sq(d/36))<6)c=coal;
        }
        float q=(d-59)/37;
        float line=33+q*17+5*q*q;
        float h=sqrtf(pos(1-q*q));
        if(abs(q)<1.25f&&y>line-27*h-5&&y<line+24*h+14)c=coal;
        if(abs(q)<1.08f&&y>line-27*h-16&&y<line-17*h-1)c=cream;
        if(h>0&&y>line-17*h&&y<line+11*h){
            c=mint;
            float iris=bead(54,28,17,19);
            if(iris<1.4f)c=iris>1.02f?V(11,50,61):V(62,190,146);
            if(bead(53.7f,29,6.3f,16)<1)c=kohl;
            if(sq((x-(x<0?-54:54)+5)/4.5f)+sq((y-34)/4.5f)<1)c=white*251;
        }
        if(d>20&&d<68&&abs(y-(18-49*(d-20)/54))<5)c=coal;
        // Broad upper muzzle. The lower cane splits around two long ivory fangs.
        if(bead(0,-72,81,65)<1.07f)c=coal;
        if(bead(0,-78,66,55)<.94f)c=vermilion;
        if(bead(0,-65,65,55)<.97f)c=kohl;
        if(bead(1,-109,49,18)<1)c=coral;
        if(bead(1,-107,49,17)<.5f)c=V(170,44,54);
        for(int i=0;i<3;i++){
            if(bead(8+12*i,-55,5.5f,10)<1)c=cream;
            if(bead(9+14*i,-106,5,9)<1)c=cream;
        }
        if(y>-98&&y<-37){
            float a=(y+98)/61;
            if(abs(d-(38+19*a))<(13*sqrtf(a))*S(-38,-57,y)+1)c=cream;
        }
        float cheek=bead(42,-31,50,31);
        if(cheek<1.13f)c=coal;
        if(cheek<.99f)c=mix(cream,V(255,185,95),S(33,6,d)*.54f);
        for(int j=0;j<3;j++)for(int i=0;i<3;i++){
            if(bead(29+12*i+4*(j%2),-42+9*j+2*i,3,2.8f)<1)c=coal;
        }
        if(y>-34&&y<3&&d<9+25*S(-34,-9,y))c=coal;
        if(y>-25&&y<-.9f&&d<5+25*S(-28,-4,y))c=V(176,42,43);
        if(bead(18,-11,8,4)<1)c=coal;
        if(bead(7,-4,11,2.6f)<1)c=V(251,148,119);
        for(int j=0;j<3;j++){
            float u=(d-53)/87;
            if(u>0&&u<1&&abs(y-(-34-j*9+16*u-37*u*u-j*4*u))<1.44f*(1-.41f*u))c=cream;
        }
        return c;
    }
    Bundle():tones(N*N),normal(N*N){
        vector<float> height(N*N);
        for(int j=0;j<N;j++)for(int i=0;i<N;i++){
            float x=(i-N*.5f)*332/N,y=(j-N*.5f)*332/N;
            float a=x+2.7f*tex(x*.036f+.17f,y*.031f)+1.4f*sn(.097f*y+.012f*x);
            float b=y+2.2f*tex(y*.041f,x*.033f)+1.1f*sn(x*.11f);
            V c=design(a,b);
            // Squeeze a hexagonal bundle inside the broad colour fields.
            float u=a*.086f+.22f*sn(.073f*b)+.05f*sn(.24f*a);
            float v=b*.104f+.201f*sn(.09f*a);
            float r=4,second=6,tint=1;int I=int(floorf(u)),J=int(floorf(v));
            for(int y=J-1;y<=J+1;y++)for(int x=I-1;x<=I+1;x++){
                float dx=x+.5f*(y&1)+.06f*randpm(x,y)-u,dy=y+.06f*randpm(y,x)-v,q=dx*dx+dy*dy;
                if(q<r){second=r;r=q;tint=randpm(x-52,y+12);}
                else second=min(second,q);
            }
            float line=S(.092f,.0f,second-r);
            float smudge=tex(a*.05f,b*.091f);
            tones[i+j*N]=c*(.98f+.036f*tint+.046f*smudge-.182f*line);
            height[i+j*N]=.48f-.36f*r-.33f*line+.29f*smudge+.003f*luma(c);
        }
        for(int j=1;j<N-1;j++)for(int i=1;i<N-1;i++){
            int n=i+j*N;
            normal[n]={height[n-1]-height[n+1],height[n-N]-height[n+N],height[n]};
        }
    }
    V sample(float x,float y,bool slope=false)const{
        return sampleAt(slope?normal:tones,N,N,(x/332+.5f)*N,(y/332+.5f)*N);
    }
};
struct Slice {
    static constexpr float H=302,W=158,D=46;
    static constexpr int rows=164;
    Stage& s;
    const Bundle& pattern;
    float t,p,cut,turn,fall,sag;
    V C[rows+1];float A[rows+1];
    Slice(Stage& s,const Bundle& b):s(s),pattern(b),t(s.t),p(t/143){
        cut=H+29-(H+30)*S(-3,68,t);
        turn=S(68,106,t);
        fall=window(102,107,107,116,t)*.013f;
        sag=S(10,76,t);
        V base(0,0,0);
        for(int i=0;i<=rows;i++){
            float h=H*i/rows,v=h/H;
            float flex=1.38f*sag*S(cut+4,cut+141,h)*(.82f+.18f*v);
            float bounce=window(106,114,114,126,t)*.18f+window(126,130,130,138,t)*.042f;
            A[i]=mix(flex,pi*.5f-bounce*(.49f+.51f*v),turn);
            if(i==0)base=V(0,D*.5f*sn(A[i]),D*.5f+S(72,123,t)*42);
            else base+=pitch(Y,.5f*(A[i]+A[i-1]))*(H/rows);
            C[i]=base;
        }
    }
    float width(float y){
        float v=abs(y-H*.5f),r=39;
        return W-r+sqrtf(pos(r*r-sq(pos(v-(H*.5f-r)))));
    }
    V deform(float x,float y,float z,bool flap){
        float u=clamp(y*rows/H,0.f,float(rows));int i=min(rows-1,int(u));float v=u-i;
        float hand=.84f*tex(.074f*x,.061f*y)+.5f*sn(x*.09f+y*.05f);
        if(!flap)return V(x,y,z+hand);
        float tilt=mix(A[i],A[i+1],v);
        V pt=mix(C[i],C[i+1],v)+X*x+pitch(Z,tilt)*(z-D*.5f+hand);
        pt.y+=1.3f*sn(.012f*x+2*tilt)*sn(pi*turn)*S(35,H,y);
        return pt;
    }
    float emboss(float x,float y){
        float stampr=std::hypot(x,y);
        float mark=1.65f*g(stampr,77,2.21f)+1.1f*g(stampr,72,1.42f);
        float toe=min(sq((abs(x)-17)/14)+sq((y-36)/21),
                      sq((abs(x)-45)/13)+sq((y-12)/19));
        float pad=sq(x/39)+sq((y+18+.013f*x*x)/28);
        float d=min(toe,pad);
        return mark+5.5f*S(1.17f,.84f,d)+1.24f*g(d,1.36f,.17f);
    }
    void sheet(bool flap){
        float back=flap?0:-216,front=flap?D:0;
        for(int side=0;side<2;side++){
            if(!flap&&!side)continue;
            bool print=!flap||!side;
            Material m=print?CLAY:CREAM;
            s.grid(149,rows,m,[&](float u,float v){
                float y=H*v,x=(2*u-1)*width(y),z=side?front:back;
                float relief=print&&!s.control?pattern.sample(x,y-H*.5f,true).z:0;
                if(print&&!flap)relief=pattern.sample(x,y-H*.5f,true).z;
                float press=print?(flap?-1:1)*relief*.41f*S(cut,cut+26,y):emboss(x,y-H*.5f);
                V P=deform(x,y,z+press,flap);
                return Point(P,V(flap?1.f:0.f,print?1.f:0.f,0),x,y-H*.5f);
            });
        }
        for(int j=0;j<4;j++){
            bool horizontal=j<2;
            s.grid(horizontal?87:rows,flap?4:21,CREAM,[&](float u,float v){
                float y=horizontal?H*j:H*u;
                float x=horizontal?(2*u-1)*width(y):(j==2?-1:1)*width(y);
                float z=mix(back,front,v);
                V p=deform(x,y,z,flap);
                return Point(p,{flap?1.f:0.f,0,1},horizontal?x:y,z);
            });
        }
    }
    void tool(){
        float drift=0;
        for(int d:{-1,1}){
            V at(d*213,cut+23,drift);
            s.stick(at-Y*16,at,4.4f,steel,METAL,12);
            s.egg(at-Y*16,{6,6,6},steel,METAL,12,8);
            s.egg(at,{23,11,11},steel,METAL,16,10);
            s.egg(at+X*d*230,{10,17,17},coral,WOOD,16,10);
            s.tube(20,8,METAL,mustard,[&](float u){
                return at+V(d*225,17*cs(u*tau),17*sn(u*tau));
            },1.8f);
            s.tube(39,16,WOOD,coral,[&](float a){return at+X*d*(11+a*219);},[](float a){return 14.3f+4*sn(6*a)+3*S(0,.13f,a);});
            for(int i=0;i<4;i++)s.tube(19,8,METAL,mustard,[&](float u){
                return at+V(d*(18+5*i),19*cs(u*tau),19*sn(u*tau));
            },2.f);
        }
        s.tube(84,10,STEEL,steel,[&](float u){
            float x=432*u-216;
            return V(x,cut+7*sq(x/216),drift);
        },1.83f);
    }
    void bench(){
        s.grid(12,12,STONE,blue,1800,1500,[](float a,float b){return V(3200*a-1600,-1,1500*b-702);});
        s.grid(12,8,WALL,blue,1800,1000,[](float a,float b){return V(3200*a-1600,1000*b-135,-489);});
        for(int i=0;i<18;i++){
            V p(randpm(i,35)*691,0,-318+71*randpm(i,15));
            if(p.x>-219&&p.x<111)continue;
            float h=180+139*noise(i,84),r=34+9*noise(i,33);
            V c=i%4==0?mustard:i%4==1?cream:i%4==2?coral:mint;
            s.tube(21,26,WOOD,c,[&](float u){return p+Y*u*h;},[&](float u){return r*(.66f+.31f*sn(pi*u))*(1-.32f*S(.77f,.84f,u));});
            s.egg(p+Y*h,{r*.56f,9,r*.56f},steel,METAL,16,8);
            for(int j=0;j<3;j++){
                s.tube(29,7,METAL,steel,[&](float u){return p+Y*(h-5-6*j)+course(tau*u)*r*.55f;},2.5f);
                s.tube(35,6,CLOTH,c*.81f,[&](float u){return p+Y*(11+7*j)+course(tau*u)*r*(.71f+.028f*j);},2.6f);
            }
            s.tube(36,8,CLOTH,cream,[&](float u){return p+Y*(h*.61f)+course(tau*u)*r*.95f;},4.5f);
        }
        for(int i=0;i<12;i++){
            float sign=i%2==0?-1:1;
            float z=randpm(i,16)>0?165+239*noise(i,16):-146-68*noise(i,16);
            V p(sign*(257+151*noise(i,17)),0,z);
            float rad=9+20*noise(i,12);
            Local l(s,pose(p+Y*rad,randpm(i,54)*2));
            V c=i%3==0?mustard:i%3==1?coral:mint;
            s.stick({0,0,-91},{0,0,0},rad,c,CLOTH,24);
            s.egg({},{rad,rad,1},c,CLOTH,19,10);
            s.egg({0,0,-91},{rad,rad,1},c,CLOTH,19,10);
            s.tube(98,6,CLOTH,i%3==1?cream:coal,[&](float u){
                return V(0,0,1.3f)+polar(6*tau*u)*(rad*u);
            },rad*.056f);
        }
        for(int i=0;i<93;i++){
            V p((i%2?1:-1)*(175+219*noise(i,78)),2,260*randpm(i,92)+127);
            float r=1+4*noise(i,66);
            s.egg(p,{r,2,r*1.42f},i%2?rose:mustard,CLOTH,9,5);
        }
    }
    V powder(float x,float z){
        float wave=.093f*x+.83f*sn(z*.037f+x*.021f);
        float streak=tex(x*.112f,z*.021f);
        return mix(V(184,33,65),V(247,123,83),.61f+.14f*sn(wave)+.12f*streak+.12f*tex(x*.027f,z*.025f));
    }
    void take(){
        s.cam=View(s.W,s.H,{292+213*S(27,109,t),271+531*S(35,138,t),891-144*S(48,136,t)},{0,152-29*S(44,119,t),34+94*S(42,123,t)},1.249f+.081f*S(6,38,t)-.304f*S(45,107,t));
        s.shadows(1376,{-411,716,364},{0,108,59},.82f);
        bench();sheet(false);sheet(true);tool();
        s.develop([&](Surface d,int x,int y)->V{
            V n=d.n,c=d.c,p=d.p,L=unit(s.light.f.p-p);
            float rough=.042f*tex(.81f*d.u,.71f*d.v);
            if(d.mat==CLAY||d.mat==CREAM){
                bool isCane=d.mat==CLAY&&(!s.control||d.c.x<.5f);
                if(isCane){
                    V slope=pattern.sample(d.u,d.v,true);
                    c=pattern.sample(d.u,d.v);
                    n=unit(n+X*slope.x*.52f+cross(n,X)*slope.y*.52f);
                }else{
                    c=powder(d.u,d.v);
                    if(d.mat==CREAM&&d.c.z<.5f){c*=1-.09f*emboss(d.u,d.v);float l=tex(d.u*.034f,d.v*.061f); n=unit(n+X*(.07f*sn(d.u*.102f)+.14f*l)+Y*(.075f*sn(d.v*.126f)+.077f*l)); c*=1+.041f*sn(d.u*.68f+.0028f*sq(d.v));}
                    if(d.c.z>.5f){
                        float cut=S(4,0,abs(d.v));
                        c=mix(c,cream,.33f*cut);
                        c*=.95f+.06f*sn(d.u*.37f);
                    }
                }
            }
            if(d.mat==WOOD) c*=1+.038f*sn(.46f*d.v)+.037f*tex(d.u*.15f,d.v*.37f);
            if(d.mat==STONE){
                c=mix(blue,V(60,131,120),.51f+.27f*tex(.032f*p.x,.028f*p.z));
                float grid=S(.043f,.012f,abs(frac(.018f*p.x)-.5f))+S(.043f,.012f,abs(frac(.018f*p.z)-.5f));
                c+=V(13,25,14)*grid;
            }
            if(d.mat==WALL)c=mix(V(23,52,74),V(54,113,117),S(552,96,p.y));
            V ref=refl(n,d.view);
            float key=pos(dot(n,L)),rim=1-dot(n,d.view),sh=soft(s,p+1.2f*n,2.2f,1.47f);
            float oc=1-.61f*contact(s,x,y,25);
            float diffuse=(.49f+.09f*n.y+.68f*key*sh+.19f*pos(dot(n,unit(V(.56f,.51f,.65f))))+rough);
            float shine=p32(pos(dot(ref,L)))*sh;
            if(d.mat==STEEL||d.mat==METAL)return (c*(.38f+.42f*key)+V(87,102,145)*p8(abs(ref.y))+V(154,132,99)*sq(rim))*oc;
            return (c*diffuse+V(74,49,34)*(shine*.57f+sq(rim)*.68f))*oc;
        });
        finish(s,.12f,194,.36f,1.74f,len(s.cam.f.p-V(0,126,60)),15);
    }
};
void take(Stage& s){static Bundle bundle;Slice(s,bundle).take();}
}
