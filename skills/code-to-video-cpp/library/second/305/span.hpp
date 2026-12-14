// The span is built along its curved grade. Each plank has its own end grain.
// Flared trestles and edge lashings leave an open view through to the water.
void FrameShot::bridge(){
    auto near=[&](float x){return abs(x-fx)<8.9f;};
    auto deck=[&](float x){return pose(V(x,ground(x),0),0,0,atanf(slope(x)));};
    auto beam=[&](V a,V b,float thick,float depth,V c,int m=Timber){
        V u=unit(b-a),v=unit(cross(Z,u)),z=cross(u,v);
        box(s,(a+b)*.5f,{.501f*len(a-b),thick,depth},c,m,Frame{{},u,v,z});
    };
    for(int i=0;i<116;i++){
        float x=.378f-i*.268f;
        if(!near(x))continue;
        Frame f=deck(x);
        if(i<7){
            float age=max(0.f,q-6.437f-.058f*i);
            f.p+=V((1.12f+.552f*randpm(i,89))*age,(2.26f+1.27f*randpm(i,63))*age-3.61f*sq(age),age*randpm(i,77)*1.019f);
            f=f.child(pose({},age*(2.951f+randpm(i,9)),age*randpm(i,87)*3.48f,age*randpm(i,31)*4.227f));
        }
        Local l(s,f);
        float len=.691f+.035f*randpm(i,147);
        V color=mix(rgb(0xc88440),rgb(0xf5c170),noise(i,1));
        box(s,V(0,-.045f),V(.1315f,.045f,len),color,Deck);
        for(int k:{-1,1}){
            cylinder(s,V(0,-.003f,.529f*k),V(0,.004f,.529f*k),.018f,.015f,sepia,Stud,9);
            if(noise(i,33)>.4f)box(s,V(.045f,-.004f,k*.591f),V(.003f,.004f,.091f),key,Stud);
        }
    }
    for(int i=0;i<11;i++){
        float a=.466f-3.216f*i,b=a-3.216f;
        if(!near(.5f*(a+b)))continue;
        for(int k:{-1,1}){
            auto stringer=[&](float u){return deck(mix(a,b,u))(0,-.179f,.508f*k);};
            for(int j=0;j<3;j++)beam(stringer(j/3.f),stringer((j+1)/3.f),.099f,.104f,wood);
        }
        float x=a-.262f;
        Frame f=deck(x);
        box(s,f(0,-.314f,0),V(.171f,.073f,.885f),sepia,Crossbar,f);
        V top=f(0,-.331f,.677f);
        for(int k:{-1,1}){
            float z=.532f*k;
            V p=f(0,-.264f,z),bottom(x+.058f,-5.6f,z*1.735f);
            beam(p,bottom,.111f,.108f,sepia,Timber);
            V base=mix(p,bottom,.296f);
            for(int j:{-1,1})if(i||j<0){
                V end=deck(x+j*1.168f)(0,-.214f,z-.144f*k);
                beam(base-Z*(.144f*k),end,.072f,.064f,rgb(0x774431),Timber);
            }
            for(int j=0;j<5;j++){
                V c=mix(p,bottom,.035f+.008f*j);
                box(s,c,{.126f,.019f,.119f},j%2?rgb(0x996033):rgb(0xcea665),Band);
            }
            for(int j:{0,1})orb(s,mix(p,bottom,.141f+.132f*j)+Z*.108f,{.03f,.03f,.013f},key,Stud,9);
        }
        for(int k:{-1,1}){
            float h=(k>0?.108f:.584f)+.054f*randpm(i,23+k);
            V a=f(0,-.451f,.752f*k),b=f(0,h,.752f*k);
            float shear=i?0:S(6.434f,7.01f,q);
            b=a+roll(b-a,-1.469f*shear);
            beam(a,b,.064f,.063f,wood,Timber);
            for(int j=0;j<(k>0?2:4);j++){
                V c=b-unit(b-a)*(.026f+j*.025f);
                box(s,c,{.071f,.011f,.071f},j%2?wood:gold,Band,f);
            }
            box(s,b,V(.067f,.012f,.067f),rgb(0xd09f5c),Crossbar,f);
            if(k<0){
                V other=deck(x-3.216f)(0,.535f+.054f*randpm(i+1,22),-.752f);
                auto rope=[&](float u){return offset(b-Y*.049f,other,-Y,u,.154f+.021f*sn(4.82f*q+u));};
                s.tube(30,7,Twine,wood,rope,.019f);
                cord(s,[&](float u){return rope(u)+orient(0,.015f*cs(u*111),.015f*sn(u*111));},.005f,.005f,gold,Etch,127,4);
                for(int j=0;j<2;j++){
                    V c=rope(.281f+j*.354f+.069f*randpm(i,59));float lag=sn(j+q*9);
                    auto paperPos=[&](float v){
                        float dx=curve<float>(v,{0,.017f,.074f,.061f,.145f,.151f,.217f});
                        float down=curve<float>(v,{0,-.064f,-.046f,-.117f,-.102f,-.168f,-.147f});
                        return c+V(dx,down+v*(.036f*sn(10*q+j-4*v)+.041f*lag),.054f*sn(j+q*8-v*4)*v);
                    };
                    s.grid(2,12,Shide,[&](float u,float v){return Point(paperPos(v)+V(.03f*(u-.5f),-.016f*(u-.5f),.036f*(u-.5f)),ivory,u,v);});
                }
            }
        }
    }
    // Wet paw impacts throw tiny crescents and beads off the planks.
    for(int leg=0;leg<4;leg++){
        bool front=leg>1;int side=leg%2?1:-1;
        for(int j=0;j<=9;j++){
            if(j==6&&front)continue;
            float c=j+(front?.5f:0);
            if(j>=7)c=front?(j==7?7.277f:j==8?8.024f:8.639f):(j==7?7.653f:j==8?8.316f:8.779f);
            c+=side*(front?-.064f:.067f);
            float age=q-(c-.089f);
            if(age<0||age>.549f)continue;
            Dog at(c);V root=solveFoot(at,front,side).toe-Y*.041f;
            if(root.x>.535f&&root.x<4)continue;
            for(int i=0;i<19;i++){
                V vel=V(randpm(i,j,leg),.53f+noise(i,j,leg+11)*.697f,.637f*randpm(i,leg,398));
                V p=root+age*vel-Y*(3.61f*age*age);
                if(p.y<ground(p.x)+.01f)continue;
                float r=.004f+.007f*noise(j,i,89);
                orb(s,p,V(r,r*1.18f,r),i%4?paper:pale,Spray,7);
            }
            float r=.041f+age*.58f;
            for(int i=0;i<3;i++){
                float phi=2.086f*i+.66f*randpm(i,j,66);
                brush(s,[&](float u){V p=root+orient(phi+u*1.79f,0,r);p.y=ground(p.x)+.009f;return p;},.005f*S(.51f,.11f,age),ivory,Etch,11);
            }
        }
    }
    // Storm-cut rock ledge. The landing follows the highest slabs exactly.
    for(int i=0;i<12;i++){
        float x=4.477f+.87f*i;
        if(!near(x))continue;
        V c=mix(rgb(0x504547),rgb(0x937866),noise(i,18));
        Frame f=deck(x);
        float edge=.891f+.067f*randpm(i,45);
        s.grid(36,8,Stone,[&](float u,float v){
            float a=tau*(u+.125f),snA=sn(a),csA=cs(a),norm=max(abs(snA),abs(csA));
            float radius=curve<float>(v,{.03f,.962f,.998f,1.001f,1.f,.978f,.849f,.413f,0.f});
            float y=curve<float>(v,{-.421f,-.396f,-.362f,-.198f,-.09f,-.031f,0,0,0});
            radius+=.017f*sn(8.12f*a+i)*sn(pi*v);
            return Point(f((snA/norm)*radius*.439f,y,(csA/norm)*radius*edge),c,u,v);
        },true);
        for(int j=0;j<8;j++){
            V p=f(.39f*randpm(i,j,2),.003f,.813f*randpm(i,j,46));
            float a=3.6f*randpm(j,i,537);
            cord(s,[&](float v){return p+orient(a+.21f*sn(v*10+i),0,v*.117f);},.004f,.0001f,rgb(0x494044),Etch,7,4);
        }
        for(int j=0;j<6;j++){
            float y=-.717f-.49f*j;
            V r(.58f+.162f*noise(i,j),.56f,1.014f+.205f*randpm(i,j));
            s.grid(10,6,Stone,[&](float u,float v){
                float a=tau*u,lat=(v-.5f)*pi;
                auto sqr=[](float a){return copysignf(powf(abs(a),.56f),a);};
                return Point(V(x+randpm(i,j)*.127f,y,0)+r*V(sqr(sn(a)*cs(lat)),sqr(sn(lat)),sqr(cs(a)*cs(lat)))*(1+.101f*sn(3*a+j+v*6)),c*.7f,u,v);
            },true);
        }
    }

    if(fx>-2){
        for(int i=0;i<43;i++){
            float x=4.12f+noise(i,912)*4.462f;
            float z=i%3?-.924f:.926f;
            if((i%3&&noise(i,953)<.584f)||(! (i%3) && (x<5.18f||x>6.61f&&x<7.54f)))continue;
            V c(x,ground(x)-.161f,z);
            float r=.052f+.11f*noise(i,53);
            V moss=i%3?rgb(0x506759):rgb(0x435954);
            for(int h=0;h<6;h++){
                V p=c+V(.162f*randpm(i,h,84),.062f*randpm(i,h,504),-.021f*randpm(i,h,273));
                orb(s,p,V(.719f*r,.397f*r,r*.548f),moss,Moss,9);
            }
            for(int j=0;j<16;j++){
                float h=.082f+.243f*noise(i,j,92);
                V p=c+V(.101f*randpm(i,j,856),.041f*noise(i,j,7),.102f*randpm(i,j,533));
                V v(randpm(i,j,865)*.102f,h,randpm(j,i,7)*.075f);
                V end=p+v+V(.176f*sn(.814f*q+i+j)+.526f*h,-.037f+.034f*sn(6.45f*q+i+j),0);
                V col=j%4==1?rgb(0xb2a469):j%2?rgb(0x445743):rgb(0x1c3737);
                cord(s,[&](float u){return cubic(p,p+v*.661f,end-X*.097f+Y*.057f,end,u);},.011f,.0005f,col,Moss,6,4);
                if(j==1)orb(s,end,V(.022f,.016f,.013f),gold,Moss,8);
            }
        }
    }
}
