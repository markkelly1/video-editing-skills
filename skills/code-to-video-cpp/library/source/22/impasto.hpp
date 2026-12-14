#pragma once
namespace impasto {
const V ice=rgb(0x263862),ocher=rgb(0xffb02f),ink=rgb(0x201333),red=rgb(0xff4124),cream=rgb(0xfff3c1),jade=rgb(0x32dcd5);
constexpr float R=8100;
float stride(float f){return .23f+f/42.f+.23f*S(83,132,f);}
float distance(float f){return f*178.f+775*S(85,143,f);}
Frame arc(float z){
    float a=z/R;
    return pose({R*(cs(a)-1),0,R*sn(a)},-a);
}
struct Skate {
    float sign,p,lift,lean,thrust;
    V hip,ankle,knee;
    Frame foot;
};
struct Racer {
    float f,phase,lean;
    V hip,neck,shoulder,head;
    Frame spine;
    Racer(float f):f(f){
        phase=stride(f)*tau;
        lean=.37f+.16f*sn(phase-.13f)+.14f*sn(f*.052f);
        hip={-88+137*sn(phase-.39f),687-36*cs(phase*2-.76f)-31*sn(f*.049f),0};
        neck=hip+V(-165-110*lean,194+48*cs(2*phase),433+22*sn(phase));
        spine=alignY(hip,neck-hip,-Y);
        shoulder=spine(0,420,0);
        head=neck+V(-42,85+11*sn(phase*2),121);
    }
    Skate skate(float d) const{
        float p=frac(stride(f)+(d<0?.5f:0.f));
        float lift=window(.555f,.735f,.80f,1,p);
        float thrust=window(.16f,.48f,.61f,.81f,p);
        float q=sn(pi*lin(0,.58f,p));
        V h=hip+spine.x*(89*d)+spine.y*19;
        V place;
        float x=d>0?cue(p,{{0,-268},{.1f,-200},{.3f,287},{.56f,493},{.71f,399},{.84f,168},{1,-268}}):
                   cue(p,{{0,-363},{.14f,-418},{.34f,-290},{.55f,16},{.7f,38},{.86f,-276},{1,-363}});
        float z=cue(p,{{0,289},{.11f,243},{.3f,71},{.57f,-373},{.695f,-433},{.85f,-187},{.97f,283},{1,289}});
        float yawAngle=(d>0?.24f:.19f)*q-.09f+.46f*d*lift;
        float tilt=.18f+.13f*sn(p*tau)+.15f*d*thrust;
        place=V(x,104+194*lift,z);
        V k=hinge(h,place,V(d*.19f,.16f,1),436,439);
        Frame foot=pose(place,yawAngle,.39f*lift,tilt);
        return {d,p,lift,tilt,thrust,h,place,k,foot};
    }
};
void boots(Stage&s,Skate a,V paint){
    Local t(s,a.foot);
    // Extruded racing boot. Ankle rises behind the instep, blade bends up at both ends.
    auto boot=[&](float u,float v){
        V profile=knots<V>(u,{{2,6,3},{42,67,9},{48,71,16},{55,62,13},{56,49,2},{55,35,-7},{53,29,-11},{43,23,-11},{3,3,-8}});
        return V(profile.x*sp(sn(tau*v),.87f),profile.z+profile.y*sp(cs(tau*v),.76f),-105+287*u);
    };
    s.grid(26,31,CLOTH,ink,280,234,boot);
    for(float v:{.22f,.78f,.29f,.71f})s.tube(26,5,STEEL,paint,[&](float u){return boot(u,v)*1.013f;},v<.24f||v>.76f?3.8f:1.6f);
    for(int j=0;j<7;j++){
        float v=.37f+.062f*j;
        s.tube(8,4,STEEL,cream,[&](float u){return boot(v+.023f*u,.87f+.26f*u)+Y*1.4f;},1.65f);
    }
    for(float j:{-52.f,112.f})spool(s,V(0,-49,j),V(0,-92,j),19,9,paint,STEEL,12);
    s.tube(38,9,STEEL,ink,[](float u){return V(0,-88+11*pow8(2*u-1),-184+422*u);},5.f);
    s.grid(38,1,STEEL,cream,411,16,[&](float u,float v){
        float b=2*u-1;return V(0,-106+19*v+14*pow8(b),-184+422*u);
    });
}
void runner(Stage&s,const Racer&r){
    for(float d:{-1.f,1.f}){
        Skate a=r.skate(d);V paint=d>0?ocher:red;
        boots(s,a,paint);
        V k=unit(a.knee-a.hip),l=unit(a.ankle-a.knee);
        // Bias-cut coloured panels wrap round the quadriceps.
        V u=unit(cross(k,X)),v=unit(cross(u,k));
        s.grid(44,22,CLOTH,[&](float i,float j){
            float a1=tau*i;
            float radius=knots<float>(j,{58,105,115,102,97,81,63,58});
            V p=mix(a.hip-k*65,a.knee+k*27,j)+(u*cs(a1)*1.06f+v*sn(a1))*radius;
            float seam=cs(a1+1.14f*d+.73f*j);
            V colour=mix(ink,paint,S(.12f,.32f,seam));
            if((seam>-.12f&&seam<.01f)||(j>.67f&&j<.72f))colour=cream;
            return Point(p,colour,i*530,j*488);
        },true);
        s.egg(a.knee,{69,70,71},paint,CLOTH);
        Frame ring=alignY(a.knee,l,Z);
        s.grid(32,27,CLOTH,[&](float i,float j){
            float t=tau*i;
            float radius=knots<float>(j,{58,61,72,69,56,46,40,37});
            V p=mix(a.knee-l*12,a.ankle+l*8,j)+(ring.x*cs(t)+ring.z*sn(t))*radius;
            V colour=j>.9f?ink:paint;
            if(j>.73f&&j<.86f)colour=cream;
            if(cs(t+d*.46f)>.93f)colour=red;
            return Point(p,colour,i*358,j*440);
        },true);
    }
    // One arm swings free. The other folds into the wind behind the back.
    Frame b=r.spine;
    s.grid(60,42,CLOTH,[&](float i,float j){
        V q=knots<V>(j,{{26,36},{156,118},{181,132},{153,114},{135,98},{143,106},{165,112},{198,121},{175,103},{66,61}});
        float a=tau*i;
        V p=b(sn(a)*q.x,-105+625*j,cs(a)*q.y-26*sn(j*pi));
        float mark=j+.07f*sn(a-.5f);
        V c=ink;
        if(mark>.66f)c=red;
        if(mark>.79f)c=ocher;
        if(mark>.34f&&mark<.41f)c=jade;
        if(abs(mark-.52f)<.025f || abs(mark-.71f)<.02f)c=cream;
        if(abs(sn(a))<.035f)c=cream;
        return Point(p,c,i*871,j*620);
    },true);
    V jaw=r.head+V(-9,-56,9);
    limb(s,r.neck-70*r.spine.y,jaw,62,ink,CLOTH,{{1,1},{1,1},{.94,.9},{.8,.95}});
    for(float d:{-1.f,1.f}){
        float swing=cs(r.phase-.38f);
        V arm=b(d*167,404,-13);
        V wrist=d<0?r.hip+V(89,149,2):arm+V(245+137*S(.26f,-.68f,swing)-45*sn(r.phase),-252+134*swing,362*swing);
        V elbow=hinge(arm,wrist,d>0?V(1,-1,-.61f):V(-1,.31f,-1),322,283);
        limb(s,arm+Y*4,elbow,69,ocher,CLOTH,{{.78,.83},{1,1},{.84,.87},{.79,.76},{.69,.67}});
        s.egg(arm,{74,70,78},ocher,CLOTH);
        limb(s,elbow,wrist,53,red,CLOTH,{{.82,.75},{1,.94},{.94,.91},{.76,.72},{.66,.59}});
        s.egg(elbow,{45,43,44},red,CLOTH);
        Frame palm=alignY(wrist,unit(wrist-elbow)+.13f*Y,Y);
        Local z(s,palm);
        spool(s,-13*Y,31*Y,37,36,cream,CLOTH);
        s.egg(51*Y,{41,59,27},ink,CLOTH);
        for(int j=0;j<4;++j){
            float k=j-1.5f;
            wire(s,V(k*18,76,8),V(k*19,110,4),V(k*19,127,16),V(k*20,151-9*abs(k),36),
                [&](float t){return 11-6*t;},ink,CLOTH,7,6);
        }
        wire(s,V(-29*d,39,8),V(-41*d,61,20),V(-53*d,74,31),V(-57*d,91,44),12.f,ink,CLOTH);
    }
    {
        Local a(s,pose(r.head,-.33f,.47f+.09f*sn(2*r.phase),.31f));
        s.grid(44,28,FACE,[&](float i,float j){
            float a=tau*i,b=pi*(j-.5f);
            V p=V(84*sn(a)*cs(b)*(1-.23f*S(-.26f,-1,b)),105*sn(b),93*cs(a)*cs(b));
            p.z+=27*g(p.x,0,9)*g(p.y,-29,19)*pos(cs(a))+42*S(-.4f,-1.4f,b);
            return Point(p,rgb(0xb35338),i*550,j*289);
        },true);
        wire(s,{-24,-55,82},{-10,-62,91},{10,-62,91},{24,-55,82},4.f,ink,CLOTH);
        // Lacquered sprint shell with a low upper edge and three vents.
        auto shell=[](float i,float j){
            float a=tau*i,b=mix(-.43f+.61f*cs(a),1.57078f,j);
            float fluke=1+.5f*pow4(pos(-cs(a)))*S(.97f,.18f,j);
            return V(103*sn(a)*cs(b),15+112*sn(b),114*cs(a)*cs(b)*fluke);
        };
        s.grid(112,64,CLOTH,[&](float i,float j){
            V p=shell(i,j);
            V colour=mix(red,cream,S(23,15,abs(p.x)));
            colour=mix(colour,ink,S(9,1,abs(abs(p.x)-31)));
            if(j<.09f)colour=ocher;
            colour=mix(colour,ink,S(9,1,abs(abs(p.x)-61))*window(-82,-65,43,56,p.z));
            return Point(p,colour,i*668,j*182);
        },true);
        s.tube(65,9,STEEL,ink,[&](float t){return shell(t,0);},7.8f);
        auto visor=[](float i,float v){
            float a=(i-.5f)*3.44f;
            return V(93*sn(a),-25+49*v+12*g(a,0,.23f)*(1-v)-12*sq(sn(a)),104*cs(a)+12);
        };
        s.grid(59,12,GLASS,jade,305,42,visor);
        for(float v:{0.f,1.f})s.tube(45,7,STEEL,ink,[&](float t){return visor(t,v);},5.f);
    }
}
// Extrude both edges of the knife in the moving reference frame of the rink.
void swipes(Stage&s,const Racer&r,float d){
    if(s.control)return;
    V warm=d>0?ocher:red;
    auto place=[&](float age,float v,int row){
        float f=r.f-age;
        Skate a=Racer(f).skate(d);
        
        V low=a.foot(0,-97,68+13*sn(v*49));
        V high=a.knee+V(d*26,22,0);
        V edge=d*X*(47+25*sn(v*8));
        V p=mix(low,high,v)+edge*(1-age/13);
        if(row==1)p=a.foot(d*(127*v-49),-93+18*v,47);
        if(row==2)p=mix(a.ankle,a.knee,.70f+.14f*v)+d*X*(98+56*v);
        p.x+=d*age*age*(.16f+.6f*v);
        Frame origin=arc(distance(f)-distance(r.f));
        return origin(p);
    };
    // The trailing heel of the outside skate opens a V-shaped cut in the older scarlet slab.
    // Re-evaluate the course in the present tangent frame so the notch travels with the paint.
    array<Frame,27> blade;
    for(int j=0;j<=26;++j){
        float age=j*.5f;Racer b(r.f-age);
        blade[j]=arc(distance(r.f-age)-distance(r.f)).child(b.skate(1).foot);
    }
    for(int row=0;row<3;++row){
        int k=row==0?34:13;
        float longStroke=row==0?9.2f:row==1?13.f:6.4f;
        size_t base=s.verts.size(),faces=s.tri.size();vector<float> cuts;
        s.grid(38,k,LINE,[&](float u,float v){
            float age=u*longStroke*(.51f+.54f*v+.075f*sn(35*v)+.13f*sn(v*13+row));
            V a=place(age,v,row);
            float ridge=(1-u)*sn(pi*v);
            a.y+=2.6f*sn(v*48+2*u)*ridge;
            a.x+=d*(12*sn(v*31+4*u)+11*sn(71*v))*ridge;
            V c=mix(warm,cream,pow16(pos(cs(67*v+row+u))));
            c=mix(c,d>0?red:rgb(0x8c0846),.52f*S(.14f,1,u));
            if(v>.97f||v<.045f)c=cream;
            if(row==2)c=mix(cream,warm,S(.09f,.75f,v));
            if(row==1)c=mix(warm,jade,.34f);
            float cut=1000;
            if(d<0)for(int j=0;j<min(27,int(age*2)+1);++j){
                V q=blade[j].inverse(a);
                float edge=abs(q.x)+.54f*abs(q.z+173)+.18f*abs(q.y-41)-163;
                cut=min(cut,edge);
            }
            cuts.push_back(cut);
            if(cut<42){a.y+=34*S(42,0,cut);c=mix(c,cream,.92f*S(38,0,cut));}
            return Point(a,c,u*2200,v*(row?193:477));
        });
        if(d<0){
            vector<Tri> old(s.tri.begin()+faces,s.tri.end());
            s.tri.resize(faces);
            for(Tri t:old){
                int v[3]={t.a,t.b,t.c},poly[6],count=0;
                for(int i=0;i<3;++i){
                    int a=v[i],b=v[(i+1)%3];
                    float A=cuts[a-base],B=cuts[b-base];
                    if(A>=0)poly[count++]=a;
                    if((A<0)!=(B<0)){
                        float f=A/(A-B);
                        Vertex p=s.verts[a],q=s.verts[b];
                        poly[count++]=int(s.verts.size());
                        s.verts.push_back({mix(p.p,q.p,f),unit(mix(p.n,q.n,f)),cream,mix(p.u,q.u,f),mix(p.v,q.v,f)});
                    }
                }
                for(int i=2;i<count;++i)s.tri.push_back({poly[0],poly[i-1],poly[i],LINE});
            }
        }
    }
}
void rink(Stage&s,const Racer&r){
    quad(s,V(0,0,-1000),X*32000,Z*32000,ice,WALL,48,48);
    // Small rubber track markers and their reflected strip.
    for(int i=-3;i<=4;++i){
        Frame place=arc((i-frac(distance(r.f)/1775))*1775);
        Local b(s,place);
        V o(-1240,0,0);
        spool(s,o,o+Y*72,91,35,red,STEEL,15);
        spool(s,o+Y*37,o+Y*51,64,53,cream,STEEL,15);
    }
}
void draw(Stage&s) {
    float f=s.t*143;Racer r(f);
    float turn=S(0,132,f),angle=.35f+1.65f*turn;
    V focus(-141,492+32*turn,-18);
    float elevation=.41f+.71f*sn(pi*s.t);
    V eye=focus+V(sn(angle)*cs(elevation),sn(elevation),cs(angle)*cs(elevation))*(3090+440*turn+139*sn(pi*s.t));
    s.cam=View(s.W,s.H,eye,focus,1.02f,V(-.06f+.075f*sn(s.t*4),1,0));
    s.shadows(1024,{2700,5450,-2250},V(0,0,-700),1.45f);
    runner(s,r);
    for(float d:{-1.f,1.f})swipes(s,r,d);
    rink(s,r);
    V L=unit(V(2800,5300,-1680));
    s.develop([&](Surface u,int x,int y){
        V n=u.n,p=u.p,v=u.view;float l=dot(n,L),nv=dot(n,v);
        float vis=l>0?s.visibility(p+n*1.74f,2.4f):0;
        if(u.mat==WALL){
            float a=atan2f(p.z,p.x+R),sx=sqrt(sq(p.x+R)+sq(p.z))-R;
            float z=a*R+distance(f);
            float coarse=grain(sx*.006f,z*.0009f);
            float scrape=grain(sx*.065f,z*.002f);
            float bank=sx+7*scrape+18*coarse;
            V c=mix(rgb(0x151136),rgb(0x504da3),S(-1100,1940,sx)+.12f*coarse);
            c=mix(c,jade,.15f+.12f*grain(.012f*sx,.001f*z));
            if(bank<-1250)c=rgb(0x125178);
            if(abs(bank+1270)<52||abs(bank-1590)<14)c=cream;
            if(abs(bank+1450)<24)c=red;
            float hash=grain(sx*.016f,z*.0016f);
            c+=rgb(0x769dbd)*(.10f*scrape+.09f*hash+.21f*S(.66f,.94f,scrape));
            c+=rgb(0x8cd8e7)*S(.44f,.495f,tor(sx*.0132f+.17f*sn(z*.004f+sx*.007f)))*(.07f+.08f*hash);
            float center=tor((z+1200+sx*.14f)/10300);
            c=mix(c,cream,.57f*S(.006f,.004f,center));
            c*=.56f+.44f*vis;
            return c;
        }
        if(u.mat==GLASS)return mix(ink,cream,S(.4f,.61f,n.y+.35f))+.5f*jade*sq(nv);
        float stroke=grain(u.u*.06f,u.v*.011f),rake=grain(.13f*u.u,.028f*u.v);
        if(u.mat==LINE){
            stroke=grain(u.u*.002f,u.v*.056f);
            rake=grain(u.u*.0024f,u.v*.15f);
        }
        float gloss=pow8(satdot(n,unit(L+v)))*(.7f+.43f*stroke);
        float rim=pow4(1-nv);
        float mass=(.57f+.43f*pos(l)*vis+.15f*pos(n.y)+.06f*rake+.08f*stroke);
        mass=mix(mass,roundf(mass*8)/8,.48f);
        V c=u.c*mass+V(86,62,53)*gloss+V(36,64,79)*rim;
        if(u.mat==LINE)c+=V(53,47,37)*pos(rake+.68f*stroke);
        if(u.mat==STEEL)c+=cream*gloss*.58f;
        return c;
    });
    vector<V> flat=s.color;float res=s.w/1024.f;
    for(int y=0;y<s.h;++y)for(int x=0;x<s.w;++x){
        float u=x/res,v=y/res;
        float knife=grain((v-.3f*u)*.52f,u*.033f);
        float scale=.92f*res*knife;
        V c=sample(s,flat,x+scale,y-.5f*scale);
        c+=V(9,10,11)*(knife+randpm(x,y)*.67f);
        s.color[y*s.w+x]=c*(1.04f-.12f*sq((u-512)/512)-.06f*sq((v-288)/288));
    }
}
}
