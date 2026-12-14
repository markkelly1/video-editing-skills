#include "film.hpp"

struct Dawn{
    Film &f,&mirror;
    float t;
    float u=t/6.f;
    float rise=s(-.036f,.916f,u);
    float amber=s(.016f,.391f,u),day=s(.415f,.963f,u);
    V sun=norm(V(.026f+.211f*rise,-.073f+.287f*rise,1));
    V eye={-1.241f+2.622f*s(-.136f,1.154f,u),1.477f,-4.215f+.376f*u};
    V target={.394f-.351f*u,1.971f,24.5f};
    V hull={-5.875f+11.917f*u,.047f,9.837f+.536f*cosf(pi*u)};
    V grade(int night,int red,int noon)const{return mix(mix(rgb(night),rgb(red),amber),rgb(noon),day);}
    V heavens(V d)const{
        d=norm(d);
        float angle=acosf(clamp(dot(sun,d),-.99999f,.99999f));
        float h=s(.012f,.391f,d.y);
        V high=grade(0x171648,0x5a4189,0x136db4),low=grade(0x7d72b5,0xff926b,0xffedb8);
        V band=grade(0x36326f,0xe95465,0x33add8);
        V c=mix(mix(low,band,s(0.f,.461f,h)),high,s(.217f,1.f,h));
        float halo=bell(angle*4.416f)*(.243f+.757f*amber);
        c+=mix(V(.312f,.086f,.041f),V(.414f,.32f,.092f),day)*halo;
        c+=V(.186f,.316f,.215f)*bell(angle*9.63f)*amber;
        float disc=s(.061f,.0591f,angle);
        return mix(c,mix(V(1.204f,.934f,.495f),V(1.266f,1.219f,.947f),day),disc);
    }
    Film* screen=nullptr;
    float polarity=1.f;
    V refl(V p){p.y*=polarity;return p;}
    void facet(V p,V q,V r,V color){screen->face({refl(p),color},{refl(q),color},{refl(r),color});}
    void ridge(V a,V b,V c,float height,float scale,unsigned k){
        V n=norm(cross(b-a,c-a));if(n.y<0)n=-n;
        V p=(a+b+c)/3.f;
        float h=p.y/height;
        float face=sat(.219f+.849f*dot(n,norm(V(.878f,.278f+.179f*rise,-.379f))));
        float light=s(.293f,.553f,rise+.484f*h);
        float snow=s(.595f,.642f,h+.132f*(rnd(k)-.5f)+.197f*sq(n.y)-.076f);
        V dark=grade(0x131839,0x342054,0x15456b);
        V lit=grade(0x5b4e99,0xff5146,0x38afbb);
        V shade=mix(dark,lit,.099f+.833f*face*light);
        V cap=mix(grade(0x58549d,0x976ab0,0x7dacca),grade(0xc5c4ff,0xffdba7,0xffffd9),sat(.088f+.997f*face*light));
        V col=mix(shade,cap,snow*scale);
        col*=(.903f+.208f*rnd(k*911u))*(.714f+.286f*s(.02f,.431f,h));
        V haze=grade(0x55517d,0xe57882,0x8bc8d4);
        col=mix(col,haze,.573f*s(14.f,52.f,p.z)+.112f*s(.326f,.01f,h));
        facet(a,b,c,col);
    }
    void mountain(float x,float z,float h,float rx,float rz,unsigned seed,int count=12,float snow=1.f){
        V apex={x,h,z};
        vector<V> earlier(count,apex),next(count);
        for(int layer=0;layer<4;layer++){
            for(int i=0;i<count;i++){
                unsigned k=seed+(i+293*layer)*77413;
                float angle=tau*(i+.33f*(rnd(k+91)-.5f))/count;
                float slope=(layer+1)*.25f+.105f*(rnd(k+16)-.5f);
                float r=slope*(.766f+.488f*rnd(seed+i*9919u));
                float y=h*(layer==3?0:1.f-slope+.12f*(rnd(k+21)-.5f));
                next[i]={x+rx*r*cosf(angle),y,z+rz*r*sinf(angle)};
            }
            for(int i=0;i<count;i++){
                int j=(i+1)%count;
                unsigned k=seed+783*i+15573*layer;
                V a=earlier[i],b=earlier[j],c=next[j],d=next[i];
                if(layer>0)ridge(a,b,c,h,snow,k);
                ridge(a,d,c,h,snow,k+5);
            }
            swap(earlier,next);
        }
    }
    void evergreen(V p,float h,unsigned seed){
        V pine=grade(0x101439,0x29143e,0x063245);
        V light=grade(0x1b2257,0x743354,0x097966);
        for(int k=0;k<3;k++){
            V top=p+Y*(h*(.651f+.1745f*k));
            float bottom=k==0?0:.062f+.216f*k;
            auto foot=[&](int i){
                float theta=tau*i/5.f+rnd(seed+k);
                float r=h*(.214f-.052f*k);
                return p+V(r*cosf(theta),bottom*h,r*sinf(theta));
            };
            for(int j=0;j<5;j++){
                V a=foot(j),b=foot(j+1);
                float lit=sat(.179f+.618f*(a.x+b.x-2*p.x)/h);
                facet(a,b,top,mix(pine,light,lit+.131f*rnd(j+seed)));
            }
        }
    }
    void shore(int side){
        V near=grade(0x131234,0x351640,0x074857),far=grade(0x2d2a61,0xa84362,0x149a85);
        for(int k=0;k<3;k++){
            float end=side<0?3.25f:5.36f;
            float z=14.451f+k*3.3f+(side<0?.547f:-.824f);
            auto point=[&](int i){
                float x=end+k*.853f+.753f*i;
                unsigned key=1919u*i+side*673u+k*883u;
                return V(side*x, i==0?0.f:(.196f+.082f*i)*(.391f+1.613f*rnd(key+1)),z+.486f*sinf(i*2.9f+k));
            };
            for(int i=0;i<21;i++){
                auto a=point(i),b=point(i+1);
                V c=b-Y*b.y-Z*(.882f+.415f*b.y),d=a-Y*a.y-Z*(.882f+.415f*a.y);
                unsigned key=8876u*i+side*439u+k*163u;
                facet(a,b,c,mix(near,far,.313f+.351f*rnd(key)));
                facet(a,d,c,mix(near,far,.224f*rnd(key+1)));
                if(i&&k==0){
                    for(int j=0;j<3;j++){
                        V p=mix(a,b,(j+.5f)/3.f)-Y*.116f;
                        evergreen(p,(.664f+.079f*i)*(.544f+.948f*rnd(key+j*541u)),key+117*j);
                    }
                }
            }
        }
    }
    void peaks(){
        for(int i=0;i<13;i++){
            float x=(i-6)*6.675f;
            float h=(3.544f+5.13f*rnd(51784u*i))*mix(.526f,1.f,s(1.f,18.1f,abs(x)));
            mountain(x,43.f+7.13f*rnd(i+16),h,8.1f,7.88f,827u*i,10);
        }
        mountain(-13.82f,30.631f,7.452f,9.717f,7.4f,7845);
        mountain(-8.896f,23.297f,6.013f,6.474f,5.13f,6943);
        mountain(-4.168f,24.124f,8.293f,8.515f,7.34f,88173,13);
        mountain(-1.159f,23.627f,4.844f,5.247f,4.51f,638137);
        mountain(11.256f,27.96f,7.317f,9.131f,7.717f,64427);
        mountain(7.017f,28.255f,5.211f,6.579f,6.873f,80136);
        mountain(14.069f,23.615f,5.368f,7.921f,5.829f,913772);
        shore(-1);shore(1);
    }
    void boat(){
        float bank=.044f*sinf(4.323f*t);
        auto point=[&](float x,float y,float z){
            V p=hull+rot(rot(V(x,y,z),X,bank),Y,.226f+.157f*sinf(t));
            p.y=max(0.f,p.y);
            return p;
        };
        V hullRed=grade(0xff6f6b,0xc72431,0xdf3617);
        for(int side:{-1,1}){
            auto rail=[&](int i,int top){
                float x=i/4.f-1;
                float w=(1.f-powf(abs(x),2.2f))*.278f;
                return top?point(x*1.066f,.166f+sq(x)*.089f,side*w):point(x*.855f,-.056f,side*w*.624f);
            };
            for(int i=0;i<8;i++){
                V a=rail(i,0),b=rail(i+1,0),c=rail(i+1,1),d=rail(i,1);
                facet(a,b,c,hullRed*(.616f+.253f*rnd(573*i)));facet(a,c,d,hullRed*(.706f+.239f*rnd(781*i)));
                facet(d,c,point(0,.178f,0),rgb(0x371d32));
                V band=grade(0xffcc7e,0xff9954,0xfe8a46);
                facet(c,d,d-Y*.024f,band);facet(c,d-Y*.024f,c-Y*.024f,band);
            }
        }
        auto line=[&](V a,V b,float width,V color){
            screen->tube(2,6,[&](float k){return std::pair{refl(mix(a,b,k)),width};},
                [&](V,V,float,float){return color;},Z);
        };
        V top=point(.044f,2.229f,0);
        line(point(.046f,.123f,0),top,.0131f,rgb(0x322344));
        V pale=grade(0xc8c5ff,0xffebc0,0xfff9d9);
        line(top,point(.943f,.244f,0),.0053f,pale*.876f);
        line(top,point(-1.031f,.246f,0),.0056f,pale*.883f);
        for(int side:{-1,1}){
            float length=side>0?.791f:1.057f;
            for(int i=0;i<4;i++){
                auto sail=[&](float u,float v){
                    float x=.068f+length*u*(1.f-v);
                    float y=.309f+(side>0?1.351f:1.743f)*v-.058f*u;
                    return point(.046f+side*x,y,-.328f*sinf(pi*u)*(1.f-v)-.044f*sinf(pi*v));
                };
                float u=i*.25f;
                V a=sail(u,0),b=sail(u+.25f,0),c=sail(0,1);
                V color=pale*(side>0?.974f:(.66f+.335f*sinf(pi*(u+.131f))));
                facet(a,b,c,color);
            }
        }
        facet(top,point(.04f,2.067f,0),point(-.324f,2.104f,.073f*sinf(6*t)),hullRed);
    }
    void stars(){
        if(amber>.994f)return;
        for(int i=0;i<331;i++){
            unsigned key=155739u*i+49618u;
            V pos=eye+V((rnd(key)-.5f)*1.326f,.076f+.385f*rnd(key+45),1)*48.f;
            float alpha=(1.f-amber)*(.241f+.669f*rnd(key+7));
            screen->mote(refl(pos),.046f+.088f*rnd(key+891),V(.749f,.901f,1),alpha);
        }
    }
    void view(Film& image,float direction){
        polarity=direction;screen=&image;
        image.aim(eye,target,1.468f);
        image.sky([&](V d,int,int){return heavens(V(d.x,d.y*direction,d.z));});
        peaks();stars();boat();
    }
    V sample(float x,float y){
        x=clamp(x-.5f,0.f,mirror.W-1.001f);y=clamp(y-.5f,0.f,mirror.H-1.001f);
        int ix=int(x),iy=int(y);float u=x-ix,v=y-iy;
        Pixel* p=&mirror.pix[iy*mirror.W+ix];
        return mix(mix(p[0].c,p[1].c,u),mix(p[mirror.W].c,p[mirror.W+1].c,u),v);
    }
    void facetWater(V a,V b,V c){
        V n=norm(cross(a-b,c-b));if(n.y<0)n=-n;
        auto project=[&](V p){
            V r=p-eye;
            V w=r-n*(2.f*dot(n,r));w.y=-w.y;
            Screen reflected=mirror.project(eye+w);
            return f.project(p,V(reflected.x,reflected.y,p.z));
        };
        float slope=clamp(11.4f*n.z+4.017f*n.x,-.18f,.18f);
        V mid=(a+b+c)/3.f,h=hull-mid;
        float wake=bell((abs(h.z)-.283f*h.x)*7.284f)*s(.23f,1.472f,h.x)*s(4.f,1.3f,h.x);
        V ray=norm(mid-eye);
        V reflected=ray-n*(2*dot(n,ray));
        float glint=bell((reflected.x-sun.x)*37.f)*bell((reflected.y-sun.y)*6.73f)*amber;
        V streak=V(.324f,.219f,.097f)*(glint*(.41f+.56f*wave(mid.z*13.101f-t*3.392f)))+white*(wake*.317f);
        V pigment=grade(0x171741,0x3d226e,0x007e9e);
        V light=grade(0x6460b1,0xf5908b,0x50dacf);
        f.fill(project(a),project(b),project(c),[&](V p){
            V col=sample(p.x,p.y);
            float distance=s(.431f,23.f,p.z);
            float blend=.434f+.349f*distance+.266f*s(.471f,1.f,luma(col));
            V lake=mix(pigment,light,.196f+slope);
            return mix(lake,col,sat(blend+.34f*slope))+streak;
        });
    }
    void water(){
        constexpr int cols=94,rows=113;
        array<V,cols+1> last{},next{};
        for(int j=0;j<=rows;j++){
            for(int i=0;i<=cols;i++){
                unsigned key=86417u*i+187958u*j;
                float z=(j+.365f*(rnd(key+36)-.5f))*.247f;
                if(j==rows)z=74.f;
                float x=(i-.5f*cols+.458f*(rnd(key)-.5f))*.723f*max(1.f,z/24.f);
                float d=abs(z-hull.z)-.26f*(hull.x-x);
                float wave=.00132f*sinf(x*1.672f+z*3.02f+t*1.319f)+.00061f*sinf(z*7.993f-t*2.45f+x*.928f);
                wave+=.0056f*bell(d/.373f)*bell((x-hull.x+.7f)/2.17f)*s(0,.41f,hull.x-x)*cosf(d*9);
                next[i]=V(x,wave*s(21.f,10.497f,z),z);
            }
            if(j)for(int i=0;i<cols;i++){
                V a=last[i],b=last[i+1],c=next[i+1],d=next[i];
                if((i+j)%2)std::swap(a,b),std::swap(d,c);
                facetWater(a,b,c);facetWater(a,c,d);
            }
            swap(last,next);
        }
    }
    void draw(){
        view(mirror,-1);view(f,1);
        water();f.read();
        f.glow(.73f,.238f,6);
    }
};
int main(int argc,char** argv){
    if(argc!=6)return 2;
    int W=atoi(argv[2]),H=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
    for(int frame=first;frame<first+n;frame++){
        Film f(W,H,2),reflection(W,H,2);
        Dawn{f,reflection,frame/24.f}.draw();
        f.print(frame,.001f,.271f);
    }
}
