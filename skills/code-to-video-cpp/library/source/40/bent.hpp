#pragma once
namespace cafe {
constexpr V brown=rgb(0x843921),ash=rgb(0xe68b45),gold=rgb(0xf4b75b),lemon=rgb(0xf1d096),brass=rgb(0xac6626),chili=rgb(0xe72e26),ink=rgb(0x222035),chalk=rgb(0xf5dfbe),blue=rgb(0x214455),sage=rgb(0x469b83),wine=rgb(0x8c1929);
struct Chair{
    Stage& s;float t,f,x,y,takeup,lean,press,tilt,twist,pull,go,turn;
    Chair(Stage& s):s(s),t(s.t),f(t/143){
        x=-216;y=0;
        takeup=window(4,36,36,57,t);go=S(116,142,t);
        press=0;tilt=0;twist=0;
        pull=window(5,31,39,57,t);
        for(auto [start,end,length,height]:std::initializer_list<std::array<float,4>>{{41,66,197,67},{70,90,135,44},{95,111,78,24}}){
            float u=lin(start,end,t),k=length/197;
            x+=u*length;
            y+=4*u*(1-u)*height;
            float squish=window(end-1,end+1,end+1,end+7,t);
            press+=k*squish*.15f;tilt+=.151f*sn(u*tau)*sqrtf(k);
            twist+=sn(u*pi)*.16f*k;
            pull+=window(start-5,start+1,start+2,end+4,t)*k*.77f;
        }
        press+=takeup*.103f*window(17,36,37,45,t);
        lean=46*takeup+20*pull+11*sn(.37f*pos(t-110))*expf(-.074f*pos(t-110));
        turn=.39f+twist+.12f*S(0,110,t);
    }
    V warp(V p){
        float bend=S(5,182,p.y);
        float a=p.y;
        p.x+=bend*lean-.11f*press*a+1.21f*lean*sn(pi*bend)*sn(pi*bend)*.14f;
        p.y-=press*a*(1-.47f*S(100,270,a));
        p.z+=1.1f*press*sn(.02f*a)*p.z;
        return V(x,y,0)+yaw(roll(p,tilt),turn);
    }
    template<typename F>void loop(int n,F path,float thick,V col,V center,bool fill=true,V normal=Z){
        s.tube(n,13,WOOD,col,[&](float u){return warp(path(u));},thick,normal);
        if(s.control&&fill)s.grid(n,9,WOOD,[&](float u,float v){
            V q=mix(center,path(u),v);
            return Point(warp(q),col,q.x+.9f*q.z,q.y);
        });
    }
    void make(){
        for(float d:{-1.f,1.f})for(float e:{-1.f,1.f}){
            V foot(e*70,5,d*64);
            auto leg=[&](float u){return cubic(foot,foot+V(e*14,49,d*6),{49*e,88,d*47},{57*e,139,d*55},u);};
            s.tube(31,15,WOOD,ash,[&](float u){return warp(leg(u));},[](float u){return 7.3f+2.2f*u+1.6f*sn(u*pi);});
            s.egg(warp(foot),{9,6,9},brass,METAL,15,9);
            auto toe=[&](float u){
                float a=u*tau-.35f;
                return V(e*(51+19*cs(a)+4*sn(a)),35+23*sn(a),d*(56+4*cs(a)));
            };
            loop(42,toe,4.7f,brown,{51*e,35,56*d});
        }
        // Layer the pierced rails under a tightly woven cane seat.
        for(int j=0;j<4;j++){
            float h=j==0?79:116+j*7,R=j==0?83:88;
            loop(79,[&](float u){return V(0,h)+course(tau*u)*R;},j?6:4.7f,j%2?ash:brown,{0,h},false,Y);
        }
        s.grid(96,23,CLOTH,[&](float u,float v){
            V p=course(u*tau)*(v*86)+Y*(137.6f-5*cs(v*pi*.47f));
            return Point(warp(p),lemon,p.x,p.z);
        },true);
        for(float d:{-1.f,1.f}){
            // The back hoop joins both rear runners. The control infills the loops.
            loop(41,[&](float u){return cubic(V(-59,135,d*58),{-65,192,d*85},{-84,237,d*88},{-87,269,d*79},u);},8.2f,ash,{},false);
            s.egg(warp({-87,269,79*d}),{10,10,10},brass,METAL,14,9);
            auto arm=[&](float u){
                float a=tau*u;
                return V(7+62*cs(a)+5*sn(a),181+35*sn(a)-4*cs(a),d*(76+7*sn(a)));
            };
            loop(72,arm,6.7f,ash,{7,181,d*76});
            loop(42,[&](float u){return V(14+30*cs(tau*u),180+21*sn(tau*u)+4*cs(tau*u),d*77);},4.4f,brown,{14,180,d*77});
            loop(35,[&](float u){return cubic(V(-76,198,d*76),{-52,241,d*97},{47,204,d*71},{74,206,d*77},u);},6.9f,ash,{},false);
            s.tube(17,10,WOOD,brown,[&](float u){return warp(cubic(V(56,134,d*57),{85,164,d*62},{57,197,d*65},{76,206,d*77},u));},5.9f);
            V ring(105,201,d*78);
            float wound=window(4,35,102,119,t);
            auto tip=[&](float u){
                float a=(.61f+1.36f*wound)*pi*u;
                return ring+V(-22*cs(a)-9*S(.58f,1,u)*(1-wound),5-12*u,d*(22*sn(a)));
            };
            s.stick(warp({73,206,d*77}),warp(tip(0)),6.1f,ash,WOOD,11);
            loop(46,tip,5.9f,ash,ring,false,Y);
            s.egg(warp(tip(1)),{7,7,7},brass,METAL,14,9);
            for(int i=0;i<5;i++)s.egg(warp(arm(i*.21f))+yaw(Z*6*d,turn),{3,3,3},gold,METAL,12,8);
        }
        auto back=[](float u){
            float a=tau*u;
            return V(-82-17*sn(a),254+85*sn(a),81*cs(a));
        };
        loop(96,back,9,ash,{-82,254},true,X);
        loop(78,[&](float u){
            float a=u*tau;return V(-86-11*sn(a),264+58*sn(a)+13*cs(2*a),57*cs(a));
        },5,brown,{-86,264},false,X);
        for(float d:{-1.f,1.f})loop(76,[&](float u){
            float a=tau*u;
            return V(-77-9*sn(a),245+33*sn(a)+19*cs(a),d*(25+24*cs(a)));
        },5,ash,{-77,245,25*d},true,X);
        s.egg(warp({-74,222,0}),{8,9,9},brass,METAL,14,8);
    }
    void grip(){
        // Grip designed in the shaft frame. Pads close around a 10 mm shaft.
        Local h(s,pose({0,48,0}));
        V skin=V(142,70,39),cuff=chalk;
        s.egg({16,1,-7},{26,26,19},skin,CLOTH,25,16,pose({},0,0,.38f));
        for(int i=0;i<4;i++){
            float y=16-10*i,w=5.1f-.22f*i;
            V end(4+1.f*i,y-3-.44f*i,10);
            s.tube(23,11,CLOTH,skin,[&](float u){
                return cubic(V(13,y,-12),{-22+1.4f*i,y+8,-9},{-14.f+i,y-2,18},end,u);
            },[&](float u){return w+.63f*sn(3*pi*u);});
            s.egg(end,{w,w,w},skin,CLOTH,11,8);
        }
        s.tube(24,12,CLOTH,skin,[](float u){
            return cubic(V(34,-2,0),{13,9,23},{11,19,21},{-1,22,10},u);
        },[](float u){return 10-4*u;});
        s.egg({-1,22,10},{7,6,6},skin,CLOTH,13,8);
        V A(17,2,-5),B(48,20,-9),C(88,64,-8),D(228,257,-45);
        s.tube(18,14,CLOTH,skin,[&](float u){return mix(A,B,u);},16.3f);
        s.tube(50,32,CLOTH,blue,[&](float t){return cubic(B,C,D-X*29,D,t);},
            [](float t){return 23+23*sqrtf(t)+1.9f*sn(t*27);});
        V end=unit(C-B);
        s.stick(B-end*15,B+end*9,23,cuff,CLOTH,24);
        s.stick(B+end*2,B+end*16,29,wine,CLOTH,24);
        s.egg(B+end*8+Z*27,{4,4,2.2f},gold,METAL,11,8);
    }
    void umbrella(){
        V p=warp({105,201,78});
        float a=-.04f-.115f*pull-.35f*go+.089f*sn(t*.23f)*S(40,0,t);
        float u=window(110,126,141,143,t);
        p+=V(288*S(113,143,t),95*S(121,143,t)+8*u,0);
        Local f(s,pose(p,.21f,.008f, a));
        float length=min(193.f,(p.y-2)/cs(a));
        s.stick({0,-length},{0,90},5,brass,METAL,19);
        s.tube(68,13,WOOD,ash,[](float u){
            float a=u*pi*1.21f;return V(25-25*cs(a),89+25*sn(a));
        },7.65f);
        s.egg({45,73},{9,9,9},gold,METAL,14,7);
        // Flash and wet silk seams follow the downward tip as it catches up with the hand.
        V tip(0,-length,0);
        s.stick(tip,tip+Y*15,3.1f,ink,METAL,11);
        auto fold=[&](float phi,float v){
            float r=(5+18*v+9*S(.77f,1,v)-4.6f*g(v,.67f,.077f))*(1+.17f*cs(10*phi+v*3));
            return mix(tip+Y*12,-Y*16,v)+V(-5*sn(v*pi)*pull,5*v*v*cs(10*phi),0)+course(phi)*r;
        };
        s.grid(123,41,CLOTH,[&](float u,float v){
            V p=fold(tau*u,v);return Point(p,mix(chili,wine,.48f-.4f*cs(10*u*tau+v*3)),u*123,v*193);
        },true);
        s.grid(122,1,CLOTH,wine,46,131,[&](float u,float v){return mix(-Y*23,fold(u*tau,1),v);},true);
        for(int i=0;i<10;i++){
            s.tube(32,6,CLOTH,chalk,[&](float v){return fold(i*tau/10-v*.30f,v);},.87f);
            s.egg(fold(i*tau/10,1),{3,4,3},gold,METAL,9,6);
        }
        s.tube(34,7,CLOTH,brown,[&](float u){return fold(u*tau,.67f);},3.21f);
        grip();
    }
};
}
