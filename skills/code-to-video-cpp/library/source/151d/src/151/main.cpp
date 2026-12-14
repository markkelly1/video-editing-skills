#include "flight.hpp"

struct Postcard{
    Film &f,&view;
    float t;
    float tilt=.501f-1.038f*s(-.169f,3.733f,t)+.747f*s(3.769f,6.206f,t);
    float progress=(.501f-tilt)/1.038f;
    float roll=-.031f+.054f*progress;
    float width=3.52f;
    V local(V v)const{return rot(rot(v,Z,-roll),Y,-tilt);}
    V world(V v)const{return rot(rot(v,Y,tilt),Z,roll);}
    float outline(V p)const{
        float x=abs(p.x)-1.644f,y=abs(p.y)-.918f;
        return min(max(x,y),0.f)+sqrtf(sq(max(x,0.f))+sq(max(y,0.f)))-.097f;
    }
    V atlas(float x,float y)const{
        float u=clamp((x/width+.5f)*view.w-.5f,0.f,view.w-1.001f);
        float v=clamp((.5f*view.h-y*view.w/width)-.5f,0.f,view.h-1.001f);
        int i=int(u),j=int(v);u-=i;v-=j;
        const V* a=&view.img[j*view.w+i];
        return mix(mix(a[0],a[1],u),mix(a[view.w],a[view.w+1],u),v);
    }
    V plastic(V p,V d,float distance)const{
        constexpr float period=.0217f;
        V dx=local(f.cam.rt)*(f.k/f.cam.fx);
        float density=(d.x*(dx.z/d.z)-dx.x)*local(f.cam.eye).z/d.z;
        float pixels=period/abs(density);
        float contrast=s(1.91f,3.36f,pixels);
        float shift=fract(p.x/period+.5f)-.5f;
        // Each little cylindrical lens samples a stripe of the corresponding
        // angular view. Retain some finite aperture to smooth the seams.
        float u=p.x-.132f*sinf(shift*tau)*period*contrast;
        V color=atlas(u,p.y);
        float phase=shift*tau;
        float shine=bell((p.x+.631f*p.y-5.113f*(tilt+.12f))/.383f);
        float side=bell((p.x-.348f*p.y-4.317f*(tilt-.047f))/.168f);
        float waveA=cosf(phase);
        float waveB=cosf(phase-.614f*tilt-.343f*d.x);
        float v=.973f+contrast*(.069f*waveA-.024f*cosf(2.f*phase)*s(3.881f,5.238f,pixels));
        float lens=.032f+.024f*contrast*waveB;
        float sheen=.141f*shine+.047f*side;
        V out=color*(v-.043f*sq(tilt))+(lens+sheen*(1.f+.22f*contrast*waveA))*V(.89f,.946f,1.f);
        out+=white*(.213f*s(-.016f,-.006f,distance));
        if(distance>-.012f)out=mix(out,V(.81f,.586f,.308f),s(-.012f,-.003f,distance));
        return out;
    }
    V room(V d)const{
        float h=s(-.217f,.228f,d.y);
        V bg=mix(V(.808f,.694f,.571f),V(.435f,.296f,.244f),h);
        float warm=bell((d.x+.35f)*2.901f)*bell((d.y-.159f)*3.814f);
        bg+=V(.194f,.137f,.071f)*warm;
        if(d.y<-.005f){
            V p=f.cam.eye+d*((-1.119f-f.cam.eye.y)/d.y);
            V q=local(p);
            float shadow=bell((q.z-.137f)/.374f)*s(2.126f,1.424f,abs(q.x-.1f));
            float near=bell(q.z/.123f)*s(1.837f,1.559f,abs(q.x));
            bg*=1.f-.33f*shadow-.21f*near;
        }
        return bg;
    }
    void draw(){
        f.aim({0,.046f,-5.771f},{},2.127f);
        V e=local(f.cam.eye);
        Flight{view,progress,e}.draw(width);
        for(int j=0;j<f.H;j++)for(int i=0;i<f.W;i++){
            V ray=f.cam.ray(i+.5f,j+.5f);
            V d=local(ray);
            float z=-e.z/d.z;
            V p=e+d*z;
            float a=outline(p);
            V c;
            if(a<0)c=plastic(p,d,a);
            else{
                V b=p+d*(.069f/d.z);
                if(outline(b)<0){
                    float l=0,r=1;
                    for(int n=0;n<8;n++){
                        float m=(l+r)*.5f;
                        if(outline(mix(p,b,m))>0)l=m;else r=m;
                    }
                    c=mix(V(.23f,.109f,.076f),V(.737f,.489f,.233f),s(.58f,.11f,l));
                    c+=white*(.286f*bell((l-.784f)*41.f));
                }else c=room(ray);
            }
            f.pix[j*f.W+i].c=c;
        }
        f.read();
    }
};
int main(int argc,char** argv){
    if(argc!=6)return 2;
    int W=atoi(argv[2]),H=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
    for(int frame=first;frame<first+n;frame++){
        Film f(W,H,3),view(W,int(W*.611f),2);
        Postcard{f,view,frame/24.f}.draw();
        f.print(frame,.0022f,.378f);
    }
}
