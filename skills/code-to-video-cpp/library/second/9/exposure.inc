    void exposure(){
        tail();torso();
        if(r.control||getenv("NO_EXPOSURE")){
            foil(-1,beat);foil(1,beat);return;
        }
        // A short exposure only for the driven members of the escapement.
        // Five instants of real, curved glass. Foil participates in every depth test.
        auto advance=[&](float frame){
            float t=frame/143.f,s=frame/24.f;
            return TAU*(2.64f*s+.05f*sinf(4*s)+.1f-1.19f*ease(.19,.365,t)+.57f*ease(.365,.53,t)-.72f*ease(.618,.97,t)-.238f*ease(.836,1,t));
        };
        float offsets[]={-.044f,-.022f,.022f,.044f,0.f};
        float weights[]={.10f,.19f,.19f,.10f,.42f};
        int L=r.w,H=0,A=r.h,B=0;
        for(float dt:{-.08f,0.f,.08f})for(int k:{-1,1}){
            float a=advance(t*143+dt);
            for(int j=0;j<=15;j++)for(int i=0;i<=30;i++){
                V p=r.project(wing(i/30.f,j/15.f,k,a));
                L=min(L,int(p.x));H=max(H,int(p.x));A=min(A,int(p.y));B=max(B,int(p.y));
            }
        }
        L=max(0,L-r.w/36);H=min(r.w,H+r.w/36);
        A=max(0,A-r.w/36);B=min(r.h,B+r.w/36);
        if(H<=L||B<=A)return;
        vector<Pixel> save((H-L)*(B-A));
        vector<float> ids(save.size());
        vector<V> accum(save.size());
        for(int y=A,k=0;y<B;y++)for(int x=L,i=y*r.w+L;x<H;x++,k++,i++){
            save[k]=r.buf[i];ids[k]=transmitted[i];
        }
        for(int j=0;j<5;j++){
            float a=advance(t*143+offsets[j]);
            foil(-1,a);foil(1,a);
            for(int y=A,k=0;y<B;y++)for(int x=L,i=y*r.w+L;x<H;x++,k++,i++){
                accum[k]+=r.buf[i].c*weights[j];
                if(j<4){r.buf[i]=save[k];transmitted[i]=ids[k];}
                else r.buf[i].c=accum[k];
            }
        }
    }
