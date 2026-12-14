#pragma once
namespace lens {
struct Triangle {V a,u,v,c,n;int material;};
struct Node {
    V lo=xyz(1e9f),hi=xyz(-1e9f);
    int first=0,last=0,child=0;
    bool hit(V o,V inv,float far)const{
        V A=(lo-o)*inv,B=(hi-o)*inv;
        V p=vmin(A,B),q=vmax(A,B);
        return max(p.x,max(p.y,max(.0f,p.z)))<=min(far,min(q.x,min(q.y,q.z)));
    }
};
struct Telescope {
    vector<Triangle> mesh;
    vector<Node> cells;
    float t;
    V origin;
    Telescope(float tm):t(tm){
        float u=tm*2-1;
        float z=33.f+2.6f*u;
        origin=V(z*(.37f*u+.164f*cub(u)),z*(.056f*u+.007f*sinf(u*5)),z);
        build();
        cells.resize(1);split(0,0,int(mesh.size()));
    }
    V world(V a)const{
        V p=rx(a,-.26f+.117f*sinf(t*5));
        p=ry(p,.15f+.435f*sinf(t*5.83f-1.12f));
        return origin+rz(p,-.494f+t*1.075f);
    }
    void tri(V a,V b,V c,V paint,int material=0){
        a=world(a);b=world(b);c=world(c);
        V n=unit(cross(b-a,c-a));
        if(n.z>0)n=-n;
        mesh.push_back({a,b-a,c-a,paint,n,material});
    }
    void quad(V a,V b,V c,V d,V paint,int m=0){tri(a,b,c,paint,m);tri(c,d,a,paint,m);}
    void spar(V a,V b,float width,V col){
        V u=unit(b-a);
        V x=unit(cross(u,fabsf(u.y)<.9f?V(0,1,0):V(1,0,0)))*width;
        V y=cross(u,x);
        for(int i=0;i<4;i++){
            quad(a+x+y,b+x+y,b+x-y,a+x-y,col);
            V q=x;x=y;y=-q;
        }
    }
    void split(int id,int first,int end){
        Node n;
        for(int i=first;i<end;i++){
            const auto& tri=mesh[i];
            V b=tri.a+tri.u,c=tri.a+tri.v;
            n.lo=vmin(n.lo,vmin(tri.a,vmin(b,c)));
            n.hi=vmax(n.hi,vmax(tri.a,vmax(b,c)));
        }
        n.hi+=xyz(.0001f);n.lo-=xyz(.0001f);
        n.first=first;n.last=end;
        if(end-first<=5){cells[id]=n;return;}
        V d=n.hi-n.lo,axis=d.x>d.y?(d.x>d.z?V(1,0,0):V(0,0,1)):(d.y>d.z?V(0,1,0):V(0,0,1));
        int mid=(first+end)>>1;
        auto key=[&](const Triangle& f){return dot(f.a*3+f.u+f.v,axis);};
        nth_element(mesh.begin()+first,mesh.begin()+mid,mesh.begin()+end,[&](const auto& a,const auto& b){return key(a)<key(b);});
        n.child=cells.size();cells.resize(n.child+2);
        cells[id]=n;split(n.child,first,mid);split(n.child+1,mid,end);
    }
    int trace(V o,V d)const{
        V inv(1.f/(d.x+1.e-12f),1.f/(d.y+1.e-12f),1);
        float far=1.e8f;
        if(!cells[0].hit(o,inv,far))return -1;
        int id=-1,stack[48],N=1;
        stack[0]=0;
        while(N){
            const auto& b=cells[stack[--N]];
            if(!b.hit(o,inv,far))continue;
            if(b.child){stack[N++]=b.child;stack[N++]=b.child+1;continue;}
            for(int i=b.first;i<b.last;i++){
                const auto& face=mesh[i];
                V p=cross(d,face.v);
                float det=dot(face.u,p);
                if(fabsf(det)<1.e-12f)continue;
                V ds=o-face.a;
                float u=dot(ds,p)/det;
                if(u<0||u>1)continue;
                V q=cross(ds,face.u);
                float v=dot(q,d)/det;
                if(v<0||v+u>1)continue;
                float z=dot(q,face.v)/det;
                if(z<=.0f||z>=far)continue;
                far=z;id=i;
            }
        }
        return id;
    }
    static constexpr V dark{.011,.043,.094},copper{.62,.31,.112},vellum{.746,.719,.59};
    void build();
};
void Telescope::build(){
    V brass(.892,.519,.161),pearl(.81,.827,.789),iron(.185,.243,.291),silk(.936,.761,.495);
    auto cylinder=[&](V a,V b,float radius,V paint,int n=32){
        V axis=unit(b-a);
        V ix=unit(cross(axis,fabsf(axis.y)<.84f?V(0,1,0):V(1,0,0))),iy=cross(axis,ix);
        auto circle=[&](int j){float th=tau*j/n;return radius*(ix*cosf(th)+iy*sinf(th));};
        for(int j=0;j<n;j++){
            V x=circle(j),y=circle(j+1);
            quad(a+x,b+x,b+y,a+y,paint);
            tri(a,a+x,a+y,paint);tri(b,b+x,b+y,paint*.83f);
        }
    };
    auto box=[&](V p,V x,V y,V z,V paint){
        V a=p+x+y+z,b=p-x+y+z,c=p-x-y+z,d=p+x-y+z;
        V e=a-2*z,f=b-2*z,g=c-2*z,h=d-2*z;
        quad(a,b,c,d,paint);quad(e,f,g,h,paint);
        quad(a,b,f,e,paint);quad(b,c,g,f,paint);
        quad(c,d,h,g,paint);quad(d,a,e,h,paint);
    };
    // Insulated body, forward optical bench, aft reaction wheel pack.
    cylinder({0,0,-1.41f},{0,0,2.24f},1.78f,pearl,48);
    cylinder({0,0,-1.62f},{0,0,-.62f},2.54f,dark,48);
    cylinder({0,0,.41f},{0,0,.97f},1.94f,iron);
    cylinder({0,0,2.16f},{0,0,3.49f},1.28f,brass);
    cylinder({0,0,3.41f},{0,0,3.79f},.82f,dark);
    for(int i=0;i<11;i++){
        float z=-.61f+.28f*i;
        float r=i<2?2.02f:i%3==0?1.84f:1.79f;
        cylinder({0,0,z},{0,0,z+.063f},r,i!=3?iron:brass);
    }
    for(int j=0;j<12;j++){
        float a=tau*j/12;
        V x(cosf(a),sinf(a),0),y(-sinf(a),cosf(a),0);
        box(x*1.73f+V(0,0,1.52f),x*.22f,y*.32f,{0,0,.43f},j%3?pearl:brass);
        box(x*1.96f+V(0,0,1.52f),x*.03f,y*.24f,{0,0,.31f},iron);
        for(int i=0;i<4;i++)spar(x*1.999f+y*.28f+V(0,0,1.31f+.15f*i),
                                 x*1.999f-y*.28f+V(0,0,1.31f+.15f*i),.019f,pearl);
    }
    // Eighteen facets and a central aperture. Each has its own optical normal
    // and a dark bevel where the gilded mirrors meet their carrier.
    for(int q=-2;q<=2;q++)for(int s=-2;s<=2;s++){
        if(abs(q+s)>2||(q==0&&s==0))continue;
        float x=.825f*q,y=.95263f*(s+.5f*q);
        float z=-1.77f-.096f*(x*x+y*y);
        V p(x,y,z);
        float h=rand01((q+2)*5+s+2);
        // Retain the two rings of facets through alignment. The darker
        // bronze segment is a fixed landmark on the outer tier.
        bool bronze=q==2&&s==-1,burnished=q==1&&s==0;
        V plating=mix(V(.472,.173,.039),V(1.073,.729,.194),h);
        if(bronze)plating=V(.359,.104,.024);
        if(burnished)plating=V(1.164,.811,.317);
        auto corner=[&](int i,float r){
            float a=tau*i/6;
            float dx=r*cosf(a),dy=r*sinf(a);
            return p+V(dx,dy,-.192f*(dx*x+dy*y));
        };
        for(int i=0;i<6;i++){
            V A=corner(i,.519f),B=corner(i+1,.519f),C=corner(i+1,.548f),D=corner(i,.548f);
            tri(p,A,B,plating,bronze?3:burnished?4:1);quad(A,B,C,D,dark);
            V a=A+V(0,0,.61f),b=B+V(0,0,.61f);
            quad(A,B,b,a,iron);
            spar(corner(i,.512f),corner(i+1,.512f),.018f,bronze?copper:silk);
        }
    }
    cylinder({0,0,-2.01f},{0,0,-1.56f},.47f,dark,24);
    cylinder({0,0,-4.64f},{0,0,-4.13f},.43f,dark,24);
    cylinder({0,0,-4.66f},{0,0,-4.51f},.46f,brass,24);
    cylinder({0,0,-4.69f},{0,0,-4.65f},.31f,iron,24);
    for(int i=0;i<3;i++){
        float a=tau*(i+.25f)/3;
        V x(cosf(a),sinf(a),0),y(-sinf(a),cosf(a),0);
        for(float u:{-1.f,1.f})spar(x*2.43f+y*(u*.146f)+V(0,0,-2.13f),x*.37f+V(0,0,-4.36f),.046f,dark);
        cylinder(x*2.42f+V(0,0,-1.89f),x*2.42f+V(0,0,-2.38f),.148f,pearl,12);
    }
    // Folding photovoltaic wings. The edge of each moving leaf is the
    // next hinge, so no aperture opens between panels in the deployed pose.
    for(float side:{-1.f,1.f}){
        V center(side*2.97f,0,.62f);
        V arm(side*1.71f,0,.62f);
        cylinder(arm,center,.22f,iron,12);
        cylinder(center-V(side*.41f,0,0),center,.291f,brass,12);
        for(float y:{-1.f,1.f}){
            spar(arm+V(0,y*.36f,0),center+V(0,y*1.65f,0),.051f,iron);
            spar(arm-V(0,0,.18f),center+V(0,y*1.39f,0),.035f,brass);
        }
        float phase=side*.24f+.36f*sinf(t*3.66f-1.24f);
        V lateral=rx(V(0,1,0),phase);
        for(int p=0;p<3;p++){
            float fold=(.06f+.58f*step(.425f,.04f,t))*step(.95f,.68f,t)*(p%2?1:-1);
            V along=rx(V(side*cosf(fold),0,sinf(fold)),phase);
            V outward=unit(cross(along,lateral))*-side;
            float size=p==2?1.62f:1.76f;
            auto pt=[&](float x,float y,float h=0){return center+along*x+lateral*y+outward*h;};
            box(pt(size/2,0),along*(size*.5f),lateral*1.913f,outward*.049f,dark);
            for(float sign:{-1.f,1.f}){
                spar(pt(.01f,sign*1.91f,.06f),pt(size,sign*1.91f,.06f),.033f,pearl);
                spar(pt(.041f,sign*1.61f,-.07f),pt(size,.12f*sign,-.07f),.036f,iron);
            }
            for(int ix=0;ix<6;ix++)for(int iy=0;iy<13;iy++){
                float x=.03f+ix*(size-.06f)/6,y=-1.84f+iy*.283f;
                float x1=x+(size-.06f)/6-.026f,y1=y+.255f;
                float q=rand01(ix+iy*6+p*871);
                V cell=mix(V(.013,.081,.167),V(.064,.261,.482),q);
                quad(pt(x,y,.054f),pt(x1,y,.054f),pt(x1,y1,.054f),pt(x,y1,.054f),cell,2);
            }
            for(int n=0;n<=3;n++){
                float y=mix(-1.903f,1.903f,n/3.f);
                spar(pt(0,y,.078f),pt(size,y,.078f),.019f,n==1||n==2?copper:pearl);
            }
            cylinder(pt(.01f,-1.82f,.01f),pt(.01f,1.82f,.01f),.081f,brass,8);
            center=pt(size+.049f,0,0);
        }
    }
    // Acquisition dish, telemetry masts, antenna feed and radiator flags.
    V p(-.32f,3.16f,1.52f),axis=unit(V(.42f,.61f,-.62f)),u=unit(cross(axis,V(0,1,0))),v=cross(u,axis);
    spar(V(0,1.35f,1.f),p,.135f,iron);
    for(int i=0;i<24;i++){
        auto rim=[&](int j,float r){return p+(u*cosf(tau*j/24)+v*sinf(tau*j/24))*r+axis*(.41f*sq(r));};
        for(int k=0;k<5;k++)quad(rim(i,k/5.f),rim(i+1,k/5.f),rim(i+1,(k+1)/5.f),rim(i,(k+1)/5.f),pearl);
        if(i%8==0)spar(rim(i,.92f),p+axis*.92f,.021f,dark);
    }
    cylinder(p+axis*.81f,p+axis*1.08f,.094f,brass,8);
    for(float side:{-1.f,1.f}){
        V a(.56f*side,-1.63f,1.1f),b(1.14f*side,-3.02f,1.5f);
        spar(a,b,.12f,iron);
        box(b,V(.68f,0,0),V(0,.54f,0),V(0,0,.48f),pearl);
        cylinder(b+V(0,-.21f,0),b+V(0,-.89f,0),.318f,copper,16);
        spar(b,b+V(0,-1.88f,0),.029f,dark);
        spar(b+V(.42f,0,.25f),b+V(.42f,-1.59f,.25f),.023f,iron);
    }
}
struct Plate {
    int w,h;
    float t;
    Telescope scope;
    Plate(int w,int h,float t):w(w),h(h),t(t),scope(t){}
    // Sky emulsion. Long, twisted lanes in the source field act as a
    // record of how the same deflected rays pass the edge of the observatory.
    V sky(float x,float y)const{
        float u=x+.075f*t,v=y-.058f*t;
        float g=fBm(2.3f*u,3.86f*v,5);
        float q=fBm(4*u-1.7f*g,6*v+2*g,4);
        float y1=v-.18f*u-.103f-.115f*sinf(u*4.2f+1.5f*v)+.214f*g+.143f*q;
        float y2=v+.197f*u+.302f+.085f*sinf(u*6-v*2)+.151f*q;
        float f=fBm((u+q*.134f)*11,y1*19+3*q,5);
        float turbulence=fBm((u-g*.081f)*35,(v+q*.049f)*46,4);
        float detail=.041f*turbulence+.074f*f;
        y1+=detail;y2-=detail*1.85f;
        float cloud=.57f*expf(-fabsf(y1)*10.4f)+.23f*bell((y1-.046f)/.12f)
                   +.44f*expf(-fabsf(y2)*8)+.26f*bell((y2+.041f)/.093f);
        cloud*=.78f+.88f*f+1.14f*q+.4f*g+.41f*turbulence;
        float density=sat(.028f+.14f*y+cloud+.19f*g+.203f*q+.074f*f);
        V ink=mix(V(.952,.921,.785),V(.486,.724,.764),step(.0f,.38f,density));
        ink=mix(ink,V(.079,.276,.412),step(.31f,.86f,density));
        ink=mix(ink,V(.018,.108,.226),step(.66f,1.11f,density));
        float rich=bell((y1+.024f)*83);
        V toning=V(.131,.064,.013)*(rich*sat(.85f+g)+.33f*bell((y2+.037f)*56));
        return ink+toning;
    }
    V reflected(int id,V direction)const{
        const auto& a=scope.mesh[id];
        V light=unit(V(-.41,.52,-.62)),eye=-unit(direction);
        float k=sat(dot(light,a.n));
        float mirror=sat(dot(unit(light+eye),a.n));
        float glint=powf(mirror,51);
        float edge=sq(1-sat(dot(eye,a.n)));
        V c=a.c*(.52f+.81f*k);
        c+=V(.592,.656,.667)*glint*(.14f+.83f*sat(a.c.z*3));
        c+=V(.66,.49,.246)*edge*.48f;
        if(a.material){
            V bounce=a.n*(2*dot(eye,a.n))-eye;
            float ribbon=dot(bounce,unit(V(.17f,.95f,.31f)));
            if(a.material!=2){
                float sky=.5f+.5f*sinf(5*bounce.x-1.4f*ribbon);
                float gleam=bell((ribbon-.05f)*5);
                float polish=a.material==3?.218f:1.f;
                if(a.material==4)gleam+=.42f*bell((ribbon+.19f)*2.5f);
                c=a.c*(.42f+.75f*sky+.4f*gleam*polish)+V(.91,.724,.44)*(gleam*polish);
            }else{
                float reflection=step(-.52f,.57f,ribbon);
                c=a.c*(.68f+.74f*reflection)+V(.36,.48,.613)*bell((ribbon+.2f)*9);
            }
        }
        return c;
    }
    V sample(float x,float y,float pixel)const{
        constexpr float plane=9;
        float r2=x*x+y*y,r=sqrtf(r2);
        float radius=.129f;
        float opaque=step(radius-pixel*.56f,radius+pixel*.56f,r);
        V disc=V(.001,.021,.062)+V(.02,.081,.127)*expf((min(r,radius)-radius)*44);
        if(!opaque)return disc;
        float factor=control?1:1-.09f/r2;
        V start(x*plane,y*plane,plane),direction(x*factor,y*factor,1);
        V backdrop=sky(direction.x,direction.y);
        V c;
        V inverse=V(1/(direction.x+1e-12f),1/(direction.y+1e-12f),1);
        if(!scope.cells[0].hit(start,inverse,1.e8f))c=backdrop;
        else {
            constexpr V taps[]={{-.375,-.125,0},{.125,-.375,0},{.375,.125,0},{-.125,.375,0}};
            for(V tap:taps){
                float u=x+tap.x*pixel,v=y+tap.y*pixel;
                float f=control?1:1-.09f/(sq(u)+sq(v));
                V ray(u*f,v*f,1);
                int id=scope.trace({u*plane,v*plane,plane},ray);
                c+=id<0?backdrop:reflected(id,ray);
            }
            c*=.25f;
        }
        float depth=max(.0f,r-radius);
        float eccentric=.65f+.35f*sat(.5f+.5f*(x-y)/r);
        c+=V(.824,.446,.074)*(.76f*expf(-depth*104)+.24f*expf(-depth*27))*eccentric;
        c+=V(.45,.389,.228)*bell(depth/pixel*.85f);
        return mix(disc,c,opaque);
    }
    void show(int frame){
        Image im(w,h);
        float u=2*t-1;
        float zoom=1.115f+.099f*bell(u*2.9f);
        float cx=w*.5f-h*(.135f*u-.036f*sinf(pi*u)),cy=h*(.534f+.054f*u);
        float pixel=1/(h*zoom);
        for(int j=0;j<h;j++)for(int i=0;i<w;i++){
            float x=(i+.5f-cx)*pixel,y=(cy-j-.5f)*pixel;
            rotate(x,y,.088f*u);
            im.at(i,j)=sample(x,y,pixel);
        }
        im.bloom(.964f,.41f,.014f,V(1,.83,.55));
        // Radial colour separation occurs at the telescope glass after
        // the achromatic deflection, so it also acts on the control.
        Image emulsion(w,h);
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            float dx=x-cx,dy=y-cy;
            float fringe=.00113f*(.93f+1.25f*(dx*dx+dy*dy)/(h*h));
            V a=im.sample(x-dx*fringe,y-dy*fringe),b=im.sample(x+dx*fringe,y+dy*fringe);
            emulsion.at(x,y)=V(a.x,im.at(x,y).y,b.z);
        }
        swap(im.c,emulsion.c);
        print(im,w,h,[=,this](V c,int i,int j){
            float r2=sq((i-w*.5f)/w)+sq((j-h*.5f)/h);
            float grain=.044f*(rand01(i+j*w+frame*5251u)-.5f);
            return c*(1-.44f*r2)+xyz(grain);
        });
    }
};
void run(int w,int h,int frame){Plate plate(w,h,frame/143.f);plate.show(frame);}
} // lens
