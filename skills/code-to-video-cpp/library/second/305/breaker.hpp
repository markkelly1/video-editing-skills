// A travelling, overturning water sheet. Each depth station has its own
// phase delay, lean, lip radius and collapse. Varying the station bends the
// whole face. Carved water tracks and beaded foam use those same coordinates.
struct Tower {
    float q,base,height,curl,hit;
    Tower(float q):q(q){
        base=q<=6.36f?travel(q)+ease(q,{{-.15f,-4.67f,.89f},{1.8f,-2.485f,.47f},{4.13f,-1.743f,.27f},{6.36f,-.831f,.51f}}):
              ease(q,{{6.36f,.314f,3.69f},{7.21f,2.708f,1.39f},{8.35f,3.221f,-.17f},{10.86f,1.853f,-.39f}});
        height=ease(q,{{-.2f,1.08f,.88f},{1.7f,2.14f,.37f},{3.66f,2.82f,.354f},{5.573f,3.48f,.07f},{6.24f,3.17f,-1.81f},{6.98f,.17f,-4.07f},{7.847f,-1.57f,-.43f},{10.8f,-2.04f,-.33f}});
        curl=.47f+.64f*S(.68f,5.913f,q);hit=S(5.792f,6.931f,q);
    }
    V at(float u,float z) const{
        float dz=z+1.438f;
        float motion=sn(2.42f*z-2.03f*q),rough=sn(4.5f*z+2.48f*q);
        float drift=-1.076f*(sqrt(.78f+dz*dz)-.884f)-.273f*sq(pos(z-.22f))+.089f*motion+.046f*rough;
        float cap=height-.248f*(sqrt(dz*dz+.5f)-.707f)+.143f*sn(z*1.87f-1.371f*q)+.067f*rough;
        float size=curl*(1-.138f*sn(z*2.265f+q*.86f))*(1-.511f*hit);
        float dent=.057f*sn(z*13.f+q*3.4f)+.037f*sn(z*21.49f-q*5.18f);
        const V nodes[]={
            {-8.17f,-4.62f},{-5.03f,cap-2.057f},{-2.55f,cap-.461f},{-1.35f,cap},
            {-.553f,cap-.159f*size},{-.077f,cap-.593f*size-.61f*hit},{.011f+dent,cap-.948f*size-1.09f*hit},
            {-.216f,cap-1.034f*size-1.097f*hit},{-.371f,cap-.83f*size-.768f*hit},
            {-.815f,cap-.583f*size-.551f*hit},{-1.437f,cap-.676f*size-.49f*hit},
            {-1.938f,cap-1.417f*size-.51f*hit},{-1.931f,mix(-3.135f,cap,.613f)},
            {-.977f,mix(-3.773f,cap,.339f)},{.268f,-2.977f},{2.417f,-3.751f},{6.812f,-4.794f}};
        V w=cat(u,nodes);
        float scale=window(1.f,3.4f,11.2f,14.7f,u);
        float flow=.077f*sn(z*5.14f+u*.58f-q*1.33f)+.036f*sn(z*9.56f-u+2.13f*q);
        w.x+=base+drift+flow+.092f*scale*sn(5.73f*z+.42f*u-q*2.68f);
        w.y+=flow*.6f+dent*scale*.73f;
        w.z=z-.21f*sn(.694f*u+z*.99f+q)+.21f*cs(q+u*.591f);
        return w;
    }
};
void FrameShot::breaker(){
    Tower wave(q);
    s.grid(147,183,Roll,[&](float a,float b){
        float u=a*16,z=-9.32f+b*14.19f;
        return Point(wave.at(u,z),prussian,u,z);
    });
    auto pearl=[&](V p,float r,V col,int m=Crest,float h=1.f){
        if(r<.002f)return;
        orb(s,p,V(r*1.033f,h*r,r*.896f),col,m,r>.115f?13:8);
    };
    for(int j=-26;j<=21;j++){
        float z=j*.249f+.061f*randpm(j,81);
        float scale=.046f+.079f*noise(j,33);
        // Directed foam on the outside of the curl and detached fingers on the inside.
        for(int i=0;i<5;i++){
            float a=5.119f+i*.313f+.119f*randpm(i,j,25)+.315f*sn(2.63f*q+.847f*j+i*.329f);
            float r=scale*(.522f+.43f*noise(i,j,55));
            V p=wave.at(a,z);
            pearl(p,r*1.15f,ivory);
            for(int k=0;k<3;k++){
                float u=k*1.45f+.41f*randpm(i,j,k);
                V d=V(sn(u),cs(u),randpm(i,j,k+51)*.66f);
                pearl(p+d*(r*.97f),r*(.486f+.296f*noise(j,k,i)),k?paper:ivory);
            }
        }
        for(int bank=0;bank<2;bank++){
            if(!bank&&noise(j,98)>.286f)continue;
            if(bank&&noise(j,88)>.641f)continue;
            float vary=sn(q*3.75f+1.278f*j+2.93f*bank);
            float u=(bank?5.684f:3.718f)+.393f*randpm(j,11+bank)+.258f*sn(q*3.48f+j*.617f);
            V start=wave.at(u,z);
            float scale=(.623f+.626f*noise(j,7+bank))*(.887f+.254f*sn(3.92f*q+j*1.21f));
            V first=start+V(.276f,bank?.058f:.229f,.146f)*scale;
            V middle=start+V(.533f,bank?-.147f:.33f,.082f)*scale;
            V last=start+V(.277f+.171f*vary,bank?-.357f+.096f*vary:.086f+.149f*vary,.032f)*scale;
            V lift=V(.31f,-.537f,0)*wave.hit;
            middle+=lift*.69f;last+=lift;
            auto arm=[&](float v){return cubic(start,first,middle,last,v);};
            s.tube(14,8,Crest,paper,arm,[&](float v){return scale*curve<float>(v,{.106f,.084f,.061f,.035f,.021f,.026f});});
            pearl(last,.037f*scale,paper,Crest,1.39f);
            for(int k:{-1,1}){
                V a0=arm(.394f+.062f*k);
                V a1=arm(.756f)+V(.047f,k*.137f,.116f)*scale;
                V a2=last+V(.123f+.126f*vary,k*.146f,.13f)*scale;
                V a3=last+V(.128f+.032f*vary,k*.146f-.011f,.16f)*scale;
                cord(s,[&](float a){return cubic(a0,a1,a2,a3,a);},.043f*scale,.008f*scale,paper,Crest,8,6);
                pearl(a3,.019f*scale,paper,Spray,1.29f);
            }
        }
    }
    // Scallops break up into carved ribs. These are trails laid directly
    // onto the sheet before the tips separate into falling spindrift.
    for(int j=0;j<46;j++){
        float z=-5.023f+8.148f*noise(j,300);
        float first=2.394f+1.72f*noise(j,411)+.376f*sn(q*2.88f+z);
        float dz=.042f+.147f*noise(j,61);
        auto sweep=[&](float v){
            float u=mix(first,5.572f,v),station=z+dz*sn(v*5.71f+j);
            return wave.at(u,station)+V(.014f,.017f,.012f);
        };
        float r=.006f+.018f*noise(j,214);
        s.tube(21,5,Etch,j%4?paper:pale,sweep,[&](float u){return r*(.07f+.913f*u);});
    }
    // Fluid leaves the moving lip. Position and velocity come from its
    // historical 3-D pose, then the free drops receive only wind and gravity.
    for(int i=0;i<690;i++){
        float period=1.31f+.81f*noise(i,113);
        float age=frac(q/period+noise(i,791))*period,old=q-age;
        Tower then(old),before(old-.011f);
        float z=-5.55f+8.41f*noise(i,364),u=3.32f+3.198f*noise(i,722);
        V start=then.at(u,z),vel=(start-before.at(u,z))/.011f;
        vel.x=min(4.31f,max(1.81f,vel.x))+.594f+1.59f*randpm(i,771);
        vel.y=vel.y*.53f+2.644f*noise(i,71)+.669f;
        vel.z+=randpm(i,77)*1.927f;
        V p=start+vel*age+V(.27f,-3.218f,0)*sq(age);
        float r=(.006f+.029f*sq(noise(i,21)))*S(1.f,.72f,age/period);
        pearl(p,r,i%7?paper:pale,Spray,1.29f+.093f*age);
    }
    if(q>6.12f){
        // The impact is a separate fan thrown up through the gap between spans.
        for(int i=0;i<83;i++){
            float launch=6.181f+noise(i,779)*.744f;
            if(q<launch)continue;
            float age=q-launch,r=.067f+.093f*noise(i,93);
            V o(-1.04f+(launch-6.19f)*3.24f,-.76f,-.7f+2.19f*randpm(i,77));
            V v(1.988f+1.62f*randpm(i,994),4.043f+1.397f*randpm(i,133),1.693f*randpm(i,16));
            auto path=[&](float t){return o+v*t-Y*(3.213f*t*t);};
            if(age>1.986f)continue;
            float length=min(.632f,age);
            auto jet=[&](float u){float t=age-length*(1-u);return path(t)+V(.018f*sn(u*13+i),.031f*sn(u*7+i),0);};
            float taper=S(1.687f,.521f,age);
            if(taper>.01f)s.tube(14,7,Crest,ivory,jet,[&](float u){return taper*r*mix(1.f,.129f,u);});
            for(int k=0;k<7;k++){
                V p=path(age)+V(randpm(i,k,31),noise(i,k,33),randpm(i,k,46))*(age*.631f);
                pearl(p,(.009f+.028f*noise(i,k,77))*S(1.916f,1.36f,age),paper,Spray,1.64f);
            }
        }
    }
}
