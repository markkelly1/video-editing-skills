struct Studio {
    float travel;
    struct Boxes {float moving,silk,side,top,rim,room;};
    Boxes light(V p,V r,float fuzz=0)const{
        // A travelling double strip and two fixed flags on an open cyclorama.
        // Coordinates of the reflection on a soft box in front of the object.
        float za=.247f;
        float z=max(.11f,r.z),k=1-za*p.z;
        float x=p.x*za+r.x*k/z,y=p.y*za+r.y*k/z;
        float d=y+.097f*x-travel;
        float lit=S(.07f,.52f,r.z);
        float key=(.24f*g(d,.022f,.156f+fuzz)+.76f*band(d,.024f,.044f+fuzz))*lit;
        float silk=band(d+.098f,.006f,.014f+fuzz*.75f)*lit;
        float side=band(r.x+.565f-.175f*r.y,.052f,.243f+fuzz)*S(-.49f,.381f,r.z);
        float top=band(r.y-.64f+.145f*r.x,.048f,.179f+fuzz)*S(-.63f,.54f,r.z);
        float rim=band(r.x-.81f+.22f*r.y,.055f,.194f+fuzz)*S(-.53f,.045f,r.z);
        float room=.091f+.16f*(1+r.y)+.37f*pos(r.x)+.381f*band(r.z+.172f,.05f,.24f);
        return {key,silk,side,top,rim,room};
    }
    V rear(V p,V n,V v,float f)const{
        V r=refl(-v,n);
        float d=rad(p.x,p.y);
        float edge=1-sat(dot(v,n));
        V col=V(3,5,8)+V(5,4,16)*sq(d)+V(3,17,23)*edge;
        float key=band(r.x+.317f+.19f*r.y,.101f,.21f)*band(r.y-.252f,.39f,.484f);
        float side=band(r.x-.639f,.049f,.128f)*band(r.y+.335f,.172f,.249f);
        col+=V(17,37,83)*key+V(40,18,38)*side;
        col+=V(7,25,32)*g(rad(r.x+.084f,r.y-.087f),.844f,.103f);
        col+=V(53,99,136)*g(rad(r.x-.383f,r.y-.423f),0,.062f);
        col+=V(31,78,106)*g(rad(r.x-.067f,r.y+.023f),0,.042f);
        col+=V(42,105,110)*g(rad(r.x-.55f,r.y-.474f),0,.051f);
        col+=V(13,7,11)*g(rad(r.x,r.y),.529f,.012f);
        auto b=light(p,r,.13f);
        col+=V(29,32,45)*(b.moving+b.silk*.389f);
        return col*(.51f+.49f*S(f,f-.102f,d));
    }
    V coat(Surface surf,V through)const{
        auto [p,n,c,v,u,w,m]=surf;
        auto r=refl(-v,n);
        auto b=light(p,r,.023f);
        float q=1-pos(dot(n,v)),a=rad(p.x,p.y);
        float edge=S(.773f,.99f,a);
        V sheen=V(27,32,41)*(b.moving+.38f*b.silk);
        sheen+=V(9,13,18)*(b.side+.74f*b.rim)+V(7,8,11)*b.top;
        sheen+=V(14,23,32)*g(a,.947f,.013f)+V(23,8,13)*g(a,.923f,.007f);
        float ghost=band(r.x-.482f+.16f*r.y,.063f,.146f)*band(r.y-.142f,.17f,.238f);
        sheen+=V(12,21,29)*ghost;
        return through*(.982f-.272f*edge)+sheen*(1+1.8f*q);
    }
    V blade(Surface surf,float aperture)const{
        auto [p,n,c,v,u,w,m]=surf;
        if(m==SHADE)return V(2,2,4);
        float x=c.x,y=c.y,δ=tau/polygon;
        float nx=x*cs(δ)-y*sn(δ),ny=x*sn(δ)+y*cs(δ);
        float seam=border(aperture,nx)-ny;
        float d=rad(x,y);
        float contact=.35f+.5f*S(-.002f,.024f,seam)+.15f*S(.015f,.119f,seam);
        float occlusion=.22f+.78f*S(.991f,.797f,d);
        V r=refl(-v,n);
        auto bx=light(p,r,.166f);
        // The brushing follows the actual tangency of the curved cutting edge.
        float py=(2*curvature*aperture-sq(aperture)-sq(pivot))/(2*(curvature-aperture));
        float px=sqrt(sq(pivot)-sq(py));
        float arc=atan2f(x,y-aperture+curvature)-atan2f(px,py-aperture+curvature)+c.z;
        float along=rad(x,y-aperture+curvature)-curvature;
        float grooves=tex(arc*61,along*552,39)+.51f*tex(arc*28,along*276,73);
        float brush=.88f+.113f*grooves+.013f*sn(w*442);
        float swing=dot(n,X)*25.f+dot(n,Y)*17.f;
        float rotation=.46f+.312f*sn(swing+.8f)+.211f*sn(swing*1.9f);
        float sheen=.31f+.5f*rotation+.21f*S(.012f,.281f,w);
        V out=V(23,25,29)*sheen+V(37,39,41)*rotation+V(24,23,23)*(bx.side+bx.top);
        out+=V(72,73,78)*(bx.moving+bx.silk*.19f)*(.34f+.66f*sheen);
        out+=V(34,32,29)*g(w,.014f,.0052f);
        out+=V(9,8,6)*g(w,.043f,.0018f);
        if(m==SEAM){
            auto b=light(p,r,.061f);
            float spec=b.moving+.6f*b.silk+b.side+b.top+b.rim;
            float flash=g(arc-c.z,-.431f,.112f)*g(travel,.654f,.119f);
            out=V(198,186,171)*(.226f+.461f*b.room+.57f*spec+.322f*flash);
        }
        return out*(contact*occlusion*brush);
    }
};
void run(Stage& s,float jitterX=0,float jitterY=0){
    static const Ground ground(s.control);
    Iris a(s);
    float t=s.t,slide=S(-28,155,t),lock=S(-2,83,t);
    V aim(mix(-.726f,.032f,slide),mix(.04f,-.03f,slide),.093f);
    V eye=aim+V(mix(-4.76f,.684f,slide),mix(1.655f,-.274f,slide),mix(6.443f,7.65f,slide));
    V axis=roll(Y,mix(.147f,-.038f,slide));
    s.cam=View(s.W,s.H,eye,aim,2.006f-.124f*slide-.127f*S(71,152,t),axis);
    s.cam.w2+=jitterX; s.cam.h2+=jitterY;
    s.shadows(1376,{-3.664f,3.525f,6.571f},{},1.756f);
    a.camera();a.mount();
    Studio studio{mix(-.842f,.984f,.39f*slide+.61f*t/131)};
    s.develop([&](Surface surf,int x,int y){
        auto [p,n,c,v,u,w,m]=surf;
        if(m==DUST)return V(7,8,10);
        if(m==EYE)return studio.rear(p,n,v,a.radius);
        if(m==RIB||m==SEAM||m==SHADE)return studio.blade(surf,a.radius);
        V l=unit(s.light.f.p-p),r=refl(-v,n),h=unit(l+v);
        float o=s.visibility(p,.008f), lam=pos(dot(n,l))*o;
        float rim=power4(1-pos(dot(v,n)));
        if(m==CLOTH){
            auto chip=broken(p.x*21,p.y*21);
            float c=tex(p.x*148,p.y*148);
            return V(18,18,19)*((.317f+.61f*lam)*(.592f+.615f*S(.006f,.145f,chip.gap)+.2f*c));
        }
        if(m==PAPER)return c*(.60f+.29f*lam);
        if(m==FOLD){
            float thin=0;
            V base=ground.sample(u,w,c.x,thin);
            V out=base*(V(.503f,.477f,.493f)+V(.442f,.451f,.461f)*lam);
            if(s.control)return out;
            auto b=studio.light(p,r);
            float foil=power16(power4(pos(dot(h,n))))*o;
            float shine=1.16f*b.moving+.84f*b.silk+.299f*b.side+.413f*b.top+.302f*b.rim+.411f*rim+.34f*foil;
            shine*=1-.597f*S(40,191,luma(base));
            out+=V(181,191,209)*shine+V(42,39,32)*power8(b.side);
            out+=V(21,12,8)*g(u,.029f,.031f);
            out+=V(18,20,24)*g(u,.864f,.033f)*S(.126f,.956f,sn(w*.811f));
            out+=V(9,7,11)*g(u,.931f,.006f);
            out*=1+.026f*tex(u*31,w*37)-thin;
            return out;
        }
        auto b=studio.light(p,r,m==FACE?.132f:.031f);
        float foil=power16(power4(pos(dot(h,n))))*o;
        float shine=1.139f*b.moving+.873f*b.silk+.928f*b.side+.912f*b.top+.724f*b.rim+.885f*foil;
        float finish=tex(u*77,w*87,7);
        float back=band(r.z+.845f,.043f,.096f)*band(r.y+.041f,.104f,.783f);
        float graze=band(r.x+.803f,.016f,.102f)*S(.97f,.37f,r.z);
        if(m==STEEL||m==METAL){
            shine+=.67f*back+.34f*graze;
            shine+=.386f*band(r.z+.541f,.031f,.076f)*band(r.y-.128f,.26f,.691f);
            if(p.z<-.99f && rad(p.x,p.y)>1.837f) return c*(.076f+.081f*lam+.128f*shine);
        }
        if(m==METAL){
            return (c*(.132f+.50f*b.room+.975f*shine)+V(55,57,61)*power4(shine*.797f))*(.761f+.245f*o+.032f*finish);
        }
        if(m==STEEL){
            return c*(.070f+.306f*b.room+1.06f*shine+.131f*lam)*(.62f+.363f*o+.057f*finish);
        }
        if(m==FACE)return c*(.218f+.317f*lam)+V(36,37,38)*shine+V(12,14,15)*rim;
        return c*.102f;
    });
    s.layers([&](Surface p,V through){return studio.coat(p,through);});
    float focus=mix(-s.cam.f.inverse({-1.364f,.152f,.37f}).z,-s.cam.f.inverse({0,0,.008f+.206f*S(90,128,t)}).z,lock);
    s.finish(focus,24.3f-8.81f*S(93,133,t),.109f,.171f,1.39f,.207f);
}
