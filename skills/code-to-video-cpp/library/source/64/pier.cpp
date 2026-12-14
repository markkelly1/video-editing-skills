#include "light.hpp"
namespace spall {
constexpr V iron=rgb(0x495467),coal=rgb(0x171e2a),oxide=rgb(0x8f3f21),zinc=rgb(0x949495),ochre=rgb(0xfab224),cream=rgb(0xe3ddc1),concrete=rgb(0x949ba1);
constexpr V impact(82,93,0);
constexpr float first=20;
constexpr int blows[]={20,27,34,41,48,55,62,69,76};
constexpr float rods[]={-341,-211,-81,49,179};
struct Cell{
    V o;vector<V> p;
    float dist=0;
    int group=-1;
};
struct Bond{
    int a,b;
    float area,depth;
};
struct Panel{
    vector<Cell> cells;
    vector<Bond> bonds;
    static constexpr int n=10;
    V centre[n]={impact,V(75,161),V(11,28),V(-136,142),V(208,216),V(124,-107),V(-77,-232),V(179,-327),V(-82,332),V(151,396)};
    float area[n]{},remain[n]{},time[n]{};
    void seed(V p){
        for(auto& c:cells)if(len(p-c.o)<8)return;
        Cell c;c.o=p;c.dist=len(p-impact);cells.push_back(c);
    }
    void split(Cell& c,int i){
        c.p={V(-621,-941),V(244,-941),V(244,946),V(-621,946)};
        vector<V> tmp;
        for(int j=0;j<int(cells.size());j++){
            if(j==i)continue;
            V n=cells[j].o-c.o;
            float d=dot(n,(cells[j].o+c.o)*.5f);
            tmp.clear();
            for(int r=0;r<int(c.p.size());r++){
                V a=c.p[r],b=c.p[(r+1)%c.p.size()];
                float aa=dot(a,n)-d,bb=dot(b,n)-d;
                if(aa<0)tmp.push_back(a);
                if((aa<0)!=(bb<0))tmp.push_back(mix(a,b,aa/(aa-bb)));
            }
            c.p.swap(tmp);
        }
        float x=c.o.x,y=c.o.y;
        float edge=sq((x-201)/454)+sq((y-61)/443)+.106f*field(x*.013f,y*.018f);
        if(edge>=1)return;
        if(c.dist<31)c.group=0;
        else {
            float best=1e9;
            for(int k=1;k<n;k++){
                float d=len(c.o-centre[k]);
                if(d<best){best=d;c.group=k;}
            }
        }
    }
    void connect(Cell& c,int i){
        if(c.group<0)return;
        for(int r=0;r<int(c.p.size());r++){
            V a=c.p[r],b=c.p[(r+1)%c.p.size()];
            V p=(a+b)*.5f;
            int other=-1;
            float best=len(p-c.o)+.5f;
            for(int j=0;j<int(cells.size());j++)if(j!=i){
                float dist=len(p-cells[j].o);
                if(dist<best){best=dist;other=j;}
            }
            if(other<0||cells[other].group==c.group)continue;
            float rust=0;
            for(float x:rods)rust=max(rust,g(p.x,x,22));
            float cut=len(a-b)*74*(1-.51f*rust);
            bonds.push_back({c.group,cells[other].group,cut,len(p-impact)});
            area[c.group]+=cut;
        }
    }
    Panel(){
        for(int j=0;j<22;j++)for(int i=0;i<11;i++)
            seed({-579+(i+.41f*randpm(i,j))*78,-898+(j+.43f*randpm(j,i))*85});
        for(int j=0;j<11;j++)for(int i=0;i<9;i++)
            seed({-148+(i+.44f*randpm(i,j,8))*45,-211+(j+.46f*randpm(j,i,9))*53});
        for(int i=0;i<42;i++)seed(impact+roll(X,i*2.403f)*(12+2.31f*i));
        for(int i=0;i<int(cells.size());i++)split(cells[i],i);
        for(int i=0;i<int(cells.size());i++)connect(cells[i],i);
        std::fill_n(time,n,1000.f);time[0]=first;
        for(int f=20;f<105;f++){
            std::fill_n(remain,n,0.f);
            float impulse=0;
            for(int hit:blows)impulse+=S(hit-.11f,hit+3.7f,f);
            for(auto& b:bonds){
                float pressure=impulse*.102f-.0011f*b.depth+.023f*pos(f-68);
                if(b.b<0||time[b.b]+3>f)remain[b.a]+=b.area*sat(1-pressure);
            }
            for(int i=1;i<n;i++){
                float ratio=remain[i]/max(1.f,area[i]);
                float limit=.152f+.091f*noise(i,104);
                if(ratio<limit&&time[i]>f)time[i]=f;
            }
        }
    }
};
struct Work{
    Stage& s;
    Panel& p;
    float t,vibrate=0,load=0,recoil=0,fall,travel;
    Work(Stage& s,Panel& p):s(s),p(p),t(s.t){
        for(int b:blows){
            float d=t-b;
            vibrate+=S(-.1f,1,d)*expf(-pos(d)*.61f)*sn(1.89f*d);
            load+=S(-1,2,d)/9.f;
            recoil+=g(d,2.7f,1.3f);
        }
        fall=S(64,98,t);travel=S(0,139,t);
    }
    float release(const Cell& c)const{return c.group<0?1e3f:s.control?first:p.time[c.group];}
    Frame transform(const Cell& c,int i){
        if(c.group<0)return {};
        float elapsed=pos(t-release(c));
        int k=s.control?i:c.group;
        float loose=S(0,13,elapsed);
        V pivot=s.control?c.o:p.centre[k];
        float vel=s.control?1.9f:1;
        float w=randpm(k,67);
        V delta((2.8f+3.5f*w)*elapsed*vel,-.86f*sq(elapsed)+elapsed*randpm(k,9)*2.2f,(9+4*randpm(k,121))*elapsed);
        float turn=elapsed*(.034f+.014f*randpm(k,94))*vel;
        V slip=V(0,-1.1f*load,g(t,release(c)-2,4)*1.9f+1.4f*load*sn(pivot.x*1.17f));
        Frame f=pose(pivot+delta+slip,turn*w,turn*(.82f+.41f*randpm(k,21)),turn*randpm(k,67)*.71f);
        f.p-=f.dir(pivot);
        return f;
    }
    V relief(V a){
        float stain=fBm(a.x*.022f,a.y*.018f);
        float bulge=11*g(a.x,54,205)*g(a.y,34,217);
        float rust=field(a.x*.13f,a.y*.029f);
        float hole=g(len(a-impact),0,23+load*8)*S(first-1,first+3,t);
        a.z=23+bulge+3.42f*stain+1.27f*rust-27*hole;
        return a;
    }
    void cell(const Cell& c,int id){
        if(t-release(c)>43)return;
        Frame f=transform(c,id);Local l(s,f);
        float cut=load*S(477,26,c.dist);
        float strength=max(cut,S(release(c)-(c.group==0?1:11),release(c)+4,t));
        if(c.group<0)strength=0;
        V o=c.o;
        float fresh=release(c)<t?1.f:.29f;
        for(int i=0;i<int(c.p.size());i++){
            V a=c.p[i],b=c.p[(i+1)%c.p.size()];
            if(len(a-b)<.011f)continue;
            int n=clamp(int(len(b-a)/9),2,19);
            V outward=unit(cross(b-a,Z));
            auto edge=[&](float u,float v){
                V p=mix(a,b,u);
                float w=sn(pi*u),q=p.x*.099f+p.y*.067f;
                float rough=field(q+v*4.1f,v*9.2f);
                p+=V(4.1f*rough,3.8f*field(q*.84f,v*14),0)*w*min(1.f,len(b-a)*.12f);
                p+=unit(o-p)*(strength*(.16f+.89f*noise(id,i)+1.7f*abs(rough)));
                return p;
            };
            s.grid(n,5,STONE,[&](float u,float v){
                V p=relief(mix(o,edge(u,0),v));
                float bevel=pow8(v)*strength;
                return Point(p-Z*(bevel*2.29f),concrete*(1-.164f*bevel),p.x,p.y);
            });
            s.grid(n,9,SPECIAL1,[&](float u,float v){
                V p=relief(edge(u,v));
                float rough=field(p.x*.064f,p.y*.081f);
                p.z=mix(p.z-2.29f*strength,-38+rough*4,v);
                return Point(p,mix(rgb(0x79756e),rgb(0xc1b8a7),fresh),p.x+p.y*.61f,p.z);
            });
            s.grid(n,1,SPECIAL1,[&](float u,float v){
                V p=mix(o,edge(u,1),v);
                p.z=-38+field(p.x*.064f,p.y*.081f)*4;
                return Point(p,concrete,p.x,p.y);
            });
            if(strength>.21f){
                for(int m=0;m<n/2;m++){
                    float u=noise(id*41+i,m+5);
                    V q=edge(u,.4f)+Z*(randpm(m,id,i)*27);
                    float k=noise(id,i*83+m);
                    s.egg(q,V(3.6f,1.6f,3.9f)*(.42f+k),mix(coal,cream,k),SPECIAL1,5,3,pose({},i*3.3f,m*1.6f));
                }
            }
        }
    }
    void rodsAndPier(){
        box(s,{-469,0,-248},{178,1300,197},rgb(0x616567),STONE);
        box(s,{-203,766,-274},{437,157,201},concrete,STONE);
        box(s,{-204,-685,-273},{438,191,201},concrete,STONE);
        for(float x:rods){
            auto axis=[&](float v){return V(x+2*sn(v*5+x),v*1902-951,-61+3*sn(v*11+x));};
            int turns=91;
            s.grid(24,turns*6,SPECIAL2,[&](float u,float v){
                float a=tau*u,d=abs(frac(v*turns+2*u)-.5f);
                float r=12.9f+3.1f*S(.23f,.062f,d)+.86f*sn(3*a+v*55);
                return Point(axis(v)+V(sn(a)*r,0,cs(a)*r),oxide,u*83,v*1902);
            },true);
            s.tube(21,7,SPECIAL2,oxide,[&](float v){return axis(v)+V(9,0,9);},1.53f);
        }
        for(int j=-5;j<=5;j++){
            V p(-22,177*j+36,-93);
            cylinder(s,p-398*X,p+249*X,10.3f,oxide,SPECIAL2,13);
            for(int k=-16;k<=10;k++)ring(s,p+X*(22*k),Y*11,Z*11,1.83f,oxide,SPECIAL2,9,4);
            for(float x:rods)if(x>=-262) {
                s.tube(24,5,IRON,iron,[&](float u){
                    return V(x+sn(tau*u)*21+cs(tau*u)*14,p.y+sn(tau*u)*17,-78+cs(tau*u)*32);
                },1.69f);
            }
        }
        for(int i=0;i<int(p.cells.size());i++)cell(p.cells[i],i);
    }
    void hammer(){
        float retract=1-S(0,18,t)+S(77,99,t);
        V tip=impact+V(13*sn(.065f*t)-13,6*sn(.12f*t),34-57*load)+V(217,-20,157)*retract+V(587,-363,279)*S(94,129,t);
        V dir=unit(V(.9f,-.124f+.076f*sn(.12f*t)-.153f*retract,.59f));
        tip+=dir*(29*recoil);
        Frame frame=vertical(tip,dir);Local l(s,frame);
        auto shaft=[&](float lo,float hi,float r,V c,Material m=STEEL,int n=15){
            cylinder(s,Y*lo,Y*hi,r,c,m,n);
        };
        s.grid(6,7,STEEL,zinc,79,67,[&](float u,float v){
            float radius=2+v*13;
            return V(sn(tau*u)*radius,65*v,cs(tau*u)*radius);
        },true);
        shaft(63,202,15,zinc,STEEL,6);
        shaft(161,172,19,coal,IRON);
        float shift=196-8*recoil;
        shaft(shift,shift+123,38,iron);
        for(int j=0;j<6;j++)
            shaft(shift+9+j*11,shift+14+j*11,43+j*1.5f,j%2?zinc:coal);
        shaft(shift+86,shift+481,63,ochre,SPECIAL3,27);
        for(int i=0;i<3;i++){
            shaft(shift+80+i*109,shift+97+i*109,67,i==0?coal:iron);
            shaft(shift+94+i*109,shift+100+i*109,68,zinc);
        }
        for(float d:{-1.f,1.f}){
            V q(d*59,0,4);
            cylinder(s,q+Y*(shift+76),q+Y*(shift+442),11,zinc,STEEL,9);
            cylinder(s,q+Y*(shift+74),q+Y*(shift+103),18,iron,IRON,6);
            s.tube(21,11,LEATHER,coal,[&](float v){
                return cubic(q+Y*(shift+338),q+V(131*d,597,0),q+V(d*114,676,-81),q+V(d*273,816,-343),v);
            },11);
        }
    }
    void car(int i,float x,float z,float heading,V body,bool truck){
        float dir=cs(heading)>0?1:-1;
        Frame orientation=pose({x,-833,z},heading);
        Local l(s,orientation);
        // Staggered pairs of headlights and a skirt catch pooled road light.
        s.grid(60,13,PAINT,body,9732,647,[&](float u,float v){
            float a=u*tau,ny=cs(v*pi),width=.84f+.16f*powf(pos(sn(pi*v)),.54f);
            float z=699*signedpow(cs(a),.51f),x=1743*signedpow(sn(a),.51f);
            return V(x*width,512-287*ny-91*S(871,1754,x)*v,z*width);
        },true);
        s.grid(42,12,GLASS,rgb(0x172c3e),7242,981,[&](float u,float v){
            float a=tau*u,w=1-.38f*v;
            return V(-141-93*v+1381*signedpow(sn(a),.38f)*w,692+573*v,638*signedpow(cs(a),.39f)*(1-.17f*v));
        },true);
        s.egg({-229,1243,0},{934,59,548},body,PAINT,27,11);
        V lampColor=i%2?V(579,504,381):V(482,549,611);
        box(s,{1665,461,0},{36,118,408},coal,LEATHER);
        for(float d:{-1.f,1.f}){
            V chassis(-91,999,d*584);
            s.stick(chassis-Y*326+Z*(d*47),chassis+Y*253-Z*(d*51),49,body,PAINT,9);
            s.stick({-1518,713,594*d},{-1049,1233,508*d},72,body,PAINT,9);
            s.stick({1197,703,537*d},{659,1229,498*d},42,zinc,PAINT,9);
            rail(s,{-1468,331,689*d},{1272,331,691*d},27,18,iron,STEEL);
            rail(s,{-1536,746,618*d},{1152,737,618*d},24,23,zinc,STEEL);
            s.egg({794,839,715*d},{113,62,106},body,PAINT,12,9);
            s.egg({766,867,736*d},{85,24,79},lampColor*.46f,LAMP,12,6);
            s.egg({1567,533,537*d},{98,87,164},lampColor,LAMP,15,10);
            s.egg({-1567,561,553*d},{121,97,123},V(456,47,19),LAMP,13,8);
            cylinder(s,{1633,513,473*d},{1672,513,464*d},74,lampColor,LAMP,17);
            for(float k:{-1.f,1.f}){
                V p(k*1037,256,677*d);
                cylinder(s,p-Z*(129*d),p+Z*(42*d),272,coal,LEATHER,26);
                cylinder(s,p+Z*(48*d),p+Z*(56*d),139,zinc,STEEL,18);
                ring(s,p+Z*(59*d),X*163,Y*163,19,iron,STEEL,21,4);
                for(int j=0;j<5;j++)
                    s.stick(p+Z*(61*d),p+Z*(61*d)+roll(X,5*t+j*tau/5)*141,20,coal,IRON,5);
            }
        }
        if(truck){
            box(s,{-1878,1121,0},{1521,816,773},body,PAINT);
            for(int j=0;j<6;j++)box(s,{-3162+j*493.f,1572,0},{25,19,791},V(381,156,71),LAMP);
        }
    }
    void road(){
        s.def={47,78,103};
        panel(s,{0,-839,-3447},X*12077,Z*6168,coal,FLOOR,9,9);
        for(int i=-4;i<=5;++i){
            float x=1177*i,top=2379+1891*randpm(i,59);
            box(s,{x,top-2712,-11837},{567,2712,789},rgb(0x1a2638),WALL);
            for(int j=0;j<69;j++){
                if(noise(j,i)<.73f)continue;
                float u=x+(j%7-3)*146,y=top-137-(j/7)*254;
                box(s,{u,y,-11017},{46,68,6},noise(i,j,23)>.5f?rgb(0xdca260):rgb(0x79bbd6),LAMP);
            }
        }
        for(int i=0;i<10;i++){
            float x=i*1526-6601;
            cylinder(s,{x,-826,-7321},{x,2262,-7321},58,iron,IRON,9);
            V head(x,2239,-7132);
            cylinder(s,head-Z*235,head+X*388,36,iron,IRON,8);
            s.egg(head+X*426,{197,88,118},V(374,249,111),LAMP,13,7);
        }
        for(int i=0;i<5;i++) {
            float x=frac(.237f*i+t*.0086f)*26523-13261;
            car(i,x,-5218-.11f*x,.144f,i%2?iron:oxide,i==3);
        }
        for(int i=0;i<4;i++){
            float x=frac(.25f*i-.0117f*t+.53f)*23883-11942;
            car(i,x,-2771-.116f*x,pi+.133f,i%2?zinc*.64f:rgb(0x346377),i==1);
        }
        for(int j=0;j<8;j++){
            float z=-441-j*941;
            box(s,{0,1264,z},{7574,281,239},concrete*.67f,STONE);
            box(s,{0,991,z},{7972,37,256},coal,IRON);
            for(int i=-3;i<=3;i++)
                box(s,{i*1038.f,934,z+129},{221,36,83},j%2?V(157,224,245):V(312,161,39),LAMP);
        }
        for(int i=0;i<15;i++){
            float x=i*711-4331;
            cylinder(s,{x,-989,-1382},{x,-535,-1382},33,iron,IRON,9);
            box(s,{x,-571,-1364},{72,23,24},V(374,112,16),LAMP);
        }
        rail(s,{-6309,-613,-1349},{6412,-613,-1349},57,31,iron,STEEL);
        for(int j=0;j<2;j++)
            cylinder(s,{-2587,-1174,-596.f-j*641},{-2587,1448,-596.f-j*641},637,concrete,STONE);
    }
    struct Puff {V p;float size,mass;};
    vector<Puff> cloud;
    void rubble(){
        for(int j=0;j<12;++j){
            float hit=j<9?blows[j]:p.time[j-7];
            if(s.control&&j>=9)hit=first;
            if(t<hit||t>hit+57)continue;
            for(int i=0;i<(j<9?34:93);i++){
                int k=j*785+i;
                float age=t-hit-noise(k,4)*4;
                if(age<=0)continue;
                V start=(j<9?impact:p.centre[j-7])+Z*34;
                V dir=unit(V(randpm(k,6),randpm(k,7),.26f+noise(k,71)));
                float speed=(9+14*noise(k,11))*(j<9?1:.82f);
                V a=start+dir*(speed*age)-Y*(.69f*age*age);
                if(a.y>-709){
                    float r=(j<9?1:.9f+1.2f*noise(k,53))*(.76f+4.9f*sq(noise(k,37)));
                    Frame twist=pose({},i+age*.33f,i*.61f+age*.14f);
                    Local chip(s,Frame{a,twist.x,twist.y,twist.z});
                    V c=mix(iron,cream,noise(k,85));
                    s.grid(5,3,SPECIAL1,c,r*6,r*3,[&](float u,float v){
                        float h=.22f+.78f*sn(pi*v),w=.83f+.29f*sn(11*sn(tau*u)+k);
                        return V(.73f*h*sn(tau*u)*w,2.9f*(v-.5f),h*cs(tau*u)*1.13f)*r;
                    },true);
                }
                if(i%3==0){
                    V centre=start+dir*speed*(age/(1+.095f*age))+V(age*2,-age*.72f,19+2*age);
                    float damp=S(31,2,age)*S(0,3,age);
                    if(damp>.01f)cloud.push_back({centre,(10+noise(k,94)*16+age*1.78f)*(j<9?1:1.94f),damp*(j<9?.099f:.147f)});
                }
            }
        }
    }
    void atmosphere(){
        for(auto& p:cloud){
            V q=s.cam.screen(p.p);
            float x=q.x*.5f,y=q.y*.5f;
            float r=q.z*p.size*.5f*s.cam.lens;
            if(r<.9f||q.z>.009f)continue;
            float r2=1/(r*r);
            for(int j=max(0,int(y-r));j<min(s.h,int(y+r+1));j++)
                for(int i=max(0,int(x-r));i<min(s.w,int(x+r+1));i++){
                    int k=j*s.w+i;
                    float weight=pos(1-(sq(i-x)+sq(j-y))*r2);
                    if(weight==0||s.z[k]>q.z*1.05f)continue;
                    V fog=mix(V(138,155,161),V(233,175,107),S(279,-61,p.p.x));
                    s.color[k]=mix(s.color[k],fog,p.mass*sq(weight));
                }
        }
    }
    V shade(Surface b,int x,int y,Lighting& l){
        auto [a,n,c,e,u,v,m]=b;
        V lamp=V(.27f,.105f,.016f)*g(a.x,217,266)*g(a.y,2,617);
        if(m==DUST||m==LAMP)return c;
        if(m==STONE||m==SPECIAL1){
            float coarse=field(u*.078f,v*.069f);
            float grain=field(u*.49f,v*.53f);
            float lump=field(u*.146f,v*.168f)+.37f*field(u*.31f,v*.24f);
            float pores=S(-.72f,-.96f,grain);
            c*=.93f+.113f*coarse+.113f*grain+.071f*lump-.39f*pores;
            if(m==STONE&&abs(a.z)<186){
                float streak=fBm(u*.037f,v*.0024f);
                float rain=field(u*.21f,v*.021f);
                float rust=S(.22f,1.51f,streak+.48f*rain+.17f*coarse);
                c=mix(c,oxide,rust*.86f);
                float seam=abs(frac((v-228+2*coarse)/488)-.5f);
                c*=1-.41f*S(.009f,.001f,seam);
                float paint=window(-164,-159,-73,-66,v+.28f*u+grain*4);
                float chevron=frac((u-.81f*v)/164);
                V stripe=chevron>.53f?coal:ochre;
                c=mix(c,stripe,paint*S(-.89f,-.42f,grain+.34f*coarse-.22f*abs(streak)));
                float dx=frac((u-51)/286)-.5f,dy=frac((v+62)/273)-.5f;
                float bolt=sqrt(dx*dx+dy*dy);
                c*=1-.69f*S(.052f,.044f,bolt)+.27f*g(bolt,.051f,.005f);
            }
            if(m==SPECIAL1)c=mix(c,mix(rgb(0x363d49),rgb(0xefe4cc),sat(.43f+.572f*lump)),S(.41f,.72f,abs(lump)));
            b.c=c;b.n=unit(n+V(grain,coarse,lump)*(m==STONE?.117f:.24f));
            b.mat=MATTE;
        }
        if(m==SPECIAL2){
            float k=fBm(.13f*u,.12f*v),d=field(.63f*u,.71f*v);
            b.c=mix(rgb(0x542e27),rgb(0xc76425),S(-.83f,.61f,k))*(.89f+.19f*d);
            b.n=unit(n+V(d,k,0)*.083f);
            b.mat=LEATHER;
        }
        if(m==SPECIAL3){
            float wear=field(u*.11f,v*.12f)+.32f*field(u*.67f,v*.65f);
            float stripe=S(.09f,.11f,frac((v-.41f*u)/74))*S(.47f,.45f,frac((v-.41f*u)/74));
            b.c=mix(ochre,coal,stripe*window(31,35,261,269,v));
            b.c=mix(b.c,iron,S(.61f,.94f,wear));
            b.mat=LEATHER;
        }
        V result=l.shade(b,x,y,lamp,1.f,a.z<-1534?.49f:-1.f);
        if(m==IRON||m==SPECIAL2||m==STONE){
            V r=reflect(e,n);
            float hot=pow16(sat(dot(r,unit(V(.78f,.29f,-.61f)))));
            result+=V(267,121,47)*(hot+.39f*g(a.x,170,156)*pow4(sat(n.x)));
        }
        if(a.z<-1719){
            V r=reflect(b.view,b.n);
            float ray=g(r.y,.52f,.121f)+.46f*g(r.x,.49f,.19f);
            if(b.mat==GLASS||b.mat==PAINT)result+=V(45,74,91)*ray;
            result=mix(result,V(15,43,62),.17f+.65f*S(2011,9172,-a.z));
        }
        if(m==FLOOR){
            float h=frac((a.x+11942)/23883-.53f+t*.0117f);
            float lamp=abs(frac(4*h+.239f+.024f*field(a.x*.02f,a.z*.067f))-.5f);
            result+=V(196,117,71)*g(lamp,0,.071f)*g(a.z,-1951,1233);
        }
        return result;
    }
    void draw(){
        float rise=S(64,143,t);
        V eye(461-894*travel,-128+349*rise,1027+527*travel);
        V target=mix(impact,V(77,-99,-58),S(3,111,t));
        target+=V(6*vibrate,13*vibrate-16*sn(.043f*t),0);
        float pan=1.533f-.489f*S(0,132,t);
        s.cam=View(s.W,s.H,eye,target,pan,Y+X*(.079f-.156f*travel+.019f*vibrate));
        s.shadows(1442,{-521,598,878},{-8,31,0},.813f);
        road();rodsAndPier();hammer();rubble();
        Lighting l{s};l.key={.81f,1.14f,1.56f};l.sky={.092f,.2f,.33f};l.bounce={.114f,.052f,.028f};
        l.rim={.81f,.318f,.069f};l.bias=2.4f;l.soft=1.37f;
        s.develop([&](Surface b,int x,int y){return shade(b,x,y,l);});
        atmosphere();
        focus(s,len(target-eye),11.9f+3.6f*fall,146+175*fall);
        printFilm(s,3.17f,.273f,.87f,1.069f,2.1f,V(.94f,1.02f,1.03f));
    }
};
}
void pier(Stage& s){static spall::Panel p;spall::Work w(s,p);w.draw();}
