// The pair of carved carp live on two half-bezels, each bonded to the stop ring.
// Coordinates run across the ring (u), then up along the fish's spine (v).
enum Pigment { ebony, pearl, leaf, vermilion, pupil, etch };
struct Relief { float d=1, ridge=0; Pigment pigment=ebony; };
float spine(float v){return .477f+.077f*sn((v-.421f)*5.8f)+.069f*sn((v-.61f)*10.43f);}
Relief carve(float u,float v,int side){
    Relief a;
    if(v<.004f||v>.996f)return a;
    float x=u-spine(v);
    auto cut=[&](float d,Pigment p,float z){
        a.d=min(a.d,d);
        if(d<.012f) {
            a.pigment=d<-.009f ? p : d<-.003f ? leaf : d<.006f ? etch : ebony;
            a.ridge=z*S(.063f,-.077f,d);
        }
    };
    auto ribbon=[&](float y,float y2,float mid,float end,float bend,float width,Pigment p,float z){
        float k=sat((v-y)/(y2-y)), f=sn(pi*k);
        float xc=mix(mid,end,k)+bend*f;
        float d=max(abs(u-xc)-width*powf(pos(f),.788f),max((y-v)*2,(v-y2)*2));
        cut(d,p,z);
        if(d<-.009f){
            float r=(u-xc)/(width*f+.035f);
            if(abs(r+.15f)<.042f||abs(r-.49f)<.036f)a.pigment=leaf;
            if(d<-.021f && abs(r+.62f)<.054f && k<.71f)a.pigment=vermilion;
        }
    };
    for(int s:{-1,1}){
        ribbon(.035f+.041f*(s==1),.363f,.5f+s*.407f,spine(.363f),-.111f+.052f*s,.094f,pearl,.62f);
        ribbon(.179f,.337f,.41f+s*.199f,spine(.337f),-.053f*s,.052f,leaf,.48f);
        ribbon(.351f,.497f,.371f+.238f*s,spine(.497f),s*.021f,.061f,leaf,.51f);
        ribbon(.451f,.719f,.473f+s*.442f,spine(.719f)+s*.112f,s*.037f,.078f,pearl,.72f);
    }
    float l=sat((v-.275f)/.637f),width=.356f*powf(pos(sn(pi*l)),.51f)*(.21f+.84f*l);
    float d=max(abs(x)-width,max(.275f-v,v-.912f)*2.5f);
    cut(d,pearl,1);
    if(d<-.009f){
        // Each scale is cut lightly over the mosaic. The fissures continue across rows.
        float gill=v-.715f+.531f*sq(x);
        if(gill<-.012f){
            float t=(v-.279f)*22,scale=frac(t);
            float arc=abs(saw(x*9+.5f*floorf(t)));
            if(abs(scale-.23f-arc*arc*2.12f)<.033f)a.pigment=leaf;
            if(abs(x)<.019f&&v>.389f)a.pigment=leaf;
            if(side==0&&abs(x+.062f+.096f*sn(21.f*v))<.088f*(.60f+.38f*sn(33*v))&&v>.461f)a.pigment=vermilion;
        }
        if(abs(gill)<.009f)a.pigment=leaf;
        if(abs(gill+.004f)<.0027f)a.pigment=etch;
        float cap=rad(x+.02f*sn(v*51),(v-.815f)*3.05f);
        if(cap<.112f+.017f*sn(37*x+v*14))a.pigment=vermilion;
        if(side==1 && gill<-.011f && sn(x*17+sn(25*v)*3)>-.28f)a.pigment=leaf;
        float eye=rad(abs(x)-.119f,(v-.841f)*3.11f);
        if(eye<.043f)a.pigment=leaf;
        if(eye<.031f)a.pigment=pupil;
        if(rad(abs(x)-.126f,(v-.846f)*3.11f)<.009f)a.pigment=pearl;
    }
    // Two curved whiskers. Gold trailing bubbles give way to black.
    for(int s:{-1,1}){
        if(v>.831f&&v<.907f){
            float k=lin(.831f,.907f,v);
            if(abs(x-s*(.291f-.223f*k+.045f*sn(pi*k)))<.007f)a.pigment=leaf;
        }
    }
    for(int i=0;i<3;i++){
        float q=rad(u-.46f-.079f*cs(4.2f*i),(v-.942f-.019f*i)*3.1f);
        if(q<.028f-.005f*i)a.pigment=leaf;
    }
    return a;
}
V paste(float u,float v,bool control,float& thin,int plate) {
    Relief a=carve(u,v,plate);
    V black=rgb(0x06060a);
    if(control)return a.pigment==pearl?shell:a.pigment==vermilion?red:a.pigment==leaf?gold:black;
    u+=.7351f*plate;v+=.9373f*plate;
    float sweep=tex(u*9,v*4)*.118f+.079f*tex(u*37,v*41);
    float stain=tex(u*113,v*149);
    float warp=tex(7*u,12*v,62);
    auto mosaic=broken(u*10.49f+.19f*warp,v*29.41f+.127f*warp);
    if(a.pigment==pearl){
        float gap=mosaic.gap;
        if(mosaic.cell<.47f){
            auto small=broken(2.147f+u*19.72f-v*13.16f,-3.824f+v*48.53f+u*3.71f);
            gap=min(gap,small.gap*.871f+.023f);
        }
        V base=mix(rgb(0xc89051),rgb(0xfff8e6),.40f+.68f*mosaic.cell);
        base*=.954f+.044f*stain;
        float seam=S(.017f,.111f,gap+.029f*stain);
        float sand=S(-.047f,.012f,a.d+.022f*tex(21*u,41*v)+.016f*stain);
        V under=mix(rgb(0x41150e),ochre,S(.015f,.105f,gap)*.63f);
        thin=.037f*seam;
        return mix(under,base,seam*(1-.877f*sand));
    }
    if(a.pigment==leaf){
        V c=gold*(.837f+.181f*tex(u*81,v*93)+.157f*stain);
        if(mosaic.gap<.091f&&mosaic.cell<.42f)c=brown;
        return c;
    }
    if(a.pigment==vermilion)
        return mix(rgb(0x770808),cinnabar,S(-.154f,.083f,sweep-.022f));
    if(a.pigment==etch)return rgb(0x2d0f0a);
    if(a.pigment==pupil)return rgb(0x080408);
    float glaze=S(.063f,.003f,a.d);
    float torn=S(.085f,.144f,sweep+.023f*stain+.047f*tex(u*31,v*34));
    return mix(mix(black,rgb(0x741204),glaze*.77f),gold*(.802f+.151f*stain),torn*glaze);
}
struct Ground {
    struct Chip{V c;float thin=0.f;};
    constexpr static int width=512,height=1280;
    vector<Chip> plane[2];
    Ground(bool control){
        for(int side=0;side<2;side++){
            auto& a=plane[side];a.resize(width*height);
            for(int y=0;y<height;y++)for(int x=0;x<width;x++){
                Chip& h=a[y*width+x];
                h.c=paste(float(x)/(width-1),float(y)/(height-1),control,h.thin,side);
            }
        }
    }
    V sample(float u,float v,float side,float& thin)const{
        float x=sat(u)*(width-1),y=sat(v)*(height-1);
        int i=min(int(x),width-2),j=min(int(y),height-2);
        float fx=x-i,fy=y-j;
        const auto* p=&plane[side>0][j*width+i];
        auto row=[&](const Chip* q){return Chip{mix(q[0].c,q[1].c,fx),mix(q[0].thin,q[1].thin,fx)};};
        auto a=row(p),b=row(p+width);
        thin=mix(a.thin,b.thin,fy);
        return mix(a.c,b.c,fy);
    }
};
