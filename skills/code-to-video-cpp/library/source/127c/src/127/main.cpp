#include "studio.hpp"

// Headband, hinge, driver and upholstery all rotate around the physical stem.
enum Finish { Band=1,Chrome,Seal,Foam,Skin,Ring,Body,Face,Mesh,Seam,Wheel,Recess,Pin };
float eased(float t){
    t=clamp1(t);
    return t*t*t*(10.f+t*(-15.f+6.f*t));
}
float signedRoot(float x,float power){return copysignf(powf(fabsf(x),power),x);}
struct Rig {
    float f,wide,extend,lean,roll,sweep;
    Rig(float f):f(f){
        float open=eased((f-15)/78);
        wide=1.125f+.13f*open;
        extend=.215f*eased((f-51)/44);
        roll=.39f-.665f*eased((f+12)/169.f);
        lean=.122f-.475f*eased((f+17)/176.f);
        sweep=1.67f+.75f*sinf(.037f*f-.88f);
    }
    V world(V p) const {return rz(rx(p,lean),roll);}
    V local(V p) const {return rx(rz(p,-roll),-lean);}
    float twist(float side)const {
        float t=f-(side>0?29:6);
        return 1.34f-1.46f*eased(t/60)+.095f*eased((t-57)/17);
    }
    V pivot(float side) const {return {side*wide,.385f-extend,0};}
    V cup(V p,float side) const {
        return world(pivot(side)+ry(rz(V(p.x*side,p.y-.91f,p.z),-.186f*side),-side*twist(side)));
    }
    V coords(V p,float side)const{
        V q=rz(ry(local(p)-pivot(side),side*twist(side)),.186f*side);
        return {q.x*side,q.y+.91f,q.z};
    }
};
struct Product {
    Stage &s; Rig r;
    template<class F>void cylinder(Profile profile,int mat,F at,int res=88){
        s.patch(res,profile.x.size()*5,mat,[&](float u,float v){
            V a=profile(v);return at(ring(turn*u)*a.x+V(0,a.y,0));
        });
    }
    void arch(){
        // A wide sprung band with a padded channel and continuous turned edges.
        auto shell=[&](float off,float ht,float depth,int mat,float span,float expo,float edge){
            s.patch(56,196,mat,[&](float u,float v){
                float a=(2*v-1)*span;
                V c(r.wide*sinf(a),.663f+1.025f*cosf(a),0);
                V n=unit(V(1.025f*sinf(a),r.wide*cosf(a),0));
                float taper=1-.37f*sq(sinf(a));
                float close=1.f;
                if(mat==Foam||mat==Seam)close=.0001f+.9999f*sqrtf(1-sq(clamp1((fabsf(v-.5f)-.477f)/.023f)));
                float z=signedRoot(sinf(turn*u),expo)*depth*taper*close;
                float h=signedRoot(cosf(turn*u),expo)*ht*close;
                return r.world(c+n*(off+h-.026f*sq(z/.24f)+.048f*(1-close))+V(0,0,z+edge*taper*close));
            });
        };
        shell(0,.062f,.262f,Band,1.566f,.57f,0);
        shell(-.057f,.024f,.243f,Chrome,1.554f,.47f,0);
        shell(-.126f,.075f,.25f,Foam,1.413f,.72f,0);
        for(float k:{-1.f,1.f})shell(-.15f,.009f,.009f,Seam,1.384f,.85f,.234f*k);
        for(float side:{-1.f,1.f}){
            auto upright=[&](V p){return r.world(p+V(side*r.wide,0,0));};
            cylinder({{.001f,.49f},{.087f,.49f},{.102f,.511f},{.105f,.653f},{.124f,.695f},{.113f,.736f},{.001f,.741f}},Body,
                [&](V p){return upright(V(.86f*p.x,p.y,p.z*1.35f));});
            cylinder({{.001f,.483f},{.092f,.483f},{.101f,.494f},{.101f,.502f},{.001f,.502f}},Chrome,
                [&](V p){return upright(V(.84f*p.x,p.y,p.z*1.35f));});
            cylinder({{.001f,.35f-r.extend},{.057f,.35f-r.extend},{.059f,.53f},{.001f,.53f}},Chrome,upright);
            cylinder({{.001f,-.081f},{.087f,-.078f},{.102f,-.052f},{.1f,.046f},{.086f,.063f},{.001f,.063f}},Seal,[&](V p){return r.world(p+r.pivot(side));});
            cylinder({{.001f,-.023f},{.103f,-.023f},{.106f,-.004f},{.104f,.007f},{.001f,.007f}},Chrome,[&](V p){return r.world(p+r.pivot(side));});
        }
    }
    void can(float side){
        auto world=[&](V p){return r.cup(p,side);};
        auto disc=[&](Profile profile,int mat,bool crease=false){
            s.patch(crease?464:224,profile.x.size()*7,mat,[&](float u,float v){
                float a=u*turn;V x=profile(v);float rad=x.x;
                if(crease){
                    float k=sinf(57*a+2.93f*x.y+.7f*sinf(11*a));
                    float ridge=.0015f*sinf(113*a-4*x.y)+.0013f*k+.0005f*sinf(201*a+6*x.y);
                    rad+=ridge*(.55f+.45f*gauss((x.y+.33f)/.07f));
                }
                return world(V(x.y,rad*cosf(a),.845f*rad*sinf(a)));
            });
        };
        disc({{.0001f,-.017f},{.785f,-.017f},{.835f,-.007f},{.857f,.009f},{.862f,.038f},
              {.857f,.077f},{.84f,.106f},{.798f,.148f},{.768f,.17f},{.681f,.201f},{.001f,.263f}},Body);
        disc({{.001f,.21f},{.641f,.203f},{.659f,.21f},{.645f,.231f},{.485f,.269f},{.21f,.302f},{.001f,.306f}},Face);
        disc({{.642f,.219f},{.652f,.211f},{.667f,.206f},{.677f,.202f},{.666f,.212f},{.649f,.224f}},Chrome);
        disc({{.842f,.094f},{.851f,.09f},{.856f,.082f},{.86f,.072f},{.858f,.063f}},Ring);
        disc({{.001f,-.098f},{.726f,-.098f},{.82f,-.074f},{.845f,-.047f},{.845f,-.019f},{.791f,-.007f},{.01f,-.005f}},Recess);
        disc({{.001f,-.110f},{.49f,-.112f},{.558f,-.108f}},Mesh);
        disc({{.518f,-.041f},{.715f,-.041f},{.818f,-.083f},{.844f,-.155f},{.831f,-.276f},
              {.803f,-.336f},{.731f,-.395f},{.607f,-.418f},{.524f,-.406f},{.458f,-.349f},
              {.44f,-.251f},{.452f,-.142f},{.482f,-.084f},{.518f,-.041f}},Skin,true);
        disc({{.844f,-.157f},{.849f,-.151f},{.85f,-.141f},{.849f,-.135f},{.841f,-.131f}},Seam);
        // A curved neck and two concentric rings seat the pivot in the cup.
        cylinder({{.003f,.744f},{.114f,.747f},{.127f,.784f},{.113f,.835f},{.073f,.902f},{.003f,.922f}},Seal,world);
        if(side>0){
            auto knob=[&](V p){return world(V(.058f+p.x*.79f,p.y-.851f,p.z-.06f));};
            cylinder({{.003f,-.033f},{.082f,-.033f},{.091f,-.021f},{.09f,.021f},{.074f,.042f},{.003f,.042f}},Wheel,knob);
            cylinder({{.061f,-.025f},{.085f,-.024f},{.088f,-.019f},{.088f,-.014f}},Chrome,knob);
        }
        for(int i=-3;i<=3;i++){
            float a=2.26f+i*.054f;
            s.patch(16,14,Recess,[&](float u,float v){
                float b=a+.015f*cosf(turn*u)*sinf(pi*v);float R=.865f-.014f*cosf(pi*v);
                return world(V(.038f+.014f*sinf(turn*u)*sinf(pi*v),R*cosf(b),.845f*R*sinf(b)));
            });
        }
    }
};
inline float strip(V q,float a,float y,float width,float length,float blur){
    float u=q.x*cosf(a)-q.z*sinf(a),v=q.x*sinf(a)+q.z*cosf(a);
    if(v<=0)return 0;
    return ramp(-blur,blur,width*v-fabsf(u))*ramp(-blur,blur,length*v-fabsf(q.y-y*v));
}
float noise(V p){
    int i=int(p.x*713+13000),j=int(p.y*729+13000),k=int(p.z*691+13000);
    unsigned h=i*0x27d4eb2dU+j*0x9e3779b9U+k*0x632be59bU;
    h=(h^(h>>16))*0x7feb352dU;h=(h^(h>>15))*0x846ca68bU;
    return float((h^(h>>16))>>16)/65535.f-.5f;
}
struct Light {
    Rig r;
    V shade(int mat,V p,V n,V eye){
        V raw=r.local(p);
        V model=r.coords(p,raw.x>=0?1:-1);
        float facing=clamp1(dot(n,eye));
        V ref=n*(2*facing)-eye;
        bool hard=mat==Chrome||mat==Ring;
        bool soft=mat==Skin||mat==Foam;
        float fuzz=hard?.034f:soft?.47f:mat==Body?.162f:.25f;
        float metal=hard?1.f:mat==Body?.74f:mat==Band?.61f:mat==Face?.44f:soft?.30f:.44f;
        float white=strip(ref,-2.48f,.54f,.225f,2.4f,fuzz);
        float blue=strip(ref,r.sweep,.27f,.249f,2.01f,fuzz);
        float top=strip(rx(ref,1.52f),-.1f,.16f,1.84f,.254f,fuzz);
        float black=strip(ref,-.64f,.28f,.21f,.97f,.12f+fuzz);
        float drift=1.08f*eased(r.f/147.f)-.83f;
        float whitebox=strip(rz(ref,-.41f),drift,.58f,.112f,2.8f,fuzz+.064f);
        float lozenge=strip(rz(ref,-.41f),drift+.18f,.58f,.45f,2.8f,fuzz+.46f);
        float back=strip(ref,2.99f,-.28f,.56f,.88f,.41f+fuzz);
        float edge=fres(facing);
        float wax=.60f*powf(1.f-facing,3.f)+.20f*sq(1-facing);
        float grazing=clamp1(1.3f*n.y-.56f*n.x-.6f*n.z+.26f);
        float diff=.025f+.118f*ramp(-.52f,.95f,dot(n,unit(V(-.52f,.94f,.23f))));
        if(mat==Seam)diff+=.036f;
        if(mat==Recess)diff=.012f;
        if(mat==Mesh){
            float u=model.z*34,v=model.y*34;
            float a=cosf(turn*u)*cosf(turn*v);
            diff=.054f+.043f*a+.059f*gauss((sqrtf(sq(model.z)+sq(model.y))-.289f)/.042f);
            return V(.89f,.94f,1.01f)*diff;
        }
        float texture=soft?.045f*noise(model):mat==Band?.026f*noise(raw):0;
        if(mat==Face){
            float a=model.z*1.183f,b=model.y,d=sqrtf(sq(a)+sq(b));
            float u=a*36,v=b*35;
            float holes=ramp(.29f,.54f,cosf(turn*u+pi*floorf(v+.5f))*.51f+cosf(turn*v)*.49f);
            float port=ramp(.61f,.592f,d);
            float edgeGlint=gauss((a*.67f+b*.31f+.46f-.7f*eased((r.f-77)/79))/.221f);
            float tone=diff+.155f*white+.19f*blue+.14f*top+.123f*(1-facing)+.185f*whitebox+.109f*lozenge;
            tone+=.145f*edgeGlint*clamp1(.32f+.88f*b)*ramp(72,103,r.f);
            return V(.91f,.958f,1.02f)*tone*(1-.87f*holes*port*ramp(.20f,.64f,facing));
        }
        float base=diff+texture+.109f*black+metal*(.14f*lozenge+.31f*whitebox);
        float wall=metal*(1.08f*white+1.02f*top+.42f*back);
        float keyEdge=ramp(-.70f,.86f,dot(n,unit(V(-.76f,1,.28f))));
        float contour=metal*(grazing*.8f+.17f)*wax+edge*(hard?.4f:.12f);
        contour+=.78f*gauss(facing/.215f)*(.31f+.69f*keyEdge)+.206f*gauss(facing/.50f)*keyEdge;
        if(soft)contour+=.16f*gauss((facing-.44f)/.25f)*grazing;
        V out=V(.892f,.94f,1.f)*(base+contour)+V(1,.988f,.965f)*wall+V(.79f,.917f,1.12f)*(blue*metal*.89f);
        if(mat==Skin||mat==Mesh)out=out*(.43f+.57f*ramp(.444f,.664f,sqrtf(sq(model.y)+sq(model.z/.845f))));
        if(mat==Recess)out=out*.22f;
        if(mat==Wheel||mat==Pin)out=out*.72f;
        auto shoulder=[](float x){return x>.715f?.715f+.285f*(1-expf((.715f-x)/.285f)):x;};
        return {shoulder(out.x),shoulder(out.y),shoulder(out.z)};
    }
};
void print(int w,int h,float frame){
    Rig r(frame);
    float yaw=-.695f+1.59f*eased((frame+29)/205.f);
    V look(-.028f,.084f-.82f*r.extend,0);
    V pos=look+ry(V(0,1.36f-.011f*frame,11),yaw);
    Camera cam(pos,look,7.43f);
    Stage s(w*3,h*3,cam);
    Product product{s,r};
    product.arch();product.can(-1);product.can(1);
    Light light{r};
    s.develop(3,[&](int mat,V p,V n,V e){return light.shade(mat,p,n,e);},
        [&](V a,V d){float q=sq(dot(d,cam.right)*4)+sq(dot(d,cam.up)*6);
            return V(.013f,.022f,.038f)*expf(-1.67f*q);});
}
int main(int argc,char** argv){
    if(argc!=6)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
    for(int i=0;i<n;i++)print(w,h,float(first+i));
}
