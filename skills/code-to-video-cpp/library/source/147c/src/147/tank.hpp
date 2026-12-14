#pragma once
#include "studio.hpp"
// Coordinates run downwards into the tank. The projected picture reverses gravity.
// A staggered pressure solve transports packets of concentrated white suspension.
struct Tank {
    static constexpr int nx=96,ny=58,nz=58,sy=nz,sx=ny*nz,count=nx*sx;
    struct Drop{V p;float mass;};
    struct Cell{V u;float c;};
    vector<Drop> drops;
    vector<Cell> vel,tmp;
    vector<V> spin;vector<float> magnitude;
    vector<float> pressure,right,next;
    int stepId=0;
    Tank():vel(count),tmp(count),spin(count),magnitude(count),pressure(count),right(count),next(count){drops.reserve(300000);}
    static int ix(int x,int y,int z){return x*sx+y*sy+z;}
    static Cell lerp(Cell a,Cell b,float f){return {mix(a.u,b.u,f),mix(a.c,b.c,f)};}
    Cell sample(V p)const{
        int x=int(p.x),y=int(p.y),z=int(p.z),i=ix(x,y,z);
        float u=p.x-x,v=p.y-y,w=p.z-z;
        auto slice=[&](int k){
            return lerp(lerp(vel[k],vel[k+1],w),lerp(vel[k+sy],vel[k+sy+1],w),v);
        };
        return lerp(slice(i),slice(i+sx),u);
    }
    void inject(){
        float t=stepId;
        float fade=1-ease(122,173,t);
        for(int nozzle=0;nozzle<3;nozzle++){
            float s=float(nozzle-1),start=nozzle==1?0:(nozzle==0?13:30);
            if(t<start)continue;
            float radius=(nozzle==1?6.f+1.85f*ease(39,76,t):5.15f)*(1+.16f*sinf(.17f*t+nozzle));
            float cx=49+(9.95f-3.5f*ease(37,84,t))*s+2.46f*sinf(.156f*t+nozzle),cz=29-3*s+1.62f*cosf(.18f*t);
            float speed=(.69f+.15f*sinf(.167f*t-1.35f*s))*(nozzle==1?1:.87f-.092f*s)*(1-.17f*ease(28,120,t));
            float strength=fade*(.69f+.31f*sinf(.18f*t+nozzle));
            for(int x=int(cx)-7;x<int(cx)+8;x++)for(int z=int(cz)-7;z<int(cz)+8;z++){
                float r=sqrtf(sq(x-cx)+sq(z-cz));
                float a=ease(radius,radius*.5f,r)*fade;
                if(a<=0)continue;
                for(int y=1;y<5;y++){
                    Cell& b=vel[ix(x,y,z)];
                    b.u=mix(b.u,{.057f*s-.041f*(cz-z)+.067f*sinf(t*.085f-1.2f*s),speed,.037f*(cx-x)+.055f*cosf(t*.122f+1.13f*s)},a);
                    b.c=mix(b.c,strength,a);
                }
            }
            int amount=int((nozzle==1?1110:765)*strength);
            for(int j=0;j<amount;j++){
                int k=j+nozzle*1330;
                float a=hash(stepId,k)*TAU,r=sqrtf(hash(stepId+91,k))*radius*.83f;
                V p(cx+r*cosf(a),3.4f+hash(stepId+24,k)*1.4f,cz+r*sinf(a));
                drops.push_back({p,.253f+.13f*hash(stepId+74,k)});
            }
        }
    }
    void step(){
        inject();
        for(int x=1;x<nx-1;x++)for(int y=1;y<ny-1;y++){
            // The dense injection loses buoyancy in the lower salt layer.
            float level=y-1.24f*sinf(.17f*x)-.033f*(x-48);
            float buoy=.036f-.165f*ease(38.f,44.f,level);
            for(int z=1;z<nz-1;z++){
                int i=ix(x,y,z);V p{float(x),float(y),float(z)};
                V src=p-vel[i].u;
                src.x=std::clamp(src.x,.1f,nx-1.1f);src.y=std::clamp(src.y,.1f,ny-1.1f);src.z=std::clamp(src.z,.1f,nz-1.1f);
                Cell q=sample(src);
                q.u=q.u*.989f;q.c*=.997f;
                q.u.y+=buoy*q.c;
                q.u.x+=q.c*.002f;
                q.u.y*=1-.17f*ease(40,45,level);
                if(q.c>.01f){
                    float n=(hash(i,stepId/13)-.5f);
                    q.u+=V(.016f*n,.027f*n,.014f*n)*q.c;
                }
                tmp[i]=q;
            }
        }
        tmp.swap(vel);
        // Restore the roll in the crown lost to first-order velocity transport.
        for(int x=1;x<nx-1;x++)for(int y=1;y<ny-1;y++)for(int z=1;z<nz-1;z++){
            int i=ix(x,y,z);
            V a=vel[i+sx].u-vel[i-sx].u,b=vel[i+sy].u-vel[i-sy].u,c=vel[i+1].u-vel[i-1].u;
            spin[i]=V(b.z-c.y,c.x-a.z,a.y-b.x)*.5f;
            magnitude[i]=len(spin[i]);
        }
        for(int x=1;x<nx-1;x++)for(int y=1;y<ny-1;y++)for(int z=1;z<nz-1;z++){
            int i=ix(x,y,z);
            V grad(magnitude[i+sx]-magnitude[i-sx],magnitude[i+sy]-magnitude[i-sy],magnitude[i+1]-magnitude[i-1]);
            vel[i].u+=cross(grad,spin[i])*(.27f/(.011f+len(grad)));
        }
        for(int x=1;x<nx-1;x++)for(int y=1;y<ny-1;y++)for(int z=1;z<nz-1;z++){
            int i=ix(x,y,z);
            right[i]=vel[i].u.x-vel[i-sx].u.x+vel[i].u.y-vel[i-sy].u.y+vel[i].u.z-vel[i-1].u.z;
            pressure[i]*=.84f;
        }
        for(int n=0;n<12;n++){
            for(int x=1;x<nx-1;x++)for(int y=1;y<ny-1;y++){int i=ix(x,y,1);
                for(int z=1;z<nz-1;z++,i++)
                    next[i]=(pressure[i+sx]+pressure[i-sx]+pressure[i+sy]+pressure[i-sy]+pressure[i+1]+pressure[i-1]-right[i])*(1.f/6);
            }
            next.swap(pressure);
        }
        for(int x=1;x<nx-1;x++)for(int y=1;y<ny-1;y++)for(int z=1;z<nz-1;z++){
            int i=ix(x,y,z);float a=pressure[i];
            vel[i].u=vel[i].u-V(pressure[i+sx]-a,pressure[i+sy]-a,pressure[i+1]-a);
        }
        for(auto& d:drops){
            V p=d.p;Cell adv=sample(p);
            p+=adv.u;
            d.p=p;d.mass*=.997f;
        }
        std::erase_if(drops,[](Drop d){V p=d.p;return p.x<2||p.x>nx-3||p.y<2||p.y>ny-3||p.z<2||p.z>nz-3;});
        stepId++;
    }
};
// A second, finer volume preserves the rolling surface of the dye. Incoming
// light is attenuated along the light path before integrating the camera ray.
struct Cloud{
    static constexpr int k=3,Xn=Tank::nx*k,Yn=Tank::ny*k,Zn=Tank::nz*k,SY=Xn*Zn,SX=Zn;
    struct Voxel{float mass=0,light=1;};
    vector<Voxel> field;
    vector<int> lo,hi;
    Cloud(const Tank& t):field(SY*Yn),lo(Xn*Yn,Zn),hi(Xn*Yn,-1){
        auto cubic=[](float x){
            float a=1-x;
            return std::array<float,4>{cub(a)/6,(4-6*x*x+3*cub(x))/6,(4-6*a*a+3*cub(a))/6,cub(x)/6};
        };
        for(auto d:t.drops){
            V p=d.p*k;int x=p.x,y=p.y,z=p.z;
            auto a=cubic(p.x-x),b=cubic(p.y-y),c=cubic(p.z-z);
            for(int j=0;j<4;j++)for(int h=0;h<4;h++){
                int col=(x+h-1)+Xn*(y+j-1);
                float w=a[h]*b[j]*d.mass;
                int i=col*Zn+z-1;
                for(int l=0;l<4;l++)field[i+l].mass+=c[l]*w;
                lo[col]=min(lo[col],z-1);hi[col]=max(hi[col],z+2);
            }
        }
        for(int y=Yn-2;y>=1;y--)for(int x=1;x<Xn;x++){
            int i=x*SX+y*SY;
            for(int z=1;z<Zn;z++,i++){
                auto a=field.data()+i+SY;
                float light=mix(mix(a[0].light,a[-SX].light,.71f),mix(a[-1].light,a[-1-SX].light,.71f),.38f);
                field[i].light=light/(1+.62f*field[i].mass);
            }
        }
    }
    V march(float u,float v,V sky)const{
        if(u<1||u>Xn-2||v<1||v>Yn-2)return sky;
        int x=u,y=v,i=x+y*Xn;
        int near=max({hi[i],hi[i+1],hi[i+Xn],hi[i+Xn+1]});
        int far=min({lo[i],lo[i+1],lo[i+Xn],lo[i+Xn+1]});
        if(near<far)return sky;
        float du=u-x,dv=v-y;
        V c=0;float tr=1;
        const auto* base=field.data()+i*Zn;
        for(int z=near;z>=far&&tr>.003f;z--){
            auto p=base+z;
            float m=mix(mix(p[0].mass,p[SX].mass,du),mix(p[SY].mass,p[SY+SX].mass,du),dv);
            if(m<.00009f)continue;
            float L=mix(mix(p[0].light,p[SX].light,du),mix(p[SY].light,p[SY+SX].light,du),dv);
            float density=.74f*m;
            float op=1-1/(1+density+.5f*density*density);
            V shade=mix(V(41,54,91),V(97,121,162),sat(v/142));
            shade+=V(157,122,74)*sqrtf(L)+V(32,25,16)*L;
            c+=shade*(tr*op);tr*=1-op;
        }
        auto shoulder=[](float x){return x<218?x:218.f+37*(1-expf((218-x)/37));};
        c=sky*tr+c;
        return {shoulder(c.x),shoulder(c.y),shoulder(c.z)};
    }
};
