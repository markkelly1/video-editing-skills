#include "rider.hpp"
// One angular lattice for the laser and an independent lens for the audience.
// The scanner raster stores nearest depth and reflectivity only.
struct Sweep {
    Film& f; Film& scan; float t;
    Town town{scan}; Bicycle bike{town,t};
    float tramX=-1.422f+.924f*t+.841f*t*t;
    void deposit(V p,V c,float r){
        Screen a=f.project(p);if(a.q<=0)return;
        float x=a.x,y=a.y;
        if(x<0||y<0||x>=f.W||y>=f.H)return;
        float d=r*f.H/576.f;
        int x0=max(0,(int)floorf(x-d-.5f)),x1=min(f.W-1,(int)ceilf(x+d+.5f));
        int y0=max(0,(int)floorf(y-d-.5f)),y1=min(f.H-1,(int)ceilf(y+d+.5f));
        for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){
            float ds=sq(j+.5f-y)+sq(i+.5f-x);
            if(ds>sq(d+.58f))continue;
            float q=sat(d+.52f-sqrtf(ds));
            Pixel& k=f.pix[j*f.W+i];
            if(a.q>k.q){k.q=a.q;k.c=mix(k.c,c,q);}
            else k.c+=c*(.29f*q);
        }
    }
    void lidar(){
        Lens& l=scan.cam;
        float azimuth=-.94f+1.88f*fract(.32f+t*.552f);
        // Scan equal elevation rings. The spacing on the road opens as range increases.
        for(int j=-253;j<223;j++){
            float el=j*.00432f,tanEl=tanf(el);
            for(int i=-466;i<=466;i++){
                unsigned key=(j+313)*72687u+i+706;
                float az=(i+.36f*(rnd(key+3)-.5f))*.00246f;
                float x=l.cx+l.fx*tanf(az);
                float y=l.cy-l.fx*(tanEl+.00157f*(rnd(key+5)-.5f))/cosf(az);
                if(x<0||x>=scan.W||y<0||y>=scan.H)continue;
                Pixel k=scan.pix[int(y)*scan.W+int(x)];
                if(k.q<=0)continue;
                float z=1/k.q;
                V ray=l.ray(x,y);
                V p=l.eye+ray*(z+.032f*(rnd(key+11)-.5f));
                float range=len(p-l.eye),amplitude=.724f+.529f*rnd(key+7);
                float pulse=bell((az-azimuth)*22.f);
                float far=s(8.6f,19.5f,range);
                V c=k.c;float power=luma(c);
                float dotR=.927f+.123f*sat(power)+.235f*(rnd(key+9)-.5f);
                // Encode return height and range independently of the sensor's reflectance classes.
                
                V thermal=mix(mix(V(.095f,.31f,1.31f),V(.13f,1.23f,1.06f),s(-.01f,1.47f,p.y)),V(1.46f,.48f,.076f),s(1.72f,4.94f,p.y));
                float loss=.046f+.187f*far;
                if(rnd(key+193)<loss)continue;
                c=mix(c,thermal*power,.13f+.59f*far);
                c*=amplitude*(1.f-.56f*far);
                if(p.y<.035f && power<.44f){
                    c=V(.146f,.347f,.847f)*(.53f+.44f*wave(p.z*3+1.2f*p.x))*(.72f+.25f*rnd(key+831u));
                    dotR*=.94f;
                }
                if(power<.104f)c*=.43f;
                c+=V(.31f,.74f,.89f)*pulse*(.13f+.67f*power);
                deposit(p,c,dotR);
            }
        }
    }
    void draw(){
        float cut=s(1.27f,3.12f,t),in=s(1.92f,5.26f,t);
        V focus=mix(V{tramX+.24f,2.055f,0},bike.P+V(-.224f,.962f,0),cut);
        V eye=mix(V{6.71f+.43f*t,3.634f,-10.337f},bike.P+V(1.51f-2.24f*in,2.77f-1.48f*in,-11.41f+7.322f*in),cut);
        f.aim(eye,focus,1.522f+.138f*in-.094f*bell((t-2.13f)*3.52f));
        V sensor=mix(V{5.70f,2.078f,-8.76f},bike.P+V{.87f-1.114f*in,2.014f-.895f*in,-9.17f+5.404f*in},cut);
        scan.aim(sensor,{focus.x,sensor.y,focus.z},.573f);
        town.city();town.tram(tramX);bike.make();
        f.sky([&](V d,int,int){return V(.002f,.009f,.024f)+V(.001f,.018f,.029f)*bell(d.y*3.4f);});
        lidar();
    }
};
int main(int argc,char** argv){
    if(argc!=6)return 2;
    int W=atoi(argv[2]),H=atoi(argv[3]),first=atoi(argv[4]),n=atoi(argv[5]);
    for(int frame=first;frame<first+n;frame++){
        Film f(W,H,2),scan(3100,1720,1);
        Sweep{f,scan,frame/24.f}.draw();
        f.read();f.glow(.15f,.59f,2);f.glow(.21f,.35f,7);
        f.print(frame,.001f,.39f);
    }
}
