#pragma once
enum Material {stock=1,leaf,carrier,bronze,iron,ebony};
// A single tool profile drives the raised relief, the shallow recess
// pressed in the paper and the open spaces in the peeling metal.
struct Swallow {
    struct Edge {V a,b;};
    vector<Edge> edges;
    V last;
    void move(float x,float y){last={x*1.167f,y*.911f,0};}
    void arc(float x1,float y1,float x2,float y2,float x3,float y3){
        V a=last,b=V{x1*1.167f,y1*.911f,0},c=V{x2*1.167f,y2*.911f,0},d=V{x3*1.167f,y3*.911f,0};
        for(int i=1;i<=23;i++){
            float s=i/23.f,t=1-s;
            V p=a*(t*t*t)+b*(3*t*t*s)+c*(3*t*s*s)+d*(s*s*s);
            edges.push_back({last,p});last=p;
        }
    }
    Swallow(){
        // Bill, forehead and nape.
        move(1.016f,.192f);
        arc(.97f,.212f,.88f,.222f,.846f,.226f);
        arc(.77f,.34f,.679f,.34f,.55f,.297f);
        arc(.435f,.256f,.39f,.237f,.32f,.27f);
        // Swept far wing, incised primary feathers.
        arc(.208f,.667f,-.14f,1.059f,-.824f,1.169f);
        arc(-.68f,1.091f,-.495f,.94f,-.37f,.754f);
        arc(-.44f,.82f,-.493f,.842f,-.559f,.862f);
        arc(-.434f,.731f,-.372f,.624f,-.317f,.514f);
        arc(-.34f,.55f,-.408f,.584f,-.45f,.597f);
        arc(-.353f,.466f,-.314f,.266f,-.108f,.137f);
        // Two long, tapered streamers.
        arc(-.393f,.099f,-.821f,.174f,-1.087f,.312f);
        arc(-.907f,.155f,-.721f,.041f,-.609f,-.038f);
        arc(-.728f,-.173f,-.956f,-.498f,-1.109f,-.638f);
        arc(-.744f,-.396f,-.413f,-.221f,-.151f,-.191f);
        // The near wing curls down and back.
        arc(-.252f,-.336f,-.268f,-.476f,-.359f,-.612f);
        arc(-.291f,-.575f,-.246f,-.516f,-.22f,-.485f);
        arc(-.252f,-.618f,-.354f,-.759f,-.462f,-.892f);
        arc(-.391f,-.873f,-.305f,-.802f,-.257f,-.737f);
        arc(-.333f,-.88f,-.425f,-1.041f,-.628f,-1.161f);
        arc(-.111f,-1.052f,.282f,-.662f,.391f,-.084f);
        arc(.676f,-.04f,.756f,.042f,.852f,.151f);
        arc(.879f,.158f,.971f,.183f,1.016f,.192f);
        // Narrow engraved channels stay clear of the foil.
        move(.194f,.243f);
        arc(.113f,.56f,-.172f,.877f,-.53f,1.f);
        arc(-.148f,.796f,.065f,.453f,.138f,.208f);
        arc(.154f,.153f,.208f,.178f,.194f,.243f);
        move(.269f,-.148f);
        arc(.226f,-.531f,-.03f,-.858f,-.378f,-1.028f);
        arc(-.051f,-.805f,.14f,-.451f,.219f,-.121f);
        arc(.228f,-.083f,.274f,-.096f,.269f,-.148f);
        move(-.364f,-.046f);
        arc(-.154f,-.104f,.212f,-.086f,.464f,.045f);
        arc(.163f,-.036f,-.107f,-.04f,-.364f,-.046f);
        move(.776f,.209f);
        for(int i=1;i<=30;i++){
            float a=2*PI*i/30;
            V p={.744f*1.167f+.032f*1.167f*cosf(a),.209f*.911f+.032f*1.167f*sinf(a),0};
            edges.push_back({last,p});last=p;
        }
    }
};
struct Die {
    static constexpr int N=510,M=408;
    static constexpr float step=1.f/174;
    vector<float> d;
    static V sample(int i,int j){return {step*(i-N/2),step*(j-M/2),0};}
    float at(int i,int j)const{return d[clamp(i,0,N)+clamp(j,0,M)*(N+1)];}
    float height(int i,int j)const{return -.018f*(1-smooth(at(i,j),-.022f,.012f));}
    Die():d((N+1)*(M+1),.052f){
        Swallow art;
        for(int j=0;j<=M;j++){
            float y=sample(0,j).y;
            vector<float> cuts;
            for(auto e:art.edges){
                V a=e.a,b=e.b;
                if((a.y>y)!=(b.y>y))cuts.push_back(a.x+(b.x-a.x)*((y-a.y)/(b.y-a.y)));
                if(y<min(a.y,b.y)-.05f||y>max(a.y,b.y)+.05f)continue;
                V ab=b-a;float inv=1/max(1.e-12f,dot(ab,ab));
                int x0=max(0,int(floorf((min(a.x,b.x)-.055f)/step+N*.5f)));
                int x1=min(N,int(ceilf((max(a.x,b.x)+.055f)/step+N*.5f)));
                for(int i=x0;i<=x1;i++){
                    V ap=sample(i,j)-a;
                    float dst=len(ap-ab*sat(dot(ap,ab)*inv));
                    auto &v=d[i+j*(N+1)];v=min(v,dst);
                }
            }
            std::sort(cuts.begin(),cuts.end());int k=0;
            for(int i=0;i<=N;i++){
                while(k<int(cuts.size())&&cuts[k]<sample(i,j).x)k++;
                if(k%2)d[i+j*(N+1)]*=-1;
            }
        }
    }
    struct Point {Vertex a;float side;};
    static Vertex cut(Point a,Point b){
        float k=a.side/(a.side-b.side);
        return {mix(a.a.p,b.a.p,k),unit(mix(a.a.n,b.a.n,k))};
    }
    static void split(Model& m,Point a,Point b,Point c,int inner,int outer){
        bool x=a.side<=0,y=b.side<=0,z=c.side<=0;
        if(x==y&&x==z){
            int ink=x?inner:outer;
            if(ink)m.triangles.push_back({a.a,b.a,c.a,ink});return;
        }
        if(x==y){auto k=a;a=c;c=b;b=k;}
        else if(x==z){auto k=a;a=b;b=c;c=k;}
        bool inside=a.side<=0;
        int one=inside?inner:outer,two=inside?outer:inner;
        Vertex ab=cut(a,b),ac=cut(a,c);
        if(one)m.triangles.push_back({a.a,ab,ac,one});
        if(two)m.quad(ab,b.a,c.a,ac,two);
    }
    template<class Fn> void shape(Model& m,int inner,int outer,Fn samplePoint)const{
        vector<Point> old(N+1);
        for(int j=0;j<=M;j++){
            Point left={},prev={};
            for(int i=0;i<=N;i++){
                Point p={samplePoint(i,j),at(i,j)},up=old[i];
                if(i&&j){
                    split(m,left,p,up,inner,outer);
                    split(m,left,up,prev,inner,outer);
                }
                prev=up;left=old[i]=p;
            }
        }
    }
    Model impression()const{
        Model card;
        card.triangles.reserve(470000);
        constexpr float x=2.179f,y=1.379f;
        card.box({0,0,-.078f},{2*x,2*y,.098f},stock,.009f,4);
        float a=N*step*.5f,b=M*step*.5f;
        for(float s:{1.f,-1.f}){
            float edge=s>0?a:-x;
            card.box({edge+(x-a)*.5f,0,-.017f},{x-a,2*y,.034f},stock);
            float end=s>0?b:-y;
            card.box({0,end+(y-b)*.5f,-.017f},{2*a,y-b,.034f},stock);
        }
        shape(card,leaf,stock,[&](int i,int j){
           V p=sample(i,j)+Z*height(i,j);
           V n=unit({height(i-1,j)-height(i+1,j),height(i,j-1)-height(i,j+1),2*step});
           return card.vertex(p,n);
        });
        return card;
    }
};
