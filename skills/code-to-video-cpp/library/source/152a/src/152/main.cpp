#include "botanical.hpp"

struct Aero:Botanical{
    V air(V d)const{
        V upper=sky(d,false);
        V lower=mix(V(.029f,.393f,.609f),V(.127f,.89f,.994f),s(-.061f,-.781f,d.y));
        V c=mix(lower,upper,s(-.08f,.037f,d.y));
        c+=white*(.521f*bell((d.y-.017f)*14.183f));
        c+=V(.826f,.983f,1.122f)*s(.361f,.221f,abs(d.x-.29f))*s(.722f,.567f,abs(d.y-.89f));
        return c;
    }
    V crystal(V d,V n,V transmitted){
        float facing=sat(-dot(d,n)),rim=1.f-facing;
        float fresnel=.039f+.916f*quart(rim);
        V r=reflected(d,n);
        V env=air(r);
        V gloss=mix(transmitted*V(.973f,1.023f,1.04f),env,fresnel);
        float band=bell((facing-.224f)*13.185f);
        float arc=s(.157f,.643f,n.y)*s(.2f,.462f,facing)*s(.812f,.661f,facing);
        gloss+=V(.412f,.797f,.951f)*(.477f*band+.51f*sq(rim));
        gloss+=V(1.f,1.084f,1.113f)*(arc*(.199f+.424f*s(.23f,-.4f,n.x)));
        gloss+=V(.094f,.477f,.524f)*(.702f*s(-.029f,-.879f,n.y)*s(.951f,.378f,facing));
        gloss+=V(.537f,.673f,1.f)*(.491f*bell((facing-.46f)*31.f)*s(.021f,-.476f,n.y));
        V a=norm(V(-.932f,.536f,.027f));
        float spec=1.364f*powf(sat(dot(r,a)),129.f)+.453f*powf(sat(dot(r,a)),25.f);
        spec+=1.827f*powf(sat(dot(r,sun)),228.f)+.495f*powf(sat(dot(r,sun)),36.f);
        return gloss+white*spec;
    }
    void orb(Film& f,const Film& stage,const Film* plant,V c,float radius){
        auto center=f.project(c);
        if(center.q<=0)return;
        float u=center.q*f.cam.fx*radius*1.34f;
        float ri=.971f*radius;
        V o=f.cam.eye-c;
        for(int y=max(0,int(center.y-u));y<=min(f.H-1,int(center.y+u));y++)
            for(int x=max(0,int(center.x-u));x<=min(f.W-1,int(center.x+u));x++){
                V raw=f.cam.ray(x+.5f,y+.5f);
                float inv=1.f/len(raw);
                V d=raw*inv;
                float b=dot(o,d),det=b*b-len2(o)+radius*radius;
                if(det<=0)continue;
                float s0=-b-sqrtf(det),q=1.f/(s0*inv);
                auto& pix=f.pix[y*f.W+x];
                if(q<=pix.q)continue;
                V p=o+d*s0;
                if(p.y+c.y<0)continue;
                V n=p/radius;
                // Four interfaces of a thin glass wall. At the interior
                // tangent the remaining light returns to the environment.
                V glass=transmitted(d,n,.7498f);
                float w=dot(p,glass);
                V surface=p-glass*(w+sqrtf(max(0.f,w*w+ri*ri-radius*radius)));
                V middle=transmitted(glass,surface/ri,1.3337f);
                V through=surface-middle*(2.f*dot(surface,middle));
                V back=transmitted(middle,-through/ri,.7498f);
                float a=dot(through,back);
                V exit=through+back*(sqrtf(max(0.f,a*a+radius*radius-ri*ri))-a);
                V outside=transmitted(back,-exit/radius,1.3337f);
                auto image=f.project(c+exit+outside*5.621f);
                V inside=lookup(stage,image.x,image.y);
                if(plant){
                    V root=surface-middle*dot(surface,middle);
                    auto point=f.project(c+root);
                    if(point.x>0&&point.y>0&&point.x<f.W&&point.y<f.H){
                        auto sample=plant->pix[int(point.y)*plant->W+int(point.x)];
                        if(sample.q>0.f){
                            V corrected=c+surface+middle*((1/sample.q-dot(c+surface-f.cam.eye,f.cam.fw))/max(.01f,dot(f.cam.fw,middle)));
                            auto near=f.project(corrected);
                            if(near.x>=0&&near.y>=0&&near.x<f.W&&near.y<f.H){
                                auto next=plant->pix[int(near.y)*plant->W+int(near.x)];
                                if(next.q>0)sample=next;
                            }
                            inside=sample.c;
                        }
                    }
                }
                pix={crystal(d,n,inside),q};
            }
    }
    void neck(Film& f){
        float h=centre.y-size+.136f;
        if(h<=.01f||t>2.269f)return;
        float pinch=s(1.261f,2.279f,t);
        auto width=[&](float u){
            float end=1-s(2.001f,2.269f,t);
            float top=.479f*powf(u,3.612f);
            float bottom=.66f*powf(1.f-u,3.883f)*end;
            float middle=.184f*(1-pinch);
            return (top+bottom+middle)*s(.009f,.151f,h);
        };
        f.mesh(96,58,[&](float u,float v){
            float a=u*tau;
            V d=X*cosf(a)+Z*sinf(a);
            float r=width(v);
            V p=V(centre.x*v,h*v,centre.z*v)+d*r;
            float slope=(width(min(v+.005f,1.f))-width(max(0.f,v-.005f)))/(.01f*h);
            V n=norm(d-Y*slope);
            V surface=crystal(norm(p-f.cam.eye),n,V(.037f,.557f,.765f));
            return RayVertex{p,mix(V(.038f,.598f,.725f),surface,.593f+.292f*v)};
        });
    }
    void layer(Film& f){
        Film base(f.W,f.H,1),plant(f.W,f.H,1);
        base.cam=plant.cam=f.cam;
        base.pix=f.pix;
        garden(plant);
        for(int i=0;i<4;i++){
            float u[]={.372f,.673f,.617f,.367f};
            float v[]={.41f,-.31f,.438f,-.427f};
            float r[]={.039f,.026f,.016f,.022f};
            int side=i%2==0?1:-1;
            float drop=r[i]*(.51f+.49f*growth);
            V p=leaf(u[i],v[i],side)-Z*(drop*.682f);
            plant.ellipsoid(p,X*drop,Y*drop,Z*drop,16,[&](V q,V n){
                V ray=norm(q-plant.cam.eye);
                float caustic=.273f*bell((n.y+.524f)*5.718f);
                return crystal(ray,n,V(.381f,.736f,.143f)+white*caustic);
            });
        }
        neck(f);
        orb(f,base,&plant,centre,size);
        if(t>2.16f&&t<2.592f){
            float v=(t-2.16f)/.432f;
            orb(f,base,nullptr,{centre.x*(1-v),.381f-.434f*v*v,0},.112f);
        }
        for(int i=0;i<6;i++){
            float phase=float(i)*1.796f;
            float z=.141f+.415f*sinf(phase+.398f*t);
            float heights[]={.657f,1.625f,1.154f,.728f,1.94f,1.127f};
            float spacing[]={-1.603f,-2.264f,-2.724f,1.611f,2.148f,2.641f};
            float radii[]={.121f,.177f,.079f,.162f,.093f,.144f};
            float y=heights[i]+.397f*sinf(phase+.635f*t);
            float x=spacing[i]+.081f*sinf(phase+t);
            orb(f,base,nullptr,{x,y,z},radii[i]);
        }
    }
    void draw(Film& f){
        f.aim(eye,{0,1.219f,0},1.844f);
        Film mirror(f.w,f.h,1);
        mirror.aim(eye,{0,1.219f,0},1.844f);
        auto& m=mirror.cam;
        m.eye.y=-m.eye.y;m.up.y=-m.up.y;m.fw.y=-m.fw.y;m.rt.y=-m.rt.y;
        stage(mirror);layer(mirror);
        stage(f);lagoon(f,mirror);layer(f);
        f.read();
        // The sun in the sky and the white specular glint share a lens.
        Screen glint=f.project(f.cam.eye+sun);
        for(int j=0;j<f.h;j++)for(int i=0;i<f.w;i++){
            float x=(i+.5f-glint.x/f.k)/f.h,y=(j+.5f-glint.y/f.k)/f.h;
            if(abs(x)>.192f||abs(y)>.192f)continue;
            float star=.418f*bell(x*489.f)*bell(y*18.42f)+.472f*bell(y*594.f)*bell(x*13.124f);
            star+=.232f*bell((x-y)*481.f)*bell((x+y)*21.35f);
            f.img[j*f.w+i]+=V(1.139f,1.074f,.867f)*star;
        }
        f.glow(.842f,.244f,4);f.glow(.768f,.233f,15);
    }
};
int main(int argc,char** argv){
    if(argc!=6)return 2;
    int W=atoi(argv[2]),H=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
    for(int frame=first;frame<first+n;frame++){
        Film f(W,H,2);
        Aero{{{frame/24.f}}}.draw(f);
        f.print(frame,.0016f,.213f);
    }
}
