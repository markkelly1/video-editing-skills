#pragma once
struct Forest:Model{
    void pine(V root,float h,float r,int tone,unsigned seed){
        cyl(root,root+Y*h,r*.042f,tone,5,.00072f);
        for(int j=0;j<17;j++){
            float u=.085f+.052f*j;
            float reach=r*powf(1-u,.685f)*(.514f+.703f*random01(seed+j*9));
            float phase=random01(seed+j*11)*PI;
            for(int i=0;i<5;i++){
                float a=phase+2*PI*i/5;
                V dir=X*cosf(a)+Z*sinf(a),n=cross(Y,dir);
                V c=root+Y*(u*h);
                float length=reach*(.578f+.49f*random01(seed+77*i+j));
                V tip=c+dir*length-Y*(h*(.012f+.077f*random01(seed+i*7+j)));
                V mid=mix(tip,c,.27f);
                V crown=c+Y*(h*(.046f+.047f*(1-u)));
                V side=mid+n*(reach*.207f)-Y*(.031f*h);
                triangles.push_back({{tip,Y},{crown,Y},{side,Y},tone});
                triangles.push_back({{side,Y},{crown,Y},{c-Y*(.042f*h),Y},tone});
                for(int m=0;m<4;m++){
                    V b=mix(c,tip,.272f+m*.19f);
                    float size=h*(.021f+.036f*random01(seed+i*513+j*11+m));
                    V foot=b-Y*size+dir*.011f;
                    triangles.push_back({{b+Y*(size*.624f),Y},{foot,Y},{b+dir*size*.678f+n*(size*.56f),Y},tone});
                }
            }
        }
    }
    void stand(int layer){
        int tone[]={0xa6c1bd,0x799b97,0x4b7774,0x245350,0x133331};
        float z=-2.451f+layer*.834f;
        auto hill=[&](float x){return .812f-.182f*layer+.169f*sinf(x*2.18f+layer*1.739f)+.061f*sinf(x*4.71f+layer);};
        surface(182,1,tone[layer],[&](int i,int j){
            float x=i*(7.f/182)-3.5f;
            return vertex({x,j?hill(x)+.074f:-1,z-.031f},Z);
        });
        int n=layer<3?54:28;
        for(int i=0;i<n;i++){
            int seed=4873*layer+412*i;
            float x=-3.192f+(i+.873f*random01(seed+412))*6.34f/n;
            float h=(.292f+.199f*layer)*(.547f+.894f*random01(seed+9171));
            h*=1-.289f*smooth(x,-.43f,.325f);
            V a={x,hill(x),z+.123f*random01(seed+1123)};
            pine(a,h,h*(.142f+.101f*random01(seed+7283)),tone[layer],seed);
        }
    }
    void birds(float t){
        // Separate flight paths keep the flock legible above the animal.
        const V destination[]={{2.221f,2.127f,0},{1.869f,2.248f,0},{1.546f,2.321f,0},
             {1.634f,2.052f,0},{1.267f,2.188f,0},{.898f,2.041f,0}};
        for(int i=0;i<6;i++){
            float u=smooth(t,20+i*5.1f,159-i*1.7f);
            V p=mix({-.394f-.053f*i,.641f,0},destination[i],u);
            p.y=.605f+(destination[i].y-.605f)*sqrtf(u)+.023f*sinf(t*.169f+i);p.z=-.181f+.108f*i;
            float phase=t*.503f+3.86f*i;
            float scale=.774f+.391f*random01(i*8);
            Frame old=f;f=roll(p,.225f+(.419f*(1-u)))*yaw({},-.641f);
            Ink ink(0x173432,-1);
            orb({},V{.062f,.011f,.013f}*scale,ink,12);
            cyl({},{.071f*scale,.008f,0},.008f,ink,8,.001f);
            for(float s:{-1.f,1.f}){
                V a={0,0,0},b=V{.006f,.018f+.031f*sinf(phase),s*.059f}*scale;
                V c=V{-.031f,.032f+.071f*sinf(phase-.584f),s*.121f}*scale;
                V w=X*(.026f*scale);
                quad(vertex(a+w,Y),vertex(b+w*.5f,Y),vertex(b-w*.65f,Y),vertex(a-w,Y),ink);
                triangles.push_back({vertex(b+w*.5f,Y),vertex(c,Y),vertex(b-w*.65f,Y),ink});
            }
            f=old;
        }
    }
    Forest(float t){
        for(int j=0;j<3;j++)surface(301,1,0xb3c7bd+j*0x040402,[&](int i,int k){
           float x=i*.026f-3.89f;
           float y=1.057f+j*.124f+.173f*sinf(x*4.17f+j*2.093f)+.064f*noise(x*12,j);
           return vertex({x,k?y:0.f,-2.8f-j*.33f},Z);
        });
        for(int i=0;i<5;i++)stand(i);birds(t);
    }
};
