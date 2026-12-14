#include "linework.hpp"

// Dimensions are in hundreds of millimetres. The flywheel is behind the slide,
// its crankpin and the big end are on the same plane as the small end.
constexpr float wheelX=-2.36f, radius=2.08f, eccentric=1.3f, rod=4.36f;
constexpr float first=wheelX+rod-eccentric,last=wheelX+rod+eccentric;
const Ink iron{1,1},brass{2,.89f},bolt{3,.77f},flange{4,.92f},
          web{5,.88f},cut{6,.84f},cut2{7,.84f},slide{8,1},boss{9,1};
struct Kinematics{
    V center={wheelX,0,0},pin,journal; float theta;
    Kinematics(float t){
        float u=t/144;
        theta=.91f-4*PI*u+.395f*sinf(2*PI*u+.833f);
        pin=center+V{cosf(theta)*eccentric,sinf(theta)*eccentric,0};
        journal={pin.x+sqrtf(rod*rod-pin.y*pin.y),0,0};
    }
};
struct Engine:Model{
    void fastener(V p,float r,float q){
        cyl(p,p+Z*(r*.29f),r,brass,40);
        Frame old=f;f=old*roll(p,q);
        cyl(Z*(r*.29f),Z*(r*.66f),r*.858f,bolt,6);
        cyl(Z*(r*.66f),Z*(r*.719f),r*.387f,brass,32);
        f=old;
    }
    void wheel(const Kinematics &k){
        Frame old=f;f=roll({wheelX,0,-.393f},k.theta);
        turn({},Z,iron,{{-.48,1.797f},{-.48,2.04f},{-.44,radius},{-.031,radius},{0,2.05f},{0,1.81f},{-.035f,1.776f},{-.464f,1.776f},{-.48,1.797f}},196);
        turn({},Z,flange,{{0,1.889f},{0,1.983f},{.015f,1.983f},{.015f,1.889f},{0,1.889f}},196);
        for(int i=0;i<6;i++){
            float a=i*PI/3;Frame here=f;
            f=here*roll({},a);
            float g=i==0?.214f:.136f;
            // Tapered web with two wider end fillets.
            float p[][2]={{.28f,.245f},{.64f,g},{1.51f,g*.77f},{1.814f,.211f}};
            for(int j=0;j<3;j++){
                float x=p[j][0],r=p[j][1],y=p[j+1][0],s=p[j+1][1];
                for(int u:{-1,1}){
                    V n=Z*float(u);float z=-.233f+u*.113f;
                    quad(vertex({x,r,z},n),vertex({y,s,z},n),vertex({y,-s,z},n),vertex({x,-r,z},n),web);
                    plane({x,r*u,-.346f},{y-x,(s-r)*u,0},{0,0,.226f},web);
                }
            }
            cyl({1.606f,0,-.12f},{1.606f,0,-.087f},.058f,bolt,24);
            if(!i){
                cyl({eccentric,0,-.364f},{eccentric,0,-.037f},.337f,iron,72);
                cyl({eccentric,0,-.037f},{eccentric,0,.764f},.235f,brass,64);
            }
            f=here;
        }
        turn({},Z,boss,{{-.616f,0},{-.616f,.411f},{-.579f,.461f},{-.058f,.461f},{0,.414f},{0,0}},92);
        fastener({},.325f,0.f);
        f=old;
    }
    void bearings(){
        // The rails run behind the connecting rod. Four shoes embrace their ends.
        for(int u:{-1,1}){
            float y=u*.8f;
            cyl({.0f,y,-.206f},{4.f,y,-.206f},.109f,brass,60);
            for(float x:{0.f,4.f}){
                float s=x>0?-1:1;
                box({x,y,-.206f},{.358f,.567f,.909f},cut,.042f,2);
                box({x,y+u*.325f,-.203f},{.486f,.095f,.971f},flange);
                for(int k:{-1,1})fastener({x+k*.088f,y,.249f},.067f,0);
                V n={s,0,0},a={x,y,-.206f};
                cyl(a+n*.172f,a+n*.24f,.214f,flange,44);
                cyl(a+n*.24f,a+n*.312f,.154f,bolt,44);
                cyl(a-n*.171f,a-n*.279f,.126f,bolt,12);
            }
        }
        // Solid right-hand end stop and tapped adjuster.
        box({4,0,-.25f},{.244f,1.404f,.733f},cut,.021f);
        cyl({3.8f,0,-.25f},{4.662f,0,-.25f},.102f,brass,32);
        cyl({3.779f,0,-.25f},{3.854f,0,-.25f},.19f,flange,32);
        cyl({4.112f,0,-.25f},{4.297f,0,-.25f},.229f,iron,6);
        cyl({4.557f,0,-.25f},{4.697f,0,-.25f},.164f,iron,6);
        for(int u=0;u<5;u++){
            float x=4.308f+.05f*u;
            cyl({x,0,-.25f},{x+.015f,0,-.25f},.116f,bolt,18);
        }
    }
    void piston(const Kinematics &k){
        float x=k.journal.x;
        box({x,0,-.219f},{.564f,1.486f,.493f},slide,.037f);
        for(int u:{-1,1}){
            float y=u*.8f;
            turn({x,y,-.206f},X,slide,{{-.363f,.113f},{-.363f,.199f},{-.299f,.199f},{-.299f,.259f},{.299f,.259f},{.299f,.199f},{.363f,.199f},{.363f,.113f}},52);
            for(int s:{-1,1}){
                cyl({x+.209f*s,y,-.206f},{x+.245f*s,y,-.206f},.272f,brass,48);
                fastener({x+.142f*s,.422f*u,.029f},.073f,PI*.5f);
            }
        }
        cyl(k.journal,k.journal+Z*.335f,.257f,boss,56);
    }
    void pitman(const Kinematics &k){
        V a=k.pin+Z*.432f,b=k.journal+Z*.432f;
        V u=unit(b-a),v=cross(Z,u);
        Frame old=f;f={a,u,v,Z};
        box({rod*.5f,0,0},{rod-.25f,.325f,.178f},iron,.039f);
        for(int j:{-1,1}){
            box({rod*.5f,j*.141f,.095f},{rod-.492f,.056f,.102f},flange,.021f);
            V p={j>0?rod:0,0,0};
            cyl(p-Z*.148f,p+Z*.154f,.326f,boss,68);
            cyl(p+Z*.154f,p+Z*.191f,.236f,brass,60);
            fastener(p+Z*.191f,.159f,j*PI*.183f);
        }
        f=old;
    }
    void construct(const Kinematics& k){
        wheel(k);bearings();piston(k);pitman(k);
    }
};

