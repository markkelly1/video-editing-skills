#include "space.hpp"
enum Material {Paper=1,Grid,Cedar,Sill,Tatami,Braid,Oak,Lacquer,Stoneware,Tea,
               Maple,Twig,Leaf,Scarlet,Gold,Rock,Moss,Pool,Far,Snow,Drifting,Cloud};
struct Season {
    float f,gap,slide,fall;V eye,aim,leaf;
    Season(float f):f(f){
        slide=ramp(5,88,f);
        gap=.489f+1.571f*slide;
        float truck=ramp(-20,163,f);
        eye={-.357f+.549f*truck,1.161f+.049f*truck,5.918f-.467f*truck};
        aim={-.092f+.179f*truck,1.161f+.049f*truck,0};
        fall=ramp(39,128,f);
        float x=-.186f+.702f*fall+.641f*sinf(4.63f*pi*fall)*sinf(pi*fall);
        float z=-2.221f+3.346f*fall;
        leaf=V(x,1.916f*(1-fall)+.013f+.126f*sinf(5*pi*fall)*sinf(pi*fall),z);
    }
};
struct TeaRoom:Mesh{
    Season q;
    void screen(float side,float x,float z){
        float w=1.678f;
        x+=w*.5f;
        V c={x*side,1.257f,z};
        box(c+V(0,0,-.028f),{w,2.488f,.015f},Paper);
        for(float end:{-1.f,1.f}){
            box(c+V(end*(w*.5f-.023f),0,0),{.051f,2.483f,.051f},Cedar);
            box(c+V(0,end*1.219f,0),{w,.069f,.044f},Cedar);
        }
        for(int i=1;i<5;i++)box(c+V(w*(i*.2f-.5f),.048f,-.01f),{.018f,2.321f,.023f},Grid);
        for(int i=1;i<=8;i++)box(c+V(0,.061f+1.157f*(i/4.f-1),-.009f),{w,.019f,.027f},Grid);
        box(c+V(0,-1.083f,-.006f),{w,.227f,.039f},Cedar);
        if(z>0){
            box(c+V(-side*(w*.5f-.023f),-.273f,.014f),{.053f,.174f,.032f},Sill);
            box(c+V(-side*(w*.5f-.023f),-.278f,.027f),{.024f,.119f,.015f},Lacquer);
        }
    }
    void room(){
        for(int j=-2;j<=2;j++){
            float x=1.577f*j;
            box({x,-.049f,1.975f},{1.569f,.097f,3.886f},Tatami);
            for(float side:{-1.f,1.f})
                box({x+side*.773f,.001f,1.975f},{.034f,.008f,3.886f},Braid);
        }
        box({0,-.068f,0},{8,.194f,.238f},Oak);
        box({0,.031f,.044f},{7.58f,.011f,.038f},Sill);
        for(int j=0;j<7;j++)box({0,-.116f,-.174f-j*.154f},{8.559f,.082f,.143f},Oak);
        for(float side:{-1.f,1.f}){
            screen(side,2.123f,-.033f);
            screen(side,q.gap,.048f);
            box({side*3.486f,1.837f,.038f},{.143f,3.812f,.294f},Sill);
            box({side*3.944f,1.73f,.012f},{.711f,3.666f,.161f},Cedar);
        }
        box({0,2.606f,.028f},{8.288f,.214f,.315f},Sill);
        box({0,2.466f,.072f},{8.028f,.064f,.127f},Oak);
        box({0,3.064f,-.097f},{8.316f,.731f,.101f},Cedar);
        for(int j=-10;j<=10;j++)
            box({j*.381f,2.919f,.002f},{.044f,.478f,.127f},Sill);
        box({0,3.199f,.042f},{8.027f,.262f,.304f},Sill);
        tray();
    }
    void tray(){
        V c(-1.143f,.221f,1.198f);
        for(float i:{-1.f,1.f})for(float j:{-1.f,1.f}){
            V p=c+V(.468f*i,-.22f,.209f*j);
            rod(p,p+V(-.027f*i,.211f,-.021f*j),.027f,.059f,Lacquer);
        }
        rounded(c,{1.414f,.082f,.706f},.031f,Lacquer);
        rounded(c+V(0,.041f),{1.378f,.017f,.679f},.008f,Cedar);
        V bowl=c+V(.042f,.049f,-.017f);
        lathe(bowl,{{.001f,.002f},{.087f,.002f},{.094f,.012f},{.086f,.038f},{.166f,.068f},
             {.217f,.121f},{.238f,.221f},{.243f,.268f},{.238f,.28f},{.227f,.273f},{.219f,.213f},
             {.191f,.132f},{.108f,.066f},{.002f,.064f}},Stoneware,{},88);
        rod(bowl+V(0,.198f),bowl+V(0,.211f),.219f,.219f,Tea,66);
    }
    void hills(){
        for(int j=0;j<4;j++){
            float z=-8.7f-3.79f*j;
            s.patch(103,1,Far+100+j,[&](float u,float v){
                float x=(u-.5f)*46;
                float y=.573f+.44f*j+(.557f+.213f*j)*noise(x*.257f,1.23f*j)+.156f*noise(1.48f*x,j)+
                         (.677f+.19f*j)*sinf(x*(.459f-.054f*j)+1.68f*j+.473f);
                return V(x,-1.84f+(1.848f+y)*v,z);
            },false);
        }
        box({0,-.544f,-7.169f},{27,.467f,13.027f},Pool);
        for(int j=0;j<13;j++){
            float a=hash2(72,j),b=hash2(j,81);
            V c(-3.889f+j*.623f,-.261f+.258f*a,-2.673f+.553f*b);
            V size(.488f+.499f*b,.312f+.387f*a,.476f);
            s.patch(32,20,Rock,[&](float u,float v){
                float t=(v-.5f)*(pi-.0001f);
                V n=ring(turn*u)*cosf(t)+V(0,sinf(t));
                float r=1+.141f*noise(5*n.x+j,6*n.y+n.z)+.181f*noise(2*n.y,2*n.z);
                return c+r*size*n;
            });
        }
    }
    void blade(V c,float scale,float angle,float tilt,int color,float turnOver=0){
        // Five folded lobes share a stem. Their creases turn independently in the light.
        for(int i=-2;i<=2;i++){
            float theta=angle+i*.617f;
            float length=scale*(1-.109f*abs(i));
            int n=color==Drifting?7:3;
            s.patch(6,n,color,[&](float u,float t){
                float leafWidth=length*(.022f+.266f*sinf(t*pi)*(1.164f-t*.691f));
                V pt(leafWidth*cosf(turn*u),t*length+scale*.07f,
                     leafWidth*(.162f*sinf(turn*u)+.373f*fabsf(cosf(turn*u)))-length*.244f*sq(t));
                return c+ry(rx(rz(pt,theta),tilt),turnOver);
            });
        }
        if(color==Drifting)rod(c,c+ry(rx(rz(V(0,-.079f),angle),tilt),turnOver),.008f,.003f,Twig,9);
    }
    void garden(){
        hills();
        s.span=V(.907f,.919f,1);s.origin=V(-.112f,-.025f,0);
        auto branch=[&](Profile path,float r,float end){
            s.patch(24,path.x.size()*7,Maple,[&](float u,float v){
                V t=unit(path(v+.0001f)-path(v-.0001f)),d=unit(cross(V(0,0,1),t));
                float w=r+(end-r)*v;
                return path(v)+w*(d*cosf(turn*u)+cross(t,d)*sinf(turn*u))*(1+.062f*sinf(9*turn*u+v*6));
            });
        };
        branch({{1.552f,-.289f,-2.677f},{1.369f,.181f,-2.72f},{1.546f,.691f,-2.663f},
                {1.093f,1.061f,-2.64f},{.756f,1.633f,-2.58f},{.812f,2.001f,-2.61f},{1.347f,2.291f,-2.62f}},.133f,.017f);
        branch({{1.323f,.871f,-2.65f},{.612f,1.092f,-2.64f},{.017f,1.296f,-2.524f},{-.241f,1.666f,-2.397f},
                {-.742f,1.842f,-2.553f},{-1.056f,2.14f,-2.62f}},.079f,.014f);
        branch({{1.377f,.842f,-2.69f},{1.756f,1.14f,-2.823f},{2.23f,1.23f,-2.879f},{2.594f,1.931f,-2.732f}},.061f,.011f);
        branch({{-.472f,1.778f,-2.508f},{-.978f,1.711f,-2.51f},{-1.281f,1.864f,-2.511f},{-1.62f,1.881f,-2.47f}},.029f,.005f);
        branch({{.789f,1.931f,-2.61f},{.407f,2.114f,-2.51f},{.197f,2.477f,-2.55f},{-.273f,2.534f,-2.52f}},.039f,.006f);
        branch({{1.871f,1.167f,-2.83f},{2.019f,1.472f,-2.73f},{1.967f,1.608f,-2.69f},{1.716f,1.82f,-2.72f}},.038f,.009f);
        for(int k=0;k<47;k++){
            float a=hash2(k,22),b=hash2(41,k),d=hash2(59,k);
            V seed;
            switch(k%8){
                case 0:seed={-.979f,1.712f,-2.51f};break;
                case 1:seed={-1.362f,1.864f,-2.514f};break;
                case 2:seed={-.318f,1.684f,-2.409f};break;
                case 3:seed={.423f,2.121f,-2.523f};break;
                case 4:seed={.803f,1.966f,-2.611f};break;
                case 5:seed={1.159f,2.225f,-2.619f};break;
                case 6:seed={1.981f,1.534f,-2.699f};break;
                default:seed={2.243f,1.294f,-2.861f};break;
            }
            V end=seed+V(1.527f*a,.293f+.711f*b,.897f*d);
            V fork=mix(seed,end,.493f)+V(.051f,-.073f,.024f);
            rod(seed,fork,.015f,.01f,Twig,8);rod(fork,end,.011f,.002f,Twig,8);
            for(int j=0;j<21;j++){
                float x=hash2(311*k+j,j),y=hash2(314*k+j,j+81),z=hash2(317*k+j,21);
                V p=end+V(.539f*x,.284f*y,.561f*z);
                int color=y>.322f?Gold:(z>.011f?Scarlet:Leaf);
                float sw=.083f*sinf(q.f*.08f+6.18f*x+k);
                blade(p,.087f+.059f*z+sw*.024f,x*5.196f+sw,1.002f*b+sw,color);
            }
        }
        s.span=V(1);s.origin=V(0);
    }
    void fall(){
        float t=q.fall;
        blade(q.leaf,.167f,1.181f+7.236f*t,1.53f+1.626f*sinf(t*turn*2)*sinf(t*pi),Drifting,(1-t)*1.79f);
    }
};
struct Wash {
    Season q;
    V pigment(int m,V p,V n,V e,V uv,float shadow)const{
        V warm(1,.764f,.458f),sky(.966f,.968f,.829f);
        V key=unit(V(-.454f,.88f,-1));
        float light=clamp1(dot(n,key));
        V r=2*dot(n,e)*n-e;
        float fresnel=fres(clamp1(dot(n,e)));
        float wood=.04f*noise(21*p.x,196*p.y)+.034f*noise(229*p.x,22*p.y);
        if(m>=Far+100){
            float i=m-Far-100;
            float haze=clamp1(.208f+.153f*i+.203f*(1.586f-p.y));
            return mix(V(.169f,.318f,.349f),sky,haze+.017f*noise(p.x*3,p.y*7));
        }
        if(m==Maple||m==Twig){
            float bark=noise(p.x*117,p.y*31);
            return V(.182f,.109f,.078f)*(.616f+1.079f*light+.309f*n.x+.269f*bark)+V(.076f*fresnel);
        }
        if(m>=Leaf&&m<=Gold||m==Drifting){
            V base=m==Gold?V(1.134f,.634f,.149f):m==Leaf?V(.927f,.221f,.078f):V(.819f,.1f,.053f);
            return base*(.746f+.271f*light+.186f*n.y+.125f*noise(7*p.x,6*p.y))+warm*(fresnel*.199f+.081f);
        }
        if(m==Rock){
            float pat=noise(17*p.x,17*p.z+3*p.y);
            V base=mix(V(.211f,.229f,.203f),V(.461f,.487f,.233f),ramp(.34f,.898f,n.y+pat));
            return base*(.452f+.778f*light+.289f*pat+.194f*noise(79*p.x,73*p.y+87*p.z));
        }
        if(m==Pool){
            float shade=.932f-.087f*p.z-.203f*gauss((p.z+3.131f)/.816f);
            return mix(V(.456f,.604f,.554f),V(.938f,.882f,.61f),.327f+.396f*noise(4*p.x,81*p.z))*min(1.058f,shade);
        }
        float side=1-.375f*sq(p.x*.259f);
        float trans=clamp1(.871f+.131f*p.y-.253f*sq(p.y-1.031f));
        float paper=side*trans*(1-.549f*shadow);
        if(m==Paper){
            float cotton=.023f*noise(77*p.x,239*p.y)+.014f*noise(23*p.x,36*p.y);
            float edge=ramp(.001f,.073f,min(uv.x,1-uv.x))*ramp(0,.05f,min(uv.y,1-uv.y));
            return V(.151f,.092f,.062f)+V(1.037f,.853f,.602f)*(paper+cotton)*(.922f+.078f*edge);
        }
        if(m==Grid)return V(.168f,.079f,.044f)+warm*(.188f*paper+.101f*light+wood);
        if(m==Cedar&&p.z>.534f){
            float d=gauss((p.x+1.101f)/.22f)*gauss((p.z-1.183f)/.203f);
            return V(.18f,.074f,.027f)*(1-.71f*d)+warm*(.062f*noise(17*p.x,231*p.z)+.12f*fresnel);
        }
        if(m==Cedar)return V(.253f,.145f,.092f)*(.486f+.339f*paper+light*.521f)+V(wood)+warm*(.067f*fresnel);
        if(m==Sill)return V(.117f,.056f,.044f)*(.823f+.819f*light)+V(wood*.48f);
        if(m==Oak){
            float bright=q.gap-abs(p.x-.376f*p.z);
            float lum=ramp(-.087f,.037f,bright)*(.928f-.136f*p.z);
            return V(.427f,.252f,.146f)*(.41f+.561f*lum+.39f*light)+warm*(.054f*noise(14*p.x,179*p.z));
        }
        if(m==Braid||m==Tatami){
            float bright=ramp(-.047f,.094f,q.gap-fabsf(p.x-.429f*p.z));
            float along=ramp(2.614f,1.317f,p.z);
            float sun=bright*along;
            float yarn=.042f*sinf(319*p.z+.867f*sinf(101*p.x))+.019f*cosf(339*p.x)+.027f*noise(47*p.x,114*p.z);
            float d=gauss((p.x+1.117f)/.833f)*gauss((p.z-1.207f)/.481f);
            float table=ramp(.798f,.635f,fabsf(p.x+1.043f))*ramp(.475f,.315f,fabsf(p.z-1.466f));
            float foot=gauss((fabsf(p.x+1.143f)-.468f)/.091f)*gauss((fabsf(p.z-1.198f)-.209f)/.054f);
            float drift=gauss((p.x-q.leaf.x-.412f*q.leaf.y)/.126f)*gauss((p.z-q.leaf.z-q.leaf.y)/.129f);
            float shade=(1-.587f*d)*(1-.553f*table)*(1-.681f*foot)*(1-.54f*drift);
            V base=m==Braid?V(.112f,.128f,.097f):V(.748f,.626f,.417f);
            return base*(.349f+.764f*sun+.148f*along+yarn)*shade;
        }
        if(m==Lacquer){
            return V(.067f,.031f,.026f)+V(.063f,.03f,.009f)*light+warm*(.32f*fresnel+.059f*gauss((r.y-.781f)/.038f));
        }
        if(m==Stoneware){
            float pat=.074f*noise(66*p.x,52*p.y)+.031f*sinf(139*p.y);
            float trim=.23f*gauss((p.y-.461f)/.005f)+.164f*gauss((p.y-.477f)/.008f);
            float ambient=.379f+.138f*ramp(.29f,.474f,p.y)+.21f*clamp1(dot(n,unit(V(.784f,.582f,.21f))));
            return V(.914f,.874f,.72f)*(ambient+.523f*light+pat+.187f*n.y)-V(trim)+warm*(.594f*fresnel+.39f*powf(clamp1(dot(r,key)),9));
        }
        if(m==Tea)return V(.227f,.289f,.042f)+V(.143f*fresnel);
        return V(.2f);
    }
    void develop(int w,int h){
        int aa=3;
        Stage stage(w*aa,h*aa,Camera(q.eye,q.aim,7.277f));
        TeaRoom room{{stage},q};
        room.garden();
        int ww=w/3,hh=h/3;
        vector<V> shadow(ww*hh);
        for(int y=0;y<hh;y++)for(int x=0;x<ww;x++){
            float tally=0;
            for(int j=0;j<3*aa;j++)for(int i=0;i<3*aa;i++){
                int mat=stage.buf[(y*3*aa+j)*w*aa+x*3*aa+i].mat;
                if(mat>=Maple&&mat<=Gold)tally+=1;
            }
            shadow[y*ww+x]=V(tally/(9*aa*aa));
        }
        blur(shadow,ww,hh,max(2,ww/51));blur(shadow,ww,hh,max(2,ww/76));
        room.room();room.fall();
        stage.develop(aa,[&](int m,V p,V n,V e,V uv){
            float dim=0;
            if(m==Paper||m==Cedar||m==Grid){
                Vertex a=stage.project(p,V(0));
                int x=clamp(int((a.x/aa)/3),0,ww-1),y=clamp(int((a.y/aa)/3),0,hh-1);
                dim=shadow[x+y*ww].x;
            }
            return pigment(m,p,n,e,uv,dim);
        },[&](V,V ray){
            return mix(V(1.121f,1.023f,.853f),V(.673f,.811f,.819f),ramp(-.072f,.254f,ray.y));
        });
    }
};
int main(int argc,char**argv){
    if(argc!=6)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),start=atoi(argv[4]),count=atoi(argv[5]);
    for(int i=0;i<count;i++)Wash{Season(start+i)}.develop(w,h);
}
