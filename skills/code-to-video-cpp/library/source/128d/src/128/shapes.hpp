#pragma once
#include "film.hpp"
// Primitive colours encode the return strength, surface class and local variation.
const V cobalt{.10f,.38f,1.08f}, azure{.06f,.79f,1.2f}, pale{.58f,1.11f,1.16f};
const V copper{1.21f,.28f,.043f}, orange{1.28f,.56f,.041f}, sun{1.31f,.953f,.23f};
const V deep{.035f,.109f,.203f},violet{.521f,.286f,1.03f};
struct Town{
    Film& f;
    V lamp=norm({.3f,.94f,-.583f});
    V tint(V p,V n,V c){
        float r=abs(dot(n,norm(f.cam.eye-p)));
        return c*(.60f+.22f*sat(dot(n,lamp))+.22f*r);
    }
    void panel(V p,V a,V b,V c){
        V n=norm(cross(a,b));
        c=tint(p,n,c);
        f.quad({p-a-b,c},{p+a-b,c},{p+a+b,c},{p-a+b,c});
    }
    void block(V p,V a,V b,V d,V c){
        for(int j:{-1,1}){
            panel(p+a*j,b,d,c);panel(p+b*j,d,a,c);panel(p+d*j,a,b,c);
        }
    }
    void box(V p,float a,float b,float d,V c){block(p,X*(.5f*a),Y*(.5f*b),Z*(.5f*d),c);}
    void bulb(V p,V a,V b,V d,V c,int res=9){
        f.ellipsoid(p,a,b,d,res,[&](V P,V N){return tint(P,N,c);});
    }
    void sphere(V p,float r,V c,int n=7){bulb(p,X*r,Y*r,Z*r,c,n);}
    void rod(V a,V b,float r,V c,float end=-1.f,int m=9){
        if(end<0)end=r;
        V d=norm(b-a),u=norm(cross(d,abs(d.y)>.9f?X:Y)),v=cross(d,u);
        f.mesh(3,m,[&](float p,float q){
            V n=u*cosf(tau*q)+v*sinf(tau*q);
            V pt=p==0?a:(p==1?b:((p<.5f)?a+n*r:b+n*end));
            return RayVertex{pt,tint(pt,n,c)};
        });
    }
    void ring(V p,V a,V b,float r,float thick,V c,int n=46){
        V h=norm(cross(a,b));
        f.mesh(n,8,[&](float u,float v){
            V d=a*cosf(tau*u)+b*sinf(tau*u),N=d*cosf(tau*v)+h*sinf(tau*v);
            V q=p+d*r+N*thick;
            return RayVertex{q,tint(q,N,c)};
        });
    }
    void lantern(V p){
        rod(p,p+Y*4.51f,.087f,pale*.67f,.044f);rod(p,p+Y*.81f,.113f,cobalt);
        for(int i=0;i<4;i++)ring(p+Y*(.72f+.079f*i),X,Z,.11f,.024f,azure,14);
        V a=p+Y*4.22f,b=p+Y*4.66f-Z*.5f;
        rod(a,b,.052f,pale*.71f);rod(b,b-Z*.81f,.054f,pale*.71f);
        bulb(b-Z*.83f-Y*.037f,X*.16f,Y*.106f,Z*.38f,sun);
    }
    void tree(V root,int k){
        rod(root,root+Y*2.92f,.189f,azure*.64f,.094f);
        for(int j=0;j<8;j++){
            unsigned key=j*796u+k*7813u;
            V d=norm({rnd(key+1)-.5f,.42f+.4f*rnd(key+7),rnd(key+4)-.5f});
            V a=root+Y*(1.26f+.82f*rnd(key+5)),b=a+d*2.16f;
            rod(a,b,.084f,azure*.73f,.032f,6);
            for(int i=0;i<14;i++){
                key+=73816u;
                V h=b+V{rnd(key+31)-.5f,rnd(key+34)-.5f,rnd(key+36)-.5f}*1.49f;
                float r=.17f+.296f*rnd(key+39);
                V colour=mix(V{.019f,.42f,.333f},V(.33f,1.1f,.505f),rnd(key+41));
                bulb(h,X*r,Y*(r*.76f),Z*(r*.89f),colour,4);
            }
        }
    }
    void houses(){
        for(int j=-4;j<=3;j++){
            float x=6.f*j-.811f;
            float z=8.f+1.7f*rnd(79894+j);
            float height=9.5f+3.f*rnd(234+j);
            V wall=mix(azure*.494f,violet*.654f,rnd(53115+j));
            box({x,height/2,z+2},6,height,4,wall);
            for(float y:{.5f,3.1f,6.1f,9.1f})box({x,y,z-.089f},6.04f,.135f,.243f,azure*.81f);
            for(int i=0;i<3;i++){
                float xc=x-2.01f+2.01f*i;
                for(float y:{4.56f,7.51f,10.55f}){
                    if(y+.93f>height)continue;
                    box({xc,y,z-.058f},1.36f,1.86f,.126f,deep*.46f);
                    for(int k:{-1,1}){
                        box({xc+.67f*k,y,z-.13f},.098f,1.92f,.184f,pale*.591f);
                        box({xc,y+.92f*k,z-.135f},1.49f,.093f,.19f,pale*.67f);
                    }
                    box({xc,y+.31f,z-.15f},1.34f,.046f,.081f,azure);
                    box({xc,y,z-.15f},.051f,1.8f,.092f,azure);
                    if((j+i)%2==0){
                        box({xc,y-.91f,z-.371f},1.68f,.116f,.778f,azure*.84f);
                        for(int k=-4;k<=4;k++)box({xc+.188f*k,y-.49f,z-.741f},.031f,.84f,.03f,pale*.61f);
                        box({xc,y-.11f,z-.741f},1.67f,.057f,.061f,pale*.71f);
                    }
                }
                box({xc,1.27f,z-.109f},1.81f,2.4f,.234f,deep);
                box({xc+1.f,1.26f,z-.13f},.19f,2.54f,.32f,azure);
                box({xc,1.99f,z-.24f},1.82f,.045f,.08f,sun);
            }
            V tone=(j&1)?V(.528f,.985f,1.19f):V(.869f,.646f,.211f);
            for(int i=0;i<18;i++){
                V c=i%2==0?tone:wall;
                V p={x-2.72f+.32f*i,2.77f,z-.812f};
                panel(p,X*.161f,Y*.297f+Z*.82f,c);
                box(p-Z*.806f-Y*.375f,.32f,.21f,.038f,c);
            }
        }
    }
    void city(){
        for(int i=-18;i<=18;i++)for(int j=-9;j<=12;j++){
            panel({i*1.5f,-.055f,j*1.5f},X*.751f,Z*.751f,V(.272f,.257f,.67f));
        }
        for(int i=-10;i<=10;i++)for(float z:{3.89f,-2.73f})
            box({i*1.75f,-.022f,z},1.01f,.028f,.121f,pale);
        for(int s:{-1,1}){
            for(int k=-12;k<=12;k++)box({2.f*k,-.032f,s*.785f},2.001f,.078f,.134f,azure*.92f);
            for(int k=-12;k<=12;k++)box({2.f*k,.004f,s*.784f},2.001f,.014f,.047f,pale);
        }
        for(int k=0;k<11;k++)box({-2.97f,-.031f,-2.83f+k*.713f},2.181f,.014f,.369f,pale*.704f);
        box({0,.015f,7.49f},44.f,.131f,5.2f,cobalt*.679f);
        box({0,.057f,4.913f},44.f,.132f,.149f,pale*.91f);
        for(int j=-4;j<=4;j++){
            lantern({j*6.f+.36f,.091f,5.421f});
            tree({j*6.f+2.95f,.096f,6.04f},j+6);
            V p={j*6.f-1.2f,.092f,5.31f};
            for(int k:{0,1,2,3})rod(p+X*(.62f*k),p+X*(.62f*k)+Y*.764f,.046f,azure*.83f,.055f,6);
            rod(p+Y*.744f,p+X*1.86f+Y*.744f,.032f,azure*.97f);
        }
        houses();
        for(int i=-4;i<=4;i++){
            V a={6.f*i,4.922f,0};
            rod(a-V(.01f,0,0),a+X*6.01f,.023f,pale);
            rod(a+Y*.49f,a+Y*.49f+X*6.01f,.021f,azure);
            rod(a,a+Y*.49f,.022f,pale*.82f);
            if(i%2==0)rod(a+Y*.21f-Z*3.9f,a+Y*.228f+Z*6,.018f,cobalt);
        }
    }
    void tram(float x){
        V o={x,.371f,0};
        V coat=copper,trim=sun;
        // A rounded carriage with separate glazing, waist, corner stanchions and roof.
        auto band=[&](float y,float h,float length,float width,float r,V c){
            f.mesh(3,52,[&](float u,float v){
                float a=tau*v;
                V d={cosf(a),0,sinf(a)};
                V b={copysignf(length-r,d.x),0,copysignf(width-r,d.z)};
                V p=o+Y*(y+(u<.5f?-.5f:.5f)*h)+(b+d*r)*(u==0||u==1?0.f:1.f);
                V n=(u==0||u==1?Y:d);
                return RayVertex{p,tint(p,n,c)};
            });
            // Close horizontal end faces at the requested levels.
            for(int k:{-1,1})panel(o+Y*(y+.5f*h*k),X*(length-r),Z*(width-r),c);
        };
        box(o+Y*.33f,7.213f,.54f,2.11f,deep);
        band(.44f,.73f,3.96f,1.195f,.266f,coat*.74f);
        band(.855f,.86f,3.99f,1.228f,.259f,coat);
        band(.54f,.083f,4.022f,1.245f,.274f,trim);
        band(1.225f,.117f,4.011f,1.246f,.267f,trim);
        band(1.916f,1.327f,3.913f,1.188f,.312f,deep*.85f);
        band(2.574f,.281f,4.011f,1.23f,.276f,orange);
        band(2.744f,.142f,4.065f,1.286f,.264f,sun);
        band(2.854f,.281f,3.963f,1.165f,.29f,cobalt);
        band(2.983f,.21f,3.74f,.99f,.31f,azure);
        for(int side:{-1,1}){
            float z=1.213f*side;
            for(int i=0;i<=8;i++){
                float dx=-3.52f+.88f*i;
                box(o+V(dx,1.89f,z),.118f,1.238f,.112f,orange);
                if(i<8){
                    box(o+V(dx+.441f,2.262f,z),.824f,.053f,.089f,trim);
                    if(i==0||i==7){
                        box(o+V(dx+.441f,.941f,z*1.042f),.785f,1.562f,.071f,deep*.88f);
                        for(int k:{0,1,2})box(o+V(dx+.075f+.362f*k,1.373f,z*1.082f),.045f,2.051f,.063f,sun);
                        for(int j:{0,1})box(o+V(dx+.438f,.256f+.088f*j,z*1.08f),.828f,.061f,.105f,pale);
                    }
                }
            }
            box(o+V(0.f,.234f,z*.95f),7.72f,.093f,.117f,orange);
            for(float dx:{-1.754f,1.754f}){
                box(o+V(dx,.087f,1.07f*side),1.677f,.138f,.172f,deep);
                for(float j:{-.69f,0.f,.69f})box(o+V(dx+j,-.041f,1.07f*side),.112f,.273f,.16f,cobalt);
            }
            for(float dx:{-2.215f,-1.291f,1.291f,2.215f}){
                V p=V{x+dx,.334f,1.094f*side};
                rod(p-Z*.081f,p+Z*.081f,.344f,cobalt*.853f);
                ring(p+Z*(.095f*side),X,Y,.296f,.034f,azure);
                rod(p,p+Z*(.15f*side),.117f,sun);
                for(int i=0;i<6;i++){
                    float a=i*tau/6-x/.344f;
                    rod(p+Z*(.092f*side),p+Z*(.092f*side)+V(cosf(a),sinf(a),0)*.252f,.026f,azure);
                }
            }
            float end=3.945f*side;
            for(int i:{-1,0,1})box(o+V(end,1.926f,.854f*i),.129f,1.242f,.117f,trim);
            box(o+V(end*1.033f,.186f,0),.263f,.176f,2.26f,pale*.84f);
            for(int k=0;k<5;k++)box(o+V(end*1.019f,.733f+k*.088f,0),.075f,.039f,.89f,azure*.98f);
            for(float zz:{-.89f,.89f}){
                V base=o+V(end*1.013f,2.169f,zz);
                rod(base,base+Z*(zz*.69f)+X*(side*.126f),.025f,sun);
                box(base+Z*(zz*.69f)+X*(side*.126f)-Y*.123f,.111f,.272f,.132f,orange);
            }
            box(o+V(end*1.034f,2.576f,0),.058f,.226f,1.104f,deep);
            for(int i=0;i<10;i++)box(o+V(end*1.05f,2.58f,(i-4.5f)*.091f),.063f,.083f,.059f,sun);
            for(float zz:{-.729f,.729f}){
                V p=o+V(end*1.022f,.874f,zz);
                rod(p,p+X*(side*.082f),.151f,pale*1.46f);
                ring(p+X*(side*.11f),Y,Z,.166f,.032f,sun*1.17f);
            }
            for(float zz:{-.449f,.449f}){
                V p=o+V(0,3.051f,zz),q=p+V(side*.89f,.73f,0),r=p+V(0,1.50f,0);
                rod(p,q,.044f,orange);rod(q,r,.044f,sun);
            }
        }
        box(o+V(0,4.53f,0),.322f,.075f,1.652f,pale);
        for(int i=-2;i<=2;i++)box(o+V(.81f*i,3.13f,0),.517f,.117f,1.281f,azure);
    }
};
