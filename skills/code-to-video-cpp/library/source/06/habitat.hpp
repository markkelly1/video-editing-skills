#pragma once
namespace habitat {
constexpr float R=194.f,half=pi*R;
const V light=unit(V(-.73f,1,.42f));
const V shadow(.06,.151,.226),cream(1,.898,.704),teal(.078,.337,.412),red(.953,.202,.126);
inline V bend(V a){
    if(control)return a;
    float r=R-a.y;
    return V(a.x,R-r*cosf(a.z/R),r*sinf(a.z/R));
}
inline float route(float x){return 29.f*sinf((x-28)/84.f)-5;}
inline float deck(float x){return 22.f+1.75f*sinf(x*.012f);}
inline V rail(float x,float h,float z){return V(x,deck(x)+h,route(x)+z);}
inline float river(float x){return -66.f+17.f*sinf(x*.023f)+31.f*cosf(x*.009f);}
inline float height(float x,float z){
    float r=fabsf(z);
    float mountains=.95f*bell((r-192)/80)+.73f*bell((r-433)/69)+.34f*bell((r-610)/51);
    float wav=.4f+fBm(x*.011f,z*.012f,4)+.23f*fBm(x*.026f,z*.022f,4);
    float hills=4.5f+8*fBm(x*.018f,z*.023f,4)+2.4f*sinf(.036f*x+.017f*z);
    float bed=1-step(15,33,fabsf(z-river(x)));
    return mix(hills+mountains*max(1.f,91.f*wav),-.72f,bed);
}
struct Face {V a,b,c,col;bool shade;};
struct Set {
    vector<Face> geo;
    // Coordinates are laid out in metres on the developed cylinder.
    // Shadows are projected in the same coordinates before wrapping.
    void tri(V a,V b,V c,V col,bool shade=true){
        geo.push_back({a,b,c,col,shade});
    }
    void quad(V a,V b,V c,V d,V col,bool shade=true){
        tri(a,b,c,col,shade);tri(c,d,a,col,shade);
    }
    void box(V p,V x,V y,V z,V base){
        V a=p-x-y-z,b=p+x-y-z,c=p+x-y+z,d=p-x-y+z;
        V e=p-x+y-z,f=p+x+y-z,g=p+x+y+z,h=p-x+y+z;
        face(e,f,g,h,base,V(0,1,0));
        face(a,e,h,d,base,-unit(x));face(b,c,g,f,base,unit(x));
        face(d,h,g,c,base,unit(z));face(a,b,f,e,base,-unit(z));
        face(a,b,c,d,base,V(0,-1,0));
    }
    V lit(V base,V n)const{
        float k=sat(dot(n,light));
        V fill=base*V(.54,.67,.77)+V(.018,.048,.088);
        return mix(fill,base*V(1.067,1.007,.904)+V(.075,.04,.003),step(.07f,.89f,k));
    }
    void face(V a,V b,V c,V d,V base,V n){quad(a,b,c,d,lit(base,n));}
    void block(V c,V d,V base){box(c,{d.x,0,0},{0,d.y,0},{0,0,d.z},base);}
    void beam(V a,V b,float width,V col){
        V x=.5f*(b-a);
        V z=unit(cross(x,fabsf(x.z)>fabsf(x.y)?V(0,1,0):V(0,0,1)))*width;
        V y=unit(cross(z,x))*width;
        box((a+b)*.5f,x,y,z,col);
    }
    void cottage(float x,float h,float z,Rand& r){
        V p(x,h,z);
        V col=mix(V(.929,.789,.528),cream,r.f());
        V roof=mix(V(.82,.24,.084),V(.62,.18,.125),r.f());
        float lot=rand01(int(x*3.f)+u32(int(z))*2993u);
        if(lot<.23f)roof=V(.106,.323,.374);
        if(lot>.78f)roof=V(.978,.463,.131);
        if(lot>.91f)col=V(1.01,.658,.333);
        float height=r.range(3.4f,6.2f)+(lot>.92f?2:0);
        V X(r.range(2.1,4),0,0),Z(0,0,r.range(1.65f,2.75f));
        if(r.f()<.47f)swap(X,Z);
        V Y(0,height,0);
        box(p+Y*.5f-V(0,1,0),X,Y*.5f+V(0,1,0),Z,col);
        V a=p+Y-X*1.11f-Z*1.16f,b=p+Y+X*1.11f-Z*1.16f;
        V c=p+Y+X*1.11f+Z*1.16f,d=p+Y-X*1.11f+Z*1.16f;
        // Independent from the layout RNG. Offset the ridge on cottages and
        // clip the gable back into a hip on the broadest roofs.
        float type=rand01(u32(int(97*x))+u32(int(z*13))*971u);
        float pitch=1.16f+1.32f*type,hip=type<.356f?.56f:0.f;
        V ridge=p+Y+V(0,pitch,0)+Z*((lot-.5f)*.36f);
        V e=ridge-X*(1.11f-hip),f=ridge+X*(1.11f-hip);
        tri(a,d,e,hip>0.f?roof*.93f:col*.78f);tri(c,b,f,hip>0.f?roof*.62f:col*.63f);
        quad(a,b,f,e,roof);quad(c,d,e,f,roof*.74f);
        // Storeys, flues, eaves and shutters stay in the same local basis
        // as a roof even after the whole street climbs around the drum.
        if(x<550){
            V U=unit(X),W=unit(Z);
            for(float s:{-1.f,1.f}){
                V back=p+Z*(1.016f*s);
                V end=p+X*(1.016f*s);
                int floors=height>4.5f?2:1;
                for(int j=0;j<floors;j++){
                    V ctr(0,height-1.37f-j*2.18f,0);
                    for(float k:{-.59f,0.f,.59f}){
                        V m=back+X*k+ctr;
                        quad(m-U*.46f-V(0,.72f,0),m+U*.46f-V(0,.72f,0),
                             m+U*.46f+V(0,.42f,0),m-U*.46f+V(0,.42f,0),V(.088,.255,.314));
                    }
                    for(float k:{-.42f,.42f}){
                        V m=end+Z*k+ctr;
                        quad(m-W*.42f-V(0,.62f,0),m+W*.42f-V(0,.62f,0),
                             m+W*.42f+V(0,.41f,0),m-W*.42f+V(0,.41f,0),V(.075,.267,.315));
                    }
                }
            }
            V flue=p+X*(hip>0.f?.31f:.59f)+Y+Z*.28f+V(0,pitch*.823f,0);
            block(flue,V(.27f,.95f,.26f),V(.662,.263,.19));
            if(type>.685f)block(flue+V(0,.95f,0),V(.36f,.126f,.34f),cream);
        }
    }
    void tower(float x,float h,float z,Rand& r){
        float H=r.range(15.f,56.f);
        float a=r.range(3,6),b=r.range(2,5);
        V p(x,h,z);
        V main=mix(V(.75,.82,.78),cream,r.f());
        block(p+V(0,H*.5f-3,0),V(a,H*.5f+3,b),main);
        block(p+V(0,H+1,0),V(a*.72f,1,b*.64f),teal);
        for(float y=4;y<H-2;y+=3.2f){
            V c=p+V(0,y,0);
            quad(c+V(-a-.09f,-.79f,-b*.89f),c+V(-a-.09f,.79f,-b*.89f),
                 c+V(-a-.09f,.79f,b*.89f),c+V(-a-.09f,-.79f,b*.89f),teal*.7f);
        }
        if(H>45)beam(p+V(0,H,0),p+V(0,H+8,0),.24f,red);
    }
    void pine(V p,Rand& r){
        float h=r.range(2.4f,8.7f);
        V apex=p+V(.45f,h,0);
        float radius=h*r.range(.16f,.31f);
        V c=mix(V(.035,.218,.203),V(.179,.374,.238),r.f());
        float a=r.f()*pi;
        for(int j=0;j<4;j++){
            V A=p+V(cosf(a)*radius,-1.1f,sinf(a)*radius);
            a+=pi*.5f;
            V B=p+V(cosf(a)*radius,-1.1f,sinf(a)*radius);
            V n=unit(cross(apex-A,B-A));
            if(n.y<0)n=-n;
            if(p.x<500){
                V mid=mix(p,apex,.68f);
                V U=mix(A,apex,.43f)+(A-p)*.213f,W=mix(B,apex,.43f)+(B-p)*.213f;
                tri(A,B,mid,lit(c*.85f,n));
                tri(U,W,apex,lit(c*1.11f,n));
            }else tri(A,B,apex,lit(c,n));
        }
    }
    void aperture(){
        // The distant axle runs through the iris that admits daylight.
        for(int i=0;i<192;i++){
            float a=mix(-half,half,i/192.f),b=mix(-half,half,(i+1)/192.f);
            V steel(.221,.402,.434);
            auto rim=[&](float r,float W,V color){
                quad({1019,R-r,a},{1019,R-r,b},{1019,R-r-W,b},{1019,R-r-W,a},color);
                quad({1019,R-r,a},{1019,R-r,b},{1038,R-r,b},{1038,R-r,a},steel);
            };
            rim(117,6,steel);rim(114.5f,1.3f,cream);rim(96,2,steel);
            rim(30,5,steel);rim(32.4f,1.8f,cream);
            if(i%6==0)quad({1018,R-95,a},{1018,R-95,b},{1018,R-119,b},{1018,R-119,a},steel);
            if(i%16==2){
                quad({1024,R-121,a},{1024,R-121,b+5},{1025,R-207,b},{1025,R-207,a},steel);
                quad({1024,R-121,a},{1024,R-121,b},{1025,R-207,a-26},{1025,R-207,a-28},steel);
            }
            if(i%24==3){
                quad({1020,R-32,a},{1020,R-32,b+8},{1020,R-119,b},{1020,R-119,a},steel);
            }
        }
    }
    void land(){
        Rand r{221};
        constexpr int M=259,N=299;
        vector<V> row(M+1),next(M+1);
        auto point=[&](int i,int j){
            float x=-9.f+i*4.f,z=-half+j*(2*half/N);
            return V(x,height(x,z),z);
        };
        for(int i=0;i<=M;i++)row[i]=point(i,0);
        for(int j=1;j<=N;j++){
            for(int i=0;i<=M;i++)next[i]=point(i,j);
            for(int i=0;i<M;i++){
                V A=row[i],B=row[i+1],C=next[i+1],D=next[i];
                float x=A.x,z=A.z;
                float plot=rand01(u32(i/7)+u32(j/5)*8191u);
                V field=plot<.15f?V(.88,.695,.294):plot<.48f?V(.649,.722,.33):plot<.74f?V(.435,.647,.326):V(.303,.547,.313);
                float stripe=plot<.86f?1.f:((i&1)?.96f:.87f);
                V turf=field*stripe;
                V shadeRock=mix(V(.11,.357,.35),V(.31,.455,.462),n2(x*.031,z*.049));
                V col=mix(turf,shadeRock,step(6,32,A.y));
                col=mix(col,V(.977,.915,.764),step(50,61,A.y+rand01(i*71+j)*6));
                V n=unit(cross(D-A,B-A)),m=unit(cross(B-C,D-C));
                tri(A,B,D,lit(col,n));tri(C,D,B,lit(col,m));
                if(fabsf(z-river(x))<40){
                    V water=mix(V(.057,.429,.539),V(.286,.758,.783),.43f+.27f*sinf(x*.28f)+.19f*sinf(z*3));
                    quad({A.x,.34f,A.z},{B.x,.34f,B.z},{C.x,.34f,C.z},{D.x,.34f,D.z},water);
                }
            }
            swap(row,next);
        }
        for(int ix=1;ix<99;ix++)for(int iz=-60;iz<61;iz++){
            float x=ix*10.f+r.range(-1.3,1.3),z=iz*10.f+r.range(-1.9f,1.9f);
            if(fabsf(z-route(x))<15||fabsf(z-river(x))<22)continue;
            float h=height(x,z);
            float urban=n2(.018f*x,.013f*z);
            bool downtown=(fabsf(z)>65||x>493)&&urban>.83f&&h<34;
            if(downtown&&r.f()>.22f)tower(x,h,z,r);
            else if(urban>.69f&&h<20)cottage(x,h,z,r);
            else if((urban<.47f||h>14)&&h<51&&r.f()>.25f){
                for(int i=0;i<3;i++){
                    float px=x+r.range(-3.7f,3.7f),pz=z+r.range(-3.7f,3.7f);
                    pine({px,height(px,pz),pz},r);
                }
            }
        }
        // The transverse viaducts continue around both sides of the valley.
        for(float x:{486.f,856.f}){
            float h=53.f;
            for(int i=0;i<240;i++){
                float z=mix(-half,half,i/240.f),z1=mix(-half,half,(i+1)/240.f);
                V a(x-2.6,h,z),b(x-2.6,h,z1),c(x+2.6,h,z1),d(x+2.6,h,z);
                quad(a,b,c,d,cream);
                quad(a,b,b-V(0,1.5,0),a-V(0,1.5,0),V(.904,.74,.59));
                if(i%6==0){
                    block({x,26,z},{1.2f,26.f,1.6f},cream);
                    beam({x,h-11,z},{x,h,z1+4.7f},.67f,cream);
                    beam({x,h-11,z},{x,h,z-9.7f},.67f,cream);
                }
            }
        }
    }
};
struct Rails : Set {
    void band(float u,float v,float y,float z,float H,float D,V paint){
        V a=rail(u,y,z),b=rail(v,y,z);
        V x=(b-a)*.5f,Y(0,H,0),Z(0,0,D);
        V p=(a+b)*.5f;
        box(p,x,Y,Z,paint);
    }
    void track(){
        for(int i=-4;i<130;i++){
            float x=i*6.f,x1=x+6.f;
            band(x,x1,-.79f,0,.78f,6.8f,V(.42,.47,.52));
            band(x,x1,-1.14f,0,.82f,4.85f,V(.18,.239,.31));
            for(float s:{-1.f,1.f}){
                band(x,x1,.04f,6.55f*s,.26f,.27f,cream);
                band(x,x1,.94f,6.53f*s,.063f,.064f,V(.98,.71,.29));
                block(rail(x,.58f,6.53f*s),{.072f,.48f,.085f},teal);
                for(float z:{1.78f,4.18f}){
                    band(x,x1,.18f,s*z,.108f,.105f,V(.17,.225,.247));
                    band(x,x1,.32f,s*z,.04f,.125f,V(.83,.852,.828));
                }
            }
            if(i%5==0){
                V p=rail(x,-1,0);
                block(p-V(0,10,0),V(1.91,11,2.54),cream);
                for(int s:{-1,1}){
                    beam(p-V(0,8,0),rail(x+s*9,-1,0),.81f,V(.813,.787,.64));
                }
            }
            if(x<315)for(float u=x;u<x1;u+=1.3f)
                 for(float y:{-3.f,3.f})block(rail(u,.08f,y),V(.116,.078,1.78),V(.212,.264,.284));
        }
    }
    void station(){
        for(int i=-2;i<8;i++){
            float x=i*6,x1=x+6;
            for(float side:{-1.f,1.f}){
                band(x,x1,-.65f,10*side,1.f,4,V(.089,.172,.241));
                band(x,x1,.43f,10*side,.16f,3.89f,V(.29,.39,.427));
                band(x,x1,.625f,6.47f*side,.024f,.173f,V(.982,.604,.142));
                band(x,x1,3.12f,13.6f*side,2.55f,.25f,V(.15,.28,.335));
                band(x,x1,9.95f,13.6f*side,.31f,.31f,V(.155,.288,.365));
                V A=rail(x,.2f,13.13f*side),B=rail(x,9.7f,13.13f*side);
                beam(A,B,.35f,V(.079,.15,.22));
                beam(rail(x,5.3f,13.12f*side),rail(x1,9.63f,13.12f*side),.09f,V(.145,.277,.342));
                beam(rail(x1,5.3f,13.12f*side),rail(x,9.63f,13.12f*side),.09f,V(.145,.277,.342));
                band(x,x1,4.8,13.31f*side,.18f,.16f,V(.745,.304,.14));
                band(x,x1,9.37f,12.94f*side,.116f,.15f,V(1.28,.816,.446));
            }
            if(i%2==0)for(int s:{-1,1}){
                V p=rail(x+1.2f,.66f,s*11.85f);
                V f=rail(x+4.8f,.66f,s*11.85f);
                for(V v:{p,f}){
                    block(v+V(0,.3f,0),{.12f,.32f,.51f},shadow);
                    block(v+V(0,.91f,.42f*s),{.12f,.75f,.11f},shadow);
                }
                for(int j=0;j<4;j++){
                    float h=j*.162f+.84f;
                    beam(p+V(0,h,.38f*s),f+V(0,h,.38f*s),.07f,V(.901,.488,.187));
                    beam(p+V(0,.66f,(j-2)*.19f),f+V(0,.66f,(j-2)*.19f),.09f,V(.88,.391,.156));
                }
            }
            if(i%2!=0)for(int s:{-1,1}){
                V a=rail(x+1,.65f,11.66f*s);
                beam(a,a+V(0,4.86f,0),.071f,shadow);
                block(a+V(0,4.92f,0),{.45f,.064f,.366f},shadow);
                block(a+V(0,5.3f,0),{.296f,.324f,.295f},V(2.94,2.03,1.09));
                block(a+V(0,5.68f,0),{.49f,.064f,.366f},teal);
            }
            for(int j=0;j<16;j++){
                auto point=[&](float X,int i,float m){
                    float a=pi*i/16;
                    return rail(X,9.8f+(8+m)*sinf(a),(13.67f+m)*cosf(a));
                };
                V A=point(x,j,0),B=point(x,j+1,0),C=point(x1,j+1,0),D=point(x1,j,0);
                V roof=mix(V(.085,.174,.268),V(.18,.343,.396),sinf((j+.5f)*pi/16));
                if(j!=5&&j!=10)quad(A,B,C,D,roof);
                beam(point(x,j,-.49f),point(x,j+1,-.49f),.194f,shadow);
                if(j%2==0)beam(A,D,.116f,V(.195,.335,.398));
                if(j==4||j==12){
                    V a=point(x+.7f,j,-.47f),b=point(x1-.7f,j,-.47f);
                    quad(a,b,b+V(0,.14f,0),a+V(0,.14f,0),V(1.7,1.12,.598),false);
                }
            }
        }
    }
};
struct Train : Set {
    // Signals turn to stop as the observation car passes. Their separation
    // makes the pace of the departing train clear before the second arrival.
    void signals(float rear){
        for(float x:{67.f,123.f,182.f,250.f,324.f,404.f}){
            V p=rail(x,.28f,6.24f);
            block(p+V(0,.64f,0),V(.264f,.64f,.26f),V(.283,.356,.354));
            beam(p,p+V(0,4.92f,0),.087f,cream);
            for(int j=0;j<4;j++){
                V c=p+V(0,1.66f+j*.57f,0);
                block(c,{.097f,.131f,.097f},red);
            }
            V box=p+V(0,4.81f,0);
            block(box,{.23f,.88f,.499f},shadow);
            for(int j=0;j<=1;j++){
                V ctr=box+V(-.244f,.356f*(j?1:-1),0);
                float set=step(-1.7f,.37f,rear-x);
                V col=j?mix(V(.114,.034,.024),V(1.57,.172,.056),set):mix(V(.134,1.16,.657),V(.021,.12,.12),set);
                for(int a=0;a<12;a++){
                    auto bulb=[&](int k){return ctr+V(0,.269f*cosf(k*pi/6),.26f*sinf(k*pi/6));};
                    tri(ctr,bulb(a),bulb(a+1),col,false);
                }
            }
            block(box+V(0,.86f,0),V(.39f,.113f,.588f),shadow);
        }
    }
    void express(float nose,float side,float sign,V body){
        // The observation car and its opposite number have chromed ribs,
        // a wraparound windscreen and a rounded, tapering bonnet.
        float base=side*3.f;
        auto at=[&](float x,float y,float z){return rail(nose+x*sign,.52f+y,base+z);};
        auto sheet=[&](float x,float u,float y,float v,float z,V colour){
            quad(at(x,y,z),at(u,y,z),at(u,v,z),at(x,v,z),colour);
        };
        auto shape=[&](float x,float a,float w){
            float e=cosf(a),f=sinf(a);
            float h=1.54f+w*(.6f+1.95f*copysignf(powf(fabsf(e),.63f),e));
            float z=2.17f*copysignf(powf(fabsf(f),.67f),f)*w;
            float tip=.76f*sat((h-1.8f)*.62f)*step(3.8f,.15f,x);
            return at(x+tip,h,z);
        };
        auto drum=[&](float x,float u,float scale,float scale2,bool cab){
            int m=cab?64:36;
            for(int j=0;j<m;j++){
                float a=tau*j/m,b=tau*(j+1)/m;
                V A=shape(x,a,scale),B=shape(x,b,scale),C=shape(u,b,scale2),D=shape(u,a,scale2);
                float up=cosf((a+b)*.5f),side=sinf((a+b)*.5f);
                V c=body;
                V normal=unit(cross(B-A,D-A))*sign;
                if(dot(normal,V(-sign*.4f,up,side))<0)normal=-normal;
                float h=1.54f+.5f*(scale+scale2)*(.6f+1.95f*copysignf(powf(fabsf(up),.63f),up));
                V base=mix(body*.74f,body*1.09f,step(.0f,.64f,up));
                c=lit(base,normal);
                if(up>.78f)c=lit(mix(body,cream,.84f),normal);
                if(cab&&h>2.24f&&h<3.48f&&x<3.79f){
                    c=mix(V(.024,.12,.19),V(.172,.413,.501),step(2.32f,3.55f,h));
                    c+=V(.19,.249,.272)*bell((h-3.28f)*14);
                }
                if(h<.81f)c=lit(V(.102,.155,.21),normal);
                else if(h>.91f&&h<1.08f)c=lit(V(.922,.848,.717),normal);
                else if(h>1.16f&&h<1.23f&&cab)c=cream;
                c+=V(.22,.186,.146)*bell((up-.694f)*29.f)*.61f;
                quad(A,B,C,D,c);
            }
        };
        auto bonnet=[&](){
            auto point=[&](float h,float a){
                float y=(h-2.14f)/1.95f;
                float zmax=2.17f*powf(sat(1-powf(fabsf(y),2/.63f)),.67f*.5f);
                float y2=(h-1.54f)/(h<1.54f?1.35f:2.55f);
                float length=3.8f*sqrtf(sat(1-sq(y2)));
                return at(3.8f-length*cosf(a),h,zmax*sinf(a));
            };
            float heights[]={.19f,.27f,.39f,.61f,.79f,.93f,1.08f,1.18f,1.27f,1.39f,1.55f,1.71f,1.91f,2.06f,2.14f,2.2f,
              2.34f,2.49f,2.65f,2.81f,2.94f,3.05f,3.19f,3.31f,3.4f,3.46f,3.57f,3.69f,3.76f,3.89f,3.97f,4.04f,4.09f};
            for(int i=1;i<int(size(heights));++i)for(int j=0;j<44;j++){
                float a=pi*(j/44.f-.5f),b=a+pi/44;
                float h=heights[i-1],u=heights[i];
                V A=point(h,a),B=point(h,b),C=point(u,b),D=point(u,a);
                V normal=unit(cross(B-A,D-A));
                if(normal.x>0)normal=-normal;
                V c=lit(mix(body*.78f,body*1.13f,step(1.3f,3.5f,h)),normal);
                if(h<.79f)c=lit(V(.099,.144,.175),normal);
                if(h>=.93f&&h<1.08f)c=lit(cream,normal);
                if(h>=2.14f&&h<3.4f){
                    c=mix(V(.019,.076,.139),V(.193,.432,.534),step(2.57f,3.31f,h));
                    c+=V(.119,.161,.168)*bell((a+.42f)*4);
                    if(h>=3.31f)c=V(.114,.245,.319);
                }
                if(h>=3.76f)c=lit(mix(body,cream,.84f),normal);
                if(h>=3.57f&&h<3.69f)c+=cream*.17f;
                if(h>=1.91f&&h<2.06f)c+=cream*.07f;
                quad(A,B,C,D,c);
            }
        };
        for(int i=0;i<(side>0?6:4);i++){
            float a=i*16.4f,b=a+15.84f;
            if(!i)bonnet();
            for(float j=i?a:a+3.8f;j<b-.001f;j+=1.93f)drum(j,min(j+1.93f,b),1,1,false);
            V p=at(a+.02f,2.12f,0);
            if(i)block(p,V(.15f,1.68f,1.86f),shadow);
            block(at(b,2.1f,0),V(.3f,1.63f,1.84f),shadow);
            for(float side:{-1.f,1.f}){
                float x=i?a+.54f:a+4.f;
                for(float u=x;u<b-.8f;u+=1.83f){
                    sheet(u,min(b-.37f,u+1.61f),1.97f,3.12f,2.17f*side,V(.05,.156,.222));
                    sheet(u,min(b-.37f,u+1.61f),2.79f,3.1f,2.18f*side,V(.31,.571,.607));
                }
                for(float u=i?a:a+3.85f;u<b-.1f;u+=2.5f){
                    sheet(u,min(b,u+2.5f),1.49f,1.74f,2.17f*side,cream);
                    sheet(u,min(b,u+2.5f),1.28f,1.34f,2.105f*side,cream);
                }
                for(float u:{a+3.83f,b-2.5f}){
                    block(at(u,.198f,side*1.18f),V(1.94f,.36f,.28f),V(.039,.072,.097));
                    V bogie=at(u,.412f,side*1.49f);
                    block(bogie,V(1.93f,.286f,.18f),V(.054,.093,.112));
                    for(float shift:{-1.17f,1.17f}){
                        V ctr=at(u+shift,.298f,side*1.26f);
                        for(int k=0;k<16;k++){
                            auto pt=[&](int j){return ctr+V(cosf(j*pi/8)*.471f,sinf(j*pi/8)*.471f,0);};
                            tri(ctr,pt(k),pt(k+1),V(.036,.065,.074));
                        }
                    }
                }
            }
            for(float u=a+5;u<b-2;u+=3.1f){
                block(at(u,4.11f,0),V(.79f,.09f,.71f),V(.624,.633,.617));
                for(int l=0;l<3;l++)block(at(u+.35f*(l-1),4.216f,0),V(.058f,.025f,.59f),teal);
            }
        }
        auto lamp=[&](float x,float y,float z,float radius,V colour){
            auto glass=[&](int j,float r,float d){
                float a=j*pi*.1f;
                return at(x-d*radius,y+r*radius*sinf(a),z+r*radius*cosf(a));
            };
            for(int j=0;j<20;j++){
                V a=glass(j,1,.3f),b=glass(j+1,1,.3f);
                V c=glass(j+1,.82f,.58f),d=glass(j,.82f,.58f);
                quad(a,b,glass(j+1,1,-1.2f),glass(j,1,-1.2f),V(.127,.144,.161));
                quad(a,b,c,d,j<10?cream:V(.444,.446,.43));
                tri(c,d,at(x-radius*.83f,y,z),colour,false);
            }
        };
        block(at(1.84f,.21f,0),V(1.08f,.276f,1.45f),V(.043,.109,.151));
        for(float s:{-1.f,1.f}){
            V colour=side>0?V(1.39,.206,.079):V(1.86,1.61,.94);
            lamp(.261f,1.46f,s*.73f,.235f,colour);
            for(int j=0;j<3;j++){
                float h=1.14f+j*.145f;
                beam(at(.51f,h,s*1.02f),at(1.25f,h,s*1.64f),.041f,cream);
                beam(at(1.25f,h,s*1.64f),at(3.73f,h,s*2.025f),.041f,cream);
            }
        }
        lamp(.043f,1.81f,0,.211f,side>0?V(.942,.563,.24):V(1.64,1.41,.81));
    }
};
struct World {
    Image depth{1792,2048};
    Image passing{896,224};
    Set set;
    World(){
        set.land();set.aperture();Rails roads;roads.track();roads.station();
        set.geo.insert(set.geo.end(),roads.geo.begin(),roads.geo.end());
        for(auto& f:set.geo){
            depth.flat(tex(f.a),tex(f.b),tex(f.c),{});
        }
    }
    static V tex(V p){return {(p.x+.73f*p.y+20)*1.56f,(p.z-.42f*p.y+half+66)*1.51f,150-p.y};}
    static V localTex(V p){V v=tex(p);return {(v.x-23)*1.26f,(v.y-projectedOrigin())*1.27f,v.z};}
    static float projectedOrigin(){return (half+66)*1.51f-96;}
    float visibility(V p)const{
        int x=int(p.x),y=int(p.y);
        if(x<0||x>=depth.w-1||y<0||y>=depth.h-1)return 1;
        int i=x+y*depth.w;
        auto visible=[&](int i){return step(.77f,2.09f,p.z-depth.z[i]);};
        float s=mix(mix(visible(i),visible(i+1),p.x-x),mix(visible(i+depth.w),visible(i+depth.w+1),p.x-x),p.y-y);
        int sx=(p.x-23)*1.26f,sy=(p.y-projectedOrigin())*1.27f;
        if(sx>=0&&sx<passing.w&&sy>=0&&sy<passing.h)
            s=max(s,step(.32f,1.24f,p.z-passing.z[sx+sy*passing.w]));
        return s;
    }
    void draw(Image& im,const Camera& cam,const Face& f)const{
        V a=cam.project(bend(f.a)),b=cam.project(bend(f.b)),c=cam.project(bend(f.c));
        if(max(a.z,max(b.z,c.z))<.05f)return;
        if(min(a.z,min(b.z,c.z))<.05f){
            // Keep the near edge of each roof panel connected as it goes
            // over the camera. Clip in camera depth before projection.
            V pts[]={bend(f.a),bend(f.b),bend(f.c)};
            V q[5];int n=0;
            for(int k=0;k<3;k++){
                V A=pts[k],B=pts[(k+1)%3];
                float u=dot(A-cam.eye,cam.forward),v=dot(B-cam.eye,cam.forward);
                if(u>.05f)q[n++]=cam.project(A);
                if((u>.05f)!=(v>.05f))q[n++]=cam.project(mix(A,B,(.05f-u)/(v-u)));
            }
            V dim=f.col*V(.57,.692,.755);
            for(int i=2;i<n;i++)im.flat(q[0],q[i-1],q[i],dim);
            return;
        }
        if(max(a.x,max(b.x,c.x))<0||max(a.y,max(b.y,c.y))<0||min(a.x,min(b.x,c.x))>im.w||min(a.y,min(b.y,c.y))>im.h)return;
        V A=tex(f.a),B=tex(f.b),C=tex(f.c);
        float z=(a.z+b.z+c.z)/3;
        V p=(f.a+f.b+f.c)/3;
        float fume=1-expf(-z*.00171f);
        if(p.x>1017)fume*=.71f;
        float height=sat((R-(R-p.y)*cosf(p.z/R))*.0025f);
        V mist=mix(V(.657,.822,.811),V(.94,.861,.68),step(346,950,z));
        V hue=mix(f.col,f.col*V(.785,.86,1)+V(.024,.04,.04),height);
        if(p.x<48.f&&fabsf(p.z-route(p.x))<14&&p.y<30.f)hue*=.75f;
        V col=mix(hue,mist,fume);
        V dim=mix(hue*V(.431,.617,.766)+V(.014,.037,.048),mist,fume);
        if(z>699||!f.shade)im.flat(a,b,c,col);
        else im.tri(a,b,c,[&](float u,float v,float w){return mix(col,dim,visibility(A*u+B*v+C*w));});
    }
    void expose(int w,int h,float t,Image& output,float weight){
        float x=t*172.f;
        float rise=step(.193f,.694f,t);
        // Drift over the handrail as the expresses meet. Keep a slit of
        // track between the yellow nose and the retreating observation car.
        float pass=step(.414f,.755f,t)*(1.f-.76f*step(.762f,.959f,t));
        V eye=bend(rail(x,6.21f+.79f*rise+.59f*pass,-7.63f-3.12f*rise+7.26f*pass));
        V aim=bend(rail(x+73.f,2.65f,-4.2f));
        V dir=aim-eye;
        dir.y+=rise*16.7f+2.1f*step(.64f,1.f,t);
        dir.z=mix(dir.z,0.f,rise*.38f);
        Image im(2*w,2*h);
        Camera cam(im.w,im.h,eye,eye+dir,48+rise*14,.012f-.05f*rise);
        V end=cam.project({1019,R,0});
        for(int j=0;j<im.h;j++)for(int i=0;i<im.w;i++){
            float d=sqrtf(sq(i-end.x)+sq(j-end.y))*end.z/cam.focal;
            V sky=mix(V(1.08,.931,.686),V(.707,.846,.871),step(34.f,163.f,d));
            sky+=V(.18,.131,.159)*step(31.f,29.f,d);
            im.at(i,j)=sky;
        }
        Train trains;
        float distance=15.f-2.15f*step(0,.185f,t)+26.f*step(.17f,.752f,t)+4.f*t;
        trains.express(x+distance,1,1,red);
        trains.signals(x+distance);
        trains.express(343.f-242.f*t,-1,1,V(.984,.643,.11));
        fill(passing.z.begin(),passing.z.end(),1.e7f);
        for(auto& f:trains.geo)passing.flat(localTex(f.a),localTex(f.b),localTex(f.c),{});
        for(auto& f:trains.geo)draw(im,cam,f);
        for(auto& f:set.geo)draw(im,cam,f);
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            V c=(im.at(2*x,2*y)+im.at(2*x+1,2*y)+im.at(2*x,2*y+1)+im.at(2*x+1,2*y+1))*.25f;
            float distance=(sq(x-end.x*.5f)+sq(y-end.y*.5f))/sq(h);
            float shade=expf(-11.7f*distance);
            float flare=.14f*bell((t-.277f)/.058f);
            V air=V(.984,.762,.392)*(shade*(.123f+flare)+.033f*flare);
            output.at(x,y)+=(c*(1.f-.034f*sq((x-w*.5f)/w))+air)*weight;
        }
    }
    void shoot(int w,int h,int frame){
        Image plate(w,h);
        int exposures=(frame<37||(frame>=110&&frame<=138))?6:2;
        for(int i=0;i<exposures;i++){
            float phase=(i+.5f)/exposures-.5f;
            expose(w,h,sat((frame+.235f*phase)/143.f),plate,1.f/exposures);
        }
        print(plate,w,h,[=](V c,int x,int y){
            float grain=(rand01(x+y*w)-.5f)*.047f;
            return c+xyz(grain);
        });
    }
};
void run(int w,int h,int frame){static World world;world.shoot(w,h,frame);}
} // habitat
