#pragma once
namespace tin {
const V brick=rgb(0xa83426),milk=rgb(0xeed9ac), zinc=rgb(0xb7c4cb), ochre=rgb(0xe5ab54),clay=rgb(0xae6942), iron=rgb(0x353d44), sun=unit(V(-.67f,.74f,.32f));
const V centre(.68f,0,0);
const Frame barn=pose({-8.67f,0,-1.14f},.27f);
V daylight(V dir){
    float h=sat(.13f+1.62f*dir.y);
    V c=mix(V(250,221,175),V(48,130,176),h);
    float a=.73f/(.18f+pos(dir.y)),x=dir.x*a,y=dir.z*a;
    float flow=fbm(2.86f*x+1.72f,6.86f*y-3.71f);
    c=mix(c,V(255,243,216),.89f*S(.019f,.232f,flow+.064f*sn(y*4))*S(.017f,.14f,dir.y));
    return c+V(101,61,23)*pow8(pos(dot(sun,dir)));
}
V field(V p){
    float r=fbm(p.x*.63f,p.z*.65f)+.3f*value(p.x*7,p.z*7);
    V c=mix(clay,ochre,S(-.31f,.36f,r));
    float rut=g(abs(abs(p.x+2+.16f*p.z)-1.12f),0,.158f);
    return c*(.91f+.21f*value(p.x*19,p.z*19)-.21f*rut);
}
V yardReflection(V p,V d){
    V o=barn.inverse(p),u=barn.inverse(p+d)-o;
    float t=-o.z/(u.z+.00001f);
    V q=o+u*t;
    if(t>0&&abs(q.x)<3.56f&&q.y>0&&q.y<6.73f-.62f*abs(q.x)){
       float doors=S(1.68f,1.54f,abs(q.x))*S(3.66f,3.58f,q.y);
       return mix(V(162,62,33),V(57,32,24),doors);
    }
    if(d.y>0){
       V c=mix(V(243,209,172),V(31,118,181),S(0,.46f,d.y));
       c+=V(84,63,39)*S(.41f,.78f,sn(d.x*13+d.y*27)*cs(d.z*11))*S(.04f,.28f,d.y);
       return c;
    }
    V hit=p-d*(p.y/d.y);
    return mix(V(137,83,48),V(218,178,118),S(-.59f,.12f,d.y))*(.93f+.14f*sn(hit.x*1.6f)*cs(hit.z*.77f));
}
struct Bellows{
    static constexpr int n=9;
    float t,H[n+1],fall[n],suck,progress,top;
    bool test;
    Bellows(float t,bool bypass):t(t),test(bypass){
        suck=window(5,27,34,48,t);progress=S(25,105,t);H[0]=1.192f;
        for(int i=0;i<n;i++){
            float q=25+(n-1-i)*7.15f;
            fall[i]=S(q,q+26,t);
            H[i+1]=H[i]+1.047f-.852f*fall[i]-.016f*suck;
        }
        top=H[n];
    }
    V at(float a,float v,float off=0)const{
        int i=clamp(int(v),0,n-1);float f=v-i;
        float stagger=a+.18f*i,crease=.18f*sn(6*stagger);
        float fold=f<.5f+crease?f/(.5f+crease):(1-f)/(.5f-crease);
        float y=mix(H[i],H[i+1],f);
        float radius=2.83f+.021f*cs(tau*4*v);
        float turn=a;
        if(!test){
           float compress=fall[i],bend=sqrt(max(0.f,1-sq(1-.83f*compress)));
           float ripple=sn(9*a+.79f*i+.29f*sn(v*3));
           float kink=sn(6*stagger+.82f*f);
           float scale=S(0,.97f,v)*S(n,n-1,v);
           radius-=.59f*suck*(.56f+.44f*cs(4*a+v*.18f))*scale;
           float z=clamp(v,0.f,n-1.f);
           float load=mix(fall[int(z)],fall[min(n-1,int(z)+1)],frac(z));
           float bend2=sin(pi*float(v)/n);
           radius+=load*(.181f+.234f*sn(7*a+.69f*v)+.088f*cs(10*a+2.34f*v))*bend2;
           radius+=bend*(-.79f*fold+.44f*fold*ripple+.13f*sn(11*a+f*3)*sn(pi*f));
           radius-=.51f*4*compress*(1-compress)*S(-.24f,.87f,cs(3*a+v*.45f))*sn(pi*f);
           y+=.184f*bend2*load*(sn(6*a+v*.55f)+.45f*sn(10*a+v*.75f));
           turn+=.051f*bend*sn(pi*f)*kink;
           y+=.351f*sn(pi*f)*bend*(1-.77f*compress)*kink;
        }
        radius+=off;
        return centre+V(radius*sn(turn),y,radius*cs(turn));
    }
    void silo(Stage&s){
        rod(s,centre,centre+Y*H[0],2.912f,2.836f,iron,STEEL,88);
        for(int k=0;k<4;k++)s.ring(centre+Y*(.096f+k*.341f),X*2.88f,Z*2.88f,.04f,zinc,METAL,94,6);
        s.grid(149,252,STEEL,[&](float u,float v){
            float a=tau*u,q=v*n;
            return Point(at(a,q),zinc,u,q);
        },true);
        for(int j=0;j<=n;j++){
            s.tube(132,6,METAL,zinc,[&](float u){return at(tau*u,j,.009f);},.039f);
            for(int k=-22;k<=22;k++)s.bead(at(k*.068f,j,.051f),.024f,iron,METAL,6);
        }
        for(int i=-4;i<=4;i++){
           s.tube(123,5,METAL,zinc*.92f,[&](float u){return at(i*.443f+.117f,u*n,.019f);},.016f);
        }
        // Side ladder follows the positions of its rungs through the concertina.
        for(int i=0;i<=24;i++){
           float h=i*n/24.f;
           s.stick(at(1.008f,h,.16f),at(1.234f,h,.16f),.023f,iron,METAL,7);
        }
        for(float a:{1.008f,1.234f})s.tube(135,6,METAL,iron,[&](float u){return at(a,n*u,.16f);},.041f);
        V crown=centre+Y*top;
        rod(s,crown-Y*.03f,crown+Y*1.23f,3.076f,.39f,zinc*.72f,STEEL,85);
        s.ring(crown,X*3.035f,Z*3.035f,.073f,brick,PAINT,103);
        for(int i=0;i<36;i++){
            V unit=wave(i*tau/36);
            s.stick(crown+unit*3.07f,crown+unit*.369f+Y*1.25f,.037f,zinc,METAL,6);
        }
        rod(s,crown+Y*1.16f,crown+Y*1.602f,.394f,.473f,brick,BRICK,26);
        rod(s,crown+Y*1.57f,crown+Y*1.76f,.603f,.055f,iron,STEEL,27);
        for(int i=0;i<3;i++)s.ring(crown+Y*(1.22f+i*.122f),X*.461f,Z*.461f,.028f,milk,METAL,32);
        // The hatch is attached to the fixed plinth.
        {
            Local base(s,pose(centre+V(-1.035f,.619f,2.702f),-.347f));
            s.box({0,0,.031f},{1.13f,1.07f,.175f},brick,PAINT);
            s.box({0,0,.128f},{.927f,.873f,.082f},V(22,20,20),MATTE);
            for(float d:{-1.f,1.f})rod(s,{-.52f,d*.37f-.084f,.19f},{-.52f,d*.37f+.084f,.19f},.043f,.041f,milk,METAL);
            float close=1-S(99,133,t)+.071f*g(t,135,3);
            Local door(s,pose({-.497f,0,.207f},-2.37f*close));
            s.box({.503f,0,.012f},{1.006f,.979f,.053f},brick*1.19f,PAINT);
            for(float d:{-1.f,1.f}){
              s.box({.493f,d*.407f,.048f},{.961f,.053f,.045f},milk,METAL);
              s.box({.50f+.407f*d,0,.048f},{.06f,.854f,.046f},milk,METAL);
            }
            s.ring({.56f,.01f,.115f},X*.185f,Y*.185f,.027f,iron,STEEL,24);
            for(int i=0;i<4;i++)s.stick({.56f,.01f,.115f},V(.56f,.01f,.115f)+circle(i*pi*.5f)*.185f,.016f,iron,METAL,6);
        }
    }
};
void farms(Stage&s,float t){
    s.grid(15,16,SOIL,ochre,1,1,[&](float u,float v){return V((u-.5f)*85,-.02f,69*v-54);});
    for(int j=0;j<3;j++){
       s.grid(224,8,WALL,[&](float u,float v){
         float x=117*u-58;
         float h=4.05f+j*1.97f+(.97f+.57f*j)*sn(x*.14f+j*6.81f)+3.52f*fbm(x*.179f,j*.69f)+.36f*value(x*2.7f,j*.712f);
         return Point({x,-1+v*h,-18.f-j*7+sn(x*.37f)},mix(clay,V(160,170,170),.26f+.19f*j),u,v);
       });
    }
    // Farm doors in vertical planks and a corrugated gable.
    {
        Local l(s,barn);
        s.box({0,1.94f,-3.63f},{7,3.88f,7.22f},brick,BRICK);
        for(int i=-17;i<=17;i++){
            float x=i*.197f,h=6.29f-.66f*abs(x);
            s.box({x,h*.5f,0},{.188f,h,.122f},brick*(.79f+.43f*noise(i)),BRICK);
        }
        for(float d:{-1.f,1.f}){
            s.box({d*1.86f,5.094f,-3.64f},{4.59f,.198f,8.01f},iron,PAINT,pose({},0,0,-d*.586f));
            s.stick({0,6.383f,.38f},{d*3.814f,3.88f,.38f},.144f,milk,WOOD);
            s.box({d*3.413f,2,.077f},{.17f,4,.189f},milk,WOOD);
            V p(.938f*d,1.673f,.138f);
            s.box(p,{1.857f,3.346f,.085f},brick*.57f,BRICK);
            for(float e:{-1.f,1.f}){
                s.box(p+X*(.887f*e)+Z*.059f,{.108f,3.345f,.13f},milk,WOOD);
                s.box(p+Y*(1.60f*e)+Z*.061f,{1.857f,.111f,.121f},milk,WOOD);
                s.box(p+Z*.1f,{.117f,3.64f,.069f},milk,WOOD,pose({},0,0,e*.49f));
            }
            for(int i=0;i<14;i++)s.stick({0,6.391f,-.517f*i},{d*3.724f,3.994f,-.517f*i},.039f,zinc,STEEL,6);
        }
        s.box({0,4.811f,.142f},{1.317f,1.011f,.11f},iron,MATTE);
        for(int i=-3;i<=3;i++)s.box({0,4.82f+.148f*i,.209f},{1.33f,.04f,.124f},milk,WOOD);
        s.box({0,3.791f,.16f},{7.27f,.156f,.131f},milk,WOOD);
    }
    V head(8.5f,7.27f,-4.23f);
    for(float d:{-1.f,1.f})for(float e:{-1.f,1.f}){
       V p=head+V(1.08f*d,-7.27f,e*.924f);
       s.stick(p,head,.062f,iron,METAL);
       for(int i=0;i<8;i++){
          V a=mix(p,head,i*.119f);
          V b=mix(head+V(-1.08f*d,-7.27f,e*.924f),head,(i+1)*.119f);
          s.stick(a,b,.027f,iron,METAL,6);
          s.stick(a,mix(head+V(1.08f*d,-7.27f,-e*.924f),head,(i+1)*.119f),.026f,iron,METAL,6);
       }
    }
    {
       Local mill(s,pose(head,-.34f,0,t*.016f));
       for(int i=0;i<18;i++){
          float a=tau*i/18;
          s.grid(4,5,METAL,i%3?milk:zinc,1,1,[&](float u,float v){return circle(a+u*(.21f+.061f*v))*(.82f+1.159f*v)+Z*(u*.231f);});
          s.stick(Z*.049f,circle(a)*1.83f,.028f,iron,METAL,5);
       }
       s.ring(Z*.103f,X*1.57f,Y*1.57f,.037f,iron,METAL,46,6);
       s.bead(Z*.126f,.225f,brick,PAINT,12);
    }
    for(int i=-25;i<=25;i++){
        float x=i*1.73f;V p(x,0,-8.94f+.57f*sn(i));
        s.box(p+Y*.78f,{.151f,1.6f,.16f},iron,WOOD);
        for(int k=0;k<3;k++)s.box(p+V(.858f,.29f+.467f*k,.146f),{1.8f,.148f,.115f},clay,WOOD);
    }
    // Round bales, combed straw and a leaning split rail in the foreground.
    for(int i=0;i<6;i++){
       V p((i<3?-12.f:8.f)+1.491f*(i%3),.91f-(i%3)*.084f,i<3?3.1f+noise(i):.68f+1.37f*noise(i));
       V axis=unit(V(i<3?.36f:-.46f,0,1));
       float r=.944f-(i%3)*.084f;
       rod(s,p-axis*.68f,p+axis*.63f,r,r,ochre,CLOTH,30);
       for(int n=1;n<=10;n++)s.ring(p+axis*.648f,unit(cross(Y,axis))*(r*n*.096f),Y*(r*n*.096f),.024f,ochre*(.62f+.28f*noise(i,n)),CLOTH,29,5);
    }
    for(int i=0;i<2300;i++){
       float x=25*noise(i,1)-12.5f,z=21*noise(i,2)-12;
       if(abs(x)<4.5f&&noise(i,7)<.924f)continue;
       V p(x,.001f,z);
       float h=.045f+.209f*pow4(noise(i,3));
       V bend(.055f*cs(.07f*t+x)+.081f*randpm(i),h,.12f*randpm(1,i));
       for(int j=-1;j<=1;j++)s.grid(1,2,CLOTH,ochre*(.57f+.64f*noise(j,i)),1,1,[&](float u,float v){return p+V((bend.x+j*.096f)*v,h*v*(1-.27f*abs(j)),bend.z*v)+X*(.018f*(1-v)*(2*u-1));});
    }
    for(float d:{-1.f,1.f}){
       for(int i=0;i<3;i++){
          V p((4.96f+i*1.77f)*d,0,6.31f+.27f*i);
          s.box(p+Y*.58f,{.185f,1.27f,.19f},clay*.74f,WOOD,pose({},.45f,0,.08f*randpm(i)));
          for(int k=0;k<2;k++)s.box(p+V(d*.966f,.321f+.504f*k,.124f),{1.88f,.167f,.122f},clay,WOOD,pose({},-.14f*d));
        }
    }
}
void shot(Stage&s){
    Bellows b(s.t,s.control);float action=b.progress;
    float shock=g(s.t,100,7)*sn(s.t*1.76f)*.081f;
    V eye(1.24f-.88f*action,1.17f+shock,23.74f-3.17f*action);
    s.cam=View(s.W,s.H,eye,{.4f,5.87f-2.79f*action,0},.955f+.16f*action);
    s.grid(8,4,SKY,milk,1,1,[&](float u,float v){return V(185*(u-.5f),88*v-6,-90);});
    farms(s,s.t);b.silo(s);
    V key=sun*29;
    s.shadows(1458,key,{0,3,0},1.14f);
    Lights L;L.key=sun;L.direct={1,.838f,.609f};L.fill={.326f,.421f,.52f};L.rim={.68f,.56f,.33f};
    s.def=V(136,174,185);
    s.develop([&](Surface a,int,int){
       V p=a.p;
       if(a.mat==SKY)return daylight(-a.view);
       if(a.mat==SOIL)a.c=field(p);
       if(a.mat==BRICK||a.mat==WOOD){
           float grain=value((p.x+p.z)*27,p.y*3);
           float worn=fbm((p.x+p.z)*2.9f,p.y*1.8f);
           a.c=mix(a.c,milk*.88f,S(.237f,.41f,worn))*(1+.23f*grain);
       }
       if(a.mat==CLOTH)a.c*=.83f+.41f*value(p.x*23,p.z*13+p.y*35);
       float vis=s.visibility(p+a.n*.018f,.024f);
       V c=L.shade(a,vis);
       if(a.mat==STEEL||a.mat==METAL){
           V ray=reflect(-a.view,a.n);
           V refl=yardReflection(p,ray);
           float fres=pow4(1-dot(a.view,a.n));
           float metallic=S(59,155,a.c.x);
           float v=vis*.57f+.43f;
           float groove=a.mat==STEEL&&p.y<b.top&&p.y>1.192f?cs(a.v*4*tau):0;
           float dark=1-.21f*pos(-groove);
           c=mix(c,refl*(.655f+.208f*fres)+a.c*(.376f+.084f*a.n.y),.87f*metallic);
           c+=V(287,245,209)*pow64(pos(dot(ray,sun)));
           c*=dark*v*(.963f+.091f*value(a.u*350,a.v*207));
       }
       if(a.mat==SOIL){
           float width=len(V(p.x-centre.x,0,p.z));
           c*=.56f+.44f*S(2.82f,3.75f,width);
       }
       if(a.mat==WALL)c=a.c*(.78f+.24f*a.v+.15f*fbm(p.x*1.32f+.31f*p.y,p.y*.68f)+.072f*sn(p.y*8+value(p.x,p.y)));
       return mix(c,V(241,209,164),.42f*S(-4,-32,p.z));
    });
    contact(s,.337f,.009f);
    float haze=window(65,105,117,152,s.t);
    for(int y=0;y<s.h&&haze>0;y++)for(int x=0;x<s.w;x++){
       int i=y*s.w+x;
       V r=s.cam.f.dir({(x-.5f*s.w)*2/s.cam.lens,-(y-.5f*s.h)*2/s.cam.lens,-1});
       float d=(3.35f-eye.z)/r.z;
       V p=eye+r*d;
       if(p.y<-1.01f||p.y>3||d*s.z[i]>1.01f)continue;
       float n=fbm(p.x*.98f+s.t*.041f,p.y*1.93f-s.t*.039f);
       float a=g(p.y,.09f,.76f+.23f*haze)*g(abs(p.x-.68f),3.12f+.057f*(s.t-95),1.32f);
       s.color[i]=mix(s.color[i],V(239,191,119),sat(.82f+n*1.96f)*haze*a*.76f);
    }
    print(s,.126f,.307f,3.49f,.052f);
}
}

