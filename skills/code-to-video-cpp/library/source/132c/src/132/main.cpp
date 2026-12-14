#include "atelier.hpp"

// A two-storey corner garage. Drive through +Z towards the centre, then exit along +X.
constexpr int shell=0xfff3d6, ivory=0xfff9e8, sage=0xa2d8c8, aqua=0x57b5ac,
  teal=0x216b72, dark=0x21464d, navy=0x1e3b48, yellow=0xffbb38, white=0xfffbef,
  concrete=0xc4dbd6, asphalt=0x779090, rubber=0x192d3a, red=0xff4025, light=0xfff5af;
constexpr float lane=.82f, deck=4.28f, half=2.36f;
struct Garage: Model {
    void tyre(V p,int side,float angle){
        Frame old=f;f=old*Frame{p,X,Y,Z*float(side)};
        turn({},Z,rubber,{{-.126,0},{-.126,.284},{-.095,.329},{.064,.329},{.106,.306},{.126,.261},{.126,0}},40);
        cyl(Z*.126f,Z*.135f,.216f,shell,32);
        cyl(Z*.135f,Z*.147f,.166f,navy,32);
        for(int k=0;k<5;k++){
            float a=k*2*PI/5-angle;
            cyl({0,0,.147f},{.136f*cosf(a),.136f*sinf(a),.147f},.021f,shell,10);
        }
        cyl(Z*.148f,Z*.174f,.076f,ivory);
        f=old;
    }
    // Plan sections describe a continuous greenhouse between the belt line and the roof.
    void canopy(int colour){
        Frame old=f;
        struct Station {float y,back,nose,width;};
        Station s[]={{.795,-1.367,1.17,.754},{.963,-1.307,1.048,.745},{1.374,-1.016,.54,.631},{1.434,-.902,.391,.569}};
        // Rounded corners and flat panes use the same ring indices at every station.
        auto ring=[](Station a,int i){
            int j=(i/7)%4;float u=(j+(i%7)/6.f)*PI*.5f;
            return V{(j==0||j==3?a.nose-.172f:a.back+.172f)+.172f*cosf(u),a.y,
              (j<2?1:-1)*(a.width-.172f)+.172f*sinf(u)};
        };
        for(int j=0;j<3;j++)for(int i=0;i<28;i++){
            V a=ring(s[j],i),b=ring(s[j],i+1),c=ring(s[j+1],i+1),d=ring(s[j+1],i);
            V n=unit(cross(d-a,b-a));
            quad(vertex(a,n),vertex(b,n),vertex(c,n),vertex(d,n),j==0?Ink(colour,.18f):Ink(0x245469,.63f));
            if(j>0&&(i==0||i==6||i==7||i==13||i==14||i==20||i==21||i==27))cyl(a,d,.032f,colour,8);
        }
        for(int k:{-1,1}){
            cyl({-.51f,.95f,.755f*k},{-.508f,1.381f,.636f*k},.042f,colour,12);
            cyl({-1.17f,.956f,.747f*k},{.887f,.956f,.747f*k},.024f,ivory,10);
        }
        // Bright work along the roof line. The front and rear screens are inset.
        for(int k:{-1,1}){
            V a={-.53f,.98f,.742f*k},b={-.515f,1.378f,.644f*k};
            cyl(a,b,.015f,navy,10);
        }
        box({-.259f,1.423f,0},{1.746f,.154f,1.34f},Ink(shell,.38f),.076f,4);
        f=old;
    }
    void car(V p,float heading,float distance,int colour,bool delivery=false,float pitch=0){
        Frame old=f;f=old*yaw(p,heading)*roll({},pitch);
        box({0,.339f,0},{3.035f,.163f,1.396f},navy,.07f);
        box({0,.597f,0},{3.434f,.581f,1.572f},Ink(colour,.32f),.174f,5);
        box({.73f,.851f,0},{1.787f,.107f,1.394f},Ink(colour,.32f),.053f,3);
        if(!delivery)canopy(colour);
        else {
           box({-.113f,1.125f,0},{2.996f,.846f,1.548f},Ink(shell,.2f),.116f,3);
           box({.835f,1.224f,0},{1.129f,.53f,1.558f},0x265164,.102f,3);
           for(int k:{-1,1}){cyl({1.316f,.93f,.702f*k},{1.316f,1.476f,.702f*k},.065f,shell,12);}
           box({-.708f,1.164f,0},{1.368f,.306f,1.57f},colour,.062f);
        }
        for(int k:{-1,1}){
            for(int j:{-1,1}){
                V q={1.143f*j,.329,.744f*k};
                tyre(q,k,distance/.329f);
                V h={1.677f*j,.655f,.525f*k};
                cyl(h,h+X*(.057f*j),.145f,ivory);
                cyl(h+X*(.057f*j),h+X*(.069f*j),.107f,j>0?light:0xc52823);
            }
            box({1.701f*k,.423f,0},{.131f,.122f,1.449f},ivory,.048f);
            box({1.72f*k,.56f,0},{.05f,.126f,.639f},navy,.022f);
            box({1.766f*k,.437f,0},{.032f,.116f,.405f},yellow,.015f);
            box({-.33f,.84f,.784f*k},{.214f,.053f,.034f},shell,.016f);
            box({.744f,.981f,.816f*k},{.112f,.133f,.22f},colour,.05f);
            box({0,.397f,.787f*k},{1.495f,.043f,.032f},0xff9773,.008f);
        }
        f=old;
    }
    void turntable(float y,float heading){
        box({0,.117f,0},{4.68f,.189f,4.68f},teal);
        for(int side:{-1,1}){
          for(int piece=0;piece<2;piece++){
            const float mid=.232f,hi=y-.271f,h=(hi-mid)*.5f;
            float dx=sqrtf(3.616f*3.616f-h*h)*.5f;
            for(int s:{-1,1}){
                float z=1.47f*side+s*.106f;
                V a={-s*dx,mid+h*piece,z},b={s*dx,mid+h*(piece+1),z};
                beam(a,b,.195f,.15f,yellow,Z,.024f);
                for(V t:{a,(a+b)*.5f,b}){t.z=side*1.47f;
                    cyl(t-Z*.226f,t+Z*.226f,.114f,navy,20);
                    cyl(t-Z*.238f,t+Z*.238f,.062f,ivory,16);}
            }
          }
          for(float h:{.195f,y-.228f})box({0,h,1.47f*side},{4.05f,.119f,.5f},navy,.029f);
        }
        box({0,y-.154f,0},{4.645f,.285f,4.645f},navy,.055f);
        box({0,y-.109f,0},{4.664f,.099f,4.664f},yellow,.02f);
        box({0,y-.025f,0},{4.64f,.044f,4.64f},teal,.022f);
        V center={0,y-.026f,0};
        cyl(center,center+Y*.044f,2.222f,navy,128);
        cyl(center+Y*.044f,center+Y*.054f,2.161f,sage,128);
        cyl(center+Y*.054f,center+Y*.065f,2.119f,asphalt,128);
        Frame old=f;f=yaw({0,y+.039f,0},heading);
        // A toothed kerb is bolted to the rotor, making rotation legible at a glance.
        for(int k=0;k<24;k++){
          auto rim=[](float phi,float r){return V{r*cosf(phi),.006f,r*sinf(phi)};};
          float a=k*PI/12;
          plane(rim(a,1.936f),rim(a+.129f,1.936f)-rim(a,1.936f),rim(a+.01f,2.098f)-rim(a,1.936f),yellow);
        }
        for(int k:{-1,1}){
          box({0,.002f,k*1.057f},{3.366f,.006f,.075f},white);
          for(int j:{-1,1})box({1.668f*j,.002f,k*.966f},{.045f,.006f,.223f},white);
        }
        f=old;
    }
    void planter(float x,float y,float z,int k){
        box({x,y+.196f,z},{.788f,.392f,.789f},shell,.047f);
        box({x,y+.397f,z},{.708f,.023f,.708f},0x42796a,.021f);
        cyl({x,y+.398f,z},{x,y+1.343f,z},.07f,0x805846,12);
        orb({x,y+1.594f,z},{.513f,.659f+.18f*k,.537f},k?0x4ba778:0x81c676,16);
        orb({x+.228f,y+1.359f,z+.095f},{.333f,.479f,.33f},k?0x62b879:0x97d575,16);
    }
    void parapet(float x0,float x1,float y,float z){
        box({(x0+x1)/2,y+.128f,z},{x1-x0,.256f,.149f},ivory,.014f);
        for(int i=0;i<6;i++){float x=x0+.062f+(x1-x0-.124f)*i/5;
            cyl({x,y+.233f,z},{x,y+.86f,z},.032f,teal,12);}
        for(float u:{.491f,.851f})cyl({x0,y+u,z},{x1,y+u,z},.039f,teal,12);
    }
    void access(float lift){
        // Sectioned masonry and indented floor edges show where the perimeter was cut.
        box({0,lane*.5f,5.336f},{4.72f,lane,5.952f},concrete,.021f);
        box({5.336f,lane*.5f,0},{5.952f,lane,4.72f},concrete,.021f);
        for(int i=0;i<2;i++){
            Frame old=f;if(i)f={{},Z,Y,X};
            for(float y:{.211f,.667f})box({0,y,5.344f},{4.734f,.048f,5.941f},ivory);
            box({0,.801f,5.344f},{4.72f,.039f,5.924f},asphalt);
            for(int j:{-1,1}){
                box({1.945f*j,.909f,5.354f},{.819f,.178f,5.896f},ivory,.013f);
                box({1.376f*j,.82f,5.316f},{.059f,.007f,5.816f},ivory);
            }
            f=old;
        }
        // Garage walls and open roof garden.
        f.p={-.284f,0,-.284f};
        box({-2.267f,1.986f,1.919f},{.196f,3.972f,8.068f},sage,.012f);
        box({3.241f,2.085f,-2.268f},{10.704f,4.17f,.187f},sage,.012f);
        box({-2.256f,4.017f,1.915f},{.238f,.126f,8.106f},ivory,.012f);
        box({3.23f,4.101f,-2.254f},{10.74f,.175f,.225f},ivory);
        box({-2.247f,1.981f,-2.247f},{.335f,3.962f,.335f},sage);
        for(int k=0;k<5;k++){
            float z=-1.61f+1.579f*k;
            box({-2.158f,2.66f,z},{.051f,1.335f,1.358f},shell);
            box({-2.124f,2.66f,z},{.032f,1.182f,1.193f},aqua);
            box({-2.096f,2.66f,z},{.051f,1.182f,.05f},shell);
            box({-2.096f,2.885f,z},{.051f,.048f,1.218f},shell);
        }
        for(int j=0;j<3;j++){
            float x=-1.6f+1.357f*j;
            box({x,2.675f,-2.161f},{1.101f,1.284f,.07f},ivory);
            for(int i=0;i<7;i++)box({x,2.249f+i*.14f,-2.107f},{.937f,.061f,.044f},teal);
        }
        f={};
        for(float z:{2.676f,4.997f})
             box({-2.434f,1.193f,z},{.105f,.396f,.323f},yellow);
        // Tiled service bay. Two pipes fold into the open cross section.
        for(int i=0;i<2;i++){
            float y=3.223f+i*.251f;
            cyl({2.42f,y,-1.967f},{8.313f,y,-1.967f},.068f,i?yellow:teal,16);
            for(int j=0;j<5;j++)cyl({3+j*1.254f,y,-1.967f},{3.079f+j*1.254f,y,-1.967f},.088f,ivory,16);
        }
        box({5.342f,deck-.189f,0},{5.963f,.368f,4.724f},ivory,.014f);
        box({5.342f,deck-.114f,0},{5.992f,.113f,4.755f},aqua);
        box({5.342f,deck-.022f,0},{5.963f,.048f,3.093f},asphalt);
        for(int j:{-1,1}){
            box({5.344f,deck+.006f,1.353f*j},{5.899f,.006f,.063f},shell);
            for(int i=0;i<2;i++){
                float x=i?8.06f:2.618f;
                box({x,2.38f,2.018f*j},{.403f,3.085f,.403f},aqua,.022f);
                box({x,1.344f,2.018f*j},{.409f,.717f,.407f},teal);
                box({x,1.726f,2.018f*j},{.415f,.103f,.415f},yellow);
            }
        }
        for(int i=0;i<3;i++){
            box({4.337f+i*1.517f,deck-.439f,0},{.201f,.159f,4.629f},sage);
            box({4.337f+i*1.517f,deck-.527f,.131f},{.155f,.035f,2.359f},Ink(light,-1));
        }
        car({5.824f,lane,.194f},0,0,0x58bcbc,true);
        parapet(2.373f,8.323f,deck,-2.227f);
        planter(5.76f,deck,-1.757f,0);
        planter(7.286f,deck,-1.757f,1);
        planter(-1.873f,.991f,6.465f,1);
        planter(-1.873f,.991f,7.716f,0);
        // Moulded directional arrows in the road surface.
        for(int i=0;i<2;i++){
           Frame old=f;f=yaw(i?V{6.442f,deck+.007f,0}:V{0,lane+.004f,6.084f},i?0:PI*.5f);
           box({-.19f,0,0},{1.147f,.009f,.142f},ivory);
           for(int j:{-1,1})beam({.069f,0,.412f*j},{.501f,0,0},.131f,.009f,ivory,Y);
           f=old;
        }
        box({3.128f,deck+.55f,-1.599f},{.536f,1.105f,.516f},yellow,.062f);
        box({3.128f,deck+1.145f,-1.599f},{.522f,.203f,.508f},dark,.051f);
        V pivot={3.392f,deck+.916f,-1.584f};
        cyl(pivot-X*.079f,pivot+X*.207f,.185f,dark);
        Frame old=f;f=tilt(pivot+X*.097f,-lift*1.383f);
        box({0,0,1.446f},{.112f,.191f,3.162f},ivory,.029f);
        for(int i=0;i<6;i++)box({0,0,.381f+i*.466f},{.118f,.195f,.242f},red,.007f);
        f=old;cyl(pivot+X*.204f,pivot+X*.232f,.129f,yellow,20);
        // A lens built into the barrier motor follows its hinge.
        for(int k:{-1,1}){
            V q={3.115f+k*.094f,deck+1.143f,-1.336f};
            cyl(q,q+Z*.019f,.067f,Ink((lift>.955f)==(k==1)?(k==1?0x6eff93:0xfe5037):0x456164,-1),20);
        }
        // Upstand at the exposed edge, low enough to keep the wheels in view.
        for(int k=0;k<9;k++){
            box({2.726f+k*.659f,deck+.086f,2.137f},{.641f,.172f,.313f},k%2?teal:ivory,.011f);
            box({2.137f,.998f,2.726f+k*.659f},{.313f,.113f,.641f},k%2?teal:ivory,.011f);
        }
    }
    void construct(float t){
        float drive=smooth(t,-2,39),u=ease(t,37,95),angle=(1-ease(t,46,94))*PI*.5f;
        float boom=ease(t,82,108)-ease(t,130,148),out=smooth(t,103,148);
        float y=lane+(deck-lane)*u;
        access(boom);turntable(y,angle);
        float z=(1-drive)*6.14f,x=out*6.311f;
        // Two wheelbase samples take up the shallow turntable lip.
        auto tyreY=[](float u){return .039f*(1-smooth(fabsf(u),1.574f,2.223f));};
        float front=tyreY(x-z+1.143f),rear=tyreY(x-z-1.143f);
        car({x,y+(front+rear)*.5f,z},angle,6.14f-z+x,red,false,atanf((front-rear)/2.286f));
    }
};

