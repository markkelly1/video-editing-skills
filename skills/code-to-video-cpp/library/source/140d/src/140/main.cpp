#include "studio.hpp"
// A sports ident in a rotating barrel of articulated reflectors.
enum Mat{Dark=1,White,Core,Navy,Cobalt,Steel,Gold,Aqua,Emit,Flash,Strip};
struct Cue{
    float f,push,lock,spin,ax,ay,az,open;
    V centre,eye,target;float width;
    Cue(float f):f(f){
        push=ramp(22,91,f);
        lock=ramp(73,114,f);
        float slow=clamp1((f-85)/58);
        spin=.23f+.06f*f-.055f*58*(1-.5f*slow)*slow*slow*slow;
        open=ramp(19,51,f)-ramp(68,104,f);
        float g=ramp(-13,123,f);
        float time=8.47f*g+.012f*f;
        ax=.493f+.377f*sinf(time*.76f);
        ay=.062f+time;
        az=.513f-.276f*time;
        centre=V(.193f*sinf(f*.076f)*open,.192f*sinf(f*.107f)*open+.053f*cosf(f*.069f),-2.155f+3.607f*push);
        target=centre*V(.67f,.59f,.617f);
        eye=target+ry(rx(V(0,0,8.136f),-.16f+.254f*g),.318f-.66f*ramp(-4,72,f)+.36f*ramp(70,133,f));
        width=6.323f-.934f*gauss((f-68)/24)+.047f*cosf(.041f*f);
    }
    V shift(V p)const{return centre+rz(rx(ry(p,ay),ax),az);}
    V local(V p)const{return ry(rx(rz(p-centre,-az),-ax),-ay);}
};
struct Arena {
    Stage&s;Cue q;
    void football(){
        // Truncating an icosahedron one third of the way along every edge
        // supplies 12 pentagons and 20 hexagons with shared seam directions.
        vector<V> corners;
        for(float i:{-1.f,1.f})for(float j:{-1.618034f,1.618034f}){
            corners.push_back(unit({0,i,j}));corners.push_back(unit({i,j,0}));corners.push_back(unit({j,0,i}));
        }
        auto near=[&](int a,int b){return a!=b&&dot(corners[a],corners[b])>.44f;};
        auto point=[&](int i,int j){return unit(2*corners[i]+corners[j]);};
        auto face=[&](V mid,vector<V> v,int m){
            V a=unit(cross(mid,V(.312f,.791f,.511f))),b=cross(mid,a);
            sort(v.begin(),v.end(),[&](V p,V r){
                return atan2f(dot(p,b),dot(p,a))<atan2f(dot(r,b),dot(r,a));
            });
            for(int i=0;i<v.size();i++){
                V a=v[i],b=v[(i+1)%v.size()];
                s.patch(22,46,m,[&](float u,float t){
                    float d=1-sq(1-t);
                    float r=1.003f-.008f*sq(sq(d))-.015f*ramp(.936f,1,d)-.038f*ramp(.989f,1,d);
                    return q.shift(unit(mix(mid,mix(a,b,u),.993f*d))*r);
                },false);
            }
        };
        s.ball(q.centre,.964f,Core,102,62);
        for(int i=0;i<12;i++){
            vector<V> edges;
            for(int j=0;j<12;j++)if(near(i,j)){
                edges.push_back(point(i,j));
                if(i<j)for(int k=j+1;k<12;k++)if(near(j,k)&&near(i,k)){
                    face(unit(corners[i]+corners[j]+corners[k]),{point(i,j),point(j,i),point(j,k),point(k,j),point(k,i),point(i,k)},White);
                }
            }
            face(corners[i],edges,Dark);
        }
    }
    // A swept rounded rectangle with a bevel on both end faces.
    void band(float radius,float width,float thick,float z,float start,float arc,int mat,
              float lift=0,float slope=0,float bank=0,float cant=0,float skew=0,float taper=0){
        int m=max(8,int(arc*30));
        float b=min(.025f,.36f*min(width,thick));
        s.patch(24,m+8,mat,[&](float u,float v){
            float scale=ramp(0,2.31f/(m+8),min(v,1-v));
            float a=turn*u+pi/24;
            float x=((width*.5f-b)*copysignf(1,cosf(a))+b*cosf(a))*scale;
            float y=((thick*.5f-b)*copysignf(1,sinf(a))+b*sinf(a))*scale;
            float at=clamp1((v*(m+8)-3.587f)/(m+.826f));
            x*=1-taper*(1-at);
            float phi=start+at*arc+skew*x;
            float dz=z+lift*(at-.5f);
            V t=ry(V(x,0,y),slope);
            return ry(rx(rz(V(radius+t.x,0,dz+t.z),phi),bank),cant);
        });
    }
    void stadium(){
        float f=q.f,p=q.push,l=q.lock;
        // Deep ribs recede behind the subject. Bright, thin edges punctuate
        // only the strongest changes of plane.
        for(int k=0;k<6;++k){
            float r=1.35f+k*.536f;
            float z=-3.748f-.442f*k;
            band(r,.561f,.233f,z,0,turn,Navy,0,.21f);
            if((k%2)==0)band(r-.146f,.039f,.051f,z+.151f,0,turn,k==0?Aqua:Cobalt);
            for(int j=0;j<9;++j){
                band(r+.149f,.166f,.074f,z+.138f,j*turn/9+.004f*f*(k%2?1:-1),.521f,k==0?Steel:Cobalt);
            }
        }
        // Inner crown pitches forward as the ball comes through.
        int count=20;
        for(int i=0;i<count;i++){
            float phi=turn*i/count+q.spin*.47f;
            float delay=4.862f*sinf(turn*i/count+f*.039f);
            float k=ramp(21+delay,54+delay,f)-ramp(65+delay,97+delay,f);
            float rad=1.673f+.422f*k;
            float z=-.702f+1.047f*l+.326f*k*cosf(i*turn/5+f*.087f);
            float tilt=.296f+1.036f*k;
            band(rad,.627f,.152f,z,phi,.266f,i%5==0?Steel:Cobalt,0,tilt,0,0,.187f);
            band(rad-.214f*cosf(tilt)+.081f*sinf(tilt),.064f,.022f,z+.214f*sinf(tilt)+.081f*cosf(tilt),
                 phi-.039f,.267f,i%5==0?Aqua:Gold,0,tilt,0,0,.187f);
        }
        band(1.362f,.081f,.082f,-.934f+l*1.04f,0,turn,Steel,0,.311f);
        band(1.244f,.021f,.034f,-.964f+l*1.04f,0,turn,Emit);
        band(2.046f,.181f,.249f,-.773f+l*.746f,0,turn,Navy,0,-.224f);
        for(int j=0;j<69;j++){
            float a=turn*j/69-q.spin*.167f;
            band(2.169f,.163f,.091f,-.629f+l*.712f,a,.041f,j%5==0?Emit:Steel,0,.421f,0,0,.141f);
        }
        // Long swept fins enter on opposing diagonals.
        float phi=-.223f+2.122f*ramp(-9,96,f)+.016f*f-.008f*max(0.f,f-104);
        for(int i=0;i<3;i++){
            float angle=phi+turn*i/3;
            float k=1-l;
            float tilt=-.551f+.261f*l+.233f*sinf(q.f*.059f);
            float r=2.445f+.399f*sinf(phi-.77f);
            band(r,.41f,.181f,.281f+.611f*k,angle,1.69f,Cobalt,.46f,-.21f,tilt,.318f,.491f,.875f);
            band(r-.246f,.115f,.133f,.332f+.611f*k,angle-.113f,1.644f,Gold,.46f,-.21f,tilt,.318f,.494f,.951f);
            band(r+.27f,.064f,.088f,.205f+.611f*k,angle+.018f,1.64f,Aqua,.46f,-.21f,tilt,.318f,.488f,.611f);
        }
        for(int i=0;i<14;i++){
            float alpha=turn*i/14-f*.006f;
            band(3.04f,1.684f,.207f,-1.14f,alpha,.433f,i%4?Navy:Cobalt,0,-.268f,0,.116f,-.233f);
        }
        floodlights();
    }
    void floodlights(){
        for(float side:{-1.f,1.f}){
            V c(side*2.641f,1.047f,.353f);
            float bank=-side*.371f;
            auto at=[&](V p){return c+ry(rz(p,bank),-.38f*side);};
            auto casework=[&](float z,float w,float h,int m){
                s.patch(40,19,m,[&](float u,float v){
                    auto edge=[](float t){return copysignf(powf(fabsf(t),.216f),t);};
                    float a=u*turn,b=(v-.5f)*(pi-.0001f);
                    return at(V(w*edge(cosf(a))*edge(cosf(b)),h*edge(sinf(a))*edge(cosf(b)),z+.067f*edge(sinf(b))));
                });
            };
            casework(-.099f,.433f,.261f,Steel);casework(-.067f,.416f,.249f,Navy);
            for(float i:{-1.f,1.f}){
                s.patch(16,4,Navy,[&](float u,float v){
                    return at(V(i*.318f,0,-.105f-1.69f*v)+V(.031f*cosf(turn*u),.031f*sinf(turn*u),0));
                });
            }
            for(int i=0;i<6;i++)for(int j=0;j<3;j++){
                V p=at({(i-2.5f)*.124f,(j-1)*.135f,.014f});
                s.ball(p,.054f,Steel,14,8);
                s.ball(p+V(-.011f*side,-.011f,.036f),.044f,Flash,14,8);
            }
        }
    }
    void build(){football();stadium();}
};
struct Broadcast {
    Cue q;
    V shade(int m,V p,V n,V e,V uv)const{
        V key=unit(V(-.469f,.81f,.681f)),r=n*(2*dot(n,e))-e;
        float h=clamp1(dot(n,key)),rim=fres(clamp1(dot(n,e)));
        float k=clamp1(dot(n,unit({.882f,.464f,-.296f})));
        float sweep=.179f*gauss((q.f-27)/7)+gauss((q.f-95)/8)+.241f;
        float kick=clamp1(dot(n,unit({.687f,-.51f,.236f})));
        V blue(.146f,.588f,1.1f),gold(.995f,.462f,.044f);
        if(m==White||m==Dark){
            float bevel=ramp(.752f,.923f,uv.y);
            V local=q.local(p);
            float groove=gauss((uv.y-.754f)/.011f);
            float thread=.5f+.5f*cosf(uv.x*turn*19);
            // Irregular, object-locked leather grain avoids ring-shaped aliasing
            // on the panels that turn square to the camera.
            auto grain=[](V v){
                auto cell=[](int x,int y,int z){
                    unsigned t=unsigned(x)*37782551u^unsigned(y)*7952773u^unsigned(z)*9426707u;
                    t^=t>>14;t*=2186974277u;t^=t>>15;
                    return float(t&65535u)/65535.f-.5f;
                };
                int x=int(floorf(v.x)),y=int(floorf(v.y)),z=int(floorf(v.z));
                float a=smooth(v.x-x),b=smooth(v.y-y),c=smooth(v.z-z);
                auto row=[&](int j,int k){return cell(x,j,k)*(1-a)+cell(x+1,j,k)*a;};
                auto plane=[&](int k){return row(y,k)*(1-b)+row(y+1,k)*b;};
                return plane(z)*(1-c)+plane(z+1)*c;
            };
            float pores=.089f*grain(local*109)+.024f*grain(local*29);
            float leather=.365f+.537f*h+.102f*n.y+.057f*k-.221f*bevel+pores-(.078f+.12f*thread)*groove;
            float glitter=.098f*powf(clamp1(dot(r,key)),16);
            V base=m==Dark?V(.081f,.103f,.154f):V(.974f,.994f,1.03f);
            float low=clamp1(-n.y);
            V col=base*leather+blue*(.138f*k+.231f*rim+.411f*sq(rim)*k+.117f*low)+V(glitter)
                          +gold*(.076f*sq(kick)+.069f*rim);
            return col;
        }
        if(m==Core)return {.021f,.041f,.092f};
        if(m==Flash)return V(2.091f,2.392f,3.09f)*(.535f+.393f*sweep);
        if(m==Emit)return V(.489f,1.14f,1.558f)*(.629f+.449f*sweep);
        float a=atan2f(p.y,p.x),d=len(p-q.centre);
        float pass=.5f+.5f*cosf(a*3+.102f*q.f);
        float skyslit=gauss((r.y-.551f)/.147f)+.61f*gauss((r.x+.477f)/.271f);
        float box=gauss((r.y+.375f)/.103f)+.716f*gauss((r.x-.594f)/.066f);
        float bar=gauss((r.x+r.y*.47f+.281f-.398f*sinf(q.f*.067f))/.296f);
        float lab=.428f*h+.236f*k+.081f*n.y+.316f*pass+.101f*cosf(a*7-.038f*q.f);
        V c;
        if(m==Navy)c=V(.024f,.066f,.191f)*(.412f+lab)+blue*(.091f*skyslit+.039f*bar);
        if(m==Cobalt)c=V(.042f,.266f,.924f)*(.421f+lab)+blue*(.25f*skyslit+.177f*bar)+V(.433f*powf(box*.686f,2));
        if(m==Gold)c=V(1.08f,.619f,.015f)*(.355f+lab+.596f*bar)+V(.922f,.739f,.256f)*skyslit*.472f+V(.66f*box);
        if(m==Steel)c=V(.511f,.589f,.737f)*(.167f+.136f*lab+.677f*bar)+V(.526f*skyslit+.557f*box)+blue*.146f;
        if(m==Aqua)c=V(.043f,.919f,1.102f)*(.315f+lab)+V(.551f*skyslit+.515f*bar+.281f*box);
        c+=V(.066f+.061f*k,.141f,.255f)*rim;
        float lap=gauss((cosf(a+.089f*q.f)-.977f)/.055f);
        c+=V(.321f,.379f,.514f)*lap*(m==Navy?.114f:(.339f+.618f*h));
        float attenuation=ramp(.61f,1.946f,d)*(.399f+.601f*ramp(-3.8f,.1f,p.z));
        return c*attenuation;
    }
    V bg(V eye,V r)const{
        return V(.013f,.041f,.149f)+V(.031f,.113f,.215f)*gauss((r.y+.08f)/.177f);
    }
    void expose(int w,int h,float weight,vector<V>& picture,vector<V>& lights){
        int aa=2;
        Stage s(w*aa,h*aa,Camera(q.eye,q.target,q.width));
        Arena{s,q}.build();
        auto material=[&](int m,V p,V n,V e,V uv){return shade(m,p,n,e,uv);};
        auto dome=[&](V eye,V ray){return bg(eye,ray);};
        auto bright=[](V p){return p*ramp(.919f,1.789f,(p.x+p.y+p.z)*.3333f);};
        for(int j=0;j<h;++j)for(int i=0;i<w;++i){
            V a,g;
            for(int dy=0;dy<aa;dy++)for(int dx=0;dx<aa;dx++){
                V c=s.sample(i*aa+dx,j*aa+dy,material,dome);
                a+=c;g+=bright(c);
            }
            picture[j*w+i]+=a*(weight/(aa*aa));lights[j*w+i]+=g*(weight/(aa*aa));
        }
    }
    void print(int w,int h){
        vector<V> picture(w*h),lights(w*h),temp(w*h);
        // Three poses across a short shutter keep the fast, bright edges legible.
        float shutter=.123f+.024f*gauss((q.f-66)/28);
        Broadcast{Cue(q.f-shutter)}.expose(w,h,.24f,picture,lights);
        expose(w,h,.52f,picture,lights);
        Broadcast{Cue(q.f+shutter)}.expose(w,h,.24f,picture,lights);
        for(int k=0;k<2;k++){
            int span=max(1,int(w*(k?.028f:.007f)));
            for(int j=0;j<h;++j){
                V sum;
                for(int i=-span;i<w;++i){
                    if(i+span<w)sum+=lights[j*w+i+span];
                    if(i-span>0)sum+=-lights[j*w+i-span-1];
                    if(i>=0)temp[j*w+i]=sum/(2*span+1.f);
                }
            }
            for(int i=0;i<w;++i){
                V sum;
                for(int j=-span;j<h;++j){
                    if(j+span<h)sum+=temp[(j+span)*w+i];
                    if(j-span>0)sum+=-temp[(j-span-1)*w+i];
                    if(j>=0)lights[j*w+i]=sum/(2*span+1.f);
                }
            }
            for(int i=0;i<w*h;i++)picture[i]+=lights[i]*(k?.954f:.252f);
        }
        vector<unsigned char> rgb(w*h*3);
        auto byte=[](float v){return (unsigned char)(.5f+255*clamp1(v));};
        for(int i=0;i<w*h;i++){
            V c=picture[i];rgb[3*i]=byte(c.x);rgb[3*i+1]=byte(c.y);rgb[3*i+2]=byte(c.z);
        }
        fwrite(rgb.data(),1,rgb.size(),stdout);
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),start=atoi(argv[4]),count=atoi(argv[5]);
    for(int i=0;i<count;i++)Broadcast{Cue(start+i)}.print(w,h);
}
