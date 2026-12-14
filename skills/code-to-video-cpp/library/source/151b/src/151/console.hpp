#pragma once
#include "film.hpp"

enum Pattern{bare,panels,deck,planks,hazard,grooves,rubber,steel,strobe,tiles};
const V orange{1.159f,.404f,.041f},yellow{1.138f,.764f,.119f},ivory{.989f,.938f,.864f},
        black{.095f,.083f,.143f},iron{.307f,.339f,.462f},tin{.629f,.706f,.801f},
        teal{.041f,.873f,.892f},green{.116f,1.226f,.437f};
struct Matrix{
    V p,x=X,y=Y,z=Z;
    V point(float i,float j,float k)const{return p+x*i+y*j+z*k;}
    Matrix move(float i,float j,float k)const{return {point(i,j,k),x,y,z};}
    Matrix turn(V axis,float a)const{return {p,rot(x,axis,a),rot(y,axis,a),rot(z,axis,a)};}
};
struct Console{
    Film& f;
    float t;
    V sun=norm(V(.659f,.883f,-.324f));
    V material(Pattern p,float a,float b,V colour){
        if(p==bare||p==strobe)return colour;
        int x=int(floorf(fract(a)*32)),y=int(floorf(fract(b)*32));
        float grain=rnd(x*4657u+y*53321u);
        float n=.87f+.176f*grain;
        int dx=min(x,31-x),dy=min(y,31-y),d=min(dx,dy);
        if(p==deck||p==tiles||p==panels){
            if(p==deck||p==tiles){
                int cell=(int(floorf(a))+int(floorf(b)))&1;
                if(cell)colour*=p==deck?.783f:.564f;
                if((x<2&&y<2)||(x>29&&y>29))n=.262f;
            }
            if(d==0)n=.381f;
            if((x==1||y==1)&&d>0)n=1.263f;
            if((x==30||y==30)&&d>0)n=.639f;
            if(dx==3&&dy==3)n=.231f;
            if(dx==4&&dy==3)n=1.221f;
            if(p==panels&&d>4){
                n*=1.f-.174f*(x%4==0&&grain>.637f);
                if(x>=8&&x<24&&y>20&&y<27)n*=y%2?.21f:.914f;
                if(y==6&&x>7&&x<13)colour=yellow;
            }
        }
        if(p==planks){
            if(x%6==0||grain>.783f)n*=.732f;
            if(y%7==1&&grain>.592f)n*=1.22f;
            if(abs(x-y)<=2||abs(x+y-31)<=2||d<=3){
                int g=min({abs(x-y),abs(x+y-31),d});
                colour=mix(V(.643f,.287f,.118f),V(1.f,.664f,.287f),.607f+.311f*grain);
                if(g==2||d==0)colour*=.472f;
                if(dx==2&&dy==2)colour=iron;
            }
        }
        if(p==hazard){
            if((x+y/2)%16<8)colour=black;
            if(dy<3)colour=dy==2?tin:iron;
            n*=grain<.061f?.544f:1.f;
        }
        if(p==grooves){
            if(y%8==0)n*=.241f;
            if(y%8==1)n*=1.443f;
            if(y%8==7)n*=.564f;
            if(dx<1)n*=.491f;
        }
        if(p==rubber){
            n*=((x+dy)%6<4)?.934f:.486f;
            if(dy<3)n*=.606f;
        }
        if(p==steel){
            if(d<2)n*=.557f;
            if(y%6==0)n*=.84f;
            if(dx==2&&dy==2)colour=white;
        }
        return colour*n;
    }
    float shade(V n)const{return .533f+.528f*sat(.21f+dot(n,sun));}
    struct Vertex{V p;V uv;};
    void face(V a,V b,V c,V d,V colour,Pattern pattern=bare,float width=1,float height=1,float light=1){
        V pts[4]={a,b,c,d};
        V coords[4]={{0,1,0},{width,1,0},{width,1-height,0},{0,1-height,0}};
        Vertex input[4];float depth[4];
        for(int i=0;i<4;i++){
            depth[i]=dot(pts[i]-f.cam.eye,f.cam.fw);
            coords[i].z=light*(.967f+.088f*sat(pts[i].y*.3f))*(1.f-.241f*s(9,21,depth[i]));
            if(pattern==strobe)coords[i].z=1;
            input[i]={pts[i],coords[i]};
        }
        // Clip in camera space first. The console then rounds the projected
        // vertices and interpolates u and v directly across each triangle.
        Vertex clip[8];int count=0;
        constexpr float near=.249f;
        for(int i=0;i<4;i++){
            int j=(i+1)%4;
            bool visible=depth[i]>=near,crosses=(depth[j]>=near)!=visible;
            if(visible)clip[count++]=input[i];
            if(crosses){
                float k=(near-depth[i])/(depth[j]-depth[i]);
                clip[count++]={mix(pts[i],pts[j],k),mix(coords[i],coords[j],k)};
            }
        }
        if(count<3)return;
        Screen points[8];
        for(int i=0;i<count;i++){
            auto q=f.project(clip[i].p,clip[i].uv);
            q.x=roundf(q.x*1.68f)/1.68f;q.y=roundf(q.y*1.68f)/1.68f;
            points[i]=q;
        }
        for(int i=2;i<count;i++)f.fill(points[0],points[i-1],points[i],[&](V uv){
            return material(pattern,uv.x,uv.y,colour)*uv.z;
        });
    }
    void cube(Matrix m,V ext,V colour,Pattern pattern=bare){
        for(int i:{1,-1}){
            if(dot(f.cam.eye-m.p,m.z)*i>ext.z)
                face(m.point(-ext.x,-ext.y,i*ext.z),m.point(ext.x,-ext.y,i*ext.z),
                     m.point(ext.x,ext.y,i*ext.z),m.point(-ext.x,ext.y,i*ext.z),colour,pattern,1,1,shade(m.z*i));
            if(dot(f.cam.eye-m.p,m.x)*i>ext.x)
                face(m.point(i*ext.x,-ext.y,-ext.z),m.point(i*ext.x,-ext.y,ext.z),
                     m.point(i*ext.x,ext.y,ext.z),m.point(i*ext.x,ext.y,-ext.z),colour,pattern,1,1,shade(m.x*i));
            if(dot(f.cam.eye-m.p,m.y)*i>ext.y)
                face(m.point(-ext.x,i*ext.y,-ext.z),m.point(ext.x,i*ext.y,-ext.z),
                     m.point(ext.x,i*ext.y,ext.z),m.point(-ext.x,i*ext.y,ext.z),colour,pattern,1,1,shade(m.y*i));
        }
    }
    void tube(Matrix m,float bottom,float top,float h,V colour,Pattern pattern=bare,int sides=10){
        V apex=m.point(0,h,0),foot=m.point(0,-h,0);
        for(int i=0;i<sides;i++){
            float a=tau*i/sides,b=tau*(i+1)/sides;
            V u=m.x*cosf(a)+m.z*sinf(a),v=m.x*cosf(b)+m.z*sinf(b);
            V p=foot+u*bottom,q=foot+v*bottom,r=apex+v*top,w=apex+u*top;
            face(p,q,r,w,colour,pattern,1,1,shade(norm((u+v)*h+m.y*(bottom-top))));
            face(w,r,apex,apex,colour,bare,1,1,shade(m.y));
            face(p,q,foot,foot,colour,bare,1,1,shade(-m.y));
        }
    }
    void beam(V a,V b,V widths,V colour,Pattern pattern=bare){
        V y=norm(b-a),x=norm(cross(y,abs(y.z)<.971f?Z:X)),z=cross(x,y);
        cube({(a+b)*.5f,x,y,z},{widths.x,len(b-a)*.5f,widths.z},colour,pattern);
    }
    void shadow(V p,float x,float z,float alpha){
        auto a=f.project(p);
        if(a.q<=0)return;
        float d=f.cam.fx*max(x,z)*a.q*1.87f;
        for(int j=max(0,int(a.y-d));j<=min(f.H-1,int(a.y+d));j++)
            for(int i=max(0,int(a.x-d));i<=min(f.W-1,int(a.x+d));i++){
                V ray=f.cam.ray(i+.5f,j+.5f);
                if(ray.y>=-.02f)continue;
                V r=f.cam.eye+ray*((p.y-f.cam.eye.y)/ray.y)-p;
                float k=sq(r.x/x)+sq(r.z/z);
                float al=k<.521f?1.f:k<.826f?.692f:k<1?.421f:0;
                f.pix[j*f.W+i].c*=1.f-alpha*al;
            }
    }
    void output(int width,int height){
        const int dither[16]={0,8,2,10,12,4,14,6,3,11,1,9,15,7,13,5};
        vector<unsigned char> out(width*height*3);
        for(int j=0;j<height;j++)for(int i=0;i<width;i++){
            int x=(i*2+1)*f.W/(2*width),y=(j*2+1)*f.H/(2*height);
            V c=f.pix[y*f.W+x].c;
            float level=(dither[4*(y&3)+(x&3)]+.5f)/16.f;
            auto channel=[&](float a){return (unsigned char)(min(31,int(sat(a)*31.f+level))*255/31);};
            int k=(j*width+i)*3;
            out[k]=channel(c.x);out[k+1]=channel(c.y);out[k+2]=channel(c.z);
        }
        if(fwrite(out.data(),1,out.size(),stdout)!=out.size())std::exit(2);
    }
};
