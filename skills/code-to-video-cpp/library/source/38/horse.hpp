#pragma once
namespace cavalry{
constexpr V sand=rgb(0xf5c574),deep=rgb(0xac6c39),sun=rgb(0xffe8ad),chest=rgb(0xe1a24a);
struct Cavalier {
    Stage& s; float f; bool hat=true;
    void oval(V p,V r,float angle=0,V c=sand,Material m=SAND){
        s.egg(p,r,c,m,18,11,pose({},0,0,angle));
    }
    void strand(V a,V b,V c,V d,float r,float r2,V tint=sand,int res=12,Material m=SAND){
        s.tube(res,8,m,tint,[&](float u){return cubic(a,b,c,d,u);},[&](float u){return mix(r,r2,u);});
    }
    void leg(int front,float side){
        bool fore=front>0,lead=side>0;
        V hip(front*40,74,side*13);
        float up=f*(fore?1:0);
        V elbow,ankle,fetlock,toe;
        if(fore&&lead){
            elbow={48,59,17};ankle={76+6*up,69+13*up,19};fetlock={91+17*up,51+25*up,20};toe={99+16*up,48+23*up,20};
        }else if(fore){
            elbow={32,51,-12};ankle={44,35,-13};fetlock={45,11,-13};toe={51,4,-13};
        }else if(lead){
            elbow={-30,48,16};ankle={-54,34,16};fetlock={-57,10,16};toe={-51,4,16};
        }else{
            elbow={-57,52,-13};ankle={-81,44,-13};fetlock={-96,23+f*5,-13};toe={-93,15+f*4,-13};
        }
        float bulk=fore?13:18;
        oval(hip+Y*3,{bulk,fore?23.f:22.f,11},fore?.15f:-.17f,lead?sand:chest);
        auto link=[&](V p,V q,float a,float b,float curve){
            s.tube(9,10,SAND,lead?sand:chest,[&](float t){return mix(p,q,t)+X*(curve*sn(pi*t));},[&](float t){return a+(b-a)*smooth(t)+1.3f*sn(pi*t);});
        };
        link(hip,elbow,bulk*.69f,fore?6:8,2);
        link(elbow,ankle,fore?6:8,4,fore?1.6f:2.8f);
        oval(ankle,{5.4f,5,4.5f});
        link(ankle,fetlock,3.4f,3.15f,-.4f);
        oval(fetlock,{4.4f,5,4});
        link(fetlock,toe,3,4,0);
        oval(toe,{6.6f,4.3f,5.1f},lead&&fore?-.44f:.0f,deep);
        for(int i=0;i<3;i++)strand(fetlock+V(-1,4,i-1.f),fetlock-X*3,fetlock-V(5,0),fetlock-V(8+f*5,3+i),1.2f,.4f,chest,6);
    }
    void body(){
        s.grid(34,42,SAND,[&](float u,float v){
            float a=tau*u,x=-65+126*v,R=powf(pos(sn(pi*v)),.48f);
            float y=77+5*sq(2*v-1),r=R*(20+10*g(v,.77f,.18f)+10*g(v,.17f,.24f));
            return Point(V(x,y+sn(a)*r,cs(a)*(r*.79f)),mix(chest,sand,S(-.67f,.8f,sn(a))),x,a*20);
        },true);
        for(int i:{-1,1})for(float side:{-1.f,1.f})leg(i,side);
        for(int j=0;j<14;j++){
            float p=float(j)/13,l=7*sn(j*12.75f);
            V a(-52,92,-8+17*p);
            strand(a,{-91,107+l+f*8,7*p},{-86,53+p*49,-6+21*p},{-124+l+p*12,65+23*p+f*22+8*sn(p*14),10*p},4.3f,.29f,j%3==0?chest:sand,19);
        }
        // The underside of the neck is tucked behind the jaw.
        s.grid(26,24,SAND,[&](float u,float v){
            V p=cubic(V(35,81),{57,102},{48,135},{79,132},v);
            V t=unit(cubic(V(35,81),{57,102},{48,135},{79,132},v+.01f)-p);
            float a=u*tau,r=24-11*v;
            return Point(p+(cross(t,Z)*sn(a)+Z*(.8f*cs(a)))*r,sand,u*130,75*v);
        },true);
        for(int i=0;i<12;i++){
            float u=i/11.f;V p=cubic(V(26,89),{30,128},{54,155},{82,142},u);
            strand(p,p+V(-8,9+9*f,4),p+V(-14,8*f,9),p+V(-23-8*f,-11+8*f+5*sn(u*14),12),5.3f,.38f,i%2?chest:sand,11);
        }
        Local rot(s,pose({71,130},0,0,.19f*f));
        oval({6,0},{17,13,13},-.31f);
        s.tube(21,16,SAND,sand,[&](float u){return cubic(V(6,3),{24,1},{24,-13},{34,-20},u);},[](float u){return 11-5*u+3*sq(u);});
        oval({33,-20},{10,8,9},-.47f);
        for(float d:{-1.f,1.f}){
            oval({36,-19,7*d},{3,1.7f,2},.22f,deep);
            strand({4,6,6*d},{5,12,7*d},{3,19,8*d},{1,25,8*d},4,.3f);
            oval({14,1,11*d},{3.5f,2.6f,2},.26f,deep*.49f);
            oval({15,2,12*d},{1,1,1},0,sun);
            strand({2,12,8*d},{8,4,13*d},{8,-4,14*d},{29,-18,10*d},1.7f,1.3f,chest);
            strand({29,-7,5*d},{26,-10,12*d},{23,-20,10*d},{21,-24,3*d},1.44f,1.48f,deep);
            strand({33,-24,6*d},{36,-24,5*d},{38,-23,8*d},{41,-19,5*d},1.2f,.3f,deep);
        }
    }
    void plume(){
            oval({3,65},{18,3,16},-.05f,chest,CREAM);
            oval({3,68},{12,9,12},0,sun,CREAM);
            for(int j=0;j<4;j++)strand({1,73,2},{-6,92+j*2.f,5},{-33,88.f+j*3,5},{-38.f-j*4,72.f+j*2+8*f,1},3.7f,.2f,j%2?chest:sun,15,CREAM);
    }
    void rider(){
        oval({-3,99},{33,7,24},-.05f,chest);
        for(float d:{-1.f,1.f}){
            V a(-3,106,d*11),knee(16,89,d*23),heel(6,62,d*25);
            strand(a,{9,108,d*18},{18,94,d*19},knee,10,7,chest);
            oval(knee,{7,8,6});
            strand(knee,knee-X*3,heel+Y*9,heel,6.8f,4.8f,sand);
            oval(heel+X*5,{9,4.6f,4.6f},.17f);
        }
        Local back(s,pose({-4,107},0,0,-.12f-.13f*f));
        s.grid(24,19,SAND,[&](float u,float v){
            float t=u*tau,r=13+5*sn(pi*v)+4*v;
            return Point(V(-1,38*v,0)+course(t)*V(.74f*r,0,r),sand,u*93,v*38);
        },true);
        oval({0,37},{14,8,16});
        oval({2,47},{8,11,8});
        oval({5,57},{10.7f,13,10});
        oval({14,55},{3.8f,3,4},.4f);
        oval({9,48},{6.7f,6,8},0,chest);
        oval({5,55,9},{2.3f,3.7f,1.8f},.15f,chest);
        strand({9,62,9},{13,62,7},{14,62,6},{16,60,5},1.1f,.5f,deep,7);
        strand({11,51,7},{13,51,6},{14,51,4},{16,52,1},.74f,.4f,deep,7);
        if(hat)strand({0,65,10},{-1,57,12},{-1,53,12},{4,50,9},3.1f,2.2f,deep);
        oval({12,59,7},{3.2f,1.51f,1.9f},-.1f,deep*.52f);
        if(hat)plume();
        else for(int i=0;i<7;i++)
            oval({-4+i*2.6f,65+2*sn(i*.51f),4},{5,5,6.7f},.35f,chest);
        for(int i=0;i<8;i++){
            float a=i/7.f;
            strand({-9,39,5},{-42,39+7*f,6},{-59,5+41*a,4},{-97+a*32,6+46*a+14*f+7*sn(i*2.3f),0},4.1f,.43f,i%2?sand:chest,15);
        }
        V hand(40,22,-6);
        strand({0,33,-12},{17,12,-21},{20,20,-22},hand,7.7f,4.3f);
        oval(hand,{6,5,6});
        V bit=pose({-4,107},0,0,-.12f-.13f*f).inverse(pose({71,130},0,0,.19f*f)({28,-19,-7}));
        strand(hand,{40,2,-17},{66,-13,-13},bit,1.9f,1.22f,chest,22);
        strand({-6,34,12},{-7,16,20},{8,17,23},{16,21,24},6.8f,4.4f);
        V p(0,20,23);
        oval(p,{22,22,5},0,chest);
        oval(p+Z*5,{7,7,4},0,sun);
        for(int i=0;i<13;i++){
            V v=polar(tau*i/13);oval(p+v*17+Z*3,{2,2,2},0,sun);
            s.stick(p+v*6+Z*4,p+v*13+Z*4,1.1f,sand,SAND,6);
        }
    }
    void make(){body();rider();}
};
}
