#include "studio.hpp"

// The spout, the filament and its impact all use the same pot transform.
enum Material {Porcelain=1,Gold,Liquid,Jet,Throat,Saucer,Cup,CupInside,PotHandle,Lid,CupGold};
struct Pour {
    float f,lift,tilt,flow,drop,level;
    V base,cup,lip,impact;
    Pour(float f):f(f){
        lift=ramp(2,41,f)-ramp(104,141,f);
        tilt=-.565f*(ramp(20,56,f)-ramp(91,122,f))-.046f*gauss((f-74)/19);
        base={-.84f-.06f*lift,.001f+1.274f*lift+.034f*gauss((f-74)/18),-.09f};
        cup={1.04f,0,-.09f}; lip=world({1.473f,1.111f,0});
        flow=ramp(40,49,f)-ramp(93,101,f);
        drop=ramp(101,109,f);level=.237f+.428f*ramp(45,109,f);
        impact=V(lip.x+.108f,level,cup.z);
    }
    V world(V p)const{return base+rz(p,tilt);}
};
struct Service {
    Stage& s;
    Pour t;
    // Longitudinal ribs diminish near every join with the plain glaze.
    void turnware(V origin,float angle,Profile curve,int mat,int count=0,float height=0,int steps=0) {
        int stepsV=steps>0?steps:int(curve.x.size()*7);
        s.patch(count?count*12:144,stepsV,mat,[&](float u,float v){
            V q=curve(v);
            float a=u*turn;
            float k=.5f+.5f*cosf(count*(a-.115f*q.y));
            float r=q.x+height*q.z*(k*.78f+.22f*k*k);
            return origin+rz(ring(a)*r+V(0,q.y,0),angle);
        });
    }
    void bead(V c,float angle,float r,float y,float thickness,int mat){
        s.patch(192,12,mat,[&](float u,float v){
            float a=v*turn;
            return c+rz(ring(turn*u)*(r+thickness*cosf(a))+V(0,y+thickness*sinf(a),0),angle);
        });
    }
    void handle(V c,float angle,Profile rim,int mat){
        s.patch(44,108,mat,[&](float u,float v){
            V a=rim(v),d=unit(rim(v+.0005f)-rim(v-.0005f));
            V bend=unit(V(-d.y,d.x,0));
            V p=V(a.x,a.y,0)+a.z*(bend*cosf(turn*u)+V(0,0,1.15f*sinf(turn*u)));
            return c+rz(p,angle);
        });
    }
    void teapot(){
        V p=t.base;float a=t.tilt;
        turnware(p,a,{{.001f,0},{.44f,0},{.48f,.012f},{.49f,.047f},{.48f,.075f},
          {.55f,.106f,.28f},{.694f,.2f,.85f},{.793f,.322f,1},{.853f,.488f,1},{.841f,.654f,1},
          {.756f,.84f,.9f},{.58f,1.022f,.22f},{.516f,1.058f},{.498f,1.083f},{.496f,1.117f},
          {.484f,1.126f},{.438f,1.12f},{.001f,1.119f}},Porcelain,52,.012f);
        bead(p,a,.492f,1.105f,.0075f,Gold);
        bead(p,a,.486f,.026f,.005f,Gold);
        turnware(p,a,{{.001f,1.121f},{.465f,1.122f},{.49f,1.14f},{.482f,1.158f},
          {.419f,1.192f},{.272f,1.234f},{.129f,1.253f},{.062f,1.27f},{.059f,1.3f},
          {.105f,1.346f},{.111f,1.374f},{.091f,1.398f},{.001f,1.411f}},Lid);
        bead(p,a,.066f,1.29f,.008f,Gold);
        handle(p,a,{{-.58f,.892f,.114f},{-.773f,.95f,.089f},{-1.031f,1.014f,.068f},
          {-1.235f,.953f,.064f},{-1.325f,.777f,.065f},{-1.265f,.571f,.069f},
          {-1.084f,.38f,.072f},{-.881f,.286f,.063f},{-.718f,.281f,.085f}},PotHandle);
        // Swept mouth with an oval cut, a return wall and a thin rolled rim.
        Profile spout={{.64f,.49f,.23f},{.82f,.526f,.171f},{1.034f,.652f,.116f},{1.175f,.84f,.088f},
             {1.295f,1.01f,.073f},{1.408f,1.09f,.078f},{1.473f,1.116f,.099f}};
        auto swept=[&](float u,float v){
            float j=clamp1(v);V B=spout(j);
            V d=spout(j+.005f)-spout(j-.005f);
            V normal=unit(V(-d.y,d.x,0));
            float phase=turn*u;
            return V(B.x,B.y,0)+(normal*cosf(phase)+V(0,0,.86f*sinf(phase)))*B.z;
        };
        s.patch(72,96,Porcelain,[&](float u,float v){return t.world(swept(u,v));});
        s.patch(72,18,Gold,[&](float u,float v){
            V b=swept(u,1);V n=unit(b-V(1.473f,1.116f,0));
            return t.world(b+.008f*(n*cosf(turn*v)+unit(V(.94f,.34f))*sinf(turn*v)));
        });
        s.patch(72,12,Throat,[&](float u,float v){
            return t.world(mix(swept(u,1),V(1.383f,1.078f,0),v));
        });
    }
    void placeSetting(){
        V p=t.cup;
        turnware(p,0,{{.001f,.001f},{.457f,.001f},{.523f,.016f},{.649f,.058f},{.807f,.126f},
          {.832f,.143f},{.819f,.164f},{.717f,.142f},{.561f,.095f},{.385f,.074f},{.002f,.074f}},Saucer);
        bead(p,0,.826f,.156f,.006f,CupGold);
        turnware(p,0,{{.001f,.074f},{.293f,.074f},{.304f,.093f},{.297f,.127f},{.287f,.153f},
          {.32f,.183f,.35f},{.434f,.273f,1},{.499f,.395f,1},{.533f,.553f,.88f},{.55f,.696f,.05f},{.555f,.726f},
          {.552f,.744f},{.537f,.748f},{.531f,.73f},{.53f,.719f}},Cup,42,.0085f);
        turnware(p,0,{{.531f,.728f},{.505f,.535f},{.451f,.354f},{.37f,.253f},{.302f,.214f},{.002f,.207f}},CupInside);
        bead(p,0,.549f,.741f,.0075f,CupGold);
        bead(p,0,.302f,.096f,.0045f,CupGold);
        handle(p,0,{{.492f,.61f,.053f},{.653f,.663f,.041f},{.771f,.648f,.042f},
                     {.828f,.561f,.043f},{.783f,.441f,.043f},{.65f,.359f,.043f},{.451f,.302f,.054f}},Cup);
    }
    void tea(){
        float h=t.level;float f=t.f;
        float live=ramp(45,53,f)-ramp(105,121,f);
        float r=.358f+.192f*sqrtf(clamp1((h-.213f)/.48f));
        V front=V(t.impact.x,t.level,t.impact.z);
        float centre=Pour(f-7).lip.x+.112f;
        V pinch=Pour(104).lip+V(.024f,-.052f,0);
        V splash=V(pinch.x+.037f,0,pinch.z);
        s.patch(108,85,Liquid,[&](float u,float v){
            V q=t.cup+ring(turn*u)*(r*v);
            float d=len(q-V(centre,0,t.cup.z));
            q.y=h+.009f*ramp(.95f,1,v)+live*(.009f*sinf(44*d-f*.65f)*gauss(d/.34f)-.023f*gauss(d/.056f)+.005f*sinf(63*d-f*1.04f)*gauss(d/.17f));
            float fromDrop=len(V(q.x,0,q.z)-splash);
            float onset=f-112-.047f-fromDrop*25;
            q.y+=.024f*(ramp(-1,1,onset)-ramp(1,13,onset))*cosf(onset*1.14f)*gauss(fromDrop/.33f);
            return q;
        });
        if(f>39&&f<108){
            float head=clamp1((f-39)/7),tail=clamp1((f-101)/7);
            s.patch(32,64,Jet,[&](float u,float v){
                float k=tail+(head-tail)*v;
                float w=(.054f-.026f*k)*(.94f+.06f*sinf(k*27-f*.48f));
                w*=.12f+.88f*(ramp(38,46,f-7*k)-ramp(94,102,f-7*k));
                V q=Pour(f-7*k).lip;
                float dy=(t.level-.043f-q.y);
                q.y+=dy*(.10f*k+.90f*k*k);
                q.x+=.19f*k-.078f*k*k;
                V side=unit(V(-dy*(.10f+1.8f*k),.19f-.156f*k,0));
                return q+side*(w*cosf(turn*u))+V(0,0,sinf(turn*u)*w);
            });
        }
        if(f>100&&f<113){
            float p=clamp1((f-104)/8);
            float r=.035f*ramp(100,104,f);
            V b=f<104?t.lip+V(.019f,-.039f,0):pinch;
            b.y+=(h-.005f-b.y)*p*p;b.x+=.037f*p;
            s.ball(b,{r,r*(1.35f+.12f*sinf(10*p)),r},Jet,32,20);
        }
    }
};
float panel(V r,float angle,float h,float width,float height,float fuzz){
    float x=r.x*cosf(angle)-r.z*sinf(angle),z=r.z*cosf(angle)+r.x*sinf(angle);
    return z>0?ramp(-fuzz,fuzz,z*width-fabsf(x))*ramp(-fuzz,fuzz,z*height-fabsf(r.y-z*h)):0;
}
struct Light {
    Pour t;
    V background(V eye,V ray) const {
        V p=eye-ray*(eye.y/ray.y);
        V a=p-t.cup,b=p-t.base;
        float da=sq(a.x)+sq(a.z),db=sq(b.x)+sq(b.z);
        float shade=.32f*expf(-da/.34f)+.22f*ramp(.76f,.4f,sqrtf(da))+.095f*expf(-sq(a.x-.24f)/.77f-sq(a.z+.15f)/.48f);
        float h=t.base.y;
        shade+=.27f*expf(-db/(.46f+h*.2f)-h*3.2f)+.29f*ramp(.64f,.43f,sqrtf(db))*expf(-15*h);
        shade+=.105f*expf(-sq(b.x-.33f-.35f*h)/(1.2f+.7f*h)-sq(b.z+.31f+.24f*h)/(.68f+h)-.65f*h);
        float g=.988f+.012f*ramp(2,-4,p.z);
        return V(g,g,g)-V(1.05f,1,.87f)*shade;
    }
    V shade(int mat,V p,V n,V eye) const {
        float ndv=clamp1(dot(n,eye));
        V refl=n*(2*ndv)-eye;
        V a=rz(p-t.base,-t.tilt),b=p-t.cup;
        float rp=sqrtf(sq(a.x)+sq(a.z)),rc=sqrtf(sq(b.x)+sq(b.z));
        float right=panel(refl,1.47f,.45f,.19f,1.25f,.065f);
        float left=panel(refl,-.96f,.67f,.51f,1.03f,.075f);
        float sky=panel(refl,2.87f,1.25f,.98f,.65f,.14f);
        float card=left+.41f*right+.61f*sky;
        float grazing=fres(ndv);
        if(mat==Liquid||mat==Jet){
            float f=.4f+.6f*max(0.f,dot(n,unit(V(-.74f,1,.28f))));
            float c=clamp1(.49f+.42f*refl.y+.44f*sq(refl.x));
            V amber=mix(V(.426f,.117f,.013f),V(1.05f,.72f,.131f),c*f);
            if(mat==Liquid){
                float u=clamp1(.51f+.43f*b.x+.56f*b.z+.7f*n.y-.64f);
                float edge=ramp(.32f,.526f,rc);
                amber=mix(V(.31f,.082f,.018f),V(.715f,.268f,.032f),u)+V(.193f,.147f,.013f)*edge;
                float streak=panel(refl,-2.89f,.41f,.146f,.43f,.07f);
                float inner=panel(refl,2.58f,.54f,.32f,.52f,.075f);
                return mix(amber,V(.995f,.887f,.725f),clamp1(.52f*grazing+.31f*streak+.18f*inner+.24f*card))
                       +V(.046f,.07f,.082f)*(1-.87f*edge)*clamp1(refl.y+.16f);
            }
            return mix(amber,V(.98f,.911f,.78f),.44f*grazing)+V(1,.9f,.76f)*(.51f*card+.11f*ramp(.73f,1,refl.y)+.31f*panel(refl,-2.44f,.3f,.135f,1.3f,.104f));
        }
        if(mat==Throat)return V(.15f,.084f,.051f)+V(.12f)*card;
        if(mat==Gold||mat==CupGold){
            float g=.4f+.44f*refl.y+.38f*ramp(-.12f,-.58f,refl.y)-.32f*panel(refl,.52f,0,.24f,.86f,.13f);
            return mix(V(.27f,.129f,.04f),V(1.06f,.845f,.46f),clamp1(g+.35f*card+.1f*grazing))+V(.18f,.195f,.28f)*card;
        }
        float key=dot(n,unit(V(-.83f,1.08f,.54f)));
        float fill=dot(n,unit(V(.85f,.57f,-.56f)));
        float l=.644f+.246f*ramp(-.68f,.94f,key)+.115f*ramp(.2f,.94f,fill)+.063f*max(-n.y,0.f);
        l-=.118f*sq(1-ndv);
        float ao=0;
        ao+=.22f*expf(-p.y*12);
        if(mat==CupInside)ao+=.141f+.146f*ramp(.722f,.33f,b.y);
        if(mat==Cup||mat==CupInside){
            ao+=.155f*gauss((b.y-.138f)/.09f)+.08f*gauss((rc-.53f)/.08f)*gauss(b.z/.08f)*(gauss((b.y-.61f)/.1f)+gauss((b.y-.317f)/.09f));
        }
        if(mat==Saucer)ao+=.186f*gauss((rc-.28f)/.12f)+.12f*ramp(.765f,.38f,rc);
        if(mat==Porcelain||mat==Lid||mat==PotHandle){
            ao+=.142f*gauss((a.y-1.124f)/.022f)*gauss((rp-.49f)/.061f);
            ao+=.11f*gauss((a.y-1.276f)/.027f)*gauss((rp-.07f)/.07f);
            ao+=.102f*gauss((a.y-.071f)/.043f)*gauss((rp-.478f)/.085f);
            if(mat==PotHandle)ao+=.092f*ramp(1.16f,.79f,rp);
            if(mat==Porcelain)ao+=.099f*gauss((a.x-.8f)/.12f)*gauss((a.y-.61f)/.228f)*gauss(a.z/.27f);
        }
        float flag=panel(refl,.59f,.26f,.275f,1.7f,.2f);
        V v=V(.986f,.996f,1.022f)*(l-ao-.051f*flag)+V(.024f,.013f,0)*ramp(-.2f,.97f,key);
        float glaze=.166f*card+.045f*ramp(.74f,1,refl.y)+.045f*grazing;
        return mix(v,V(1.004f),clamp1(glaze*3.23f))+V(glaze*.212f);
    }
};
void print(int w,int h,float f){
    Pour t(f);
    float yaw=.21f-.381f*(f/143.f);
    float q=t.lift;
    V target(-.072f,.775f+.552f*q,0);
    Camera camera(target+ry(V(0,3.1f+.19f*q,11.7f),yaw),target,4.99f+.98f*q);
    Stage s(3*w,3*h,camera);Service set{s,t};
    set.teapot();set.placeSetting();set.tea();Light light{t};
    s.develop(3,[&](int m,V p,V n,V e){return light.shade(m,p,n,e);},[&](V e,V r){return light.background(e,r);});
}
int main(int argc,char** argv){
    if(argc!=6)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
    for(int i=0;i<n;i++)print(w,h,float(first+i));
}
