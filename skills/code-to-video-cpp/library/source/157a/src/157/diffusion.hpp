#pragma once
// Integrate the penumbra on the studio floor before the camera moves.
// Each occluder contributes to two adjacent blur widths in proportion
// to its height above the bed. Three box passes approximate a soft bank.
struct BedShadow {
    const Lens &sun;
    int n;
    vector<float> field;
    BedShadow(const Target& image,bool active):sun(image.lens),n(image.w){
        if(!active)return;
        int count=n*n;
        field.resize(count);
        vector<float> z(count),a(count),b(count);
        for(int j=0;j<n;j++)for(int i=0;i<n;i++){
            int k=j*n+i;
            if(image.d[k]!=emptyZ){
                float h=sun.at(i+.5f,j+.5f,image.d[k]).y;
                if(h>.005f)z[k]=h;
            }
        }
        auto pass=[&](const vector<float>& src,vector<float>& dest,int s){
            float inv=1.f/(2*s+1);
            for(int j=0;j<n;j++){
                const float *row=src.data()+j*n;
                float sum=0;
                for(int i=0;i<s;i++)sum+=row[i];
                for(int i=0;i<n;i++){
                    if(i+s<n)sum+=row[i+s];
                    if(i>s)sum-=row[i-s-1];
                    dest[i*n+j]=sum*inv;
                }
            }
        };
        const float layer[]={0,.02f,.21f,.69f,1.94f,5.6f};
        for(int l=1;l<=4;l++){
            bool present=false;
            for(int i=0;i<count;i++){
                float h=z[i];
                a[i]=h>.005f?(l==1?1.f:smooth(h,layer[l-1],layer[l]))*(l==4?1:1-smooth(h,layer[l],layer[l+1])):0.f;
                present|=a[i]>.001f;
            }
            if(!present)continue;
            int span=max(1,int(sun.scale*(.007f+.335f*layer[l])));
            for(int i=0;i<3;i++){pass(a,b,span);pass(b,a,span);}
            for(int i=0;i<count;i++)field[i]+=a[i];
        }
    }
    float at(V p)const{
        V q=sun.project(p);
        float x=q.x-.5f,y=q.y-.5f;
        int i=int(x),j=int(y);
        if(i<0||j<0||i>=n-1||j>=n-1||field.empty())return 0;
        const float *row=field.data()+i+j*n;
        float u=x-i,v=y-j;
        return sat((1-v)*((1-u)*row[0]+u*row[1])+v*((1-u)*row[n]+u*row[n+1]));
    }
};
