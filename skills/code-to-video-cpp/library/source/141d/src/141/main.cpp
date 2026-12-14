#include "ink3.hpp"
#include "coast.hpp"

constexpr float degree=PI/180;
V geo(float lon,float lat){
    float a=lon*degree,b=lat*degree;
    return {cosf(b)*sinf(a),sinf(b),cosf(a)*cosf(b)};
}
struct Port{float lon,lat;V anchor()const{return geo(lon,lat);}};
constexpr Port atlantic{-74,40.65f},europe{-9.16f,38.71f};
struct Route {
    Port from,to; float start,duration,altitude,demand;
};
// Illustrative traffic. Bursts converge on an Atlantic hub, cross as a single
// trunk and fan out to the south and east. None of these are measured counts.
constexpr Route itinerary[]={
    {{-123,49.24f},atlantic,-12,31,.325f,.54f},
    {{-118,34},atlantic,-8,34,.364f,.71f},
    {{-99.13f,19.4f},atlantic,-5,28,.393f,.34f},
    {{-77,-12},atlantic,0,34,.412f,.53f},
    {{-46.61f,-23.5f},atlantic,4,32,.392f,.62f},
    {{-70.6f,-33.4f},atlantic,8,32,.501f,.64f},
    {{-149.91f,61.2f},atlantic,3,29,.285f,.32f},
    {atlantic,europe,30,28,.476f,1},
    {europe,{10.75f,59.91f},58,24,.208f,.41f},
    {europe,{28.9f,41.02f},61,31,.304f,.42f},
    {europe,{-17.4f,14.68f},64,27,.301f,.54f},
    {europe,{3.4f,6.45f},67,28,.345f,.61f},
    {europe,{18.4f,-33.9f},62,39,.543f,.75f},
    {europe,{36.8f,-1.27f},69,33,.451f,.59f},
    {europe,{55.3f,25.2f},72,36,.434f,.52f},
    {europe,{72.9f,19.17f},66,41,.479f,.74f},
    {europe,{103.9f,1.3f},75,48,.602f,.69f}
};
struct Arc {
    static constexpr int n=88;
    V points[n+1];float distance[n+1];
    Arc(const Route& r){
        V a=r.from.anchor(),b=r.to.anchor();
        float theta=acosf(clamp(dot(a,b),-1.f,1.f));
        distance[0]=0;
        for(int i=0;i<=n;i++){
            float u=i/float(n);
            V d=unit(a*sinf(theta*(1-u))+b*sinf(theta*u));
            points[i]=d*(1.009f+r.altitude*sinf(PI*u));
            if(i)distance[i]=distance[i-1]+len(points[i]-points[i-1]);
        }
        for(int i=0;i<n;i++)distance[i]/=distance[n];
        distance[n]=1;
    }
    V along(float u)const{
        if(u<=0)return points[0];if(u>=1)return points[n];
        int k=int(std::upper_bound(distance,distance+n+1,u)-distance);
        return mix(points[k-1],points[k],rise(u,distance[k-1],distance[k]));
    }
};
void planet(Studio&s){
    static Coast map;
    V light=unit(s.eye.dir*.359f-s.eye.right*.59f-s.eye.down*.794f);
    float px=1/s.eye.scale;
    V origin=s.eye.project({});
    for(int y=0;y<s.eye.h;y++)for(int x=0;x<s.eye.w;x++){
        int i=y*s.eye.w+x;
        float dx=(x+.5f-origin.x)*px,dy=(y+.5f-origin.y)*px;
        float norm=sq(dx)+sq(dy);
        if(norm>1){
            float d=sqrtf(norm)-1;
            s.image.p[i]=V{3,9,22}+V{9,34,64}*expf(-2.3f*d)+V{9,101,162}*expf(-59.f*d);
            continue;
        }
        float dz=sqrtf(1-norm);s.depth[i]=origin.z+dz;
        V v=s.eye.right*dx+s.eye.down*dy+s.eye.dir*dz;
        float lat=asinf(clamp(v.y,-1.f,1.f))/degree,lon=atan2f(v.x,v.z)/degree;
        float cosLat=sqrtf(max(0.f,1-v.y*v.y));
        float front=max(0.f,dot(v,light));
        float softness=.488f+.418f*front,limb=powf(1-dz,3);
        float gr=1-smooth(min(fabsf(lon-roundf(lon/15)*15)*cosLat,fabsf(lat-roundf(lat/15)*15)),.036f,.21f);
        V ocean=V{6,22,49}+V{3,23,37}*front+V{18,64,94}*(gr*.535f);
        bool land=map.land(lon,lat);
        V landcolor=V{11,83,127}*softness;
        float ydot=lat/.99f;int row=int(roundf(ydot));
        int count=max(1,int(roundf(326.f*cosf(row*.99f*degree))));
        float xdot=lon/360.f*count+(row&1)*.5f;
        int col=int(roundf(xdot));
        float dist=sqrtf(sq(xdot-col)+sq(ydot-row));
        float lightdot=random01(9233u*unsigned(row)+unsigned(col));
        float lit=1-smooth(dist,.201f,.397f);
        if(land){
            float edge=map.land(lon+.37f,lat+.314f)&&map.land(lon-.37f,lat-.314f)?0.f:1.f;
            landcolor=landcolor+V{57,131,158}*(edge*.647f*softness);
            landcolor=landcolor+mix(V{28,119,169},V{143,230,255},sq(lightdot))*(lit*.763f*softness);
        }
        V color=land?landcolor:ocean;
        s.image.p[i]=color+V{24,115,197}*limb+V{151,194,197}*powf(1-dz,16.f);
    }
}
void beacon(Studio& s,V p,float age,float size){
    if(age<0)return;
    V a=arbitrary(p),b=cross(p,a),c=p*1.014f;
    float r=1-smooth(age,0,16),pulse=.56f+.44f*cosf(.29f*age);
    s.sphere(c,size*(1+.691f*r+.117f*pulse),V{255,228,142},.37f,.97f);
    for(int j=0;j<48;j++){
        float u=j*2*PI/48,v=(j+1)*2*PI/48;
        auto point=[&](float theta){return unit(c+(a*cosf(theta)+b*sinf(theta))*size*(1.693f+1.946f*sqrtf(1-r)))*1.012f;};
        s.stroke(point(u),point(v),(.0025f+.004f*r)*(.733f+pulse*.41f),V{255,141,50}*(.734f+.246f*r));
    }
}
void transmit(Studio &s,const Route &r,float t){
    if(t<=r.start)return;
    Arc a(r);
    float u=rise(t,r.start,r.start+r.duration),amp=r.demand;
    float fade=r.start<20?1-.694f*smooth(t,41,111):1;
    float radius=(.0032f+.0052f*amp)*fade;
    V ink=mix(V{250,73,26},V{255,147,38},amp)*(.55f+.51f*fade);
    for(int i=0;i<a.n;i++){
        if(a.distance[i]>=u)break;
        float edge=min(a.distance[i+1],u);
        s.stroke(a.points[i],a.along(edge),radius,ink);
    }
    for(int k=0;k<7;k++){
        float tail=(t-r.start-k*(19.f-8.f*amp))/r.duration;
        if(tail<0||tail>=1)continue;
        if(k>0&&r.start<20&&k*(19.f-8.f*amp)>r.duration*1.637f)continue;
        V c=a.along(tail);
        for(int i=0;i<12;i++){
            float u0=tail-i*.007f,u1=u0-.007f;
            if(u0<=0)break;
            s.stroke(a.along(u0),a.along(u1),radius*(1.971f-.08f*i),mix(V{255,247,172},ink,i/12.f));
        }
        s.sphere(c,(.012f+.011f*amp)*fade,V{255,248,210},.44f,.963f);
    }
}
void frame(int w,int h,float t,unsigned char* dst){
    float travel=smooth(t,-25,167),lon=-79+104*travel,lat=11.2f+4.6f*sinf(t*.039f);
    V axis=geo(lon,lat);
    Studio s(w,h,w>=880?3:4,{0,.082f,0},axis,4.589f+.255f*sinf(PI*t/143));
    planet(s);
    for(auto r:itinerary){
        transmit(s,r,t);
        if(r.start<20)beacon(s,r.from.anchor(),t-r.start,.0161f);
        if(r.start>50)beacon(s,r.to.anchor(),t-r.start-r.duration,.0176f);
    }
    beacon(s,atlantic.anchor(),t+1,.029f);beacon(s,europe.anchor(),t-58,.029f);
    s.image.diffuse(.574f,{85,64,54},1.16f);s.image.finish(dst);
}
int main(int argc,char**argv){return movie(argc,argv,frame);}
