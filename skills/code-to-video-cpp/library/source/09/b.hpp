#pragma once
#include "atelier.hpp"
// High-relief opus tessellatum. A patch carries an array of individually cut stones.
// Four common grout vertices describe each socket. Tilt a chipped face above it.
struct Atrium{
    Pic& r;float t;
    V sun=unit(V(-.48,.67,.84)),halfLight;
    U uid=0;
    V milk=rgb(0xeacc9c),cream=rgb(0xf4ddb0),chalk=rgb(0xf7ead2),wine=rgb(0xac3321),umber=rgb(0x6c3222);
    V coal=rgb(0x1f2328),slate=rgb(0x303438),grey=rgb(0x495558),blue=rgb(0x34545d),gold=rgb(0xd8a341),black=rgb(0x121519);
    V ginger=rgb(0xd1622e),amber=rgb(0xdf8637),pine=rgb(0x366454);
    V collar;
    float ready,dart,rush,hit,rest,leap,arc,walk,step,finish,bodyZ=.36f;
    float floorY=-1.41f;
    Atrium(Pic& pic,float when):r(pic),t(when){
        ready=ease(.321,.414,t);dart=ease(.393,.556,t);rush=ease(.426,.608,t);
        hit=ease(.604,.711,t);rest=ease(.65,.824,t);
        leap=sat((t-.399f)/.344f);arc=4*leap*(1-leap);walk=ease(-.12,.263,t);
        step=walk*2.18f;
        finish=ease(.745,.955,t);
        float pan=-.06f+.31f*dart-.24f*rest;
        V eye(-1.45f+2.35f*t,-3.25f+1.45f*arc+1.04f*rest,12.36f+.36f*arc);
        r.camera(eye,V(pan,-.245f+.67f*arc+.113f*rest,0),25.8f-2.8f*walk+4.1f*dart-2.31f*rest,.036f-.064f*t);
        halfLight=unit(sun+unit(eye));
    }
    V material(V col,V n,V p,U seed,bool floor){
        float d=sat(dot(sun,n));
        float shine=q16(sat(dot(n,halfLight)));
        float diff=.62f+.47f*d;
        V shade=V(.81f,.84f,.92f)*(.41f-.17f*n.y)+V(1.04f,.91f,.76f)*(.76f*d+.1f);
        if(floor){
            float wave=noise(.84f*p.x+.05f,.95f*p.y+.32f)+.51f*noise(2.16f*p.x-.56f,2.12f*p.y);
            float shadeEdge=ease(-.47f,.78f,sinf(1.52f+p.x*1.19f-p.y*.63f+t*.45f)*.22f+.59f+wave*.74f);
            shade=V(.67,.69,.74)*diff+V(.41f,.32f,.23f)*shadeEdge;
            shine*=.21f;
        }
        float fleck=sn(seed+93);
        return col*shade*(1.f+.124f*fleck+.048f*sn(seed+52))+V(1,.89,.69)*((.062f+.081f*rnd(seed+314))*shine+.059f*sq(shine));
    }
    inline void stone(V a,V b,V c,V d,V col,U seed,bool floor=false){
        V p=(a+b+c+d)*.25f;
        V normal=unit(cross(c-a,d-b));
        if(normal.z<0)normal=-normal;
        if(r.control){
            V fill=material(col,normal,p,0,floor);
            r.quad({a,fill},{b,fill},{c,fill},{d,fill});return;
        }
        V n=unit(normal+V(sn(seed+2),sn(seed*13+1),.02f)*(floor?.13f:.083f));
        V tone=material(col,n,p,seed,floor);
        float sz=floor?.016f:.013f;
        float extent=.85f+.067f*rnd(seed+4);
        V offset=normal*(sz*(.53f+.76f*rnd(seed+351)));
        V grout=floor?mix(rgb(0x756350),tone,.33f):tone*.45f;
        V out[4]={a,b,c,d};
        SVert raw[4],inner[4];
        for(int k=0;k<4;k++){
            V q=out[k]-p;
            V top=p+q*(extent+.039f*sn(seed+k+54))+offset+normal*(.0038f*sn(seed+k+67));
            raw[k]={r.project(out[k]),grout};
            inner[k]={r.project(top),tone*(1.f+.063f*sn(seed*13+k))};
        }
        r.draw(inner[0],inner[1],inner[2]);r.draw(inner[0],inner[2],inner[3]);
        for(int k=0;k<4;k++){
            int j=(k+1)%4;
            float d=sat(dot(unit((out[k]+out[j])*.5f-p),sun));
            V side=mix(grout*.78f,tone*1.28f,d);
            SVert u={inner[k].s,side},v={inner[j].s,side};
            r.draw(raw[k],raw[j],u);r.draw(u,raw[j],v);
        }
    }
    template <class Shape,class Paint>void tess(int cols,int rows,Shape fn,Paint paint){
        U start=++uid*35143;
        vector<V> prev(cols+1);
        for(int j=0;j<=rows;j++){
            V lft{},tl{};
            for(int i=0;i<=cols;i++){
                U seed=start+73*i+j*6712;
                float u=(i+(i==0||i==cols?0:.135f*sn(start+i*73+((j%rows)*6712))))/cols;
                float v=(j+(j==0||j==rows?0:.092f*sn(seed*3+1)))/rows;
                V p=fn(u,v);
                if(i&&j){
                    float u0=(i-.5f)/cols,v0=(j-.5f)/rows;
                    stone(tl,prev[i],p,lft,paint(u0,v0),seed);
                }
                tl=prev[i];prev[i]=lft=p;
            }
        }
    }
    template<size_t N,class Dye>
    void vein(const array<V,N>& points,float z,float flatten,int rows,int cols,Dye dye){
        auto path=[&](float u,float v){
            V q=spline(points,u),d=spline(points,u+.015f)-spline(points,u-.015f);
            V side=unit(V(-d.y,d.x));
            return V(q.x,q.y,z)+q.z*(side*cosf(TAU*v)+Z*(flatten*sinf(TAU*v)));
        };
        tess(rows,cols,path,dye);
    }
    template<size_t N>
    void vein(const array<V,N>& points,float z,float flatten,int rows,int cols,V col){vein(points,z,flatten,rows,cols,[&](float,float){return col;});}
    template<class Fn>void gem(V c,V x,V y,V z,int rings,Fn shade){
        tess(rings,rings*2,[&](float u,float v){
            float a=PI*(u-.5f),b=TAU*v;
            return c+x*sinf(a)+cosf(a)*(y*cosf(b)+z*sinf(b));
        },shade);
    }
    void gem(V c,V x,V y,V z,int rings,V col){gem(c,x,y,z,rings,[&](float,float){return col;});}
    auto polish(V c,float gloss=1.f){
        return [=,this](V p,V n,float,float){
            float spec=q16(sat(dot(n,halfLight)));
            return c*(.51f+.66f*sat(dot(n,sun)))+V(.89,.78,.57)*gloss*(.48f*spec+.61f*q4(spec));
        };
    }
    void field(){
        constexpr int l=90,m=51;
        float s=.0825f;
        auto base=[&](int i,int j){
            U hash=i+j*22333U;
            V p=V(i+.17f*sn(hash-12),j+.15f*sn(hash+7),.039f*sn(hash+11))*s;
            p.x+=.025f*sinf(4*p.y+.7f*p.x);
            p.y+=.045f*sinf(.8f*p.x+p.y*.45f)+.018f*sinf(p.x*3.4f+p.y);
            return p;
        };
        for(int j=-m;j<m;j++)for(int i=-l;i<l;i++){
            int row=j<0?-j-1:j-8;
            int ix=(i+2024)%12;
            U h=(i+1788U)+(j+3564U)*1133;
            V color=cream;
            if(row>=18){
                if(row==18||row==20||row==28||row==30||row==37||row==39)color=coal;
                if(row==19||row==29||row==38)color=wine;
                if(row>=21&&row<28){
                    int k=row-21;
                    bool bit=(k==0&&(ix<10))||(k==6&&ix>=2)||(ix==0&&k<5)||(ix==9&&k>0)||(ix==6&&k<=3&&k>1)||(ix==3&&k<6&&k>=2)||(k==2&&ix>=3&&ix<=6)||(k==4&&ix>=0&&ix<4);
                    color=bit?coal:milk;
                }
                if(row>=31&&row<=36){
                    int k=abs((row-31)*2-5)+abs((ix%6)*2-5);
                    color=k<4?milk:k==4?gold:k<=6?wine:umber;
                }
                if(row>39)color=((i+j)%2)?blue:coal;
            }else{
                if(row==17)color=milk;
                if(abs(i)>55)color=milk;
                float fleck=noise(.084f*i,.088f*j);
                color*=.984f+.084f*fleck;
            }
            if(rnd(h+721)<.012f)color*=.67f;
            stone(base(i,j),base(i+1,j),base(i+1,j+1),base(i,j+1),color,h,true);
        }
    }
    void shadow(vector<Pixel>& field){
        int w=r.w/2,h=r.h/2;
        vector<V> occ(w*h);
        for(int j=0;j<h;j++)for(int i=0;i<w;i++){
            int k=2*j*r.w+i*2;
            if(r.buf[k].d<=field[k].d+.000005f)continue;
            V pt=r.eye+r.ray(2*i,2*j)/r.buf[k].d;
            V aim=r.project(pt-sun*(pt.z/sun.z))*.5f;
            occ[j*w+i].y=1;
            int x=int(aim.x),y=int(aim.y);
            if(x>=0&&y>=0&&x<w&&y<h)occ[y*w+x].x=1;
            for(int l=1;l<7;l++){
                int a=int(mix(i,aim.x,l/7.f)+.5f),b=int(mix(j,aim.y,l/7.f)+.5f);
                if(a>=0&&a<w&&b>=0&&b<h)occ[b*w+a].z=1;
            }
        }
        soften(occ,w,h,r.W*.004f,2);
        for(int y=0;y<r.h;y++)for(int x=0;x<r.w;x++){
            int k=y*r.w+x;if(r.buf[k].d>field[k].d+.000005f)continue;
            V v=occ[y/2*w+x/2];
            r.buf[k].c=r.buf[k].c*mix(white,V(.32,.32,.36),sat(.35f*v.x+.4f*v.z+.96f*v.y));
        }
    }
    void bond(){
        V peg(-4.1f,.41f,.19f);
        auto brass=polish(gold*.88f,1.17f);
        auto iron=polish(coal,.61f);
        r.oval(peg,.224f*X,.224f*Y,.144f*Z,28,iron);
        r.oval(peg+.072f*Z,.149f*X,.149f*Y,.144f*Z,24,brass);
        float current=0;
        auto curve=[&](float u,float a){
            float y=.31f*sinf(PI*u)+.65f*sinf(TAU*u);
            return mix(peg,collar,u)+a*V(.79f*sinf(TAU*u),y,.07f*sinf(3*PI*u))+V(0,.12f,0)*sinf(3*PI*u)*hit*(1-rest);
        };
        float low=0,high=2;
        const int m=144;
        array<float,m+1> lens{};
        for(int n=0;n<15;n++){
            float a=.5f*(low+high);
            V prev=peg;
            for(int i=1;i<=m;i++){
                V p=curve(i/float(m),a);lens[i]=lens[i-1]+len(p-prev);prev=p;
            }
            current=a;
            if(lens[m]>5.98f)high=a;else low=a;
        }
        auto point=[&](float u){
            float distance=lens[m]*sat(u);
            int i=clamp(int(lower_bound(lens.begin(),lens.end(),distance)-lens.begin()),1,m);
            float s=(distance-lens[i-1])/(lens[i]-lens[i-1]);
            return curve((i-1+s)/m,current);
        };
        const int count=29;
        for(int j=0;j<=count;j++){
            float u=float(j)/count;
            V pos=point(u),x=unit(point(u+.011f)-point(u-.011f)),y=unit(cross(x,Z)),z=cross(x,y);
            float twist=(j%2?-.91f:.47f)+.22f*sinf(j*1.34f-8*hit);
            V side=y*cosf(twist)+z*sinf(twist);
            r.wire(22,7,[&](float s){return pos+.135f*x*cosf(TAU*s)+.085f*side*sinf(TAU*s);},.029f,iron);
            r.wire(22,6,[&](float s){return pos+.135f*x*cosf(TAU*s)+.085f*side*sinf(TAU*s)-.012f*x+.012f*Y;},.012f,brass);
        }
    }
    V knee(V a,V b,float d1,float d2,float sign){
        V d=b-a;float l=max(.01f,len(d));V x=d/l;float m=clamp((sq(d1)-sq(d2)+l*l)/(2*l),0.f,l);
        return a+m*x+sign*sqrtf(max(.001f,d1*d1-m*m))*V(-x.y,x.x);
    }
    void dogleg(V joint,V paw,bool front,bool far){
        float z=far?.203f:.676f;
        V a=joint,c=paw+V(-.052f,.023f);
        float allowed=front?1.34f:1.49f;
        if(len(c-a)>allowed){
            V adjusted=a+unit(c-a)*allowed;
            paw+=adjusted-c;
            c=adjusted;
        }
        V e=knee(a,c,front?.585f:.64f,front?.64f:.67f,front?-1.f:1.f);
        V b=mix(a,e,.45f),d=mix(e,c,.64f);
        V hock=front?d+V(.02f,.04f):d+V(-.27f,.046f);
        V toe=paw+V(.19f,-.032f);
        if(!front){e.x-=.32f*(1-ready);e.y-=.11f*(1-ready);b=mix(a,e,.49f);}
        array<V,8> limb={a+V(0,.12f,.046f),a+Z*(front?.197f:.306f),b+Z*(front?.172f:.225f),
            e+Z*(front?.117f:.161f),mix(e,hock,.58f)+Z*.118f,hock+Z*.087f,mix(hock,c,.61f)+Z*.071f,c+Z*.078f};
        vein(limb,z,.71f,27,10,[&](float u,float v){
            V fur=front?slate:coal;
            if(v>.25f&&v<.32f&&u<.7f)fur=grey*.72f;
            if(u>.865f)fur=milk;
            return fur*(far?.78f:1.f);
        });
        vein(array<V,5>{paw+V(-.115,.007,.01),paw+V(0,0,.092),paw+V(.104,-.019,.101),toe+V(0,0,.069),toe+V(.076,-.031,.009)},z+.01f,.83f,7,8,milk*(far?.84f:1.f));
        for(int k=0;k<3;k++)r.oval(paw+V(.20f+k*.008f,-.046f,z+.055f-.056f*k),X*.061f,Y*.04f,Z*.027f,10,polish(umber,.3f));
    }
    void doghead(V base,float pitch){
        float startled=ease(.275,.31,t)*ease(.983,.947,t)+ease(.983,.997,t);
        float bark=ease(.39,.442,t)*ease(.757,.695,t);
        float peek=ease(.753,.941,t);
        float yaw=1.64f*peek;
        pitch-=.568f*peek;
        base+=V(.144f,.203f,.382f)*peek+Z*.132f;
        V f=rotY(rotZ(X,pitch),-yaw),u=rotY(rotZ(Y,pitch),-yaw),d=rotY(Z,-yaw);
        auto pt=[&](float a,float b,float c){return base+f*a+u*b+d*c;};
        // Ear lining uses a separate folded cross-section.
        for(int side:{-1,1}){
            float twitch=.52f*ease(.218,.272,t)+.33f*ready-.34f*rest+.16f*sinf(47*t)*bark;
            if(side==1)twitch+=.14f*ease(.70,.89,t);
            V root=pt(-.17f,.213f,.176f*side);
            V tip=pt(-.75f+.36f*twitch+peek*.23f,.27f+.68f*twitch+.126f*peek,(.31f+.286f*peek)*side);
            V apex=mix(tip,root,.61f)+u*.107f;
            tess(11,10,[&](float a,float b){
                V p=tubeArc(root,apex,tip,a);
                return p+(1-a)*(.234f*cosf(TAU*b)*(f+.43f*u+peek*d*side)+d*(.099f*sinf(TAU*b)));
            },[&](float a,float b){return ((b>.09f&&b<.38f&&a>.17f&&a<.81f)?umber:slate)*(side<0?.85f:1.f);});
        }
        gem(base,.403f*f,.425f*u,.328f*d,14,[&](float x,float y){return (x<.42f&&y<.08f)?grey*.66f:coal;});
        float part=.018f+.122f*ready+.49f*bark+.125f*rest+.18f*bark*sinf(TAU*(t-.34f)*7);
        V jaw=f*cosf(part)-u*sinf(part),under=u*cosf(part)+f*sinf(part);
        V hinge=pt(.11f,-.13f,0);
        gem(hinge+.305f*jaw-.059f*under,jaw*.322f,under*.098f,d*.187f,8,[&](float a,float b){return b<.16f?wine:slate;});
        gem(pt(.404f,-.021f,0),.371f*f,.192f*u,.213f*d,11,[&](float a,float b){
            return b>.28f&&b<.44f?milk:slate;
        });
        gem(pt(.73f,.025f,0),.126f*f,.108f*u,.167f*d,7,black);
        for(int side:{-1,1}){
            V hole=pt(.793f,.055f,side*.121f);
            r.oval(hole,f*.041f,u*.021f,d*.028f,12,polish(black,.17f));
            for(int j=0;j<3;j++){
                V q=pt(.418f+.088f*j,.005f-.027f*(j%2),.192f*side-.015f*j*side);
                r.oval(q,f*.017f,u*.017f,d*.014f,10,polish(black,.2f));
            }
            for(int j=0;j<3;j++){
                V root=pt(.398f+.091f*j,-.137f,.13f*side);
                if(ready<.25f)continue;
                r.grid(5,8,[&](float a,float b)->Vert{
                    V n=f*cosf(TAU*b)+d*sinf(TAU*b);
                    return {root-u*(a*(j==2?.127f:.081f))+.041f*n*(1-a),chalk*(.81f+.22f*dot(n,sun))};
                });
            }
            float blink=(1-.92f*ease(.785,.807,t)*ease(.843,.812,t))*(1-.97f*ease(.458,.478,t)*ease(.527,.501,t));
            float open=.05f+.95f*sat(startled)*blink;
            V eye=pt(.171f+peek*.084f,.146f+.033f*peek,side*(.271f-.05f*peek));V tangent=unit(f-d*(side*(.47f+1.85f*peek))),axis=unit(d*float(side)+f*(.47f+1.85f*peek));
            V ebright=eye+axis*.029f;
            r.oval(eye,.143f*tangent,.108f*open*u,.048f*axis,18,polish(black,.14f));
            r.oval(ebright,.11f*tangent,.092f*open*u,.05f*axis,20,polish(chalk,.18f));
            if(open>.18f){
                V center=ebright+axis*.032f+tangent*(.025f-.044f*finish+.019f*bark)+u*.019f*arc;
                r.oval(center,tangent*.071f,u*(.08f*open),axis*.042f,16,polish(gold,.17f));
                r.oval(center+axis*.018f,tangent*.043f,u*(.056f*open),axis*.035f,16,polish(black,.25f));
                r.oval(center+axis*.051f+u*.019f+tangent*.013f,tangent*.013f,u*.013f,axis*.012f,10,polish(chalk,1));
            }
            r.wire(12,7,[&](float s){return eye+axis*.022f+(-.125f+.255f*s)*tangent+u*(.028f+.087f*open+.034f*sinf(PI*s)-.052f*s*ready);},.024f,polish(umber*1.38f,.27f));
        }
        if(rest>.005f||bark>.01f){
            float hang=(.096f*bark+.31f*rest-.19f*peek);
            V a=hinge+.35f*jaw+.04f*under,b=hinge+.73f*jaw+.13f*under,c=hinge+.746f*jaw-.042f*under-Y*hang;
            tess(13,8,[&](float x,float y){V q=tubeArc(a,b,c,x);return q+(d*(.093f*cosf(TAU*y))+(.036f*sinf(TAU*y))*unit(mix(u,f,x)))*ease(1.04f,.87f,x);},[&](float x,float y){return wine*1.25f;});
        }
    }
    void dog(){
        float snooze=.046f*sinf(t*TAU*2.32f)*(1-ready);
        float push=ease(.426,.61,t), recoil=ease(.605,.708,t),retract=ease(.71,.81,t);
        float chestLift=ready*.48f+.58f*push-.37f*recoil+.27f*retract;
        V hip(-2.52f+3.02f*push-.79f*recoil-.22f*retract,-.878f+.48f*ready+.15f*arc-.13f*rest);
        V shoulder=hip+V(1.39f+.12f*push-.13f*rest,-.012f+chestLift-.48f*ready+snooze);
        V neck=shoulder+V(.29f-.058f*ready,.061f+.19f*ready);
        V skull=neck+V(.31f-.09f*ready-.13f*finish,-.05f+.133f*ready+.192f*push-.11f*rest+.065f*sinf(TAU*t*7)*ready*(1-rest),.45f);
        float pitch=-.045f+.41f*push-.262f*recoil-.116f*rest+.185f*arc-.177f*ease(.461,.483,t)*ease(.539,.49,t);
        collar=neck+V(-.202f,.28f,.39f);
        bond();
        float wag=ready*sinf((t-.281f)*TAU*3.35f);
        // As the collar checks the dog, the tail keeps going, then
        // droops below the returning chain until the cat is clear.
        float tuck=ease(.577f,.66f,t)*ease(.84f,.75f,t);
        array<V,7> tail;
        for(int i=0;i<7;i++){
            float u=i/6.f;
            V p=bez(hip,hip+V(-.78f,.15f+.38f*ready-.34f*tuck),hip+V(-1.04f-.13f*wag,.94f*ready-.72f*(1-ready)+.38f*wag-.78f*tuck),hip+V(-1.46f-.26f*wag,.74f*ready-.4f*(1-ready)+.4f*wag-.99f*tuck),u);
            tail[i]=p+Z*(.142f-.126f*powf(u,1.36f));
        }
        vein(tail,.345f,.85f,24,9,[&](float a,float b){return a>.83f?milk:slate;});
        auto feet=[&](bool far){
            float a=far?1.f:0.f;
            float jump=4*push*(1-push);
            V back(-1.99f-.35f*a-.61f*ready+2.79f*ease(.481f+.02f*a,.625f+.03f*a,t)-.57f*ease(.688f,.786f,t),
                floorY+.11f+.08f*a+.23f*jump);
            V front(.24f-.45f*a-.91f*ready+3.4f*ease(.419f+.021f*a,.591f+.018f*a,t)-1.35f*ease(.611f,.744f,t)-.28f*rest,
                floorY+.119f+.08f*a+.91f*jump+.44f*push-.44f*recoil+.09f*ready*(1-rest));
            dogleg(hip,back,false,far);dogleg(shoulder,front,true,far);
        };
        feet(true);
        array<V,8> back={
            hip+V(-.38f,-.047f,.031f),hip+V(-.273f,0,.292f),hip+Z*.423f,mix(hip,shoulder,.31f)+V(0,.065f,.365f),
            mix(hip,shoulder,.55f)+V(0,.06f,.419f),mix(hip,shoulder,.86f)+V(0,.02f,.526f),shoulder+V(.16f,.047f,.458f),neck+V(.14f,.08f,.123f)};
        vein(back,.414f,.78f,34,30,[&](float u,float v){
            if(v>.33f&&v<.44f&&u>.36f)return v>.38f?milk:grey;
            if(v>.095f&&v<.148f&&u<.8f)return grey;
            return u>.66f?coal:slate;
        });
        feet(false);
        V neckAxis=unit(skull-V(0,0,.45f)-shoulder),neckSide=cross(Z,neckAxis);
        gem(neck+.42f*Z,.456f*neckAxis,.343f*neckSide,.29f*Z,12,coal);
        tess(5,28,[&](float s,float a){
            return neck+Z*.424f+neckAxis*((s-.5f)*.229f)-.052f*neckAxis+(.407f*cosf(TAU*a))*neckSide+(.399f*sinf(TAU*a))*Z;
        },[&](float s,float a){return s<=.15f||s>=.85f?gold:wine;});
        for(int i=0;i<11;i++){
            float a=TAU*i/11;
            V p=neck+Z*.427f-.052f*neckAxis+(.41f*cosf(a))*neckSide+(.401f*sinf(a))*Z;
            r.oval(p,.041f*X,.041f*Y,.041f*Z,10,polish(gold));
        }
        doghead(skull,pitch);
    }
    void cat(){
        float hello=ease(.18,.305,t),compress=ease(.322,.392,t)-ease(.392,.431,t);
        float sit=ease(.781,.937,t);
        float floatz=.326f+.92f*arc;
        float acc=.5f*leap+.5f*smooth(leap);
        float x=3.94f-2.3f*walk-4.37f*acc-.43f*finish;
        float y=-.73f+2.31f*arc-.278f*compress-.082f*finish+.033f*sinf(4*PI*step)*(1-ready);
        V center(x,y);
        float pitch=.65f*(1-2*leap)*sinf(PI*leap)+.35f*compress-.16f*hello*(1-arc)-.67f*sit;
        V axis=rotZ(-X,-pitch),up=rotZ(Y,-pitch);
        if(sit>0){axis=rotZ(-X,-pitch-1.58f*sit);up=rotZ(Y,-pitch-1.58f*sit);}
        V hip=center-axis*.46f+up*(.026f+.302f*compress);
        V shoulder=center+axis*.357f+up*(.11f*arc);
        V head=shoulder+axis*.261f+up*(.249f-.133f*hello+.12f*arc+.14f*finish);
        auto stripes=[&](float u,float v){
            if(v>.31f&&v<.44f)return chalk;
            if(v>.09f&&v<.28f&&saw(5.62f*u+.46f*sinf(TAU*v))<-.22f)return umber*1.16f;
            return ginger;
        };
        array<V,8> tail;
        for(int i=0;i<8;i++){
            float u=i/7.f;
            float lag=ease(.635f,.683f,t)*ease(.746f,.69f,t);
            float curl=ease(.684f,.759f,t)*ease(.879f,.813f,t);
            V end=hip+V(.29f+.24f*sinf(t*TAU*1.8f)+arc*1.04f+.75f*sit+.39f*lag-.35f*curl,1.434f-.16f*hello-1.89f*arc-1.456f*sit-.36f*lag-.036f*curl);
            V c=hip+V(.84f+.12f*sinf(t*TAU*1.8f)+.16f*lag-.37f*curl,1.67f-1.65f*arc-2.02f*sit-.47f*lag-.2f*curl);
            V p=bez(hip,hip+V(.56f+.17f*arc,.09f-.58f*sit),c,end,u);
            tail[i]=p+Z*(.093f-.021f*u-.061f*ease(.9,1,u));
        }
        vein(tail,floatz-.062f,.81f,33,8,[&](float u,float v){return u>.87f?chalk:saw(6.1f*u)<-.12f?umber:amber;});
        auto feet=[&](bool far){
            for(int k=0;k<2;k++){
                float side=far?1.f:0.f;
                V root=k==0?hip:shoulder;
                float phase=fpart(step+.5f*side+.19f*k+.52f);
                float shift=phase<.5f?phase*2:2-2*phase;
                float lift=phase<.5f?0:sinf(TAU*(phase-.5f));
                V paw=V(x+(k?.0f:.8f)-.41f+.522f*(shift-.5f)*(1-ready),floorY+.095f+.043f*side+.18f*lift*(1-ready));
                paw+=arc*V(k?-.53f:.41f,2.52f)+V(.21f*side-.08f,0)*ready;
                if(t>.743f)paw=mix(paw, V(center.x+(k?-.39f:.12f)+side*.13f,floorY+.082f+.044f*side),finish);
                V joint=knee(root,paw,.35f,.38f,k?1.f:-1.f);
                V heel=mix(joint,paw,.44f)+V(.15f*(1-k),0);
                array<V,6> leg={root+V(0,.067f,.077f),mix(root,joint,.38f)+Z*(k?.103f:.135f),joint+Z*.083f,heel+Z*.067f,mix(heel,paw,.64f)+Z*.053f,paw+Z*.069f};
                float z=floatz+(far?-.116f:.134f);
                vein(leg,z,.8f,15,8,[&](float u,float v){return (u>.78f?chalk:u>.32f&&u<.44f?umber:ginger)*(far?.79f:1.f);});
                gem(paw+V(-.038f,0,z),X*.111f,Y*.072f,Z*.067f,5,chalk*(far?.8f:1.f));
            }
        };
        feet(true);
        array<V,7> torso={hip-.203f*axis+Z*.024f,hip-.11f*axis+Z*.192f,hip+Z*.255f,
          center+up*.041f+Z*(.242f-.061f*arc),shoulder+Z*.232f,shoulder+axis*.149f+up*.049f+Z*.18f,head+Z*.107f};
        vein(torso,floatz,.79f,23,18,stripes);
        feet(false);
        float turn=1.88f*ease(.741,.932,t);
        float peek=turn/1.88f;
        V f=rotX(rotY(-X,turn),.12f*peek),u=rotX(Y,.12f*peek),d=rotX(rotY(Z,turn),.12f*peek);
        V face=head+Z*(floatz+.003f);
        auto pt=[&](float x,float y,float z){return face+f*x+u*y+d*z;};
        for(int side:{-1,1}){
            V a=pt(-.09f,.097f,.14f*side);
            V b=pt(-.17f-.12f*compress+.10f*peek,.394f-.057f*arc-.13f*compress,.237f*side);
            tess(8,8,[&](float x,float y){return mix(a,b,x)+(1-x)*(f*(.123f*cosf(TAU*y))+d*(.091f*sinf(TAU*y)));},[&](float x,float y){return y>.09f&&y<.37f&&x<.73f?wine:umber;});
        }
        gem(face,f*.262f,u*.246f,d*.242f,10,[&](float a,float b){
            if(b>.297f&&b<.494f)return chalk;
            if(a<.44f&&saw(3.8f*a-.23f*sinf(TAU*b))<-.22f)return umber;
            return ginger;
        });
        for(int side:{-1,1}){
            V eye=pt(.154f+.026f*peek,.049f+.025f*peek,(.172f-.014f*peek)*side);
            V n=unit(f*.72f+d*float(side)),tan=unit(f-d*(.72f*side));
            float open=1-.84f*ease(.276,.31,t)*ease(.349,.315,t)-.84f*ease(.887,.926,t)*ease(.957,.937,t);
            r.oval(eye,.104f*tan,.079f*u*open,.036f*n,18,polish(black,.18f));
            r.oval(eye+.009f*n,.082f*tan,.064f*u*open,.039f*n,16,polish(rgb(0xb9cf64),.4f));
            r.oval(eye+.029f*n+.007f*tan,.023f*tan,.06f*u*open,.027f*n,12,polish(black,.14f));
            V chin=pt(.19f,-.073f,.078f*side);
            r.oval(chin,f*.112f,u*.075f,d*.097f,16,polish(chalk,.19f));
            for(int j=0;j<3;j++){
                V tip=pt(.27f-.054f*j,.01f-.091f*j,.48f*side);
                r.wire(9,5,[&](float s){return tubeArc(chin,pt(.31f,-.04f,.35f*side),tip,s);},.007f,polish(umber,.12f));
            }
        }
        r.oval(pt(.297f,-.033f,0),f*.046f,u*.038f,d*.06f,14,polish(black,.25f));
    }
    void shoot(){
        r.clear(umber);field();auto ground=r.buf;
        dog();cat();shadow(ground);
        for(int j=0;j<r.h;j++)for(int i=0;i<r.w;i++){
            int k=j*r.w+i;
            V p=r.eye+r.ray(i,j)/r.buf[k].d;
            float a=sat(.54f-.64f*abs(saw(.083f*p.x-.062f*p.y+.11f*t))+.22f*p.z);
            float dust=noise(p.x*44,p.y*44);
            r.buf[k].c=r.buf[k].c*(V(.81,.845,.878)+V(.37,.286,.23)*a)*(1+.048f*dust);
        }
        r.print(.086f,.108f,.016f,.87f);
    }
};
