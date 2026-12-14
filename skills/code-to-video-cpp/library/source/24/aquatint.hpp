#pragma once
namespace aquatint {
const V paper=rgb(0xffedc3),buff=rgb(0xe6c598),honey=rgb(0xd8893d),umber=rgb(0x60311f),sepia=rgb(0x351f1b),black=rgb(0x1e1315);
float bank(float x,float z){
    return 18*S(-11,93,x)-46*S(15,-93,x)+1.26f*sn(.093f*x+.12f*z)+.94f*sn(.17f*z);
}
float advance(float f){return -128+247*S(-23,83,f)+32*S(121,161,f);}
float pulse(float f){return window(57,64,79,93,f)*sn(.84f*(f-58));}
struct Animal {
    float f,x,lift,gait,walk,turn,shake;
    Frame face;
    Animal(float f):f(f),x(advance(f)){
        lift=S(-150,85,x);walk=1-window(54,78,119,143,f);gait=sn(tau*f/29)*walk;
        turn=1.13f-.38f*S(19,58,f)-.61f*S(94,134,f);
        shake=pulse(f);
        V p=axis(.91f)+V(13,3+10*sn(.157f*f)*walk+6*S(108,136,f),19+6*gait);
        face=pose(p,turn+.29f*shake,.34f+.14f*cs(.17f*f)*walk-.22f*S(98,134,f)+.14f*pulse(f-2),.58f*shake-.13f*S(108,128,f));
    }
    V axis(float t)const {
        float x0=x-99+192*t;
        float base=mix(bank(x-55,0),bank(x+56,0),lin(.19f,.83f,t));
        float roll=pulse(f-26*(1-t));
        return V(x0,base+75+4*sn(gait*4+3*t)*walk+6*S(.49f,.89f,t),4*roll+4*gait*(2*t-1));
    }
    V hide(float t,float a,float extra=0)const{
        float clock=f-26*(1-t),turn=pulse(clock),ruff=sn(10*a+sn(19*t))*sn(t*37+a*4);
        V q=knots<V>(t,{{2,4,-9},{32,38,-4},{43,49,0},{48,50,0},{49,46,-2},{47,49,0},{44,52,5},{42,54,7},{36,46,7},{26,30,2},{18,17,-3}});
        float h=(1.5f+2.6f*abs(turn))*ruff+extra;
        float pin=(1-.14f*g(a,2.81f,.51f));
        V local=V(0,(q.y+h)*sn(a)+q.z,(q.x+h)*cs(a)*pin);
        return axis(t)+pitch(local,.42f*turn);
    }
    V paw(float fore,float side)const{
        float t=f+(side<0?14.5f:0)+(fore<0?6.9f:0);
        float q=frac(t/29.f),start=f-q*29;
        float a=lin(.54f,1,q);
        float anchor=mix(advance(start+7.8f),advance(start+36.8f),smooth(a));
        float x=anchor+(fore>0?57:-55),z=side*(28+fore*3);
        return V(x,bank(x,z)+9+24*sn(pi*a)*walk,z);
    }
};
void bear(Stage&s,const Animal&r){
    s.grid(93,76,HAIR,[&](float u,float v){
        float a=tau*u;
        return Point(r.hide(v,a),umber,192*v,a*43);
    },true);
    // Clumps tilt away from the skin on the travelling shake.
    for(int i=0;i<4050;i++){
        float t=noise(i,3)*.965f+.018f,a=tau*noise(i,70),shake=abs(pulse(r.f-26*(1-t)));
        V p=r.hide(t,a,-.35f);
        V n=unit(p-r.axis(t)),tangent=unit(cross(X,n));
        V foot=p-n*1.1f;
        V tip=p+unit(V(-.75f,-.63f,.11f*randpm(i,4))+n*(.21f+shake*.81f))*(4+6*noise(i,17)+2*shake);
        V width=unit(cross(n,tip-foot))*(.69f+1.42f*noise(i,12));
        s.grid(2,2,HAIR,[&](float u,float v){
            V c=mix(sepia,umber,.19f+.98f*noise(i,77));
            V q=mix(foot,tip,v)+width*((2*u-1)*(1-v))+n*(sn(pi*u)*sn(pi*v)*2);
            return Point(q,c,t*192-6*v,a*43+3*u);
        });
    }
    for(float fore:{-1.f,1.f})for(float side:{-1.f,1.f}){
        V h=r.axis(fore>0?.795f:.245f)+V(0,-1,26*side);
        V foot=r.paw(fore,side),ankle=foot+V(-7,7,0);
        V knee=hinge(h,ankle,V(-fore,0,.13f*side),fore>0?40:45,37);
        V u=unit(knee-h),v=unit(ankle-knee);
        limb(s,h-Y*(-18),knee+u*7,fore>0?21:27,umber,CLOTH,{{.54,.6},{1,1},{1.09,1.04},{.95,.93},{.84,.79},{.69,.73}},Z);
        s.egg(h,{fore>0?24.f:32.f,33,19},umber,CLOTH,23,15);
        limb(s,knee-v*12,ankle+v*8,17,umber,CLOTH,{{.72,.82},{1,.98},{1.02,.97},{.93,.98},{.8,.81},{.86,.81}});
        s.egg(knee,{17,18,16},umber,CLOTH,16,11);
        s.egg(ankle,{14,12,13},umber,CLOTH,15,12);
        s.egg(foot+V(2,1,0),{22,10,15},sepia,CLOTH,23,13,pose({},0,.018f*side,.19f*S(96,-28,foot.x)));
        for(int i=-2;i<=2;i++){
            V toe=foot+V(16-abs(i),-1,i*5.3f);
            s.egg(toe,{8,7,4},umber,CLOTH,11,7);
            wire(s,toe+Y*2,toe+X*8+Y*4,toe+X*12,toe+X*12-Y*5,[](float u){return 1.7f*(1-u);},black,STEEL,5,5);
        }
        for(int i=0;i<125;++i){
            float a=tau*noise(i,71),j=noise(i,12);
            float h=knots<float>(j,{17,17,15,13,12});
            V n=V(sn(a),0,cs(a));
            V q=mix(knee,ankle,j)+h*n;
            s.tube(2,4,CLOTH,sepia,[&](float t){return q+n*(3*t-2)-Y*t*7;},[](float t){return .89f*(1-t);});
        }
    }
    {
        Local bend(s,r.face);
        // One continuous crown, brow, stop and muzzle, with compressed eye sockets.
        auto muzzle=[](float u,float v){
            float a=tau*u;
            V q=knots<V>(v,{{1,1,0},{24,28,0},{34,33,1},{36,34,0},{32,31,-1},{26,24,-5},{17,15,-11},{15,12,-11},{11,9,-9},{3,4,-9}});
            float z=-39+102*v;
            float x=q.x*sn(a),y=q.y*cs(a)+q.z;
            float socket=g(abs(x),18,7)*g(y,5,8)*g(z,25,15);
            V p(x*(1-.12f*socket),y-3*socket,z-4*socket);
            float f=S(.49f,.8f,v);
            V tint=mix(umber,mix(honey,buff,.23f),f*(.49f+.42f*S(-11,-7,y)));
            return Point(p,tint,v*95,a*33);
        };
        s.grid(86,52,FACE,muzzle,true);
        s.egg({0,-21,36},{16,11,21},sepia,CLOTH,28,16);
        s.egg({0,-24,42},{12,7,15},umber,CLOTH,28,16);
        s.grid(35,19,METAL,black,44,21,[&](float u,float v){
            float a=tau*u,b=pi*(v-.5f);
            float k=1+.26f*sn(b);
            return V(13*sn(a)*cs(b)*k,-5+9*sn(b),57+10*cs(a)*cs(b));
        },true);
        for(float d:{-1.f,1.f}){
            s.egg({d*6.3f,-5,65},{3.1f,2,1.9f},black*0,LASH,12,8,pose({},0,0,.43f*d));
            V centre(d*16.1f,6,21.2f);
            float close=window(54,61,89,97,r.f)+window(128,130,130,133,r.f);
            s.egg(centre+V(-d,-.7f,-4),{11,10,10},umber,CLOTH);
            s.egg(centre,{7.9f,6.54f,6.3f},sepia,CLOTH);
            s.egg(centre+V(d*1.9f,.4f,4.44f),{4.42f,3.98f*(1-close)+.59f,4.05f},black,LASH);
            if(close<.91f)s.egg(centre+V(1+d*1.34f,1.75f,8.19f),{1.12f,1.16f*(1-close),1.09f},paper,GLINT,10,7);
            wire(s,{d*9,9,28},{d*14,14,29},{d*21,16,23},{d*28,7,13},[](float t){return 3.6f*sn(t*pi);},umber,CLOTH,18,6);
            V ear(d*26,27,-6);
            s.egg(ear,{12,14,8},umber,CLOTH,24,17,pose({},d*.31f,0,-.42f*d));
            s.egg(ear+V(2*d,1,5),{7.5f,9,5},black,CLOTH,22,17,pose({},d*.31f,0,-.42f*d));
            hoop(s,ear+V(1*d,2,6),X*8,Y*10,1.75f,honey,CLOTH,21,6,-2.18f,2.17f);
            for(int i=0;i<13;i++){
                float j=noise(i,12);
                V q(14.5f*d,-9-8*j,37+5*noise(i,7));
                wire(s,q,q+V(7*d,3,0),q+V(12*d,-4,3),q+V(21*d,-5-6*j,4*randpm(i)),.19f,buff,SILK,8,4);
            }
        }
    }
}
void spray(Stage&s,const Animal&r){
    for(int i=0;i<567;++i){
        float u=noise(i,31),a=tau*noise(i,7),start=62+23*(1-u)+22*noise(i,16),dt=r.f-start;
        if(dt<0||dt>=24)continue;
        Animal q(start);
        V p=q.hide(u,a,3),n=unit(p-q.axis(u));
        V velocity=(q.hide(u,a,4)-Animal(start-1).hide(u,a,4))*.32f;
        velocity+=n*(2+noise(i,181)*5)+V(2*randpm(i),2*noise(i,4),randpm(i)*3);
        p+=velocity*dt-Y*(.49f*dt*dt);
        if(p.y<max(0.f,bank(p.x,p.z)))continue;
        float size=(.37f+noise(i,64)*1.42f)*S(0,2,dt);
        s.egg(p,{size,size*(1.4f+.94f*noise(i,19)),size},i%4?paper:umber,DUST,7,5,alignY({},velocity-Y*.98f*dt));
    }
}
void river(Stage&s,const Animal&r) {
    s.grid(153,69,LAMP,[&](float u,float v){
        float x=2274*(u-.5f),y=721*v-217;
        float slope=91+61*sn(x*.009f)+22*sn(.023f*x)+13*grain(.047f*x,1);
        float sun=S(104,98,len(V(x+423,y-145)));
        V c=mix(paper,honey,sun*.9f);
        c=mix(c,buff,S(slope+17,slope-20,y)*.67f);
        return Point({x,y,-718},c,x,y);
    });
    s.grid(157,81,ARCH,[&](float u,float v){
        float x=mix(-196.f,630.f,u),z=mix(-571.f,424.f,v);
        float h=bank(x,z)+1.2f*grain(x*.17f,z*.08f);
        return Point({x,h,z},paper,x,z);
    });
    s.grid(81,102,GLASS,[&](float u,float v){
        float x=mix(-513.f,126.f,u),z=mix(-450.f,452.f,v);
        float d=len(V(x-r.x,z)-V(-16,0));
        return Point({x,.73f*sn(d*.32f-r.f*.51f)*expf(-.013f*d)+.49f*sn(z*.41f+2*sn(.095f*x+r.f*.07f)),z},black,x,z);
    });
    for(int k=0;k<8;++k){
        V p=V(r.x-16-12*k,.98f,0);
        float radius=45+frac(r.f*.014f+.135f*k)*98;
        float width=S(-42,-159,r.x)*(1-.091f*k);
        if(width>.01f)s.tube(73,4,DUST,buff,[&](float t){
            float a=tau*t;
            return p+V(sn(a)*radius+.82f*sn(a*19),0,cs(a)*radius*.74f);
        },[&](float t){return width*pos(.33f+sn(t*59)-.34f*sn(t*111));});
    }
    for(int i=0;i<107;++i){
        float x=-460+930*noise(i,8),z=-95-122*noise(i,9),y=bank(x,z);
        V p(x,y,z);
        s.egg(p,V(31,11,22)*(.23f+noise(i,19)),mix(buff,umber,noise(i,4)),WALL,14,8,pose({},i));
    }
    for(int i=0;i<39;++i){
        float x=-530+1114*noise(i),z=-225-230*noise(i,24);
        V p(x,-23,z);V col=mix(buff,sepia,noise(i,22)*.44f);
        float h=281+244*noise(i,92);
        float rad=6+11*noise(i,62);
        auto stem=[&](float t){return p+V(54*randpm(i,32)*t+4*sn(8*t+i),h*t,41*sn(i)*t);};
        s.tube(22,11,WALL,col,stem,[&](float t){return rad*(1.1f-.66f*t);});
        for(int k=0;k<15;k++){
            float u=.025f+.68f*noise(i,k+218),a=randpm(i,k+930)*1.74f;
            float radius=rad*(1.1f-.66f*u)+.23f;
            s.tube(7,4,WALL,umber,[&](float t){
                float b=a+t*(.33f+.87f*noise(i,k));
                return stem(u)+V(radius*sn(b),.7f*sn(t*7),radius*cs(b));
            },[&](float t){return 1.51f*sn(t*pi);});
        }
        for(int j=0;j<10;++j){
            float t=.14f+.77f*noise(i,j);V q=stem(t),d=V(randpm(i,j)*72,67*noise(i,j+11),7);
            wire(s,q,q+d*.55f-Y*14,q+d*.67f,q+d,[](float t){return 1.9f*(1-t);},col,WALL,6,5);
        }
    }
    for(int i=0;i<660;++i){
        float x=7+396*noise(i,5),z=(i%2?-1:1)*(83+92*noise(i,18));
        V p(x,bank(x,z),z);float h=4+41*noise(i,2);
        wire(s,p,p+Y*h*.44f,p+Y*h+X*3,p+Y*h+X*11*randpm(i),[](float t){return .66f*(1-t);},i%5?umber:honey,WALL,5,4);
    }
}
struct Lifting {
    array<float,193> pressure;
    Lifting(float f){
        // Wet areas release ink at the peak acceleration of a section of skin.
        for(int i=0;i<=192;i++){
            float t=f-26*(1-i/192.f),maximum=0;
            for(float a=56;a<t;a+=.5f)maximum=max(maximum,abs(pulse(a+1)-2*pulse(a)+pulse(a-1)));
            float current=abs(pulse(t+1)-2*pulse(t)+pulse(t-1));
            pressure[i]=S(.03f,.66f,max(maximum,current));
        }
    }
    float operator()(float u,float v)const{
        float t=clamp(u,.001f,191.999f);
        int k=int(t);
        float wet=mix(pressure[k],pressure[k+1],t-k);
        float patch=.52f*grain(u*.063f,v*.069f,18)+.28f*grain(u*.144f,v*.17f,12)
                    +.15f*grain(u*.31f,v*.36f,47)+.14f*grain(u*.73f,v*.82f,161);
        float islands=S(.57f,.69f,.58f*wet+patch);
        return wet*islands;
    }
};
void expose(Stage&s,float f) {Animal r(f);Lifting dry(f);
    V aim(r.x+20,57+33*r.lift,11);
    V eye=aim+V(251-81*s.t,84-27*s.t,458-36*s.t);
    s.cam=View(s.W,s.H,eye,aim,1.41f);
    s.shadows(1008,aim+V(-235,452,274),aim,1.41f);
    s.def=paper;
    river(s,r);bear(s,r);spray(s,r);
    V L=unit(V(-.52f,.84f,.44f));
    s.develop([&](Surface a,int x,int y){
        V n=a.n,v=a.view,c=a.c;
        if(a.mat==LASH||a.mat==GLINT||a.mat==LAMP)return c;
        float nv=dot(n,v),l=dot(n,L),bright=pos(l)*s.visibility(a.p+n*.31f,.42f);
        float u=a.u,h=a.v;
        float tooth=grain(u*1.26f,h*1.33f);
        float pits=grain(u*2.14f+tooth,h*2.44f);
        if(a.mat==DUST)return mix(c,umber,pow4(1-nv));
        if(a.mat==GLASS){
            float stripe=grain(u*.039f,h*.72f);
            return mix(black,buff,.03f+.74f*S(.37f,.76f,stripe+.22f*n.z+.07f*tooth));
        }
        if(a.mat==ARCH){
            c=mix(buff,paper,.34f+.61f*bright);
            c=mix(c,umber,.38f*(1-min(1.f,bright*2)));
            c=mix(c,sepia,.44f*S(.54f,.94f,tooth+grain(.17f*u,.17f*h)*.35f));
            return c;
        }
        if(a.mat==WALL){
            float density=.39f+.62f*S(-.44f,.44f,l+.4f*tooth);
            return mix(c,paper,.53f*density);
        }
        if(a.mat==METAL)return mix(black,paper,.83f*pow16(satdot(n,unit(v+L))));
        float exposure=.39f+.48f*bright+.13f*nv+.22f*n.y;
        float dark=grain(.27f*u,.32f*h);
        float patch=0;
        if(!s.control){
            if(a.mat==HAIR)patch=dry(u,h);
            else if(a.mat==FACE && u<62)patch=dry(174+u*.27f,h)*.55f;
            else if(a.mat==CLOTH)patch=dry(a.u*.78f+22,a.v*1.2f)*.22f;
        }
        c=mix(black,c,exposure);
        c=mix(c,honey,.26f*S(.1f,.73f,dark*.41f+bright));
        float light=S(.54f,.98f,pits+.22f*tooth+.21f*dark+.19f*bright);
        c=mix(c,paper,light*.64f);
        c=mix(c,mix(buff,paper,exposure),patch*(.6f+.38f*S(-.69f,.33f,tooth+.39f*pits)));
        return c;
    });
    auto old=s.color;auto spread=s.blur(old,1,1);
    for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++){
        float u=1024.f*x/s.w,v=1024.f*y/s.w;
        float a=grain(u*.38f,v*.43f),b=grain(u*.029f,v*.036f),tooth=randpm(x,y);
        int i=x+y*s.w;
        V c=sample(s,old,x+.65f*a,y+.46f*tooth);
        float edge=luma(spread[i]-c);
        c+=white*(a*11+tooth*12+b*6-.27f*abs(edge));
        s.color[i]=c;
    }
}
void draw(Stage&s){
    float f=s.t*143;
    expose(s,f);
    float mixin=.225f*window(55,61,103,115,f);
    if(mixin>0){
        for(V&c:s.color)c*=1-2*mixin;
        for(float age:{-.152f,.152f}){
            Stage shortExposure(s.w,s.h,1,s.t,'b');expose(shortExposure,f+age);
            for(int i=0;i<s.w*s.h;i++)s.color[i]+=shortExposure.color[i]*mixin;
        }
    }
}
}
