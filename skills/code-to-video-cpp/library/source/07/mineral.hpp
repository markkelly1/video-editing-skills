// Radiograph of the final diaphragm of rock. A signed sum over the entry
// and exit surfaces of the closed fracture cells measures the thickness
// between the eye and the first opaque part of the cutter at each sample.
namespace mineral {
enum M{Space,Recess,Inner,Outer,Teeth,Hub,Amber,Plate,Beacon,Steel,Marker,Stone};
struct Time{
    float t,face,spin,stress,shake;
    Time(float t):t(t){
        face=-.995f+1.75f*t+2.75f*s(.293f,.839f,t)+.37f*t*t;
        spin=tau*(.512f*t+1.137f*t*t-.279f*s(.696f,1,t));
        stress=pulse(t,.31f,.175f)+pulse(t,.461f,.089f)*.538f;
        shake=pulse(t,.411f,.117f)*sinf(124*t);
    }
};
V radial(float a){return Y*cosf(a)+Z*sinf(a);}
void collar(Scene &sc,V pos,float outer,float inner,float length,int m,int k=68){
    for(int i=0;i<k;i++){
        V d=radial(tau*i/k),e=radial(tau*(i+1)/k),off=X*length;
        V a=pos+d*outer,b=pos+e*outer,c=pos+e*inner,f=pos+d*inner;
        sc.quad(a,b,c,f,m);sc.quad(f-off,c-off,b-off,a-off,m);
        sc.quad(a,a-off,b-off,b,m);sc.quad(f,c,c-off,f-off,m);
    }
}
void drive(Scene& sc,Time q){
    // Fixed liner rings run to the left. An advancing shield carries
    // the drive through the diaphragm, exposing its hydraulic rams.
    V head(q.face,0,0);
    for(int i=0;i<12;i++){
        V c(-.65f-i*.684f,0,0);
        collar(sc,c,2.784f,2.521f,.64f,Recess,60);
        collar(sc,c+X*.014f,2.811f,2.477f,.059f,Inner,60);
    }
    // The last lining segment and its unlit throat stay in the rock.
    collar(sc,{-0.572f,0,0},3.137f,2.809f,.488f,Recess,76);
    collar(sc,{-0.54f,0,0},2.905f,2.811f,.109f,Steel,76);
    sc.cyl(head-X*8.6f,head-X*.672f,1.112,Inner,48);
    for(int i=0;i<8;i++){
        V c=head-X*(1.301f+i*.769f);
        collar(sc,c,1.647f,1.099f,.42f,Plate,48);
        collar(sc,c,1.773f,1.203f,.074f,Steel,48);
    }
    for(int i=0;i<24;i++){
        float a=tau*i/24;
        V d=radial(a),t=radial(a+pi*.5f);
        V a0=head-X*.817f+d*2.04f;
        float travel=.372f*sinf(3.54f*q.spin+i*.699f);
        sc.cyl(a0,a0-X*(1.85f+travel),.117f,Steel,14);
        sc.cyl(a0-X*(1.75f+travel),a0-X*4.86f,.159f,i%3?Plate:Amber,14);
        for(float j:{0.f,.2f,.47f})sc.cyl(a0-X*(1.743f+travel+j),a0-X*(1.827f+travel+j),.192f,Outer,14);
        sc.block(a0-X*.361f,d*.563f,t*.354f,X*.551f,Inner);
        if(i%3==0){
            // Return lines flex as the rams extend.
            auto hose=[&](float u,int side){
                float bow=sin(pi*u);
                return a0-X*(.77f+u*2.31f)+t*(side*.119f-.29f*bow)+d*(.106f+(.276f+.087f*travel)*bow);
            };
            for(int j=0;j<17;j++)for(int side:{-1,1})sc.cyl(hose(j/17.f,side),hose((j+1)/17.f,side),.037f,side>0?Steel:Marker,8);
        }
        for(float k:{-.166f,.166f}){
            V mount=head+d*2.21f+t*k;
            sc.cyl(mount-X*1.29f,mount-X*4.8f,.029f,i%2?Hub:Steel,9);
        }
    }
    for(float x:{1.56f,3.78f,4.96f}){
        collar(sc,head-X*x,2.38f,1.58f,.21f,Inner,64);
        collar(sc,head-X*(x-.018f),2.428f,2.271f,.053f,Steel,64);
        collar(sc,head-X*(x+.218f),2.436f,2.194f,.082f,Amber,64);
    }
    sc.cyl(head-X*1.189f,head-X*.691f,2.431f,Recess,72);
    collar(sc,head-X*.753f,2.633f,2.188f,.374f,Plate,84);
    collar(sc,head-X*.819f,2.716f,2.221f,.088f,Amber,84);
    collar(sc,head-X*.598f,2.668f,2.205f,.141f,Steel,84);
    // A rotating annulus actually surrounds open spoil slots. The discrete
    // cutters roll on tangential faces at increasing speed towards the rim.
    collar(sc,head-X*.231f,2.754f,2.173f,.369f,Outer,84);
    collar(sc,head-X*.189f,2.773f,2.573f,.057f,Hub,84);
    collar(sc,head-X*.174f,2.561f,2.508f,.063f,Amber,84);
    collar(sc,head-X*.207f,2.263f,2.154f,.061f,Steel,84);
    collar(sc,head-X*.302f,1.614f,1.423f,.158f,Inner,64);
    collar(sc,head-X*.256f,1.616f,1.531f,.066f,Amber,64);
    for(int i=0;i<48;i++){
        float a=q.spin+tau*i/48;
        V d=radial(a),v=radial(a+pi*.5f);
        V center=head+d*2.699f-X*.309f;
        sc.block(center,d*.193f,v*.121f,X*.409f,i%3?Steel:Amber);
        sc.cyl(head+d*2.383f-X*.241f,head+d*2.383f-X*.137f,.077f,Recess,8,true);
        sc.cyl(head+d*2.383f-X*.178f,head+d*2.383f-X*.101f,.042f,Hub,6,true);
        for(float j:{0.f,.067f})sc.cyl(head+radial(a+j)*2.664f-X*.22f,head+radial(a+j)*2.664f-X*.148f,.033f,Steel,7,true);
    }
    for(int i=0;i<7;i++){
        float a=q.spin+tau*i/7;
        V d=radial(a),v=radial(a+pi*.5f);
        auto pt=[&](float r,float offset){return head+d*r+v*(offset+.123f*r);};
        sc.beam(pt(.376f,0)-X*.317f,pt(2.517f,0)-X*.317f,.49,.435,i==0?Marker:Plate,X);
        sc.beam(pt(.518f,.217f)-X*.206f,pt(2.469f,.217f)-X*.206f,.119,.439,i==0?Marker:Hub,X);
        sc.beam(pt(.547f,-.238f)-X*.222f,pt(2.442f,-.238f)-X*.222f,.054,.313,Amber,X);
        for(int j=0;j<4;j++){
            float radius=.808f+j*.449f+.028f*(i%3);
            V center=pt(radius,-.035f)-X*.034f;
            sc.block(center-X*.115f,X*.293f,d*.345f,v*.382f,Recess);
            sc.cyl(center-d*.128f,center+d*.128f,.183f,Teeth,21);
            for(int k:{-1,1}){
                sc.tube(center+d*(k*.11f),center+d*(k*.15f),.196f,.112f,Steel,18);
                sc.block(center+d*(k*.176f),X*.227f,d*.052f,v*.316f,Hub);
                sc.cyl(center+d*(k*.177f)+X*.104f,center+d*(k*.177f)+X*.149f,.042f,Steel,8,true);
            }
            sc.cyl(center-d*.026f,center+d*.026f,.221f,Hub,22,true);
            for(int k=0;k<10;k++){
                float r=tau*k/10-q.spin*radius/.198f;
                V axis=v*sinf(r)+X*cosf(r);
                sc.block(center+axis*.215f,d*.049f,axis*.061f,cross(axis,d)*.068f,Amber);
            }
        }
        V spur=pt(2.312f,.059f);
        sc.beam(spur-X*.178f,spur+X*.032f,.176f,.214f,Teeth);
        sc.cyl(spur+X*.015f,spur+X*.044f,.057f,Beacon,8,true);
        if(i==0){
            for(float j:{-.13f,0.f,.13f}){
                V e=head+radial(a+j+.118f)*2.584f;
                sc.block(e-X*.118f,radial(a+j+.118f)*.162f,radial(a+j+.118f+pi*.5f)*.176f,X*.156f,Marker);
            }
        }
    }
    sc.cyl(head-X*.721f,head+X*.014f,.717f,Inner,48);
    sc.cyl(head+X*.011f,head+X*.061f,.653f,Hub,36,true);
    sc.cyl(head+X*.061f,head+X*.089f,.536f,Recess,36,true);
    sc.tube(head+X*.09f,head+X*.259f,.446f,.307f,Amber,14,true);
    sc.cyl(head+X*.261f,head+X*.29f,.297f,Inner,14,true);
    for(int i=0;i<14;i++){
        V d=radial(q.spin+tau*i/14);
        sc.cyl(head+d*.595f+X*.059f,head+d*.595f+X*.093f,.046f,Steel,7,true);
        if(i%2)sc.tube(head+d*.166f+X*.28f,head+d*.181f+X*.467f,.091f,.034f,Teeth,7,true);
    }
}
struct Cluster{
    int id;
    V offset;
    V axis;
    float angle;
    float radius,dyed;
    V back(V p)const{return rot(p-offset,axis,-angle);}
};
struct Mineral{
    Scene mesh;
    vector<Cluster> bodies;
    int add(V offset,float hue,V axis=Y,float angle=0,float radius=1){
        int i=(int)bodies.size();
        bodies.push_back({i,offset,axis,angle,radius,hue});
        return i+1;
    }
    void tri(V a,V b,V c,V inside,int m){
        if(dot(cross(b-a,c-a),inside-a)>0)swap(b,c);
        mesh.tri(a,b,c,m);
    }
    void quad(V a,V b,V c,V d,V inside,int m){
        tri(a,b,c,inside,m);tri(a,c,d,inside,m);
    }
    void point(V a,V b,float radius,float phase,float dye){
        V n=unit(b-a),cross1=perp(n),cross2=cross(n,cross1),c=mix(a,b,.5f);
        int m=add(c,dye,Y,0,radius);

        auto pt=[&](int i,float u){
            float angle=phase+tau*i/6;
            V v=cross1*cosf(angle)+cross2*sinf(angle);
            return mix(a,b,u)+v*(radius*(1-.334f*u));
        };
        for(int i=0;i<6;i++){
            auto a0=pt(i,0),a1=pt(i+1,0),b0=pt(i,.731f),b1=pt(i+1,.731f);
            quad(a0,a1,b1,b0,c,m);tri(a,a0,a1,c,m);tri(b,b0,b1,c,m);
        }
    }
};
struct Piece{V p;vector<V> poly;float radius;};
vector<Piece> pieces(){
    // Intersections of half-planes give a face-to-face Voronoi partition,
    // deliberately denser in the pilot area than out in the unbroken seam.
    vector<V> seeds;
    Random r{983775};
    for(int i=0;i<392;i++){
        float a=r.f()*tau;
        float radius=i<178?2.938f*sqrtf(r.f()):r.range(2.96f,10.4f);
        seeds.push_back(radial(a)*radius);
    }
    vector<Piece> cells;
    for(auto c:seeds){
        vector<V> poly{{0,-13,-13},{0,13,-13},{0,13,13},{0,-13,13}},clip;
        for(auto p:seeds){
            V normal=p-c;
            if(len2(normal)<1e-6f)continue;
            V mid=(p+c)*.5f;
            clip.clear();
            for(int i=0;i<(int)poly.size();i++){
                V a=poly[i],b=poly[(i+1)%poly.size()];
                float la=dot(a-mid,normal),lb=dot(b-mid,normal);
                if(la<0)clip.push_back(a);
                if((la<0)!=(lb<0))clip.push_back(mix(a,b,la/(la-lb)));
            }
            swap(poly,clip);
        }
        if(poly.size()<3)continue;
        float radius=.001f;
        for(V a:poly)radius=max(radius,len(a-c));
        cells.push_back({c,poly,radius});
    }
    return cells;
}
void strata(Mineral& scene,Time q){
    static const auto cells=pieces();
    for(int i=0;i<(int)cells.size();i++){
        auto &cell=cells[i];Random r{unsigned(6954+i*43)};
        float R=len(cell.p);
        bool cut=R<2.952f;
        float hit=.166f+.249f*powf(R/2.946f,1.196f)+r.u()*.021f;
        float dt=cut?max(0.f,(q.t-hit)*6):0;
        float slip=s(.03f,.21f,dt);
        float depth=clampf(cell.radius*.977f,.227f,.695f);
        V toward=unit(cell.p),side=cross(X,toward);
        V axis=unit(V(r.u(),r.u(),r.u()));
        float angle=dt*r.range(-3.98f,4.43f);
        V p=cell.p-X*.211f;
        float dx=r.range(1.23f,4.83f);
        float radialSpeed=r.range(.89f,3.719f);
        float sideways=r.range(-1.041f,2.413f);
        float velY=r.range(.037f,2.342f);
        float dye=r.f();
        if(dt>0){
            p+=X*((.567f+dx)*(1-expf(-dt*.872f)))+(toward*radialSpeed+side*sideways)*(1-expf(-dt*1.246f));
            p+=Y*(velY*dt-4.91f*dt*dt);
            float floor=-4.19f+depth*.739f;
            if(p.y<floor){
                float l=0,h=dt,arc=toward.y*radialSpeed+side.y*sideways;
                for(int j=0;j<14;j++){
                    float u=(l+h)*.5f;
                    float y=cell.p.y+arc*(1-expf(-u*1.246f))+velY*u-4.91f*u*u;
                    if(y>floor)l=u;else h=u;
                }
                float bounce=dt-h,dy=9.82f*h-velY-1.246f*arc*expf(-h*1.246f);
                p.y=floor+max(0.f,.312f*dy*bounce-4.91f*bounce*bounce);
                angle*=(h+.36f*(1-expf(-bounce/.36f)))/dt;
            }
        }
        if(R>7.4f)p-=X*.066f;
        int m=scene.add(p,dye,axis,angle,cell.radius);
        float span=.993f-slip*.061f;
        auto pt=[&](V k,int side){
            V a=(k-cell.p)*span;
            float shelf=.136f*noise(k*2.11f)+.082f*noise(k*5.88f);
            a.x=shelf+side*(.853f*depth+.105f);
            return p+rot(a,axis,angle);
        };
        V c=p+rot(X,axis,angle)*(depth+.176f);
        V b=p-rot(X,axis,angle)*(depth+.069f);
        for(int j=0;j<(int)cell.poly.size();j++){
            auto a=cell.poly[j],d=cell.poly[(j+1)%cell.poly.size()];
            V l=pt(a,-1),r=pt(d,-1),u=pt(a,1),v=pt(d,1);
            scene.tri(c,u,v,p,m);
            scene.tri(b,r,l,p,m);
            scene.quad(u,l,r,v,p,m);
        }
        if(dt>0&&dt<2.21f){
            for(int j=0;j<4;j++){
                V direction=unit(V(r.f(),r.u(),r.u()));
                float speed=r.range(2,6.8f),spin=r.range(-8,8);
                V v=cell.p+direction*(speed*(1-expf(-dt*1.433f)))+Y*(2.15f*dt-4.912f*dt*dt);
                float radius=r.range(.021f,.108f);
                V axis=unit(V(r.u(),r.u(),r.u()));
                float tint=r.f();
                if(v.y<-4.11f||v.z>5.632f)continue;
                int mat=scene.add(v,tint,axis,spin*dt,radius);
                V a=v+rot(Y,axis,spin*dt)*(radius*1.453f),b=v+rot(X,axis,spin*dt)*radius;
                V c=v+rot(Z,axis,spin*dt)*radius,f=v+rot(V(-.823,-.756,-1.24),axis,spin*dt)*radius;
                scene.tri(a,b,c,v,mat);scene.tri(b,c,f,v,mat);scene.tri(c,f,a,v,mat);scene.tri(f,a,b,v,mat);
            }
        }
    }
}
void gallery(Scene& sc){
    auto pt=[](float x,float a){
        V dir=radial(a),p=dir*4.732f+X*x;
        float h=.28f*noise(p*.752f)+.142f*noise(p*2.58f)+.083f*noise(p*6.151f);
        return p+dir*h;
    };
    for(int i=0;i<55;i++)for(int j=0;j<66;j++){
        float x=-.79f+i*.363f,a=pi*.703f+j*.074f;
        sc.quad(pt(x,a),pt(x+.363f,a),pt(x+.363f,a+.074f),pt(x,a+.074f),Stone);
    }
}
void geode(Mineral& m){
    Random r{7432};
    for(int i=0;i<246;i++){
        float angle=r.f()*tau;
        V d=radial(angle),t=radial(angle+pi*.5f);
        float R=r.range(4.99f,5.621f);
        float x=r.range(.08f,10.198f);
        if(d.z>.23f&&fabsf(d.y)<.783f)continue;
        V a=d*R+X*x;
        float h=r.range(1.22f,3.11f);
        V b=a+unit(-d+X*r.u()*.647f+t*r.u()*.36f)*h;
        V z(0,b.y,b.z);
        if(len(z)<2.97f&&x<4.62f)b=unit(z)*3.01f+X*b.x;
        float rho=r.range(.115f,.393f),phase=r.f()*tau,hue=r.f();
        m.point(a,b,rho,phase,hue);
        if(r.f()>.47f){
            V n=unit(b-a);
            m.point(a+t*(rho*.79f),a+n*h*.66f+t*(rho*1.7f),rho*.61f,phase*1.316f,hue+.024f);
        }
    }
    for(int i=0;i<39;i++){
        float a=r.f()*tau;
        V d=radial(a);
        if(d.z>.37f&&fabsf(d.y)<.811f)continue;
        V root=d*r.range(3.487f,4.64f);
        m.point(root,root+unit(X+d*.364f+radial(a+pi*.5f)*r.u()*.641f)*r.range(.978f,2.27f),r.range(.23f,.523f),r.f()*tau,r.f());
    }
}
}
namespace mineral {
float cutline(const Screen& film,int x,int y,float z,V n){
    if(x<3||x>film.w-4||y<3||y>film.h-4)return 0;
    float depth=0,turn=0;
    int i=y*film.w+x;
    int r=min(3,max(1,film.w/891));
    for(int a:{-r,r,-r*film.w,r*film.w}){
        auto q=film.px[i+a];
        depth=max(depth,fabsf(q.z-z));
        turn=max(turn,1-fabsf(dot(unit(q.n),n)));
    }
    return max(s(.073f,.274f,depth/(z*z)),s(.113f,.6f,turn));
}
V driveColor(const Screen& film,int x,int y,Time q){
    auto pixel=film.px[y*film.w+x];
    if(!pixel.mat)return V(.001,.002,.009);
    auto p=film.at(x,y),n=unit(pixel.n);
    auto toward=unit(film.cam.eye-p);
    if(dot(n,toward)<0)n=-n;
    float rim=powf(1-clampf(dot(n,toward)),2);
    float light=clampf(.29f+dot(n,unit(V(.57f,.861f,-.069f)))*.71f);
    float oc=(1-.81f*film.occ(x,y,.137f,pixel.z));
    if(pixel.mat==Stone){
        float depth=noise.fb(p*2.99f);
        float strata=noise(V(p.y*13.46f+p.z*4.71f+depth*1.2f,p.z*1.143f,p.x*.552f));
        float relief=clampf(.671f*depth+.58f*n.y+strata*.26f+.34f);
        float rind=s(.079f,.021f,fracdist(p.y*1.773f+p.z*.319f+p.x*.096f+depth*.247f));
        return V(.009,.076,.118)*(.14f+relief*1.037f+.198f*rind)*oc+V(.008,.003,.014);
    }
    float line=cutline(film,x,y,pixel.z,n);
    float ground=s(-3.38f,-.53f,p.y);
    V color(.762,.149,.033);
    float highlight=.21f;
    switch(pixel.mat){
        case Recess:color=V(.042,.018,.027);highlight=.024f;break;
        case Inner:color=V(.182,.046,.019);highlight=.158f;break;
        case Outer:color=V(.673,.127,.017);highlight=.362f;break;
        case Teeth:color=V(.878,.473,.207);highlight=.748f;break;
        case Hub:color=V(2.06,.696,.097);highlight=.918f;break;
        case Amber:color=V(1.21,.287,.042);highlight=.863f;break;
        case Plate:color=V(.387,.077,.018);highlight=.327f;break;
        case Beacon:color=V(3.56,2.41,.95);highlight=1.91f;break;
        case Steel:color=V(.674,.493,.269);highlight=.854f;break;
        case Marker:color=V(1.31,.013,.024);highlight=.278f;break;
    }
    V local=p-X*q.face;
    if(local.x>-.682f)local=rot(local,X,-q.spin);
    float scar=noise(local*7.25f);
    float strength=.093f+.821f*light+.198f*rim+.103f*scar;
    float reflect=dot(refl(-toward,n),unit(V(.317,.784,.183)));
    V lit=color*strength*oc;
    if(control)return lit;
    lit+=V(1.19,.721,.358)*highlight*(.526f*line+.743f*rim+1.44f*pulse(reflect,.958f,.038f));
    lit+=V(.061,.177,.263)*sq(clampf(.39f+n.y*.72f))*.275f;
    if(pixel.mat==Hub||pixel.mat==Steel||pixel.mat==Teeth){
        lit+=V(1.38,.94,.533)*sq(clampf(dot(n,unit(V(.67,.73,.323)))))*.367f;
    }
    return lit*(.693f+.307f*ground)*(.783f+.21f*q.stress);
}
V polarize(float phase){
    V a(.006,.029,.211),b(.014,.834,.776),c(.837,.061,.311),d(.187,.061,.743);
    phase=fract(phase);
    if(phase<.25f)return mix(a,b,ease(phase*4));
    if(phase<.5f)return mix(b,d,ease((phase-.25f)*4));
    if(phase<.75f)return mix(d,c,ease((phase-.5f)*4));
    return mix(c,a,ease((phase-.75f)*4));
}
V reveal(const Screen& gem,const Screen& steel,const Mineral& m,Time q,int x,int y){
    int i=y*gem.w+x;
    auto pixel=gem.px[i];
    auto foreground=steel.px[i];
    V rear=driveColor(steel,x,y,q);
    V ray=gem.cam.ray(x+.5f,y+.5f);
    if(!foreground.mat){
        V dir=unit(ray);
        float depth=noise.fb(dir*4.524f);
        rear=V(.002,.011,.027)*(.65f+depth*.586f);
    }
    if(!pixel.mat||pixel.z<foreground.z)return rear;
    auto p=gem.at(x,y);
    auto n=unit(pixel.n),dir=unit(ray);
    if(dot(n,dir)>0)n=-n;
    auto &body=m.bodies[pixel.mat-1];
    V local=body.back(p);
    float thickness=max(.001f,gem.density[i]*len(ray));
    float edge=cutline(gem,x,y,pixel.z,n);
    float radius=sqrtf(p.y*p.y+p.z*p.z);
    float normal=clampf(-dot(n,dir));
    float grazing=sq(1-normal);
    float glint=dot(refl(dir,n),unit(V(.455f,.86f,-.18f)));
    float crack=noise.fb(local*V(3.978f,3.221f,2.811f));
    float stratum=local.y+.77f*local.x-.538f*local.z+.077f*crack;
    float level=noise(V(stratum*16.59f,body.dyed*25,3.273f));
    if(control){
        return V(.073,.331,.372)*(.241f+.433f*clampf(n.y+.127f)+.381f*normal+.121f*crack+.162f*level)+V(.071,.128,.175)*grazing;
    }
    float stress=q.stress*s(4.471f,2.39f,radius)*s(1.88f,.395f,p.x);
    float halo=pulse(p.x,q.face,.976f)*s(5.044f,2.76f,radius);
    float orbit=atan2f(p.z,p.y);
    float stressLobe=.453f+.547f*sq(cosf((orbit-q.spin)*3.5f));
    float phase=.041f+.041f*body.dyed+.044f*stratum+.03f*crack+.014f*level;
    phase+=thickness*(.099f+.063f*body.dyed)+stress*(.463f*stressLobe+.336f*radius);
    phase+=.023f*noise(p*V(1.45f,.33f,1.39f));
    V tone=polarize(phase);

    float chip=s(.147f,.034f,body.radius);
    // Only the front crystal face contributes a contour. At the advancing
    // wheel its buried seams and bevels need a different extinction from
    // the exposed splinters. Compute the pressure footprint on the metal,
    // so that it follows the cutters rather than the parallax of the cave.
    float pressurePath=0,buried=0;
    if(foreground.mat&&foreground.mat!=Stone){
        V metal=steel.at(x,y);
        float r=sqrtf(sq(metal.y)+sq(metal.z));
        float face=s(-1.38f,-.57f,metal.x-q.face);
        float touch=s(-.853f,-.535f,q.face)*s(.53f,.05f,q.face);
        float joined=s(1.38f,.52f,p.x)*(1.f-chip);
        pressurePath=face*joined*touch*s(2.94f,1.84f,r);
        buried=s(1.13f,2.69f,r)*joined*s(-.46f,-.878f,q.face);
        // Preserve the bright stress front just outside the pilot.
        edge*=expf(-2.74f*pressurePath*thickness);
    }
    float alpha=expf(-thickness*(foreground.mat?1.859f:1.62f)*
                     (1.f+1.31f*buried-.47f*pressurePath));
    bool compact=p.x<.786f&&radius>3.f;
    if(compact)alpha*=.76f;
    float lit=clampf(.371f+.241f*n.y+.14f*n.x+.139f*level+.121f*crack);
    float shore=s(2.18f,4.51f,radius);
    float reaction=clampf(stress*(.843f+.513f*stressLobe));
    V surface=tone*(.037f+.37f*(1-alpha)+.18f*grazing)*lit;
    float pressure=s(.147f,.025f,fracdist(phase*2.71f))*reaction;
    surface+=V(.119f,.324f,.527f)*pressure*.364f;
    float cut=s(.064f,.027f,fracdist(stratum*6.31f+.73f*crack));
    surface+=V(.011f,.107f,.131f)*cut*clampf(.429f+normal*.173f);
    surface*=.54f+.447f*reaction;
    surface+=V(.022,.272,.297)*(.033f+grazing*.469f+sq(pulse(glint,.968f,.021f)));
    surface+=tone*(edge*.331f+reaction*.337f+chip*.37f);
    surface+=V(.227,.841,.967)*edge*(.039f+.191f*grazing+.44f*reaction+chip*.4f);
    surface+=V(.36,.719,.91)*(.15f+.671f*stress)*pulse(glint,.97f,.025f);
    surface*=1.046f-.49f*shore;
    V light=rear*V(alpha*.994f,alpha*.91f,alpha*.787f);
    if(foreground.mat&&foreground.mat!=Stone)surface*=.677f+.42f*chip;
    if(foreground.mat==Stone)surface*=.843f;
    surface+=V(.376,.623,.937)*(.167f+.38f*stress)*powf(grazing,2.24f);
    if(compact)surface*=.737f;
    float echo=s(.253f,.68f,q.t)*pulse(radius,3.41f,.71f)*s(2.03f,.136f,fabsf(p.x));
    surface+=V(.018,.102,.102)*echo*(.42f+normal*.23f+grazing*.22f);
    surface+=V(.413,.124,.031)*halo*(.073f+edge*.377f+grazing*.192f)*(1-s(.22f,.814f,normal));
    if(p.x>1.491f&&body.radius>.124f){
        float transmission=.143f+.357f*chip+.43f*edge;
        surface+=V(.058,.253,.451)*transmission*sq(max(0.f,n.z));
        float root=s(3.33f,4.579f,radius);
        surface=mix(surface,rear+V(.017f,.139f,.174f)*(.162f+.376f*grazing),.528f*root);
    }
    // Reduce broad reflected haze along compressed paths while keeping the
    // blue and magenta halo and the free chips at their original strength.
    surface*=1.f-.576f*pressurePath;
    return light+surface;
}
void render(Image& target,float t){
    Time q(t);
    int k=2,w=target.w*k,h=target.h*k;
    Scene machine;
    drive(machine,q);gallery(machine);
    Mineral wall;
    strata(wall,q);geode(wall);
    V eye(8.893f-.751f*t,1.103f-2.202f*t,5.341f+4.277f*t);
    V focus(-.142f+2.27f*s(.213f,.966f,t),-.016f+.164f*t,0);
    focus+=V(.041f,.036f,-.026f)*q.shake;
    Camera lens(w,h,eye,focus,36.61f+2.19f*t,rad(-4.97f+7.186f*t+q.shake*.651f));
    Screen steel(w,h,lens,true),gem(w,h,lens);
    steel.raster(machine);
    gem.stopping=&steel;
    gem.raster<false,true>(wall.mesh);
    for(int y=0;y<h;y++)for(int x=0;x<w;x++)gem.col[y*w+x]=reveal(gem,steel,wall,q,x,y);
    target.down(gem.col,k);
    Image glow=target;
    for(auto& v:glow.c)v=maxv(0,v-V(.374f));
    glow.blur(max(1,target.w/165),2);
    Image pool=glow;
    pool.blur(max(1,target.w/37),3);
    for(int y=0;y<target.h;y++)for(int x=0;x<target.w;x++){
        float u=(x+.5f)/target.w-.5f,v=(y+.5f)/target.h-.5f;
        V c=target(x,y);
        if(!control)c+=glow(x,y)*.256f+pool(x,y)*.281f;
        c*=1.133f*(1-.941f*u*u-.79f*v*v);
        float grain=rr((unsigned)(q.t*143+.5f)*2341539+y*target.w+x)*.0127f;
        V film(1-expf(-c.x),1-expf(-c.y),1-expf(-c.z));
        target(x,y)=sqrtv(maxv(0,film))+V(grain);
    }
}
}
