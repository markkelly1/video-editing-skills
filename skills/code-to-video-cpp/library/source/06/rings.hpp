#pragma once
namespace rings {
const V planet(-44,0,53), sun=unit(V(.93,.38,.27)),solar(1,.79,.54);
constexpr float rp=40.f;
struct Moon {
    static constexpr int n=154;
    struct Node {V p,n;float a;};
    vector<Node> v;
    vector<array<int,3>> t;
    // Overlapping rims and rough radially eroded floors on four spatial scales.
    static float height(V p){
        float h=fBm(p*3,6)*.104f+fBm(p*27,4)*.019f;
        for(float f:{2.f,4.4f,10.f,23.f}){
            V q=p*f+V(.03,.38,-.15);
            int x=floorf(q.x),y=floorf(q.y),z=floorf(q.z);
            float d=10,r=.1f;
            for(int a=-1;a<=1;a++)for(int b=-1;b<=1;b++)for(int c=-1;c<=1;c++){
                u32 s=hash32(u32(x+a)+7793u*u32(y+b)+19383291u*u32(z+c));
                V o=V(x+a,y+b,z+c)+V(.2,.2,.2)+V(rand01(s),rand01(s+1),rand01(s+2))*.6f;
                float d2=len2(q-o);
                if(d2<d){d=d2;r=.22f+.25f*rand01(s+3);}
            }
            float m=sqrtf(d)/r;
            h+=(.057f*bell((m-.95f)*7)-.14f*step(.94f,.39f,m)+.019f*bell(m*6))/f;
        }
        return h;
    }
    Moon(){
        for(int face=0;face<6;face++){
            int i=v.size();
            V a=face<2?V(1,0,0):face<4?V(0,1,0):V(0,0,1);
            a*=face%2?-1:1;
            V b=face<2?V(0,1,0):V(1,0,0),c=cross(a,b);
            for(int y=0;y<=n;y++)for(int x=0;x<=n;x++){
                V p=unit(a+b*(2.f*x/n-1)+c*(2.f*y/n-1));
                float d=height(p);
                float albedo=.64f+.72f*fBm(p*6)+.45f*fBm(p*62,3)+d*1.9f;
                v.push_back({p*(1+d)*V(.997,.89f,1.045),{},albedo});
                if(x&&y){
                    int j=i+y*(n+1)+x;
                    t.push_back({j-n-2,j-n-1,j-1});
                    t.push_back({j-n-1,j,j-1});
                }
            }
        }
        for(auto f:t){
            V a=v[f[0]].p,b=v[f[1]].p,c=v[f[2]].p;
            V n=unit(cross(b-a,c-a));
            for(int i:f)v[i].n+=n;
        }
        for(auto& k:v)k.n=unit(k.n);
    }
    void draw(Image& im,Camera& cam,V pos,float tm){
        vector<V> p(v.size()),c(v.size());
        auto rot=[&](V a){return rz(ry(a,.28f+tm*.75f),.36f-.56f*tm);};
        for(int i=0;i<int(v.size());i++){
            const Node& u=v[i];V r=rot(u.p),n=rot(u.n),h=pos+r;
            p[i]=cam.project(h);
            V d=unit(cam.eye-h);
            float nd=dot(n,sun),cosi=dot(unit(r),sun);
            float primary=max(0.f,nd)*step(-.17f,.15f,cosi)*step(-.03f,.03f,h.y);
            float limb=powf(sat(1-dot(d,n)),4);
            float refl=sat(.4f-.5f*n.y-.3f*n.x);
            c[i]=(solar*(primary*1.42f*(1+.42f*limb))+
                 V(.06,.118,.22)*(.14f+.56f*refl+.3f*limb)*(.76f+.24f*nd)+V(.118,.082,.045)*sat(-n.x)*sat(-r.x+.13f)+V(.073,.057,.035)*sat(-n.y)*
                 step(-.2f,.2f,h.y))*u.a;
        }
        for(auto f:t){
            V a=p[f[0]],b=p[f[1]],d=p[f[2]];
            if((b.x-a.x)*(d.y-a.y)-(b.y-a.y)*(d.x-a.x)<0)continue;
            V c0=c[f[0]],c1=c[f[1]],c2=c[f[2]];
            im.tri(a,b,d,[&](float u,float v,float w){return c0*u+c1*v+c2*w;});
        }
    }
};
// A belt of refractory dark dust lies just inside the breach. Its albedo
// follows orbital radius through the shot and does not follow the camera.
inline float albedo(float r){
    return .216f+.784f*step(.44f,1.64f,fabsf(r-66.54f));
}
inline float ringProfile(float r){
    float q=.72f+fBm(r*.95f,-3,4)+.42f*fBm(r*12,-6,4);
    q+=.13f*sinf(r*17.f)+.09f*sinf(41*r+2*sinf(r*3.f));
    q*=1-.98f*step(1.4f,1.2f,fabsf(r-61.5f));
    q*=1-.79f*step(.43f,.32f,fabsf(r-65.72f));
    q*=1-.95f*step(.14f,.068f,fabsf(r-70.55f));
    q*=1-.84f*step(.32f,.18f,fabsf(r-71.8f));
    q*=1-.88f*step(2.f,1.83f,fabsf(r-52));
    return max(0.f,q)*step(47.f,48.f,r)*step(85.f,83.f,r);
}
struct Tracks {
    static constexpr int n=65536;
    float q[5][n];
    Tracks(){
        for(int i=0;i<n;i++)q[0][i]=ringProfile(40.f+i*(50.f/n));
        for(int j=1;j<5;j++){
            int w=4<<(2*j);float s=0;
            for(int i=0;i<w;i++)s+=q[0][i];
            for(int i=0;i<n;i++){
                q[j][i]=s/w;
                s+=q[0][min(n-1,i+w/2)]-q[0][max(0,i-w/2)];
            }
        }
    }
    float at(float r,float footprint)const{
        if(r<=40||r>=89)return 0;
        float x=(r-40)*(n/50.f);
        int i=int(x);
        float level=clamp(log2f(footprint*.7f*n/50.f)*.5f-.70f,0.f,3.999f);
        int j=int(level);
        return mix(mix(q[j][i],q[j][i+1],x-i),mix(q[j+1][i],q[j+1][i+1],x-i),level-j);
    }
};
inline float occult(V point,V moon){
    V d=moon-point;
    float z=dot(d,sun);
    return z>0?step(.78f,1.04f,len(d-sun*z)):1;
}
inline V gas(V n){
    float lat=n.y*22.f,az=atan2f(n.x,n.z)*8.f;
    float X=az,Y=lat;
    for(V e:{V(21.f,2.5f,1.1f),V(18.1f,4.2f,.46f),V(18.8f,4.25f,.28f),V(20.7f,.89f,.38f),V(21.45f,1.f,.25f)}){
        float a=(X-e.x)/e.z,b=(Y-e.y)/e.z;
        float mag=expf(-(a*a+b*b*1.18f));
        rotate(a,b,mag*4);
        X=e.x+a*e.z;Y=e.y+b*e.z;
    }
    float f=fBm(X*5,Y*4,5),h=fBm(X*16+f*5,Y*13+f*7,4);
    float lat2=Y+.49f*f+.12f*h;
    float v=.54f+.31f*sinf(lat2*3.6f)+.52f*fBm(lat2*3,1,6)+.32f*f+.32f*h+.1f*sinf(lat2*33);
    V pigment=mix(V(.034,.095,.178),V(.95,.614,.339),sat(v));
    V col=solar*pigment*max(.02f,dot(sun,n));
    return col;
}
struct Field {
    float t; V moon;
    Camera cam;
    float shift;
    Field(int w,int h,float tm):t(tm),moon(-1.38f+2.58f*t,-1.16f+3.48f*t,.36f-.63f*t),
        cam(w,h,{.14f-1.12f*t,1.65f-.54f*t,-8.62f+2.02f*t},
            {-.57f+1.68f*t,.34f+1.36f*t*t+.116f*step(.737f,1.f,t),0},34,-.133f-.07f*t),
        shift(1.53f*t){}
    void back(Image& im){
        static const Tracks ring;
        V cp=planet-cam.eye;
        float pd2=len2(cp);
        for(int y=0;y<im.h;y++)for(int x=0;x<im.w;x++){
            int i=y*im.w+x;
            V ray=cam.ray(x+.5f,y+.5f);
            float z=dot(cp,ray),d2=pd2-sq(z),r=sqrtf(max(0.f,d2));
            float focus=dot(ray,cam.forward);
            V col=V(.0018,.00265,.0043)+V(.012,.018,.028)*powf(sat(dot(ray,sun)),4.f);
            if(im.z[i]<5000){col=im.c[i];z=im.z[i]/focus;}else if(z>0){
                float slope=(r-rp)/rp;
                if(r<rp){
                    z-=sqrtf(sq(rp)-d2);
                    V n=(cam.eye+ray*z-planet)/rp;
                    float h=sat(-dot(n,ray));
                    col=gas(n)*(.27f+.71f*h)+V(.22,.44,.81)*expf(-h*5);
                }else z=1e6;
                col+=V(.225,.42,.63)*(.17f*expf(-fabsf(slope)*43)+expf(-fabsf(slope)*288));
            }
            float plane=-cam.eye.y/ray.y;
            if(plane>0&&plane<z){
                V p=cam.eye+ray*plane;
                V rel=p-planet;
                float radius=len(rel),sec=step(19.f,5.f,plane);
                float dr=sq(plane)/(cam.eye.y*cam.focal);
                float depth=ring.at(radius,dr);
                if(dr>.45f){
                    float g=0;
                    for(int j=-10;j<=10;j++){
                        float dist=-cam.eye.y/(ray.y+(j/21.f)/cam.focal);
                        float r2=len(cam.eye+ray*dist-planet);
                        g+=ring.at(r2,dr/21.f);
                    }
                    depth=mix(depth,g/21.f,step(.45f,1.6f,dr));
                }
                if(depth>0){
                    V q=p-V(.75,0,.668)*shift;
                    float fluff=fBm(q.x*12,q.z*12,3);
                    float n=n2(q.x*53,q.z*53);
                    float contact=max(0.f,t-.093f);
                    V edge=p-V(-1.12,0,.3)-V(1.72,0,-.5)*contact;
                    float d=len(edge*V(.81,0,1));
                    float hit=1.56f*sqrtf(contact);
                    float hole=step(hit-.17f,hit+.14f,d+.105f*fluff);
                    depth*=1+.43f*bell((d-hit-.06f)*5)*step(.0f,.13f,contact);
                    depth*=1-(1-hole)*step(0,.07f,contact)*.985f;
                    float tau=depth*(2.65f+sec*(fluff*3.f+1.1f*(n-.5f)));
                    float opacity=sat(1-expf(-tau));
                    float light=control?1:occult(p,moon);
                    float distal=step(1.2f,5.f,dr);
                    V dust=mix(V(.16,.24,.37),V(.87,.747,.596),.42f+(1-distal)*(.33f*sinf(radius*1.3f)+.17f*sinf(radius*.43f)));
                    dust*=mix(albedo(radius),1.f,distal);
                    opacity*=1-.32f*distal;
                    V col2=dust*(.082f+light*.9f)*(.21f+.39f*depth+sec*(fluff*.29f+.21f*(n-.5f)));
                    col2+=V(.026,.034,.055);
                    col=mix(col,col2,opacity);
                }
                if(depth>.4f)z=plane+.06f;
            }
            im.c[i]=col;im.z[i]=z*dot(ray,cam.forward);
        }
    }
    void rocks(Image& im){
        Rand r;
        V axis(.75,0,.668);
        for(int i=0;i<46000;i++){
            float x=r.range(-6,6),z=r.range(-6.8f,5.f);
            float size=.002f+.029f*powf(r.f(),10.f);
            float height=r.range(-.024,.024);
            float a=r.f()*tau,q=r.f();
            V p=V(x,height,z)+axis*shift;
            float rad=len(p-axis*shift-planet);
            if(ringProfile(rad)<q*.9f)continue;
            float age=max(0.f,t-.093f);
            V edge=p-V(-1.12,0,.3)-V(1.72,0,-.5)*age;
            float d=len(edge*V(.81,0,1));
            if(d<1.56f*sqrtf(age)){
                float u=age-sq(d/1.56f);
                p+=unit(edge)*u*2.4f;
                p.y+=u*(1.4f+1.71f*q-u*2.8f);
            }
            V e=cam.project(p);
            if(e.z<=.12f||e.x<-50||e.x>im.w+50||e.y<-50||e.y>im.h+50||len2(p-moon)<.95f)continue;
            float s=size*cam.focal/e.z;
            float ac=control?1:occult(p,moon);
            float glint=sq(sq(sat(sinf(a*9.2f+2*t))))*sq(sq(sat(cosf(a+1.3f*t))));
            V col=V(.075,.117,.17)+V(.59,.7,.81)*ac*((.41f+.19f*sinf(a))*albedo(rad)+glint*3);
            if(s<1.28f){
                float sp=max(.8f,s);
                im.flare(e,sp,col*(min(1.f,sq(s/sp))),min(1.f,sq(s/sp))*.85f);
            }else crystal(im,p,size,a,col,ac);
        }
    }
    void crystal(Image& im,V p,float size,float a,V col,float ac){
        V v[6],g[6];
        for(int i=0;i<6;i++){
            V b=i<4?V(cosf(i*pi*.5f),0,sinf(i*pi*.5f)):V(0,i==4?1:-1,0);
            v[i]=rx(ry(b*V(1,.54,.67),a*17+t*(3+sinf(a*8))),a*31+t*1.9f);
            g[i]=cam.project(p+v[i]*size);
        }
        V eye=unit(cam.eye-p);
        for(int j=0;j<2;j++)for(int i=0;i<4;i++){
            int k=(i+1)%4,l=j+4;
            V n=unit(cross(v[k]-v[i],v[l]-v[i]));
            if(dot(n,v[i])<0)n=-n;
            if(dot(eye,n)<0)continue;
            float key=sat(dot(n,sun));
            float glint=powf(sat(dot(n,unit(sun+eye))),33.f);
            im.flat(g[i],g[k],g[l],col*(.15f+1.45f*key)+solar*ac*glint*4.f);
        }
    }
    // A handful of close packs graze the lens. Their uneven faces shatter
    // the planet's reflected amber bands, while the lit ice stays blue.
    void front(Image& im){
        Rand r{433};
        for(int j=0;j<144;j++){
            V p=V(r.range(-3.8,2.5),r.range(.017,.4),r.range(-5.95,-2.8))+V(.75,0,.668)*shift;
            float size=.012f+.086f*powf(r.f(),5.f),a=r.f()*tau;
            if(j==0){p=V(-1.65f,.54f,-5.13f)+V(.75,0,.668)*shift;size=.186f;}
            if(j==1){p=V(1.24f,.33f,-4.32f)+V(.75,0,.668)*shift;size=.136f;}
            V e=cam.project(p);
            float rad=cam.focal*size*2/e.z;
            if(e.z<.24||e.x<-rad||e.x>im.w+rad||e.y<-rad||e.y>im.h+rad)continue;
            V eye=unit(cam.eye-p);
            float lit=control?1:occult(p,moon);
            constexpr float k=1.61803398875f;
            V corners[12]={{-1,k,0},{1,k,0},{-1,-k,0},{1,-k,0},
                {0,-1,k},{0,1,k},{0,-1,-k},{0,1,-k},{k,0,-1},{k,0,1},{-k,0,-1},{-k,0,1}};
            constexpr int f[][3]={{0,11,5},{0,5,1},{0,1,7},{0,7,10},{0,10,11},
                  {1,5,9},{5,11,4},{11,10,2},{10,7,6},{7,1,8},{3,9,4},{3,4,2},{3,2,6},{3,6,8},{3,8,9},
                  {4,9,5},{2,4,11},{6,2,10},{8,6,7},{9,8,1}};
            auto point=[&](V b){
                V u=unit(b);
                float m=.71f+.53f*n3(u*3+xyz(a));
                V p=u*m*V(1.09,.54f+.22f*sinf(a),.7f+.22f*cosf(a*4));
                return rz(rx(ry(p,a*7+t*.94f),a*3+t*1.95f),.7f*a-1.34f*t);
            };
            auto face_tri=[&](V a0,V b0,V c0){
                V A=point(a0),B=point(b0),C=point(c0);
                V n=unit(cross(B-A,C-A)),q=unit(A+B+C);
                if(dot(n,eye)<0)return;
                float key=sat(dot(n,sun)),limb=sq(1-sat(dot(n,eye)));
                V beam=unit(sun+eye);
                float spec=powf(sat(dot(n,beam)),46.f);
                float trans=sat(.35f-.72f*dot(q,eye)+.41f*dot(q,sun));
                V col=V(.022,.042,.076)*(.83f+.45f*n.y)+V(.34,.16,.075)*powf(sat(-n.x*.93f+n.y*.1f),4);
                col+=lit*(V(.31,.47,.54)*key+V(.31,.66,.79)*trans+solar*(.65f*key*key+5*spec));
                col+=V(.042,.061,.092)*limb;
                im.tri(cam.project(p+A*size),cam.project(p+B*size),cam.project(p+C*size),[&](float x,float y,float z){
                    V o=a0*x+b0*y+c0*z;
                    float m=n3(o*24+xyz(a));
                    float fissure=bell((n3(o*3+xyz(a))-.49f)*31.f);
                    return col*(.64f+.73f*m)+V(.025,.038,.057)*fissure;
                });
            };
            auto triangle=[&](V A,V B,V C){
                if(size<.041f){face_tri(A,B,C);return;}
                V D=(A+B)*.5f,E=(B+C)*.5f,F=(A+C)*.5f;
                face_tri(A,D,F);face_tri(B,E,D);face_tri(C,F,E);face_tri(D,E,F);
            };
            for(auto face:f){
                V A=corners[face[0]],B=corners[face[1]],C=corners[face[2]],D=(A+B)*.5f,E=(B+C)*.5f,F=(A+C)*.5f;
                triangle(A,D,F);triangle(B,E,D);triangle(C,F,E);triangle(D,E,F);
            }
        }
    }
    void plume(Image& im){
        Rand r{1971};
        for(int i=0;i<27500;i++){
            float a=r.f()*tau,m=r.f(),n=r.f(),s=r.f(),b=r.f(),f=r.f(),j=r.f();
            a+=.047f*sinf(13*a)+.021f*sinf(23*a);
            float born=.088f+.48f*sq(m)+.015f*cosf(8*a);
            float u=t-born;
            if(u<0)continue;
            float edge=.81f*sqrtf(max(0.f,1-sq((born-.332f)*3.62f)));
            float push=.95f+2.43f*s+.53f*sinf(13*a+.3f);
            V radial(cosf(a),0,sinf(a));
            float speed=.73f+2.24f*(1-s)+.39f*f+.54f*sinf(7*a)+.17f*sinf(13*a);
            V p=V(-1.38f+2.58f*born,.025f,.36f-.63f*born)+radial*(edge+.13f*n+push*u)
               +V(1.39f+.78f*j,speed-1.78f*u,-.54f)*u;
            if(len2((p-moon)*V(1,1.1f,1))<1)continue;
            V e=cam.project(p);
            if(e.z<0||e.x<-20||e.x>im.w+20||e.y<-20||e.y>im.h+20)continue;
            float scale=cam.focal/e.z;
            float ac=control?1:occult(p,moon);
            float fade=step(.98f,.44f,u)*step(.0f,.035f,u);
            if(b>.975f){
                crystal(im,p,.005f+.043f*powf(n,4),tau*f,V(.08,.15,.21)+solar*ac*.65f,ac);
            }else if(b<.91f){
                float radius=(.015f+.074f*f+.036f*u)*scale;
                float alpha=fade*(.011f-.006f*f)*step(.87f,.07f,u)*(.5f+.5f*step(.13f,.32f,t));
                im.flare(e,radius,(V(.043,.086,.15)+V(.53,.68,.79)*ac)*alpha,alpha);
            }else{
                float radius=scale*(.001f+.0055f*j);
                float k=max(.64f,radius);
                im.flare(e,k,(V(.09,.18,.31)+solar*ac*1.08f)*sq(radius/k)*fade,0);
            }
        }
    }
};
void run(int w,int h,int frame){
    static Moon rock;
    float t=frame/143.f;Image im(2*w,2*h);
    Field field(im.w,im.h,t);
    rock.draw(im,field.cam,field.moon,t);
    field.back(im);
    field.rocks(im);field.plume(im);field.front(im);
    // Tilt the focus toward the break in the rings. Defocus only the
    // near end of each orbit so the moon keeps its crater texture.
    auto sharp=im.c;
    for(int y=3;y<im.h-3;y++)for(int x=3;x<im.w-3;x++){
        int i=x+y*im.w;float a=step(6.7f,2.8f,im.z[i]);
        if(a<.01f)continue;
        V soft=sharp[i]*4;
        for(int j=-2;j<=2;j++)for(int k=-2;k<=2;k++)
            soft+=sharp[i+j*im.w+k]*(j*j+k*k>4?.32f:1.f);
        im.c[i]=mix(sharp[i],soft/20.84f,a*.77f);
    }
    im.bloom(.51f,.21f,.012f);
    im.bloom(.23f,.076f,.06f);
    print(im,w,h,[=](V p,int x,int y){
        float edge=sq((x-w*.5f)/w)+sq((y-h*.5f)/h);
        return film(p*(1.055f-.51f*edge))+xyz(.016f*(rand01(frame*17369u+x+y*w)-.5f));
    });
}
} // namespace rings
