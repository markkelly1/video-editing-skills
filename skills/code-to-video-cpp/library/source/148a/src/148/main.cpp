#include "canopy.hpp"
struct Terrace:Studio{
    float t,breath;
    Canopy leaves;
    Placement table;
    Terrace(int w,int h,float f):Studio(w,h),t(f),leaves(f){
        dx=-.78f;dy=.78f;
        breath=sinf(.053f*f)+1.42f*bell((f-77)/13)-.75f*bell((f-46)/13);
        table={rx(.123f),{-32,1,0}};
    }
    void urn(){
        // A wheel-thrown profile, including the underside of the lip and the bore.
        auto profile=[](float t){
            if(t<1)return bez({68,-185},{98,-182},{137,-112},{129,-65},t);
            if(t<2)return bez({129,-65},{119,5},{34,-1},{34,54},t-1);
            if(t<3)return bez({34,54},{34,70},{42,73},{42,83},t-2);
            if(t<4){float a=(t-3)*PI;return V(37+5*cosf(a),83+5*sinf(a));}
            if(t<5)return bez({32,83},{32,76},{24,65},{24,54},t-4);
            return bez({24,54},{24,2},{112,-2},{117,-68},t-5);
        };
        V clay=rgb(0xc8643c);
        auto body=[&](float u,float v){
            V r=profile(6*v);float a=TAU*u;
            r.x+=.13f*sinf(r.y*1.47f)+.067f*sinf(r.y*2.14f+.23f*sinf(4*a));
            return table({r.x*cosf(a),r.y,r.x*sinf(a)});
        };
        skin(242,437,1,body,[&](float u,float v,V p){
            float level=profile(6*v).y;
            return clay*(v>.667f?.54f:1.f)*(.97f+.012f*sinf(level*.59f)+.026f*sinf(level*.073f));
        });
        pipe(87,48,1,[&](float u){
            return table(bez({29,44,-4},{132,87,-12},{195,-16,-8},{99,-41,-1},u));
        },[](float u){return 12.4f+3*sq(2*u-1);},clay);
        slab(table.at({0,-184,0},rx(PI/2)),{69,69,3},69,2,clay,1,24);
    }
    void flower(){
        V head(-79+16*breath,152+5*cosf(t*.061f)+7*breath,5+10*sinf(t*.04f));
        auto stalk=[&](float u){
            return table(bez({5,41,0},{-3,124,6},{head.x+5,104+3*breath,-9},head,u));
        };
        pipe(73,14,2,stalk,[](float u){return 2.19f-.61f*u;},rgb(0x6e7a2d));
        Placement poppy=table.at(head,rz(.65f-.16f*breath)*ry(-.27f+.24f*breath)*rx(-.95f+.26f*sinf(.078f*t)));
        for(int i=0;i<6;i++){
            float start=TAU*(i/6.f)+.13f*sin(i);
            auto petal=[&](float u,float v){
                float q=v*2-1,a=start+.8f*q;
                float edge=43+11*hash(i,673)-14*q*q+2.85f*sinf(8*q+i)+1.62f*sinf(q*17);
                float r=3+edge*u;
                float curl=13*sq(u)+10*sinf(3*q+i)*u*u+4*q*u+i*1.35f;
                float wave=.95f*sinf(16*q+2*sinf(4*u))*u+2.2f*sinf(t*.087f+i)*u*u;
                return poppy({r*cosf(a),r*sinf(a),curl+wave});
            };
            skin(28,43,3,petal,[&](float u,float v,V){
                return mix(rgb(0x621c1b),rgb(i%2==0?0xcc2819:0xe93a1e),ease(.14f,.45f,u))*(.94f+.047f*cosf(v*51));
            });
        }
        for(int i=0;i<44;i++){
            float a=TAU*i/44,r=9+5*hash(i,44);
            V p(r*cosf(a),r*sinf(a),12+5*hash(66,i));
            line(poppy(p*.56f),poppy(p),.45f,rgb(0x392421),4);
            oval(poppy.at(p),{1.25f,1.52f,1},rgb(0x3b2524),4,8,5);
        }
        oval(poppy.at({0,0,11}),{8,8,6},rgb(0xb79a36),2,24,13);
    }
    float grain(V p)const{
        auto value=[&](float u,float v){
            int x=floorf(u),y=floorf(v);float i=smooth(u-x),j=smooth(v-y);
            return mix(mix(hash(x,y),hash(x+1,y),i),mix(hash(x,y+1),hash(x+1,y+1),i),j)-.5f;
        };
        return .09f*value(p.x*.11f,p.y*.11f)+.12f*value(p.x*.41f,p.y*.41f)+.068f*value(p.x*.02f,p.y*.02f);
    }
    float occluder(V p,float bias)const{
        float x=.5f*sw+(p.x-dx*p.z)*scale,y=.5f*sh+(-p.y+dy*p.z)*scale;
        if(x<23*scale||y<23*scale||x>=sw-23*scale||y>=sh-23*scale)return 0;
        float span=sat((100-p.z)/320.f);
        float r=scale*(1.53f+span*5.3f),s=0;
        for(int i=0;i<64;i+=3){
            V q=disk.off[i]*r;
            s+=ease(bias,bias+6,shadow[int(y+q.y)*sw+int(x+q.x)]-p.z);
        }
        return s/22;
    }
    V shade(int x,int y){
        Hit h0=hit[y*w+x];V p=pixel(x,y,h0.z),n=norm(h0.n),color=h0.c;
        float oc=0,shine=0;
        bool ground=false;
        if(h0.id==0){
            float floorZ=(-187-table.r.y.y*p.y)/table.r.y.z;
            float wallZ=(-243-table.r.z.y*p.y)/table.r.z.z;
            ground=floorZ>wallZ;
            p.z=max(floorZ,wallZ);
            n=ground?table.r.y:table.r.z;
            color=ground?rgb(0xdabe92):rgb(0xf6ebd4);
            if(ground){
                V q=table.r.inv(p-table.p);
                float r=sqrtf(q.x*q.x+q.z*q.z);
                oc=.51f*ease(102,65,r)+.21f*bell(r/162);
                color=color*(1+grain({q.x,q.z})*.77f);
            }else{
                color=color*(1+grain(p)*.69f);
                oc=.14f*ease(-72,-147,p.y);
            }
        }else{
            if(n.z<0)n=-n;
            oc=ambient(x,y,n,p.z,30)*.64f;
            if(h0.id==1){
                V q=table.r.inv(p-table.p);
                float speck=hash(floorf(q.x),floorf(q.y));
                color=color*(1+grain(p)-.39f*ease(.983f,1,speck));
                oc+=.165f*ease(-140,-182,q.y);
                shine=.16f;
            }
        }
        V sun=norm({dx,dy,1});
        float light=leaves.light(p.x-dx*p.z,p.y-dy*p.z,p.z);
        float theta=sat(dot(n,sun));
        float shadow=occluder(p,h0.id==0?0:2.5f);
        float diffuse=(1-shadow)*light;
        float wrap=sat(theta*.96f+.09f);
        float sheen=powf(sat(dot(n,norm(Z+sun))),14)*shine;
        V a=V(.45f,.53f,.59f)*(.91f+.11f*n.y);
        a+=V(.17f,.10f,.039f)*sat(-n.y*.89f);
        a+=V(.12f,.07f,.018f)*sat(-n.x);
        if(h0.id==3)a+=V(.205f,.13f,.052f)*(.57f+.52f*light);
        V c=color*(a+V(.90f,.73f,.54f)*(wrap*diffuse));
        c+=V(226,181,131)*(sheen*diffuse);
        c=c*max(.13f,1.f-oc);
        auto shoulder=[](float q){return q<220?q:220.f+35*(1-expf((220.f-q)/35));};
        return {shoulder(c.x),shoulder(c.y),shoulder(c.z)};
    }
    void expose(){
        leaves.develop();urn();flower();
        for(int y=0;y<h;y++)for(int x=0;x<w;x++)img[y*w+x]=shade(x,y);
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),n=atoi(argv[5]);
    for(int i=f;i<f+n;i++){
        Terrace s(2*w,2*h,i);
        s.expose();s.write(2,4.2f);
    }
}
