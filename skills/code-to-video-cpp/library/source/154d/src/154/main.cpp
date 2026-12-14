#include "stage.hpp"

// Two cast, bevelled vanes. Their complementary inside edges form the mark.
// All surfaces, including the backs, remain visible during the turn.
using namespace art;
struct Outline {
    vector<V> p;
    void line(float x,float y){p.push_back({x,y});}
    void arc(V b,V c,V d,int steps=18){
        V a=p.back();
        for(int i=1;i<=steps;i++)p.push_back(cubic(a,b,c,d,i/float(steps)));
    }
    void vane(int side){
        if(side<0){
            line(.076f,.945f);line(-.565f,-.118f);line(-.065f,-.118f);line(-.45f,-1.153f);
            arc({-.987f,-.954f},{-1.29f,-.772f},{-1.57f,-.294f});
        }else{
            line(.707f,.945f);line(.012f,.143f);line(.554f,.143f);line(-.317f,-1.153f);
            arc({.64f,-1.076f},{1.29f,-.818f},{1.57f,-.294f});
        }
        float k=side;
        line(k*.937f,-.212f);
        arc({1.50f*k,-.17f},{1.882f*k,-.083f},{2.061f*k,.316f});
        line(k*1.111f,.354f);
        arc({1.94f*k,.486f},{2.34f*k,.602f},{2.58f*k,1.165f});
        arc({2.07f*k,1.087f},{1.56f*k,.998f},{1.13f*k,.963f});
        if(side>0)reverse(p.begin(),p.end());
    }
    static float det(V a,V b,V c){return cross(b-a,c-a).z;}
    void cast(Stage& s){
        int n=p.size();
        float area=0;
        for(int i=0;i<n;i++)area+=cross(p[i],p[(i+1)%n]).z;
        if(area<0)reverse(p.begin(),p.end());
        vector<int> pending;
        int root=s.verts.size();
        for(int side:{1,-1})for(auto a:p){
            s.verts.push_back({s.F(a+Z*(.128f*side)),s.F.z*side,{},a.x,a.y});
        }
        for(int i=0;i<n;i++)pending.push_back(i);
        // Triangulate the flat of the casting without filling across a notch.
        while(pending.size()>2){
            int size=pending.size();bool ok=false;
            for(int j=0;j<size;j++){
                int i=pending[(j+size-1)%size],k=pending[(j+1)%size],m=pending[j];
                V a=p[i],b=p[m],c=p[k];
                if(det(a,b,c)<=0)continue;
                bool valid=true;
                for(int l:pending)if(l!=i&&l!=k&&l!=m){
                    if(min({det(a,b,p[l]),det(b,c,p[l]),det(c,a,p[l])})>=-.0000002f){
                        valid=false;break;
                    }
                }
                if(valid){
                    for(int r:{root,root+n})s.tri.push_back({r+i,r+m,r+k,2});
                    pending.erase(pending.begin()+j);ok=true;break;
                }
            }
            if(!ok)std::exit(70);
        }
        vector<V> miter;
        for(int i=0;i<n;i++){
            V a=unit(cross(p[i]-p[(i+n-1)%n],Z)),b=unit(cross(p[(i+1)%n]-p[i],Z));
            V h=unit(a+b);miter.push_back(h/max(.365f,dot(a,h)));
        }
        for(int i=0;i<n;i++){
            int j=(i+1)%n;
            V E=unit(cross(p[j]-p[i],Z));
            auto normal=[&](int k){return len(miter[k])<1.02f?unit(miter[k]):E;};
            for(int l=0;l<=17;l++){
                int k0=s.verts.size();
                int side=l<9?1:-1;
                float ang=pi*.5f*(side>0?l:(17-l))/8;
                float z=side*(.102f+.026f*cs(ang));
                for(int k:{i,j}){
                    V q=p[k]+.026f*sn(ang)*miter[k]+Z*z;
                    V N=normal(k)*sn(ang)+Z*(side*cs(ang));
                    s.verts.push_back({s.F(q),s.F.dir(N),{},p[k].x,p[k].y});
                }
                if(l){
                    s.tri.push_back({k0-2,k0,k0+1,3});s.tri.push_back({k0-2,k0-1,k0+1,3});
                }
            }
        }
    }
};
struct Identity {
    Stage&s;
    float f,close;
    Identity(Stage&s,float f):s(s),f(f),close(S(42,96,f)){
        float slide=S(100,161,f);
        V look(0,.012f,0);float d=15.f;
        s.cam=View(s.W,s.H,look+d*Z,look,d/(8.73f-1.67f*close+.25f*slide+.24f*g(f,65,10)));
    }
    void flight(int side){
        float u=f-(side>0?4:0),k=side;
        float offset=cue(u,{{-9,.56f},{21,.68f},{51,.94f},{74,.42f},{93,.0f},{97,.024f},{103,0}});
        float sweep=cue(u,{{-8,-.59f},{13,-.22f},{42,1.285f},{66,-.09f},{78,-.35f},{94,.031f},{103,0}});
        float dip=cue(u,{{-5,-.39f},{20,.19f},{44,-.12f},{64,-.17f},{78,.105f},{96,-.008f},{104,0}});
        float incline=cue(u,{{-5,-.28f},{21,.20f},{44,.09f},{67,-.26f},{95,.04f},{105,0}});
        float y=.23f*sn(u*.074f-.37f)*(1-close);
        V hinge(.40f*k,0,0);
        Frame F=pose({k*offset,y,.22f*sn(.080f*u)*(1-close)},k*sweep,incline,k*dip);
        F.p+=hinge-F.dir(hinge);
        Local part(s,F);
        Outline path;path.vane(side);path.cast(s);
    }
    V lacquer(Surface h,int x,int y){
        if(h.mat==1)return rgb(0xfbfcfc);
        V n=h.n,v=h.view;
        V R=2*dot(v,n)*n-v;
        float e=sq(1-pos(dot(v,n)));
        float L=pos(dot(n,unit(V(-.54f,.82f,.51f))));
        float high=R.y+.25f*R.x;
        float streak=-3.4f+7.5f*S(91,133,f);
        float sweep=bell((h.p.x-.56f*h.p.y-streak)/.44f);
        V ink=mix(rgb(0x08132d),rgb(0x173c84),S(-1.2f,1.7f,h.v-.15f*h.u));
        ink=ink*(.48f+.65f*L)+rgb(0x061434)*pos(R.x);
        V c=ink+V(13,31,56)*S(.21f,.95f,high);
        if(h.mat==3){
            float band=S(.11f,.79f,high)*S(1.03f,.96f,high);
            c+=V(35,81,129)*band+V(10,42,90)*(.6f+.4f*sn(R.x*9.6f));
            c+=V(76,112,135)*(g(high,.69f,.091f)+g(high,-.84f,.047f));
            c+=V(66,116,162)*e;
        }
        c+=V(26,68,122)*sweep*(.49f+.51f*L);
        c+=V(45,78,150)*pos(high)*.47f;
        c+=V(3,5,12)*S(-1,1,h.u);
        return c;
    }
    void shot(){
        flight(-1);flight(1);
        s.develop([&](Surface h,int x,int y){return lacquer(h,x,y);});
        // Soft studio falloff on the white infinity wall.
        vector<V> wall(s.w*s.h);
        for(int i=0;i<s.w*s.h;i++){
            float depth=s.z[i];
            if(depth>0) wall[i]=white*(.95f+.29f*clamp(15.f-1.f/depth,-2.35f,.75f));
        }
        float scale=s.w/1024.f;
        auto shadow=s.blur(wall,int((20-8*close)*scale),3);
        auto airy=s.blur(wall,int(47*scale),3);
        for(int i=0;i<s.w*s.h;i++){
            int x=i%s.w,y=i/s.w;
            if(!s.z[i]){
                float a=sample(shadow,s.w,s.h,x-4*scale,y-(31-19*close)*scale).x;
                float b=sample(airy,s.w,s.h,x-7*scale,y-19*scale).x;
                float radial=sq(x/float(s.w)-.35f)+sq(y/float(s.h)-.25f);
                s.color[i]=rgb(0xfffefd)-V(14,9,4)*radial-V(40,36,27)*a-V(19,15,9)*b;
            }
            s.color[i]+=white*(.6f*randpm(i,104));
        }
        s.emit();
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 64;
    int w=atoi(argv[2]),h=atoi(argv[3]),a=atoi(argv[4]),k=atoi(argv[5]);
    for(int f=a;f<a+k;f++){Stage s(w,h,3,f/143.f,'a');Identity(s,f).shot();}
}
