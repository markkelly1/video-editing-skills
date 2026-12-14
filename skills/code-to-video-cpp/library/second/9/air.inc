    // Thirty-six stations in the clock case. Integrate in world space, looking
    // back through the same slit and dial as the camera, from each point in dust.
    V direction(){
        return V(r.bend.x*.84f-.06f,-.62f-.21f*sinf(PI*sweep),0);
    }
    V beam(V p){
        V q=p-direction()*p.z;
        float d2=sq(q.x)+sq(q.y);
        if(d2>sq(R)||fabsf(q.x)>gap+.041f)return {};
        float f=ease(gap+.034f,gap-.041f,abs(q.x))*ease(R*R,4.50f,d2);
        float h=sq(q.x-r.bend.x*.36f)+sq(q.y-.46f);
        float glint=1.f/(1.f+7*h);
        V stain=tile(q.x,q.y,true);
        V radiance=stain*(.16f+.82f*sq(stain.x)+.14f*stain.y+glint);
        return (radiance+V(1,.79,.43)*glint*.63f)*f*(.45f+.55f*tracks(q));
    }
    void dust(){
        for(int i=0;i<918;i++){
            float a=rnd(i*31+114),b=rnd(i*31+49),c=rnd(i*31+302);
            float x=-5.4f+10.8f*a,y=-3.8f+7.8f*b,z=.78f+4.13f*c;
            float dist=sq(x+1.28f)+sq(y-.39f);
            float push=1.f/(1+dist)*ease(.329,.72,t);
            V p=V(x,y,z)+s*V(.039f*sn(17*i),-.034f,.026f*sn(29*i))+
                V(.07f*cosf(2*a*s+17*b),.08f*sinf(2.4f*c*s+34*a),0)+push*V(x+1.38f,y-.23f,2);
            float th=TAU*rnd(i+991)+s*1.59f*sn(i+31);
            float glint=q8(cosf(th));
            V m=beam(p);
            float lum=.57f*m.x+.33f*m.y+.10f*m.z;
            V tint=V(.96f,.69f,.38f);
            V hue=tint*(.068f+.14f*glint+.051f*light)+
                (m+tint*lum)*((.55f+1.85f*glint)*light);
            float w=.0031f+.014f*sq(rnd(i+844));
            if(lum<.17f&&glint<.67f)continue;
            V u=unit(rotY(rotZ(X,th),th*.83f))*w;
            V v=unit(rotY(rotZ(Y,th),th*.83f))*(w*.79f);
            r.tri({p+u,hue},{p-.63f*u+v,hue*.7f},{p-.87f*u-v,hue*1.43f});
        }
    }
    void shafts(){
        if(light<=0||r.control)return;
        int w=r.w/4,h=r.h/4;
        vector<V> air(w*h),fore(w*h);
        for(int j=0;j<h;j++)for(int i=0;i<w;i++){
            V ray=r.ray(i*4+1.5f,j*4+1.5f),acc;
            V v=ray/ray.z,o=r.eye-v*r.eye.z;
            for(int q=0;q<36;q++){
                float z=4.96f-4.6f*(q+.5f)/36.f;
                V p=o+v*z;
                acc+=beam(p)*(.94f-.094f*z);
                if(q==19)fore[j*w+i]=acc;
            }
            air[j*w+i]=acc;
        }
        float energy=light*(.026f+.013f*ease(.48f,.37f,t));
        soften(air,w,h,.003f*w,2);soften(fore,w,h,.003f*w,2);
        auto sample=[&](vector<V>& v,int x,int y){
            int u=min(w-1,x/4),l=min(h-1,y/4),i=min(w-1,u+1),j=min(h-1,l+1);
            float a=.25f*x-u,b=.25f*y-l;
            return mix(mix(v[l*w+u],v[l*w+i],a),mix(v[j*w+u],v[j*w+i],a),b);
        };
        for(int y=0,k=0;y<r.h;y++)for(int x=0;x<r.w;x++,k++){
            float depth=r.buf[k].d,pane=transmitted[k];
            V mist=sample(air,x,y);
            if(pane!=-depth){
                V other=sample(fore,x,y);
                float z=r.eye.z+r.ray(x,y).z/depth;
                mist=mix(mist,other,ease(.36f,2.37f,z))*ease(5,2.37f,z);
                mist*=(pane==depth?.69f:.38f);
            }
            r.buf[k].c+=mist*energy;
        }
    }
