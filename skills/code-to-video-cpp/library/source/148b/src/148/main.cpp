#include "studio.hpp"
// A neutral nacre shell exposed under two separate banks of gelled strip lights.
struct Jewel: Studio {
    float f,lift,angle,pitch,zoom;
    M eye;
    Placement stage;
    V bead;
    Jewel(int w,int h,float time):Studio(w,h),f(time){
        lift=quint(12,89,f);
        angle=.005f+.017f*bell((f-16)/5)+1.97f*lift+.052f*bell((f-88)/6)-.039f*ease(97,133,f);
        pitch=.73f-.19f*ease(1,105,f)+.079f*ease(103,163,f);
        zoom=1.174f-.185f*ease(32,80,f);
        float orbit=-.66f+.92f*ease(-16,167,f);
        eye=rx(pitch)*ry(orbit);
        V centre(0,116*lift,138-34*lift);
        stage={eye,eye*(-centre)*zoom};
        for(int j=0;j<2;j++){
            float s=j==0?-1:1;
            V L=norm(V(s,.48f+.096f*s,.87f-.17f*s));
            V U=norm(cross(Y,L)),T=cross(L,U);
            keys[j]={U,T,L};
        }
    }
    V axis(V p)const{return stage(p*zoom);}
    // Twenty-one radiating folds cross finer growth bands. The lip is cut
    // through both surfaces, with a narrow return joining their two perimeters.
    void valve(bool upper){
        M rot=rx(upper?-angle:0);
        auto shell=[&](float u,float r,float side){
            float a=2*u-1,theta=2.46f*a,sign=upper?1:-1;
            float groove=TAU*(10.65f*a+.048f*sinf(8*a)+.023f*sinf(7*r+2*a));
            float rib=.5f+.5f*cosf(groove);
            float rim=1.f+.023f*(rib*2-1)+.0024f*sinf(8*groove);
            float x=260*sinf(theta)*r*rim+91*a*sq(1-r);
            float z=133*(1+cosf(theta))*r*rim;
            float bowl=68*powf(max(0.f,sinf(PI*r)),.87f)*(1-.96f*powf(fabsf(a),3));
            float ripple=(8.6f+4.35f*side)*(rib-.48f)*sinf(PI*r);
            float y=bowl+ripple+(1+side)*3.24f;
            float lip=8*(rib-.5f)*r*r*r+.48f*sinf(3*groove)*r;
            return axis(rot*V(x,sign*y+lip,z));
        };
        for(float side:{-1.f,1.f}){
            auto surf=[&](float u,float v){return shell(u,v,side);};
            skin(530,88,1,surf,[&](float u,float v,V){return V(u,v,side);});
        }
        auto edge=[&](float a,float b,V){return V(a,1.f,-1.f+2*b);};
        skin(552,4,1,[&](float u,float v){return shell(u,1.f,2*v-1);},edge);
        for(float left:{0.f,1.f})
            skin(55,4,1,[&](float u,float v){return shell(left,u,2*v-1);},edge);
    }
    float shadeMap(int j,V p,float spread=2.5f)const{
        V a=keys[j].inv(p);float u=.5f*sw+a.x*scale,v=.5f*sh-a.y*scale;
        const auto& z=j?second:shadow;
        if(u<28||v<28||u>=sw-28||v>=sh-28)return 0;
        float occ=0;
        for(int k=0;k<64;k+=3){
            V o=disk.off[k]*(spread*scale);float h=z[int(v+o.y)*sw+int(u+o.x)]-a.z;
            occ+=ease(1.f,9.f,h);
        }
        return occ/22;
    }
    void layout(){
        valve(false);valve(true);
        float x=-10+12*lift+5*bell((f-78)/11);
        bead=axis({x,-10,121+12*lift});
        oval({eye,bead},V(57*zoom),V(1),2,118,76);

    }
    V expose(V p,Hit s,int x,int y)const{
        const V hot(1,.046f,.068f),cool(.018f,.348f,1);
        if(!s.id){
            float q=bell((p.y+71)/203);
            V c=V(12,7,24)+V(48,2,18)*bell((p.x+330)/312)*q+V(3,26,50)*bell((p.x-333)/320)*q;
            return c;
        }
        V n=norm(s.n);if(n.z<0)n=-n;
        V d=stage.r.inv(p-stage.p)/zoom;
        float occ=ambient(x,y,n,p.z,29);
        V irradiance(.003f,.002f,.009f);
        float rim=1-sat(n.z);
        V reflected=n*(2*n.z)-Z;
        for(int j=0;j<2;j++){
            V L=keys[j].z;
            float theta=dot(n,L);
            float vis=1-shadeMap(j,p,s.id==1?5.6f:3.5f);
            V filter=j?cool:hot;
            float k=powf(sat((theta+.12f)/1.12f),1.13f);
            float gradient=j?ease(-105,115,p.x):ease(112,-123,p.x);
            V q=keys[j].inv(reflected);
            float glow=powf(sat(q.z),s.id==2?16:24);
            float strip=powf(sat(q.z),6)*bell(q.x/.092f)*bell(q.y/.43f);
            irradiance+=filter*(k*(.039f+1.03f*gradient)*(.29f+.71f*vis));
            if(s.id==1)irradiance+=filter*(.117f*gradient*(.28f+.72f*sat(n.z)));
            if(s.id==2){
                irradiance+=filter*(.43f*glow+1.7f*strip)*vis;
                irradiance+=V(1.13f)*strip*vis;
            }else{
                irradiance+=filter*(.12f*glow+.37f*strip)*vis;
                irradiance+=V(.12f)*strip*vis;
            }
        }
        float shine=powf(sat(dot(reflected,norm(V(.05f,.86f,.51f)))),27);
        if(s.id==2){
            irradiance+=V(.92f,.92f,.95f)*shine+V(.105f,.099f,.156f);
            float orient=dot(n,eye*Y);
            irradiance+=V(.076f,.126f,.16f)*sq(rim);
            irradiance+=V(.206f,.193f,.153f)*bell((orient-.45f)/.38f);
            irradiance+=V(.125f,.029f,.011f)*bell((orient+.65f)/.17f);
            irradiance=irradiance*(.64f+.36f*ease(-54,20,p.y-bead.y))*(1-.63f*sq(rim));
        }else{
            float u=s.c.x,v=s.c.y;
            float bands=sin(423*v+.73f*sinf(156*u)+.52f*sinf(61*v));
            float hair=cosf(974*u+3*sinf(v*32));
            float texture=1+.064f*bands+.033f*hair+.135f*(hash(int(u*2350),int(v*752))-.5f);
            float cavity=bell((len(p-bead)-57*zoom)/41);
            irradiance=irradiance*(texture*(1-.87f*cavity));
            irradiance+=V(.038f,.023f,.072f)*(shine+.58f*sq(rim));
            irradiance+=V(.009f,.004f,.012f)*(1-s.c.z)*.5f;
            if(s.c.z<-.95f){
                float local=.17f+.83f*ease(.015f,.84f,v);
                float contact=bell(d.x/89)*bell((d.z-126)/87)*ease(0,-33,d.y);
                irradiance=irradiance*local*(1-.67f*contact);
            }
        }
        irradiance=irradiance*(1-1.07f*occ);
        auto print=[](float q){return 258*sqrtf(max(0.f,1-expf(-q*2.16f)));};
        return {print(irradiance.x),print(irradiance.y),print(irradiance.z)};
    }
    void paint(){
        layout();
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            int i=y*w+x;img[i]=expose(pixel(x,y,hit[i].z),hit[i],x,y);
        }
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),n=atoi(argv[5]);
    for(int i=f;i<f+n;i++){
        bool motion=i>24&&i<82;
        Jewel s(2*w,2*h,i-(motion?.116f:0));
        s.paint();
        if(motion){
            Jewel late(2*w,2*h,i+.116f);late.paint();
            for(size_t j=0;j<s.img.size();j++)s.img[j]=mix(s.img[j],late.img[j],.5f);
        }
        s.write(2,2.6f);
    }
}
