#pragma once
#include "film.hpp"
// Fixed lamp pitches. The moving source never displaces an individual lens.
struct Lattice{
    static constexpr float pitch=.077f;
    static constexpr int X0=64,Y0=42,Z0=43;
    static constexpr int NX=X0*2+1,NY=Y0*2+1,NZ=Z0*2+1;
    static constexpr int N=NX*NY*NZ;
    struct Cell{V rgb;float weight;float density;};
    struct Lit{V pt,c;float density,depth;};
    vector<Cell> volume=vector<Cell>(N);
    vector<int> active;
    void excite(V p,V rgb,float gain=1.f,float sigma=.83f){
        float u=X0+p.x/pitch,v=Y0+p.y/pitch,w=Z0+p.z/pitch;
        int x=floorf(u),y=floorf(v),z=floorf(w);
        if(x<0||x>=NX-1||y<0||y>=NY-1||z<0||z>=NZ-1)return;
        float inv=1.f/sq(sigma);
        for(int k=0;k<2;k++)for(int j=0;j<2;j++)for(int i=0;i<2;i++){
            float d=sq(u-x-i)+sq(v-y-j)+sq(w-z-k);
            if(d>sigma*sigma)continue;
            float strength=s(1.f,.034f,d*inv)*gain;
            if(strength<.003f)continue;
            int key=((z+k)*NY+y+j)*NX+x+i;
            Cell& c=volume[key];
            float dot=quart(strength);
            if(c.weight==0)active.push_back(key);
            c.weight+=dot;c.rgb+=rgb*dot;
            c.density=max(c.density,strength);
        }
    }
    // Split a small bright accent across the neighbouring emitters as it crosses a cell.
    void accent(V p,V colour){
        V a=p/pitch+V(X0,Y0,Z0);
        for(int z=int(a.z);z<=int(a.z)+1;z++)
            for(int y=int(a.y);y<=int(a.y)+1;y++)
                for(int x=int(a.x);x<=int(a.x)+1;x++){
                    if(x<0||x>=NX||y<0||y>=NY||z<0||z>=NZ)continue;
                    int key=(z*NY+y)*NX+x;
                    float r=sq(x-a.x)+sq(y-a.y)+sq(z-a.z);
                    if(r>=1.23f)continue;
                    Cell& c=volume[key];
                    if(c.weight==0)active.push_back(key);
                    V old=c.rgb*(c.density/max(.000001f,c.weight));
                    c.rgb=old+colour*expf(-2.57f*r);
                    c.density=c.weight=1;
                }
    }
    void reset(){
        for(int i:active)volume[i]=Cell{};
        active.clear();
    }
    void blend(vector<V>& sum,vector<int>& list,float exposure){
        for(int i:active){
            if(len2(sum[i])==0)list.push_back(i);
            Cell& a=volume[i];
            sum[i]+=a.rgb*(exposure*a.density/max(1e-18f,a.weight));
        }
        reset();
    }
    static V at(int i){
        return V{float(i%NX-X0),float(i/NX%NY-Y0),float(i/(NX*NY)-Z0)}*pitch;
    }
};
struct Gallery{
    Film& f;
    void bead(V p,V c,float rad){
        auto a=f.project(p);
        if(a.q<0)return;
        float r=rad*a.q*f.cam.fx;
        if(a.x< -r||a.x>f.W+r||a.y< -r||a.y>f.H+r)return;
        int L=max(0,int(a.x-r-.5f)),R=min(f.W-1,int(a.x+r+.5f));
        int T=max(0,int(a.y-r-.5f)),B=min(f.H-1,int(a.y+r+.5f));
        for(int y=T;y<=B;y++)for(int x=L;x<=R;x++){
            float u=(x+.5f-a.x)/r,v=(y+.5f-a.y)/r,q=u*u+v*v;
            if(q>1.24f)continue;
            float strength=sat(.5f+(1.f-sqrtf(q))*r);
            float z=sqrtf(max(0.f,1.f-q));
            float h=.43f+.76f*z+.34f*bell(q*5);
            float glint=bell((u+.31f)*4.6f)*bell((v+.34f)*6.9f);
            V col=c*h+white*(.51f*glint*sat(luma(c)*2.4f));
            Pixel& b=f.pix[y*f.W+x];
            b.c=mix(b.c,col,strength*sat(.46f+2.49f*luma(c)));
        }
    }
    void stand(){
        // The dark mount and occasional unlit beads place the light in a room.
        for(int z=-25;z<=25;z+=2)for(int x=-61;x<=61;x+=2){
            float pitch=Lattice::pitch;
            float px=x*pitch,pz=z*pitch;
            V a={px,-2.614f,pz};
            V colour=V(.064f,.108f,.239f)*(.18f+.57f*rnd(12819u*x+z));
            f.mote(a,.040f,colour,.831f);
            if((z+25)%8!=0||(x+61)%4!=0)continue;
            for(int y=-32;y<=37;y+=2){
                V p={px,y*pitch,pz};
                f.mote(p,.024f,colour,.289f);
            }
        }
        for(int i=-124;i<=124;i++){
            V p={.0385f*i,-2.623f,-1.984f};
            f.mote(p,.023f,V(.077f,.173f,.37f),.511f);
        }
    }
    void display(vector<V>& sum,vector<int>& list){
        stand();
        vector<Lattice::Lit> lamps;
        for(auto key:list){
            V p=Lattice::at(key),c=sum[key];
            c*=.947f+.117f*rnd(key);
            lamps.push_back({p,c,0,dot(p-f.cam.eye,f.cam.fw)});
        }
        std::sort(lamps.begin(),lamps.end(),[](const auto&a,const auto&b){return a.depth>b.depth;});
        for(auto& lamp:lamps){
            V p=lamp.pt,q=lamp.c*1.224f;
            bead(p,q,Lattice::pitch*.275f);
        }
    }
};
