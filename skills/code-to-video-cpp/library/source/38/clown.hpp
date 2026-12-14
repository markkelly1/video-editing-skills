#pragma once
namespace peel {
constexpr V biscuit=rgb(0xffead2),ink=rgb(0x302038),blue=rgb(0x0861ca),rubber=rgb(0xf5af1f),tangerine=rgb(0xff8623),rouge=rgb(0xd84440),berry=rgb(0x631539),jade=rgb(0x1b8988);
struct Comic {
    static float radius(float h){
        return (79+7*g(h,-28,24)-9*g(h,-77,19))*sqrtf(pos(1-sq((h-3)/109)));
    }
    // Carve the face from one height field so the negative fits the nose,
    // lifted brow, drilled pupils and twisted moustache to sub-millimetre precision.
    static float z(float x,float y){
        return 10+66*sqrtf(pos(1-sq((y-3)/109)-sq(x/(79+7*g(y,-28,24)-9*g(y,-77,19)))));
    }
    static V model(float x,float y){
        float a=abs(x),dx=a-32;
        float D=0,l=0,tag=0;
        float eye=std::hypot(dx,1.08f*(y-14));
        float iris=std::hypot(dx+4,y-10);
        D+=9*g(y,-52,27)*g(x,0,46)+11*g(y,-84,15)*g(x,0,25);
        D+=17*g(a,48,19)*g(y,-19,19);
        D-=7*g(eye,21,5);D+=3*g(eye,25,2.6f);
        D+=21*sqrtf(pos(1-sq(eye/19.5f)))-1.9f*g(iris,8,1.1f)-6*g(iris,0,4.6f);
        if(eye<19.6f){tag=1;if(iris<9.1f)tag=2;if(iris<5.7f)tag=3;}
        if(eye>=19.6f&&eye<21.6f)tag=4;
        float brow=44+11*sn(a*.073f-.74f)+3*sn(x*.066f);
        float B=g(y,brow,5.6f)*window(9,18,49,63,a);
        D+=9*B;if(B>.31f)tag=4;
        D+=2.25f*g(y,66+4*sn(x*.065f),2.1f)*g(a,4,32);
        D+=2.44f*g(y,74+3*sn(x*.065f),2.1f)*g(a,6,34);
        float mouth=std::hypot(x*.92f,y+64);
        D+=8*g(mouth,14,4)-19*S(13,6,mouth);
        if(mouth<19)tag=5;
        if(mouth<11.5f)tag=6;
        float u=lin(0,61,a);
        float whisker=-33-8*sn(5*u)+21*sq(u)*sq(u);
        float moustache=g(y,whisker,8.2f-4*u)*window(0,10,52,61,a);
        D+=(15+1*sn(3.7f*y))*moustache;
        if(moustache>.23f)tag=4;
        float nose=std::hypot(x*.91f,y+11);
        D+=28*g(x,0,10)*g(y,1,30);
        D+=16*g(nose,0,23)+16*sqrtf(pos(1-sq(nose/20)));
        if(nose<20)tag=7;
        float hole=g(a,14.4f,3.6f)*g(y,-23.7f,2.81f);
        D-=7*hole;if(hole>.45f)tag=4;
        D*=S(0,10,radius(y)-a);
        if(a>radius(y))tag=0;
        l=(tag==3||tag==4||tag==6)?1.f:(tag==2?.64f:tag==5?.27f:tag==7?.15f:.0f);
        return {D,tag,l};
    }
    static V chalk(V f,float x,float y){
        V c=biscuit;
        switch(int(f.y)){
            case 1:c=white*255;break;
            case 2:c=jade;break;
            case 3:c=ink*.58f;break;
            case 4:c=ink;break;
            case 5:c=rouge;break;
            case 6:c=berry*.40f;break;
            case 7:c=V(248,97,66);break;
        }
        return mix(c,rouge,.46f*g(abs(x),51,14)*g(y,-23,14));
    }
    static V point(float x,float y){
        return {x,y,z(x,y)+model(x,y).x};
    }
    static void sculpt(Stage& s){
        s.grid(144,184,FACE,[&](float u,float v){
            float y=-106+218*v,x=(2*u-1)*radius(y);
            V f=model(x,y);
            return Point({x,y,z(x,y)+f.x},chalk(f,x,y),x,y);
        });
        s.grid(54,50,FACE,biscuit,272,218,[](float u,float v){
            float y=-106+218*v,a=pi*u;
            return V(radius(y)*cs(a),y,10-81*sn(a)*sqrtf(pos(1-sq((y-3)/109))));
        });
        for(float d:{-1.f,1.f}){
            V eye=point(28*d-2.5f,13);
            s.egg(eye,{2.25f,2.31f,2.12f},white*280,GLINT,13,8);
            V ear(d*78,0,11);
            s.egg(ear,{16,26,12},biscuit,FACE,22,16);
            s.egg(ear+V(3*d,1,9),{9,18,6},V(234,173,147),FACE,17,10);
            s.tube(27,8,FACE,biscuit,[&](float u){return ear+V(d*(1+9*sn(u*tau)),18*cs(u*tau),12+3*sn(u*pi));},3.51f);
            for(int i=0;i<7;i++){
                float x=(49-11*i)*d,y=69+11*sn(i*.92f),z=-23-17*cs(i*.91f);
                s.egg({x,y,z},{29,25,26},ink,HAIR,19,12);
            }
            for(int i=0;i<4;i++){
                float a=i*.61f;
                s.egg({d*(75+5*sn(a)),47-18*cs(a*1.4f),-4-17*sn(a)},{14,21,16},ink,HAIR,18,11);
            }
        }
        s.stick({0,-157,-22},{0,-75,-22},32,biscuit,FACE,31);
        s.egg({0,-163,-19},{103,32,68},biscuit,FACE,51,21);
        for(float d:{-1.f,1.f}){
            s.tube(19,16,CLOTH,rouge,[&](float u){return V(d*41*u,-137+4*sn(u*pi),28+2*u);},[](float u){return 9+13*sn(2.2f*u);});
            s.egg({d*41,-137,30},{6,20,18},rouge,CLOTH,18,11);
        }
        s.egg({0,-137,48},{14,14,11},berry,CLOTH,18,11);
        s.grid(77,17,METAL,ink,357,40,[](float u,float v){
            return V(0,-219+42*v,-19)+course(u*tau)*(89+7*sn(v*3*pi));
        },true);
        s.stick({0,-411,-25},{0,-210,-25},73,berry,METAL,24);
    }
};
}