void picture(int w,int h,float t,unsigned char* out){
    Garage scene;
    scene.construct(t);
    const int ss=3,sw=w*ss,sh=h*ss;
    V target={1.426f,2.065f+smooth(t,15,107)*.175f,1.426f},lightDir=unit({.44f,1.f,.117f});
    Lens eye(target,{1,1,1},sw,sh,20.78f-.32f*t/143);
    Target img(eye);img.draw(scene);
    int sm=w>800?2176:1360;
    Target sun(Lens({2.346f,2.044f,2.346f},lightDir,sm,sm,17.65f),true);
    sun.draw<true>(scene);
    Contact contact(eye,1.573f); Bank soft(sun);
    V halfVector=unit(lightDir+eye.dir);
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
       V pixel={};
       for(int sy=y*ss;sy<y*ss+ss;sy++)for(int sx=x*ss;sx<x*ss+ss;sx++){
          int i=sy*sw+sx;float z=img.d[i];bool ground=z==emptyZ;
          V n=ground?Y:img.norm[i],p=eye.at(sx+.5f,sy+.5f,ground?0:z);
          if(ground){p=p-eye.dir*(p.y/eye.dir.y);z=dot(p-eye.center,eye.dir);}
          V color=ground?V{244,241,225}:rgb(img.col[i].c);
          if(dot(n,eye.dir)<0)n=-n;
          float ndl=dot(n,lightDir);
          float shade=ndl>0?soft.occluded(p,n,.059f,.008f):1;
          if(ground){
              float d1=max(fabsf(p.x)-half,max(-p.z-half,p.z-8.31f)),d2=max(fabsf(p.z)-half,max(-p.x-half,p.x-8.31f));
              float ao=sat(1-min(d1,d2)/1.08f);
              color=mix(color,V{138,157,160},.384f*ao*ao+.602f*shade);
          }else if(img.col[i].gloss>=0){
              float ao=contact.amount(img,sx,sy,z,n,1.5f);
              V bounce=V{.674f,.744f,.792f}+V{.077f,.043f,.021f}*n.y;
              float lit=(1-shade)*max(ndl,0.f);
              V key=V{.405f,.365f,.283f}*lit;
              float gloss=img.col[i].gloss*(.235f+lit);
              float hot=powf(max(0.f,dot(n,halfVector)),27.f);
              color=(color*(bounce+key)+V{164,148,119}*(hot*gloss)+V{21,25,28}*(gloss*(1-dot(n,eye.dir)))+V{64,84,105}*sat((img.col[i].gloss-.5f)*6.f)*sat((n.y+.015f)*.56f))*(1-ao*.865f);
          }
          pixel=pixel+color;
       }
       writePixel(out+3*(y*w+x),pixel/float(ss*ss));
    }
}
int main(int argc,char**argv){return movie(argc,argv,picture);}
