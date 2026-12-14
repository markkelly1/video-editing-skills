#pragma once
#include "film.hpp"
const V pink{1.677f,.051f,.628f},electric{.092f,1.11f,1.61f},ink{.023f,.011f,.085f},plum{.148f,.031f,.243f};
struct Drive{
    float t;
    float take=2.073f,land=3.809f;
    float a=t-take,b=t-land;
    float x=-.68f+.798f*s(.0f,2.135f,t)-1.13f*s(3.86f,5.91f,t);
    float z=t*19.5f;
    float pulse=s(1.63f,2.09f,t)-s(3.736f,4.19f,t);
    float yaw=.045f*bell((t-1.163f)*1.39f)-.137f*bell((t-3.24f)*2.3f)+.074f*bell((t-4.45f)*4.01f)-.057f*bell((t-5.01f)*2.91f);
    float road(float p)const{
        float d=min(abs(p-take*19.5f),abs(p-land*19.5f));
        return 1.155f*sq(sat(1-d/5.47f));
    }
    bool gap(float u)const{return u>19.5f*take&&u<19.5f*land;}
    float trackHeight(float u)const{return gap(u)?1.155f+4.74f*(u/19.5f-take)*(land-u/19.5f):road(u);}
    float suspension=b>0?-.151f*expf(-5.11f*b)*sinf(21.8f*b):0;
    float ground=(trackHeight(z-1.435f)+trackHeight(z+1.435f))*.5f;
    float pitch=atanf((trackHeight(z+1.435f)-trackHeight(z-1.435f))/2.87f)+.049f*pulse+suspension*.481f;
    float roll=-.046f*sinf(t*2.93f)+.183f*bell((t-2.914f)*2.712f)-.071f*bell((t-4.31f)*4.96f);
};
struct Coupe{
    Film& f;Drive k;
    V D={sinf(k.yaw)*cosf(k.pitch),sinf(k.pitch),cosf(k.yaw)*cosf(k.pitch)};
    V A=rot(norm(cross(Y,D)),D,k.roll),U=cross(D,A);
    V O={k.x,k.ground+.071f+k.suspension,k.z};
    V pos(float x,float y,float z)const{return O+A*x+U*y+D*z;}
    V finish(V p,V N){
        V view=norm(f.cam.eye-p);
        V r=N*(2*dot(view,N))-view;
        float rim=powf(1-sat(dot(N,view)),2.661f);
        V c=mix(ink,V(.252f,.042f,.342f),sat(.81f*N.y+.29f));
        c+=pink*(.34f*bell((r.y-.084f)*8.31f)+.143f*bell((r.y+.14f)*43));
        c+=electric*(.412f*bell((r.y-.27f)*18.36f)+.24f*rim+.14f*bell((r.y+.76f)*31));
        c+=V(.672f,.261f,.101f)*bell((r.x+.213f)*4.75f)*bell((r.y-.113f)*12.17f);
        return c;
    }
    void strip(V a,V b,float r,V c,int n=6){
        V axis=norm(b-a);
        V R=norm(cross(axis,abs(dot(axis,A))>.9f?U:A)),Vv=cross(axis,R);
        f.mesh(1,n,[&](float u,float v){return RayVertex{mix(a,b,u)+(R*cosf(tau*v)+Vv*sinf(tau*v))*r,c};});
    }
    void rect(V p,V a,V b,V c){
        f.quad({p-a-b,c},{p+a-b,c},{p+a+b,c},{p-a+b,c});
    }
    void block(V p,V a,V b,V d,V c){
        for(int j:{-1,1}){
            rect(p+a*j,b,d,c*.74f);rect(p+b*j,d,a,c*1.094f);rect(p+d*j,a,b,c*.86f);
        }
    }
    void tyre(int j,int side){
        float z=j*1.435f;
        float angle=k.z/.346f;
        V p=pos(1.043f*side,.279f-k.suspension,z);
        if(!k.gap(k.z+z))p.y=k.road(k.z+z)+.347f;
        V N=A*side;
        f.mesh(72,20,[&](float u,float v){
            float phi=u*tau+angle,phase=v*tau;
            V r=U*cosf(phi)+D*sinf(phi);
            float a=copysignf(powf(abs(sinf(phase)),.37f),sinf(phase));
            float b=copysignf(powf(abs(cosf(phase)),.6f),cosf(phase));
            V q=p+r*(.258f+.091f*a)+N*(b*.15f);
            V colour=V(.016f,.012f,.046f)+V(.101f,.036f,.138f)*(.51f+.31f*r.y)*wave(21*phase+2*sinf(phi*29));
            return RayVertex{q,colour};
        });
        f.mesh(1,56,[&](float u,float v){
            return RayVertex{p+N*.135f+(U*cosf(tau*v)+D*sinf(tau*v))*(.269f*u),ink};
        });
        for(int ring=0;ring<2;ring++){
            f.mesh(60,7,[&](float u,float v){
                V n=U*cosf(tau*u)+D*sinf(tau*u);
                V q=p+N*.151f+n*(ring?.205f:.238f)+(N*cosf(tau*v)+n*sinf(tau*v))*.012f;
                return RayVertex{q,ring?pink*.934f:electric*.85f};
            });
        }
        for(int i=0;i<9;i++){
            float phi=i*tau/9+angle;
            V dir=U*cosf(phi)+D*sinf(phi),crossD=cross(N,dir);
            rect(p+N*.153f+dir*.116f,dir*.087f,crossD*.013f,V(.231f,.243f,.623f));
        }
    }
    void skin(){
        // Belt, shoulder and roof share cross-sections, with a deep rear recess.
        const float row[][6]={
           {-2.318f,1.076f,.268f,.647f,.761f,.898f},
           {-2.178f,1.189f,.218f,.673f,.826f,1.054f},
           {-1.704f,1.176f,.129f,.713f,.853f,1.048f},
           {-1.065f,1.15f,.137f,.691f,.818f,.969f},
           {-.186f,1.11f,.132f,.697f,.784f,.917f},
           {1.188f,1.127f,.132f,.669f,.761f,.904f},
           {1.72f,1.153f,.154f,.617f,.737f,.962f},
           {2.237f,1.044f,.176f,.48f,.57f,.878f},
           {2.356f,.961f,.198f,.337f,.407f,.819f}
        };
        V rings[9][10];
        for(int i=0;i<9;i++){
            auto [z,w,low,h,top,crown]=row[i];
            V *a=rings[i];
            a[0]=pos(-w*.932f,low,z);a[1]=pos(-w*.996f,low+.142f,z);a[2]=pos(-w,h,z);
            a[3]=pos(-w*.955f,top-.041f,z);a[4]=pos(-crown,top,z);
            a[5]=pos(crown,top,z);a[6]=pos(w*.955f,top-.041f,z);a[7]=pos(w,h,z);
            a[8]=pos(w*.996f,low+.142f,z);a[9]=pos(w*.932f,low,z);
            if(!i)continue;
            for(int j=0;j<10;j++){
                int b=(j+1)%10;
                V Q=rings[i-1][j],R=rings[i-1][b],S=a[b],T=a[j];
                V N=norm(cross(T-Q,R-Q));
                if(dot(N,Q-pos(0,.43f,z))<0)N=-N;
                f.quad({Q,finish(Q,N)},{R,finish(R,N)},{S,finish(S,N)},{T,finish(T,N)});
            }
        }
        for(int i:{0,8})for(int j=1;j<9;j++){
            V colour=i==0?V(.063f,.021f,.107f):ink;
            f.face({rings[i][0],colour},{rings[i][j],colour},{rings[i][j+1],colour});
        }
        for(int k:{-1,1}){
            for(int i=0;i<8;i++){
                int l=k<0?2:7;
                strip(rings[i][l],rings[i+1][l],.012f,pink*.76f);
            }
            strip(pos(1.154f*k,.173f,-1.064f),pos(1.153f*k,.173f,1.017f),.021f,electric);
            for(int i=0;i<5;i++){
                float z=-.826f+.118f*i;
                strip(pos(1.155f*k,.294f,z),pos(1.154f*k,.598f,z+.128f),.03f,ink);
            }
            V P=pos(k*1.213f,.784f,.536f);
            block(P,A*.122f,U*.047f,D*.069f,V(.411f,.074f,.317f));
            strip(P-A*.069f*k,pos(1.047f*k,.72f,.64f),.029f,ink);
            strip(P+U*.044f-A*.119f,P+U*.044f+A*.119f,.011f,pink);
        }
        // Smoked canopy, side windows, roof straps and a louvred engine cover.
        for(int side:{-1,1}){
            V a=pos(.907f*side,.774f,-1.349f),b=pos(.711f*side,1.265f,-.541f),
              c=pos(.721f*side,1.278f,.247f),d=pos(.93f*side,.747f,1.217f);
            f.quad({a,ink},{b,V(.32f,.036f,.401f)},{c,ink},{d,V(.17f,.031f,.226f)});
            strip(a,b,.051f,V(.372f,.104f,.537f));strip(b,c,.033f,electric*.739f);strip(c,d,.044f,pink*.733f);
            strip(b,midpoint(a,d),.027f,ink);
        }
        rect(pos(0,1.274f,-.146f),A*.715f,D*.397f,V(.696f,.134f,.337f));
        f.quad({pos(-.92f,.74f,1.242f),pink},{pos(-.72f,1.276f,.239f),plum},{pos(.72f,1.276f,.239f),plum},{pos(.92f,.74f,1.242f),pink});
        V low=pos(0,.798f,-1.392f),high=pos(0,1.271f,-.54f);
        f.quad({low-A*.901f,ink},{low+A*.901f,ink},{high+A*.714f,V(.194f,.069f,.247f)},{high-A*.714f,V(.194f,.069f,.247f)});
        for(int i=0;i<10;i++){
            float v=i/10.f;
            V p=mix(low,high,v)-D*.024f+U*.022f;
            float w=.879f-.162f*v;
            block(p,A*w,U*.026f,D*.043f,V(.044f,.039f,.123f));
            strip(p-A*w+U*.023f-D*.041f,p+A*w+U*.023f-D*.041f,.008f,V(.266f,.178f,.733f));
        }
        for(int j:{-1,1}){
            block(pos(j*.873f,.897f,-1.941f),A*.034f,U*.151f,D*.092f,ink);
            V q=pos(j*1.178f,1.072f,-1.98f);
            block(q,A*.027f,U*.074f,D*.137f,pink*.722f);
        }
        block(pos(0,1.044f,-1.976f),A*1.184f,U*.032f,D*.11f,V(.275f,.044f,.343f));
        strip(pos(-1.164f,1.067f,-2.092f),pos(1.164f,1.067f,-2.092f),.012f,V(1.01f,.233f,.427f));
    }
    void lamps(){
        V hot={1.88f,.049f,.206f};
        block(pos(0,.534f,-2.343f),A*1.087f,U*.156f,D*.025f,ink*.441f);
        for(int side:{-1,1}){
            for(int j=0;j<7;j++)for(int i=0;i<3;i++){
                V p=pos(side*(.317f+.111f*j),.479f+.067f*i,-2.376f);
                rect(p,A*.048f,U*.024f,mix(hot,V(1.68f,.297f,.318f),.27f*float(i)));
            }
            for(int j=0;j<2;j++){
                V p=pos(side*(.629f+.232f*j),.276f,-2.382f);
                f.mesh(32,8,[&](float u,float v){
                    V d=A*cosf(tau*u)+U*sinf(tau*u),N=d*cosf(tau*v)+D*sinf(tau*v);
                    return RayVertex{p+d*.085f+N*.014f,finish(p,N)+electric*(.205f+.219f*k.pulse)};
                });
                rect(p+D*.019f,A*.081f,U*.081f,V(.002f,.012f,.035f));
                f.mote(p-D*.041f,.152f,electric,.181f+.41f*k.pulse);
            }
        }
        strip(pos(-1.052f,.371f,-2.372f),pos(1.052f,.371f,-2.372f),.011f,pink*.58f);
        for(int i=-3;i<=3;i++)block(pos(i*.152f,.208f,-2.329f),A*.014f,U*.081f,D*.042f,V(.127f,.049f,.286f));
    }
    static V midpoint(V a,V b){return (a+b)*.5f;}
    void chassis(){
        for(float x:{-.964f,.964f}){
            block(pos(x,.084f,0),A*.082f,U*.062f,D*1.855f,ink);
            block(pos(x,.036f,0),A*.042f,U*.024f,D*1.312f,electric*.641f);
        }
        for(float z:{-1.435f,1.435f}){
            strip(pos(-1.f,.247f,z),pos(1.f,.247f,z),.082f,V(.081f,.04f,.121f));
            block(pos(0,.087f,z),A*.553f,U*.091f,D*.42f,ink);
        }
        for(int j=-4;j<=4;j++)block(pos(.169f*j,.027f,0),A*.031f,U*.03f,D*.871f,V(.297f,.044f,.249f));
        for(int side:{-1,1}){
            strip(pos(side*.138f,.593f,-2.378f),pos(0,.492f,-2.378f),.013f,pink*.41f);
            strip(pos(side*.176f,.549f,-2.378f),pos(0,.442f,-2.378f),.013f,pink*.41f);
        }
    }
    void draw(){
        for(int s:{-1,1})for(int j:{-1,1})tyre(j,s);
        skin();chassis();lamps();
    }
};
