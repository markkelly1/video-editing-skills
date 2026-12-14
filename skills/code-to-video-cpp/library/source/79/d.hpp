#pragma once
namespace d{
using namespace actors;
constexpr V stock=rgb(0xfff6dd),ultra=rgb(0x1545da),rose=rgb(0xff2275),plum=rgb(0x351382);
struct Pose{
    float t,down,press,release,beat,swing;
    Frame head,cup;
    Pose(float frame):t(frame){
        down=S(11,61,t);press=window(37,63,74,90,t);
        release=S(70,102,t);
        float b=pos(t-55);
        beat=S(50,63,t)*sn((t-55)*.224f)*(.48f+.52f*expf(-.026f*b));
        swing=.10f*sn(.071f*t)+.68f*S(47,59,t)*sn((t-55)*.193f)*expf(-.0094f*b)+.22f*S(102,118,t)*sn(.239f*(t-105));
        head=pose({0,4*beat-3*press,5*beat},-.018f-.17f*S(81,129,t),-.053f+.152f*press-.114f*S(72,110,t)+.068f*beat,.07f*press-.035f*beat);
        cup=head.child(pose({-110-37*(1-down)+3*press,-8+33*(1-down),-10-50*(1-down)},-.18f*(1-down)-.075f,.22f*(1-down),-.19f*(1-down)));
    }
};
void coiffure(Stage&s,float t){
    // Sweep the locks in the same direction as the skull, then let the tips uncurl.
    s.egg({1,39,-35},{90,87,85},gray(15),HAIR,56,36);
    s.egg({5,7,-96},{86,95,60},gray(22),HAIR,46,30);
    s.egg({-26,76,20},{51,41,52},gray(11),HAIR,48,26);
    for(int j=0;j<22;j++){
        float f=j/21.f;
        V root(-72+108*f,26+55*f,22+20*f);
        vector<V> path={root,{-91+109*f,63+63*f,64-f*18},{-95+97*f,116+51*f,4-f*36},{-81+90*f,91+43*f,-93-f*37},{-60+89*f,50+13*f,-116-f*7}};
        sweep(s,42,12,HAIR,gray(13+7*(j%4)),[&](float u){return cat(path,u);},[&](float u){
            float r=(10+6*sn(pi*u))*sqrt(sat(min(12*u,8*(1-u))));return V(r*.83f,r);},X);
        for(int k=0;k<2;k++)s.tube(34,5,HAIR,gray(k?74:127),[&](float u){
            return cat(path,u)+V(-13.4f-k,5+3*sn(pi*u),1+k*3.f);
        },[&](float u){return (.53f+.45f*k)*sn(pi*u);});
    }
    for(int j=0;j<20;j++){
        float a=j*.78f,r=17+j*1.86f;
        vector<V> path={{-12,63,-102},{-12+r*cs(a),47+r*sn(a),-157},{-45+r*cs(a+2),7+r*sn(a+2),-170},
            {-18+r*cs(a+4),-47+14*sn(a-1),-155+r*sn(a+4)},{-6+r*cs(a+7),-94+16*cs(a),-172+r*sn(a+7)+14*sn(t*.1f+a*.3f)},
            {-31+r*cs(a+8),-237,-229+r*sn(a+9)+21*sn(.099f*t+a*.3f)}};
        s.tube(45,10,HAIR,gray(21+9*(j%6)),[&](float u){return cat(path,u);},[&](float u){return 13+6*sn(pi*u);});
    }
    for(int n=0;n<10;n++)s.tube(40,6,HAIR,gray(39+n*7),[&](float u){
        return cubic(V(-67,11,8),V(-91,39+n*3.f,92),V(-82-n*.9f,129+n*2.f,13),V(-48,111,-125),u);
    },[&](float u){return .86f*sn(pi*u);});
}
void jewel(Stage&s,const Pose&p){
    // Openwork pendant hanging from its own pivot, with delayed smaller pendulums.
    V pivot={-89,-28,-4};
    rod(s,{-76,-28,-4},pivot,4,gray(13),METAL);
    s.egg(pivot,{4.8f,6,6},gray(3),METAL);
    Local pendant(s,pose(pivot,0,p.swing));
    rod(s,{0,0,0},{0,-28,0},2,gray(10),METAL);
    for(int j=0;j<4;j++)s.egg({0,-7-j*4.f,0},{2.9f,3.3f,3.5f},gray(40+j*12),METAL,13,8);
    V ctr={0,-42,0};
    for(float r:{18.f,14.7f})band(s,ctr,Y*r,Z*r,r>16?1.96f:.82f,gray(8),METAL,56);
    Local drop(s,pose(ctr,0,-.28f*sn(p.t*.225f)));
    s.grid(32,12,METAL,gray(2),23,47,[&](float u,float v){
        float r=11.8f*sin(pi*v)*(1.35f-v);return V(r*.52f*cs(tau*u),14-25*v,r*sn(tau*u));},true);
    s.egg({-5,1,1},{1.3f,4,1.9f},bone,GLINT);
    for(int j=-2;j<=2;j++){
        V a={0,-16.f+1.12f*sq(j),j*4.7f};
        V b=a+pitch(V(0,-17+4*abs(j),0),-.34f*sn(p.t*.21f-j*.12f));
        rod(s,a,b,.78f,gray(7),METAL,7);
        s.egg(b,{2,3,2},gray(6),METAL,10,6);
    }
}
void portrait(Stage&s,const Pose& p){
    float t=p.t;
    Local head(s,p.head);
    Player m{s,{},(V){}};
    m.gaze={-191-620*S(82,94,t)+387*S(128,139,t),9-431*window(1,29,51,79,t)+382*S(84,97,t),1104};
    m.makeup=1.39f;m.age=0;m.leanness=.53f;m.skin=gray(228);m.flush=gray(171);m.rouge=gray(67);
    m.brow=gray(4);m.sclera=bone;m.iris=gray(44);m.bridge=.78f;
    m.blink=max(g(t,25,2.8f),window(46,60,75,87,t)+g(t,122,2.7f));
    m.arch=.14f+.13f*p.beat;m.aside=-.86f*window(69,91,103,127,t);
    m.smile=.04f+.68f*S(85,125,t);m.pout=.17f*S(39,53,t)*(1-S(72,105,t));m.open=.84f;
    m.head();
    // Makeup follows the curved cheek and temple.
    for(int j=0;j<16;j++){
        float x=-(28+23*noise(j,1)),y=-14+13*noise(j,2);
        float r=.41f+.66f*noise(j,3);
        s.egg(m.front(x,y,.01f),{r,r,r},gray(69),LINE,7,5);
    }
    s.egg(m.front(-43,-37,.2f),{1.7f,1.9f,1.7f},gray(5),LINE,10,6);
    s.grid(54,22,FACE,[&](float u,float v){
        float a=tau*u,r=32+25*sq(1-v)+11*v+4*sn(3*a+v)*sn(v*pi);
        return Point({r*sn(a),-168+122*v,r*cs(a)-26+14*v},gray(208-71*v));},true);
    for(int j=0;j<10;j++)band(s,{0,-120-4.f*j,-28},X*(56+2*j),Z*(49+j*2),3.35f,gray(j%2?43:225),CLOTH,42);
    s.egg({-14,-191,-26},{178,56,97},gray(20),CLOTH,42,22);
    coiffure(s,t);
    jewel(s,p);
}
void headset(Stage&s,const Pose&p){
    Frame mount=p.cup;
    V high=p.head({0,165,-23-(1-p.down)*26});
    auto loop=[&](float u){
        return cubic(mount({7,26,0}),mount({15,127,0}),high-X*86,high,u);
    };
    sweep(s,52,10,SILK,gray(24),loop,[&](float u){return V(6.1f,14);},Z);
    for(float k:{-1.f,1.f})s.tube(48,7,SILK,gray(41),[&](float u){return loop(u)+Z*(k*13);},1.72f);
    Local fit(s,mount);
    band(s,{16,0,0},Y*54,Z*48,13.6f,gray(42),SILK,72,18);
    s.egg({0,0,0},{25,64,60},gray(76),SILK,72,40);
    rod(s,X*7,X*-12,58,gray(23),SILK,80,60);
    for(float r:{60.f,53.f,49.f,41.f,36.f})
        band(s,X*(-13-(60-r)*.49f),Y*(r*1.03f),Z*r,r==53?2.8f:1.64f,gray(7),SILK,82);
    for(int i=-5;i<=5;i++)for(int j=-5;j<=5;j++){
        float y=5.9f*i,z=6.6f*j+3.3f*(abs(i)%2);
        if(rad(y,z)>31)continue;
        s.egg({-25*sqrt(pos(1-sq(y/64)-sq(z/60))),y,z},{.89f,1.41f,1.41f},gray(14),SILK,9,5);
    }
    rod(s,{-6,-48,-22},{-6,-76,-27},5.2f,gray(18),SILK,12,3.2f);
    s.tube(55,9,SILK,gray(7),[&](float u){
        return cubic(V(-6,-76,-27),V(-2,-108,-31),V(33,-146,-6+19*p.beat),V(46,-218,21),u);
    },2.3f);
}
void hand(Stage&s,const Pose&p){
    if(p.t>111)return;
    Local root(s,p.cup.child(pose({-2-32*p.release,-212*p.release,-28*p.release},-.17f*p.release,.55f*p.release,-.12f*p.release)));
    sweep(s,48,30,FACE,gray(212),[&](float u){
        return cat(vector<V>{{23,-235,-64},{-17,-145,-52},{-44,-83,-36},{-44,-52,-23},{-40,-31,-14},{-39,-19,-10}},u);
    },[&](float u){
        return cat(vector<V>{{25,36},{21,30},{17,25},{17,37},{14,37},{6,28}},u);
    },Z);
    for(int i=0;i<4;i++){
        float h[]={40,46,36,27};
        float z=-29+16.f*i,y=h[i]+2*p.press;
        float x=-sqrt(pos(1-sq(y/66)-sq((z+7)/61)))*26-5;
        float lean=3*sn(.074f*p.t+i)+i*1.8f;
        float w=8.6f-i*.49f;
        vector<V> finger={{-43,-42,z-7},{-40,-20,z},{-35,4,z+lean},{x-7,y-16,z+lean+3},{x,y-4,z+lean+6},{x+5,y+3,z+lean+7}};
        digit(s,finger,w,gray(221));
        s.egg({x-9.1f,y-6,z+lean+4.9f},{1.84f,6.3f,4.1f},gray(55),LIPS,16,10,pose({},.17f,.22f,-.49f));
    }
    s.egg({-40,-50,-47},{15,23,17},gray(205),FACE,16,12);
    digit(s,{{-41,-68,-34},{-46,-54,-48},{-41,-36,-61},{-22,-19,-70},{-2,-12,-68}},11,gray(218));
}
void run(Stage&s){
    Pose p(s.t);
    float t=s.t,k=S(0,143,t);
    s.cam=View(s.W,s.H,{-470+13*k,9-16*k,93+109*k},{-24,-12-3*k,-58+58*S(2,102,t)},1.015f+.047f*k,{.06f,1,.02f});
    s.shadows(1240,{-318,582,561},{-29,7,0},2.92f);
    portrait(s,p);
    hand(s,p);
    s.raster<true>();s.raster<false>();
    struct Plate{float b=0,r=0,z=0,protect=0;};
    vector<Plate> a(s.W*s.H);
    for(int y=0;y<s.H;y++)for(int x=0;x<s.W;x++){
        int i=x+y*s.W;auto h=s.hits[i];if(h.t<0)continue;
        auto q=s.surface(h);
        float key=pos(dot(q.n,unit(s.light.f.p-q.p))),lit=(.49f+.57f*key)*(.84f+.16f*s.visibility(q.p,.57f));
        float b=sat((1-q.c.x*lit/248)*1.12f);
        if(q.mat==HAIR)b=.62f+.36f*sat(1-q.c.x/152.f)-.21f*sq(key);
        if(q.mat==METAL)b=.999f;
        if(q.mat==GLINT)b=0;
        if(q.mat==EYE)b=S(194,62,luma(q.c));
        if(q.mat==FACE)b=sat((b-.18f)*1.27f+.24f*S(.34f,.02f,dot(q.view,q.n)));
        if(q.mat==LASH)b=.99f;
        if(q.mat==LIPS){a[i].r=.94f;b=.18f;}
        b=max(b,crease(s,x,y,.008f,3)*.76f);
        a[i].b=b;a[i].z=h.depth;
        a[i].protect=(q.mat==METAL)?1.f:0.f;
    }
    // Give the moving filigree a narrow unprinted keyline on the blue drum.
    int halo=max(1,int(s.W*.0038f));
    for(int y=halo;y<s.H-halo;y++)for(int x=halo;x<s.W-halo;x++){
        int i=x+s.W*y;
        if(!a[i].protect&&(a[i-halo].protect||a[i+halo].protect||a[i-halo*s.W].protect||a[i+halo*s.W].protect))a[i].b*=.055f;
    }
    resetGeometry(s);headset(s,p);s.raster<false>();
    s.color.assign(s.w*s.h,{});
    int dx=max(1,int(s.W*.0024f+.5f)),dy=max(1,int(s.W*.0011f+.5f));
    for(int y=0;y<s.H;y++)for(int x=0;x<s.W;x++){
        int i=x+y*s.W,j=clamp(x-dx,0,s.W-1)+clamp(y+dy,0,s.H-1)*s.W;
        float r=a[j].r,b=a[i].b;
        auto h=s.hits[j];
        bool crossed=h.t>=0&&h.depth>a[j].z;
        if(crossed){
            auto q=s.surface(h);
            float lambert=pos(dot(q.n,unit(V(-.75f,.74f,.24f))));
            r=1-sat(q.c.x*(.41f+.79f*lambert)/153);
            r=max(r,crease(s,x-dx,y+dy,.006f,3)*.87f);
            if(s.control)b=0;else if(!a[i].protect)b*=.39f;
        }
        // Fibrous paper, a separate stochastic threshold for each drum, and dry heavy edges.
        float xw=x*1024.f/s.W,yw=y*1024.f/s.W;
        float grain=randpm(x,y,31),fib=randpm(x/6,y,2),dry=randpm(x/2,y/2,71);
        float edge=abs(a[i].b-a[clamp(x+4,0,s.W-1)+y*s.W].b);
        float starve=1-.18f*edge*pos(dry+.31f);
        b=sat(b+.38f*(randpm(x,y,1)+.61f*dry)*sqrt(pos(b*(1-b))))*starve;
        r=sat(r+.43f*(randpm(x,y,2)+.58f*randpm(x/2,y/2,18))*sqrt(pos(r*(1-r))))*(1-.086f*pos(fib-.4f));
        V ink=mix(mix(stock,ultra,b),mix(rose,plum,b),r);
        ink+=gray(8*grain+7*dry+4*fib+2*randpm(int(xw/11),int(yw/6)));
        s.color[x/s.ss+(y/s.ss)*s.w]+=ink*(1.f/(s.ss*s.ss));
    }
}
}
