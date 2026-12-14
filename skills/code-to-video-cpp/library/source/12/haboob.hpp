// The shutters. Flat mineral pigments on a sun-struck observatory, with
// the same wind field moving the streamers, eroding edges and bearing dust.
struct Haboob final : Study {
    const V X=V(1,0,0),Y=V(0,1,0),Z=V(0,0,1);
    const V sun=unit(V(.91f,.94f,-.56f)),breeze=unit(V(.87f,0,-.62f));
    const V lime=rgb(0xfff5db),cream=rgb(0xead5ae),white=rgb(0xfffefa);
    const V rust=rgb(0xa3442a),red=rgb(0xff4217),gold=rgb(0xf1a438);
    const V navy=rgb(0x142542),steel=rgb(0x36526c),skyBlue=rgb(0x16619f);
    V center=V(3,0,14),mast=V(-7.1f,11.08f,10.1f);
    float t=0,gust=0,wall=0,lamp=0;
    V markers[3];
    float lamps(V p)const{
        float r2=100;
        for(V pos:markers)r2=min(r2,norm2(p-pos));
        return lamp/(.046f+r2);
    }
    Haboob(int w,int h):Study(w,h){}
    void box(Solid& s,V base,V size,V col){
        s.block(base+Y*(size.y*.5f),X*(size.x*.5f),Y*(size.y*.5f),Z*(size.z*.5f),col);
    }
    void ring(Solid& s,V c,float rad,float w,V color,int n=56){
        V a=c+X*rad;
        for(int i=1;i<=n;++i){
            float u=TAU*i/n;
            V b=c+(X*cos(u)+Z*sin(u))*rad;
            s.stick(a,b,w,w,color,5);a=b;
        }
    }
    void dome(Solid& s,V base,float R,float angle,float close,bool large){
        V F=V(sin(angle),0,-cos(angle)),L=V(cos(angle),0,sin(angle));
        V C=base+Y*(1.04f*R);
        auto drum=[&](float y0,float y1,float radius,V color){
            s.stick(base+Y*(R*y0),base+Y*(R*y1),radius*R,radius*R,color,large?64:30);
        };
        drum(-.59f,.084f,.986f,cream);drum(-.08f,1.032f,.966f,lime);drum(.006f,.133f,.973f,cream);
        drum(.114f,.141f,.979f,skyBlue);drum(.882f,.927f,1.017f,cream);
        drum(.934f,1.03f,.992f,navy);drum(1.016f,1.054f,1.026f,white);
        if(large){
            for(int i=0;i<40;++i){
                float a=TAU*i/40;V outward=X*sin(a)-Z*cos(a),across=X*cos(a)+Z*sin(a);
                V p=base+outward*(R*.964f);
                s.block(p+Y*(.497f*R),across*.045f,Y*(.362f*R),outward*.045f,cream);
                if(i%4==0){
                    V q=p+Y*2.75f;
                    s.block(q,outward*.088f,Y*.46f,across*.34f,steel);
                    s.block(q+outward*.061f,outward*.04f,Y*.376f,across*.263f,navy);
                    for(int j=-2;j<=2;j++)s.block(q+outward*.12f+Y*(.125f*j),outward*.04f,Y*.02f,across*.265f,lime);
                }
                if(i%4==2){
                    V q=p+Y*(R*.941f)+outward*.173f;
                    s.block(q,across*.078f,outward*.164f,Y*.214f,red);
                }
            }
            V entry=base-Z*(.998f*R);
            box(s,entry-Y*.08f,V(2.04f,2.39f,.39f),lime);
            box(s,entry-Z*.21f,V(1.728f,2.31f,.21f),navy);
            for(int k:{-1,1}){
                V u=entry+X*(.406f*k)-Z*.33f;
                box(s,u,V(.77f,2.22f,.13f),skyBlue);
                box(s,u+Y*1.32f-Z*.069f,V(.48f,.59f,.092f),steel);
                box(s,u+Y*1.002f-X*(k*.241f)-Z*.108f,V(.049f,.27f,.051f),gold);
            }
            box(s,entry+Y*2.35f-Z*.47f,V(2.62f,.135f,1.06f),red);
            drum(.798f,.841f,1.105f,cream);
            ring(s,base+Y*(.842f*R),1.085f*R,.064f,navy);
            ring(s,base+Y*(.973f*R),1.085f*R,.041f,steel);
            for(int i=0;i<32;++i){
                V p=base+(X*cos(TAU*i/32)+Z*sin(TAU*i/32))*(1.085f*R);
                s.stick(p+Y*(.836f*R),p+Y*(.979f*R),.028,.028,steel,5);
            }
        }
        // A sphere parameterised by distance from the slit plane. Each
        // shutter is a separate shell running on two radii over the steel.
        auto sphere=[&](float a,float b,float h){
            return C+(L*sin(a)+(F*cos(b)+Y*sin(b))*cos(a))*(R*h);
        };
        int nu=large?21:10,nv=large?41:19;
        float cut=large?.342f:.139f;
        for(float side:{-1.f,1.f}){
            for(int i=0;i<nu;i++)for(int j=0;j<nv;j++){
                float a=side*mix(cut,.5f*PI,i/float(nu)),b=side*mix(cut,.5f*PI,(i+1)/float(nu));
                float c=PI*j/nv,d=PI*(j+1)/nv;
                V col=mix(lime,white,.53f+ni(i,j)*.15f);
                s.face(sphere(a,c,1),sphere(b,c,1),sphere(b,d,1),sphere(a,d,1),col);
            }
            float shift=cut*(1-close);
            for(int j=0;j<nv;++j){
                float c=PI*j/nv,d=PI*(j+1)/nv;
                float edge=side*cut;
                s.face(sphere(edge,c,.91f),sphere(edge,d,.91f),sphere(edge,d,1),sphere(edge,c,1),navy);
                for(int k=0;k<6;++k){
                    float a=side*(shift+cut*k/6.f),b=side*(shift+cut*(k+1)/6.f);
                    V paint=(k==0?red:k==1?cream:lime);
                    s.face(sphere(a,c,1.047f),sphere(a,d,1.047f),sphere(b,d,1.047f),sphere(b,c,1.047f),paint);
                }
                float lip=side*shift;
                s.face(sphere(lip,c,1.004f),sphere(lip,c,1.051f),sphere(lip,d,1.051f),sphere(lip,d,1.004f),navy);
                if(large){
                    // The sunward door carries the raised weather strip.
                    // Render its occluding web in both the shadow and
                    // beauty passes so the blue line travels with the slit.
                    float web=side*(shift+.012f);
                    float tall=side>0?1.085f:1.055f;
                    s.face(sphere(web,c,1.044f),sphere(web,d,1.044f),sphere(web,d,tall),sphere(web,c,tall),navy);
                    s.stick(sphere(web,c,tall),sphere(web,d,tall),.054f,.054f,rust,8);
                    if(side>0 && j%5==1){
                        float catchAngle=shift+.045f;
                        s.stick(sphere(web,c,tall),sphere(catchAngle,c,1.055f),.047f,.047f,gold,7);
                    }
                    for(int k:{2,5}){
                        float a=side*(shift+cut*k/5.f);
                        s.stick(sphere(a,c,1.053f),sphere(a,d,1.053f),.041f,.041f,cream,5);
                    }
                    for(int k=1;k<6;k++){
                        float a=side*(.28f+.186f*k);
                        s.stick(sphere(a,c,1.001f),sphere(a,d,1.001f),.016,.016,cream,4);
                    }
                }
            }
        }
        if(large){
            float retract=ss(.078f,.416f,t);
            float elevation=.348f+.684f*retract;
            V axis=F*cos(elevation)+Y*sin(elevation);
            float reach=R*(1.32f-.71f*retract);
            auto tube=[&](float x,float r){return C+axis*(reach+x)+L*r;};
            s.stick(C-axis*3.15f,C+axis*reach,1.185f,1.05f,red,32);
            for(float q:{-3.85f,-2.01f,-.51f})s.stick(tube(q,0),tube(q+.19f,0),1.189f,1.189f,navy,32);
            s.stick(tube(-.41f,0),tube(.155f,0),1.11f,1.11f,lime,32);
            s.stick(tube(.152f,0),tube(.177f,0),.969f,.969f,navy,32);
            s.stick(tube(.17f,0),tube(.21f,0),.697f,.706f,skyBlue,32);
            s.stick(tube(.208f,0),tube(.241f,0),.516f,.542f,navy,32);
            s.stick(tube(.23f,.41f),tube(.26f,.41f),.086f,.134f,white,12);
            for(float k:{-1.f,1.f})s.stick(tube(-3.71f,k*1.095f),tube(-.36f,k*1.095f),.095,.095,cream,8);
        }
    }
    void annex(Solid& s,V base,float w,float h,float d){
        box(s,base,V(w,h,d),cream);
        box(s,base+Y*(h-.16f),V(w+.36f,.33f,d+.35f),lime);
        box(s,base+Y*(h+.17f),V(w-.45f,.34f,d-.45f),cream);
        for(int i=0;i<4;++i){
            V a=base+X*((i-1.5f)*w*.21f)-Z*(d*.5f);
            box(s,a+Y*(h*.39f),V(w*.147f,.32f*h,.06f),navy);
            box(s,a+Y*(h*.386f),V(w*.17f,.083f,.25f),lime);
            box(s,a+Y*(h*.61f),V(w*.165f,.061f,.31f),lime);
            box(s,a+Y*(h*.732f)-Z*.11f,V(w*.17f,.088f,.64f),lime);
        }
        for(int i=0;i<2;++i){
            V a=base+X*(w*.5f)+Z*((i-.5f)*.46f*d);
            box(s,a,V(.08f,2.21f,1.12f),skyBlue);
            box(s,a+Y*2.26f,V(.48f,.14f,1.26f),red);
        }
        for(float side:{-1.f,1.f}){
            V u=base+Z*(side*d*.46f)+Y*(h+.42f);
            s.stick(u-X*(w*.46f),u+X*(w*.46f),.05,.05,lime);
        }
    }
    void streamer(Solid& s){
        s.stick(mast-Y*8,mast,.105,.066,navy,9);
        for(int i=0;i<8;++i)s.stick(mast-Y*(i*.9f),mast-Y*(i*.9f+.41f),.111,.111,white);
        s.stick(mast,mast+Y*.24f,.131,.11f,red,10);
        float speed=.76f+.24f*gust;
        float time=t*TAU*5;
        auto section=[&](float a,float phase){
            float vol=.48f-.24f*a;
            float swing=sin(a*8-time)*(.24f+.138f*gust)*a;
            V d=unit(breeze+V(.31f,0,.43f));
            V e=unit(cross(Y,d));
            V center=mast+d*(4.31f*a*speed)+e*(swing+.21f*a*sin(16*a-time*1.48f))
                +Y*(a*(-.73f+.65f*gust)+.38f*a*sin(time*.68f-a*6)+.09f*sin(time-a*12));
            return center+e*(vol*cos(phase))+Y*(vol*sin(phase))*(1-.16f*a*sin(a*9+time));
        };
        for(int i=0;i<30;i++)for(int j=0;j<18;j++){
            float a=i/30.f,b=(i+1)/30.f,c=TAU*j/18,d=TAU*(j+1)/18;
            s.face(section(a,c),section(b,c),section(b,d),section(a,d),(i/6)%2?white:red);
            if(!i)s.stick(section(a,c),section(a,d),.035,.035,steel,5);
        }
    }
    float terrainY(float x,float z){
        float dist=max(max(abs(x+.9f)-20.1f,.74f-z),z-29.5f);
        if(dist<0)return -.037f;
        float a=fbm(.17f*x,.18f*z,4),b=fbm(.045f*x,.058f*z,4);
        float y=ss(0,6,dist)*(.19f*a+.48f*b-.32f);
        y-=ss(4,8,dist+a*.83f)*5.95f;
        y+=ss(16,41,dist)*(2.32f*b+a*.51f-1.11f);
        float mesa=ss(.32f,.89f,fbm(.027f*x,.021f*z,4));
        y+=ss(31,59,dist)*(mesa*(9.91f+2.83f*b)+1.6f*a);
        return y;
    }
    void terrain(Solid& s){
        static constexpr int n=248;
        Vertex row[n+1],next[n+1];
        for(int i=0;i<=170;++i){
            float z=-7.4f+i*.431f+.012f*sq(max(0,i-79));
            for(int j=0;j<=n;++j){
                float x=(j-n*.5f)*.57f;
                x+=std::copysign(.022f*sq(max(0.f,abs(x)-18)),x);
                float y=terrainY(x,z);
                float rough=fbm(x*.37f,z*.37f,3);
                V paint=mix(rgb(0xd88344),rgb(0xf0c177),ss(-.85f,.63f,rough));
                if(y>1)paint=mix(rgb(0xad532e),rgb(0xf3a85e),ss(.1f,.46f,frac(y*.284f+rough*.14f)));
                next[j]=s.vertex(V(x,y,z),paint);
                if(i*j>0)s.quad(row[j-1],row[j],next[j],next[j-1]);
            }
            std::copy(next,next+n+1,row);
        }
        RNG g{66214};
        for(int i=0;i<1150;++i){
            float x=g.span(-27,25),z=g.span(-3,49);
            if((abs(x)<14.f&&z>4&&z<23)||z<-2)continue;
            float y=terrainY(x,z),scale=.035f+1.48f*sq(g.r())*ss(1,11,abs(x)-10);
            V p(x,y-.19f*scale,z);
            s.stick(p,p+V(.05f,.76f,.08f)*scale,scale,scale*.71f,mix(rust,cream,g.r()),4+i%3);
        }
    }
    void architecture(Solid& s){
        s.sun=sun;s.fill=V(.56f,.62f,.81f);s.key=V(.83f,.63f,.36f);
        terrain(s);
        // The upper platform, below it a roof and an exposed stair to the yard.
        box(s,center-Y*.29f,V(12.8f,.52f,12.8f),lime);
        for(int i=0;i<9;i++){
            V start=center-Z*(7.12f+.792f*i);
            box(s,start-Y*.017f,V(1.96f,.07f,.702f),cream);
        }
        annex(s,V(-5,0,14),6.74f,3.59f,7.92f);
        annex(s,V(-9.62f,0,16),4.08f,2.39f,5.36f);
        annex(s,V(8.33f,0,18),6.1f,2.41f,4.19f);
        annex(s,V(11.62f,0,11.53f),4.1f,2.57f,3.66f);
        for(int i=0;i<17;++i){
            V p(-8.18f-i*.29f,0,11.2f);
            box(s,p,V(.311f,3.72f-i*.213f,1.89f),i%2?cream:lime);
            if(!(i%4)){
                V a=p+Y*(3.72f-i*.213f)-Z*.913f;
                s.stick(a,a+Y*.87f,.033,.033,navy);
            }
        }
        s.stick(V(-8.18f,4.58f,10.29f),V(-12.82f,1.17f,10.29f),.046,.046,navy);
        // Brick-red cable ducts and off-white perimeter walls.
        box(s,V(-6.22f,0,4.61f),V(14.78f,.98f,.33f),cream);
        box(s,V(-6.22f,.98f,4.61f),V(14.98f,.11f,.46f),rust);
        box(s,V(9.1f,0,4.61f),V(8.93f,.84f,.31f),lime);
        box(s,V(9.1f,.84f,4.61f),V(9.076f,.11f,.46f),rust);
        for(int i=0;i<7;++i){
            V p=V(4.88f+i*1.398f,.91f,4.61f);
            s.stick(p,p+Y*.81f,.044,.044,navy,4);
            if(i<6)s.stick(p+Y*.81f,p+Y*.81f+X*1.398f,.031,.031,steel);
        }
        for(int i=0;i<4;++i){
            V p=V(10.38f+i*.81f,2.64f,11.7f);
            s.stick(p,p+Y*.84f,.19f,.19f,steel,12);
            s.stick(p+Y*.84f,p+Y*.91f,.232f,.24f,white,12);
        }
        float heading=-.239f+.521f*ss(.01f,.68f,t);
        dome(s,center,5.74f,heading,ss(.322f,.701f,t),true);
        dome(s,V(-15.02f,0,24.37f),3.38f,-.161f,ss(.033f,.51f,t),false);
        dome(s,V(13.49f,0,24.82f),2.96f,-.38f,ss(.071f,.464f,t),false);
        for(V m:markers){
            box(s,m-Y*.47f,V(.26f,.336f,.27f),navy);
            s.stick(m-Y*.166f,m+Y*.149f,.108,.089,red,12);
            s.stick(m+Y*.149f,m+Y*.19f,.121,.114,steel,12);
        }
        streamer(s);
    }
    V wash(V p,V n,V c,const Solid& shade,float dist){
        V q=shade.cam.project(p);
        float ndot=dot(n,sun);
        float bias=clip(.009f+.063f*sqrt(max(0.f,1-ndot*ndot))/(abs(ndot)+.001f),.033f,.69f);
        float shadow=0;
        int u=int(q.x+.5f),v=int(q.y+.5f);
        if(u>=1&&v>=1&&u<shade.w-1&&v<shade.h-1){
            // A compact quadratic footprint keeps the raking shadow
            // from stepping over the drum as the camera approaches.
            float dx=q.x-u,dy=q.y-v;
            float wx[]={.5f*sq(.5f-dx),.75f-dx*dx,.5f*sq(.5f+dx)};
            float wy[]={.5f*sq(.5f-dy),.75f-dy*dy,.5f*sq(.5f+dy)};
            for(int j=0;j<3;j++)for(int i=0;i<3;i++){
                float delta=q.z-shade.z[u-1+i+shade.w*(v-1+j)];
                shadow+=ss(bias,bias+.098f,delta)*wx[i]*wy[j];
            }
        }
        shadow=max(shadow,ss(.137f,-.096f,ndot)*ss(98,44,dist));
        
        V shadeTint=mix(V(.216f,.343f,.612f),V(.42f,.396f,.67f),ss(0,4,p.y));
        V paint=mix(c,c*shadeTint+V(.017f,.048f,.107f),shadow);
        float grain=fbm((p.x+.56f*p.z)*2.071f,p.y*4.96f-p.z*.38f,4,.66f);
        float mineral=.041f*grain+.028f*noise(13*p.x+2*p.y,11*p.z+12*p.y);
        float striae=fbm(p.x*.69f+p.z*.86f,p.y*12+p.z*.071f+grain*.18f,4);
        paint*=1+mineral+striae*.031f;
        float before=dot(p-center,breeze)-wall;
        float dry=ss(19.1f,-.51f,before+2.83f*grain)*ss(-.35f,.52f,striae+.21f*grain);
        if(!control){
            float dust=ss(12,0,before)*.29f+.27f*dry;
            paint=mix(paint,paint*V(.87f,.601f,.28f)+V(.31f,.191f,.112f),dust);
        }
        if(lamp>0&&dist<54){
            float light=lamps(p);
            paint+=V(1.77f,.23f,.011f)*(light*.039f);
            if(c.x>1.7f*c.y)paint+=V(1.73f,.58f,.048f)*(light*.41f*ss(1.4f,4.8f,light));
        }
        return mix(paint,rgb(0xf5c08d),ss(37,166,dist)*.61f);
    }
    V sky(V d){
        float g=fbm(d.x*6-t*.38f,d.y*13+d.z*1.61f,4,.55f);
        return mix(rgb(0xffdb91),rgb(0x1379ae),ss(-.13f,.24f,d.y+.023f*g));
    }
    struct Air{
        V pigment=0;
        float trans=1;
        Air blend(const Air& other,float a)const{return{mix(pigment,other.pigment,a),mix(trans,other.trans,a)};}
    };
    // Optical depth at a set of distances along each ray. This preserves the
    // hard edge of a roof even when a nearer curl breaks across the lens.
    struct AirField{
        int w,h,stride;
        static constexpr int slices=85;
        vector<Air> data;
        AirField(int W,int H,int gap):w(W/gap+3),h(H/gap+3),stride(gap),data(w*h*slices){}
        Air get(float x,float y,float depth)const{
            x/=stride;y/=stride;
            float d=min(float(slices)-1.001f,(sqrt(.2025f+.068f*depth)-.45f)/.034f);
            int u=x,v=y,l=d;
            const auto* p=&data[(u+v*w)*slices+l];
            auto pair=[&](int i){return p[i].blend(p[i+1],d-l);};
            return pair(0).blend(pair(slices),x-u).blend(pair(w*slices).blend(pair((w+1)*slices),x-u),y-v);
        }
    };
    AirField dust(const Camera& cam){
        AirField layer(W,H,max(2,W/284));
        V across=cross(Y,breeze);
        for(int y=0;y<layer.h;y++)for(int x=0;x<layer.w;x++){
            V dir=cam.ray(x*layer.stride*2,y*layer.stride*2);
            int l=AirField::slices*(x+y*layer.w);
            Air mass;
            float d0=0;
            for(int i=1;i<AirField::slices;i++){
                float d1=.45f*i+.017f*i*i;
                float d=(d1+d0)*.5f,ds=d1-d0;d0=d1;
                V p=cam.origin+dir*d-center;
                float forward=dot(p,breeze)-wall;
                if(!control&&p.y<36&&p.y>-9&&forward<17&&mass.trans>.003f){
                    float u=dot(p,across),a=forward,b=p.y;
                    float crest=18.8f+8.45f*noise(.053f*u,.019f*a+t*.74f)+3.4f*noise(u*.089f,-.17f*t);
                    float crestRoll=6.6f*noise(.123f*u+.94f,.22f*b-1.7f*t);
                    float rim=-.059f*sq(b-8)+3.42f+crestRoll;
                    float gust=3.5f*noise(u*.07f+t*.34f,b*.069f);
                    float swirl=fbm3(V(a*.091f+t*1.4f,b*.147f-t*.91f,u*.088f),4,.57f);
                    V q=V((a+swirl*2.6f)*.216f+t*3.18f,(b+swirl*1.65f)*.238f-t*2.47f,u*.233f);
                    float grain=fbm3(q,4,.592f);
                    float lip=swirl*4.23f+grain*1.91f;
                    float fwd=a-rim-gust-lip;
                    float cape=b-crest-2.47f*swirl-grain;
                    float shape=ss(4.4f,-4.3f,max(fwd,cape));
                    float spray=ss(4,.16f,b)*ss(15.6f,1.f,a)*ss(.1f,.81f,grain);
                    float scatter=shape*(.158f+.106f*grain)+spray*.143f;
                    float scattered=1-expf(-max(0.f,scatter)*ds);
                    float illumination=.74f*ss(-.2f,21,b)+.23f*swirl-.12f*grain+.18f*ss(-16,2,a);
                    float band=clip(illumination+.081f*grain);
                    float pigments=.31f*band+.69f*(.23f*ss(.132f,.22f,band)+.24f*ss(.35f,.46f,band)+.278f*ss(.52f,.63f,band)+.25f*ss(.76f,.81f,band));
                    V ink=mix(rgb(0xb75b36),rgb(0xffbc63),ss(.02f,.68f,pigments));
                    ink=mix(ink,rgb(0xfff7dd),ss(.61f,.99f,pigments));
                    if(lamp>0&&abs(a)<24)ink+=V(1.4f,.27f,.025f)*lamps(p+center)*.23f;
                    mass.pigment+=ink*(mass.trans*scattered);
                    mass.trans*=1-scattered;
                }
                layer.data[l+i]=mass;
            }
        }
        return layer;
    }
    // Coarser grains just ahead of the roll. A swept line integrates one
    // short airborne trajectory; each point still tests both solid and air.
    void grit(Frame& frame,const Solid& set,const AirField& air){
        if(control||t<.28f)return;
        RNG sand{753012};
        V across=cross(Y,breeze);
        for(int j=0;j<8800;++j){
            float along=sand.span(-14,17),height=15*sq(sand.r()),phase=sand.r()*TAU;
            float z=sand.span(-33,33);
            float r=sand.span(.009f,.036f);
            float phase0=t*13.f+phase;
            float alpha=sand.span(.12f,.63f)*ss(.28f,.47f,t);
            V tint=sand.r()<.69f?rgb(0xffe9ae):rgb(0xa74d22);
            V point=center+breeze*(wall+along+1.5f*sin(phase0))+across*(z+1.61f*sin(phase+t*16))
                    +Y*(height+phase*.18f+1.14f*cos(phase0));
            V dir=breeze*(.267f+.071f*cos(phase0))-Y*(.0542f*sin(phase0))+across*(.0942f*cos(phase+t*16));
            V a=set.cam.project(point),b=set.cam.project(point-dir);
            if(a.z<1.36f||b.z<1.36f||a.z>57||a.x<-81||a.y<-82||a.x>2*W+140||a.y>2*H+94)continue;
            float size=clip(set.cam.f*.5f*r/a.z,.31f,1.54f);
            a.x*=.5f;a.y*=.5f;b.x*=.5f;b.y*=.5f;
            float dx=b.x-a.x,dy=b.y-a.y;
            float inv=1/(dx*dx+dy*dy+.001f);
            alpha*=ss(1.8f,6,a.z)*ss(53.f,5.5f,a.z);
            for(int y=max(0,int(min(a.y,b.y)-size-1));y<=min(H-1,int(max(a.y,b.y)+size+1));y++){
                for(int x=max(0,int(min(a.x,b.x)-size-1));x<=min(W-1,int(max(a.x,b.x)+size+1));x++){
                    float q=sat(((x-a.x)*dx+(y-a.y)*dy)*inv);
                    float z=mix(a.z,b.z,q);
                    if(z>set.z[x*2+2*y*set.w])continue;
                    float delta=sq(x-a.x-q*dx)+sq(y-a.y-q*dy);
                    if(delta>sq(size+.44f))continue;
                    float coverage=ss(sq(size+.44f),0,delta)*alpha*(.94f-.68f*q);
                    Air a0=air.get(x,y,z);
                    frame(x,y)=mix(frame(x,y),tint*a0.trans+a0.pigment,coverage);
                }
            }
        }
    }
    void draw(int frame)override{
        t=frame/143.f;
        gust=ss(.022f,.79f,t);
        wall=-63+73*t;
        float pilot=ss(.84f,.92f,t);
        lamp=ss(.654f,.69f,t)*(.12f+.23f*pilot+(.88f+.32f*pilot)*sq(.5f+.5f*cos((t-.992f)*TAU*5.4f)));
        for(int i=0;i<3;i++){
            float a=(i-1)*.862f;
            markers[i]=center+V(6.21f*sin(a),5.783f,-6.21f*cos(a));
        }
        V eye(-13+24*t,5.65f+3.74f*ss(.1f,.9f,t),-15+8*t);
        V aim(1.15f+1.36f*t,5.44f+.36f*t,14.02f);
        Camera cam(eye,aim,W*2,H*2,.79f);
        V target=V(0,1,13);
        constexpr int shadowSize=1888;
        Camera shadowCam(target+sun*328,target,shadowSize,shadowSize,328.f/58);
        Solid set(W*2,H*2,cam);
        Solid shade(shadowSize,shadowSize,shadowCam);
        architecture(shade);architecture(set);
        AirField air=dust(cam);
        Frame image(W,H);
        for(int y=0;y<H;++y)for(int x=0;x<W;++x){
            // Share the paint evaluation across four samples only inside
            // a continuous face. Keep all four records at crossing edges.
            int base=2*x+2*y*set.w;
            const float* z=&set.z[base];
            const V* c=&set.px[base];
            float coverage=abs(z[0]-z[1])+abs(z[0]-z[set.w])+abs(z[0]-z[set.w+1]);
            if(coverage<.221f&&norm2(c[0]-c[1])+norm2(c[0]-c[set.w])+norm2(c[0]-c[set.w+1])<.00037f){
                float dist=.25f*(z[0]+z[1]+z[set.w]+z[set.w+1]);
                V ray=cam.ray(x*2+.5f,y*2+.5f);
                V pigment;
                if(dist<250){
                    float dx=.5f*((z[1]-z[0])+(z[set.w+1]-z[set.w]));
                    float dy=.5f*((z[set.w]-z[0])+(z[set.w+1]-z[1]));
                    V normal=unit(cross(cam.right*(dist/cam.f)+ray*dx,ray*dy-cam.up*(dist/cam.f)));
                    V paint=(c[0]+c[1]+c[set.w]+c[set.w+1])*.25f;
                    pigment=wash(eye+ray*dist,normal,paint,shade,dist);
                }else pigment=sky(ray);
                Air layer=air.get(x+.25f,y+.25f,dist);
                image(x,y)=pigment*layer.trans+layer.pigment;
                continue;
            }
            V color=0;
            for(int k=0;k<4;k++){
                int a=x*2+k%2,b=y*2+k/2;
                int i=a+b*2*W;
                V ray=cam.ray(a,b);
                float dist=set.z[i];
                V pigment;
                if(dist<250){
                    V p=eye+ray*dist;
                    float dx=set.z[i+(a+1<set.w)]-dist,dy=set.z[i+(b+1<set.h)*set.w]-dist;
                    V n=unit(cross(cam.right*(dist/cam.f)+ray*dx,ray*dy-cam.up*(dist/cam.f)));
                    pigment=wash(p,n,set.px[i],shade,dist);
                }else pigment=sky(ray);
                Air layer=air.get(a*.5f,b*.5f,dist);
                color+=pigment*layer.trans+layer.pigment;
            }
            image(x,y)=color*.25f;
        }
        grit(image,set,air);
        image.write(.023f,frame);
    }
};
