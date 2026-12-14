#pragma once
#include "film.hpp"
inline V reflected(V d,V n){return d-n*(2.f*dot(d,n));}
inline V transmitted(V d,V n,float eta){
    float a=-dot(n,d),b=1.f-eta*eta*(1.f-a*a);
    return b<=0?reflected(d,n):d*eta+n*(eta*a-sqrtf(b));
}
struct Valley{
    float t;
    V sun=norm(V(.294f,.198f,1));
    V key=norm(V(.483f,.768f,-.516f));
    float rise=s(.403f,2.347f,t);
    float size=1.077f+.082f*rise;
    V centre={-.123f+.217f*rise+.112f*sinf(1.272f*t),.889f+.675f*rise+.087f*sinf(3.013f*t)*rise,.098f*cosf(.937f*t)};
    V eye={-.936f+1.867f*s(-.501f,6.187f,t),1.052f+.081f*sinf(t),-6.72f};
    V sky(V d,bool clouds=true)const{
        d=norm(d);
        float y=d.y;
        V c=mix(V(.542f,.897f,.991f),V(.027f,.524f,.969f),s(-.036f,.187f,y));
        c=mix(c,V(.033f,.269f,.757f),s(.172f,.443f,y));
        if(clouds&&y>-.03f){
            float x=(d.x+.013f*t)/max(.71f,d.z);
            float h=(d.y+.001f*t)/max(.71f,d.z);
            float noise=fbm(14.3f*x+31.2f,29.14f*h+6.1f)+.086f*n2(x*92.f,h*148.f);
            float bank=.257f*bell((h-.074f+.034f*sinf(x*22.832f))*21.f);
            float plume=.218f*bell((h-.293f+.029f*sinf(x*9.31f))*28.f);
            float cloud=s(.718f,.874f,noise+bank+plume)*s(.493f,.171f,h)*(1-.453f*bell(x*5.014f));
            c=mix(c,V(1.027f,1.109f,1.168f),cloud);
        }
        float r=len2(d-sun);
        c+=V(.216f,.182f,.066f)*expf(-r*99.f);
        c+=V(1.134f,1.065f,.833f)*expf(-r*1158.f);
        return c;
    }
    V coast(Film& f,V p,V n,V tint){
        V v=norm(f.cam.eye-p);
        V shine=reflected(-v,n);
        float l=.52f+.521f*sat(dot(n,key)*.796f+.221f);
        float spec=powf(sat(dot(n,norm(key+v))),34.f);
        return tint*l+V(.099f,.157f,.206f)*sat(shine.y)+white*(.36f*spec);
    }
    float terrain(float x,float z){
        float hill=1.67f*bell((x+5.32f-.276f*z)/4.13f)+1.21f*bell((x-6.61f+.16f*z)/5.8f);
        float wave=.179f*sinf(x*.867f+.71f*z)+.084f*sin(x*1.273f-z*.61f);
        return (.269f+hill+wave)*s(4.36f,7.918f,z)-.086f;
    }
    void hills(Film& f){
        f.mesh(236,91,[&](float u,float v){
            float x=u*30-15;
            float z=4.91f+.38f*sinf(x*1.971f)+v*11.f;
            float h=terrain(x,z)-.467f*bell(v/.112f);
            if(f.cam.eye.y<0)h=max(0.f,h);
            float a=terrain(x-.026f,z)-terrain(x+.026f,z);
            float b=terrain(x,z-.026f)-terrain(x,z+.026f);
            V n=norm({a,.052f,b});
            float sunlit=sat(.342f+.739f*dot(n,key));
            V col=mix(V(.042f,.417f,.099f),V(.664f,.95f,.027f),sunlit);
            col=mix(col,V(.099f,.585f,.132f),.14f*n2(3*x,7*z)+.568f*s(.766f,.147f,h));
            col*=.909f+.107f*n2(38*x,48*z)+.022f*sinf(11.2f*x+2.697f*z);
            for(V site:{V(-4.067f,0,6.514f),V(-6.594f,0,8.172f),V(-8.346f,0,9.719f)}){
                float dz=z-site.z,dx=x-site.x+.62f*dz;
                col*=1-.317f*bell(dx/.17f)*bell((dz-.364f)/.627f);
            }
            return RayVertex{{x,h,z},col};
        });
    }
    void turbine(Film& f,float x,float z,float radius){
        V base={x,terrain(x,z)-.032f,z};
        V c=base+Y*(radius*1.594f);
        V axis=norm(V(.311f,.033f,-1.f));
        V D=norm(cross(axis,Y));
        auto enamel=[&](V p,V n,float,float){return coast(f,p,n,V(.964f,.997f,1.064f));};
        f.tube(6,18,[&](float v){return std::pair{mix(base,c,v),radius*(.042f-.023f*v)};},enamel);
        f.ellipsoid(c,D*(.078f*radius),Y*(.072f*radius),axis*(.168f*radius),13,[&](V p,V n){return enamel(p,n,0,0);});
        for(int i=0;i<3;i++){
            float a=t*(.954f+.318f/radius)+i*(tau/3.f)+x*.413f;
            V r=Y*cosf(a)+D*sinf(a),w=cross(r,axis);
            f.mesh(38,11,[&](float u,float v){
                float width=(.019f+.047f*bell((u-.29f)/.424f))*(1.f-.376f*u);
                V chord=rot(w,r,.861f-.713f*u);
                V pos=c+axis*(.122f*radius)+radius*(r*(.042f+u*.981f)+chord*(width*cosf(tau*v))+axis*(.009f*sinf(tau*v))+w*(.056f*u*u));
                V n=norm(chord*(.22f*cosf(tau*v))+axis*sinf(tau*v));
                return RayVertex{pos,coast(f,pos,n,V(1.117f,1.166f,1.187f))};
            });
        }
    }
    void skyline(Film& f){
        for(int i=0;i<23;i++){
            unsigned k=11741u*i+981;
            float x=4.29f+rnd(k)*5.647f,z=10.241f+rnd(k+1)*3.271f;
            float r=.172f+.28f*rnd(k+2),h=1.547f+2.37f*rnd(k+3);
            V p={x,0,z};
            int levels=9+int(h*3.8f);
            for(int j=0;j<levels;j++){
                float a=j/float(levels),b=(j+1)/float(levels);
                f.mesh(26,3,[&](float u,float v){
                    V n=X*cosf(tau*u)+Z*sinf(tau*u);
                    float ratio=mix(a,b,v);
                    float taper=1.f-(.056f+.282f*rnd(k+48))*sq(ratio);
                    V q=p+n*(r*taper)+Y*(ratio*h)+X*(.451f*sq(ratio)*(rnd(k+31)-.5f));
                    V col=coast(f,q,n,V(.173f,.628f,.937f));
                    if(v<.24f||j==levels-1||cosf(u*tau*5.f)>.863f)col=coast(f,q,n,white*1.142f);
                    return RayVertex{q,col};
                });
            }
            float roof=r*(1.f-(.056f+.282f*rnd(k+48)));
            f.ellipsoid(p+Y*(h-.025f)+X*(.451f*(rnd(k+31)-.5f)),X*roof,Y*(r*.427f),Z*roof,11,[&](V q,V n){return coast(f,q,n,white*1.133f);});
        }
    }
    void skyway(Film& f){
        for(int k=0;k<2;k++){
            auto rail=[&](float u){
                return V(2.628f+7.971f*u,.612f+1.178f*s(0,.578f,u)+.144f*sinf(pi*u)+.129f*k,8.017f+.976f*cosf(u*4.671f));
            };
            f.tube(75,12,[&](float u){return std::pair{rail(u),k==0?.112f:.068f};},
                [&](V p,V n,float,float){return coast(f,p,n,k==0?V(.866f,.979f,1.109f):V(.027f,.567f,.881f));});
            if(k){
                float train=1.257f-1.349f*s(1.717f,5.726f,t);
                f.mesh(64,30,[&](float a,float b){
                    float u=train+.264f*(a-.5f);
                    float window=sin(tau*b),v=cos(tau*b);
                    float radius=.179f*sqrtf(sat(1-sq(s(.351f,.511f,abs(a-.5f)))));
                    V centre=rail(u)+Y*.179f;
                    V p=centre+V(0,window*radius,v*radius*1.322f);
                    V n=norm(V(.347f*(a-.5f),window,v));
                    V tint=white*1.191f;
                    if(window>.039f&&window<.66f&&a>.075f&&a<.912f)tint=V(.061f,.443f,.744f);
                    if(window>-.512f&&window<-.19f)tint=V(.237f,.881f,.052f);
                    return RayVertex{p,coast(f,p,n,tint)};
                });
                continue;
            }
            for(int j=0;j<=7;j++){
                V p=rail(j/7.f);
                f.tube(6,9,[&](float v){return std::pair{p-Y*(v*1.71f),.059f+.089f*bell(v*9)};},
                    [&](V p,V n,float,float){return coast(f,p,n,white);});
            }
        }
    }
    void stage(Film& f){
        f.sky([&](V d,int,int){return sky(d);});
        skyline(f);hills(f);skyway(f);
        turbine(f,-4.067f,6.514f,1.057f);
        turbine(f,-6.594f,8.172f,.833f);
        turbine(f,-8.346f,9.719f,.731f);

    }
    V lookup(const Film& f,float u,float v){
        u=clamp(u-.5f,0.f,f.W-1.001f);v=clamp(v-.5f,0.f,f.H-1.001f);
        int x=int(u),y=int(v);
        const auto* p=&f.pix[x+y*f.W];
        return mix(mix(p[0].c,p[1].c,u-x),mix(p[f.W].c,p[f.W+1].c,u-x),v-y);
    }
    void lagoon(Film& f,const Film& mirror){
        for(int j=0;j<f.H;j++)for(int i=0;i<f.W;i++){
            V ray=f.cam.ray(i+.5f,j+.5f);
            float q=-ray.y/f.cam.eye.y;
            Pixel& px=f.pix[j*f.W+i];
            if(q<=px.q||q<.001f)continue;
            V p=f.cam.eye+ray/q;
            float x=p.x,z=p.z,r=max(.002f,len(p));
            float w=.0038f*sinf(x*13.61f+z*9.12f+t*3.17f)+.0031f*sinf(z*27.3f-x*3.46f-t*2.84f);
            float crest=r-(t-1.386f)*1.37f;
            float wave=.034f*bell(crest/.417f)*sinf(crest*17.214f)*s(1.24f,2.11f,t);
            wave+=.027f*bell((r-.741f)/.46f)*cosf(r*18.3f+t*2.f)*(1-s(1.73f,2.947f,t));
            wave+=.022f*bell((r-(t-2.536f)*.957f)/.342f)*sinf(r*18.57f-15.f*t)*s(2.431f,2.849f,t);
            V n=norm(V(w+wave*x/r,1.f,.684f*w+.004f*sinf(14.23f*z+1.516f*t)+wave*z/r));
            V d=reflected(norm(ray),n);
            Screen at=mirror.project(mirror.cam.eye+d);
            V view=lookup(mirror,at.x,at.y);
            float fresnel=.148f+.611f*powf(1.f-sat(d.y),4.52f);
            V tint=mix(V(.026f,.66f,.867f),V(.081f,.835f,.949f),s(2.31f,-4.36f,z));
            tint*=.94f+.065f*n2(x*2.789f,z*1.649f)+2.f*w;
            tint*=1.f-.371f*bell(r/1.114f);
            V col=mix(tint,view,fresnel);
            col+=V(1.133f,1.062f,.791f)*expf(-len2(d-sun)*981.f);
            col+=white*(3.411f*max(wave,0.f));
            px={col,q};
        }
    }
};
