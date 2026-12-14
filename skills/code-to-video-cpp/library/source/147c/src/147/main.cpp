#include "tank.hpp"
struct View:Studio{
    float f;
    View(int w,int h,float f):Studio(w,h),f(f){casts=false;}
    float noise(float u,float v)const{
        int x=floorf(u),y=floorf(v);float du=smooth(u-x),dv=smooth(v-y);
        return mix(mix(hash(x,y),hash(x+1,y),du),mix(hash(x,y+1),hash(x+1,y+1),du),dv)*2-1;
    }
    float rock(float x,float z){
        float r=0,weight=1;
        for(int i=0;i<6;i++){r+=weight*noise(x,z);weight*=.536f;x=x*2.07f+3;z=z*2.17f+6;}
        return r;
    }
    void ridge(int layer){
        grid(488,62,layer,[&](float u,float v){
            float x=1080*(u-.5f),t=v*3.8f;
            float base=0;
            if(layer==1)base=-141+63*bell((x+407)/160)+42*bell((x-458)/123)-11*bell(x/81);
            if(layer==2)base=-180+50*bell((x-376)/117)+32*bell((x+452)/184);
            if(layer==3)base=-249+115*bell((x+186)/228)+58*bell((x+434)/216)-19*bell((x-190)/195);
            float H=base+15*rock(x*.012f+2*layer+v*.4f,t+18*layer)-v*v*232;
            if(layer==3)H=mix(H,-146-222*v*v+2*rock(x*.048f,t*5),ease(114,63,fabsf(x+195)));
            float z=-210+147*layer+v*140;
            return Vertex{{x,H,z},Z,V(1)};
        });
    }
    void ledge(){
        grid(273,56,7,[&](float u,float v){
            float x=-198+(328+126*v)*(u-.5f),h=-151-163*v-91*sq((u-.5f)*2)+8*rock(x*.041f+v*.38f,v*7);
            return Vertex{{x,h,355+87*v+4*noise(x*.13f,v*14)},Z,V(1)};
        });
        for(int j=0;j<60;j++){
            V p(-284+hash(j,0)*156,-156-hash(j,1)*12,371);
            float r=1.1f+hash(j,4)*3;
            oval({rz(hash(j,3)),p},{r,r*.67f,r},rgb(0x74452e),4,10,7);
        }
    }
    void observatory(){
        Placement o{rx(.095f),{-185,-151,292}};
        float yaw=-.49f+1.13f*quint(5,97,f);
        Placement cap=o.at({0,42,0},ry(yaw));
        V enamel=rgb(0xd4e0df),slate=rgb(0x314152),door=rgb(0x233349),roof=rgb(0x73828a);
        auto circle=[&](Placement T,float r,float H,V c){
            slab(T.at({},rx(-PI/2)),{r,r,H},r,min(1.1f,H),c,4,28);
        };
        circle(o.at({0,13,0}),47,21,enamel);
        circle(o.at({0,34,0}),50,2,slate);circle(o.at({0,39,0}),48,3,roof);
        for(int j=-6;j<=6;j++){
            Placement b=o.at({},ry(j*.235f));
            slab(b.at({0,24,46.7f}),{3.0f,4.4f,.7f},.4f,.3f,door,4,3);
            if(j%4==2||j==-3)slab(b.at({0,24,47.4f}),{2.5f,4,.65f},.35f,.3f,rgb(0xffcc71),6,3);
            line(b({0,36,50}),b({0,41,50}),.45f,slate,4);
        }
        pipe(90,6,4,[&](float u){return o({50*cosf(TAU*u),41,50*sinf(TAU*u)});},[](float){return .53f;},slate);
        // The black track rotates with the segmented shell. The shutter closes
        // as the rising column spills into the denser layer.
        float gap=8.5f-7.4f*ease(72,119,f);
        grid(138,54,4,[&](float u,float v){
            float a=TAU*u,b=PI*.5f*v;
            V n(cosf(a)*cosf(b),sinf(b),sinf(a)*cosf(b));
            float x=n.x*47;
            V c=mix(enamel,roof,.36f*powf(sat(cosf(a*24)),10));
            if(fabsf(x)<gap)c=door;
            return Vertex{cap(n*47),cap.r*n,c};
        });
        for(float d:{-1.f,1.f}){
            float r=sqrtf(47*47-gap*gap);
            pipe(60,8,4,[&](float u){return cap({gap*d,r*sinf(u*PI),r*cosf(u*PI)});},[](float){return 1.5f;},roof,X);
        }
        slab(o.at({-62,7,6},ry(-.22f)),{27,13,19},1,.5f,enamel,4,3);
        slab(o.at({-62,21,6},ry(-.22f)),{29,2,21},1,.4f,roof,4,3);
        for(int i=-2;i<3;i++)slab(o.at({-66.f+i*9,9,26.f+2*i}),{2.8f,3.8f,1},.7f,.4f,slate,4,3);
        for(int j=0;j<2;j++){
            float x=-68-6*j;
            line(o({x,21,0}),o({x,57.f-17*j,0}),.73f,slate,4);
        }
        line(o({-75,51,0}),o({-61,51,0}),.65f,slate,4);
        slab(o.at({10,5,47}),{5,9,1},1,.4f,slate,4,3);
    }
    V terrain(int x,int y){
        int i=y*w+x;Hit a=hit[i];V p=pixel(x,y,a.z);
        V light=norm({-.84f,.43f,.32f});
        if(a.id<4||a.id==7){
            float dx=hit[min(i+1,w*h-1)].z-a.z,dy=hit[min(i+w,w*h-1)].z-a.z;
            V n=norm({-dx*scale,dy*scale,1});
            float k=sat(dot(n,light));
            float grain=hash(x,y)*.08f+noise(p.x*.136f,p.y*.406f)*.12f;
            if(a.id==1)return mix(rgb(0x817888),rgb(0xf8c4a9),.31f+.25f*k+grain*.34f);
            if(a.id==2)return mix(rgb(0x485878),rgb(0xce8972),.08f+.51f*k+grain*.38f);
            return mix(rgb(0x172238),rgb(0x8a4c2f),sat(.01f+(a.id==7?.58f:.84f)*k+grain*.75f))*ease(-366,-149,p.y);
        }
        if(a.id==6)return a.c;
        V n=norm(a.n);if(n.z<0)n=-n;
        float key=sat(dot(n,light));
        float gloss=powf(sat(dot(n,norm(light+Z))),28);
        return a.c*(V(.24,.31,.433)+V(.92,.71,.48)*key)+V(52,44,31)*gloss;
    }
    void expose(Tank& t){
        Cloud cloud(t);
        ridge(1);ridge(2);ridge(3);observatory();ledge();
        for(int y=0;y<h;y+=2)for(int x=0;x<w;x+=2){
            V p=pixel(x,y);
            V sky=mix(rgb(0xfdd1a8),rgb(0x75a3c4),ease(-191,26,p.y));
            sky=mix(sky,rgb(0x133d7d),ease(-29,280,p.y));
            sky=mix(sky,rgb(0x214790),.28f*sat(p.x/550.f+.4f));
            float u=(p.x-61)/11.9f+48.f,v=(p.y+226)/9.36f;
            float A=p.x*.041f+.028f*f,B=p.y*.041f-.067f*f;
            float du=.53f*noise(A,B)+.22f*noise(A*3.46f,B*3.62f);
            float dv=.61f*noise(A+92,B+1)+.27f*noise(A*3.46f+11,B*3.62f-3);
            V air=cloud.march(u*Cloud::k+du,v*Cloud::k+dv,sky);
            for(int b=0;b<2;b++)for(int a=0;a<2;a++){
                int i=(y+b)*w+x+a;
                img[i]=hit[i].id?terrain(x+a,y+b):air;
            }
        }
    }
};
int main(int argc,char** argv){
    if(argc!=6)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
    Tank t;
    for(int i=-46;i<first+n;i++){
        t.step();
        if(i<first)continue;
        View v(w*2,h*2,i);v.expose(t);v.write(2,3.2f);
    }
}
