// AIR / Interval. A new subject for the lapped ramie renderer.
// The three hems ride separately on bronze travellers. Units are metres.
// A cut pattern is drawn in material coordinates on a 12 m perspective plane.
// It is never drawn in camera space. The below-water copy shares every vertex.
#include "loom.hpp"
#include <string>
namespace air {
constexpr float eyeY=1.20f, distance=12.f, top=3.52f, drop=3.265f;
constexpr V chalk=rgb(0xfff9eb), yarn=rgb(0xfff2cd), brass=rgb(0xb78342);
constexpr V bone=rgb(0xfff3d8), cloud=rgb(0xe4eeee), pale=rgb(0xd3ded7),
    shell=rgb(0xffdfbd), saffron=rgb(0xf6b253), quince=rgb(0xf89645),
    madder=rgb(0xeb5643), blush=rgb(0xfbaca0), rose=rgb(0xde7866),
    indigo=rgb(0x456886), celadon=rgb(0x84c1b7), jade=rgb(0x288c91),
    grey=rgb(0xb4c9c6), slate=rgb(0x6d8a9b), apricot=rgb(0xffbc77);
constexpr float start[3]={-3.77f,-2.08f,-.635f}, end[3]={.635f,2.08f,3.77f};
constexpr float depths[3]={1.49f,-.12f,-1.84f};
struct Piece {float a,b,d,e;V c;};
struct Bundle{
    Stage &s;
    int id;
    float t,z,k,a,b,w;
    static constexpr int nx=200,ny=140;
    vector<V> shape,norm;
    Bundle(Stage &s,int i):s(s),id(i),t(s.t/24.f),z(depths[id]),k(1-z/distance),
        a(start[id]),b(end[id]),w(b-a),shape((nx+1)*(ny+1)),norm(shape.size()){
        drape();
    }
    int idx(int i,int j)const{return clamp(j,0,ny)*(nx+1)+clamp(i,0,nx);}
    // A vertical integral of the local tilt (pressure, gravity, and a decaying
    // return wave). The opening travels down from the rings. The length of a
    // tightly gathered cross-section is carried by the depth of its pleats.
    void drape(){
        const float arrival=(2-id)*.138f;
        const float ruler=drop/ny;
        const float span=1.047f*w/nx;
        const float offset=(id==2?-.83f:id*1.84f+.87f);
        float front=0,descent=0;

        for(int j=0;j<=ny;j++){
            float v=float(j)/ny;
            float lag=arrival+.29f*v;
            float air=window(.01f+lag,1.73f+lag,3.53f+lag,4.78f+lag,t);
            float open=window(.32f+lag,2.36f+lag,3.57f+lag,5.01f+lag,t);
            float rest=1-open;
            float phase=mix(offset,.87f,open);
            float kick=g(t,1.33f+lag,.69f)+.84f*g(t,4.43f+lag,.63f);
            float recovery=g(t,5.31f+lag,.42f);
            float flutter=rest*(.08f+.8f*kick+.27f*recovery);
            float ang=air*(.805f+.195f*sn(pi*v*1.52f)-.684f*v+.058f*sn(3.54f*t-3.6f*v))
                +.045f*sn(2.31f*t-3.1f*v+phase)*(.34f+rest)
                +kick*(.176f*sn(4.62f*t-7.8f*v+phase*.43f)+.145f*(1-v))
                +rest*(.175f-.04f*id)*cs(.92f*t+phase*.42f)
                -.28f*recovery*(.54f+.87f*v);
            if(j){front+=sn(ang)*ruler;descent+=cs(ang)*ruler;}
            float perspective=1-front/distance;
            float anchor=id==0?a:(id==1?0:b);
            float spread=perspective*(.495f+.505f*open
                +rest*.043f*sn(t*2.3f+phase-v*4.4f)*v+.023f*rest*kick);
            float width=w*spread;
            float sweep=(.407f*kick*sn(t*2.39f-3.6f*v+id*.74f-1.3f)
                +.194f*rest*sn(1.88f*t-3.66f*v+phase)
                +.056f*sn(t*2.4f-4*v+phase)*(.26f+rest)
                -.167f*recovery+.140f*kick)*v;
            float x0=anchor*perspective+(a-anchor)*spread+sweep;
            float amp=2.f*sqrt(pos(1-spread/1.047f))*(1.f+.141f*(1-spread));
            float arch=S(0,1,v);
            float ph=arch*((.55f+1.15f*rest)*sn(1.64f*t-3.85f*v+phase)+phase*.35f)
               +v*flutter*sn(t*4.09f-3.1f*v+phase)*2.5f;
            // Integrate the tangent field across the weft. Each half-turn at
            // the head crosses the rail, giving a fixed point for a brass ring.
            float xx=0,zz=0,zmean=0;
            for(int i=0;i<=nx;i++){
                float u=(i-.5f)/nx;
                float shared=.5f+(a+w*u)/4.345f;
                float f=mix(u,shared,.24f*open);
                float pull=sn(f*tau*1.52f+phase+.8f*v);
                float phi=tau*5*u+ph+S(0,.37f,v)*(.46f*pull+.34f*sn(f*tau*2.78f+v*2.62f+phase)+open*tau*(5*(shared-u)+2*(1-id)))
                   +v*kick*.71f*cs(u*9+phase+v*4.14f-t*3.23f);
                float beta=amp*(cs(phi)+.15f*sn(phi*2.0f)*v)
                   +v*(.061f+.172f*rest)*pull
                   +v*.08f*sn(18.73f*f+phase+4.21f*v-3.09f*t);
                if(i){xx+=cs(beta)*span;zz+=sn(beta)*span;}
                shape[idx(i,j)]={xx,0,zz};
                zmean+=zz;
            }
            zmean/=(nx+1);
            for(int i=0;i<=nx;i++){
                V &p=shape[idx(i,j)];
                float u=float(i)/nx;
                float ul=frac(u*10);
                float flutterZ=flutter*v*v*(.134f*sn(7.5f*u+phase-5.26f*t+4.1f*v)
                             +.076f*sn(2.6f*u+phase+7.21f*t-10.8f*v));
                float lower=v*v*(.054f+.108f*kick)*sn(7*mix(u,.5f+(a+w*u)/4.345f,.45f*open)+phase+1.4f*t-2.3f*v);
                p.z=front+(p.z-zmean)+flutterZ+lower;
                p.x=x0+width*p.x/xx;
                // Tension lifts the lower corners. The travelling loss of
                // projected height comes from the two transverse displacements.
                float yy=.038f*sn(pi*ul)*sn(pi*ul);
                if(j){
                    V prev=shape[idx(i,j-1)];
                    float slope=(sq(p.x-prev.x)+sq(p.z-prev.z))/sq(ruler);
                    yy=prev.y+ruler*sqrt(max(.052f,1.f-slope));
                }
                float vertical=mix(yy,descent,.017f+.047f*open);
                p.y=vertical;
            }
        }
        // The margin can move as a whole, but it cannot shear into a row of
        // independent strips. A few short neighbour passes carry lateral tension.
        vector<V> temp(shape);
        for(int pass=0;pass<8;pass++){
            for(int j=1;j<=ny;j++)for(int i=0;i<=nx;i++){
                int h=idx(i,j);
                float y=.25f*(shape[idx(i-2,j)].y+shape[idx(i-1,j)].y
                              +shape[idx(i+1,j)].y+shape[idx(i+2,j)].y);
                temp[h].y=mix(shape[h].y,y,.47f*S(0,.17f,float(j)/ny));
            }
            shape.swap(temp);
        }
        for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++){
            V &p=shape[idx(i,j)];float v=float(j)/ny,u=float(i)/nx;
            p.y-=sqrise(v,u,offset);
        }
        // Project both families of inextensible yarns on to their cut lengths.
        // Resolve one warp and then one weft at a time, keeping the header
        // fixed. Flexible binding can pull neighbouring strips into soft folds.
        for(int pass=0;pass<5;pass++){
            for(int i=0;i<=nx;i++){
                V adj;
                for(int j=1;j<=ny;j++){
                    int h=idx(i,j),prev=idx(i,j-1);
                    V d=shape[h]-shape[prev];
                    adj+=(unit(d)*ruler-d)*.42f;
                    temp[h]=shape[h]+adj;
                }
            }
            for(int j=1;j<=ny;j++){
                V sum,diff;
                for(int i=1;i<=nx;i++){
                    int h=idx(i,j);
                    V d=temp[h]-temp[h-1];
                    diff+=(unit(d)*span-d)*(.52f*S(0,.18f,float(j)/ny));
                    sum+=diff;
                    shape[h]=temp[h]+diff;
                }
                shape[idx(0,j)]=temp[idx(0,j)];
                sum=sum/(nx+1);
                for(int i=0;i<=nx;i++)shape[idx(i,j)]-=sum;
            }
        }
        for(auto &p:shape){
            p={k*p.x,eyeY+k*(top-eyeY-p.y),z+k*p.z};
        }
        normals();
    }
    void normals(){
        for(int j=0;j<=ny;j++)for(int i=0;i<=nx;i++)
            norm[idx(i,j)]=unit(cross(shape[idx(i+1,j)]-shape[idx(i-1,j)],
                shape[idx(i,j-1)]-shape[idx(i,j+1)]));
    }
    // At the crest the shared air column imposes the same curvature on
    // corresponding portions of the three cuts. The outer edges remain free.
    // Work in metres before projection, including along the depth axis.
    void entrain(const Bundle &main){
        float drive=.899f*window(2.12f,2.84f,3.73f,4.39f,t);
        if(drive<=0||id==1)return;
        V origin{0,eyeY,distance};
        for(int j=1;j<=ny;j++)for(int i=0;i<=nx;i++){
            float x=a+w*i/nx;
            if(abs(x)>=main.b)continue;
            float y=drop*j/ny;
            V together=origin+(main.sample(main.shape,x,y)-origin)*(k/main.k);
            float blend=drive*S(0,.685f,y)*S(main.b,1.20f,abs(x));
            V &v=shape[idx(i,j)];
            v=mix(v,together,blend);
        }
        normals();
    }
    float sqrise(float v,float u,float phase){
        float st=1-window(.77f,2.74f,3.64f,5.71f,t);
        return (.008f+st*.125f)*v*v*(sn(u*8+phase-t*2.54f)+.61f*sn(u*2.31f+phase+t*2.65f));
    }
    V sample(const vector<V>& f,float x,float down)const{
        float fx=clamp((x-a)/w,0.f,1.f)*nx,fy=sat(down/drop)*ny;
        int i=int(fx),j=int(fy);
        return mix(mix(f[idx(i,j)],f[idx(i+1,j)],fx-i),mix(f[idx(i,j+1)],f[idx(i+1,j+1)],fx-i),fy-j);
    }
    V map(float x,float down,float height=0) const{
        return sample(shape,x,down)+sample(norm,x,down)*(height*k);
    }
    void hem(V x,V y,V d,V c,bool outer){
        if(s.control)return;
        float L=len(y-x),width=outer?.034f:.0178f;
        int count=max(3,int(54*L+.5f));
        auto at=[&](float u,float v,float r){
            V uv=mix(x,y,u)+d*(width*v);
            return map(uv.x,uv.y,r);
        };
        // Each cut edge is turned in, with a rounded ridge, binding and stitches.
        s.grid(count,4,GAUZE,[&](float f,float h){
            float radius=.002f+(.007f+.002f*sn(f*L*56))*sn(pi*h);
            return Point(at(f,h,radius),c*.84f,(outer?80.f:60.f)+f*L,h);
        });
        s.tube(count,4,SEAM,c*.72f,[&](float f){return at(f,.96f,.003f);},
                outer?.0046f:.0029f);
        if(outer){
            s.tube(count,5,SEAM,c*.67f,[&](float f){return at(f,.00f,.0048f);},.0054f);
        }
    }
    void patch(Piece r,int j){
        auto [x0,x1,y0,y1,c]=r;
        float l=x1-x0,h=y1-y0;
        int nu=max(4,int(l*51+.5)),nv=max(4,int(h*40+.5));
        float bow=.035f*randpm(j,13);
        s.grid(nu,nv,GAUZE,[&](float u,float v){
            float x=mix(x0,x1,u),y=mix(y0,y1,v);
            float puff=sn(u*pi)*sn(v*pi)*(bow+.009f*sn(12*u+5*v-2.3f*t));
            return Point(map(x,y,puff),c,l*u+noise(j)*6,v*h+noise(j,2)*6);
        });
        hem({x0,y0},{x0,y1},X,c,x0==a);
        hem({x1,y0},{x1,y1},-X,c,x1==b);
        hem({x0,y0},{x1,y0},Y,c,y0==0);
        hem({x0,y1},{x1,y1},-Y,c,y1==drop);
    }
    void block(){
        // Three complementary cuts. Horizontal changes echo long hems, but the
        // individual scrap seams normally disagree. The small square is formed
        // only when safflower, quince and coral arrive in register.
        float l=-.635f,r=.635f,hl=1.005f,lo=2.255f,m=-2.08f,n=2.08f;
        vector<Piece> scraps;
        if(id==0)scraps={
          {a,-3.17f,0,.68f,cloud},{-3.17f,-2.55f,0,.68f,chalk},
          {-2.55f,m,0,.68f,apricot},{a,m,.68f,1.69f,grey},
          {a,-3.17f,1.69f,lo,celadon},{-3.17f,m,1.69f,lo,bone},
          {a,-2.55f,lo,2.97f,chalk},{a,-2.55f,2.97f,drop,slate},
          {-2.55f,m,lo,drop,jade},
          {m,l,0,.68f,chalk},{m,l,.68f,hl,pale},
          {m,-1.70f,hl,lo,blush},{-1.70f,l,hl,lo,bone},
          {m,l,lo,drop,cloud},
          {l,r,0,hl,chalk},{l,r,hl,lo,quince},{l,r,lo,drop,bone}
        };
        else if(id==1)scraps={
          {a,l,0,hl,bone},{a,-1.7f,hl,lo,rose},{-1.7f,l,hl,1.69f,cloud},
          {-1.7f,l,1.69f,lo,shell},{a,l,lo,2.79f,celadon},{a,l,2.79f,drop,indigo},
          {l,r,0,hl,cloud},{l,r,hl,lo,madder},{l,r,lo,2.79f,chalk},{l,r,2.79f,drop,grey},
          {r,1.49f,0,.46f,saffron},{1.49f,b,0,.46f,shell},
          {r,b,.46f,hl,bone},{r,b,hl,lo,chalk},{r,b,lo,2.79f,pale},{r,b,2.79f,drop,slate}
        };
        else scraps={
          {a,r,0,hl,bone},{a,r,hl,lo,blush},{a,r,lo,drop,cloud},
          {r,n,0,hl,chalk},{r,1.49f,hl,lo,bone},{1.49f,n,hl,lo,celadon},
          {r,1.49f,lo,drop,shell},{1.49f,n,lo,drop,chalk},
          {n,3.17f,0,hl,pale},{3.17f,b,0,.46f,indigo},{3.17f,b,.46f,hl,grey},
          {n,b,hl,1.49f,cloud},{n,b,1.49f,lo,saffron},
          {n,2.54f,lo,2.79f,rose},{n,2.54f,2.79f,drop,bone},
          {2.54f,b,lo,drop,blush}
        };
        int j=55*id;
        for(Piece p:scraps)patch(p,++j);
        // Oxidised bronze with small polished end caps and two fine suspension wires.
        V left={a*k-.115f,eyeY+k*(top-eyeY)+.099f,z},right={b*k+.115f,left.y,z};
        s.stick(left,right,.014f,brass,METAL,10);
        for(V p:{left,right}){
            s.egg(p,{.032f,.032f,.032f},brass,METAL,10,8);
            s.stick(p,p+Y*2.35f,.0058f,brass,METAL,5);
        }
        for(int i=0;i<=10;i++){
            float x=mix(a,b,i*.1f);
            V tip=map(x,0),axis={tip.x,left.y,z};
            s.tube(15,5,METAL,brass,[&](float u){return axis+V(0,.033f*cs(tau*u),.027f*sn(tau*u));},.0052f,X);
            V stop=axis-Y*.036f;
            s.beam(stop,tip-Y*.047f,.014f,.004f,rgb(0xd2ad7c),CLOTH,X);
            s.egg(tip+Z*.008f-Y*.019f,{.012f,.011f,.008f},brass,METAL,8,4);
        }
    }
};
constexpr V brassHi=rgb(0xffd496), basalt=rgb(0x525e5c), ash=rgb(0xc1aa90), beam=rgb(0x66442e);
constexpr float side=4.555f, back=-4.48f,near=7.71f;
constexpr V sun={-.491f,.372f,-.789f};
void pavilion(Stage &s){
    // The reflecting pool is bounded by a short dressed lip in darker stone,
    // a dry copper reveal, and return walls in hand cast plaster.
    auto cube=[&](V low,V high,V c,Material m){
        s.box((low+high)*.5f,(high-low)*.5f,c,m);
    };
    for(float edge:{-1.f,1.f}){
        auto rect=[&](float a,float b,float c,float d,float e,float f,V col,Material mat){
            cube({a*edge,c,e},{b*edge,d,f},col,mat);
        };
        rect(side+.04f,9,0,.122f,back-3.0f,near+.12f,basalt,SHADE);
        for(int i=0;i<10;i++){
            float f=back+i*1.27f;
            rect(side,side+.33f,0,.144f,f+.004f,f+1.266f,basalt*(1+.058f*randpm(i,3)),RIB);
            rect(side+.355f,5.62f,.113f,.132f,f+.004f,f+1.266f,ash*(1+.038f*randpm(i,123)),SHADE);
            rect(side+.332f,side+.350f,.116f,.13f,f+.001f,f+1.268f,brass,METAL);
        }
        // Slatted returns frame the brighter aperture of the loggia.
        rect(5.39f,6.1f,.132f,7.2f,-6.25f,near,edge>0?rgb(0xc7b595):rgb(0x987e68),WALL);
        for(int j=0;j<15;j++){
            float f=-5.3f+j*.196f;
            rect(5.21f,5.40f,.129f,5.25f,f,f+.069f,beam,WOOD);
        }
        for(float f:{-4.91f,-2.29f,2.68f,5.1f}){
            rect(5.03f,5.41f,.133f,5.18f,f,f+.19f,beam,WOOD);
            rect(5.022f,5.416f,.131f,.195f,f-.012f,f+.197f,brass,METAL);
        }
        rect(4.92f,5.42f,4.72f,5.64f,-7.3f,7.3f,beam,WOOD);
    }
    cube({-side-.05f,0,back-4.18f},{side+.05f,.122f,back-.016f},basalt,SHADE);
    for(int i=0;i<9;i++){
        float x=-side+i*2*side/9,dx=2*side/9;
        cube({x+.003f,0,back-.34f},{x+dx-.003f,.144f,back},basalt*(1+randpm(i)*.047f),RIB);
        cube({x+.003f,.117f,back-3},{x+dx-.003f,.134f,back-.36f},ash,SHADE);
    }
    cube({-side,.119f,back-.36f},{side,.13f,back-.347f},brass,METAL);
    // A simple deep eave and dark shadows to set off the fine suspensions.
    cube({-8,5.55f,-7},{8,5.71f,7.3f},beam,WOOD);
    for(int i=0;i<10;i++){
        float f=-6.62f+i*1.48f;
        cube({-6,5.18f,f},{6,5.55f,f+.217f},beam,WOOD);
    }
}
void mirror(Stage &s){
    // The pool plane is perfectly level. Reflect actual world geometry before
    // projection. Below the clipping lip only the reflected view is visible.
    int vn=s.verts.size(),tn=s.tri.size();
    vector<int> remap(vn,-1);
    auto map=[&](int i){
        if(remap[i]<0){
            Vertex a=s.verts[i];a.p.y*=-1;a.n.y*=-1;
            remap[i]=s.verts.size();s.verts.push_back(a);
        }
        return remap[i];
    };
    for(int i=0;i<tn;i++){
        auto [a,b,c,m]=s.tri[i];
        V p=s.verts[a].p,q=s.verts[b].p,r=s.verts[c].p;
        if(min({p.y,q.y,r.y})>2.56f)continue;
        s.tri.push_back({map(a),map(b),map(c),m});
    }
}
float hill(float x,int i){
    x+=i*7.981f;
    float n=.88f*tex(x*4.3f,i*.27f);
    float a=.53f;
    for(int j=0;j<6;j++){
        n+=a*tex(x*(8<<j),i*3+2.71f,27+j);a*=.519f;
    }
    return n;
}
V sky(V dir){
    // View-dependent horizon behind the open bay. Damp mountain haze at dawn.
    float h=dir.y,x=dir.x;
    float sunX=-.19f,sunH=.121f;
    float d=sq(x-sunX)+sq(h-sunH);
    float flare=expf(-d*16);
    V col=mix(V(283,243,189),V(116,184,201),S(.017f,.283f,h));
    col+=V(63,53,31)*flare+V(111,82,43)*expf(-d*136)
      +V(298,222,125)*S(.00021f,.000173f,d);
    if(h<.23f){
        for(int i=0;i<4;i++){
            float ridge=.055f-.035f*i+(.038f-.003f*i)*hill(x,i)+.093f*abs(x)
                 +.013f*sn(13*x+1.7f*i);
            if(ridge>h-.004f){
                V mountain=mix(V(223,231,219),V(119,150,154),i/3.f);
                mountain+=V(41,28,16)*S(ridge-.006f,ridge-.056f,h)+V(51,41,29)*flare;
                col=mix(col,mountain,S(ridge+.001f,ridge-.001f,h)*(.65f+.09f*i));
            }
        }
    }
    return col;
}
Surface real(Surface p){
    if(p.mat==DUST)return p;
    else if(p.p.y<-.0002f){p.p.y*=-1;p.n.y*=-1;p.view.y*=-1;}
    return p;
}
V opaque(Surface r){
    auto [p,n,c,v,u,w,m,lightgain]=real(r);
    if(m==DUST)return sky(-v);
    float key=pos(dot(n,sun));
    float rim=pos(1-dot(n,v));
    if(m==SEAM){
        return c*lightgain*(.635f+.146f*key)+V(22,16,9)*power4(rim);
    }
    if(m==CLOTH)return c*.76f+V(57,46,21)*key;
    if(m==METAL){
        V q=refl(-v,n);
        float d=dot(q,sun);
        float strip=S(.80f,.95f,abs(q.z))+.56f*S(.57f,.84f,q.y);
        return c*(.23f+.25f*key+.91f*strip)+brassHi*(1.83f*power16(pos(d))+.28f*power4(rim));
    }
    // Thin slats cast progressively softer stripes on stone.
    float opening=S(-5.42f,-4.49f,p.z)+.35f;
    float pen=S(-.24f,.37f,cs(19*(p.x-.65f*p.z)+1.7f));
    float light=S(.038f,.14f,abs(p.x)-4.08f)*S(1.22f,-2.84f,p.z)
       *(.18f+.82f*pen);
    if(m==WALL){
        float grain=tex(p.z*2,p.y*3)*.031f+tex(p.z*57,p.y*53)*.061f;
        float diagonal=S(.24f,.034f,p.z-1.15f*p.y+1.44f)*S(-6.4f,-4.6f,p.z);
        float stripe=S(.012f,.19f,abs(saw((p.z-.99f*p.y)*1.87f)));
        return c*(V(.45f,.43f,.436f)+V(1.21f,.94f,.63f)*(diagonal*(.53f+.47f*stripe)*key)*lightgain+white*grain);
    }
    if(m==WOOD){
        float grain=.18f*tex(p.x*44+p.z*56,p.y*.87f)+.07f*tex(p.x*149+p.z*116,p.y*3.5f);
        float sunFacing=pos(-n.z+.2f*n.x+.12f);
        float strip=S(5.45f,5.24f,abs(p.x));
        return c*(.31f+.23f*key+.73f*grain)
              +V(116,66,31)*(strip*sunFacing*S(2.61f,-3.3f,p.z))*lightgain
              +V(36,22,16)*power4(rim)*opening +V(27,16,11)*S(-2.1f,-5.3f,p.z);
    }
    float grain=.136f*tex(p.x*80+p.y*29,p.z*69+p.y*77)
              +.063f*tex(p.x*13+p.y*8,p.z*17);
    float lit=S(-4.58f,-4.86f,p.z);
    float lip=S(.101f,.142f,p.y);
    return c*(V(.32f,.36f,.39f)*(1.f+.44f*lip)+white*grain
      +V(1.08f,.83f,.53f)*(lit+light)*key*lightgain)+V(43,33,21)*power4(rim)*lip;
}
V layer(Surface r,V behind){
    auto [p,n,c,v,u,w,m,lightgain]=real(r);
    bool ridge=u>40,selvedge=u>79;
    float facing=sat(dot(n,v)),tilt=1-facing;
    float side=dot(n,sun);
    float warp=.043f*tex(u*127,w*2)+.021f*tex(u*32,w*1.61f);
    float weft=.045f*tex(u*3,w*141)+.015f*tex(u*1.75f,w*47);
    float slub=warp+weft;
    if(ridge){
        float stitch=S(.38f,.18f,abs(saw(u*15.57f)))*S(.186f,.047f,abs(w-.59f));
        float roll=sn(w*pi);
        V transmitted=behind*mix(white,c/255,.41f);
        V margin=mix(transmitted,c*(.64f+.10f*roll),.53f+.16f*tilt);
        return mix(margin*(1+.58f*slub+.09f*roll),yarn,.67f*stitch)*mix(white,lightgain,.55f);
    }
    // Light changes path length under a bend. A second translucent patch
    // filters the light already coloured by the first one. Warp and weft are
    // fixed to material space, including through the reflected image.
    float sunward=pos(-side);
    float grazing=power4(tilt);
    float glaze=.497f+.305f*tilt;
    V through=behind*mix(white,c/255,glaze);
    V fill=c*(V(.606f,.629f,.647f)+V(.47f,.379f,.28f)*sunward)
          +V(48,37,21)*grazing*(.3f+sunward);
    float alpha=.29f+.34f*tilt;
    float soft=.895f+.157f*sunward+.036f*n.y;
    return mix(through,fill*lightgain,alpha)*(soft+slub-.084f*tilt);
}
V bilinear(const vector<V>& raw,int w,int h,float x,float y){
    x=clamp(x,0.f,w-1.001f);y=clamp(y,0.f,h-1.001f);
    int i=int(x)+w*int(y);
    return mix(mix(raw[i],raw[i+1],frac(x)),mix(raw[i+w],raw[i+w+1],frac(x)),frac(y));
}
// Light-space optical depth. The far cloth filters the sun which then
// falls on the next sheet, on the plaster and on the bottom of the basin.
struct Lantern {
    static constexpr int W=600,H=352;
    vector<V> field;
    Lantern():field(W*H,white){}
    V project(V p)const{
        return {(p.x-p.z*sun.x/sun.z)*46+300,(p.y-p.z*sun.y/sun.z)*46+79};
    }
    V lookup(V p)const{
        V a=project(p);
        if(a.x<0||a.y<0||a.x>W-1||a.y>H-1)return white;
        return bilinear(field,W,H,a.x,a.y);
    }
    void apply(Stage&s,int lo,int hi){
        for(int n=lo;n<hi;n++){
            auto &v=s.verts[n];v.sunlight=lookup(v.p);
        }
    }
    void cast(Stage&s,int lo,int hi){
        for(int n=lo;n<hi;n++){
            auto [i,j,k,m]=s.tri[n];
            if(m!=GAUZE)continue;
            auto &a=s.verts[i];
            V p=project(a.p),q=project(s.verts[j].p),r=project(s.verts[k].p);
            V e=q-p,f=r-p;
            float d=e.x*f.y-e.y*f.x;
            if(abs(d)<1e-7f)continue;
            int x0=max(0,int(min({p.x,q.x,r.x})+.5f)),x1=min(W,int(max({p.x,q.x,r.x})+.5f));
            int y0=max(0,int(min({p.y,q.y,r.y})+.5f)),y1=min(H,int(max({p.y,q.y,r.y})+.5f));
            V transmission=mix(white,a.c/255.f,a.u>40?.61f:.43f)*(a.u>40?.71f:.91f);
            for(int y=y0;y<y1;y++)for(int x=x0;x<x1;x++){
                float u=((x+.5f-p.x)*f.y-(y+.5f-p.y)*f.x)/d;
                float v=(-(x+.5f-p.x)*e.y+(y+.5f-p.y)*e.x)/d;
                if(u>=0&&v>=0&&u+v<1){
                    field[y*W+x]=field[y*W+x]*transmission;
                }
            }
        }
        vector<V> scratch(W*H);
        for(int pass=0;pass<3;pass++){
            for(int j=0;j<H;j++)for(int i=0;i<W;i++){
                int k=i+j*W;
                scratch[k]=(field[k]+field[j*W+max(0,i-2)]+field[j*W+min(W-1,i+2)])*(1.f/3);
            }
            for(int j=0;j<H;j++)for(int i=0;i<W;i++){
                int k=i+j*W;
                field[k]=(scratch[k]+scratch[max(0,j-2)*W+i]+scratch[min(H-1,j+2)*W+i])*(1.f/3);
            }
        }
    }
};
void pool(Stage &s, const Lantern &light){
    // Find the ray actually hitting the water, use its angle for Fresnel and
    // its floor intersection for the grout. No arbitrary horizontal image flip.
    auto raw=s.color;
    auto &f=s.cam.f;
    float t=s.t/24,px=s.w/1024.f;
    for(int y=int(s.h*.52f);y<s.h;y++)for(int x=0;x<s.w;x++){
        int i=y*s.w+x;
        V d=f.x*(((x+.5f)*s.ss-s.cam.w2)/s.cam.lens)
             +f.y*((s.cam.h2-(y+.5f)*s.ss)/s.cam.lens)-f.z;
        if(d.y>-.01f)continue;
        float distance=-f.p.y/d.y;
        V p=f.p+d*distance;
        if(abs(p.x)>=side||p.z<=back||p.z>=near||s.z[i]*distance>1.01f)continue;
        float t1=.31f*t;
        float ripple=tex(p.x*3,p.z*13+t1)+.41f*sn(p.z*117+2.7f*sn(p.x*2.4f)+1.4f*t);
        float rim=min(side-abs(p.x),p.z-back);
        float wave=(.43f+.58f*S(.86f,.03f,rim))*(.52f+.48f*S(-1,7,p.z));
        V reflect=bilinear(raw,s.w,s.h,x+.3f*px*ripple,y+wave*ripple*px);
        float inc=abs(unit(d).y);
        float fresnel=.032f+.968f*power4(1-inc);
        V floor=p+d*.235f;
        float joint=min(abs(saw(floor.x/.837f)),abs(saw(floor.z/.933f)));
        float grain=tex(floor.x*12,floor.z*12);
        V stone=V(23,58,65)*(1+.08f*grain-.29f*S(.014f,.001f,joint))*light.lookup(floor);
        float shade=.55f+.45f*S(0,.25f,rim);
        s.color[i]=mix(stone*shade,reflect*V(.83f,.931f,.937f),fresnel+.10f);
    }
}
void run(Stage&s){
    float t=s.t/24.f;
    float pass=S(-.42f,2.93f,t);
    float release=S(3.62f,6.88f,t);
    V focus{.013f*(1-pass)+.032f*release,eyeY+.12f*(1-pass)+.026f*release,0};
    V eye{2.18f*(1-pass)-.71f*release,eyeY+.39f*(1-pass)+.25f*release,distance+.32f*(1-pass)+.47f*release};
    s.cam=View(s.W,s.H,eye,focus,1.165f+.022f*pass);
    Lantern light;
    Bundle main(s,1);
    for(int j=2;j>=0;j--){
        int begin=s.verts.size(),from=s.tri.size();
        if(j==1)main.block();
        else{Bundle b(s,j);b.entrain(main);b.block();}
        light.apply(s,begin,s.verts.size());
        light.cast(s,from,s.tri.size());
    }
    int frame=s.verts.size();
    pavilion(s);
    light.apply(s,frame,s.verts.size());
    mirror(s);
    s.develop([&](Surface p,int x,int y){
        if(p.mat==DUST && p.view.y>.001f){
            V ground=eye-p.view*(eye.y/p.view.y);
            if(abs(ground.x)<side && ground.z>back && ground.z<near)p.view.y*=-1;
        }
        return opaque(p);
    });
    s.layers([&](Surface p,V behind){return layer(p,behind);});
    pool(s,light);
    // Stray daylight in the lens around the sun. Preserve a dark toe in
    // the oak and in the far water. It is a pool, not a second light box.
    auto glow=s.color;
    for(auto &p:glow)p*=sat((luma(p)-183)/102.f);
    glow=s.blur(glow,max(2,int(32.f*s.w/1024)));
    for(int i=0;i<s.w*s.h;i++){
        V &c=s.color[i];
        float toe=S(113,4,luma(c));
        c+=glow[i]*V(.104f,.071f,.031f)+V(-4,1,5)*toe;
    }
    s.finish(len(eye-focus),4.8f,.065f,.105f,1.98f,.019f);
}
}
int main(int argc,char** argv){
    if(argc!=5)return 64;
    int w=atoi(argv[1]),h=atoi(argv[2]),from=atoi(argv[3]),count=atoi(argv[4]);
    if(w<=0||h<=0||from<0||count<1||count+from>144)return 65;
    for(int i=from;i<from+count;i++){
        // Symmetric shutter samples keep the stitched selvedges from
        // scintillating when their speed peaks. One render thread throughout.
        float exposure=.16f+.24f*(g(i,39,19)+g(i,117,16));
        int taps=(i>=21&&i<=56)||(i>=100&&i<=133)?3:2;
        if(getenv("AIR_PROOF"))taps=1;
        vector<V> sum(w*h);
        for(int sample=0;sample<taps;sample++){
            float frame=i+((sample+.5f)/taps-.5f)*exposure;
            Stage s(w,h,2,frame,'c');
            air::run(s);
            for(int j=0;j<w*h;j++)sum[j]+=s.color[j]/float(taps);
            if(sample==taps-1){s.color.swap(sum);s.emit();}
        }
    }
    return 0;
}
