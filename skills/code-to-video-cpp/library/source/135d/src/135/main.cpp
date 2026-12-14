#include "studio.hpp"
// Each compartment owns a moving aperture. The contents keep their own clocks,
// responding to available room instead of inheriting a blanket scale transform.
struct Box{float x,y,w,h;V point(float u=0,float v=0,float z=0)const{return {x+u,y+v,z};}};
struct Journey: Studio {
    float frame,arrival,shift,resume,roll;
    Box rail,weather,timepiece,bag,map;
    const V navy=rgb(0x172849),ice=rgb(0xfffdf4),red=rgb(0xfc4932),sun=rgb(0xffb714);
    Journey(int w,int h,float f):Studio(w,h),frame(f){
        dx=-.24f;dy=.45f;
        arrival=quint(14,84,f)+.035f*bell((f-83)/6)-.012f*bell((f-94)/6);
        shift=quint(26,96,f)+.055f*bell((f-95)/6);
        resume=ease(86,125,f);
        roll=quint(2,106,f);
        float gap=16,L=-420,R=420,T=220,B=-220;
        float a=211+266*arrival,b=231-67*shift;
        float height=198+54*shift-30*resume;
        float luggage=341-154*shift+64*resume;
        float row=T-height*.5f,bottom=(T-height-gap+B)*.5f;
        rail={L+a*.5f,row,a,height};
        timepiece={L+a+gap+b*.5f,row,b,height};
        float c=R-L-a-b-2*gap;
        weather={R-c*.5f,row,c,height};
        bag={L+.5f*luggage,bottom,luggage,440-height-gap};
        float rw=R-L-luggage-gap;
        map={R-.5f*rw,bottom,rw,440-height-gap};
    }
    Placement at(V p,M r={}){return {r,p};}
    void pill(V p,V half,float rad,float bevel,V col,int id=9,M r={}){
        slab(at(p,r),half,rad,bevel,col,id,9);
    }
    void ball(V p,V rad,V col,int id=9){
        oval(at(p),rad,col,id,40,21);
    }
    void disc(V p,float r,float thickness,V col,int id=9){
        slab(at(p),{r,r,thickness},r,min(r*.29f,thickness*.84f),col,id,19);
    }
    void tray(Box t,V col,int id){
        slab(at(t.point(0,0,-8)),{t.w*.5f,t.h*.5f,9},27,8,col,id,21);
    }
    void start(Box t){mask(t.x,t.y,t.w*.5f-3,t.h*.5f-3,24);}
    void cloud(V p,float k,V col){
        pill(p,V(64,17,14)*k,17*k,14*k,col);
        ball(p+V(-29,13,0)*k,V(24,21,14)*k,col);
        ball(p+V(4,20,0)*k,V(32,31,19)*k,col);
        ball(p+V(38,8,0)*k,V(19,19,12)*k,col);
    }
    void sky(){
        auto t=weather;start(t);
        float k=min(1.f,t.w/249);
        V p=t.point(47*k-48*arrival,15+28*shift+3*sinf(.044f*frame),21);
        ball(p,{44*k,44*k,17*k},sun);
        for(int i=0;i<12;i++){
            float a=TAU*i/12+.009f*frame;
            V n(cosf(a),sinf(a));
            line(p+n*(56*k),p+n*(66*k),4*k,sun,9);
        }
        cloud(t.point(-34*k+35*arrival,-22-11*shift+5*sinf(frame*.058f),45),k*1.17f,ice);
        cloud(t.point(96+160*shift,-36,29),.39f,ice);
    }
    void clock(){
        auto t=timepiece;start(t);
        float r=min(t.w,t.h)*.384f;
        V c=t.point(0,0,11);
        disc(c,r+3,9,navy);disc(c+Z*9,r-4,3,ice);
        for(int j=0;j<12;j++){
            float a=TAU*j/12;
            V d(cosf(a),sinf(a));
            line(c+Z*12+d*(r*(j%3==0?.69f:.78f)),c+Z*12+d*(r*.84f),1.9f,navy);
        }
        auto hand=[&](float turns,float z,float length,float width,V color){
            float a=.5f*PI-TAU*turns;
            V d(cosf(a),sinf(a));
            line(c+Z*z-d*(width*1.4f),c+Z*z+d*(r*length),width,color);
        };
        hand(.82f+.047f*roll,16,.44f,4.8f,navy);
        hand(.61f+.559f*roll,20,.64f,3.5f,navy);
        hand(.20f+frame/1440+1*roll,24,.775f,1.75f,red);
        ball(c+Z*25,V(5,5,3),red);
    }
    void luggage(){
        auto t=bag;start(t);
        float k=min(t.h/201,t.w/224);
        float x=3*sinf(frame*.053f),y=-9+3*sinf(frame*.041f);
        M r=rz(-.095f+.18f*shift-.092f*resume)*ry(.29f*cosf(frame*.045f))*rx(.1f);
        Placement b=at(t.point(x,y,33),r);
        auto part=[&](V p,V rad,float corner,float bevel,V col){slab(b.at(p*k),rad*k,corner*k,bevel*k,col,11,11);};
        float lift=12*ease(37,65,frame)-11*ease(91,111,frame);
        for(float d:{-1.f,1.f}){
            part({19*d,54+lift*.5f,0},{4,14+lift*.5f,4},4,2,navy);
            part({52*d,-52,0},{9,6,10},5,3,navy);
        }
        part({0,67+lift,0},{24,5,6},5,4,navy);
        part({0,0,0},{78,51,24},17,11,rgb(0xffa635));
        part({0,0,15},{78,51,10},17,8,rgb(0xffbe40));
        for(float d:{-1.f,1.f}){
            part({46*d,0,0},{7,52,27},6,5,rgb(0x864636));
            part({46*d,19,28},{9,8,3},3,2,rgb(0xffe095));
            part({46*d,19,31},{5,4,1.3f},2,1,rgb(0x864636));
        }
        auto stick=[&](V p,V rad,float corner,float angle,V col){slab(b.at(p*k,rz(angle)),rad*k,corner*k,k,col,11,10);};
        stick({14,-12,26},{17,16,1.5f},16,0,ice);
        stick({14,-12,28},{13,12,1.5f},12,0,rgb(0x098f90));
        stick({-20,16,26},{16,10,1.5f},3,-.3f,ice);
        stick({-20,16,28},{12,6,1.5f},1,-.3f,red);
    }
    V route(float u){
        auto t=map;
        float y=.18f*sinf(TAU*(u*1.3f-.20f))+.068f*sinf(4*PI*u)+.21f*(u-.5f)-.13f*ease(.77f,1.f,u)+.029f*bell((u-.37f)/.19f);
        return t.point((u-.5f)*(t.w-98),y*t.h-1,16);
    }
    void itinerary(){
        auto t=map;start(t);
        // Embossed streets and a river are built into the base under the raised route.
        Placement g=at(t.point(12-31*shift,0,2),rz(.34f));
        for(int i=-5;i<=5;i++)line(g({i*73.f,-290,0}),g({i*73.f,290,0}),2.75f,rgb(0xc2e6c9));
        for(int i=-4;i<=4;i++)line(g({-450,i*58.f,0}),g({450,i*58.f,0}),2.75f,rgb(0xc2e6c9));
        pipe(69,20,8,[&](float u){return t.point(t.w*(.11f+.075f*sinf(TAU*u+.9f)),(u-.5f)*t.h*1.25f,1);},
             [](float){return 13.f;},rgb(0x70c9e3));
        pipe(96,16,8,[&](float u){return route(u);},[](float){return 7.f;},ice);
        float stop=.07f+.93f*quint(6,109,frame);
        pipe(96,16,8,[&](float u){return route(u*stop)+Z*3;},[](float){return 5.2f;},navy);
        for(int i=0;i<5;i++){
            V p=route(i/4.f)+Z*6;
            disc(p,10,3,navy);disc(p+Z*3,5.4f,1.7f,ice);
        }
        V p=route(stop)+Z*8;
        float bounce=6*bell((frame-110)/4)-2*bell((frame-116)/4);
        float swing=.15f*cosf(frame*.115f)*sinf(PI*roll);
        Placement marker=at(p+Y*(3+bounce),rz(swing));
        // Revolve a pear profile, then set an enamel bullseye into its widest section.
        skin(52,32,10,[&](float u,float v){
            float a=u*TAU,r=19*powf(max(0.f,sinf(v*PI)),.70f)*(.71f+.61f*v);
            return marker({r*cosf(a),v*53,r*sinf(a)});
        },[&](float,float,V){return red;});
        disc(marker({0,32,18}),8.4f,2,ice);
    }
    void Alpine(){
        auto t=rail;start(t);
        const float base=t.y-.5f*t.h, left=t.x-.5f*t.w;
        auto peak=[&](V p,float r,float h,V color){
            skin(136,89,12,[&](float u,float v){
                float a=TAU*u,b=powf(max(0.f,1-v),.76f);
                return p+V(cosf(a)*b*r,h*v,sinf(a)*b*13);
            },[&](float u,float v,V){
                float snow=.78f+.051f*sinf(6*u*TAU)+.03f*sinf(11*u*TAU);
                return mix(color,ice,ease(snow-.018f,snow+.019f,v));
            });
        };
        float scroll=arrival*49;
        peak({left+140-scroll,base+14,8},124,t.h*.79f,rgb(0x448e86));
        peak({left+268-scroll,base+12,6},134,t.h*.67f,rgb(0x69999d));
        peak({left+413-scroll,base+13,8},134,t.h*.82f,rgb(0x388580));
        peak({left+620-scroll,base+13,10},119,t.h*.59f,rgb(0x54958a));
        cloud({left+51+12*sinf(frame*.043f),t.y+t.h*.287f,24},.455f,ice);
        cloud({left+320-scroll,t.y+t.h*.301f,24},.37f,ice);
        pill({t.x,base+7,23},{t.w*.5f+20,42,8},10,5,rgb(0x39a278),12);
        for(int j=0;j<7;j++){
            float x0=left+59+87*j-134*roll;
            float tall=24+17*(.5f+.5f*sinf(j*35.f));
            pill({x0,base+57,28},{3,17,3},2,2,rgb(0x805b4a),12);
            ball({x0,base+64+tall*.4f,30},{13,tall,10},rgb(0x176d60),12);
        }
        float railY=base+28;
        for(int j=0;j<22;j++)pill({left+16+j*24.f,railY-2,39},{6,9,3},2,1.8f,navy);
        pill({t.x,railY+5,45},{t.w*.5f+3,4,6},2,2,rgb(0x294567));
        float nose=left+43+roll*394-2*bell((frame-104)/4);
        for(int i=0;i<3;i++){
            V c(nose-64-i*134,railY+48+.43f*sinf(frame*.54f+i*2),54);
            if(c.x+75<left)continue;
            auto block=[&](V offset,V r,float corner,float edge,V color){
                pill(c+offset,r,corner,edge,color,13);
            };
            if(i<2)block({-67,-6,0},{7,17,9},5,3,navy);
            for(float j:{-1.f,1.f}){
                V p=c+V(40*j,-28,8);
                disc(p,11,7,navy);
                disc(p+Z*7,5,1.7f,rgb(0x9ca9bd));
            }
            block({0,0,0},{64,30,17},i==0?18:11,9,red);
            block({-2,3,15},{61,18,3},10,2.8f,ice);
            for(int j=0;j<(i==0?4:5);j++){
                float x=-48+24*j;
                block({x,5,18},{9,11,2.3f},4,2,navy);
                block({x-1,9,20},{6,2.9f,1},2,1,rgb(0x6394ab));
            }
            block({0,-22,16},{54,2,2},2,2,rgb(0xffba65));
            if(i==0){
                block({49,4,18},{12,14,3},6,2.5f,navy);
                block({50,9,21},{8,3,1.5f},3,1,rgb(0x6394ab));
                ball(c+V(55,-16,16),V(4.5f,4.5f,4),rgb(0xffef9f));
                block({-17,32,0},{18,3,7},3,2,rgb(0x294567));
                V r=c+V(-17,34,0);
                line(r,r+V(-12,10),2,navy);
                line(r+V(-12,10),r+V(1,20),2,navy);
                line(r+V(-11,20),r+V(13,20),2,navy);
            }
        }
    }
    void expose(){
        tray(rail,rgb(0x97d9ee),1);tray(timepiece,rgb(0xffd35e),2);tray(weather,rgb(0xb9acfa),3);
        tray(bag,rgb(0xf66548),4);tray(map,rgb(0x99d9b9),5);
        sky();clock();luggage();itinerary();Alpine();
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            int i=y*w+x;Hit s=hit[i];V p=pixel(x,y,s.z);
            if(!s.id){
                V c=rgb(0xf7f5ef)+V(4)*p.y/288.f;
                for(Box t:{rail,timepiece,weather,bag,map}){
                    float a=max(0.f,fabsf(p.x-t.x-2)-t.w*.5f+27),b=max(0.f,fabsf(p.y-t.y+7)-t.h*.5f+27);
                    float d=sqrtf(a*a+b*b)-27;
                    c=c*(V(1)-V(.181f,.181f,.157f)*ease(18,-7,d));
                }
                img[i]=c;continue;
            }
            V n=norm(s.n);if(n.z<0)n=-n;
            float key=dot(n,norm({-.45f,.68f,.71f}));
            float gloss=powf(sat(dot(n,norm({-.38f,.54f,.77f}))),17);
            float sh=shadowAt(p,.31f,2.35f),ao=ambient(x,y,n,p.z,24);
            V c=s.c;
            if(s.id<=5)c=c+V(9,9,6)*(p.y-(s.id<=3?rail.y:bag.y))*.009f;
            c=c*(.81f+.256f*key+.047f*n.z);
            c+=V(15,18,23)*sq(1-n.z)+V(21,20,21)*gloss;
            c=c*(V(1)-V(.19f,.19f,.123f)*sh)*(V(1)-V(.78f,.75f,.58f)*ao);
            img[i]=c;
        }
    }
};
int main(int argc,char** argv){
    if(argc!=6)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),n=atoi(argv[5]);
    for(int i=f;i<f+n;i++){
        int aa=2;
        bool moving=i>26&&i<80;
        Journey j(w*aa,h*aa,i-(moving?.11f:0.f));
        j.expose();
        if(moving){
            Journey k(w*aa,h*aa,i+.11f);
            k.expose();
            for(size_t q=0;q<k.img.size();q++)j.img[q]=mix(j.img[q],k.img[q],.5f);
        }
        j.write(aa,1.05f);
    }
}
