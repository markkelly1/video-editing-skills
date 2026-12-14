// The Divide. A single continuous heightfield in metres, sampled more densely
// near the flight path. Parallel light grazes every surface from the same sky.
struct Divide final : Study {
    static constexpr int nx=2304,nz=4470;
    static constexpr float sx=-.216f,sy=.137f,du=1.48f/nx;
    static constexpr float origin=515.f, k=1.00085f;
    struct Rock{float y,umbra; V c;};
    vector<Rock> map;
    float zs[nz],step[nz];
    const V sun=unit(V(sx,sy,1));
    Divide(int w,int h):Study(w,h),map(nx*nz){build();}
    float ridgeHeight(float x,float z){
        float r=x-(132-.45f*z+9*fbm(z*.017f,22,4));
        float alt=74+.011f*z-.00074f*sq(z-8)+13*fbm(z/110,18,4);
        float erode=fbm(x*.016f,z*.016f,6);
        float rough=.63f+.55f*ss(-6,32,r+erode*15);
        float wash=fbm(x*.069f+z*.011f,z*.078f-x*.097f,5);
        float accrete=fbm(x*.16f+z*.48f,x*.069f-z*.04f,4);
        return alt-abs(r)*.91f-.13f*r+rough*(16*erode+4*wash+1.95f*accrete+1.4f*fbm(x*1.86f,z*.66f+1.41f*x,3));
    }
    static float peak(float x,float z,float top,float wx,float wz,float shear,float steep){
        float X=x-z*shear;
        float ridge=max(abs(X)*wx,abs(z)*wz);
        float root=sqrt(sq(X*wx)+sq(z*wz));
        float r=mix(ridge,root,.64f);
        return top-r*(1.03f-.32f*ss(0,1200,r))*steep;
    }
    float range(float x0,float z0){
        float distortion=fbm(x0/315.f+51,z0/360.f,6);
        float alternate=fbm(z0/137.f,x0/165.f+21,5);
        float x=x0+distortion*59+alternate*15;
        float z=z0+fbm(x0/400.f+16,z0/380.f,5)*50;
        float a=-700+150*fbm(x/1300,z/1200,5);
        a=smoother(a,peak(x+107,z-1930,570,.88,1.2,-.29,1),199);
        a=smoother(a,peak(x-349,z-1530,245,1.2,.82,-.61,.93),120);
        a=smoother(a,peak(x-1030,z-2020,490,1.04,1.2,.34,1),74);
        a=smoother(a,peak(x-757,z-2050,374,.91,.85,-.22,1),98);
        a=smoother(a,peak(x+1045,z-980,199,1.24,.53,.65,1),122);
        a=smoother(a,peak(x-438,z-663,24,1.02,1.12,.56,1),155);
        a=smoother(a,peak(x+621,z-3450,87,.78,.47,-.17,1),184);
        a=smoother(a,peak(x+1930,z-3150,469,.64,.65,-.31,1),121);
        a=smoother(a,peak(x+2380,z-3490,654,.69,.63,-.03,1),79);
        float distant= -80+800*fbm(x/1100,z/1700,5)+.044f*(z-3800);
        if(z>3800)a=smoother(a,mix(-1600.f,distant,ss(3800,5300,z)),180);
        float strata=0, amp=64;
        float u=(x*.83f+z*.36f)/124.f, v=(z*.81f-x*.36f)/294.f;
        for(int i=0;i<8;++i){
            float p=noise(u,v);
            strata+=amp*(.32f-abs(p));
            float t=1.86f*u-.76f*v+53.1f;v=.76f*u+1.86f*v+9.25f;u=t;amp*=.482f;
        }
        float rock=fbm(x/32+z/68,z/117-x/90,6);
        float glacial=ss(-605,-40,a+distortion*190);
        return a+(strata+59*distortion+28*alternate+12*rock)*(.33f+.67f*glacial);
    }
    float altitude(float x,float z){
        if(z<140)return ridgeHeight(x,z);
        if(z>1000)return range(x,z);
        return smoother(ridgeHeight(x,z),range(x,z),56);
    }
    inline float px(float x,int j){return x/step[j]+nx*.5f;}
    void build(){
        float z=-165;
        for(int j=0;j<nz;++j){
            float d=du*(z+origin); zs[j]=z;step[j]=d;
            for(int i=0;i<nx;++i){
                Rock& p=map[j*nx+i];
                p.y=altitude((i-nx*.5f)*d,z);
                p.umbra=p.y;
            }
            z=(z+origin)*k-origin;
        }
        for(int j=nz-2;j>=0;--j){
            float dz=zs[j+1]-zs[j];
            for(int i=0;i<nx;i++){
                Rock& p=map[j*nx+i];
                float u=px((i-nx*.5f)*step[j]+sx*dz,j+1);
                int a=clip(u,0,nx-2);
                Rock* q=&map[(j+1)*nx+a];
                p.umbra=max(p.y,mix(q[0].umbra,q[1].umbra,u-a)-sy*dz);
            }
        }
        for(int j=4;j<nz-4;j++)for(int i=4;i<nx-4;i++){
            Rock& p=map[nx*j+i];float z=zs[j],x=(i-nx*.5f)*step[j];
            float dx=((&p)[1].y-(&p)[-1].y)/step[j]*.5f;
            float dz=((&p)[nx].y-(&p)[-nx].y)/(zs[j+1]-zs[j-1])-dx*x/(z+origin);
            float dx2=((&p)[4].y-(&p)[-4].y)/step[j]*.125f;
            float dz2=((&p)[4*nx].y-(&p)[-4*nx].y)/(zs[j+4]-zs[j-4])-dx2*x/(z+origin);
            float concave=((&p)[4].y+(&p)[-4].y+(&p)[4*nx].y+(&p)[-4*nx].y-p.y*4)/step[j];
            float ao=clip(1-.058f*concave,.54f,1.07f);
            V n=unit(V(-dx,1,-dz)),m=unit(V(-dx2,1,-dz2));
            float strata=fbm(x*.06f+z*.12f,p.y*.17f-x*.042f+z*.076f,4);
            float stain=noise(x*.088f+43,z*.081f);
            float shelf=noise(x*.016f+24,z*.015f);
            float ice=ss(.58,.685,.56f*n.y+.44f*m.y-.063f*strata+.051f*stain+.15f*shelf+.06f*ss(-150,500,p.y));
            V snow=V(.86,.937,1.0)*(.94f+.06f*stain+.02f*strata);
            V rock=V(.159,.129,.12)*clip(1-.43f*strata-.26f*stain+.1f*shelf,.13f,1.82f);
            V alb=mix(rock,snow,ice);
            V N=unit(mix(n,m,.18f+ice*.46f));
            float skylight=max(.11f,N.y*.84f+.23f-N.x*.13f);
            V fill=V(.187f,.298f,.475f)*skylight*ao*ao+V(.023f,.035f,.057f)*ao;
            float direct=ss(3.6f+step[j]*1.8f,0,p.umbra-p.y);
            float bounced=ss(95,0,p.umbra-p.y);
            float key=(max(0.f,dot(N,sun))+.034f*ice)*direct;
            p.c=alb*(fill+V(6.8f,3.2f,1.65f)*(key+.028f*bounced*ao));
        }
    }
    struct Flight{
        float x,y,z,f,cy;
    };
    Flight camera(float t){
        return {224-208*t-217*t*t,67+50*t+24*ss(.36,.82,t),-153+371*t,W*.928f,H*(.521f+.062f*t)};
    }
    float solar(const Flight& a){
        if(control)return 0;
        float gap=1e6f;
        for(int j=4;j<nz-4;++j){
            float d=zs[j]-a.z;
            if(d<2)continue;
            float u=px(a.x+sx*d,j);
            int i=int(u);
            if(i<0||i>=nx-1)continue;
            Rock* r=&map[nx*j+i];
            gap=min(gap,sy-(mix(r[0].y,r[1].y,u-i)-a.y)/d);
        }
        return ss(-.013f,.008f,gap);
    }
    V sky(float u,float v,float t,float sunvis){
        float r2=sq(u-sx)+sq(v-sy);
        V c=mix(V(1.58f,.616f,.278f),V(.058f,.128f,.351f),ss(.018f,.35f,v));
        float hx=(u+.08f*t)/(v+.27f),hy=.91f/(v+.27f);
        float cirrus=ss(-.2f,1.2f,fbm(hx*2+12,hy*8-33+.61f*fbm(hx*2,hy*3,3),6)+.45f*noise(hx*6,hy*50));
        c=mix(c,V(1.32f,.87f,.62f),cirrus*.57f);
        c+=V(1.f,.595f,.279f)*(.018f/(r2+.004f));
        c+=V(3.6f,2.1f,1.19f)*ss(.0072f,.0054f,sqrt(r2))*12;
        return c;
    }
    // Integrate in the viewing frustum, then interpolate the integral right at
    // the visible terrain. Highlights cannot leak over a nearer silhouette.
    struct Fog {
        V radiance=0;
        float trans=1;
        Fog lerp(Fog b,float t)const{return {mix(radiance,b.radiance,t),mix(trans,b.trans,t)};}
    };
    static constexpr int planes=143;
    static constexpr float fogBase=18, fogK=1.042f;
    struct Column {
        int h; vector<Fog> g;
        Column(int h):h(h),g(planes*h){}
        Fog eval(float s,float y)const{
            int i=clip(s,0,planes-2),j=clip(y,0,h-2);
            const Fog* p=&g[i*h+j];
            return p->lerp(p[1],y-j).lerp(p[h].lerp(p[h+1],y-j),s-i);
        }
    };
    // Three domains share light and extinction: spindrift, valley stratus,
    // and the torn banner of vapour streaming past the high summit.
    void wind(Column& strip, float u, float t, Flight a,int spacing){
        int j=4;
        float d0=0;
        for(int b=1;b<planes;++b){
            float d1=(d0+fogBase)*fogK-fogBase;
            float d=(d0+d1)*.5f,dz=d1-d0;
            d0=d1;
            float x=a.x+u*d,z=a.z+d;
            while(j<nz-6&&zs[j+1]<z)j++;
            float pix=px(x,j);int i=clip(pix,4,nx-6);
            auto r=&map[nx*j+i];
            float ground=mix(r->y,r[1].y,pix-i),shade=mix(r->umbra,r[1].umbra,pix-i);
            float down=x-(132-.45f*z+9*fbm(z*.017f,22,4));
            float cap=74+.011f*z-.00074f*sq(z-8)+13*fbm(z/110,18,4);
            float roll=fbm(x*.008f-t*.86f,z*.007f-t*.22f,4);
            float patch=fbm(x*.041f-t*4.8f,z*.068f-.92f*t,4);
            float capTop=cap+6+down*.075f+patch*5.1f+roll*6;
            float lowTop=-128+124*roll+33*patch;
            float alpineTop=494+47*roll;
            float plume=ss(-6,2,down)*ss(72,12,down)*ss(79,25,abs(z+40))*ss(.019f,.135f,t);
            float valley=ss(244,690,z);
            float summit=ss(1400,1780,z)*ss(2310,1960,z)*ss(-223,-68,x)*ss(700,43,x);
            float haze=(.000071f+.000023f*ss(390,0,ground))*(1-.288f*ss(3500,7000,z));
            if(control){plume=valley=summit=0;haze=.00013f;}
            for(int l=0;l<strip.h;++l){
                Fog p=strip.g[(b-1)*strip.h+l];
                float v=(a.cy-l*spacing)/a.f;
                float y=a.y+d*v;
                float direct=control?0:ss(-4,10,y-shade);
                float cone=1.f/(.015f+sq(u-sx)+sq(v-sy));
                float density=0;
                if(plume>0&&abs(y-capTop)<27){
                    V q=V((x-123*t)*.122f,y*.196f,(z-24*t)*.152f);
                    q.y+=.68f*noise3(q*.61f);
                    float ice=fbm3(q,4,.56f);
                    float strike=1-abs(y-capTop-ice*6)/(10+down*.055f);
                    // An oblique shear layer tears a brief opening through the
                    // spindrift. Advect it with the same ice, in world space.
                    float seam=82.f+.28f*(162.f-x+123*t)+.054f*(z+90.f-24*t);
                    float cut=ss(7.6f,1.38f,abs(y-seam+2.24f*ice+1.06f*patch));
                    density+=.054f*plume*ss(-.14f,.67f,strike+ice)*(1-.91f*cut);
                }
                if(valley>0&&y<lowTop+93){
                    V q=V((x-105*t)*.012f,y*.014f,(z+40*t)*.011f);
                    float s=fbm3(q,4,.53f);
                    float cloud=ss(68,-71,y-lowTop-s*80);
                    density+=.0057f*valley*cloud*ss(-1.f,.52f,s+.23f*roll);
                }
                if(summit>0&&abs(y-alpineTop)<110){
                    V q=V((x-153*t)*.018f,y*.03f,(z+47*t)*.023f);
                    float s=fbm3(q,4,.53f);
                    density+=.0051f*summit*ss(81,9,abs(y-alpineTop-s*49))*ss(-.13f,.88f,s+.35f*roll);
                }
                float air=haze*ss(1540,256,y);
                float sum=density+air+1e-9f;
                float change=1-expf(-dz*sum);
                V ambient=V(.24f,.354f,.552f);
                float key=direct*(air*(.34f+.065f*cone)+density*(.68f+.081f*cone))/sum+.13f*plume*density/sum;
                V c=ambient+V(1,.542f,.244f)*key;
                p.radiance+=c*(p.trans*change);
                p.trans*=1-change;
                strip.g[b*strip.h+l]=p;
            }
        }
    }
    static V grade(V c){
        c*=.88f;
        c=(c*(c*1.72f+V(.095f)))/(c*(c*1.74f+V(.65f))+V(.175f));
        return root(vmax(c,0));
    }
    void draw(int frame) override{
        float t=frame/143.f;
        Flight a=camera(t);
        float solarVisibility=solar(a);
        
        Frame film(W,H); vector<float> disparity(W*H,0);
        int samples=W>750?4:3;
        int spacing=std::max(2,W/288);
        Column left(H/spacing+3),right(H/spacing+3);
        wind(right,-.5f*W/a.f,t,a,spacing);
        int j0=4;while(zs[j0]<a.z+1)j0++;
        for(int xi=0;xi<W;++xi)for(int sample=0;sample<samples;++sample){
            if(xi%spacing==0&&sample==0){
                std::swap(left,right);
                wind(right,(xi+spacing-W*.5f)/a.f,t,a,spacing);
            }
            float sub=(sample+.5f)/samples;
            float fx=((xi%spacing)+sub)/spacing;
            auto light=[&](V c,float y,float dist){
                float s=min(planes-1.001f,logf(1+dist/fogBase)/logf(fogK));
                float fy=y/spacing;
                Fog p=left.eval(s,fy).lerp(right.eval(s,fy),fx);
                return c*p.trans+p.radiance;
            };
            Flight p=camera(t+(sub-.5f)*.053f/143);
            float u=(xi+sub-.5f*W)/p.f;
            float v0=frac(.5f+sub*(samples==4?3:2));
            int hi=H-1;
            float last=1e8f,lz=0;
            V lc=0;
            for(int j=j0;j<nz-4&&hi>=0;++j){
                float d=zs[j]-p.z;if(d<1)continue;
                float x=p.x+u*d;
                float b=px(x,j);
                int i=int(b);
                if(i<4||i>=nx-5)continue;
                auto r=&map[nx*j+i];float q=b-i;
                float h=mix(r[0].y,r[1].y,q);
                float y=p.cy-p.f*(h-p.y)/d;
                V c=mix(r[0].c,r[1].c,q);
                while(hi>=0&&hi+v0>=y){
                    float m=sat((hi+v0-y)/max(1e-5f,last-y));
                    float z=mix(d,lz,m);
                    V shade=mix(c,lc,m);
                    float wy=p.y+(p.cy-hi-v0)*z/p.f, wx=p.x+u*z,wz=p.z+z;
                    float rift=fbm((wx+.42f*wz)*.35f,(wy-.14f*wx+.11f*wz)*.73f,3,.61f);
                    float seam=noise((wx+.39f*wz)*.26f,(wy+.197f*wx-.29f*wz)*.48f);
                    shade*=clip(1+(rift*.168f+seam*.251f)*(.59f+.4f*ss(.40f,.08f,shade.z)),.33f,1.66f);
                    film(xi,hi)+=light(shade,hi+v0,z);
                    disparity[xi+hi*W]+=1.f/z;
                    hi--;
                }
                last=y;lc=c;lz=d;
            }
            for(;hi>=0;--hi){
                float v=(p.cy-hi-v0)/p.f;
                film(xi,hi)+=light(sky(u,v,t,solarVisibility),hi+v0,8100);
            }
        }
        // Integrate a short shutter along the actual projected displacement of
        // each patch of rock. Scatter rather than darkening uncovered edges.
        Flight open=camera(t-.197f/143),close=camera(t+.197f/143);
        Frame smear(W,H);
        vector<float> mass(W*H,0.f);
        for(int y=0;y<H;++y)for(int x=0;x<W;++x){
            int index=x+y*W;
            float k=disparity[index]/samples;
            float du=((x-W*.5f)*(close.z-open.z)-(close.x-open.x)*a.f)*k;
            float dv=((y-a.cy)*(close.z-open.z)+(close.y-open.y)*a.f)*k+close.cy-open.cy;
            int half=min(56,int(max(abs(du),abs(dv))*.74f));
            float w=1.f/(2*half+1);
            V c=film.px[index]*w;
            for(int n=-half;n<=half;++n){
                float xx=x+n*w*du,yy=y+n*w*dv;
                if(xx<0||xx>=W-1||yy<0||yy>=H-1)continue;
                int i=int(xx)+W*int(yy);
                float q=xx-int(xx),r=yy-int(yy);
                auto emit=[&](int j,float a){smear.px[j]+=c*a;mass[j]+=w*a;};
                emit(i,(1-q)*(1-r));emit(i+1,q*(1-r));emit(i+W,(1-q)*r);emit(i+W+1,q*r);
            }
        }
        for(int y=0;y<H;++y)for(int x=0;x<W;++x){
            float u=(x-W*.5f)/a.f,v=(a.cy-y)/a.f;
            float dist2=sq(u-sx)+sq(v-sy);
            float weight=mass[x+y*W];
            V c=(weight>.21f?smear(x,y)/weight:film(x,y))/float(samples);
            float glare=.0045f/(dist2+.00053f);
            float blades=0;
            for(int i=0;i<5;++i){
                float b=PI*.2f*i+.11f;
                float delta=abs((u-sx)*sin(b)+(v-sy)*cos(b));
                blades+=.00035f/(.00003f+dist2+delta*1.48f);
            }
            c+=V(1,.566f,.235f)*(glare+blades)*solarVisibility;
            float falloff=1.f-.93f*(u*u+v*v);
            film(x,y)=grade(c*falloff*(1-.15f*solarVisibility));
        }
        film.write(.012f,frame);
    }
};
