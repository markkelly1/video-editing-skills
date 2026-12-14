#pragma once
#include "shapes.hpp"

struct Bicycle {
    Town& world; float t;
    V position(float T)const{return {1.39f-2.302f*(T-2.48f),-.046f,3.291f-5.122f*s(2.48f,5.39f,T)};}
    V P=position(t),F=norm(position(t+.001f)-position(t-.001f));
    float lean=.18f*(bell((t-2.83f)*2)-bell((t-5.04f)*2));
    V R=rot(cross(F,Y),F,lean),U=cross(R,F);
    V pt(float x,float y,float z=0)const{return P+F*x+U*y+R*z;}
    float pathLength()const{
        float distance=0;V p=position(0);
        for(int i=1;i<=72;i++){V q=position(t*i/72.f);distance+=len(q-p);p=q;}
        return distance;
    }
    float distance=pathLength();
    void wheels(){
        for(int side:{-1,1}){
            V wheel=pt(side*.574f,.351f);
            float steer=side>0?lean*1.61f:0.f;
            V A=F*cosf(steer)+R*sinf(steer),D=cross(A,U);
            world.ring(wheel,A,U,.33f,.029f,pale*1.13f,66);
            world.ring(wheel,A,U,.297f,.015f,azure,58);
            world.rod(wheel-D*.094f,wheel+D*.094f,.041f,sun);
            for(int j=0;j<18;j++){
                float a=tau*j/18-distance/.352f;
                V edge=wheel+(A*cosf(a)+U*sinf(a))*.308f;
                world.rod(wheel+D*(j%2?.042f:-.042f),edge,.0076f,pale*.641f,-1,5);
                if(j%9==0)world.bulb(edge-(edge-wheel)*.14f,F*.039f,Y*.041f,R*.02f,orange);
            }
        }
        V a=pt(-.574f,.351f),b=pt(0,.359f),c=pt(-.181f,.805f),d=pt(.442f,.794f);
        world.rod(a,b,.027f,orange);world.rod(b,c,.042f,orange);
        world.rod(c,a,.025f,orange);world.rod(c,d,.038f,orange);
        world.rod(d,b,.041f,orange);world.rod(c,pt(-.194f,.93f),.025f,pale);
        world.bulb(pt(-.196f,.925f),F*.156f,U*.041f,R*.102f,violet);
        world.ring(b+R*.051f,F,U,.106f,.018f,sun);
        for(int side:{-1,1}){
            world.rod(pt(.574f,.351f,side*.074f),d+R*(.046f*side),.027f,orange);
            world.rod(pt(-.586f,.351f,side*.086f),pt(-.586f,.766f,side*.115f),.017f,pale);
        }
        world.rod(d,pt(.397f,1.057f),.023f,pale);
        world.rod(pt(.396f,1.055f,-.252f),pt(.396f,1.055f,.252f),.025f,pale);
        world.sphere(pt(.493f,.965f),.052f,sun*1.38f);
        world.block(pt(-.582f,.782f),F*.214f,U*.025f,R*.128f,pale);
        world.block(pt(-.632f,.944f),F*.161f,U*.141f,R*.132f,copper);
        world.block(pt(-.632f,1.083f),F*.178f,U*.026f,R*.142f,sun);
        world.block(pt(-.632f,.943f),F*.029f,U*.173f,R*.136f,pale);
    }
    void person(){
        V hip=pt(-.184f,.985f+.019f*wave(distance*2.9f));
        V shoulder=pt(.108f,1.41f+.018f*wave(distance*2.9f));
        V spine=norm(shoulder-hip),right=cross(spine,R);
        world.bulb(hip,F*.157f,U*.124f,R*.179f,cobalt);
        // Raglan jacket and two bands of retroreflective tape.
        world.f.mesh(24,30,[&](float u,float v){
            V n=right*cosf(tau*v)+R*sinf(tau*v);
            V p=mix(hip,shoulder,u)+right*((.124f+.051f*sinf(pi*u))*cosf(tau*v))+R*((.151f+.062f*u)*sinf(tau*v));
            V c=(u<.061f||u>.78f&&u<.89f)?pale*1.4f:sun*1.1f;
            return RayVertex{p,world.tint(p,n,c)};
        });
        world.bulb(shoulder,right*.133f,spine*.123f,R*.207f,sun);
        V head=shoulder+U*.223f+F*.129f;
        world.rod(shoulder,head,.085f,orange);
        world.bulb(head,F*.12f,U*.157f,R*.117f,V(1.31f,.76f,.316f),14);
        world.bulb(head+U*.077f-F*.012f,F*.164f,U*.111f,R*.149f,copper*1.22f,12);
        world.bulb(head+U*.041f+F*.056f,F*.179f,U*.029f,R*.149f,sun);
        world.bulb(head+F*.071f+U*.014f,F*.074f,U*.033f,R*.112f,deep);
        world.bulb(head+F*.121f-U*.021f,F*.029f,U*.031f,R*.025f,pale);
        world.block(mix(hip,shoulder,.578f)-right*.164f,right*.080f,spine*.195f,R*.153f,azure);
        for(int side:{-1,1}){
            V shoulderJoint=shoulder+R*(side*.171f),grip=pt(.399f,1.061f,side*.223f);
            V elbow=mix(shoulderJoint,grip,.526f)-U*.112f-F*.083f+R*(side*.052f);
            world.rod(shoulderJoint,elbow,.083f,orange,.065f);
            world.sphere(elbow,.071f,orange);
            world.rod(elbow,grip,.067f,sun,.043f);
            world.bulb(grip,F*.062f,U*.054f,R*.043f,pale);
            float phi=distance/.686f+.36f+(side>0?pi:0);
            V spindle=pt(0,.359f,.118f*side);
            V pedal=spindle+F*(.158f*cosf(phi))-U*(.158f*sinf(phi));
            V joint=hip+R*(.092f*side);
            V ankle=pedal-F*.066f+U*.086f;
            V delta=ankle-joint;
            V bend=norm(cross(R,delta));
            V knee=mix(joint,ankle,.5f)+bend*sqrtf(max(.00001f,.451f*.451f-.25f*len2(delta)));
            world.rod(spindle,pedal,.019f,pale);
            world.rod(joint,knee,.102f,cobalt*1.21f,.072f);
            world.sphere(knee,.073f,cobalt*1.21f);
            world.rod(knee,ankle,.075f,azure,.043f);
            world.rod(mix(knee,ankle,.754f),ankle,.055f,orange,.046f);
            world.bulb(pedal+U*.057f-F*.018f,F*.139f,U*.055f,R*.061f,pale*1.37f);
        }
    }
    void make(){wheels();person();}
};
