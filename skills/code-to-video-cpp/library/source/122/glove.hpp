#pragma once
namespace harlequin {
const V backdrop=C(0x160e21),black=C(0x100d1e),plum=C(0x521128),red=C(0x9f1427),scarlet=C(0xd82a2a),rose=C(0xcc633f),brass=C(0xd48a34),gold=C(0xfec76a),ivory=C(0xffedc7),kid=C(0xffeace),lapis=C(0x104269),azure=C(0x207991),light=V(412,288,151);
// Clip the mechanical fingers at the moving cuff. Keep the new vertices in 3D so the cut also holds under the spotlight.
void trimSleeve(Salon& s,int start,V p,V normal){
    normal=unit(normal);vector<Tri> saved(s.tri.begin()+start,s.tri.end());s.tri.resize(start);
    auto side=[&](int i){return dot(s.verts[i].p-p,normal);};
    auto split=[&](int i,int j,float k){
        Vertex a=s.verts[i],b=s.verts[j];
        int id=int(s.verts.size());
        s.verts.push_back({mix(a.p,b.p,k),unit(mix(a.n,b.n,k)),mix(a.c,b.c,k),mix(a.u,b.u,k),mix(a.v,b.v,k)});
        return id;
    };
    for(Tri q:saved){
        int v[3]={q.a,q.b,q.c};float h[3]={side(q.a),side(q.b),side(q.c)};
        if(max(h[0],max(h[1],h[2]))<0)continue;
        if(min(h[0],min(h[1],h[2]))>=0){s.tri.push_back(q);continue;}
        int cut[6],n=0;
        for(int i=0;i<3;i++){
            int j=(i+1)%3;
            if(h[i]>=0)cut[n++]=v[i];
            if((h[i]<0)!=(h[j]<0))cut[n++]=split(v[i],v[j],h[i]/(h[i]-h[j]));
        }
        for(int i=2;i<n;i++)s.tri.push_back({cut[0],cut[i-1],cut[i],q.mat});
    }
}
struct Finger {
    V p,a,b,c;float r;
    V sample(float u)const{
        return profile({p,a,b,c},u);
    }
};
// The same joint chain steers the glove seams. Rotation-minimising frames stop the thread twisting across a bent knuckle.
void stitchFinger(Salon& s,Finger chain,V color,Material m,bool sewn=true,int detail=1){
    const int n=detail?36:18,around=detail?22:12;
    std::array<Frame,37> ax;float radius[37];
    V lastX=X,lastD=unit(chain.a-chain.p);
    lastX=unit(cross(lastD,abs(lastD.z)<.962f?Z:Y));
    for(int i=0;i<=n;i++){
        float u=float(i)/n;
        V p=chain.sample(u);
        V d=unit(chain.sample(min(1.f,u+.001f))-chain.sample(max(.0f,u-.001f)));
        V rot=cross(lastD,d);
        V x=unit(lastX+cross(rot,lastX)+cross(rot,cross(rot,lastX))/(1+dot(lastD,d)));
        V z=unit(cross(x,d));x=unit(cross(d,z));
        ax[i]={p,x,d,z};lastD=d;lastX=x;
        float tip=lin(.827f,1.f,u);
        float joint=.047f*g(u,.348f,.058f)+.027f*g(u,.659f,.042f)-.029f*g(u,.402f,.027f)-.036f*g(u,.719f,.022f);
        float heel=(m==EDIT3&&chain.r>.23f)?.483f*g(u,.117f,.271f):0.f;
        radius[i]=chain.r*(1.069f-.24f*u+joint+heel)*sqrt(pos(1-tip*tip)+.00013f);
    }
    auto point=[&](float u,int i,float lift){
        float angle=tau*u;
        float r=radius[i]*(1+.026f*sn(angle*3+.132f*i)+.013f*sn(angle*2-.616f*i))+lift;
        return ax[i](r*sn(angle),0,r*cs(angle)*.926f);
    };
    s.grid(around,n,m,[&](float u,float v){
        V c=color*(.939f+.051f*cs(tau*u)+.037f*sn(v*7));
        return Point(point(u,int(v*n+.5f),0),c,u,v);
    },true);
    if(sewn){
        for(float u:{.198f,.806f})s.rope([&](float v){
            return point(u,int(v*n+.5f),.0016f);
        },chain.r*.049f,m==EDIT2?gold:ivory,m==EDIT2?SILK:CLOTH,n,5);
    }
}
struct Pulse {
    int n;
    float t,hold,fill,reach,show,dance,tilt,flex;
    Pulse(int level,float time):n(level),t(time){
        float ctime=.214f+.247f*n;
        hold=S(.008f,.162f,t);
        reach=S(.166f,.424f,t);
        fill=S(ctime,ctime+.212f,t);
        show=S(.481f+.187f*n,.643f+.187f*n,t);
        dance=S(ctime+.163f,ctime+.326f,t);
        tilt=.42f*(1-fill)+dance*(.336f*sn((t-.501f)*29-1.791f*n)*(.822f+.18f*cs(8*t))-.039f);
        flex=.136f*sn(17*t+.811f*n)*dance;
    }
    Frame wrist()const{
        return pose({mix(.812f,-.518f,hold)+.532f*S(.433f,.634f,t),.263f-.189f*hold+.157f*g(t,.492f,.068f),.28f*hold},
            -.164f*(1-dance)+.187f*sn(17*t)*dance,.276f*(1-fill)+flex,tilt);
    }
    Finger finger(int i)const{
        float d=i-1.5f,wave=sn((t-.611f)*29.361f-i*.426f-n*1.79f);
        float key=S(.233f+n*.247f+.037f*i,.407f+n*.247f+.026f*i,t);
        float rootY=(1.366f-.102f*sq(d*.72f)-.069f*(i==3))*(.69f+.31f*fill);
        float splay=-d*(.068f+.097f*key)-.062f*wave*dance;
        float curl=-.256f*(1-key)+(.143f+.242f*wave)*key;
        float x=d*.312f*(.9f+.1f*fill);
        V p={x,rootY-.141f,.019f-.034f*sq(d)};
        auto dir=[&](float a,float u){return roll(pitch(Y,a),splay*u);};
        float l=(i==0?1.152f:i==1?1.269f:i==2?1.204f:.967f)*(.867f+.133f*key);
        V a=p+l*.414f*dir(curl,.961f);
        V b=a+l*.31f*dir(curl+.193f*key,1.244f);
        V c=b+l*.276f*dir(curl-1.511f*(1-key)+(.273f+.136f*wave)*key,1.284f);
        // Empty fingers sag sideways like soft cloth. Inflation passes from index to little finger.
        float flap=.091f*sn(t*29+i*.49f+n);
        V a0=p+V(-.063f+.041f*d,.364f*l,-.075f);
        V b0=a0+V(-.173f+.018f*d,.233f*l+flap,-.082f);
        V c0=b0+V(-.191f,.056f-.097f*abs(d)+flap,.174f+.081f*sn(t*23+i*.426f));
        return {p,mix(a0,a,key),mix(b0,b,key),mix(c0,c,key),(i==3?.134f:.153f)*(.736f+.264f*key)};
    }
    Finger thumb()const{
        float a=fill,k=dance*sn(t*26-n);
        V p={-.346f,.329f,.015f};
        V q=mix(V(-.641f,.401f,-.011f),V(-.681f,.614f,.034f),a);
        V b=mix(V(-.867f,.288f,-.186f),V(-.973f,.824f+.041f*k,.062f),a);
        V c=mix(V(-1.f,.157f,-.391f),V(-1.221f,1.14f+.081f*k,.179f+.09f*k),a);
        return {p,q,b,c,.204f*(.767f+.233f*a)};
    }
};
void littleHand(Salon& s,const Pulse& g){
    Frame cuff=g.wrist();
    float catchup=S(.064f,.201f,g.t),rise=S(-.036f,.164f,g.t);
    V p=mix(V(-.811f,-2.29f+.493f*rise,.347f),cuff(0,-1.989f+2.102f*g.reach,0),catchup);
    Frame arm=pose(p,-.164f*catchup,.276f*(1-g.fill)*catchup+g.flex,g.tilt*catchup-.167f*(1-catchup)).scale(.711f);
    int start=s.tri.size();
    Local l(s,arm);
    s.lathe({},{{.738f,-4.57f},{.718f,-2.366f},{.634f,-1.239f},{.454f,-.661f},{.386f,-.484f},{.389f,-.392f}},red,CLOTH,36,3);
    for(int j=0;j<11;j++){
        float a=j*tau/11;
        s.rope([&](float u){
            float r=.421f+.25f*S(.0f,.541f,u);
            return V(r*sn(a+.166f*u),-.47f-1.617f*u,r*cs(a+.166f*u));
        },.016f,brass,SILK,19,5);
    }
    s.lathe({},{{.251f,-.609f},{.362f,-.516f},{.384f,-.433f},{.348f,-.381f},{.363f,-.269f},{.287f,-.151f},{.293f,.193f}},brass,BRASS,24,3);
    for(int i=0;i<2;i++){
        auto lace=[&](float u,float v){
            float a=tau*u,phase=a*12+i*2.39f;
            float r=.327f+(.249f+.066f*i)*v+.056f*sn(phase)*v;
            float y=-.319f-.214f*i-.039f*v-.126f*v*v+.082f*sn(phase+.298f)*v;
            return V(r*sn(a),y,r*cs(a));
        };
        s.grid(168,12,CLOTH,[&](float u,float v){
            return Point(lace(u,v),mix(rose,ivory,.728f+.264f*v),u,v);
        },true);
        s.rope([&](float u){return lace(u,.983f);},.016f,gold,SILK,153,5);
    }
    s.hoop({0,-.181f,0},.338f,.047f,gold,BRASS,Y,28);
    s.hoop({0,-.269f,0},.348f,.027f,black,MATTE,Y,28);
    if(g.reach<.98f){
       s.grid(34,21,EDIT4,[&](float u,float v){
           V line=profile({{.281f,0,.172f},{.39f,.162f,.227f},{.507f,.696f,.194f},{.514f,.967f,.164f},{.464f,1.101f,.136f},{0,1.139f,.018f}},v);
           return Point({sn(tau*u)*line.x,line.y,cs(tau*u)*line.z},gold,u,v);
       },true);
       s.rod({0,.628f,.158f},{0,.628f,.226f},.248f,brass,BRASS,24);
       s.hoop({0,.628f,.231f},.177f,.026f,black,MATTE,Z,24);
       s.ell({0,.628f,.239f},{.119f,.119f,.044f},lapis,GEM,18);
       for(int i=0;i<5;i++){
           float d=i-1.5f,a=-d*.161f*(1-S(.033f,.19f,g.reach));
           float w=sn(31*g.t+.35f*i),l=i==0?.926f:i==1?1.041f:i==2?.941f:.79f;
           V root={d*.257f,1.028f-.097f*sq(d*.72f),0};
           if(i==4){root={-.374f,.438f,.094f+.113f*S(.02f,.284f,g.reach)};a=.881f-.844f*S(.017f,.297f,g.reach);l=.825f;}
           float r=i==4?.124f:.106f;
           for(int k=0;k<3;k++){
              float flex=(1-g.reach)*(.181f+.214f*w)*(.553f+.448f*k);if(i==4)flex=.054f+.088f*sn(21*g.t);
              V q=root+roll(pitch(Y,flex),a)*l*(k==0?.432f:k==1?.301f:.267f);
              s.ell(root,{r,r,r*.96f},brass,BRASS,14);
              s.rod(root,q,r*.915f,gold,EDIT4,14);
              s.rod(mix(root,q,.243f),mix(root,q,.318f),r*.952f,rose,COPPER,14);
              s.ell(root+Z*(r*.887f),{r*.39f,r*.39f,r*.117f},black,METAL,10);
              if(k==2)s.ell(q,{r*.909f,r*.968f,r*.875f},gold,EDIT4,14);
              root=q;
           }
       }
    }
    trimSleeve(s,start,cuff(0,.041f,0),-cuff.y);
}
void giver(Salon& s,const Pulse& g){
    float t=g.t,detach=S(.376f,.487f,t),leave=S(.423f,.691f,t);
    Frame wrist=g.wrist();
    V p=wrist(.531f,.074f,.021f)+V(4.818f*leave,.428f*sn(pi*leave),-.461f*leave);
    Local hand(s,pose(p,-.084f-.149f*leave,-.121f*detach,.008f+.114f*leave-.169f*(1-g.hold)));
    s.grid(49,33,EDIT3,[&](float u,float v){
        V line=profile({{1.231f,.073f,.082f},{1.387f,.506f,.313f},{1.746f,.741f,.423f},{2.352f,.707f,.449f},{2.99f,.513f,.39f},{3.276f,.438f,.356f},{3.51f,.39f,.316f}},v);
        float a=tau*u;
        float pleats=.014f*sn(v*59+sn(a*3))*S(.32f,.795f,v);
        V q={line.x,.706f+(line.y+pleats)*sn(a)-.223f*v,-.214f+(line.z+pleats)*cs(a)};
        return Point(q,kid,u,v);
    },true);
    for(int i=0;i<3;i++){
        float p=i*.252f;
        Finger c={{1.647f,.572f+p,-.24f},{.948f+.051f*i,.705f+.92f*p,-.369f},{.579f+.16f*i+.187f*detach,.688f+p*.984f,-.676f-.086f*i},{.771f+.112f*i+.251f*detach,.499f+.984f*p,-.972f+.093f*i},.176f-.011f*i};
        stitchFinger(s,c,kid,EDIT3);
    }
    Finger fore={{1.653f,.284f,-.183f},{.864f,.405f+.073f*detach,-.337f},{.357f,.275f+.183f*detach,-.408f},{-.107f,.048f+.329f*detach,-.198f-.148f*detach},.196f};
    Finger thumb={{2.444f,.421f,-.214f},{1.441f,-.032f-.147f*detach,.148f},{.648f,-.113f-.266f*detach,.353f},{-.124f,.004f-.314f*detach,.186f+.079f*detach},.241f};
    stitchFinger(s,fore,kid,EDIT3);stitchFinger(s,thumb,kid,EDIT3);
    for(int i=0;i<3;i++){
        float y=.681f+.164f*i;
        s.tube(26,6,CLOTH,ivory,[&](float u){
            float x=1.767f+1.119f*u;
            return V(x,y-.039f*u-.071f*sn(u*pi),.217f-.071f*u-.052f*i*i);
        },[&](float u){return .018f*sn(u*pi)+.001f;});
    }
    Local cuff(s,pose({3.226f,.478f,-.21f},0,0,-pi*.5f));
    s.lathe({},{{.511f,-.155f},{.583f,-.061f},{.637f,.12f},{.671f,.286f},{.764f,1.22f},{.846f,3.653f}},plum,CLOTH,36,3);
    for(int i=0;i<3;i++)s.hoop({0,.108f*i,0},.617f+i*.029f,.037f,brass,BRASS,Y,36);
}
void rosette(Salon& s,V p,float r,bool glowing){
    Local jewel(s,pose(p));
    for(int i=0;i<8;i++){
        V q=roll(Y,tau*i/8);
        s.sweep({q*.169f*r,q*.456f*r,q*r},{{.11f*r,.068f*r},{.129f*r,.082f*r},{.009f*r,.008f*r}},gold,BRASS,6,2);
    }
    s.ell({0,0,r*.081f},{r*.245f,r*.245f,r*.156f},glowing?light:azure,glowing?LAMP:GEM,10);
}
void booth(Salon& s,float opening,int n){
   bool large=n<0;
   float deep=large?-.546f:.026f;
   // A shallow real stage sits proud of the cloth. Its trim masks the hem of each rising sleeve.
   s.grid(41,31,EDIT5,[&](float u,float v){
       float x=(u-.5f)*1.96f,y=v*(1.532f+.253f*sn(pi*u));
       float z=deep+.007f*cs(u*14*tau);
       V c=mix(C(0x1b0b1d),C(0x1b3450),g(v,.572f,.523f));
       return Point({x,y,z},c,u,v);
   });
   for(int i=0;i<(large?16:7);i++){
       float x=(i%2?1:-1)*(.211f+.0771f*(i%8)+.046f*randpm(i,47));
       float y=.231f+.169f*(i/2)+.075f*randpm(i,53);
       if(!large){x=randpm(i,76)*.779f;y=.354f+1.056f*noise(i,35);}
       rosette(s,{x,y,deep+.039f},.031f+.044f*noise(i,71),true);
   }
   s.box({0,.038f,.213f},{2.051f,.117f,.534f},plum,CLOTH);
   s.box({0,.098f,.231f},{2.13f,.043f,.554f},gold,BRASS);
   s.box({0,-.018f,.481f},{2.088f,.031f,.033f},gold,BRASS);
   for(int i=0;i<=16;i++){
       V p={-.99f+.12375f*i,.047f,.494f};
       s.ell(p,{.026f,.026f,.031f},light,LAMP,8);
   }
   for(int d:{-1,1}){
      V p={d*.959f,.099f,.334f};
      s.lathe(p,{{.118f,0},{.116f,.087f},{.089f,.138f},{.075f,.234f},{.072f,1.414f},{.094f,1.466f},{.108f,1.586f}},plum,ARCH,16,3);
      for(int k=0;k<3;k++)s.rope([&](float u){
          return p+V(.082f*sn(u*22+k*tau/3),.112f+1.325f*u,.08f*cs(u*22+k*tau/3));
      },.012f,brass,BRASS,67,5);
      for(float y:{.134f,.21f,1.383f,1.462f})s.hoop(p+Y*y,.098f,.016f,gold,BRASS,Y,18,6);
      s.hoop(p+V(0,1.486f,.087f),.067f,.011f,gold,BRASS,Z,18,6);
      s.ell(p+V(0,1.486f,.09f),{.053f,.058f,.026f},azure,GEM,12);
      if(large){
         s.box({d*1.428f,.617f,-.078f},{.827f,2.937f,.285f},plum,ARCH);
         s.box({d*1.106f,.79f,.115f},{.161f,2.073f,.147f},brass,BRASS);
         for(int i=0;i<10;i++)s.ell({d*1.119f,.126f+.16f*i,.211f},{.042f,.042f,.046f},light,LAMP,12);
      }
      // The cloth bunches independently at the tieback, building up pleats as it runs out.
      auto curtain=[&](float u,float v){
          float y=.121f+1.58f*v;
          float hold=g(v,.441f,.223f);
          float edge=mix(-.033f,.607f+.178f*hold+.094f*v,opening);
          float a=tau*(u*6.556f+.212f*v+.067f*sn(8*v+3*s.t));
          float x=mix(edge,.992f,u)+.017f*sn(a+.519f)*opening;
          y+=.046f*cs(a+.41f)*sq(1-v);
          float z=.328f+(.038f+.036f*opening)*cs(a)+.029f*sn(v*7.019f+u*13)+.111f*(1-opening);
          return V(d*x,y,z);
      };
      s.grid(large?118:68,31,EDIT1,[&](float u,float v){return Point(curtain(u,v),mix(red,scarlet,.183f+u*.177f),u,v);});
      for(float x:{.0f,.048f})s.rope([&](float u){return curtain(x,u)+Z*.013f;},x==0?.011f:.005f,gold,BRASS,36,5);
      s.rope([&](float u){return curtain(u,.446f+.067f*sn(pi*u))+Z*.018f;},.014f,gold,BRASS,66,5);
      s.rope([&](float u){return curtain(0,.446f)+V(.049f*d*sn(u*2.1f),-.244f*u,.026f*sn(u*pi));},.008f,brass,BRASS,11,5);
      s.lathe(curtain(0,.446f)+V(.042f*d,-.264f,0),{{.011f,0},{.026f,.031f},{.019f,.024f},{.035f,-.043f},{.043f,-.094f}},gold,SILK,10,2);
   }
   s.grid(42,4,ARCH,[&](float u,float v){
       return Point({(u-.5f)*2.078f,mix(1.494f,1.642f+.231f*sn(pi*u),v),.252f},plum);
   });
   for(int i=0;i<3;i++)s.rope([&](float u){
       return V(2.067f*(u-.5f),1.536f+.232f*sn(pi*u)+.049f*i,.423f);
   },.031f,i==1?rose:gold,BRASS,61,7);
   for(int j=-1;j<=1;j++){
      auto swathe=[&](float u,float v){
         float b=.167f*sn(pi*u),ruffle=.033f*sn(u*14+1.344f*v);
         return V(.603f*j+.687f*(u-.5f),1.731f-(.064f+b)*v-.068f*abs(j)+ruffle*.171f,.332f+.143f*sn(v*2.74f)+ruffle);
      };
      s.grid(33,11,EDIT1,[&](float u,float v){return Point(swathe(u,v),red,u,v);});
      s.rope([&](float u){return swathe(u,1)+Z*.014f;},.016f,gold,BRASS,35,6);
      for(int i=0;i<11;i++)s.ell(swathe((i+.5f)/11.f,1)-Y*.024f,{.012f,.024f,.012f},brass,BRASS,6);
   }
   s.hoop({0,1.766f,.487f},.092f,.016f,gold,BRASS,Z,24,6);
   s.rod({0,1.766f,.449f},{0,1.766f,.489f},.091f,lapis,ARCH,24);
   rosette(s,{0,1.764f,.509f},.114f,true);
}
void occupied(Salon& s,const Pulse& g){
    float f=g.fill;
    // The wrist binding stays in the same frame while a folded glove takes volume from the hand.
    auto shell=[&](float u,float v){
       V q=profile({{.482f,-.023f,.281f},{.452f,.153f,.229f},{.532f,.314f,.224f},{.623f,.595f,.221f},{.657f,.931f,.224f},{.664f,1.159f,.186f},{.647f,1.309f,.143f},{.529f,1.368f,.091f},{.004f,1.385f,.001f}},v);
       float a=tau*u,b=cs(a),x=sn(a)*q.x;
       float folds=(1-f)*(.87f*S(.08f,.846f,v)+.13f);
       float y=q.y*(1-.31f*(1-f))-.142f*sq(x)*S(.553f,.877f,v)+.051f*sn(4*a+3)*folds;
       float z=q.z*b*(1-.612f*folds)-.346f*folds*sq(v);
       x*=1-.171f*folds;
       z+=.013f*sn(14*v+u*4*pi)*sn(a*7)+.031f*folds*sn(7*a);
       return V(x,y,z);
    };
    s.grid(69,41,EDIT2,[&](float u,float v){return Point(shell(u,v),mix(lapis,azure,.284f+.135f*cs(tau*u)),u,v);},true);
    
    for(int i=0;i<4;i++){
       Finger finger=g.finger(i);
       V shift=Z*(-.247f*(1-f));
       finger.p+=shift;finger.a+=shift;finger.b+=shift;finger.c+=shift;
       stitchFinger(s,finger,lapis,EDIT2,g.n!=2,g.n==0);
    }
    stitchFinger(s,g.thumb(),lapis,EDIT2,g.n!=2,g.n==0);
    for(int i=0;i<3;i++)s.rope([&](float u){return shell(u,.014f+.06f*i)+V(.017f*sn(tau*u),0,.014f*cs(tau*u));},i==0?.039f:.017f,i==1?red:gold,i==1?CLOTH:BRASS,55,6);
    s.grid(48,3,CLOTH,[&](float u,float v){
       V p=shell(u,0);
       return Point({p.x*(1-.143f*v),p.y+.072f*v,p.z*(1-.263f*v)},red,u,v);
    },true);
    for(int d:{-1,1}){
       s.rope([&](float u){return shell(.221f*d+.01f*sn(pi*u),.001f+.553f*u);},.013f,brass,SILK,26,6);
       for(int i=0;i<7;i++){
          float v=.113f+.041f*i;
          V p=shell(d*.147f,v);
          s.ell(p,{.026f,.027f,.021f},gold,BRASS,8);
       }
    }
    s.hoop({.497f,.067f,0},.097f,.021f,gold,BRASS,Z,17,6);
    Frame palm=pose({0,.271f*(.741f+.259f*f),.241f+.013f*(1-f)},0,-.217f*(1-f),.016f*g.flex);
    palm.x*=.507f+.074f*f;palm.y*=.397f+.184f*f;palm.z*=.263f+.318f*f;
    Local stage(s,palm);
    if(g.n==2||s.control){
        s.ell({0,.81f,.102f},{.83f,.786f,.117f},lapis,EDIT2,32);
        s.rope([&](float u){return V(.779f*sn(u*tau),.819f+.731f*cs(tau*u),.163f);},.017f,brass,BRASS,62);
        if(g.n==2&&!s.control){
            float lightUp=S(.829f,.962f,g.t);
            Local star(s,pose({0,.817f,.214f},0,0,.843f*lightUp));
            rosette(s,{},.676f,false);
            s.hoop({0,0,.051f},.249f,.045f,gold,BRASS,Z,21,6);
            s.ell({0,0,.089f},{.178f,.178f,.068f},mix(azure,light,lightUp),LAMP,12);
        }
        return;
    }
    booth(s,g.show,g.n);
    if(g.show<.004f)return;
    int first=s.tri.size();
    float arrive=S(.481f+.191f*g.n,.697f+.193f*g.n,g.t);
    Pulse next(g.n+1,g.t);
    Frame spot=pose({.047f,-.948f+1.143f*arrive,.082f+.524f*sq(arrive)},.043f*sn(23*g.t),.027f,next.tilt).scale(.548f);
    V p=s.F(0,.113f,0),up=s.F.y;
    {
        Local playing(s,spot);
        s.lathe({},{{.301f,-1.451f},{.311f,-.443f},{.359f,-.18f},{.395f,.024f}},red,CLOTH,15,2);
        s.hoop({0,-.073f,0},.391f,.067f,ivory,SILK,Y,21,6);
        occupied(s,next);
    }
    trimSleeve(s,first,p,up);
}
}
void glove(Salon& s){
    using namespace harlequin;
    float t=s.t,k=S(.264f,.618f,t),push=S(.659f,1.041f,t);
    Pulse g(0,t);
    Frame wrist=g.wrist();
    V aim=mix(V(-.02f,.043f,.168f),wrist(-.021f,1.112f,.192f),k);
    aim.y+=.363f*window(.266f,.436f,.485f,.632f,t);
    aim=mix(aim,wrist(.021f,.817f,.462f),push);
    V eye=aim+V(mix(-.811f,.083f,k),mix(-.646f,.162f,k)-.116f*push,7.091f-1.344f*k-3.516f*push);
    s.cam=View(s.W,s.H,eye,aim,.918f+.057f*k);
    s.lamp({0,.577f,.38f},{-.716f,.826f,.991f},6.581f,1600);
    s.fill={.461f,.418f,.539f};s.sky={.119f,.132f,.169f};s.glance={.251f,.217f,.193f};
    s.key={.883f,.748f,.542f};s.iris=1.793f;s.glow=.183f;s.threshold=161;s.vignette=.236f;s.grain=2.089f;
    s.focus=len(eye-aim);s.occlusion=.611f;s.occlusionSize=.012f;
    {
       Frame frame=pose({0,-1.879f,-1.934f}).scale(3.179f);frame.y*=.854f;
       Local surround(s,frame);
       booth(s,.933f,-1);
    }
    littleHand(s,g);
    {Local l(s,wrist);occupied(s,g);}
    giver(s,g);
    s.expose([&](Surface a,Light l,float depth){
       V p=s.cam.screen(a.p);
       float edge=min(min(p.x,s.W-p.x),min(p.y,s.H-p.y));
       l.ao=mix(1.f,l.ao,S(.012f*s.W,.029f*s.W,edge));
       V c=s.shade(a,l);
       if(a.mat==EDIT5){
          float sky=::g(a.u,.51f,.564f)*::g(a.v,.48f,.541f);
          c=a.c*(.537f+.63f*sky)+V(15,13,36)*sky+V(6,3,8)*cs(14*tau*a.u);
       }
       if(a.mat==EDIT1||a.mat==EDIT2||a.mat==EDIT3){
          float nap=.973f+.056f*n2(a.u*18,a.v*21)+.021f*sn(a.v*674.f+sn(65*a.u));
          c*=nap;
          c+=V(51,31,18)*(P8(l.spec)*.373f+l.rim*.646f);
          if(a.mat==EDIT1)c+=V(72,13,8)*(.293f+l.rim*.786f+pos(-a.n.x)*.332f);
          if(a.mat==EDIT2)c+=a.c*V(.13f,.246f,.323f)+V(39,93,118)*(P8(l.spec)*.537f+l.rim*.643f);
          if(a.mat==EDIT3)c+=V(42,31,18)*(.12f+.431f*P16(l.spec))+V(47,36,17)*(.543f*(1-l.sh));
       }
       if(a.mat==EDIT4){
           V r=l.ref;
           c=mix(c,a.c*(.722f+.386f*r.y+.912f*S(.132f,.074f,abs(r.y+.141f))),.491f);
           c+=V(232,186,121)*P16(l.spec);
       }
       if(a.mat!=LAMP&&a.mat!=EDIT5)c+=V(12,4,1)*(.592f+pos(-a.n.y))*S(1.344f,-.729f,a.p.z);
       return c+V(22,9,4)*S(6.973f,11.743f,depth);
    },[&](V ray){return mix(black,plum,S(.144f,-.44f,ray.y));});s.finish();
}