// Witness lines, long-short centre marks and hidden edges live in the same
// coordinate frame as the castings. Hidden arcs are depth tested in reverse.
struct Draft:Drawing {
    using Drawing::Drawing;
    void rule(V p,V q,float weight=1,float alpha=1,int dash=0,bool concealed=false,float phase=0){
       V a=paper.lens.project(p),b=paper.lens.project(q);
       float r=.5f*weight*w/1024.f;
       float L=len(q-p);int n=max(1,int(ceilf(L*paper.lens.scale/(aa*.366f))));
       for(int i=0;i<=n;i++){
           float t=i/float(n),s=L*t+phase;
           if(dash==1&&fmodf(s,.165f)>.092f)continue;
           if(dash==2){float d=fmodf(s,.422f);if(d>.263f&&(d<.324f||d>.355f))continue;}
           V xy=mix(a,b,t);
           if(xy.x<0||xy.y<0||xy.x>=paper.w||xy.y>=paper.h)continue;
           if(concealed&&paper.d[int(xy.y)*paper.w+int(xy.x)]<xy.z+.016f)continue;
           stamp(guide,xy.x/aa,xy.y/aa,r,alpha);
       }
    }
    void circle(V c,float r,float weight,float alpha,int dash=0,bool concealed=false){
        int n=ceilf(PI*r*73)+32;
        for(int i=0;i<n;i++){
            float a=2*PI*i/n,b=2*PI*(i+1)/n;
            rule(c+V{cosf(a)*r,sinf(a)*r,0},c+V{cosf(b)*r,sinf(b)*r,0},weight,alpha,dash,concealed,r*a);
        }
    }
    void crosshair(V c,float r){
        for(V n:{X,Y})rule(c-n*r,c+n*r,.956f,.849f,2);
    }
    // Single-stroke draughtsman's numerals. Each label is laid out on its own
    // measured axis and rotates with the dimension bar.
    void digit(int n,V c,V dx,V dy,float size=1){
        auto at=[&](float x,float y){return c+(dx*(x-.3f)+dy*(y-.5f))*size;};
        auto stroke=[&](float x,float y,float u,float v){
            rule(at(x,y),at(u,v),1.53f,.96f);
        };
        auto arc=[&](float x,float y,float r,float a,float b){
            for(int i=0;i<20;i++){
               float u=a+(b-a)*i/20.f,v=a+(b-a)*(i+1)/20.f;
               stroke(x+r*cosf(u),y+r*sinf(u),x+r*cosf(v),y+r*sinf(v));
            }
        };
        if(n==0){arc(.3f,.7f,.3f,0,PI);arc(.3f,.3f,.3f,PI,2*PI);for(float x:{0.f,.6f})stroke(x,.3f,x,.7f);}
        if(n==1){stroke(.122f,.775f,.34f,1);stroke(.34f,1,.34f,0);}
        if(n==2){arc(.3f,.7f,.3f,PI,-.702f);stroke(.529f,.506f,0,0);stroke(0,0,.6f,0);}
        if(n==4){stroke(.455f,1,0,.31f);stroke(0,.31f,.63f,.31f);stroke(.455f,.735f,.455f,0);}
        if(n==6){arc(.3f,.3f,.3f,0,2*PI);stroke(0,.3f,.032f,.7f);arc(.31f,.719f,.279f,PI,.524f);}
    }
    void dimension(V a,V b,float offset,int label){
        V u=unit(b-a),v=cross(Z,u);
        float side=offset>=0?1:-1;
        for(V c:{a,b})rule(c+v*(.103f*side),c+v*(offset+.097f*side),.89f,.803f);
        V p=a+v*offset,q=b+v*offset,m=(p+q)*.5f;
        for(int s:{-1,1}){
            V x=s>0?q:p;
            rule(x,m+u*(s*.357f),1.08f,.934f);
            for(int j=-2;j<=2;j++)rule(x,x-u*(s*.155f)+v*(j*.013f),.99f,.974f);
        }
        for(int i=1;i>=-1;i--){digit(label%10,m+u*(.169f*i),u,v,.171f);label/=10;}
    }
    void annotate(const Kinematics& k){
        V zero=k.center+Z*.581f, a={first,0,.063f},b={last,0,.063f};
        rule({-4.889f,0,.625f},{5.026f,0,.625f},1,.80f,2);
        rule(zero-Y*2.367f,zero+Y*2.367f,.946f,.774f,2);
        circle(zero,eccentric,.884f,.66f,2);
        circle(k.center-Z*.871f,radius,.97f,.73f,1,true);
        circle(k.center-Z*.871f,1.776f,.97f,.664f,1,true);
        circle(k.center-Z*.968f,.415f,.947f,.628f,1,true);
        rule(k.pin+Z*.649f,k.journal+Z*.649f,.95f,.797f,2);
        rule(k.pin+Z*.659f,zero,.963f,.706f,2);
        for(V p:{k.pin,k.journal})crosshair(p+Z*.744f,.455f);
        for(float sy:{-.8f,.8f}){
           rule({-.441f,sy,.319f},{4.412f,sy,.319f},.888f,.707f,2);
           for(int s:{-1,1}){
               float y=sy+.109f*s;
               rule({0,y,-.206f},{4,y,-.206f},1.1f,.715f,1,true);
           }
        }
        for(V p:{a,b})rule(p-Y*1.296f,p+Y*1.456f,.848f,.667f,2);
        dimension(k.center+V{0,-radius,-.414f},k.center+V{0,radius,-.414f},2.735f,416);
        dimension(V{0,-1.193f,.32f},V{4,-1.193f,.32f},-.737f,400);
        dimension(V{4.272f,-.8f,.19f},V{4.272f,.8f,.19f},-.948f,160);
        dimension(a+Y*1.15f,b+Y*1.15f,.833f,260);
        // A moving witness beneath a scale fixed between the two limit lines.
        for(int i=0;i<=52;i++){
            float x=first+i*.05f,r=i%10==0||i==52?.144f:i%2==0?.088f:.053f;
            rule({x,1.558f,.063f},{x,1.558f-r,.063f},i%10==0?1.37f:.93f,.799f);
        }
        rule({first,1.558f,.063f},{last,1.558f,.063f},1,.82f);
        V pt={k.journal.x,1.441f,.063f};
        for(int i=-5;i<=5;i++)rule(pt,pt+V{i*.014f,-.13f,0},1,1);
        rule(pt,pt-Y*.375f,1.29f,1);
    }
};

