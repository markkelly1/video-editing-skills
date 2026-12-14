// Derived from 29a Block. Two separate colours printed just inside a
// pressure-sensitive key block. Bokashi is built in surface coordinates.
struct Block {
    Stage&s; Runner& actor;
    // Annual rings on a plank give the impression a directional grain. A
    // knot stretches them into ellipses. This stays in the print frame,
    // unlike the cracks and fibres on the moving bridge.
    static float impression(float x,float y){
        float stretch=y+4.3f*sn(x*.0083f+y*.017f)+3.1f*n2(x*.0094f,y*.029f)+1.2f*n2(x*.017f,y*.083f);
        float dx=(x-132.f)*.178f, dy=y-187.2f;
        float d=sqrt(dx*dx+dy*dy);
        float v=stretch+2.83f*n2(1.33f,stretch*.058f)+.286f*n2(.13f*x,.47f*y);
        float ring=sn(.946f*v+.64f*sn(v*.62f)+1.29f*n2(x*.0041f,y*.051f));
        float knot=sn(.872f*d+.521f*sn(d*.829f)+.437f*n2(.039f*x,.095f*y));
        float line=mix(ring,knot,S(55.5f,18.16f,d));
        float wear=.58f+.42f*n2(x*.026f,stretch*.16f);
        float tooth=n2(x*.022f,stretch*.838f)+.34f*n2(x*.086f,stretch*1.41f);
        return .981f*tooth+.882f*(S(.647f,.927f,line)-.183f)*wear+.48f*n2(x*.009f,v*.32f)+.224f*n2(x*.093f,y*.12f);
    }
    V bokashi(Surface h){
        V p=h.p,n=h.n,v=h.view,c=h.c;
        int m=h.mat;float a=h.u,b=h.v;
        float light=dot(n,unit(V(.421f,.819f,.18f)));
        if(s.control)return c*(.72f+.32f*light)+V(21,26,28)*pos(n.y);
        if(m==Sky||m==Cloud){
            V sky=mix(rgb(0xd3b48f),rgb(0xf8e1b5),S(-.15f,.034f,b));
            sky=mix(sky,rgb(0x80a1ab),S(.018f,.146f,b));
            sky=mix(sky,rgb(0x12375b),S(.096f,.208f,b));
            sky=mix(sky,rgb(0x0d2348),S(.188f,.281f,b));
            sky=mix(sky,rgb(0xffbe78),.261f*g(a,.126f,.158f)*g(b,.07f,.093f));
            if(m==Cloud)sky=mix(sky,c,.393f);
            return sky;
        }
        if(m==Rain||m==Moon)return c;
        if(m==Hills||m==Skerry){
            float band=S(.27f,.99f,b-.08f*sn(1.64f*a));
            return mix(c,pale,.608f*(1-band));
        }
        if(m==Sea){
            float p=.14f*sn(2.938f*a+7.24f*b+actor.d.q)+.114f*sn(5.96f*a-19.133f*b+2.76f*actor.d.q);
            float f=frac(b*1.857f+p*.41f+.16f*sn(a*2.11f-4.36f*actor.d.q));
            V col=mix(rgb(0x82b2b1),lake,S(-24.f,-5.24f,b));
            col=mix(col,deep,S(-8.26f,.079f,b));
            if(f<.114f+.093f*sn(4*a+3.2f*b))col=mix(col,ink,.462f);
            if(f>.867f+.108f*sn(3.87f*a-13.72f*b))col=mix(col,pale,.59f);
            return col;
        }
        if(m==Moss||m==Needle||m==Root)return c*(light<.1f?.792f:1.f);
        if(m==Roll){
            float weave=.043f*sn(8.42f*b+.616f*a-1.17f*actor.d.q)+.014f*sn(14.13f*b-.91f*a);
            float u=a+.258f*sn(3.191f*b+.667f*actor.d.q)+.079f*sn(9.388f*b-1.372f*actor.d.q)+weave;
            float v=b+weave+.136f*sn(.83f*a-.35f*b+.716f*actor.d.q);
            float l=frac(1.696f*v),m=frac(4.19f*v+.053f*sn(2.77f*a)),f=frac(9.917f*v);
            V col=mix(rgb(0x071f4b),rgb(0x104274),S(2.97f,4.56f,u));
            col=mix(col,teal,S(3.643f,5.73f,u));
            col=mix(col,ink,S(6.83f,8.79f,u));
            col=mix(col,rgb(0x0a3569),S(8.59f,11.88f,u));
            col=mix(col,lake,S(11.19f,14.39f,u));
            col=mix(col,deep,S(13.21f,16.22f,u));
            col=mix(col,prussian,.13f*S(-.1f,.98f,light));
            float span=.43f+.56f*sn(.934f*a+3.46f*b);
            if(l<.071f+.188f*span)col=mix(col,ink,.616f);
            if(m<.076f)col=mix(col,pale,.611f);
            if(f<.069f&&span>.16f)col=mix(col,pale,.431f);
            if(l>.782f+.133f*span)col=mix(col,teal,.471f);
            float seaweed=sn(6.78f*v+1.71f*sn(2.58f*a))+sn(9.217f*v-1.741f*a);
            float cover=S(4.532f,5.49f,u)*S(7.211f,6.383f,u);
            if(cover+.243f*seaweed>.709f)col=mix(pale,paper,S(4.31f,5.056f,u));
            else if(cover+.163f*seaweed>.364f)col=mix(col,pale,.746f);
            return col;
        }
        if(m==Crest||m==Foam){
            V shadow=mix(rgb(0x709cae),rgb(0xaccfc9),S(-1.16f,1.604f,p.z));
            V foam=mix(pale,c,.671f+.329f*S(-3.137f,.409f,p.z));
            return mix(shadow,foam,S(-.617f,-.481f,light));
        }
        if(m==Spray||m==Etch)return c;
        if(m==Fur||m==Wool||m==Muzzle){
            float f=b+.028f*sn(a*163.f)+.014f*sn(258*a);
            float bib=-.47f+.32f*S(.541f,.825f,a);
            V color=mix(rgb(0xac271e),red,S(-.68f,.34f,f));
            color=mix(color,persimmon,S(-.12f,.98f,f)*.82f);
            if(m==Muzzle){
                color=mix(red,persimmon,S(-.41f,.93f,f));
                bib=-.176f+.166f*S(.88f,.38f,a);
            }
            if(m==Wool){
                color=mix(rgb(0x902220),rgb(0xe84817),S(-.87f,.52f,f));
                color=mix(color,claret,.57f*S(.34f,.749f,a));
                bib=-1.2f;
            }
            if(f<bib||(m==Wool&&a>.751f))color=mix(rgb(0xdea56e),paper,S(-.72f,.22f,light));
            return color*(light<-.33f?.814f:light>.72f?1.04f:.998f);
        }
        if(m==Shank){
            float edge=.332f+.071f*sn(17.816f*b)+.047f*sn(47.386f*b);
            V color=mix(c,rgb(0x352032),S(edge-.075f,edge+.048f,a));
            return color*(light<-.26f?.69f:.957f);
        }
        if(m==Hind||m==Front){
            if(a>.581f)c=mix(c,rust,.33f*S(.581f,.91f,a));
            return c*(light<-.14f?.763f:.967f);
        }
        if(m==Ear)return b<.41f||a>.82f?key:b>.61f?rgb(0x882c25):gold;
        if(m==Belly)return mix(rgb(0xc77438),paper,S(-.642f,.224f,light));
        if(m==Nose||m==Pupil||m==Tuft||m==Mask||m==Stocking)return c;
        if(m==Deck||m==Timber||m==Crossbar||m==Band||m==Twine||m==Stone){
            if(m==Deck&&n.y>.78f)c=mix(c,rgb(0xe8b96f),.21f);
            c*=light<-.22f?.428f:light<.44f?.694f:1.f;
            if(m==Deck||m==Timber||m==Crossbar){
                float longaxis=m==Deck?p.z:a;
                float shortaxis=m==Deck?p.x+.72f*p.y:b+.77f*p.y;
                float wash=n2(2.16f*longaxis,8.79f*shortaxis);
                float fiber=shortaxis+.0176f*wash+.003f*n2(12.9f*longaxis,33.8f*shortaxis);
                float line=frac(fiber*32.17f+.27f*n2(4.7f*longaxis,51.01f*fiber));
                c+=V(19.8f,15.f,8.1f)*(.792f*wash+n2(6.36f*longaxis,87.12f*fiber)*.544f);
                if(line<.088f+.117f*wash)c=mix(c,sepia,.409f);
                if(line>.912f+.052f*wash)c=mix(c,gold,.247f);
                if(m==Deck&&n.y>.73f){
                    float wet=fb(p.x*.93f,p.z*9.61f);
                    if(wet>.233f)c=mix(c,rgb(0x95adac),.36f);
                    if(wet>.388f&&wet<.496f)c=mix(c,ivory,.573f);
                }
            }
            if(m==Stone){
                float rock=fb(p.x*4.7f+p.y*.94f,p.z*4.8f+p.y*13.27f);
                c=mix(c,rgb(0x385062),.413f);
                c+=V(23,21,16)*rock;
                if(rock<-.29f)c*=.77f;
                if(rock>.392f)c+=V(14,12,9);
                if(n.y>.72f){
                    c=mix(c,rgb(0xb19976),.242f);
                    float wet=fb(p.x*1.52f+2.98f,p.z*8.49f);
                    if(wet>.021f)c=mix(c,rgb(0x78a4ae),.654f);
                    if(wet>.247f&&wet<.277f||wet>.402f&&wet<.478f)c=mix(c,ivory,.617f);
                    if(wet<-.42f&&rock<-.21f)c=mix(c,rgb(0x75805d),.561f);
                }
            }
            if((m==Deck||m==Stone)&&n.y>.57f){
                V loc=p-V(actor.d.x,0);
                float dark=.247f*g(loc.x,0,.57f)*g(loc.z,0,.28f)*(1-actor.d.flight);
                for(auto foot:actor.paw){
                    V r=p-foot.toe;
                    dark=max(dark,.861f*g(r.x,0,.115f)*g(r.z,0,.083f)*S(.31f,.038f,-r.y));
                }
                if(s.LS&&abs(loc.x)<2)dark=max(dark,.58f*(1-s.visibility(p,.008f)));
                c=mix(c,key,dark);
            }
            return c;
        }
        return c;
    }
    void print(){
        s.shadows(832,V(actor.d.x+6.f,actor.d.y+12.f,-3.7f),V(actor.d.x,actor.d.y),3.5f);
        s.raster<true>();s.raster<false>();
        int W=s.W,H=s.H;
        static vector<float> plate;
        if(!s.control&&plate.empty()){
            plate.resize(s.w*s.h);
            for(int y=0;y<s.h;y++)for(int x=0;x<s.w;x++)
                plate[x+s.w*y]=impression(x*1024.f/s.w,y*1024.f/s.w);
        }
        struct Cut{V col,n;float z;int id;};
        vector<Cut> cut(W*H);
        for(int i=0;i<W*H;i++){
            auto h=s.hits[i];
            if(h.t<0){cut[i]={pale,Y,0,Sky};continue;}
            auto a=s.surface(h);cut[i]={bokashi(a),a.n,h.depth,a.mat};
        }
        s.color.assign(s.w*s.h,{});
        for(int y=0;y<H;y++)for(int x=0;x<W;x++){
            int i=x+y*W;auto& h=cut[i];int m=h.id;
            V col=h.col;
            if(!s.control&&x>3&&y>3&&x<W-4&&y<H-4){
                float pressure=n2(x*23.f/W,y*27.f/W);
                float width=clamp((1.12f+pressure*.384f)*W/1024,.8f,3.f);
                if(m>=100)width*=.69f;
                int r=clamp(int(width+.16f),1,3);
                float edge=0;
                if(m!=Rain&&m!=Spray&&m!=Etch&&m!=Tuft&&m!=Mask&&m!=Pupil&&m!=Stud&&m!=Moon&&m!=Cloud&&m!=Needle&&m!=Moss){
                    for(int k:{-r,r,-W*r,W*r}){
                        auto& other=cut[i+k];int o=other.id;
                        if(o==Rain||o==Spray||o==Etch||o==Tuft||o==Mask||o==Pupil||o==Moon||o==Cloud)continue;
                        bool across=(o!=m);
                        if(o<Deck&&m<Deck&&o!=Ear&&m!=Ear)across=false;
                        if((m==Stone&&o==Stone)||(m==Timber&&o==Timber))across=false;
                        if(m==Crest&&o==Crest)continue;
                        if(across||abs(h.z-other.z)>.0118f*max(h.z,.013f))edge=1;
                        if(m<Spray&&m>=Deck)edge=max(edge,S(.56f,.135f,dot(h.n,other.n)));
                    }
                    if(m==Sky||m==Sea||m==Hills||m==Tree||m==Roof||m==Skerry)edge*=.39f;
                    if(m==Crest)edge*=.77f;
                }
                col.x=mix(col.x,cut[i-r].col.x,.49f);col.z=mix(col.z,cut[i+W].col.z,.34f);
                col=mix(col,key,.934f*edge);
                float grain=n2(x*.277f,y*.322f)+n2(x*.044f,y*.227f)+.73f*randpm(x,y);
                float grain2=plate[x/s.ss+(y/s.ss)*s.w];
                float amount=m==Roll?1.41f:m==Sky||m==Hills?.91f:m==Sea?1.02f:m==Crest?.29f:m<Deck?.44f:.656f;
                col+=V(5.81f,5.23f,4.16f)*grain+V(9.13f,9.61f,8.85f)*(amount*grain2);
            }
            s.color[x/s.ss+(y/s.ss)*s.w]+=col*(1.f/(s.ss*s.ss));
        }
    }
};
