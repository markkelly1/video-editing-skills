#include "optical.hpp"
struct Contact{float t=1e8f;V n;};
struct Vessel{
    // A revolved closed cross section. Normals on the lip and the two fillets
    // come from their generating circles, independently of section subdivision.
    struct Band{
        float y0,y1,gradient,offset,r0,r1;V n0,n1;
    };
    Band wall[26];int n=0;
    void join(float y0,float r0,float y1,float r1,V a,V b){
        if(y1<y0){std::swap(y1,y0);std::swap(r0,r1);std::swap(a,b);}
        float slope=(r1-r0)/(y1-y0);
        wall[n++]={y0,y1,slope,r0-slope*y0,r0,r1,a,b};
    }
    void arc(float y,float r,float radius,float a,float b,int steps){
        for(int j=0;j<steps;j++){
            float u=mix(a,b,float(j)/steps),v=mix(a,b,float(j+1)/steps);
            V U(cosf(u),sinf(u)),W(cosf(v),sinf(v));
            join(y+radius*U.y,r+radius*U.x,y+radius*W.y,r+radius*W.x,U,W);
        }
    }
    Vessel(){
        V a=norm({1,-26.f/319}),b=norm({1,-25.f/285});
        join(8,121,327,147,a,a);join(42,114,327,139,b,b);
        arc(8,113,8,-PI/2,0,5);
        arc(327,143,4,0,PI,10);
        arc(42,104,10,-PI/2,0,5);
    }
    Contact intersect(V p,V d)const{
        Contact hit;
        float a=d.x*d.x+d.z*d.z,b=p.x*d.x+p.z*d.z,c=p.x*p.x+p.z*p.z;
        auto face=[&](float h,float r){
            float t=(h-p.y)/d.y;
            if(t>.014f&&t<hit.t&&sq(p.x+t*d.x)+sq(p.z+t*d.z)<=r*r){hit={t,Y};}
        };
        face(0,113);face(32,104);
        for(int i=0;i<n;i++){
            const Band &s=wall[i];
            float ymin=min(p.y,p.y+d.y*hit.t),ymax=max(p.y,p.y+d.y*hit.t);
            if(ymax<s.y0||ymin>s.y1)continue;
            float r=s.offset+s.gradient*p.y,k=s.gradient*d.y;
            float A=a-k*k,B=b-r*k,C=c-r*r;
            float disc=B*B-A*C;
            if(disc<0)continue;
            float root=sqrtf(disc);
            auto test=[&](float t){
                if(t<=.014f||t>=hit.t)return;
                float y=p.y+t*d.y;
                if(y<s.y0-.0006f||y>s.y1+.0006f)return;
                float f=(y-s.y0)/(s.y1-s.y0);V u=mix(s.n0,s.n1,f);
                float h=u.x/mix(s.r0,s.r1,f);
                hit={t,norm({(p.x+d.x*t)*h,u.y,(p.z+d.z*t)*h})};
            };
            test((-B-root)/A);test((-B+root)/A);
        }
        return hit;
    }
};
struct Still{
    Vessel shell;
    M rotate;V foot;
    float angle,down,zoom,frame;
    static float motion(float f){
        if(f<32)return .398f*(1-sq((f-7)/25));
        static const float contacts[]={32,66,89,106,118,126,132,137};
        for(int i=0;i<7;i++){
            float a=contacts[i],b=contacts[i+1];
            if(f<b){float u=(f-a)/(b-a);return (i%2==0?-.227f:.227f)*sq((b-a)/34)*4*u*(1-u);}
        }
        return 0;
    }
    Still(float f):frame(f){
        angle=motion(f);
        float lean=.083f*sinf(f*.074f+.22f)*(1-ease(12,125,f));
        rotate=rz(angle)*rx(lean);
        float s=sqrtf(sq(rotate.y.x)+sq(rotate.y.z));
        foot={copysignf(113*(1-cosf(angle)), -angle)+8*sinf(angle),113*s+8*(1-rotate.y.y),0};
        down=.33f-.088f*ease(0,106,f)+.042f*ease(106,150,f);
        zoom=.962f+.122f*ease(0,136,f);
    }
    V surround(V p,V d)const{
        // The back diffuser is just wider than the product. Everything beyond
        // its two long edges is black velvet until the front reflection strips.
        float x=fabsf(d.x),y=d.y;
        float value=.016f;
        if(d.z<-.05f){
            float t=(-590-p.z)/d.z;
            float u=fabsf(p.x+d.x*t);
            float bright=ease(287,263,u);
            float fill=ease(640,612,u)*ease(555,575,u);
            value+=bright*1.031f+fill*.52f;
        }else{
            float t=(520-p.z)/max(.01f,d.z),u=p.x+d.x*t;
            value+=.84f*ease(46,28,fabsf(u+252))+.67f*ease(135,94,fabsf(u-293));
        }
        value=mix(value,.95f,ease(.72f,.78f,y));
        value=mix(value,.04f,ease(.89f,.92f,y)*.95f);
        if(y<-.01f&&p.y>-.2f){
            float h=-p.y/y;V q=p+d*h;
            float pad=ease(236,190,fabsf(q.x))*ease(555,499,fabsf(q.z));
            float contact=bell((len(V(q.x-foot.x,q.z))-108)/18);
            value=mix(value,.97f-.26f*contact,pad*.94f);
        }
        return V(253,254,255)*value+V(0,2,4);
    }
    V trace(V p,V d,bool inside,int depth,float weight)const{
        Contact s=shell.intersect(p,d);
        if(s.t>1e7f)return surround(foot+rotate*p,rotate*d);
        V q=p+d*s.t,n=dot(s.n,d)>0?-s.n:s.n;
        float cosi=-dot(d,n),eta=inside?1.505f:1/1.505f;
        float k=1-eta*eta*(1-cosi*cosi);
        V bounce=d+n*(2*cosi),c;
        if(depth>14)c=V(8,12,15);
        else if(k<0)c=trace(q,bounce,inside,depth+1,weight);
        else{
            float cost=sqrtf(k);
            V refr=d*eta+n*(eta*cosi-cost);
            float fres=.5f*(sq((eta*cosi-cost)/(eta*cosi+cost))+sq((cosi-eta*cost)/(cosi+eta*cost)));
            V back,through;
            if(weight*fres>.017f&&depth<8)back=trace(q,bounce,inside,depth+1,weight*fres);
            else back=surround(foot+rotate*q,rotate*bounce);
            if(weight*(1-fres)>.008f)through=trace(q,refr,!inside,depth+1,weight*(1-fres));
            else through=surround(foot+rotate*q,rotate*refr);
            c=mix(through,back,fres);
        }
        if(inside)c=c*V(expf(-.00093f*s.t),expf(-.00042f*s.t),expf(-.00061f*s.t));
        return c;
    }
    V expose(float x,float y)const{
        float cd=cosf(down),sd=sinf(down);
        V dir(0,-sd,-cd);
        float axle=-32.f+32*ease(0,86,frame),height=169;
        V p(axle+x/zoom,height+cd*y/zoom,-sd*y/zoom);
        p=p-dir*715;
        V q=p-dir*(p.y/dir.y);
        float r=sqrtf(sq(q.x-foot.x)+sq(q.z));
        float h=max(0.f,foot.y+(q.x-foot.x)*sinf(angle)-q.z*rotate.y.z);
        float oc=bell(r/157)*(.22f*bell(h/45)+.11f)+.38f*bell((r-111)/13)*bell(h/14);
        V base=V(253,253.5f,254)-V(114,101,97)*oc;
        V a=rotate.inv(p-foot),b=rotate.inv(dir);
        if(fabsf(x)>310||y>271)return base;
        if(y> -240&&shell.intersect(a,b).t<1.e7f){
            return trace(a,b,false,0,1.f);
        }
        if(r<381&&y<-74){
            V d=V(dir.x,-dir.y,dir.z);
            V ar=rotate.inv(q-foot),br=rotate.inv(d);
            if(shell.intersect(ar,br).t<1.e7f)
                base=mix(base,trace(ar,br,false,0,.14f),.17f*bell((y+166)/78)*bell((q.z-65)/133)*ease(268,97,r));
        }
        return base;
    }
};
int main(int argc,char** argv){
    if(argc!=6)return 2;
    int w=atoi(argv[2]),h=atoi(argv[3]),f=atoi(argv[4]),n=atoi(argv[5]);
    vector<unsigned char> frame(w*h*3);
    for(int i=f;i<f+n;i++){
        Still studio(i-.12f),late(i+.12f);
        float px=1024.f/w;
        for(int y=0;y<h;y++)for(int x=0;x<w;x++){
            V sum;
            int samples=(fabsf(x-w*.5f)*px<311?((y-.5f*h)*px>98&&fabsf(x-w*.5f)*px<187?16:8):1);
            for(int j=0;j<samples;j++){
                float u=x+(.5f+j)/samples,v=y+(.5f+((j*(samples==8?3:7)+1)%samples))/samples;
                Still &eye=((j^(j>>1))&1)?studio:late;
                sum+=eye.expose((u-w*.5f)*px,(h*.5f-v)*px);
            }
            V c=sum/float(samples)+V(hash(x,y)-.5f);
            int k=3*(y*w+x);
            for(float a:{c.x,c.y,c.z})frame[k++]=std::clamp(a+.5f,0.f,255.f);
        }
        if(fwrite(frame.data(),1,frame.size(),stdout)!=frame.size())return 1;
    }
}