float grid(float x,float spacing,float pix){
   float u=fabsf(x-spacing*roundf(x/spacing));
   return sat(.854f-u/pix);
}
unsigned hash(unsigned q){q^=q>>16;q*=0x7feb352dU;q^=q>>15;q*=0x846ca68bU;q^=q>>16;return q;}
void print(int w,int h,float t,unsigned char* dst){
    Kinematics k(t);Engine engine;engine.construct(k);
    int aa=w>700?4:6;
    Draft art(w,h,aa,{-.044f,.023f,-.13f},{-.184f,.176f,1},12.04f);
    art.paper.draw(engine);
    art.trace(2.391f,1.787f,1.35f);art.annotate(k);
    auto &l=art.paper.lens;
    float pixel=aa/l.scale;
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        V p=l.at((x+.5f)*aa,(y+.5f)*aa,0);
        V board=p-l.dir*((p.z+1.38f)/l.dir.z);
        float small=max(grid(board.x,.2f,pixel),grid(board.y,.2f,pixel));
        float big=max(grid(board.x,1.f,pixel),grid(board.y,1.f,pixel));
        int i=y*w+x,j=(y*aa+aa/2)*art.paper.w+x*aa+aa/2;
        bool solid=art.paper.d[j]!=emptyZ;
        float grain=((hash(i)&65535)/65535.f-.5f)*3;
        float density=1.02f-.065f*(sq(2.f*x/w-1)+sq(2.f*y/h-1));
        V base=V{14,72,145}*density+ONE*grain;
        V paper=base+V{64,127,143}*((.115f*small+.085f*big)*(solid?.304f:1));
        if(solid){
            int type=art.paper.col[j].c;
            paper=paper+V{3,9,11}*(.56f+.5f*art.paper.norm[j].y);
            if(type==6||type==7){
                V u=l.at((x+.5f)*aa,(y+.5f)*aa,art.paper.d[j]);
                paper=paper+V{84,113,123}*(.78f*grid(u.x+u.y,.082f,1.38f*pixel));
            }
        }
        paper=mix(paper,V{204,241,255},art.guide[i]);
        writePixel(dst+i*3,mix(paper,V{247,253,249},art.heavy[i]));
    }
}
int main(int argc,char**argv){return movie(argc,argv,print);}
