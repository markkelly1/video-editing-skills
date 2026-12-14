// Open sea. The high island ridges and three distant banks all have different
// parallax. Slightly different pigments and line weights send the cuts back.
float seaLevel(float x,float z,float q){
    return -4.073f+.288f*sn(x*1.15f+.729f*z-3.71f*q)+.175f*sn(z*1.931f-q*3.516f+.853f*x)+.113f*sn(x*3.585f+z*3.831f-6.94f*q);
}
void pine(Stage&s,V base,float h,float blow,bool foreground,int seed,float q){
    int trunk=foreground?Root:Tree, needles=foreground?Needle:Tree;
    V c=foreground?rgb(0x332832):rgb(0x344858);
    auto stem=[&](float t){
        V knots[]={{0,0,0},{.088f,.203f,.028f},{.174f,.437f,-.045f},{.023f,.609f,.064f},{-.055f,.799f,0},{-.258f,.925f,.048f},{-.412f,1,.063f}};
        V v=cat(t*6,knots);
        return base+V(v.x*blow+.009f*t*sn(4.17f*q),v.y,v.z)*h;
    };
    cord(s,stem,h*.064f,h*.008f,c,trunk,31,10);
    int branches=foreground?16:9;
    for(int j=0;j<branches;j++){
        float u=.341f+.61f*j/float(branches-1);
        V start=stem(u);
        float side=j%3==0?.531f:-1.f;
        float width=.249f+.327f*noise(j,seed);
        V end=start+V(width*side*blow,.076f+.126f*noise(seed,j),randpm(j,seed+41)*.208f)*h;
        end.x+=h*.016f*sn(4.32f*q+j);
        auto limb=[&](float t){return offset(start,end,-Y,t,.081f*h)+Z*(.036f*sn(t*pi)*h*randpm(j,83));};
        cord(s,limb,h*.022f,h*.003f,c,trunk,10,6);
        for(int m=0;m<4;m++){
            float z=.496f+m*.161f;
            V tip=limb(z)+V(.077f*side,.04f+.085f*noise(j,m,seed),.061f*randpm(j,seed,m))*h;
            s.stick(limb(z),tip,.007f*h,c,trunk,5);
            float r=h*(.048f+.069f*noise(m,j,seed));
            V col=foreground?mix(rgb(0x0d2630),rgb(0x284549),noise(j,m,161)):mix(rgb(0x314253),rgb(0x4d6873),noise(j,m,161));
            orb(s,tip,V(1.247f,.438f,.89f)*r,col,needles,10,pose({},0,0,.112f*side));
            if(foreground)for(int i=0;i<23;i++){
                V p=tip+V(randpm(i,j,m),.236f*randpm(i,m,j),.726f*randpm(m,i,j))*r;
                V a=V(side*.614f+randpm(i,17),.482f+.314f*randpm(i,67),randpm(j,i)*.479f);
                V b=p+a*(r*(.623f+.381f*sn(j+i)))+X*(.017f*sn(q*6+i+j));
                cord(s,[&](float t){return offset(p,b,Y,t,r*.079f);},r*.086f,.001f,i%6?col:rgb(0x57715b),needles,3,4);
            }
        }
    }
}
void FrameShot::world(){
    V eye=s.cam.f.p;
    auto skyPoint=[&](float a,float elev,float radius){return eye+yaw(V(0,elev*radius,-radius),-a);};
    s.grid(91,24,Sky,[&](float u,float v){
        float a=-1.37f+2.54f*u,e=-.963f+1.431f*v;
        return Point(skyPoint(a,e,440),gold,a,e);
    });
    float az=.134f,el=.092f;
    orb(s,skyPoint(az,el,374.f),V(1,1,1)*19.7795f,rgb(0xffdb87),Moon,76);
    for(int i=0;i<68;i++){
        float a=randpm(i,301)*.82f+.006f*q,elev=-.042f+noise(i,77)*.267f;
        float w=.043f+.231f*noise(i,888),th=.0007f+.0094f*sq(noise(i,8889));
        V col=i%3?rgb(0xeccdae):rgb(0xb8bbb3);
        s.grid(19,3,Cloud,[&](float u,float v){
            float h=powf(max(.0001f,sn(pi*u)),.728f);
            float a0=a+u*w;
            float e=elev+(.767f+.167f*sn(19*u+i)+.076f*sn(47*u+i))*h*th*(v-.31f)+.004f*sn(9*a0+i);
            return Point(skyPoint(a0,e,317.1f+.318f*i),col,a0,e);
        });
    }
    for(int i=0;i<4;i++){
        float z=-95+21.5f*i;
        V col=i==0?rgb(0x99b2b0):i==1?rgb(0x7898a1):i==2?rgb(0x577c8e):rgb(0x385d79);
        s.grid(1213,12,Hills,[&](float u,float v){
            float x=-349.f+666.f*u;
            float m=sn(x*.147f+3.2f*i)+.57f*sn(x*.339f+2.18f*i)+.397f*sn(x*.062f+2.51f);
            float depth=z+1.972f*sn(.321f*x+i)+.431f*n2(x*.83f,i);
            float peak=(4.12f-1.416f*i)+(2.917f-.578f*i)*m+(.965f-.116f*i)*fb(.474f*x,31.7f*i);
            peak-=2.272f*g(x,3,8.46f);
            if(i==3)peak-=1.268f;
            float h=mix(-8.673f,max(-4.7f,peak),v);
            return Point(V(x,h,depth+1.53f*(1-v)),col,x,v);
        });
    }
    s.grid(63,10,Sea,[&](float u,float v){
        float x=-339.f+612.f*u,z=-9.4f-180.f*v;
        return Point(V(x,-4.662f,z),lake,x,z);
    });
    s.grid(273,173,Sea,[&](float u,float v){
        float x=fx-49+71*u,z=7.19f-95.1f*sq(v);
        return Point(V(x,seaLevel(x,z,q),z),lake,x,z);
    });
    // Slivers on the water above the troughs.
    for(int i=0;i<340;i++){
        float x=-31.72f+46.11f*noise(i,87)+q*.346f,z=-1.338f-18.16f*noise(i,36);
        if(abs(x-fx)>16.f)continue;
        float span=.24f+2.118f*sq(noise(i,537));
        brush(s,[&](float u){
            float a=x+u*span;return V(a,seaLevel(a,z,q)+.067f,z+.138f*sn(4.2f*u+i));
        },.0071f+.017f*noise(i,141),i%6?ivory:gold,Etch,9);
    }
    for(int j=0;j<3;j++) {
        float x0=j==0?-.13f:j==1?-23.4f:19.18f;
        float z0=j==0?-14.8f:j==1?-22.9f:-16.13f;
        if(abs(x0-fx)>24)continue;
        V c=j==0?rgb(0x44576a):rgb(0x52697a);
        s.grid(77,14,Skerry,[&](float u,float v){
            float x=-5.72f+11.49f*u;
            float r=2.967f*g(x,0,3.64f)+.788f*g(x,-1.8f,1.99f)+.113f*sn(9*x)+.328f*fb(x*3,j*11);
            return Point(V(x+x0,-4.836f+r*v,z0+.48f*sn(4*x)+1.447f*(1-v)),c,x,v);
        });
        for(int i=0;i<7;i++){
            float x=-2.64f+.868f*i;
            float y=-4.968f+2.967f*g(x,0,3.64f)+.788f*g(x,-1.8f,1.99f);
            pine(s,V(x0+x,y,z0),.582f+noise(i,j)*.864f,.8f,false,i+7*j,q);
        }
        if(j==0){
            V p(x0-1.067f,-1.593f,z0-.064f);
            for(int k=0;k<3;k++){
                float h=k*.656f,r=1.174f-.211f*k;
                box(s,p+Y*(h+.301f),V(r*.556f,.407f,r*.463f),rgb(0x634847),Roof);
                for(int m:{-1,0,1}){
                    box(s,p+V(m*r*.324f,h+.21f,r*.478f),V(.082f,.119f,.011f),gold,Tree);
                    box(s,p+V(m*r*.324f,h+.21f,r*.504f),V(.011f,.119f,.011f),sepia,Tree);
                }
                for(int m=0;m<5;m++)box(s,p+V((m-2)*r*.259f,h+.211f,r*.535f),V(.029f,.289f,.034f),rgb(0x392834),Tree);
                for(int m=0;m<3;m++)box(s,p+V(0,h-.024f+m*.175f,r*.512f),V(r*.601f,.013f,.021f),rgb(0x392834),Tree);
                s.grid(35,9,Roof,[&](float u,float v){
                    float a=tau*u;float d=1/max(abs(sn(a)),abs(cs(a)));
                    return Point(p+orient(a,h+.481f+.328f*v+.312f*sq(1-v)*(d-1),r*d*(1-.574f*v)),rgb(0x263748),u,v);
                },true);
            }
            cylinder(s,p+Y*1.982f,p+Y*2.883f,.047f,.014f,ink,Roof,10);
            for(int j=0;j<4;j++)orb(s,p+Y*(2.268f+.122f*j),{.093f,.033f,.093f},ink,Roof,9);
        }
    }
    if(fx>-1.7f)pine(s,V(8.912f,.026f,-.981f),2.583f,1.16f,true,541,q);
}
void FrameShot::squall(){
    // Periods wrap well outside the image. All rain is in world space.
    // The running stride, the wave and the exposure ramp use the same clock.
    V e=s.cam.f.p;
    for(int i=0;i<3341;i++){
        float v=.82f+.371f*noise(i,93);
        float x=frac(noise(i,13)+q*6.42f*v/54.f)*54.f-35.f;
        float y=frac(noise(i,14)-q*7.83f*v/16.f)*16.f-7.63f;
        float z=noise(i,15)*24.f-20.67f;
        V p(x,y,z);
        V screen=s.cam.screen(p);
        if(screen.z>.384f||screen.x<-.11f*s.W||screen.x>s.W*1.07f||screen.y<-.191f*s.H||screen.y>s.H*1.09f)continue;
        float len=(.293f+.41f*noise(i,12))*v;
        V delta=V(.457f+.031f*sn(.7f*q+i),-1,-.158f)*len;
        float r=.0023f+.0029f*noise(i,17);
        V c=i%4==0?rgb(0x1c3858):i%4==1?pale:paper;
        s.stick(p,p+delta,r,c,Rain,4);
    }
}
